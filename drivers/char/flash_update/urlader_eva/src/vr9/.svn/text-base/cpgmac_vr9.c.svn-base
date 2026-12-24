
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
#include "vr9.h"

#include "hw.h"
#include "ifxmips_sw_reg.h"
#include "hw_gpio.h"

#include "xmac.h"
#include "LzmaDecode.h"

#ifndef NDEBUG
#define DEBUG_CPMAC
#define DBG_MDIO(args...)       /*--- DebugPrintf(args) ---*/
#define DBG_CPMAC(args...)      /*--- DebugPrintf(args) ---*/
#else
#define DBG_CPMAC(args...)      /*--- DebugPrintf(args) ---*/
#define DBG_MDIO(args...)       /*--- DebugPrintf(args) ---*/
#endif


/*------------------------------------------------------------------------------------------*\
 * Extrahierte Defines aus U-Boot asm/amazon_s.h => TODO: als struct in ar9/hardware.h
\*------------------------------------------------------------------------------------------*/
/*--- DMA ---*/
#define AMAZON_S_DMA                        VR9_DMA_BASE
#define AMAZON_S_DMA_CLC                    ((volatile u32*)(AMAZON_S_DMA + 0x0000))
#define AMAZON_S_DMA_ID                     ((volatile u32*)(AMAZON_S_DMA + 0x0008))
#define AMAZON_S_DMA_CTRL                   ((volatile u32*)(AMAZON_S_DMA + 0x0010))
#define AMAZON_S_DMA_CPOLL                  ((volatile u32*)(AMAZON_S_DMA + 0x0014))
#define AMAZON_S_DMA_CS                     ((volatile u32*)(AMAZON_S_DMA + 0x0018))
#define AMAZON_S_DMA_CCTRL                  ((volatile u32*)(AMAZON_S_DMA + 0x001C))
#define AMAZON_S_DMA_CDBA                   ((volatile u32*)(AMAZON_S_DMA + 0x0020))
#define AMAZON_S_DMA_CDLEN                  ((volatile u32*)(AMAZON_S_DMA + 0x0024))
#define AMAZON_S_DMA_CIS                    ((volatile u32*)(AMAZON_S_DMA + 0x0028))
#define AMAZON_S_DMA_CIE                    ((volatile u32*)(AMAZON_S_DMA + 0x002C))
#define AMAZON_S_DMA_PS                     ((volatile u32*)(AMAZON_S_DMA + 0x0040))
#define AMAZON_S_DMA_PCTRL                  ((volatile u32*)(AMAZON_S_DMA + 0x0044))
#define VR9_DMA_CS1                    ((volatile u32*)(AMAZON_S_DMA + 0x0050))
#define VR9_DMA_CCTRL1                 ((volatile u32*)(AMAZON_S_DMA + 0x0054))
#define VR9_DMA_CDBA1                  ((volatile u32*)(AMAZON_S_DMA + 0x0058))
#define VR9_DMA_CDLEN1                 ((volatile u32*)(AMAZON_S_DMA + 0x005C))
#define VR9_DMA_CIS1                   ((volatile u32*)(AMAZON_S_DMA + 0x0060))
#define VR9_DMA_CIE1                   ((volatile u32*)(AMAZON_S_DMA + 0x0064))
#define VR9_DMA_IRNEN                  ((volatile u32*)(AMAZON_S_DMA + 0x00F4))
#define VR9_DMA_IRNCR                  ((volatile u32*)(AMAZON_S_DMA + 0x00F8))
#define VR9_DMA_IRNICR                 ((volatile u32*)(AMAZON_S_DMA + 0x00FC))

/*--- #define VR9_REG_WR(x,y)                ( DebugPrintf("(offset 0x%x) 0x%x = 0x%x\n", (x), VR9_SWITCH_BASE + ((x) * 4), (y)), (*(volatile unsigned int *)(VR9_SWITCH_BASE + ((x) * 4)) = (y)) ) ---*/
#define VR9_REG_WR(x,y)                 (*(volatile unsigned int *)(VR9_SWITCH_BASE + ((x) * 4)) = (y))

#define VR9_REG_RD(x,y)                 (*(volatile unsigned int *)(VR9_SWITCH_BASE + ((x) * 4)))

/*--- RCU ---*/
#define AMAZON_S_RCU_RST_REQ                ((volatile u32*)(RCU_BASE + RCU_RST_REQ_OFF))
#define AMAZON_S_RCU_PPE_CONF               ((volatile u32*)(RCU_BASE + 0x0012C))


