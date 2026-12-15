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
#include <rtxdef.h>
#include <projcfg.h>

// Kernel
#include <kernel.h>
#ifdef TIMER_DEBUG
#include <eeprom.h>
#endif

// Product includes
#include <osdef.h>
#ifndef NO_H
#include <portdef.h>
#endif
#include <interrup.h>
#include <iError.h>

#ifdef EMULATOR
#include <iEmulator.h>    // DebugInterruptCall
#endif


#include <string.h>

#ifdef MODULE_TEST
  #include <imodtest.h>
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
#if defined(USE_FREE_RUN_COUNTER_32)
uint16 FreeRunCounterHigh;
#endif
volatile uint16 MailTimerTick;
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

#ifdef TIMER_DEBUG
   uint16 debug_w16MaxTime;
   uint8  debug_bMaxNumberOfTimers = 0;
#endif

#ifdef LONG_TIMER
   static uint16 LongTimerCounter = T1_SEC;
#endif

/****************************************************************************
*                            Function prototypes                            *
****************************************************************************/
extern FLASH const MailTimerType MailTimerDefinitionTable[];

/******************************************************************************
* Name       : InitTimerSystem                                                *
*-----------------------------------------------------------------------------*
* Description: Initializes timer system                                       *
******************************************************************************/
void InitTimerSystem(void) @ "LOWLEVELINIT"
{
   TimerIdentifier bTimerNo;
   // Initialize all timers
   for(bTimerNo=(TimerIdentifier)0;bTimerNo<NUMBER_OF_TIMERS;bTimerNo++)   // plus one takes care of last time
   {
      TimerArr[bTimerNo].bNextTimer = bTimerNo;
   }

   TimerArr[NUMBER_OF_TIMERS].bNextTimer = NO_TIMER;

   #ifdef TIMER_DEBUG
      // Store value in EEPROM
      EepromRead(EEPROM_MAX_NUMBER_OF_TIMERS, sizeof(debug_bMaxNumberOfTimers), &debug_bMaxNumberOfTimers);
   #endif

   // Initialize counters
   FreeRunCounter  = 0;
#if defined(USE_FREE_RUN_COUNTER_32)
   FreeRunCounterHigh = 0;
#endif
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

   #ifdef LONG_TIMER
#error *************** TESTERROR, file: ./Modules/Kernel/TIMER/timer.c, line: 202
      LongTimerInit();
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

   if(MailTimerTick>0)
   {
      DisableInterrupt();
      MailTimerTick--;
      EnableInterrupt();

      // Update FreeRunCounter
      FreeRunCounter++;
#if defined(USE_FREE_RUN_COUNTER_32)
      if ( 0 == FreeRunCounter )
         FreeRunCounterHigh++;
#endif

      // Callout
      IdleTimerFunction();


      // Reset Watchdog
      #ifndef NO_HW
        #ifndef PCCOMPILE
          // Let's handle this portability issue elsewhere using the standard macro:
          #ifndef TRIGWATCHDOG
            #error TRIGWATCHDOG not defined!
          #endif
          TRIGWATCHDOG(ERROR_WATCHDOG_TIMEOUT);
        #endif
      #endif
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

      #ifdef LONG_TIMER
         // If LongTimer is enabled it must be called every 1 sec.
         if (FreeRunCounter == LongTimerCounter)
         {
            // Call LongTimer system
            LongTimerRun1SecSystem();
            // Call it again in 1 second
            LongTimerCounter += T1_SEC;
         }
      #endif
   }
}


