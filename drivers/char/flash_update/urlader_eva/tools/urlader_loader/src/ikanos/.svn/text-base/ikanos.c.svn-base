/*-------------------------------------------------------------------------------------*\

    $Header$

    $Id$

    $Log$

\*-------------------------------------------------------------------------------------*/
#include "_stdio.h"
#include "env.h"
#include "urlader_config.h"
#include "hw.h"
#include "emif.h"
#include "xmac.h"
#include "led.h"
#include "memory.h"
#include "ur8.h"

#include "srloader.h"
#include "support.h"
#include "main.h"
#include "support.h"
#include "flash16.h"
#include "hw_gpio.h"

#ifndef NDEBUG
#define DEBUG
#define DBG_LED(args...)    /*--- DebugPrintf(args) ---*/
#define DBG_IKS(args...)    DebugPrintf(args)
#else
#define DBG_LED(args...)    
#define DBG_IKS(args...)
#endif

void init_sio(unsigned int requested_baud);

struct _hw_gpio      * const GPIO0        = (struct _hw_gpio *)&(*(volatile unsigned int *)(GPIO0_BASE));
struct _hw_gpio      * const GPIO1        = (struct _hw_gpio *)&(*(volatile unsigned int *)(GPIO1_BASE));

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void delay(unsigned int units) {
	volatile unsigned int  ii;
	for (ii = 0; ii < units; ii++);
}

/*------------------------------------------------------------------------------------------*\
 * alles was nicht benötigt wird kann abgeschaltet werden, gesetzte Bits schalten ab
\*------------------------------------------------------------------------------------------*/
void init_power(void) {

#ifdef DEBUG    /*--- sonst gibt es keine Ausgaben und die Box stellt sich tot ---*/
    init_sio(38400);
#endif

    /*--- wird schon im Bootcode erledigt ---*/
    /*--- GPIO0->FlagDir.Bits.flag = (1<<15); ---*/             /*--- Switch-Reset als Output ---*/
    /*--- delay(5000000); ---*/
    /*--- GPIO0->Flag.outputBits.flag_clr = (1<<15); ---*/      /*--- reset ---*/
    /*--- delay(5000000); ---*/
}

void unreset_switch(void) {

    GPIO0->Flag.outputBits.flag_set = (1<<15);      /*--- unreset ---*/
    delay(3000000);

}

void set_led(void) {

    GPIO1->FlagDir.Bits.flag |= (1<<10);            /*--- GPIO ist Output ---*/
    GPIO1->Flag.outputBits.flag_clr = (1<<10);      /*--- led einschalten ---*/
}

void set_led1(void) {

    GPIO1->FlagDir.Bits.flag |= (1<<9);            /*--- GPIO ist Output ---*/
    GPIO1->Flag.outputBits.flag_clr = (1<<9);      /*--- led einschalten ---*/
}

#if 0
void set_led2(void) {

    GPIO1->FlagDir.Bits.flag |= (1<<8);            /*--- GPIO ist Output ---*/
    GPIO1->Flag.outputBits.flag_clr = (1<<8);      /*--- led einschalten ---*/
}
#endif

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if defined(DEBUG)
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
