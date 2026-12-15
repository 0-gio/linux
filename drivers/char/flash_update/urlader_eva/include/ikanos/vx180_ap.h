/* Copyright (C) 2006 Ikanos Communications
 * See IKANOS_PROP_LICENSE.txt for license information. */

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#ifndef _APEXTERNAL_H_
#define _APEXTERNAL_H_

// This file presents contains AP register offsets from Host point of view

/* Note: Only port 0x0 - 0x7 and 0xc - 0xf should be assumed to be accessable
 * from the host processor
 */

// Port 0 is the AP control port.
#define AP_CTRL_OFFSET                  0x300

/* Port 1 is the current value of the program counter. This is not
 * really useful within an AP program, but this register is also
 * available from the external (CSR) interface to determine the
 * PC of a BRK instruction.
 */
#define AP_PC_OFFSET                    0x304

/* Port 2 represents the "interrupt" state of the AP. These bits
 * are set by the AP and cleared by the host.
 *
 * Port 3 is the AP_INTERRUPT_MASK. These bits can only be set or cleared
 * by the host.
 *
 * If a bit is set in this register and in the same bit is set in the
 * AP_INTERRUPT_MASK register then an interrupt will be seen by the ICU
 * for this AP
 */
#define AP_INTERRUPT_STATUS_OFFSET      0x308

#define AP_INTERRUPT_MASK_OFFSET        0x30C

/* Port 4 and 5 are registers that act as 2 * 16 bit memory locations. By
 * convention these are used to pass a configuration block to the AP from
 * the host CPU during initialization. After initialization they are
 * used in an application specific manner
 */
#define AP_GP_REGISTER_1_OFFSET         0x310

#define AP_GP_REGISTER_2_OFFSET         0x314

/* Port 6 is a register whose bits can be only by set by the host and
 * cleared by the AP. This allows the host to indicate events to the AP
 */
#define AP_EVENT_IN_OFFSET              0x318

/* Port 7 is similar to port 6, except the bits can only be cleared by
 * the host and set by the AP. This allows the AP to indicate events to
 * the host
 */
#define AP_EVENT_OUT_OFFSET             0x31C

/* The following registers are related to the AP internal timer. This
 * timer is driven by the AP clock, with a selectable prescaler
 */
#define AP_TMR_VALUE_OFFSET             0x320

#define AP_TMR_LIMIT_OFFSET             0x324

#define AP_TMR_CTRL_OFFSET              0x328
#define AP_TMR_STATUS_OFFSET            0x32C

#define AP_PM_ADDR_REGISTER_OFFSET      0x330

#define AP_PM_DATA_REGISTER_OFFSET      0x340


/* The following registers are related to the AP input queue.
 */
#define INPQ1_CTRL_OFFSET				0x0500
#define INPQ1_STATUS_OFFSET				0x0504
#define INPQ1_DATA_OFFSET				0x0510

#define INPQ2_CTRL_OFFSET				0x0600
#define INPQ2_STATUS_OFFSET				0x0604
#define INPQ2_DATA_OFFSET				0x0610

#define INPQ3_CTRL_OFFSET				0x0700
#define INPQ3_STATUS_OFFSET				0x0704
#define INPQ3_DATA_OFFSET				0x0710

// Related to Buffer Manager AP ONLY
/* The following registers are related to the AP output queue.
 */
#define OUTQ1_CTRL_OFFSET				0x0800
#define OUTQ1_STATUS_OFFSET				0x0804
#define OUTQ1_DATA_OFFSET				0x0810

#define OUTQ2_CTRL_OFFSET				0x0900
#define OUTQ2_STATUS_OFFSET				0x0904
#define OUTQ2_DATA_OFFSET				0x0910

// Address of register which contains deviceId information
#define DEVICE_IDENTIFICATION_REG_ADDR  0xb900003C
#endif /* _APEXTERNAL_H_ */

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#define AP_INPQ_CTRL_OFF        0x0     // Input queue control
#define AP_INPQ_DEFER_BIT       0       // 1 = Defer AHB cycles on queue full
                                        // 0 = accept and discard data if full

