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
#include "ar9.h"

#include "srloader.h"
#include "support.h"
#include "main.h"
#include "support.h"
#include "flash16.h"
#include "hw_boot.h"
#include "hardware.h"
#include "ar9_mac.h"
#include "hw_gpio.h"


struct _ar9_clock *ar9_clock = (struct _ar9_clock *)UNCACHED(AR9_CGU_BASE);
struct _ar9_reset *ar9_reset = (struct _ar9_reset *)UNCACHED(AR9_RCU_BASE);
struct _ar9_ddr   *ar9_ddr   = (struct _ar9_ddr   *)UNCACHED(AR9_DDR_BASE);

extern struct _urlader_config_     *urlader_config;

#ifndef NDEBUG
#define DBG_LED(args...)        /*--- DebugPrintf(args) ---*/
#define DBG_AR9(args...)     DebugPrintf(args)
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

    *(AMAZON_S_GPIO_P2_OUT) &= ~(1<<(35-32));      /*--- alle LED werden invers gesteuert ---*/
}

void set_led1(void) {

    *(AMAZON_S_GPIO_P2_OUT) &= ~(1<<(45-32));      /*--- alle LED werden invers gesteuert ---*/
}

/*------------------------------------------------------------------------------------------*\
 * alles was nicht benötigt wird kann abgeschaltet werden, gesetzte Bits schalten ab
\*------------------------------------------------------------------------------------------*/
struct _ar9_ebu   *ar9_ebu   = (struct _ar9_ebu   *)UNCACHED(AR9_EBU_BASE_ADDR);
void init_power(void) {

    ar9_clock->interface.Bits.CLKOD0 = 1;   /*--- set CLKOUT0 to 1MHz ---*/ 

    /*--- set CLKOUT0 ---*//*--- sync ext. Schaltregler ---*/
	*(AMAZON_S_GPIO_P0_ALTSEL0) |=  (1<<8);
	*(AMAZON_S_GPIO_P0_ALTSEL1) &= ~(1<<8);
    *(AMAZON_S_GPIO_P0_OD)      |=  (1<<8);
    *(AMAZON_S_GPIO_P0_DIR)     |=  (1<<8);

    /*--- GPIO 42+43 - MDIO ---*/
    *AMAZON_S_GPIO_P2_ALTSEL0   |=  (0xc00);
    *AMAZON_S_GPIO_P2_ALTSEL1   &= ~(0xc00);
    *AMAZON_S_GPIO_P2_DIR       |=   0xc00;
    *AMAZON_S_GPIO_P2_OD        |=   0xc00;

    /*--- init GPIOs für LEDs ---*//*--- alle LED werden invers gesteuert ---*//*--- reset external PHYs ---*/
    *(AMAZON_S_GPIO_P2_OUT)     |=  ((1<<(35-32)) | (1<<(45-32)));
    *AMAZON_S_GPIO_P2_OUT       &= ~(1<<2) | (1<<4); 
    *(AMAZON_S_GPIO_P2_OD)      |=  ((1<<(35-32)) | (1<<(45-32)) | (1<<2) | (1<<4));
    *(AMAZON_S_GPIO_P2_DIR)     |=  ((1<<(35-32)) | (1<<(45-32)) | (1<<2) | (1<<4));
	*(AMAZON_S_GPIO_P2_ALTSEL0) &= ~((1<<(35-32)) | (1<<(45-32)) | (1<<2) | (1<<4));
	*(AMAZON_S_GPIO_P2_ALTSEL1) &= ~((1<<(35-32)) | (1<<(45-32)) | (1<<2) | (1<<4));

    /*--- ar9_ebu->EBU_CONF_0.Reg = 0x0001d7ff ---*/
    ar9_ebu->EBU_CONF_0.Reg =
        /*--- AR9_EBU_CONFIGURATION_REGISTER_ADSWP      | ---*/ /*--- Address Swapping on ---*/
        AR9_EBU_CONFIGURATION_REGISTER_PW(1)      | /*--- 16-bit Data Width Control ---*/
        AR9_EBU_CONFIGURATION_REGISTER_ALEC	(3)   | /*--- # Additional Setup cycles for Address Latch Enable ---*/ 
        AR9_EBU_CONFIGURATION_REGISTER_BCGEN(1)   | /*--- Byte Control Signal Timing Mode: Intel/Infineon ---*/
        AR9_EBU_CONFIGURATION_REGISTER_WAITWRC(7) | /*--- # Write Wait States ---*/
        AR9_EBU_CONFIGURATION_REGISTER_WAITRDC(3) | /*--- # Read Wait States ---*/
        AR9_EBU_CONFIGURATION_REGISTER_HOLDC(3)   | /*--- # Hold Wait Cycles ---*/ 
        AR9_EBU_CONFIGURATION_REGISTER_RECOVC(3)  | /*--- # Recovery Cycles ---*/
        AR9_EBU_CONFIGURATION_REGISTER_CMULT(3);    /*--- Multiplier is 16 ---*/ 

    /*--- ar9_ebu->EBU_ADDR_SEL_0.Regs = 0x10000031 ---*/
    ar9_ebu->EBU_ADDR_SEL_0.Reg =
        AR9_EBU_ADDRESS_SELECT_REGISTER_BASE(0x10000) | /*--- Flash Base 0xb0000000 >> 12 ---*/
        AR9_EBU_ADDRESS_SELECT_REGISTER_MASK(3)       | /*--- Address Mask der BASE ab Bit 26 abwärts (Bit 31-27 immer signigikant)  ---*/
        AR9_EBU_ADDRESS_SELECT_REGISTER_REGEN;          /*--- Memory Region Enabled ---*/

    ar9_ebu->EBU_CONF_0.Bits.WRDIS = 0;  /*--- Write Protection aus ---*/
    ar9_ebu->EBU_CONF_1.Bits.WRDIS = 0;  /*--- Write Protection aus ---*/

#if 0
    /*--- 25MHz Clockout GPIO 3 ---*/
    *AMAZON_S_GPIO_P0_ALTSEL0   |=   (1<<3);
    *AMAZON_S_GPIO_P0_ALTSEL1   &=  ~(1<<3);
    *AMAZON_S_GPIO_P0_DIR       |=   (1<<3);
    *AMAZON_S_GPIO_P0_OD        |=   (1<<3);
#endif

}

