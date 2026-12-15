/****************************************************************************
*  Program/module: INTERRUP.H                                               *
*  Description:                                                             *
*                                                                           *
*  Programmer: FM                                                           *
*  Created: <DATE>  <TIME>                                                  *
*  Last update: 030220 14:12:18                                             *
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

$Author:   SS  $
$Date:   22 Apr 2004 15:43:08  $
$Revision:   1.2  $
$Modtime:   22 Apr 2004 15:43:02  $
*/

#ifndef __INTERRUP_H
#define __INTERRUP_H
/****************************************************************************
*                              Include files                                *
****************************************************************************/
#if defined(__KERNEL__)
#include <linux/pcmlink_ul.h>
#endif

/****************************************************************************
*                             Macro definitions                             *
*****************************************************************************/

// ------------------------- DEFINE INT HANDLERS -------------------------
// Use INT_DummyIsr if you want the interrupt to be unhandled
// Use INT_TrapIsr if you want to trap the interrupt in the debugger
#ifdef AVM_STUB
#define WD_INTERRUPT      INT_DummyIsr
#else
#define WD_INTERRUPT      Error_WatchdogISR
#endif
#define BRK_INTERRUPT     Brk_Int
#define TONE_INTERRUPT    Tone_Interrupt
#define CLK8K_INTERRUPT   INT_DummyIsr
#ifdef AVM_STUB
#define KEYBRD_INTERRUPT  INT_DummyIsr
#define UART_INTERRUPT_RX INT_DummyIsr
#define UART_INTERRUPT_TX INT_DummyIsr
#else
#define KEYBRD_INTERRUPT  KeyboardInterrupt
#define UART_INTERRUPT_RX BUSM_UartRxIntHandler
#define UART_INTERRUPT_TX BUSM_UartTxIntHandler
#endif
#define P10_INTERRUPT     INT_DummyIsr
#define SPI_INTERRUPT     INT_DummyIsr
#define TIM0_INTERRUPT    INT_DummyIsr
#define TIM1_INTERRUPT    TimerInterrupt
#define CLK100_INTERRUPT  INT_DummyIsr
#define DIP_INTERRUPT     MacInterrupt
#define DBG_INTERRUPT     INT_DummyIsr //DebugInterrupt
#define DSP_INTERRUPT     DspInterrupt
#define CT_INTERRUPT      CtInterrupt
#define ACCESS_INTERRUPT  INT_DummyIsr

// --------------------- Interrupt Prototypes --------------------------------
extern INTERRUPT_FUNC(ACCESS_INTERRUPT,INT_DUMMY_VECTOR_NR);
extern INTERRUPT_FUNC(KEYBRD_INTERRUPT,KEYBRD_INT_VECTOR_NR);
extern INTERRUPT_FUNC(P10_INTERRUPT,INT_DUMMY_VECTOR_NR);
extern INTERRUPT_FUNC(WD_INTERRUPT,ERROR_WATCHDOGISR_VECTOR_NR);
extern INTERRUPT_FUNC(BRK_INTERRUPT,BRK_INT_VECTOR_NR);
extern INTERRUPT_FUNC(TONE_INTERRUPT,TONE_INT_VECTOR_NR);
extern INTERRUPT_FUNC(CLK8K_INTERRUPT,INT_DUMMY_VECTOR_NR);
extern INTERRUPT_FUNC(UART_INTERRUPT_TX,UART_INTERRUPT_TX_VECTOR_NR);
extern INTERRUPT_FUNC(UART_INTERRUPT_RX,UART_INTERRUPT_RX_VECTOR_NR);
extern INTERRUPT_FUNC(SPI_INTERRUPT,INT_DUMMY_VECTOR_NR);
extern INTERRUPT_FUNC(TIM0_INTERRUPT,INT_DUMMY_VECTOR_NR);
extern INTERRUPT_FUNC(TIM1_INTERRUPT,TIMERINTERRUPT_VECTOR);
extern INTERRUPT_FUNC(CLK100_INTERRUPT,INT_DUMMY_VECTOR_NR);
extern INTERRUPT_FUNC(DIP_INTERRUPT,DIP_INTERRUPT_VECTOR_NR);
extern INTERRUPT_FUNC(DBG_INTERRUPT,DEBUG_INT_VECTOR_NR);
extern INTERRUPT_FUNC(DSP_INTERRUPT,DSPINTERRUPT_VECTOR_NR);
extern INTERRUPT_FUNC(CT_INTERRUPT,CTINTERRUPT_VECTOR_NR);

