/*-----------------------------------------------------------------------------*/
/*                                                                             */
/*   Copyright (C) 1999-2003 by Texas Instruments, Inc.  All rights reserved.  */
/*   Copyright (C) 2001-2003 Telogy Networks.	    						   */
/*                                                                             */
/*-----------------------------------------------------------------------------*/

#ifndef	_HARDWARE_H_ADAM2_
#define	_HARDWARE_H_ADAM2_

#if !defined(FLASH_UPDATE_DRIVER)
#define CONFIG_PAGE_SIZE_4KB        /*--- for mipsregs.h ---*/
#endif

#include "hardware.h"

#define EMIF_SDRAM_BASE     0x80000000

#define KSEG_MSK     	    0xe0000000
#define KSEG0BASE           0x80000000
#define KSEG1BASE           0xa0000000

#ifdef __ASSEMBLY__
#define KSEG1(addr)     (((addr) & ~KSEG_MSK) | KSEG1BASE)
#define KSEG0(addr)     (((addr) & ~KSEG_MSK) | KSEG0BASE)
#define KUSEG(addr)     ( (addr) & ~KSEG_MSK)
#else
#define KSEG1(addr)     (((UINT32)(addr) & ~KSEG_MSK) | KSEG1BASE)
#define KSEG0(addr)     (((UINT32)(addr) & ~KSEG_MSK) | KSEG0BASE)
#define KUSEG(addr)   	((UINT32)(addr) & ~KSEG_MSK)
#endif

#define UNCACHED(addr)	KSEG1(addr)
#define CACHED(addr)	KSEG0(addr)
#define PHYS(addr)		KUSEG(addr)

#define CACHE_LINE_SIZE     32
#define DATA_CACHE_SIZE     (1024*16)

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#define MHZ(x)                    ((x) * 1000 * 1000)

#define FIRMWARE_CPU_CLOCK          MHZ(150)
#define FIRMWARE_SYSTEM_CLOCK       MHZ(125)
#define SYSTEM_CLOCK                (FIRMWARE_SYSTEM_CLOCK/2)



#if 0
#define AMC_BASE                    0x19148000              /*--- AsyncMemoryController ---*/
#define UARTA_BASE                  0x1E100400
#define GPIO0_BASE                  0x1E100B00
#define UARTB_BASE                  0x1E100C00
#endif

#define AR9_CLOCK_BASE_ADDR         (KSEG1(0x1F103000))
#define AR9_RESET_BASE_ADDR         (KSEG1(0x1F203000))
#define RESET_BASE 		            AR9_RESET_BASE_ADDR
#define     RESET_STATUS_OFF                0x04

#if 0
#define AR9_DDR_BASE_ADDR           0x1F801000
#define DDRCTRL_BASE                AR9_DDR_BASE_ADDR
#endif

#define RCU_BASE                    (KSEG1(0x1F203000))
#define RCU_RST_REQ_OFF                 0x10
#define RCU_STAT_OFF                    0x14


#define AMC_BASE                    (KSEG1(0x19148000))            /*--- AsyncMemoryController ---*/
#define AR9_UARTA_BASE              (KSEG1(0x1E100400))
#define AR9_GPIO_BASE               (KSEG1(0x1E100B00))
#define AR9_UARTB_BASE              (KSEG1(0x1E100C00))
#define ASC_FSTAT_OFF                   0x48

#define AR9_SPI_BASE                (KSEG1(0x1E100800))

#define AR9_PMU_BASE                (KSEG1(0x1F102000))
#define PMU_PWDCR_OFF   0x1C
#define PMU_SR_OFF      0x20

#define PMU_DDR_DPD     (1<<29) 
#define PMU_SWITCH      (1<<28)
#define PMU_USB1        (1<<27)
#define PMU_USB1_P      (1<<26)
#define PMU_TDM         (1<<25)
#define PMU_DDR_MEM     (1<<25)
#define PMU_PPE_DP      (1<<23)
#define PMU_EMA         (1<<22)
#define PMU_PPE_TC      (1<<21)
#define PMU_DEU         (1<<20)
#define PMU_UART1       (1<<17)
#define PMU_SDIO        (1<<16)
#define PMU_AHB         (1<<15)
#define PMU_FPI0        (1<<14)
#define PMU_GPTC        (1<<12)
#define PMU_LEDC        (1<<11)
#define PMU_EBU         (1<<10)
#define PMU_DSL         (1<<9)
#define PMU_SPI         (1<<8)
#define PMU_UART0       (1<<7)
#define PMU_USB0        (1<<6)
#define PMU_DMA         (1<<5)
#define PMU_PCI         (1<<4)
#define PMU_FPI1        (1<<1)
#define PMU_USB0_P      (1<<0)


#define AR9_CGU_BASE                (KSEG1(0x1F103000))

    /*--- PLL0 ---*/
#define      CFG_CPU_111M_RAM_111M  0x85
#define      CFG_CPU_333M_RAM_111M  0x81
#define      CFG_CPU_166M_RAM_166M  0x84
#define      CFG_CPU_333M_RAM_166M  0x80
#define      CFG_CPU_500M_RAM_166M  0x89
#define      CFG_CPU_500M_RAM_250M  0x88
    /*--- PLL1 ---*/
#define      CFG_CPU_442M_RAM_147M  0x91
#define      CFG_CPU_393M_RAM_196M  0x90
 
#define AR9_DMA_BASE                (KSEG1(0x1E104100))

#define AR9_EBU_BASE                (KSEG1(0x1E105300))   

#define AR9_SWITCH_BASE             (KSEG1(0x1E108000))

#define AR9_RCU_BASE                (KSEG1(0x1F203000))
#define     RESET_STATUS_OFF                0x04
#define     RCU_RST_REQ_OFF                 0x10
#define     RCU_STS_OFF                     0x14


#define AR9_DDR_BASE                (KSEG1(0x1F801000))
#define DDRCTRL_BASE                AR9_DDR_BASE

#define AR9_MPS_BASE                (KSEG1(0x1F107000))
#define     MAN_ID_OFF                   0x340
#define     CPU_ID_OFF                   0x344

#define     ID_ARX_MASK             0xFFFFFF
#define     ID_ARX_188              0x16C083
#define     ID_ARX_168              0x16D083
#define     ID_ARX_182              0x16F083

/*------------------------------------------------------------------------------------------*\
 * DDR-Tuning
\*------------------------------------------------------------------------------------------*/
#define RESULT_REG_DC15             0xbe1a7f10
#define RESULT_REG_DC21             0xbe1a7f14
#define RESULT_REG_DC22             0xbe1a7f18
#define RESULT_REG_DC24             0xbe1a7f1c
#define TUNING_STATUS               0xbe1a7f20

#endif /* _HARDWARE_H_ADAM2_ */


