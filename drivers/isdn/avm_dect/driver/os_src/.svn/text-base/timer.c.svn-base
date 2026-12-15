/****************************************************************************
*  Program/module: TIMER.C                                                  *
*  Description:                                                             *
*                                                                           *
*  Programmer: KM                                                           *
*  Created: 981222  09:30:00                                                *
*  Last update: 030521 16:18:38                                             *
*                                                                           *
****************************************************************************/
/****************************************************************************
*                                                                           *
*  PROJECT:                                                                 *
*  CONTROLLING DOCUMENT:                                                    *
*  SYSTEM DEPENDENCIES:                                                     *
*                                                                           *
*                                                                           *
*                                                                           *
*                                                                           *
*                                                                           *
****************************************************************************/

/****************************************************************************
*                                 PVCS info                                 *
****************************************************************************/

/*
$Author:   JJM  $
$Date:   Aug 12 2003 12:47:52  $
$Revision:   1.58  $
$Modtime:   Aug 12 2003 09:43:30  $

*/

/****************************************************************************
*                              Include files                                *
****************************************************************************/
// Mandatory includes
#include "driver/os_src/rtxdef.h"
#include "driver/os_src/projcfg.h"

// Kernel
#include "driver/os_src/kernel.h"
#ifdef TIMER_DEBUG
#include "driver/os_src/eeprom.h"
#endif

// Product includes
#include "driver/os_src/osdef.h"
#ifndef NO_H
#include "driver/os_src/portdef.h"
#endif
#include "driver/os_src/interrup.h"
#include "driver/os_src/ierror.h"

#ifdef EMULATOR
#include <modules/interfaces/emulator/iemulator.h>    // debuginterruptcall
#endif


#include <linux/string.h>

#ifdef WIN32_SIM
   #include <win32sim/debug/dbg_intf.h>
#endif
#ifdef REMOTE_MAIL_TRAC
   #include <modules/rdbg/rdbg.h>
#endif

#ifdef MODULE_TEST
  #include <modules/interfaces/modtest/imodtest.h>
#endif
#if defined(__KERNEL__)
#include <linux/jiffies.h>
#include "driver/os_src/ipcm.h"
#include "driver/dect_src/ipcmdrv.h"
#include "driver/os_src/linux_debug.h"
#include "driver/os_src/dect_debug.h"
#endif

/****************************************************************************
*                             Macro definitions                             *
*****************************************************************************/
/*XXXXXXXX #ifdef PCCOMPILE
   #define TIMER_DEBUG
#endif  */

#ifdef TIMER_HIGH_RESOLUTION_ENABLED
   #define MAX_COUNTER_VALUE 0xffffffff
#else
   #define MAX_COUNTER_VALUE 0xffff
#endif

#ifndef FLASH
  // Not all compilers automatically places const data in flash memory.
  // Therefore the FLASH modifier is added. Define FLASK in RtxDef.h
  // If not defined, everything works as normal.
  #define FLASH
#endif

/****************************************************************************
*                                Enumerations                               *
****************************************************************************/


/****************************************************************************
*                              Type definitions                             *
****************************************************************************/
typedef struct
{
   MailQueueType     MailQueueHeader;
   recSendMailP1Type MailData;
} recTimerTimeoutMailType;



#ifdef FUNCTION_TIMER_SUPPORT
typedef struct
{
  uint16                Counter;
  uint16                ReloadValue;
  FunctionTimerModeType TimerMode;
} FunctionTimerArrType;
#endif
/****************************************************************************
*                              Global variables                             *
****************************************************************************/
uint16 FreeRunCounter;
volatile uint16 MailTimerTick;
static unsigned int LastJiffies;
volatile uint16 TimerIntCounter;

#if ( (TIMER__MAIL_TIMER_DIVIDER>1)) || defined(TIMER_HIGH_RESOLUTION_ENABLED)
   uint8 MailTimerDivideCounter;
#endif



TimerRecordType TimerArr[NUMBER_OF_TIMERS+1]; // Extra timer is used as header in queue


