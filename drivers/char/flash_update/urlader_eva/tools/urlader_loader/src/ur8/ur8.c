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

#ifndef NDEBUG
#define DEBUG
#define DBG_LED(args...)    /*--- DebugPrintf(args) ---*/
#define DBG_UR8(args...)    DebugPrintf(args)
#else
#define DBG_LED(args...)    
#define DBG_UR8(args...)
#endif

struct _hw_clock     * const CLOCK        = (struct _hw_clock *)&(*(volatile unsigned int *)(UR8_CLOCK_BASE));
union  _hw_non_reset * const RESET        = (union _hw_non_reset *)&(RESET_PRCR);
struct _hw_gpio      * const GPIO         = (struct _hw_gpio *)&(*(volatile unsigned int *)(UR8_GPIO_BASE));

void init_sio(unsigned int requested_baud);
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void delay(unsigned int units) {
	unsigned int  ii;
	for (ii = 0; ii < units; ii++);
}

/*------------------------------------------------------------------------------------------*\
 * alles was nicht benötigt wird kann abgeschaltet werden, gesetzte Bits schalten ab
\*------------------------------------------------------------------------------------------*/
void init_power(void) {

    CLK_PDCR =  /*--- one of the following ---*/
                PDCR_BIT_GIBPD(PDCR_BIT_GIBPD_MODE_RUN) |
                /*--- PDCR_BIT_GIBPD_MODE_IDLE	    | ---*/
                /*--- PDCR_BIT_GIBPD_MODE_STANDBY     | ---*/
                /*--- PDCR_BIT_GIBPD_MODE_POWER_DOWN  | ---*/
                
                PDCR_MASK_PBIST |
                PDCR_MASK_FILTER |
                /*--- PDCR_MASK_DMA | ---*/
                PDCR_MASK_DSLSS |
                PDCR_MASK_TDM |
                /*--- PDCR_MASK_EMIF | ---*/
                PDCR_MASK_PCI |
                /*--- PDCR_MASK_VLYNQ | ---*/
                PDCR_MASK_BIST |
                PDCR_MASK_USB |
                /*--- PDCR_MASK_UART | ---*/
                PDCR_MASK_MCBSP |
                /*--- PDCR_MASK_NWSS | ---*/
                /*--- PDCR_MASK_GPIO | ---*/
                PDCR_MASK_WDT |
                /*--- PDCR_MASK_TIMER0 | ---*/
                PDCR_MASK_TIMER1 |
                /*--- PDCR_MASK_RAM | ---*/
                PDCR_MASK_C55XX |
                /*--- PDCR_MASK_SPI | ---*/
                /*--- PDCR_MASK_MDIO | ---*/
                /*--- PDCR_MASK_ROM | ---*/
                0;

    RESET_PRCR |= UART0_RESET_MASK | UART1_RESET_MASK | GPIO_RESET_MASK | SPI_RESET_MASK;

    GPIO->Enable.Register = ~(0              /*--- GPIOs initialisieren ---*/
                    /*--- | GPIO_MASK_MII2RCLK ---*/
                    /*--- | GPIO_MASK_MII2RD3 ---*/
                    /*--- | GPIO_MASK_MII2RD2 ---*/
                    | GPIO_MASK_VLRXD1
                    | GPIO_MASK_VLRXD0
                    | GPIO_MASK_PINTB
                    | GPIO_MASK_PGNT2
                    | GPIO_MASK_PGNT1
                    | GPIO_MASK_CE3
                    /*--- | GPIO_MASK_MII2TEN ---*/
                    /*--- | GPIO_MASK_MII2TD3 ---*/
                    /*--- | GPIO_MASK_MII2TD2 ---*/
                    /*--- | GPIO_MASK_UARTB_RD ---*/
                    /*--- | GPIO_MASK_UARTB_TD ---*/
                    | GPIO_MASK_UARTA_CTS
                    | GPIO_MASK_UARTA_TD
                    | GPIO_MASK_UARTA_RD
                    | GPIO_MASK_SPI_RX
                    | GPIO_MASK_SPI_TX
                    | GPIO_MASK_SPI_CLK
                    | GPIO_MASK_SPI_S1
                    | GPIO_MASK_SPI_S0
                    | GPIO_MASK_UARTA_RTS
                    /*--- | GPIO_MASK_UARTC_RD ---*/
                    /*--- | GPIO_MASK_UARTC_TD ---*/
                    | GPIO_MASK_TDMTD
                    | GPIO_MASK_TDMFS
                    | GPIO_MASK_TDMCLK
                    | GPIO_MASK_TDMRD
                    | GPIO_MASK_JEMU1
                    | GPIO_MASK_PINTC
                    | GPIO_MASK_DRVVBUS
                );
    GPIO->Enable2.Register = ~(0
                    /*--- | GPIO_MASK_MII2RD1 ---*/
                    /*--- | GPIO_MASK_MII2RD0 ---*/
                    /*--- | GPIO_MASK_MII2TD1 ---*/
                    /*--- | GPIO_MASK_MII2TD0 ---*/
                    | GPIO_MASK_PREQ2
                    | GPIO_MASK_PREQ1
                    | GPIO_MASK_EINT
                    /*--- | GPIO_MASK_MII2RER ---*/
                    /*--- | GPIO_MASK_MII2RDV ---*/
                    /*--- | GPIO_MASK_MII2CRS ---*/
                    /*--- | GPIO_MASK_MII2COL ---*/
                    /*--- | GPIO_MASK_MII2TCLK ---*/
                );

    GPIO->Direction.Register |= (
                    GPIO_MASK_UARTB_RD |
                    GPIO_MASK_UARTB_TD
                 );

    GPIO->Direction2.Register = ~(0
                    | GPIO_MASK_MII2TD1         /*--- hier ist der Switch dran ---*/
                );               

#ifdef DEBUG    /*--- sonst gibt es keine Ausgaben und die Box stellt sich tot ---*/
    init_sio(38400);
#endif

/*------------------------------------------------------------------------------------------*\
 * reset für nwss, PLL2 einschalten für EPHY
\*------------------------------------------------------------------------------------------*/

    RESET_PRCR &= (~NWSS_RESET_MASK);
    delay(2000);
    RESET_PRCR |= NWSS_RESET_MASK | MDIO_RESET_MASK;

    CLOCK->PLL2.Bits.nobypass = 1;
    delay(2134);
    CLOCK->PLL2.Bits.unreset = 1;
    delay(266667);
    CLOCK->PLL2.Bits.ext_bypass = 0;
    
    /*--- Switch aus dem Reset holen ---*/
#if 1
    GPIO->Enable2.Bits.mii2td1 = 1;
    GPIO->Direction2.Bits.mii2td1 = 0;
    GPIO->OutputData2.Bits.mii2td1 = 0;
    delay(20000000);
    GPIO->OutputData2.Bits.mii2td1 = 1;
#endif
    GPIO->Enable.Bits.pintb = 1;
    GPIO->Direction.Bits.pintb = 0;
    GPIO->OutputData.Bits.pintb = 0;
    delay(30000000);
    GPIO->OutputData.Bits.pintb = 1;

    /*--- für die Speedbridge - den Switch resetten ---*/
    GPIO->Enable2.Bits.preq2= 1;
    GPIO->Direction2.Bits.preq2= 0;
    GPIO->OutputData2.Bits.preq2= 0;
    delay(30000000);
    GPIO->OutputData2.Bits.preq2= 1;

}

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
