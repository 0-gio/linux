/****************************************************************************
*  Program/file: MMFP.C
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
*  DESCRIPTION: MM in FP
*
****************************************************************************/

/****************************************************************************
* PVCS info
*****************************************************************************

$Author:   LHJ1  $
$Date:   10 Mar 2004 13:58:54  $
$Revision:   1.59  $
$Modtime:   09 Mar 2004 19:45:44  $
*/

#include "driver/os_src/rtxdef.h"
#include "driver/os_src/projcfg.h"


// Kernel
#include "driver/os_src/kernel.h"
#include "driver/os_src/eeprom.h"

// MiniGap interface
#include "driver/dect_src/iinfoele.h"
#include "driver/dect_src/iminigap.h"
#include "driver/dect_src/prot_int_fp.h"
#include "driver/dect_src/iauth.h"
#include "driver/dect_src/infoseek.h"

#include "driver/dect_src/mmfp.h"
#include "driver/dect_src/fp_dlc.h"

#include <linux/string.h>
#include <linux/slab.h>

#include <linux_avm_dect_api.h>
#ifdef USE_DECT_MONITOR
#include <dect_monitor.h>
#endif
#ifdef PROTOCOL_AVM_EXT
#include <apiintf.h>
#include "driver/dect_src/api_fp.h"
#endif

#if defined(PROTOCOL_SWISSVOICE_COMPATIBLE)
#include "driver/dect_src/sv_acip_types.h"
#include "driver/dect_src/sv_aciplb.h"
#endif

#if defined(__KERNEL__)
#include "driver/os_src/ipcm.h"
#include "driver/dect_src/ipcmdrv.h"
#include "driver/os_src/linux_debug.h"
#include <linux/avm_debug.h>
#include "driver/os_src/dect_debug.h"
#endif


// Compiler directives for enabling optional features:
// MM_FP_ZAP_SUPPORT:            N.16, ZAP functionality
// MM_FP_SERVICE_CLASS_SUPPORT:  N.14, Service class indication/assignment
// MM_FP_PP_IDENTITY_SUPPORT:    N.13, Identification of PP.
// MM_FP_AUTH_AC:
// MM_FP_AUTH_USER:
// MM_FP_LOCATION_UPDATE:

#ifdef PROTOCOL_SUBSTITUTE_LAST_SUBSCRIPTION
   extern uint8 ccfp_IsCcIdle(uint8 bLinkNo);
#endif

// Default use BASECTRL_TASK as BASECTRL_PROTOCOL_CLIENT
#ifndef BASECTRL_PROTOCOL_CLIENT
#define BASECTRL_PROTOCOL_CLIENT   BASECTRL_TASK
#endif

#ifdef PROTOCOL_PROPRIETARY_ENROLL
   static uint8 bProprietaryEnroll;
#endif

extern uint8 Tbr22Check(void);    // defined in ccfp.c
extern uint8 XDATA bFixedPartCap[5];  // define in fp_xbc.c

// Define global variable to be used in all tasks.
uint8 XDATA * DATA GlobalXdataPtr;
uint8 DATA GlobalVar1;
uint8 DATA GlobalVar2;

#define FpMmDataPtr   ((FpMmInstanceType XDATA*) GlobalXdataPtr)
/* #define ASSIGN_FpMmDataPtr(x)       GlobalXdataPtr = ((FpMmInstanceType XDATA*)x) */
#define ASSIGN_FpMmDataPtr(x)       GlobalXdataPtr = ((uint8 XDATA*)x)
#define bMmei  GlobalVar1
#define bTi    GlobalVar2


FpMmDataType XDATA FpMmData[PROJCFG_FP_MM_INSTANCES];


uint16 TmpProperties[PROJCFG_FP_MAX_HANDSETS];

void SendAccessRightsAccept_or_TerminateRequest( uint8 bMessageType, uint8 bPpNr);
void FpMmPrepareTerminateAccessRights (IePortableIdentityIpuiType *IpuiPtr, 
    IeFixedIdentityType *ParkPtr);
#ifdef MM_FP_AUTH_USER
   void MmSendUserAuthenticationRequest(void);
#endif
#ifdef MM_FP_AUTH_AC
   void MmSendAcAuthenticationRequest(void);
#endif

void SendLocateAccept(uint8 bPpNr);
void SendKeyAllocate(void);  //uint8 *bRandPtr);
static void StartAuth(uint8 *bRsPtr, uint8 *bRandPtr, AuthTypeType Type);
void SendAuthReply(uint8 *bResPtr, uint8 *bRsPtr);
void SendCipherRequest(void);
void MmSendAukAuthenticationRequest(void);

static void StartMmTimer(uint16 TimerValue);
static uint8 *MmGetInfoEle(uint8 bInfoEle);
void AllocateMmInstanceData(void);

void get_random_bytes(void *buf, int nbytes);

//uint8 XDATA bMmei;
//uint8 XDATA bTi;
//extern uint8 * xdata MailPtr;
//extern uint8 * MailPtr;

// AUTH queue.
static _BIT fAuthActive;
static QueueRecord XDATA AuthQueue;

typedef struct
{
  uint8 *EscToProp;
  uint8 *TerminalCap;
} ___linux_packed___ FpMnmmLocateCtxType;

static uint8 successfullAccessRightsOrLocateSeen[PROJCFG_FP_MM_INSTANCES] = { 0, 0, 0, 0, 0, 0, 0};
static FpMnmmLocateCtxType LocateCtx[PROJCFG_FP_MM_INSTANCES];
static const uint8 CODE TransIdArr[2] = {0x80 | PROT_DIS_MM, PROT_DIS_MM};

#if defined(PROTOCOL_SWISSVOICE_COMPATIBLE)
static uint8 AuthPortabId[4];
#endif

#if defined(PROTOCOL_RF_POWER_CONTROL) || defined(PROTOCOL_DUAL_SLOT_DIVERSITY)
uint8 mmfp_bNumberOfEnrollment;

void mmfp_GetNumberOfEnrollment(void);
#endif

#if defined (PROTOCOL_DISENROLL_INACTIV_HANDSET) || defined (PROTOCOL_AVM_EXT)
uint8 bActiveHandsets[PROJCFG_FP_MM_INSTANCES-1];
#endif

extern uint8 lastMacStartStop;

// #define REPEATER_USE_STANDARD_PP_ACCOUNTS               1
// #define DEBUG_REPEATER_CRYPT                            1

#define EXT_ACCOUNT_SET_UNASSIGNED                      PROJCFG_FP_MM_INSTANCES

#define EXT_AUTH_NEXT_ACTION_NONE                       0
#define EXT_AUTH_NEXT_ACTION_STORE_REPEATED_KS          1
#define EXT_AUTH_NEXT_ACTION_SEND_REPEATED_DCK_TO_STUB  2
#define EXT_AUTH_NEXT_ACTION_STORE_REPEATER_KS          3
#define EXT_AUTH_NEXT_ACTION_SEND_REPEATER_DCK_TO_STUB  4

struct ExtAccountControlSet
{
    uint16          accountNumber;
    uint8           ipui[5];
    uint8           lsig1[3];
    uint8           lsig2[3];
    uint8           handsetFacilities;
    EmcModelType    emcModel;
    TerminalCapType terminalCap;
    uint8           terminalCapAdditionalOptions;
    uint8           terminalCapValid;
    uint8           uak[UAK_LEN];
};

struct ExtAuthControlSet
{
    uint8                       nextAction;   
    uint8                       ieRsContent[IE_RS_LEN];
    uint8                       ieRandContent[IE_RAND_LEN];
    struct ExtAccountControlSet account;
};

struct ExtAuthControlSet extAuthSets[PROJCFG_FP_MM_INSTANCES];

/*******************************************************************************
        S U P P O R T    F U N C T I O N S
*******************************************************************************/

uint8 ExtAccountGetSetByIPUI( uint8 *ipui)
{
    uint16                      recordIndex = 0;
    uint8                       recordLength;
    struct ExtAccountControlSet *recordData;

    while ( !EepromReadExtRecord( recordIndex, &recordLength, ( uint8 **)&recordData))
    {
        DEB_ERR( "c IPUI %*B, %d, %*B\n", 5, ipui, recordIndex, 5, &recordData->ipui); 

        if ( memcmp( recordData->ipui, ipui, 5) == 0)
        {
            DEB_ERR( "r IPUI %d, %*B\n", recordIndex, 5, &recordData->ipui); 

            if ( recordLength >= sizeof( struct ExtAccountControlSet))
                memcpy( ( uint8 *)&extAuthSets[PROJCFG_FP_MM_INSTANCES-1].account, ( uint8 *)recordData, sizeof( struct ExtAccountControlSet));
            else
            {
                memset( ( uint8 *)&extAuthSets[PROJCFG_FP_MM_INSTANCES-1].account, 0, sizeof( struct ExtAccountControlSet));
                memcpy( ( uint8 *)&extAuthSets[PROJCFG_FP_MM_INSTANCES-1].account, ( uint8 *)recordData, recordLength);
            }
            return ( PROJCFG_FP_MM_INSTANCES - 1);
        }
        
        recordIndex++;
    }

    return EXT_ACCOUNT_SET_UNASSIGNED;
}

uint8 ExtAccountGetFreeSet( void)
{
    uint16 newAccountNumber = 1;

    while ( newAccountNumber <= 400)
    {
        uint16                      recordIndex = 0;
        uint8                       recordLength;
        struct ExtAccountControlSet *recordData;
        uint8                       returnCode;

        while ( !( returnCode = EepromReadExtRecord( recordIndex, &recordLength, ( uint8 **)&recordData)))
        {
            if ( recordData->accountNumber == newAccountNumber)
                break;

            recordIndex++;
        }
    
        if ( returnCode)
            break;

        newAccountNumber++;
    }

    if ( newAccountNumber <= 400)
    { 
        memset( ( uint8 *)&extAuthSets[PROJCFG_FP_MM_INSTANCES-1].account, 0, sizeof( struct ExtAccountControlSet));
        extAuthSets[PROJCFG_FP_MM_INSTANCES-1].account.accountNumber = newAccountNumber;
        
        return ( PROJCFG_FP_MM_INSTANCES - 1);
    }

    return EXT_ACCOUNT_SET_UNASSIGNED;
}

void mmfp_LockUle( struct ExtAccountControlSet *recordData);

uint8 ExtAccountFlushSet( uint8 indexExtSet)
{
    if ( indexExtSet < PROJCFG_FP_MM_INSTANCES)
    {
        uint16                      recordIndex = 0;
        uint8                       recordLength;
        struct ExtAccountControlSet *recordData;

        while ( !EepromReadExtRecord( recordIndex, &recordLength, ( uint8 **)&recordData))
        {
            if ( memcmp( recordData->ipui, extAuthSets[PROJCFG_FP_MM_INSTANCES-1].account.ipui, 5) == 0)
            {
                if ( recordLength == sizeof( struct ExtAccountControlSet))
                {
                    DEB_ERR( "wu IPUI %d, %*B\n", recordIndex, 5, &recordData->ipui); 

                    memcpy( ( uint8 *)recordData, ( uint8 *)&extAuthSets[PROJCFG_FP_MM_INSTANCES-1].account, sizeof( struct ExtAccountControlSet));
                    mmfp_LockUle( recordData);
                    return 0; // OK (replaced)
                }
                else
                { 
                    DEB_ERR( "wd IPUI %d, %*B\n", recordIndex, 5, &recordData->ipui); 
                    
                    EepromDeleteExtRecord( recordIndex); // delete old set
                }
            }
            else
                recordIndex++;
        }
                    
        DEB_ERR( "wn IPUI %d, %*B\n", recordIndex, 5, ( uint8 *)&extAuthSets[PROJCFG_FP_MM_INSTANCES-1].account.ipui); 
     
        EepromAppendExtRecord( sizeof( struct ExtAccountControlSet), ( uint8 *)&extAuthSets[PROJCFG_FP_MM_INSTANCES-1].account);
        mmfp_LockUle( &extAuthSets[PROJCFG_FP_MM_INSTANCES-1].account);
        return 0; // OK (appended)
    }
    return 1; // invalid index
}

/*******************************************************************************
*******************************************************************************/
void AllocateMmInstanceData(void)
{
   FpMmDataPtr->bDataPtr = Alloc(sizeof(MmTempDataType));
   memset (FpMmDataPtr->bDataPtr, 0, sizeof (MmTempDataType));
}

/*******************************************************************************
  nur nicht interne temporaere Eigenschaften signalisieren
*******************************************************************************/
uint8 mmfp_GetExternTmpProperties (uint8 EnrollIndex)
{
  if (EnrollIndex < PROJCFG_FP_MAX_HANDSETS) {
    return TmpProperties[EnrollIndex] & DECT_PP_FLAGS_MASK_EXTERN;
  }
  return 0;
}

/*******************************************************************************
*******************************************************************************/
void mmfp_SetTmpProperties (uint8 EnrollIndex, uint16 Flags)
{
  if (EnrollIndex < PROJCFG_FP_MAX_HANDSETS) {
    TmpProperties[EnrollIndex] |= Flags;
  }
}

/*******************************************************************************
*******************************************************************************/
void mmfp_ClrTmpProperties (uint8 EnrollIndex, uint16 Flags)
{
  if (EnrollIndex < PROJCFG_FP_MAX_HANDSETS) {
    TmpProperties[EnrollIndex] &= ~Flags;
  }
}

/*******************************************************************************
*******************************************************************************/
void mmfp_ClearLocateCtx( uint8 bEnrollIndex)
{
  if ( bEnrollIndex > ( PROJCFG_FP_MM_INSTANCES - 1)) {
    return;
  }
  if (LocateCtx[bEnrollIndex].EscToProp) {
    Free(LocateCtx[bEnrollIndex].EscToProp);
    LocateCtx[bEnrollIndex].EscToProp = NULL;
  }
  if (LocateCtx[bEnrollIndex].TerminalCap) {
    Free(LocateCtx[bEnrollIndex].TerminalCap);
    LocateCtx[bEnrollIndex].TerminalCap = NULL;
  }
}

/*******************************************************************************
*******************************************************************************/
void mmfp_SaveLocateCtx( uint8 bEnrollIndex, uint8 *EscToProp, uint8 *TerminalCap)
{
  if ( bEnrollIndex > ( PROJCFG_FP_MM_INSTANCES - 1))
    return;
  
  mmfp_ClearLocateCtx (bEnrollIndex);
  if (EscToProp && (LocateCtx[bEnrollIndex].EscToProp = Alloc (2 + EscToProp[1]))) {
    memcpy (LocateCtx[bEnrollIndex].EscToProp, EscToProp, EscToProp[1] + 2);
  } else {
    LocateCtx[bEnrollIndex].EscToProp = NULL;
  }
  if (TerminalCap && (LocateCtx[bEnrollIndex].TerminalCap = Alloc (2 + TerminalCap[1]))) {
    memcpy (LocateCtx[bEnrollIndex].TerminalCap, TerminalCap, TerminalCap[1] + 2);
  } else {
    LocateCtx[bEnrollIndex].TerminalCap = NULL;
  }
}

/*******************************************************************************
*******************************************************************************/
FpMnmmLocateCtxType *mmfp_GetLocateCtx( uint8 bEnrollIndex)
{
  if ( bEnrollIndex > ( PROJCFG_FP_MM_INSTANCES - 1)) {
    return NULL;
  }
  return &LocateCtx[bEnrollIndex];
}

/*******************************************************************************
*******************************************************************************/
uint8 mmfp_HandleTerminalCapabilities (uint8 *InfoPtrTerminalCap, TerminalCapType *TerminalCap)
{
   uint8 terminalCapAdditionalOptions = 0;

   if (InfoPtrTerminalCap) {
       uint8 indexInfoElement = 2;
       uint8 indexOctet;

       TerminalCap->max_row = 0;
       TerminalCap->max_col = 0;
       if (InfoPtrTerminalCap[1] >= 7) {
           TerminalCap->max_row = InfoPtrTerminalCap[2+5] & 0x7f;
           TerminalCap->max_col = InfoPtrTerminalCap[2+6] & 0x7f;
       }
       // skip octet 3
       while ( InfoPtrTerminalCap[1] > ( indexInfoElement - 2)) {
           indexInfoElement++;
           if ( InfoPtrTerminalCap[indexInfoElement-1] & 0x80)
               break;
       }
       DEB_INFO( "info index after octet 3 %d\n", indexInfoElement);

       // scan octet 4
       indexOctet = 0;
       while ( InfoPtrTerminalCap[1] > ( indexInfoElement - 2)) {
           switch ( indexOctet) {
               case 5 : // profile indicatior 6
                   if ( InfoPtrTerminalCap[indexInfoElement] & TERMINAL_CAPABILITY_PROFILE_INDICATOR_6_NO_EMISSION_MODE_SUPPORT)
                       terminalCapAdditionalOptions |= DECT_PP_CAPABILITIES_NO_EMISSION;
                   DEB_INFO( "info profile indicator 6 0x%x\n", InfoPtrTerminalCap[indexInfoElement]);
                   break;
                
               case 6 : // profile indicatior 7
                   if ((InfoPtrTerminalCap[indexInfoElement] & MASK_TERM_CAP_PROFILE_7_FULL_CATIQ) == 
                       MASK_TERM_CAP_PROFILE_7_FULL_CATIQ) {
                     terminalCapAdditionalOptions |= DECT_PP_CAPABILITIES_CATIQ_20;
                   }
                   DEB_INFO( "info profile indicator 7 0x%x\n", InfoPtrTerminalCap[indexInfoElement]);
                   break;
           }
           indexOctet++;
           indexInfoElement++;
           if ( InfoPtrTerminalCap[indexInfoElement-1] & 0x80)
               break;
       }
       DEB_INFO( "info index after octet 4 %d\n", indexInfoElement);
   }
   return terminalCapAdditionalOptions;
}

/*******************************************************************************
*******************************************************************************/
void mmfp_AdjustSiemensTerminalCapabilities (uint8 *InfoPtrTerminalCap, TerminalCapType *TerminalCap)
{
   /* ggf. falsche Siemens Zeichen/Zeile patchen */
   /* (max col der Siemens A-Serie kommt mit 12 statt 14) */
   if (InfoPtrTerminalCap && (TerminalCap->max_col == 12) &&
       /* speicherbare Displayzeichen > 14 */
       (InfoPtrTerminalCap[2+4] >= 14) &&
       /* full display (graphisches Display) */
       ((InfoPtrTerminalCap[2] & 0xf) == 5)) {
     TerminalCap->max_col = 14;
   }
}

/*******************************************************************************
*******************************************************************************/
void mmfp_SendLocateToUI( uint8 bEnrollIndex, MmTempDataType *DataPtr)
{
  FpMnmmLocateCtxType *LocCtx = mmfp_GetLocateCtx (bEnrollIndex);
  FpMnmmLocateIndType *NewMailPtr;
  uint8 bExtendedN250 = 0;

  if (LocCtx && (NewMailPtr = (FpMnmmLocateIndType*) AllocateMailPacket(UI_TASK, 
      (uint16) (sizeof(FpMnmmLocateIndType) - 1 + 1 +
      (LocCtx->EscToProp ? LocCtx->EscToProp[1] + 2 : 2) +
      (LocCtx->TerminalCap ? 2 : 0))))) {
    uint8 TerminalCapAdditionalOptions = DECT_PP_CAPABILITIES_NONE;
    uint8 TerminalCapValid = 0;
    unsigned int inform_stub = 0;

    EepromRead ((uint16) (EENIR_OFFS(TerminalCapValid)), 
        sizeof (TerminalCapValid), (uint8 *)&TerminalCapValid);
    if (TerminalCapValid |= (1 << bEnrollIndex)) {
      EepromRead ((uint16)(EE_TERMINAL_CAP_ADDITIONAL_OPTIONS (bEnrollIndex)), 
          sizeof (uint8), &TerminalCapAdditionalOptions);
    }
    /*--- DEB_INFO ("{%u}mmfp_SendLocateToUI, alloc_length %u\n", ---*/
      /*--- bEnrollIndex, sizeof (FpMnmmLocateIndType) - 1 + ---*/ 
      /*--- (EscToProp ? EscToProp[1] + 2 : 2)); ---*/  /* testing!!! */

    NewMailPtr->PrimitiveIdentifier = FP_SW_LOCATE_ind;
    NewMailPtr->bLocalNo = (uint8) (bEnrollIndex + 1);
    NewMailPtr->codec_list_capabilities = codec_list_ie_to_byte (&DataPtr->CodecList);
    NewMailPtr->bEscToPropDataArr[0] = 0;
    NewMailPtr->bEscToPropDataArr[1] = 0;
    if (LocCtx->EscToProp) {
      memcpy(NewMailPtr->bEscToPropDataArr, LocCtx->EscToProp, LocCtx->EscToProp[1] + 2);
      if (!strncmp (&LocCtx->EscToProp[2], "\x81\x0B\x74", 3)) {
        uint8 cmd, partlength, length = LocCtx->EscToProp[1] - 3;
        uint8 *data = &LocCtx->EscToProp[5];

        while (length >= 2) {
          cmd = *data++;
          partlength = (*data < length-2) ? *data : (length-2);
          data++;
          switch (cmd) {
            case DECT_UI_ESC_TO_PROP_CMD_VERSION:
              if (partlength >= 4) {
                uint32 VersionInfo = data[0] + (data[1] << 8) + 
                    (data[2] << 16) + (data[3] << 24);

                /*--- DEB_INFO ("{%u}mmfp_SendLocateToUI, DECT_AVM_ESC_TO_PROP_CMD_VERSION, %u.%02u %u.%02u\n", ---*/
                    /*--- bEnrollIndex, data[3], data[2], data[1], data[0]); ---*/
                EepromWrite ((uint16)EE_VERSION_INFO(bEnrollIndex), 4, (uint8 *)&VersionInfo);
              }
              break;
            case DECT_UI_ESC_TO_PROP_CMD_PP_PROP:
              if (partlength >= 2) {
                uint8 language;

                TerminalCapAdditionalOptions &= ~(DECT_PP_CAPABILITIES_PICTURE);
                TerminalCapAdditionalOptions |= (data[1] & DECT_UI_PP_PROP_PICTURE) ? DECT_PP_CAPABILITIES_PICTURE : 0;
                TerminalCapValid |= (1 << bEnrollIndex);
                /*--- DEB_INFO ("{%u}mmfp_SendLocateToUI, DECT_AVM_ESC_TO_PROP_CMD_PP_PROP, %x\n", ---*/
                    /*--- bEnrollIndex, data[1]); ---*/
                language = (data[0] >> 1) & 0x1f;
                EepromWrite ((uint16)(EE_TERMINAL_LANGUAGE(bEnrollIndex)), 1,
                    &language);
              }
              break;
            default:
              break;
          }
          length -= (partlength + 2);
          data += partlength;
        }
      }
    }
    if (LocCtx->TerminalCap) {
      TerminalCapType TerminalCap = {0, 0};
      EmcModelType EmcModel = {DECT_EMC_UNKNOWN, 0};
      uint8 LocateTerminalCapAdditionalOptions = DECT_PP_CAPABILITIES_NONE;

      LocateTerminalCapAdditionalOptions = mmfp_HandleTerminalCapabilities (LocCtx->TerminalCap, 
          &TerminalCap);
      EepromRead ((uint16) (EE_EMC_MODEL(bEnrollIndex)), sizeof (EmcModel), (uint8 *)&EmcModel);
      if (EmcModel.Emc == DECT_EMC_SIEMENS) {
        mmfp_AdjustSiemensTerminalCapabilities (LocCtx->TerminalCap, &TerminalCap);
        if ((TerminalCap.max_row == 2) && 
            (TerminalCapAdditionalOptions & DECT_PP_CAPABILITIES_SIEMENS_NO_GRAPHIC_HEADLINE)) {
          bExtendedN250 = 1;
        }
      }
      NewMailPtr->TerminalCap.max_row = TerminalCap.max_row;
      NewMailPtr->TerminalCap.max_col = TerminalCap.max_col;
      if (TerminalCap.max_row && TerminalCap.max_col) {
        EepromWrite ((uint16) (EE_TERMINAL_CAP(bEnrollIndex)), 
            sizeof (TerminalCap), (uint8 *)&TerminalCap);
        TerminalCapValid |= (1 << bEnrollIndex);
      }
      /* Bei der Anmeldung des Siemens AS28H aendern sich NO_EMISSION zwischen */
      /* ACCESS_RIGHTS_REQ und LOCATE_REQ hin zu gesetzt */
      if ((LocateTerminalCapAdditionalOptions ^ TerminalCapAdditionalOptions) & 
          DECT_PP_CAPABILITIES_NO_EMISSION) {
        TerminalCapAdditionalOptions &= ~DECT_PP_CAPABILITIES_NO_EMISSION;
        TerminalCapAdditionalOptions |= (LocateTerminalCapAdditionalOptions & 
            DECT_PP_CAPABILITIES_NO_EMISSION);
        TerminalCapValid |= (1 << bEnrollIndex);
        inform_stub = 1;
      }
    }
    if (TerminalCapValid & (1 << bEnrollIndex)) {
      EepromWrite ((uint16)(EENIR_OFFS(TerminalCapValid)), 
          sizeof (TerminalCapValid), (uint8 *)&TerminalCapValid);
      EepromWrite ((uint16)(EE_TERMINAL_CAP_ADDITIONAL_OPTIONS(bEnrollIndex)), 
          1, &TerminalCapAdditionalOptions);
    }
    NewMailPtr->TerminalCapAdditionalOptions = TerminalCapAdditionalOptions;
    DeliverMail((uint8*) NewMailPtr);


    if (!(TmpProperties[bEnrollIndex] & DECT_PP_FLAGS_INTERN_LOCATE_SCANNED)) {
      /* inform FpApi about LOCATE_IND when dect_manager is not up yet */
      mmfp_SetTmpProperties (bEnrollIndex, 
          DECT_PP_FLAGS_INTERN_LOCATE_SCANNED | DECT_PP_FLAGS_ALREADY_LOCATED);
    }

    DlSetN250 (bEnrollIndex+1, bExtendedN250);
    if (inform_stub) {
      recDataType *StubMsg;

      /* STUB wegen NO_EMISSION informieren */
      StubMsg = (recDataType *)AllocateMailPacket (FP_CCF_TASK, sizeof (PrimitiveType) + 3);
      StubMsg->PrimitiveIdentifier = FP_MAC_NO_EMISSION_REQ;
      StubMsg->bData[0] = bEnrollIndex + 1;
      StubMsg->bData[1] = 1;
      StubMsg->bData[2] = TerminalCapAdditionalOptions;
      DeliverMail ((uint8 *)StubMsg);
    }
  }
}

/*******************************************************************************
*******************************************************************************/
void mmfp_RecoverNumberOfCodecsInListWithImplicitG726( uint8 *codec_list)
{
    uint8 numberOfCodecs;

    numberOfCodecs = 3;
    if ( codec_list)
    {
        while ( numberOfCodecs && !( *codec_list & ( 0x03 << ( ( numberOfCodecs - 1) * 2))))
            numberOfCodecs--;
        if ( ( numberOfCodecs == 1)
          || ( ( *codec_list & 0x03) 
            && ( *codec_list & 0x0C)))
            numberOfCodecs++;
        *codec_list = ( *codec_list & ~0xC0) | ( ( numberOfCodecs << 6) & 0xC0);
    }
}

