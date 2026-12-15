/*
 *  Cache-handling routined for MIPS 4K CPUs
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


#include "hw.h"
#include "ar9344_soc.h"
#include "sysdefs.h"
#include <asm/regdef.h>
#include <asm/mipsregs.h>
#include <asm/cacheops.h>
#include "mips.h"
#include "gdb_stub.h"

#ifdef EEPROM
#define DEFAULT_LEAF    START_LEAF
#else
#define DEFAULT_LEAF    LEAF
#endif

#define RA      t9	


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


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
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
\*------------------------------------------------------------------------------------------*/
#define RA      t9	
LEAF( Exec ) 
        move    RA, ra          /*--- sichern des ra ---*/

        move    t0, a0
        move    a0, a1
        move    a1, a2
 
        jal     t0
        move    a2, a3

        jr      RA
END( Exec )

/*------------------------------------------------------------------------------------------*\
 *; XXX TODO XXX
\*------------------------------------------------------------------------------------------*/
DEFAULT_LEAF( FlushICache )
	.set noreorder

	li	a0, CFG_ICACHE_SIZE
	li	a1,(CFG_CACHELINE_SIZE * 2)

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
	li	a0, CFG_DCACHE_SIZE             /*--- cache size ---*/
	li	a1, (CFG_CACHELINE_SIZE * 2)    /*--- cacheline size ---*/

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

    li      a2, ~(CFG_CACHE_LINE_SIZE - 1)
    and     a0, a0, a2      /*--- align startaddess ---*/
    li      a2, CFG_CACHE_LINE_SIZE
    sub     a0, a0, a2      /*--- Start -= CACHELINESIZE ---*/
    addu    a1, a1, a2
    addu    a1, a1, a2      /*--- len += 2 * CACHELINESIZE ---*/
    addu    a2, a0, a1      /*--- Endadresse berechnen ---*/

	# Loop through all lines, writeback and invalidating each of them
1:	
	cache	DCACHE_ADDR_HIT_INVALIDATE, 0(a0)     
	addi	a0, CFG_CACHE_LINE_SIZE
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
LEAF( reboot )
	.set	noreorder
	    la  t0, AR9344_RESET_BASE
	    li  a0, AR9344_RESET_FULL_CHIP | AR9344_RESET_DDR
	    sw	a0, RESET_REQ_OFF(t0)
wait_reset:
        b   wait_reset
        nop
END( reboot )


