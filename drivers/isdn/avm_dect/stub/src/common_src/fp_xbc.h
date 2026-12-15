/****************************************************************************
*  Program/file: FP_XBC.H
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
*  DESCRIPTION: XBC state machine.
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
$Date:   08 Nov 2005 13:21:36  $
$Revision:   1.11  $
$Modtime:   08 Nov 2005 13:05:08  $

*/

#ifndef FP_XBC_H
#define FP_XBC_H

#define NO_EMISSION_MODE_FEATURE

#ifdef NO_EMISSION_MODE_FEATURE

#if defined( SC14480) || defined( SC14488)  || defined(SC14441)
    #define NO_EMISSION_MODE_WAKEUP_RECOVERY
#endif

#define NO_EMISSION_OPERATION_FLAGS_NONE                    0
#define NO_EMISSION_OPERATION_FLAG_NO_EMISSION_ENABLE       0x01
#define NO_EMISSION_OPERATION_FLAG_WAKEUP_DONE              0x02
#define NO_EMISSION_OPERATION_FLAG_INIT                     0x80

#define N208                                                64
#define N209                                                16
#define N210                                                256     // wakeup 2,56 seconds only ???
#define N210_LONG                                           2000    // wakeup at least 20 seconds
// ACHTUNG! immer auch:
// N300_NO_EMISSION in fp_dlc.h
// CC03_NO_EMISSION_TIMER_VALUE in ccfp.h
// anpassen

#define NO_EMISSION_STATE_IDLE                              0
#define NO_EMISSION_STATE_COUNTDOWN                         1
#define NO_EMISSION_STATE_COUNTDOWN_ABORT                   2
#define NO_EMISSION_STATE_ACTIVE_DISABLE_DUMMY_BEARER       3
#define NO_EMISSION_STATE_ACTIVE_SCAN                       4
#define NO_EMISSION_STATE_WAKEUP_REQUESTED                  5
#define NO_EMISSION_STATE_WAKEUP_RECOVER_SLOT_SYSTEM        6
#define NO_EMISSION_STATE_WAKEUP_SLOTZERO                   7
#define NO_EMISSION_STATE_WAKEUP_TRANSMISSION               8
#define NO_EMISSION_STATE_REAWAKE_ROUND_AFTER_INIT          9

#define NO_EMISSION_NO_ACTIVITY_COUNT                       500
#define NO_EMISSION_COUNTDOWN_COUNT                         ( N208 + 1)     // first number paged is one less count because 0 is also paged !
#define NO_EMISSION_COUNTDOWN_ABORT_VALUE                   255
#define NO_EMISSION_COUNTDOWN_ABORT_COUNT                   N209
#define NO_EMISSION_WAKEUP_COUNT                            N210_LONG
#define NO_EMISSION_REAWAKE_ROUND_AFTER_INIT_COUNT          6000

#define NO_EMISSION_TRACE_FLAGS_NONE                        0
#define NO_EMISSION_TRACE_FLAG_WAKEUP_TRIGGER               0x01
#define NO_EMISSION_TRACE_FLAG_SYNC_SUBFIELD                0x02
#define NO_EMISSION_TRACE_FLAG_DUMMY_POINTER_WITH_XSYNC     0x04

struct NoEmissionSet
{
    uint8  state;
    uint16 counter;
    uint8  leadDummyBearerSlotNumber;

    // no emission block causing informations
    uint8  operationFlags;
    uint8  instancesInUseForTBC;
    uint8  terminalCapabilityAdditionalOptionsNoEmissionBlockedMask;

#ifdef NO_EMISSION_MODE_WAKEUP_RECOVERY
    uint8  dummyPointerRoundRobinBaseCarrier;
    uint8  dummyPointerRoundRobinEnumCarrier;
#endif
};
extern struct NoEmissionSet noEmissionSet;
#endif

// fixed part capabilities
#define FIXED_PART_CAPABILITIY_OCTET_0_EXTENDED_FIXED_PART_CAPABILITIES_AVAILABLE   0x08

// extended fixed part capabilities
#define EXTENDED_FIXED_PART_CAPABILITIY_OCTET_1_PART_2_AVAILABLE                    0x01

