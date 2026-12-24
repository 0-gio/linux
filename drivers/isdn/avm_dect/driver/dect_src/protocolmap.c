/****************************************************************************
*  Program/file: ProtocolMap.c
*
*  Copyright (C) by RTX TELECOM A/S, Denmark.
*  These computer program listings and specifications, are the property of
*  RTX TELECOM A/S, Denmark and shall not be reproduced or copied or used in
*  whole or in part without written permission from RTX TELECOM A/S, Denmark.
*
*  Programmer: LH
*
*  MODULE:
*  CONTROLLING DOCUMENT:
*  SYSTEM DEPENDENCIES:
*
*
*  DESCRIPTION: Application specific map between ProtocolTask and BaseCtrlTask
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
$Date:   07 Mar 2005 10:23:02  $
$Revision:   1.111  $
$Modtime:   07 Mar 2005 10:14:46  $
$Archive:   J:/sw/MODULES/protocolmap/vcs/ProtocolMap.c_v  $

*/


/****************************************************************************
*                               Include files
****************************************************************************/
#define FILENAME "ProtocolMap.c"
// Standard include section
#include "driver/os_src/rtxdef.h"
#include "driver/os_src/projcfg.h"
#include "driver/os_src/kernel.h"
#include <stddef.h>
#include "driver/os_src/eedef.h"
#include "driver/os_src/portdef.h"
#include <linux/string.h>
#include <linux/slab.h>
//#include <stdio.h>

// Interface include section
#include "driver/dect_src/prot_int_fp.h"
#include "driver/os_src/eeprom.h"
#include "driver/dect_src/idspctrl.h"
#include "driver/dect_src/iswitchctrl.h"
#include "driver/dect_src/infoseek.h"
#include "driver/dect_src/iinfoele.h"
#include "driver/dect_src/iminigap.h"
// #include "driver/os_src/ierror.h"
#include "driver/os_src/ipcm.h"
#include "driver/dect_src/ipcmdrv.h"

// Project/Product configuration include section
#include "driver/dect_src/ccfp.h"
#include "driver/dect_src/mmfp.h"

#include "driver/os_src/rdbg.h"

#include "driver/dect_src/switchctrl.h"
#include "driver/dect_src/iprotocolmap.h"

#include "driver/dect_src/protrace.h"

#ifndef PCCOMPILE
   #define printf rdbg_Printf
   #define LogComment rdbg_LogComment
#endif

#ifndef OS_ALLOC_DATATYPE
   #define OS_ALLOC_DATATYPE
#endif

/* #include <swaudiodrv/swauendpointcfg.h> */

#include <linux_avm_dect_api.h>
#ifdef USE_DECT_MONITOR
#include <dect_monitor.h>
#endif
#ifdef PROTOCOL_AVM_EXT
#include <apiintf.h>
#endif
#if defined (PROTOCOL_SWISSVOICE_COMPATIBLE)
#include "driver/dect_src/sv_acip_types.h"
#include "driver/dect_src/sv_aciplb.h"
#endif
#include "driver/dect_src/api_fp.h"

#if defined(__KERNEL__)
#include <linux/env.h>
#include "driver/os_src/linux_debug.h"
#include "driver/os_src/dect_debug.h"
#endif

/****************************************************************************
*                              Macro definitions
****************************************************************************/

// CC
#define SW_GET_CC_EI(ei_iid)   ((SwCallEIType)(SW_EI_TASKID_CC|(ei_iid&0x1f)))
#define SW_GET_CC_EI_IID(ei)    ((uint8) (ei&0x1f))
// #define CCEI2EI(p)             ProtocolMapConnection[SW_GET_CC_EI_IID(p) - 1].BaseCtrlIntfCcData[0].ei

#define ProtocolMapMailPtr ((ProtocolMapMailType *) MailPtr)

//#define DEBUG_BASECTRL_STATE_CHANGE
#ifdef DEBUG_BASECTRL_STATE_CHANGE
#define TRACE_BASECTRL_STATE_CHANGE(c,b,s)  {SendMailP3(RECEIVER_NOT_DEFINED_TASK, 0x00, c,b,s);}
#else
#define TRACE_BASECTRL_STATE_CHANGE(c,b,s)
#endif
#define PM_SET_BASECTRL_STATE(c,b,s)  {ProtocolMapConnection[c].BaseCtrlIntfCcData[b].State = s; TRACE_BASECTRL_STATE_CHANGE(c,b,s);}

#define FREE_SUBSCRIPTION {0xFF, 0xFF, 0xFF, 0xFF, 0xFF}

/****************************************************************************
*                     Enumerations/Type definitions/Structs
****************************************************************************/
typedef enum
{
  SW_AUDIOTYPE_ADPCM0,
  SW_AUDIOTYPE_ADPCM1,
  SW_AUDIOTYPE_ADPCM2,
  SW_AUDIOTYPE_ADPCM3,
  SW_AUDIOTYPE_ADPCM4,
  SW_AUDIOTYPE_ADPCM5,
  SW_AUDIOTYPE_ADPCM6,
  SW_AUDIOTYPE_ADPCM7,
  SW_AUDIOTYPE_ADPCM8,
  SW_AUDIOTYPE_CC_INT,
  SW_AUDIOTYPE_MULTIBEARER,
  SW_AUDIOTYPE_EXT_DATA,
  SW_AUDIOTYPE_NONE=0x0f,
  SW_AUDIOTYPE_ENABLE_WIDEBAND = 0x40,
  SW_AUDIOTYPE_MUTE=0x80,


} ENUM8(SwAudioTypeType);


typedef union
{
  PrimitiveType              Primitive;

  FpMnmmAccessRightsIndType  FpMnmmAccessRightsInd;
  FpMnccGeneralDataType      FpMnmmTermAccessRights;
  FpMnccGeneralDataType      FpMnmmLocateInd;

  TimeOutMsgType             TimeOutMsg;

  FpSwSetupReqType           FpSwSetupReq;
  FpSwRejectReqType          FpSwRejectReq;
  FpSwSignalUserReqType      FpSwSignalUserReq;
  FpSwFacilityReqType        FpSwFacilityReq;

  FpSwMultiKeyPadReqType     FpSwMultiKeyPadReq;
  FpSwIwuToIwuReqType        FpSwIwuToIwuReq;

  FpSwUnitDataReqType        FpSwUnitDataReq;

  FpSwRegModeReqType         FpSwRegModeReq;

  FpSwAudioReqType           FpSwAudioReq;
#if defined(CATIQ)
  FpSwCodecIndType           FpSwCodecInd;
  FpSwCallInfoReqType        FpSwCallInfoReq;
#endif
  FpSwFacilityIndType        FacilityInd;
} ___linux_packed___ FpSwMailType_;

typedef FpSwMailType_   OS_MAIL_DATATYPE * FpSwMailPtrType;

typedef struct
{
  PrimitiveType Primitive;
  SwCallEIType ei;
} ___linux_packed___ CcMailHeaderType;

typedef union
{
    PrimitiveType                  Primitive;
    CcMailHeaderType               Header;
    FpSwSetupIndType               SetupInd;
    FpSwSetupAckType               SetupAck;
    FpSwAlertType                  Alert;
    FpSwConnectType                Connect;
    FpSwReleaseIndType             ReleaseInd;
    FpSwRejectIndType              RejectInd;
    FpSwFacilityCfmType            FacilityCfm;
    FpSwInfoIndType                InfoInd;
    FpSwSignalUserIndType          SignalInd;
    FpSwIwuToIwuIndType            IwuToIwuInd;
    FpSwMultiDisplayIndType        FpSwMultiDisplayInd;
    FpSwCallInfoIndType            FpSwCallInfoInd;
    FpMnccGeneralDataType          CcMail;
    FpMnmmAccessRightsIndType      FpMnmmAccessRightsInd;
    FpMnccGeneralDataType          FpMnmmTermAccessRights;
    FpMnmmLocateIndType            FpMnmmLocateInd;
    /*--- FpSwFacilityIndType            FacilityInd; ---*/
    TimeOutMsgType                 Timeout;
    CCFMacConnectAudioAdpcmCfmType ccfMacConnectAudioCfm;
    FpSwSetPcmSlotType             SetPcmSlot;
} ___linux_packed___ ProtocolMapMailType;

typedef enum
{
  PROTOCOLMAP_PROTOCOL_STATE_NULL,
  PROTOCOLMAP_PROTOCOL_STATE_CALL_INITIATED,
  PROTOCOLMAP_PROTOCOL_STATE_CALL_PRESENT,
  PROTOCOLMAP_PROTOCOL_STATE_ALERTING,
  PROTOCOLMAP_PROTOCOL_STATE_CONNECTING,
  PROTOCOLMAP_PROTOCOL_STATE_REL_PENDING,
  PROTOCOLMAP_PROTOCOL_STATE_REL_RECEIVED,
  PROTOCOLMAP_PROTOCOL_STATE_MAX
} ENUM8(ProtocolMapProtocolIntfCcStateType);

typedef enum
{
  PROTOCOLMAP_BASECTRL_STATE_NULL,
  PROTOCOLMAP_BASECTRL_STATE_CALL_INITIATED,
  PROTOCOLMAP_BASECTRL_STATE_CALL_PROCEEDING,
  PROTOCOLMAP_BASECTRL_STATE_CALL_PRESENT,
  PROTOCOLMAP_BASECTRL_STATE_ALERTING,
  PROTOCOLMAP_BASECTRL_STATE_CONNECT_PENDING,
  PROTOCOLMAP_BASECTRL_STATE_ACTIVE,
  PROTOCOLMAP_BASECTRL_STATE_RELPENDING,
  PROTOCOLMAP_BASECTRL_STATE_REL_RECEIVED,
  PROTOCOLMAP_BASECTRL_STATE_SETUP_DELAYED, /* aktive Verb. beenden, dann Box Setup senden */
  PROTOCOLMAP_BASECTRL_STATE_MAX
} ENUM8(ProtocolMapBaseCtrlIntfCcStateType);

#define PM_SW_IS_ACTIVE_CON_STATE(p) (p == PROTOCOLMAP_BASECTRL_STATE_ACTIVE || \
  p == PROTOCOLMAP_BASECTRL_STATE_SETUP_DELAYED \
  )

typedef struct
{
//  uint8 ei; Removed due to redundancy.
  ProtocolMapProtocolIntfCcStateType State;
  SwCallerIdType QueuedOtherParty;
#ifdef PROTOCOL_AVM_EXT
  SwAudioTypeType PcmSlot;
  uint16          extendedPcmSlotMask;
  uint8           extendedPcmServiceType;
#endif
} ___linux_packed___ ProtocolMapProtocolIntfCcDataType;

#ifdef CATIQ
typedef enum
{
    // states for standard codec change procedure
    PROTOCOLMAP_BASECTRL_CODEC_CHANGE_STATE_NULL,
    PROTOCOLMAP_BASECTRL_CODEC_CHANGE_STATE_OUT_SERVICE_CHANGE_SENDED,
    PROTOCOLMAP_BASECTRL_CODEC_CHANGE_STATE_OUT_AWAIT_MAC_LAYER_INDICATION_AND_IWU_INFO,
    PROTOCOLMAP_BASECTRL_CODEC_CHANGE_STATE_OUT_SERVICE_CHANGE_RECEIVED,
    PROTOCOLMAP_BASECTRL_CODEC_CHANGE_STATE_IN_AWAIT_APPLICATION_RESPONSE,
    
    // states for codec change "on the firt step" (different codec in response to SETUP)
    PROTOCOLMAP_BASECTRL_CODEC_CHANGE_STATE_OUT_AWAIT_MAC_LAYER_INDICATION_OR_IWU_INFO_ON_THE_FIRST_STEP
} ENUM8( ProtocolMapBaseCtrlIntfCcCodecChangeStateType);

typedef enum
{
    PROTOCOLMAP_BASECTRL_CODEC_CHANGE_POSTPROCESSING_NONE,
    PROTOCOLMAP_BASECTRL_CODEC_CHANGE_POSTPROCESSING_CALL_PROCEEDING,
    PROTOCOLMAP_BASECTRL_CODEC_CHANGE_POSTPROCESSING_ALERT,
    PROTOCOLMAP_BASECTRL_CODEC_CHANGE_POSTPROCESSING_CONNECT,
    PROTOCOLMAP_BASECTRL_CODEC_CHANGE_POSTPROCESSING_CONNECT_NO_AUTH,
    PROTOCOLMAP_BASECTRL_CODEC_CHANGE_POSTPROCESSING_RELEASE
} ENUM8( ProtocolMapBaseCtrlIntfCcCodecChangePostProcessingType);

typedef enum
{
    PROTOCOLMAP_BASECTRL_CODEC_CHANGE_POSTPROCESSING_ERROR_OK,
    PROTOCOLMAP_BASECTRL_CODEC_CHANGE_POSTPROCESSING_ERROR_SERVICE_CHANGE_TIMEOUT,
    PROTOCOLMAP_BASECTRL_CODEC_CHANGE_POSTPROCESSING_ERROR_SERVICE_REJECT,
    PROTOCOLMAP_BASECTRL_CODEC_CHANGE_POSTPROCESSING_ERROR_TIMEOUT
} ENUM8( ProtocolMapBaseCtrlIntfCcCodecChangePostProcessingErrorType);

#define PROTOCOLMAP_CODEC_CHANGE_01_TIMER_VALUE             300 * T100_MS

#define PROTOCOLMAP_BASECTRL_CODEC_FLAGS_NONE               0
#define PROTOCOLMAP_BASECTRL_CODEC_FLAG_CODEC_LIST_SENDED   0x01

typedef struct
{
    // standard codec handling
    uint8                                                  codecListGlobalCapabilities;
    uint8                                                  codecListLocalCapabilities;
    uint8                                                  codecInUse;
    uint8                                                  basicService;
    // codec change
    ProtocolMapBaseCtrlIntfCcCodecChangeStateType          codecChangeState;
    uint8                                                  codecChangeListRequested;
    uint8                                                  codecChangeModeMasterSlave;
    uint8                                                  codecChangeAudioTypeRequested;
    uint8                                                  codecChangeAudioTypeIndicated;
    uint8                                                  codecChangeListReceivedInIWUInfo;
    ProtocolMapBaseCtrlIntfCcCodecChangePostProcessingType codecChangePostProcessing;
    // misc
    uint8                                                  codecListInSend;
    uint8                                                  codecFlags;
} ___linux_packed___ ProtocolMapCodecControlDataType;

typedef enum
{
    PROTOCOLMAP_BASECTRL_CODEC_MUTE_MODE_STATE_NULL,
    PROTOCOLMAP_BASECTRL_CODEC_MUTE_MODE_STATE_INITIATED,
    PROTOCOLMAP_BASECTRL_CODEC_MUTE_MODE_STATE_REQUESTED
} ENUM8( ProtocolMapBaseCtrlIntfCcMuteModeStateType);

typedef struct
{
    uint8 muteModeState;
    uint8 muteModeInitiated;
    uint8 muteModeRequested;
} ___linux_packed___ ProtocolMapMuteControlDataType;
#endif

typedef struct
{
  SwCallEIType                          ei;
  ProtocolMapBaseCtrlIntfCcStateType    State;
  SwCallerIdType                        CallerId;
  SwCallTypeType                        CallType;
  SwSignalType                          Signal;
  uint8                                 DelayedIwuLength;
  uint8                                 DelayedMultikeypadLength;
  uint8                                 DelayedClipLength;
  uint8*                                DelayedIwuPtr;
#ifdef CATIQ
  ProtocolMapCodecControlDataType       codecControl;
  ProtocolMapMuteControlDataType        muteControl;
#endif
} ___linux_packed___ ProtocolMapBaseCtrlIntfCcDataType;

typedef struct
{
  ProtocolMapProtocolIntfCcDataType ProtocolIntfCcData;
  ProtocolMapBaseCtrlIntfCcDataType BaseCtrlIntfCcData[MAX_BASECTRL_INTF_CC];
} ___linux_packed___ ProtocolMapConnectionType;

/****************************************************************************
*                            Global variables/const
****************************************************************************/
ProtocolMapConnectionType ProtocolMapConnection[MAX_PROTOCOL_MAP_CONNECTIONS];
SwAudioTypeType           MacConnectStatus[MAX_PROTOCOL_MAP_CONNECTIONS];

const PmEepCfgType PmEepCfgDefault = PM_EEP_DEFAULT;

/****************************************************************************
*                            Local variables/const
****************************************************************************/

/****************************************************************************
*                          Local Function prototypes
****************************************************************************/
void ProtocolMapPcmSlotInd( SwCcEIType Ccei, uint8 pcmSlotNumber, uint8 codecInUse, uint16 pcmSlotMask);

/****************************************************************************
*                                Implementation
****************************************************************************/

/****************************************************************************
*  FUNCTION: EI2CCEI
*
*  INPUTS  : ei
*  OUTPUTS : none
*  RETURNS : SwCcEIType
*
*  DESCRIPTION:
****************************************************************************/
SwCcEIType EI2CCEI(SwCallEIType ei)
{
  uint8 i;
  for (i = 0; i < MAX_PROTOCOL_MAP_CONNECTIONS;i++)
  {
    uint8 j;
    for (j = 0; j < MAX_BASECTRL_INTF_CC; j++)
    {
      if (ProtocolMapConnection[i].BaseCtrlIntfCcData[j].ei == ei)
      {
        return i + 1;
      }
    }
  }
  return MAX_PROTOCOL_MAP_CONNECTIONS;
}


SwCallEIType CCEI2EI(SwCcEIType Ccei)
{
    SwCcEIType index = SW_GET_CC_EI_IID(Ccei) - 1;
    if(index < MAX_PROTOCOL_MAP_CONNECTIONS)
    {
        return ProtocolMapConnection[index].BaseCtrlIntfCcData[0].ei;
    }
    else
    {
        DEB_ERR("Wrong Ccei %d\n", Ccei);
        return MAX_PROTOCOL_MAP_CONNECTIONS;
    }
}
/****************************************************************************
*  FUNCTION: EI2CCEIandBaseIndex
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION:
****************************************************************************/
SwCcEIType EI2CCEIandBaseIndex(SwCallEIType ei, uint8* BaseIndex)
{
  uint8 i;
  for (i = 0; i < MAX_PROTOCOL_MAP_CONNECTIONS;i++)
  {
    uint8 j;
    for (j = 0; j < MAX_BASECTRL_INTF_CC; j++)
    {
      if (ProtocolMapConnection[i].BaseCtrlIntfCcData[j].ei == ei)
      {
        *BaseIndex = j;
        return i + 1;
      }
    }
  }
  *BaseIndex = MAX_BASECTRL_INTF_CC - 1;
  return MAX_PROTOCOL_MAP_CONNECTIONS;
}

/****************************************************************************
*  FUNCTION:
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS :
*
*  DESCRIPTION:
****************************************************************************/
boolean SwCcConnectExtAudio( SwCallEIType ei, SwAudioTypeType AudioType, uint16 extendedPcmSlotMask, uint8 macLayerMasterSlave, uint8 extendedPcmServiceType)
{
    uint8                         i;
    FpMacConnectAudioAdpcmReqType *newMailPtr;

    if ( AudioType != SW_AUDIOTYPE_MUTE) {
        for ( i = 0; i < MAX_PROTOCOL_MAP_CONNECTIONS;i++)
        {
            if ((EI2CCEI(ei)-1) == i) continue;

            if ( ( ( AudioType & SW_AUDIOTYPE_NONE) 
                && ( ( AudioType & SW_AUDIOTYPE_NONE) != SW_AUDIOTYPE_NONE)
                && ( ( MacConnectStatus[i] & SW_AUDIOTYPE_NONE) == ( AudioType & SW_AUDIOTYPE_NONE)))
              || ( ProtocolMapConnection[i].ProtocolIntfCcData.extendedPcmSlotMask & extendedPcmSlotMask))
            {
                return FALSE;/*--- //savety ---*/
            }
        }
    }

    DEB_TRC( "Ccei:%d FP_MAC_CONNECT_AUDIO_ADPCM %X, %x\n", EI2CCEI(ei), AudioType, extendedPcmSlotMask);

    // store requested audio type
    ProtocolMapConnection[EI2CCEI( ei)-1].BaseCtrlIntfCcData[0].codecControl.codecChangeAudioTypeRequested = AudioType;

    // send mail to stub
    newMailPtr = ( FpMacConnectAudioAdpcmReqType *)AllocateMailPacket( FP_CCF_TASK, sizeof( FpMacConnectAudioAdpcmReqType));
    newMailPtr->PrimitiveIdentifier      = FP_MAC_CONNECT_AUDIO_ADPCM_REQ;
    newMailPtr->bInstance                = FpCcMapLinkNoToLowerStack( EI2CCEI( ei));
    newMailPtr->bAudioType               = ( uint8)AudioType;
    newMailPtr->bExtendedPcmSlotMaskLow  = ( uint8)( extendedPcmSlotMask & 0x00FF),         /* little endian low byte!  */
    newMailPtr->bExtendedPcmSlotMaskHigh = ( uint8)( ( extendedPcmSlotMask & 0xFF00) >> 8); /* little endian high byte! */
    newMailPtr->bMacLayerMasterSlave     = macLayerMasterSlave;
    newMailPtr->bExtendedPcmServiceType  = extendedPcmServiceType;
    DeliverMail( ( uint8 *)newMailPtr);

    MacConnectStatus[EI2CCEI(ei)-1] = AudioType;
    ProtocolMapConnection[EI2CCEI(ei)-1].ProtocolIntfCcData.extendedPcmSlotMask    = extendedPcmSlotMask;
    ProtocolMapConnection[EI2CCEI(ei)-1].ProtocolIntfCcData.extendedPcmServiceType = extendedPcmServiceType;

    return TRUE;
}

/****************************************************************************
*  FUNCTION:
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS :
*
*  DESCRIPTION:
****************************************************************************/
boolean ProtocolMapConnectAdpcm( SwCcEIType Ccei, uint8 bBsIndex)
{
    uint8 bConIndex;
    Ccei      = SW_GET_CC_EI_IID(Ccei);
    bConIndex = Ccei-1;

    DEB_TRC( "ProtocolMapConnectAdpcm, %u, %u, 0x%x, %u, %x, ms:0x%x t:%u\n",
             bConIndex, 
             bBsIndex,
             ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].CallerId,
             ProtocolMapConnection[bConIndex].ProtocolIntfCcData.PcmSlot,
             ProtocolMapConnection[bConIndex].ProtocolIntfCcData.extendedPcmSlotMask,
             ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.codecChangeModeMasterSlave,
             ProtocolMapConnection[bConIndex].ProtocolIntfCcData.extendedPcmServiceType);

    switch ( ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].CallerId)
    {
        case SW_CALLER_ID_PSTN1:
            return SwCcConnectExtAudio( ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].ei, SW_AUDIOTYPE_ADPCMLINE, 0, 0, 0);
#ifdef PROTOCOL_AVM_EXT
        case SW_CALLER_ID_UI:
        case SW_CALLER_ID_PCM1:
        case SW_CALLER_ID_PCM2:
        case SW_CALLER_ID_PCM3:
        case SW_CALLER_ID_PCM4:
        case SW_CALLER_ID_PCM5:
        case SW_CALLER_ID_PCM6:
                
            // (re)start timer, if new SLAVE mac layer request in "on the first step" state
            if ( ( ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.codecChangeState == PROTOCOLMAP_BASECTRL_CODEC_CHANGE_STATE_OUT_AWAIT_MAC_LAYER_INDICATION_OR_IWU_INFO_ON_THE_FIRST_STEP)
              && ( ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.codecChangeModeMasterSlave == IE_SERVICE_CHANGE_INFO_RECEIVING_SIDE_IS_MASTER))
                StartTimer( ( uint8)( PROTOCOLMAP_CODEC_CHANGE_TIMER_01_0 + ( SW_GET_CC_EI_IID( Ccei) - 1)), PROTOCOLMAP_CODEC_CHANGE_01_TIMER_VALUE);

            return SwCcConnectExtAudio( ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].ei,
                                        ProtocolMapConnection[bConIndex].ProtocolIntfCcData.PcmSlot,
                                        ProtocolMapConnection[bConIndex].ProtocolIntfCcData.extendedPcmSlotMask,
                                        ( ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.codecChangeModeMasterSlave == IE_SERVICE_CHANGE_INFO_RECEIVING_SIDE_IS_MASTER) ? 1 : 0,
                                        ProtocolMapConnection[bConIndex].ProtocolIntfCcData.extendedPcmServiceType);
#endif
        default:
            break;
    }
    return TRUE;
}

/****************************************************************************
*  FUNCTION:
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS :
*
*  DESCRIPTION:
****************************************************************************/
void ProtocolMapDisconnectAdpcm(SwCcEIType Ccei)
{
    uint8 cceiIndex = Ccei - 1;
    if(cceiIndex >= MAX_PROTOCOL_MAP_CONNECTIONS)
    {
        DEB_ERR("Wrong Ccei %d\n", Ccei);
        return;
    }
    if ( ( ( MacConnectStatus[cceiIndex] & SW_AUDIOTYPE_NONE) != SW_AUDIOTYPE_NONE)
      || ProtocolMapConnection[cceiIndex].ProtocolIntfCcData.extendedPcmSlotMask)
    {
        if ( MacConnectStatus[cceiIndex] != SW_AUDIOTYPE_EXT_DATA)
        {
            SendMailP1( FP_CCF_TASK, FP_MAC_CONNECT_AUDIO_SILENCE, FpCcMapLinkNoToLowerStack (Ccei));
        }
        MacConnectStatus[cceiIndex] |= SW_AUDIOTYPE_NONE;
        ProtocolMapConnection[cceiIndex].ProtocolIntfCcData.extendedPcmSlotMask = 0;
    }
}

