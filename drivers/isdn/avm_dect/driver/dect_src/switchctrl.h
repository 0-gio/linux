/****************************************************************************
*  Program/file: BaseCtrl.h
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
$Date:   08 Nov 2004 16:34:44  $
$Revision:   1.21  $
$Modtime:   08 Nov 2004 11:28:46  $
$Archive:   J:/sw/Modules/SwitchCtrl/vcs/SwitchCtrl.h_v  $

*/

#ifndef BASECTRL_H
#define BASECTRL_H

/****************************************************************************
*                               Include files
****************************************************************************/


/****************************************************************************
*                              Macro definitions
****************************************************************************/
#define SwMailPtr ((FpSwMailType *) MailPtr)

#ifdef SW_UINT16_EI
  #define SW_GET_EI_TASKID_INDEX(ei) ((ei>>5)&0x07ff)
#else
  #define SW_GET_EI_TASKID_INDEX(ei) ((ei>>5)&0x07)
#endif
/****************************************************************************
*                     Enumerations/Type definitions/Structs
****************************************************************************/
typedef enum
{
//   SW_NOT_REGISTERED,      // 0x00 00
   SW_IDLE,                // 0x01 01
   SW_OVERLAP_SENDING,     // 0x02 02
   SW_CALL_PROCEEDING,     // 0x03 03
//   SW_CALL_DELIVERED,      // 0x04 04
   SW_CALL_PRESENT,        // 0x05 05
//   SW_CALL_PRESENT_DELAY,  // 0x06 06
//   SW_CALL_RECEIVED,       // 0x07 07
//   SW_CONNECT_PENDING,     // 0x08 08   JJM ?
   SW_ALERTING,            // 0x0C 12
   SW_RINGBACK,
   SW_CONNECT,             // 0x09 09
   SW_SERVICE,             // 0x0A 10
   SW_RELEASE_PENDING,     // 0x0B 11
   SW_CONFERENCE,          // 0x0D 13
   SW_TRANSFER,             // 0x0E 14
   SW_CC_STATE_MAX
} ENUM8(SwCcStateType);

typedef enum
{
  SW_AUX_IDLE,            // 0x01 01
  SW_AUX_HOLD_REQUEST,    // 0x02 02
  SW_AUX_CALL_HELD,       // 0x03 03
  SW_AUX_RETRIEVE_REQUEST, // 0x04 04
#ifdef SW_CALL_BACK_ON_RELEASE_HELD
  SW_AUX_RETRIVE_FOR_CALL_BACK,
#endif
#ifdef SW_CALL_BACK_ON_UNATTENDED_TRANSFER
  SW_AUX_UNATTENDED_TRANSFER,
#endif
#if defined(SW_CALL_BACK_ON_UNATTENDED_TRANSFER) || defined(SW_CALL_BACK_ON_RELEASE_HELD)
  SW_AUX_CALL_BACK,
#endif
  SW_AUX_MAX
} ENUM8(SwAuxStateType);

#ifdef SW_CALL_BACK_ON_RELEASE_HELD
typedef enum
{
  SW_SETUP_IND_TYPE,
  SW_SETUP_REQ_TYPE,
  SW_SETUP_TYPE_MAX
} ENUM8(SwSetupTypeType);
#endif

typedef struct
{
  SwCallerIdType CallerId;
  SwCallEIType ei;
} ___linux_packed___ SwCallerIdAndEi;

typedef struct
{
  bitfield AudioConnected : 1;
  bitfield Unused : 7;
} ___linux_packed___ SwCcFlagsType;

#if (SW_CALL_CONFERENCE_SUPPORT == TRUE)
typedef struct
{
  struct SwCallControlType *MasterInitCcPtr;
  struct SwCallControlType *MasterHeldCcPtr;
} ___linux_packed___ SwConferenceType;
#endif //(SW_CALL_CONFERENCE_SUPPORT == TRUE)

