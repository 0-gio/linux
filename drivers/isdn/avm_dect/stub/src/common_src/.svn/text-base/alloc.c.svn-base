/****************************************************************************
*  Program/module: alloc.c                                                  *
*  Description:                                                             *
*                                                                           *
*  Programmer: KM                                                           *
*  Created: 981221  16:00:00                                                *
*  Last update: 030328 10:27:51                                             *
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


/****************************************************************************
*                                 PVCS info                                 *
*****************************************************************************

$Author:   LH  $
$Date:   Mar 28 2003 10:36:00  $
$Revision:   1.45  $
$Modtime:   Mar 28 2003 10:27:50  $
$Archive:   J:/sw/MODULES/KERNEL/ALLOC/vcs/alloc.c_v  $
 
*/


/****************************************************************************
*                              Include files                                *
****************************************************************************/

#ifndef PURIFY
// Do not use this implementation when using purify. See kernel.h

// Mandatory includes
#include <rtxdef.h>
#include <projcfg.h>

#if !defined(NO_ALLOC_NO_QUEUE)
// Kernel
#include <kernel.h>
#ifndef RTXOS_DEBUG__NO_EEPROM
  #include <eeprom.h>
#endif
#include <ipcm.h>
#include <serial.h>

// Product includes
#include <error.h>
#include <string.h>
#if defined(HEAP_SUPPORT_TRACK_ALLOC)
#include <stdio.h> //printf
#include <portdef.h> //WATCHDOG_REG
#endif

#include <interrup.h> 

/****************************************************************************
*                             Macro definitions                             *
****************************************************************************/
#ifdef USE_STUB_OS_STATUS
#define BYTES_DEBUG            TRUE
#endif

#ifndef OS_NUMBER_OF_HEAPBLOCKS
/* #define OS_NUMBER_OF_HEAPBLOCKS 128        // Number of heap block's */
#define OS_NUMBER_OF_HEAPBLOCKS 64        // Number of heap block's
#endif
#ifndef OS_HEAPBLOCK_SIZE
#define OS_HEAPBLOCK_SIZE       32        // Heap block size
#endif

#define HEAPSIZE (OS_NUMBER_OF_HEAPBLOCKS*OS_HEAPBLOCK_SIZE)            // Number of byte's on the heap

// All blocks that are free will be identified as the NULL_TASK
#define BLOCK_FREE NULL_TASK
// Do only search
#define NO_OF_HEAP_SEARCHES 2

#define HEAP_HEADER_SIZE (sizeof(struct HeapBlockType))           // wSize of header on heap block

#ifdef TAIL_DEBUG
   #define TAIL_PATTERN 0xDD
   #define TAIL_SIZE    3
#else
   #define TAIL_PATTERN 0xDD
   #define TAIL_SIZE    0
#endif

#ifdef FILL_DEBUG
   #define FILL_PATTERN 0xAA
#endif

#ifndef NO_INIT
  #define NO_INIT
#endif


/****************************************************************************
*                                Enumerations                               *
****************************************************************************/


/****************************************************************************
*                              Type definitions                             *
****************************************************************************/
typedef struct HeapBlockType         // Definition on heap block header
{
   TaskIdentifier Task;              // The Task that allocated the heap block, if Task is 0xFF the block is free
   uint16 w16Size;                   // w16Size of heap block in bytes                 Max 64kB
} HeapBlockType;

/* #define TRACE_HEAP */
#if defined(TRACE_HEAP)
struct HeapBlockType *dbg_heap_blocks[0x50];
#endif

/****************************************************************************
*                              Global variables                             *
****************************************************************************/
#if defined(HEAP_SUPPORT_TRACK_ALLOC)
uint8 AllocTriggerLoaded = 0;
uint8 AllocPrintTrigger  = 0xFF;
uint8 AllocCounter       = 0;
#endif

#ifdef REALLOC_DEBUG
uint16 uiGoodReallocs   = 0;
uint16 uiBadReallocs    = 0;
#endif

#if defined(TAIL_DEBUG) || defined(FILL_DEBUG)
   struct HeapBlockType *ptErrorHeapBlock;      // Pointer to heapblock
#endif

#ifdef BLOCKS_DEBUG
   uint16 w16HeapBlockCounter;         // Number of heap block's
   uint16 w16MaxNoOfHeapBlocks;        // Max number of heap block's
   uint16 w16MinNoOfHeapBlocks;        // Min number of heap block's
#endif

