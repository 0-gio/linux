/**
 * Copyright (C) 2006-2014 Ikanos Communications.
 * 
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * version 2 as published by the Free Software Foundation.
 *
 * File name    : atm.h
 * Author       : Vladimir Revzin
 * Version      : 1.0
 * Info         : This file contains definitions of types used at Rx ( Downstream Path )
 *                and at Tx ( Upstream Path ) by ATM AP
 * History      : 02/14/03 - Initial version
 *                02/18/03 Andy - Added #define
 */

#ifndef _APATMRXTX_H_
#define _APATMRXTX_H_
#include <sysconf.h>
#include "netpro/apipc.h"
#include <ethdriver/std_ap/apethconfig.h>

#ifdef ADSL_BONDING
#include "adslbonding.h"
#endif
											  // DMEM-to-SDRAM DMA need not be
#define DMEM_TO_SDRAM_DMA_ALIGNMENT     4     // aligned, but was needed for an
                                              // old version of the software
                                              // simulator

                                              // DMEM-to-UTOPIA DMA need to be
#define DMEM_TO_UTOPIA_DMA_ALIGNMENT    4     // 32-bit aligned

/* Constant definitons */
#ifndef ADSL_BONDING
#define MAX_VCC_IN_AP_MEM               6     // No. of VCC related entries in
                                              // internal  memory
#define MAX_VCC             NUM_NETPRO_ATM_VCC_SUPPORTED    // Max. no. of VCCs
#define MAX_PHY_PORTS                   1
#else
#define MAX_VCC_IN_AP_MEM               6 //4     // No. of VCC related entries in
                                              // internal  memory
#define MAX_VCC                         16    // Max. no. of VCCs
#define MAX_PHY_PORTS                   2
#define MAX_PHY_NUMBER                  6
#endif

#define MAX_CELLS_IN_BUF                32    // Max. no. of cells in a buffer

#define ATM_CELL_LEN                    48    // Length of ATM cell
#define ATM_HDR_LEN                     4     // Length of ATM Header without
                                              // HEC byte
#define ATM_PAYLOAD_OFFSET              4     // Offset of payload;
                                              // it's immediately after ATM header

#define ATM_RX_CELL_LEN                 (ATM_CELL_LEN + ATM_HDR_LEN)
#define ATM_RX_QUEUE_SIZE               4     // Number of cells in ATM rx queue

#define ATM_TX_CELL_LEN                 (ATM_CELL_LEN + ATM_HDR_LEN)

#define AAL5_PADDING                0x6A6A    // AAL5 padding

//#ifdef CONFIG_FUSIV_VX180
//#define MAX_CELLS_PER_QUEUE             1000  // max. # of cells in an VCC
//#else
#define MAX_CELLS_PER_QUEUE             1000  // max. # of cells in an VCC
//#endif
                                              // transmit queue

#define BUFFER_POINTER_LEN              4     // A buffer pointer from the BM AP
                                              // is 32-bit

#define MAX_AP_TO_HOST_INT              16    // max. # of interrupt types
                                              // from the ATM AP to the host

/* Mask for fields in pFlowID, in AP buffer pre-header egressList */
#define	FLOWID_QOS_PRIORITY_MASK    0xE000
#define FLOWID_CONN_ID_MASK         0x1FE0    // mask for VCC #
#define FLOWID_ENCAP_ID_MASK        0x001F    // mask for encapsulation ID
#define FLOWID_NOTIFY_FRAME_STATUS_BIT    14  // frame accepted for tx
                                              // indication bit
#define FLOWID_CLP_INDICATOR_BIT          15  // CLP indication bit
#define FLOWID_CLP_INDICATOR_MASK         0x8000  // CLP indication mask

/* Type definitons */

/*************** Receive ( Downstream ) direction *************/

// *** Below should be definitions fo each field of Chan Status and rx Status registers
// *** Here should be definitions fo each field of Chan Status and rx Status registers
// *** Above should be definitions fo each field of Chan Status and rx Status registers

/* The structure represents Atm cell in Rx direction.
 * This type contains additional 4 bytes which represent Rx Channel status
 */
