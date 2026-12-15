// SPDX-License-Identifier: GPL-2.0

#include <linux/linkage.h>
#include <asm/assembler.h>
#include <asm/asm-offsets.h>

#include <linux/const.h>
#include <asm/thread_info.h>
#include <asm/page.h>
#include <asm/cache.h>

#include <avm/rte/avm_gic.h>
#include <avm/rte/avm_smc_ids.h>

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

/* ===   AVM FIQ   === */

	.data
	.global avm_fiq_stacks
	.align
avm_fiq_stacks:
	.long	0

	.text
	.global avm_fiqhandler_regsave
#if defined(CONFIG_ARCH_QCOM) || defined(CONFIG_AVM_FASTIRQ_TZ)
	.global jump_into_linux
#endif
	.global avm_fiq_handler_begin
	.global avm_fiq_handler_end

#if defined(CONFIG_ARCH_QCOM) || defined(CONFIG_AVM_FASTIRQ_TZ)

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
	mov	r1, #L1_CACHE_BYTES
	mov	r2, #DMA_FROM_DEVICE
	bl	v7_dma_map_area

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
	sub	lr, lr, #4		@ in real FIQ entry the LR register points to the next word (+4)
	str	lr, [sp, #-4]!		@ PC of the interrupted mode
					@ from here on pt_regs struct
	str	r0, [sp, #-4]!		@ R0_orig
	str	r0, [sp, #-68]		@ save orig R0 also in R0
	mrs	r0, spsr
	str	r0, [sp, #-4]		@ CPSR

	mov	r0, sp
	sub	r0, r0, #4
	str	lr, [r0, #-4]!		@ PC
	sub	r0, r0, #4		@ LR, filled in already in recursive calls
	str	sp, [r0, #-4]!		@ SP
	stmdb	r0!, {r1-r12}		@ R1-R12
	mov	sp, r0
	sub	sp, sp, #4		@ R0, was filled from above R0_orig
	sub	sp, sp, #4		@ FIRQ-Nr, filled in already or unused
	sub	sp, sp, #4		@ GIC-Mask, filled in already or unused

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

#if defined(CONFIG_ARCH_QCOM) || defined(CONFIG_AVM_FASTIRQ_TZ)
	ldr	r8, [sp]		@ get GIC-Mask from Stack
	ldr	r9, [sp, #4]		@ get FIRQ-Nr from Stack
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

	add	r0, sp, #28		@ pt_regs
	mov	r1, r8			@ GIC-Mask
	mov	r2, r9			@ Interrupt-Nr
	mov	r3, r10			@ User-Ref

	/* call handler */
	blx r11

	/* restore private FIQ registers */
	ldmfd   sp!, {r8-r12}

	/* SPSR for returning to previous mode */
	ldr	r0, [sp, #72]
	msr	spsr_cxsf, r0

	/* return from FIQ */
	mov	r0, sp
	add	r0, r0, #12		@ point stack to pt_regs's R1
	ldmia	r0!, {r1-r12}		@ restore R1 - R12
	ldr	sp, [r0], #4		@ SP
	ldr	lr, [r0]		@ LR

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

	ldmia   sp!, {r0,pc}^		@ finally get R0 and PC with mode change via SPSR ...
#else
	add	sp, sp, #8		@ set SP back to start (skip R0_orig and PC above)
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
5:  .long   avm_fiq_stacks		@ pointer to stack area
avm_fiq_handler_end:

/* === AVM FIQ END === */