#ifdef BYTES_DEBUG
   uint16 w16BytesAllocated;           // Number of used bytes
   uint16 w16MaxBytesAllocated;        // Max number of used bytes
#endif

#ifdef BLOCKS_ALLOCATED_DEBUG
   uint16 w16BlocksAllocated;          // Number of allocated heap blocks
   uint16 w16MaxBlocksAllocated;       // Max number of allocated blocks
#endif

#ifdef HEAP_DEBUG__MAX_HEAP_BLOCK_SIZE
   uint16 w16MaxHeapBlockSize;
   #ifdef HEAP_DEBUG__MAX_HEAP_BLOCK_SIZE_TASK_ID
      TaskIdentifier HeapDebug_MaxHeapBlockSizeTaskId;
   #endif
#endif



#if __IAR_SYSTEMS_ICC__ >= 5           // New pragma for new IAR compiler 
#pragma dataseg=SEG_OS_DATA_HEAP
__no_init uint8 abHeap[HEAPSIZE];    // Heap memory area
#pragma dataseg=default
#else
#pragma memory=dataseg(SEG_OS_DATA_HEAP)
  NO_INIT uint8 abHeap[HEAPSIZE];            // Heap memory area
#pragma memory=default
#endif     

struct HeapBlockType* ptGlobalHeapBlock = (struct HeapBlockType*)abHeap;     // Pointer to next free block

uint8 AllocSearchCounter; // Search counter

/****************************************************************************
*                              Local variables                              *
****************************************************************************/

/****************************************************************************
*                            Function prototypes                            *
****************************************************************************/
void TailCheck(struct HeapBlockType* ptHeapBlock, uint16 ErrorCode);
void FillCheck(struct HeapBlockType* ptHeapBlock, uint16 ErrorCode);

/****************************************************************************
*                               Implementation                              *
****************************************************************************/

/******************************************************************************
* Name       : Alloc_Idle                                                     *
* Input      : -                                                              *
* Output     : -                                                              *
* Modifies   : Heap                                                           *
*-----------------------------------------------------------------------------*
* Description: Updates Eeprom with Alloc parameters                           *
******************************************************************************/
void Alloc_Idle(void)
{
    return ;
}
/******************************************************************************
* Name       : Init_Alloc                                                     *
* Input      : -                                                              *
* Output     : -                                                              *
* Modifies   : Heap                                                           *
*-----------------------------------------------------------------------------*
* Description: Initializes the heap                                           *
******************************************************************************/
void Init_Alloc(void)
{
   uint16 i;

   struct HeapBlockType *ptHeapBlock = (struct HeapBlockType*)abHeap;      // Pointer to heapblock's

#if defined(TRACE_HEAP)
   for ( i=0; i<sizeof(dbg_heap_blocks)/sizeof(struct HeapBlockType *); i++ )
   {
       dbg_heap_blocks[i] = NULL;
   }
#endif

   // Split heap in blocks before start of kernel
   for(i=0;i<OS_NUMBER_OF_HEAPBLOCKS;i++)
   {
      ptHeapBlock->w16Size = OS_HEAPBLOCK_SIZE;
      ptHeapBlock->Task    = BLOCK_FREE;

      #ifdef FILL_DEBUG
         // Fill user data with Fill pattern
         memset(((uint8*)ptHeapBlock) + HEAP_HEADER_SIZE, FILL_PATTERN, ptHeapBlock->w16Size - (HEAP_HEADER_SIZE + TAIL_SIZE));
      #endif
      #ifdef TAIL_DEBUG
         // Fill tail with Tail pattern
         memset(((uint8*)ptHeapBlock) + (ptHeapBlock->w16Size - TAIL_SIZE),TAIL_PATTERN,TAIL_SIZE);
      #endif

      ptHeapBlock = (struct HeapBlockType*)((uint8*)ptHeapBlock + OS_HEAPBLOCK_SIZE);
   }
      #ifdef HEAP_DEBUG__MAX_HEAP_BLOCK_SIZE
         #ifdef RTXOS_DEBUG__NO_EEPROM
            w16MaxHeapBlockSize= 0;
         #else
            EepromRead(EEPROM_MAX_HEAP_BLOCK_SIZE, sizeof(uint16), (uint8*) &w16MaxHeapBlockSize);
            #ifdef HEAP_DEBUG__MAX_HEAP_BLOCK_SIZE_TASK_ID
               EepromRead(EEPROM_MAX_HEAP_BLOCK_SIZE_TASK_ID, sizeof(uint8), (uint8*) &HeapDebug_MaxHeapBlockSizeTaskId);
            #endif
         #endif
      #endif
     #ifdef BLOCKS_ALLOCATED_DEBUG
        #ifdef RTXOS_DEBUG__NO_EEPROM
           w16MaxBlocksAllocated = 0;
        #else
           EepromRead(EEPROM_MAX_NO_OF_HEAP_BLOCKS_ALLOCATED, sizeof(uint16), (uint8*) &w16MaxBlocksAllocated);
        #endif
        w16BlocksAllocated = 0;
     #endif
     #ifdef BYTES_DEBUG
        w16BytesAllocated = 0;
        #ifdef RTXOS_DEBUG__NO_EEPROM
           w16MaxBytesAllocated = 0;
        #else
           EepromRead(EEPROM_MAX_NO_OF_HEAP_BYTES_ALLOCATED, sizeof(uint16), (uint8*)&w16MaxBytesAllocated);
        #endif
     #endif
     #ifdef BLOCKS_DEBUG
        // Initialise blockcounter
        w16HeapBlockCounter = OS_NUMBER_OF_HEAPBLOCKS;

        #ifdef RTXOS_DEBUG__NO_EEPROM
           w16MaxNoOfHeapBlocks = 0;
           w16MinNoOfHeapBlocks = 0;
        #else
           // Initialise Max/Min blockcounters
           EepromRead(EEPROM_MAX_NO_OF_HEAP_BLOCKS, sizeof(uint16), (uint8*)&w16MaxNoOfHeapBlocks);
           EepromRead(EEPROM_MIN_NO_OF_HEAP_BLOCKS, sizeof(uint16), (uint8*)&w16MinNoOfHeapBlocks);
        #endif
     #endif
}

