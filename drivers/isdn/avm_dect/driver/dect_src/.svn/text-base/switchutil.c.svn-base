/****************************************************************************
*  Program/file: BSSWUTIL.C
*
*  Copyright (C) by RTX TELECOM A/S, Denmark.
*  These computer program listings and specifications, are the property of
*  RTX TELECOM A/S, Denmark and shall not be reproduced or copied or used in
*  whole or in part without written permission from RTX TELECOM A/S, Denmark.
*
*  Programmer:
*
*  MODULE:
*  CONTROLLING DOCUMENT:
*  SYSTEM DEPENDENCIES:  None
*
*  DESCRIPTION:
****************************************************************************/

/****************************************************************************
* PVCS info
*****************************************************************************

$Author:   JJM  $
$Date:   08 Nov 2004 16:34:34  $
$Revision:   1.26  $
$Modtime:   08 Nov 2004 11:43:30  $
*/


/***********************************************************************\
*  Includes
\***********************************************************************/

// Mandatory includes
#include "driver/os_src/rtxdef.h"
#include "driver/os_src/projcfg.h"

// Kernel
#include "driver/os_src/kernel.h"

// Interfaces
//#include "driver/dect_src/iminigap.h"
// #include "driver/os_src/lay4msg.h"
#include "driver/dect_src/iswitchctrl.h"
//#include <modules/interfaces/lay4/lay4msg.h>
#include "driver/os_src/eeprom.h"
#include "driver/dect_src/swctrlcfg.h"
// local
//#include <modules/basectrl/bsswdata.h>
#include "driver/dect_src/switchctrl.h"
//#include <modules/basectrl/bsswse.h>
//#include <modules/basectrl/bsswcon.h>
//#include <modules/basectrl/bsswutil.h>
#include "driver/os_src/ipcm.h"
#include "driver/dect_src/ipcmdrv.h"

#include <linux/string.h>
#include <linux/slab.h>

#include "driver/os_src/dect_debug.h"

/***********************************************************************\
*  Variables & Constants
\***********************************************************************/



/***********************************************************************\
                       Private Utillity Implementation
\***********************************************************************/

/******************************************************************************
* Name   : SwAnyCallInUse
* Input  : non
* Return : TRUE if any call inuse;
*          FALSE if no calls inuse
*-----------------------------------------------------------------------------
* Usage  : Looks for any calls active.
******************************************************************************/
boolean SwAnyCallInUse(void)
{
/*  SwCallPtrType p;

  p=SwCallIterateInit();
  return(SwCallIterateNext(&p));*/
  return FALSE;
}
/****************************************************************************
* Name   : SwConGetClientTask

* Input  :
*---------------------------------------------------------------------------
* Usage  :
****************************************************************************/
TaskIdentifier SwGetClientTask(SwCallEIType ei)
{
  uint8 i;

  if (ei==SW_EI_NONE)
  {
     return(RECEIVER_NOT_DEFINED_TASK);
  }

  i= SW_GET_EI_TASKID_INDEX(ei);
  return(SwCfgClientTaskTbl[i]);
}


/******************************************************************************
* Name  : SwKeyStrNullStrip
*-----------------------------------------------------------------------------
* Usage : Strips any trailing NULL key's
******************************************************************************/
/*void
SwKeyStrNullStrip(uint8 *length, uint8 *pData)
{
  if (*length>0)
  {
    pData+=*length-1;
    while ((*pData==KEYPAD_NULL)&&(*length>0))
    {
      pData--;
      *length=*length-1;
    }
  }
}*/


/****************************************************************************
* Name    :
* Input   :
*---------------------------------------------------------------------------
* Usage   :
****************************************************************************/
/*void FpSwInfoInd(SwCallEIType ei, SwInfoCodeType Code, SwCallerIdType CallerId)
{
  FpSwInfoIndType *pMail;

  pMail = (FpSwInfoIndType*) AllocateMailPacket(SwGetClientTask(ei), sizeof(FpSwInfoIndType));
  pMail->Primitive                   = FP_SW_INFO_ind;
  pMail->ei                          = ei;
  pMail->Code                        = Code;
  pMail->Data.NewOtherParty.CallerId = CallerId;
  DeliverMail((uint8*)pMail);
}*/

