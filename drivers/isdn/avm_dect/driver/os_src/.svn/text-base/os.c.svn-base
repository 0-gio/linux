/****************************************************************************
*  Program/module: os.c                                                     *
*  Description:                                                             *
*                                                                           *
*  Programmer: KM                                                           *
*  Created: 981221  16:00:00                                                *
*  Last update: 030328 10:34:03                                             *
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
/*
$Author:   km  $
$Date:   01 Apr 2003 14:47:36  $
$Revision:   1.102  $
$Modtime:   01 Apr 2003 11:21:12  $

*/

/****************************************************************************
*                              Include files                                *
****************************************************************************/
// Mandatory includes
#include "driver/os_src/rtxdef.h"
#include "driver/os_src/projcfg.h"

// Kernel
#include "driver/os_src/kernel.h"
#include "driver/os_src/eeprom.h"

// Product includes
#include "driver/os_src/osdef.h"
#include "driver/os_src/interrup.h"
#include "driver/os_src/portdef.h"
// #include "driver/os_src/ierror.h"
#include <linux/semaphore.h>

#include <linux/slab.h>


#ifdef PCCOMPILE
  #include <win32sim/debug/dbg_intf.h>
#endif

#ifdef REMOTE_MAIL_TRAC
  #include <modules/rdbg/rdbg.h>
#endif

#ifdef RTX_EAI_SUPPORT
  #include "driver/os_src/irtxeai.h"
#endif

#ifdef EMULATOR_MAIL_TRACE
  #include <modules/interfaces/emulator/iemulator.h>
#endif

#ifdef MODULE_TEST
  #include <modules/interfaces/modtest/imodtest.h>
#endif

#if defined(__KERNEL__)
  #include "driver/os_src/ipcm.h"
#endif

// Standard library
#include <linux/string.h>

// All Os debug features are always enabled on PC
#ifdef PCCOMPILE
   // OS DEBUG
  #ifndef MAIL_TAIL
   #define MAIL_TAIL             TRUE
  #endif
  #ifndef MAIL_MAX_MAILS
   #define MAIL_MAX_MAILS        TRUE
  #endif
  #ifndef MAIL_MAX_BYTES
   #define MAIL_MAX_BYTES        TRUE
  #endif
  #ifndef MAIL_MAX_SIZE
   #define MAIL_MAX_SIZE         TRUE
  #endif
  #ifndef MAIL_OVERWRITE_CHECK
   #define MAIL_OVERWRITE_CHECK  TRUE
  #endif
//   #define DELIVER_MAIL_CHECK    TRUE
#endif

#if defined(__KERNEL__)
#include "driver/os_src/linux_debug.h"
#include "driver/os_src/dect_debug.h"
#endif

/****************************************************************************
*                             Macro definitions                             *
*****************************************************************************/
/*--- #define OS_MAILBUFFERSIZE 0x2c0 ---*/
#define OS_MAILBUFFERSIZE 32768

#ifdef MAIL_TAIL
   #ifndef MAIL_TAIL_SIZE
      #define MAIL_TAIL_SIZE 3          // sizeof tail on all mail's [1,2,...,16]
   #endif
   #define MAIL_TAIL_VALUE 0xDD       // byte to be writen in tail
#else
   #define MAIL_TAIL_SIZE 0
#endif


#ifdef DELIVER_MAIL_CHECK
   #define INITIAL_MAIL_CHECK_VALUE 128

   uint8 Os_DeliverMailCounter;
#endif

#ifndef CHECK_MAILQUEUESIZE_AND_MAILTIMERTICK_FOR_HIGHCLOCK
  #define CHECK_MAILQUEUESIZE_AND_MAILTIMERTICK_FOR_HIGHCLOCK
#endif

#ifndef SET_SYSTEM_LOWCLOCK
  #define SET_SYSTEM_LOWCLOCK
#endif

#ifndef NO_INIT
  #define NO_INIT
#endif