typedef struct atmRxCell_s
{
#define RX_CELL_STATUS_INFO_SIZE  4         // two 16-bit word of status
    unsigned short      utp_rx_chan_status; // copy of value in channel register
    unsigned short      utp_rx_status;      // copy of value in status register

    char                data[ATM_RX_CELL_LEN];  // 4 bytes header and 48 bytes of data
}atmRxCell_t;

#if 1	//CACHE::
// Important for CACHE WRITE BACK MODE
// Below definitions are created to have all entries on different cache lines
// In this case a situation when Host and AP are updating elements of different structures
// on the SAME cache line and Host is doing cache flush will be resolved properly
// WITHOUT AP portion data loss.

#ifdef AP_ASSEMBLER
    #define ATMRXCELL_PADDING_TILL_CLINE       (CACHE_LINE_SIZE - (sizeof typedef atmRxCell_t & (CACHE_LINE_SIZE - 1)))
#else
    #define ATMRXCELL_PADDING_TILL_CLINE       (CACHE_LINE_SIZE - (sizeof(atmRxCell_t) & (CACHE_LINE_SIZE - 1)))
#endif

typedef struct atmRxCell_s_chaligned
{
        atmRxCell_t     atmRxCellMain;
        unsigned char   reserved[ATMRXCELL_PADDING_TILL_CLINE];
} atmRxCell_t_chaligned __attribute__((aligned(CACHE_LINE_SIZE)));

#ifdef AP_ASSEMBLER
assert (sizeof typedef atmRxCell_t_chaligned & (CACHE_LINE_SIZE - 1)), 0
#else
//assert (0 == (sizeof(atmRxCell_t_chaligned) & (CACHE_LINE_SIZE - 1)));
#endif
#endif		//CACHE::
/* The structure that represents Atm Rx Queue Control Information
 */
typedef struct atmRxQueueCtrl_s
{
    unsigned char       rdIndex;            // Range : 0 .. Max size - 1
    unsigned char       wrIndex;            // Range : 0 .. Max size - 1
    unsigned char       maxSize;            // value : ATM_RX_QUEUE_SIZE
#define MAX_ATM_RX_Q_SIZE    4              // maximum number of cells in
                                            // ATM rx queue
    unsigned char       reserve;            //
}atmRxQueueCtrl_t;

/* The structure representing control information about memory addressing
 * in SDRAM where received cells are transfered from ATM rx queue (DMem).
 * Each of the 64 channels will have 1 structure.
 */
typedef struct atmRxVCCBufferCtrl_s
{
    unsigned int        pBuf;               // address of the buffer where all
                                            // cells are collected for re-
                                            // assembly. One buffer contains a
                                            // max of 32 cells. For larger
                                            // frames, data is transferred into
                                            // a chain of buffers, using the
                                            // "next pointer" field in the
                                            // preheader
	// RVRV Next 2 elements are no needed as we do not support chained clusters
	// They will be removed in the future for both non-bonding and bonding cases
#if !(defined ADSL_BONDING) && !(defined ATMAP_OPTIMIZED_CODE)
    unsigned int        p2ndBuf;            // points to the 2nd buffer, if a
                                            // buffer chain is used
    unsigned int        pCurrBuf;           // points to current buffer
#endif
    unsigned short      shift_CurrWrOffset; // offset to current write location
#define BYTESHIFT_MASK      0xF000          // bit 12-15: bytes shifted for alignment
#define CURRWROFFSET_MASK   0x0FFF          // bit 0-11: current write offset

    unsigned char       vccEncapMode;       // bit 0-2: encapsulation and operation
                                            // bit 4-7: mode, VPN
#define VCC_MODE_UNDEFINED  0x00
#define VCC_MODE_BRIDGED    0x01
#define VCC_MODE_ROUTED     0x02
#define VCC_MODE_MASK       0x07            // mask for mode (route or bridge)
#define VCC_MODE_VPN_BIT    3               // bit 3: 0 - no VPN
                                            //        1 - VPN enabled
#define VCC_ENCP_UNDEFINED  0x00            // undefined encapsulation
#define VCC_ENCP_LLC        0x10            // LLC
#define VCC_ENCP_LLC_FCS    0x20            // LLC with FCS
#define VCC_ENCP_VC_MUX     0x30            // VC Mux
#define VCC_ENCP_MASK       0xF0            // mask for encapsualtion

    unsigned char       encapID;            // encapsulation ID

    unsigned short      numCells;           // number of cells in this AAL5 PDU

}atmRxVCCBufferCtrl_t;