/*******************************************************************************
*******************************************************************************/
uint8 mmfp_GetCurrentCodecListCapabilities( uint8 handsetNo)
{
    uint8 codec_list_capabilities;

    EepromRead( ( uint16)EE_HANDSET_PROP( handsetNo - 1), 1, &codec_list_capabilities);
    mmfp_RecoverNumberOfCodecsInListWithImplicitG726( &codec_list_capabilities);
    return codec_list_capabilities;
}

/*******************************************************************************
*******************************************************************************/
void mmfp_RefreshCodecListInEEPROM( uint8 HandsetNo, uint8 new_codec_list)
{
    uint8 old_codec_list;

    if ( ( HandsetNo - 1) < ( PROJCFG_FP_MM_INSTANCES - 1))
        EepromRead( ( uint16)EE_HANDSET_PROP( HandsetNo - 1), 1, &old_codec_list);
    DEB_TRC( "codec_list[%d]: 0x%02x\n", HandsetNo - 1, old_codec_list );
    if ( ( new_codec_list & ~0xC0) != ( old_codec_list & ~0xC0)) // prevent sensless EEPROM write access!
    {
        DEB_TRC( "codec_list[%d]: set to 0x%02x\n", HandsetNo - 1, new_codec_list);
        /* rewrite to FLASH */ 
        new_codec_list = ( new_codec_list & ~0xC0) | ( old_codec_list & 0xC0);
        if ( ( HandsetNo - 1) < ( PROJCFG_FP_MM_INSTANCES - 1))
            EepromWrite( ( uint16)EE_HANDSET_PROP( HandsetNo - 1), 1, &new_codec_list);
    }
}

/*******************************************************************************
*******************************************************************************/
void mmfp_SendHandsetLockedInd( uint8 HandsetNo, uint8 *IPUI, uint8 informStubOnly)
{
    uint16             MailLength;
    ApiFpLockedIndType *HostMail;
    #ifdef CATIQ
    uint8              codec_list_capabilities;
    #endif
    EmcModelType       EmcModel = {DECT_EMC_UNKNOWN, 0};
    uint8              TerminalCapValid;
    TerminalCapType    TerminalCap = {0, 0};
    uint8              terminalCapAdditionalOptions = DECT_PP_CAPABILITIES_NONE;

    MailLength = sizeof( ApiFpLockedIndType);
    if ((HostMail = (ApiFpLockedIndType *)Alloc( MailLength)))
    {
        HostMail->PrimitiveIdentifier = API_FP_LOCKED_IND;
        HostMail->bHandsetNo          = HandsetNo;
        memcpy( HostMail->IPUI, IPUI, 5);
        
        if ( ( lastMacStartStop == 2) || ( lastMacStartStop == 3))
        {
            HostMail->codec_list_global_capabilities = 0;
            HostMail->handset_manufacturer           = 0;
            HostMail->EmcModel.Emc                   = DECT_EMC_UNKNOWN;
            HostMail->EmcModel.Model                 = 0;
            HostMail->TerminalCap.max_row            = 0;
            HostMail->TerminalCap.max_col            = 0;
            HostMail->Version                        = 0;
            HostMail->terminalCapAdditionalOptions   = DECT_PP_CAPABILITIES_REPEATED_PP;
            HostMail->Flags                          = 0;
            DspSendMailToHost( ( uint8 *)HostMail, MailLength);
        }
        else
        {
            #ifdef CATIQ 
            EepromRead( ( uint16)EE_HANDSET_PROP( HandsetNo - 1), 1, &codec_list_capabilities);
            mmfp_RecoverNumberOfCodecsInListWithImplicitG726( &codec_list_capabilities);
            HostMail->codec_list_global_capabilities = codec_list_capabilities;
            #endif
            
            EepromRead( ( uint16)EE_HANDSET_PROP( HandsetNo - 1), 1, &HostMail->handset_manufacturer);
            HostMail->handset_manufacturer &= HANDSET_MANUFACTURER_MASK;
            if (HostMail->handset_manufacturer == HANDSET_MANUFACTURER_EMC_AVAILABLE) {
              EepromRead( ( uint16)( EE_EMC_MODEL( HandsetNo - 1)), sizeof( EmcModel), ( uint8 *)&EmcModel);
            }
            HostMail->EmcModel = EmcModel;
            EepromRead( ( uint16)( EENIR_OFFS( TerminalCapValid)), sizeof( TerminalCapValid), ( uint8 *)&TerminalCapValid);
            if (TerminalCapValid & (1 << (HandsetNo-1))) {
              EepromRead( ( uint16)( EE_TERMINAL_CAP( HandsetNo - 1)), sizeof( TerminalCap), ( uint8 *)&TerminalCap);
              EepromRead( ( uint16)( EE_TERMINAL_CAP_ADDITIONAL_OPTIONS( HandsetNo - 1)), sizeof( uint8), ( uint8 *)&terminalCapAdditionalOptions);
            }
            HostMail->TerminalCap = TerminalCap;
            /* Bei Erstanmeldung ist Version hier noch nicht bekannt (wird beim spaeteren Locate eingetragen) */
            EepromRead ((uint16)(EE_VERSION_INFO(HandsetNo - 1)), 4, (uint8 *)&HostMail->Version);
            HostMail->terminalCapAdditionalOptions = terminalCapAdditionalOptions;
            EepromRead ((uint16)(EE_TERMINAL_LANGUAGE (HandsetNo - 1)), 1,
                (uint8 *)&HostMail->TerminalLanguage);
            HostMail->Flags = 0;
            
            if ( informStubOnly)
            {
                Free( HostMail);
            }
            else
                DspSendMailToHost( ( uint8 *)HostMail, MailLength);

            {
                // send terminal capability to the MAC
                recDataType *newMailPtr;

                newMailPtr = ( recDataType *)AllocateMailPacket( FP_CCF_TASK, sizeof( PrimitiveType) + 3);
                newMailPtr->PrimitiveIdentifier = FP_MAC_NO_EMISSION_REQ;
                newMailPtr->bData[0] = HandsetNo;
                newMailPtr->bData[1] = 1;
                newMailPtr->bData[2] = terminalCapAdditionalOptions;
                DeliverMail( ( uint8 *)newMailPtr);
            }

            {
                // send authenticated key stream to the MAC
                recDataType *newMailPtr;

                newMailPtr = ( recDataType *)AllocateMailPacket( FP_CCF_TASK, sizeof( PrimitiveType) + 17);
                newMailPtr->PrimitiveIdentifier = FP_MAC_AUTH_KEY_STREAM_REQ;
                newMailPtr->bData[0]            = HandsetNo;
                EepromRead( ( uint16)( EEPROM_UAK_1 + ( ( HandsetNo - 1) * UAK_LEN)), UAK_LEN, &newMailPtr->bData[1]);
                DeliverMail( ( uint8 *)newMailPtr);
            }
        }        
    }
}

/*******************************************************************************
*******************************************************************************/
void mmfp_SendHandsetUnlockedInd( uint8 HandsetNo)
{
    uint16               MailLength;
    ApiFpUnlockedIndType *HostMail;

    MailLength = sizeof( ApiFpUnlockedIndType);
    if ( ( HostMail = ( ApiFpUnlockedIndType *)Alloc( MailLength))) 
    {
        HostMail->PrimitiveIdentifier = API_FP_UNLOCKED_IND;
        HostMail->bHandsetNo          = HandsetNo;
        if ( ( lastMacStartStop == 2) || ( lastMacStartStop == 3))
        {
#ifndef REPEATER_USE_STANDARD_PP_ACCOUNTS
            EepromRead( ( uint16)( EEPROM_REPEATED_IPUI_1 + ( 5 * ( HandsetNo - 1))), 5, HostMail->IPUI);
            EepromWrite( ( uint16)( EEPROM_REPEATED_IPUI_1 + ( 5 * ( HandsetNo - 1))), 5, "\xFF\xFF\xFF\xFF\xFF");
#endif
#ifdef REPEATER_USE_STANDARD_PP_ACCOUNTS
            EepromRead( ( uint16)( EEPROM_IPUI_1 + ( 5 * ( HandsetNo - 1))), 5, HostMail->IPUI);
            EepromWrite( ( uint16)( EEPROM_IPUI_1 + ( 5 * ( HandsetNo - 1))), 5, "\xFF\xFF\xFF\xFF\xFF");
#endif
            DspSendMailToHost( ( uint8 *)HostMail, MailLength);
        }
        else
        {
            EepromRead( ( uint16)( EEPROM_IPUI_1 + ( 5 * ( HandsetNo - 1))), 5, HostMail->IPUI);
            DspSendMailToHost( ( uint8 *)HostMail, MailLength);

            {
                // clear terminal capability in the MAC
                recDataType *newMailPtr;

                newMailPtr = ( recDataType*) AllocateMailPacket( FP_CCF_TASK, sizeof( PrimitiveType) + 3);
                newMailPtr->PrimitiveIdentifier = FP_MAC_NO_EMISSION_REQ;
                newMailPtr->bData[0] = HandsetNo;
                newMailPtr->bData[1] = 0;
                newMailPtr->bData[2] = 0;
                DeliverMail( ( uint8 *)newMailPtr);
            }

            {
                // clear authenticated key stream in the MAC
                recDataType *newMailPtr;

                newMailPtr = ( recDataType *)AllocateMailPacket( FP_CCF_TASK, sizeof( PrimitiveType) + 17);
                newMailPtr->PrimitiveIdentifier = FP_MAC_AUTH_KEY_STREAM_REQ;
                newMailPtr->bData[0]            = HandsetNo;
                memset( &newMailPtr->bData[1], 0, UAK_LEN);
                DeliverMail( ( uint8 *)newMailPtr);
            }
        }     
    }
}

/*******************************************************************************
*******************************************************************************/
void mmfp_SendAllLockedHandsets( void)
{
    uint16             indexHandset;
    uint16             wHandsetBitMask = 0;
    uint16             MailLength;
    ApiFpLockedCfmType *HostMail;
    #ifdef CATIQ
    uint8              codec_list_global_capabilities;
    #endif
    EmcModelType       EmcModel;
    uint8              TerminalCapValid;
    TerminalCapType    TerminalCap;
    uint8              terminalCapAdditionalOptions;

    MailLength = sizeof( ApiFpLockedCfmType);
    if ( ( HostMail = ( ApiFpLockedCfmType *)Alloc( MailLength)))
    {
        for ( indexHandset = 0; indexHandset < ( PROJCFG_FP_MM_INSTANCES - 1); indexHandset++)
        {
            // repeater or analyzer mode ?
            if ( ( lastMacStartStop == 2) || ( lastMacStartStop == 3))
            {
#ifndef REPEATER_USE_STANDARD_PP_ACCOUNTS
                EepromRead( ( uint16)( EEPROM_REPEATED_IPUI_1 + ( 5 * indexHandset)), 5, HostMail->IPUI[indexHandset]);
#endif
#ifdef REPEATER_USE_STANDARD_PP_ACCOUNTS
                EepromRead( ( uint16)( EEPROM_IPUI_1 + ( 5 * indexHandset)), 5, HostMail->IPUI[indexHandset]);
#endif
                if ( memcmp( HostMail->IPUI[indexHandset], "\x00\x00\x00\x00\x00", 5) 
                  && memcmp( HostMail->IPUI[indexHandset], "\xFF\xFF\xFF\xFF\xFF", 5))
                {
                    wHandsetBitMask |= ( 1 << ( indexHandset + 1));
                    
                    HostMail->codec_list_global_capabilities[indexHandset] = 0;
                    HostMail->handset_manufacturer[indexHandset]           = 0;
                    HostMail->EmcModel[indexHandset].Emc                   = DECT_EMC_UNKNOWN;
                    HostMail->EmcModel[indexHandset].Model                 = 0;
                    HostMail->TerminalCap[indexHandset].max_row            = 0;
                    HostMail->TerminalCap[indexHandset].max_col            = 0;
                    HostMail->Version[indexHandset]                        = 0;
                    HostMail->terminalCapAdditionalOptions[indexHandset]   = DECT_PP_CAPABILITIES_REPEATED_PP;
                    HostMail->Flags[indexHandset]                          = 0;
                }
            }
            else
            {
                // standard fixed part mode or off
                EepromRead( ( uint16)( EEPROM_IPUI_1 + ( 5 * indexHandset)), 5, HostMail->IPUI[indexHandset]);
                bActiveHandsets[indexHandset] = memcmp( HostMail->IPUI[indexHandset], "\xFF\xFF\xFF\xFF\xFF", 5);
                if ( bActiveHandsets[indexHandset])
                {
                    #ifdef CATIQ
                    EepromRead( ( uint16)EE_HANDSET_PROP( indexHandset), 1, &codec_list_global_capabilities);
                    mmfp_RecoverNumberOfCodecsInListWithImplicitG726( &codec_list_global_capabilities);
                    HostMail->codec_list_global_capabilities[indexHandset] = codec_list_global_capabilities;
                    #endif
                    
                    EepromRead( ( uint16)EE_HANDSET_PROP( indexHandset), 1, &HostMail->handset_manufacturer[indexHandset]);
                    HostMail->handset_manufacturer[indexHandset] &= HANDSET_MANUFACTURER_MASK;
                    if (HostMail->handset_manufacturer[indexHandset] == HANDSET_MANUFACTURER_EMC_AVAILABLE) {
                      EepromRead((uint16)(EE_EMC_MODEL (indexHandset)), 
                        sizeof (EmcModel), (uint8 *)&EmcModel);
                    } else {
                      EmcModel.Emc = DECT_EMC_UNKNOWN;
                      EmcModel.Model = 0;
                    }
                    HostMail->EmcModel[indexHandset] = EmcModel;
                    EepromRead ((uint16) (EENIR_OFFS(TerminalCapValid)), 
                      sizeof (TerminalCapValid), (uint8 *)&TerminalCapValid);
                    if (TerminalCapValid & (1 << indexHandset)) {
                      EepromRead((uint16)(EE_TERMINAL_CAP (indexHandset)), 
                        sizeof (TerminalCap), (uint8 *)&TerminalCap);
                      EepromRead( ( uint16)( EE_TERMINAL_CAP_ADDITIONAL_OPTIONS( indexHandset)), sizeof( uint8), ( uint8 *)&terminalCapAdditionalOptions);
                    } else {
                      TerminalCap.max_row          = 0;
                      TerminalCap.max_col          = 0;
                      terminalCapAdditionalOptions = DECT_PP_CAPABILITIES_NONE;
                    }
                    HostMail->TerminalCap[indexHandset] = TerminalCap;
                    if (EmcModel.Emc == DECT_EMC_AVM) {
                      EepromRead ((uint16)(EE_VERSION_INFO(indexHandset)), 4, 
                          (uint8 *)&HostMail->Version[indexHandset]);
                    } else {
                      HostMail->Version[indexHandset] = 0;
                    }
                    HostMail->terminalCapAdditionalOptions[indexHandset] = terminalCapAdditionalOptions;
                    EepromRead ((uint16) (EE_TERMINAL_LANGUAGE(indexHandset)), 1,
                        (uint8 *)&HostMail->TerminalLanguage[indexHandset]);
                    HostMail->Flags[indexHandset] = mmfp_GetExternTmpProperties (indexHandset);

                    /* bit0 reserved for speakerphone */
                    wHandsetBitMask |= ( 1 << ( indexHandset + 1));

#ifdef undef
                    // suppress fp to go to bed if other pp than AVM and no reation jet
                    if ( !successfullAccessRightsOrLocateSeen[indexHandset] && ( EmcModel.Emc != DECT_EMC_AVM))
                        terminalCapAdditionalOptions &= ~DECT_PP_CAPABILITIES_NO_EMISSION;
#endif                
                    {
                        // send terminal capability to the MAC
                        recDataType *newMailPtr;

                        newMailPtr = ( recDataType*) AllocateMailPacket( FP_CCF_TASK, sizeof( PrimitiveType) + 3);
                        newMailPtr->PrimitiveIdentifier = FP_MAC_NO_EMISSION_REQ;
                        newMailPtr->bData[0] = indexHandset + 1;
                        newMailPtr->bData[1] = 1;
                        newMailPtr->bData[2] = terminalCapAdditionalOptions;
                        DeliverMail( ( uint8 *)newMailPtr);
                    }

                    {
                         // send authenticated key stream to the MAC
                         recDataType *newMailPtr;

                         newMailPtr = ( recDataType *)AllocateMailPacket( FP_CCF_TASK, sizeof( PrimitiveType) + 17);
                         newMailPtr->PrimitiveIdentifier = FP_MAC_AUTH_KEY_STREAM_REQ;
                         newMailPtr->bData[0]            = indexHandset + 1;
                         EepromRead( ( uint16)( EEPROM_UAK_1 + ( indexHandset * UAK_LEN)), UAK_LEN, &newMailPtr->bData[1]);
                         DeliverMail( ( uint8 *)newMailPtr);
                     }
                }
                #ifdef CATIQ
                else {
                    HostMail->codec_list_global_capabilities[indexHandset] = 0;
                    HostMail->Version[indexHandset] = 0;
                }
                #endif
                mmfp_ClrTmpProperties (indexHandset, DECT_PP_FLAGS_ALREADY_LOCATED);
                mmfp_SetTmpProperties (indexHandset, DECT_PP_FLAGS_INTERN_LOCATE_SCANNED);
            }       
        }
        HostMail->PrimitiveIdentifier = API_FP_LOCKED_CFM;
        HostMail->wHandsetBitMask     = wHandsetBitMask;
        DspSendMailToHost( ( uint8 *)HostMail, MailLength);
    }
}

/*******************************************************************************
*******************************************************************************/
void mmfp_ClearAllLockedHandsets( void)
{
    uint16 indexHandset;

    for ( indexHandset = 0; indexHandset < ( PROJCFG_FP_MM_INSTANCES - 1); indexHandset++)
    {
        // repeater or analyzer mode ?
        if ( ( lastMacStartStop == 2) || ( lastMacStartStop == 3))
        {
#ifndef REPEATER_USE_STANDARD_PP_ACCOUNTS
            EepromWrite( ( uint16)( EEPROM_REPEATED_IPUI_1 + ( 5 * indexHandset)), 5, "\xFF\xFF\xFF\xFF\xFF");
#endif
#ifdef REPEATER_USE_STANDARD_PP_ACCOUNTS
            EepromWrite( ( uint16)( EEPROM_IPUI_1 + ( 5 * indexHandset)), 5, "\xFF\xFF\xFF\xFF\xFF");
#endif
        }
    }       
}

/*******************************************************************************
*******************************************************************************/
void mmfp_LockRepeater( uint8 repeaterNumber, uint8 *repeaterId, uint32 repeaterVersion, uint8 repeaterFlags)
{
    uint16                     mailLength;
    ApiFpRepeaterLockedIndType *hostMail;

    // make repeater persistent
    EepromWrite( ( uint16)( EEPROM_REPEATER_ID_2 + ( ( repeaterNumber - 1) * 5)), 5, repeaterId);
    EepromWrite( ( uint16)( EEPROM_REPEATER_VERSION_2 + ( ( repeaterNumber - 1) * 4)), 4, ( uint8 *)&repeaterVersion);
    EepromWrite( ( uint16)( EEPROM_REPEATER_FLAGS_2 + ( repeaterNumber - 1)), 1, &repeaterFlags);
    
    // send id to DECT-Manager
    mailLength = sizeof( ApiFpRepeaterLockedIndType);
    hostMail = ( ApiFpRepeaterLockedIndType *)Alloc( mailLength);
    if ( hostMail)
    {
        hostMail->PrimitiveIdentifier = API_FP_REPEATER_LOCKED_IND;
        hostMail->repeaterNumber      = repeaterNumber;
        memcpy( hostMail->repeaterId, repeaterId, 5);
        hostMail->repeaterVersion     = repeaterVersion;
        hostMail->repeaterFlags       = repeaterFlags;
        DspSendMailToHost( ( uint8 *)hostMail, mailLength);
    }
}

/*******************************************************************************
*******************************************************************************/
void mmfp_UnlockRepeater( uint8 repeaterNumber)
{
    uint16                       mailLength;
    ApiFpRepeaterUnlockedIndType *hostMail;

    // clear to DECT-Manager
    mailLength = sizeof( ApiFpRepeaterUnlockedIndType);
    hostMail = ( ApiFpRepeaterUnlockedIndType *)Alloc( mailLength);
    if ( hostMail)
    {
        hostMail->PrimitiveIdentifier = API_FP_REPEATER_UNLOCKED_IND;
        hostMail->repeaterNumber      = repeaterNumber;
        EepromRead( ( uint16)( EEPROM_REPEATER_ID_2 + ( ( repeaterNumber - 1) * 5)), 5, hostMail->repeaterId);
        DspSendMailToHost( ( uint8 *)hostMail, mailLength);
        
        {
            // clear repeater identification in MAC
            ApiFpRfpiSetReqType *newMailPtr;

            newMailPtr = ( ApiFpRfpiSetReqType *)AllocateMailPacket( FP_CCF_TASK, sizeof( ApiFpRfpiSetReqType));
            if ( newMailPtr)
            {
                newMailPtr->PrimitiveIdentifier = SET_RFPI_REQ;
                newMailPtr->rfpiType            = RFPI_TYPE_REPEATER;
                newMailPtr->rfpiOperationFlags  = 0;
                newMailPtr->rfpiInstance        = repeaterNumber - 1;
                memcpy( newMailPtr->rfpi, "\x00\x00\x00\x00\x00", 5);
                DeliverMail( ( uint8 *)newMailPtr);
            }     
        }
    }

    // clear id
    EepromWrite( ( uint16)( EEPROM_REPEATER_ID_2 + ( ( repeaterNumber - 1) * 5)), 5, "\xFF\xFF\xFF\xFF\xFF");
}

/*******************************************************************************
*******************************************************************************/
void mmfp_SendAllLockedRepeater( void)
{
    uint16                     indexRepeater;
    uint16                     mailLength;
    ApiFpRepeaterLockedCfmType *hostMail;

    mailLength = sizeof( ApiFpRepeaterLockedCfmType);
    hostMail   = ( ApiFpRepeaterLockedCfmType *)Alloc( mailLength);
    if ( hostMail)
    {
        hostMail->PrimitiveIdentifier = API_FP_REPEATER_LOCKED_CFM;
        hostMail->repeaterBitMask     = 0;

        for ( indexRepeater = 0; indexRepeater < 6; indexRepeater++)
        {
            EepromRead( ( uint16)( EEPROM_REPEATER_ID_2 + ( indexRepeater * 5)), 5, hostMail->repeaterId[indexRepeater]);
            EepromRead( ( uint16)( EEPROM_REPEATER_VERSION_2 + ( indexRepeater * 4)), 4, ( uint8 *)&hostMail->repeaterVersion[indexRepeater]);
            EepromRead( ( uint16)( EEPROM_REPEATER_FLAGS_2 + indexRepeater), 1, &hostMail->repeaterFlags[indexRepeater]);
            
            if ( memcmp( hostMail->repeaterId[indexRepeater], "\xFF\xFF\xFF\xFF\xFF", 5)
              && memcmp( hostMail->repeaterId[indexRepeater], "\x00\x00\x00\x00\x00", 5))
                hostMail->repeaterBitMask |= ( 1 << ( indexRepeater + 1));

            {
                // send repeater identification to the MAC
                ApiFpRfpiSetReqType *newMailPtr;

                newMailPtr = ( ApiFpRfpiSetReqType *)AllocateMailPacket( FP_CCF_TASK, sizeof( ApiFpRfpiSetReqType));
                if ( newMailPtr)
                {
                    newMailPtr->PrimitiveIdentifier = SET_RFPI_REQ;
                    newMailPtr->rfpiType            = RFPI_TYPE_REPEATER;
                    newMailPtr->rfpiOperationFlags  = 0;
                    newMailPtr->rfpiInstance        = indexRepeater;
                    memcpy( newMailPtr->rfpi, hostMail->repeaterId[indexRepeater], 5);
                    if ( !memcmp( newMailPtr->rfpi, "\xFF\xFF\xFF\xFF\xFF", 5))
                        memset( newMailPtr->rfpi, 0, 5);
                    DeliverMail( ( uint8 *)newMailPtr);
                }     
            }
        }

        DspSendMailToHost( ( uint8 *)hostMail, mailLength);
    }
}

/*******************************************************************************
*******************************************************************************/
void mmfp_LockRepeatedFixedPart( uint8 *rfpi, uint8 forceIndication)
{
    uint8                               currentRfpi[5];
    uint16                              mailLength;
    ApiFpRepeatedFixedPartLockedIndType *hostMail;

    // is rfpi of repeated fixed part, we are locked to, different ?
    EepromRead( EEPROM_OTHER_PEER_RFPI, 5, currentRfpi);
    if ( forceIndication || ( rfpi && memcmp( currentRfpi, rfpi, 5)))
    {
        // make repeated fixed part persistent
        if ( rfpi)
            EepromWrite( EEPROM_OTHER_PEER_RFPI, 5, rfpi);
        
        // send rfpi to DECT-Manager
        mailLength = sizeof( ApiFpRepeatedFixedPartLockedIndType);
        hostMail = ( ApiFpRepeatedFixedPartLockedIndType *)Alloc( mailLength);
        if ( hostMail)
        {
            hostMail->PrimitiveIdentifier = API_FP_REPEATED_FIXED_PART_LOCKED_IND;
            memcpy( hostMail->rfpi, currentRfpi, 5);
            DspSendMailToHost( ( uint8 *)hostMail, mailLength);
        }
    }     
}

/*******************************************************************************
*******************************************************************************/
void mmfp_UnlockRepeatedFixedPart( uint8 *rfpi)
{
    uint16                                mailLength;
    ApiFpRepeatedFixedPartUnlockedIndType *hostMail;

    // send cleard rfpi to DECT-Manager
    mailLength = sizeof( ApiFpRepeatedFixedPartUnlockedIndType);
    hostMail = ( ApiFpRepeatedFixedPartUnlockedIndType *)Alloc( mailLength);
    if ( hostMail)
    {
        hostMail->PrimitiveIdentifier = API_FP_REPEATED_FIXED_PART_UNLOCKED_IND;
        memcpy( hostMail->rfpi, rfpi, 5);
        DspSendMailToHost( ( uint8 *)hostMail, mailLength);
    }

    // clear old base in stub and search new base in pairing mode
    {
        FpMacTraceControlReqType *traceControlMailPtr;

        traceControlMailPtr = ( FpMacTraceControlReqType *)AllocateMailPacket( FP_CCF_TASK, sizeof( FpMacTraceControlReqType) + 8);
        traceControlMailPtr->PrimitiveIdentifier = FP_MAC_TRACE_CONTROL_REQ;
        traceControlMailPtr->bInstance           = 0;
        traceControlMailPtr->bData[0]            = 7;
        traceControlMailPtr->bData[1]            = 0;
        traceControlMailPtr->bData[2]            = 5;
        memset( &traceControlMailPtr->bData[3], 0, 5);
    }

    // clear repeated fixed part
    EepromWrite( EEPROM_OTHER_PEER_RFPI, 5, "\xFF\xFF\xFF\xFF\xFF");
}

