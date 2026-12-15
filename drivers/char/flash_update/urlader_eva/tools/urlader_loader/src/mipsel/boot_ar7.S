/*-------------------------------------------------------------------------------------*\

    Bootcode AR7

\*-------------------------------------------------------------------------------------*/

#include "mips.h"
#include "gdb_stub.h"
#include "hw.h"
#include "urlader_config.h"

#ifdef MIPS32SIM
#define MIPS32_IN     .set mips3
#define MIPS32_OUT    .set mips0
#else
#define MIPS32_IN
#define MIPS32_OUT
#endif

/*--- feststehende Register ---*/
#define OHIO    t7
#define REBOOT  t8
#define RA      t9	

#define STATUS_MIPS32	C0_STATUS_BEV_BIT
#define CONFIG0_MIPS32	(C0_CONFIG_K0_NONCOHERENT << C0_CONFIG_K0_SHF)

#define JSEG1(val)\
		la	v0, val;\
        KSEG1A(v0);\
		jal	v0;

#ifdef EEPROM
#define DEFAULT_LEAF    START_LEAF
#else
#define DEFAULT_LEAF    LEAF
#endif

DEFAULT_LEAF( _start )	
	.set	noreorder

    /*------------------------------------------------------------------------*/
    /*  The following MIPS initialization code must not be modified! It       */
    /*  conforms to the recommended procedure for bringing the MIPS           */
    /*  core to a known state following a cold-reset.                         */
    /*------------------------------------------------------------------------*/
	    mtc0	zero, C0_WATCHLO	    /*--- First thing: clear watch regs ---*/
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

    /*--- alle Module in den RESET setzen ---*/
        la      t0, KSEG1(RESET_BASE)
        sw      zero, 0(t0)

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

#if 0   /*--- wir brauchen die data nicht noch einmal kopieren, die werden mit dem Image kopiert ---*/
        /*--- datasegment copieren ---*/
        la      t0, etext           /*--- Store system info ---*/
        la      t1, sdata
        la      t2, edata
IDATAL: beq     t1, t2, IDATAD
        lb      t3, 0(t0)
        addu    t0, t0, 1
        sb      t3, 0(t1)
        b       IDATAL
        addu    t1, t1, 1
#endif  /*--- wir brauchen die data nicht noch einmal kopieren, die werden mit dem Image kopiert ---*/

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

        la	    t0, init_environment         
        jal	    t0                  /*--- und nun gehts los ---*/
        nop  

END( _start )

/*------------------------------------------------------------------------------------------*\
    platform memory init
    Uses a0 cache size, a1 line size, destroys a2, a3
\*------------------------------------------------------------------------------------------*/
DEFAULT_LEAF( sys_init_cache )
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

        jr	    ra
        nop
END( sys_init_cache )

/*------------------------------------------------------------------------------------------*\
    a0 multiplier, z.Z. wird weder pre- noch post- Divider unterstützt
\*------------------------------------------------------------------------------------------*/
DEFAULT_LEAF( SetRefClkPllReg )
	.set	noreorder
                                                /*--- First see if the PLL is in ByPass ---*/
        /*--- li      t4, KSEG1(DEV_CONFIG_BASE) ---*/      /*--- Check to see if we are in Bypass mode (Bit 5) ---*/
        /*--- lw      t4, BOOTCR(t4) ---*/
        /*--- and     t4, t4, (1<<5) ---*/
        /*--- bne     t4, zero, pll_bypass ---*/            /*--- hat keinen Zweck, wenn pll_bypass gesetzt ist ---*/
        /*--- nop ---*/ 

        li      t4, KSEG1(GPIO_BASE)            /*--- wer sind wir ? OHIO/SANGAM ---*/
        lhu     t4, GPIO_CHIP_ID_OFF(t4)        /*--- wir benötigen nur die unteren 16 Bit ---*/
        li      t5, CHIP_ID_OHIO                /*--- lesen der CHIP- ID ---*/
        bne     t4, t5, SetRefClkPll_Sangam
        nop
        
        /*--- OHIO CORE ---*/
        andi    t4, t0, CLK_SYSTEM_BASE_OFF     /*--- die Basisaddressen müssen leider doch noch ---*/ 
        beq     t4, zero, setrefclk_mips        /*--- berechnet werden ---*/
        addi    t0, t0, CLK_OHIO_MIPS_OFFSET    

        addi    t0, t0, CLK_OHIO_SYS_OFFSET
setrefclk_mips:

        sw      zero, CLK_PLLCSR_OFF(t0)        /*--- disable PLL ---*/
        sw      a0, CLK_PLLM_OFF(t0)            /*--- set multiplier ---*/

        li      t4, CLK_PREDIV_EN_BIT           /*--- predivider = 1 ---*/
        sw      t4, CLK_PREDIV_OFF(t0)          /*--- set & enable predivider ---*/

        li      t4, 1200                        /*--- es sollen 1200 takte gewartet werden ---*/
setrefclk_lp:
        bne     t4, zero, setrefclk_lp
        sub     t4, t4, 1

