/*-----------------------------------------------------------------------------*/
/*                                                                             */
/*   Copyright (C) 1999-2003 by Texas Instruments, Inc.  All rights reserved.  */
/*   Copyright (C) 2001-2003 Telogy Networks.	    						   */
/*                                                                             */
/*-----------------------------------------------------------------------------*/

#ifndef	_HARDWARE_H_ADAM2_
#define	_HARDWARE_H_ADAM2_

#define ASCII_DISP_BASE 	0xbd000038
#define ASCII_DISP_OFFSET   1

#define CS0_BASE            0xb0000000             /*--- Flash ---*/
#define CS1_BASE            0xb4000000             /*--- DRAM ---*/
#define CS2_BASE            UR8_CS2_BASE

#define EMIF_SDRAM_BASE     0x94000000

#define CS3_BASE            0xbc000000             
#define CS4_BASE            0xbd000000
#define CS5_BASE            0xbe000000

#define UR8_CS2_BASE        0xb8000000

/*--- #define UR8_CS3_BASE           0xbc000000 ---*/
/*--- #define UR8_CS4_BASE           0xbd000000 ---*/
/*--- #define UR8_CS5_BASE           0xbe000000 ---*/
#define UR8_ROM_BASE        0xbfc00000
#define UR8_PCI_BASE        0xe0000000

#define ACPEP_CPU_FREQ      50000000

#define KSEG_MSK     	    0xe0000000
#define KSEG0BASE           0x80000000
#define KSEG1BASE           0xa0000000

#ifdef _ASSEMBLER_
#define KSEG1(addr)     (((addr) & ~KSEG_MSK) | KSEG1BASE)
#define KSEG0(addr)     (((addr) & ~KSEG_MSK) | KSEG0BASE)
#define KUSEG(addr)     ((addr) & ~KSEG_MSK)
#else
#define KSEG1(addr)     (((UINT32)(addr) & ~KSEG_MSK) | KSEG1BASE)
#define KSEG0(addr)     (((UINT32)(addr) & ~KSEG_MSK) | KSEG0BASE)
#define KUSEG(addr)   	((UINT32)(addr) & ~KSEG_MSK)
#endif

#define UNCACHED(addr)	KSEG1(addr)
#define CACHED(addr)	KSEG0(addr)
#define PHYS(addr)		KUSEG(addr)
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#define MHZ(x)                    ((x) * 1000 * 1000)

#define FIRMWARE_CPU_CLOCK          MHZ(150)
#define FIRMWARE_SYSTEM_CLOCK       MHZ(125)
#define SYSTEM_CLOCK                (FIRMWARE_SYSTEM_CLOCK/2)

#define MIPS_CLOCK_OHIO             211968000
#define MIPS_CLOCK                  FIRMWARE_CPU_CLOCK

/*------------------------------------------------------------------------------------------*\
 * NWSS Memory Map
 *
 * da der Mips nur 16 Bit Offsets macht teile ich das ganze NWSS grob auf
 *
 * 0x03000000   Global_Register
 * 0x03000040   
 *              zugriff nur vom DSP - wird hier nicht beachtet
 * 0x0300A000   DMA-Controller Register
 *
 * 
 * 0x0304E000   MAC Config Interface
 *
 * 0x03068000   NWSS Buffer / Queue Manager
\*------------------------------------------------------------------------------------------*/
#define UR8_NWSS_MAC_OFF            0x0004E000
#define UR8_MAC1_OFF                0x0
#define UR8_MAC2_OFF                0x800
#define UR8_NWSS_QUEUE_OFF          0x00068000

/*------------------------------------------------------------------------------------------*\
 * ASSEMBLER 
\*------------------------------------------------------------------------------------------*/
#ifdef _ASSEMBLER_

#define ADSLSS_BASE                 0x01000000  /*--- 16 MByte window ---*/
#define UR8_NWSS_BASE               0x03000000

#define UR8_USB_BASE                0x03400000
#define UR8_VOICE_BASE              0x04000000
#define UR8_TDM_BASE                0x08604000

#define EMIF_BASE                   0x08610800
#define EMIF_REF_STATUS_OFF         0x00
#define EMIF_ASYNC_WAIT_OFF         0x04
#define EMIF_SDRAM_CONIFG_OFF       0x08
#define EMIF_SDRAM_REFR_OFF         0x0C
#define EMIF_ASYNC_CS2_OFF          0x10
#define EMIF_ASYNC_CS3_OFF          0x14
#define EMIF_ASYNC_CS4_OFF          0x18
#define EMIF_ASYNC_CS5_OFF          0x1C
#define EMIF_SDRAM_TIMING_OFF       0x20
#define EMIF_TOTAL_ACCESS_OFF       0x30
#define EMIF_TOTAL_ACTIV_OFF        0x40

