/****************************************************************************
*  Program/module: OSDEF.C                                                  *
*  Description:                                                             *
*                                                                           *
*  Programmer: FM                                                           *
*  Created: <DATE>  <TIME>                                                  *
*  Last update: 030213 13:23:18                                             *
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

$Author:   JMO  $ 
$Date:   19 Aug 2004 10:34:30  $
$Revision:   1.12  $
*
*/

/****************************************************************************
*                              Include files                                *
****************************************************************************/
// Mandatory includes
#include <rtxdef.h>
#include <projcfg.h>
#include <portdef.h>
#include <osdef.h>
#include <dspcfg.h>
#include <serial.h>

// Kernel
#include <kernel.h>


// Interfaces
#include <busmail.h>
#include <eeprom.h>
/* #include <Modules\Interfaces\DRIVERS\DSP\idspfp.h> */
#include <ipcm.h>
#if defined (SC14488) || defined (SC14441)
#include <dsp_dat.h>
#endif

#include <stdio.h>
#include <string.h>


#if defined(RTX_EAI_SUPPORT) || defined(AVM_STUB_DEBUG)
  #include <IRtxEai.h>
#endif
/****************************************************************************
*                             Macro definitions                             *
****************************************************************************/
#define DECLARE_TASK( ti, t ) extern void ti( void); extern void t( uint8* MailPtr, uint16 MailLength);
#define INSTANCIATE_TASK( tid, ti, t ) { tid, ti, t }

/****************************************************************************
*                                Enumerations                               *
****************************************************************************/

/****************************************************************************
*                              Type definitions                             *
****************************************************************************/
/****************************************************************************
*                              Global variables                             *
****************************************************************************/

#if !defined(AVM_STUB)
DECLARE_TASK( TbHandleTaskInit,           TbHandleTask        )
#endif
DECLARE_TASK( os_x_NoReceiverTaskInit,    os_x_NoReceiverTask )

// New protocol tasks.
#ifndef AVM_STUB
DECLARE_TASK( FpCcTaskInit,               FpCcTask            )
DECLARE_TASK( FpLcTaskInit,               FpLcTask            )
DECLARE_TASK( FpMmTaskInit,               FpMmTask            )
DECLARE_TASK( AuthTaskInit,               AuthTask            )
#endif
DECLARE_TASK( FpCcfTaskInit,              FpCcfTask           )
#ifndef AVM_STUB
DECLARE_TASK( SwitchCtrlTaskInit,         SwitchCtrlTask      )
#endif
DECLARE_TASK( KeyboardTaskInit,           KeyboardTask        )
DECLARE_TASK( Led_TaskInit,               Led_Task            )
#if defined(USE_LINEINTF)
DECLARE_TASK( LineTaskInit,               LineTask            )
DECLARE_TASK( ClipTaskInit,               ClipTask            )
DECLARE_TASK( SigDetecTaskInit,           SigDetecTask        )
#endif
#ifndef AVM_STUB
DECLARE_TASK( BsMmiTaskInit,              BsMmiTask     );
#endif

// Add New basic tasks here.
#ifndef AVM_STUB
DECLARE_TASK( PageTaskInit, PageTask );
//DECLARE_TASK( FpAudiotaskInit,            FpAudioTask         )
//DECLARE_TASK( PhbTaskInit,                PhbTask             )
DECLARE_TASK( LineMapTaskInit,            LineMapTask         )
DECLARE_TASK( ProtocolMapTaskInit,        ProtocolMapTask     )
// Add New Costumer tasks here.
#endif
#if defined(USE_CHARGER)
DECLARE_TASK( FpChargerTaskInit,          FpChargerTask       )
#endif

#ifndef AVM_STUB
DECLARE_TASK( FpUIInit,                   FpUI                )
#endif
DECLARE_TASK( SpeakerPhoneInit,           SpeakerPhone        )
#ifndef AVM_STUB
DECLARE_TASK( OperatorInit,               Operator            )
#endif

