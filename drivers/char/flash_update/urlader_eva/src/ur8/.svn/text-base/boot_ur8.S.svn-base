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

        /*--- sw      zero, 0(t0) ---*/                     /*--- alle Module in den RESET setzen ---*/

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

#if 0   /*--- test für HW LEDs einschalten ---*/
        la      v0, 0xA8611600              /*--- disable Reset ---*/
        lw      a0, 0(v0)
        li      a1, (1<<6)
        or      a0, a0, a1
        sw      a0, 0(v0)

        la      v0, 0xA8610900              /*--- enable GPIO ---*/
        lw      a0, 0xc(v0)                 /*--- GPIO-Enable ---*/
        li      a2, ((1<<1)+(1<<9)+(1<<17)+(1<<27)+(1<<28)+(1<<21)+(1<<22))
        or      a0, a0, a2
        sw      a0, 0xc(v0)
        sw      a0, 0x4(v0)                 /*--- leds aus ---*/

        lw      a0, 0x4c(v0)                /*--- enable GPIO2 ---*/
        li      a2, ((1<<0)+(1<<3)+(1<<4))
        or      a0, a0, a2
        sw      a0, 0x4c(v0)
        sw      a0, 0x44(v0)                /*--- leds aus ---*/

        lw      a0, 0x8(v0)
        li      a1, ~((1<<1)+(1<<9)+(1<<17)+(1<<27)+(1<<28)+(1<<21)+(1<<22))
        and     a0, a0, a1
        sw      a0, 0x8(v0)
        lw      a0, 0x48(v0)
        li      a1, ~((1<<0)+(1<<3)+(1<<4))
        and     a0, a0, a1
        sw      a0, 0x48(v0)

        la      v0, 0xa8610900              /*--- LED1 ein ---*/
        lw      a0, 0x4(v0)
        li      a1, ~(1<<1)
        and     a0, a0, a1
        sw      a0, 0x4(v0)
#endif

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

#if defined(NDEBUG) 
        /*--- wenn wir beim Debuggen sind, dürfen wir keine Daten kopieren ---*/
        la      v0, copy_to_ram
        jal     v0
        nop
#endif /*--- #if defined(NDEBUG) ---*/ 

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
    platform_init is used to initialize the device base memory and memory controller

    Returns v0=0 for OK, and v1 as amount of SDRAM found
\*------------------------------------------------------------------------------------------*/
asm_delay:
        bne     t4, zero, asm_delay
        addi    t4, t4, -1
        jr      ra
        nop
    
DEFAULT_LEAF( platform_init )                   /*--- nur die MIPS-PLL wird eingeschaltet ---*/
	.set	noreorder
        move    RA, ra                          /*--- sichern der Rücksprungadresse ---*/

        /*--- wir setzen den Muliplikator in Abhängigkeit vom Systemteiler ---*/
        la      t1, KSEG1(DEV_CONFIG_BASE)      /*--- BootCFG lesen ---*/
        lw      a0, BOOTCR(t1)
        srl     a0, a0, 24                      /*--- 24bit nach unten schiften ---*/
        li      a1, 3                           /*--- Maske CLK_RATIO ---*/
        and     t7, a0, a1
        li      a0, 1                           /*--- 1 - Systemfrequency=MIPS/2 ---*/
        bne     t7, a0, 1f
        li      a2, (PLL_NO_BYPASS_MASK + 0xE)  /*--- 24MHz * 15 = 360MHz MIPS /3 -> 120MHz System ---*/
        li      a2, (PLL_NO_BYPASS_MASK + 0xD)  /*--- 24MHz * 14 = 336MHz MIPS /2 -> 168MHz System ---*/
