
/*
 * AMAZON_S internal switch ethernet driver.
 *
 * (C) Copyright 2003
 * Wolfgang Denk, DENX Software Engineering, wd@denx.de.
 *
 * See file CREDITS for list of people who contributed to this
 * project.
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License as
 * published by the Free Software Foundation; either version 2 of
 * the License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.	 See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston,
 * MA 02111-1307 USA
 */

#include "_stdio.h"
#include "urlader_config.h"
#include "queue.h"
#include "timer.h"
#include "memory.h"
#include "support.h"
#include "main.h"
#include "ar9.h"

#include "hw.h"
#include "ar9_mdio.h"
#include "hw_gpio.h"
#include "xmac.h"

#ifndef NDEBUG
/*--- #define DEBUG_CPMAC ---*/
#define DBG_MDIO(args...)       /*--- DebugPrintf(args) ---*/
#define DBG_CPMAC(args...)      /*--- DebugPrintf(args) ---*/
#else
#define DBG_CPMAC(args...)      /*--- DebugPrintf(args) ---*/
#define DBG_MDIO(args...)       /*--- DebugPrintf(args) ---*/
#endif


/*------------------------------------------------------------------------------------------*\
 * Extrahierte Defines aus U-Boot asm/amazon_s.h => TODO: als struct in ar9/hardware.h
\*------------------------------------------------------------------------------------------*/
/*--- SWITCH ---*/
#define AMAZON_S_SW                      AR9_SWITCH_BASE
#define AMAZON_S_SW_PS                   (AMAZON_S_SW + 0x000)
#define AMAZON_S_SW_P0_CTL               (AMAZON_S_SW + 0x004)
#define AMAZON_S_SW_P1_CTL               (AMAZON_S_SW + 0x008)
#define AMAZON_S_SW_P2_CTL               (AMAZON_S_SW + 0x00C)
#define AMAZON_S_SW_P0_VLAN              (AMAZON_S_SW + 0x010)
#define AMAZON_S_SW_P1_VLAN              (AMAZON_S_SW + 0x014)
#define AMAZON_S_SW_P2_VLAN              (AMAZON_S_SW + 0x018)
#define AMAZON_S_SW_GCTL0                (AMAZON_S_SW + 0x068)
#define AMAZON_S_SW_GCTL1                (AMAZON_S_SW + 0x06C)
#define AMAZON_S_SW_RMON_CTL             (AMAZON_S_SW + 0x0C4)
#define AMAZON_S_SW_RMON_DATA            (AMAZON_S_SW + 0x0C8)
#define AMAZON_S_SW_MDIO_CTL             (AMAZON_S_SW + 0x0CC)
#define AMAZON_S_SW_MDIO_DATA            (AMAZON_S_SW + 0x0D0)
#define AMAZON_S_SW_PMAC_HD_CTL          (AMAZON_S_SW + 0x08C)
#define AMAZON_S_SW_RGMII_CTL            (AMAZON_S_SW + 0x078)

/*--- DMA ---*/
#define AMAZON_S_DMA                        AR9_DMA_BASE
#define AMAZON_S_DMA_CLC                    ((volatile u32*)(AMAZON_S_DMA + 0x0000))
#define AMAZON_S_DMA_ID                     ((volatile u32*)(AMAZON_S_DMA + 0x0008))
#define AMAZON_S_DMA_CTRL                   ((volatile u32*)(AMAZON_S_DMA + 0x0010))
#define AMAZON_S_DMA_PS                     ((volatile u32*)(AMAZON_S_DMA + 0x0040))
#define AMAZON_S_DMA_PCTRL                  ((volatile u32*)(AMAZON_S_DMA + 0x0044))
#define AMAZON_S_DMA_IRNEN                  ((volatile u32*)(AMAZON_S_DMA + 0x00F4))
#define AMAZON_S_DMA_IRNCR                  ((volatile u32*)(AMAZON_S_DMA + 0x00F8))
#define AMAZON_S_DMA_IRNICR                 ((volatile u32*)(AMAZON_S_DMA + 0x00FC))
#define AMAZON_S_DMA_CS                     ((volatile u32*)(AMAZON_S_DMA + 0x0018))
#define AMAZON_S_DMA_CCTRL                  ((volatile u32*)(AMAZON_S_DMA + 0x001C))
#define AMAZON_S_DMA_CDBA                   ((volatile u32*)(AMAZON_S_DMA + 0x0020))
#define AMAZON_S_DMA_CIE                    ((volatile u32*)(AMAZON_S_DMA + 0x002C))
#define AMAZON_S_DMA_CIS                    ((volatile u32*)(AMAZON_S_DMA + 0x0028))
#define AMAZON_S_DMA_CDLEN                  ((volatile u32*)(AMAZON_S_DMA + 0x0024))
#define AMAZON_S_DMA_CPOLL                  ((volatile u32*)(AMAZON_S_DMA + 0x0014))

