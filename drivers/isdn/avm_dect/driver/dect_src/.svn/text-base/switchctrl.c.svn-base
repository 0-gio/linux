/****************************************************************************
*  Program/file: BaseCtrl.c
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
*  DESCRIPTION: Switch Control task. Basic function is that clients can
*    establish connections to other clients through the switch control.
*    The connection can be used to route various signals such as iwus,
*    multikey pads and clip. Connections can be put on hold and retrived again.
*    When a client has more than one connection it can use the facilities
*    transfer and conference.
*
****************************************************************************/

/****************************************************************************
*                                  PVCS info
*****************************************************************************

$Author:   JJM  $
$Date:   17 Dec 2004 08:56:30  $
$Revision:   1.64  $
$Modtime:   17 Dec 2004 08:48:30  $
$Archive:   J:/sw/Modules/SwitchCtrl/vcs/SwitchCtrl.c_v  $

*/


/****************************************************************************
*                               Include files
****************************************************************************/
#define FILE_NAME "SwitchCtrl.c"

// Standard include section
#include "driver/os_src/rtxdef.h"
#include "driver/os_src/projcfg.h"
#ifndef USE_GLOBAL_MAIL_PTR
#error
#endif
#include "driver/os_src/kernel.h"
#include <stddef.h>
#include "driver/os_src/eedef.h"
#include "driver/os_src/portdef.h"
#include <linux/string.h>
#include <linux/slab.h>
//#include <stdio.h>
#include "driver/os_src/ierror.h"

#include "driver/dect_src/iswitchctrl.h"
//#include "driver/dect_src/iminigap.h"
#include "driver/dect_src/switchctrl.h"
#include "driver/dect_src/iswaudiodrv.h"
#include "driver/os_src/ipcm.h"
#include "driver/dect_src/ipcmdrv.h"

/*--- #include "driver/os_src/rdbg.h" ---*/

#ifndef PCCOMPILE
   #define printf rdbg_Printf
   #define LogComment(...)
#endif
#if defined(__KERNEL__)
#include "driver/os_src/linux_debug.h"
#include "driver/os_src/dect_debug.h"
#endif

/****************************************************************************
*                              Macro definitions
****************************************************************************/

/****************************************************************************
*                     Enumerations/Type definitions/Structs
****************************************************************************/


/****************************************************************************
*                            Global variables/const
****************************************************************************/
SwSubscriberType SwSubscriber[SW_GET_EI_TASKID_INDEX(SW_EI_TASKID_NONE)+1];
SwCallControlType *SwCurrentCc = NULL;
#define SwOtherCc ((SwCallControlType*)(SwCurrentCc->OtherCcPtr))

/****************************************************************************
*                            Local variables/const
****************************************************************************/


/****************************************************************************
*                          Local Function prototypes
****************************************************************************/


/****************************************************************************
*                                Implementation
****************************************************************************/

#ifdef PROTOCOL_AVM_EXT
/****************************************************************************
  Mail To Host: internal ConnectionEI to HandsetNo based EI
****************************************************************************/
uint8 SwGetHandsetNo (SwCallEIType ei)
{
  SwCallControlType *tmpCcPtr;
  {
    tmpCcPtr = SwSubscriber[SW_GET_EI_TASKID_INDEX(ei)].FirstCcPtr;
    while (tmpCcPtr != NULL)
    {
      if (tmpCcPtr->ei == ei)
      {
        return tmpCcPtr->HandsetNo;
      }
      tmpCcPtr = tmpCcPtr->NextCcPtr;
    }
  }
  return 0;
}

/****************************************************************************
  Mail From Host: HandsetNo based EI to ConnectionEI
****************************************************************************/
SwCallEIType SwMapHandsetToEI (SwCallEIType ei)
{
  SwCallControlType *tmpCcPtr;
  {
    tmpCcPtr = SwSubscriber[SW_GET_EI_TASKID_INDEX(ei)].FirstCcPtr;
    while (tmpCcPtr != NULL)
    {
      /*--- DEB_INFO ("SwMapHandsetToEI, %x %x\n", ---*/
          /*--- tmpCcPtr->ei, tmpCcPtr->OtherCcPtr->ei); ---*/
      if (tmpCcPtr->HandsetNo == SW_GET_EI_IID (ei))
      {
        return tmpCcPtr->ei;
      }
      tmpCcPtr = tmpCcPtr->NextCcPtr;
    }
  }
  return 0;
}

/****************************************************************************
  Search for available PCM slot
****************************************************************************/
SwCallerIdType SwGetPcmCallerId (void)
{
  uint16 DstCallerIds = (1 << MAX_VIRTUAL_PCM) - 1;
  uint16 i;
  SwCallControlType *CcPtr;

  /* all dst pcm caller ids are part of the UI_TASK */
  CcPtr = SwSubscriber[SW_GET_EI_TASKID_INDEX(SW_EI_TASKID_UI)].FirstCcPtr;
  while (CcPtr) {
    if ((CcPtr->CallerId >= SW_CALLER_ID_PCM1) &&
        (CcPtr->CallerId < SW_CALLER_ID_PCM1 + MAX_VIRTUAL_PCM)) {
      DstCallerIds &= ~(1 << (CcPtr->CallerId - SW_CALLER_ID_PCM1));
    }
    if (CcPtr->OtherCcPtr &&
        (CcPtr->OtherCcPtr->CallerId >= SW_CALLER_ID_PCM1) &&
        (CcPtr->OtherCcPtr->CallerId < SW_CALLER_ID_PCM1 +
        MAX_VIRTUAL_PCM)) {
      DstCallerIds &= ~(1 << (CcPtr->OtherCcPtr->CallerId - SW_CALLER_ID_PCM1));
    }
    CcPtr = CcPtr->NextCcPtr;
  }

  for (i=0; i<MAX_VIRTUAL_PCM; i++) {
    if (DstCallerIds & (1 << i)) {
      return SW_CALLER_ID_PCM1 + i;
    }
  }
  return 0;
}
#endif

/****************************************************************************
*  FUNCTION: SwIdentifyCcLinkFromEi
*
*  INPUTS  : ei
*  OUTPUTS : none
*  RETURNS : Pointer to call control instance
*
*  DESCRIPTION: Finds call control instance from ei and returns pointer
****************************************************************************/
void *SwIdentifyCcLinkFromEi(SwCallEIType ei)
{
  SwCallControlType *tmpCcPtr;
  DEB_INFO( "SwIdentifyCcLinkFromEi ei:0x%02X\n", ei);
  {
    tmpCcPtr = SwSubscriber[SW_GET_EI_TASKID_INDEX(ei)].FirstCcPtr;
    while (tmpCcPtr != NULL)
    {
      if (tmpCcPtr->ei == ei)
      {
        return tmpCcPtr;
      }
      tmpCcPtr = tmpCcPtr->NextCcPtr;
    }
  }
  return NULL;
}

