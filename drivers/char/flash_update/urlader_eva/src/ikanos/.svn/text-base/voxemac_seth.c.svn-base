/* ===========================================================================
 *
 * Copyright (C) 2007 Ikanos Communications. All rights reserved
 *
 * The information and source code contained herein is the exclusive property
 * of Ikanos Communications and may not be disclosed, examined or reproduced 
 * in whole or in part without the explicit written authorization from Iknaos
 * Communications.
 *
 * ===========================================================================
 */

/* ===========================================================================
 *
 * File name    : $RCSfile: seth.c,v $
 * Description  : Simple polled-mode ethernet driver for stand alone use.
 *
 *                Only the existance of simple 'C' library functions is
 *                assumed.
 * ===========================================================================
 */
#define IS_VX180     1

/* Include files */
#include "_stdio.h"
#include "sysdefs.h"
#include "memory.h"

#include "seth.h"
#include "hw.h"

/* Simple ethernet AP code definition */
#include "simple_eth.h"
#include "urlader_config.h"
#include "queue.h"
#include "ip.h"

extern void delay(unsigned int time);
extern eth_HwAddress sed_ethMacAddr;

/* Code type definitons */
typedef unsigned char   uint8_t;
typedef unsigned short  uint16_t;
typedef unsigned int    uint32_t;

/* EMAC support */
#include "liu.h"

/* Configuration */
#if IS_VX180
    #define ETH_PORT_BASE   0xb9260000         // ETH AP base address
    #define GIG_PORT_BASE   0xb9110880         // ETH  MAC base address
#else
    #define ETH_PORT_BASE   0xb9110000          // ETH port base address
#endif

/* Useful internal macros */
#define ETH_CONTROL     *(volatile unsigned short *)(ETH_PORT_BASE + 0x300)
#define ETH_INT_STATUS  *(volatile unsigned short *)(ETH_PORT_BASE + 0x308)
#define ETH_GP_1        *(volatile unsigned short *)(ETH_PORT_BASE + 0x310)
#define ETH_GP_2        *(volatile unsigned short *)(ETH_PORT_BASE + 0x314)
#define ETH_EVENT_IN    *(volatile unsigned short *)(ETH_PORT_BASE + 0x318)

#define ETH_PMEM_BASE   ((volatile uint16_t *)(ETH_PORT_BASE + 0x4000))

#if IS_VX180
    #define _ETH_REG(x)     *(volatile uint32_t *)(GIG_PORT_BASE + EMOFF(x))
    #define SATOFF(reg) ( 0x180 + ((uint32_t)(&((LIU_SAT_TABLE *)0)->reg )) )
    #define _SAT_REG(x)  *(volatile uint32_t *)(GIG_PORT_BASE + SATOFF(x))
#else
    #define _ETH_REG(x)     *(volatile uint32_t *)(ETH_PORT_BASE + EMOFF(x))
#endif

// Define a local EMAC-register offset macro
#define EMOFF(reg) (unsigned int)(&((LIU_REGISTERS *)0)->reg)

#define VAL(bit)                (1 << (bit ## _BIT))
#define SETBIT(var, bit, val)   if (val) var |= (1 << bit ## _BIT ); else var &= ~(1 << bit ## _BIT)
#define ZEROMASK(fld)           ((1 << (fld ## _LEN)) - 1)
#define FLDMASK(fld)            (ZEROMASK(fld) << (fld ## _FST))
#define SETFIELD(var, fld, val) (var = (var & ~FLDMASK(fld)) | (((val) & ZEROMASK(fld)) << fld ## _FST))

/* Receive buffers */
static volatile struct simpleEthBuffer_s __attribute__ ((aligned(128)))rxBufs[SA_RX_BUFS + 2];
static struct simpleEthBuffer_s *pRxBufs;
static unsigned int     rxNextBuf = 0;

/* Transmit buffer */
static volatile struct simpleEthBuffer_s __attribute__ ((aligned(128)))txBuf;
static struct simpleEthBuffer_s *pTxBuf;

static char isInitialized = 0;