#ifndef FLASH
  // Not all compilers automatically places const data in flash memory.
  // Therefore the FLASH modifier is added. Define FLASK in RtxDef.h
  // If not defined, everything works as normal.
  #define FLASH
#endif

/****************************************************************************
*                              Type definitions                             *
****************************************************************************/

/****************************************************************************
*                              Global variables                             *
****************************************************************************/
#ifdef MAIL_TAIL
   FLASH const uint8 bMailTailArray[] = {MAIL_TAIL_VALUE,MAIL_TAIL_VALUE,MAIL_TAIL_VALUE,MAIL_TAIL_VALUE,
                                         MAIL_TAIL_VALUE,MAIL_TAIL_VALUE,MAIL_TAIL_VALUE,MAIL_TAIL_VALUE,
                                         MAIL_TAIL_VALUE,MAIL_TAIL_VALUE,MAIL_TAIL_VALUE,MAIL_TAIL_VALUE,
                                         MAIL_TAIL_VALUE,MAIL_TAIL_VALUE,MAIL_TAIL_VALUE,MAIL_TAIL_VALUE};
#endif

#ifdef MAIL_MAX_MAILS
   uint16 w16NoOfAllocatedMails;
   uint16 w16MaxMailsAllocated;
#endif
#ifdef MAIL_MAX_BYTES
   uint16 w16NoOfUsedBytes;
   uint16 w16MaxUsedBytes;
#endif
#ifdef MAIL_MAX_SIZE
   uint16 w16MaxMailSize;
   #ifdef MAIL_MAX_SIZE__TASK_LOG
      TaskIdentifier Os_MaxMailTask;
   #endif
#endif


#if defined(MAIL_MAX_MAILS)         || defined(MAIL_MAX_BYTES) || \
    defined(MAIL_MAX_SIZE)          || defined(BLOCKS_DEBUG)   || \
    defined(BLOCKS_ALLOCATED_DEBUG) || defined(BYTES_DEBUG)
uint8 os_UpdateLogParameters = FALSE;
#endif

TaskIdentifier TaskArr[NUMBER_OF_TASKS];
TaskIdentifier NoReceiverTaskIdInTable = NO_TASK;

// mail buffer
  uint8 MailBuffer[OS_MAILBUFFERSIZE];



uint16 os_w16Length;

// pointers to mail queue
volatile uint8* NextFreePositionPtr    = MailBuffer;
volatile uint8* FirstMailInQueuePtr    = MailBuffer;

// Current task identifier
volatile TaskIdentifier CurrentTask;

/* declarations of external data */
extern FLASH const ActiveTaskType TaskDefinitionTable[];


#ifdef USE_GLOBAL_MAIL_PTR
   MailType *MailPtr;
#endif
/****************************************************************************
*                              Local variables                              *
****************************************************************************/

uint8 os_RandomXorVar;
uint8 os_RandomBoardSpecificXor;
DECLARE_MUTEX(user_lock_sema);

/****************************************************************************
*                            Function prototypes                            *
****************************************************************************/
/* declarations of global subroutines */
extern void InitIO(void);
extern void init_StartInterrupts(void);

void Os_Dispatcher(uint8 *MailDataPtr);

/****************************************************************************
*                               Implementation                              *
****************************************************************************/





