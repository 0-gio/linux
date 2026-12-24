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
#include <rtxdef.h>
#include <projcfg.h>

// Kernel
#include <kernel.h>

#include <eeprom.h>

// Product includes
#include <osdef.h>
#include <interrup.h>
#include <portdef.h>
#include <iError.h>

#ifdef PCCOMPILE
  #include <win32sim\debug\dbg_intf.h>
#endif

#ifdef RTX_EAI_SUPPORT
  #include <IRtxEai.h>
/* #undef RTX_EAI_LOG_TRACE_SUPPORT */
#endif

#ifdef EMULATOR_MAIL_TRACE
  #include <iEmulator.h>
#endif

#ifdef MODULE_TEST
  #include <imodtest.h>
#endif

// Standard library
#include <string.h>

#include <ipcm.h>
#include <ipcmdrv.h>
#include <dsp_dat.h>
#ifdef USE_SIGMA_DELTA
#include <Idspdrv.h>
#endif

#include <serial.h>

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

#if !defined(NDEBUG)
/* #define MAIL_MAX_MAILS        TRUE */
#define MAIL_OVERWRITE_CHECK  TRUE
#endif

#if defined(USE_STUB_OS_STATUS)
stub_status_ctrl_t g_stub_status_ctrl;
#endif


/****************************************************************************
*                             Macro definitions                             *
*****************************************************************************/
#ifndef OS_MAILBUFFERSIZE
#define OS_MAILBUFFERSIZE 2048        // 2048 bytes mail buffer size
#endif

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
#if defined(MAIL_MAX_MAILS) || defined(MAIL_MAX_BYTES) || defined(MAIL_MAX_SIZE)
   void Os_LogMailDebug(void);
#else
   #define Os_LogMailDebug()
#endif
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

#if defined(CODE_OVERLAY)
 #pragma dataseg=SEG_OS_DATA_MAIL_OVERLAYABLE_FIXED
  __no_init uint8 MailBuffer[OS_MAILBUFFERSIZE];
 #pragma dataseg=default  
#else 
 #pragma dataseg=SEG_OS_DATA_MAIL
  __no_init uint8 MailBuffer[OS_MAILBUFFERSIZE];
 #pragma dataseg=default  
#endif

uint16 os_w16Length;

// pointers to mail queue
volatile uint8* NextFreePositionPtr    = MailBuffer;
volatile uint8* FirstMailInQueuePtr    = MailBuffer;

// Current task identifier
volatile TaskIdentifier CurrentTask;

#ifdef PCCOMPILE
uint8 bTestModeFlag = FALSE;
#endif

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

/****************************************************************************
*                            Function prototypes                            *
****************************************************************************/
/* declarations of global subroutines */
extern void InitIO(void);
extern void init_StartInterrupts(void);

void Os_Dispatcher(uint8 *MailDataPtr);

void Os_Idle(void);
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
#ifdef USE_STUB_OS_STATUS
   int buffer_usage;
