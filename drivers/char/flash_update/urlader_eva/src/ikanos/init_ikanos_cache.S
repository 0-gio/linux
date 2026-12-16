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

/*------------------------------------------------------------------------------------------*\
    Uses a0, a1, destroys a2, a3
        a0 = cache size
        a1 = line  size
\*------------------------------------------------------------------------------------------*/
LEAF( FlushICache )
	.set noreorder

	li	a0, 1024*32
	li	a1, 32

	li	a2, KSEG0BASE       /*--- Get an address that will correspond to the first cache line ---*/
	addu	a3, a2, a0      /*--- Calc an address that will correspond to the last cache line ---*/
	subu    a3, a1

1:	                        /*--- Loop through all lines, invalidating each of them ---*/
        MIPS32_IN
	cache	ICACHE_INDEX_INVALIDATE, 0(a2)     
        MIPS32_OUT
	bne	a2, a3, 1b
	addu	a2, a1

	jr	ra
	nop

END( FlushICache )

/*------------------------------------------------------------------------------------------*\
    Uses a0, a1, destroys a2, a3
        a0 = cache size
        a1 = line  size
\*------------------------------------------------------------------------------------------*/
LEAF( sys_wb_invalidate_dchache )
	.set noreorder

	li	a2, KSEG0BASE       /*--- Get an address that will correspond to the first cache line ---*/
	addu	a3, a2, a0      /*--- Calc an address that will correspond to the last cache line ---*/
	subu    a3, a1

	# Loop through all lines, writeback and invalidating each of them
1:	
        MIPS32_IN
	cache	DCACHE_INDEX_WRITEBACK_INVALIDATE, 0(a2)     
        MIPS32_OUT
	bne	    a2, a3, 1b
	addu	a2, a1

	jr	ra
	nop
	
END( sys_wb_invalidate_dchache )

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
LEAF( FlushDCache )
	.set noreorder

	li	a0, 1024*32
	j 	sys_wb_invalidate_dchache
	li	a1, 32
        /* Subroutine returnes to caller */	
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
	addi	a0, CACHE_LINE_SIZE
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
    mtc0    a0, C0_COUNT
    j       ra
    nop
END ( t_set )

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
LEAF( t_get )
	mfc0	a0, C0_COUNT
	j	    ra
    move    v0, a0
END( t_get )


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
#define VX180_RESET_CONTROL   0xb9000000

LEAF( reboot )
	.set	noreorder

        li      t0, VX180_RESET_CONTROL 
        li      t1, 1               /*--- kompletter Reset ---*/
        sw      t1, 0(t0)
	    nop

END( reboot )


/*------------------------------------------------------------------------------------------*\
    a0 = base address of RAM for test
    a1 = Size in bytes of RAM for test
    Uses t0, t1, t2, t3, t4, t5, t6, ra  and returns v0
\*------------------------------------------------------------------------------------------*/
#if defined(USE_SPI)
LEAF( RamDataTest ) 
        jr      ra
        nop
END( RamDataTest )
    
#else /*--- #if defined(USE_SPI) ---*/

#ifdef TEST_URLADER
    /*--- wir übergeben eine Struktur in v0 (start, len, pattern, orginal_pattern) ---*/
LEAF( RamDataTest ) 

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

LEAF( RamDataTest ) 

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

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
LEAF( sys_get_cp0_regs )
    .align 1
	.set noat
	MFC0 (  a1, C0_STATUS)
	sw	    a1, (GDB_FR_STATUS)(a0)
	sw	    a1, (GDB_FR_CP0_REG12)(a0)

	MFC0 (  a1, C0_BADVADDR )
	sw	    a1, (GDB_FR_BADVADDR)(a0)
	sw	    a1, (GDB_FR_CP0_REG8)(a0)	
	
	MFC0 (  a1, C0_CAUSE )
	sw	    a1, (GDB_FR_CAUSE)(a0)
	sw	    a1, (GDB_FR_CP0_REG13)(a0)

	MFC0 (  a1, C0_EPC )
	sw	    a1, (GDB_FR_EPC)(a0)
	sw	    a1, (GDB_FR_CP0_REG14)(a0)
	
	mflo	a1
	sw	    a1, (GDB_FR_LO)(a0)

	mfhi	a1
	sw	    a1, (GDB_FR_HI)(a0)		

	MFC0 (  a1, C0_INDEX )
	sw	    a1, (GDB_FR_CP0_INDEX)(a0)

	MFC0 (  a1, C0_RANDOM )
	sw	    a1, (GDB_FR_CP0_RANDOM)(a0)

	MFC0 (  a1, C0_ENTRYLO0 )
	sw	    a1, (GDB_FR_CP0_ENTRYLO0)(a0)
		
	MFC0(   a1, C0_ENTRYLO1 )
	sw	    a1, (GDB_FR_CP0_ENTRYLO1)(a0)

	MFC0 (  a1, C0_CONTEXT )
	sw	    a1, (GDB_FR_CP0_CONTEXT)(a0)

	MFC0 (  a1, C0_PAGEMASK )
	sw	    a1, (GDB_FR_CP0_PAGEMASK)(a0)

	MFC0 (  a1, C0_WIRED )
	sw	    a1, (GDB_FR_CP0_WIRED)(a0)

/*	MFC0 (  a1, C0_COUNT ) 
	sw	    a1, (GDB_FR_CP0_REG9)(a0)  */ /* do not store count register */

	MFC0 (  a1, C0_ENTRYHI )
	sw	    a1, (GDB_FR_CP0_ENTRYHI)(a0)

/*	MFC0 (  a1, C0_COMPARE )
	sw	    a1, (GDB_FR_CP0_REG11)(a0)  */ /* do not store compare register */

	MFC0 (  a1, C0_PRID )
	sw	    a1, (GDB_FR_CP0_PRID)(a0)

	MFC0 (  a1, C0_ERROREPC )
	sw	    a1, (GDB_FR_CP0_ERROREPC)(a0)

	MFC0 (  a1, C0_CONFIG )
	sw	    a1, (GDB_FR_CP0_CONFIG)(a0)

	MFC0 (  a1, C0_WATCHLO )
	sw	    a1, (GDB_FR_CP0_WATCHLO)(a0)

	MFC0 (  a1, C0_WATCHHI )
	sw	    a1, (GDB_FR_CP0_WATCHHI)(a0)

	/* TBD : reg7 and frame_ptr in GDB structure */
	.set at
	jr      ra
	nop

END( sys_get_cp0_regs )

/*------------------------------------------------------------------------------------------*\
	*** first: Store context ***
\*------------------------------------------------------------------------------------------*/
LEAF( exception_entry )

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
	la	    sp, SYS_STACK           /*--- aus dem linkfile ---*/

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
    la      ra, 0xBF000000          /*--- booten ---*/
	jr      ra
    nop
#endif
END( exception_entry )	