#ifdef PROTOCOL_AVM_EXT
/****************************************************************************
****************************************************************************/
void ProtocolMapSetPcmSlot( SwCallEIType ei, SwAudioTypeType PcmSlot, uint8 codecToSetupBandwidthFor, uint16 extendedPcmSlotMask, uint8 extendedPcmServiceType)
{
    uint8           ConIndex;
    uint8           bBsIndex;
    SwCcEIType      Ccei;
    SwAudioTypeType OldPcmSlot;
    uint16          oldExtendedPcmSlotMask;
    uint8           oldExtendedPcmServiceType;

    Ccei = EI2CCEIandBaseIndex( ei, &bBsIndex);
    ConIndex = SW_GET_CC_EI_IID( Ccei) - 1;

    if ( ( PcmSlot != SW_AUDIOTYPE_NONE) || extendedPcmSlotMask)
    {
      // signaling priority for wideband selection !!! codecToSetupBandwidthFor takes only place, if signaled codec is not available
      if ( ProtocolMapConnection[ConIndex].BaseCtrlIntfCcData[0].codecControl.codecListGlobalCapabilities)
      {
          if ( ProtocolMapConnection[ConIndex].BaseCtrlIntfCcData[0].codecControl.codecInUse)
          {
              if ( GET_CODEC( 0, ProtocolMapConnection[ConIndex].BaseCtrlIntfCcData[0].codecControl.codecInUse) == CODEC_ID_AVM_722)
                  PcmSlot |= SW_AUDIOTYPE_ENABLE_WIDEBAND;
              else
                  PcmSlot &= ~SW_AUDIOTYPE_ENABLE_WIDEBAND;
      
          }
          else
          {
              if ( codecToSetupBandwidthFor)
              {
                  if ( GET_CODEC( 0, codecToSetupBandwidthFor) == CODEC_ID_AVM_722)
                      PcmSlot |= SW_AUDIOTYPE_ENABLE_WIDEBAND;
                  else
                      PcmSlot &= ~SW_AUDIOTYPE_ENABLE_WIDEBAND;
              }
          }
      
      }
    }

    OldPcmSlot = ProtocolMapConnection[ConIndex].ProtocolIntfCcData.PcmSlot;
    ProtocolMapConnection[ConIndex].ProtocolIntfCcData.PcmSlot = PcmSlot;
    oldExtendedPcmSlotMask = ProtocolMapConnection[ConIndex].ProtocolIntfCcData.extendedPcmSlotMask;
    ProtocolMapConnection[ConIndex].ProtocolIntfCcData.extendedPcmSlotMask = extendedPcmSlotMask;
    oldExtendedPcmServiceType = ProtocolMapConnection[ConIndex].ProtocolIntfCcData.extendedPcmServiceType;
    ProtocolMapConnection[ConIndex].ProtocolIntfCcData.extendedPcmServiceType = extendedPcmServiceType;
    
    if ( ( OldPcmSlot != PcmSlot) 
      || ( oldExtendedPcmSlotMask != extendedPcmSlotMask) 
      || ( oldExtendedPcmServiceType != extendedPcmServiceType)) 
    {
        if ( ( PcmSlot == SW_AUDIOTYPE_NONE) && !extendedPcmSlotMask)
        {
            ProtocolMapDisconnectAdpcm( Ccei);
        } 
//        else 
//        {
            ProtocolMapConnectAdpcm( Ccei, bBsIndex);
//        }
    } else {
        DEB_INFO ("ProtocolMapSetPcmSlot, no change for slot %u, mask 0x%x, complete immediately\n",
            PcmSlot, extendedPcmSlotMask);
        ProtocolMapPcmSlotInd( Ccei,
                               0,        /* will not be used */
                               ProtocolMapConnection[SW_GET_CC_EI_IID(Ccei)-1].BaseCtrlIntfCcData[0].codecControl.codecInUse, 
                               extendedPcmSlotMask); 
    }
}
#endif

/****************************************************************************
*  FUNCTION:
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS :
*
*  DESCRIPTION:
****************************************************************************/
SwCallEIType ProtocolMapAllocEi(SwEITypeType Type, uint8 PpNr)
{
  uint8 i;

#ifndef undef
  boolean UnUsed[8] = {TRUE, TRUE, TRUE, TRUE, TRUE, TRUE, TRUE, TRUE};
  UNUSED_PARAM(PpNr);
  for (i = 0; i < MAX_PROTOCOL_MAP_CONNECTIONS; i++)
  {
    uint8 j;
    for (j = 0; j < MAX_BASECTRL_INTF_CC; j++)
    {
      if (ProtocolMapConnection[i].BaseCtrlIntfCcData[j].ei != SW_EI_NONE &&
        SW_GET_EI_DIR(ProtocolMapConnection[i].BaseCtrlIntfCcData[j].ei) == SW_EI_DIR_OUT)
      {
        UnUsed[SW_GET_EI_IID(ProtocolMapConnection[i].BaseCtrlIntfCcData[j].ei)] = FALSE;
      }
    }
  }
  for (i = 0; i < 8; i++)
  {
    if (UnUsed[i])
    {
      return SW_GET_EI_OUT(SW_EI_TASKID_CC, i, Type);
    }
  }
#else
  PpNr--;
  for (i = 0; i < MAX_BASECTRL_INTF_CC; i++) {
    if ((ProtocolMapConnection[PpNr].BaseCtrlIntfCcData[i].ei == SW_EI_NONE) ||
        (SW_GET_EI_DIR(ProtocolMapConnection[PpNr].BaseCtrlIntfCcData[i].ei) != SW_EI_DIR_OUT)) {
      return SW_GET_EI_OUT (SW_EI_TASKID_CC, (PpNr*MAX_BASECTRL_INTF_CC)+i, Type);
    }
  }
#endif
  return SW_EI_NONE;
}

/****************************************************************************
*  FUNCTION:
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS :
*
*  DESCRIPTION:
****************************************************************************/
void PmCfgGetHsRegInfo(PmHsRegInfoType *RegInfo)
{
  RegInfo->RegFlags=EepromReadByte((uint16) EENIR_OFFS(PmSettings.RegInfo.RegFlags));
}


/****************************************************************************
*  FUNCTION:
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS :
*
*  DESCRIPTION:
****************************************************************************/
void PmCfgPutHsRegInfo(PmHsRegInfoType *RegInfo)
{
  EepromWriteByte((uint16) EENIR_OFFS(PmSettings.RegInfo.RegFlags), RegInfo->RegFlags);
}

/****************************************************************************
* Name   : SwCcGetCallerId
* Input  :
*---------------------------------------------------------------------------
* Usage :
****************************************************************************/
SwCallerIdType
SwCcGetCallerId(SwCallEIType ei)
{
  return((SwCallerIdType) (SW_GET_CC_EI_IID(ei)+SW_CALLER_ID_PP1));
}

/****************************************************************************
*  FUNCTION: ProtocolMapRouteMail
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION:
****************************************************************************/
void ProtocolMapRouteMail(TaskIdType TaskId, PrimitiveType Primitive, uint16 tmpLength)
{
  uint8 *NewMailPtr;

  NewMailPtr = AllocateMailPacket(TaskId, tmpLength);
  ProtocolMapMailPtr->Primitive = Primitive;
  memcpy(NewMailPtr, MailPtr, tmpLength);
  DeliverMail(NewMailPtr);
}

/****************************************************************************
*  FUNCTION: ProtocolMapProtocolIntfCleanCcData
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION:
****************************************************************************/
void ProtocolMapProtocolIntfCleanCcData(ProtocolMapProtocolIntfCcDataType *CcData)
{
  uint8 i = 0;

  ProtocolMapProtocolIntfCcDataType DefaultProtocolMapProtocolIntfCcData =
  {
//    SW_EI_NONE,
    PROTOCOLMAP_PROTOCOL_STATE_NULL
    ,SW_CALLER_ID_MAX //QueuedOtherParty
    #ifdef PROTOCOL_AVM_EXT
    ,0
    ,0
    ,0
    #endif
  };

  for (i = 0; i < MAX_PROTOCOL_MAP_CONNECTIONS; i++)
  {
    if (&ProtocolMapConnection[i].ProtocolIntfCcData == CcData)
    {
      break;
    }
  }

  if(i >= MAX_PROTOCOL_MAP_CONNECTIONS)
  {
      DEB_ERR("Wrong index\n", i);
      return;
  }
  
  MacConnectStatus[i] = SW_AUDIOTYPE_NONE;
  ProtocolMapConnection[i].ProtocolIntfCcData.extendedPcmSlotMask    = 0;
  ProtocolMapConnection[i].ProtocolIntfCcData.extendedPcmServiceType = 0;

  memcpy(CcData, &DefaultProtocolMapProtocolIntfCcData, sizeof(ProtocolMapProtocolIntfCcDataType));
}

/****************************************************************************
*  FUNCTION: ProtocolMapBaseCtrlIntfCleanCcData
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION:
****************************************************************************/
void ProtocolMapBaseCtrlIntfCleanCcData(uint8 bConIndex, uint8 bBsIndex)
{
  ProtocolMapBaseCtrlIntfCcDataType *CcData = &ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex];
  ProtocolMapBaseCtrlIntfCcDataType DefaultProtocolMapBaseCtrlIntfCcData =
  {
    SW_EI_NONE,
    PROTOCOLMAP_BASECTRL_STATE_NULL,
    SW_CALLER_ID_MAX,
    0,
    0,
    0,
    0,
    0,
    NULL,
#ifdef CATIQ
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, /*  codecControl; */ 
    { 0, 0, 0 } /* muteControl */ 
#endif
  };

  if(ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].DelayedIwuPtr)
  {
    Free(ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].DelayedIwuPtr);
    ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].DelayedIwuPtr = NULL;
  }
  memcpy(CcData, &DefaultProtocolMapBaseCtrlIntfCcData, sizeof(ProtocolMapBaseCtrlIntfCcDataType));
  TRACE_BASECTRL_STATE_CHANGE( bConIndex,bBsIndex,PROTOCOLMAP_BASECTRL_STATE_NULL);
  
  StopTimer( ( uint8)( PROTOCOLMAP_CODEC_CHANGE_TIMER_01_0 + bConIndex));
}

void PmMoveBaseDataFrom1to0(uint8 bConIndex, uint8 bBsIndex, uint8 bOtherBsIndex)
{
  memcpy(&ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex],
         &ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bOtherBsIndex],
         sizeof(ProtocolMapBaseCtrlIntfCcDataType));
  PM_SET_BASECTRL_STATE(bConIndex,bBsIndex,ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bOtherBsIndex].State);
  ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bOtherBsIndex].DelayedIwuPtr = NULL;
  ProtocolMapBaseCtrlIntfCleanCcData(bConIndex,bOtherBsIndex);
}

/****************************************************************************
*  FUNCTION: ClipReasonCode2GapReasonCode
*
*  INPUTS  :
*  OUTPUTS :
*  RETURNS :
*
*  DESCRIPTION:
****************************************************************************/
static uint8 ClipReasonCode2GapReasonCode(SwReasonCodeType ReasonCode)
{
#ifdef PM_RESERVED_REASON_CODE
  if (ReasonCode == PM_RESERVED_REASON_CODE)
  {
    return 0xE0;
  }
#endif
  switch (ReasonCode)
  {
  case SW_CLIP_NO_REASON:
    return 0x80;
  case SW_CLIP_PRIVATE:
    return 0xA0;
  case SW_CLIP_OUT_OF_AREA:
#ifndef PM_RESERVED_REASON_CODE
    return 0xE0; //Not gap! Using reserved combination
#endif
  case SW_CLIP_UNAVAILABLE:
  case SW_CLIP_CHECKSUM_ERROR:
  case SW_CLIP_TIMEOUT:
  case SW_CLIP_TIME_DATE_FORMAT_ERROR:
  case SW_CLIP_NO_DATA:
  case SW_CLIP_COIN_PHONE_CALL:
  case SW_CLIP_INTERNATIONAL:
  default:
    return 0xC0;
  }
}

/****************************************************************************
* Name  : ProtocolMapRegInfoGetIPUI
* Input :
* Return: .T. , if valid IPUI, .F. if invalid (not registered)
*---------------------------------------------------------------------------
* Usage :
****************************************************************************/
static boolean ProtocolMapRegInfoGetIPUI(SwCcEIType Ccei, uint8* pIPUI)
{
   uint8 RegIndex;

   RegIndex=Ccei-1;

   if (RegIndex<SW_NO_MAC_CONNECTIONS)
   {

     EepromRead((uint16) (EEPROM_IPUI_1 + 5*(RegIndex)),
                 5,pIPUI);

     return( (*(pIPUI+0)!=0xff) ||
             (*(pIPUI+1)!=0xff) ||
             (*(pIPUI+2)!=0xff) ||
             (*(pIPUI+3)!=0xff) ||
             (*(pIPUI+4)!=0xff) );
  }
  else
  {
    return(FALSE);
  }
}

/******************************************************************************
* Name   : ProtocolMapInfoSeek_GetPropData
*-----------------------------------------------------------------------------
* Usage  : Searches for a IWUTOIWU or ESCTOPROP info-element with the correct EMC
* Return : Length of data, zero if no data found
* Output : <*bIwuPtr> pointer to data , invalid if returned length is zero
******************************************************************************/
static uint8 ProtocolMapInfoSeek_GetPropData(uint8 *ie_buf, uint16 ie_buf_length, uint8 **bIwuPtr, uint16 *Emc)
{
  uint8 bIwuLength = 0;
#if defined (PROTOCOL_SWISSVOICE_COMPATIBLE)
  IeIwuToIwuInfoBsHsType OS_MAIL_DATATYPE *p;
  IeEscapeToProprietaryType OS_MAIL_DATATYPE *p2;
  //
  // Iwu to iwu
  p = (IeIwuToIwuInfoBsHsType OS_MAIL_DATATYPE *) infoseek_GetInfoElement (IE_IWU_TO_IWU,
    ie_buf, ie_buf_length );
  if (p) {
    if ((p->bIeProtDisc & 0xBf) == MSG_IWU_PD_CATIQ) {
      bIwuLength = p->bInfoLength + 2;
      *bIwuPtr=(uint8 *)p;
      *Emc = DECT_EMC_UNKNOWN;
    } else if (extract_emc ((acip_buffer_t *)p) != DECT_EMC_UNKNOWN) {
      bIwuLength = p->bInfoLength + 2;
      *bIwuPtr=(uint8 *)p;
      *Emc = (p->bIeDiscHighByte << 8) + p->bIeDiscLowByte;
    }
  } else {
    /* Escape To Proprietary */
    p2 = (IeEscapeToProprietaryType OS_MAIL_DATATYPE *) infoseek_GetInfoElement (IE_ESC_TO_PROP,
      ie_buf, ie_buf_length);
    if (p2 && (extract_emc ((acip_buffer_t *)p2) != DECT_EMC_UNKNOWN)) {
      bIwuLength = p2->bInfoLength + 2;
      *bIwuPtr=(uint8 *)p2;
      *Emc = (p2->bIeDiscHighByte << 8) + p2->bIeDiscLowByte;
    }
  }
#endif
  return (bIwuLength);
}


/****************************************************************************
* Name   : ProtocolMapCcEvMmAccessRightsInd
* Input  :
*---------------------------------------------------------------------------
* Usage : Called when a FP_MNMM_ACCESS_RIGHTS_IND is received.
****************************************************************************/
static void ProtocolMapCcEvMmAccessRightsInd(uint8 *ie_buf, uint16 ie_buf_length, uint8 bLocalNo)
{
  uint8* InfoPtr;
  uint8 nInfoLen;
  uint8 bHsFlag;
  uint16 Emc;
  PmHsRegInfoType RegInfo;

  bHsFlag=1<<(bLocalNo-1);

  // Iwu to iwu
  nInfoLen=ProtocolMapInfoSeek_GetPropData(ie_buf, ie_buf_length, &InfoPtr, &Emc);

  PmCfgGetHsRegInfo(&RegInfo);

  RegInfo.RegFlags|=bHsFlag;

  PmCfgPutHsRegInfo(&RegInfo);
}

/******************************************************************************
*                      Handling Mails From Base Control                       *
*******************************************************************************/
void ProtocolMapSendFP_MNCC_SETUP_REQ( SwCcEIType        Ccei, 
                                       SwCallTypeType    CallType, 
                                       SwSignalType      Signal,
                                       FpSwClipDataType* RawClipDataPtr,
                                       uint8             bIwuLength, 
                                       uint8             bMultikeypadLength,
                                       uint8*            bIwuPtr, 
                                       uint8*            bMultikeypadPtr,
#if defined(CATIQ)
                                       uint8             codecListLocalCapabilities,
                                       uint8             basicService,
                                       uint8             lineId,
                                       uint8             callId,
                                       uint8             delayType,
                                       uint8             callState
#endif
                                      )
{
    uint8 OS_ALLOC_DATATYPE *p;
    uint8                   *NewMailPtr;
    uint8                   bInfoLength;
    uint8                   bNameLength = 0;

    FpMnccGeneralDataType      OS_ALLOC_DATATYPE *pMncc;
    IePortableIdentityIpuiType OS_ALLOC_DATATYPE *IePortableIdentityIpui;
    IeFixedIdentityType        OS_ALLOC_DATATYPE *IeFixedIdentity;
    IeBasicSerType             OS_ALLOC_DATATYPE *IeBasicSer;
    IeSignalType               OS_ALLOC_DATATYPE *IeSignal;
    IeIwuToIwuInfoBsHsType     OS_ALLOC_DATATYPE *IeIwuData;

    uint8 *NewIwuPtr = bIwuLength ? Alloc(bIwuLength) : NULL;

    if ( NewIwuPtr != NULL )
    {
        memcpy(NewIwuPtr, bIwuPtr, bIwuLength);
    }

    bInfoLength = sizeof( IePortableIdentityIpuiType) +
                  sizeof( IeFixedIdentityType) +
                  sizeof( IeBasicSerType) +
                  ((Signal != 0xff) ? sizeof( IeSignalType) : 0);

#ifdef CATIQ
    if ( codecListLocalCapabilities)
        bInfoLength += sizeof( IeCodecListType) +  GET_N_CODECS( codecListLocalCapabilities) * sizeof( codec_def_t);
    
    if (lineId != 0xFF || callId != 0xFF || delayType != 0xFF || callState  != 0xFF)
        bInfoLength += 2;
    if (lineId != 0xFF)
        bInfoLength += 3;
    if(callId != 0xFF)
        bInfoLength += 3;
    if(delayType != 0xFF)
        bInfoLength += 3;
    if(callState  != 0xFF)
        bInfoLength += 3;
#endif

    if (RawClipDataPtr) {
        bInfoLength += sizeof(IeCallingPartyNo2Type) - 1 + RawClipDataPtr->NumberLen;
    }
    if(bIwuLength)
        bInfoLength += ( uint8)bIwuLength;

    if( bMultikeypadLength)
        bInfoLength += ( uint8)( sizeof(IeCalledPartyNoType) - 1 + bMultikeypadLength);

    /* avoid exceeding max dect msg length due to IE_CALLING_PAR_NAME */
    if (RawClipDataPtr && RawClipDataPtr->NameLen && 
            (bInfoLength <= 59 - sizeof(IeCallingPartyNameType))) {
        bNameLength = min (RawClipDataPtr->NameLen, 
            (uint8)(59 - bInfoLength - sizeof (IeCallingPartyNameType) + 1));
        bInfoLength += sizeof(IeCallingPartyNameType) - 1 + bNameLength;
    }

    NewMailPtr = p = ( uint8 OS_ALLOC_DATATYPE *)AllocateMailPacket( FP_CC_TASK, ( uint16)( sizeof(FpMnccGeneralDataType) - 1 + bInfoLength));

    pMncc = (FpMnccGeneralDataType *)p;
    pMncc->PrimitiveIdentifier = FP_MNCC_SETUP_REQ;
    pMncc->bLocalNo            = Ccei;
    pMncc->bPacketLength       = bInfoLength;

    p = pMncc->bData;

    IePortableIdentityIpui = ( IePortableIdentityIpuiType *)p;
    // Portable identity
    IePortableIdentityIpui->bMessageType = IE_PORT_ID;
    IePortableIdentityIpui->bInfoLength  = sizeof(IePortableIdentityIpuiType) - 2;
    IePortableIdentityIpui->bType        = 0x80 | 0x00;  // IPUI
    IePortableIdentityIpui->bLength      = 0x80 | 40;
    ProtocolMapRegInfoGetIPUI( Ccei,IePortableIdentityIpui->bIpui);

    p += sizeof( IePortableIdentityIpuiType);

    // Fixed Identity
    IeFixedIdentity = ( IeFixedIdentityType OS_ALLOC_DATATYPE *)p;

    IeFixedIdentity->bMessageType = IE_FIXED_ID;
    IeFixedIdentity->bInfoLength  = sizeof(IeFixedIdentityType) - 2;
    IeFixedIdentity->bType        = 0x80 | 0x20;
    IeFixedIdentity->bLength      = 0x80 | (36 + 1);
    EepromRead( EEPROM_RFPI, 5, IeFixedIdentity->bPark);

    p += sizeof( IeFixedIdentityType);

    // Basic service (only normal call-class is allowed when FP initiated setup)
    IeBasicSer=( IeBasicSerType OS_ALLOC_DATATYPE *)p;
    IeBasicSer->bMessageType = IE_BASIC_SER;
    switch( CallType)
    {
        case SW_CALLTYPE_EXT:
            IeBasicSer->bCallClassBasicServ = NORMAL_CALL_SETUP;
            break;
        case SW_CALLTYPE_INT:
            IeBasicSer->bCallClassBasicServ = INTERNAL_CALL_SETUP;
            break;
        case SW_CALLTYPE_SERVICE:
            IeBasicSer->bCallClassBasicServ = SERVICE_CALL_SETUP;
            break;
        default:
            IeBasicSer->bCallClassBasicServ = NORMAL_CALL_SETUP;
            break;
    }
#ifdef CATIQ
    IeBasicSer->bCallClassBasicServ &= ~0xF;
    IeBasicSer->bCallClassBasicServ |= basicService & 0xF;
#endif

    p += sizeof( IeBasicSerType);

    if (Signal != 0xff) {
      IeSignal = ( IeSignalType OS_ALLOC_DATATYPE *)p;
      IeSignal->bMessageType = IE_SIGNAL;
      IeSignal->bSignalValue = Signal;
      p += sizeof( IeSignalType);
    }

    if (RawClipDataPtr) {
        // Calling party number.
        ((IeCallingPartyNo2Type *)p)->bMessageType = IE_CALLING_PAR_NO;
        ((IeCallingPartyNo2Type *)p)->bInfoLength  = 2 + RawClipDataPtr->NumberLen;
        ((IeCallingPartyNo2Type *)p)->bNumberType  = NUMBER_TYPE_UNKNOWN | NUMBER_PLAN_ID_ISDN_TEL;
        ((IeCallingPartyNo2Type *)p)->bPresentScreeningType = 
            ClipReasonCode2GapReasonCode(RawClipDataPtr->ReasonCode);
        memcpy(((IeCallingPartyNo2Type *)p)->bCallingPartyAddr, 
            (uint8 *)RawClipDataPtr + sizeof(FpSwClipDataType),
            RawClipDataPtr->NumberLen);
        p += sizeof(IeCallingPartyNo2Type) - 1 + RawClipDataPtr->NumberLen;
        if (bNameLength) {
          ((IeCallingPartyNameType *)p)->bMessageType = IE_CALLING_PAR_NAME;
          ((IeCallingPartyNameType *)p)->bInfoLength  = 1 + bNameLength;
          ((IeCallingPartyNameType *)p)->bPresentScreeningType  = 0;
          memcpy (((IeCallingPartyNameType *)p)->bCallingPartyName, 
              (uint8 *)RawClipDataPtr + sizeof(FpSwClipDataType) + RawClipDataPtr->NumberLen,
              bNameLength);
          p += sizeof(IeCallingPartyNameType) - 1 + bNameLength;
        }
    }

    if ( bMultikeypadLength)
    {
        ( ( IeCalledPartyNoType*)p)->bMessageType = IE_CALLED_PAR_NO;
        ( ( IeCalledPartyNoType*)p)->bInfoLength = (uint8)(sizeof(IeCalledPartyNoType) - 3 + bMultikeypadLength);
        ( ( IeCalledPartyNoType*)p)->bNumberTypeNumberPlanId = 0x80 | NUMBER_TYPE_UNKNOWN | NUMBER_PLAN_ID_UNKNOWN;
        memcpy( ( ( IeCalledPartyNoType *)p)->bCalledPartyAddr, bMultikeypadPtr, bMultikeypadLength);
        p += ( sizeof(IeCalledPartyNoType) - 1 + bMultikeypadLength);
    }

#ifdef CATIQ
    if ( codecListLocalCapabilities)
    {
        byte_to_codec_list_ie( codecListLocalCapabilities, ( IeCodecListType *)p);
        p += sizeof( IeCodecListType) + GET_N_CODECS( codecListLocalCapabilities) * sizeof( codec_def_t);
    }
    // add IE-<<Call-Information>>
    if(lineId != 0xFF || callId != 0xFF || delayType != 0xFF || callState  != 0xFF)
    {
        uint8 i = 0;
        p[i++] = 0x7E;    // IE <<CALL-INFORMATION>>
        p[i++] = 0x0;     // initial legth of IE
        if(lineId != 0xFF)              // Line Id
        {
            p[i++] = 0x0;
            p[i++] = 0x0;
            p[i++] = lineId | 0x80;
        }   
        if(callId != 0xFF)              // Call Id
        {
            p[i++] = 0x1;
            p[i++] = 0x0;
            p[i++] = callId | 0x80;
        }
        if(delayType != 0xFF)           // network delay type
        {
            p[i++] = 0x0;
            p[i++] = 0x5;
            p[i++] = delayType | 0x80;
        }
        if(callState != 0xFF)           // Call status
        {
            p[i++] = 0x2;
            p[i++] = 0x1;
            p[i++] = callState | 0x80;
        }
        p[1] += i - 2;
        p += i;
    }
#endif

  // Iwu to Iwu
    if( NewIwuPtr != NULL )
    {
        IeIwuData = ( IeIwuToIwuInfoBsHsType OS_ALLOC_DATATYPE *)p;
        memcpy( p, NewIwuPtr, bIwuLength);
        if ( NewIwuPtr)
        {
            Free( NewIwuPtr);
        }
    }

    DeliverMail( ( uint8*)NewMailPtr);
}

/****************************************************************************
*  FUNCTION: ProtocolMapHandleSwSetupIndCw
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION:
****************************************************************************/
void ProtocolMapHandleSwSetupIndCw(uint8 *MailPtr, uint8 bBsIndex)
{
  SwCcEIType Ccei;
  uint8 bConIndex;
  uint8 bIwuLength = ProtocolMapMailPtr->SetupInd.IwuLength +
    ProtocolMapMailPtr->SetupInd.MultikeypadLength +
    ProtocolMapMailPtr->SetupInd.ClipLength;

  Ccei      = ProtocolMapMailPtr->SetupInd.DstCallerId - '0';
  bConIndex = Ccei-1;

  ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].ei       = ProtocolMapMailPtr->SetupInd.ei;
  ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].CallerId = ProtocolMapMailPtr->SetupInd.SrcCallerId;
  ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].CallType = ProtocolMapMailPtr->SetupInd.CallType;
  ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].Signal   = ProtocolMapMailPtr->SetupInd.Signal;
  ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].DelayedIwuLength = ProtocolMapMailPtr->SetupInd.IwuLength;
  ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].DelayedMultikeypadLength = ProtocolMapMailPtr->SetupInd.MultikeypadLength;
  ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].DelayedClipLength = ProtocolMapMailPtr->SetupInd.ClipLength;

  if(bIwuLength)
  {
    if (ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].DelayedIwuPtr) {
      Free(ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].DelayedIwuPtr);
    }
    ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].DelayedIwuPtr = 
        Alloc(bIwuLength);
    memcpy(ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].DelayedIwuPtr, 
        ProtocolMapMailPtr->SetupInd.IwuData, bIwuLength);
  }
  PM_SET_BASECTRL_STATE(bConIndex, bBsIndex, PROTOCOLMAP_BASECTRL_STATE_SETUP_DELAYED);
  /* Verlaengert zwar den Timer im dect_manager / Telefon, aber fuehrt zum Senden von
   * CC_INFOS, die dann ggf. noch vor dem SETUP ausgesendet werden */
  /*--- FpSwAlertReq(ProtocolMapMailPtr->SetupInd.ei); ---*/
}

