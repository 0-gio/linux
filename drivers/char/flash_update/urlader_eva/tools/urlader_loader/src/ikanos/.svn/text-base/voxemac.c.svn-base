/*-------------------------------------------------------------------------------------*\

    $Header$

    $Id$

    $Log$

\*-------------------------------------------------------------------------------------*/
#include "_stdio.h"
#include "hw.h"
#include "mdio.h"
#include "urlader_config.h"
#include "errors.h"
#include "env.h"
#include "target.h"
#include "memory.h"
#include "support.h"
#include "queue.h"
#include "ip.h"
#include "xmac.h"
#include "timer.h"
#include "main.h"
#include "hw_nwss.h"

#include "ath_phy.h"

#include "seth.h"

#ifndef NDEBUG
#define DEBUG_CPMAC
#define DBG_MDIO(args...)
#define DBG_CPMAC(args...)      /*--- DebugPrintf(args) ---*/
#else
#define DBG_CPMAC(args...)      /*--- DebugPrintf(args) ---*/
#define DBG_MDIO(args...)
#endif

eth_HwAddress sed_ethMacAddr = {0x00,0x04,0x0E,0xFF,0xFF,0x01};

extern unsigned int DATA_END;
struct _urlader_config_ *urlader_config = (struct _urlader_config_ *)&DATA_END;

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
extern unsigned int mdio_read(int phy, int addr);
extern void mdio_write(int phy , int addr, int value);
extern void unreset_switch(void);

