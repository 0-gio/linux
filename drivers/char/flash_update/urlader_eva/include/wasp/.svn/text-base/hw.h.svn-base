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

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#define MHZ(x)                    ((x) * 1000 * 1000)


#endif /* _HARDWARE_H_ADAM2_ */