/****************************************************************************
* Name      : ProtocolMapHandleSwSetupInd
* Input     :
*---------------------------------------------------------------------------
* Description: Sends a setup-req to the MAC.
* Notes      : The ei-allocation done prior to calling this function ensures
*              that the HS is a valid and registered handset.              *
****************************************************************************/
void ProtocolMapHandleSwSetupInd( uint8 *MailPtr)
{
  SwCallEIType      ei                    ;
  SwCallTypeType    CallType              ;
  SwCcEIType        Ccei                  ;
  uint8             bConIndex             ;
  uint8             bBsIndex              ;
  FpSwClipDataType* RawClipDataPtr = NULL ;
  uint8             bIwuLength            ;
  uint8             bMultikeypadLength    ;
  uint8*            bIwuPtr               ;
  uint8*            bMultikeypadPtr       ;

  ei                 = ProtocolMapMailPtr->SetupInd.ei;
  CallType           = ProtocolMapMailPtr->SetupInd.CallType;
  Ccei               = ProtocolMapMailPtr->SetupInd.DstCallerId - '0';
  bConIndex          = Ccei - 1;
  bIwuLength         = ProtocolMapMailPtr->SetupInd.IwuLength;
  bMultikeypadLength = ProtocolMapMailPtr->SetupInd.MultikeypadLength;
  bIwuPtr            = ProtocolMapMailPtr->SetupInd.IwuData;
  bMultikeypadPtr    = bIwuPtr         +  bIwuLength;

  DEB_INFO( "ProtocolMapHandleSwSetupInd(Ei=%x, Ccei=%x, CallType=%u, ClipLen=%u)\n", 
            ei, Ccei, CallType, ProtocolMapMailPtr->SetupInd.ClipLength);
  
  if (bConIndex >= MAX_PROTOCOL_MAP_CONNECTIONS) {
    DEB_ERR("ProtocolMapHandleSwSetupInd, con index %u exceeds limit of %u connections\n",
        bConIndex, MAX_PROTOCOL_MAP_CONNECTIONS);
    FpSwRejectReq(ei, SW_RR_USER_BUSY);
    return;
  }
  if (ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].ei != SW_EI_NONE  &&
    ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[1].ei != SW_EI_NONE)
  {
    DEB_ERR("ProtocolMapHandleSwSetupInd, still busy, 0x%x:%u, 0x%x:%u\n",
        ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].ei,
        ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].State,
        ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[1].ei,
        ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[1].State);
    FpSwRejectReq(ei, SW_RR_USER_BUSY);
    return;
  }
  bBsIndex = (ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].ei == SW_EI_NONE) ? 0 : 1;
#ifdef CATIQ 
    // CAT-iq wideband only valid, if codec_list was containded in ACCESS_RIGHTS/LOCATE 
    ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].codecControl.codecListGlobalCapabilities = mmfp_GetCurrentCodecListCapabilities( Ccei);
    ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].codecControl.codecListLocalCapabilities  = 0;
    ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].codecControl.codecInUse                  = 0;
    ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].codecControl.codecListInSend             = 0;
    ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].codecControl.codecFlags                  = PROTOCOLMAP_BASECTRL_CODEC_FLAGS_NONE;
  
    DEB_TRC( "[%u] codecListGlobalCapabilities: 0x%02X, codecList(Given)Capabilities: 0x%02x\n", 
             Ccei, 
             ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].codecControl.codecListGlobalCapabilities, 
             ProtocolMapMailPtr->SetupInd.codec_list_capabilities);

    if ( ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].codecControl.codecListGlobalCapabilities)
    {
/*T*/
// SET_CODEC( ProtocolMapMailPtr->SetupInd.codec_list_capabilities, 0, CODEC_ID_AVM_722)
/*T*/
        // override used codec_list from ACCESS_RIGHTS/LOCATE, if local codec_list is available
        if ( ProtocolMapMailPtr->SetupInd.codec_list_capabilities) 
        {
            ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].codecControl.codecListLocalCapabilities = ProtocolMapMailPtr->SetupInd.codec_list_capabilities;
        }
        else 
        {
            SET_CODEC( ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].codecControl.codecListLocalCapabilities, 0, CODEC_ID_AVM_726);
        }

        // send codec_list in SETUP, if used codec_list is different from ACCESS_RIGHTS/LOCATE codec_list
        if ( ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].codecControl.codecListLocalCapabilities != 
            ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].codecControl.codecListGlobalCapabilities) {
            ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].codecControl.codecListInSend = ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].codecControl.codecListLocalCapabilities;
        }

        // append default fallback codec G.726 if not allready available
        if ( ( GET_N_CODECS( ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].codecControl.codecListInSend) == 1)
          && ( GET_CODEC( 0, ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].codecControl.codecListInSend) == CODEC_ID_AVM_722))
        {
            SET_CODEC( ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].codecControl.codecListInSend, 1, CODEC_ID_AVM_726)
        }

        DEB_TRC( "[%u] codecListLocalCapabilities: 0x%02X, codecListInSend_: 0x%02x\n", 
            Ccei, 
            ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].codecControl.codecListLocalCapabilities,  
            ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].codecControl.codecListInSend);
        
        // select basic service "wideband" if CAT-iq is "on" (codec_list_global_capabilities are vaild) and
        // or used list is greater than one that implies that one codec other than G.726 is contained
        // or used list is one and this codec is not G.726
        ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].codecControl.basicService = 0;
        if ( ( GET_N_CODECS( ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].codecControl.codecListLocalCapabilities) > 1)
          || ( GET_N_CODECS( ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].codecControl.codecListLocalCapabilities) 
            && ( GET_CODEC( 0, ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].codecControl.codecListLocalCapabilities) != CODEC_ID_AVM_726)))
            ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].codecControl.basicService = WIDEBAND_SPEECH_DEFAULTS;
        DEB_TRC( "[%u] basicService: 0x%02x\n", Ccei, ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].codecControl.basicService);
    }
#endif



  if ((ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].ei != SW_EI_NONE) ||
      (ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[1].ei != SW_EI_NONE))
  {
    uint8 bBsOtherIndex = (ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].ei != SW_EI_NONE) ? 0 : 1;
    // call collision: retransmission of setup to pp when old connection released

    if ((ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].State == PROTOCOLMAP_BASECTRL_STATE_CALL_INITIATED) || 
        (ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[1].State == PROTOCOLMAP_BASECTRL_STATE_CALL_INITIATED)) {
      DEB_WARN("ProtocolMapHandleSwSetupInd, reject pending setup from pp\n");
      FpSwRejectReq (ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsOtherIndex].ei, 
          SW_RR_UNKNOWN);
      FpSendReleaseReject (Ccei, FP_MNCC_REJECT_REQ, RR_USER_BUSY);
      ProtocolMapBaseCtrlIntfCleanCcData (bConIndex,bBsOtherIndex);
      if (bBsOtherIndex == 0) {
        PmMoveBaseDataFrom1to0 (bConIndex, bBsOtherIndex, bBsIndex);
        bBsIndex = 0;
      }
      ProtocolMapProtocolIntfCleanCcData (&ProtocolMapConnection[bConIndex].ProtocolIntfCcData);
    } else {
      DEB_ERR("ProtocolMapHandleSwSetupInd, delay setup, 0x%x:%u, 0x%x:%u\n",
          ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].ei,
          ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].State,
          ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[1].ei,
          ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[1].State);
      ProtocolMapHandleSwSetupIndCw (MailPtr, bBsIndex);
      if ((ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].State != PROTOCOLMAP_BASECTRL_STATE_RELPENDING) &&
          (ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[1].State != PROTOCOLMAP_BASECTRL_STATE_RELPENDING)) {
        if (ProtocolMapConnection[bConIndex].ProtocolIntfCcData.State == 
            PROTOCOLMAP_PROTOCOL_STATE_REL_RECEIVED) {
          /* complete pending disc for old connection */
          FpSendReleaseReject(Ccei, FP_MNCC_RELEASE_RES, RR_NORMAL);
          if (ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsOtherIndex].ei != SW_EI_NONE) {
            FpSwRejectReq (ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsOtherIndex].ei,
                SW_RR_NORMAL);
            //Clear Data before copying
            ProtocolMapBaseCtrlIntfCleanCcData(bConIndex,bBsOtherIndex);
            if (bBsOtherIndex == 0) {
              PmMoveBaseDataFrom1to0(bConIndex, bBsOtherIndex, bBsIndex);
              bBsIndex = 0;
            }
            StartTimer(BASEAPP_TIMER , T100_MS);
          }
          ProtocolMapProtocolIntfCleanCcData(&ProtocolMapConnection[bConIndex].ProtocolIntfCcData);
        } else {
          /* disc old connection */
          FpSendReleaseReject (Ccei, FP_MNCC_RELEASE_REQ, RR_NORMAL);
          PM_SET_BASECTRL_STATE ((uint8)(bConIndex), bBsOtherIndex, PROTOCOLMAP_BASECTRL_STATE_RELPENDING);
        }
      }
      return;
    }
  }

  ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].ei       = ei;
  ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].CallerId = ProtocolMapMailPtr->SetupInd.SrcCallerId;
  PM_SET_BASECTRL_STATE((uint8)(bConIndex),bBsIndex,PROTOCOLMAP_BASECTRL_STATE_CALL_PRESENT);
  ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].CallType = ProtocolMapMailPtr->SetupInd.CallType;
  ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].Signal   = ProtocolMapMailPtr->SetupInd.Signal;
//  ProtocolMapConnection[bConIndex].ProtocolIntfCcData.ei       = Ccei;
  // Protocol Site State is cleared at ProtocolMapProtocolIntfCleanCcData and must not be done here

  // calling party nr and name
  if (ProtocolMapMailPtr->SetupInd.ClipLength) {
    RawClipDataPtr = (FpSwClipDataType*)(bMultikeypadPtr + bMultikeypadLength);
  }

  ProtocolMapSendFP_MNCC_SETUP_REQ( Ccei, 
                                    CallType, 
                                    ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].Signal,
                                    RawClipDataPtr,
                                    bIwuLength, bMultikeypadLength,
                                    bIwuPtr, 
                                    bMultikeypadPtr,
#if defined(CATIQ)
                                    ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.codecListInSend,
                                    ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.basicService,
                                    ProtocolMapMailPtr->SetupInd.lineId,
                                    ProtocolMapMailPtr->SetupInd.callId,
                                    ProtocolMapMailPtr->SetupInd.delayType,
                                    ProtocolMapMailPtr->SetupInd.callState
#endif
                                    );
  ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].codecControl.codecFlags |= 
      PROTOCOLMAP_BASECTRL_CODEC_FLAG_CODEC_LIST_SENDED;
  ProtocolMapConnection[bConIndex].ProtocolIntfCcData.State = 
      PROTOCOLMAP_PROTOCOL_STATE_CALL_INITIATED;
}

/******************************************************************************
* Name   : ProtocolMapHandleSwSetupAckInd
*-----------------------------------------------------------------------------
* Usage  : A CC call setup has been received and accepted.
******************************************************************************/
void ProtocolMapHandleSwSetupAckInd( FpSwSetupAckType *mailPtr)
{
    SwCcEIType Ccei;
    uint8      bBsIndex;

    Ccei = EI2CCEIandBaseIndex( mailPtr->ei, &bBsIndex);
    DEB_INFO( "ProtocolMapHandleSwSetupAckInd, state %u, len %u, codec %p, SETUP_ACK_REQ\n",
              ProtocolMapConnection[SW_GET_CC_EI_IID( Ccei)-1].BaseCtrlIntfCcData[bBsIndex].State,
              mailPtr->IwuLength,
              mailPtr->codec_in_use);  /* testing!!! */
#ifdef CATIQ
    if ( mailPtr->codec_in_use)
        ProtocolMapConnection[SW_GET_CC_EI_IID( Ccei)-1].BaseCtrlIntfCcData[bBsIndex].codecControl.codecInUse = mailPtr->codec_in_use;
    if ( ProtocolMapConnection[SW_GET_CC_EI_IID( Ccei)-1].BaseCtrlIntfCcData[bBsIndex].codecControl.codecListGlobalCapabilities)
        ProtocolMapConnection[SW_GET_CC_EI_IID( Ccei)-1].BaseCtrlIntfCcData[bBsIndex].codecControl.codecListInSend = ProtocolMapConnection[SW_GET_CC_EI_IID( Ccei)-1].BaseCtrlIntfCcData[bBsIndex].codecControl.codecInUse;
    
    FpSendMnccMessageUniversalResponse( Ccei, 
                                        FP_MNCC_SETUP_ACK_REQ,
                                        /* Progress Ind auch schicken, wenn HG keine codecListGlobalCapabilities gemeldet hat (fast alle nicht CATiQ-faehigen) */
                                        ProtocolMapConnection[SW_GET_CC_EI_IID (Ccei)-1].BaseCtrlIntfCcData[bBsIndex].codecControl.codecInUse ? ( ( ProtocolMapConnection[SW_GET_CC_EI_IID (Ccei)-1].BaseCtrlIntfCcData[bBsIndex].CallType == SW_CALLTYPE_SERVICE) ? 0 : 1) : 0,
                                        0xFF, // no Signal-IWE
                                        mailPtr->IwuLength, 
                                        mailPtr->IwuData,
                                        ( ProtocolMapConnection[SW_GET_CC_EI_IID( Ccei)-1].BaseCtrlIntfCcData[bBsIndex].codecControl.codecFlags & PROTOCOLMAP_BASECTRL_CODEC_FLAG_CODEC_LIST_SENDED) ? 0 : ProtocolMapConnection[SW_GET_CC_EI_IID (Ccei)-1].BaseCtrlIntfCcData[bBsIndex].codecControl.codecListInSend,
                                        mailPtr->lineId, mailPtr->callId, mailPtr->delayType, mailPtr->callState);
    if ( ProtocolMapConnection[SW_GET_CC_EI_IID (Ccei)-1].BaseCtrlIntfCcData[bBsIndex].codecControl.codecListInSend)
    { 
        // set "on the fist step" state if first send of codec list
        if ( !( ProtocolMapConnection[SW_GET_CC_EI_IID( Ccei)-1].BaseCtrlIntfCcData[bBsIndex].codecControl.codecFlags & PROTOCOLMAP_BASECTRL_CODEC_FLAG_CODEC_LIST_SENDED))
            ProtocolMapConnection[SW_GET_CC_EI_IID( Ccei)-1].BaseCtrlIntfCcData[bBsIndex].codecControl.codecChangeState = PROTOCOLMAP_BASECTRL_CODEC_CHANGE_STATE_OUT_AWAIT_MAC_LAYER_INDICATION_OR_IWU_INFO_ON_THE_FIRST_STEP;

        ProtocolMapConnection[SW_GET_CC_EI_IID( Ccei)-1].BaseCtrlIntfCcData[bBsIndex].codecControl.codecFlags |= PROTOCOLMAP_BASECTRL_CODEC_FLAG_CODEC_LIST_SENDED;
    }

    // set timer if mac layer is requested and the result is not allready indicated
    if ( ProtocolMapConnection[SW_GET_CC_EI_IID( Ccei)-1].BaseCtrlIntfCcData[0].codecControl.codecChangeAudioTypeRequested
      && !ProtocolMapConnection[SW_GET_CC_EI_IID( Ccei)-1].BaseCtrlIntfCcData[0].codecControl.codecChangeAudioTypeIndicated)
        StartTimer( ( uint8)( PROTOCOLMAP_CODEC_CHANGE_TIMER_01_0 + ( SW_GET_CC_EI_IID( Ccei) - 1)), PROTOCOLMAP_CODEC_CHANGE_01_TIMER_VALUE);
#else
    if ( ProtocolMapConnection[SW_GET_CC_EI_IID (Ccei)-1].BaseCtrlIntfCcData[bBsIndex].CallType == SW_CALLTYPE_SERVICE) {
        FpSendMnccMessageWithIwu( Ccei, 
                                  FP_MNCC_SETUP_ACK_REQ, 
                                  mailPtr->IwuLength,
                                  mailPtr->IwuData);
    } else {
        FpSendMnccMessageWithProgress( Ccei, FP_MNCC_SETUP_ACK_REQ);
    }
#endif
    ProtocolMapConnection[SW_GET_CC_EI_IID(Ccei)-1].BaseCtrlIntfCcData[bBsIndex].State = PROTOCOLMAP_BASECTRL_STATE_CALL_PROCEEDING;
}

void ProtocolMapCodecChangeInd( SwCcEIType Ccei, 
                                uint16     operation, 
                                uint16     errorCode, 
                                uint8      codecOld, 
                                uint8      codecNew)
{
    SwCallEIType            ei = CCEI2EI( Ccei);
    ApiFpCodecChangeIndType *codecChangeIndMailPtr;
    uint16                  codecChangeIndMailLength;
    ApiFpCodecListSubType   *codecPtr;

    codecChangeIndMailLength = sizeof( ApiFpCodecChangeIndType) + ( 2 * sizeof( ApiFpCodecListSubType));
    codecChangeIndMailPtr    = ( ApiFpCodecChangeIndType *)Alloc( codecChangeIndMailLength);
    if ( codecChangeIndMailPtr)
    {
        DEB_INFO( "ProtocolMapCodecChangeInd, errorCode: %d\n", errorCode); 
        codecChangeIndMailPtr->PrimitiveIdentifier = API_FP_CODEC_CHANGE_IND;
        codecChangeIndMailPtr->bConnectionEI       = ei;
        codecChangeIndMailPtr->operation           = operation;
        codecChangeIndMailPtr->errorCode           = errorCode;
        codecPtr = ( ApiFpCodecListSubType *)( ( ( uint8 *)codecChangeIndMailPtr) + sizeof( ApiFpCodecChangeIndType));
        codecPtr->length     = sizeof( ApiFpCodecListSubType) - 1;
        codecPtr->codec_list = codecOld;
        codecPtr++;
        codecPtr->length     = sizeof( ApiFpCodecListSubType) - 1;
        codecPtr->codec_list = codecNew;
        SendMail( UI_TASK, codecChangeIndMailLength, ( uint8 * )codecChangeIndMailPtr);
    }
    Free(codecChangeIndMailPtr);
}

void ProtocolMapMuteModeInd( SwCcEIType Ccei, 
                             uint8      muteMode)
{
    SwCallEIType         ei = CCEI2EI( Ccei);
    ApiFpMuteModeIndType *muteModeIndMailPtr;
    uint16               muteModeIndMailLength;

    muteModeIndMailLength = sizeof( ApiFpMuteModeIndType);
    muteModeIndMailPtr    = ( ApiFpMuteModeIndType *)Alloc( muteModeIndMailLength);
    if ( muteModeIndMailPtr)
    {
        DEB_INFO( "ProtocolMapMuteModeInd, muteMode: %02X\n", muteMode); 
        muteModeIndMailPtr->PrimitiveIdentifier = API_FP_MUTE_MODE_IND;
        muteModeIndMailPtr->bConnectionEI       = ei;
        muteModeIndMailPtr->muteMode            = muteMode;
        SendMail( UI_TASK, muteModeIndMailLength, ( uint8 * )muteModeIndMailPtr);
    }
    Free(muteModeIndMailPtr);
}

void ProtocolMapPcmSlotInd( SwCcEIType Ccei, 
                            uint8      pcmSlotNumber,
                            uint8      codecInUse,
                            uint16     pcmSlotMask)
{
    SwCallEIType            ei = CCEI2EI( Ccei);
    ApiFpPcmSlotIndType     *pcmSlotIndMailPtr;
    uint16                  pcmSlotIndMailLength;
    ApiFpCodecListSubType   *codecPtr;
    ApiFpPcmSlotMaskSubType *pcmSlotMaskPtr;

    pcmSlotIndMailLength = sizeof( ApiFpPcmSlotIndType) + sizeof( ApiFpCodecListSubType) + sizeof( ApiFpPcmSlotMaskSubType);
    pcmSlotIndMailPtr    = ( ApiFpPcmSlotIndType *)Alloc( pcmSlotIndMailLength);
    if ( pcmSlotIndMailPtr)
    {
        DEB_INFO( "ProtocolMapPcmSlotInd\n"); 
        pcmSlotIndMailPtr->PrimitiveIdentifier = API_FP_PCM_SLOT_IND;
        pcmSlotIndMailPtr->bConnectionEI       = ei;
        pcmSlotIndMailPtr->pcmSlotNumber       = pcmSlotNumber;
        codecPtr = ( ApiFpCodecListSubType *)( ( ( uint8 *)pcmSlotIndMailPtr) + sizeof( ApiFpPcmSlotIndType));
        codecPtr->length     = sizeof( ApiFpCodecListSubType) - 1;
        codecPtr->codec_list = codecInUse;
        pcmSlotMaskPtr = ( ApiFpPcmSlotMaskSubType *)( ( ( uint8 *)pcmSlotIndMailPtr) + sizeof( ApiFpPcmSlotIndType) + sizeof( ApiFpCodecListSubType));
        pcmSlotMaskPtr->pcmSlotMask = pcmSlotMask;
        SendMail( UI_TASK, pcmSlotIndMailLength, ( uint8 * )pcmSlotIndMailPtr);
    }
    Free(pcmSlotIndMailPtr);
}

void ProtocolMapMuteModePreProcessing( SwCcEIType Ccei)
{
    uint8 cceiIndex = SW_GET_CC_EI_IID( Ccei) - 1;
    if(cceiIndex >= MAX_PROTOCOL_MAP_CONNECTIONS)
    {
        DEB_ERR("Wrong Ccei %d\n", Ccei);
        return;
    }
    DEB_TRC("[%u]ProtocolMapMuteModePreProcessing, FP_MAC_MUTE_MODE 0x%x\n",
        FpCcMapLinkNoToLowerStack (Ccei),
        MUTE_MODE_MUTE);
    SendMailP2( FP_CCF_TASK ,
                FP_MAC_MUTE_MODE,
                FpCcMapLinkNoToLowerStack (Ccei),
                MUTE_MODE_MUTE);
    ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].muteControl.muteModeInitiated = MUTE_MODE_MUTE;
    ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].muteControl.muteModeState     = PROTOCOLMAP_BASECTRL_CODEC_MUTE_MODE_STATE_INITIATED;
    ProtocolMapMuteModeInd( Ccei, MUTE_MODE_MUTE);
}

void ProtocolMapMuteModePostProcessing( SwCcEIType Ccei)
{
    uint8 cceiIndex = SW_GET_CC_EI_IID( Ccei) - 1;
    if(cceiIndex >= MAX_PROTOCOL_MAP_CONNECTIONS)
    {
        DEB_ERR("Wrong Ccei %d\n", Ccei);
        return;
    }
#ifdef undef
    DEB_INFO ("[%u]ProtocolMapMuteModePostProcessing, state %u, %u\n",
        Ccei,
        ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].muteControl.muteModeState,
        ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].muteControl.muteModeRequested);
#endif

    switch ( ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].muteControl.muteModeState)
    {
        case PROTOCOLMAP_BASECTRL_CODEC_MUTE_MODE_STATE_INITIATED :
             ProtocolMapMuteModeInd( Ccei, ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].muteControl.muteModeInitiated);
             break;
        case PROTOCOLMAP_BASECTRL_CODEC_MUTE_MODE_STATE_REQUESTED :
            switch ( ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].muteControl.muteModeRequested)
            {
                case MUTE_MODE_UNMUTE :
                    ProtocolMapMuteModeInd( Ccei, ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].muteControl.muteModeInitiated);
                    ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].muteControl.muteModeState = PROTOCOLMAP_BASECTRL_CODEC_MUTE_MODE_STATE_NULL;
                    break;
                case MUTE_MODE_MUTE :
                default :
                    DEB_TRC("[%u]ProtocolMapMuteModePostProcessing, FP_MAC_MUTE_MODE 0x%x\n", 
                        FpCcMapLinkNoToLowerStack (Ccei),
                        ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].muteControl.muteModeRequested);
                    SendMailP2( FP_CCF_TASK ,
                                FP_MAC_MUTE_MODE,
                                FpCcMapLinkNoToLowerStack (Ccei),
                                ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].muteControl.muteModeRequested);
                    ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].muteControl.muteModeInitiated = ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].muteControl.muteModeRequested;
                    ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].muteControl.muteModeState = PROTOCOLMAP_BASECTRL_CODEC_MUTE_MODE_STATE_INITIATED;
                    break;
            }
            break;
    }
}