/****************************************************************************
*  FUNCTION: SwIdentifyPreviousCcLinkFromCc
*
*  INPUTS  : CcPtr
*  OUTPUTS : none
*  RETURNS : Pointer to call control instance
*
*  DESCRIPTION: Finds previous call control instance from Cc and returns pointer
****************************************************************************/
SwCallControlType* SwIdentifyPreviousCcLinkFromCc(SwCallControlType *CcPtr)
{
  SwCallControlType *tmpCcPtr;
  {
    tmpCcPtr = SwSubscriber[SW_GET_EI_TASKID_INDEX(CcPtr->ei)].FirstCcPtr;
    while (tmpCcPtr != NULL)
    {
      if ((tmpCcPtr->NextCcPtr) == CcPtr)
      {
        return tmpCcPtr;
      }
      tmpCcPtr = tmpCcPtr->NextCcPtr;
    }
  }
  return NULL;
}

/****************************************************************************
*  FUNCTION: SwIdentifyCcLinksFromEi
*
*  INPUTS  : ei
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: Sets up SwCurrentCc and SwOtherCc from ei.
****************************************************************************/
#define SwIdentifyCcLinksFromEi(p) SwCurrentCc = SwIdentifyCcLinkFromEi(p)

#ifdef PROTOCOL_AVM_EXT
void SwFreeCcs (SwCallEIType ei)
{
  SwCallControlType *tmpCc;

  if ((tmpCc = SwIdentifyCcLinkFromEi (ei))) {
    DEB_INFO ("SwCleanupCcs, free cc for 0x%x\n",
        ei);
    if (tmpCc->OtherCcPtr) {
      SwFreeCc(tmpCc->OtherCcPtr);
    }
    SwFreeCc(tmpCc);
  } else {
    DEB_WARN ("SwCleanupCcs, cant find cc for 0x%x\n",
        ei);
  }
}
#endif

/****************************************************************************
*  FUNCTION: SwCfgIndexFromCallerId
*
*  INPUTS  : CallerId
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: Finds index in Config table of CallerId
****************************************************************************/
uint8 SwCfgIndexFromCallerId(SwCallerIdType CallerId)
{
  uint8 i;
  for (i = 0; i < NUMBER_OF_SUBSCRIBERS; i++)
  {
    if (SwCfgCallerIdTbl[i].CallerId == CallerId)
    {
      return i;
    }
  }
  return NUMBER_OF_SUBSCRIBERS;
}

/****************************************************************************
*  FUNCTION: SwTaskIdxFromCallerId
*
*  INPUTS  : CallerId
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: Finds Task index from CallerId
****************************************************************************/
uint8 SwTaskIdxFromCallerId(SwCallerIdType CallerId)
{
  uint8 i;

  for (i = 0; i < NUMBER_OF_SUBSCRIBERS; i++)
  {
    if (SwCfgCallerIdTbl[i].CallerId == CallerId)
    {
      return SW_GET_EI_TASKID_INDEX(SwCfgCallerIdTbl[i].EiTaskId);
    }
  }
  return SW_GET_EI_TASKID_INDEX(SW_EI_TASKID_NONE);
}

/****************************************************************************
*  FUNCTION: SwCfgTaskIdFromCallerId
*
*  INPUTS  : CallerId
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: Finds TaskIdentifier from CallerId
****************************************************************************/
TaskIdentifier SwCfgTaskIdFromCallerId(SwCallerIdType CallerId)
{
  uint8 i;
  i = SwCfgIndexFromCallerId(CallerId);
  if(i >= NUMBER_OF_SUBSCRIBERS)
  {
      DEB_ERR("Wrong CallerId %d\n", CallerId);
      return NO_TASK;
  }
  return SwCfgClientTaskTbl[SW_GET_EI_TASKID_INDEX(SwCfgCallerIdTbl[i].EiTaskId)];
}

/****************************************************************************
*  FUNCTION: SwCountCcLinksFromCallerId
*
*  INPUTS  : CallerId
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION:
****************************************************************************/
uint8 SwCountCcLinksStatesFromCallerId(SwCallerIdType CallerId, SwCcStateType *States, uint8 Count)
{
  uint8 i = 0, tmpCount,j;
  SwCallControlType *tmpCcPtr;
  j = SwCfgIndexFromCallerId(CallerId);
  if(j >= NUMBER_OF_SUBSCRIBERS)
  {
      DEB_ERR("Wrong CallerId %d\n", CallerId);
      return 0;
  }
  {
    tmpCcPtr = SwSubscriber[
      SW_GET_EI_TASKID_INDEX(SwCfgCallerIdTbl[j].EiTaskId)
      ].FirstCcPtr;

    while (tmpCcPtr != NULL)
    {
      if (tmpCcPtr->ei != SW_EI_NONE && tmpCcPtr->CallerId == CallerId)
      {
        for (tmpCount = 0; tmpCount < Count; tmpCount++, States++)
        {
          if (tmpCcPtr->State == *States)
          {
            i++;
            break;
          }
        }
      }
      tmpCcPtr = (SwCallControlType*)tmpCcPtr->NextCcPtr;
    }
  }
  return i;
}

#ifdef SW_CALL_BACK_ON_RELEASE_HELD
/****************************************************************************
*  FUNCTION: SwCountAuxIdleCcLinksFromCallerId
*
*  INPUTS  : CallerId
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION:
****************************************************************************/
uint8 SwCountAuxIdleCcLinksFromCallerId(SwCallerIdType CallerId)
{
  uint8 i = 0,j;
  SwCallControlType *tmpCcPtr;
  j = SwCfgIndexFromCallerId(CallerId);
  if(j >= NUMBER_OF_SUBSCRIBERS)
  {
      DEB_ERR("Wrong CallerId %d\n", CallerId);
      return 0;
  }
  {
    tmpCcPtr = SwSubscriber[
      SW_GET_EI_TASKID_INDEX(SwCfgCallerIdTbl[j].EiTaskId)
      ].FirstCcPtr;

    while (tmpCcPtr != NULL)
    {
      if (tmpCcPtr->ei != SW_EI_NONE && tmpCcPtr->CallerId == CallerId
        && tmpCcPtr->AuxState == SW_AUX_IDLE)
      {
        i++;
      }
      tmpCcPtr = (SwCallControlType*)tmpCcPtr->NextCcPtr;
    }
  }
  return i;
}

/****************************************************************************
*  FUNCTION: SwSetupIndCallBack
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION:
****************************************************************************/
void SwSetupIndCallBack(void)
{
  SwSetup(SW_SETUP_IND_TYPE, SwCurrentCc->ei,
//#ifndef SW_NO_CALL_TYPE
    SwCurrentCc->CallType,
//#endif
    SwCurrentCc->CallerId, SwOtherCc->CallerId,
    ALERTING_ON_PATTERN2, 0,
    0, 0, 
#if defined(CATIQ)
    0, 
    0xFF,
    0xFF,
#endif
    NULL);
}
#endif