#ifdef FUNCTION_TIMER_SUPPORT
  extern const FunctionTimerCallBackType FunctionTimerDefinitionTable[];

  // Function timers
  FunctionTimerArrType FuncTimerArr[TIMER__NUMBER_OF_FUNCTION_TIMERS];
#endif


/***********************************************************************\
* Variables
\***********************************************************************/

uint8  debug_bNumberOfTimers = 0;


/****************************************************************************
*                            Function prototypes                            *
****************************************************************************/
extern FLASH const MailTimerType MailTimerDefinitionTable[];

/******************************************************************************
* Name       : InitTimerSystem                                                *
*-----------------------------------------------------------------------------*
* Description: Initializes timer system                                       *
******************************************************************************/
void InitTimerSystem(void)
{
   TimerIdentifier bTimerNo;
   // Initialize all timers
   for(bTimerNo=(TimerIdentifier)0;bTimerNo<NUMBER_OF_TIMERS;bTimerNo++)   // plus one takes care of last time
   {
      TimerArr[bTimerNo].bNextTimer = bTimerNo;
   }

   TimerArr[NUMBER_OF_TIMERS].bNextTimer = NO_TIMER;


   // Initialize counters
   FreeRunCounter  = 0;
   LastJiffies = jiffies;
   MailTimerTick   = 0;
   TimerIntCounter = 0;

   #ifdef FUNCTION_TIMER_SUPPORT
      // Initialize function timers
      {
         uint8 i;

         for(i=0;i<TIMER__NUMBER_OF_FUNCTION_TIMERS;i++)
         {
            FuncTimerArr[i].TimerMode = TIMER__INACTIVE_TIMER;
         }
      }
   #endif
}
/*****************************************************************************
* Name      : RunMailTimerSystem                                             *
*----------------------------------------------------------------------------*
* Description: Driver for the mailtimersystem inside the Operating System    *
*****************************************************************************/
void RunMailTimerSystem(void)
{
   TimerIdentifier bActualTimer;

   // Set CurrentTask
   CurrentTask = TIMER_INTERRUPT_TASK;

   while ( MailTimerTick>0 )
   {
      MailTimerTick--;

      // Update FreeRunCounter
      FreeRunCounter++;

      bActualTimer = TimerArr[NUMBER_OF_TIMERS].bNextTimer;   // first timer in queue

      while((bActualTimer != NO_TIMER) && (TimerArr[bActualTimer].w16TimeOutTime == FreeRunCounter))
      {
//         #ifdef TIMER_DEBUG
            debug_bNumberOfTimers--;
//         #endif

         TimerArr[NUMBER_OF_TIMERS].bNextTimer = TimerArr[bActualTimer].bNextTimer;   // set first timer to point on next timer
         TimerArr[bActualTimer].bNextTimer = bActualTimer;          // Mark timer as not used (it's Next entry points to itself)

         // Call Os dispatcher directly
         {
            recTimerTimeoutMailType recTimerTimeoutMail;

            // Build Mail for dispatcher
            recTimerTimeoutMail.MailQueueHeader.w16MailLength = sizeof(recSendMailP1Type);
            recTimerTimeoutMail.MailQueueHeader.eOrgTask      = TIMER_INTERRUPT_TASK;
            recTimerTimeoutMail.MailQueueHeader.eDestTask     = MailTimerDefinitionTable[bActualTimer].TaskId;
            recTimerTimeoutMail.MailData.PrimitiveIdentifier  = MailTimerDefinitionTable[bActualTimer].Prim;
            recTimerTimeoutMail.MailData.bParm1               = MailTimerDefinitionTable[bActualTimer].TimerInstance;
            // Call Os Dispatcher
            Os_Dispatcher((uint8*)&recTimerTimeoutMail);
         }
         // Update timer Queue
         bActualTimer = TimerArr[NUMBER_OF_TIMERS].bNextTimer;   // first timer pointed to
      }
   }
}


