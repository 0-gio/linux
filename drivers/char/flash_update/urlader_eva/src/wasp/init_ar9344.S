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


#include "hw.h"
#include "ar9344_soc.h"
#include <asm/regdef.h>
#include <asm/mipsregs.h>
#include <asm/cacheops.h>
#include <asm/yamon.h>

#include "sysdefs.h"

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
	/*
	 * Clearing CP0 registers - This is generally required for the MIPS-24k
     * core used by Atheros.
	 */
	mtc0	zero, $0
	mtc0	zero, $1
	mtc0	zero, $2
	mtc0	zero, $3
	mtc0	zero, $4
	mtc0	zero, $5
	mtc0	zero, $6
	mtc0	zero, $7
	mtc0	zero, $8
	mtc0	zero, $9
	mtc0	zero, $10
	mtc0	zero, $11
	li	t0, 0x10000004
	mtc0	t0, $12 
	mtc0	zero, $13 
	mtc0	zero, $14
	mtc0	zero, $15
	mtc0	zero, $16
	mtc0	zero, $17
	mtc0	zero, $18
	mtc0	zero, $19
	mtc0	zero, $20
	mtc0	zero, $21
	mtc0	zero, $22
	mtc0	zero, $23
	mtc0	zero, $24
	mtc0	zero, $25
	mtc0	zero, $26
	mtc0	zero, $27
	mtc0	zero, $28
	
    /* Clear watch registers. */
	mtc0	zero, CP0_WATCHLO
	mtc0	zero, CP0_WATCHHI
	
    la      k0, (1<<28)|(1<<2)|(1<<24)          /*--- Bit24 enable DSP-Instructions ---*/
	mtc0	k0, CP0_STATUS

	mtc0	zero, CP0_CAUSE     /* CAUSE register */
    mtc0    zero, CP0_CONTEXT
	mtc0	zero, CP0_COUNT     /* Init Timer */
	mtc0	zero, CP0_COMPARE

    la      k0, ((2<<28)|(2<<25)|(2<<0))    /*--- alles UNCACHED ---*/
	mtc0	k0, CP0_CONFIG

        li      a1, 0x6000                  /*--- Erfahrung vom Ikanos ---*/
wait:
        bne     a1, zero, wait
        addi    a1, -1

        bal     sys_init_icache
        nop

        bal     sys_init_dcache
        nop

	    /* Enabling Write thru cache Mode */
        la      t0, ((2<<28)|(2<<25))
	    /*--- ori     t0, t0, CONF_CM_CACHABLE_NONCOHERENT ---*/
	    mtc0	t0, CP0_CONFIG	
        nop
	    nop
	    nop
	    nop

        /*--- jump to cached code ---*/
	    la	    t0, 1f              /*--- load label 1 forward ---*/
        KSEG0A (t0) 
        j	    t0 
        nop
        nop
        nop
        nop
        nop
1:
#if defined(NDEBUG) 
	    bal     lowlevel_init               /* Initialize any external memory.  */
	    nop
#endif

#if defined(NDEBUG)
        bal	    copy_to_ram
	    nop
#endif

stack_init:
        la      sp, _freemem
        la      t0, SYS_STACK_SIZE
        addu    sp, t0
        la      gp, _gp

IDATAD:
        la      t0, sbss            /*--- clear bss & co ---*/
        la      t1, ebss
IBSSL:  beq     t0, t1, IBSSD
        addu    t0, t0, 4
        b       IBSSL
        sw      zero, -4(t0)
IBSSD:

    	la	t9, init_environment         
    	j	t9
    	nop

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
    .globl addr_tab_urlader_config
addr_tab_urlader_config:
    .word   1                           /*--- versionsnummer ---*/
    .word   default_urlader_config
    .word   END_FLASHFILE
    .word   RAM_START

    /*--- ab Version 114 steht am Ende des Configbereiches die Addresse der Defaultconfig ---*/
    /*--- die URLADER_CONFIG_SIZE ist nur noch 1020 Bytes ---*/
    .globl  prefill
    .org    0x0580