/****************************************************************************
* Name       : AllocateMailPacket                                           *
* Input      : Size of mail and destination                                 *
* Output     : Pointer to the data of an allocated mail                     *
* Modifies   : -                                                            *
*---------------------------------------------------------------------------*
* Description: Returns a pointer to a newly allocated mail packet           *
****************************************************************************/
MailType* AllocateMailPacket(TaskIdentifier eDestTaskId, uint16 w16Size)
{
   MailQueueType* MailRecordPtr;
   uint16 w16MailRecordSize = (uint16)(w16Size + (uint16)sizeof(MailQueueType) + (uint16)MAIL_TAIL_SIZE);
   unsigned long irq_flags __attribute__((unused));


   DisableMailInterrupt(irq_flags);       // Protect mail pointers

   MailRecordPtr = (MailQueueType *)NextFreePositionPtr;
   NextFreePositionPtr += w16MailRecordSize;        // move next pointer

   if(NextFreePositionPtr > (&MailBuffer[OS_MAILBUFFERSIZE] - sizeof(MailRecordPtr->w16MailLength)))  // end of buffer, wrap around ?
   {
      #ifdef MAIL_OVERWRITE_CHECK
      // If FirstPtr is larger than MailRecordPtr then the mail that FirstPtr points at will be overwriten.
      if (MailRecordPtr >= (MailQueueType*) FirstMailInQueuePtr) {
         // do not wrap if FirstMail == MailBuffer because overwrite will not be detected
         if(FirstMailInQueuePtr != MailBuffer) {
      #endif
            MailRecordPtr->w16MailLength = 0;     // this is the mark for wrap around
            MailRecordPtr = (MailQueueType *)MailBuffer;  // move to first byte in mail buffer
            NextFreePositionPtr = MailBuffer + w16MailRecordSize;
      #ifdef MAIL_OVERWRITE_CHECK
         } else {
            // Reset NextPtr to original position
            NextFreePositionPtr -= w16MailRecordSize;
            EnableMailInterrupt(irq_flags);
            DEB_ERR ("AllocateMailPacket: QUEUE-OVERFLOW(1)! (First=%p Next=%p)\n", 
                FirstMailInQueuePtr, NextFreePositionPtr);
            return NULL; //Added for improved debugging
         }
      } else {
         // Reset NextPtr to original position
         NextFreePositionPtr -= w16MailRecordSize;
         EnableMailInterrupt(irq_flags);
         DEB_ERR ("AllocateMailPacket: QUEUE-OVERFLOW(2)! (First=%p Next=%p)\n", 
             FirstMailInQueuePtr, NextFreePositionPtr);
         return NULL; //Added for improved debugging
      }
      #endif
   }

   #ifdef MAIL_OVERWRITE_CHECK
   if ((MailRecordPtr < (MailQueueType*) FirstMailInQueuePtr) &&
       (FirstMailInQueuePtr<=NextFreePositionPtr))
   {
      // Reset NextPtr to original position
      NextFreePositionPtr -= w16MailRecordSize;
      EnableMailInterrupt(irq_flags);
      DEB_ERR ("AllocateMailPacket: QUEUE-OVERFLOW(3)! (First=%p Next=%p)\n", 
          FirstMailInQueuePtr, NextFreePositionPtr);
      return NULL; //Added for improved debugging
   }
   #endif

   EnableMailInterrupt(irq_flags);


   // fill info in mail header
   MailRecordPtr->w16MailLength  = w16Size;
   MailRecordPtr->eOrgTask       = CurrentTask;
     MailRecordPtr->eDestTask = eDestTaskId;

   //DEB_TRC("AllocateMailPacket return(Adr=%p + H(%u) + N(%u)) First=%p Next=%p\n", MailRecordPtr, + sizeof(MailQueueType), w16Size, FirstMailInQueuePtr, NextFreePositionPtr);
   return (MailType*) (((uint8*)MailRecordPtr) + sizeof(MailQueueType));
}


