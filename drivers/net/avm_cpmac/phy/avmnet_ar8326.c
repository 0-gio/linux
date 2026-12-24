/*------------------------------------------------------------------------------------------*\
 *   Copyright (C) 2011,2012 AVM GmbH <fritzbox_info@avm.de>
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
#include <linux/semaphore.h>
#include <linux/string.h>

#include <atheros.h>

#include "avmnet_debug.h"
#include "avmnet_module.h"
#include "avmnet_config.h"
#include "avmnet_common.h"
#include "athrs_phy_ctrl.h"
#include "avmnet_ar8326.h"

#include <asm/mach-atheros/atheros_gpio.h>

#define MODULE_NAME "AVMNET_AR8326"
#define AR8326_MAX_PHYS 4

typedef struct avmnet_work_struct {
    avmnet_module_t         *this;
    struct workqueue_struct *workqueue;
    struct work_struct      work;
} avmnet_work_t;

static struct resource ar8326_gpio = {
    .name  = "ar8326_reset",
    .flags = IORESOURCE_IO,		 
    .start = -1,
    .end   = -1
};

static avmnet_work_t avmnet_work;

static int read_rmon_all_open(struct inode *inode, struct file *file);
static const struct file_operations read_rmon_all_fops = {
#   if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 32)
    .owner   = THIS_MODULE,
#   endif /*--- #if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 32) ---*/
    .open    = read_rmon_all_open,
    .read    = seq_read,
    .llseek  = seq_lseek,
    .release = seq_release,
};


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static void link_work_handler(struct work_struct *data) {

    avmnet_work_t *pwork = container_of(data, avmnet_work_t, work);
    avmnet_module_t *this = (avmnet_module_t *)pwork->this;
    struct aths27_context *swi = (struct aths27_context *)this->priv;

    this->poll(this);

    enable_irq(swi->irq);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static irqreturn_t ar8326_link_intr(int irq __attribute__((unused)), void *dev) {

    avmnet_module_t *this = (avmnet_module_t *)dev;
    struct aths27_context *swi = (struct aths27_context *)this->priv;

    AVMNET_DEBUG("[%s] irq %d\n", __func__, swi->irq);
    disable_irq_nosync(swi->irq);
    avmnet_work.this = this;

    queue_work(avmnet_work.workqueue, &avmnet_work.work);
    return IRQ_HANDLED;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int avmnet_s27_lock(avmnet_module_t *this) {

    struct aths27_context *ctx = (struct aths27_context *)this->priv;

    /*--- printk(KERN_ERR "[%s]\n", __func__); ---*/
    return down_interruptible(&ctx->lock);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void avmnet_s27_unlock(avmnet_module_t *this) {

    struct aths27_context *ctx = (struct aths27_context *)this->priv;

    /*--- printk(KERN_ERR "[%s]\n", __func__); ---*/
    up(&ctx->lock);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int avmnet_athrs27_reg_read(avmnet_module_t *this, unsigned int s27_addr) {

    avmnet_module_t *parent = this->parent;
    unsigned int addr_temp;
    unsigned int s27_rd_csr_low, s27_rd_csr_high, s27_rd_csr;
    unsigned int data;
    unsigned int phy_address, reg_address;

    addr_temp = s27_addr >>2;
    data = addr_temp >> 7;

    phy_address = 0x1f;
    reg_address = 0x10;

    parent->reg_write(parent, phy_address, reg_address, data);

    phy_address = (0x17 & ((addr_temp >> 4) | 0x10));
    reg_address = ((addr_temp << 1) & 0x1e);
    s27_rd_csr_low = (uint32_t) parent->reg_read(parent, phy_address, reg_address);

    reg_address = reg_address | 0x1;
    s27_rd_csr_high = (uint32_t) parent->reg_read(parent, phy_address, reg_address);
    s27_rd_csr = (s27_rd_csr_high << 16) | s27_rd_csr_low ;

    return(s27_rd_csr);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int avmnet_athrs27_reg_write(avmnet_module_t *this, unsigned int s27_addr, unsigned int s27_write_data) {

    avmnet_module_t *parent = this->parent;
    unsigned int addr_temp;
    unsigned int data;
    unsigned int phy_address, reg_address;

    addr_temp = (s27_addr ) >>2;
    data = addr_temp >> 7;

    phy_address = 0x1f;
    reg_address = 0x10;

    parent->reg_write(parent, phy_address, reg_address, data);

    phy_address = (0x17 & ((addr_temp >> 4) | 0x10));
    reg_address = (((addr_temp << 1) & 0x1e) | 0x1);
    data = (s27_write_data >> 16) & 0xffff;
    parent->reg_write(parent, phy_address, reg_address, data);

    reg_address = ((addr_temp << 1) & 0x1e);
    data = s27_write_data  & 0xffff;
    parent->reg_write(parent, phy_address, reg_address, data);

    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int avmnet_s27_rd_phy(avmnet_module_t *this, unsigned int phy_addr, unsigned int reg_addr) {

    avmnet_module_t *parent = this->parent;
    unsigned int rddata, i = 100;

    /*--- printk(KERN_ERR "[%s] Phy 0x%x reg_addr 0x%x\n", __func__, phy_addr, reg_addr); ---*/

    if (parent->lock(parent)) {
        return -EINTR;
    }

    /* MDIO_CMD is set for read */
    rddata = avmnet_athrs27_reg_read(this, S27_MDIO_CTRL_REG);
    rddata = (rddata & 0x0) 
        | (reg_addr << S27_MDIO_REG_ADDR) 
        | (phy_addr << S27_MDIO_PHY_ADDR) | S27_MDIO_CMD_RD | S27_MDIO_MASTER | S27_MDIO_BUSY ;

    avmnet_athrs27_reg_write(this, S27_MDIO_CTRL_REG, rddata);

    /* Check MDIO_BUSY status */
    do {
        rddata = avmnet_athrs27_reg_read(this, S27_MDIO_CTRL_REG);
        rddata = rddata & S27_MDIO_BUSY;
    } while (rddata && --i);

    if(i <= 0) {
        AVMNET_WARN("[%s] ERROR read failed: phy:%d reg:%X rd_data:%X\n", __func__,phy_addr,reg_addr,rddata);
    }

    /* Read the data from phy */
    rddata = avmnet_athrs27_reg_read(this, S27_MDIO_CTRL_REG);
    rddata = rddata & 0xffff;

    parent->unlock(parent);
    return(rddata);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int avmnet_s27_wr_phy(avmnet_module_t *this, unsigned int phy_addr, unsigned int reg_addr, unsigned int write_data) {

    avmnet_module_t *parent = this->parent;
    unsigned int rddata,i = 100;

    /*--- printk(KERN_ERR "[%s] Phy 0x%x reg_addr 0x%x write_data 0x%x\n", __func__, phy_addr, reg_addr, write_data); ---*/

    if (parent->lock(parent)) {
        return -EINTR;
    }

    /* MDIO_CMD is set for read */
    rddata = avmnet_athrs27_reg_read(this, S27_MDIO_CTRL_REG);
    rddata = (rddata & 0x0) | (write_data & 0xffff)
        | (reg_addr << S27_MDIO_REG_ADDR) 
        | (phy_addr << S27_MDIO_PHY_ADDR) | S27_MDIO_CMD_WR | S27_MDIO_MASTER | S27_MDIO_BUSY;

    avmnet_athrs27_reg_write(this, S27_MDIO_CTRL_REG, rddata);

    /* Check MDIO_BUSY status */
    do {
        rddata = avmnet_athrs27_reg_read(this, S27_MDIO_CTRL_REG);
        rddata = rddata & S27_MDIO_BUSY;
    } while (rddata && --i);

    if(i <= 0) {
        AVMNET_WARN("[%s] ERROR: write failed: phy:%d reg%X\n",__func__,phy_addr,reg_addr);
    }

    parent->unlock(parent);
    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int avmnet_ar8326_status_poll(avmnet_module_t *this) {

    avmnet_module_t *parent = this->parent;
    int                     i;
    uint32_t                IntStatus;

    if (parent->lock(parent)) {
        return -EINTR;
    }

    IntStatus = avmnet_athrs27_reg_read(this, S27_GLOBAL_INTR_REG);
    parent->unlock(parent);
    
    AVMNET_DEBUG("[%s] IntStatus 0x%x\n", __func__, IntStatus);

    if (IntStatus & S27_GINT_PHY_INT) {
        for (i=0; i< this->num_children; i++) {
            this->children[i]->poll(this->children[i]);
        }
    }

    if (parent->lock(parent)) {
        return -EINTR;
    }

    avmnet_athrs27_reg_write(this, S27_GLOBAL_INTR_REG, IntStatus); /* clear global link interrupt */
    parent->unlock(parent);

    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int avmnet_ar8326_set_status(avmnet_module_t *this, avmnet_device_t *device_id, avmnet_linkstatus_t status) {

    AVMNET_DEBUG("[%s] %s Status %s changed actual %s speed %d\n", 
                __func__, device_id->device_name, this->name, status.Details.link ? "on":"off", status.Details.speed);

    this->parent->set_status(this->parent, device_id, status);

    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int avmnet_ar8326_setup_interrupt(avmnet_module_t *this, unsigned int on_off) {

    avmnet_module_t *parent = this->parent;
    uint32_t    intr_reg_val;

    AVMNET_DEBUG("{%s} %sable PHY-Interrupt\n", __func__, on_off ? "en":"dis");

    if (this->initdata.swi.flags & AVMNET_CONFIG_FLAG_IRQ) {
        if (parent->lock(parent)) {
            return -EINTR;
        }

        if (on_off) {
            intr_reg_val = avmnet_athrs27_reg_read(this, S27_GLOBAL_INTR_REG);   /* clear global link interrupt */
            avmnet_athrs27_reg_write(this, S27_GLOBAL_INTR_REG, intr_reg_val);
            ath_reg_rmw_clear(ATH_MISC_INT_STATUS, MIMR_ENET_LINK); /*--- also clear INT_STATUS-Register ---*/

            /* Enable global PHY link status interrupt */
            avmnet_athrs27_reg_write(this, S27_GLOBAL_INTR_MASK_REG, S27_GINT_PHY_INT);
        } else {
            /* disable global PHY link status interrupt */
            avmnet_athrs27_reg_write(this, S27_GLOBAL_INTR_MASK_REG, 0);

        }
        parent->unlock(parent);
        return 0;
    }

    return 1;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void avmnet_ar8326_status_changed(avmnet_module_t *this, avmnet_module_t *caller __attribute__ ((unused))) {

    avmnet_module_t *parent = this->parent;

    AVMNET_DEBUG("[%s] context_name %s\n", __func__, this->name);

    parent->status_changed(parent, this);

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int avmnet_ar8326_setup(avmnet_module_t *this) {

    avmnet_module_t *parent = this->parent;
    int    i, value, result;
    struct aths27_context *phy = (struct aths27_context *)this->priv;

    AVMNET_DEBUG("[%s]\n", __func__);
    
    if (parent->lock(parent)) {
        return -EINTR;
    }

    value = avmnet_athrs27_reg_read(this, S27_MASK_CTL_REG);
    AVMNET_DEBUG("{%s} s27 resetting switch... 0x%x ", __func__, value);
    avmnet_athrs27_reg_write(this, S27_MASK_CTL_REG, value | S27_MASK_CTRL_RESET);

    i = 0x100;
    while(i--) {
        mdelay(100);
        if( ! (avmnet_athrs27_reg_read(this, S27_MASK_CTL_REG) & S27_MASK_CTRL_RESET))
            break;
    }

    AVMNET_DEBUG("done i %d ControlRegister 0x%x\n", i, avmnet_athrs27_reg_read(this, S27_MASK_CTL_REG));

    parent->unlock(parent);

    this->setup_irq(this, 0);   /*--- irq im Switch ausschalten ---*/

    for (i=0; i< this->num_children; i++) {
        this->children[i]->setup(this->children[i]);    /*--- die internen PHY initialisieren ---*/
    }

    if (parent->lock(parent)) {
        goto lock_failed;
    }

    avmnet_athrs27_reg_write(this, S27_PORT_STATUS_REG(0), S27_PS_DUPLEX | S27_PS_RXMAC_EN | S27_PS_TXMAC_EN | S27_PS_SPEED_1000);

   /* Enable flow control on CPU port
    * XXX FIXME: S27 results in continous pause frames after few hours running high traffic if flow control is enabled.
    * This might need a  RTL fix, disabling by default as a WAR.
    */
    value = avmnet_athrs27_reg_read(this, S27_PORT_STATUS_REG(0));
    avmnet_athrs27_reg_write(this, S27_PORT_STATUS_REG(0), value | S27_PS_TX_FLOW_EN | S27_PS_RX_FLOW_EN | S27_PS_TXH_FLOW_EN);
  
    value = avmnet_athrs27_reg_read(this, S27_OPMODE_REG0);
    avmnet_athrs27_reg_write(this, S27_OPMODE_REG0, value | S27_MAC0_MAC_GMII_EN);  /* Set GMII mode */

    if (is_ar934x()) {
        value = avmnet_athrs27_reg_read(this, S27_FLD_MASK_REG);
        avmnet_athrs27_reg_write(this, S27_FLD_MASK_REG, value | ((1<<26) | (1<<16) | 0x1));  /* Set GMII mode */
    } 

    value = avmnet_athrs27_reg_read(this, S27_GLOBAL_INTR_REG);   /* clear Interrupts */
    avmnet_athrs27_reg_write(this, S27_GLOBAL_INTR_REG, value);

    AVMNET_DEBUG("{%s} S27_GLOBAL_INTR_REG 0x%x\n", __func__, value);
    AVMNET_DEBUG("{%s} S27_GLOBAL_INTR_REG 0x%x\n", __func__, avmnet_athrs27_reg_read(this, S27_GLOBAL_INTR_REG));

    if (this->initdata.swi.flags & AVMNET_CONFIG_FLAG_IRQ) {
        result = request_irq(phy->irq, ar8326_link_intr, IRQF_DISABLED | IRQF_TRIGGER_LOW, "ar8326 link", this);
        if (result < 0) {
            AVMNET_ERR("[%s] request irq ar803x link %d failed\n", __func__, phy->irq);
            return -EINTR;
        }
    }

    /* disable all ports status */
    for (i = 1; i < 6; i++) {
        if((i < this->num_children + 1) && (this->children[i - 1])) {
            avmnet_athrs27_reg_write(this, S27_PORT_STATUS_REG(i), S27_PORT_STATUS_DEFAULT);
            /*--- enable VLAN ---*/
            avmnet_athrs27_reg_write(this, S27_PORT_CONTROL_REG(i), 
                                           /*--- S27_EAPOL_EN | ---*/
                                           /*--- S27_ARP_LEAKY_EN | ---*/
                                           /*--- S27_IGMP_LEAVE_EN | ---*/
                                           /*--- S27_IGMP_JOIN_EN | ---*/
                                           /*--- S27_DHCP_EN | ---*/
                                           /*--- S27_IPG_DEC_EN | ---*/
                                           /*--- S27_ING_MIRROR_EN | ---*/
                                           /*--- S27_EG_MIRROT_EN | ---*/
                                           /*--- S27_LEARN_EN | ---*/
                                           /*--- S27_MAC_LOOP_BACK | ---*/
                                           /*--- S27_HEADER_EN | ---*/
                                           /*--- S27_IGMP_MLD_EN | ---*/
                                           /*--- S27_EG_VLAN_MODE( S27_VLAN_UNMODIFIED ) | ---*/
                                           S27_EG_VLAN_MODE( S27_VLAN_WITHOUT ) |
                                           /*--- S27_EG_VLAN_MODE( S27_VLAN_WITH ) | ---*/
                                           /*--- S27_LEARN_ONE_LOCK | ---*/
                                           S27_PORT_LOCK_EN |
                                           /*--- S27_PORT_DROP_EN | ---*/
                                           S27_PORT_MODE_FWD |
                                           0);

#if 0
            avmnet_athrs27_reg_write(this, S27_PORT_BASE_VLAN_REG(i), 
                                           /*--- S27_VLAN_FORCE_PORT_VLAN_EN | ---*/
                                           S27_VLAN_DEFAULT_CVID(4 + i) | 
                                           /*--- S27_VLAN_PORT_CLOSE_EN | ---*/
                                           /*--- S27_VLAN_PORT_VLAN_PROP_EN | ---*/
                                           /*--- S27_VLAN_PORT_TLS_MODE | ---*/
                                           /*--- S27_VLAN_FORCE_DEF_VID_EN | ---*/
                                           S27_VLAN_DEFAULT_SVID(4 + i) |
                                           0);

            /*--- value = avmnet_athrs27_reg_read(this, S27_PORT_BASE_VLAN2_REG(i)); ---*/
            /*--- avmnet_athrs27_reg_write(this, S27_PORT_BASE_VLAN2_REG(i), value | S27_VLAN2_MODE_FALLBACK); ---*/
                    /*--- value | S27_VLAN2_MODE_FALLBACK); ---*/
            avmnet_athrs27_reg_write(this, S27_PORT_BASE_VLAN2_REG(i), 
                                           /*--- alternativ ---*/
                                           /*--- S27_VLAN2_MODE_DISABLE | ---*/
                                           S27_VLAN2_MODE_FALLBACK |
                                           /*--- S27_VLAN2_MODE_CHECK | ---*/
                                           /*--- S27_VLAN2_MODE_SECURE | ---*/
                                           /*--- single ---*/
                                           /*--- S27_VLAN2_CORE_PORT | ---*/
                                           /*--- alternativ ---*/
                                           S27_VLAN2_ING_VLAN_MODE_ALL |
                                           /*--- S27_VLAN2_ING_VLAN_MODE_WITH | ---*/
                                           /*--- S27_VLAN2_ING_VLAN_MODE_WITHOUT | ---*/
                                           /*--- single---*/
                                           S27_VLAN2_VID_MEM(((1 << 6) - 1) & ~(1 << i)) |
                                           /*--- S27_VLAN2_UNI_LEAKY_EN | ---*/
                                           /*--- S27_VLAN2_MULTI_LEAKY_EN | ---*/
                                           0);
#endif
        } else {
            avmnet_athrs27_reg_write(this, S27_PORT_CONTROL_REG(i), 0);
        }
    }

    /* config CPU Port */
    avmnet_athrs27_reg_write(this, S27_CPU_PORT_REG, S27_CPU_PORT_REG_ENABLE | S27_CPU_PORT_REG_MIRROR_MASK(S27_CPU_PORT_REG_MIRROR_MASK_DISABLE));

    /*--- avmnet_athrs27_reg_write(this, S27_PORT_CONTROL_REG(0), (S27_LEARN_EN | S27_PORT_MODE_FWD | S27_EG_VLAN_MODE(S27_VLAN_UNMODIFIED))); ---*/
    i = 0;
    avmnet_athrs27_reg_write(this, S27_PORT_CONTROL_REG(i), 
                                   /*--- S27_EAPOL_EN | ---*/
                                   /*--- S27_ARP_LEAKY_EN | ---*/
                                   /*--- S27_IGMP_LEAVE_EN | ---*/
                                   /*--- S27_IGMP_JOIN_EN | ---*/
                                   /*--- S27_DHCP_EN | ---*/
                                   /*--- S27_IPG_DEC_EN | ---*/
                                   /*--- S27_ING_MIRROR_EN | ---*/
                                   /*--- S27_EG_MIRROR_EN | ---*/
                                   /*--- S27_LEARN_EN | ---*/
                                   /*--- S27_MAC_LOOP_BACK | ---*/
                                   S27_HEADER_EN |
                                   /*--- S27_IGMP_MLD_EN | ---*/
                                   S27_EG_VLAN_MODE( S27_VLAN_UNMODIFIED ) |
                                   /*--- S27_EG_VLAN_MODE( S27_VLAN_WITHOUT ) | ---*/
                                   /*--- S27_EG_VLAN_MODE( S27_VLAN_WITH ) | ---*/
                                   /*--- S27_LEARN_ONE_LOCK | ---*/
                                   /*--- S27_PORT_LOCK_EN | ---*/
                                   /*--- S27_PORT_DROP_EN | ---*/
                                   S27_PORT_MODE_FWD |
                                   0);

#if 0
    avmnet_athrs27_reg_write(this, S27_PORT_BASE_VLAN_REG(i), 
                                   /*--- S27_VLAN_FORCE_PORT_VLAN_EN | ---*/
                                   S27_VLAN_DEFAULT_CVID(1) | 
                                   /*--- S27_VLAN_PORT_CLOSE_EN | ---*/
                                   /*--- S27_VLAN_PORT_VLAN_PROP_EN | ---*/
                                   /*--- S27_VLAN_PORT_TLS_MODE | ---*/
                                   /*--- S27_VLAN_FORCE_DEF_VID_EN | ---*/
                                   S27_VLAN_DEFAULT_SVID(1) |
                                   0);


    /*--- value = avmnet_athrs27_reg_read(this, S27_PORT_BASE_VLAN2_REG(0)); ---*/
    /*--- avmnet_athrs27_reg_write(this, S27_PORT_BASE_VLAN2_REG(0), value | S27_VLAN2_MODE_FALLBACK); ---*/

    avmnet_athrs27_reg_write(this, S27_PORT_BASE_VLAN2_REG(i), 
                                   /*--- alternativ ---*/
                                   /*--- S27_VLAN2_MODE_DISABLE | ---*/
                                   S27_VLAN2_MODE_FALLBACK |
                                   /*--- S27_VLAN2_MODE_CHECK | ---*/
                                   /*--- S27_VLAN2_MODE_SECURE | ---*/
                                   /*--- single ---*/
                                   /*--- S27_VLAN2_CORE_PORT | ---*/
                                   /*--- alternativ ---*/
                                   /*--- S27_VLAN2_ING_VLAN_MODE_ALL | ---*/
                                   S27_VLAN2_ING_VLAN_MODE_WITH |
                                   /*--- S27_VLAN2_ING_VLAN_MODE_WITHOUT | ---*/
                                   /*--- single---*/
                                   S27_VLAN2_VID_MEM(((1 << 6) - 1) & ~(1 << i)) |
                                   /*--- S27_VLAN2_UNI_LEAKY_EN | ---*/
                                   /*--- S27_VLAN2_MULTI_LEAKY_EN | ---*/
                                   0);
#endif

    /* clear MAC table */
    avmnet_athrs27_reg_write(this, S27_VLAN_TABLE_REG0, S27_VLAN_TABLE_REG0_VLAN_OP(S27_VLAN_TABLE_REG0_VLAN_OP_FLUSH) | S27_VLAN_TABLE_REG0_BUSY);

    /* Enable MIB counters */
    avmnet_athrs27_reg_write(this, S27_MIB_FUNCTION, S27_MIB_FUNCTION_MIB_EN);

    /* Tag Priority Mapping */
    avmnet_athrs27_reg_write(this, S27_TAG_PRI_MAP_REG, S27_TAGPRI_DEFAULT);

    /* Enable Broadcast packets to CPU port */
    /*--- value = avmnet_athrs27_reg_read(this, S27_FLD_MASK_REG); ---*/
    /*--- avmnet_athrs27_reg_write(this, S27_FLD_MASK_REG, value | S27_ENABLE_CPU_BROADCAST | S27_ENABLE_CPU_BCAST_FWD); ---*/
    avmnet_athrs27_reg_write(this, S27_FLD_MASK_REG, 
                                    S27_UNI_FLOOD_DP(0x7f) |
                                    S27_IGMP_JOIN_LEAVE_DP(0x7f) |
                                    S27_MULTI_FLOOD_DP(0x7f) |
                                    /*--- S27_ARL_MULTI_LEAKY_EN | ---*/
                                    /*--- S27_ARL_UNI_LEAKY_EN | ---*/
                                    S27_BROAD_DP(0x7f) |
                                    0);
            
    /* Enable ARP packets to CPU port */
    value = avmnet_athrs27_reg_read(this, S27_ARL_TBL_CTRL_REG);
    avmnet_athrs27_reg_write(this, S27_ARL_TBL_CTRL_REG, value | (1<<20));

    AVMNET_DEBUG("S27_CPU_PORT_REGISTER  :%x\n", avmnet_athrs27_reg_read (this,  S27_CPU_PORT_REG ));
    AVMNET_DEBUG("PORT_STATUS_REG(0)  :%x\n", avmnet_athrs27_reg_read (this,  S27_PORT_STATUS_REG(0) ));
    AVMNET_DEBUG("PORT_STATUS_REG(1)  :%x\n", avmnet_athrs27_reg_read (this,  S27_PORT_STATUS_REG(1) ));
    AVMNET_DEBUG("PORT_STATUS_REG(2)  :%x\n", avmnet_athrs27_reg_read (this,  S27_PORT_STATUS_REG(2) ));
    AVMNET_DEBUG("PORT_STATUS_REG(3)  :%x\n", avmnet_athrs27_reg_read (this,  S27_PORT_STATUS_REG(3) ));
    AVMNET_DEBUG("PORT_STATUS_REG(4)  :%x\n", avmnet_athrs27_reg_read (this,  S27_PORT_STATUS_REG(4) ));

    AVMNET_DEBUG("PORT_CONTROL_REG(0) :%x\n", avmnet_athrs27_reg_read (this,  S27_PORT_CONTROL_REG(0) ));
    AVMNET_DEBUG("PORT_CONTROL_REG(1) :%x\n", avmnet_athrs27_reg_read (this,  S27_PORT_CONTROL_REG(1) ));
    AVMNET_DEBUG("PORT_CONTROL_REG(2) :%x\n", avmnet_athrs27_reg_read (this,  S27_PORT_CONTROL_REG(2) ));
    AVMNET_DEBUG("PORT_CONTROL_REG(3) :%x\n", avmnet_athrs27_reg_read (this,  S27_PORT_CONTROL_REG(3) ));
    AVMNET_DEBUG("PORT_CONTROL_REG(4) :%x\n", avmnet_athrs27_reg_read (this,  S27_PORT_CONTROL_REG(4) ));

    AVMNET_DEBUG("PORT_BASE_VLAN_REG(0) :%x\n", avmnet_athrs27_reg_read (this,  S27_PORT_BASE_VLAN_REG(0) ));
    AVMNET_DEBUG("PORT_BASE_VLAN_REG(1) :%x\n", avmnet_athrs27_reg_read (this,  S27_PORT_BASE_VLAN_REG(1) ));
    AVMNET_DEBUG("PORT_BASE_VLAN_REG(2) :%x\n", avmnet_athrs27_reg_read (this,  S27_PORT_BASE_VLAN_REG(2) ));
    AVMNET_DEBUG("PORT_BASE_VLAN_REG(3) :%x\n", avmnet_athrs27_reg_read (this,  S27_PORT_BASE_VLAN_REG(3) ));
    AVMNET_DEBUG("PORT_BASE_VLAN_REG(4) :%x\n", avmnet_athrs27_reg_read (this,  S27_PORT_BASE_VLAN_REG(4) ));

    AVMNET_DEBUG("PORT_BASE_VLAN2_REG(0) :%x\n", avmnet_athrs27_reg_read (this,  S27_PORT_BASE_VLAN2_REG(0) ));
    AVMNET_DEBUG("PORT_BASE_VLAN2_REG(1) :%x\n", avmnet_athrs27_reg_read (this,  S27_PORT_BASE_VLAN2_REG(1) ));
    AVMNET_DEBUG("PORT_BASE_VLAN2_REG(2) :%x\n", avmnet_athrs27_reg_read (this,  S27_PORT_BASE_VLAN2_REG(2) ));
    AVMNET_DEBUG("PORT_BASE_VLAN2_REG(3) :%x\n", avmnet_athrs27_reg_read (this,  S27_PORT_BASE_VLAN2_REG(3) ));
    AVMNET_DEBUG("PORT_BASE_VLAN2_REG(4) :%x\n", avmnet_athrs27_reg_read (this,  S27_PORT_BASE_VLAN2_REG(4) ));

    /* Disable WAN mac (MAC4) inside S27 */
    avmnet_athrs27_reg_write(this, S27_PORT_STATUS_REG(5), 0x0);

#if 0
    /* Change HOL settings 
     * 25: PORT_QUEUE_CTRL_ENABLE.
     * 24: PRI_QUEUE_CTRL_EN.
     */
    for (i=0; i< this->num_children; i++) {
        uint32_t queue_ctrl_reg = (0x100 * i) + 0x218 ;
        avmnet_athrs27_reg_write(this, queue_ctrl_reg, 0x032b5555);
    }

    /* If s27 is is switch only mode, clear the PHY4_MII enable bit */
    if (mac_has_flag(mac,ETH_SWONLY_MODE)) {
        avmnet_athrs27_reg_write(this, S27_OPMODE_REG1, 0x0);
        avmnet_athrs27_reg_write(this, S27_PORT_STATUS_REGISTER5, S27_PORT_STATUS_DEFAULT);
    }
#endif
    parent->unlock(parent);

    this->setup_irq(this, 1);   /*--- hier den IRQ immer einschalten ---*/

    return 0;
 
lock_failed:

    if (this->initdata.swi.flags & AVMNET_CONFIG_FLAG_IRQ) {
        free_irq(phy->irq, ar8326_link_intr);
    }

    for (i=0; i< this->num_children; i++) {
         this->children[i]->exit(this->children[i]);
    }

    return -EINTR;

}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static int avmnet_proc_switch_reg(struct file *file __attribute__ ((unused)),
                                  const char *buf,
                                  unsigned long count,
                                  void *data __attribute__ ((unused))) {
    static char cmd[256];
    char *token[3];
    unsigned int number_of_tokens = 0;
    int len;
    unsigned int reg, value;
    avmnet_module_t *this = (avmnet_module_t *) data;

    len = sizeof(cmd) < count ? (sizeof(cmd) - 1) : count;
    len = len - copy_from_user(cmd, buf, len);
    cmd[len] = 0;

    number_of_tokens = avmnet_tokenize(cmd, " ", 3, token);
    if(   (number_of_tokens == 2)
       && !strncasecmp(token[0], "read", 4)) {
        sscanf(token[1], "%x", &reg);
        value = avmnet_athrs27_reg_read(this, reg);
        AVMNET_SUPPORT("register_read reg %#x = %#x\n", reg, value);
    } else if(   (number_of_tokens == 3)
              && !strncasecmp(token[0], "write", 5)) {
        sscanf(token[1], "%x", &reg);
        sscanf(token[2], "%x", &value);
        avmnet_athrs27_reg_write(this, reg, value);
        AVMNET_SUPPORT("register_write reg %#x = %#x\n", reg, value);
    }

    return count;
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int avmnet_ar8326_init(avmnet_module_t *this) {

    struct aths27_context *phy;
    int i, result;

    AVMNET_DEBUG("[%s] Init on module %s called.\n", __func__, this->name);

    phy = kzalloc(sizeof(struct aths27_context) + (this->num_children * sizeof(avmnet_linkstatus_t)), GFP_KERNEL);
    if(phy == NULL){
        AVMNET_ERR("[%s] init of avmnet-module %s failed.\n", __func__, this->name);
        return -ENOMEM;
    }

    this->priv = phy;
    if (this->initdata.swi.flags & AVMNET_CONFIG_FLAG_RESET) {
        phy->reset = this->initdata.swi.reset;

        if(phy->reset < 100) {
            /*--- Hängt nicht am Shift-Register => GPIO Resourcen anmelden ---*/
            ar8326_gpio.start = phy->reset;
            ar8326_gpio.end = phy->reset;
            if(request_resource(&gpio_resource, &ar8326_gpio)) {
                AVMNET_ERR("[%s] ERROR request resource gpio %d\n", __func__, phy->reset);
                kfree(phy);
                return -EIO;
            }
        }

    }
    if (this->initdata.swi.flags & AVMNET_CONFIG_FLAG_IRQ) {
        phy->irq = this->initdata.swi.irq;        

        avmnet_work.workqueue = create_singlethread_workqueue("ar8326_workqueue");
        if(avmnet_work.workqueue == NULL) {
            AVMNET_ERR("[%s] create_singlethread_workqueue(\"ar8326_workqueue\" failed\n", __func__);
            return -EFAULT;
        }
        INIT_WORK(&avmnet_work.work, link_work_handler);
    }

    init_MUTEX(&phy->lock);

    AVMNET_INFO("{%s} reset %d irq %d\n", __func__, phy->reset, phy->irq);

    for(i = 0; i < this->num_children; ++i){
        result = this->children[i]->init(this->children[i]);
        if(result < 0){
            // handle error
        }
    }

    avmnet_cfg_register_module(this);
    avmnet_cfg_add_seq_procentry(this, "rmon_all", &read_rmon_all_fops);
    avmnet_cfg_add_procentry(this, "switch_reg", NULL, avmnet_proc_switch_reg);

    return 0;
}
 
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int avmnet_ar8326_exit(avmnet_module_t *this) {

    struct aths27_context *phy = (struct aths27_context *)this->priv;
    int i, result;

    AVMNET_DEBUG("[%s] Exit on module %s called.\n", __func__, this->name);

    for(i = 0; i < this->num_children; ++i){
        result = this->children[i]->exit(this->children[i]);
        if(result != 0){
            // handle error
        }
    }

    if (this->initdata.swi.flags & AVMNET_CONFIG_FLAG_IRQ) {
        free_irq(phy->irq, ar8326_link_intr);
        destroy_workqueue(avmnet_work.workqueue);
    }

    kfree(this->priv);

    return 0;
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static int read_rmon_all_show(struct seq_file *seq, void *data __attribute__ ((unused)) ) {
    char *cnt8316names[] = {
              /* 0x00 */    "RxBroad",
              /* 0x04 */    "RxPause",
              /* 0x08 */    "RxMulti",
              /* 0x0c */    "RxFcsErr",
              /* 0x10 */    "RxAlignErr",
              /* 0x14 */    "RxRunt",
              /* 0x18 */    "RxFragment",
              /* 0x1c */    "Rx64Byte",
              /* 0x20 */    "Rx128Byte",
              /* 0x24 */    "Rx256Byte",
              /* 0x28 */    "Rx512Byte",
              /* 0x2c */    "Rx1024Byte",
              /* 0x30 */    "Rx1518Byte",
              /* 0x34 */    "RxMaxByte",
              /* 0x38 */    "RxTooLong",
              /* 0x3c */    "RxGoodByteLow",
              /* 0x40 */    "RxGoodByteHigh",
              /* 0x44 */    "RxBadByteLow",
              /* 0x48 */    "RxBadByteHigh",
              /* 0x4c */    "RxOverflow",
              /* 0x50 */    "Filtered",
              /* 0x54 */    "TxBroad",
              /* 0x58 */    "TxPause",
              /* 0x5c */    "TxMulti",
              /* 0x60 */    "TxUnderRun",
              /* 0x64 */    "Tx64Byte",
              /* 0x68 */    "Tx128Byte",
              /* 0x6c */    "Tx256Byte",
              /* 0x70 */    "Tx512Byte",
              /* 0x74 */    "Tx1024Byte",
              /* 0x78 */    "Tx1518Byte",
              /* 0x7c */    "TxMaxByte",
              /* 0x80 */    "TxOverSize",
              /* 0x84 */    "TxByteLow",
              /* 0x88 */    "TxByteHigh",
              /* 0x8c */    "TxCollision",
              /* 0x90 */    "TxAbortCol",
              /* 0x94 */    "TxMultiCol",
              /* 0x98 */    "TxSingleCol",
              /* 0x9c */    "TxExcDefer",
              /* 0xa0 */    "TxDefer",
              /* 0xa4 */    "TxLateCol"
                           };
    unsigned int i;
    avmnet_module_t *this;
    this = (avmnet_module_t *) seq->private;

    seq_printf(seq, "Counters\n");
    avmnet_athrs27_reg_write(this, S27_MIB_FUNCTION, S27_MIB_FUNCTION_MIB_EN);
    seq_printf(seq, "                    CPU port      Port 1      Port 2      Port 3      Port 4      Port 5\n");
    for(i = 0; i <= 0xa4; i += 4) {
        seq_printf(seq, "  %14s  %10.u  %10.u  %10.u  %10.u  %10.u  %10.u\n", 
                        cnt8316names[i >> 2],
                        avmnet_athrs27_reg_read(this, 0x20000 + i),
                        avmnet_athrs27_reg_read(this, 0x20100 + i),
                        avmnet_athrs27_reg_read(this, 0x20200 + i),
                        avmnet_athrs27_reg_read(this, 0x20300 + i),
                        avmnet_athrs27_reg_read(this, 0x20400 + i),
                        avmnet_athrs27_reg_read(this, 0x20500 + i));
    }
    seq_printf(seq, "\n");

    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static int read_rmon_all_open(struct inode *inode, struct file *file) {
    avmnet_module_t *this;

    this = (avmnet_module_t *) PDE(inode)->data;

    return single_open(file, read_rmon_all_show, this);
}

