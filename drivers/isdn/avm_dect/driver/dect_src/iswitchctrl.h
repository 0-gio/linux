/****************************************************************************
*  Program/file: iBsswCtrl.h
*
*  Copyright (C) by RTX TELECOM A/S, Denmark.
*  These computer program listings and specifications, are the property of
*  RTX TELECOM A/S, Denmark and shall not be reproduced or copied or used in
*  whole or in part without written permission from RTX TELECOM A/S, Denmark.
*
*  Programmer: JJM
*
*  MODULE:
*  CONTROLLING DOCUMENT:
*  SYSTEM DEPENDENCIES:
*
*
*  DESCRIPTION:
*
*
*
*
*
****************************************************************************/

/****************************************************************************
*                                  PVCS info
*****************************************************************************

$Author:   JJM  $
$Date:   08 Nov 2004 16:33:42  $
$Revision:   1.24  $
$Modtime:   08 Nov 2004 11:43:46  $
$Archive:   J:/sw/Modules/Interfaces/SwitchCtrl/vcs/iSwitchCtrl.h_v  $

*/

#ifndef I_SWITCH_CTRL_H
#define I_SWITCH_CTRL_H

/****************************************************************************
*                               Include files
****************************************************************************/
//#include "driver/os_src/lay4msg.h"
//#include "driver/os_src/ilay4com.h"
// #include "driver/os_src/lay4msg.h"
#include "driver/dect_src/swctrlcfg.h"
//#include "driver/dect_src/iminigap.h"


/****************************************************************************
*                              Macro definitions
****************************************************************************/


/****************************************************************************
*                     Enumerations/Type definitions/Structs
****************************************************************************/
#ifdef SW_UINT16_EI
#error *************** TESTERROR, file: modules/interfaces/switchctrl/iswitchctrl.h, line: 57
  typedef uint16 SwCallEIType;
  #define SW_EI_NONE  0xffff
#else
  typedef uint8 SwCallEIType;
  #define SW_EI_NONE  0xff
#endif

typedef uint8 SwCcEIType;

typedef enum
{
  SW_AUDIO_CMD_OPEN,
  SW_AUDIO_CMD_CLOSE,
  SW_AUDIO_CMD_MUTE   = 0x05,
  SW_AUDIO_CMD_UNMUTE = 0x06

} ENUM8(SwAudioCmdType);

typedef enum
{
   SW_MESSAGE_CALL_SETUP               = 0x40,
   SW_DECT_ISDN_IIP                    = 0x70,
   SW_NORMAL_CALL_SETUP                = 0x80,
   SW_INTERNAL_CALL_SETUP              = 0x90,
   SW_EMERGENCY_CALL_SETUP             = 0xA0,
   SW_SERVICE_CALL_SETUP               = 0xB0,
   SW_EXTERNAL_HAND_OVER_CALL_SETUP    = 0xC0,
   SW_SUPPLEMENTARY_SERVICE_CALL_SETUP = 0xD0,
   SW_OA_M_CALL_SETUP                  = 0xE0,
   SW_CALL_CLASS_RESERVED              = 0xF0
} ENUM8(SwCallClassType);

/****************************************************************************
*                           Global variables/const
****************************************************************************/


/****************************************************************************
*                             Function prototypes
****************************************************************************/



/****************************************************************************
* Switch-control EI-macro's.
****************************************************************************/

//
// SW_GET_EI_IN, whenever the switch-control generates/assigns an EI to a client-task
// connection this macro is used (incoming call seen from the client-task)
//
#define SW_GET_EI_IN(ei_tid, ei_iid, ei_t) ((SwCallEIType)(ei_tid|SW_EI_DIR_IN|ei_t|(ei_iid&0x7)))


//
// SW_GET_EI_OUT
// Macro used by the client-task to obtain an ei for an outgoing
// call. The ei obtained in this way is unique
//
#define SW_GET_EI_OUT(ei_tid, ei_iid, ei_t) ((SwCallEIType)(ei_tid|SW_EI_DIR_OUT|ei_t|(ei_iid&0x7)))



/****************************************************************************
* Client-task EI-macro's.
****************************************************************************/

//
// SW_GET_EI_SERVICE_IN
// SW_GET_EI_AUDIO_IN
//  Macro's used by the client-task to obtain an ei for an incoming
//  call (service or audio-call)
//
#define SW_GET_EI_SERVICE_IN(ei_tid, ei_iid) SW_GET_EI_IN(ei_tid, ei_iid, SW_EI_TYPE_DATA)
#define SW_GET_EI_AUDIO_IN(ei_tid, ei_iid)   SW_GET_EI_IN(ei_tid, ei_iid, SW_EI_TYPE_AUDIO)

//
// SW_GET_EI_SERVICE_OUT
// SW_GET_EI_AUDIO_OUT
//  Macro's used by the client-task to obtain an ei for an incoming
//  call (service or audio-call)
//
#define SW_GET_EI_SERVICE_OUT(ei_tid, ei_iid) SW_GET_EI_OUT(ei_tid, ei_iid, SW_EI_TYPE_DATA)
#define SW_GET_EI_AUDIO_OUT(ei_tid, ei_iid)   SW_GET_EI_OUT(ei_tid, ei_iid, SW_EI_TYPE_AUDIO)


//
// Macro used by the client-task to obtain the ei-instance id
//
#undef SW_GET_EI_IID
#define SW_GET_EI_IID(ei)  (ei&0x7)


//
// Macro used by the client-task to obtain the ei-instance direction
//
#define SW_GET_EI_DIR(ei) (ei&0x10)

//
// Macro used by the client-task to obtain the ei-instance type
//
#define SW_GET_EI_TYPE(ei) (SwEITypeType)(ei&0x08)

//
// Macro used by the client-task to obtain the ei-instance type
//
#ifdef SW_UINT16_EI
  #define SW_GET_EI_TID(ei) (ei&0xFFE0)
#else
  #define SW_GET_EI_TID(ei) (ei&0xE0)
#endif


/****************************************************************************
* Enumerations/Type definitions/Structs
****************************************************************************/

// ei type-bit
typedef enum
{
  SW_EI_TYPE_AUDIO = 0x00,  // must be zero
  SW_EI_TYPE_DATA  = 0x08
} ENUM8(SwEITypeType);