#define UR8_GPIO_BASE               0x08610900
#define GPIO_DIN_OFF                0x00
#define GPIO_DOUT_OFF               0x04
#define GPIO_PDIR_OFF               0x08
#define GPIO_ENABLE_OFF             0x0C
#define GPIO_CHIP_ID_OFF            0x14

#define UR8_CLOCK_BASE 	            0x08610a00
#define CLOCK_BASE                  UR8_CLOCK_BASE
#define CLK_PDCR_OFF                0x00
#define CLK_PDUCR_OFF               0x08
#define CLK_WKCR_OFF                0x0C
#define CLK_CLOCK_CFG_OFF           0x40
#define CLK_PLL1_OFF                0xC0
#define CLK_PLL2_OFF                0xA0
#define CLK_PLL3_OFF                0xE0
#define PLL_UNRESET_MASK            (1<<9)
#define PLL_NO_BYPASS_MASK          (1<<10)
#define PLL_DISABLE_PLL_MASK        (1<<12)
#define PLL_EXT_BYPASS_MASK         (1<<19)

#define UR8_WDT_BASE                0x08610B00

#define TIMER0_BASE		            0x08610C00
#define TIMER1_BASE		            0x08610D00
#define UARTA_BASE                  0x08610e00
#define UARTB_BASE                  0x08610f00

#define SPI_BASE                    0x08611000
#define UARTDMA_BASE                0x08611400

#define RESET_BASE 		            0x08611600
#define RESET_PRCR_OFF              0x00
#define RESET_STATUS_OFF            0x08
#define UART0_RESET		                (1 <<  0)
#define UART1_RESET		                (1 <<  1)
#define SPI_RESET  		                (1 <<  2)
#define TIMER0_RESET  	                (1 <<  3)
#define TIMER1_RESET  	                (1 <<  4)
#define RESERVED5_RESET                 (1 <<  5)
#define GPIO_RESET 		                (1 <<  6)
#define ADSLSS_RESET  		            (1 <<  7)
#define USB_RESET  		                (1 <<  8)
#define NWSS_RESET  	                (1 <<  9)
#define TDM_RESET  	                    (1 << 10)
#define RESERVED11_RESET  	            (1 << 11)
#define RESERVED12_RESET  	            (1 << 12)
#define RESERVED13_RESET  	            (1 << 13)
#define RESERVED14_RESET  	            (1 << 14)
#define VLYNQ_RESET 	                (1 << 15)
#define PCI_RESET  		                (1 << 16)
#define RESERVED17_RESET                (1 << 17)
#define UART_DMA_RESET                  (1 << 18)
#define RESERVED19_RESET                (1 << 19)
#define C55X_RESET                      (1 << 20)
#define RESERVED21_RESET  	            (1 << 21)
#define MDIO_RESET	    	            (1 << 22)
#define ADSLSS_DSP_RESET                (1 << 23)
#define RESERVED24_RESET                (1 << 24)
#define RESERVED25_RESET                (1 << 25)
#define USB_PHY_RESET                   (1 << 26)
#define RESERVED27                      (1 << 27)
#define RESERVED28                      (1 << 28)
#define MCSP_RESET                      (1 << 29)
#define PCI_RESET_OUT                   (1 << 30)
#define PCI_OUTPUT_EN                   (1 << 31)
#define RESET_SWRC_OFF              0x04
#define RESET_SR_OFF                0x08


#define UR8_VLYNQ0_CTRL_BASE        0x08611800
#define DEV_CONFIG_BASE             0x08611A00
#define BOOTCR                      0x00 
/*--- #define UR8_MII_SEL_REG        KERNEL_ADDR(0x08611A08) ---*/
#define MDIO_BASE                   0x08611E00
#define INTR_BASE		            0x08612400

#define UR8_PCI_CONFIG              0x08614000
#define UR8_MCSP_BASE               0x08620000
#define UR8_VLYNQ_WINDOW            0x0C000000

/*------------------------------------------------------------------------------------------*\
 * C-Code
\*------------------------------------------------------------------------------------------*/
#else   /*--- #ifdef _ASSEMBLER_ ---*/

