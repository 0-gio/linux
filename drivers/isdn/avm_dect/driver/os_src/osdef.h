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
#include "driver/os_src/projcfg.h"

/****************************************************************************
*                             Macro definitions                             *
*****************************************************************************/

#define FUNCTION_TIMER_SUPPORT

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
  PCM_TASK,
  PCM_TASK_REMOTE,            /* NOTE: must be defined mirrored in remote osdef.h */
  NUMBER_OF_TASKS,

  TIMER_INTERRUPT_TASK,
  MAC_INTERRUPT_TASK,
  TESTBUS_INTERRUPT_TASK,
  DSP_INTERRUPT_TASK,
  NULL_TASK,
  NUMBER_OF_TASKS_X,
  NO_TASK=0xff
} ENUM8(TaskIdentifier);

#define RECEIVER_NOT_DEFINED_TASK PCM_TASK

/******************************************************************************
* Definitions of the identifiers for the different timers in the system.      *
******************************************************************************/
typedef enum {
  // Protocol timers
  RSSI_SCAN_TIMER,
  DUMMY_BEARER_TIMER,
  DUMMY_BEARER_USA_DECT_TIMER,
#if defined(USE_PCM_STATUS)
  PCM_STATUS_TIMER,
#endif
  FP_DLC_TIMER_0,
  FP_DLC_TIMER_1,
  FP_DLC_TIMER_2,
  FP_DLC_TIMER_3,
  FP_DLC_TIMER_4,
  FP_DLC_TIMER_5,
  FP_DLC_TIMER_6,
  FP_LCE_TIMER_0,
  FP_LCE_TIMER_1,
  FP_LCE_TIMER_2,
  FP_LCE_TIMER_3,
  FP_LCE_TIMER_4,
  FP_LCE_TIMER_5,
  FP_LCE_TIMER_6,
  FP_DLC_RESOLVER_TIMER_0,
  FP_DLC_RESOLVER_TIMER_1,
  FP_DLC_RESOLVER_TIMER_2,
  FP_DLC_RESOLVER_TIMER_3,
  FP_DLC_RESOLVER_TIMER_4,
  FP_DLC_RESOLVER_TIMER_5,
  FP_DLC_RESOLVER_TIMER_6,
  FP_CC_TIMER_0,
  FP_CC_TIMER_1,
  FP_CC_TIMER_2,
  FP_CC_TIMER_3,
  FP_CC_TIMER_4,
  FP_CC_TIMER_5,
  FP_CC_TIMER_6,
  FP_CC_TIMER_CC06_0,
  FP_CC_TIMER_CC06_1,
  FP_CC_TIMER_CC06_2,
  FP_CC_TIMER_CC06_3,
  FP_CC_TIMER_CC06_4,
  FP_CC_TIMER_CC06_5,
  FP_CC_TIMER_CC06_6,
  FP_CC_TIMER_CC07_0,
  FP_CC_TIMER_CC07_1,
  FP_CC_TIMER_CC07_2,
  FP_CC_TIMER_CC07_3,
  FP_CC_TIMER_CC07_4,
  FP_CC_TIMER_CC07_5,
  FP_CC_TIMER_CC07_6,
  FP_MM_TIMER_0_0,
  FP_MM_TIMER_1_0,
  FP_MM_TIMER_2_0,
  FP_MM_TIMER_3_0,
  FP_MM_TIMER_4_0,
  FP_MM_TIMER_5_0,
  FP_MM_TIMER_6_0,
  FP_MM_TIMER_0_1,
  FP_MM_TIMER_1_1,
  FP_MM_TIMER_2_1,
  FP_MM_TIMER_3_1,
  FP_MM_TIMER_4_1,
  FP_MM_TIMER_5_1,
  FP_MM_TIMER_6_1,

  LI_S_TIMER_0,

  SW_STATE_TIMER,
  SW_AUTORING_TIMER,
  SW_REGMODE_TIMER,

  KEYBOARD_TIMER,
//  CLIP_DATA_TIMER_0,
//  CLIP_STATE_TIMER_0,
//  CLIP_IMP_TIMER_0,

//  TAMDRV_TIMER,

  FP_APP_OP_CB_TIMER,
  FP_APP_OP_VACID_SILENCE_TIMER,
  FP_APP_OP_RETRY_TIMER,
  FP_APP_OP_INT_RING_TIMER,
  FP_APP_OP_CADENCE_FILTER_TIMER,
  OPER_ABORT_CALL_BACK_TIMER,
  OPER_RETRY_TAM_TIMER,
  FP_APP_SP_KEY_TIMER,
  FP_APP_RING_CANDENCE_TIMER,
//  FP_APP_TAM_OFF_HOOK_TIMER,
  FP_APP_ENROLLMENT_TIMER,
//  FP_APP_TAM_OGM_DELETE_TIMER,
  FP_APP_SP_BUSY_TONE_TIMER,
  FP_APP_SP_PAGE_ALL_TIMER,
  FP_APP_SP_TEST_TIMER,
//  FP_APP_TAM_DEL_ALL_VALID_TIMER,
//  FP_APP_TAM_ICM_REC_DISCARD_TIMER,
//  FP_APP_TAM_ICM_REC_DURATION_TIMER,
//  FP_APP_TAM_OGM_REC_DURATION_TIMER,
//  FP_APP_TAM_SILENCE_ON_TIMER,
//  FP_APP_TAM_OGM_REC_READYTONE_TIMER,
//  FP_APP_TAM_ICM_REC_OPEN_RETRY_TIMER,
  LIMAP_DELAY_CONF_TONE_TIMER,
//  FP_APP_TAM_FLASHFULL_POLL_TIMER,

  FP_CHARGER_TIMER,

  LED_TIMER,
  PROD_TEST_PROTOCOL_ACK_TIMER,
  PROD_TEST_PROTOCOL_ALIVE_TIMER,
  PROD_TEST_AUTO_FREQ_ADJ_TIMER,
  PROD_TEST_RX_BURST_TIMER,

  SIGNAL_TIMER_0,    // signal-detect timers (must be placed together in this order)
  SIGNAL_TIMER_1,
  SIGNAL_TIMER_2,
  SIGNAL_TIMER_3,
  SIGNAL_TIMER_4,
  SIGNAL_TIMER_5,

  //FP_AUDIO_TASK_TIMER,

  SMS_CTRL_TIMER,
  SMS_DLL_TIMER,
  SMS_TL_TIMER,
  FSK_RECEIVE_TIMER,
  SMS_DLL2_TIMER,
  SMS_DLL2_INTERPACKET_TIMER,
  SMS_TL2_TIMER,

  SMSSTORAGE_SENDQUEUE_TIMER,
  SMSSTORAGE_TIME_SLICE_TIMER,
  SMSPP2FP_BROADCAST_TIMER,
  SMSPP2FP_SMS_DEMO_TIMER,

  UI_ENROLLMENT_TIMER,
  RFPI_REQ_TIMER,
  USERINTERFACETIMER,
  PP_API_POWEROFF_TIMER,

  BSMMI_TASK_TIMER,

  FP_PAGE_CANDENCE_TIMER,
  SW_TIMER,
  BASEAPP_TIMER,

  // Start Insert timer-identifiers here.
  PROTOCOLMAP_CODEC_CHANGE_TIMER_01_0,
  PROTOCOLMAP_CODEC_CHANGE_TIMER_01_1,
  PROTOCOLMAP_CODEC_CHANGE_TIMER_01_2,
  PROTOCOLMAP_CODEC_CHANGE_TIMER_01_3,
  PROTOCOLMAP_CODEC_CHANGE_TIMER_01_4,
  PROTOCOLMAP_CODEC_CHANGE_TIMER_01_5,
  PROTOCOLMAP_CODEC_CHANGE_TIMER_01_6,
  // Stop Insert timer-identifiers here.
  
  PCMLINK_UPDATE_TIMER,
  NUMBER_OF_TIMERS,
  NO_TIMER
  //NULL_TIMER
} ENUM8(TimerIdentifier);


typedef enum
{
  TEST_TIMER,

  LIDRV_FN_TIMER_0,
#ifndef AVM_STUB
  SOFTWARE_RTC_TIMER,
#ifndef AVM_PLUG
  KEYBOARD_FN_TIMER,
#endif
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

#endif

