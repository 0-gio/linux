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

#define CS0_SIZE            (4*1024*1024)          /*--- Flash ---*/
#define CS1_SIZE            (16*1024*1024)         /*--- DRAM ---*/

#define EMIF_SDRAM_BASE     0x94000000

#define CS3_BASE            0xbc000000             
#define CS3_SIZE            (16*1024*1024)
#define CS4_BASE            0xbd000000
#define CS4_SIZE            (16*1024*1024)
#define CS5_BASE            0xbe000000
#define CS5_SIZE            (16*1024*1024)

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

#define CHIP_ID_OHIO                0x2b
#define CHIP_ID_SANGAM              0x05

/*------------------------------------------------------------------------------------------*\
 * ASSEMBLER 
\*------------------------------------------------------------------------------------------*/
#ifdef _ASSEMBLER_

#define ADSLSS_BASE                 0x01000000  /*--- 16 MByte window ---*/
#define BBIF_BASE                   0x02000000
#define EMACA_BASE   	            0x08610000
#define EMACB_BASE   	            0x08612800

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

#define GPIO_BASE                   0x08610900
#define GPIO_DIN_OFF                0x00
#define GPIO_DOUT_OFF               0x04
#define GPIO_PDIR_OFF               0x08
#define GPIO_ENABLE_OFF             0x0C
#define GPIO_CHIP_ID_OFF            0x14

#define CLOCK_BASE   	            0x08610a00
#define CLK_PDCR_OFF                0x00
#define CLK_PDUCR_OFF               0x08
#define CLK_WKCR_OFF                0x0C

#define CLK_SYSTEM_BASE_OFF         0x20
#define CLK_MIPS_BASE_OFF           0x40
#define CLK_USB_BASE_OFF            0x60
#define CLK_ADSL0_BASE_OFF          0x80
#define CLK_ADSL1_BASE_OFF          0xA0

/*--- SANGAM ---*/
#define CLK_CR_OFF                  0x00
#define CLK_PLLCR_OFF               0x10
#define CLK_CLKPLL_BIT_PLL_DIV			(1 << 11)
#define CLK_CLKPLL_BIT_EN_PLL			(1 <<  2)
#define CLK_CLKPLL_BIT_PLL_MODE			(1 <<  1)
#define CLK_CLKPLL_BIT_STATUS			(1 <<  0)

/*--- Offsets von CLOCK_BASE ---*/
#define CLK_SCLKCR_OFF              0x20
#define CLK_SCLKPLLCR_OFF           0x30
#define CLK_MCLKCR_OFF              0x40
#define CLK_MCLKPLLCR_OFF           0x50
#define CLK_UCLKCR_OFF              0x60
#define CLK_UCLKPLLCR_OFF           0x70
#define CLK_ADSL_CLK0_CR_OFF        0x80
#define CLK_ADSL_CLKPLL0_CR_OFF     0x90
#define CLK_ADSL_CLK1_CR_OFF        0xA0
#define CLK_ADSL_CLKPLL1_CR_OFF     0xB0

/*--- OHIO ---*/
#define CLK_OHIO_MIPS_OFFSET        0x40
#define CLK_OHIO_SYS_OFFSET         0xA0

#define CLK_PCPID_OFF               0x10

#define CLK_MIPS_BASE               0x80        /*--- MIPS CLK ---*/
#define CLK_SYSTEM_BASE             0x100       /*--- SYSTEM CLK ---*/
#define CLK_USB_BASE                0x180       /*--- USB CLK ---*/

#define CLK_PLLCSR_OFF              0x00        /*--- Offsets zu den CLK_..._BASE_OFF ---*/
#define CLK_PLLCSR_EN_BIT               (1 << 0)
#define CLK_PLLCSR_PWRDN_BIT            (1 << 1)
#define CLK_PLLCSR_LOCK_BIT             (1 << 5)
#define CLK_PLLCSR_STABLE_BIT           (1 << 6)
#define CLK_PLLM_OFF                0x10
#define CLK_PREDIV_OFF              0x14
#define CLK_PREDIV_EN_BIT               (1 << 15)
#define CLK_POSTDIV_OFF             0x18
#define CLK_POSTDIV_EN_BIT              (1 << 15)
#define CLK_PLLCMD_OFF              0x38
#define CLK_PLLCMD_GOSET_BIT            (1 << 0)
#define CLK_PLLSTAT_OFF             0x3C
#define CLK_PLLSTAT_GOSTAT_BIT          (1 << 0)
#define CLK_PLLCMDEN_OFF            0x40
#define CLK_PLLCMDEN_GOSET_BIT          (1 << 0)

