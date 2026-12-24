/****************************************************************************
*  Program/file: CCFP.C
*
*  Copyright (C) by RTX TELECOM A/S, Denmark.
*  These computer program listings and specifications, are the property of
*  RTX TELECOM A/S, Denmark and shall not be reproduced or copied or used in
*  whole or in part without written permission from RTX TELECOM A/S, Denmark.
*
*  Programmer: RTX
*
*  MODULE: MM
*  CONTROLLING DOCUMENT: EN 300 175-5 v1.4.2 and EN 300 444 v1.3.2
*  SYSTEM DEPENDENCIES:
*
*
*  DESCRIPTION: CC in FP
*
****************************************************************************/

/****************************************************************************
* PVCS info
*****************************************************************************

$Author:   LHJ1  $
$Date:   02 Jul 2004 13:58:52  $
$Revision:   1.43  $
$Modtime:   02 Jul 2004 13:57:14  $
*/


#include <linux/string.h>
#include <linux/slab.h>

#include "driver/os_src/rtxdef.h"
#include "driver/os_src/projcfg.h"

// Kernel
#include "driver/os_src/kernel.h"

// Interfaces
#include "driver/os_src/eeprom.h"

// MiniGap interface
#include "driver/dect_src/iinfoele.h"
#include "driver/dect_src/iminigap.h"
#include "driver/dect_src/prot_int_fp.h"


#include "driver/dect_src/ccfp.h"
#include "driver/dect_src/fp_dlc.h"
#ifdef PROTOCOL_MULTI_BEARER
   #include <modules/dect/minigap/macfp_multibearer/fp_csf.h>
#else
   #include "driver/dect_src/fp_csf.h"
#endif

#include "driver/dect_src/infoseek.h"

#if defined(PROTOCOL_SWISSVOICE_COMPATIBLE)
#include "driver/dect_src/sv_acip_types.h"
#include "driver/dect_src/sv_aciplb.h"
#endif
#include "driver/dect_src/api_fp.h"
#include "driver/os_src/ipcm.h"
#include "driver/dect_src/ipcmdrv.h"

#include "driver/os_src/linux_debug.h"

#include "driver/os_src/dect_debug.h"


// Default use BASECTRL_TASK as BASECTRL_PROTOCOL_CLIENT
#ifndef BASECTRL_PROTOCOL_CLIENT
#define BASECTRL_PROTOCOL_CLIENT   BASECTRL_TASK
#endif

uint8 XDATA DisableAuthentication = 0;
static uint8 MapLinkNo;

CcLinkType XDATA CcLink[PROJCFG_FP_CC_INSTANCES];
//uint8 xdata bLinkNo;   // The actual routning number
//uint8 * xdata MailPtr;


extern uint8 XDATA * DATA GlobalXdataPtr;
extern uint8 DATA GlobalVar1;
extern uint8 DATA GlobalVar2;

//#define FpMmDataPtr   ((FpMmInstanceType XDATA*) GlobalXdataPtr)
#define bLinkNo  GlobalVar1
//#define bTi    GlobalVar2

uint8 XDATA fStartEncryption[PROJCFG_FP_CC_INSTANCES];

extern uint8 lastEcoLevelFromStub;

void ClearCcState(void);
void FpCcReleaseLinkReq(uint16 Line);
void FpCcRejectSetup (uint16 Line, uint8 Reason);

uint8 Tbr22Check(void)
{
   return EepromReadByte(EEPROM_TBR_22);
}



void StartUserAuthentication(void)
{
   #if !defined(GIGASET_TEST)
      if(Tbr22Check() == 0)
      {
         if(fStartEncryption[bLinkNo] == 1)
         {
            #ifdef PROTOCOL_NO_LOCATION_ON_SERVICE
            if(CcLink[bLinkNo].fNoAuthOnService == 0)
            #endif
            {
               #ifdef PROTOCOL_NO_LOCATION_ON_SERVICE
                  CcLink[bLinkNo].fNoAuthOnService = 0;
               #endif
                
               if ( CcLink[bLinkNo].delayAuthOnService)
               {
                   CcLink[bLinkNo].delayAuthOnService = 0;
                   StartTimer( ( uint8)( FP_CC_TIMER_0 + bLinkNo), CC_DELAYED_AUTH_TIMER_VALUE);
               }
               else
               {

                   #ifdef PROTOCOL_DOUBLE_SLOT
                   if(CcLink[bLinkNo].LoopbackConnection == 0)
                   #endif
                   {
                      uint8 TmpLinkNo = bLinkNo;

#if defined(PROTOCOL_SWISSVOICE_COMPATIBLE)
                      if (!TmpLinkNo) {
                        TmpLinkNo = MapLinkNo;
                      }
#endif
                      SendMailP3(FP_MM_TASK, FP_MNMM_PP_AUTHENTICATE_UAK_REQ, 
                        bLinkNo, TmpLinkNo ? (TmpLinkNo-1) : TmpLinkNo, FP_CC_TASK);
                      if ( bFixedPartCap[3] & 0x04)
                          StartTimer( ( uint8)( FP_CC_TIMER_CC07_0 + bLinkNo), CC07_TIMER_VALUE);
                   }
               }
            }
         }
      }
   #endif
}


#ifdef PROTOCOL_SUBSTITUTE_LAST_SUBSCRIPTION
uint8 ccfp_IsCcIdle(uint8 bLinkNo)
{
   if(CcLink[bLinkNo].bCcState == ST_NULL)
   {
      return TRUE;
   }
   else
   {
      return FALSE;
   }
}
#endif

/******************************************************************************
******************************************************************************/
uint8 CcMapPortIdToLinkNo (uint8 *PortId)
{
  uint8 link_no;
  uint8 bTmpIpuiArr[5];

  for (link_no = 0; link_no < 6; link_no++) {
    EepromRead ((uint16) (EEPROM_IPUI_1 + 5 * link_no), 5, bTmpIpuiArr);
    if (!memcmp (bTmpIpuiArr, ((IePortableIdentityIpuiType*) PortId)->bIpui, 5)) {
      return link_no + 1;
    }
  }
  return 0;
}

/******************************************************************************
* Name       : CcTransferPacket                                               *
* Input      :                                                                *
* Output     :                                                                *
* Modifies   :                                                                *
*-----------------------------------------------------------------------------*
* Description: CC handling packet                                             *
******************************************************************************/
void SendPacketToLce(uint8 bMessageType, uint8 bLength, uint8 *bDataPtr)
{
   FpLceNwlDataType* NewMailPtr;

   NewMailPtr = (FpLceNwlDataType*) AllocateMailPacket(FP_DLC_LCE_TASK, 
       (uint16) (sizeof(FpLceNwlDataType) - 1 + bLength));
   NewMailPtr->PrimitiveIdentifier = FP_CC_DATA_REQ;
   NewMailPtr->bLength = (uint8) (2 + bLength);
   NewMailPtr->bInstance = bLinkNo;
   if (bMessageType == CC_FACILITY) {
     if ((CcLink[bLinkNo].bCcState == ST_NULL) && 
         (DlGetHandsetNo (0) == bLinkNo)) {
       NewMailPtr->bInstance = 0;   /* use any open MM 0 connection from AccessRightsReq or Locate */
     }
     /* assume CC_FACILITY only used for connectionless NWK layer transactions */
     /* if ever used for connection oriented transactions: change this */
     NewMailPtr->bTI_PD = (uint8) (PROT_DIS_CC | (0x06<<4));
     DEB_TRC ("[%u]SendPacketToLce, state: %u, inst: %u\n",
         bLinkNo, CcLink[bLinkNo].bCcState, NewMailPtr->bInstance);
   } else {
     NewMailPtr->bTI_PD = (uint8) (PROT_DIS_CC | CcLink[bLinkNo].bCcTransId);
   }
   NewMailPtr->bMessageType = bMessageType;
   if(bLength > 0)
   {
      // No data copied if bPacketLength = 0
      memcpy(NewMailPtr->InformationElements, bDataPtr, bLength);
   }
   /*--- DUMP_BUF( "FP_CC_DATA_REQ", &NewMailPtr->bMessageType, bLength + 1 ); ---*/
   DeliverMail((uint8*) NewMailPtr);
}