1:
        la      t1, KSEG1(UR8_CLOCK_BASE)       /*--- t1 darf nicht veraendert werden ---*/
        la      t0, asm_delay
        lw      a0, CLK_PLL1_OFF(t1)
        la      a1, ~(0xFF)                     /*--- zuerst mult+prediv löschen ---*/
        and     a1, a0, a1
        or      a0, a1, a2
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

        /*--- set SYSTEM_PLL ---*/
        lw      a0, CLK_PLL2_OFF(t1)
        la      a1, ~(0xFF)                     /*--- zuerst mult+prediv löschen ---*/
        and     a1, a0, a1
        li      a0, (PLL_NO_BYPASS_MASK + 0x38) /*--- wir setzen mult+prediv neu prediv=1 mult=24 ---*/ 
        or      a0, a0, a1
        sw      a0, CLK_PLL2_OFF(t1)
        jalr    t0  /*--- asm_delay ---*/       /*--- Assume fastest MIPS freq of 400Mhz; nclks = (128*400)/24 = 2134 ---*/
        li      t4, 2134	                    /*--- Wait a minimum of 128 ref clock cycles ---*/
        ori     a0, PLL_UNRESET_MASK
        sw      a0, CLK_PLL2_OFF(t1)
        li      t4, 266667	                    /*--- Wait a minimum of 128 ref clock cycles ---*/
        jalr    t0  /*--- asm_delay ---*/       /*--- Assume fastest MIPS freq of 400Mhz; nclks = (128*400)/24 = 2134 ---*/
        nop
        and     a0, ~PLL_EXT_BYPASS_MASK
        sw      a0, CLK_PLL2_OFF(t1)

        la      t0, KSEG1(DEV_CONFIG_BASE)      /*--- async -> SystemPLL = PLL2 ---*/
        lw      a0, BOOTCR(t0)
        la      a1, ~(1<<26)
        and     a0, a0, a1
        beq     a0, zero, 1f                    /*--- wenn syncron ---*/
        nop     
                                                /*--- asyncron ---*/
        lw      a0, CLK_CLOCK_CFG_OFF(t1)
        la      a1, ~(1<<23)                    /*--- set SystemPLL = PLL2 ---*/
        and     a0, a0, a1
        sw      a0, CLK_CLOCK_CFG_OFF(t1)

1:                                              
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
        la      t3, KSEG1(EMIF_BASE)            /*--- EMIF base address ---*/
        
        jal     get_urlader_config
        li      a0, CONFIG_SDRAM_BANK_OFF
#if 1
        sw      v0, EMIF_SDRAM_CONIFG_OFF(t3)
#else
        li      a0, 1                           /*--- 1 - Systemfrequency=MIPS/2 ---*/
        bne     t7, a0, 1f
        /*--- nop ---*/
        li      v0, 0x21
        la      v0, 0x2021                      /*--- use CL3 ---*/
1:      sw      v0, EMIF_SDRAM_CONIFG_OFF(t3)
#endif

        jal     get_urlader_config
        li      a0, CONFIG_SDRAM_REFRESH_OFF
#if 1
        sw      v0, EMIF_SDRAM_REFR_OFF(t3)
#else
        li      a0, 1                           /*--- 1 - Systemfrequency=MIPS/2 ---*/
        bne     t7, a0, 1f
        nop
        la      v0, 0x51E                       /*--- Refresh ---*/
1:      sw      v0, EMIF_SDRAM_REFR_OFF(t3)
#endif

        jal     get_urlader_config
        li      a0, CONFIG_SDRAM_TIMING_OFF
#if 1
        sw      v0, EMIF_SDRAM_TIMING_OFF(t3)
#else
        la      v0, 0x1114616
        li      a0, 1                           /*--- 1 - Systemfrequency=MIPS/2 ---*/
        bne     t7, a0, 1f
        nop
        la      v0, 0x2225919
1:      sw      v0, EMIF_SDRAM_TIMING_OFF(t3)
#endif
     
        jal     get_urlader_config
        li      a0, CONFIG_ASYNC_WAIT_OFF
        sw      v0, EMIF_ASYNC_WAIT_OFF(t3)

        jal     get_urlader_config
        li      a0, CONFIG_ASYNC_BANK0
#if 1
        sw      v0, EMIF_ASYNC_CS2_OFF(t3)      /*--- beim AR7 ist das der Flash (CS0) ---*/
#else
        li      a0, 1                           /*--- 1 - Systemfrequency=MIPS/2 ---*/
        bne     t7, a0, 1f
        nop
        la      v0, 0x10530401 
1:      sw      v0, EMIF_ASYNC_CS2_OFF(t3)      /*--- beim AR7 ist das der Flash (CS0) ---*/
#endif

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
DEFAULT_LEAF (get_urlader_config)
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

    /*--- .org    0x0E00 ---*/  /*--- URLADER_CONFIG_II_SIZE ist variabel (doppelt so gross ---*/

