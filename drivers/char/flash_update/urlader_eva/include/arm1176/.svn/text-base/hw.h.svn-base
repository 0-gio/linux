/*
 *
 * puma5.h
 * Description:
 * puma5 parent header file, has all macros related to H/W
 *
 *
 * Copyright (C) 2008, Texas Instruments, Incorporated
 *
 *  This program is free software; you can distribute it and/or modify it
 *  under the terms of the GNU General Public License (Version 2) as
 *  published by the Free Software Foundation.
 *
 *  This program is distributed in the hope it will be useful, but WITHOUT
 *  ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 *  FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License
 *  for more details.
 *
 *  You should have received a copy of the GNU General Public License along
 *  with this program; if not, write to the Free Software Foundation, Inc.,
 *  59 Temple Place - Suite 330, Boston MA 02111-1307, USA.
 *
 */


#ifndef _PUMA5_H
#define _PUMA5_H

#ifndef __ASSEMBLER__
extern void early_put_char(char c);
#endif /*--- #ifndef __ASSEMBLER__ ---*/

#define IO_ADDRESS(x)               (x)

#define PUMA5_SDRAM_BASE			(0x80000000)
#define AVALANCHE_SDRAM_BASE 		PUMA5_SDRAM_BASE
#define EMIF_SDRAM_BASE 		    PUMA5_SDRAM_BASE

#define CACHE_LINE_SIZE     32	

/*----------------------------------------------------
 * Puma5's Module Base Addresses
 *--------------------------------------------------*/
#define AVALANCHE_DSLSS_PERIPHERAL_BASE  (IO_ADDRESS(0x01000000))
#define AVALANCHE_DSLSS_DMEM_BASE        (IO_ADDRESS(0x01C00000))
#define AVALANCHE_NWSS_SLAVE_BASE        (IO_ADDRESS(0x03000000))
#define AVALANCHE_USB20_OTG_SLAVE_BASE   (IO_ADDRESS(0x03300000))
#define AVALANCHE_VOICESS_BASE           (IO_ADDRESS(0x04000000))
#define AVALANCHE_TDM_BASE               (IO_ADDRESS(0x08604000))
#define AVALANCHE_IO_POWER_CTRL_PDCR_BASE (IO_ADDRESS(0x08611B30))
#define AVALANCHE_EMIF_CONTROL_BASE      (IO_ADDRESS(0x08610800)) 
#define AVALANCHE_SDRAM_CONTROL_BASE     (IO_ADDRESS(0x20000000)) 
#define     SDRAM_CTRL_STATUS_OFF           0x4
#define     SDRAM_CTRL_BANKCFG_OFF          0x8
#define     SDRAM_CTRL_REFRESH_OFF          0xC
#define     SDRAM_CTRL_TIMING1_OFF          0x10
#define     SDRAM_CTRL_TIMING2_OFF          0x14
#define     SDRAM_CTRL_PHYRESET_OFF         0x60
#define     SDRAM_CTRL_PHYCTRL_OFF          0xE4


#define AVALANCHE_GPIO_BASE              (IO_ADDRESS(0x08610900))
#define REG_GPIOIN                        (AVALANCHE_GPIO_BASE + 0x0)
#define REG_GPIOOUT                       (AVALANCHE_GPIO_BASE + 0x4)
#define REG_GPIODIR                       (AVALANCHE_GPIO_BASE + 0x8)
#define REG_GPIOEN                        (AVALANCHE_GPIO_BASE + 0xC)

#define REG_AUX_GPIOIN                    (AVALANCHE_GPIO_BASE + 0x28)
#define REG_AUX_GPIOOUT                   (AVALANCHE_GPIO_BASE + 0x2C)
#define REG_AUX_GPIODIR                   (AVALANCHE_GPIO_BASE + 0x30)
#define REG_AUX_GPIOEN                    (AVALANCHE_GPIO_BASE + 0x34)

#define AVALANCHE_AUX_GPIO_OFFSET		  (0x28)

