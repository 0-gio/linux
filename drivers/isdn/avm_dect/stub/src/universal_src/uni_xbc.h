/****************************************************************************
*  file: uni_xbc.h
*
*  DESCRIPTION: universal XBC state machine
*
****************************************************************************/

#ifndef UNI_XBC_H
#define UNI_XBC_H

#define SC_MAC_NUMBER_OF_INSTANCE_SETS                  SC_BMC_NUMBER_OF_INSTANCE_SETS

#define SC_MAC_INSTANCE_UNASSIGNED                      0xFF
#define SC_MAC_SLOT_UNASSIGNED                          0xFF
#define SC_MAC_HIGHER_LAYER_INSTANCE_UNASSIGNED         0

#define SC_MAC_REPLY_MODE_NONE                          0
#define SC_MAC_REPLY_MODE_MT_WAIT                       1
#define SC_MAC_REPLY_MODE_NT_RFPI                       2
#define SC_MAC_REPLY_MODE_MT_RELEASE                    3

#define MAC_T201_MAX_BEARER_CRC_FAILURE_TIMEOUT_COUNT   500     // T201 = 5 sec * 100 frames/sec = 500
#define MAC_OPERATION_REGISTER_REQUESTED_TIMEOUT_COUNT  500     // 5 sec
#define MAC_OPERATION_RELEASE_COUNT                     3       // 3 frames
#define MAC_OPERATION_MAX_WAIT_COUNT                    10      // 10 frames

#define SC_MAC_MODE_FLAGS_NONE                          0x0000  
#define SC_MAC_MODE_FLAG_DLC_BFIELD_DATA_RX             0x0001
#define SC_MAC_MODE_FLAG_DLC_BFIELD_DATA_FP_2_PP        0x0001  // for analyzer point of view
#define SC_MAC_MODE_FLAG_DLC_BFIELD_DATA_TX             0x0002
#define SC_MAC_MODE_FLAG_DLC_BFIELD_DATA_PP_2_FP        0x0002  // for analyzer point of view
// for evaluation purpose only: #define SC_MAC_MODE_FLAG_UNDECRYPTED                    0x0004  

#define SC_MAC_OPERATION_FLAGS_NONE                     0x0000  
#define SC_MAC_OPERATION_FLAG_SUPPRESS_X_CRC_LO_BUFFER  0x0001  
#define SC_MAC_OPERATION_FLAG_SUPPRESS_X_CRC_HI_BUFFER  0x0002  
#define SC_MAC_OPERATION_FLAG_DLC_SEQ_NR_IN_SYNC        0x0004  
#define SC_MAC_OPERATION_FLAG_MT_FIRST_UNCONFIRMED      0x0008  
#define SC_MAC_OPERATION_FLAG_MT_RELEASE                0x0010  

#define SC_MAC_DISTORT_CONTROL_SET_INDEX_UNASSIGNED     0xFF

#define SC_MAC_DISTORT_FLAGS_NONE                       0x0000
#define SC_MAC_DISTORT_FLAG_TO_FIXED                    0x0001
#define SC_MAC_DISTORT_FLAG_TO_PORTABLE                 0x0002
#define SC_MAC_DISTORT_FLAG_NO_CRC_VALID_AFIELD         0x0004
#define SC_MAC_DISTORT_FLAG_FORCE_CONTINUED_DISTORTION  0x0008

#define SC_MAC_DISTORT_OPERATION_FLAGS_NONE             0x0000
#define SC_MAC_DISTORT_OPERATION_FLAG_DISTORT_DONE      0x0001

#define SC_MAC_DISTORT_PROTECT_DEFAULT                  500
#define SC_MAC_DISTORT_INTERVAL_DEFAULT                 300
#define SC_MAC_DISTORT_CONSECUTE_DEFAULT                20

#define SC_MAC_ANA_REP_MODE_ANALYZER                    0
#define SC_MAC_ANA_REP_MODE_REPEATER                    1

#define SC_MAC_DLC_CACHE_SIZE_MAX                       75

#define SC_MAC_MODCAL_TIMEOUT_BIT_PATTERN               0x0001FFFF // ~ 22 min.

extern uint8 anaRepMode;

struct SC_MAC_InstanceControlSet
{
    // companion and high layer assistance
    uint8  companionInstanceIndex;
    uint8  hlAssistanceInstanceIndex;

    // init instance/slot
    uint8  stateToEnterAfterInit;
    
    // basic or advanced connection
    uint8  connectionType;

    // virtualisation of this endpoint
    uint8  replyMode;
    uint8  lastUsedFMID[2];
    uint8  lastUsedPMID[3];

