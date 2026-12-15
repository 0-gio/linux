#ifndef __MINIGAP_H
#define __MINIGAP_H

#include "driver/dect_src/iinfoele.h"

/*#ifdef _FP_
   #include "driver/dect_src/prot_int_fp.h"   // temp !!
#endif */


// Definitions for alert broadcast:

// Ring patterns, see 8.2.1 in EN 300 175-5
typedef enum
{
   CBI__ALERTING_ON__PATTERN_0 = 0x00,
   CBI__ALERTING_ON__PATTERN_1 = 0x01,
   CBI__ALERTING_ON__PATTERN_2 = 0x02,
   CBI__ALERTING_ON__PATTERN_3 = 0x03,
   CBI__ALERTING_ON__PATTERN_4 = 0x04,
   CBI__ALERTING_ON__PATTERN_5 = 0x05,
   CBI__ALERTING_ON__PATTERN_6 = 0x06,
   CBI__ALERTING_ON__PATTERN_7 = 0x07,
   CBI__ALERTING_ON__CONTINUOUS = 0x08,
   CBI__INCOMMING_CALL_RELEASED_BY_THE_FP = 0x0A,
   CBI__INCOMMING_CALL_HAS_BEEN_ANSWERED = 0x0B,
   CBI__ALERTING_OFF = 0x0F
} ENUM8(AlertBroadcastRingPatternType);

typedef struct
{
   PrimitiveType                   PrimitiveIdentifier;      // must be FP_ALERT_BROADCAST_REQ
   AlertBroadcastRingPatternType   RingPattern;
} ___linux_packed___ FpAlertBroadcastReq;

typedef struct
{
   PrimitiveType                   PrimitiveIdentifier;      // must be PP_ALERT_BROADCAST_IND
   AlertBroadcastRingPatternType   RingPattern;
} ___linux_packed___ PpAlertBroadcastInd;


// CLMS
typedef struct
{
   PrimitiveType PrimitiveIdentifier;    // Must be FP_MNCL_UNITDATA_REQ.
   uint8 Length;
   uint8 Discriminator;
   uint16 Addr;
   uint8 Info[1];
} ___linux_packed___ FpMnclUnitDataReqType;

typedef struct
{
   PrimitiveType PrimitiveIdentifier;    // Must be PP_MNCL_UNITDATA_IND.
   uint8 Length;
   uint8 Info[1];
} ___linux_packed___ PpMnclUnitDataIndType;

typedef struct
{
   PrimitiveType PrimitiveIdentifier;    // Must be PP_MNCL_UNITDATA_REQ.
   uint8 Length;
   uint8 Repeat;
   uint8 Info[1];
} ___linux_packed___ PpMnclUnitDataReqType;

typedef struct
{
   PrimitiveType PrimitiveIdentifier;    // Must be FP_MNCL_UNITDATA_IND.
   uint8 Length;
   uint8 Info[1];
} ___linux_packed___ FpMnclUnitDataIndType;


// User authentication
typedef struct
{
   PrimitiveType PrimitiveIdentifier;    // Must be PP_MNMM_PP_AUTHENTICATE_UPI_IND.
} ___linux_packed___ PpMnmmUserAuthUpiIndType;

typedef struct
{
   PrimitiveType PrimitiveIdentifier;    // Must be PP_MNMM_PP_AUTHENTICATE_ACC.
   uint8         bUpiArr[4];
} ___linux_packed___ PpMnmmUserAuthUpiResType;


// Protocol interface.
typedef enum
{
   CALLCLASS__EXT,
   CALLCLASS__INT,
   CALLCLASS_SERVICE,
   CALLCLASS_EMERGENCY,
   CALLCLASS_EXTHANDOVER,
   CALLCLASS_EXT_DATA,
   CALLCLASS_INT_DATA,
   CALLCLASS__EXT_GROUP,
   CALLCLASS_EXT_DATA_DOUBLE_SLOT,
   CALLCLASS__EXT_DOUBLE_SLOT
} ENUM8(minigap_CallClassType);


