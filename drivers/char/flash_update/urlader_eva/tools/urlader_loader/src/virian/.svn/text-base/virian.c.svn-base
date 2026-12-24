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
#include "led.h"
#include "memory.h"
#include "virian.h"
#include "virian_mac.h"

#include "srloader.h"
#include "support.h"
#include "main.h"
#include "support.h"
#include "flash16.h"

#include "hw_reset.h"
#include "hw_clock.h"
#include "hw_gpio.h"


extern struct _urlader_config_     *urlader_config;

#ifndef NDEBUG
#define DBG_LED(args...)        /*--- DebugPrintf(args) ---*/
#define DBG_AR9(args...)        /*--- DebugPrintf(args) ---*/
#else
#define DBG_LED(args...)        /*--- DebugPrintf(args) ---*/
#define DBG_AR9(args...)
#endif

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void delay(unsigned int units) {
	volatile unsigned int  ii;
	for (ii = 0; ii < units; ii++);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void set_led(void) {

    struct hw_gpio         *const GPIO = (struct hw_gpio *)&(*(volatile unsigned int *)(AR7242_GPIO_BASE));
    GPIO->CLEAR = (1<<13);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void set_led1(void) {

    struct hw_gpio         *const GPIO = (struct hw_gpio *)&(*(volatile unsigned int *)(AR7242_GPIO_BASE));
    GPIO->CLEAR = (1<<15);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void init_power(void) {

    struct hw_clock        *const CLOCK = (struct hw_clock *)&(*(volatile unsigned int *)(AR7242_CLOCK_BASE));
    struct hw_gpio         *const GPIO = (struct hw_gpio *)&(*(volatile unsigned int *)(AR7242_GPIO_BASE));

    GPIO->FUNC &= ~((1<<8)|(1<<20));    /*--- undokumentiert - GPIO13 output ---*//*--- GPIO11 freischalten GPIO11 -> Ethernet-Reset ---*/
    GPIO->FUNC |= (1<<15)|(1<<1);       /*--- enable UART ---*/
    GPIO->OE   |= (1<<19)|(1<<18)|(1<<17)|(1<<16)|(1<<15)|(1<<14)|(1<<13)|(1<<11);    /*--- per default output ---*/

    GPIO->CLEAR =  (1<<11);    /*--- set GPIO11 low ---*/
    GPIO->SET = (1<<13)|(1<<15)|(1<<16);
    delay(100);

    /*--- enable USB / Ethernet PLL to get 25MHz ---*/
    if ((CLOCK->USB_CFG.Bits.reset) && (CLOCK->USB_CFG.Bits.pllreset)) {
        /*--- if (!(CLOCK->USB_CFG.Bits.div == 0x2e) || !(CLOCK->USB_CFG.Bits.refdiv == 0x2)) { ---*/
            CLOCK->USB_CFG.Bits.reset = 0;
            CLOCK->USB_CFG.Bits.nopwd = 1;
            CLOCK->USB_CFG.Bits.pllreset = 0;
            while (CLOCK->USB_CFG.Bits.updating);
            CLOCK->USB_CFG.Bits.bypass = 0;
            delay(5000);
        /*--- } ---*/
        GPIO->FUNC |=  (1<<9);
    }

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if defined(DEBUG)
unsigned int GetPLL_freq(void) {

    unsigned int pll, ref_div, pll_div;

    pll = ar7240_reg_rd(AR7240_CPU_PLL_CONFIG);
    pll_div = ((pll & PLL_CONFIG_PLL_DIV_MASK) >> PLL_CONFIG_PLL_DIV_SHIFT);
    ref_div = ((pll & PLL_CONFIG_PLL_REF_DIV_MASK) >> PLL_CONFIG_PLL_REF_DIV_SHIFT);

    return ((pll_div/ref_div) * 40000000) >> 1; 
    /*--- return pll_div * ref_div * 5000000; ---*/

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int GetSystem_Clock(void) {

    unsigned int ahb_div, pll;
   
    pll = ar7240_reg_rd(AR7240_CPU_PLL_CONFIG);
    ahb_div = (((pll & PLL_CONFIG_AHB_DIV_MASK) >> PLL_CONFIG_AHB_DIV_SHIFT) + 1)*2;

    return GetPLL_freq()/ahb_div;

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int GetCPU_Clock(void) {

    return GetPLL_freq();

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void print_config_info(void) {

    DebugPrintf("\n[SYSTEM:] %s on %dMHz/%dMHz\n", "AR7242", GetCPU_Clock()/1000000, GetSystem_Clock()/1000000);

}
#endif /*--- #if defined(DEBUG) ---*/