// ei direction bit
typedef enum
{
  SW_EI_DIR_IN=0x00,         // must be zero
  SW_EI_DIR_OUT=0x10         // 1=indicates outgoing call from client-task
                             //
} ENUM8(SwEIDirectionType);


typedef struct
{
  uint8 Id;
  uint8 Length;
} ___linux_packed___ IwuIeHeaderType;


#ifdef TaskIdType
  #undef TaskIdType
#endif
#define  TaskIdType TaskIdentifier



// handset-id type (1,2,3,4,5,6..9)
typedef uint8 SwHsIdType;

typedef enum
{
  // Standard DECT reasons.
  SW_RR_NORMAL             = 0x00, //RELEASE_NORMAL
  SW_RR_UNEXPECTED_MESSAGE = 0x01, //RELEASE_UNEXPECTED_MESSAGE
  SW_RR_INVALID_IDENTY     = 0x08, //RELEASE_INVALID_IDENTY
  SW_RR_AUTHEN_FAILED      = 0x09, //RELEASE_AUTHEN_FAILED
  SW_RR_UNKNOWN_IDENTITY   = 0x0a, //RELEASE_UNKNOWN_IDENTITY
  SW_RR_TIMER_EXPIRY       = 0x0d, //RELEASE_TIMER_EXPIRY
  SW_RR_PARTIAL_RELEASE    = 0x0e, //RELEASE_PARTIAL_RELEASE
  SW_RR_UNKNOWN            = 0x0f, //RELEASE_UNKNOWN
  SW_RR_USER_DETACHED      = 0x10, //RELEASE_USER_DETACHED
  SW_RR_USER_OUT_RANGE     = 0x11, //RELEASE_USER_OUT_RANGE
  SW_RR_USER_UNKNOWN       = 0x12, //RELEASE_USER_UNKNOWN
  SW_RR_USER_ACTIVE        = 0x13, //RELEASE_USER_ACTIVE
  SW_RR_USER_BUSY          = 0x14, //RELEASE_USER_BUSY
  SW_RR_USER_REJECTION     = 0x15, //RELEASE_USER_REJECTION

  // Custom.
  SW_RR_IO_ERROR           = 0x51,
  SW_RR_REMOTE_ERROR       = 0x52,
  SW_RR_NOT_READY          = 0x53,
  SW_RR_DISCONNECTED       = 0x54,
  SW_RR_NO_RESOURCE        = 0x55,
  SW_RR_SETUP              = 0x71

} ENUM8(SwReleaseReasonType);

typedef enum
{
  SW_RING_PATTERN_ON_0_INT = 0x0  ,
  SW_RING_PATTERN_ON_1_EXT  =  0x1  ,
  SW_RING_PATTERN_ON_2      =   0x2 ,
  SW_RING_PATTERN_ON_3      =   0x3 ,
  SW_RING_PATTERN_ON_4      =   0x4 ,
  SW_RING_PATTERN_ON_5      =   0x5 ,
  SW_RING_PATTERN_ON_6      =   0x6 ,  // used for paging (PAGE-key function)
  SW_RING_PATTERN_ON_7      =   0x7 ,
  SW_RING_PATTERN_ON_CONT   =   0x8 ,
  SW_RING_PATTERN_RESERVED  =   0x9 ,
  SW_RING_PATTERN_IN_RELEASED = 0xa ,
  SW_RING_PATTERN_IN_ANSWERED = 0xb ,
  SW_RING_PATTERN_ALERTING_OFF = 0xf

} ENUM8(SwRingPatternType); // 4 bit ring-pattern

typedef enum
{
  SW_SIGNAL_DIAL_TONE_ON               = 0x00,
  SW_SIGNAL_RINGBACK_TONE_ON           = 0x01,
  SW_SIGNAL_INTERCEPT_TONE_ON          = 0x02,
  SW_SIGNAL_NETWORK_CONGESTION_TONE_ON = 0x03,
  SW_SIGNAL_BUSY_TONE_ON               = 0x04,
  SW_SIGNAL_CONFIRM_TONE_ON            = 0x05,
  SW_SIGNAL_ANSWER_TONE_ON             = 0x06,
  SW_SIGNAL_CALL_WAITING_TONE_ON       = 0x07,
  SW_SIGNAL_TONES_OFF                  = 0x3F,
  SW_SIGNAL_ALERT_ON_PATTERN_0_INT = 0x40,
  SW_SIGNAL_ALERT_ON_PATTERN_1 = 0x41,
  SW_SIGNAL_ALERT_ON_PATTERN_2 = 0x42,
  SW_SIGNAL_ALERT_ON_PATTERN_3 = 0x43,
  SW_SIGNAL_ALERT_ON_PATTERN_4 = 0x44,
  SW_SIGNAL_ALERT_ON_PATTERN_5 = 0x45,
  SW_SIGNAL_ALERT_ON_PATTERN_6 = 0x46,
  SW_SIGNAL_ALERT_ON_PATTERN_7 = 0x47,
  SW_SIGNAL_ALERT_ON_CONTINUOUS = 0x48,
  SW_SIGNAL_ALERT_OFF = 0x4F,

  SW_SIGNAL_CUSTOM_HOLD_TONE_ON  = 0x80,   // custom user-signal (range 80h-FFh) //Should not be
  SW_SIGNAL_CUSTOM_CONFERENCE_TONE_ON, //a part of switch interface!!!
  SW_SIGNAL_CUSTOM_NONE = 0xff

} ENUM8(SwSignalType);


typedef struct
{
  SwCallerIdType CallerId;
  SwEiTaskIdType EiTaskId;
//  uint8 MaxCallControls;
} ___linux_packed___ SwCfgCallerIdTblType;


typedef enum
{
   FC_NONE,
   FC_INVOKE=0x01,
   FC_RETURN_RESULT,
   FC_RETURN_ERROR,
   FC_REJECT
} ENUM8(eFiecComponent);