/* ===========================================================================
 * Function name:       sethLoadAp()
 * Input Parameters:    none
 * Output Parameters:   none
 * Result:              nothing
 * Description:         Load the simple ethernet code into the AP for the
 * ===========================================================================
 */
#define AP_PM_ADDR_REGISTER_OFFSET      0x330
#define AP_PM_DATA_REGISTER_OFFSET      0x340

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

static void sethLoadAp(void)
{
    unsigned short      pos;
    volatile unsigned short      *apPMAddrPtr;
    volatile unsigned short      *apPMDataPtr;
    volatile unsigned short      *apDMDataPtr;
    unsigned short     word;

    extern unsigned char        SIMPLE_codeSection[];
    extern unsigned int         SIMPLE_codeSectionLength;

    // Calculate Addr ptr and Data Ptr AP's register addresses
    apPMAddrPtr = (volatile unsigned short *)(ETH_PORT_BASE + AP_PM_ADDR_REGISTER_OFFSET);
    apPMDataPtr = (volatile unsigned short *)(ETH_PORT_BASE + AP_PM_DATA_REGISTER_OFFSET);

    // Latch the address of PMem into AP PM_ADDR Pointer
    *apPMAddrPtr = 0;

    // Copy the program into the AP program space. The program space
    // is big-endian
    for (pos = 0; pos < SIMPLE_codeSectionLength ; pos += 2) {

        // Assemble word
        word = SIMPLE_codeSection[pos] << 8 | SIMPLE_codeSection[pos + 1];

        // Write to program memory
        *apPMDataPtr  = word;
    }
    /*--- DebugPrintf("[ETH-AP]: %d bytes .text loaded\n", pos); ---*/

    for(pos = SIMPLE_startSBSS,
            apDMDataPtr = (volatile unsigned short *)(ETH_PORT_BASE + 0x8000 + 2 * SIMPLE_startSBSS)
            ; pos < SIMPLE_endSBSS; pos++) {
        *apDMDataPtr++ = 0;
    }
    /*--- DebugPrintf("[ETH-AP]: %d bytes .sbss cleared\n", (pos - SIMPLE_startSBSS) << 1); ---*/

    for(pos = SIMPLE_startBSS,
            apDMDataPtr = (volatile unsigned short *)(ETH_PORT_BASE + 0x8000 + 2 * SIMPLE_startBSS)
            ; pos < SIMPLE_endBSS; pos++) {
        *apDMDataPtr++ = 0;
    }
    /*--- DebugPrintf("[ETH-AP]: %d bytes .bss cleared\n", (pos - SIMPLE_startBSS) << 1); ---*/

    /*--- show_ap_status(0, NULL); ---*/
}

/* ===========================================================================
 * Function name:       sethInitEmac()
 * Input Parameters:    none
 * Output Parameters:   none
 * Result:              nothing
 * Description:         Initialize the EMAC, but do not enable either Tx or
 *                      Rx operation
 * ===========================================================================
 */