// extended fixed part capabilities part 2
#define SYSTEM_INFORMATION_QH_IDENTIFIER_EXTENDED_FIXED_PART_CAPABILITIY_2          0xC0
#define EXTENDED_FIXED_PART_CAPABILITIY_2_OCTET_0_LONG_SLOT_640_SUPPORT             0x08
#define EXTENDED_FIXED_PART_CAPABILITIY_2_OCTET_2_NG_DECT_WIDEBAND_VOICE            0x80
#define EXTENDED_FIXED_PART_CAPABILITIY_2_OCTET_3_NO_EMISSION_MODE_SUPPORT          0x10

#ifdef PCCOMPILE
   #define MAC_NORFPI_LOCKTIME   5
#else
   #define MAC_NORFPI_LOCKTIME   0x20    // 32 multiframes = 5,12 seconds
#endif

#define MAC_PROTECTED_BFIELD_DATA_LENGTH_FULL_SLOT      38 // 40 Bytes minus 16 Bit CRC
#define MAC_UNPROTECTED_BFIELD_DATA_LENGTH_FULL_SLOT    40 // 16 Bit CRC (added)

typedef struct
{
   uint8 head;
   uint8 tail[5];
} BurstDataStruc;


// These functions must be present in fp_xbc.c
extern void Fp_xbc_task(BurstDataStruc XDATA *RxPtr, BurstDataStruc XDATA *TxPtr);
extern void Fp_xbc_EndOfFrameTask(void);


#define Q2                 0x01
#define Q1                 0x10

// Tail Contents, se spec 7.1.2 in mac spec.
#define MAC_HDR_CT_0               0x00
#define MAC_HDR_CT_1               0x20
#define MAC_HDR_NT_CONNECTIONLESS  0x40
#define MAC_HDR_NT                 0x60
#define MAC_HDR_QT                 0x80
#define MAC_HDR_ESCAPE             0xA0
#define MAC_HDR_MT                 0xC0
#define MAC_HDR_PT                 0xE0
#define MAC_HDR_MT_FIRST_PP        0xE0
#define MAC_HDR_MSK                0xE0

// QT
#define MAC_QT_SYSTEM_INFORMATION_STATIC_SYSTEM_INFORMATION_0               0x00
#define MAC_QT_SYSTEM_INFORMATION_STATIC_SYSTEM_INFORMATION_1               0x10
#define MAC_QT_SYSTEM_INFORMATION_FIXED_PART_CAPABILITIES                   0x30
#define MAC_QT_SYSTEM_INFORMATION_EXTENDED_FIXED_PART_CAPABILITIES          0x40
#define MAC_QT_SYSTEM_INFORMATION_MULTI_FRAME_NUMBER                        0x60
#define MAC_QT_SYSTEM_INFORMATION_MANUFACTURER_EXCEPTION                    0x70
#define MAC_QT_SYSTEM_INFORMATION_EXTENDED_FIXED_PART_CAPABILITIES_PART_2   0xC0
#define MAC_QT_SYSTEM_INFORMATION_MASK                                      0xF0
#define MAC_QT_SLOT_NUMBER_MASK                                             0x0F

// B-Field contents, se spec. 7.1.4 in mac spec.
#define MAC_B_FIELD_U_TYPE_0            0x00
#define MAC_B_FIELD_U_TYPE_1            0x02
#define MAC_B_FIELD_E_TYPE_ALL_0        0x04
#define MAC_B_FIELD_DOUBLE_SLOT         0x04
#define MAC_B_FIELD_E_TYPE_ALL_1        0x06
#define MAC_B_FIELD_E_TYPE_NOT_ALL_0    0x08
#define MAC_B_FIELD_HALF_SLOT           0x08
#define MAC_B_FIELD_E_TYPE_NOT_ALL_1    0x0A
#define MAC_B_FIELD_LONG_SLOT           0x0A
#define MAC_B_FIELD_E_TYPE_MAC          0x0C
#define MAC_B_FIELD_LONG_SLOT_672       0x0C
#define MAC_B_FIELD_NO_B_FIELD          0x0E
#define MAC_B_FIELD_MSK                 0x0E

