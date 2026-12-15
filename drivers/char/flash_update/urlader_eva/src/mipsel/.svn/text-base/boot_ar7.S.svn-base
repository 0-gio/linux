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
        lw      REBOOT, RESET_STATUS_OFF(t0)    /*--- Rest- Status laden ---*/
e_vlynq_basic_init:     /*--- wird über Vlynq gebootet, wird bis hier die Initialisierung des MIPS kopiert ---*/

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
        move    s0, zero            /*--- wichtig, s0 enthält einen OFFSET falls über VLYNQ gearbeitet wird ---*/
        la	    v0, platform_init   /*--- Initialisierung des RAMs ---*/
        jal	    v0
        nop

#if !defined(TEST_URLADER)          /*--- der Speichertest wird nicht im TEST_URLADER durchgeführt ---*/
    /*--- normalerweise wollen wir den Speicher nach einem Reboot auslesen können d.h. ---*/
        bne     REBOOT, zero, 1f    /*--- Speichertest wird nur beim PowerOnRest durchgeführt ---*/
        move    v0, zero            /*--- v0 löschen, falls kein SysMemTest durchgeführt wird ---*/
        jal	    SysMemTest	        /*--- v0 != 0 on error ---*/
        nop
err_loop:
        bne	    v0, zero, err_loop
1:      nop
#endif /*--- #if !defined(TEST_URLADER) ---*/

#if !defined(EEPROM)
#if defined(NDEBUG) 
        /*--- wenn wir beim Debuggen sind, dürfen wir keine Daten kopieren ---*/
        la      v0, copy_to_ram
        jal     v0
        nop
#endif /*--- #if defined(NDEBUG) ---*/ 
#endif /*--- #if !defined(EEPROM) ---*/

s_stack_init:   /*--- wenn über Vlynq gebootet wrid, kann mit stack_init der Stack + bss initialisiert werden ---*/
        la	    sp, _freemem        /*--- Setup sp (at top of memory) ---*/
        la	    t0, SYS_STACK_SIZE
        addu    sp, t0
        la	    gp, _gp             /*--- Setup gp ---*/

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

#if defined(EEPROM) && defined(NDEBUG)
        move    a0, REBOOT          /*--- main den REBOOT- Status mit übergeben ---*/
        la	    v0, c_entry         
#else
        la	    v0, init_environment
#endif
        jal	    v0                  
        nop
e_stack_init:

/*------------------------------------------------------------------------------------------*\
        init_environment kehrt niemals zurück
\*------------------------------------------------------------------------------------------*/
END( _start )
        
/*------------------------------------------------------------------------------------------*\
    platform memory init
    Uses a0 cache size, a1 line size, destroys a2, a3
\*------------------------------------------------------------------------------------------*/
    .globl s_sys_init_cache
    .globl e_sys_init_cache
DEFAULT_LEAF( sys_init_cache )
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
    a0  multiplier, z.Z. wird weder pre- noch post- Divider unterstützt
    t0  Basisadresse CLOCKMODUL
    s0  Offset zur VLYNQ-Memorymap  0x460F000
\*------------------------------------------------------------------------------------------*/
DEFAULT_LEAF( SetRefClkPllReg )
	.set	noreorder
                                                /*--- First see if the PLL is in ByPass ---*/
        li      t4, KSEG1(DEV_CONFIG_BASE)      /*--- Check to see if we are in Bypass mode (Bit 5) ---*/
        lw      t4, BOOTCR_OFF(t4)
        and     t4, t4, (1<<5)
        bne     t4, zero, pll_bypass            /*--- hat keinen Zweck, wenn pll_bypass gesetzt ist ---*/
        nop
        bne     s0, zero, 1f                    /*--- wir booten über Vlync und sind OHIO ---*/
        li      t4, CHIP_ID_OHIO                /*--- in t5 steht schon die CHIP-ID ---*/
        bne     t4, t5, SetRefClkPll_Sangam
        