#define AP_INPQ_STATUS_OFF      0x1     // Input queue status
#define AP_INPQ_NOT_EMPTY_BIT   0       // Queue not empty. This bit is also
                                        // connected to an AP input flag
#define AP_INPQ_LOST_BIT        1       // Queue entries lost. Cleared by
                                        // writing '1' to the bit
#define AP_INPQ_FULL_BIT        2       // Input queue is full
#define AP_INPQ_LEVEL_MSK       0x0070  // Mask for current #32 items in queue

#define AP_INPQ_MSW_OFF         0x2     // Queue entry MSW
#define AP_INPQ_LSW_OFF         0x3     // Queue entry LSW. Queue will
                                        // be popped when this
                                        // entry is read
                                        //

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#ifndef _APINTERNAL_H_
#define _APINTERNAL_H_

/* Note: Only port 0x0 - 0x7 and 0xc - 0xf should be assumed to be accessable
 * from the host processor
 */

// Port 0 is the AP control port.
#define AP_CTRL                 0x0

#define AP_CTRL_RESET_BIT       15              // Reset AP (overrides RUN bit)
#define AP_CTRL_RUN_BIT         14              // Allow AP to run
#define AP_CTRL_BRK_MASK        (0x00ff)        // BRK data bits

/* Port 1 is the current value of the program counter. This is not
 * really useful within an AP program, but this register is also
 * available from the external (CSR) interface to determine the
 * PC of a BRK instruction.
 */
#define AP_PC                   0x1

/* Port 2 represents the "interrupt" state of the AP. These bits
 * are set by the AP and cleared by the host.
 *
 * Port 3 is the AP_INTERRUPT_MASK. These bits can only be set or cleared
 * by the host.
 *
 * If a bit is set in this register and in the same bit is set in the
 * AP_INTERRUPT_MASK register then an interrupt will be seen by the ICU
 * for this AP
 */
#define AP_INTERRUPT_STATUS     0x2
#define AP_INTERRUPT_MASK       0x3

/* Port 4 and 5 are registers that act as 2 * 16 bit memory locations. By
 * convention these are used to pass a configuration block to the AP from
 * the host CPU during initialization. After initialization they are
 * used in an application specific manner
 */

#define AP_GP_REGISTER_1        0x4
#define AP_GP_REGISTER_2        0x5

/* Port 6 is a register whose bits can be only by set by the host and
 * cleared by the AP. This allows the host to indicate events to the AP
 */
#define AP_EVENT_IN             0x6

/* Port 7 is similar to port 6, except the bits can only be cleared by
 * the host and set by the AP. This allows the AP to indicate events to
 * the host
 */
#define AP_EVENT_OUT            0x7

/* The following registers are related to the AP internal timer. This
 * timer is driven by the AP clock, with a selectable prescaler
 */

#define AP_TMR_VALUE            0x8             // Holds the timer value. This
                                                // is in the range
                                                // 0 .. limit - 1
#define AP_TMR_LIMIT            0x9             // Specifies limit for the timer

#define AP_TMR_CTRL             0xa
#define AP_TMR_ENABLE_BIT       0               // Enable timer
#define AP_TMR_RESET_BIT        1               // Reset timer
#define AP_TMR_SCALE_BIT        2               // Enable /16 prescaler

#define AP_TMR_STATUS           0xb             // Status bits. Write 1 to
                                                // clear each bit
#define AP_TMR_LIMIT_BIT        0               // Set when limit reached.
                                                // Also connected to AP input
                                                // flag #0
#define AP_TMR_MISS_BIT         1               // Set of the limit is reached
                                                // when AP_TMR_LIMIT_BIT is set

#endif /* _APINTERNAL_H_ */


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#ifndef _APDEFS_H_
#define _APDEFS_H_


        /* APU Base addresses from Host (CPE) point of view */
// CHECK ADDRESSES RIGHTNESS
#define MAC1_BASE_ADDR                         0xb9260000
#define MAC2_BASE_ADDR                         0xb9270000
#define PERI_BASE_ADDR                         0xb91a0000
#define MAC3_BASE_ADDR                         0xb9190000
#define SPA_BASE_ADDR                          0xb9100000
#define BMU_BASE_ADDR                          0xb9210000
#define ATM_BASE_ADDR                          MAC3_BASE_ADDR 
#define VDSL_BASE_ADDR                         0xb9190000
#define DMEM_AREA_OFFSET                       0x8000

