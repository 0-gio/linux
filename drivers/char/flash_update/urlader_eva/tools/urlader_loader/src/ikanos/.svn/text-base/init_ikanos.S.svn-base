
#include "mips.h"
#include "hw.h"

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

/*------------------------------------------------------------------------------------------*\
    aufsetzen des Stackpointers, laden von sdata, sbss, starten des von main
\*------------------------------------------------------------------------------------------*/
LEAF( init_environment )
	.set	noreorder

#ifndef NDEBUG
        la      t0, setup_vectors   /*--- die exceptionvectoren kopieren ---*/
        jal     t0
        nop
#endif

        b       main                /*--- und nun gehts los ---*/

END( init_environment )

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
\*------------------------------------------------------------------------------------------*/
LEAF(sys_icache_invalidate_index)
	.set noreorder
	
        MIPS32_IN
	jr ra
	cache	ICACHE_INDEX_INVALIDATE, 0(a0)     
        MIPS32_OUT

END(sys_icache_invalidate_index)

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
	bne	a2, a3, 1b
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
	li	a1, 16
        /* Subroutine returnes to caller */	
END( FlushDCache )

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
LEAF( InvalidateDCache )
	.set noreorder

    li      a0, 32 * 1024       /*---  a0 = cache size ---*/
    li      a1, 16              /*--- a1 = line  size ---*/
		
	li	a2, KSEG0BASE           /*--- Get an address that will correspond to the first cache line ---*/
	addu	a3, a2, a0          /*--- Calc an address that will correspond to the last cache line ---*/
	subu    a3, a1

	# Loop through all lines, invalidating each of them
1:	
    MIPS32_IN
	cache	DCACHE_ADDR_HIT_INVALIDATE, 0(a2)     
    MIPS32_OUT

	bne	a2, a3, 1b
	addu	a2, a1

	jr	ra
	nop
	
END( InvalidateDCache )

/*------------------------------------------------------------------------------------------*\
 * um den Flashcode anzuspringen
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