1:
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
        sw      t4, CLK_PLLCSR_OFF(t0)
        
        jr      ra
        nop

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
 * konfigurieren der Clocks auf der CPU2, wir arbeiten über VLYNQ 
 * Register s0 enthält den Offset mit dem die CLOCKBASE im VLYNQ-memory erreicht wird
 * wir setzen den Offset und durchlaufen so platform_init für die 2. CPU
\*------------------------------------------------------------------------------------------*/
DEFAULT_LEAF( platform_init_vlynq )
    .set    noreorder
        move    RA, ra
        li      s0, 0x460F000
        la      t1, KSEG1(DEV_CONFIG_BASE)
        sub     t1, t1, s0
        lw      v0, 0(t1)
        and     v0, v0, (1<<25)
        beq     v0, zero, 1f                    /*--- wenn die 2. CPU syncron, dann mit 25MHz ---*/
        li      a0, (9-1)                       /*--- 2. CPU läuft syncron ---*/

END( platform_init_vlynq )
/*------------------------------------------------------------------------------------------*\
    platform_init is used to initialize the device base memory and memory controller

    Returns v0=0 for OK, and v1 as amount of SDRAM found
\*------------------------------------------------------------------------------------------*/
DEFAULT_LEAF( platform_init )
	.set	noreorder
        move    RA, ra                          /*--- sichern der Rücksprungadresse ---*/

#if defined(EEPROM)
        li      a0, (6-1)                       /*--- Sangam 6*25MHz = 150MHz / OHIO 6*35.382MHz = 211MHz ---*/
#else
        li      t5, KSEG1(GPIO_BASE)            /*--- wer sind wir ? OHIO/SANGAM ---*/
        lhu     t5, GPIO_CHIP_ID_OFF(t5)        /*--- wir benötigen nur die unteren 16 Bit ---*/
        li      t4, CHIP_ID_OHIO                /*--- lesen der CHIP- ID ---*/
        bne     t4, t5, 1f
        li      a0, (6-1)                       /*--- Sangam 6*25MHz = 150MHz ---*/
 
        la      t1, KSEG1(DEV_CONFIG_BASE)      /*--- Extrawurst für Martin mips2to1 ---*/
        lw      v0, 0(t1)
        la      t1, KSEG1(CLOCK_BASE)           /*--- t1 darf nicht veraendert werden ---*/
        and     v1, v0, (1<<25)                 /*--- mips_async == 0 -> syncron ---*/
        and     v1, v0, (1<<15)                 /*--- mips2to1 == 0 Mips+System laufen beide mit 125MHz ---*/
        beq     v1, zero, 2f                    
        li      a0, (5-1)                       

        jal     get_default_config              /*--- die FeatureBits enthalten den Quarztakt ---*/
        li      a0, CONFIG_FEATURE_LOW_OFF      /*--- nutzen der defaultconfig, alte configs enthalten noch kein CPU_QUARZ25 ---*/
        and     v0, v0, (1<<7)                  /*--- FEATURE_CPU_QUARZ25 ---*/
        beq     v0, zero, 1f                    /*--- nicht gesetzt wir laufen asyncron ---*/
        li      a0, (6-1)                       /*--- Sangam 6*25MHz = 150MHz / OHIO 6*35.382MHz = 211MHz ---*/
        li      a0, (9-1)                       /*--- wir laufen auf einem OHIO mit einem 25MHz Quarz (statt 35.382MHz) ---*/
#endif

1:
        la      t1, KSEG1(CLOCK_BASE)           /*--- t1 darf nicht veraendert werden ---*/
        sub     t1, t1, s0                      /*--- offset für VLYNQ berechnen ---*/
        jal     SetRefClkPllReg
        addi    t0, t1, CLK_MIPS_BASE_OFF

        li      a0, (5-1)                       /*--- SYSTEM 5*25MHz = 125MHz ---*/
