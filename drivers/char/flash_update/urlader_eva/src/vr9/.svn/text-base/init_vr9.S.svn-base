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

#include "ifx_mips.h"
#include "asm/regdef.h"
#include "asm/mipsregs.h"
#include "asm/yamon.h"

#include "sysdefs.h"
#include "hw.h"
#include "mips.h"

/*****************************************************************************
 * XXX Aus U-Boot extrahierte defines XXX
 *****************************************************************************/
/*--- #define CONFIG_EBU_ADDR_SWAP ---*/

#ifdef CONFIG_EBU_ADDR_SWAP
	#define CFG_EBU_BOOTWORD              0x6a8c6a8c
#else
	#define CFG_EBU_BOOTWORD              0x688c688c
#endif

    .set noreorder
	.globl _start
_start:
   	b     reset         /*--- RESET entry ---*/

   .org 0x10
   .word CFG_EBU_BOOTWORD     /* EBU init code, fetched during booting */
   .word 0x00000000           /* phase of the flash                    */

reset:
	mtc0    zero, CP0_WATCHLO
    mtc0    zero, CP0_WATCHHI

    li      k0, (1<<28)|(1<<24)|(1<<2)
    mtc0    k0, CP0_STATUS

    mtc0    zero, CP0_CAUSE
    mtc0    zero, CP0_CONTEXT
	mtc0	zero, CP0_COUNT
	mtc0	zero, CP0_COMPARE
 
    /* Determine processor */
	mfc0    k1, CP0_PRID
	li	    t0, M_PRIdImp | M_PRIdCoID
	and     k1, t0

    /*--- alles UNCACHED ---*/
    la      t0, ((2<<28)|(2<<25)|(2<<0))
 	mtc0	t0, CP0_CONFIG
 
#if 0       /*--- zu Debugzwecken ---*/
    /*--- LED init ---*/
    la      a0, ((1<<(32 - 32))|(1<<(33 - 32))|(1<<(34 - 32))|(1<<(35 - 32))|(1<<(36 - 32))|(1<<(38 - 32))|(1<<(47 - 32)))
    la      t0, VR9_GPIO_BASE

    lw      a1, 0x70(t0)        /*--- P2OUT ---*/
    or      a2, a1, a0
    sw      a2, 0x70(t0)

    la      a0, ~((1<<(32 - 32))|(1<<(33 - 32))|(1<<(34 - 32))|(1<<(35 - 32))|(1<<(36 - 32))|(1<<(38 - 32))|(1<<(47 - 32)))
    lw      a1, 0x7C(t0)        /*--- P2_ALTSEL0 ---*/
    and     a2, a1, a0
    sw      a2, 0x7C(t0)

    lw      a1, 0x80(t0)        /*--- P2_ALTSEL0 ---*/
    and     a2, a1, a0
    sw      a2, 0x80(t0)

    la      a0, ((1<<(32 - 32))|(1<<(33 - 32))|(1<<(34 - 32))|(1<<(35 - 32))|(1<<(36 - 32))|(1<<(38 - 32))|(1<<(47 - 32)))
    lw      a1, 0x84(t0)        /*--- P2_ALTSEL0 ---*/
    or      a2, a1, a0
    sw      a2, 0x84(t0)

    lw      a1, 0x78(t0)        /*--- P2_ALTSEL0 ---*/
    or      a2, a1, a0
    sw      a2, 0x78(t0)

        lw      a1, 0x70(t0)        /*--- P2OUT ---*/
        li      a0, ~(1<<0)
        and     a0, a1, a0
        sw      a0, 0x70(t0)
#endif

    /*------------------------------------------------------------------------------------------*\
     * Erfahrung vom Ikanos
    \*------------------------------------------------------------------------------------------*/
        li      a1, 0x4000
wait:
        bne     a1, zero, wait
        addi    a1, -1

        bal     pmuenable
        nop


sys_init_cache:

#define RA                      t4
#define icache_size             t3
#define icache_linesize         t2
#define dcache_size             t1
#define dcache_linesize         t0
        move    RA, ra
        move    a0, k1
        bal     sys_determine_icache_linesize_flash
        nop
	    move    icache_linesize, v0                 /*--- icache_linesize=0x20 for amazon_s ---*/

        bal     sys_determine_icache_lines_flash    /*--- icache lines=0x400 for amazon_s ---*/
        nop
        multu   icache_linesize, v0
        mflo    icache_size                         /*--- icache_size=0x8000 for amazon_s ---*/

        bal     sys_determine_dcache_linesize_flash
        nop
        move    dcache_linesize, v0                 /*--- dcache_linesize=0x20 for amazon_s ---*/

        bal     sys_determine_dcache_lines_flash    /*--- dcache lines=0x200 for amazon_s ---*/
        nop
        multu   dcache_linesize, v0
        mflo    dcache_size                         /*--- dcache_size=0x4000 for amazon_s ---*/

        /* Initialise instruction cache */
        move    a0, icache_size
        move    a1, icache_linesize
        bal     sys_init_icache
        nop

        /* Initialise data cache */
        move    a0, dcache_size
        move    a1, dcache_linesize
        bal     sys_init_dcache
        move    a2, k1

	    /* Enabling Write thru cache Mode */
        la      t0, ((2<<28)|(2<<25)|(1<<18))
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
	/* Initialize any external memory */
	jal     lowlevel_init
	nop

    jal     exec_tune_ddr
    nop