/****************************************************************************
* Name       : DeAllocateMailRecord                                         *
* Input      : -                                                            *
* Output     : -                                                            *
* Modifies   : -                                                            *
*---------------------------------------------------------------------------*
* Description: Deallocates the mail send to a task. The mail is deallocated *
*              after the task has executed.                                 *
****************************************************************************/
void DeAllocateMailRecord(void)
{
   unsigned long irq_flags __attribute__((unused));

   //DEB_TRC("DeAllocateMailPacket: First=%p Next=%p\n", FirstMailInQueuePtr, NextFreePositionPtr);
   // protect global mail variables
   DisableMailInterrupt(irq_flags);

   FirstMailInQueuePtr += (((MailQueueType*)FirstMailInQueuePtr)->w16MailLength + sizeof(MailQueueType) + MAIL_TAIL_SIZE);
   if(FirstMailInQueuePtr == NextFreePositionPtr)
   {
      // Reset MailQueue
      FirstMailInQueuePtr = MailBuffer;
      NextFreePositionPtr = MailBuffer;
   }
   else if(((MailQueueType*) FirstMailInQueuePtr)->w16MailLength == 0)
   {
      // If the length is set to 0, wrap around.
      FirstMailInQueuePtr = MailBuffer;
   }
   EnableMailInterrupt(irq_flags);
   //DEB_TRC("->DeAllocateMailPacketFin: First=%p Next=%p\n", FirstMailInQueuePtr, NextFreePositionPtr);
}

/****************************************************************************
* Name       : SendMail                                                     *
* Input      : TaskId:  Receiving task                                      *
*              Length:  Length of mail                                      *
*              MailPtr: Pointer to mail data                                *
* Output     : -                                                            *
* Modifies   : -                                                            *
*---------------------------------------------------------------------------*
* Description: Send a predefined mail                                       *
****************************************************************************/
#ifdef MAIL_RUECKVERFOLGUNG
void _MRV_SendMail(TaskIdentifier eDestTaskId,uint16 w16Length,MailType *MailPtr, char *File, unsigned Line)
#else //MAIL_RUECKVERFOLGUNG
void SendMail(TaskIdentifier eDestTaskId,uint16 w16Length,MailType *MailPtr)
#endif //MAIL_RUECKVERFOLGUNG
{
   MailType* NewMailPtr;

   if(down_interruptible(&user_lock_sema)) {
       printk(KERN_ERR "user_lock_sem interrupted");
   }

   if ((NewMailPtr = AllocateMailPacket(eDestTaskId, w16Length))) {
     memcpy(NewMailPtr, MailPtr, w16Length);                 // Copy data into mail
     #ifdef MAIL_RUECKVERFOLGUNG
     _MRV_DeliverMail(NewMailPtr, File, Line);
     #else //MAIL_RUECKVERFOLGUNG
     DeliverMail(NewMailPtr);
     #endif //MAIL_RUECKVERFOLGUNG
   }

   up(&user_lock_sema);
}
#if defined(__KERNEL__)
/*-------------------------------------------------------------------------------------*\
 * MailPtr: points to complete mail including the leading MailQueueType part
\*-------------------------------------------------------------------------------------*/
#ifdef MAIL_RUECKVERFOLGUNG
void _MRV_SendMailRaw(MailType *MailPtr, char *File, unsigned Line)
#else //MAIL_RUECKVERFOLGUNG
void SendMailRaw(MailType *MailPtr)
#endif //MAIL_RUECKVERFOLGUNG
{
   MailType* NewMailPtr;

   if ( NULL == MailPtr )
   {
        DEB_ERR("[PCM] invalid MailPtr\n" );
        return ;
   }

   if ((NewMailPtr = AllocateMailPacket (NULL_TASK, ((MailQueueType *) MailPtr)->w16MailLength))) {
     memcpy( NewMailPtr - sizeof(MailQueueType),
             MailPtr,
             (( MailQueueType * ) MailPtr)->w16MailLength + sizeof( MailQueueType ));                 // Copy data into mail
     #ifdef MAIL_RUECKVERFOLGUNG
     _MRV_DeliverMail( NewMailPtr , File, Line);
     #else //MAIL_RUECKVERFOLGUNG
     DeliverMail( NewMailPtr );
     #endif //MAIL_RUECKVERFOLGUNG
   }
}
#endif
/****************************************************************************
* Name       : SendMailP0                                                   *
* Input      : TaskId:              Receiving task                          *
*              PrimitiveIdentifier: Primitive to send                       *
* Output     : -                                                            *
* Modifies   : -                                                            *
*---------------------------------------------------------------------------*
* Description: Send a mail consisting only of a primitive                   *
****************************************************************************/
#ifdef MAIL_RUECKVERFOLGUNG
void _MRV_SendMailP0(TaskIdentifier eDestTaskId, PrimitiveType PrimitiveIdentifier, char *File, unsigned Line)
#else //MAIL_RUECKVERFOLGUNG
void SendMailP0(TaskIdentifier eDestTaskId, PrimitiveType PrimitiveIdentifier)
#endif //MAIL_RUECKVERFOLGUNG
{
   #ifdef MAIL_RUECKVERFOLGUNG
   _MRV_SendMail(eDestTaskId, sizeof(PrimitiveType), (MailType *)&PrimitiveIdentifier, File, Line);
   #else //MAIL_RUECKVERFOLGUNG
   SendMail(eDestTaskId, sizeof(PrimitiveType), (MailType *)&PrimitiveIdentifier);
   #endif //MAIL_RUECKVERFOLGUNG
}