/*--- Power Management Unit ---*/
#define AMAZON_S_PMU                        VR9_PMU_BASE
/* PMU Power down Control Register */
#define AMAZON_S_PMU_PWDCR                  ((volatile u32*)(AMAZON_S_PMU + 0x001C))

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/

/*--- GMAC-Interfaces: ---*/
#define MII_PORT_0	0
#define MII_PORT_1	1

/*--- Switch Modes: ---*/
#define RGMII_MODE          0
#define MII_MODE            1
#define REV_MII_MODE        2
#define RED_MII_MODE_IC     3   /*--- Input clock ---*/
#define RGMII_MODE_100MB    4
#define TURBO_REV_MII_MODE  6   /*--- Turbo Rev Mii mode ---*/
#define RED_MII_MODE_OC     7   /*--- Output clock ---*/
#define RGMII_MODE_10MB     8

/*--- DMA: ---*/
#define TX_CHAN_NO      1
#define RX_CHAN_NO      0
#define TOUT_LOOP	    100

#define NUM_DESC_BIT        32 
#define NUM_DESC            NUM_DESC_BIT

/*--- #define MAX_PACKET_SIZE     1536 ---*/
#define PKTSIZE_ALIGN   1536
#define PKTALIGN	    32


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
unsigned char __attribute__ ((aligned(64))) DanubeRxData[NUM_DESC][2048];
unsigned char __attribute__ ((aligned(64))) DanubeTxData[NUM_DESC][2048];

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned short Cpmac_Rnd(void) { 

    return 2048 + get_random();

}

