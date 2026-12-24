/****************************************************************************
*  Program/file: APP_TASK.H
*
*  Copyright (C) by RTX TELECOM A/S, Denmark.
*  These computer program listings and specifications, are the property of
*  RTX TELECOM A/S, Denmark and shall not be reproduced or copied or used in
*  whole or in part without written permission from RTX TELECOM A/S, Denmark.
*
*  Programmer: SS
*
*  MODULE:
*  CONTROLLING DOCUMENT:
*  SYSTEM DEPENDENCIES:
*
*
*  DESCRIPTION: API Interface definitions
*
****************************************************************************/

/****************************************************************************
*                                  PVCS info
*****************************************************************************

$Author:   SS  $
$Date:   15 Oct 2004 14:12:36  $
$Revision:   1.8  $
$Modtime:   15 Oct 2004 11:27:58  $

*/

#ifndef __API_H
#define __API_H

/* Flags for SETUP_IND / SETUAP_ADVANCED_IND */
#define DECT_API_SETUP_IND_FLG_PRESENTATION_RESTRICTED      0x80

///////////////////////////////////////////////////////////////////////////////
// MMI IWU (Inter Working Unit) codes between PP/FP ///////////////////////////
///////////////////////////////////////////////////////////////////////////////
#define IWU_MMI_BS_GET_DIAL_MODE_REQ 0
#define IWU_MMI_BS_GET_DIAL_MODE_CFM 1
#define IWU_MMI_BS_SET_DIAL_MODE_REQ 2
#define IWU_MMI_BS_SET_DIAL_MODE_CFM 3
#define IWU_MMI_BS_UNSUBSCRIBE_REQ   4
#define IWU_MMI_BS_UNSUBSCRIBE_CFM   5
#define IWU_MMI_BS_SW_REVISION_REQ   6
#define IWU_MMI_BS_SW_REVISION_CFM   7

///////////////////////////////////////////////////////////////////////////////
// API DSP command definitions ////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
enum CmdDsp {
  CMD_DSP_CONNECT,
  CMD_DSP_DISCONNECT,
  CMD_DSP_MUTE,
  CMD_DSP_UNMUTE,
  CMD_DSP_MUTE_DEVICE,
  CMD_DSP_UNMUTE_DEVICE,
  CMD_DSP_SWITCH_TONE,
  CMD_DSP_SWITCH_OUTPUT,
  CMD_DSP_WRITE_SW_POINT,
  CMD_DSP_READ_SW_POINT,
  CMD_DSP_START_MELODY,
  CMD_DSP_START_TONE_PATTERN,
  CMD_DSP_STOP_TONE_GEN,
  CMD_DSP_START_DTMF_TONE,
  CMD_DSP_STOP_DTMF_TONE,
  CMD_DSP_INIT_BLOCK,
  CMD_DSP_ACTIVATE_BLOCK,
  CMD_DSP_DEACTIVATE_BLOCK
};

///////////////////////////////////////////////////////////////////////////////
// FP API CALL INSTANCE definitions ///////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
#define SW_EI_TYPE_AUDIO_EXT    0x00

#define SW_EI_TYPE_OUT_AUDIO    0x70
#define SW_EI_TYPE_IN_AUDIO     0x60

#define SW_EI_TYPE_IN_DATA0     0x68
#define SW_EI_TYPE_IN_DATA1     0x69
#define SW_EI_TYPE_IN_DATA2     0x6a
#define SW_EI_TYPE_IN_DATA3     0x6b
#define SW_EI_TYPE_IN_DATA4     0x6c
#define SW_EI_TYPE_IN_DATA5     0x6d
#define SW_EI_TYPE_IN_DATA6     0x6e
#define SW_EI_TYPE_IN_DATA7     0x6f

#define SW_EI_TYPE_OUT_DATA0    0x78
#define SW_EI_TYPE_OUT_DATA1    0x79
#define SW_EI_TYPE_OUT_DATA2    0x7a
#define SW_EI_TYPE_OUT_DATA3    0x7b
#define SW_EI_TYPE_OUT_DATA4    0x7c
#define SW_EI_TYPE_OUT_DATA5    0x7d
#define SW_EI_TYPE_OUT_DATA6    0x7e
#define SW_EI_TYPE_OUT_DATA7    0x7f

// CvmFpAudioOpenReqType/CvmFpAudioCloseReqType bAudioRoute emun
#define SPK_AEC_ENABLED   0x00
#define SPK_AEC_DISABLED  0x01
#define LINE_LEC_ENABLED  0x02
#define LINE_LEC_DISABLED 0x03

#define CALLCLASS__EXT_GROUP  0x07 // <- in
// #define SW_CALLTYPE_EXT_GROUP 0x0C // -> out

#define HOOKLED_ONHOOK            0x00
#define HOOKLED_OFFHOOK           0x01
#define HOOKLED_ACRIGHTS_ONHOOK   0x10
#define HOOKLED_ACRIGHTS_OFFHOOK  0x11

#define STUB_HIGHSPEED_DATA_QUEUE_SIZE 10

extern uint8 HookLedState;

///////////////////////////////////////////////////////////////////////////////
// API commands interface type definitions ////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////////
// Protocol PP: MCU_PP -> CVM_PP //////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////

// API_PP_LOCK_REQ
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bSubsriptionNo;
} ___linux_packed___ ApiPpMacLockReqType;

// API_PP_SETUP_REQ
typedef struct
{
  PrimitiveType  PrimitiveIdentifier;
  uint8          bCallClass;
  uint8          bSignal;
  uint8          bLength;
  uint8          bData[1];
} ___linux_packed___ ApiPpSetupReqType;

// API_PP_KEYPAD_REQ
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bLength;
   uint8          bData[1];
} ___linux_packed___ ApiPpKeypadReqType;

//API_PP_CONNECT_REQ
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
} ___linux_packed___ ApiPpConnectReqType;

//API_PP_ALERT_REQ
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
} ___linux_packed___ ApiPpAlertReqType;

//API_PP_RELEASE_REQ
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bReason;
} ___linux_packed___ ApiPpReleaseReqType;

//API_PP_RELEASE_RES
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
} ___linux_packed___ ApiPpReleaseResType;

//API_PP_REJECT_REQ
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bReason;
} ___linux_packed___ ApiPpRejectReqType;

// API_PP_ACCESS_RIGHTS_REQ
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bSubscriptionNo;
   uint8          AcString[4];
} ___linux_packed___ ApiPpAccessRightsReqType;

// API_PP_DELETE_SUBS_REQ
// API_PP_REMOTE_DELETE_SUBS_REQ
typedef struct
{
  PrimitiveType  PrimitiveIdentifier;
  uint8 bBaseNo;
} ___linux_packed___ ApiPpDeleteSubsReqType;

//API_PP_STOP_PROTOCOL
typedef struct
{
  PrimitiveType PrimitiveIdentifier;
} ___linux_packed___ ApiPpStopProtocolReqType;

///////////////////////////////////////////////////////////////////////////////
// Protocol PP: CVM_PP -> MCU_PP //////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////

//API_PP_LOCKED_IND
typedef struct
{
  PrimitiveType PrimitiveIdentifier;
} ___linux_packed___ ApiPpLockedindType;

