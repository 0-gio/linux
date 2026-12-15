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
#include "driver/os_src/rtxdef.h"
#include "driver/os_src/ierror.h"
#include "driver/os_src/projcfg.h"
#include "driver/os_src/linux_debug.h"
#include "driver/os_src/dect_debug.h"

// Kernel
#include "driver/os_src/kernel.h"
#include "driver/os_src/error.h"
#include <linux/pcmlink_ul.h>

// Standard library
#include <linux/string.h>
#include <linux/slab.h>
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

  if(tmp == NULL)
  {
     DEB_ERR("No memory to enqueue\n");
     return NULL;
  }
  // setup length
  tmp->w16Length = w16DataSize;

  if(DataPtr != NULL)
  {
     // copy data
     memcpy(((uint8*)tmp) + sizeof(QueueStorage), DataPtr, w16DataSize);
  }
  // Insert element
  tmp->NextPtr=NULL;

  pcmlink_tasklet_control( pcmlink_tasklet_control_enter_critical );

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
  pcmlink_tasklet_control( pcmlink_tasklet_control_leave_critical );

  // Advance to data
  tmp++;
  //return pointer to data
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
  pcmlink_tasklet_control( pcmlink_tasklet_control_enter_critical );
  if(rec->FirstPtr == NULL)
  {
     DEB_ERR("Error_RunTimeError(ERROR_OS_QUEUE__NO_BLOCKS_IN_QUEUE)");
  }
  else
  {
     QueueStorage *tmpqe;

     tmpqe = rec->FirstPtr;
     rec->FirstPtr = tmpqe->NextPtr;
     Free(tmpqe);
  }
  pcmlink_tasklet_control( pcmlink_tasklet_control_leave_critical );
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
   QueueStorage *TempPtr;

   pcmlink_tasklet_control( pcmlink_tasklet_control_enter_critical );
   TempPtr = rec->FirstPtr;
   while ((TempPtr != NULL ) && (bOffset != 0x00))
   {
      TempPtr = TempPtr->NextPtr;
      bOffset--;
   }

   if(TempPtr == NULL)
   {
      pcmlink_tasklet_control( pcmlink_tasklet_control_leave_critical );
      return(NULL);
   }
   else
   {
      if(w16Length != NULL)
      {
         *w16Length = TempPtr->w16Length;
      }
      pcmlink_tasklet_control( pcmlink_tasklet_control_leave_critical );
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