/******************************************************************************
* Name      : StopTimer                                                       *
* Input     : Timer ID                                                        *
*-----------------------------------------------------------------------------*
* Description: Stop a timer                                                   *
******************************************************************************/
uint8 StopTimer( TimerIdentifier TimerId)
{
   TimerIdentifier bActualTimer;

   if(TimerId >= NUMBER_OF_TIMERS)
   {
      Error_RunTimeError(ERROR_MAILTIMER__STOPTIMER_INVALID_ID);
      return 1; //Added for improved debugging
   }

   #ifdef MODULE_TEST
     if( ModTestExpStopTimerEnabled() && ModTestIsSource(CurrentTask) )
     {
       ModTestStopTimer( CurrentTask, TimerId );
       return;
     }
   #endif

   if (TimerArr[TimerId].bNextTimer != TimerId)                 // if timer is running
   {
//      #ifdef TIMER_DEBUG
         debug_bNumberOfTimers--;
//      #endif

      bActualTimer = NUMBER_OF_TIMERS;  // Start at the header

      while(TimerArr[bActualTimer].bNextTimer != TimerId)       // find timer in queue
      {
         bActualTimer = TimerArr[bActualTimer].bNextTimer;
      }

      TimerArr[bActualTimer].bNextTimer = TimerArr[TimerId].bNextTimer; // Remove timer from queue

      TimerArr[TimerId].bNextTimer = TimerId;                   // mark timer as not used

      return 0; // timer found and stopped
   }
   return 1; // timer not running, nothing to do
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
      Error_RunTimeError(ERROR_MAILTIMER__STARTTIMER_INVALID_ID);
      return; //Added for improved debugging
   }

   // Check timer value
   if(Time == 0)
   {
      Error_RunTimeError(ERROR_MAILTIMER__STARTTIMER_VALUE_ZERO);
      return; //Added for improved debugging
   }

   #ifdef MODULE_TEST
     if( ModTestExpStartTimerEnabled() && ModTestIsSource(CurrentTask) )
     {
       ModTestStartTimer( CurrentTask, TimerId, Time );
       return;
     }
   #endif

   StopTimer(TimerId);   // check if timer must be removed from queue

      debug_bNumberOfTimers++;
   #ifdef TIMER_DEBUG
      if(debug_bNumberOfTimers > debug_bMaxNumberOfTimers)
      {
         debug_bMaxNumberOfTimers = debug_bNumberOfTimers;
         // Store value in EEPROM
         EepromWrite(EEPROM_MAX_NUMBER_OF_TIMERS, sizeof(debug_bMaxNumberOfTimers), &debug_bMaxNumberOfTimers);
      }
      // Check max value in timer
      if(Time > debug_w16MaxTime)
      {
         debug_w16MaxTime = Time;
         // Store value in EEPROM
         EepromWrite(EEPROM_MAX_TIME_VALUE, sizeof(debug_w16MaxTime), (uint8*) (&debug_w16MaxTime));
      }
   #endif

   TimerArr[TimerId].w16TimeOutTime = (uint16)(Time + FreeRunCounter + MailTimerTick); // Mail timer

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

#ifdef TIMER_HIGH_RESOLUTION_ENABLED
#error *************** TESTERROR, file: ./Modules/Kernel/TIMER/timer.c, line: 479
   /****************************************************************************
   *  FUNCTION: Timer_GetDeltaTime
   *
   *  INPUTS  : u16Time, Snapshot of FreeRunCounter
   *  OUTPUTS : none
   *  RETURNS : none
   *
   *  DESCRIPTION: Returns the number of ticks since the snapshout u32Time
   *
   *  Usage:
   *               u32Time = Timer_GetTimeNow();
   *               -- Some time Later --
   *               u32DeltaTime = Timer_GetDeltaTime( u32Time )
   ****************************************************************************/
   uint32 Timer_GetDeltaTime(uint32 u32Time)
   {
     uint32 CurrentTime = (uint32)((FreeRunCounter + MailTimerTick)*TIMER__MAIL_TIMER_DIVIDER + MailTimerDivideCounter);

     // Check for a time wrap
     if ( u32Time <= CurrentTime )
     {
       return((uint32) (CurrentTime - u32Time));
     }
     else
     {
       return((uint32) (CurrentTime + (MAX_COUNTER_VALUE - u32Time)));
     }
   }
   /*******************************************************************************
   *  FUNCTION: Timer_GetDeltaTime
   *
   *  INPUTS  : none
   *  OUTPUTS : none
   *  RETURNS : Current Time
   *
   *  DESCRIPTION:
   *******************************************************************************/
   uint32 Timer_GetTimeNow(void)
   {
     return((FreeRunCounter + MailTimerTick)*TIMER__MAIL_TIMER_DIVIDER + MailTimerDivideCounter);
   }
#else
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
#endif


#ifndef FUNCTION_TIMER_SUPPORT
/****************************************************************************
*  FUNCTION: TimerInterrupt
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION:  Main Kernel Timer interrupt handler
****************************************************************************/