/*--- CGU Interface Clock Control Register ---*/
#define AMAZON_S_CGU                        AR9_CGU_BASE
#define AMAZON_S_CGU_IFCCR                  ((volatile u32*)(AMAZON_S_CGU+ 0x0018))

/*--- RCU ---*/
#define AMAZON_S_RCU_RST_REQ                ((volatile u32*)(AR9_RCU_BASE + RCU_RST_REQ_OFF))
#define AMAZON_S_RCU_PPE_CONF               ((volatile u32*)(AR9_RCU_BASE + 0x002C))



/*--- Power Management Unit ---*/
#define AMAZON_S_PMU                        AR9_PMU_BASE
/* PMU Power down Control Register */
#define AMAZON_S_PMU_PWDCR                  ((volatile u32*)(AMAZON_S_PMU + 0x001C))
/* PMU Status Register */
#define AMAZON_S_PMU_SR                     ((volatile u32*)(AMAZON_S_PMU + 0x0020))
#define AMAZON_S_PMU_DMA_SHIFT              5
#define AMAZON_S_PMU_PPE_SHIFT              13
#define AMAZON_S_PMU_SDIO_SHIFT             16
#define AMAZON_S_PMU_ETOP_SHIFT             22
#define AMAZON_S_PMU_ENET0_SHIFT            24
#define AMAZON_S_PMU_ENET1_SHIFT            25
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/

/*--- GMAC-Interfaces: ---*/

#define MII_PORT_0	    0
#define MII_PORT_1	    1
#define MMI_PORT_MAX    2  

/*--- Switch Modes: ---*/
#define RGMII_MODE                   (0 << 0)
#define MII_MODE                     (1 << 0)
#define REV_MII_MODE                 (1 << 1)
#define RED_MII_MODE                ((1 << 0)|(1<<1))

#define DUPLEX                        (1 << 1)
#define SPEED_10                      (0 << 2)
#define SPEED_100                     (1 << 2)
#define SPEED_1000                    (2 << 2)
#define IFACE_CLK                     (1 << 6)

#define PORTDELAY_MASK                (0xF)
#define MODE_MASK                     (0x3)
#define SPEED_DUPLEX_MASK            (SPEED_100|SPEED_1000|DUPLEX)
/*--- DMA: ---*/
#define TX_CHAN_NO      1
#define RX_CHAN_NO      0
#define TOUT_LOOP	    100

#define NUM_DESC            16
#define MAX_PACKET_SIZE     1536

/*--- Reset-GPIO: ---*/
#ifdef CONFIG_SWITCH_8030
/*--- GPIO 34 ist ETH-Reset ---*/
#define PHY_RESET_GPIOS_P2 (1<<2)
#else
/*--- GPIO 34 & 36 sind ETH-Reset ---*/
#define PHY_RESET_GPIOS_P2 ((1<<2)|(1<<4))
#endif

/*------------------------------------------------------------------------------------------*\
 * Verwaltung verschiedener PHYs
\*------------------------------------------------------------------------------------------*/
struct phyconfig {
    unsigned short connected;
    unsigned short phyaddr;
    unsigned int (*phy_status)(unsigned short phy_address);
    unsigned int linkstatus;
};

