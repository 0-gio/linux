/****************************************************************************
*  Program/module: <TIMERDEF.C>                                             *
*  Description:                                                             *
*                                                                           *
*  Programmer: FM                                                           *
*  Created: <DATE>  <TIME>                                                  *
*  Last update: 030225 14:55:31                                             *
*                                                                           *
*  All rights reserved RTX Telecom A/S, no copy/reuse allowed unless        *
*  written premission.                                                      *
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
*****************************************************************************
 
$Author:   lhj  $
$Date:   31 Oct 2005 19:58:14  $
$Revision:   1.6  $
$Modtime:   31 Oct 2005 19:57:52  $

*/

/****************************************************************************
*                              Include files                                *
****************************************************************************/
// Mandatory includes
#include <rtxdef.h>
#include <projcfg.h>

// Kernel
#include <kernel.h>



/****************************************************************************
*                             Macro definitions                             *
****************************************************************************/


/****************************************************************************
*                                Enumerations                               *
****************************************************************************/


/****************************************************************************
*                              Type definitions                             *
****************************************************************************/


/****************************************************************************
*                              Global variables                             *
****************************************************************************/


/****************************************************************************
*                              Local variables                              *
****************************************************************************/


/****************************************************************************
*                            Function prototypes                            *
****************************************************************************/


/****************************************************************************
*                               Implementation                              *
****************************************************************************/
const MailTimerType MailTimerDefinitionTable[NUMBER_OF_TIMERS+1] =
{
   // Protocol timers.
   { FP_CCF_TASK,     FP_TIMEOUT_RSSI_SCAN,  0         },             // RSSI_SCAN_TIMER
   { FP_CCF_TASK,     TIMEOUT,        0                },             // DUMMY_BEARER_TIMER
   { FP_CCF_TASK,     FP_TIMEOUT_USA_MOVE_DUMMY, 0     },             // DUMMY_BEARER_USA_DECT_TIMER
   { FP_CCF_TASK,     FP_TIMEOUT_HANDOVER_REQUESTED, 0 },             // HANDOVER_REQUESTED_TIMER_0
   { FP_CCF_TASK,     FP_TIMEOUT_HANDOVER_REQUESTED, 1 },             // HANDOVER_REQUESTED_TIMER_1
   { FP_CCF_TASK,     FP_TIMEOUT_HANDOVER_REQUESTED, 2 },             // HANDOVER_REQUESTED_TIMER_2
   { FP_CCF_TASK,     FP_TIMEOUT_HANDOVER_REQUESTED, 3 },             // HANDOVER_REQUESTED_TIMER_3
   { FP_CCF_TASK,     FP_TIMEOUT_HANDOVER_REQUESTED, 4 },             // HANDOVER_REQUESTED_TIMER_4
   { FP_CCF_TASK,     FP_TIMEOUT_HANDOVER_REQUESTED, 5 },             // HANDOVER_REQUESTED_TIMER_5
   { FP_CCF_TASK,     FP_TIMEOUT_HANDOVER_REQUESTED, 6 },             // HANDOVER_REQUESTED_TIMER_6
#ifdef AVM_STUB_DEBUG
   { FP_CCF_TASK,     STUB_ALIVE_TIMEOUT, 0 },                    // STUB_ALIVE_TIMER
#endif
#if defined(USE_PCM_STATUS)
   { PCM_TASK,        PCM_STATUS_TIMEOUT, 0 },                    // PCM_STATUS_TIMER
#endif
#if defined(USE_DTMF_GEN) 
   { PCM_TASK,        PCM_DTMF_TIMEOUT, 0 },                      // PCM_DTMF_TIMER
#endif
};

#ifdef FUNCTION_TIMER_SUPPORT 
  extern void StopFunctionTimer(FunctionTimerIdentifier FuncTimerId);
  extern void LiDrvFnTimer_TimeOut(FunctionTimerIdentifier FuncTimerId);
#ifndef AVM_STUB
  extern void CoTimeClockTask(FunctionTimerIdentifier FuncTimerId);
  extern void KeyboardFuncTimer(FunctionTimerIdentifier FuncTimerId);
#endif
//  extern void TamG723FuncTimer(FunctionTimerIdentifier FuncTimerId);

  const FunctionTimerCallBackType FunctionTimerDefinitionTable[TIMER__NUMBER_OF_FUNCTION_TIMERS] =
  {
    { StopFunctionTimer    , 0 },  // THIS IS A REQUIRED DUMMY ENTRY, OTHERWISE THE SYSTEM WRITES TO ADDR 0x00 IN MEM !?
#if defined(USE_LINEINTF)
    { LiDrvFnTimer_TimeOut, 0 },   // LIDRV_FN_TIMER_0
#else
    { NULL, 0 },   // LIDRV_FN_TIMER_0
#endif
#ifndef AVM_STUB
    { CoTimeClockTask, 0 },        // SOFTWARE_RTC_TIMER
    { KeyboardFuncTimer, 0},
#endif
//    { TamG723FuncTimer, 0 },       // TAM_G723_FN_TIMER
  };
#endif