//API_PP_UNLOCKED_IND
typedef struct
{
  PrimitiveType PrimitiveIdentifier;
} ___linux_packed___ ApiPpUnLockedindType;

// API_PP_SETUP_IND
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bCallClass;
   uint8          bSignal;
   uint8          bClipLength;
   uint8          bClipData[1];
} ___linux_packed___ ApiPpSetupIndType;

// API_PP_SETUP_IND (clip decode)
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bCallClass;
   uint8          bSignal;
   uint8          bClipLength;
   uint8          bClipType;
   uint8          bClipReason;
   uint8          bClipMonth;
   uint8          bClipDate;
   uint8          bClipHours;
   uint8          bClipMinutes;
   uint8          bClipNameLength;
   uint8          bClipNumberLength;
   uint8          bClipName;
   uint8          bClipNumber;
} ___linux_packed___ ApiPpSetupIndClipType;

//API_PP_CONNECT_IND
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
} ___linux_packed___ ApiPpConnectIndType;

//API_PP_CONNECT_CFM
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
} ___linux_packed___ ApiPpConnectCfmType;

//API_PP_SETUP_ACK_IND
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
} ___linux_packed___ ApiPpSetupAckIndType;

//API_PP_ALERT_IND
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
} ___linux_packed___ ApiPpAlertIndType;

//API_PP_ALERT_ON_IND
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8 bSignal;
} ___linux_packed___ ApiPpAlertOnIndType;

//API_PP_ALERT_OFF_IND
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8 bSignal;
} ___linux_packed___ ApiPpAlertOffIndType;


//API_PP_SIGNAL_ON_IND
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8 bSignal;
} ___linux_packed___ ApiPpSignalOnIndType;

//API_PP_SIGNAL_OFF_IND
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8 bSignal;
} ___linux_packed___ ApiPpSignalOffIndType;

//API_PP_RELEASE_IND
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bReason;
} ___linux_packed___ ApiPpReleaseIndType;

//API_PP_RELEASE_CFM
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
} ___linux_packed___ ApiPpReleaseCfmType;

//API_PP_REJECT_IND
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bReason;
} ___linux_packed___ ApiPpRejectIndType;

// API_PP_ACCESS_RIGHTS_CFM
typedef struct
{
   PrimitiveType               PrimitiveIdentifier;
   uint8                       bHsNr;
   uint8                       fKnownFp;
} ___linux_packed___ ApiPpAccessRightsCfmType;

//API_PP_ACCESS_RIGHTS_REJ
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bReason;
} ___linux_packed___ ApiPpAccessRightsRejType;

//API_PP_DELETE_SUBS_CFM
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
} ___linux_packed___ ApiPpDeleteSubsCfmType;

//API_PP_REMOTE_DELETE_SUBS_CFM
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
} ___linux_packed___ ApiPpRemoteDeleteSubsCfmType;

//API_PP_SW_STATUS_IND
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8 bSwStatus;
   uint8 bSwBitMask;
} ___linux_packed___ ApiPpSwStatusInd;


// CVM_FP_PLUG_STATUS_IND
// CVM_PP_PLUG_STATUS_IND
typedef struct
{
  PrimitiveType PrimitiveIdentifier;
  uint8 bPlugState;
} ___linux_packed___ CvmFpPpPlugStatusIndType;

// CVM_FP_LINE_STATUS_IND
// CVM_PP_LINE_STATUS_IND
typedef struct
{
  PrimitiveType PrimitiveIdentifier;
  uint8 bLineState;
} ___linux_packed___ CvmFpPpLineStatusIndType;

///////////////////////////////////////////////////////////////////////////////
// Protocol FP (SpeakerPhone): MCU_FP -> CVM_FP ///////////////////////////////
///////////////////////////////////////////////////////////////////////////////

typedef struct
{
  PrimitiveType PrimitiveIdentifier;
  uint8         bData[0];
} ___linux_packed___ ApiFpGeneralDataType;

typedef ApiFpGeneralDataType FpMacGeneralDataType;

// API_FP_SYS_INFO_REQ
typedef struct
{
  PrimitiveType  PrimitiveIdentifier;
  uint8 bHwMinorVersion;
  uint8 bHwMajorVersion;
  uint8 bFwMinorVersion;
  uint8 bFwMajorVersion;
} ___linux_packed___ ApiFpSysInfoReqType;

// API_FP_SYS_INFO_CFM
typedef struct
{
  PrimitiveType  PrimitiveIdentifier;
  uint8 bAcLength;      /* actual used digits */
  uint8 bAc[4];         /* max 8 bcd digits (starts left) */
  uint8 bRfpi[5];
  uint8 bDectStatus;
} ___linux_packed___ ApiFpSysInfoCfmType;

// API_FP_SYS_INFO_IND
typedef struct
{
  PrimitiveType  PrimitiveIdentifier;
  uint8 bDectStatus;
  uint8 Rfpi[5];
} ___linux_packed___ ApiFpSysInfoIndType;

// API_FP_INVOKE_ACCESS_RIGHTS_REQ
typedef struct
{
  PrimitiveType  PrimitiveIdentifier;
  uint16 wTimeout;
  uint8 BaseName[17];
} ___linux_packed___ ApiFpInvokeAccessRightsReqType;

//API_FP_DELETE_SUBS_REQ
typedef struct
{
  PrimitiveType  PrimitiveIdentifier;
  uint8 bBaseNo;
} ___linux_packed___ ApiFpDeleteSubsReqType;

// API_FP_SET_TERMINAL_CAPABILITIES
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bHandsetNo;
   uint8          bCapabilities;
} ___linux_packed___ ApiFpSetTerminalCapabilitiesType;

typedef struct
{
    uint8 length;
    uint8 codec_list;
} ___linux_packed___ ApiFpCodecListSubType;

typedef struct
{
    uint8 lineId;
    uint8 callId;
    uint8 delayType;
    uint8 callState;
} ___linux_packed___ ApiFpCallInfoType;

typedef struct
{
    PrimitiveType  PrimitiveIdentifier;
    uint8 bConnectionEI;
    uint8 lineId;
    uint8 callId;
    uint8 delayType;
    uint8 codecInUse;
} ___linux_packed___ ApiFpCallInfoIndType;

typedef ApiFpCallInfoIndType ApiFpCallInfoReqType;

typedef struct
{
    uint16 extendedPcmSlotMask;
} ___linux_packed___ ApiFpExtendedPcmSlotMaskSubType;

typedef struct
{
    uint8 extendedPcmServiceType;
} ___linux_packed___ ApiFpExtendedPcmServiceType;

// API_FP_SETUP_REQ
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bConnectionEI;
   uint8          bCallClass;
   uint8          bDstCallerId;
#ifdef CATIQ
   // this structure is following behind all data elements existing before CAT-iq extension!!!
   // ApiFpCodecListSubType codec_list_capabilities;
    // this structure is following behind all data elements existing before CAT-iq 2.0 extension!!!
    // ApiFpCallInfoType
#endif
} ___linux_packed___ ApiFpSetupReqType;

// API_FP_SETUP_ADVANCED_REQ
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bConnectionEI;
   uint8          bCallClass;
   uint8          bCallerDst;
   uint8          bSignal;
