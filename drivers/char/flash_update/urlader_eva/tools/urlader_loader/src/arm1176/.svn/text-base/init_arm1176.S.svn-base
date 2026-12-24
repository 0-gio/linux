/*
 * Board specific setup info
 *
 * (C) Copyright 2003-2004
 *
 * Texas Instruments, <www.ti.com>
 * Kshitij Gupta <Kshitij@ti.com>
 *
 * Modified for OMAP 1610 H2 board by Nishant Kamat, Jan 2004
 *
 * Modified for OMAP730 P2 Board by Dave Peverley, MPC-Data Limited
 * (http://www.mpc-data.co.uk)
 *
 * TODO : Tidy up and change to use system register defines
 *        from omap730.h where possible.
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

/* Copyright 2008, Texas Instruments Incorporated
 *
 * This program has been modified from its original operation by Texas Instruments
 * to do the following:
 * 1) MMSPI configuration
 * 2) Setup PLL
 * 3) Bring EMIF out of reset
 * 4) Relocate or setup arm vector base as per configuration
 * 5) Emulation platforms support.
 *
 * Derived from board/omap730p2/lowlevel_init.S
 *
 * THIS MODIFIED SOFTWARE AND DOCUMENTATION ARE PROVIDED
 * "AS IS," AND TEXAS INSTRUMENTS MAKES NO REPRESENTATIONS
 * OR WARRENTIES, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED
 * TO, WARRANTIES OF MERCHANTABILITY OR FITNESS FOR ANY
 * PARTICULAR PURPOSE OR THAT THE USE OF THE SOFTWARE OR
 * DOCUMENTATION WILL NOT INFRINGE ANY THIRD PARTY PATENTS,
 * COPYRIGHTS, TRADEMARKS OR OTHER RIGHTS.
 * See The GNU General Public License for more details.
 *
 * These changes are covered under version 2 of the GNU General Public License,
 * dated June 1991.
 */

#include "hw.h"
#include "tnetc550.h"
#include <puma5.h>
#include "psc.h"

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
Init_PSC:
        mov	r3, #0
        ldr	r2, ipsc_PSC_BASE
        adr	r0, ipsc_PSC_Devices
        b	ipsc_load_dev