INTERRUPT_FUNC(TimerInterrupt,TIMERINTERRUPT_VECTOR)
{
  /*--- TaskIdentifier OrgCurrentTask = CurrentTask; ---*/
  /*--- CurrentTask = TIMER_INTERRUPT_TASK; ---*/
  /*--- EnableNestingInterrupt(); ---*/

  // Update Ticks
  ++MailTimerTick;
  ++TimerIntCounter;

  /*--- CurrentTask = OrgCurrentTask; ---*/
  // Acknowledge Interrupt
  #ifndef NO_HW
    #ifndef PCCOMPILE
      // Let's handle this portability issue in ProjCfg using this macro:
      /*--- #ifndef ACKNOWLEDGE_TIMER_INTERRUPT ---*/
        /*--- #error ACKNOWLEDGE_TIMER_INTERRUPT not defined! ---*/
        // Copy this to your ProjCfg if you're on an IAR toolchain:
        // TIMER_RESET_INT_REG = CLR_KERNEL_TIMER_INT;
      /*--- #endif ---*/
      /*--- ACKNOWLEDGE_TIMER_INTERRUPT; ---*/
      ACK_TIMER_INT;
    #endif
  #endif
}


/*****************************************************************************
* Name      : RunFunctionTimerSystem                                         *
*----------------------------------------------------------------------------*
* Description: Driver for the functiontimersystem inside the Operating System*
*   This function should be called by interrupt every [1] ms                 *
*****************************************************************************/
#ifdef PCCOMPILE
void RunFunctionTimerSystem(void)
{
  MailTimerTick++;
}
#endif

#else  // FUNCTION_TIMER_SUPPORT

/****************************************************************************
*  FUNCTION: TimerInterrupt
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION:  Main Kernel Timer interrupt handler
****************************************************************************/
INTERRUPT_FUNC(TimerInterrupt,TIMERINTERRUPT_VECTOR)
{
   TaskIdentifier OrgCurrentTask = CurrentTask;
   CurrentTask = TIMER_INTERRUPT_TASK;
   // Macro for enabling nesting
   ENABLE_NESTING__TIMER_INTERRUPT;

   {
      uint8 i;

      // Check if FunctionTimer's have timed out
      for(i=0;i<TIMER__NUMBER_OF_FUNCTION_TIMERS;i++)
      {
         // Move into register
         register FunctionTimerArrType* FunctionTimerPtr = &FuncTimerArr[i];

         // Check if timer is active
         if(FunctionTimerPtr->TimerMode != TIMER__INACTIVE_TIMER)
         {
            // Check if timer has timed out
            if((--FunctionTimerPtr->Counter) == 0)
            {
               // Reload timer if continuous mode
               if(FunctionTimerPtr->TimerMode == TIMER__CONTINUOUS_MODE)
               {
                  FunctionTimerPtr->Counter = FunctionTimerPtr->ReloadValue;
               }
               else
               {
                  FunctionTimerPtr->TimerMode = TIMER__INACTIVE_TIMER;
               }

               // Call function
               FunctionTimerDefinitionTable[i].CallBackFunc(FunctionTimerDefinitionTable[i].Instance);
            }
         }
      }
   }

   // Enable
   EnableNestingInterrupt();

   // Update Timer interrupt counter
   TimerIntCounter++;

   #if (TIMER__MAIL_TIMER_DIVIDER>1)
   //#if TIMER__NUMBER_OF_FUNCTION_TIMERS
   // Check if MailTimer system shall be triggered
   if(++MailTimerDivideCounter >= TIMER__MAIL_TIMER_DIVIDER )
   {
      // Update MailTimerTick
      MailTimerTick++;
      // Reset TimerIntCounter
      MailTimerDivideCounter = 0;
   }
   #else
#error *************** TESTERROR, file: ./Modules/Kernel/TIMER/timer.c, line: 684
      // Update MailTimerTick
      MailTimerTick++;
   #endif

   // Acknowledge Interrupt
   CurrentTask = OrgCurrentTask;
   ACK_TIMER_INT;
}

#ifdef PCCOMPILE
void RunFunctionTimerSystem(void)
{
  uint8 i;
  for (i=0;i<TIMER__MAIL_TIMER_DIVIDER;i++)
  {
    TimerInterrupt();
  }
}
#endif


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
      Error_RunTimeError(ERROR_FUNCTIMER__STOPTIMER_INVALID_ID);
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
      Error_RunTimeError(ERROR_FUNCTIMER__STARTTIMER_INVALID_ID);
      return; //Added for improved debugging
   }

   // Check Time value
   if(Time == 0)
   {
      Error_RunTimeError(ERROR_FUNCTIMER__STARTTIMER_VALUE_ZERO);
      return; //Added for improved debugging
   }

   // Set initial counter
   FuncTimerArr[FuncTimerId].Counter     = Time;
   // Set Reload value
   FuncTimerArr[FuncTimerId].ReloadValue = Time;
   // Activate Timer
   FuncTimerArr[FuncTimerId].TimerMode  = TimerMode;
}


#endif



/***************************************************************************\
* End of Module
\***************************************************************************/