uint8 MnccMessage2CcMessage (uint16 MnccMessage)
{
   uint8 bMessageType = 0;

   /* DEB_TRC( "{%s} 0x%02x\n", __func__, MnccMessage ); */

   switch (MnccMessage)
   {
      case FP_MNCC_SETUP_REQ:
         bMessageType = CC_SETUP;
         break;
      case FP_MNCC_SETUP_ACK_REQ:
         bMessageType = CC_SETUP_ACK;
         break;
      case FP_MNCC_FACILITY_REQ:
         bMessageType = CC_FACILITY;
         break;
      case FP_MNCC_INFO_REQ:
         bMessageType = CC_INFO;
         break;
      case FP_MNCC_IWU_INFO_REQ:
         bMessageType = CC_IWU_INFO;
         break;
      case FP_MNCC_ALERT_REQ:
         bMessageType = CC_ALERTING;
         break;
      case FP_MNCC_CONNECT_REQ:
         bMessageType = CC_CONNECT;
         break;
      case FP_MNCC_CALL_PROC_REQ:
         bMessageType = CC_CALL_PROC;
         break;
      case FP_MNCC_CONNECT_ACK_REQ:
         bMessageType = CC_CONNECT_ACK;
         break;
      case FP_MNCC_HOLD_ACK_RES:
         bMessageType = CC_HOLD_ACK;
         break;
      case FP_MNCC_HOLD_REJECT_RES:
         bMessageType = CC_HOLD_REJ;
         break;
      case FP_MNCC_RETRIEVE_ACK_RES:
         bMessageType = CC_RETRIEVE_ACK;
         break;
      case FP_MNCC_RETRIEVE_REJECT_RES:
         bMessageType = CC_RETRIEVE_REJ;
         break;
      case FP_MNCC_RELEASE_REQ:
         bMessageType = CC_RELEASE;
         break;
      case FP_MNCC_RELEASE_RES:
      case FP_MNCC_REJECT_REQ:
         bMessageType = CC_RELEASE_COM;
         break;
#ifdef CATIQ
      case FP_MNCC_SERVICE_CHANGE:
         bMessageType = CC_SERVICE_CHANGE;
         break;
      case FP_MNCC_SERVICE_ACCEPT:
         bMessageType = CC_SERVICE_ACCEPT;
         break;
      case FP_MNCC_SERVICE_REJECT:
         bMessageType = CC_SERVICE_REJECT;
         break;
#endif
   }
   return bMessageType;
}

void HandleGeneralMnccMessage(void)
{
   uint8 bMessageType = 0;

   bMessageType = MnccMessage2CcMessage (((recDataType*) MailPtr)->PrimitiveIdentifier);
   if (bMessageType) {
     SendPacketToLce(bMessageType, ((FpMnccGeneralDataType*) MailPtr)->bPacketLength, 
         ((FpMnccGeneralDataType*) MailPtr)->bData);
   }
#if !defined(NDEBUG)
   else 
       DEB_TRC( "{%s} invalid message type\n", __func__ );
#endif
}

#include "driver/dect_src/switchctrl.h"

/******************************************************************************
* Name       : MnccTransferPacket                                             *
* Input      :                                                                *
* Output     :                                                                *
* Modifies   :                                                                *
*-----------------------------------------------------------------------------*
* Description: Handling Mncc packet                                           *
******************************************************************************/
void SendPacketToCc(PrimitiveType Primitive, uint8 bLength, uint8 *bDataPtr)
{
   FpMnccGeneralDataType* NewMailPtr;

   NewMailPtr = (FpMnccGeneralDataType*) AllocateMailPacket(BASECTRL_PROTOCOL_CLIENT, 
       (uint16) (sizeof(FpMnccGeneralDataType) - 1 + bLength));
   NewMailPtr->PrimitiveIdentifier = Primitive;
   if (!bLinkNo) {
     NewMailPtr->bLocalNo = MapLinkNo;
   } else {
     NewMailPtr->bLocalNo = bLinkNo;
   }
   if (!NewMailPtr->bLocalNo && (Primitive == FP_MNCC_FACILITY_IND)) {
     NewMailPtr->bLocalNo = DlGetHandsetNo (0);
   }
   NewMailPtr->bPacketLength = bLength;
   if(bLength > 0)
   {
      // No data copied if bLength = 0
      memcpy(NewMailPtr->bData, bDataPtr, bLength);
   }
   /*--- DEB_TRC( "{%s} bPacketLength:%d ei:%d \n", __func__, NewMailPtr->bPacketLength, ( ( FpSwMailType *)NewMailPtr)->Header.ei); ---*/
   DeliverMail( ( uint8 *)NewMailPtr);
}

void HandleGeneralCcMessage(void)
{
   PrimitiveType Primitive = 0;

   switch(((FpLceNwlDataType*) MailPtr)->bMessageType)
   {
      case CC_SETUP:
         Primitive = FP_MNCC_SETUP_IND;
         break;
      case CC_INFO:
         Primitive = FP_MNCC_INFO_IND;
         break;
      case CC_RELEASE:
         Primitive = FP_MNCC_RELEASE_IND;
         break;
      case CC_IWU_INFO:
         Primitive = FP_MNCC_IWU_INFO_IND;
         break;
      case CC_FACILITY:
         Primitive = FP_MNCC_FACILITY_IND;
         break;
      case CC_HOLD:
         Primitive = FP_MNCC_HOLD_IND;
         break;
      case CC_RETRIEVE:
         Primitive = FP_MNCC_RETRIEVE_IND;
         break;
      case CC_ALERTING:
         Primitive = FP_MNCC_ALERT_IND;
         break;
      case CC_CONNECT:
         Primitive = FP_MNCC_CONNECT_IND;
         break;
#ifdef CATIQ
      case CC_SERVICE_CHANGE:
         Primitive = FP_MNCC_SERVICE_CHANGE;
         break;
      case CC_SERVICE_ACCEPT:
         Primitive = FP_MNCC_SERVICE_ACCEPT;
         break;
      case CC_SERVICE_REJECT:
         Primitive = FP_MNCC_SERVICE_REJECT;
         break;
#endif
   }

   if (Primitive) {
     SendPacketToCc(Primitive, (uint8) (((FpLceNwlDataType*) MailPtr)->bLength - 2), 
         ((FpLceNwlDataType*) MailPtr)->InformationElements);
   }
}

