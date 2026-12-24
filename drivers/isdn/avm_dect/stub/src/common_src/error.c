/****************************************************************************
*  Program/file: <FILENAME>
*
*  Copyright (C) by RTX TELECOM A/S, Denmark.
*  These computer program listings and specifications, are the property of
*  RTX TELECOM A/S, Denmark and shall not be reproduced or copied or used in
*  whole or in part without written permission from RTX TELECOM A/S, Denmark.
*
*  Programmer: <USER>
*
*  MODULE:
*  CONTROLLING DOCUMENT:
*  SYSTEM DEPENDENCIES:
*
*
*  DESCRIPTION:
*
*
*
*
*
****************************************************************************/

/****************************************************************************
*                                  PVCS info
*****************************************************************************

$Author:   MLA  $
$Date:   12 Nov 2003 10:56:06  $
$Revision:   1.58  $
$Modtime:   12 Nov 2003 10:55:42  $

*/

/****************************************************************************
*                               Include files
****************************************************************************/
// Mandatory includes
#include <rtxdef.h>
#include <projcfg.h>
#include <portdef.h>
#include <interrup.h>
#include <string.h>

// Kernel
#include <kernel.h>
#include <ipcm.h>
#include <serial.h>

// Interfaces
#ifndef NOEEPROM
  #include <eeprom.h>
#endif
#include <IError.h>
#include <Error.h>

// Product includes
#include <eedef.h>

#ifndef PCCOMPILE
  #ifdef __ICCAVR__
    #include <inavr.h>
  #else
    #include <intrins.h>
  #endif
#endif


/****************************************************************************
*                              Macro definitions
****************************************************************************/

/****************************************************************************
*                     Enumerations/Type definitions/Structs
****************************************************************************/
#if defined (NO_ERROR_IN_EEPROM)
  #ifdef PROJCFG_ERROR_MAX_NUM_ERRORS
    #define ERROR_MAX_NUM_ERRORS PROJCFG_ERROR_MAX_NUM_ERRORS
  #else
    #define ERROR_MAX_NUM_ERRORS (5)   // use a default
  #endif
#else
  #ifdef PROJCFG_ERROR_MAX_NUM_ERRORS
    #define ERROR_MAX_NUM_ERRORS PROJCFG_ERROR_MAX_NUM_ERRORS
  #else
    #define ERROR_MAX_NUM_ERRORS ( (EEPROM_ERROR_NEWEST_ERROR - EEPROM_ERROR_FIRST_ERROR)/sizeof(ErrorCodeType) + 1 )
  #endif
#endif


/****************************************************************************
*                            Global variables/const
****************************************************************************/
/****************************************************************************
*                            Local variables/const
****************************************************************************/
#ifdef AVM_STUB_FLASH
static ErrorCodeType Errors[ERROR_MAX_NUM_ERRORS];
static uint8 nextError=0;
static uint8 ExceptionError[EEPROM_EXCEP_ERROR_SIZE]; // Watchdog error stored in eeprom

#endif

#ifdef ERROR_ENABLE_ASSERT
//static char ErrorString[64];
#endif

/********************* Error Counters *************************************/
#ifdef AVM_STUB_FLASH
static uint16 watchDogCount;
static uint16 exceptionCount;
static void PushError( uint16 error, uint16 linenumber );
static void Error_SwReset(void);
#endif
#if !defined (NO_ERROR_IN_EEPROM)
static uint16 swErrorCount;
#endif

/****************************************************************************
*                          Local Function prototypes
****************************************************************************/

#if !defined (NO_ERROR_IN_EEPROM)
static Error_WriteEeprom(uint16 address, uint8 length, uint8 *pData);
#endif

/****************************************************************************
*                                Implementation
****************************************************************************/

