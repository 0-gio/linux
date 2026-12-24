/*
 * Copyright (c) 2008, Atheros Communications Inc.
 *
 * Permission to use, copy, modify, and/or distribute this software for any
 * purpose with or without fee is hereby granted, provided that the above
 * copyright notice and this permission notice appear in all copies.
 *
 * THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES
 * WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF
 * MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR
 * ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES
 * WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN
 * ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF
 * OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
 */

#include <linux/kernel.h>
#include <linux/slab.h>
#include <asm/mach_avm.h>

#include "athrf1_phy.h"
#include "athrs_phy.h"
#include "athrs_mac.h"
#include "lantiq_11g_phy.h"

#include <asm/prom.h>
#include <linux/workqueue.h>
#include <linux/avm_led_event.h>
#if defined(CONFIG_AVM_CPMAC)
#include "../../avm_cpmac/cpmac_interface.h"
#endif /*--- #if defined(CONFIG_AVM_CPMAC) ---*/

#define MODULE_NAME "LANTIQ_11G_PHY"

#define ag7240_mac_base(_no)    (_no) ? ATH_GE1_BASE    : ATH_GE0_BASE

#define LANTIQ_11G_LAN_PORT_VLAN          1
#define LANTIQ_11G_WAN_PORT_VLAN          2
#define ENET_UNIT_LAN 1
#define ENET_UNIT_WAN 0

#define TRUE    1
#define FALSE   0

#define LANTIQ_11G_PHY_MAX 1
#define LANTIQ_11G_PHY0_ADDR   0x0

#define PHY11G_CHIP_ID                      0x0302
#define PHY11G_SUB_ID                       0x60D1

#undef DPRINTF
/*--- #define DPRINTF(...)        printk(KERN_ERR __VA_ARGS__) ---*/
#define DPRINTF(...)        
/*
 * Track per-PHY port information.
 */
union phy_irq_status {
    struct _phy_irq_status {
        unsigned int reserved1 : 16;
        unsigned int wake_on_lan : 1;
        unsigned int msre : 1;
        unsigned int nprx : 1;
        unsigned int nptx : 1;
        unsigned int ane : 1;
        unsigned int anc : 1;
        unsigned int reserved2 : 4;
        unsigned int adsc : 1;
        unsigned int polariy : 1;
        unsigned int mdix : 1;
        unsigned int duplex : 1;
        unsigned int linkspeed : 1;
        unsigned int linkstate : 1;
    } Bits;
    unsigned int reg;
}; 

typedef struct {
    BOOL   isEnetPort;       /* normal enet port */
    BOOL   isPhyAlive;       /* last known state of link */
    int    ethUnit;          /* MAC associated with this phy port */
    uint32_t MdioAddr;
    uint32_t VLANTableSetting; /* Value to be written to VLAN table */
    athr_gmac_t *mac;
    unsigned int irq;
} lantiq_11gPhyInfo_t;
/*
 * Per-PHY information, indexed by PHY unit number.
 */

static lantiq_11gPhyInfo_t lantiq_11gPhyInfo[] = {
    {
     .isEnetPort       = TRUE,   /* port 1 -- LAN port 1 */
     .isPhyAlive       = FALSE,
     .ethUnit          = ENET_UNIT_LAN,
     .MdioAddr         = LANTIQ_11G_PHY0_ADDR,
     .VLANTableSetting = LANTIQ_11G_LAN_PORT_VLAN
    }
};
#define   AG7240_NMACS  (sizeof(lantiq_11gPhyInfo) / sizeof(lantiq_11gPhyInfo[0]))

#define LANTIQ_11G_IS_ENET_PORT(phyUnit) (lantiq_11gPhyInfo[phyUnit].isEnetPort)
#define LANTIQ_11G_IS_PHY_ALIVE(phyUnit) (lantiq_11gPhyInfo[phyUnit].isPhyAlive)
#define LANTIQ_11G_ETHUNIT(phyUnit) (lantiq_11gPhyInfo[phyUnit].ethUnit)
#define LANTIQ_11G_MDIOADDR(phyUnit) (lantiq_11gPhyInfo[phyUnit].MdioAddr)
#define LANTIQ_11G_VLAN_TABLE_SETTING(phyUnit) (lantiq_11gPhyInfo[phyUnit].VLANTableSetting)

#define LANTIQ_11G_IS_ETHUNIT(phyUnit, ethUnit) \
            (LANTIQ_11G_IS_ENET_PORT(phyUnit) &&        \
            LANTIQ_11G_ETHUNIT(phyUnit) == (ethUnit))