#ifdef PROTOCOL_AVM_EXT
   uint8          bIwuLength;
   uint8          bMultikeypadLength; /* called number */
#endif
   uint8          bClipLength;  /* calling number */
   uint8          bIwuData[1];
#ifdef CATIQ
   // this structure is following behind all data elements existing before CAT-iq extension!!!
   // ApiFpCodecListSubType codec_list_capabilities;
#endif
} ___linux_packed___ ApiFpSetupAdvancedReqType;

// API_FP_KEYPAD_REQ
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bConnectionEI;
   uint8          bLength;
   uint8          bData[1];
} ___linux_packed___ ApiFpKeypadReqType;

// API_FP_PAGE_REQ
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bRingTone;
   uint8          bHandsetMask;
} ___linux_packed___ ApiFpPageReqType;

// API_FP_SET_PIN
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bAc[2];
} ___linux_packed___ ApiFpSetPinType;

// API_FP_DISPLAY_REQ
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bConnectionEI;
   uint8          bLength;
   uint8          bData[1];
} ___linux_packed___ ApiFpDisplayReqType;

#define API_FP_FLG_CONNECT_NO_AUTH 0x01

//API_FP_CONNECT_REQ
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bConnectionEI;
   uint8          bLength;
   uint8          bFlags;   /* API_FP_FLG_CONNECT_... */
   uint8          bData[1]; /* for IWU / ESCTOPROP */
#ifdef CATIQ
   // this structure is following behind all data elements existing before CAT-iq extension!!!
   // ApiFpCodecListSubType codec_in_use;
    // this structure is following behind all data elements existing before CAT-iq 2.0 extension!!!
    // ApiFpCallInfoType
#endif
} ___linux_packed___ ApiFpConnectReqType;

//API_FP_ALERT_REQ
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bConnectionEI;
#ifdef CATIQ
   // this structure is following behind all data elements existing before CAT-iq extension!!!
   // ApiFpCodecListSubType codec_in_use;
#endif
} ___linux_packed___ ApiFpAlertReqType;

//API_FP_RELEASE_REQ
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bConnectionEI;
   uint8          bReason;

} ___linux_packed___ ApiFpReleaseReqType;

//API_FP_RELEASE_RES
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bConnectionEI;
} ___linux_packed___ ApiFpReleaseResType;

//API_FP_REJECT_REQ
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bConnectionEI;
   uint8          bReason;
} ___linux_packed___ ApiFpRejectReqType;

//API_FP_DATA_MODE_CNTRL_REQ
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bHandsetNo;
   uint8          bMode;    /* DECT_DATA_MODE_ */
   uint8          bPcmSlot; /* nur bei DECT_DATA_MODE_FAST_UOTA_ */
} ___linux_packed___ ApiFpDataModeCntrlReqType;

//API_FP_DATA_MODE_CNTRL_CFM
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bHandsetNo;
   uint8          bOrgMode;  // wie API_FP_DATA_MODE_CNTRL_REQ
   uint8          bStatus;   // 0: no err; else: errorcode
} ___linux_packed___ ApiFpDataModeCntrlCfmType;

//FP_MAC_START_STOP_HIGHSPEED_DATA_CFM
typedef ApiFpDataModeCntrlCfmType FpMacStartStopHighSpeedDataCfmType;

//API_FP_HIGHSPEED_DATA_REQ
typedef struct _ApiFpHighSpeedDataReqType
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bHandsetNo;
   uint16         BlockNr;      /* may wrap: build int diff to cmp  */
   struct _ApiFpHighSpeedDataReqType *Next;
   uint8          Data[40];
} ___linux_packed___ ApiFpHighSpeedDataReqType;

//FP_MAC_HIGHSPEED_DATA_REQ
typedef ApiFpHighSpeedDataReqType FpMacHighSpeedDataReqType;

//API_FP_HIGHSPEED_DATA_IND
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bHandsetNo;
   uint8          Data[40];
} ___linux_packed___ ApiFpHighSpeedDataIndType;

//FP_MAC_HIGHSPEED_DATA_CFM
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bHandsetNo;
} ___linux_packed___ FpMacHighSpeedDataCfmType;

//FP_MAC_HIGHSPEED_DATA_IND
typedef ApiFpHighSpeedDataIndType FpMacHighSpeedDataIndType;

//API_FP_FAST_UOTA_DATA_REQ
typedef struct _ApiFpFastUotaDataReqType
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          PcmSlot;      /* 1 bis 3 */
   uint16         BlockNr;      /* may wrap: build delta to cmp  */
   struct _ApiFpFastUotaDataReqType *Next;
   uint16         Length;
   uint16         Offset;
   uint8          Data[1];      /* aktuelle Groesse gemaess Length */
} ___linux_packed___ ApiFpFastUotaDataReqType;

//API_FP_FAST_UOTA_DATA_IND
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bHandsetNo;
   uint16         Length;
   uint8          Data[1];      /* aktuelle Groesse gemaess Length */
} ___linux_packed___ ApiFpFastUotaDataIndType;

//API_FP_FAST_UOTA_RX_TRIGGER
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          PcmIndex;     /* 0 bis 2 */
} ___linux_packed___ ApiFpFastUotaRxTriggerType;

//API_FP_MAC_START_STOP_REQ
typedef struct
{
  PrimitiveType PrimitiveIdentifier;
  uint8         bStart;  /* 0: Stop, 1: (Re-)Start */
} ___linux_packed___ ApiFpMacStartStopReqType;

//API_FP_MAC_SET_REPEATER_MODE
typedef struct
{
  PrimitiveType PrimitiveIdentifier;
  uint8         bMode;  /* 0: off, 1: on (encryption & CAT-iq off) */
} ___linux_packed___ ApiFpMacSetRepeaterModeType;

//API_FP_MAC_SET_ECO_MODE
typedef struct
{
  PrimitiveType PrimitiveIdentifier;
  union {
    uint8       bMode;
    struct {
      uint8     bLevel : 2;     /* 0: full tx power: 3: min tx power (as min as possible) */
      uint8     bDynamic: 1;    /* 0: fix (bLevel is valid); 1: dynamic (bLevel not valid) */
      uint8     bReserved: 5;   /* 0 */
    } details;
  } u;
} ___linux_packed___ ApiFpMacSetEcoModeType;

//API_FP_MAC_SET_CATIQ20_MODE
typedef struct
{
  PrimitiveType PrimitiveIdentifier;
  uint8         bFeatures;
} ___linux_packed___ ApiFpMacSetCatiq20ModeType;

//API_FP_MAC_RESYNC_AUDIO
typedef struct
{
  PrimitiveType PrimitiveIdentifier;
  uint8         bHandsetNo;
} ___linux_packed___ ApiFpMacResyncAudioType;

//API_FP_ALERT_ON_REQ
typedef struct
{
  PrimitiveType PrimitiveIdentifier;
  uint8         bConnectionEI;
} ___linux_packed___ ApiFpAlertOnReqType;

//API_FP_ALERT_OFF_REQ
typedef struct
{
  PrimitiveType PrimitiveIdentifier;
  uint8         bConnectionEI;
} ___linux_packed___ ApiFpAlertOffReqType;