/****************************************************************************
* Name       : SendMailP1                                                   *
* Input      : TaskId:              Receiving task                          *
*              PrimitiveIdentifier: Primitive to send                       *
*              Parm1:               Data byte                               *
* Output     : -                                                            *
* Modifies   : -                                                            *
*---------------------------------------------------------------------------*
* Description: Send a mail consisting of a primitive and 1 data byte        *
****************************************************************************/
#ifdef MAIL_RUECKVERFOLGUNG
void _MRV_SendMailP1(TaskIdentifier eDestTaskId, PrimitiveType PrimitiveIdentifier, uint8 Parm1, char *File, unsigned Line)
#else //MAIL_RUECKVERFOLGUNG
void SendMailP1(TaskIdentifier eDestTaskId, PrimitiveType PrimitiveIdentifier, uint8 Parm1)
#endif //MAIL_RUECKVERFOLGUNG
{
   recSendMailP1Type tmp;
   tmp.PrimitiveIdentifier = PrimitiveIdentifier;
   tmp.bParm1 = Parm1;
   #ifdef MAIL_RUECKVERFOLGUNG
   _MRV_SendMail(eDestTaskId, sizeof(recSendMailP1Type), (MailType *) &tmp, File, Line);
   #else //MAIL_RUECKVERFOLGUNG
   SendMail(eDestTaskId, sizeof(recSendMailP1Type), (MailType *) &tmp);
   #endif //MAIL_RUECKVERFOLGUNG
}

/****************************************************************************
* Name       : SendMailP2                                                   *
* Input      : TaskId:              Receiving task                          *
*              PrimitiveIdentifier: Primitive to send                       *
*              Parm1:               Data byte 1                             *
*              Parm2:               Data byte 2                             *
* Output     : -                                                            *
* Modifies   : -                                                            *
*---------------------------------------------------------------------------*
* Description: Send a mail consisting of a primitive and 2 data byte        *
****************************************************************************/
#ifdef MAIL_RUECKVERFOLGUNG
void _MRV_SendMailP2(TaskIdentifier eDestTaskId, PrimitiveType PrimitiveIdentifier, uint8 Parm1, uint8 Parm2, char *File, unsigned Line)
#else //MAIL_RUECKVERFOLGUNG
void SendMailP2(TaskIdentifier eDestTaskId, PrimitiveType PrimitiveIdentifier, uint8 Parm1, uint8 Parm2)
#endif //MAIL_RUECKVERFOLGUNG
{
      recSendMailP2Type tmp;
   tmp.PrimitiveIdentifier = PrimitiveIdentifier;
   tmp.bParm1 = Parm1;
   tmp.bParm2 = Parm2;
   #ifdef MAIL_RUECKVERFOLGUNG
   _MRV_SendMail(eDestTaskId, sizeof(recSendMailP2Type), (MailType *) &tmp, File, Line);
   #else //MAIL_RUECKVERFOLGUNG
   SendMail(eDestTaskId, sizeof(recSendMailP2Type), (MailType *) &tmp);
   #endif //MAIL_RUECKVERFOLGUNG
}

