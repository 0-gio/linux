/*-----------------------------------------------------------------------------*/
/*                                                                             */
/*   Copyright (C) 1999-2003 by Texas Instruments, Inc.  All rights reserved.  */
/*   Copyright (C) 2001-2003 Telogy Networks.	    						   */
/*                                                                             */
/*-----------------------------------------------------------------------------*/

#ifndef	_HARDWARE_H_ADAM2_
#define	_HARDWARE_H_ADAM2_

#if !defined(__KERNEL__)
#define CONFIG_PAGE_SIZE_4KB        /*--- for mipsregs.h ---*/
#endif

#define EMIF_SDRAM_BASE     0x80000000

#define KSEG_MSK     	    0xe0000000
#define KSEG0BASE           0x80000000
#define KSEG1BASE           0xa0000000

#ifdef __ASSEMBLY__
#define KSEG1(addr)     (((addr) & ~KSEG_MSK) | KSEG1BASE)
#define KSEG0(addr)     (((addr) & ~KSEG_MSK) | KSEG0BASE)
#define KUSEG(addr)     ( (addr) & ~KSEG_MSK)
#else /*--- #ifdef __ASSEMBLY__ ---*/
#define KSEG1(addr)     (((UINT32)(addr) & ~KSEG_MSK) | KSEG1BASE)
#define KSEG0(addr)     (((UINT32)(addr) & ~KSEG_MSK) | KSEG0BASE)
#define KUSEG(addr)   	( (UINT32)(addr) & ~KSEG_MSK)
#endif /*--- #else ---*/ /*--- #ifdef __ASSEMBLY__ ---*/

#define UNCACHED(addr)	KSEG1(addr)
#define CACHED(addr)	KSEG0(addr)
#define PHYS(addr)		KUSEG(addr)

#define MIPS_MAX_CACHE_SIZE	    65536 /*--- 64K is the maximum size of instruction and data caches on MIPS 24K. ---*/
#define CFG_CACHE_LINE_SIZE     32
#define CFG_CACHELINE_SIZE      CFG_CACHE_LINE_SIZE
#define CFG_DCACHE_SIZE		    (32 * 1024)
#define CFG_ICACHE_SIZE		    (64 * 1024)

#include "ar7240_soc.h"

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#define MHZ(x)                    ((x) * 1000 * 1000)

/*--- #define FIRMWARE_CPU_CLOCK          MHZ(150) ---*/
/*--- #define FIRMWARE_SYSTEM_CLOCK       MHZ(125) ---*/
/*--- #define SYSTEM_CLOCK                (FIRMWARE_SYSTEM_CLOCK/2) ---*/

#define AR7242_DDR_BASE             (KSEG1(0x18000000))
#define     DDR_CONFIG_OFF                  0x00
#define     DDR_CONFIG2_OFF                 0x04
#define     DDR_MODE_OFF                    0x08
#define     DDR_EXT_MODE_OFF                0x0c
#define     DDR_CONTROL_OFF                 0x10
#define     DDR_REFRESH_OFF                 0x14
#define     DDR_RD_DATA_THIS_CYCLE_OFF      0x18
#define     DDR_TAP_CONTROL0_OFF            0x1c
#define     DDR_TAP_CONTROL1_OFF            0x20
#define     DDR_DDR2_CONF_OFF               0x8c

#define AR7242_GPIO_BASE            (KSEG1(0x18040000))
#define     GPIO_OE_OFF                     0x00
#define     GPIO_IN_OFF                     0x04
#define     GPIO_OUT_OFF                    0x08
#define     GPIO_SET_OFF                    0x0c
#define     GPIO_CLEAR_OFF                  0x10

#define AR7242_PLL_BASE             (KSEG1(0x18050000))
#define     PLL_CONFIG_OFF                  0
#define     CPU_CLK_CTL_OFF                 8

#define AR7242_CLOCK_BASE           (KSEG1(0x18050000))
#define AR7242_RESET_BASE           (KSEG1(0x18060000))
#define     RESET_REQ_OFF                   0x1c

#define AR7240_RESET_FULL_CHIP              (1 << 24)
#define AR7240_RESET_DDR                    (1 << 16)

#define AR7242_MAC0_BASE            (KSEG1(0x19000000))
#define AR7242_MAC1_BASE            (KSEG1(0x1A000000))

#define AR7242_SPI_BASE             (KSEG1(0x1F000000))


#endif /* _HARDWARE_H_ADAM2_ */


