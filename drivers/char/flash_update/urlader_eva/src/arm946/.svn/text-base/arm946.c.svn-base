/*-------------------------------------------------------------------------------------*\

    $Header$

    $Id$

    $Log$

\*-------------------------------------------------------------------------------------*/

#include "_stdio.h"
#include "asm/hardware.h"
#include "serial_arm.h"
#include "led.h"
#include "arm946e.h"

#define USB_ENABLE  34
#define UART_URXD   28
#define UART_GPDIS (UBIK2_GPDIS0_URXD_I | UBIK2_GPDIS0_UTXD_O)

#define GPIN(a)      (ubik2_ioarea_systemservices->GPIO.GPIN[a])
#define GPDIR(a)     (ubik2_ioarea_systemservices->GPIO.GPDIR[a])
#define GPOUT(a)     (ubik2_ioarea_systemservices->GPIO.GPOUT[a])
#define GPSET(a)     (ubik2_ioarea_systemservices->GPIO.GPSET[a])
#define GPCLR(a)     (ubik2_ioarea_systemservices->GPIO.GPCLR[a])
#define GPDIS(a)     (ubik2_ioarea_systemservices->GPIO.GPDIS[a])

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void GPIO_TestSerialDebug(int TestforDisable) {

	int oldValue;
    unsigned int Wert = ubik2_ioarea_systemservices->IEN_IRQ.Register;
    ubik2_ioarea_systemservices->IEN_IRQ.Register = 0;
 
    if (GPDIS(0) & UBIK2_GPDIS0_URXD_I) {
		if (serial_checkbreak()) {
    		GPDIS(0) &= ~UART_GPDIS;
		}
	} else if (TestforDisable == 0) {
		unsigned int tmp;
		tmp = 0;
        GPDIR(0) |= (1 << UART_URXD);
        oldValue = (GPOUT(0) & (1 << UART_URXD));
        GPCLR(0)  = (1 << UART_URXD); 
        while ((tmp++ < 1000) && (GPIN(0) & (1 << UART_URXD)));
        GPDIR(0) &= ~(1 << UART_URXD);
        tmp = GPIN(0); /* einmal noch alten Wert 'rauslesen' */
        if (GPIN(0) & (1 << UART_URXD)) {
    		GPDIS(0) |= UART_GPDIS;
		}
		GPDIR(0) |= (1 << UART_URXD);
		GPSET(0) = oldValue; 
	}
    ubik2_ioarea_systemservices->IEN_IRQ.Register = Wert;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
int USB_Pullup_Enabled(void) {
	return (((GPDIR(1) & (1 << (USB_ENABLE - 32))) && (GPOUT(1) & (1 << (USB_ENABLE - 32)))) != 0);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void UnsetUSBEnable(void) {
    GPIO_ClearBit(USB_ENABLE);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void SetUSBEnable(void) {
    GPIO_SetOutput(USB_ENABLE); 
    GPIO_SetBit(USB_ENABLE);
}

/*-------------------------------------------------------------------------------------*\
    GPIO enable; Zweitfunktion disable
\*-------------------------------------------------------------------------------------*/
void GPIO_Enable(unsigned int MaskLow, unsigned int MaskHigh) {

    unsigned int Wert = ubik2_ioarea_systemservices->IEN_IRQ.Register;
    ubik2_ioarea_systemservices->IEN_IRQ.Register = 0;
    
	GPDIS(0) &= ~MaskLow;
	GPDIS(1) &= ~MaskHigh;

    ubik2_ioarea_systemservices->IEN_IRQ.Register = Wert;
}

/*-------------------------------------------------------------------------------------*\
    GPIO disable; Zweitfunktion enable
\*-------------------------------------------------------------------------------------*/
void GPIO_Disable(unsigned int MaskLow, unsigned int MaskHigh) {

    unsigned int Wert = ubik2_ioarea_systemservices->IEN_IRQ.Register;
    ubik2_ioarea_systemservices->IEN_IRQ.Register = 0;

 	GPDIS(0) |= MaskLow;
	GPDIS(1) |= MaskHigh;

    ubik2_ioarea_systemservices->IEN_IRQ.Register = Wert;
}

/*-------------------------------------------------------------------------------------*\
    Zweitfunktion enable; GPIO disable
\*-------------------------------------------------------------------------------------*/
void GPIO_EnableFunc( unsigned int Bit ) {

    unsigned int Wert = ubik2_ioarea_systemservices->IEN_IRQ.Register;
    ubik2_ioarea_systemservices->IEN_IRQ.Register = 0;

    if (Bit >= 32) {
        Bit -= 32;
        GPDIS(1) |= (1U << Bit);
    } else {
        GPDIS(0) |= (1U << Bit);
    }

    ubik2_ioarea_systemservices->IEN_IRQ.Register = Wert;
}

/*-------------------------------------------------------------------------------------*\
    Zweitfunction disable; GPIO enable
\*-------------------------------------------------------------------------------------*/
void GPIO_DisableFunc( unsigned int Bit ) {

    unsigned int Wert = ubik2_ioarea_systemservices->IEN_IRQ.Register;
    ubik2_ioarea_systemservices->IEN_IRQ.Register = 0;

    if (Bit >= 32) {
        Bit -= 32;
        GPDIS(1) &= ~( 1U << Bit );
    } else {
        GPDIS(0) &= ~( 1U << Bit );
    }

    ubik2_ioarea_systemservices->IEN_IRQ.Register = Wert;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void GPIO_SetOutput(unsigned int Bit) {

    unsigned int Wert = ubik2_ioarea_systemservices->IEN_IRQ.Register;
    ubik2_ioarea_systemservices->IEN_IRQ.Register = 0;

    if (Bit >= 32) {
        Bit -= 32;
        GPDIR(1) |= (1 << Bit);
    } else {
        GPDIR(0) |= (1 << Bit);
    }

    ubik2_ioarea_systemservices->IEN_IRQ.Register = Wert;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void GPIO_SetInput(unsigned int Bit) {

    unsigned int Wert = ubik2_ioarea_systemservices->IEN_IRQ.Register;
    ubik2_ioarea_systemservices->IEN_IRQ.Register = 0;

    if (Bit >= 32) {
        Bit -= 32;
        GPDIR(1) &= ~(1 << Bit);
    } else {
        GPDIR(0) &= ~(1 << Bit);
    }

    ubik2_ioarea_systemservices->IEN_IRQ.Register = Wert;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void GPIO_SetBit(unsigned int Bit) {

    if (Bit >= 32) {
        Bit -= 32;
        GPSET(1) = (1 << Bit);
    } else {
        GPSET(0) = (1 << Bit);
    }
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void GPIO_ClearBit(unsigned int Bit) {

    if (Bit >= 32) {
        Bit -= 32;
        GPCLR(1) = (1 << Bit);
    } else {
        GPCLR(0) = (1 << Bit);
    }
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void delay(unsigned int units) {
	volatile unsigned int  ii;
	for (ii = 0; ii < units; ii++);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void led_on(unsigned int leds) {

    if (leds & LED_1)
        ubik2_ioarea_systemservices->GPIO.GPSET[1] = LED_1;
    leds &= ~LED_1;

    ubik2_ioarea_systemservices->GPIO.GPSET[0] = leds;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void led_off(unsigned int leds) {

    if (leds & LED_1)
        ubik2_ioarea_systemservices->GPIO.GPCLR[1] = LED_1;
    leds &= ~LED_1;

    ubik2_ioarea_systemservices->GPIO.GPCLR[0] = leds;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void led_set(unsigned int leds, unsigned int on_off) {
    if (on_off == LED_ON)
        led_on(leds);
    else
        led_off(leds);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void led_toggle(unsigned int leds) {

    if (leds & LED_1) {           /*--- lan- led bekommt Extrabehandlung ---*/
        if(ubik2_ioarea_systemservices->GPIO.GPOUT[1] & LED_1)
            ubik2_ioarea_systemservices->GPIO.GPCLR[1] = LED_1;
        else
            ubik2_ioarea_systemservices->GPIO.GPSET[1] = LED_1;
        leds &= ~LED_1;
    }

    if(ubik2_ioarea_systemservices->GPIO.GPOUT[0] & leds)
        ubik2_ioarea_systemservices->GPIO.GPCLR[0] = leds;
    else
        ubik2_ioarea_systemservices->GPIO.GPSET[0] = leds;
}

/*------------------------------------------------------------------------------------------*\
 * 
\*------------------------------------------------------------------------------------------*/
void error_led(unsigned int leds) {

    led_on(leds);
    while (1);
}

/*------------------------------------------------------------------------------------------*\
 * alle benötigten Module einschalten
\*------------------------------------------------------------------------------------------*/
void init_power(void) {

    ubik2_ioarea_systemservices->CLKCONFIG.Register |= (
        /*--- UBIK2_CLKCONFIG_DCHCLK_EN | ---*/
        /*--- UBIK2_CLKCONFIG_BCHCLK_EN | ---*/
        /*--- UBIK2_CLKCONFIG_ISDNCLK_EN | ---*/
        UBIK2_CLKCONFIG_USBCLK_EN |
        UBIK2_CLKCONFIG_TIMCLK_EN
    );
}

/*------------------------------------------------------------------------------------------*\
 * Initialisierung der GPIOs usw
 * wir schalten hier nur die 3 noch zur Verfügung stehenden LEDs ein (2 GPIOs werden für den
 * UART genutzt)
 *
 * es wird zusätzlich der timer auf einen Takt von 1ms initialisiert
\*------------------------------------------------------------------------------------------*/
void init_platform(void) {

    unsigned int status;

    /*--- MPU_Init(); ---*/         /*--- wird in arm_boot.S erledigt ---*/
    
    GPIO_SetOutput(LED1);
    GPIO_SetOutput(LED2);
    GPIO_SetOutput(LED3);
    GPIO_SetOutput(LED4);
    GPIO_SetOutput(LED5);

    ubik2_ioarea_systemservices->GPIO.GPCLR[0] = LED_GPIO_MASK_LOW;
    ubik2_ioarea_systemservices->GPIO.GPCLR[1] = LED_GPIO_MASK_HIGH;

    /*--- alle LEDs kurz aufleuchten lassen ---*/
    led_on(ALL_LED);
    delay(200000);
    led_off(ALL_LED);

    /*--- initialisieren des Timers ---*/
    ubik2_ioarea_systemservices->RESETCONFIG.Register &= ~UBIK2_RESETCONFIG_TIMRES;
    ubik2_ioarea_systemservices->Timer[0].TIMER_TCR.Register = UBIK2_TIMER_TCR_RESET;
    /*--- prescale register ---*/
    ubik2_ioarea_systemservices->Timer[0].TIMER_TPC = 0;
    ubik2_ioarea_systemservices->Timer[0].TIMER_TC = 0;
    /* Achtung nicht Aendern, wird von Sleep_us benutzt */
    ubik2_ioarea_systemservices->Timer[0].TIMER_TPR = (UBIK2_SYSTEM_CLOCK / 1000) - 1; 
    ubik2_ioarea_systemservices->Timer[0].TIMER_TMCR.Register  = 0;
    ubik2_ioarea_systemservices->Timer[0].TIMER_TMR = 0;
    ubik2_ioarea_systemservices->Timer[0].TIMER_TCR.Register = UBIK2_TIMER_TCR_ENABLE;
    ubik2_ioarea_systemservices->Timer[0].TIMER_TIR = UBIK2_TIMER_TIR_IMAT;

    /*--- den FIQ im ISDN Submodul für Refresh einschalten ---*/ 
    ubik2_ioarea_systemservices->IEN_FIRQ.Register = UBIK2_IRQSTAT_ISDNSOF;

    /*--- einschalten des FIQs im Statusregister ---*/
    __asm__ ("mrs %0, cpsr\n\t": "=r"(status) :             /*--- Output ---*/
                                );
    status &= ~(1<<6);

    __asm__ ("msr cpsr_c, %0\n\t": /*--- no Output ---*/
                                 : "r"(status));  
 
    MPU_CacheOn();
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int t_get(void) {

    return ubik2_ioarea_systemservices->Timer[0].TIMER_TC;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned short Rnd(void) {
    return (ubik2_ioarea_systemservices->Timer[0].TIMER_TC & 0x3FF);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void print_config_info(void) {

    DebugPrintf("\n[SYSTEM:] UBIK2 on %dMHz\n", GetCPU_Clock()/1000000);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int GetSystem_Clock(void) {

    return GetCPU_Clock();

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#include "urlader_config.h"
void (*FlashStartup)(void) = (void (*)(void))FLASH_BASE_ADDRESS;

void reboot(void) {

    UnsetUSBEnable();
    delay(1000);

    MPU_CacheOff();

    if (0xA2348765 == ((int *)(FlashStartup))[1]) 
        FlashStartup();
    _start();
}