#ifdef AVM_STUB_FLASH
/****************************************************************************
*  FUNCTION: Error_Init
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: Initializes the Error module. EEPROM Must be initialized
****************************************************************************/
void Error_Init(void)
{
  // Read current Errors
  #if !defined (NO_ERROR_IN_EEPROM)
  EepromRead( EEPROM_ERROR_FIRST_ERROR, ERROR_MAX_NUM_ERRORS*sizeof(ErrorCodeType), (uint8*)Errors );
  // Read counters
  EepromRead( EEPROM_ERROR_COUNT, sizeof(ErrorCountType), (uint8*)&swErrorCount );
  EepromRead( EEPROM_WATCH_DOG_COUNT, sizeof(ErrorCountType), (uint8*)&watchDogCount );
  EepromRead( EEPROM_EXCEP_COUNT, sizeof(ErrorCountType), (uint8*)&exceptionCount );
  #endif
  // Set index at first empty entry
  nextError=0;
  while( (ERROR_NO_ERROR != Errors[nextError].error ) && (nextError < ERROR_MAX_NUM_ERRORS) )
  {
    nextError++;
  }
  // Setup Watchdog
  TRIGWATCHDOG(ERROR_WATCHDOG_TIMEOUT);
  RUNWATCHDOG();
}
#endif
#ifdef ERROR_ENABLE_ASSERT
/****************************************************************************
*  FUNCTION: Error_HandleAssert
*
*  INPUTS  :
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION:
****************************************************************************/
  #if defined (PROM) || defined (EMULATOR)
  void Error_HandleAssert(uint16 line)
  #else
  void Error_HandleAssert(const char *pErrStr, uint16 line)
  #endif
  {
    #if !defined (PROM) && !defined(EMULATOR)
      printf("Assert Failed: %s Line %d\n",pErrStr,line);
    #endif

    #if !defined (NO_ERROR_IN_EEPROM)
      EepromWrite( EEPROM_ERROR_ASSERT_LINE_NUMBER, sizeof(line), (uint8*)&line );
    #endif
    Error_RunTimeErrorHandler(ERROR_ASSERT_FAIL, line);
    #ifdef ERROR_RUNTIME_ERROR_NO_RESET
       Error_Reset();
    #endif
  }
#endif
#if 0
/****************************************************************************
*  FUNCTION: Error_FlushErrors
*
*  INPUTS  :
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION:
****************************************************************************/
void Error_FlushErrors(void)
{
  uint8 i;

  for ( i=0; i<ERROR_MAX_NUM_ERRORS; i++ )
  {
    Errors[i].error      = ERROR_NO_ERROR;
    Errors[i].task       = 0;
  #ifdef ERROR_REPORT_LINE_NUMBER
    Errors[i].linenumber = 0;
  #endif
  }
  nextError = ERROR_FIRST_ERROR;
  #if !defined (NO_ERROR_IN_EEPROM)
    EepromWrite( EEPROM_ERROR_FIRST_ERROR, ERROR_MAX_NUM_ERRORS, (uint8*) Errors );
  #endif
}
#endif
/****************************************************************************
*  FUNCTION: Error_RunTimeErrorHandler
*
*  INPUTS  :
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION:
****************************************************************************/
void Error_RunTimeErrorHandler(uint16 errorCode,uint16 sourceLine)
{
  #ifdef PROM
  /* STOPWATCHDOG(); */
  #endif

  DisableInterrupt();
#if defined(USE_STUB_OS_STATUS)
  if ( g_stub_status_ctrl.data.runtime_error.code == ERROR_NO_ERROR ) 
  {
      g_stub_status_ctrl.data.runtime_error.code = errorCode;  
      g_stub_status_ctrl.data.runtime_error.src_line = sourceLine;  
      g_stub_status_ctrl.data.runtime_error.task_id = os_GetCurrentTask();  
      g_stub_status_ctrl.changed = 1;
  }
#endif
  #ifndef ERROR_RUNTIME_ERROR_NO_RESET
    /* Error_Reset(); */
  #endif
  #ifdef PROM
    /* RUNWATCHDOG(); */
  #endif
  EnableInterrupt();

  /* PRINTF( "!!! RUNTIME ERROR !!! code: %d, task: %d, line: %d\n",  */
  /*         errorCode, */
  /*         os_GetCurrentTask(),  */
  /*         sourceLine ); */
}
#ifdef AVM_STUB_FLASH
/****************************************************************************
*  FUNCTION: Error_Reset
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: Performs the neccessary next step after an error.
*               I.e. in Prom it will make a SW reset, in other environments
*               it will halt the SW
****************************************************************************/
static void Error_Reset (void)
{
  // Reset
  #if defined(PROM) 
#if !defined(AVM_STUB_FLASH)
    Error_SwReset();  // Reset target
#endif
  #else
    Error_HaltSw();   // Halt software
  #endif
}

