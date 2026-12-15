/****************************************************************************
*  Program/file: BSSWCFG.C
*
*  Copyright (C) by RTX TELECOM A/S, Denmark.
*  These computer program listings and specifications, are the property of
*  RTX TELECOM A/S, Denmark and shall not be reproduced or copied or used in
*  whole or in part without written permission from RTX TELECOM A/S, Denmark.
*
*  Programmer: JJM
*
*  MODULE:               Base Switch-Control
*  CONTROLLING DOCUMENT:
*  SYSTEM DEPENDENCIES:  None
*
*  DESCRIPTION: Switch-control configuration
****************************************************************************/

/****************************************************************************
* PVCS info
*****************************************************************************

$Author:   AES  $
$Date:   08 Jul 2004 13:51:32  $
$Revision:   1.3  $
$Modtime:   02 Jul 2004 16:28:06  $
*/



/***********************************************************************\
*  Includes
\***********************************************************************/

// Standard include section
#include "driver/os_src/rtxdef.h"
#include "driver/os_src/kernel.h"
#include "driver/os_src/projcfg.h"
#include <stddef.h>
#include "driver/os_src/eedef.h"
#include "driver/os_src/portdef.h"
#include <linux/string.h>
//#include <stdio.h>

// #include "driver/os_src/lay4msg.h"
#include "driver/dect_src/swctrlcfg.h"
#include "driver/dect_src/iswitchctrl.h"


/***********************************************************************\
  Constants
\***********************************************************************/
const SwCfgStatusTblType SwCfgStatusTbl[] =
{
#ifndef PROTOCOL_AVM_EXT
  {OPERATOR_TASK,          SW_STATUS_GROUP_2 },
#endif
  {UI_TASK,                SW_STATUS_GROUP_2 },
  {NO_TASK,                SW_STATUS_GROUP_NONE}
};

#ifdef PROTOCOL_ESCAPE_TO_PROPRIETARY_IN_LOCATE_REQUEST
const TaskIdentifier SwCfgProprietaryTbl[] =
{
  UI_TASK,
  NO_TASK
};
#endif

#ifdef SW_LOG_SUPPORT
const TaskIdentifier SwCfgLogTbl[] =
{
  PAGE_TASK,
  NO_TASK
};
#endif

/***********************************************************************\
*  Client task map (eitid => os-taskid)
\***********************************************************************/


const TaskIdentifier SwCfgClientTaskTbl[] =
{
  LINEMAPTASK,       // client-task 0, PSTN-LINE
  OPERATOR_TASK,     // client-task 1, PP2FP
  PROTOCOLMAPTASK,   // client-task 2, CC
  SPKPH_TASK,        // client-task 3, VOIP
  UI_TASK,           // client-task 4,
  PAGE_TASK,         // client-task 5,
  SMS_CTRL_TASK,     // client-task 6,
  0,
  0                  // invalid client-task
};

/***********************************************************************\
*  Client-task caller-id's
\***********************************************************************/


const SwCfgCallerIdTblType SwCfgCallerIdTbl[NUMBER_OF_SUBSCRIBERS] =
{
  {SW_CALLER_ID_PP1, SW_EI_TASKID_CC},
  {SW_CALLER_ID_PP2, SW_EI_TASKID_CC},
  {SW_CALLER_ID_PP3, SW_EI_TASKID_CC},
  {SW_CALLER_ID_PP4, SW_EI_TASKID_CC},
  {SW_CALLER_ID_PP5, SW_EI_TASKID_CC},
  {SW_CALLER_ID_PP6, SW_EI_TASKID_CC},
#ifdef PROTOCOL_AVM_EXT
  {SW_CALLER_ID_PCM1, SW_EI_TASKID_UI},
  {SW_CALLER_ID_PCM2, SW_EI_TASKID_UI},
  {SW_CALLER_ID_PCM3, SW_EI_TASKID_UI},
  {SW_CALLER_ID_PCM4, SW_EI_TASKID_UI},
  {SW_CALLER_ID_PCM5, SW_EI_TASKID_UI},
  {SW_CALLER_ID_PCM6, SW_EI_TASKID_UI},
#else
  {SW_CALLER_ID_PSTN1, SW_EI_TASKID_LI},
  {SW_CALLER_ID_OPER, SW_EI_TASKID_OPER},
  {SW_CALLER_ID_SPKPH, SW_EI_TASKID_SPKPH},
#endif
  {SW_CALLER_ID_UI, SW_EI_TASKID_UI},
#ifndef PROTOCOL_AVM_EXT
  {SW_CALLER_ID_PAGE, SW_EI_TASKID_PAGE},
  {SW_CALLER_ID_SMS, SW_EI_TASKID_SMS}
#endif
};

/***********************************************************************\
* Functions
\***********************************************************************/

