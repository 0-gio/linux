#ifndef __MINIGAP_H
#define __MINIGAP_H

#include <Iinfoele.h>

/*#ifdef _FP_
   #include <modules\interfaces\minigap\fp\prot_int_fp.h>   // temp !!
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
} FpAlertBroadcastReq;

typedef struct
{
   PrimitiveType                   PrimitiveIdentifier;      // must be PP_ALERT_BROADCAST_IND
   AlertBroadcastRingPatternType   RingPattern;
} PpAlertBroadcastInd;


// CLMS
typedef struct
{
   PrimitiveType PrimitiveIdentifier;    // Must be FP_MNCL_UNITDATA_REQ.
   uint8 Length;
   uint8 Discriminator;                  /* for CLMS-Fixed Header */
   uint16 Addr;                          /* Broadcast Address for CLMS-Fixed Header */
   uint8 Info[1];
} FpMnclUnitDataReqType;

typedef struct
{
   PrimitiveType PrimitiveIdentifier;    // Must be PP_MNCL_UNITDATA_IND.
   uint8 Length;
   uint8 Info[1];
} PpMnclUnitDataIndType;

typedef struct
{
   PrimitiveType PrimitiveIdentifier;    // Must be PP_MNCL_UNITDATA_REQ.
   uint8 Length;
   uint8 Repeat;
   uint8 Info[1];
} PpMnclUnitDataReqType;

typedef struct
{
   PrimitiveType PrimitiveIdentifier;    // Must be FP_MNCL_UNITDATA_IND.
   uint8 Length;
   uint8 Info[1];
} FpMnclUnitDataIndType;


// User authentication
typedef struct
{
   PrimitiveType PrimitiveIdentifier;    // Must be PP_MNMM_PP_AUTHENTICATE_UPI_IND.
} PpMnmmUserAuthUpiIndType;

typedef struct
{
   PrimitiveType PrimitiveIdentifier;    // Must be PP_MNMM_PP_AUTHENTICATE_ACC.
   uint8         bUpiArr[4];
} PpMnmmUserAuthUpiResType;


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
extern void FpSendMnccSignal(uint8 bPpNr, uint8 bSignal);
extern void FpSendIwuToIwu(uint8 bPpNr, uint8 bLength, uint8 *bIwuPtr);
extern void FpSendReleaseReject(uint8 bPpNr, PrimitiveType Prim, ReleaseReasonType Reason);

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

extern void PpSendMnssSetupReq(uint8 bInformationLength, uint8 *bInformationPtr);
extern void PpSendMnssFacilityReq(uint8 bInformationLength, uint8 *bInformationPtr);
extern void PpSendMnssReleaseReq(uint8 bInformationLength, uint8 *bInformationPtr);
#endif

// General message format for most messages between CC and BASECTRL
typedef struct
{
   PrimitiveType               PrimitiveIdentifier;
   uint8                       bLocalNo;
   uint8                       bPacketLength;
   uint8                       bData[1];
} FpMnccGeneralDataType;

// Messages between USERTASK and protocol
typedef struct
{
   PrimitiveType               PrimitiveIdentifier;
   uint8                       bLocalNo;
   uint8                       bPacketLength;
   uint8                       bData[1];
} PpMnccGeneralDataType;

typedef struct
{
   PrimitiveType               PrimitiveIdentifier;
   uint8                       bAcArr[4];
   uint8                       bEnrollmentNr;
   uint8                       bIwuLength;
   uint8                       bIwuDataArr[1];
} PpMnmmAccessRightsReqType;

typedef struct
{
   PrimitiveType               PrimitiveIdentifier;
   uint8                       bHsNr;
   uint8                       fKnownFp;
} PpMnmmAccessRightsAccType;

typedef struct
{
   PrimitiveType               PrimitiveIdentifier;
   uint8 bFpNumber;
   uint8 bRfpiArr[5];
} recPpMacLockCfmType;

typedef struct
{
   PrimitiveType               PrimitiveIdentifier;
   uint8                       bNumberOfExcludeFp;
   uint8                       bExcludeData[1];
} recPpMacLockReqType;

typedef struct
{
   PrimitiveType               PrimitiveIdentifier;
   uint8 bRfpiArr[5];
   #ifdef PROTOCOL_REPEATER
      uint8 bPli;
   #endif
} recPpMacLockParkReqType;

typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bEmcHighByte;
   uint8          bEmcLowByte;
   uint8          bLength;
   uint8          bData[1];
} recPpProprietaryIndType;

typedef struct
{
   PrimitiveType       PrimitiveIdentifier;
   uint8               bEscapeDataInd[2];
} recPpEscapePtIndType;

typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bLocalNo;
   uint8          bEmcHighByte;
   uint8          bEmcLowByte;
   uint8          bLength;
   uint8          bData[1];
} recFpProprietaryIndType;


typedef struct
{
   PrimitiveType               PrimitiveIdentifier;
   uint8                       bLocalNo;
   uint8                       bIwuLength;
   uint8                       bIwuDataArr[1];
} FpMnmmAccessRightsIndType;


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
} recPpToPpEnterReqType;

typedef struct
{
   PrimitiveType               PrimitiveIdentifier;
   uint8                       bHandsetNo;
} recPpToPpSetupReqType;

typedef struct
{
   PrimitiveType               PrimitiveIdentifier;
   uint8                       bHandsetNo;
} recPpToPpSetupIndType;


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

#endif