#define ADSLSS_BASE     (KSEG1(0x01000000))  /*--- 16 MByte window ---*/
#define UR8_NWSS_BASE   (KSEG1(0x03000000))
#define UR8_USB_BASE    (KSEG1(0x03400000))

#define UR8_VOICE_BASE  (KSEG1(0x04000000))
#define UR8_TDM_BASE    (KSEG1(0x08604000))

#define EMIF_BASE       (KSEG1(0x08610800))
/* EMIF registers */
#define EMIF_REG_BASE   (*(volatile unsigned int*)(EMIF_BASE+0x00))

#define EMIF_REV        (*(volatile unsigned int*)(EMIF_BASE+0x00))
#define EMIF_GASYNC     (*(volatile unsigned int*)(EMIF_BASE+0x04))
#define EMIF_DRAMCTL    (*(volatile unsigned int*)(EMIF_BASE+0x08))
#define EMIF_REFRESH    (*(volatile unsigned int*)(EMIF_BASE+0x0c))
#define EMIF_ASYNC_CS0  (*(volatile unsigned int*)(EMIF_BASE+0x10))
#define EMIF_ASYNC_CS3  (*(volatile unsigned int*)(EMIF_BASE+0x14))
#define EMIF_ASYNC_CS4  (*(volatile unsigned int*)(EMIF_BASE+0x18))
#define EMIF_ASYNC_CS5  (*(volatile unsigned int*)(EMIF_BASE+0x1c))

#define UR8_GPIO_BASE   (KSEG1(0x08610900))
#define UR8_CLOCK_BASE  (KSEG1(0x08610a00))
#define UR8_WDT_BASE    (KSEG1(0x08610B00))
#define TIMER0_BASE		(KSEG1(0x08610C00))
#define TIMER1_BASE		(KSEG1(0x08610D00))
#define UARTA_BASE      (KSEG1(0x08610e00))
#define UARTB_BASE      (KSEG1(0x08610f00))
#define UR8_SPI_BASE    (KSEG1(0x08611000))
#define UR8_MCDMA_BASE  (KSEG1(0x08611400))
#define RESET_BASE 		(KSEG1(0x08611600))
#define VLYNQ0_BASE	    (KSEG1(0x08611800))
#define MDIO_BASE       (KSEG1(0x08611E00))
#define INTR_BASE		(KSEG1(0x08612400))
#define UR8_BOOT_BASE	(KSEG1(0x08611a00))
#define BOOTCR     		(*(volatile unsigned *)(0xa8611a00+0x0))

#define TEST_PIN_MUX1   (*(volatile unsigned *)(0xa8611a00+0x04))
#define TEST_PIN_MUX2   (*(volatile unsigned *)(0xa8611a00+0x08))
/*--- im OHIO ist das TEST_PIN_MUX2 Register mit MII_SEL belegt ---*/
#define MII_SEL         (*(volatile unsigned *)(0xa8611a00+0x08))

#define TEST_PIN_MUX3   (*(volatile unsigned *)(0xa8611a00+0x0C))
#define DPLLSELR        (*(volatile unsigned *)(0xa8611a00+0x10))

#define UR8_MCSP_BASE       (KSEG1(0x08620000))
#define UR8_VLYNQ_WINDOW    (KSEG1(0x0C000000))


/* MDIO */
/*--- #include "hw_mdio.h" ---*/

/* GPIO registers */
#include "hw_gpio.h"

/* Clock registers and power down */
#include "hw_clock.h"

#include "hw_bbif.h"

/* UART registers -- sio.c */
#include "hw_uart.h"

#include "hw_i2c.h"

/* RESET registers */
#include "hw_reset.h"

/* Interrupt control registers */
#include "hw_irq.h"

#define MHZ(x)              ((x) * 1000 * 1000)
#define CONF_REFXTAL_FREQ   MHZ(25)
#define CONF_AFEXTAL_FREQ   MHZ(24)
#define CONF_XTAL3IN_FREQ   MHZ(35)
#define CONF_CPU_FREQ       MHZ(150)
#define CONF_SYS_FREQ       MHZ(125)
#define CONF_ADSL_FREQ      MHZ(200)
#define SYS_MAX_F           MHZ(125)
#define SYS_MIN_F           MHZ(25)

#define CPU_SYNC_MAX_F      SYS_MAX_F
#define CPU_ASYNC_MAX_F     MHZ(160)
#define CONF_SDRAM_SZ       MEG(64)

#endif /*--- #else ---*//*--- #ifdef _ASSEMBLER_ ---*/

#endif /* _HARDWARE_H_ADAM2_ */