#ifdef PROJCFG_SMS_INCLUDED
DECLARE_TASK( SmsStorageTaskInit,         SmsStorageTask      )
DECLARE_TASK( SmsCtrlTaskInit,            SmsCtrlTask         )
DECLARE_TASK( SmsTlTaskInit,              SmsTlTask           )
DECLARE_TASK( SmsDllTaskInit,             SmsDllTask          )  
DECLARE_TASK( SmsTl2TaskInit,             SmsTl2Task          )   
DECLARE_TASK( SmsDll2TaskInit,            SmsDll2Task         )
DECLARE_TASK( FskDrvTaskInit,             FskDrvTask          )
//DECLARE_TASK( SmsPP2FPTaskInit,           SmsPP2FPTask        )
#endif
DECLARE_TASK( pcm_TaskInit,   pcm_Task )

#ifdef MODULE_TEST
DECLARE_TASK( ModTestTaskInit,            ModTestTask         )
#endif

#ifdef PCCOMPILE
DECLARE_TASK( FpPcConTaskInit,            FpPcConTask         )
#endif

#ifdef AVM_PRODTEST
DECLARE_TASK( ProdTestTaskInit,           ProdTestTask        )
#endif

//------------------------------------------------------------------------------
//Define tasks
//------------------------------------------------------------------------------

const ActiveTaskType TaskDefinitionTable[] =
{
  //----------------------------------------------------------------------------
  //                TASK NAME                   TASK INIT.-PROCEDURE       TASK PROCEDURE
  //----------------------------------------------------------------------------
  INSTANCIATE_TASK( FP_CCF_TASK,                FpCcfTaskInit,             FpCcfTask            ),
#ifdef AVM_PRODTEST
  INSTANCIATE_TASK( PROD_TEST_TASK,             ProdTestTaskInit,           ProdTestTask),
#endif
  INSTANCIATE_TASK( PCM_TASK,                   pcm_TaskInit,               pcm_Task ),
  INSTANCIATE_TASK( NULL_TASK,                  NULL,                      NULL                 )
};

/****************************************************************************
*                              Local variables                              *
****************************************************************************/
#define MAX_PATCH_CODE_SIZE 384
uint16 crc=0;

#if defined(USE_LED)
uint8 InUseLedCounter;
uint8 InUseLedSemaphor;
#endif

extern uint8 LiStatus;


#define IN_USE_LED_POLL_TIMEOUT_VALUE 10


#ifdef FP_REG_KEY_ENABLED
  #define REG_KEY_LONG_TIME 200 // = 2 sec   : Timer 1
  #define REG_KEY_REACTIVATE_TIME 100 // = 1 sec   : Timer 2
  
  typedef enum {
    KEY_STATE_IDLE,
    KEY_STATE_PRESS,        
    KEY_STATE_LONG_PRESS,
    KEY_STATE_PAUSE
  } ENUM8(KeyStatesType);

  uint8 RegKeyState = KEY_STATE_IDLE;
  uint8 RegKeyCounter=0;
#endif

/****************************************************************************
*                            Function prototypes                            *
****************************************************************************/

/****************************************************************************
*                               Implementation                              *
****************************************************************************/
#if defined(CHECK_PHASE_INFO_REG)

#define CNT_PHASE_UNLOCKED    0

uint16 phase_info_reg_0 = ( uint16 )-1;
uint16 check_phase_info_reg_active = 0;

#if !defined(NDEBUG)
typedef struct 
{
    uint16 phase_info_reg_0;
    uint16 phase_info_reg;
    uint32 tick; 
} phase_info_dev_t; 