/*******************************************************************************
*******************************************************************************/
void mmfp_LockUle( struct ExtAccountControlSet *recordData)
{
    uint16                mailLength;
    ApiFpUleLockedIndType *hostMail;

    // indicate ULR to to DECT-Manager
    mailLength = sizeof( ApiFpUleLockedIndType);
    hostMail = ( ApiFpUleLockedIndType *)Alloc( mailLength);
    if (hostMail)
    {
        hostMail->PrimitiveIdentifier = API_FP_ULE_LOCKED_IND;
        hostMail->Ule.Number          = recordData->accountNumber;
        memcpy( hostMail->Ule.IPUI, recordData->ipui, sizeof( hostMail->Ule.IPUI));
        hostMail->Ule.Flags           = 0;
        hostMail->Ule.Version         = 0;
        DspSendMailToHost( ( uint8 *)hostMail, mailLength);
    }
}

/*******************************************************************************
*******************************************************************************/
void mmfp_UnlockUle( uint16 uleNumber)
{
    uint16                      recordIndex = 0;
    uint8                       recordLength;
    struct ExtAccountControlSet *recordData;
    uint16                  mailLength;
    ApiFpUleUnlockedIndType *hostMail;

    while ( !EepromReadExtRecord( recordIndex, &recordLength, ( uint8 **)&recordData))
    {
        if ( memcmp( recordData->ipui, "\x00\x00\x00\x00\x00", 5) 
          && memcmp( recordData->ipui, "\xFF\xFF\xFF\xFF\xFF", 5)
          && ( recordData->accountNumber == uleNumber))
            EepromDeleteExtRecord( recordIndex);
        else
            recordIndex++;
    }

    // confirm clear ULE to DECT-Manager
    mailLength = sizeof( ApiFpUleUnlockedIndType);
    hostMail = ( ApiFpUleUnlockedIndType *)Alloc( mailLength);
    if ( hostMail)
    {
        hostMail->PrimitiveIdentifier = API_FP_ULE_UNLOCKED_IND;
        hostMail->Number              = uleNumber;
        DspSendMailToHost( ( uint8 *)hostMail, mailLength);
    }
}

/*******************************************************************************
*******************************************************************************/
void mmfp_SendAllLockedUles( void)
{
    uint16                      recordIndex = 0;
    uint16                      recordTotalCount = 0;
    uint16                      recordCount = 0;
    uint8                       recordLength;
    struct ExtAccountControlSet *recordData;
    uint32                      mailLength;
    ApiFpUleLockedCfmType       *hostMail;

    while ( !EepromReadExtRecord( recordIndex, &recordLength, ( uint8 **)&recordData))
    {
        if ( memcmp( recordData->ipui, "\x00\x00\x00\x00\x00", 5) && memcmp( recordData->ipui, "\xFF\xFF\xFF\xFF\xFF", 5))
            recordTotalCount++;
        recordIndex++;
    }

    mailLength = sizeof( ApiFpUleLockedCfmType) + recordTotalCount * sizeof( ApiFpUlePropertiesType);
    hostMail   = ( ApiFpUleLockedCfmType *)Alloc( mailLength);
    if (hostMail)
    {
        ApiFpUlePropertiesType *uleProperties = 0;

        hostMail->PrimitiveIdentifier = API_FP_ULE_LOCKED_CFM;
        hostMail->UleCnt              = recordTotalCount;
        
        recordIndex = 0;
        while ( !EepromReadExtRecord( recordIndex, &recordLength, ( uint8 **)&recordData))
        {
            if ( memcmp( recordData->ipui, "\x00\x00\x00\x00\x00", 5) && memcmp( recordData->ipui, "\xFF\xFF\xFF\xFF\xFF", 5))
            {
                memcpy( hostMail->UleData 
                      + ( recordCount * sizeof( uleProperties->Number)), 
                        &recordData->accountNumber, sizeof( uleProperties->Number));
                memcpy( hostMail->UleData 
                      + ( recordTotalCount * sizeof( uleProperties->Number)) 
                      + ( recordCount * sizeof( uleProperties->IPUI)), 
                        recordData->ipui, sizeof( uleProperties->IPUI));
                memset( hostMail->UleData 
                      + ( recordTotalCount * sizeof( uleProperties->Number)) 
                      + ( recordTotalCount * sizeof( uleProperties->IPUI)) 
                      + ( recordCount * sizeof( uleProperties->Flags)), 
                        0, sizeof( uleProperties->Flags));
                memset( hostMail->UleData 
                      + ( recordTotalCount * sizeof( uleProperties->Number)) 
                      + ( recordTotalCount * sizeof( uleProperties->IPUI)) 
                      + ( recordTotalCount * sizeof( uleProperties->Flags)) 
                      + ( recordCount * sizeof( uleProperties->Version)), 
                        0, sizeof( uleProperties->Version));
                recordCount++;
            }
            recordIndex++;
        }

#ifdef undef        
        /* aus Kompatibilitaetsgruenden alle Parameter einzeln kopieren */
        for (i = 0; i < UleCnt; i++) {
           Ule.Number = 17 + i;         /* to do: change this with eeprom values */
           memcpy (UleData, &Ule.Number, sizeof (Ule.Number));
           UleData += sizeof (Ule.Number);
        }
        for (i = 0; i < UleCnt; i++) {
           memcpy (Ule.IPUI, "\x01\x02\x03\x00\x00", 5);   /* to do: change this with eeprom values */
           Ule.IPUI[3] = i >> 8;        /* to do: change this with eeprom values */
           Ule.IPUI[4] = i & 0xff;      /* to do: change this with eeprom values */
           memcpy (UleData, &Ule.IPUI, sizeof (Ule.IPUI));
           UleData += sizeof (Ule.IPUI);
        }
        for (i = 0; i < UleCnt; i++) {
           Ule.Flags = 0;               /* to do: change this with eeprom values */
           memcpy (UleData, &Ule.Flags, sizeof (Ule.Flags));
           UleData += sizeof (Ule.Flags);
        }
        for (i = 0; i < UleCnt; i++) {
                                        /* Highbyte: FW-Major, Lowbyte: HW-Minor */
           Ule.Version = 0x00010000;    /* to do: change this with eeprom values */
           memcpy (UleData, &Ule.Version, sizeof (Ule.Version));
           UleData += sizeof (Ule.Version);
        }
        /* ... damit hier kompatibel weitere Parameter nachfolgen koennen */
#endif
        DspSendMailToHost( ( uint8 *)hostMail, mailLength);
    }
}

/****************************************************************************
****************************************************************************/
void RandomGenerator(uint8 *DataPtr)
{
    get_random_bytes( DataPtr, 8);
}

/****************************************************************************
****************************************************************************/
static unsigned char extract_siemens_model (unsigned char *buf, unsigned int *headline)
{
  *headline = 0;
  if (((esc_ie_p_t)(void *)buf)->identifier == MSG_INFO_EL_ESCAPE_TO_PROP) {
    if (((esc_ie_p_t)(void *)buf)->discriminator_type == MSG_ESC_TO_PROP_DISCR_TYPE_EMC) {
      unsigned int length = ((esc_ie_p_t)(void *)buf)->length;

      if (length < 5) {
        return (DECT_EMC_MODEL_UNKNOWN);
      } else {
        length -= 3;
        buf = (unsigned char *)(((esc_ie_p_t)(void *)buf) + 1);
        while (length >= 2) {
          if (*buf == 0x29) {
            if (buf[1] < 4) {
              return (DECT_EMC_SIEMENS_MODEL_PRE_4000);
            } else {
              /* to check: wird ueber das unterste Bit wirklich die Headline signalisiert? */
              if ((length >= 3) && (buf[2] & 0x1)) {
                *headline = 1;
              }
              return (DECT_EMC_MODEL_UNKNOWN);
            }
          }
          length -= ((length >= (unsigned int)(2 + buf[1])) ? (unsigned int)(2 + buf[1]) : length);
          buf += 2 + buf[1];
        }
      }
    }
  }
  return DECT_EMC_SIEMENS_MODEL_PRE_4000;
}

/*******************************************************************************
*******************************************************************************/
static void ClearState(void)
{
   #ifdef PCCOMPILE
      printf("ClearState, mmei %d, Ti%d, state %d\n", bMmei, bTi, FpMmDataPtr->State);
   #endif

   if(FpMmDataPtr->bDataPtr != NULL)
   {
      if(FpMmDataPtr->bDataPtr->bIwuPtr != NULL)
      {
         Free(FpMmDataPtr->bDataPtr->bIwuPtr);
      }
      Free(FpMmDataPtr->bDataPtr);
      FpMmDataPtr->bDataPtr = NULL;
   }

   StopTimer((TimerIdentifier) (FP_MM_TIMER_0_0 + bMmei + bTi*PROJCFG_FP_MM_INSTANCES));

   // release MM instance
   FpMmDataPtr->State = st_IDLE;
}


/****************************************************************************
****************************************************************************/
void FpMmReleaseLinkReq(uint8 bNotification, uint16 Line) // TRUE=link still required, FALSE: not
{
   UNUSED_PARAM(Line);
   DEB_INFO ("[%u](%u)FpMmReleaseLinkReq, send FP_LCE_MM_RELEASE_LINK_REQ from %u\n",
     bMmei, bTi, Line);
   SendMailP3(FP_DLC_LCE_TASK, FP_LCE_MM_RELEASE_LINK_REQ, bMmei, TransIdArr[bTi]  /*FpMmDataPtr->bCcTransId*/, bNotification);  // Normal release

   ClearState();
}

/*******************************************************************************
*******************************************************************************/
void SendAuthReply(uint8 *bResPtr, uint8 *bRsPtr)
{
   FpAuthenticationReplyType * NewMailPtr;
   uint8 bLength;

   if(bRsPtr == NULL)
      bLength = sizeof(FpAuthenticationReplyType);
   else
      bLength = sizeof(FpAuthenticationReplyType) + sizeof(IeRsType);


   NewMailPtr = (FpAuthenticationReplyType*) AllocateMailPacket(FP_DLC_LCE_TASK, bLength);
   NewMailPtr->PrimitiveIdentifier = FP_MM_DATA_REQ;
   NewMailPtr->bInstance = bMmei;
   NewMailPtr->bLength = (uint8) (bLength - sizeof(PrimitiveType) - 2);
   NewMailPtr->bTI_PD = TransIdArr[bTi];   //FpMmDataPtr->bCcTransId;
   NewMailPtr->bMessageType = MM_AUTHENTICATION_REP;

   NewMailPtr->Res.bMessageType = IE_RES;
   NewMailPtr->Res.bInfoLength = sizeof(IeResType) - 2;
   memcpy(NewMailPtr->Res.bResField, bResPtr, 4);

   if(bRsPtr != NULL)
   {
      IeRsType * InfoPtr;

      InfoPtr = (IeRsType*) (((uint8*) NewMailPtr) + sizeof(FpAuthenticationReplyType));
      InfoPtr->bMessageType = IE_RS;
      InfoPtr->bInfoLength = 8;
      memcpy(InfoPtr->bRsField, bRsPtr, 8);
   }
   DeliverMail((uint8*) NewMailPtr);
}

/*******************************************************************************
*******************************************************************************/
void FpMmPrepareTerminateAccessRights (IePortableIdentityIpuiType *IpuiPtr, 
    IeFixedIdentityType *ParkPtr)
{
   recDataType *NewMailPtr;
   uint8 bLength = 0;

   if (IpuiPtr) {
      bLength += IpuiPtr->bInfoLength + 2;
   }
   if (ParkPtr) {
      bLength += ParkPtr->bInfoLength + 2;
   }

   NewMailPtr = ( recDataType *)AllocateMailPacket( FP_MM_TASK, ( uint16)( sizeof( PrimitiveType) + 3 + bLength));
   /* ueber diese Primitive wird ggf. der Verwaltungsdatensatz (per bTi) umgeschaltet */
   NewMailPtr->PrimitiveIdentifier = FP_MNMM_FT_TERM_ACC_RIGHTS_REQ;
   NewMailPtr->bData[0] = bMmei;
   /* ggf releasten Link wieder mit bEnrollIndex aufsetzen */
   NewMailPtr->bData[1] = FpMmDataPtr->bDataPtr->bEnrollIndex;
   NewMailPtr->bData[2] = bLength;
   if (IpuiPtr) {
     memcpy (&NewMailPtr->bData[3], IpuiPtr, IpuiPtr->bInfoLength + 2);
   }
   if (ParkPtr) {
     memcpy (&NewMailPtr->bData[3 + (IpuiPtr ? IpuiPtr->bInfoLength + 2 : 0)], 
         ParkPtr, ParkPtr->bInfoLength + 2);
   }
   DeliverMail((uint8*) NewMailPtr);
}

/*******************************************************************************
*******************************************************************************/
void SendAccessRightsAccept_or_TerminateRequest( uint8 bMessageType, uint8 bPpNr)
{
    FpAccessRightsAcceptType *NewMailPtr;
    uint8                    bLength;
    WORD                     ieBufferLengthFlexPart;
    EmcModelType EmcModel = {DECT_EMC_UNKNOWN, 0};
    #if defined(PROTOCOL_SWISSVOICE_COMPATIBLE)
    acip_ie_p_t lv_my_acip_ie_1_p = NULL, lv_my_acip_ie_2_p = NULL;
    #endif

    bLength                = sizeof( FpAccessRightsAcceptType);
    ieBufferLengthFlexPart = 0;

    if ( bMessageType == MM_ACCESS_RIGHTS_ACC) 
    {
        #if defined(PROTOCOL_SWISSVOICE_COMPATIBLE)
        u8 HandsetFacilities;

        if ( ( bPpNr - 1) < ( PROJCFG_FP_MM_INSTANCES - 1))
        {
            EepromRead( ( uint16)( EEIR_OFFS( handset_prop) + ( bPpNr - 1)), 1, &HandsetFacilities);
            if ((HandsetFacilities & HANDSET_MANUFACTURER_MASK) == HANDSET_MANUFACTURER_EMC_AVAILABLE) {
              EepromRead ((uint16) (EE_EMC_MODEL(bPpNr - 1)), 
                sizeof (EmcModel), (uint8 *)&EmcModel);
            }
        }
        else
        {
            HandsetFacilities = extAuthSets[bPpNr - 1].account.handsetFacilities;
            memcpy( &EmcModel, &extAuthSets[bPpNr - 1].account.emcModel, sizeof( EmcModel));
        }

        if (((HandsetFacilities & HANDSET_MANUFACTURER_MASK) == HANDSET_MANUFACTURER_SV) ||
            (EmcModel.Emc == DECT_EMC_SV)) {
            phone_number_t lv_hs_nr;

            bLength += sizeof( iwu_ie_t) + 1; /* +1: acip revision */
            /* confirm requested handset subscriber number */
            lv_my_acip_ie_1_p = acip_fetch_acip_ie_buffer( ACIP_MOBILITY_FT,
                                                           ACIP_MS_SUBSCRIBER_NUMBER_FE, 
                                                           ACIP_SET_CFM_FA, 
                                                           FALSE);
            lv_hs_nr.length        = 2;
            lv_hs_nr.id_and_type   = ( MSG_CPN_TON_UNKNOWN | MSG_CPN_NMPLAN_UNKNOWN | EXTENSION_BIT);
            lv_hs_nr.cp_address[0] = bPpNr + '0';

            acip_write_phone_number( lv_my_acip_ie_1_p, 
                                     &lv_hs_nr);
            bLength += get_sizeof_acip_ie( lv_my_acip_ie_1_p);

            /* send country customer configuration */
            lv_my_acip_ie_2_p = acip_fetch_acip_ie_buffer( ACIP_MAIN_FT,
                                                           ACIP_MAIN_FE, 
                                                           ACIP_NOTIFY_FA | ACIP_V_BIT, 
                                                           FALSE);
            acip_write_u8( lv_my_acip_ie_2_p, ACIP_CNT_CST_CONFIG_NFY);
            acip_write_u8(lv_my_acip_ie_2_p, ACIP_GERMANY_CNT);
            acip_write_u8(lv_my_acip_ie_2_p, ACIP_SWISSVOICE_CST);
            bLength += get_sizeof_acip_ie( lv_my_acip_ie_2_p);
            DEB_INFO( "SendLocateAccept, is swissvoice\n");
        } 
#if !defined(NDEBUG)
        else 
            DEB_INFO( "SendLocateAccept, no swissvoice, %d, %p\n", bMessageType, FpMmDataPtr->bDataPtr->bIwuPtr);
#endif
        #endif
    
        if ( EmcModel.Emc == DECT_EMC_AVM)
            bLength += sizeof( IeModelIdType);

/*T*/
//        bLength += 17;
/*T*/

        #if defined(CATIQ)
        if ( FpMmDataPtr->bDataPtr->CodecList.bMessageType == IE_CODEC_LIST)
            bLength += LEN_IE_CODEC_LIST( &FpMmDataPtr->bDataPtr->CodecList);
        #endif
    }

    #if defined( MM_FP_ZAP_SUPPORT) || defined( MM_FP_SERVICE_CLASS_SUPPORT)
    if( bMessageType == MM_ACC_RIGHTS_TERMINATE_REQ)
    {
        #ifdef MM_FP_ZAP_SUPPORT
        bLength -= ( uint8)sizeof( IeZapType);
        #endif
        #ifdef MM_FP_SERVICE_CLASS_SUPPORT
        bLength -= ( uint8)sizeof( IeSerClassType);
        #endif
    }
    #endif

    NewMailPtr = ( FpAccessRightsAcceptType *)AllocateMailPacket( FP_DLC_LCE_TASK, bLength);
    NewMailPtr->PrimitiveIdentifier = FP_MM_DATA_REQ;
    NewMailPtr->bInstance           = bMmei;
    NewMailPtr->bLength             = sizeof( FpAccessRightsAcceptType) - sizeof( PrimitiveType) - 2;
    NewMailPtr->bTI_PD              = TransIdArr[bTi];   //FpMmDataPtr->bCcTransId;
    NewMailPtr->bMessageType        = bMessageType;

    // Portable Identity, IPUI
    NewMailPtr->PortableIdentity.bMessageType = IE_PORT_ID;
    NewMailPtr->PortableIdentity.bInfoLength  = sizeof( IePortableIdentityIpuiType) - 2;
    NewMailPtr->PortableIdentity.bType        = 0x80 | 0x00;  // IPUI
    NewMailPtr->PortableIdentity.bLength      = 0x80 | 40;
    if ( ( bPpNr - 1) < ( PROJCFG_FP_MM_INSTANCES - 1))
        EepromRead( ( uint16)( EEPROM_IPUI_1 + 5 * ( bPpNr - 1)), 5, NewMailPtr->PortableIdentity.bIpui);
    else
        memcpy( NewMailPtr->PortableIdentity.bIpui, extAuthSets[bPpNr - 1].account.ipui, 5);

    // Fixed Identity
    NewMailPtr->FixedIdentity.bMessageType = IE_FIXED_ID;
    NewMailPtr->FixedIdentity.bInfoLength  = sizeof( IeFixedIdentityType) - 2;
    NewMailPtr->FixedIdentity.bType        = 0xA0;    //0x80 | 0x00;
    NewMailPtr->FixedIdentity.bLength      = 0x80 | (36 + 1);
    EepromRead( EEPROM_RFPI, 5, NewMailPtr->FixedIdentity.bPark);

    #ifdef MM_FP_ZAP_SUPPORT
    if( bMessageType == MM_ACCESS_RIGHTS_ACC)
    {
        NewMailPtr->Zap.bMessageType = IE_ZAP;
        NewMailPtr->Zap.bInfoLength  = 0x01;
        NewMailPtr->Zap.bZapValue    = 0x00;
    }
    else
        NewMailPtr->bLength -= (uint8)sizeof( IeZapType);
    #endif

    #ifdef MM_FP_SERVICE_CLASS_SUPPORT
    if ( bMessageType == MM_ACCESS_RIGHTS_ACC)
    {
        NewMailPtr->ServiceClass.bMessageType   = IE_SER_CLASS;
        NewMailPtr->ServiceClass.bInfoLength    = 0x01;
        NewMailPtr->ServiceClass.bSerClassValue = 0x06;
    }
    else
        NewMailPtr->bLength -= (uint8)sizeof( IeSerClassType);
    #endif

    #if defined(PROTOCOL_SWISSVOICE_COMPATIBLE)
    if ( lv_my_acip_ie_1_p)
    {
        IeIwuToIwuInfoBsHsType *TmpPtr = ( IeIwuToIwuInfoBsHsType*)( ( ( uint8*)NewMailPtr) + ( sizeof( PrimitiveType) + 2 + NewMailPtr->bLength));
        acip_buffer_p_t AcipPtr = (acip_buffer_p_t)TmpPtr;

        acip_init_acip_buffer( AcipPtr, ACIP_MAIN_FT);
        acip_append_infoel_ll( AcipPtr, lv_my_acip_ie_1_p);
        acip_append_infoel_ll( AcipPtr, lv_my_acip_ie_2_p);

        // update flex part length
        ieBufferLengthFlexPart += ( 2 + TmpPtr->bInfoLength);
        /*--- DEB_INFO ("SendLocateAccept, send ACIP %*B\n", ---*/
        /*--- ((iwu_ie_p_t)TmpPtr)->length + 2, TmpPtr); ---*/
    }
    if(lv_my_acip_ie_1_p != NULL)
    {
        Free( lv_my_acip_ie_1_p);
    }
    if(lv_my_acip_ie_2_p != NULL)
    {
        Free( lv_my_acip_ie_2_p);
    }
    #endif

    if ((bMessageType == MM_ACCESS_RIGHTS_ACC) && (EmcModel.Emc == DECT_EMC_AVM)) {
        IeModelIdType *TmpPtr = ( IeModelIdType *)( ( ( uint8*)NewMailPtr) + ( sizeof( PrimitiveType) + 2 + NewMailPtr->bLength));

        TmpPtr->bMessageType        = IE_MODEL_ID;
        TmpPtr->bInfoLength         = 3;
        TmpPtr->bManic_msbs         = DECT_EMC_AVM >> 8;
        TmpPtr->bManic_lsbs         = DECT_EMC_AVM & 0xff;
        TmpPtr->bModic              = 1;    /* MODEL_ID */

        // update flex part length
        ieBufferLengthFlexPart += ( 2 + TmpPtr->bInfoLength);
    }

/*T*/
/*
{
        // RTX RFPI: 00 0C D0 EE 90
        // IWU To IWU: 77 06 c0 81 00 00 06 00
        // Codec List: 7c 07 90 03 00 01 02 00 84
        uint8 *tempPtr = ( uint8 *)( ( ( uint8*)NewMailPtr) + ( sizeof( PrimitiveType) + 2 + NewMailPtr->bLength));
       
        tempPtr[0] = 0x77;
        tempPtr[1] = 0x06;
        tempPtr[2] = 0xC0;
        tempPtr[3] = 0x81;
        tempPtr[4] = 0x00;
        tempPtr[5] = 0x00;
        tempPtr[6] = 0x06;
        tempPtr[7] = 0x00;
        
        tempPtr[8] = 0x7C;
        tempPtr[9] = 0x07;
        tempPtr[10] = 0x90;
        tempPtr[11] = 0x03;
        tempPtr[12] = 0x00;
        tempPtr[13] = 0x01;
        tempPtr[14] = 0x02;
        tempPtr[15] = 0x00;
        tempPtr[16] = 0x84;
        
        ieBufferLengthFlexPart += 17;
    }
*/
/*T*/

    #if defined(CATIQ)
    if ( ( bMessageType == MM_ACCESS_RIGHTS_ACC)
      && ( FpMmDataPtr->bDataPtr->CodecList.bMessageType == IE_CODEC_LIST))
    {
        IE_InsertInfoElementByIndex( IE_SYNTH_INDEX_APPEND,
                                     ( ( BYTE *)NewMailPtr) + sizeof( PrimitiveType) + 2 + NewMailPtr->bLength,
                                     &ieBufferLengthFlexPart,
                                     bLength - ( sizeof( PrimitiveType) + 2 + NewMailPtr->bLength),
                                     ( BYTE *)&FpMmDataPtr->bDataPtr->CodecList,
                                     0);
    }
    #endif

    // append length of flexible part after standard struct
    NewMailPtr->bLength += ieBufferLengthFlexPart;
            
    /*--- DEB_INFO ("SendLocateAccept, send ies %*B\n", ---*/
    /*--- NewMailPtr->bLength, &NewMailPtr->PortableIdentity); ---*/    /* testing!!! */
    DeliverMail( ( uint8 *)NewMailPtr);

#ifdef undef
    if ((bMessageType == MM_ACCESS_RIGHTS_ACC) && (EmcModel.Emc == DECT_EMC_SIEMENS)) {
      FpSwIwuToIwuReqType *pMail;

      pMail=(FpSwIwuToIwuReqType *) AllocateMailPacket (PROTOCOLMAPTASK, 
          sizeof (FpSwIwuToIwuReqType) - 1 + 7);
      pMail->Primitive=FP_SW_IWUTOIWU_ind;
      pMail->ei=0;
      pMail->Length=7;
      pMail->Emc = EmcModel.Emc;
      pMail->IwuData[0] = IE_ESC_TO_PROP;
      pMail->IwuData[1] = 5;
      pMail->IwuData[2] = DISC_EMC;
      pMail->IwuData[3] = (uint8)(EmcModel.Emc>>8);
      pMail->IwuData[4] = (uint8)(EmcModel.Emc&0x00ff);
      pMail->IwuData[5] = 0x13;
      pMail->IwuData[6] = 0x00;
      DeliverMail ((uint8 *)pMail);
    }
#endif
    if ( ( bMessageType == MM_ACCESS_RIGHTS_ACC) && ( bPpNr && ( bPpNr <= PROJCFG_FP_MM_INSTANCES)))
       successfullAccessRightsOrLocateSeen[bPpNr-1] = 1;
}