void ProtocolMapCodecChangePostProcessing( SwCcEIType Ccei, ProtocolMapBaseCtrlIntfCcCodecChangePostProcessingErrorType postProcessingError)
{
    uint8 cceiIndex = SW_GET_CC_EI_IID( Ccei) - 1;
    if(cceiIndex >= MAX_PROTOCOL_MAP_CONNECTIONS)
    {
        DEB_ERR("Wrong Ccei %d\n", Ccei);
        return;
    }
    if ( ( ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].codecControl.codecChangeAudioTypeIndicated
        && ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].codecControl.codecChangeListReceivedInIWUInfo)
      || ( postProcessingError != PROTOCOLMAP_BASECTRL_CODEC_CHANGE_POSTPROCESSING_ERROR_OK))
    {
        StopTimer( ( uint8)( PROTOCOLMAP_CODEC_CHANGE_TIMER_01_0 + ( cceiIndex)));
        
        /* Die MUTE_IND muss VOR der CODEC_CHANGE_IND geschickt werden, weil NUR die */
        /* CODEC_CHANGE_IND eine voice_data_rsp() zur TelefonApp triggert und dort auch der */
        /* MUTE Status des Treibers gueltig sein muss! */
        // mute mode post processing
        ProtocolMapMuteModePostProcessing( Ccei);

        switch ( postProcessingError)
        {
            case PROTOCOLMAP_BASECTRL_CODEC_CHANGE_POSTPROCESSING_ERROR_OK :
                if ( ( ( ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].codecControl.codecChangeAudioTypeIndicated & SW_AUDIOTYPE_ENABLE_WIDEBAND)
                    && ( GET_CODEC( 0, ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].codecControl.codecChangeListReceivedInIWUInfo) == CODEC_ID_AVM_722))
                  || ( !( ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].codecControl.codecChangeAudioTypeIndicated & SW_AUDIOTYPE_ENABLE_WIDEBAND)
                    && ( GET_CODEC( 0, ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].codecControl.codecChangeListReceivedInIWUInfo) == CODEC_ID_AVM_726)))
                {
                    if ( ( ( ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].codecControl.codecChangeAudioTypeIndicated & SW_AUDIOTYPE_ENABLE_WIDEBAND) == ( MacConnectStatus[cceiIndex] & SW_AUDIOTYPE_ENABLE_WIDEBAND))
                      && ( GET_CODEC( 0, ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].codecControl.codecChangeListReceivedInIWUInfo) == GET_CODEC( 0, ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].codecControl.codecChangeListRequested)))
                    {
                        ProtocolMapCodecChangeInd( Ccei,
                                                   CODEC_CHANGE_OPERATION_RESULT,
                                                   CODEC_CHANGE_ERROR_CODE_OK,
                                                   ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].codecControl.codecInUse,
                                                   ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].codecControl.codecChangeListRequested);
                        ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].codecControl.codecInUse = ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].codecControl.codecChangeListRequested;
                    }
                    else
                    {
                        ProtocolMapCodecChangeInd( Ccei,
                                                   CODEC_CHANGE_OPERATION_RESULT,
                                                   CODEC_CHANGE_ERROR_CODE_SLOT_AND_IWU_FALLBACK,
                                                   ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].codecControl.codecInUse,
                                                   ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].codecControl.codecInUse);
                        ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].codecControl.codecListInSend = ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].codecControl.codecInUse;
                    }
                }
                else
                {
                    ProtocolMapCodecChangeInd( Ccei,
                                               CODEC_CHANGE_OPERATION_RESULT,
                                               CODEC_CHANGE_ERROR_CODE_SLOT_AND_IWU_INCONCLUSIVE,
                                               ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].codecControl.codecInUse,
                                               0);
                    ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].codecControl.codecChangePostProcessing = PROTOCOLMAP_BASECTRL_CODEC_CHANGE_POSTPROCESSING_RELEASE;
                }
                break;

            case PROTOCOLMAP_BASECTRL_CODEC_CHANGE_POSTPROCESSING_ERROR_SERVICE_CHANGE_TIMEOUT :
                ProtocolMapCodecChangeInd( Ccei,
                                           CODEC_CHANGE_OPERATION_RESULT,
                                           CODEC_CHANGE_ERROR_CODE_SERVICE_CHANGE_TIMEOUT,
                                           ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].codecControl.codecInUse,
                                           ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].codecControl.codecInUse);
                ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].codecControl.codecListInSend = ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].codecControl.codecInUse;
                break;

            case PROTOCOLMAP_BASECTRL_CODEC_CHANGE_POSTPROCESSING_ERROR_SERVICE_REJECT :
                ProtocolMapCodecChangeInd( Ccei,
                                           CODEC_CHANGE_OPERATION_RESULT,
                                           CODEC_CHANGE_ERROR_CODE_SERVICE_REJECT,
                                           ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].codecControl.codecInUse,
                                           ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].codecControl.codecInUse);
                ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].codecControl.codecListInSend = ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].codecControl.codecInUse;
                break;

            case PROTOCOLMAP_BASECTRL_CODEC_CHANGE_POSTPROCESSING_ERROR_TIMEOUT :
                DEB_ERR( "MAC layer and/or IWU-Info not in time, audioTypeIndicated: %02X, codecListReceivedInIWUInfo: %02X, release connection!!!\n", 
                          ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].codecControl.codecChangeAudioTypeIndicated,
                          ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].codecControl.codecChangeListReceivedInIWUInfo);
                
                if ( !ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].codecControl.codecChangeAudioTypeIndicated)
                    ProtocolMapCodecChangeInd( Ccei,
                                               CODEC_CHANGE_OPERATION_RESULT,
                                               CODEC_CHANGE_ERROR_CODE_SLOT_CHANGE_TIMEOUT,
                                               ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].codecControl.codecInUse,
                                               0);
                else
                {
                    if ( !ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].codecControl.codecChangeListReceivedInIWUInfo)
                        ProtocolMapCodecChangeInd( Ccei,
                                                   CODEC_CHANGE_OPERATION_RESULT,
                                                   CODEC_CHANGE_ERROR_CODE_IWU_INFO_TIMEOUT,
                                                   ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].codecControl.codecInUse,
                                                   0);
                    else
                        ProtocolMapCodecChangeInd( Ccei,
                                                   CODEC_CHANGE_OPERATION_RESULT,
                                                   CODEC_CHANGE_ERROR_CODE_GENERAL_FAILURE,
                                                   ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].codecControl.codecInUse,
                                                   0);
                }
                
                ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].codecControl.codecChangePostProcessing = PROTOCOLMAP_BASECTRL_CODEC_CHANGE_POSTPROCESSING_RELEASE;
                break;

            default :
                ProtocolMapCodecChangeInd( Ccei,
                                           CODEC_CHANGE_OPERATION_RESULT,
                                           CODEC_CHANGE_ERROR_CODE_GENERAL_FAILURE,
                                           ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].codecControl.codecInUse,
                                           0);
                ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].codecControl.codecChangePostProcessing = PROTOCOLMAP_BASECTRL_CODEC_CHANGE_POSTPROCESSING_RELEASE;
                break;
        }

        switch ( ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].codecControl.codecChangePostProcessing)
        {
            case PROTOCOLMAP_BASECTRL_CODEC_CHANGE_POSTPROCESSING_CALL_PROCEEDING :
                FpSendMnccMessageUniversalResponse( Ccei, 
                                                    FP_MNCC_CALL_PROC_REQ,
                                                    1,    // send Progress-IE
                                                    0xFF, // no signal-IE
                                                    0, 0, // no IWU-IE
                                                    ( ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].codecControl.codecFlags & PROTOCOLMAP_BASECTRL_CODEC_FLAG_CODEC_LIST_SENDED) ? 0 : ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].codecControl.codecListInSend,
                                                    0xFF, 0xFF, 0xFF, 0xFF /* send no call info IE*/);
                if ( ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].codecControl.codecListInSend)
                    ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].codecControl.codecFlags |= PROTOCOLMAP_BASECTRL_CODEC_FLAG_CODEC_LIST_SENDED;
                break;

            case PROTOCOLMAP_BASECTRL_CODEC_CHANGE_POSTPROCESSING_ALERT :
                FpSendMnccMessageUniversalResponse( Ccei, 
                                                    FP_MNCC_ALERT_REQ,
                                                    1,    // send Progress-IE
                                                    0xFF, // no Signal-IE
                                                    0, 0, // no IWU-IE
                                                    ( ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].codecControl.codecFlags & PROTOCOLMAP_BASECTRL_CODEC_FLAG_CODEC_LIST_SENDED) ? 0 : ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].codecControl.codecListInSend,
                                                    0xFF, 0xFF, 0xFF, 0xFF /* send no call info IE*/);
                if ( ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].codecControl.codecListInSend)
                    ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].codecControl.codecFlags |= PROTOCOLMAP_BASECTRL_CODEC_FLAG_CODEC_LIST_SENDED;
                break;

            case PROTOCOLMAP_BASECTRL_CODEC_CHANGE_POSTPROCESSING_CONNECT :
            case PROTOCOLMAP_BASECTRL_CODEC_CHANGE_POSTPROCESSING_CONNECT_NO_AUTH :
                {
                    uint8        codecListInSend = ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].codecControl.codecListInSend;
                    uint8        handsetProp;
                    EmcModelType emcModel        = { DECT_EMC_UNKNOWN, 0};


                    EepromRead( ( uint16)EE_HANDSET_PROP( cceiIndex), 1, &handsetProp);
                    if ( ( handsetProp &= HANDSET_MANUFACTURER_MASK) == HANDSET_MANUFACTURER_EMC_AVAILABLE) 
                        EepromRead( ( uint16)( EE_EMC_MODEL( cceiIndex)), sizeof( emcModel), ( uint8 *)&emcModel);

                    if ( ( ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].codecControl.codecFlags & PROTOCOLMAP_BASECTRL_CODEC_FLAG_CODEC_LIST_SENDED)
                      && ( emcModel.Emc != DECT_EMC_AVM))
                        codecListInSend = 0;
                    
                    FpSendMnccMessageUniversalResponse( Ccei, 
                                                        ( ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].codecControl.codecChangePostProcessing == PROTOCOLMAP_BASECTRL_CODEC_CHANGE_POSTPROCESSING_CONNECT_NO_AUTH) ? FP_MNCC_CONNECT_NO_AUTH_REQ : FP_MNCC_CONNECT_REQ,
                                                        0,    // no Progress-IE
                                                        0xFF, // no Signal-IE
                                                        0, 0, // no IWU-IE
                                                        codecListInSend,
                                                        0xFF, 0xFF, 0xFF, 0xFF /* send no call info IE*/);
                    if ( ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].codecControl.codecListInSend)
                        ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].codecControl.codecFlags |= PROTOCOLMAP_BASECTRL_CODEC_FLAG_CODEC_LIST_SENDED;
                    PM_SET_BASECTRL_STATE( ( uint8)( cceiIndex), 0, PROTOCOLMAP_BASECTRL_STATE_ACTIVE);
                }
                break;

            case PROTOCOLMAP_BASECTRL_CODEC_CHANGE_POSTPROCESSING_RELEASE :
                PM_SET_BASECTRL_STATE( ( uint8)( cceiIndex), 0, PROTOCOLMAP_BASECTRL_STATE_RELPENDING);
                FpSendReleaseReject( Ccei, FP_MNCC_RELEASE_REQ, RR_INCOMPATIBLE_SERVICE);
                break;
        }
        ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].codecControl.codecChangeState = PROTOCOLMAP_BASECTRL_CODEC_CHANGE_STATE_NULL;

#ifdef undef
        /* siehe Kommentar oben */
        // mute mode post processing
        ProtocolMapMuteModePostProcessing( Ccei);
#endif

    }
#if !defined(NDEBUG)
    else
        DEB_INFO( "Codec Change, not all results available, audioTypeIndicated: %02X, codecListReceivedInIWUInfo: %02X\n", 
                  ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].codecControl.codecChangeAudioTypeIndicated,
                  ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[0].codecControl.codecChangeListReceivedInIWUInfo);
#endif
}

void ProtocolMapMACLayerSlotReq( SwCcEIType Ccei)
{
    SwCallEIType ei        = CCEI2EI( Ccei);
    uint8        bConIndex = Ccei - 1;

    // MAC layer is narrowband, but should be wideband ?
    if ( ( GET_CODEC( 0, ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.codecChangeListRequested) == CODEC_ID_AVM_722)
      && !( MacConnectStatus[bConIndex] & SW_AUDIOTYPE_ENABLE_WIDEBAND))
    {
        if ( ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.codecChangeModeMasterSlave == IE_SERVICE_CHANGE_INFO_INITIATING_SIDE_IS_MASTER)
            SwCcConnectExtAudio( ei, 
                                 MacConnectStatus[bConIndex] | SW_AUDIOTYPE_ENABLE_WIDEBAND,
                                 ProtocolMapConnection[bConIndex].ProtocolIntfCcData.extendedPcmSlotMask,
                                 0,
                                 ProtocolMapConnection[bConIndex].ProtocolIntfCcData.extendedPcmServiceType);
        else
            MacConnectStatus[bConIndex] |= SW_AUDIOTYPE_ENABLE_WIDEBAND;
    }
    else
    {
        // MAC layer is wideband, but should be narrowband ?
        if ( ( GET_CODEC( 0, ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.codecChangeListRequested) != CODEC_ID_AVM_722)
          && ( MacConnectStatus[bConIndex] & SW_AUDIOTYPE_ENABLE_WIDEBAND))
        {
            if ( ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.codecChangeModeMasterSlave == IE_SERVICE_CHANGE_INFO_INITIATING_SIDE_IS_MASTER)
            {
                SwCcConnectExtAudio( ei, 
                                     MacConnectStatus[bConIndex] & ~SW_AUDIOTYPE_ENABLE_WIDEBAND,
                                     ProtocolMapConnection[bConIndex].ProtocolIntfCcData.extendedPcmSlotMask,
                                     0,
                                     ProtocolMapConnection[bConIndex].ProtocolIntfCcData.extendedPcmServiceType);
            }
            else
                MacConnectStatus[bConIndex] &= ~SW_AUDIOTYPE_ENABLE_WIDEBAND;
        }
        else
        {
            // no bandwidth change on MAC layer required (do MAC layer indication and IWU-Info implicitly) ?
            ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.codecChangeAudioTypeIndicated    = MacConnectStatus[bConIndex];
            ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.codecChangeListReceivedInIWUInfo = ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.codecChangeListRequested;

            ProtocolMapCodecChangePostProcessing( Ccei, PROTOCOLMAP_BASECTRL_CODEC_CHANGE_POSTPROCESSING_ERROR_OK);
        }
    }
}

#define PROTOCOLMAP_CODEC_CHANGE_REQUEST_NOT_REQUIRED           0
#define PROTOCOLMAP_CODEC_CHANGE_REQUEST_ALLREADY_IN_PROGRESS   1
#define PROTOCOLMAP_CODEC_CHANGE_REQUEST_INOPPORTUNE            2
#define PROTOCOLMAP_CODEC_CHANGE_REQUEST_OUT_INVOKED            3
#define PROTOCOLMAP_CODEC_CHANGE_REQUEST_IN_INVOKED             4

uint16 ProtocolMapCodecChangeRequest( SwCcEIType                                             Ccei, 
                                      uint8                                                  bBsIndex, 
                                      uint8                                                  codecRequested, 
                                      ProtocolMapBaseCtrlIntfCcCodecChangePostProcessingType codecChangePostProcessing)
{
    // compare codec requested (if available) with currently used codec
    uint8 cceiIndex = SW_GET_CC_EI_IID( Ccei) - 1;
    if(cceiIndex >= MAX_PROTOCOL_MAP_CONNECTIONS)
    {
        DEB_ERR("Wrong Ccei %d\n", Ccei);
        return PROTOCOLMAP_CODEC_CHANGE_REQUEST_NOT_REQUIRED;
    }

    if ( codecRequested
      && ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[bBsIndex].codecControl.codecInUse
      && ( codecRequested != ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[bBsIndex].codecControl.codecInUse))
    {
        switch ( ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[bBsIndex].codecControl.codecChangeState)
        {
            case PROTOCOLMAP_BASECTRL_CODEC_CHANGE_STATE_NULL :
                // mute mode pre processing
/*T*/
// verlagert zu SERVICE_ACCEPT
//                ProtocolMapMuteModePreProcessing( Ccei);
/*T*/

                // setup codec change
                ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[bBsIndex].codecControl.codecChangeListRequested = codecRequested;
                ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[bBsIndex].codecControl.codecListInSend          = codecRequested;
      
#ifdef undef // non conformance to spec!
                // append default fallback codec G.726 if not allready available
                if ( ( GET_N_CODECS( ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[bBsIndex].codecControl.codecListInSend) == 1)
                  && ( GET_CODEC( 0, ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[bBsIndex].codecControl.codecListInSend) == CODEC_ID_AVM_722))
                {
                    SET_CODEC( ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[bBsIndex].codecControl.codecListInSend, 1, CODEC_ID_AVM_726)
                }
#endif
                ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[bBsIndex].codecControl.codecChangeAudioTypeIndicated    = 0;
                ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[bBsIndex].codecControl.codecChangeListReceivedInIWUInfo = 0;
                ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[bBsIndex].codecControl.codecChangePostProcessing        = codecChangePostProcessing;
                
                // send SERVICE_CHANGE with new codec
ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[bBsIndex].codecControl.codecChangeModeMasterSlave = IE_SERVICE_CHANGE_INFO_INITIATING_SIDE_IS_MASTER;
/*T*/
// ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[bBsIndex].codecControl.codecChangeModeMasterSlave = IE_SERVICE_CHANGE_INFO_RECEIVING_SIDE_IS_MASTER;
/*T*/
                FpSendMnccMessageServiceChangeRequest( Ccei, 
                                                       ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[bBsIndex].codecControl.codecListInSend,
                                                       ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[bBsIndex].codecControl.codecChangeModeMasterSlave);
                ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[bBsIndex].codecControl.codecFlags |= PROTOCOLMAP_BASECTRL_CODEC_FLAG_CODEC_LIST_SENDED;
                ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[bBsIndex].codecControl.codecChangeState = PROTOCOLMAP_BASECTRL_CODEC_CHANGE_STATE_OUT_SERVICE_CHANGE_SENDED;
                StartTimer( ( uint8)( PROTOCOLMAP_CODEC_CHANGE_TIMER_01_0 + ( SW_GET_CC_EI_IID( Ccei) - 1)), PROTOCOLMAP_CODEC_CHANGE_01_TIMER_VALUE);
                
                return PROTOCOLMAP_CODEC_CHANGE_REQUEST_OUT_INVOKED;

            case PROTOCOLMAP_BASECTRL_CODEC_CHANGE_STATE_IN_AWAIT_APPLICATION_RESPONSE :
                // mute mode pre processing
                ProtocolMapMuteModePreProcessing( Ccei);

                FpSendMnccMessageUniversalResponse( Ccei, 
                                                    FP_MNCC_SERVICE_ACCEPT,
                                                    0,    // no Progress-IE
                                                    0xFF, // no Signal-IE
                                                    0, 0, // no IWU-IE
                                                    0,   // no codec
                                                    0xFF, 0xFF, 0xFF, 0xFF /* send no call info IE*/);

                ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[bBsIndex].codecControl.codecChangeState = PROTOCOLMAP_BASECTRL_CODEC_CHANGE_STATE_OUT_AWAIT_MAC_LAYER_INDICATION_AND_IWU_INFO;

                ProtocolMapMACLayerSlotReq( Ccei);

                return PROTOCOLMAP_CODEC_CHANGE_REQUEST_IN_INVOKED;
        }

        if ( codecRequested == ProtocolMapConnection[cceiIndex].BaseCtrlIntfCcData[bBsIndex].codecControl.codecChangeListRequested)
            return PROTOCOLMAP_CODEC_CHANGE_REQUEST_ALLREADY_IN_PROGRESS;
        
        return PROTOCOLMAP_CODEC_CHANGE_REQUEST_INOPPORTUNE;
    }
    return PROTOCOLMAP_CODEC_CHANGE_REQUEST_NOT_REQUIRED;
}

/******************************************************************************
* Name   : ProtocolMapHandleSwCallProcInd
*-----------------------------------------------------------------------------
* Usage  : A BASECTRL CALL_PROC_REQ has been received
******************************************************************************/
void ProtocolMapHandleSwCallProcInd( FpSwCallProcType *mailPtr)
{
    SwCcEIType Ccei;
    uint8      bBsIndex;
    uint16     returnCode;

    Ccei = EI2CCEIandBaseIndex( mailPtr->ei, &bBsIndex);
#ifdef CATIQ
    // CAT-iq on ?
    if ( ProtocolMapConnection[SW_GET_CC_EI_IID( Ccei)-1].BaseCtrlIntfCcData[bBsIndex].codecControl.codecListGlobalCapabilities)
    {
        returnCode = ProtocolMapCodecChangeRequest( Ccei, bBsIndex, mailPtr->codec_in_use, PROTOCOLMAP_BASECTRL_CODEC_CHANGE_POSTPROCESSING_CALL_PROCEEDING);
        switch ( returnCode)
        {
            case PROTOCOLMAP_CODEC_CHANGE_REQUEST_NOT_REQUIRED :
                if ( mailPtr->codec_in_use)
                {
                    ProtocolMapConnection[SW_GET_CC_EI_IID( Ccei)-1].BaseCtrlIntfCcData[bBsIndex].codecControl.codecInUse      = mailPtr->codec_in_use;
                    ProtocolMapConnection[SW_GET_CC_EI_IID( Ccei)-1].BaseCtrlIntfCcData[bBsIndex].codecControl.codecListInSend = mailPtr->codec_in_use;
                }
            case PROTOCOLMAP_CODEC_CHANGE_REQUEST_INOPPORTUNE :
                FpSendMnccMessageUniversalResponse( Ccei, 
                                                    FP_MNCC_CALL_PROC_REQ,
                                                    1,    // send Progress-IE
                                                    0xFF, // no Signal-IE
                                                    0, 0, // no IWU-IE
                                                    ( ProtocolMapConnection[SW_GET_CC_EI_IID( Ccei)-1].BaseCtrlIntfCcData[bBsIndex].codecControl.codecFlags & PROTOCOLMAP_BASECTRL_CODEC_FLAG_CODEC_LIST_SENDED) ? 0 : ProtocolMapConnection[SW_GET_CC_EI_IID( Ccei)-1].BaseCtrlIntfCcData[bBsIndex].codecControl.codecListInSend,
                                                    mailPtr->lineId, mailPtr->callId, mailPtr->delayType, mailPtr->callState);
                if ( ProtocolMapConnection[SW_GET_CC_EI_IID( Ccei)-1].BaseCtrlIntfCcData[bBsIndex].codecControl.codecListInSend)
                {
                    // set "on the fist step" state if first send of codec list
                    if ( !( ProtocolMapConnection[SW_GET_CC_EI_IID( Ccei)-1].BaseCtrlIntfCcData[bBsIndex].codecControl.codecFlags & PROTOCOLMAP_BASECTRL_CODEC_FLAG_CODEC_LIST_SENDED))
                        ProtocolMapConnection[SW_GET_CC_EI_IID( Ccei)-1].BaseCtrlIntfCcData[bBsIndex].codecControl.codecChangeState = PROTOCOLMAP_BASECTRL_CODEC_CHANGE_STATE_OUT_AWAIT_MAC_LAYER_INDICATION_OR_IWU_INFO_ON_THE_FIRST_STEP;

                    ProtocolMapConnection[SW_GET_CC_EI_IID( Ccei)-1].BaseCtrlIntfCcData[bBsIndex].codecControl.codecFlags |= PROTOCOLMAP_BASECTRL_CODEC_FLAG_CODEC_LIST_SENDED;
                }
                break;
            case PROTOCOLMAP_CODEC_CHANGE_REQUEST_OUT_INVOKED :
                // OK
                break;
            case PROTOCOLMAP_CODEC_CHANGE_REQUEST_ALLREADY_IN_PROGRESS :
                ProtocolMapConnection[SW_GET_CC_EI_IID( Ccei)-1].BaseCtrlIntfCcData[bBsIndex].codecControl.codecChangePostProcessing = PROTOCOLMAP_BASECTRL_CODEC_CHANGE_POSTPROCESSING_CALL_PROCEEDING;
                break;
            default :
                PM_SET_BASECTRL_STATE( ( uint8)( SW_GET_CC_EI_IID( Ccei) - 1), 0, PROTOCOLMAP_BASECTRL_STATE_RELPENDING);
                FpSendReleaseReject( Ccei, FP_MNCC_RELEASE_REQ, RR_INCOMPATIBLE_SERVICE);
                break;
        }
    }
    else
    {
        if ( mailPtr->codec_in_use)
            ProtocolMapConnection[SW_GET_CC_EI_IID( Ccei)-1].BaseCtrlIntfCcData[bBsIndex].codecControl.codecInUse = mailPtr->codec_in_use;
        FpSendMnccMessageUniversalResponse( Ccei, 
                                            FP_MNCC_CALL_PROC_REQ,
                                            1,    // send Progress-IE
                                            0xFF, // no Signal-IE
                                            0, 0, // no IWU-IE
                                            0,    // no CodecList-IE
                                            mailPtr->lineId, mailPtr->callId, mailPtr->delayType, mailPtr->callState);
   }
#endif
#ifndef CATIQ
    FpSendMnccMessageWithProgress( Ccei, FP_MNCC_CALL_PROC_REQ); // send alert-req with PROGRESS_INBAND
#endif
}