#define AMAZON_S_CGU_SYS                      ((volatile u32*)(AR9_CGU_BASE + 0x0010))
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if defined(DEBUG)
unsigned int amazon_s_get_ddr_hz(void) {

    switch((*AMAZON_S_CGU_SYS) & 0x3){
            case 0:
                    return 166666667;
            case 1:
                    return 133333333;
            case 2:
                    return 111111111;
            case 3:
                    return 83333333;
    }
    return 166666667;

}

/*------------------------------------------------------------------------------------------*\
 * System_Clock wird aus der Mips_Clock geteilt
\*------------------------------------------------------------------------------------------*/
unsigned int GetSystem_Clock(void) {

    if  ((*AMAZON_S_CGU_SYS) & 0x18)
        return 393219000;
    else
        return 333333333;

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/

unsigned int GetDDR_Clock(void){

    if  ((*AMAZON_S_CGU_SYS) & 0x1)
        return 166666665;
    else
        return (GetSystem_Clock() >> 1);

}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int GetCPU_Clock(void) {

    if  ((*AMAZON_S_CGU_SYS) & 0x4)
        return GetDDR_Clock();
    else
        return GetSystem_Clock();

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int amazon_s_get_fpiclk(void) {

        unsigned int ddr_clock=amazon_s_get_ddr_hz();
        if ((*AMAZON_S_CGU_SYS) & 0x40){
                return ddr_clock >> 1;
        }
        return ddr_clock;

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void print_config_info(void) {

    DebugPrintf("\n[SYSTEM:] %s on %dMHz/%dMHz/%dMHz\n", "AR9", GetCPU_Clock()/1000000, GetSystem_Clock()/1000000, GetDDR_Clock()/1000000);

}
#endif /*--- #if defined(DEBUG) ---*/

