#ifndef __PROJCFG_H
#define __PROJCFG_H
/****************************************************************************
*  Program/module: PROJCFG.H                                                *
*  Description:                                                             *
*                                                                           *
*  Programmer:  RJE                                                         *
*  Created:                                                                 *
*                                                                           *
****************************************************************************/
/****************************************************************************
*                                                                           *
*  PROJECT:                                                                 *
*  CONTROLLING DOCUMENT:                                                    *
*  SYSTEM DEPENDENCIES:                                                     *
*                                                                           *
*                                                                           *
****************************************************************************/



/****************************************************************************
*                                 PVCS info                                 *
*****************************************************************************

$Author:   MSJ  $
$Date:   Mar 06 2007 11:42:36  $
$Revision:   1.21  $
$Modtime:   Mar 06 2007 11:42:26  $

*/
/****************************************************************************
*                               Include files
****************************************************************************/

#include <glob_cfg.h>
#include <dectcfg.h>
#include <rtxdef.h>
#include <interrup.h>


#ifdef USE_SIGMA_DELTA
#ifndef SC14441
#error USE_SIGMA_DELTA for SC14441 only 
#endif
#endif


/****************************************************************************
*                             Macro definitions                             *
*****************************************************************************/
#define PROTMAP_CONF_INFO
#define DEBUG_PRINTF

#ifdef MODULE_TEST
  #define MOD_TEST_HANDLE_SYS_CFG
#endif
//
//    Error handling
//
#ifndef AVM_STUB
#define ERROR_ENABLE_ASSERT
#endif
#define ERROR_REPORT_LINE_NUMBER
/* #define HEAP_SUPPORT_REALLOC */

// Custom error codes. These are easy recognizable in the error log as they
// always have 0xAA as the high byte.
//#define ERR_VPDATA_OVERWRITE     0x01

#ifdef AVM_STUB
#define USE_DSP_INTERRUPT_TASK
#define AVM_STUB_DEBUG
#if defined(AVM_STUB_DEBUG)
#define USE_AVM_PRINTF
#endif
#endif
#define USE_FREE_RUN_COUNTER_32

#define CHECK_PHASE_INFO_REG check_phase_info_reg

// The old style and obsolete definitions in RtxDef.h has been disbaled. As some
// modules still use these a few of these definitions a set of workaround macros is
// supplied. But please exchange those old macros with the standardized ones.
#define BITFIELD bitfield
#define BOOLEAN boolean
#define BIT_ON(bit, reg)   ((boolean) (((reg) & (unsigned) (1 << (bit))) != 0))
#define BIT_OFF(bit, reg)  ((boolean) (((reg) & (unsigned) (1 << (bit))) == 0))
#define SET_BIT(bit, reg)      ((reg) |= (unsigned)   (1 << (bit)))
#define CLEAR_BIT(bit, reg)    ((reg) &= (unsigned) (~(1 << (bit))))



/****************************************************************************
*                                Enumerations                               *
****************************************************************************/

/****************************************************************************
*                              Type definitions                             *
****************************************************************************/

/****************************************************************************
*                              Global variables                             *
****************************************************************************/
#define LINKDATE_LENGTH         5

#ifdef PCCOMPILE
  extern uint8 TestMode;
#else
  #pragma dataseg=NO_RESET
    extern uint8 TestMode;
    extern uint8 NativeTestMode;
    extern uint8 NativeTestCarrier;
    extern uint8 NativeTestAddParam0;
    extern uint8 NativeTestAddParam1;
    extern uint8 NativeTestAddParam2;
    extern uint8 NativeTestAddParam3;
    extern uint8 alwaysEnableSequenceStage;
  #pragma dataseg=default
#endif


#ifndef PCCOMPILE
 #pragma constseg=FIXEDROM
#endif
  extern const uint8 LinkDateAndTime[LINKDATE_LENGTH];
#ifndef PCCOMPILE
 #pragma constseg=default
#endif

