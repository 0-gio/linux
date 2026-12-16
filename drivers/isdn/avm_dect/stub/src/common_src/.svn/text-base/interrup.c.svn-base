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
*                                 PVCS info                                 *
*****************************************************************************

$Author:   JJM  $
$Date:   Jan 31 2003 12:12:04  $
$Revision:   1.11  $
$Modtime:   Jan 31 2003 12:08:20  $
*/


/****************************************************************************
*                               Include files                                 
****************************************************************************/

// Standard include section
#include <rtxdef.h>
#include <kernel.h>

// Project/Product configuration include section
#include <intrins.h>
#include <interrup.h>
#include <portdef.h>

// Interface include section
#include <iError.h>

/****************************************************************************
*                              Macro definitions                              
****************************************************************************/
 // Number of entries in table
#define INT_TABLE_SIZE_SC14428 (28)
#define INT_TABLE_SIZE_SC14488 (31)

/****************************************************************************
*                     Enumerations/Type definitions/Structs                   
****************************************************************************/
typedef void (INTERRUPT *IntFuncType) (void);  // 32 bit table entries

/****************************************************************************
*                            Global variables/const                           
****************************************************************************/
extern volatile uint16 TimerIntCounter;
volatile uint32 LastTick;
volatile uint16 LastDelta;

/****************************************************************************
*                            Local variables/const                            
****************************************************************************/


/****************************************************************************
*                          Local Function prototypes                          
****************************************************************************/

INTERRUPT_FUNC(INT_DummyIsr,INT_DUMMY_VECTOR_NR);
#if defined(AVM_STUB) 
INTERRUPT_FUNC(INT_DummyIsr,INT_TRAP0_VECTOR_NR);
INTERRUPT_FUNC(INT_DummyIsr,INT_TRAP2_VECTOR_NR);
INTERRUPT_FUNC(INT_DummyIsr,INT_TRAP3_VECTOR_NR);
INTERRUPT_FUNC(INT_DummyIsr,INT_TRAP4_VECTOR_NR);
INTERRUPT_FUNC(INT_DummyIsr,INT_TRAP5_VECTOR_NR);
INTERRUPT_FUNC(INT_DummyIsr,INT_TRAP6_VECTOR_NR);
INTERRUPT_FUNC(INT_DummyIsr,INT_TRAP7_VECTOR_NR);
INTERRUPT_FUNC(INT_DummyIsr,INT_TRAP8_VECTOR_NR);
INTERRUPT_FUNC(INT_DummyIsr,INT_TRAP9_VECTOR_NR);
INTERRUPT_FUNC(INT_DummyIsr,INT_TRAP10_VECTOR_NR);
INTERRUPT_FUNC(INT_DummyIsr,INT_TRAP11_VECTOR_NR);
INTERRUPT_FUNC(INT_DummyIsr,INT_TRAP12_VECTOR_NR);
INTERRUPT_FUNC(INT_DummyIsr,INT_TRAP13_VECTOR_NR);
INTERRUPT_FUNC(INT_DummyIsr,INT_TRAP14_VECTOR_NR);
INTERRUPT_FUNC(INT_DummyIsr,INT_TRAP15_VECTOR_NR);
#else
INTERRUPT_FUNC(INT_Trap0Isr,INT_TRAP0_VECTOR_NR);
INTERRUPT_FUNC(INT_Trap2Isr,INT_TRAP2_VECTOR_NR);
INTERRUPT_FUNC(INT_Trap3Isr,INT_TRAP3_VECTOR_NR);
INTERRUPT_FUNC(INT_Trap4Isr,INT_TRAP4_VECTOR_NR);
INTERRUPT_FUNC(INT_SvcTrapIsr,INT_TRAP5_VECTOR_NR);
INTERRUPT_FUNC(INT_DvzTrapIsr,INT_TRAP6_VECTOR_NR);
INTERRUPT_FUNC(INT_FlgTrapIsr,INT_TRAP7_VECTOR_NR);
INTERRUPT_FUNC(INT_BPTTrapIsr,INT_TRAP8_VECTOR_NR);
INTERRUPT_FUNC(INT_TRCTrapIsr,INT_TRAP9_VECTOR_NR);
INTERRUPT_FUNC(INT_UNDTrapIsr,INT_TRAP10_VECTOR_NR);
INTERRUPT_FUNC(INT_Trap11Isr,INT_TRAP11_VECTOR_NR);
INTERRUPT_FUNC(INT_Trap12Isr,INT_TRAP12_VECTOR_NR);
INTERRUPT_FUNC(INT_Trap13Isr,INT_TRAP13_VECTOR_NR);
INTERRUPT_FUNC(INT_Trap14Isr,INT_TRAP14_VECTOR_NR);
INTERRUPT_FUNC(INT_ISETrapIsr,INT_TRAP15_VECTOR_NR);
#endif
/****************************************************************************
*                                Implementation                               
****************************************************************************/

