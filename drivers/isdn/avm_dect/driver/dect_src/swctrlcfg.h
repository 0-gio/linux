/****************************************************************************
*  Program/file: BsswCfg.h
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
*  DESCRIPTION:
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
$Date:   17 Dec 2004 09:27:06  $
$Revision:   1.10  $
$Modtime:   17 Dec 2004 09:19:14  $
$Archive:   J:/sw/Natalie2/fp/Config/SwitchCtrl/vcs/SwCtrlCfg.h_v  $

*/

#ifndef BSSW_CFG_H
#define BSSW_CFG_H

/****************************************************************************
*                               Include files
****************************************************************************/
//#include "driver/dect_src/iswitchctrl.h"


/****************************************************************************
*                              Macro definitions
****************************************************************************/
#ifdef PROTOCOL_AVM_EXT
#define NUMBER_OF_SUBSCRIBERS (7 + MAX_VIRTUAL_PCM)
#else
#define NUMBER_OF_SUBSCRIBERS 8
#define SW_LOG_SUPPORT
#endif

#define SW_TASKID_CC PROTOCOLMAPTASK

#define SW_CALL_CONFERENCE_SUPPORT TRUE
#define SW_CALL_BACK_ON_RELEASE_HELD
#define SW_CALL_BACK_ON_UNATTENDED_TRANSFER

#define SW_CALL_BACK_TIMER_TICKS 15
#define SW_TICK_TIME T1_SEC*2

#define SW_CLIP_PTR

#define SW_NO_CALL_TYPE

#define SW_NO_HOLD_WHEN_OTHER_PARTY_HAS_SEVERAL_INSTANCES
/****************************************************************************
*                     Enumerations/Type definitions/Structs
****************************************************************************/
typedef enum
{
  SW_EI_TASKID_LI       = 0x00,        // client-task 00
  SW_EI_TASKID_OPER     = 0x20,        // client-task 01
  SW_EI_TASKID_CC       = 0x40,        // client-task 02
  SW_EI_TASKID_SPKPH    = 0x60,        // client-task 03
  SW_EI_TASKID_UI       = 0x80,        // client-task 04
  SW_EI_TASKID_PAGE     = 0xA0,        // client-task 05
  SW_EI_TASKID_SMS      = 0xC0,        // client-task 06
  SW_EI_TASKID_NONE     = 0xE0         // Must be defined last and must max be 0xf0
} ENUM8(SwEiTaskIdType);

typedef enum
{
  SW_CALLER_ID_SPKPH = '0',
  SW_CALLER_ID_PP1   = '1',
  SW_CALLER_ID_PP2   = '2',
  SW_CALLER_ID_PP3   = '3',
  SW_CALLER_ID_PP4   = '4',
  SW_CALLER_ID_PP5   = '5',
  SW_CALLER_ID_PP6   = '6',
  SW_CALLER_ID_PP7   = '7',
  SW_CALLER_ID_PP8   = '8',
  SW_CALLER_ID_PP9   = '9',
  SW_CALLER_ID_STAR  = '*',
  SW_CALLER_ID_PSTN1 = 'A',
  SW_CALLER_ID_PSTN2 = 'B',
  SW_CALLER_ID_UI    = 'U',
#ifndef PROTOCOL_AVM_EXT
  SW_CALLER_ID_TAD   = '#',
  SW_CALLER_ID_EMG   = 'E',
  SW_CALLER_ID_OPER  = 'O',
  SW_CALLER_ID_PAGE  = 'P',
  SW_CALLER_ID_SMS   = 'S',
  //SW_CALLER_ID_VOIP  = 'V',
#else
  SW_CALLER_ID_PCM1  = 'F',
  SW_CALLER_ID_PCM2  = 'G',
  SW_CALLER_ID_PCM3  = 'H',
  SW_CALLER_ID_PCM4  = 'I',
  SW_CALLER_ID_PCM5  = 'J',
  SW_CALLER_ID_PCM6  = 'K',
#endif
  SW_CALLER_ID_MAX   = 0xff
} ENUM8(SwCallerIdType);

typedef enum
{
  SW_CALLTYPE_EXT,
  SW_CALLTYPE_INT,
  SW_CALLTYPE_SERVICE,
  SW_CALLTYPE_CONF,
  SW_CALLTYPE_PAGE,
  //LH REMOVE SW_CALLTYPE_MULTIBEARER,
  //SW_CALLTYPE_VOIP,
  SW_CALLTYPE_EXT_DATA = 0x0e, // dummy
  SW_CALLTYPE_UNKNOWN// = 0x0f

} ENUM8(SwCallTypeType);   // 5 bits max

/****************************************************************************
*                           Global variables/const
****************************************************************************/

/****************************************************************************
*                             Function prototypes
****************************************************************************/


#endif