// Events Host CPU to AP
#define CONFIGURATION_EVENT_BIT			0
#define CONFIGURATION_EVENT_VAL			(1 << CONFIGURATION_EVENT_BIT)
#define CONFIGURATION_EVENT             (1 << CONFIGURATION_EVENT_BIT)
#define STATISTICS_EVENT_BIT		   	1
#define STATISTICS_EVENT_VAL			(1 << STATISTICS_EVENT_BIT)

#define APQOS_EVENT_BIT                         4
#define APQOS_EVENT_VAL                 (1 << APQOS_EVENT_BIT)
                                                                                
#define BRK_DUMP_INFO_EVENT_BIT	   		14
#define BRK_DUMP_INFO_EVENT_VAL			(1 << BRK_DUMP_INFO_EVENT_BIT)
#define DMEM_EXCHANGE_EVENT_BIT		   	15
#define DMEM_EXCHANGE_EVENT_VAL			(1 << DMEM_EXCHANGE_EVENT_BIT)

#define AP_SUSPENSION_RESUME_EVENT_BIT  13
#define AP_SUSPENSION_RESUME_EVENT_VAL  (1 << AP_SUSPENSION_RESUME_EVENT_BIT)
#define AP_SOFT_RESET_EVENT_BIT         12
#define AP_SOFT_RESET_EVENT_VAL         (1 << AP_SOFT_RESET_EVENT_BIT)
#define AP_TRAFFIC_THROTTLING_EVENT_BIT 11
#define AP_TRAFFIC_THROTTLING_EVENT_VAL (1 << AP_TRAFFIC_THROTTLING_EVENT_BIT)

#define AP_IPCQQOS_INFO_DOWNLOAD_EVENT_BIT 8 
#define AP_IPCQQOS_INFO_DOWNLOAD_EVENT_VAL (1 << AP_IPCQQOS_INFO_DOWNLOAD_EVENT_BIT)

// Time out constants for events initiated by Host and responsed by AP
#define DONT_WAIT_FOR_RESPONSE								0x0
#define WAIT_TILL_RESPONSE									0xffff
#define WAIT_FOR_EVENT_TASK_SLEEP_TIME                      0x10

// for AP DMem Read/Write opeartions
#define MAX_SIZE_DMEM_EXCHANGE_BLOCK    0x100
#define WRITE_SIGN_BIT                  12      // Highest bit that can pass
                                                // through dmemStructExchange
#endif /* _APDEFS_H_ */

