/****************************************************************************
*  Program/module: OSDEF.C                                                  *
*  Description:                                                             *
*                                                                           *
*  Programmer: FM                                                           *
*  Created: <DATE>  <TIME>                                                  *
*  Last update: 030213 13:23:18                                             *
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

$Author:   JMO  $
$Date:   19 Aug 2004 10:34:30  $
$Revision:   1.12  $
*
*/

/****************************************************************************
*                              Include files                                *
****************************************************************************/
// Mandatory includes
#include "driver/os_src/rtxdef.h"
#include "driver/os_src/projcfg.h"
#include "driver/os_src/portdef.h"
#include "driver/os_src/osdef.h"
#include "driver/os_src/dspcfg.h"

// Kernel
#include "driver/os_src/kernel.h"


// Interfaces
// #include "driver/os_src/busmail.h"
#include "driver/os_src/eeprom.h"
#include "driver/dect_src/idspfp.h"
#include "driver/os_src/ipcm.h"

#ifndef PCCOMPILE
  /* #include <stdio.h> */
#endif

#ifdef RTX_EAI_SUPPORT
  #include "driver/os_src/irtxeai.h"
#endif
/****************************************************************************
*                             Macro definitions                             *
****************************************************************************/
#define DECLARE_TASK( ti, t ) extern void ti(void); extern void t(uint8* MailPtr);
#define DECLARE_TASK_OPEN( ti, t ) extern void ti( void); extern void t( uint8* MailPtr, ...);
#define INSTANCIATE_TASK( tid, ti, t ) { tid, ti, t }

/****************************************************************************
*                                Enumerations                               *
****************************************************************************/

/****************************************************************************
*                              Type definitions                             *
****************************************************************************/
/****************************************************************************
*                              Global variables                             *
****************************************************************************/

DECLARE_TASK( TbHandleTaskInit,           TbHandleTask        )
DECLARE_TASK( os_x_NoReceiverTaskInit,    os_x_NoReceiverTask )

// New protocol tasks.
DECLARE_TASK( FpCcTaskInit,               FpCcTask            )
DECLARE_TASK( FpLcTaskInit,               FpLcTask            )
DECLARE_TASK( FpMmTaskInit,               FpMmTask            )
DECLARE_TASK( AuthTaskInit,               AuthTask            )
DECLARE_TASK( FpCcfTaskInit,              FpCcfTask           )
DECLARE_TASK( SwitchCtrlTaskInit,         SwitchCtrlTask      )
DECLARE_TASK( BsMmiTaskInit,              BsMmiTask           )

// Add New basic tasks here.
DECLARE_TASK( PageTaskInit, PageTask                          )
DECLARE_TASK( LineMapTaskInit,            LineMapTask         )
DECLARE_TASK( ProtocolMapTaskInit,        ProtocolMapTask     )

// Add New Costumer tasks here.
DECLARE_TASK_OPEN( FpUIInit,              FpUI                )
DECLARE_TASK( pcm_TaskInit,               pcm_Task )
DECLARE_TASK( ProdTestTaskInit,           ProdTestTask        )
//------------------------------------------------------------------------------
//Define tasks
//------------------------------------------------------------------------------

const ActiveTaskType TaskDefinitionTable[] =
{
  //----------------------------------------------------------------------------
  //                TASK NAME                   TASK INIT.-PROCEDURE       TASK PROCEDURE
  //----------------------------------------------------------------------------
  INSTANCIATE_TASK( FP_DLC_LCE_TASK,            FpLcTaskInit,              ( ProcPtrArg ) FpLcTask             ),
  INSTANCIATE_TASK( FP_CC_TASK,                 FpCcTaskInit,              ( ProcPtrArg ) FpCcTask             ),
  INSTANCIATE_TASK( FP_MM_TASK,                 FpMmTaskInit,              ( ProcPtrArg ) FpMmTask             ),
  INSTANCIATE_TASK( AUTH_TASK,                  AuthTaskInit,              ( ProcPtrArg ) AuthTask             ),
  INSTANCIATE_TASK( PROTOCOLMAPTASK,            ProtocolMapTaskInit,       ( ProcPtrArg ) ProtocolMapTask      ),
  // Add New Costumer tasks here.
  INSTANCIATE_TASK( UI_TASK,                    FpUIInit,                  FpUI                 ),
  INSTANCIATE_TASK( BASECTRL_TASK,              SwitchCtrlTaskInit,        ( ProcPtrArg ) SwitchCtrlTask       ),
  // Initialization Sequence :  sigdetectask -> linetask -> cliptask
  INSTANCIATE_TASK( BSMMI_TASK,                 BsMmiTaskInit,             ( ProcPtrArg ) BsMmiTask            ),
  INSTANCIATE_TASK( PAGE_TASK,                  PageTaskInit,           ( ProcPtrArg ) PageTask   ),
  INSTANCIATE_TASK( PCM_TASK,  pcm_TaskInit,   ( ProcPtrArg ) pcm_Task ),
  INSTANCIATE_TASK( NULL_TASK,                  NULL,                      NULL                 )
};
/****************************************************************************
*                              Local variables                              *
****************************************************************************/
uint16 crc=0;


extern uint8 LiStatus;


/****************************************************************************
*                            Function prototypes                            *
****************************************************************************/

/****************************************************************************
*                               Implementation                              *
****************************************************************************/

/******************************************************************************
* Name       : UpdateCrc                                                      *
* Input      : Data to update the crc with                                    *
* Output     : The updated crc                                                *
* Modifies   : crc                                                            *
*-----------------------------------------------------------------------------*
* Description: Update the CRC for transmitted and received data using         *
*              the CCITT 16bit algorithm (X^16 + X^12 + X^5 + 1).             *
******************************************************************************/
uint16 UpdateCrc(uint8 data)
{
  crc  = (uint16)((uint8)(crc >> 8) | (crc << 8));
  crc ^= (uint16)data;
  crc ^= (uint16)((uint8)(crc & 0xff) >> 4);
  crc ^= (uint16)((crc << 8) << 4);
  crc ^= (uint16)(((crc & 0xff) << 4) << 1);
  return(crc);
}

/******************************************************************************
* Name       : InternaleIdleFunction                                          *
* Input      : -                                                              *
* Output     : -                                                              *
* Modifies   : -                                                              *
*-----------------------------------------------------------------------------*
* Description: Function run when kernel is idle. Must be short                *
******************************************************************************/
void InternalIdleFunction(void)
{
    CurrentTask = TESTBUS_INTERRUPT_TASK;
}


/******************************************************************************
* Name       : PostInit                                                       *
* Input      : -                                                              *
* Output     : -                                                              *
* Modifies   : -                                                              *
*-----------------------------------------------------------------------------*
* Description: Initialization performed after initialization of tasks         *
******************************************************************************/
void PostInit(void)
{
    // Start RTC function timer
    StartFunctionTimer(SOFTWARE_RTC_TIMER, F10_MS, TIMER__CONTINUOUS_MODE);
}