/*******************************************************************************
*******************************************************************************/
void SendLocateAccept( uint8 bPpNr)
{
   FpLocateAcceptType * NewMailPtr;
   uint8 bProprietaryLength = 0, bLength, bHandsetManufacturer;
   uint8 *bInformationPtr;
   EmcModelType EmcModel = {DECT_EMC_UNKNOWN, 0};

   bLength = sizeof(FpLocateAcceptType);

   EepromRead (EE_HANDSET_PROP (bPpNr - 1), 1, &bHandsetManufacturer);
   bHandsetManufacturer &= HANDSET_MANUFACTURER_MASK;
   if (bHandsetManufacturer == HANDSET_MANUFACTURER_EMC_AVAILABLE) {
      EepromRead ((EE_EMC_MODEL (bPpNr - 1)), sizeof (EmcModel), (uint8 *)&EmcModel);
      if (EmcModel.Emc == DECT_EMC_AVM) {
         bProprietaryLength = 6;
         bLength += bProprietaryLength + 5;
      }
   }

/*T*/
//    bLength += 18;
/*T*/

   #if defined(CATIQ)
   if ( FpMmDataPtr->bDataPtr->CodecList.bMessageType == IE_CODEC_LIST )
   {    /* FpLocateAcceptType contains with length 0 */ 
        bLength +=  LEN_IE_CODEC_LIST( &FpMmDataPtr->bDataPtr->CodecList );
   }
   #endif

/*T*/
#ifdef ULE_FEATURE
   bLength += 9;
#endif // ifdef ULE_FEATURE
/*T*/

   NewMailPtr = (FpLocateAcceptType*) AllocateMailPacket(FP_DLC_LCE_TASK, bLength);
   NewMailPtr->PrimitiveIdentifier = FP_MM_DATA_REQ;
   NewMailPtr->bInstance = bMmei;
   NewMailPtr->bLength = (uint8) (bLength - sizeof(PrimitiveType) - 2);
   NewMailPtr->bTI_PD = TransIdArr[bTi];
   NewMailPtr->bMessageType = MM_LOC_ACC;

   // Portable Identity, TPUI
   NewMailPtr->PortableIdentity.bMessageType = IE_PORT_ID;
   NewMailPtr->PortableIdentity.bInfoLength = sizeof(IePortableIdentityTpuiType) - 2;
   NewMailPtr->PortableIdentity.bType = 0x80 | 0x20;  // IPUI
   NewMailPtr->PortableIdentity.bLength = 0x80 | 20;   // 20 bits
   NewMailPtr->PortableIdentity.bTpui[0] = DEFAULT_TPUI_0;
    
    if ( bPpNr < PROJCFG_FP_MM_INSTANCES)
    {
        NewMailPtr->PortableIdentity.bTpui[1] = DEFAULT_TPUI_1;
        NewMailPtr->PortableIdentity.bTpui[2] = (uint8) (DEFAULT_TPUI_2 | bPpNr);
    }
    else
    {
        NewMailPtr->PortableIdentity.bTpui[1] = ( uint8)( ( ( DEFAULT_ULE_BASE_TPUI + extAuthSets[bPpNr-1].account.accountNumber) & 0xFF00) >> 8);
        NewMailPtr->PortableIdentity.bTpui[2] = ( uint8)( ( DEFAULT_ULE_BASE_TPUI + extAuthSets[bPpNr-1].account.accountNumber) & 0x00FF);
    }

   // Location area.
   NewMailPtr->LocationArea.bMessageType = IE_LOC_AREA;
   NewMailPtr->LocationArea.bInfoLength = sizeof(IeLocAreaType) - 2;
   NewMailPtr->LocationArea.bLocAreaLevel = 0x24 | 0x40; // Li-type=01

   bInformationPtr = ((uint8*) NewMailPtr) + sizeof(FpLocateAcceptType);

   if (EmcModel.Emc == DECT_EMC_AVM) {
      /* erstmal nur fuer AVM-PPs: DECT UI Versionsinfo */
      ((IeEscapeToProprietaryType*) bInformationPtr)->bMessageType = IE_ESC_TO_PROP;
      ((IeEscapeToProprietaryType*) bInformationPtr)->bInfoLength = bProprietaryLength + 3;
      ((IeEscapeToProprietaryType*) bInformationPtr)->bIeDiscType = DISC_EMC;
      ((IeEscapeToProprietaryType*) bInformationPtr)->bIeDiscHighByte = (DECT_EMC_AVM>>8);
      ((IeEscapeToProprietaryType*) bInformationPtr)->bIeDiscLowByte = (DECT_EMC_AVM&0x00ff);
      ((IeEscapeToProprietaryType*) bInformationPtr)->bData[0] = DECT_UI_ESC_TO_PROP_CMD_VERSION;
      ((IeEscapeToProprietaryType*) bInformationPtr)->bData[1] = 4; /* Laenge */
      /* low/high Byte der HWRevision */
      EepromRead (EEPROM_BASE_HW_VERSION, 2, &((IeEscapeToProprietaryType*) bInformationPtr)->bData[2]);
      /* dect_manager minor Version, major Version */
      EepromRead (EEPROM_BASE_FW_VERSION, 2, &((IeEscapeToProprietaryType*) bInformationPtr)->bData[4]);
      bInformationPtr += bProprietaryLength + 2 + 3; 
   }

/*T*/
/*   
    // IWU To IWU: 77 07 c0 81 00 00 0c c0 00
    // Codec List: 7c 07 90 03 00 01 02 00 84
    bInformationPtr[0] = 0x77;
    bInformationPtr[1] = 0x07;
    bInformationPtr[2] = 0xC0;
    bInformationPtr[3] = 0x81;
    bInformationPtr[4] = 0x00;
    bInformationPtr[5] = 0x00;
    bInformationPtr[6] = 0x0C;
    bInformationPtr[7] = 0xC0;
    bInformationPtr[8] = 0x00;
    
    bInformationPtr[9] = 0x7C;
    bInformationPtr[10] = 0x07;
    bInformationPtr[11] = 0x90;
    bInformationPtr[12] = 0x03;
    bInformationPtr[13] = 0x00;
    bInformationPtr[14] = 0x01;
    bInformationPtr[15] = 0x02;
    bInformationPtr[16] = 0x00;
    bInformationPtr[17] = 0x84;
    
    bInformationPtr += 18;
*/
/*T*/

#if defined(CATIQ)
   if ( FpMmDataPtr->bDataPtr->CodecList.bMessageType == IE_CODEC_LIST)
   {
        uint8 codec_list_global_capabilities;
        
        memcpy( bInformationPtr, &FpMmDataPtr->bDataPtr->CodecList, LEN_IE_CODEC_LIST( &FpMmDataPtr->bDataPtr->CodecList));
        /* FpMmDataPtr->bDataPtr->CodecList.bMessageType = 0; */
        codec_list_global_capabilities = codec_list_ie_to_byte( &FpMmDataPtr->bDataPtr->CodecList);
        mmfp_RefreshCodecListInEEPROM( FpMmDataPtr->bDataPtr->bEnrollIndex + 1, codec_list_global_capabilities);
        bInformationPtr += LEN_IE_CODEC_LIST( &FpMmDataPtr->bDataPtr->CodecList);
   }
   else
       mmfp_RefreshCodecListInEEPROM( FpMmDataPtr->bDataPtr->bEnrollIndex + 1, 0);
#endif

/*T*/
#ifdef ULE_FEATURE
    bInformationPtr[0] = 0x74;
    bInformationPtr[1] = 7;
    bInformationPtr[2] = 0;
    bInformationPtr[3] = 0;
    bInformationPtr[4] = 0;
    bInformationPtr[5] = 0;
    bInformationPtr[6] = 0;
    bInformationPtr[7] = 0;
    bInformationPtr[8] = 0x40;
#endif // ifdef ULE_FEATURE
/*T*/

   DeliverMail((uint8*) NewMailPtr);

    successfullAccessRightsOrLocateSeen[bPpNr-1] = 2;
  
    // refresh information to lower layers
    if ( FpMmDataPtr->bDataPtr->bEnrollIndex < ( PROJCFG_FP_MM_INSTANCES - 1))
        mmfp_SendHandsetLockedInd( FpMmDataPtr->bDataPtr->bEnrollIndex + 1, FpMmDataPtr->bDataPtr->bIpuiArr, 1);
}

/*******************************************************************************
*******************************************************************************/
void SendCipherRequest(void)
{
   FpCipherRequestType* NewMailPtr;

   NewMailPtr = (FpCipherRequestType*) AllocateMailPacket(FP_DLC_LCE_TASK, sizeof(FpCipherRequestType));
   NewMailPtr->PrimitiveIdentifier = FP_MM_DATA_REQ;
   NewMailPtr->bInstance = bMmei;
   NewMailPtr->bLength = sizeof(FpCipherRequestType) - sizeof(PrimitiveType) - 2;
   NewMailPtr->bTI_PD = TransIdArr[bTi];   //FpMmDataPtr->bCcTransId;
   NewMailPtr->bMessageType = MM_CIPHER_REQ;

   NewMailPtr->Cipher.bMessageType = IE_CIPH_INFO;
   NewMailPtr->Cipher.bInfoLength = 2;
   NewMailPtr->Cipher.bY_N_CiphAlgId = ENABLE_CIPHERING | DECT_STANDARD_CIPHER_ALGORITHM_1;
   NewMailPtr->Cipher.bCiphKeyType_No = DERIVED_CIPHER_KEY | IPUI_PARK_CIPHER_KEY_NO;
   DeliverMail((uint8*) NewMailPtr);
}

/*******************************************************************************
*******************************************************************************/
void SendKeyAllocate(void)    //uint8 *bRandPtr)
{
   FpKeyAllocateType * NewMailPtr;

/*   #ifdef PCCOMPILE
      printf("SendKeyAllocate, bTi %02x, TransId %02X\n", bTi, FpMmDataPtr->Data[bTi].bCcTransId);
   #endif  */

   NewMailPtr = (FpKeyAllocateType*) AllocateMailPacket(FP_DLC_LCE_TASK, sizeof(FpKeyAllocateType));
   NewMailPtr->PrimitiveIdentifier = FP_MM_DATA_REQ;
   NewMailPtr->bInstance = bMmei;
   NewMailPtr->bLength = sizeof(FpKeyAllocateType) - sizeof(PrimitiveType) - 2;
   NewMailPtr->bTI_PD = TransIdArr[bTi];   //FpMmDataPtr->bCcTransId;
   NewMailPtr->bMessageType = MM_KEY_ALLOCATE;

   NewMailPtr->Alloc.bMessageType = IE_ALLOC;
   NewMailPtr->Alloc.bInfoLength = 2;
   NewMailPtr->Alloc.bAuthAlgId = 0x01;
   NewMailPtr->Alloc.bUakNoAcNo = 0x88;

   NewMailPtr->Rand.bMessageType = IE_RAND;
   NewMailPtr->Rand.bInfoLength = 8;
   memcpy(NewMailPtr->Rand.bRandField, ((recAuthCompletionIndType*) MailPtr)->bRand, 8);    //bRandPtr, 8);

   NewMailPtr->Rs.bMessageType = IE_RS;
   NewMailPtr->Rs.bInfoLength = 8;
   memcpy(NewMailPtr->Rs.bRsField, FpMmDataPtr->bDataPtr->Rs, 8);
   DeliverMail((uint8*) NewMailPtr);
}

/*******************************************************************************
*******************************************************************************/
static void StartAuth(uint8 *bRsPtr, uint8 *bRandPtr, AuthTypeType Type)
{
   unsigned int i;
#if defined(PROTOCOL_SWISSVOICE_COMPATIBLE)
   uint8 HandsetFacilities = 0;
   EmcModelType EmcModel = {DECT_EMC_UNKNOWN, 0};
#endif
   recAuthStartReqType * NewMailPtr;

   DEB_INFO ("[%u]StartAuth, begin, Type %u\n", bMmei, Type);

   // Start the authentication
   NewMailPtr = (recAuthStartReqType*) AllocateMailPacket(AUTH_TASK, sizeof(recAuthStartReqType));
   // In some situations not all elements are filled, so start by setting
   // the entire mail to 0, to make trace easier.
   memset(NewMailPtr, 0, sizeof(recAuthStartReqType));

   NewMailPtr->PrimitiveIdentifier = AUTH_START_REQ;
   NewMailPtr->AuthData.bInstance = (uint8) (bMmei | (bTi<<4));
   NewMailPtr->AuthData.InitiatingTask = FP_MM_TASK;

   memcpy(NewMailPtr->AuthData.bRs, bRsPtr, 8);
   memcpy(NewMailPtr->AuthData.bRand, bRandPtr, 8);
   NewMailPtr->AuthData.AuthType = Type;

   switch(Type)
   {
      case FP_AC_Authtication:
      case PP_AC_Authtication:
         NewMailPtr->AuthData.AuthUnion.Ac.bAc[0] = 0xff;
         NewMailPtr->AuthData.AuthUnion.Ac.bAc[1] = 0xff;
         #ifdef PROTOCOL_PROPRIETARY_ENROLL
         if((bProprietaryEnroll == 1) || (bProprietaryEnroll == 2))
         {
            bProprietaryEnroll++;
            NewMailPtr->AuthData.AuthUnion.Ac.bAc[2] = 0x35;
            NewMailPtr->AuthData.AuthUnion.Ac.bAc[3] = 0x42;
         }
         else
         #endif
         {
            EepromRead(EEPROM_AC, 2, &NewMailPtr->AuthData.AuthUnion.Ac.bAc[2]);
#ifdef DEBUG_REPEATER_CRYPT
            DEB_ERR( "AC(PIN): %x\n", *( uint16 *)&NewMailPtr->AuthData.AuthUnion.Ac.bAc[2]);            
#endif
         }
         NewMailPtr->AuthData.AuthUnion.Ac.bAcLength = AC_LEN;
#if defined (PROTOCOL_SWISSVOICE_COMPATIBLE)

        if ( FpMmDataPtr->bDataPtr->bEnrollIndex < ( PROJCFG_FP_MM_INSTANCES - 1))
        {
            EepromRead( ( uint16)( EEIR_OFFS( handset_prop) + FpMmDataPtr->bDataPtr->bEnrollIndex), 1, &HandsetFacilities);
         
            if ( ( HandsetFacilities & HANDSET_MANUFACTURER_MASK) == HANDSET_MANUFACTURER_EMC_AVAILABLE) 
                EepromRead( ( uint16)( EE_EMC_MODEL( FpMmDataPtr->bDataPtr->bEnrollIndex)), sizeof( EmcModel), ( uint8 *)&EmcModel);
        }
        else
        { 
            HandsetFacilities = extAuthSets[FpMmDataPtr->bDataPtr->bEnrollIndex].account.handsetFacilities;
            if ( ( HandsetFacilities & HANDSET_MANUFACTURER_MASK) == HANDSET_MANUFACTURER_EMC_AVAILABLE) 
                memcpy( &EmcModel, &extAuthSets[FpMmDataPtr->bDataPtr->bEnrollIndex].account.emcModel, sizeof( EmcModel));
        }

         DEB_INFO ("[%u]StartAuth, mask is: %x\n",
             FpMmDataPtr->bDataPtr->bEnrollIndex, HandsetFacilities);             /* testing!!! */
         if (((HandsetFacilities & HANDSET_MANUFACTURER_MASK) == HANDSET_MANUFACTURER_SV) ||
             (EmcModel.Emc == DECT_EMC_SV)) {
            DEB_INFO ("StartAuth, xor Ac for swissvoice with %*B\n",
                4, AuthPortabId);
            for (i=0; i<4; i++) {
               NewMailPtr->AuthData.AuthUnion.Ac.bAc[i] ^= AuthPortabId[i];
            }
         }
#endif
         break;

      case PP_UAK_Authtication:
      case FP_UAK_Authtication:
         // Remark, wee are using the FpMmDataPtr->bDataPtr->bEnrollIndex instead of bMmei,
         // so it can be performed on an unassigned link.
        switch ( extAuthSets[FpMmDataPtr->bDataPtr->bEnrollIndex].nextAction)
        {
            case EXT_AUTH_NEXT_ACTION_SEND_REPEATED_DCK_TO_STUB :
#ifndef REPEATER_USE_STANDARD_PP_ACCOUNTS
                EepromRead( ( uint16)( EEPROM_REPEATED_UAK_1 + ( FpMmDataPtr->bDataPtr->bEnrollIndex * UAK_LEN)), UAK_LEN, NewMailPtr->AuthData.AuthUnion.Uak.bUak);
#endif
#ifdef REPEATER_USE_STANDARD_PP_ACCOUNTS
                EepromRead( ( uint16)( EEPROM_UAK_1 + ( FpMmDataPtr->bDataPtr->bEnrollIndex * UAK_LEN)), UAK_LEN, NewMailPtr->AuthData.AuthUnion.Uak.bUak);
#endif
                break;

            case EXT_AUTH_NEXT_ACTION_SEND_REPEATER_DCK_TO_STUB :
                if ( FpMmDataPtr->bDataPtr->bEnrollIndex < ( PROJCFG_FP_MM_INSTANCES - 1))
                    EepromRead( ( uint16)( EEPROM_REPEATER_UAK_2 + ( UAK_LEN * FpMmDataPtr->bDataPtr->bEnrollIndex)), UAK_LEN, NewMailPtr->AuthData.AuthUnion.Uak.bUak);
                else
                    EepromRead( ( uint16)EEPROM_OTHER_PEER_UAK, UAK_LEN, NewMailPtr->AuthData.AuthUnion.Uak.bUak);
                break;
             
            case EXT_AUTH_NEXT_ACTION_NONE :
                if ( FpMmDataPtr->bDataPtr->bEnrollIndex < ( PROJCFG_FP_MM_INSTANCES - 1))
                    EepromRead( ( uint16)( EEPROM_UAK_1 + ( FpMmDataPtr->bDataPtr->bEnrollIndex * UAK_LEN)), UAK_LEN, NewMailPtr->AuthData.AuthUnion.Uak.bUak);
                else
                    memcpy( NewMailPtr->AuthData.AuthUnion.Uak.bUak, extAuthSets[FpMmDataPtr->bDataPtr->bEnrollIndex].account.uak, UAK_LEN);     
                break;
        }             
        break;

      #ifdef MM_FP_AUTH_USER
      case PP_UPI_Authtication:
         NewMailPtr->AuthData.AuthUnion.Upi.bUpiLength = UPI_LEN;
         // Read UAK from subscription
         EepromRead((uint16) (EEPROM_UAK_1 + (bMmei-1)*UAK_LEN), UAK_LEN, NewMailPtr->AuthData.AuthUnion.Upi.bUak);
         // Copy Upi from mail
         memcpy(NewMailPtr->AuthData.AuthUnion.Upi.bUpi, &((recDataType*)MailPtr)->bData[1], UPI_LEN);
         break;
      #endif
      default:
         break;
   }
   DeliverMail((uint8*) NewMailPtr);

   // Only one request to the AUTH task.
   fAuthActive = TRUE;
}


/*******************************************************************************
*******************************************************************************/
static void MmSendRejectMessage(uint8 MessageType, RejectReasonType RejectReason)
{
   uint8 bLength;
   FpLceNwlDataType * NewMailPtr;
   uint8 *DataPtr;

   if(RejectReason != REJ_NO_REJECT_REASON)
      bLength = sizeof(IeRejectReasonType);
   else
      bLength = 0;

   DEB_WARN ("MmSendRejectMessage, msg %u, reason %u\n",
       MessageType, RejectReason);
   NewMailPtr = (FpLceNwlDataType*) AllocateMailPacket(FP_DLC_LCE_TASK, (uint16) (sizeof(FpLceNwlDataType) - 1 + bLength));
   NewMailPtr->PrimitiveIdentifier = FP_MM_DATA_REQ;
   NewMailPtr->bInstance = bMmei;
   NewMailPtr->bLength = (uint8) (2 + bLength);
   NewMailPtr->bTI_PD = TransIdArr[bTi];   //FpMmDataPtr->bCcTransId;
   NewMailPtr->bMessageType = MessageType;

   // No data copied if bPacketLength = 0
   if(bLength > 0)
   {
      // Update DataPtr
      DataPtr = NewMailPtr->InformationElements;
      // Setup Reject reason
      ((IeRejectReasonType*) DataPtr)->bMessageType = IE_REJ_REASON;
      ((IeRejectReasonType*) DataPtr)->bInfoLength = sizeof(RejectReasonType);
      ((IeRejectReasonType*) DataPtr)->bReason = RejectReason;
   }
   DeliverMail((uint8*) NewMailPtr);
}

/*******************************************************************************
*******************************************************************************/
void MmSendAukAuthenticationRequest(void)
{
   FpAuthenticationRequestType * NewMailPtr;

   // Store Res value
   memcpy(FpMmDataPtr->bDataPtr->Res,((recAuthCompletionIndType*)MailPtr)->ResX, IE_RES_LEN);

   NewMailPtr = (FpAuthenticationRequestType*) AllocateMailPacket(FP_DLC_LCE_TASK, sizeof(FpAuthenticationRequestType));
   NewMailPtr->PrimitiveIdentifier = FP_MM_DATA_REQ;
   NewMailPtr->bInstance = bMmei;
   NewMailPtr->bLength = sizeof(FpAuthenticationRequestType) - sizeof(PrimitiveType) - 2;
   NewMailPtr->bTI_PD = TransIdArr[bTi];   //FpMmDataPtr->bCcTransId;
   NewMailPtr->bMessageType = MM_AUTHENTICATION_REQ;

   // Setup Auth Type
   NewMailPtr->Auth.bMessageType     = IE_AUTH;
   NewMailPtr->Auth.bInfoLength      = 3;
   NewMailPtr->Auth.bAuthAlgId       = DECT_STANDARD_AUTHENTICATION_ALGORITHM_1;
   NewMailPtr->Auth.bAuthKeyType_No  = UAK_TYPE | IPUI_PARK_RELATED;
   // Setup INC bit
   NewMailPtr->Auth.bI_T_U_CiphKeyNo = (UPC_BIT | IPUI_PARK_RELATED);   //0x00;

   #ifdef MM_FP_ZAP_SUPPORT
      NewMailPtr->Auth.bI_T_U_CiphKeyNo |= INC_BIT;
   #endif
/*                  if(FpMmDataPtr->AuthFlags & ZAP_INCREMENT)
   {
      ((IeAuthType*)DataPtr)->bI_T_U_CiphKeyNo = INC_BIT;
   }
   else
   {
      ((IeAuthType*)DataPtr)->bI_T_U_CiphKeyNo = 0x00;
   } */
   // Setup UPC bit and cipher key number
/*                  if(FpMmDataPtr->AuthFlags & CIPHER_KEY_STORE)
   {
      ((IeAuthType*)DataPtr)->bI_T_U_CiphKeyNo |= (UPC_BIT | IPUI_PARK_RELATED);
   } */

   // Setup Rand field
   NewMailPtr->Rand.bMessageType = IE_RAND;
   NewMailPtr->Rand.bInfoLength  = IE_RAND_LEN;
   memcpy(NewMailPtr->Rand.bRandField, ((recAuthCompletionIndType*)MailPtr)->bRand, IE_RAND_LEN);

   // Setup Rs field
   NewMailPtr->Rs.bMessageType = IE_RS;
   NewMailPtr->Rs.bInfoLength  = IE_RS_LEN;
   memcpy(NewMailPtr->Rs.bRsField, ((recAuthCompletionIndType*)MailPtr)->bRs, IE_RS_LEN);
   DeliverMail((uint8*) NewMailPtr);
}

/*******************************************************************************
*******************************************************************************/
#ifdef MM_FP_AUTH_AC
void MmSendAcAuthenticationRequest(void)
{
   FpAuthenticationRequestType * NewMailPtr;

   // Store Res value
   memcpy(FpMmDataPtr->bDataPtr->Res,((recAuthCompletionIndType*)MailPtr)->ResX, IE_RES_LEN);

   NewMailPtr = (FpAuthenticationRequestType*) AllocateMailPacket(FP_DLC_LCE_TASK, sizeof(FpAuthenticationRequestType));
   NewMailPtr->PrimitiveIdentifier = FP_MM_DATA_REQ;
   NewMailPtr->bInstance = bMmei;
   NewMailPtr->bLength = sizeof(FpAuthenticationRequestType) - sizeof(PrimitiveType) - 2;
   NewMailPtr->bTI_PD = TransIdArr[bTi];   //FpMmDataPtr->bCcTransId;
   NewMailPtr->bMessageType = MM_AUTHENTICATION_REQ;

   // Setup Auth Type
   NewMailPtr->Auth.bMessageType     = IE_AUTH;
   NewMailPtr->Auth.bInfoLength      = 3;
   NewMailPtr->Auth.bAuthAlgId       = DECT_STANDARD_AUTHENTICATION_ALGORITHM_1;
   NewMailPtr->Auth.bAuthKeyType_No  = AC_TYPE | IPUI_PARK_RELATED;
   // Setup INC bit
   NewMailPtr->Auth.bI_T_U_CiphKeyNo = 0x00;  //(UPC_BIT | IPUI_PARK_RELATED);   //0x00;

   // Setup Rand field
   NewMailPtr->Rand.bMessageType = IE_RAND;
   NewMailPtr->Rand.bInfoLength  = IE_RAND_LEN;
   memcpy(NewMailPtr->Rand.bRandField, ((recAuthCompletionIndType*)MailPtr)->bRand, IE_RAND_LEN);

   // Setup Rs field
   NewMailPtr->Rs.bMessageType = IE_RS;
   NewMailPtr->Rs.bInfoLength  = IE_RS_LEN;
   memcpy(NewMailPtr->Rs.bRsField, ((recAuthCompletionIndType*)MailPtr)->bRs, IE_RS_LEN);
   DeliverMail((uint8*) NewMailPtr);
}
#endif

/*******************************************************************************
*******************************************************************************/
#ifdef MM_FP_AUTH_USER
void MmSendUserAuthenticationRequest(void)
{
   FpAuthenticationRequestType * NewMailPtr;

   // Store Res value
   memcpy(FpMmDataPtr->bDataPtr->Res,((recAuthCompletionIndType*)MailPtr)->ResX, IE_RES_LEN);

   NewMailPtr = (FpAuthenticationRequestType*) AllocateMailPacket(FP_DLC_LCE_TASK, sizeof(FpAuthenticationRequestType));
   NewMailPtr->PrimitiveIdentifier = FP_MM_DATA_REQ;
   NewMailPtr->bInstance = bMmei;
   NewMailPtr->bLength = sizeof(FpAuthenticationRequestType) - sizeof(PrimitiveType) - 2;
   NewMailPtr->bTI_PD = TransIdArr[bTi];   //FpMmDataPtr->bCcTransId;
   NewMailPtr->bMessageType = MM_AUTHENTICATION_REQ;

   // Setup Auth Type
   NewMailPtr->Auth.bMessageType     = IE_AUTH;
   NewMailPtr->Auth.bInfoLength      = 3;
   NewMailPtr->Auth.bAuthAlgId       = DECT_STANDARD_AUTHENTICATION_ALGORITHM_1;
   NewMailPtr->Auth.bAuthKeyType_No  = UPI_TYPE | IPUI_PARK_RELATED;
   // Setup INC bit
   NewMailPtr->Auth.bI_T_U_CiphKeyNo = 0x00;   //(UPC_BIT | IPUI_PARK_RELATED);   //0x00;

   #ifdef MM_FP_ZAP_SUPPORT
      NewMailPtr->Auth.bI_T_U_CiphKeyNo |= INC_BIT;
   #endif

   // Setup Rand field
   NewMailPtr->Rand.bMessageType = IE_RAND;
   NewMailPtr->Rand.bInfoLength  = IE_RAND_LEN;
   memcpy(NewMailPtr->Rand.bRandField, ((recAuthCompletionIndType*)MailPtr)->bRand, IE_RAND_LEN);

   // Setup Rs field
   NewMailPtr->Rs.bMessageType = IE_RS;
   NewMailPtr->Rs.bInfoLength  = IE_RS_LEN;
   memcpy(NewMailPtr->Rs.bRsField, ((recAuthCompletionIndType*)MailPtr)->bRs, IE_RS_LEN);
   DeliverMail((uint8*) NewMailPtr);
}
#endif


