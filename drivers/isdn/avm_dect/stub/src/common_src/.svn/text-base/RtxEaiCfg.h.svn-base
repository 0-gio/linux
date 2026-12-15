/****************************************************************************
*  Program/file: RtxEaiCfg.h
*  
*  Copyright (C) by RTX TELECOM A/S, Denmark.
*  These computer program listings and specifications, are the property of 
*  RTX TELECOM A/S, Denmark and shall not be reproduced or copied or used in 
*  whole or in part without written permission from RTX TELECOM A/S, Denmark.
*
*  Programmer: 
*
*  MODULE: StdHostCtrl
*  CONTROLLING DOCUMENT:
*  SYSTEM DEPENDENCIES:
*   
*  DESCRIPTION: Configuration file for the RtxEai module.
*   
****************************************************************************/

/****************************************************************************
*                                  PVCS info                                 
*****************************************************************************

$Author:   JJM  $
$Date:   05 Oct 2004 15:45:12  $
$Revision:   1.6  $
$Modtime:   05 Oct 2004 15:12:56  $
$Archive:   J:/sw/Natalie2/fp/Config/vcs/RtxEaiCfg.h_v  $

*/

/****************************************************************************
*                               Include files                                 
****************************************************************************/
#include <rtxdef.h>
#include <projcfg.h>
#include <kernel.h>
#include <stdio.h>

/****************************************************************************
*                              Macro definitions                             
****************************************************************************/

//Define in projcfg.h
//#define RTX_EAI_SUPPORT // Must be defined if the RtxEai module is used.

// The RtxEai module sends an RTX_EAP_TARGET_RESET_IND from the RtxEaiInit() 
// function when the following macro is defined.
#define RTX_EAI_SEND_RESET_IND_AT_INIT 

// The RtxEai module sends an RTX_EAP_PACKET_CFM when a packet is received 
// when the following macro is defined.
//#define RTX_EAI_SEND_PACKET_CFM

// The RtxEai module supports the RTX_EAP_PRINTF_XXX_REQ messages and printf
// messages are sent to the host / PC using the program id and task id sent 
// in the RTX_EAP_PRINTF_START_REQ message
//#define RTX_EAI_RSX_PRINTF_SUPPORT

// The following defines are used to configure the "log / trace" functionality 
// in the RtxEai module.
#define RTX_EAI_PRINTF_BUFFER_SIZE          300 // The size of the temp buffer used by the printf() implementation in RtxEai.c
#define RTX_EAI_NO_OF_TASKS                 NULL_TASK
#define RTX_EAI_NO_OF_LOG_PRIMITIVES        8
#define RTX_EAI_NO_OF_EXCLUDE_PRIMITIVES    8
#define RTX_EAI_CURRENT_TASK                CurrentTask
#define RTX_EAI_TRACE_INIT                  TRUE   // start trace at RtxEaiInit
//#define RTX_EAI_REINTRANT

//#define RTX_EAI_ALT_LOG_CH1_ID 0xF1
//#define RTX_EAI_ALT_LOG_CH2_ID 0xF2
//#define RTX_EAI_ALT_LOG_CH3_ID 0xF3

// The following defines are used to enable the trace functions in RtxEai.c:
#define RTX_EAI_LOG_TRACE_SUPPORT
#define RTX_EAI_LOG_COMMENT_SUPPORT
#define RTX_EAI_LOG_PDU_SUPPORT
#define RTX_EAI_LOG_FUNCTION_SUPPORT
#define RTX_EAI_LOG_RAW_DATA_SUPPORT
#define RTX_EAI_LOG_RUNTIMER_ERROR_SUPPORT
#define RTX_EAI_LOG_ASSERT_SUPPORT
#define RTX_EAI_LOG_TIMER_SUPPORT
#define RTX_EAI_LOG_RT_TIMER_SUPPORT
#define RTX_EAI_LOG_HEAP_SUPPORT
#define RTX_EAI_LOG_WATCH_SUPPORT
#define RTX_EAI_LOG_PRINTF_SUPPORT

#define RTX_EAI_LOG_CLEAR_SCREEN_SUPPORT
#define RTX_EAI_LOG_SCREEN_GOTOXY_SUPPORT

//#define RTX_EAI_MEMORY_READ_SUPPORT
//#define RTX_EAI_MEMORY_WRITE_SUPPORT
//#define RTX_EAI_MEMORY_MEMSET_SUPPORT
//#define RTX_EAI_MEMORY_SET_DEFAULT_SUPPORT
#define RTX_EAI_RAM_WRITE_SUPPORT
#define RTX_EAI_RAM_READ_SUPPORT
#define RTX_EAI_RAM_MEMSET_SUPPORT
#define RTX_EAI_NVS_READ_SUPPORT
#define RTX_EAI_NVS_WRITE_SUPPORT
#define RTX_EAI_NVS_SET_DEFAULT_SUPPORT
#define RTX_EAI_NVS_CACHE_EMPTY_SUPPORT


// The following defines are used to link "call back" functions in RtxEai.c 
// with the application.
// Prototypes of the functions can be found i IRtxEai.h
#define RTX_EAI_VSNPRINTF EaiDocVsnprintf
uint16 EaiDocVsnprintf(char *dest, uint16 max, const char *format, va_list argptr);

