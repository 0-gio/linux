/****************************************************************************
*  Program/file: IAUTH.H
*
*  Copyright (C) by RTX TELECOM A/S, Denmark.
*  These computer program listings and specifications, are the property of
*  RTX TELECOM A/S, Denmark and shall not be reproduced or copied or used in
*  whole or in part without written permission from RTX TELECOM A/S, Denmark.
*
*  Programmer: KM
*
*  MODULE:
*  CONTROLLING DOCUMENT: ETS 300 175-3, ETS 300 175-4, ETS 300 175-5, ETS 300 444
*  SYSTEM DEPENDENCIES:
*
*
*  DESCRIPTION: Type definition of switch fp types
*
*
*
*
*
****************************************************************************/

/****************************************************************************
*                                  PVCS info
*****************************************************************************

$Author:   LHJ  $
$Date:   Aug 03 2000 11:31:46  $
$Revision:   1.0  $
$Modtime:   Jul 31 2000 16:07:12  $

*/

#ifndef __I_AUTH_H
#define __I_AUTH_H

/****************************************************************************
*                               Include files
****************************************************************************/
#include "driver/dect_src/iinfoele.h"
/****************************************************************************
*                              Macro definitions
****************************************************************************/

/****************************************************************************
*                     Enumerations/Type definitions/Structs
****************************************************************************/
#define F_KEY_LEN   8  // F function Key length = 64 bit = 8 bytes
#define F_INPUT_LEN 8  // F function Input length = 64 bit = 8 bytes

/********** Auth structures **********/
typedef struct
{
   uint8 bUak[UAK_LEN];
   uint8 bUpi[UPI_LEN];
   uint8 bUpiLength;
} ___linux_packed___ UpiType;

typedef struct
{
   uint8 bUak[UAK_LEN];
} ___linux_packed___ UakType;

typedef struct
{
   uint8 bAc[AC_LEN];
   uint8 bAcLength;
} ___linux_packed___ AcType;

typedef enum
{
   PP_UPI_Authtication,
   PP_UAK_Authtication,
   PP_AC_Authtication,
   FP_UPI_Authtication,
   FP_UAK_Authtication,
   FP_AC_Authtication,
   NO_Authtication
} ___linux_packed___ AuthTypeType;

typedef union
{
   AcType Ac;
   UakType Uak;
   UpiType Upi;
} ___linux_packed___ AuthUnionType;

/*typedef struct
{
   TaskIdentifier InitiatingTask;
   uint8 MMei;
   uint8 bConnNo;
   uint8 AuthId;
   AuthTypeType   AuthType;
   AuthUnionType  AuthUnion;
   uint8 bRs[IE_RS_LEN];
   uint8 bRand[IE_RAND_LEN];
//   uint8* pRsPtr;
//   uint8* pRandXPtr;
} ___linux_packed___ AuthDataType;
*/
typedef struct
{
   uint8 bInstance;
   TaskIdentifier InitiatingTask;
   AuthTypeType   AuthType;
   AuthUnionType  AuthUnion;
   uint8 bRs[IE_RS_LEN];
   uint8 bRand[IE_RAND_LEN];
} ___linux_packed___ AuthDataType;


typedef struct
{
   QueueStorage Header;
   AuthDataType Data;
} ___linux_packed___ AuthQueueDataType;

typedef struct
{
   PrimitiveType PrimitiveIdentifier;      // Primitive.
   AuthDataType  AuthData;
} ___linux_packed___ recAuthStartReqType;


/*typedef struct
{
   PrimitiveType  PrimitiveIdentifier;      // Primitive.
   TaskIdentifier InitiatingTask;
   uint8 MMei;
   uint8 bConnNo;
} ___linux_packed___ recAuthStopReqType; */

typedef struct
{
   PrimitiveType  PrimitiveIdentifier;      // Primitive.
   uint8 bInstance;
   TaskIdentifier InitiatingTask;
} ___linux_packed___ recAuthStopReqType;

/*typedef struct
{
   PrimitiveType  PrimitiveIdentifier;      // Primitive.
   uint8 MMei;
} ___linux_packed___ recAuthStopCfmType; */

/*typedef struct
{
   PrimitiveType  PrimitiveIdentifier;      // Primitive.
   uint8 MMei;
   uint8 bConnNo;
   uint8 AuthId;
   uint8 Dck[DCK_LEN];
   uint8 ResX[IE_RES_LEN];
   uint8 bRs[IE_RS_LEN];
   uint8 bRand[IE_RAND_LEN];
   uint8 KS[AK_LEN];
} ___linux_packed___ recAuthCompletionIndType; */
typedef struct
{
   PrimitiveType  PrimitiveIdentifier;      // Primitive.
//   uint8 MMei;
//   uint8 bConnNo;
//   uint8 AuthId;
   uint8 bInstance;
   uint8 Dck[DCK_LEN];
   uint8 ResX[IE_RES_LEN];
   uint8 bRs[IE_RS_LEN];
   uint8 bRand[IE_RAND_LEN];
   uint8 KS[AK_LEN];
} ___linux_packed___ recAuthCompletionIndType;

/****************************************************************************
*                           Global variables/const
****************************************************************************/

/****************************************************************************
*                             Function prototypes
****************************************************************************/

#endif