/****************************************************************************
* Name       : SendMailP3                                                   *
* Input      : TaskId:              Receiving task                          *
*              PrimitiveIdentifier: Primitive to send                       *
*              Parm1:               Data byte 1                             *
*              Parm2:               Data byte 2                             *
*              Parm3:               Data byte 3                             *
* Output     : -                                                            *
* Modifies   : -                                                            *
*---------------------------------------------------------------------------*
* Description: Send a mail consisting of a primitive and 3 data byte        *
****************************************************************************/
#ifdef MAIL_RUECKVERFOLGUNG
void _MRV_SendMailP3(TaskIdentifier eDestTaskId, PrimitiveType PrimitiveIdentifier, uint8 Parm1, uint8 Parm2, uint8 Parm3, char *File, unsigned Line)
#else //MAIL_RUECKVERFOLGUNG
void SendMailP3(TaskIdentifier eDestTaskId, PrimitiveType PrimitiveIdentifier, uint8 Parm1, uint8 Parm2, uint8 Parm3)
#endif //MAIL_RUECKVERFOLGUNG
{
   recSendMailP3Type tmp;
   tmp.PrimitiveIdentifier = PrimitiveIdentifier;
   tmp.bParm1 = Parm1;
   tmp.bParm2 = Parm2;
   tmp.bParm3 = Parm3;
   #ifdef MAIL_RUECKVERFOLGUNG
   _MRV_SendMail(eDestTaskId, sizeof(recSendMailP3Type), (MailType *) &tmp, File, Line);
   #else //MAIL_RUECKVERFOLGUNG
   SendMail(eDestTaskId, sizeof(recSendMailP3Type), (MailType *) &tmp);
   #endif //MAIL_RUECKVERFOLGUNG
}

#ifdef SENDMAIL_P4_ENABLE
/****************************************************************************
* Name       : SendMailP4                                                   *
* Input      : TaskId:              Receiving task                          *
*              PrimitiveIdentifier: Primitive to send                       *
*              Parm1:               Data byte 1                             *
*              Parm2:               Data byte 2                             *
*              Parm3:               Data byte 3                             *
*              Parm4:               Data byte 4                             *
* Output     : -                                                            *
* Modifies   : -                                                            *
*---------------------------------------------------------------------------*
* Description: Send a mail consisting of a primitive and 4 data byte        *
****************************************************************************/
#ifdef MAIL_RUECKVERFOLGUNG
void _MRV_SendMailP4(TaskIdentifier eDestTaskId, PrimitiveType PrimitiveIdentifier, uint8 Parm1, uint8 Parm2, uint8 Parm3, uint8 Parm4, char *File, unsigned Line)
#else //MAIL_RUECKVERFOLGUNG
void SendMailP4(TaskIdentifier eDestTaskId, PrimitiveType PrimitiveIdentifier, uint8 Parm1, uint8 Parm2, uint8 Parm3, uint8 Parm4)
#endif //MAIL_RUECKVERFOLGUNG
{
   recSendMailP4Type tmp;
   tmp.PrimitiveIdentifier = PrimitiveIdentifier;
   tmp.bParm1 = Parm1;
   tmp.bParm2 = Parm2;
   tmp.bParm3 = Parm3;
   tmp.bParm4 = Parm4;
   #ifdef MAIL_RUECKVERFOLGUNG
   _MRV_SendMail(eDestTaskId, sizeof(recSendMailP4Type), (MailType *) &tmp, File, Line);
   #else //MAIL_RUECKVERFOLGUNG
   SendMail(eDestTaskId, sizeof(recSendMailP4Type), (MailType *) &tmp);
   #endif //MAIL_RUECKVERFOLGUNG
}
#endif

