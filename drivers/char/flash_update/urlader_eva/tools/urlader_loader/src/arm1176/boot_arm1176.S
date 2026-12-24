/*
 *  armboot - Startup Code for ARM926EJS CPU-core
 *
 *  Copyright (c) 2003  Texas Instruments
 *
 *  ----- Adapted for OMAP1610 OMAP730 from ARM925t code ------
 *
 *  Copyright (c) 2001	Marius Gröger <mag@sysgo.de>
 *  Copyright (c) 2002	Alex Züpke <azu@sysgo.de>
 *  Copyright (c) 2002	Gary Jennejohn <gj@denx.de>
 *  Copyright (c) 2003	Richard Woodruff <r-woodruff2@ti.com>
 *  Copyright (c) 2003	Kshitij <kshitij@ti.com>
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

#include "arm.h"
#include "hw.h"

/*------------------------------------------------------------------------------------------*\
 * the actual reset code
\*------------------------------------------------------------------------------------------*/
.globl _start
_start:
	b	reset
	ldr	pc, _undefined_instruction
	ldr	pc, _software_interrupt
	ldr	pc, _prefetch_abort
	ldr	pc, _data_abort
	ldr	pc, _not_used
	ldr	pc, _irq
	ldr	pc, _fiq

_undefined_instruction:
	.word Undef_Function
_software_interrupt:
	.word _start
_prefetch_abort:
	.word Prefetch_Abort_Function
_data_abort:
	.word Data_Abort_Function
_not_used:
	.word _start
_irq:
	.word _start
_fiq:
	.word _start

	.balignl 16,0xdeadbeef

reset:
        mov	    r12, r0
        mov	    r0, #(PSR_F_BIT | PSR_I_BIT | SVC_MODE)	@ make sure svc mode
        orr     r0, r0, #(1<<8)
        msr	    cpsr_c, r0			                    @ and all irqs disabled
        MOV     sp, #0x2000                             @ temp. Stack 

	    bl	    cpu_init_crit
	    bl	    lowlevel_init	                /* go setup pll,mux,memory */
/*------------------------------------------------------------------------------------------*\
 * we do sys-critical inits only at reboot, not when booting from ram!
\*------------------------------------------------------------------------------------------*/
        ldr     r0, =TestLabel
        mov     r1, pc
        cmp     r0, r1
TestLabel:
        beq     clear_bss

        adr     r0, LCcode
        ldmia   r0, {r0-r2}                 /*--- dest. address [r1] end dest. address [r2] ---*/

        add     r2, #URLADER_CONFIG_SIZE    /*--- wir wollen die Urladerconfig mit in den RAM kopieren ---*/
copy_loop:
	    ldmia	r0!, {r3-r10}		        /* copy from source address [r0]    */
	    stmia	r1!, {r3-r10}		        /* copy to   target address [r1]    */
	    cmp	    r1, r2			            /* until source end addreee [r2]    */
	    ble	    copy_loop
        nop

/*-------------------------------------------------------------------------------------*\
    Code an Ziel (SDRAM) anspringen
\*-------------------------------------------------------------------------------------*/
        ldr     r0, =RAM_Startup
        mov     pc, r0
RAM_Startup:
        nop
        nop
        nop
        nop
        
clear_bss:
        adr     r0, LCbss
        ldmia   r0, {r0, r1}
        mov 	r2, #0		                /* clear                            */
1:      str	    r2, [r0],#4		            /* clear loop...                    */
        cmp	    r0, r1
        ble	    1b

/*------------------------------------------------------------------------------------------*\
 * Stack aufsetzen
\*------------------------------------------------------------------------------------------*/
        ldr     r0, LCstack                             @ set Stack 
        add     r0, #SYS_STACK_SIZE
        mov     sp, r0

        mov     fp, #0
        ldr 	pc, _start_armboot          

_start_armboot: .word main

/*------------------------------------------------------------------------------------------*\
 * These are defined in the board-specific linker script.
\*------------------------------------------------------------------------------------------*/
LCstack:    .word   stack_mem
LCcode:     .word   MTD_START_2             /*--- src-address ---*/
            .word   RAM_START               /*--- dest-start-address ---*/
            .word   DATA_END                /*--- dest-end-address ---*/
LCbss:      .word   sbss
            .word   ebss

/*------------------------------------------------------------------------------------------*\
 * CPU_init_critical registers
 * setup important registers
 * setup memory timing
\*------------------------------------------------------------------------------------------*/
cpu_init_crit:
	/*
	 * flush v4 I/D caches
	 */
	mov	r0, #0
	mcr	p15, 0, r0, c7, c7, 0	    /* flush v3/v4 cache */
	mcr	p15, 0, r0, c8, c7, 0	    /* flush v4 TLB */

	/*
	 * disable MMU stuff and caches
	 */
	mrc	p15, 0, r0, c1, c0, 0
	bic	r0, r0, #0x00002300	        /* clear bits 13, 9:8 (--V- --RS) */
	orr	r0, r0, #0x00000002	        /* set bit 2 (A) Align */
	orr	r0, r0, #0x00001000	        /* set bit 12 (I) I-Cache */
	mcr	p15, 0, r0, c1, c0, 0

	mov	pc, lr		/* back to my caller */

/*------------------------------------------------------------------------------------------*\
 * die funktion in a1 wird ausgeführt, wenn diese zurückkehrt werden die Register restauriert
\*------------------------------------------------------------------------------------------*/
    .globl  Exec
Exec:
        STMDB   sp!,{r1-r11,ip,lr}          /*--- Save registers on temporary SVC stack ---*/

        MOV     r4, r0                      /*--- Variablen umkopieren ---*/
        MOV     r0, r1
        MOV     r1, r2

        MOV     lr, pc                      /*--- linkregister für den Rücksprung setzen ---*/
        MOV     pc, r4                      /*--- start kernel ---*/

        LDMIA   sp!,{r1-r11,ip,lr}          /*--- restore registers r0 ist returnwert! ---*/
        MOV     pc, lr                      /*--- return ---*/

/*------------------------------------------------------------------------------------------*\
 * test flush & invalidate DCache
\*------------------------------------------------------------------------------------------*/
    .globl  FlushDCache
FlushDCache:
#ifdef USE_MMU
    mrc p15, 0, r15, c7, c14, 2
    bne FlushDCache
#endif
    mov pc, lr