#ifdef PROTOCOL_ESCAPE_TO_PROPRIETARY_IN_LOCATE_REQUEST
/****************************************************************************
*  FUNCTION: SwSendProprietaryInd
*
*  INPUTS  :
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION:
****************************************************************************/
void SwSendProprietaryInd(uint8 bLocalNo, uint8 *Info, uint8 nSize)
{
  FpSwProprietaryIndType *p;
  uint8 i;

  p = (FpSwProprietaryIndType*)Alloc((uint8)(OFFSETOF(FpSwProprietaryIndType, bData)+nSize));

  p->PrimitiveIdentifier = FP_SW_PROPRIETARY_ind;
  p->bLocalNo = bLocalNo;
  p->bLength = nSize;

  if (nSize)
  {
    memcpy(&p->bData, Info, nSize);
  }

  i=0;
  while (SwCfgProprietaryTbl[i] != NO_TASK)
  {
    SendMail(SwCfgProprietaryTbl[i++],
              (uint16)(OFFSETOF(FpSwProprietaryIndType, bData)+nSize),
              (uint8*)p);
  }

  Free(p);
}
#endif


/****************************************************************************
*                     Public utillity Implementation                        *
****************************************************************************/

#ifdef SW_CALL_BACK_ON_RELEASE_HELD
/****************************************************************************
*  FUNCTION: SwSetup
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION:
****************************************************************************/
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
  uint8 *Data
  )
{
  FpSwSetupReqType *pMail;
  pMail = (FpSwSetupReqType*)AllocateMailPacket(
    (TaskIdentifier)(SetupType == SW_SETUP_REQ_TYPE ? BASECTRL_TASK : SwGetClientTask(ei)),
    (uint16)(sizeof(FpSwSetupReqType) + IwuLength + MultikeypadLength + ClipLength - 1)
#if defined(CATIQ)
    + sizeof( codec_list_capabilities )
#endif
    );
  pMail->Primitive = SetupType == SW_SETUP_REQ_TYPE ? FP_SW_SETUP_req : FP_SW_SETUP_ind;
//#ifndef SW_NO_CALL_TYPE
  pMail->CallType = CallType; //(Cfg & 0xfe) >> 1;
//#endif
  pMail->DstCallerId = DstCallerId;
  pMail->Signal = Signal;
  pMail->ei = ei;
  pMail->IwuLength = IwuLength;
  pMail->MultikeypadLength = MultikeypadLength;
  pMail->ClipLength = ClipLength;
#if defined(CATIQ)
  pMail->codec_list_capabilities = codec_list_capabilities;
  pMail->callId = CallId;
  pMail->lineId = LineId;
#endif
  if (Data != NULL)
  {
    memcpy(pMail->Data, Data, IwuLength + MultikeypadLength + ClipLength);
  }
  pMail->SrcCallerId = SrcCallerId;
  DeliverMail((uint8*)pMail);
}

/****************************************************************************
*  FUNCTION: FpSwSetupReq
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION:
****************************************************************************/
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
  uint8 *Data)
{
  SwSetup(SW_SETUP_REQ_TYPE, ei,
//#ifndef SW_NO_CALL_TYPE
    CallType,
//#endif
    DstCallerId, SrcCallerId, Signal, IwuLength,
    MultikeypadLength, ClipLength, 
#if defined(CATIQ)
    codec_list_capabilities,
    CallId,
    LineId,
#endif
    Data);
}

#else
/****************************************************************************
*  FUNCTION: SwSetupReq
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION:
****************************************************************************/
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
  uint8 *Data)
{
  FpSwSetupReqType *pMail;
  pMail = (FpSwSetupReqType*) AllocateMailPacket(BASECTRL_TASK,
    (uint16) (sizeof(FpSwSetupReqType) + IwuLength + MultikeypadLength + ClipLength - 1) + sizeof( codec_list_capabilities ));
  pMail->Primitive = FP_SW_SETUP_req;
//#ifndef SW_NO_CALL_TYPE
  pMail->CallType = CallType; //(Cfg & 0xfe) >> 1;
//#endif
  pMail->DstCallerId = DstCallerId;
  pMail->Signal = Signal;
  pMail->ei = ei;
  pMail->IwuLength = IwuLength;
  pMail->MultikeypadLength = MultikeypadLength;
  pMail->ClipLength = ClipLength;
  pMail->lineId = LineId;
  pMail->callId = CallId;
  if (Data != NULL)
  {
    memcpy(pMail->Data, Data, IwuLength + MultikeypadLength + ClipLength);
  }
  pMail->SrcCallerId = SrcCallerId;
  DeliverMail((uint8*)pMail);
}
#endif