//API_FP_ALERT_DISTINTIVE_OFF_REQ
typedef struct
{
  PrimitiveType PrimitiveIdentifier;
  uint8         bConnectionEI;
} ___linux_packed___ ApiFpAlertDistintiveOffReqType;

///////////////////////////////////////////////////////////////////////////////
// Protocol FP (SpeakerPhone): CVM_FP -> MCU_FP ///////////////////////////////
///////////////////////////////////////////////////////////////////////////////

// API_FP_SETUP_IND
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bConnectionEI;
   uint8          bCallClass;
   uint8          bFlags;
   uint8          bClipLength;
   uint8          bClipData[1];
} ___linux_packed___ ApiFpSetupIndType;

//API_FP_CONNECT_IND
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bConnectionEI;
#ifdef CATIQ
   // this structure is following behind all data elements existing before CAT-iq extension!!!
   // ApiFpCodecListSubType codec_list_capabilities;
#endif
} ___linux_packed___ ApiFpConnectIndType;

//API_FP_CONNECT_CFM
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bConnectionEI;
} ___linux_packed___ ApiFpConnectCfmType;

//API_FP_SETUP_ACK_IND
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bConnectionEI;
} ___linux_packed___ ApiFpSetupAckIndType;


//API_FP_CALL_PROC_REQ
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bConnectionEI;
#ifdef CATIQ
   // this structure is following behind all data elements existing before CAT-iq extension!!!
   // ApiFpCodecListSubType codec_in_use;
    // this structure is following behind all data elements existing before CAT-iq 2.0 extension!!!
    // ApiFpCallInfoType
#endif
} ___linux_packed___ ApiFpCallProcReqType;

//API_FP_CALL_PROC_IND
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bConnectionEI;
#ifdef CATIQ
   // this structure is following behind all data elements existing before CAT-iq extension!!!
   // ApiFpCodecListSubType codec_in_use;  /* here just one codec possible*/ 
#endif
} ___linux_packed___ ApiFpCallProcIndType;


//API_FP_ALERT_IND
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bConnectionEI;
} ___linux_packed___ ApiFpAlertType;

//API_FP_ALERT_ON_IND
//API_FP_ALERT_OFF_IND
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bConnectionEI;
   uint8          bSignal;
} ___linux_packed___ ApiFpAlertOnOffType;

// API_FP_SIGNAL_ON_IND
// API_FP_SIGNAL_OFF_IND
typedef struct
{
  PrimitiveType  PrimitiveIdentifier;
  uint8          bConnectionEI;
  uint8          bSignal;
} ___linux_packed___ ApiFpSignalOnOffReqType;

//API_FP_RELEASE_IND
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bConnectionEI;
#ifdef PROTOCOL_AVM_EXT
   uint8          bReason;
#endif
} ___linux_packed___ ApiFpReleaseIndType;

//API_FP_RELEASE_CFM
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bConnectionEI;
} ___linux_packed___ ApiFpReleaseCfmType;

//API_FP_REJECT_IND
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bConnectionEI;
   uint8          bReason;
} ___linux_packed___ ApiFpRejectIndType;

//API_FP_SW_STATUS_IND
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bConnectionEI;
   uint8          bSwStatus;
} ___linux_packed___ ApiFpSwStatusIndType;

// CVM_FP_LINE_STATUS_IND
typedef struct
{
   PrimitiveType PrimitiveIdentifier;
   uint8         bLineState;
} ___linux_packed___ CvmFpLineStatusIndType;

// CVM_FP_PLUG_STATUS_IND
typedef struct
{
   PrimitiveType PrimitiveIdentifier;
   uint8         bPlugState;
} ___linux_packed___ CvmFpPlugStatusIndType;

// CVM_FP_SW_AUDIO_MUTE_REQ
typedef struct
{
   PrimitiveType PrimitiveIdentifier;
   uint8         bConnectionEI;
   uint8         bCtrlCmd;
} ___linux_packed___ CvmFpSwAudioMuteReqType;

// API_PP_DELETE_SUBS_REQ (already defined in PP)
// typedef struct
// {
//   PrimitiveType  PrimitiveIdentifier;
//   uint8 bBaseNo;
// } ___linux_packed___ ApiPpDeleteSubsReqType;

//API_FP_REG_MODE_IND
typedef struct
{
  PrimitiveType PrimitiveIdentifier;
  uint8 bStatus;
} ___linux_packed___ ApiFpRegModeIndType;

//API_FP_VMWI_IND
typedef struct
{
  PrimitiveType PrimitiveIdentifier;
  uint8 bVmwiStatus;
} ___linux_packed___ ApiFpVmwiIndType;

//API_FP_CLIP_IND
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8 bClipType;
   uint8 bClipReason;
   uint8 bClipMonth;
   uint8 bClipDate;
   uint8 bClipHours;
   uint8 bClipMinutes;
   uint8 bClipNameLength;
   uint8 bClipNumberLength;
   uint8 bClipName;
   uint8 bClipNumber;
} ___linux_packed___ ApiFpClipInd;

// API_FP_KEYPAD_IND
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bConnectionEI;
   uint8          bLength;
   uint8          bData[1];
} ___linux_packed___ ApiFpKeypadIndType;

#if defined(CATIQ_HOSTIF)
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bConnectionEI;
   uint8          data[0];
} ___linux_packed___ ApiFpGenType;

typedef struct
{
   PrimitiveType        PrimitiveIdentifier;
   uint8                bConnectionEI;
   uint8                codec_list;
} ___linux_packed___ ApiFpServiceChangeReqType;

typedef struct
{
   PrimitiveType        PrimitiveIdentifier;
   uint8                bConnectionEI;
} ___linux_packed___ ApiFpServiceChangeAcceptType;

typedef struct
{
   PrimitiveType        PrimitiveIdentifier;
   uint8                bConnectionEI;
} ___linux_packed___ ApiFpServiceChangeRejectType;
#endif

#ifdef CATIQ
typedef struct
{
    PrimitiveType PrimitiveIdentifier;
    uint8         bConnectionEI;
    // this structures are following behind all fixed data elements!!!
    // ApiFpCodecListSubType codec_new;
} ___linux_packed___ ApiFpCodecChangeReqType;

#define CODEC_CHANGE_OPERATION_REQUEST                      0
#define CODEC_CHANGE_OPERATION_RESULT                       1

#define CODEC_CHANGE_ERROR_CODE_OK                          0
#define CODEC_CHANGE_ERROR_CODE_SERVICE_CHANGE_TIMEOUT      1
#define CODEC_CHANGE_ERROR_CODE_SERVICE_REJECT              2
#define CODEC_CHANGE_ERROR_CODE_SLOT_AND_IWU_FALLBACK       3
#define CODEC_CHANGE_ERROR_CODE_SLOT_CHANGE_TIMEOUT         90
#define CODEC_CHANGE_ERROR_CODE_IWU_INFO_TIMEOUT            91
#define CODEC_CHANGE_ERROR_CODE_SLOT_AND_IWU_INCONCLUSIVE   92
#define CODEC_CHANGE_ERROR_CODE_GENERAL_FAILURE             99

