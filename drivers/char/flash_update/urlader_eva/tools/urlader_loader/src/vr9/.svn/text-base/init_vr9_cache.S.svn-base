/*
 *  Dummies for Cache Init Code for MIPS32 CPU-core
 */

#include "hw.h"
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

        la	    t0, main         
        jalr	t0                  /*--- und nun gehts los ---*/
        nop  

        jal     reboot              /*--- wir haben main verlassen und starten von neu ---*/
        nop
.align 2
END( init_environment )

/*------------------------------------------------------------------------------------------*\
 * Subroutine : Determine dcache line size
\*------------------------------------------------------------------------------------------*/
sys_determine_dcache_linesize_flash:
dcache_linesize_mips32:
    .globl  dcache_linesize_mips32
    .ent    dcache_linesize_mips32
    .set    noreorder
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
    .end   dcache_linesize_mips32

/*------------------------------------------------------------------------------------------*\
 * Subroutine : Determine dcache line
\*------------------------------------------------------------------------------------------*/
sys_determine_dcache_lines_flash:
dcache_lines_mips32:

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

	li	a0, 1024 * 32
	li	a1, 32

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
	li	a0, 1024 * 16   /*--- cache size ---*/
	li	a1, 32          /*--- cacheline size ---*/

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
LEAF( reboot )
	.set	noreorder

	    li  t1, RCU_BASE 
	    li  t2, 0x40000008
	    sw	t2, RCU_RST_REQ_OFF(t1)
wait_reset:
        b   wait_reset
        nop
END( reboot )

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
LEAF( Exec ) 
        move    RA, ra          /*--- sichern des ra ---*/

        move    t0, a0
        move    a0, a1
        move    a1, a2
 
        jal     t0
        move    a2, a3

        jr      RA
END( Exec )


