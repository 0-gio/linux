/*
 *  Dummies for Cache Init Code for MIPS32 CPU-core
 */

#include "hw.h"
#include "ifx_mips.h"
#include "asm/regdef.h"
#include "asm/mipsregs.h"
#include "asm/yamon.h"

#include "sysdefs.h"
#include "gdb_stub.h"

#ifdef EEPROM
#define DEFAULT_LEAF    START_LEAF
#else
#define DEFAULT_LEAF    LEAF
#endif

#define RA      t9	

LEAF( init_environment )
	.set	noreorder

        la      t0, setup_vectors   /*--- die exceptionvectoren kopieren ---*/
        jal     t0
        nop

        la      t0, VR9_RCU_BASE      /*--- ResetBase ---*/
        lw      a0, RCU_STS_OFF(t0)        /*--- load Rebootstatus ---*/

        la	    t0, c_entry         
        jalr	t0                  /*--- und nun gehts los ---*/
        nop  

        jal     reboot              /*--- wir haben main verlassen und starten von neu ---*/
        nop
.align 2
END( init_environment )

/*------------------------------------------------------------------------------------------*\
 *    a0 : size
 *    a1 : dcache_line_size
 *    a2 : start addr
\*------------------------------------------------------------------------------------------*/
dcache_writeback_invalidate:
    .globl  dcache_writeback_invalidate
    .ent    dcache_writeback_invalidate
    .set    noreorder

	addu	t8, a1, a0
	addi    t8, -CONFIG_CACHE_LINE_SIZE
	/* Loop through all address */
1:
	cache	DCACHE_ADDR_HIT_WRITEBACK_INVALIDATE, 0(a1)	/* clear tag */
	sub	    a2, a1, t8
	blez	a2, 1b
	addi	a1, CONFIG_CACHE_LINE_SIZE

	jr	ra
	nop
    .end    dcache_writeback_invalidate

/*------------------------------------------------------------------------------------------*\
 *    a0 : size
 *    a1 : start addr
\*------------------------------------------------------------------------------------------*/
dcache_hit_invalidate:
    .globl  dcache_hit_invalidate
    .ent    dcache_hit_invalidate
    .set    noreorder
	addu	t8, a1, a0
	addi    t8, -CONFIG_CACHE_LINE_SIZE
	/* Loop through all address */
1:
	cache	DCACHE_ADDR_HIT_INVALIDATE, 0(a1)	/* clear tag */
	bne		a1, t8, 1b
	addi	a1, CONFIG_CACHE_LINE_SIZE

	jr	ra
	nop
    .end dcache_hit_invalidate


/*------------------------------------------------------------------------------------------*\
 * Enable caches
\*------------------------------------------------------------------------------------------*/
    .globl  cache_enable
    .ent    cache_enable
    .set    noreorder
    .align 4
cache_enable:
	mfc0  t0, CP0_CONFIG
	ori   t0, t0, CONF_CM_CACHABLE_NONCOHERENT
	mtc0  t0, CP0_CONFIG
	nop
	nop
	nop
	nop
	j  ra
	nop
    .end  cache_enable


/*------------------------------------------------------------------------------------------*\
 *; XXX TODO XXX
\*------------------------------------------------------------------------------------------*/
DEFAULT_LEAF( FlushICache )
	.set noreorder

	li	a0, CONFIG_ICACHE_SIZE
	li	a1, CONFIG_CACHE_LINE_SIZE

	li	a2, KSEG0BASE       /*--- Get an address that will correspond to the first cache line ---*/
	addu	a3, a2, a0      /*--- Calc an address that will correspond to the last cache line ---*/
	subu    a3, a1

1:	                        /*--- Loop through all lines, invalidating each of them ---*/
	cache	ICACHE_INDEX_INVALIDATE, 0(a2)     
	bne	a2, a3, 1b
	addu	a2, a1

	jr	ra
	nop

END( FlushICache )

/*------------------------------------------------------------------------------------------*\
 *; XXX TODO XXX
\*------------------------------------------------------------------------------------------*/
LEAF( FlushDCache )
	.set noreorder
	li	a0, CONFIG_DCACHE_SIZE
	li	a1, CONFIG_CACHE_LINE_SIZE

	li	a2, KSEG0BASE       /*--- Get an address that will correspond to the first cache line ---*/
	addu	a3, a2, a0      /*--- Calc an address that will correspond to the last cache line ---*/
	subu    a3, a1

	# Loop through all lines, writeback and invalidating each of them
1:	
	cache	DCACHE_INDEX_WRITEBACK_INVALIDATE, 0(a2)     
	bne	a2, a3, 1b
	addu	a2, a1

	jr	ra
	nop
	END( FlushDCache )

/*------------------------------------------------------------------------------------------*\
 * a0 : start addr
 * a1 : size
\*------------------------------------------------------------------------------------------*/
LEAF( InvalidateDCache )
	.set noreorder

    addu    a2, a0, a1      /*--- Endadresse berechnen ---*/

	# Loop through all lines, writeback and invalidating each of them