/******************************************************************************
* Name   : ProtocolMapHandleSwAlertInd
*-----------------------------------------------------------------------------
* Usage  : A BASECTRL ALERT_REQ has been received.
******************************************************************************/
void ProtocolMapHandleSwAlertInd( FpSwAlertType *mailPtr)
{
    SwCcEIType Ccei;
    uint8      bBsIndex;
    uint16     returnCode;

    Ccei = EI2CCEIandBaseIndex( mailPtr->ei, &bBsIndex);
#ifdef CATIQ
    // CAT-iq on ?
    if ( ProtocolMapConnection[SW_GET_CC_EI_IID( Ccei)-1].BaseCtrlIntfCcData[bBsIndex].codecControl.codecListGlobalCapabilities)
    {
/*T*/
// SET_CODEC( ProtocolMapMailPtr->Alert.codec_in_use, 0, CODEC_ID_AVM_722)
/*T*/
        returnCode = ProtocolMapCodecChangeRequest( Ccei, bBsIndex, mailPtr->codec_in_use, PROTOCOLMAP_BASECTRL_CODEC_CHANGE_POSTPROCESSING_ALERT);
        switch ( returnCode)
        {
            case PROTOCOLMAP_CODEC_CHANGE_REQUEST_NOT_REQUIRED :
                if ( mailPtr->codec_in_use)
                {
                    ProtocolMapConnection[SW_GET_CC_EI_IID( Ccei)-1].BaseCtrlIntfCcData[bBsIndex].codecControl.codecInUse      = mailPtr->codec_in_use;
                    ProtocolMapConnection[SW_GET_CC_EI_IID( Ccei)-1].BaseCtrlIntfCcData[bBsIndex].codecControl.codecListInSend = mailPtr->codec_in_use;
                }
            case PROTOCOLMAP_CODEC_CHANGE_REQUEST_INOPPORTUNE :
                FpSendMnccMessageUniversalResponse( Ccei, 
                                                    FP_MNCC_ALERT_REQ,
                                                    1,    // send Progress-IE
                                                    0xFF, // no Signal-IE
                                                    0, 0, // no IWU-IE
                                                    ( ProtocolMapConnection[SW_GET_CC_EI_IID( Ccei)-1].BaseCtrlIntfCcData[bBsIndex].codecControl.codecFlags & PROTOCOLMAP_BASECTRL_CODEC_FLAG_CODEC_LIST_SENDED) ? 0 : ProtocolMapConnection[SW_GET_CC_EI_IID( Ccei)-1].BaseCtrlIntfCcData[bBsIndex].codecControl.codecListInSend,
                                                    0xFF, 0xFF, 0xFF, 0xFF /* send no call info IE*/);
                if ( ProtocolMapConnection[SW_GET_CC_EI_IID( Ccei)-1].BaseCtrlIntfCcData[bBsIndex].codecControl.codecListInSend)
                {
                    // set "on the fist step" state if first send of codec list
                    if ( !( ProtocolMapConnection[SW_GET_CC_EI_IID( Ccei)-1].BaseCtrlIntfCcData[bBsIndex].codecControl.codecFlags & PROTOCOLMAP_BASECTRL_CODEC_FLAG_CODEC_LIST_SENDED))
                        ProtocolMapConnection[SW_GET_CC_EI_IID( Ccei)-1].BaseCtrlIntfCcData[bBsIndex].codecControl.codecChangeState = PROTOCOLMAP_BASECTRL_CODEC_CHANGE_STATE_OUT_AWAIT_MAC_LAYER_INDICATION_OR_IWU_INFO_ON_THE_FIRST_STEP;
                    
                    ProtocolMapConnection[SW_GET_CC_EI_IID( Ccei)-1].BaseCtrlIntfCcData[bBsIndex].codecControl.codecFlags |= PROTOCOLMAP_BASECTRL_CODEC_FLAG_CODEC_LIST_SENDED;
                }
                break;
            case PROTOCOLMAP_CODEC_CHANGE_REQUEST_OUT_INVOKED :
                // OK
                break;
            case PROTOCOLMAP_CODEC_CHANGE_REQUEST_ALLREADY_IN_PROGRESS :
                ProtocolMapConnection[SW_GET_CC_EI_IID( Ccei)-1].BaseCtrlIntfCcData[bBsIndex].codecControl.codecChangePostProcessing = PROTOCOLMAP_BASECTRL_CODEC_CHANGE_POSTPROCESSING_ALERT;
                break;
            default :
                PM_SET_BASECTRL_STATE( ( uint8)( SW_GET_CC_EI_IID( Ccei) - 1), 0, PROTOCOLMAP_BASECTRL_STATE_RELPENDING);
                FpSendReleaseReject( Ccei, FP_MNCC_RELEASE_REQ, RR_INCOMPATIBLE_SERVICE);
                break;
        }
    }
    else
    {
        if ( mailPtr->codec_in_use)
            ProtocolMapConnection[SW_GET_CC_EI_IID( Ccei)-1].BaseCtrlIntfCcData[bBsIndex].codecControl.codecInUse = mailPtr->codec_in_use;
        FpSendMnccMessageUniversalResponse( Ccei, 
                                            FP_MNCC_ALERT_REQ,
                                            1,    // send Progress-IE
                                            0xFF, // no Signal-IE
                                            0, 0, // no IWU-IE
                                            0,   // no CodecList-IE
                                            0xFF, 0xFF, 0xFF, 0xFF /* send no call info IE*/);
    }
#endif
#ifndef CATIQ
    FpSendMnccMessageWithProgress( Ccei, FP_MNCC_ALERT_REQ); // send alert-req with PROGRESS_INBAND
#endif
}

/******************************************************************************
* Usage  : A BASECTRL DISPLAY_REQ has been received.
******************************************************************************/
void
ProtocolMapHandleSwMultiDisplayInd(SwCallEIType ei)
{
  FpMnccGeneralDataType *NewMailPtr;
  IeMultiDisplayType *InfoPtr;
  SwCcEIType Ccei;
  UNUSED_PARAM(ei);

  Ccei=EI2CCEI(ProtocolMapMailPtr->Header.ei);

  NewMailPtr = (FpMnccGeneralDataType*) AllocateMailPacket(FP_CC_TASK, 
      (uint16) (sizeof(FpMnccGeneralDataType) - 1 + sizeof(IeMultiDisplayType) - 1 +
      ProtocolMapMailPtr->FpSwMultiDisplayInd.InfoLength));
  NewMailPtr->PrimitiveIdentifier = FP_MNCC_INFO_REQ;
  NewMailPtr->bLocalNo            = Ccei;//JJM not good!!!
  NewMailPtr->bPacketLength       = sizeof(IeMultiDisplayType) - 1 + 
    ProtocolMapMailPtr->FpSwMultiDisplayInd.InfoLength;

  InfoPtr = (IeMultiDisplayType*) NewMailPtr->bData;
  InfoPtr->bMessageType           = IE_MULTI_DISP;
  InfoPtr->bInfoLength            = ProtocolMapMailPtr->FpSwMultiDisplayInd.InfoLength;
  memcpy (InfoPtr->bDisplayInfo, ProtocolMapMailPtr->FpSwMultiDisplayInd.DisplayInfo, 
      ProtocolMapMailPtr->FpSwMultiDisplayInd.InfoLength);

  DeliverMail((uint8*) NewMailPtr);
}

uint8 SetValueToBuffer(
    uint32 ulValue,
    uint8 *paBuffer
)
{
    uint8 i = 0;

    if(ulValue < 0x80)
    {
        paBuffer[i++] = ulValue | 0x80;
    }
    else if(ulValue < 0x4000)
    {
        paBuffer[i++] = ulValue >> 7;
        paBuffer[i++] = (uint8)(ulValue & 0x7F) | 0x80;
    }
    else if(ulValue < 0x200000)
    {
        paBuffer[i++] = ulValue >> 14;
        paBuffer[i++] = (ulValue >> 7) & 0x7F;
        paBuffer[i++] = (uint8)(ulValue & 0x7F) | 0x80;
    }
    else if(ulValue < 0x10000000)
    {
        paBuffer[i++] = ulValue >> 21;
        paBuffer[i++] = (ulValue >> 14) & 0x7F;
        paBuffer[i++] = (ulValue >> 7) & 0x7F;
        paBuffer[i++] = (uint8)(ulValue & 0x7F) | 0x80;
    }
    else
    {
        paBuffer[i++] = ulValue >> 28;
        paBuffer[i++] = (ulValue >> 21) & 0x7F;
        paBuffer[i++] = (ulValue >> 14) & 0x7F;
        paBuffer[i++] = (ulValue >> 7) & 0x7F;
        paBuffer[i++] = (uint8)(ulValue & 0x7F) | 0x80;
    }

    return i;
}

/******************************************************************************
* Usage  : A BASECTRL CALL_INFO_REQ has been received
******************************************************************************/
void
ProtocolMapHandleSwCallInfoInd(void)
{
    FpMnccGeneralDataType *NewMailPtr;
    SwCcEIType Ccei;
    uint8 pData[61];
    uint8 ucLengthPos, i=0, codec_in_use;

    Ccei=EI2CCEI(ProtocolMapMailPtr->Header.ei);

    // hier der codec
    codec_in_use = ProtocolMapMailPtr->FpSwCallInfoInd.CodecInUse;


    pData[i++] = IE_CALL_INFORMATION; // IE <<Call Information>>
    ucLengthPos = i;
    pData[i++] = 0;                             // initial length of Call Information
    if (ProtocolMapMailPtr->FpSwCallInfoInd.LineId != 0xFF)
    {
        pData[i++] = 0x0;       // type Line Id
        pData[i++] = 0x0 ;      // sub type: for external call
        i += SetValueToBuffer(ProtocolMapMailPtr->FpSwCallInfoInd.LineId, &pData[i]); // value
    }
    if (ProtocolMapMailPtr->FpSwCallInfoInd.LineType != 0xFF)
    {
        pData[i++] = 0x0;       // type Line Id
        pData[i++] = 0x5;       // sub type: Line type info
        pData[i++] = ProtocolMapMailPtr->FpSwCallInfoInd.LineType; // value
    }
    if (ProtocolMapMailPtr->FpSwCallInfoInd.CallId != 0xFF)
    {
        pData[i++] = 0x1;       // type: Call Id
        pData[i++] = 0x0;       // sub type: Call Id
        i += SetValueToBuffer(ProtocolMapMailPtr->FpSwCallInfoInd.CallId, &pData[i]); // value
    }
    if (ProtocolMapMailPtr->FpSwCallInfoInd.CallStatus != 0xFF)
    {
        pData[i++] = 0x2;       // type: Call status
        pData[i++] = 0x1;       // sub type: Call status
        pData[i++] = ProtocolMapMailPtr->FpSwCallInfoInd.CallStatus; // value
    }
    pData[ucLengthPos] = i - ucLengthPos - 1;                           // final length of IE <<Call Information>>

    NewMailPtr = (FpMnccGeneralDataType*) AllocateMailPacket(FP_CC_TASK,(uint16) (sizeof(FpMnccGeneralDataType) - 1 + pData[ucLengthPos]) + 2);
    NewMailPtr->PrimitiveIdentifier = FP_MNCC_INFO_REQ;
    NewMailPtr->bLocalNo            = Ccei;//JJM not good!!!
    NewMailPtr->bPacketLength       = pData[ucLengthPos] + 2;

    memcpy(NewMailPtr->bData, pData, pData[ucLengthPos] + 2);

    DeliverMail((uint8*) NewMailPtr);
}
/******************************************************************************
* Name   : ProtocolMapHandleSwConnectInd
*-----------------------------------------------------------------------------
* Usage  : A CC call setup has been received and accepted.
******************************************************************************/
void ProtocolMapHandleSwConnectInd( FpSwConnectType *mailPtr)
{
    SwCcEIType   Ccei;
    uint8        bBsIndex;
    uint16       returnCode;

    Ccei = EI2CCEIandBaseIndex( mailPtr->ei, &bBsIndex);

    /*--- DEB_INFO ("ProtocolMapHandleSwConnectInd, State %u, skip ConnectAdpcm\n", ---*/
#ifdef CATIQ
    // CAT-iq on ?
    if ( ProtocolMapConnection[SW_GET_CC_EI_IID( Ccei)-1].BaseCtrlIntfCcData[bBsIndex].codecControl.codecListGlobalCapabilities)
    {
/*T*/
// SET_CODEC( MailPtr->codec_in_use, 0, CODEC_ID_AVM_722)
/*T*/
        returnCode = ProtocolMapCodecChangeRequest( Ccei, 
                                                    bBsIndex, 
                                                    mailPtr->codec_in_use, 
                                                    ( mailPtr->flags & FP_SW_FLG_CONNECT_NO_AUTH) ? PROTOCOLMAP_BASECTRL_CODEC_CHANGE_POSTPROCESSING_CONNECT_NO_AUTH : PROTOCOLMAP_BASECTRL_CODEC_CHANGE_POSTPROCESSING_CONNECT);
        switch ( returnCode)
        {
            case PROTOCOLMAP_CODEC_CHANGE_REQUEST_NOT_REQUIRED :
                if ( mailPtr->codec_in_use)
                {
                    ProtocolMapConnection[SW_GET_CC_EI_IID( Ccei)-1].BaseCtrlIntfCcData[bBsIndex].codecControl.codecInUse      = mailPtr->codec_in_use;
                    ProtocolMapConnection[SW_GET_CC_EI_IID( Ccei)-1].BaseCtrlIntfCcData[bBsIndex].codecControl.codecListInSend = mailPtr->codec_in_use;
                }
                else
                {
                    // set in final call control CONNECT the CAT-iq fallback codec G.726 explicitely, if not allready other settings have taken place
                    if ( !ProtocolMapConnection[SW_GET_CC_EI_IID( Ccei)-1].BaseCtrlIntfCcData[bBsIndex].codecControl.codecInUse) {
                        SET_CODEC( ProtocolMapConnection[SW_GET_CC_EI_IID( Ccei)-1].BaseCtrlIntfCcData[bBsIndex].codecControl.codecInUse, 0, CODEC_ID_AVM_726)
                    }
                }
            case PROTOCOLMAP_CODEC_CHANGE_REQUEST_INOPPORTUNE :
                FpSendMnccMessageUniversalResponse( Ccei, 
                                                    ( mailPtr->flags & FP_SW_FLG_CONNECT_NO_AUTH) ? FP_MNCC_CONNECT_NO_AUTH_REQ : FP_MNCC_CONNECT_REQ,
                                                    0,    // no Progress-IE
                                                    EepromReadByte( EEPROM_TBR_22) ? 0xFF : TONES_OFF, // Signal-IE
                                                    EepromReadByte( EEPROM_TBR_22) ? 0 : mailPtr->Length, mailPtr->Data, // IWU-IE
                                                    ( ProtocolMapConnection[SW_GET_CC_EI_IID( Ccei)-1].BaseCtrlIntfCcData[bBsIndex].codecControl.codecFlags & PROTOCOLMAP_BASECTRL_CODEC_FLAG_CODEC_LIST_SENDED) ? 0 : ProtocolMapConnection[SW_GET_CC_EI_IID( Ccei)-1].BaseCtrlIntfCcData[bBsIndex].codecControl.codecListInSend, // CodecList-IE
                                                    mailPtr->lineId, 
                                                    mailPtr->callId, 
                                                    mailPtr->delayType, 
                                                    mailPtr->callState);
                if ( ProtocolMapConnection[SW_GET_CC_EI_IID( Ccei)-1].BaseCtrlIntfCcData[bBsIndex].codecControl.codecListInSend)
                {
                    // set "on the fist step" state if first send of codec list
                    if ( !( ProtocolMapConnection[SW_GET_CC_EI_IID( Ccei)-1].BaseCtrlIntfCcData[bBsIndex].codecControl.codecFlags & PROTOCOLMAP_BASECTRL_CODEC_FLAG_CODEC_LIST_SENDED))
                        ProtocolMapConnection[SW_GET_CC_EI_IID( Ccei)-1].BaseCtrlIntfCcData[bBsIndex].codecControl.codecChangeState = PROTOCOLMAP_BASECTRL_CODEC_CHANGE_STATE_OUT_AWAIT_MAC_LAYER_INDICATION_OR_IWU_INFO_ON_THE_FIRST_STEP;
                    
                    ProtocolMapConnection[SW_GET_CC_EI_IID( Ccei)-1].BaseCtrlIntfCcData[bBsIndex].codecControl.codecFlags |= PROTOCOLMAP_BASECTRL_CODEC_FLAG_CODEC_LIST_SENDED;
                }
                PM_SET_BASECTRL_STATE((uint8)(SW_GET_CC_EI_IID(Ccei)-1),bBsIndex,PROTOCOLMAP_BASECTRL_STATE_ACTIVE);
                break;
            case PROTOCOLMAP_CODEC_CHANGE_REQUEST_OUT_INVOKED :
                // OK
                break;
            case PROTOCOLMAP_CODEC_CHANGE_REQUEST_ALLREADY_IN_PROGRESS :
                ProtocolMapConnection[SW_GET_CC_EI_IID( Ccei)-1].BaseCtrlIntfCcData[bBsIndex].codecControl.codecChangePostProcessing = 
                    (mailPtr->flags & FP_SW_FLG_CONNECT_NO_AUTH) ? 
                    PROTOCOLMAP_BASECTRL_CODEC_CHANGE_POSTPROCESSING_CONNECT_NO_AUTH : 
                    PROTOCOLMAP_BASECTRL_CODEC_CHANGE_POSTPROCESSING_CONNECT;
                break;
            default :
                PM_SET_BASECTRL_STATE( ( uint8)( SW_GET_CC_EI_IID( Ccei) - 1), 0, PROTOCOLMAP_BASECTRL_STATE_RELPENDING);
                FpSendReleaseReject( Ccei, FP_MNCC_RELEASE_REQ, RR_INCOMPATIBLE_SERVICE);
                break;
        }
    }
    else
    {
        if ( mailPtr->codec_in_use)
            ProtocolMapConnection[SW_GET_CC_EI_IID( Ccei)-1].BaseCtrlIntfCcData[bBsIndex].codecControl.codecInUse = mailPtr->codec_in_use;
        FpSendMnccMessageUniversalResponse (Ccei, 
            (mailPtr->flags & FP_SW_FLG_CONNECT_NO_AUTH) ? 
            FP_MNCC_CONNECT_NO_AUTH_REQ : FP_MNCC_CONNECT_REQ,
            0,    // no Progress-IE
            EepromReadByte( EEPROM_TBR_22) ? 0xFF : TONES_OFF, // Signal-IE
            EepromReadByte( EEPROM_TBR_22) ? 0 : mailPtr->Length, mailPtr->Data, // IWU-IE
            0,    // no CodecList-IE
            mailPtr->lineId, mailPtr->callId, mailPtr->delayType, mailPtr->callState);
        PM_SET_BASECTRL_STATE((uint8)(SW_GET_CC_EI_IID(Ccei)-1),bBsIndex,PROTOCOLMAP_BASECTRL_STATE_ACTIVE);
    }
#endif
}

/******************************************************************************
* Name   : ProtocolMapHandleSwRejectInd
*-----------------------------------------------------------------------------
* Usage  : REJECT_REQ from upper layer
******************************************************************************/
void ProtocolMapHandleSwRejectInd(void)
{
  uint8 bBsIndex;
  uint8 bOtherBsIndex;
  uint8 bConIndex;
  SwCcEIType Ccei;
  ProtocolMapBaseCtrlIntfCcStateType CurBaseState, OtherBaseState;
  PrimitiveType Primitive;

  Ccei           = EI2CCEIandBaseIndex(ProtocolMapMailPtr->Header.ei,&bBsIndex);
  bConIndex      = Ccei-1;
  bOtherBsIndex  = (bBsIndex == 1 ? 0 : 1);

  if (bConIndex>=MAX_PROTOCOL_MAP_CONNECTIONS || bBsIndex>=MAX_BASECTRL_INTF_CC) {
    DEB_WARN ("ProtocolMapHandleSwRejectInd, ill ei 0x%x (%u:%u)\n",
        ProtocolMapMailPtr->Header.ei, bConIndex, bBsIndex);
    return;
  }
  if ((ProtocolMapConnection[bConIndex].ProtocolIntfCcData.State == PROTOCOLMAP_PROTOCOL_STATE_CALL_INITIATED) ||
      (ProtocolMapConnection[bConIndex].ProtocolIntfCcData.State == PROTOCOLMAP_PROTOCOL_STATE_CALL_PRESENT)) {
    Primitive = FP_MNCC_REJECT_REQ;
  } else {
    Primitive = FP_MNCC_RELEASE_REQ;
  }
  CurBaseState = ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].State;
  if (CurBaseState != PROTOCOLMAP_BASECTRL_STATE_NULL) {
    if ((CurBaseState != PROTOCOLMAP_BASECTRL_STATE_SETUP_DELAYED) &&
        (CurBaseState != PROTOCOLMAP_BASECTRL_STATE_RELPENDING)) {
      FpSendReleaseReject(EI2CCEI(ProtocolMapMailPtr->Header.ei), Primitive,
          ProtocolMapMailPtr->RejectInd.Reason);
    }
    ProtocolMapBaseCtrlIntfCleanCcData(bConIndex,bBsIndex);
  }
  /* 2. Ruf (stille Kollision) ebenfalls aufraeumen */
  OtherBaseState = ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bOtherBsIndex].State;
  if (OtherBaseState != PROTOCOLMAP_BASECTRL_STATE_NULL) {
    if ((OtherBaseState != PROTOCOLMAP_BASECTRL_STATE_SETUP_DELAYED) &&
        (OtherBaseState != PROTOCOLMAP_BASECTRL_STATE_RELPENDING)) {
      FpSendReleaseReject(EI2CCEI(ProtocolMapMailPtr->Header.ei), Primitive,
          ProtocolMapMailPtr->RejectInd.Reason);
    }
    if (ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bOtherBsIndex].ei != SW_EI_NONE) {
      /* clear handles inside BASETASK */
      FpSwRejectReq(ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bOtherBsIndex].ei, 
          SW_RR_NORMAL);
    }
    ProtocolMapBaseCtrlIntfCleanCcData(bConIndex,bOtherBsIndex);
  }
  ProtocolMapProtocolIntfCleanCcData(&ProtocolMapConnection[bConIndex].ProtocolIntfCcData);
}

/******************************************************************************
* Name   : ProtocolMapHandleSwReleaseInd
*-----------------------------------------------------------------------------
* Usage  : RELEASE_REQ from upper layer
******************************************************************************/
void ProtocolMapHandleSwReleaseInd(void)
{
  uint8 bBsIndex;
  uint8 bOtherBsIndex;
  uint8 bConIndex;
  SwCcEIType Ccei;

  Ccei           = EI2CCEIandBaseIndex(ProtocolMapMailPtr->Header.ei,&bBsIndex);
  bConIndex      = Ccei-1;
  bOtherBsIndex  = (bBsIndex == 1 ? 0 : 1);

  if (bConIndex>=MAX_PROTOCOL_MAP_CONNECTIONS || bBsIndex>=MAX_BASECTRL_INTF_CC) {
    DEB_WARN ("ProtocolMapHandleSwReleaseInd, ill ei 0x%x (%u:%u)\n",
        ProtocolMapMailPtr->Header.ei, bConIndex, bBsIndex);
    return;
  }
  if (ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bOtherBsIndex].State != 
      PROTOCOLMAP_BASECTRL_STATE_NULL) {
    DEB_ERR ("ProtocolMapHandleSwReleaseInd, ei 0x%x, unexpected other state %u\n",
        ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bOtherBsIndex].ei,
        ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bOtherBsIndex].State);
    if (ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bOtherBsIndex].ei != SW_EI_NONE) {
      /* clear handles inside BASETASK */
      FpSwRejectReq(ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bOtherBsIndex].ei, 
          SW_RR_NORMAL);
    }
    //Clear Data before copying
    ProtocolMapBaseCtrlIntfCleanCcData(bConIndex,bBsIndex);
    // if index 0, move index 1 to index 0
    if (bBsIndex == 0) {
      PmMoveBaseDataFrom1to0(bConIndex, bBsIndex, bOtherBsIndex);
    }
  }
  if (ProtocolMapConnection[bConIndex].ProtocolIntfCcData.State == 
      PROTOCOLMAP_PROTOCOL_STATE_CALL_INITIATED) {
    FpSendReleaseReject (Ccei, FP_MNCC_REJECT_REQ,SW_RR_USER_UNKNOWN);
    FpSwReleaseRes(ProtocolMapMailPtr->Header.ei);
    ProtocolMapProtocolIntfCleanCcData(&ProtocolMapConnection[bConIndex].ProtocolIntfCcData);
    ProtocolMapBaseCtrlIntfCleanCcData(bConIndex,0);
  } else {
    FpSendReleaseReject(Ccei,FP_MNCC_RELEASE_REQ,ProtocolMapMailPtr->RejectInd.Reason);
    ProtocolMapConnection[bConIndex].ProtocolIntfCcData.State = PROTOCOLMAP_PROTOCOL_STATE_REL_PENDING;
    PM_SET_BASECTRL_STATE(bConIndex,0,PROTOCOLMAP_BASECTRL_STATE_REL_RECEIVED);
  }
}

/******************************************************************************
* Name   : ProtocolMapHandleSwReleaseCfm
*-----------------------------------------------------------------------------
* Usage  :
******************************************************************************/
void ProtocolMapHandleSwReleaseCfm(void)
{
  uint8 bBsIndex;
  uint8 bOtherBsIndex;
  uint8 bConIndex;
  SwCcEIType Ccei;
  Ccei           = EI2CCEIandBaseIndex(ProtocolMapMailPtr->Header.ei,&bBsIndex);
  bConIndex      = Ccei-1;
  bOtherBsIndex  = (bBsIndex == 1 ? 0 : 1);

  if (bConIndex>=MAX_PROTOCOL_MAP_CONNECTIONS || bBsIndex>=MAX_BASECTRL_INTF_CC) {
    DEB_WARN ("ProtocolMapHandleSwReleaseCfm, ill ei 0x%x (%u:%u)\n",
        ProtocolMapMailPtr->Header.ei, bConIndex, bBsIndex);
    return;
  }
  if (ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bOtherBsIndex].State != 
      PROTOCOLMAP_BASECTRL_STATE_NULL) {
    // Remove always index 0 before copying
    ProtocolMapBaseCtrlIntfCleanCcData(bConIndex,bBsIndex);
    // if index 0, move index 1 to index 0
    if(bBsIndex == 0)
    {
      PmMoveBaseDataFrom1to0(bConIndex, bBsIndex, bOtherBsIndex);
    }
  }
  FpSendReleaseReject(EI2CCEI(ProtocolMapMailPtr->Header.ei),FP_MNCC_RELEASE_RES, RR_NORMAL);
  ProtocolMapBaseCtrlIntfCleanCcData (bConIndex, 0);
  ProtocolMapProtocolIntfCleanCcData(&ProtocolMapConnection[bConIndex].ProtocolIntfCcData);
}

/****************************************************************************
* Name    : ProtocolMapCcSendAlertBroadCastMail
* Input   : AlertPattern
*---------------------------------------------------------------------------
* Usage   : Broadcasts the specified message to the handsets. This is
*           in accordance with GAP.
****************************************************************************/
void ProtocolMapCcSendAlertBroadCastMail(SwRingPatternType AlertPattern,
    uint8 HandsetMask)
{
  UNUSED_PARAM(HandsetMask);
  SendMailP1(FP_CCF_TASK,FP_ALERT_BROADCAST_REQ,AlertPattern);
}

uint8 ProtocolMapFindActiveIdleBaseCtrlIntfCcData(uint8 bConIndex)
{
  if((ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].State == PROTOCOLMAP_BASECTRL_STATE_ACTIVE)   ||
     (ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].State == PROTOCOLMAP_BASECTRL_STATE_CALL_PROCEEDING) )
    return(0);
  if((ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[1].State == PROTOCOLMAP_BASECTRL_STATE_ACTIVE)   ||
     (ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[1].State == PROTOCOLMAP_BASECTRL_STATE_CALL_PROCEEDING) )
    return(1);
  return(MAX_BASECTRL_INTF_CC);
}


//*******************************************************************************
//*                        Handling Mails from Protocol                         *
//*******************************************************************************