#ifdef CORRECT_RETURN_POINTER
uint16 ErrorInFreePointer(void* Ptr)
{
  struct HeapBlockType *ptHeapBlock;      // Pointer to heapblock
  struct HeapBlockType *ptTempHeapBlock = (struct HeapBlockType*)abHeap;    // Pointer to heapblock

  ptHeapBlock = (struct HeapBlockType*)(((uint8*)Ptr) - HEAP_HEADER_SIZE);

  if(ptHeapBlock->Task == BLOCK_FREE)
  {
     return ERROR_OS_HEAP__BLOCK_NOT_ALLOCATED; //Block already freed
  }

  while((ptTempHeapBlock != ptHeapBlock) && (ptTempHeapBlock < (struct HeapBlockType*)&abHeap[HEAPSIZE]))
  {
     ptTempHeapBlock = (struct HeapBlockType*)(((uint8*)ptTempHeapBlock) + ptTempHeapBlock->w16Size);
  }
  if(ptTempHeapBlock != ptHeapBlock)
  {
     return ERROR_OS_HEAP__WRONG_RETURN_POINTER; //Not a valid block
  }
  return 0x0000;
}
#endif



/******************************************************************************
* Name       : Free                                                           *
* Input      : Pointer to block of memory to free                             *
* Output     :                                                                *
* Modifies   : HEAP                                                           *
*-----------------------------------------------------------------------------*
* Description: Free a block of memory on the heap                             *
******************************************************************************/
void Free(void* Ptr)
{
   struct HeapBlockType *ptHeapBlock;      // Pointer to heapblock
#if defined(TRACE_HEAP)
    uint16 i = 0;
#endif

   ptHeapBlock = (struct HeapBlockType*)(((uint8*)Ptr) - HEAP_HEADER_SIZE);

#if defined(TRACE_HEAP)
    i = 0;
    while ( i<sizeof(dbg_heap_blocks)/sizeof(struct HeapBlockType *))
    {
        if ( dbg_heap_blocks[i] != ptHeapBlock )
        {
            i++;
            continue ;
        }
        dbg_heap_blocks[i] = NULL;
        break;
    }
#endif

   #ifdef BLOCKS_ALLOCATED_DEBUG
      // Check if no blocks are allocated
      if(w16BlocksAllocated == 0)
      {
         Error_RunTimeError(ERROR_OS_HEAP__NO_BLOCKS_ALLOCATED);
         return; //Added for improved debugging
      }
      // Decrement number of blocks allocated
      w16BlocksAllocated--;
   #endif
   #ifdef CORRECT_RETURN_POINTER
   {
      uint16 ErrorValue = ErrorInFreePointer(Ptr);
      if(ErrorValue)
      {
         Error_RunTimeError(ErrorValue);
         return; //Added for improved debugging
      }
   }
   #endif
   #ifdef TAIL_DEBUG
      TailCheck(ptHeapBlock, ERROR_OS_HEAP__TAIL_OVERWRITE_IN_FREE);
   #endif
   #ifdef BYTES_DEBUG
   // Update the number of allocated bytes
   w16BytesAllocated -= (ptHeapBlock->w16Size);
   #endif
   #ifdef FILL_DEBUG
   {
      // Fill user data area with fill pattern
      memset(((uint8*)ptHeapBlock) + HEAP_HEADER_SIZE, FILL_PATTERN, ptHeapBlock->w16Size - (HEAP_HEADER_SIZE + TAIL_SIZE));
   }
   #endif
   // Free block
   ptHeapBlock->Task = BLOCK_FREE;
}
/******************************************************************************
* Name       : Alloc                                                          *
* Input      : size: wSize of block to allocate (Max. BLOCKSIZE-1)             *
* Output     : Pointer to the allocated block                                 *
* Modifies   : Heap                                                           *
*-----------------------------------------------------------------------------*
* Description: Allocate a block of memory on the heap                         *
******************************************************************************/
void *Alloc(uint16 w16InputSize)
{
   // Local variables
   struct HeapBlockType *ptHeapBlock;
#if defined(TRACE_HEAP)
   uint16 i;
#endif

   // calculate the necessary block size once
   uint16 w16NewBlockSize = (uint16)(w16InputSize + HEAP_HEADER_SIZE + TAIL_SIZE);

   #ifdef BLOCKS_ALLOCATED_DEBUG
      w16BlocksAllocated++;
      if(w16BlocksAllocated > w16MaxBlocksAllocated)
      {
         w16MaxBlocksAllocated = w16BlocksAllocated;
      }
   #endif

   #ifdef HEAP_DEBUG__MAX_HEAP_BLOCK_SIZE
      if(w16InputSize > w16MaxHeapBlockSize)
      {
         w16MaxHeapBlockSize = w16InputSize;
         #ifdef HEAP_DEBUG__MAX_HEAP_BLOCK_SIZE_TASK_ID
            HeapDebug_MaxHeapBlockSizeTaskId = CurrentTask;
         #endif
      }
   #endif

   // setup local heap block pointer
   ptHeapBlock = (struct HeapBlockType *)ptGlobalHeapBlock;

   // Initialize search counter
   AllocSearchCounter = 0;

   do
   {
   	  IrqSaveRegister(flags);
	  DisableIrqSave(flags);

      // Is block in use
      if(ptHeapBlock->Task != BLOCK_FREE)
      {
	  	 EnableIrqSave(flags);
         // Block is in use, move HeapBlockPtr to next block
         ptHeapBlock = (struct HeapBlockType*)((uint8*)ptHeapBlock + ptHeapBlock->w16Size);
      }
      else
      {
         // Block is not in use

         if(ptHeapBlock->w16Size >= w16NewBlockSize)
         {
            // Block is large enough
            #ifdef TAIL_DEBUG
               // Check the tail
               TailCheck(ptHeapBlock, ERROR_OS_HEAP__TAIL_OVERWRITE_IN_ALLOC);
            #endif
            #ifdef FILL_DEBUG
               // Check the user data area
               FillCheck(ptHeapBlock,ERROR_OS_HEAP__FILLDATA_OVERWRITE_IN_ALLOC);
            #endif

            // check if block can be split into two blocks
            if(ptHeapBlock->w16Size >= (uint16)(w16NewBlockSize + HEAP_HEADER_SIZE + TAIL_SIZE))
            {
               // Split block
               struct HeapBlockType *ptNewHeapBlock;

               // Setup pointer to next block
               ptNewHeapBlock = (struct HeapBlockType*)((uint8*)ptHeapBlock + w16NewBlockSize);
               // Setup data of new heap block
               ptNewHeapBlock->Task = BLOCK_FREE;
               ptNewHeapBlock->w16Size = (uint16)(ptHeapBlock->w16Size - w16NewBlockSize);

               // Change size on actual block
               ptHeapBlock->w16Size = w16NewBlockSize;

               #ifdef TAIL_DEBUG
                  // Fill tail with Tail pattern
                  memset(((uint8*)ptHeapBlock) + (ptHeapBlock->w16Size - TAIL_SIZE), TAIL_PATTERN, TAIL_SIZE);
               #endif

               #ifdef BLOCKS_DEBUG
               // New heap block made
               w16HeapBlockCounter++;
               if(w16HeapBlockCounter > w16MaxNoOfHeapBlocks)
               {
                  w16MaxNoOfHeapBlocks = w16HeapBlockCounter;
               }
               #endif
            }

            #ifdef BYTES_DEBUG
            // Update the number of allocated bytes
            w16BytesAllocated += (ptHeapBlock->w16Size);
            if(w16BytesAllocated > w16MaxBytesAllocated)
            {
               w16MaxBytesAllocated = w16BytesAllocated;
#ifdef USE_STUB_OS_STATUS
               if ( w16MaxBytesAllocated > g_stub_status_ctrl.data.heap_usage )
               {
                  g_stub_status_ctrl.data.heap_usage = w16MaxBytesAllocated;
                  g_stub_status_ctrl.changed = 1;
                  /* PRINTF( "heap_usage: %x\n", g_stub_status_ctrl.data.heap_usage ); */
               }
#endif  
            }
            #endif

            // Allocate block so no one else use it
            ptHeapBlock->Task = CurrentTask;

            #if defined(HEAP_SUPPORT_TRACK_ALLOC)
            AllocCounter++;
            if(AllocCounter >= (0xff-BLOCK_FREE))
              AllocCounter = 0x01;
            ptHeapBlock->Task = AllocCounter+BLOCK_FREE;
            if(AllocTriggerLoaded)
            {
              AllocPrintTrigger--;
              if(!AllocPrintTrigger)
              {
                Error_RunTimeError(0xffff);
              }
            }
            #endif
	  	 	EnableIrqSave(flags);


#if defined(TRACE_HEAP)
            i = 0;
            while ( i<sizeof(dbg_heap_blocks)/sizeof(struct HeapBlockType *))
            {
                if ( dbg_heap_blocks[i] != NULL )
                {
                    i++;
                    continue ;
                }
                dbg_heap_blocks[i] = ptHeapBlock;
                break;
            }
#endif
            // return pointer to allocated heap block
            return ((void *)(((uint8*)ptHeapBlock) + HEAP_HEADER_SIZE));
         }
         else
         {
            // Block not large enough
            struct HeapBlockType *ptNextHeapBlock;

            // Setup pointer to next block
            ptNextHeapBlock = (struct HeapBlockType*)((uint8*)ptHeapBlock + ptHeapBlock->w16Size);

            // check next heap block and if heap end has been reached
            if((ptNextHeapBlock->Task == BLOCK_FREE) && (ptNextHeapBlock < (struct HeapBlockType*)&abHeap[HEAPSIZE]))
            {
               // Merge the to block's
               ptHeapBlock->w16Size = (uint16)(ptHeapBlock->w16Size + ptNextHeapBlock->w16Size);

               // Move GlobalHeapBlock pointer away from block that has been removed
               if(ptNextHeapBlock == ptGlobalHeapBlock)
               {
                  ptGlobalHeapBlock = ptHeapBlock;
               }

               // make fill data in new block
               #ifdef FILL_DEBUG
                  // Fill user data with Fill pattern
                  memset(((uint8*)ptHeapBlock) + HEAP_HEADER_SIZE, FILL_PATTERN, ptHeapBlock->w16Size - (HEAP_HEADER_SIZE + TAIL_SIZE));
               #endif

               #ifdef BLOCKS_DEBUG
               // Two heap blocks merged
               w16HeapBlockCounter--;
               // Update MinNumberOfHeapBlocks
               if(w16HeapBlockCounter < w16MinNoOfHeapBlocks)
               {
                  w16MinNoOfHeapBlocks = w16HeapBlockCounter;
               }
               #endif
	  	 	   EnableIrqSave(flags);
            }
            else
            {
	  	 	   EnableIrqSave(flags);
               // Move HeapBlockPtr to next block
               ptHeapBlock = (struct HeapBlockType*)((uint8*)ptHeapBlock + ptHeapBlock->w16Size);
            }
         }
      }

      // Wrap pointer around if pointer is outside heap
      if(((uint8*)ptHeapBlock) >= ((uint8*)&abHeap[HEAPSIZE]))
      {
         ptHeapBlock = (struct HeapBlockType*)abHeap;
         //Increment Search counter
         AllocSearchCounter++;
      }

   }while(AllocSearchCounter < NO_OF_HEAP_SEARCHES);    // All the heap has been covered at least once

   // No heap avalible
   Error_RunTimeError(ERROR_OS_HEAP__NO_MORE_HEAP);
   return NULL;  // Only for dedug in emulator
}