/******************************************************************************
******************************************************************************/
void FpCcCompleteWaitForAuth (void)
{
  if (CcLink[bLinkNo].bCcState == ST_CALL_INITIATE_WAIT_FOR_AUTH) {
    if (CcLink[bLinkNo].DelayedIEData) {
      CcLink[bLinkNo].bCcState = ST_CALL_INITIATED;
      SendPacketToCc (FP_MNCC_SETUP_IND, 
          CcLink[bLinkNo].DelayedIELength, 
          CcLink[bLinkNo].DelayedIEData);
    } else {
      FpCcRejectSetup (__LINE__, 0);
    }
  }
  if (CcLink[bLinkNo].DelayedIEData) {
    Free (CcLink[bLinkNo].DelayedIEData);
    CcLink[bLinkNo].DelayedIEData = NULL;
  }
  CcLink[bLinkNo].DelayedIELength = 0;
}

#ifdef PCCOMPILE
static void reject(uint32 Line)
{
//   uint8 temp;

   LogComment("reject is called %x %d, state %d\n", bLinkNo, Line, CcLink[bLinkNo].bCcState);

   //default function which must reject the link to the peer
   #ifndef PROM
      printf("reject is called %x %d, state %d\n", bLinkNo, Line, CcLink[bLinkNo].bCcState);
   #endif
   //run_time_error(temp);
}
#endif


/******************************************************************************
* Name       : CommonMnccReleaseReject                                        *
* Input      :                                                                *
* Output     :                                                                *
* Modifies   :                                                                *
*-----------------------------------------------------------------------------*
* Description: Common call procedure                                          *
******************************************************************************/
void CommonMnccReleaseReject(void)
{
   HandleGeneralMnccMessage();

   FpCcReleaseLinkReq(__LINE__);
}

/******************************************************************************
* Name       : CommonMnccRelease                                              *
* Input      :                                                                *
* Output     :                                                                *
* Modifies   :                                                                *
*-----------------------------------------------------------------------------*
* Description: Common call procedure                                          *
******************************************************************************/
void CommonMnccRelease(void)
{
   StartTimer((uint8) (FP_CC_TIMER_0 + bLinkNo), CC02_TIMER_VALUE);
   HandleGeneralMnccMessage();
   CcLink[bLinkNo].bCcState= ST_RELEASE_PENDING;
}

/******************************************************************************
******************************************************************************/
uint8 FpCcMapLinkNoToLowerStack (uint8 bLinkNo)
{
  return (MapLinkNo && (MapLinkNo == bLinkNo)) ? 0 : bLinkNo;
}

/******************************************************************************
******************************************************************************/
uint8 FpCcMapLinkNoToUpperStack (uint8 bLinkNo)
{
  return !bLinkNo ? MapLinkNo : bLinkNo;
}

/******************************************************************************
* Name       : CommonCcReleaseCom                                             *
* Input      :                                                                *
* Output     :                                                                *
* Modifies   :                                                                *
*-----------------------------------------------------------------------------*
* Description: Common call procedure                                          *
******************************************************************************/
static void CommonCcReleaseCom(void)
{
   SendPacketToCc(FP_MNCC_REJECT_IND, (uint8) (((FpLceNwlDataType*) MailPtr)->bLength - 2), 
       ((FpLceNwlDataType*) MailPtr)->InformationElements);
   FpCcReleaseLinkReq(__LINE__);
}

/******************************************************************************
* Name       : CommonCcAlert                                                  *
* Input      :                                                                *
* Output     :                                                                *
* Modifies   :                                                                *
*-----------------------------------------------------------------------------*
* Description: Common call procedure                                          *
******************************************************************************/
static void CommonCcAlert(void)
{
   StopTimer((uint8) (FP_CC_TIMER_0 + bLinkNo)); // CC_03
   HandleGeneralCcMessage();
   
   StartUserAuthentication();

   CcLink[bLinkNo].bCcState = ST_CALL_RECEIVED;
}


/******************************************************************************
* Name       : CommonCcConnect                                                *
* Input      :                                                                *
* Output     :                                                                *
* Modifies   :                                                                *
*-----------------------------------------------------------------------------*
* Description: Common call procedure                                          *
******************************************************************************/
static void CommonCcConnect(void)
{
   StopTimer((uint8) (FP_CC_TIMER_0 + bLinkNo)); // CC_03
   HandleGeneralCcMessage();
   SendPacketToLce(CC_CONNECT_ACK, 0, NULL);

   StartUserAuthentication();

   CcLink[bLinkNo].bCcState = ST_ACTIVE;
}

/******************************************************************************
* Name       : CommonReleaseLink                                              *
* Input      :                                                                *
* Output     :                                                                *
* Modifies   :                                                                *
*-----------------------------------------------------------------------------*
* Description: Common call procedure                                          *
******************************************************************************/
static void CommonReleaseLink(void)
{
//   StopTimer((uint8) (FP_CC_TIMER_0 + bLinkNo));

   if ((bLinkNo > 0) 
#if defined(PROTOCOL_SWISSVOICE_COMPATIBLE)
       || MapLinkNo
#endif
       )
   {
      SendPacketToCc(FP_MNCC_REJECT_IND, 0, NULL);
   }

   ClearCcState();
//   CcLink[bLinkNo].bCcState = ST_NULL;
}



#ifndef CPU_8051
void FpCcTaskInit(void)
{
   #ifdef PROTOCOL_MULTIPLE_ENROLL
      memset(bUsedProtocolInstances, 0xff, NUMBER_FP_ENROLL);
      memset(bUsedLocalNumbers, 0xff, NUMBER_FP_ENROLL);
   #endif
}
#endif