/****************************************************************************
*  FUNCTION: Error_WatchdogHandler
*
*  INPUTS  :
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION:
****************************************************************************/
void Error_WatchdogHandler(void)
{
  uint32 PC=0;                         // PC before trap into watchdog

  DisableInterrupt();

  #ifdef PROM
    STOPWATCHDOG();
  #endif

  #ifdef TCPMAIL
    CLRBIT(rdbg_bMailtraceRun, MAIL_TRACE_ACTIVE_TCP);
  #endif

  #ifdef EMULATOR
    if ( 0 == first)
    {
      first = 1;
  #endif // EMULATOR
      // Build Error
      PC = BuildExcpetionError( ExceptionError );

      #ifndef PCCOMPILE
        #ifdef ERROR_FLUSH_MAIL_QUEUE
          #ifdef RDBG_PRINTF
            rdbg_Printf("WATCHDOG ERROR!!! PC: 0x%lX, Task: %d",PC,os_GetCurrentTask());
          #endif // RDBG_PRINTF

           #ifdef OS_MAILQUEUE_DUMP_SUPPORT
           // Dump all mails on the MailQueue onto the serial bus and flush the serial buffer
           {
              uint8 ReturnValue;
              uint8 ForwardMailPtr = TRUE;

              do
              {
                 // Dump mail queue
                 ReturnValue = Os_DumpMailQueue(ForwardMailPtr);
                 // Don't forward MailPtr more
                 ForwardMailPtr = FALSE;

                 BUSM_TxFlush();
              // Loop if more mails are present on the mail queue
              }while(ReturnValue == TRUE);
           }

           #else  // OS_MAIL_DUMP_SUPPORT
#if !defined(AVM_STUB)
             BUSM_TxFlush();
#endif
           #endif  // OS_MAIL_DUMP_SUPPORT
        #endif // ERROR_FLUSH_MAIL_QUEUE
      #endif

      #if !defined (NO_ERROR_IN_EEPROM) && !defined(USE_EEPROM_EMULATION)
        // Flush EEPROM write queue - isn't that too dangerous ??
        EepromFlush();
      #endif

      // Increment count
      watchDogCount++;
      // Store in eeprom
      #if !defined (NO_ERROR_IN_EEPROM)
        Error_WriteEeprom( EEPROM_WATCH_DOG_ERROR, EEPROM_EXCEP_ERROR_SIZE, ExceptionError );
        Error_WriteEeprom( EEPROM_WATCH_DOG_ERROR, EEPROM_EXCEP_ERROR_SIZE, ExceptionError );
      #endif
      // Store Error
      PushError( ERROR_WATCH_DOG, 0 );

  #ifdef EMULATOR
      printf("Watchdog Time Out, PC = 0x%X \nEnter: \"t\" to view last PC before exception.\nNB: VIEW ONLY. DO NOT EXECUTE FROM HERE.\n",PC);
    }// if ( 0 == first)
    TRIGWATCHDOG(0x80);
  #else
    if (PC); // removes warning - optimzed to nothing
    // Reset
    Error_SwReset();
  #endif
}
/****************************************************************************
*  FUNCTION: PushError
*
*  INPUTS  : error - error code to be pushed
*            linenumber - number of line where error is reported
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: Errors are stored in an array [0..MAX]
*               If array is full errors 2..MAX is shifted left, thus overwriting
*               error 1 and leaving space for a new error at position MAX where
*               the new error is pushed in
*               Notice that the first error is never touched.
****************************************************************************/
static void PushError( uint16 error, uint16 linenumber )
{
  #if !defined (NO_ERROR_IN_EEPROM)
    uint16 task = (uint16) os_GetCurrentTask();
    // If Error array is full then shift oldest error but one out
    if ( ERROR_MAX_NUM_ERRORS <= nextError )
    {
      nextError = ERROR_MAX_NUM_ERRORS - 1;
      if(nextError>=1)
        memcpy(&Errors[0],&Errors[1],nextError*sizeof(ErrorCodeType));
    }

    // Store current error
    Errors[nextError].error = error;
    Errors[nextError].task = task;
    #ifdef ERROR_REPORT_LINE_NUMBER
      Errors[nextError].linenumber = linenumber;
    #endif // ERROR_REPORT_LINE_NUMBER
    // increment index
    nextError++;
    // Increment count
    swErrorCount++;
    // Store current Errors
    Error_WriteEeprom( EEPROM_ERROR_FIRST_ERROR, (ERROR_MAX_NUM_ERRORS*sizeof(ErrorCodeType)), ((uint8*)Errors) );
    Error_WriteEeprom( EEPROM_ERROR_COUNT, sizeof(ErrorCountType), (uint8*)&swErrorCount );
  #endif // !defined (NO_ERROR_IN_EEPROM)

  //warning removal:
  #ifndef ERROR_REPORT_LINE_NUMBER
    if (linenumber);
  #endif
  #ifdef NO_ERROR_IN_EEPROM
    if (error);
  #endif
}
#endif
/****************************************************************************
*  FUNCTION: Error_SwReset
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: Reset target
****************************************************************************/
static void Error_SwReset(void)
{
  uint16 timeToDie = 0xffff;

  // Wait for a while t0 die
  TRIGWATCHDOG(ERROR_WATCHDOG_TIMEOUT);
  while ( 0 != timeToDie-- ) { ; }
  #ifdef PROJCFG_SW_RESET_FUNCTION
    PROJCFG_SW_RESET_FUNCTION();
  #endif
  RESET;   // macro defined in platform specfic file, e.g. map_4xx.h
}