/*************** Transmit ( Upstream ) direction  *************/

typedef struct phybandwidth_s
{
    unsigned short      cellBandwidth;       // bandwidth for a specific PHY (cells / unit time)
    unsigned short      cellBandwidthRemain; // remaining bandwidth for this PHY
} phyBandwidth_t;

/* The structure represents ATM cell in Tx direction.
 */
typedef struct atmTxCell_s
{
    unsigned short      utp_tx_ctrl_info1;  // Information contains Chan Id, Last cell, etc.
    unsigned short      utp_tx_ctrl_info2;  //

    char                data[ATM_TX_CELL_LEN];  // 4 bytes header and 48 bytes of data
}atmTxCell_t;

/* The structure that represents ATM Tx Queue Control Information
 */
typedef struct atmTxQueueCtrl_s
{
    unsigned char       rdIndex;            // Range : 0 .. Max size - 1
    unsigned char       wrIndex;            // Range : 0 .. Max size - 1
    unsigned char       maxSize;            // value : ATM_RX_QUEUE_SIZE
	//RVRV Next element will be the part of this structure for both solutions
#if (defined ADSL_BONDING) || (defined ATMAP_OPTIMIZED_CODE)
    unsigned char       numCells;           // Range : 0 .. Max size
#endif
#define ATM_TX_QUEUE_SIZE               4   // Number of cells in ATM tx queue
}atmTxQueueCtrl_t;

/* The structure that represents Control information of one particular VCC queue in Tx direction
 * VC queue will contain pointers to ATM cells. (The first MAX_VCC_IN_AP_MEM
 * structures are placed in internal memory, with the remaning
 * MAX_VCC - MAX_VCC_IN_AP_MEM in the slave memory.)
 */
#define QUEUE_PTR_MSW       0   /* -- Do not change this position -- */
#define QUEUE_PTR_LSW       2   /* -- Do not change this position -- */
#define READ_INDEX          4
#define WRITE_INDEX         6
#define MAX_QUEUE_SIZE      8
#define NUM_CELL            10
#define NUM_CELL_TO_TX      12
#define SIZEOF_RDINDEX      2               // size of read index
#define SIZEOF_WRINDEX      2               // size of write index
typedef struct atmTxVCCQueueCtrl_s
{
    unsigned short      pMSWDataQueue;      // Start Address of Queue of pointers to Atm cells
    unsigned short      pLSWDataQueue;
    unsigned short      rdIndex;            // index of Last read cell from Queue of pointers
                                            // Range : 0 .. Max size of this queue
    unsigned short      wrIndex;            // index of Next cell to be written in Queue of pointers
                                            // Range : 0 .. Max size of this queue
    unsigned short      maxQueueSize;       // Maximum number of cells in queue
                                            // ( defined dynamically according to Traffic parameters )
    unsigned char       GCRA_phyPort;       // bit 7: 1- do GCRA; 0- no GCRA
                                            // bit 0-6: PHY port # to tx to
#define PHY_NUM_MASK    0x7F

	// RVRV Next element will be used for both non-bonding and bonding applications
#if (defined ADSL_BONDING) || (defined ATMAP_OPTIMIZED_CODE)
    unsigned char       serviceType;        /* traffic service category */
#endif
}atmTxVCCQueueCtrl_t;