// see 300175-3 7.2.4.2.3
#define MAC_PT_HDR_ZERO_LENGTH_PAGE 0x00
#define MAC_PT_HDR_SHORT_PAGE       0x10
#define MAC_PT_HDR_FULL_PAGE        0x20
#define MAC_PT_HDR_MAC_RESUME_PAGE  0x30
#define MAC_PT_HDR_LONG_PAGE_MIDDLE 0x40
#define MAC_PT_HDR_LONG_PAGE_FIRST  0x50
#define MAC_PT_HDR_LONG_PAGE_LAST   0x60
#define MAC_PT_HDR_LONG_PAGE_ALL    0x70
#define MAC_PT_HDR_MASK             0x70
#define MAC_PT_HDR_EXTENED_FLAG     0x80

#define MAC_PT_ATTRIBUTES_LONG_SLOT 0x10
#define MAC_PT_ATTRIBUTES_FULL_SLOT 0x40

#define MAC_PT_INFO_TYPE_FILL_BITS_OR_LONG_SLOT_INFO                0x00
#define MAC_PT_INFO_TYPE_BLIND_FULL_SLOT_INFO_CIRCUIT_MODE          0x10
#define MAC_PT_INFO_TYPE_OTHER_BEARER                               0x20
#define MAC_PT_INFO_TYPE_RECOMMENDED_OTHER_BEARER                   0x30
#define MAC_PT_INFO_TYPE_DUMMY_OR_CL_BEARER_POSITION                0x50
#define MAC_PT_INFO_TYPE_BEARER_HANDOVER_REPLACEMENT_INFORMATION    0x90
#define MAC_PT_INFO_TYPE_CL_BEARER_POSITION                         0xC0
#define MAC_PT_INFO_TYPE_BLIND_FULL_SLOT_INFO_PACKET_MODE           0xF0
#define MAC_PT_INFO_TYPE_MASK                                       0xF0

#define MAC_PT_BEARER_HANDOVER_REPLACEMENT_INFORMATION_INFO_TYPE_MULTIFRAME_COUNTDOWN       0x04
#define MAC_PT_BEARER_HANDOVER_REPLACEMENT_INFORMATION_INFO_TYPE_IDLE_SCAN_CARRIER_NUMBER   0x05
#define MAC_PT_BEARER_HANDOVER_REPLACEMENT_INFORMATION_INFO_TYPE_MASK                       0x0F

// see 300175-3 7.2.5.2.1
#define MAC_MT_HDR_BASIC_CONNECTION     0x00
#define MAC_MT_HDR_ADVANCED_CONNECTION  0x10
#define MAC_MT_HDR_MAC_TEST             0x20
#define MAC_MT_HDR_QUALITY              0x30
#define MAC_MT_HDR_BROADCAST            0x40
#define MAC_MT_HDR_ENCRYPTION           0x50
#define MAC_MT_HDR_B_FIELD_FIRST        0x60
#define MAC_MT_HDR_ESCAPE               0x70
#define MAC_MT_HDR_TARI                 0x80
#define MAC_MT_HDR_REP_CONNECTION       0x90
#define MAC_MT_HDR_MASK                 0xf0

// see 300175-3 7.2.5.2.2 and 7.2.5.3.1

#define MAC_MT_CMD_ACCESS_REQ          0x00
#define MAC_MT_CMD_BEARER_HANDOVER_REQ 0x01
#define MAC_MT_CMD_CONNECTION_HANDOVER_REQ 0x02
#define MAC_MT_CMD_UNCONFIRMED_ACCESS_REQ 0x03
#define MAC_MT_CMD_BEARER_CFM          0x04
#define MAC_MT_CMD_WAIT                0x05
#define MAC_MT_CMD_ATTRIBUTES_T_REQ    0x06
#define MAC_MT_CMD_ATTRIBUTES_T_CFM    0x07
#define MAC_MT_CMD_BANDWIDTH_T_REQ     0x08
#define MAC_MT_CMD_BANDWIDTH_T_CFM     0x09
#define MAC_MT_CMD_CHANNEL_LIST        0x0a
#define MAC_MT_CMD_UNCONFIRMED_DUMMY   0x0b
#define MAC_MT_CMD_UNCONFIRMED_HANDOVER 0x0c
#define MAC_MT_CMD_RELEASE             0x0f
#define MAC_MT_CMD_MSK                 0x0f