/****************************************************************************
*  FUNCTION: SwAllocEi
*
*  INPUTS  : CallerId, EiType
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: Allocates outgoing ei (seen from Switch point of view).
****************************************************************************/
SwCallEIType SwAllocEi(SwCallerIdType CallerId, SwEITypeType EiType)
{
  uint8 j, i;
  SwCallControlType *tmpCcPtr;
  boolean UnUsed[8] = {TRUE, TRUE, TRUE, TRUE, TRUE, TRUE, TRUE, TRUE};

//  i = SwTaskIdxFromCallerId(CallerId);
#ifndef RDBG_NO_LOGCOMMENT
  LogComment("SwAllocEi(%c, %x), %d", CallerId, EiType, SwTaskIdxFromCallerId(CallerId));
#endif

  tmpCcPtr = SwSubscriber[SwTaskIdxFromCallerId(CallerId)].FirstCcPtr;
  while (tmpCcPtr != NULL)
  {
    if (SW_GET_EI_TYPE(tmpCcPtr->ei) == EiType
      && SW_GET_EI_DIR(tmpCcPtr->ei) == SW_EI_DIR_IN && tmpCcPtr->ei != SW_EI_NONE)
    {
      UnUsed[SW_GET_EI_IID(tmpCcPtr->ei)] = FALSE;
#ifndef RDBG_NO_LOGCOMMENT
      LogComment("Ei: %x, UnUsed[%d]: FALSE", tmpCcPtr->ei, SW_GET_EI_IID(tmpCcPtr->ei));
#endif
    }
    tmpCcPtr = (SwCallControlType *)tmpCcPtr->NextCcPtr;
  }
  for (j = 0; j < 8; j++)
  {
#ifndef RDBG_NO_LOGCOMMENT
    LogComment("UnUsed[%d]: %d", j, UnUsed[j]);
#endif
    if (UnUsed[j] == TRUE)
    {
#ifndef RDBG_NO_LOGCOMMENT
      LogComment("Return Ei:%x", SW_GET_EI_IN(SwCfgCallerIdTbl[SwCfgIndexFromCallerId(CallerId)].EiTaskId, j, EiType));
#endif
      /*--- DEB_TRC ---*/
      /*--- ( "SwAllocEi(CallerId=%x, EiType=%x)->SwCfgIndexFromCallerId(CallerId)=%x & SwCfgCallerIdTbl[SwCfgIndexFromCallerId(CallerId)].EiTaskId=%x & return=SW_GET_EI_IN(SwCfgCallerIdTbl[SwCfgIndexFromCallerId(CallerId)].EiTaskId, j, EiType)=%x\n", ---*/
        /*--- CallerId, EiType, SwCfgIndexFromCallerId(CallerId), ---*/
        /*--- SwCfgCallerIdTbl[SwCfgIndexFromCallerId(CallerId)].EiTaskId, ---*/
        /*--- SW_GET_EI_IN(SwCfgCallerIdTbl[SwCfgIndexFromCallerId(CallerId)].EiTaskId, j, EiType) ---*/
      /*--- ); ---*/
      i = SwCfgIndexFromCallerId(CallerId);
      if(i >= NUMBER_OF_SUBSCRIBERS)
      {
        DEB_ERR("Wrong CallerId %d\n", CallerId);
        return SW_EI_NONE;
      }
      return SW_GET_EI_IN(SwCfgCallerIdTbl[i].EiTaskId, j, EiType);
    }
  }
  DEB_ERR("SwAllocEi(CallerId=%x, EiType=%x)-> SW_EI_NONE\n", CallerId, EiType);
  return SW_EI_NONE;
}

/****************************************************************************
*  FUNCTION: SwAllocateCc
*
*  INPUTS  : CallerId
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: Allocates space for a call control instance belonging to
*    CallerId
****************************************************************************/
SwCallControlType* SwAllocateCc(SwCallerIdType CallerId)
{
  SwCallControlType *tmpCcPtr;
  SwSubscriberType *SubscriberPtr = &SwSubscriber[SwTaskIdxFromCallerId(CallerId)];

  if (SwTaskIdxFromCallerId(CallerId) >= SW_GET_EI_TASKID_INDEX(SW_EI_TASKID_NONE)) {
    DEB_ERR ("SwAllocateCc, no ctx available (%x)\n",
        CallerId);
    return NULL;
  }
  if (SubscriberPtr->FirstCcPtr == NULL)
  {
    SubscriberPtr->FirstCcPtr = Alloc(sizeof(SwCallControlType));
    if(SubscriberPtr->FirstCcPtr == NULL)
    {
        DEB_ERR("No memory for alloc\n");
        return NULL;
    }
    SubscriberPtr->FirstCcPtr->NextCcPtr = NULL;
    DEB_TRC("SwAllocateCc(CallerId=%x)\n", CallerId);
    return SubscriberPtr->FirstCcPtr;
  } else {
    tmpCcPtr = SubscriberPtr->FirstCcPtr;
    while (tmpCcPtr->NextCcPtr != NULL)
    {
      tmpCcPtr = (SwCallControlType *)tmpCcPtr->NextCcPtr;
    }
    tmpCcPtr->NextCcPtr = Alloc(sizeof(SwCallControlType));
    if(tmpCcPtr->NextCcPtr == NULL)
    {
        DEB_ERR("No memory to allocate CC\n");
        return NULL;
    }
    ((SwCallControlType *)(tmpCcPtr->NextCcPtr))->NextCcPtr = NULL;
    DEB_TRC("SwAllocateCc(CallerId=%x)\n", CallerId);
    return (SwCallControlType *)tmpCcPtr->NextCcPtr;
  }
}

/****************************************************************************
*  FUNCTION: SwFreeCc
*
*  INPUTS  : Cc
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: Frees call control instance.
****************************************************************************/
void SwFreeCc(SwCallControlType *Cc)
{
  if (Cc == NULL)
  {
    return;
  }
  DEB_TRC("SwFreeCc(Cc=0x%x ei=0x%x)\n", Cc, Cc->ei);
  if (SwSubscriber[SW_GET_EI_TASKID_INDEX(Cc->ei)].FirstCcPtr != Cc/*->PreviousCcPtr != NULL*/)
  {
    //Cc is not first
    SwCallControlType *PreviousCcPtr = SwIdentifyPreviousCcLinkFromCc(Cc);
    if (PreviousCcPtr != NULL)
    {
       PreviousCcPtr->NextCcPtr = Cc->NextCcPtr;
    }
  }
  else
  {
    //Cc is first
    SwSubscriber[SW_GET_EI_TASKID_INDEX(Cc->ei)].FirstCcPtr = (SwCallControlType *)Cc->NextCcPtr;
  }
#ifdef PCCOMPILE
  {
    uint8 i = SW_GET_EI_TASKID_INDEX(Cc->ei);
      SwCallControlType *tmpCcPtr = SwSubscriber[i].FirstCcPtr;
      LogComment("SwSubscriber[%d]", i);
      while (tmpCcPtr != NULL)
      {
        if (tmpCcPtr == (SwCallControlType *)0xaaaaaaaa)
        {
          LogComment("error");
          break;
        }
        LogComment("0x%x: 0x%x", tmpCcPtr, tmpCcPtr->NextCcPtr);
        tmpCcPtr = (SwCallControlType *)tmpCcPtr->NextCcPtr;
      }
  }
#endif
  Free(Cc);
  Cc = NULL;
}

