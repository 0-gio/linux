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
#include "vr9.h"

#include "srloader.h"
#include "support.h"
#include "main.h"
#include "support.h"
#include "flash16.h"
#include "vr9_mac.h"
#include "hw_gpio.h"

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

    *(GPIO_P2_OUT) &= ~(1<<(32-32));      /*--- alle LED werden invers gesteuert ---*/
}

void set_led1(void) {

    *(GPIO_P2_OUT) &= ~(1<<(33-32));      /*--- alle LED werden invers gesteuert ---*/
}

void unset_led(void) {

    *(GPIO_P2_OUT) |= (1<<(32-32));      /*--- alle LED werden invers gesteuert ---*/
}

/*------------------------------------------------------------------------------------------*\
 * alles was nicht benötigt wird kann abgeschaltet werden, gesetzte Bits schalten ab
\*------------------------------------------------------------------------------------------*/
#define VR9_CGU_IF_CLK           ((volatile u32*)(VR9_CGU_BASE + CGU_IF_CLK_OFF))

void init_power(void) {

    /*------------------------------------------------------------------------------------------*\
     * Behebung PHY-Probleme
    \*------------------------------------------------------------------------------------------*/
    REG8(0xbf106a00 + 0x8)  = 249;
    REG8(0xbf106a00 + 0x7) |= (1<<5);

    /*--- GPIO 37 + GPIO 44 - Output ---*/
    *GPIO_P2_ALTSEL0   = *GPIO_P2_ALTSEL0 & ~((1<<(37-32))|(1<<(44-32)));
    *GPIO_P2_ALTSEL1   = *GPIO_P2_ALTSEL1 & ~((1<<(37-32))|(1<<(44-32)));
    *GPIO_P2_DIR       = *GPIO_P2_DIR     |  ((1<<(37-32))|(1<<(44-32)));
    *GPIO_P2_OD        = *GPIO_P2_OD      & ~((1<<(37-32))|(1<<(44-32)));
    *GPIO_P2_OD        = *GPIO_P2_OD      |                (1<<(44-32));        
    *GPIO_P2_OUT       = *GPIO_P2_OUT     & ~((1<<(37-32))|(1<<(44-32)));   /*--- reset external PHYs ---*/

    /*--- config external MDIO-Pins ---*/
    *GPIO_P2_ALTSEL0 = *GPIO_P2_ALTSEL0 | (0xc00);
    *GPIO_P2_ALTSEL1 = *GPIO_P2_ALTSEL1 & ~(0xc00);
    *GPIO_P2_DIR = *GPIO_P2_DIR  | 0x800;
    *GPIO_P2_OD = *GPIO_P2_OD | 0xc00;

    /*--- init GPIOs für LEDs ---*/
	*(GPIO_P2_ALTSEL0) &= ~(1<<(32-32) |(1<<(33-32)));
	*(GPIO_P2_ALTSEL1) &= ~(1<<(32-32) |(1<<(33-32)));
    *(GPIO_P2_OD)      |=  (1<<(32-32) |(1<<(33-32)));
    *(GPIO_P2_DIR)     |=  (1<<(32-32) |(1<<(33-32)));
    *(GPIO_P2_OUT)     |=  (1<<(33-32));      /*--- alle LED werden invers gesteuert ---*/

    /*--- 25MHz Clockin GPIO 3 ---*/
    *GPIO_P0_ALTSEL0   = *GPIO_P0_ALTSEL0 |  (1<<3);
    *GPIO_P0_ALTSEL1   = *GPIO_P0_ALTSEL1 & ~(1<<3);
    *GPIO_P0_DIR       = *GPIO_P0_DIR     & ~(1<<3);
    *GPIO_P0_OD        = *GPIO_P0_OD      |  (1<<3);

    (*VR9_CGU_IF_CLK)  &= ~(7<<2);      /*--- GPHY_SEL = 0 ---*/
    (*VR9_CGU_IF_CLK)  |=  (4<<2);      /*--- GPHY_SEL = 100 25MHz from GPIO3 ---*/

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if defined(DEBUG)
#define CGU_SYS                      ((volatile u32*)(VR9_CGU_BASE + CGU_SYS_OFF))
/*------------------------------------------------------------------------------------------*\
 * System_Clock wird aus der Mips_Clock geteilt
\*------------------------------------------------------------------------------------------*/
unsigned int GetSystem_Clock(void) {

    switch ((*VR9_CGU_IF_CLK) >> 25) {
        case 0:
        case 1:
        case 10:
            return 62500000;
        case 2:
            return 83500000;
        case 3:
        case 4:
        case 5:
            return 125000000;
        case 6:
            return 167000000;
        case 7:
            return 200000000;
        case 8:
            return 250000000;
        case 9:
            return 300000000;
        case 11:
            return 98304000;
        case 12:
            return 150000000;
        case 13:
            return 196608000;
        default:
            return 0;
    }

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int GetCPU_Clock(void) {

    /*--- DebugPrintf("[%s] 0x%x\n", __FUNCTION__, *(CGU_SYS)); ---*/
    switch (*(CGU_SYS) >> 4) {
        case 1:
            return MHZ(500);
        case 2:
            return MHZ(393);
        case 3:
            return MHZ(333);
        case 6:
            return MHZ(197);
        case 7:
            return MHZ(166);
        case 8:
            return MHZ(125);
        default:
            return 0;
    }

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int GetDDR_Clock(void){

    switch (*(CGU_SYS) & 0x7) {
        case 0:
            return GetCPU_Clock();
        case 2:
            return GetCPU_Clock() >> 1;
        case 3: 
            return ((GetCPU_Clock() * 2) / 5);
        case 4:
            return GetCPU_Clock() / 3;
        default:
            return 0;
    }

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int amazon_s_get_fpiclk(void) {

    unsigned int fpi_clk = *(CGU_IF_CLK) >> 25;

    switch (fpi_clk) {
        case 0:
        case 1:
        case 10:
            return MHZ(625)/10;
        case 2:
            return MHZ(835)/10;
        case 3:
        case 4:
        case 5:
            return MHZ(125);
        case 6:
            return MHZ(167);
        case 7:
            return MHZ(200);
        case 8:
            return MHZ(250);
        case 9:
            return MHZ(300);
        case 11:
            return MHZ(983)/10;
        case 12:
            return MHZ(150);
        case 13:
            return MHZ(1966)/10;
        default:
            return 0;
    }

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void print_config_info(void) {

    DebugPrintf("\n[SYSTEM:] %s on %dMHz/%dMHz/%dMHz\n", "AR9", GetCPU_Clock()/1000000, GetSystem_Clock()/1000000, GetDDR_Clock()/1000000);

}
#endif /*--- #if defined(DEBUG) ---*/