setrefclk_wait_gostat1:
        lw      t4, CLK_PLLSTAT_OFF(t0)         /*--- PLL_STAT Register laden ---*/
        and     t4, t4, CLK_PLLSTAT_GOSTAT_BIT  /*--- ist GOSTAT noch gesetzt ---*/
        bne     t4, zero, setrefclk_wait_gostat1
        nop

        li      t4, CLK_POSTDIV_EN_BIT          /*--- postdivider = 1 ---*/
        sw      t4, CLK_POSTDIV_OFF(t0)         /*--- set & enable postdivider ---*/

        li      t4, CLK_PLLCMDEN_GOSET_BIT      /*--- enable GOSET ---*/
        sw      t4, CLK_PLLCMDEN_OFF(t0)

        li      t4, CLK_PLLCMD_GOSET_BIT        /*--- signal new set of clock configuration ---*/
        sw      t4, CLK_PLLCMD_OFF(t0)    

setrefclk_wait_gostat2:
        lw      t4, CLK_PLLSTAT_OFF(t0)         /*--- PLL_STAT Register laden ---*/
        and     t4, t4, CLK_PLLSTAT_GOSTAT_BIT  /*--- ist GOSTAT noch gesetzt ---*/
        bne     t4, zero, setrefclk_wait_gostat2
        nop

        li      t4, CLK_PLLCSR_EN_BIT           /*--- enable PLL Clock ---*/
        jr      ra
        sw      t4, CLK_PLLCSR_OFF(t0)

SetRefClkPll_Sangam:                            /*--- SANGAM CORE ---*/
        sll     a0, a0, 12

        /* Set the clock to n/2 mode N has to be ODD or for even n/4! For N/1 set to 0x7FE */
        or      a0, a0, (255<<3)|0x0e

        /* The input PLL frequency should be between 10-62.5 Mhz */
        /* Bring up internal PLL to 2X the input,EMIF will be at least 20Mhz */

        sw      zero, CLK_CR_OFF(t0)            /*--- no pre- and post-divider ---*/

setrefclk_nomclkcr:
        li      t4, CLK_CLKPLL_BIT_EN_PLL       /*--- set plonoff, enable pll- analog part & set pll-mode ---*/
        sw      t4, CLK_PLLCR_OFF(t0)                   

srcpr1: lw      t4, CLK_PLLCR_OFF(t0)           /*--- Wait for DIV mode to be entered ---*/
        and     t4, t4, CLK_CLKPLL_BIT_STATUS 
        bne     t4, zero, srcpr1
        nop

        sw      a0, CLK_PLLCR_OFF(t0)           /*--- Set PLL to exprcted frequency ---*/

srcpr3: lw      t4, CLK_PLLCR_OFF(t0)           /*--- Wait for DIV mode to be exited ---*/
        and     t4, t4, CLK_CLKPLL_BIT_STATUS 
        beq     t4, zero, srcpr3
        nop

pll_bypass:                                 
	    jr      ra
        nop
END( SetRefClkPllReg )

/*------------------------------------------------------------------------------------------*\
    platform_init is used to initialize the device base memory and memory controller

    Returns v0=0 for OK, and v1 as amount of SDRAM found
\*------------------------------------------------------------------------------------------*/
DEFAULT_LEAF( platform_init )
	.set	noreorder
        move    RA, ra                          /*--- sichern der Rücksprungadresse ---*/

    /*------------------------------------------------------------------------------------------*\
        eine kleine Extrabehandlung, wir suchen aus der Defaultconfig die Featurebits
        und testen das FEATURE_CPU_QUARZ25- Bit, es ist die einzige Möglichkeit heraus-
        zubekommen welcher Quarz angeschlossen ist. Gleichzeitig prüfen wir ob wir eine
        Defaultconfig haben, wenn nicht halten wir an
    \*------------------------------------------------------------------------------------------*/
        la      t0, END_FLASHFILE               /*--- die Config ist am Ende des Flashs ---*/
        addi    t0, DATA_SIZE
        lw      t2, 0(t0)
        li      t1, URLADER_CONFIG_VERSION
        beq     t2, t1, 1f
        nop
        wait                                    /*--- ungültige Defaultconfig warten aufs Ende der Zeit ---*/      

1:      addi    t0, CONFIG_FEATURE_LOW_OFF       
        lw      v0, 0(t0)
        and     v0, v0, (1<<7)                  /*--- FEATURE_CPU_QUARZ25 ---*/
        beq     v0, zero, 1f
        li      a0, (6-1)                       /*--- Sangam 6*25MHz = 150MHz / OHIO 6*35.382MHz = 211MHz ---*/
        
        li      a0, (9-1)        /*--- wir laufen auf einem OHIO mit einem 25MHz Quartz (statt 35.382MHz) ---*/
        
1:
        la      t1, KSEG1(CLOCK_BASE)           /*--- t1 darf nicht veraendert werden ---*/
        jal     SetRefClkPllReg
        addi    t0, t1, CLK_MIPS_BASE_OFF

        li      a0, (5-1)                       /*--- SYSTEM 5*25MHz = 125MHz ---*/
        jal     SetRefClkPllReg
        addi    t0, t1, CLK_SYSTEM_BASE_OFF

        sw      zero, 0(t1)                     /* CLOCK_CONTROL Power up device modules */

/*------------------------------------------------------------------------------------------*\
    ab hier wird der SDRAM- Controller initialisiert, das geht nicht, im Debug- Modus
    da wir ja schon im RAM laufen
\*------------------------------------------------------------------------------------------*/
#ifndef NDEBUG
        jr	    RA
        move	v0, zero
#endif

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
 	.set noreorder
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

	    li	    a0, 1024*16                 /*--- flush DCache ;-) ---*/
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

        jr	    ra
        nop

END( copy_to_ram )