/*------------------------------------------------------------------------------------------*\
 * INTERNE FUNKTIONEN
\*------------------------------------------------------------------------------------------*/
u16 ar9_smi_reg_write(u16 reg, u16 data);
int amazon_receive(void);
void amazon_s_switch_halt(void) {

    int i;

    ar9_smi_reg_write(0<<5|0, 0x800);       /*--- extern isolate mode---*/
    ar9_smi_reg_write(1<<5|0, 0x800);       /*--- extern ---*/

    ar9_smi_reg_write(0x11<<5|0, 0x800);    /*--- intern isolate mode---*/
    ar9_smi_reg_write(0x13<<5|0, 0x800);    /*--- intern ---*/

    DebugPrintf("[%s] set PHYs in Reset 0x%x\n", REG32(AMAZON_S_RCU_RST_REQ));

    /*--- externe PHYs in den Reset: ---*/
    /*--- *GPIO_P2_OUT       = *GPIO_P2_OUT & ~((1<<(37-32))|(1<<(44-32))); ---*/

    /*--- REG32(VR9_ETHSW_MDC_CFG_0)= 0; ---*/

    /*--- interne PHYs in den Reset ---*/
    /*--- REG32(AMAZON_S_RCU_RST_REQ) = (1<<31)|(1<<29); ---*/

    amazon_receive();       /*--- receive queue leeren ---*/

    for(i=0;i<8;i++) {
        *AMAZON_S_DMA_CS = i;
        *AMAZON_S_DMA_CCTRL &= ~1;  /*--- stop the dma channel ---*/
    }
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
u16 ar9_smi_reg_read(u16 reg) {

	REG32(MDIO_CTRL_REG) = MDIO_CTRL_MBUSY | MDIO_CTRL_OP_RD | ((u32) (reg & 0x3ff)); 
    while(REG32(MDIO_CTRL_REG) & MDIO_CTRL_MBUSY);
    delay(1000);
	return((u16) (REG32(MDIO_READ_REG)));
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
u16 ar9_smi_reg_write(u16 reg, u16 data) {

    REG32(MDIO_WRITE_REG) = (u32)data;
	REG32(MDIO_CTRL_REG) = MDIO_CTRL_MBUSY | MDIO_CTRL_OP_WR | ((u32) (reg & 0x3ff));
    while(REG32(MDIO_CTRL_REG) & MDIO_CTRL_MBUSY);
    delay(1000);
	return 0;
}

unsigned int shell_test_count(int argc, char *argv[]) {

#if 0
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
void dma_init_registers(void) {

    *AMAZON_S_DMA_CS    = RX_CHAN_NO;
    *AMAZON_S_DMA_CCTRL = 0x2; /*fix me, need to reset this channel first?*/
    *AMAZON_S_DMA_CPOLL = (1u<<31)|(4<<4);       /*--- ((fDMA/16)*4) clocks between successive Polls ---*/
    delay(100);
    *AMAZON_S_DMA_CDBA  = (u32)rx_des_ring; /*--- set descriptor base ---*/
    *AMAZON_S_DMA_CDLEN = NUM_DESC_BIT;
    *AMAZON_S_DMA_CIE   = 0;
    *AMAZON_S_DMA_CCTRL = 0x30000;

    *AMAZON_S_DMA_CS    = TX_CHAN_NO;
    *AMAZON_S_DMA_CCTRL = 0x2;      /*fix me, need to reset this channel first?*/
    *AMAZON_S_DMA_CPOLL = (1u<<31)|(4<<4);       /*--- ((fDMA/16)*4) clocks between successive Polls ---*/
    delay(100);
    *AMAZON_S_DMA_CDBA  = (u32)tx_des_ring;
    *AMAZON_S_DMA_CDLEN = NUM_DESC_BIT;
    *AMAZON_S_DMA_CIE   = 0;
    *AMAZON_S_DMA_CCTRL = 0x30100;

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void dma_init(void) {

    /*--- enable DMA from PMU ---*/
    *AMAZON_S_PMU_PWDCR &= ~PMU_DMA;

    /*--- Reset DMA ---*/
    *AMAZON_S_DMA_CTRL |= 1;
    *VR9_DMA_IRNEN = 0;/*disable all the interrupts first*/

    /*--- Clear Interrupt Status Register ---*/
    *VR9_DMA_IRNCR = 0xfffff;
    /*--- disable all the dma interrupts ---*/
    *VR9_DMA_IRNEN = 0; 
    
    dma_init_registers();

    /*--- enable the poll function and set the poll counter ---*/
    *AMAZON_S_DMA_CPOLL = (1<<31)|(4<<4);       /*--- ((fDMA/16)*4) clocks between successive Polls ---*/

    /*--- set port properties, enable endian conversion for switch ---*/
    __asm__("sync");
    *AMAZON_S_DMA_PS    = 0;
    *AMAZON_S_DMA_PCTRL = (1<<12)|(0xF<<8)|(1<<6)|(1<<5)|(1<<3);
    __asm__("sync");

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void dma_buffer_init(void) {

	int i;
    danube_descriptor_t *danube_desc;

	free_tx_num=0;
	tx_num=0;
	rx_num=0;


	for(i=0;i < NUM_DESC; i++) {
        danube_desc = &prx_des_ring[i];
        danube_desc->Status.Dword = 0;
        danube_desc->Status.Bits.OWN=1;
        danube_desc->Status.Bits.DataLen = PKTSIZE_ALIGN;   /* 1536  */
        danube_desc->DataPtr = PHYS(DanubeRxData[i]);
	}

	for(i=0;i < NUM_DESC; i++) {
		danube_desc = &ptx_des_ring[i];
        danube_desc->Status.Dword = 0;
        danube_desc->DataPtr = PHYS(DanubeTxData[i]);
	}

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#define MAX_PHYS    2
static int linkstatus[MAX_PHYS];
void cpmac_link_timer(void) {

    unsigned short status, link, duplex; 
    unsigned short mii_config = (VR9_ETHSW_MII_CFG_EN | VR9_ETHSW_MII_CFG_MIIMODE_RMIIM);
    unsigned short phy_status = PHY_PORT_LINK_UP | PHY_PORT_FLOWTX_EN | PHY_PORT_FLOWRX_EN;
    unsigned int phy_addr_reg, mii_config_reg;
    int port;

    for (port=0;port<MAX_PHYS;port++) {
        status = ar9_smi_reg_read(port<<5|0x11);

        if ((status & (1<<10)) && (status & (1<<11))) {
            DBG_CPMAC("{%s} port %d status 0x%x\n", __FUNCTION__, port, status);
            phy_addr_reg = port ? VR9_ETHSW_PHY_ADDR1 : VR9_ETHSW_PHY_ADDR0;
            mii_config_reg = port ? VR9_ETHSW_MII_CFG_1 : VR9_ETHSW_MII_CFG_0;

            duplex = ((status >> 13) & 1) ? PHY_PORT_FULLDUPLEX_EN : PHY_PORT_FULLDUPLEX_DIS;
            link   = ((status >> 14) & 3);

            switch (link & 0x3) {
                case 0:                 /*--- 10MBit ---*/
                    phy_status |= PHY_PORT_SPEED_10 | duplex;
                    mii_config |= VR9_ETHSW_MII_CFG_MIIRATE_M2P5;
                    break;
                case 1:                 /*--- 100MBit ---*/
                    phy_status |= PHY_PORT_SPEED_100 | duplex;
                    mii_config |= VR9_ETHSW_MII_CFG_MIIRATE_M25;
                    break;
            }
            if (linkstatus[port] != (duplex | link)) {
                DBG_CPMAC("[%s] port %d status 0x%x duplex 0x%x link 0x%x address 0x%x\n", __FUNCTION__, port, status, duplex, link, phy_addr_reg);
                DBG_CPMAC("{%s} set new status 0x%x\n", __FUNCTION__, duplex | link);
                REG32(phy_addr_reg) = phy_status;
                REG32(mii_config_reg) = mii_config;
                linkstatus[port] = (duplex | link);
            }
        }
    }

    return;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void gphy_setup_autopolling(unsigned short addr) {

    if(((ar9_smi_reg_read(addr|0x1e)) & 0x7FFF) >= 0x20A) { // Check certain FW version. Only enable compatibility
        // The following 4 MMD Register accesses are required to set the Compatibility bit for GPHYv1.4 and later
        ar9_smi_reg_write(addr|0x0D,0x001F);		 		 // make an MMD access to internal registers
        ar9_smi_reg_write(addr|0x0E,0x01FF);		 		 // Address of the internal register
        ar9_smi_reg_write(addr|0x0D,0x401F);		 		 // Make a Data Access to it
        ar9_smi_reg_write(addr|0x0E,0x0001);		 		 // Set the Compatibility Bit

        // Optional Part setting the sticky bit to make the Compatibility bit (including all PHY specific registers
        // sticky, i.e. they retain their value after a PHY-reset.
        ar9_smi_reg_write(addr|0x14,0x8106);		 		 // Set the "Sticky" Bit (only when wanted). Depending on Driver if required.
        ar9_smi_reg_write(addr|0x00,0x8000);		 		 // Reset the PHY. Optional. Depending on Driver where to do
    }
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void init_external_phys(void) {

    unsigned int count = 100000;
    unsigned short chipID, subID;

    DBG_CPMAC("[%s]\n", __FUNCTION__);

    delay(10000000);
    *GPIO_P2_OUT |= ((1<<(37-32))|(1<<(44-32)));   /*--- unreset external PHYs ---*/

    while (count && ar9_smi_reg_read((0<<5)|0) == 0xFFFF)     /*--- warten bis der PHY aus dem Reset ---*/
        count--;

    chipID = ar9_smi_reg_read((0<<5)|2);
    switch (chipID) {
        case PHY_11G_ID1:
        case PHY_11G_ID1_14:
            DebugPrintf("Infineon PHY11G detected\n");

            /*--- Optimierung der ADC-Einstellung im PHY - Hinweis von Lantiq ---*/
            ar9_smi_reg_write((0<<5|0x1d), 0x100);      /*--- TPGDATA = 0x100 ---*/
            ar9_smi_reg_write((0<<5|0x9),  0x700);      /*--- GCTRL.MSPT = 0x1 ---*/
            ar9_smi_reg_write((1<<5|0x1d), 0x100);      /*--- TPGDATA = 0x100 ---*/
            ar9_smi_reg_write((1<<5|0x9),  0x700);      /*--- GCTRL.MSPT = 0x1 ---*/

            /*--- externe PHYs ---*/
            REG32(VR9_ETHSW_MII_CFG_0) = (VR9_ETHSW_MII_CFG_EN | VR9_ETHSW_MII_CFG_MIIRATE_AUTO | VR9_ETHSW_MII_CFG_MIIMODE_RGMII);
            REG32(VR9_ETHSW_MII_CFG_1) = (VR9_ETHSW_MII_CFG_EN | VR9_ETHSW_MII_CFG_MIIRATE_AUTO | VR9_ETHSW_MII_CFG_MIIMODE_RGMII);

            /*--- set MAC0 & MAC1 in autoneg Mode ---*/
            REG32(VR9_MAC_0_CTRL_0) = 0x0180;
            REG32(VR9_MAC_1_CTRL_0) = 0x0180;

            gphy_setup_autopolling((0<<5));
            gphy_setup_autopolling((1<<5));

            REG32(VR9_ETHSW_MDC_CFG_0) |= (1<<1)|(1<<0);        /*--- enable PHY polling for all ports ---*/

            break;
        case AR8030_ID1:
            DebugPrintf("Atheros 8030/35 detected\n");

            /*--- set MAC0 & MAC1 in autoneg Mode ---*/
            REG32(VR9_MAC_0_CTRL_0) = 0x0180;
            REG32(VR9_MAC_1_CTRL_0) = 0x0180;

            Enqueue_Timer(0 , TIMER_NO_LINK, timer_getvalue() + AUTO_MDIX_WAIT);    /*--- nur bei Atheros PHYs ---*/

            break;
        default:
            subID =  ar9_smi_reg_read((0<<5)|3);
            DebugPrintf("<ERROR no valid external Phy detected 0x%x 0x%X>\n", chipID, subID);
            break;
    }


}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#define BSP_SWITCH	  		        (0xBE108000)
#define BSP_SWITCH_PMAC_RX_IPG		(BSP_SWITCH + 0x0A8)
extern unsigned char phy_fw;
void setup_internal_phys(void) {

    REG32(AMAZON_S_RCU_RST_REQ) = 0xa0200320;
    delay(100);
    REG32(VR9_ETHSW_GLOB_CTRL) |= (1<<15);

    REG32(VR9_CGU_BASE + CGU_IF_CLK_OFF) |= 8;  /* Change the CGU_IF_CLK programming to get gphy to select internal clock */
    delay(10000);

    REG32(0xbf10304c) = 0x1fe70000;   /*gphy0 config for 25Mhz input clock only*/
    delay(100000);

    /*--- die FW der PHYs ist 7zip gepackt, um Platz zu sparen ---*/
    decompress_kernel(0xa0200000, &phy_fw, 0);

    /* program fw base address */
    REG32(0xBF203020) = 0x200000;  // address inside DDR1/2
    REG32(0xBF203068) = 0x200000;  // address inside DDR1/2

    REG32(AMAZON_S_RCU_RST_REQ) = 0xa0000020;
    delay(1000000);
    REG32(AMAZON_S_RCU_RST_REQ) = 0x20;

    REG32(VR9_PMU_BASE + PMU_PWDCR_OFF) = 0x2;
    delay(1000000); /*wait 200ms*/
    REG32(BSP_SWITCH_PMAC_RX_IPG) = 0x8b;

    REG32(VR9_ETHSW_MDC_CFG_1)=(1<<15);
    while (REG32(VR9_ETHSW_MDC_CFG_1) == (1<<15));

    REG32(0xbf203048) = 0xc0;
    delay(1000);
    REG32(0xbf203048) = 0x0;
    delay(1000);

    /*Disable PHY polling for each port*/		
    REG32(VR9_ETHSW_MDC_CFG_0)=0;
    REG32(VR9_ETHSW_MDC_CFG_1)=0x00008105;
    delay(100);

    // Apply workaround for buffer congestion
    REG32(VR9_ETHSW_MAC_CTRL_1 + ( 6 * 0x30)) |=  ((1<< 0x8));    // Short Preamble
    REG32(VR9_ETHSW_MAC_CTRL_1 + ( 6 * 0x30)) &= ~((0xF));       // Setting TX IPG
    REG32(VR9_ETHSW_MAC_CTRL_1 + ( 6 * 0x30)) |=  ((0xC));        // to 7 bytes
    REG32(VR9_ETHSW_MAC_CTRL_6 + ( 6 * 0x30)) |=  (1 << 6);       // Setting RX Buffer to bypass

    // Limiting global threshholds to 254 to avoid systematical concept weakness ACM bug
    REG32(VR9_ETHSW_BM_FSQM_GCTRL) &= (0xFD);
    REG32(VR9_ETHSW_BM_GCTRL)      |= (0x01);
    REG32(VR9_ETHSW_BM_GCTRL)      &= (0xFFFE);

    REG32(0xBE10a530)  = 0x107;
    REG32(0xBE10a544) |= 0x40;

    REG32(VR9_ETHSW_PMAC_HD_CTL) |= VR9_ETHSW_PMAC_HD_CTL_AC;   /*--- add CRC for packets ---*/

    /*--- interne PHYs ---*/
    REG32(VR9_ETHSW_MII_CFG_2) = (VR9_ETHSW_MII_CFG_EN | VR9_ETHSW_MII_CFG_MIIRATE_AUTO | VR9_ETHSW_MII_CFG_MIIMODE_INTERN);
    REG32(VR9_ETHSW_MII_CFG_4) = (VR9_ETHSW_MII_CFG_EN | VR9_ETHSW_MII_CFG_MIIRATE_AUTO | VR9_ETHSW_MII_CFG_MIIMODE_INTERN);
    REG32(VR9_ETHSW_MII_CFG_3) = ~(VR9_ETHSW_MII_CFG_EN);
    REG32(VR9_ETHSW_MII_CFG_5) = ~(VR9_ETHSW_MII_CFG_EN);

    // Configure port 2,4 phy address and auto-polling mode
    REG32(VR9_ETHSW_PHY_ADDR2) = PHY_PORT_SPEED_AUTO | 0x11;        /*--- PHY Addresse 0x11 ---*/
    REG32(VR9_ETHSW_PHY_ADDR4) = PHY_PORT_SPEED_AUTO | 0x13;        /*--- PHY Addresse 0x13 ---*/

    // Configure port 2,3,4,5 MAC control register
    // All in Auto-negotiation mode.. [Default]
    REG32(VR9_MAC_2_CTRL_0) = 0x0180;
    REG32(VR9_MAC_4_CTRL_0) = 0x0180;

    /*To avoid the packet drop issue, please set the TXDLY bits of PCDU0, 1 , 5 to 1.*/
    REG32(VR9_ETHSW_PCDU_0)=(REG32(VR9_ETHSW_PCDU_0) & (~0x7)) | 0x1;
    REG32(VR9_ETHSW_PCDU_1)=(REG32(VR9_ETHSW_PCDU_1) & (~0x7)) | 0x1;
    REG32(VR9_ETHSW_PCDU_5)=(REG32(VR9_ETHSW_PCDU_5) & (~0x7)) | 0x1;

    REG32(VR9_ETHSW_MDC_CFG_0)= (1<<4)|(1<<2); /*--- enable PHY polling for internal ports ---*/
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void switch_register_reset(void);
unsigned int Cpmac_Init (void) {

    FlushDCache();

    prx_des_ring = (danube_descriptor_t *)UNCACHED(rx_des_ring);
    ptx_des_ring = (danube_descriptor_t *)UNCACHED(tx_des_ring);

    /*--- erstmal initialisieren, damit Atheros seine Configwerte latchen kann ---*/
    REG32(VR9_ETHSW_MII_CFG_0) = (VR9_ETHSW_MII_CFG_EN | VR9_ETHSW_MII_CFG_MIIMODE_RMIIM | VR9_ETHSW_MII_CFG_MIIRATE_M25);
    REG32(VR9_ETHSW_MII_CFG_1) = (VR9_ETHSW_MII_CFG_EN | VR9_ETHSW_MII_CFG_MIIMODE_RMIIM | VR9_ETHSW_MII_CFG_MIIRATE_M25);

    switch_register_reset();
    setup_internal_phys();
    init_external_phys();

    dma_buffer_init();
	dma_init();

	/*--- turn on DMA rx & tx channel ---*/
    *AMAZON_S_DMA_CS = RX_CHAN_NO;
    *AMAZON_S_DMA_CCTRL |= 1;   /*--- turn on the channel ---*/

    /*--- die Ports untereinander trennen ---*/
    REG32(VR9_ETHSW_PCE_PMAP_2) = (1<<6);       /*--- alles an Port6 ---*/
    REG32(VR9_ETHSW_PCE_PMAP_3) = (1<<6);       /*--- alles an Port6 ---*/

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
                DebugPrintf("receive Descriptor len %d\n", len);
                {
                    int i;
                    unsigned char *p = (unsigned char *)dma_descr->DataPtr;
                    for (i=0;i<64;i++) {
                        DebugPrintf("0x%x ", *p++);
                    }
                    DebugPrintf("\n");
                }
#endif

                buffer = Dequeue_Buffer(&free_Queue);   /*--- wir bekommen immer einen Buffer aus der free_Queue ---*/
                memcpy(buffer->Data, (unsigned char *)dma_descr->DataPtr, len);
                buffer->Buffer.Dword = len;

#if 0
                /*---------------------------------------------------------------*\
                 * das vlan merken
                \*---------------------------------------------------------------*/
                eth = (eth_Header *)descriptor->pData;
                if (eth->eth.type == wfix(TYPE_VLAN)) {
                    set_vlan(eth->vlan.source, eth->vlan.vlan);
                }
#endif

                Enqueue_Buffer(&ip_Queue, buffer);

                /*--- den Descriptor neu aufsetzen ---*/
		        dma_descr->Status.Dword = 0;
		        dma_descr->Status.Bits.OWN=1;
		        dma_descr->Status.Bits.DataLen = PKTSIZE_ALIGN;   /* 1536  */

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

#if 0
	for(i=0; tx_desc->Packet.Bits.OWN==1; i++) {
		if(i >= TOUT_LOOP) {
			DBG_CPMAC("switch send error: No Tx Descriptor...");
            return -1;
		}
	}
#endif

    if (tx_Items[free_tx_num]== 0) {
        /*--- DebugPrintf("[%s] send descr %d %d Bytes\n", __FUNCTION__, free_tx_num, buffer->Buffer.Dword); ---*/
        tx_Items[free_tx_num] = buffer;

        /*--- dcache_hit_invalidate( NUM_DESC * sizeof(danube_descriptor_t), tx_des_ring); ---*/
        /*--- dcache_hit_invalidate( length, tx_desc->DataPtr); ---*/
        /*--- FlushDCache(); ---*/
#if 0
        if(length < 60)
            tx_desc->Status.Bits.DataLen = 60;
        else
#endif
        tx_desc->Status.Dword      = 0;
        tx_desc->Status.Bits.Sop   = 1;
        tx_desc->Status.Bits.Eop   = 1;
        tx_desc->Status.Bits.DataLen = length;
        memcpy((unsigned char *)tx_desc->DataPtr, buffer->Data, buffer->Buffer.Dword);

#if 0
        DebugPrintf("send Descriptor len %d\n", length);
        {
            int i;
            unsigned char *p = (unsigned char *)tx_desc->DataPtr;
            for (i=0;i<64;i++) {
                DebugPrintf("0x%x ", *p++);
            }
            DebugPrintf("\n");
        }
#endif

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
unsigned short switch_init_data[0x40][4] = {
    { 0x88c3, 0xffff, 0x492,  0x0 },
    { 0x8100, 0xffff, 0x871,  0x200 },
    { 0x800,  0xffff, 0x5060, 0x9a00 },
    { 0x86dd, 0xffff, 0x5460, 0x9a00 },
    { 0x8864, 0xffff, 0x4460, 0x9a00 },
    { 0x8863, 0xffff, 0x4060, 0x9a00 },
    { 0x88a8, 0xffff, 0x471,  0x200 },
    { 0x8100, 0xffff, 0x471,  0x200 },
    { 0x0,    0xf800, 0x2bf0, 0x1a00 },
    { 0x0,    0x0,    0xbc60, 0x9a00 },
    { 0x600,  0x600,  0xc460, 0x9a00 },
    { 0x0,    0x0,    0x33f0, 0x9a00 },
    { 0xaaaa, 0xffff, 0x3bf0, 0x9a00 },
    { 0x0,    0x0,    0xc7f0, 0x1a00 },
    { 0x300,  0xff00, 0xc7f0, 0x400 },
    { 0x0,    0x0,    0xc7f0, 0x1a00 },
    { 0x0,    0x0,    0x4bf1, 0x9a00 },
    { 0x0,    0x0,    0x4a01, 0x8600 },
    { 0x21,   0xffff, 0x53f0, 0x9a00 },
    { 0x0,    0x0,    0xc7f0, 0x1a00 },
    { 0x4000, 0xf000, 0x5cd2, 0xd00 },
    { 0x6000, 0xf000, 0x88d1, 0x8800 },
    { 0x0,    0x0,    0xc7f0, 0x1a00 },
    { 0x11,   0xff,   0x6d01, 0x1a00 },
    { 0x6,    0xff,   0x6d01, 0x1a00 },
    { 0x2,    0xff,   0x7d01, 0x1a00 },
    { 0x0,    0x0,    0x7501, 0x1a00 },
    { 0x0,    0x0,    0x7112, 0x1a00 },
    { 0x0,    0x0,    0xbff0, 0x5a00 },
    { 0x0,    0x0,    0x7912, 0x1a00 },
    { 0x0,    0x0,    0xc7f0, 0x1a00 },
    { 0x0,    0x0,    0x8112, 0x1a00 },
    { 0x0,    0x0,    0x87f0, 0x5a00 },
    { 0x0,    0x0,    0xc632, 0xe00  },
    { 0x1100, 0xff00, 0xba20, 0x9a00 },
    { 0x600,  0xff00, 0xba20, 0x9a00 },
    { 0x0,    0xff00, 0xa108, 0x9200 },
    { 0x2b00, 0xff00, 0xa108, 0x9400 },
    { 0x3c00, 0xff00, 0xa108, 0x9600 },
    { 0x0,    0x0,    0xc220, 0x9a00 },
    { 0x1100, 0xff00, 0xbe20, 0x3a00 },
    { 0x600,  0xff00, 0xbe20, 0x3a00 },
    { 0x0,    0xff00, 0xa3f0, 0x3200 },
    { 0x2b00, 0xff00, 0xa3f0, 0x3400 },
    { 0x3c00, 0xff00, 0xa3f0, 0x3600 },
    { 0x0,    0x0,    0xc620, 0x9a00 },
    { 0x0,    0x0,    0xbd18, 0x1a00 },
    { 0x0,    0x0,    0xc631, 0x1000 },
    { 0x0,    0x0,    0xc518, 0x1a00 },
    { 0x0,    0x0,    0xc7f0, 0x1800 },
    { 0x0,    0x0,    0xc7f0, 0x1800 },
    { 0x0,    0x0,    0xc7f0, 0x1800 },
    { 0x0,    0x0,    0xc7f0, 0x1800 },
    { 0x0,    0x0,    0xc7f0, 0x1800 },
    { 0x0,    0x0,    0xc7f0, 0x1800 },
    { 0x0,    0x0,    0xc7f0, 0x1800 },
    { 0x0,    0x0,    0xc7f0, 0x1800 },
    { 0x0,    0x0,    0xc7f0, 0x1800 },
    { 0x0,    0x0,    0xc7f0, 0x1800 },
    { 0x0,    0x0,    0xc7f0, 0x1800 },
    { 0x0,    0x0,    0xc7f0, 0x1800 },
    { 0x0,    0x0,    0xc7f0, 0x1800 },
    { 0x0,    0x0,    0xc7f0, 0x1800 },
    { 0x0,    0x0,    0xc7f0, 0x1800 }
};

void switch_register_reset(void) {

    int i;

    /*--- DebugPrintf("{%s}\n", __FUNCTION__); ---*/

    VR9_REG_WR(0, 2);
    VR9_REG_WR(0, 1);

    VR9_REG_WR(0xc40, 0x8000);

    for (i=0;i<7;i++) {
        VR9_REG_WR(0xa80 + (i * 6), 0x18);
        VR9_REG_WR(0xbc0 + (i * 6), 0x5002);
    }

    for (i=0; i<0x40; i++) {
        VR9_REG_WR(0x44e, i);
        if (!i)
            VR9_REG_WR(0x44f, 0x0);
        else
            VR9_REG_WR(0x44f, 0x20);
        VR9_REG_WR(0x44f, 0x20);
        VR9_REG_WR(0x440, 0x0);
        VR9_REG_WR(0x441, 0x0);
        VR9_REG_WR(0x442, 0x0);
        VR9_REG_WR(0x443, 0x0);
        VR9_REG_WR(0x444, 0x0);
        VR9_REG_WR(0x445, 0x0);
        VR9_REG_WR(0x446, 0x0);
        VR9_REG_WR(0x447, 0x0);
        VR9_REG_WR(0x448, 0x0);
        VR9_REG_WR(0x449, 0x0);

        VR9_REG_WR(0x44a, switch_init_data[i][0]);
        VR9_REG_WR(0x44b, switch_init_data[i][1]);
        VR9_REG_WR(0x44c, switch_init_data[i][2]);
        VR9_REG_WR(0x44d, switch_init_data[i][3]);

        VR9_REG_WR(0x44f, 0x20);
        VR9_REG_WR(0x44f, 0x20);
        VR9_REG_WR(0x44f, 0x20);
        VR9_REG_WR(0x44f, 0x8020);
    }

    VR9_REG_WR(0x456, 0x8);
    VR9_REG_WR(0x454, 0x7f);
    VR9_REG_WR(0x455, 0x7f);

    VR9_REG_WR(0x80, 0x1);
    VR9_REG_WR(0x82, 0x1);
    VR9_REG_WR(0x84, 0x1);
    VR9_REG_WR(0x86, 0x1);
    VR9_REG_WR(0x88, 0x1);
    VR9_REG_WR(0x8a, 0x1);
    VR9_REG_WR(0x8c, 0x1);

    VR9_REG_WR(0x903, 0x100);
    VR9_REG_WR(0x90f, 0x100);
    VR9_REG_WR(0x91b, 0x100);
    VR9_REG_WR(0x927, 0x100);
    VR9_REG_WR(0x933, 0x100);
    VR9_REG_WR(0x93f, 0x100);
    VR9_REG_WR(0x94b, 0x100);
    
    VR9_REG_WR(0xaa4, 0x1a);
    VR9_REG_WR(0x92d, 0x640);
    VR9_REG_WR(0xccb, 0x8b);

    for (i=0;i<7;i++) {
        VR9_REG_WR(0xa80 + (i * 6), 0x19);
        VR9_REG_WR(0xbc0 + (i * 6), 0x5003);
    }
    VR9_REG_WR(0xaa4, 0x1b);

}



