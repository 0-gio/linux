/*-------------------------------------------------------------------------------------*\

    Bootcode AR7

\*-------------------------------------------------------------------------------------*/

#include "mips.h"
#include "gdb_stub.h"
#include "hw.h"
#include "hw_spi.h"
#include "urlader_config.h"

#ifdef MIPS32SIM
#define MIPS32_IN     .set mips3
#define MIPS32_OUT    .set mips0
#else
#define MIPS32_IN
#define MIPS32_OUT
#endif

/*--- feststehende Register ---*/
#define REBOOT  t8
#define RA      t9	

#define STATUS_MIPS32	C0_STATUS_BEV_BIT
#define CONFIG0_MIPS32	(C0_CONFIG_K0_NONCOHERENT << C0_CONFIG_K0_SHF)

#define JSEG1(val)\
		la	v0, val;\
        KSEG1A(v0);\
		jal	v0;

LEAF( _start )	
    .globl s_vlynq_basic_init
    .globl e_vlynq_basic_init
    .globl s_stack_init
    .globl e_stack_init

s_vlynq_basic_init:
	.set	noreorder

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
        mfc0    k0, C0_STATUS
        li      k1, ~C0_STATUS_IE_BIT
        and     k0, k1			        /*--- IE=0 ---*/
        li      k1, ~C0_STATUS_BEV_BIT
        and     k0, k1                  /*--- BEV=0 ---*/
        mtc0    k0, C0_STATUS
        
	/*-------------------------------------------------------------------*/
	/*  Now let's clean up the CP0 Cause register:                       */
	/*    - Use special interrupt vector 0x200 (IV-1)                    */
	/*    - Clear all other fields to 0. This insures that potential     */
	/*      spurious exception or interrupt events are cleared (note     */
    /*      these potential spurious events are currently blocked        */
	/*      because ERL-1 or EXL-1 from above).                          */
	/*                                                                   */
	/*  Important note:                                                  */
	/*    None of the fields in this register have a known state after   */
	/*    reset. This is why we explicitly initialize all fields in      */
	/*    this register now.                                             */
	/*-------------------------------------------------------------------*/
	    mtc0	zero, C0_CAUSE

	/*-------------------------------------------------------------------*/
	/*  We've taken care of clearing any spurious exceptions or          */
	/*  interrupts from occuring. It's now safe to set up the Status     */
	/*  and Config registers to our liking, including clearing the EXL   */
	/*  and ERL bits in Status. The sys_init_mips32() function does      */
    /*  this.                                                            */
	/*-------------------------------------------------------------------*/
	    li	    t0, CONFIG0_MIPS32
	    mtc0	t0, C0_CONFIG 

        la      t0, KSEG1(RESET_BASE)
        sw      zero, 0(t0)                     /*--- alle Module in den RESET setzen ---*/

	/*-------------------------------------------------------------------*/
	/*  Initialize instruction and data caches. This must be done        */
	/*  prior to jumping to KSEG0 addresses.                             */
	/*-------------------------------------------------------------------*/
        JSEG1( sys_init_cache )
	    nop

    /*------------------------------------------------------------------------*/
    /*  End of critical MIPS initialization code.                             */
    /*------------------------------------------------------------------------*/
	/* Caches have now been initialised, so shift to kseg0 */
	    la	    t0, 1f              /*--- load label 1 forward ---*/
        KSEG0A (t0) 
        j	    t0 
        nop

1:
#if defined(USE_SPI)
        la      v0, spi_init
        jal     v0
        nop
#endif

        la	    v0, platform_init   /*--- Initialisierung des RAMs ---*/
        jal	    v0
        nop

        la      v0, copy_to_ram
        jal     v0
        nop

        la	    sp, _freemem        /*--- Setup sp (at top of memory) ---*/
        li	    t0, SYS_STACK_SIZE
        addu    sp, t0
        la	    gp, _gp             /*--- Setup gp ---*/

CLEAR_BSS:
        la      t0, sbss            /*--- clear bss & co ---*/
        la      t1, ebss
CLEAR_BSSL:  
        beq     t0, t1, IBSSD
        addu    t0, t0, 1
        b       CLEAR_BSSL
        sb      zero, -1(t0)

IBSSD:
        li	    t0, 4*4
        subu	sp, t0	

        la	    v0, init_environment
        jal	    v0                  
        nop

END( _start )

/*------------------------------------------------------------------------------------------*\
    platform memory init
    Uses a0 cache size, a1 line size, destroys a2, a3
\*------------------------------------------------------------------------------------------*/
LEAF( sys_init_cache )
s_sys_init_cache:
	.set noreorder
        li	    a0, 1024*16
	    li	    a1, 16

        mtc0	zero, C0_TAGLO 
        mtc0	zero, C0_TAGHI 		/*--- TagHi is not really used ---*/
        li	    a2, KSEG0BASE       /* Get an address that will correspond to the first cache line */
        addu	a3, a2, a0          /* Calc an address that will correspond to the last cache line  */
        subu    a3, a1

1:	                                /* Loop through all lines, invalidating each of them*/
            MIPS32_IN
        cache	ICACHE_INDEX_STORE_TAG, 0(a2)	/* clear tag    */
        cache	DCACHE_INDEX_STORE_TAG, 0(a2)	/* clear tag   */
            MIPS32_OUT
        bne	    a2, a3, 1b
        addu	a2, a1