typedef struct SwCallControlType
{
   SwCcStateType State;    // Actual state for the subscriber
   SwCallEIType ei;              // Call reference (ei)
   SwSignalType Signal;           // Signal indicator rec with setup
   SwCallerIdType CallerId;       // Extension for this party

   struct SwCallControlType *OtherCcPtr;
   struct SwCallControlType *NextCcPtr;

   SwAuxStateType AuxState;// Auxiliary state for the subscriber
   SwCallEIType TransferCallRef; // Callref for transfering ext
//#ifndef SW_NO_CALL_TYPE
   SwCallTypeType CallType;     // Call class rec with setup
//#endif
//   SwCcFlagsType Flags;
#ifdef SW_CALL_BACK_ON_UNATTENDED_TRANSFER
   SwCallerIdType CallbackCallerId;
   uint8 TimerTicks;
#endif
   #if (SW_CALL_CONFERENCE_SUPPORT == TRUE)
   SwConferenceType *ConfPtr;      // Pointer to the active conference
   #endif //(SW_CALL_CONFERENCE_SUPPORT == TRUE)
   uint8 HandsetNo;

} ___linux_packed___ SwCallControlType;

typedef struct
{
  SwCallControlType *FirstCcPtr;
} ___linux_packed___ SwSubscriberType;


typedef union
{
  PrimitiveType Primitive;

  FpSwHeaderType Header;

  TimeOutMsgType TimeOutMsg;
  FpSwInitTaskType InitTaskMsg;

  FpSwSetupReqType FpSwSetupReq;
  FpSwReleaseReqType FpSwReleaseReq;
  FpSwConnectType FpSwConnect;
  FpSwSignalUserReqType FpSwSignalUserReq;
  FpSwFacilityReqType FpSwFacilityReq;
  FpSwMultiKeyPadReqType FpSwMultiKeyPadReq;
  FpSwMultiDisplayReqType FpSwMultiDisplayReq;
  FpSwIwuToIwuReqType FpSwIwuToIwuReq;
  FpSwUnitDataReqType FpSwUnitDataReq;
  FpSwMeterPulseIndType FpSwMeterPulseInd;
  FpSwRegModeReqType FpSwRegModeReq;
  FpSwAudioReqType FpSwAudioReq;
  FpSwKeyMessage KeyMessage;
  FpSwProprietaryIndType FpSwProprietaryInd;
  SwAccessRightsIndType SwAccessRightsInd;
  SwTermAccessRightsIndType SwTermAccessRightsInd;
  SwLocateIndType SwLocateInd;
} ___linux_packed___ FpSwMailType;

/****************************************************************************
*                           Global variables/const
****************************************************************************/
extern const SwCfgCallerIdTblType SwCfgCallerIdTbl[NUMBER_OF_SUBSCRIBERS];
extern const SwCfgStatusTblType SwCfgStatusTbl[];
#ifdef PROTOCOL_ESCAPE_TO_PROPRIETARY_IN_LOCATE_REQUEST
extern const TaskIdentifier SwCfgProprietaryTbl[];
#endif

#ifdef SW_LOG_SUPPORT
extern const TaskIdentifier SwCfgLogTbl[];
#endif

extern const TaskIdentifier SwCfgClientTaskTbl[];

