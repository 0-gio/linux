/*-------------------------------------------------------------------------------------*\

    $Header$

    $Id$

    $Log$

\*-------------------------------------------------------------------------------------*/
#include <linux/kernel.h>
#include <linux/delay.h>
#include <asm/arch/puma5_hardware.h>
#include <asm/arch/puma5.h>
#include <mach/gpio.h>
#include "cpswhalcommon_stddef.h"
#include "cpswhalcommon_miimdio_regs.h"
#include "mdio.h"
#include "ath_phy.h"
#include "../avm_cpmac/cpmac_puma_if.h"

/*--- #define DEBUG_CPMAC ---*/
/*--- #define DBG_CPMAC(args...)      printk(args) ---*/
#define DBG_CPMAC(args...)

#define CONFIG_SWITCH_8316 1

typedef struct _phy_device PHY_DEVICE;
extern bit32u _cpswHalCommonMiiMdioUserAccessRead (PHY_DEVICE *PhyDev, bit32u regadr, bit32u phyadr);
extern void   _cpswHalCommonMiiMdioUserAccessWrite(PHY_DEVICE *PhyDev, bit32u regadr, bit32u phyadr, bit32u data);

/*--- ein paar Register- Definitionen ---*/
struct mdio_regs         *MDIO       = (struct mdio_regs *)&(*(volatile unsigned int *)AVALANCHE_MDIO_BASE);
/*--- struct cpgmac_f_regs     *CPGMAC_F   = NULL; ---*/