#define MAC_MT_ESCAPE_CMD_SWITCH_TO_BFIELD_PROTECTED_DATA_REQ   0x00
#define MAC_MT_ESCAPE_CMD_SWITCH_TO_BFIELD_PROTECTED_DATA_CFM   0x01
#define MAC_MT_ESCAPE_CMD_CLOSE_BFIELD_PROTECTED_DATA_REQ       0x02
#define MAC_MT_ESCAPE_CMD_CLOSE_BFIELD_PROTECTED_DATA_CFM       0x03
#define MAC_MT_ESCAPE_CMD_BFIELD_PROTECTED_DATA_MODE_BIT_DLC    0x04

#define MAC_MT_ENCRYPTION_START         0x00
#define MAC_MT_ENCRYPTION_CONFIRM       0x01
#define MAC_MT_ENCRYPTION_GRANT         0x02

#define MAC_CON_SYMMETRIC_MULTI_BEARER  0x2
#define MAC_CON_SYMMETRIC_SINGLE_BEARER 0x3
#define MAC_CON_MASK                    0x3

#define MAC_SRV_VOICE               0

#define MAC_CF_NO                   0

#define MAC_SLOT_FULL               0
#define MAC_SLOT_HALF               1
#define MAC_SLOT_DOUBLE             2
#define MAC_SLOT_LONG               3
#define MAC_SLOT_LONG_672           4
#define MAC_SLOT_TYPE_MASK          0xF0

#define MAC_MOD_A_2LEVEL            3
#define MAC_MOD_B_2LEVEL            3

#define MAC_B_FIELD_MESSAGE_MORE_DATA_BIT                                           0x80
#define MAC_B_FIELD_MESSAGE_EXTENDED_SYSTEM_INFORMATION                             0x40
#define MAC_B_FIELD_MESSAGE_MASK                                                    0x70

#define MAC_EXTENDED_SYSTEM_INFORMATION_COMMAND_SUBFIELD_TARI_MESSAGES              0x00
#define MAC_EXTENDED_SYSTEM_INFORMATION_COMMAND_SUBFIELD_SYNC_INFORMATION           0x01
#define MAC_EXTENDED_SYSTEM_INFORMATION_COMMAND_SUBFIELD_SYNC_WORD                  0x0A
#define MAC_EXTENDED_SYSTEM_INFORMATION_COMMAND_SUBFIELD_PAGE                       0x0B
#define MAC_EXTENDED_SYSTEM_INFORMATION_COMMAND_MASK                                0x0F

typedef enum
{
   QT_INFO_CYCLE_Q0,        // static system info
   QT_INFO_CYCLE_Q1,        // static system info (need odd CYCLE cnt to change antenna)
//   #ifdef PROTOCOL_SWISSVOICE_COMPATIBLE
   QT_INFO_CYCLE_Q2,        // QT manufacturer broadcasts / u.a.: damit wird fp als swissvoice erkannt
//   #endif
   QT_INFO_CYCLE_Q3,        // fixed part capabilities
   QT_INFO_CYCLE_Q4,        // extended fixed part capabilities
   QT_INFO_CYCLE_Q5,        // extended fixed part capabilities part2
   QT_INFO_CYCLE_Q6,        // multi frame number
   #ifdef SARI_SUPPORTED
   QT_INFO_CYCLE_Q7,        // SARI
   #endif
   QT_INFO_CYCLE_LAST
} QT_INFO_CYCLE;

// Don't mess with the order of the state, as some state change are done in sequence
typedef enum
{
   xbc_state_IRC,                                // 0x00
   xbc_state_REQUEST_DBC,                        // 0x01
   #ifdef USA_DECT
   xbc_state_REQUEST_DBC_RSSI_1,
   xbc_state_REQUEST_DBC_RSSI_2,
   xbc_state_REQUEST_DBC_RSSI_3,
   xbc_state_DBC_MeassureRssi_SuspendDummy,
   #endif
   xbc_state_DBC,                                // 0x02
   xbc_state_DBC_MeassureRssi,                   // 0x03
   xbc_state_DBC_LastMinuteRssiScan,             // 0x04
   xbc_state_DBC_RELEASE_1,                      // 0x05
   xbc_state_DBC_RELEASE_2,                      // 0x06
   xbc_state_DBC_RELEASE_3,                      // 0x07
   xbc_state_DBC_RELEASE_4,                      // 0x08
   xbc_state_DBC_RELEASE_5,                      // 0x09
   xbc_state_ADVANCED_ATTRIBUTES,                // 0x0a
   xbc_state_TBC,                                // 0x0b
   xbc_state_SEND_SECOND_RELEASE_1,              // 0x0c
   xbc_state_BASIC_ATTRIBUTES,
   xbc_state_NATIVE_TESTSLOT,

#ifdef ANALYZER_MODE_FEATURE
    // (RE)INIT state
    xbc_state_INIT,

    // inbound DBC state
    xbc_state_INBOUND_BROADCAST_BEARER_CHANNEL,

    // outbound DBC state
    xbc_state_OUTBOUND_BROADCAST_BEARER_CHANNEL,

    // TBS states
    xbc_state_OUTBOUND_FP_REQUEST_TBC,
    xbc_state_INBOUND_ANALYZER_TBC,
    xbc_state_INBOUND_REPEATER_TBC,
    xbc_state_OUTBOUND_REPEATER_TBC,
#endif
} state_XbcType;

