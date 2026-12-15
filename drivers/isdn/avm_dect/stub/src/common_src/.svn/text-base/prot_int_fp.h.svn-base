/****************************************************************************
*  Program/file: PROT_INT_FP.H
*
*  Copyright (C) by RTX TELECOM A/S, Denmark.
*  These computer program listings and specifications, are the property of
*  RTX TELECOM A/S, Denmark and shall not be reproduced or copied or used in
*  whole or in part without written permission from RTX TELECOM A/S, Denmark.
*
*  Programmer: LHJ
*
*  MODULE: DECT generel
*  CONTROLLING DOCUMENT: ETS 300 175-3, ETS 300 175-4 and ETS 300 175-5
*  SYSTEM DEPENDENCIES:
*
*
*  DESCRIPTION: Definition of mails user internally in the FP minigap protocol.
*
*
*
*
*
****************************************************************************/

/****************************************************************************
*                                  PVCS info
*****************************************************************************

$Author:   lhj  $
$Date:   19 Sep 2005 16:22:18  $
$Revision:   1.10  $
$Modtime:   30 Aug 2005 19:25:26  $

*/

#ifndef __PROT_INT_FP_H
#define __PROT_INT_FP_H

#include <Iinfoele.h>


// Definitions of information elements.
/*
typedef struct
{
   uint8 bMessageType;
   uint8 bInfoLength;
   uint8 bType;
   uint8 bLength;
   uint8 bIpui[5];
} IePortableIdentityIpuiType;

typedef struct
{
   uint8 bMessageType;
   uint8 bInfoLength;
   uint8 bType;
   uint8 bLength;
   uint8 bTpui[3];
} IePortableIdentityTpuiType;


typedef struct
{
   uint8 bMessageType;
   uint8 bInfoLength;
   IdTypeType bIdType;
   uint8 bLength;
}  IeFixedIdHeaderType;


typedef struct
{
   uint8 bMessageType;
   uint8 bInfoLength;
   uint8 bType;
   uint8 bLength;
   uint8 bPark[5];
} IeFixedIdentityType;

*/
/*************************************/
typedef struct
{
   uint8 bInfo;
   uint8 bInfoLength;
   uint8 bToneDispCap;
   uint8 bEchoParm;
   uint8 bProfileInd;
   uint8 bControlCodes;
} minigap_IeTermCapType;

/***************************************/

typedef enum
{
   MAC_ERR_CHANGE_AUDIO_NOERR = 0,
   MAC_ERR_CHANGE_AUDIO_REJECT,
   MAC_ERR_CHANGE_AUDIO_SHORT_TMO,
   MAC_ERR_CHANGE_AUDIO_LONG_TMO,
} MacErr;


typedef enum
{
   PROT_DIS_LCE  = 0x00,
   PROT_DIS_CC   = 0x03,
   PROT_DIS_CISS = 0x04,
   PROT_DIS_MM   = 0x05,
   PROT_DIS_CLMS = 0x06,
   PROT_DIS_COMS = 0x07,

   PROT_DIS_PR   = 0x08 // LUCY proprietary prototol discriminator
} LceProtocolDiscType;