typedef enum
{
   FE_NOT_SUBSCRIBED=0,                 /* ETS 300196 defined error */
   FE_NOT_AVAILABLE=3,                  /* ETS 300196 defined error */
   FE_NOT_IMPLEMENTED=4,                /* ETS 300196 defined error */
   FE_INVALID_SERVED_USER_NR=6,         /* ETS 300196 defined error */
   FE_INVALID_CALL_STATE=7,             /* ETS 300196 defined error */
   FE_BASIC_SERVICE_NOT_PROVIDED=8,     /* ETS 300196 defined error */
   FE_NOT_INCOMING_CALL=9,              /* ETS 300196 defined error */
   FE_INTERACTION_NOT_ALLOWED=10,       /* ETS 300196 defined error */
   FE_RESOURCE_UNAVAILABLE=11,          /* ETS 300196 defined error */
   FE_INVALID_DIVERTED_TO_NR=12,        /* ETS 300207-1 defined error */
   FE_SPECIAL_SERVICE_NR=14,            /* ETS 300207-1 defined error */
   FE_DIVERSION_TO_SERVED_USER_NR=15,   /* ETS 300207-1 defined error */
   FE_INCOMING_CALL_ACCEPTED=23,        /* ETS 300207-1 defined error */
   FE_NO_OF_DIVERSION_EXCEEDED=24,      /* ETS 300207-1 defined error */
   FE_NOT_ACTIVATED=46,                 /* ETS 300207-1 defined error */
   FE_REQ_ALREADY_ACCEPTED=48,          /* ETS 300207-1 defined error */
   FE_PIN_ERROR=50,                     /* RTX defined error code */
   FE_EMC_MISMATCH                      /* RTX defined error code */
} ENUM8(eFiecErrors); /* ETS 300196, Table D.2 */

typedef enum
{
  #if (SW_CALL_CONFERENCE_SUPPORT == TRUE)
   FO_BEGIN_3PTY=4,                    /* ETS 300188-1 defined operation */
   FO_END_3PTY=5,                      /* ETS 300188-1 defined operation */
  #endif //(SW_CALL_CONFERENCE_SUPPORT == TRUE)
   FO_ECT_EXECUTE=6,                   /* ETS 300369-1 defined operation */
//   FO_ACT_DIVERSION=7,                 /* ETS 300207-1 defined operation */
//   FO_DEACT_DIVERSION=8,               /* ETS 300207-1 defined operation */
//   FO_ACT_STATUS_NOTIFY_DIV=9,         /* ETS 300207-1 defined operation */
//   FO_DEACT_STATUS_NOTIFY_DIV=10,      /* ETS 300207-1 defined operation */
//   FO_INTERROGATE_DIVERSION=11,        /* ETS 300207-1 defined operation */
//   FO_DIVERSION_INFORMATION=12,        /* ETS 300207-1 defined operation */
   FO_CALL_DEFLECTION=13,              /* ETS 300207-1 defined operation *///kan vi f� brug for den?
   FO_CALL_REROUTING=14,               /* ETS 300207-1 defined operation *///kan vi f� brug for den?
//   FO_DIVERT_LEG_INFO2=15,             /* ETS 300207-1 defined operation */
//   FO_INTERROGATE_SERVED_USER_NR=17,   /* ETS 300207-1 defined operation */
//   FO_DIVERT_LEG_INFO1=18,             /* ETS 300207-1 defined operation */
//   FO_DIVERT_LEG_INFO3=19,             /* ETS 300207-1 defined operation */
   /* Following is defined or modified by RTX */
//   FO_CCBS_REQUEST=50,                 /* ETS 300359-1 defined operation (RTX defined value) */
//   FO_CCBS_ERASE,                      /* ETS 300359-1 defined operation (RTX defined value) */
//   FO_CCBS_REMOTE_USER_FREE,           /* ETS 300359-1 defined operation (RTX defined value) */
   FO_PICKUP_CALL,                     /* Call Pickup: RTX defined operation and value *///kan vi f� brug for den?
//   FO_PICKUP_SCROLL,                   /* Call Pickup: RTX defined operation and value */
//   FO_ACT_CALL_WAITING,                /* ETS 300058-1: RTX defined operation and value */
//   FO_DEACT_CALL_WAITING,              /* ETS 300058-1: RTX defined operation and value */
//   FO_ACT_EXTLINK,                     /* Create link extensions */
//   FO_DEACT_EXTLINK,                   /* Delete extension links */
//   FO_INTERROGATE_EXTLINK,             /* Read extension links */
//   FO_FOLLOW_ME_INFO,                  /* Follow-me has been activated */
//   FO_UPDATE_HS_DATA                   /* Update handset stored data */
   FO_MAX
} ENUM8(eFiecOperations); /* ETS 300196, Table D.1: OPERATION */

typedef enum
{
   FP_GENERAL_PROBLEM,
   FP_INVOKE_PROBLEM,
   FP_RETURN_RESULT_PROBLEM,
   FP_RETURN_ERROR_PROBLEM
} ENUM8(eFiecProblems); /* ETS 300196, Table D.1: RejectComponent, problem */

typedef enum
{
   FGP_UNRECOGNIZED_COMPONENT,
   FGP_MISTYPED_COMPONENT,
   FGP_BADLY_STRUCTURED_COMPONENT
} ENUM8(eFiecGeneralProblems); /* ETS 300196, Table D.1: GeneralProblem */

typedef enum
{
   FIP_DUPLICATE_INVOCATION,
   FIP_UNRECOGNIZED_OPERATION,
   FIP_MISTYPED_ARGUMENT,
   FIP_RESOURCE_LIMITATION,
   FIP_INITIATOR_RELEASING,
   FIP_UNREGONIZED_LINKED_ID,
   FIP_LINKED_RESPONSE_UNEXPECTED,
   FIP_UNEXPECTED_CHILD_OPERATION
} ENUM8(eFiecInvokeProblem); /* ETS 300196, Table D.1: InvokeProblem */

typedef enum
{
   FRP_UNRECOGNIZED_INVOCATION,
   FRP_RETURN_RESPONSE_UNEXPECTED,
   FRP_MISTYPED_RESULT
} ENUM8(eFiecReturnResultProblem); /* ETS 300196, Table D.1: ReturnResultProblem */

typedef enum
{
   FEP_UNRECOGNIZED_INVOCATION,
   FEP_ERROR_RESPONSE_UNEXPECTED,
   FEP_UNRECOGNIZED_ERROR,
   FEP_UNEXPECTED_ERROR,
   FEP_MISTYPED_PARAMETER
} ENUM8(eFiecReturnErrorProblem); /* ETS 300196, Table D.1: ReturnErrorProblem */

