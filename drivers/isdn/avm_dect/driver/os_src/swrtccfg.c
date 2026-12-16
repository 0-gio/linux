/****************************************************************************
*  Program/file: SwRTCCfg.c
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
$Date:   10 May 2004 19:13:12  $
$Revision:   1.1  $
$Modtime:   19 Feb 2004 14:46:28  $
*/

/***********************************************************************\
*  Includes
\***********************************************************************/

#ifndef AVM_STUB
// Mandatory includes
#include "driver/os_src/rtxdef.h"

#include "driver/dect_src/iswrtc.h"
#include "driver/os_src/swrtccfg.h"
#include "driver/os_src/osdef.h"


/***************************************************************************
*                            Local variables/const
***************************************************************************/
uint8 SecondPrescaler = SW_RTC_10MS_PER_SECOND;


/****************************************************************************
*  FUNCTION: CoTimeClockTask
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: Must be called every 10mS by the kernel
****************************************************************************/
void CoTimeClockTask(FunctionTimerIdentifier FuncTimerId)
{
  --SecondPrescaler;

  if (!SecondPrescaler)
  {
    // Add second to relative time
    RelativeTime++;
    // Restart prescaler
    SecondPrescaler = SW_RTC_10MS_PER_SECOND;
  }
  UNUSED_PARAM(FuncTimerId);

} // CoTimeClockTask


/***********************************************************************\
*  End of module
\***********************************************************************/
#endif