#define AVALANCHE_ARM_PLL_BASE     		 (IO_ADDRESS(0x08620000))
#define ARM_PLLCTL_OFFSET                   0x100
#define ARM_PLLM_OFFSET                     0x110
#define ARM_PREDIV_OFFSET                   0x114
#define ARM_PLLDIV1_OFFSET                  0x118
#define ARM_PLLDIV2_OFFSET                  0x11C
#define ARM_PLLDIV3_OFFSET                  0x120
#define ARM_PLLDIV4_OFFSET                  0x160
#define ARM_PLLDIV5_OFFSET                  0x164
#define ARM_PLLDIV6_OFFSET                  0x168
#define ARM_PLLDIV7_OFFSET                  0x16C
#define ARM_OSCDIV1_OFFSET                  0x124
#define ARM_PLLCMD_OFFSET                   0x138
#define ARM_PLLSTAT_OFFSET                  0x13C

#define AVALANCHE_RST_CTRL_RSTYPE_BASE	 (AVALANCHE_ARM_PLL_BASE + 0xE4)
#define AVALANCHE_WATCHDOG_TIMER_BASE    (IO_ADDRESS(0x08611F00))
#define AVALANCHE_TIMER0_BASE            (IO_ADDRESS(0x08610B00))
#define AVALANCHE_TIMER1_BASE            (IO_ADDRESS(0x08610C00))
#define AVALANCHE_TIMER2_BASE            (IO_ADDRESS(0x08610D00))
#define AVALANCHE_UART0_REGS_BASE        (IO_ADDRESS(0x08610E00))
#define AVALANCHE_UART1_REGS_BASE        (IO_ADDRESS(0x08610F00))
#define AVALANCHE_IIC_REGS_BASE          (IO_ADDRESS(0x08611000))
#define AVALANCHE_SPI_BASE               (IO_ADDRESS(0x08612500))
#define AVALANCHE_CODEC_SPI_BASE         (IO_ADDRESS(0x086040C8))
#define AVALANCHE_UART0_DMA_REGS_BASE    (IO_ADDRESS(0x08611400))
#define AVALANCHE_RESET_CONTROL_BASE     (IO_ADDRESS(0x08611600))
#define AVALANCHE_LOW_VLYNQ_CONTROL_BASE (IO_ADDRESS(0x08611800))
#define AVALANCHE_DCL_BASE               (IO_ADDRESS(0x08611A00))
#define AVALANCHE_PSC_BASE				 (IO_ADDRESS(0x08621000))
#define AVALANCHE_SYSTEM_REG_BASE        (IO_ADDRESS(0x08611A00))
#define AVALANCHE_INTC_BASE              (INTC_VIRT)
#define AVALANCHE_PCI_CFG_BASE           (IO_ADDRESS(0x08614000))
/*--- #define AVALANCHE_MCSP_BASE              (IO_ADDRESS(0x08620000)) ---*/
#define AVALANCHE_LOW_VLYNQ_MEM_MAP_BASE (IO_ADDRESS(0x0C000000))

#define SPI_BASE            AVALANCHE_SPI_BASE
#define SPI_MM0_BASE        0x48000000      /*--- memorymapped SPI-Flash ---*/
#define SPI_MM1_BASE        0x4C000000      /*--- memorymapped SPI-Flash ---*/

/* Networking sub-system defines */
#define AVALANCHE_MDIO_BASE             (IO_ADDRESS(0x03048000))
#define AVALANCHE_LOW_CPMAC_BASE        (IO_ADDRESS(0x0304E000))
#define AVALANCHE_HIGH_CPMAC_BASE       (IO_ADDRESS(0x0304E800))


#define AVALANCHE_NWSS_DMA0_CHNCFG_BASE (IO_ADDRESS(0x03008000))
#define AVALANCHE_NWSS_DMA0_GBLCFG_BASE (IO_ADDRESS(0x03009000))
#define AVALANCHE_NWSS_DMA0_SCHEDCFG_BASE (IO_ADDRESS(0x03009800))
#define AVALANCHE_NWSS_DMA0_SCHEDTBL_BASE (IO_ADDRESS(0x03009C00))