//  #define RTX_EAI_VSNPRINTF _vsnprintf // For PCCOMPILE

//#define RTX_EAI_TRACE_STARTED
//#define RTX_EAI_TRACE_STOPPED

//#define RTX_EAI_TRACE_SET_ALT_LOG_CH1 BtCoreInterfaceSetLogoptions
//#define RTX_EAI_TRACE_SET_ALT_LOG_CH2
//#define RTX_EAI_TRACE_SET_ALT_LOG_CH3

#define RTX_EAI_SEND_MAIL EaiDocSendMail

//#define RTX_EAI_SEND_MAIL_ALT_CH1 BtCoreInterfaceSendMail
//#define RTX_EAI_SEND_MAIL_ALT_CH2
//#define RTX_EAI_SEND_MAIL_ALT_CH3

#define RTX_EAI_KEY_PRESS_HANDLER EaiDocSendKeyPress
//#define RTX_EAI_KEY_PRESS_HANDLER_ALT_CH1 BtCoreInterfaceSendKeyPress
//#define RTX_EAI_KEY_PRESS_HANDLER_ALT_CH2
//#define RTX_EAI_KEY_PRESS_HANDLER_ALT_CH3 

//#define RTX_EAP_SW_BUILD_INFO_REQ_RECEIVED AppGetSwBuildInfo
/* E.g. AppGetSwBuildInfo() can be implemented as followed, where AppXxx symbols are the symbols generated by buildinfo.bat: 
void AppGetSwBuildInfo(uint8 ProgramId, uint8 TaskId)
{
  RtxEaiSendSwBuildInfoCfm(ProgramId, TaskId, AppProgrammerId, AppVersionHexFormat, AppVersionStrFormat, AppLinkDate, AppReleaseLabel);
} */

#if !defined(AVM_STUB_FLASH)
/* #define RTX_EAI_NVS_READ              EaiDocEepromRead */
//#define RTX_EAI_NVS_READ_NB  
#define RTX_EAI_NVS_WRITE             EaiDocEepromWrite
//#define RTX_EAI_NVS_WRITE_NB
#define RTX_EAI_NVS_SET_DEFAULT       EaiDocEepromSetDefault
#define RTX_EAI_NVS_GET_CACHE_STATE   EepromCacheEmpty

//#define RTX_EAI_DSP_READ  
//#define RTX_EAI_DSP_WRITE
//#define RTX_EAI_DSP_MEMSET  

//#define RTX_EAI_FPGA_READ  
//#define RTX_EAI_FPGA_WRITE
//#define RTX_EAI_FPGA_MEMSET  

//#define RTX_EAI_SEQUENCER_READ  
//#define RTX_EAI_SEQUENCER_WRITE
//#define RTX_EAI_SEQUENCER_MEMSET  

#define RTX_EAI_HW_TEST_HANDLER EaiProductTestHandler

#endif /* !defined(AVM_STUB_FLASH) */ 

// The following defines are used to link RtxEai.c with a driver.
#ifndef PCCOMPILE
  //#define RTX_EAI_DRIVER_INIT os_x_NoReceiverTaskInit
  //#define RTX_EAI_DRIVER_TERMINATE  
  //#define RTX_EAI_DRIVER_KICK BUSM_KickStartTx
  #define RTX_EAI_DRIVER_TX_GET_BUFFER BUSM_AllocateRawMail
  #define RTX_EAI_DRIVER_TX_DELIVER_BUFFER BUSM_DeliverRawMail
  //#define RTX_EAI_DRIVER_RX_BUFFER_READ EaiIpcReadComplete
#else
  #define RTX_EAI_DRIVER_INIT               EaiRepsInit
  #define RTX_EAI_DRIVER_TERMINATE          EaiRepsTerminate
  #define RTX_EAI_DRIVER_KICK               EaiRepsReadPacket
  #define RTX_EAI_DRIVER_TX_GET_BUFFER      EaiRepsGetBuffer
  #define RTX_EAI_DRIVER_TX_DELIVER_BUFFER  EaiRepsDeliverBuffer
//  #define RTX_EAI_DRIVER_RX_BUFFER_READ     EaiRepsReadPacket
#endif
// The following two macros defines the driver buffer size:
#define RTX_EAI_DRIVER_RX_BUFFER_SIZE 128
#define RTX_EAI_DRIVER_TX_BUFFER_SIZE 2048 

// This macro is used in EaiIpc.c to start the RtxMonitor when the PC SIM is started.
#define RTX_MONITOR_EXE "c:\\RtxTools\\RtxMonitor\\RtxMonitor.exe" 

#if !defined(AVM_STUB)
#define RTX_EAI_PROJECT_COMMAND_HANDLER EaiDocProjectCommandHandler

#define RTX_EAI_DOC_COMMAND_HANDLER TbHandleTask
#endif
//void ProjectCommandHandler(uint8 ProgramId, const uint8* MailPtr);

/****************************************************************************
*                     Enumerations/Type definitions/Structs                  
****************************************************************************/


/****************************************************************************
*                           Global variables/const                           
****************************************************************************/


/****************************************************************************
*                             Function prototypes                            
****************************************************************************/