#ifdef CATIQ
/****************************************************************************
*  FUNCTION: FpSwAlert
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: sends the ALERT to BASECTRL
****************************************************************************/
void FpSwAlert( SwCallEIType ei,
                uint8        codec_in_use)
{
    FpSwAlertType *pAlertMail;

    pAlertMail = ( FpSwAlertType *)AllocateMailPacket( BASECTRL_TASK, sizeof( FpSwAlertType));
    pAlertMail->Primitive    = FP_SW_ALERT_req;
    pAlertMail->ei           = ei;
    pAlertMail->codec_in_use = codec_in_use;
    DeliverMail( ( uint8 *)pAlertMail);
}

/****************************************************************************
*  FUNCTION: FpSwConnect
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: sends the CONNECT to BASECTRL
****************************************************************************/
void FpSwConnect( SwCallEIType ei,
                  uint8        codec_in_use)
{
    FpSwConnectType *pConnectMail;

    pConnectMail = ( FpSwConnectType *)AllocateMailPacket( BASECTRL_TASK, sizeof( FpSwConnectType));
    pConnectMail->Primitive    = FP_SW_CONNECT_req;
    pConnectMail->ei           = ei;
    pConnectMail->codec_in_use = codec_in_use;
    DeliverMail( ( uint8 *)pConnectMail);
}
#endif

/****************************************************************************
*  FUNCTION: FpSwSendUnitDataReq
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION:
****************************************************************************/
void FpSwSendUnitDataReq(uint8 Length, uint8 *Data)
{
  FpSwUnitDataReqType *pMail;

  pMail = (FpSwUnitDataReqType*)AllocateMailPacket(BASECTRL_TASK, (uint16)(OFFSETOF(FpSwUnitDataReqType, Info)+Length) );
  pMail->Primitive = FP_SW_UNITDATA_req;
  pMail->Length    = Length;
  if ( Length )
  {
    memcpy(pMail->Info, Data, Length);
  }
  DeliverMail( (uint8*)pMail );
}

/****************************************************************************
* Name   : SwSendIwuToIwuReq
*---------------------------------------------------------------------------
* Usage  : Sends a IWU-TO-IWU packet to the switch-control.
* Note   : Public function
****************************************************************************/
void
SwSendIwuToIwuReq(SwCallEIType ei, uint8 Mode, uint16 Emc, uint8 nIwuLen, uint8 *pIwuPacket)
{
  uint8 n;
  FpSwIwuToIwuReqType *pMail;

  n=sizeof(FpSwIwuToIwuReqType)-1+nIwuLen;

  pMail=(FpSwIwuToIwuReqType *) AllocateMailPacket(BASECTRL_TASK,n);
  if (Mode == 0) {
    pMail->Primitive=FP_SW_CC_INFO_req;
  } else if (Mode == 2) {
    pMail->Primitive=FP_SW_FACILITY_req;
  } else if (Mode == 3) {
    pMail->Primitive=FP_SW_IWU_INFO_req;
  }
  pMail->ei=ei;
  pMail->Length=nIwuLen;
  pMail->Emc = Emc;
  pMail->Mode = Mode;
  memcpy(pMail->IwuData,pIwuPacket,nIwuLen);
  DeliverMail((uint8*)pMail);
}



/****************************************************************************
*  FUNCTION:<FUNCNAME>
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION:
****************************************************************************/
uint8 *iwuseek_GetIwuIe(uint8 IwuIe, uint8 *StartPtr, uint16 IwuLength)
{
  uint8 *EndPtr;
  uint8 LengthOfInfo;

  EndPtr = (StartPtr + IwuLength);

  while ((StartPtr != NULL) && (((IwuIeHeaderType*)StartPtr)->Id != IwuIe))
  {
    LengthOfInfo = ((IwuIeHeaderType*)StartPtr)->Length;
    StartPtr     = StartPtr + sizeof(IwuIeHeaderType) + LengthOfInfo;

    // check if all IE has been checked
    if (StartPtr >= EndPtr)
    {
       StartPtr = NULL;
    }
  }
  return (StartPtr);
}