struct phyconfig phy_conf[MMI_PORT_MAX];

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
extern Queue    free_Queue;
extern Queue    ip_Queue;
extern Queue    eth_Tx_Queue;

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
typedef struct {
	union {
		struct {
			volatile u32 OWN            :1;    /*--- Owner (1=DMA / 0=CPU) ---*/
			volatile u32 C	            :1;    /*--- Complete ---*/
			volatile u32 Sop            :1;    /*--- Start of new Packet ---*/
			volatile u32 Eop	        :1;    /*--- End of current Packet ---*/
			volatile u32 Byteoffset		:5;
			volatile u32 reserved       :7;
			volatile u32 DataLen        :16;
		} Bits;
		volatile u32 Dword;
	} Status;
	volatile u32 DataPtr;
} danube_descriptor_t;

static danube_descriptor_t __attribute__ ((aligned(8))) rx_des_ring[NUM_DESC];
static danube_descriptor_t __attribute__ ((aligned(8))) tx_des_ring[NUM_DESC];
static danube_descriptor_t  *prx_des_ring;
static danube_descriptor_t  *ptx_des_ring;
static int tx_num, free_tx_num, rx_num;

static Item *tx_Items[NUM_DESC];

/*--- der Einfachheit - eigene Datenbuffer ---*/
unsigned char __attribute__ ((aligned(16))) DanubeRxData[NUM_DESC][MAX_PACKET_SIZE];
unsigned char __attribute__ ((aligned(16))) DanubeTxData[NUM_DESC][MAX_PACKET_SIZE];

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned short Cpmac_Rnd(void) { 

    return 2048 + get_random();

}

/*------------------------------------------------------------------------------------------*\
 * set portmode - incl. Interface-Clock
\*------------------------------------------------------------------------------------------*/
void configure_switch_port(unsigned int port, unsigned int mode) {

    switch (port) {
        case 0:
            REG32(AMAZON_S_SW_RGMII_CTL) &= ~((1<<21) | (MODE_MASK << 8) | (PORTDELAY_MASK<<4) | SPEED_DUPLEX_MASK);
            REG32(AMAZON_S_SW_RGMII_CTL) |=  ((mode & MODE_MASK)<<8);
            if (mode & IFACE_CLK)
                REG32(AMAZON_S_SW_RGMII_CTL) |= (1<<21);

            /*--- Force link up (no VLAN): ---*/
            REG32(AMAZON_S_SW_P0_CTL) |= 0x40001;  //0xc0001
            REG32(AMAZON_S_SW_P0_VLAN) &= ~(0x7 << 16);
            REG32(AMAZON_S_SW_P0_VLAN) |=  ((0x1|0x4) << 16);
            break;
        case 1:
            REG32(AMAZON_S_SW_RGMII_CTL) &= ~((1<<23) | (MODE_MASK << 18) | (PORTDELAY_MASK<<14) | SPEED_DUPLEX_MASK);
            REG32(AMAZON_S_SW_RGMII_CTL) |=  ((mode & MODE_MASK)<<18);
            if (mode & IFACE_CLK)
                REG32(AMAZON_S_SW_RGMII_CTL) |= (1<<23);

            /*--- Force link up (no VLAN): ---*/
            REG32(AMAZON_S_SW_P1_CTL) |= 0x40001; //0xc0001
            REG32(AMAZON_S_SW_P1_VLAN) &= ~(0x7 << 16);
            REG32(AMAZON_S_SW_P1_VLAN) |=  ((0x2|0x4) << 16);
            break;
    }
}

