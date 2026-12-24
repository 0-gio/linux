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
/*--- #define DEBUG_CPMAC ---*/
#define DBG_MDIO(args...)       /*--- DebugPrintf(args) ---*/
#define DBG_CPMAC(args...)      /*--- DebugPrintf(args) ---*/
#else
#define DBG_CPMAC(args...)      /*--- DebugPrintf(args) ---*/
#define DBG_MDIO(args...)
#endif

extern eth_HwAddress sed_ethMacAddr;
extern eth_HwAddress sed_ethBcastAddr;

Queue           CPMAC_Rx_Queue;
extern Queue    free_Queue;
extern Queue    ip_Queue;
extern Queue    eth_Tx_Queue;

extern struct _urlader_config_ *urlader_config;
extern unsigned int feature_low;

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
extern void unreset_switch(void);

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned short Cpmac_Rnd(void) { 

#define PRNG_SEED1  0xb9000098
#define PRNG_SEED2  0xb900009C
#define PRNG_CTRL   0xb90000A0

    unsigned int tmp = *(volatile unsigned int *)PRNG_SEED2;

    *(volatile unsigned int *)PRNG_SEED2 = 0x12345678;
    *(volatile unsigned int *)PRNG_SEED1 = 0x87654321;
    *(volatile unsigned int *)PRNG_CTRL = 0x240;

    tmp |= *(volatile unsigned int *)PRNG_SEED2;
    tmp |= *(volatile unsigned int *)PRNG_SEED1;

    return (unsigned short)tmp;

}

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
    /*--- DBG_MDIO("[ath_mdio_read32]: low16bit 0x%x\n", tmp); ---*/
    tmp1 = mdio_read(0x10 | ((reg_addr >> 6) & 0x7), ((reg_addr >> 1) & 0x1F) + 1);
    /*--- DBG_MDIO("[ath_mdio_read32]: high16bit 0x%x\n", tmp1); ---*/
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
#if 0
void init_vitesse(void) {

    unsigned int tmp;

    mdio_write(0, 31, 0x52B5);      /*--- set extended Register-mode tr ---*/

    mdio_write(0, 18, 0x9e);
    mdio_write(0, 17, 0xdd39);
    mdio_write(0, 16, 0x87aa);

          mdio_write (0, 16, 0xa7b4);
    tmp = mdio_read  (0, 18);
          mdio_write (0, 18, tmp);
    tmp = mdio_read  (0, 17);
    tmp = (tmp & ~0x003f) | 0x003c;
          mdio_write (0, 17, tmp);
          mdio_write (0, 16, 0x87b4);

          mdio_write (0, 16, 0xa794);
    tmp = mdio_read  (0, 18);
          mdio_write (0, 18, tmp);
    tmp = mdio_read  (0, 17);
    tmp = (tmp & ~0x003f) | 0x003e;
          mdio_write (0, 17, tmp);
          mdio_write (0, 16, 0x8794);

          mdio_write (0, 18, 0xf7);
          mdio_write (0, 17, 0xbe36);
          mdio_write (0, 16, 0x879e);

          mdio_write (0, 16, 0xa7a0);
    tmp = mdio_read  (0, 18);
          mdio_write (0, 18, tmp);
    tmp = mdio_read  (0, 17);
    tmp = (tmp & ~0x003f) | 0x0034;
          mdio_write (0, 17, tmp);
          mdio_write (0, 16, 0x87a0);

          mdio_write (0, 18, 0x3c);
          mdio_write (0, 17, 0xf3cf);
          mdio_write (0, 16, 0x87a2);

          mdio_write (0, 18, 0x3c);
          mdio_write (0, 17, 0xd287);
          mdio_write (0, 16, 0x87a6);

          mdio_write (0, 16, 0xa7a8);
    tmp = mdio_read  (0, 18);
          mdio_write (0, 18, tmp);
    tmp = mdio_read  (0, 17);
    tmp = (tmp & ~0x0fff) | 0x0125;
          mdio_write (0, 17, tmp);
          mdio_write (0, 16, 0x87a8);

          mdio_write (0, 16, 0xa7fa);
    tmp = mdio_read  (0, 18);
          mdio_write (0, 18, tmp);
    tmp = mdio_read  (0, 17);
    tmp &= ~0x0008;
    tmp |=  0x0008 | 0x0008;
          mdio_write (0, 17, tmp);
          mdio_write (0, 16, 0x87fa);

    mdio_write(0, 31, 0);      /*--- disable extended Register-mode ---*/

}
#endif

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if defined(CONFIG_SWITCH_8216) || defined(CONFIG_SWITCH_8316)
void init_atheros(int ath8316) {

    int   port, tmp;
    char *p;

#if defined(DEBUG_CPMAC)
    display_ath_regs(ATH_CONTROL);    /*--- Control Register ---*/
    display_ath_regs(ATH_PORT_CONTROL);    /*--- PORT-Control Register ---*/
    display_ath_regs(ATH_MDIO);    /*--- PORT-Control Register ---*/
#endif

    ath_mdio_write(0x0, (1<<31));
    while (ath_mdio_read(0) & (1<<31))
        ;

    p = sys_getenv("prompt");
    if (p && strcmp(p, "disable_vlan")) {
        for (port = 0x200; port < 0x600; port+=0x100) {
            ath_mdio_write(port, ATH_PORT_STATUS_LINKEN);
            tmp = ath_mdio_read(port + AR8x16_PORT_VLAN_OFFSET);
            tmp &= ~ATH_PORT_VLAN_VID_MEM_MASK;
            tmp |= ATH_PORT_VLAN_VID_MEM_VALUE((1 << 0)); /* Port 0 = CPU port */
            /*--- DebugPrintf("set Port 0x%x = 0x%x\n", port + AR8216_PORT_VLAN_OFFSET, tmp); ---*/
            ath_mdio_write(port + AR8x16_PORT_VLAN_OFFSET, tmp);
        }
    } 

    if (ath8316) {
        /*--- DebugPrintf("[init ATH_8316]\n"); ---*/

        ath_mdio_write(0x78, (0xF<<4));

        tmp = ath_mdio_read(0x108);
        tmp |= ((1<<24)|(1<<2));
        ath_mdio_write(0x108, tmp);

        ath_mdio_write(0x100, 0x7e);

        /*--- ath_mdio_write(0x100, 0x7d); ---*/
        ath_mdio_write(0x2C, 0x3F003F);     /*--- unknown UNIcast werden auch zum CPU-Port geleitet ---*/
        /*--- ath_mdio_write(0x08, 0x010E5B61); ---*/       /*--- GMII-PHY mode ---*/
        ath_mdio_write(0x08, 0x010E5B71);       /*--- GMII-MAC mode ---*/
    } else {
        tmp = ath_mdio_read(0);
        ath_mdio_write(0x0, (1<<24)+tmp);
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
#endif /*--- #if defined(CONFIG_SWITCH_8216) ---*/

/*------------------------------------------------------------------------------------------*\
 * aus AR8316 FAQ 20100401 pdf
\*------------------------------------------------------------------------------------------*/
#if defined(CONFIG_SWITCH_8316) && defined(ATHEROS_BIST)
void atheros_bist(void) {

    unsigned int result;

    ath_mdio_write(0xa0, 0x80700000);

    while (ath_mdio_read(0xa0) & (1<<31))
        ;

    DebugPrintf("[%s] 0x%x ", __FUNCTION__, result);
    result = ath_mdio_read(0xa0);
    if (result & (1<<30)) {
        DebugPrintf("enable recovery\n");
        ath_mdio_write(0xa4, (result & 0x1fff) | (1<<31));
    }
    DebugPrintf("\n");

    ath_mdio_write(0x0, ath_mdio_read(0x0)|(1<<31));

    while (ath_mdio_read(0x0) & (1<<31))
        ;

}
#endif /*--- #if defined(CONFIG_SWITCH_8316) && defined(ATHEROS_BIST) ---*/

/*------------------------------------------------------------------------------------------*\
 * init CPGMAC_F functions
\*------------------------------------------------------------------------------------------*/
unsigned int Cpmac_Init (void) {

    FlushDCache();
    voxEmac_init2(sed_ethMacAddr); /*--- 6 byte ethernet addr for this port ---*/

    unreset_switch();
#if defined(CONFIG_SWITCH_8316)
#if defined(ATHEROS_BIST)
    atheros_bist();
#endif /*--- #if defined(ATHEROS_BIST) ---*/

    init_atheros(1);
#endif /*--- #if defined(CONFIG_SWITCH_8316) ---*/
#if defined(CONFIG_SWITCH_8216)
    init_atheros(0);
#endif /*--- #if defined(CONFIG_SWITCH_8216) ---*/

#if defined(CONFIG_SWITCH_8216) || defined(CONFIG_SWITCH_8316)
    {
        int port;
        for (port = 0x200; port < 0x600; port+=0x100) {
            ath_mdio_write(port, ATH_PORT_STATUS_LINKEN);
        }
    }

    ath_mdio_write(0x38, 0xc000050e);
    ath_mdio_write(0x104, 0x6004);
#endif

    Enqueue_Timer(0 , TIMER_NO_LINK, timer_getvalue() + AUTO_MDIX_WAIT);

    /*--- init_vitesse(); ---*/
    return 0;
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void set_port_speed(unsigned int speed);
void cpmac_link_timer(void) {
    
#if !defined(CONFIG_SWITCH_8316) && !defined(CONFIG_SWITCH_8216)
    unsigned short tmp = mdio_read(0, 0x1C);
    
    set_port_speed((tmp >> 3) & 0x3);

#endif /*--- #if !defined(CONFIG_SWITCH_8316) && !defined(CONFIG_SWITCH_8216) ---*/

    return;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int cpmac_Poll(void) {
    static Item    *rx_buffer = NULL;
    Item    *tx_buffer = NULL;

    if(rx_buffer == NULL) {
        rx_buffer = Dequeue_Buffer(&free_Queue);
    }
    if(rx_buffer == NULL) {
        return 0;
    }

    rx_buffer->Buffer.Dword = sethReceive(rx_buffer->Data);
    if(rx_buffer->Buffer.Dword > 0) {
        DBG_CPMAC("[cpmac_rx] buffer %d: %d bytes\n", rx_buffer->index, rx_buffer->Buffer.Dword);
        Enqueue_Buffer(&ip_Queue, rx_buffer);
        rx_buffer = NULL;
    }

    /*--- senden (Single_queue) ---*/
    while (eth_Tx_Queue.size) {
        tx_buffer = Dequeue_Buffer(&eth_Tx_Queue);
        DBG_CPMAC("[cpmac_tx] buffer %d\n", tx_buffer->index);
        sethTransmit(tx_buffer->Buffer.Dword, tx_buffer->Data);
        Enqueue_Buffer(tx_buffer->dest_Queue, tx_buffer);
    }

    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if defined(DEBUG_CPMAC)
enum ath_display_regs { ATH_PORT_CONTROL, ATH_CONTROL, ATH_MDIO };
void display_ath_regs(enum ath_display_regs control) {

    int regs[] = {0, 0x10, 0x14, 0x20, 0x24, 0x30, 0x40, 0x44, 0x50, 0x54, 0x58, 0x5C, 0x60, 0x64, 0x68, 0x6C, 0x70, 0x78, 0x80, 0x94, 0x98, -1}; 
    int i = 0, port, control_reg;

    switch (control) {
        case ATH_PORT_CONTROL:
            for (port=0x100;port<0x700;port+=0x100) {
                for (control_reg=0;control_reg<0x14;control_reg+=4) {
                    DebugPrintf("[ath_control_regs] 0x%x  0x%x\n", port+control_reg, ath_mdio_read(port+control_reg));
                }
            }
            break;
        case ATH_CONTROL:
            while (regs[i] != -1) {
                DebugPrintf("[ath_regs] 0x%x  0x%x\n",regs[i], ath_mdio_read(regs[i]));
                i++;
            }
            break;
        case ATH_MDIO:
            DebugPrintf("MDIO-Register\n");
            for (i=0;i<0x1F;i++) {
                DebugPrintf("(0x%x) ", i);
                for (port=0;port<5;port++)
                    DebugPrintf("0x%x ", mdio_read(port,i));
                DebugPrintf("\n");
            }
            break;
    }
}
#endif

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if defined(CONFIG_SWITCH_8216) || defined(CONFIG_SWITCH_8316)
unsigned int shell_mdio_write32(int argc, char *argv[]) {
    int addr, value;
    if(argc != 3) {
        DBG_MDIO("mdio-write32 address value\n");
        return 0;
    }
    myatox( argv[1], &addr);
    myatox( argv[2], &value);

    ath_mdio_write(addr, value);
    return 0;
}
#endif /*--- #if defined(CONFIG_SWITCH_8216) ---*/

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if defined(CONFIG_SWITCH_8216) || defined(CONFIG_SWITCH_8316)
unsigned int shell_mdio_read32(int argc, char *argv[]) {
    int addr, value;
    if(argc != 2) {
        DBG_MDIO("mdio-read32 address\n");
        return 0;
    }
    myatox( argv[1], &addr);

    value = ath_mdio_read(addr);
    DebugPrintf("mdio32(0x%x): 0x%x\n", addr, value);
    return 0;
}
#endif /*--- #if defined(CONFIG_SWITCH_8216) ---*/

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int shell_mdio_write(int argc, char *argv[]) {
    int phy, addr, value;
    if(argc != 4) {
        DBG_MDIO("mdio-write phy addr value\n");
        return 0;
    }
    myatox( argv[1], &phy);
    myatox( argv[2], &addr);
    myatox( argv[3], &value);

    mdio_write(phy, addr, value);
    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int shell_mdio_read(int argc, char *argv[]) {
    int phy, addr, value;
    if(argc != 3) {
        DBG_MDIO("mdio-read phy addr\n");
        return 0;
    }
    myatox( argv[1], &phy);
    myatox( argv[2], &addr);

    value = mdio_read(phy, addr);
    DebugPrintf("mdio(0x%x, 0x%x): 0x%x\n", phy, addr, value);
    return 0;
}



/*------------------------------------------------------------------------------------------*\
 * PHY MDIO Register 0
 * ===================
0.5:0 Reserved                                                        RO  Always 0
0.6   Speed Selection  0.6      0.13                                  R/W 1        NA
      (MSB)            1        1      Reserved
                       1        0      1000Mb/s
                       0        1      100Mb/s
                       0        0      10Mb/s
0.7   Collision Test   1: Enable COL signal test                      R/W 0        0
                       0: Disable COL signal test
0.8   Duplex Mode      1: Full duplex                                 R/W 1        NA
                       0: Half duplex
0.9   Restart Auto-NEG 1: Restart Auto-Negotiation Process            R/W 0        SC
                       0: Normal operation                            SC
0.10  Isolate          1: Isolate PHY from MII, GMII, or RGMII        R/W 0        0
                       electrically
                       0: normal operation
0.11  Power Down       1: Power down                                  R/W 0        0
                       0: Normal operation
0.12  Auto-Negotiation 1: Enable Auto-Negotiation Process             R/W 1        NA
      Enable           0: Disable Auto-Negotiation Process
0.13  Speed Selection  Please refer to bit 0.6 for detail information R/W 0        NA
      (LSB)
0.14  Loopback         1: Enable loop back mode                       R/W 0        0
                       0: Disable loop back mode
0.15  Software Reset   1: PHY software reset                          R/W 0        0 (SC)
                       0: normal operation                            SC
\*------------------------------------------------------------------------------------------*/

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if !defined(NDEBUG)
void show_phy_status(int argc __attribute__ ((unused)), char *argv[] __attribute__ ((unused))) {
    int phy;
    int i, val;
    if(argc == 1)
        phy = 0;
    else
        phy = atoi(argv[1]);

    for(i = 0 ; i < 8 ; i++) {
        DebugPrintf("[phy %d] Register(%d) 0x%04x\n", phy, i, val = mdio_read(phy, i));
        switch(i) {
            case 0:
                DebugPrintf("\tSpeed Selection %s\n", 
                        ((val & ((1 << 6) | (1 << 13))) == ((0 << 6) | (0 << 13))) ? "10Mb" : 
                        ((val & ((1 << 6) | (1 << 13))) == ((0 << 6) | (1 << 13))) ? "100Mb" : 
                        ((val & ((1 << 6) | (1 << 13))) == ((1 << 6) | (0 << 13))) ? "1000Mb" : "reserved");
                DebugPrintf("\t%s duplex\n", 
                        (val & (1 << 8)) ? "full" : "half");
                DebugPrintf("\t%s Phy from/to MMI\n", 
                        (val & (1 << 10)) ? "Isolate" : "Operational");
                DebugPrintf("\tPower %s\n", 
                        (val & (1 << 11)) ? "down" : "up");
                break;
            /*------------------------------------------------------------------------------------------*\
                1.0  Extended           1: Support extended register capabilities        RO 1       1
                     Capability         0: Support basic register set capabilities only
                1.1  Jabber Detect      1: Jabber condition detected                     RO 0       0
                                        0: No jabber condition detected                  LH
                1.2  Link Status        1: Link is up                                    RO 0       0
                                        0: Link is down                                  LL
                1.3  Auto-Negotiation   1: PHY is able to perform Auto-Negotiation       RO 1       1
                     Ability            0: PHY is not able to perform Auto-Negotiation
                1.4  Remote Fault       1: Remote fault condition detected               RO 0       0
                                        0: No remote fault condition detected            LH
                1.5  Auto-Negotiation   1: Auto-Negotiation process completed            RO 0       0
                     Complete           0: Auto-Negotiation process not completed
                1.6  MF Preamble        1: PHY accepts management frames with            RO Reserved 1
                     Suppression            preamble suppressed.
                                        0: PHY does not accept management frames
                                            with preamble suppressed.
                1.7  Reserved           Ignore when read                                 RO Reserved 0
                1.8  Extended Status    1: There is extended status information in       RO Reserved 1
                                        Register 15
                                        0: No extended status information in Register
                                            15
                1.9  100BASE-T2 Half    1: PHY able to perform half duplex 100BASE-T2 RO    Reserved 0
                     Duplex             0: PHY not able to perform half duplex
                                            100BASE-T2
                1.10 100BASE-T2 Full    1: PHY able to perform full duplex 100BASE-T2 RO    Reserved 0
                     Duplex             0: PHY not able to perform full duplex
                                            100BASE-T2
                1.11 10Mb/s Half Duplex 1: PHY able to operate at 10 Mb/s in half        RO 1       1
                                            duplex mode
                                        0: PHY not able to operate at 10 Mb/s in half
                                            duplex mode
                1.12 10 Mb/s Full       1: PHY able to operate at 10Mb/s in full duplex RO  1       1
                     Duplex                 mode
                                        0: PHY not able to operate at 10Mb/s in full
                                            duplex mode
                1.13 100BASE-X Half     1: PHY able to perform half duplex 100BASE-X RO     1       1
                     Duplex             0: PHY not able to perform half duplex 100BASE-X
                1.14 100BASE-X Full     1: PHY able to perform full duplex 100BASE-X RO     1       1
                     Duplex             0: PHY not able to perform full duplex 100BASE-X
                1.15 100BASE-T4         1: PHY able to perform 100BASE-T4                RO Reserved 0
                                        0: PHY not able to perform 100BASE-T4
            \*------------------------------------------------------------------------------------------*/
            case 1:
                DebugPrintf("\t100BASE-T4 %s\n", (val & (1 << 15)) ? "enabled" : "disabled");
                DebugPrintf("\t100BASE-X full duplex %s\n", (val & (1 << 14)) ? "enabled" : "disabled");
                DebugPrintf("\t100BASE-X half duplex %s\n", (val & (1 << 13)) ? "enabled" : "disabled");
                DebugPrintf("\t10 Mb full duplex %s\n", (val & (1 << 12)) ? "enabled" : "disabled");
                DebugPrintf("\t10 Mb half duplex %s\n", (val & (1 << 11)) ? "enabled" : "disabled");
                DebugPrintf("\t100BASE-T2 full duplex %s\n", (val & (1 << 10)) ? "enabled" : "disabled");
                DebugPrintf("\t100BASE-T2 half duplex %s\n", (val & (1 << 9)) ? "enabled" : "disabled");
                DebugPrintf("\textended status %s (register 15)\n", (val & (1 << 9)) ? "available" : "not available");
                DebugPrintf("\tLink status %s\n", (val & (1 << 2)) ? "up" : "down");
                DebugPrintf("\tJabber detect %s\n", (val & (1 << 1)) ? "yes" : "no");
                DebugPrintf("\tExtended capabilities %s\n", (val & (1 << 0)) ? "available" : "not available");
                break;
        }

    }
}
#endif

#if 0
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void show_network_statistic(int argc __attribute__ ((unused)), char *argv[] __attribute__ ((unused))) {
    DebugPrintf("Rx Frames Received Counter Register (TXFCR0) (0xXXXX_0940)                     : 0x%08x\n",  *(volatile unsigned int *)(0xb9110940 ));
    DebugPrintf("Rx Octets Received Counter Register (OTCR0) (0xXXXX_0948)                      : 0x%08x\n",  *(volatile unsigned int *)(0xb9110948 ));
    DebugPrintf("Rx Ethernet Drop Frame Count Register 0 (EDFR0) (0xXXXX_0950)                  : 0x%08x\n",  *(volatile unsigned int *)(0xb9110950 ));
    DebugPrintf("Rx Alignment Error Counter Register (AECR0) (0xXXXX_0958)                      : 0x%08x\n",  *(volatile unsigned int *)(0xb9110958 ));
    DebugPrintf("Rx Frame Too Long Error Counter Register (FTLCR0) (0xXXXX_0960)                : 0x%08x\n",  *(volatile unsigned int *)(0xb9110960 ));
    DebugPrintf("Rx Frame Too Short Error Counter Register (FTSCR0) (0xXXXX_0968)               : 0x%08x\n",  *(volatile unsigned int *)(0xb9110968 ));
    DebugPrintf("Rx Ethernet CRC Error Counter Register (CECR0) (0xXXXX_0970)                   : 0x%08x\n",  *(volatile unsigned int *)(0xb9110970 ));
    DebugPrintf("Rx Carrier Sense Error Counter Register (CSER0) (0xXXXX_0980)                  : 0x%08x\n",  *(volatile unsigned int *)(0xb9110980 ));
    DebugPrintf("Rx Broadcast Frames Counter Register (BFCR0) (0xXXXX_0988)                     : 0x%08x\n",  *(volatile unsigned int *)(0xb9110988 ));
    DebugPrintf("Rx PAUSE Frames Counter Register (TPFCR) (0xXXXX_0990)                         : 0x%08x\n",  *(volatile unsigned int *)(0xb9110990 ));
    DebugPrintf("Tx Frames Transmitted Counter Register (RXFCR0) (0xXXXX_0994)                  : 0x%08x\n",  *(volatile unsigned int *)(0xb9110994 ));
    DebugPrintf("Tx PAUSE Frame Count Register (PFCTR) (0xXXXX_09B4)                            : 0x%08x\n",  *(volatile unsigned int *)(0xb91109B4 ));
    DebugPrintf("Tx Filtered Frame Counter 0 Register (FILT0) (0xXXXX_09B8)                     : 0x%08x\n",  *(volatile unsigned int *)(0xb91109B8 ));
    DebugPrintf("Tx Half-Duplex Late Collision Counter 0 Register (HLCCR0) (0xXXXX_09C8)        : 0x%08x\n",  *(volatile unsigned int *)(0xb91109C8 ));
    DebugPrintf("Tx Half-Duplex Excess Collision Counter 0 Register (HECCR0) (0xXXXX_09D0)      : 0x%08x\n",  *(volatile unsigned int *)(0xb91109D0 ));
    DebugPrintf("Tx Half-Duplex Single Collision Counter 0 Register (HSCCR0) (0xXXXX_09D8)      : 0x%08x\n",  *(volatile unsigned int *)(0xb91109D8 ));
    DebugPrintf("Tx Half-Duplex Multi-Collision Counter 0 Register (HMCCR0) (0xXXXX_09E0)       : 0x%08x\n",  *(volatile unsigned int *)(0xb91109E0 ));
    DebugPrintf("Tx Half-Duplex Deferred Transmission Counter 0 Register (HDTCR0) (0xXXXX_09E8) : 0x%08x\n",  *(volatile unsigned int *)(0xb91109E8 ));
    DebugPrintf("PAUSE Frame Timer Register Counter Register (PFTMR) (0xXXXX_09F0)              : 0x%08x\n",  *(volatile unsigned int *)(0xb91109F0 ));
    DebugPrintf("Rx Packets of Size 63 Bytes or Less (RX_PACKET_SIZE0) (0xXXXX_0B50)            : 0x%08x\n",  *(volatile unsigned int *)(0xb9110B50 ));
    DebugPrintf("Rx Packets of Size 64 Bytes (RX_PACKET_SIZE1) (0xXXXX_0B54)                    : 0x%08x\n",  *(volatile unsigned int *)(0xb9110B54 ));
    DebugPrintf("Rx Packets of Size Between 65 and 127 Bytes (RX_PACKET_SIZE2) (0xXXXX_0B58)    : 0x%08x\n",  *(volatile unsigned int *)(0xb9110B58 ));
    DebugPrintf("Rx Packets of Size Between 128 and 255 Bytes (RX_PACKET_SIZE3) (0xXXXX_0B5C)   : 0x%08x\n",  *(volatile unsigned int *)(0xb9110B5C ));
    DebugPrintf("Rx Packets of Size Between 256 and 511 Bytes (RX_PACKET_SIZE4) (0xXXXX_0B60)   : 0x%08x\n",  *(volatile unsigned int *)(0xb9110B60 ));
    DebugPrintf("Rx Packets of Size Between 512 and 1023 Bytes (RX_PACKET_SIZE5) (0xXXXX_0B64)  : 0x%08x\n",  *(volatile unsigned int *)(0xb9110B64 ));
    DebugPrintf("Rx Packets of Size Between 1024 and 1518 Bytes (RX_PACKET_SIZE6) (0xXXXX_0B68) : 0x%08x\n",  *(volatile unsigned int *)(0xb9110B68 ));
    DebugPrintf("Rx Packets of Size 1519 Bytes or More (RX_PACKET_SIZE7) (0xXXXX_0B6C)          : 0x%08x\n",  *(volatile unsigned int *)(0xb9110B6C ));
    DebugPrintf("Frame Check Sequence Errors (RX_FCS_ERROR) (0xXXXX_0B70)                       : 0x%08x\n",  *(volatile unsigned int *)(0xb9110B70 ));
    DebugPrintf("Rx Fragments (RX_FRAGMENTS) (0xXXXX_0B74)                                      : 0x%08x\n",  *(volatile unsigned int *)(0xb9110B74 ));
    DebugPrintf("Rx Jabbers (RX_JABBERS) (0xXXXX_0B78)                                          : 0x%08x\n",  *(volatile unsigned int *)(0xb9110B78 ));
    DebugPrintf("Rx Frames Lost Due to Internal Error (RX_FRAMES_INTERNAL_ERROR) (0xXXXX_0B7C)  : 0x%08x\n",  *(volatile unsigned int *)(0xb9110B7C ));
    DebugPrintf("Rx Unicast Frames (RX_UNICAST_FRAMES) (0xXXXX_0B80)                            : 0x%08x\n",  *(volatile unsigned int *)(0xb9110B80 ));
    DebugPrintf("Rx Multicast Frames (RX_MULTICAST_FRAMES) (0xXXXX_0B84)                        : 0x%08x\n",  *(volatile unsigned int *)(0xb9110B84 ));
    DebugPrintf("Rx In-Range Length Errors (RX_INRANGE_ERROR) (0xXXXX_0B88)                     : 0x%08x\n",  *(volatile unsigned int *)(0xb9110B88 ));
    DebugPrintf("Out of Range Length Errors (RX_OUTOFRANGE_ERROR) (0xXXXX_0B8C)                 : 0x%08x\n",  *(volatile unsigned int *)(0xb9110B8C ));
    DebugPrintf("Rx VLAN Frames (RX_VLAN_FRAMES) (0xXXXX_0B90)                                  : 0x%08x\n",  *(volatile unsigned int *)(0xb9110B90 ));
    DebugPrintf("Rx MAC Control Frames (RX_MAC_CONTROL) (0xXXXX_0B94)                           : 0x%08x\n",  *(volatile unsigned int *)(0xb9110B94 ));
    DebugPrintf("Other Octets Received (RX_OCTETS_OTHER) (0xXXXX_0B98)                          : 0x%08x\n",  *(volatile unsigned int *)(0xb9110B98 ));
    DebugPrintf("Other HI Octets Received (RX_OCTETS_OTHER_HI) (0xXXXX_0B9C)                    : 0x%08x\n",  *(volatile unsigned int *)(0xb9110B9C ));
    DebugPrintf("Frames With 0 Transmit Collision (TX_COLLISION_FRAMES0) (0xXXXX_0BA0)          : 0x%08x\n",  *(volatile unsigned int *)(0xb9110BA0 ));
    DebugPrintf("Frames With 2 Transmit Collisions (TX_COLLISION_FRAMES2) (0xXXXX_0BA8)         : 0x%08x\n",  *(volatile unsigned int *)(0xb9110BA8 ));
    DebugPrintf("Frames With 3 Transmit Collisions (TX_COLLISION_FRAMES3) (0xXXXX_0BAC)         : 0x%08x\n",  *(volatile unsigned int *)(0xb9110BAC ));
    DebugPrintf("Frames With 4 Transmit Collisions (TX_COLLISION_FRAMES4) (0xXXXX_0BB0)         : 0x%08x\n",  *(volatile unsigned int *)(0xb9110BB0 ));
    DebugPrintf("Frames With 5 Transmit Collisions (TX_COLLISION_FRAMES5) (0xXXXX_0BB4)         : 0x%08x\n",  *(volatile unsigned int *)(0xb9110BB4 ));
    DebugPrintf("Frames With 6 Transmit Collisions (TX_COLLISION_FRAMES6) (0xXXXX_0BB8)         : 0x%08x\n",  *(volatile unsigned int *)(0xb9110BB8 ));
    DebugPrintf("Frames With 7 Transmit Collisions (TX_COLLISION_FRAMES7) (0xXXXX_0BBC)         : 0x%08x\n",  *(volatile unsigned int *)(0xb9110BBC ));
    DebugPrintf("Frames With 8 Transmit Collisions (TX_COLLISION_FRAMES8) (0xXXXX_0BC0)         : 0x%08x\n",  *(volatile unsigned int *)(0xb9110BC0 ));
    DebugPrintf("Frames With 9 Transmit Collisions (TX_COLLISION_FRAMES9) (0xXXXX_0BC4)         : 0x%08x\n",  *(volatile unsigned int *)(0xb9110BC4 ));
    DebugPrintf("Frames With 10 Transmit Collisions (TX_COLLISION_FRAMES10) (0xXXXX_0BC8)       : 0x%08x\n",  *(volatile unsigned int *)(0xb9110BC8 ));
    DebugPrintf("Frames With 11 Transmit Collisions (TX_COLLISION_FRAMES11) (0xXXXX_0BCC)       : 0x%08x\n",  *(volatile unsigned int *)(0xb9110BCC ));
    DebugPrintf("Frames With 12 Transmit Collisions (TX_COLLISION_FRAMES12) (0xXXXX_0BD0)       : 0x%08x\n",  *(volatile unsigned int *)(0xb9110BD0 ));
    DebugPrintf("Frames With 13 Transmit Collisions (TX_COLLISION_FRAMES13) (0xXXXX_0BD4)       : 0x%08x\n",  *(volatile unsigned int *)(0xb9110BD4 ));
    DebugPrintf("Frames With 14 Transmit Collisions (TX_COLLISION_FRAMES14) (0xXXXX_0BD8)       : 0x%08x\n",  *(volatile unsigned int *)(0xb9110BD8 ));
    DebugPrintf("Frames With 15 Transmit Collisions (TX_COLLISION_FRAMES15) (0xXXXX_0BDC)       : 0x%08x\n",  *(volatile unsigned int *)(0xb9110BDC ));
    DebugPrintf("Frames Dropped Due to Internal Errors (TX_INTERNAL_ERROR) (0xXXXX_0BE0)        : 0x%08x\n",  *(volatile unsigned int *)(0xb9110BE0 ));
    DebugPrintf("Frames With Excessive Deferral (TX_EXCESSIV_DEFERRAL) (0xXXXX_0BE4)            : 0x%08x\n",  *(volatile unsigned int *)(0xb9110BE4 ));
    DebugPrintf("Tx Unicast Frames (TX_UNICAST_FRAMES) (0xXXXX_0BE8)                            : 0x%08x\n",  *(volatile unsigned int *)(0xb9110BE8 ));
    DebugPrintf("Tx Multicast Frames (TX_MULTICAST_FRAMES) (0xXXXX_0BEC)                        : 0x%08x\n",  *(volatile unsigned int *)(0xb9110BEC ));
    DebugPrintf("Tx MAC Control Frames (TX_MAC_CONTROL) (0xXXXX_0BF0)                           : 0x%08x\n",  *(volatile unsigned int *)(0xb9110BF0 ));
    DebugPrintf("Tx VLAN Frames (TX_VLAN_FRAMES) (0xXXXX_0BF4)                                  : 0x%08x\n",  *(volatile unsigned int *)(0xb9110BF4 ));
}
#endif

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if 0
extern unsigned int SIMPLE_startText;
extern unsigned int SIMPLE_endText;
extern unsigned int SIMPLE_startSData;
extern unsigned int SIMPLE_endSData;
extern unsigned int SIMPLE_startData;
extern unsigned int SIMPLE_endData;
extern unsigned int SIMPLE_startSBSS;
extern unsigned int SIMPLE_endSBSS;
extern unsigned int SIMPLE_startBSS;
extern unsigned int SIMPLE_endBSS;

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void show_ap_status(int argc __attribute__ ((unused)), char *argv[] __attribute__ ((unused))) {
    unsigned int value, reg, pos;
    #define ETH_PORT_BASE   0xb9260000         // ETH AP base address
    volatile unsigned short *apDMDataPtr;
    DebugPrintf("ETHAP(0) Register Dump:\n");
    for(reg = 0 ; reg < 16 ; reg++) {
        *((volatile unsigned short *)0xb9260360) = reg;
        DebugPrintf("%s%2d: 0x%04x%s",
                (reg % 4) == 0 ? "\t" : " ",
                reg,
                *((volatile unsigned short *)0xb9260364),
                (reg % 4) == 3 ? "\n" : "");
    }
    DebugPrintf("AP-PC: 0x%04x\n", *((volatile unsigned short *)0xb9260304));
    DebugPrintf("AP-Instruction: 0x%04x\n", *((volatile unsigned short *)0xb926036c));

    DebugPrintf("Dump .bss\n");
    DebugPrintf("\nDump .bss (0x%x - 0x%x)\n", SIMPLE_startBSS, SIMPLE_endBSS);
    for(pos = SIMPLE_startBSS,
            apDMDataPtr = (volatile unsigned short *)(ETH_PORT_BASE + 0x8000 + 2 * SIMPLE_startBSS)
            ; pos < SIMPLE_endBSS; pos++, apDMDataPtr++) {
        value = *apDMDataPtr;
        if((pos & 0x7) == 0)
            DebugPrintf("%04x: ", 2 * ((unsigned int)apDMDataPtr - ETH_PORT_BASE - 0x8000));
        DebugPrintf("0x%04x%s",
                value,
                ((pos & 0x7) == 7) ? "\n" : "  ");
    }
    DebugPrintf("\nDump .sbss (0x%x - 0x%x)\n", SIMPLE_startSBSS, SIMPLE_endSBSS);
    for(pos = SIMPLE_startSBSS,
            apDMDataPtr = (volatile unsigned short *)(ETH_PORT_BASE + 0x8000 + 2 * SIMPLE_startSBSS)
            ; pos < SIMPLE_endSBSS; pos++, apDMDataPtr++) {
        value = *apDMDataPtr;
        if((pos & 0x7) == 0)
            DebugPrintf("%04x: ", 2 *((unsigned int)apDMDataPtr - ETH_PORT_BASE - 0x8000));
        DebugPrintf("0x%04x%s",
                value,
                ((pos & 0x7) == 7) ? "\n" : "  ");
    }
}

#endif