/* OAM tx queue */
typedef struct oamTxQueueCtrl_s
{
    unsigned int        pDataQueue;         // Start Address of Queue of pointers to OAM cells
    unsigned char       rdIndex;            // Index of Last read cell from Queue of pointers
                                            // Range : 0 .. Max size of this queue
    unsigned char       wrIndex;            // Index of Next cell to be written in Queue of pointers
                                            // Range : 0 .. Max size of this queue
#define MAX_OAM_QUEUE_SIZE   64
    unsigned char       maxQueueSize;       // Maximum number of cells in queue
                                            // (defined dynamically according to Traffic parameters)
    unsigned char       oamDoTxNow;         // 1: allow OAM cell transmission
                                            // 0: don't schedule OAM cell
}oamTxQueueCtrl_t;


typedef struct vccBandwidth_s
{
    unsigned short      numCells;           // Current number of cells in the queue
    unsigned short      cellBandwidth;      // Maximum number of cells transmitable in a time period
    unsigned short      cellBandwidthRemain;// Remaining bandwidth (cells) in current time period
#if defined(MINIMUM_CELL_RATE_UBR_PLUS) && MINIMUM_CELL_RATE_UBR_PLUS
    unsigned short      minCellBandwidth;      // Minimum number of cells transmitable in a time period (MCR for UBRplus only)
    unsigned short      minCellBandwidthRemain;// Remaining minimum bandwidth (cells) in current time period(MCR for UBRplus only)
#endif
    unsigned short      pcrCellBandwidth;      // PCR for VBR  
    unsigned short      pcrCellBandwidthRemain;// Remaining PCR in current time period
} vccBandwidth_t;


typedef struct atmTxVCCQueue_s
{
    unsigned short      pSegmentMSW;      // pointer to 48-byte segment (MSW)
    unsigned short      pSegmentLSW;      // pointer to 48-byte segment (LSW)
    unsigned char       segmentLength;    // length of this segment
#define ATM_SPEED_TEST_PKT_BIT         0
    unsigned char       flags1;           // 0th bit set, it is speed test packet.  
    unsigned short      offsetBufHdr;     // bit 15: last cell indicator
                                          // bit 0-14: offset to buffer header
#define BUF_HDR_OFFSET_MASK    0x3FFF
#define NOTIFY_HOST_IND_BIT    14         // notify host when this frame is sent
#define LAST_CELL_IND_BIT      15
#define SEGMENT_LENGTH_MASK    0x7F       /* 0:6 ---> Segment Length, 7:CLP Marking*/
} atmTxVCCQueue_t;

/* Bitmaps indicating the VCC tx queues with cells pending transmission
 */
#define NUM_BITMAP_WORDS      4                   // 64 bits; 1 bit per queue

typedef struct trafbitmap_s
{
     unsigned short classCBR[NUM_BITMAP_WORDS];    // queues of CBR class
     unsigned short classRTVBR[NUM_BITMAP_WORDS];  // queues of rtVBR class
     unsigned short classNRTVBR[NUM_BITMAP_WORDS]; // queues of nrtVBR class
#if PCR_LIMIT_IN_UBR  // PCR-limited UBR implementation
     unsigned short classUBRPCR[NUM_BITMAP_WORDS]; // queues of UBRpcr class
#endif
} trafBitmap_t;

/* UBR class requires special handling- no CAC for this traffic class so, it's
 * possible to specify more bandwidth than available
 */
typedef struct ubrtrafbitmap_s
{
     unsigned short classUBR[NUM_BITMAP_WORDS];    // queues of UBR class
} ubrTrafBitmap_t;

/* The structure represents Traffic conformance parameters ( used by GCRA )
 * Array of this type should be placed into Local memory
 */

/* ATM traffic service category */
#define ATMAP_CLASS_CBR        0
#define ATMAP_CLASS_RTVBR      1
#define ATMAP_CLASS_NRTVBR     2
#define ATMAP_CLASS_UBR_PCR    3
#define ATMAP_CLASS_ABR        4
#define ATMAP_CLASS_GFR        5
#define ATMAP_CLASS_UBR_PLUS   (0x10 + ATMAP_CLASS_UBR_PCR)

#define ATMAP_CLASS_UBR_RR_PCR (0x11 + ATMAP_CLASS_UBR_PCR)  /* These UBRs will operate on Round Robin mode*/         

 /* Per-VC GCRA-related parameters */
