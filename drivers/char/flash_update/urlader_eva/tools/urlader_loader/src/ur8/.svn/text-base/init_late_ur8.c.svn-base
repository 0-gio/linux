#include "_stdio.h"
#include "env.h"
#include "hw.h"
#include "xmac.h"
#include "support.h"
#include "main.h"

extern struct _hw_clock     * const CLOCK;

#if defined(NDEBUG)
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int GetCPU_Clock(void) {

    if (CLOCK->PLL1.Bits.nobypass)
        return ( ((MHZ(24) * (CLOCK->PLL1.Bits.mult+1))/(CLOCK->PLL1.Bits.prediv+1)) >> CLOCK->PLL1.Bits.half_enable);
    else
        return MHZ(24);
}

/*------------------------------------------------------------------------------------------*\
 * System_Clock wird aus der Mips_Clock geteilt
\*------------------------------------------------------------------------------------------*/
unsigned int GetSystem_Clock(void) {

    return (GetCPU_Clock() / (((BOOTCR >> 24) & 0x3)+1));

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void print_config_info(void) {

    DebugPrintf("\n[SYSTEM:] %s on %dMHz/%dMHz %s\n", "UR8", 
                GetCPU_Clock()/1000000, GetSystem_Clock()/1000000, (BOOTCR & (1<<26)) ? "":"syncron");
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
struct _hw_uart *const SIO = (struct _hw_uart *)&(*(volatile unsigned int *)(UARTA_BASE));

void init_sio(unsigned int requested_baud) {
    int avbaud;
    unsigned int peripheral_clock = (GetSystem_Clock()>>1);
    avbaud = (((peripheral_clock) / requested_baud) + 8) >> 4;

    SIO->ls.Register = 0x03;                    /*--- Clear Divisor latch ---*/
    SIO->ie.Register = 0x00;                    /*--- Disable all interrupts ---*/
    SIO->mc.Register = 0x00;                    /*--- Set modem control ---*/
    SIO->iir_fcr.Register = 0x00;               /*--- Set fifo disabled ---*/
    SIO->lc.Register = (unsigned char)0x83;     /*--- Set divisor latch ---*/
    SIO->data.Register = avbaud;                /*--- Set baud rate LSB ---*/
    SIO->ie.Register = (avbaud >> 8);           /*--- Set baud rate MSB ---*/
    SIO->lc.Register = 0x03;                    /*--- Set word length ---*/
    SIO->mc.Register = 0x0f;                    /*--- Set modem control ---*/
    SIO->iir_fcr.Register = 0x49;               /*--- Set fifo enabled(Signal at 4 bytes) ---*/
    SIO->ie.Register = 5;      /*--- enable alle Interrupts ausser TX-Int (fix: for too much work for irq) ---*/

}
#endif