// ****************************** DECT messages *******************
typedef enum
{
    // CC messages
    CC_ALERTING                      = 0x01,
    CC_CALL_PROC                     = 0x02,
    CC_SETUP                         = 0x05,
    CC_CONNECT                       = 0x07,
    CC_SETUP_ACK                     = 0x0D,
    CC_CONNECT_ACK                   = 0x0F,
    CC_SERVICE_CHANGE                = 0x20,
    CC_SERVICE_ACCEPT                = 0x21,
    CC_SERVICE_REJECT                = 0x23,
    CC_RELEASE                       = 0x4D,
    CC_RELEASE_COM                   = 0x5A,
    CC_IWU_INFO                      = 0x60,
    CC_NOTIFY                        = 0x6E,
    CC_INFO                          = 0x7B,
    // SS messages
    // CISS
    CISS_RELEASE_COM                 = 0x5A,
    CISS_FACILITY                    = 0x62,
    CISS_REGISTER                    = 0x64,
    // CRSS
    CC_HOLD                          = 0x24,
    CC_HOLD_ACK                      = 0x28,
    CC_HOLD_REJ                      = 0x30,
    CC_RETRIEVE                      = 0x31,
    CC_RETRIEVE_ACK                  = 0x33,
    CC_RETRIEVE_REJ                  = 0x37,
    CC_FACILITY                      = 0x62,
    // COMS messages
    COMS_SETUP                       = 0x05,
    COMS_CONNECT                     = 0x07,
    COMS_NOTIFY                      = 0x08,
    COMS_RELEASE                     = 0x4D,
    COMS_RELEASE_COM                 = 0x5A,
    COMS_INFO                        = 0x7B,
    COMS_ACK                         = 0x78,
    // CLMS messages
    //CLMS_FIXED          B-FORMAT message
    CLMS_VARIABLE                    = 0x01,
    // PR messages
    PR_SETUP                         = 0x05,
    PR_CONNECT                       = 0x07,
    PR_RELEASE                       = 0x4D,
    PR_RELEASE_COM                   = 0x5A,
    PR_INFO                          = 0x7B,
    // MM messages
    MM_AUTHENTICATION_REQ            = 0x40,
    MM_AUTHENTICATION_REP            = 0x41,
    MM_KEY_ALLOCATE                  = 0x42,
    MM_AUTHENTICATION_REJ            = 0x43,
    MM_ACCESS_RIGHTS_REQ             = 0x44,
    MM_ACCESS_RIGHTS_ACC             = 0x45,
    MM_ACCESS_RIGHTS_REJ             = 0x47,
    MM_ACC_RIGHTS_TERMINATE_REQ      = 0X48,
    MM_ACC_RIGHTS_TERMINATE_ACC      = 0X49,
    MM_ACC_RIGHTS_TERMINATE_REJ      = 0X4B,
    MM_CIPHER_REQ                    = 0x4C,
    MM_CIPHER_SUG                    = 0x4E,
    MM_CIPHER_REJ                    = 0x4F,
    MM_INFO_REQ                      = 0x50,
    MM_INFO_ACC                      = 0x51,
    MM_INFO_SUG                      = 0x52,
    MM_INFO_REJ                      = 0x53,
    MM_LOC_REQ                       = 0x54,
    MM_LOC_ACC                       = 0x55,
    MM_DETACH_REQ                    = 0x56,
    MM_LOC_REJ                       = 0x57,
    MM_IDENTITY_REQ                  = 0x58,
    MM_IDENTITY_REP                  = 0x59,
    MM_TEMPORARY_IDENTITY_ASSIGN     = 0x5C,
    MM_TEMPORARY_IDENTITY_ASSIGN_ACK = 0x5D,
    MM_TEMPORARY_IDENTITY_ASSIGN_REJ = 0x5F,
    // LCE messages
    LCE_PAGE_RESPONSE                = 0x71,
    LCE_PAGE_REJECT                  = 0x72
    // LCE_REQUEST_PAGE           B-FORMAT message
} DectMessageType;














// MAC - DLC interface.
#ifdef _CDM_
typedef struct
{
   PrimitiveType PrimitiveIdentifier;
   uint8         bPmidArr[3];
   uint8         bType;
} FpMacConIndType;

typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bPmidArr[3];
   uint8          bData[5];
} FpMacCoDataReqType;

typedef struct
{
   PrimitiveType PrimitiveIdentifier;
   uint8         bPmidArr[3];
   uint8         bNumberOfSegments;
   uint8         bData[5];
} FpMacCoDataIndType;

typedef struct
{
   PrimitiveType PrimitiveIdentifier;
   uint8         bPmidArr[3];
   uint8         bLength;
   uint8         bData[1];
} FpLcDataIndType;

typedef struct
{
   PrimitiveType PrimitiveIdentifier;
   uint8         bPmidArr[3];
   uint8         bLength;
   uint8         bData[1];
} FpLcDataReqType;

typedef struct
{
   PrimitiveType PrimitiveIdentifier;
   uint8         bPmidArr[3];
   uint8         bLength;
   uint8         bData[1];
} FpDLcDataIndType;

typedef struct
{
   PrimitiveType PrimitiveIdentifier;
   uint8         bPmidArr[3];
   uint8         bLength;
   uint8         bData[1];
} FpDLcDataReqType;