    // transfer data caches
    uint8  bFieldType;
    uint8  transferDataCacheValid;
    uint8  transferDataCache[6];
    uint8  dlcCacheFilling;
    uint8  dlcCacheInTransmit;
    uint8  dlcCacheBuffer[SC_MAC_DLC_CACHE_SIZE_MAX];
    uint8  dlcCTSegmentReceiveHeader;
    uint8  dlcCTSegmentReceiveCount;
    uint8  dlcCTSegmentTransmitHeader;
    uint8  dlcCTSegmentTransmitCount;
    uint8  dlcTxNs;
    uint8  dlcRxNr;

    // synthezise the BMC slots for this instance
    struct SC_BMC_ReceiveSlotSyntheziseSet  rxSlotSynth;
    struct SC_BMC_TransmitSlotSyntheziseSet txSlotSynth;
    
    // bearer timers and counters
    uint16 t201BaererCRCFailureTimeoutCount;
    uint16 operationTimeoutCount;
    uint16 acrcAndQ2FailureCount;

    // special modes and functions
    uint16 modeFlags;
    uint16 operationFlags;

    // distortion
    uint16 distortOperationFlags;
    uint8  distortControlSetIndex;
    uint16 distortCountProtect;
    uint16 distortCountInterval;
    uint16 distortCountConsecute;
};

extern struct SC_MAC_InstanceControlSet macControlSet[SC_MAC_NUMBER_OF_INSTANCE_SETS];

#define BROADCAST_BEARER_STATE_INBOUND_IDLE_UNLOCKED                        0
#define BROADCAST_BEARER_STATE_INBOUND_ACTIVE_UNLOCKED                      1
#define BROADCAST_BEARER_STATE_INBOUND_IDLE_LOCKED                          2
#define BROADCAST_BEARER_STATE_INBOUND_ACTIVE_LOCKED                        3

#define FIXED_PART_CAPABILITY_RFPI_VALID_ACCOUNTED                          0x0001
#define FIXED_PART_CAPABILITY_RFPI_VALID_LOCKED                             0x0002
#define FIXED_PART_CAPABILITY_STATIC_SYSTEM_INFORMATION_VALID               0x0004
#define FIXED_PART_CAPABILITY_FIXED_PART_CAPABILITY_VALID                   0x0008
#define FIXED_PART_CAPABILITY_EXTENDED_FIXED_PART_CAPABILITY_VALID          0x0010
#define FIXED_PART_CAPABILITY_EXTENDED_FIXED_PART_CAPABILITY_PART2_VALID    0x0020
#define FIXED_PART_CAPABILITY_MULTI_FRAME_NUMBER_VALID                      0x0040
#define FIXED_PART_CAPABILITY_FULL_BLIND_SLOT_INFO_VALID                    0x0080
#define FIXED_PART_CAPABILITY_SWISSVOICE_COMPATIBLE_FLAG                    0x0100
#define FIXED_PART_CAPABILITY_PERSISTENT_REGISTRATION                       0x0200
#define FIXED_PART_CAPABILITY_EVALUATED                                     0x8000
                        
#define MAC_T207_MAX_INVALID_FRAME0_CRC_COUNT                               31      // T207 = 5 sec * 100 frames/sec / 16 frames/multiframes = 31,25
#define MAC_T208_MAX_NO_NT_WITH_PARI_COUNT                                  2000    // T208 = 20 sec * 100 frames/sec = 2000
    
#define SC_MAC_MAX_B_FORMAT_MESSAGE_LENGTH                                  26

#define SLOT_FIRST_LAST_STATE_FIRST_SLOT_AWAITED                            0
#define SLOT_FIRST_LAST_STATE_LAST_SLOT_AWAITED                             1

#define MULTIFRAME_AND_FRAME_NUMBER_WRAP_MASK                               0x0FFFFFFFL
#define MULTIFRAME_AND_FRAME_NUMBER_FRAME_NUMBER_MASK                       0x0000000FL

#define SC_MAC_CALIBRATION_STATE_IDLE                                       0
#define SC_MAC_CALIBRATION_STATE_RUN_CALIBRATION                            1
#define SC_MAC_CALIBRATION_STATE_IN_RECALIBRATION                           2

#define SC_MAC_PT_CACHE_ELEMENTS_MAX                                        12

struct SC_MAC_InboundBroadcastBearerControlSet
{
    // mode settings
    uint8  searchMode;

    // inbound broadcast bearer state and instance
    uint8  state;
    uint8  instanceIndex;

