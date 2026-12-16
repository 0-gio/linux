/****************************************************************************
*  Program/file: KERNEL.H
*
*  Copyright (C) by RTX TELECOM A/S, Denmark.
*  These computer program listings and specifications, are the property of
*  RTX TELECOM A/S, Denmark and shall not be reproduced or copied or used in
*  whole or in part without written permission from RTX TELECOM A/S, Denmark.
*
*  Programmer: CM
*
*  MODULE: RTX OS
*  CONTROLLING DOCUMENT:
*  SYSTEM DEPENDENCIES:
*
*
*  DESCRIPTION:
*               The File is the interface file to the RTX Kernel.
*
*
*
*
****************************************************************************/

/****************************************************************************
*                                  PVCS info
*****************************************************************************

$Author:   RJE  $
$Date:   Dec 09 2002 08:43:56  $
$Revision:   1.49  $
$Modtime:   Nov 25 2002 13:06:30  $
$Archive:   J:/sw/MODULES/INTERFACES/KERNEL/vcs/kernel.h_v  $

*/

#ifndef KERNEL_H
#define KERNEL_H
//****************************************************************************
#if ! defined(___linux_packed___)
 #if defined(__KERNEL__)
  #define ___linux_packed___   __attribute__((packed))
 #else
  #define ___linux_packed___
 #endif
#endif
/****************************************************************************
*                               Include files
****************************************************************************/
#include "driver/os_src/osdef.h"
#include <primitiv.h>

#ifdef PURIFY
#include <stdlib.h>
#endif

/****************************************************************************
*                              Macro definitions
****************************************************************************/

// ------------------------ Queue Module Defines ---------------------------
#define FIRST_ELEMENT 0

// ------------------------ Timer Module Defines ---------------------------
// TimerTicker wird jeweils um den 10fachen Wert der abgelaufenen jiffies-Zeit incrementiert
// Die Auflösung ist 10ms!!!
#define T10_MS   (1 * 10)
#define T100_MS  (T10_MS * 10)
#define T1_SEC   (T10_MS * 100)
#define T10_SEC  (T10_MS * 1000)
#define T30_SEC  (T10_MS * 3000)
#define T_1MIN   (T10_MS * 6000)
//#define T_5MIN   (T10_MS * 30000)
#define T_10MIN  (T10_MS * 60000)


// high resolution timer defines
//#if (HIGHRES_TIMER_SUPPORT==1)
//  #define _T1_MS     1
//  #define _T2_MS     2
//  #define _T5_MS     5        // Timer-constant for waiting 5 ms
//  #define _T10_MS    10       // Timer-constant for waiting 10 ms
//  #define _T100_MS   100      // Timer-constant for waiting 100 ms
//  #define _T1_SEC    1000     // Timer-constant for waiting 1 second
//  #define _T10_SEC   10000    // Timer-constant for waiting 10 seconds

  #define M_TIMERID_INTERRUPTCALL 0x80
//#endif

// ---------------------- Flag Manipulation Macros ------------------------
#define CLR(flag,patt) ((flag) &= ~(patt))
#define SET(flag,patt) ((flag) |= (patt))

/****************************************************************************
*                     Enumerations/Type definitions/Structs
****************************************************************************/
// Mail Queue Header
typedef struct
{
   uint16 w16MailLength;                         // Length of data section
   TaskIdentifier eOrgTask;                      // The sender of the mail
   TaskIdentifier eDestTask;                     // The receiver of the mail
} ___linux_packed___  MailQueueType;

// ------------------------ Queue Module types -----------------------------
typedef struct QueueStorageTag
{
  struct QueueStorageTag *NextPtr;
  uint16 w16Length;
} ___linux_packed___ QueueStorage;

typedef struct
{
  QueueStorage *FirstPtr;
  QueueStorage *LastPtr;
} ___linux_packed___ QueueRecord;

#define QUEUE__IS_QUEUE_EMPTY(rec) (rec.FirstPtr==NULL)

// ------------------------ Timer Module types -----------------------------
typedef struct
{
   TimerIdentifier bNextTimer;
   uint16 w16TimeOutTime;
} ___linux_packed___ TimerRecordType;