1:	
	cache	DCACHE_ADDR_HIT_INVALIDATE, 0(a0)     
	addi	a0, CONFIG_CACHE_LINE_SIZE
    sub     a1, a2, a0
	bgtz	a1, 1b
    nop

    jr      ra
    nop

     /* Subroutine returnes to caller */	
END( InvalidateDCache )

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
LEAF( t_set )
    mtc0    a0, CP0_COUNT
    j       ra
    nop
END ( t_set )

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
LEAF( t_get )
	mfc0	a0, CP0_COUNT
	j	    ra
    move    v0, a0
END( t_get )

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
LEAF( get_random )
	mfc0	a0, CP0_RANDOM
	j	    ra
    move    v0, a0
END( get_random )

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
LEAF( reboot )
	.set	noreorder

	    li  t1, RCU_BASE 
	    li  t2, (1<<30)|(1<<3)       /*--- reset all, DSP ---*/
	    sw	t2, RCU_RST_REQ_OFF(t1)
wait_reset:
        b   wait_reset
        nop
END( reboot )

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
LEAF( ExeAt ) 
	.comm ReturnFrame,32*4              /*--- 32- Dwords Speicher für die Register ---*/

	.set	noreorder
        la	    v0, ReturnFrame
        sw	    $0,  ( 0*4)(v0)
	.set noat
        sw	    $1,  ( 1*4)(v0)
	.set at
        sw	    $2,  ( 2*4)(v0)
        sw	    $3,  ( 3*4)(v0)
        sw	    $4,  ( 4*4)(v0)
        sw	    $5,  ( 5*4)(v0)
        sw	    $6,  ( 6*4)(v0)
        sw	    $7,  ( 7*4)(v0)
        sw	    $8,  ( 8*4)(v0)
        sw	    $9,  ( 9*4)(v0)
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

        move    t0, a0
        move    v0, a1

        lw      a0, 0(v0)
        lw      a1, 4(v0)
        lw      a2, 8(v0)
        lw      a3,12(v0)

	    jal	    t0
	    nop
     
        .globl    ExitCall
ExitCall:
        la	t0, ReturnFrame
	.set	noat
        lw      $1, (1*4)(t0)    /* AT */
	.set at

        /* Return Users v0 for status */

/*        lw      $2, (2*4)(t0)  skip v0 restore */  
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
	    jr	ra
	    nop
END( ExeAt )

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
SLEAF( sys_get_cp0_regs )
    .align 1
	.set noat
	MFC0 (  a1, CP0_STATUS)
	sw	    a1, (GDB_FR_STATUS)(a0)
	sw	    a1, (GDB_FR_CP0_REG12)(a0)

	MFC0 (  a1, CP0_BADVADDR )
	sw	    a1, (GDB_FR_BADVADDR)(a0)
	sw	    a1, (GDB_FR_CP0_REG8)(a0)	
	
	MFC0 (  a1, CP0_CAUSE )
	sw	    a1, (GDB_FR_CAUSE)(a0)
	sw	    a1, (GDB_FR_CP0_REG13)(a0)

	MFC0 (  a1, CP0_EPC )
	sw	    a1, (GDB_FR_EPC)(a0)
	sw	    a1, (GDB_FR_CP0_REG14)(a0)
	
	mflo	a1
	sw	    a1, (GDB_FR_LO)(a0)

	mfhi	a1
	sw	    a1, (GDB_FR_HI)(a0)		

	MFC0 (  a1, CP0_INDEX )
	sw	    a1, (GDB_FR_CP0_INDEX)(a0)

	MFC0 (  a1, CP0_RANDOM )
	sw	    a1, (GDB_FR_CP0_RANDOM)(a0)

	MFC0 (  a1, CP0_ENTRYLO0 )
	sw	    a1, (GDB_FR_CP0_ENTRYLO0)(a0)
		
	MFC0(   a1, CP0_ENTRYLO1 )
	sw	    a1, (GDB_FR_CP0_ENTRYLO1)(a0)

	MFC0 (  a1, CP0_CONTEXT )
	sw	    a1, (GDB_FR_CP0_CONTEXT)(a0)

	MFC0 (  a1, CP0_PAGEMASK )
	sw	    a1, (GDB_FR_CP0_PAGEMASK)(a0)

	MFC0 (  a1, CP0_WIRED )
	sw	    a1, (GDB_FR_CP0_WIRED)(a0)

/*	MFC0 (  a1, CP0_COUNT ) 
	sw	    a1, (GDB_FR_CP0_REG9)(a0)  */ /* do not store count register */

	MFC0 (  a1, CP0_ENTRYHI )
	sw	    a1, (GDB_FR_CP0_ENTRYHI)(a0)