static void sethInitEmac(void) {
    uint32_t    temp;

    /*--------------------------------------------------------------------------------------*\
        xMII Port Disable and IPG Value Register (XPDIS_IPG) (0xXXXX_08A8)
        ==================================================================
        PRT_RX_DIS   15       R/W   0x1  When set stops receiving frames, terminating the
                                         current frame in transit.
                                         When reset starts receiving frames at the next frame
                                         boundary.
        PRT_TX_DIS   14       R/W   0x1  When set stops transmitting frames at the next
                                         frame boundary.
                                         When reset starts transmitting frames at the next
                                         frame boundary.
        PORT_EN      13       R/W   0    When set enables the port
        Reserved     12:6                Reserved
        IPG_VAL      5.0      R/W   0x15 Value to be loaded to the IPG counter.
                                         Software programs this bit to a value that depends
                                         on the current operating mode.
                                            MII Half Duplex (10 and 100)       : 0xd
                                            MII Full Duplex (10 and 100)       : 0x15
                                            GMII Mode                          : 0xA
                                            RMII (100 mbps HD and FD)          : 0x2C
                                            RMII (10 mbps HD and FD)           : 0x1A
                                         NOTE:
                                         For RMII 10 mpbs, the actual load value of the
                                         counter is:
                                            0x1C2 + IPG_VAL
    \*--------------------------------------------------------------------------------------*/
    temp = _ETH_REG(xpdis_ipg);
    SETBIT(temp, GIG_PrtEn, 0);
    SETBIT(temp, GIG_RxDis, 0);
    SETBIT(temp, GIG_TxDis, 0);
#if defined(CONFIG_SWITCH_8316)
    SETFIELD(temp, GIG_IpgVal, 0xA);  /* GMII mode   */
#else
    SETFIELD(temp, GIG_IpgVal, 0x15);   /* MII mode   */
#endif
    _ETH_REG(xpdis_ipg) = temp;
    /*--- DebugPrintf("[eth] xpdis_ipg(0x%x) = 0x%x\n", &_ETH_REG(xpdis_ipg), temp); ---*/

    /*--------------------------------------------------------------------------------------*\
       xMII Port Configuration Register (XPCR) (0xXXXX_0880)
       =====================================================

        RETRY_LIM [3:0]   15:12 In half duplex mode, indicates number of times to   R/W       0xf
                                retry in case of repeated collisions
        PREAMBLE [2:0]    11:9  Minimum bytes of preamble for data that is received R/W       0x7
        PHY_LP_BK         8     In half duplex mode, disables collision detection   R/W       0x0
        LP_BACK           7     Sets the xMII interface in loopback mode. The point R/W       0x0
                                of loopback is at the xMII interface
        SUP_PAUSE_FRM     6     Does not allow PAUSE frames received on the xMII R/W          0x0
                                interface to be transferred to the VDSL line
        DUPLEX            5        0 : Full                                         R/W       0x0
                                   1 : Half
        TX_FC_EN[1:0]     4:3      00 : No Flow control                             R/W       0x0
                                   01 : Full Duplex (Pause frames)
                                   10 : Half Duplex (CRS)
                                   11 : Reserved
        PORT_SPD          2:1      00 : 10 Mbps                                     R/W       0x1
                                   01 : 100 Mbps
                                   10 : 1000 Mbps
                                   11 : Rsvd
        PAD_EN            0     Allows the Rx frames of byte size less than 64 bytes R/W      0
                                to be padded to 64 bytes (including CRC) before
                                transmitting through Ethernet Interface
    \*--------------------------------------------------------------------------------------*/
    temp = _ETH_REG(port_cfg);
#if defined(CONFIG_SWITCH_8316)
    SETFIELD(temp, GIG_Speed, 0x2);  // 1000 Mbps 
#else
    SETFIELD(temp, GIG_Speed, 0x1);   // 100 Mbps
#endif
    SETFIELD(temp, GIG_TxFcEn, 0x1);  // flow_control full duplex  
    _ETH_REG(port_cfg) = temp;

    /*--------------------------------------------------------------------------------------*\
        Address Filtering Configuration Register (ACR) (0xXXXX_0884)
        ============================================================
        Reserved         15:5     N/A    0   Reserved
        BRDCST_CONFIG    4        R/W    0      1 : Filters broadcast frames
                                                0 : Does not filter broadcast frames
        MLTCST_CONFIG    3        R/W    0      1 : Filters multicast frames
                                                0 : Does not filter multicast frames
        Reserved         2:1      N/A    0   Reserved
        ADDRFILT_EN      0        R/W    0      1 : Enables address filtering
                                                0 : Disables address filtering
    \*--------------------------------------------------------------------------------------*/
    _ETH_REG(arc_ctl) = 1;
    /*--- DebugPrintf("[eth] arc_cfg(0x%x) = 0x%x\n", &_ETH_REG(arc_ctl), 1); ---*/

/*------------------------------------------------------------------------------------------*\
        Reserved           15:3 —   — Reserved
        OP_LPBK_SUP_RXDV   1    R/W 0 Suppresses rxdv in loopback
        PAUSE Frame Enable 0    R/W 0 Enables Rx PAUSE frame operation
\*------------------------------------------------------------------------------------------*/
    _ETH_REG(rxpf) = 1;
}

/* ===========================================================================
 * Function name:       sethSetAddr()
 * Input Parameters:    enetAddr        6 byte ethernet addr for this port
 * Output Parameters:   none
 * Result:              nothing
 * Description:         Initialize the unicast address of this port
 * ===========================================================================
 */