extern state_XbcType XDATA fp_xbc_XbcState[MAX_SLOT_INDEX];      // State in the XBC interrupt

#define XBC_OPERATION_FLAGS_NONE                                0  
#define XBC_OPERATION_FLAG_DLC_SEQ_NR_IN_SYNC                   0x01  

// The bit in flags.
/* XBC_FLAGS_ANTENNA must keep value 0x01 */
#define XBC_FLAGS_ANTENNA                                       0x0001
// #define XBC_FLAGS_CONNECTION_HANDOVER                           0x0002
// #define XBC_FLAGS_CF_Q2PATT                                     0x0002
// #define XBC_FLAGS_CF_DATA                                       0x0002
#define XBC_FLAGS_MUTE_RX                                       0x0002
#define XBC_FLAGS_ALLOW_CIPHER_CONTROL                          0x0004
#define XBC_FLAGS_CS_DATA_WAIT_FOR_ACK                          0x0008
#define XBC_FLAGS_START_RX_ENCRYPTION                           0x0010
#define XBC_FLAGS_PREAMBLE_DIVERSITY                            0x0020
#define XBC_FLAGS_ADVANCED_CONNECTION                           0x0040
#define XBC_FLAGS_LONG_SLOT                                     0x0080
#define XBC_FLAGS_ENCRYPTION_KEY_AVAILABLE                      0x0100
#define XBC_FLAGS_SLOT_CHANGE                                   0x0200
#define XBC_FLAGS_BFIELD_PROTECTED_DATA_UOTA_RUNNING            0x0400
#define XBC_FLAGS_BFIELD_PROTECTED_DATA_DLC_RUNNING_TX          0x0800
#define XBC_FLAGS_BFIELD                                        0x1000
#define XBC_FLAGS_LONG_SLOT_BACKUP                              0x2000
#define XBC_FLAGS_BFIELD_PROTECTED_DATA_DLC_RUNNING_POSTAMBLE   0x4000
#define XBC_FLAGS_BFIELD_PROTECTED_DATA_DLC_RUNNING_RX          0x8000

// The flags in bCommandFlags
#define COMMAND_FLAGS_SETUP_FIRST_OTHER                     0x0001
#define COMMAND_FLAGS_HANDOVER_FIRST_OTHER                  0x0002
#define COMMAND_FLAGS_HANDOVER_SECOND_OTHER                 0x0004
#define COMMAND_FLAGS_CS_DATA_REQ                           0x0008
#define COMMAND_FLAGS_RELEASE_BEARER                        0x0010
#define COMMAND_FLAGS_CONNECT_AUDIO                         0x0020
#define COMMAND_FLAGS_TX_ENCRYPTION_CONFIRM                 0x0040
#define COMMAND_FLAGS_QUALITY_CONTROL                       0x0080
#ifdef CATIQ
#define COMMAND_FLAGS_LONG_SLOT                             0x0100
#define COMMAND_FLAGS_FULL_SLOT                             0x0200
#define COMMAND_FLAGS_MUTE                                  0x0400
#define COMMAND_FLAGS_UNMUTE                                0x0800
#endif
#define COMMAND_FLAGS_SWITCH_TO_BFIELD_PROTECTED_DATA_REQ   0x1000
#define COMMAND_FLAGS_CLOSE_BFIELD_PROTECTED_DATA_REQ       0x2000
#define COMMAND_FLAGS_BFIELD_PROTECTED_DATA_MODE_DLC        0x4000
#define COMMAND_FLAGS_BANDWIDTH_T_REQ                       0x8000
#ifdef PROTOCOL_SUSPEND_CONNECTION
    #define COMMAND_FLAGS_SUSPEND_CMD                           0x8000
