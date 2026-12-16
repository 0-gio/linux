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

#include <avmnet_debug.h>
#include <avmnet_module.h>
#include <avmnet_config.h>
#include <mdio_reg.h>
#include <switch_api/ifxmips_sw_reg.h>

#include <switch_api/gphy_fw.h>
#if defined(CONFIG_GPHY_DRIVER)
#error AVM-Treiber kollidiert mit IFX-Treiber
#else
#include <switch_api/gphy_fw_ge.h>
#include <switch_api/gphy_fw_fe.h>
#endif

#undef INFINEON_CPU
#if (defined(CONFIG_VR9) || defined(CONFIG_AR9) || defined(CONFIG_AR10))
#define INFINEON_CPU
#include <ifx_gpio.h>
#endif

// #include <switch_api/gphy_fw_fe.h>
// #include <switch_api/gphy_fw_ge.h>
#include <ifx_pmu.h>
#include <ifx_rcu.h>
#include <ifx_regs.h>
#include <linux/crc32.h>
#include "phy_11G.h"

// "real" name for register not in include file
#ifndef GFMDIO_ADD
#define GFMDIO_ADD IFX_RCU_USB_AFE_CFG_2B
#endif

#if defined(CONFIG_VR9)
#define NUM_GPHYS 2
#elif defined(CONFIG_AR10)
#define NUM_GPHYS 3
#else
#define NUM_GPHYS 0
#endif

#define BAD_SNR_LIMIT  3 // threshold below which we consider SNR too low
#define MAX_SNR_COUNT  5 // number of bad SNR readings before we restart auto-negotiation

enum rst_type {
    rst_on,
    rst_off,
    rst_pulse
};

//#define DEBUG_11G_FIRWMWARE_LOAD 1

#if defined(CONFIG_VR9) || defined(CONFIG_AR10)
static int load_firmware(avmnet_module_t *this);
#endif

static int set_config(avmnet_module_t *this);

static int phy_reg_open(struct inode *inode, struct file *file);
static int phy_reg_show(struct seq_file *seq, void *data __attribute__ ((unused)) );
static ssize_t phy_reg_write(struct file *filp, const char __user *buff, size_t len, loff_t *offset);

static void reset_phy(avmnet_module_t *this, enum rst_type type);