/******************************************************************************
* Name   : ProtocolMapHandleCcEvInfoInd
*-----------------------------------------------------------------------------
* Usage  : Called when a FP_MNCC_INFO_IND is received from CC
******************************************************************************/
void
ProtocolMapHandleCcEvInfoInd(uint8 *MailPtr)
{
  uint8* InfoPtr;
  uint8 nInfoLen;
  FpSwMailPtrType pMail;
  uint8 i;
  uint8 bConIndex = SW_GET_CC_EI_IID(ProtocolMapMailPtr->Header.ei)-1;
  uint8 bBsIndex = ProtocolMapFindActiveIdleBaseCtrlIntfCcData(bConIndex);
  uint16 Emc;

  if (bBsIndex >= MAX_BASECTRL_INTF_CC) {
    DEB_ERR ("ProtocolMapHandleCcEvRejectInd, con %u, ill bs index %u",
        bConIndex + 1, bBsIndex);
    return;
  }
#if defined(CATIQ) /* may contain call information */ 
  /* muss vor IE_MULTI_KEYPAD ausgewertet werden, damit line ggf. vor CallingPartyNumber bekannt ist */
  InfoPtr = infoseek_GetInfoElement(IE_CALL_INFORMATION,
                                    ProtocolMapMailPtr->CcMail.bData,
                                    (uint16) (ProtocolMapMailPtr->CcMail.bPacketLength));
  if (InfoPtr) {
    // parse for CALL INFORMATION
    uint8 i = 0;
    uint8 callInfoLen = InfoPtr[i++];
    pMail = (FpSwMailPtrType) AllocateMailPacket(BASECTRL_TASK, sizeof(FpSwCallInfoReqType));
    pMail->FpSwCallInfoReq.Primitive = FP_SW_CC_CALL_INFO_req;
    pMail->FpSwCallInfoReq.ei = ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].ei;
    pMail->FpSwCallInfoReq.CallId = 0xFF;
    pMail->FpSwCallInfoReq.LineId = 0xFF;
    while(callInfoLen > i)
    {
        uint8 type = InfoPtr[i++];
        uint8 subtype = InfoPtr[i++];
        if(type == 0x1 && subtype == 0x0)
        {
            pMail->FpSwCallInfoReq.CallId = InfoPtr[i++] & 0x7F;
        }
        else if(type == 0x0 && subtype == 0x0)
        {
            pMail->FpSwCallInfoReq.LineId = InfoPtr[i++] & 0x7F;
        }
    }
    DeliverMail((uint8*)pMail);
  }
#endif

  InfoPtr = infoseek_GetInfoElement(IE_MULTI_KEYPAD,
                                    ProtocolMapMailPtr->CcMail.bData,
                                    (uint16) (ProtocolMapMailPtr->CcMail.bPacketLength));
  if (InfoPtr && (nInfoLen = ((IeMultiKeypadType *) InfoPtr)->bInfoLength)) {
      uint8 bOtherBsIndex = (bBsIndex == 1 ? 0 : 1);

      // If bBsIndex state != PROTOCOLMAP_BASECTRL_STATE_CALL_INITIATED
      if (ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].State != PROTOCOLMAP_BASECTRL_STATE_NULL &&
          ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].State != PROTOCOLMAP_BASECTRL_STATE_CALL_INITIATED )
      {
        i=(uint8) (sizeof(FpSwMultiKeyPadReqType)-1+nInfoLen);
        pMail=(FpSwMailPtrType) AllocateMailPacket(BASECTRL_TASK,i);
        pMail->FpSwMultiKeyPadReq.Primitive  = FP_SW_MULTIKEYPAD_req;
        pMail->FpSwMultiKeyPadReq.ei         = ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].ei;
        pMail->FpSwMultiKeyPadReq.InfoLength = nInfoLen;
        memcpy((void *) pMail->FpSwMultiKeyPadReq.KeyPadInfo,
               ((IeMultiKeypadType *) InfoPtr)->bKeypadInfo,
               nInfoLen);
        DeliverMail((uint8*)pMail);
      }
      // bOtherBsIndex state != PROTOCOLMAP_BASECTRL_STATE_CALL_INITIATED && PROTOCOLMAP_BASECTRL_STATE_NULL
      if (ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bOtherBsIndex].State != PROTOCOLMAP_BASECTRL_STATE_NULL &&
          ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bOtherBsIndex].State != PROTOCOLMAP_BASECTRL_STATE_CALL_INITIATED )
      {
        i=(uint8) (sizeof(FpSwMultiKeyPadReqType)-1+nInfoLen);
        pMail=(FpSwMailPtrType) AllocateMailPacket(BASECTRL_TASK,i);
        pMail->FpSwMultiKeyPadReq.Primitive  = FP_SW_MULTIKEYPAD_req;
        pMail->FpSwMultiKeyPadReq.ei         = ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bOtherBsIndex].ei;
        pMail->FpSwMultiKeyPadReq.InfoLength = nInfoLen;
        memcpy((void *) pMail->FpSwMultiKeyPadReq.KeyPadInfo,
               ((IeMultiKeypadType *) InfoPtr)->bKeypadInfo,
               nInfoLen);
        DeliverMail((uint8*)pMail);
      }
  }
#if defined(CATIQ) /* may contain codec_list */
  InfoPtr = infoseek_GetInfoElement( IE_CODEC_LIST,
                                     ProtocolMapMailPtr->CcMail.bData,
                                     (uint16 )(ProtocolMapMailPtr->CcMail.bPacketLength));
  if (InfoPtr) {
      pMail = ( FpSwMailPtrType)AllocateMailPacket( BASECTRL_TASK, sizeof( FpSwCodecIndType));
      pMail->FpSwCodecInd.Primitive  = FP_SW_CODEC_req;
      pMail->FpSwCodecInd.ei         = ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].ei;
      pMail->FpSwCodecInd.codec_list = codec_list_ie_to_byte( ( IeCodecListType * )InfoPtr);
      DEB_TRC( "{%s} codec_list: 0x%02x\n", __func__, pMail->FpSwCodecInd.codec_list);
      DeliverMail( ( uint8 *)pMail);
  }
#endif

  // Iwu to iwu and Esc to Prop
  nInfoLen = ProtocolMapInfoSeek_GetPropData(ProtocolMapMailPtr->CcMail.bData,
      ProtocolMapMailPtr->CcMail.bPacketLength, &InfoPtr, &Emc);
  if (nInfoLen) {
    if (ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].State != PROTOCOLMAP_BASECTRL_STATE_CALL_INITIATED)
    {
        i=(uint8) (sizeof(FpSwIwuToIwuReqType)-1+nInfoLen);
        pMail=(FpSwMailPtrType) AllocateMailPacket(BASECTRL_TASK,i);
        pMail->FpSwIwuToIwuReq.Primitive=FP_SW_CC_INFO_req;
        pMail->FpSwIwuToIwuReq.ei=ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].ei;
        pMail->FpSwIwuToIwuReq.Length=nInfoLen;
        pMail->FpSwIwuToIwuReq.Emc = Emc;
        memcpy((void *) pMail->FpSwIwuToIwuReq.IwuData, InfoPtr, nInfoLen);
        DeliverMail((uint8*)pMail);
    }
    // else ignore !
  }
}

#ifdef CATIQ
uint16 ProtocolMapCcEvaluateRequestCodecListInfoElement( uint8  *ieBufferPtr,
                                                         uint16 ieBufferLength,
                                                         uint8  codecListGlobalCapabilities,
                                                         uint8  basicService,
                                                         uint8  *codecListBalancedRequested)
{
    uint8       *ieFirstCodecListPtr = 0;
    uint16      ieFirstCodecListLength;
    uint8       ieSecondCodecListBuffer[sizeof( IeCodecListType ) + ( sizeof( codec_def_t) * MAX_CODECS_IN_LIST)]; 
    codec_def_t *firstCompatibleCodecEntryPtr = 0;

    if ( byte_to_codec_list_ie( codecListGlobalCapabilities, ( IeCodecListType *)ieSecondCodecListBuffer))
    {
        if ( ( IE_GetInfoElementByElementType( IE_CODEC_LIST,
                                               ieBufferPtr,
                                               ieBufferLength,
                                               &ieFirstCodecListPtr,
                                               &ieFirstCodecListLength,
                                               0, 0, 0) == IE_SCAN_OK)
          && ieFirstCodecListPtr) 
        {
            if ( ( IE_CodecList_GetCompatibleCodec( 0,
                                                    ieFirstCodecListPtr,
                                                    ieFirstCodecListLength,
                                                    ieSecondCodecListBuffer,
                                                    ieSecondCodecListBuffer[1] + 2,
                                                    &firstCompatibleCodecEntryPtr) == IE_SCAN_OK)
              && firstCompatibleCodecEntryPtr)
            { 
                DEB_INFO( "compatible codec found\n");
                if ( codecListBalancedRequested)
                {
                    *codecListBalancedRequested = 0;
                    switch ( firstCompatibleCodecEntryPtr->codec_id)
                    {
                        case CODEC_ID_722 :
                            SET_CODEC( *codecListBalancedRequested, 0, CODEC_ID_AVM_722)
                            SET_CODEC( *codecListBalancedRequested, 1, CODEC_ID_AVM_726)
                            break;
                        default :
                            SET_CODEC( *codecListBalancedRequested, 0, CODEC_ID_AVM_726)
                            break;
                    }
                }
                return 0; // OK, compatible codec found
            }
            DEB_INFO( "both codec lists available, but incompatible !!!failure!!!\n");
            return 3; // both codecLists available, but no compatible codec found !!!failure!!!
        }
        DEB_INFO( "no codec_list IE contained\n");
        if ( codecListBalancedRequested && !*codecListBalancedRequested)
        {
            if ( basicService == WIDEBAND_SPEECH_DEFAULTS)
            {
                SET_CODEC( *codecListBalancedRequested, 0, CODEC_ID_AVM_722)
                SET_CODEC( *codecListBalancedRequested, 1, CODEC_ID_AVM_726)
            }
            else
                SET_CODEC( *codecListBalancedRequested, 0, CODEC_ID_AVM_726)
        }
        return 2; // no codec_list IE contained; use global codec_list implicitly
    }
    DEB_INFO( "no codecListGlobalCapabilities (CAT-iq off), fallback to standard G.726\n");
    if ( codecListBalancedRequested)
    { 
        *codecListBalancedRequested = 0;
        SET_CODEC( *codecListBalancedRequested, 0, CODEC_ID_AVM_726)
    }
    return 1; // no codecListBalancedRequested given; use fallback to non wideband
}
#endif

/******************************************************************************
* Name   : ProtocolMapHandleCcEvSetupInd
*-----------------------------------------------------------------------------
* Usage  : Called when a FP_MNCC_SETUP_IND is received from CC
******************************************************************************/
void ProtocolMapHandleCcEvSetupInd( FpMnccGeneralDataType *mailPtr)
{
    SwCallTypeType CallType;
    SwCallerIdType SrcHsCallerId, DstHsCallerId;
    uint8          Flags = 0;
    boolean        CrossingCall = FALSE;
    CallClassType  CallClass    = 0xFF;
    uint8          bIwuLength;
    uint8          *bIwuPtr;
    uint8          *InfoPtr;
    uint8          *CallInfoPtr;
    IeCallingPartyNoType *CallingNumberPtr;
    IeCalledPartyNoType *CalledNumberPtr;
    uint16         Emc;
    SwCallEIType   ei           = ProtocolMapAllocEi( SW_EI_TYPE_AUDIO, mailPtr->bLocalNo);
    //ProtocolMap eep space.
    PmFlagsType    EepFlags;
    uint8          Ccei         = mailPtr->bLocalNo;
    uint8          bConIndex    = Ccei - 1;
    uint8          CallId = 0xFF, LineId = 0xFF;

    ProtocolMapProtocolIntfCcDataType* pProtocolIntfCcDataPtr = &ProtocolMapConnection[bConIndex].ProtocolIntfCcData;
    ProtocolMapBaseCtrlIntfCcDataType* pBaseCtrlIntfCcDataPtr = &ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0];

    EepromRead( EENIR_OFFS( PmSettings.Flags), sizeof( PmFlagsType),( uint8 *)&EepFlags);

    // call-class element
    InfoPtr = infoseek_GetInfoElement( IE_BASIC_SER,
                                       mailPtr->bData,
                                       mailPtr->bPacketLength);
    if ( InfoPtr)
    {
        CallClass = *(InfoPtr + 1) & CALL_CLASS_MASK;
#ifdef CATIQ 
        ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.basicService = *(InfoPtr + 1) & BASIC_SERVICE_MASK;
#endif
    }

#ifdef CATIQ 
    ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.codecListGlobalCapabilities = mmfp_GetCurrentCodecListCapabilities( Ccei);
    ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.codecListLocalCapabilities  = 0;
    ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.codecInUse                  = 0;
    ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.codecListInSend             = 0;
    ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.codecFlags                  = PROTOCOLMAP_BASECTRL_CODEC_FLAGS_NONE;

    // the call (SETUP) initiating side will RECEIVE!!! the selected codec (codec list e.G. in SETUP_ACK), but will initiate MAC layer change
    /*--- ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.codecChangeModeMasterSlave  = IE_SERVICE_CHANGE_INFO_RECEIVING_SIDE_IS_MASTER; ---*/
    ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.codecChangeModeMasterSlave  = IE_SERVICE_CHANGE_INFO_INITIATING_SIDE_IS_MASTER;

    DEB_TRC( "[%u] codecListGlobalCapabilities: 0x%02X\n", 
             Ccei, 
             ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.codecListGlobalCapabilities);
    if ( ProtocolMapCcEvaluateRequestCodecListInfoElement( mailPtr->bData,
                                                           mailPtr->bPacketLength,
                                                           ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.codecListGlobalCapabilities,
                                                           ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.basicService,
                                                           &ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.codecListLocalCapabilities) > 2)
    {
        DEB_INFO( "ProtocolMapTask, FP_MNCC_SETUP_IND, codec failure\n");
        FpSendReleaseReject( Ccei, FP_MNCC_REJECT_REQ, RR_INCOMPATIBLE_SERVICE);
        ProtocolMapProtocolIntfCleanCcData( &ProtocolMapConnection[bConIndex].ProtocolIntfCcData);
        return;
    }
#endif

/*
#if defined(CATIQ)
  // see ETSI TS 102 527-1, 7.3.2 Basic service wideband speech and default attributes 
  basic_service = InfoPtr ? *(InfoPtr+1) & 0xf : 0xff;
#if !defined(NDEBUG)
  if ( basic_service == 0x8 )
    DEB_INFO("[CATIQ] basic_servic: Wideband speech default setup attributes\n" );
#endif
  InfoPtr = infoseek_GetInfoElement(IE_CODEC_LIST, ProtocolMapMailPtr->CcMail.bData,
                                   (uint16) ProtocolMapMailPtr->CcMail.bPacketLength );
  if ( NULL != InfoPtr )
  {
      uint16 i, n = 0;
      uint8 InfoCodecList[sizeof( IeCodecListType ) + 3 * MAX_CODECS_IN_LIST ]; 
      if ( basic_service != 0x8 )
      {
        DEB_ERR("[CATIQ] error: invalid basic service\n" );
        FpSendReleaseReject(Ccei,FP_MNCC_REJECT_REQ,SW_RR_UNKNOWN);
        return;
      }
      n = ( InfoPtr[1] - 1 ) / 3;
      // get the codec list 
      if ( n && ( REJ_NO_REJECT_REASON != ( reason = fp_handle_codec_list( InfoPtr, 
                      ( uint8 * ) &InfoCodecList[0],
                       sizeof( InfoCodecList )))))
      {
          DEB_ERR( "(%s) negotiation of codec list failed, reason: 0x%x\n", __func__, reason );
          FpSendReleaseReject(Ccei,FP_MNCC_REJECT_REQ,SW_RR_UNKNOWN);
          return ;
      }
      pBaseCtrlIntfCcDataPtr->codec_list = codec_list_ie_to_byte(( IeCodecListType * ) InfoPtr );
  }
  else 
  {
      DEB_TRC( "no IE_CODEC_LIST in setup_ind -> reseted\n" );
      pBaseCtrlIntfCcDataPtr->codec_list = 0;
  }
#endif
*/

  CallingNumberPtr = (IeCallingPartyNoType *)infoseek_GetInfoElement (IE_CALLING_PAR_NO,
      mailPtr->bData, (uint16)mailPtr->bPacketLength);
  if (CallingNumberPtr && (CallingNumberPtr->bInfoLength > 1) && 
      ((CallingNumberPtr->bCallingPartyAddr[0] & 0x60) == 0x20)) { /* presentation restricted */
    Flags |= DECT_API_SETUP_IND_FLG_PRESENTATION_RESTRICTED;
  }

  CalledNumberPtr = (IeCalledPartyNoType *)infoseek_GetInfoElement (IE_CALLED_PAR_NO,
      mailPtr->bData, (uint16)mailPtr->bPacketLength);

  // Iwu to iwu
  bIwuLength = ProtocolMapInfoSeek_GetPropData( mailPtr->bData, 
                                                ( uint16)mailPtr->bPacketLength, 
                                                &bIwuPtr, 
                                                &Emc);
  SrcHsCallerId = Ccei + '0';

  DEB_INFO( "ProtocolMapHandleCcEvSetupInd, src caller id: 0x%x\n",
            SrcHsCallerId);   /* testing!!! */

  if( pProtocolIntfCcDataPtr->State != PROTOCOLMAP_PROTOCOL_STATE_NULL)
  {
    // Reject, Hs no is in use.
    DEB_WARN( "[%u]ProtocolMapHandleCcEvSetupInd, ill state %u\n",
              Ccei, pProtocolIntfCcDataPtr->State);
    FpSendReleaseReject( Ccei,FP_MNCC_REJECT_REQ,SW_RR_UNKNOWN);
    return;
  }
  else
  // Check Hs is waiting on CLIP. Treat Setup as Answer to call.
  if ( pBaseCtrlIntfCcDataPtr->ei != SW_EI_NONE)
  {
    CrossingCall = TRUE;
  }

  // check call class and at the same time require
  // that bit 0..3 of octet 2 is all zero (Basic speech)
  switch ( CallClass)
  {
    case INTERNAL_CALL_SETUP : // 0x90
    case NORMAL_CALL_SETUP :  // 0x80
      if ( !SwGetPcmCallerId()) 
      {
        FpSendReleaseReject (Ccei, FP_MNCC_REJECT_REQ, SW_RR_NO_RESOURCE);
        return;
      }
      DstHsCallerId = SW_CALLER_ID_UI;
      if (CallClass == NORMAL_CALL_SETUP) {
        CallType = SW_CALLTYPE_EXT;
      } else {
        CallType = SW_CALLTYPE_INT;
      }
      break;

    case SERVICE_CALL_SETUP: // b0
    case SERVICE_CALL_SETUP | OTHER:
      if ((CallClass & BASIC_SERVICE_MASK) == OTHER)
      {
        CallType = SW_CALLTYPE_EXT_DATA;
      }
      else
      {
        CallType = SW_CALLTYPE_SERVICE;
      }
      // default to UI
      DstHsCallerId = SW_CALLER_ID_UI;
      ei = ProtocolMapAllocEi( SW_EI_TYPE_DATA, mailPtr->bLocalNo);
      break;

      //
      // NO-BREAK , fall through intended
      //
    default:
      {
        // reject, unconditional, assumes state is S_CON_01_CALL_INITIATED
        FpSendReleaseReject( Ccei,FP_MNCC_REJECT_REQ,SW_RR_USER_REJECTION);
      }
      return;
  }
  ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].CallType = CallType;

  if (CallType!=SW_CALLTYPE_UNKNOWN)
  {
    if (CrossingCall)  /* answer to call */ 
    {
      if ( pBaseCtrlIntfCcDataPtr->CallType == CallType)
      {
        FpSendMnccMessageWithProgress(Ccei,FP_MNCC_ALERT_REQ);  // send alert-req with PROGRESS_INBAND
        SendMailP2(FP_CC_TASK, FP_MNCC_CONNECT_REQ, Ccei, 0);
        PM_SET_BASECTRL_STATE( bConIndex,0,PROTOCOLMAP_BASECTRL_STATE_ACTIVE);

        FpSwConnectReq( pBaseCtrlIntfCcDataPtr->ei);
        pProtocolIntfCcDataPtr->State = PROTOCOLMAP_PROTOCOL_STATE_CONNECTING;
      }
      else
      {
        // you can't just connect because the CallType is different.
        // Reject, Hs no is in use.
        DEB_WARN( "[%u]ProtocolMapHandleCcEvSetupInd, call type unknown\n",
                  Ccei);
        FpSendReleaseReject( Ccei,FP_MNCC_REJECT_REQ,SW_RR_UNKNOWN);
      }
      return;
    }

    {
      unsigned int Offset = 0;
      uint8 *tmpData = NULL;

      if (bIwuLength || CalledNumberPtr || CallingNumberPtr) {
        tmpData = Alloc ((uint8)(bIwuLength + (CalledNumberPtr ? CalledNumberPtr->bInfoLength : 0) +
            (CallingNumberPtr ? CallingNumberPtr->bInfoLength : 0)));
        if (bIwuLength && tmpData != NULL) {
          memcpy( tmpData, bIwuPtr, bIwuLength);
          Offset += bIwuLength;
        }
        if (CalledNumberPtr) {
          memcpy (&tmpData[Offset], &CalledNumberPtr->bNumberTypeNumberPlanId,
            CalledNumberPtr->bInfoLength);
          Offset += CalledNumberPtr->bInfoLength;
        }
        if (CallingNumberPtr) {
          memcpy (&tmpData[Offset], &CallingNumberPtr->bNumberType,
            CallingNumberPtr->bInfoLength);
        }
      }

      // set call ei which for the CC part is a fixed value for
      // each MAC connection
#ifdef CATIQ
    CallInfoPtr = infoseek_GetInfoElement(IE_CALL_INFORMATION, mailPtr->bData, (uint16)mailPtr->bPacketLength);
    if(CallInfoPtr != NULL)
    {
        uint8 i = 0;
        uint8 callInfoLen = InfoPtr[i++];
        while(callInfoLen > i)
        {
            uint8 type = CallInfoPtr[i++];
            uint8 subtype = CallInfoPtr[i++];
            if(type == 0x1 && subtype == 0x0)
            {
                CallId = CallInfoPtr[i++] & 0x7F;
            }
            else if(type == 0x0 && subtype == 0x0)
            {
                LineId = CallInfoPtr[i++] & 0x7F;
            }
        }
    }

      FpSwSetupReq (ei, CallType, DstHsCallerId, SrcHsCallerId, Flags, bIwuLength,
                    (CalledNumberPtr ? CalledNumberPtr->bInfoLength : 0), 
                    (CallingNumberPtr ? CallingNumberPtr->bInfoLength : 0), 
                    ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.codecListLocalCapabilities, CallId, LineId, tmpData );
#else
      FpSwSetupReq (ei, CallType, DstHsCallerId, SrcHsCallerId, Flags, bIwuLength ,
                    (CalledNumberPtr ? CalledNumberPtr->bInfoLength : 0), 
                    (CallingNumberPtr ? CallingNumberPtr->bInfoLength : 0), 
                    tmpData);
#endif

      if (tmpData != NULL)
      {
        Free(tmpData);
      }
      pProtocolIntfCcDataPtr->State = PROTOCOLMAP_PROTOCOL_STATE_CALL_PRESENT;
      /* final dest caller id is unknown here */
      pBaseCtrlIntfCcDataPtr->CallerId = DstHsCallerId;
      pBaseCtrlIntfCcDataPtr->ei = ei;
      PM_SET_BASECTRL_STATE(bConIndex,0,PROTOCOLMAP_BASECTRL_STATE_CALL_INITIATED);
    }
    pBaseCtrlIntfCcDataPtr->CallType = CallType;
//    pProtocolIntfCcDataPtr->ei       = Ccei;
  }
}

#ifdef CATIQ
uint16 ProtocolMapCcEvaluateResponseCodecListInfoElement( uint8  *ieBufferPtr,
                                                          uint16 ieBufferLength,
                                                          uint8  codecListLocalCapabilities,
                                                          uint8  basicService,
                                                          uint8  *codecInUse)
{
    uint8       *ieFirstCodecListPtr = 0;
    uint16      ieFirstCodecListLength;
    uint8       ieSecondCodecListBuffer[sizeof( IeCodecListType ) + ( sizeof( codec_def_t) * MAX_CODECS_IN_LIST)]; 
    codec_def_t *firstCompatibleCodecEntryPtr = 0;

    if ( byte_to_codec_list_ie( codecListLocalCapabilities, ( IeCodecListType *)ieSecondCodecListBuffer))
    {
        if ( ( IE_GetInfoElementByElementType( IE_CODEC_LIST,
                                               ieBufferPtr,
                                               ieBufferLength,
                                               &ieFirstCodecListPtr,
                                               &ieFirstCodecListLength,
                                               0, 0, 0) == IE_SCAN_OK)
          && ieFirstCodecListPtr) 
        {
            if ( ( IE_CodecList_GetCompatibleCodec( 0,
                                                    ieFirstCodecListPtr,
                                                    ieFirstCodecListLength,
                                                    ieSecondCodecListBuffer,
                                                    ieSecondCodecListBuffer[1] + 2,
                                                    &firstCompatibleCodecEntryPtr) == IE_SCAN_OK)
              && firstCompatibleCodecEntryPtr)
            {
                DEB_INFO( "compatible codec found\n");
                if ( codecInUse)
                {
                    *codecInUse = 0;
                    switch ( firstCompatibleCodecEntryPtr->codec_id)
                    {
                        case CODEC_ID_722 :
                            SET_CODEC( *codecInUse, 0, CODEC_ID_AVM_722)
                            break;
                        default :
                            SET_CODEC( *codecInUse, 0, CODEC_ID_AVM_726)
                            break;
                    }
                }
                return 0; // OK, compatible codec found
            } else {
                firstCompatibleCodecEntryPtr = NULL;
                /* Siemens Handgeraet AS28H schickt nach HD-Verbindungen im CC_ALERTING nur G.722 */
                /* Annahme: G.726 ist immer moeglich und es gibt nicht den Fall, dass ein */
                /* Handgeraet wirklich auf G.722 besteht, wenn man selbst diese Option nicht */
                /* angeboten hat */
                if ( ( IE_CodecList_GetCompatibleCodec( 0,
                                                      /* negotiable; G.726; min. delay; Full slot */
                                                      "\x7c\x04\x90\x02\x00\x84",
                                                      6,
                                                      ieSecondCodecListBuffer,
                                                      ieSecondCodecListBuffer[1] + 2,
                                                      &firstCompatibleCodecEntryPtr) == IE_SCAN_OK)
                  && firstCompatibleCodecEntryPtr)
                {
                    if (codecInUse) {
                        *codecInUse = 0;
                        SET_CODEC( *codecInUse, 0, CODEC_ID_AVM_726)
                    }
                    DEB_WARN( "both codec lists available, but incompatible, assume G.726\n");
                    return 0;
                }
            }
            DEB_WARN( "both codec lists available, but incompatible !!!failure!!!\n");
            return 3; // both codec_lists available, but no compatible codec found !!!failure!!!
        }
        DEB_INFO( "no codec_list IE contained\n");
        if ( codecInUse && !*codecInUse)
        {
            if ( basicService == WIDEBAND_SPEECH_DEFAULTS) 
                SET_CODEC( *codecInUse, 0, CODEC_ID_AVM_722)
            else
                SET_CODEC( *codecInUse, 0, CODEC_ID_AVM_726)
        }
        return 2; // no codec_list IE contained; use previous used codec_list implicitly
    }
    DEB_INFO( "no codecListLocalCapabilities (CAT-iq off), fallback to standard G.726\n");
    if ( codecInUse)
    { 
        *codecInUse = 0;
        SET_CODEC( *codecInUse, 0, CODEC_ID_AVM_726)
    }
    return 1; // no local codec_list given; use fallback to non wideband
}