#if ( CNT_PHASE_UNLOCKED > 0 )
phase_info_dev_t g_phase_info_dev[CNT_PHASE_UNLOCKED];
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#ifdef undef
static void uitoa (unsigned int ui, char * buf, int base) {
	const char *	CHARS = "0123456789ABCDEF";
	char		buffer[32];
	int		i = 0;

	do {
		buffer[i++] = ui % base;
		ui /= base;
	} while ((i < 32) && (0 != ui));
	do {
		*buf++ = CHARS[ (int) buffer[--i] ];
	} while (i);
	*buf = (char) 0;
} /* uitoa */
#endif // undef
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#if ( CNT_PHASE_UNLOCKED > 0 )
static uint32 get_tick32( void )
{
#if defined(USE_FREE_RUN_COUNTER_32)
    return (( uint32 ) FreeRunCounter ) | ( ( uint32 ) FreeRunCounterHigh << 16 );
#else
    return ( uint32 ) FreeRunCounter;
#endif
}
#endif // ( CNT_PHASE_UNLOCKED > 0 )
#endif
/*-------------------------------------------------------------------------------------*\
 * after n times stable phase -> if m time failed -> error 
\*-------------------------------------------------------------------------------------*/
void check_phase_info_reg( void )
{
    static uint16 cnt = 0;
    uint16 phase_info_reg;

    if ( check_phase_info_reg_active )
    {  
#if defined (SC14434)
        phase_info_reg = PHASE_INFO_REG; 
#elif defined(SC14480) || defined(SC14488) || defined (SC14441)
        phase_info_reg = DspRegBank1->DSP_PHASE_INFO_REG;
#else
#error SiTel Chip not handled
#endif
        if ( phase_info_reg_0 != phase_info_reg )
        {
#if defined(USE_PCM_STATUS)
            g_pcm_status.phase_info = phase_info_reg;
#endif
#if !defined(NDEBUG) 
#ifdef undef
            {
                char buf[0x30];

                strcpy( buf, " PHASE_INFO_REG changed: " );
                uitoa ( get_tick32( ), &buf[strlen(buf)], 10 );
                strcat( buf, " " );
                uitoa ( phase_info_reg_0, &buf[strlen(buf)], 10 );
                strcat( buf, " " );
                uitoa ( phase_info_reg, &buf[strlen(buf)], 10 );
                strcat( buf, "\n" );
                RtxEaiPrintf(buf );
            }
#endif
#if ( CNT_PHASE_UNLOCKED > 0 ) 
            g_phase_info_dev[cnt].phase_info_reg_0 = phase_info_reg_0;
            g_phase_info_dev[cnt].phase_info_reg = phase_info_reg;
            g_phase_info_dev[cnt].tick = get_tick32( );
#endif
#if defined(USE_PCM_STATUS)
            g_pcm_status.n_phase_info_errors++;
#if defined (SC14434)
            g_pcm_status.phase_info = PHASE_INFO_REG; 
#elif defined(SC14480) || defined(SC14488) || defined (SC14441)
            g_pcm_status.phase_info = DspRegBank1->DSP_PHASE_INFO_REG;
#else
            #error SiTel Chip not handled
#endif
#endif
#endif
            cnt++;
            phase_info_reg_0 = phase_info_reg;
            if (( CNT_PHASE_UNLOCKED && ( cnt & ~CNT_PHASE_UNLOCKED ) == 0 ))
            {
                cnt = 0;
#if !defined(AVM_STUB_DEBUG)  
#ifdef undef
                Error_RunTimeError( ERROR_PHASE_INFO_REG );
#endif
#endif
            }
        }
    }
}
#endif