#define LANTIQ_11G_IS_WAN_PORT(phyUnit) (!(LANTIQ_11G_ETHUNIT(phyUnit)==ENET_UNIT_LAN))

static void mii_gphy_work_handler(struct work_struct *work);
struct workqueue_struct *mii_gphy_workqueue;
DECLARE_WORK(mii_gphy_work, mii_gphy_work_handler);


static uint16_t lantiq_11g_read_irq_status(athr_gmac_t *mac);
void ag7240_mdio_write(unsigned int addr, uint8_t reg, uint16_t data);
uint16_t ag7240_mdio_read(unsigned int addr, uint8_t reg);

/*------------------------------------------------------------------------------------------*\
 * Used for Interrupt Handler
\*------------------------------------------------------------------------------------------*/
irqreturn_t mii_gphy_int_handler (int irq __attribute__((unused)), void *dev_id __attribute__((unused))) {
    /*--- Hack: GPIO-Interrupt manuell maskieren bis work_handler an der Reihe ist: ---*/
    disable_irq_nosync(lantiq_11gPhyInfo[0].irq);
    queue_work(mii_gphy_workqueue, &mii_gphy_work);
    DPRINTF("[%s] irq %d\n", __FUNCTION__, irq);
    return IRQ_HANDLED;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static uint16_t lantiq_11g_read_irq_status(athr_gmac_t *mac) {
    unsigned int mdio_addr = LANTIQ_11G_MDIOADDR(mac->mac_unit);
    return ag7240_mdio_read(mdio_addr, LANTIQ_11G_PHY_INTR_STATUS);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static uint16_t lantiq_11g_read_link_status(athr_gmac_t *mac) {
    unsigned int mdio_addr = LANTIQ_11G_MDIOADDR(mac->mac_unit);
    return ag7240_mdio_read(mdio_addr, LANTIQ_11G_PHY_SPEC_STATUS);
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static void mii_gphy_work_handler(struct work_struct *work __attribute__ ((unused))) {
    union phy_irq_status  status;
    uint32_t i;
    uint16_t    linkReg, speedReg;
    athr_gmac_t    *mac;
    union {
        struct {
            unsigned int link       : 1;
            unsigned int fullduplex : 1;
            unsigned int speed      : 2;
        } bits;
        unsigned int reg;
    } old_status, new_status;

    old_status.reg = 0;
    new_status.reg = 0;

    DPRINTF("[%s]\n", __FUNCTION__);

    for (i = 0; i < AG7240_NMACS; i++) {
	    unsigned int mdio_addr = LANTIQ_11G_MDIOADDR(i);
        mac = lantiq_11gPhyInfo[i].mac;

        old_status.bits.link = mac->link_up;
        old_status.bits.fullduplex = mac->mac_fdx;
        old_status.bits.speed = mac->mac_speed;
        status.reg = lantiq_11g_read_irq_status(mac);

        DPRINTF("[%s] PHY %d status 0x%x\n", __FUNCTION__, mdio_addr, status.reg);

        /*--- interrupt status bit ---*/
        if(status.Bits.linkstate || status.Bits.linkspeed || status.Bits.duplex || status.Bits.mdix) { 

            /*cause the interrupt due to link status, speed & FDX */
            linkReg = ag7240_mdio_read(mdio_addr, LANTIQ_11G_PHY_STATUS);     /*--- default-Phy-register ---*/

            /*------------------------------------------------------------------------------*\
             * Link Status prüfen
            \*------------------------------------------------------------------------------*/
            if((linkReg & (1 << 2)) == 0) {     /*--- link Status ---*/
                mac->link_up   = 0x0;   /*--- LINK DOWN ---*/
                mac->mac_speed = ATHR_PHY_SPEED_10T;
                mac->mac_fdx   = DUPLEX_HALF;
            } else {
                mac->link_up = 0x1; /*--- LINK UP ---*/
                /*--------------------------------------------------------------------------*\
                 * Speed Prüfen wenn link UP
                \*--------------------------------------------------------------------------*/
                speedReg = lantiq_11g_read_link_status(mac);

#define DUPLEX_HALF         0x00
#define DUPLEX_FULL         0x01

                if(speedReg & (1 << 3)) {
                    mac->mac_fdx = DUPLEX_FULL;
                }else {
                    mac->mac_fdx = DUPLEX_HALF;
                }
                switch (speedReg & (3 << 0)) {
                    case 0 :  /*--- speed 10BASE-T ---*/
                        mac->mac_speed = ATHR_PHY_SPEED_10T;
                        DPRINTF("[%s] '%s' speed = %d duplex = %s\n", __FUNCTION__, mac->name, 10, mac->mac_fdx == DUPLEX_HALF ? "half" : "full");
                        break;
                    case 1:	  /*--- speed 100BASE-TX ---*/
                        mac->mac_speed = ATHR_PHY_SPEED_100T;
                        DPRINTF("[%s] '%s' speed = %d duplex = %s\n", __FUNCTION__, mac->name, 100, mac->mac_fdx == DUPLEX_HALF ? "half" : "full");
                        break;
                    case 2:	  /*--- speed 1000BASE-T ---*/
                        mac->mac_speed = ATHR_PHY_SPEED_1000T;
                        DPRINTF("[%s] '%s' speed = %d duplex = %s\n", __FUNCTION__, mac->name, 1000, mac->mac_fdx == DUPLEX_HALF ? "half" : "full");
                        break;
                    default:
                        mac->mac_speed = ATHR_PHY_SPEED_10T;
                        mac->mac_fdx   = DUPLEX_HALF;
                        DPRINTF("[%s] '%s' speed = UNKNOWN duplex = %s\n", __FUNCTION__, mac->name, mac->mac_fdx == DUPLEX_HALF ? "half" : "full");
                }
            }
        }

        new_status.bits.link = mac->link_up;
        new_status.bits.fullduplex = mac->mac_fdx;
        new_status.bits.speed = mac->mac_speed;

        DPRINTF("[%s] old_status 0x%x status 0x%x\n", __FUNCTION__, old_status.reg, new_status.reg);

        if(old_status.reg != new_status.reg) {
            if(mac->mac_dev) {
                if(mac->link_up) {
                    extern void athr_gmac_set_mac_from_link(athr_gmac_t *mac, athr_phy_speed_t speed, int fdx);
                    athr_gmac_set_mac_from_link(mac, mac->mac_speed, mac->mac_fdx);

                    netif_carrier_on(mac->mac_dev);
                    netif_start_queue(mac->mac_dev);

                    if (led_event_action)
                        (*led_event_action)(LEDCTL_VERSION, event_lan1_active, 1);
                    DPRINTF("[%s] '%s': '%s' link is up\n",   __FUNCTION__, mac->mac_dev->name, mac->name);
                } else {
                    athr_gmac_intr_disable_tx(mac);

                    netif_carrier_off(mac->mac_dev);
                    netif_stop_queue(mac->mac_dev);
                    if (led_event_action)
                        (*led_event_action)(LEDCTL_VERSION, event_lan1_inactive, 1);
                    DPRINTF("[%s] '%s': '%s' link is down\n", __FUNCTION__, mac->mac_dev->name, mac->name);
                }
            }
        }
#       if defined(CONFIG_AVM_CPMAC)
        cpmac_interface_port_update((unsigned char) i, 
                                    mac->link_up ? 1 : 0,
                                    (mac->mac_speed == ATHR_PHY_SPEED_1000T) ? avm_event_ethernet_speed_1G 
                                    : ((mac->mac_speed == ATHR_PHY_SPEED_100T) ? avm_event_ethernet_speed_100M 
                                    : avm_event_ethernet_speed_10M),
                                    (mac->mac_fdx == DUPLEX_FULL) ? 1 : 0);
#       endif /*--- #if defined(CONFIG_AVM_CPMAC) ---*/
    }
    DPRINTF("[%s] speed is %s duplex is %s link is %s\n", __FUNCTION__, 
            mac->mac_speed == ATHR_PHY_SPEED_1000T ? "1000" :
            mac->mac_speed == ATHR_PHY_SPEED_100T ?  "100" :
            mac->mac_speed == ATHR_PHY_SPEED_10T ?   "10" : "unknown",
            
            mac->mac_fdx == DUPLEX_HALF ? "HALF" :
            mac->mac_fdx == DUPLEX_FULL ? "FULL" : "unknown",

            mac->link_up == 1 ? "UP" :
            mac->link_up == 0 ? "DOWN" : "unknown"
            
            );

    enable_irq(lantiq_11gPhyInfo[0].irq);
}

/*------------------------------------------------------------------------------------------*\
    (1 << 6)     force speed selection (MSB)
    (1 << 7)     collition test duplex
    (1 << 8)     full duplex
    (1 << 9)     restart autoneg
    (1 << 10)    isolate
    (1 << 11)    power down
    (1 << 12)    autoneg enable
    (1 << 13)    force speed selection (LSB)
    (1 << 14)    loop back
    (1 << 15)    reset
\*------------------------------------------------------------------------------------------*/
#if 0
static uint32_t lantiq_11g_config(athr_gmac_t *mac, uint32_t speed, uint32_t duplex) {

    uint16_t value = 0;
    unsigned int mdio_addr = LANTIQ_11G_MDIOADDR(mac->mac_unit);

    switch (speed) {
        case 0:
            value = (1 << 9) | (1 << 12);   /*--- restart autoneg | autoneg enable ---*/
            break;
        case 10:
            if (duplex)
                value = (1 << 8);           /*--- enable fullduplex ---*/
            break;
        case 100:
            value = (1 << 13);
            if (duplex)
                value |= (1 << 8);
            break;
        case 1000:
            value = (1 << 6);
            if (duplex)
                value |= (1 << 8);
            break;
    }

    ag7240_mdio_write(mdio_addr, 0x0, value);
    return 0;
}
#endif

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static void lantiq_11g_setup_int(athr_gmac_t *mac, uint32_t on_off) {

    unsigned int mdio_addr = LANTIQ_11G_MDIOADDR(mac->mac_unit);
    DPRINTF("[%s] %sable Interrupt\n", __FUNCTION__, on_off ? "en":"dis");
    if (on_off) {
        ag7240_mdio_write(mdio_addr, LANTIQ_11G_PHY_INTR_ENABLE, (uint16_t)
                (1 << 0) |   /*--- Link State change mask (enable) ---*/
                (1 << 1) |   /*--- Link Speed change mask (enable) ---*/
                (1 << 2) |   /*--- Link Duplex change mask (enable) ---*/
                (1 << 3) |   /*--- Link MDIX change mask (enable) ---*/
                (1 << 4) |   /*--- Link MDI Polarity change mask (enable) ---*/
                /*--- (1 << 5) | ---*/   /*--- Link Speed auto down shift detect mask (enable) ---*/
                /*--- (1 << 10) | ---*/   /*--- auto neg complete mask (enable) ---*/
                /*--- (1 << 11) | ---*/   /*--- auto neg error mask (enable) ---*/
                /*--- (1 << 12) | ---*/   /*--- next page transmit mask (enable) ---*/
                /*--- (1 << 13) | ---*/   /*--- next page receive mask (enable) ---*/
                /*--- (1 << 14) | ---*/   /*--- master slave resolution error mask (enable) ---*/
                /*--- (1 << 15) | ---*/   /*--- wake on LAN Event mask (enable) ---*/
                0);
    } else {
        ag7240_mdio_write(mdio_addr, LANTIQ_11G_PHY_INTR_ENABLE, (uint16_t)0);
    }
    DPRINTF("[%s] Lantiq 11G Reg(0x19): 0x%x\n", __FUNCTION__, ag7240_mdio_read(mdio_addr, LANTIQ_11G_PHY_INTR_ENABLE));
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static uint32_t lantiq_11g_init_phy(athr_gmac_t *mac) {
    unsigned int mdio_addr = LANTIQ_11G_MDIOADDR(mac->mac_unit);
    uint16_t    phy_id1;

    /*--- release external PHY ---*/
    avm_gpio_out_bit(CONFIG_AR7242_GPIO_RESET_PIN, 1);
    {
        int i;
        for(i = 0; i < 10000; i++) {
            phy_id1 = ag7240_mdio_read(mdio_addr, LANTIQ_11G_PHY_ID1);
            mdelay(10);
            if (phy_id1 != 0xFFFF) {
                DPRINTF("{%s} phy_id1 0x%x %d\n",__FUNCTION__, phy_id1, i);
                break;
            }
        }
    }

    if(phy_id1 == PHY11G_CHIP_ID) {
        ag7240_mdio_write(mdio_addr , LANTIQ_11G_PHY_CONTROL, (uint16_t)
                /*--- (1 << 6) | ---*/   /*--- force speed selection (MSB) ---*/
                /*--- (1 << 7) | ---*/   /*--- collition test duplex ---*/
                (1 << 8) |   /*--- full duplex ---*/
                /*--- (1 << 9) | ---*/   /*--- restart autoneg ---*/
                /*--- (1 << 10) | ---*/   /*--- isolate ---*/
                /*--- (1 << 11) | ---*/   /*--- power down ---*/
                (1 << 12) |   /*--- autoneg enable ---*/
                /*--- (1 << 13) | ---*/   /*--- force speed selection (LSB) ---*/
                /*--- (1 << 14) | ---*/   /*--- loop back ---*/
                (1 << 15) |   /*--- reset ---*/
                0);
        while(ag7240_mdio_read(mdio_addr, LANTIQ_11G_PHY_CONTROL) & (1<<15));    /*--- wait for reset ---*/ 

        ag7240_mdio_write(mdio_addr, 0x1d, (uint16_t)0x100);      /*--- spezial Lantiq - TPGDATA = 0x100 ---*/
        printk("[%s] found PHY: Lantiq 11G\n", __FUNCTION__);
        return 0;
    }

    return 1;
}
 
/* Forward references */
BOOL lantiq_11g_phy_is_link_alive(int phyUnit);

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
/*
 * MII registers
 */
#define AG7240_MAC_MII_MGMT_CFG         0x20
#define AG7240_MGMT_CFG_CLK_DIV_20      0x06
#define AG7240_MII_MGMT_CMD             0x24
#define AG7240_MGMT_CMD_READ            0x1
#define AG7240_MII_MGMT_ADDRESS         0x28
#define AG7240_ADDR_SHIFT               8
#define AG7240_MII_MGMT_CTRL            0x2c
#define AG7240_MII_MGMT_STATUS          0x30
#define AG7240_MII_MGMT_IND             0x34
#define AG7240_MGMT_IND_BUSY            (1 << 0)
#define AG7240_MGMT_IND_INVALID         (1 << 2)
#define AG7240_GE_MAC_ADDR1             0x40
#define AG7240_GE_MAC_ADDR2             0x44
#define AG7240_MII0_CONTROL             0x18070000


/*------------------------------------------------------------------------------------------*\
 * es gibt nur einen MDIO-MAC
\*------------------------------------------------------------------------------------------*/
uint16_t ag7240_mdio_read(unsigned int addr, uint8_t reg) {
    volatile int  rddata;
    uint16_t      ii = 0x1000;
    uint16_t      val;
    uint32_t      mac_base = ag7240_mac_base(0);

    addr  = addr << AG7240_ADDR_SHIFT | reg;

    ath_reg_wr(mac_base + AG7240_MII_MGMT_CMD, 0x0);
    ath_reg_wr(mac_base + AG7240_MII_MGMT_ADDRESS, addr);
    ath_reg_wr(mac_base + AG7240_MII_MGMT_CMD, AG7240_MGMT_CMD_READ);

    do {
        rddata = ath_reg_rd(mac_base + AG7240_MII_MGMT_IND) & 0x1;
        /*--- if(!in_atomic_preempt_off()) ---*/
            schedule();
    } while(rddata && --ii);

    val = ath_reg_rd(mac_base + AG7240_MII_MGMT_STATUS);
    ath_reg_wr(mac_base + AG7240_MII_MGMT_CMD, 0x0);

    return val;
}
EXPORT_SYMBOL(ag7240_mdio_read);


/*------------------------------------------------------------------------------------------*\
 * es gibt nur einen MDIO-MAC
\*------------------------------------------------------------------------------------------*/
void ag7240_mdio_write(unsigned int addr, uint8_t reg, uint16_t data) {
    volatile int  rddata;
    uint16_t      ii = 0x1000;
    uint32_t      mac_base = ag7240_mac_base(0);

    addr  = addr << AG7240_ADDR_SHIFT | reg;

    ath_reg_wr(mac_base + AG7240_MII_MGMT_ADDRESS, addr);
    ath_reg_wr(mac_base + AG7240_MII_MGMT_CTRL, data);

    do {
        rddata = ath_reg_rd(mac_base + AG7240_MII_MGMT_IND) & 0x1;
        /*--- if(!in_atomic_preempt_off()) ---*/
            schedule();
    } while(rddata && --ii);
}
EXPORT_SYMBOL(ag7240_mdio_write);


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static void ag7240_mdio_init(void) {
    uint32_t      mac_base = ag7240_mac_base(0);
    printk(KERN_ERR "[%s] mac_base 0x%x + 0x%x\n", __FUNCTION__, mac_base, AG7240_MAC_MII_MGMT_CFG);
    ath_reg_wr(mac_base + AG7240_MAC_MII_MGMT_CFG, 6 | (1 << 31));     /*--- enable MDIO ---*/
    ath_reg_wr(mac_base + AG7240_MAC_MII_MGMT_CFG, 6);
    return;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void lantiq_11g_enable_linkIntrs(int ethUnit __attribute__ ((unused))) 
{
    return;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void lantiq_11g_disable_linkIntrs(int ethUnit __attribute__ ((unused))) 
{
	return;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void lantiq_11g_auto_neg(int ethUnit,int phyUnit) 
{ 
#if 0
    int timeout = 0;
    uint16_t phyHwStatus;
    
    if(!is_emu()) {
       phy_reg_write(ethUnit, phyUnit , LANTIQ_11G_PHY_CONTROL, LANTIQ_11G_CTRL_AUTONEGOTIATION_ENABLE | LANTIQ_11G_CTRL_SOFTWARE_RESET);
       phy_reg_write(ethUnit, phyUnit , LANTIQ_11G_AUTONEG_ADVERT, LANTIQ_11G_ADVERTISE_ALL);
       phy_reg_write(ethUnit, phyUnit , LANTIQ_11G_1000BASET_CONTROL, (LANTIQ_11G_ADVERTISE_1000FULL));
       printk("LANTIQ_11G_AUTONEG_ADVERT:%X\n",phy_reg_read(ethUnit, phyUnit,LANTIQ_11G_AUTONEG_ADVERT));
       printk("LANTIQ_11G_1000BASET_CONTROL:%X\n",phy_reg_read(ethUnit, phyUnit,LANTIQ_11G_1000BASET_CONTROL));
       printk("LANTIQ_11G_PHY_CONTROL:%X\n",phy_reg_read(ethUnit, phyUnit,LANTIQ_11G_PHY_CONTROL));
    }
    else {
       phy_reg_write(ethUnit, phyUnit , LANTIQ_11G_AUTONEG_ADVERT, LANTIQ_11G_ADVERTISE_ALL);
       /* Do not advertise 1000 */
       phy_reg_write(ethUnit, phyUnit , LANTIQ_11G_1000BASET_CONTROL,0x0);
       phy_reg_write(ethUnit, phyUnit , LANTIQ_11G_PHY_CONTROL, LANTIQ_11G_CTRL_AUTONEGOTIATION_ENABLE | LANTIQ_11G_CTRL_SOFTWARE_RESET);
    }

   /*
     * Wait up to 3 seconds for ALL associated PHYs to finish
     * autonegotiation.  The only way we get out of here sooner is
     * if ALL PHYs are connected AND finish autonegotiation.
     */
    timeout=20;
    for (;;) {
        phyHwStatus = phy_reg_read(ethUnit, phyUnit, LANTIQ_11G_PHY_CONTROL);

        if (LANTIQ_11G_RESET_DONE(phyHwStatus)) {
            printk(MODULE_NAME": Port %d, Neg Success\n", phyUnit);
            break;
        }
        if (timeout == 0) {
            printk(MODULE_NAME": Port %d, Negogiation timeout\n", phyUnit);
            break;
        }
        if (--timeout == 0) {
            printk(MODULE_NAME": Port %d, Negogiation timeout\n", phyUnit);
            break;
        }

        mdelay(150);
    }
#endif
    printk(MODULE_NAME": unit %d phy addr %x ", ethUnit, phyUnit);

}

/******************************************************************************
*
* lantiq_11g_phy_is_link_alive - test to see if the specified link is alive
*
* RETURNS:
*    TRUE  --> link is alive
*    FALSE --> link is down
*/
int lantiq_11g_phy_is_link_alive(int ethUnit __attribute__ ((unused))) {
	uint16_t phyHwStatus;
	uint32_t mdio_addr;

    int phyUnit = 0;

	mdio_addr = LANTIQ_11G_MDIOADDR(phyUnit);

    DPRINTF("[%s] mdioAddr 0x%x\n", __FUNCTION__, mdio_addr);

	phyHwStatus = ag7240_mdio_read(mdio_addr, LANTIQ_11G_PHY_CONTROL);

	if (phyHwStatus & (1 << 11)) {
        DPRINTF("[%s] Power DOWN\n", __FUNCTION__);
	    return FALSE;
	}

    DPRINTF("[%s] Power UP\n", __FUNCTION__);
    return TRUE;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
BOOL lantiq_11g_phy_power_control(int ethUnit __attribute__ ((unused)), int power_up)
{
	uint16_t phyHwStatus;
	uint32_t mdio_addr;
    int phyUnit = 0;

	mdio_addr = LANTIQ_11G_MDIOADDR(phyUnit);

    DPRINTF("[%s] mdioAddr 0x%x\n", __FUNCTION__, mdio_addr);

	phyHwStatus = ag7240_mdio_read(mdio_addr, LANTIQ_11G_PHY_CONTROL);
    phyHwStatus &= ~(1 << 11);
    if(power_up == 0)
        phyHwStatus |= 1 << 11;

	ag7240_mdio_write(mdio_addr, LANTIQ_11G_PHY_CONTROL, phyHwStatus);

	if (phyHwStatus & (1 << 11)) {
        DPRINTF("[%s] Power DOWN\n", __FUNCTION__);
	    return FALSE;
	}

    DPRINTF("[%s] Power UP\n", __FUNCTION__);
    return TRUE;
}

/******************************************************************************
*
* lantiq_11g_phy_setup - reset and setup the PHY associated with
* the specified MAC unit number.
*
* Resets the associated PHY port.
*
* RETURNS:
*    TRUE  --> associated PHY is alive
*    FALSE --> no LINKs on this ethernet unit
*/

BOOL lantiq_11g_phy_setup(void *arg) {
	int       phyUnit = 0;
	int       liveLinks = 0;
        athr_gmac_t *mac = (athr_gmac_t *)arg;
        int ethUnit = mac->mac_unit;

    DPRINTF("[%s] mac->mac_unit %d \n", __FUNCTION__, mac->mac_unit);

    lantiq_11g_phy_power_control(ethUnit, 1);

    DPRINTF("[%s] power is up \n", __FUNCTION__);

	lantiq_11g_auto_neg(ethUnit, phyUnit);

    printk(KERN_ERR "[%s] auto neg is configured \n", __FUNCTION__);

	if (lantiq_11g_phy_is_link_alive(phyUnit)) {
		liveLinks++;
		LANTIQ_11G_IS_PHY_ALIVE(phyUnit) = TRUE;
	} else {
		LANTIQ_11G_IS_PHY_ALIVE(phyUnit) = FALSE;
	}
	return (liveLinks > 0);
}

/******************************************************************************
*
* lantiq_11g_phy_is_fdx - Determines whether the phy ports associated with the
* specified device are FULL or HALF duplex.
*
* RETURNS:
*    1 --> FULL
*    0 --> HALF
*/
int lantiq_11g_phy_is_fdx(int ethUnit, int phyUnit __attribute__ ((unused))) {
    static signed int last = 0;
    athr_gmac_t * mac = lantiq_11gPhyInfo[ethUnit].mac;
    if(last != mac->mac_fdx) {
        DPRINTF("[%s] duplex is %s\n", __FUNCTION__, mac->mac_fdx ? "FULL" : "HALF");
        last = mac->mac_fdx;
    }
    return mac->mac_fdx;
}

/******************************************************************************
*
* lantiq_11g_phy_speed - Determines the speed of phy ports associated with the
* specified device.
*
* RETURNS:
*               ATHR_PHY_SPEED_10T, ATHR_PHY_SPEED_100T;
*               ATHR_PHY_SPEED_1000T;
*/

int lantiq_11g_phy_speed(int ethUnit, int phyUnit __attribute__ ((unused))) {
    static signed int last = 0;
    athr_gmac_t * mac = lantiq_11gPhyInfo[ethUnit].mac;
    if(last != mac->mac_speed) {
        DPRINTF("[%s] speed is %s\n", __FUNCTION__, 
                        mac->mac_speed == ATHR_PHY_SPEED_1000T ? "1000" :
                        mac->mac_speed == ATHR_PHY_SPEED_100T ?  "100" :
                        mac->mac_speed == ATHR_PHY_SPEED_10T ?   "10" : "unknown");
        last = mac->mac_speed;
    }
    return mac->mac_speed;
}

/*****************************************************************************
*
* lantiq_11g_phy_is_up -- checks for significant changes in PHY state.
*
* A "significant change" is:
*     dropped link (e.g. ethernet cable unplugged) OR
*     autonegotiation completed + link (e.g. ethernet cable plugged in)
*
* When a PHY is plugged in, phyLinkGained is called.
* When a PHY is unplugged, phyLinkLost is called.
*/

int lantiq_11g_phy_is_up(int ethUnit) {
    static unsigned int last = 0;
    athr_gmac_t * mac = lantiq_11gPhyInfo[ethUnit].mac;
    if(last != mac->link_up) {
        DPRINTF("[%s] link is %s\n", __FUNCTION__, mac->link_up ? "UP" : "DOWN");
        last = mac->link_up;
    }
    return mac->link_up;
}
/* Place holders */

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static int lantiq_11g_reg_init(void *arg __attribute__ ((unused))) {
    DPRINTF("[%s] \n", __FUNCTION__);

    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int lantiq_11gf1e_ioctl(struct net_device *dev, void *args, int cmd) {

    struct ifreq * ifr = (struct ifreq *) args;
    struct eth_cfg_params *ethcfg;
    athr_gmac_t *mac = ATHR_MAC_PRIV(dev);

    ethcfg = (struct eth_cfg_params *)ifr->ifr_data;

    printk(KERN_ERR "[%s] ethcfg->phy_reg 0x%x cmd %s\n", __FUNCTION__, ethcfg->phy_reg, cmd == RD_PHY ? "read" : "write");

     if(cmd  == RD_PHY) {
        ethcfg->val = ag7240_mdio_read(mac->mac_unit, ethcfg->phy_reg);
    }
    else if(cmd  == WR_PHY) {
        ag7240_mdio_write(mac->mac_unit, ethcfg->phy_reg, ethcfg->val);
    } else
        return -EINVAL;

    return 0;
}


int lantiq_11g_register_ops(void *arg)
{
    int ret;

    athr_gmac_t *mac   = (athr_gmac_t *) arg;
    athr_phy_ops_t *ops = mac->phy;

    printk(KERN_ERR "[%s] register Lantiq 11G driver for Atheros Ethernet Driver\n", __FUNCTION__);

    if(!ops)
        ops = kmalloc(sizeof(athr_phy_ops_t), GFP_KERNEL);

    memset(ops, 0, sizeof(athr_phy_ops_t));

    mac->name = "Lantiq 11G";

    ops->mac            =  mac;
    ops->is_up          =  lantiq_11g_phy_is_up;
    ops->is_alive       =  lantiq_11g_phy_is_link_alive;
    ops->speed          =  lantiq_11g_phy_speed;
    ops->is_fdx         =  lantiq_11g_phy_is_fdx;
    /*--- ops->ioctl          =  lantiq_11gf1e_ioctl; ---*/
    ops->setup          =  lantiq_11g_phy_setup;
    ops->stab_wr        =  NULL;
    ops->link_isr       =  NULL;
    ops->en_link_intrs  =  NULL;
    ops->dis_link_intrs =  NULL;
    ops->read_phy_reg   =  NULL;
    ops->write_phy_reg  =  NULL;
    ops->read_mac_reg   =  NULL;
    ops->write_mac_reg  =  NULL;
    ops->init           =  lantiq_11g_reg_init;

    mac->phy = ops;
    mac->name = "Lantiq PHY11G";

    DPRINTF("[%s] RST_RESET 0x%x GPIO_OUT 0x%x\n", __FUNCTION__,
            *((volatile unsigned int *)0xB806001C),
            *((volatile unsigned int *)0xB8040008));

    ag7240_mdio_init();

    avm_gpio_ctrl(CONFIG_AR7242_MDIOINT_PIN, GPIO_PIN, GPIO_INPUT_PIN);      /*--- configure MDIO-INT Pin ---*/
    avm_gpio_ctrl(CONFIG_AR7242_GPIO_RESET_PIN, GPIO_PIN, GPIO_OUTPUT_PIN); 
    avm_gpio_out_bit(CONFIG_AR7242_GPIO_RESET_PIN, 0);                       /*--- reset external PHY ---*/
    mdelay(150);
    avm_gpio_out_bit(CONFIG_AR7242_GPIO_RESET_PIN, 1);

    lantiq_11gPhyInfo[0].mac = mac;

    mii_gphy_workqueue = create_singlethread_workqueue("mii_gphy_workqueue");
    if(mii_gphy_workqueue == NULL) {
        printk(KERN_ERR "[%s] create_singlethread_workqueue(\"mii_gphy_workqueue\" failed\n", __FUNCTION__);
        return -EFAULT;
    }
    lantiq_11gPhyInfo[0].irq = GET_IRQ_FOR_GPIO(CONFIG_AR7242_MDIOINT_PIN);
    ret = request_irq(lantiq_11gPhyInfo[0].irq, mii_gphy_int_handler, IRQF_TRIGGER_LOW | IRQF_DISABLED, "gphy_gpio", NULL);
    if (ret) {
        printk(KERN_ERR "[%s] ERROR cannot get ext irq!\n", __FUNCTION__);
        return -EFAULT;
    }
    lantiq_11g_init_phy(mac);
    lantiq_11g_setup_int(mac, 1);
    lantiq_11g_phy_power_control(0, 0);

    return 0;
}

