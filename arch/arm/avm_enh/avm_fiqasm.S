  /*------------------------------------------------------------------------------------------*\
 *
 *   Copyright (C) 2016 AVM GmbH <fritzbox_info@avm.de>
 *
 *   This program is free software; you can redistribute it and/or modify
 *   it under the terms of the GNU General Public License as published by
 *   the Free Software Foundation; either version 2 of the License, or
 *   (at your option) any later version.
 *
 *   This program is distributed in the hope that it will be useful,
 *   but WITHOUT ANY WARRANTY; without even the implied warranty of
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *   GNU General Public License for more details.
 *
 *   You should have received a copy of the GNU General Public License
 *   along with this program; if not, write to the Free Software
 *   Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA
\*------------------------------------------------------------------------------------------*/

#include <linux/linkage.h>
#include <asm/assembler.h>
#include <asm/asm-offsets.h>

#include <linux/const.h>
#include <asm/thread_info.h>
#include <asm/page.h>
#include <asm/cache.h>

#include <asm/avm_enh/avm_gic.h>
#include <asm/avm_enh/avm_smc_ids.h>

/* ===   AVM SECURE MONITOR FIQ VECTOR  === */

	.arch_extension sec

	.text
	.global avm_secmon_fiqhandler_begin
	.global avm_secmon_fiqhandler_end

	.balign L1_CACHE_BYTES
avm_fiqhandler_regsave:
	.long	0x00000000
	.long	0x00000000
	.long	0x00000000
	.long	0x00000000

	.balign L1_CACHE_BYTES
// cpu1:
	.long	0x00000000
	.long	0x00000000
	.long	0x00000000
	.long	0x00000000

	.balign L1_CACHE_BYTES
// cpu2:
	.long	0x00000000
	.long	0x00000000
	.long	0x00000000
	.long	0x00000000

	.balign L1_CACHE_BYTES
// cpu3:
	.long	0x00000000
	.long	0x00000000
	.long	0x00000000
	.long	0x00000000

	.balign L1_CACHE_BYTES
avm_secmon_fiqhandler_begin:
	.long	0x00000000
	.long	0x00000000
1:
	.long	0x00000000
	.long	0x00000000
2:
	.long	0x00000000
	.long	0x00000000
	.long	0x00000000

#ifndef CONFIG_ARCH_QCOM

