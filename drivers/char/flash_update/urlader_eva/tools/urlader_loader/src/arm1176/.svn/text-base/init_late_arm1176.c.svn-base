#include "_stdio.h"
#include "env.h"
#include "arm1176.h"
#include "hw.h"
#include "hw_uart.h"
#include "psc.h"
#include "hw_timer.h"
#include "xmac.h"
#include "support.h"
#include "main.h"

extern struct _hw_clock     * const CLOCK;

/*------------------------------------------------------------------------------------------*\
 * für die libgcc.a
\*------------------------------------------------------------------------------------------*/
void raise(unsigned int signal) {

}

#if defined(NDEBUG)
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int GetPLLClock(unsigned int pll_offset) {

    unsigned int pllmul = *((volatile unsigned int *)(AVALANCHE_ARM_PLL_BASE+ARM_PLLM_OFFSET)) & 0x3F;
    unsigned int plldiv = *((volatile unsigned int *)(AVALANCHE_ARM_PLL_BASE+pll_offset)) & 0x1F;
    return (((pllmul+1) * MHZ(25)) / (plldiv+1));
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int GetCPU_Clock(void) {
    
    return GetPLLClock(ARM_PLLDIV1_OFFSET);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int GetSystem_Clock(void) {

    return GetPLLClock(ARM_PLLDIV4_OFFSET);
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
struct _hw_uart * const SIO = (struct _hw_uart *)&(*(volatile unsigned int *)(AVALANCHE_UART0_REGS_BASE));
void init_sio (unsigned int requested_baud) {

    int avbaud = 0x36;
    /*--- unsigned int peripheral_clock = GetSystem_Clock(); ---*/
    /*--- avbaud = (((peripheral_clock) / requested_baud) + 8) >> 4; ---*/

    SIO->ls.Register = 0x03;
	SIO->ie.Register = 0x00;
    SIO->mc.Register = 0x00;
    SIO->iir_fcr.Register = 0x00;               /*--- Set fifo disabled ---*/
    SIO->lc.Register = LCR_BKSE | LCR_WLS_8;    /*--- Set divisor latch ---*/
    SIO->data.Register = avbaud & 0xFF;         /*--- Set baud rate LSB ---*/
    SIO->ie.Register = (avbaud >> 8) & 0xFF;    /*--- Set baud rate MSB ---*/
    SIO->lc.Register = LCR_WLS_8;               /*--- Set word length ---*/
    SIO->mc.Register = 0x0f;                    /*--- Set modem control ---*/
    SIO->iir_fcr.Register = FCR_FIFO_EN | FCR_RXCLR | FCR_TXCLR | DMA_MODE;  /*--- Set fifo enabled(Signal at 4 bytes) ---*/
    SIO->ie.Register = 5;      /*--- enable alle Interrupts ausser TX-Int (fix: for too much work for irq) ---*/

}
#endif
