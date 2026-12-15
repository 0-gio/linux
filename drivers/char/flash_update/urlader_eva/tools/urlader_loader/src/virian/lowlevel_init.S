#include "hw.h"
#include <asm/regdef.h>
#include <asm/mipsregs.h>

/*
 * Helper macros.
 * These Clobber t7, t8 and t9
 */
#define clear_mask(_reg, _mask)                     \
    li  t7, KSEG1(_reg);                        \
    lw  t8, 0(t7);                                  \
    li  t9, ~_mask;                                 \
    and t8, t8, t9;                                 \
    sw  t8, 0(t7)            

#define set_val(_reg, _mask, _val)                  \
    li  t7, KSEG1(_reg);                        \
    lw  t8, 0(t7);                                  \
    li  t9, ~_mask;                                 \
    and t8, t8, t9;                                 \
    li  t9, _val;                                   \
    or  t8, t8, t9;                                 \
    sw  t8, 0(t7)            

#define set_val_f(_reg, _mask, _val)                \
    li  t7, KSEG1(_reg);                        \
    lw  t8, 0(t7);                                  \
    li  t9, ~_mask;                                 \
    and t8, t8, t9;                                 \
    li  t6, KSEG1(_val);                        \
    lw  t9, 0(t6);                                  \
    or  t8, t8, t9;                                 \
    sw  t8, 0(t7)            


#define get_val(_reg, _mask, _shift, _res_reg)      \
    li  t7, KSEG1(_reg);                        \
    lw  t8, 0(t7);                                  \
    li  t9, _mask;                                  \
    and t8, t8, t9;                                 \
    srl _res_reg, t8, _shift                        \

#define pll_clr(_mask)                              \
    clear_mask(AR7240_CPU_PLL_CONFIG, _mask)

#define pll_set(_mask, _val)                        \
    set_val(AR7240_CPU_PLL_CONFIG,  _mask, _val)

#define pll_set_f(_mask, _val)                      \
    set_val_f(AR7240_CPU_PLL_CONFIG,  _mask, _val)

#define pll_get(_mask, _shift, _res_reg)            \
    get_val(AR7240_CPU_PLL_CONFIG, _mask, _shift, _res_reg)

#define clk_clr(_mask)                              \
    clear_mask(AR7240_CPU_CLOCK_CONTROL, _mask)

#define clk_set(_mask, _val)                        \
    set_val(AR7240_CPU_CLOCK_CONTROL,  _mask, _val)

#define clk_get(_mask, _shift, _res_reg)            \
    get_val(AR7240_CPU_CLOCK_CONTROL, _mask, _shift, _res_reg)

#define CPU_PLL_VALUE   ((1<<22)|(1<<19)|(1<<18)|(4<<10)|(80<<0)) /* => 200 MHz CPU - 100 MHz DDR - 50 MHz AHB (Bus) */

/*--- #define CPU200 ---*/
#if defined(CPU200)
#define DDR2_RAM_CONF       0xc7bc8cd0
#define DDR2_RAM_CONF2      0x9dd0e6a8
#define DDR_REFRESH_CONF    0x4f10
#define DDR_DDR2_CONF       0xA89
#else
/*--- #define DDR2_RAM_CONF       (1<<31)|(1<<30)|(0<<27)|(7<<23)|(0x2a<<17)|(5<<13)|(6<<9)|(6<<5)|0x12 ---*/
/*--- #define DDR2_RAM_CONF2      (1<<31)|(7<<26)|(0xe<<21)|(0x8<<17)|(0x11<<12)|(6<<8)|(1<<7)|(1<<5)|8 ---*/
/*--- #define DDR_REFRESH_CONF    ((1<<14)|0xC35) ---*/
/*--- #define DDR_DDR2_CONF       ((2<<10)|(0x0<<2)|(1<<0)) ---*/

#define DDR2_RAM_CONF       (1<<31)|(1<<30)|(0<<27)|(2<<23)|(0x2a<<17)|(4<<13)|(6<<9)|(6<<5)|0x12
#define DDR2_RAM_CONF2      (1<<31)|(7<<26)|(0xe<<21)|(3<<17)|(0x11<<12)|(6<<8)|(1<<7)|(1<<5)|8
#define DDR_REFRESH_CONF    ((1<<14)|0xC35)
#define DDR_DDR2_CONF       ((2<<10)|(0x12<<2)|(1<<0))
#endif
#define WAIT_CYCLE          0x100000