typedef union
{
//   sDoActivateDiversion ActDiv;     /* ETS 300207-1, ActivationDiversion */
//   eDoProcedure         DeActDiv;   /* ETS 300207-1, DeactivationDiversion */
//   sDoActivateDiversion IntDiv;     /* ETS 300207-1, InterrogationDiversion */
//   sIeCalledPartyNumber Deflect;    /* ETS 300207-1, CallDeflection */
//   sIeCalledPartyNumber ReqCcbs;    /* ETS 300359-1, CCBSRequest (RTX defined) */
//   sIeCalledPartyNumber EraseCcbs;  /* ETS 300359-1, CCBSErase (RTX defined) */
//   sIeCalledPartyNumber CcbsFree;   /* ETS 300359-1, CCBSRemoteUserFree (RTX defined) */
//   sIeCalledPartyNumber Pickup;     /* Call pickup perform (RTX defined) */
//   sPickupScroll        PickupScroll; /* Call pickup scroll list (RTX defined) */
//   BYTE                 ExtLink[MAX_LINKED_EXT]; /* Linked extensions */
//   char                 UserName[MAX_NAME_CHARS]; /* User name */
//   char                 Pin[MAX_PIN_DIGITS]; /* SSC match */
  SwCallEIType HeldEi;   // ECT, 3PTY
//   BYTE                 FollowMeExt;
} ___linux_packed___ sFiecOperationData; /* Additional data for operations, used in Invoke and ReturnResult */


typedef struct
{
   eFiecOperations Operation;
   sFiecOperationData Od;
} ___linux_packed___ sFiecInvoke; /* ETS 300196, Table D.1: InvokeComponent */

typedef struct
{
   eFiecOperations Operation;
   sFiecOperationData Od;
} ___linux_packed___ sFiecReturnResult; /* ETS 300196, Table D.1: ReturnResultComponent */

typedef struct
{
   eFiecProblems Problem;
   union
   {
      eFiecGeneralProblems Gp;
      eFiecInvokeProblem Ip;
      eFiecReturnResultProblem Rp;
      eFiecReturnErrorProblem Ep;
   } Pt;
} ___linux_packed___ sFiecReject; /* ETS 300196, Table D.1: RejectComponent */


typedef struct
{
   eFiecComponent Component;
   union
   {
      sFiecInvoke Ic;         /* ETS 300196, Table D.1: InvokeComponent */
      sFiecReturnResult Rr;   /* ETS 300196, Table D.1: ReturnResultComponent */
//      sFiecReturnError Re;    /* ETS 300196, Table D.1: ReturnErrorComponent *///Only used for operations FO_ACT_DIVERSION and FO_DEACT_DIVERSION
      sFiecReject Rj;         /* ETS 300196, Table D.1: RejectComponent */
   } Cv;
} ___linux_packed___ sIeFacility; /* ETS 300196, Table D.1 */

typedef struct
{
  SwCallerIdType CallerId;
} ___linux_packed___ SwInfoNewOtherPartyType;

typedef enum
{
  SW_INFO_CODE_NEW_OTHER_PARTY
  #if (SW_CALL_CONFERENCE_SUPPORT == TRUE)
  ,SW_INFO_CODE_CONF
  ,SW_INFO_CODE_END_CONF
  #endif //(SW_CALL_CONFERENCE_SUPPORT == TRUE)
  ,SW_INFO_CODE_MAX
} ENUM8(SwInfoCodeType);

typedef union
{
  SwInfoNewOtherPartyType NewOtherParty;
} ___linux_packed___ SwInfoDataType;

typedef enum
{
  SW_RETRIEVE_CFM,
  SW_RETRIEVE_REJ_UNKNOWN,
  SW_RETRIEVE_MAX
} ENUM8(SwRetrieveResResultType);

typedef enum
{
  SW_HOLD_CFM,
  SW_HOLD_REJ_UNKNOWN,
  SW_HOLD_MAX
} ENUM8(SwHoldResResultType);
//
// FP_SW_STATUS_ind parameter type
//
typedef enum
{
  SW_STATUS_GROUP_NONE  = 0,

  SW_STATUS_GROUP_1  =  0x01,
  SW_STATUS_GROUP_2  =  0x02,
  SW_STATUS_GROUP_3  =  0x04,
  SW_STATUS_GROUP_4  =  0x08,
  SW_STATUS_GROUP_1234 = (SW_STATUS_GROUP_1|SW_STATUS_GROUP_2|SW_STATUS_GROUP_3|SW_STATUS_GROUP_4)


} ENUM8(SwStatusGroupType);

typedef enum
{
  // status group 1
  SW_STATUS_PAGEALL_BEGIN  = (SW_STATUS_GROUP_1<<4) ,
  SW_STATUS_PAGEALL_END     ,
  SW_STATUS_REGMODE_BEGIN,
  SW_STATUS_REGMODE_END,

  // status group 2
  SW_STATUS_LOCATION_REG   = (SW_STATUS_GROUP_2<<4) ,
  SW_STATUS_ACCRIGHTS_TERM  ,
  SW_STATUS_ACCRIGHTS_ACCEPT,

  // status group 3
  SW_STATUS_SPKPH_CON_INIT     = (SW_STATUS_GROUP_3<<4),
  SW_STATUS_SPKPH_CON_RELEASED

} ENUM8(SwStatusType);

typedef enum
{
  //
  // range 00..07 , When specifying one of these audio-configurations the switch-control
  //                looks up in table SwCfgAudioTbl for an entry that matches the present
  //                call-situation
  //
  SW_AUDIOCFG_DEFAULT =0,
  SW_AUDIOCFG_DEFAULT_SERVICE,
  SW_AUDIOCFG_RESERVED_2,
  SW_AUDIOCFG_RESERVED_3,
  SW_AUDIOCFG_CUSTOM_1,
  SW_AUDIOCFG_CUSTOM_2,
  SW_AUDIOCFG_CUSTOM_3,
  SW_AUDIOCFG_CUSTOM_4

} ENUM8(SwAudioCfgType);

typedef struct
{
  TaskIdentifier    TaskId;
  SwStatusGroupType StatusEnable;

} ___linux_packed___ SwCfgStatusTblType;

/****************************************************************************
* Primitive type definitions
****************************************************************************/


typedef struct
{
  PrimitiveType  Primitive; // == INITTASK

} ___linux_packed___ FpSwInitTaskType; // kernel.h has no support+declaration for INITTASK