/****************************************************************************
*                    SC14428 INTERRUPT DISPATCH TABLE                               
****************************************************************************/
#pragma constseg=INTTABLE
/* #if defined(AVM_STUB) && !defined(AVM_STUB_FLASH) */
#if defined(AVM_STUB)
#ifdef SC14434
const IntFuncType IntTable[INT_TABLE_SIZE_SC14428] =
#elif defined(SC14480) || defined(SC14488) || defined(SC14441)
const IntFuncType IntTable[INT_TABLE_SIZE_SC14488] =
#endif
{
  INT_DummyIsr,                // Reserved
  WD_INTERRUPT_HANDLER,        // NMI
  INT_DummyIsr,                // Reserved
  INT_DummyIsr,                // Reserved
  INT_DummyIsr,                // Reserved
  INT_DummyIsr,              // SVC
  INT_DummyIsr,              // DVZ
  INT_DummyIsr,              // FLG
  INT_DummyIsr,              // BPT
  INT_DummyIsr,              // TRC
  INT_DummyIsr,              // UND
  INT_DummyIsr,               // Reserved
  INT_DummyIsr,               // Illegal address trap
  INT_DummyIsr,               // Reserved
  INT_DummyIsr,               // DBG
  INT_DummyIsr,              // ISE
  INT_DummyIsr,    // ACCESS_INT
  INT_DummyIsr,    // KEYBRD
  INT_DummyIsr,       // P10
  INT_DummyIsr,
  UART_RX_INTERRUPT_HANDLER,   // UART_RI
  UART_TI_INTERRUPT_HANDLER,   // UART TI
  SPI_INTERRUPT_HANDLER,         // SPI 
  TIM0_INTERRUPT_HANDLER,      // TIM0
  TIM1_INTERRUPT_HANDLER,      // TIM1
  CLK100_INTERRUPT_HANDLER,    // CLK100
  DIP_INTERRUPT_HANDLER,       // DIP
#ifdef SC14434
  DSP_INTERRUPT_HANDLER          // DSP 
#elif defined(SC14480) || defined(SC14488) || defined(SC14441)
  INT_DummyIsr,
  INT_DummyIsr,
  DSP_INTERRUPT_HANDLER,          // DSP 
  INT_DummyIsr,
#else
#error invalid config
#endif
};
#else
const IntFuncType IntTable[INT_TABLE_SIZE_SC14428] =
{
  INT_Trap0Isr,                // Reserved
  WD_INTERRUPT_HANDLER,        // NMI
  INT_Trap2Isr,                // Reserved
  INT_Trap3Isr,                // Reserved
  INT_Trap4Isr,                // Reserved
  INT_SvcTrapIsr,              // SVC
  INT_DvzTrapIsr,              // DVZ
  INT_FlgTrapIsr,              // FLG
  INT_BPTTrapIsr,              // BPT
  INT_TRCTrapIsr,              // TRC
  INT_UNDTrapIsr,              // UND
  INT_Trap11Isr,               // Reserved
  INT_Trap12Isr,               // Illegal address trap
  INT_Trap13Isr,               // Reserved
  INT_Trap14Isr,               // DBG
  INT_ISETrapIsr,              // ISE
  ACCESS_INTERRUPT_HANDLER,    // ACCESS_INT
  KEYBRD_INTERRUPT_HANDLER,    // KEYBRD
  P10_INTERRUPT_HANDLER,       // P10
#if defined(USE_LINEINTF)
  CT_INTERRUPT_HANDLER,        // CT
#else
  NULL,
#endif
  UART_RX_INTERRUPT_HANDLER,   // UART_RI
  UART_TI_INTERRUPT_HANDLER,   // UART TI
  SPI_INTERRUPT_HANDLER,	     // SPI 
  TIM0_INTERRUPT_HANDLER,      // TIM0
  TIM1_INTERRUPT_HANDLER,      // TIM1
  CLK100_INTERRUPT_HANDLER,    // CLK100
  DIP_INTERRUPT_HANDLER,       // DIP
  DSP_INTERRUPT_HANDLER  	     // DSP	
};
#endif
#pragma constseg=default


/****************************************************************************
*  FUNCTION: INT_UndefinedIsr
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
* 
*  DESCRIPTION: ISR for SC14428 interrupts that should not occur.
****************************************************************************/
INTERRUPT_FUNC( INT_UndefinedIsr,INT_UNDIFINED_VECTOR_NR)
{
#ifndef DEPLIST
  __asm("EXCP  BPT ");  // Excecute breakpoint in debugger
#endif
}

INTERRUPT_FUNC( NMI_Int, ERROR_WATCHDOGISR_VECTOR_NR)
{
  volatile uint16 TempDipCtrlReg;
  uint32 CurTick;

  TempDipCtrlReg = DIP_CTRL1_REG;
  CurTick = (0x240 * TimerIntCounter);
  CurTick += (0x239 - TIMER1_RELOAD_N_REG);
  LastDelta = (uint16)(CurTick - LastTick);
  LastTick = CurTick;
  EnableNestingInterrupt();
}