/******************************************************************************
* Name      : StopTimer                                                       *
* Input     : Timer ID                                                        *
*-----------------------------------------------------------------------------*
* Description: Stop a timer                                                   *
******************************************************************************/
void StopTimer(TimerIdentifier TimerId)
{
   TimerIdentifier bActualTimer;

   if(TimerId >= NUMBER_OF_TIMERS)
   {
      DEB_ERR("Error_RunTimeError(ERROR_MAILTIMER__STOPTIMER_INVALID_ID)");
      return; //Added for improved debugging
   }

   if (TimerArr[TimerId].bNextTimer != TimerId)                 // if timer is running
   {
      debug_bNumberOfTimers--;

      bActualTimer = NUMBER_OF_TIMERS;  // Start at the header

      while(TimerArr[bActualTimer].bNextTimer != TimerId)       // find timer in queue
      {
         bActualTimer = TimerArr[bActualTimer].bNextTimer;
      }

      TimerArr[bActualTimer].bNextTimer = TimerArr[TimerId].bNextTimer; // Remove timer from queue

      TimerArr[TimerId].bNextTimer = TimerId;                   // mark timer as not used
   }
}

/******************************************************************************
* Name      : StartTimer                                                      *
* Input     : Timer number (Timer ID)                                         *
*             Time (number of ticks) until timeout                            *
* Output    : none                                                            *
* Modifies  : -                                                               *
*-----------------------------------------------------------------------------*
* Description: Start a timer                                                  *
******************************************************************************/
void StartTimer(TimerIdentifier TimerId, uint16 Time)
{
   TimerIdentifier bActualTimer, bOldTimer;
   if(TimerId >= NUMBER_OF_TIMERS)
   {
      DEB_ERR("Error_RunTimeError(ERROR_MAILTIMER__STARTTIMER_INVALID_ID)");
      return; //Added for improved debugging
   }

   // Check timer value
   if(Time == 0)
   {
      DEB_ERR("Error_RunTimeError(ERROR_MAILTIMER__STARTTIMER_VALUE_ZERO)");
      return; //Added for improved debugging
   }

   StopTimer(TimerId);   // check if timer must be removed from queue
   debug_bNumberOfTimers++;

   TimerArr[TimerId].w16TimeOutTime = (uint16)(Time + FreeRunCounter + MailTimerTick); // Mail timer

   //DEB_TRC("StartTimer(TimerId=%u) ready@(Time=%u FreeRunCounter=%u MailTimerTick=%u Summe=%u\n", TimerId, Time , FreeRunCounter , MailTimerTick, Time + FreeRunCounter + MailTimerTick);

   bActualTimer = TimerArr[NUMBER_OF_TIMERS].bNextTimer;  // Start at the header
   bOldTimer = NUMBER_OF_TIMERS;

   if(TimerArr[TimerId].w16TimeOutTime < FreeRunCounter)
   {
      // When inserting a timer which waits for FreeRunCounter wrapping around
      // Skip the timers before wrapping around
      // Insert timer in chain after wrapped around
      // Skip the timers
      while((bActualTimer != NO_TIMER) &&
            (TimerArr[bActualTimer].w16TimeOutTime >= FreeRunCounter))
      {
         bOldTimer = bActualTimer;
         bActualTimer = TimerArr[bActualTimer].bNextTimer;
      }
      // Insert timer
      while((bActualTimer != NO_TIMER) &&
            (TimerArr[TimerId].w16TimeOutTime > TimerArr[bActualTimer].w16TimeOutTime))
      {
         bOldTimer = bActualTimer;
         bActualTimer = TimerArr[bActualTimer].bNextTimer;
      }
   }
   else
   {
      // If a timer in the chain is less than FreeRunCounter, the timer
      // to be inserted must be put in front of this timer
      while((bActualTimer != NO_TIMER) &&
            (TimerArr[bActualTimer].w16TimeOutTime >= FreeRunCounter) && // This line makes the difference
            (TimerArr[TimerId].w16TimeOutTime > TimerArr[bActualTimer].w16TimeOutTime))
      {
         bOldTimer = bActualTimer;
         bActualTimer = TimerArr[bActualTimer].bNextTimer;
      }
   }
   TimerArr[TimerId].bNextTimer = bActualTimer;
   TimerArr[bOldTimer].bNextTimer = TimerId;
}