prefill:
    .rept   URLADER_CONFIG_SIZE /*--- Platz für den Pointer auf Defaultconfig ---*/
    .byte   0xff                /*--- URLADER_CONFIG_SIZE - Bytes für die Konfiguration reservieren ---*/
    .endr

    /*--- um an die default_urlader_config zu kommen brauchen wir verschiedene Adressen ---*/
    .word   addr_tab_urlader_config

    .org    0x0980
prefill_2:
    .rept   URLADER_CONFIG_II_SIZE
    .byte   0xff
    .endr

/*------------------------------------------------------------------------------------------*\
    wir kopieren den restlichen Code in den Ram und führen ihn dort aus
\*------------------------------------------------------------------------------------------*/
copy_to_ram:
        la      t0, RAM_START               /*--- dahin sollen die Daten kommt aus dem Linker-Script ---*/
        la      t1, END_FLASHFILE           /*--- von hier ab sollen die Daten kopiert werden ---*/
        la      t2, DATA_SIZE               /*--- DATA_SIZE kommt aus dem Linker-Script ---*/
        addu    t2, t2, t1                  /*--- bis hier sollen die Daten kopiert werden ---*/

copy_to_ram_lp:
        lw      v0, 0(t1)
        sw      v0, 0(t0)
        add     t0, 4
        bne     t1, t2, copy_to_ram_lp
        add     t1, 4
    
	    li	    a0, CFG_DCACHE_SIZE
        li	    a1, CFG_CACHE_LINE_SIZE
        li	    a2, KSEG0BASE       /*--- Get an address that will correspond to the first cache line ---*/
        addu	a3, a2, a0          /*--- Calc an address that will correspond to the last cache line ---*/
        subu    a3, a1

	# Loop through all lines, writeback and invalidating each of them
1:	
        synci   0(a2)
        bne	    a2, a3, 1b
        addu	a2, a1

        jr      ra
        nop

/*------------------------------------------------------------------------------------------*\
 * icache init
 * a0 = icache_size
 * a1 = icache_linesize
\*------------------------------------------------------------------------------------------*/
sys_init_icache:

    li      a0, CFG_ICACHE_SIZE
    li      a1, CFG_CACHELINE_SIZE

	MTC0_SEL_OPCODE( R_zero, R_C0_TagLo, R_C0_SelTagLo0 )           /*--- ITagLo ---*/
	MTC0_SEL_OPCODE( R_zero, R_C0_TagLo, R_C0_SelTagLo1 )           /*--- IDataLo ---*/
	MTC0_SEL_OPCODE( R_zero, R_C0_TagHi, R_C0_SelTagHi1 )           /*--- IDataHi ---*/

	/* Calc an address that will correspond to the first cache line */
	li	    a2, KSEG0BASE

	/* Calc an address that will correspond to the last cache line  */
	addu	a3, a2, a0
	subu    a3, a1

	/* Loop through all lines, invalidating each of them */
1:
	cache	ICACHE_INDEX_STORE_TAG, 0(a2)	/* clear tag */
	bne	    a2, a3, 1b
	addu	a2, a1

	jr	ra
	nop

/*------------------------------------------------------------------------------------------*\
 * dcache init - invalidating all dcache lines
 * a0 = dcache_size
 * a1 = dcache_linesize
\*------------------------------------------------------------------------------------------*/
sys_init_dcache:

    li      a0, CFG_DCACHE_SIZE
    li      a1, CFG_CACHELINE_SIZE

	MTC0_SEL_OPCODE( R_zero, R_C0_TagLo, R_C0_SelTagLo2 )           /*--- DTagLo ---*/
	MTC0_SEL_OPCODE( R_zero, R_C0_TagLo, R_C0_SelTagLo3 )           /*--- DDataLo ---*/

    /*------------------------------------------------------------------------------------------*\
     * invalidating all dcache lines
    \*------------------------------------------------------------------------------------------*/
	/* Calc an address that will correspond to the first cache line */
	li	    a2, KSEG0BASE

	/* Calc an address that will correspond to the last cache line  */
	addu	a3, a2, a0
	subu    a3, a1

	/* Loop through all lines, invalidating each of them */
1:
	cache	DCACHE_INDEX_STORE_TAG, 0(a2)	/* clear tag */
	bne		a2, a3, 1b
	addu	a2, a1

	jr	    ra
    nop