/******************************************************************************
* Name       : FpCcTask                                                       *
* Input      :                                                                *
* Output     :                                                                *
* Modifies   :                                                                *
*-----------------------------------------------------------------------------*
* Description: The CC in the handset                                          *
******************************************************************************/
#ifdef CPU_8051
void FpCcTask(void)
#else
void FpCcTask(uint8 *MailPtr)
#endif
{
   bLinkNo = (uint8) (((recDataType*) MailPtr)->bData[0]&0x0f); 
   if (MapLinkNo && (MapLinkNo == bLinkNo) && 
       MnccMessage2CcMessage (((recDataType *)MailPtr)->PrimitiveIdentifier)) {
     bLinkNo = 0;
   }

   #ifdef PROCESS_ADV_INFOELE
   if( ( ( recDataType *)MailPtr)->PrimitiveIdentifier == FP_CC_DATA_IND)
       IE_CheckInfoElementBuffer( IE_INFORMATION_SOURCE_CALL_CONTROL,
                                  IE_TRAILER_MESSAGE_DIRECTION_INBOUND,
                                  ( ( FpLceNwlDataType *)MailPtr)->bMessageType,
                                  bLinkNo,
                                  ( ( FpLceNwlDataType *)MailPtr)->InformationElements,
                                  ( ( FpLceNwlDataType *)MailPtr)->bLength - 2);
   #endif

   switch( ( ( recDataType *)MailPtr)->PrimitiveIdentifier)
   {
        case FP_LCE_HANDSET_NR_CHANGE_IND:
          /* handset no has changed from 0 -> bLinkNo */
          CcLink[bLinkNo].bCcState = CcLink[0].bCcState;
          CcLink[bLinkNo].bCcTransId = CcLink[0].bCcTransId;
          if (CcLink[bLinkNo].bCcState == ST_CALL_PRESENT) {
            if (lastEcoLevelFromStub & 0x40) {
              StartTimer((uint8) (FP_CC_TIMER_0 + bLinkNo), CC03_NO_EMISSION_TIMER_VALUE);
            } else {
              StartTimer((uint8) (FP_CC_TIMER_0 + bLinkNo), CC03_TIMER_VALUE);
            }
          }
          {
            uint8 TmpLinkNo = bLinkNo;

            bLinkNo = 0;
            ClearCcState ();
            bLinkNo = TmpLinkNo;
          }
          break;
        case FP_MNCC_SERVICE_CHANGE :
            StartTimer( ( uint8)( FP_CC_TIMER_CC06_0 + bLinkNo), CC06_TIMER_VALUE);
            CcLink[bLinkNo].bCcSubState = CC_SUB_STATE_SERVICE_CHANGE_SENDED;
            HandleGeneralMnccMessage();
            break;
        case FP_MNCC_SERVICE_ACCEPT :
        case FP_MNCC_SERVICE_REJECT :
            DEB_TRC( "[%u]SERVICE_ACCEPT/REJECT bCcState: %u, bCcSubState: %u\n", bLinkNo, CcLink[bLinkNo].bCcState, CcLink[bLinkNo].bCcSubState);
            StopTimer( ( uint8)( FP_CC_TIMER_CC06_0 + bLinkNo));
            CcLink[bLinkNo].bCcSubState = CC_SUB_STATE_NULL;
            HandleGeneralMnccMessage();
            break;
        case TIMEOUT_CC06 : // Service Change Timeout
            {
                IeReleaseReasonType releaseReason;

                releaseReason.bMessageType = IE_REL_REASON;
                releaseReason.bReason      = RR_TIMER_EXPIRY;
                DEB_TRC( "[%u]TIMEOUT_CC06 bCcState: %u, bCcSubState: %u\n", bLinkNo, CcLink[bLinkNo].bCcState, CcLink[bLinkNo].bCcSubState);
                switch ( CcLink[bLinkNo].bCcSubState)
                {
                    case CC_SUB_STATE_SERVICE_CHANGE_SENDED :
                        SendPacketToCc( FP_MNCC_SERVICE_REJECT, sizeof( IeReleaseReasonType), ( uint8 *)&releaseReason);
                        break;
                    case CC_SUB_STATE_SERVICE_CHANGE_RECEIVED :
                        SendPacketToLce( CC_SERVICE_REJECT, sizeof( IeReleaseReasonType), ( uint8 *)&releaseReason);
                        break;
                }
                CcLink[bLinkNo].bCcSubState = CC_SUB_STATE_NULL;
            }
            break;

        case FP_MAC_ENC_EKS_IND :
            DEB_TRC( "[%u]FpCcTask, FP_MAC_ENC_EKS_IND\n", bLinkNo);

            // stop CIPHER_REQUIRED timer
            StopTimer( ( uint8)( FP_CC_TIMER_CC07_0 + bLinkNo));
            FpCcCompleteWaitForAuth ();
            break;
        
        case TIMEOUT_CC07 : // Cipher Required Timeout
            DEB_ERR( "[%u]TIMEOUT_CC07\n", bLinkNo);

            // no cipher, no party!
            SendPacketToLce(CC_RELEASE, 0, NULL);
            StartTimer((uint8) (FP_CC_TIMER_0 + bLinkNo), CC02_TIMER_VALUE);
            CcLink[bLinkNo].bCcState= ST_RELEASE_PENDING;
            break;
   }

   if (((recDataType*) MailPtr)->PrimitiveIdentifier == FP_CC_DATA_IND) {
     DEB_INFO ("[%u]FpCcTask, CC_DATA_IND Typ:0x%x, st: %u, map: %u\n",
       bLinkNo, ((FpLceNwlDataType*) MailPtr)->bMessageType,
       CcLink[bLinkNo].bCcState, MapLinkNo);
     if (!bLinkNo && !MapLinkNo &&
         (((FpLceNwlDataType*) MailPtr)->bMessageType == CC_SETUP)) {
       uint8 *PortIdPtr;

       if ((PortIdPtr = infoseek_GetInfoElement (IE_PORT_ID, 
           ((FpLceNwlDataType*) MailPtr)->InformationElements, 
           (uint16) (((FpLceNwlDataType*) MailPtr)->bLength - 2)))) {
         MapLinkNo = CcMapPortIdToLinkNo (PortIdPtr);
         DEB_INFO ("[%u]FpCcTask, CC_SETUP, MapLinkNo %u\n",
             bLinkNo, MapLinkNo);
       }
     }
     if (((FpLceNwlDataType*) MailPtr)->bMessageType == CC_FACILITY) {
       HandleGeneralCcMessage();
       return;
     }
   } else if (((recDataType*) MailPtr)->PrimitiveIdentifier == FP_MNCC_SETUP_REQ) {
     DEB_INFO ("[%u]FpCcTask, MNCC_SETUP_REQ Typ:0x%x, st: %u, map: %u, %u\n",
       bLinkNo, ((FpLceNwlDataType*) MailPtr)->bMessageType,
       CcLink[bLinkNo].bCcState, MapLinkNo, DlGetHandsetNo(0));
     if (!MapLinkNo && bLinkNo && (bLinkNo == DlGetHandsetNo (0))) {
       MapLinkNo = bLinkNo;
       bLinkNo = 0;
       DEB_INFO ("[%u]FpCcTask, MNCC_SETUP, MapLinkNo %u\n",
           bLinkNo, MapLinkNo);
     }
   }

   // Transaction identifier check.
   if ((CcLink[bLinkNo].bCcState != ST_NULL) && 
       (((recDataType*) MailPtr)->PrimitiveIdentifier == FP_CC_DATA_IND))
   {
      /* Sonderbehandlung fuer CC_SETUP Kollision im CC_CALL_PRESENT */
      if ((CcLink[bLinkNo].bCcTransId != (uint8) ((0xF0 & (0x80 ^ (((FpLceNwlDataType*) MailPtr)->bTI_PD))))) &&
          ((CcLink[bLinkNo].bCcState != ST_CALL_PRESENT) || 
          (((FpLceNwlDataType*) MailPtr)->bMessageType != CC_SETUP))) {
         DEB_WARN ("[%u]FpCcTask, Typ:0x%x, send FP_LCE_CC_RELEASE_LINK_REQ, 0x%x <-> 0x%x\n",
            bLinkNo, 
            ((FpLceNwlDataType*) MailPtr)->bMessageType,
            CcLink[bLinkNo].bCcTransId,
            ((FpLceNwlDataType*) MailPtr)->bTI_PD);
         // Invalid transaction identifier.
         SendMailP2(FP_DLC_LCE_TASK, FP_LCE_CC_RELEASE_LINK_REQ, bLinkNo, 
             (uint8) ((0xF0 & (0x80 ^ (((FpLceNwlDataType*) MailPtr)->bTI_PD)))));
         return;
      }
   }
   if (((recDataType*) MailPtr)->PrimitiveIdentifier == FP_CISS_DATA_IND) {
     switch(((FpLceNwlDataType*) MailPtr)->bMessageType) {
       case CISS_REGISTER:
       case CISS_FACILITY:
         SendPacketToCc (FP_MNCC_FACILITY_IND, (uint8) (((FpLceNwlDataType*) MailPtr)->bLength - 2), 
             ((FpLceNwlDataType*) MailPtr)->InformationElements);
         return;
       case CISS_RELEASE_COM:
         return;
       default:
         DEB_INFO ("[%u]FpCcTask, unhandled CISS msg type 0x%x\n",
            bLinkNo, ((FpLceNwlDataType*) MailPtr)->bMessageType);
         return;
     }
   }

   // These primitives can always come when there is a connection
   if(CcLink[bLinkNo].bCcState > ST_RELEASE_PENDING)
   {
      switch(((recDataType*) MailPtr)->PrimitiveIdentifier)
      {
         case FP_MNCC_FACILITY_REQ:
         case FP_MNCC_INFO_REQ:
         case FP_MNCC_IWU_INFO_REQ:
            HandleGeneralMnccMessage();
            return;
         case FP_MNCC_REJECT_REQ:
         case FP_MNCC_RELEASE_RES:
            // allways stop SERVICE_CHANGE timer (if running)
            StopTimer( ( uint8)( FP_CC_TIMER_CC06_0 + bLinkNo));

            // allways stop CIPHER_REQUIRED timer (if running)
            StopTimer( ( uint8)( FP_CC_TIMER_CC07_0 + bLinkNo));
            
            CommonMnccReleaseReject();
            return;
         case FP_MNCC_RELEASE_REQ:
            CommonMnccRelease();
            return;
         case FP_CC_DATA_IND:
            switch(((FpLceNwlDataType*) MailPtr)->bMessageType)
            {
               case CC_INFO:
                  HandleGeneralCcMessage();
                  // Restart timer in overlap sending if CC_INFO received
                  if(CcLink[bLinkNo].bCcState == ST_OVERLAP_SENDING)
                     StartTimer((uint8) (FP_CC_TIMER_0 + bLinkNo), CC01_TIMER_VALUE);
                  return;
               case CC_RELEASE_COM:
                  CommonCcReleaseCom();
                  
                  // allways stop SERVICE_CHANGE timer (if running)
                  StopTimer( ( uint8)( FP_CC_TIMER_CC06_0 + bLinkNo));
                  
                  // allways stop CIPHER_REQUIRED timer (if running)
                  StopTimer( ( uint8)( FP_CC_TIMER_CC07_0 + bLinkNo));
                  return;
               case CC_RELEASE:
                  if(CcLink[bLinkNo].bCcState == ST_ACTIVE)
                  {
                     // stop the AUTH start timer.
                     StopTimer((uint8) (FP_CC_TIMER_0 + bLinkNo));
                  }
                  // OK, no break.
               case CC_IWU_INFO:
               case CC_FACILITY:
                  HandleGeneralCcMessage();
                  return;
               case CC_SERVICE_CHANGE :
                  StartTimer( ( uint8)( FP_CC_TIMER_CC06_0 + bLinkNo), CC06_TIMER_VALUE);
                  CcLink[bLinkNo].bCcSubState = CC_SUB_STATE_SERVICE_CHANGE_RECEIVED;
                  HandleGeneralCcMessage();
                  return;
               case CC_SERVICE_ACCEPT :
               case CC_SERVICE_REJECT :
                  StopTimer( ( uint8)( FP_CC_TIMER_CC06_0 + bLinkNo));
                  CcLink[bLinkNo].bCcSubState = CC_SUB_STATE_NULL;
                  HandleGeneralCcMessage();
                  return;
            }
            break;
         case FP_LCE_CC_RELEASE_LINK_IND:
            CommonReleaseLink();
            return;
      }
   }

   /*--- DEB_INFO ("[%u]FpCcTask, Primitive 0x%x, Typ:0x%x, st: %u\n", ---*/        /* testing!!! */
       /*--- bLinkNo, ---*/ 
       /*--- ((recDataType*) MailPtr)->PrimitiveIdentifier, ---*/
       /*--- (((recDataType*) MailPtr)->PrimitiveIdentifier == FP_CC_DATA_IND) ? ---*/ 
       /*--- ((FpLceNwlDataType*) MailPtr)->bMessageType : 0, ---*/
       /*--- CcLink[bLinkNo].bCcState); ---*/

   // CAUTION: Do not use state local variable, may be changed
   switch(CcLink[bLinkNo].bCcState)
   {
      case ST_NULL:
         switch(((recDataType*) MailPtr)->PrimitiveIdentifier)
         {
            case FP_CC_DATA_IND:
              /*--- DEB_INFO ("CC_DATA_IND, NULL, Type %u\n", ---*/
                /*--- ((FpLceNwlDataType*) MailPtr)->bMessageType); ---*/     /* testing!!! */
               // Transaction flag buffer
               CcLink[bLinkNo].bCcTransId = (uint8) ((0xF0 & (0x80 ^ (((FpLceNwlDataType*) MailPtr)->bTI_PD))));

               if(bLinkNo == 0)
               {
                  if (MapLinkNo) {
                  } else
                  // CC does not work on uassigned links, i.e. if bLinkNo = 0, so reject the call
                  if(Tbr22Check() == 0)
                  {
                     /* passiert, wenn Handset nicht (mehr) bekannt ist */
                     FpCcRejectSetup (__LINE__, RR_UNKNOWN_IDENTITY);
                     return;
                  }
                  else
                  {
                     // Gap test is running, normally we don't use instance 0. This can
                     // happen during DLC testcase.
                     SendMailP2(FP_CC_TASK, FP_MNCC_CONNECT_REQ, 0, 0);
                     CcLink[bLinkNo].bCcState = ST_CALL_INITIATED;
                     break;
                  }
               }

               if(((FpLceNwlDataType*) MailPtr)->bMessageType == CC_SETUP)
               {
                  uint8 *PortIdPtr;
                  uint8 *FixedIdPtr;
                  uint8 *BasicSerPtr;
                  uint8 *EscToPropPtr;

                  PortIdPtr = infoseek_GetInfoElement(IE_PORT_ID, ((FpLceNwlDataType*) MailPtr)->InformationElements, (uint16) (((FpLceNwlDataType*) MailPtr)->bLength - 2));
                  FixedIdPtr = infoseek_GetInfoElement(IE_FIXED_ID, ((FpLceNwlDataType*) MailPtr)->InformationElements, (uint16) (((FpLceNwlDataType*) MailPtr)->bLength - 2));
                  BasicSerPtr = infoseek_GetInfoElement(IE_BASIC_SER, ((FpLceNwlDataType*) MailPtr)->InformationElements, (uint16) (((FpLceNwlDataType*) MailPtr)->bLength - 2));
                  EscToPropPtr = infoseek_GetInfoElement( IE_ESC_TO_PROP, 
                                                          ( ( FpLceNwlDataType *)MailPtr)->InformationElements, 
                                                          ( uint16)( ( ( FpLceNwlDataType *)MailPtr)->bLength - 2));

                  // Check if mandatory information elements are present.
                  if((PortIdPtr == NULL) || (FixedIdPtr == NULL) || (BasicSerPtr == NULL))
                  {
                     FpCcRejectSetup(__LINE__, 0);
                     return;
                  }
                  else
                  {
                     // Check Portable Identity.
                     uint8 TmpLinkNo = bLinkNo, bTmpIpuiArr[5];

#if defined (PROTOCOL_SWISSVOICE_COMPATIBLE)
                     if (!TmpLinkNo) {
                        TmpLinkNo = MapLinkNo;
                     }
#endif
                     EepromRead((uint16) (EEPROM_IPUI_1 + 5*(TmpLinkNo-1)), 5, bTmpIpuiArr);
                     if(memcmp(bTmpIpuiArr, ((IePortableIdentityIpuiType*) PortIdPtr)->bIpui, 5) != 0)
                     {
                        if(Tbr22Check() == 0)
                        {
                           FpCcRejectSetup (__LINE__, RR_UNKNOWN_IDENTITY);
                           return;
                        }
                     }

                     #ifdef PROTOCOL_NO_LOCATION_ON_SERVICE
                     // Check if service call. Don't make location in service call, because the service call
                     // can be used for terminate access rights, and the MM doesn't support nesting of
                     // commands.
                     if((((IeBasicSerType*) BasicSerPtr)->bCallClassBasicServ&0xf0) == SERVICE_CALL_SETUP)
                     {
                        CcLink[bLinkNo].fNoAuthOnService = 1;
                     }
                     #endif

                     {
                       uint8 length = ((FpLceNwlDataType*) MailPtr)->bLength - 2;

                       if ((CcLink[bLinkNo].DelayedIEData = Alloc(length))) {
                         CcLink[bLinkNo].DelayedIELength = length;
                         CcLink[bLinkNo].bCcState = ST_CALL_INITIATE_WAIT_FOR_AUTH;
                         memcpy (CcLink[bLinkNo].DelayedIEData, ((FpLceNwlDataType*) MailPtr)->InformationElements, length);
                         if (fStartEncryption[bLinkNo]) {
                           StartUserAuthentication();
                         } else {
                           /* Verbindung wurde bereits erfolgreich authentifiziert */
                           FpCcCompleteWaitForAuth ();
                         }
                       } else {
                         FpCcRejectSetup (__LINE__, 0);
                         return;
                       }
                     }
#ifdef undef
                     if ( EscToPropPtr)
                         CcLink[bLinkNo].delayAuthOnService = 1;
                     else
                         CcLink[bLinkNo].delayAuthOnService = 0;
#endif
                  }
               }
               else
               {
                  // ignore invalid messages, send reject on all other message. GAP testcase TC_FT_CC_BI_03
                  if((((FpLceNwlDataType*) MailPtr)->bMessageType == CC_ALERTING) ||
                     (((FpLceNwlDataType*) MailPtr)->bMessageType == CC_CALL_PROC) ||
                     (((FpLceNwlDataType*) MailPtr)->bMessageType == CC_CONNECT) ||
                     (((FpLceNwlDataType*) MailPtr)->bMessageType == CC_IWU_INFO) ||
                     (((FpLceNwlDataType*) MailPtr)->bMessageType == CC_INFO) ||
                     (((FpLceNwlDataType*) MailPtr)->bMessageType == CC_RELEASE) ||
                     (((FpLceNwlDataType*) MailPtr)->bMessageType == CC_RELEASE_COM))
                  {
                     FpCcRejectSetup(__LINE__, 0);
                     return;
                  }
               }
               break;

            case FP_MNCC_SETUP_REQ:
               CcLink[bLinkNo].bCcTransId = 0x00;
               HandleGeneralMnccMessage();
               /* ACHTUNG: FP_LCE_HANDSET_NR_CHANGE_IND muss ggf. alles, was hier gemerkt wird */
               /* rueckgangig machen und uebertragen */
               if ( lastEcoLevelFromStub & 0x40)
                   StartTimer((uint8) (FP_CC_TIMER_0 + bLinkNo), CC03_NO_EMISSION_TIMER_VALUE);
               else
                   StartTimer((uint8) (FP_CC_TIMER_0 + bLinkNo), CC03_TIMER_VALUE);
               CcLink[bLinkNo].bCcState = ST_CALL_PRESENT;
               break;

            case FP_MNCC_FACILITY_REQ:
               HandleGeneralMnccMessage();
               break;
            #ifdef PCCOMPILE
            default :
               reject(__LINE__);
               break;
            #endif
         }
         break;

      case ST_CALL_INITIATE_WAIT_FOR_AUTH:
         switch(((recDataType*) MailPtr)->PrimitiveIdentifier)
         {
            case FP_MNCC_FACILITY_REQ:
               HandleGeneralMnccMessage();
               break;
            case FP_MNCC_SETUP_REQ: // Incomming and outgoing call at the same time
               // Reject the outgoing call (CC-SETUP from pp)
               FpCcRejectSetup(__LINE__, 0);
               // Let the incomming call getting through
               HandleGeneralMnccMessage();
               StartTimer((uint8) (FP_CC_TIMER_0 + bLinkNo), CC03_TIMER_VALUE);
               CcLink[bLinkNo].bCcState = ST_CALL_PRESENT;
               break;
            case FP_LCE_CC_RELEASE_LINK_IND:
               CommonReleaseLink();
               break;
            #ifndef MM_FP_AUTH_AC
            case FP_MNMM_PP_AUTHENTICATE_ACC:
               // See if wee are going to start the encryption.
               if (bFixedPartCap[3] & 0x04) {
                  SendMailP1(FP_MM_TASK, FP_MNMM_CIPHER_REQ, bLinkNo);
                  fStartEncryption[bLinkNo] =0;
               } else {
                  FpCcCompleteWaitForAuth ();
               }
               break;
            case FP_MNMM_PP_AUTHENTICATE_REJ:
               // Reject the call.
               SendPacketToLce(CC_RELEASE_COM, 0, NULL);
               SendPacketToCc(FP_MNCC_REJECT_IND, 0, NULL);
               FpCcReleaseLinkReq(__LINE__);
               break;
            #endif
            case FP_CC_DATA_IND:
               if (((FpLceNwlDataType*) MailPtr)->bMessageType == CC_RELEASE) {
                 SendPacketToLce (CC_RELEASE_COM, 0, NULL);
                 FpCcReleaseLinkReq(__LINE__);
                 break;
               } else if (((FpLceNwlDataType*) MailPtr)->bMessageType == CC_RELEASE_COM) {
                 FpCcReleaseLinkReq(__LINE__);
                 break;
               }
               /* fall-through */
            default:
               DEB_INFO ("CC_DATA_IND, CALL_INITIATE_DELAYED, Id 0x%x, Type 0x%x\n",
                 ((recDataType*) MailPtr)->PrimitiveIdentifier,
                 ((FpLceNwlDataType*) MailPtr)->bMessageType);
               break;
         }
         break;

      case ST_CALL_INITIATED:
         switch(((recDataType*) MailPtr)->PrimitiveIdentifier)
         {
            case FP_MNCC_FACILITY_REQ:
               HandleGeneralMnccMessage();
               break;
            case FP_MNCC_ALERT_REQ:
               HandleGeneralMnccMessage();
               CcLink[bLinkNo].bCcState = ST_CALL_DELIVERED;
               break;
            case FP_MNCC_CONNECT_REQ:
               HandleGeneralMnccMessage();
               CcLink[bLinkNo].bCcState = ST_ACTIVE;
               break;
            case FP_MNCC_CALL_PROC_REQ:
               HandleGeneralMnccMessage();
               CcLink[bLinkNo].bCcState = ST_CALL_PROCEEDING;
               break;
            case FP_MNCC_RELEASE_RES:
            case FP_MNCC_REJECT_REQ:
               CommonMnccReleaseReject();
               break;
            case FP_MNCC_SETUP_REQ: // Incomming and outgoing call at the same time
               // Reject the outgoing call (CC-SETUP from PP)
               FpCcRejectSetup(__LINE__, 0);
               // Let the incomming call getting through
               HandleGeneralMnccMessage();
               StartTimer((uint8) (FP_CC_TIMER_0 + bLinkNo), CC03_TIMER_VALUE);
               CcLink[bLinkNo].bCcState = ST_CALL_PRESENT;
               break;
            case FP_MNCC_SETUP_ACK_REQ:
               HandleGeneralMnccMessage();
               StartTimer((uint8) (FP_CC_TIMER_0 + bLinkNo), CC01_TIMER_VALUE);
               CcLink[bLinkNo].bCcState = ST_OVERLAP_SENDING;
               break;
            case FP_CC_DATA_IND:
               switch(((FpLceNwlDataType*) MailPtr)->bMessageType)
               {
                  case CC_RELEASE_COM:
                     CommonCcReleaseCom();
                     break;
                  case CC_RELEASE:
                     HandleGeneralCcMessage();
                     break;
               }
               break;
            case FP_LCE_CC_RELEASE_LINK_IND:
               CommonReleaseLink();
               break;
         }
         break;

      case ST_CALL_PRESENT:
         switch(((recDataType*) MailPtr)->PrimitiveIdentifier)
         {
            case FP_LCE_CC_RELEASE_LINK_IND:
               CommonReleaseLink();
               break;
            case FP_MNCC_RELEASE_REQ:
               CommonMnccRelease();
               break;
/*            case FP_MNCC_RELEASE_REQ:
               SendPacketToCc(FP_MNCC_RELEASE_CFM, 0, NULL); */
            case FP_MNCC_RELEASE_RES:
            case FP_MNCC_REJECT_REQ:
               CommonMnccReleaseReject();
               break;
            case FP_MNCC_FACILITY_REQ:
               HandleGeneralMnccMessage();
               break;
            case FP_CC_DATA_IND:
               switch(((FpLceNwlDataType*) MailPtr)->bMessageType)
               {
                  case CC_SETUP:
                     /* CC-SETUP Kollision (bereits rausgeschickt; ankommendes CC-SETUP */
                     /* ignorieren, damit Handgeraet dem FP CC-SETUP Prioritaet einraeumen kann */
                     DEB_INFO ("[%u]FpCcTask, ST_CALL_PRESENT, ignore colliding CC-SETUP\n",
                         bLinkNo);
                     break;
                  case CC_ALERTING:
                     CommonCcAlert();
                     break;
                  case CC_CONNECT:
                     CommonCcConnect();
                     break;
                  case CC_RELEASE:
                     /* Das Handgeraet darf auch ein CC-RELEASE schicken (macht es z.B. bei */ 
                     /* einer CC-SETUP Kollision) */
                     SendPacketToLce(CC_RELEASE_COM, 0, NULL);
                  case CC_RELEASE_COM:
                     CommonCcReleaseCom();
                     break;
                  default:
                     DEB_INFO ("[%u]FpCcTask, ST_CALL_PRESENT, unhandled CC_DATA_IND: 0x%x\n",
                         bLinkNo, ((FpLceNwlDataType*) MailPtr)->bMessageType);
                     break;
               }
               break;
            case TIMEOUT:   // TIMEOUT CC03
               // No data from CC
               SendPacketToCc(FP_MNCC_REJECT_IND, 0, NULL);
               SendPacketToLce(CC_RELEASE_COM, 0, NULL);
               // Add local no.
               FpCcReleaseLinkReq(__LINE__);
               break;
            #ifdef PCCOMPILE
            default :
               reject(__LINE__);
               break;
            #endif
         }
         break;

      case ST_CALL_RECEIVED:
         switch ( ( ( recDataType *)MailPtr)->PrimitiveIdentifier)
         {
            #ifndef MM_FP_AUTH_AC
            case FP_MNMM_PP_AUTHENTICATE_ACC:
                // See if wee are going to start the encryption.
                if ( bFixedPartCap[3] & 0x04) 
                {
                    SendMailP1( FP_MM_TASK, FP_MNMM_CIPHER_REQ, bLinkNo);
                    fStartEncryption[bLinkNo] =0;
                }
                break;

            case FP_MNMM_PP_AUTHENTICATE_REJ:
                // Reject the call.
                SendPacketToLce(CC_RELEASE_COM, 0, NULL);
                SendPacketToCc(FP_MNCC_REJECT_IND, 0, NULL);
                FpCcReleaseLinkReq(__LINE__);
                break;
            #endif

            case FP_CC_DATA_IND:
                if ( ( ( FpLceNwlDataType *)MailPtr)->bMessageType == CC_CONNECT)
                    CommonCcConnect();
                break;
         }
         break;

      case ST_RELEASE_PENDING:
         switch(((recDataType*) MailPtr)->PrimitiveIdentifier)
         {
            case FP_MNCC_FACILITY_REQ:
            case FP_MNCC_INFO_REQ:
               HandleGeneralMnccMessage();
               break;
            case FP_LCE_CC_RELEASE_LINK_IND:
               SendPacketToCc(FP_MNCC_RELEASE_CFM, 0, NULL);
               ClearCcState();
               break;
            case TIMEOUT:   // TIMEOUT CC02
               // allways stop SERVICE_CHANGE timer (if running)
               StopTimer( ( uint8)( FP_CC_TIMER_CC06_0 + bLinkNo));

               // allways stop CIPHER_REQUIRED timer (if running)
               StopTimer( ( uint8)( FP_CC_TIMER_CC07_0 + bLinkNo));
               
               SendPacketToCc(FP_MNCC_RELEASE_CFM, 0, NULL);
               SendPacketToLce(CC_RELEASE_COM, 0, NULL);
               // Add local no.
               FpCcReleaseLinkReq(__LINE__);
               break;
            case FP_MNCC_REJECT_REQ:
               CommonMnccReleaseReject();
               break;
            case FP_CC_DATA_IND:
               switch(((FpLceNwlDataType*) MailPtr)->bMessageType)
               {
                  case CC_RELEASE:
                  case CC_RELEASE_COM:
                     // Add local no.
                     SendPacketToCc(FP_MNCC_RELEASE_CFM, 0, NULL);
                     FpCcReleaseLinkReq(__LINE__);
                     break;
               }
               break;
            }
            break;

         case ST_OVERLAP_SENDING:
            switch(((recDataType*) MailPtr)->PrimitiveIdentifier)
            {
               case TIMEOUT:   // TIMEOUT CC01
                  SendPacketToLce(CC_RELEASE, 0, NULL);

                  StartTimer((uint8) (FP_CC_TIMER_0 + bLinkNo), CC02_TIMER_VALUE);
                  CcLink[bLinkNo].bCcState= ST_RELEASE_PENDING;
                  break;
               case FP_MNCC_ALERT_REQ:
                  HandleGeneralMnccMessage();
                  StopTimer((uint8) (FP_CC_TIMER_0 + bLinkNo));
                  CcLink[bLinkNo].bCcState = ST_CALL_DELIVERED;
                  break;
               case FP_MNCC_CALL_PROC_REQ:
                  HandleGeneralMnccMessage();
                  StopTimer((uint8) (FP_CC_TIMER_0 + bLinkNo));
                  CcLink[bLinkNo].bCcState = ST_CALL_PROCEEDING;
                  break;
               case FP_MNCC_CONNECT_REQ:
                  HandleGeneralMnccMessage();
                  StopTimer((uint8) (FP_CC_TIMER_0 + bLinkNo));
                  CcLink[bLinkNo].bCcState = ST_ACTIVE;
                  break;
            }
            break;

         case ST_CALL_DELIVERED:
            switch ( ( ( recDataType *)MailPtr)->PrimitiveIdentifier)
            {
                case FP_MNCC_CONNECT_REQ :
                    HandleGeneralMnccMessage();
                    CcLink[bLinkNo].bCcState = ST_ACTIVE;
                    break;
            }
            break;

         case ST_CALL_PROCEEDING:
            switch(((recDataType*) MailPtr)->PrimitiveIdentifier)
            {
               case FP_MNCC_ALERT_REQ:
                  HandleGeneralMnccMessage();
                  CcLink[bLinkNo].bCcState = ST_CALL_DELIVERED;
                  break;
               case FP_MNCC_CONNECT_REQ:
                  HandleGeneralMnccMessage();
                  CcLink[bLinkNo].bCcState = ST_ACTIVE;
                  break;
            }
            break;

         case ST_ACTIVE:
            switch(((recDataType*) MailPtr)->PrimitiveIdentifier)
            {
               #ifndef MM_FP_AUTH_AC
               case FP_MNMM_PP_AUTHENTICATE_ACC:
                  // See if wee are going to start the encryption.
                  if (bFixedPartCap[3] & 0x04) {
                     SendMailP1(FP_MM_TASK, FP_MNMM_CIPHER_REQ, bLinkNo);
                     fStartEncryption[bLinkNo] =0;
                  }
                  break;
               case FP_MNMM_PP_AUTHENTICATE_REJ:
                  // Reject the call.
                  SendPacketToLce(CC_RELEASE_COM, 0, NULL);
                  SendPacketToCc(FP_MNCC_REJECT_IND, 0, NULL);
                  FpCcReleaseLinkReq(__LINE__);
                  break;
               #endif

               case FP_MNCC_CONNECT_ACK_REQ:
               case FP_MNCC_HOLD_ACK_RES:
               case FP_MNCC_HOLD_REJECT_RES:
               case FP_MNCC_RETRIEVE_ACK_RES:
               case FP_MNCC_RETRIEVE_REJECT_RES:
                  HandleGeneralMnccMessage();
                  break;
               case FP_CC_DATA_IND:
                  switch(((FpLceNwlDataType*) MailPtr)->bMessageType)
                  {
                     case CC_HOLD:
                     case CC_RETRIEVE:
                        HandleGeneralCcMessage();
                        break;
                  }
                  break;

               case TIMEOUT :   // TIMEOUT CC_DELAYD_AUTH_TIMER_VALE
                  StartUserAuthentication();
                  break;
            }
            break;
   }
}