typedef struct
{
    PrimitiveType PrimitiveIdentifier;
    uint8         bConnectionEI;
    uint16        operation;
    uint16        errorCode;
    // this structures are following behind all fixed data elements!!!
    // ApiFpCodecListSubType codec_old;
    // ApiFpCodecListSubType codec_new;
} ___linux_packed___ ApiFpCodecChangeIndType;

typedef struct
{
    PrimitiveType PrimitiveIdentifier;
    uint8         bConnectionEI;
    uint8         muteMode;
} ___linux_packed___ ApiFpMuteModeReqType;

typedef struct
{
    PrimitiveType PrimitiveIdentifier;
    uint8         bConnectionEI;
    uint8         muteMode;
} ___linux_packed___ ApiFpMuteModeIndType;
#endif

typedef struct
{
    uint16 pcmSlotMask;
} ___linux_packed___ ApiFpPcmSlotMaskSubType;

typedef struct
{
    PrimitiveType PrimitiveIdentifier;
    uint8         bConnectionEI;
    uint8         pcmSlotNumber;
    // this structures are following behind all fixed data elements!!!
    // ApiFpCodecListSubType   codecInUse;
    // ApiFpPcmSlotMaskSubType pcmSlotMask;
} ___linux_packed___ ApiFpPcmSlotIndType;

///////////////////////////////////////////////////////////////////////////////
// Component Interface: General MCU <-> CVM ///////////////////////////////////
///////////////////////////////////////////////////////////////////////////////

// CVM_BUS_SELECT_REQ
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bDriver;
} ___linux_packed___ CvmBusSelectReqType;

// CVM_BUS_DISABLE_REQ
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bDriver;
} ___linux_packed___ CvmBusDisableReqType;

// API_PP_IWU_DATA_REQ
typedef struct
{
  PrimitiveType  PrimitiveIdentifier;
  uint8   bDataLength;
  uint8   bData[1];
} ___linux_packed___ ApiPpIwuDataReqType;

// API_PP_IWU_DATA_IND
typedef struct
{
  PrimitiveType  PrimitiveIdentifier;
  uint8   bDataLength;
  uint8   bData[1];
} ___linux_packed___ ApiPpIwuDataIndType;

// API_FP_ESC_TO_PROP_DATA_REQ
// API_FP_IWU_DATA_REQ
typedef struct
{
  PrimitiveType  PrimitiveIdentifier;
  uint8   bConnectionEI;
  uint8   bDataLength;
  uint16  wEmc;
  uint8   bData[1];
} ___linux_packed___ ApiFpIwuDataReqType;

// API_FP_IWU_DATA_IND
typedef struct
{
  PrimitiveType  PrimitiveIdentifier;
  uint8   bConnectionEI;
  uint8   bDataLength;
  uint16  wEmc;
  uint8   bData[1];
} ___linux_packed___ ApiFpIwuDataIndType;

// API_FP_FACILITY_IND
typedef struct
{
  PrimitiveType  PrimitiveIdentifier;
  uint8   HandsetNo;
  uint8   Length;
  uint16  Emc;
  uint8   Data[1];
} ___linux_packed___ ApiFpFacilityIndType;

// API_PP_UNITDATA_IND
typedef struct
{
  PrimitiveType  PrimitiveIdentifier;
  uint8   bDataLength;
  uint8   bData[1];
} ___linux_packed___ ApiPpUnitdataIndType;

// API_FP_UNITDATA_REQ
typedef struct
{
  PrimitiveType  PrimitiveIdentifier;
  uint8   bDataLength;
  uint8   bDiscriminator;
  uint16  wAddr;
  uint8   bData[1];
} ___linux_packed___ ApiFpUnitdataReqType;

// API_FP_UNITDATA_IND
typedef struct
{
  PrimitiveType  PrimitiveIdentifier;
  uint8   bDataLength;
  uint8   bData[1];
} ___linux_packed___ ApiFpUnitdataIndType;

// API_PP_DATA_SEND_READY_IND
typedef struct
{
  PrimitiveType  PrimitiveIdentifier;
} ___linux_packed___ ApiPpDataSendReadyIndType;

// API_PP_DATA_SEND_REQ
typedef struct
{
  PrimitiveType  PrimitiveIdentifier;
  uint8 bLength;
  uint8 bData[1];
} ___linux_packed___ ApiPpDataSendReqType;

// API_PP_DATA_RECEIVE_READY_REQ
typedef ApiPpDataSendReadyIndType ApiPpDataReceiveReadyReqType;

// API_PP_DATA_RECEIVE_IND
typedef ApiPpDataSendReqType ApiPpDataReceiveIndType;

// API_FP_DATA_SEND_READY_IND
typedef struct
{
  PrimitiveType  PrimitiveIdentifier;
  uint8 bConnectionEI;
} ___linux_packed___ ApiFpDataSendReadyIndType;

// API_FP_DATA_SEND_REQ
typedef struct
{
  PrimitiveType  PrimitiveIdentifier;
  uint8 bConnectionEI;
  uint8 bLength;
  uint8 bData[1];
} ___linux_packed___ ApiFpDataSendReqType;

// API_FP_DATA_RECEIVE_READY_REQ
typedef ApiFpDataSendReadyIndType ApiFpDataReceiveReadyIndType;

// API_FP_DATA_RECEIVE_IND
typedef ApiFpDataSendReqType ApiFpDataReceiveIndType;

// CVM_EEPROM_WRITE_REQ
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint16 wEepAdr;
   uint8  bEepLength;
   uint8  bEepData[1];
} ___linux_packed___ CvmEepromWriteReqType;

// CVM_EEPROM_READ_REQ
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint16 wEepAdr;
   uint8  bEepLength;
} ___linux_packed___ CvmEepromReadReqType;

// CVM_EEPROM_READ_CFM
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8 bEepLength;
   uint8 bEepData[1];
} ___linux_packed___ CvmEepromReadCfmType;

// CVM_EEPROM_REMOTE_WRITE_REQ
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint16 wEepAdr;
   uint8  bEepLength;
   uint8  bEepData[1];
} ___linux_packed___ CvmEepromRemoteWriteReqType;

// CVM_EEPROM_REMOTE_WRITE_CFM
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
} ___linux_packed___ CvmEepromRemoteWriteCfmType;

// CVM_EEPROM_REMOTE_READ_REQ
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint16 wEepAdr;
   uint8  bEepLength;
} ___linux_packed___ CvmEepromRemoteReadReqType;

// CVM_EEPROM_REMOTE_READ_CFM
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8 bEepLength;
   uint8 bEepData[1];
} ___linux_packed___ CvmEepromRemoteReadCfmType;

// CVM_RAM_WRITE_REQ
typedef struct
{
  PrimitiveType  PrimitiveIdentifier;
  uint32  w32DataAdr;
  uint8   bDataLength;
  uint8   bData[1];
} ___linux_packed___ CvmRamWriteReqType;

// CVM_RAM_READ_REQ
typedef struct
{
  PrimitiveType  PrimitiveIdentifier;
  uint32  w32DataAdr;
  uint8   bDataLength;
} ___linux_packed___ CvmRamReadReqType;

// CVM_RAM_READ_CFM
typedef struct
{
  PrimitiveType  PrimitiveIdentifier;
  uint8   bDataLength;
  uint8   bData[1];
} ___linux_packed___ CvmRamReadCfmType;