lowlevel_init_done:

        bal     copy_to_ram
	    nop
#endif

        la      t9, setup_vectors       /*--- wird schon im RAM ausgeführt ---*/
        jal     t9
        nop

stack_init:
        la      sp, _freemem
        la      t0, SYS_STACK_SIZE
        addu    sp, t0
        la      gp, _gp

IDATAD:
        la      t0, sbss            /*--- clear bss & co ---*/
        la      t1, ebss
IBSSL:  beq     t0, t1, IBSSD
        addu    t0, t0, 1
        b       IBSSL
        sb      zero, -1(t0)
IBSSD:
        li	    t0, 4*4
        subu	sp, t0	

    	la	t9, init_environment         
    	j	t9
    	nop

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
pmuenable:
	li      t0, VR9_PMU_BASE
#if 0       
    /*--- alles abschalten was nicht gebraucht wird ---*/
	li      t1, (PMU_USB0_P|PMU_FPI1|PMU_USB0|PMU_PCI|PMU_UART0|PMU_DSL|PMU_LEDC|PMU_GPTC|PMU_DEU|PMU_TDM|PMU_USB1_P|PMU_USB1)
#else
    li      t1, PMU_FPI1
#endif
	sw      t1, PMU_PWDCR_OFF(t0)
#if 0
1:
	lw      t2, PMU_SR_OFF(t0)
	bne     t1, t2, 1b
	nop
#endif
	j	ra
	nop

/*------------------------------------------------------------------------------------------*\
 * icache init
 * a0 = icache_size
 * a1 = icache_linesize
\*------------------------------------------------------------------------------------------*/
sys_init_icache:
	li	 a3, MIPS_34K
	beq	 a3, a2, 2f
	nop

1:
	/* 20Kc/25Kf : Clear ITagLo/ITagHi */
	/* Note: Use the default case because ITagLo==TagLo and ITagHI=TagHi */

	/* default: Clear TagLo/TagHi */
	mtc0    zero, CP0_TAGLO
	mtc0    zero, CP0_TAGHI
	b	    0f
	 nop

2:
	/* 24K/24KE/34K : Clear ITagLo */
	MTC0_SEL_OPCODE( R_zero, R_C0_ITagLo, R_C0_SelITagLo )

0:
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

9:
	jr	ra
	nop


/*------------------------------------------------------------------------------------------*\
 * dcache init - invalidating all dcache lines
 * a0 = dcache_size
 * a1 = dcache_linesize
\*------------------------------------------------------------------------------------------*/
sys_init_dcache:
	li	 a3, MIPS_34K
	beq	 a3, a2, 2f
	nop

	/* default: Clear TagLo/TagHi */
	mtc0    zero, CP0_TAGLO
	mtc0    zero, CP0_TAGHI
	b	    0f
	nop

1:
	/* 20Kc/25Kf : Clear DTagLo and DTagHi */
	MTC0_SEL_OPCODE( R_zero, R_C0_DTagLo, R_C0_SelDTagLo )
	MTC0_SEL_OPCODE( R_zero, R_C0_DTagHi, R_C0_SelDTagHi )
	b	0f
	 nop
2:
	/* 24K/24KE/34K : Clear DTagLo */
	MTC0_SEL_OPCODE( R_zero, R_C0_DTagLo, R_C0_SelDTagLo )

    /*------------------------------------------------------------------------------------------*\
     * invalidating all dcache lines
    \*------------------------------------------------------------------------------------------*/

0:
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

/*------------------------------------------------------------------------------------------*\
    wir kopieren den restlichen Code in den Ram und führen ihn dort aus
\*------------------------------------------------------------------------------------------*/
#ifdef MIPS32SIM
#define MIPS32_IN     .set mips3
#define MIPS32_OUT    .set mips0
#else
#define MIPS32_IN
#define MIPS32_OUT
#endif
copy_to_ram:
        la      t0, RAM_START               /*--- dahin sollen die Daten kommt aus dem Linker-Script ---*/
        la      t1, END_FLASHFILE           /*--- von hier ab sollen die Daten kopiert werden ---*/
        la      t2, DATA_SIZE               /*--- DATA_SIZE kommt aus dem Linker-Script ---*/
        addu    t2, t2, t1                  /*--- bis hier sollen die Daten kopiert werden ---*/
