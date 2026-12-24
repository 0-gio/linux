/*-----------------------------------------------------------------------------*/
/*                                                                             */
/*   Copyright (C) 1996-2003 by Texas Instruments, Inc.  All rights reserved.  */
/*   Copyright (C) 2001-2003 Telogy Networks.	    						   */
/*                                                                             */
/*     IMPORTANT - READ CAREFULLY BEFORE PROCEEDING TO USE SOFTWARE.           */
/*                                                                             */
/*  This document is displayed for you to read prior to using the software     */
/*  and documentation.  By using the software and documentation, or opening    */
/*  the sealed packet containing the software, or proceeding to download the   */
/*  software from a Bulletin Board System(BBS) or a WEB Server, you agree to   */
/*  abide by the following Texas Instruments License Agreement. If you choose  */ 
/*  not to agree with these provisions, promptly discontinue use of the        */
/*  software and documentation and return the material to the place you        */
/*  obtained it.                                                               */
/*                                                                             */
/*                               *** NOTE ***                                  */
/*                                                                             */
/*  The licensed materials contain MIPS Technologies, Inc. confidential        */
/*  information which is protected by the appropriate MIPS Technologies, Inc.  */
/*  license agreement.  It is your responsibility to comply with these         */
/*  licenses.                                                                  */
/*                                                                             */
/*                   Texas Instruments License Agreement                       */
/*                                                                             */
/*  1. License - Texas Instruments (hereinafter "TI"), grants you a license    */
/*  to use the software program and documentation in this package ("Licensed   */
/*  Materials") for Texas Instruments broadband products.                      */
/*                                                                             */
/*  2. Restrictions - You may not reverse-assemble or reverse-compile the      */
/*  Licensed Materials provided in object code or executable format.  You may  */
/*  not sublicense, transfer, assign, rent, or lease the Licensed Materials    */
/*  or this Agreement without written permission from TI.                      */
/*                                                                             */
/*  3. Copyright - The Licensed Materials are copyrighted. Accordingly, you    */
/*  may either make one copy of the Licensed Materials for backup and/or       */
/*  archival purposes or copy the Licensed Materials to another medium and     */
/*  keep the original Licensed Materials for backup and/or archival purposes.  */
/*                                                                             */
/*  4. Runtime and Applications Software - You may create modified or          */
/*  derivative programs of software identified as Runtime Libraries or         */
/*  Applications Software, which, in source code form, remain subject to this  */
/*  Agreement, but object code versions of such derivative programs are not    */
/*  subject to this Agreement.                                                 */
/*                                                                             */
/*  5. Warranty - TI warrants the media to be free from defects in material    */
/*  and workmanship and that the software will substantially conform to the    */
/*  related documentation for a period of ninety (90) days after the date of   */
/*  your purchase. TI does not warrant that the Licensed Materials will be     */
/*  free from error or will meet your specific requirements.                   */
/*                                                                             */
/*  6. Remedies - If you find defects in the media or that the software does   */
/*  not conform to the enclosed documentation, you may return the Licensed     */
/*  Materials along with the purchase receipt, postage prepaid, to the         */
/*  following address within the warranty period and receive a refund.         */
/*                                                                             */
/*  TEXAS INSTRUMENTS                                                          */
/*  Application Specific Products, MS 8650                                     */
/*  c/o ADAM2 Application Manager                                              */
/*  12500 TI Boulevard                                                         */
/*  Dallas, TX 75243  - U.S.A.                                                 */
/*                                                                             */
/*  7. Limitations - TI makes no warranty or condition, either expressed or    */
/*  implied, including, but not limited to, any implied warranties of          */
/*  merchantability and fitness for a particular purpose, regarding the        */
/*  licensed materials.                                                        */
/*                                                                             */
/*  Neither TI nor any applicable licensor will be liable for any indirect,    */
/*  incidental or consequential damages, including but not limited to loss of  */
/*  profits.                                                                   */
/*                                                                             */
/*  8. Term - The license is effective until terminated.   You may terminate   */
/*  it at any other time by destroying the program together with all copies,   */
/*  modifications and merged portions in any form. It also will terminate if   */
/*  you fail to comply with any term or condition of this Agreement.           */
/*                                                                             */
/*  9. Export Control - The re-export of United States origin software and     */
/*  documentation is subject to the U.S. Export Administration Regulations or  */
/*  your equivalent local regulations. Compliance with such regulations is     */
/*  your responsibility.                                                       */
/*                                                                             */
/*                         *** IMPORTANT NOTICE ***                            */
/*                                                                             */
/*  Texas Instruments (TI) reserves the right to make changes to or to         */
/*  discontinue any semiconductor product or service identified in this        */
/*  publication without notice. TI advises its customers to obtain the latest  */
/*  version of the relevant information to verify, before placing orders,      */
/*  that the information being relied upon is current.                         */
/*                                                                             */
/*  TI warrants performance of its semiconductor products and related          */
/*  software to current specifications in accordance with TI's standard        */
/*  warranty. Testing and other quality control techniques are utilized to     */
/*  the extent TI deems necessary to support this warranty. Unless mandated    */
/*  by government requirements, specific testing of all parameters of each     */
/*  device is not necessarily performed.                                       */
/*                                                                             */
/*  Please be aware that Texas Instruments products are not intended for use   */
/*  in life-support appliances, devices, or systems. Use of a TI product in    */
/*  such applications without the written approval of the appropriate TI       */
/*  officer is prohibited. Certain applications using semiconductor devices    */
/*  may involve potential risks of injury, property damage, or loss of life.   */
/*  In order to minimize these risks, adequate design and operating            */
/*  safeguards should be provided by the customer to minimize inherent or      */
/*  procedural hazards. Inclusion of TI products in such applications is       */
/*  understood to be fully at the risk of the customer using TI devices or     */
/*  systems.                                                                   */
/*                                                                             */
/*  TI assumes no liability for TI applications assistance, customer product   */
/*  design, software performance, or infringement of patents or services       */
/*  described herein. Nor does TI warrant or represent that license, either    */
/*  expressed or implied, is granted under any patent right, copyright, mask   */
/*  work right, or other intellectual property right of TI covering or         */
/*  relating to any combination, machine, or process in which such             */
/*  semiconductor products or services might be or are used.                   */
/*                                                                             */
/*  All company and/or product names are trademarks and/or registered          */
/*  trademarks of their respective manaufacturers.                             */
/*                                                                             */
/*-----------------------------------------------------------------------------*/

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