/******************************************************************************
* Name   : ProtocolMapHandleCcEvAlertInd
*-----------------------------------------------------------------------------
* Usage  : Called when a FP_MNCC_ALERT_IND is received from CC
******************************************************************************/
void ProtocolMapHandleCcEvAlertInd( FpMnccGeneralDataType *mailPtr)
{
    SwCcEIType        Ccei      = mailPtr->bLocalNo;
    SwCallEIType      ei        = CCEI2EI( Ccei);
    uint8             bConIndex = Ccei - 1;
    uint16            tmpLength;
    TaskIdentifier    tmpOrgTask, tmpDestTask;

    os_GetMailInfo( ( MailType*)MailPtr, &tmpLength, &tmpOrgTask, &tmpDestTask);

    if ( ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].State)
    {
        if ( ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].State != PROTOCOLMAP_BASECTRL_STATE_ALERTING)
        {
            if ( ProtocolMapCcEvaluateResponseCodecListInfoElement( mailPtr->bData,
                                                                    mailPtr->bPacketLength,
                                                                    ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.codecListLocalCapabilities,
                                                                    ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.basicService,
                                                                    &ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.codecInUse) <= 2)
            {
                DEB_INFO( "ProtocolMapTask, FP_MNCC_ALERT_IND Ccei:%d this ei:%d\n", Ccei, ei);
                FpSwAlert( ei, ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.codecInUse);
                
                if ( ProtocolMapConnection[bConIndex].ProtocolIntfCcData.State == PROTOCOLMAP_PROTOCOL_STATE_CALL_INITIATED)
                {
                    ProtocolMapConnection[bConIndex].ProtocolIntfCcData.State = PROTOCOLMAP_PROTOCOL_STATE_ALERTING;

                    if ( ProtocolMapConnection[bConIndex].ProtocolIntfCcData.QueuedOtherParty != SW_CALLER_ID_MAX)
                      ProtocolMapConnection[bConIndex].ProtocolIntfCcData.QueuedOtherParty = SW_CALLER_ID_MAX;
                }
            }
            else
            {
                DEB_INFO( "ProtocolMapTask, FP_MNCC_ALERT_IND, codec failure\n");
                FpSendReleaseReject( Ccei, FP_MNCC_RELEASE_REQ, RR_INCOMPATIBLE_SERVICE);
                ProtocolMapProtocolIntfCleanCcData( &ProtocolMapConnection[bConIndex].ProtocolIntfCcData);
            }
        }
        // else : ignore more than one ALERT
    }
    else
    {
        DEB_INFO( "ProtocolMapTask, FP_MNCC_ALERT_IND, invalid state\n");
        FpSendReleaseReject( mailPtr->bLocalNo, FP_MNCC_REJECT_REQ, SW_RR_USER_UNKNOWN);
        ProtocolMapProtocolIntfCleanCcData( &ProtocolMapConnection[bConIndex].ProtocolIntfCcData);
    }
}

/******************************************************************************
* Name   : ProtocolMapHandleCcEvConnectInd
*-----------------------------------------------------------------------------
* Usage  : Called when a FP_MNCC_CONNECT_IND is received from CC
******************************************************************************/
void ProtocolMapHandleCcEvConnectInd( FpMnccGeneralDataType *mailPtr)
{
    SwCcEIType   Ccei      = mailPtr->bLocalNo;
    SwCallEIType ei        = CCEI2EI( Ccei);
    uint8        bConIndex = Ccei - 1;

    if ( ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].State)
    {
        PM_SET_BASECTRL_STATE( bConIndex, 0, PROTOCOLMAP_BASECTRL_STATE_ACTIVE);

        if ( ProtocolMapCcEvaluateResponseCodecListInfoElement( mailPtr->bData,
                                                                mailPtr->bPacketLength,
                                                                ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.codecListLocalCapabilities,
                                                                ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.basicService,
                                                                &ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.codecInUse) <= 2)
        {
            DEB_INFO( "ProtocolMapTask, FP_MNCC_CONNECT_IND Ccei:%d this ei:%d\n", Ccei, ei);
            /*--- ProtocolMapConnectAdpcm(Ccei, 0); ---*/   /* should not be called here */
            FpSwConnect( ei, ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.codecInUse);
            
            if ( ProtocolMapConnection[bConIndex].ProtocolIntfCcData.State)
                ProtocolMapConnection[bConIndex].ProtocolIntfCcData.State = PROTOCOLMAP_PROTOCOL_STATE_CONNECTING;
        }
        else
        {
            DEB_INFO( "ProtocolMapTask, FP_MNCC_CONNECT_IND, codec failure\n");
            FpSendReleaseReject( Ccei, FP_MNCC_RELEASE_REQ, RR_INCOMPATIBLE_SERVICE);
            ProtocolMapProtocolIntfCleanCcData( &ProtocolMapConnection[bConIndex].ProtocolIntfCcData);
        }
    }
    else
    { 
        DEB_INFO( "ProtocolMapTask, FP_MNCC_CONNECT_IND, invalid state\n");
        FpSendReleaseReject( Ccei, FP_MNCC_RELEASE_REQ,RR_USER_UNKNOWN);
        ProtocolMapProtocolIntfCleanCcData( &ProtocolMapConnection[bConIndex].ProtocolIntfCcData);
    }
}
#endif

/****************************************************************************
*  FUNCTION: ProtocolMapHandleCcEvReleaseInd
*
*  INPUTS  :
*  OUTPUTS :
*  RETURNS :
*
*  DESCRIPTION:
****************************************************************************/
void ProtocolMapHandleCcEvReleaseInd(uint16 tmpLength)
{
  uint8 bConIndex = SW_GET_CC_EI_IID(ProtocolMapMailPtr->Header.ei)-1;
  SwCallEIType ei = CCEI2EI(ProtocolMapMailPtr->Header.ei);
  // Check for two Base entries
  if(ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].State != PROTOCOLMAP_BASECTRL_STATE_NULL &&
     ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[1].State != PROTOCOLMAP_BASECTRL_STATE_NULL)
  {
    if (ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].State == 
        PROTOCOLMAP_BASECTRL_STATE_SETUP_DELAYED)
    {
      FpSwReleaseReq(ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[1].ei, SW_RR_NORMAL);
      PM_SET_BASECTRL_STATE(bConIndex,1,PROTOCOLMAP_BASECTRL_STATE_RELPENDING);
      FpSwRejectReq(ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].ei, SW_RR_NORMAL);
      memcpy(&ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0],
             &ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[1],
             sizeof(ProtocolMapBaseCtrlIntfCcDataType));
      PM_SET_BASECTRL_STATE(bConIndex,0,ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[1].State);
      ProtocolMapBaseCtrlIntfCleanCcData(bConIndex,1);
    } else if (ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[1].State == 
        PROTOCOLMAP_BASECTRL_STATE_SETUP_DELAYED)
    {
      FpSwReleaseReq(ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].ei, SW_RR_NORMAL);
      PM_SET_BASECTRL_STATE(bConIndex,0,PROTOCOLMAP_BASECTRL_STATE_RELPENDING);
      FpSwRejectReq(ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[1].ei, SW_RR_NORMAL);
      ProtocolMapBaseCtrlIntfCleanCcData(bConIndex,1);
    } else if (!(PM_SW_IS_ACTIVE_CON_STATE(ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].State) ||
      ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].State == PROTOCOLMAP_BASECTRL_STATE_ALERTING )) {
      FpSwRejectReq(ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].ei, SW_RR_NORMAL);
      ProtocolMapBaseCtrlIntfCleanCcData(bConIndex,1);
      FpSwReleaseReq(ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[1].ei, SW_RR_NORMAL);
      PM_SET_BASECTRL_STATE(bConIndex,0,PROTOCOLMAP_BASECTRL_STATE_RELPENDING);

    } else if (!(PM_SW_IS_ACTIVE_CON_STATE(ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[1].State) ||
      ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[1].State == PROTOCOLMAP_BASECTRL_STATE_ALERTING )) {
      FpSwRejectReq(ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[1].ei, SW_RR_NORMAL);
      ProtocolMapBaseCtrlIntfCleanCcData(bConIndex,1);
      FpSwReleaseReq(ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].ei, SW_RR_NORMAL);
      PM_SET_BASECTRL_STATE(bConIndex,0,PROTOCOLMAP_BASECTRL_STATE_RELPENDING);
    }
  }
  else
  if (ei != SW_EI_NONE)
  {
    ProtocolMapMailPtr->Header.ei = ei;
    ProtocolMapRouteMail(BASECTRL_TASK, FP_SW_RELEASE_req, tmpLength);
    ProtocolMapConnection[bConIndex].ProtocolIntfCcData.State = PROTOCOLMAP_PROTOCOL_STATE_REL_RECEIVED;
  }
  else
  {
    FpSendReleaseReject(ProtocolMapMailPtr->CcMail.bLocalNo,FP_MNCC_RELEASE_RES, RR_UNKNOWN);
    ProtocolMapProtocolIntfCleanCcData(&ProtocolMapConnection[bConIndex].ProtocolIntfCcData);
  }
}

void ProtocolMapHandleCcEvReleaseCfm(void)
{
  uint8 bConIndex = (uint8)(SW_GET_CC_EI_IID(ProtocolMapMailPtr->Header.ei)-1);
  uint8 bBsIndex;
  uint8 bOtherBsIndex;

  for (bBsIndex = 0; bBsIndex < MAX_BASECTRL_INTF_CC; bBsIndex++)
  {
    if (ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].State == 
        PROTOCOLMAP_BASECTRL_STATE_REL_RECEIVED)
    {
      // in some special case protocol may send a release cfm with release req. See mail
      // from lhj on 17/dec 2003. This situation has not been fixed, but it will no longer occur.
      FpSwReleaseRes(ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].ei);
      break;
    } else if (ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].State ==
        PROTOCOLMAP_BASECTRL_STATE_RELPENDING)
    {
      FpSwRejectReq(ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].ei,SW_RR_NORMAL);
      break;
    }
  }
  ProtocolMapProtocolIntfCleanCcData(&ProtocolMapConnection[bConIndex].ProtocolIntfCcData);

  if(bBsIndex >= MAX_BASECTRL_INTF_CC)
  {
    if (ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].State != PROTOCOLMAP_BASECTRL_STATE_NULL &&
        ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].ei != SW_EI_NONE)
    {
      FpSwRejectReq(ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].ei,SW_RR_NORMAL);
      ProtocolMapBaseCtrlIntfCleanCcData(bConIndex,0);
    }
    if (ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[1].State != PROTOCOLMAP_BASECTRL_STATE_NULL &&
        ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[1].ei != SW_EI_NONE)
    {
      FpSwRejectReq(ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[1].ei,SW_RR_NORMAL);
      ProtocolMapBaseCtrlIntfCleanCcData(bConIndex,1);
    }
  }
  else
  {
    bOtherBsIndex = (bBsIndex == 1 ? 0 : 1);
    //Clear Data before copying
    ProtocolMapBaseCtrlIntfCleanCcData(bConIndex,bBsIndex);
    if(bBsIndex == 0)
    {
      PmMoveBaseDataFrom1to0(bConIndex, bBsIndex, bOtherBsIndex);
    }
    StartTimer(BASEAPP_TIMER , T100_MS);
  }
}

void ProtocolMapHandleCcEvRejectInd(void)
{
  uint8 bConIndex = SW_GET_CC_EI_IID(ProtocolMapMailPtr->Header.ei)-1;

  if (bConIndex >= MAX_PROTOCOL_MAP_CONNECTIONS) {
    DEB_ERR ("ProtocolMapHandleCcEvRejectInd, ill conn index %u (%u)",
        bConIndex, ProtocolMapMailPtr->Header.ei);
  } else {
    if(ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].State != PROTOCOLMAP_BASECTRL_STATE_NULL)
    {
      FpSwRejectReq(ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].ei,SW_RR_USER_OUT_RANGE);
      ProtocolMapBaseCtrlIntfCleanCcData(bConIndex,0);
    }
    if(ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[1].State != PROTOCOLMAP_BASECTRL_STATE_NULL)
    {
      FpSwRejectReq(ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[1].ei,SW_RR_USER_OUT_RANGE);
      ProtocolMapBaseCtrlIntfCleanCcData(bConIndex,1);
    }
    ProtocolMapProtocolIntfCleanCcData(&ProtocolMapConnection[bConIndex].ProtocolIntfCcData);
  }
}

void ProtocolMapHandleDelayedSetup(void)
{
  uint8 bConIndex;
  for(bConIndex=0; bConIndex<MAX_PROTOCOL_MAP_CONNECTIONS; bConIndex++)
  {
    if (ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].State == PROTOCOLMAP_BASECTRL_STATE_SETUP_DELAYED)
    {
      uint8             Ccei = bConIndex +1;
      uint8             bIwuLength     = 0;
      uint8             bMultikeypadLength = 0;
      uint8*            bIwuPtr        = NULL;
      uint8*            bMultikeypadPtr = NULL;
      FpSwClipDataType* RawClipDataPtr = NULL;

      bIwuLength = ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].DelayedIwuLength;
      bMultikeypadLength = ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].DelayedMultikeypadLength;
      bIwuPtr = ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].DelayedIwuPtr;
      bMultikeypadPtr = bIwuPtr +  bIwuLength;
      // calling party nr and name
      if (ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].DelayedClipLength) {
        RawClipDataPtr = (FpSwClipDataType*)(bMultikeypadPtr + bMultikeypadLength);
      }

      ProtocolMapSendFP_MNCC_SETUP_REQ(Ccei,
                                       ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].CallType,
                                       ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].Signal,
                                       RawClipDataPtr,
                                       bIwuLength, bMultikeypadLength, bIwuPtr, bMultikeypadPtr,
#if defined(CATIQ)
                                      ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.codecListInSend,
                                      ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.basicService,
                                      0xFF, 0xFF, 0xFF, 0xFF /* send no call info IE*/
#endif
                                       );
      ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.codecFlags |= PROTOCOLMAP_BASECTRL_CODEC_FLAG_CODEC_LIST_SENDED;

      if(ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].DelayedIwuPtr)
      {
        Free(ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].DelayedIwuPtr);
        ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].DelayedIwuPtr = NULL;
      }
      ProtocolMapConnection[bConIndex].ProtocolIntfCcData.State = PROTOCOLMAP_PROTOCOL_STATE_CALL_INITIATED;

      PM_SET_BASECTRL_STATE(bConIndex,0,PROTOCOLMAP_BASECTRL_STATE_CALL_PRESENT);
      /* damit wueder das CC_ALERTING vom Handgerate weggefiltert */
      /*--- PM_SET_BASECTRL_STATE(bConIndex,0,PROTOCOLMAP_BASECTRL_STATE_ALERTING); ---*/
    }
  }
}

#if defined(CATIQ)
void ProtocolMapHandleCcEvServiceInd( ProtocolMapMailType *mailPtr)
{
    SwCcEIType   Ccei                           = ProtocolMapMailPtr->CcMail.bLocalNo;
    SwCallEIType ei                             = CCEI2EI( Ccei);
    uint8        bConIndex                      = Ccei - 1;
    uint8        *ieServiceChangeInfoContentPtr = 0;
    uint16       ieServiceChangeInfoContentLength;

    UNUSED_PARAM(ei);
    if ( ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].State)
    {
        DEB_INFO( "ProtocolMapTask, FP_MNCC_SERVICE_IND Ccei:%d this ei:%d codecChangeState:%d\n", Ccei, ei, ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.codecChangeState);
        switch ( ProtocolMapMailPtr->Primitive)
        {
            case FP_MNCC_SERVICE_CHANGE :
                if ( ( ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.codecChangeState == PROTOCOLMAP_BASECTRL_CODEC_CHANGE_STATE_NULL)
                  && ( ProtocolMapCcEvaluateRequestCodecListInfoElement( mailPtr->CcMail.bData,
                                                                         mailPtr->CcMail.bPacketLength,
                                                                         ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.codecListGlobalCapabilities,
                                                                         0,
                                                                         &ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.codecChangeListRequested) <= 2)
                  && ( IE_GetInfoElementByElementType( IE_SERVICE_CHANGE_INFO,
                                                       mailPtr->CcMail.bData,
                                                       mailPtr->CcMail.bPacketLength,
                                                       0, 0,
                                                       &ieServiceChangeInfoContentPtr,
                                                       &ieServiceChangeInfoContentLength,
                                                       0) == IE_SCAN_OK)
                  && ieServiceChangeInfoContentPtr
                  && ( ieServiceChangeInfoContentLength >= ( sizeof( IeServiceChangeInfoType) - 2))
                  && ( ( ieServiceChangeInfoContentPtr[0] & IE_SERVICE_CHANGE_INFO_CHANGE_MASK) == IE_SERVICE_CHANGE_INFO_AUDIO_CODEC_CHANGE)) 
                {
                    ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.codecChangeState = PROTOCOLMAP_BASECTRL_CODEC_CHANGE_STATE_IN_AWAIT_APPLICATION_RESPONSE;
                    ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.codecChangeModeMasterSlave = ieServiceChangeInfoContentPtr[0] & IE_SERVICE_CHANGE_INFO_MASTER_SLAVE_MASK;
                    StartTimer( ( uint8)( PROTOCOLMAP_CODEC_CHANGE_TIMER_01_0 + bConIndex), PROTOCOLMAP_CODEC_CHANGE_01_TIMER_VALUE);
                    ProtocolMapCodecChangeInd( Ccei,
                                               CODEC_CHANGE_OPERATION_REQUEST,
                                               CODEC_CHANGE_ERROR_CODE_OK,
                                               ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.codecInUse,
                                               ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.codecChangeListRequested);
                }
                else
                     FpSendMnccMessageUniversalResponse( Ccei, 
                                                         FP_MNCC_SERVICE_REJECT,
                                                         0,    // no Progress-IE
                                                         0xFF, // no Signal-IE
                                                         0, 0, // no IWU-IE
                                                         0,   // no codec
                                                         0xFF, 0xFF, 0xFF, 0xFF /* send no call info IE*/);
                break;
            case FP_MNCC_SERVICE_ACCEPT :
                if ( ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.codecChangeState == PROTOCOLMAP_BASECTRL_CODEC_CHANGE_STATE_OUT_SERVICE_CHANGE_SENDED)
                {
                    DEB_INFO( "FP_MNCC_SERVICE_ACCEPT bConIndex:%d\n", bConIndex);
                    ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.codecChangeState = PROTOCOLMAP_BASECTRL_CODEC_CHANGE_STATE_OUT_AWAIT_MAC_LAYER_INDICATION_AND_IWU_INFO;
                    
                    ProtocolMapMuteModePreProcessing( Ccei);
                    ProtocolMapMACLayerSlotReq( Ccei);
                }
                break;
            case FP_MNCC_SERVICE_REJECT :
                if ( ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.codecChangeState == PROTOCOLMAP_BASECTRL_CODEC_CHANGE_STATE_OUT_SERVICE_CHANGE_SENDED)
                {
                    uint8  *ieReleaseReasonContentPtr;
                    uint16 ieReleaseReasonContentLength;

                    DEB_INFO( "FP_MNCC_SERVICE_REJECT\n");
                    if ( ( IE_GetInfoElementByElementType( IE_REL_REASON,
                                                           mailPtr->CcMail.bData,
                                                           mailPtr->CcMail.bPacketLength,
                                                           0, 0,
                                                           &ieReleaseReasonContentPtr,
                                                           &ieReleaseReasonContentLength, 
                                                           0) == IE_SCAN_OK)
                      && ieReleaseReasonContentPtr
                      && ( ieReleaseReasonContentLength >= 1)
                      && ( ieReleaseReasonContentPtr[0] == RR_TIMER_EXPIRY))
                        ProtocolMapCodecChangePostProcessing( Ccei, PROTOCOLMAP_BASECTRL_CODEC_CHANGE_POSTPROCESSING_ERROR_SERVICE_CHANGE_TIMEOUT);
                    else
                        ProtocolMapCodecChangePostProcessing( Ccei, PROTOCOLMAP_BASECTRL_CODEC_CHANGE_POSTPROCESSING_ERROR_SERVICE_REJECT);
                }
                break;
        }
    }
    else
    { 
        DEB_INFO( "ProtocolMapTask, FP_MNCC_SERVICE_IND, invalid state\n");
        FpSendReleaseReject( Ccei, FP_MNCC_RELEASE_REQ, RR_UNEXPECTED_MESSAGE);
        ProtocolMapProtocolIntfCleanCcData( &ProtocolMapConnection[bConIndex].ProtocolIntfCcData);
    }
}

void ProtocolMapHandleCCFMacConnectAudioAdpcmInd( ProtocolMapMailType *mailPtr)
{
    SwCcEIType   Ccei      = FpCcMapLinkNoToUpperStack( mailPtr->ccfMacConnectAudioCfm.bLocalNo);
    uint8        bConIndex = Ccei - 1;

    DEB_TRC ("[%u(%u)]ProtocolMapHandleCCFMacConnectAudioAdpcmInd, 0x%x bConIndex:%d state:%d\n",
        Ccei, mailPtr->ccfMacConnectAudioCfm.bLocalNo,
        mailPtr->ccfMacConnectAudioCfm.audioType,
        bConIndex,
        ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.codecChangeState);  /* testing!!! */

    if(bConIndex >= MAX_PROTOCOL_MAP_CONNECTIONS)
    {
        DEB_ERR("Wrong Ccei %d\n", Ccei);
        return;
    }
    if ( ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.codecChangeState == PROTOCOLMAP_BASECTRL_CODEC_CHANGE_STATE_OUT_AWAIT_MAC_LAYER_INDICATION_AND_IWU_INFO)
    {
        DEB_INFO( "FP_CONNECT_AUDIO_ADPCM_IND bLocalNo: %d, AudioType: %02X\n", mailPtr->ccfMacConnectAudioCfm.bLocalNo, mailPtr->ccfMacConnectAudioCfm.audioType);
        // bandwidth confirmed as requested, or fallback ?
        if ( ( ( GET_CODEC( 0, ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.codecChangeListRequested) == CODEC_ID_AVM_722)
            && ( mailPtr->ccfMacConnectAudioCfm.audioType & SW_AUDIOTYPE_ENABLE_WIDEBAND))
          || ( ( GET_CODEC( 0, ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.codecChangeListRequested) != CODEC_ID_AVM_722)
            && !( mailPtr->ccfMacConnectAudioCfm.audioType & SW_AUDIOTYPE_ENABLE_WIDEBAND)))
            ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.codecListInSend = ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.codecChangeListRequested;
        else
            ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.codecListInSend = ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.codecInUse;
        FpSendMnccMessageIWUInfoRequest( Ccei, ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.codecListInSend);
        // is allready stored ...ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.codecChangeAudioTypeIndicated = mailPtr->ccfMacConnectAudioCfm.audioType;
        ProtocolMapCodecChangePostProcessing( Ccei, PROTOCOLMAP_BASECTRL_CODEC_CHANGE_POSTPROCESSING_ERROR_OK);
/*
        if (Ccei == 1) {
          SendMailP2 (FP_CCF_TASK, FP_MAC_DIP_DEBUG_CMD, 8, Ccei); // testing!!!
        }
*/    
    /*--- } else { ---*/    /* HACK, HACK, HACK */
        /*--- unmute again via dect_manager ---*/
        /*--- ProtocolMapMuteModePreProcessing (Ccei); ---*/
    }
}

void ProtocolMapHandleCcEvIWUInfoInd( ProtocolMapMailType *mailPtr)
{
    SwCcEIType   Ccei      = mailPtr->CcMail.bLocalNo;
    SwCallEIType ei        = CCEI2EI( Ccei);
    uint8        bConIndex = Ccei - 1;
    uint8        *ieCodecListPtr;
    uint16       ieCodecListLength, Emc;
    uint8        *InfoPtr;
    uint8        nInfoLen;
    FpSwMailPtrType pMail;

    // Iwu to iwu and Esc to Prop
    nInfoLen = ProtocolMapInfoSeek_GetPropData(mailPtr->CcMail.bData,
        mailPtr->CcMail.bPacketLength, &InfoPtr, &Emc);
    if (nInfoLen &&
        (ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].State != PROTOCOLMAP_BASECTRL_STATE_CALL_INITIATED) &&
        (pMail = (FpSwMailPtrType)AllocateMailPacket(BASECTRL_TASK, sizeof(FpSwIwuToIwuReqType) - 1 + nInfoLen))) {
      pMail->FpSwIwuToIwuReq.Primitive = FP_SW_IWU_INFO_req;
      pMail->FpSwIwuToIwuReq.ei = ei;
      pMail->FpSwIwuToIwuReq.Length = nInfoLen;
      pMail->FpSwIwuToIwuReq.Emc = Emc;
      memcpy ((void *) pMail->FpSwIwuToIwuReq.IwuData, InfoPtr, nInfoLen);
      DeliverMail ((uint8*)pMail);
    }
            
    switch ( ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.codecChangeState)
    {
        case PROTOCOLMAP_BASECTRL_CODEC_CHANGE_STATE_OUT_AWAIT_MAC_LAYER_INDICATION_AND_IWU_INFO :
        case PROTOCOLMAP_BASECTRL_CODEC_CHANGE_STATE_OUT_AWAIT_MAC_LAYER_INDICATION_OR_IWU_INFO_ON_THE_FIRST_STEP :
            DEB_INFO( "ProtocolMapTask, FP_MNCC_IWU_INFO Ccei:%d this ei:%d codecChangeState:%d\n", Ccei, ei, ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.codecChangeState);
      
            if ( ( IE_GetInfoElementByElementType( IE_CODEC_LIST,
                                                   mailPtr->CcMail.bData,
                                                   mailPtr->CcMail.bPacketLength,
                                                   &ieCodecListPtr,
                                                   &ieCodecListLength,
                                                   0, 0, 0) == IE_SCAN_OK)
              && ieCodecListPtr) 
                ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.codecChangeListReceivedInIWUInfo = codec_list_ie_to_byte( ( IeCodecListType *)ieCodecListPtr);
            ProtocolMapCodecChangePostProcessing( Ccei, PROTOCOLMAP_BASECTRL_CODEC_CHANGE_POSTPROCESSING_ERROR_OK);
            break;
    }
}
#endif