#define ARM_PLLDIV4_OFFSET 0x160
#define MHZ(x) ((x) * 1000 * 1000)
#define AVALANCHE_ARM_PLL_BASE (IO_ADDRESS(0x08620000))
#define ARM_PLLM_OFFSET 0x110
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int GetPLLClock(unsigned int pll_offset) {

    unsigned int pllmul = *((volatile unsigned int *)(AVALANCHE_ARM_PLL_BASE+ARM_PLLM_OFFSET)) & 0x3F;
    unsigned int plldiv = *((volatile unsigned int *)(AVALANCHE_ARM_PLL_BASE+pll_offset)) & 0x1F;
    return (((pllmul+1) * MHZ(25)) / (plldiv+1));

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int GetSystem_Clock(void) {
    return GetPLLClock(ARM_PLLDIV4_OFFSET);
}

extern void cpmac_puma_printk(const char *text, unsigned int line);
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void puma_mdio_write(void *phy_dev, 
                     unsigned short regadr,
                     unsigned short phyadr,
                     unsigned short value) {

    _cpswHalCommonMiiMdioUserAccessWrite((PHY_DEVICE *) phy_dev,
                                         (bit32u) regadr,
                                         (bit32u) phyadr,
                                         (bit32u) value);

    /*--- cpmac_puma_printk(__FUNCTION__, __LINE__); ---*/ /* FIXME */
    /*--- MDIO->user[0].access.Reg = (MDIO_USER_ACCESS_GO + ---*/ 
                                /*--- MDIO_USER_ACCESS_WRITE + ---*/
                                /*--- MDIO_USER_ACCESS_REGADDR(address & 0x1F ) + ---*/
                                /*--- MDIO_USER_ACCESS_PHYADDR(phy) + ---*/
                                /*--- value); ---*/
    /*--- MDIO->userintraw = 1; ---*/
    /*--- while(!MDIO->userintraw) ---*/
        /*--- ; ---*/
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int puma_mdio_read(void *phy_dev, unsigned short address, unsigned short phy) {
    return _cpswHalCommonMiiMdioUserAccessRead((PHY_DEVICE *) phy_dev, 
                                               (bit32u)       address, 
                                               (bit32u)       phy);

    /*--- cpmac_puma_printk(__FUNCTION__, __LINE__); ---*/ /* FIXME */
    /*--- MDIO->user[0].access.Reg = (MDIO_USER_ACCESS_GO + ---*/ 
                                /*--- MDIO_USER_ACCESS_REGADDR(address & 0x1F ) + ---*/
                                /*--- MDIO_USER_ACCESS_PHYADDR(phy)); ---*/

    /*--- MDIO->userintraw = 1; ---*/
    /*--- while(!MDIO->userintraw) ---*/
        /*--- ; ---*/
      
    /*--- return MDIO->user[0].access.Bits.data; ---*/
}

#if 0
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if defined(CONFIG_SWITCH_8316)
unsigned int ath_mdio_read(unsigned short address) {

#if 1
    unsigned int tmp, tmp1, reg_addr;

    reg_addr = (address & 0xfffffffc);
    puma_mdio_write(0x18, 0, (reg_addr >> 9) & 0x1ff);
    tmp = puma_mdio_read(0x10 | ((reg_addr >> 6) & 0x7), (reg_addr >> 1) & 0x1F);
    /*--- DBG_MDIO("[ath_mdio_read32]: low16bit 0x%x\n", tmp); ---*/
    tmp1 = puma_mdio_read(0x10 | ((reg_addr >> 6) & 0x7), ((reg_addr >> 1) & 0x1F) + 1);
    /*--- DBG_MDIO("[ath_mdio_read32]: high16bit 0x%x\n", tmp1); ---*/
    return (tmp | (tmp1 << 16));
#else
    unsigned int tmp, reg_addr, phy_addr;

    reg_addr = (address & 0xfffffffc) >> 1;
    phy_addr = ((0x10 | ((reg_addr >> 5) & 0x7))<<5);
    puma_mdio_write(1, (0x18<<5), (reg_addr >> 8) & 0x1ff);
    tmp = puma_mdio_read(1, phy_addr + (reg_addr & 0x1F));
    reg_addr++;
    return (tmp | (puma_mdio_read(1, phy_addr + (reg_addr & 0x1F)) << 16));
#endif
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void ath_mdio_write(unsigned short address, unsigned int value) {

#if 1
    unsigned int reg_addr;

    reg_addr = (address & 0xfffffffc);
    puma_mdio_write(0x18, 0, (reg_addr >> 9) & 0x1ff);
    puma_mdio_write(0x10 | ((reg_addr >> 6) & 0x7), ((reg_addr >> 1) & 0x1F) + 1, value >> 16);
    puma_mdio_write(0x10 | ((reg_addr >> 6) & 0x7), (reg_addr >> 1) & 0x1F, value & 0xFFFF);
#else
    unsigned int reg_addr, phy_addr;

    reg_addr = (address & 0xfffffffc) >> 1;
    phy_addr = ((0x10 | ((reg_addr >> 5) & 0x7))<<5);
    reg_addr++;
    puma_mdio_write(1, (0x18<<5), (reg_addr >> 8) & 0x1ff);
    puma_mdio_write(1, phy_addr + (reg_addr & 0x1F), (value >> 16) & 0xffff);
    reg_addr--;
    puma_mdio_write(1, phy_addr + (reg_addr & 0x1F), value & 0xffff);
#endif
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void init_atheros_switch(int id) {

    int port, tmp;
#if defined(DEBUG_CPMAC)
    display_ath_regs(ATH_CONTROL);    /*--- Control Register ---*/
    display_ath_regs(ATH_PORT_CONTROL);    /*--- PORT-Control Register ---*/
    display_ath_regs(ATH_MDIO);    /*--- PORT-Control Register ---*/
#endif

    for (port=0;port<5;port++) {
        puma_mdio_write(port, ATHR_AUTONEG_ADVERT, ATHR_ADVERTISE_ALL);
        puma_mdio_write(port, ATHR_PHY_CONTROL, ATHR_CTRL_SOFTWARE_RESET + ATHR_CTRL_AUTONEGOTIATION_ENABLE);
    }

    ssleep(2);

    tmp = ath_mdio_read(0);
    ath_mdio_write(0x0, (1<<24)+tmp);

    for (port = 0x200; port < 0x600; port+=0x100) {
        ath_mdio_write(port, ATH_PORT_STATUS_LINKEN);
    }

    ath_mdio_write(0x38, 0xc000050e);
    ath_mdio_write(0x104, 0x6004);

    if (id == ID_AR8316) {
        ath_mdio_write(0x78, (0xF<<4));

        tmp = ath_mdio_read(0x108);
        tmp |= ((1<<24)|(1<<2));
        ath_mdio_write(0x108, tmp);

        ath_mdio_write(0x100, 0x7E);
        ath_mdio_write(0x2C, 0x3F3F3F);

        /*--- MAC0_MAC_MODE -> 1 - MAC0_GMII_EN -> 1 - MAC0_RGMII_EN -> 0 - MAC5_MAC_MODE	-> 1 - PHY_PLL_ON -> 1 ---*/
        ath_mdio_write(0x08, 0x010E5B71);

    }

    /*--- ath_mdio_write(0x60, 0xffffffff); ---*/       /*--- Priority-Mapping ---*/
    /*--- ath_mdio_write(0x64, 0xaaaaaaaa); ---*/
    /*--- ath_mdio_write(0x68, 0x55555555); ---*/    
    /*--- ath_mdio_write(0x6c, 0x0); ---*/    
    /*--- ath_mdio_write(0x70, 0x41af); ---*/

#if defined(DEBUG_CPMAC)
    display_ath_regs(ATH_CONTROL);    /*--- Control Register ---*/
    display_ath_regs(ATH_PORT_CONTROL);    /*--- PORT-Control Register ---*/
    display_ath_regs(ATH_MDIO);    /*--- PORT-Control Register ---*/
#endif
 
}

#endif /*--- #if defined(CONFIG_SWITCH_8316) ---*/
#endif /*--- #if 0 ---*/

/*------------------------------------------------------------------------------------------*\
 * Performs output voltage amplitude adjustments as per ET1011C errata. 
 * Note : Expects PHY to be in FOUND state
\*------------------------------------------------------------------------------------------*/
#if !defined(CONFIG_SWITCH_8316)
void _fixup_et1011c_phy (unsigned int PhyNum) {

    unsigned short tmp;
    DBG_CPMAC("Setting PHY %d registers as per ET1011C errata...\n", PhyNum);

    /*--- MdioSetBits (PhyNum, 0, 11); ---*/
    tmp = puma_mdio_read(PhyNum, 0);
    puma_mdio_write(PhyNum, 0, tmp | 11);

    /*--- MdioSetBits (PhyNum, 18, (1<<2)); ---*/
    tmp = puma_mdio_read(PhyNum, 18);
    puma_mdio_write(PhyNum, 18, tmp | (1<<2));

    puma_mdio_write(PhyNum, 16, 0x8805);
    puma_mdio_write(PhyNum, 17, 0xF03E);
    puma_mdio_write(PhyNum, 16, 0x8806);
    puma_mdio_write(PhyNum, 17, 0x003E);
    puma_mdio_write(PhyNum, 16, 0x8807);
    puma_mdio_write(PhyNum, 17, 0x1F00);

    /*--- MdioClearBits (PhyNum, 18, (1<<2)); ---*/
    tmp = puma_mdio_read(PhyNum, 18);
    puma_mdio_write(PhyNum, 18, tmp & ~(1<<2));

    /*--- MdioClearBits (PhyNum, 0, 11); ---*/
    tmp = puma_mdio_read(PhyNum, 0);
    puma_mdio_write(PhyNum, 0, tmp & ~11);

    return;
}
#endif /*--- #if !defined(CONFIG_SWITCH_8316) ---*/


#if 0
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void hw_setup(void) {

    cpmac_puma_printk(__FUNCTION__, __LINE__); /* FIXME */

    /*--- mdio- enable ---*/
    MDIO->control.Bits.clk_div = GetSystem_Clock()/MHZ(1);
    MDIO->control.Bits.enable = 1;
    ssleep(1);

#if defined(CONFIG_SWITCH_8316)
    {
        unsigned int    id;
        DBG_CPMAC("init Switch\n");
        id = ath_mdio_read(0);
        id &= 0xFFFF;
        DBG_CPMAC("id %d\n", id);
        if ((id == ID_AR8216) || (id == ID_AR8316)) {
            DBG_CPMAC("init_atheros 0x%x\n", id);
            init_atheros_switch(id);
        } else {
            DBG_CPMAC("<unknown Switch> 0x%x\n", id);
        }
    }
#else
    if (0x282 != puma_mdio_read(1, 2)) {    /*--- read VersionRegister ---*/
        DBG_CPMAC("<unknown PHY-Version>\n");
        return;
    }

    Enqueue_Timer(0 , TIMER_NO_LINK, timer_getvalue() + AUTO_MDIX_WAIT);
    _fixup_et1011c_phy(1);
#endif /*--- #if !defined(CONFIG_SWITCH_8316) ---*/

}
#endif /*--- #if 0 ---*/


/*------------------------------------------------------------------------------------------*\
 * beim Demoboard muss manuell auf 1000MBit und 100MBit umgestellt werden
\*------------------------------------------------------------------------------------------*/
#if 0
#if !defined(CONFIG_SWITCH_8316)
#define LINK_1000       (1<<6)
#define LINK_100        (1<<13)
#define LINK_10          0
void cpmac_link_timer(void) {
    
    unsigned short tmp = puma_mdio_read(1, 0);
    
    switch (tmp & ((1<<13)|(1<<6))) {
        case LINK_1000:    
            if (!CPGMAC_F->MAC_CONTROL.Bits.gig) {
                DBG_CPMAC("set GBit\n");
                CPGMAC_F->MAC_CONTROL.Bits.gig = 1;
                CPGMAC_F->MAC_CONTROL.Bits.gig_force = 1;
            }
            break;
        case LINK_100:
        case LINK_10:
            if (CPGMAC_F->MAC_CONTROL.Bits.gig) {
                DBG_CPMAC("set 10/100MBit\n");
                CPGMAC_F->MAC_CONTROL.Bits.gig = 0;
                CPGMAC_F->MAC_CONTROL.Bits.gig_force = 0;
            }
            break;
    }

    return;
}
#endif /*--- #if !defined(CONFIG_SWITCH_8316) ---*/
#endif /*--- #if 0 ---*/