#ifndef _APLOAD_H_
#define _APLOAD_H_
typedef enum
{
    SIM_OK = 0,         // No error
    SIM_PMEM_ADDR,      // Error accessing PMEM - address out of range
    SIM_DMEM_ADDR,      // Error accessing DMEM - address out ot range
    SIM_DMEM_ALIGN,     // Error accessing DMEM - address badly aligned
    SIM_IO_NOPORT,      // Error accessing port - no handler registered
    SIM_IO_BADPORT,     // Error registering port handler - port out or range
    SIM_DEC_BADINST,    // Error decoding instruction - invalid instr
    SIM_STK_FULL,       // Error pushing to stack - full
    SIM_STK_EMPTY,      // Error popping from stack - empty
    SIM_AP_ID,          // Error AP Identifier
    SIM_AP_EVENT_ERR,   // AP didn't response to event from Host
    SIM_ALLOC_ERR,      // Allocation of SDRAM memory block Failed
    SIM_SLAVEMEM_ALLOC_ERR, // Allocation of Slave memory block Failed
    SIM_RAMQ_WRONG_PARAMS,  /* Wrong definition of ramQ parameters
                                ( related to BM Only )*/
    SIM_MAX_BM_CLUSTERS_TOO_SMALL,  /* The distance between poolsize and
                                       max number of clusters under usage
				       by BM is too small */
    SIM_PARAM_INITIALIZED_ALREADY, // The parameter has been initialized already
    SIM_EGRESS_TYPE,    // Wrong type of packets for egress port assignment
    SIM_QUEUE_NUM,      // Number of IPC queue is out of possible range
    SIM_QUEUE_SIZE,     // Size of IPC queue is out of possible range
    SIM_ALREADY_USED_QUEUE, // IPC queue was already initialized
    SIM_BAD_HASH_MASK,  // value of defined hash mask isn't (2^2 - 1)
    SIM_WRONG_FUNCTION, // wrong defined function
    SIM_PARAM_NOT_INITIALIZED, // parameter wasn't initiliazed
    SIM_ALREADY_DISABLED_ENTRY,  // entry is disabled already
    SIM_ENTRY_COLLISION, // entry is existing already
    SIM_ENTRY_DOESNT_EXIST, // The entry doesn't exist
    SIM_MATCHING_ENTRY, // The entry with same field values exists ALREADY
    SIM_WRONG_FEATURE,  // The feature isn't inside of permit range
    SIM_MAC_LIST_FULL,  /* Number of MAC addresses in list exceed
                           max configured number */
    SIM_MAC_LIST_EMPTY,     // Attempt to remove MAC address from an empty list
    SIM_WRONG_MAC_ADDR,     // Attempt to remove MAC address which doesn't exist
    SIM_PRELIMINARY_CALL,   // Function is called before possible call time
    SIM_LATE_CALL,   // Function is called after possible call time
    SIM_AP_SUSPENSION_ACTION, // Wrong action to suspend/resume AP
    SIM_PPPOE_MATCHING_ENTRY,  /* TCP/UDP flow matches but PPPOE session ID
                                  doesn't match */
    SIM_UNCOMPATIBLE_OPERATIONS_ERR,       // If operations bits are not set correctly
    SIM_AP_INPUT_QUEUE_ALMOST_FULL, // Host dropped packet because of fulness of AP INPUT Queue
    SIM_WRONG_PARAMS_ERR,       // If any of input parameters is wrong
    SIM_ETHERTYPE_LIST_FULL,    // Ethertype table is FULL
    SIM_INCORRECT_MTU_SIZE,     // MTU is less than minimum

    SIM_AHB_BADADDR = 0x1000,   // Bad/unhandled AHB address
    SIM_AHB_ALIGN,      // AHB address not aligned to word boundary
    SIM_AHB_ACTIVE,     // AHB master is already making request
    SIM_AHB_UNDERRUN,   // Underrun while writing AHB
    SIM_AHB_OVERRUN,    // Overrun while reading AHB
} simResult_t;

#endif /*--- #ifndef _APLOAD_H_ ---*/

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#ifndef _ETHDEFST_
#define _ETHDEFST_


/*	Include files */

/* Define a type to represent result of an operation. This list should be
 * extended as required to describe new error results.
 */
typedef enum {
    ETH_SUCCESS = 0,            /* Operation OK */
    ETH_INDX_OUT_OF_RANGE,      /* Index out of allowed range */
    ETH_NO_DATA,                /* No data to return */
    ETH_HW_ERROR,               /* Hardware error detected */
    ETH_TX_QUE_FULL,            /* No space on transmit queue */
    ETH_STATE_ERROR,            /* Driver in invalid state for op */
    ETH_TOO_LONG,               /* Cannot set this frame length */
    ETH_OS_ERROR,               /* Error from operating system */
    ETH_LOCK_FAILED,            /* Couldn't lock semaphore */
    ETH_OUT_OF_RESOURCES,       /* No respources left */
    ETH_ALREADY_INSTALLED,      /* Handler is already installed */
    ETH_NOT_INSTALLED,          /* Handler is not installed */
    ETH_SEQUENCE_ERROR,         /* Something occured in the wrong order */
    ETH_PARAM_ERROR,            /* Parameter error */
    ETH_NO_PHY                  /* Port has no PHY */
} eth_result_e;

/* Define types to represent virtual (CPU) and physical (hardware)
 * addresses. The virtual address type must be cast to an appropriate
 * pointer type before it can be dereferenced.
 *
 * These types allow arithmetic to be performed on them. Adding '1' to these
 * makes them point to the next byte
 */
