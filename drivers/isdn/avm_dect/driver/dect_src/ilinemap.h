/****************************************************************************
*  Program/file: iLineMap.h
*
*  Copyright (C) by RTX TELECOM A/S, Denmark.
*  These computer program listings and specifications, are the property of
*  RTX TELECOM A/S, Denmark and shall not be reproduced or copied or used in
*  whole or in part without written permission from RTX TELECOM A/S, Denmark.
*
*  Programmer: <USER>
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
$Date:   May 11 2004 18:22:32  $
$Revision:   1.1  $
$Modtime:   May 11 2004 18:20:58  $
$Archive:   J:/sw/Natalie2/Modules/Interfaces/LineMap/vcs/iLineMap.h_v  $

*/

#ifndef I_LINEMAP_H
#define I_LINEMAP_H

/****************************************************************************
*                               Include files
****************************************************************************/


/****************************************************************************
*                              Macro definitions
****************************************************************************/


/****************************************************************************
*                     Enumerations/Type definitions/Structs
****************************************************************************/
typedef enum
{
  LI_MAP_SEC_BEHAV_REJECT,
  LI_MAP_SEC_BEHAV_BARGE_IN,
  LI_MAP_SEC_MAX
} ENUM8(LiMapSecBehavType); //has to fit in bitfield 2

typedef struct
{
  bitfield BehaviorOnSecondSetup : 2;//LiMapSecBehavType
  bitfield CnipInMissedCallsList : 1;
  bitfield CallsWithoutNumberInMissedCallsList : 1;
  bitfield ParallelOffhookTamStop : 1;
  bitfield CallsAnsweredByTamInMissedCallsList : 1;
  bitfield BargeInPossible : 1;
  bitfield Reserved : 1;
} ___linux_packed___ LineMapFlagsType;

typedef struct
{
  LineMapFlagsType Flags;
  uint8 Reserved[5];
} ___linux_packed___ LineMapEepCfgType;

/****************************************************************************
*                           Global variables/const
****************************************************************************/
extern const LineMapEepCfgType LineMapSettingsDefault;

/****************************************************************************
*                             Function prototypes
****************************************************************************/
void ClipInMCLAfterLineRelease(void);
void ClipInMCLBeforeLineRelease(void);

#endif