#if defined(AVM_STUB)
struct _build_info 
{
    char *date;
    char *time;
};
extern const struct _build_info g_build_info;
#endif
extern volatile uint16 tClkDiv;

/****************************************************************************
*                            Function prototypes                            *
****************************************************************************/

//*********************************************************************
// Micro config
//*********************************************************************

#define SC144XX_CLK_DIV       0x12

#define PROJCFG_MAX_XTAL_FREQUENCY 10368000L
#define CRYSTAL_FREQUENCY  10368000L
/* PROTOCOL_AVM_EXT */
#define SC1443X

//*********************************************************************
// Misc config
//*********************************************************************

#define XID_INFO_DISP_MAX_LENGTH 32

#define XID_TEXT_DATA_LENGTH 16
#define MAX_MAIN_AREA_DATA XID_TEXT_DATA_LENGTH

//#define OPER_USE_OLD_BASECTRL

#define ERROR_FLUSH_MAIL_QUEUE

#define BASECTRL_PROTOCOL_CLIENT   PROTOCOLMAPTASK

#if defined(SC14480) || defined (SC14488) || defined (SC14434)
#define HOST_XCRC_HANDLING
#endif

// Uncomment to disable reset when a runtime error occurs
//#define ERROR_RUNTIME_ERROR_NO_RESET

#if defined(SC14434)
  #define PROJCFG_SW_RESET_FUNCTION()                                                 \
  if (P0_ENV_REG & BIT2)                                                              \
  {                                                                                   \
    /* No debugger found => make a normal reset but save TAM data first */            \
    /*FsPfewHandler();*/                                                                  \
  }                                                                                   \
  else                                                                                \
  {                                                                                   \
    /* A debugger was found => generate a breakpoint to stop it */                    \
    asm("EXCP  BPT ");                                                                \
  }
#elif defined(SC14480) || defined (SC14488) || defined (SC14441)
  #define PROJCFG_SW_RESET_FUNCTION()                                                 \
  if (TEST_ENV_REG & BIT4)                                                              \
  {                                                                                   \
    /* No debugger found => make a normal reset but save TAM data first */            \
    /*FsPfewHandler();*/                                                                  \
  }                                                                                   \
  else                                                                                \
  {                                                                                   \
    /* A debugger was found => generate a breakpoint to stop it */                    \
    asm("EXCP  BPT ");                                                                \
  }
#endif

#define PROJCFG_EEPROM_MEMMAP_AREAS 1
//#define USE_EEPROM_STRUCTURE_LAYOUT

//#define EEPROM_BLOCK_WRITE_NOT_ALLOWED
//*********************************************************************
// Bus config
//*********************************************************************
#define BUSM_SEPARATE_RX_TX_INTERRUPT
//#define XPROTOCOL 1
//#ifndef PCCOMPILE
/* #define RTX_EAI_SUPPORT */
//#endif

#if !defined(RTX_EAI_SUPPORT )
#define RDBG_NO_LOGCOMMENT
#endif

//*********************************************************************
// Product config
//*********************************************************************

//#define DSP_FP_NC100HZ_ENABLE            // enable RFI canceller in FP

#ifdef AVM_STUB
/* #define DSP_FP_CONF_ENABLE             */
#endif

#define PRODUCT_TEST                    // production test included as well

#define PRODUCT_TEST_RTX_EAI            // Run product test via RTX_EAI
#ifdef XPROTOCOL
  #define PRODUCT_TEST_SUPPORT_XPROTOCOL  // Allow usage of old XPROTOCOL
#endif
#define PROJECT_TEST
#define F_TC_REMAP_428_REG_ADDR