/****************************************************************************
*                             Function prototypes
****************************************************************************/
void SwFreeCc(SwCallControlType *Cc);
TaskIdentifier SwGetClientTask(SwCallEIType ei);
#ifdef SW_UINT16_EI
  #define FpSwInfoInd(ei, Code, Data) SendMailP4(SwGetClientTask(ei), FP_SW_INFO_ind, (uint8)ei, (uint8)(ei >> 8), Code, Data)
  #define FpSwRejectInd(ei, Reason) SendMailP3(SwGetClientTask(ei), FP_SW_REJECT_ind, (uint8)ei, (uint8)(ei >> 8), Reason)
  #define FpSwRetrieveInd(ei) SendMailP2(SwGetClientTask(ei), FP_SW_RETRIEVE_ind, (uint8)ei, (uint8)(ei >> 8))
  #define FpSwRetrieveCfm(ei, Reason) SendMailP3(SwGetClientTask(ei), FP_SW_RETRIEVE_cfm, (uint8)ei, (uint8)(ei >> 8), Reason)
  #define FpSwHoldInd(ei) SendMailP2(SwGetClientTask(ei), FP_SW_HOLD_ind, (uint8)ei, (uint8)(ei >> 8))
  #define FpSwReleaseInd(ei, reason) SendMailP3(SwGetClientTask(ei), FP_SW_RELEASE_ind, (uint8)ei, (uint8)(ei >> 8), reason)
  #define FpSwConnectCfm(ei) SendMailP2(SwGetClientTask(ei), FP_SW_CONNECT_cfm, (uint8)ei, (uint8)(ei >> 8))
  #define FpSwAudioCfm(ei, res) SendMailP3(SwGetClientTask(ei), FP_SW_AUDIO_cfm, (uint8)ei, (uint8)(ei >> 8), res)
  #define SwReleaseCfm(ei) SendMailP2(SwGetClientTask(ei), FP_SW_RELEASE_cfm, (uint8)ei, (uint8)(ei >> 8))
#else
  #define FpSwInfoInd(ei, Code, Data) SendMailP3(SwGetClientTask(ei), FP_SW_INFO_ind, ei, Code, Data)
  #define FpSwRejectInd(ei, Reason) SendMailP2(SwGetClientTask(ei), FP_SW_REJECT_ind, ei, Reason)
  #define FpSwRetrieveInd(ei) SendMailP1(SwGetClientTask(ei), FP_SW_RETRIEVE_ind, ei)
  #define FpSwRetrieveCfm(ei, Reason) SendMailP2(SwGetClientTask(ei), FP_SW_RETRIEVE_cfm, ei, Reason)
  #define FpSwHoldInd(ei) SendMailP1(SwGetClientTask(ei), FP_SW_HOLD_ind, ei)
  #define FpSwReleaseInd(ei, reason) SendMailP2(SwGetClientTask(ei), FP_SW_RELEASE_ind, ei, reason)
  #define FpSwConnectCfm(ei) SendMailP1(SwGetClientTask(ei), FP_SW_CONNECT_cfm, ei)
  #define FpSwAudioCfm(ei, res) SendMailP2(SwGetClientTask(ei), FP_SW_AUDIO_cfm, ei, res)
  #define SwReleaseCfm(ei) SendMailP1(SwGetClientTask(ei), FP_SW_RELEASE_cfm, ei)
#endif
void FpSwFacilityInvokeCfm(SwCallEIType ei, eFiecComponent Comp, eFiecOperations Op, SwCallEIType HeldEi);
void FpSwSetupInd( SwCallEIType   ei, 
                   SwCallTypeType CallType, 
                   SwCallerIdType DstCallerId,
                   SwCallerIdType SrcCallerId, 
                   SwSignalType   Signal, 
                   uint8          IwuLength,
                   uint8          MultikeypadLength, 
                   uint8          ClipLength, 
                   uint8          *Data);
#ifdef CATIQ
void FpSwAlert( SwCallEIType ei,
                uint8        codec_in_use);
void FpSwConnect( SwCallEIType ei,
                  uint8        codec_in_use);
#endif

#ifdef SW_CALL_BACK_ON_RELEASE_HELD
void SwSetup(SwSetupTypeType SetupType, SwCallEIType ei,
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
#endif


#ifdef PROTOCOL_ESCAPE_TO_PROPRIETARY_IN_LOCATE_REQUEST
void SwSendProprietaryInd(uint8 bLocalNo, uint8 *Info, uint8 nSize);
#endif

#ifdef SW_TASKID_CC
void SwCcSendUnitDataReq(uint8 nLen, uint8 Discriminator, uint16 Addr, uint8 *pUnitData);
#endif

#endif