#endif

   // Check if DeliverMail has not been called
   #ifdef DELIVER_MAIL_CHECK
      // Increment counter
      Os_DeliverMailCounter++;
   #endif

   #ifdef MAIL_MAX_SIZE
      DisableMailInterrupt();    // protect w16MaxMailSize
      // Update max size
      if(w16Size > w16MaxMailSize)
      {
         w16MaxMailSize = w16Size;

         #ifdef MAIL_MAX_SIZE__TASK_LOG
            Os_MaxMailTask = CurrentTask;
         #endif
         os_UpdateLogParameters = TRUE;
      }
      EnableMailInterrupt();
   #endif

   #ifdef MAIL_MAX_MAILS
      DisableMailInterrupt();   // protect variables
      w16NoOfAllocatedMails++;  // increment
      // Update max size
      if(w16NoOfAllocatedMails > w16MaxMailsAllocated)
      {
         w16MaxMailsAllocated = w16NoOfAllocatedMails;
         os_UpdateLogParameters = TRUE;
         /* PRINTF( "max. mails: %x\n", w16MaxMailsAllocated ); */
      }
      EnableMailInterrupt();
   #endif

   #ifdef MAIL_MAX_BYTES
      DisableMailInterrupt();   // protect variables
      w16NoOfUsedBytes += (uint16)w16MailRecordSize;    // increment
      // Update max size
      if(w16NoOfUsedBytes > w16MaxUsedBytes)
      {
         w16MaxUsedBytes = w16NoOfUsedBytes;
         os_UpdateLogParameters = TRUE;
      }
      EnableMailInterrupt();
   #endif

   DisableMailInterrupt();       // Protect mail pointers

   MailRecordPtr = (MailQueueType *)NextFreePositionPtr;
   NextFreePositionPtr += w16MailRecordSize;        // move next pointer

   if(NextFreePositionPtr > (&MailBuffer[OS_MAILBUFFERSIZE] - sizeof(MailRecordPtr->w16MailLength)))  // end of buffer, wrap around ?
   {
      #ifdef MAIL_OVERWRITE_CHECK
      // If FirstPtr is larger than MailRecordPtr then the mail that FirstPtr points at will be overwriten.
      if(MailRecordPtr >= (MailQueueType*) FirstMailInQueuePtr)
      {
         // do not wrap if FirstMail == MailBuffer because overwrite will not be detected
         if(FirstMailInQueuePtr != MailBuffer)
         {
      #endif
            MailRecordPtr->w16MailLength = 0;     // this is the mark for wrap around
            MailRecordPtr = (MailQueueType *)MailBuffer;  // move to first byte in mail buffer
            NextFreePositionPtr = MailBuffer + w16MailRecordSize;
      #ifdef MAIL_OVERWRITE_CHECK
         }
         else
         {
            // Reset NextPtr to original position
            NextFreePositionPtr -= w16MailRecordSize;
            // Store debug in Eeprom
            Os_LogMailDebug();
            Error_RunTimeError(ERROR_OS_MAIL_QUEUE_FULL);
            return NULL; //Added for improved debugging
         }
      }
      else
      {
         // Reset NextPtr to original position
         NextFreePositionPtr -= w16MailRecordSize;
         // Store debug in Eeprom
         Os_LogMailDebug();
         Error_RunTimeError(ERROR_OS_MAIL_QUEUE_FULL);
         return NULL; //Added for improved debugging
      }
      #endif
   }

   #ifdef MAIL_OVERWRITE_CHECK
   if((MailRecordPtr<(MailQueueType*) FirstMailInQueuePtr)&&(FirstMailInQueuePtr<=NextFreePositionPtr))
   {
      // Reset NextPtr to original position
      NextFreePositionPtr -= w16MailRecordSize;
      // Store debug in Eeprom
      Os_LogMailDebug();
      Error_RunTimeError(ERROR_OS_MAIL_QUEUE_FULL);
      return NULL; //Added for improved debugging
   }
   #endif

   EnableMailInterrupt();

   #ifdef MAIL_TAIL
      memset(((uint8*)MailRecordPtr) + (sizeof(MailQueueType) + w16Size),
             MAIL_TAIL_VALUE,
             MAIL_TAIL_SIZE);
   #endif

   // fill info in mail header
   MailRecordPtr->w16MailLength  = w16Size;
   MailRecordPtr->eOrgTask       = CurrentTask;
   #ifdef MODULE_TEST
     // if CurrentTask is tested and eDestTaskId
     // matches the interface of the test then
     // the mail is routed to mod_test_task which
     // will send the mail via busmail to the ModtestApplication
     if( ModTestExpSendMailEnabled() &&
       ( ModTestRouteDest(CurrentTask, eDestTaskId) ) )
     {
       MailRecordPtr->eDestTask = MOD_TEST_TASK;
     }
     else
     {
       MailRecordPtr->eDestTask = eDestTaskId;
     }
   #else
     MailRecordPtr->eDestTask = eDestTaskId;
   #endif
   // return pointer
   #ifdef USE_STUB_OS_STATUS
   DisableMailInterrupt();
   // Update max size
   buffer_usage =  NextFreePositionPtr - FirstMailInQueuePtr;
   if ( buffer_usage < 0 )
       buffer_usage += sizeof( MailBuffer );
   if ( buffer_usage > g_stub_status_ctrl.data.mail_buffer_usage )
   {
      g_stub_status_ctrl.data.mail_buffer_usage = buffer_usage;
      g_stub_status_ctrl.changed = 1;
      /* PRINTF( "mail_buffer_usage: %x\n", buffer_usage ); */
   }
   EnableMailInterrupt();
   #endif  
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
   #ifdef MAIL_TAIL
      if(0 != memcmp((uint8 *)(FirstMailInQueuePtr + sizeof(MailQueueType) + ((MailQueueType*)FirstMailInQueuePtr)->w16MailLength),bMailTailArray,MAIL_TAIL_SIZE))
      {
            // Store debug in Eeprom
            Os_LogMailDebug();
            Error_RunTimeError(ERROR_OS_MAIL_TAIL_OVERWRITE);
            return; //Added for improved debugging
      }
   #endif

   #ifdef MAIL_MAX_MAILS
      // protect variables
      DisableMailInterrupt();
      // increment
      w16NoOfAllocatedMails--;
      // Free interrupt
      EnableMailInterrupt();
   #endif

   #ifdef MAIL_MAX_BYTES
      DisableMailInterrupt();       // protect variables
