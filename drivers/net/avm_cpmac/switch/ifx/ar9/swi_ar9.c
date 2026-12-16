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

/*------------------------------------------------------------------------------------------*\
 * Driver for the AR9's internal switch. Large parts cannibalized from
 * Lantiq's ifxmips_3port_eth_sw.c
 \*------------------------------------------------------------------------------------------*/

#include <linux/sched.h>
#include <linux/types.h>
#include <linux/list.h>
#include <linux/netdevice.h>
#include <linux/etherdevice.h>
#include <linux/workqueue.h>
#include <ifx_pmu.h>
#include <ifx_rcu.h>
#include <ifx_dma_core.h>
#include <ifx_gpio.h>

#ifdef CONFIG_AVM_PA
#include <linux/avm_pa.h>
#include <linux/avm_pa_hw.h>
#include <linux/avm_pa_intern.h>
#endif

#include <avmnet_module.h>
#include <avmnet_config.h>
#include <avmnet_debug.h>
#include <avmnet_common.h>
#include "swi_ar9.h"
#include "swi_ar9_reg.h"

#if !defined(CONFIG_NAPI_ENABLED) || CONFIG_NAPI_ENABLED == 'n'
#error driver requires NAPI
#endif

#define IFX_TX_TIMEOUT                  (10 * HZ)
#define DMA_TX_BURST_LEN                DMA_BURSTL_4DW
#define DMA_RX_BURST_LEN                DMA_BURSTL_4DW
#define ETH_PKT_BUF_SIZE                1568
#define TANTOS_NAPI_WEIGHT              64
#define MAX_MAC_NR                      2
#define RMON_COUNT_SIZE                 0x28
#define RMON_PORT_SIZE                  0x3
#define MAC_TIMEOUT                     300

#define GPIO_MDIO                       42
#define GPIO_MDC                        43

char *rmon_names[] = {
        "Receive Unicast Packet Count Count      :",
        "Receive Broadcast Packet Count          :",
        "Receive Multicast Packet Count          :",
        "Receive CRC Error Packet Count          :",
        "Receive Undersize Good Packet Count     :",
        "Receive Oversize Good Packet Count      :",
        "Receive Undersize Error Packet Count    :",
        "Receive Good Pause Packet Count         :",
        "Receive Oversize Error Packet Count     :",
        "Receive Align Error Packet Count        :",
        "Filtered Packet Count                   :",
        "Receive Size 64 Packet Count            :",
        "Receive Size 65-127 Packet Count        :",
        "Receive Size 128-255 Packet Count       :",
        "Receive Size 256-511 Packet Count       :",
        "Receive Size 512-1023 Packet Size Count :",
        "Receive Size 1024-Max Packet Size Count :",
        "Transmit Unicast Packet Count           :",
        "Transmit Broadcast Packet Count         :",
        "Transmit Multicast Packet Count         :",
        "Transmit Single Collision Count         :",
        "Transmit Multiple Collision Count       :",
        "Transmit Late Collision Count           :",
        "Transmit Excessive Collision Count      :",
        "Transmit Collision Count                :",
        "Transmit Pause Packet Count             :",
        "Transmit Size 64 Packet Count           :",
        "Transmit Size 65-127 Packet Count       :",
        "Transmit Size 128-255 Packet Count      :",
        "Transmit Size 256-511 Packet Count      :",
        "Transmit Size 512-1023 Packet Count     :",
        "Transmit Size 1024-Max Packet Count     :",
        "Transmit Drop Packet Count              :",
        "Receive Dropped Packet Count            :",
        "Receive Good Byte Count (high)          :",
        "Receive Good Byte Count (low)           :",
        "Receive Bad Byte Count (high)           :",
        "Receive Bad Byte Count (low)            :",
        "Transmit Good Byte Count (high)         :",
        "Transmit Good Byte Count (low)          :", };

static struct dma_device_info *g_dma_device = NULL;
avmnet_device_t *avm_devices[MAX_MAC_NR];
struct net_device_stats port_stats[MAX_MAC_NR];

DECLARE_MUTEX(swi_ar9_mutex);
DECLARE_MUTEX(swi_pa_mutex);

static int write_mdio_sched(unsigned int phyAddr, unsigned int regAddr, unsigned int data);
static unsigned short read_mdio_sched(unsigned int phyAddr, unsigned int regAddr);

static void do_switch_heartbeat(struct work_struct *work);
static int eth_poll(struct napi_struct *napi, int work_to_do);
static int dma_setup_init(void);
static void dma_setup_uninit(void);
static void eth_inactivate_poll(struct dma_device_info* dma_dev);
static void enable_dma_channel(void);
static void disable_dma_channel(void);
static void ifx_eth_rx(struct net_device *dev, int len, struct sk_buff* skb);
static int sw_dma_buffer_free(unsigned char* dataptr, void* opt);
static unsigned char* sw_dma_buffer_alloc(int len, int* byte_offset, void** opt);
static int sw_dma_intr_handler(struct dma_device_info* dma_dev, int status);
static void switch_hw_receive(struct dma_device_info* dma_dev);
static int ifx_select_tx_chan(struct sk_buff *skb, struct net_device *dev);
static int clear_mac_table(void);
static int clear_mac_table_port(unsigned int port);
static int del_mac_entry(struct mac_entry entry);
static int add_mac_entry(struct mac_entry entry);


// functions for proc-files
static int read_rmon_show(struct seq_file *seq, void *data);
static int read_rmon_open(struct inode *inode, struct file *file);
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

static const struct file_operations read_rmon_fops =
{
#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 32)
   .owner   = THIS_MODULE,
#endif
   .open    = read_rmon_open,
   .read    = seq_read,
   .llseek  = seq_lseek,
   .release = seq_release,
};

//#define DUMP_PACKET
#if defined(DUMP_PACKET)
/*
 * \brief    dump skb data
 * \param[in] len length of the data buffer
 * \param[in] pData Pointer to data to dump
 *
 * \return void No Value
 */
static inline void dump_buffer(const char *prefix, char *pData, u32 len){
    unsigned int i;
    if(len > 256)
    len = 256;

    printk("[%s] ", prefix);
    for(i = 0; i < len; i++){
        printk("%2.2x ",(u8)(pData[i]));
        if (i % 16 == 15)
        printk("\n");
    }
    printk("\n");
}
#endif

#ifdef CONFIG_AVM_PA

#define PA_MAC_TABLE_SIZE               512

static int avmnet_ar9_add_session(struct avm_pa_session *avm_session);
static int avmnet_ar9_remove_session(struct avm_pa_session *avm_session);
void avmnet_ar9_remove_session_entry(struct avmnet_ar9_pa_session *session);
static int pa_sessions_open(struct inode *inode, struct file *file);
static int pa_sessions_show(struct seq_file *seq, void *data __attribute__ ((unused)) );

static struct avm_hardware_pa avmnet_ar9_pa = {
        .add_session = avmnet_ar9_add_session,
        .remove_session = avmnet_ar9_remove_session
};

// list of established PA sessions
struct list_head pa_session_list;

// table of entries we made into the switch's MAC table
struct mac_entry pa_mac_table[PA_MAC_TABLE_SIZE];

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

/*
 * Functions for manipulating the switch's MAC table. None of these perform any
 * locking, so they should only be called with the main mutex held.
 */

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/

/*
 * Delete an entry from the switch's MAC table. Entries are identified by
 * MAC address and FID only.
 */