typedef UINT32                     phys_addr_t; /* Physical (hardware) address */
typedef UINT32                     virt_addr_t; /* Virtual (CPU) address */

#endif /* _ETHDEFST_ */

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#ifndef _INDLINKSTATET_
#define _INDLINKSTATET_

//	Include files


// Library-specific constant definitions

// Library-specific type and variable definitions

typedef enum {LS_LINK_UP, LS_LINK_DOWN} IndLinkStateE;
typedef enum {LD_FULL_DUPLEX, LD_HALF_DUPLEX} IndLinkDuplexE;
typedef enum {SPD_10MB, SPD_100MB, SPD_1000MB} IndLinkSpeedE;

//======================================================================
// Type Name	:	ind_link_state_t
// Description	:	Represents a link state. Note that this is
//                      effectively a 'data only' object
//======================================================================
typedef struct
{
    IndLinkStateE       state;
    IndLinkDuplexE      duplex;
    IndLinkSpeedE       speed;
} ind_link_state_t;

#endif /* _INDLINKSTATET_ */

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#ifndef _INDMACADDRTT_
#define _INDMACADDRTT_

// Library-specific constant definitions
#define INDMACADDRLEN   6

// Class definition(s)

//======================================================================
// Type Name	:	ind_mac_addr_t
// Description	:	Class describing a MAC (Ethernet) address
//======================================================================

typedef struct {
    int         valid;
    UINT8       address[INDMACADDRLEN];
} ind_mac_addr_t;

static inline void IndMacAddr_setAddressValid(ind_mac_addr_t *pAddr) {
    pAddr->valid = 1;
}

static inline void IndMacAddr_clearAddressValid(ind_mac_addr_t *pAddr) {
    pAddr->valid = 0;
}

static inline void IndMacAddr_setAddressByte(ind_mac_addr_t *pAddr, unsigned int index, UINT8 byte) {
    pAddr->address[index] = byte;
}

static inline int IndMacAddr_isAddressValid(const ind_mac_addr_t *pAddr) {
    return pAddr->valid;
}

static inline int IndMacAddr_isEqual(const ind_mac_addr_t *pAddr1, const ind_mac_addr_t *pAddr2) {
    int         i;
    for (i = 0 ; i < INDMACADDRLEN ; ++i)
         if (pAddr1->address[i] != pAddr2->address[i])
              return 0;
    return 1;
}

static inline void IndMacAddr_load(ind_mac_addr_t *pAddr, UINT8 octAddr[INDMACADDRLEN]) {
    int         i;

    for (i = 0 ; i < INDMACADDRLEN ; ++i)
         pAddr->address[i] = octAddr[i];
}

static inline void IndMacAddr_get(ind_mac_addr_t *pAddr, UINT8 octAddr[INDMACADDRLEN]) {
    int         i;

    for (i = 0 ; i < INDMACADDRLEN ; ++i)
         octAddr[i] = pAddr->address[i];
}
#endif /* _INDMACADDRTT_ */


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#ifndef _INDLINKSTATST_
#define _INDLINKSTATST_

// Library-specific constant definitions

// Library-specific type and variable definitions
typedef UINT32 IndStatsTypeT;
typedef unsigned long long IndStatsLongTypeT;

// Class definition(s)

//======================================================================
// Type Name	:	ind_link_stats_t
// Description	:	Links statistics
//======================================================================

