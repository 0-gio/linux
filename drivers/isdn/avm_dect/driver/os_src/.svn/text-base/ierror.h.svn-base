#ifndef IERROR_H
#define IERROR_H


#include "driver/os_src/kernel.h"
#if defined(CONFIG_AVM_WATCHDOG)
#include <linux/param.h>
#include <linux/sched.h>
#include <linux/delay.h>
#include <linux/ar7wdt.h>
#endif

/****************************************************************************
*                              Macro definitions
****************************************************************************/
#define ERROR_MAX_FILE_LENGTH 10
#define ERROR_MAX_INFO_LENGTH 10

#if defined(CONFIG_AVM_WATCHDOG)
#define PANIC(args...) if(ar7wdt_no_reboot == 0) panic(args); else __printk(args)
#else/*--- #if defined(CONFIG_AVM_WATCHDOG) ---*/
#define PANIC(args...) panic(args)
#endif/*--- #else ---*//*--- #if defined(CONFIG_AVM_WATCHDOG) ---*/


/****************************************************************************
*                     Enumerations/Type definitions/Structs
****************************************************************************/
typedef struct
{
   PrimitiveType  Primitive;
   uint8 File[ERROR_MAX_FILE_LENGTH];
   uint16 Line;
   uint8 Info[ERROR_MAX_INFO_LENGTH];
} ___linux_packed___ ErrorLogRuntimeErrorType;


typedef enum
{
    TranferDisturbed,
    MissingStatusMail
}PanicReason;



/****************************************************************************
*                           Global variables/const
****************************************************************************/

/****************************************************************************
*                             Function prototypes
****************************************************************************/

/****************************************************************************
*  FUNCTION: Error_WatchdogISR
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: Interrupt Service Routine for the watchdog.
*               This routine is a platform specific routine which is supposed
*               to call Error_WAtchdogHandler, but in special situations, e.g.
*               while running in EMULATOR it may behave different.
*
****************************************************************************/
#ifndef ERROR_USE_EXT_WDOG_ISR
INTERRUPT_FUNC(Error_WatchdogISR,ERROR_WATCHDOGISR_VECTOR_NR);
#endif


/****************************************************************************
*  FUNCTION: TransmitError
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: Counts errors who depends on pcm transfer to and from stub
****************************************************************************/
#if defined(USE_PCM_STATUS)
void TransmitError(PanicReason reason);
#endif


#endif