/*------------------------------------------------------------------------------------------*\
 * set speed & duplex
\*------------------------------------------------------------------------------------------*/
void set_portspeed(unsigned int port, unsigned int speed) {

    /*--- DebugPrintf("{%s} port %d speed 0x%x\n", __FUNCTION__, port, speed); ---*/
    switch (port) {
        case 0:
            REG32(AMAZON_S_SW_RGMII_CTL) &= ~(SPEED_DUPLEX_MASK);
            REG32(AMAZON_S_SW_RGMII_CTL) |=  speed;
            break;
        case 1:
            REG32(AMAZON_S_SW_RGMII_CTL) &= ~((SPEED_DUPLEX_MASK) << 10);
            REG32(AMAZON_S_SW_RGMII_CTL) |=  (speed << 10);
            break;
    }
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
u16 ar9_smi_reg_read(u16 reg) {

	REG32(AMAZON_S_SW_MDIO_CTL) = MDIO_BUSY | MDIO_READ | ((u32) (reg & 0x3ff)); 
    while(REG32(AMAZON_S_SW_MDIO_CTL) & MDIO_BUSY);
    delay(10);
	return((u16) (REG32(AMAZON_S_SW_MDIO_DATA)));
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
u16 ar9_smi_reg_write(u16 reg, u16 data) {

	REG32(AMAZON_S_SW_MDIO_CTL) = MDIO_DATA(data) | MDIO_BUSY | MDIO_WRITE | ((u32) (reg & 0x3ff));
    while(REG32(AMAZON_S_SW_MDIO_CTL) & MDIO_BUSY);
    delay(10);
	return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
char *rmon_reg_name[0x22] = {
    "r_unicast          ",
    "r_broadcast        ",
    "r_multicast        ",
    "r_crc_error        ",
    "r_undersized       ",
    "r_oversized        ",
    "r_undersized_error ",
    "r_pause            ",
    "r_oversized        ",
    "r_align_error      ",
    "r_filtered         ",
    "r_64               ",
    "r_128              ",
    "r_256              ",
    "r_512              ",
    "r_1024             ",
    "r_Max              ",
    "t_unicast          ",
    "t_broadcast        ",
    "t_multicast        ",
    "t_col              ",
    "t_multi_col        ",
    "t_late_col         ",
    "t_excessive_col    ",
    "t_col_count        ",
    "t_pause            ",
    "t_64               ",
    "t_128              ",
    "t_256              ",
    "t_512              ",
    "t_1024             ",
    "t_max              ",
    "t_drop             ",
    "r_drop             "
};

unsigned int shell_test_count(int argc, char *argv[]) {

    int i,j;

    DebugPrintf("intern\n");
    for (i=0;i<0x22;i++) {
        DebugPrintf("%s ", rmon_reg_name[i]);
        for (j=0;j<3;j++) {
            REG32(AMAZON_S_SW_RMON_CTL) = (1<<11)|(j<<6)|i;
            while (REG32(AMAZON_S_SW_RMON_CTL) & (1<<11));
            DebugPrintf("0x%02x ", REG32(AMAZON_S_SW_RMON_DATA));
        }
        DebugPrintf("\n");
    }
#if 0
    DebugPrintf("extern\n");
    for (i=0;i<0x22;i++) {
        DebugPrintf("%s ", rmon_reg_name[i]);
        for (j=0;j<7;j++) {
            ar9_smi_reg_write(0x11B, (1<<11)|(j<<6)|i);
            while (ar9_smi_reg_read(0x11B) & (1<<11));
            DebugPrintf("0x%02x ", ar9_smi_reg_read(0x11C));
        }
        DebugPrintf("\n");
    }
#endif
    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int shell_mdio_write(int argc, char *argv[]) {
    unsigned int phy, addr, value;
    if(argc != 4) {
        DBG_MDIO("mdio-write phy addr value\n");
        return 0;
    }
    myatox( argv[1], &phy);
    myatox( argv[2], &addr);
    myatox( argv[3], &value);

    ar9_smi_reg_write(phy << 5 | addr, value);
    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int shell_mdio_read(int argc, char *argv[]) {
    unsigned int phy, addr, value;
    if(argc != 3) {
        DBG_MDIO("mdio-read phy addr\n");
        return 0;
    }
    myatox( argv[1], &phy);
    myatox( argv[2], &addr);

    value = ar9_smi_reg_read(phy << 5 | addr);
    DebugPrintf("mdio(0x%x, 0x%x): 0x%x\n", phy, addr, value);
    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void pci_reset(void) {
    int i,j;
#define AR9_V1_PCI_RST_FIX 1
#if AR9_V1_PCI_RST_FIX // 5th June 2008 Add GPIO19 to control EJTAG_TRST
	*AMAZON_S_GPIO_P1_ALTSEL0   = *AMAZON_S_GPIO_P1_ALTSEL0 & ~0x8;
	*AMAZON_S_GPIO_P1_ALTSEL1   = *AMAZON_S_GPIO_P1_ALTSEL1 & ~0x8;
	*AMAZON_S_GPIO_P1_DIR       = *AMAZON_S_GPIO_P1_DIR | 0x8;
	*AMAZON_S_GPIO_P1_OD        = *AMAZON_S_GPIO_P1_OD | 0x8;
	*AMAZON_S_GPIO_P1_OUT       = *AMAZON_S_GPIO_P1_OUT | 0x8;
	*AMAZON_S_GPIO_P0_ALTSEL0   = *AMAZON_S_GPIO_P0_ALTSEL0 & ~0x4000;
	*AMAZON_S_GPIO_P0_ALTSEL1   = *AMAZON_S_GPIO_P0_ALTSEL1 & ~0x4000;
	*AMAZON_S_GPIO_P0_DIR       = *AMAZON_S_GPIO_P0_DIR | 0x4000;
	*AMAZON_S_GPIO_P0_OD        = *AMAZON_S_GPIO_P0_OD | 0x4000;
	for(j=0;j<5;j++)
	{
		*AMAZON_S_GPIO_P0_OUT = *AMAZON_S_GPIO_P0_OUT & ~0x4000;
		for(i=0;i<0x10000;i++);
		*AMAZON_S_GPIO_P0_OUT = *AMAZON_S_GPIO_P0_OUT | 0x4000;
		for(i=0;i<0x10000;i++);
	}
	*AMAZON_S_GPIO_P0_DIR = *AMAZON_S_GPIO_P0_DIR &  ~0x4000;
	*AMAZON_S_GPIO_P1_DIR = *AMAZON_S_GPIO_P1_DIR &  ~0x8;
#endif
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void reset_phys(unsigned int reset) {

    if (reset) {
        *AMAZON_S_GPIO_P2_OUT &= ~PHY_RESET_GPIOS_P2;  /*--- reset external PHYs ---*/
    } else {
        *AMAZON_S_GPIO_P2_OUT |=  PHY_RESET_GPIOS_P2;  /*--- unreset external PHYs ---*/
    }
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void amazon_s_sw_chip_init(void) {

    pci_reset();

    // get the dma out of sleep
    /*--- *AMAZON_S_PMU_PWDCR = *AMAZON_S_PMU_PWDCR & 0xFFFFEFDF; ---*/
    *AMAZON_S_CGU_IFCCR        &= ~(3<<10);

    *AMAZON_S_PMU_PWDCR    = (*AMAZON_S_PMU_PWDCR & 0xEFFBDFDF) | 0x41;/*enable DMA and disable usb*/
    REG32(AMAZON_S_RCU_RST_REQ) |= (0x3<<8) ;
    delay(100);	

    /*--- REG32(AMAZON_S_SW_P0_CTL) |= (1<<22); //disable mdio polling for tantos ---*/
    REG32(AMAZON_S_SW_GCTL0) |= 0x80000000;     /*--- enable Switch ---*/

    REG32(AMAZON_S_SW_P2_CTL)       |= 0x40001;
    REG32(AMAZON_S_SW_PMAC_HD_CTL)  |= 0x40000; //enable CRC

}

/*------------------------------------------------------------------------------------------*\
 * die oberen 8Bit ist Linkspeed, die unteren 8Bit ist duplex
\*------------------------------------------------------------------------------------------*/
unsigned int ath8030_status(unsigned short phyaddr) {

    unsigned int status = 0;
    unsigned short tmp = ar9_smi_reg_read(phyaddr<<5|0x11);

    if (tmp & (1<<11)) {
        status  = ((tmp >> 14) & 0x3) << 2;
        if (tmp & (1 << 13)) {
            status |= DUPLEX;
        }
    } 
    return status;
}

/*------------------------------------------------------------------------------------------*\
 * die oberen 8Bit ist Linkspeed, die unteren 8Bit ist duplex
\*------------------------------------------------------------------------------------------*/
unsigned int phy11g_status(unsigned short phyaddr) {

    unsigned int status;
    unsigned short tmp;

    tmp = ar9_smi_reg_read(phyaddr<<5|0x18);    /*--- read Media-Independet-Status Register ---*/

    status = (tmp & 0x3) << 2;
    if (tmp & (1 << 3)) {
        status |= DUPLEX;
    }
    return status;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void detect_phy(unsigned int port, unsigned short phyaddr) {

    unsigned int count = 10000;
    unsigned short chipID, subID;

    while (count && ar9_smi_reg_read((phyaddr<<5)|0) == 0xFFFF)     /*--- warten bis der PHY aus dem Reset ---*/
        count--;

    chipID = ar9_smi_reg_read((phyaddr<<5)|2);

    switch (chipID) {
        case PHY_11G_ID1:
        case PHY_11G_ID1_14:
            DebugPrintf("Infineon PHY11G detected\n");
            phy_conf[port].connected = 1;
            phy_conf[port].phyaddr = phyaddr;
            phy_conf[port].phy_status = phy11g_status;

            ar9_smi_reg_write((phyaddr<<5|0x1d), 0x100);      /*--- TPGDATA = 0x100 ---*/
            ar9_smi_reg_write((phyaddr<<5|0x9),  0x700);      /*--- GCTRL.MSPT = 0x1 ---*/

            break;
        case AR8030_ID1:        /*--- bei der 7313 ist der PHY an Port1 ---*/
            DebugPrintf("Atheros 8030/35 detected\n");
            phy_conf[port].connected = 1;
            phy_conf[port].phyaddr = phyaddr;
            phy_conf[port].phy_status = ath8030_status;

            break;
        default:
            subID =  ar9_smi_reg_read((phyaddr<<5)|3);
            DebugPrintf("<ERROR no valid external Phy detected 0x%x 0x%X>\n", chipID, subID);
            break;
    }
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static inline void amazon_s_dma_init_registers(void) {

    *AMAZON_S_DMA_CS    = RX_CHAN_NO;
    *AMAZON_S_DMA_CCTRL = 0x2; /*fix me, need to reset this channel first?*/
    delay(100);
    *AMAZON_S_DMA_CDBA  = (u32)rx_des_ring; /*--- set descriptor base ---*/
    *AMAZON_S_DMA_CDLEN = NUM_DESC;
    *AMAZON_S_DMA_CIE   = 0;
    *AMAZON_S_DMA_CCTRL = 0x30000;

    *AMAZON_S_DMA_CS    = TX_CHAN_NO;
    *AMAZON_S_DMA_CCTRL = 0x2;      /*fix me, need to reset this channel first?*/
    delay(100);
    *AMAZON_S_DMA_CDBA  = (u32)tx_des_ring;
    *AMAZON_S_DMA_CDLEN = NUM_DESC;
    *AMAZON_S_DMA_CIE   = 0;
    *AMAZON_S_DMA_CCTRL = 0x30100;

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void amazon_s_dma_init(void) {

    /*--- enable DMA from PMU ---*/
    *AMAZON_S_PMU_PWDCR &=~(1<<AMAZON_S_PMU_DMA_SHIFT);

    /*--- Reset DMA ---*/
    *AMAZON_S_DMA_CTRL |= 1;
    *AMAZON_S_DMA_IRNEN = 0;/*disable all the interrupts first*/

    /*--- Clear Interrupt Status Register ---*/
    *AMAZON_S_DMA_IRNCR = 0xfffff;
    /*--- disable all the dma interrupts ---*/
    *AMAZON_S_DMA_IRNEN = 0; 
    
    amazon_s_dma_init_registers();

    /*--- enable the poll function and set the poll counter ---*/
    //*AMAZON_S_DMA_CPOLL = AMAZON_S_DMA_POLL_EN | (AMAZON_S_DMA_POLL_COUNT<<4);
    *AMAZON_S_DMA_CPOLL = (1<<31)|(4<<4);       /*--- ((fDMA/16)*4) clocks between successive Polls ---*/

    /*--- set port properties, enable endian conversion for switch ---*/
    __asm__("sync");
    *AMAZON_S_DMA_PS    = 0;
    *AMAZON_S_DMA_PCTRL = (1<<16)|(1<<12)|(0xF<<8)|(1<<4)|(1<<2);
    __asm__("sync");

    return;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int amazon_s_switch_init(void) {

	int i;
    danube_descriptor_t *danube_desc;

	free_tx_num=0;
	tx_num=0;
	rx_num=0;

	for(i=0; i < NUM_DESC; i++) {
        danube_desc = &prx_des_ring[i];
        danube_desc->Status.Dword = 0;
        danube_desc->Status.Bits.OWN=1;
        danube_desc->Status.Bits.DataLen = MAX_PACKET_SIZE;   /* 1536  */
        danube_desc->DataPtr = UNCACHED(DanubeRxData[i]);
	}

	for(i=0; i < NUM_DESC; i++) {
		danube_desc = &ptx_des_ring[i];
        danube_desc->Status.Dword = 0;
        danube_desc->DataPtr = UNCACHED(DanubeTxData[i]);
	}

	return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void cpmac_link_timer(void) {

    unsigned int linkstatus;
    int port;

    for (port=0; port < MMI_PORT_MAX; port++) {
        if (phy_conf[port].connected) {
            linkstatus = phy_conf[port].phy_status(phy_conf[port].phyaddr);
            if (phy_conf[port].linkstatus != linkstatus) {
                DBG_CPMAC("[%s] port %d linkstatus 0x%x\n", __FUNCTION__, port, linkstatus);
                phy_conf[port].linkstatus = linkstatus;
                DBG_CPMAC("set port 0x%x status 0x%x\n", port, linkstatus);
                set_portspeed(port, linkstatus);            
            }
        }
    }

    return;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int Cpmac_Init (void) {

    int HWRevision;
    FlushDCache();
    
    prx_des_ring = (danube_descriptor_t *)UNCACHED(rx_des_ring);
    ptx_des_ring = (danube_descriptor_t *)UNCACHED(tx_des_ring);

    amazon_s_sw_chip_init();
    amazon_s_switch_init();
	amazon_s_dma_init();

    HWRevision = get_HWRevision();
    switch (HWRevision) {
        case 172:           /*--- 7320 ---*/
            /*--- do not bypass DLL (TX Delay to MII0 and MII1) ---*/
            REG32(AMAZON_S_RCU_PPE_CONF) |= ((0<<9) | (0<<18));
            configure_switch_port(MII_PORT_0, RGMII_MODE);
            configure_switch_port(MII_PORT_1, RGMII_MODE);
            reset_phys(0);
            detect_phy(MII_PORT_0, 0);
            detect_phy(MII_PORT_1, 1);
            break;
        case 178:           /*--- 7313 ---*/
            /*--- add 2ns TX Delay to MII0 and MII1 ---*/
            REG32(AMAZON_S_RCU_PPE_CONF) |= ((5<<9) | (5<<18));
            configure_switch_port(MII_PORT_1, RED_MII_MODE);
            reset_phys(0);
            detect_phy(MII_PORT_1, 0);      /*--- die PHY-Adresse stimmt nicht mit dem Port überein ---*/
            break;
        case 179:           /*--- 7322 ---*/
            /*--- add 2ns TX Delay to MII0 and MII1 ---*/
            REG32(AMAZON_S_RCU_PPE_CONF) |= ((5<<9) | (5<<18));
            configure_switch_port(MII_PORT_0, RGMII_MODE);
            configure_switch_port(MII_PORT_1, RED_MII_MODE);
            reset_phys(0);
            detect_phy(MII_PORT_0, 0);
            detect_phy(MII_PORT_1, 1);
            break;
    }

    /*--- turn on DMA rx & tx channel ---*/
    *AMAZON_S_DMA_CS = RX_CHAN_NO;
    *AMAZON_S_DMA_CCTRL |= 1;   /*--- turn on the channel ---*/

    Enqueue_Timer(0 , TIMER_NO_LINK, timer_getvalue() + AUTO_MDIX_WAIT);

    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int amazon_receive(void) {

    unsigned int len, count = 0;
    danube_descriptor_t *dma_descr;
    Item                *buffer;

    while (count < NUM_DESC) { 
        dma_descr = &prx_des_ring[rx_num];
        if (!dma_descr->Status.Bits.OWN && dma_descr->Status.Bits.C) {
            DBG_CPMAC("get Descriptor %d\n", rx_num);
            len = dma_descr->Status.Bits.DataLen;
            if (len) {
#if 0
                DebugPrintf("Descriptor len %d\n", len);
                {
                    int i;
                    unsigned char *p = (unsigned char *)dma_descr->DataPtr;
                    for (i=0;i<64;i++) {
                        DebugPrintf("0x%x ", *p++);
                    }
                    DebugPrintf("\n");
                }
#endif
                buffer = Dequeue_Buffer(&free_Queue);   /*--- wir bekommen immer eine Buffer aus der free_Queue ---*/
                memcpy(buffer->Data, (unsigned char *)dma_descr->DataPtr, len);
                buffer->Buffer.Dword = len;
                Enqueue_Buffer(&ip_Queue, buffer);

                /*--- den Descriptor neu aufsetzen ---*/
		        dma_descr->Status.Dword = 0;
		        dma_descr->Status.Bits.OWN=1;
		        dma_descr->Status.Bits.DataLen = MAX_PACKET_SIZE;   /* 1536  */

                rx_num++;
                if (rx_num == NUM_DESC)
                    rx_num = 0;
                count++;
            } else {
                DebugPrintf("[%s] no len\n", __FUNCTION__);
            }
        } else {
            return count;
        }
    }
    return count;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int amazon_send(Item *buffer) {

    int length = buffer->Buffer.Dword;
	danube_descriptor_t * tx_desc= &ptx_des_ring[free_tx_num];

	if (length <= 0) {
		DBG_CPMAC("switch_send error: bad packet size: %d\n", length);
        return -1;
	}

    if (tx_Items[free_tx_num]== 0) {
        /*--- DebugPrintf("[%s] send descr %d %d Bytes\n", __FUNCTION__, free_tx_num, buffer->Buffer.Dword); ---*/
        tx_Items[free_tx_num] = buffer;

        tx_desc->Status.Dword      = 0;
        tx_desc->Status.Bits.Sop   = 1;
        tx_desc->Status.Bits.Eop   = 1;
        tx_desc->Status.Bits.DataLen = length;
        memcpy((unsigned char *)tx_desc->DataPtr, buffer->Data, buffer->Buffer.Dword);

        tx_desc->Status.Bits.OWN   = 1;

        *AMAZON_S_DMA_CS=TX_CHAN_NO;
        if(!(*AMAZON_S_DMA_CCTRL & 1)) {
            DBG_CPMAC("[%s] enable TX-DMA\n", __FUNCTION__);
            *AMAZON_S_DMA_CCTRL|=1;
        }

        free_tx_num++;
        if(free_tx_num==NUM_DESC) 
            free_tx_num=0;

        return 1;

    } else {
        DebugPrintf("Error: tx_Item not free %d\n", free_tx_num);
    }

	return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int clear_tx_Queue(void) {

    danube_descriptor_t *dma_descr;
    Item    *buffer;

    while (1) {
        if (tx_Items[tx_num]) {
            /*--- DebugPrintf("[%s] tx_num %d\n", __FUNCTION__, tx_num); ---*/

            asm("sync");	
            dma_descr = &ptx_des_ring[tx_num];
            if (!dma_descr->Status.Bits.OWN && dma_descr->Status.Bits.C) {
                /*--- DebugPrintf("[%s] free descr %d\n", __FUNCTION__, tx_num); ---*/
                buffer = tx_Items[tx_num];
                tx_Items[tx_num] = 0;
                Enqueue_Buffer(buffer->dest_Queue, buffer);
                tx_num++;
                if (tx_num == NUM_DESC)
                    tx_num = 0;
            } else {
                return 0;
            }
        } else {
            return 1;
        }
    }

    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int cpmac_Poll(void) {

    Item   *buffer;

    amazon_receive();

    if (clear_tx_Queue()) {
        if (eth_Tx_Queue.size) {
            buffer = Dequeue_Buffer(&eth_Tx_Queue);
            if (buffer) {
                amazon_send(buffer);
            }
        }
    }

    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void amazon_s_switch_halt(void) {

    int i, port;

    for (port=0; port < MMI_PORT_MAX; port++) {
        if (phy_conf[port].connected) {
            ar9_smi_reg_write((phy_conf[port].phyaddr<<5|0), (1<<11));      /*--- power down ---*/
        }
    }

    amazon_receive();

    for(i=0;i<8;i++) {
        *AMAZON_S_DMA_CS = i;
        *AMAZON_S_DMA_CCTRL &= ~1;  /*--- stop the dma channel ---*/
    }

}