#ifdef HEAP_SUPPORT_REALLOC
/******************************************************************************
* Name       : Realloc                                                        *
* Input      : void *ptr: The original memory block                           *
* Input      : uint16 newSize: New required size in bytes                     *
* Output     : Pointer to the reallocated (and possibly moved) block          *
* Modifies   : Heap                                                           *
*-----------------------------------------------------------------------------*
* Description: If there is not enough available memory to expand the block to *
* the requested size the return value is NULL and the original block in       *
* unchanged. If newSize is zero and ptr is not NULL the return value is NULL  *
* and the original block is Free'd.                                           *
******************************************************************************/

void *Realloc( void *ptr, uint16 newSize )
{
    uint16          uiAvailBytes;
    HeapBlockType   *ptNextBlock;
    HeapBlockType   *ptHeapBlock;
    uint16          NewBlockSize;

	IrqSaveRegister(flags);
    //
    // Handle some special cases here.
    //
    if ( ptr == NULL )
    {
        return Alloc( newSize );
    }

    if ( newSize == 0 )
    {
        if ( ptr != NULL )
        {
            Free( ptr );
        }

        return NULL;
    }

    //
    // Now for the real realloc work
    //
    ptHeapBlock  = (HeapBlockType *) (((uint8 *) ptr) - HEAP_HEADER_SIZE);
    NewBlockSize = (uint16)(newSize + HEAP_HEADER_SIZE + TAIL_SIZE);
    uiAvailBytes = ptHeapBlock->w16Size;

    ptNextBlock = (HeapBlockType *) ((uint8 *) ptHeapBlock + ptHeapBlock->w16Size);
    
	DisableIrqSave(flags);
    while ( ( uiAvailBytes < NewBlockSize ) && ( ptNextBlock->Task == BLOCK_FREE ) && ( ptNextBlock < (HeapBlockType *) &abHeap[HEAPSIZE] ) )
    {
        uiAvailBytes += ptNextBlock->w16Size;
        ptNextBlock = (HeapBlockType *) ((uint8 *) ptNextBlock + ptNextBlock->w16Size);
    }

    if ( uiAvailBytes >= NewBlockSize )
    {
        HeapBlockType *ptBlock = (HeapBlockType *) ((uint8 *) ptHeapBlock + ptHeapBlock->w16Size);

        #ifdef REALLOC_DEBUG
        uiGoodReallocs++;
        #endif
        #ifdef BYTES_DEBUG
        // Update the number of allocated bytes.
        // Will be incremented later.
        w16BytesAllocated -= ptHeapBlock->w16Size;
        #endif

        //
        // OK there is enough room to expand the block - merge the blocks
        //
        while ( ptBlock != ptNextBlock )
        {
            if ( ptBlock == ptGlobalHeapBlock )
            {
                ptGlobalHeapBlock = ptHeapBlock;
            }

            ptHeapBlock->w16Size += ptBlock->w16Size;

            #ifdef BLOCKS_DEBUG
            // Two heap blocks merged
            w16HeapBlockCounter--;
            // Update MinNumberOfHeapBlocks
            if(w16HeapBlockCounter < w16MinNoOfHeapBlocks)
            {
                w16MinNoOfHeapBlocks = w16HeapBlockCounter;
            }
            #endif
            
            ptBlock = (HeapBlockType *) ((uint8 *) ptHeapBlock + ptHeapBlock->w16Size);
        }

        //
        // Maybe the resulting block is too big - or the request is for a smaller block
        //
        if ( ptHeapBlock->w16Size >= NewBlockSize + HEAP_HEADER_SIZE + TAIL_SIZE )
        {
            //
            // Split block
            //
            HeapBlockType *ptNewHeapBlock = (HeapBlockType *) ( (uint8 *) ptHeapBlock + NewBlockSize );

            // Setup data of new heap block
            ptNewHeapBlock->Task = BLOCK_FREE;
            ptNewHeapBlock->w16Size = (uint16) (ptHeapBlock->w16Size - NewBlockSize);

            // Change size on actual block
            ptHeapBlock->w16Size = NewBlockSize;

            #ifdef TAIL_DEBUG
                // Fill tail with Tail pattern
                memset(((uint8*)ptHeapBlock) + (ptHeapBlock->w16Size - TAIL_SIZE), TAIL_PATTERN, TAIL_SIZE);
            #endif

            #ifdef BLOCKS_DEBUG
            // New heap block made
            w16HeapBlockCounter++;
            if(w16HeapBlockCounter > w16MaxNoOfHeapBlocks)
            {
                w16MaxNoOfHeapBlocks = w16HeapBlockCounter;
            }
            #endif
        }

        #ifdef BYTES_DEBUG
        // Update the number of allocated bytes
        w16BytesAllocated += ptHeapBlock->w16Size;
        if(w16BytesAllocated > w16MaxBytesAllocated)
        {
            w16MaxBytesAllocated = w16BytesAllocated;
        }
        #endif

        #ifdef TAIL_DEBUG
        TailCheck( ptHeapBlock, ERROR_OS_HEAP__TAIL_OVERWRITE_IN_ALLOC );
        #endif

	    EnableIrqSave(flags);
        return ptr;
    }
    else
    {
        //
        // There is not enough room to expand the block.
        // Just Alloc a new one and move the block
        //
        void *newBlock;

	    EnableIrqSave(flags);

        newBlock = Alloc( newSize );
        if ( newBlock != NULL )
        {
            uint16 uiCopy = ptHeapBlock->w16Size - (HEAP_HEADER_SIZE + TAIL_SIZE);
            if ( newSize < uiCopy )
            {
                uiCopy = newSize;
            }
            memcpy( newBlock, ptr, uiCopy );
            Free( ptr );
        }

        #ifdef REALLOC_DEBUG
        uiBadReallocs++;
        #endif

        return newBlock;
    }
}
#endif