#endif

struct SC_MAC_FrameDataTraceHeaderSet
{
    bitfield length                        : 4;
    bitfield primaryReceiveCarrier         : 4;
    uint16   multiframeAndFrameNumberLow16;
    uint8    multiframeAndFrameNumberMid8;
    bitfield multiframeAndFrameNumberHigh4 : 4;
    bitfield slotDataSetsValid             : 4;
};

// resolving flags
#define CS_MAC_SLOT_DATA_TRACE_SFIELD_VALID_RESOLVED        0x0001
#define CS_MAC_SLOT_DATA_TRACE_SFIELD_ACT_AS_PP             0x0002
#define CS_MAC_SLOT_DATA_TRACE_AFIELD_VALID_CRC_RESOLVED    0x0004
#define CS_MAC_SLOT_DATA_TRACE_SLOT_LOCKED_TO               0x0008
#define CS_MAC_SLOT_DATA_TRACE_TX_FROM_HERE                 0x0010
#define CS_MAC_SLOT_DATA_TRACE_ODD_SLOT_NUMBER              0x0020
#define CS_MAC_SLOT_DATA_TRACE_BFIELD_DATA                  0x0040

// resolving flags for trace set generation only (not to transfer to tracer!)
#define CS_MAC_SLOT_DATA_TRACE_NO_EMISSION_WAKEUP_TRIGGER   0x8000

struct SC_MAC_SlotDataTraceSet
{
    bitfield length              : 4;
    bitfield indexSlotNumberDiv2 : 4;
    bitfield phase               : 4;
    bitfield carrier             : 4;
    uint8    resolvingFlags;
    uint8    aFieldData[6];
};

struct SC_MAC_FrameDataTraceSet
{
    struct SC_MAC_FrameDataTraceHeaderSet;
    struct SC_MAC_SlotDataTraceSet slotData[12];
};

extern struct SC_MAC_FrameDataTraceSet frameDataTraceSet;
extern        uint8                    frameDataTraceEnable;

/*
#define MAC_CONTROL_SET_TYPE_OF_SLOT_IDLE_OR_DUMMY                  0
#define MAC_CONTROL_SET_TYPE_OF_SLOT_ACTIVE                         1
#define MAC_CONTROL_SET_TYPE_OF_SLOT_HANDOVER                       2
#define MAC_CONTROL_SET_TYPE_OF_SLOT_UNDEFINED                      0xFF

#define MAC_CONTROL_SET_OPERATION_FLAG_PRIMARY_SLOT                 0x01
#define MAC_CONTROL_SET_OPERATION_FLAG_HANDOVER_REQUEST_SHEDULED    0x02
#define MAC_CONTROL_SET_OPERATION_FLAG_KEEP_HANDOVER_AS_ACTIVE      0x04
*/

#define QUALITY_EVALUATION_CRC_FILTER_MASK                          0xFFFF
#define QUALITY_EVALUATION_CRC_FILTER_THRESHOLD                     6
#define QUALITY_EVALUATION_Q2_SIMULATION_SUSPEND_COUNT              200
#define QUALITY_EVALUATION_Q2_SIMULATION_COUNT                      (QUALITY_EVALUATION_Q2_SIMULATION_SUSPEND_COUNT+4)

#define XBC_SYNC_MIN_LEVEL                                          3