/*-------------------------------------------------------------------------------------*\
 * just for debugging
 * MailPtr: points to mail body behind MailQueueType
\*-------------------------------------------------------------------------------------*/
#ifdef MAIL_RUECKVERFOLGUNG
void _MRV_DeliverMail( MailType *MailPtr, char *File, unsigned Line)
#else //MAIL_RUECKVERFOLGUNG
void DeliverMail( MailType *MailPtr)
#endif //MAIL_RUECKVERFOLGUNG
{

#ifdef MAIL_RUECKVERFOLGUNG
    UNUSED_PARAM(MailPtr);
    UNUSED_PARAM(File);
    UNUSED_PARAM(Line);
#endif
    UNUSED_PARAM(MailPtr);
}


/****************************************************************************
* Name       : InternalInitOs                                               *
* Input      : -                                                            *
* Output     : -                                                            *
* Modifies   : -                                                            *
*---------------------------------------------------------------------------*
* Description: Initializes the variables of the kernel                      *
*              If memory is initialized to 0, most can be removed           *
****************************************************************************/
void InternalInitOs(void)
{
   TaskIdentifier c1;

   memset( MailBuffer, 0x00, sizeof( MailBuffer ));

   c1=(TaskIdentifier)0;
   while(TaskDefinitionTable[c1].TaskId != NULL_TASK)     // find noreceiver task
   {
      if(TaskDefinitionTable[c1].TaskId==RECEIVER_NOT_DEFINED_TASK)
      {
         NoReceiverTaskIdInTable = c1;
         break;
      }
      c1++;
   }

//   CHECKVALUE(NoReceiverTaskIdInTable==NO_TASK, "os_fast.c RECEIVER_NOT_DEFINED_TASK missing in task definition table osdefn_*.c");

   for(c1=(TaskIdentifier)0;c1<NUMBER_OF_TASKS;c1++)                         // Setting all tasks to no receiver task
   {
      TaskArr[c1] = NoReceiverTaskIdInTable;
   }
   c1=(TaskIdentifier)0;
   while(TaskDefinitionTable[c1].TaskId != NULL_TASK)     // Setting tasks from task table active
   {
      TaskArr[TaskDefinitionTable[c1].TaskId] = c1;
      c1++;
   }


   os_RandomXorVar = 0x0D;

   os_RandomBoardSpecificXor = 0;
}

/****************************************************************************
* Name       : main                                                         *
* Input      : -                                                            *
* Output     : -                                                            *
* Modifies   : -                                                            *
*---------------------------------------------------------------------------*
* Description: Main function of the programme                               *
****************************************************************************/
#if defined(__KERNEL__)
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void InitRfpiReq(void)
{
    TaskIdentifier              OrgCurrentTask = CurrentTask;

    CurrentTask = UI_TASK;
    SendMailP0(FP_CCF_TASK, RFPI_REQ);
    StartTimer (RFPI_REQ_TIMER, 2 * T1_SEC); //2 Sekunden
    CurrentTask = OrgCurrentTask;
}
#endif
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void dect_os_init( void)
{
   TaskIdentifier eTaskCounter = (TaskIdentifier)0;

   DEB_INFO( "dect_os_init\n" );

   InitTimerSystem();                  // Initialize timer system
   InternalInitOs();                   // Initialize kernel
   EepromInit();

   while(TaskDefinitionTable[eTaskCounter].TaskId!=NULL_TASK)
   {
      CurrentTask = (TaskIdentifier)TaskDefinitionTable[eTaskCounter].TaskId;           // Call init function of all tasks
      TaskDefinitionTable[eTaskCounter].InitFunc();
      DEB_INFO( "dect_os_init: InitFunc called for TaskId 0x%02X\n", CurrentTask );
      eTaskCounter++;
   }
   PostInit();
#if defined(USE_MAIL_LOG)
   mail_log_init( );
#endif
   InitRfpiReq();
}