#define AVALANCHE_NWSS_DMA1_CHNCFG_BASE (IO_ADDRESS(0x0300A000))
#define AVALANCHE_NWSS_DMA1_GBLCFG_BASE (IO_ADDRESS(0x0300B000))
#define AVALANCHE_NWSS_DMA1_SCHEDCFG_BASE (IO_ADDRESS(0x0300B800))
#define AVALANCHE_NWSS_DMA1_SCHEDTBL_BASE (IO_ADDRESS(0x0300BC00))

#define AVALANCHE_NWSS_CPDSP_MAILBOX_BASE   (IO_ADDRESS(0x0300C000))
#define AVALANCHE_NWSS_MPDSP_MAILBOX_BASE   (IO_ADDRESS(0x0300C100))
#define AVALANCHE_NWSS_QPDSP_MAILBOX_BASE   (IO_ADDRESS(0x0300C200))

#define AVALANCHE_INTD_BASE             (IO_ADDRESS(0x03064000)) 
#define AVALANCHE_NWSS_QMGR_RGN_BASE    (IO_ADDRESS(0x0306A000))
#define AVALANCHE_NWSS_DESCMEM_RGN_BASE (IO_ADDRESS(0x0306B000))
#define AVALANCHE_NWSS_QMGMT_RGN_BASE   (IO_ADDRESS(0x03070000))
#define AVALANCHE_NWSS_QSTATUS_RGN_BASE (IO_ADDRESS(0x03020000))

#define AVALANCHE_NWSS_PDSP_CTRL_RGN_BASE  IO_ADDRESS(0x0300D000)
#define AVALANCHE_NWSS_CPDSP_CTRL_RGN_BASE (AVALANCHE_NWSS_PDSP_CTRL_RGN_BASE + (0x100 * 0))
#define AVALANCHE_NWSS_MPDSP_CTRL_RGN_BASE (AVALANCHE_NWSS_PDSP_CTRL_RGN_BASE + (0x100 * 1))
#define AVALANCHE_NWSS_QPDSP_CTRL_RGN_BASE (AVALANCHE_NWSS_PDSP_CTRL_RGN_BASE + (0x100 * 2))
#define AVALANCHE_NWSS_APDSP_CTRL_RGN_BASE (AVALANCHE_NWSS_PDSP_CTRL_RGN_BASE + (0x100 * 3))

#define AVALANCHE_NWSS_BMGR_BASE    (IO_ADDRESS(0x03068000))

#define AVALANCHE_NWSS_PDSP_IRAM_RGN_BASE  (IO_ADDRESS(0x03080000))
#define AVALANCHE_NWSS_CPDSP_IRAM_RGN_BASE (AVALANCHE_NWSS_PDSP_IRAM_RGN_BASE + (0x8000 * 0))
#define AVALANCHE_NWSS_MPDSP_IRAM_RGN_BASE (AVALANCHE_NWSS_PDSP_IRAM_RGN_BASE + (0x8000 * 1))
#define AVALANCHE_NWSS_QPDSP_IRAM_RGN_BASE (AVALANCHE_NWSS_PDSP_IRAM_RGN_BASE + (0x8000 * 2))
#define AVALANCHE_NWSS_APDSP_IRAM_RGN_BASE (AVALANCHE_NWSS_PDSP_IRAM_RGN_BASE + (0x8000 * 3))

#define AVALANCHE_NWSS_CPDSP_SCRATCH_RAM_BASE   (IO_ADDRESS(0x03100000))
#define AVALANCHE_NWSS_MPDSP_SCRATCH_RAM_BASE   (IO_ADDRESS(0x03110000))
#define AVALANCHE_NWSS_ONCHIPDESC_BASE          (AVALANCHE_NWSS_MPDSP_SCRATCH_RAM_BASE + 0x40)
#define AVALANCHE_NWSS_QPDSP_SCRATCH_RAM_BASE   (IO_ADDRESS(0x03120000))