extern void FpMnccSetupInd(uint8 *MailPtr, minigap_CallClassType *CallClass, uint8 *bIwuLength, uint8 **bIwuPtr);
extern void FpSendMnccSetupReq(uint8 bPpNr, minigap_CallClassType Type, uint8 bCallingPartyNumberLength, uint8 *bCallingPartyNumber, uint8 bIwuLength, uint8 *bIwuPtr);
extern void FpSendMnccMessageWithProgress(uint8 bPpNr, PrimitiveType Prim);
extern void FpSendMnccMessageWithIwu (uint8 bPpNr, PrimitiveType Prim, uint8 IwuLength, uint8 *IwuData);
extern void FpSendMnccSignal(uint8 bPpNr, uint8 bSignal);
extern void FpSendMnccSignal2(uint8 bPpNr, uint8 bSignal);
extern void FpSendReleaseReject(uint8 bPpNr, PrimitiveType Prim, ReleaseReasonType Reason);
#ifdef CATIQ
extern void FpSendMnccMessageUniversalResponse( uint8         bPpNr, 
                                                PrimitiveType Prim,
                                                uint8         sendProgressIndication,
                                                uint8         signalValue,
                                                uint8         IwuLength, 
                                                uint8         *IwuData,
                                                uint8         codec_list,
                                                uint8         lineId,
                                                uint8         callId,
                                                uint8         delayType,
                                                uint8         callState);
extern void FpSendMnccMessageServiceChangeRequest( uint8 bPpNr, uint8 codec_list, uint8 changeModeMasterSlave);
extern void FpSendMnccMessageIWUInfoRequest( uint8 bPpNr, uint8 codec_list);
#endif

#ifdef PROTOCOL_MULTIPLE_CC_INSTANCES
extern void PpSendMnccSetupReq(uint8 bInstance, minigap_CallClassType Type, uint8 bIwuLength, uint8 *bIwuPtr);
extern void PpSendIwuToIwu(uint8 bInstance, uint8 bLength, uint8 *bIwuPtr);
#else
   #if PROJCFG_PP_MM_INSTANCES > 1
      extern void PpSendMnccSetupReq_ExtHandover(uint8 bInstanceNr, minigap_CallClassType Type, uint8 bIwuLength, uint8 *bIwuPtr);
      extern void PpSendIwuToIwu_ExtHandover(uint8 bInstanceNr, uint8 bLength, uint8 *bIwuPtr);
   #endif
   extern void PpSendMnccSetupReq(minigap_CallClassType Type, uint8 bIwuLength, uint8 *bIwuPtr);
   extern void PpSendIwuToIwu(uint8 bLength, uint8 *bIwuPtr);
#endif
extern void PpSendMnmmAccessRightsReq(uint8 bAcArr[4], uint8 bEnrollmentNr);

#ifdef PROTOCOL_ENABLE_CISS
extern void FpSendMnssSetupReq(uint8 bPpNr, uint8 bInformationLength, uint8 *bInformationPtr);
extern void FpSendMnssFacilityReq(uint8 bPpNr, uint8 bInformationLength, uint8 *bInformationPtr);
extern void FpSendMnssReleaseReq(uint8 bPpNr, uint8 bInformationLength, uint8 *bInformationPtr);
#endif

// General message format for most messages between CC and BASECTRL
typedef struct
{
   PrimitiveType               PrimitiveIdentifier;
   uint8                       bLocalNo;
   uint8                       bPacketLength;
   uint8                       bData[1];
} ___linux_packed___ FpMnccGeneralDataType;

// Messages between USERTASK and protocol
typedef struct
{
   PrimitiveType               PrimitiveIdentifier;
   uint8                       bLocalNo;
   uint8                       bPacketLength;
   uint8                       bData[1];
} ___linux_packed___ PpMnccGeneralDataType;

typedef struct
{
   PrimitiveType               PrimitiveIdentifier;
   uint8                       bAcArr[4];
   uint8                       bEnrollmentNr;
   uint8                       bIwuLength;
   uint8                       bIwuDataArr[1];
} ___linux_packed___ PpMnmmAccessRightsReqType;

typedef struct
{
   PrimitiveType               PrimitiveIdentifier;
   uint8                       bHsNr;
   uint8                       fKnownFp;
} ___linux_packed___ PpMnmmAccessRightsAccType;

typedef struct
{
   PrimitiveType               PrimitiveIdentifier;
   uint8 bFpNumber;
   uint8 bRfpiArr[5];
} ___linux_packed___ recPpMacLockCfmType;

typedef struct
{
   PrimitiveType               PrimitiveIdentifier;
   uint8                       bNumberOfExcludeFp;
   uint8                       bExcludeData[1];
} ___linux_packed___ recPpMacLockReqType;

typedef struct
{
   PrimitiveType               PrimitiveIdentifier;
   uint8 bRfpiArr[5];
   #ifdef PROTOCOL_REPEATER
      uint8 bPli;
   #endif
} ___linux_packed___ recPpMacLockParkReqType;

typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bEmcHighByte;
   uint8          bEmcLowByte;
   uint8          bLength;
   uint8          bData[1];
} ___linux_packed___ recPpProprietaryIndType;

