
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
#define	XTN_MEM_BASE		      0x0600007f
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
#if defined(CONFIG_INCA_IP)
	.word INFINEON_EBU_BOOTCFG /* EBU init code, fetched during booting */
	.word 0x00000000           /* phase of the flash                    */
#elif defined(CONFIG_PURPLE)
	.word INFINEON_EBU_BOOTCFG /* EBU init code, fetched during booting */
	.word INFINEON_EBU_BOOTCFG /* EBU init code, fetched during booting */
#else
	RVECENT(romReserved,2)
#endif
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
	XVECENT(romExcHandle,48)        /*--- 0xbfc00180: Exceptions ---*/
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

	.align 4
reset:
#if 0
	.set noat
	/* GPRs */
	move $0, zero
	move $1, zero
	move $2, zero
	move $3, zero
	move $4, zero
	move $5, zero
	move $6, zero
	move $7, zero
	move $8, zero
	move $9, zero

	move $10, zero
	move $11, zero
	move $12, zero
	move $13, zero
	move $14, zero
	move $15, zero
	move $16, zero
	move $17, zero
	move $18, zero
	move $19, zero

	move $20, zero
	move $21, zero
	move $22, zero
	move $23, zero
	move $24, zero
	move $25, zero
	move $26, zero
	move $27, zero
	move $28, zero
	move $29, zero

	move $30, zero
	move $31, zero

	.set at
        /* Mult result regs */
	mtlo	zero
	mthi	zero
#endif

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


	/*--- CAUSE register ---*/
    mtc0	zero, CP0_CAUSE
    mtc0    zero, CP0_CONTEXT

	/* Init Timer */
	mtc0	zero, CP0_COUNT
	mtc0	zero, CP0_COMPARE

    bal init_mmu
	nop

	/* CONFIG0 register */
	/*--- li	t0, CONF_CM_UNCACHED ---*/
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

#if defined(NDEBUG)
	bal	basicInit
	nop

	/* Initialize any external memory.  */
    bal platform_init
	nop
#endif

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

    b   copy_to_ram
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

    /*--------------------------------------------------------------------------------------*\
     * copy segments to RAM
    \*--------------------------------------------------------------------------------------*/
copy_to_ram:
#if defined(NDEBUG)     /*--- keinen Code kopieren wenn wir debuggen ---*/
    la  t0, _etext_flash 
    la  t1, _text_sdram_start 
    la  t2, _data_sdram_end 
copy_loop:
    lw  t3, 0(t0)
    sw  t3, 0(t1)
    add t1, t1, 4
    add t0, t0, 4
    bne t1, t2, copy_loop
    nop
#endif

    /*--------------------------------------------------------------------------------------*\
     * BSS Loeschen
    \*--------------------------------------------------------------------------------------*/
clear_bss:
    la  t0, _common_sdram_start 
    la  t1, _sbss_sdram_end 
clear_loop:
    sw  zero, 0(t0)
    add t0, t0, 4
    bne t0, t1, clear_loop
    nop

    /*--- Flush D+ICache ---*/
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

    la	    sp, SYS_STACK        /*--- Setup sp (at top of memory) ---*/
    la      gp, _gp             /*--- Setup gp ---*/

    la  t0, KSEG1(RESET_BASE)
    lw  a0, RESET_STATUS_OFF(t0)    /*--- Rest- Status laden ---*/

	la	t9, c_entry         
	j	t9
	nop

/*------------------------------------------------------------------------------------------*\
 *
\*------------------------------------------------------------------------------------------*/

    /*------------------------------------------------------------------------------------------*\
     * Exception handlers.
    \*------------------------------------------------------------------------------------------*/
romReserved:
	b romReserved

romExcHandle:
    mfc0    k0, C0_CAUSE 
    and	    k0, C0_CAUSE_CODE_MSK
    srl	    k0, C0_CAUSE_CODE_SHF
    subu	k0, C0_CAUSE_CODE_INT
    beq	    k0, zero, interrupt
    nop
    la	    k0, exception_entry
    jr	    k0
    nop

interrupt:		
    MFC0(   k0, C0_STATUS)
    srl	    k0, 1
    sll	    k0, 1		
    MTC0(	k0, C0_STATUS)
    eret     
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

