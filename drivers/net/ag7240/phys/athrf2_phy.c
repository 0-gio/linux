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

#include "athrf2_phy.h"
#include "athrs_phy.h"
#include "athrs_mac.h"
#include "athrs_phy_ctrl.h"

#define MODULE_NAME "ATHRSF2_PHY"

#define ATHR_LAN_PORT_VLAN          1
#define ATHR_WAN_PORT_VLAN          2
#define ENET_UNIT_LAN 1
#define ENET_UNIT_WAN 0

#define TRUE    1
#define FALSE   0

#define ATHR_PHY_MAX 5
#define ATHR_PHY0_ADDR   0x0
#define ATHR_PHY1_ADDR   0x1
#define ATHR_PHY2_ADDR   0x2
#define ATHR_PHY3_ADDR   0x3
#define ATHR_PHY4_ADDR   0x4
#define ATHR_PHY5_ADDR   0x5

/*
 * Track per-PHY port information.
 */
typedef struct {
    BOOL   isEnetPort;       /* normal enet port */
    BOOL   isPhyAlive;       /* last known state of link */
    int    ethUnit;          /* MAC associated with this phy port */
    uint32_t phyBase;
    uint32_t phyAddr;          /* PHY registers associated with this phy port */
    uint32_t VLANTableSetting; /* Value to be written to VLAN table */
} athrPhyInfo_t;

/*
 * Per-PHY information, indexed by PHY unit number.
 */

static athrPhyInfo_t athrPhyInfo[] = {
    {TRUE,  
     FALSE,
     ENET_UNIT_WAN,
     1,
     ATHR_PHY0_ADDR,
     ATHR_LAN_PORT_VLAN
    },

};

#define ATHR_IS_ENET_PORT(phyUnit) (athrPhyInfo[phyUnit].isEnetPort)
#define ATHR_IS_PHY_ALIVE(phyUnit) (athrPhyInfo[phyUnit].isPhyAlive)
#define ATHR_ETHUNIT(phyUnit) (athrPhyInfo[phyUnit].ethUnit)
#define ATHR_PHYBASE(phyUnit) (athrPhyInfo[phyUnit].phyBase)
#define ATHR_PHYADDR(phyUnit) (athrPhyInfo[phyUnit].phyAddr)
#define ATHR_VLAN_TABLE_SETTING(phyUnit) (athrPhyInfo[phyUnit].VLANTableSetting)

#define ATHR_IS_ETHUNIT(phyUnit, ethUnit) \
            (ATHR_IS_ENET_PORT(phyUnit) &&        \
            ATHR_ETHUNIT(phyUnit) == (ethUnit))

#define ATHR_IS_WAN_PORT(phyUnit) (!(ATHR_ETHUNIT(phyUnit)==ENET_UNIT_LAN))
 