void ProtocolMapHandleEvFacilityInd (ProtocolMapMailType *mailPtr)
{
  uint8* InfoPtr;
  uint8 nInfoLen;
  uint16 Emc;

  DEB_INFO ("ProtocolMapHandleEvFacilityInd, FP_MNCC_FACILITY_IND %d\n", 
      mailPtr->CcMail.bLocalNo);
  nInfoLen = ProtocolMapInfoSeek_GetPropData(ProtocolMapMailPtr->CcMail.bData,
      ProtocolMapMailPtr->CcMail.bPacketLength, &InfoPtr, &Emc);
  if (nInfoLen) {
    FpSwMailPtrType pMail;

    pMail = (FpSwMailPtrType) AllocateMailPacket (UI_TASK,
      sizeof (FpSwFacilityIndType) - 1 + nInfoLen);
    pMail->FacilityInd.Primitive = FP_SW_FACILITY_ind;
    pMail->FacilityInd.HandsetNo = mailPtr->CcMail.bLocalNo;
    pMail->FacilityInd.Length = nInfoLen;
    pMail->FacilityInd.Emc = Emc;
    memcpy((void *) pMail->FacilityInd.Data, InfoPtr, nInfoLen);
    DeliverMail((uint8*)pMail);
  }
}

/****************************************************************************
*  FUNCTION: ProtocolMapTaskInit
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION:
****************************************************************************/
void ProtocolMapTaskInit(void)
{
  uint8 i, j;
  char *oem;

  for (j = 0; j < MAX_PROTOCOL_MAP_CONNECTIONS; j++)
  {
    MacConnectStatus[j] = SW_AUDIOTYPE_NONE;
    ProtocolMapProtocolIntfCleanCcData(&ProtocolMapConnection[j].ProtocolIntfCcData);

    for (i = 0;i < MAX_BASECTRL_INTF_CC;i++)
    {
      // set DelayedIwuLength to zero at initialisation to prevent freeing wrong pointer "DelayedIwuPtr"
      ProtocolMapConnection[j].BaseCtrlIntfCcData[i].DelayedIwuPtr = NULL;
      ProtocolMapBaseCtrlIntfCleanCcData(j,i);
    }
  }

#if defined(RCRC_FROM_RAM) || defined(RCRC_IN_DSP)
   DECT_RcrcInit();
#endif

    // in case of "tcom" oder "congstar" DON'T start trace, because 127.0.0.1 is NOT avauilable in this moment
    if ( !( oem = prom_getenv( "firmware_version"))
      || ( strncmp( oem, "tcom", sizeof( "tcom") - 1) 
        && strncmp( oem, "congstar", sizeof( "congstar") - 1))) 
        PROTRACE_Init();
}

/****************************************************************************
*  FUNCTION: ProtocolMapTask
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION:
****************************************************************************/
void ProtocolMapTask( uint8 *MailPtr, uint16 mailLength)
{
  uint16 tmpLength;
  TaskIdentifier tmpOrgTask, tmpDestTask;
  os_GetMailInfo((MailType*) MailPtr, &tmpLength, &tmpOrgTask, &tmpDestTask );

  switch (ProtocolMapMailPtr->Primitive)
  {
  case TIMEOUT:
    switch (ProtocolMapMailPtr->Timeout.TimerInstance)
    {
      case BASEAPP_TIMER:
        ProtocolMapHandleDelayedSetup();
        break;
    }
    break;

//*****************************************************************
//*************** from Protocol (lower Layer) *********************
//*****************************************************************


  case FP_MNMM_ACCESS_RIGHTS_IND:
    ProtocolMapCcEvMmAccessRightsInd (
        ProtocolMapMailPtr->FpMnmmAccessRightsInd.bIwuDataArr,
        (uint16)ProtocolMapMailPtr->FpMnmmAccessRightsInd.bIwuLength,
        ProtocolMapMailPtr->FpMnmmAccessRightsInd.bLocalNo);
#ifdef undef
    /* currently not used */
    SendMailP2 (UI_TASK, FP_SW_ACCESS_RIGHTS_ind,
      ProtocolMapMailPtr->FpMnmmAccessRightsInd.bLocalNo,
      ProtocolMapMailPtr->FpMnmmAccessRightsInd.codec_list_capabilities);
#endif
    break;

#ifdef PROTOCOL_ESCAPE_TO_PROPRIETARY_IN_LOCATE_REQUEST
  case FP_MNCC_PROPRIETARY_IND:
     // This message comes when the extension unit makes a location.
     #ifdef PCCOMPILE
        printf("->FP_MNCC_PROPRIETARY_IND %04X, length %d\n", *((uint16*) &((recFpProprietaryIndType*) MailPtr)->bEmcHighByte), ((recFpProprietaryIndType*) MailPtr)->bLength);
     #endif

    {
      uint16 EmcCode;
      recFpProprietaryIndType* TmpMailPtr;
      TmpMailPtr = (recFpProprietaryIndType*)ProtocolMapMailPtr;
      EmcCode =  (uint16)(TmpMailPtr->bEmcHighByte<<8) +  TmpMailPtr->bEmcLowByte;
      if(EmcCode == FIXED_EMC)
      /* { */
        FpSwProprietaryIndType *NewMailPtr = (FpSwProprietaryIndType*)AllocateMailPacket(BASECTRL_TASK,
          (uint8)(sizeof(FpSwProprietaryIndType) - 1 + ((recFpProprietaryIndType*)ProtocolMapMailPtr)->bLength));

        NewMailPtr->bLength = ((recFpProprietaryIndType*)ProtocolMapMailPtr)->bLength;
        NewMailPtr->bLocalNo = ((recFpProprietaryIndType*)ProtocolMapMailPtr)->bLocalNo;
        NewMailPtr->PrimitiveIdentifier = FP_SW_PROPRIETARY_ind;
        memcpy(NewMailPtr->bData, ((recFpProprietaryIndType*)ProtocolMapMailPtr)->bData, NewMailPtr->bLength);

        DeliverMail((MailType*)NewMailPtr);
      }
    }
    break;
#endif

  case FP_MNCC_SETUP_IND:
    ProtocolMapHandleCcEvSetupInd( ( FpMnccGeneralDataType *)MailPtr);
    break;

  case FP_MNCC_CONNECT_IND:
#ifdef CATIQ
    ProtocolMapHandleCcEvConnectInd( ( FpMnccGeneralDataType *)MailPtr);
#endif
#ifndef CATIQ
    {
      SwCcEIType Ccei = ProtocolMapMailPtr->CcMail.bLocalNo;
      SwCallEIType ei = CCEI2EI(Ccei);
      uint8 bConIndex = Ccei - 1;

      if (ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].State)
      {
        PM_SET_BASECTRL_STATE(bConIndex,0,PROTOCOLMAP_BASECTRL_STATE_ACTIVE);


        ProtocolMapMailPtr->Header.ei = ei;
        ProtocolMapRouteMail(BASECTRL_TASK, FP_SW_CONNECT_req, tmpLength);
        if(ProtocolMapConnection[bConIndex].ProtocolIntfCcData.State)
          ProtocolMapConnection[bConIndex].ProtocolIntfCcData.State = PROTOCOLMAP_PROTOCOL_STATE_CONNECTING;
      }
      else
      {
        FpSendReleaseReject(Ccei,FP_MNCC_RELEASE_REQ,RR_NORMAL);
      }
    }
#endif
    break;

  case FP_MNCC_ALERT_IND:
#ifdef CATIQ
    ProtocolMapHandleCcEvAlertInd( ( FpMnccGeneralDataType *)MailPtr);
#endif
#ifndef CATIQ
    {
      SwCcEIType Ccei = ProtocolMapMailPtr->CcMail.bLocalNo;
      SwCallEIType ei = CCEI2EI(Ccei);
      uint8 bConIndex = Ccei - 1;

      if (ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].State &&
          ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].State != PROTOCOLMAP_BASECTRL_STATE_ALERTING)
      {
        DEB_INFO ("ProtocolMapTask, FP_MNCC_ALERT_IND\n");
        ProtocolMapMailPtr->Header.ei = ei;
        ProtocolMapRouteMail(BASECTRL_TASK, FP_SW_ALERT_req, tmpLength);
      }
      if(ProtocolMapConnection[bConIndex].ProtocolIntfCcData.State == PROTOCOLMAP_PROTOCOL_STATE_CALL_INITIATED)
      {
        ProtocolMapConnection[bConIndex].ProtocolIntfCcData.State = PROTOCOLMAP_PROTOCOL_STATE_ALERTING;

        if (ProtocolMapConnection[bConIndex].ProtocolIntfCcData.QueuedOtherParty != SW_CALLER_ID_MAX)
        {
          ProtocolMapConnection[bConIndex].ProtocolIntfCcData.QueuedOtherParty = SW_CALLER_ID_MAX;
        }

      }
      else
      if(!ProtocolMapConnection[bConIndex].ProtocolIntfCcData.State)
      {
        FpSendReleaseReject(ProtocolMapMailPtr->CcMail.bLocalNo,FP_MNCC_REJECT_REQ,SW_RR_USER_UNKNOWN);
        ProtocolMapProtocolIntfCleanCcData(&ProtocolMapConnection[bConIndex].ProtocolIntfCcData);
      }

    }
#endif
    break;

  case FP_MNCC_INFO_IND:
    ProtocolMapHandleCcEvInfoInd(MailPtr);
    break;

  case FP_MNCC_RELEASE_IND:
    ProtocolMapHandleCcEvReleaseInd(tmpLength);
    break;

  case FP_MNCC_RELEASE_CFM:
    ProtocolMapHandleCcEvReleaseCfm();
    break;

  case FP_MNCC_REJECT_IND:
    ProtocolMapHandleCcEvRejectInd();
    break;

#if defined(CATIQ)
    case FP_MNCC_SERVICE_CHANGE :
    case FP_MNCC_SERVICE_ACCEPT :
    case FP_MNCC_SERVICE_REJECT :
        ProtocolMapHandleCcEvServiceInd( ( ProtocolMapMailType *)MailPtr);
        break;
    case FP_MNCC_IWU_INFO_IND:
        ProtocolMapHandleCcEvIWUInfoInd( ( ProtocolMapMailType *)MailPtr);
        break;
#endif

    case FP_MNCC_FACILITY_IND:
        ProtocolMapHandleEvFacilityInd ((ProtocolMapMailType *)MailPtr);
        break;

//*****************************************************************
//*****************   from BASECTRL (Upper Layer)  ****************
//*****************************************************************

  case FP_SW_SETUP_ind:
    ProtocolMapHandleSwSetupInd( MailPtr);
    break;

  case FP_SW_SETUP_ACK_ind:
    ProtocolMapHandleSwSetupAckInd( ( FpSwSetupAckType *)ProtocolMapMailPtr);
    break;

  case FP_SW_CALL_PROC_ind:
    ProtocolMapHandleSwCallProcInd( ( FpSwCallProcType *)ProtocolMapMailPtr);
    break;

  case FP_SW_ALERT_ind:
    ProtocolMapHandleSwAlertInd( ( FpSwAlertType *)ProtocolMapMailPtr);
    break;

  case FP_SW_CONNECT_ind:
    ProtocolMapHandleSwConnectInd( ( FpSwConnectType *)ProtocolMapMailPtr);
    break;

  case FP_SW_CONNECT_cfm:
    /*--- ProtocolMapHandleSwConnectCfm( ( FpSwConnectType *)ProtocolMapMailPtr); ---*/
    break;

  case FP_SW_REJECT_ind:
    ProtocolMapHandleSwRejectInd();
    break;

  case FP_SW_RELEASE_ind:
    ProtocolMapHandleSwReleaseInd();
    break;

  case FP_SW_RELEASE_cfm:
    ProtocolMapHandleSwReleaseCfm();
    break;

  case FP_SW_MULTIDISPLAY_ind:
    ProtocolMapHandleSwMultiDisplayInd(ProtocolMapMailPtr->Header.ei);
    break;

  case FP_SW_CC_CALL_INFO_ind:
    ProtocolMapHandleSwCallInfoInd();
    break;

  case FP_SW_SIGNAL_USER_ind:
    {
      SwCallEIType   ei            = ProtocolMapMailPtr->SignalInd.ei;
      SwSignalType   Signal        = ProtocolMapMailPtr->SignalInd.CallSignal;
      SwCcEIType Ccei;

      Ccei=EI2CCEI(ei);

      // state-check not necessary - done by bsswcon.c
      FpSendMnccSignal(Ccei,Signal);
    }
    break;

  case FP_SW_CC_INFO_ind:
    {
      SwCcEIType Ccei = EI2CCEI (ProtocolMapMailPtr->Header.ei);

      FpSendMnccMessageWithIwu (Ccei, FP_MNCC_INFO_REQ,
        ProtocolMapMailPtr->IwuToIwuInd.Length,
        ProtocolMapMailPtr->IwuToIwuInd.IwuData);
    }
    break;

  case FP_SW_IWU_INFO_ind:
    {
      SwCcEIType Ccei = EI2CCEI (ProtocolMapMailPtr->Header.ei);

      FpSendMnccMessageWithIwu (Ccei, FP_MNCC_IWU_INFO_REQ,
        ProtocolMapMailPtr->IwuToIwuInd.Length,
        ProtocolMapMailPtr->IwuToIwuInd.IwuData);
    }
    break;

  case FP_SW_FACILITY_ind:
    {
      SwCcEIType Ccei = ProtocolMapMailPtr->Header.ei; /* is PpNr */

      FpSendMnccMessageWithIwu (Ccei, FP_MNCC_FACILITY_REQ,
        ProtocolMapMailPtr->IwuToIwuInd.Length,
        ProtocolMapMailPtr->IwuToIwuInd.IwuData);
    }
    break;


  case FP_SW_UNITDATA_ind:
    ProtocolMapRouteMail(FP_CCF_TASK, FP_MNCL_UNITDATA_REQ, tmpLength);
    break;

#ifdef PROTOCOL_AVM_EXT
    case FP_SW_SET_PCM_SLOT_ind :
        {
            uint8  pcmSlotNumber;
            uint8  codecToSetupBandwidthFor;
            uint16 pcmSlotMask = 0;
            uint8  extendedPcmServiceType = 0;

            DEB_INFO( "Protocolmap->FP_SW_SET_PCM_SLOT_ind: MailLength:%d ExpectedLength:%d b:%*B\n", 
                      mailLength, 
                      sizeof( FpSwSetPcmSlotType) + sizeof( ApiFpCodecListSubType) + sizeof( ApiFpExtendedPcmSlotMaskSubType) + sizeof( ApiFpExtendedPcmSlotMaskSubType),
                      mailLength, MailPtr);
                
            pcmSlotNumber = ProtocolMapMailPtr->SetPcmSlot.bPcmSlot;

            if ( ( mailLength >= ( sizeof( FpSwSetPcmSlotType) + sizeof( ApiFpCodecListSubType)))
              && ( ( ( ApiFpCodecListSubType *)( ( ( ( uint8 *)MailPtr)) + sizeof( FpSwSetPcmSlotType)))->length >= ( sizeof( ApiFpCodecListSubType) - 1)))
                codecToSetupBandwidthFor = ( ( ApiFpCodecListSubType *)( ( ( ( uint8 *)MailPtr)) + sizeof( ApiFpSetPcmSlotType)))->codec_list; 
            else
                codecToSetupBandwidthFor = 0;
            
            if ( mailLength >= ( sizeof( ApiFpSetPcmSlotType) + sizeof( ApiFpCodecListSubType) + sizeof( ApiFpExtendedPcmSlotMaskSubType)))
                pcmSlotMask = ( ( ApiFpExtendedPcmSlotMaskSubType *)( ( ( ( uint8 *)MailPtr)) + sizeof( ApiFpSetPcmSlotType) + sizeof( ApiFpCodecListSubType)))->extendedPcmSlotMask; 

            if ( mailLength >= ( sizeof( ApiFpSetPcmSlotType) + sizeof( ApiFpCodecListSubType) + sizeof( ApiFpExtendedPcmSlotMaskSubType) + sizeof( ApiFpExtendedPcmServiceType)))
                extendedPcmServiceType = ( ( ApiFpExtendedPcmServiceType *)( ( ( ( uint8 *)MailPtr)) + sizeof( ApiFpSetPcmSlotType) + sizeof( ApiFpCodecListSubType) + sizeof( ApiFpExtendedPcmSlotMaskSubType)))->extendedPcmServiceType; 

/*T*/            
// pcmSlotMask = 0x0006;
// pcmSlotNumber |= 0x0F;
/*T*/            
            
            TRC_CATIQ( "API_FP_SET_PCM_SLOT: codec_list:0x%02x, pcmSlotMask:0x%04x, pcmSlotNumber:0x%02x, t:%u\n", 
                       codecToSetupBandwidthFor, 
                       pcmSlotMask, 
                       pcmSlotNumber,
                       extendedPcmServiceType);

            ProtocolMapSetPcmSlot( ProtocolMapMailPtr->SetPcmSlot.ei,
                                   pcmSlotNumber,
                                   codecToSetupBandwidthFor,
                                   pcmSlotMask,
                                   extendedPcmServiceType);
        }
        break;
#endif

#ifdef CATIQ
    case API_FP_CODEC_CHANGE_REQ :
        {
            SwCcEIType Ccei;
            uint8      bBsIndex;
            uint8      newCodecList = 0;
            uint16     returnCode;

            DEB_INFO ("ProtocolMapTask, API_FP_CODEC_CHANGE_REQ, ei: %d\n", ( ( ApiFpCodecChangeReqType *)ProtocolMapMailPtr)->bConnectionEI);
            if ( ( mailLength >= ( sizeof( ApiFpCodecChangeReqType) + sizeof( ApiFpCodecListSubType)))
              && ( ( ( ApiFpCodecListSubType *)( ( ( ( uint8 *)MailPtr)) + sizeof( ApiFpCodecChangeReqType)))->length >= ( sizeof( ApiFpCodecListSubType) - 1)))
            {
                newCodecList = ( ( ApiFpCodecListSubType *)( ( ( ( uint8 *)MailPtr)) + sizeof( ApiFpCodecChangeReqType)))->codec_list; 
                DEB_INFO ("ProtocolMapTask, API_FP_CODEC_CHANGE_REQ, newCodecList: %02X\n", newCodecList);

                Ccei = EI2CCEIandBaseIndex(((ApiFpCodecChangeReqType *)ProtocolMapMailPtr)->bConnectionEI, &bBsIndex);
                returnCode = ProtocolMapCodecChangeRequest (Ccei, bBsIndex, newCodecList, 
                    PROTOCOLMAP_BASECTRL_CODEC_CHANGE_POSTPROCESSING_NONE);
                DEB_INFO ("ProtocolMapTask, API_FP_CODEC_CHANGE_REQ, return %u\n", returnCode);
                /* Immer eine Antwort an den Aufrufer zuruecksenden */
                if (returnCode == PROTOCOLMAP_CODEC_CHANGE_REQUEST_NOT_REQUIRED) {
                    ProtocolMapCodecChangeInd (Ccei, CODEC_CHANGE_OPERATION_RESULT,
                        CODEC_CHANGE_ERROR_CODE_OK,
                        /* old codec list */
                        ProtocolMapConnection[SW_GET_CC_EI_IID(Ccei)-1].BaseCtrlIntfCcData[0].codecControl.codecInUse,
                        /* new codec list */
                        newCodecList);
                }
            }
        }
        break;

    case API_FP_MUTE_MODE_REQ :
        {
            SwCcEIType Ccei;
            uint8      bBsIndex;
            uint8      bConIndex;

            if ( mailLength >= ( sizeof( ApiFpMuteModeReqType)))
            {
                Ccei      = EI2CCEIandBaseIndex( ( ( ApiFpMuteModeReqType *)ProtocolMapMailPtr)->bConnectionEI, &bBsIndex);
                bConIndex = Ccei - 1;

                switch ( ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].codecControl.codecChangeState)
                {
                    case PROTOCOLMAP_BASECTRL_CODEC_CHANGE_STATE_OUT_SERVICE_CHANGE_SENDED :
                    case PROTOCOLMAP_BASECTRL_CODEC_CHANGE_STATE_OUT_AWAIT_MAC_LAYER_INDICATION_AND_IWU_INFO :
                    case PROTOCOLMAP_BASECTRL_CODEC_CHANGE_STATE_OUT_SERVICE_CHANGE_RECEIVED :
                    case PROTOCOLMAP_BASECTRL_CODEC_CHANGE_STATE_IN_AWAIT_APPLICATION_RESPONSE :
                        ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].muteControl.muteModeRequested = ( ( ApiFpMuteModeReqType *)ProtocolMapMailPtr)->muteMode;
                        ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].muteControl.muteModeState = PROTOCOLMAP_BASECTRL_CODEC_MUTE_MODE_STATE_REQUESTED;

                        DEB_INFO ("[%u]ProtocolMapTask, API_FP_MUTE_MODE_REQ, state %u, save mode: 0x%x\n", 
                            ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].codecControl.codecChangeState,
                            bConIndex,
                            ((ApiFpMuteModeReqType *)ProtocolMapMailPtr)->muteMode);
                        break;
                    default :
                        DEB_TRC("[%u]ProtocolMapTask, API_FP_MUTE_MODE_REQ, send FP_MAC_MUTE_MODE 0x%x\n", 
                            FpCcMapLinkNoToLowerStack (Ccei),
                            ((ApiFpMuteModeReqType *)ProtocolMapMailPtr)->muteMode);
                        SendMailP2 (FP_CCF_TASK, FP_MAC_MUTE_MODE,
                            FpCcMapLinkNoToLowerStack (Ccei),
                            ((ApiFpMuteModeReqType *)ProtocolMapMailPtr)->muteMode);
                        ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].muteControl.muteModeInitiated = ( ( ApiFpMuteModeReqType *)ProtocolMapMailPtr)->muteMode;
                        ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[bBsIndex].muteControl.muteModeState = PROTOCOLMAP_BASECTRL_CODEC_MUTE_MODE_STATE_INITIATED;
                        break;
                }
            } else {
              DEB_ERR ("ProtocolMapTask, API_FP_MUTE_MODE_REQ, ill msg len\n");
            }
        }
        break;

    case FP_SW_SERVICE_CHANGE_ind:
        break;
#endif

    case FP_MAC_CONNECT_AUDIO_ADPCM_IND :
        {
            SwCcEIType Ccei      = FpCcMapLinkNoToUpperStack( ( ( ProtocolMapMailType *)MailPtr)->ccfMacConnectAudioCfm.bLocalNo);
            uint8      bConIndex = Ccei - 1;
        
            if (bConIndex >= MAX_PROTOCOL_MAP_CONNECTIONS) {
              DEB_WARN ("ProtocolMapTask, FP_MAC_CONNECT_AUDIO_ADPCM_IND, ill bConIndex %u (%u, %u)",
                  bConIndex,
                  ((ProtocolMapMailType *)MailPtr)->ccfMacConnectAudioCfm.bLocalNo, Ccei);
            } else {
              // store indicated and clear requested audio type
              ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.codecChangeAudioTypeIndicated = ( ( ProtocolMapMailType *)MailPtr)->ccfMacConnectAudioCfm.audioType;
              ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.codecChangeAudioTypeRequested = 0;

              DEB_INFO( "FP_MAC_CONNECT_AUDIO_ADPCM_IND %d, %x\n", bConIndex, ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.codecChangeAudioTypeIndicated);

              if ( mailLength >=6)
              {
                  switch ( ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.codecChangeState)
                  {
                      case PROTOCOLMAP_BASECTRL_CODEC_CHANGE_STATE_OUT_AWAIT_MAC_LAYER_INDICATION_OR_IWU_INFO_ON_THE_FIRST_STEP :
                          StopTimer( ( uint8)( PROTOCOLMAP_CODEC_CHANGE_TIMER_01_0 + bConIndex));
                          ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.codecChangeState = PROTOCOLMAP_BASECTRL_CODEC_CHANGE_STATE_NULL;
                          break;
                  }
                  
                  ProtocolMapPcmSlotInd( Ccei, 
                                         ( ( ProtocolMapMailType *)MailPtr)->ccfMacConnectAudioCfm.audioType & 0x03, 
                                         ProtocolMapConnection[bConIndex].BaseCtrlIntfCcData[0].codecControl.codecInUse,
                                         ( ( ProtocolMapMailType *)MailPtr)->ccfMacConnectAudioCfm.pcmSlotMask); 
              } else {
                  ProtocolMapHandleCCFMacConnectAudioAdpcmInd( ( ( ProtocolMapMailType *)MailPtr));
              }
            }
        }
        break;

    case TIMEOUT_PROTOCOLMAP_CODEC_CHANGE_01 :
        DEB_ERR( "ProtocolMapTask, TIMEOUT_PROTOCOLMAP_CODEC_CHANGE_01, instance: %d codecChangeState:%d\n", 
                 ProtocolMapMailPtr->Timeout.TimerInstance,
                 ProtocolMapConnection[ProtocolMapMailPtr->Timeout.TimerInstance].BaseCtrlIntfCcData[0].codecControl.codecChangeState);

        switch ( ProtocolMapConnection[ProtocolMapMailPtr->Timeout.TimerInstance].BaseCtrlIntfCcData[0].codecControl.codecChangeState)
        {
            case PROTOCOLMAP_BASECTRL_CODEC_CHANGE_STATE_NULL :
                break;
            
            case PROTOCOLMAP_BASECTRL_CODEC_CHANGE_STATE_IN_AWAIT_APPLICATION_RESPONSE :
                FpSendMnccMessageUniversalResponse( ProtocolMapMailPtr->Timeout.TimerInstance + 1, 
                                                    FP_MNCC_SERVICE_REJECT,
                                                    0,    // no Progress-IE
                                                    0xFF, // no Signal-IE
                                                    0, 0, // no IWU-IE
                                                    0,     // no codec
                                                    0xFF, 0xFF, 0xFF, 0xFF /* send no call info IE*/);
                ProtocolMapConnection[ProtocolMapMailPtr->Timeout.TimerInstance].BaseCtrlIntfCcData[0].codecControl.codecChangeState = PROTOCOLMAP_BASECTRL_CODEC_CHANGE_STATE_NULL;
                break;

            case PROTOCOLMAP_BASECTRL_CODEC_CHANGE_STATE_OUT_SERVICE_CHANGE_SENDED :
            case PROTOCOLMAP_BASECTRL_CODEC_CHANGE_STATE_OUT_AWAIT_MAC_LAYER_INDICATION_AND_IWU_INFO :
            case PROTOCOLMAP_BASECTRL_CODEC_CHANGE_STATE_OUT_AWAIT_MAC_LAYER_INDICATION_OR_IWU_INFO_ON_THE_FIRST_STEP :
                ProtocolMapCodecChangePostProcessing( ProtocolMapMailPtr->Timeout.TimerInstance + 1, PROTOCOLMAP_BASECTRL_CODEC_CHANGE_POSTPROCESSING_ERROR_TIMEOUT);
                break;
        }
        break;

    default:
		DEB_ERR("ProtocolMap unknown Primitive %x\n", (uint16)ProtocolMapMailPtr->Primitive);
        break;
  }
}