#if !defined(NDEBUG)
int ShowMacAddr(int argc __attribute__ ((unused)), char **argv __attribute__ ((unused))) {
    /*--- DebugPrintf("MAC: %02x:%02x:%02x:%02x:%02x:%02x\n", ---*/ 
        /*--- (_SAT_REG(sat0_3) >> 8) & 0xFF, ---*/
        /*--- (_SAT_REG(sat0_3)) & 0xFF, ---*/
        /*--- (_SAT_REG(sat0_2) >> 8) & 0xFF, ---*/
        /*--- (_SAT_REG(sat0_2)) & 0xFF, ---*/
        /*--- (_SAT_REG(sat0_1) >> 8) & 0xFF, ---*/
        /*--- (_SAT_REG(sat0_1)) & 0xFF); ---*/
    return 0;
}
#endif

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void set_port_speed(unsigned int speed) {

    uint32_t    temp;

    temp = _ETH_REG(port_cfg);
    SETFIELD(temp, GIG_Speed, speed);
    _ETH_REG(port_cfg) = temp;

}

/* ===========================================================================
 * Function name:       sethInit()
 * Input Parameters:    none
 * Output Parameters:   none
 * Result:              nothing
 * Description:         Initialize the ethernet port, AP, and driver.
 * ===========================================================================
 */