// CVM_SET_PORT_REQ
// CVM_REMOTE_SET_PORT_REQ
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bPort;
   uint8          bData;
} ___linux_packed___ CvmSetPortReqType;

// CVM_READ_PORT_REQ
// CVM_REMOTE_READ_PORT_REQ
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bPort;
} ___linux_packed___ CvmReadPortReqType;

// CVM_READ_PORT_CFM
// CVM_REMOTE_READ_PORT_CFM
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bData;
} ___linux_packed___ CvmReadPortCfmType;

// CVM_SET_PORT_DIR_REQ
// CVM_REMOTE_SET_PORT_DIR_REQ
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bPort;
   uint8          bData;
   uint8          bPull;
} ___linux_packed___ CvmSetPortDirReqType;

//CVM_FP_DSP_COMMAND_REQ
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bCommand;
   uint8          bData[1];
} ___linux_packed___ CvmFpDspCommandReqType;

//CVM_FP_DSP_COMMAND_CFM
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bCommand;
   uint8          bData[1];
} ___linux_packed___ CvmFpDspCommandCfmType;

//CVM_FP_AUDIO_OPEN_REQ
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8 bAudioRoute;
} ___linux_packed___ CvmFpAudioOpenReqType;

//CVM_FP_AUDIO_CLOSE_REQ
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8 bAudioRoute;
} ___linux_packed___ CvmFpAudioCloseReqType;

//CVM_FP_AUDIO_SET_VOLUME_REQ
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bVolIndex;
} ___linux_packed___ CvmFpAudioSetVolumeReqType;

//CVM_FP_AUDIO_MUTE_MIC_REQ
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8 MuteAttrib;
} ___linux_packed___ CvmFpAudioMuteMicReqType;

//CVM_FP_AUDIO_UNMUTE_MIC_REQ
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8 MuteAttrib;
} ___linux_packed___ CvmFpAudioUnmuteMicReqType;

//CVM_PP_HEADSET_DETECT_IND
typedef struct
{
  PrimitiveType PrimitiveIdentifier;
  boolean HeadsetPlug;
  boolean HeadsetHook;
} ___linux_packed___ CvmPpHeadsetDetectMailType;

//CVM_FP_AUDIO_START_TONE_REQ
typedef struct
{
  PrimitiveType PrimitiveIdentifier;
  uint8 bToneIndex;
  uint8 bVolIndex;
} ___linux_packed___ CvmFpAudioStartToneReqType;

//CVM_FP_AUDIO_STOP_TONE_REQ
typedef struct
{
  PrimitiveType PrimitiveIdentifier;
} ___linux_packed___ CvmFpAudioStopToneReqType;

//CVM_FP_AUDIO_START_MELODY_REQ
typedef struct
{
  PrimitiveType PrimitiveIdentifier;
  uint8         bRingerIndex;
  uint8         bVolIndex;
  boolean       bFollowCadance;
} ___linux_packed___ CvmFpAudioStartMelodyReqType;

//CVM_FP_AUDIO_STOP_MELODY_REQ
typedef struct
{
  PrimitiveType PrimitiveIdentifier;
  uint8         bTime; // * T100_MS
} ___linux_packed___ CvmFpAudioStopMelodyReqType;

//CVM_FP_AUDIO_MELODY_END_IND
typedef struct
{
  PrimitiveType PrimitiveIdentifier;
} ___linux_packed___ CvmFpAudioMelodyEndIndType;

//CVM_FP_AUDIO_START_EE_MELODY_REQ
typedef struct
{
  PrimitiveType PrimitiveIdentifier;
  uint16        wEeAddr;
  uint8         bVolIndex;
  boolean       bFollowCadance;
} ___linux_packed___ CvmFpAudioStartEeMelodyReqType;

//CVM_FP_AUDIO_START_EE_TONE_REQ
typedef struct
{
  PrimitiveType PrimitiveIdentifier;
  uint16        wEeAddr;
  uint8         bVolIndex;
} ___linux_packed___ CvmFpAudioStartEeToneReqType;

#define DSP_NUMBER_OF_PFILT_COEFS 7
//CVM_DSP_SET_FILT_COEF_REQ
typedef struct
{
  PrimitiveType PrimitiveIdentifier;
  uint8 PfiltId;
  uint16 FiltCoef[DSP_NUMBER_OF_PFILT_COEFS];
} ___linux_packed___ CvmDspFiltCoefReqType;

//CVM_SET_TIME_REQ
//CVM_SET_TIME_REMOTE_REQ
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bYear;
   uint8          bMonth;
   uint8          bDay;
   uint8          bHours;
   uint8          bMinutes;
} ___linux_packed___ CvmSetTimeReqType;

//CVM_GET_TIME_REQ
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
} ___linux_packed___ CvmGetTimeReqType;

//CVM_SET_TIME_CFM
//CVM_SET_TIME_REMOTE_CFM
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bStatus;
} ___linux_packed___ CvmSetTimeCfmType;

//CVM_GET_TIME_CFM
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bYear;
   uint8          bMonth;
   uint8          bDay;
   uint8          bHours;
   uint8          bMinutes;
   uint8          bSeconds;
   uint8          bSyncStatus;
} ___linux_packed___ CvmGetTimeCfmType;

//CVM_BAT_POWER_OFF_REQ
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
} ___linux_packed___ CvmBatPowerOffReqType;

//CVM_BAT_COMSUMPTION_REQ
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bConsumption;
} ___linux_packed___ CvmBatConsumptionReqType;

//CVM_BAT_CAPACITY_REQ
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
} ___linux_packed___ CvmBatCapacityReqType;

//CVM_BAT_CRADLED_REQ
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
} ___linux_packed___ CvmBatCradledReqType;

//CVM_BAT_POWER_ON_REASON_REQ
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
} ___linux_packed___ CvmBatPowerOnReasonReqType;

//CVM_BAT_RESET_REQ
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
} ___linux_packed___ CvmBatResetReqType;

//CVM_BAT_CAPACITY_CFM
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bCapacity;
} ___linux_packed___ CvmBatCapacityCfmType;

//CVM_BAT_POWER_ON_REASON_CFM
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bReason;
} ___linux_packed___ CvmBatPowerOnReasonCfmType;


//CVM_BAT_CRADLED_CFM
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bStatus;
} ___linux_packed___ CvmBatCradledCfmType;

//CVM_BAT_CAPACITY_IND
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bCapacity;
} ___linux_packed___ CvmBatcapacityCfmType;

//CVM_BAT_LOW_IND
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
} ___linux_packed___ CvmBatLowIndType;

//CVM_BAT_EMPTY_IND
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
} ___linux_packed___ CvmBatEmptyIndType;

//CVM_BAT_CRADLE_IND
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bStatus;
} ___linux_packed___ CvmBatCradleIndType;

// CVM_PP_LOCKED_STATUS_REQ
typedef struct
{
  PrimitiveType PrimitiveIdentifier;
} ___linux_packed___ CvmPpLockedStatusReqType;

// CVM_PP_LOCKED_STATUS_CFM
typedef struct
{
  PrimitiveType PrimitiveIdentifier;
  uint8         bLockedStatus;
} ___linux_packed___ CvmPpLockedStatusCfmType;