typedef struct
{
    // identity information
//    uint8  typeOfSlot;
//    uint8  indexCompanionSlotNumber;
    uint16 bFlags;
    uint16 bCommandFlags;
    uint8  operationFlags;
    uint8  bCcfId;
    uint8  FmidPmid[4];       // Fixed MAC ID and Portable MAC ID (12+20 bit)
    uint8  rfcarrier;         // RF carrier number
    uint8  T201timer;         // Bearer timeout timer
    uint8  bGeneralCounter;

    #ifdef PROTOCOL_ADVANCED_CONNECTIONS
    uint8  *bCfPtr;
    uint8  bCfBufferIndex;
    #endif

    // Measure the quality during bearer handover.
    uint8  QualityCount;
    uint8  QualitySum;

    #ifdef PROTOCOL_SEND_DUMMY_POSITION_ON_NEW_TBC
    uint8  bSendDummyPositionCnt;
    #endif

    #ifdef PROTOCOL_RF_POWER_CONTROL
    uint8  bPowerCrcSum;
    uint8  bPowerCrcHighPowerCnt;
    uint8  bPowerRssiArr[16];
    #endif

    #ifdef PROTOCOL_SUSPEND_CONNECTION
    uint8  bSuspendState;
    uint8  bSuspendCommand;
    #endif

    #ifdef USA_DECT
    uint8  bDummyBearerTimeCnt;
    #endif

    uint8  bSentCnt;

    // Media handling.
    uint8  rxPayloadBuffer;
    uint8  txPayloadBuffer;
    uint8  pcmSlotNumber;
    uint16 usedPcmSlotMaskBit;

    // misc
    uint8  attributeConnectionType;

    uint8  SyncCount : 4;    /* need this for rx muting while connection loss (workaround: there are occasionally false sync bits set!) */
    uint8  Res : 4;

    // quality evaluation filters
    uint16 crcEvaluationFilter;
    uint8  q2SimulationCount;
} FpMacIntStructType;

extern FpMacIntStructType XDATA FpSlotData[MAX_SLOT_INDEX];
extern FpMacIntStructType XDATA * XDATA FpSdPtr;

extern uint8 XDATA BroadCastBearerSlot;
extern uint8 XDATA BroadCastBearerCarrier;

extern uint8 XDATA fp_xbc_bNumberOfBearers;
extern uint8 XDATA fp_xbc_BlindSlotInfo[2];

#ifdef PROTOCOL_USED_ONLY_SOME_RFCARRIERS
   // Used to generate the primrecvcarrier if only some carriers are used.
   extern const uint8 CODE bShiftArr[2];
   extern uint8 XDATA RfCarrierAvailableArr[2];
   extern uint8 XDATA bPrimrecArr[NUMBER_OF_CARRIERS/2];
#endif

extern uint8 XDATA fp_csf_bRssiFreq[MAX_SLOT_INDEX];
extern uint8 XDATA fp_csf_bScanState[MAX_SLOT_INDEX];
extern uint8 XDATA fp_csf_RssiValue[MAX_SLOT_INDEX];

typedef struct
{
  uint8   bCarrier;
  uint8   bRssi;
} FreeChannelMapType;

extern FreeChannelMapType XDATA FreeChannelMap[MAX_SLOT_INDEX];

extern uint8 XDATA BroadCastInfoCycle;

#define MAX_PROTECTED_DATA_QUEUE_ELEMENTS               10
#define UNASSIGNED_PROTECTED_DATA_QUEUE_ELEMENT_INDEX   0xFF

struct ProtectedDataQueueElement
{
    uint8  inUse;
    uint8  handsetNumber;
    uint16 blockNumber;
    /* design: UNPROTECTED weil +2 Byte R-CRC Checksumme vom dect_manager */
    uint8  dataBuffer[MAC_UNPROTECTED_BFIELD_DATA_LENGTH_FULL_SLOT];
};

extern struct ProtectedDataQueueElement protectedDataQueue[MAX_PROTECTED_DATA_QUEUE_ELEMENTS];

uint8 ProtectedDataQueueGetFreeElement();

uint16 CalcCrc16( uint16 crc, uint8 *buffer, uint16 len);
void fp_xbc_SendP1MailToUI( PrimitiveType PrimitiveIdentifier, uint8 bMcei);
void fp_xbc_SendP3Mail( TaskIdentifier taskIdentifier, PrimitiveType PrimitiveIdentifier, uint8 bMcei, uint8 param2, uint8 param3);
void fp_xbc_UpdateBlindSlotInfo (void);
void fp_xbc_HandleSlotChange (uint8 SlotIndex);
void fp_xbc_SetRepeaterMode (uint8 mode);
uint8 fp_xbc_NextPagingIndex (uint8 PagingIndex);
void fp_xbc_CopySlotConfiguration( uint8 toSlotIndex, uint8 fromSlotIndex, void *FpCcfDataPtr);

#endif