#if 0
ENTRY(avm_secmon_fiqhandler)

	movw	sp, #:lower16:2b
	movt	sp, #:upper16:2b

	stmfd	sp!, {r0-r1}

	mrs	r0, cpsr
	str	r0, [sp, #-4]

	ldr	r0, =0xFCFE8114
	ldr	r1, [r0]
	bic	r1, r1, #0x200000
	str	r1, [r0]

	/* get Secure Config register */
	mrc	p15, 0, r1, c1, c1, 0
	bic	r1, r1, #4
	/* write back Secure Config register with cleared FIQ-Monitor */
	mcr	p15, 0, r1, c1, c1, 0

	ldmfd	sp!, {r0-r1}

	/* return from SECURE MONITOR */
	movs	pc, lr

ENDPROC(avm_secmon_fiqhandler)
#endif

ENTRY(avm_secmon_fiqhandler)

	/* read MPIDR (Multiprocessor Identification/Affinity register) */
	mrc	p15, 0, sp, c0, c0, 5
	and	sp, sp, #3		@ R0: CPU-Nr

        cmp	sp, #0
	movweq	sp, #:lower16:1b
	movteq	sp, #:upper16:1b
	movwne	sp, #:lower16:2b
	movtne	sp, #:upper16:2b

	stmfd	sp, {r0-r1}

	/* parameters for the FIQ */
	mrs	r0, spsr

	mov	r1, r0
	bic	r1, r1, #0xFF
	orr	r1, r1, #0xD1
	msr	spsr_c, r1

	mov	r1, lr

	movw	lr, #:lower16:4f
	movt	lr, #:upper16:4f

	/* return from SECURE MONITOR to Secmon-FIQ transition */
	movs	pc, lr

ENDPROC(avm_secmon_fiqhandler)

	/* immediate literals for the SECURE MONITOR-handler */
	.align
/*3:	.long	0xc05bef5c		@ pointer to Stack area */
avm_secmon_fiqhandler_end:

/* ===   AVM SECURE MONITOR FIQ API  === */

ENTRY(avm_secmon_fiqhandler_prepare)

	stmfd	sp!, {r1}

	/* save and und set MVBAR */
	mrc	p15, 0, r0, c12, c0, 1
	ldr	r1, =avm_secmon_fiqhandler_begin
	mcr	p15, 0, r1, c12, c0, 1

	/* get Secure Config register */
	mrc	p15, 0, r1, c1, c1, 0
	orr	r1, r1, #4
	/* write back Secure Config register with FIQ-Monitor */
	mcr	p15, 0, r1, c1, c1, 0

	ldmfd	sp!, {r1}

	bx	lr
ENDPROC(avm_secmon_fiqhandler_prepare)

ENTRY(avm_secmon_fiqhandler_cleanup)

	stmfd	sp!, {r1}

	/* get Secure Config register */
	mrc	p15, 0, r1, c1, c1, 0
	bic	r1, r1, #4
	/* write back Secure Config register with cleared FIQ-Monitor */
	mcr	p15, 0, r1, c1, c1, 0

	/* restore MVBAR */
	mcr	p15, 0, r0, c12, c0, 1

	ldmfd	sp!, {r1}

	bx	lr
ENDPROC(avm_secmon_fiqhandler_cleanup)

#endif

/* ===   AVM FIQ   === */

	.data
	.global avm_fiq_stacks
	.align
avm_fiq_stacks:
	.long	0

	.text
	.global avm_fiqhandler_regsave
#ifdef CONFIG_ARCH_QCOM
	.global jump_into_linux
#endif
	.global avm_fiq_handler_begin
	.global avm_fiq_handler_end

#ifndef CONFIG_ARCH_QCOM

/* Secmon-FIQ transition, from here on FIQ-mode
    - R0: SPSR, R0_orig in avm_secmon_fiqhandler_begin
    - R1: LR,   LR_orig in avm_secmon_fiqhandler_begin + 4
*/
4:	str	lr, [sp, #-20]			@ store LR in pt_regs struct

	msr	spsr_cxsf, r0
	mov	lr, r1
	/*add	lr, lr, #4			@ LR holds the PC of the interrupted mode
						@ on a real FIQ-entry it points to the next word (+4) */
#if 0
	/* LED on */
	ldr	r0, =0xFCFE8114
	ldr	r1, [r0]
	bic	r1, r1, #0x200000
	str	r1, [r0]

	/* !!! DEBUG !!! */
	ldr	r0, 5f
	ldr	r0, [r0]			@ Stack-Array
	ldr	r0, [r0]			@ Stack CPU0

	mov	r1, #THREAD_SIZE
	sub	r1, #0x01
	bic	r0, r0, r1
	add	r0, r0, #0x1000

	ldr	r1, [r0], #4
	cmp	r1, #0
	movne	r0, r1

	mrs	r1, spsr
	str	r1, [r0], #4
	str	lr, [r0], #4
	ldr	r1, [sp, #-20]
	str	r1, [r0], #4
	str	sp, [r0], #4
	mov	r1, r0
	bic	r0, r0, #0xF00
	bic	r0, r0, #0xFF
	str	r1, [r0]
	/* !!!  END  !!! */

	/* get Secure Config register */
	mrc	p15, 0, r1, c1, c1, 0
	bic	r1, r1, #4
	/* write back Secure Config register with cleared FIQ-monitor */
	mcr	p15, 0, r1, c1, c1, 0
#endif

	ldr	r0, =avm_secmon_fiqhandler_begin
	/* read MPIDR (Multiprocessor Identification/Affinity Register) */
	mrc	p15, 0, r1, c0, c0, 5
	and	r1, r1, #3		@ R0: CPU-Nr
	mov	r1, r1, lsl #3		@ Stack-Offset (CPU-Nr * 8)
	add	r0, r0, r1

	ldr	r1, [r0, #4]
	ldr	r0, [r0]

	//subs	pc, lr, #4

#else   // #ifndef CONFIG_ARCH_QCOM

/* Secmon-FIQ transition, from here on FIQ-mode
   CPU MODE: FIRQ non-secure
   FIRQ is already acked and stored in R2

    - R0: SPSR,    R0_orig in avm_fiqhandler_regsave + (CPUNr * 64)
    - R1: LR,      R1_orig in avm_fiqhandler_regsave + (CPUNr * 64) +4
    - R2: FIRQ-Nr  R2_orig in avm_fiqhandler_regsave + (CPUNr * 64) +8
    - R3: GIC-Mask R3_orig in avm_fiqhandler_regsave + (CPUNr * 64) +12
*/

jump_into_linux:

	@ free argument register R0 (SPSR)
	msr	spsr_cxsf, r0		@ set SPSR to be stored in CPSR later
					@ (previous SPSR was already stored to CPSR in last round)

	@ free argument register R1 (LR)
	str	lr, [sp, #-20]		@ save orig LR to pt_regs' LR
	mov	lr, r1			@ set new LR (will be stored later
					@ to PC of underlying context)

	@ Save FIRQ-Nr from TZ on stack after pt_regs structure (passed in R2)
	str	r2, [sp, #-80]		@ first below pt_regs

	@ Save GIC-MASK from TZ on stack after pt_regs structure (passed in R3)
	str	r3, [sp, #-84]		@ second below pt_regs

	push    {r4-r5, lr}

	@ Get CPU number to restore used registers
	mrc     p15, 0, r4, c0, c0, 5   @ Current MPIDR.
	and     r4, r4, #0xFF           @ AFFL0 is the CPU number

	@ calculate base offset for each cpu
	@ | cpu id 0   | r0, r1, r2 |
	@ | cpu id n+1 | r0, r1, r2 |
	lsl     r4, r4, #L1_CACHE_SHIFT
	ldr     r5, =avm_fiqhandler_regsave
	add     r5, r4

	@ invalidate avm_fiqhandler_regsave area for actual cpu
	@ registers r0-r1 are arguments, r2-r3 are free according to calling convention
	mov	r0, r5
	add	r1, r5, #L1_CACHE_BYTES
	bl	v7_dma_inv_range

	@ restore original registers r0-r3
	ldr     r0, [r5]
	ldr     r1, [r5, #4]
	ldr     r2, [r5, #8]
	ldr     r3, [r5, #12]

	pop     {r4-r5,lr}

#endif

/* Initially provided register:
 *  - SP : Stackpointer
 */
ENTRY(avm_fiq_handler)
avm_fiq_handler_begin:

	/* save complete context in pt_regs struct, we want to be recursive/reentrant ... */
	sub	lr, lr, #4			@ in real FIQ entry the LR register points to the next word (+4)
	str	lr, [sp, #-4]!			@ PC of the interrupted mode
						@ from here on pt_regs struct
	str	r0, [sp, #-4]!			@ R0_orig
	str	r0, [sp, #-68]			@ save orig R0 also in R0
	mrs	r0, spsr
	str	r0, [sp, #-4]			@ CPSR

	mov	r0, sp
	sub	r0, r0, #4
	str	lr, [r0, #-4]!			@ PC
	sub	r0, r0, #4			@ LR, filled in already in recursive calls
	str	sp, [r0, #-4]!			@ SP
	stmdb	r0!, {r1-r12}			@ R1-R12
	mov	sp, r0
	sub	sp, sp, #4			@ R0, was filled from above R0_orig
	sub	sp, sp, #4			@ FIRQ-Nr, filled in already or unused
	sub	sp, sp, #4			@ GIC-Mask, filled in already or unused

	/* registers to be set up:
	 *  - R12: GIC CPU-IF Basis
	 *  - R11: FIQ C-Handler
	 *  - R10: User-Ref
	 */
	mov	r8, #THREAD_SIZE
	sub	r8, #0x01
	mov	r9, sp
	bic	r9, r9, r8
	add	r9, r9, r8
	sub	r9, r9, #0x17

	ldr	r10, [r9], #4
	ldr	r11, [r9], #4
	ldr	r12, [r9]

#ifndef CONFIG_ARCH_QCOM
	/* read highest pending priority */
	ldr	r9, [r12, #OFFSET_ICCHPIR]

	mov	r8, #0x400
	sub	r8, r8, #1
	and	r8, r9, r8			@ filter out lower 10 bit with mask 0x3FF

	/* Watchdog */
	cmp	r8, #AVM_IRQ_WD

	/* ack for interrupt only in non-Watchdog case; interrupt-nr now in R9 */
	moveq	r9, r8
	ldrne	r9, [r12, #OFFSET_ICCIAR]
#else
	ldr	r8, [sp]			@ get GIC-Mask from Stack
	ldr	r9, [sp, #4]			@ get FIRQ-Nr from Stack
#endif

        /* --- Core of the FIQ-routine ---

	/* Register
	 *  - R12: GIC CPU-IF Basis
	 *  - R11: FIQ C-Handler
	 *  - R10: User-Ref
	 *  - R9 : Interrupt-Nr
	 *  - R8 : highest pending priority, masked / GIC-mask
	 */

	/* save private FIQ register on stack */
	stmfd	sp!, {r8-r12}

	/* get arguments for handler,
	 *  - R0: pt_regs
	 *  - R1: Interrupt-Nr
	 *  - R2: User-Ref
	 * C-handler will be jumped to via R11
	 */

	add	r0, sp, #28			@ pt_regs
	mov	r1, r8				@ GIC-Mask
	mov	r2, r9				@ Interrupt-Nr
	mov	r3, r10				@ User-Ref

	/* call handler */
	blx r11

	/* restore private FIQ registers */
	ldmfd   sp!, {r8-r12}

        /* ---------------------------- */


#ifndef CONFIG_ARCH_QCOM
	/* Watchdog */
	cmp	r9, #AVM_IRQ_WD			@ Watchdog? Late ack, because we only come here,
						@ if the other CPU(s) started handling already.
	//ldreq	r9, [r12, #OFFSET_ICCIAR]

	/* EOI */
	strne	r9, [r12, #OFFSET_ICCEOIR]
#endif

        /* ---------------------------- */


	/* SPSR for returning to previous mode */
	ldr	r0, [sp, #72]
	msr	spsr_cxsf, r0

	/* return from FIQ */
	mov	r0, sp
	add	r0, r0, #12			@ point stack to pt_regs's R1
	ldmia	r0!, {r1-r12}			@ restore R1 - R12
	ldr	sp, [r0], #4			@ SP
	ldr	lr, [r0]			@ LR

#ifndef CONFIG_AVM_TZ_TYPE_ATF_RTE
	/* please see ARM DDI 0406C.bID072512 chapter A3.4 'Synchronization and semaphores',
	   andd especially the subchapters A3.4.4 and A3.4.5.
	   Please refer also to the comment in ./arch/arm/include/asm/atomic.h */
	clrex

	/* guarantee that all
	 *  - memory accesses
	 *  - cache-,
	 *  - branch predictor- and
	 *  - TLB-admin operations
	 *  were completed, before further opcodes
	 *  will be executed
	 */
	dsb

	ldmia   sp!, {r0,pc}^			@ finally get R0 and PC with mode change via SPSR ...
#else
	add	sp, sp, #8			@ set SP back to start (skip R0_orig and PC above)
						@ not used when returning via TZ

	/* prepare parameters for the SMC-TZ call to finalize the FIQ ISR */
	/* SMC into the TZ for finalizing the return to the
	   NON-SECURE context */
	ldr	r0, =AVM_SMC_FINALIZE_RTE_CALL
	mov	r1, #0

	smc	#0
#endif

ENDPROC(avm_fiq_handler)

	/* immediate literals for the FIQ-Handler */
	.align
5:  .long   avm_fiq_stacks			@ pointer to stack area
avm_fiq_handler_end:

/* === AVM FIQ END === */
