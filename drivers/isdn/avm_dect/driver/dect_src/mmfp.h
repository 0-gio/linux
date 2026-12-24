/****************************************************************************
*  Program/file: MMFP.H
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

$Author:   MLA  $
$Date:   08 Nov 2004 15:30:02  $
$Revision:   1.18  $
$Modtime:   08 Aug 2003 15:47:20  $
*/


#ifndef __MMFP_H
#define __MMFP_H

#define MM_KEY_1_TIMER_VALUE      10*T1_SEC
#define MM_ACCESS_2_TIMER_VALUE   10*T1_SEC
#define MM_AUTH_1_TIMER_VALUE     10*T1_SEC
#define MM_AUTH_2_TIMER_VALUE     100*T1_SEC
#define MM_CIPHER_1_TIMER_VALUE   10*T1_SEC
#define MM_IDENT_1_TIMER_VALUE    10*T1_SEC
#define MM_IDENT_2_TIMER_VALUE    10*T1_SEC


typedef enum
{
   st_IDLE,
   st_ACCESS_RIGHTS_REQUEST,

   st_ACCESS_RIGHTS_TERMINATE_REQUEST,

   st_ACCESS_RIGHTS_TERMINATE__WAITING_ON_PP_AUTH,

   st_LOC_REG__WAITING_ON_PP_AUTH,
   st_LOC_REG__WAITING_ON_IDENTITY_REPLY,

   // Key allocation
   st_KEY_ALLOC__WAITING_ON_AUTH_PP_REPLY,
   st_KEY_ALLOC__WAITING_ON_PP_REPLY,
   st_KEY_ALLOC__WAITING_ON_AUTH_FP_REPLY,

   st_PP_AUTH_UAK__WAITING_ON_AUTH_PP_REPLY,
   st_PP_AUTH_UAK__WAITING_ON_PP_REPLY,

   st_FP_AUTH__WAITING_ON_AUTH_FP_REPLY,

   st_PP_AUTH_USER__WAITING_ON_AUTH_PP_REPLY,
   st_PP_AUTH_AC__WAITING_ON_AUTH_PP_REPLY,

   // identity
   st_IDENTITY_PENDING
} MmStateType;

typedef struct
{
   uint8 Res[8];
   uint8 Rs[8];
   uint8 Dck[8];
   uint8 bIpuiArr[5];
   uint8 bEnrollIndex;
   uint8 bReceiveTask;
   uint8 XDATA *bIwuPtr;
#if defined(CATIQ)
   IeCodecListType CodecList;            /* CodecList as negotiated per HS */ 
   uint8 codecs[MAX_CODECS_IN_LIST][3];  /* space to hold the list */ 
#endif
} ___linux_packed___ MmTempDataType;

#if defined(CATIQ)
#define MM_MAXLEN_CODEC_LIST ( sizeof( IeCodecListType ) + MAX_CODECS_IN_LIST * 3 )
#endif
typedef struct
{
   MmStateType          State;
   MmTempDataType XDATA *bDataPtr;
} ___linux_packed___ FpMmInstanceType;

typedef struct
{
   FpMmInstanceType Data[2];
} ___linux_packed___ FpMmDataType;

extern FpMmDataType XDATA FpMmData[PROJCFG_FP_MM_INSTANCES];
//extern FpMmDataType XDATA * XDATA FpMmDataPtr;


#define FULL_RELEASE     0
#define PARTIAL_RELEASE  1


extern void mmfp_WriteEnrollParameters(uint8 bEnrollIndex, uint8 *bRfpiPtr, uint8 *bIpeiPtr, uint8 *bUakPtr);

uint8 mmfp_GetCurrentCodecListCapabilities( uint8 handsetNo);

#ifdef PROTOCOL_AVM_EXT
void mmfp_SendHandsetUnlockedInd( uint8 HandsetNo);
void mmfp_SendAllLockedHandsets( void);
void mmfp_ClearAllLockedHandsets( void);
void mmfp_LockRepeater( uint8 repeaterNumber, uint8 *repeaterId, uint32 repeaterVersion, uint8 repeaterFlags);
void mmfp_UnlockRepeater( uint8 repeaterNumber);
void mmfp_SendAllLockedRepeater( void);
void mmfp_LockRepeatedFixedPart( uint8 *rfpi, uint8 forceIndication);
void mmfp_UnlockRepeatedFixedPart( uint8 *rfpi);
void mmfp_UnlockUle (uint16 UleNumber);
void mmfp_SendAllLockedUles (void);
#endif

#ifdef PROTOCOL_TIMED_ENROLLMENT
   extern void mmfp_StartEnrollTimer(void);
   extern void mmfp_StopEnrollTimer(void);
   extern void mmfp_TimedEnrollment10ms(void);
#endif

#endif

void MM_ReceiveFrameBypassed( uint8 *receiveBuffer, uint8 receiveBufferLength, FpMacCoDataIndType_Extension *dataIndExt);