#ifdef FP_REG_KEY_ENABLED
#error *************** TESTERROR, file: ./natalie2/fp/Config/osdef.c, line: 255
/******************************************************************************
* Name       : CheckRegKey                                                    *
* Input      : -                                                              *
* Output     : -                                                              *
* Modifies   : -                                                              *
*-----------------------------------------------------------------------------*
* Description: Reads the registration key - determines whether it is long     *
*              or short keypress and acts properly upon it                    * 
*              +------------+                                                 *
*              |    IDLE    |                                                 *
*              +------------+                                                 *
*                    |                                                        *
*                    |  Keypressed /                                          *
*                    |  Start timer 1                                         *
*                    V                                                        *
*              +------------+                                                 *
*              |    PRESS   |                                                 *
*              +------------+                                                 *
*                    |                                                        *
*                    +------------------------------+                         *
*                    |                              |                         *
*                    |  KeyReleased /               | Timer expired /         *
*                    |  Page HS' &                  | Start registration      *
*                    |  Start timer 2               |                         *
*                    V                              V                         *
*              +------------+                 +--------------+                *
*              |   PAUSE    |                 |  LONG PRESS  |                *
*              +------------+                 +--------------+                *
*                    |                              |                         *
*                    |  Timer expired               |  KeyReleased            *
*                    |                              |  Start timer 2          *
*                    V                              V                         *
*              +------------+                 +--------------+                *
*              |    IDLE    |                 |  PAUSE       |                *
*              +------------+                 +--------------+                *
*                                                   |                         *
*                                                   |  Timer expired          *
*                                                   |                         *
*                                                   V                         *
*                                             +--------------+                *
*                                             |   IDLE       |                *
*                                             +--------------+                *
*                                                                             *
*                                                                             *
******************************************************************************/
void CheckRegKey(void)
{
  switch (RegKeyState)
  {
    case KEY_STATE_IDLE:
      if (REG_KEY_get)
      {
        RegKeyState = KEY_STATE_PRESS;
        RegKeyCounter = REG_KEY_LONG_TIME; // Start timer 1
      }
      else
      {
        // do nothing
      }
      break;

    case KEY_STATE_PRESS:
      RegKeyCounter--;
      if (!REG_KEY_get)
      {
        //Key Released -> short press
        SendMailP1(BSMMI_TASK, KEY_MESSAGE, 'p'); // page handsets
        RegKeyState = KEY_STATE_PAUSE;
        RegKeyCounter = REG_KEY_REACTIVATE_TIME;  // Start timer 2
      }
      else
      { // Timer expired ?
        if (!RegKeyCounter)
        {
          SendMailP1(BSMMI_TASK, KEY_MESSAGE, 'r'); // Start registration
          RegKeyState = KEY_STATE_LONG_PRESS;
        }
      }
      break;

    case KEY_STATE_LONG_PRESS:
      if (!REG_KEY_get)
      {
        RegKeyState = KEY_STATE_PAUSE;
        RegKeyCounter = REG_KEY_REACTIVATE_TIME;  // Start timer 2
      }
      break;
    
    case KEY_STATE_PAUSE:
      RegKeyCounter--;

      // Timer expired? ??
      if (!RegKeyCounter)
      { 
        RegKeyState = KEY_STATE_IDLE;
      }

      break;
  }
}
#endif //#ifdef FP_REG_KEY_ENABLED

#if defined(USE_LED)
/****************************************************************************** // moved to api  
* Name       :                                                                *
* Input      :                                                                *
* Output     :                                                                *
* Modifies   :                                                                *
*-----------------------------------------------------------------------------*
* Description:  Handling the "In Use" LED                                     *
*                                                                             *
******************************************************************************/
void InUseLedHandler(void)
{
  if ( InUseLedCounter )
  {
    InUseLedCounter--;
  }
  else
  {
    InUseLedCounter = IN_USE_LED_POLL_TIMEOUT_VALUE;

    if ( InUseLedSemaphor )
    {
      if(LiStatus & BIT0)
      {
        LedSendOnOff(LED_MODE_ON, LED_MSG_INUSE);
      }
      else
      {
        // LED is active low
        LedSendOnOff(LED_MODE_OFF, LED_MSG_INUSE);
      }
    }
  }
}
#endif
/******************************************************************************
* Name       : UpdateCrc                                                      *
* Input      : Data to update the crc with                                    *
* Output     : The updated crc                                                *
* Modifies   : crc                                                            *
*-----------------------------------------------------------------------------*
* Description: Update the CRC for transmitted and received data using         *
*              the CCITT 16bit algorithm (X^16 + X^12 + X^5 + 1).             *
******************************************************************************/
uint16 UpdateCrc(uint8 data)
{
  crc  = (uint16)((uint8)(crc >> 8) | (crc << 8));
  crc ^= (uint16)data;
  crc ^= (uint16)((uint8)(crc & 0xff) >> 4);
  crc ^= (uint16)((crc << 8) << 4);
  crc ^= (uint16)(((crc & 0xff) << 4) << 1);
  return(crc);
}