void sethInit(void) {

    if (!isInitialized) {
        /* First initialization */
        /*--- DebugPrintf("init ETH\n"); ---*/

        /* Initialize the EMAC */
        sethInitEmac();

        ETH_CONTROL = 1 << 15; // Reset AP
        ETH_CONTROL = 0;       // Release AP Reset

        /* Load the AP code into the AP */
        sethLoadAp();

        /* Setup pointer to rx bufs in K1SEG space to avoid cache issues */
        pRxBufs = (struct simpleEthBuffer_s *)UNCACHED(&rxBufs[1]);

        /* Set the receive buffer address and start the AP */
        ETH_GP_1 = ((unsigned int)pRxBufs >>16) & 0x1fff;
        ETH_GP_2 =  (unsigned int)pRxBufs & 0xffff;
        
        pTxBuf = (struct simpleEthBuffer_s *)UNCACHED(&txBuf);

        ETH_CONTROL = 0x4000;

        /* Enable MAC receive and transmit functions */
#if IS_VX180
        _ETH_REG(xpdis_ipg) |= VAL(GIG_PrtEn) ;
#else
        _ETH_REG(tx_ctrl) |= VAL(LIU_TxEn);
        _ETH_REG(rx_ctrl) |= VAL(LIU_RxEn);
#endif

        /* Remember we have been initialized */
        isInitialized = 1;
    }
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void sethExit(void) {

        ETH_CONTROL = 1 << 15; // Reset AP

}

/* ===========================================================================
 * Function name:       sethPoll()
 * Input Parameters:    none
 * Output Parameters:   none
 * Result:              0 = no packets waiting, other = packet(s) waiting
 * Description:         Check to see if ethernet packets have been received
 * ===========================================================================
 */
int sethPoll(void) {

    unsigned int IntStatus = ETH_INT_STATUS;
    /* Check the flag in the interrupt register that indicates whether
     * the next receive buffer has been filled
     */
    /*--- DebugPrintf("sethPoll NextBuf %x iSTATUS %x \n", rxNextBuf, IntStatus); ---*/
    if(IntStatus & (1 << SA_TX_ERR_BIT)) {
        ETH_INT_STATUS = (1 << SA_TX_ERR_BIT);
        /*--- DebugPrintf("ERROR: Tx Error\n"); ---*/
    }
    if(IntStatus & (1 << SA_RX_INT_ERR_BIT)) {
        ETH_INT_STATUS = (1 << SA_RX_INT_ERR_BIT);
        /*--- DebugPrintf("ERROR: Internal Rx Error iStatus 0x%x\n", IntStatus); ---*/
    }
    if(IntStatus & (1 << SA_RX_EXT_ERR_BIT)) {
        ETH_INT_STATUS = (1 << SA_RX_EXT_ERR_BIT);
        /*--- DebugPrintf("ERROR: Rx Error iStatus 0x%x\n", IntStatus); ---*/
    }
    /*--- if (IntStatus) ---*/
        /*--- DebugPrintf("sethPoll NextBuf %x iSTATUS %x \n", rxNextBuf, IntStatus); ---*/
    return IntStatus & (1 << rxNextBuf);
}

/* ===========================================================================
 * Function name:       sethReceive()
 * Input Parameters:    pBuf    Pointer to buffer to hold received packet
 * Output Parameters:   none
 * Result:              Packet length, or zero if no packet waiting
 * Description:         Collect a packet that has been received by the AP
 * ===========================================================================
 */
unsigned int sethReceive(unsigned char *pBuf) {

    unsigned short      length;

    /* Make sure there is a packet to receive. Return 0 if there isn't */
    if (sethPoll() == 0) {
        return 0;
    }

    /* Copy the recieved packet contents into the supplied buffer */
    length = pRxBufs[rxNextBuf].length;
    if (length) {
        memcpy(pBuf, pRxBufs[rxNextBuf].pkt, length);
    } else {
        DebugPrintf("<no length dropped> ");
        /*--- DebugPrintf("Rx Alignment 0x%08x\n",  *(volatile unsigned int *)(0xb9110958 )); ---*/
    }

    /* Release the buffer back to the ethernet AP. One wrinkle is that we
     * need to "hit" the status bit until it actually turns off. It seems
     * that simultaneous write to the status register from both the CP and
     * AP causes the CP access to be lost
     *
     * One problem here is that to do this we need to disable interrupts but
     * we can't use operating system services to do it (as we're OS
     * independent).
     *
     * Assembler to the rescue!
     */

    // Get the current interrupt state and disable interrupts
/*--- #define _GET_SR(x)    asm volatile ("mfc0 %0, $12; nop" : "=r" (x)) ---*/
/*--- #define _SET_SR(x)    asm volatile ("mtc0 %0, $12; nop" : : "r" (x)) ---*/
#define _GET_SR(x)
#define _SET_SR(x)

    _GET_SR(i);
    _SET_SR(i & ~0x0f00);

    do {
        ETH_INT_STATUS = (1 << rxNextBuf);
    } while (ETH_INT_STATUS & (1 << rxNextBuf));

    // Restore interrupts
    _SET_SR(i);

    rxNextBuf = (rxNextBuf + 1) % SA_RX_BUFS;

    /* Return length to caller */
    return length;
}

/* ===========================================================================
 * Function name:       sethTransmit()
 * Input Parameters:    length  Packet length
 *                      pBuf    Pointer to buffer to hold received packet
 * Output Parameters:   none
 * Result:              0 is sucessfully sent, error otherwise
 * Description:         Queue a packet for transmission. The packet is
 *                      copied so there is no need to retain the buffer
 *                      after this call returns
 * ===========================================================================
 */
unsigned int sethTransmit(unsigned int length, unsigned char *pBuf) {

    /* Wait for any previous packet transmission to complete. If we need to
     * wait then use a loop that does not saturate the bus */

    while (ETH_EVENT_IN & 0x1);

    pTxBuf->length = length;
    memcpy((unsigned char *)(pTxBuf->pkt), pBuf, length);

    if( length < 64) { 
        memset((unsigned char *)(&pTxBuf->pkt[length]), 0x00, (64-length));
        length = 64;
        pTxBuf->length = length;
    }

    /* Initiate the transmission. To minimize latency we don't wait for the transfer to complete */
    ETH_GP_1 = (((unsigned int)pTxBuf) >> 16) & 0x1fff;
    ETH_GP_2 =  ((unsigned int)pTxBuf) & 0xffff;
    ETH_EVENT_IN = 0x1;
    return 0;
}


/* static int voxEmac_init2 (struct eth_device *dev, bd_t * bis) */
int voxEmac_init2 (unsigned char enetaddr[6]) {

    char tmp[2048];

    sethInit();
    for (;;) {
        if (!sethReceive(tmp))
            break;  /* nothing received - leave for() loop */
    }
    return 1;
}