#if 0
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned short Cpmac_Rnd(void) { 

#define PRNG_SEED1  0xb9000098
#define PRNG_SEED2  0xb900009C
#define PRNG_CTRL   0xb90000A0

    unsigned int tmp;

    *(volatile unsigned int *)PRNG_SEED2 = 0x12345678;
    *(volatile unsigned int *)PRNG_SEED1 = 0x87654321;
    *(volatile unsigned int *)PRNG_CTRL = 0x240;

    tmp |= *(volatile unsigned int *)PRNG_SEED2;
    tmp |= *(volatile unsigned int *)PRNG_SEED1;

    return (unsigned short)tmp;

}
#endif

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int mdio_read(int phy, int addr) {
    volatile unsigned int *const MasterAddrRegister = (volatile unsigned int *)0xb9110084;
    volatile unsigned int *const MasterReadRegister = (volatile unsigned int *)0xb9110088;
    volatile unsigned int *const MasterStatusRegister = (volatile unsigned int *)0xb911008C;
    volatile unsigned int *const MasterReadDataRegister = (volatile unsigned int *)0xb9110090;

    delay(10);
    while(*MasterStatusRegister & ((1 << 1) | (1 << 0))) {
        DBG_MDIO("[mdio-wait]");
    }
    *MasterAddrRegister = addr | (phy << 5);
    *MasterReadRegister;  /*--- start read operation ---*/
    while(*MasterStatusRegister & (1 << 0)) {
        DBG_MDIO("[mdio-read]");
    }
    return *MasterReadDataRegister;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void mdio_write(int phy , int addr, int value) {
    volatile unsigned int *const MasterWriteDataRegister = (volatile unsigned int *)0xb9110080;
    volatile unsigned int *const MasterAddrRegister = (volatile unsigned int *)0xb9110084;
    volatile unsigned int *const MasterStatusRegister = (volatile unsigned int *)0xb911008C;

    delay(10);
    while(*MasterStatusRegister & ((1 << 1) | (1 << 0))) {
        DBG_MDIO("[mdio-wait]");
    }
    *MasterAddrRegister = addr | (phy << 5);
    *MasterWriteDataRegister = value;
    while(*MasterStatusRegister & (1 << 1)) {
        DBG_MDIO("[mdio-write]");
    }
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if defined(CONFIG_SWITCH_8216) || defined(CONFIG_SWITCH_8316)
unsigned int ath_mdio_read(unsigned short address) {

    unsigned int tmp, tmp1, reg_addr;

    reg_addr = (address & 0xfffffffc);
    mdio_write(0x18, 0, (reg_addr >> 9) & 0x1ff);
    tmp = mdio_read(0x10 | ((reg_addr >> 6) & 0x7), (reg_addr >> 1) & 0x1F);
    DBG_MDIO("[ath_mdio_read32]: low16bit 0x%x\n", tmp);
    tmp1 = mdio_read(0x10 | ((reg_addr >> 6) & 0x7), ((reg_addr >> 1) & 0x1F) + 1);
    DBG_MDIO("[ath_mdio_read32]: high16bit 0x%x\n", tmp1);
    return (tmp | (tmp1 << 16));
}
#endif /*--- #if defined(CONFIG_SWITCH_8216) ---*/

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if defined(CONFIG_SWITCH_8216) || defined(CONFIG_SWITCH_8316)
void ath_mdio_write(unsigned short address, unsigned int value) {

    unsigned int reg_addr;

    reg_addr = (address & 0xfffffffc);
    mdio_write(0x18, 0, (reg_addr >> 9) & 0x1ff);
    mdio_write(0x10 | ((reg_addr >> 6) & 0x7), ((reg_addr >> 1) & 0x1F) + 1, value >> 16);
    mdio_write(0x10 | ((reg_addr >> 6) & 0x7), (reg_addr >> 1) & 0x1F, value & 0xFFFF);
}
#endif /*--- #if defined(CONFIG_SWITCH_8216) ---*/


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if defined(CONFIG_SWITCH_8216) || defined(CONFIG_SWITCH_8316)
void init_atheros(int ath8316) {

    int tmp;

#if 0
    for (port=0;port<5;port++) {
        mdio_write(port, ATHR_AUTONEG_ADVERT, ATHR_ADVERTISE_ALL);
        mdio_write(port, ATHR_PHY_CONTROL, ATHR_CTRL_SOFTWARE_RESET + ATHR_CTRL_AUTONEGOTIATION_ENABLE);
    }

    delay(2000);
#endif

    ath_mdio_write(0, (1<<31));
    while (ath_mdio_read(0) & (1<<31))
        ;

#if defined(CONFIG_SWITCH_8216)
    tmp = ath_mdio_read(0);
    ath_mdio_write(0x0, (1<<24)|tmp);
#endif

#if defined(CONFIG_SWITCH_8316)
    if (ath8316) {
        ath_mdio_write(0x78, (0xF<<4));

        tmp = ath_mdio_read(0x108);
        tmp |= ((1<<24)|(1<<2));
        ath_mdio_write(0x108, tmp);

        ath_mdio_write(0x100, 0x7e);
        ath_mdio_write(0x2C, 0x3F003F);     /*--- unknown UNIcast werden auch zum CPU-Port geleitet ---*/
        ath_mdio_write(0x08, 0x010E5B71);       /*--- GMII-MAC mode ---*/
    }
#endif

}
#endif /*--- #if defined(CONFIG_SWITCH_8216) || defined(CONFIG_SWITCH_8316) ---*/

/*------------------------------------------------------------------------------------------*\
 * init CPGMAC_F functions
\*------------------------------------------------------------------------------------------*/
unsigned int Cpmac_Init (void) {


    voxEmac_init2(sed_ethMacAddr); /*--- 6 byte ethernet addr for this port ---*/

    unreset_switch();
#if defined(CONFIG_SWITCH_8216)
    init_atheros(0);
#endif /*--- #if defined(CONFIG_SWITCH_8216) ---*/
#if defined(CONFIG_SWITCH_8316)
    init_atheros(1);
#endif /*--- #if defined(CONFIG_SWITCH_8316) ---*/

#if defined(CONFIG_SWITCH_8316) || defined(CONFIG_SWITCH_8216)
    {
        unsigned int port;

        for (port = 0x200; port < 0x600; port+=0x100) {
            ath_mdio_write(port, ATH_PORT_STATUS_LINKEN);
        }
    }

    ath_mdio_write(0x38, 0xc000050e);
    ath_mdio_write(0x104, 0x6004);
#endif /*--- #if defined(CONFIG_SWITCH_8316) || defined(CONFIG_SWITCH_8216) ---*/

    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int cpmac_action(Item *buffer, unsigned int control) {

    int i;
    unsigned char *src, *dest = sed_ethMacAddr;

    if (control == CONTROL_RX) {
        buffer->Buffer.Dword = 0;
        while (0 == buffer->Buffer.Dword) {
            buffer->Buffer.Dword = sethReceive(buffer->Data);
        }
        buffer->pData = buffer->Data;

        src = buffer->pData;
        for (i=0;i<sizeof(eth_HwAddress);i++) {
            if (*src++ != *dest++)
                return 1;
        }
        return SUCCESS;
    } else {
        sethTransmit(buffer->Buffer.Dword, buffer->Data);
        return SUCCESS;
    }
}