typedef struct
{
  TaskIdentifier TaskId;
  PrimitiveType  Prim;
  uint8          TimerInstance;
} ___linux_packed___ MailTimerType;


typedef struct
{
  PrimitiveType  Primitive;
  uint8          TimerInstance;
} ___linux_packed___ TimeOutMsgType;


//#if (HIGHRES_TIMER_SUPPORT==1)
  typedef void (*Timer1msCallBackFnType)(uint8 TimerId);
//#endif


// -------------------------- OS Types -------------------------------------

// Mailtype default array of bytes
#ifndef PROJCFG_OS_MAILTYPE
   #ifdef GAP_COMMON_OS_TASK_SUPPORT
       // Redefine Mailtype to avoid conflict with Gap/Common OS Mailtype.
       #define MailType   _MailType
   #endif
   typedef uint8 MailType;
#else
   #include <maildef.h>
#endif

typedef void (* ProcPtrArg)(MailType *Mptr, ...);
typedef void (* ProcPtr)( void);

typedef struct {
  uint8 TaskId;
  ProcPtr InitFunc;
  ProcPtrArg LoopFunc;
} ___linux_packed___ ActiveTaskType;

// -------------------- Basic Messaging Types ------------------------------

typedef struct
{
  PrimitiveType PrimitiveIdentifier;
} ___linux_packed___ recSendMailP0Type;

typedef struct
{
  PrimitiveType PrimitiveIdentifier;
  uint8         bParm1;
} ___linux_packed___ recSendMailP1Type;

typedef struct
{
  PrimitiveType PrimitiveIdentifier;
  uint8         bParm1;
  uint8         bParm2;
} ___linux_packed___ recSendMailP2Type;

typedef struct
{
  PrimitiveType PrimitiveIdentifier;
  uint8         bParm1;
  uint8         bParm2;
  uint8         bParm3;
} ___linux_packed___ recSendMailP3Type;

typedef struct
{
  PrimitiveType PrimitiveIdentifier;
  uint8         bParm1;
  uint8         bParm2;
  uint8         bParm3;
  uint8         bParm4;
} ___linux_packed___ recSendMailP4Type;

typedef struct {
  PrimitiveType bPrimitiveIdentifier;
  uint8         bKey;
  uint8         bKey2;
} ___linux_packed___ DebugKeyMessageType;

typedef struct
{
  PrimitiveType PrimitiveIdentifier;
  uint8         bData[20];
} ___linux_packed___ recDataType;

typedef struct
{
  PrimitiveType PrimitiveIdentifier;
  void          *DataPtr;
} ___linux_packed___ DynamicMailType;


/****************************************************************************
*                           Global variables/const
****************************************************************************/

// ------------------ Heap Debug Variables ---------------------------------
#ifdef BLOCKS_DEBUG
extern uint16 XDATA w16MaxNoOfHeapBlocks;        // Max number of heap block's
extern uint16 XDATA w16MinNoOfHeapBlocks;        // Min number of heap block's
#endif

#ifdef BYTES_DEBUG
extern uint16 XDATA w16MaxBytesAllocated;        // Max number of used bytes
#endif

#ifdef BLOCKS_ALLOCATED_DEBUG
extern uint16 XDATA w16MaxBlocksAllocated;       // Max number of allocated blocks
#endif

// ---------------------- Timer Variables ---------------------------------
extern uint16 XDATA FreeRunCounter;
extern uint16 XDATA NoFreeRunCounter;
extern volatile uint16 XDATA MailTimerTick;

//#if (HIGHRES_TIMER_SUPPORT==1)
  extern volatile uint16 XDATA FreeRunning1Ms;
//#endif

// -------------------------- OS Debug/Trace Variables -------------------
#ifdef MAIL_MAX_MAILS
   extern uint16 XDATA w16NoOfAllocatedMails;
   extern uint16 XDATA w16MaxMailsAllocated;
#endif
#ifdef MAIL_MAX_BYTES
   extern uint16 XDATA w16NoOfUsedBytes;
   extern uint16 XDATA w16MaxUsedBytes;
