/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#include "_stdio.h"
#include "hw.h"
#include "hw_gpio.h"
#include "hw_timer.h"

#ifndef NDEBUG
/*--- #define DEBUG ---*/
#define DBG_LED(args...)    /*--- DebugPrintf(args) ---*/
#else
#define DBG_LED(args...)    
#endif

volatile struct gpio_regs   *const GPIO   = (struct gpio_regs *)&(*(volatile unsigned int *)(AVALANCHE_GPIO_BASE));

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void delay(unsigned int units) {
	volatile unsigned int  ii;
	for (ii = 0; ii < units; ii++);
}

#define LED1    (1<<22)
#define LED0    (1<<21)
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void set_led(void) {

    GPIO->out &= ~LED0;      /*--- alle LED werden invers gesteuert ---*/

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void set_led1(void) {

    GPIO->out &= ~LED1;      /*--- alle LED werden invers gesteuert ---*/

}

/*------------------------------------------------------------------------------------------*\
 * alle benötigten Module einschalten   Description:  Enable all PSC domains
\*------------------------------------------------------------------------------------------*/
void init_power(void) {

    /*--- die GPIOs initialisieren ---*/
    GPIO->enable  &= ~((1<<10)|(1<<11));        /*--- GPIO- UART ---*/
    GPIO->enable  |=  ((1<<21)|(1<<3)|(1<<5)|(1<<7)|(1<<12)|(1<<22)|(1<<4)|(1<<6)|(1<<8)|(1<<13)|(1<<14));
    GPIO->dir     &= ~((1<<21)|(1<<3)|(1<<5)|(1<<7)|(1<<12)|(1<<22)|(1<<4)|(1<<6)|(1<<8)|(1<<13)|(1<<14)|(1<<28));
    GPIO->out     |=  ((1<<21)|(1<<3)|(1<<5)|(1<<7)|(1<<12)|(1<<22)|(1<<4)|(1<<6)|(1<<8)|(1<<13));

    /*--- Put AUX GPIO pins in functional mode for GMII (19 to 26) ---*/
    GPIO->aux_enable &= ~(0xff<<19);
    
    /*--- Set GPIO14 in out mode for PHY reset control ---*/ 
    /*--- GPIO->enable |=  (1<<14); ---*/
    /*--- GPIO->dir    &= ~(1<<14); ---*/

    GPIO->out &= ~(1<<28);
    delay(50000);
    GPIO->out |= (1<<28); 

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void reboot(void) {

    volatile struct watchdog  *const WATCHDOG = (struct watchdog *)&(*(volatile unsigned int *)(AVALANCHE_WATCHDOG_TIMER_BASE));

    WATCHDOG->disablelock.Register = 0x7777;
    WATCHDOG->disablelock.Register = 0xCCCC;
    WATCHDOG->disablelock.Register = 0xDDDD;
    WATCHDOG->disable.Bits.reset = 0x1;

    while(1);                                   /*--- hier kurz warten ---*/ 

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if defined(DEBUG)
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

    int avbaud;
    unsigned int peripheral_clock = GetSystem_Clock();
    avbaud = (((peripheral_clock) / requested_baud) + 8) >> 4;

	/*--- int baud_divisor; ---*/
	/*--- baud_divisor = (((UART_CLOCK >> 4) + (baudrate>>1)) / baudrate); ---*/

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
