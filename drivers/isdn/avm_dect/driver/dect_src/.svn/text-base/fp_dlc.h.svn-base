/****************************************************************************
*  Program/file: FP_DLC.C
*
*  Copyright (C) by RTX TELECOM A/S, Denmark.
*  These computer program listings and specifications, are the property of
*  RTX TELECOM A/S, Denmark and shall not be reproduced or copied or used in
*  whole or in part without written permission from RTX TELECOM A/S, Denmark.
*
*  Programmer: LHJ
*
*  MODULE: INFOSEEK
*  CONTROLLING DOCUMENT: ETS 300 175-4 and ETS 300 175-5
*  SYSTEM DEPENDENCIES:
*
*
*  DESCRIPTION: DLC and LCE layer in FP
*
*
*
*
*
****************************************************************************/

/****************************************************************************
*                                  PVCS info
*****************************************************************************

$Author:   LHJ1  $
$Date:   12 Feb 2003 12:16:20  $
$Revision:   1.17  $
$Modtime:   12 Feb 2003 11:23:18  $

*/


#ifndef FP_DLC_H
#define FP_DLC_H


#ifdef PROTOCOL_ADVANCED_CONNECTIONS
   #define SEGMENT_LENGTH    FpDlcPtr->bSegmentLength
#else
   #define SEGMENT_LENGTH    5
#endif


#define N250                        3
#define N250_EXTENDED               15
#define N300                        3
#define N300_NO_EMISSION            7
#define LCE01_TIMER_VALUE           5*T1_SEC      // 5 sec release timer
#define LCE02_TIMER_VALUE           105*T100_MS   // 10*T1_SEC   10 sec timer for partial release
#define LCE03_TIMER_VALUE           3*T1_SEC      // 3 sec page timer

#define DLC_04_TIMER_VALUE          2*T1_SEC

#define DLC_RESOLVER_TIMER_VALUE    8*T100_MS


// short paging format lce headers
#define LCE_HEAD_MIN_DELAY  0x08 | 0x04   // w, lce_header= MIN_DELAY
#define LCE_HEAD_NO_UPLANE  0x08 | 0x00   // w, lce_header= NO_UPLANE

// full paging format pt header bits and lce header
#define LCE_HEAD_LONG_SLOT  0x20 | LCE_HEAD_MIN_DELAY

// DLC and LCE Data structure

typedef enum
{
   FP_DLC_STATE_IDLE,
   FP_DLC_STATE_INCOMMING_PENDING,
   FP_DLC_STATE_INCOMMING_PENDING_PAGING,
   FP_DLC_STATE_PAGING,
   FP_DLC_STATE_ACTIVE,
   FP_DLC_STATE_RELEASE_PENDING
} ENUM8(FpDlcStateType);

typedef enum
{
    MAC_SUB_LAYER_STATE_IDLE,
    MAC_SUB_LAYER_STATE_DISCONNECT_REQUESTED,
    MAC_SUB_LAYER_STATE_PAGING_REQUEST_PENDING,
    MAC_SUB_LAYER_STATE_REPAGE
} ENUM8( MacSubLayerStateType);


#define FP_DLC_FLAGS_MAC_CO_DTR_IND       0x01
#define FP_DLC_FLAGS_PARTIAL_RELEASE      0x02
#ifdef PROTOCOL_CORRECT_PARTIAL_RELEASE
#define FP_DLC_FLAGS_CC_SETUP_PARTIAL_RELEASE  0x04
#define FP_DLC_FLAGS_MM_SETUP_PARTIAL_RELEASE  0x04
#endif
// LAPC Sequence variables.
#define FP_DLC_FLAGS_VS                   0x10
#define FP_DLC_FLAGS_VA                   0x20
#define FP_DLC_FLAGS_VR                   0x40

#define GET_VS(var) ((var>>4)&0x01)
#define GET_VA(var) ((var>>5)&0x01)
#define GET_VR(var) ((var>>6)&0x01)


// New Lc transmit queue.
typedef struct
{
   uint16 bLength;
   uint8  bNumberOfSegments;
   uint8  XDATA *DataPtr;
} ___linux_packed___ LcTransmitPtrType;


typedef struct
{
    FpDlcStateType          State;
    MacSubLayerStateType    MacSubLayerState;

    uint8 bFlags;

    // variables for mac layer with multi segment capabilities
    uint8 txCsSegmentQueueSize;
    uint8 txCsSegmentsPending;

   // Active instances.
   uint16 iActiveCcTi;        // 1 bit for each instance (TI).
   uint16 iActiveMmTi;

   // LC buffers
   uint8 bReceiveIndex;
   uint8 bBufferSize;
   uint8 XDATA *bReceivePtr;

   // for paging.
   uint8 lce_header;
   uint8 bRetrans;      // also used for dl.04 retrans.

   // Lc transmit buffer queue.
   LcTransmitPtrType LcQueuePtrArr[2];

   // LAPC transmit queue
   QueueRecord LapcQueue;

   // Queue for storing messages during release pending.
   QueueRecord LapcQueueReleasePending;

   // Queue for storing received frame with the More Data Bit set
   QueueRecord ReceiveQueue;

   // RR frame;
   #ifdef PROTOCOL_ADVANCED_CONNECTIONS
      uint8 bRrData[8];
   #else
      uint8 bRrData[5];
   #endif

   #ifdef PROTOCOL_ADVANCED_CONNECTIONS
      uint8 bSegmentLength;
   #endif
   uint8 bHandsetNo;

    FpMacCoDataIndType_Extension lastDataIndExt;
    uint8                        lastDataIndExtValid;
   uint8 bExtendedN250;          /* hg spezifisch hoeheren Retransmit erlauben (wg. Gigaset C1 Problem) */
} ___linux_packed___ FpDlcDataType;

extern FpDlcDataType XDATA FpDlcData[PROJCFG_FP_DLC_INSTANCES];
unsigned char DlGetHandsetNo (uint8 bMcei);
void DlSetHandsetNo (uint8 bMcei, uint8 bHandsetNo);
void DlSetN250 (uint8 bMcei, uint8 bExtendedRetransmit);

#endif














