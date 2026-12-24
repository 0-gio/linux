/*-------------------------------------------------------------------------------------*\

    $Header$

    $Id$

    $Log$

\*-------------------------------------------------------------------------------------*/
#include "_stdio.h"
#include "hw.h"
#include "mdio.h"
#include "errors.h"
#include "env.h"
#if defined(CONFIG_MIPS_AR7) || defined(CONFIG_MIPS_UR8)
#include "ar7.h" 
#elif defined(ARM926)
#include "arm926.h"
#elif defined(ARM946e)
#include "arm946e.h"
#endif
#include "urlader_config.h"
#include "queue.h"
#include "ip.h"
#include "memory.h"
#include "xmac.h"
#include "main.h"

#ifndef NDEBUG
#define DEBUG_CPMAC
#define DBG_CPMAC(args...)      DebugPrintf(args)
#else
#define DBG_CPMAC(args...)
#endif

/*--- #define CPMAC_AUTO_TEST ---*/
eth_HwAddress sed_ethMacAddr = {0x00,0x04,0x0E,0xFF,0xFF,0x01};

/*--- ein paar Register- Definitionen ---*/
extern union _hw_non_reset  * const RESET;
extern struct gpio_regs     * const GPIO;

struct mdio_regs  *MDIO     = (struct mdio_regs *)&(MDIO_R_VER);
struct cpmac_regs *CPMAC    = NULL;
#if defined(ARM926)
struct ewrap_regs *EWRAP    = (struct ewrap_regs *)&(EWRAP_R);
#endif

#ifdef USE_QUEUES
Queue           CPMAC_Rx_Queue;
Queue           CPMAC_Tx_Queue;
extern Queue    free_Queue;
extern Queue    ip_Queue;
extern Queue    eth_Tx_Queue;
#endif