/****************************************************************************
*  FUNCTION: INT_DummyIsr
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
* 
*  DESCRIPTION: Default ISR for unprocessed interrupts
****************************************************************************/
INTERRUPT_FUNC( INT_DummyIsr,INT_DUMMY_VECTOR_NR)
{
#ifndef DEPLIST
  __asm("NOP     ");
#endif
}

#if !defined(AVM_STUB) 
/****************************************************************************
*  FUNCTION: 
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: Traps spurious interrupts into the debugger
****************************************************************************/
INTERRUPT_FUNC( INT_Trap0Isr,INT_TRAP0_VECTOR_NR)
{
  Error_ExceptionHandler(ERROR_V0_TRAP);
}

/****************************************************************************
*  FUNCTION: 
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: Traps spurious interrupts into the debugger
****************************************************************************/
INTERRUPT_FUNC( INT_Trap2Isr,INT_TRAP2_VECTOR_NR)
{
  Error_ExceptionHandler(ERROR_V2_TRAP);
}

/****************************************************************************
*  FUNCTION: 
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: Traps spurious interrupts into the debugger
****************************************************************************/
INTERRUPT_FUNC(INT_Trap3Isr,INT_TRAP3_VECTOR_NR)
{
  Error_ExceptionHandler(ERROR_V3_TRAP);
}

/****************************************************************************
*  FUNCTION: 
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: Traps spurious interrupts into the debugger
****************************************************************************/
INTERRUPT_FUNC(INT_Trap4Isr,INT_TRAP4_VECTOR_NR)
{
  Error_ExceptionHandler(ERROR_V4_TRAP);
}

/****************************************************************************
*  FUNCTION: 
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: Traps spurious interrupts into the debugger
****************************************************************************/
INTERRUPT_FUNC( INT_SvcTrapIsr,INT_TRAP5_VECTOR_NR)
{
  Error_ExceptionHandler(ERROR_SVC_TRAP);
}

/****************************************************************************
*  FUNCTION: 
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: Traps spurious interrupts into the debugger
****************************************************************************/
INTERRUPT_FUNC( INT_DvzTrapIsr,INT_TRAP6_VECTOR_NR)
{
  Error_ExceptionHandler(ERROR_DVZ_TRAP);
}

/****************************************************************************
*  FUNCTION: 
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: Traps spurious interrupts into the debugger
****************************************************************************/
INTERRUPT_FUNC( INT_FlgTrapIsr,INT_TRAP7_VECTOR_NR)
{
  Error_ExceptionHandler(ERROR_FLG_TRAP);
}

/****************************************************************************
*  FUNCTION: 
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: Traps spurious interrupts into the debugger
****************************************************************************/
INTERRUPT_FUNC( INT_BPTTrapIsr,INT_TRAP8_VECTOR_NR)
{
  Error_ExceptionHandler(ERROR_BPT_TRAP);
}

/****************************************************************************
*  FUNCTION: 
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: Traps spurious interrupts into the debugger
****************************************************************************/
INTERRUPT_FUNC( INT_TRCTrapIsr,INT_TRAP9_VECTOR_NR)
{
  Error_ExceptionHandler(ERROR_TRC_TRAP);
}

/****************************************************************************
*  FUNCTION: 
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: Traps spurious interrupts into the debugger
****************************************************************************/
INTERRUPT_FUNC( INT_UNDTrapIsr,INT_TRAP10_VECTOR_NR)
{
  Error_ExceptionHandler(ERROR_UND_TRAP);
}

/****************************************************************************
*  FUNCTION: 
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: Traps spurious interrupts into the debugger
****************************************************************************/
INTERRUPT_FUNC( INT_Trap11Isr,INT_TRAP11_VECTOR_NR)
{
  Error_ExceptionHandler(ERROR_V11_TRAP);
}

/****************************************************************************
*  FUNCTION: 
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: Traps spurious interrupts into the debugger
****************************************************************************/
INTERRUPT_FUNC( INT_Trap12Isr,INT_TRAP12_VECTOR_NR)
{
  Error_ExceptionHandler(ERROR_V12_TRAP);
}

/****************************************************************************
*  FUNCTION: 
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: Traps spurious interrupts into the debugger
****************************************************************************/
INTERRUPT_FUNC( INT_Trap13Isr,INT_TRAP13_VECTOR_NR)
{
  Error_ExceptionHandler(ERROR_V13_TRAP);
}

/****************************************************************************
*  FUNCTION: 
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: Traps spurious interrupts into the debugger
****************************************************************************/
INTERRUPT_FUNC( INT_Trap14Isr,INT_TRAP14_VECTOR_NR)
{
  Error_ExceptionHandler(ERROR_DBG_TRAP);
}

/****************************************************************************
*  FUNCTION: 
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: Traps spurious interrupts into the debugger
****************************************************************************/
INTERRUPT_FUNC( INT_ISETrapIsr,INT_TRAP15_VECTOR_NR)
{
  Error_ExceptionHandler(ERROR_ISE_TRAP);
}

#endif