typedef struct
{
    // Note: The following items are the statistics themselves. They
    // probably shouldn't be public.
    IndStatsTypeT   rxFrames;           // Frames received by port
    IndStatsTypeT   rxBytes;            // Bytes received by port
    IndStatsTypeT   rxInterrupts;       // Receive interrupts processed by port
    IndStatsTypeT   rxCRCErrors;        // Packets received with CRC errors
    IndStatsTypeT   rxFrameErrors;      // Packets received with frame errors
    IndStatsTypeT   rxInternalErrors;   // Internal errors on receive side
    IndStatsTypeT   rxFrameTooLong;     // Frame too long
    IndStatsTypeT   rxResourceLoss;     // Detected RX loss due to lack
                                        // of resources. Each count may
                                        // represent multiple lost frames

    IndStatsTypeT   txFrames;           // Frames sent by port
    IndStatsTypeT   txBytes;            // Bytes transmitted by port

    IndStatsTypeT   txInterrupts;       // Transmit interrupts processed by port
    IndStatsTypeT   txInternalErrors;   // Errors detected during transmission
    IndStatsTypeT   txDeferred;         // Frames whose tx was deferred
    IndStatsTypeT   txSQETestErrors;    // SQE test errors
    IndStatsTypeT   txExcessiveDefer;   // Frames with excessive deferal
    IndStatsTypeT   txLateCollisions;   // Late TX collisions
    IndStatsTypeT   txCarrierSense;     // Carrier sensing errors
    IndStatsTypeT   txSingleCollision;  // Frames TX with single collision
    IndStatsTypeT   txMultipleCollision; // Frames TX with multiple collision

    IndStatsTypeT   genInterrupt;      // Total number of interrupts received
    IndStatsTypeT   genInternalErrors; // Internal errors
} ind_link_stats_t;

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static inline void ind_link_stats_t_clearStats(ind_link_stats_t *pStats) {
    pStats->rxFrames = 0;
    pStats->rxBytes = 0;
    pStats->rxInterrupts = 0;
    pStats->rxCRCErrors = 0;
    pStats->rxFrameErrors = 0;
    pStats->rxInternalErrors = 0;
    pStats->rxFrameTooLong = 0;
    pStats->rxResourceLoss = 0;

    pStats->txFrames = 0;
    pStats->txBytes = 0;
    pStats->txInterrupts = 0;
    pStats->txInternalErrors = 0;
    pStats->txDeferred = 0;
    pStats->txSQETestErrors = 0;
    pStats->txExcessiveDefer = 0;
    pStats->txLateCollisions = 0;
    pStats->txCarrierSense = 0;
    pStats->txSingleCollision = 0;
    pStats->txMultipleCollision = 0;

    pStats->genInterrupt = 0;
    pStats->genInternalErrors = 0;
}    

#endif /* _INDLINKSTATST_ */


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#ifndef _INDLINKSETUP_H_
#define _INDLINKSETUP_H_

// Library-specific type and variable definitions

typedef enum { REQ_100MB, REQ_10MB, REQ_1000MB, REQ_AUTO_SPEED } IndLinkSpeedReqE;
typedef enum { REQ_FULL, REQ_HALF, REQ_AUTO_DUPLEX } IndLinkDuplexReqE;
typedef enum { REQ_LINK_UP, REQ_LINK_DOWN } IndLinkStateReqE;

// Class definition(s)

//======================================================================
// Type Name	:	ind_link_setup_t
// Description	:	Represents a link state. Note that this is
//                      effectively a 'data only' object
//======================================================================
typedef struct
{
    IndLinkStateReqE    state;
    IndLinkDuplexReqE   duplex;
    IndLinkSpeedReqE    speed;
} ind_link_setup_t;
    
#endif /* _INDLINKSETUP_H_ */
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#ifndef _ETHPORTT_
#define _ETHPORTT_

