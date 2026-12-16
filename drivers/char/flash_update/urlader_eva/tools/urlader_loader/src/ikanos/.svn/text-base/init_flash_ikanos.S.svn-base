#include "mips.h"
#include "gdb_stub.h"
#include "hw.h"

#ifdef MIPS32SIM
#define MIPS32_IN     .set mips3
#define MIPS32_OUT    .set mips0
#else
#define MIPS32_IN
#define MIPS32_OUT
#endif

#define RA      t9	

/*------------------------------------------------------------------------------------------*\
 * wir sichern zuerst alle Register, initialisieren unseren Databereich, Stack usw.
 * und flashen anschliessend den Urlader in main_flash
 * bevor wir zurückkehren restaurieren wir wieder alle Register
\*------------------------------------------------------------------------------------------*/
LEAF( flash_entry )                     
	.comm ReturnFrame,32*4              /*--- 32- Dwords Speicher für die Register ---*/

	.set	noreorder                   /*--- a0 = unsigned int *pconfig, a1 = unsigned char *pDatabuffer ---*/
	    la	    v0, ReturnFrame
        sw	    $0, (0*4)(v0)
	.set noat
        sw	    $1, (1*4)(v0)
	.set at
        sw	    $2, (2*4)(v0)
        sw	    $3, (3*4)(v0)
        sw	    $4, (4*4)(v0)
        sw	    $5, (5*4)(v0)
        sw	    $6, (6*4)(v0)
        sw	    $7, (7*4)(v0)
        sw	    $8, (8*4)(v0)
        sw	    $9, (9*4)(v0)
        sw	    $10, (10*4)(v0)
        sw	    $11, (11*4)(v0)
        sw	    $12, (12*4)(v0)
        sw	    $13, (13*4)(v0)
        sw	    $14, (14*4)(v0)
        sw	    $15, (15*4)(v0)
        sw	    $16, (16*4)(v0)
        sw	    $17, (17*4)(v0)
        sw	    $18, (18*4)(v0)
        sw	    $19, (19*4)(v0)
        sw	    $20, (20*4)(v0)
        sw	    $21, (21*4)(v0)
        sw	    $22, (22*4)(v0)
        sw	    $23, (23*4)(v0)
        sw	    $24, (24*4)(v0)
        sw	    $25, (25*4)(v0)
        sw	    $26, (26*4)(v0)
        sw	    $27, (27*4)(v0)
        sw	    $28, (28*4)(v0)
        sw	    $29, (29*4)(v0)
        sw	    $30, (30*4)(v0)
        sw	    $31, (31*4)(v0)

    /*------------------------------------------------------------------------------------------*\
     * wir initialisieren gleich unseren Datenbereich und den Stack
    \*------------------------------------------------------------------------------------------*/

        la	    sp, _freemem_load       /*--- Setup sp (at top of memory) ---*/
        li	    t0, SYS_STACK_SIZE
        addu    sp, t0

        la	    gp, _gp_load            /*--- Setup gp ---*/

IDATAD:
        la      t0, sbss_load           /*--- clear bss & co ---*/
        la      t1, ebss_load
IBSSL:  beq     t0, t1, IBSSD
        addu    t0, t0, 1
        b       IBSSL
        sb      zero, -1(t0)
IBSSD:
        li	    t0, 4*4
        subu	sp, t0	

        la      t0, setup_vectors       /*--- die exceptionvectoren kopieren ---*/
        jal     t0
        nop
        
        la      t0, main_flash          /*--- int main_flash(unsigned int *pconfig, unsigned char *pDatabuffer) ---*/
        jal     t0
	    nop
     
        .globl    ExitCall              /*--- wir sind fertig, alles restaurieren ---*/