typedef struct
{
  PrimitiveType Primitive; // == FP_SW_SETUP_ind
  SwCallEIType ei;

  SwCallTypeType CallType;

  SwCallerIdType DstCallerId; // caller-id of destination call-party
  SwCallerIdType SrcCallerId;

  SwSignalType Signal;

  uint8 IwuLength;
  uint8 MultikeypadLength;
  uint8 ClipLength;
#if defined(CATIQ)
  uint8 codec_list_capabilities; 
  uint8             lineId;
  uint8             callId;
  uint8             delayType;
  uint8             callState;
#endif
  uint8 IwuData[1];
} ___linux_packed___ FpSwSetupIndType;

typedef struct
{
  PrimitiveType Primitive; // == FP_SW_SETUP_req
  SwCallEIType ei;

  SwCallTypeType CallType;

  SwCallerIdType DstCallerId; // caller-id of destination call-party

  SwCallerIdType SrcCallerId;

  SwSignalType Signal;

  uint8 IwuLength;
  uint8 MultikeypadLength;
  uint8 ClipLength;
#if defined(CATIQ)
  uint8             codec_list_capabilities;
  uint8             lineId;
  uint8             callId;
  uint8             delayType;
  uint8             callState;
#endif
  uint8 Data[1];

} ___linux_packed___ FpSwSetupReqType;

typedef struct
{
  PrimitiveType     Primitive;
  SwCallEIType      ei;

} ___linux_packed___ FpSwSetupCfmType;  // FP_SW_SETUP_cfm type

typedef struct
{
  PrimitiveType     Primitive; // FP_SW_SETUP_ACK_ind
  SwCallEIType      ei;
#if defined(CATIQ)
  uint8             codec_in_use;
  uint8             lineId;
  uint8             callId;
  uint8             delayType;
  uint8             callState;
#endif
  uint8             IwuLength;
  uint8             IwuData[1];
} ___linux_packed___ FpSwSetupAckType;

typedef struct
{
  PrimitiveType     Primitive;  // == pre-post BASECTRL_TASK -> FP_SW_CALL_PROC_req
  SwCallEIType      ei;
#if defined(CATIQ)
  uint8             codec_in_use;
  uint8             lineId;
  uint8             callId;
  uint8             delayType;
  uint8             callState;
#endif
} ___linux_packed___ FpSwCallProcType;

typedef struct
{
  PrimitiveType     Primitive;  // == pre-post BASECTRL_TASK -> FP_SW_ALERT_req or FP_SW_ALERT_ind
  SwCallEIType      ei;
#if defined(CATIQ)
  uint8             codec_in_use;
#endif
} ___linux_packed___ FpSwAlertType;

#define FP_SW_FLG_CONNECT_NO_AUTH 0x01

typedef struct
{
  PrimitiveType     Primitive; // == pre-post BASECTRL_TASK FP_SW_CONNECT_req or FP_SW_CONNECT_ind
  SwCallEIType      ei;
#if defined(CATIQ)
  uint8             codec_in_use;
  uint8             lineId;
  uint8             callId;
  uint8             delayType;
  uint8             callState;
#endif
  uint8             flags;      /* FP_SW_FLG_CONNECT_... */
  uint8             Length;
  uint8             Data[1];
} ___linux_packed___ FpSwConnectType;

typedef struct
{
  PrimitiveType     Primitive; // == FP_SW_CONNECT_cfm
  SwCallEIType      ei;
} ___linux_packed___ FpSwConnectCfmType;


typedef struct
{
  PrimitiveType     Primitive; // == FP_SW_CONNECT_res
  SwCallEIType      ei;

} ___linux_packed___ FpSwConnectResType;



typedef struct
{
 PrimitiveType     Primitive;  // == FP_SW_MULTIKEYPAD_ind
 SwCallEIType      ei;
 uint8             InfoLength;
 uint8             KeyPadInfo[1];

} ___linux_packed___ FpSwMultiKeyPadIndType;

typedef FpSwMultiKeyPadIndType FpSwMultiKeyPadReqType;

typedef struct
{
 PrimitiveType     Primitive;  // == FP_SW_MULTIDISPLAY_ind
 SwCallEIType      ei;
 uint8             InfoLength;
 uint8             DisplayInfo[1];
} ___linux_packed___ FpSwMultiDisplayIndType;

typedef FpSwMultiDisplayIndType FpSwMultiDisplayReqType;



#define SW_IWUDATA_CODE 0
#define SW_IWUDATA_DATA 1

typedef struct
{
  PrimitiveType     Primitive;   // == FP_SW_IWUTOIWU_req
  SwCallEIType      ei;
  uint8             Length;
  uint16            Emc;
  uint8             Mode;   /* 0: IWU info, 1: ESCAPE_TO_PROPRIETARY info, 2: IWU facility*/
  uint8             IwuData[1];   // first byte is the IwuCode
} ___linux_packed___ FpSwIwuToIwuReqType;


typedef struct
{
  PrimitiveType     Primitive;   // == FP_SW_IWUTOIWU_ind
  SwCallEIType      ei;
  uint8             Length;
  uint16            Emc;
  uint8             Mode;   /* 0: IWU info, 1: ESCAPE_TO_PROPRIETARY info, 2: IWU facility*/
  uint8             IwuData[1];   // first byte is the IwuCode

} ___linux_packed___ FpSwIwuToIwuIndType;


#ifdef PROTOCOL_AVM_EXT
typedef struct
{
  PrimitiveType  Primitive;
  SwCallEIType ei;
  uint8 Length;
  uint8 Data[1];
} ___linux_packed___ FpSwDataSendReqType;
#endif

#if defined(CATIQ)
typedef struct
{
 PrimitiveType     Primitive;  // == FP_SW_CODEC_ind 
 SwCallEIType      ei;
 uint8             codec_list;
} ___linux_packed___ FpSwCodecIndType;

typedef struct
{
 PrimitiveType     Primitive;  // ==  
 SwCallEIType      ei;
 uint8             CallId;     // is set to 0xFF if no call id in message
 uint8             LineId;     // is set to 0xFF if no line id in message
 uint8             LineType;     // is set to 0xFF if no call id in message
 uint8             CallStatus;     // is set to 0xFF if no line id in message
 uint8             CodecInUse;
} ___linux_packed___ FpSwCallInfoIndType;