#define CLK_M_PLLCSR                0x80        /*--- MIPS CLK ---*/
#define CLK_M_PLLM                  0x90
#define CLK_M_PREDIV                0x94
#define CLK_M_POSTDIV               0x98
#define CLK_M_PLLCMD                0xB8
#define CLK_M_PLLSTAT               0xBC
#define CLK_M_PLLCMDEN              0xC0
#define CLK_S_PLLCSR                0x100       /*--- SYSTEM CLK ---*/
#define CLK_S_PLLM                  0x110
#define CLK_S_PREDIV                0x114
#define CLK_S_POSTDIV               0x118
#define CLK_S_PLLCMD                0x138
#define CLK_S_PLLSTAT               0x13C
#define CLK_S_PLLCMDEN              0x140
#define CLK_U_PLLCSR                0x180       /*--- USB CLK ---*/
#define CLK_U_PLLM                  0x190
#define CLK_U_PREDIV                0x14
#define CLK_U_POSTDIV               0x198
#define CLK_U_PLLCMD                0x1B8
#define CLK_U_PLLSTAT               0x1BC
#define CLK_U_PLLCMDEN              0x1C0

#define UARTA_BASE                  0x08610e00
#define UARTB_BASE                  0x08610f00
#define I2C_BASE                    0x08611000
#define RESET_BASE 		            0x08611600
#define RESET_PRCR_OFF              0x00
#define RESET_STATUS_OFF            0x08
#define UART0_RESET		                (1 <<  0)
#define UART1_RESET		                (1 <<  1)
#define IIC_RESET  		                (1 <<  2)
#define TIMER0_RESET  	                (1 <<  3)
#define TIMER1_RESET  	                (1 <<  4)
#define RESERVED5_RESET                 (1 <<  5)
#define GPIO_RESET 		                (1 <<  6)
#define ADSLSS_RESET  		            (1 <<  7)
#define USB_RESET  		                (1 <<  8)
#define SAR_RESET  		                (1 <<  9)
#define RESERVED10_RESET  	            (1 << 10)
#define VDMAVT_RESET  		            (1 << 11)
#define FSER_RESET  		            (1 << 12)
#define RESERVED13_RESET  	            (1 << 13)
#define RESERVED14_RESET  	            (1 << 14)
#define RESERVED15_RESET 	            (1 << 15)
#define VLYNQ1_RESET  		            (1 << 16)
#define EMACA_RESET 	                (1 << 17)
#define DMA_RESET                       (1 << 18)
#define BIST_RESET                      (1 << 19)
#define VLYNQ0_RESET                    (1 << 20)
#define EMACB_RESET      	            (1 << 21)
#define MDIO_RESET	    	            (1 << 22)
#define ADSLSS_DSP_RESET                (1 << 23)
#define RESERVED24_RESET                (1 << 24)
#define RESERVED25_RESET                (1 << 25)
#define EMAC_PHY_RESET  	            (1 << 26)
#define RESET_SWRC_OFF              0x04
#define RESET_SR_OFF                0x08

#define MDIO_BASE                   0x08611E00
#define INTR_BASE		            0x08612400
#define DEV_CONFIG_BASE             0x08611A00
#define BOOTCR_OFF                  0x00
#define BOOT_CS0_CONFIG_AR7             (1 << 0)
#define BOOT_CS1_CONFIG_AR7             (2 << 0)
#define BOOT_CS3_CONFIG_AR7             (3 << 0)
#define BOOT_CS4_CONFIG_AR7             (4 << 0)
#define BOOT_EEPROM_CONFIG_AR7          (5 << 0)
#define BOOT_EEPROM_LARGE_CONFIG_AR7    (6 << 0)
#define BOOT_VLYNQ_CONFIG_AR7           (7 << 0)
#define WDTHE_CONFIG_AR7                (1 << 4)
#define PLL_BYP_CONFIG_AR7              (1 << 5)
#define ENDIAN_CONFIG_AR7               (1 << 6)
#define FLASHW_CONFIG_AR7               (1 << 7)
#define EMIFRATE_CONFIG_AR7             (1 << 9)
#define EMIFTEST_CONFIG_AR7             (1 << 10)
#define BOOTS_INT_CONFIG_AR7            (1 << 11)
#define SYSPLL_SEL_CONFIG_AR7           (1 << 14)
#define MIPSPLL_SEL_CONFIG_AR7          (1 << 16)
#define USBPLL_SEL_CONFIG_AR7           (1 << 18)
#define EPHYPLL_SEL_CONFIG_AR7          (1 << 20)
#define ADSLPLL_SEL_CONFIG_AR7          (1 << 22)
#define ADSLRST_CONFIG_AR7              (1 << 24)
#define MIPS_ASYNC_CONFIG_AR7           (1 << 25)
#define DEFAULT_CONFIG_AR7              (1 << 26)