#endif
#ifdef MAIL_MAX_SIZE
   extern uint16 XDATA w16MaxMailSize;
#endif

#if defined(MAIL_MAX_MAILS)         || defined(MAIL_MAX_BYTES) || \
    defined(MAIL_MAX_SIZE)          || defined(BLOCKS_DEBUG)   || \
    defined(BLOCKS_ALLOCATED_DEBUG) || defined(BYTES_DEBUG)
extern uint8 XDATA UpdateLogParameters;
#endif
#ifdef MAIL_PATCING
   extern void (*PatchFunctionPtr)(MailType *MailPtr);
#endif

// ------------------------- OS Variables ------------------------------
extern volatile TaskIdentifier XDATA CurrentTask;
extern uint16 XDATA os_w16Length;

/****************************************************************************
*                             Function prototypes
****************************************************************************/

// --------------------------- Stack Functions -----------------------------
extern void Init_Stack(void);
extern void Stack_Idle(void);

// --------------------------- Heap Functions ------------------------------
#ifdef CORRECT_RETURN_POINTER
uint16 ErrorInFreePointer(void* Ptr);
#endif

#define Alloc(ARG)    kmalloc(ARG, GFP_ATOMIC)
#define Free(ARG)     kfree(ARG)

#if defined(HEAP_SUPPORT_TRACK_ALLOC)
extern void AllocPrintAllocCounter(void);
extern void AllocPrintInUse(void);
#else
#define AllocPrintAllocCounter()  //Empty
#define AllocPrintInUse()         //Empty
#endif

// --------------------------- Queue Functions -----------------------------
extern void* Queue_EnQueue(QueueRecord *rec, uint16 w16DataSize, uint8 *DataPtr);
extern void  Queue_DeQueue(QueueRecord *rec);
extern void* Queue_GetElement(QueueRecord *rec, uint16* w16Length, uint8 bOffset);
extern void  Queue_QueueInit(QueueRecord *rec);
extern void  Queue_FlushQueue(QueueRecord *rec);

// --------------------------- Timer Functions -----------------------------

#ifdef GAP_COMMON_OS_TASK_SUPPORT
  #define StopTimer    _StopTimer
  #define StartTimer   _StartTimer
#endif

extern void RunFunctionTimerSystem(void);
extern void RunMailTimerSystem(void);
extern void InitTimerSystem(void);
extern void StopTimer(TimerIdentifier TimerId);
extern void StartTimer(TimerIdentifier TimerId, uint16 Time);

#ifdef TIMER_HIGH_RESOLUTION_ENABLED
   extern uint32 Timer_GetDeltaTime(uint32 u32Time);
   extern uint32 Timer_GetTimeNow(void);
#else
   extern uint16 Timer_GetDeltaTime(uint16 u16Time);
   extern uint16 Timer_GetTimeNow(void);
#endif

// --------------------------- 1 ms Timer Functions ------------------------
//#if (HIGHRES_TIMER_SUPPORT==1)
  extern uint16 GetTimeStampDiff(uint16 OnTime, uint16 OffTime);
  extern void InitHighResTimerSystem(void);
  extern void StartHighResTimer(uint8 TimerId, uint16 Time, Timer1msCallBackFnType CallBackFn);
  extern void StopHighResTimer(uint8 TimerId);
  extern void RunHighResTimerSystem(void);
  extern void SuspendHighResTimer(uint8 TimerId);
  extern void ResumeHighResTimer(uint8 TimerId);
//#endif

#ifdef FUNCTION_TIMER_SUPPORT
typedef enum
{
   TIMER__INACTIVE_TIMER,
   TIMER__CONTINUOUS_MODE,
   TIMER__ONE_SHOT_MODE
}FunctionTimerModeType;

typedef void (* FuncTimerPtrArg)(FunctionTimerIdentifier Id);

typedef struct
{
   FuncTimerPtrArg CallBackFunc;
   uint8 Instance;
} ___linux_packed___ FunctionTimerCallBackType;