2:
        jal     SetRefClkPllReg
        addi    t0, t1, CLK_SYSTEM_BASE_OFF

        sw      zero, 0(t1)                     /* CLOCK_CONTROL Power up device modules */

/*------------------------------------------------------------------------------------------*\
    ab hier wird der SDRAM- Controller initialisiert, das geht nicht, im Debug- Modus
    da wir ja schon im RAM laufen
\*------------------------------------------------------------------------------------------*/
#ifndef NDEBUG
        bne     s0, zero, 1f                    /*--- s0 != 0 - wir konfigurieren CPU2 ---*/  
        nop
    
        jr	    RA
        move	v0, zero
#endif

/*------------------------------------------------------------------------------------------*\
    initialisieren des EMIF- Controllers mit den Werten aus prefill bzw default_urlader_config
\*------------------------------------------------------------------------------------------*/
1:
        li      t3, KSEG1(EMIF_BASE)            /*--- EMIF base address ---*/
        sub     t3, t3, s0                      /*--- offset für VLYNQ berechnen ---*/
        
        jal     get_urlader_config
        li      a0, CONFIG_SDRAM_BANK_OFF
        sw      v0, EMIF_SDRAM_CONIFG_OFF(t3)

        jal     get_urlader_config
        li      a0, CONFIG_SDRAM_REFRESH_OFF
        sw      v0, EMIF_SDRAM_REFR_OFF(t3)

        jal     get_urlader_config
        li      a0, CONFIG_SDRAM_TIMING_OFF
        sw      v0, EMIF_SDRAM_TIMING_OFF(t3)
     
        jal     get_urlader_config
        li      a0, CONFIG_ASYNC_WAIT_OFF
        sw      v0, EMIF_ASYNC_WAIT_OFF(t3)

        jal     get_urlader_config
        li      a0, CONFIG_ASYNC_BANK0
        sw      v0, EMIF_ASYNC_CS2_OFF(t3)      /*--- beim AR7 ist das der Flash (CS0) ---*/
 
        jal     get_urlader_config
        li      a0, CONFIG_ASYNC_BANK1
        sw      v0, EMIF_ASYNC_CS3_OFF(t3)

        jal     get_urlader_config
        li      a0, CONFIG_ASYNC_BANK2
        sw      v0, EMIF_ASYNC_CS4_OFF(t3)

        jal     get_urlader_config
        li      a0, CONFIG_ASYNC_BANK3
        sw      v0, EMIF_ASYNC_CS5_OFF(t3)

        jr      RA
        move    v0, zero

END ( platform_init )

/*------------------------------------------------------------------------------------------*\
    testen der Urlader- configuration und gg. setzen auf gueltige Werte 
    a0 - offset Configvariable
    v0 - return Inhalt der Configvariablen
\*------------------------------------------------------------------------------------------*/
#if defined (EEPROM)
START_SEGMENT
prefill_eeprom:
    .word  URLADER_CONFIG_VERSION
    .word  0x40000080, 0x00006021, 0x000003D5, 0x02215818
    .word  0x00500581, 0x10908700, 0x05A62D34, 0x05A62D36 
    .word  0x02000000, 0x00800000, 0x07735940, 0x08F0D180

DEFAULT_LEAF (get_urlader_config)
    /*--- hier gibt es noch keine Defaultconf, geplant ist die Defaultconf komplett hierhin zu kopieren ---*/
        la      t0, prefill_eeprom
        add     t0, t0, a0
        j       ra
        lw      v0, 0(t0)
#else /*--- #if defined(EEPROM) ---*/
DEFAULT_LEAF (get_urlader_config)
        la      t0, prefill
        lw      a1, 0(t0)                       /*--- laden der Version ---*/
        li      a2, URLADER_CONFIG_VERSION      /*--- wenn Version != 1, ist die Configuration ungültig ---*/
        bne     a2, a1, get_default_config      /*--- es werden Default-werte verwendet ---*/
        add     t0, t0, a0
        j       ra
        lw      v0, 0(t0)