/****************************************************************************
*  FUNCTION:<FUNCNAME>
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION:
****************************************************************************/
void FpSwSendMultiKeyPadReq(SwCallEIType ei, uint8 MultiKeyPadLength, uint8 *MultiKeyPadData)
{
  FpSwMultiKeyPadReqType *pMail;

  pMail = (FpSwMultiKeyPadReqType*)AllocateMailPacket(BASECTRL_TASK, (uint16)(OFFSETOF(FpSwMultiKeyPadReqType, KeyPadInfo)+MultiKeyPadLength));

  pMail->Primitive = FP_SW_MULTIKEYPAD_req;
  pMail->ei = ei;
  pMail->InfoLength = MultiKeyPadLength;
  if ( MultiKeyPadLength )
  {
    memcpy(pMail->KeyPadInfo, MultiKeyPadData, MultiKeyPadLength);
  }
  DeliverMail((uint8*)pMail);
}

/****************************************************************************
*  FUNCTION: SwBuildAndAppendIwuPacket
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS :
*
*  DESCRIPTION:
****************************************************************************/
#ifdef HEAP_SUPPORT_REALLOC
uint8 *SwBuildAndAppendIwuPacket(uint8 IwuPacketLength, uint8 *IwuPacket,
  IwuIeType IwuIe, uint8 IwuSubIe, uint8 InLength, uint8 *Data, uint8 *Length)
{
  uint8 *IwuPacketIndex;

  if (iwuseek_GetIwuIe(IwuIe, IwuPacket, IwuPacketLength) == NULL)
  {
    *Length = sizeof(IwuIePacketType) - 1 + sizeof(IwuSubIePacketType) - 1
      + InLength + IwuPacketLength;

    if (IwuPacket == NULL)
    {
      IwuPacket = Alloc(*Length);
    }
    else
    {
      IwuPacket = Realloc(IwuPacket, *Length);
    }
    IwuPacketIndex = &IwuPacket[IwuPacketLength];

    ((IwuIePacketType*)IwuPacketIndex)->Length = InLength + sizeof(IwuSubIePacketType) - 1;
    ((IwuIePacketType*)IwuPacketIndex)->Id = IwuIe;
    IwuPacketIndex += sizeof(IwuIePacketType) - 1;
  }
  else
  {
    IwuIePacketType *IwuPtr;

    *Length = sizeof(IwuSubIePacketType) - 1
      + InLength + IwuPacketLength;

    IwuPacket = Realloc(IwuPacket, *Length);

    IwuPtr = (IwuIePacketType *)iwuseek_GetIwuIe(IwuIe, IwuPacket, IwuPacketLength);

    if (&IwuPacket[IwuPacketLength] != &IwuPtr->Data[IwuPtr->Length])
    {
      memmove(&IwuPtr->Data[IwuPtr->Length] + sizeof(IwuSubIePacketType) - 1 + InLength,
        &IwuPtr->Data[IwuPtr->Length], &IwuPacket[IwuPacketLength] - &IwuPtr->Data[IwuPtr->Length]);
    }
    IwuPacketIndex = &IwuPtr->Data[IwuPtr->Length];

    IwuPtr->Length += sizeof(IwuSubIePacketType) - 1 + InLength;
  }



  ((IwuSubIePacketType*)IwuPacketIndex)->Length = InLength;
  ((IwuSubIePacketType*)IwuPacketIndex)->Id = IwuSubIe;
  IwuPacketIndex += sizeof(IwuSubIePacketType) - 1;
  if (InLength)
  {
    memcpy(IwuPacketIndex, Data, InLength);
  }


  return IwuPacket;
}
#endif

/****************************************************************************
*  FUNCTION: SwBuildAndAppendIwuPacket
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS :
*
*  DESCRIPTION:
****************************************************************************/
#if defined(HEAP_SUPPORT_REALLOC) && defined(SW_IWU_WITHOUT_SUBIE_ENABLED)
uint8 *SwBuildAndAppendIwuWithoutSubIePacket(uint8 IwuPacketLength, uint8 *IwuPacket,
  IwuIeType IwuIe, uint8 InLength, uint8 *Data, uint8 *Length)
{
  uint8 *IwuPacketIndex;

//  if (iwuseek_GetIwuIe(IwuIe, IwuPacket, IwuPacketLength) == NULL)
  {
    *Length = sizeof(IwuIePacketType) - 1 + InLength + IwuPacketLength;

    if (IwuPacket == NULL)
    {
      IwuPacket = Alloc(*Length);
    }
    else
    {
      IwuPacket = Realloc(IwuPacket, *Length);
    }
    IwuPacketIndex = &IwuPacket[IwuPacketLength];

    ((IwuIePacketType*)IwuPacketIndex)->Length = InLength;
    ((IwuIePacketType*)IwuPacketIndex)->Id = IwuIe;
    IwuPacketIndex += sizeof(IwuIePacketType) - 1;
  }

  if (InLength)
  {
    memcpy(IwuPacketIndex, Data, InLength);
  }

  return IwuPacket;
}
#endif