extern void StartFunctionTimer(FunctionTimerIdentifier FuncTimerId, uint16 Time, FunctionTimerModeType TimerMode);
extern void StopFunctionTimer(FunctionTimerIdentifier FuncTimerId);
#endif

// --------------------------- LongTimer Functions -----------------------------
#ifdef LONG_TIMER
extern void LongTimerStop(LongTimerIdentifier TimerId);
extern void LongTimerStart(LongTimerIdentifier TimerId, uint32 Time);
extern void LongTimerRun1SecSystem(void);
extern void LongTimerInit(void);
// These aren't implemented, but it would be trivial to port the functionality from timer.c, if needed
//extern uint32 LongTimerGetDeltaTime(uint32 u32Time);
//extern uint32 LongTimerGetTimeNow(void);
#endif

// --------------------------- OS Functions --------------------------------
extern void os_x_NoReceiverTaskInit(void);
extern void os_x_NoReceiverTask(MailType *MailPtr);
extern void PatchMailFunc(MailType *MailPtr);

extern void Os_Dispatcher(uint8 *MailDataPtr);



extern void InternalIdleFunction(void);
extern void InternalTimerFunction(void);
extern void Internal_10ms_function(void);
extern void PostInit(void);


// ------------------------- OS Mailbox Functions---------------------------

#ifdef GAP_COMMON_OS_TASK_SUPPORT
#error *************** TESTERROR, file: modules/interfaces/kernel/kernel.h, line: 418
  // Redfine OS mailbox function names to avoid conflict with Gap/Common
  // OS names.
  #define SendMail    _SendMail
  #define SendMailP0  _SendMailP0
  #define SendMailP1  _SendMailP1
  #define SendMailP2  _SendMailP2
  #define SendMailP3  _SendMailP3
  #ifdef SENDMAIL_P4_ENABLE
    #define SendMailP4  _SendMailP4
  #endif
  #define AllocateMailPacket _AllocateMailPacket
  #define DeliverMail        _DeliverMail
#endif


#if !defined(NDEBUG)
#define MAIL_RUECKVERFOLGUNG
#endif // !defined(NDEBUG)
#ifdef MAIL_RUECKVERFOLGUNG
    extern void _MRV_SendMail(TaskIdentifier eDestTaskId, uint16 w16Length, MailType *MailPtr, char *File, unsigned Line);
    extern void _MRV_SendMailP0(TaskIdentifier eDestTaskId, PrimitiveType PrimitiveIdentifier, char *File, unsigned Line);
    extern void _MRV_SendMailP1(TaskIdentifier eDestTaskId, PrimitiveType PrimitiveIdentifier, uint8 Parm1, char *File, unsigned Line);
    extern void _MRV_SendMailP2(TaskIdentifier eDestTaskId, PrimitiveType PrimitiveIdentifier, uint8 Parm1, uint8 Parm2, char *File, unsigned Line);
    extern void _MRV_SendMailP3(TaskIdentifier eDestTaskId, PrimitiveType PrimitiveIdentifier, uint8 Parm1, uint8 Parm2, uint8 Parm3, char *File, unsigned Line);
    extern void _MRV_SendMailP4(TaskIdentifier eDestTaskId, PrimitiveType PrimitiveIdentifier, uint8 Parm1, uint8 Parm2, uint8 Parm3, uint8 Parm4, char *File, unsigned Line);
    extern void _MRV_SendMailRaw( MailType *MailPtr , char *File, unsigned Line);
    extern void _MRV_DeliverMail(MailType *MailPtr, char *File, unsigned Line);
    #define SendMail(eDestTaskId, w16Length, MailPtr)                                   _MRV_SendMail(eDestTaskId, w16Length, MailPtr, __FILE__, __LINE__);
    #define SendMailP0(eDestTaskId, PrimitiveIdentifier)                                _MRV_SendMailP0(eDestTaskId, PrimitiveIdentifier, __FILE__, __LINE__);
    #define SendMailP1(eDestTaskId, PrimitiveIdentifier, Parm1)                         _MRV_SendMailP1(eDestTaskId, PrimitiveIdentifier, Parm1, __FILE__, __LINE__);
    #define SendMailP2(eDestTaskId, PrimitiveIdentifier, Parm1, Parm2)                  _MRV_SendMailP2(eDestTaskId, PrimitiveIdentifier, Parm1, Parm2, __FILE__, __LINE__);
    #define SendMailP3(eDestTaskId, PrimitiveIdentifier, Parm1, Parm2, Parm3)           _MRV_SendMailP3(eDestTaskId, PrimitiveIdentifier, Parm1, Parm2, Parm3, __FILE__, __LINE__);
    #define SendMailP4(eDestTaskId, PrimitiveIdentifier, Parm1, Parm2, Parm3, Parm4)    _MRV_SendMailP4(eDestTaskId, PrimitiveIdentifier, Parm1, Parm2, Parm3, Parm4, __FILE__, __LINE__);
    #define SendMailRaw(MailPtr)                                                        _MRV_SendMailRaw(MailPtr, __FILE__, __LINE__);
    #define DeliverMail(MailPtr)                                                        _MRV_DeliverMail(MailPtr, __FILE__, __LINE__);