typedef FpSwCallInfoIndType FpSwCallInfoReqType;

typedef enum
{
  SERVCHG_REQUEST = 1,
  SERVCHG_ACCEPT,
  SERVCHG_REJECT,
} ENUM8(ServiceChangeSubType);

typedef struct
{
   PrimitiveType        PrimitiveIdentifier;
   uint8                bConnectionEI;
   ServiceChangeSubType SubType;           /* REQ | ACCEPT | REJECT */ 
   uint8                codec_list;
} ___linux_packed___ FpSwServiceChangeType;

typedef struct
{
   PrimitiveType        Primitive;
   SwCallEIType         ei;
   uint8                bPcmSlot;
#ifdef CATIQ
   // this structure is following behind all data elements existing before CAT-iq extension!!!
   // ApiFpCodecListSubType codecToSetupBandwidthFor;
#endif
} ___linux_packed___ FpSwSetPcmSlotType;

#endif

typedef struct
{
  PrimitiveType       Primitive;  // == FP_SW_RELEASE_req
  SwCallEIType        ei;
  SwReleaseReasonType Reason;

} ___linux_packed___ FpSwReleaseReqType;


typedef struct
{
  PrimitiveType     Primitive;  // == FP_SW_RELEASE_ind
  SwCallEIType        ei;
  SwReleaseReasonType Reason;

} ___linux_packed___ FpSwReleaseIndType;



typedef struct
{
  PrimitiveType     Primitive;  // == FP_SW_RELEASE_res
  SwCallEIType      ei;

} ___linux_packed___ FpSwReleaseResType;



typedef struct
{
  PrimitiveType     Primitive;  // == FP_SW_RELEASE_cfm
  SwCallEIType        ei;
  SwReleaseReasonType Reason;   // reason could be useful for reporting crossing-release

} ___linux_packed___ FpSwReleaseCfmType;



typedef struct
{
  PrimitiveType     Primitive;  // == FP_SW_REJECT_ind
  SwCallEIType        ei;
  SwReleaseReasonType Reason;

} ___linux_packed___ FpSwRejectIndType;



typedef struct
{
  PrimitiveType     Primitive;  // == FP_SW_REJECT_req
  SwCallEIType      ei;
  SwReleaseReasonType Reason;

} ___linux_packed___ FpSwRejectReqType;



// CLMS
typedef struct
{
  PrimitiveType     Primitive;  // == FP_SW_UNITDATA_req
  uint8 Length;
  uint8 Discriminator;
  uint16 Addr;
  uint8 Info[1];
} ___linux_packed___ FpSwUnitDataReqType;


typedef struct
{
  PrimitiveType     Primitive;  // == FP_SW_UNITDATA_ind
  uint8 Length;
  uint8 Discriminator;
  uint16 Addr;
  uint8 Info[1];
} ___linux_packed___ FpSwUnitDataIndType;


typedef struct
{
  PrimitiveType     Primitive;  // == FP_SW_AUDIO_ind
  SwCallEIType      ei;
  SwAudioCmdType    CtrlCmd;
} ___linux_packed___ FpSwAudioIndType;



typedef struct
{
  PrimitiveType     Primitive; // == FP_SW_SIGNAL_USER_ind
  SwCallEIType      ei;
  SwSignalType      CallSignal;

} ___linux_packed___ FpSwSignalUserIndType;

typedef struct
{
  PrimitiveType     Primitive; // == FP_SW_SIGNAL_USER_req
  SwCallEIType      ei;
  SwSignalType      CallSignal;

} ___linux_packed___ FpSwSignalUserReqType;

typedef enum
{
  SW_CLIP_NO_REASON,
  SW_CLIP_UNAVAILABLE,
  SW_CLIP_PRIVATE,
  SW_CLIP_OUT_OF_AREA,
  SW_CLIP_CHECKSUM_ERROR,
  SW_CLIP_TIMEOUT,
  SW_CLIP_TIME_DATE_FORMAT_ERROR,
  SW_CLIP_NO_DATA,                 // no clip data detected
  SW_CLIP_COIN_PHONE_CALL,         // Taiwan addition
  SW_CLIP_INTERNATIONAL,            // Taiwan addition
  SW_CLIP_REASON_MAX
} ENUM8(SwReasonCodeType);

typedef SwReasonCodeType SwReasonNameType;

typedef struct
{
  SwReasonCodeType ReasonCode;
  SwReasonNameType ReasonName;
  uint8 NumberLen;
  uint8 NameLen;
  uint8 TimeDateLen;
  uint8 VmwiLen;
  uint8 NmssLen;
} ___linux_packed___ FpSwClipDataType; //Used in FP_SW_CLIP_req and FP_SW_CLIP_ind data type (added by LH)

typedef struct
{
  uint8 ReasonCode;
  uint8 ReasonName;
  uint8 NumberLen;
  uint8 NameLen;
  uint8 TimeDateLen;
  uint8 VmwiLen;
  uint8 NmssLen;
  uint8 Data[1];
} ___linux_packed___ SwClipDataType; //Used in FP_SW_CLIP_req and FP_SW_CLIP_ind data type (added by LH)

typedef struct
{
  PrimitiveType     Primitive;
  SwCallEIType      ei;
#ifdef SW_CLIP_PTR
  SwClipDataType *ClipDataPtr;
#else
  uint8             ClipLen;
  uint8             ClipData[1];
#endif

} ___linux_packed___ FpSwClipReqType; // FP_SW_CLIP_req type

typedef FpSwClipReqType FpSwClipIndType;


typedef struct
{
  PrimitiveType Primitive;
  SwCallEIType ei;
  SwInfoCodeType Code;
  SwInfoDataType Data;
} ___linux_packed___ FpSwInfoIndType; //FP_SW_INFO_ind type

typedef struct
{
  PrimitiveType     Primitive;
  SwStatusType      Status;
  uint8             Info[1];     // depends on status-code
} ___linux_packed___ FpSwStatusIndType;  // FP_SW_STATUS_ind (SwCtrl->client)


// ----------------------------------------------------------------------


typedef struct
{
  PrimitiveType     Primitive;
  SwCallEIType      ei;
  uint8             Count;

} ___linux_packed___ FpSwMeterPulseIndType;