//#ifndef PCCOMPILE
  // Define the supported tests.
  #define F_TC_SOFTWARE_LINK_DATE
  //#define F_TC_SW_BUILD
  #define F_TC_SW_VERSION

   // Used for USA DECT
  /*--- #define F_TC_WRITE_RSSI_LIMIT ---*/
  /*--- #define F_TC_SET_EXTENDED_FREQ_BAND ---*/

  #define F_TC_WRITE_ID
  #define F_TC_READ_ID
  #define F_TC_SOFTWARE_RESET
  #define F_TC_READ_RMS
  /*--- #define F_TC_SET_BATTERY_BANDGAP ---*/
  //#define F_TC_RFOFF
  //#define F_TC_WRITE_BMC_MOD_DEVIATION
  #define F_WRITE_MODULATION
  #define F_TC_RF_CONT_TXSYNTHESIS
  #define F_TC_RF_CONT_RXSYNTHESIS
  #define F_TC_RFCLK
  #define F_TC_RF_BURST_TX
  //#define F_TC_SET_FIXED_FREQ
  #define F_TC_SET_CLOCK_FREQUENCY
  #define F_TC_GET_EE_CLOCK_FREQUENCY
  #define F_TC_CURRENT_FREQ
  #define F_TEMP_DIVERSITY_MODE
  // Used for power level
  #ifdef _5_8_GHZ_
     // Quad used for Rx modulation.
     #define F_TC_READ_QUAD
     #define F_TC_SET_QUAD
  #endif
//  #define F_TC_READ_QUAD
//  #define F_TC_SET_QUAD
  #define F_TC_READ_RSSI
  #define F_TC_EECACHEEMPTY 1

//#endif

//*********************************************************************
// Protocol config
//*********************************************************************
// Enabling
#define MM_FP_LOCATION_UPDATE

#define PROJCFG_NUMBER_OF_SUBSCRIPTIONS 0x04

// A-field trace with more than 10 channels.
#define A_TRACE_EXTENDED_FREQ

// Number of Nt messages traced after a Mt message.
#define RDBG_A_TRACE_NT_AFTER_MT_CNT 2

/* PROTOCOL_AVM_EXT: number of pcm voice data slots */
#define MAX_PCM_CONNECTIONS 3

/* usage of pcm port */ 
#define AVM_PCM_PORT            1
#define AVM_PCM_DATA_CHANNEL_0  0
#define AVM_PCM_DATA_CHANNEL_1  1
#define AVM_PCM_DATA_CHANNEL_2  2
#define AVM_PCM_CTRL_CHANNEL    3

#define PROJECT_NATALIE

/* Um full slot Rufe von Siemens Handgeraeten auf long Slot wechseln zu */
/* lassen, werden absichtlich falsche Slots (long statt full) gesendet  */
#define SIEMENS_SLOT_CHANGE_HACK

#define PROTOCOL_EMC_IN_EEPROM

#define NUMBER_OF_ADPCM 4

/****************************************************************************
* SMS Config
****************************************************************************/
// Overall SMS define
/* #define PROJCFG_SMS_INCLUDED */
#define SMS
#define SMS_MATERNA_PROFILING

// Terminal Protocol defines
// Target definitions placed in node makefile !!
#ifdef PCCOMPILE
  #define SMSTE
  #define SMSTE2
#endif

#define SMS_PRODUCT_CODE 0x00
#define SMS_MANUFACTURER_CODE 0x00
#define SMS_FIRMWARE_MAJOR_DIGIT 0x00
#define SMS_FIRMWARE_MIDDLE1_DIGIT 0x00
#define SMS_FIRMWARE_MIDDLE2_DIGIT 0x00
#define SMS_FIRMWARE_MINOR_DIGIT 0x00
//
#define SMS_PROVIDER_CODE_1 0x00
#define SMS_PROVIDER_CODE_2 0x00
#define SMS_PROVIDER_CODE_3 0x00



/****************************************************************************
*                 LED task configuration
****************************************************************************/
typedef enum
{
  LED_MSG_INUSE,        // D1
  LED_D2_FREE,          // D2
  LED_REGISTRATION,     // D3
  PROJCFG_NMB_OF_LEDS
} ENUM8(LedIdType);

#define PROJCFG_LED_TIMER_DURATION      T100_MS