// #define GCRA_FIRSTTIME         0
// #define GCRA_SERVICETYPE       1
// #define GCRA_PCRBUCKETDEPTH    2
// #define GCRA_SCRBUCKETDEPTH    6
// #define GCRA_LCT               10
// #define GCRA_PCRBUCKETCONTENT  14
// #define GCRA_SCRBUCKETCONTENT  18
// #define GCRA_CELLTIMEPCR       22
// #define GCRA_CELLTIMESCR       26
typedef struct atmTrafConform_s
{
    char            firstTime;              /* is this the first cell ? */
    char            serviceType;            /* traffice service category */
    unsigned short  bucketDepthPCR;         /* PCR bucket depth */
    unsigned short  bucketDepthSCR;         /* SCR bucket depth */
    unsigned short  lastConformanceTime;    /* last conformace time */
    unsigned short  bucketContentPCR;       /* PCR bucket content */
    unsigned short  bucketContentSCR;       /* SCR bucket content */
    unsigned short  cellTimePCR;            /* PCR cell time */
    unsigned short  cellTimeSCR;            /* SCR cell time */

}atmTrafConform_t;

#if 1   //CACHE::
// Important for CACHE WRITE BACK MODE
// Below definitions are created to have all entries on different cache lines
// In this case a situation when Host and AP are updating elements of different structures
// on the SAME cache line and Host is doing cache flush will be resolved properly
// WITHOUT AP portion data loss.

#ifdef AP_ASSEMBLER
    #define ATMTRAFCNFRM_PADDING_TILL_CLINE       (CACHE_LINE_SIZE - (sizeof typedef atmTrafConform_t & (CACHE_LINE_SIZE - 1)))
#else
    #define ATMTRAFCNFRM_PADDING_TILL_CLINE       (CACHE_LINE_SIZE - (sizeof(atmTrafConform_t) & (CACHE_LINE_SIZE - 1)))
#endif

typedef struct atmTrafConform_s_chaligned
{
        atmTrafConform_t     atmTrafConformMain;
        unsigned char   reserved[ATMTRAFCNFRM_PADDING_TILL_CLINE];
} atmTrafConform_t_chaligned __attribute__((aligned(CACHE_LINE_SIZE)));

#ifdef AP_ASSEMBLER
assert (sizeof typedef atmTrafConform_t_chaligned & (CACHE_LINE_SIZE - 1)), 0
#else
//assert (0 == (sizeof(atmTrafConform_t_chaligned) & (CACHE_LINE_SIZE - 1)));
#endif
#endif          //CACHE::

#if 0  /* Old */
/* VCC information block */
typedef struct vccinfo_s
{
    unsigned char   vccEncapMode;           /* encapsulation and operation mode,
                                             * VPN */
#define VCC_MODE_UNDEFINED  0
#define VCC_MODE_BRIDGED    1               /* bit 0-1: 0-127 */
#define VCC_MODE_ROUTED     2

#define VCC_MODE_VPN_BIT    3               /* bit 3: 0 - no VPN */
                                            /*        1 - VPN enabled */

#define VCC_ENCP_UNDEFINED  4               /* undefined encapsulation */
#define VCC_ENCP_LLC        5               /* LLC */
#define VCC_ENCP_LLC_FCS    6               /* LLC with FCS */
#define VCC_ENCP_VC_MUX     7               /* VC Mux */

} vccInfoBlk_t;
#endif /* Old */
#if defined(IS_VX185) && IS_VX185
#define VX185_STATISTICS	1
#endif
#define NUM_SUPPORTED_VC_STATS				2
#if (NUM_SUPPORTED_VC_STATS > 4)
Number of VC supported STATS CAN NOT BE MORE THAN 4
#endif