/****************************************************************************
*  FUNCTION: FpSwAllocAndBuildIwuPacket
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS :
*
*  DESCRIPTION:
****************************************************************************/
#ifdef undef
uint8 *FpSwAllocAndBuildIwuPacket(IwuIeType IwuIe, uint8 IwuSubIe ,uint8 InLength, uint8 *Data, uint8 *Length)
{
#ifdef HEAP_SUPPORT_REALLOC
  return SwBuildAndAppendIwuPacket(0, NULL, IwuIe, IwuSubIe, InLength, Data, Length);
#else
  uint8 *IwuPacket;
  uint8 *IwuPacketIndex;

  *Length = sizeof(IwuIePacketType) - 1 + sizeof(IwuSubIePacketType) - 1
    + InLength;

  IwuPacketIndex = IwuPacket = Alloc(*Length);

  ((IwuIePacketType*)IwuPacketIndex)->Length = InLength + sizeof(IwuSubIePacketType) - 1;
  ((IwuIePacketType*)IwuPacketIndex)->Id = IwuIe;
  IwuPacketIndex += sizeof(IwuIePacketType) - 1;

  ((IwuSubIePacketType*)IwuPacketIndex)->Length = InLength;
  ((IwuSubIePacketType*)IwuPacketIndex)->Id = IwuSubIe;
  IwuPacketIndex += sizeof(IwuSubIePacketType) - 1;
  if (InLength)
  {
    memcpy(IwuPacketIndex, Data, InLength);
  }


  return IwuPacket;
#endif
}
#endif
/****************************************************************************
*  FUNCTION: FpSwSendIwuPacket
*
*  INPUTS  : ei,DataLength, DataPtr, IwuIe, IwuSubIe
*  OUTPUTS :
*  RETURNS :
*
*  DESCRIPTION: Sends iwu packet
****************************************************************************/
#ifdef undef
void FpSwSendIwuPacket(SwCallEIType ei, IwuIeType IwuIe, uint8 IwuSubIe ,uint8 DataLength, uint8 *DataPtr)
{
  uint8 PacketLength;
  uint8 *IwuPacket = FpSwAllocAndBuildIwuPacket(IwuIe, IwuSubIe, DataLength, DataPtr, &PacketLength);

  SwSendIwuToIwuReq(ei, PacketLength, IwuPacket);

  Free(IwuPacket);
}
#endif

/****************************************************************************
*  FUNCTION: SwCcSendUnitDataReq
*
*  INPUTS  :
*  OUTPUTS :
*  RETURNS :
*
*  DESCRIPTION:
****************************************************************************/
#ifdef SW_UNIT_DATA_TO_ALL
void SwCcSendUnitDataReq(uint8 nLen, uint8 Discriminator, uint16 Addr, uint8 *pUnitData)
{
  FpSwUnitDataIndType *pMail;
  uint8 i;

  pMail = (FpSwUnitDataIndType*)Alloc((uint8)(sizeof(FpSwUnitDataIndType) + nLen - 1));

  pMail->Primitive = FP_SW_UNITDATA_ind;
  pMail->Length=nLen;
  pMail->Discriminator = Discriminator;
  pMail->Addr = Addr;
  memcpy(pMail->Info,pUnitData,nLen);

  for (i = 0; i < SW_GET_EI_TASKID_INDEX(SW_EI_TASKID_NONE); i++)
  {
    SendMail(SwCfgClientTaskTbl[i],(uint8)(sizeof(FpSwUnitDataIndType) + nLen - 1), (uint8*)pMail);
  }

  Free(pMail);
}

#elif defined(SW_TASKID_CC)

void SwCcSendUnitDataReq(uint8 nLen, uint8 Discriminator, uint16 Addr, uint8 *pUnitData)
{
  FpSwUnitDataIndType *pMail;

  pMail = (FpSwUnitDataIndType *)AllocateMailPacket(SW_TASKID_CC, (uint8)(sizeof(FpSwUnitDataIndType)+nLen-1));

  pMail->Primitive = FP_SW_UNITDATA_ind;
  pMail->Length=nLen;
  pMail->Discriminator = Discriminator;
  pMail->Addr = Addr;
  memcpy(pMail->Info,pUnitData,nLen);

  DeliverMail((uint8*)pMail);
}
#endif