//----------------------- Interrupt Table ------------------------------------
#define ACCESS_INTERRUPT_HANDLER     ACCESS_INTERRUPT
#define WD_INTERRUPT_HANDLER         WD_INTERRUPT
#define BRK_INTERRUPT_HANDLER        BRK_INTERRUPT
#define TONE_INTERRUPT_HANDLER       TONE_INTERRUPT
#define CLK8K_INTERRUPT_HANDLER      CLK8K_INTERRUPT
#define KEYBRD_INTERRUPT_HANDLER     KEYBRD_INTERRUPT
#define P10_INTERRUPT_HANDLER        P10_INTERRUPT
#define UART_TI_INTERRUPT_HANDLER	 UART_INTERRUPT_TX
#define UART_RX_INTERRUPT_HANDLER	 UART_INTERRUPT_RX
#define SPI_INTERRUPT_HANDLER        SPI_INTERRUPT
#define TIM0_INTERRUPT_HANDLER       TIM0_INTERRUPT
#define TIM1_INTERRUPT_HANDLER       TIM1_INTERRUPT
#define CLK100_INTERRUPT_HANDLER     CLK100_INTERRUPT
#define DIP_INTERRUPT_HANDLER        DIP_INTERRUPT
#define DBG_INTERRUPT_HANDLER        DBG_INTERRUPT
#define DSP_INTERRUPT_HANDLER        DSP_INTERRUPT
#define CT_INTERRUPT_HANDLER         CT_INTERRUPT

// ------------------------- DEFINE INT PRIORITIES  ----------------------
#define INTERRUPT_DISABLED   0
#define INTERRUPT_PRIORITY_1 1
#define INTERRUPT_PRIORITY_2 2
#define INTERRUPT_PRIORITY_3 3
#define INTERRUPT_PRIORITY_4 4
#define INTERRUPT_PRIORITY_5 5
#define INTERRUPT_PRIORITY_6 6
#define INTERRUPT_PRIORITY_7 7

#define MAC_INTERRUPT_PRIORITY     INTERRUPT_PRIORITY_4
#define TIMER1_INTERRUPT_PRIORITY  INTERRUPT_PRIORITY_3
#define UART_INTERRUPT_PRIORITY    INTERRUPT_PRIORITY_5
#define DSP_INTERRUPT_PRIORITY     INTERRUPT_PRIORITY_2
#define SPI_INTERRUPT_PRIORITY     INTERRUPT_PRIORITY_2
#define CT_INTERRUPT_PRIORITY      INTERRUPT_PRIORITY_2
#define KEYBRD_INTERRUPT_PRIORITY  INTERRUPT_PRIORITY_1
#define ACCESS_INTERRUPT_PRIORITY  INTERRUPT_DISABLED

#define TIMER_RESET_INT_REG                 RESET_INT_PENDING_REG
#define CLR_KERNEL_TIMER_INT                CLR_TIM1_INT_PENDING
#define CLR_CT_INT                          {TONE_CLEAR_INT1_REG = 0;}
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
*                            Function prototypes                            *
****************************************************************************/
#if defined(PCCOMPILE)
   extern void DisableInterrupt(void);
   extern void EnableInterrupt(void);
   #define DisableMailInterrupt()     DisableInterrupt()
   #define EnableMailInterrupt()      EnableInterrupt()
   #define ClearInterrupt()         EnableInterrupt()
   #define EnableNestingInterrupt() EnableInterrupt()

#else
#if defined(__KERNEL__)
   /*--- #define EnableMailInterrupt(flags)  local_irq_restore(flags);pcmlink_tasklet_control(pcmlink_tasklet_control_leave_critical) ---*/
   /*--- #define DisableMailInterrupt(flags) pcmlink_tasklet_control(pcmlink_tasklet_control_enter_critical);local_irq_save(flags) ---*/
   #define EnableMailInterrupt(flags)  pcmlink_tasklet_control(pcmlink_tasklet_control_leave_critical)
   #define DisableMailInterrupt(flags) pcmlink_tasklet_control(pcmlink_tasklet_control_enter_critical)
   #define EnableInterrupt()
   #define DisableInterrupt()
#else
   #include <intrins.h>
   #define EnableMailInterrupt()   __enable_interrupt()
   #define DisableMailInterrupt()  __disable_interrupt()
   #define EnableInterrupt()  __enable_interrupt()
   #define DisableInterrupt() __disable_interrupt()
//   #define EnableNestingInterrupt() __set_PSR_I_bit()
   #define EnableNestingInterrupt(); { __set_PSR_I_bit(); __enable_interrupt();}
#endif
#endif

#endif