#else // MAIL_RUECKVERFOLGUNG
    extern void SendMail(TaskIdentifier eDestTaskId, uint16 w16Length, MailType *MailPtr);
    extern void SendMailP0(TaskIdentifier eDestTaskId, PrimitiveType PrimitiveIdentifier);
    extern void SendMailP1(TaskIdentifier eDestTaskId, PrimitiveType PrimitiveIdentifier, uint8 Parm1);
    extern void SendMailP2(TaskIdentifier eDestTaskId, PrimitiveType PrimitiveIdentifier, uint8 Parm1, uint8 Parm2);
    extern void SendMailP3(TaskIdentifier eDestTaskId, PrimitiveType PrimitiveIdentifier, uint8 Parm1, uint8 Parm2, uint8 Parm3);
    #ifdef SENDMAIL_P4_ENABLE
    extern void SendMailP4(TaskIdentifier eDestTaskId, PrimitiveType PrimitiveIdentifier, uint8 Parm1, uint8 Parm2, uint8 Parm3, uint8 Parm4);
    #endif
    #if defined(__KERNEL__)
    extern void SendMailRaw( MailType *MailPtr );
    #endif

    #ifdef DONT_USE_DELIVER_MAIL_CHECK
       #define DeliverMail(Ptr);
    #else
       extern void DeliverMail(MailType *MailPtr);
    #endif
#endif // MAIL_RUECKVERFOLGUNG


extern MailType *AllocateMailPacket(TaskIdentifier eDestTask, uint16 w16Size);
extern MailType *AllocateDynamicMailPacket(TaskIdentifier eDestTask, uint16 w16Size);
extern void DeliverDynamicTaskMail(TaskIdentifier eDestTask, uint32 msgId, MailType *MailPtr);
extern void DeliverDynamicMail(uint32 msgId, MailType *MailPtr);

// ------------------------ OS Utility Functions
extern TaskIdentifier os_GetOriginator(void);
extern void os_GetMailInfo( MailType *pMail, uint16 *pMailLength, TaskIdentifier *pOrgTask, TaskIdentifier *pDestTask );