/******************************************************************************
* Name       : InternaleIdleFunction                                          *
* Input      : -                                                              *
* Output     : -                                                              *
* Modifies   : -                                                              *
*-----------------------------------------------------------------------------*
* Description: Function run when kernel is idle. Must be short                *
******************************************************************************/
void InternalIdleFunction(void)
{
  #ifndef PCCOMPILE
    CurrentTask = TESTBUS_INTERRUPT_TASK;
#if !defined(AVM_STUB_DEBUG) 
#if defined(RTX_EAI_SUPPORT)
    BUSM_ReceiveMail();
#endif
#else
    SerialHandler();
#endif
  #else
    #ifdef RTX_EAI_SUPPORT
      RTX_EAI_DRIVER_KICK();
    #endif
  #endif
}


#ifndef PCCOMPILE
  void __set_processor_register_carh(uint16 carh)
  {
    __asm(".word 0x71c4"); // <<-- assembler error!:: "lpr    r2,carh
  }
#endif




/******************************************************************************
* Name       : PreInit                                                        *
* Input      : -                                                              *
* Output     : -                                                              *
* Modifies   : -                                                              *
*-----------------------------------------------------------------------------*
* Description: Initialization performed before initialization of tasks        *
******************************************************************************/
void PreInit(void) @ "LOWLEVELINIT"
{
#if defined(USE_LED)
  InUseLedCounter = IN_USE_LED_POLL_TIMEOUT_VALUE;
  InUseLedSemaphor = TRUE;  
#endif

  #ifndef PCCOMPILE 
  {
#if !defined(AVM_STUB_DEBUG)
#if defined(RTX_EAI_SUPPORT)
    BUSM_Init( BUSM_19200 );
#endif
#endif
    /*Production test auto deregister */
  }
  #endif
}
/******************************************************************************
* Name       : PostInit                                                       *
* Input      : -                                                              *
* Output     : -                                                              *
* Modifies   : -                                                              *
*-----------------------------------------------------------------------------*
* Description: Initialization performed after initialization of tasks         *
******************************************************************************/
void PostInit(void)
{
#ifdef  FUNCTION_TIMER_SUPPORT
#ifndef AVM_STUB
    // Start RTC function timer
    StartFunctionTimer(SOFTWARE_RTC_TIMER, F10_MS, TIMER__CONTINUOUS_MODE);
#endif
#endif
  #ifndef PCCOMPILE
  #endif
}

/******************************************************************************
* Name       : IdleTimerFunction                                              *
* Input      : -                                                              *
* Output     : -                                                              *
* Modifies   : -                                                              *
*-----------------------------------------------------------------------------*
* Description: Function called when MailTimer is updated - Max every 10ms     *
******************************************************************************/
void IdleTimerFunction(void)
{
#if !defined(USE_EEPROM_EMULATION)
  EepromSpooler();
#endif
  
#if defined(USE_LINEINTF)
  LiDrvPoll10Ms();

  DspVoxDetectorPoll10Ms();
#endif

#if defined(USE_LED)
  InUseLedHandler();
#endif

  #ifdef FP_REG_KEY_ENABLED
    CheckRegKey();
  #endif // FP_REG_KEY_ENABLED

#if defined(USE_PCM_STATUS)
#if defined (SC14434)
  g_pcm_status.phase_info = PHASE_INFO_REG; 
#elif defined(SC14480) || defined(SC14488) || defined (SC14441)
  g_pcm_status.phase_info = DspRegBank1->DSP_PHASE_INFO_REG;
#else
  #error SiTel Chip not handled
#endif
#endif
#if defined(CHECK_PHASE_INFO_REG)
    CHECK_PHASE_INFO_REG( );
#endif

}