#ifdef HEAP_SUPPORT_GETBLOCKSIZE
/******************************************************************************
* Name       : GetHeapBlockSize                                               *
* Input      : void *ptr: Pointer to a memory-block                           *
* Output     : The number of heap-bytes used for the block.                   *
* Modifies   : Nothing                                                        *
*-----------------------------------------------------------------------------*
* Description: Returns the size of the heap-block used to hold the area       *
* pointed to by ptr. The size will always be larger than the number of bytes  *
* requested when allocating the block because of the overhead used for heap   *
* administration.                                                             *
******************************************************************************/

uint16 GetHeapBlockSize( void *ptr )
{
    HeapBlockType   *ptHeapBlock;

    if ( ptr == NULL )
    {
        return 0;
    }
    
    ptHeapBlock  = (HeapBlockType *) (((uint8 *) ptr) - HEAP_HEADER_SIZE);

    return ptHeapBlock->w16Size;
}
#endif

/******************************************************************************
* Name       : TailCheck                                                      *
* Input      :                                                                *
* Output     :                                                                *
* Modifies   :                                                                *
*-----------------------------------------------------------------------------*
* Description:                                                                *
******************************************************************************/
#ifdef TAIL_DEBUG
void TailCheck(struct HeapBlockType *ptHeapBlock, uint16 ErrorCode)
{
   // check block for overwrite in tail
   uint8 i;
   uint8* pbTail;

   pbTail = ((uint8*)ptHeapBlock + (ptHeapBlock->w16Size - TAIL_SIZE));

   for(i=0;i<TAIL_SIZE;i++)
   {
      if(*pbTail != TAIL_PATTERN)
      {
         ptErrorHeapBlock = ptHeapBlock;
         Error_RunTimeError(ErrorCode);
         return; //Added for improved debugging
      }
      pbTail++;
   }
}
#endif
/******************************************************************************
* Name       : TailCheck                                                      *
* Input      :                                                                *
* Output     :                                                                *
* Modifies   :                                                                *
*-----------------------------------------------------------------------------*
* Description:                                                                *
******************************************************************************/
#ifdef FILL_DEBUG
void FillCheck(struct HeapBlockType *ptHeapBlock, uint16 ErrorCode)
{
   // check block for overwrite in fill data
   uint16 i;
   uint8* pbFillData;

   pbFillData = (((uint8*)ptHeapBlock) + HEAP_HEADER_SIZE);
   // Do not overwrite the tail
   for(i=0;i < (uint16)(ptHeapBlock->w16Size - (HEAP_HEADER_SIZE + TAIL_SIZE)); i++)
   {
      if(*pbFillData != FILL_PATTERN)
      {
         ptErrorHeapBlock = ptHeapBlock;
         Error_RunTimeError(ErrorCode);
         return; //Added for improved debugging
      }
      pbFillData++;
   }
}
#endif