static int del_mac_entry(struct mac_entry entry)
{
    unsigned int addr_ctl0, addr_ctl1, addr_ctl2;
    unsigned int addr_st2;
    int result;

    // prepare values to be written into the registers
    // erase entry with given MAC address and FID
    addr_ctl0 = entry.addr[5]
              | entry.addr[4] << 8
              | entry.addr[3] << 16
              | entry.addr[2] << 24;

    addr_ctl1 = entry.addr[1]
              | entry.addr[0] << 8
              | ADRTB_REG1_FID(entry.fid);

    addr_ctl2 = ADRTB_CMD_ERASE;

    // wait for engine to be ready
    while((addr_st2 = IFX_REG_R32(IFX_AR9_ETH_ADRTB_ST2)) & ADRTB_REG2_BUSY)
        ;

    // execute request
    IFX_REG_W32(addr_ctl0, IFX_AR9_ETH_ADRTB_CTL0);
    IFX_REG_W32(addr_ctl1, IFX_AR9_ETH_ADRTB_CTL1);
    IFX_REG_W32(addr_ctl2, IFX_AR9_ETH_ADRTB_CTL2);

    while((addr_st2 = IFX_REG_R32(IFX_AR9_ETH_ADRTB_ST2)) & ADRTB_REG2_BUSY)
        ;

    AVMNET_DEBUG("[%s] Removing MAC entry %02x:%02x:%02x:%02x:%02x:%02x FID: %x Result: %x\n", __func__, entry.addr[0], entry.addr[1], entry.addr[2], entry.addr[3], entry.addr[4], entry.addr[5], entry.fid, addr_st2);

    result = (addr_st2 & ADRTB_REG2_RSLT_MASK) >> 28;

    return result;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
/*
 * Clear MAC table from entries pointing to a given port
 */
static int clear_mac_table_port(unsigned int port)
{
    struct mac_entry entry;
    unsigned int addr_ctl0, addr_ctl1;
    unsigned int addr_st0, addr_st1, addr_st2;
    int result;

    AVMNET_INFO("[%s] clearing MAC entries for port %d\n", __func__, port);

    // prepare search. Find entries for port
    addr_ctl0 = 0;
    addr_ctl1 = ADRTB_REG1_PMAP_PORT(port);

    do{
        // wait until table search engine is ready
        while(IFX_REG_R32(IFX_AR9_ETH_ADRTB_ST2) & ADRTB_REG2_BUSY)
            ;

        // re-initialize entry pointer
        IFX_REG_W32(ADRTB_CMD_INIT_START, IFX_AR9_ETH_ADRTB_CTL2);

        // wait for completion
        while(IFX_REG_R32(IFX_AR9_ETH_ADRTB_ST2) & ADRTB_REG2_BUSY)
            ;

        // write search criteria and start search
        IFX_REG_W32(addr_ctl0, IFX_AR9_ETH_ADRTB_CTL0);
        IFX_REG_W32(addr_ctl1, IFX_AR9_ETH_ADRTB_CTL1);
        IFX_REG_W32(ADRTB_CMD_SRCH_MAC_PORT, IFX_AR9_ETH_ADRTB_CTL2);

        while((addr_st2 = IFX_REG_R32(IFX_AR9_ETH_ADRTB_ST2)) & ADRTB_REG2_BUSY)
            ;

        // entry found
        if((addr_st2 & ADRTB_REG2_RSLT_MASK) == ADRTB_REG2_RSLT_OK){

            // copy data of found entry into a struct mac_entry
            addr_st0 = IFX_REG_R32(IFX_AR9_ETH_ADRTB_ST0);
            addr_st1 = IFX_REG_R32(IFX_AR9_ETH_ADRTB_ST1);

            entry.addr[5] = addr_st0 & 0xff;
            addr_st0 >>= 8;
            entry.addr[4] = addr_st0 & 0xff;
            addr_st0 >>= 8;
            entry.addr[3] = addr_st0 & 0xff;
            addr_st0 >>= 8;
            entry.addr[2] = addr_st0 & 0xff;

            entry.addr[1] = addr_st1 & 0xff;
            entry.addr[0] = (addr_st1 >> 8) & 0xff;

            entry.fid = (addr_st1 & ADRTB_REG1_FID_MASK) >> 16;

            AVMNET_DEBUG("[%s] Found MAC entry %02x:%02x:%02x:%02x:%02x:%02x FID: %x\n", __func__, entry.addr[0], entry.addr[1], entry.addr[2], entry.addr[3], entry.addr[4], entry.addr[5], entry.fid);

            // delete entry
            result = del_mac_entry(entry);
            AVMNET_DEBUG("[%s] Result of del_mac_entry: %x\n", __func__, result);
        }
    }while((addr_st2 & ADRTB_REG2_RSLT_MASK) == ADRTB_REG2_RSLT_OK);

    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
/*
 * Clear the whole MAC table
 */
static int clear_mac_table(void)
{
    int i;

    for(i = 0; i <= MAX_MAC_NR; ++i){
        clear_mac_table_port(i);
    }

    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
/*
 * Add a MAC entry to the switch's MAC table
 */
static int add_mac_entry(struct mac_entry entry)
{
    int result;
    unsigned int addr_ctl0, addr_ctl1, addr_ctl2;
    unsigned int addr_st2;
    unsigned long flags;

    local_irq_save(flags);

    // wait for table engine to become ready
    while(IFX_REG_R32(IFX_AR9_ETH_ADRTB_ST2) & ADRTB_REG2_BUSY)
        ;

    // re-initialize entry search pointer
    IFX_REG_W32(ADRTB_CMD_INIT_START, IFX_AR9_ETH_ADRTB_CTL2);

    // wait for completion
    while(IFX_REG_R32(IFX_AR9_ETH_ADRTB_ST2) & ADRTB_REG2_BUSY)
        ;

    // first check if a matching entry exists
    addr_ctl0 = entry.addr[5]
                | entry.addr[4] << 8
                | entry.addr[3] << 16
                | entry.addr[2] << 24;

    addr_ctl1 = entry.addr[1]
                | entry.addr[0] << 8
                | ADRTB_REG1_FID(entry.fid);

    addr_ctl2 = ADRTB_CMD_SRCH_MAC_FID;

    IFX_REG_W32(addr_ctl0, IFX_AR9_ETH_ADRTB_CTL0);
    IFX_REG_W32(addr_ctl1, IFX_AR9_ETH_ADRTB_CTL1);
    IFX_REG_W32(addr_ctl2, IFX_AR9_ETH_ADRTB_CTL2);

    while((addr_st2 = IFX_REG_R32(IFX_AR9_ETH_ADRTB_ST2)) & ADRTB_REG2_BUSY)
        ;

    if((addr_st2 & ADRTB_REG2_RSLT_MASK) == ADRTB_REG2_RSLT_OK){
        // matching entry found, we will have to replace it
        addr_ctl2 = ADRTB_CMD_REPLACE;
    }else{
        // no entry found, create new one
        addr_ctl2 = ADRTB_CMD_CREATE;
    }

    // TODO: handle table entry timing out between check and replace operation

    addr_ctl1 |= ADRTB_REG1_PMAP(entry.portmap);

    if(entry.timeout == 0){
        // no timeout -> static entry
        addr_ctl2 |= ADRTB_REG2_INFOT;
    }else{
        // somehow the switch seems to erase entries 7 or 8 seconds too early
        entry.timeout += 8;

        if(entry.timeout > MAC_TIMEOUT){
            entry.timeout = MAC_TIMEOUT;
        }

        addr_ctl2 |= (MAC_TIMEOUT - entry.timeout) & 0x7ff;
    }

    AVMNET_DEBUG("[%s] addr_ctl0: 0x%08x, addr_ctl1: 0x%08x, addr_ctl2: 0x%08x\n", __func__, addr_ctl0, addr_ctl1, addr_ctl2);

    while((addr_st2 = IFX_REG_R32(IFX_AR9_ETH_ADRTB_ST2)) & ADRTB_REG2_BUSY)
        ;

    IFX_REG_W32(addr_ctl0, IFX_AR9_ETH_ADRTB_CTL0);
    IFX_REG_W32(addr_ctl1, IFX_AR9_ETH_ADRTB_CTL1);
    IFX_REG_W32(addr_ctl2, IFX_AR9_ETH_ADRTB_CTL2);

    while((addr_st2 = IFX_REG_R32(IFX_AR9_ETH_ADRTB_ST2)) & ADRTB_REG2_BUSY)
        ;

    AVMNET_DEBUG("[%s] Adding MAC entry %02x:%02x:%02x:%02x:%02x:%02x: FID: %x Portmap: %x Result: %x\n", __func__, entry.addr[0], entry.addr[1], entry.addr[2], entry.addr[3], entry.addr[4], entry.addr[5], entry.fid, entry.portmap, addr_st2);

    result = (addr_st2 & ADRTB_REG2_RSLT_MASK) >> 28;

    local_irq_restore(flags);
    return result;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/

int avmnet_swi_ar9_init(avmnet_module_t *this)
{
    struct avmnet_swi_ar9_context *my_ctx;
    int i, result;

    PPE_DPLUS_PMU_SETUP(IFX_PMU_DISABLE);
    PPE_TOP_PMU_SETUP(IFX_PMU_DISABLE);
    SWITCH_PMU_SETUP(IFX_PMU_DISABLE);

    AVMNET_INFO("{%s} Init on module %s called.\n", __func__, this->name);

    my_ctx = kzalloc(sizeof(struct avmnet_swi_ar9_context), GFP_KERNEL);
    if(my_ctx == NULL){
        AVMNET_ERR("{%s} init of avmnet-module %s failed.\n", __func__, this->name);
        return -ENOMEM;
    }

    this->priv = my_ctx;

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
            // handle error
        }
    }

    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int avmnet_swi_ar9_setup(avmnet_module_t *this)
{
    int i, result;
    unsigned int reg;
    struct avmnet_swi_ar9_context *ctx;
    avmnet_device_t *avm_dev;

    AVMNET_INFO("[%s] Setup on module %s called.\n", __func__, this->name);

    if(g_dma_device != NULL){
        AVMNET_ERR("[%s] AR9 switch already initialized, aborting.\n", __func__);
        return -EFAULT;
    }

    ctx = (struct avmnet_swi_ar9_context *) this->priv;

    /*
     * do cunning setup-stuff
     */

    // set up DMA device
    if(dma_setup_init() != 0){
        AVMNET_ERR("[%s] Failed to set up DMA device\n", __func__);
        return -EFAULT;
    }

    // enable DMA receive channels
    enable_dma_channel();

    PPE_DPLUS_PMU_SETUP(IFX_PMU_ENABLE);
    PPE_TOP_PMU_SETUP(IFX_PMU_ENABLE);
    SWITCH_PMU_SETUP(IFX_PMU_ENABLE);


    /*
     *             !! DO NOT RESET THE SWITCH MODULE !!
     *
     * Resetting the switch module will result in a stuck DMA TX queue
     *
     */

    // reserve pins for MDIO
    if(ifx_gpio_register(IFX_GPIO_MODULE_EXTPHY_MDIO)){
        AVMNET_ERR("[%s]: Could not register GPIO EXTPHY_MDIO\n", __func__);
        return -EFAULT;
    }

    // enable and configure switch
    reg = IFX_REG_R32(IFX_AR9_ETH_GCTL0);
    reg &= ~(GCTL0_MPL_MASK | GCTL0_ATS_MASK);

    reg |= (GCTL0_SE            // enable switch
            | GCTL0_LPE         // enable virtual ports on CPU
            | GCTL0_ATS_300S    // 300 seconds address table entry aging
            | GCTL0_MPL_1522);  // max. frame length

    IFX_REG_W32(reg, IFX_AR9_ETH_GCTL0);

    // TODO: steht so im alten Treiber...
    // RX/TX DLL Bypass ausschalten?
    IFX_REG_W32(0, IFX_RCU_PPE_CONF);

    // Lantiq fix?
    IFX_REG_W32(0x13B, IFX_AR9_ETH_PMAC_RX_IPG);

    // disable MAC on CPU port, disable learning and VLAN processing
    reg = IFX_REG_R32(IFX_AR9_ETH_CTL(2));
    AVMNET_DEBUG("[%s] IFX_AR9_ETH_CTL old: %#08x\n", __func__, reg);
    reg &= ~(PX_CTL_FLP);
    reg |= (PX_CTL_FLD | PX_CTL_LD | PX_CTL_BYPASS);

    AVMNET_DEBUG("[%s] IFX_AR9_ETH_CTL new: %#08x\n", __func__, reg);
    IFX_REG_W32(reg, IFX_AR9_ETH_CTL(2));

    // configure PMAC special headers for CPU port ingress / egress
    reg = IFX_REG_R32(IFX_AR9_ETH_PMAC_HD_CTL);
    AVMNET_DEBUG("[%s] IFX_AR9_ETH_PMAC_HD_CTL old: %#08x\n", __func__, reg);
    reg |= (PMAC_HD_CTL_RXSH | PMAC_HD_CTL_AS | PMAC_HD_CTL_AC);

    AVMNET_DEBUG("[%s] IFX_AR9_ETH_PMAC_HD_CTL new: %#08x\n", __func__, reg);

    IFX_REG_W32(reg, IFX_AR9_ETH_PMAC_HD_CTL);

    // make CPU port default destination for unicast and multicast,
    // enable broadcasts on ports 0, 1, 2
    reg = IFX_REG_R32(IFX_AR9_ETH_DF_PORTMAP_REG);
    reg &= ~(DF_PORTMAP_UP_MASK | DF_PORTMAP_MP_MASK | DF_PORTMAP_BP_MASK);

    reg |= (DF_PORTMAP_UP(2)
            | DF_PORTMAP_MP(2)
            | DF_PORTMAP_BP(0)
            | DF_PORTMAP_BP(1)
            | DF_PORTMAP_BP(2));

    AVMNET_DEBUG("[%s] IFX_AR9_ETH_DF_PORTMAP_REG: %#08x\n", __func__, reg);
    IFX_REG_W32(reg, IFX_AR9_ETH_DF_PORTMAP_REG);

    // set MDC to 1MHz
    reg = IFX_REG_R32(IFX_AR9_ETH_RGMII_CTL);
    reg &= ~(RGMII_CTL_MCS_MASK);
    reg |= 12 << 24; // 25MHz / ((12 + 1) * 2)

    IFX_REG_W32(reg, IFX_AR9_ETH_RGMII_CTL);

    // create lookup table for avm devices by port
    for(i = 0; i < avmnet_hw_config_entry->nr_avm_devices; i++){
        avm_dev = avmnet_hw_config_entry->avm_devices[i];

        if(avm_dev->mac_module && avm_dev->mac_module->initdata.mac.mac_nr < MAX_MAC_NR){
            avm_devices[avm_dev->mac_module->initdata.mac.mac_nr] = avm_dev;
        }else{
            AVMNET_ERR("[%s] Config error: avmnet device %s: no mac module or mac_nr >= MAX_MAC_NR.\n", __func__, avm_dev->device_name);
            BUG();
        }
    }

    for(i = 0; i < this->num_children; ++i){
        result = this->children[i]->setup(this->children[i]);
        if(result != 0){
            AVMNET_ERR("[%s] Setup failed on child %s\n", __func__, this->children[i]->name);
        }
    }

    clear_mac_table();

    // enable MAC on CPU port
    reg = IFX_REG_R32(IFX_AR9_ETH_CTL(2));
    reg &= ~(PX_CTL_FLD);
    reg |= PX_CTL_FLP;

    AVMNET_DEBUG("[%s] IFX_AR9_ETH_CTL new: %#08x\n", __func__, reg);
    IFX_REG_W32(reg, IFX_AR9_ETH_CTL(2));

    // clear RMON counters
    // wait for register to become available
    while(IFX_REG_R32(IFX_AR9_ETH_RMON_CTL) & RMON_CTL_BUSY)
        ;

    IFX_REG_W32((RMON_CTL_CAC_RST | RMON_CTL_BUSY), IFX_AR9_ETH_RMON_CTL);

    avmnet_cfg_register_module(this);
    avmnet_cfg_add_seq_procentry(this, "rmon_counters", &read_rmon_fops);
    avmnet_cfg_add_seq_procentry(this, "mac_table", &mac_table_fops);

    AVMNET_DEBUG("[%s] doing initial poll.\n", __func__);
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
    INIT_LIST_HEAD(&pa_session_list);
    avm_pa_register_hardware_pa(&avmnet_ar9_pa);
    avmnet_cfg_add_seq_procentry(this, "pa_sessions", &pa_sessions_fops);
#endif

    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int avmnet_swi_ar9_exit(avmnet_module_t *this)
{
    struct avmnet_swi_ar9_context *ctx;
    int i, result;

    AVMNET_INFO("{%s} Exit on module %s called.\n", __func__, this->name);

    for(i = 0; i < this->num_children; ++i){
        result = this->children[i]->exit(this->children[i]);
        if(result != 0){
            // handle error
        }
    }

    /*
     * clean up our mess
     */

    // stop DMA channels and unregister from DMA core
    disable_dma_channel();
    dma_setup_uninit();

    //clear heartbeat WQ
    ctx = (struct avmnet_swi_ar9_context *) this->priv;

    cancel_delayed_work_sync(&(ctx->heartbeat.work));
    destroy_workqueue(ctx->heartbeat_wq);

    this->priv = NULL;
    kfree(ctx);

    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int avmnet_swi_ar9_setup_irq(avmnet_module_t *this_modul __attribute__ ((unused)),
                                unsigned int on __attribute__ ((unused)))
{
    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int avmnet_swi_ar9_reg_read(avmnet_module_t *this __attribute__ ((unused)),
                                        unsigned int addr, unsigned int reg)
{
    unsigned int data = 0xFFFF;

    if(in_interrupt()){
        AVMNET_ERR("[%s] in_interrupt()! Abort.\n", __func__);
        dump_stack();
    } else {
        if(down_interruptible(&(swi_ar9_mutex))){
            AVMNET_ERR("[%s] interrupted while trying to lock mutex!\n", __FUNCTION__);
        }else{
            data = read_mdio_sched(addr, reg);
            up(&(swi_ar9_mutex));
        }
    }

    return data;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int avmnet_swi_ar9_reg_write(avmnet_module_t *this __attribute__ ((unused)),
                                unsigned int addr, unsigned int reg, unsigned int val)
{
    unsigned int result = 0;

    if(in_interrupt()){
        AVMNET_ERR("[%s] in_interrupt()! Abort.\n", __func__);
        dump_stack();
        return -EFAULT;
    }

    if(down_interruptible(&(swi_ar9_mutex))){
        AVMNET_ERR("[%s] interrupted while trying to lock mutex!\n", __FUNCTION__);
        result = -EFAULT;
    }else{
        write_mdio_sched(addr, reg, val);
        up(&(swi_ar9_mutex));
    }

    return result;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int avmnet_swi_ar9_lock(avmnet_module_t *this __attribute__ ((unused)) )
{
    if(in_interrupt()){
        AVMNET_ERR("[%s] in_interrupt()! Abort.\n", __func__);
        dump_stack();
        return -EFAULT;
    }

    return down_interruptible(&(swi_ar9_mutex));
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void avmnet_swi_ar9_unlock(avmnet_module_t *this __attribute__ ((unused)) )
{
    up(&(swi_ar9_mutex));
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void avmnet_swi_ar9_status_changed(avmnet_module_t *this, avmnet_module_t *caller)
{
    int i;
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
        AVMNET_ERR("{%s}: module %s: received status_changed from unknown module.\n",
                        __func__, this->name);
        return;
    }

    /*
     * handle status change
     */

    return;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int avmnet_swi_ar9_poll(avmnet_module_t *this __attribute__ ((unused)))
{
    int i, result;

    for(i = 0; i < this->num_children; ++i){
        result = this->children[i]->poll(this->children[i]);
        if(result < 0){
            AVMNET_ERR("Module %s: poll() failed on child %s\n", this->name,
                            this->children[i]->name);
        }
    }

    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int avmnet_swi_ar9_set_status(avmnet_module_t *this __attribute__ ((unused)),
        avmnet_device_t *device_id, avmnet_linkstatus_t status)
{
    avmnet_linkstatus_t old;

    if(device_id != NULL){
        old = device_id->status;

        if(old.Status != status.Status){
            AVMNET_INFO("[%s] status change for device %s\n", __func__, device_id->device_name);
            AVMNET_INFO("[%s] old status: powerup: %x link %x flowctrl: %x duplex: %x speed: %x\n", __func__, old.Details.powerup, old.Details.link, old.Details.flowcontrol, old.Details.fullduplex, old.Details.speed);
            AVMNET_INFO("[%s] new status: powerup: %x link %x flowctrl: %x duplex: %x speed: %x\n", __func__, status.Details.powerup, status.Details.link, status.Details.flowcontrol, status.Details.fullduplex, status.Details.speed);

            device_id->status = status;

            if(device_id->device != NULL){
                if(status.Details.link){
                    netif_carrier_on(device_id->device);
                }else{
                    netif_carrier_off(device_id->device);
                    clear_mac_table_port(device_id->mac_module->initdata.mac.mac_nr);
                }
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
int avmnet_swi_ar9_powerdown(avmnet_module_t *this __attribute__ ((unused)))
{
    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int avmnet_swi_ar9_powerup(avmnet_module_t *this __attribute__ ((unused)))
{
    return 0;
}

static uint64_t read_port_counter(unsigned int port, unsigned int offset)
{
    uint64_t value;

    offset &= RMON_CTL_OFFSET_MASK;
    port = (port << 6) & RMON_CTL_PORTC_MASK;

    // wait for register to become available
    while(IFX_REG_R32(IFX_AR9_ETH_RMON_CTL) & RMON_CTL_BUSY)
        ;

    IFX_REG_W32((RMON_CTL_BUSY | port | offset), IFX_AR9_ETH_RMON_CTL);

    // wait for command to finish
    while(IFX_REG_R32(IFX_AR9_ETH_RMON_CTL) & RMON_CTL_BUSY)
        ;

    value = IFX_REG_R32(IFX_AR9_ETH_RMON_ST);

    // 64 bit register?
    if(offset >= 0x22){
        ++offset;
        value <<= 32;

        IFX_REG_W32((RMON_CTL_BUSY | port | offset), IFX_AR9_ETH_RMON_CTL);

        // wait for command to finish
        while(IFX_REG_R32(IFX_AR9_ETH_RMON_CTL) & RMON_CTL_BUSY)
            ;

        value |= IFX_REG_R32(IFX_AR9_ETH_RMON_ST);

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

    if(down_trylock(&swi_ar9_mutex)){
        AVMNET_INFO("[%s] semaphore locked, deferring stats update\n", __func__);
        return;
    }

    port_stats[port].rx_packets = read_port_counter(port, 0x00);
    port_stats[port].tx_packets = read_port_counter(port, 0x11);
    port_stats[port].rx_bytes = read_port_counter(port, 0x22);
    port_stats[port].tx_bytes = read_port_counter(port, 0x26);

    port_stats[port].rx_crc_errors = read_port_counter(port, 0x03);
    port_stats[port].rx_errors =  port_stats[port].rx_crc_errors;
    port_stats[port].rx_errors += read_port_counter(port, 0x06);
    port_stats[port].rx_errors += read_port_counter(port, 0x08);
    port_stats[port].rx_errors += read_port_counter(port, 0x09);

    port_stats[port].rx_dropped = read_port_counter(port, 0x21);
    port_stats[port].tx_dropped = read_port_counter(port, 0x20);

    port_stats[port].multicast = read_port_counter(port, 0x02);
    port_stats[port].collisions = read_port_counter(port, 0x18);


    up(&swi_ar9_mutex);

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
struct net_device_stats *avmnet_swi_ar9_get_net_device_stats(struct net_device *dev)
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

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static int write_mdio_sched(unsigned int phyAddr, unsigned int regAddr, unsigned int data)
{
    unsigned int reg;

    if(unlikely(in_interrupt())){
        dump_stack();
        return -EFAULT;
    }

    do{
        schedule();
        reg = IFX_REG_R32(IFX_AR9_ETH_MDIO_CTL);
    }while(reg & MDIO_CTL_MBUSY);

    reg = (MDIO_CTL_WD(data)
            | MDIO_CTL_OP_WRITE
            | MDIO_CTL_MBUSY
            | MDIO_CTL_PHYAD_SET(phyAddr)
            | MDIO_CTL_REGAD_SET(regAddr));

    IFX_REG_W32(reg, IFX_AR9_ETH_MDIO_CTL);

    do{
        schedule();
        reg = IFX_REG_R32(IFX_AR9_ETH_MDIO_CTL);
    }while(reg & MDIO_CTL_MBUSY);

    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static unsigned short read_mdio_sched(unsigned int phyAddr, unsigned int regAddr)
{
    unsigned int reg;
    unsigned short data;

    if(unlikely(in_interrupt())){
        dump_stack();
        return 0xffff; // simulate read error
    }

    do{
        schedule();
        reg = IFX_REG_R32(IFX_AR9_ETH_MDIO_CTL);
    }while(reg & MDIO_CTL_MBUSY);

    reg = MDIO_CTL_OP_READ
            | MDIO_CTL_MBUSY
            | MDIO_CTL_PHYAD_SET(phyAddr)
            | MDIO_CTL_REGAD_SET(regAddr);

    IFX_REG_W32(reg, IFX_AR9_ETH_MDIO_CTL);

    do{
        schedule();
        reg = IFX_REG_R32(IFX_AR9_ETH_MDIO_CTL);
    }while(reg & MDIO_CTL_MBUSY);

    data = (IFX_REG_R32(IFX_AR9_ETH_MDIO_DATA) & MDIO_CTL_RD_MASK);

    return data;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void do_switch_heartbeat(struct work_struct *work)
{
    int i, result;
    swi_ar9_heartbeat_work_t *heartbeat;
    avmnet_module_t *this;
    struct avmnet_swi_ar9_context *ctx;

    heartbeat = container_of(to_delayed_work(work), swi_ar9_heartbeat_work_t, work);
    this = heartbeat->this;

    ctx = (struct avmnet_swi_ar9_context *) this->priv;

#ifdef CONFIG_AVM_PA
    // clear any session that has been marked for deletion
    if(down_trylock(&swi_pa_mutex) == 0){
        struct avmnet_ar9_pa_session *session, *next;

        list_for_each_entry_safe(session, next, &pa_session_list, list){
            if(session->removed){
                AVMNET_WARN("[%s] Found removed PA session %d, cleaning up.\n", __func__, session->session_id);
                avmnet_ar9_remove_session_entry(session);
            }
        }

        up(&swi_pa_mutex);
    }
#endif // CONFIG_AVM_PA

    for(i = 0; i < this->num_children; ++i){

        result = this->children[i]->poll(this->children[i]);
        if(result != 0){
            AVMNET_ERR("Module %s: heartbeat poll() failed on child %s\n",
                            this->name, this->children[i]->name);
        }
    }

    queue_delayed_work(ctx->heartbeat_wq, &(ctx->heartbeat.work), CONFIG_HZ);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int avmnet_swi_ar9_ioctl(struct net_device *dev __attribute__ ((unused)),
        struct ifreq *ifr __attribute__ ((unused)), int cmd __attribute__ ((unused)))
{
    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int avmnet_swi_ar9_set_mac_address(struct net_device *dev __attribute__ ((unused)),
        void *p __attribute__ ((unused)))
{
    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int avmnet_swi_ar9_eth_init(struct net_device *dev)
{
    struct avmnet_swi_ar9_eth_priv *priv = NULL;

    AVMNET_INFO("[%s] Called for device %s\n", __func__, dev->name);

    priv = (struct avmnet_swi_ar9_eth_priv *) netdev_priv(dev);

    if(priv == NULL){
        AVMNET_ERR("[%s] No private data in netdev %s\n", __func__, dev->name);
        return -EFAULT;
    }

    if(priv->avm_dev == NULL){
        AVMNET_ERR("[%s] No avmnet_device in netdev %s\n", __func__, dev->name);
        return -EFAULT;
    }

    ether_setup(dev);

    if(avmnet_set_macaddr(priv->avm_dev->external_port_no, dev) < 0){
        AVMNET_ERR("[%s] Setting MAC address for device %s failed\n", __func__, dev->name);
        return -EFAULT;
    }

    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void avmnet_swi_ar9_setup_eth(struct net_device *dev __attribute__ ((unused)) )
{
    AVMNET_INFO("[%s] Called for device %p\n", __func__, dev);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void avmnet_swi_ar9_setup_eth_priv(avmnet_device_t *avm_dev)
{
    struct avmnet_swi_ar9_eth_priv *priv = NULL;
    struct net_device *dev = avm_dev->device;

    AVMNET_INFO("[%s] Called for avm_device %s\n", __func__, avm_dev->device_name);

    priv = netdev_priv(dev);

    if(priv){
        priv->avm_dev = avm_dev;
        priv->mac_nr = avm_dev->mac_module->initdata.mac.mac_nr;
    }else{
        AVMNET_ERR("[%s] ERROR: priv = %p  avm_dev =%p\n", __FUNCTION__, priv, avm_dev);
    }

    netif_napi_add(dev, &(avm_dev->napi), eth_poll, 64);

    return;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
/*
 * This function is called in dma intr handler (DMA RCV_INT interrupt).
 * This function get the data from the DMA device.
 * if the packet is valid then it will send to upper layer based on  criteria.
 * The switch CPU port PMAC status header is enabled, then remove the header and
 * look from which port the packet comes and send to relative network device.
 * if PMAC status header is not enabled, then send the packets eth0 interafce
 */
static void switch_hw_receive(struct dma_device_info* dma_dev)
{
    unsigned char* buf = NULL;
    int len = 0;
    cpu_egress_pkt_header_t eg_pkt_hdr;
    int sourcePortId;
    struct sk_buff *skb = NULL;
    struct net_device *dev;
    avmnet_device_t *avm_dev;

    len = dma_device_read(dma_dev, &buf, (void**) &skb);

    // stolen from cpmac_if.c
    /* invalidate the cache: data written by dma */
    dma_cache_inv((unsigned long) skb->data, len);

#ifdef DUMP_PACKET
    dump_buffer(__FUNCTION__,skb->data, len);
#endif

    if((len >= 0x600) || (len < 64)){
        AVMNET_ERR("[%s]: Packet is too large/small (%d)!!!\n", __func__, len);
        goto rx_err_exit;
    }

    if(skb == NULL){
        AVMNET_ERR("[%s]: Can't restore the Packet !!!\n", __func__);
        goto rx_err_exit;
    }

    /* remove CRC */
    len -= 4;
    if(len > (skb->end - skb->tail)){
        AVMNET_ERR("[%s]: len:%d end:%p tail:%p Err!!!\n", __func__, (len + 4),
                            skb->end, skb->tail);

        goto rx_err_exit;
    }

    skb_put(skb, len);

    len -= 8; /*Remove PMAC to DMA header */
    skb_pull(skb, 8);

    eg_pkt_hdr = *((cpu_egress_pkt_header_t *) (buf + 2));
    sourcePortId = (eg_pkt_hdr.srcPortID) & 0x7;

    if(sourcePortId < MAX_MAC_NR){
        avm_dev = avm_devices[sourcePortId];
        dev = avm_dev->device;
    }else{
        AVMNET_ERR("[%s] Received packet with invalid source port ID: %d\n", __func__,
                            sourcePortId);
        goto rx_err_exit;
    }

    /* Strip potential padding */
    __skb_trim(skb, len);
    skb->ip_summed = CHECKSUM_NONE;

    skb->dev = dev;
    skb->protocol = eth_type_trans(skb, dev);

    ifx_eth_rx(dev, len, skb);
    return;

    rx_err_exit: if(skb)
        dev_kfree_skb_any(skb);

    return;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
/* Trasmit timeout */
void avmnet_swi_ar9_tx_timeout(struct net_device *dev)
{
    struct dma_device_info* dma_dev = g_dma_device;
    struct avmnet_swi_ar9_eth_priv *eth_priv;
    int i;

    AVMNET_ERR("[%s] Transmit timed out on device %s, disabling the dma channel irq\n", __func__, dev->name);

    eth_priv = (struct avmnet_swi_ar9_eth_priv *) netdev_priv(dev);
    if(eth_priv == NULL){
        AVMNET_ERR("[%s] net_device %s contains no priv.\n", __func__, dev->name);
        return;
    }

    eth_priv->avm_dev->device_stats.tx_errors++;

    for(i = 0; i < dma_dev->num_tx_chan; i++){
        dma_dev->tx_chan[i]->disable_irq(dma_dev->tx_chan[i]);
    }

    netif_wake_queue(dev);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
/**
 * Transmit packet over DMA, which comes from the Tx Queue
 * Note: Tx packet based on the interface queue.
 *       if packet comes from eth0, then sendout the packet over Tx DMA channel 0
 *       if packet comes from eth1, then sendout the packet over Tx DMA channel 1
 * refer the function "ifx_select_tx_chan" selection of dma channels
 * if switch CPU port PMAC status header is enabled, then set the status header
 * based on criteria and push the status header infront of header.
 * if head room is not availabe for status header(4-bytes), reallocate the head room
 * and push status header  infront of the header
 */
int avmnet_swi_ar9_start_xmit(struct sk_buff *skb, struct net_device *dev)
{
    int len, rc = NETDEV_TX_OK;
    char *data;
    cpu_ingress_pkt_header_t ig_pkt_hdr;
    struct dma_device_info* dma_dev = g_dma_device;
    struct avmnet_swi_ar9_eth_priv *eth_priv;
    int mac_nr;

    if(skb == NULL){
        AVMNET_ERR("[%s]: Empty skb given!\n", __func__);
        return -EFAULT;
    }

    // get avm_device and find out the device's mac_nr
    eth_priv = (struct avmnet_swi_ar9_eth_priv *) netdev_priv(dev);
    if(eth_priv == NULL){
        AVMNET_ERR("[%s] net_device %s contains no priv.\n", __func__, dev->name);
        return -EFAULT;
    }

    mac_nr = eth_priv->avm_dev->mac_module->initdata.mac.mac_nr;
    if(mac_nr > MAX_MAC_NR){
        AVMNET_ERR("[%s] Configuration error in module %s: mac_nr %#x > MAX_MAC_NR\n",
                       __func__, eth_priv->avm_dev->mac_module->name, mac_nr);
        BUG();
    }

    len = skb->len < ETH_ZLEN ? ETH_ZLEN : skb->len;

#ifdef DUMP_PACKET
    AVMNET_ERR("[%s] skb->len: %d\n", __func__, skb->len);
    dump_buffer("start_xmit-Pre",skb->data, skb->len);
#endif

    memset((void *) &ig_pkt_hdr, 0, sizeof (ig_pkt_hdr));

    ig_pkt_hdr.SPID = 2;        /* source port CPU port */
    ig_pkt_hdr.DPID = mac_nr;   /* destination port */
    ig_pkt_hdr.DIRECT = 1;      /* send direct to port, disable switching */

    if(skb_headroom(skb) >= 4){
        skb_push(skb, 4);
        memcpy(skb->data, (void*)&ig_pkt_hdr, 4);
        len += 4;
    }else{
        struct sk_buff *tmp = skb;
        skb = skb_realloc_headroom(tmp, 4);

        if(tmp){
            dev_kfree_skb_any(tmp);
        }

        if(skb == NULL){
            AVMNET_ERR("[%s]: skb_realloc_headroom failed!!!\n", __func__);
            return -ENOMEM;
        }

        skb_push(skb, 4);
        memcpy(skb->data, &ig_pkt_hdr, 4);
        len += 4;
    }

#ifdef DUMP_PACKET
    AVMNET_ERR("[%s] skb->len: %d\n", __func__, skb->len);
    dump_buffer("start_xmit-Post",skb->data, skb->len);
#endif

    data = skb->data;
    dev->trans_start = jiffies;

    /*select the tx channel*/
    dma_dev->current_tx_chan = ifx_select_tx_chan(skb, dev);

    if(dma_device_write(dma_dev, data, len, skb) != len){
        AVMNET_ERR("[%s] dma_device_write failed.\n", __func__);
        if(skb){
            dev_kfree_skb_any(skb);
        }

        eth_priv->avm_dev->device_stats.tx_dropped++;
        eth_priv->avm_dev->device_stats.tx_errors++;
        rc = NETDEV_TX_BUSY;
    }else{
        eth_priv->avm_dev->device_stats.tx_packets++;
        eth_priv->avm_dev->device_stats.tx_bytes += len;
    }

    return rc;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
/*
 * Select the DMA channel numbers, refer dma_setup_init function
 */
static int ifx_select_tx_chan(struct sk_buff *skb __attribute__ ((unused)),
        struct net_device *dev)
{
    struct avmnet_swi_ar9_eth_priv *priv;

    priv = (struct avmnet_swi_ar9_eth_priv *) netdev_priv(dev);

    return priv->mac_nr;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
/**
 * DMA Pseudo Interrupt handler.
 * This function handle the DMA pseudo interrupts to handle the data packets Rx/Tx over DMA channels
 * It will handle the following interrupts
 *   RCV_INT: DMA receive the packet interrupt,So get from the PPE peripheral
 *   TX_BUF_FULL_INT: TX channel descriptors are not availabe, so, stop the transmission
 *                    and enable the Tx channel interrupt.
 *   TRANSMIT_CPT_INT: Tx channel descriptors are availabe and resume the transmission and
 *                     disable the Tx channel interrupt.
 */
int sw_dma_intr_handler(struct dma_device_info* dma_dev, int status)
{
    avmnet_device_t *avm_dev;
    int i;

    switch(status){
    case RCV_INT:
        switch_hw_receive(dma_dev);
        break;
    case TX_BUF_FULL_INT:
        for(i = 0; i < MAX_MAC_NR; ++i){
            avm_dev = avm_devices[i];
            if(avm_dev && avm_dev->device){
                netif_stop_queue(avm_dev->device);
            }
        }

        for(i = 0; i < dma_dev->num_tx_chan; ++i){
            if((dma_dev->tx_chan[i])->control == IFX_DMA_CH_ON){
                dma_dev->tx_chan[i]->enable_irq(dma_dev->tx_chan[i]);
            }
        }
        break;
    case TRANSMIT_CPT_INT:
        for(i = 0; i < dma_dev->num_tx_chan; ++i){
            dma_dev->tx_chan[i]->disable_irq(dma_dev->tx_chan[i]);
        }

        for(i = 0; i < MAX_MAC_NR; ++i){
            avm_dev = avm_devices[i];
            if(avm_dev && avm_dev->device){
                netif_wake_queue(avm_dev->device);
            }
        }
        break;
    }

    return IFX_SUCCESS;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
/*
 * Allocates the buffer for ethernet packet.
 * This function is invoke when DMA callback function to be called
 * to allocate a new buffer for Rx packets.
 */
unsigned char* sw_dma_buffer_alloc(int len __attribute__ ((unused)), int* byte_offset,
        void** opt)
{
    unsigned char *buffer = NULL;
    struct sk_buff *skb = NULL;
    int offset = 0;
    int dma_burst_len = g_dma_device->rx_burst_len << 2;

    *byte_offset = 2; /* for reserving 2 bytes in skb buffer, so, set offset 2 bytes infront of data pointer */
    skb = dev_alloc_skb(ETH_PKT_BUF_SIZE + dma_burst_len);

    if(skb == NULL){
        AVMNET_ERR("[%s]: Buffer allocation failed.\n", __func__);
        return NULL;
    }

    if(likely(skb)){
        if(((u32) skb->data & (dma_burst_len - 1)) != 0){
            offset = ~((u32) skb->data + (dma_burst_len - 1)) & (dma_burst_len - 1);
        }

        if(offset != 0){
            buffer = (unsigned char *) (skb->data + offset);
            skb_reserve(skb, offset);
        }else{
            buffer = (unsigned char*) (skb->data);
        }

        skb_reserve(skb, 2);
        *(int*) opt = (int) skb;
    }

    return buffer;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
/* Free skb buffer
 * This function frees a buffer previously allocated by the DMA buffer
 * alloc callback function.
 */
int sw_dma_buffer_free(unsigned char* dataptr, void* opt)
{
    struct sk_buff *skb = NULL;

    if(opt == NULL){
        if(dataptr){
            kfree(dataptr);
        }
    }else{
        skb = (struct sk_buff*) opt;
        if(skb){
            dev_kfree_skb_any(skb);
        }
    }

    return IFX_SUCCESS;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
/*
 * Send the packet to netwrok rx queue, used by  switch_hw_receive function
 */
static void ifx_eth_rx(struct net_device *dev, int len, struct sk_buff* skb)
{
    int rx_res;
    struct avmnet_swi_ar9_eth_priv *eth_priv;

    len = skb->len;
    rx_res = NET_RX_DROP;

    if(netif_running(dev)){
        rx_res = netif_receive_skb(skb);
    }

    eth_priv = (struct avmnet_swi_ar9_eth_priv *) netdev_priv(dev);
    if(rx_res == NET_RX_DROP){
        eth_priv->avm_dev->device_stats.rx_dropped++;
    }else{
        eth_priv->avm_dev->device_stats.rx_packets++;
        eth_priv->avm_dev->device_stats.rx_bytes += len;
    }
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
/*
 * Turn On RX DMA channels
 */
static void enable_dma_channel(void)
{
    struct dma_device_info* dma_dev = g_dma_device;
    int i;

    for(i = 0; i < dma_dev->max_rx_chan_num; i++){
        if((dma_dev->rx_chan[i])->control == IFX_DMA_CH_ON){
            dma_dev->rx_chan[i]->open(dma_dev->rx_chan[i]);
        }
    }
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
/*
 * Turn Off RX DMA channels
 */
static void disable_dma_channel()
{
    struct dma_device_info* dma_dev = g_dma_device;
    int i;

    for(i = 0; i < dma_dev->max_rx_chan_num; i++){
        dma_dev->rx_chan[i]->close(dma_dev->rx_chan[i]);
    }
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
/** This function scheduled from upper layer when the NAPI is enabled*/
static int eth_poll(struct napi_struct *napi, int budget)
{
    avmnet_device_t *avm_dev;
    struct dma_device_info* dma_dev = g_dma_device;
    int work_done = 0;

    avm_dev = container_of(napi, avmnet_device_t, napi);

    if(netif_running(avm_dev->device)){
        dma_device_poll(dma_dev, budget, &work_done);
    }

    return work_done;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static void eth_activate_poll(struct dma_device_info* dma_dev __attribute__ ((unused)))
{
    avmnet_device_t *avm_dev;
    int i;

    for(i = 0; i < MAX_MAC_NR; ++i){
        avm_dev = avm_devices[i];
        if(avm_dev && netif_running(avm_dev->device)){
            if(napi_schedule_prep(&(avm_dev->napi))){
                __napi_schedule(&(avm_dev->napi));
            }
        }
    }
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static void eth_inactivate_poll(struct dma_device_info* dma_dev __attribute__ ((unused)))
{
    avmnet_device_t *avm_dev;
    int i;

    for(i = 0; i < MAX_MAC_NR; ++i){
        avm_dev = avm_devices[i];
        if(avm_dev && netif_running(avm_dev->device)){
            napi_complete(&(avm_dev->napi));
        }
    }
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
/** Register with DMA device core driver */
static int dma_setup_init(void)
{
    int i, ret;

    // even with multiple instances, we would all use the same DMA device
    // make sure it is only configured once
    if(g_dma_device != NULL){
        return 0;
    }

    g_dma_device = dma_device_reserve("PPE");
    if(!g_dma_device){
        AVMNET_ERR("[%s]: Reserved with DMA core driver failed!!!\n", __func__);
        return -ENODEV;
    }

    g_dma_device->buffer_alloc = &sw_dma_buffer_alloc;
    g_dma_device->buffer_free = &sw_dma_buffer_free;
    g_dma_device->intr_handler = &sw_dma_intr_handler;
    g_dma_device->num_rx_chan = 4;
    g_dma_device->num_tx_chan = 2;
    g_dma_device->tx_burst_len = DMA_TX_BURST_LEN;
    g_dma_device->rx_burst_len = DMA_RX_BURST_LEN;
    g_dma_device->tx_endianness_mode = IFX_DMA_ENDIAN_TYPE3;
    g_dma_device->rx_endianness_mode = IFX_DMA_ENDIAN_TYPE3;
    /*g_dma_device->port_packet_drop_enable   = IFX_DISABLE;*/

    for(i = 0; i < g_dma_device->num_rx_chan; i++){
        g_dma_device->rx_chan[i]->packet_size = ETH_PKT_BUF_SIZE;
        g_dma_device->rx_chan[i]->control = IFX_DMA_CH_ON;
    }

    for(i = 0; i < g_dma_device->num_tx_chan; i++){
        /* TODO: Modify with application requirement
         * eth0 -->DMA Tx channel 0, eth1 --> DMA Tx channel 1
         */
        if((i == 0) || (i == 1)){
            g_dma_device->tx_chan[i]->control = IFX_DMA_CH_ON;
        }else{
            g_dma_device->tx_chan[i]->control = IFX_DMA_CH_OFF;
        }
    }

    g_dma_device->activate_poll = eth_activate_poll;
    g_dma_device->inactivate_poll = eth_inactivate_poll;

    ret = dma_device_register(g_dma_device);
    if(ret != IFX_SUCCESS){
        AVMNET_ERR("[%s]: Register with DMA core driver Failed!!!\n", __func__);
    }

    return ret;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static void dma_setup_uninit(void)
{
    struct dma_device_info* dma_dev = g_dma_device;

    if(dma_dev){
        dma_device_unregister(dma_dev);
        dma_device_release(dma_dev);
    }
}

#ifdef CONFIG_AVM_PA
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static avmnet_device_t* get_avm_dev_from_pid(avm_pid_handle pid)
{
    avmnet_device_t *avmdev;
    int i;

    i = 0;
    avmdev = NULL;
    while(i < MAX_MAC_NR){
        if(pid == avm_devices[i]->device->avm_pa.devinfo.pid_handle){
            avmdev = avm_devices[i];
            break;
        }
        ++i;
    }

    return avmdev;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/

static int add_pa_mac_entry(struct mac_entry entry)
{
    int i, found_idx, free_idx, used_idx;
    unsigned int updated;

    found_idx = -1;
    free_idx = -1;
    used_idx = -1;

    // find either matching entry or first free slot in our MAC table
    // TODO: maybe use some hashing scheme rather than linear search
    for(i = 0; i < PA_MAC_TABLE_SIZE; ++i){
        /*
         * check for stale entries.
         * This can happen if adding an entry in add_session() fails after
         * one entry has already been added. The session is reported as
         * failed to the PA, so it won't call remove_session() for it. We
         * can safely set its refCount to zero, as the entry in the switch's
         *  MAC table will have expired already
         */
        if((pa_mac_table[i].refCount > 0)
            && (pa_mac_table[i].endtime > 0)
            && time_is_before_jiffies(pa_mac_table[i].endtime + (10 * HZ)))
        {
            AVMNET_WARN("[%s] Stale entry found for MAC %02x:%02x:%02x:%02x:%02x:%02x\n",
                         __func__, entry.addr[0], entry.addr[1], entry.addr[2],
                                   entry.addr[3], entry.addr[4], entry.addr[5]);

            pa_mac_table[i].refCount = 0;
        }

        if(pa_mac_table[i].refCount > 0
           && memcmp(&(entry.addr[0]), &(pa_mac_table[i].addr), ETH_ALEN) == 0)
        {
            // valid entry for MAC found
            found_idx = i;
            break;
        }

        if(free_idx < 0 && pa_mac_table[i].refCount == 0){
            // first free slot in table found, remember it for later
            free_idx = i;
        }
    }

    if(found_idx >= 0){
        // there is already a valid entry for this address. Update it if needed
        // and increase reference counter

        updated = 0;
        used_idx = found_idx;
        ++pa_mac_table[found_idx].refCount;

        if(pa_mac_table[found_idx].endtime > 0
           && time_after(entry.endtime, pa_mac_table[found_idx].endtime))
        {
            pa_mac_table[found_idx].endtime = entry.endtime;
            updated = 1;
        }

        // does the new portmap contain ports not already in the old portmap?
        if((entry.portmap ^ pa_mac_table[found_idx].portmap) & entry.portmap){
            pa_mac_table[found_idx].portmap |= entry.portmap;
            updated = 1;
        }

    }else if(free_idx >= 0){
        pa_mac_table[free_idx] = entry;
        pa_mac_table[free_idx].refCount = 1;
        used_idx = free_idx;
        updated = 1;
    }else{
        AVMNET_WARN("[%s] No previous entry for MAC %02x:%02x:%02x:%02x:%02x:%02x found and no slot free\n",
                     __func__, entry.addr[0], entry.addr[1], entry.addr[2],
                               entry.addr[3], entry.addr[4], entry.addr[5]);

        return -EFAULT;
    }

    if(updated){
        if(pa_mac_table[used_idx].endtime > 0){
            // calculate timeout. Borderline case of integer underflow will be
            // handled by max. timeout in add_mac_entry()
            // TODO: handle jiffies wrap-around
            pa_mac_table[used_idx].timeout = (pa_mac_table[used_idx].endtime - jiffies) / HZ;
        }else{
            // timeout of zero creates static entry
            pa_mac_table[used_idx].timeout = 0;
        }

        add_mac_entry(pa_mac_table[used_idx]);
    }

    return used_idx;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/

static int avmnet_ar9_add_session(struct avm_pa_session *avm_session)
{
    unsigned int i, negress;
    int mac_nr;
    int status, tbl_idx;
    avmnet_device_t *indev, *outdev;
    struct avmnet_ar9_pa_session *new_session;
    struct mac_entry entry;

    if(avm_session->bsession == NULL){
        AVMNET_DEBUG("[%s] Refusing non-bridging PA session.\n", __func__);
        return AVM_PA_TX_ERROR_SESSION;
    }

    indev = get_avm_dev_from_pid(avm_session->ingress_pid_handle);
    if(indev == NULL){
        AVMNET_WARN("[%s] Unknown ingress device for pid handle %d.\n", __func__, avm_session->ingress_pid_handle);
        return AVM_PA_TX_ERROR_SESSION;
    }

    // see if someone else is working with the PA session list and
    // bail out if it is locked
    if(down_trylock(&swi_pa_mutex)){
        AVMNET_ERR("[%s] PA session list is locked, aborting.", __func__);
        return AVM_PA_TX_ERROR_SESSION;
    }

    AVMNET_DEBUG("[%s] Ingress device: %s\n", __func__, indev->device->name);
    new_session = kzalloc(sizeof(struct avmnet_ar9_pa_session), GFP_KERNEL);
    if(new_session == NULL){
        AVMNET_ERR("[%s] Could not allocate memory for new session.\n", __func__);
        up(&swi_pa_mutex);
        return AVM_PA_TX_ERROR_SESSION;
    }

    status = AVM_PA_TX_SESSION_ADDED;

    new_session->ingress.mac_nr = indev->mac_module->initdata.mac.mac_nr;
    new_session->session_id = avm_session->session_handle;
    new_session->pa_session = avm_session;

    AVMNET_DEBUG("[%s] Adding new ingress device %s for session %d, pid handle %d on mac_nr %d\n",
                 __func__, indev->device->name, avm_session->session_handle,
                 avm_session->ingress_pid_handle, new_session->ingress.mac_nr);

    memcpy(&(new_session->ingress.header),
           &(avm_session->bsession->ethh),
           sizeof(struct ethhdr));

    negress = 0;
    for(i = 0; i < avm_session->negress; ++i){
        outdev = get_avm_dev_from_pid(avm_session->egress[i].pid_handle);
        if(outdev){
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
        // this may happen if we are asked to accelerate a session across an
        // interface we don't own
        AVMNET_WARN("[%s] No egress ports for session found, aborting\n", __func__);
        kfree(new_session);
        up(&swi_pa_mutex);
        return AVM_PA_TX_ERROR_SESSION;
    }

#if 0 // only accelerate in egress direction
    memcpy(entry.addr, new_session->ingress.header.h_source, sizeof(entry.addr));
    entry.portmap = (1 << new_session->ingress.port) & 0xff;
    entry.fid = 0;
    entry.endtime = jiffies + avm_session->timeout;
    entry.endtime += HZ; // give the PA an extra second to call remove_session()

    tbl_idx = add_pa_mac_entry(entry);
    AVMNET_DEBUG("[%s] Adding ingress %d at mac_idx: %#x\n", __func__, i, tbl_idx);
    if(tbl_idx >= 0 && tbl_idx < PA_MAC_TABLE_SIZE){
        new_session->ingress.mac_tbl_idx = tbl_idx;
    } else {
        AVMNET_WARN("[%s] invalid mac_idx!\n", __func__);
        status = AVM_PA_TX_ERROR_SESSION;
    }
#endif

    // add a MAC table entry for each egress MAC.
    i = 0;
    while(status != AVM_PA_TX_ERROR_SESSION && i < new_session->negress){
        memcpy(entry.addr, new_session->egress[i].header.h_dest, sizeof(entry.addr));
        entry.portmap = (1 << new_session->egress[i].mac_nr) & 0xff;
        entry.fid = 0;
        entry.endtime = jiffies + avm_session->timeout;
        entry.endtime += HZ; // give the PA an extra second to call remove_session()

        tbl_idx = add_pa_mac_entry(entry);
        AVMNET_DEBUG("[%s] Adding egress %d at mac_idx: %#x\n", __func__, i, tbl_idx);
        if(tbl_idx >= 0 && tbl_idx < PA_MAC_TABLE_SIZE){
            new_session->egress[i].mac_tbl_idx = tbl_idx;
        } else {
            AVMNET_WARN("[%s] invalid mac_idx!\n", __func__);
            status = AVM_PA_TX_ERROR_SESSION;
        }

        ++i;
    }

    if(status == AVM_PA_TX_SESSION_ADDED){
        INIT_LIST_HEAD(&(new_session->list));
        list_add_tail(&(new_session->list), &pa_session_list);
        avm_session->hw_session = new_session;
    }else{
        /*
         * TODO: there is no easy way to handle a failed session entry attempt.
         * If adding one of the egress entries fails, we can't just remove all
         * the entries we have added so far. There might be other sessions using
         * one of these MAC addresses, and removing those would break them.
         * The clean way would be to scan all other sessions, remove only those
         * entries unique to the failed session request, and update the timeout
         * values on the others.
         * Since I'm a lazy bum, we'll just let automatic aging take care of
         * this entries in the switch's MAC table and check for stale entries
         * in our MAC table whenever a new entry is added.
         */
        avm_session->hw_session = NULL;
        kfree(new_session);
    }

    up(&swi_pa_mutex);

    return status;

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/

static int avmnet_ar9_remove_pa_port(struct ar9_pa_port *port, unsigned int is_ingress)
{
    unsigned char *addr, *entry;

    /*
     * Check whether table index is valid and the entry is really the
     * MAC we are looking for
     *
     * Yes, I'm paranoid...
     */
    if(is_ingress){
        addr = port->header.h_source;
    }else{
        addr = port->header.h_dest;
    }

    if(port->mac_tbl_idx < 0 || port->mac_tbl_idx >= PA_MAC_TABLE_SIZE){
        AVMNET_ERR("[%s] Invalid table index (%d) for MAC %02x:%02x:%02x:%02x:%02x:%02x.\n",
                    __func__, port->mac_tbl_idx, addr[0], addr[1], addr[2],
                                                 addr[3], addr[4], addr[5]);

        return -EFAULT;
    }

    entry = pa_mac_table[port->mac_tbl_idx].addr;
    if(memcmp(addr, entry, ETH_ALEN) != 0){
        AVMNET_ERR("[%s] Wrong index for MAC %02x:%02x:%02x:%02x:%02x:%02x.\n",
                    __func__, addr[0], addr[1], addr[2],
                              addr[3], addr[4], addr[5]);
        AVMNET_ERR("[%s] MAC at table index %d: %02x:%02x:%02x:%02x:%02x:%02x.\n",
                    __func__, port->mac_tbl_idx, entry[0], entry[1], entry[2],
                                                 entry[3], entry[4], entry[5]);

        return -EFAULT;
    }

    // decrease reference count for entry and remove the address from switch
    // when it reaches 0
    if(pa_mac_table[port->mac_tbl_idx].refCount > 0){
        --pa_mac_table[port->mac_tbl_idx].refCount;

        if(pa_mac_table[port->mac_tbl_idx].refCount == 0){
            del_mac_entry(pa_mac_table[port->mac_tbl_idx]);
        }
    }else{
        // this should not happen
        AVMNET_ERR("[%s] RefCount for MAC %02x:%02x:%02x:%02x:%02x:%02x is 0!\n",
                    __func__, addr[0], addr[1], addr[2],
                              addr[3], addr[4], addr[5]);
    }

    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/

static int avmnet_ar9_remove_session(struct avm_pa_session *avm_session)
{
    struct avmnet_ar9_pa_session *session;

    AVMNET_DEBUG("[%s] delete session %d", __func__, avm_session->session_handle);

    if(avm_session->hw_session == NULL){
        AVMNET_ERR("[%s] invalid hw_session pointer in avm_session %d\n", __func__,  avm_session->session_handle);
        return AVM_PA_TX_ERROR_SESSION; //FIXME
    }

    session = (struct avmnet_ar9_pa_session *) avm_session->hw_session;
    avm_session->hw_session = NULL;

    if(down_trylock(&swi_pa_mutex)){
        // List of active PA sessions is locked, just mark this one as to
        // be removed and let our heart beat func clean it up
        session->removed = 1;
        return AVM_PA_TX_OK;
    } else {
        avmnet_ar9_remove_session_entry(session);
        up(&swi_pa_mutex);
    }

    return AVM_PA_TX_OK;
}

/*------------------------------------------------------------------------------------------*\
 * free an PA session in the list
 * Must be called with the swi_pa_mutex held!
\*------------------------------------------------------------------------------------------*/
void avmnet_ar9_remove_session_entry(struct avmnet_ar9_pa_session *session)
{
    unsigned int i;

    list_del(&(session->list));

    // remove MAC address entries from switch and free session data
    AVMNET_DEBUG("[%s] Freeing Session %d\n", __func__, session->session_id);

    #if 0 // only accelerate in egress direction
    avmnet_ar9_remove_pa_port(&(session->ingress), 1);
    #endif

    for(i = 0; i < session->negress; ++i){
        avmnet_ar9_remove_pa_port(&(session->egress[i]), 0);
    }

    kfree(session);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static int pa_sessions_show(struct seq_file *seq, void *data __attribute__ ((unused)) )
{
    struct avmnet_ar9_pa_session *session;
    struct ar9_pa_port *port;
    avmnet_device_t *avmdev;
    unsigned int i;

    if(in_interrupt()){
        AVMNET_ERR("[%s] in_interrupt()! Abort.\n", __func__);
        dump_stack();
        return -EFAULT;
    }

    if(down_interruptible(&swi_pa_mutex)){
        AVMNET_WARN("[%s] Interrupted while waiting for mutex, aborting\n", __func__);

        return -EFAULT;
    }

    seq_printf(seq, "Active PA sessions:\n");

    list_for_each_entry(session, &pa_session_list, list){

        port = &(session->ingress);
        avmdev = get_avm_dev_from_pid(session->pa_session->ingress_pid_handle);

        seq_printf(seq, "\n");
        seq_printf(seq, "Session handle: %d\n", session->session_id);

        seq_printf(seq, "  Ingress MAC: %02x:%02x:%02x:%02x:%02x:%02x HW-Port: %d Dev: %s\n",
                    port->header.h_source[0], port->header.h_source[1], port->header.h_source[2],
                    port->header.h_source[3], port->header.h_source[4], port->header.h_source[5],
                    port->mac_nr, avmdev->device->name);

        for(i = 0; i < session->negress; ++i){
            port = &(session->egress[i]);
            avmdev = get_avm_dev_from_pid(session->pa_session->egress[i].pid_handle);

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

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static int read_rmon_show(struct seq_file *seq, void *data __attribute__ ((unused)) )
{
    int i;
    unsigned int index, portindex;
    unsigned int counters[RMON_PORT_SIZE][RMON_COUNT_SIZE];
    avmnet_module_t *this __maybe_unused__;

    if(in_interrupt()){
        AVMNET_ERR("[%s] in_interrupt()! Abort.\n", __func__);
        dump_stack();
        return -EFAULT;
    }

    this = (avmnet_module_t *) seq->private;

    if(down_interruptible(&swi_ar9_mutex)){

        AVMNET_ERR("[%s] interrupted while waiting for semaphore\n", __func__);

        return -EFAULT;
    }

    // wait for register to become available
    while(IFX_REG_R32(IFX_AR9_ETH_RMON_CTL) & RMON_CTL_BUSY)
        ;

    portindex = 0;
    do{
        // configure for incremental read
        IFX_REG_W32((RMON_CTL_CAC_PORT_CNT | RMON_CTL_BUSY | (portindex << 6)),
                    IFX_AR9_ETH_RMON_CTL);

        // trigger read sequence
        IFX_REG_R32(IFX_AR9_ETH_RMON_ST);

        index = 0;
        do{
            // wait for next value to become available
            while(IFX_REG_R32(IFX_AR9_ETH_RMON_CTL) & RMON_CTL_BUSY)
                ;

            // read counter value
            counters[portindex][index] = IFX_REG_R32(IFX_AR9_ETH_RMON_ST);

            ++index;
        }while(index < RMON_COUNT_SIZE);

        ++portindex;
    }while(portindex < RMON_PORT_SIZE);
    up(&swi_ar9_mutex);

    seq_printf(seq, "RMON counter for Port:                     Port 0   Port 1   Port 2\n");
    seq_printf(seq, "======================                    ======== ======== ========\n");
    for(i = 0; i < RMON_COUNT_SIZE; ++i){
        seq_printf(seq, "%s %08x %08x %08x\n", rmon_names[i], counters[0][i], counters[1][i], counters[2][i]);
    }

    return 0;
}

static int read_rmon_open(struct inode *inode, struct file *file)
{
    avmnet_module_t *this;

    this = (avmnet_module_t *) PDE(inode)->data;

    return single_open(file, read_rmon_show, this);
}



static int mac_table_show(struct seq_file *seq, void *data __attribute__ ((unused)) )
{
    struct mac_entry entry;
    unsigned int addr_ctl0, addr_ctl1;
    unsigned int addr_st0, addr_st1, addr_st2;
    int i;
    avmnet_module_t *this __maybe_unused__;

    if(in_interrupt()){
        AVMNET_ERR("[%s] in_interrupt()! Abort.\n", __func__);
        dump_stack();
        return -EFAULT;
    }

    this = (avmnet_module_t *) seq->private;

    if(down_interruptible(&swi_ar9_mutex)){

        AVMNET_ERR("[%s] interrupted while waiting for semaphore\n", __func__);

        return -EFAULT;
    }

    seq_printf(seq, "MAC table entries:\n");

    for(i = 0; i < 3; ++i){
        addr_ctl0 = 0;
        addr_ctl1 = ADRTB_REG1_PMAP_PORT(i);

        while(IFX_REG_R32(IFX_AR9_ETH_ADRTB_ST2) & ADRTB_REG2_BUSY)
            ;

        IFX_REG_W32(ADRTB_CMD_INIT_START, IFX_AR9_ETH_ADRTB_CTL2);

        do{
            while(IFX_REG_R32(IFX_AR9_ETH_ADRTB_ST2) & ADRTB_REG2_BUSY)
                ;

            IFX_REG_W32(addr_ctl0, IFX_AR9_ETH_ADRTB_CTL0);
            IFX_REG_W32(addr_ctl1, IFX_AR9_ETH_ADRTB_CTL1);
            IFX_REG_W32(ADRTB_CMD_SRCH_MAC_PORT, IFX_AR9_ETH_ADRTB_CTL2);

            while((addr_st2 = IFX_REG_R32(IFX_AR9_ETH_ADRTB_ST2)) & ADRTB_REG2_BUSY)
                ;

            if((addr_st2 & ADRTB_REG2_RSLT_MASK) == ADRTB_REG2_RSLT_OK){
                addr_st0 = IFX_REG_R32(IFX_AR9_ETH_ADRTB_ST0);
                addr_st1 = IFX_REG_R32(IFX_AR9_ETH_ADRTB_ST1);

                // copy data of found entry into a struct mac_entry
                addr_st0 = IFX_REG_R32(IFX_AR9_ETH_ADRTB_ST0);
                addr_st1 = IFX_REG_R32(IFX_AR9_ETH_ADRTB_ST1);

                entry.addr[5] = addr_st0 & 0xff;
                addr_st0 >>= 8;
                entry.addr[4] = addr_st0 & 0xff;
                addr_st0 >>= 8;
                entry.addr[3] = addr_st0 & 0xff;
                addr_st0 >>= 8;
                entry.addr[2] = addr_st0 & 0xff;

                entry.addr[1] = addr_st1 & 0xff;
                entry.addr[0] = (addr_st1 >> 8) & 0xff;

                entry.fid = (addr_st1 & ADRTB_REG1_FID_MASK) >> 16;
                entry.portmap = (addr_st1 & ADRTB_REG1_PMAP_MASK) >> 20;

                if(addr_st2 & ADRTB_REG2_INFOT){
                    entry.timeout = 0;
                }else{
                    entry.timeout = addr_st2 & ADRTB_REG2_ITAT_MASK;
                }

                seq_printf(seq, "Port %d: %02x:%02x:%02x:%02x:%02x:%02x FID: 0x%02x, PMAP: 0x%02x, Age: %d\n",
                           i, entry.addr[0], entry.addr[1], entry.addr[2],
                              entry.addr[3], entry.addr[4], entry.addr[5],
                              entry.fid, entry.portmap, entry.timeout);
            }
        }while((addr_st2 & ADRTB_REG2_RSLT_MASK) == ADRTB_REG2_RSLT_OK);
    }

    up(&swi_ar9_mutex);

    return 0;
}

static int mac_table_open(struct inode *inode, struct file *file)
{
    avmnet_module_t *this;

    this = (avmnet_module_t *) PDE(inode)->data;

    return single_open(file, mac_table_show, this);
}