/*--- feststehende Register ---*/
#define REBOOT  t8
#define RA      t9	

#ifdef EEPROM
#define DEFAULT_LEAF    START_LEAF
#else
#define DEFAULT_LEAF    LEAF
#endif

/*------------------------------------------------------------------------------------------*\
 * hier befindet sich ein leerer Bereich, an dem sich die default-Config befindet
 * die Adresse zeichnet sich aus, da es  immer an RAM_START geladen wird, wir so auf eine
 * Adresse linken können
\*------------------------------------------------------------------------------------------*/
#if !defined(EEPROM) && defined(NDEBUG)
    .globl  default_urlader_config
default_urlader_config:
    .rept   URLADER_CONFIG_SIZE /*--- Platz für den Pointer auf Defaultconfig ---*/
    .byte   0xff                /*--- URLADER_CONFIG_SIZE - Bytes für die Konfiguration reservieren ---*/
    .endr
#endif

/*------------------------------------------------------------------------------------------*\
    aufsetzen des Stackpointers, laden von sdata, sbss, starten des von main
\*------------------------------------------------------------------------------------------*/
LEAF( init_environment )
	.set	noreorder

        la      t0, setup_vectors   /*--- die exceptionvectoren kopieren ---*/
        jal     t0
        nop

        move    a0, REBOOT          /*--- main den REBOOT- Status mit übergeben ---*/
        la	    t0, c_entry         
        jalr	t0                  /*--- und nun gehts los ---*/
        nop  

        jal     reboot              /*--- wir haben main verlassen und starten von neu ---*/
        nop
.align 2
END( init_environment )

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
    falls doch mal ein Interrupt aufgerufen wird, sollte niemals vorkommen
    wird der Interrupt ausgeschaltet und weitergemacht
\*------------------------------------------------------------------------------------------*/
interrupt:		
        MFC0(   k0, C0_STATUS)
        srl	    k0, 1
        sll	    k0, 1		
        MTC0(	k0, C0_STATUS)
        MIPS32_IN
        eret     
        MIPS32_OUT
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
    
            MIPS32_IN
	    cache   DCACHE_ADDR_HIT_WRITEBACK, 0(a0)  
            MIPS32_OUT
	    sync
            MIPS32_IN
	    cache	ICACHE_ADDR_HIT_INVALIDATE, 0(a0)  
            MIPS32_OUT
	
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
\*------------------------------------------------------------------------------------------*/
#define AVALANCHE_SWRCR						0xa8611604

LEAF( reboot )
	.set	noreorder

        li      t0, AVALANCHE_SWRCR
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
DEFAULT_LEAF( FlushICache )
	.set noreorder

	li	a0, 1024*16
	li	a1, 16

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
	bne	a2, a3, 1b
	addu	a2, a1

	jr	ra
	nop
	
END( sys_wb_invalidate_dchache )

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
LEAF( FlushDCache )
	.set noreorder

	li	a0, 1024*16
	j 	sys_wb_invalidate_dchache
	li	a1, 16
        /* Subroutine returnes to caller */	
END( FlushDCache )

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
DEFAULT_LEAF( InvalidateDCache )
	.set noreorder

    li      a0, 16 * 1024       /*---  a0 = cache size ---*/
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
\*------------------------------------------------------------------------------------------*/
DEFAULT_LEAF( t_set )
    mtc0    a0, C0_COUNT
    j       ra
    nop
END ( t_set )

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
DEFAULT_LEAF( t_get )
	mfc0	a0, C0_COUNT
	j	    ra
    move    v0, a0
END( t_get )

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if defined(CONFIG_MIPS_AR7)
#if defined(TEST_URLADER)
    .global set_system_freq
set_system_freq:         /*--- in a0 steht der multiplier ---*/
        move    RA, ra
        la      t1, KSEG1(CLOCK_BASE)
        jal     SetRefClkPllReg
        addi    t0, t1, CLK_SYSTEM_BASE_OFF
        jr      RA
        nop
#endif /*--- #if defined(TEST_URLADER) ---*/
#endif /*--- #if defined(CONFIG_MIPS_AR7) ---*/