/****************************************************************************
*  FUNCTION: SwAllocConf
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: Allocates space of a conference
****************************************************************************/
#define SwAllocConf() Alloc(sizeof(SwConferenceType))

/****************************************************************************
*  FUNCTION: SwRouteMail
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: Routes incoming mail from SwCurrentCc to task handling
*    SwOtherCc. This includes replacement of primitive.
****************************************************************************/
void SwRouteMail(void)
{
//  FpSwHeaderType *NewMailPtr;
  uint16 tmpLength;
  TaskIdentifier tmpOrgTask, tmpDestTask;

  if (SwOtherCc == NULL)
  {
    DEB_WARN ("[%u]SwRouteMail, no other",
      ((FpSwHeaderType *)MailPtr)->ei);
    return;
  }

  os_GetMailInfo((MailType*) MailPtr, &tmpLength, &tmpOrgTask, &tmpDestTask );

  ((FpSwHeaderType *)MailPtr)->ei = SwOtherCc->ei;
  ((FpSwHeaderType *)MailPtr)->Primitive++;
  SendMail((TaskIdentifier)SwGetClientTask(SwOtherCc->ei), tmpLength, MailPtr);
}

#ifdef SW_LOG_SUPPORT
/****************************************************************************
*  FUNCTION: SwLogInitCallGen
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION:
****************************************************************************/
static void SwLogInitCallGen(PrimitiveType Primitive)
{
  uint8 i = 0;
  SwLogInitIndType *NewMailPtr =
    (SwLogInitIndType*)Alloc(sizeof(SwLogInitIndType));

  NewMailPtr->Primitive = Primitive;
  NewMailPtr->CallerId1 = SwCurrentCc->CallerId;
  NewMailPtr->CallerId2 = SwOtherCc->CallerId;

  while (SwCfgLogTbl[i] != NO_TASK)
  {
    SendMail(SwCfgLogTbl[i++], sizeof(SwLogInitIndType), (uint8*)NewMailPtr);
  }

  Free(NewMailPtr);
}

/****************************************************************************
*  FUNCTION: SwLogInitCall
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION:
****************************************************************************/
void SwLogInitCall(void)
{
  SwLogInitCallGen(SW_LOG_INIT_CALL_ind);
}

/****************************************************************************
*  FUNCTION: SwLogInitCallByTransfer
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION:
****************************************************************************/
/*void SwLogInitCallByTransfer(void)
{
  SwLogInitCallGen(SW_LOG_INIT_CALL_BY_TRANSFER_ind);
}*/
#define SwLogInitCallByTransfer() SwLogInitCallGen(SW_LOG_INIT_CALL_BY_TRANSFER_ind)

/****************************************************************************
*  FUNCTION: SwLogTerminateCallInstance
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION:
****************************************************************************/
void SwLogTerminateCallInstance(SwCallControlType *Cc)
{
  // if Cc or Cc->OtherCcPtr is NULL, then the call has been terminated
  // during call transfer.
  if (Cc != NULL && Cc->OtherCcPtr != NULL)
  {
    uint8 i = 0;
    SwLogTerminateIndType *NewMailPtr =
      (SwLogTerminateIndType*)Alloc(sizeof(SwLogTerminateIndType));

    NewMailPtr->Primitive = SW_LOG_TERMINATE_CALL_ind;
    NewMailPtr->CallerId1 = ((SwCallControlType*)(Cc->OtherCcPtr))->CallerId;
    NewMailPtr->CallerId2 = Cc->CallerId;

    while (SwCfgLogTbl[i] != NO_TASK)
    {
      SendMail(SwCfgLogTbl[i++], sizeof(SwLogTerminateIndType), (uint8*)NewMailPtr);
    }

    Free(NewMailPtr);
  }
}

/****************************************************************************
*  FUNCTION: SwLogTerminateCallInstance
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION:
****************************************************************************/
void SwLogTerminateCall(void)
{
  SwLogTerminateCallInstance(SwCurrentCc);
}
#endif


/****************************************************************************
*  FUNCTION: SwAuConnectAudio
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: Connects audio of current instances.
****************************************************************************/
boolean SwAuConnectAudio(void)
{
  if (SwCurrentCc->State == SW_CONNECT && SwOtherCc->State == SW_CONNECT
    && (SW_GET_EI_TYPE(SwCurrentCc->ei) == SW_EI_TYPE_AUDIO ||
    SwMailPtr->Primitive == FP_SW_AUDIO_req))
  {
#ifndef SW_NO_CALL_TYPE
    // This is necessary when transfering calls
    if(SwCurrentCc->CallType != SwOtherCc->CallType)
    {
      if(SwCurrentCc->CallType == SW_CALLTYPE_INT)
      {
        SwCurrentCc->CallType = SwOtherCc->CallType;
      }
      else
      {
        SwOtherCc->CallType   = SwCurrentCc->CallType;
      }
    }
#endif

    return /*SwOtherCc->Flags.AudioConnected =
      SwCurrentCc->Flags.AudioConnected = */
      SwAuDrvConnect(SwCurrentCc->ei, SwOtherCc->ei
#ifndef SW_NO_CALL_TYPE
      , SwCurrentCc->CallType
#endif
      );
  }
  return FALSE;
}


