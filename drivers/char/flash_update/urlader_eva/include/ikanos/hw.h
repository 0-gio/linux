/*-----------------------------------------------------------------------------*/
/*                                                                             */
/*   Copyright (C) 1999-2003 by Texas Instruments, Inc.  All rights reserved.  */
/*   Copyright (C) 2001-2003 Telogy Networks.	    						   */
/*                                                                             */
/*-----------------------------------------------------------------------------*/

#ifndef	_HARDWARE_H_ADAM2_
#define	_HARDWARE_H_ADAM2_


/*--- #define EMIF_SDRAM_BASE     0xB9250000 ---*//*--- internal RAM ---*/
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

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#define MHZ(x)                    ((x) * 1000 * 1000)

#ifdef __ASSEMBLY__

#define AMC_BASE                    0x19148000              /*--- AsyncMemoryController ---*/
#define DDRCTRL_BASE                0x19250000
#define RESET_BASE 		            0x19000000
#define RESET_STATUS_OFF            0x04
#define UARTA_BASE                  0x19020000
#define GPIO0_BASE                  0x19040000
#define UARTB_BASE                  0x190A0000
#define GPIO1_BASE                  0x190B0000

#else   /*--- #ifdef __ASSEMBLY__ ---*/

#define RESET_BASE 		        (KSEG1(0x19000000))

#define UARTA_BASE              (KSEG1(0x19020000))         /*--- GPIO 0-16 ---*/
#define GPIO0_BASE              (KSEG1(0x19040000))
#define UARTB_BASE              (KSEG1(0x190A0000))
#define GPIO1_BASE              (KSEG1(0x190B0000))         /*--- GPIO 16-32 ---*/

/* UART registers -- sio.c */
#include "hw_uart.h"

#endif   /*--- #else #ifdef ___ASSEMBLY__ ---*/




#endif /* _HARDWARE_H_ADAM2_ */


