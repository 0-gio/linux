
/* XXX  = MODIFIED */

/*
 *  Startup Code for MIPS32 CPU-core
 *
 *  Copyright (c) 2003	Wolfgang Denk <wd@denx.de>
 *
 * See file CREDITS for list of people who contributed to this
 * project.
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License as
 * published by the Free Software Foundation; either version 2 of
 * the License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston,
 * MA 02111-1307 USA
 */


#include <fusivmips.h>
#include <asm/regdef.h>
#include <asm/mipsregs.h>
#include <asm/cacheops.h>
#include "mips.h"
/*#include "gdb_stub.h"*/
#include "hw.h"
#include "urlader_config.h"

/*--- feststehende Register ---*/
#define REBOOT  t8
#define RA      t9	

/* Address of register which contains deviceId information */
#if FUSIV_SYSDDR_32MB
#define	XTN_MEM_BASE		      0x0180007f
#elif FUSIV_SYSDDR_64MB
#define	XTN_MEM_BASE		      0x0380007f
#elif FUSIV_SYSDDR_128MB
#define	XTN_MEM_BASE		      0x0700007f
#endif
#define PSB_CTL                   0xb90000EC


#define VX180_DEVID_ADDR  0xb900003C
#define VX180_DEVID        0x6850
	/* 16KB is the maximum size of instruction and data caches on MIPS 4K. */
#define MIPS_MAX_CACHE_SIZE	0x8000
#define CACHE_OP( code, type )          ( ((code) << 2) | (type) )

#define ICACHE_INDEX_INVALIDATE         CACHE_OP(0x0, 0)
#define DCACHE_ADDR_HIT_WRITEBACK_INVALIDATE    CACHE_OP(0x5, 1)
#define ICACHE_ADDR_HIT_INVALIDATE      CACHE_OP(0x4, 0)
#define DCACHE_ADDR_HIT_INVALIDATE      CACHE_OP(0x4, 1)
#define DCACHE_INDEX_WRITEBACK_INVALIDATE   CACHE_OP(0x0, 1)

#define RVECENT(f,n) \
   b f; nop
#define XVECENT(f,bev) \
   b f     ;           \
   li k0,bev

	.set noreorder
	.globl _start
	.text
_start:
	RVECENT(reset,0)	/* U-boot entry point */
	RVECENT(reset,1)	/* software reboot */

	.align 4
reset:

    /*------------------------------------------------------------------------*/
    /*  The following MIPS initialization code must not be modified! It       */
    /*  conforms to the recommended procedure for bringing the MIPS           */
    /*  core to a known state following a cold-reset.                         */
    /*------------------------------------------------------------------------*/
	    mtc0	zero, C0_WATCHLO	   /*--- First thing: clear watch regs ---*/
	    mtc0	zero, C0_WATCHHI

	/*-------------------------------------------------------------------*/
	/*  Next step is to initialize the CP0 Status register:              */
	/*    - Disable software & hardware interrupts (IE-0)                */
	/*                                                                   */
	/*  Important note:                                                  */
	/*    Do not modify the ERL or EXL bits in this register! When       */
	/*    ERL-1 or EXL-1, they block various other exceptions from       */
	/*    occurring. This gives us a chance to clear these potential     */
	/*    events prior to setting these bits to 0.                       */
	/*-------------------------------------------------------------------*/
    li      k0, (1<<28)|(1<<2)
    mtc0    k0, C0_STATUS
 
    /*--- set new Exception-Base ---*/
    li      k0, 0xbf000000
    mtc0    k0, CP0_PRID, 1   

    mtc0    zero, CP0_CONTEXT

	/*--- CAUSE register ---*/
    mtc0	zero, CP0_CAUSE

	/* Init Timer */
	mtc0	zero, CP0_COUNT
	mtc0	zero, CP0_COMPARE

    bal init_mmu
	nop

	/* CONFIG0 register */
    la      t0, ((2<<28)|(2<<25)|(2<<0))
	mtc0	t0, CP0_CONFIG

#ifdef CONFIG_INCA_IP
	/* Disable INCA-IP Watchdog.  */
	bal	disable_incaip_wdt
	nop
#endif

    /*--------------------------------------------------------------------------------------*\
     * 	Initialize soc basic setting. 
    \*--------------------------------------------------------------------------------------*/
	bal	basicInit
	nop

	/* Initialize any external memory.  */
    bal platform_init
	nop

    li      a1, 0x4000