#if defined(HEAP_SUPPORT_TRACK_ALLOC)
uint8 AllocStampArray[0xff];

void AllocStampCounter(uint8 StampId)
{ 
  static boolean FirstTime = TRUE;
  if(FirstTime)
  {
    memset(AllocStampArray,0x00,0xff);
    FirstTime = FALSE;
  }
  AllocStampArray[(uint8)(AllocCounter+1)] = StampId;
}  

void AllocReStampCounter(uint8 StampId)
{ 
  AllocStampArray[AllocCounter] = StampId;
}  

/****************************************************************************
*  FUNCTION: AllocPrintAllocCounter
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION:
****************************************************************************/
void AllocPrintAllocCounter(void)
{
  printf("\nAllocCounter:%x;",AllocCounter);
}  
/******************************************************************************
* Name       : Alloc                                                          *
* Input      : size: wSize of block to allocate (Max. BLOCKSIZE-1)             *
* Output     : Pointer to the allocated block                                 *
* Modifies   : Heap                                                           *
*-----------------------------------------------------------------------------*
* Description: Allocate a block of memory on the heap                         *
******************************************************************************/
void AllocPrintInUse(void)
{
   // Local variables
   struct HeapBlockType *ptHeapBlock;

   // setup local heap block pointer
   ptHeapBlock = (struct HeapBlockType *)ptGlobalHeapBlock;

   // Initialize search counter
   AllocSearchCounter = 0;

   do
   {
      // Is block in use
      if(ptHeapBlock->Task != BLOCK_FREE)
      {
         uint8 tmpAllocCnt = ptHeapBlock->Task-BLOCK_FREE;
         printf("\nInUse%x;ID:%x;Ptr:%lx;",tmpAllocCnt, AllocStampArray[tmpAllocCnt], ptHeapBlock);
      }
      
      // Move HeapBlockPtr to next block
      ptHeapBlock = (struct HeapBlockType*)((uint8*)ptHeapBlock + ptHeapBlock->w16Size);

      // Wrap pointer around if pointer is outside heap
      if(((uint8*)ptHeapBlock) >= ((uint8*)&abHeap[HEAPSIZE]))
      {
         ptHeapBlock = (struct HeapBlockType*)abHeap;
         //Increment Search counter
         AllocSearchCounter++;
         AllocSearchCounter++;
      }
      WATCHDOG_REG = 0xFF;
   }while(AllocSearchCounter < NO_OF_HEAP_SEARCHES);    // All the heap has been covered at least once
}