/*---        li t2, 0x3 | (1 << 4) | (1 << 5) | (1 << 6) | (1 << 7); ---*/ /*--- enable  GPIO 16-19 ---*/
/*---        sw t2, 0xD4(t0) ---*/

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

#if 0
    la t0, 0xb9250000
    li t2, 0x24216514
    sw t2, 0(t0)
    nop

    /* li t2, 0x100a1323 */
#if FUSIV_SYSDDR_32MB
    li t2, 0x100a7323
#elif FUSIV_SYSDDR_64MB
    li t2, 0x100e7323
#elif FUSIV_SYSDDR_128MB
    li t2, 0x10127323
#endif
    sw t2, 4(t0)
    nop
    li t2, 0x00000062
    sw t2, 8(t0)
    nop
	jr	ra
	nop

#endif


/*------------------------------------------------------------------------------------------*\
    initialisieren des EMIF- Controllers mit den Werten aus prefill bzw default_urlader_config
\*------------------------------------------------------------------------------------------*/
        la      t3, KSEG1(AMC_BASE)             /*--- EMIF base address ---*/

        jal     get_urlader_config
        li      a0, CONFIG_ASYNC_BANK0
        sw      v0, 4(t3)      /*--- beim AR7 ist das der Flash (CS0) ---*/

        jal     get_urlader_config
        li      a0, CONFIG_ASYNC_BANK1
        sw      v0, 8(t3)

#if 0
        jal     get_urlader_config
        li      a0, CONFIG_ASYNC_BANK2
        sw      v0, EMIF_ASYNC_CS4_OFF(t3)

        jal     get_urlader_config
        li      a0, CONFIG_ASYNC_BANK3
        sw      v0, EMIF_ASYNC_CS5_OFF(t3)
#endif

        la      t3, KSEG1(DDRCTRL_BASE)            /*--- EMIF base address ---*/
        
        jal     get_urlader_config
        li      a0, CONFIG_ASYNC_WAIT_OFF
        sw      v0, 0(t3)

        jal     get_urlader_config
        li      a0, CONFIG_SDRAM_BANK_OFF
        sw      v0, 4(t3)

        jal     get_urlader_config
        li      a0, CONFIG_SDRAM_TIMING_OFF
        sw      v0, 0xc(t3)

        jal     get_urlader_config
        li      a0, CONFIG_SDRAM_REFRESH_OFF
        sw      v0, 8(t3)
     
        jr      RA
        move    v0, zero

END ( platform_init )

/*------------------------------------------------------------------------------------------*\
    testen der Urlader- configuration und gg. setzen auf gueltige Werte 
    a0 - offset Configvariable
    v0 - return Inhalt der Configvariablen
\*------------------------------------------------------------------------------------------*/
LEAF (get_urlader_config)
        la      t0, prefill
        lw      a1, 0(t0)                       /*--- laden der Version ---*/
        li      a2, URLADER_CONFIG_VERSION      /*--- wenn Version != 1, ist die Configuration ungültig ---*/
        bne     a2, a1, get_default_config      /*--- es werden Default-werte verwendet ---*/
        add     t0, t0, a0
        j       ra
        lw      v0, 0(t0)

get_default_config:                             /*--- wir haben keine Config - aus SPI-Flash lesen ---*/
        la      t0, default_urlader_config
        la      t1, RAM_START
        sub     t0, t0, t1
        la      t1, END_FLASHFILE
        add     t0, t0, t1
#if defined(USE_SPI)
        add     a0, t0, a0                      /*--- addresse muss in a0 stehen ---*/
        move    t7, ra                          /*--- ra sichern ---*/
        la      t0, spi_read_word               /*--- adresse in a0 ---*/
        jal     t0
        nop
        j       t7                              /*--- unsere alte ra ---*/
        nop
#else
        add     t0, t0, a0                      /*--- addresse muss in a0 stehen ---*/
        j       ra
        lw      v0, 0(t0)
#endif
END (get_urlader_config)

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
LEAF (init_mmu)
        move    t0, zero
        move    t1, zero
1:
        mtc0    t0, CP0_INDEX
        mtc0    t1, CP0_ENTRYLO0
        mtc0    t1, CP0_ENTRYLO1
        add     t0, t0, 1
        bne     t0, 64, 1b
        nop
        jr      ra
        nop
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
        mtc0    zero, $29    # TagHi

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
        mtc0    zero, $29    # TagHi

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
        nop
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

