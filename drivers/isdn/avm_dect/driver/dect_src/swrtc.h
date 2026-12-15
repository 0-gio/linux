/****************************************************************************
*  Program/file: SwRTC.h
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
*  DESCRIPTION: Software RealTime Clock
****************************************************************************/

/****************************************************************************
* PVCS info
*****************************************************************************

$Author:   TIM  $
$Date:   15 Jan 2003 16:27:10  $
$Revision:   1.1  $
$Modtime:   15 Jan 2003 16:04:56  $
*/

#ifndef SWRTC_H
#define SWRTC_H

/***********************************************************************\
*  Includes
\***********************************************************************/
// Mandatory includes
#include "driver/os_src/rtxdef.h"


/***********************************************************************\
*  Macros
\***********************************************************************/
#define SW_RTC_MINUTE_SECONDS        (60L)                         // Secs in a minute
#define SW_RTC_HOUR_SECONDS          (60L * SW_RTC_MINUTE_SECONDS) // Secs in a hour
#define SW_RTC_DAY_SECONDS           (24L * SW_RTC_HOUR_SECONDS)   // Secs in a day
#define SW_RTC_YEAR_SECONDS          (365L * SW_RTC_DAY_SECONDS)   // Secs in a year
#define SW_RTC_FOUR_YEAR_SECONDS     (1461L * SW_RTC_DAY_SECONDS)  // Secs in a 4 year interval
#define SW_RTC_DECADE_SECONDS        315532800L                    // Secs in 1970-1979
#define SW_RTC_BASE_YEAR             70L                           // 1970 is the base year
#define SW_RTC_BASE_DAY_OF_WEEK      4                             // 01-01-70 was a Thursday
#define SW_RTC_LEAP_YEAR_ADJUST      17L                           // Leap years 1900 - 1970
#define SW_RTC_MAX_YEAR              199L                          // 2099 is the max year

// ChkAdd evaluates to TRUE if dest = src1 + src2 has overflowed
#define ChkAdd(dest, src1, src2)   ( ((src1 >= 0L) && (src2 >= 0L) && (dest < 0L)) || ((src1 < 0L) && (src2 < 0L) && (dest >= 0L)))

// ChkMul evaluates to TRUE if dest = src1 * src2 has overflowed
#define ChkMul(dest, src1, src2)   ( src1 ? (dest/src1 != src2) : 0 )


/***********************************************************************\
*  End of module
\***********************************************************************/
#endif // #ifndef SWRTC_H