get_default_config:
        la      t0, default_urlader_config
        la      t1, RAM_START
        sub     t0, t0, t1
        la      t1, END_FLASHFILE
        add     t0, t0, t1
        add     t0, t0, a0
        j       ra
        lw      v0, 0(t0)
#endif /*--- #else ---*/ /*--- #if defined(EEPROM) ---*/
END (get_urlader_config)

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
DEFAULT_LEAF( SysMemTest )
        move    RA, ra

        jal     BasicDataTest
        li      a0, EMIF_SDRAM_BASE
        bne     v0, zero, SMS_Err
		nop

        jal     RamAddressTest
        li      a1, 0x00040000          /*--- die ersten 256 kB werden getestet ---*/
        bne     v0, zero, SMS_Err
		nop

        jal     RamDataTest 
        li      a1, 0x00040000          /*--- die ersten 256 kB werden getestet ---*/
SMS_Err:        
	    jr	RA
	    nop
END( SysMemTest )

/*------------------------------------------------------------------------------------------*\
    a0 = base address of RAM for test
    Uses t0, t1, t2, t3, t4, t5, ra  and returns v0
\*------------------------------------------------------------------------------------------*/
DEFAULT_LEAF( BasicDataTest )
	.set	noreorder
        and     a0, ~3
        move    t0, a0
        KSEG1A( t0 )
        la      t1, patt
        li      t3, 13
        move    v0, zero
BDLP1:  lw      t4, 0(t1)
        sub     t3, t3, 1
        sw      t4, 0(t0)
        sw      t3, 4(t0)
        lw      t2, 0(t0)  
        xor     t2, t2, t4
        or      v0, v0, t2
BDER:   bne     t3, zero, BDLP1
        add     t1, t1, 4
    	jr      ra
        nop
END( BasicDataTest )

/*------------------------------------------------------------------------------------------*\
    a0 = base address of RAM for test
    a1 = Size in bytes of RAM for test
    Uses t0, t1, t2, t3, t4, t5, ra  and returns v0
\*------------------------------------------------------------------------------------------*/
DEFAULT_LEAF( RamAddressTest )

        .set    noreorder
        and     a0, ~3
        and     a1, ~3
	    move	t0, a0		/* start adr */
	    addu	t1, a0, a1	/* end adr */
        subu    t1, t1, 4

loop8:	sw	    t0, 0(t0)
	    bne	    t0, t1, loop8
	    addu    t0, t0, 4

/* Now read it back */
	    move	t0, a0		/* start adr */
	    move	v0, zero

loop9:	lw	    t2, 0(t0)
        xor     t2, t2, t0
        or      v0, v0, t2
	    bne	    t0, t1, loop9
	    addu	t0, t0, 4
	    jr      ra
        nop
END( RamAddressTest )

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if !defined(EEPROM)
SLEAF( printstr )
	move	a0, a1
	j       sio_puts	
	nop
END( printstr )

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
SLEAF( printstrnum )
	move	a0, a1
	move	a1, a2
	j	    sio_puts
	nop
END( printstrnum )

/*------------------------------------------------------------------------------------------*\
    wir kopieren den restlichen Code in den Ram und führen ihn dort aus
\*------------------------------------------------------------------------------------------*/
SLEAF( copy_to_ram )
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

        jr      ra
        nop
END( copy_to_ram )

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
    .globl addr_tab_urlader_config
addr_tab_urlader_config:
    .word   1                           /*--- versionsnummer ---*/
    .word   default_urlader_config
    .word   END_FLASHFILE
    .word   RAM_START

/*------------------------------------------------------------------------------------------*\
    diese Funktionen müssen im Flash an Adresse 0x9000500 stehen, der Kernelloader greift
    darauf zu
\*------------------------------------------------------------------------------------------*/
	.globl	_yamon_calls
    .org    0x0500