#endif

#ifdef HEAP_USAGE_DEBUG
uint8 PrintHeapUsage(uint8 *data)
{
   // Local variables
   uint16 len = 0;
   struct HeapBlockType *ptHeapBlock;

   // setup local heap block pointer
   ptHeapBlock = (struct HeapBlockType *)ptGlobalHeapBlock;

   // Initialize search counter
   AllocSearchCounter = 0;
   do
   {
      // Is block in use
      if(ptHeapBlock->Task != BLOCK_FREE)
      {
         uint8 tmpAllocCnt = ptHeapBlock->Task-BLOCK_FREE;
         //printf("\nInUse%x;ID:%x;Ptr:%lx;",tmpAllocCnt, AllocStampArray[tmpAllocCnt], ptHeapBlock);
         memcpy(data,(uint8*)&ptHeapBlock->Task, sizeof(uint8));
         data++;
         memcpy(data,(uint8*)&ptHeapBlock->w16Size, sizeof(uint16));
         data += sizeof(uint16);
         len++;
         if( len >= 85 ) // 255/3 = 85 heap blocks
           return len; // trunc.
      }

      // Move HeapBlockPtr to next block
      ptHeapBlock = (struct HeapBlockType*)((uint8*)ptHeapBlock + ptHeapBlock->w16Size);

      // Wrap pointer around if pointer is outside heap
      if(((uint8*)ptHeapBlock) >= ((uint8*)&abHeap[HEAPSIZE]))
      {
         ptHeapBlock = (struct HeapBlockType*)abHeap;
         //Increment Search counter
         AllocSearchCounter++;
         AllocSearchCounter++;
      }
   }while(AllocSearchCounter < NO_OF_HEAP_SEARCHES);    // All the heap has been covered at least once
   return len;
}
#endif


#endif /*--- #if !defined(NO_ALLOC_NO_QUEUE) ---*/
#endif /* ifndef PURIFY */