#define AVALANCHE_NWSS_PACKET_RAM_BASE  (IO_ADDRESS(0x03160000)) 
#define AVALANCHE_NWSS_APDSP_CMD_BASE   (AVALANCHE_NWSS_PACKET_RAM_BASE + 0x7C00)
#define AVALANCHE_NWSS_APDSP_MAILBOX_BASE   AVALANCHE_NWSS_APDSP_CMD_BASE
#define AVALANCHE_NWSS_APDSP_PREFBLK_BASE   (AVALANCHE_NWSS_PACKET_RAM_BASE + 0x7000)

#define AVALANCHE_ARM_CLKC_BASE			(VOLCANO_VIRT + 0xF1FE4)
#define AVALANCHE_SYS_CLKC_BASE			(VOLCANO_VIRT + 0xF1FE8) /* 0xCFFF1FE8 */
#define AVALANCHE_VBUS_CLKC_BASE		(VOLCANO_VIRT + 0xF1FEC) /* 0xCFFF1FEC */

#define AVALANCHE_PG_INFO_REG 			IO_ADDRESS(0x08611A18)
#define AVALANCHE_PG_INFO_MASK			(0x000000F0)
#define AVALANCHE_PG_INFO_SHIFT			(4)


/* We are trying to pick kernel boot params from Adam2's stack 
 * This is required because Adam2 is not aware of Arm Linux boot
 * requirements. 0xDBDA is the location in Adam2's stack where
 * kernel boot params arer stored.
 * This is not required once we move on to u-boot
 */
#ifdef CONFIG_AVALANCHE_ADAM2
#define AVALANCHE_CMDLINE_BASE		(PUMA5_SDRAM_BASE + 0x500)
#else
/* This is the location from where Linux should pick the Atag list 
 * created by the bootloader (mostly uboot) */
#define PUMA5_BOOT_PARAM_BASE		(PUMA5_SDRAM_BASE + 0x100)
#endif

#define AVALANCHE_SPI_REF_CLOCK				CLKC_ARM
#define AVALANCHE_CODEC_SPI_REF_CLOCK		CLKC_VBUS
#define AVALANCHE_CPGMAC_REF_CLOCK			CLKC_SYS
#define AVALANCHE_MDIO_REF_CLOCK			CLKC_SYS

/*----------------------------------------------------
 * Puma5 Interrupt Map (Primary Interrupts)
 *--------------------------------------------------*/
#define AVALANCHE_UNIFIED_SECONDARY_INT 0
/* Reserved 1 */
/* Reserved 2 */
/* Reserved 3 */
#define AVALANCHE_TIMER_0_INT           4
#define AVALANCHE_TIMER_1_INT           5
#define AVALANCHE_TIMER_2_INT           6
#define AVALANCHE_UART0_INT             7
#define AVALANCHE_UART1_INT             8
/* Reserved 9 */
/* Reserved 10 */
/* Reserved 11 */
/* Reserved 12 */
/* Reserved 13 */
/* Reserved 14 */
/* Reserved 15 */
/* Reserved 16 */
/* Reserved 17 */
/* Reserved 18 */
/* Reserved 19 */
#define AVALANCHE_LOW_VLYNQ_INT			20
#define AVALANCHE_CODEC_SPI_INT   		21
/* Reserved 22 */
#define AVALANCHE_CPGMAC_INT            23
#define AVALANCHE_SRTR_USB_INT          24
#define AVALANCHE_INTD_BASE_INT         25
/* Session Router Interrupt 26 */
/* Session Router Interrupt 27 */
/* Session Router Interrupt 28 */
/* Session Router Interrupt 29 */
/* Session Router Interrupt 30 */
/* Session Router Interrupt 31 */
/* Session Router Interrupt 32 */
/* Session Router Interrupt 33 */
/* Session Router Interrupt 34 */
/* Session Router Interrupt 35 */
/* Session Router Interrupt 36 */
/* Session Router Interrupt 37 */
/* Session Router Interrupt 38 */
/* Session Router Interrupt 39 */
/* Session Router Interrupt 40 */
#define AVALANCHE_I2C_INT               41
/* Session Router Interrupt 42 */
/* Session Router Interrupt 43 */
/* Session Router Interrupt 44 */
/* Session Router Interrupt 45 */
/* Session Router Interrupt 46 */
/* Session Router Interrupt 47 */
/* Session Router Interrupt 48 */
/* Session Router Interrupt 49 */
/* Session Router Interrupt 50 */
/* Reserved 51 */
/* Reserved 52 */
/* Reserved 53 */
/* Reserved 54 */
/* Reserved 55 */
/* Reserved 56 */
/* Reserved 57 */
/* Reserved 58 */
/* Reserved 59 */
/* Reserved 60 */
/* Reserved 61 */
/* Reserved 62 */
/* Reserved 63 */