#if (SW_CALL_CONFERENCE_SUPPORT == TRUE)
/****************************************************************************
*  FUNCTION: SwDisconnectConf
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION:
****************************************************************************/
void SwDisconnectConf(void)
{
  ASSERT(SwCurrentCc->ConfPtr != NULL);
  {
    SwCallControlType *tmpCcInitPtr      = (SwCallControlType *)(SwCurrentCc->ConfPtr->MasterInitCcPtr);
    SwCallControlType *tmpCcInitOtherPtr = (SwCallControlType *)(tmpCcInitPtr->OtherCcPtr);
    SwCallControlType *tmpCcHeldPtr      = (SwCallControlType *)(SwCurrentCc->ConfPtr->MasterHeldCcPtr);
    SwCallControlType *tmpCcHeldOtherPtr = (SwCallControlType *)(tmpCcHeldPtr->OtherCcPtr);

    if ( tmpCcHeldOtherPtr->State == SW_CONNECT &&  tmpCcHeldOtherPtr->AuxState == SW_AUX_IDLE)
    {
      FpSwInfoInd(tmpCcHeldOtherPtr->ei, SW_INFO_CODE_END_CONF, tmpCcHeldPtr->CallerId);
    }

    if ( tmpCcInitOtherPtr->State == SW_CONNECT && tmpCcInitOtherPtr->AuxState == SW_AUX_IDLE)
    {
      FpSwInfoInd(tmpCcInitOtherPtr->ei, SW_INFO_CODE_END_CONF, tmpCcInitPtr->CallerId);
    }

    tmpCcHeldOtherPtr->ConfPtr = tmpCcHeldPtr->ConfPtr = tmpCcInitOtherPtr->ConfPtr = NULL;
    Free(tmpCcInitPtr->ConfPtr);
    tmpCcInitPtr->ConfPtr = NULL;
  }
}
#endif //(SW_CALL_CONFERENCE_SUPPORT == TRUE)

#ifdef SW_CALL_BACK_ON_UNATTENDED_TRANSFER
/****************************************************************************
*  FUNCTION: SwAllocCcAndMakeCallBack
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION:
****************************************************************************/
static void SwAllocCcAndMakeCallBack(SwCallerIdType CallbackCallerId)
{
  SwCurrentCc->OtherCcPtr = (void*)SwAllocateCc(CallbackCallerId);
  ASSERT(SwCurrentCc->OtherCcPtr != NULL);

  SwOtherCc->AuxState = SW_AUX_CALL_BACK;
//#ifndef SW_NO_CALL_TYPE
  SwOtherCc->CallType = SwCurrentCc->CallType;
//#endif
  SwOtherCc->CallerId = CallbackCallerId;
  SwOtherCc->ei = SW_EI_NONE;
  SwOtherCc->ei = SwAllocEi(SwOtherCc->CallerId, SW_GET_EI_TYPE(SwCurrentCc->ei));
  #if (SW_CALL_CONFERENCE_SUPPORT == TRUE)
  SwOtherCc->ConfPtr = NULL;
  #endif //(SW_CALL_CONFERENCE_SUPPORT == TRUE)
  SwOtherCc->Signal = SwCurrentCc->Signal;
  SwOtherCc->State  = SW_CALL_PRESENT;
//  SwCurrentCc->Flags.AudioConnected = SwOtherCc->Flags.AudioConnected = FALSE;
  SwOtherCc->TransferCallRef = SW_EI_NONE;
  SwOtherCc->OtherCcPtr = (struct SwCallControlType *)SwCurrentCc;
  SwOtherCc->CallbackCallerId = SW_CALLER_ID_MAX;
//MP:SW_CALL_BACK_DURATIOM_TICKS nirgendwo definiert
//#if (SW_CALL_BACK_DURATIOM_TICKS != 0)
//  SwOtherCc->TimerTicks = SW_CALL_BACK_DURATIOM_TICKS;
//  StartTimer(SW_TIMER, SW_TICK_TIME);
//#endif

  FpSwInfoInd(SwCurrentCc->ei, SW_INFO_CODE_NEW_OTHER_PARTY,
    SwOtherCc->CallerId);

  SwCurrentCc = SwOtherCc;

  SwSetupIndCallBack();
}
#endif

/****************************************************************************
*  FUNCTION: SwSetupReqHandler
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: FP_SW_SETUP_req handler
****************************************************************************/
void SwSetupReqHandler(void)
{
  //Remember to handle call priority.

  if (SwMailPtr->FpSwSetupReq.SrcCallerId == SW_CALLER_ID_UI) {
    SwMailPtr->FpSwSetupReq.SrcCallerId = SwGetPcmCallerId();
  }
  SwCurrentCc = SwAllocateCc(SwMailPtr->FpSwSetupReq.SrcCallerId);
  if (SwCurrentCc) {
    if (SwMailPtr->FpSwSetupReq.DstCallerId == SW_CALLER_ID_UI) {
      SwMailPtr->FpSwSetupReq.DstCallerId = SwGetPcmCallerId();
    }
    SwCurrentCc->OtherCcPtr = (void*)SwAllocateCc(SwMailPtr->FpSwSetupReq.DstCallerId);
    if (SwOtherCc) {
      SwCurrentCc->ei = SwMailPtr->FpSwSetupReq.ei;
      SwOtherCc->AuxState = SwCurrentCc->AuxState = SW_AUX_IDLE;
//#ifndef SW_NO_CALL_TYPE
      SwOtherCc->CallType = SwCurrentCc->CallType = SwMailPtr->FpSwSetupReq.CallType;
//#endif
      SwOtherCc->CallerId = SwMailPtr->FpSwSetupReq.DstCallerId;
      #if (SW_CALL_CONFERENCE_SUPPORT == TRUE)
      SwOtherCc->ConfPtr = SwCurrentCc->ConfPtr = NULL;
      #endif //(SW_CALL_CONFERENCE_SUPPORT == TRUE)
      SwOtherCc->ei = SW_EI_NONE;
      SwOtherCc->ei = SwAllocEi(SwMailPtr->FpSwSetupReq.DstCallerId, SW_GET_EI_TYPE(SwCurrentCc->ei));
      SwCurrentCc->CallerId = SwMailPtr->FpSwSetupReq.SrcCallerId;
      if (SW_GET_EI_TID(SwCurrentCc->ei) == SW_EI_TASKID_UI) {
        SwCurrentCc->HandsetNo = SW_GET_EI_IID(SwCurrentCc->ei);
      } else {
        SwCurrentCc->HandsetNo = SwMailPtr->FpSwSetupReq.SrcCallerId - '0';
      }
      SwOtherCc->HandsetNo = SwCurrentCc->HandsetNo;
      DEB_INFO ("[%u]SwSetupReqHandler, %x:%x -> %x:%x\n",
          SwOtherCc->HandsetNo, SwCurrentCc->CallerId, SwCurrentCc->ei, SwOtherCc->CallerId, SwOtherCc->ei);
      SwOtherCc->Signal = SwCurrentCc->Signal = SwMailPtr->FpSwSetupReq.Signal;
      SwOtherCc->State  = SW_CALL_PRESENT;
      SwCurrentCc->State = SW_CALL_PROCEEDING;
      SwOtherCc->TransferCallRef = SwCurrentCc->TransferCallRef = SW_EI_NONE;
      SwOtherCc->OtherCcPtr = (struct SwCallControlType *)SwCurrentCc;//jjm room for optimize!
      SwCurrentCc->OtherCcPtr = (struct SwCallControlType *)SwOtherCc;//jjm room for optimize!
#ifdef SW_CALL_BACK_ON_UNATTENDED_TRANSFER
      SwCurrentCc->CallbackCallerId = SwOtherCc->CallbackCallerId = SW_CALLER_ID_MAX;
      SwCurrentCc->TimerTicks = SwOtherCc->TimerTicks = 0;
#endif
      /*--- DEB_TRC("SwSetupReqHandler(Cc=%x/%x... Ei=%x/%x)\n", ---*/ 
          /*--- SwCurrentCc, SwCurrentCc->OtherCcPtr, SwCurrentCc->ei, SwOtherCc->ei); ---*/
      SwRouteMail();
#ifdef SW_LOG_SUPPORT
      SwLogInitCall();
#endif
    } else {
      SwFreeCc(SwCurrentCc);
      FpSwRejectInd(SwMailPtr->FpSwSetupReq.ei, SW_RR_SETUP); /* spezieller Fehlerwert: kein ctx */
    }
  } else {
    FpSwRejectInd(SwMailPtr->FpSwSetupReq.ei, SW_RR_SETUP); /* spezieller Fehlerwert: kein ctx */
  }
}

