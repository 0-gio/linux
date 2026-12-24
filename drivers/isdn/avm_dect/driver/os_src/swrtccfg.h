/****************************************************************************
*  Program/file: SwRTCCfg.h
*
*  Copyright (C) by RTX TELECOM A/S, Denmark.
*  These computer program listings and specifications, are the property of
*  RTX TELECOM A/S, Denmark and shall not be reproduced or copied or used in
*  whole or in part without written permission from RTX TELECOM A/S, Denmark.
*
*  Programmer:
*
*  MODULE: SwRTC
*  CONTROLLING DOCUMENT:
*  SYSTEM DEPENDENCIES:
*
*  DESCRIPTION: Software RealTime Clock Configuration
****************************************************************************/

/****************************************************************************
* PVCS info
*****************************************************************************

$Author:   SS  $
$Date:   10 May 2004 19:13:34  $
$Revision:   1.1  $
$Modtime:   19 Feb 2004 10:58:22  $
*/

/***********************************************************************\
*  Includes
\***********************************************************************/
// Mandatory includes
#include "driver/os_src/rtxdef.h"


/***********************************************************************\
*  Macros
\***********************************************************************/
#define SW_RTC_10MS_PER_SECOND       100  // 10mS ticks per minute


/***************************************************************************
*                            Local variables/const
***************************************************************************/
extern uint8 SecondPrescaler;


/***********************************************************************\
*  End of module
\***********************************************************************/