wait:
    bne     a1, zero, wait
    addi    a1, -1

	/* Initialize caches...  */
	bal	mips_cache_reset
	nop

	/* Enabling Write thru cache Mode */
    la      t0, ((2<<28)|(2<<25))
	mtc0	t0, CP0_CONFIG

    la      t0, copy_to_ram
    KSEG0A (t0) 
    j       t0
    nop

    /*--------------------------------------------------------------------------------------*\
     * copy segments to RAM
    \*--------------------------------------------------------------------------------------*/
copy_to_ram:
        la      t0, RAM_START 
        la      t1, END_FLASHFILE 
        la      t2, DATA_SIZE 
        addi    t2, t2, URLADER_CONFIG_SIZE /*--- wir wollen die Urladerconfig mit in den RAM kopieren ---*/
        addu    t2, t2, t1                  /*--- bis hier sollen die Daten kopiert werden ---*/

copy_to_ram_lp:
        lw      v0, 0(t1)
        sw      v0, 0(t0)
        add     t0, 4
        bne     t1, t2, copy_to_ram_lp
        add     t1, 4

    /*--------------------------------------------------------------------------------------*\
     * BSS Loeschen
    \*--------------------------------------------------------------------------------------*/
CLEAR_BSS:
        la      t0, sbss            /*--- clear bss & co ---*/
        la      t1, ebss
CLEAR_BSSL:  
        beq     t0, t1, IBSSD
        addu    t0, t0, 1
        b       CLEAR_BSSL
        sb      zero, -1(t0)

IBSSD:

 	    li	    a0, 1024*32
        li	    a1, 16
        li	    a2, KSEG0BASE       /*--- Get an address that will correspond to the first cache line ---*/
        addu	a3, a2, a0          /*--- Calc an address that will correspond to the last cache line ---*/
        subu    a3, a1

	# Loop through all lines, writeback and invalidating each of them
1:	
        cache	DCACHE_INDEX_WRITEBACK_INVALIDATE, 0(a2)     
	    cache	ICACHE_INDEX_INVALIDATE, 0(a2)     
        bne	    a2, a3, 1b
        addu	a2, a1

        la	    sp, _freemem        /*--- Setup sp (at top of memory) ---*/
        li	    t0, SYS_STACK_SIZE
        addu    sp, t0
        la	    gp, _gp             /*--- Setup gp ---*/

        la	    v0, init_environment
        jal	    v0                  
	    nop

/*------------------------------------------------------------------------------------------*\
    platform_init is used to initialize the device base memory and memory controller

    Returns v0=0 for OK, and v1 as amount of SDRAM found
\*------------------------------------------------------------------------------------------*/
LEAF( platform_init )                           
	.set	noreorder
        move    RA, ra          /*--- sichern der Rücksprungadresse ---*/

        la  t0, KSEG1(GPIO0_BASE)
        li  t1, (1<<15)
        sh  t1, 0(t0)               /*--- set GPIO15  output ---*/
        sh  t1, 4(t0)               /*--- clear GPIO15 - Reset Switch ---*/

        la t0, 0xb9000000
#if CONFIG_DDR_200MHZ           /*--- Following code is added for DDR PLL setting to 200 MHz ---*/
        li t2, 0x00003000
        sw t2, 0xac(t0)
#endif

        li t2, 0x0
        sw t2, 0x14(t0)

        li t2, 0xff
        sw t2, 0x18(t0)
#if defined(CONFIG_VOX180)      /*--- Following are for BME ---*/
        la t1, XTN_MEM_BASE
        sw t1, 0xec(t0)
        nop
        nop
#endif

#if FUSIV_PCI_CLK_66MHZ     /*--- Following code is added for PCI register setting before system reset ---*/
        li t2, 0x00081c00
        sw t2, 0xb0(t0)
        nop
#else
        li t2, 0x00080c00
        sw t2, 0xb0(t0)
#endif

#if defined(CONFIG_UART2)
        lw t2, 0xb0(t0)         /*--- load actual config ---*/
        li t3, (1<<5)           /*--- enable UART2 ---*/
        or t2, t2, t3
        sw t2, 0xb0(t0)
