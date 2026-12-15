/*-------------------------------------------------------------------------------------*\

    $Header$

    $Id$

    $Log$

\*-------------------------------------------------------------------------------------*/
#include "_stdio.h"
#include "env.h"
#include "hw.h"
#include "xmac.h"
#include "support.h"
#include "main.h"

#ifndef NDEBUG
#define DEBUG
#define DBG_AR7(args...)        DebugPrintf(args)
#define DBG_LED(args...)    /*--- DebugPrintf(args) ---*/
#else
#define DBG_LED(args...)    
#define DBG_AR7(args...)    
#endif

extern void ar7_flush(void);
extern void SetCpuClkPllReg(int v, int w);
extern void SetRefClkPllReg(int v, int w);
extern void SetRefClkDivReg(int v);

union  _hw_non_reset * const RESET        = (union _hw_non_reset *)&(RESET_PRCR);
struct gpio_regs     * const GPIO         = (struct gpio_regs *)&(*(volatile unsigned int *)(GPIO_BASE));

void init_sio(unsigned int requested_baud);
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void delay(unsigned int units) {
	unsigned int  ii;
	for (ii = 0; ii < units; ii++);
}

/*------------------------------------------------------------------------------------------*\
 * alles was nicht benötigt wird kann abgeschaltet werden
 * gesetzte Bits schalten ab
\*------------------------------------------------------------------------------------------*/
void init_power(void) {

    /*--- init power ---*/
    CLK_PDCR =  /*--- one of the following ---*/
                PDCR_BIT_GIBPD(PDCR_BIT_GIBPD_MODE_RUN) |
                /*--- PDCR_BIT_GIBPD_MODE_IDLE	    | ---*/
                /*--- PDCR_BIT_GIBPD_MODE_STANDBY     | ---*/
                /*--- PDCR_BIT_GIBPD_MODE_POWER_DOWN  | ---*/
                
                PDCR_BIT_VLYNQ0 |
                /*--- PDCR_BIT_EPHY   | ---*/
                /*--- PDCR_BIT_EMAC0  | ---*/
                /*--- PDCR_BIT_EMAC1  | ---*/
                PDCR_BIT_TIMER1 |
                /*--- PDCR_BIT_TIMER0 | ---*/
                PDCR_BIT_BIST   |
                PDCR_BIT_DMA    |
                /*--- PDCR_BIT_ROM    | ---*/
                /*--- PDCR_BIT_RAM    | ---*/
                PDCR_BIT_ADSP   |
                /*--- PDCR_BIT_EMIF   | ---*/
                PDCR_BIT_ADSL   |
                /*--- PDCR_BIT_SAR    | ---*/
                PDCR_BIT_VLYNQ1 |
                /*--- PDCR_BIT_GPIO   | ---*/
                PDCR_BIT_VDMA   |
                PDCR_BIT_IIC    |
                PDCR_BIT_UART1  |
                /*--- PDCR_BIT_UART0  | ---*/
                PDCR_BIT_WDT    |
                PDCR_BIT_USB    |
                0;

    /*--- init platform ---*/
    RESET->Reg |= UART0_RESET_BIT | GPIO_RESET_BIT | EMAC_PHY_RESET_BIT | MDIO_RESET_BIT | EMACA_RESET_BIT | EMACB_RESET_BIT;

    GPIO->gpio_en.Reg = ~(0              /*--- GPIOs initialisieren ---*/
         /*--- | GPIO_BIT_MMI_DCLK ---*/        /*--- (1 << 27) ---*//*--- mdio nur einschalten wenn benötigt ---*/
         /*--- | GPIO_BIT_MMI_DIO ---*/         /*--- (1 << 26) ---*//*--- auf Profi-VoIP bleibt sonst CPU1 stehen ---*/
         | GPIO_BIT_MBSP0_TFS       /*--- (1 << 25) ---*/
         | GPIO_BIT_MBSP0_RFS       /*--- (1 << 24) ---*/
         | GPIO_BIT_MBSP0_TD        /*--- (1 << 23) ---*/
         | GPIO_BIT_MBSP0_RD        /*--- (1 << 22) ---*/
         | GPIO_BIT_MBSP0_RCLK      /*--- (1 << 21) ---*/
         | GPIO_BIT_MBSP0_TCLK      /*--- (1 << 20) ---*/
         /*--- | GPIO_BIT_EINT1 ---*/           /*--- (1 << 19) ---*/
         /*--- | GPIO_BIT_EINT0 ---*/           /*--- (1 << 18) ---*/
         /*--- | GPIO_BIT_EPHY_FDUPLEX ---*/    /*--- (1 << 17) ---*/
         | GPIO_BIT_EPHY_ACTIVITY   /*--- (1 << 16) ---*/
         | GPIO_BIT_EPHY_LINKON     /*--- (1 << 15) ---*/
         | GPIO_BIT_EPHY_SPEED100   /*--- (1 << 14) ---*/
         | GPIO_BIT_EXT_AFE_CDOUT   /*--- (1 << 13) ---*/   /*--- led ---*/
         | GPIO_BIT_EXT_AFE_CDIN    /*--- (1 << 12) ---*/   /*--- led ---*/
         /*--- | GPIO_BIT_EXT_AFE_RXD0 ---*/    /*--- (1 << 11) ---*/
         | GPIO_BIT_EXT_AFE_RXD1    /*--- (1 << 10) ---*/   /*--- led ---*/
         | GPIO_BIT_EXT_AFE_RX_FS   /*--- (1 <<  9) ---*/   /*--- led ---*/
         /*--- | GPIO_BIT_EXT_AFE_TXD ---*/     /*--- (1 <<  8) ---*/
         | GPIO_BIT_EXT_AFE_TX_FS   /*--- (1 <<  7) ---*/   /*--- led ---*/
         /*--- | GPIO_BIT_EXT_AFE_SCLK ---*/    /*--- (1 <<  6) ---*/
         | GPIO_BIT_FSER_D          /*--- (1 <<  5) ---*/
         | GPIO_BIT_FSER_CLK        /*--- (1 <<  4) ---*/
         /*--- | GPIO_BIT_UART0_RTS ---*/       /*--- (1 <<  3) ---*/
         /*--- | GPIO_BIT_UART0_CTS ---*/       /*--- (1 <<  2) ---*/
         | GPIO_BIT_UART0_TD        /*--- (1 <<  1) ---*/
         | GPIO_BIT_UART0_RD        /*--- (1 <<  0) ---*/
         );

#ifdef XILINX_RESET
    GPIO->gpio_en.Bits.uart0_cts  = 1;              /*--- Xilinx reset Prog_B- Pin auf low ziehen ---*/
    GPIO->gpio_dir.Bits.uart0_cts = 0;
    GPIO->gpio_out.Bits.uart0_cts = 0;
#endif

    /*--- auf der Profi-Voip CPU2 im Reset halten ---*/ 
    /*--- GPIO->gpio_en.Bits.ephy_fduplex = 1; ---*/             /*--- CPU2 in Reset setzten ---*/
    /*--- GPIO->gpio_dir.Bits.ephy_fduplex = 0; ---*/            /*--- Direction setzen ---*/
    /*--- GPIO->gpio_out.Bits.ephy_fduplex = 0; ---*/            /*--- 0 = Reset ---*/

#ifdef DEBUG    /*--- sonst gibt es keine Ausgaben und die Box stellt sich tot ---*/
    init_sio(38400);
#endif

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#ifdef DEBUG
/*------------------------------------------------------------------------------------------*\
 * wenn wir nicht debuggen kann printf, sio & co erstmal in den 2. Preurlader
\*------------------------------------------------------------------------------------------*/
struct gpio_regs     * const _GPIO         = (struct gpio_regs *)&(*(volatile unsigned int *)(GPIO_BASE));
int is_OHIO_CHIP(void) {
    
    if (_GPIO->version.Bits.Id == CHIP_ID_OHIO)
        return 1;
    return 0;

}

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