#ifdef PCCOMPILE
 #define X_NO_DISPLAY_COLS 0
#endif


//*********************************************************************
// Heap Control
//*********************************************************************
#define OS_HEAPBLOCK_SIZE       32  // Default is 32 if (not defined)
#if defined(CODE_OVERLAY)
#define OS_NUMBER_OF_HEAPBLOCKS  20 // 88  // Default is 128 if (not defined)
#else
#define OS_NUMBER_OF_HEAPBLOCKS 40  // 88  // Default is 128 if (not defined)
#endif

//*********************************************************************
// OS config
//*********************************************************************
#if !defined(AVM_STUB)
#define USE_GLOBAL_MAIL_PTR       // Is this good?
#endif

#define PRIM_ALLOW_JUMP

#define PROJCFG_ERROR_MAX_NUM_ERRORS 3

#ifdef PCCOMPILE
   #define MAIL_TAIL            // Removed SS
   #define MAIL_MAX_MAILS
   #define MAIL_MAX_BYTES
   #define MAIL_MAX_SIZE
   #define MAIL_OVERWRITE_CHECK // Removed SS
   #define MAIL_MAX_SIZE__TASK_LOG
   //#define RTXOS_DEBUG__NO_EEPROM
#else
#ifndef AVM_STUB
   #define MAIL_TAIL            // Removed SS
   #define MAIL_MAX_MAILS
   #define MAIL_MAX_BYTES
   #define MAIL_MAX_SIZE
   #define MAIL_MAX_SIZE__TASK_LOG
   #define MAIL_OVERWRITE_CHECK
#endif
#endif

#if !defined(AVM_STUB) || defined(AVM_STUB_FLASH)
 // ALLOC DEBUG
#define FILL_DEBUG                              TRUE
#define TAIL_DEBUG                              TRUE
#define BLOCKS_ALLOCATED_DEBUG                  TRUE
#define BYTES_DEBUG                             TRUE
#define BLOCKS_DEBUG                            TRUE
#define CORRECT_RETURN_POINTER                  TRUE
#define HEAP_DEBUG__MAX_HEAP_BLOCK_SIZE         TRUE
#define HEAP_DEBUG__MAX_HEAP_BLOCK_SIZE_TASK_ID TRUE
#define HEAP_USAGE_DEBUG                        TRUE
#endif

#define OS_MAIL_DATATYPE    // data-type for OS-mails, only 8051,  leave it empty
#define xdata
#define XDATA

#define NO_ALLOC_NO_QUEUE       

#define OS_MAILBUFFERSIZE       0x400 
#define BUSM_TX_BUF_SIZE        0x100 // 0x1ff
//#define BUSM_NUM_RX_BUFFERS     0x02
#define BUSM_RX_BUF_SIZE        0x50

#define PROJ_MAILLOG_BUFFER_START   0xBF000
#define PROJ_MAILLOG_BUFFER_SIZE    0x08
#define PROJ_MAILLOG_POINTER_START  0xBF800

#define SENDMAIL_P4_ENABLE

// Defines used in busmail.c for routing test commands
 #define CSF_TASK      TB_HANDLE_TASK


//#define EEPROM_RAM_DRV
#define PROJCFG_DISABLE_ACCESSBUS1
#define PROJCFG_DISABLE_ACCESSBUS2
//#define PROJCFG_EEPROM_ACCESS_DRIVER_USE_ISR

//*********************************************************************
// 1 ms TIMER system config
//*********************************************************************

#define ACK_TIMER_INT (TIMER_RESET_INT_REG = CLR_KERNEL_TIMER_INT)
#define ENABLE_NESTING__TIMER_INTERRUPT EnableNestingInterrupt();


/*********************************************************************
*  PCB/hardware-present configuration
\********************************************************************/
/* #define FP_REG_KEY_ENABLED */

/***********************************************************************\
* Lazy crazy defines
\***********************************************************************/


#endif