/*-----------------------------------------------------------
 * Puma5 PSC module and domain id
 *---------------------------------------------------------*/
#define AVALANCHE_SPI_INT   			 73 /* Exception Num 9*/ 
/** \enum PAL_SYS_PSC_MODULE_T
	\brief Enum for modules which can do power/sleep/reset 
			management using PSC. Use these defines for
			all Pal APIs (Reset, Power and PSC)
*/
#ifndef __ASSEMBLER__
typedef enum PAL_SYS_PSC_MODULE_tag
{
    PSC_ARM = 0,		/* direct from pllctrl */
	PSC_VLYNQ,
	PSC_DSPSS,			/* async reset */
	PSC_MPEG_OUT,		
	PSC_DDR_PHY,
	PSC_EMIF3E,			/* soft reset to emif3e */
	PSC_CPSPDMA,
	PSC_MCDMA,
	PSC_TDM,
	PSC_BBU,
	PSC_PERF_MON,
	PSC_DOCSIS_MAC,
	PSC_GROUP1, /* Group 1 - slow peripherals, uart0, wdt, i2c, dspintc */
	PSC_UART1,
	PSC_GPIO,
	PSC_TIMER0,
	PSC_TIMER1,
	PSC_TIMER2,
	PSC_ROM,
	PSC_ASYNC_EMIF,
	PSC_MMAP_SPI,
	PSC_DEBUG_SS,
	PSC_SRAM,
	PSC_GROUP2,			/* Buses - bootcfg, scr and bridges */
	PSC_SR_CLK0,		/* cpdsp */ 
	PSC_SR_CLK1,		/* mpdsp */
	PSC_SR_CLK2,		/* cpdsp */
	PSC_SR_CLK3,		/* qpdsp */
	PSC_SR_CLK4,		/* LUT 400 Mhz */
	PSC_SR_CLK5,		/* new clock for dma1 */
	PSC_SR_CLK6,		/* usb */
	PSC_SR_CLK7,		/* ethernet + mdio */
	PSC_ADC_DUMP,		
	PSC_RESERVED,		/* Reserved */
	PSC_USB_PHY,
	PSC_DSP_PROXY,
	PSC_EMIF3E_VRST,	/* generate vrst (por) to emif3 */
	PAL_SYS_MAX_PSC_MODULES
}PAL_SYS_PSC_MODULE_T;

/** \enum PAL_SYS_PSC_DOMAIN_T
	\brief Enum for domains which can do power management using PSC
*/
typedef enum PAL_SYS_PSC_DOMAIN_tag
{
	PSC_PD_ARM=0,
	PAL_SYS_MAX_PSC_DOMAINS
/*	PSC_PD_GEM, */ /* not used in puma5 */
}PAL_SYS_PSC_DOMAIN_T;
#endif /*--- #ifndef __ASSEMBLER__ ---*/

/*-----------------------------------------------------------
 * Puma5's Reset Bits
 *---------------------------------------------------------*/