#endif

        li t2, 0x00001c00       /*--- Following code is added for DSP PLL setting to 115 MHz ---*/
        sw t2, 0xbc(t0)

        li t2, 0x00000020       /*--- set USB PLL ---*/
        sw t2, 0xc8(t0)
    
        li t2, 0x00010000
        sw t2, 0xb8(t0)

        li t2, 0x13             /*--- DLL disable ---*/
        sw t2, 0xe0(t0)

    /* Enable the second Chip Select CS1 for FLASH Access */
    la t0, 0xb9148000
    li t2, 0x000000F6
    sw t2, 0(t0)

/*------------------------------------------------------------------------------------------*\
    initialisieren des EMIF- Controllers mit den Werten aus prefill bzw default_urlader_config
\*------------------------------------------------------------------------------------------*/
        la      t3, KSEG1(AMC_BASE)                 /*--- EMIF base address ---*/
        la      t2, END_FLASHFILE                   /*--- die Config ist am Ende des Flashs ---*/
        addi    t2, DATA_SIZE
        lw      v0, CONFIG_ASYNC_BANK0(t2)
        sw      v0, 4(t3)                           /*--- beim AR7 ist das der Flash (CS0) ---*/
        lw      a0, CONFIG_ASYNC_BANK1(t2)
        sw      v0, 8(t3)

        la      t3, KSEG1(DDRCTRL_BASE)             /*--- EMIF base address ---*/
        lw      v0, CONFIG_ASYNC_WAIT_OFF(t2)
        sw      v0, 0x0(t3)
        lw      v0, CONFIG_SDRAM_BANK_OFF(t2)
        sw      v0, 0x4(t3)
        lw      v0, CONFIG_SDRAM_TIMING_OFF(t2)
        sw      v0, 0xC(t3)
        lw      v0, CONFIG_SDRAM_REFRESH_OFF(t2)
        sw      v0, 0x8(t3)

        jr      RA
        move    v0, zero

END ( platform_init )

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
LEAF (init_mmu)
        move    t0, zero
1:
        mtc0    zero, CP0_ENTRYLO0
        mtc0    zero, CP0_ENTRYLO1
        mtc0    zero, C0_ENTRYHI
        mtc0    t0, CP0_INDEX
        add     t0, t0, 1
        bne     t0, 16, 1b
        nop
        jr      ra
END (init_mmu)


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
	.ent    mips_cache_reset
mips_cache_reset:
	/*  Initialise I cache (not done by testbench if CLEARCACHE == 0).
         *  Determine cache size using CONFIG1 register.
         */
        /* Determine size of I$ */

        /*
         *  In case assembler does not recognize mf with select mfc0 t2, 16, 1 */

        mfc0 t2, $16, 1

        /* Isolate I$ Line Size */
        sll     t3, t2, 10
        srl     t3, 29

        /* Skip ahead if No I$ */
        beq     t3, zero, nocache
        nop

        li      t6, 2
        sllv    t3, t6, t3      /* Now have true I$ line size in bytes */

        sll     t4, t2, 7
        srl     t4, 29
        li      t6, 64
        sllv    t4, t6, t4      /* I$ Sets per way */

        sll     t5, t2, 13
        srl     t5, 29          /* I$ Assoc (-1) */
        add     t5, 1
        mul     t4, t4, t5      /* Total number of sets */

        lui     t6, 0x8000      /* Get a KSeg0 address for cacheops */

        /* Clear TagLo/TagHi registers */
        mtc0    zero, $28, 0 # TagLo0
        mtc0    zero, $28, 2 # TagLo1
        mtc0    zero, $29 #TagHi

        move    t7, t4

        /*  Index Store Tag Cache Op
         *  Will invalidate the tag entry, clear the lock bit,
         *  and clear the LRF bit
         */