#ifdef AVM_STUB_FLASH
/****************************************************************************
*  FUNCTION: Error_ExceptionHandler
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: Exception error handler for PROM version of SW
****************************************************************************/
void Error_ExceptionHandler(uint16 Exception)
{
  #if !defined (NO_ERROR_IN_EEPROM)
  uint32 PC = BuildExcpetionError( ExceptionError );
  #endif
  // Increment count
  exceptionCount++;

  // Store in eeprom
  #if !defined (NO_ERROR_IN_EEPROM)
  Error_WriteEeprom( EEPROM_EXCEP_ERROR, EEPROM_EXCEP_ERROR_SIZE, ExceptionError );
  Error_WriteEeprom( EEPROM_EXCEP_COUNT, sizeof(ErrorCountType), (uint8*)&exceptionCount );
  #endif
  // Store Error
  PushError( Exception,0);
  // Reset
  Error_SwReset();
}
#endif
#if !defined (NO_ERROR_IN_EEPROM)
/****************************************************************************
 *  FUNCTION: Error_WriteEeprom
*
*  INPUTS  : address, length, pData
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: Write EEPROM HW directly. Hidden in this module to avoid
*               general use.
****************************************************************************/
static Error_WriteEeprom(uint16 address, uint8 length, uint8 *pData)
{
  uint16 blockAddress,size;

  blockAddress = address & EEPROM_BLOCK_SIZE_MASK;
  size = EEPROM_BLOCK_SIZE - blockAddress;
  if ( size > length )
  {
    size = length;
  }

  while ( length )
  {
    EEPROM_WRITE_HW( address, (uint8)size, pData );
    address += size;
    pData += size;
    length -= size;
    if ( EEPROM_BLOCK_SIZE < length )
    {
      size = EEPROM_BLOCK_SIZE;
    }
    else
    {
      size = length;
    }
  }
}
#endif // !defined (NO_ERROR_IN_EEPROM)