/*******************************************************************************
*******************************************************************************/
static void StartMmTimer(uint16 TimerValue)
{
   StartTimer((TimerIdentifier) (FP_MM_TIMER_0_0 + bMmei + bTi*PROJCFG_FP_MM_INSTANCES), TimerValue);
}

/*******************************************************************************
*******************************************************************************/
uint8 *MmGetInfoEle(uint8 bInfoEle)
{
   return(infoseek_GetInfoElement(bInfoEle, ((FpLceNwlDataType*) MailPtr)->InformationElements, (uint16) (((FpLceNwlDataType*)MailPtr)->bLength - 2)));
}

/*******************************************************************************
*******************************************************************************/
static void DeleteEnrollment (uint8 bPpNr)
{
   const uint8 CODE DeleteData[16] = 
      {0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 
      0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff};

   if (bPpNr) {
      uint32 VersionInfo = 0;
      uint8 bEnrollIndex = bPpNr - 1;
      EmcModelType EmcModel;
      TerminalCapType TerminalCap = { 0, 0};
      uint8 TerminalCapValid;
      uint8 TerminalLanguage = 0;
      uint8 TerminalCapAdditionalOptions = DECT_PP_CAPABILITIES_NONE;

      EmcModel.Emc = DECT_EMC_UNKNOWN;
      EmcModel.Model = 0;

      mmfp_SendHandsetUnlockedInd (bPpNr);
      // Remove the subscription (write default values)
      EepromWrite ((uint16) (EEPROM_IPUI_1 + 5 * bEnrollIndex), 5, (uint8 *)DeleteData);
      EepromWrite ((uint16) (EEPROM_UAK_1 + UAK_LEN * bEnrollIndex), UAK_LEN, (uint8 *)DeleteData);
      EepromWrite ((uint16) (EE_VERSION_INFO(bEnrollIndex)), 4, (uint8 *)&VersionInfo);
      EepromWrite ((uint16) (EEIR_OFFS(handset_prop) + bEnrollIndex), 1, "\x00");
      EepromWrite ((uint16) (EE_EMC_MODEL(bEnrollIndex)), sizeof (EmcModel), (uint8 *)&EmcModel);
      EepromWrite ((uint16) (EE_TERMINAL_CAP(bEnrollIndex)), sizeof (TerminalCap), 
          (uint8 *)&TerminalCap);
      EepromWrite ((uint16) (EE_TERMINAL_CAP_ADDITIONAL_OPTIONS(bEnrollIndex)), 1,
          &TerminalCapAdditionalOptions);
      EepromRead ((uint16) (EENIR_OFFS(TerminalCapValid)), 1, &TerminalCapValid);
      TerminalCapValid &= ~(1 << bEnrollIndex);
      EepromWrite ((uint16) (EENIR_OFFS(TerminalCapValid)), 1, &TerminalCapValid);
      EepromWrite ((uint16) (EE_TERMINAL_LANGUAGE(bEnrollIndex)), 1,
          &TerminalLanguage);

      mmfp_RefreshCodecListInEEPROM (bPpNr, 0);
   }

   #if defined(PROTOCOL_RF_POWER_CONTROL) || defined(PROTOCOL_DUAL_SLOT_DIVERSITY)
      // The number of enrolled handsets has changed, calculate the new
      // number of enrolled handsets. Used by the power algoritm and
      // dual slot diversity in 2G4 version.
      mmfp_GetNumberOfEnrollment();
   #endif
}

/*******************************************************************************
*******************************************************************************/
void Enroll(void)
{
   MmTempDataType XDATA * bDataPtr;

   bDataPtr = FpMmDataPtr->bDataPtr;

    // Store the data in the eeprom.
    if ( bDataPtr->bEnrollIndex < ( PROJCFG_FP_MM_INSTANCES - 1))
        EepromWrite( ( uint16)( EEPROM_IPUI_1 + 5 * bDataPtr->bEnrollIndex), 5, bDataPtr->bIpuiArr);
    else
    {
        memcpy( extAuthSets[bDataPtr->bEnrollIndex].account.ipui, bDataPtr->bIpuiArr, 5);
        ExtAccountFlushSet( bDataPtr->bEnrollIndex);
    }

   /* send ACC to peer */ 
   SendAccessRightsAccept_or_TerminateRequest( MM_ACCESS_RIGHTS_ACC, ( uint8)( bDataPtr->bEnrollIndex + 1));

   {
      uint8 bPacketLength;

      if(bDataPtr->bIwuPtr == NULL)
      {
         bPacketLength = sizeof(PrimitiveType) + 1 + 1;
      }
      else
      {
         bPacketLength = (uint8) (sizeof(PrimitiveType) + 1 + 1 + *bDataPtr->bIwuPtr);
      }
#if defined(CATIQ)
      bPacketLength += 1;
#endif
      {
         FpMnmmAccessRightsIndType* NewMailPtr;

         // Send message to BASECTRL to indicate new enrollment.
         NewMailPtr = (FpMnmmAccessRightsIndType*) AllocateMailPacket(BASECTRL_PROTOCOL_CLIENT, bPacketLength);
         NewMailPtr->PrimitiveIdentifier = FP_MNMM_ACCESS_RIGHTS_IND;
         NewMailPtr->bLocalNo = (uint8) (bDataPtr->bEnrollIndex + 1);
#if defined(CATIQ)
         NewMailPtr->codec_list_capabilities = 0;
         if ( bDataPtr->CodecList.bMessageType == IE_CODEC_LIST )
         {   /* codec list in ACCESS_RIGHTS */ 
             uint8 codec_list_capabilities;

             codec_list_capabilities = codec_list_ie_to_byte( &bDataPtr->CodecList);
             mmfp_RefreshCodecListInEEPROM( bDataPtr->bEnrollIndex + 1, codec_list_capabilities);
             NewMailPtr->codec_list_capabilities = codec_list_capabilities;
         }
         else
             mmfp_RefreshCodecListInEEPROM( bDataPtr->bEnrollIndex + 1, 0);
#endif
         if(bDataPtr->bIwuPtr == NULL)
         {
            NewMailPtr->bIwuLength = 0;
         }
         else
         {
            memcpy(&NewMailPtr->bIwuLength, bDataPtr->bIwuPtr, (*bDataPtr->bIwuPtr) + 1);
         }
         DeliverMail((uint8*) NewMailPtr);
      }
   }

   #if defined(PROTOCOL_RF_POWER_CONTROL) || defined(PROTOCOL_DUAL_SLOT_DIVERSITY)
      // The number of enrolled handsets has changed, calculate the new
      // number of enrolled handsets. Used by the power algoritm and
      // dual slot diversity in 2G4 version.
      mmfp_GetNumberOfEnrollment();
   #endif
#ifdef PROTOCOL_AVM_EXT
    // send information to upper and lower layers
    if ( bDataPtr->bEnrollIndex < ( PROJCFG_FP_MM_INSTANCES - 1))
        mmfp_SendHandsetLockedInd( bDataPtr->bEnrollIndex + 1, bDataPtr->bIpuiArr, 0);
#endif
}

/*******************************************************************************
*******************************************************************************/
#if defined(PROTOCOL_RF_POWER_CONTROL) || defined(PROTOCOL_DUAL_SLOT_DIVERSITY)
void mmfp_GetNumberOfEnrollment(void)
{
   uint8 i;
   uint8 bTmpIpuiArr[5];

   mmfp_bNumberOfEnrollment = 0;

   #ifdef PCCOMPILE
      printf("GetNumberOfEnrollment %d\n", mmfp_bNumberOfEnrollment);
   #endif

   for(i=0; i<(PROJCFG_FP_MM_INSTANCES-1); i++)
   {
      EepromRead((uint16) (EEPROM_IPUI_1 + 5*i), 5, bTmpIpuiArr);

      #ifdef PCCOMPILE
         printf("IPUI %d %02X %02X %02X %02X %02X\n", i, bTmpIpuiArr[0], bTmpIpuiArr[1], bTmpIpuiArr[2], bTmpIpuiArr[3], bTmpIpuiArr[4]);
      #endif

      if((bTmpIpuiArr[0] != 0xff) || (bTmpIpuiArr[1] != 0xff) || (bTmpIpuiArr[2] != 0xff) ||
         (bTmpIpuiArr[3] != 0xff) || (bTmpIpuiArr[4] != 0xff))
      {
         #ifdef PCCOMPILE
            printf("%d enrolled, %02X %02X %02X %02X %02X, %d\n", i, bTmpIpuiArr[0], bTmpIpuiArr[1], bTmpIpuiArr[2], bTmpIpuiArr[3], bTmpIpuiArr[4], mmfp_bNumberOfEnrollment);
         #endif
         mmfp_bNumberOfEnrollment++;
      }
   }
}
#endif


/****************************************************************************
        T A S K    H A N D L I N G
****************************************************************************/

/****************************************************************************
****************************************************************************/
void FpMmTaskInit(void)
{
    uint8 i;

    memset( extAuthSets, 0, sizeof( extAuthSets));

   // Set bCcTransId.
   for(i=0; i<PROJCFG_FP_MM_INSTANCES; i++)
   {
      FpMmData[i].Data[0].bDataPtr = NULL;
      FpMmData[i].Data[1].bDataPtr = NULL;
   }

   fAuthActive = FALSE;
   Queue_QueueInit(&AuthQueue);

   #if defined(PROTOCOL_RF_POWER_CONTROL) || defined(PROTOCOL_DUAL_SLOT_DIVERSITY)
      // Calculate the number of enrolled handsets. Used by the power
      // algoritm and dual slot diversity in 2G4 version.
      mmfp_GetNumberOfEnrollment();
   #endif

   #if defined(PROTOCOL_DISENROLL_INACTIV_HANDSET) || defined(PROTOCOL_AVM_EXT)
      memset(bActiveHandsets, 0x00, PROJCFG_FP_MM_INSTANCES-1);
   #endif
}

uint8 MM_GetFreeExtAuthSet( void);
uint8 MM_GetExtAuthSet( uint8 *lsig);