/******************************************************************************
 * first level initialization:
 * 
 * 0) If clock cntrl reset switch is already set, we're recovering from 
 *    "divider reset"; goto 3.
 * 1) Setup divide ratios.
 * 2) Reset.
 * 3) Setup pll's, wait for lock.
 * 
 *****************************************************************************/

    .set noreorder
asm_wait:
        li      a0, WAIT_CYCLE
asm_wait_lp:
        bnez    a0, asm_wait_lp
        addi    a0, -1
        j       ra
        nop


.globl lowlevel_init

lowlevel_init:
#if 1
wdt_reset:
        li      t0, KSEG1(AR7240_RESET_BASE)
        lw      a0, 8(t0)
        bltz    a0, wdt_end

        li      a0, 300
        sw      a0, 0xc(t0)
        li      a0, 3
        sw      a0, 0x8(t0)
wdt_wait:
        b       wdt_wait
wdt_end:  
        nop
        nop
#else
wdt_reset:
        li      t0, AR7242_RESET_BASE
        sw      zero, 8(t0)                 /*--- disable Watchdog ---*/
#endif

#if 0
        /*--- init GPIOs ---*/
        li      t0, AR7242_GPIO_BASE
        li      a0, (1<<19)|(1<<18)|(1<<17)|(1<<16)|(1<<15)|(1<<14)|(1<<13)
        lw      a1, 0(t0)
        or      a0, a0, a1
        sw      a0, 0(t0)               /*--- OE ---*/

        li      a0, (1<<15)|(1<<1)      /*--- FUNC - enable UART ---*/
        lw      a1, 0x28(t0)
        or      a0, a0, a1
        sw      a0, 0x28(t0)

        li      a0, ~(1<<8)             /*--- undokumentiert ---*/
        lw      a1, 0x28(t0)
        and     a0, a0, a1
        sw      a0, 0x28(t0)

        li      a0, (1<<13)|(1<<15)|(1<<16)
        sw      a0, 0xc(t0)             /*--- alle LEDs aus ---*/
#endif

       /*------------------------------------------------------------------------------------------*\
        * WAR for the bug#55574: Set the CKE (bit 7 in DDR_CONFIG2 register) to low initially 
       \*------------------------------------------------------------------------------------------*/
        li  t0, AR7242_DDR_BASE
        lw  a0, DDR_CONFIG2_OFF(t0);
        li  a1, 0xffffff7f;
        and a0, a0, a1;
        sw  a0, DDR_CONFIG2_OFF(t0);

      /*------------------------------------------------------------------------------------------*\
       * Check if the PLL is already set and CPU is Reset
      \*------------------------------------------------------------------------------------------*/
        clk_get(CLOCK_CONTROL_RST_SWITCH_MASK, CLOCK_CONTROL_RST_SWITCH_SHIFT, t6)
        bne zero, t6, initialize_pll
        nop

init_pll:

        pll_clr(PLL_CONFIG_PLL_RESET_MASK)
        pll_set( (PLL_CONFIG_DDR_DIV_MASK | PLL_CONFIG_AHB_DIV_MASK | PLL_CONFIG_PLL_NOPWD_MASK | PLL_CONFIG_PLL_REF_DIV_MASK | PLL_CONFIG_PLL_DIV_MASK) ,( PLL_7241_CONFIG_PLL_REF_DIV_VAL|PLL_7241_CONFIG_PLL_DIV_VAL|PLL_7241_CONFIG_AHB_DIV_VAL|PLL_7241_CONFIG_DDR_DIV_VAL|PLL_CONFIG_PLL_NOPWD_VAL))
        pll_clr(PLL_CONFIG_PLL_BYPASS_MASK) 
wait_for_pll_update:
        pll_get(PLL_CONFIG_PLL_UPDATE_MASK, PLL_CONFIG_PLL_UPDATE_SHIFT, t6)
        bne zero, t6, wait_for_pll_update
        nop

    /*------------------------------------------------------------------------------------------*\
     * Will cause a reset The RESET_SWITCH need to be set first and then 
     * set the CLOCK_SWITCH for the CPU to boot properly after RESET.
    \*------------------------------------------------------------------------------------------*/
pll_locked:
        clk_set(CLOCK_CONTROL_RST_SWITCH_MASK, 0x2)
        clk_set(CLOCK_CONTROL_CLOCK_SWITCH_MASK, 0x1)
        nop

