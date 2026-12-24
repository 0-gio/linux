/*------------------------------------------------------------------------------------------*\
 *   Copyright (C) 2011 AVM GmbH <fritzbox_info@avm.de>
 *
 *   This program is free software; you can redistribute it and/or modify
 *   it under the terms of the GNU General Public License as published by
 *   the Free Software Foundation version 2 of the License.
 *
 *   This program is distributed in the hope that it will be useful,
 *   but WITHOUT ANY WARRANTY; without even the implied warranty of
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *   GNU General Public License for more details.
 *
 *   You should have received a copy of the GNU General Public License
 *   along with this program; if not, write to the Free Software
 *   Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA
\*------------------------------------------------------------------------------------------*/

#include <linux/sched.h>
#include <linux/types.h>
#include <linux/list.h>
#include <linux/workqueue.h>
#include <ifx_pmu.h>
#include <ifx_rcu.h>

#include <avmnet_debug.h>
#include <avmnet_module.h>
#include <avmnet_config.h>

#ifdef CONFIG_AVM_PA
#include <linux/avm_pa.h>
#include <linux/avm_pa_hw.h>
#include <linux/avm_pa_intern.h>
#include <linux/avm_pa_ifx_multiplexer.h>
#include <switch_api/ifx_ethsw_pce.h>
#endif

#include <switch_api/ifx_ethsw_api.h>
#include <switch_api/ifx_ethsw_kernel_api.h>
#include <switch_api/ifx_ethsw_flow_core.h>
#include <asm-generic/ioctl.h>
#include "swi_vr9.h"
#include "mac_vr9.h"
#include "swi_vr9_reg.h"
#include "../../../management/avmnet_links.h"

#if !defined(CONFIG_IFX_ETHSW_API) || (CONFIG_IFX_ETHSW_API == 'n')
#include "switch_api/ifx_ethsw_pce.h"
#endif


static void write_mdio_sched(unsigned int phyAddr, unsigned int regAddr, unsigned int data);
static unsigned short read_mdio_sched(unsigned int phyAddr, unsigned int regAddr);

static void do_switch_heartbeat(struct work_struct *work);
#if !defined(CONFIG_IFX_ETHSW_API) || (CONFIG_IFX_ETHSW_API == 'n')
static void switch_reset(unsigned int on);
#endif

// functions for proc-files
static int read_rmon_all_show(struct seq_file *seq, void *data);
static int read_rmon_all_open(struct inode *inode, struct file *file);
static int mac_table_show(struct seq_file *seq, void *data);
static int mac_table_open(struct inode *inode, struct file *file);

static const struct file_operations mac_table_fops =
{
#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 32)
   .owner   = THIS_MODULE,
#endif
   .open    = mac_table_open,
   .read    = seq_read,
   .llseek  = seq_lseek,
   .release = seq_release,
};

static const struct file_operations read_rmon_all_fops =
{
#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 32)
   .owner   = THIS_MODULE,
#endif
   .open    = read_rmon_all_open,
   .read    = seq_read,
   .llseek  = seq_lseek,
   .release = seq_release,
};

#ifdef CONFIG_AVM_PA
/*------------------------------------------------------------------------------------------*\
 * PCE PA
\*------------------------------------------------------------------------------------------*/

int avmnet_vr9_pce_add_session(struct avm_pa_session *avm_session);
int avmnet_vr9_pce_remove_session(struct avm_pa_session *avm_session);
int avmnet_vr9_pce_remove_session_entry(struct avmnet_vr9_pce_session *session);
static int pa_sessions_open(struct inode *inode, struct file *file);
static int pa_sessions_show(struct seq_file *seq, void *data __attribute__ ((unused)) );

static IFX_PCE_t pce_table;
static struct list_head pce_sessions;

// assignable RMON counters used by PA rules
#define PA_RMON_COUNTERS 24
#define PA_RMON_CNT_OFF 40

// array telling which RMON counters are currently used
static int rmon_taken[PA_RMON_COUNTERS] = {-1, -1, -1, -1, -1, -1, -1, -1,
                                           -1, -1, -1, -1, -1, -1, -1, -1,
                                           -1, -1, -1, -1, -1, -1, -1, -1};

DECLARE_MUTEX(swi_pa_mutex);

static struct avm_hardware_pa_instance avmnet_pce_pa = {
   .features = HW_PA_CAPABILITY_BRIDGING | HW_PA_CAPABILITY_LAN2LAN,
   .add_session = avmnet_vr9_pce_add_session,
   .remove_session = avmnet_vr9_pce_remove_session,
   .name = "avmnet_vr9_pce",
};

static const struct file_operations pa_sessions_fops =
{
#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 32)
   .owner   = THIS_MODULE,
#endif
   .open    = pa_sessions_open,
   .read    = seq_read,
   .llseek  = seq_lseek,
   .release = seq_release,
};

#endif // CONFIG_AVM_PA

DECLARE_MUTEX(swi_vr9_mutex);
struct net_device_stats port_stats[MAX_MAC_NR];

static unsigned int rmon_data[RMON_PORT_SIZE][RMON_COUNT_SIZE];
static char *rmon_names[RMON_COUNT_SIZE] = {
    "Transmit size 64Bytes Frame Count      :",
    "Transmit size 65-127Bytes Frame Count  :",
    "Transmit size 128-255Bytes Frame Count :",
    "Transmit size 256-511Bytes Frame Count :",
    "Transmit size 512-1023Bytes Frame Count:",
    "Transmit size >1024Bytes Frame Count   :",
    "Transmit Unicast Frame Count           :",
    "Transmit Multicast Frame Count         :",
    "Transmit Single Collision Count        :",
    "Transmit Multiple Collision Count      :",
    "Transmit Late Collision Count          :",
    "Transmit Excessive Collision Count     :",
    "Transmit Frame Count                   :",
    "Transmit Pause Frame Count             :",
    "Transmit Good Byte Count (Low)         :",
    "Transmit Good Byte Count(High)         :",
    "Transmit Dropped Frame Count           :",
    "Receive Discard (Cong.) frame Count    :",
    "Receive size 64Bytes Frame Count       :",
    "Receive size 65-127Bytes Frame Count   :",
    "Receive size 128-255Bytes Frame Count  :",
    "Receive size 256-511Bytes Frame Count  :",
    "Receive size 512-1023Bytes Frame Count :",
    "Receive size >1024Bytes Frame Count    :",
    "Receive Discard (Tail-Drop) frame Count:",
    "Receive Drop (Filter) frame Count      :",
    "Receive Alignment errors Count         :",
    "Receive Oversize good Count            :",
    "Receive Oversize bad Count             :",
    "Receive Undersize good Count           :",
    "Receive Undersize bad Count            :",
    "Receive Frame Count                    :",
    "Receive Pause good Count               :",
    "Receive CRC errors Count               :",
    "Receive Multicast Frame Count          :",
    "Receive Unicast Frame Count            :",
    "Receive Good Byte Count (Low)          :",
    "Receive Good Byte Count(High)          :",
    "Receive Bad Byte Count (Low)           :",
    "Receive Bad Byte Count(High)           :",
    "Assignable Counter 0                   :",
    "Assignable Counter 1                   :",
    "Assignable Counter 2                   :",
    "Assignable Counter 3                   :",
    "Assignable Counter 4                   :",
    "Assignable Counter 5                   :",
    "Assignable Counter 6                   :",
    "Assignable Counter 7                   :",
    "Assignable Counter 8                   :",
    "Assignable Counter 9                   :",
    "Assignable Counter 10                  :",
    "Assignable Counter 11                  :",
    "Assignable Counter 12                  :",
    "Assignable Counter 13                  :",
    "Assignable Counter 14                  :",
    "Assignable Counter 15                  :",
    "Assignable Counter 16                  :",
    "Assignable Counter 17                  :",
    "Assignable Counter 18                  :",
    "Assignable Counter 19                  :",
    "Assignable Counter 20                  :",
    "Assignable Counter 21                  :",
    "Assignable Counter 22                  :",
    "Assignable Counter 23                  :",
};

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/