/****************************************************************************
****************************************************************************/
#ifdef CPU_8051
void FpMmTask(void)
#else
void FpMmTask(uint8 *MailPtr)
#endif
{
   MmTempDataType XDATA * bDataPtr;

   // If the AUTH task is running, queue all mails.
   if(fAuthActive)
   {
      if(((FpLceNwlDataType*) MailPtr)->PrimitiveIdentifier != AUTH_COMPLETION_IND)
      {
         uint16 iMailLength;
         TaskIdentifier Task;

         os_GetMailInfo(MailPtr, &iMailLength, &Task, &Task);
         Queue_EnQueue(&AuthQueue, iMailLength, MailPtr);
         return;
      }
      else
      {
         uint8 *Ptr;
         uint16 iMailLength;

         // Dequeue all queue'ed mails.
         while((Ptr = Queue_GetElement(&AuthQueue, &iMailLength, 0)) != NULL)
         {
            SendMail(FP_MM_TASK, iMailLength, Ptr);
            Queue_DeQueue(&AuthQueue);
         }

         fAuthActive = FALSE;
      }
   }

    switch ( ( ( FpLceNwlDataType *)MailPtr)->PrimitiveIdentifier)
    {
        case MM_EXT_AUTH_AND_CIPHER_KEY_REQ :
            {
#ifdef DEBUG_REPEATER_CRYPT
                uint16 iMailLength;
                TaskIdentifier Task;

                os_GetMailInfo( MailPtr, &iMailLength, &Task, &Task);

                DEB_ERR( "MM auth and cipher key req: len %d(%d), inst %d, type %d, rs %*B, rand %*B\n",
                         iMailLength,
                         sizeof( MmExtAuthAndCipherKeyReqType),
                         ( ( MmExtAuthAndCipherKeyReqType *)MailPtr)->instance, 
                         ( ( MmExtAuthAndCipherKeyReqType *)MailPtr)->authType, 
                         IE_RS_LEN, ( ( MmExtAuthAndCipherKeyReqType *)MailPtr)->rsValue,
                         IE_RAND_LEN, ( ( MmExtAuthAndCipherKeyReqType *)MailPtr)->randValue);
#endif
                if ( ( ( MmExtAuthAndCipherKeyReqType *)MailPtr)->instance <= ( PROJCFG_FP_MM_INSTANCES - 1))
                {
                    ASSIGN_FpMmDataPtr( ( uint8 XDATA * )&FpMmData[bMmei].Data[bTi]);
                    if ( FpMmDataPtr->bDataPtr == NULL)
                        AllocateMmInstanceData();
                    bDataPtr = FpMmDataPtr->bDataPtr;
                    bDataPtr->bEnrollIndex = ( ( MmExtAuthAndCipherKeyReqType *)MailPtr)->instance;
                    memcpy( extAuthSets[bDataPtr->bEnrollIndex].ieRsContent, ( ( MmExtAuthAndCipherKeyReqType *)MailPtr)->rsValue, IE_RS_LEN);
                    memcpy( extAuthSets[bDataPtr->bEnrollIndex].ieRandContent, ( ( MmExtAuthAndCipherKeyReqType *)MailPtr)->randValue, IE_RAND_LEN);
                    if ( ( ( MmExtAuthAndCipherKeyReqType *)MailPtr)->authType)
                    {
                        extAuthSets[bDataPtr->bEnrollIndex].nextAction = EXT_AUTH_NEXT_ACTION_SEND_REPEATER_DCK_TO_STUB;
                        StartAuth( ( ( MmExtAuthAndCipherKeyReqType *)MailPtr)->rsValue, ( ( MmExtAuthAndCipherKeyReqType *)MailPtr)->randValue, PP_UAK_Authtication);
                    }
                    else
                    { 
                        extAuthSets[bDataPtr->bEnrollIndex].nextAction = EXT_AUTH_NEXT_ACTION_STORE_REPEATER_KS;
                        StartAuth( ( ( MmExtAuthAndCipherKeyReqType *)MailPtr)->rsValue, ( ( MmExtAuthAndCipherKeyReqType *)MailPtr)->randValue, FP_AC_Authtication);
                    }
                }   
            }      
            return;
    }

   bMmei = (uint8) ((((FpLceNwlDataType*) MailPtr)->bInstance)&0x0f);   // TI in first nipple i messages from the AUTH.
//   FpMmDataPtr = &FpMmData[bMmei];

   #ifdef PROCESS_ADV_INFOELE
   if( ( ( recDataType *)MailPtr)->PrimitiveIdentifier == FP_MM_DATA_IND)
       IE_CheckInfoElementBuffer( IE_INFORMATION_SOURCE_MOBILITY_MANAGEMENT,
                                  IE_TRAILER_MESSAGE_DIRECTION_INBOUND,
                                  ( ( FpLceNwlDataType *)MailPtr)->bMessageType,
                                  bMmei,
                                  ( ( FpLceNwlDataType *)MailPtr)->InformationElements,
                                  ( ( FpLceNwlDataType *)MailPtr)->bLength - 2);
   #endif

   // Find the instance.
   switch(((FpLceNwlDataType*) MailPtr)->PrimitiveIdentifier)
   {
      case FP_MM_DATA_IND:               // Messages from LCE.
         /* DEB_INFO ("[%u]FpMmTask, MM_DATA_IND::%u, %*B\n", */
         /*   bMmei, ((FpLceNwlDataType*) MailPtr)->bMessageType, */
         /*   (((FpLceNwlDataType*) MailPtr)->bLength - 2),  */
         /*   ((FpLceNwlDataType*) MailPtr)->InformationElements); */
         if((uint8) (((FpLceNwlDataType*) MailPtr)->bTI_PD&0x70) != 0x00)
         {
            // TI must be 0, TI flag must be 0 or 1.
            DEB_INFO ("[%u]FpMmTask, FP_MM_DATA_IND with release, 0x%x\n",
                bMmei, ((FpLceNwlDataType*) MailPtr)->bTI_PD);
            SendMailP3(FP_DLC_LCE_TASK, FP_LCE_MM_RELEASE_LINK_REQ, bMmei, (uint8) ((0x80 ^ (((FpLceNwlDataType*) MailPtr)->bTI_PD))), FULL_RELEASE);  // Normal release
            return;
         }
         // OK, no break;
      case FP_LCE_MM_RELEASE_LINK_IND:
         bTi = (uint8) ((((FpLceNwlDataType*) MailPtr)->bTI_PD&0x80) >> 7);   // Actually the TI flag.
         break;


      #ifdef MM_FP_LOCATION_UPDATE
      case FP_MNMM_LOCATION_UPDATE_REQ:
      #endif
      #ifdef MM_FP_PP_IDENTITY_SUPPORT
      case FP_MNMM_IDENTITY_REQ:
      #endif
      #ifdef MM_FP_AUTH_AC
      case FP_MNMM_PP_AUTHENTICATE_AC_REQ:
      #endif
      #ifdef MM_FP_AUTH_USER
      case FP_MNMM_USER_AUTHENTICATE_REQ:
      #endif
      case FP_MNMM_CIPHER_REQ:  // Messages from upper layer.
      case FP_MNMM_PP_AUTHENTICATE_UAK_REQ:
      case FP_MNMM_FT_TERM_ACC_RIGHTS_REQ:
         bTi = 1;
         break;

      default:                  // Messages from other MM instance and TIMEOUT messages.
         bTi = (uint8) (((((FpLceNwlDataType*) MailPtr)->bInstance)&0xf0)>>4);
         break;
   }

   #ifdef __IAR_SYSTEMS_ICC__
      #if (__IAR_SYSTEMS_ICC__ >= 5)
#error *************** TESTERROR, file: modules/dect/minigap/fp/mmfp.c, line: 429
         GlobalXdataPtr = (uint8 XDATA * DATA)&FpMmData[bMmei].Data[bTi];
      #else
         ASSIGN_FpMmDataPtr(&FpMmData[bMmei].Data[bTi]);
      #endif
   #else
      ASSIGN_FpMmDataPtr(( uint8 XDATA * ) &FpMmData[bMmei].Data[bTi]);
   #endif


   if(FpMmDataPtr->bDataPtr == NULL)
   {
      AllocateMmInstanceData();
   }
   bDataPtr = FpMmDataPtr->bDataPtr;

   /*--- DEB_INFO ("[%u](%u)FpMmTask, state is %u, enroll %u, prim 0x%x\n", ---*/ 
       /*--- bMmei, bTi, FpMmDataPtr->State, bDataPtr->bEnrollIndex, ((FpLceNwlDataType*) MailPtr)->PrimitiveIdentifier); ---*/ /* testing!!! */

   if(((FpLceNwlDataType*) MailPtr)->PrimitiveIdentifier == FP_LCE_MM_RELEASE_LINK_IND)
   {
      // Handle release of the link. In some states send a reject message.
      if (FpMmDataPtr->State == st_ACCESS_RIGHTS_TERMINATE_REQUEST) {
          DeleteEnrollment (bMmei ? bMmei : bDataPtr->bEnrollIndex + 1);
      }
      ClearState();
      return;
   }

    // stateless processing
    switch ( ( ( FpLceNwlDataType *)MailPtr)->PrimitiveIdentifier)
    {
        case AUTH_COMPLETION_IND :
#ifdef DEBUG_REPEATER_CRYPT
            DEB_ERR( "xxxxxxxxxx %d, %d, %d, %p, %p, %*B, %*B, %*B\n", 
                     bMmei,
                     bTi,
                     bDataPtr->bEnrollIndex,
                     bDataPtr,
                     FpMmDataPtr,
                     4, ( ( recAuthCompletionIndType *)MailPtr)->ResX, 
                     8, ( ( recAuthCompletionIndType *)MailPtr)->Dck,
                     UAK_LEN, ( ( recAuthCompletionIndType *)MailPtr)->KS);
#endif

            switch ( extAuthSets[bDataPtr->bEnrollIndex].nextAction)
            {
                case EXT_AUTH_NEXT_ACTION_STORE_REPEATED_KS :
#ifdef DEBUG_REPEATER_CRYPT
                    DEB_ERR( "store REPEATED KS %d, %*B\n", bDataPtr->bEnrollIndex, UAK_LEN, ( ( recAuthCompletionIndType *)MailPtr)->KS);
#endif

#ifndef REPEATER_USE_STANDARD_PP_ACCOUNTS
                    EepromWrite( ( uint16)( EEPROM_REPEATED_UAK_1 + ( UAK_LEN * bDataPtr->bEnrollIndex)), UAK_LEN, ( ( recAuthCompletionIndType *)MailPtr)->KS);
                    EepromWrite( ( uint16)( EEPROM_REPEATED_IPUI_1 + ( 5 * bDataPtr->bEnrollIndex)), 5, extAuthSets[bDataPtr->bEnrollIndex].account.ipui);
#endif
#ifdef REPEATER_USE_STANDARD_PP_ACCOUNTS
                    EepromWrite( ( uint16)( EEPROM_UAK_1 + ( UAK_LEN * bDataPtr->bEnrollIndex)), UAK_LEN, ( ( recAuthCompletionIndType *)MailPtr)->KS);
                    EepromWrite( ( uint16)( EEPROM_IPUI_1 + ( 5 * bDataPtr->bEnrollIndex)), 5, extAuthSets[bDataPtr->bEnrollIndex].account.ipui);
#endif
                    extAuthSets[bDataPtr->bEnrollIndex].nextAction = EXT_AUTH_NEXT_ACTION_NONE;
                    break;

                case EXT_AUTH_NEXT_ACTION_STORE_REPEATER_KS :
#ifdef DEBUG_REPEATER_CRYPT
                    DEB_ERR( "store REPEATER KS %d, %*B\n", bDataPtr->bEnrollIndex, UAK_LEN, ( ( recAuthCompletionIndType *)MailPtr)->KS);
#endif
                    if ( bDataPtr->bEnrollIndex < ( PROJCFG_FP_MM_INSTANCES - 1))
                        EepromWrite( ( uint16)( EEPROM_REPEATER_UAK_2 + ( UAK_LEN * bDataPtr->bEnrollIndex)), UAK_LEN, ( ( recAuthCompletionIndType *)MailPtr)->KS);
                    else
                        EepromWrite( ( uint16)EEPROM_OTHER_PEER_UAK, UAK_LEN, ( ( recAuthCompletionIndType *)MailPtr)->KS);

                    extAuthSets[bDataPtr->bEnrollIndex].nextAction = EXT_AUTH_NEXT_ACTION_SEND_REPEATER_DCK_TO_STUB;
                    StartAuth( extAuthSets[bDataPtr->bEnrollIndex].ieRsContent, extAuthSets[bDataPtr->bEnrollIndex].ieRandContent, PP_UAK_Authtication);
                    break;

                case EXT_AUTH_NEXT_ACTION_SEND_REPEATED_DCK_TO_STUB :
                case EXT_AUTH_NEXT_ACTION_SEND_REPEATER_DCK_TO_STUB :
#ifdef DEBUG_REPEATER_CRYPT
                    DEB_ERR( "send REPEATED(R) Dck %d, %d, %d, %*B\n", 
                             bMmei, 
                             bDataPtr->bEnrollIndex, 
                             extAuthSets[bDataPtr->bEnrollIndex].nextAction, 
                             DCK_LEN, ( ( recAuthCompletionIndType *)MailPtr)->Dck,
                             IE_RES_LEN, ( ( recAuthCompletionIndType *)MailPtr)->ResX);
#endif
                    
                    {
                        // Send the cipher key to the MAC
                        recDataType *newMailPtr;

                        // newMailPtr = ( recDataType *)AllocateMailPacket( FP_CCF_TASK, sizeof( PrimitiveType) + 9);
                        newMailPtr = ( recDataType *)AllocateMailPacket( FP_CCF_TASK, sizeof( PrimitiveType) + 13);
                        newMailPtr->PrimitiveIdentifier = FP_MAC_ENC_KEY_REQ;
                        if ( extAuthSets[bDataPtr->bEnrollIndex].nextAction == EXT_AUTH_NEXT_ACTION_SEND_REPEATER_DCK_TO_STUB)
                            newMailPtr->bData[0] = PROJCFG_FP_MM_INSTANCES + bDataPtr->bEnrollIndex;
                        else
                            newMailPtr->bData[0] = bMmei;
                        memcpy( &newMailPtr->bData[1], ( ( recAuthCompletionIndType *)MailPtr)->Dck, DCK_LEN);
                        memcpy( &newMailPtr->bData[9], ( ( recAuthCompletionIndType *)MailPtr)->ResX, IE_RES_LEN);
                        DeliverMail( ( uint8 *)newMailPtr);
                    }
                    extAuthSets[bDataPtr->bEnrollIndex].nextAction = EXT_AUTH_NEXT_ACTION_NONE;
                    break;
            }
            break;

        case FP_MAC_AUTH_KEY_STREAM_IND :
            {
                uint8 indexExtAuthSet;
                uint8 test1[16];
                uint8 test2[5];

                indexExtAuthSet = MM_GetExtAuthSet( &( ( recDataType *)MailPtr)->bData[1]);
                
#ifdef DEBUG_REPEATER_CRYPT
                DEB_ERR( "AUTH_KEY_STREAM %d, %d, %*B\n", bMmei, indexExtAuthSet, 21, ( ( recDataType *)MailPtr)->bData);
#endif
                
                if ( (indexExtAuthSet != 0xFF) && (indexExtAuthSet < PROJCFG_FP_MM_INSTANCES - 1))
                {
#ifndef REPEATER_USE_STANDARD_PP_ACCOUNTS
                    EepromRead( ( uint16)( EEPROM_REPEATED_UAK_1 + ( UAK_LEN * indexExtAuthSet)), UAK_LEN, test1);
                    EepromRead( ( uint16)( EEPROM_REPEATED_IPUI_1 + ( 5 * indexExtAuthSet)), 5, test2);
#endif
#ifdef REPEATER_USE_STANDARD_PP_ACCOUNTS
                    EepromRead( ( uint16)( EEPROM_UAK_1 + ( UAK_LEN * indexExtAuthSet)), UAK_LEN, test1);
                    EepromRead( ( uint16)( EEPROM_IPUI_1 + ( 5 * indexExtAuthSet)), 5, test2);
#endif

#ifdef DEBUG_REPEATER_CRYPT
                    DEB_ERR( "read %*B, %*B\n", 16, test1, 5, test2);
                    DEB_ERR( "write %*B, %*B\n", 16, &( ( recDataType *)MailPtr)->bData[4], 5, extAuthSets[indexExtAuthSet].account.ipui);
#endif

#ifndef REPEATER_USE_STANDARD_PP_ACCOUNTS
                    EepromWrite( ( uint16)( EEPROM_REPEATED_UAK_1 + ( UAK_LEN * indexExtAuthSet)), UAK_LEN, &( ( recDataType *)MailPtr)->bData[4]);
                    EepromWrite( ( uint16)( EEPROM_REPEATED_IPUI_1 + ( 5 * indexExtAuthSet)), 5, extAuthSets[indexExtAuthSet].account.ipui);
#endif
#ifdef REPEATER_USE_STANDARD_PP_ACCOUNTS
                    EepromWrite( ( uint16)( EEPROM_UAK_1 + ( UAK_LEN * indexExtAuthSet)), UAK_LEN, &( ( recDataType *)MailPtr)->bData[4]);
                    EepromWrite( ( uint16)( EEPROM_IPUI_1 + ( 5 * indexExtAuthSet)), 5, extAuthSets[indexExtAuthSet].account.ipui);
#endif
                }          
                else
                {
                    indexExtAuthSet = MM_GetFreeExtAuthSet();
                    if ( (indexExtAuthSet != 0xFF) && (indexExtAuthSet < PROJCFG_FP_MM_INSTANCES - 1))
                    {
                        memcpy( extAuthSets[indexExtAuthSet].account.lsig1, &( ( recDataType *)MailPtr)->bData[1], 3);
#ifndef REPEATER_USE_STANDARD_PP_ACCOUNTS
                        EepromWrite( ( uint16)( EEPROM_REPEATED_UAK_1 + ( UAK_LEN * indexExtAuthSet)), UAK_LEN, &( ( recDataType *)MailPtr)->bData[4]);
#endif
#ifdef REPEATER_USE_STANDARD_PP_ACCOUNTS
                        EepromWrite( ( uint16)( EEPROM_UAK_1 + ( UAK_LEN * indexExtAuthSet)), UAK_LEN, &( ( recDataType *)MailPtr)->bData[4]);
#endif
                    }
                }
            }
            break;
    }

   switch(FpMmDataPtr->State)
   {
      case st_IDLE:
         switch(((FpLceNwlDataType*) MailPtr)->PrimitiveIdentifier)
         {
            #ifdef MM_FP_LOCATION_UPDATE
            case FP_MNMM_LOCATION_UPDATE_REQ:
               {
                  FpLceNwlDataType * NewMailPtr;
                  IeInfoTypeType *DataPtr;

                  NewMailPtr = (FpLceNwlDataType*) AllocateMailPacket(FP_DLC_LCE_TASK, (uint16) (sizeof(FpLceNwlDataType) - 1 + sizeof(IeInfoTypeType)));
                  NewMailPtr->PrimitiveIdentifier = FP_MM_DATA_REQ;
                  NewMailPtr->bInstance = bMmei;
                  NewMailPtr->bLength = (uint8) (2 + sizeof(IeInfoTypeType));
                  NewMailPtr->bTI_PD = TransIdArr[bTi];
                  NewMailPtr->bMessageType = MM_INFO_SUG;

                  DataPtr = (IeInfoTypeType*) NewMailPtr->InformationElements;
                  DataPtr->bMessageType = IE_INFO_TYPE;
                  DataPtr->bInfoLength = 1;
                  DataPtr->bParameter[0] = LOCATE_SUGGEST;
                  DeliverMail((uint8*) NewMailPtr);

                  NewMailPtr = (FpLceNwlDataType*) AllocateMailPacket(FP_DLC_LCE_TASK, (uint16) (sizeof(FpLceNwlDataType) - 1 + sizeof(IeInfoTypeType)));
                  NewMailPtr->PrimitiveIdentifier = FP_MM_DATA_REQ;
                  NewMailPtr->bInstance = bMmei;
                  NewMailPtr->bLength = (uint8) (2 + sizeof(IeInfoTypeType));
                  NewMailPtr->bTI_PD = TransIdArr[bTi];
                  NewMailPtr->bMessageType = MM_INFO_SUG;

                  DataPtr = (IeInfoTypeType*) NewMailPtr->InformationElements;
                  DataPtr->bMessageType = IE_INFO_TYPE;
                  DataPtr->bInfoLength = 1;
                  DataPtr->bParameter[0] = 0x80 | LOCATE_SUGGEST;
                  DeliverMail((uint8*) NewMailPtr);
               }
               FpMmReleaseLinkReq(PARTIAL_RELEASE, __LINE__);
               break;
            #endif

            #ifdef MM_FP_PP_IDENTITY_SUPPORT
            case FP_MNMM_IDENTITY_REQ:
               {
                  FpLceNwlDataType * NewMailPtr;
                  IeIdentityType *DataPtr;

                  NewMailPtr = (FpLceNwlDataType*) AllocateMailPacket(FP_DLC_LCE_TASK, (uint16) (sizeof(FpLceNwlDataType) - 1 + sizeof(IeIdentityType)));
                  NewMailPtr->PrimitiveIdentifier = FP_MM_DATA_REQ;
                  NewMailPtr->bInstance = bMmei;
                  NewMailPtr->bLength = (uint8) (2 + sizeof(IeIdentityType));
                  NewMailPtr->bTI_PD = TransIdArr[bTi];   //FpMmDataPtr->bCcTransId;
                  NewMailPtr->bMessageType = MM_IDENTITY_REQ;

                  DataPtr = (IeIdentityType*) NewMailPtr->InformationElements;
                  DataPtr->bMessageType = IE_IDENTITY_TYPE;
                  DataPtr->bInfoLength = 2;
                  DataPtr->IdentityGroup = ((recDataType*) MailPtr)->bData[1];
                  DataPtr->IdentityType = ((recDataType*) MailPtr)->bData[2];
                  DeliverMail((uint8*) NewMailPtr);

                  StartMmTimer(MM_IDENT_2_TIMER_VALUE);
                  FpMmDataPtr->State = st_IDENTITY_PENDING;
               }
               break;
            #endif

            #ifdef MM_FP_AUTH_USER
            case FP_MNMM_USER_AUTHENTICATE_REQ:
               {
                  uint8 Rand[8];

                  RandomGenerator(Rand);
                  RandomGenerator(bDataPtr->Rs);

                  StartAuth(bDataPtr->Rs, Rand, PP_UPI_Authtication);
               }
               FpMmDataPtr->State = st_PP_AUTH_USER__WAITING_ON_AUTH_PP_REPLY;
               break;
            #endif

            #ifdef MM_FP_AUTH_AC
            case FP_MNMM_PP_AUTHENTICATE_AC_REQ:
               bDataPtr->bEnrollIndex = ((recDataType*) MailPtr)->bData[1];
               {
                  uint8 Rand[8];

                  RandomGenerator(Rand);
                  RandomGenerator(bDataPtr->Rs);

                  StartAuth(FpMmDataPtr->bDataPtr->Rs, Rand, PP_AC_Authtication);
               }

               FpMmDataPtr->State = st_PP_AUTH_AC__WAITING_ON_AUTH_PP_REPLY;
               break;
            #endif

            case FP_MNMM_PP_AUTHENTICATE_UAK_REQ:
               // This procedure call both be called on an unassigned link,
               // instance 0 (during location) and on an assigned link,
               // instance 1-6 (during conversation), so wee have to use
               // the enroll index.
               bDataPtr->bEnrollIndex = ((recDataType*) MailPtr)->bData[1];
               DEB_INFO ("[%u]Handle FP_MNMM_PP_AUTHENTICATE_UAK_REQ, EnrollIndex is: %u\n",
                   bMmei, bDataPtr->bEnrollIndex);

               // Store the task to receive the result.
               bDataPtr->bReceiveTask = ((recDataType*) MailPtr)->bData[2];

               {
                  uint8 Rand[8];

                  RandomGenerator(Rand);
                  RandomGenerator(bDataPtr->Rs);

                  StartAuth(bDataPtr->Rs, Rand, PP_UAK_Authtication);
               }

               FpMmDataPtr->State = st_PP_AUTH_UAK__WAITING_ON_AUTH_PP_REPLY;
               break;

            case FP_MNMM_CIPHER_REQ:
               SendCipherRequest();
               FpMmReleaseLinkReq(PARTIAL_RELEASE, __LINE__);
               break;

            case FP_MNMM_FT_TERM_ACC_RIGHTS_REQ:
               {
                  uint16 MailLength;
                  TaskIdentifier OrgTask, DestTask;

                  // Get MailInfo
                  os_GetMailInfo(MailPtr, &MailLength, &OrgTask, &DestTask);
                  if (MailLength > (sizeof(PrimitiveType) + 3)) {
                     /* HG ist nicht in Datenbasis enthalten: direkt rauswerfen */
                     FpLceNwlDataType *NewMailPtr;
                     uint8 bLength;
                     uint8 bInfoLength;

                     bInfoLength = ((recDataType*) MailPtr)->bData[2];
                     bLength = (uint8) (sizeof(FpLceNwlDataType) - 1 + bInfoLength);

                     NewMailPtr = (FpLceNwlDataType*) AllocateMailPacket(FP_DLC_LCE_TASK, bLength);
                     NewMailPtr->PrimitiveIdentifier = FP_MM_DATA_REQ;
                     NewMailPtr->bInstance = bMmei;
                     NewMailPtr->bLength = (uint8) (bLength - sizeof(PrimitiveType) - 2);
                     NewMailPtr->bTI_PD = TransIdArr[bTi];
                     NewMailPtr->bMessageType = MM_ACC_RIGHTS_TERMINATE_REQ;
                     memcpy(NewMailPtr->InformationElements, &((recDataType*) MailPtr)->bData[3], bInfoLength);
                     DeliverMail((uint8*) NewMailPtr);
                     /* und Link nach Tmo beenden */
                     FpMmReleaseLinkReq(PARTIAL_RELEASE, __LINE__);
                  } else {
                    /* HG ist in Datenbasis enthalten: Timer und State aufsetzen */
                    bDataPtr->bEnrollIndex = ((recDataType*) MailPtr)->bData[1];
                     /*--- DEB_INFO ("[%u](%u) vor SendAccessRightsAccept_or_TerminateRequest, Enroll_Index %u\n", ---*/
                         /*--- bMmei, bTi, bDataPtr->bEnrollIndex); ---*/   /* testing!!! */
                    SendAccessRightsAccept_or_TerminateRequest( MM_ACC_RIGHTS_TERMINATE_REQ, bDataPtr->bEnrollIndex + 1);
                    StartMmTimer(MM_ACCESS_2_TIMER_VALUE);
                    FpMmDataPtr->State = st_ACCESS_RIGHTS_TERMINATE_REQUEST;
                  }
               }
               break;

            case FP_MNMM_KEY_ALLOCATE_REQ:
               {
                  uint8 Rand[8];

                  bDataPtr->bEnrollIndex = ((recDataType*) MailPtr)->bData[1];
                  /*--- DEB_INFO ("[%u]FP_MNMM_KEY_ALLOCATE_REQ, enroll_idx %u, vor RandomGenerator\n", ---*/
                      /*--- bMmei, FpMmDataPtr->bDataPtr->bEnrollIndex); ---*/  /* testing!!! */
                  RandomGenerator(Rand);
                  RandomGenerator(bDataPtr->Rs);
                  StartAuth(bDataPtr->Rs, Rand, PP_AC_Authtication);
               }

               FpMmDataPtr->State = st_KEY_ALLOC__WAITING_ON_AUTH_PP_REPLY;
               break;

            case FP_MM_DATA_IND:
               if(bTi != 0)
               {
                  FpMmReleaseLinkReq(FULL_RELEASE, __LINE__);
                  break;
               }

               switch(((FpLceNwlDataType*) MailPtr)->bMessageType)
               {
                  case MM_CIPHER_SUG:
                     // To pass testcase TC_FT_MM_BV_CH_05.
                     // The feature is optionel, so the testcase should not
                     // be run. But it is.
                     MmSendRejectMessage(MM_CIPHER_REJ, REJ_IE_ERROR);
                     FpMmReleaseLinkReq(FULL_RELEASE, __LINE__);
                     break;

                  case MM_LOC_REQ:
                     /* LOCATE_REQ */
                     #ifdef PCCOMPILE
                        printf("MM_LOC_REQ %d\n", bTi);
                     #endif
                     {
                        IePortableIdentityIpuiType *IpuiInfoPtr;
                        IeFixedIdentityType *ParkInfoPtr;
                        uint8 *bIpuiPtr;
                        uint8 *bEscToPropPtr;
                        uint8 *TerminalCapInfoPtr;

                        IpuiInfoPtr = (IePortableIdentityIpuiType *)MmGetInfoEle(IE_PORT_ID);
                        ParkInfoPtr = (IeFixedIdentityType *)MmGetInfoEle(IE_FIXED_ID);
                        TerminalCapInfoPtr = MmGetInfoEle(IE_TERM_CAP);
                        bEscToPropPtr = MmGetInfoEle(IE_ESC_TO_PROP);
                        if (!IpuiInfoPtr) {
                           MmSendRejectMessage(MM_LOC_REJ, REJ_IE_ERROR);
                           FpMmReleaseLinkReq(FULL_RELEASE, __LINE__);
                        } else {
                           uint8 indexEnrollment;
                           uint8 bTmpIpuiArr[5];

                           bIpuiPtr = IpuiInfoPtr->bIpui;

                           for ( indexEnrollment = 0; indexEnrollment < PROJCFG_FP_MM_INSTANCES; indexEnrollment++)
                           {
                                if ( indexEnrollment < ( PROJCFG_FP_MM_INSTANCES - 1))
                                    EepromRead( ( uint16)( EEPROM_IPUI_1 + 5 * indexEnrollment), 5, bTmpIpuiArr);
                                else
                                { 
                                    if ( ExtAccountGetSetByIPUI( bIpuiPtr) == indexEnrollment)
                                        memcpy( &bTmpIpuiArr, &extAuthSets[indexEnrollment].account.ipui, 5);
                                    else
                                        memset( &bTmpIpuiArr, 0, 5);
                                }

                                if ( memcmp( bTmpIpuiArr, bIpuiPtr, 5) == 0)
                                {
#if defined(CATIQ)
                                    uint8 reason;

                                    if ( REJ_NO_REJECT_REASON != ( reason = fp_handle_codec_list( MmGetInfoEle(IE_CODEC_LIST), ( uint8 *) &bDataPtr->CodecList, MM_MAXLEN_CODEC_LIST )))
                                    {
                                        DEB_WARN( "negotiation of codec list failed, reason: 0x%x\n", reason );
                                        MmSendRejectMessage(MM_LOC_REJ, REJ_IE_ERROR);
                                        FpMmReleaseLinkReq(FULL_RELEASE, __LINE__);
                                        return ;
                                    }
#endif  
                                    if ( indexEnrollment < ( PROJCFG_FP_MM_INSTANCES - 1))
                                        DlSetHandsetNo( bMmei, indexEnrollment + 1);
                                    else
                                        DlSetHandsetNo( bMmei, 0);

                                    if(bMmei == 0)
                                    {
                                       // Start PP authentication.
                                       bDataPtr->bEnrollIndex = indexEnrollment;
                                       FpMmDataPtr->State = st_LOC_REG__WAITING_ON_PP_AUTH;
                                       mmfp_SaveLocateCtx (bDataPtr->bEnrollIndex, bEscToPropPtr, TerminalCapInfoPtr);
                                       DEB_INFO ("[%u]LOC_REQ, send FP_MNMM_PP_AUTHENTICATE_UAK_REQ, EnrollIndex is: %u\n",
                                           bMmei, bDataPtr->bEnrollIndex);
                                       SendMailP3(FP_MM_TASK, FP_MNMM_PP_AUTHENTICATE_UAK_REQ, 
                                            (uint8) (((bTi^0x01)<<4) | bMmei), 
                                            bDataPtr->bEnrollIndex, FP_MM_TASK);
                                    }
                                    else
                                    {
                                       // Location in conversation, don't authenticate the PP
                                       SendLocateAccept( ( uint8)( indexEnrollment + 1));
                                       StartMmTimer(MM_IDENT_1_TIMER_VALUE);
                                       FpMmDataPtr->State = st_LOC_REG__WAITING_ON_IDENTITY_REPLY;
                                    }
                                 break;
                              }
                           }

                           if ( indexEnrollment == PROJCFG_FP_MM_INSTANCES) 
                           {
                              // The PP is not enrolled, send LOCATE_REJECT
                              MmSendRejectMessage(MM_LOC_REJ, REJ_IPUI_UNKNOWN);
                              FpMmPrepareTerminateAccessRights (IpuiInfoPtr, ParkInfoPtr);
                              FpMmReleaseLinkReq(PARTIAL_RELEASE, __LINE__);
                           }
                        }
                     }
                     break;

                  case MM_AUTHENTICATION_REQ:
                     {
                        uint8 *bAuthInfoPtr;
                        uint8 *bRandInfoPtr;

                        // Find the information elements.
                        bAuthInfoPtr = MmGetInfoEle(IE_AUTH);
                        bRandInfoPtr = MmGetInfoEle(IE_RAND);

                        if((bAuthInfoPtr == NULL) || (bRandInfoPtr == NULL))
                        {
                           MmSendRejectMessage(MM_AUTHENTICATION_REJ, REJ_IE_ERROR);
                           FpMmReleaseLinkReq(FULL_RELEASE, __LINE__);
                        }
                        else if(((IeAuthType*) bAuthInfoPtr)->bAuthAlgId != DECT_STANDARD_AUTHENTICATION_ALGORITHM_1)
                        {
                           // Check Auth algo
                           MmSendRejectMessage(MM_AUTHENTICATION_REJ, REJ_AUTH_ALGORITHM_NOT_SUPPORTED);
                           FpMmReleaseLinkReq(FULL_RELEASE, __LINE__);
                        }
                        else if(((IeAuthType*) bAuthInfoPtr)->bAuthKeyType_No != (UAK_TYPE | IPUI_PARK_RELATED))
                        {
                           // Check Key Type and number
                           MmSendRejectMessage(MM_AUTHENTICATION_REJ, REJ_AUTH_KEY_NOT_SUPPORTED);
                           FpMmReleaseLinkReq(FULL_RELEASE, __LINE__);
                        }
                        else
                        {
                           if(bMmei == 0)
                           {
                              MmSendRejectMessage(MM_AUTHENTICATION_REJ, REJ_IPUI_UNKNOWN);
                              FpMmReleaseLinkReq(FULL_RELEASE, __LINE__);
                           }
                           else
                           {
                              uint8 bRs[8];

                              RandomGenerator(bRs);

                              bDataPtr->bEnrollIndex = ( uint8)( bMmei - 1);
                              StartAuth(bRs, ((IeRandType*) bRandInfoPtr)->bRandField, FP_UAK_Authtication);

                              FpMmDataPtr->State = st_FP_AUTH__WAITING_ON_AUTH_FP_REPLY;
                           }
                        }
                     }
                     break;

                  case MM_ACCESS_RIGHTS_REQ:  /* CATIQ */ 
                     {
                        uint8 *InfoPtrAuth;
                        uint8 *InfoPtrPortId;
                        uint8 *InfoPtrIwu;
                        uint8 *InfoModelId;
                        uint8 *InfoPtrTerminalCap;
                        uint8 *bIpuiPtr;
                        u8 HandsetFacilities, EnrollId, StartIndex, EndIndex;
#if defined(CATIQ)
                        uint8 reason;
                        uint8 *p_ie_codec_list_capabilities;
#endif
                        EmcModelType    EmcModel;
                        TerminalCapType TerminalCap;
                        uint8           terminalCapAdditionalOptions = DECT_PP_CAPABILITIES_NONE;
                        uint8           useExtAccount = 0;
                        uint8           bExtendedN250 = 0;

                        // Check if enrollment is allowed
                        if(!(bFixedPartCap[4]&0x08))
                        {
                           MmSendRejectMessage(MM_ACCESS_RIGHTS_REJ, REJ_TIMER_EXPIRY);
                           FpMmReleaseLinkReq(FULL_RELEASE, __LINE__);
                           return;
                        }
#if defined(CATIQ)
                        p_ie_codec_list_capabilities = MmGetInfoEle(IE_CODEC_LIST);
                        if ( REJ_NO_REJECT_REASON != ( reason = fp_handle_codec_list( p_ie_codec_list_capabilities, ( uint8 *) &bDataPtr->CodecList, MM_MAXLEN_CODEC_LIST )))
                        {
                            DEB_WARN( "negotiation of codec list failed, reason: 0x%x\n", reason );
                            MmSendRejectMessage(MM_ACCESS_RIGHTS_REJ, reason );
                            FpMmReleaseLinkReq(FULL_RELEASE, __LINE__);
                            return ;
                        }
#endif  
                        // Find Auth Field in mail
                        InfoPtrAuth = MmGetInfoEle(IE_AUTH);

                        // Find Portable ID
                        InfoPtrPortId = MmGetInfoEle(IE_PORT_ID);

                        // Find Terminal Capabilities ID
                        InfoPtrTerminalCap = MmGetInfoEle(IE_TERM_CAP);

                        // Find proprietary information
                        if ((InfoModelId = MmGetInfoEle(IE_MODEL_ID))) {
                          if (InfoModelId[1] != 3) {
                            DEB_WARN ("MM_ACCESS_RIGHTS_REQ, unexpected model id length, %u\n",
                              InfoModelId[1]);
                            InfoModelId = NULL;
                          }
                        }
                        InfoPtrIwu = MmGetInfoEle(IE_IWU_TO_IWU);
                        if (!InfoPtrIwu) {
                          InfoPtrIwu = MmGetInfoEle(IE_ESC_TO_PROP);
                        }

                        // Check if Auth is precent and length field in Auth
                        if((InfoPtrPortId == NULL) || (InfoPtrAuth == NULL))
                        {
                           label_RejectAccessRights:

                           // Reject Access Rights
                           MmSendRejectMessage(MM_ACCESS_RIGHTS_REJ, REJ_IE_ERROR);
                           // Release link and MM instance
                           FpMmReleaseLinkReq(FULL_RELEASE, __LINE__);
                        }
                        else
                        {
                           uint8 indexEnrollment = ( PROJCFG_FP_MM_INSTANCES - 1);
                           uint8 bTmpIpuiArr[5];
                           uint8 bAlreadyEnrolled;

                           if(((IeAuthType *)InfoPtrAuth)->bInfoLength > 4)
                           {
                              // Check for testcase TC_FT_MM_BI_03
                              goto label_RejectAccessRights;
                           }

                           #ifdef PROTOCOL_PROPRIETARY_ENROLL
                           bProprietaryEnroll = 0;
                           if((((IeAuthType *)InfoPtrAuth)->bAuthAlgId == 0x7f) && (((IeAuthType *)InfoPtrAuth)->bAuthKeyType_No == 0xf3))
                           {
                              // Proprietary enroll.
                              bProprietaryEnroll = 1;
                              // The information element is one byte longer in this case, so
                              // decrease the ptr, the following references to the pointer is OK.
                              InfoPtrAuth = ((uint8*) InfoPtrAuth) - 1;
                           }
                           #endif

                           // Portable ID is present
                           bIpuiPtr = ((IePortableIdentityIpuiType*) InfoPtrPortId)->bIpui;

                           // Check IPUI
                           if((bIpuiPtr[0] == 0xff) && (bIpuiPtr[1] == 0xff) && (bIpuiPtr[2] == 0xff) &&
                              (bIpuiPtr[3] == 0xff) && (bIpuiPtr[4] == 0xff))
                           {
                              // Not a valid IPUI, but used i PP's which are not
                              // set up properly.
                              MmSendRejectMessage(MM_ACCESS_RIGHTS_REJ, REJ_IPUI_NOT_ACCEPTED);    // Reject Access Rights
                              FpMmReleaseLinkReq(FULL_RELEASE, __LINE__);    // Release link and MM instance
                              return;
                           }

                           EnrollId = 0xff;
#if defined(PROTOCOL_SWISSVOICE_COMPATIBLE)
                           if (InfoPtrIwu) {
                              if (extract_emc ((acip_buffer_t *)InfoPtrIwu) == DECT_EMC_SV) {
                                 /* is ACIP_MS_SUBSCRIBER_NUMBER_FE set req */
                                 if ((((IeIwuToIwuInfoBsHsType *)InfoPtrIwu)->bInfoLength == 12) &&
                                     !memcmp (((IeIwuToIwuInfoBsHsType *)InfoPtrIwu)->bProprietaryData, "\x00\x03\x01\x03\x03\x02\x80", 7)) {
                                   EnrollId = ((IeIwuToIwuInfoBsHsType *)InfoPtrIwu)->bProprietaryData[7] - '0';
                                   if (EnrollId && (EnrollId <= 6)) {
                                     EnrollId--;
                                   } else {
                                     EnrollId = 0xff;
                                   }
                                   DEB_INFO ("[%u]MM_ACCESS_RIGHTS_REQ, is swissvoice\n",
                                       EnrollId);
                                 } else {
                                   DEB_WARN ("MM_ACCESS_RIGHTS_REQ, unknown acip cmd, %*B\n",
                                       8, ((IeIwuToIwuInfoBsHsType *)InfoPtrIwu)->bProprietaryData);
                                 }
                              } else {
                                 DEB_INFO ("MM_ACCESS_RIGHTS_REQ, no swissvoice\n");
                              }
                           }
#endif
                               
                            bAlreadyEnrolled = 0;
                            if ( useExtAccount)
                            {
                                indexEnrollment = ExtAccountGetSetByIPUI( bIpuiPtr);
                                if ( indexEnrollment != EXT_ACCOUNT_SET_UNASSIGNED)
                                {
                                    bAlreadyEnrolled = 1;
                                    goto label_PerformEnrollment;
                                }      

                                indexEnrollment = ExtAccountGetFreeSet();
                                if ( indexEnrollment != EXT_ACCOUNT_SET_UNASSIGNED)
                                    goto label_PerformEnrollment;
                            }
                            else
                            {
                                // See if the PP is already enrolled, in this case
                                // substitute the enrollment.
                                for ( indexEnrollment = 0; indexEnrollment < ( PROJCFG_FP_MM_INSTANCES - 1); indexEnrollment++)
                                {
                                   EepromRead( ( uint16)( EEPROM_IPUI_1 + 5 * indexEnrollment), 5, bTmpIpuiArr);

                                   if(memcmp(bTmpIpuiArr, bIpuiPtr, 5) == 0)
                                   {
                                      // The PP is already enrolled.
                                      if (EnrollId != 0xff) {
                                        /* delete old enrollment */
                                        DeleteEnrollment( indexEnrollment + 1);
                                        break;
                                      } else {
                                        bAlreadyEnrolled = 1;
                                        goto label_PerformEnrollment;
                                      }
                                   }
                                }

                                // Find a free enrollment.
                                if (EnrollId != 0xff) {
                                  StartIndex = EnrollId;
                                  EndIndex = StartIndex + 1;
                                } else {
                                  StartIndex = 0;
                                  EndIndex = PROJCFG_FP_MM_INSTANCES - 1;
                                }
                                for ( indexEnrollment = StartIndex; indexEnrollment < EndIndex; indexEnrollment++) {
                                   EepromRead( ( uint16)( EEPROM_IPUI_1 + 5 * indexEnrollment), 5, bTmpIpuiArr);

                                   if((bTmpIpuiArr[0] == 0xff) && (bTmpIpuiArr[1] == 0xff) && (bTmpIpuiArr[2] == 0xff) &&
                                      (bTmpIpuiArr[3] == 0xff) && (bTmpIpuiArr[4] == 0xff))
                                   {
                                      // Wee have found a free enrollment.
                                      goto label_PerformEnrollment;

                                   }
                                }
                            }        

                           #if defined(PROTOCOL_SUBSTITUTE_LAST_SUBSCRIPTION)
                              // No free enrollments, substitute the last subscription.
                              indexEnrollment = ( uint8)( PROJCFG_FP_MM_INSTANCES - 2);

                              if ( ccfp_IsCcIdle( ( uint8)( indexEnrollment + 1)) == 0x00)
                              {
                                 // Active call, don't enroll.
                                 MmSendRejectMessage(MM_ACCESS_RIGHTS_REJ, REJ_UNSUFFICIENT_MEMORY);
                                 FpMmReleaseLinkReq(FULL_RELEASE, __LINE__);    // Release link and MM instance
                                 break;
                              }
                           #else
                              // No free enrollments, reject the enrollment
                              // i.e. send ACCESS_RIGHTS_REJECT.
                              // Reject Access Rights
                              MmSendRejectMessage(MM_ACCESS_RIGHTS_REJ, REJ_UNSUFFICIENT_MEMORY);
                              FpMmReleaseLinkReq(FULL_RELEASE, __LINE__);    // Release link and MM instance
                              break;
                           #endif
                           
                           label_PerformEnrollment:
                           bDataPtr->bEnrollIndex = indexEnrollment;
                           memcpy(bDataPtr->bIpuiArr, bIpuiPtr, 5);
                           if ( bDataPtr->bEnrollIndex < ( PROJCFG_FP_MM_INSTANCES - 1))
                               EepromRead( ( uint16)( EEIR_OFFS( handset_prop) + bDataPtr->bEnrollIndex), 1, &HandsetFacilities);
                           else
                               HandsetFacilities = extAuthSets[bDataPtr->bEnrollIndex].account.handsetFacilities; 
                           HandsetFacilities &= ~HANDSET_MANUFACTURER_MASK;
                           EmcModel.Emc = DECT_EMC_UNKNOWN;
                           EmcModel.Model = 0;

                           terminalCapAdditionalOptions |= 
                               mmfp_HandleTerminalCapabilities (InfoPtrTerminalCap, &TerminalCap);
                            
                           if (InfoModelId) {
                             EmcModel.Emc = (InfoModelId[2] << 8 ) | InfoModelId[3];
                             EmcModel.Model = InfoModelId[4];
                             HandsetFacilities |= HANDSET_MANUFACTURER_EMC_AVAILABLE;
                           } else if (InfoPtrIwu) {
                             EmcModel.Emc = extract_emc ((acip_buffer_t *)InfoPtrIwu);
                             HandsetFacilities |= HANDSET_MANUFACTURER_EMC_AVAILABLE;
                             if (EmcModel.Emc == DECT_EMC_SIEMENS) {
                               unsigned int headline = 0;

                               EmcModel.Model = extract_siemens_model (InfoPtrIwu, &headline);
                               if (!headline) {
                                 terminalCapAdditionalOptions |=
                                     DECT_PP_CAPABILITIES_SIEMENS_NO_GRAPHIC_HEADLINE;
                                 if (InfoPtrTerminalCap && (TerminalCap.max_row == 2)) {
                                   /* Fuer Siemens Gigaset C1 auf DLC Ebene erhoehten */
                                   /* Retransmit Counter verwenden */
                                   bExtendedN250 = 1;
                                 }
                               }
                               mmfp_AdjustSiemensTerminalCapabilities (InfoPtrTerminalCap, 
                                   &TerminalCap);
                             }
                           }
                           DEB_INFO ("[%u]MM_ACCESS_RIGHTS_REQ, emc/model is: 0x%x / %u\n",
                               bDataPtr->bEnrollIndex, EmcModel.Emc, EmcModel.Model);

#ifdef undef
                           /* testing!!! */
                           if ( emu_eeprom_data)
                               DEB_INFO ("MM_ACCRESS_RIGHTS_REQ, %u, %*B, %u\n",
                                   EENIR_OFFS(EmcModel), 
                                   22, &emu_eeprom_data[EENIR_OFFS(EmcModel)], 
                                   EENIR_OFFS(reserved20));
#endif

                           bDataPtr->bIwuPtr = NULL;
                           if(InfoPtrIwu) {
                             if (EmcModel.Emc != DECT_EMC_UNKNOWN) {
                               /* remember for upper layer Handling */
                               bDataPtr->bIwuPtr = Alloc((uint16) (((IeIwuToIwuType*) InfoPtrIwu)->bInfoLength + 2 + 1));
                               if(bDataPtr->bIwuPtr)
                               {
                                 *bDataPtr->bIwuPtr = (uint8) (((IeIwuToIwuType*) InfoPtrIwu)->bInfoLength + 2);
                                 memcpy(bDataPtr->bIwuPtr + 1, InfoPtrIwu, ((IeIwuToIwuType*) InfoPtrIwu)->bInfoLength + 2);
                               }
                             }
#if defined(PROTOCOL_SWISSVOICE_COMPATIBLE)
                             if (EmcModel.Emc == DECT_EMC_SV) {
                               memcpy (AuthPortabId, &InfoPtrPortId[5], 4);
                             }
#endif
                           }

                            if ( bDataPtr->bEnrollIndex < ( PROJCFG_FP_MM_INSTANCES - 1))
                            {
                                DlSetHandsetNo (bMmei, bDataPtr->bEnrollIndex + 1);
                                DlSetN250( bDataPtr->bEnrollIndex + 1, bExtendedN250);
                                EepromWrite ((uint16) (EEIR_OFFS(handset_prop) + 
                                  bDataPtr->bEnrollIndex), 1, &HandsetFacilities);
                                EepromWrite ((uint16) (EE_EMC_MODEL(bDataPtr->bEnrollIndex)), 
                                  sizeof (EmcModel), (uint8 *)&EmcModel);
                                EepromWrite ((uint16) (EE_TERMINAL_CAP(bDataPtr->bEnrollIndex)), 
                                  sizeof (TerminalCap), (uint8 *)&TerminalCap);
                                EepromWrite( ( uint16)( EE_TERMINAL_CAP_ADDITIONAL_OPTIONS( bDataPtr->bEnrollIndex)), 
                                             sizeof( uint8), 
                                             ( uint8 *)&terminalCapAdditionalOptions);

                                {
                                  unsigned char TerminalCapValid;

                                  EepromRead ((uint16) (EENIR_OFFS(TerminalCapValid)), 
                                    sizeof (TerminalCapValid), (uint8 *)&TerminalCapValid);
                                  TerminalCapValid |= ( 1 << bDataPtr->bEnrollIndex);
                                  EepromWrite ((uint16) (EENIR_OFFS(TerminalCapValid)), 
                                    sizeof (TerminalCapValid), (uint8 *)&TerminalCapValid);
                                }
                            }
                            else
                            {
                                DlSetHandsetNo( bMmei, 0);

                                extAuthSets[bDataPtr->bEnrollIndex].account.handsetFacilities = HandsetFacilities;
                                memcpy( &extAuthSets[bDataPtr->bEnrollIndex].account.emcModel, &EmcModel, sizeof( extAuthSets[bDataPtr->bEnrollIndex].account.emcModel));
                                memcpy( &extAuthSets[bDataPtr->bEnrollIndex].account.terminalCap, &TerminalCap, sizeof( extAuthSets[bDataPtr->bEnrollIndex].account.terminalCap));
                                extAuthSets[bDataPtr->bEnrollIndex].account.terminalCapAdditionalOptions = terminalCapAdditionalOptions;
                                extAuthSets[bDataPtr->bEnrollIndex].account.terminalCapValid             = 1;
                            }

                           if((((IeAuthType*) InfoPtrAuth)->bAuthKeyType_No&0xf0) == 0x10)
                           {
                              // UAK present in PP. Testcase TC_FT_MM_BV_AR_06
                              if(bAlreadyEnrolled)
                              {
                                 // UAK present in FP, accept the enrollment.
                                 Enroll();
                                 FpMmReleaseLinkReq(PARTIAL_RELEASE, __LINE__);    // Release link and MM instance
                              }
                              else
                              {
                                 // UAK not present, delete the enrollment.
                                 EepromRead((uint16) (EEPROM_IPUI_1), 5, bTmpIpuiArr);

                                 if((bTmpIpuiArr[0] == 0xff) && (bTmpIpuiArr[1] == 0xff) && (bTmpIpuiArr[2] == 0xff) &&
                                    (bTmpIpuiArr[3] == 0xff) && (bTmpIpuiArr[4] == 0xff) &&
                                    (EepromReadByte((uint16) (EEPROM_UAK_1)) != 0xff) && (EepromReadByte((uint16) (EEPROM_UAK_1+1)) != 0xff))
                                 {
                                    bDataPtr->bEnrollIndex = 0;
                                    Enroll();
                                    FpMmReleaseLinkReq(PARTIAL_RELEASE, __LINE__);    // Release link and MM instance
                                 }
                                 else
                                 {
                                    MmSendRejectMessage(MM_ACCESS_RIGHTS_REJ, REJ_AUTH_KEY_NOT_SUPPORTED);
                                    FpMmReleaseLinkReq(FULL_RELEASE, __LINE__);    // Release link and MM instance
                                 }
                              }
                           }
                           else
                           {
                              #if defined(MM_FP_AUTH_AC)
                                 EepromWrite((uint16) (EEPROM_IPUI_1 + 5*bDataPtr->bEnrollIndex), 5, bDataPtr->bIpuiArr);
                                 /* Wechsel der Datenbasis (bTi) */
                                 SendMailP2(FP_MM_TASK, FP_MNMM_PP_AUTHENTICATE_AC_REQ, (uint8) (((bTi^0x01)<<4) | bMmei),
                                     FpMmDataPtr->bDataPtr->bEnrollIndex);  
                                 #if defined(PROTOCOL_RF_POWER_CONTROL) || defined(PROTOCOL_DUAL_SLOT_DIVERSITY)
                                    // The number of enrolled handsets has changed, calculate the new
                                    // number of enrolled handsets. Used by the power algoritm and
                                    // dual slot diversity in 2G4 version.
                                    mmfp_GetNumberOfEnrollment();
                                 #endif
                              #else
                                /* Wechsel der Datenbasis (bTi) */
                                SendMailP2( FP_MM_TASK, 
                                            FP_MNMM_KEY_ALLOCATE_REQ, 
                                            ( uint8)( ( ( bTi ^ 0x01) << 4) | bMmei), 
                                            FpMmDataPtr->bDataPtr->bEnrollIndex);  
                                FpMmDataPtr->State = st_ACCESS_RIGHTS_REQUEST;
                              #endif
                           }
                        }
                     }
                     break;

                  case MM_ACC_RIGHTS_TERMINATE_REQ:
                     /* ACCESS-RIGHTS-TERMINATE-REQ */
                     {
                        IePortableIdentityIpuiType *IpuiInfoPtr;
                        uint8 *bIpuiPtr;

                        IpuiInfoPtr = (IePortableIdentityIpuiType *)MmGetInfoEle(IE_PORT_ID);
                        if (!IpuiInfoPtr) {
                           MmSendRejectMessage(MM_ACC_RIGHTS_TERMINATE_REJ, REJ_IE_ERROR);
                           FpMmReleaseLinkReq(FULL_RELEASE, __LINE__);
                        } else {
                           uint8 i;
                           uint8 bTmpIpuiArr[5];

                           bIpuiPtr = IpuiInfoPtr->bIpui;
                           for (i=0; i<(PROJCFG_FP_MM_INSTANCES-1); i++) {
                              EepromRead((uint16) (EEPROM_IPUI_1 + 5*i), 5, bTmpIpuiArr);
                              if (!memcmp (bTmpIpuiArr, bIpuiPtr, 5)) {
                                 DlSetHandsetNo (bMmei, i+1);
                                 DlSetN250 (i+1, 0);
                                 // Start PP authentication.
                                 bDataPtr->bEnrollIndex = i;
                                 FpMmDataPtr->State = st_ACCESS_RIGHTS_TERMINATE__WAITING_ON_PP_AUTH;
                                 DEB_INFO ("[%u]ACCESS_RIGHTS_TERMINATE_REQ, send FP_MNMM_PP_AUTHENTICATE_UAK_REQ, EnrollIndex is: %u\n",
                                    bMmei, bDataPtr->bEnrollIndex);
                                 SendMailP3(FP_MM_TASK, FP_MNMM_PP_AUTHENTICATE_UAK_REQ, 
                                    (uint8) (((bTi^0x01)<<4) | bMmei), 
                                    bDataPtr->bEnrollIndex, FP_MM_TASK);
                                 break;
                              }
                           }
                           if (i == (PROJCFG_FP_MM_INSTANCES-1)) {
                              // The PP is not enrolled; design: accept terminate immediately
                              MmSendRejectMessage (MM_ACC_RIGHTS_TERMINATE_ACC, REJ_NO_REJECT_REASON);
                              FpMmReleaseLinkReq(FULL_RELEASE, __LINE__);
                           }
                        }
                     }
                     break;

                  default:
                     FpMmReleaseLinkReq(FULL_RELEASE, __LINE__);
                     break;
               }
               break;

            default:
               // suspend clear if instance is used for hidden auth
               if ( bDataPtr && ( bDataPtr->bEnrollIndex <= ( PROJCFG_FP_MM_INSTANCES - 1)) 
                 && ( extAuthSets[bDataPtr->bEnrollIndex].nextAction != EXT_AUTH_NEXT_ACTION_STORE_REPEATED_KS))
                   break;

               ClearState();
               break;
         }
         break;


      // -----------------------------------------------------------------------
      //   Procedure: Authentication of FT, see 8.22 in EN 300 444
      // -----------------------------------------------------------------------

      #ifdef MM_FP_PP_IDENTITY_SUPPORT
      case st_IDENTITY_PENDING:
         switch(((FpLceNwlDataType*) MailPtr)->PrimitiveIdentifier)
         {
            case TIMEOUT:
               FpMmReleaseLinkReq(PARTIAL_RELEASE, __LINE__);
               break;
            case FP_MM_DATA_IND:
               switch(((FpLceNwlDataType*) MailPtr)->bMessageType)
               {
                  case MM_IDENTITY_REP:
                     FpMmReleaseLinkReq(PARTIAL_RELEASE, __LINE__);
                     break;
               }
               break;
         }
         break;
      #endif


      // -----------------------------------------------------------------------
      //   Procedure: Location registration, see 8.31 in EN 300 444
      //
      //   The location status is not used in the FP. The PP is paged
      //   if it is enrolled. It is not checked if the PP has a TPUI.
      // -----------------------------------------------------------------------

      case st_LOC_REG__WAITING_ON_PP_AUTH:
         switch(((FpLceNwlDataType*) MailPtr)->PrimitiveIdentifier)
         {
            case FP_MNMM_PP_AUTHENTICATE_REJ:
               // Location failed.
               /*--- DEB_INFO ("[%u](%u)FP_MNMM_PP_AUTHENTICATE_REJ", ---*/
                   /*--- bMmei, bTi); ---*/ /* testing!!! */
               mmfp_ClearLocateCtx (bDataPtr->bEnrollIndex);
               MmSendRejectMessage(MM_LOC_REJ, REJ_AUTH_FAILED);
               /* HG hat falschen Key: Terminate und bei Cfm/Tmo: ClearEnroll */
               FpMmPrepareTerminateAccessRights (NULL, NULL);
               FpMmReleaseLinkReq(PARTIAL_RELEASE, __LINE__);
               break;
            case FP_MNMM_PP_AUTHENTICATE_ACC:
               SendLocateAccept( ( uint8)( bDataPtr->bEnrollIndex + 1));
               StartMmTimer(MM_IDENT_1_TIMER_VALUE);
               FpMmDataPtr->State = st_LOC_REG__WAITING_ON_IDENTITY_REPLY;
               break;
         }
         break;

      case st_LOC_REG__WAITING_ON_IDENTITY_REPLY:
         switch(((FpLceNwlDataType*) MailPtr)->PrimitiveIdentifier)
         {
            case TIMEOUT:
               mmfp_ClearLocateCtx (bDataPtr->bEnrollIndex);
               FpMmReleaseLinkReq(PARTIAL_RELEASE, __LINE__);
               break;
            case FP_MM_DATA_IND:
               switch(((FpLceNwlDataType*) MailPtr)->bMessageType)
               {
                  case MM_TEMPORARY_IDENTITY_ASSIGN_ACK:
                     if(bMmei == 0)
                     {
                        if ( bDataPtr->bEnrollIndex < ( PROJCFG_FP_MM_INSTANCES - 1))
                            mmfp_SendLocateToUI( bDataPtr->bEnrollIndex, bDataPtr);
                        /*--- SendMailP2(BASECTRL_PROTOCOL_CLIENT, FP_MNMM_LOCATE_IND, ---*/ 
                        /*--- (uint8) (bDataPtr->bEnrollIndex + 1), codec_list_capabilities ); ---*/

                        #if defined(PROTOCOL_DISENROLL_INACTIV_HANDSET) || defined (PROTOCOL_AVM_EXT)
                           bActiveHandsets[bDataPtr->bEnrollIndex] = 1;
                        #endif

                        #ifdef PROTOCOL_ESCAPE_TO_PROPRIETARY_IN_LOCATE_REQUEST
                        {
                           IeEscapeToProprietaryType *bInfoPtrEscProp;

                           bInfoPtrEscProp = (IeEscapeToProprietaryType*) MmGetInfoEle(IE_ESC_TO_PROP);
                           if(bInfoPtrEscProp != NULL)
                           {
                              if(bInfoPtrEscProp->bIeDiscType == DISC_EMC)
                              {
                                 // Send proprietary message to USER_TASK
                                 recFpProprietaryIndType *NewMailPtr;

                                 NewMailPtr = (recFpProprietaryIndType*) AllocateMailPacket(BASECTRL_PROTOCOL_CLIENT, (uint16) (sizeof(recFpProprietaryIndType) - 1 + bInfoPtrEscProp->bInfoLength - 3));
                                 NewMailPtr->PrimitiveIdentifier = FP_MNCC_PROPRIETARY_IND;
                                 NewMailPtr->bLocalNo = (uint8) (bDataPtr->bEnrollIndex + 1);
                                 NewMailPtr->bEmcHighByte = bInfoPtrEscProp->bIeDiscHighByte;
                                 NewMailPtr->bEmcLowByte = bInfoPtrEscProp->bIeDiscLowByte;
                                 NewMailPtr->bLength = (uint8) (bInfoPtrEscProp->bInfoLength - 3);
                                 memcpy(NewMailPtr->bData, bInfoPtrEscProp->bData, bInfoPtrEscProp->bInfoLength - 3);
                                 DeliverMail((uint8*) NewMailPtr);
                              }
                           }
                        }
                        #endif
                     }
                     #ifdef MM_FP_LOCATION_UPDATE
                     else
                     {
                        mmfp_SendLocateToUI (bMmei-1, bDataPtr);

                        #if defined(PROTOCOL_DISENROLL_INACTIV_HANDSET) || defined (PROTOCOL_AVM_EXT)
                           bActiveHandsets[bMmei - 1] = 1;
                        #endif
                     }
                     #endif
                     // OK, no break.
                  case MM_TEMPORARY_IDENTITY_ASSIGN_REJ:
                     mmfp_ClearLocateCtx (bDataPtr->bEnrollIndex);
                     FpMmReleaseLinkReq(PARTIAL_RELEASE, __LINE__);
                     break;
               }
               break;

         }
         break;


      // -----------------------------------------------------------------------
      //   Procedure: PT initiated Terminate Access Rights (not GAP !!!)
      //
      // -----------------------------------------------------------------------

      case st_ACCESS_RIGHTS_TERMINATE__WAITING_ON_PP_AUTH:
         switch(((FpLceNwlDataType*) MailPtr)->PrimitiveIdentifier)
         {
            case FP_MNMM_PP_AUTHENTICATE_REJ:
               DEB_INFO ("[%u](%u)FP_MNMM_PP_AUTHENTICATE_REJ",
                   bMmei, bTi); /* testing!!! */
               MmSendRejectMessage (MM_ACC_RIGHTS_TERMINATE_REJ, REJ_AUTH_FAILED);
               FpMmReleaseLinkReq(PARTIAL_RELEASE, __LINE__);
               break;
            case FP_MNMM_PP_AUTHENTICATE_ACC:
               /* accept */
               DeleteEnrollment (bMmei ? bMmei : bDataPtr->bEnrollIndex + 1);
               MmSendRejectMessage (MM_ACC_RIGHTS_TERMINATE_ACC, REJ_NO_REJECT_REASON);
               FpMmReleaseLinkReq (FULL_RELEASE, __LINE__);
               break;
         }
         break;

      // -----------------------------------------------------------------------
      //   Procedure: FT terminating access rights, see 8.31 in EN 300 444
      // -----------------------------------------------------------------------

      case st_ACCESS_RIGHTS_TERMINATE_REQUEST:
         if ((((FpLceNwlDataType*) MailPtr)->PrimitiveIdentifier == TIMEOUT) ||
             ((((FpLceNwlDataType*) MailPtr)->PrimitiveIdentifier == FP_MM_DATA_IND) &&
             ((((FpLceNwlDataType*) MailPtr)->bMessageType == MM_ACC_RIGHTS_TERMINATE_ACC) ||
             ((FpLceNwlDataType*) MailPtr)->bMessageType == MM_ACC_RIGHTS_TERMINATE_REJ))) {
           DeleteEnrollment (bMmei ? bMmei : bDataPtr->bEnrollIndex + 1);
           FpMmReleaseLinkReq(FULL_RELEASE, __LINE__);
         } else {
           DEB_WARN ("[%u]st_ACCESS_RIGHTS_TERMINATE_REQUEST, enroll_idx %u, unexpected prim 0x%x ( 0x%x)\n",
               bMmei, bDataPtr->bEnrollIndex,
               ((FpLceNwlDataType*) MailPtr)->PrimitiveIdentifier,
               (((FpLceNwlDataType*) MailPtr)->PrimitiveIdentifier == FP_MM_DATA_IND) ?
               ((FpLceNwlDataType*) MailPtr)->bMessageType : 0);
         }
         break;


      // -----------------------------------------------------------------------
      //   Procedure: Obtaining access rights, see 8.30 in EN 300 444
      // -----------------------------------------------------------------------

      case st_ACCESS_RIGHTS_REQUEST:
         switch(((FpLceNwlDataType*) MailPtr)->PrimitiveIdentifier)
         {
            case FP_MNMM_KEY_ALLOCATE_REJ:
                MmSendRejectMessage(MM_ACCESS_RIGHTS_REJ, REJ_AUTH_FAILED);
                FpMmReleaseLinkReq(FULL_RELEASE, __LINE__);    // Release link and MM instance
                break;

            case FP_MNMM_KEY_ALLOCATE_CFM:
                // Store the UAK
                if ( bDataPtr->bEnrollIndex < ( PROJCFG_FP_MM_INSTANCES - 1))
                    EepromWrite( ( uint16)( EEPROM_UAK_1 + UAK_LEN * bDataPtr->bEnrollIndex), UAK_LEN, ( ( KeyAllocateCfmType *)MailPtr)->bUAK);
                else
                    memcpy( extAuthSets[bDataPtr->bEnrollIndex].account.uak, ( ( KeyAllocateCfmType *)MailPtr)->bUAK, UAK_LEN);

                Enroll();

                FpMmReleaseLinkReq(PARTIAL_RELEASE, __LINE__);     // Partial release.
                break;
         }
         break;


      // -----------------------------------------------------------------------
      //   Procedure: Key allocation, see 8.32 in EN 300 444
      // -----------------------------------------------------------------------

      case st_KEY_ALLOC__WAITING_ON_AUTH_PP_REPLY:
         switch(((FpLceNwlDataType*) MailPtr)->PrimitiveIdentifier)
         {
            case AUTH_COMPLETION_IND:
               // Store the RES field.
               memcpy(bDataPtr->Res,((recAuthCompletionIndType*) MailPtr)->ResX, IE_RES_LEN);
               SendKeyAllocate();   //((recAuthCompletionIndType*) MailPtr)->bRand);

               StartMmTimer(MM_KEY_1_TIMER_VALUE);
               FpMmDataPtr->State = st_KEY_ALLOC__WAITING_ON_PP_REPLY;
               break;
         }
         break;


      case st_KEY_ALLOC__WAITING_ON_PP_REPLY:
         switch(((FpLceNwlDataType*) MailPtr)->PrimitiveIdentifier)
         {
            case TIMEOUT:
               SendMailP1(FP_MM_TASK, FP_MNMM_KEY_ALLOCATE_REJ, (uint8) (((bTi^0x01)<<4) | bMmei));
               FpMmReleaseLinkReq(FULL_RELEASE, __LINE__);
               break;

            case FP_MM_DATA_IND:
               switch(((FpLceNwlDataType*) MailPtr)->bMessageType)
               {
                  case MM_AUTHENTICATION_REQ:
                     {
                        uint8 *bAuthInfoPtr;
                        uint8 *bRandInfoPtr;
                        uint8 *bResInfoPtr;

                        // Stop Timer MM_Key_1
                        StopTimer((TimerIdentifier) (FP_MM_TIMER_0_0 + bMmei + bTi*PROJCFG_FP_MM_INSTANCES));

                        // Setup pointers to the informations elements.
                        bAuthInfoPtr = MmGetInfoEle(IE_AUTH);
                        bRandInfoPtr = MmGetInfoEle(IE_RAND);
                        bResInfoPtr  = MmGetInfoEle(IE_RES);

                        if((bAuthInfoPtr == NULL) || (bRandInfoPtr == NULL) || (bResInfoPtr == NULL))
                        {
                           // Information element missing, terminate Key Allocation.
                           MmSendRejectMessage(MM_AUTHENTICATION_REJ, REJ_IE_ERROR);

                           label_ReleaseKeyAllocation:
                           FpMmReleaseLinkReq(FULL_RELEASE, __LINE__);

                           SendMailP1(FP_MM_TASK, FP_MNMM_KEY_ALLOCATE_REJ, (uint8) (((bTi^0x01)<<4) | bMmei));
                        }
                        else if(((IeAuthType*) bAuthInfoPtr)->bAuthAlgId != DECT_STANDARD_AUTHENTICATION_ALGORITHM_1)
                        {
                           // Check Auth algo
                           MmSendRejectMessage(MM_AUTHENTICATION_REJ, REJ_AUTH_ALGORITHM_NOT_SUPPORTED);
                           goto label_ReleaseKeyAllocation;
                        }
                        else if(((IeAuthType*) bAuthInfoPtr)->bAuthKeyType_No != (AC_TYPE | IPUI_PARK_RELATED))
                        {
                           // Check Key Type and number
                           MmSendRejectMessage(MM_AUTHENTICATION_REJ, REJ_AUTH_KEY_NOT_SUPPORTED);
                           goto label_ReleaseKeyAllocation;
                        }
                        else if(memcmp(bDataPtr->Res, ((IeResType*) bResInfoPtr)->bResField, IE_RES_LEN))
                        {
                           // Check Res1, not equal.
                           MmSendRejectMessage(MM_AUTHENTICATION_REJ, REJ_AUTH_FAILED);
                           goto label_ReleaseKeyAllocation;
                        }
                        else
                        {
                           StartAuth(bDataPtr->Rs, ((IeRandType*) bRandInfoPtr)->bRandField, FP_AC_Authtication);
                           FpMmDataPtr->State = st_KEY_ALLOC__WAITING_ON_AUTH_FP_REPLY;
                        }
                        break;
                  }
               }
               break;
         }
         break;


      case st_KEY_ALLOC__WAITING_ON_AUTH_FP_REPLY:
         switch(((FpLceNwlDataType*) MailPtr)->PrimitiveIdentifier)
         {
            case AUTH_COMPLETION_IND:
               SendAuthReply(((recAuthCompletionIndType*) MailPtr)->ResX, NULL);
               FpMmReleaseLinkReq(FULL_RELEASE, __LINE__);

               {
                  KeyAllocateCfmType* NewMailPtr;

                  NewMailPtr = (KeyAllocateCfmType*) AllocateMailPacket(FP_MM_TASK, sizeof(KeyAllocateCfmType));
                  NewMailPtr->PrimitiveIdentifier = FP_MNMM_KEY_ALLOCATE_CFM;
                  NewMailPtr->bInstance = (uint8) (((bTi^0x01)<<4) | bMmei);
                  memcpy(NewMailPtr->bUAK, ((recAuthCompletionIndType*)MailPtr)->KS, UAK_LEN);
                  DeliverMail((uint8*) NewMailPtr);
               }
               break;
         }
         break;


      // -----------------------------------------------------------------------
      //   Procedure: Authentication of FR, see 8.23 in EN 300 444
      // -----------------------------------------------------------------------

      case st_FP_AUTH__WAITING_ON_AUTH_FP_REPLY:
         switch(((FpLceNwlDataType*) MailPtr)->PrimitiveIdentifier)
         {
            case AUTH_COMPLETION_IND:
               SendAuthReply(((recAuthCompletionIndType*)MailPtr)->ResX, ((recAuthCompletionIndType*)MailPtr)->bRs);
               FpMmReleaseLinkReq(PARTIAL_RELEASE, __LINE__);
               break;
         }
         break;


      // -----------------------------------------------------------------------
      //   Procedure: Authentication of PP, see 8.24 in EN 300 444
      // -----------------------------------------------------------------------

      #ifdef MM_FP_AUTH_USER
      case st_PP_AUTH_USER__WAITING_ON_AUTH_PP_REPLY:
         switch(((FpLceNwlDataType*) MailPtr)->PrimitiveIdentifier)
         {
            case AUTH_COMPLETION_IND:
               MmSendUserAuthenticationRequest();

               StartMmTimer(MM_AUTH_2_TIMER_VALUE);    // Longer timer for user authentication.
               FpMmDataPtr->State = st_PP_AUTH_UAK__WAITING_ON_PP_REPLY;
               break;
         }
         break;
      #endif

      #ifdef MM_FP_AUTH_AC
      case st_PP_AUTH_AC__WAITING_ON_AUTH_PP_REPLY:
         switch(((FpLceNwlDataType*) MailPtr)->PrimitiveIdentifier)
         {
            case AUTH_COMPLETION_IND:
               MmSendAcAuthenticationRequest();

               StartMmTimer(MM_AUTH_1_TIMER_VALUE);
               FpMmDataPtr->State = st_PP_AUTH_UAK__WAITING_ON_PP_REPLY;
               break;
         }
         break;
      #endif

      case st_PP_AUTH_UAK__WAITING_ON_AUTH_PP_REPLY:
         switch(((FpLceNwlDataType*) MailPtr)->PrimitiveIdentifier)
         {
            case AUTH_COMPLETION_IND:
#ifdef MM_FP_AUTH_AC
               MmSendAcAuthenticationRequest ();
#else
               MmSendAukAuthenticationRequest();
#endif

               // Save the encryption key.
               memcpy(bDataPtr->Dck, ((recAuthCompletionIndType*)MailPtr)->Dck, 8);

               // Send the cipher key to the MAC
/*               {
                  recDataType *NewMailPtr;

                  NewMailPtr = (recDataType*) AllocateMailPacket(FP_CCF_TASK, sizeof(PrimitiveType) + 9);
                  NewMailPtr->PrimitiveIdentifier = FP_MAC_ENC_KEY_REQ;
                  NewMailPtr->bData[0] = bMmei;
                  memcpy(&NewMailPtr->bData[1], ((recAuthCompletionIndType*)MailPtr)->Dck, 8);
                  DeliverMail((uint8*) NewMailPtr);
               } */

               StartMmTimer(MM_AUTH_1_TIMER_VALUE);
               FpMmDataPtr->State = st_PP_AUTH_UAK__WAITING_ON_PP_REPLY;
               break;
         }
         break;

      case st_PP_AUTH_UAK__WAITING_ON_PP_REPLY:
         switch(((FpLceNwlDataType*) MailPtr)->PrimitiveIdentifier)
         {
            case TIMEOUT:
               label_PpAuthFailed:

               SendMailP1(bDataPtr->bReceiveTask, FP_MNMM_PP_AUTHENTICATE_REJ, (uint8) (((bTi^0x01)<<4) | bMmei));
               /*--- DEB_INFO ("[%u](%u)st_PP_AUTH_UAK__WAITING_ON_PP_REPLY, vor FpMmReleaseLinkReq", ---*/
                   /*--- bMmei, bTi); ---*/ /* testing!!! */
               FpMmReleaseLinkReq(FULL_RELEASE, __LINE__);
               break;

            case FP_MM_DATA_IND:
               switch(((FpLceNwlDataType*) MailPtr)->bMessageType)
               {
                  case MM_AUTHENTICATION_REP:
                     {
                        uint8 *bResInfoPtr;

                        bResInfoPtr = MmGetInfoEle(IE_RES);
                        if(bResInfoPtr == NULL)
                        {
                           // Information element missing.
                           goto label_PpAuthFailed;
                        }
                        else if (memcmp(bDataPtr->Res, ((IeResType*) bResInfoPtr)->bResField, IE_RES_LEN ))
                        {
                           // PP Authentication failed
                           goto label_PpAuthFailed;
                        }
                        else
                        {
                           if(bDataPtr->bReceiveTask == FP_CC_TASK)
                           {
                              // Send the cipher key to the MAC
                              recDataType *NewMailPtr;

                              NewMailPtr = (recDataType*) AllocateMailPacket(FP_CCF_TASK, sizeof(PrimitiveType) + 9);
                              NewMailPtr->PrimitiveIdentifier = FP_MAC_ENC_KEY_REQ;
                              NewMailPtr->bData[0] = bMmei;
                              memcpy(&NewMailPtr->bData[1], bDataPtr->Dck, 8);
                              DeliverMail((uint8*) NewMailPtr);
                           }

                           // PP Authentication success.
#if defined (MM_FP_AUTH_AC)
                           SendAccessRightsAccept_or_TerminateRequest( MM_ACCESS_RIGHTS_ACC, bDataPtr->bEnrollIndex + 1);
                           FpMmDataPtr->State = st_LOC_REG__WAITING_ON_IDENTITY_REPLY;
                           {
                             /* testing!!! Siemens */
                             FpLceNwlDataType* NewMailPtr;
                             uint8 bLength;

                             bLength = 7;
                             NewMailPtr = (FpLceNwlDataType*) AllocateMailPacket(FP_DLC_LCE_TASK, 
                               (uint16) (sizeof(FpLceNwlDataType) - 1 + bLength));
                             NewMailPtr->PrimitiveIdentifier = FP_CC_DATA_REQ;
                             NewMailPtr->bInstance = bMmei;
                             NewMailPtr->bLength = (uint8) (2 + bLength);
                             NewMailPtr->bTI_PD = (uint8) (PROT_DIS_CC | (0x06<<4));
                             NewMailPtr->bMessageType = CC_INFO;
                             {
                               IeEscapeToProprietaryType *TmpPtr = (IeEscapeToProprietaryType *) NewMailPtr->InformationElements;
                               TmpPtr->bMessageType        = IE_ESC_TO_PROP;
                               TmpPtr->bInfoLength         = 5;
                               TmpPtr->bIeDiscType         = DISC_EMC;
                               TmpPtr->bIeDiscHighByte     = ( uint8)( DECT_EMC_SIEMENS >> 8);
                               TmpPtr->bIeDiscLowByte      = ( uint8)( DECT_EMC_SIEMENS & 0x00ff);
                               TmpPtr->bData[0] = 0x13;
                               TmpPtr->bData[1] = 0x00;
                             }
                             DeliverMail((uint8*) NewMailPtr);
                           }
#else
                           SendMailP1(bDataPtr->bReceiveTask, FP_MNMM_PP_AUTHENTICATE_ACC, (uint8) (((bTi^0x01)<<4) | bMmei));
                           FpMmReleaseLinkReq(PARTIAL_RELEASE, __LINE__);
#endif
                        }
                     }
                     break;

                  case MM_AUTHENTICATION_REJ:
                     goto label_PpAuthFailed;
               }
               break;
         }
         break;

      default:
         break;
   }
}