ExitCall:
        la	t0, ReturnFrame
	.set	noat
        lw      $1, (1*4)(t0)    /* AT */
	.set at

        /*--- lw      $2, (2*4)(t0)  skip v0 restore ---*/ /*--- wir haben einen Rückgabewert ---*/
        lw      $3, (3*4)(t0)
        lw      $4, (4*4)(t0)
        lw      $5, (5*4)(t0)
        lw      $6, (6*4)(t0)
        lw      $7, (7*4)(t0)
        lw      $9, (9*4)(t0)
        lw      $10, (10*4)(t0)
        lw      $11, (11*4)(t0)
        lw      $12, (12*4)(t0)
        lw      $13, (13*4)(t0)
        lw      $14, (14*4)(t0)
        lw      $15, (15*4)(t0)
        lw      $16, (16*4)(t0)
        lw      $17, (17*4)(t0)
        lw      $18, (18*4)(t0)
        lw      $19, (19*4)(t0)
        lw      $20, (20*4)(t0)
        lw      $21, (21*4)(t0)
        lw      $22, (22*4)(t0)
        lw      $23, (23*4)(t0)
        lw      $24, (24*4)(t0)
        lw      $25, (25*4)(t0)
        lw      $26, (26*4)(t0)
        lw      $27, (27*4)(t0)
        lw      $28, (28*4)(t0)
        lw      $29, (29*4)(t0)
        lw      $30, (30*4)(t0)
        lw      $31, (31*4)(t0)
        lw      $8, (8*4)(t0)
	    jr	    ra
	    nop
END( flash_entry )

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/

/*------------------------------------------------------------------------------------------*\
    falls doch mal ein Interrupt aufgerufen wird, sollte niemals vorkommen
    wird der Interrupt ausgeschaltet und weitergemacht
\*------------------------------------------------------------------------------------------*/
interrupt:		
    MFC0(   k0, C0_STATUS)
    srl	    k0, 1
    sll	    k0, 1		
    MTC0(	k0, C0_STATUS)
    eret     
    nop


/*------------------------------------------------------------------------------------------*\
	This code is copied to the various ram exception vector locations (4 words are copied)
\*------------------------------------------------------------------------------------------*/
ram_exception_jump:
	    la	    k0, exception_entry
    	jr  	k0
    	nop
    	nop                         /*--- If LA is 2 instructions  this is not needed ---*/

/*------------------------------------------------------------------------------------------*\
    t4 location of new vector, copy 4 words of exception handler there
\*------------------------------------------------------------------------------------------*/
copy_vector_interrupt:              /*--- ein kleiner Hack der Exception-Vector zeigt nicht auf exception_entry ---*/
        la      t0, _exception      /*--- wir laden eine andere Adresse und fahren dann mit der alten Fnk. fort ---*/
        la      t3, 1f
        j       t3
        nop

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
_exception:
        mfc0    k0, C0_CAUSE 
        and	    k0, C0_CAUSE_CODE_MSK
        srl	    k0, C0_CAUSE_CODE_SHF
        subu	k0, C0_CAUSE_CODE_INT
        beq	    k0, zero, interrupt
        nop
        la	    k0, exception_entry
        jr	    k0
        nop

/*------------------------------------------------------------------------------------------*\
 *  Copy ram_exception_jump code to exception vector location
\*------------------------------------------------------------------------------------------*/
LEAF( copy_vector )     

	    /* Calc addresses */
	    KSEG0A(t4)			            /*--- Destination ---*/
	    la	    t0, ram_exception_jump  /*--- Source ---*/
1:	    addu	t1, t0, 4*4             /*--- copy 4 words ---*/

CVLP1:                              /*--- Install new instruction ---*/
	    lw	v0, 0(t0)
	    sw	v0, 0(t4)

        /*------------------------------------------------------------------------------------------*\
         *  Whenever an instruction has been stored to KSEG1, we must make sure the instruction has 
         *  been flushed to physical memory and invalidate the corresponding I-Cache line.
        \*------------------------------------------------------------------------------------------*/
    
            MIPS32_IN
	    cache   DCACHE_ADDR_HIT_WRITEBACK, 0(t4)  
            MIPS32_OUT
	    sync
            MIPS32_IN
	    cache	ICACHE_ADDR_HIT_INVALIDATE, 0(t4)  
            MIPS32_OUT
	
	    /* Loop */
	    add	t0, 4
	    bne	t0, t1, CVLP1
	    add	t4, 4

	    jr	ra
	    nop

