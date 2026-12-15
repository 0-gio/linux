/****************************************************************************
*  Program/file: FP_CSF.C
*
*  Copyright (C) by RTX TELECOM A/S, Denmark.
*  These computer program listings and specifications, are the property of
*  RTX TELECOM A/S, Denmark and shall not be reproduced or copied or used in
*  whole or in part without written permission from RTX TELECOM A/S, Denmark.
*
*  Programmer: LHJ
*
*  MODULE: MACFP
*  CONTROLLING DOCUMENT:
*  SYSTEM DEPENDENCIES:
*
*
*  DESCRIPTION: Mac state machine.
*
*
*
*
*
****************************************************************************/

/****************************************************************************
*                                  PVCS info
*****************************************************************************

$Author:   lhj  $
$Date:   22 Nov 2005 21:19:56  $
$Revision:   1.5  $
$Modtime:   22 Nov 2005 20:37:36  $

*/


#ifndef FP_CSF_H
#define FP_CSF_H

extern void FpCcfTaskInit(void);
#ifdef CPU_8051
extern void FpCcfTask(void);
#else
extern void FpCcfTask(uint8 *MailPtr, uint16 MailLength);
#endif

#define CSF_START_MODE_OFF        0
#define CSF_START_MODE_FIXED_PART 1
#ifdef ANALYZER_MODE_FEATURE
#define CSF_START_MODE_REPEATER   2
#define CSF_START_MODE_ANALYZER   3
#endif

extern uint8 CsfStartMode;

// Max time before timeout in a handover request 3 sec.
#define T202 300*T10_MS

extern uint8 XDATA rfpi[5];
extern uint8 XDATA fmid[2];                       // Fixed Mac ID, equals 12 LSB of RFPI, aligned left


// Flags.
#define CCF_FLAGS_CS_RX                0x01     // Don't change the value.
#define CCF_FLAGS_CS_TX                0x02
#define CCF_FLAGS_ENCRYPTION_ACTIVE    0x10
#define CCF_FLAGS_UNMUTE               0x20
#ifdef PROTOCOL_SUSPEND_CONNECTION
#define CCF_FLAGS_SUSPEND_CONNECTION   0x40
#endif
#define CCF_FLAGS_TESTMODE             0x40
#define CCF_FLAGS_MUTE_INITIALLY       0x80

// The states in the CCF state machine.
typedef enum
{
   STATE_CCF_UNUSED,
   STATE_CCF_ACTIVE,
   STATE_CCF_HANDOVER
} state_CcfStateType;

#ifdef PROTOCOL_ADVANCED_CONNECTIONS
typedef struct
{
   uint8 bNumberOfSegments;
   uint8 *bDataPtr;
} CfDataType;
#endif
/*
#define DLC_ACC_OPERATION_FLAGS_NONE                        0
#define DLC_ACC_OPERATION_FLAG_Q1_ACK_REQUESTED             0x01
*/
#define MAX_CS_SEGMENT_QUEUE_SIZE                           14        
#define MAX_CS_SEGMENT_SIZE                                 5

#define DLC_ACC_SEQUENCE_NUMBER_MODULO                      0x0F

#define DLC_ACC_FIRST_TRANSPORTED_SEQUENCE_NUMBER_MASK      0x0F
#define DLC_ACC_FIRST_UNACKNOWLEDGED_SEQUENCE_NUMBER_MASK   0xF0

#define CDATA_FLAGS_NONE                                    0
#define CDATA_FLAG_TX_CS_AFIELD_USED                        0x01
/*
#define CDATA_FLAG_Q1_ACK_REQUESTED                         0x02
#define CDATA_FLAG_Q1_ACK_ACTIVE                            0x04
*/

typedef struct
{
   uint8 bCsSegment[MAX_CS_SEGMENT_QUEUE_SIZE*MAX_CS_SEGMENT_SIZE];
   uint8 txCsSegmentsPending;
   uint8 txCsSegmentsInSendProgress;
   uint8 txNs;
   uint8 rxNr;
   uint8 flags;
#ifdef PROTOCOL_ADVANCED_CONNECTIONS
   CfDataType CfData;
#endif
} CDataType;

#ifdef USE_DECT_MONITOR
#define N_RSSI_SHIFTS 4
#define RSSI_INIT 0xffff
#define GET_REAL_RSSI( v ) (( unsigned char )(( v >> N_RSSI_SHIFTS ) & 0x3f ))

#define HOLD_CNT_RESET      (255)
typedef struct 
{
    uint8 peak;
    uint8 hold_cnt;
} monitor_carrier_interference_t;
#endif


typedef struct _FpCcfDataType
{
   state_CcfStateType State;
   uint8              bCcfFlags;
   CDataType          CData;
   
   uint8 bSlot;
   uint8 bCarrier;
   uint8 bHandoverSlot;
   uint8 bHandoverCarrier;
   uint8 bQuality;
   #ifdef PROTOCOL_DUAL_SLOT_DIVERSITY
      uint8 bHandoverQuality;
      uint8 KeepDualSlot;
   #endif

   #ifdef CONNECTION_HANDOVER_SUPPORT
      uint8 bConnectionHandoverSlot;
   #endif

#ifdef USE_DECT_MONITOR
   uint16 rssi_avg_rx;      /* 16 * 10 ms gemittelter RSSI */ 
   uint16 a_crc_err;
   uint16 x_crc_err;
   uint16 z_crc_err;
   uint16 q1_err;
   uint16 q2_err;
   uint16 rx_bframe;
   uint16 handover;
   uint16 slide_err;
   uint16 sync_err;
   uint16 rel_duration;
   uint16 testmode_pattern;
   uint32 bit_err;
   uint32 abs_duration;
#endif
   uint16 T218timer;        /* slot change full -> long (bearer handover) */
   uint8  bPrevSlot;

   // multi bearer support
   uint16 extendedPcmSlotMask;
   uint16 extendedPcmSlotMaskInUse;
   uint8  extendedPcmSlotNumberAndAttributes;
   uint8  extendedPcmServiceType;

#ifdef ULE_FEATURE
   uint8  lastUleData[40];
#endif // ifdef ULE_FEATURE
} FpCcfDataType;