void ClearCcState(void)
{
   StopTimer((uint8) (FP_CC_TIMER_0 + bLinkNo));       // CC01
   StopTimer((uint8) (FP_CC_TIMER_CC06_0 + bLinkNo));  // CC06
   StopTimer((uint8) (FP_CC_TIMER_CC07_0 + bLinkNo));  // CC07
   CcLink[bLinkNo].bCcState = ST_NULL;

   if (CcLink[bLinkNo].DelayedIEData) {
     Free (CcLink[bLinkNo].DelayedIEData);
     CcLink[bLinkNo].DelayedIEData = NULL;
   }
   CcLink[bLinkNo].DelayedIELength = 0;

   #ifdef PROTOCOL_DOUBLE_SLOT
      CcLink[bLinkNo].LoopbackConnection = 0;
   #endif

   #ifdef PROTOCOL_NO_LOCATION_ON_SERVICE
      CcLink[bLinkNo].fNoAuthOnService = 0;
   #endif
   #if defined(PROTOCOL_SWISSVOICE_COMPATIBLE)
   if (MapLinkNo && (!bLinkNo || (bLinkNo == MapLinkNo))) {
     MapLinkNo = 0;
   }
   #endif
   CcLink[bLinkNo].delayAuthOnService = 0;
}

void FpCcReleaseLinkReq(uint16 Line)
{
   UNUSED_PARAM(Line);
   DEB_TRC ("[%u]FpCcReleaseLinkReq, send FP_LCE_CC_RELEASE_LINK_REQ from %u\n",
        bLinkNo, Line);
   SendMailP2(FP_DLC_LCE_TASK, FP_LCE_CC_RELEASE_LINK_REQ, bLinkNo, CcLink[bLinkNo].bCcTransId);

   ClearCcState();
}

