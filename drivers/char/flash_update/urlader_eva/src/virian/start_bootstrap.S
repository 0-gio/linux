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
#include <asm/regdef.h>
#include <asm/mipsregs.h>
#include <asm/cacheops.h>
#include <asm/yamon.h>

#include "sysdefs.h"
#include "mips.h"

#define AR7100_SPI_CLOCK  0xbf000004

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
#if 0
	RVECENT(romReserved,2)
	RVECENT(romReserved,3)
	RVECENT(romReserved,4)
	RVECENT(romReserved,5)
	RVECENT(romReserved,6)
	RVECENT(romReserved,7)
	RVECENT(romReserved,8)
	RVECENT(romReserved,9)
	RVECENT(romReserved,10)
	RVECENT(romReserved,11)
	RVECENT(romReserved,12)
	RVECENT(romReserved,13)
	RVECENT(romReserved,14)
	RVECENT(romReserved,15)
	RVECENT(romReserved,16)
	RVECENT(romReserved,17)
	RVECENT(romReserved,18)
	RVECENT(romReserved,19)
	RVECENT(romReserved,20)
	RVECENT(romReserved,21)
	RVECENT(romReserved,22)
	RVECENT(romReserved,23)
	RVECENT(romReserved,24)
	RVECENT(romReserved,25)
	RVECENT(romReserved,26)
	RVECENT(romReserved,27)
	RVECENT(romReserved,28)
	RVECENT(romReserved,29)
	RVECENT(romReserved,30)
	RVECENT(romReserved,31)
	RVECENT(romReserved,32)
	RVECENT(romReserved,33)
	RVECENT(romReserved,34)
	RVECENT(romReserved,35)
	RVECENT(romReserved,36)
	RVECENT(romReserved,37)
	RVECENT(romReserved,38)
	RVECENT(romReserved,39)
	RVECENT(romReserved,40)
	RVECENT(romReserved,41)
	RVECENT(romReserved,42)
	RVECENT(romReserved,43)
	RVECENT(romReserved,44)
	RVECENT(romReserved,45)
	RVECENT(romReserved,46)
	RVECENT(romReserved,47)
	RVECENT(romReserved,48)
	RVECENT(romReserved,49)
	RVECENT(romReserved,50)
	RVECENT(romReserved,51)
	RVECENT(romReserved,52)
	RVECENT(romReserved,53)
	RVECENT(romReserved,54)
	RVECENT(romReserved,55)
	RVECENT(romReserved,56)
	RVECENT(romReserved,57)
	RVECENT(romReserved,58)
	RVECENT(romReserved,59)
	RVECENT(romReserved,60)
	RVECENT(romReserved,61)
	RVECENT(romReserved,62)
	RVECENT(romReserved,63)
	XVECENT(romExcHandle,0x200)	/* bfc00200: R4000 tlbmiss vector */
	RVECENT(romReserved,65)
	RVECENT(romReserved,66)
	RVECENT(romReserved,67)
	RVECENT(romReserved,68)
	RVECENT(romReserved,69)
	RVECENT(romReserved,70)
	RVECENT(romReserved,71)
	RVECENT(romReserved,72)
	RVECENT(romReserved,73)
	RVECENT(romReserved,74)
	RVECENT(romReserved,75)
	RVECENT(romReserved,76)
	RVECENT(romReserved,77)
	RVECENT(romReserved,78)
	RVECENT(romReserved,79)
	XVECENT(romExcHandle,0x280)	/* bfc00280: R4000 xtlbmiss vector */
	RVECENT(romReserved,81)
	RVECENT(romReserved,82)
	RVECENT(romReserved,83)
	RVECENT(romReserved,84)
	RVECENT(romReserved,85)
	RVECENT(romReserved,86)
	RVECENT(romReserved,87)
	RVECENT(romReserved,88)
	RVECENT(romReserved,89)
	RVECENT(romReserved,90)
	RVECENT(romReserved,91)
	RVECENT(romReserved,92)
	RVECENT(romReserved,93)
	RVECENT(romReserved,94)
	RVECENT(romReserved,95)
	XVECENT(romExcHandle,0x300)	/* bfc00300: R4000 cache vector */
	RVECENT(romReserved,97)
	RVECENT(romReserved,98)
	RVECENT(romReserved,99)
	RVECENT(romReserved,100)
	RVECENT(romReserved,101)
	RVECENT(romReserved,102)
	RVECENT(romReserved,103)
	RVECENT(romReserved,104)
	RVECENT(romReserved,105)
	RVECENT(romReserved,106)
	RVECENT(romReserved,107)
	RVECENT(romReserved,108)
	RVECENT(romReserved,109)
	RVECENT(romReserved,110)
	RVECENT(romReserved,111)
	XVECENT(romExcHandle,0x380)	/* bfc00380: R4000 general vector */
	RVECENT(romReserved,113)
	RVECENT(romReserved,114)
	RVECENT(romReserved,115)
	RVECENT(romReserved,116)
	RVECENT(romReserved,116)
	RVECENT(romReserved,118)
	RVECENT(romReserved,119)
	RVECENT(romReserved,120)
	RVECENT(romReserved,121)
	RVECENT(romReserved,122)
	RVECENT(romReserved,123)
	RVECENT(romReserved,124)
	RVECENT(romReserved,125)
	RVECENT(romReserved,126)
	RVECENT(romReserved,127)
#endif

	/* We hope there are no more reserved vectors!
	 * 128 * 8 == 1024 == 0x400
	 * so this is address R_VEC+0x400 == 0xbfc00400
	 */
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

    la      t0, ((2<<28)|(2<<25)|(2<<0))    /*--- alles UNCACHED ---*/
	mtc0	t0, CP0_CONFIG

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
        /*--- ori     t0, t0, CONF_CM_CACHABLE_NONCOHERENT ---*/    /*--- Cache writeback write allocate ---*/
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

        li      t0, AR7242_GPIO_BASE
        li      a0, (1<<15)
        sw      a0, 0x10(t0)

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

	/* 24K/24KE/34K : Clear ITagLo */
	MTC0_SEL_OPCODE( R_zero, R_C0_ITagLo, R_C0_SelITagLo )

	/* Calc an address that will correspond to the first cache line */
	li	    a2, KSEG0BASE

	/* Calc an address that will correspond to the last cache line  */
	addu	a3, a2, a0
	subu    a3, a1

	/* Loop through all lines, invalidating each of them */
1:
	cache	ICACHE_INDEX_STORE_TAG, 0(a2)	/* clear tag */
	bne	a2, a3, 1b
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

	/* 24K/24KE/34K : Clear DTagLo */
	MTC0_SEL_OPCODE( R_zero, R_C0_DTagLo, R_C0_SelDTagLo )

    /*------------------------------------------------------------------------------------------*\
     * invalidating all dcache lines
    \*------------------------------------------------------------------------------------------*/
	/* Calc an address that will correspond to the first cache line */
	li	a2, KSEG0BASE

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

	