/* Forward references */
BOOL athr_phy_is_link_alive(int phyUnit);

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if 0
void athr_enable_linkIntrs(void *arg) {

    athr_gmac_t *mac = (athr_gmac_t *)arg;
    int phyUnit = 0, phyAddr = 0;

    /*--- printk("[%s/%d] mac->mac_unit %d\n", __FUNCTION__, __LINE__, mac->mac_unit); ---*/
    /* Enable global PHY link status interrupt */
    athrs27_reg_write(S27_GLOBAL_INTR_MASK_REG, S27_LINK_CHANGE_REG);

    /*--- printk("[%s/%d] mac->mac_unit %d\n", __FUNCTION__, __LINE__, mac->mac_unit); ---*/
    if (mac_has_flag(mac,ETH_SWONLY_MODE)) {
        if (mac->mac_unit == 1) {
            for (phyUnit = 0; phyUnit < S27_PHY_MAX; phyUnit++) {
                phyAddr = S27_PHYADDR(phyUnit);
                s27_wr_phy(1,phyAddr,S27_PHY_INTR_ENABLE,S27_LINK_INTRS);
            }
        }
        return ;
    }

    /*--- printk("[%s/%d] mac->mac_unit %d\n", __FUNCTION__, __LINE__, mac->mac_unit); ---*/
    if (mac->mac_unit == ENET_UNIT_WAN) {
        /*--- printk("[%s] enable UNIT_WAN INT\n", __FUNCTION__); ---*/
        s27_wr_phy(1,S27_PHY4_ADDR,S27_PHY_INTR_ENABLE,S27_LINK_INTRS);
    }
    else {
        for (phyUnit = 0; phyUnit < S27_PHY_MAX - 1; phyUnit++) {
            phyAddr = S27_PHYADDR(phyUnit);
            /*--- printk("[%s] enable INT phy %d\n", __FUNCTION__, phyAddr); ---*/
            s27_wr_phy(1,phyAddr,S27_PHY_INTR_ENABLE,S27_LINK_INTRS);
        }
    }
    return;
}
#endif

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void athr_disable_linkIntrs(void *arg) {

#if 0
    athr_gmac_t *mac = (athr_gmac_t *)arg;
    int phyUnit = 0, phyAddr = 0;

    if (mac_has_flag(mac,ETH_SWONLY_MODE)) {
        if (mac->mac_unit == 1) {
            for (phyUnit = 0; phyUnit < S27_PHY_MAX; phyUnit++) {
                phyAddr = S27_PHYADDR(phyUnit);
                s27_wr_phy(1,phyAddr,S27_PHY_INTR_ENABLE,0x0);
            }
        }
        return ;
    }

    if (mac->mac_unit == ENET_UNIT_WAN) {
        s27_wr_phy(1,S27_PHY4_ADDR,S27_PHY_INTR_ENABLE,0x0);
    } 
    else {
        for (phyUnit = 0; phyUnit < S27_PHY_MAX - 1; phyUnit++) {
            phyAddr = S27_PHYADDR(phyUnit);
            s27_wr_phy(1,phyAddr,S27_PHY_INTR_ENABLE,0x0);
        }
    }
#endif
    return;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if 0
irqreturn_t ar7240_s27_intr(void *arg __attribute__((unused))) {
    int status = 0, intr_reg_val;
    uint32_t phyUnit = 0 ,phyBase = 0 ,phyAddr = 0;
    uint32_t phymask = 0x0;
    uint32_t linkDown = 0x0;
    athr_gmac_t *mac0 = athr_macs[0];
    athr_gmac_t *mac1 = athr_macs[1];

    intr_reg_val = athrs27_reg_read(S27_GLOBAL_INTR_REG);
    if (!intr_reg_val) {
        return IRQ_NONE;
    }

    athrs27_reg_write(S27_GLOBAL_INTR_MASK_REG,0x0);

    /* clear global link interrupt */
    athrs27_reg_write(S27_GLOBAL_INTR_REG,intr_reg_val);

    if (intr_reg_val & S27_LINK_CHANGE_REG) {

       for (phyUnit=0; phyUnit < S27_PHY_MAX; phyUnit++) {

           phyBase = S27_PHYBASE(phyUnit);
           phyAddr = S27_PHYADDR(phyUnit);
           status = s27_rd_phy(1,phyAddr,S27_PHY_INTR_STATUS);

           if(status & S27_LINK_UP) {
               DPRINTF_PHY("LINK UP - Port %d:%x\n",phyAddr,status);
               phymask = (phymask | (1 << phyUnit));
           }
           if(status & S27_LINK_DOWN) {
               DPRINTF_PHY("LINK DOWN - Port %d:%x\n",phyAddr,status);
               phymask = (phymask | (1 << phyUnit));
               linkDown = (linkDown | (1 << phyUnit));
           }
           if(status & S27_LINK_DUPLEX_CHANGE) {
               DPRINTF_PHY("LINK DUPLEX CHANGE - Port %d:%x\n",phyAddr,status);
               phymask = (phymask | (1 << phyUnit));
           }
           if(status & S27_LINK_SPEED_CHANGE) {
               DPRINTF_PHY("LINK SPEED CHANGE %d:%x\n",phyAddr,status);
               phymask = (phymask | (1 << phyUnit));
           }
       }
       for (phyUnit=0; phyUnit < S27_PHY_MAX; phyUnit++) {
           if ((phymask >> phyUnit) & 0x1) {

               phyBase = S27_PHYBASE(phyUnit);
               phyAddr = S27_PHYADDR(phyUnit);

               status = s27_rd_phy(1,phyAddr,S27_PHY_INTR_STATUS);

               if (!athrs27_phy_is_link_alive(phyUnit) && !((linkDown >> phyUnit) & 0x1))
                        continue;

               if(S27_ETHUNIT(phyUnit) == ENET_UNIT_WAN) {
                    if (mac_has_flag(mac1,ETH_SWONLY_MODE)) 
                        mac1->ops->check_link(mac1,phyUnit); 
                    else if (mac_has_flag(mac1,ATHR_DUAL_PHY)) 
                        continue; 
                    else 
                        mac0->ops->check_link(mac0,phyUnit); 
               }
               else {
                    mac1->ops->check_link(mac1,phyUnit);
               }
           }
       }
       athrs27_reg_write(S27_GLOBAL_INTR_MASK_REG,S27_LINK_CHANGE_REG);
   }
   else  {
      DPRINTF_PHY("Spurious link interrupt:%s,status:%x\n",__func__,status);
      athrs27_reg_write(S27_GLOBAL_INTR_MASK_REG,S27_LINK_CHANGE_REG);
   }
   return IRQ_HANDLED;

}
#endif

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
uint32_t athr_gmac_mii32_read(int unit, uint32_t phy_reg) {

    unsigned int addr_temp;
    unsigned int s26_rd_csr_low, s26_rd_csr_high, s26_rd_csr;
    uint16_t data;
    uint8_t phy_address, reg_address;

    addr_temp = phy_reg >> 2;
    data = addr_temp >> 7;

    phy_address = 0x1f;
    reg_address = 0x10;

    athr_gmac_mii_write(unit, phy_address, reg_address, data);

    phy_address = (0x17 & ((addr_temp >> 4) | 0x10));
    reg_address = ((addr_temp << 1) & 0x1e);
    s26_rd_csr_low = (uint32_t) athr_gmac_mii_read(unit, phy_address, reg_address);

    reg_address = reg_address | 0x1;
    s26_rd_csr_high = (uint32_t) athr_gmac_mii_read(unit, phy_address, reg_address);
    s26_rd_csr = (s26_rd_csr_high << 16) | s26_rd_csr_low ;

    return (s26_rd_csr);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void athr_gmac_mii32_write(int unit, uint32_t phy_reg, uint32_t write_data) {

    unsigned int addr_temp;
    uint16_t data;
    uint8_t phy_address, reg_address;

    addr_temp = phy_reg >> 2;
    data = addr_temp >> 7;

    phy_address = 0x1f;
    reg_address = 0x10;

    athr_gmac_mii_write(unit, phy_address, reg_address, data);

    phy_address = (0x17 & ((addr_temp >> 4) | 0x10));
    reg_address = (((addr_temp << 1) & 0x1e) | 0x1);
    data = (write_data >> 16)  & 0xffff;
    athr_gmac_mii_write(unit, phy_address, reg_address, data);

    reg_address = ((addr_temp << 1) & 0x1e);
    data = write_data & 0xffff;
    athr_gmac_mii_write(unit, phy_address, reg_address, data);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
uint16_t int_phy_reg_read(int unit, uint32_t phy_addr, uint8_t reg) {

    unsigned int rddata, i = 100;

    athr_gmac_mii32_write(unit, 0x98, (reg<<16) | (phy_addr<<21) | (1<<27) | (1<<30) | (1<<31));

    do {
        rddata = athr_gmac_mii32_read(unit, 0x98);
    } while ((rddata & (1<<31)) && --i);

    if(i <= 0)
        printk(KERN_ERR "ERROR:%s failed:phy:%d reg:%X rddata:%X\n", __FUNCTION__, phy_addr, reg, rddata);

    return athr_gmac_mii32_read(unit, 0x98) & 0xFFFF;

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void int_phy_reg_write(int unit, uint32_t phy_addr, uint8_t reg, uint16_t data) {

    unsigned int rddata,i = 100;

    athr_gmac_mii32_write(unit, 0x98, (data & 0xFFFF) | (reg<<16) | (phy_addr<<21) | (1<<30) | (1<<31));
    do {
        rddata = athr_gmac_mii32_read(unit, 0x98);
    } while ((rddata & (1<<31)) && --i);

    if(i <= 0)
        printk(KERN_ERR "ERROR:%s failed:phy:%d reg%x\n", __FUNCTION__, phy_addr, reg);

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void athr_auto_neg(int ethUnit __attribute__((unused)),int phyUnit) { 

    int timeout = 100;
    uint16_t phyHwStatus,phyBase,phyAddr;

    phyBase = ATHR_PHYBASE(phyUnit);
    phyAddr = ATHR_PHYADDR(phyUnit);

    if(!is_emu()) {
        int_phy_reg_write(phyBase, phyAddr, ATHR_PHY_CONTROL, ATHR_CTRL_AUTONEGOTIATION_ENABLE | ATHR_CTRL_SOFTWARE_RESET);
    } else {
        int_phy_reg_write(phyBase, phyAddr, ATHR_AUTONEG_ADVERT, ATHR_ADVERTISE_ALL);
        /* Do not advertise 1000 */
        int_phy_reg_write(phyBase, phyAddr, ATHR_1000BASET_CONTROL,0x0);
        int_phy_reg_write(phyBase, phyAddr, ATHR_PHY_CONTROL, ATHR_CTRL_AUTONEGOTIATION_ENABLE | ATHR_CTRL_SOFTWARE_RESET);
    }

    /*
     * After the phy is reset, it takes a little while before
     * it can respond properly.
     */

    printk("Wait for Autoneg to complete\n");

    phyHwStatus = int_phy_reg_read(phyBase,phyAddr, ATHR_PHY_STATUS);

    while(((phyHwStatus & 0x20)!=0x20) && timeout--) 
        phyHwStatus = int_phy_reg_read(phyBase,phyAddr, ATHR_PHY_STATUS);

    /*
     * Wait up to 3 seconds for ALL associated PHYs to finish
     * autonegotiation.  The only way we get out of here sooner is
     * if ALL PHYs are connected AND finish autonegotiation.
     */
    timeout = 20;
    for (;;) {
        phyHwStatus = int_phy_reg_read(phyBase,phyAddr, ATHR_PHY_CONTROL);

        if (ATHR_RESET_DONE(phyHwStatus)) {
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

    printk(MODULE_NAME": unit %d phy addr %x ", phyBase, phyAddr);
}

/******************************************************************************
*
* athr_phy_is_link_alive - test to see if the specified link is alive
*
* RETURNS:
*    TRUE  --> link is alive
*    FALSE --> link is down
*/
BOOL
athr_phy_is_link_alive(int ethUnit __attribute__((unused)))
{
	uint16_t phyHwStatus;
	uint32_t phyBase;
	uint32_t phyAddr;
        int phyUnit = 0;

	phyBase = ATHR_PHYBASE(phyUnit);
	phyAddr = ATHR_PHYADDR(phyUnit);
	phyHwStatus = int_phy_reg_read(phyBase,phyAddr, ATHR_PHY_SPEC_STATUS);

	if (phyHwStatus & ATHR_STATUS_LINK_PASS) {
		return TRUE;
	}

	return FALSE;
}

/******************************************************************************
*
* athr_phy_setup - reset and setup the PHY associated with
* the specified MAC unit number.
*
* Resets the associated PHY port.
*
* RETURNS:
*    TRUE  --> associated PHY is alive
*    FALSE --> no LINKs on this ethernet unit
*/
BOOL athr_phy_setup(void *arg) {

    int       phyUnit = 0;
    int       liveLinks = 0;
    athr_gmac_t *mac = (athr_gmac_t *)arg;
    int ethUnit = mac->mac_unit;

    athr_auto_neg(ethUnit, phyUnit);

    if (athr_phy_is_link_alive(phyUnit)) {
        liveLinks++;
        ATHR_IS_PHY_ALIVE(phyUnit) = TRUE;
    } else {
        ATHR_IS_PHY_ALIVE(phyUnit) = FALSE;
    }
    return (liveLinks > 0);
}

/******************************************************************************
*
* athr_phy_is_fdx - Determines whether the phy ports associated with the
* specified device are FULL or HALF duplex.
*
* RETURNS:
*    1 --> FULL
*    0 --> HALF
*/
int
athr_phy_is_fdx(int ethUnit __attribute__((unused)),int phyUnit)
{
    uint32_t  phyBase;
    uint32_t  phyAddr;
    uint16_t  phyHwStatus;
    int       ii = 200;

    phyUnit = 0; /* F2e has only one phyUnit */

    if (athr_phy_is_link_alive(phyUnit)) {

         phyBase = ATHR_PHYBASE(phyUnit);
         phyAddr = ATHR_PHYADDR(phyUnit);

         do {
                phyHwStatus = int_phy_reg_read(phyBase,phyAddr,ATHR_PHY_SPEC_STATUS);
                mdelay(10);
          } while((!(phyHwStatus & ATHR_STATUS_RESOVLED)) && --ii);
          
          if (phyHwStatus & ATHER_STATUS_FULL_DUPLEX) {
                return TRUE;
          }
    }
    return FALSE;
}

/******************************************************************************
*
* athr_phy_speed - Determines the speed of phy ports associated with the
* specified device.
*
* RETURNS:
*               ATHR_PHY_SPEED_10T, ATHR_PHY_SPEED_100T;
*               ATHR_PHY_SPEED_1000T;
*/

int
athr_phy_speed(int ethUnit __attribute__((unused)),int phyUnit)
{
    uint16_t  phyHwStatus;
    uint32_t  phyBase;
    uint32_t  phyAddr;
    int       ii = 200;
    
 
    phyUnit = 0; /* F2phy  has only one phyUnit */


    if (athr_phy_is_link_alive(phyUnit)) {

        phyBase = ATHR_PHYBASE(phyUnit);
        phyAddr = ATHR_PHYADDR(phyUnit);
        do {
            phyHwStatus = int_phy_reg_read(phyBase,phyAddr,ATHR_PHY_SPEC_STATUS);
            mdelay(10);
        } while((!(phyHwStatus & ATHR_STATUS_RESOVLED)) && --ii);

        phyHwStatus = ((phyHwStatus & ATHER_STATUS_LINK_MASK) >>
                       ATHER_STATUS_LINK_SHIFT);

        switch(phyHwStatus) {
        case 0:
            return ATHR_PHY_SPEED_10T;
        case 1:
            return ATHR_PHY_SPEED_100T;
        case 2:
            return ATHR_PHY_SPEED_1000T;
        default:
            printk("Unkown speed read!\n");
        }
    }

    //printk("athr_phy_speed: link down, returning 10t\n");
    return ATHR_PHY_SPEED_10T;
}

/*****************************************************************************
*
* athr_phy_is_up -- checks for significant changes in PHY state.
*
* A "significant change" is:
*     dropped link (e.g. ethernet cable unplugged) OR
*     autonegotiation completed + link (e.g. ethernet cable plugged in)
*
* When a PHY is plugged in, phyLinkGained is called.
* When a PHY is unplugged, phyLinkLost is called.
*/

int athr_phy_is_up(int ethUnit __attribute__((unused))) {

    int           phyUnit;
    uint16_t      phyHwStatus, phyHwControl;
    athrPhyInfo_t *lastStatus;
    int           linkCount   = 0;
    int           lostLinks   = 0;
    int           gainedLinks = 0;
    uint32_t      phyBase;
    uint32_t      phyAddr;

    for (phyUnit=0; phyUnit < 1; phyUnit++) {

        phyBase = ATHR_PHYBASE(phyUnit);
        phyAddr = ATHR_PHYADDR(phyUnit);

        lastStatus = &athrPhyInfo[phyUnit];

        if (lastStatus->isPhyAlive) { /* last known link status was ALIVE */

            phyHwStatus = int_phy_reg_read(phyBase,phyAddr,ATHR_PHY_SPEC_STATUS);

            /* See if we've lost link */
            if (phyHwStatus & ATHR_STATUS_LINK_PASS) { /* check realtime link */
                linkCount++;
            } else {
                phyHwStatus = int_phy_reg_read(phyBase,phyAddr,ATHR_PHY_STATUS);
                /* If realtime failed check link in latch register before asserting link down. */
                if (phyHwStatus & ATHR_LATCH_LINK_PASS) {
                    linkCount++;
                } else {
                    lostLinks++;
                }
                lastStatus->isPhyAlive = FALSE;
            }
        } else { /* last known link status was DEAD */

            /* Check for reset complete */
            phyHwControl = int_phy_reg_read(phyBase,phyAddr,ATHR_PHY_CONTROL);

            if (!ATHR_RESET_DONE(phyHwControl))
                continue;

            phyHwControl = int_phy_reg_read(phyBase,phyAddr,ATHR_PHY_CONTROL);

            /* Check for AutoNegotiation complete */ 
            phyHwStatus = int_phy_reg_read(phyBase,phyAddr,ATHR_PHY_STATUS);

            if ((!(phyHwControl & ATHR_CTRL_AUTONEGOTIATION_ENABLE)) || ATHR_AUTONEG_DONE(phyHwStatus)) {
                phyHwStatus = int_phy_reg_read(phyBase,phyAddr,ATHR_PHY_SPEC_STATUS);

                if (phyHwStatus & ATHR_STATUS_LINK_PASS) {
                    gainedLinks++;
                    linkCount++;
                    lastStatus->isPhyAlive = TRUE;
                    mdelay(3000);
                }  
            }
        }
    }
    return (linkCount);

}
/* Place holders */

static int 
athr_reg_init(void *arg __attribute__((unused)))
{
    /* Feeding internal Clk to F2e */
    /*--- athr_reg_wr(ATHR_GMAC_XMII_CONFIG,0x0); ---*/ 
    athr_reg_wr(ATHR_GMAC_ETH_CFG, ATHR_GMAC_ETH_CFG_RMII_MASTER_MODE | ATHR_GMAC_ETH_CFG_SW_APB_ACCESS | ATHR_GMAC_ETH_CFG_SW_PHY_SWAP); 

    athr_reg_wr(ATH_APB_BASE + 0x300000 + 0x4, (1<<10)); 
    athr_reg_wr(ATH_APB_BASE + 0x300000 + 0x8, (1<<28)); 

    athr_reg_wr(ATHR_GMAC_ETH_CFG, ATHR_GMAC_ETH_CFG_RMII_MASTER_MODE | ATHR_GMAC_ETH_CFG_SW_PHY_SWAP); 
    return 0;
}

int athrsf2_register_ops(void *arg)
{
  athr_gmac_t *mac   = (athr_gmac_t *) arg;
  athr_phy_ops_t *ops = mac->phy;

  if(!ops)
     ops = kmalloc(sizeof(athr_phy_ops_t), GFP_KERNEL);

  memset(ops,0,sizeof(athr_phy_ops_t));

  ops->mac            =  mac;
  ops->is_up          =  athr_phy_is_up;
  ops->is_alive       =  athr_phy_is_link_alive;
  ops->speed          =  athr_phy_speed;
  ops->is_fdx         =  athr_phy_is_fdx;
  ops->ioctl          =  NULL;
  ops->setup          =  athr_phy_setup;
  ops->stab_wr        =  NULL;
  ops->link_isr       =  NULL;
  ops->en_link_intrs  =  NULL;
  ops->dis_link_intrs =  NULL;
  ops->read_phy_reg   =  NULL;
  ops->write_phy_reg  =  NULL;
  ops->read_mac_reg   =  NULL;
  ops->write_mac_reg  =  NULL;
  ops->init           =  athr_reg_init;
  ops->port_map       =  0x1;

  mac->phy = ops;

  mac->name = MODULE_NAME;

  return 0;
}