// Class definition(s)
typedef struct eth_port_s
{
    // Port initialization and shutdown
    eth_result_e (*initializePort)(struct eth_port_s *pPort);

    // Start port.
    eth_result_e (*startPort)(struct eth_port_s *pPort);

    // Transmit a frame. If there is some problem that prevents the frame
    // from being transmitted then return the appropriate status - i.e. no
    // transmit descriptors available.
    //
    // In an error is discovered during transmission then pass it during the
    // TxDone callback (OsEventT)
    eth_result_e (*transmitFrame)(struct eth_port_s *pPort, os_tx_frame_t *theFrame);

    // Set and fetch the link parameters. The port will be given the link
    // parameters (via setLinkParameters) before it is expected to operate
    // correctly.
    eth_result_e (*setLinkParameters)(    struct eth_port_s *pPort, const ind_link_setup_t *newLinkSetup);
    eth_result_e (*getLinkParameters)(    struct eth_port_s *pPort, ind_link_setup_t *currentLinkSetup);
    
    // Get the ethernet statistics. Reading the statistics also clears the statistics.
    eth_result_e (*getLinkStatistics)(    struct eth_port_s *pPort, ind_link_stats_t *currentStats);

    // Get and set the MAC address information. When the port is initialised
    // it will use the permanent (ROM) address.
    //eth_result_e (*getPermanentMacAddress)( struct eth_port_s *pPort, ind_mac_addr_t *romAddr);
    eth_result_e (*getMacAddress)(        struct eth_port_s *pPort, ind_mac_addr_t *currentAddr);
    eth_result_e (*setMacAddress)(        struct eth_port_s *pPort, ind_mac_addr_t *newAddr);

    // Add or remove 'multicast' MAC addresses. Add ethernet addresses to
    // the driver so that we receive frames sent to those addresses.
    //
    // Note: For some drivers the multicast support will be implemented by
    // use of MAC hashing, so we may receive frames don't match any registered
    // multicast address.
    int (*getMulticastSlots)(struct eth_port_s *pPort);
    eth_result_e (*addMulticastAddr)(     struct eth_port_s *pPort, int index, ind_mac_addr_t *theAddr);
    eth_result_e (*deleteMulticastAddr)(  struct eth_port_s *pPort, int index, ind_mac_addr_t *theAddr);

    // Control of 'expanded' [multicast and promiscuous] receive modes.
    // Both are disabled by default.
    eth_result_e (*enableAllMulticastMode)(struct eth_port_s *pPort);
    eth_result_e (*disableAllMulticastMode)(struct eth_port_s *pPort);
    eth_result_e (*enablePromiscuousMode)(struct eth_port_s *pPort);
    eth_result_e (*disablePromiscuousMode)(struct eth_port_s *pPort);

    // Interface for the PHY device. The PHY driver operates as an
    // cooperatine but independent task.
    //
    // This is only one half of the PHY interface. The other half is
    // part of the PHY definition
    eth_result_e (*writePhyRegister)(     struct eth_port_s *pPort, unsigned int phy, unsigned int reg, UINT16 data);
    eth_result_e (*readPhyRegister)(      struct eth_port_s *pPort, unsigned int phy, unsigned int reg, UINT16 *data);

    // Notify the driver that the media state has changed.
    void (*notifyStateChange)(          struct eth_port_s *pPort, ind_link_state_t *newState);

    eth_result_e (*setGMIImacMode)(struct eth_port_s *pPort);
    eth_result_e (*setMIImacMode) (struct eth_port_s *pPort);
    eth_result_e (*setLinkDownSeq)(struct eth_port_s *pPort);
    eth_result_e (*macFlowControl)(struct eth_port_s *pPort, int state);  
                                       // state - enable or disable (0/1)

    // The port "instance" number, used to derive the MAC address from the
    // system base MAC address
    //unsigned int        instance;

} eth_port_t;

#endif /* _ETHPORTT_ */


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#ifndef _SRAPORT_H_
#define _SRAPORT_H_
// This structure holds all the Sierra EMAC driver data structures including
// the various queues by inclusion
typedef struct sra_port_s {
    eth_port_t  base;           // Base ethernet port. Must be the first
                                // thing in the structure so that we can
                                // 'cast' the Sierra Port to a generic port
                                //
                                // All the base ethernet functions will be
                                // called with the address of the base of
                                // the sra_port_t structure

    ind_link_setup_t       requestedState; // Requested link state
    ind_link_state_t       currentState;   // Current link state

    int                 isInitialized;  // Port initialized?
    int                 isStarted;      // Port started?
    int                 inRestart;      // Port in restart?

    ind_mac_addr_t         macAddr;        // Current MAC address

    int                 isPromiscuous;  // Promiscuous receive?
    int                 isAllMulticast; // All multicast receive?
    
    int                 interruptsDisabled;     // Ints currently disabled
    int                 instance;       // Port instance

    // Area to store CPU based statistics. The EMAC RMON counters hold
    // most of the stats
    ind_link_stats_t       stats;

    // Information related to AP setup
    unsigned char       apId;           // AP identifier
    /*--- ethConfig_t         apConfig;       // AP configuration data ---*/

} sra_port_t;

#endif /*--- #ifndef _SRAPORT_H_ ---*/

