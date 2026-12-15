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

#ifndef NDEBUG
#define DEBUG_CPMAC
#define DBG_CPMAC(args...)      /*--- DebugPrintf(args) ---*/
#else
#define DBG_CPMAC(args...)      /*--- DebugPrintf(args) ---*/
#endif

extern eth_HwAddress sed_ethMacAddr;
extern eth_HwAddress sed_ethBcastAddr;

/*--- ein paar Register- Definitionen ---*/
extern union _hw_non_reset  * const RESET;
extern struct gpio_regs     * const GPIO;

struct mdio_regs         *MDIO       = (struct mdio_regs *)&(MDIO_R_VER);
struct ur8_nwss_register *UR8_NWSS   = (struct ur8_nwss_register *)&(*(volatile unsigned int *)(UR8_NWSS_BASE));
struct ur8_queue_manager *UR8_QUEUE  = (struct ur8_queue_manager *)&(*(volatile unsigned int *)(UR8_NWSS_BASE+UR8_NWSS_QUEUE_OFF));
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

    CPGMAC_F = (struct cpgmac_f_regs *)(UR8_NWSS_BASE + UR8_NWSS_MAC_OFF + offset);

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

    MDIO->user[0].physel.Bits.phyadr_mon = phy;                            /*--- PHY 1 auswählen ---*/
    MDIO->user[0].access.Reg = (MDIO_USER_ACCESS_GO + 
                                MDIO_USER_ACCESS_WRITE +
                                MDIO_USER_ACCESS_REGADDR(address & 0x1F ) +
                                MDIO_USER_ACCESS_PHYADDR(address >> 5) +
                                value);
    MDIO->userintraw = 1;
    while(!MDIO->userintraw)
        ;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned short mdio_read(unsigned int phy, unsigned int address) {

    MDIO->user[0].physel.Bits.phyadr_mon = phy;                            /*--- PHY 1 auswählen ---*/
    MDIO->user[0].access.Reg = (MDIO_USER_ACCESS_GO + 
                                MDIO_USER_ACCESS_REGADDR(address & 0x1F ) +
                                MDIO_USER_ACCESS_PHYADDR(address >> 5));

    MDIO->userintraw = 1;
    while(!MDIO->userintraw)
        ;
    
    return MDIO->user[0].access.Bits.data;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int ath_mdio_read(unsigned short address) {

    unsigned int tmp, reg_addr, phy_addr;

    reg_addr = (address & 0xfffffffc) >> 1;
    phy_addr = ((0x10 | ((reg_addr >> 5) & 0x7))<<5);
    mdio_write(1, (0x18<<5), (reg_addr >> 8) & 0x1ff);
    tmp = mdio_read(1, phy_addr + (reg_addr & 0x1F));
    reg_addr++;
    return (tmp | (mdio_read(1, phy_addr + (reg_addr & 0x1F)) << 16));
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void ath_mdio_write(unsigned short address, unsigned int value) {

    unsigned int reg_addr, phy_addr;

    reg_addr = (address & 0xfffffffc) >> 1;
    phy_addr = ((0x10 | ((reg_addr >> 5) & 0x7))<<5);
    reg_addr++;
    mdio_write(1, (0x18<<5), (reg_addr >> 8) & 0x1ff);
    mdio_write(1, phy_addr + (reg_addr & 0x1F), (value >> 16) & 0xffff);
    reg_addr--;
    mdio_write(1, phy_addr + (reg_addr & 0x1F), value & 0xffff);

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if defined(DEBUG_CPMAC)
enum ath_display_regs { ATH_PORT_CONTROL, ATH_CONTROL, ATH_MDIO };
void display_ath_regs(enum ath_display_regs control) {

    int regs[] = {0, 0x08, 0x10, 0x14, 0x20, 0x24, 0x28, 0x2c, 0x30, 0x40, 0x44, 0x50, 0x54, 0x58, 0x5C, 0x60, 0x64, 0x68, 0x6C, 0x70, 0x78, 0x80, 0x94, 0x98, -1}; 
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
#endif

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static inline void init_atheros(int id) {

    int port, tmp;
#if defined(DEBUG_CPMAC)
    display_ath_regs(ATH_CONTROL);    /*--- Control Register ---*/
    display_ath_regs(ATH_PORT_CONTROL);    /*--- PORT-Control Register ---*/
    display_ath_regs(ATH_MDIO);    /*--- PORT-Control Register ---*/
#endif

    for (port=0;port<5;port++) {
        mdio_write(port, ATHR_AUTONEG_ADVERT, ATHR_ADVERTISE_ALL);
        mdio_write(port, ATHR_PHY_CONTROL, ATHR_CTRL_SOFTWARE_RESET + ATHR_CTRL_AUTONEGOTIATION_ENABLE);
    }

    delay(2000);

    tmp = ath_mdio_read(0);
    ath_mdio_write(0x0, (1<<24)+tmp);

    for (port = 0x200; port < 0x600; port+=0x100) {
        ath_mdio_write(port, ATH_PORT_STATUS_LINKEN);
    }

    ath_mdio_write(0x38, 0xc000050e);
    ath_mdio_write(0x104, 0x6004);

    if (id == ID_AR8316) {
        /*--- MAC0_MAC_MODE -> 1 - MAC0_GMII_EN -> 1 - MAC0_RGMII_EN -> 0 - MAC5_MAC_MODE	-> 1 - PHY_PLL_ON -> 1 ---*/
        ath_mdio_write(0x08, 0x010E5B71);

        ath_mdio_write(0x78, (0xF<<4));

        tmp = ath_mdio_read(0x108);
        tmp |= ((1<<24)|(1<<2));
        ath_mdio_write(0x108, tmp);

        ath_mdio_write(0x100, 0x7d);
        ath_mdio_write(0x2C, 0x3F003F);     /*--- unknown UNIcast werden auch zum CPU-Port geleitet ---*/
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

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static inline void init_adm(void) {
#   if defined(SWITCH_SPLIT_PORTS)
    unsigned int port;

    /* Verbinde PHYs nur mit der CPU, nicht untereinander */
    /* Das behebt Probleme mit ATA-Konfigurationen beim Booten */
    for(port = 0; port < 4; port++) {
        mdio_write(0, 0x03 | (0x20 * port), 0x0420 | (1 << port));
    }
#   endif /*--- #if defined(SWITCH_SPLIT_PORTS) ---*/

    mdio_write(0, 0xa1, 0x4);   /*--- Port 5 Basic Control Register, Force Link Up ---*/
    mdio_write(0, 0xf5, 0x777); /*--- MII Port Control Register set Ports to 100MBit, Full Duplex, Flow control ---*/
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void hw_setup(void) {

    unsigned int    i, id;

    if (feature_low & FEATURE_CPMAC_B) {
        DBG_CPMAC("use CPMAC_B\n");
        Cpmac_Init_Functions(UR8_MAC2_OFF);
        /*--- MII- Interface II initialisieren, die GPIOs müssen entsprechend gesetzt werden ---*/
    } else {
        DBG_CPMAC("use CPMAC_A\n");
        Cpmac_Init_Functions(UR8_MAC1_OFF);
    }

    /*--- mdio- enable ---*/
    MDIO->control.Bits.enable = 1;
    delay(500000);

    id = ath_mdio_read(0) & 0xFFFF;
    if ((id == ID_AR8216) || (id == ID_AR8316)) {
        DBG_CPMAC("init_atheros 0x%x\n", id);
        init_atheros(id);
    } else {
        DBG_CPMAC("init_adm\n");
        init_adm();
    }
         
    /*--- set receive-address ---*/ 
    CPGMAC_F->MAC_ADDR_HIGH.Reg = (sed_ethMacAddr[3] << 24) | (sed_ethMacAddr[2] << 16) |
                                  (sed_ethMacAddr[1] << 8)  | (sed_ethMacAddr[0]);

    CPGMAC_F->MAC_HASH1 = 0;
    CPGMAC_F->MAC_HASH2 = 0;
    
    /*--- Set source MAC address - REQUIRED ---*/
    for (i=0;i<32;i++) {
        CPGMAC_F->MAC_INDEX = i;
        if (i<8)                        /*--- zur Sicherheit setzen wir die MAC für alle Channels ---*/
            CPGMAC_F->MAC_ADDR_LOW.Reg = ((sed_ethMacAddr[5] << 8) | sed_ethMacAddr[4]);
        CPGMAC_F->MAC_SRC_ADDR_HIGH.Reg = (sed_ethMacAddr[3] << 24) | (sed_ethMacAddr[2] << 16) |
                                          (sed_ethMacAddr[1] << 8)  | (sed_ethMacAddr[0]);
        CPGMAC_F->MAC_SRC_ADDR_LOW.Reg  = ((sed_ethMacAddr[4]) |  sed_ethMacAddr[5] << 8);
    }

}

/*------------------------------------------------------------------------------------------*\
 * init CPGMAC_F functions
\*------------------------------------------------------------------------------------------*/
unsigned int Cpmac_Init (void) {

    /*--- zuerst die beiden Queues initialisieren ---*/
    CPMAC_Rx_Queue.head = CPMAC_Rx_Queue.tail = NULL;
    CPMAC_Rx_Queue.size = 0;
#ifdef DEBUG_CPMAC
    /*--- CPMAC_Rx_Queue.name = "CPMAC_Rx_Queue"; ---*/
#endif

    hw_setup();

    CPGMAC_F->RX_MAX_LEN.Reg = 1522;   /*--- um auch 1522 bytes lange VLAN-Packete zu empfangen ---*/

    /*--- init Tx Channel ohne Interrupts ---*/
    UR8_NWSS->Channel_Cfg[16].tx_A.Register = 0;             /*--- descriptor_copy_bytecount ---*/
#if 1   /*--- kurze Version ---*/
    UR8_NWSS->Channel_Cfg[16].tx_B.Register = (1<<31) | (7<<8);
#else   /*--- lange Version ---*/
    UR8_NWSS->Channel_Cfg[16].tx_B.Bits.packet_type = 7;     /*--- Ethernet- Packets ---*/
    UR8_NWSS->Channel_Cfg[16].tx_B.Bits.cq_index = 0;        /*--- completion-Queue-index ---*/
    UR8_NWSS->Channel_Cfg[16].tx_B.Bits.enable = 1;          
#endif

    /*--- init Rx Channel ---*/
    UR8_NWSS->Channel_Cfg[16].rx_A.Register = 0;           /*--- free-buffer-Queue-index ---*/
#if 1   /*--- kurze Version ---*/
    UR8_NWSS->Channel_Cfg[16].rx_B.Register = (1<<31) | (1<<24) | 0xE00;
#else   /*--- lange Version ---*/
    UR8_NWSS->Channel_Cfg[16].rx_B.Bits.error_handling = 1; 
    UR8_NWSS->Channel_Cfg[16].rx_B.Bits.rq_index = 0xE00;        /*--- receive-Queue-index ---*/
    UR8_NWSS->Channel_Cfg[16].rx_B.Bits.sop_offset = 0;        /*--- buffer offset ---*/
    UR8_NWSS->Channel_Cfg[16].rx_B.Bits.enable = 1;          
#endif
    
    /*--- init Rx- Bufferqueue ---*/
    cpmac_Poll();           /*--- ein Aufruf von cpmac_Poll() initialisiert die Sende- Queue ---*/

 	/*--- Initialize the other registers as required - MII EN should be done at the end. ---*/
    CPGMAC_F->RX_UNICAST_CLEAR.Reg = 0xFF;                  /*--- disable all UNICAST_RX Channels ---*/
    CPGMAC_F->RX_UNICAST_SET.Reg = 1;                       /*--- initialize `only' ch 0 ---*/

    /*--- enable broadcast ---*/
    CPGMAC_F->RX_MBP_ENABLE.Reg = MBP_BROAD_EN | MBP_RX_MULT_EN;    /*--- RX_BROAD_CH wird auf Channel 0 gesetzt ---*/
    /*--- CPGMAC_F->MAC_CONTROL.Bits.loopback = 1; ---*/
    /*--- CPGMAC_F->MAC_CONTROL.Bits.fullduplex = 1; ---*/
    /*--- CPGMAC_F->MAC_CONTROL.Bits.gmii_en = 1; ---*/
    CPGMAC_F->MAC_CONTROL.Reg |= MAC_CTRL_DPLXM | MAC_CTRL_MII/* + MAC_RX_FLOW_EN + MAC_TX_FLOW_EN */;

	DBG_CPMAC("[Cpmac_Init] max. Packetsize %d Bytes\n", CPGMAC_F->RX_MAX_LEN.Reg);

	return CPMAC_SUCCESS;
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int queue_Packet(unsigned int *queue, Item *descriptor) {

    descriptor->Packet.Bits.packet_type = PACKET_TYPE_ETHERNET;
    descriptor->Tags.Dword = 0;

    if (queue == (unsigned int *)&UR8_QUEUE->free_db_queue[0]) 
        descriptor->Buffer.Bits.length = BUFFER_DATA_SIZE;

    descriptor->pData = (unsigned char *)PHYS(descriptor->Data);
    descriptor->next = NULL;
    descriptor->next_descr = NULL;

    FlushDCache();

    *queue = PHYS(descriptor);

    return CPMAC_SUCCESS;
}

/*------------------------------------------------------------------------------------------*\
 * descriptor->pData muss auf CACHED gesetzt werden
\*------------------------------------------------------------------------------------------*/
int clear_Queue(unsigned int *queue) {

    Item    *descriptor, *tmp;
    int     dequeued = 0;

    descriptor = (Item *)(*queue);
    while (descriptor) {
        dequeued++;
        descriptor = (Item *)UNCACHED(descriptor);
        descriptor->pData = (unsigned char *)CACHED(descriptor->Data);
        tmp = descriptor->next;
        if (queue == (unsigned int *)&UR8_QUEUE->rx_queue[0].prio[0]) {
            DBG_CPMAC("[clear_Queue] set dest_queue to ip\n");
            descriptor->dest_Queue = &ip_Queue;
        }
        DBG_CPMAC("[cpmac_Clear] %s descriptor %d ", (queue == (unsigned int *)&UR8_QUEUE->rx_queue[0]) ? "Rx" : "Tx", descriptor->index);
        Enqueue_Buffer(descriptor->dest_Queue, descriptor);
        descriptor = (Item *)tmp;
    }
    return dequeued;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void cpmac_link_timer(void) {
    return;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int cpmac_Poll(void) {

    Item    *buffer;

    /*--- die rx_queue leeren (List-Queue) ---*/
    CPMAC_Rx_Queue.size -= clear_Queue((unsigned int *)&(UR8_QUEUE->rx_queue[0].prio[0]));

    /*--- empfangen und die rx-free-queue füllen (Single_queue) ---*/ 
    while (CPMAC_Rx_Queue.size < CPMAC_INIT_BUFFER) {
        buffer = Dequeue_Buffer(&free_Queue);
        if (buffer) {
            CPMAC_Rx_Queue.size++;
            queue_Packet((unsigned int *)&UR8_QUEUE->free_db_queue[0].pointer, buffer);
        }
    }

    /*--- zuerst die tx_comletion_queue leeren (List_queue) ---*/
    clear_Queue((unsigned int *)&(UR8_QUEUE->tx_completion_queue[0]));

    /*--- senden (Single_queue) ---*/
    while (eth_Tx_Queue.size) {
        buffer = Dequeue_Buffer(&eth_Tx_Queue);
        DBG_CPMAC("[cpmac_tx] buffer %d\n", buffer->index);
        queue_Packet((unsigned int *)&UR8_QUEUE->tx_emac[0], buffer);
    }

    return 0;
}