#define AVALANCHE_UART0_RESET_BIT               0
#define AVALANCHE_UART1_RESET_BIT               1
#define AVALANCHE_SPI_RESET_BIT                 2
#define AVALANCHE_TIMER0_RESET_BIT              3
#define AVALANCHE_TIMER1_RESET_BIT              4
/* Reserved 5 */
#define AVALANCHE_GPIO_RESET_BIT                6
#define AVALANCHE_DSLSS_RESET_BIT               7
#define AVALANCHE_USB_RESET_BIT                 8
#define AVALANCHE_NWSS_RESET_BIT                9
#define AVALANCHE_TDM_RESET_BIT                 10
/* Reserved 11 */
/* Reserved 12 */
/* Reserved 13 */
/* Reserved 14 */
#define AVALANCHE_LOW_VLYNQ_RESET_BIT           15
#define AVALANCHE_PCI_RESET_BIT                 16
/* Reserved 17 */
#define AVALANCHE_CPMAC_ETH0_RESET_BIT		17
#define AVALANCHE_UART_DMA_RESET_BIT            18
/* Reserved 19 */
#define AVALANCHE_C55X_RESET_BIT                20
/* Reserved 21 */
#define AVALANCHE_CPMAC_ETH1_RESET_BIT		21
#define AVALANCHE_MDIO_RESET_BIT                22
#define AVALANCHE_DSLSS_DSP_RESET_BIT           23
/* Reserved 24 */
/* Reserved 25 */
#define AVALANCHE_USBPHY_RESET_BIT              26
/* Reserved 27 */
/* Reserved 28 */
#define AVALANCHE_MCSP_RESET_BIT                29
#define AVALANCHE_PCI_RESET_OUTPUT_BIT          30
#define AVALANCHE_PCI_RESET_OUTPUT_BUFFER_ENABLE_BIT    31
#define AVALANCHE_WDT_RESET_BIT					(-1) /* no reset bit for watchdog on older PRCR */

/*-----------------------------------------------------------
 * Puma5's Power Bits: TODO: Some of the modules here are not present on Puma5, update when spec is updated.
 *---------------------------------------------------------*/
#define AVALANCHE_POWER_MODULE_ROMP             2
#define AVALANCHE_POWER_MODULE_MDIOP            3
#define AVALANCHE_POWER_MODULE_SPIP             4
#define AVALANCHE_POWER_MODULE_C55XP            5
#define AVALANCHE_POWER_MODULE_RAMP             6
#define AVALANCHE_POWER_MODULE_TIMER1P          7
#define AVALANCHE_POWER_MODULE_TIMER0P          8
#define AVALANCHE_POWER_MODULE_WDTIMERP         9
#define AVALANCHE_POWER_MODULE_GPIOP            10
#define AVALANCHE_POWER_MODULE_NWSSP            11
#define AVALANCHE_POWER_MODULE_MCBSPP           12
#define AVALANCHE_POWER_MODULE_UARTP            13
#define AVALANCHE_POWER_MODULE_USBP             14
#define AVALANCHE_POWER_MODULE_BISTP            15
#define AVALANCHE_POWER_MODULE_VLYNQ0P          16
#define AVALANCHE_POWER_MODULE_PCIP             17
#define AVALANCHE_POWER_MODULE_EMIFP            18
#define AVALANCHE_POWER_MODULE_TDMP             19
#define AVALANCHE_POWER_MODULE_DSLSSP           20
#define AVALANCHE_POWER_MODULE_DMAP             21
#define AVALANCHE_POWER_MODULE_FILTERP          22
#define AVALANCHE_POWER_MODULE_PBISTP           23

/*-----------------------------------------------------------------------------
 * Puma5's system register.
 *---------------------------------------------------------------------------*/
#define AVALANCHE_DCL_BOOTCR        AVALANCHE_DCL_BASE
#define AVALANCHE_DCL_MII1SELREG    (AVALANCHE_DCL_BASE + 0x18)
#define AVALANCHE_EMIF_SDRAM_CFG    (AVALANCHE_EMIF_CONTROL_BASE + 0x8)
#define AVALANCHE_RST_CTRL_PRCR     AVALANCHE_RESET_CONTROL_BASE
#define AVALANCHE_RST_CTRL_SWRCR    (AVALANCHE_RESET_CONTROL_BASE + 0x4)
#define AVALANCHE_RST_CTRL_RSR      (AVALANCHE_RESET_CONTROL_BASE + 0x8)
#define AVALANCHE_POWER_CTRL_PDCR   (IO_ADDRESS(0x08610A00))
#define AVALANCHE_WAKEUP_CTRL_WKCR  (IO_ADDRESS(0x08610A0C))

