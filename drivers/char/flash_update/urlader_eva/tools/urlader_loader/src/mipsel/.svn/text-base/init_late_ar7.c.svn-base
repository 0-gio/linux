#include "_stdio.h"
#include "env.h"
#include "hw.h"
#include "xmac.h"
#include "support.h"
#include "main.h"

#ifndef NDEBUG
#define DEBUG
#endif

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#if !defined(DEBUG)
struct _hw_uart *const SIO = (struct _hw_uart *)&(*(volatile unsigned int *)(UARTA_BASE));

/*------------------------------------------------------------------------------------------*\
 * wenn wir nicht debuggen kann printf, sio & co erstmal in den 2. Preurlader
\*------------------------------------------------------------------------------------------*/
struct gpio_regs     * const _GPIO         = (struct gpio_regs *)&(*(volatile unsigned int *)(GPIO_BASE));
int is_OHIO_CHIP(void) {
    
    if (_GPIO->version.Bits.Id == CHIP_ID_OHIO)
        return 1;
    return 0;

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int GetSystem_Clock(void) {

    /*--- wir müssen hier die Clock aus den PLLM Register berechnen ---*/
    if (is_OHIO_CHIP())  {
        if (!(BOOTCR & (1<<25))) {              /*--- Bit25 = 1 -> MIPS ist asyncron zum System ---*/
            if ((OHIO_MIPS_PLLM & 0xF) > 6)     /*--- wir laufen mit nur einem 25MHz Quarz ---*/
                return ((((OHIO_MIPS_PLLM & 0xF) + 1) * MHZ(25)) >> 1);     /*--- wir sind syncron ---*/
            else 
                return ((((OHIO_MIPS_PLLM & 0xF) + 1) * 35328000) >> 1);    /*--- wir sind syncron ---*/
        }
        return (((OHIO_SYSTEM_PLLM & 0xF) + 1) * MHZ(25));
    }
    return ((((SCLKPLLCR >> 12) & 0xF) + 1) * MHZ(25));             /*--- pllmul * 25MHz ---*/
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void init_sio(unsigned int requested_baud) {
    /*--- char ctmp; ---*/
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

    /*--- ctmp  = SIO->ls.Register; ---*/                   /*--- dummy auslesen von registern ---*/
    /*--- ctmp |= SIO->data.rx.data; ---*/
    /*--- ctmp |= SIO->ms.Register; ---*/
    /*--- ctmp |= SIO->iir_fcr.Register; ---*/
}

#endif