//CVM_PP_LINE_DETECT_START_REQ
typedef struct
{
  PrimitiveType  PrimitiveIdentifier;
  uint8          bTaskSignalId;
  uint8          bSignalToDetect;
  uint16         wSignalOnMin;
  uint16         wSignalOnMax;
  uint16         wSignalOffMin;
  uint16         wSignalOffMax;
  uint8          bRepetitions;
  uint8          bTransDrvData;
} ___linux_packed___ CvmPpLineDetectStartReqType;

//CVM_PP_LINE_DETECT_STOP_REQ
typedef struct
{
  PrimitiveType  PrimitiveIdentifier;
  uint8          bTaskSignalId;
} ___linux_packed___ CvmPpLineDetectStopReqType;

//CVM_PP_LINE_DETECT_IND
typedef struct
{
  PrimitiveType  PrimitiveIdentifier;
  uint8          bTaskSignalId;
  uint8          bDetectStatus;
  uint16         wTimeStart;
  uint16         wTimeEnd;
  uint8          bData;
} ___linux_packed___ CvmPpLineDetectIndType;

//CVM_FP_LINE_DETECT_START_REQ
typedef struct
{
  PrimitiveType  PrimitiveIdentifier;
  uint8          bConnectionEI;
  uint8          bTaskSignalId;
  uint8          bSignalToDetect;
  uint16         wSignalOnMin;
  uint16         wSignalOnMax;
  uint16         wSignalOffMin;
  uint16         wSignalOffMax;
  uint8          bRepetitions;
  uint8          bTransDrvData;
} ___linux_packed___ CvmFpLineDetectStartReqType;

//CVM_FP_LINE_DETECT_STOP_REQ
typedef struct
{
  PrimitiveType  PrimitiveIdentifier;
  uint8          bConnectionEI;
  uint8          bTaskSignalId;
} ___linux_packed___ CvmFpLineDetectStopReqType;

//CVM_FP_LINE_DETECT_IND
typedef struct
{
  PrimitiveType  PrimitiveIdentifier;
  uint8          bConnectionEI;
  uint8          bTaskSignalId;
  uint8          bDetectStatus;
  uint16         wTimeStart;
  uint16         wTimeEnd;
  uint8          bData;
} ___linux_packed___ CvmFpLineDetectIndType;

// CVM_BUS_TASK_SELECT_REQ
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bDriver;
   uint8          bTask;
} ___linux_packed___ CvmBusTaskSelectReqType;

typedef enum
{
  CVM_SW_CMD_SWAP_HOLD            = 0x03,
  CVM_SW_CMD_RESUME_HOLD          = 0x04,
  CVM_SW_CMD_CONF_WITH_HOLD       = 0x05,
  CVM_SW_CMD_HOLD_ANSWER          = 0x09,
  CVM_SW_CMD_HOLD_RELEASE_SPECIAL = 0x0a,
  CVM_SW_CMD_CHANGE_RINGGROUP     = 0x0b
} ENUM8(CvmSwCmdIdType);

//CVM_PP_SW_CTRL_REQ
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   CvmSwCmdIdType bCommandId;
   uint8          bParamLength;
   uint8          bParams[1];
} ___linux_packed___ CvmPpSwCtrlReqType;

//CVM_PP_SW_CTRL_CFM
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   CvmSwCmdIdType bCommandId;
   uint8          bParamLength;
   uint8          bParams[1];
} ___linux_packed___ CvmPpSwCtrlCfmType;

//CVM_FP_SW_CTRL_REQ
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bConnectionEI;
   CvmSwCmdIdType bCommandId;
   uint8          bParamLength;
   uint8          bParams[1];
} ___linux_packed___ CvmFpSwCtrlReqType;

//CVM_FP_SW_CTRL_CFM
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bConnectionEI;
   CvmSwCmdIdType bCommandId;
   uint8          bParamLength;
   uint8          bParams[1];
} ___linux_packed___ CvmFpSwCtrlCfmType;

//API_PP_AUTH_UPI_IND
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
} ___linux_packed___ CvmPpAuthUpiIndType;

//API_PP_AUTH_UPI_RES
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bUpi[5];
} ___linux_packed___ CvmPpAuthUpiResType;

// CVM_PP_ON_KEY_IND
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bKeyState;
} ___linux_packed___ CvmPpOnKeyIndType;

// CVM_GET_VER_REQ
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
} ___linux_packed___ CvmGetVerReqType;

// CVM_GET_VER_CFM
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint16         wSwVersion;
} ___linux_packed___ CvmGetVerCfmType;

// API_PP_READ_RSSI_REQ
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
} ___linux_packed___ ApiPpReadRssiReqType;

// API_PP_READ_RSSI_CFM
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bRssi;
} ___linux_packed___ ApiPpReadRssiCfmType;

#ifdef PROTOCOL_AVM_EXT

#if defined(CATIQ)
typedef enum 
{
   CODEC_ID_AVM_726 = 0,
   CODEC_ID_AVM_722,
   CODEC_ID_AVM_RESERVED_1,
   CODEC_ID_AVM_RESERVED_2,
} ENUM8(codec_t);

#define SET_CODEC( dst, idx, codec ) \
            if ((idx)<6&&(codec)<4) \
            { int n=((dst)&0xc0)>>6; (dst)&=~0xc0; (dst)&=~(0x3<<((idx)*2)); (dst)|=((codec)&0x3)<<((idx)*2); (dst)|=((++n)<<6)&0xc0; } \
            else { ASSERT( 0 ); DEB_TRC( "idx: %u, codec: %u\n", idx, codec ); }

#define GET_CODEC( idx, codec_list ) (((codec_list)>>(idx*2))&0x3)

#define GET_N_CODECS( codec_list ) (uint8)(((codec_list)>>6)&0x3)
#endif

/* API_FP_SET_PCM_SLOT */
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bConnectionEI;
   uint8          bPcmSlot;
#ifdef CATIQ
   // this structure is following behind all data elements existing before CAT-iq extension!!!
   // ApiFpCodecListSubType codecToSetupBandwidthFor;
#endif
   // ApiFpExtendedPcmSlotMaskSubType extendedPcmSlotMask;
   // ApiFpExtendedPcmServiceType     extendedPcmServiceType;
} ___linux_packed___ ApiFpSetPcmSlotType;

/* API_FP_UNLOCKED_REQ */
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bHandsetNo;
   uint8          IPUI[5];
} ___linux_packed___ ApiFpUnlockedReqType;

/* API_FP_UNLOCKED_IND */
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bHandsetNo;
   uint8          IPUI[5];
} ___linux_packed___ ApiFpUnlockedIndType;

typedef struct
{
  uint16 Emc;
  uint8  Model;
} ___linux_packed___ EmcModelType;

typedef struct
{
  uint8  max_row;   /* highest bit reserved */
  uint8  max_col;   /* highest bit reserved */
} ___linux_packed___ TerminalCapType;

/* API_FP_LOCKED_IND */
typedef struct
{
   PrimitiveType   PrimitiveIdentifier;
   uint8           bHandsetNo;
   uint8           IPUI[5];
   #ifdef CATIQ
   uint8           codec_list_global_capabilities;
   uint8           handset_manufacturer;
   #endif
   EmcModelType    EmcModel;
   TerminalCapType TerminalCap;
   uint32          Version;
   uint8           terminalCapAdditionalOptions;
   uint8           TerminalLanguage;
   uint8           Flags;
} ___linux_packed___ ApiFpLockedIndType;