extern FpCcfDataType XDATA FpCcfData[PROJCFG_FP_CCF_INSTANCES];

typedef struct
{
  PrimitiveType Primitive;
  uint8 Rfpi[5];
} RfpiCfmType;

#define RFPI_TYPE_THIS_SIDE_FIXED_PART              0
#define RFPI_TYPE_ANALYZED_OR_REPEATED_FIXED_PART   1
#define RFPI_TYPE_REPEATER                          2

#define RFPI_OPERATION_FLAGS_NONE                   0
#define RFPI_OPERATION_IND_FLAG_PROPAGATE           0x01
#define RFPI_OPERATION_IND_FLAG_SEARCH              0x02
#define RFPI_OPERATION_IND_FLAG_LOCKED              0x04
#define RFPI_OPERATION_IND_FLAG_REFRESHED           0x08

#define RFPI_FLAGS_NONE                             0x00
#define RFPI_FLAGS_LONG_SLOTS_SUPPORTED             0x01

typedef struct
{
  PrimitiveType Primitive;
  uint8         rfpiType;
  uint8         rfpiOperationFlags;
  uint8         rfpiInstance;
  uint8         rfpi[5];
  uint8         rfpiVersion[4];
  uint8         rfpiFlags;
} RfpiSetReqType;

#define RfpiIndType RfpiSetReqType

typedef struct
{
  PrimitiveType Primitive;
  uint8 FpCapabilities[2];    /* last 2 Bytes */
  uint8 bDectStatus;
} StubFpCapIndType;

#ifndef PAGING_BUFFER_SIZE
   #define PAGING_BUFFER_SIZE   6
#endif

#ifdef ANALYZER_MODE_FEATURE
#define SC_MAC_PAGING_MODE_STANDARD         0
#define SC_MAC_PAGING_MODE_RAW_PASS_THROUGH 1
#endif

typedef struct
{
#ifdef ANALYZER_MODE_FEATURE
    uint8 pagingMode;
#endif
    uint8 bSduArr[3];   // The paging message
    uint8 Attempts;         // Number of pagings
} PagingEntryType;
extern PagingEntryType XDATA PagingMap[PAGING_BUFFER_SIZE];

extern uint8 XDATA PagingInputPtr;
extern uint8 XDATA PagingOutputPtr;

typedef struct
{
   uint8 bData[30];
   uint8 bNumberOfFragments;
} LongPageType;

extern LongPageType XDATA LongPageBuffer;

typedef struct
{
   // crypt for repeater support
   uint8 authKeyStream[UAK_LEN];
} FpCcfRepeaterDataType;

extern FpCcfRepeaterDataType XDATA fpCcfRepeaterData[PROJCFG_FP_CCF_INSTANCES-1];

#define SC_MAC_NUMBER_OF_REPEATER_ACCOUNTS  6

typedef struct
{
   // crypt for repeater support
   uint8 rfpi[5];
   uint8 dckToRepeater[8];
   uint8 resToRepeater[4];
} FpCcfRepeaterAccountType;

extern FpCcfRepeaterAccountType XDATA fpCcfRepeaterAccount[SC_MAC_NUMBER_OF_REPEATER_ACCOUNTS];
extern uint8                    XDATA fpCcfRepeaterAccountMaintainedMask;
extern uint8                    XDATA fpCcfRepeaterAccountActiveMask;

extern uint8 XDATA bFixedPartCap[5];

#ifdef PROTOCOL_DUAL_SLOT_DIVERSITY
   #define QUALITY_COUNT_NUMBER      50
   #define MUL_QUAL_TIMES_FACTOR     2
   #define KEEP_DUAL_SLOT_TIMES_INIT 2
   #define KEEP_DUAL_SLOT_TIMES      10
#endif

#define Q2PATT 0x01
#define Q1PATT 0x10
#define NOBFIELDPATT  0x0e
#define IN_BFIELDPATT 0x00

#ifdef PROTOCOL_RF_POWER_CONTROL
   extern boolean fFullPower;
   extern boolean fDummyLowPower; 
#endif


#ifdef PROTOCOL_DUAL_SLOT_DIVERSITY
   extern boolean bsccf_AllowDualSlot(void);
#endif

#ifdef PROTOCOL_ESCAPE_PT
   extern uint8 fp_csf_bEscapePtArr[2];
#endif

#ifdef PROTOCOL_GAP_COMMON_REPEATER_COMPATIBLE
   extern BIT bRepeaterConnected;
   extern uint8 XDATA bRepeaterControl;
#endif

uint8 NumberOfBits( uint16 mask);
void FpCcfSendFpCapabilities (void);

#ifdef USE_DECT_MONITOR
void fp_csf_monitor_reset_conn_status (uint8 pp_id, uint8 new);
#endif

uint8 GetFreePayloadBuffer();

#endif // FP_CSF_H


#ifdef ANALYZER_MODE_FEATURE
#define SC_HIGHER_LAYER_NUMBER_OF_INSTANCE_SETS PROJCFG_FP_CCF_INSTANCES

struct Protrace_DECT_MAC_Control_Content_Distortion
{
    uint8  distortionLength;
    uint8  distortionPMID[3];
    uint16 distortionFlags;
    uint16 distortionProtect;
    uint16 distortionInterval;
    uint16 distortionConsecutive;
};
#endif

 