/****************************************************************************
*  FUNCTION: Timer_GetDeltaTime
*
*  INPUTS  : u16Time, Snapshot of FreeRunCounter
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: Returns the number of ticks since the snapshout u16Time
*               was taken of the FreeRunCounter.
*  Usage:
*               u16Time = Timer_GetTimeNow();
*               -- Some time Later --
*               u16DeltaTime = Timer_GetDeltaTime( u16Time )
****************************************************************************/
uint16 Timer_GetDeltaTime(uint16 u16Time)
{
    uint16 CurrentTime = (uint16)(FreeRunCounter + MailTimerTick);

    if ( u16Time <= CurrentTime ) // Check is time has wrapped
    {
        return((uint16) (CurrentTime - u16Time));
    }
    else
    {
        return((uint16) (CurrentTime + (MAX_COUNTER_VALUE - u16Time)));
    }
}
/****************************************************************************
*  FUNCTION: Timer_GetDeltaTime
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : Current Time ( FreeRunCounter )
*
*  DESCRIPTION:
*               Returns the value of the FreeRunCounter i.e. the time in
*               Kernel ticks since last sw reset
****************************************************************************/
uint16 Timer_GetTimeNow(void)
{
    return (uint16)(FreeRunCounter + MailTimerTick);
}


//******************************************************************************
//*
//******************************************************************************
void RunFunctionTimerSystem(void)
{
  MailTimerTick += ((jiffies - LastJiffies) * (1000/HZ));
  LastJiffies = jiffies;
}


/******************************************************************************
* Name      : StopFunctionTimer                                               *
* Input     : Timer ID                                                        *
*-----------------------------------------------------------------------------*
* Description: Stops a function timer                                         *
******************************************************************************/
void StopFunctionTimer(FunctionTimerIdentifier FuncTimerId)
{
   // Check Timer ID
   if(FuncTimerId >= TIMER__NUMBER_OF_FUNCTION_TIMERS)
   {
      DEB_ERR("Error_RunTimeError(ERROR_FUNCTIMER__STOPTIMER_INVALID_ID)");
      return; //Added for improved debugging
   }

   // Stop function timer
   FuncTimerArr[FuncTimerId].TimerMode = TIMER__INACTIVE_TIMER;
}
/******************************************************************************
* Name      : StartFunctionTimer                                              *
* Input     : Timer number (Timer ID)                                         *
*             Time (number of ticks) until timeout                            *
*             Timer Mode - Continious or One Shot                             *
* Output    : none                                                            *
* Modifies  : -                                                               *
*-----------------------------------------------------------------------------*
* Description: Starts a function timer                                        *
******************************************************************************/
void StartFunctionTimer(FunctionTimerIdentifier FuncTimerId, uint16 Time, FunctionTimerModeType TimerMode)
{
   // Check Timer ID
   if(FuncTimerId >= TIMER__NUMBER_OF_FUNCTION_TIMERS)
   {
      DEB_ERR("Error_RunTimeError(ERROR_FUNCTIMER__STARTTIMER_INVALID_ID)");
      return; //Added for improved debugging
   }

   // Check Time value
   if(Time == 0)
   {
      DEB_ERR("Error_RunTimeError(ERROR_FUNCTIMER__STARTTIMER_VALUE_ZERO)");
      return; //Added for improved debugging
   }

   // Set initial counter
   FuncTimerArr[FuncTimerId].Counter     = Time;
   // Set Reload value
   FuncTimerArr[FuncTimerId].ReloadValue = Time;
   // Activate Timer
   FuncTimerArr[FuncTimerId].TimerMode  = TimerMode;
}