/* API_FP_LOCKED_REQ */
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
} ___linux_packed___ ApiFpLockedReqType;

/* API_FP_LOCKED_CFM */
typedef struct
{
   PrimitiveType   PrimitiveIdentifier;
   uint16          wHandsetBitMask; /* pp 1 has Bit1 set */
   uint8           IPUI[6][5];
   #ifdef CATIQ
   uint8           codec_list_global_capabilities[6];
   uint8           handset_manufacturer[6];
   #endif
   EmcModelType    EmcModel[6];
   TerminalCapType TerminalCap[6];
   uint32          Version[6];   /* CATi Version msb: fw major, lsb: hw minor */
   uint8           terminalCapAdditionalOptions[6];
   uint8           TerminalLanguage[6];
   uint8           Flags[6];
} ___linux_packed___ ApiFpLockedCfmType;

/* API_FP_ULE_MODE */
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          UleMode;
} ___linux_packed___ ApiFpUleModeType;

/* API_FP_ULE_LOCKED_REQ */
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
} ___linux_packed___ ApiFpUleLockedReqType;

typedef struct
{
   uint16          Number;                      /* 16 bis 65535 */
   uint8           IPUI[5];
   uint8           Flags;
   uint32          Version;
} ___linux_packed___ ApiFpUlePropertiesType;

/* API_FP_ULE_LOCKED_CFM */
typedef struct
{
   PrimitiveType   PrimitiveIdentifier;
   uint16          UleCnt;
   uint8           UleData[0];  /* tatsaechliche Anzahl: UleCnt * sizeof ( ApiFpUlePropertiesType) */
} ___linux_packed___ ApiFpUleLockedCfmType;

/* API_FP_ULE_LOCKED_IND */
typedef struct
{
   PrimitiveType   PrimitiveIdentifier;
   ApiFpUlePropertiesType Ule;
} ___linux_packed___ ApiFpUleLockedIndType;

/* API_FP_ULE_UNLOCKED_REQ */
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint16         Number;
} ___linux_packed___ ApiFpUleUnlockedReqType;

/* API_FP_ULE_UNLOCKED_IND */
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint16         Number;
} ___linux_packed___ ApiFpUleUnlockedIndType;

/* API_FP_ULE_DATA_REQ */
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint16         Number;
   struct _ApiFpUleDataReqType *Next;           /* zum leichteren Queuen im Treiber */
   uint8          DataLength;
   uint8          Data[1];
} ___linux_packed___ ApiFpUleDataReqType;

/* API_FP_ULE_DATA_IND */
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint16         Number;
   uint8          DataLength;
   uint8          Data[1];
} ___linux_packed___ ApiFpUleDataIndType;

#define REPEATER_FLAGS_NONE                 0x00
#define REPEATER_FLAGS_LONG_SLOTS_SUPPORTED 0x01

/* API_FP_REPEATER_LOCKED_REQ */
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
} ___linux_packed___ ApiFpRepeaterLockedReqType;

/* API_FP_REPEATER_LOCKED_CFM */
typedef struct
{
   PrimitiveType   PrimitiveIdentifier;
   uint16          repeaterBitMask;
   uint8           repeaterId[6][5];
   uint32          repeaterVersion[6];
   uint8           repeaterFlags[6];
} ___linux_packed___ ApiFpRepeaterLockedCfmType;

/* API_FP_REPEATER_LOCKED_IND */
typedef struct
{
   PrimitiveType   PrimitiveIdentifier;
   uint8           repeaterNumber;
   uint8           repeaterId[5];
   uint32          repeaterVersion;
   uint8           repeaterFlags;
} ___linux_packed___ ApiFpRepeaterLockedIndType;

/* API_FP_REPEATER_UNLOCKED_REQ */
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          repeaterNumber;
   uint8          repeaterId[5];
} ___linux_packed___ ApiFpRepeaterUnlockedReqType;

/* API_FP_REPEATER_UNLOCKED_IND */
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          repeaterNumber;
   uint8          repeaterId[5];
} ___linux_packed___ ApiFpRepeaterUnlockedIndType;

/* API_FP_REPEATED_FIXED_PART_LOCKED_IND */
typedef struct
{
   PrimitiveType   PrimitiveIdentifier;
   uint8           rfpi[5];
} ___linux_packed___ ApiFpRepeatedFixedPartLockedIndType;

/* API_FP_REPEATED_FIXED_PART_UNLOCKED_REQ */
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          rfpi[5];
} ___linux_packed___ ApiFpRepeatedFixedPartUnlockedReqType;

/* API_FP_REPEATED_FIXED_PART_UNLOCKED_IND */
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          rfpi[5];
} ___linux_packed___ ApiFpRepeatedFixedPartUnlockedIndType;

// API_FP_LOCATE_IND
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bLocalNo;
   uint8          codec_list_capabilities;
   uint8          bEscToPropDataArr[1];
} ___linux_packed___ ApiFpLocateIndType;

// API_FP_SETUP_ADVANCED_IND
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bConnectionEI;
   uint8          bCallClass;
   uint8          bFlags;
   uint8          bIwuLength;
   uint8          bMultikeypadLength;
   uint8          bClipLength;
   uint8          bIwuData[1];
#ifdef CATIQ
   // this structure is following behind all data elements existing before CAT-iq extension!!!
   // ApiFpCodecListSubType codec_list_capabilities;
   // LineId
#endif
} ___linux_packed___ ApiFpSetupAdvancedIndType;

// API_FP_SETUP_ACK_REQ
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bConnectionEI;
   uint8          bIwuLength;
   uint8          bIwuData[1];
#ifdef CATIQ
   // this structure is following behind all data elements existing before CAT-iq extension!!!
   // ApiFpCodecListSubType codec_in_use;
#endif
} ___linux_packed___ ApiFpSetupAckReqType;

typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          Rfpi[5];
} ___linux_packed___ ApiFpRfpiCnfType;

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
   PrimitiveType  PrimitiveIdentifier;
   uint8          rfpiType;
   uint8          rfpiOperationFlags;
   uint8          rfpiInstance;
   uint8          rfpi[5];
   uint8          rfpiVersion[4];
   uint8          rfpiFlags;
} ___linux_packed___ ApiFpRfpiSetReqType;

#define ApiFpRfpiIndType ApiFpRfpiSetReqType

typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          Cap[2];
   uint8          DectStatus;
} ___linux_packed___ ApiFpStubCapIndType;

typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          temperature;
   uint8          keepPcmlinkActive;
} ___linux_packed___ ApiFpTemperatureIndType;

typedef struct
{
    PrimitiveType PrimitiveIdentifier;
    uint8         instance;
    uint8         authType;
    uint8         rsValue[8];
    uint8         randValue[8];
} MmExtAuthAndCipherKeyReqType;

typedef struct
{
    PrimitiveType PrimitiveIdentifier;
    uint8         instance;
    uint8         dckValue[8];
} MmExtAuthAndCipherKeyIndType;

#endif

#endif // __API_H
