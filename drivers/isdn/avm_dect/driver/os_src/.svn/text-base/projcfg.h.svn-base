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

#include "driver/dect_src/dectcfg.h"
#include "driver/os_src/rtxdef.h"
// #include "driver/os_src/interrup.h"
#include <glob_cfg.h>

#ifdef PCCOMPILE
 #include <windows.h>
 #include <stdio.h>

  #define RF_TYPE_LMX_4180 RF_TYPE_LMX_4169  // MSJTAG, hack!

#endif

/****************************************************************************
*                             Macro definitions                             *
*****************************************************************************/
#define UNUSED_PARAM(x)         (x)=(x)
// #define OBSOLETE_DRV_FUNCTION

#define PROTMAP_CONF_INFO
#define DEBUG_PRINTF

#ifdef MODULE_TEST
  #define MOD_TEST_HANDLE_SYS_CFG
#endif
//
//    Error handling
//
#if !defined( AVM_STUB ) || !defined( __KERNEL__)
#define ERROR_ENABLE_ASSERT
#endif
#define ERROR_REPORT_LINE_NUMBER
//#define HEAP_SUPPORT_REALLOC /* Svent: not supportet!!! */

// Custom error codes. These are easy recognizable in the error log as they
// always have 0xAA as the high byte.
//#define ERR_VPDATA_OVERWRITE     0x01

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

#if defined(PCCOMPILE) || defined(__KERNEL__)
  extern uint8 TestMode;
#else
  #pragma dataseg=NO_RESET
    extern uint8 TestMode;
  #pragma dataseg=default
#endif


extern uint16 tClkDiv;

/****************************************************************************
*                            Function prototypes                            *
****************************************************************************/

//*********************************************************************
// Micro config
//*********************************************************************

#define SC144XX_CLK_DIV       0x12

#define PROJCFG_MAX_XTAL_FREQUENCY 10368000L
#define CRYSTAL_FREQUENCY  10368000L

//*********************************************************************
// Misc config
//*********************************************************************

#define XID_INFO_DISP_MAX_LENGTH 32

#define XID_TEXT_DATA_LENGTH 16
#define MAX_MAIN_AREA_DATA XID_TEXT_DATA_LENGTH

//#define OPER_USE_OLD_BASECTRL

#define ERROR_FLUSH_MAIL_QUEUE

#define BASECTRL_PROTOCOL_CLIENT   PROTOCOLMAPTASK



// Uncomment to disable reset when a runtime error occurs
//#define ERROR_RUNTIME_ERROR_NO_RESET

#if defined(__KERNEL__)
  #define CATIQ
  #define CATIQ_HOSTIF
//  #define USE_DECT_MONITOR
  #define PROJCFG_SW_RESET_FUNCTION()                                                                                    \
  {                                                                                                                      \
    printk("A sw reset was triggered in file %s, line %d\n\nCurrentTask: 0x%x", __FILE__,__LINE__,CurrentTask);          \
  }
#elif defined(PCCOMPILE)
  #define PROJCFG_SW_RESET_FUNCTION()                                                                                    \
  {                                                                                                                      \
    char buf[200];                                                                                                       \
                                                                                                                         \
    sprintf(buf, "A sw reset was triggered in file %s, line %d\n\nCurrentTask: 0x%x", __FILE__,__LINE__,CurrentTask);    \
    MessageBox(NULL, buf, "SW Reset Warning", MB_OK);                                                                    \
  }
#else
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
#if !defined(AVM_STUB) && !defined(__KERNEL__)
 #define RTX_EAI_SUPPORT
#endif
//#endif

#ifndef REMOTE_MAIL_TRAC
//  #define rdbg_LogComment RtxEaiLogComment
  #define rdbg_LogComment DEB_TRC
#endif

//*********************************************************************
// Product config
//*********************************************************************

//#define DSP_FP_NC100HZ_ENABLE            // enable RFI canceller in FP

#define DSP_FP_CONF_ENABLE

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
   #define F_TC_WRITE_RSSI_LIMIT
  #define F_TC_SET_EXTENDED_FREQ_BAND

  #define F_TC_WRITE_ID
  #define F_TC_READ_ID
  #define F_TC_SOFTWARE_RESET
  #define F_TC_READ_RMS
  #define F_TC_SET_BATTERY_BANDGAP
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

/* testing!!! */
/*--- #define MM_FP_AUTH_AC ---*/

// A-field trace with more than 10 channels.
#define A_TRACE_EXTENDED_FREQ

// Number of Nt messages traced after a Mt message.
#define RDBG_A_TRACE_NT_AFTER_MT_CNT 2

/* FP-seitige CallerIds */
#define MAX_VIRTUAL_PCM 6

/* #define USE_DSP_TONEGEN */
/* usage of pcm port */
#define AVM_PCM_PORT            1

#define PROJECT_NATALIE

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
#define OS_NUMBER_OF_HEAPBLOCKS 56  // 88  // Default is 128 if (not defined)

//*********************************************************************
// OS config
//*********************************************************************
#define USE_GLOBAL_MAIL_PTR       // Is this good?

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
#if !defined( AVM_STUB ) && !defined( __KERNEL__)
   #define MAIL_TAIL            // Removed SS
   #define MAIL_MAX_MAILS
   #define MAIL_MAX_BYTES
   #define MAIL_MAX_SIZE
   #define MAIL_MAX_SIZE__TASK_LOG
#endif
#endif
   #define MAIL_OVERWRITE_CHECK

#if !defined( AVM_STUB ) && !defined( __KERNEL__)
 // ALLOC DEBUG
#define FILL_DEBUG                              TRUE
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
#if defined(__KERNEL__)
	#define ACK_TIMER_INT
//	#define ENABLE_NESTING__TIMER_INTERRUPT
#else
#define ACK_TIMER_INT (TIMER_RESET_INT_REG = CLR_KERNEL_TIMER_INT)
#define ENABLE_NESTING__TIMER_INTERRUPT EnableNestingInterrupt();
#endif

/*********************************************************************
*  PCB/hardware-present configuration
\********************************************************************/
/* #define FP_REG_KEY_ENABLED */

/***********************************************************************\
* Lazy crazy defines
\***********************************************************************/
#endif


