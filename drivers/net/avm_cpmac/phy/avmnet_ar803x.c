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

#include <linux/kernel.h>
#include <linux/delay.h>
#include <linux/mm.h>
#include <linux/interrupt.h>
#include <linux/ioport.h>
#include <linux/types.h>
#include <linux/ethtool.h>

#include "avmnet_debug.h"
#include "avmnet_config.h"
#include "avmnet_module.h"
#include "avmnet_ar803x.h"
#include "athrs_phy_ctrl.h"
#include "mdio_reg.h"

#undef INFINEON_CPU
#if (defined(CONFIG_VR9) && (CONFIG_VR9 != 'n')) || (defined(CONFIG_AR9) && (CONFIG_AR9 != 'n'))
#define INFINEON_CPU
#include <ifx_gpio.h>
#endif

#include <asm/mach-atheros/atheros_gpio.h>

#define MODULE_NAME "AVMNET_AR8035"

#define AR803x_PHY_ID1 0x004D
#define AR803x_PHY_ID2 0xD072
#define AR8326_PHY_ID2 0xD042

typedef struct avmnet_work_struct {
    avmnet_module_t         *this;
    struct workqueue_struct *workqueue;
    struct work_struct      work;
} avmnet_work_t;
static avmnet_work_t avmnet_work;

#if defined(CONFIG_MACH_ATHEROS)
static struct resource ar803x_gpio = {
    .name  = "ar803x_reset",
    .flags = IORESOURCE_IO,
    .start = -1,
    .end   = -1
};
#endif // CONFIG_MACH_ATHEROS != n

static int set_config(avmnet_module_t *this);