void swi_set_mdio_polling(int on) {
    AVMNET_ERR("[%s] %s\n", __FUNCTION__, (on ? "on" : "off"));
    if(on){
        int mdc_cfg = SW_READ_REG32(MDC_CFG_0_REG);
        if(mdc_cfg){
            AVMNET_ERR("[%s] polling already running: %#x\n", __FUNCTION__, mdc_cfg);
        }else{
            /*--- SW_WRITE_REG32 (((1 << 4)|(1 << 2)), MDC_CFG_0_REG); ---*/
            SW_WRITE_REG32(((1 << 4)|(1 << 2)|(1 << 1)|(1 << 0)), MDC_CFG_0_REG);
        }
    }else{
        SW_WRITE_REG32(0, MDC_CFG_0_REG);
    }
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/

int avmnet_swi_vr9_init(avmnet_module_t *this)
{
    struct avmnet_swi_vr9_context *my_ctx;
    int i, result;

    AVMNET_ERR("[%s] Init on module %s called.\n", __func__, this->name);

    my_ctx = kzalloc(sizeof(struct avmnet_swi_vr9_context), GFP_KERNEL);
    if(my_ctx == NULL){
        AVMNET_ERR("[%s] init of avmnet-module %s failed.\n", __func__, this->name);
        return -ENOMEM;
    }

    this->priv = my_ctx;
    init_MUTEX(&(my_ctx->mutex));

    my_ctx->heartbeat_wq = create_singlethread_workqueue("SwitchHeartbeat");
    if(my_ctx->heartbeat_wq == NULL){
        AVMNET_ERR("[%s] Creating heartbeat workqueue failed!\n", __FUNCTION__);
        this->priv = NULL;
        kfree(my_ctx);

        return -EFAULT;
    }

    for(i = 0; i < this->num_children; ++i){
        result = this->children[i]->init(this->children[i]);
        if(result < 0){
            AVMNET_WARN("Module %s: init() failed on child %s\n", this->name, this->children[i]->name);
        }
    }

    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int avmnet_swi_vr9_setup(avmnet_module_t *this)
{
    int i, result;
    struct avmnet_swi_vr9_context *ctx;


    AVMNET_ERR("[%s] Setup on module %s called.\n", __func__, this->name);

    ctx = (struct avmnet_swi_vr9_context *) this->priv;

    /*
     * do cunning setup-stuff
     */

#   if !defined(CONFIG_IFX_ETHSW_API) || (CONFIG_IFX_ETHSW_API == 'n')
#error
    /* Power up and enable Switch  */
    PPE_TOP_PMU_SETUP(IFX_PMU_ENABLE);
    PPE_DPLUS_PMU_SETUP(IFX_PMU_ENABLE);
    PPE_DPLUSS_PMU_SETUP(IFX_PMU_ENABLE);
    SWITCH_PMU_SETUP(IFX_PMU_ENABLE);
    GPHY_PMU_SETUP(IFX_PMU_ENABLE);

    AVMNET_ERR("[%s] Resetting VR9 switch module\n", __func__);
    switch_reset(1);
    mdelay(10);
    switch_reset(0);

    SW_WRITE_REG32 ((SW_READ_REG32(GLOB_CTRL_REG) | GLOB_CTRL_SE), GLOB_CTRL_REG);

    AVMNET_ERR("[%s] calling IFX_VR9_Switch_PCE_Micro_Code_Int\n", __func__);
    IFX_VR9_Switch_PCE_Micro_Code_Int();

    AVMNET_ERR("[%s] call ppe_eth_init\n", __FUNCTION__);
    ppe_eth_init();

    /* Disable MDIO auto polling mode for all ports */
    SW_WRITE_REG32 (0x0, MDC_CFG_0_REG);

    /* Reset MDIO-hardware, enable it and set clock rate to 2.5MHz */
    SW_WRITE_REG32 ((MDC_CFG_1_RES | MDC_CFG_1_MCEN | MDC_CFG_1_2_5MHZ), MDC_CFG_1_REG);
#   else /*--- #if !defined(CONFIG_IFX_ETHSW_API) || (CONFIG_IFX_ETHSW_API == 'n') ---*/
    {
        int ret;
        union ifx_sw_param api_param;
        IFX_ETHSW_HANDLE handle;
        handle = ifx_ethsw_kopen("/dev/switch_api/0");

        AVMNET_ERR("[%s] call switch_api IFX_ETHSW_ENABLE \n", __func__);
        memset(&api_param.register_access, 0x00, sizeof(api_param.register_access));
        api_param.register_access.nRegAddr = 0;
        api_param.register_access.nData = 0x00;
        ret = ifx_ethsw_kioctl(handle, IFX_ETHSW_ENABLE, (unsigned int) &api_param);
        ifx_ethsw_kclose(handle);

        AVMNET_ERR("[%s] call switch_api IFX_ETHSW_ENABLE returned %d \n", __func__, ret);

    }

    swi_set_mdio_polling(0);
    ppe_eth_init();
#   endif /*--- #else ---*/ /*--- #if !defined(CONFIG_IFX_ETHSW_API) || (CONFIG_IFX_ETHSW_API == 'n') ---*/

    avmnet_swi_vr9_disable_learning(this);

    /* remove wan itf mask*/
	avmnet_swi_vr9_setup_wan_mask(0);

    /* Call set-up in all children */
    for(i = 0; i < this->num_children; ++i){
        result = this->children[i]->setup(this->children[i]);
        if(result != 0){
            AVMNET_WARN("Module %s: setup() failed on child %s\n", this->name, this->children[i]->name);
            return result;
        }
    }

    avmnet_cfg_register_module(this);
    avmnet_cfg_add_seq_procentry(this, "rmon_all", &read_rmon_all_fops);
    avmnet_cfg_add_seq_procentry(this, "mac_table", &mac_table_fops);

    AVMNET_ERR("[%s] doing initial poll.\n", __func__);
    for(i = 0; i < this->num_children; ++i){
        result = this->children[i]->poll(this->children[i]);
        if(result < 0){
            // handle error
        }
    }

    ctx->heartbeat.this = this;
    INIT_DELAYED_WORK(&(ctx->heartbeat.work), do_switch_heartbeat);

    queue_delayed_work(ctx->heartbeat_wq, &(ctx->heartbeat.work), CONFIG_HZ * 10);

#ifdef CONFIG_AVM_PA
    INIT_LIST_HEAD(&pce_sessions);
    avm_pa_multiplexer_init();
    ifx_pce_table_init(&pce_table);
    avm_pa_multiplexer_register_instance( &avmnet_pce_pa );
    avmnet_cfg_add_seq_procentry(this, "pa_pce_sessions", &pa_sessions_fops);
#endif

    return 0;
}

/*------------------------------------------------------------------------------------------*\
 * wird beim neuaufsetzen des DMAs benutzt
\*------------------------------------------------------------------------------------------*/
void avmnet_swi_vr9_force_macs_down( avmnet_module_t *this ) {
	int i;

  	AVMNET_ERR("[%s] force mac link down on module %s called.\n", __func__, this->name);
#if 0
	int phy_reg;
    avmnet_device_t **avm_devices = avmnet_hw_config_entry->avm_devices;
	for(i = 0; i < avmnet_hw_config_entry->nr_avm_devices; i++){
		if( avm_devices[i]->mac_module ){
			int mac_nr = avm_devices[i]->mac_module->initdata.mac.mac_nr;
			AVMNET_ERR("[%s] \n", __func__);
			phy_reg = SW_READ_REG32(PHY_ADDR(mac_nr));
			AVMNET_ERR("[%s] PHY_ADDR(%#x) = %#x (vor shutdown mac link)\n", __func__, PHY_ADDR(mac_nr), phy_reg);
			phy_reg &= ~(PHY_ADDR_LINKST_MASK);
			phy_reg |= PHY_ADDR_LINKST_DOWN;
			SW_WRITE_REG32(phy_reg, PHY_ADDR(mac_nr));
			AVMNET_ERR("[%s] PHY_ADDR(%#x) = %#x (nach shutdown mac link)\n", __func__, PHY_ADDR(mac_nr), phy_reg);
		}
	}
#else
	for(i = 0; i < this->num_children; ++i){
		if(this->children[i]->type == avmnet_modtype_mac){
			avmnet_mac_vr9_force_linkstate_down( this->children[i] );
		}
	}
#endif
}
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void avmnet_swi_vr9_reinit_macs(avmnet_module_t *this) {
	int i;
    AVMNET_ERR("[%s] Re-init on module %s called.\n", __func__, this->name);

	for(i = 0; i < this->num_children; ++i){
		if(this->children[i]->type == avmnet_modtype_mac){
			avmnet_swi_vr9_trigger_reinit( this->children[i] );
		}
	}
}
EXPORT_SYMBOL(avmnet_swi_vr9_reinit_macs);


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/

int check_if_avmnet_enables_ppa(void) {
	avmnet_module_t *this = avmnet_hw_config_entry->config;
    return !(this->initdata.swi.flags & SWI_DISABLE_LANTIQ_PPA);
}
EXPORT_SYMBOL(check_if_avmnet_enables_ppa);

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void avmnet_swi_vr9_disable_learning(avmnet_module_t *this) {

    if(this->initdata.swi.flags & SWI_DISABLE_LEARNING){
        int i, value;

        AVMNET_ERR("[%s] setup forward on exceeded learning limit (bLearningLimitAction = FORWARD)\n", __func__);
        ifx_ethsw_ll_DirectAccessWrite(NULL,
                                       VR9_PCE_GCTRL_0_PLIMMOD_OFFSET,
                                       VR9_PCE_GCTRL_0_PLIMMOD_SHIFT,
                                       VR9_PCE_GCTRL_0_PLIMMOD_SIZE,
                                       1);

        for(i = 0; i < this->num_children; ++i){
            if(this->children[i]->type == avmnet_modtype_mac){
                int mac_nr = this->children[i]->initdata.mac.mac_nr;
                AVMNET_ERR("[%s] setup learning limit = 0 and drop ( UnicastUnknown, MulticastUnknown ) for MAC-Port %d\n", __func__, mac_nr);
                ifx_ethsw_ll_DirectAccessWrite(NULL,
                                               (VR9_PCE_PCTRL_1_LRNLIM_OFFSET + (0xA * mac_nr)),
                                                VR9_PCE_PCTRL_1_LRNLIM_SHIFT,
                                                VR9_PCE_PCTRL_1_LRNLIM_SIZE, 0);

                /*--- unicast ---*/
                ifx_ethsw_ll_DirectAccessRead(NULL,
                                              VR9_PCE_PMAP_3_UUCMAP_OFFSET,
                                              VR9_PCE_PMAP_3_UUCMAP_SHIFT,
                                              VR9_PCE_PMAP_3_UUCMAP_SIZE,
                                              &value);
                value &= ~(1 << mac_nr);
                ifx_ethsw_ll_DirectAccessWrite(NULL,
                                               VR9_PCE_PMAP_3_UUCMAP_OFFSET,
                                               VR9_PCE_PMAP_3_UUCMAP_SHIFT,
                                               VR9_PCE_PMAP_3_UUCMAP_SIZE,
                                               value);

                /*--- multicast ---*/
                ifx_ethsw_ll_DirectAccessRead(NULL,
                                              VR9_PCE_PMAP_2_DMCPMAP_OFFSET,
                                              VR9_PCE_PMAP_2_DMCPMAP_SHIFT,
                                              VR9_PCE_PMAP_2_DMCPMAP_SIZE,
                                              &value);
                value &= ~(1 << mac_nr);
                ifx_ethsw_ll_DirectAccessWrite(NULL,
                                               VR9_PCE_PMAP_2_DMCPMAP_OFFSET,
                                               VR9_PCE_PMAP_2_DMCPMAP_SHIFT,
                                               VR9_PCE_PMAP_2_DMCPMAP_SIZE,
                                               value);
            }
        }

        AVMNET_ERR("[%s] setup learning limit = 0 for CPU-Port \n", __func__);
        ifx_ethsw_ll_DirectAccessWrite(NULL,
                                       (VR9_PCE_PCTRL_1_LRNLIM_OFFSET + (0xA * 6)),
                                        VR9_PCE_PCTRL_1_LRNLIM_SHIFT,
                                        VR9_PCE_PCTRL_1_LRNLIM_SIZE, 0);

        AVMNET_ERR("[%s] Configuring CPU-port to receive all unknown unicast frames \n", __func__);
        /*--- unicast ---*/
        ifx_ethsw_ll_DirectAccessRead(NULL,
                                      VR9_PCE_PMAP_3_UUCMAP_OFFSET,
                                      VR9_PCE_PMAP_3_UUCMAP_SHIFT,
                                      VR9_PCE_PMAP_3_UUCMAP_SIZE,
                                      &value);

        value |= 1 << 6;
        ifx_ethsw_ll_DirectAccessWrite(NULL,
                                       VR9_PCE_PMAP_3_UUCMAP_OFFSET,
                                       VR9_PCE_PMAP_3_UUCMAP_SHIFT,
                                       VR9_PCE_PMAP_3_UUCMAP_SIZE,

                                       value);

        AVMNET_ERR("[%s] Configuring CPU-port to receive all unknown multicast frames \n", __func__);
        /*--- multicast ---*/
        ifx_ethsw_ll_DirectAccessRead(NULL,
                                      VR9_PCE_PMAP_2_DMCPMAP_OFFSET,
                                      VR9_PCE_PMAP_2_DMCPMAP_SHIFT,
                                      VR9_PCE_PMAP_2_DMCPMAP_SIZE,
                                      &value);

        value |= 1 << 6;
        ifx_ethsw_ll_DirectAccessWrite(NULL,
                                       VR9_PCE_PMAP_2_DMCPMAP_OFFSET,
                                       VR9_PCE_PMAP_2_DMCPMAP_SHIFT,
                                       VR9_PCE_PMAP_2_DMCPMAP_SIZE,
                                       value);

        AVMNET_ERR("[%s] Flush MAC Table \n", __func__);
        ifx_ethsw_ll_DirectAccessWrite(NULL,
                                       VR9_PCE_GCTRL_0_MTFL_OFFSET,
                                       VR9_PCE_GCTRL_0_MTFL_SHIFT,
                                       VR9_PCE_GCTRL_0_MTFL_SIZE,
                                       1);

    }


}
EXPORT_SYMBOL(avmnet_swi_vr9_disable_learning);

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/

void avmnet_swi_vr9_setup_wan_mask(int wan_mask) {
	AVMNET_ERR("[%s] %#x.\n", __func__, wan_mask);
    *PMAC_EWAN_REG = wan_mask & 0x0000003F;
}
EXPORT_SYMBOL(avmnet_swi_vr9_setup_wan_mask);

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/

int avmnet_swi_vr9_exit(avmnet_module_t *this)
{
    int i, result;
    struct avmnet_swi_vr9_context *ctx;

    AVMNET_ERR("[%s] Init on module %s called.\n", __func__, this->name);

    for(i = 0; i < this->num_children; ++i){
        result = this->children[i]->exit(this->children[i]);
        if(result != 0){
            AVMNET_WARN("Module %s: exit() failed on child %s\n", this->name, this->children[i]->name);
        }
    }

    /*
     * clean up our mess
     */

    //clear heartbeat WQ
    ctx = (struct avmnet_swi_vr9_context *) this->priv;

    cancel_delayed_work_sync(&(ctx->heartbeat.work));
    destroy_workqueue(ctx->heartbeat_wq);

    this->priv = NULL;
    kfree(ctx);

    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int avmnet_swi_vr9_setup_irq(avmnet_module_t *this __attribute__ ((unused)),
                                unsigned int on __attribute__ ((unused)))
{
    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int avmnet_swi_vr9_reg_read(avmnet_module_t *this,
                                     unsigned int addr, unsigned int reg)
{
    struct avmnet_swi_vr9_context *ctx __maybe_unused__;
    unsigned int data = 0xFFFF;

    ctx = (struct avmnet_swi_vr9_context *) this->priv;

    if(in_interrupt()){
        AVMNET_ERR("[%s] in_interrupt()! Abort.\n", __func__);
        dump_stack();
        return data;
    }

    if(down_interruptible(&swi_vr9_mutex)){
        AVMNET_WARN("[%s] interrupted while trying to lock mutex!\n", __FUNCTION__);
    } else {
        data = read_mdio_sched(addr, reg);
        up(&swi_vr9_mutex);
    }
    AVMNET_TRC("[%s] addr %#x  reg %#x -> %#x\n", __FUNCTION__, addr, reg, data);

    return data;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int avmnet_swi_vr9_reg_write(avmnet_module_t *this, unsigned int addr,
                                unsigned int reg, unsigned int val)
{
    struct avmnet_swi_vr9_context *ctx __maybe_unused__;
    unsigned int result = 0;

    ctx = (struct avmnet_swi_vr9_context *) this->priv;

    if(in_interrupt()){
        AVMNET_ERR("[%s] in_interrupt()! Abort.\n", __func__);
        dump_stack();
        return -EFAULT;
    }


    if(down_interruptible(&swi_vr9_mutex)){
        AVMNET_WARN("[%s] interrupted while trying to lock mutex!\n", __FUNCTION__);
        result = -EFAULT;
    } else {
        write_mdio_sched(addr, reg, val);
        up(&swi_vr9_mutex);
    }

    AVMNET_TRC("[%s] addr %#x  reg %#x  data %#x\n", __FUNCTION__, addr, reg, val);

    return result;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int avmnet_swi_vr9_lock(avmnet_module_t *this __attribute__ ((unused)))
{
    if(in_interrupt()){
        AVMNET_ERR("[%s] in_interrupt()! Abort.\n", __func__);
        dump_stack();
        return -EFAULT;
    }

    return down_interruptible(&swi_vr9_mutex);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void avmnet_swi_vr9_unlock(avmnet_module_t *this __attribute__ ((unused)))
{
    up(&swi_vr9_mutex);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void avmnet_swi_vr9_status_changed(avmnet_module_t *this, avmnet_module_t *caller)
{
    int i;
    // struct avmnet_swi_vr9_context *my_ctx = (struct avmnet_swi_vr9_context *) this->priv;
    avmnet_module_t *child = NULL;

    /*
     * find out which of our progeny demands our attention
     */
    for(i = 0; i < this->num_children; ++i){
        if(this->children[i] == caller){
            child = this->children[i];
            break;
        }
    }

    if(child == NULL){
        AVMNET_ERR("[%s] module %s: received status_changed from unknown module.\n", __func__, this->name);
        return;
    }

    /*
     * handle status change
     */

    return;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int avmnet_swi_vr9_poll(avmnet_module_t *this)
{
    int i, result;

    for(i = 0; i < this->num_children; ++i){
        result = this->children[i]->poll(this->children[i]);
        if(result < 0){
            AVMNET_WARN("Module %s: poll() failed on child %s\n", this->name, this->children[i]->name);
        }
    }

    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int avmnet_swi_vr9_set_status(avmnet_module_t *this __attribute__ ((unused)),
                              avmnet_device_t *device_id, avmnet_linkstatus_t status)
{
    avmnet_linkstatus_t old;

    if(device_id != NULL){
        old = device_id->status;

        if(old.Status != status.Status){
            AVMNET_ERR("[%s] status change for device %s\n", __func__, device_id->device_name);
            AVMNET_ERR("[%s] old status: powerup: %x link %x flowctrl: %x duplex: %x speed: %x\n", __func__, old.Details.powerup, old.Details.link, old.Details.flowcontrol, old.Details.fullduplex, old.Details.speed);
            AVMNET_ERR("[%s] new status: powerup: %x link %x flowctrl: %x duplex: %x speed: %x\n", __func__, status.Details.powerup, status.Details.link, status.Details.flowcontrol, status.Details.fullduplex, status.Details.speed);

            device_id->status = status;
            avmnet_links_port_update(device_id);
        }

        if(device_id->device != NULL){
            if(status.Details.link){
                netif_carrier_on(device_id->device);
            }else{
                netif_carrier_off(device_id->device);
            }
        }
    }else{
        AVMNET_ERR("[%s] received status update for invalid device id: %s\n", __func__, device_id->device_name);
        return -EINVAL;
    }

    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/

static void write_mdio_sched(unsigned int phyAddr, unsigned int regAddr, unsigned int data)
{
    unsigned int reg;

    do{
        schedule();
        /*--- reg = SW_READ_REG32(MDIO_CTRL_REG); ---*/
        reg = IFX_REG_R32(MDIO_CTRL_REG);
    }while(reg & MDIO_CTRL_MBUSY);

    reg = MDIO_READ_WDATA(data);
    /*--- SW_WRITE_REG32(reg, MDIO_WRITE_REG); ---*/
    IFX_REG_W32(reg, MDIO_WRITE_REG);
    reg = (MDIO_CTRL_OP_WR | MDIO_CTRL_PHYAD_SET(phyAddr) | MDIO_CTRL_REGAD(regAddr));
    reg |= MDIO_CTRL_MBUSY;
    /*--- SW_WRITE_REG32(reg, MDIO_CTRL_REG); ---*/
    IFX_REG_W32(reg, MDIO_CTRL_REG);

    do{
        schedule();
        /*--- reg = SW_READ_REG32(MDIO_CTRL_REG); ---*/
        reg = IFX_REG_R32(MDIO_CTRL_REG);
    }while(reg & MDIO_CTRL_MBUSY);

    return;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static unsigned short read_mdio_sched(unsigned int phyAddr, unsigned int regAddr)
{
    unsigned int reg;
    unsigned short data;

    do{
        schedule();
        /*--- reg = SW_READ_REG32(MDIO_CTRL_REG); ---*/
        reg = IFX_REG_R32(MDIO_CTRL_REG);
    }while(reg & MDIO_CTRL_MBUSY);

    reg = (MDIO_CTRL_OP_RD | MDIO_CTRL_PHYAD_SET(phyAddr) | MDIO_CTRL_REGAD(regAddr));
    reg |= MDIO_CTRL_MBUSY;

    /*--- SW_WRITE_REG32( reg, MDIO_CTRL_REG); ---*/
    IFX_REG_W32(reg, MDIO_CTRL_REG);
    do{
        schedule();
        /*--- reg = SW_READ_REG32(MDIO_CTRL_REG); ---*/
        reg = IFX_REG_R32(MDIO_CTRL_REG);
    }while(reg & MDIO_CTRL_MBUSY);

    /*--- reg = SW_READ_REG32(MDIO_CTRL_REG); ---*/
    reg = IFX_REG_R32(MDIO_READ_REG);
    data = MDIO_READ_RDATA(reg);

    return data;
}
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/

void do_switch_heartbeat(struct work_struct *work)
{
    int i, result;
    swi_vr9_heartbeat_work_t *heartbeat;
    avmnet_module_t *this;
    struct avmnet_swi_vr9_context *ctx;

    heartbeat = container_of(to_delayed_work(work), swi_vr9_heartbeat_work_t, work);
    this = heartbeat->this;

    ctx = (struct avmnet_swi_vr9_context *) this->priv;

#ifdef CONFIG_AVM_PA
    // clear any session that has been marked for deletion
    if(down_trylock(&swi_pa_mutex) == 0){
        struct avmnet_vr9_pce_session *session, *next;

        list_for_each_entry_safe(session, next, &pce_sessions, list){
            if(session->removed){
                AVMNET_WARN("[%s] Found removed PA session %d, cleaning up.\n", __func__, session->handle);
                avmnet_vr9_pce_remove_session_entry(session);
            }
        }

        up(&swi_pa_mutex);
    }
#endif // CONFIG_AVM_PA

    for(i = 0; i < this->num_children; ++i){
        result = this->children[i]->poll(this->children[i]);
        if(result != 0){
            AVMNET_WARN("Module %s: heartbeat poll() failed on child %s\n", this->name, this->children[i]->name);
        }
    }

    queue_delayed_work(ctx->heartbeat_wq, &(ctx->heartbeat.work), CONFIG_HZ);
}
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/

#if !defined(CONFIG_IFX_ETHSW_API) || (CONFIG_IFX_ETHSW_API == 'n')
static void switch_reset(unsigned int on)
{
    unsigned int rst_bit;

    rst_bit = (1 << 21);

    if(on){
        ifx_rcu_rst_req_write(rst_bit, rst_bit);
    }else{
        ifx_rcu_rst_req_write(0, rst_bit);
    }
}
#endif

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/

inline int avm_dev_to_mac_nr(avmnet_device_t *avm_dev)
{
    return avm_dev->mac_module->initdata.mac.mac_nr;
}
EXPORT_SYMBOL(avm_dev_to_mac_nr);

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
avmnet_device_t *mac_nr_to_avm_dev(int mac_nr)
{
    static int optimized = 0;
    static avmnet_device_t *lookup_table[MAX_MAC_NR];
    int i;
    unsigned long flags;

    if( unlikely( !optimized ) ){
        avmnet_device_t **avm_devices;
        local_irq_save(flags);
         avm_devices = avmnet_hw_config_entry->avm_devices;

        for (i = 0; i < MAX_MAC_NR; i++)
        	lookup_table[i] = NULL;

        for(i = 0; i < avmnet_hw_config_entry->nr_avm_devices; i++){
            if(avm_devices[i]->mac_module){
                if(avm_devices[i]->mac_module->initdata.mac.mac_nr < MAX_MAC_NR)
                    lookup_table[avm_devices[i]->mac_module->initdata.mac.mac_nr] =
                            avm_devices[i];
                else
                    BUG();
            }
        }
        AVMNET_ERR("[%s] set up lookup_table\n", __FUNCTION__);
        optimized = 1;
        local_irq_restore(flags);
    }

    if (mac_nr < MAX_MAC_NR)
    	return lookup_table[mac_nr];
    else
    	return NULL;


}
EXPORT_SYMBOL(mac_nr_to_avm_dev);

int avmnet_swi_vr9_powerdown(avmnet_module_t *this __attribute__ ((unused)) )
{
    return 0;
}

int avmnet_swi_vr9_powerup(avmnet_module_t *this __attribute__ ((unused)) )
{
    return 0;
}

static uint64_t read_port_counter(unsigned int port, unsigned int offset,
                                  unsigned int is_double)
{
    uint64_t value;
    uint64_t val0, val1;

    while((SW_READ_REG32(ETHSW_BM_RAM_CTRL_REG) & BM_RAM_CTRL_BAS))
        ;

    SW_WRITE_REG32(offset, ETHSW_BM_RAM_ADDR_REG);
    SW_WRITE_REG32((BM_RAM_CTRL_BAS | port), ETHSW_BM_RAM_CTRL_REG);

    while((SW_READ_REG32(ETHSW_BM_RAM_CTRL_REG) & BM_RAM_CTRL_BAS))
        ;

    val0 = SW_READ_REG32(ETHSW_BM_RAM_VAL_0_REG);
    val1 = SW_READ_REG32(ETHSW_BM_RAM_VAL_1_REG);
    value = (val1 << 16) | (val0);

    if(is_double){
        ++offset;

        while((SW_READ_REG32(ETHSW_BM_RAM_CTRL_REG) & BM_RAM_CTRL_BAS))
            ;

        SW_WRITE_REG32(offset, ETHSW_BM_RAM_ADDR_REG);
        SW_WRITE_REG32((BM_RAM_CTRL_BAS | port), ETHSW_BM_RAM_CTRL_REG);

        while((SW_READ_REG32(ETHSW_BM_RAM_CTRL_REG) & BM_RAM_CTRL_BAS))
            ;

        val0 = SW_READ_REG32(ETHSW_BM_RAM_VAL_0_REG);
        val1 = SW_READ_REG32(ETHSW_BM_RAM_VAL_1_REG);
        value |= (val1 << 48) | (val0 << 32);
    }

    return value;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static void update_device_stats(unsigned int port)
{
#if 0
    if(in_interrupt()){
        AVMNET_ERR("[%s] in_interrupt()! Abort.\n", __func__);
        dump_stack();
        return;
    }
#endif

    if(down_trylock(&swi_vr9_mutex)){
        AVMNET_INFO("[%s] semaphore locked, deferring stats update\n", __func__);
        return;
    }

    port_stats[port].rx_packets = read_port_counter(port, 0x1f, 0);
    port_stats[port].tx_packets = read_port_counter(port, 0x0c, 0);
    port_stats[port].rx_bytes = read_port_counter(port, 0x24, 1);
    port_stats[port].tx_bytes = read_port_counter(port, 0x0e, 1);

    port_stats[port].rx_crc_errors = read_port_counter(port, 0x21, 0);
    port_stats[port].rx_errors =  port_stats[port].rx_crc_errors;
    port_stats[port].rx_errors += read_port_counter(port, 0x1e, 0);
    port_stats[port].rx_errors += read_port_counter(port, 0x1c, 0);
    port_stats[port].rx_errors += read_port_counter(port, 0x1a, 0);

    port_stats[port].rx_dropped = read_port_counter(port, 0x18, 0);
    port_stats[port].tx_dropped = read_port_counter(port, 0x10, 0);

    port_stats[port].multicast = read_port_counter(port, 0x22, 0);
    //port_stats[port].collisions = read_port_counter(port, 0x18);


    up(&swi_vr9_mutex);

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
struct net_device_stats *avmnet_swi_vr9_get_net_device_stats(struct net_device *dev)
{
    avmnet_device_t **avm_devp = netdev_priv(dev);
    unsigned int mac_nr = 0;

    if((*avm_devp)->mac_module != NULL){
        mac_nr = (*avm_devp)->mac_module->initdata.mac.mac_nr;

        // read stats from switch counters
        update_device_stats(mac_nr);

        // add errors counted here
        port_stats[mac_nr].rx_dropped += (*avm_devp)->device_stats.rx_dropped;
        port_stats[mac_nr].rx_errors += (*avm_devp)->device_stats.rx_errors;
        port_stats[mac_nr].tx_dropped += (*avm_devp)->device_stats.tx_dropped;
        port_stats[mac_nr].tx_errors += (*avm_devp)->device_stats.tx_errors;
    } else {
        AVMNET_ERR("[%s] No MAC-module for device %s\n", __func__, dev->name);
    }

    // FIXME: will return stats for port 0 if no MAC module is found

    return &(port_stats[mac_nr]);
}

static int get_rmon_data(int port)
{
    int i;
    unsigned int val0, val1, data;

    if(in_interrupt()){
        AVMNET_ERR("[%s] in_interrupt()! Abort.\n", __func__);
        dump_stack();
        return -EFAULT;
    }

    if(down_interruptible(&swi_vr9_mutex)){
        AVMNET_WARN("[%s] interrupted while waiting for semaphore\n", __func__);
        return -EFAULT;
    }

    while((SW_READ_REG32(ETHSW_BM_RAM_CTRL_REG) & BM_RAM_CTRL_BAS))
        ;

    for(i = 0; i < RMON_COUNT_SIZE; i++){
        SW_WRITE_REG32(i, ETHSW_BM_RAM_ADDR_REG);
        SW_WRITE_REG32((BM_RAM_CTRL_BAS | port), ETHSW_BM_RAM_CTRL_REG);

        while((SW_READ_REG32(ETHSW_BM_RAM_CTRL_REG) & BM_RAM_CTRL_BAS))
            ;

        val0 = SW_READ_REG32(ETHSW_BM_RAM_VAL_0_REG);
        val1 = SW_READ_REG32(ETHSW_BM_RAM_VAL_1_REG);
        data = (val1 << 16) | (val0);

        rmon_data[port][i] = data;
    }

    up(&swi_vr9_mutex);

    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static int read_rmon_all_show(struct seq_file *seq, void *data __attribute__ ((unused)) )
{
    int i;
    avmnet_module_t *this __attribute__ ((unused));

    this = (avmnet_module_t *) seq->private;

    // fetch current data from RMON tables
    for(i = 0; i < RMON_PORT_SIZE; ++i){
        get_rmon_data(i);
    }

    seq_printf(seq, "RMON Counter for Port:                     MII 0    MII 1    MII 2    MII 3    MII 4    MII 5    MII 6\n");
    seq_printf(seq, "======================                   ======== ======== ======== ======== ======== ======== ========\n");
    for(i = 0; i < RMON_COUNT_SIZE; ++i){
        seq_printf(seq, "%s %08x %08x %08x %08x %08x %08x %08x\n", rmon_names[i],
                   rmon_data[0][i], rmon_data[1][i], rmon_data[2][i],
                   rmon_data[3][i], rmon_data[4][i], rmon_data[5][i],
                   rmon_data[6][i]);
    }

    return 0;
}

static int read_rmon_all_open(struct inode *inode, struct file *file)
{
    avmnet_module_t *this;

    this = (avmnet_module_t *) PDE(inode)->data;

    return single_open(file, read_rmon_all_show, this);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static int mac_table_show(struct seq_file *seq, void *data __attribute__ ((unused)) )
{
    IFX_ETHSW_XWAYFLOW_PCE_TABLE_ENTRY_t pData;
    unsigned int portmap, age, index;

    seq_printf(seq, "MAC table entries:\n");
    index = 0;
    do {
        pData.table = IFX_ETHSW_PCE_MAC_BRIDGE_INDEX;
        pData.table_index = index;

        ifx_ethsw_xwayflow_pce_table_read(NULL, &pData);
        if (pData.valid != 0){
            if(pData.val[1] & 0x1){
                portmap = pData.val[0];
                age = 0;
            } else {
                portmap = (pData.val[0] >> 4) & 0xF;
                age = pData.val[0] & 0xF;
            }

            seq_printf(seq, "%04d: %02x:%02x:%02x:%02x:%02x:%02x Portmap: %04x nFID: %x Age: %03ud\n",
                       pData.table_index,
                       pData.key[2] >> 8,
                       pData.key[2] & 0xFF,
                       pData.key[1] >> 8,
                       pData.key[1] & 0xFF,
                       pData.key[0] >> 8,
                       pData.key[0] & 0xFF,
                       portmap,
                       pData.key[3] & 0x3F,
                       age);
        }

        ++index;
    }while(pData.table_index < IFX_HW_MAC_TABLE_MAX);

    return 0;
}

static int mac_table_open(struct inode *inode, struct file *file)
{
    avmnet_module_t *this;

    this = (avmnet_module_t *) PDE(inode)->data;

    return single_open(file, mac_table_show, this);
}

#ifdef CONFIG_AVM_PA
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static avmnet_device_t* get_avm_dev_from_pid(avm_pid_handle pid)
{
    int i;
    avmnet_device_t **avm_devices = avmnet_hw_config_entry->avm_devices;

    for(i = 0; i < avmnet_hw_config_entry->nr_avm_devices; ++i){
        	if(avm_devices[i]->device && 
               ( avm_devices[i]->device->avm_pa.devinfo.pid_handle == pid ) ) {
            	return avm_devices[i];
        	}
    }
    return NULL;
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static int create_pce_rules(struct avmnet_vr9_pce_session *session)
{
    unsigned int i, val0, val1, counter_val;
    int counter_id;

    IFX_FLOW_PCE_rule_t *rule;
    for(i = 0; i < session->negress; ++i){
        rule = &(session->pce_rules[i]);

        // match ingress port
        rule->pattern.bPortIdEnable = 1;
        rule->pattern.nPortId = session->ingress.mac_nr;


#if 0
        // match ingress MAC
        rule->pattern.bMAC_SrcEnable = 1;
        rule->pattern.nMAC_SrcMask = 0;
        memcpy(&(rule->pattern.nMAC_Src), &(session->ingress.header.h_source), ETH_ALEN);
#endif

        // match egress MAC
        rule->pattern.bMAC_DstEnable = 1;
        rule->pattern.nMAC_DstMask = 0;
        memcpy(&(rule->pattern.nMAC_Dst), &(session->egress[i].header.h_dest), ETH_ALEN);

        // create specific forward portmap for this session
        rule->action.ePortMapAction = IFX_FLOW_PCE_ACTION_PORTMAP_ALTERNATIVE;
        rule->action.nForwardPortMap = (1 << session->egress[i].mac_nr);

        // set up an RMON counter target only for the first egress rule
        // there are 24 counter registers available, so we only set one up
        // if we can find a free register
        if(i == 0){

            // find a counter register not assigned to a PA session
            for(counter_id = 0; counter_id < PA_RMON_COUNTERS; ++counter_id){
                if(rmon_taken[counter_id] < 0)
                    break;
            }

            if(counter_id >= PA_RMON_COUNTERS){
                // no counter available
                session->ingress.counter_id = -1;
            } else {
                // found an available register
                rmon_taken[counter_id] = session->handle;
                session->ingress.counter_id = counter_id;

                // read out and remember current counter value
                while((SW_READ_REG32(ETHSW_BM_RAM_CTRL_REG) & BM_RAM_CTRL_BAS))
                    ;

                // assignable counters start at offset RMON_CNT_OFF (40)
                SW_WRITE_REG32(counter_id + PA_RMON_CNT_OFF, ETHSW_BM_RAM_ADDR_REG);
                SW_WRITE_REG32((BM_RAM_CTRL_BAS | session->ingress.mac_nr), ETHSW_BM_RAM_CTRL_REG);

                while((SW_READ_REG32(ETHSW_BM_RAM_CTRL_REG) & BM_RAM_CTRL_BAS))
                    ;

                val0 = SW_READ_REG32(ETHSW_BM_RAM_VAL_0_REG);
                val1 = SW_READ_REG32(ETHSW_BM_RAM_VAL_1_REG);
                counter_val = (val1 << 16) | (val0);

                session->ingress.counter_prev = counter_val;

                // activate RMON counting
                rule->action.bRMON_Action = 1;
                rule->action.nRMON_Id = counter_id + 1; // nRMON_Id starts at 1
            }
        }

        rule->pattern.bEnable = 1;
    }

    return 0;
}

static int set_pce_rules(struct avmnet_vr9_pce_session *session)
{
    unsigned int i, index;
    int status = AVM_PA_TX_SESSION_ADDED;
    int need_cleanup;

    // add session rules to PCE
    need_cleanup = -1;
    for(i = 0; i < session->negress; ++i){

        // find a free slot in the rules table
        index = 0;
        while(index < IFX_PCE_TBL_SIZE){
            if(pce_table.pce_tbl_used[index] == 0)
                break;

            ++index;
        }

        // no free slot found, clean up and abort
        if(index >= IFX_PCE_TBL_SIZE){
            AVMNET_WARN("[%s] No free slot in PCE table found.\n", __func__);
            status = AVM_PA_TX_ERROR_SESSION;
            need_cleanup = i - 1;

            break;
        }

        // add rule and remember its table index
        session->pce_rules[i].pattern.nIndex = index;
        if(ifx_pce_rule_write(&pce_table, &(session->pce_rules[i])) != 0){
            AVMNET_ERR("[%s] ifx_pce_rule_write() failed! Punting.\n", __func__);
            status = AVM_PA_TX_ERROR_SESSION;
            need_cleanup = i - 1;

            break;
        }
    }

    // if something went wrong while adding a rule, remove all rules
    // added so far
    while(need_cleanup >= 0){
        if(ifx_pce_pattern_delete(&pce_table,
               session->pce_rules[need_cleanup].pattern.nIndex)!= 0)
        {
            AVMNET_ERR("[%s] Removing partial rule-set failed!\n", __func__);
        }

        --need_cleanup;
    }


    return status;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int avmnet_vr9_pce_add_session(struct avm_pa_session *avm_session) {
    unsigned int i, negress;
    int mac_nr;
    int status;
    avmnet_device_t *indev, *outdev;
    struct avmnet_vr9_pce_session *new_session;

    if(avm_session->bsession == NULL){
        AVMNET_DEBUG("[%s] Refusing non-bridging PA session\n", __func__);
        return AVM_PA_TX_ERROR_SESSION;
    }

    indev = get_avm_dev_from_pid(avm_session->ingress_pid_handle);
    if(indev == 0){
        AVMNET_WARN("[%s] Unknown ingress device for pid handle %d\n", __func__, avm_session->ingress_pid_handle);
        return AVM_PA_TX_ERROR_SESSION;
    }

    if( indev->mac_module == NULL ){
        AVMNET_WARN("[%s] ingress device is not a MAC Device %d\n", __func__, avm_session->ingress_pid_handle);
        return AVM_PA_TX_ERROR_SESSION;
    }

    if(down_trylock(&swi_pa_mutex)){
        AVMNET_WARN("[%s] PA mutex taken, aborting.\n", __func__);
        return AVM_PA_TX_ERROR_SESSION;
    }


    AVMNET_DEBUG("[%s] Ingress device: %s\n", __func__, indev->device->name);
    new_session = kzalloc(sizeof(struct avmnet_vr9_pce_session), GFP_KERNEL);
    if(new_session == NULL){
        AVMNET_WARN("[%s] Could not allocate memory for new session.\n", __func__);
        up(&swi_pa_mutex);
        return AVM_PA_TX_ERROR_SESSION;
    }

    status = AVM_PA_TX_SESSION_ADDED;

    new_session->handle = avm_session->session_handle;
    new_session->ingress.mac_nr = indev->mac_module->initdata.mac.mac_nr;

    AVMNET_DEBUG("[%s] Adding new ingress device %s for pid handle %d on port %d\n",
                 __func__, indev->device->name, avm_session->ingress_pid_handle,
                 new_session->ingress.mac_nr);

    memcpy(&(new_session->ingress.header),
           &(avm_session->bsession->ethh),
           sizeof(struct ethhdr));

    negress = 0;
    for(i = 0; i < avm_session->negress; ++i){
        outdev = get_avm_dev_from_pid(avm_session->egress[i].pid_handle);
        if(outdev && outdev->mac_module){
            AVMNET_DEBUG("[%s] Egress device: %s\n", __func__, outdev->device->name);

            mac_nr = outdev->mac_module->initdata.mac.mac_nr;

            AVMNET_DEBUG("[%s] Egress MAC: %d\n", __func__, mac_nr);
            AVMNET_DEBUG("[%s] Adding new egress device %s for pid handle %d on port %d\n",
                         __func__, outdev->device->name, avm_session->ingress_pid_handle, mac_nr);

            new_session->egress[negress].mac_nr = mac_nr;
            memcpy(&(new_session->egress[negress].header),
                   &(avm_session->bsession->ethh),
                   sizeof(struct ethhdr));

            ++negress;
        }else{
            AVMNET_WARN("[%s] Ignoring unknown egress device for pid handle %d\n",
                        __func__, avm_session->ingress_pid_handle);
        }
    }
    new_session->negress = negress;

    if(negress == 0){
        AVMNET_WARN("[%s] No egress ports for session found, aborting\n", __func__);
        kfree(new_session);
        up(&swi_pa_mutex);
        return AVM_PA_TX_ERROR_SESSION;
    }

    create_pce_rules(new_session);
    status = set_pce_rules(new_session);

    AVMNET_DEBUG("[%s] Adding session result: %#x\n", __func__, status);

    if(status == AVM_PA_TX_SESSION_ADDED){
        avm_session->hw_session = new_session;
        list_add_tail(&(new_session->list), &pce_sessions);
    } else {
        kfree(new_session);
    }

    up(&swi_pa_mutex);

    return status;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/

static int unset_pce_rules(struct avmnet_vr9_pce_session *session)
{
    unsigned int i, val0, val1, counter;
    int status = AVM_PA_TX_OK;

    for(i = 0; i < session->negress; ++i){
        if(ifx_pce_pattern_delete(&pce_table, session->pce_rules[i].pattern.nIndex) != 0){
            AVMNET_ERR("[%s] Deleting PCE rule failed!\n", __func__);
            status = AVM_PA_TX_ERROR_SESSION;
        }
    }

    //
    if(session->ingress.counter_id >= 0 && session->ingress.counter_id < PA_RMON_COUNTERS){
        while((SW_READ_REG32(ETHSW_BM_RAM_CTRL_REG) & BM_RAM_CTRL_BAS))
            ;

        SW_WRITE_REG32(session->ingress.counter_id + PA_RMON_CNT_OFF, ETHSW_BM_RAM_ADDR_REG);
        SW_WRITE_REG32((BM_RAM_CTRL_BAS | session->ingress.mac_nr), ETHSW_BM_RAM_CTRL_REG);

        while((SW_READ_REG32(ETHSW_BM_RAM_CTRL_REG) & BM_RAM_CTRL_BAS))
            ;

        val0 = SW_READ_REG32(ETHSW_BM_RAM_VAL_0_REG);
        val1 = SW_READ_REG32(ETHSW_BM_RAM_VAL_1_REG);
        counter = (val1 << 16) | (val0);
        session->ingress.counter_post = counter;

        rmon_taken[session->ingress.counter_id] = -1;

        AVMNET_DEBUG("[%s] Session %u mac_nr: %u pre: %u post:%u\n", __func__, session->handle,
                session->ingress.mac_nr, session->ingress.counter_prev, session->ingress.counter_post);
    }

    return status;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/

int avmnet_vr9_pce_remove_session(struct avm_pa_session *avm_session){

    struct avmnet_vr9_pce_session *pce_session;
    int status;

    AVMNET_DEBUG("[%s] delete session %p", __func__, pce_session);

    pce_session = (struct avmnet_vr9_pce_session *) avm_session->hw_session;
    avm_session->hw_session = NULL;

    if(down_trylock(&swi_pa_mutex)){
        // List of active PA sessions is locked, just mark this one as to
        // be removed and let our heart beat func clean it up
        pce_session->removed = 1;
        return AVM_PA_TX_OK;
    } else {
        status = avmnet_vr9_pce_remove_session_entry(pce_session);
        up(&swi_pa_mutex);
    }

    return status;
}

/*------------------------------------------------------------------------------------------*\
 * free an PA session in the list
 * Must be called with the swi_pa_mutex held!
\*------------------------------------------------------------------------------------------*/
int avmnet_vr9_pce_remove_session_entry(struct avmnet_vr9_pce_session *session)
{
    int status;

    AVMNET_DEBUG("[%s] Freeing Session %p\n", __func__, session);

    list_del(&(session->list));
    status = unset_pce_rules(session);
    kfree(session);

    return status;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static int pa_sessions_show(struct seq_file *seq, void *data __attribute__ ((unused)) )
{
    struct avmnet_vr9_pce_session *session;
    struct vr9_pa_port *port;
    avmnet_device_t *avmdev;
    unsigned int i, val0, val1;
    uint32_t counter;

    if(in_interrupt()){
        AVMNET_ERR("[%s] in_interrupt()! Abort.\n", __func__);
        dump_stack();
        return -EFAULT;
    }

    if(down_interruptible(&swi_pa_mutex)){
        AVMNET_WARN("[%s] Interrupted while waiting for mutex, aborting\n", __func__);

        return -EFAULT;
    }

    seq_printf(seq, "Active PA PCE sessions:\n");

    list_for_each_entry(session, &pce_sessions, list){

        port = &(session->ingress);
        avmdev = mac_nr_to_avm_dev(port->mac_nr);

        counter = 0;
        if(session->ingress.counter_id >= 0 && session->ingress.counter_id < PA_RMON_COUNTERS){
            while((SW_READ_REG32(ETHSW_BM_RAM_CTRL_REG) & BM_RAM_CTRL_BAS))
                ;

            SW_WRITE_REG32(session->ingress.counter_id + PA_RMON_CNT_OFF, ETHSW_BM_RAM_ADDR_REG);
            SW_WRITE_REG32((BM_RAM_CTRL_BAS | session->ingress.mac_nr), ETHSW_BM_RAM_CTRL_REG);

            while((SW_READ_REG32(ETHSW_BM_RAM_CTRL_REG) & BM_RAM_CTRL_BAS))
                ;

            val0 = SW_READ_REG32(ETHSW_BM_RAM_VAL_0_REG);
            val1 = SW_READ_REG32(ETHSW_BM_RAM_VAL_1_REG);
            counter = (val1 << 16) | (val0);

            // check for counter overflow
            if(counter >= session->ingress.counter_prev){
                counter -= session->ingress.counter_prev;
            } else {
                counter = ~(session->ingress.counter_prev - counter);
                ++counter;
            }
        }

        seq_printf(seq, "Session handle: %d Accelerated Packets: %u\n", session->handle, counter);

        seq_printf(seq, "  Ingress MAC: %02x:%02x:%02x:%02x:%02x:%02x HW-Port: %d Dev: %s\n",
                    port->header.h_source[0], port->header.h_source[1], port->header.h_source[2],
                    port->header.h_source[3], port->header.h_source[4], port->header.h_source[5],
                    port->mac_nr, avmdev->device->name);

        for(i = 0; i < session->negress; ++i){
            port = &(session->egress[i]);
            avmdev = mac_nr_to_avm_dev(port->mac_nr);

            seq_printf(seq, "\n");
            seq_printf(seq, "  Egress  MAC: %02x:%02x:%02x:%02x:%02x:%02x HW-Port: %d Dev: %s\n",
                        port->header.h_dest[0], port->header.h_dest[1], port->header.h_dest[2],
                        port->header.h_dest[3], port->header.h_dest[4], port->header.h_dest[5],
                        port->mac_nr, avmdev->device->name);
        }

    }

    up(&swi_pa_mutex);

    return 0;
}

static int pa_sessions_open(struct inode *inode, struct file *file)
{
    avmnet_module_t *this;

    this = (avmnet_module_t *) PDE(inode)->data;

    return single_open(file, pa_sessions_show, this);
}

#endif