//      w16NoOfUsedBytes = (uint16)(w16NoOfUsedBytes - sizeof(MailQueueType) + ((MailQueueType*)FirstMailInQueuePtr)->w16MailLength + MAIL_TAIL_SIZE);
      w16NoOfUsedBytes -= (uint16)(sizeof(MailQueueType) + ((MailQueueType*)FirstMailInQueuePtr)->w16MailLength + MAIL_TAIL_SIZE);
      EnableMailInterrupt();
   #endif

   // protect global mail variables
   DisableMailInterrupt();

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
   EnableMailInterrupt();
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
void SendMail(TaskIdentifier eDestTaskId,uint16 w16Length,MailType *MailPtr)
{
   MailType* NewMailPtr;

   NewMailPtr = AllocateMailPacket(eDestTaskId, w16Length);
   memcpy(NewMailPtr, MailPtr, w16Length);                 // Copy data into mail
   DeliverMail(NewMailPtr);
}
#if defined(AVM_STUB)
/*-------------------------------------------------------------------------------------*\
 * MailPtr: points to complete mail including the leading MailQueueType part
\*-------------------------------------------------------------------------------------*/
void SendMailRaw(MailType *MailPtr)
{
   MailType* NewMailPtr;

   if ( NULL == MailPtr )
   {
        PRINTF( "ERROR: SendMailRaw\n" );
        return ;
   }
   NewMailPtr = AllocateMailPacket( NULL_TASK, (( MailQueueType * ) MailPtr)->w16MailLength );
   if ( NULL == NewMailPtr )
   {
        /* RtxEaiPrintf( "ERROR: AllocateMailPacket\n" );         */
        return ;
   }
   memcpy( NewMailPtr - sizeof(MailQueueType), 
           MailPtr, 
           (( MailQueueType * ) MailPtr)->w16MailLength + sizeof( MailQueueType ));                 // Copy data into mail
   DeliverMail( NewMailPtr );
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
void SendMailP0(TaskIdentifier eDestTaskId, PrimitiveType PrimitiveIdentifier)
{
   SendMail(eDestTaskId, sizeof(PrimitiveType), (MailType *)&PrimitiveIdentifier);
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
void SendMailP1(TaskIdentifier eDestTaskId, PrimitiveType PrimitiveIdentifier, uint8 Parm1)
{
   recSendMailP1Type tmp;
   tmp.PrimitiveIdentifier = PrimitiveIdentifier;
   tmp.bParm1 = Parm1;
   SendMail(eDestTaskId, sizeof(recSendMailP1Type), (MailType *) &tmp);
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
void SendMailP2(TaskIdentifier eDestTaskId, PrimitiveType PrimitiveIdentifier, uint8 Parm1, uint8 Parm2)
{
   recSendMailP2Type tmp;
   tmp.PrimitiveIdentifier = PrimitiveIdentifier;
   tmp.bParm1 = Parm1;
   tmp.bParm2 = Parm2;
   SendMail(eDestTaskId, sizeof(recSendMailP2Type), (MailType *) &tmp);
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
void SendMailP3(TaskIdentifier eDestTaskId, PrimitiveType PrimitiveIdentifier, uint8 Parm1, uint8 Parm2, uint8 Parm3)
{
   recSendMailP3Type tmp;
   tmp.PrimitiveIdentifier = PrimitiveIdentifier;
   tmp.bParm1 = Parm1;
   tmp.bParm2 = Parm2;
   tmp.bParm3 = Parm3;
   SendMail(eDestTaskId, sizeof(recSendMailP3Type), (MailType *) &tmp);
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
void SendMailP4(TaskIdentifier eDestTaskId, PrimitiveType PrimitiveIdentifier, uint8 Parm1, uint8 Parm2, uint8 Parm3, uint8 Parm4)
{
   recSendMailP4Type tmp;
   tmp.PrimitiveIdentifier = PrimitiveIdentifier;
   tmp.bParm1 = Parm1;
   tmp.bParm2 = Parm2;
   tmp.bParm3 = Parm3;
   tmp.bParm4 = Parm4;
   SendMail(eDestTaskId, sizeof(recSendMailP4Type), (MailType *) &tmp);
}
#endif

/****************************************************************************
* Name       : DeliverMail                                                  *
* Input      :                                                              *
* Output     :                                                              *
* Modifies   : -                                                            *
*---------------------------------------------------------------------------*
* Description: Performs overwrite check.                                    *
****************************************************************************/
#if defined(MAIL_TAIL) || defined(DELIVER_MAIL_CHECK)
#error *************** TESTERROR, file: ./Modules/Kernel/OS/os.c, line: 609
   void DeliverMail(MailType *MailPtr)
   {
      #ifdef DELIVER_MAIL_CHECK
         // Release flag
         Os_DeliverMailCounter--;
      #endif

      #ifdef MAIL_TAIL
      // Check mail tail
      if(0 != memcmp(((uint8 *)MailPtr) + (((MailQueueType *)(((uint8 *)MailPtr)-sizeof(MailQueueType)))->w16MailLength), bMailTailArray, MAIL_TAIL_SIZE))
      {
         // Store debug in Eeprom
         Os_LogMailDebug();
         Error_RunTimeError(ERROR_OS_MAIL_TAIL_OVERWRITE);
         return; //Added for improved debugging
      }
      #endif
   }
#else
/* DeliverMail() ist in kernel.h wegdefiniert */
#endif

/****************************************************************************
* Name       : InternalInitOs                                               *
* Input      : -                                                            *
* Output     : -                                                            *
* Modifies   : -                                                            *
*---------------------------------------------------------------------------*
* Description: Initializes the variables of the kernel                      *
*              If memory is initialized to 0, most can be removed           *
****************************************************************************/
void InternalInitOs(void) @ "LOWLEVELINIT"
{
   TaskIdentifier c1;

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

   #ifdef DELIVER_MAIL_CHECK
      // Release flag
      Os_DeliverMailCounter = INITIAL_MAIL_CHECK_VALUE;
   #endif

   // Read mail parameters from eeprom
   #ifdef MAIL_MAX_BYTES
      #ifdef RTXOS_DEBUG__NO_EEPROM
         w16MaxUsedBytes = 0;
      #else
         EepromRead(EEPROM_MAX_NO_OF_MAIL_BYTES_USED, sizeof(uint16), (uint8*)&w16MaxUsedBytes);
      #endif
      w16NoOfUsedBytes = 0;
   #endif
   #ifdef MAIL_MAX_MAILS
      #ifdef RTXOS_DEBUG__NO_EEPROM
         w16MaxMailsAllocated = 0;
      #else
         EepromRead(EEPROM_MAX_NO_OF_MAILS_ALLOCATED, sizeof(uint16), (uint8*)&w16MaxMailsAllocated);
      #endif
      w16NoOfAllocatedMails = 0;
   #endif
   #ifdef MAIL_MAX_SIZE
      #ifdef RTXOS_DEBUG__NO_EEPROM
         w16MaxMailSize = 0;
      #else
         EepromRead(EEPROM_MAX_MAIL_SIZE, sizeof(uint16), (uint8*)&w16MaxMailSize);
         #ifdef MAIL_MAX_SIZE__TASK_LOG
            EepromRead(EEPROM_MAX_MAIL_TASK, sizeof(uint8), (uint8*)&Os_MaxMailTask);
         #endif
      #endif
   #endif

   // Initialize os_RandomXorVar
   #ifdef OS_RANDOM_SEED_IN_EEPROM
   // Initialize it from Eeprom to ensure it is not the same at each
   // startup. Otherwise random numbers generated in init tasks and other
   // deterministic places are always the same.
   os_RandomXorVar = EepromReadByte(EEPROM_RANDOM_SEED);
   EepromWriteByte(EEPROM_RANDOM_SEED, os_RandomXorVar + 1);
   #else
   os_RandomXorVar = 0x0D;
   #endif

   // Initailize os_RandomBoardSpecificXor
   #ifdef OS_RANDOM_BOARD_SPECIFIC_XOR
   {
      uint8 i;

      //
      for(i=0;i<PROJCFG__OS_RANDOM_BOARD_SPECIFIC_XOR_LENGTH;i++)
      {
         os_RandomBoardSpecificXor ^= EepromReadByte((uint16)(PROJCFG__OS_RANDOM_BOARD_SPECIFIC_XOR_INDEX + i));
      }
   }
   #else
   os_RandomBoardSpecificXor = 0;
   #endif
}

/****************************************************************************
* Name       : main                                                         *
* Input      : -                                                            *
* Output     : -                                                            *
* Modifies   : -                                                            *
*---------------------------------------------------------------------------*
* Description: Main function of the programme                               *
****************************************************************************/
#ifdef PCCOMPILE
    void Main(void)
#else
    C_TASK void main(void)
#endif
{
   DisableInterrupt();
   TaskIdentifier eTaskCounter = (TaskIdentifier)0;

#if defined(PCM_LOAD_TEST)
   void pcm_link_test( void );
   static unsigned int load_cnt = 0;
#endif

#ifndef NO_HW
   InitIO();
#endif
#if defined (OS_STACK_DEBUG) || defined (OS_ISTACK_DEBUG)
#error *************** TESTERROR, file: ./Modules/Kernel/OS/os.c, line: 759
   Init_Stack();                       // Initialize stack module
#endif
#if !defined(NO_ALLOC_NO_QUEUE)
   Init_Alloc();                       // Initialize alloc module
#endif /*--- #if !defined(NO_ALLOC_NO_QUEUE) ---*/
   InitTimerSystem();                  // Initialize timer system
   InternalInitOs();                   // Initialize kernel

   #ifdef HIGHRES_TIMER_SUPPORT
#error *************** TESTERROR, file: ./Modules/Kernel/OS/os.c, line: 767
     InitHighResTimerSystem();         // Initialize 1 ms timer system
   #endif

   #ifdef RTX_EAI_SUPPORT
     RtxEaiInit();
   #endif

   #ifdef EMULATOR_MAIL_TRACE
     InitMailLog();
   #endif

   PreInit();
   /* Ab hier darf wegen CODE-overlay kein Code mehr in LOWLEVELINIT aufgerufen werden! */
   while(TaskDefinitionTable[eTaskCounter].TaskId!=NULL_TASK)
   {
      CurrentTask = (TaskIdentifier)TaskDefinitionTable[eTaskCounter].TaskId;           // Call init function of all tasks
      TaskDefinitionTable[eTaskCounter].InitFunc();
      eTaskCounter++;
   }
   // enable all interrupts
#ifdef POTS_CHIP_INTEGRATION
   void pots_init( void );
   pots_init( );
#endif
#ifdef USE_SIGMA_DELTA
   spi_init( ); 
#endif
   init_StartInterrupts();

#if defined(CODE_OVERLAY)
#ifdef AVM_STUB_DEBUG
   SerialInit (SERIAL_115200);
#endif
   /* Ab hier darf kein Code mehr in LOWLEVELINIT_2 aufgerufen werden! */
   extern void ResetTraceAndDataQueue(void);
   ResetTraceAndDataQueue();
#endif
#ifdef AVM_PRODTEST
void print_link_info( void );
    print_link_info( );
#endif
   
   #ifdef PCCOMPILE
      debug_EnterCriticalSection();
   #endif

   #ifndef PCCOMPILE
     EnableInterrupt();
   #endif

#ifdef USE_SIGMA_DELTA
   spi_start( );
#endif
   for(;;)
   {
      RunMailTimerSystem();    // Call timer system
      #ifdef HIGHRES_TIMER_SUPPORT
#error *************** TESTERROR, file: ./Modules/Kernel/OS/os.c, line: 810
        RunHighResTimerSystem();
      #endif

      CHECK_MAILQUEUESIZE_AND_MAILTIMERTICK_FOR_HIGHCLOCK;

      InternalIdleFunction();  // Idle loop

      DisableMailInterrupt();  // protect mail pointers

      if(FirstMailInQueuePtr != NextFreePositionPtr)
      {
         EnableMailInterrupt();

         // Call Task scheduler
         Os_Dispatcher((uint8*)FirstMailInQueuePtr);

         /* mails going over PCM link may be suspended -> dont remove from queue */ 
         if ( CurrentTask != PCM_TASK || (( MailQueueType * ) FirstMailInQueuePtr )->eOrgTask == NO_TASK )
         {
             DeAllocateMailRecord();          // Deallocate mail.
         }
         /* else : hier rotiert die loop bis pcmdrv_enqueue_tx( ) erfolgreich ist */ 
      }
      else
      {  /* mail queue empty */ 

         EnableMailInterrupt();
#if defined(USE_DTMF_GEN)
         dsp_dtmf_trigger( );
#endif
#if defined(PCM_LOAD_TEST)
         if ( g_pcmdrv_up && && ( load_cnt++ & 0xf ) == 0xf )
             pcm_link_test( );
#endif
#if defined(USE_STUB_OS_STATUS)
         if ( g_stub_status_ctrl.changed )
            pcm_send_os_status( );
#endif
         // Call idle OS function
         Os_Idle();

#if !defined(NO_ALLOC_NO_QUEUE)
         // Call idle alloc function
         Alloc_Idle();
#endif /*--- #if !defined(NO_ALLOC_NO_QUEUE) ---*/


#if defined (OS_STACK_DEBUG) || defined (OS_ISTACK_DEBUG)
         // Call idle stack function
         Stack_Idle();
#endif

        #ifdef PROM
        #ifndef OS_DO_NOT_USE_POWER_SAVING_SLEEP
        // Power saving sleep implementation
#if defined(AVM_STUB_DEBUG)
        while(SerialIsEmpty() && (FirstMailInQueuePtr == NextFreePositionPtr) && (MailTimerTick == 0))
#else
        while((FirstMailInQueuePtr == NextFreePositionPtr) && (MailTimerTick == 0))
#endif
        {
           SET_SYSTEM_LOWCLOCK;
           #ifdef SET_PORT__KERNEL_IDLE
           SET_PORT__KERNEL_IDLE;
           #endif
           #if __IAR_SYSTEMS_ICC__ >= 5
#if defined (SC14488) || defined (SC14441)
    if ( ee_id_mode & 0x01 ) pcmdrv_slic_handler( );
#endif
/*            __asm("WAIT"); // Compiler bug in Betaversion !!! TEST */   
           #else
           __wait_for_interrupt();
           #endif
        }
        #ifdef CLEAR_PORT__KERNEL_IDLE
        CLEAR_PORT__KERNEL_IDLE;
        #endif
        #endif // OS_DO_NOT_USE_POWER_SAVING_SLEEP
        #endif // PROM
      }
   } // while (true)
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
   #if defined(EMULATOR_MAIL_TRACE) || defined(RTX_EAI_LOG_TRACE_SUPPORT)
      uint8 bSender;
      uint16 w16Length;
      uint8 *DataPtr;
   #endif

   CurrentTask = ((MailQueueType *)MailDataPtr)->eDestTask;
   // Ensure that task is defined and that destination is valid
   if((TaskArr[CurrentTask]==NoReceiverTaskIdInTable) || ( CurrentTask >= NUMBER_OF_TASKS ))
   {
      CurrentTask = RECEIVER_NOT_DEFINED_TASK;   /* send to PCM_TASK */ 
   }

   #if defined(EMULATOR_MAIL_TRACE) || defined(RTX_EAI_LOG_TRACE_SUPPORT)
      bSender = ((MailQueueType *)MailDataPtr)->eOrgTask;
      w16Length = (uint16) ((MailQueueType *)MailDataPtr)->w16MailLength;
      os_w16Length = w16Length;
      DataPtr = (((uint8 *)MailDataPtr) + sizeof(MailQueueType));
   #endif

   #ifdef RTX_EAI_LOG_TRACE_SUPPORT
      if (bSender == TIMER_INTERRUPT_TASK)
      {
        bSender = bSender;
      }
      RtxEaiLogMail(
        bSender,                                          // uint8 Sender
        ((MailQueueType *)MailDataPtr)->eDestTask,        // uint8 Receiver
        ((recDataType*) DataPtr)->PrimitiveIdentifier,    // uint16 Primitive
        w16Length,                                        // uint16 MailLength
        DataPtr                                           // uint8 *MailPtr
      );
   #endif

   #ifdef USE_GLOBAL_MAIL_PTR
      MailPtr = ((uint8 *)MailDataPtr) + sizeof(MailQueueType);
   #endif
    
    // Call Task function
    TaskDefinitionTable[TaskArr[CurrentTask]].LoopFunc( ( MailType *)( ( ( uint8 *)MailDataPtr) + sizeof( MailQueueType)), 
                                                        ( uint16)( (MailQueueType *)MailDataPtr)->w16MailLength);
}
/*******************************************************************************
*  FUNCTION: Os_Idle
*
*  INPUTS  :
*  OUTPUTS :
*  RETURNS : none
*
*  DESCRIPTION:
*******************************************************************************/
void Os_Idle(void)
{
   // Store debug in Eeprom
   Os_LogMailDebug();
   #ifdef DELIVER_MAIL_CHECK
      if(Os_DeliverMailCounter != INITIAL_MAIL_CHECK_VALUE)
      {
         Error_RunTimeError(ERROR_OS_MAIL_DELIVERMAIL_NOT_CALLED);
         return; //Added for improved debugging
      }
   #endif
}
/*******************************************************************************
*  FUNCTION: Os_Idle
*
*  INPUTS  :
*  OUTPUTS :
*  RETURNS : none
*
*  DESCRIPTION:
*******************************************************************************/
#if defined(MAIL_MAX_MAILS) || defined(MAIL_MAX_BYTES) || defined(MAIL_MAX_SIZE)
void Os_LogMailDebug(void)
{
   // Update mail log parameters
   if(os_UpdateLogParameters == TRUE)
   {
      #ifndef RTXOS_DEBUG__NO_EEPROM
         #ifdef MAIL_MAX_BYTES
            EepromWrite(EEPROM_MAX_NO_OF_MAIL_BYTES_USED, sizeof(uint16), (uint8*)&w16MaxUsedBytes);
         #endif
         #ifdef MAIL_MAX_MAILS
            EepromWrite(EEPROM_MAX_NO_OF_MAILS_ALLOCATED, sizeof(uint16), (uint8*)&w16MaxMailsAllocated);
         #endif
         #ifdef MAIL_MAX_SIZE
            EepromWrite(EEPROM_MAX_MAIL_SIZE, sizeof(uint16), (uint8*)&w16MaxMailSize);
            #ifdef MAIL_MAX_SIZE__TASK_LOG
               EepromWrite(EEPROM_MAX_MAIL_TASK, sizeof(uint8), (uint8*)&Os_MaxMailTask);
            #endif
         #endif
      #endif
      // Clear flag
      os_UpdateLogParameters = FALSE;
   }
}
#endif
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
/****************************************************************************
*  FUNCTION: os_GetCurrentTask
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: Returns the Task Id. for the current task
****************************************************************************/
TaskIdentifier os_GetCurrentTask(void)
{
  return CurrentTask;
}
#if !defined(AVM_STUB)
/****************************************************************************
*  FUNCTION: os_RandomGenerator
*
*  INPUTS  : DataPtr - Pointer to first byte out of X
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: Fills random values into X bytes pointed to by DataPtr
****************************************************************************/
void os_RandomGenerator(uint8 *DataPtr, uint8 NoOfBytes)
{
   uint8 i;

   for(i=0;i<NoOfBytes;i++)
   {
      // XOR with
      os_RandomXorVar ^= os_RandomBoardSpecificXor;
      // return byte to caller
      *DataPtr = (uint8)(((uint8)FreeRunCounter) ^ os_RandomXorVar);
      // Update pointer
      DataPtr++;
      // Update os_RandomXorVar
      os_RandomXorVar = (uint8)(os_RandomXorVar + 0x0D);
   }
}
#endif

#ifdef OS_MAILQUEUE_DUMP_SUPPORT
/*******************************************************************************
*  FUNCTION:
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION:
*******************************************************************************/
uint8 Os_DumpMailQueue(uint8 ForwardFlag)
{
   // Move FirstPtr into local var
   uint8* TempFirstPtr = (uint8*)FirstMailInQueuePtr;

   // Check if MailPtr shall be forwarded
   if(ForwardFlag == TRUE)
   {
      // Move MailPtr to next mail
      TempFirstPtr += (((MailQueueType*)TempFirstPtr)->w16MailLength + sizeof(MailQueueType) + MAIL_TAIL_SIZE);
      // Check if MailPtr shall be wrapped
      if((((MailQueueType*) TempFirstPtr)->w16MailLength == 0) && (TempFirstPtr != NextFreePositionPtr))
      {
         // If the length is set to 0, wrap around.
         TempFirstPtr = MailBuffer;
      }
   }

   // loop while mails are present in the mailqueue
   while(TempFirstPtr != NextFreePositionPtr)
   {
      // Dump current mail on serial link
      uint8  bSender   = ((MailQueueType *)TempFirstPtr)->eOrgTask;
      uint8  bReceiver = ((MailQueueType *)TempFirstPtr)->eDestTask;
      uint16 w16Length = (uint16) ((MailQueueType *)TempFirstPtr)->w16MailLength;
      uint8* DataPtr   = (((uint8 *)TempFirstPtr) + sizeof(MailQueueType));

      {
         uint8 returnValue = rdbg_LogRemoteMail(bSender, bReceiver, w16Length, DataPtr, TEST_MAILTRACE_TRACE_INPUT_MAIL_IND);

         if(returnValue == FALSE)
         {
            // Mail was not delivered to debug interface - Terminate the while loop
            break;
         }
      }

      // Move MailPtr to next mail
      TempFirstPtr += (((MailQueueType*)TempFirstPtr)->w16MailLength + sizeof(MailQueueType) + MAIL_TAIL_SIZE);
      // Check if MailPtr shall be wrapped
      if((((MailQueueType*) TempFirstPtr)->w16MailLength == 0) && (TempFirstPtr != NextFreePositionPtr))
      {
         // If the length is set to 0, wrap around.
         TempFirstPtr = MailBuffer;
      }
   }

   if(TempFirstPtr != NextFreePositionPtr)
   {
      // More mails present
      return(TRUE);
   }
   else
   {
      // All mails on queue have been forwarded to debug interface
      return(FALSE);
   }
}
#endif



/***************************************************************************\
* End of Module
\***************************************************************************/