typedef struct
{
   PrimitiveType PrimitiveIdentifier;
   uint8         bPmidArr[3];
//   uint8         bLength;
   uint8         bMode;
} FpDLcReleaseReqType;


#else
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bInstance;
   uint8          bData[5];
} FpMacCoDataReqType;

#define FP_MAC_TX_MULTIPLE_SEGMENT_MAX_DATA_LENGTH  40

typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bInstance;
   uint8          dataLength;
   uint8          dataBuffer[FP_MAC_TX_MULTIPLE_SEGMENT_MAX_DATA_LENGTH];
} FpMacTxMultipleSegmentDataReqType;

typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bInstance;
   uint8          bNumberOfSegments;
   uint8          bData[5];
} FpMacCoDataIndType;

typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bInstance;
   uint8          bNumberOfSegments;
   uint8          *bDataPtr;
} recFpMacCoDataCfReqType;

#endif

// Message type for the interface between LCE and NWK (CC and MM)
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   #ifdef _CDM_
   uint8          bPmidArr[3];
   #else
   uint8          bInstance;
   #endif
   uint8          bLength;
   uint8          bTI_PD;
   uint8          bMessageType;
   uint8          InformationElements[1];
} FpLceNwlDataType;

typedef struct
{
   PrimitiveType               PrimitiveIdentifier;
   #ifdef _CDM_
   uint8                       bPmidArr[3];
   #else
   uint8                       bInstance;
   #endif
   uint8                       bLength;
   uint8                       bTI_PD;
   uint8                       bMessageType;
   IePortableIdentityIpuiType  PortableIdentity;
   IeFixedIdentityType         FixedIdentity;
   #ifdef MM_FP_ZAP_SUPPORT
      IeZapType                   Zap;
   #endif
   #ifdef MM_FP_SERVICE_CLASS_SUPPORT
      IeSerClassType              ServiceClass;
   #endif
} FpAccessRightsAcceptType;

typedef struct
{
   PrimitiveType               PrimitiveIdentifier;
   #ifdef _CDM_
   uint8                       bPmidArr[3];
   #else
   uint8                       bInstance;
   #endif
   uint8                       bLength;
   uint8                       bTI_PD;
   uint8                       bMessageType;
   IeResType                   Res;
} FpAuthenticationReplyType;

typedef struct
{
   PrimitiveType               PrimitiveIdentifier;
   #ifdef _CDM_
   uint8                       bPmidArr[3];
   #else
   uint8                       bInstance;
   #endif
   uint8                       bLength;
   uint8                       bTI_PD;
   uint8                       bMessageType;
   IeAuthType                  Auth;
   IeRandType                  Rand;
   IeRsType                    Rs;
} FpAuthenticationRequestType;

typedef struct
{
   PrimitiveType               PrimitiveIdentifier;
   #ifdef _CDM_
   uint8                       bPmidArr[3];
   #else
   uint8                       bInstance;
   #endif
   uint8                       bLength;
   uint8                       bTI_PD;
   uint8                       bMessageType;
   IeCiphInfoType              Cipher;
} FpCipherRequestType;

typedef struct
{
   PrimitiveType               PrimitiveIdentifier;
   #ifdef _CDM_
   uint8                       bPmidArr[3];
   #else
   uint8                       bInstance;
   #endif
   uint8                       bLength;
   uint8                       bTI_PD;
   uint8                       bMessageType;
   IePortableIdentityTpuiType  PortableIdentity;
   IeLocAreaType               LocationArea;
} FpLocateAcceptType;


typedef struct
{
   PrimitiveType               PrimitiveIdentifier;
   #ifdef _CDM_
   uint8                       bPmidArr[3];
   #else
   uint8                       bInstance;
   #endif
   uint8                       bLength;
   uint8                       bTI_PD;
   uint8                       bMessageType;
   IeAllocType                 Alloc;
   IeRandType                  Rand;
   IeRsType                    Rs;
} FpKeyAllocateType;


typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   #ifdef _CDM_
   uint8          bPmidArr[3];
   uint8          bTI;
   #else
   uint8          bInstance;
   #endif
   uint8          bUAK[UAK_LEN];
} KeyAllocateCfmType;





