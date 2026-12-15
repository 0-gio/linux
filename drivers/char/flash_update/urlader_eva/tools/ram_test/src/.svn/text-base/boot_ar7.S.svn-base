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
        
    /*------------------------------------------------------------------------*/
    /*  End of critical MIPS initialization code.                             */
    /*------------------------------------------------------------------------*/
	/* Caches have now been initialised, so shift to kseg0 */
        la  t0, FlushDCache
        jal t0
        nop

        la  t0, FlushICache
        jal t0
        nop

	    la	    t0, 1f              /*--- load label 1 forward ---*/
        KSEG0A (t0) 
        j	    t0 
        nop

1:
        la	    sp, _freemem        /*--- Setup sp (at top of memory) ---*/
        li	    t0, SYS_STACK_SIZE
        addu    sp, t0
        la	    gp, _gp             /*--- Setup gp ---*/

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

