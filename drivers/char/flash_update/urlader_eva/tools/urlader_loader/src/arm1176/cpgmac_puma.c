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

#include "cppi41.h"
#include "ath_phy.h"

#ifndef NDEBUG
/*--- #define DEBUG_CPMAC ---*/
#define DBG_CPMAC(args...)      /*--- DebugPrintf(args) ---*/
#else
#define DBG_CPMAC(args...)      /*--- DebugPrintf(args) ---*/
#endif

#if 1
#define dcache_wbi(address,len)
#define dcache_i(address,len)
#else
void dcache_wbi(void *address, unsigned len);
void dcache_i(void *address, unsigned len);
#endif

eth_HwAddress sed_ethMacAddr = {0x00,0x04,0x0E,0xFF,0xFF,0x01};

/*--- ein paar Register- Definitionen ---*/
extern union _hw_non_reset  * const RESET;
extern struct gpio_regs     * const GPIO;

struct cpgmac_f_regs     *CPGMAC_F   = NULL;

extern unsigned int DATA_END;
struct _urlader_config_ *urlader_config = (struct _urlader_config_ *)&DATA_END;

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void mdio_write(unsigned int phy, unsigned int address, unsigned short value) {

    struct mdio_regs *MDIO = (struct mdio_regs *)&(*(volatile unsigned int *)AVALANCHE_MDIO_BASE);

    MDIO->userintraw = 1;
    MDIO->user[0].access.Reg = (MDIO_USER_ACCESS_GO + 
                                MDIO_USER_ACCESS_WRITE +
                                MDIO_USER_ACCESS_REGADDR(address & 0x1F ) +
                                MDIO_USER_ACCESS_PHYADDR(phy) +
                                value);
    while(!MDIO->userintraw)
        ;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned short mdio_read(unsigned int phy, unsigned int address) {

    struct mdio_regs *MDIO = (struct mdio_regs *)&(*(volatile unsigned int *)AVALANCHE_MDIO_BASE);

    MDIO->userintraw = 1;
    MDIO->user[0].access.Reg = (MDIO_USER_ACCESS_GO + 
                                MDIO_USER_ACCESS_REGADDR(address & 0x1F ) +
                                MDIO_USER_ACCESS_PHYADDR(phy));
    while(!MDIO->userintraw)
        ;
    
    return MDIO->user[0].access.Bits.data;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if defined(CONFIG_SWITCH_8316) || defined(CONFIG_SWITCH_8216)
unsigned int ath_mdio_read(unsigned short address) {

    unsigned int tmp, tmp1, reg_addr;

    reg_addr = (address & 0xfffffffc);
    mdio_write(0x18, 0, (reg_addr >> 9) & 0x1ff);
    tmp = mdio_read(0x10 | ((reg_addr >> 6) & 0x7), (reg_addr >> 1) & 0x1F);
    tmp1 = mdio_read(0x10 | ((reg_addr >> 6) & 0x7), ((reg_addr >> 1) & 0x1F) + 1);
    return (tmp | (tmp1 << 16));
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void ath_mdio_write(unsigned short address, unsigned int value) {

    unsigned int reg_addr;

    reg_addr = (address & 0xfffffffc);
    mdio_write(0x18, 0, (reg_addr >> 9) & 0x1ff);
    mdio_write(0x10 | ((reg_addr >> 6) & 0x7), ((reg_addr >> 1) & 0x1F) + 1, value >> 16);
    mdio_write(0x10 | ((reg_addr >> 6) & 0x7), (reg_addr >> 1) & 0x1F, value & 0xFFFF);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static inline void init_atheros(void) {

    int port, tmp;

    while( mdio_read(0, 0) == 0xFFFF);

    for (port=0;port<5;port++) {
        mdio_write(port, ATHR_PHY_CONTROL, ATHR_CTRL_SOFTWARE_RESET + ATHR_CTRL_AUTONEGOTIATION_ENABLE);
        mdio_write(port, ATHR_AUTONEG_ADVERT, ATHR_ADVERTISE_ALL);
    }

    delay(2000);

    tmp = ath_mdio_read(ATHR_PHY_CONTROL);
    ath_mdio_write(ATHR_PHY_CONTROL, tmp | (1<<24));

    for (port = 0x200; port < 0x600; port+=0x100) {
        ath_mdio_write(port, ATH_PORT_STATUS_LINKEN);
    }

    ath_mdio_write(0x38, 0xc000050e);
    ath_mdio_write(0x104, 0x6004);

#if defined(CONFIG_SWITCH_8316)
    /*--- if (id == ID_AR8316) { ---*/
        ath_mdio_write(0x78, (0xF<<4));

        tmp = ath_mdio_read(0x108);
        tmp |= ((1<<24)|(1<<2));
        ath_mdio_write(0x108, tmp);

        ath_mdio_write(0x100, 0x7E);
        ath_mdio_write(0x2C, 0x3F003F);     /*--- unknown UNIcast werden auch zum CPU-Port geleitet ---*/

        /*--- MAC0_MAC_MODE -> 1 - MAC0_GMII_EN -> 1 - MAC0_RGMII_EN -> 0 - MAC5_MAC_MODE	-> 1 - PHY_PLL_ON -> 1 ---*/
        ath_mdio_write(0x08, 0x010E5B71);
    /*--- } ---*/
#endif /*--- #if defined(CONFIG_SWITCH_8316) ---*/
 
}
#endif /*--- #if defined(CONFIG_SWITCH_8316) ---*/

/*------------------------------------------------------------------------------------------*\
 * Performs output voltage amplitude adjustments as per ET1011C errata. 
 * Note : Expects PHY to be in FOUND state
\*------------------------------------------------------------------------------------------*/
#if 0
#if !defined(CONFIG_SWITCH_8316) && !defined(CONFIG_SWITCH_8216)
void _fixup_et1011c_phy (unsigned int PhyNum) {

    unsigned short tmp;
    DebugPrintf("Setting PHY %d registers as per ET1011C errata...\n", PhyNum);

    /*--- MdioSetBits (PhyNum, 0, 11); ---*/
    tmp = mdio_read(PhyNum, 0);
    mdio_write(PhyNum, 0, tmp | 11);

    /*--- MdioSetBits (PhyNum, 18, (1<<2)); ---*/
    tmp = mdio_read(PhyNum, 18);
    mdio_write(PhyNum, 18, tmp | (1<<2));

    mdio_write (PhyNum, 16, 0x8805);
    mdio_write (PhyNum, 17, 0xF03E);
    mdio_write (PhyNum, 16, 0x8806);
    mdio_write (PhyNum, 17, 0x003E);
    mdio_write (PhyNum, 16, 0x8807);
    mdio_write (PhyNum, 17, 0x1F00);

    /*--- MdioClearBits (PhyNum, 18, (1<<2)); ---*/
    tmp = mdio_read(PhyNum, 18);
    mdio_write(PhyNum, 18, tmp & ~(1<<2));

    /*--- MdioClearBits (PhyNum, 0, 11); ---*/
    tmp = mdio_read(PhyNum, 0);
    mdio_write(PhyNum, 0, tmp & ~11);

    return;
}
#endif /*--- #if !defined(CONFIG_SWITCH_8316) ---*/
#endif

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static inline void hw_setup(void) {

    struct mdio_regs         *MDIO       = (struct mdio_regs *)&(*(volatile unsigned int *)AVALANCHE_MDIO_BASE);
    struct cpgmac_f_regs     *CPGMAC_F   = (struct cpgmac_f_regs *)(AVALANCHE_LOW_CPMAC_BASE);

    /*--- mdio- enable ---*/
    MDIO->control.Bits.clk_div = 100;
    MDIO->control.Bits.enable = 1;
    delay(500000);

#if defined(CONFIG_SWITCH_8316) ||defined(CONFIG_SWITCH_8216)
    init_atheros();
#else
    CPGMAC_F->MAC_CONTROL.Bits.gig = 0; 
    CPGMAC_F->MAC_CONTROL.Bits.gig_force = 0;

    {
        unsigned int count = 1000;
        while ((mdio_read(0, 2) == 0xFFFF) && count--) ;        /*--- warten bis PHY aus dem Reset ---*/

        mdio_write(0, 4, 0x1E1);
    }
#if 0
    if (0x282 != mdio_read(1, 2)) {    /*--- read VersionRegister ---*/
        DebugPrintf("<unknown PHY-Version>\n");
        return;
    }

    Enqueue_Timer(0 , TIMER_NO_LINK, timer_getvalue() + AUTO_MDIX_WAIT);
    _fixup_et1011c_phy(1);
#endif
#endif /*--- #if !defined(CONFIG_SWITCH_8316) ---*/

    CPGMAC_F->RX_MBP_ENABLE.Reg = 0;
    CPGMAC_F->RX_UNICAST_CLEAR.Reg = 0xFF;                  /*--- disable all UNICAST_RX Channels ---*/
    CPGMAC_F->RX_UNICAST_SET.Reg = 1;                       /*--- initialize `only' ch 0 ---*/
    CPGMAC_F->MAC_HASH1 = 0;
    CPGMAC_F->MAC_HASH2 = 0;

    CPGMAC_F->MAC_INDEX = 0;
    CPGMAC_F->DEST_QUEUE = (3<<14) | 0xFF;


    /*--- set receive-address ---*/ 
    CPGMAC_F->MAC_ADDR_HIGH.Reg = (sed_ethMacAddr[2] << 24) | (sed_ethMacAddr[3] << 16) | (sed_ethMacAddr[4] << 8)  | (sed_ethMacAddr[5]);
    CPGMAC_F->MAC_ADDR_LOW.Reg = (3<<19) | (sed_ethMacAddr[0] << 8) | (sed_ethMacAddr[1]);
    
    /*--- Set source MAC address - REQUIRED ---*/
    CPGMAC_F->MAC_SRC_ADDR_HIGH.Reg = (sed_ethMacAddr[2] << 24) | (sed_ethMacAddr[3] << 16) | (sed_ethMacAddr[4] << 8)  | (sed_ethMacAddr[5]);
    CPGMAC_F->MAC_SRC_ADDR_LOW.Reg  = ((sed_ethMacAddr[1]) |  sed_ethMacAddr[0] << 8);

}

/*------------------------------------------------------------------------------------------*\
 * wir legen die BufferDescriptoren hier statisch an - jeweils für TX + RX
\*------------------------------------------------------------------------------------------*/
static CPPI41_HMPD __attribute__ ((aligned(64)))BufferDescriptor[CPMAC_INIT_RX_BUFFER+CPMAC_INIT_TX_BUFFER];
CPPI41_HMPD *bdTxFreeList = 0;

#if ((CPMAC_INIT_RX_BUFFER+CPMAC_INIT_TX_BUFFER) > 32)
    #error "CPMAC_INIT_RX_BUFFER + CPMAC_INIT_TX_BUFFER > 32"
#endif

static Item __attribute__ ((aligned(128)))buffer[CPMAC_INIT_RX_BUFFER+CPMAC_INIT_TX_BUFFER];
static Item *free_Queue = 0;

/*------------------------------------------------------------------------------------------*\
 * bufferdescriptor & buffer zusammensetzen und in die RX-Queue setzen
\*------------------------------------------------------------------------------------------*/
unsigned int queue_Rx_Buffer(CPPI41_HMPD *bd) {

    Item *buffer = 0;

    /* Set these packets to go back to the RX free queue on TX */
    buffer = free_Queue;
    free_Queue = buffer->next;
    buffer->next = 0;

    bd->DescInfo      = CPPI41_HM_DESCINFO_DTYPE_HOST;
    bd->SrcDstTag     = 0;
    bd->PktInfo       = (CPPI4_PKTTYPE_ETHERNET<<CPPI41_HM_PKTINFO_PKTTYPE_SHIFT) |
                         CPPI41_HM_PKTINFO_RETPOLICY_SPLIT | QM_RXFQ(RXFQHOST);
    bd->DataLength    = 0;
    bd->DataPtr       = 0;
    bd->NextDescPtr   = 0;
    bd->BufPtr        = (UINT32)(buffer->Data);
    bd->BufLength     = BUFFER_DATA_SIZE;
    bd->hPkt          = (void *)buffer;

    dcache_i( (void *)bd->BufPtr, BUFFER_DATA_SIZE );
    dcache_wbi((void*)bd,64);
    /* Push buffer descriptor/buffer onto Host RXFQ */
    Cppi4PushRXFQ(bd|HMPD_SZCODE,RXFQHOST);
    return 0;
}

/*------------------------------------------------------------------------------------------*\
 * init CPGMAC_F functions
\*------------------------------------------------------------------------------------------*/
unsigned int Cpmac_Init (void) {

    struct cpgmac_f_regs     *CPGMAC_F   = (struct cpgmac_f_regs *)(AVALANCHE_LOW_CPMAC_BASE);
    unsigned int i, channel;

    hw_setup();

    /*--- Setup QM to use all of on-chip RAM for linking ---*/
    QM_LINKRAM_RGN0BASE = 0x3160000;
    QM_LINKRAM_RGN0SIZE = 1024;
    QM_LINKRAM_RGN1BASE = 0;

    /*--- Program the descriptor region 0 ---*/
    QM_DESCRAM_BASE(0) = (unsigned int)BufferDescriptor;             /*--- memory-region ---*/ 
    QM_DESCRAM_CTRL(0) = (1<<8) | (5);      /*--- 2^5 = 32 Buffers ---*//*--- size of memory-region (3.32) ---*/

    /*--- Reset the queues we'll be using ---*/
    Cppi4PushRXFQ(0,RXFQHOST);      /* Reset Host Rx Free Queue */
    QM_RXFQ_STARVECNT(RXFQHOST);    /* Reset Host Free Queue Starvation Count */
    Cppi4PushRXQ(0,RXQHOST);        /* Reset Host Rx Queue */
    Cppi4PushRXQ(0,RXQHOSTTD);      /* Reset Host Teardown Queue */ 
    Cppi4PushTXCQ(0,TXCQHOST);      /* Reset Host Tx Completion Queue */

    Cppi4PushEMAC0TXQ(0,0);         /* Reset EMAC0 Tx Queue Pri 0 */
    Cppi4PushEMAC0TXQ(0,1);         /* Reset EMAC0 Tx Queue Pri 1 */

    /*--- CPGMAC_F->RX_MAX_LEN.Reg = 1522; ---*/   /*--- um auch 1522 bytes lange VLAN-Packete zu empfangen ---*/

    for(i = 0; i < CPMAC_INIT_RX_BUFFER + CPMAC_INIT_TX_BUFFER; i++) {
        buffer[i].next = free_Queue;
        free_Queue = &buffer[i];
    }
    
    /*------------------------------------------------------------------------------------------*\
     * Push RX buffer descriptor/buffer onto Rx Free Queue
    \*------------------------------------------------------------------------------------------*/
    for(i = 0; i < CPMAC_INIT_RX_BUFFER; i++) {
        queue_Rx_Buffer(&BufferDescriptor[i]);
    }

    /*------------------------------------------------------------------------------------------*\
     * Put TX descriptors into a free pool for later use by TX
    \*------------------------------------------------------------------------------------------*/
    bdTxFreeList = 0;
    for(i = CPMAC_INIT_RX_BUFFER; i < CPMAC_INIT_RX_BUFFER + CPMAC_INIT_TX_BUFFER; i++) {

        /* Set these packets to go to the TX completion queue on TX */
        BufferDescriptor[i].DescInfo      = CPPI41_HM_DESCINFO_DTYPE_HOST;
        BufferDescriptor[i].SrcDstTag     = 0;
        BufferDescriptor[i].PktInfo = (CPPI4_PKTTYPE_ETHERNET<<CPPI41_HM_PKTINFO_PKTTYPE_SHIFT) |
                                       CPPI41_HM_PKTINFO_RETPOLICY_SPLIT | QM_TXCQ(TXCQHOST);
        BufferDescriptor[i].NextDescPtr   = 0;
        BufferDescriptor[i].BufPtr        = 0;
        BufferDescriptor[i].BufLength     = 0;

        BufferDescriptor[i].pNextPriv = bdTxFreeList;
        bdTxFreeList = &BufferDescriptor[i];
    }

    // Init Tx and Rx DMA
    CDMA_TEARDOWN_DESCQ = 0;

    channel = CDMA_CH_EMAC0;
    CDMA_CH_HOSTPKTCFGA(channel)  = (QM_RXFQ(RXFQHOST)<<16) | QM_RXFQ(RXFQHOST);
    CDMA_CH_HOSTPKTCFGB(channel)  = (QM_RXFQ(RXFQHOST)<<16) | QM_RXFQ(RXFQHOST);
    CDMA_CH_EMBEDPKTCFGA(channel) = 0;
    CDMA_CH_EMBEDPKTCFGB(channel) = 0;
    CDMA_CH_MONOPKTCFG(channel)   = 0;
    CDMA_CH_TXGLBLCFG(channel)    = (1<<31)| QM_RXQ(RXQHOSTTD);
    CDMA_CH_RXGLBLCFG(channel)    = (1<<31)|(1<<14)|QM_RXQ(RXQHOST);

    CDMASCHEDULER      = 0x80000001;
    CDMASCHEDULETTABLE = 0x00008808;

    // Init MAC
#if defined(CONFIG_SWITCH_8316) ||defined(CONFIG_SWITCH_8216)
    CPGMAC_F->MAC_CONTROL.Bits.gig = 1;
    CPGMAC_F->MAC_CONTROL.Bits.gig_force = 1;
#endif

    CPGMAC_F->MAC_CONTROL.Bits.gmii_en = 1;
    CPGMAC_F->MAC_CONTROL.Bits.fullduplex = 1;
    /*--- CPGMAC_F->MAC_INT_MASKSET |= (1<<1);            //Enable Adaptercheck Ints ---*/

    CPGMAC_F->RX_MBP_ENABLE.Reg = MBP_BROAD_EN;     /*--- RX_BROAD_CH wird auf Channel 0 gesetzt ---*/
    CPGMAC_F->RX_MBP_ENABLE.Bits.rx_caf_en = 1;     /*--- erstmal zum Test ---*/

	return CPMAC_SUCCESS;
}

/*------------------------------------------------------------------------------------------*\
 * beim Demoboard muss manuell auf 1000MBit und 100MBit umgestellt werden
\*------------------------------------------------------------------------------------------*/
#if 0
#if !defined(CONFIG_SWITCH_8316)
#define LINK_1000       (1<<6)
#define LINK_100        (1<<13)
#define LINK_10          0
void cpmac_link_timer(void) {
    
    struct cpgmac_f_regs     *CPGMAC_F   = (struct cpgmac_f_regs *)(AVALANCHE_LOW_CPMAC_BASE);
    unsigned short tmp = mdio_read(1, 0);
    
    switch (tmp & ((1<<13)|(1<<6))) {
        case LINK_1000:    
            if (!CPGMAC_F->MAC_CONTROL.Bits.gig) {
                DebugPrintf("set GBit\n");
                CPGMAC_F->MAC_CONTROL.Bits.gig = 1;
                CPGMAC_F->MAC_CONTROL.Bits.gig_force = 1;
            }
            break;
        case LINK_100:
        case LINK_10:
            if (CPGMAC_F->MAC_CONTROL.Bits.gig) {
                DebugPrintf("set 10/100MBit\n");
                CPGMAC_F->MAC_CONTROL.Bits.gig = 0;
                CPGMAC_F->MAC_CONTROL.Bits.gig_force = 0;
            }
            break;
    }

    return;
}
#endif /*--- #if !defined(CONFIG_SWITCH_8316) ---*/
#endif

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
/*--- #define ETH_DEBUG ---*/
int cpmac_action(Item **pbuffer, unsigned int control) {

    unsigned int phys_bd;
    int len = 0;
    CPPI41_HMPD *bd;
    unsigned char *pDescBuf;

    if (control == CONTROL_RX) {    /*--- empfangen ---*/

        /*--- solange Warten bis ein Packet ankommt ---*/
        do {
            phys_bd=(unsigned int)Cppi4PopRXQ(RXQHOST);
        } while (phys_bd == 0);
        /*--- while ((phys_bd=(unsigned int)Cppi4PopRXQ(RXQHOST)) == 0); ---*/

        pDescBuf = (unsigned char *) (phys_bd & ~0x1f);
        bd = (CPPI41_HMPD *)pDescBuf;
#ifdef ETH_DEBUG
                DebugPrintf ("%s: Got BD %#x\n", __FUNCTION__, pDescBuf);
#endif
        dcache_i((void *)bd->DataPtr, len /*SIZE_PKTBUFFER*/ /*!@0*/);
        len = bd->DataLength;
            
#ifdef ETH_DEBUG
        DebugPrintf ("Rx Pkt len = %d\n", len);
        DebugPrintf ("PKT: ");
        {
            int i;
            volatile char* packet = (volatile char *)(bd->DataPtr);
            for (i = 0; (i < len && i < 32); i++)
                DebugPrintf ("%x", *(packet++));
        }
        DebugPrintf ("\n");
#endif
        *pbuffer = (Item *)bd->hPkt;
        queue_Rx_Buffer(bd);
        (*pbuffer)->pData = (*pbuffer)->Data;

    } else {                        /*--- senden ---*/

        bd = bdTxFreeList;
        bdTxFreeList = bd->pNextPriv;
                
        bd->DescInfo      = CPPI41_HM_DESCINFO_DTYPE_HOST | (*pbuffer)->Buffer.Dword;
        bd->DataLength    = (*pbuffer)->Buffer.Dword;
        bd->DataPtr       = (UINT32)(*pbuffer)->Data;
        bd->NextDescPtr   = 0;
        bd->hPkt          = (void *)(*pbuffer);
 
        dcache_wbi((void *)(*pbuffer)->Data, (*pbuffer)->Buffer.Dword);
        dcache_wbi((void*)bd,64);
       
        Cppi4PushEMAC0TXQ(bd|HMPD_SZCODE,0);    /* Push pbuffer onto EMAC0 TXQ */

        /*--- SendeQueue löschen ---*/
        while ((phys_bd=(UINT32)Cppi4PopTXCQ(TXCQHOST))==0);

#ifdef ETH_DEBUG
        DebugPrintf("[clear TX Queue]");
#endif
        pDescBuf = (unsigned char *)(phys_bd & ~0x1f);
        bd = (CPPI41_HMPD *)pDescBuf;

        *pbuffer = (Item *)bd->hPkt;
#ifdef ETH_DEBUG
        DebugPrintf("pbuffer %d\n", pbuffer->index);
#endif

        bd->pNextPriv = bdTxFreeList;
        bdTxFreeList = bd;

        (*pbuffer)->next = free_Queue;
        free_Queue = *pbuffer;

    }

    return SUCCESS;
}

