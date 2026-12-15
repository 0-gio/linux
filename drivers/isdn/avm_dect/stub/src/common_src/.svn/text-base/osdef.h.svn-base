/****************************************************************************
*  Program/module: OSDEF.H                                                  *
*  Description:                                                             *
*                                                                           *
*  Programmer: FM                                                           *
*  Created: <DATE>  <TIME>                                                  *
*  Last update: 030717 13:38:44                                             *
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
$Date:   31 Oct 2005 19:58:20  $
$Revision:   1.7  $
*/

#ifndef __OSDEF_H
#define __OSDEF_H
/****************************************************************************
*                              Include files                                *
****************************************************************************/
#include <projcfg.h>

/****************************************************************************
*                             Macro definitions                             *
*****************************************************************************/

/*--- #define FUNCTION_TIMER_SUPPORT ---*/

#ifdef FUNCTION_TIMER_SUPPORT
#define TIMER__MAIL_TIMER_DIVIDER 10
#else
#define TIMER__MAIL_TIMER_DIVIDER 1
#endif


/****************************************************************************
* 
* 428: KERNEL_TICK = T * f - 1 : f = 115.2kHz or 1152kHz, depends on CLK_CTRL
* 
*****************************************************************************/ 
// if 1.152 MHz used
#define KERNEL_TICK ((11520/2/TIMER__MAIL_TIMER_DIVIDER) -1  ) /* TIMER1: M=KERNEL_TICK N=KERNEL_TICK ~ 10 ms or 1ms tick */
// if 115.2 KHz used
//#define KERNEL_TICK ((1152/2/TIMER__MAIL_TIMER_DIVIDER) -1  ) /* TIMER1: M=KERNEL_TICK N=KERNEL_TICK ~ 10 ms or 1ms tick */


// Function timers
#define F1_MS      1
#define F10_MS     10
#define F50_MS     50
#define F100_MS    100

/****************************************************************************
*                                Enumerations                               *
****************************************************************************/


/****************************************************************************
*                              Type definitions                             *
****************************************************************************/

/****************************************************************************
* Definitions of the identifiers for the different tasks in the system.     *
****************************************************************************/
typedef enum {
  // Insert task-identifiers here.
  TB_HANDLE_TASK=0x00,          /* MUST NOT BE MOVED, LHJ */
  AUTH_TASK,          //0x01
  FP_CCF_TASK,        //0x02
  FP_DLC_LCE_TASK,    //0x03
  FP_CC_TASK,         //0x04
  FP_MM_TASK,         //0x05
  BASECTRL_TASK,      //0x06
  CHARGER_TASK,       //0x07
  ERROR_TASK,         //0x08
  LINETASK,           //0x09
  KEYBOARD_TASK,      //0x0A
  CLIPTASK,           //0x0B
  SIGDETECTASK,       //0x0C
  BSMMI_TASK,         //0x0D
  LED_TASK,           //0x0E
  LINEMAPTASK,        //0x0F
  PROTOCOLMAPTASK,    //0x10
  MOD_TEST_TASK,      //0x11
  FP_CHARGER_TASK,    //0x12
  OPERATOR_TASK,      //0x13
  UI_TASK,            //0x14
  PROD_TEST_TASK,     //0x15
  SPKPH_TASK,         //0x16
  FP_AUDIO_TASK,      //0x17
  SMS_CTRL_TASK,      //0x18
  FSK_DRV_TASK,       //0x19
  SMS_TL_TASK,        //0x1A
  SMS_DLL_TASK,       //0x1B
  SMS_TL2_TASK,       //0x1C
  SMS_DLL2_TASK,      //0x1D
  SMSSTORAGETASK,     //0x1E
  SMSPP2FPTASK,       //0x1F

  PCCON_TASK, 
  PAGE_TASK,
  PCM_TASK_REMOTE,            /* NOTE: must be defined mirrored in remote osdef.h */ 
  PCM_TASK,                  
  NUMBER_OF_TASKS,           


  TIMER_INTERRUPT_TASK,      
  MAC_INTERRUPT_TASK,        
  TESTBUS_INTERRUPT_TASK,    
  DSP_INTERRUPT_TASK,        
  NULL_TASK,
  NO_TASK=0xff
} ENUM8(TaskIdentifier);

#define RECEIVER_NOT_DEFINED_TASK PCM_TASK

/******************************************************************************
* Definitions of the identifiers for the different timers in the system.      *
******************************************************************************/
typedef enum {
  // Protocol timers                       /* NOTE: used as index in MailTimerDefinitionTable */ 
  RSSI_SCAN_TIMER,
  DUMMY_BEARER_TIMER,
  DUMMY_BEARER_USA_DECT_TIMER,
  HANDOVER_REQUESTED_TIMER_0,
  HANDOVER_REQUESTED_TIMER_1,
  HANDOVER_REQUESTED_TIMER_2,
  HANDOVER_REQUESTED_TIMER_3,
  HANDOVER_REQUESTED_TIMER_4,
  HANDOVER_REQUESTED_TIMER_5,
  HANDOVER_REQUESTED_TIMER_6,
#ifdef AVM_STUB_DEBUG
  STUB_ALIVE_TIMER,
#endif
#if defined(USE_PCM_STATUS)
  PCM_STATUS_TIMER,
#endif
#if defined(USE_DTMF_GEN)
  PCM_DTMF_TIMER,
#endif
  // Start Insert timer-identifiers here.
  // Stop Insert timer-identifiers here.
  NUMBER_OF_TIMERS,
  NO_TIMER
  //NULL_TIMER
} ENUM8(TimerIdentifier);


/* MSJTAG not used !

typedef enum {
  NUMBER_OF_HRES_TIMERS
} ENUM8(Enum_HighResTimerIdType); typedef uint8 HighResTimerIdType;
*/

typedef enum
{
  TEST_TIMER,

  LIDRV_FN_TIMER_0,
#ifndef AVM_STUB
  SOFTWARE_RTC_TIMER,
  KEYBOARD_FN_TIMER,
#endif
//  TAM_G723_FN_TIMER,

  TIMER__NUMBER_OF_FUNCTION_TIMERS

} ENUM8(FunctionTimerIdentifier);


/****************************************************************************
*                              Global variables                             *
****************************************************************************/

/****************************************************************************
*                            Function prototypes                            *
****************************************************************************/

extern void IdleTimerFunction(void);
void check_phase_info_reg( void );

/* Public variables **********************************************************/

#endif