void FpCcRejectSetup (uint16 Line, uint8 Reason)
{
   if (Reason) {
     uint8 release_reason[2] = {0xE2, Reason};

     SendPacketToLce(CC_RELEASE_COM, sizeof(release_reason), release_reason);
   } else {
     SendPacketToLce(CC_RELEASE_COM, 0, NULL);
   }
   FpCcReleaseLinkReq(Line);
}



#ifdef PROTOCOL_MULTIPLE_ENROLL
uint8 XDATA bUsedProtocolInstances[PROJCFG_FP_CC_INSTANCES];
uint8 XDATA bUsedLocalNumbers[PROJCFG_FP_CC_INSTANCES];

uint8 minigap_fp_AllocateProtocolInstance(uint8 bTask, uint8 bLocalNumber)
{
   uint8 i;

   // First see if the instance is already used.
   for(i=1; i<PROJCFG_FP_CC_INSTANCES; i++)
   {
      if(bUsedProtocolInstances[i] && (bUsedLocalNumbers[i] == bLocalNumber))
      {
         bUsedProtocolInstances[i] |= bTask;
         return i;
      }
   }

   for(i=1; i<PROJCFG_FP_CC_INSTANCES; i++)
   {
      if(bUsedProtocolInstances[i] == 0x00)
      {
         bUsedProtocolInstances[i] |= bTask;
         bUsedLocalNumbers[i] = bLocalNumber;
         return i;
      }
   }

   // No free instance
   return 0xff;
}

void minigap_fp_FreeProtocolInstance(uint8 bTask, uint8 bInstance)
{
   bUsedProtocolInstances[bInstance] &= (uint8) ~bTask;
   if(bUsedProtocolInstances[bInstance] == 0)
   {
      // All tasks has released the instance.
      bUsedLocalNumbers[bInstance] = 0xff;
   }
}
#endif