uint8 MM_GetFreeExtAuthSet( void)
{
    uint8 indexExtAuthSet1;
    
#ifdef DEBUG_REPEATER_CRYPT
    DEB_ERR( "get free set\n");
#endif

    for ( indexExtAuthSet1 = ( PROJCFG_FP_MM_INSTANCES - 1); indexExtAuthSet1; indexExtAuthSet1--)
    {
        uint8 tempIpui[5];

#ifndef REPEATER_USE_STANDARD_PP_ACCOUNTS
        EepromRead( ( uint16)( EEPROM_REPEATED_IPUI_1 + ( 5 * ( indexExtAuthSet1 - 1))), 5, tempIpui);
#endif
#ifdef REPEATER_USE_STANDARD_PP_ACCOUNTS
        EepromRead( ( uint16)( EEPROM_IPUI_1 + ( 5 * ( indexExtAuthSet1 - 1))), 5, tempIpui);
#endif

#ifdef DEBUG_REPEATER_CRYPT
        DEB_ERR( "[%d] EEPROM ipui %*B, lsig1 %*B, lsig2 %*B\n", ( indexExtAuthSet1 - 1), 5, tempIpui, 3, extAuthSets[indexExtAuthSet1 - 1].account.lsig1, 3, extAuthSets[indexExtAuthSet1 - 1].account.lsig2);
#endif
        
        if ( !memcmp( extAuthSets[indexExtAuthSet1 - 1].account.ipui, "\x00\x00\x00\x00\x00", 5)
          && ( !memcmp( tempIpui, "\x00\x00\x00\x00\x00", 5) 
            || !memcmp( tempIpui, "\xFF\xFF\xFF\xFF\xFF", 5))
          && !memcmp( extAuthSets[indexExtAuthSet1 - 1].account.lsig1, "\x00\x00\x00", 3))
        {
#ifdef DEBUG_REPEATER_CRYPT
            DEB_ERR( "free set %d\n", ( indexExtAuthSet1 - 1));
#endif
            return ( indexExtAuthSet1 - 1);
        }
    }
    return 0xFF;
}