/****************************************************************************
*  FUNCTION: SwProceedingReqHandler
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: FP_SW_CALL_PROCEEDING_req handler
****************************************************************************/
void SwCallProcReqHandler(void)
{
  ASSERT(SwCurrentCc->State == SW_CALL_PRESENT ||
    SwCurrentCc->State == SW_RELEASE_PENDING || SwCurrentCc->State == SW_OVERLAP_SENDING);

#if !defined(NDEBUG)
  if (!(SwCurrentCc->State == SW_CALL_PRESENT || SwCurrentCc->State == SW_RELEASE_PENDING || SwCurrentCc->State == SW_OVERLAP_SENDING))
  {
      DEB_TRC( "{%s} error State (0x%x) invalid\n", __func__, SwCurrentCc->State );
  }
#endif

  if (SwCurrentCc->State != SW_RELEASE_PENDING)
  {
    SwRouteMail();
  }
}

/****************************************************************************
*  FUNCTION: SwAlertReqHandler
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: FP_SW_ALERT_req handler
****************************************************************************/
void SwAlertReqHandler(void)
{
  ASSERT(SwCurrentCc->State == SW_CALL_PRESENT ||
    SwCurrentCc->State == SW_RELEASE_PENDING || SwCurrentCc->State == SW_OVERLAP_SENDING);

#if !defined(NDEBUG)
  if (!(SwCurrentCc->State == SW_CALL_PRESENT || SwCurrentCc->State == SW_RELEASE_PENDING || SwCurrentCc->State == SW_OVERLAP_SENDING))
  {
      DEB_TRC( "{%s} error State (0x%x) invalid\n", __func__, SwCurrentCc->State );
  }
#endif


  if (SwCurrentCc->State != SW_RELEASE_PENDING)
  {
    SwOtherCc->State = SW_RINGBACK;
    SwCurrentCc->State = SW_ALERTING;
    SwRouteMail();
  }
}

/****************************************************************************
*  FUNCTION: SwConnectReqHandler
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: FP_SW_CONNECT_req handler
****************************************************************************/
void SwConnectReqHandler(void)
{
  ASSERT(SwCurrentCc->State == SW_CALL_PRESENT ||
    SwCurrentCc->State == SW_OVERLAP_SENDING ||
    SwCurrentCc->State == SW_ALERTING ||
    SwCurrentCc->State == SW_RINGBACK ||
    SwCurrentCc->State == SW_RELEASE_PENDING);
 /* ASSERT(SwOtherCc->State == SW_CALL_PROCEEDING ||
    SwOtherCc->State == SW_ALERTING ||
    SwOtherCc->State == SW_RINGBACK ||
    SwOtherCc->State == SW_CONNECT ||
    SwOtherCc->State == SW_RELEASE_PENDING);*/

  if (SwCurrentCc->State != SW_RELEASE_PENDING)
  {
    if (SwOtherCc->State == SW_RINGBACK || SwOtherCc->State == SW_CALL_PROCEEDING ||
      SwOtherCc->State == SW_OVERLAP_SENDING ||
      SwOtherCc->State == SW_CONNECT //In case of unattended transfer
      )
    {
      SwCcStateType OtherCcPreviousState = SwOtherCc->State;

      SwOtherCc->State = SwCurrentCc->State = SW_CONNECT;

      if (SW_GET_EI_TYPE(SwCurrentCc->ei) == SW_EI_TYPE_DATA || SwAuConnectAudio())
      {
        FpSwConnectCfm(SwCurrentCc->ei);
        if (OtherCcPreviousState != SW_CONNECT)
        {
          SwRouteMail();
        }

#if defined(SW_CALL_BACK_ON_UNATTENDED_TRANSFER) || defined(SW_CALL_BACK_ON_RELEASE_HELD)
        if (SwCurrentCc->AuxState == SW_AUX_CALL_BACK
#ifdef SW_CALL_BACK_ON_UNATTENDED_TRANSFER
          || SwCurrentCc->AuxState == SW_AUX_UNATTENDED_TRANSFER
#endif
          )
        {
          SwCurrentCc->AuxState = SW_AUX_IDLE;
        }
#endif
      }
      else
      {
        FpSwRejectInd(SwOtherCc->ei, SW_RR_USER_BUSY);
        FpSwRejectInd(SwCurrentCc->ei, SW_RR_USER_BUSY);
#ifndef PROTOCOL_AVM_EXT
        SwFreeCc(SwOtherCc);
        SwFreeCc(SwCurrentCc);
#endif
      }
    }
    else
    {
      FpSwRejectInd(SwCurrentCc->ei, SW_RR_USER_BUSY);
#ifdef PROTOCOL_AVM_EXT
      if (SW_GET_EI_TID(SwCurrentCc->ei) != SW_EI_TASKID_UI) {
#endif
        SwFreeCc(SwCurrentCc);
#ifdef PROTOCOL_AVM_EXT
      }
#endif
    }
  }
}