END( copy_vector ) 
    
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
LEAF( setup_vectors )
        /*--- hier noch die Exceptionvektoren aufsetzen ---*/
        /*--- hier werden zu Fuss die Funktionen für die Vektoren geschrieben ---*/
        move    RA, ra

        la      t4, 0xB91F0000      /*--- TLB- Refill ---*/
        la      a2, copy_vector
        jal     a2
        nop

        la      t4, 0xB91F0180      /*--- TLB- Refill-Exception, Interrupt, Other ---*/
        la      a2, copy_vector
        jal     a2
        nop

        la      t4, 0xB91F0200      /*--- Interrupt- Exception ---*/
        la      a2, copy_vector_interrupt
        jal     a2
        nop
        
	    jr	RA
        nop
        
END( setup_vectors )

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
SLEAF( sys_get_cp0_regs )
    .align 1
	.set noat
        MFC0 (  t5, C0_STATUS)
        sw	    t5, (GDB_FR_STATUS)(t4)
        sw	    t5, (GDB_FR_CP0_REG12)(t4)

        MFC0 (  t5, C0_BADVADDR )
        sw	    t5, (GDB_FR_BADVADDR)(t4)
        sw	    t5, (GDB_FR_CP0_REG8)(t4)	
	
        MFC0 (  t5, C0_CAUSE )
        sw	    t5, (GDB_FR_CAUSE)(t4)
        sw	    t5, (GDB_FR_CP0_REG13)(t4)

        MFC0 (  t5, C0_EPC )
        sw	    t5, (GDB_FR_EPC)(t4)
        sw	    t5, (GDB_FR_CP0_REG14)(t4)
	
        mflo	t5
        sw	    t5, (GDB_FR_LO)(t4)

        mfhi	t5
        sw	    t5, (GDB_FR_HI)(t4)		

        MFC0 (  t5, C0_INDEX )
        sw	    t5, (GDB_FR_CP0_INDEX)(t4)

        MFC0 (  t5, C0_RANDOM )
        sw	    t5, (GDB_FR_CP0_RANDOM)(t4)

        MFC0 (  t5, C0_ENTRYLO0 )
        sw	    t5, (GDB_FR_CP0_ENTRYLO0)(t4)
		
        MFC0(   t5, C0_ENTRYLO1 )
        sw	    t5, (GDB_FR_CP0_ENTRYLO1)(t4)

        MFC0 (  t5, C0_CONTEXT )
        sw	    t5, (GDB_FR_CP0_CONTEXT)(t4)

        MFC0 (  t5, C0_PAGEMASK )
        sw	    t5, (GDB_FR_CP0_PAGEMASK)(t4)

        MFC0 (  t5, C0_WIRED )
        sw	    t5, (GDB_FR_CP0_WIRED)(t4)

/*	MFC0 (  t5, C0_COUNT ) 
        sw	    t5, (GDB_FR_CP0_REG9)(t4)  */ /* do not store count register */

        MFC0 (  t5, C0_ENTRYHI )
        sw	    t5, (GDB_FR_CP0_ENTRYHI)(t4)

/*	MFC0 (  t5, C0_COMPARE )
        sw	    t5, (GDB_FR_CP0_REG11)(t4)  */ /* do not store compare register */

        MFC0 (  t5, C0_PRID )
        sw	    t5, (GDB_FR_CP0_PRID)(t4)

        MFC0 (  t5, C0_ERROREPC )
        sw	    t5, (GDB_FR_CP0_ERROREPC)(t4)

        MFC0 (  t5, C0_CONFIG )
        sw	    t5, (GDB_FR_CP0_CONFIG)(t4)

        MFC0 (  t5, C0_WATCHLO )
        sw	    t5, (GDB_FR_CP0_WATCHLO)(t4)

        MFC0 (  t5, C0_WATCHHI )
        sw	    t5, (GDB_FR_CP0_WATCHHI)(t4)

	/* TBD : reg7 and frame_ptr in GDB structure */
	.set at
        jr      ra
        nop