1:      cache   0x8, 0(t6)
        add     t7, -1          /* Decrement set counter */
        bne     t7, zero, 1b
        add     t6, t3  /* Get next line address */

        nop

        /*  Now invalidate the D$ */
        /*
         *  In case assembler does not recognize mf with select mfc0 t2, 16, 1 */

        mfc0 t2, $16, 1

        /* Isolate D$ Line Size */
        sll     t3, t2, 19
        srl     t3, 29

        /* Skip ahead if No D$ */
        beq     t3, zero, nocache
        nop

        li      t6, 2
        sllv    t3, t6, t3      /* Now have true D$ line size in bytes */

        sll     t4, t2, 16
        srl     t4, 29
        li      t6, 64
        sllv    t4, t6, t4      /* D$ Sets per way */

        sll     t5, t2, 22
        srl     t5, 29          /* D$ Assoc (-1) */
        add     t5, 1
	    mul     t4, t4, t5      /* Get total number of sets */

        lui     t6, 0x8000      /* Get a KSeg0 address for cacheops */

        /* Clear TagLo/TagHi registers */
        mtc0    zero, $28, 0 # TagLo0
        mtc0    zero, $28, 2 # TagLo1
        mtc0    zero, $29 #TagHi

        move    t7, t4

        /*  Index Store Tag Cache Op
         *  Will invalidate the tag entry, clear the lock bit,
         *  and clear the LRF bit
         */
1:      cache   0x9, 0(t6)
        add     t7, -1          /* Decrement set counter */

        bne     t7, zero, 1b
        add     t6, t3  /* Get next line address */

nocache:
        jr ra
	    nop
	.end  mips_cache_reset

/*
 * cacheop macro to automate cache operations
 * first some helpers...
 */
#define _mincache(size, maxsize) \
   bltu  size,maxsize,9f ; \
   move  size,maxsize ;    \
9:

#define _align(minaddr, maxaddr, linesize) \
   .set noat ; \
   subu  AT,linesize,1 ;   \
   not   AT ;        \
   and   minaddr,AT ;      \
   addu  maxaddr,-1 ;      \
   and   maxaddr,AT ;      \
   .set at

/* general operations */
#define doop1(op1) \
   cache op1,0(a0)
#define doop2(op1, op2) \
   cache op1,0(a0) ;    \
   nop ;          \
   cache op2,0(a0)

/* specials for cache initialisation */
#define doop1lw(op1) \
   lw zero,0(a0)
#define doop1lw1(op1) \
   cache op1,0(a0) ;    \
   lw zero,0(a0) ;      \
   cache op1,0(a0)
#define doop121(op1,op2) \
   cache op1,0(a0) ;    \
   nop;           \
   cache op2,0(a0) ;    \
   nop;           \
   cache op1,0(a0)

#define _oploopn(minaddr, maxaddr, linesize, tag, ops) \
   .set  noreorder ;    \
10:   doop##tag##ops ;  \
   bne     minaddr,maxaddr,10b ; \
   add      minaddr,linesize ;   \
   .set  reorder

/* finally the cache operation macros */
#define vcacheopn(kva, n, cacheSize, cacheLineSize, tag, ops) \
   blez  n,11f ;        \
   addu  n,kva ;        \
   _align(kva, n, cacheLineSize) ; \
   _oploopn(kva, n, cacheLineSize, tag, ops) ; \
11:

#define icacheopn(kva, n, cacheSize, cacheLineSize, tag, ops) \
   _mincache(n, cacheSize);   \
   blez  n,11f ;        \
   addu  n,kva ;        \
   _align(kva, n, cacheLineSize) ; \
   _oploopn(kva, n, cacheLineSize, tag, ops) ; \
11:

#define vcacheop(kva, n, cacheSize, cacheLineSize, op) \
   vcacheopn(kva, n, cacheSize, cacheLineSize, 1, (op))

#define icacheop(kva, n, cacheSize, cacheLineSize, op) \
   icacheopn(kva, n, cacheSize, cacheLineSize, 1, (op))
/*******************************************************************************
*
* dcache_status - get cache status
*
* RETURNS: 0 - cache disabled; 1 - cache enabled
*
*/
	.global	dcache_status
	.ent	dcache_status
dcache_status:

	mfc0	v0, CP0_CONFIG
	andi	v0, v0, 1
	j	ra

	.end  dcache_status

/*******************************************************************************
*
* dcache_disable - disable cache
*
* RETURNS: N/A
*
*/
	.global	dcache_disable
	.ent	dcache_disable
dcache_disable:

	mfc0	t0, CP0_CONFIG
	li	t1, -8
	and	t0, t0, t1
	ori	t0, t0, CONF_CM_UNCACHED
	mtc0    t0, CP0_CONFIG
	j	ra

	.end  dcache_disable


	.ent    basicInit
basicInit:

pllreset:
	la	    v0, 0xb9268000
	li	    v1, 0x10C20
	sw	    v1,0(v0)

	j	    ra
	nop
	.end	basicInit