/****************************************************************************
*  FUNCTION: SwReleaseReqHandler
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: FP_SW_RELEASE_req handler
****************************************************************************/
void SwReleaseReqHandler(void)
{
  ASSERT(SwCurrentCc->State == SW_CALL_PRESENT ||
    SwCurrentCc->State == SW_CALL_PROCEEDING ||
    SwCurrentCc->State == SW_ALERTING ||
    SwCurrentCc->State == SW_RINGBACK ||
    SwCurrentCc->State == SW_RELEASE_PENDING ||
    SwCurrentCc->State == SW_OVERLAP_SENDING ||
    SwCurrentCc->State == SW_CONNECT);

//  LogComment("ReleaseReq State: %d", SwCurrentCc->State);
  if (SwCurrentCc->State != SW_RELEASE_PENDING)
  {
    #if (SW_CALL_CONFERENCE_SUPPORT == TRUE)
    if (SwCurrentCc->ConfPtr)
    {
      SwOtherCc->State = SwCurrentCc->State = SW_RELEASE_PENDING;
      ((SwCallControlType *)(SwCurrentCc->ConfPtr->MasterHeldCcPtr))->AuxState = SW_AUX_IDLE;
      ((SwCallControlType *)(SwCurrentCc->ConfPtr->MasterInitCcPtr))->AuxState = SW_AUX_IDLE;
      SwDisconnectConf();
    }
    else
    #endif //(SW_CALL_CONFERENCE_SUPPORT == TRUE)
    {

#ifdef SW_CALL_BACK_ON_RELEASE_HELD
      if (SwCurrentCc->AuxState == SW_AUX_CALL_HELD &&
        !SwCountAuxIdleCcLinksFromCallerId(SwCurrentCc->CallerId))
      {
        FpSwRetrieveInd(SwOtherCc->ei);
        SwReleaseCfm(SwCurrentCc->ei);
        SwCurrentCc->State = SW_CALL_PRESENT;
        SwSetupIndCallBack();
        SwCurrentCc->AuxState = SW_AUX_RETRIVE_FOR_CALL_BACK;
        return;
      }
#endif
    }
    SwOtherCc->State = SwCurrentCc->State = SW_RELEASE_PENDING;
    // To fix bug cqdb200014320
    SwCurrentCc->AuxState = SwOtherCc->AuxState = SW_AUX_IDLE;

    SwRouteMail();
    // JJM concider held calls, held pending
  }
}

/****************************************************************************
*  FUNCTION: SwRejectReqHandler
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: FP_SW_REJECT_req handler
****************************************************************************/
void SwRejectReqHandler(void)
{
#ifdef SW_CALL_BACK_ON_UNATTENDED_TRANSFER
  if (SwCurrentCc->AuxState == SW_AUX_UNATTENDED_TRANSFER)
  {
    //Call back
    SwCallerIdType CallbackCallerId = SwCurrentCc->CallbackCallerId;

//    SwCurrentCc->CallbackCallerId = SW_CALLER_ID_MAX;
    //Swap
    SwCurrentCc = SwOtherCc;
    SwFreeCc(SwOtherCc);

    SwAllocCcAndMakeCallBack(CallbackCallerId);
    return;
  }
#endif
  #if (SW_CALL_CONFERENCE_SUPPORT == TRUE)
  if (SwCurrentCc->ConfPtr)
  {
    SwDisconnectConf();
  }
//  else
  #endif //(SW_CALL_CONFERENCE_SUPPORT == TRUE)
  {
  }
  SwRouteMail();
#ifdef SW_LOG_SUPPORT
  SwLogTerminateCall();
#endif
#ifdef PROTOCOL_AVM_EXT
  if (SW_GET_EI_TID(SwCurrentCc->ei) == SW_EI_TASKID_UI) {
#endif
    SwFreeCc(SwOtherCc);
    SwFreeCc(SwCurrentCc);
#ifdef PROTOCOL_AVM_EXT
  }
#endif
}

/****************************************************************************
*  FUNCTION: SwReleaseResHandler
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: FP_SW_RELEASE_res handler
****************************************************************************/
void SwReleaseResHandler(void)
{
  ASSERT(SwCurrentCc->State == SW_RELEASE_PENDING);
  SwRejectReqHandler();
}

/****************************************************************************
*  FUNCTION: BaseCtrlTaskInit
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: Switch Control task init function
****************************************************************************/
void SwitchCtrlTaskInit(void)
{
  uint8 i;
  for (i = 0; i < SW_GET_EI_TASKID_INDEX(SW_EI_TASKID_NONE); i++)
  {
    SwSubscriber[i].FirstCcPtr = NULL;
  }
#if defined(PCCOMPILE) || defined(SWITCH_DEBUG)
  ASSERT((FP_SW_CONNECT_ind == FP_SW_CONNECT_req + 1) &&
    (FP_SW_CC_INFO_ind == FP_SW_CC_INFO_req + 1) &&
    (FP_SW_IWU_INFO_ind == FP_SW_IWU_INFO_req + 1) &&
    (FP_SW_FACILITY_ind == FP_SW_FACILITY_req + 1) &&
    (FP_SW_REJECT_ind == FP_SW_REJECT_req + 1) &&
    (FP_SW_ALERT_ind == FP_SW_ALERT_req + 1) &&
    (FP_SW_SIGNAL_USER_ind == FP_SW_SIGNAL_USER_req + 1) &&
    (FP_SW_MULTIKEYPAD_ind == FP_SW_MULTIKEYPAD_req + 1) &&
    (FP_SW_MULTIDISPLAY_ind == FP_SW_MULTIDISPLAY_req + 1) &&
    (FP_SW_RELEASE_ind == FP_SW_RELEASE_req + 1) &&
    (FP_SW_RELEASE_cfm == FP_SW_RELEASE_res + 1) &&
    (FP_SW_SETUP_ACK_ind == FP_SW_SETUP_ACK_req + 1) &&
    (FP_SW_SETUP_ind == FP_SW_SETUP_req + 1)
    );
#endif
}