_yamon_calls:
    /* Shell table to support YAMON stuff */
    .word    _start         /* SHELL_VECTOR_ADDR + ILLEGAL_CALL */
	.word	 printstrnum    /* SHELL_VECTOR_ADDR + SHELL_FUNC_PRINT_COUNT_CODE * 16 */
	.word	 _start         /* SHELL_VECTOR_ADDR + ILLEGAL_CALL */
	.word	 _start         /* SHELL_VECTOR_ADDR + ILLEGAL_CALL */
	.word	 _start         /* SHELL_VECTOR_ADDR + ILLEGAL_CALL */
	.word	 _start         /* SHELL_VECTOR_ADDR + ILLEGAL_CALL */
	.word	 _start         /* SHELL_VECTOR_ADDR + ILLEGAL_CALL */
	.word	 _start         /* SHELL_VECTOR_ADDR + ILLEGAL_CALL */
	.word	 ExitCall       /* SHELL_VECTOR_ADDR + SHELL_FUNC_EXIT_CODE * 16 */
	.word	 _start         /* SHELL_VECTOR_ADDR + ILLEGAL_CALL */
	.word	 _start         /* SHELL_VECTOR_ADDR + ILLEGAL_CALL */
	.word	 _start         /* SHELL_VECTOR_ADDR + SHELL_FUNC_FLUSH_CODE * 16 */
	.word	 _start         /* SHELL_VECTOR_ADDR + ILLEGAL_CALL */
	.word	 printstr       /* SHELL_VECTOR_ADDR + SHELL_FUNC_PRINT_CODE * 16 */ 
	.word	 _start         /* SHELL_VECTOR_ADDR + SHELL_FUNC_REGISTER_CPU_ISR_CODE * 16 */
	.word	 _start         /* SHELL_VECTOR_ADDR + SHELL_FUNC_DEREGISTER_CPU_ISR_CODE * 16 */
	.word	 _start         /* SHELL_VECTOR_ADDR + SHELL_FUNC_REGISTER_IC_ISR_CODE * 16 */
	.word	 _start         /* SHELL_VECTOR_ADDR + SHELL_FUNC_DEREGISTER_IC_ISR_CODE * 16 */
	.word	 _start         /* SHELL_VECTOR_ADDR + SHELL_FUNC_REGISTER_ESR_CODE * 16 */
	.word	 _start         /* SHELL_VECTOR_ADDR + SHELL_FUNC_DEREGISTER_ESR_CODE * 16 */
	.word	 _start         /* SHELL_VECTOR_ADDR + SHELL_FUNC_GETCHAR_CODE * 16  */
	.word	 _start         /* SHELL_VECTOR_ADDR + SHELL_FUNC_SYSCON_READ_CODE * 16 */
	.word    _start         /* SHELL_VECTOR_ADDR + SHELL_FUNC_IO_WRITE_CODE * 16 */
	.word    _start         /* SHELL_VECTOR_ADDR + SHELL_FUNC_IO_READ_CODE * 16 */
	.word    _start         /* SHELL_VECTOR_ADDR + SHELL_FUNC_IO_CTRL_CODE * 16  */
	.word    0xffffffff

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
#endif /*--- #if !defined(EEPROM) ---*/

/*------------------------------------------------------------------------------------------*\
    a0 = base address of RAM for test
    a1 = Size in bytes of RAM for test
    Uses t0, t1, t2, t3, t4, t5, t6, ra  and returns v0
\*------------------------------------------------------------------------------------------*/
#ifdef TEST_URLADER
    /*--- wir übergeben eine Struktur in v0 (start, len, pattern, orginal_pattern) ---*/
DEFAULT_LEAF( RamDataTest ) 

        .set    noreorder
#ifdef NDEBUG
        move    v1, a0
        lw      a0, 0(v1)
        lw      a1, 4(v1)
#else
        move    v1, v0              /*--- kopiere die Adresse der struktur ---*/
        lw      a0, 0(v1)           /*--- start in a0 speichern ---*/
        lw      a1, 4(v1)           /*--- len in a1 speichern ---*/