// repeater communication
#define SC_MAC_REPEATER_REGISTER_REQ                    0
#define SC_MAC_REPEATER_REGISTER_CONF                   1
#define SC_MAC_REPEATER_FIXED_PART_INFORMATION_REQ      2
#define SC_MAC_REPEATER_FIXED_PART_INFORMATION_CONF     3

// context unspecific return codes
#define SC_MAC_REPEATER_RETURN_CODE_OK                  0
#define SC_MAC_REPEATER_RETURN_CODE_NOT_ACCOUNTED_WAIT  1
#define SC_MAC_REPEATER_RETURN_CODE_NOT_ACCOUNTED       2
#define SC_MAC_REPEATER_RETURN_CODE_UNSUPPORTED_COMMAND 0xFF

struct SC_MAC_RepeaterUniversalReq
{
    union
    {
        struct
        {
            uint8 length;
            uint8 command;
            uint8 repeaterNumber;
        };
        uint8 data[1];
    };
};

struct SC_MAC_RepeaterRegisterOldReq
{
    union
    {
        struct
        {
            uint8 length;
            uint8 command;
            uint8 preferredRepeaterNumber;
            uint8 rfpi[5];
            uint8 version[4];
            uint8 flags;
        };
        uint8 data[1];
    };
};

struct SC_MAC_RepeaterRegisterReq
{
    union
    {
        struct
        {
            uint8 length;
            uint8 command;
            uint8 preferredRepeaterNumber;
            uint8 rfpi[5];
            uint8 version[4];
            uint8 flags;
            uint8 rsValue[8];
        };
        uint8 data[1];
    };
};

struct SC_MAC_RepeaterFixedPartInfoOldReq
{
    union
    {
        struct
        {
            uint8 length;
            uint8 command;
            uint8 repeaterNumber;
            uint8 rfpi[5];
        };
        uint8 data[1];
    };
};

struct SC_MAC_RepeaterFixedPartInfoReq
{
    union
    {
        struct
        {
            uint8 length;
            uint8 command;
            uint8 repeaterNumber;
            uint8 rfpi[5];
            uint8 resValue[4];
        };
        uint8 data[1];
    };
};

union SC_MAC_RepeaterReq
{
    struct SC_MAC_RepeaterUniversalReq;
    struct SC_MAC_RepeaterRegisterOldReq      regOld;
    struct SC_MAC_RepeaterRegisterReq         reg;
    struct SC_MAC_RepeaterFixedPartInfoOldReq infoOld;
    struct SC_MAC_RepeaterFixedPartInfoReq    info;
};

// context specific return codes for register
#define SC_MAC_REPEATER_RETURN_CODE_REGISTER_OUT_OF_ACCOUNTS    3

struct SC_MAC_RepeaterUniversalConf
{
    union
    {
        struct
        {
            uint8 length;
            uint8 command;
            uint8 repeaterNumber;
            uint8 returnCode;
        };
        uint8 data[1];
    };
};

struct SC_MAC_RepeaterRegisterOldConf
{
    union
    {
        struct
        {
            uint8 length;
            uint8 command;
            uint8 assignedRepeaterNumber;
            uint8 returnCode;
        };
        uint8 data[1];
    };
};

struct SC_MAC_RepeaterRegisterConf
{
    union
    {
        struct
        {
            uint8 length;
            uint8 command;
            uint8 assignedRepeaterNumber;
            uint8 returnCode;
            uint8 randValue[8];
        };
        uint8 data[1];
    };
};

#define SC_MAC_REPEATER_FLAG_NONE                       0
#define SC_MAC_REPEATER_FLAG_ENCRYPTION_ACTIVE          0x01
#define SC_MAC_REPEATER_FLAG_PROTECTED_DATA_DLC         0x02

struct SC_MAC_RepeaterFixedPartInfoConf
{
    union
    {
        struct
        {
            uint8 length;
            uint8 command;
            uint8 repeaterNumber;
            uint8 returnCode;
            uint8 flags;
            uint8 cipherKey[DCK_LEN];
            uint8 authKeyStream[UAK_LEN];
        };
        uint8 data[1];
    };
};

union SC_MAC_RepeaterConf
{
    struct SC_MAC_RepeaterUniversalConf;
    struct SC_MAC_RepeaterRegisterOldConf   regOld;
    struct SC_MAC_RepeaterRegisterConf      reg;
    struct SC_MAC_RepeaterFixedPartInfoConf info;
};

