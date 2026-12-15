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

#ifndef NDEBUG
#define DEBUG_CPMAC
#define DBG_CPMAC(args...)      DebugPrintf(args)
#else
#define DBG_CPMAC(args...)
#endif

extern eth_HwAddress sed_ethMacAddr;
extern eth_HwAddress sed_ethBcastAddr;

/*--- ein paar Register- Definitionen ---*/
extern union _hw_non_reset  * const RESET;
extern struct gpio_regs     * const GPIO;

struct mdio_regs  *MDIO     = (struct mdio_regs *)&(MDIO_R_VER);
struct cpmac_regs *CPMAC    = NULL;
#if defined(ARM926)
struct ewrap_regs *EWRAP    = (struct ewrap_regs *)&(EWRAP_R);
#endif

Queue           CPMAC_Rx_Queue;
Queue           CPMAC_Tx_Queue;
extern Queue    free_Queue;
extern Queue    ip_Queue;
extern Queue    eth_Tx_Queue;

extern struct _urlader_config_ *urlader_config;
extern unsigned int feature_low;

void FlushCache(unsigned char *Addr, unsigned int size); 

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
inline void Cpmac_Init_Functions(unsigned int BaseAddress) {

    CPMAC = (struct cpmac_regs *)(BaseAddress);

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned short Cpmac_Rnd(void) { 

    if (CPMAC)
        return (CPMAC->BOFF_TEST.Reg >> 16) & 0x3FF;
    DebugPrintf("<CPMAC Functions not initialized!>\n");
    return 2048;

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void MdioUser0Access(unsigned int value) {

    while (MDIO->user[0].access.Bits.go)
        delay(1);
    MDIO->user[0].access.Reg = value;

}

/*------------------------------------------------------------------------------------------*\
 * This sequence will change the PHY to test mode
\*------------------------------------------------------------------------------------------*/
#define TNETD73XX_EPHY_TRIM_VALUE  0xAC
#define PHY_ADDR        31
#define PHY_REGISTER    20
void WriteEphyTestRegs(void) {

    unsigned int value = MDIO_USER_ACCESS_GO | MDIO_USER_ACCESS_WRITE | (PHY_ADDR << 16) | (PHY_REGISTER << 21); 

    DBG_CPMAC("[WriteEphyTestRegs]\n");
    MDIO->user[0].physel.Bits.phyadr_mon = 31;
    MdioUser0Access(value);
    MdioUser0Access(value | 0x0400);
    MdioUser0Access(value);
    MdioUser0Access(value | 0x0400);
    MdioUser0Access(value | (23 << 21) | 0x8100 | (TNETD73XX_EPHY_TRIM_VALUE & 0xFF));   /*--- PYH-Register=23! nicht 20 ---*/
    MdioUser0Access(value | 0x4400 | (0x16 & 0xFF));
    MdioUser0Access(value);                                             /*--- Back to normal mode ---*/
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if defined(ARM926)
inline void hw_setup(void) {
    unsigned int    clkdiv, i;

    clkdiv = (GetCPU_Clock()/3) / EMAC_MDIO_CLOCK_FREQ - 1;     /*--- EMAC_Clock == pll1-Clock/6 == arm-clock/3 ---*/
    MDIO->control.Reg = ((clkdiv & 0xFF) | MDIO_CONTROL_ENABLE | MDIO_CONTROL_FAULT);  

    DBG_CPMAC("use CPMAC_A\n");
    Cpmac_Init_Functions(EMACA_BASE);

    CPMAC->SOFTRESET = 1;   /*--- Explicitly reset and bring it out of reset ---*/
    while (CPMAC->SOFTRESET != 0);
    EWRAP->EWCTL = 0;
    for (i=0; i < 5; i++) {
        clkdiv = EWRAP->EWCTL;
    }

    /*--- Set MAC Addresses & Init multicast Hash to 0 (disable any multicast receive) ---*/
    /*--- Using channel 0 only - other channels are disabled ---*/
    CPMAC->MAC_INDEX = 0;
    CPMAC->MAC_ADDR_HIGH =  (sed_ethMacAddr[3] << 24) | (sed_ethMacAddr[2] << 16) |
                            (sed_ethMacAddr[1] << 8)  | (sed_ethMacAddr[0]);
    CPMAC->MAC_ADDR_LOW  = ((sed_ethMacAddr[5] << 8)  |  sed_ethMacAddr[4]);
    
    CPMAC->MAC_HASH1 = 0;
    CPMAC->MAC_HASH2 = 0;
    
    /*--- Set source MAC address - REQUIRED ---*/
    CPMAC->MAC_SRCADDR_HIGH =  (sed_ethMacAddr[3] << 24) | (sed_ethMacAddr[2] << 16) |
                               (sed_ethMacAddr[1] << 8)  | (sed_ethMacAddr[0]);
    CPMAC->MAC_SRCADDR_LOW  = ((sed_ethMacAddr[4] << 8)  |  sed_ethMacAddr[5]);
}

#elif defined(CONFIG_MIPS_AR7)
inline void hw_setup(void) {
    unsigned int    Cpmac_Reset, i;

    Cpmac_Reset = EMACA_RESET_BIT;
    Cpmac_Init_Functions(EMACA_BASE);
    if (feature_low & FEATURE_CPMAC_B) {
        if (is_OHIO_CHIP()) {       /*--- im OHIO müssen die MII pins nach aussen geschaltet werden ---*/
            DBG_CPMAC("OHIO use CPMAC_A\n");
            RESET->Bits.emac_phy_unreset = 0;
            delay(1000);
            MII_SEL = 1;            /*--- den internen PHY ausschalten ---*/
        } else {
            DBG_CPMAC("use CPMAC_B\n");
            Cpmac_Reset = EMACB_RESET_BIT;
            Cpmac_Init_Functions(EMACB_BASE);
        }
    } else {
        DBG_CPMAC("use CPMAC_A\n");
        /*--- nur beim internen PHY wird AUTO_MDIX verwendet ---*/
        GPIO->gpio_en.Bits.mii_dio = FALSE;
        GPIO->gpio_en.Bits.mii_dclk = FALSE;
        MDIO->control.Bits.enable = TRUE;
        delay(1000);

        WriteEphyTestRegs(); /*--- fix: schlechte Verbindung einiger Boxen (nur interner PHY) ---*/
        if (new_Chip_Rev())
            Enqueue_Timer(0 , TIMER_NO_LINK, timer_getvalue() + AUTO_MDIX_WAIT);
    }

    RESET->Reg &= ~Cpmac_Reset;
    delay(2000);
    RESET->Reg |=  Cpmac_Reset;
    delay(60000);

    if (is_OHIO_CHIP()) {
        /*--- Set the MAC address for ohio ---*/
        CPMAC->MAC_ADDR_HIGH_OHIO = 0;
        CPMAC->MAC_ADDR_MID_OHIO  = (sed_ethMacAddr[0]) | (sed_ethMacAddr[1] << 8) | 
                                    (sed_ethMacAddr[2] << 16) | (sed_ethMacAddr[3] << 24);

        CPMAC->MAC_ADDR_LOW_OHIO  = (1 << 20) | (1 << 19) | (0 << 16) | /*--- nur TI weiss was das bedeuten soll ! ---*/
                                    (sed_ethMacAddr[4]) | (sed_ethMacAddr[5] << 8);
    } else {
        /*--- Set the MAC address for sangam ---*/
        for (i = 0; i < CHANNEL_MAX; i++) {
            CPMAC->MAC_ADDR_LOW[i]  = sed_ethMacAddr[5] + i;
        }
        CPMAC->MAC_ADDR_MID         =  sed_ethMacAddr[4];
        CPMAC->MAC_ADDR_HIGH        = (sed_ethMacAddr[0]) | (sed_ethMacAddr[1] << 8)  | 
                                      (sed_ethMacAddr[2] << 16) | (sed_ethMacAddr[3] << 24);
    }
}
#endif

/*------------------------------------------------------------------------------------------*\
 * init CPMAC functions
\*------------------------------------------------------------------------------------------*/
unsigned int Cpmac_Init (void) {

	unsigned int    i;

    /*--- zuerst die beiden Queues initialisieren ---*/
    CPMAC_Rx_Queue.head = CPMAC_Rx_Queue.tail = NULL;
    CPMAC_Rx_Queue.size = 0;
    CPMAC_Tx_Queue.head = CPMAC_Tx_Queue.tail = NULL;
    CPMAC_Tx_Queue.size = 0;
#ifdef DEBUG_CPMAC
    CPMAC_Rx_Queue.name = "CPMAC_Rx_Queue";
    CPMAC_Tx_Queue.name = "CPMAC_Tx_Queue";
#endif

    hw_setup();

    /*--- Zero all of TX/RX DMA state head descriptor pointer registers. ---*/
	for (i = 0; i < CHANNEL_MAX; i++) {
        CPMAC->TX_DMA_HDP[i] = 0;
        CPMAC->RX_DMA_HDP[i] = 0;
	}
	
    CPMAC->MAC_CONTROL.Reg = MAC_CTRL_DPLXM + MAC_CTRL_MII /* + MAC_RX_FLOW_EN + MAC_TX_FLOW_EN */;
    CPMAC->RX_BUFFER_OFFSET.Reg = NO_BUFFER_OFFSET;

    CPMAC->RX_MAX_LEN.Reg = 1522;   /*--- um auch 1522 bytes lange VLAN-Packete zu empfangen ---*/

    /*--- init Rx- Bufferqueue ---*/
    cpmac_Poll();           /*--- ein Aufruf von cpmac_Poll() initialisiert die Sende- Queue ---*/

    /*--- Enable TX/RX in Control registers. ---*/
    CPMAC->TX_CONTROL.Reg = 1;
    CPMAC->RX_CONTROL.Reg = 1;

    /*--- enable broadcast ---*/
    CPMAC->RX_MBP_ENABLE.Reg = MBP_BROAD_EN;
 	/*--- Initialize the other registers as required - MII EN should be done at the end. ---*/
    CPMAC->RX_UNICAST_CLEAR.Reg = 0xFF;     /*--- disable all UNICAST_RX Channels ---*/
    CPMAC->RX_UNICAST_SET.Reg = 1;          /*--- initialize `only' ch 0 ---*/

	DBG_CPMAC("[Cpmac_Init] max. Packetsize %d Bytes\n", CPMAC->RX_MAX_LEN.Reg);

	return CPMAC_SUCCESS;
}

/*------------------------------------------------------------------------------------------*\
 * queued den Buffer ans Ende der Queue
 * ACHTUNG: es werden die physikalischen Adressen gesetzt
\*------------------------------------------------------------------------------------------*/
void cpmac_Enqueue_Buffer(Queue *queue, Item *buffer, unsigned int control) {

    if (queue == &CPMAC_Rx_Queue) {
        /*--- initialisieren der Paramter und setzen der Buffersize ---*/
        buffer->Buffer.Dword = BUFFER_DATA_SIZE;
        buffer->dest_Queue = &ip_Queue;
    } 

    /*--- initialisieren des Control- Word -> Bits.DataLen wird bei Dequeue zu 0 initialisiert ---*/     
    buffer->Packet.Dword = control + buffer->Packet.Bits.DataLen;            
    buffer->pData = (unsigned char *)PHYS(buffer->Data);
    buffer->next = NULL;

    FlushDCache();

    if (!queue->head) {
        queue->head = (Item *)PHYS(buffer);
    } else {
        queue->tail->next = (Item *)PHYS(buffer);
    }

    /*--- in queue->tail steht nie die phys. Adresse, so kann auf "next" zugegriffen werden ---*/
    queue->tail = buffer;  
    queue->size++;
    return; 
}

/*------------------------------------------------------------------------------------------*\
 * dequeued einen Buffer vom Anfang der Queue
 * ACHTUNG: der DatenPointer wird im CACHED Memory zurückgegeben
\*------------------------------------------------------------------------------------------*/
Item *cpmac_Dequeue_Buffer(Queue *queue) {

    Item *tmp;

    if (queue && queue->head) {
        tmp = (Item *)UNCACHED(queue->head);
        DBG_CPMAC("(cpmac_Dequeue_Buffer) qsize %d 0x%x ",queue->size, tmp);
        queue->head = tmp->next;

        if (!queue->head)
            queue->tail = queue->head;

        tmp->pData = (unsigned char *)CACHED(tmp->Data);
        tmp->next = NULL;
        queue->size--;
        return tmp;
    }
    return NULL;
}

/*------------------------------------------------------------------------------------------*\
 * dequeued alle buffer bei denen ownership nicht gesetzt ist aus der angegebenen Queue
\*------------------------------------------------------------------------------------------*/
unsigned int cpmac_Clear_Queue(Queue *queue) {

    Item *descriptor;
    union PACKET packet;
    union BUFFER buffer;
    
    while (queue->size) {
        FlushDCache();
        /*--- auf control.Dword kann nicht direkt zugegriffen werden, ist phys. Adresse ---*/
        packet = ((Item *)UNCACHED(queue->head))->Packet;
        buffer = ((Item *)UNCACHED(queue->head))->Buffer;

        if (!packet.Bits.ownership) {                      /*--- der Buffer gehört wieder uns ---*/
            descriptor = cpmac_Dequeue_Buffer(queue);
#ifdef DEBUG_CPMAC
            if (queue == &CPMAC_Rx_Queue) { 
                DebugPrintf("(cpmac_Clear_Queue) 0x%x size %d ", packet.Dword, queue->size);
                if (packet.Bits.eoq)
                    DebugPrintf("eoq CPMAC->RX_DMA_HDP[0] 0x%x\n", CPMAC->RX_DMA_HDP[0]);
            }
            /*--- Plausibiliätstest ownership ist nur gültig bei sop ---*/
            if (!packet.Bits.sop && !packet.Bits.eop) {   
                DebugPrintf("<SOP/EOP Error> 0x%x\n", packet.Dword);
                continue;
            }
            if (packet.Bits.DataLen != descriptor->Buffer.Bits.length) {
                DebugPrintf("<Packet size mismatch>\n");
            }
#endif
            DBG_CPMAC("[cpmac_Clear] %s packet %d ", (queue == &CPMAC_Rx_Queue) ? "Rx" : "Tx", descriptor->index);
#ifdef DEBUG_CPMAC
            DBG_CPMAC("to %s\n", descriptor->dest_Queue->name);
#endif
            
            Enqueue_Buffer(descriptor->dest_Queue, descriptor);
            if (packet.Bits.eoq) {     /*--- wir haben den letzten Buffer ausgequeued ---*/
                return CPMAC_SUCCESS;
            }
        } else {
            return CPMAC_IGNORE;        /*--- es ist noch ein Buffer in der Queue ---*/
        }
    }
    return CPMAC_SUCCESS;
}

/*------------------------------------------------------------------------------------------*\
 * testet den Linkstatus bei abgelaufenem Timer -> es werden die nur die Pins umgeschaltet! 
\*------------------------------------------------------------------------------------------*/
static unsigned int nolink = 0;
void cpmac_link_timer(void) {

    if (!(MDIO->link & INTERNAL_PHY)) {                          /*--- testen ob wir einen Link haben ---*/
        if (!nolink) {
            DebugPrintf("\n[cpmac]<no link>\n");
            nolink++;
        }
#if defined(CONFIG_MIPS_AR7)
        GPIO->gpio_out.Bits.auto_mdix = ~GPIO->gpio_out.Bits.auto_mdix;   /*--- die Ethernetleitungen umschalten ---*/
#endif
    } else {
        if (nolink) {
            DebugPrintf("\n[cpmac]<found link>\n");
            nolink--;
        }
    }
    return;
}

/*------------------------------------------------------------------------------------------*\
 * z.Z. wird kein Packet in die Tx_Queue gequeued, solange dort noch ein Packet ist, 
 * da der CPMAC das Packet während des Einqeuens wieder frei geben kann, dann werden die
 * angehangenen Packete nicht mehr gesendet, der DMA muss neu aufgesetzt werden
\*------------------------------------------------------------------------------------------*/
int cpmac_Poll(void) {

    Item *buffer;
    unsigned int eoq;

    while (1) {
        eoq = cpmac_Clear_Queue(&CPMAC_Rx_Queue);
        while (CPMAC_Rx_Queue.size < CPMAC_INIT_BUFFER) {
            /*--- wir hängen neue Buffer ans Ende der Queue ---*/
            buffer = Dequeue_Buffer(&free_Queue);
            DBG_CPMAC("enqueue new Buffer index %d\n", buffer->index);
            if (buffer)
                cpmac_Enqueue_Buffer(&CPMAC_Rx_Queue, buffer, BD_OWNS);
            else
                break;
        }
        /*--- nun den DMA neu starten ---*/
        if (!CPMAC->RX_DMA_HDP[0]) { 
            /*--- in der Zwischenzeit ist ein neues Packet eingetroffen ---*/
            if ((eoq != CPMAC_SUCCESS) && !((Item *)UNCACHED(CPMAC_Rx_Queue.head))->Packet.Bits.ownership) {
                DBG_CPMAC("[cpmac_Poll]<delete second> 0x%x\n",((Item *)UNCACHED(CPMAC_Rx_Queue.head))->Packet.Dword);
                continue;
            } 
            /*--- zum initialisieren muss CPMAC_RX_DMA_HDP->Reg[0] == 0 sein ! ---*/
            if (!CPMAC->RX_DMA_HDP[0] || (eoq == CPMAC_SUCCESS)) {  
                DBG_CPMAC("[cpmac_Poll]<setup DMA> CPMAC_RX_DMA_HDP->Reg[0] 0x%x 0x%x\n", 
                                    CPMAC->RX_DMA_HDP[0],UNCACHED(CPMAC_Rx_Queue.head));
                FlushDCache();
                CPMAC->RX_DMA_HDP[0] = PHYS(CPMAC_Rx_Queue.head);
            }
        }

        if (cpmac_Clear_Queue(&CPMAC_Tx_Queue) == CPMAC_SUCCESS) {
            /*--- wir holen einen Buffer aus der tx_Queue und hängen ihn an die CPMAC_Tx_Queue an ---*/
            while (eth_Tx_Queue.size) {
                buffer = Dequeue_Buffer(&eth_Tx_Queue);
                DBG_CPMAC("[cpmac_tx] buffer %d\n", buffer->index);
                cpmac_Enqueue_Buffer(&CPMAC_Tx_Queue, buffer, BD_OWNS+BD_SOP+BD_EOP);
            }
            if (CPMAC_Tx_Queue.size > 0) {
                FlushDCache();
                CPMAC->TX_DMA_HDP[0] = PHYS(CPMAC_Tx_Queue.head);
            }
        }

        return (eth_Tx_Queue.size + CPMAC_Tx_Queue.size);
    }
}