#endif

        and     a0, ~3
        and     a1, ~3
        move    t6, zero
        move    v0, zero

DDTlo:  move    t0, a0              /*--- t0 zu testende Speicherzelle ---*/ 
        addu    t1, a0, a1          /*--- t1 Endadresse ---*/
        subu    t1, t1, 4
        li      t3, 13              /*--- t3 index für pattern ---*/

RDTl2:  la      t2, patt            /*--- t2 adresse patten ---*/           
        addu    t2, t2, t6
                            /*--- den Speicher voll Pattern schreiben ---*/
RDTl1:	lw      t4, 0(t2)           /*--- t4 tmp- Register ---*/
        sub     t3, t3, 1
        sw	    t4, 0(t0)
	    beq	    t0, t1, RDTc1
	    addu    t0, t0, 4
        bne     t3, zero, RDTl1
        addu    t2, t2, 4
        b       RDTl2
        li      t3, 13

RDTc1:  move    t0, a0
        addu    t1, a0, a1
        li      t3, 13

RDTl4:  la      t2, patt
        addu    t2, t2, t6          /*--- die Pattern eins weiter schieben ---*/
                            /*--- den Speicher mit Pattern vergleichen ---*/
RDTl3:	lw      t4, 0(t2)
        lw	    t5, 0(t0)
        sub     t3, t3, 1
	    addu    t0, t0, 4
        xor     t4, t4, t5
	    beq	    t0, t1, RDTc2
        nop
        beq     t4, zero, 1f        
        nop
        sub     t0, t0, 4           /*--- die Adresse korrigieren ---*/
        sw      t0, 0(v1)           /*--- die Addresse des Fehlers zurückgeben ---*/ 
        sw      t1, 4(v1)
        lw      a3, 0(t2)           /*--- orginal Pattern laden ---*/
        sw      a3, 12(v1)
        lw      a3, 0(t0)           /*--- Pattern aus Speicher laden ---*/
        sw      a3, 8(v1)
        move    v0, v1
        jr      ra
        li      v0, 1
    
1:
        bne     t3, zero, RDTl3
        addu    t2, t2, 4
        b       RDTl4
        li      t3, 13

RDTc2:  bne     v0, zero, RDTe1
        addu    t6, t6, 4 
        li      t0, (13*4)
        blt     t6, t0,DDTlo
        nop
RDTe1:  beq     v0, zero, RDTe2
        nop
RDTe2:  sw      v0, 0(v1)           /*--- alle Rückgabewerte zu null setzen ---*/
        sw      v0, 4(v1)
        sw      v0, 8(v1)
        sw      v0, 12(v1)
        jr      ra
        move    v0, v1
END( RamDataTest )

#else /*--- #ifdef TEST_URLADER ---*/
/*------------------------------------------------------------------------------------------*\
 * wir laufen 13 mal durch den RAM und schreiben hintereinander 13 verschiedene Pattern in
 * den RAM. Die 13 Durchläufe stellen sicher, dass wir an jede Adresse jedes Pattern geschrieben
 * haben
\*------------------------------------------------------------------------------------------*/
DEFAULT_LEAF( RamDataTest ) 

        .set    noreorder
	    la	    t0, 1f              /*--- wir wollen den Code im Cache laufen lassen ---*/
        KSEG0A (t0) 
        j	    t0 
        nop
1:
        and     a0, ~3              /*--- start ---*/
        and     a1, ~3              /*--- len ---*/
        move    t6, zero            /*--- t6 ist index der pattern ---*/
        move    v0, zero

DDTlo:  move    t0, a0              /*--- t0 = startaddress ---*/
        addu    t1, a0, a1          /*--- t1 = endaddress ---*/
        subu    t1, t1, 4
        li      t3, 13              /*--- t3 = Anzahl der Durchlaeufe ---*/

RDTl2:  la      t2, patt            /*--- adresse pattern laden ---*/
        addu    t2, t2, t6          /*--- addresse des pattern berechnen ---*/