void dect_os_deinit( void)
{
    EepromDeinit();
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void dect_os_main_handle_timer (void)
{
    RunMailTimerSystem();    // Call timer system
    RunFunctionTimerSystem();
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void dect_os_main_loop( void )
{
      unsigned long irq_flags __attribute__((unused));

      /* InternalIdleFunction();  // Idle loop: check mailqueue */

      DisableMailInterrupt(irq_flags);  // protect mail pointers

      /* look for new mails in rx queue -> send to system */
      pcmdrv_check_rx_mails( );
      EnableMailInterrupt(irq_flags);

      if(down_interruptible(&user_lock_sema)) {
         printk(KERN_ERR "user_lock_sem interrupted");
      }
      if(FirstMailInQueuePtr != NextFreePositionPtr)
      {
         up(&user_lock_sema);

         // Call Task scheduler
         Os_Dispatcher((uint8*)FirstMailInQueuePtr);

         // Deacllocate mail
         DeAllocateMailRecord();          // Deallocate mail.
      }
      else
      {
         up(&user_lock_sema);
      }
}


/*******************************************************************************
*  FUNCTION:
*
*  INPUTS  : MailDataPtr
*  OUTPUTS :
*  RETURNS :
*
*  DESCRIPTION:
*******************************************************************************/
void Os_Dispatcher(uint8 *MailDataPtr)
{

   CurrentTask = ((MailQueueType *)MailDataPtr)->eDestTask;
   // Ensure that task is defined and that destination is valid
   if((TaskArr[CurrentTask]==NoReceiverTaskIdInTable) || (((MailQueueType *)MailDataPtr)->eDestTask >= NUMBER_OF_TASKS))
   {
      CurrentTask = RECEIVER_NOT_DEFINED_TASK;
      /* ((MailQueueType *)MailDataPtr)->eDestTask = RECEIVER_NOT_DEFINED_TASK; */
   }


   #ifdef USE_GLOBAL_MAIL_PTR
      MailPtr = ((uint8 *)MailDataPtr) + sizeof(MailQueueType);
   #endif
   // Call Task function

#ifdef USE_MAIL_LOG
   mail_log(((MailQueueType *)MailDataPtr)->eOrgTask, 
            ((MailQueueType *)MailDataPtr)->eDestTask, 
            MailDataPtr + sizeof( MailQueueType ), 
            ((MailQueueType *)MailDataPtr )->w16MailLength, 
            NULL );
#endif
   TaskDefinitionTable[TaskArr[CurrentTask]].LoopFunc( ( MailType *)( ( ( uint8 *)MailDataPtr) + sizeof( MailQueueType)), 
                                                       ( uint16)( (MailQueueType *)MailDataPtr)->w16MailLength);
}


/****************************************************************************
*  FUNCTION: Os_GetMailInfo
*
*  INPUTS  : pMail         : Pointer to mail
*  OUTPUTS : pMailLength   : Length of mail
*            pOrgTask      : Originating task
*            pDestTask     : Destination task
*  RETURNS : none
*
*  DESCRIPTION: Returns the length of a mail, orginating task ans destination
*               task
****************************************************************************/
void os_GetMailInfo( MailType *pMail,
                     uint16 *pMailLength,
                     TaskIdentifier *pOrgTask,
                     TaskIdentifier *pDestTask )
{
  // Setup pointer to MailHeader
  MailQueueType *pMailHead = (MailQueueType *)(((uint8 *)pMail) - sizeof(MailQueueType));
  // Return Length if not NULL
  if(pMailLength != NULL)
  {
     *pMailLength = pMailHead->w16MailLength;
  }
  // Return Originator if not NULL
  if(pOrgTask != NULL)
  {
     *pOrgTask = pMailHead->eOrgTask;
  }
  // Return Destination if not NULL
  if(pDestTask != NULL)
  {
     *pDestTask = pMailHead->eDestTask;
  }
}

/***************************************************************************\
* End of Module
\***************************************************************************/