e_sys_init_cache:             /*--- der Rücksprung wird auf der Vlynq-Seite nicht gebraucht ---*/

        jr	    ra
        nop
END( sys_init_cache )

/*------------------------------------------------------------------------------------------*\
    platform_init is used to initialize the device base memory and memory controller

    Returns v0=0 for OK, and v1 as amount of SDRAM found
\*------------------------------------------------------------------------------------------*/
asm_delay:
        bne     t4, zero, asm_delay
        addi    t4, t4, -1
        jr      ra
        nop
    
LEAF( platform_init )                   /*--- nur die MIPS-PLL wird eingeschaltet ---*/
        .set noreorder
        move    RA, ra                          /*--- sichern der Rücksprungadresse ---*/
                                                /*--- wir muessen die PLL1 fuer den MIPS einschalten ---*/
        la      t1, KSEG1(UR8_CLOCK_BASE)       /*--- t1 darf nicht veraendert werden ---*/
        la      t0, asm_delay
        lw      a0, CLK_PLL1_OFF(t1)
        la      a1, ~(0xFF)                     /*--- zuerst mult+prediv löschen ---*/
        and     a0, a0, a1
        /*--- ori     a0, (PLL_NO_BYPASS_MASK + 0x10) ---*/  /*--- wir setzen mult+prediv neu ---*/ 
        ori     a0, (PLL_NO_BYPASS_MASK + 0xE)  /*--- wir setzen mult+prediv neu ---*/ 
        /*--- ori     a0, (PLL_NO_BYPASS_MASK + 0x8) ---*/  /*--- wir setzen mult+prediv neu ---*/ 
        sw      a0, CLK_PLL1_OFF(t1)
        jalr    t0  /*--- asm_delay ---*/       /*--- Assume fastest MIPS freq of 400Mhz; nclks = (128*400)/24 = 2134 ---*/
        li      t4, 2134	                    /*--- Wait a minimum of 128 ref clock cycles ---*/
        ori     a0, PLL_UNRESET_MASK
        sw      a0, CLK_PLL1_OFF(t1)
        li      t4, 266667	                    /*--- Wait a minimum of 128 ref clock cycles ---*/
        jalr    t0  /*--- asm_delay ---*/       /*--- Assume fastest MIPS freq of 400Mhz; nclks = (128*400)/24 = 2134 ---*/
        nop
        and     a0, ~PLL_EXT_BYPASS_MASK
        sw      a0, CLK_PLL1_OFF(t1)

        sw      zero, 0(t1)                     /* CLOCK_CONTROL Power up device modules */

/*------------------------------------------------------------------------------------------*\
    ab hier wird der SDRAM- Controller initialisiert, das geht nicht, im Debug- Modus
    da wir ja schon im RAM laufen
\*------------------------------------------------------------------------------------------*/
/*--- #ifndef NDEBUG ---*/
        /*--- jr	    RA ---*/
        /*--- move	v0, zero ---*/
/*--- #endif ---*/

/*------------------------------------------------------------------------------------------*\
    initialisieren des EMIF- Controllers mit den Werten aus prefill bzw default_urlader_config
\*------------------------------------------------------------------------------------------*/
        li      t3, KSEG1(EMIF_BASE)            /*--- EMIF base address ---*/
        la      t2, END_FLASHFILE               /*--- die Config ist am Ende des Flashs ---*/
        addi    t2, DATA_SIZE
        lw      v0, CONFIG_ASYNC_WAIT_OFF(t2)
        sw      v0, EMIF_ASYNC_WAIT_OFF(t3)
        lw      v0, CONFIG_SDRAM_BANK_OFF(t2)
        sw      v0, EMIF_SDRAM_CONIFG_OFF(t3)
        lw      v0, CONFIG_SDRAM_REFRESH_OFF(t2)
        sw      v0, EMIF_SDRAM_REFR_OFF(t3)
        lw      v0, CONFIG_SDRAM_TIMING_OFF(t2)
        sw      v0, EMIF_SDRAM_TIMING_OFF(t3)
        lw      v0, CONFIG_ASYNC_BANK0(t2)
        sw      v0, EMIF_ASYNC_CS2_OFF(t3)      /*--- beim AR7 ist das der Flash (CS0) ---*/

        jr      RA
        move    v0, zero

END ( platform_init )

/*------------------------------------------------------------------------------------------*\
    wir kopieren den restlichen Code in den Ram und führen ihn dort aus
    wir müssen hinterher den DCache zurückschreiben!!!
\*------------------------------------------------------------------------------------------*/
SLEAF( copy_to_ram )
        move    RA, ra
        la      t0, RAM_START               /*--- dahin sollen die Daten kommt aus dem Linker-Script ---*/
        la      t1, END_FLASHFILE           /*--- von hier ab sollen die Daten kopiert werden ---*/
        la      t2, DATA_SIZE               /*--- DATA_SIZE kommt aus dem Linker-Script ---*/
        addi    t2, t2, URLADER_CONFIG_SIZE /*--- wir wollen die Urladerconfig mit in den RAM kopieren ---*/
        addu    t2, t2, t1                  /*--- bis hier sollen die Daten kopiert werden ---*/

copy_to_ram_lp:
        lw      v0, 0(t1)
        sw      v0, 0(t0)
        add     t0, 4
        bne     t1, t2, copy_to_ram_lp
        add     t1, 4
    
	    li	    a0, 1024*16
        li	    a1, 16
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

        jr      RA
        nop
END( copy_to_ram )