/*------------------------------------------------------------------------------------------*\
    wir kopieren den restlichen Code in den Ram und führen ihn dort aus
\*------------------------------------------------------------------------------------------*/
SLEAF( copy_to_ram )
        move    RA, ra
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

/*------------------------------------------------------------------------------------------*\
    a0 = base address of RAM for test
    a1 = Size in bytes of RAM for test
    Uses t0, t1, t2, t3, t4, t5, t6, ra  and returns v0
\*------------------------------------------------------------------------------------------*/
#if defined(USE_SPI)
DEFAULT_LEAF( RamDataTest ) 
        jr      ra
        nop
END( RamDataTest )
    
#else /*--- #if defined(USE_SPI) ---*/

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

DEFAULT_LEAF( RamDataTest ) 

        .set    noreorder
	    la	    t0, 1f              /*--- wir wollen den Code im Cache laufen lassen ---*/
        KSEG0A (t0) 
        j	    t0 
        nop
1:
        and     a0, ~3
        and     a1, ~3
        move    t6, zero
        move    v0, zero

DDTlo:  move    t0, a0
        addu    t1, a0, a1
        subu    t1, t1, 4
        li      t3, 13

RDTl2:  la      t2, patt
        addu    t2, t2, t6

RDTl1:	lw      t4, 0(t2)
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
        addu    t2, t2, t6

RDTl3:	lw      t4, 0(t2)
        lw	    t5, 0(t0)
        sub     t3, t3, 1
	    addu    t0, t0, 4
        xor     t4, t4, t5
	    beq	    t0, t1, RDTc2
        or      v0, v0, t4
        beq     t4, zero, 1f        
        nop
        move    a3, t0              /*--- die fehlerhafte Adresse abspeichern ---*/
1:
        bne     t3, zero, RDTl3
        addu    t2, t2, 4
        b       RDTl4
        li      t3, 13

RDTc2:  bne     v0, zero, RDTe1
        li      t0, (1*4)
        blt     t6, t0,DDTlo
        addu    t6, t6, 4 
        beq     a2, zero, RDTe1
        li      t0, (13*4)
        blt     t6, t0,DDTlo
        nop
RDTe1:  beq     v0, zero, RDTe2
        sub     a3, a3, 4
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
#endif

#if defined(USE_SPI)
/*------------------------------------------------------------------------------------------*\
 * SPI- Funktionen
 * zuerst muss spi_init aufgerufen werden - s7 - s5 wird initialisiert!
\*------------------------------------------------------------------------------------------*/
spi_init:
        la      s7, KSEG1(UR8_SPI_BASE)
        la      s0, (SPI_CLK_EN + 2)        /*--- enable SPI_CLK + divide CLK by 3 ---*/
        sw      s0, SPI_CLK_OFF(s7)
        jr      ra
        nop

/*------------------------------------------------------------------------------------------*\
 * a0 = address to read
\*------------------------------------------------------------------------------------------*/
spi_read_word:
        li    v0, 1
2:
        lui     s0, 0x300                               /*--- Flash_cmd read-Data ---*/
        sll     a0, a0, 8                       /*--- das MSB ausmaskieren ---*/
        srl     a0, a0, 8                       /*--- das MSB ausmaskieren ---*/
        add     s0, s0, a0                              /*--- read-Data ---*/
        sw      s0, SPI_DATA_OFF(s7)                    /*--- write DATA ---*/

spi_read:
        la      s0, (SPI_USE_CS0+SPI_WORD_LEN_32+SPI_CMD_READ)       /*--- read-Command ---*/
        addi    s0, s0, 1                               /*--- Framelen = 1 ---*/
        sw      s0, SPI_CMD_OFF(s7)                     /*--- write CMD ---*/

        li      k0, 3                                   /*--- mask for busy & word_complete ---*/
        li      k1, 2                                   /*--- word_complete ---*/
1:
        lw      s0, SPI_STAT_OFF(s7)
        and     s0, s0, k0
        bne     s0, k1, 1b
        nop
        addi    v0, v0, (-1)
        beq     v0, zero, 2b
        nop

        lw      v0, SPI_DATA_OFF(s7)                    /*--- read word ---*/
        jr      ra
        nop
#endif /*--- #if defined(USE_SPI) ---*/
        
/*------------------------------------------------------------------------------------------*\
    bis hier gehen die Funktionen, die unbedingt im Flash stehen müssen
\*------------------------------------------------------------------------------------------*/