// ATM cell statistics
typedef struct atmStatistics_s
{
    unsigned int    atmCellTx;              /* cells tx to UTOPIA */
    unsigned int    atmCellRx;              /* cells rx from UTOPIA */
    unsigned int    aal5PduTx;              /* AAL5 PDUs rx from input queue */
    unsigned int    aal5PduRx;              /* AAL5 PDUs sent to BM AP */
    unsigned int    aal5PduTxDiscard;       /* AAL5 PDUs discarded (tx) */
    unsigned int    aal5PduRxDiscard;       /* AAL5 PDUs discarded (rx) */
    unsigned int    oamCellRx;              /* OAM cells received */
#ifndef ADSL_BONDING   //RVRV It should be "if GCRA_ENABLE" in final implementation
    unsigned int    atmCellFailGcra;        /* non-conforming discarded */
#endif
#ifdef ADSL_BONDING
    unsigned int    asmCellRx;              /* ASM cells received */
                       /* DS:cells DMAed to reorder buff from atmRxQ */
    unsigned int    atm2ReorderBuff;
#endif
    unsigned int    aal5BytesTx;            /* Number of DATA bytes transmitted to UTOPIA i/f */
    unsigned int    aal5BytesRx;            /* Number of DATA bytes received from UTOPIA i/f */
    unsigned int    aal5CRCRxDiscard;       /* AAL5 RX PDUs discarded due to CRC error */
    unsigned int    aal5LenRxDiscard;       /* AAL5 RX PDUs discarded due to Length error: Short and Oversize total */
    unsigned int    aal5ShortLenRxDiscard;  /* AAL5 RX PDUs discarded due to Short Length error */
    unsigned int    aal5OversizeLenRxDiscard;  /* AAL5 RX PDUs discarded due to Oversize Length error */

    unsigned int    aal5VccRxPackets[NUM_SUPPORTED_VC_STATS];  /* Counts rx packets for differrent VCCs */
    unsigned int    aal5VccRxBytes[NUM_SUPPORTED_VC_STATS];    /* Counts rx bytes for differrent VCCs */

#if defined(VX185_STATISTICS) && VX185_STATISTICS /* Variable name describes the type of stats */
    unsigned int       atmPktInpQDeqCnt;
    unsigned int       atmInpQFullDropCnt;
    unsigned int       atmQFullDropCnt;
    unsigned int       atmPktLMDeqCnt;
    unsigned int       atmRxPktCnt;
    unsigned int       atmTxPktCnt;
    unsigned int       atmRxPhyErrCnt;
    unsigned int       atmPktBlkCnt;
    unsigned int       crcErrCnt;
    unsigned int       pktCnt2PortLogic;
    unsigned int       pktCntRxPortLogic;
    unsigned int       atmTxUrunCnt;
    unsigned int       atmPktLMEnqCnt;
#endif

#if defined(IS_VX185) && IS_VX185
    apWfqStatInfo_t     wfqStat;        // WFQ Statistics
#endif
} atmStatistics_t;


// ATM AP configuration block
typedef struct atmConfigBlk_s
{
#ifndef ADSL_BONDING   //RVRV It should be "if GCRA_ENABLE" in final implementation
    /* Pointer to GCRA table in fast RAM */
    unsigned short  pGcraTableMsw;
    unsigned short  pGcraTableLsw;
#endif

    /* ATM AP's input queue address */
    unsigned int    pATMInputQ;

    //RVRV - Array may be substituted by constants and it will save DMem
#ifndef ADSL_BONDING
    /* BM AP's input queues */
    unsigned int    pBMInputQ[2];
#endif

    /* OAM transmit queue address */
    unsigned int    pOamTxQueue;

    //RVRV - Array may be substituted by constants and it will save DMem
#ifndef ADSL_BONDING
    /* BM AP's output queues */
    unsigned int    pBMOutputQ[2];
#endif

#ifdef ADSL_BONDING
	/* ASM transmit queue address */
    unsigned int    pAsmTxQueue;
#endif

    /* Pointer to the part of the tx VCC control block that resides
     * in the slave memory */
    unsigned int    pVCCTxControlBlock;

    /* Pointer to the part of the rx VCC control block that resides
     * in the slave memeory */
    unsigned int    pVCCRxControlBlock;

    unsigned int    pVCCTxQueue;

#define OAM_IPC_Q_NUM                               0
#define TX_DONE_IPC_Q_NUM                           1

#ifdef ADSL_BONDING
#define AP_ATM_Q_TO_HOST                            3
#define ASM_IPC_Q_NUM                               2
#else
#define AP_ATM_Q_TO_HOST                            2
#endif

	/* Array of queue state specifiers */
    apQueueSpec_t       cpuQueueSpec[AP_ATM_Q_TO_HOST];

    /* Pointer to array of queue states. These are in external memory as they
     * are referred to by both the AP and the host
    */
    apQueueState_t      (*pCpuQueueState)[AP_ATM_Q_TO_HOST];

//#ifdef AREAD_DEBUG
	/* Address of data block in SDRAM for data exchange */
    apSysConfig_t       sys;
//#endif

    /* Max no. of cells transmitable per timer tick */
    unsigned short    cellRatePerTimerTick;
#if defined(IS_VX185) && IS_VX185
    unsigned short    timer_ticks_per_period;
#endif
#ifdef ADSL_BONDING
    bondingConfigBlk_t   bondingInfoStruct;
#endif

#if defined(IS_VX185) && IS_VX185
    // hardware IPQoS scheduler configuration
    apEthConfig_t       eth;
#endif
} atmConfigBlk_t;

