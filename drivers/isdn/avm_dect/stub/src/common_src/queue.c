/****************************************************************************
*  Program/file: QUEUE.C
*
*  Copyright (C) by RTX TELECOM A/S, Denmark.
*  These computer program listings and specifications, are the property of
*  RTX TELECOM A/S, Denmark and shall not be reproduced or copied or used in
*  whole or in part without written permission from RTX TELECOM A/S, Denmark.
*
*  Programmer: KM
*
*  MODULE: KERNEL
*  CONTROLLING DOCUMENT: ETS 300 175-3, ETS 300 175-4, ETS 300 175-5, ETS 300 444
*  SYSTEM DEPENDENCIES:
*
*
*  DESCRIPTION: Queue function
*
*
*
*
*
****************************************************************************/

/****************************************************************************
*                                  PVCS info
*****************************************************************************

$Author:   PHN  $
$Date:   Oct 21 2002 11:20:50  $
$Revision:   1.17  $
$Modtime:   Oct 21 2002 11:19:42  $

*/


/****************************************************************************
*                              Include files                                *
****************************************************************************/

// Mandatory includes
#include <rtxdef.h>
#include <projcfg.h>

// Kernel
#include <kernel.h>
#include <error.h>

// Standard library
#include <string.h>

#if !defined(NO_ALLOC_NO_QUEUE)
/****************************************************************************
*                             Macro definitions                             *
****************************************************************************/


/****************************************************************************
*                                Enumerations                               *
****************************************************************************/


/****************************************************************************
*                              Type definitions                             *
****************************************************************************/


/****************************************************************************
*                              Global variables                             *
****************************************************************************/


/****************************************************************************
*                              Local variables                              *
****************************************************************************/


/****************************************************************************
*                            Function prototypes                            *
****************************************************************************/


/****************************************************************************
*                               Implementation                              *
****************************************************************************/
#if defined(TRACE_QUEUE)
#define N_QUEUES 10
QueueRecord *dbg_queues[N_QUEUES]; 
#endif


/****************************************************************************
*  FUNCTION: Enqueue
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION:
****************************************************************************/
void* Queue_EnQueue(QueueRecord *rec, uint16 w16DataSize, uint8 *DataPtr)
{
  QueueStorage *tmp;

  tmp=(QueueStorage *)Alloc((uint16)(sizeof(QueueStorage) + w16DataSize));
  // setup length
  tmp->w16Length = w16DataSize;

  if(DataPtr != NULL)
  {
     // copy data
     memcpy(((uint8*)tmp) + sizeof(QueueStorage), DataPtr, w16DataSize);
  }
  // Insert element
  tmp->NextPtr=NULL;
  if(rec->FirstPtr==NULL)
  {
    rec->FirstPtr=tmp;
  }
  else
  {
    rec->LastPtr->NextPtr = tmp;
  }
  // Setup last pointer to new element
  rec->LastPtr=tmp;

  // Advance to data
  tmp++;
  //return pointer to data
#if defined(TRACE_QUEUE)
  rec->n_enqueued++;
#endif 

  return ((void *)tmp);
}

/****************************************************************************
*  FUNCTION: Dequeue
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION:
****************************************************************************/
void Queue_DeQueue(QueueRecord *rec)
{
  // Check if
  if(rec->FirstPtr == NULL)
  {
     Error_RunTimeError(ERROR_OS_QUEUE__NO_BLOCKS_IN_QUEUE);
  }
  else
  {
     QueueStorage *tmpqe;

     IrqSaveRegister(flags);
     DisableIrqSave(flags);
     tmpqe = rec->FirstPtr;
     rec->FirstPtr = tmpqe->NextPtr;
     EnableIrqSave(flags);
     Free(tmpqe);
#if defined(TRACE_QUEUE)
    rec->n_enqueued--;
#endif 
  }
}
/****************************************************************************
*  FUNCTION: GetElement
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION:
****************************************************************************/
void* Queue_GetElement(QueueRecord *rec, uint16* w16Length, uint8 bOffset)
{
   QueueStorage *TempPtr = rec->FirstPtr;

   while ((TempPtr != NULL ) && (bOffset != 0x00))
   {
      TempPtr = TempPtr->NextPtr;
      bOffset--;
   }

   if(TempPtr == NULL)
   {
      return(NULL);
   }
   else
   {
      if(w16Length != NULL)
      {
         *w16Length = TempPtr->w16Length;
      }
      return((void*)(((uint8*)TempPtr) + sizeof(QueueStorage)));
   }
}

/****************************************************************************
*  FUNCTION: QueueInit
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION:
****************************************************************************/
void Queue_QueueInit(QueueRecord *rec)
{
#if defined(TRACE_QUEUE)
    int i=0;
    while ( i < N_QUEUES )
    {
        if ( dbg_queues[i] == NULL )
        {
            dbg_queues[i] = rec;
            break;
        }
        i++;
    }
    while ( i == N_QUEUES )
        Error_RunTimeError( INVALID_SIZE );
#endif
   rec->FirstPtr = NULL;
   rec->LastPtr  = NULL;
}

/****************************************************************************
*  FUNCTION: FlushQueue
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION:
****************************************************************************/
void Queue_FlushQueue(QueueRecord *rec)
{
   while(rec->FirstPtr != NULL)
   {
      Queue_DeQueue(rec);
   }
}

#endif /*--- #if !defined(NO_ALLOC_NO_QUEUE) ---*/