#if defined(USE_SPI)
        la      t7, spi_read_word
#endif

copy_to_ram_lp:
#if defined(USE_SPI)
        jal     t7
        move    a0, t1
#else
        lw      v0, 0(t1)
#endif
        sw      v0, 0(t0)
        add     t0, 4
        bne     t1, t2, copy_to_ram_lp
        add     t1, 4
    
	    li	    a0, CONFIG_DCACHE_SIZE
        li	    a1, CONFIG_CACHE_LINE_SIZE
        li	    a2, KSEG0BASE       /*--- Get an address that will correspond to the first cache line ---*/
        addu	a3, a2, a0          /*--- Calc an address that will correspond to the last cache line ---*/
        subu    a3, a1

	# Loop through all lines, writeback and invalidating each of them
1:	
            MIPS32_IN
        cache	DCACHE_INDEX_WRITEBACK_INVALIDATE, 0(a2)     
            MIPS32_OUT
        bne	    a2, a3, 1b
        addu	a2, a1

        jr      ra
        nop

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
    .globl addr_tab_urlader_config
addr_tab_urlader_config:
    .word   1                           /*--- versionsnummer ---*/
    .word   default_urlader_config      /*--- (default_urlader_config + VR9_SPI_LOAD_HEADER_OFFSET) ---*/
    .word   END_FLASHFILE
    .word   RAM_START
    .word   VR9_SPI_LOAD_HEADER_OFFSET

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
 * Subroutine : Determine icache line size
\*------------------------------------------------------------------------------------------*/
sys_determine_icache_linesize_flash:

	/* Read CONFIG1 register, which holds implementation data */
	MFC0_SEL_OPCODE( R_t9, R_C0_Config1, R_C0_SelConfig1 )

#define config1	t9

	/* I-cache line size */
	li	t8, M_Config1IL
	and	t8, config1
	//beq	t8, zero, icache_linesize_zero
	li	t7, S_Config1IL
	srl	t8, t7
	li	t7, 0x2
	sll	v0, t7, t8

	jr	ra
	nop

/*------------------------------------------------------------------------------------------*\
 * Subroutine : Determine icache line
\*------------------------------------------------------------------------------------------*/
sys_determine_icache_lines_flash:

	/* Read CONFIG1 register, which holds implementation data */
	MFC0_SEL_OPCODE( R_t9, R_C0_Config1, R_C0_SelConfig1 )

#define config1	t9

	/* I-cache lines
	 * Calculated as associativity * sets per way
	 */
	li	t8, M_Config1IA
	and	t8, config1
	li	t7, S_Config1IA
	srl	t8, t7
	addiu	t8,1				/* t8 = associativity	*/

	li	t7, M_Config1IS
	and	t7, config1
	li	t9, S_Config1IS
	srl	t7, t9
	li	t9, 0x40
	sll	t7, t9, t7			/* t7 = sets per way	*/

	multu	t8, t7
	mflo    v0

	jr	ra
	nop

/*------------------------------------------------------------------------------------------*\
 * Subroutine : Determine dcache line size
\*------------------------------------------------------------------------------------------*/
sys_determine_dcache_linesize_flash:
	/* Read CONFIG1 register, which holds implementation data */
	MFC0_SEL_OPCODE( R_t9, R_C0_Config1, R_C0_SelConfig1 )

#define config1	t9

	/* D-cache line size */
	li	t8, M_Config1DL
	and	t8, config1
	//beq	t8, zero, dcache_linesize_zero
	li	t7, S_Config1DL
	srl	t8, t7
	li	t7, 0x2
	sll	v0, t7, t8

	jr	ra
	nop

/*------------------------------------------------------------------------------------------*\
 * Subroutine : Determine dcache line
\*------------------------------------------------------------------------------------------*/
sys_determine_dcache_lines_flash:

	/* Read CONFIG1 register, which holds implementation data */
	MFC0_SEL_OPCODE( R_t9, R_C0_Config1, R_C0_SelConfig1 )

#define config1	t9

	/* D-cache lines
	 * Calculated as associativity * sets per way
	 */
	li	t8, M_Config1DA
	and	t8, config1
	li	t7, S_Config1DA
	srl	t8, t7
	addiu	t8,1				/* t8 = associativity	*/

	li	t7, M_Config1DS
	and	t7, config1
	li	t9, S_Config1DS
	srl	t7, t9
	li	t9, 0x40
	sll	t7, t9, t7			/* t7 = sets per way	*/

	multu	t8, t7
	mflo    v0

	jr	ra
	nop