RDTl1:	lw      t4, 0(t2)           /*--- pattern in t4 laden ---*/
        sub     t3, t3, 1           /*--- einen Durchlauf weniger ---*/
        sw	    t4, 0(t0)           /*--- pattern in den RAM schreiben ---*/
	    beq	    t0, t1, RDTc1       /*--- ende erreicht ? ---*/
	    addu    t0, t0, 4           /*--- RAM-adresse weiter zählen ---*/
        bne     t3, zero, RDTl1     /*--- haben wir 13 Durchläufe ? ---*/
        addu    t2, t2, 4           /*--- nächstes pattern ---*/
        b       RDTl2               /*--- wir haben 13 Durchläufe und fangen bei RDTl2 mit pattern von vorn an ---*/
        li      t3, 13
                                    /*--- nun alles überprüfen ---*/
RDTc1:  move    t0, a0              /*--- t0 = startadresse ---*/
        addu    t1, a0, a1          /*--- t1 = endadresse ---*/
        li      t3, 13              /*--- t3 = Anzahl der Durchläufe ---*/

RDTl4:  la      t2, patt            /*--- adresse pattern laden ---*/
        addu    t2, t2, t6          /*--- adresse pattern berechnen ---*/

RDTl3:	lw      t4, 0(t2)           /*--- pattern laden ---*/
        lw	    t5, 0(t0)           /*--- RAM laden ---*/
        sub     t3, t3, 1
	    addu    t0, t0, 4           /*--- nächste Adresse ---*/
        xor     t4, t4, t5          /*--- vergleichen ---*/
	    beq	    t0, t1, RDTc2       /*--- ende erreicht ? ---*/
        or      v0, v0, t4          /*--- Fehler in v0 merken ---*/
        beq     t4, zero, 1f        /*--- kein Fehler aufgetreten ---*/
        nop
        move    a3, t0              /*--- die fehlerhafte Adresse abspeichern ---*/
1:
        bne     t3, zero, RDTl3     /*--- 13 Durchläufe ? ---*/
        addu    t2, t2, 4           /*--- nächstes Pattern ---*/
        b       RDTl4               /*--- 13 Durchläufe Pattern neu setzen ---*/
        li      t3, 13              /*--- Durchläufe neu initialisieren ---*/

RDTc2:  bne     v0, zero, RDTe1     /*--- ist Fehler aufgetreten ? ---*/
        addu    t6, t6, 4           /*--- Patternindex um 4 verschieben ---*/
        li      t0, (13*4)          /*--- insgesamt 13 Durchläufe ? ---*/
        blt     t6, t0,DDTlo        /*--- nein - nächster Durchlauf mit neuem Patternindex ---*/
        nop
RDTe1:  beq     v0, zero, RDTe2     /*--- ist in v0 ein Wert ---*/
        sub     a3, a3, 4           /*--- Adresse korrigieren ---*/
        move    v0, a3              /*--- die fehlerhafte Addresse in v0 zurückliefern ---*/
RDTe2:  jr      ra
        nop
END( RamDataTest )

#endif /*--- #else ---*/ /*--- #ifdef TEST_URLADER ---*/
    
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
patt:	.word	0x55555555,0xaaaaaaaa,0x33333333,0xcccccccc
	    .word   0x0f0f0f0f,0xf0f0f0f0,0x00ff00ff,0xff00ff00
        .word   0x0000ffff,0xffff0000,0x00000000,0xffffffff
        .word   0x00000000,0x55555555,0xaaaaaaaa,0x33333333
        .word   0xcccccccc,0x0f0f0f0f,0xf0f0f0f0,0x00ff00ff
        .word   0xff00ff00,0x0000ffff,0xffff0000,0x00000000
        .word   0xffffffff

/*------------------------------------------------------------------------------------------*\
    bis hier gehen die Funktionen, die unbedingt im Flash stehen müssen
\*------------------------------------------------------------------------------------------*/
