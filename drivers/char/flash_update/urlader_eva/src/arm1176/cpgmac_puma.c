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

extern eth_HwAddress sed_ethMacAddr;
extern eth_HwAddress sed_ethBcastAddr;

/*--- ein paar Register- Definitionen ---*/
extern union _hw_non_reset  * const RESET;
extern struct gpio_regs     * const GPIO;

struct mdio_regs         *MDIO       = (struct mdio_regs *)&(*(volatile unsigned int *)AVALANCHE_MDIO_BASE);
struct cpgmac_f_regs     *CPGMAC_F   = NULL;

Queue           CPMAC_Rx_Queue;
extern Queue    free_Queue;
extern Queue    ip_Queue;
extern Queue    eth_Tx_Queue;

extern struct _urlader_config_ *urlader_config;
extern unsigned int feature_low;

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
inline void Cpmac_Init_Functions(unsigned int offset) {

    CPGMAC_F = (struct cpgmac_f_regs *)(offset);

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned short Cpmac_Rnd(void) { 

    if (CPGMAC_F)
        return (CPGMAC_F->BOFF_TEST.Reg >> 16) & 0x3FF;
    DebugPrintf("<CPGMAC_F Functions not initialized!>\n");
    return 2048;

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void mdio_write(unsigned int phy, unsigned int address, unsigned short value) {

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
#if defined(CONFIG_SWITCH_8216) || defined(CONFIG_SWITCH_8316)
unsigned int ath_mdio_read(unsigned short address) {

    unsigned int tmp, tmp1, reg_addr;

    reg_addr = (address & 0xfffffffc);
    mdio_write(0x18, 0, (reg_addr >> 9) & 0x1ff);
    tmp = mdio_read(0x10 | ((reg_addr >> 6) & 0x7), (reg_addr >> 1) & 0x1F);
    tmp1 = mdio_read(0x10 | ((reg_addr >> 6) & 0x7), ((reg_addr >> 1) & 0x1F) + 1);
    return (tmp | (tmp1 << 16));
}
#endif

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
#endif

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if defined(CONFIG_SWITCH_8216) || defined(CONFIG_SWITCH_8316)
unsigned int shell_mdio_read32(int argc, char *argv[]) {
    unsigned int addr, value;
    if(argc != 2) {
        /*--- DBG_MDIO("mdio-read32 address\n"); ---*/
        return 0;
    }
    myatox( argv[1], &addr);

    value = ath_mdio_read(addr);
    DebugPrintf("mdio32(0x%x): 0x%x\n", addr, value);
    return 0;
}
#endif

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if defined(CONFIG_SWITCH_8216) || defined(CONFIG_SWITCH_8316)
unsigned int shell_mdio_write32(int argc, char *argv[]) {
    unsigned int addr, value;
    if(argc != 3) {
        /*--- DBG_MDIO("mdio-write32 address value\n"); ---*/
        return 0;
    }
    myatox( argv[1], &addr);
    myatox( argv[2], &value);

    ath_mdio_write(addr, value);
    return 0;
}
#endif

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int shell_mdio_write(int argc, char *argv[]) {
    unsigned int phy, addr, value;
    if(argc != 4) {
        DebugPrintf("mdio-write phy addr value\n");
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
    unsigned int phy, addr, value;
    if(argc != 3) {
        DebugPrintf("mdio-read phy addr\n");
        return 0;
    }
    myatox( argv[1], &phy);
    myatox( argv[2], &addr);

    value = mdio_read(phy, addr);
    DebugPrintf("mdio(0x%x, 0x%x): 0x%x\n", phy, addr, value);
    return 0;
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if defined(CONFIG_SWITCH_8216) || defined(CONFIG_SWITCH_8316)
static inline void init_atheros(int id) {

    int port; 
    unsigned int tmp;

    for (port=0;port<5;port++) {
        mdio_write(port, ATHR_PHY_CONTROL, ATHR_CTRL_SOFTWARE_RESET + ATHR_CTRL_AUTONEGOTIATION_ENABLE);
        mdio_write(port, ATHR_AUTONEG_ADVERT, ATHR_ADVERTISE_ALL);
    }

    delay(2000);

    tmp = ath_mdio_read(ATHR_PHY_CONTROL);
    ath_mdio_write(ATHR_PHY_CONTROL, tmp | (1<<24));

    for (port = 0x200; port < 0x600; port+=0x100) {
        ath_mdio_write(port, ATH_PORT_STATUS_LINKEN);
        tmp = ath_mdio_read(port + AR8x16_PORT_VLAN_OFFSET);
        tmp &= ~ATH_PORT_VLAN_VID_MEM_MASK;
        tmp |= ATH_PORT_VLAN_VID_MEM_VALUE((1 << 0)); /* Port 0 = CPU port */
        /*--- DebugPrintf("set Port 0x%x = 0x%x\n", port + AR8216_PORT_VLAN_OFFSET, tmp); ---*/
        ath_mdio_write(port + AR8x16_PORT_VLAN_OFFSET, tmp);
    }

    ath_mdio_write(0x38, 0xc000050e);
    ath_mdio_write(0x104, 0x6004);

    if (id == ID_AR8316) {
        ath_mdio_write(0x78, (0xF<<4));

        tmp = ath_mdio_read(0x108);
        tmp |= ((1<<24)|(1<<2));
        ath_mdio_write(0x108, tmp);

        ath_mdio_write(0x100, 0x7E);
        ath_mdio_write(0x2C, 0x3F003F);     /*--- unknown UNIcast werden auch zum CPU-Port geleitet ---*/

        /*--- MAC0_MAC_MODE -> 1 - MAC0_GMII_EN -> 1 - MAC0_RGMII_EN -> 0 - MAC5_MAC_MODE	-> 1 - PHY_PLL_ON -> 1 ---*/
        ath_mdio_write(0x08, 0x010E5B71);
    }

}
#endif /*--- #if defined(CONFIG_SWITCH_8316) ---*/

/*------------------------------------------------------------------------------------------*\
 * Performs output voltage amplitude adjustments as per ET1011C errata. 
 * Note : Expects PHY to be in FOUND state
\*------------------------------------------------------------------------------------------*/
#if !defined(CONFIG_SWITCH_8316)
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

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void cpmac_print_error_count(void) {

    DebugPrintf("CPMAC-Errors\n");

    DebugPrintf("RX_GOODFRAMES %d\n", CPGMAC_F->STATISTIC.RX_GOODFRAMES);
    DebugPrintf("RX_BROADCAST %d\n", CPGMAC_F->STATISTIC.RX_BROADCAST);
    DebugPrintf("RX_ERR_CRC %d\n", CPGMAC_F->STATISTIC.RX_ERR_CRC);
    DebugPrintf("RX_ERR_ALIGNC %d\n", CPGMAC_F->STATISTIC.RX_ERR_ALIGNC);
    DebugPrintf("RX_OVERSIZED %d\n", CPGMAC_F->STATISTIC.RX_OVERSIZED);
    DebugPrintf("RX_JABBER %d\n", CPGMAC_F->STATISTIC.RX_JABBER);
    DebugPrintf("RX_UNDERSIZED %d\n", CPGMAC_F->STATISTIC.RX_UNDERSIZED);
    DebugPrintf("RX_FRAGMENTS %d\n", CPGMAC_F->STATISTIC.RX_FRAGMENTS);
    DebugPrintf("RX_OCTETS %d\n", CPGMAC_F->STATISTIC.RX_OCTETS);
    DebugPrintf("RX_SOF_OVRUN %d\n", CPGMAC_F->STATISTIC.RX_SOF_OVRUN);

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void hw_setup(void) {


    if (feature_low & FEATURE_CPMAC_B) {
        DBG_CPMAC("use CPMAC_B\n");
        Cpmac_Init_Functions(AVALANCHE_HIGH_CPMAC_BASE);
        /*--- MII- Interface II initialisieren, die GPIOs müssen entsprechend gesetzt werden ---*/
    } else {
        DBG_CPMAC("use CPMAC_A\n");
        Cpmac_Init_Functions(AVALANCHE_LOW_CPMAC_BASE);
    }

    /*--- mdio- enable ---*/
    MDIO->control.Bits.clk_div = GetSystem_Clock()/MHZ(1);
    MDIO->control.Bits.enable = 1;
    delay(500000);

#if defined(CONFIG_SWITCH_8316)
    {
        unsigned int    id;
        DBG_CPMAC("init Switch\n");
        id = ath_mdio_read(0);
        id &= 0xFFFF;
        DBG_CPMAC("id %d\n", id);
        if ((id == ID_AR8216) || (id == ID_AR8316)) {
            DBG_CPMAC("init_atheros 0x%x\n", id);
            init_atheros(id);
        } else {
            DebugPrintf("<unknown Switch> 0x%x\n", id);
        }
    }
#else
#if 0
    if (0x282 != mdio_read(1, 2)) {    /*--- read VersionRegister ---*/
        DebugPrintf("<unknown PHY-Version>\n");
        return;
    }
#else
    unsigned int    aneg;
    unsigned int count = 1000;
    while ((mdio_read(0, 2) == 0xFFFF) && count--) ;

    if ((PHY_11G_ID1 == mdio_read(0, 2) && count)) {
        Enqueue_Timer(0 , TIMER_NO_LINK, timer_getvalue() + AUTO_MDIX_WAIT);
        aneg = mdio_read(0, 4);     /*--- read Auto-Negotiation Advertisement Register ---*/
        if (0x1E1 != aneg) {    /*--- sollte Reset-Wert sein ---*/
            /*DebugPrintf("<reset value autonegotiation adr: 4> 0x%x\n", aneg);*/
            mdio_write(0, 4, 0x1E1);
        }
    } else {
        DebugPrintf("<no/unknown PHY-Version>\n");
    }
#endif

    /*--- _fixup_et1011c_phy(1); ---*/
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

/*------------------------------------------------------------------------------------------*\
 * bufferdescriptor & buffer zusammensetzen und in die RX-Queue setzen
\*------------------------------------------------------------------------------------------*/
unsigned int queue_Rx_Buffer(CPPI41_HMPD *bd) {

    Item *buffer;

    /* Set these packets to go back to the RX free queue on TX */
    buffer = Dequeue_Buffer(&free_Queue);
    if (!buffer) {
        return 1;
    }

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

    unsigned int i, channel;

    /*--- zuerst die beiden Queues initialisieren ---*/
    CPMAC_Rx_Queue.head = CPMAC_Rx_Queue.tail = NULL;
    CPMAC_Rx_Queue.size = 0;
#ifdef DEBUG_CPMAC
    /*--- CPMAC_Rx_Queue.name = "CPMAC_Rx_Queue"; ---*/
#endif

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
    CPGMAC_F->MAC_CONTROL.Bits.gig = 1;
    CPGMAC_F->MAC_CONTROL.Bits.gig_force = 1;

    CPGMAC_F->MAC_CONTROL.Bits.gmii_en = 1;
    CPGMAC_F->MAC_CONTROL.Bits.fullduplex = 1;
    /*--- CPGMAC_F->MAC_INT_MASKSET |= (1<<1);            //Enable Adaptercheck Ints ---*/

    CPGMAC_F->RX_MBP_ENABLE.Reg = MBP_BROAD_EN;     /*--- RX_BROAD_CH wird auf Channel 0 gesetzt ---*/
    CPGMAC_F->RX_MBP_ENABLE.Bits.rx_caf_en = 1;     /*--- erstmal zum Test ---*/

	DBG_CPMAC("[Cpmac_Init] max. Packetsize %d Bytes\n", CPGMAC_F->RX_MAX_LEN.Reg);

	return CPMAC_SUCCESS;
}


/*------------------------------------------------------------------------------------------*\
 * init CPGMAC_F functions
\*------------------------------------------------------------------------------------------*/
void Cpmac_Shutdown (void) {

    /*--- Reset the queues we'll be using ---*/
    Cppi4PushRXFQ(0,RXFQHOST);      /* Reset Host Rx Free Queue */
    QM_RXFQ_STARVECNT(RXFQHOST);    /* Reset Host Free Queue Starvation Count */
    Cppi4PushRXQ(0,RXQHOST);        /* Reset Host Rx Queue */
    Cppi4PushRXQ(0,RXQHOSTTD);      /* Reset Host Teardown Queue */ 
    Cppi4PushTXCQ(0,TXCQHOST);      /* Reset Host Tx Completion Queue */

    Cppi4PushEMAC0TXQ(0,0);         /* Reset EMAC0 Tx Queue Pri 0 */
    Cppi4PushEMAC0TXQ(0,1);         /* Reset EMAC0 Tx Queue Pri 1 */

}

/*------------------------------------------------------------------------------------------*\
 * beim Demoboard muss manuell auf 1000MBit und 100MBit umgestellt werden
\*------------------------------------------------------------------------------------------*/
void cpmac_link_timer(void) {
    
#if !defined(CONFIG_SWITCH_8316)
    unsigned short status = mdio_read(0, 0x18);
    
    switch (status & 0x3) {
        case 0:    
        case 1:
            if (CPGMAC_F->MAC_CONTROL.Bits.gig) {
                /*--- DebugPrintf("set 10/100MBit\n"); ---*/
                CPGMAC_F->MAC_CONTROL.Bits.gig = 0;
                CPGMAC_F->MAC_CONTROL.Bits.gig_force = 0;
            }
            break;
        case 2:
            if (!CPGMAC_F->MAC_CONTROL.Bits.gig) {
                /*--- DebugPrintf("set GBit\n"); ---*/
                CPGMAC_F->MAC_CONTROL.Bits.gig = 1;
                CPGMAC_F->MAC_CONTROL.Bits.gig_force = 1;
            }
            break;
    }
#endif /*--- #if !defined(CONFIG_SWITCH_8316) ---*/

    return;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
/*--- #define ETH_DEBUG ---*/
int cpmac_Poll(void) {

    unsigned int phys_bd, count = 0;
    int len = 0;
    CPPI41_HMPD *bd;
    unsigned char *pDescBuf;
    Item *buffer;

    /*--- SendeQueue löschen ---*/
    while ((phys_bd=(UINT32)Cppi4PopTXCQ(TXCQHOST))!=0) {
#ifdef ETH_DEBUG
        DebugPrintf("[clear TX Queue]");
#endif
        pDescBuf = (unsigned char *) (phys_bd&~0x1f);
        bd = (CPPI41_HMPD *)pDescBuf;

        buffer = (Item *)bd->hPkt;
#ifdef ETH_DEBUG
        DebugPrintf("buffer %d\n", buffer->index);
#endif

        bd->pNextPriv = bdTxFreeList;
        bdTxFreeList = bd;

        Enqueue_Buffer(buffer->dest_Queue, buffer);
    }

    /*--- empfangen ---*/
    while (count++ < CPMAC_INIT_RX_BUFFER) {
        if ((phys_bd=(unsigned int)Cppi4PopRXQ(RXQHOST))!=0) {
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
            buffer = (Item *)bd->hPkt;

            queue_Rx_Buffer(bd);

            buffer->pData = buffer->Data;
            buffer->dest_Queue = &ip_Queue;
            Enqueue_Buffer(buffer->dest_Queue, buffer);

        } else {
            break;
        }
    }
 
    /*--- Senden ---*/
    while (eth_Tx_Queue.size) {
        buffer = Dequeue_Buffer(&eth_Tx_Queue);
        DBG_CPMAC("[cpmac_tx] buffer %d\n", buffer->index);

        bd = bdTxFreeList;
        if( bd ) {
            bdTxFreeList = bd->pNextPriv;
        } else {
            DebugPrintf("<no Tx Buffer Descriptors>\n");
            return -1;
        }
                
        bd->DescInfo      = CPPI41_HM_DESCINFO_DTYPE_HOST | buffer->Packet.Dword;
        bd->DataLength    = buffer->Packet.Dword;
        bd->DataPtr       = (UINT32)buffer->Data;
        bd->NextDescPtr   = 0;
        bd->hPkt          = (void *)buffer;
 
        dcache_wbi((void *)&buffer->Data, buffer->Packet.Dword);
        dcache_wbi((void*)bd,64);
       
        Cppi4PushEMAC0TXQ(bd|HMPD_SZCODE,0);    /* Push buffer onto EMAC0 TXQ */
    }

    return 0;
}