#ifndef CPMAC_AUTO_TEST
extern unsigned int DATA_END;
struct _urlader_config_ *urlader_config = (struct _urlader_config_ *)&DATA_END;
#endif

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
#define PHY_ADDR            31
#define PHY_REGISTER        20
#define TEST_CFG_REG_NUM    16
static inline void WriteEphyTestRegs(void) {

    unsigned int value = MDIO_USER_ACCESS_GO | MDIO_USER_ACCESS_WRITE | (PHY_ADDR << 16) | (PHY_REGISTER << 21); 

    DBG_CPMAC("[WriteEphyTestRegs]\n");
    MDIO->user[0].physel.Bits.phyadr_mon = 31;
    MdioUser0Access(value);
    MdioUser0Access(value | 0x0400);
    MdioUser0Access(value);
    MdioUser0Access(value | 0x0400);
    MdioUser0Access(value | (23 << 21) | 0x8100 | (TNETD73XX_EPHY_TRIM_VALUE & 0xFF));   /*--- PYH-Register=23! nicht 20 ---*/
    MdioUser0Access(value | 0x4400 | (TEST_CFG_REG_NUM & 0xFF));
    MdioUser0Access(value);                                             /*--- Back to normal mode ---*/
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if defined(ARM926)
static inline void hw_setup(void) {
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
static inline void hw_setup(void) {
    unsigned int    Cpmac_Reset;

    GPIO->gpio_en.Reg &= ~(GPIO_BIT_MMI_DCLK+GPIO_BIT_MMI_DIO);
    MDIO->control.Bits.enable = TRUE;

    Cpmac_Reset = EMACA_RESET_BIT;
    CPMAC = (struct cpmac_regs *)(EMACA_BASE);
    if (urlader_config->feature_low & FEATURE_CPMAC_B) {
        if (GPIO->version.Bits.Id == CHIP_ID_OHIO) { /*--- im OHIO müssen die MII pins nach aussen geschaltet werden ---*/
            DBG_CPMAC("OHIO use CPMAC_A\n");
            RESET->Bits.emac_phy_unreset = 0;
            delay(1000);
            MII_SEL = 1;                /*--- den internen PHY ausschalten ---*/
        } else {
            DBG_CPMAC("use CPMAC_B\n");
            Cpmac_Reset = EMACB_RESET_BIT;
            CPMAC = (struct cpmac_regs *)(EMACB_BASE);
        }
    } else {
        DBG_CPMAC("use CPMAC_A\n");
        WriteEphyTestRegs(); /*--- fix: schlechte Verbindung einiger Boxen ---*/
    }

    RESET->Reg &= ~Cpmac_Reset;
    delay(2000);
    RESET->Reg |=  Cpmac_Reset;
    delay(60000);

    if (GPIO->version.Bits.Id == CHIP_ID_OHIO) {
        /*--- Set the MAC address for ohio ---*/
        CPMAC->MAC_ADDR_HIGH_OHIO = 0;
        CPMAC->MAC_ADDR_MID_OHIO  = (sed_ethMacAddr[0]) | (sed_ethMacAddr[1] << 8) | 
                                    (sed_ethMacAddr[2] << 16) | (sed_ethMacAddr[3] << 24);

        CPMAC->MAC_ADDR_LOW_OHIO  = (1 << 20) | (1 << 19) | (0 << 16) | /*--- nur TI weiss was das bedeuten soll ! ---*/
                                    (sed_ethMacAddr[4]) | (sed_ethMacAddr[5] << 8);
    } else {
        /*--- Set the MAC address for sangam ---*/
        /*--- for (i = 0; i < CHANNEL_MAX; i++) { ---*/
            /*--- CPMAC->MAC_ADDR_LOW[i]  = sed_ethMacAddr[5] + i; ---*/
        /*--- } ---*/
        CPMAC->MAC_ADDR_LOW[0]      =  sed_ethMacAddr[5];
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

#ifdef USE_QUEUES
    /*--- zuerst die beiden Queues initialisieren ---*/
    CPMAC_Rx_Queue.head = CPMAC_Rx_Queue.tail = NULL;
    CPMAC_Rx_Queue.size = 0;
    CPMAC_Tx_Queue.head = CPMAC_Tx_Queue.tail = NULL;
    CPMAC_Tx_Queue.size = 0;
#ifdef DEBUG_CPMAC
    CPMAC_Rx_Queue.name = "CPMAC_Rx_Queue";
    CPMAC_Tx_Queue.name = "CPMAC_Tx_Queue";
#endif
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

    /*--- Enable TX/RX in Control registers. ---*/
    CPMAC->TX_CONTROL.Reg = 1;
    CPMAC->RX_CONTROL.Reg = 1;

    /*--- enable broadcast ---*/
    /*--- CPMAC->RX_MBP_ENABLE.Reg = MBP_BROAD_EN; ---*//*--- nicht beim pre-Urlader !!! ---*/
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
static inline void cpmac_Enqueue_Buffer(Item *buffer, unsigned int control) {

    unsigned int *DMA_HDP;

    if (control != (BD_OWNS+BD_SOP+BD_EOP)) {
        /*--- initialisieren der Paramter und setzen der Buffersize ---*/
        buffer->Buffer.Dword = BUFFER_DATA_SIZE;
        DMA_HDP = (unsigned int *)&CPMAC->RX_DMA_HDP[0];
    } else
        DMA_HDP = (unsigned int *)&CPMAC->TX_DMA_HDP[0];

    /*--- initialisieren des Control- Word -> Bits.DataLen wird bei Dequeue zu 0 initialisiert ---*/     
    buffer->Packet.Dword = control + buffer->Packet.Bits.DataLen;            
    buffer->pData = (unsigned char *)PHYS(buffer->Data);
    buffer->next = NULL;

#if defined(CONFIG_MIPS_AR7)
    FlushDCache();
#endif

    (*(volatile unsigned int *)DMA_HDP) = PHYS(buffer);

    return; 
}

/*------------------------------------------------------------------------------------------*\
 * dequeued alle buffer bei denen ownership nicht gesetzt ist aus der angegebenen Queue
\*------------------------------------------------------------------------------------------*/
static inline unsigned int cpmac_Clear(Item *buffer) {

    union PACKET Packet;
    
#if defined(CONFIG_MIPS_AR7)
    FlushDCache();
#endif
    /*--- auf control.Dword kann nicht direkt zugegriffen werden, ist phys. Adresse ---*/
    Packet = ((Item *)UNCACHED(buffer))->Packet;
    if (!Packet.Bits.ownership) {                      /*--- der Buffer gehört wieder uns ---*/
#ifdef DEBUG_CPMAC
            /*--- Plausibiliätstest ownership ist nur gültig bei sop ---*/
            if (!Packet.Bits.sop && !Packet.Bits.eop) {   
                DebugPrintf("<SOP/EOP Error> 0x%x\n", Packet.Dword);
            }
            if (Packet.Bits.DataLen != buffer->Buffer.Bits.length) {
                DebugPrintf("<Packet size mismatch>\n");
            }
#endif
        return CPMAC_SUCCESS;
    }
    return CPMAC_IGNORE;        /*--- es ist noch ein Buffer in der Queue ---*/
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int cpmac_action(Item *buffer, unsigned int control) {

    cpmac_Enqueue_Buffer(buffer, control);
    /*--- warten bis wir etwas empfangen haben ---*/
    while (cpmac_Clear(buffer) != CPMAC_SUCCESS) 
        ;
    buffer->pData = ((unsigned char *)CACHED(buffer->pData));

    return SUCCESS;
}