// ------------- Extra interface functions for 8051 version of the kernel ---
#ifdef CPU_8051
   // Entry function called from the testbus interrupt
   extern MailType *serio_AllocateMailPacket(TaskIdentifier eDestTaskId, uint16 w16Size);
   // Entry function called from the mac interrupt
   extern MailType *mac_AllocateMailPacket(TaskIdentifier eDestTaskId, uint16 w16Size);

   // just following the norm, some extra interface functions for the 8051 kernel
   extern MailType *os_AllocateToneIntMailPacket(TaskIdentifier eDestTaskId, uint8 nSize);
   extern MailType *os_AllocateTimerBIntMailPacket(TaskIdentifier eDestTaskId, uint8 nSize);
   extern MailType *os_AllocateInt5MailPacket(TaskIdentifier eDestTaskId, uint16 nSize);
   extern MailType *os_AllocateIntAmDspMailPacket(TaskIdentifier eDestTaskId, uint8 nSize);


   #ifdef GLOBAL_MAIL_BUFFERS
      #ifndef GLOBAL_MAIL_BUFFER_SIZE
         #define GLOBAL_MAIL_BUFFER_SIZE      100
         #define GLOBAL_NEW_MAIL_BUFFER_SIZE  100
      #endif

      extern uint8 xdata bMailBuffer[GLOBAL_MAIL_BUFFER_SIZE];
      extern uint8 xdata bNewMailBuffer[GLOBAL_NEW_MAIL_BUFFER_SIZE];
      extern void GlobalDeliverMail(TaskIdentifier Task, uint16 Size);

      #define ALLOCATE_MAIL(Task, Size)
      #define DELIVER_MAIL(Task, Size)    GlobalDeliverMail(Task, Size)
      #define NEWMAILPTR(Type)  ((Type*) bNewMailBuffer)

      #define MAILPTR(Type)     ((Type*) bMailBuffer)
   #else
      extern MailType *MailPtr;

      #define ALLOCATE_MAIL(Task, Size)  {MailType *NewMailPtr = AllocateMailPacket(Task, Size)
      #define DELIVER_MAIL(Task, Size)   }
      #define NEWMAILPTR(Type)  ((Type*) NewMailPtr)

      #define MAILPTR(Type)     ((Type*) MailPtr)
   #endif

   // For c51 based projects. Save code by using global data for
   // primitiv and the first bytes data.
   #ifdef USE_GLOBAL_PRIMITIVEIDENTIFIER
      extern uint16 GlobalPrimitiveIdentifier;
      #define MAILPTR_PRIMITIVEIDENTIFIER GlobalPrimitiveIdentifier
   #else
      #define MAILPTR_PRIMITIVEIDENTIFIER *((uint16*) MailPtr)
   #endif

   #ifdef USE_GLOBAL_PARM1
      extern uint8 GlobalParm1;
      #define MAILPTR_PARM1 GlobalParm1
   #else
      #define MAILPTR_PARM1 *(((uint8*) (MailPtr)) + 2)
   #endif

   #ifdef USE_GLOBAL_PARM2
      extern uint8 GlobalParm2;
      #define MAILPTR_PARM2 GlobalParm2
   #else
      #define MAILPTR_PARM2 *(((uint8*) (MailPtr)) + 3)
   #endif

   #ifdef USE_GLOBAL_PARM3
      extern uint8 GlobalParm3;
      #define MAILPTR_PARM3 GlobalParm3
   #else
      #define MAILPTR_PARM3 *(((uint8*) (MailPtr)) + 4)
   #endif

   #ifdef USE_GLOBAL_PARM4
      extern uint8 GlobalParm4;
      #define MAILPTR_PARM4 GlobalParm4
   #else
      #define MAILPTR_PARM4 *(((uint8*) (MailPtr)) + 5)
   #endif
#else
   #define MAILPTR_PRIMITIVEIDENTIFIER *((uint16*) MailPtr)
   #define MAILPTR_PARM1 *(((uint8*) (MailPtr)) + 2)
   #define MAILPTR_PARM2 *(((uint8*) (MailPtr)) + 3)
   #define MAILPTR_PARM3 *(((uint8*) (MailPtr)) + 4)
   #define MAILPTR_PARM4 *(((uint8*) (MailPtr)) + 5)

   #ifdef USE_GLOBAL_MAIL_PTR
      extern MailType *MailPtr;
   #endif
#endif

// ------------- Interface for SysClock module ---

typedef enum {
  SYSTEM_HIGH_CLOCK,
  SYSTEM_LOW_CLOCK,
  MAX_CLOCK_MODE
} ENUM8(ClockModeType);


extern void InitSystemClock( void );
extern void SetSystemClock(uint8 SysClockId,ClockModeType ClockMode);

#if defined(__KERNEL__)

#define EnterCritical( )  /* FIXME */
#define LeaveCritical( )
void dect_os_init( void);
void dect_os_deinit( void);
void dect_os_main_handle_timer( void );
void dect_os_main_loop( void );

#endif

#endif

