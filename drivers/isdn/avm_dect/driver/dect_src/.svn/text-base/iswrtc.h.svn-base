/****************************************************************************
*  Program/file: ISwRTC.h
*
*  Copyright (C) by RTX TELECOM A/S, Denmark.
*  These computer program listings and specifications, are the property of
*  RTX TELECOM A/S, Denmark and shall not be reproduced or copied or used in
*  whole or in part without written permission from RTX TELECOM A/S, Denmark.
*
*  Programmer: TIM
*
*  MODULE: SwRTC
*  CONTROLLING DOCUMENT:
*  SYSTEM DEPENDENCIES:  None
*
*  DESCRIPTION: Software RealTime Clock Module Interface
*               This module is a porting of the orginal dectgap CoTime module
*               made by LEH, CAM, JJM, LB, MST, LH, MRM, MLA
*
****************************************************************************/


/****************************************************************************
* PVCS info
*****************************************************************************
$Author:   LEH  $
$Date:   Feb 17 2004 12:54:28  $
$Revision:   1.6  $
$Modtime:   Feb 17 2004 12:53:16  $
*/

#ifndef ISWRTC_H
#define ISWRTC_H

/***********************************************************************\
* Includes
\***********************************************************************/
// Mandatory includes
#include "driver/os_src/projcfg.h"
#include "driver/os_src/kernel.h"


/***********************************************************************\
*  Macros
\***********************************************************************/
#define MAX_RELTIME           4102444799UL                   // 20991231 23:59:59


/***************************************************************************
* Enumerations/Type definitions/Structs
***************************************************************************/
typedef struct
{
  uint8  Year;        // Years since 1900 (i.e. 1996=96, 2050=150)
  uint8  Month;       // Month of the year - [1,12]
  uint8  Day;         // Day of the month - [1,31]
  uint8  Hour;        // Hours since midnight - [0,23]
  uint8  Minute;      // Minutes after the hour - [0,59]
  uint8  Second;      // Seconds after the minute - [0,59]
  uint8  WeekDay;     // Weekdays: 0=Sunday, 1=Monday, 2=Tuesday, 3=Wednesday, 4=Thursday, 5=Friday, 6=Saturday)
  uint16 YearDay;     // Days since January 1 - [0,365] (i.e. 1 for January 2.)
} ___linux_packed___ sTime;

typedef enum
{
  SW_RTC_DATE_VALID,
  SW_RTC_DATE_INVALID_YEAR,
  SW_RTC_DATE_INVALID_MONTH,
  SW_RTC_DATE_INVALID_DAY

} ENUM8(SwRTCValidDateType);

typedef enum
{
  SW_RTC_TIME_VALID,
  SW_RTC_TIME_INVALID_HOUR,
  SW_RTC_TIME_INVALID_MINUTE

} ENUM8(SwRTCValidTimeType);


/***************************************************************************
*                            Local variables/const
***************************************************************************/
// RelativeTime contains the elapsed time in seconds since Jan 1, 1970
// Valid range is 19700101 00:00:00 -> 20991231 23:59:59
extern uint32 RelativeTime;


/****************************************************************************
* Prototypes
****************************************************************************/
extern boolean IsLeapYear(uint8 Year);
extern boolean IsDayLight(uint8 Year, uint16 YearDay, uint8 Month, uint8 Hour);
extern SwRTCValidTimeType IsValidTime(uint8 Hour, uint8 Minute);
extern SwRTCValidDateType IsValidDate(uint8 Year, uint8 Month, uint8 Day);
extern void Rel2AbsTime(uint32 RelTime, sTime *AbsTime);
extern boolean Abs2RelTime(uint32 *RelTime, uint8 Year, uint8 Month, uint8 Day, uint8 Hour, uint8 Minute, uint8 Second);
extern void ResetCoTimeClock(void);


/***********************************************************************\
*  End of module
\***********************************************************************/
#endif // #ifndef ISWRTC_H