#if 0
        la      t0, AR7242_PLL_BASE

        sw      zero, CPU_CLK_CTL_OFF(t0)   /*--- switch Clock to REF-Clock ---*/

        lw      a1, PLL_CONFIG_OFF(t0)
        la      a2, ((1<<25)|(1<<16))
        or      a1, a2                      /*--- reset & bypass PLL ---*/
        sw      a1, PLL_CONFIG_OFF(t0)

        la      a0, CPU_PLL_VALUE
        la      a2, (1<<16)                 /*--- bypass PLL ---*/
        or      a1, a0, a2
        sw      a1, PLL_CONFIG_OFF(t0)

        la      a2, (1<<17)
1:      lw      a1, PLL_CONFIG_OFF(t0)
        and     a1, a1, a2
        beq     a1, zero, 1b
        
        or      a0, a2
        sw      a0, PLL_CONFIG_OFF(t0)      /*--- disable PLL-Bypass ---*/

        li      a0, 1                       /*--- switch Clock vom REF to PLL ---*/ 
        sw      a0, CPU_CLK_CTL_OFF(t0)

        jal     asm_wait
        nop
#endif

initialize_pll:
    clk_clr(CLOCK_CONTROL_RST_SWITCH_MASK)
    clk_clr(CLOCK_CONTROL_CLOCK_SWITCH_MASK)

#if 0
        li      t0, AR7242_GPIO_BASE
        li      a0, (1<<13)
        sw      a0, 0x10(t0)
#endif

        move    s7, ra                      /*--- save return address ---*/

        /*------------------------------------------------------------------------------------------*\
        \*------------------------------------------------------------------------------------------*/
init_mem:
        la      t0, AR7242_DDR_BASE  
        li      a1, DDR_DDR2_CONF
        jal     asm_wait
        sw      a1, DDR_DDR2_CONF_OFF(t0)

        li      a1, 0x10                    /*--- EMR2 Update ---*/
        jal     asm_wait
        sw      a1, DDR_CONTROL_OFF(t0)

        li      a1, 0x20                    /*--- EMR3 Update ---*/
        jal     asm_wait
        sw      a1, DDR_CONTROL_OFF(t0)

        la      a1, DDR2_RAM_CONF
        jal     asm_wait
        sw      a1, DDR_CONFIG_OFF(t0)

        la      a1, (DDR2_RAM_CONF2 | 0x80)
        jal     asm_wait
        sw      a1, DDR_CONFIG2_OFF(t0)

        li      a1, 0x08                    /*--- Precharge Cycle ---*/
        jal     asm_wait
        sw      a1, DDR_CONTROL_OFF(t0)

        li      a1, 0x133                   /*--- DLL=RESET CL=3, BL=3 ---*/
        jal     asm_wait
        sw      a1, DDR_MODE_OFF(t0)        /*--- SDRAM-ModeRegister ---*/
        jal     asm_wait
        nop

        li      a1, 0x01                    /*--- MRS Update ---*/
        jal     asm_wait
        sw      a1, DDR_CONTROL_OFF(t0)

        li      a1, 0x402                   /*--- /DQS=disable, Rtt=50Ohm, Driverstrength=strong, DLL=enable ---*/
        jal     asm_wait
        sw      a1, DDR_EXT_MODE_OFF(t0)

        li      a1, 0x02                    /*--- EMRS Update ---*/
        jal     asm_wait
        sw      a1, DDR_CONTROL_OFF(t0)

        li      a1, 0x08                    /*--- Precharge Cycle ---*/
        jal     asm_wait
        sw      a1, DDR_CONTROL_OFF(t0)

        li      a1, 0x33                    /*--- DLL=on CL=3, BL=3 ---*/
        jal     asm_wait
        sw      a1, DDR_MODE_OFF(t0)

        li      a1, 0x01                    /*--- MRS Update ---*/
        jal     asm_wait
        sw      a1, DDR_CONTROL_OFF(t0)

        li      a1, DDR_REFRESH_CONF
        jal     asm_wait
        sw      a1, DDR_REFRESH_OFF(t0)

        li      a1, 0xFF
        jal     asm_wait
        sw      a1, DDR_RD_DATA_THIS_CYCLE_OFF(t0)

        li      a1, 0x8
        sw      a1, DDR_TAP_CONTROL0_OFF(t0)
        li      a1, 0x9
        sw      a1, DDR_TAP_CONTROL1_OFF(t0)

    /*------------------------------------------------------------------------------------------*\
     * void ar7240_ddr_tap_init(void)
     * This "function" is used to find the tap settings for the DDR
    \*------------------------------------------------------------------------------------------*/
	.globl	ar7240_ddr_tap_init
	.ent	ar7240_ddr_tap_init