typedef struct
{
   PrimitiveType       PrimitiveIdentifier;
   uint8               bEscapeDataInd[2];
} ___linux_packed___ recPpEscapePtIndType;

typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bLocalNo;
   uint8          bEmcHighByte;
   uint8          bEmcLowByte;
   uint8          bLength;
   uint8          bData[1];
} ___linux_packed___ recFpProprietaryIndType;


typedef struct
{
   PrimitiveType               PrimitiveIdentifier;
   uint8                       bLocalNo;
#if defined(CATIQ)
   uint8                       codec_list_capabilities;
#endif
   uint8                       bIwuLength;
   uint8                       bIwuDataArr[1];
} ___linux_packed___ FpMnmmAccessRightsIndType;

typedef struct
{
  uint8  max_row;   /* highest bit reserved */
  uint8  max_col;   /* highest bit reserved */
} ___linux_packed___ FpMnmmTerminalCapType;

typedef struct
{
   PrimitiveType               PrimitiveIdentifier;
   uint8                       bLocalNo;
   uint8                       codec_list_capabilities;
   FpMnmmTerminalCapType       TerminalCap;
   uint8                       TerminalCapAdditionalOptions;
   uint8                       bEscToPropDataArr[1];
} ___linux_packed___ FpMnmmLocateIndType;


// callback function for sending proprietary information in locate accept.
extern void callback_GetProprietaryInLocateData(uint8 *bDataPtr);
extern uint8 callback_GetProprietaryInLocateLength(void);
extern void callback_GetProprietaryInLocateRequestData(uint8 *bDataPtr);
extern uint8 callback_GetProprietaryInLocateRequestLength(void);
extern void callback_GetIwuInLocateData(uint8 bPpNr, uint8 bIwuNr, uint8 *bDataPtr);
extern uint8 callback_GetIwuInLocateLength(uint8 bPpNr, uint8 bIwuNr);


// Maildefinitions for PP to PP.
typedef struct
{
   PrimitiveType               PrimitiveIdentifier;
   uint16                      wGroupId;
   uint8                       bHandsetNo;
} ___linux_packed___ recPpToPpEnterReqType;

typedef struct
{
   PrimitiveType               PrimitiveIdentifier;
   uint8                       bHandsetNo;
} ___linux_packed___ recPpToPpSetupReqType;

typedef struct
{
   PrimitiveType               PrimitiveIdentifier;
   uint8                       bHandsetNo;
} ___linux_packed___ recPpToPpSetupIndType;


#ifdef PROTOCOL_MULTIPLE_ENROLL
#define NUMBER_FP_ENROLL 64
extern uint8 XDATA bUsedProtocolInstances[PROJCFG_FP_CC_INSTANCES];
extern uint8 XDATA bUsedLocalNumbers[PROJCFG_FP_CC_INSTANCES];

#define PROTOCOL_ALLOCATE_CC   0x01
#define PROTOCOL_ALLOCATE_MM   0x02
#define PROTOCOL_ALLOCATE_DLC  0x04
#define PROTOCOL_ALLOCATE_CCF  0x08

extern uint8 minigap_fp_AllocateProtocolInstance(uint8 bTask, uint8 bLocalNumber);
extern void minigap_fp_FreeProtocolInstance(uint8 bTask, uint8 bInstance);
#endif

#ifdef PROTOCOL_SYNCRONIZE_TIMER
extern void SyncronizeUserTimerFp(uint32 MultiFrameNumber);
extern void SyncronizeUserTimerPp(uint32 MultiFrameNumber);
#endif

#if defined(CATIQ)
#define CODEC_ID_AVM( codec_id ) (( codec_id ) == CODEC_ID_726 ? CODEC_ID_AVM_726 : ( codec_id ) == CODEC_ID_722 ? CODEC_ID_AVM_722 : CODEC_ID_AVM_726 ) 
#define CODEC_ID( codec_id_avm ) (( codec_id_avm ) == CODEC_ID_AVM_726 ? CODEC_ID_726 : ( codec_id_avm ) == CODEC_ID_AVM_722 ? CODEC_ID_722 : CODEC_ID_726 ) 
/* #define GET_N_CODECS( codec_list ) ((( uint8 )(( codec_list ) >> 6 )) & 0x3 ) */
int fp_handle_codec_list( uint8 *p_ie, uint8 *p_dst, uint16 dst_len );
uint8 codec_list_ie_to_byte( IeCodecListType *p_ie_codec_list );
uint8 byte_to_codec_list_ie( uint8 codec_list, IeCodecListType *p_ie_codec_list );
#endif

#endif