#if 1	//CACHE::
// Important for CACHE WRITE BACK MODE
// Below definitions are created to have all entries on different cache lines
// In this case a situation when Host and AP are updating elements of different structures
// on the SAME cache line and Host is doing cache flush will be resolved properly
// WITHOUT AP portion data loss.

#ifdef AP_ASSEMBLER
    #define ATMCONFIG_PADDING_TILL_CLINE       (CACHE_LINE_SIZE - (sizeof typedef atmConfigBlk_t & (CACHE_LINE_SIZE - 1)))
#else
    #define ATMCONFIG_PADDING_TILL_CLINE       (CACHE_LINE_SIZE - (sizeof(atmConfigBlk_t) & (CACHE_LINE_SIZE - 1)))
#endif

typedef struct atmConfigBlk_s_chaligned
{
        atmConfigBlk_t     atmConfigBlkMain;
        unsigned char   reserved[ATMCONFIG_PADDING_TILL_CLINE];
} atmConfigBlk_t_chaligned __attribute__((aligned(CACHE_LINE_SIZE)));

#ifdef AP_ASSEMBLER
assert (sizeof typedef atmConfigBlk_t_chaligned & (CACHE_LINE_SIZE - 1)), 0
#else
//assert (0 == (sizeof(atmConfigBlk_t_chaligned) & (CACHE_LINE_SIZE - 1)));
#endif
#endif		//CACHE::


typedef struct atmConfigVccParams_s
{

  unsigned short 	cellRate;
  unsigned short  	index;
  unsigned short 	minCellRate;
  unsigned short 	maxCellRate;
  unsigned short 	MBSCount_BT;/*  BT = (MBS-1)*(SCRTime - PCRTime); MBSCount_BT = BT/TIMER_PERIOD */

}atmConfigVccParams_t;

#if 1	//CACHE::
// Important for CACHE WRITE BACK MODE
// Below definitions are created to have all entries on different cache lines
// In this case a situation when Host and AP are updating elements of different structures
// on the SAME cache line and Host is doing cache flush will be resolved properly
// WITHOUT AP portion data loss.

#ifdef AP_ASSEMBLER
    #define ATMVCCPARAMS_PADDING_TILL_CLINE       (CACHE_LINE_SIZE - (sizeof typedef atmConfigVccParams_t & (CACHE_LINE_SIZE - 1)))
#else
    #define ATMVCCPARAMS_PADDING_TILL_CLINE       (CACHE_LINE_SIZE - (sizeof(atmConfigVccParams_t) & (CACHE_LINE_SIZE - 1)))
#endif

typedef struct atmConfigVccParams_s_chaligned
{
        atmConfigVccParams_t     atmConfigVccParamsMain;
        unsigned char   reserved[ATMVCCPARAMS_PADDING_TILL_CLINE];
} atmConfigVccParams_t_chaligned __attribute__((aligned(CACHE_LINE_SIZE)));

