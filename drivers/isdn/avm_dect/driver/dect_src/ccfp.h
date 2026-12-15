/****************************************************************************
*  Program/file: CCFP.H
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
$Date:   02 Jul 2004 13:59:06  $
$Revision:   1.7  $
$Modtime:   02 Jul 2004 13:51:06  $
*/


#ifndef __CCFP_H
#define __CCFP_H


/* Public routines ***********************************************************/

extern void CallControlBs(uint8 *MailPtr);
uint8 FpCcMapLinkNoToLowerStack (uint8 bLinkNo);
uint8 FpCcMapLinkNoToUpperStack (uint8 bLinkNo);

/* Public variables **********************************************************/

#define CC01_TIMER_VALUE                200 * T100_MS  /* 20 sec overlap sending timer          */
#define CC02_TIMER_VALUE                360 * T100_MS  /* 36 sec release timer                  */
#define CC03_TIMER_VALUE                200 * T100_MS  /* 20 sec setup timer                    */
#define CC03_NO_EMISSION_TIMER_VALUE    200 * T100_MS  /* 20 sec from no emission setup timer   */
#define CC05_TIMER_VALUE                100 * T100_MS  /* 10 sec connect timer                  */
#define CC06_TIMER_VALUE                200 * T100_MS  /* 20 sec service change timer           */
#define CC07_TIMER_VALUE                150  * T100_MS  /* 15  sec crypt grant timer              */

#define CC_DELAYED_AUTH_TIMER_VALUE     20 * T100_MS   /* 2 sec delayed authenticate timer      */

typedef enum
{
   ST_NULL,
   ST_CALL_INITIATE_WAIT_FOR_AUTH,
   ST_CALL_INITIATED,
   ST_CALL_PRESENT,
   ST_RELEASE_PENDING,
   ST_OVERLAP_SENDING,
   ST_CALL_PROCEEDING,
   ST_CALL_DELIVERED,
   ST_CALL_RECEIVED,
   ST_ACTIVE
} CcStateType;

typedef enum
{
   CC_SUB_STATE_NULL,
   CC_SUB_STATE_SERVICE_CHANGE_SENDED,
   CC_SUB_STATE_SERVICE_CHANGE_RECEIVED
} CcSubStateType;

typedef enum
{
   NO_DATA_PRESENT,
   DATA_PRESENT
} DataPresentType;

typedef struct CcLinkType
{
    uint8 bCcState;
    uint8 bCcSubState;
    uint8 bCcTransId;
#ifdef PROTOCOL_DOUBLE_SLOT
    uint8 LoopbackConnection;
#endif
#ifdef PROTOCOL_NO_LOCATION_ON_SERVICE
    uint8 fNoAuthOnService;
#endif
    uint8 delayAuthOnService;
    uint8 DelayedIELength;
    uint8 *DelayedIEData;
} ___linux_packed___ CcLinkType;

extern CcLinkType XDATA CcLink[PROJCFG_FP_CC_INSTANCES];

#endif