// Mac types.
#ifdef _CDM_
typedef struct
{
   PrimitiveType PrimitiveIdentifier;
   uint8 bPmidArr[3];
   uint8 bSlot;
   uint8 bCarrier;
   uint8 bBearerType;
} recFpBearerIndType;

typedef struct
{
   PrimitiveType PrimitiveIdentifier;
   uint8 bPmidArr[3];
   uint8 bSlot;
   uint8 bCarrier;
} recFpBearerCfmType;

typedef struct
{
   PrimitiveType PrimitiveIdentifier;
   uint8 bPmidArr[3];
   uint8 bSlot;
   uint8 bCarrier;
   uint8 bReleaseReason;
} recFpBearerReleaseIndType;

typedef struct
{
   PrimitiveType PrimitiveIdentifier;
   uint8 bPmidArr[3];
   uint8 bSlot;
   uint8 bCarrier;
   uint8 bNr;
   uint8 bData[5];
} recFpCsDataSegmentIndType;

typedef struct
{
   PrimitiveType PrimitiveIdentifier;
   uint8 bPmidArr[3];
   uint8 bSlot;
   uint8 bCarrier;
   uint8 bQualitySum;
} recFpBearerQualityIndType;

typedef struct
{
   PrimitiveType PrimitiveIdentifier;
   uint8 bSlot;
   uint8 bKeyArr[8];
} recFpBearerEncKeyReqType;

typedef struct
{
   PrimitiveType  PrimitiveIdentifier;
   uint8          bPmidArr[3];
   uint8          bTI_PD;
   uint8          bNotification;
} FpLceNwlMmReleaseLinkReqType;
#else

typedef struct
{
   PrimitiveType PrimitiveIdentifier;
   uint8 bMcei;
   uint8 bSlot;
   uint8 bCarrier;
} recFpBearerIndType;

typedef struct
{
   PrimitiveType PrimitiveIdentifier;
   uint8 bMcei;
   uint8 bAudioType;
} recFpChangeAudioCfmType;

typedef struct
{
   PrimitiveType PrimitiveIdentifier;
   uint8 bMcei;
   uint8 bSlot;
   uint8 bCarrier;
   uint8 bReleaseReason;
} recFpBearerReleaseIndType;

typedef struct
{
   PrimitiveType PrimitiveIdentifier;
   uint8 bMcei;
   uint8 bSlot;
   uint8 bCarrier;
   uint8 bNr;
   uint8 bData[5];
} recFpCsDataSegmentIndType;

typedef struct
{
   PrimitiveType PrimitiveIdentifier;
   uint8 bMcei;
   uint8 bSlot;
   uint8 bCarrier;
   uint8 bNr;
   uint8 bData[5];
   uint8 directionSend;
   uint8 partToActAs;
   uint8 lsig[3];
   uint8 combinedMcei;
   uint8 extCrypt[0];
} recFpCsDataSegmentExtendedIndType;

typedef struct
{
   PrimitiveType PrimitiveIdentifier;
   uint8 bMcei;
   uint8 bSlot;
   uint8 bCarrier;
   uint8 bQualitySum;
} recFpBearerQualityIndType;
#endif


typedef struct
{
   PrimitiveType PrimitiveIdentifier;
   uint8 bSlot;
   uint8 bCarrier;
   uint8 bAdcValue;
   uint8 bAdcValueLimit;
} recFpBroadcastQualityIndType;


typedef struct
{
   PrimitiveType PrimitiveIdentifier;
   uint8 bSlot;
   uint8 bNr;
   uint8 bData[5];
} recFpCsDataSegmentReqType;

typedef struct
{
   PrimitiveType PrimitiveIdentifier;
   uint8 bMcei;
   uint8 bSlot;
   uint8 bCarrier;
   uint8 bNr;
   uint8 bNumberOfSegments;
   uint8 bData[1];
} recFpCfDataSegmentIndType;

typedef struct
{
   PrimitiveType       PrimitiveIdentifier;
   uint8               bSlot;
   uint8               bCarrier;
   uint8               bRssi;
   #ifdef USA_DECT
   uint8               bRssi1;
   uint8               bRssi2;
   #endif
} recFpRssiScanIndType;



#endif