typedef struct
{
  PrimitiveType  Primitive;   // == FP_SW_REG_MODE_req
  uint8          RegTime;     // 0=stop, n = n seconds

} ___linux_packed___ FpSwRegModeReqType;



typedef struct
{
  PrimitiveType     Primitive;   // == FP_SW_AUDIBLE_CLIP_req
  SwCallEIType      ei;

} ___linux_packed___ FpSwAudibleClipReqType;


typedef struct
{
  PrimitiveType     Primitive;   // == FP_SW_AUDIBLE_CLIP_cfm
  boolean           Success;

} ___linux_packed___ FpSwAudibleClipCfmType;


typedef struct
{
  PrimitiveType     Primitive;   // == FP_SW_AUDIO_req
  SwCallEIType      ei;
  SwAudioCfgType    AudioCfg;  //

} ___linux_packed___ FpSwAudioReqType;



typedef struct
{
  PrimitiveType     Primitive;   // == FP_SW_AUDIO_req
  SwCallEIType      ei;
  boolean           Success;  //

} ___linux_packed___ FpSwAudioCfmType;


  typedef struct
  {
    PrimitiveType     Primitive;   // == KEY_MESSAGE
    uint8             KeyCode;
  } ___linux_packed___ FpSwKeyMessage;



typedef struct
{
   PrimitiveType Primitive;
   SwCallEIType ei;
   sIeFacility Facility;
} ___linux_packed___ FpSwFacilityReqType; // FP_SW_FACILITY_req

typedef struct
{
   PrimitiveType Primitive;
   SwCallEIType ei;
   sIeFacility Facility;
} ___linux_packed___ FpSwFacilityCfmType; // FP_SW_FACILITY_req

typedef struct
{
   PrimitiveType Primitive;
   uint8 HandsetNo;
   uint8 Length;
   uint16 Emc;
   uint8 Data[1];
} ___linux_packed___ FpSwFacilityIndType; // FP_SW_FACILITY_ind

typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bLocalNo;
   uint8          bLength;
   uint8          bData[1];
} ___linux_packed___ FpSwProprietaryIndType;

typedef struct
{
  PrimitiveType Primitive;
  SwCallEIType ei;
} ___linux_packed___ FpSwHeaderType;

#ifdef SW_LOG_SUPPORT
typedef struct
{
  PrimitiveType Primitive;
  SwCallerIdType CallerId1;
  SwCallerIdType CallerId2;
} ___linux_packed___ SwLogInitIndType;

typedef SwLogInitIndType SwLogTerminateIndType;
#endif


typedef struct
{
    PrimitiveType PrimitiveIdentifier;
    uint8         bLocalNo;
#if defined(CATIQ)
    uint8         codec_list_capabilities;
#endif
    uint8         bIwuLength;
    uint8         bIwuDataArr[1];
} ___linux_packed___ SwAccessRightsIndType;

typedef struct
{
  PrimitiveType PrimitiveIdentifier;
  uint8 bLocalNo;
} ___linux_packed___ SwTermAccessRightsIndType;

typedef struct
{
    PrimitiveType PrimitiveIdentifier;
    uint8         bLocalNo;
#if defined(CATIQ)
    uint8         codec_list_capabilities;
#endif
} ___linux_packed___ SwLocateIndType;

typedef struct
{
    PrimitiveType primitiveIdentifier;
    uint8         bLocalNo;
    uint8         audioType;
    uint16        pcmSlotMask;
} ___linux_packed___ CCFMacConnectAudioAdpcmCfmType;

/***********************************************************************\
* Public utility functions
\***********************************************************************/

void SwSendIwuToIwuReq(SwCallEIType ei, uint8 Mode, uint16 Emc, uint8 nIwuLen, uint8 *pIwuPacket);
void SwSendIwuToIwuReqP0(SwCallEIType ei, uint8 nIwuCode);

void SwSetupReq(SwCallEIType ei,
//#ifndef SW_NO_CALL_TYPE
  SwCallTypeType CallType,
//#endif
  SwCallerIdType DstCallerId,
  SwCallerIdType SrcCallerId, SwSignalType Signal, uint8 IwuLength,
  uint8 MultikeypadLength, uint8 ClipLength, 
#if defined(CATIQ)
  uint8 codec_list_capabilities,
  uint8 CallId,
  uint8 LineId,
#endif
  uint8 *Data);
#if defined(CATIQ)
#define FpSwSetupReq(ei,CallType, DstCallerId, SrcCallerId, Signal, IwuLength, MultikeypadLength, ClipLength, codec_list, callId, lineId, Data) \
          SwSetupReq(ei, CallType, DstCallerId, SrcCallerId, Signal, IwuLength, MultikeypadLength, ClipLength, codec_list, callId, lineId, Data)
#else
#define FpSwSetupReq(ei,CallType, DstCallerId, SrcCallerId, Signal, IwuLength, MultikeypadLength, ClipLength, Data) \
          SwSetupReq(ei, CallType, DstCallerId, SrcCallerId, Signal, IwuLength, MultikeypadLength, ClipLength, Data)
#endif