    // predictive broadcast bearer instance and
    uint8  predictiveInstanceIndex;
    uint8  predictiveCarrierFrequency;
    
    // frame and lock control
    uint8  slotFirstLastState;
    uint8  lastRxSlotNumber;
    uint32 multiframeAndFrameNumber;
    uint8  t207InvalidFrame0CRCCount;
    uint16 t208NoNTWithPARICount;

    // fixed part capabilities
    uint16 capabilitiesValidFlags;
    uint8  rfpi[5];
    uint8  staticSystemInformation[5];
    uint8  fixedPartCapabilities[5];
    uint8  extendedFixedPartCapabilities[5];
    uint8  extendedFixedPartCapabilitiesPart2[5];

    // broadcast bearer contents
    uint8  primaryReceiveCarrier;
    uint8  blindFullSlotInfo[2];
    uint8  blindLongSlotInfo[2];

    // transfer pt cache
//    uint8  transferPagingCacheValid;
//    uint8  transferPagingCache[6];
    uint8  ptCacheBuffer[SC_MAC_PT_CACHE_ELEMENTS_MAX][6];
    uint8  ptCacheNextIn;
    uint8  ptCacheNextOut;

    // calibration
    uint8  calibrationState;
    uint16 dipCommandBackup;

    // crypt to fixed part
    uint8  rsValue[8];
    uint8  dckToFixedPart[8];
    uint8  resToFixedPart[4];
};

extern struct SC_MAC_InboundBroadcastBearerControlSet inboundBroadcastBearerControlSet;

#define SC_MAC_OUTBOUND_DUMMY_BEARER_CLOSE_COUNTDOWN_STANDARD   4   // number of multiframes to wait; one step is wait for frame 0
#define SC_MAC_OUTBOUND_DUMMY_BEARER_CLOSE_COUNTDOWN_FAST       2   // if we need this slot for inbound dummy bearer immediately

typedef enum
{
   SC_MAC_PT_INFO_CYCLE_P0,
   SC_MAC_PT_INFO_CYCLE_P1,
   SC_MAC_PT_INFO_CYCLE_P2,
   SC_MAC_PT_INFO_CYCLE_P3,
   SC_MAC_PT_INFO_CYCLE_LAST
} SC_MAC_PT_INFO_CYCLE;

typedef enum
{
   SC_MAC_PT_BLIND_SLOT_INFO_CYCLE_FULL_PREPARE,
   SC_MAC_PT_BLIND_SLOT_INFO_CYCLE_FULL_SEND,
   SC_MAC_PT_BLIND_SLOT_INFO_CYCLE_LONG_PREPARE,
   SC_MAC_PT_BLIND_SLOT_INFO_CYCLE_LONG_SEND,
} SC_MAC_PT_BLIND_SLOT_INFO_CYCLE;

struct SC_MAC_OutboundBroadcastBearerControlSet
{
    // outbound broadcast bearer instance
    uint8 instanceIndex;

    // repeater number
    uint8 rpn;

    // delay to close old bearer
    uint8 closeCounter;

    // broadcast bearer contents
    uint8 qtInfoCycle;
    uint8 ptInfoCycle;
    uint8 primaryReceiveCarrier;
    uint8 blindSlotInfo[2];
    uint8 ptBlindSlotInfoCycle;
};

extern struct SC_MAC_OutboundBroadcastBearerControlSet outboundBroadcastBearerControlSet;

#define SC_MAC_RSSI_RESET_VALUE     0x40
#define SC_MAC_RSSI_MARGIN          10

struct SC_MAC_RssiSlotValueSet
{
    uint8 rssiOnSlot[SC_NUMBER_OF_SLOT_TUPEL];
};

struct SC_MAC_RssiValueSets
{
    struct SC_MAC_RssiSlotValueSet rssiOnCarrier[SC_NUMBER_OF_CARRIERS];
};

extern struct SC_MAC_RssiValueSets rssiValueSets;

#define SC_MAC_NUMBER_OF_DISTORTION_CONTROL_SETS SC_MAC_NUMBER_OF_INSTANCE_SETS

struct SC_MAC_DistortionControlSet
{
    uint8  distortPMID[3];
    uint16 distortFlags;
    uint16 distortValueProtect;
    uint16 distortValueInterval;
    uint16 distortValueConsecute;
};

extern struct SC_MAC_DistortionControlSet distortionControlSet[SC_MAC_NUMBER_OF_DISTORTION_CONTROL_SETS];

void SC_MAC_Init();
void SC_XBC_Task( uint8 instanceIndex, BurstDataStruc XDATA *RxPtr, BurstDataStruc XDATA *TxPtr);
#endif
 