/*	MFC0 (  a1, CP0_COMPARE )
	sw	    a1, (GDB_FR_CP0_REG11)(a0)  */ /* do not store compare register */

	MFC0 (  a1, CP0_PRID )
	sw	    a1, (GDB_FR_CP0_PRID)(a0)

	MFC0 (  a1, CP0_ERROREPC )
	sw	    a1, (GDB_FR_CP0_ERROREPC)(a0)

	MFC0 (  a1, CP0_CONFIG )
	sw	    a1, (GDB_FR_CP0_CONFIG)(a0)

	MFC0 (  a1, CP0_WATCHLO )
	sw	    a1, (GDB_FR_CP0_WATCHLO)(a0)

	MFC0 (  a1, CP0_WATCHHI )
	sw	    a1, (GDB_FR_CP0_WATCHHI)(a0)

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

	move	a0, k1                  /*--- Fetch CP0 regs ---*/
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

    li      a0, 0x4A817C80          /*--- bei 125 MHz ergibt das 10s Wartezeit ---*/
ex_wait:
    bne     a0, zero, ex_wait       /*--- wir warten ca. 10s und booten dann neu ---*/
    sub     a0, a0, 1

#ifndef NDEBUG
end_loop:
    b       end_loop                /*--- beim debuggen hier warten ---*/
    nop
#else
    la      ra, 0xBFC00000          /*--- booten ---*/
	jr      ra
    nop
#endif
END( exception_entry )	

/*------------------------------------------------------------------------------------------*\
	This code is copied to the various ram exception vector locations (4 words are copied)
\*------------------------------------------------------------------------------------------*/
ram_exception_jump:
	    la	    k0, exception_entry
    	jr  	k0
    	nop
    	nop                         /*--- If LA is 2 instructions  this is not needed ---*/

/*------------------------------------------------------------------------------------------*\
    a0 location of new vector, copy 4 words of exception handler there
\*------------------------------------------------------------------------------------------*/
copy_vector_interrupt:              /*--- ein kleiner Hack der Exception-Vector zeigt nicht auf exception_entry ---*/
        la      t0, _exception      /*--- wir laden eine andere Adresse und fahren dann mit der alten Fnk. fort ---*/
        la      t3, 1f
        j       t3
        nop

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#define CP0_CAUSE_CODE_SHF		2
#define CP0_CAUSE_CODE_MSK		(MSK(5) << CP0_CAUSE_CODE_SHF)
#define CP0_CAUSE_CODE_INT		0

_exception:
        mfc0    k0, CP0_CAUSE 
        and	    k0, CP0_CAUSE_CODE_MSK
        srl	    k0, CP0_CAUSE_CODE_SHF
        subu	k0, CP0_CAUSE_CODE_INT
        beq	    k0, zero, interrupt
        nop
        la	    k0, exception_entry
        jr	    k0
        nop

/*------------------------------------------------------------------------------------------*\
    falls doch mal ein Interrupt aufgerufen wird, sollte niemals vorkommen
    wird der Interrupt ausgeschaltet und weitergemacht
\*------------------------------------------------------------------------------------------*/
interrupt:		
        MFC0(   k0, CP0_STATUS)
        srl	    k0, 1
        sll	    k0, 1		
        MTC0(	k0, CP0_STATUS)
        eret     
        nop

/*------------------------------------------------------------------------------------------*\
 *  Copy ram_exception_jump code to exception vector location
\*------------------------------------------------------------------------------------------*/
LEAF( copy_vector )     

	    /* Calc addresses */
	    KSEG0A(a0)			            /*--- Destination ---*/
	    la	    t0, ram_exception_jump  /*--- Source ---*/
1:	    addu	t1, t0, 4*4             /*--- copy 4 words ---*/

CVLP1:                              /*--- Install new instruction ---*/
	    lw	v0, 0(t0)
	    sw	v0, 0(a0)

        /*------------------------------------------------------------------------------------------*\
         *  Whenever an instruction has been stored to KSEG1, we must make sure the instruction has 
         *  been flushed to physical memory and invalidate the corresponding I-Cache line.
        \*------------------------------------------------------------------------------------------*/
    
	    cache   DCACHE_ADDR_HIT_WRITEBACK, 0(a0)  
	    sync
	    cache	ICACHE_ADDR_HIT_INVALIDATE, 0(a0)  
	
	    /* Loop */
	    add	t0, 4
	    bne	t0, t1, CVLP1
	    add	a0, 4

	    jr	ra
	    nop

END( copy_vector ) 
    
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
LEAF( setup_vectors )
        /*--- hier noch die Exceptionvektoren aufsetzen ---*/
        /*--- hier werden zu Fuss die Funktionen für die Vektoren geschrieben ---*/
        move    RA, ra

        la      a0, 0x80000000      /*--- TLB- Refill ---*/
        la      a2, copy_vector
        jal     a2
        nop

        la      a0, 0x80000180      /*--- TLB- Refill-Exception, Interrupt, Other ---*/
        la      a2, copy_vector
        jal     a2
        nop

        la      a0, 0x80000200      /*--- Interrupt- Exception ---*/
        la      a2, copy_vector_interrupt
        jal     a2
        nop
        
	    jr	RA
        nop
        
END( setup_vectors )