/****************************************************************************
*  FUNCTION: SwitchCtrlTask
*
*  INPUTS  : MailPtr
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: Switch Control task function
****************************************************************************/
void SwitchCtrlTask(uint8 *MailPtr)
{
  switch (SwMailPtr->Primitive)
  {
//  case FP_SW_SETUP_req:
//  case FP_SW_UNITDATA_req:
//  case FP_SW_REG_MODE_req:
//  case FP_SW_CALL_PAGEALL_req:
  case FP_SW_RELEASE_req:
  case FP_SW_RELEASE_res:
  case FP_SW_CC_INFO_req:
  case FP_SW_IWU_INFO_req:
  case FP_SW_MULTIKEYPAD_req:
  case FP_SW_MULTIDISPLAY_req:
  case FP_SW_CC_CALL_INFO_req:
  case FP_SW_CALL_MODIFY_req:
  case FP_SW_REJECT_req:
  case FP_SW_CONNECT_req:
  case FP_SW_CALL_PROC_req:
  case FP_SW_ALERT_req:
  case FP_SW_AUDIO_req:
  case FP_SW_AUDIO_RELEASE_req:
  case FP_SW_SIGNAL_USER_req:
  /*--- case FP_SW_FACILITY_req: ---*/
  case FP_SW_PROGRESS_req:
  case FP_SW_SETUP_ACK_req:
#if defined(CATIQ)
  case FP_SW_CODEC_req:
  case FP_SW_SERVICE_CHANGE_req:
#endif
  case FP_SW_SET_PCM_SLOT_req:
    ASSERT(SwMailPtr->Header.ei != SW_EI_NONE);
    SwIdentifyCcLinksFromEi(SwMailPtr->Header.ei);
    if (SwCurrentCc == NULL)
    {
      DEB_WARN( "[0x%02X]SwitchCtrlTask, no cc for primitive 0x%X\n",
                SwMailPtr->Header.ei, 
                SwMailPtr->Primitive );
//      LogComment("Not found");
      return;
    }
    break;
  }

  switch (SwMailPtr->Primitive)
  {
    case FP_SW_SETUP_req:
      SwSetupReqHandler();
      break;

    case FP_SW_CALL_PROC_req:
      SwCallProcReqHandler();
      break;

    case FP_SW_ALERT_req:
      SwAlertReqHandler();
      break;

    case FP_SW_CONNECT_req:
      SwConnectReqHandler();
      break;

    case FP_SW_SETUP_ACK_req:
      SwCurrentCc->State = SwOtherCc->State = SW_OVERLAP_SENDING;
    case FP_SW_SIGNAL_USER_req:
  //    ASSERT(SwCurrentCc->State == SW_RINGBACK ||
  //      SwCurrentCc->State == SW_RELEASE_PENDING);
      //fall through intended
    case FP_SW_MULTIDISPLAY_req:
    case FP_SW_MULTIKEYPAD_req:
    case FP_SW_CC_CALL_INFO_req:
    case FP_SW_PROGRESS_req:
      if ((SwCurrentCc->State != SW_RINGBACK) &&
          (SwCurrentCc->State != SW_ALERTING) &&
          (SwCurrentCc->State != SW_RELEASE_PENDING) &&
          (SwCurrentCc->State != SW_CONNECT) &&
          (SwCurrentCc->State != SW_OVERLAP_SENDING)) {
        DEB_ERR ("[0x%02X]SwitchCtrlTask, unexpected primitive 0x%X in state %u\n",
            SwMailPtr->Header.ei, SwMailPtr->Primitive, SwCurrentCc->State);
      }
      /* fall through */
    case FP_SW_IWU_INFO_req:
    case FP_SW_CC_INFO_req:
#if defined(CATIQ)
    case FP_SW_CODEC_req:
    case FP_SW_SERVICE_CHANGE_req:
#endif
    case FP_SW_SET_PCM_SLOT_req:
      if (SwCurrentCc->State != SW_RELEASE_PENDING)
      {
        SwRouteMail();
      }
      break;

    case FP_SW_FACILITY_req:
      {
        uint16 tmpLength;
        TaskIdentifier tmpOrgTask, tmpDestTask;

        os_GetMailInfo((MailType*) MailPtr, &tmpLength, &tmpOrgTask, &tmpDestTask );

        ((FpSwHeaderType *)MailPtr)->Primitive++;
        SendMail(PROTOCOLMAPTASK, tmpLength, MailPtr);
      }
      break;


    case FP_SW_REJECT_req:
      SwRejectReqHandler();
      break;
    case FP_SW_RELEASE_req:
      SwReleaseReqHandler();
      break;

    case FP_SW_RELEASE_res:
      SwReleaseResHandler();
      break;

    case FP_SW_AUDIO_req:
      FpSwAudioCfm(SwCurrentCc->ei, SwAuConnectAudio());
      break;

    case FP_SW_AUDIO_RELEASE_req:
      FpSwAudioCfm(SwCurrentCc->ei, TRUE);
      break;

#ifdef PROTOCOL_ESCAPE_TO_PROPRIETARY_IN_LOCATE_REQUEST
    case FP_SW_PROPRIETARY_ind:
      SwSendProprietaryInd(SwMailPtr->FpSwProprietaryInd.bLocalNo,
        SwMailPtr->FpSwProprietaryInd.bData, SwMailPtr->FpSwProprietaryInd.bLength);
      break;
#endif

  //  case FP_SW_CALL_PAGEALL_req:
    case FP_SW_REG_MODE_req:
    case FP_SW_CALL_MODIFY_req:
      break;

    case FP_SW_UNITDATA_req:
#if defined (SW_TASKID_CC) || defined(SW_IWU_WITHOUT_SUBIE_ENABLED)
      SwCcSendUnitDataReq(SwMailPtr->FpSwUnitDataReq.Length,
                          SwMailPtr->FpSwUnitDataReq.Discriminator,
                          SwMailPtr->FpSwUnitDataReq.Addr,
                          SwMailPtr->FpSwUnitDataReq.Info);
#endif
      break;

#ifdef SW_CALL_BACK_ON_UNATTENDED_TRANSFER
    case TIMEOUT:
      {
        uint8 i;
        boolean TimerRunning = FALSE;

        for (i = 0; i < SW_GET_EI_TASKID_INDEX(SW_EI_TASKID_NONE); i++)
        {
          SwCurrentCc = SwSubscriber[i].FirstCcPtr;
          while (SwCurrentCc != NULL)
          {
            if (SwCurrentCc->TimerTicks)
            {
              SwCurrentCc->TimerTicks--;
              if (SwCurrentCc->TimerTicks)
              {
                TimerRunning = TRUE;
              }
              else if (SwCurrentCc->AuxState == SW_AUX_UNATTENDED_TRANSFER)
              {
                //Call back
                SwCallControlType *tmpCcPtr = SwCurrentCc;
                SwCallerIdType CallbackCallerId = SwCurrentCc->CallbackCallerId;

                SwCurrentCc->CallbackCallerId = SW_CALLER_ID_MAX;
                //Swap
                SwCurrentCc = SwOtherCc;
                FpSwReleaseInd(SwOtherCc->ei, SW_RR_NORMAL);
                SwOtherCc->State = SW_RELEASE_PENDING;
                SwOtherCc->OtherCcPtr = NULL;
                SwOtherCc->AuxState = SW_AUX_IDLE;

                SwAllocCcAndMakeCallBack(CallbackCallerId);
                SwCurrentCc = tmpCcPtr;
              }
  //MP:SW_CALL_BACK_DURATIOM_TICKS nirgendwo definiert
  //#if (SW_CALL_BACK_DURATIOM_TICKS != 0)
  //            else if (SwCurrentCc->AuxState == SW_AUX_CALL_BACK)
  //            {
  //              FpSwReleaseInd(SwOtherCc->ei, SW_RR_NORMAL);
  //              SwOtherCc->State = SW_RELEASE_PENDING;
  //              FpSwReleaseInd(SwCurrentCc->ei, SW_RR_NORMAL);
  //              SwCurrentCc->State = SW_RELEASE_PENDING;
  //              SwCurrentCc->AuxState = SW_AUX_IDLE;
  //            }
  //#endif
            }
            SwCurrentCc = (SwCallControlType*)SwCurrentCc->NextCcPtr;
          }
        }
        if (TimerRunning)
        {
          StartTimer(SW_TIMER, SW_TICK_TIME);
        }
      }
      break;
#endif

    default:
      DEB_WARN ("[%u]SwitchCtrlTask, unhandled primitive: 0x%x\n",
        SwCurrentCc->ei, SwMailPtr->Primitive);
    case KEY_PRESS:
      break;
  }
}
