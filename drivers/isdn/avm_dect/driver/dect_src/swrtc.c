/***************************************************************************
*  Program/file: SwRTC.c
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
*  SYSTEM DEPENDENCIES:
*
*  DESCRIPTION: Software RealTime Clock Module.
*               This module is a porting of the orginal dectgap CoTime module
*               made by LEH, CAM, JJM, LB, MST, LH, MRM, MLA
*
***************************************************************************/

/***************************************************************************
*                                  PVCS info
*****************************************************************************
$Author:   TIM  $
$Date:   26 Jun 2003 10:45:00  $
$Revision:   1.4  $
$Modtime:   26 Jun 2003 10:42:34  $
$Archive:   J:/sw/MODULES/SWRTC/vcs/SwRTC.c_v  $
*/

/***************************************************************************
*                               Include files
***************************************************************************/
// Mandatory includes
#include "driver/os_src/rtxdef.h"

#include "driver/dect_src/iswrtc.h"
#include "driver/dect_src/swrtc.h"
#include "driver/os_src/swrtccfg.h"


/***************************************************************************
*                            Local variables/const
***************************************************************************/
// RelativeTime contains the elapsed time in seconds since Jan 1, 1970
// Valid range is 19700101 00:00:00 -> 20991231 23:59:59
uint32 RelativeTime   = 0;

// Days from beginning of year/leapyear
static const short CODE Days[]   = { -1, 30, 58, 89, 119, 150, 180, 211, 242, 272, 303, 333, 364 };
static const short CODE LpDays[] = { -1, 30, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334, 365 };


/***************************************************************************
*                                Implementation
***************************************************************************/

/****************************************************************************
*  FUNCTION: IsLeapYear
*
*  INPUTS  : Year
*  OUTPUTS : none
*  RETURNS : boolean
*
*  DESCRIPTION: Returns TRUE if Year is a leap year and FALSE otherwise
****************************************************************************/
boolean IsLeapYear(uint8 Year)
{
   uint16 TmpYear = Year + 1900;   // To see if this is a leap-year
   uint8 IsLpYear=FALSE;           // Is-current-year-a-leap-year flag


   // If year is divideable by 4 it's a leap year ...
   if (!(TmpYear % 4))
      IsLpYear = TRUE;

   // ... exept if year is divideable by 100 it's not a leap year ...
   if (!(TmpYear % 100))
      IsLpYear = FALSE;

   // ... again exept if year is divideable by 400 it is a leap year.
   if (!(TmpYear % 400))
      IsLpYear = TRUE;

   return (IsLpYear);

} // IsLeapYear


/****************************************************************************
*  FUNCTION: IsDayLight
*
*  INPUTS  : Year, YearDay, Month, Hour
*  OUTPUTS : none
*  RETURNS : boolean
*
*  DESCRIPTION: Returns TRUE if date is in DST period and FALSE otherwise
****************************************************************************/
boolean IsDayLight(uint8 Year, uint16 YearDay, uint8 Month, uint8 Hour)
{
  uint16 MonthDays;
  uint16 TmpYear;
  uint8 TmpMonth;
  uint8 LastSunday;

  Month--;

  // If the month is before April or after October, then we know
  // immediately it can't be DST.
  if (Month < 3 || Month > 9)
  {
    return(FALSE);
  }

  // If the month is after April and before October then we know
  // immediately it must be DST.
  if (Month > 3 && Month < 9)
  {
    return(TRUE);
  }

  // Now for the hard part.  Month is April or October; see if date
  // falls between appropriate Sundays.

  // The objective for years before 1987 (after 1986) is to determine
  // if the day is on or after 2:00 am on the last (first) Sunday in
  // April, or before 1:00 am on the last Sunday in October.
  //
  // We know the year-day (0..365) of the current time structure. We must
  // determine the year-day of the last (first) Sunday in this month,
  // April or October, and then do the comparison.
  //
  // To determine the year-day of the last Sunday, we do the following:
  //      1. Get the year-day of the last day of the current month (Apr
  //         or Oct)
  //      2. Determine the week-day number of #1,
  //         which is defined as 0 = Sun, 1 = Mon, ... 6 = Sat
  //      3. Subtract #2 from #1
  //
  // To determine the year-day of the first Sunday, we do the following:
  //      1. Get the year-day of the 7th day of the current month (April)
  //      2. Determine the week-day number of #1,
  //         which is defined as 0 = Sun, 1 = Mon, ... 6 = Sat
  //      3. Subtract #2 from #1

  TmpYear = Year + 1900;    // To see if this is a leap-year

  // First we get #1. The year-days for each month are stored in Days[]
  // they're all off by -1

  if (TmpYear > 1986 && Month == 3)
  {
    MonthDays = 7 + Days[Month];
  }
  else
  {
    TmpMonth  = Month+1;
    MonthDays = Days[TmpMonth];
  }

  // If this is a leap-year, add an extra day
  if (!(TmpYear & 3))
  {
    MonthDays++;
  }

  // MonthDays now has #1

  TmpYear = Year - 70;

  // Now get #2.  We know the week-day number of the beginning of the epoch,
  // Jan. 1, 1970, which is defined as the constant SW_RTC_BASE_DAY_OF_WEEK.
  // We then add the number of days that have passed from SW_RTC_BASE_DAY_OF_WEEK
  // to the day of #2
  //      MonthDays + 365 * TmpYear
  // correct for the leap years which intervened
  //      + (TmpYear + 1)/ 4
  // and take the result mod 7, except that 0 must be mapped to 7.
  // This is #2, which we then subtract from #1, MonthDays

  LastSunday = MonthDays - ((MonthDays + 365*TmpYear + ((TmpYear+1)/4) + SW_RTC_BASE_DAY_OF_WEEK) % 7);

  // Now we know 1 and 3; we're golden:

  if (Month == 3)
  {
    return (YearDay > LastSunday || (YearDay == LastSunday && Hour >= 2));
  }
  else
  {
    return (YearDay < LastSunday || (YearDay == LastSunday && Hour < 1));
  }
} // IsDayLight