ar7240_ddr_tap_init: 
	li	t1,0x80500000 
	li	t0,0xffffffff 
	 
	sw	t0,0x0(t1) 
	sw	t0,0x4(t1) 
	sw	t0,0x8(t1) 
	sw	t0,0xc(t1) 
	nop 
	nop
	 
    la      sp, 0x80000000
    jal     write_pattern
    nop

//###### ddr init over #########

	li	a0, 0xa0002000
	li	a1, 0x80002000	    //### Start address of the pattern   200
	li	a2, 0x80003000	    //### End Address of the pattern     220
	li	t0, 0xb800001c	    //## Tap settings addr
	lw	a3, 0x0(t0)		    //## loading default tap value
	nop
	ori	t0, a3, 0x0
	nop
	li	t1, 0x1		        //# t1=1 indicates increasing tap value, 0 = decreasing

load_tap:

	li	t7, 0x200	        //## No. of times read has to happen for 1 tap setting
	li	t8, 0xb8000000	    //#### Loading Tap Setting
	sw	t0, 0x1c(t8)
	nop
	sw	t0, 0x20(t8)
	nop

pat_read:
	ori	t2, a0, 0x0	            /*--- uncached ---*/
	nop
	ori	t3, a1, 0x0             /*--- cached ---*/
	nop
	ori	t4, a2, 0x0             /*--- end ---*/
	nop

tap_addr_loop:
	lw	t5, 0x0(t2)
	nop
	lw	t6, 0x0(t3)
	nop
	nop
	
	bne	t5, t6, tap_fail        /*--- vergleich cached / uncached ---*/
	nop
	nop
	nop

	addiu	t2, t2, 0x4  //#incrementing addr
	addiu	t3, t3, 0x4
	nop
	nop
	
	bne	t3, t4, tap_addr_loop
	nop	
	
	addiu	t7, t7, -1
	nop
	bnez	t7, pat_read
	nop
	nop
	
	bnez	t1, tap_incr
	nop
	nop
	
	bnez	t0, tap_decr	//# t0=0 implies tap=0 works
	nop		 //# so low limit=0, else decrement tap value
	nop
	li	t8, 0x80500000
	sw	t0, 0x0(t8)
	add	t9, t9, t0 //#adding lower limit to upper limit (used to calc mid value)
	nop
	nop
	
	b tap_calc
	nop
	nop

tap_decr:
	addiu	t0, t0 , -1
	nop
	b load_tap
	nop
	nop

tap_incr:
	addiu	t0, t0 , 0x1
	nop
	xori	v1, t0, 0x20
	nop
	bnez	v1, load_tap
	nop
	nop
	b up_limit
	nop
	nop

tap_fail:
	bnez	t1, up_limit 
	nop
	nop
	nop
	addiu	t0, t0, 0x1         /*--- increment tap ---*/
	nop
	li	t8, 0x80500000
	nop
	sw	t0, 0x0(t8)
	add	t9, t9, t0
	nop
	nop
	nop
	
	b tap_calc
	nop
	nop

up_limit:
	addiu	t0, t0, -1          /*--- decrement tap ---*/
	li	t1, 0x0	 //## changing to decreasing tap mode	
	li	t8, 0x80500000 //## storing upper limit
	sw	t0, 0x4(t8)	
	ori	t9, t0, 0x0	
	nop
	nop
	nop
	
	ori	t0, a3, 0x0 	//# loading default tap value 
	nop
	b load_tap
	nop
	nop

tap_calc:  //## calculating mid value of the tap, storing DQS0, DQS1 in 0x80500008, 0x8050000c resp.
	li	t7, 0x2
	nop
	div	t9, t7
	nop
	mfhi	t6
	mflo	t5
	nop
	nop
	add	t6, t6, t5
	li	t8, 0x80500000
	nop
	sw	t5, 0x8(t8)
	nop
	sw	t6, 0xc(t8)
	nop
	nop
        li      t8, 0xb8000000  //#### Loading Tap Setting
	nop
        sw      t5, 0x1c(t8)
        nop
        sw      t6, 0x20(t8)
        nop
	nop
	nop

end:
	nop
	nop
	nop
    j       s7

	.end	ar7240_ddr_tap_init


#if 0       /*--- diese Liste soll herauskommen ---*/

    0           1          2          3          4          5          6          7          8          9         10         11         12          13      14          15