static int phy_reg_open(struct inode *inode, struct file *file);
static int phy_reg_show(struct seq_file *seq, void *data __attribute__ ((unused)) );
static ssize_t phy_reg_write(struct file *filp, const char __user *buff, size_t len, loff_t *offset);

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
static void link_work_handler(struct work_struct *data) {

    avmnet_work_t *pwork = container_of(data, avmnet_work_t, work);
    avmnet_module_t *this = (avmnet_module_t *)pwork->this;
    struct athphy_context *phy = (struct athphy_context *)this->priv;

    this->poll(this);

    if(this->initdata.phy.flags & AVMNET_CONFIG_FLAG_IRQ){
        enable_irq(phy->irq);
    }
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static irqreturn_t ar803x_link_intr(int irq __attribute__((unused)), void *dev) {

    avmnet_module_t *this = (avmnet_module_t *)dev;
    struct athphy_context *phy = (struct athphy_context *)this->priv;

    AVMNET_DEBUG("{%s} device %s irq %d\n", __func__, this->name, phy->irq);
    disable_irq_nosync(phy->irq);
    avmnet_work.this = this;

    queue_work(avmnet_work.workqueue, &avmnet_work.work);
    return IRQ_HANDLED;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static avmnet_linkstatus_t get_status(avmnet_module_t *this)
{
    avmnet_linkstatus_t status;
    uint16_t phyHwStatus, phyControl, IntStatus;

    status.Status = 0;

    // first check that  phy is not in power-down mode
    phyControl = MDIO_READ(MDIO_CONTROL);
    if(!(phyControl & MDIO_CONTROL_POWERDOWN)) {
        status.Details.powerup = 1;

        IntStatus = MDIO_READ(ATHR_PHY_INTR_STATUS);
//        AVMNET_DEBUG("{%s} %s INT-Status 0x%x\n", __FUNCTION__, this->name, IntStatus);

        if (IntStatus & PHY_STATUS_INTS) {     /*--- es hat sich was geaendert ---*/

            /* clear global link interrupt */
            MDIO_WRITE(ATHR_PHY_INTR_STATUS, IntStatus);
        }

        phyHwStatus = MDIO_READ(ATHR_PHY_SPEC_STATUS);


        if (phyHwStatus & PHY_SPEC_STATUS_LINK_PASS) {
            status.Details.link = 1;

            if (phyHwStatus & PHY_SPEC_STATUS_FULL_DUPLEX) {
                status.Details.fullduplex = 1;
            }

            status.Details.speed = ((phyHwStatus & PHY_SPEC_STATUS_LINK_MASK) >> PHY_SPEC_STATUS_LINK_SHIFT);
        }
    }

    return status;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int avmnet_ar803x_status_poll(avmnet_module_t *this) {

    avmnet_module_t   *parent = this->parent;
    avmnet_linkstatus_t status;

    if (parent->lock(parent)) {
        return -EINTR;
    }

    status = get_status(this);
/*
    AVMNET_DEBUG("{%s} power%s, %slink, Speed %d, %sduplex\n", __FUNCTION__,
            status.Details.powerup ? "up":"down",
            status.Details.link ? "":"no",
            status.Details.speed,
            status.Details.fullduplex ? "full":"half");
*/

    parent->set_status(parent, this->device_id, status);

    parent->unlock(parent);

    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int avmnet_ar803x_setup_interrupt(avmnet_module_t *this, unsigned int on_off) {

    avmnet_module_t   *parent = this->parent;

    AVMNET_DEBUG("{%s} %sable PHY-Interrupt on %s\n", __FUNCTION__, on_off ? "en":"dis", this->name);

    if (  (this->initdata.phy.flags & AVMNET_CONFIG_FLAG_IRQ) || 
          (this->initdata.phy.flags & AVMNET_CONFIG_FLAG_INTERNAL)) {

        if (parent->lock(parent)) {
            return -EINTR;
        }

        if (on_off) {
            MDIO_WRITE(ATHR_PHY_INTR_ENABLE, PHY_STATUS_INTS);
        } else {
            MDIO_WRITE(ATHR_PHY_INTR_ENABLE, 0);
        }

        parent->unlock(parent);
        return 0;
    } else {
        return 1;
    }

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int avmnet_ar803x_setup(avmnet_module_t *this) {

    avmnet_module_t   *parent = this->parent;
    struct athphy_context *phy = (struct athphy_context *)this->priv;
    unsigned int phyID1, phyID2, phyStat, extStat;
    uint32_t value;
    unsigned int i;

    AVMNET_INFO("[%s]\n", __func__);

    if (parent->lock(parent)) {
        return -EINTR;
    }

    if (this->initdata.phy.flags & AVMNET_CONFIG_FLAG_RESET) {

        /*--- rx- & tx-Delay nur bei externen PHYs ---*/
        mdelay(500);
#if defined(CONFIG_MACH_ATHEROS)
        ath_avm_gpio_out_bit(phy->reset, 1);        /*--- reset ext. PHY before init RGMII- Pins ---*/
#elif defined(INFINEON_CPU)
        ifx_gpio_output_set(phy->reset, IFX_GPIO_MODULE_EXTPHY_RESET);
#endif
        mdelay(500);

        i = 0;
        while(MDIO_READ(MDIO_PHY_ID1) == 0xFFFF && i < 10){
            ++i;
            AVMNET_ERR("[%s] PHY %s hanging, trying to reset it.\n", __func__, this->name);
#if defined(CONFIG_MACH_ATHEROS)
            ath_avm_gpio_out_bit(phy->reset, 0); /*--- reset ext. PHY before init RGMII- Pins ---*/
#elif defined(INFINEON_CPU)
            ifx_gpio_output_clear(phy->reset, IFX_GPIO_MODULE_EXTPHY_RESET);
#endif
            mdelay(500);
#if defined(CONFIG_MACH_ATHEROS)
            ath_avm_gpio_out_bit(phy->reset, 1); /*--- reset ext. PHY before init RGMII- Pins ---*/
#elif defined(INFINEON_CPU)
            ifx_gpio_output_set(phy->reset, IFX_GPIO_MODULE_EXTPHY_RESET);
#endif
            mdelay(1000);
        }

        if(i >= 10){
            AVMNET_ERR("[%s] Giving up on hanging PHY %s\n", __func__, this->name);
            parent->unlock(parent);
            return -EFAULT;
        }


        MDIO_WRITE(ATHR_PHY_CONTROL, PHY_CTRL_AUTONEGOTIATION_ENABLE | PHY_CTRL_SOFTWARE_RESET);

        mdelay(100);

        if(this->initdata.phy.flags & AVMNET_CONFIG_FLAG_RX_DELAY){
            MDIO_WRITE(ATHR_PHY_DEBUG_PORT_ADDRESS, 0);
            MDIO_WRITE(ATHR_PHY_DEBUG_PORT_DATA, this->initdata.phy.rx_delay);
        }
        if(this->initdata.phy.flags & AVMNET_CONFIG_FLAG_TX_DELAY){
            MDIO_WRITE(ATHR_PHY_DEBUG_PORT_ADDRESS, 5);
            MDIO_WRITE(ATHR_PHY_DEBUG_PORT_DATA, this->initdata.phy.tx_delay);
        }
    } else {

        /*--- reset PHY ---*/
        MDIO_WRITE( MDIO_CONTROL, MDIO_CONTROL_AUTONEG_ENABLE | MDIO_CONTROL_RESET);
        mdelay(100);

        i = 0;
        while (MDIO_READ(MDIO_PHY_ID1) == 0xFFFF && i < 10){
            AVMNET_ERR("[%s] Waiting for PHY %s\n", __func__, this->name);
            mdelay(1000);
        }

        if(i >= 10){
            AVMNET_ERR("[%s] Giving up on hanging PHY %s\n", __func__, this->name);
            parent->unlock(parent);
            return -EFAULT;
        }

        MDIO_WRITE( ATHR_PHY_DEBUG_PORT_ADDRESS, 5);
        value = MDIO_READ( ATHR_PHY_DEBUG_PORT_DATA) & ((~2) & 0xffff);
        MDIO_WRITE( ATHR_PHY_DEBUG_PORT_DATA, value);

        /* Enable MDIO Access if PHY is Powered-down */
        MDIO_WRITE( ATHR_PHY_DEBUG_PORT_ADDRESS, 0x3);
        value = MDIO_READ( ATHR_PHY_DEBUG_PORT_DATA);
        MDIO_WRITE( ATHR_PHY_DEBUG_PORT_ADDRESS, 0x3);
        MDIO_WRITE( ATHR_PHY_DEBUG_PORT_DATA, (value & 0xfffffeff) );

        /* fix IOT */
        MDIO_WRITE( ATHR_PHY_DEBUG_PORT_ADDRESS, 0x14);
        MDIO_WRITE( ATHR_PHY_DEBUG_PORT_DATA, 0x1352);

        /* Force Class A setting phys */
        MDIO_WRITE( ATHR_PHY_DEBUG_PORT_ADDRESS, 4);
        MDIO_WRITE( ATHR_PHY_DEBUG_PORT_DATA, 0xebbb); 
        MDIO_WRITE( ATHR_PHY_DEBUG_PORT_ADDRESS, 5);
        MDIO_WRITE( ATHR_PHY_DEBUG_PORT_DATA, 0x2c47);

        AVMNET_DEBUG("PHY_FUNC_CONTROL (%d): 0x%x\n", this->initdata.phy.mdio_addr, MDIO_READ(ATHR_PHY_FUNC_CONTROL));
        AVMNET_DEBUG("PHY_ID           (%d): 0x%x\n", this->initdata.phy.mdio_addr, MDIO_READ(MDIO_PHY_ID1));
        AVMNET_DEBUG("PHY_CTRL         (%d): 0x%x\n", this->initdata.phy.mdio_addr, MDIO_READ(ATHR_PHY_SPEC_STATUS));
        AVMNET_DEBUG("PHY_STATUS       (%d): 0x%x\n", this->initdata.phy.mdio_addr, MDIO_READ(MDIO_STATUS));
    }

    parent->unlock(parent);

    phyID1 = MDIO_READ(MDIO_PHY_ID1);
    phyID2 = MDIO_READ(MDIO_PHY_ID2);
    AVMNET_INFO("{%s} PHY-ID 0x%x 0x%x\n", __func__, phyID1, phyID2);

    // default configuration
    phy->config.supported = (ADVERTISED_TP
            | ADVERTISED_Autoneg
            | ADVERTISED_Pause
            | ADVERTISED_Asym_Pause
            | ADVERTISED_10baseT_Half
            | ADVERTISED_10baseT_Full
            | ADVERTISED_100baseT_Half
            | ADVERTISED_100baseT_Full);

    phyStat = MDIO_READ(MDIO_STATUS);
    extStat = MDIO_READ(MDIO_EXT_STATUS);
    AVMNET_ERR("[%s] phyStat: 0x%04x extStat: 0x%04x\n", __func__, phyStat, extStat);

    if(this->initdata.phy.flags & AVMNET_CONFIG_FLAG_PHY_GBIT)
    {
        phy->gbit = 1;
        phy->config.supported |=   ADVERTISED_1000baseT_Full
                                 | ADVERTISED_1000baseT_Half;
    }

    phy->config.advertise = phy->config.supported;
    phy->config.autoneg = AUTONEG_ENABLE;
    phy->config.port = PORT_TP;
    phy->config.mdi = ETH_TP_MDI;
    phy->config.speed = phy->gbit ? SPEED_1000 : SPEED_100;
    phy->config.rx_pause = 1;
    phy->config.tx_pause = 1;

    this->setup_irq(this, 0);   /*--- erstmal ausschalten um Nebenwirkungen zu umgehen ---*/

    value = MDIO_READ(ATHR_PHY_INTR_STATUS);    /*--- den IRQ-Status löschen ---*/
    MDIO_WRITE(ATHR_PHY_INTR_STATUS, value);

    if (this->initdata.phy.flags & AVMNET_CONFIG_FLAG_IRQ) {
        int result = request_irq(phy->irq, ar803x_link_intr, IRQF_SHARED | IRQF_TRIGGER_LOW, "ar803x link", this);
        if (result < 0) {
            AVMNET_ERR("[%s] <request irq ar803x link %d failed>\n", __FUNCTION__, phy->irq);
            parent->unlock(parent);
            return -EINTR;
        }
    }

    set_config(this);
    avmnet_ar803x_powerdown(this);

    avmnet_cfg_register_module(this);
    avmnet_cfg_add_seq_procentry(this, "mdio_regs", &phy_reg_fops); // cannot be done before avmnet_cfg_register_module

    return 0;

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int avmnet_ar803x_init(avmnet_module_t *this) {

    struct athphy_context *phy;
    int i, result;

    AVMNET_DEBUG("{%s} Init on module %s called.\n", __func__, this->name);

    phy = kzalloc(sizeof(struct athphy_context), GFP_KERNEL);
    if(phy == NULL){
        AVMNET_ERR("{%s} init of avmnet-module %s failed.\n", __func__, this->name);
        return -ENOMEM;
    }

    this->priv = phy;

    if (this->initdata.phy.flags & AVMNET_CONFIG_FLAG_MDIOADDR) {
        phy->phyAddr = this->initdata.phy.mdio_addr;
    }
    if (this->initdata.phy.flags & AVMNET_CONFIG_FLAG_RESET) {
        phy->reset = this->initdata.phy.reset;

#if defined(CONFIG_MACH_ATHEROS)
        if(phy->reset < 100) {
            /*--- Hängt nicht am Shift-Register => GPIO Resourcen anmelden ---*/
            ar803x_gpio.start = phy->reset;
            ar803x_gpio.end = phy->reset;
            if(request_resource(&gpio_resource, &ar803x_gpio)) {
                AVMNET_ERR(KERN_ERR "[%s] ERROR request resource gpio %d\n", __FUNCTION__, phy->reset);
                kfree(phy);
                return -EIO;
            }
        }

        ath_avm_gpio_out_bit(phy->reset, 0);     /*--- reset ext. PHY before init RGMII- Pins ---*/
#elif defined(INFINEON_CPU)

        if(ifx_gpio_pin_reserve(this->initdata.phy.reset, IFX_GPIO_MODULE_EXTPHY_RESET)){
            AVMNET_ERR("[%s] ERROR request resource gpio %d\n", __FUNCTION__, phy->reset);
            kfree(phy);
            return -EIO;
        }

        ifx_gpio_dir_out_set(this->initdata.phy.reset, IFX_GPIO_MODULE_EXTPHY_RESET);
        ifx_gpio_altsel0_clear(this->initdata.phy.reset, IFX_GPIO_MODULE_EXTPHY_RESET);
        ifx_gpio_altsel1_clear(this->initdata.phy.reset, IFX_GPIO_MODULE_EXTPHY_RESET);
//        ifx_gpio_open_drain_clear(this->initdata.phy.reset, IFX_GPIO_MODULE_EXTPHY_RESET);
        ifx_gpio_open_drain_set(this->initdata.phy.reset, IFX_GPIO_MODULE_EXTPHY_RESET);
        ifx_gpio_pudsel_set(this->initdata.phy.reset, IFX_GPIO_MODULE_EXTPHY_RESET);
        ifx_gpio_puden_set(this->initdata.phy.reset, IFX_GPIO_MODULE_EXTPHY_RESET);

        ifx_gpio_output_clear(this->initdata.phy.reset, IFX_GPIO_MODULE_EXTPHY_RESET);
#endif
    }
    if (this->initdata.phy.flags & AVMNET_CONFIG_FLAG_IRQ) {
        phy->irq = this->initdata.phy.irq;

        avmnet_work.workqueue = create_singlethread_workqueue("ar803x_workqueue");
        if(avmnet_work.workqueue == NULL) {
            AVMNET_ERR("[%s] <create_singlethread_workqueue(\"ar803x_workqueue\" failed\n>", __FUNCTION__);
            kfree(phy);
            return -EFAULT;
        }
        INIT_WORK(&avmnet_work.work, link_work_handler);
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
int avmnet_ar803x_exit(avmnet_module_t *this) {

    int i, result = 0;
    struct athphy_context *phy = (struct athphy_context *)this->priv;
   
    AVMNET_DEBUG("{%s} Exit on module %s called.\n", __func__, this->name);
    
    for(i = 0; i < this->num_children; ++i){
        result = this->children[i]->exit(this->children[i]);
        if(result != 0){
            // handle error
        }
    }

    if (this->initdata.phy.flags & AVMNET_CONFIG_FLAG_IRQ) {
        free_irq(phy->irq, ar803x_link_intr);
        destroy_workqueue(avmnet_work.workqueue);
    } 

    kfree(this->priv);

    return result;
}
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int avmnet_ar803x_powerdown(avmnet_module_t *this)
{
    unsigned int phyCtrl;

    this->parent->lock(this->parent);

    phyCtrl = MDIO_READ(MDIO_CONTROL);
    phyCtrl |= (MDIO_CONTROL_POWERDOWN | MDIO_CONTROL_ISOLATE);

    MDIO_WRITE(MDIO_CONTROL, phyCtrl);

    this->parent->unlock(this->parent);
    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int avmnet_ar803x_powerup(avmnet_module_t *this)
{
    unsigned int phyCtrl;

    this->parent->lock(this->parent);

    phyCtrl = MDIO_READ(MDIO_CONTROL);

    if(phyCtrl & (MDIO_CONTROL_POWERDOWN | MDIO_CONTROL_ISOLATE)){
        phyCtrl &= ~(MDIO_CONTROL_POWERDOWN | MDIO_CONTROL_ISOLATE);

        MDIO_WRITE(MDIO_CONTROL, phyCtrl);
    }

    this->parent->unlock(this->parent);

    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int avmnet_ar803x_ethtool_get_settings(avmnet_module_t *this, struct ethtool_cmd *cmd)
{
    unsigned int phyCtrl, phyAdv, phyGCtrl, phyStat1;
    avmnet_linkstatus_t status;
    avmnet_module_t *parent = this->parent;
    struct athphy_context *phy = (struct athphy_context *)this->priv;

    if (parent->lock(parent)) {
        return -EINTR;
    }

    cmd->supported = phy->config.supported;

    cmd->advertising = 0;

    phyCtrl = MDIO_READ(MDIO_CONTROL);
    phyAdv = MDIO_READ(MDIO_AUTONEG_ADV);
    phyStat1 = MDIO_READ(ATHR_PHY_SPEC_STATUS);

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

        if(phyAdv & MDIO_AUTONEG_ADV_PAUSE_ASYM){
            cmd->advertising |= ADVERTISED_Asym_Pause;
        }

        if(phyAdv & MDIO_AUTONEG_ADV_PAUSE_SYM){
            cmd->advertising |= ADVERTISED_Pause;
        }

        cmd->advertising |= ADVERTISED_TP | ADVERTISED_Autoneg;
    } else {
        cmd->autoneg = AUTONEG_DISABLE;
    }

    if(phy->gbit){
        cmd->supported |= SUPPORTED_1000baseT_Full;

        phyGCtrl = MDIO_READ(MDIO_MASTER_SLAVE_CTRL);

        if(phyGCtrl & MDIO_MASTER_SLAVE_CTRL_ADV_FD){
            cmd->advertising |= ADVERTISED_1000baseT_Full;
        }

    }
    cmd->port = PORT_TP;
    cmd->phy_address = this->initdata.phy.mdio_addr;

    status = get_status(this);

    if(status.Details.link){
        switch(status.Details.speed)
        {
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
        } else {
            cmd->duplex = DUPLEX_HALF;
        }

        // MDI-X flag is only valid if resolved bit is set
        if(phyStat1 & PHY_SPEC_STATUS_RESOVLED){
            if(phyStat1 & PHY_SPEC_STATUS_MDIX){
                cmd->eth_tp_mdix = ETH_TP_MDI_X;
            } else {
                cmd->eth_tp_mdix = ETH_TP_MDI;
            }
        } else {
            cmd->eth_tp_mdix = ETH_TP_MDI_INVALID;
        }
    } else {
        cmd->speed = -1;
        cmd->duplex = -1;
        cmd->eth_tp_mdix = ETH_TP_MDI_INVALID;
    }

    parent->unlock(parent);

    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int avmnet_ar803x_ethtool_set_settings(avmnet_module_t *this, struct ethtool_cmd *cmd)
{
    int result;
    avmnet_module_t *parent = this->parent;
    struct athphy_context *ctx;

    ctx = (struct athphy_context *) this->priv;

    if (parent->lock(parent)) {
        return -EINTR;
    }


    if (cmd->autoneg == AUTONEG_ENABLE) {
        ctx->config.advertise = cmd->advertising;
        ctx->config.autoneg = AUTONEG_ENABLE;
    } else {
        ctx->config.speed = cmd->speed;
        ctx->config.duplex = cmd->duplex;
        ctx->config.autoneg = AUTONEG_DISABLE;
    }


    result = set_config(this);

    parent->unlock(parent);

    return result;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static int set_config(avmnet_module_t *this)
{
    struct athphy_context *ctx;

    unsigned int phyCtrl, phyAdv, phyGCtrl = 0;

    ctx = (struct athphy_context *) this->priv;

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
    if(ctx->config.advertise & ADVERTISED_Asym_Pause){
        phyAdv |= MDIO_AUTONEG_ADV_PAUSE_ASYM;
    }
    if(ctx->config.advertise & ADVERTISED_Pause){
        phyAdv |= MDIO_AUTONEG_ADV_PAUSE_SYM;
    }

    if(ctx->config.autoneg == AUTONEG_ENABLE){
        phyCtrl |= MDIO_CONTROL_AUTONEG_ENABLE;
    }

    if(ctx->gbit){
        phyGCtrl = MDIO_READ(MDIO_MASTER_SLAVE_CTRL);
        phyGCtrl &= ~(MDIO_MASTER_SLAVE_CTRL_ADV_FD
                      | MDIO_MASTER_SLAVE_CTRL_ADV_HD);

        if(ctx->config.advertise & ADVERTISED_1000baseT_Full){
            phyGCtrl |= MDIO_MASTER_SLAVE_CTRL_ADV_FD;
        }
    }

    switch(ctx->config.speed)
    {
    case SPEED_10:
        // bits already cleared
        break;
    case SPEED_100:
        phyCtrl |= MDIO_CONTROL_SPEEDSEL_LSB;
        break;
    case SPEED_1000:
        if(ctx->gbit){
            phyCtrl |= MDIO_CONTROL_SPEEDSEL_MSB;
        } else {
            AVMNET_ERR("[%s] PHY %s not supporting GBit speed\n",__func__, this->name);
        }
        break;
    default:
        // default to 10MBit?
        break;
    }

    if(ctx->config.duplex){
        phyCtrl |= MDIO_CONTROL_FULLDUPLEX;
    }

    if(ctx->config.autoneg == AUTONEG_ENABLE){
        // TODO: testen, ob restart noetig
        phyCtrl |= MDIO_CONTROL_AUTONEG_RESTART;
    }

    AVMNET_ERR("[%s] phyCtrl: 0x%04x phyAdv: 0x%04x phyGCtrl: 0x%04x\n", __func__, phyCtrl, phyAdv, phyGCtrl);

    MDIO_WRITE(MDIO_AUTONEG_ADV, phyAdv);
    MDIO_WRITE(MDIO_CONTROL, phyCtrl);

    if(ctx->gbit){
        MDIO_WRITE(MDIO_MASTER_SLAVE_CTRL, phyGCtrl);
    }

    return 0;
}
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
u32 avmnet_ar803x_ethtool_get_link(avmnet_module_t *this)
{
    avmnet_linkstatus_t status;
    avmnet_module_t *parent = this->parent;

    if (parent->lock(parent)) {
        return -EINTR;
    }

    status = get_status(this);

    parent->unlock(parent);

    return status.Details.link;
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

    if(len >= 128){
        return -ENOMEM;
    }

    seq = (struct seq_file *) filp->private_data;
    this = (avmnet_module_t *) seq->private;

    copy_from_user(&mybuff[0], buff, len);
    mybuff[len] = 0;

    if(sscanf(mybuff, "%i %i", &reg, &value) == 2){
        if(this->parent->lock(this->parent)){
            AVMNET_INFO("[%s] Interrupted while waiting for lock.\n", __func__);
            return -EINTR;
        }
        MDIO_WRITE(reg, value);
        this->parent->unlock(this->parent);
    }

    return len;
}