#ifdef AP_ASSEMBLER
assert (sizeof typedef atmConfigVccParams_t_chaligned & (CACHE_LINE_SIZE - 1)), 0
#else
//assert (0 == (sizeof(atmConfigVccParams_t_chaligned) & (CACHE_LINE_SIZE - 1)));
#endif
#endif		//CACHE::


                                        // AP timer tick / 250-us
                                        // 100 Mhz system clock =
                                        //                 100 ticks/us
                                        // APU clock is 2X system clock
                                        // APU timer set to scaling factor of 16
#ifndef ADSL_BONDING
#define TIMER_PERIOD                    250         // in microseconds
#else
#define TIMER_PERIOD                    100         // in microseconds
#define UPDATE_PERIOD_MULTIPLIER        3           // to create period of 300 microseconds
#endif

#if defined(IS_VX185) && IS_VX185
#define TIMER_TICKS_PER_PERIOD          (500 * TIMER_PERIOD) / 16
#define VX183_TIMER_TICKS_PER_PERIOD    (400 * TIMER_PERIOD) / 16
#elif defined(IS_VX180) && IS_VX180
#define TIMER_TICKS_PER_PERIOD          (333 * TIMER_PERIOD) / 16
#else
#define TIMER_TICKS_PER_PERIOD          (100 * 2 * TIMER_PERIOD) / 16
#endif

// Number representing one cell
#if defined(ADSL) && ADSL
#define ONE_CELL                        (1000000 / TIMER_PERIOD)    // DSL
#else
// Allow for higher tx thourghput but lower traffic shaping accuracy
#define ONE_CELL                        1                           // OC-3
#endif

// Host-to-AP control events
#define NEW_VCC_EVENT_BIT               9           // setup a new VCC
#define NEW_VCC_EVENT_VAL               (1 << NEW_VCC_EVENT_BIT)

#define OAM_EVENT_BIT                   3           // send an OAM cell
#define OAM_EVENT_VAL                   (1 << OAM_EVENT_BIT)

#define LINK_UP_EVENT_BIT               AP_LOW_BW_LATENCY_FIX_EVENT_BIT           // link related info
#define LINK_UP_EVENT_VAL               (1 << LINK_UP_EVENT_BIT)

#define SET_ENCAP_EVENT_BIT             5     // set rx encapsulation for a VCC
#define SET_ENCAP_EVENT_VAL             (1 << SET_ENCAP_EVENT_BIT)

#define AP_SHUT_DOWN_EVENT_BIT          7     // Clean up of ATM AP
#define AP_SHUT_DOWN_EVENT_VAL          (1 << AP_SHUT_DOWN_EVENT_BIT)

#define SET_IPQOS_CONFIG_EVENT_BIT      12 
#define SET_IPQOS_CONFIG_EVENT_VAL      (1 << SET_IPQOS_CONFIG_EVENT_BIT)

// AP-to-host IPC queue ID
#define IPC_Q_OAM_EVENT_BIT             0
#define IPC_Q_OAM_EVENT_VAL             IPC_Q_OAM_EVENT_BIT

#define IPC_Q_NOTIFICATION_EVENT_BIT    1
#define IPC_Q_NOTIFICATION_EVENT_VAL    IPC_Q_NOTIFICATION_EVENT_BIT

#ifdef ADSL_BONDING
#define VCC_FOR_REMOVAL                 0
#define BONDING_VCC_EVENT_BIT           7     // setup/remove bonded VCC
#define BONDING_VCC_EVENT_VAL           (1 << BONDING_VCC_EVENT_BIT)
#endif
#define IPC_Q_OAM_QUEUE_FULL_EVENT_BIT  11      // Queue to CPU is full

#define ADI_IPOA_MODULE   1
#define ADI_BR2684_MODULE 2
#define ADI_PPPOE_MODULE  3
#define ADI_PPPOA_MODULE  4
#define ADI_PPPOE_RELAY_MODULE  5
#endif /* _APATMRXTX_H_ */