#ifdef SW_UINT16_EI
  #define FpSwRejectReq(ei, Reason) SendMailP3(BASECTRL_TASK, FP_SW_REJECT_req, (uint8)ei, (uint8)(ei >> 8), Reason)
  #define FpSwAlertReq(ei) SendMailP2(BASECTRL_TASK, FP_SW_ALERT_req, (uint8)ei, (uint8)(ei >> 8))
  #define FpSwSetupAckReq(ei)  SendMailP2(BASECTRL_TASK, FP_SW_SETUP_ACK_req, (uint8)ei, (uint8)(ei >> 8))
  #define FpSwSignalUserReq(ei, Signal) SendMailP3(BASECTRL_TASK, FP_SW_SIGNAL_USER_req, (uint8)ei, (uint8)(ei >> 8), Signal)
  #define FpSwProgressReq(ei, Progress) SendMailP3(BASECTRL_TASK, FP_SW_PROGRESS_req, (uint8)ei, (uint8)(ei >> 8), Progress)
  #define FpSwConnectReq(ei) SendMailP2(BASECTRL_TASK, FP_SW_CONNECT_req, (uint8)ei, (uint8)(ei >> 8))
  #define FpSwReleaseReq(ei, reason) SendMailP3(BASECTRL_TASK, FP_SW_RELEASE_req, (uint8)ei, (uint8)(ei >> 8), reason)
  #define FpSwReleaseRes(ei) SendMailP2(BASECTRL_TASK, FP_SW_RELEASE_res, (uint8)ei, (uint8)(ei >> 8))
  #define FpSwHoldReq(ei) SendMailP2(BASECTRL_TASK, FP_SW_HOLD_req, (uint8)ei, (uint8)(ei >> 8))
  #define FpSwHoldCfm(ei, Reason) SendMailP3(SwGetClientTask(ei), FP_SW_HOLD_cfm, (uint8)ei, (uint8)(ei >> 8), Reason)
  #define FpSwHoldRes(ei, Reason) SendMailP3(BASECTRL_TASK, FP_SW_HOLD_res, (uint8)ei, (uint8)(ei >> 8), Reason)
  #define FpSwRetrieveRes(ei, Reason) SendMailP3(BASECTRL_TASK, FP_SW_RETRIEVE_res, (uint8)ei, (uint8)(ei >> 8), Reason)
  #define FpSwRetrieveReq(ei) SendMailP2(BASECTRL_TASK, FP_SW_RETRIEVE_req, (uint8)ei, (uint8)(ei >> 8))
  #define FpSwAudioReq(ei, CfgNumber) SendMailP3(BASECTRL_TASK, FP_SW_AUDIO_req, (uint8)ei, (uint8)(ei >> 8), CfgNumber)
  #define FpSwAudioReleaseReq(ei) SendMailP2(BASECTRL_TASK, FP_SW_AUDIO_RELEASE_req, (uint8)ei, (uint8)(ei >> 8))
#else
  #define FpSwRejectReq(ei, Reason) SendMailP2(BASECTRL_TASK, FP_SW_REJECT_req, ei, Reason)
  #define FpSwAlertReq(ei) SendMailP1(BASECTRL_TASK, FP_SW_ALERT_req, ei)
  #define FpSwSetupAckReq(ei)  SendMailP1(BASECTRL_TASK, FP_SW_SETUP_ACK_req, ei)
  #define FpSwSignalUserReq(ei, Signal) SendMailP2(BASECTRL_TASK, FP_SW_SIGNAL_USER_req, ei, Signal)
  #define FpSwProgressReq(ei, Progress) SendMailP2(BASECTRL_TASK, FP_SW_PROGRESS_req, ei, Progress)
  #define FpSwConnectReq(ei) SendMailP1(BASECTRL_TASK, FP_SW_CONNECT_req, ei)
  #define FpSwReleaseReq(ei, reason) SendMailP2(BASECTRL_TASK, FP_SW_RELEASE_req, ei, reason)
  #define FpSwReleaseRes(ei) SendMailP1(BASECTRL_TASK, FP_SW_RELEASE_res, ei)
  #define FpSwHoldReq(ei) SendMailP1(BASECTRL_TASK, FP_SW_HOLD_req, ei)
  #define FpSwHoldCfm(ei, Reason) SendMailP2(SwGetClientTask(ei), FP_SW_HOLD_cfm, ei, Reason)
  #define FpSwHoldRes(ei, Reason) SendMailP2(BASECTRL_TASK, FP_SW_HOLD_res, ei, Reason)
  #define FpSwRetrieveRes(ei, Reason) SendMailP2(BASECTRL_TASK, FP_SW_RETRIEVE_res, ei, Reason)
  #define FpSwRetrieveReq(ei) SendMailP1(BASECTRL_TASK, FP_SW_RETRIEVE_req, ei)
  #define FpSwAudioReq(ei, CfgNumber) SendMailP2(BASECTRL_TASK, FP_SW_AUDIO_req, ei, CfgNumber)
  #define FpSwAudioReleaseReq(ei) SendMailP1(BASECTRL_TASK, FP_SW_AUDIO_RELEASE_req, ei)
#ifdef PROTOCOL_AVM_EXT
  /* to do */
  #define FpSwDataSendReq(ei,Length,Data)
#endif
#endif
void FpSwClipReq(SwCallEIType ei, uint8 Length, uint8 *Data);

#ifdef HEAP_SUPPORT_REALLOC
void SwTransferClipReq(SwCallEIType ei, SwClipDataType *Data);
#endif
void FpSwSendUnitDataReq(uint8 Length, uint8 *Data);
void FpSwFacilityInvokeReq(SwCallEIType ei, eFiecComponent Comp, eFiecOperations Op, SwCallEIType HeldEi);
uint8 *iwuseek_GetIwuIe(uint8 IwuIe, uint8 *StartPtr, uint16 IwuLength);
void FpSwSendMultiKeyPadReq(SwCallEIType ei, uint8 MultiKeyPadLength, uint8 *MultiKeyPadData);
SwCallerIdType SwCcGetCallerId(SwCallEIType ei); //should be moved to protocol map interface
boolean SwAnyCallInUse(void);
#ifdef undef
uint8 *FpSwAllocAndBuildIwuPacket(IwuIeType IwuIe, uint8 IwuSubIe ,uint8 InLength, uint8 *Data, uint8 *Length);
void FpSwSendIwuPacket(SwCallEIType ei, IwuIeType IwuIe, uint8 IwuSubIe ,uint8 DataLength, uint8 *DataPtr);
#endif

#ifdef PROTOCOL_AVM_EXT
SwCallerIdType SwGetPcmCallerId (void);
SwCallerIdType SwGetHandsetNo (SwCallEIType ei);
SwCallEIType SwMapHandsetToEI (SwCallEIType ei);
void SwFreeCcs (SwCallEIType ei);
void* SwIdentifyCcLinkFromEi(SwCallEIType ei);
#endif

#ifdef HEAP_SUPPORT_REALLOC
uint8 *SwBuildAndAppendIwuPacket(uint8 IwuPacketLength, uint8 *IwuPacket,
  IwuIeType IwuIe, uint8 IwuSubIe, uint8 InLength, uint8 *Data, uint8 *Length);
#endif
#if defined(HEAP_SUPPORT_REALLOC) && defined(SW_IWU_WITHOUT_SUBIE_ENABLED)
uint8 *SwBuildAndAppendIwuWithoutSubIePacket(uint8 IwuPacketLength, uint8 *IwuPacket,
  IwuIeType IwuIe, uint8 InLength, uint8 *Data, uint8 *Length);
#endif

#endif