ipcs_store_dev_reg:
        add	r1, r1, #PSC_PDSTAT_OFFSET
        ldr	ip, [r2, r1, lsl #2]
        orr	ip, ip, #3
        str	ip, [r2, r1, lsl #2]
ipsc_load_dev:    
        ldr	r1, [r0, r3]
        add	r3, r3, #4
        cmp	r1, #0
        bge	ipcs_store_dev_reg
        ldr	r3, ipsc_PSC_BASE
        mov	r2, #1
        str	r2, [r3, #PSC_PTCMD_OFFSET]
ipsc_wait:
        ldr	r2, [r3, #PSC_PTSTAT_OFFSET]
        tst	r2, #1
        bne	ipsc_wait
        bx	lr

ipsc_PSC_BASE:      .word	AVALANCHE_PSC_BASE

ipsc_PSC_Devices:   .word   LPSC_DSPSS 
                    .word   LPSC_CPSPDMA
                    .word   LPSC_CPGMAC
                    .word   LPSC_MDIO
                    .word   LPSC_DDREMIF 
                    .word   LPSC_MCDMA 
                    .word   LPSC_DOCSIS
                    .word   LPSC_DDRPHY
                    .word   LPSC_EMIF_VRST
#if defined(USE_DEMOBOARD)
                    .word   LPSC_UART1
#else
                    .word   LPSC_GROUP1
#endif
                    .word   LPSC_GPIO
                    .word   LPSC_TIMER0
                    .word   LPSC_CPPI41
                    .word   (-1)

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
Init_Emif:

        LDR		r0, =AVALANCHE_SDRAM_CONTROL_BASE
        ADD		r0, r0, #SDRAM_CTRL_PHYRESET_OFF    /* r0 = address of IODFT Test Logic Global Control Register */
        MOV		r3, #1
        MOV		r3, r3, LSL #10			            /* r3 = PHY reset bit mask (bit 10)*/
        LDR		r5, [r0]			                /* Read IODFT Test Logic Global Control Register*/
        ORR		r5, r5, r3			                /* Set PHY reset bit... */
        STR		r5, [r0]			                /* ... and write it out*/
WaitForSelfClear:
        LDR		r5, [r0]
        ANDS	r5, r5, r3
        BNE		WaitForSelfClear

        adr     r0, SDRAM_CTRL_Timing
        ldmia   r0, {r0-r6}
        str     r1, [r0, #SDRAM_CTRL_BANKCFG_OFF]
        str     r2, [r0, #SDRAM_CTRL_REFRESH_OFF]
        str     r3, [r0, #SDRAM_CTRL_TIMING1_OFF]
        str     r4, [r0, #SDRAM_CTRL_TIMING2_OFF]
        str     r5, [r0, #SDRAM_CTRL_PHYRESET_OFF]
        str     r6, [r0, #SDRAM_CTRL_BANKCFG_OFF]

        bx lr

SDRAM_CTRL_Timing:  .word   AVALANCHE_SDRAM_CONTROL_BASE
                    .word   0x00d38622      /*--- unlock ---*/
                    .word   0x00000618      /*--- Refresh ---*/
                    .word   0x289242c9      /*--- Timing1 ---*/
                    .word   0x3a96c722      /*--- Timing2 ---*/
                    .word   0x294a9804      /*--- Phy-Control 1 ---*/
                    .word   0x00530622      /*--- lock ---*/

set_pll:
    /*--- ldr r1, =REG_ARMPLL_PLLDIV1 ---*/
    ldr r0, [r1]
    ldr r2, =PLL_DIV_MASK_N
    and r0, r0, r2
    mov r2, #1 
    mov r2, r2, LSL #15
    /*--- orr r2, r2, #ARMPLL_PLLDIV1 ---*/
    orr r2, r2, r3
    orr r0, r0, r2
    str r0, [r1]
    bx  lr

 
.globl lowlevel_init
lowlevel_init:
	/* Save callers address in r11 - r11 must never be modified */
	mov r11, lr

    /* Unlock CFG MMR region */
    ldr r1, =PUMA5_BOOTCFG_KICK_0
    ldr r0, =PUMA5_BOOTCFG_KICK_0_VAL
    str r0, [r1]
    ldr r1, =PUMA5_BOOTCFG_KICK_1
    ldr r0, =PUMA5_BOOTCFG_KICK_1_VAL
    str r0, [r1]

/* NOTE :
	The reset value of MMSPI Reg is set for NORMAL READ and when we boost
	the PLL's much earlier than flash driver init (which sets MMSPI Reg to
	FAST read mode),the access to flash becomes inconsistent. To aviod this 
    setting the MM-SPI register for FAST READ mode even before boosting the 
    PLL's 
*/
    /* Set FASTREAD in  MMSPI  Reg0 */ 
    ldr r1, =REG_MM_SPI_SETUP0
    ldr r0, =MM_SPI_SETUP0_VAL
    str r0, [r1]

    /* Set FASTREAD in MMSPI  Reg1 */
    ldr r1, =REG_MM_SPI_SETUP1
    ldr r0, =MM_SPI_SETUP1_VAL
    str r0, [r1]
   

#ifndef CFG_EXTERNAL_CLK
current0:
        adr r0, current0
        ldr r1, =current0
        cmp r0, r1
        beq skip_armpll
#else
        b skipemif        
#endif

#ifndef CFG_EXTERNAL_CLK
    /*- ----------------------------------------------------------------
     * Setup ARM PLL 
     *-----------------------------------------------------------------*/
    
    /* Bypass : PLLEN=0 */
    ldr r1, =REG_ARMPLL_PLLCTL
    ldr r0, [r1]
    ldr r2, =PLL_BYPASS_MASK_N
    and r0, r0, r2
    str r0, [r1]

    /* Wait for few cycles (ideally 4 cycles of the slowest of the clocks
     * CLKIN/OSCIN, pll_clkout, to make sure the PLLEN mux switches properly to
     * the bypass clock.
     */
    mov r2, #0x20 
WaitARMPLLBypassLoop:
    sub r2, r2, #0x1
    cmp r2, #0x0
    bne WaitARMPLLBypassLoop    
                           
    /* PLLRST=0 */
    ldr r2, =PLL_RESET_MASK_N
    and r0, r0, r2
    str r0, [r1]

    /* Set PREDIV */
    ldr r1, =REG_ARMPLL_PREDIV
    ldr r0, [r1]
    ldr r2, =PLL_PREDIV_MASK_N
    and r0, r0, r2
    mov r2, #1 
    mov r2, r2, LSL #15
    orr r0, r0, r2
    str r0, [r1]

    /* Program PLLM */
    ldr r1, =REG_ARMPLL_PLLM
    mov r0, #ARMPLL_PLLM
    str r0, [r1]

    /* 
     * 1) Program PLLDIVn (0-6) : 
     *          SYSCLK0 => /1 (ARM11)
     *          SYSCLK1 => /4 (VLYNQ)
     *          SYSCLK2 => /2 (FULL)
     *          SYSCLK3 => /4 (HALF)
     *          SYSCLK4 => /1 (DDR)
     *          SYSCLK5 => /2 (DOCSYS ???)
     *          SYSCLK6 => /8 (???)
     * 2) Set OSCDIV1
     * 3) GO
     */
    
    ldr r1, =REG_ARMPLL_PLLDIV1
    mov r3, #ARMPLL_PLLDIV1
    bl  set_pll

    ldr r1, =REG_ARMPLL_PLLDIV2
    mov r3, #ARMPLL_PLLDIV2
    bl  set_pll

    ldr r1, =REG_ARMPLL_PLLDIV3
    mov r3, #ARMPLL_PLLDIV3
    bl  set_pll

    ldr r1, =REG_ARMPLL_PLLDIV4
    mov r3, #ARMPLL_PLLDIV4
    bl  set_pll

    ldr r1, =REG_ARMPLL_PLLDIV5
    mov r3, #ARMPLL_PLLDIV5
    bl  set_pll

    ldr r1, =REG_ARMPLL_PLLDIV6
    mov r3, #ARMPLL_PLLDIV6
    bl  set_pll

    ldr r1, =REG_ARMPLL_PLLDIV7
    mov r3, #ARMPLL_PLLDIV7
    bl  set_pll

    ldr r1, =REG_ARMPLL_OSCDIV1
    mov r3, #ARMPLL_OSCDIV1
    bl  set_pll

    /* Program the GOSET bit to take new divier values */
    ldr r0, =REG_ARMPLL_PLLCMD
    ldr r1, [r0] 
    orr r1, r1, #0x1 
    str r1, [r0]

    /* Wait for Done */
    ldr r1, =REG_ARMPLL_PLLSTAT
doneLoop: 
    ldr r0, [r1]
    and r0, r0, #0x1
    cmp r0, #0x0
    bne doneLoop

    /* Wait for PLL to Reset Properly */
    mov r0, #500 
ResetPLLLoop:
    sub r0, r0, #0x1
    cmp r0, #0x0
    bne ResetPLLLoop
    
    /* Deassert PLL Reset PLLRST=0 */
    ldr r1, =REG_ARMPLL_PLLCTL
    ldr r0, [r1]
    ldr r2, =PLL_UNRESET_MASK
    orr r0, r0, r2
    str r0, [r1]
    
    /* Wait for PLL to lock */
    mov r2, #2000
PLLLockLoop:
    sub r2, r2, #0x1
    cmp r2, #0x0
    bne PLLLockLoop

    /* Enable the PLL */
    ldr r2, =PLL_ENABLE_MASK
    orr r0, r0, r2 
    str r0, [r1]

skip_armpll:
    /* XXX Disable CLK_OUT0 clock to avoid possible high jitter. Use external
     * PHY clock instead.
     */
#if 0   /*--- der Switch haengt am CLK_OUT0 !!! ---*/
#if 0    
     ldr r1, =REG_PUDCR0
     ldr r0, [r1]
     mov r2, #CLK_OUT0_DISABLE_MASK
     orr r0, r0, r2
     str r0, [r1]
#else
    /* Powerdown the CLO OUT0 interface */
     ldr r1, =REG_IO_PDCR
     ldr r0, [r1]
     mov r2, #CLK_OUT0_PWRDN
     orr r0, r0, r2
     str r0, [r1]
#endif
#endif
    
    /*-------------------------------------
     * Set GMII PLL
     * !@@ TODO: Assuming PLL bypass mode, in reset and directly setting MUL. Check
     * if OK
     * 
     * -----------------------------------*/
    /* Bypass PLLEN */
#if 0
    ldr r1, =REG_GMIIPLL_PLLCTL
    ldr r0, [r1]
    ldr r2, =GMIIPLL_BYPASS_MASK_N
    and r0, r0, r2
    str r0, [r1]
    /* Wait for few cycles (ideally 4 cycles of the slowest of the clocks
     * CLKIN/OSCIN, pll_clkout, to make sure the PLLEN mux switches properly to
     * the bypass clock.
     */
    mov r2, #0x20 
WaitGMIIPLLBypassLoop:
    sub r2, r2, #0x1
    cmp r2, #0x0
    bne WaitGMIIPLLBypassLoop    
                           
    /* PLLRST */
    ldr r2, =GMIIPLL_RESET_MASK_N
    and r0, r0, r2
    str r0, [r1]
#else
    /* PLLRST */
    ldr r1, =REG_GMIIPLL_PLLCTL
    mov r2, #0
    str r0, [r1]
#endif

    ldr r1, =REG_GMIIPLL_PLLMULT
    mov r0, #GMIIPLL_PLLMULT
    str r0, [r1]

    ldr r1, =REG_GMIIPLL_PLLDIV
    mov r0, #GMIIPLL_PLLDIV
    mov r2, #1
    mov r2, r2, LSL #15
    orr r0, r0, r2
    str r0, [r1]
    
    /* Wait for PLL to Reset Properly */
    mov r0, #500 
ResetGMIIPLLLoop:
    sub r0, r0, #0x1
    cmp r0, #0x0
    bne ResetGMIIPLLLoop
    
    /* Deassert PLL Reset */
    ldr r1, =REG_GMIIPLL_PLLCTL
    ldr r0, [r1]
    ldr r2, =GMIIPLL_UNRESET_MASK
    orr r0, r0, r2
    str r0, [r1]
    
    /* Wait for PLL to lock */
    mov r2, #2000
GMIIPLLLockLoop:
    sub r2, r2, #0x1
    cmp r2, #0x0
    bne GMIIPLLLockLoop

    /* Disable bypass */
    ldr r2, =GMIIPLL_UNBYPASS_MASK
    orr r0, r0, r2
    str r0, [r1]

    /* Enable the PLL */
    ldr r2, =GMIIPLL_ENABLE_MASK_N
    and r0, r0, r2 
    str r0, [r1]

#endif /* !CFG_EXTERNAL_CLK */

        /*-------------------------------------------------------------------
         * Memory system init (EMIF) 
         *-----------------------------------------------------------------*/
        
	/* Skip over EMIF initialization if running from SDRAM. */
#ifndef CFG_EXTERNAL_CLK
current:
        adr r0, current
        ldr r1, =current
        cmp r0, r1
        beq skipall 
#else
        b skipemif        
#endif

    bl  Init_PSC
    bl  Init_Emif
       
    /*  Apply EMIF reset */
    ldr     r0, =REG_PSCMDCTL_DDREMIF
    ldr     r1, [r0]
    ldr     r2, =0xfffffee0
    and     r1, r1, r2
    orr     r1, r1, #0x01
    str     r1, [r0]

    /* Enable the Power Domain Transition Command */
    ldr     r0, =REG_PSCPTCMD
    mov     r1, #1
    str     r1, [r0]

    /* Check for Transition Complete(PTSTAT) */
    ldr     r0, =REG_PSCPTSTAT
CheckDDREMIFStateTrans1:
    ldr     r1, [r0]
    and     r1, r1, #0x1
    tst     r1, #0x0
    bne     CheckDDREMIFStateTrans1

    /*  
     *  Enable EMIF 
     */
    ldr     r0, =REG_PSCMDCTL_DDREMIF
    ldr     r1, [r0]
    ldr     r2, =0xffffffe0
    and     r1, r1, r2
    mov     r2, #1
    mov     r2, r2, LSL #8
    orr     r2, r2, #0x03
    orr     r1, r1, r2
    str     r1, [r0]

    /* Enable the Power Domain Transition Command */
    ldr     r0, =REG_PSCPTCMD
    mov     r1, #1
    str     r1, [r0]

    /* Check for Transition Complete(PTSTAT) */
    ldr     r0, =REG_PSCPTSTAT
CheckDDREMIFStateTrans2:
    ldr     r1, [r0]
    and     r1, r1, #0x1
    tst     r1, #0x0
    bne     CheckDDREMIFStateTrans2

skipemif:
skipall:
	/* back to arch calling code */
	mov	pc,	r11