static const struct file_operations phy_reg_fops =
{
#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 32)
   .owner   = THIS_MODULE,
#endif
   .open    = phy_reg_open,
   .read    = seq_read,
   .write   = phy_reg_write,
   .llseek  = seq_lseek,
   .release = seq_release,
};

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int avmnet_phy_11G_init(avmnet_module_t *this)
{
    struct avmnet_phy_11G_context *my_ctx;
    int i, result;

    AVMNET_INFO("[%s] Init on module %s called.\n", __func__, this->name);

    my_ctx = kzalloc(sizeof(struct avmnet_phy_11G_context), GFP_KERNEL);
    if(my_ctx == NULL){
        AVMNET_ERR("[%s] init of avmnet-module %s failed.\n", __func__, this->name);
        return -ENOMEM;
    }

    this->priv = my_ctx;

#if defined(INFINEON_CPU)
    if(this->initdata.phy.flags & AVMNET_CONFIG_FLAG_RESET){
        if(ifx_gpio_pin_reserve(this->initdata.phy.reset, IFX_GPIO_MODULE_EXTPHY_RESET)){
            AVMNET_ERR("[%s] ERROR request resource gpio %d\n", __FUNCTION__, this->initdata.phy.reset);
            kfree(my_ctx);
            return -EIO;
        }

        ifx_gpio_dir_out_set(this->initdata.phy.reset, IFX_GPIO_MODULE_EXTPHY_RESET);
        ifx_gpio_altsel0_clear(this->initdata.phy.reset, IFX_GPIO_MODULE_EXTPHY_RESET);
        ifx_gpio_altsel1_clear(this->initdata.phy.reset, IFX_GPIO_MODULE_EXTPHY_RESET);
        ifx_gpio_open_drain_set(this->initdata.phy.reset, IFX_GPIO_MODULE_EXTPHY_RESET);
        ifx_gpio_pudsel_set(this->initdata.phy.reset, IFX_GPIO_MODULE_EXTPHY_RESET);
        ifx_gpio_puden_clear(this->initdata.phy.reset, IFX_GPIO_MODULE_EXTPHY_RESET);
    }
#endif

    // put PHY into reset
//    AVMNET_WARN("[%s] %s: mdio-control(before reset):%x \n", __func__, this->name, MDIO_READ(MDIO_CONTROL) );
    reset_phy(this, rst_on);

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
int avmnet_phy_11G_setup(avmnet_module_t *this)
{
    int i, result;
    struct avmnet_phy_11G_context *ctx;

    ctx = (struct avmnet_phy_11G_context *) this->priv;

    AVMNET_INFO("[%s] Setup on module %s called.\n", __func__, this->name);

    /*
     * do cunning setup-stuff
     */

    init_MUTEX(&(ctx->mutex));

    // default configuration
    ctx->config.advertise = (ADVERTISED_TP
                             | ADVERTISED_Autoneg
                             | ADVERTISED_Pause
                             | ADVERTISED_Asym_Pause
                             | ADVERTISED_10baseT_Half
                             | ADVERTISED_10baseT_Full
                             | ADVERTISED_100baseT_Half
                             | ADVERTISED_100baseT_Full);

    if(this->initdata.phy.flags & AVMNET_CONFIG_FLAG_PHY_GBIT){
        ctx->config.advertise |= (ADVERTISED_1000baseT_Half
                                  | ADVERTISED_1000baseT_Full);
    }

    ctx->config.autoneg = AUTONEG_ENABLE;
    ctx->config.port = PORT_TP;
    ctx->config.mdi = ETH_TP_MDI;
    ctx->config.speed = SPEED_100;


#if defined(CONFIG_VR9) || defined(CONFIG_AR10)
    // firmware for internal phys has to be loaded -
    // before reset is released for the first time
    // otherwise phy might hang!

    if(this->initdata.phy.flags & AVMNET_CONFIG_FLAG_INTERNAL){
        GPHY_PMU_SETUP(IFX_PMU_ENABLE);
        mdelay(100);

        load_firmware(this);
    }
#endif

    // get PHY out of reset
    reset_phy(this, rst_off);

    mdelay(200);

    AVMNET_WARN("[%s] %s: mdio-control(after reset removed):%x \n", __func__, this->name, MDIO_READ(MDIO_CONTROL) );

    /*
     * check for hanging PHY.
     * PHY should be out of reset by now. If it still does not respond to MDIO reads,
     * reset it again up to three times.
     */
    i = 0;
    while(MDIO_READ(MDIO_CONTROL) == 0xffff){

        if(i >= 3){
            AVMNET_ERR("[%s] Giving up on hanging PHY %s.\n", __func__, this->name);
            panic("[%s] Giving up on hanging PHY %s.\n", __func__, this->name);
            return -EFAULT;
        }

        AVMNET_WARN("[%s] Hanging PHY %s detected, trying to reset it.\n", __func__, this->name);
        reset_phy(this, rst_on);
        mdelay(200);

#if defined(CONFIG_VR9) || defined(CONFIG_AR10)
        if(this->initdata.phy.flags & AVMNET_CONFIG_FLAG_INTERNAL){
			printk("[%s] Re-Loading firmware into phy 0x%x\n", __func__, this->initdata.phy.mdio_addr);
			load_firmware(this);
			mdelay(200);
		}
#endif // defined(CONFIG_VR9) || defined(CONFIG_AR10)

        reset_phy(this, rst_off);
        mdelay(200);

        ++i;
    }

    MDIO_WRITE(MDIO_CONTROL, (MDIO_CONTROL_RESET | MDIO_CONTROL_AUTONEG_ENABLE));

    /* Check certain FW version. Only enable compatibility */
    if(MDIO_READ(MDIO_PHY_ID1) == 0x0302
       && MDIO_READ(MDIO_PHY_ID2) == 0x60d1
       && (MDIO_READ(PHY11G_FWV) & 0x7FFF) >= 0x20A)
    {
        AVMNET_INFO("[%s] Setting compatibility bit\n", __func__);
        /* The following 4 MMD Register accesses are required to set the Compatibility bit for GPHYv1.4 and later */
        MDIO_WRITE(MDIO_MMD_CTRL, 0x001F);
        /* make an MMD access to internal registers */
        mdelay(10);
        MDIO_WRITE(MDIO_MMD_ADDR, 0x01FF);
        /* Address of the internal register */
        mdelay(10);
        MDIO_WRITE(MDIO_MMD_CTRL, 0x401F);
        /* Make a Data Access to it */
        mdelay(10);
        MDIO_WRITE(MDIO_MMD_ADDR, 0x0001);
        /* Set the Compatibility Bit */
        mdelay(10);
        MDIO_WRITE(0x0014, 0x8106);
        /*--- Undokumentiertes lantiq feature (sticky) ---*/
        mdelay(10);
        MDIO_WRITE(MDIO_MMD_CTRL, 0x9000);
        /*--- Reset, Enable Autoneg ---*/
        mdelay(30);
    }

    /*--- disable EEE Autoneg ---*/
    MDIO_WRITE(MDIO_MMD_ADDR, 0x0007);
    mdelay(10);
    MDIO_WRITE(MDIO_MMD_CTRL, 0x003C);
    mdelay(10);
    MDIO_WRITE(MDIO_MMD_ADDR, 0x4007);
    mdelay(10);
    MDIO_WRITE(MDIO_MMD_CTRL, 0x0);
    mdelay(10);

    /*--- Setup mdio master slave behavior, autoneg features ---*/
    MDIO_WRITE(MDIO_MASTER_SLAVE_CTRL, MDIO_MASTER_SLAVE_CTRL_MSPT);
    mdelay(30);

    /*--- PHY Optimierung: WRITE MDIO.PHY.TPGDATA=0x0100 ---*/
    MDIO_WRITE(0x1D, 0x0100);

    set_config(this);

    for(i = 0; i < this->num_children; ++i){
        result = this->children[i]->setup(this->children[i]);
        if(result != 0){
            AVMNET_WARN("Module %s: setup() failed on child %s\n", this->name, this->children[i]->name);
        }
    }

    avmnet_cfg_register_module(this);

    avmnet_cfg_add_seq_procentry(this, "mdio_regs", &phy_reg_fops); // cannot be done before avmnet_cfg_register_module

    this->powerdown(this);

    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int avmnet_phy_11G_exit(avmnet_module_t *this)
{
    int i, result;

    AVMNET_INFO("[%s] Init on module %s called.\n", __func__, this->name);

    for(i = 0; i < this->num_children; ++i){
        result = this->children[i]->exit(this->children[i]);
        if(result != 0){
            AVMNET_WARN("Module %s: exit() failed on child %s\n", this->name, this->children[i]->name);
        }
    }

    /*
     * clean up our mess
     */

    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int avmnet_phy_11G_setup_irq(avmnet_module_t *this, unsigned int on)
{
    unsigned int irqmask = 0;
    int result;

    /*
     * register 11GIMASK (0x19) bits:
     * 15   + Wake-On-LAN
     * 14   + Master-Slave Resolution Error
     * 13   - Next Page Received
     * 12   - Next Page Transmitted
     * 11   + Auto Negotiation Error
     * 10   + Auto Negotiation Complete
     * 9-6  - Reserved
     * 5    + Link Speed Auto-Downshift
     * 4    + MDI Polarity Change
     * 3    - MDIX Change
     * 2    + Duplex Mode Change
     * 1    + Link-Speed Change
     * 0    + Link-State Change
     */
    if(on){
        // enable interrupt on link state change 
        irqmask = PHY11G_IMASK_WOL
                  | PHY11G_IMASK_MSRE
                  | PHY11G_IMASK_ANE
                  | PHY11G_IMASK_ANC
                  | PHY11G_IMASK_ADSC
                  | PHY11G_IMASK_MDIPC
                  | PHY11G_IMASK_DXMC
                  | PHY11G_IMASK_LSPC
                  | PHY11G_IMASK_LSTC;
    }

    result = MDIO_WRITE(PHY11G_IMASK, irqmask);

    return result;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int avmnet_phy_11G_reg_read(avmnet_module_t *this __attribute__ ((unused)),
                                       unsigned int addr __attribute__ ((unused)),
                                       unsigned int reg __attribute__ ((unused)))
{
    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int avmnet_phy_11G_reg_write(avmnet_module_t *this __attribute__ ((unused)),
                                unsigned int addr __attribute__ ((unused)),
                                unsigned int reg __attribute__ ((unused)),
                                unsigned int val __attribute__ ((unused)))
{
    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int avmnet_phy_11G_lock(avmnet_module_t *this __attribute__ ((unused)))
{
    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void avmnet_phy_11G_unlock(avmnet_module_t *this __attribute__ ((unused)))
{
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void avmnet_phy_11G_status_changed(avmnet_module_t *this, avmnet_module_t *caller)
{
    int i;
    // struct avmnet_phy_11G_context *my_ctx = (struct avmnet_phy_11G_context *) this->priv;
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
static avmnet_linkstatus_t get_status(avmnet_module_t *this)
{
    unsigned int phy_ctrl, phy_status, phy_speed, phy_perf;
    avmnet_linkstatus_t status = { .Status = 0 };
    struct avmnet_phy_11G_context *ctx;

    ctx = (struct avmnet_phy_11G_context *) this->priv;

    down(&(ctx->mutex));

    // first check if PHY is powered up
    phy_ctrl = MDIO_READ(MDIO_CONTROL);
    if(!(phy_ctrl & MDIO_CONTROL_POWERDOWN)){
        status.Details.powerup = 1;

        phy_status = MDIO_READ(MDIO_STATUS);

        /*
         * Check for SNR degradation
         */
        if((phy_status & MDIO_STATUS_LINK) && ctx->config.autoneg == AUTONEG_ENABLE){
            phy_perf = MDIO_READ(PHY11G_PHYPERF);
            phy_perf &= PHY11G_PHYPERF_SNR;
            phy_perf >>= 4;

            // check if SNR < 3
            if(phy_perf < BAD_SNR_LIMIT){
                ++(ctx->snr_counter);

                // restart auto-negotiation if we have seen bad SNR values
                // BAD_SNR_LIMIT times in a row
                if(ctx->snr_counter >= MAX_SNR_COUNT){
                    AVMNET_ERR("[%s] SNR degradation detected, restarting auto-negotiation.\n", __func__);
                    MDIO_WRITE(MDIO_CONTROL, phy_ctrl | MDIO_CONTROL_AUTONEG_RESTART);
                    mdelay(5);
                    phy_status = MDIO_READ(MDIO_STATUS);
                    ctx->snr_counter = 0;
                }
            } else {
                // SNR is fine, reset the bad readings counter
                ctx->snr_counter = 0;
            }
        }

        phy_speed = MDIO_READ(PHY11G_MIISTAT);

        // Check for link. If auto-negotiation is enabled, also check that
        // negotiation has finished
        if((phy_status & MDIO_STATUS_LINK)
                && (ctx->config.autoneg == AUTONEG_DISABLE
                        || (phy_status & MDIO_STATUS_AUTONEG_COMPLETE))){
            status.Details.link = 1;

            /*
             * Bits in 11GMIISTAT (0x18) :
             * 15-6     reserved
             * 5-4      Flow control: 0 none, 1 TX, 2 RX, 3 RXTX
             * 3        Duplex: 0 off, 1 on
             * 2        Resolved Energy efficient mode: 0 off, 1 on
             * 1-0      Speed: 0 10MBit, 1 100MBit, 2 1000MBit, 3 undefined/reserved 
             */
            if(phy_speed & PHY11G_MIISTAT_RX)
                status.Details.flowcontrol |= AVMNET_LINKSTATUS_FC_RX;

            if(phy_speed & PHY11G_MIISTAT_TX)
                status.Details.flowcontrol |= AVMNET_LINKSTATUS_FC_TX;

            status.Details.fullduplex = (phy_speed & PHY11G_MIISTAT_DPX) ? 1 : 0;
            status.Details.speed = phy_speed & PHY11G_MIISTAT_SPEED;
        }

    }

    up(&(ctx->mutex));

    return status;
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int avmnet_phy_11G_poll(avmnet_module_t *this)
{
    int result;
    avmnet_linkstatus_t status;

    status = get_status(this);

    result = this->parent->set_status(this->parent, this->device_id, status);
    if(result < 0){
        AVMNET_ERR("[%s] setting status for device %s failed.\n", __func__, this->device_id->device_name);
    }

    return result;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int avmnet_phy_11G_set_status(avmnet_module_t *this, avmnet_device_t *device_id,
                                avmnet_linkstatus_t status)
{
    return this->parent->set_status(this->parent, device_id, status);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int avmnet_phy_11G_powerdown(avmnet_module_t *this)
{
    unsigned int phyCtrl;
    struct avmnet_phy_11G_context *ctx;

    ctx = (struct avmnet_phy_11G_context *) this->priv;

    down(&(ctx->mutex));

    phyCtrl = MDIO_READ(MDIO_CONTROL);
    phyCtrl |= (MDIO_CONTROL_POWERDOWN | MDIO_CONTROL_ISOLATE);

    MDIO_WRITE(MDIO_CONTROL, phyCtrl);

    up(&(ctx->mutex));

    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int avmnet_phy_11G_powerup(avmnet_module_t *this)
{
    unsigned int phyCtrl;
    struct avmnet_phy_11G_context *ctx;

    ctx = (struct avmnet_phy_11G_context *) this->priv;

    down(&(ctx->mutex));

    phyCtrl = MDIO_READ(MDIO_CONTROL);

    if(phyCtrl & (MDIO_CONTROL_POWERDOWN | MDIO_CONTROL_ISOLATE)){
        phyCtrl &= ~(MDIO_CONTROL_POWERDOWN | MDIO_CONTROL_ISOLATE);

        MDIO_WRITE(MDIO_CONTROL, phyCtrl);
    }

    up(&(ctx->mutex));

    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int avmnet_phy_11G_ethtool_get_settings(avmnet_module_t *this, struct ethtool_cmd *cmd)
{
    avmnet_linkstatus_t status;
    unsigned int phyCtrl, phyAdv, phyGCtrl, phyStat1;

    status = get_status(this);

    cmd->supported = (SUPPORTED_10baseT_Half
                      | SUPPORTED_10baseT_Full
                      | SUPPORTED_100baseT_Half
                      | SUPPORTED_100baseT_Full
                      | SUPPORTED_Autoneg
                      | SUPPORTED_TP
                      | SUPPORTED_Asym_Pause
                      | SUPPORTED_Pause);

    if(this->initdata.phy.flags & AVMNET_CONFIG_FLAG_PHY_GBIT){
        cmd->supported |= (SUPPORTED_1000baseT_Half
                           | SUPPORTED_1000baseT_Full);
    }

    cmd->advertising = 0;

    phyCtrl = MDIO_READ(MDIO_CONTROL);
    phyAdv = MDIO_READ(MDIO_AUTONEG_ADV);
    phyGCtrl = MDIO_READ(MDIO_MASTER_SLAVE_CTRL);
    phyStat1 = MDIO_READ(PHY11G_PHYSTAT1);
    if(phyCtrl & MDIO_CONTROL_AUTONEG_ENABLE){
        cmd->autoneg = AUTONEG_ENABLE;

        if(phyAdv & MDIO_AUTONEG_ADV_10BT_HDX){
            cmd->advertising |= ADVERTISED_10baseT_Half;
        }

        if(phyAdv & MDIO_AUTONEG_ADV_10BT_FDX){
            cmd->advertising |= ADVERTISED_10baseT_Full;
        }

        if(phyAdv & MDIO_AUTONEG_ADV_100BT_HDX){
            cmd->advertising |= ADVERTISED_100baseT_Half;
        }

        if(phyAdv & MDIO_AUTONEG_ADV_100BT_FDX){
            cmd->advertising |= ADVERTISED_100baseT_Full;
        }

        if(phyAdv & MDIO_AUTONEG_ADV_10BT_HDX){
            cmd->advertising |= ADVERTISED_10baseT_Half;
        }

        if(phyGCtrl & MDIO_MASTER_SLAVE_CTRL_ADV_HD){
            cmd->advertising |= ADVERTISED_1000baseT_Half;
        }

        if(phyGCtrl & MDIO_MASTER_SLAVE_CTRL_ADV_FD){
            cmd->advertising |= ADVERTISED_1000baseT_Full;
        }

        if(phyAdv & MDIO_AUTONEG_ADV_PAUSE_ASYM){
            cmd->advertising |= ADVERTISED_Asym_Pause;
        }

        if(phyAdv & MDIO_AUTONEG_ADV_PAUSE_SYM){
            cmd->advertising |= ADVERTISED_Pause;
        }

        cmd->advertising |= (ADVERTISED_TP | ADVERTISED_Autoneg);
    }else{
        cmd->autoneg = AUTONEG_DISABLE;
    }

    cmd->port = PORT_TP;
    cmd->phy_address = this->initdata.phy.mdio_addr;

    if(status.Details.link){
        switch(status.Details.speed){
        case 0:
            cmd->speed = SPEED_10;
            break;
        case 1:
            cmd->speed = SPEED_100;
            break;
        case 2:
            cmd->speed = SPEED_1000;
            break;
        default:
            cmd->speed = -1;
            break;
        }

        if(status.Details.fullduplex){
            cmd->duplex = DUPLEX_FULL;
        }else{
            cmd->duplex = DUPLEX_HALF;
        }

        if(phyStat1 & (PHY11G_PHYSTAT1_MDICD | PHY11G_PHYSTAT1_MDIAB)){
            cmd->eth_tp_mdix = ETH_TP_MDI_X;
        }else{
            cmd->eth_tp_mdix = ETH_TP_MDI;
        }
    }else{
        cmd->speed = -1;
        cmd->duplex = -1;
        cmd->eth_tp_mdix = ETH_TP_MDI_INVALID;
    }

    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int avmnet_phy_11G_ethtool_set_settings(avmnet_module_t *this, struct ethtool_cmd *cmd)
{
    struct avmnet_phy_11G_context *ctx;
    __u32 advertising;

    ctx = (struct avmnet_phy_11G_context *) this->priv;

    // refuse GBit settings if not in GBit mode
    if(!(this->initdata.phy.flags & AVMNET_CONFIG_FLAG_PHY_GBIT)){
        if(cmd->autoneg == AUTONEG_ENABLE){
            if(cmd->advertising & (ADVERTISED_1000baseT_Half | ADVERTISED_1000baseT_Full)){
                return -EINVAL;
            }
        } else if(cmd->speed == SPEED_1000){
               return -EINVAL;
        }
    }

    down(&(ctx->mutex));

    if(cmd->autoneg == AUTONEG_ENABLE){
        advertising = cmd->advertising;
        advertising |= (ctx->config.advertise & (ADVERTISED_Pause | ADVERTISED_Asym_Pause));
        ctx->config.advertise = advertising;
        ctx->config.autoneg = AUTONEG_ENABLE;
    }else{
        ctx->config.speed = cmd->speed;
        ctx->config.duplex = cmd->duplex;
        ctx->config.autoneg = AUTONEG_DISABLE;
    }

    up(&(ctx->mutex));

    return set_config(this);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static int set_config(avmnet_module_t *this)
{
    struct avmnet_phy_11G_context *ctx;
    unsigned int phyCtrl, phyAdv, phyGCtrl;

    ctx = (struct avmnet_phy_11G_context *) this->priv;

    down(&(ctx->mutex));

    phyCtrl = MDIO_READ(MDIO_CONTROL);
    phyCtrl &= ~(MDIO_CONTROL_RESET
                 | MDIO_CONTROL_AUTONEG_ENABLE
                 | MDIO_CONTROL_AUTONEG_RESTART
                 | MDIO_CONTROL_FULLDUPLEX
                 | MDIO_CONTROL_SPEEDSEL_MSB
                 | MDIO_CONTROL_SPEEDSEL_LSB);

    phyAdv = MDIO_READ(MDIO_AUTONEG_ADV);
    phyAdv &= ~(MDIO_AUTONEG_ADV_SPEED_MASK
                | MDIO_AUTONEG_ADV_PAUSE_SYM
                | MDIO_AUTONEG_ADV_PAUSE_ASYM);

    phyGCtrl = MDIO_READ(MDIO_MASTER_SLAVE_CTRL);
    phyGCtrl &= ~(MDIO_MASTER_SLAVE_CTRL_ADV_FD | MDIO_MASTER_SLAVE_CTRL_ADV_HD);

    if(ctx->config.advertise & ADVERTISED_10baseT_Half){
        phyAdv |= MDIO_AUTONEG_ADV_10BT_HDX;
    }
    if(ctx->config.advertise & ADVERTISED_10baseT_Full){
        phyAdv |= MDIO_AUTONEG_ADV_10BT_FDX;
    }
    if(ctx->config.advertise & ADVERTISED_100baseT_Half){
        phyAdv |= MDIO_AUTONEG_ADV_100BT_HDX;
    }
    if(ctx->config.advertise & ADVERTISED_100baseT_Full){
        phyAdv |= MDIO_AUTONEG_ADV_100BT_FDX;
    }

    if(this->initdata.phy.flags & AVMNET_CONFIG_FLAG_PHY_GBIT){
        if(ctx->config.advertise & ADVERTISED_1000baseT_Half){
            phyGCtrl |= MDIO_MASTER_SLAVE_CTRL_ADV_HD;
        }
        if(ctx->config.advertise & ADVERTISED_1000baseT_Full){
            phyGCtrl |= MDIO_MASTER_SLAVE_CTRL_ADV_FD;
        }
    }

    if(ctx->config.advertise & ADVERTISED_Asym_Pause){
        phyAdv |= MDIO_AUTONEG_ADV_PAUSE_ASYM;
    }
    if(ctx->config.advertise & ADVERTISED_Pause){
        phyAdv |= MDIO_AUTONEG_ADV_PAUSE_SYM;
    }

    switch(ctx->config.speed){
    case SPEED_10:
        // bits already cleared
        break;
    case SPEED_100:
        phyCtrl |= MDIO_CONTROL_SPEEDSEL_LSB;
        break;
    case SPEED_1000:
        if(this->initdata.phy.flags & AVMNET_CONFIG_FLAG_PHY_GBIT){
            phyCtrl |= MDIO_CONTROL_SPEEDSEL_MSB;
        } else {
            AVMNET_ERR("[%s] Can not set GBit speed, Phy %s is configured for FE.\n", __func__, this->name);
        }
        break;
    default:
        // default to 10MBit
        break;
    }

    if(ctx->config.duplex){
        phyCtrl |= MDIO_CONTROL_FULLDUPLEX;
    }

    if(ctx->config.autoneg == AUTONEG_ENABLE){
        phyCtrl |= MDIO_CONTROL_AUTONEG_ENABLE;
        phyCtrl |= MDIO_CONTROL_AUTONEG_RESTART;
    }

    AVMNET_ERR("[%s] phyCtrl: 0x%04x phyAdv: 0x%04x phyGCtrl: 0x%04x\n", __func__, phyCtrl, phyAdv, phyGCtrl);

    MDIO_WRITE(MDIO_AUTONEG_ADV, phyAdv);
    MDIO_WRITE(MDIO_MASTER_SLAVE_CTRL, phyGCtrl);
    MDIO_WRITE(MDIO_CONTROL, phyCtrl);

    up(&(ctx->mutex));

    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
u32 avmnet_phy_11G_ethtool_get_link(avmnet_module_t *this)
{
    avmnet_linkstatus_t status;

    status = get_status(this);

    return status.Details.link;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void avmnet_phy_11G_ethtool_get_pauseparam(avmnet_module_t *this, struct ethtool_pauseparam *param)
{
    struct avmnet_phy_11G_context *ctx;
    avmnet_linkstatus_t status;

    ctx = (struct avmnet_phy_11G_context *) this->priv;

    status = get_status(this);

    if(ctx->config.autoneg){
        param->autoneg = AUTONEG_ENABLE;
    } else {
        param->autoneg = AUTONEG_DISABLE;
    }

    if(status.Details.flowcontrol & 0x1){
        param->rx_pause = 1;
    }

    if(status.Details.flowcontrol & 0x2){
        param->tx_pause = 1;
    }
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int avmnet_phy_11G_ethtool_set_pauseparam(avmnet_module_t *this, struct ethtool_pauseparam *param)
{
    struct avmnet_phy_11G_context *ctx;
    __u32 orig_adv, need_setting;

    ctx = (struct avmnet_phy_11G_context *) this->priv;

    if(!param->autoneg && (param->rx_pause || param->tx_pause)){
        AVMNET_ERR("[%s] ethtool request to force set flow control parameters, but can only be auto-negotiated\n", __func__);
        return -EINVAL;
    }

    down(&(ctx->mutex));

    need_setting = 0;
    if(param->autoneg){
        orig_adv = ctx->config.advertise;
        ctx->config.advertise &= ~(ADVERTISED_Asym_Pause | ADVERTISED_Pause);

        if(param->tx_pause && !param->rx_pause){
            // only send pause frames, don't receive
            ctx->config.advertise |= ADVERTISED_Asym_Pause;
        } else if(param->rx_pause){
            // accept pause frames and send them if negotiated with partner
            ctx->config.advertise |= (ADVERTISED_Asym_Pause | ADVERTISED_Pause);
        }

        if(ctx->config.advertise != orig_adv){
            need_setting = 1;
        }
    }

    up(&(ctx->mutex));

    if(need_setting){
        set_config(this);
    }

    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static int phy_reg_show(struct seq_file *seq, void *data __attribute__ ((unused)) )
{
    int mdio_reg, mdio_addr;
    avmnet_module_t *this;

    this = (avmnet_module_t *) seq->private;

    mdio_addr = this->initdata.phy.mdio_addr;
    seq_printf(seq, "----------------------------------------\n");
    seq_printf(seq, "dumping regs for phy %s [mdio:%#x]\n", this->name, mdio_addr);

    for(mdio_reg = 0; mdio_reg < 0x20; mdio_reg++){
        seq_printf(seq, "    reg[%#x]: %#x\n", mdio_reg, MDIO_READ(mdio_reg));
    }
    seq_printf(seq, "----------------------------------------\n");

    return 0;
}

static int phy_reg_open(struct inode *inode, struct file *file)
{
    avmnet_module_t *this;

    this = (avmnet_module_t *) PDE(inode)->data;

    return single_open(file, phy_reg_show, this);
}

static ssize_t phy_reg_write(struct file *filp, const char __user *buff,
                         size_t len, loff_t *offset __attribute__ ((unused)) )
{
    char mybuff[128];
    struct seq_file *seq;
    avmnet_module_t *this;
    unsigned int reg, value;
    struct avmnet_phy_11G_context *ctx;

    if(len >= 128){
        return -ENOMEM;
    }

    seq = (struct seq_file *) filp->private_data;
    this = (avmnet_module_t *) seq->private;
    ctx = (struct avmnet_phy_11G_context *) this->priv;

    copy_from_user(&mybuff[0], buff, len);
    mybuff[len] = 0;

    if(sscanf(mybuff, "%i %i", &reg, &value) == 2){
        down(&(ctx->mutex));
        MDIO_WRITE(reg, value);
        up(&(ctx->mutex));
    }

    return len;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if defined(CONFIG_VR9) || defined(CONFIG_AR10)
static unsigned int vr9_get_deviceID(void) {

    unsigned int PHY_ID, chip_id;

	PHY_ID = *IFX_MPS_CHIPID;
	chip_id = ( (PHY_ID & 0xFFF000) >> 12);

    AVMNET_INFO("{%s} Version 0x%x PHY_ID 0x%x\n", __func__, chip_id, PHY_ID);

	switch ( chip_id ) {
		case 0x1c0:
		case 0x1c1:
		case 0x1c2:
		case 0x1c8:
		case 0x1c9:
			AVMNET_DEBUG("GPHY FW load for A1x !!\n");
			return 0;
		default:
			AVMNET_DEBUG("GPHY FW load for A2x !!\n");
			return 1;
	}

}

/*
 * reset the VR9's internal PHYs
 */
static void reset_int_phy(avmnet_module_t *this, enum rst_type type)
{
    unsigned int rst_bit;
    unsigned int mdio_addr_reg, my_mdio;
    unsigned int gphy_id, valid, i;

    if(!(this->initdata.phy.flags & AVMNET_CONFIG_FLAG_INTERNAL)){
        AVMNET_ERR("[%s] Internal reset called for external PHY %s.\n", __func__, this->name);
        return;
    }

    /*
     * If GPHY block is split into two FE PHYs, we can not hard reset one without
     * affecting the other. In this case we just trigger a PHY reset via MDIO
     */
    if(!(this->initdata.phy.flags & AVMNET_CONFIG_FLAG_PHY_GBIT)){
        if(type == rst_on || type == rst_pulse){
            AVMNET_ERR("[%s] Can not hard reset split GPHY %s, doing MDIO reset\n", __func__, this->name);
            MDIO_WRITE(MDIO_CONTROL, MDIO_CONTROL_RESET);
        }

        return;
    }

    /*
     * find out which internal GPHY block this MDIO address belongs to
     */
    mdio_addr_reg = SW_READ_REG32(GFMDIO_ADD);
    my_mdio = this->initdata.phy.mdio_addr;
    valid = 0;

    for(i = 0; i < NUM_GPHYS; ++i){
        if(((mdio_addr_reg & 0x1f) == my_mdio)
           || (mdio_addr_reg & 0x3e0) == (my_mdio << 5))
        {
            // TODO: Sonderbehandlung GPHY2 auf AR10, kann nicht gesplittet werden
            gphy_id = i;
            valid = 1;
            break;
        }

        mdio_addr_reg >>= 10;
    }

    if(!valid){
        AVMNET_ERR("[%s] No internal PHY with MDIO-address 0x%x found\n", __func__, my_mdio);
        return;
    }

    switch(gphy_id){
    case 0:
        rst_bit = IFX_RCU_RST_REQ_GPHY0;
        break;
    case 1:
        rst_bit = IFX_RCU_RST_REQ_GPHY1;
        break;
#if defined(CONFIG_AR10)
    case 2:
        rst_bit = IFX_RCU_RST_REQ_GPHY2;
        break;
#endif // CONFIG_AR10
    default:
        AVMNET_ERR("[%s] Could not determine GPHY block for PHY %s", __func__, this->name);
        return;
    }

    if(type == rst_on || type == rst_pulse){
        ifx_rcu_rst_req_write(rst_bit, rst_bit);
        mdelay(200);
    }

    if(type == rst_off || type == rst_pulse){
        ifx_rcu_rst_req_write(0, rst_bit);
        mdelay(200);
    }
}

static int load_firmware(avmnet_module_t *this)
{
    unsigned int fw_addr, fw_reg, rst_bit, old_fw_addr;
    unsigned int mdio_addr_reg, my_mdio;
    unsigned int gphy_id, valid, i;

    /*
     * find out which internal GPHY block this MDIO address belongs to
     */
    mdio_addr_reg = SW_READ_REG32(GFMDIO_ADD);
    my_mdio = this->initdata.phy.mdio_addr;
    valid = 0;

    for(i = 0; i < NUM_GPHYS; ++i){
        if(((mdio_addr_reg & 0x1f) == my_mdio)
           || (mdio_addr_reg & 0x3e0) == (my_mdio << 5))
        {
            // TODO: Sonderbehandlung GPHY2 auf AR10, kann nicht gesplittet werden
            gphy_id = i;
            valid = 1;
            break;
        }

        mdio_addr_reg >>= 10;
    }

    if(!valid){
        AVMNET_ERR("[%s] No internal PHY with MDIO-address 0x%x found\n", __func__, my_mdio);
        return -EINVAL;
    }

    /*
     * find out which firmware version to load into the GPHY
     */
    if(this->initdata.phy.flags & AVMNET_CONFIG_FLAG_PHY_GBIT){
        if (vr9_get_deviceID()) {
            fw_addr = virt_to_phys(&gphy_ge_fw_data_a21[0]);
            AVMNET_ERR("[%s] Loading GBit FW A21\n", __func__);
        } else {
            fw_addr = virt_to_phys(&gphy_ge_fw_data[0]);
            AVMNET_ERR("[%s] Loading GBit FW A1x\n", __func__);
        }
    } else {
        fw_addr = virt_to_phys(&gphy_fe_fw_data[0]);
        AVMNET_ERR("[%s] Loading FE FW\n", __func__);
    }

#if defined(DEBUG_11G_FIRWMWARE_LOAD)
    AVMNET_ERR("[%s] Pre: GP_strap:   0x%08x\n", __func__, SW_READ_REG32(IFX_RCU_GPIO_STRAP));
    AVMNET_ERR("[%s] Pre: GPHY0_CFG:  0x%08x\n", __func__, SW_READ_REG32(IFX_GPHY0_CFG));
    AVMNET_ERR("[%s] Pre: GPHY1_CFG:  0x%08x\n", __func__, SW_READ_REG32(IFX_GPHY1_CFG));
    AVMNET_ERR("[%s] Pre: RST_REQ:    0x%08x\n", __func__, SW_READ_REG32(IFX_RCU_RST_REQ));
    AVMNET_ERR("[%s] Pre: RST_REQ2:   0x%08x\n", __func__, SW_READ_REG32(IFX_RCU_SLIC_USB_RST_REQ));
    AVMNET_ERR("[%s] Pre: FW-Addr:    0x%08x\n", __func__, fw_addr);
    AVMNET_ERR("[%s] Pre: GFMDIO_ADD: 0x%08x\n", __func__, SW_READ_REG32(GFMDIO_ADD));
    AVMNET_ERR("[%s] Pre: GFS_ADD0:   0x%08x\n", __func__, SW_READ_REG32(GFS_ADD0));
    AVMNET_ERR("[%s] Pre: GFS_ADD1:   0x%08x\n", __func__, SW_READ_REG32(GFS_ADD1));
    AVMNET_ERR("[%s] Pre: FW     %p CRC32: %08x\n", __func__, &gphy_ge_fw_data[0], crc32_be(0, &gphy_ge_fw_data[0], sizeof(gphy_ge_fw_data)));
    AVMNET_ERR("[%s] Pre: FW-a21 %p CRC32: %08x\n", __func__, &gphy_ge_fw_data_a21[0], crc32_be(0, &gphy_ge_fw_data_a21[0], sizeof(gphy_ge_fw_data_a21)));
    AVMNET_ERR("[%s] Pre: FW-a22 %p CRC32: %08x\n", __func__, &gphy_ge_fw_data_a22[0], crc32_be(0, &gphy_ge_fw_data_a22[0], sizeof(gphy_ge_fw_data_a22)));
#endif // defined(DEBUG_11G_FIRWMWARE_LOAD)

    // check if FW is 14-bit aligned
    if((fw_addr & 0x3fff) != 0){
        AVMNET_ERR("[%s] Firmware not 16K aligned: %#x\n", __func__, fw_addr);
    }

    switch(gphy_id){
    case 0:
        rst_bit = IFX_RCU_RST_REQ_GPHY0;
        fw_reg = GFS_ADD0;
        break;
    case 1:
        rst_bit = IFX_RCU_RST_REQ_GPHY1;
        fw_reg = GFS_ADD1;
        break;
#if defined(CONFIG_AR10)
    case 2:
        rst_bit = IFX_RCU_RST_REQ_GPHY2;
        fw_reg = GFS_ADD2;
        break;
#endif // CONFIG_AR10
    default:
        AVMNET_ERR("[%s] Refusing to load firmware into external PHY %s", __func__, this->name);
        return -EINVAL;
    }

    // if we are to load the FE firmware, check if it is already loaded
    // TODO: try to catch misconfigurations (same GPHY block configured for GB and FE)
    old_fw_addr = SW_READ_REG32(fw_reg);
    if(!(this->initdata.phy.flags & AVMNET_CONFIG_FLAG_PHY_GBIT)
       && old_fw_addr == fw_addr)
    {
        AVMNET_ERR("[%s] %s: FE firmware already loaded into GPHY %d\n", __func__, this->name, gphy_id);
        return 0;
    }

    // set reset bit, load FW address into register and release reset again
    ifx_rcu_rst_req_write(rst_bit, rst_bit);
    SW_WRITE_REG32(fw_addr, fw_reg);
    mdelay(500);
    ifx_rcu_rst_req_write(0, rst_bit);
    mdelay(500);

#if defined(DEBUG_11G_FIRWMWARE_LOAD)
    AVMNET_ERR("[%s] Post: GP_strap:   0x%08x\n", __func__, SW_READ_REG32(IFX_RCU_GPIO_STRAP));
    AVMNET_ERR("[%s] Post: GPHY0_CFG:  0x%08x\n", __func__, SW_READ_REG32(IFX_GPHY0_CFG));
    AVMNET_ERR("[%s] Post: GPHY1_CFG:  0x%08x\n", __func__, SW_READ_REG32(IFX_GPHY1_CFG));
    AVMNET_ERR("[%s] Post: RST_REQ:    0x%08x\n", __func__, SW_READ_REG32(IFX_RCU_RST_REQ));
    AVMNET_ERR("[%s] Post: RST_REQ2:   0x%08x\n", __func__, SW_READ_REG32(IFX_RCU_SLIC_USB_RST_REQ));
    AVMNET_ERR("[%s] Post: GFMDIO_ADD: 0x%08x\n", __func__, SW_READ_REG32(GFMDIO_ADD));
    AVMNET_ERR("[%s] Post: GFS_ADD0:   0x%08x\n", __func__, SW_READ_REG32(GFS_ADD0));
    AVMNET_ERR("[%s] Post: GFS_ADD1:   0x%08x\n", __func__, SW_READ_REG32(GFS_ADD1));
#endif // defined(DEBUG_11G_FIRWMWARE_LOAD)

    return 0;
}

#endif // defined(CONFIG_VR9) || defined(CONFIG_AR10)

#ifdef INFINEON_CPU
static void reset_phy(avmnet_module_t *this, enum rst_type type){

#if defined(CONFIG_VR9) || defined(CONFIG_AR10)
    if(this->initdata.phy.flags & AVMNET_CONFIG_FLAG_INTERNAL){
        reset_int_phy(this, type);
        return;
    }
#endif

    if((this->initdata.phy.flags & AVMNET_CONFIG_FLAG_RESET) == 0){
        AVMNET_WARN("[%s] Reset not configured for module %s\n", __func__,  this->name);
        return;
    }

    if(type == rst_on || type == rst_pulse){
        ifx_gpio_output_clear(this->initdata.phy.reset, IFX_GPIO_MODULE_EXTPHY_RESET);
        AVMNET_WARN( "ifx_gpio_output_clear (%d, %d)\n", this->initdata.phy.reset, IFX_GPIO_MODULE_EXTPHY_RESET);
        mdelay(100);
    }

    if(type == rst_off || type == rst_pulse){
        ifx_gpio_output_set(this->initdata.phy.reset, IFX_GPIO_MODULE_EXTPHY_RESET);
        AVMNET_WARN( "ifx_gpio_output_set (%d, %d)\n", this->initdata.phy.reset, IFX_GPIO_MODULE_EXTPHY_RESET);
        mdelay(100);
    }
}
#endif // INFINEON_CPU