uint8 MM_GetExtAuthSet( uint8 *lsig)
{
    uint8 indexExtAuthSet;

#ifdef DEBUG_REPEATER_CRYPT
    DEB_ERR( "search lsig %*B\n", 3, lsig);
    for ( indexExtAuthSet = 0; indexExtAuthSet < ( PROJCFG_FP_MM_INSTANCES - 1); indexExtAuthSet++)
        if ( memcmp( extAuthSets[indexExtAuthSet].account.ipui, "\x00\x00\x00\x00\x00", 5))
            DEB_ERR( "[%d] ipui/lsig %*B, %*B, %*B\n", 
                     indexExtAuthSet, 
                     5, extAuthSets[indexExtAuthSet].account.ipui, 
                     3, extAuthSets[indexExtAuthSet].account.lsig1, 
                     3, extAuthSets[indexExtAuthSet].account.lsig2);
#endif

    for ( indexExtAuthSet = 0; indexExtAuthSet < ( PROJCFG_FP_MM_INSTANCES - 1); indexExtAuthSet++)
        if ( !memcmp( lsig, extAuthSets[indexExtAuthSet].account.lsig1, 3)
          || !memcmp( lsig, extAuthSets[indexExtAuthSet].account.lsig2, 3))
        {
            // DEB_ERR( "get set %d\n", indexExtAuthSet);
            return indexExtAuthSet;
        }

    return 0xFF;
}

uint8 MM_AssociateExtAuthSet( uint8 *ipui, uint8 *lsig)
{
    uint8 indexExtAuthSet;

#ifdef DEBUG_REPEATER_CRYPT
    DEB_ERR( "search ipui %*B, %*B\n", 5, ipui, 3, lsig);
    for ( indexExtAuthSet = 0; indexExtAuthSet < ( PROJCFG_FP_MM_INSTANCES - 1); indexExtAuthSet++)
        if ( memcmp( extAuthSets[indexExtAuthSet].account.ipui, "\x00\x00\x00\x00\x00", 5)
          || memcmp( extAuthSets[indexExtAuthSet].account.lsig1, "\x00\x00\x00", 3)
          || memcmp( extAuthSets[indexExtAuthSet].account.lsig2, "\x00\x00\x00", 3))
            DEB_ERR( "[%d] ipui/lsig %*B, %*B, %*B\n", 
                     indexExtAuthSet, 
                     5, extAuthSets[indexExtAuthSet].account.ipui, 
                     3, extAuthSets[indexExtAuthSet].account.lsig1, 
                     3, extAuthSets[indexExtAuthSet].account.lsig2);
#endif

    // search for known ipui set
    for ( indexExtAuthSet = 0; indexExtAuthSet < ( PROJCFG_FP_MM_INSTANCES - 1); indexExtAuthSet++)
    {
        uint8 tempIpui[5];

#ifndef REPEATER_USE_STANDARD_PP_ACCOUNTS
        EepromRead( ( uint16)( EEPROM_REPEATED_IPUI_1 + ( 5 * indexExtAuthSet)), 5, tempIpui);
#endif
#ifdef REPEATER_USE_STANDARD_PP_ACCOUNTS
        EepromRead( ( uint16)( EEPROM_IPUI_1 + ( 5 * indexExtAuthSet)), 5, tempIpui);
#endif

#ifdef DEBUG_REPEATER_CRYPT
        DEB_ERR( "[%d] EEPROM ipui %*B, lsig1 %*B, lsig2 %*B\n", indexExtAuthSet, 5, tempIpui, 3, extAuthSets[indexExtAuthSet].account.lsig1, 3, extAuthSets[indexExtAuthSet].account.lsig2);
#endif
        
        if ( !memcmp( ipui, extAuthSets[indexExtAuthSet].account.ipui, 5)
          || !memcmp( ipui, tempIpui, 5))
        {
#ifdef DEBUG_REPEATER_CRYPT
            DEB_ERR( "assign set %d\n", indexExtAuthSet);
#endif
            break;
        }     
    }

    // get pre assigned lsig set
    if ( indexExtAuthSet >= ( PROJCFG_FP_MM_INSTANCES - 1))
        indexExtAuthSet = MM_GetExtAuthSet( lsig);
    
    // search for free set
    if ( indexExtAuthSet == 0xFF)
        indexExtAuthSet = MM_GetFreeExtAuthSet();
    
    // assign set
    if ( indexExtAuthSet != 0xFF)
    {
#ifdef DEBUG_REPEATER_CRYPT
        DEB_ERR( "set set %d\n", indexExtAuthSet);
#endif
        
        memcpy( extAuthSets[indexExtAuthSet].account.ipui, ipui, 5);
        memcpy( extAuthSets[indexExtAuthSet].account.lsig1, lsig, 3);
        memset( extAuthSets[indexExtAuthSet].account.lsig2, 0, 3);
        return indexExtAuthSet;
    }
    return 0xFF;
}

void MM_ElimintateDuplicExtAuthSets( uint8 indexExtAuthSet)
{
    uint8 indexExtAuthSetDuplic;

    for ( indexExtAuthSetDuplic = 0; indexExtAuthSetDuplic < ( PROJCFG_FP_MM_INSTANCES - 1); indexExtAuthSetDuplic++)
        if ( ( indexExtAuthSetDuplic != indexExtAuthSet)
          && ( ( memcmp( extAuthSets[indexExtAuthSetDuplic].account.lsig1, "\x00\x00\x00", 3)
              && ( !memcmp( extAuthSets[indexExtAuthSetDuplic].account.lsig1, extAuthSets[indexExtAuthSet].account.lsig1, 3)
                || !memcmp( extAuthSets[indexExtAuthSetDuplic].account.lsig1, extAuthSets[indexExtAuthSet].account.lsig2, 3)))
            || ( memcmp( extAuthSets[indexExtAuthSetDuplic].account.lsig2, "\x00\x00\x00", 3)
              && ( !memcmp( extAuthSets[indexExtAuthSetDuplic].account.lsig2, extAuthSets[indexExtAuthSet].account.lsig1, 3)
                || !memcmp( extAuthSets[indexExtAuthSetDuplic].account.lsig2, extAuthSets[indexExtAuthSet].account.lsig2, 3)))))
        {
            uint8 uak[UAK_LEN];

#ifdef DEBUG_REPEATER_CRYPT
            DEB_ERR( "eliminate duplic %d, keep %d\n", indexExtAuthSetDuplic, indexExtAuthSet);
#endif
            
#ifndef REPEATER_USE_STANDARD_PP_ACCOUNTS
            EepromRead( ( uint16)( EEPROM_REPEATED_UAK_1 + ( UAK_LEN * indexExtAuthSetDuplic)), UAK_LEN, uak);
#endif
#ifdef REPEATER_USE_STANDARD_PP_ACCOUNTS
            EepromRead( ( uint16)( EEPROM_UAK_1 + ( UAK_LEN * indexExtAuthSetDuplic)), UAK_LEN, uak);
#endif
                   
#ifdef DEBUG_REPEATER_CRYPT
            DEB_ERR( "copy UAK %*B\n", 16, uak);
#endif
                    
#ifndef REPEATER_USE_STANDARD_PP_ACCOUNTS
            EepromWrite( ( uint16)( EEPROM_REPEATED_UAK_1 + ( UAK_LEN * indexExtAuthSet)), UAK_LEN, uak);
#endif
#ifdef REPEATER_USE_STANDARD_PP_ACCOUNTS
            EepromWrite( ( uint16)( EEPROM_UAK_1 + ( UAK_LEN * indexExtAuthSet)), UAK_LEN, uak);
#endif
            
            memset( &extAuthSets[indexExtAuthSetDuplic], 0, sizeof( struct ExtAuthControlSet));
#ifndef REPEATER_USE_STANDARD_PP_ACCOUNTS
            EepromWrite( ( uint16)( EEPROM_REPEATED_IPUI_1 + ( 5 * indexExtAuthSetDuplic)), 5, "\x00\x00\x00\x00\x00");
#endif
#ifdef REPEATER_USE_STANDARD_PP_ACCOUNTS
            EepromWrite( ( uint16)( EEPROM_IPUI_1 + ( 5 * indexExtAuthSetDuplic)), 5, "\xFF\xFF\xFF\xFF\xFF");
#endif
        }
}

void MM_ReceiveFrameBypassed( uint8 *receiveBuffer, uint8 receiveBufferLength, FpMacCoDataIndType_Extension *dataIndExt)
{
    uint8  indexExtAuthSet     = 0xFF;
    uint8  *ieAuthContentPtr   = 0;
    uint16 ieAuthContentLength = 0;
    uint8  *ieRandContentPtr   = 0;
    uint16 ieRandContentLength = 0;
    uint8  *ieRsContentPtr     = 0;
    uint16 ieRsContentLength   = 0;
    uint8  *ieResContentPtr    = 0;
    uint16 ieResContentLength  = 0;
    uint8  *backupFpMmDataPtr  = ( uint8 *)FpMmDataPtr;

    switch ( receiveBuffer[4])
    {
        case MM_ACCESS_RIGHTS_REQ :
        case MM_LOC_REQ :
        case CC_SETUP : 
            {
                uint8  *iePortIdContentPtr   = 0;
                uint16 iePortIdContentLength = 0;
     
#ifdef DEBUG_REPEATER_CRYPT
                DEB_ERR( "[%d, %*B] rec ACCESS_RIGHTS_REQ/LOC_REQ/SETUP %*B\n", dataIndExt->partToActAs, 3, dataIndExt->lsig, receiveBufferLength, receiveBuffer);
#endif

                IE_GetInfoElementByElementType( IE_PORT_ID, &receiveBuffer[5], receiveBufferLength - 5, 0, 0, &iePortIdContentPtr, &iePortIdContentLength, 0);
                
#ifdef DEBUG_REPEATER_CRYPT
                DEB_ERR( "[%d, %*B] - IE PORT_ID %*B\n", dataIndExt->partToActAs, 3, dataIndExt->lsig, iePortIdContentLength, iePortIdContentPtr);
#endif

                if ( iePortIdContentPtr
                  && ( iePortIdContentLength >= 7)
                  && ( iePortIdContentPtr[0] == PORT_ID_IPUI)
                  && ( ( iePortIdContentPtr[1] & 0x7F) >= 40))
                    indexExtAuthSet = MM_AssociateExtAuthSet( &iePortIdContentPtr[iePortIdContentLength-5], dataIndExt->lsig);
            }
            break;

        default :
#ifdef DEBUG_REPEATER_CRYPT
            DEB_ERR( "[%d, %*B] rec MM frame %*B\n", dataIndExt->partToActAs, 3, dataIndExt->lsig, receiveBufferLength, receiveBuffer);
#endif
            
            indexExtAuthSet = MM_GetExtAuthSet( dataIndExt->lsig);
            break;
    }

#ifdef DEBUG_REPEATER_CRYPT
    DEB_ERR( "indexExtAuthSet: %d\n", indexExtAuthSet);
#endif

    if ( ( indexExtAuthSet != 0xFF) && ( indexExtAuthSet < PROJCFG_FP_MM_INSTANCES - 1))
    {
        IE_GetInfoElementByElementType( IE_AUTH, &receiveBuffer[5], receiveBufferLength - 5, 0, 0, &ieAuthContentPtr, &ieAuthContentLength, 0);
        IE_GetInfoElementByElementType( IE_RAND, &receiveBuffer[5], receiveBufferLength - 5, 0, 0, &ieRandContentPtr, &ieRandContentLength, 0);
        IE_GetInfoElementByElementType( IE_RS, &receiveBuffer[5], receiveBufferLength - 5, 0, 0, &ieRsContentPtr, &ieRsContentLength, 0);
        IE_GetInfoElementByElementType( IE_RES, &receiveBuffer[5], receiveBufferLength - 5, 0, 0, &ieResContentPtr, &ieResContentLength, 0);

#ifdef DEBUG_REPEATER_CRYPT
        DEB_ERR( "[%d, %*B] - IE AUTH %*B\n", dataIndExt->partToActAs, 3, dataIndExt->lsig, ieAuthContentLength, ieAuthContentPtr);
        DEB_ERR( "[%d, %*B] - IE RAND %*B\n", dataIndExt->partToActAs, 3, dataIndExt->lsig, ieRandContentLength, ieRandContentPtr);
        DEB_ERR( "[%d, %*B] - IE RS %*B\n", dataIndExt->partToActAs, 3, dataIndExt->lsig, ieRsContentLength, ieRsContentPtr);
        DEB_ERR( "[%d, %*B] - IE RES %*B\n", dataIndExt->partToActAs, 3, dataIndExt->lsig, ieResContentLength, ieResContentPtr);
#endif

        ASSIGN_FpMmDataPtr( ( uint8 *)&FpMmData[bMmei].Data[bTi]);
        if ( FpMmDataPtr->bDataPtr == NULL)
            AllocateMmInstanceData();

        switch ( receiveBuffer[4])
        {
            case MM_AUTHENTICATION_REQ :
#ifdef DEBUG_REPEATER_CRYPT
                DEB_ERR( "[%d, %d, %d, %*B] rec AUTH_REQ %*B\n", bMmei, bTi, dataIndExt->partToActAs, 3, dataIndExt->lsig, receiveBufferLength, receiveBuffer);
#endif

                FpMmDataPtr->bDataPtr->bEnrollIndex = indexExtAuthSet;
                    
                if ( ieRsContentPtr && ieRandContentPtr)
                {
                    extAuthSets[indexExtAuthSet].nextAction = EXT_AUTH_NEXT_ACTION_SEND_REPEATED_DCK_TO_STUB;
                    StartAuth( ieRsContentPtr, ieRandContentPtr, PP_UAK_Authtication);
                }

                if ( ieResContentPtr && ieRandContentPtr)
                {
                    extAuthSets[indexExtAuthSet].nextAction = EXT_AUTH_NEXT_ACTION_STORE_REPEATED_KS;
                    StartAuth( extAuthSets[indexExtAuthSet].ieRsContent, ieRandContentPtr, FP_AC_Authtication);
                }
                break;

            case MM_AUTHENTICATION_REP :
#ifdef DEBUG_REPEATER_CRYPT
                DEB_ERR( "[%d, %*B] rec AUTH_REP %*B\n", dataIndExt->partToActAs, 3, dataIndExt->lsig, receiveBufferLength, receiveBuffer);
#endif
                break;

            case MM_KEY_ALLOCATE :
#ifdef DEBUG_REPEATER_CRYPT
                DEB_ERR( "[%d, %d, %d, %*B] rec KEY_ALLOC %*B\n", bMmei, bTi, dataIndExt->partToActAs, 3, dataIndExt->lsig, receiveBufferLength, receiveBuffer);
#endif
                      
                if ( ieRsContentPtr && ieRandContentPtr)
                    memcpy( extAuthSets[indexExtAuthSet].ieRsContent, ieRsContentPtr, IE_RS_LEN);
                break;
                      
            case MM_ACCESS_RIGHTS_ACC :
            case MM_LOC_ACC :
                {
                    uint8  *iePortIdContentPtr   = 0;
                    uint16 iePortIdContentLength = 0;
         
#ifdef DEBUG_REPEATER_CRYPT
                    DEB_ERR( "[%d, %*B] rec LOC_CFM %*B\n", dataIndExt->partToActAs, 3, dataIndExt->lsig, receiveBufferLength, receiveBuffer);
#endif

                    IE_GetInfoElementByElementType( IE_PORT_ID, &receiveBuffer[5], receiveBufferLength - 5, 0, 0, &iePortIdContentPtr, &iePortIdContentLength, 0);
                    
#ifdef DEBUG_REPEATER_CRYPT
                    DEB_ERR( "[%d, %*B] - IE PORT_ID %*B\n", dataIndExt->partToActAs, 3, dataIndExt->lsig, iePortIdContentLength, iePortIdContentPtr);
#endif

                    if ( iePortIdContentPtr
                      && ( iePortIdContentLength >= 5)
                      && ( iePortIdContentPtr[0] == PORT_ID_TPUI)
                      && ( ( iePortIdContentPtr[1] & 0x7F) >= 20))
                        memcpy( extAuthSets[indexExtAuthSet].account.lsig2, &iePortIdContentPtr[iePortIdContentLength-3], 3);
                }
                break;
        }

        MM_ElimintateDuplicExtAuthSets( indexExtAuthSet);

        // restore ptr pre shadow processing
        ASSIGN_FpMmDataPtr( backupFpMmDataPtr);
    }
}