/****************************************************************************
*  FUNCTION: IsValidTime
*
*  INPUTS  : Hour, Minute
*  OUTPUTS : none
*  RETURNS : boolean
*
*  DESCRIPTION: Returns TRUE if the time is valid and FALSE otherwise
****************************************************************************/
SwRTCValidTimeType IsValidTime(uint8 Hour, uint8 Minute)
{
  if (Hour > 23)
  {
    // The hour must be in the range: 0 - 23
    return SW_RTC_TIME_INVALID_HOUR;
  }

  if (Minute > 59)
  {
    // The minutes must be in the range: 0 - 59
    return SW_RTC_TIME_INVALID_MINUTE;
  }

  // The time is valid
  return SW_RTC_TIME_VALID;
} // IsValidTime


/****************************************************************************
*  FUNCTION: IsValidDate
*
*  INPUTS  : Year, Month, Day
*  OUTPUTS : none
*  RETURNS : boolean
*
*  DESCRIPTION: Returns TRUE if the date is valid and FALSE otherwise
****************************************************************************/
SwRTCValidDateType IsValidDate(uint8 Year, uint8 Month, uint8 Day)
{
  uint8 DaysPerMonth[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
  if (IsLeapYear(Year))
  {
    DaysPerMonth[1] = 29; // February has 29 days in a leapyear
  }

  if ((Day > 31) || ((Month <= 12) && ((Day < 1) || (Day > DaysPerMonth[Month-1]))))
  {
    // The day must be in the range:
    //   If the month is January, March, May, July, August, October and December then the day must be in the range 1 - 31
    //   If the month is April, June, September, November then the day must be in the range 1 - 30
    //   If the month is February the day must be in the range:
    //     If the year is not a leapyear then the day must be in the range 1 - 28
    //     If the year is a leapyear then the day must be in the range 1 - 29
    return SW_RTC_DATE_INVALID_DAY;
  }

  if ((Month < 1) || (Month > 12))
  {
    // The month must be in the range: 1 - 12
    return SW_RTC_DATE_INVALID_MONTH;
  }

  if ((Year < 70) || (Year > 199))
  {
    // The year must be in the range: 70 (1970) - 199 (2099)
    return SW_RTC_DATE_INVALID_YEAR;
  }

  // The date is valid
  return SW_RTC_DATE_VALID;
} // IsValidDate


/****************************************************************************
*  FUNCTION: Rel2AbsTime
*
*  INPUTS  : RelTime
*  OUTPUTS : AbsTime
*  RETURNS : none
*
*  DESCRIPTION:
****************************************************************************/
void Rel2AbsTime(uint32 RelTime, sTime *AbsTime)
{
  uint8 IsLpYear=0;      // Is-current-year-a-leap-year flag
  uint16 Tmp;
  const short *mDays;    // Pointer to Days or LpDays
  uint32 CalTime = (RelTime <= MAX_RELTIME) ? RelTime : 0L;

  // Determine years since 1970. First, identify the four-year interval
  // since this makes handling leap-years easy (note that 2000 IS a
  // leap year and 2100 is out-of-range).
  Tmp = (uint16)(CalTime / SW_RTC_FOUR_YEAR_SECONDS);
  CalTime -= Tmp * SW_RTC_FOUR_YEAR_SECONDS;

  // Determine which year of the interval
  Tmp = (uint16) ((Tmp * 4) + 70);            // 1970, 1974, 1978,...,etc.
  if (CalTime >= SW_RTC_YEAR_SECONDS)
  {
    Tmp++;                       // 1971, 1975, 1979,...,etc.
    CalTime -= SW_RTC_YEAR_SECONDS;
    if (CalTime >= SW_RTC_YEAR_SECONDS)
    {
      Tmp++;                     // 1972, 1976, 1980,...,etc.
      CalTime -= SW_RTC_YEAR_SECONDS;

      // Note, it takes 366 days-worth of seconds to get past a leap year.
      if (CalTime >= (SW_RTC_YEAR_SECONDS + SW_RTC_DAY_SECONDS))
      {
        Tmp++;                  // 1973, 1977, 1981,...,etc.
        CalTime -= (SW_RTC_YEAR_SECONDS + SW_RTC_DAY_SECONDS);
      }
      else
      {
        // In a leap year after all, set the flag.
        IsLpYear++;
      }
    }
  }

  // Tmp now holds the value for Year. CalTime now holds the
  // number of elapsed seconds since the beginning of that year.
  AbsTime->Year = (uint8)Tmp;

  // Determine days since January 1 (0 - 365). This is the YearDay value.
  // Leave CalTime with number of elapsed seconds in that day.
  AbsTime->YearDay = (uint16)(CalTime / SW_RTC_DAY_SECONDS);
  CalTime -= (uint32)(AbsTime->YearDay) * SW_RTC_DAY_SECONDS;

  // Determine months since January (0 - 11) and day of month (1 - 31)
  if (IsLpYear)
  {
    mDays = LpDays;
  }
  else
  {
    mDays = Days;
  }

  for (Tmp=1; mDays[Tmp] < AbsTime->YearDay; Tmp++);
  AbsTime->Month = (uint8)(--Tmp);
  AbsTime->Day = (uint8) (AbsTime->YearDay - mDays[Tmp]);

  // Determine days since Sunday (0 - 6)
  AbsTime->WeekDay = (uint8) (((uint16)(RelTime / SW_RTC_DAY_SECONDS) + SW_RTC_BASE_DAY_OF_WEEK) % 7);

  //  Determine hours since midnight (0 - 23), minutes after the hour
  //  (0 - 59), and seconds after the minute (0 - 59).
  AbsTime->Hour = (uint8)(CalTime / 3600);
  CalTime -= (uint32)AbsTime->Hour * 3600L;

  AbsTime->Minute = (uint8)(CalTime / 60);
  AbsTime->Second = (uint8)(CalTime - (AbsTime->Minute) * 60);
  AbsTime->Month++;
} // Rel2AbsTime


/****************************************************************************
*  FUNCTION: Abs2RelTime
*
*  INPUTS  : Year, Month, Day, Hour, Minute, Second
*  OUTPUTS : RelTime
*  RETURNS : none
*
*  DESCRIPTION:
****************************************************************************/
boolean Abs2RelTime(uint32 *RelTime, uint8 Year, uint8 Month, uint8 Day, uint8 Hour, uint8 Minute, uint8 Second)
{
  uint16 TmpDays;
  uint8  TmpMonth;

  // Do a quick range check on the year and convert it to a delta
  // off of 1900.
  if (((uint32)(Year) < SW_RTC_BASE_YEAR) || ((uint32)Year > SW_RTC_MAX_YEAR))
  {
    return (FALSE);
  }

  // Compute the number of elapsed days in the current year minus
  // one. Note the test for leap year and the would fail in the year 2100
  // if this was in range (which it isn't).
  TmpMonth = (uint8) (Month - 1);
  TmpDays = (uint16) (Day + Days[TmpMonth]);
  if (!(Year & 3) && (Month > 2))
  {
    TmpDays++; // In a leap year, after Feb. add one day for elapsed Feb 29.
  }

  // Compute the number of elapsed seconds since the Epoch. Note the
  // computation of elapsed leap years would break down after 2100
  // if such values were in range (fortunately, they aren't).
  (*RelTime) = (uint32)Year - SW_RTC_BASE_YEAR;
  (*RelTime) = // 365 days for each year
               ( ( ( ( (*RelTime) ) * 365L
               // one day for each elapsed leap year
               + ((uint32)(Year - 1) >> 2) - (uint32) SW_RTC_LEAP_YEAR_ADJUST
               // number of elapsed days in Year
               + (uint32)TmpDays )
               // convert to hours and add in Hour
               * 24L + (uint32)Hour )
               // convert to minutes and add in Minute
               * 60L + (uint32)Minute )
               // convert to seconds and add in sec
               * 60L + (uint32)Second;

  return (uint8) (*RelTime <= MAX_RELTIME);
} // Abs2RelTime


/****************************************************************************
*  FUNCTION: ResetCoTimeClock
*
*  INPUTS  : none
*  OUTPUTS : noe
*  RETURNS : none
*
*  DESCRIPTION:
****************************************************************************/
void ResetCoTimeClock(void)
{
  RelativeTime = 0;
  SecondPrescaler = SW_RTC_10MS_PER_SECOND;
} // ResetCoTimeClock