#define BOOT_CS0_CONFIG_OHIO            (1 << 0)
#define BOOT_CS1_CONFIG_OHIO            (2 << 0)
#define BOOT_CS3_CONFIG_OHIO            (3 << 0)
#define BOOT_CS4_CONFIG_OHIO            (4 << 0)
#define BOOT_EEPROM_CONFIG_OHIO         (5 << 0)
#define BOOT_EEPROM_LARGE_CONFIG_OHIO   (6 << 0)
#define BOOT_VLYNQ_CONFIG_OHIO          (7 << 0)
#define WDTHE_CONFIG_OHIO               (1 << 4)
#define PLL_BYP_CONFIG_OHIO             (1 << 5)
#define ENDIAN_CONFIG_OHIO              (1 << 6)
#define FLASHW_CONFIG_OHIO              (1 << 7)
#define EMIFRATE_CONFIG_OHIO            (1 << 9)
#define EMIFTEST_CONFIG_OHIO            (1 << 10)
#define BOOTS_INT_CONFIG_OHIO           (1 << 11)
#define VLYNQ_CLK_DIR_CONFIG_OHIO       (1 << 14)
#define MIPS_2TO1_CONFIG_OHIO           (1 << 15)
#define ADSLRST_CONFIG_OHIO             (1 << 24)
#define MIPS_ASYNC_CONFIG_OHIO          (1 << 25)
#define DEFAULT_CONFIG_OHIO             (1 << 26)


#define TIMER0_BASE		            0x08610C00
#define TIMER1_BASE		            0x08610D00

/*------------------------------------------------------------------------------------------*\
 * C-Code
\*------------------------------------------------------------------------------------------*/
#else   /*--- #ifdef _ASSEMBLER_ ---*/

#define ADSLSS_BASE     (KSEG1(0x01000000))  /*--- 16 MByte window ---*/
#define BBIF_BASE       (KSEG1(0x02000000))
#define EMACA_BASE   	(KSEG1(0x08610000))
#define EMACB_BASE   	(KSEG1(0x08612800))
#define EMIF_BASE       (KSEG1(0x08610800))
#define EMIF_REFRESH    (*(volatile unsigned int*)(EMIF_BASE+0x0c))

#define GPIO_BASE       (KSEG1(0x08610900))
#define CLOCK_BASE   	(KSEG1(0x08610a00))
#define UARTA_BASE      (KSEG1(0x08610e00))
#define UARTB_BASE      (KSEG1(0x08610f00))
#define I2C_BASE        (KSEG1(0x08611000))
#define RESET_BASE 		(KSEG1(0x08611600))
#define VLYNQ0_BASE	    (KSEG1(0x08611800))
#define MDIO_BASE       (KSEG1(0x08611E00))
#define INTR_BASE		(KSEG1(0x08612400))
#define BOOT_BASE		(KSEG1(0x08611a00))
#define TIMER0_BASE		(KSEG1(0x08610C00))
#define TIMER1_BASE		(KSEG1(0x08610D00))

#define BOOTCR     		(*(volatile unsigned *)(0xa8611a00+0x0))

#define TEST_PIN_MUX1   (*(volatile unsigned *)(0xa8611a00+0x04))
#define TEST_PIN_MUX2   (*(volatile unsigned *)(0xa8611a00+0x08))
/*--- im OHIO ist das TEST_PIN_MUX2 Register mit MII_SEL belegt ---*/
#define MII_SEL         (*(volatile unsigned *)(0xa8611a00+0x08))

#define TEST_PIN_MUX3   (*(volatile unsigned *)(0xa8611a00+0x0C))
#define DPLLSELR        (*(volatile unsigned *)(0xa8611a00+0x10))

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