#define  AVALANCHE_BASE_BAUD                      (3686400 / 16)

#include "puma5_boards.h"

#define AVALANCHE_ARM_FREQ_DEFAULT		400000000
#define AVALANCHE_SBUS_FREQ_DEFAULT   	200000000
#define AVALANCHE_PBUS_FREQ_DEFAULT   	100000000

/*
 * Source: http://www.dal.asp.ti.com/dsl/projects/ip-mod/module-ids.htm
 *
 * NOTE: Minor rev number ignored 
 * TODO: pupulate for Puma5 
 */

#define AVALANCHE_MDIO_HW_MODULE_REV            0x000070100
#define AVALANCHE_USB20_OTG_HW_MODULE_REV       0x000140100

/* These module IDs are created by fixing the MSB as 1
 * Bit 31:0 bits30-16: ModuleID
 *             bits15-0:  Reserved for now.
 *
 * In future can be used as
 * Bits 15-8: Major rev number,
 * Bits 7-0:  Minor rev number
 *
 */
#define AVALANCHE_SPI_HW_MODULE_REV             0x80010000
#define AVALANCHE_TDM_HW_MODULE_REV             0x80020000
#define AVALANCHE_NWSS_HW_MODULE_REV            0x80030000
#define AVALANCHE_CPMAC_HW_MODULE_REV		0x00500102


/***************************************
 *
 * Watch Dog Timer macros
 *
 ***************************************/
/* all value are in seconds */
#define AVALANCHE_WDT_MARGIN_MAX_VAL        42
#define AVALANCHE_WDT_MARGIN_DEF_VAL   		42  
#define AVALANCHE_WDT_MARGIN_MIN_VAL        1

/* This might change for SOCs */
#define AVALANCHE_WDT_ENABLE_VALUE			(WDTIMER_CTRL_ENABLE)
#define AVALANCHE_WDT_DISABLE_VALUE 		(WDTIMER_CTRL_DISABLE)

/* this is used in the character driver */
#define AVALANCHE_WDT_NAME					"Puma5 Watchdog"

/* Puma5 doesnt have a reset register, so we have to use the watchdog */
/* used by the arch reset function for resetting the device */
#define AVALANCHE_WDT_RESET_MARGIN		1 /* reset in 1 millisecond after we enable watchdog */


/****************************************
 *
 * Clock Controller macros
 *
 ***************************************/

/* Misc PLL registers */
#define AVALANCHE_USB_PLL_BASE 		(IO_ADDRESS(0x08620400))
#define AVALANCHE_GMII_PLL_BASE 	(IO_ADDRESS(0x08620200))
#define AVALANCHE_DOCSIS_PLL_BASE 	(IO_ADDRESS(0x08620200)) /* FIXME - no info available */

/* sets the specified bit in bootcr -  */
#define SET_BOOTCR(bit) (*bootcr_reg) |= (1 << bit);


/* reads the specified bit in bootcr -  */
#define GET_BOOTCR(bit) (((*bootcr_reg) >> bit) & 0x1);

/* vlynq direction (master/slave) bit */
#define PAL_SYS_CLKC_VLYNQ_DIR_BIT	(6)


#define AVALANCHE_GMII_CLOCK_SPEED (125 * 1000000)
#define AVALANCHE_USB_CLOCK_SPEED (24 * 1000000)

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#define CACHED                                  /*--- KSEG0 im mips ---*/
#define UNCACHED                                /*--- KSEG1 im mips ---*/
#define PHYS                    (unsigned int)  /*--- KUSEG im mips ---*/

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#define MHZ(x)                      ((x) * 1000 * 1000)

#define PAGE_SHIFT                  12
#define PAGE_SIZE		            (1UL << PAGE_SHIFT)


#endif /*_PUMA5_H */