END( sys_get_cp0_regs )

/*------------------------------------------------------------------------------------------*\
	*** first: Store context ***
\*------------------------------------------------------------------------------------------*/
SLEAF( exception_entry )

        la	k1,   sys_gdb_regs          /*--- reservierter Speicher fuer Register ---*/
        sw	$0,   (GDB_FR_REG0)(k1)
	.set noat
        sw	$1,   (GDB_FR_REG1)(k1)
	.set at
        sw	$2,   (GDB_FR_REG2)(k1)
        sw	$3,   (GDB_FR_REG3)(k1)
        sw	$4,   (GDB_FR_REG4)(k1)
        sw	$5,   (GDB_FR_REG5)(k1)
        sw	$6,   (GDB_FR_REG6)(k1)
        sw	$7,   (GDB_FR_REG7)(k1)
        sw	$8,   (GDB_FR_REG8)(k1)
        sw	$9,   (GDB_FR_REG9)(k1)
        sw	$10,  (GDB_FR_REG10)(k1)
        sw	$11,  (GDB_FR_REG11)(k1)
        sw	$12,  (GDB_FR_REG12)(k1)
        sw	$13,  (GDB_FR_REG13)(k1)
        sw	$14,  (GDB_FR_REG14)(k1)
        sw	$15,  (GDB_FR_REG15)(k1)
        sw	$16,  (GDB_FR_REG16)(k1)
        sw	$17,  (GDB_FR_REG17)(k1)
        sw	$18,  (GDB_FR_REG18)(k1)
        sw	$19,  (GDB_FR_REG19)(k1)
        sw	$20,  (GDB_FR_REG20)(k1)
        sw	$21,  (GDB_FR_REG21)(k1)
        sw	$22,  (GDB_FR_REG22)(k1)
        sw	$23,  (GDB_FR_REG23)(k1)
        sw	$24,  (GDB_FR_REG24)(k1)
        sw	$25,  (GDB_FR_REG25)(k1)
	/* Not k0 and k1 = $26, $27 */
        sw	$28,  (GDB_FR_REG28)(k1)
        sw	$29,  (GDB_FR_REG29)(k1)    /*--- stackpointer ---*/
        sw	$30,  (GDB_FR_REG30)(k1)
        sw	$31,  (GDB_FR_REG31)(k1)

        move	t4, k1                  /*--- Fetch CP0 regs ---*/
        jal	    sys_get_cp0_regs
        nop
	
    /*----------------------------------------------------------------------------------------------*\
     * Restore gp and set sp to a temporary stack space.  This is done because we are about to call 
     * the c function registered as 'sys_exception_entry'. This c function will also restore the context, 
     * but until then, we may need gp for small data and sp for local data
    \*------------------------------------------------------------------------------------------*/
        la	    gp, _gp
        la	    sp, temp_stack_end      /*--- aus dem linkfile ---*/

        addiu	sp, -4*4                /*--- Jump to shell exception function ---*/
        la      k0, sys_exception_entry
/*	lw	    k0, 0(k0)  */
        jalr	k0
        nop

        li      t4, 0x4A817C80          /*--- bei 125 MHz ergibt das 10s Wartezeit ---*/
ex_wait:
        bne     t4, zero, ex_wait       /*--- wir warten ca. 10s und booten dann neu ---*/
        sub     t4, t4, 1

#ifndef NDEBUG
end_loop:
        b       end_loop                /*--- beim debuggen hier warten ---*/
        nop
#else
        la      ra, 0xBF000000          /*--- booten ---*/
        jr      ra
        nop
#endif
END( exception_entry )	