0x00000000 0x00000000 0x00000000 0x00000000 0x0000ffff 0x00000000 0x00000000 0x00000000 0xffff0000 0x00000000 0x00000000 0x00000000 0xffffffff 0x00000000 0x00000000 0x00000000
0x00000000 0x0000ffff 0x00000000 0x00000000 0x0000ffff 0x0000ffff 0x00000000 0x00000000 0xffff0000 0x0000ffff 0x00000000 0x00000000 0xffffffff 0x0000ffff 0x00000000 0x00000000
0x00000000 0xffff0000 0x00000000 0x00000000 0x0000ffff 0xffff0000 0x00000000 0x00000000 0xffff0000 0xffff0000 0x00000000 0x00000000 0xffffffff 0xffff0000 0x00000000 0x00000000
0x00000000 0xffffffff 0x00000000 0x00000000 0x0000ffff 0xffffffff 0x00000000 0x00000000 0xffff0000 0xffffffff 0x00000000 0x00000000 0xffffffff 0xffffffff 0x00000000 0x00000000
0x00000000 0x00000000 0x0000ffff 0x00000000 0x0000ffff 0x00000000 0x0000ffff 0x00000000 0xffff0000 0x00000000 0x0000ffff 0x00000000 0xffffffff 0x00000000 0x0000ffff 0x00000000
0x00000000 0x0000ffff 0x0000ffff 0x00000000 0x0000ffff 0x0000ffff 0x0000ffff 0x00000000 0xffff0000 0x0000ffff 0x0000ffff 0x00000000 0xffffffff 0x0000ffff 0x0000ffff 0x00000000
0x00000000 0xffff0000 0x0000ffff 0x00000000 0x0000ffff 0xffff0000 0x0000ffff 0x00000000 0xffff0000 0xffff0000 0x0000ffff 0x00000000 0xffffffff 0xffff0000 0x0000ffff 0x00000000
0x00000000 0xffffffff 0x0000ffff 0x00000000 0x0000ffff 0xffffffff 0x0000ffff 0x00000000 0xffff0000 0xffffffff 0x0000ffff 0x00000000 0xffffffff 0xffffffff 0x0000ffff 0x00000000
0x00000000 0x00000000 0xffff0000 0x00000000 0x0000ffff 0x00000000 0xffff0000 0x00000000 0xffff0000 0x00000000 0xffff0000 0x00000000 0xffffffff 0x00000000 0xffff0000 0x00000000
0x00000000 0x0000ffff 0xffff0000 0x00000000 0x0000ffff 0x0000ffff 0xffff0000 0x00000000 0xffff0000 0x0000ffff 0xffff0000 0x00000000 0xffffffff 0x0000ffff 0xffff0000 0x00000000
0x00000000 0xffff0000 0xffff0000 0x00000000 0x0000ffff 0xffff0000 0xffff0000 0x00000000 0xffff0000 0xffff0000 0xffff0000 0x00000000 0xffffffff 0xffff0000 0xffff0000 0x00000000
0x00000000 0xffffffff 0xffff0000 0x00000000 0x0000ffff 0xffffffff 0xffff0000 0x00000000 0xffff0000 0xffffffff 0xffff0000 0x00000000 0xffffffff 0xffffffff 0xffff0000 0x00000000
0x00000000 0x00000000 0xffffffff 0x00000000 0x0000ffff 0x00000000 0xffffffff 0x00000000 0xffff0000 0x00000000 0xffffffff 0x00000000 0xffffffff 0x00000000 0xffffffff 0x00000000
0x00000000 0x0000ffff 0xffffffff 0x00000000 0x0000ffff 0x0000ffff 0xffffffff 0x00000000 0xffff0000 0x0000ffff 0xffffffff 0x00000000 0xffffffff 0x0000ffff 0xffffffff 0x00000000
0x00000000 0xffff0000 0xffffffff 0x00000000 0x0000ffff 0xffff0000 0xffffffff 0x00000000 0xffff0000 0xffff0000 0xffffffff 0x00000000 0xffffffff 0xffff0000 0xffffffff 0x00000000
0x00000000 0xffffffff 0xffffffff 0x00000000 0x0000ffff 0xffffffff 0xffffffff 0x00000000 0xffff0000 0xffffffff 0xffffffff 0x00000000 0xffffffff 0xffffffff 0xffffffff 0x00000000
0x00000000 0x00000000 0x00000000 0x0000ffff 0x0000ffff 0x00000000 0x00000000 0x0000ffff 0xffff0000 0x00000000 0x00000000 0x0000ffff 0xffffffff 0x00000000 0x00000000 0x0000ffff
0x00000000 0x0000ffff 0x00000000 0x0000ffff 0x0000ffff 0x0000ffff 0x00000000 0x0000ffff 0xffff0000 0x0000ffff 0x00000000 0x0000ffff 0xffffffff 0x0000ffff 0x00000000 0x0000ffff
0x00000000 0xffff0000 0x00000000 0x0000ffff 0x0000ffff 0xffff0000 0x00000000 0x0000ffff 0xffff0000 0xffff0000 0x00000000 0x0000ffff 0xffffffff 0xffff0000 0x00000000 0x0000ffff
0x00000000 0xffffffff 0x00000000 0x0000ffff 0x0000ffff 0xffffffff 0x00000000 0x0000ffff 0xffff0000 0xffffffff 0x00000000 0x0000ffff 0xffffffff 0xffffffff 0x00000000 0x0000ffff
0x00000000 0x00000000 0x0000ffff 0x0000ffff 0x0000ffff 0x00000000 0x0000ffff 0x0000ffff 0xffff0000 0x00000000 0x0000ffff 0x0000ffff 0xffffffff 0x00000000 0x0000ffff 0x0000ffff
0x00000000 0x0000ffff 0x0000ffff 0x0000ffff 0x0000ffff 0x0000ffff 0x0000ffff 0x0000ffff 0xffff0000 0x0000ffff 0x0000ffff 0x0000ffff 0xffffffff 0x0000ffff 0x0000ffff 0x0000ffff
0x00000000 0xffff0000 0x0000ffff 0x0000ffff 0x0000ffff 0xffff0000 0x0000ffff 0x0000ffff 0xffff0000 0xffff0000 0x0000ffff 0x0000ffff 0xffffffff 0xffff0000 0x0000ffff 0x0000ffff
0x00000000 0xffffffff 0x0000ffff 0x0000ffff 0x0000ffff 0xffffffff 0x0000ffff 0x0000ffff 0xffff0000 0xffffffff 0x0000ffff 0x0000ffff 0xffffffff 0xffffffff 0x0000ffff 0x0000ffff
0x00000000 0x00000000 0xffff0000 0x0000ffff 0x0000ffff 0x00000000 0xffff0000 0x0000ffff 0xffff0000 0x00000000 0xffff0000 0x0000ffff 0xffffffff 0x00000000 0xffff0000 0x0000ffff
0x00000000 0x0000ffff 0xffff0000 0x0000ffff 0x0000ffff 0x0000ffff 0xffff0000 0x0000ffff 0xffff0000 0x0000ffff 0xffff0000 0x0000ffff 0xffffffff 0x0000ffff 0xffff0000 0x0000ffff
0x00000000 0xffff0000 0xffff0000 0x0000ffff 0x0000ffff 0xffff0000 0xffff0000 0x0000ffff 0xffff0000 0xffff0000 0xffff0000 0x0000ffff 0xffffffff 0xffff0000 0xffff0000 0x0000ffff
0x00000000 0xffffffff 0xffff0000 0x0000ffff 0x0000ffff 0xffffffff 0xffff0000 0x0000ffff 0xffff0000 0xffffffff 0xffff0000 0x0000ffff 0xffffffff 0xffffffff 0xffff0000 0x0000ffff
0x00000000 0x00000000 0xffffffff 0x0000ffff 0x0000ffff 0x00000000 0xffffffff 0x0000ffff 0xffff0000 0x00000000 0xffffffff 0x0000ffff 0xffffffff 0x00000000 0xffffffff 0x0000ffff
0x00000000 0x0000ffff 0xffffffff 0x0000ffff 0x0000ffff 0x0000ffff 0xffffffff 0x0000ffff 0xffff0000 0x0000ffff 0xffffffff 0x0000ffff 0xffffffff 0x0000ffff 0xffffffff 0x0000ffff
0x00000000 0xffff0000 0xffffffff 0x0000ffff 0x0000ffff 0xffff0000 0xffffffff 0x0000ffff 0xffff0000 0xffff0000 0xffffffff 0x0000ffff 0xffffffff 0xffff0000 0xffffffff 0x0000ffff
0x00000000 0xffffffff 0xffffffff 0x0000ffff 0x0000ffff 0xffffffff 0xffffffff 0x0000ffff 0xffff0000 0xffffffff 0xffffffff 0x0000ffff 0xffffffff 0xffffffff 0xffffffff 0x0000ffff
0x00000000 0x00000000 0x00000000 0xffff0000 0x0000ffff 0x00000000 0x00000000 0xffff0000 0xffff0000 0x00000000 0x00000000 0xffff0000 0xffffffff 0x00000000 0x00000000 0xffff0000
0x00000000 0xffff0000 0x00000000 0xffff0000 0x0000ffff 0xffff0000 0x00000000 0xffff0000 0xffff0000 0xffff0000 0x00000000 0xffff0000 0xffffffff 0xffff0000 0x00000000 0xffff0000
0x00000000 0xffffffff 0x00000000 0xffff0000 0x0000ffff 0xffffffff 0x00000000 0xffff0000 0xffff0000 0xffffffff 0x00000000 0xffff0000 0xffffffff 0xffffffff 0x00000000 0xffff0000
0x00000000 0x00000000 0x0000ffff 0xffff0000 0x0000ffff 0x00000000 0x0000ffff 0xffff0000 0xffff0000 0x00000000 0x0000ffff 0xffff0000 0xffffffff 0x00000000 0x0000ffff 0xffff0000
0x00000000 0x0000ffff 0x0000ffff 0xffff0000 0x0000ffff 0x0000ffff 0x0000ffff 0xffff0000 0xffff0000 0x0000ffff 0x0000ffff 0xffff0000 0xffffffff 0x0000ffff 0x0000ffff 0xffff0000
0x00000000 0xffff0000 0x0000ffff 0xffff0000 0x0000ffff 0xffff0000 0x0000ffff 0xffff0000 0xffff0000 0xffff0000 0x0000ffff 0xffff0000 0xffffffff 0xffff0000 0x0000ffff 0xffff0000
0x00000000 0xffffffff 0x0000ffff 0xffff0000 0x0000ffff 0xffffffff 0x0000ffff 0xffff0000 0xffff0000 0xffffffff 0x0000ffff 0xffff0000 0xffffffff 0xffffffff 0x0000ffff 0xffff0000
0x00000000 0x00000000 0xffff0000 0xffff0000 0x0000ffff 0x00000000 0xffff0000 0xffff0000 0xffff0000 0x00000000 0xffff0000 0xffff0000 0xffffffff 0x00000000 0xffff0000 0xffff0000
0x00000000 0x0000ffff 0xffff0000 0xffff0000 0x0000ffff 0x0000ffff 0xffff0000 0xffff0000 0xffff0000 0x0000ffff 0xffff0000 0xffff0000 0xffffffff 0x0000ffff 0xffff0000 0xffff0000
0x00000000 0xffff0000 0xffff0000 0xffff0000 0x0000ffff 0xffff0000 0xffff0000 0xffff0000 0xffff0000 0xffff0000 0xffff0000 0xffff0000 0xffffffff 0xffff0000 0xffff0000 0xffff0000
0x00000000 0xffffffff 0xffff0000 0xffff0000 0x0000ffff 0xffffffff 0xffff0000 0xffff0000 0xffff0000 0xffffffff 0xffff0000 0xffff0000 0xffffffff 0xffffffff 0xffff0000 0xffff0000
0x00000000 0x00000000 0xffffffff 0xffff0000 0x0000ffff 0x00000000 0xffffffff 0xffff0000 0xffff0000 0x00000000 0xffffffff 0xffff0000 0xffffffff 0x00000000 0xffffffff 0xffff0000
0x00000000 0x0000ffff 0xffffffff 0xffff0000 0x0000ffff 0x0000ffff 0xffffffff 0xffff0000 0xffff0000 0x0000ffff 0xffffffff 0xffff0000 0xffffffff 0x0000ffff 0xffffffff 0xffff0000
0x00000000 0xffff0000 0xffffffff 0xffff0000 0x0000ffff 0xffff0000 0xffffffff 0xffff0000 0xffff0000 0xffff0000 0xffffffff 0xffff0000 0xffffffff 0xffff0000 0xffffffff 0xffff0000
0x00000000 0xffffffff 0xffffffff 0xffff0000 0x0000ffff 0xffffffff 0xffffffff 0xffff0000 0xffff0000 0xffffffff 0xffffffff 0xffff0000 0xffffffff 0xffffffff 0xffffffff 0xffff0000
0x00000000 0x00000000 0x00000000 0xffffffff 0x0000ffff 0x00000000 0x00000000 0xffffffff 0xffff0000 0x00000000 0x00000000 0xffffffff 0xffffffff 0x00000000 0x00000000 0xffffffff
0x00000000 0x0000ffff 0x00000000 0xffffffff 0x0000ffff 0x0000ffff 0x00000000 0xffffffff 0xffff0000 0x0000ffff 0x00000000 0xffffffff 0xffffffff 0x0000ffff 0x00000000 0xffffffff
0x00000000 0xffff0000 0x00000000 0xffffffff 0x0000ffff 0xffff0000 0x00000000 0xffffffff 0xffff0000 0xffff0000 0x00000000 0xffffffff 0xffffffff 0xffff0000 0x00000000 0xffffffff
0x00000000 0xffffffff 0x00000000 0xffffffff 0x0000ffff 0xffffffff 0x00000000 0xffffffff 0xffff0000 0xffffffff 0x00000000 0xffffffff 0xffffffff 0xffffffff 0x00000000 0xffffffff
0x00000000 0x00000000 0x0000ffff 0xffffffff 0x0000ffff 0x00000000 0x0000ffff 0xffffffff 0xffff0000 0x00000000 0x0000ffff 0xffffffff 0xffffffff 0x00000000 0x0000ffff 0xffffffff
0x00000000 0x0000ffff 0x0000ffff 0xffffffff 0x0000ffff 0x0000ffff 0x0000ffff 0xffffffff 0xffff0000 0x0000ffff 0x0000ffff 0xffffffff 0xffffffff 0x0000ffff 0x0000ffff 0xffffffff
0x00000000 0xffff0000 0x0000ffff 0xffffffff 0x0000ffff 0xffff0000 0x0000ffff 0xffffffff 0xffff0000 0xffff0000 0x0000ffff 0xffffffff 0xffffffff 0xffff0000 0x0000ffff 0xffffffff
0x00000000 0xffffffff 0x0000ffff 0xffffffff 0x0000ffff 0xffffffff 0x0000ffff 0xffffffff 0xffff0000 0xffffffff 0x0000ffff 0xffffffff 0xffffffff 0xffffffff 0x0000ffff 0xffffffff
0x00000000 0x00000000 0xffff0000 0xffffffff 0x0000ffff 0x00000000 0xffff0000 0xffffffff 0xffff0000 0x00000000 0xffff0000 0xffffffff 0xffffffff 0x00000000 0xffff0000 0xffffffff
0x00000000 0x0000ffff 0xffff0000 0xffffffff 0x0000ffff 0x0000ffff 0xffff0000 0xffffffff 0xffff0000 0x0000ffff 0xffff0000 0xffffffff 0xffffffff 0x0000ffff 0xffff0000 0xffffffff
0x00000000 0xffff0000 0xffff0000 0xffffffff 0x0000ffff 0xffff0000 0xffff0000 0xffffffff 0xffff0000 0xffff0000 0xffff0000 0xffffffff 0xffffffff 0xffff0000 0xffff0000 0xffffffff
0x00000000 0xffffffff 0xffff0000 0xffffffff 0x0000ffff 0xffffffff 0xffff0000 0xffffffff 0xffff0000 0xffffffff 0xffff0000 0xffffffff 0xffffffff 0xffffffff 0xffff0000 0xffffffff
0x00000000 0x00000000 0xffffffff 0xffffffff 0x0000ffff 0x00000000 0xffffffff 0xffffffff 0xffff0000 0x00000000 0xffffffff 0xffffffff 0xffffffff 0x00000000 0xffffffff 0xffffffff
0x00000000 0x0000ffff 0xffffffff 0xffffffff 0x0000ffff 0x0000ffff 0xffffffff 0xffffffff 0xffff0000 0x0000ffff 0xffffffff 0xffffffff 0xffffffff 0x0000ffff 0xffffffff 0xffffffff
0x00000000 0xffff0000 0xffffffff 0xffffffff 0x0000ffff 0xffff0000 0xffffffff 0xffffffff 0xffff0000 0xffff0000 0xffffffff 0xffffffff 0xffffffff 0xffff0000 0xffffffff 0xffffffff
0x00000000 0xffffffff 0xffffffff 0xffffffff 0x0000ffff 0xffffffff 0xffffffff 0xffffffff 0xffff0000 0xffffffff 0xffffffff 0xffffffff 0xffffffff 0xffffffff 0xffffffff 0xffffffff
	
#endif
