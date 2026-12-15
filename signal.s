	.file	1 "signal.c"
	.section .mdebug.abi32
	.previous
	.gnu_attribute 4, 3
#APP
	.macro _ssnop; sll $0, $0, 1; .endm
	.macro _ehb; sll $0, $0, 3; .endm
	.macro mtc0_tlbw_hazard; _ehb; .endm
	.macro tlbw_use_hazard; _ehb; .endm
	.macro tlb_probe_hazard; _ehb; .endm
	.macro irq_enable_hazard; _ehb; .endm
	.macro irq_disable_hazard; _ehb; .endm
	.macro back_to_back_c0_hazard; _ehb; .endm
	.macro enable_fpu_hazard; _ehb; .endm
	.macro disable_fpu_hazard; _ehb; .endm
		.macro	raw_local_irq_enable				
	.set	push						
	.set	reorder						
	.set	noat						
	ei							
	irq_enable_hazard					
	.set	pop						
	.endm
		.macro	raw_local_irq_disable
	.set	push						
	.set	noat						
	di							
	irq_disable_hazard					
	.set	pop						
	.endm							

		.macro	raw_local_save_flags flags			
	.set	push						
	.set	reorder						
	mfc0	\flags, $12					
	.set	pop						
	.endm							

		.macro	raw_local_irq_save result			
	.set	push						
	.set	reorder						
	.set	noat						
	di	\result					
	andi	\result, 1					
	irq_disable_hazard					
	.set	pop						
	.endm							

		.macro	raw_local_irq_restore flags			
	.set	push						
	.set	noreorder					
	.set	noat						
	beqz	\flags, 1f					
	 di							
	ei							
1:								
	irq_disable_hazard					
	.set	pop						
	.endm							

#NO_APP
	.section	.text.unlikely.setup_sigcontext,"ax",@progbits
	.align	2
$LCOLDB0:
	.section	.text.setup_sigcontext,"ax",@progbits
$LHOTB0:
	.align	2
	.align	5
	.globl	setup_sigcontext
	.set	nomips16
	.ent	setup_sigcontext
	.type	setup_sigcontext, @function
setup_sigcontext:
	.frame	$sp,48,$31		# vars= 0, regs= 8/0, args= 16, gp= 0
	.mask	0x807f0000,-4
	.fmask	0x00000000,0
	addiu	$sp,$sp,-48
	sw	$31,44($sp)
	sw	$22,40($sp)
	sw	$21,36($sp)
	sw	$20,32($sp)
	sw	$19,28($sp)
	sw	$18,24($sp)
	sw	$17,20($sp)
	sw	$16,16($sp)
	move	$16,$5
	move	$8,$0
	lw	$7,172($4)
	move	$6,$0
	addiu	$9,$5,8
	move	$5,$8
#APP
 # 126 "arch/mips/kernel/signal.c" 1
	1:	sw	$6, ($9)	# __put_user_asm_ll32	
2:	sw	$7, 4($9)				
3:							
	.section	.fixup,"ax"			
4:	li	$5, -14					
	j	3b					
	.previous					
	.section	__ex_table,"a"		
	.word	1b, 4b				
	.word	2b, 4b				
	.previous
 # 0 "" 2
#NO_APP
	addiu	$9,$16,16
	move	$7,$0
	move	$6,$0
#APP
 # 128 "arch/mips/kernel/signal.c" 1
	1:	sw	$6, ($9)	# __put_user_asm_ll32	
2:	sw	$7, 4($9)				
3:							
	.section	.fixup,"ax"			
4:	li	$8, -14					
	j	3b					
	.previous					
	.section	__ex_table,"a"		
	.word	1b, 4b				
	.word	2b, 4b				
	.previous
 # 0 "" 2
#NO_APP
	or	$8,$8,$5
	addiu	$7,$4,28
	li	$5,1			# 0x1
	move	$11,$0
	li	$10,32			# 0x20
	.align	5
$L2:
	lw	$3,0($7)
	move	$2,$0
	addiu	$9,$5,2
	sll	$9,$9,3
	addu	$9,$16,$9
	move	$6,$11
#APP
 # 130 "arch/mips/kernel/signal.c" 1
	1:	sw	$2, ($9)	# __put_user_asm_ll32	
2:	sw	$3, 4($9)				
3:							
	.section	.fixup,"ax"			
4:	li	$6, -14					
	j	3b					
	.previous					
	.section	__ex_table,"a"		
	.word	1b, 4b				
	.word	2b, 4b				
	.previous
 # 0 "" 2
#NO_APP
	or	$8,$8,$6
	addiu	$5,$5,1
	.set	noreorder
	.set	nomacro
	bne	$5,$10,$L2
	addiu	$7,$7,4
	.set	macro
	.set	reorder

	move	$17,$0
	lw	$3,156($4)
	move	$2,$0
	addiu	$6,$16,552
	move	$5,$17
#APP
 # 135 "arch/mips/kernel/signal.c" 1
	1:	sw	$2, ($6)	# __put_user_asm_ll32	
2:	sw	$3, 4($6)				
3:							
	.section	.fixup,"ax"			
4:	li	$5, -14					
	j	3b					
	.previous					
	.section	__ex_table,"a"		
	.word	1b, 4b				
	.word	2b, 4b				
	.previous
 # 0 "" 2
#NO_APP
	lw	$3,160($4)
	move	$2,$0
	addiu	$4,$16,560
#APP
 # 136 "arch/mips/kernel/signal.c" 1
	1:	sw	$2, ($4)	# __put_user_asm_ll32	
2:	sw	$3, 4($4)				
3:							
	.section	.fixup,"ax"			
4:	li	$17, -14					
	j	3b					
	.previous					
	.section	__ex_table,"a"		
	.word	1b, 4b				
	.word	2b, 4b				
	.previous
 # 0 "" 2
#NO_APP
	or	$17,$17,$5
	lui	$2,%hi(cpu_data+12)
	lw	$2,%lo(cpu_data+12)($2)
	andi	$2,$2,0x10
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L12
	or	$17,$17,$8
	.set	macro
	.set	reorder

$L3:
	lw	$2,0($28)
	lw	$3,12($2)
	ext	$3,$3,13,1
	move	$2,$0
#APP
 # 148 "arch/mips/kernel/signal.c" 1
	1:	sw	$3, 540($16)		# __put_user_asm
2:							
	.section	.fixup,"ax"			
3:	li	$2, -14					
	j	2b					
	.previous					
	.section	__ex_table,"a"		
	.word	1b, 3b				
	.previous					

 # 0 "" 2
#NO_APP
	.set	noreorder
	.set	nomacro
	bne	$3,$0,$L13
	or	$17,$2,$17
	.set	macro
	.set	reorder

$L4:
	move	$2,$17
	lw	$31,44($sp)
	lw	$22,40($sp)
	lw	$21,36($sp)
	lw	$20,32($sp)
	lw	$19,28($sp)
	lw	$18,24($sp)
	lw	$17,20($sp)
	lw	$16,16($sp)
	.set	noreorder
	.set	nomacro
	j	$31
	addiu	$sp,$sp,48
	.set	macro
	.set	reorder

	.align	5
$L12:
#APP
 # 138 "arch/mips/kernel/signal.c" 1
		.set	push			
	.set	noat			
	# mfhi	$3, $ac1		
	.word	0x00200810		
	move	$3, $1			
	.set	pop			

 # 0 "" 2
#NO_APP
	move	$2,$0
	move	$4,$2
#APP
 # 138 "arch/mips/kernel/signal.c" 1
	1:	sw	$3, 568($16)		# __put_user_asm
2:							
	.section	.fixup,"ax"			
3:	li	$4, -14					
	j	2b					
	.previous					
	.section	__ex_table,"a"		
	.word	1b, 3b				
	.previous					

 # 0 "" 2
 # 139 "arch/mips/kernel/signal.c" 1
		.set	push			
	.set	noat			
	# mflo	$5, $ac1		
	.word	0x00200812		
	move	$5, $1			
	.set	pop			

 # 0 "" 2
#NO_APP
	move	$3,$2
#APP
 # 139 "arch/mips/kernel/signal.c" 1
	1:	sw	$5, 572($16)		# __put_user_asm
2:							
	.section	.fixup,"ax"			
3:	li	$3, -14					
	j	2b					
	.previous					
	.section	__ex_table,"a"		
	.word	1b, 3b				
	.previous					

 # 0 "" 2
#NO_APP
	or	$3,$4,$3
	or	$17,$3,$17
#APP
 # 140 "arch/mips/kernel/signal.c" 1
		.set	push			
	.set	noat			
	# mfhi	$4, $ac2		
	.word	0x00400810		
	move	$4, $1			
	.set	pop			

 # 0 "" 2
#NO_APP
	move	$3,$2
#APP
 # 140 "arch/mips/kernel/signal.c" 1
	1:	sw	$4, 576($16)		# __put_user_asm
2:							
	.section	.fixup,"ax"			
3:	li	$3, -14					
	j	2b					
	.previous					
	.section	__ex_table,"a"		
	.word	1b, 3b				
	.previous					

 # 0 "" 2
#NO_APP
	or	$17,$17,$3
#APP
 # 141 "arch/mips/kernel/signal.c" 1
		.set	push			
	.set	noat			
	# mflo	$4, $ac2		
	.word	0x00400812		
	move	$4, $1			
	.set	pop			

 # 0 "" 2
#NO_APP
	move	$3,$2
#APP
 # 141 "arch/mips/kernel/signal.c" 1
	1:	sw	$4, 580($16)		# __put_user_asm
2:							
	.section	.fixup,"ax"			
3:	li	$3, -14					
	j	2b					
	.previous					
	.section	__ex_table,"a"		
	.word	1b, 3b				
	.previous					

 # 0 "" 2
#NO_APP
	or	$17,$17,$3
#APP
 # 142 "arch/mips/kernel/signal.c" 1
		.set	push			
	.set	noat			
	# mfhi	$4, $ac3		
	.word	0x00600810		
	move	$4, $1			
	.set	pop			

 # 0 "" 2
#NO_APP
	move	$3,$2
#APP
 # 142 "arch/mips/kernel/signal.c" 1
	1:	sw	$4, 584($16)		# __put_user_asm
2:							
	.section	.fixup,"ax"			
3:	li	$3, -14					
	j	2b					
	.previous					
	.section	__ex_table,"a"		
	.word	1b, 3b				
	.previous					

 # 0 "" 2
#NO_APP
	or	$17,$17,$3
#APP
 # 143 "arch/mips/kernel/signal.c" 1
		.set	push			
	.set	noat			
	# mflo	$4, $ac3		
	.word	0x00600812		
	move	$4, $1			
	.set	pop			

 # 0 "" 2
#NO_APP
	move	$3,$2
#APP
 # 143 "arch/mips/kernel/signal.c" 1
	1:	sw	$4, 588($16)		# __put_user_asm
2:							
	.section	.fixup,"ax"			
3:	li	$3, -14					
	j	2b					
	.previous					
	.section	__ex_table,"a"		
	.word	1b, 3b				
	.previous					

 # 0 "" 2
#NO_APP
	or	$3,$17,$3
#APP
 # 144 "arch/mips/kernel/signal.c" 1
		.set	push				
	.set	noat				
	# rddsp $1, 0x3ff				
	.word	0x7c000cb8 | (0x3ff << 16)	
	move	$4, $1				
	.set	pop				

 # 0 "" 2
 # 144 "arch/mips/kernel/signal.c" 1
	1:	sw	$4, 544($16)		# __put_user_asm
2:							
	.section	.fixup,"ax"			
3:	li	$2, -14					
	j	2b					
	.previous					
	.section	__ex_table,"a"		
	.word	1b, 3b				
	.previous					

 # 0 "" 2
#NO_APP
	.set	noreorder
	.set	nomacro
	j	$L3
	or	$17,$3,$2
	.set	macro
	.set	reorder

	.align	5
$L13:
	lui	$19,%hi(cpu_data)
	li	$20,65536			# 0x10000
	lui	$18,%hi(save_fp_context)
	addiu	$21,$16,272
	addiu	$22,$16,520
$L8:
	lw	$3,20($28)
	addiu	$3,$3,1
	sw	$3,20($28)
	addiu	$2,$19,%lo(cpu_data)
	lw	$2,8($2)
	andi	$2,$2,0x20
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L15
	lw	$2,%lo(save_fp_context)($18)
	.set	macro
	.set	reorder

	lw	$3,8($28)
	and	$3,$3,$20
	bne	$3,$0,$L15
#APP
 # 1533 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsregs.h" 1
	mfc0	$4, $12
	
 # 0 "" 2
#NO_APP
	li	$3,536870912			# 0x20000000
	or	$3,$4,$3
#APP
 # 1533 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsregs.h" 1
	mtc0	$3, $12
	
 # 0 "" 2
 # 256 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/hazards.h" 1
	enable_fpu_hazard
 # 0 "" 2
#NO_APP
	lw	$3,0($28)
	lw	$3,4($3)
	lw	$5,16328($3)
	li	$4,536870912			# 0x20000000
	or	$4,$5,$4
	sw	$4,16328($3)
	li	$3,-1			# 0xffffffffffffffff
#APP
 # 81 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bitops.h" 1
	1:	ll	$4, 8($28)			# set_bit	
	ins    $4, $3, 16, 1				
	sc	$4, 8($28)					
	beqz	$4, 2f					
	.subsection 2					
2:	b	1b					
	.previous					

 # 0 "" 2
#NO_APP
	.set	noreorder
	.set	nomacro
	jal	_restore_fp
	lw	$4,0($28)
	.set	macro
	.set	reorder

	lw	$2,%lo(save_fp_context)($18)
$L15:
	.set	noreorder
	.set	nomacro
	jalr	$2
	move	$4,$16
	.set	macro
	.set	reorder

	lw	$4,20($28)
	addiu	$4,$4,-1
	sw	$4,20($28)
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L14
	move	$6,$0
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L4
	or	$17,$17,$2
	.set	macro
	.set	reorder

$L14:
	move	$3,$0
	move	$2,$0
	move	$4,$6
#APP
 # 91 "arch/mips/kernel/signal.c" 1
	1:	sw	$2, ($21)	# __put_user_asm_ll32	
2:	sw	$3, 4($21)				
3:							
	.section	.fixup,"ax"			
4:	li	$4, -14					
	j	3b					
	.previous					
	.section	__ex_table,"a"		
	.word	1b, 4b				
	.word	2b, 4b				
	.previous
 # 0 "" 2
#NO_APP
	move	$5,$6
#APP
 # 92 "arch/mips/kernel/signal.c" 1
	1:	sw	$2, ($22)	# __put_user_asm_ll32	
2:	sw	$3, 4($22)				
3:							
	.section	.fixup,"ax"			
4:	li	$5, -14					
	j	3b					
	.previous					
	.section	__ex_table,"a"		
	.word	1b, 4b				
	.word	2b, 4b				
	.previous
 # 0 "" 2
#NO_APP
	move	$3,$6
#APP
 # 93 "arch/mips/kernel/signal.c" 1
	1:	sw	$0, 532($16)		# __put_user_asm
2:							
	.section	.fixup,"ax"			
3:	li	$3, -14					
	j	2b					
	.previous					
	.section	__ex_table,"a"		
	.word	1b, 3b				
	.previous					

 # 0 "" 2
#NO_APP
	or	$2,$5,$4
	or	$2,$2,$3
	beq	$2,$0,$L8
	.set	noreorder
	.set	nomacro
	j	$L4
	or	$17,$17,$2
	.set	macro
	.set	reorder

	.end	setup_sigcontext
	.size	setup_sigcontext, .-setup_sigcontext
	.section	.text.unlikely.setup_sigcontext
$LCOLDE0:
	.section	.text.setup_sigcontext
$LHOTE0:
	.section	.text.unlikely.fpcsr_pending,"ax",@progbits
	.align	2
$LCOLDB1:
	.section	.text.fpcsr_pending,"ax",@progbits
$LHOTB1:
	.align	2
	.align	5
	.globl	fpcsr_pending
	.set	nomips16
	.ent	fpcsr_pending
	.type	fpcsr_pending, @function
fpcsr_pending:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	move	$2,$0
#APP
 # 165 "arch/mips/kernel/signal.c" 1
	1:	lw	$3, 0($4)				
2:							
	.section .fixup,"ax"				
3:	li	$2, -14					
	j	2b					
	.previous					
	.section __ex_table,"a"			
	.word	1b, 3b				
	.previous					

 # 0 "" 2
#NO_APP
	andi	$5,$3,0xf80
	sll	$5,$5,5
	li	$6,131072			# 0x20000
	or	$5,$5,$6
	and	$6,$5,$3
	.set	noreorder
	.set	nomacro
	beq	$6,$0,$L19
	nor	$5,$0,$5
	.set	macro
	.set	reorder

	and	$3,$5,$3
	move	$6,$0
#APP
 # 173 "arch/mips/kernel/signal.c" 1
	1:	sw	$3, 0($4)		# __put_user_asm
2:							
	.section	.fixup,"ax"			
3:	li	$6, -14					
	j	2b					
	.previous					
	.section	__ex_table,"a"		
	.word	1b, 3b				
	.previous					

 # 0 "" 2
#NO_APP
	or	$2,$6,$2
	li	$3,8			# 0x8
$L17:
	.set	noreorder
	.set	nomacro
	j	$31
	movz	$2,$3,$2
	.set	macro
	.set	reorder

	.align	5
$L19:
	.set	noreorder
	.set	nomacro
	j	$L17
	move	$3,$0
	.set	macro
	.set	reorder

	.end	fpcsr_pending
	.size	fpcsr_pending, .-fpcsr_pending
	.section	.text.unlikely.fpcsr_pending
$LCOLDE1:
	.section	.text.fpcsr_pending
$LHOTE1:
	.section	.text.unlikely.restore_sigcontext,"ax",@progbits
	.align	2
$LCOLDB2:
	.section	.text.restore_sigcontext,"ax",@progbits
$LHOTB2:
	.align	2
	.align	5
	.globl	restore_sigcontext
	.set	nomips16
	.ent	restore_sigcontext
	.type	restore_sigcontext, @function
restore_sigcontext:
	.frame	$sp,56,$31		# vars= 0, regs= 10/0, args= 16, gp= 0
	.mask	0xc0ff0000,-4
	.fmask	0x00000000,0
	addiu	$sp,$sp,-56
	sw	$31,52($sp)
	sw	$fp,48($sp)
	sw	$23,44($sp)
	sw	$22,40($sp)
	sw	$21,36($sp)
	sw	$20,32($sp)
	sw	$19,28($sp)
	sw	$18,24($sp)
	sw	$17,20($sp)
	sw	$16,16($sp)
	move	$16,$5
	move	$8,$28
	lui	$2,%hi(do_no_restart_syscall)
	addiu	$2,$2,%lo(do_no_restart_syscall)
	sw	$2,32($28)
	move	$17,$0
	addiu	$6,$5,8
	move	$5,$17
#APP
 # 201 "arch/mips/kernel/signal.c" 1
	1:	lw	$2, ($6)				
2:	lw	$3, 4($6)				
3:	.section	.fixup,"ax"			
4:	li	$5, -14					
	move	$2, $0					
	move	$3, $0					
	j	3b					
	.previous					
	.section	__ex_table,"a"		
	.word	1b, 4b				
	.word	2b, 4b				
	.previous					

 # 0 "" 2
#NO_APP
	sw	$3,172($4)
	addiu	$7,$16,552
	move	$6,$17
#APP
 # 206 "arch/mips/kernel/signal.c" 1
	1:	lw	$2, ($7)				
2:	lw	$3, 4($7)				
3:	.section	.fixup,"ax"			
4:	li	$6, -14					
	move	$2, $0					
	move	$3, $0					
	j	3b					
	.previous					
	.section	__ex_table,"a"		
	.word	1b, 4b				
	.word	2b, 4b				
	.previous					

 # 0 "" 2
#NO_APP
	sw	$3,156($4)
	or	$5,$6,$5
	addiu	$7,$16,560
#APP
 # 207 "arch/mips/kernel/signal.c" 1
	1:	lw	$2, ($7)				
2:	lw	$3, 4($7)				
3:	.section	.fixup,"ax"			
4:	li	$17, -14					
	move	$2, $0					
	move	$3, $0					
	j	3b					
	.previous					
	.section	__ex_table,"a"		
	.word	1b, 4b				
	.word	2b, 4b				
	.previous					

 # 0 "" 2
#NO_APP
	sw	$3,160($4)
	lui	$2,%hi(cpu_data+12)
	lw	$2,%lo(cpu_data+12)($2)
	andi	$2,$2,0x10
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L22
	or	$17,$5,$17
	.set	macro
	.set	reorder

	move	$3,$0
#APP
 # 209 "arch/mips/kernel/signal.c" 1
	1:	lw	$2, 568($16)				
2:							
	.section .fixup,"ax"				
3:	li	$3, -14					
	j	2b					
	.previous					
	.section __ex_table,"a"			
	.word	1b, 3b				
	.previous					

 # 0 "" 2
 # 209 "arch/mips/kernel/signal.c" 1
		.set	push					
	.set	noat					
	move	$1, $2					
	# mthi	$1, $ac1				
	.word	0x00200811				
	.set	pop					

 # 0 "" 2
#NO_APP
	move	$2,$0
#APP
 # 210 "arch/mips/kernel/signal.c" 1
	1:	lw	$5, 572($16)				
2:							
	.section .fixup,"ax"				
3:	li	$2, -14					
	j	2b					
	.previous					
	.section __ex_table,"a"			
	.word	1b, 3b				
	.previous					

 # 0 "" 2
#NO_APP
	or	$2,$3,$2
	or	$17,$2,$17
#APP
 # 210 "arch/mips/kernel/signal.c" 1
		.set	push					
	.set	noat					
	move	$1, $5					
	# mtlo	$1, $ac1				
	.word	0x00200813				
	.set	pop					

 # 0 "" 2
#NO_APP
	move	$2,$0
#APP
 # 211 "arch/mips/kernel/signal.c" 1
	1:	lw	$5, 576($16)				
2:							
	.section .fixup,"ax"				
3:	li	$2, -14					
	j	2b					
	.previous					
	.section __ex_table,"a"			
	.word	1b, 3b				
	.previous					

 # 0 "" 2
#NO_APP
	or	$17,$17,$2
#APP
 # 211 "arch/mips/kernel/signal.c" 1
		.set	push					
	.set	noat					
	move	$1, $5					
	# mthi	$1, $ac2				
	.word	0x00201011				
	.set	pop					

 # 0 "" 2
#NO_APP
	move	$2,$0
#APP
 # 212 "arch/mips/kernel/signal.c" 1
	1:	lw	$3, 580($16)				
2:							
	.section .fixup,"ax"				
3:	li	$2, -14					
	j	2b					
	.previous					
	.section __ex_table,"a"			
	.word	1b, 3b				
	.previous					

 # 0 "" 2
#NO_APP
	or	$17,$17,$2
#APP
 # 212 "arch/mips/kernel/signal.c" 1
		.set	push					
	.set	noat					
	move	$1, $3					
	# mtlo	$1, $ac2				
	.word	0x00201013				
	.set	pop					

 # 0 "" 2
#NO_APP
	move	$2,$0
#APP
 # 213 "arch/mips/kernel/signal.c" 1
	1:	lw	$3, 584($16)				
2:							
	.section .fixup,"ax"				
3:	li	$2, -14					
	j	2b					
	.previous					
	.section __ex_table,"a"			
	.word	1b, 3b				
	.previous					

 # 0 "" 2
#NO_APP
	or	$17,$17,$2
#APP
 # 213 "arch/mips/kernel/signal.c" 1
		.set	push					
	.set	noat					
	move	$1, $3					
	# mthi	$1, $ac3				
	.word	0x00201811				
	.set	pop					

 # 0 "" 2
#NO_APP
	move	$2,$0
#APP
 # 214 "arch/mips/kernel/signal.c" 1
	1:	lw	$3, 588($16)				
2:							
	.section .fixup,"ax"				
3:	li	$2, -14					
	j	2b					
	.previous					
	.section __ex_table,"a"			
	.word	1b, 3b				
	.previous					

 # 0 "" 2
#NO_APP
	or	$17,$17,$2
#APP
 # 214 "arch/mips/kernel/signal.c" 1
		.set	push					
	.set	noat					
	move	$1, $3					
	# mtlo	$1, $ac3				
	.word	0x00201813				
	.set	pop					

 # 0 "" 2
#NO_APP
	move	$2,$0
#APP
 # 215 "arch/mips/kernel/signal.c" 1
	1:	lw	$3, 544($16)				
2:							
	.section .fixup,"ax"				
3:	li	$2, -14					
	j	2b					
	.previous					
	.section __ex_table,"a"			
	.word	1b, 3b				
	.previous					

 # 0 "" 2
#NO_APP
	or	$17,$17,$2
#APP
 # 215 "arch/mips/kernel/signal.c" 1
		.set	push					
	.set	noat					
	move	$1, $3					
	# wrdsp $1, 0x3ff					
	.word	0x7c2004f8 | (0x3ff << 11)		
	.set	pop					

 # 0 "" 2
#NO_APP
$L22:
	addiu	$4,$4,28
	li	$6,1			# 0x1
	move	$10,$0
	li	$9,32			# 0x20
	.align	5
$L23:
	addiu	$7,$6,2
	sll	$7,$7,3
	addu	$7,$16,$7
	move	$5,$10
#APP
 # 219 "arch/mips/kernel/signal.c" 1
	1:	lw	$2, ($7)				
2:	lw	$3, 4($7)				
3:	.section	.fixup,"ax"			
4:	li	$5, -14					
	move	$2, $0					
	move	$3, $0					
	j	3b					
	.previous					
	.section	__ex_table,"a"		
	.word	1b, 4b				
	.word	2b, 4b				
	.previous					

 # 0 "" 2
#NO_APP
	sw	$3,0($4)
	or	$17,$17,$5
	addiu	$6,$6,1
	.set	noreorder
	.set	nomacro
	bne	$6,$9,$L23
	addiu	$4,$4,4
	.set	macro
	.set	reorder

	move	$2,$0
#APP
 # 221 "arch/mips/kernel/signal.c" 1
	1:	lw	$3, 540($16)				
2:							
	.section .fixup,"ax"				
3:	li	$2, -14					
	j	2b					
	.previous					
	.section __ex_table,"a"			
	.word	1b, 3b				
	.previous					

 # 0 "" 2
#NO_APP
	or	$17,$17,$2
	lw	$2,0($8)
	lw	$5,12($2)
	li	$4,-8193			# 0xffffffffffffdfff
	and	$4,$5,$4
	sw	$4,12($2)
	lw	$2,0($8)
	.set	noreorder
	.set	nomacro
	beq	$3,$0,$L24
	lw	$4,12($2)
	.set	macro
	.set	reorder

	ori	$4,$4,0x2000
	.set	noreorder
	.set	nomacro
	beq	$17,$0,$L33
	sw	$4,12($2)
	.set	macro
	.set	reorder

$L25:
	move	$2,$17
$L35:
	lw	$31,52($sp)
	lw	$fp,48($sp)
	lw	$23,44($sp)
	lw	$22,40($sp)
	lw	$21,36($sp)
	lw	$20,32($sp)
	lw	$19,28($sp)
	lw	$18,24($sp)
	lw	$17,20($sp)
	lw	$16,16($sp)
	.set	noreorder
	.set	nomacro
	j	$31
	addiu	$sp,$sp,56
	.set	macro
	.set	reorder

	.align	5
$L24:
	lui	$3,%hi(cpu_data+8)
	lw	$3,%lo(cpu_data+8)($3)
	andi	$3,$3,0x20
	beq	$3,$0,$L25
$L30:
	lw	$3,8($8)
	ext	$3,$3,16,1
	beq	$3,$0,$L25
	lw	$3,4($2)
	lw	$4,16328($3)
	li	$2,-536936448			# 0xffffffffdfff0000
	ori	$2,$2,0xffff
	and	$4,$4,$2
	sw	$4,16328($3)
#APP
 # 146 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bitops.h" 1
	1:	ll	$3, 8($8)			# clear_bit	
	ins    $3, $0, 16, 1				
	sc	$3, 8($8)					
	beqz	$3, 2f					
	.subsection 2					
2:	b	1b					
	.previous					

 # 0 "" 2
 # 1533 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsregs.h" 1
	mfc0	$3, $12
	
 # 0 "" 2
#NO_APP
	and	$2,$3,$2
#APP
 # 1533 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsregs.h" 1
	mtc0	$2, $12
	
 # 0 "" 2
 # 259 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/hazards.h" 1
	disable_fpu_hazard
 # 0 "" 2
#NO_APP
	.set	noreorder
	.set	nomacro
	j	$L35
	move	$2,$17
	.set	macro
	.set	reorder

$L33:
	addiu	$19,$16,532
	.set	noreorder
	.set	nomacro
	jal	fpcsr_pending
	move	$4,$19
	.set	macro
	.set	reorder

	move	$17,$2
	slt	$21,$2,1
	move	$2,$0
	movn	$2,$17,$21
	move	$21,$2
	lui	$20,%hi(cpu_data)
	li	$22,65536			# 0x10000
	lui	$18,%hi(restore_fp_context)
	addiu	$23,$16,272
	addiu	$fp,$16,520
$L28:
	lw	$3,20($28)
	addiu	$3,$3,1
	sw	$3,20($28)
	addiu	$2,$20,%lo(cpu_data)
	lw	$2,8($2)
	andi	$2,$2,0x20
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L37
	lw	$2,%lo(restore_fp_context)($18)
	.set	macro
	.set	reorder

	lw	$3,8($28)
	and	$3,$3,$22
	bne	$3,$0,$L37
#APP
 # 1533 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsregs.h" 1
	mfc0	$4, $12
	
 # 0 "" 2
#NO_APP
	li	$3,536870912			# 0x20000000
	or	$3,$4,$3
#APP
 # 1533 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsregs.h" 1
	mtc0	$3, $12
	
 # 0 "" 2
 # 256 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/hazards.h" 1
	enable_fpu_hazard
 # 0 "" 2
#NO_APP
	lw	$3,0($28)
	lw	$3,4($3)
	lw	$5,16328($3)
	li	$4,536870912			# 0x20000000
	or	$4,$5,$4
	sw	$4,16328($3)
	li	$3,-1			# 0xffffffffffffffff
#APP
 # 81 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bitops.h" 1
	1:	ll	$4, 8($28)			# set_bit	
	ins    $4, $3, 16, 1				
	sc	$4, 8($28)					
	beqz	$4, 2f					
	.subsection 2					
2:	b	1b					
	.previous					

 # 0 "" 2
#NO_APP
	lw	$2,%lo(restore_fp_context)($18)
$L37:
	.set	noreorder
	.set	nomacro
	jalr	$2
	move	$4,$16
	.set	macro
	.set	reorder

	lw	$4,20($28)
	addiu	$4,$4,-1
	sw	$4,20($28)
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L34
	or	$2,$2,$21
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L25
	movn	$17,$2,$2
	.set	macro
	.set	reorder

$L34:
	move	$6,$0
	move	$4,$6
#APP
 # 111 "arch/mips/kernel/signal.c" 1
	1:	lw	$2, ($23)				
2:	lw	$3, 4($23)				
3:	.section	.fixup,"ax"			
4:	li	$4, -14					
	move	$2, $0					
	move	$3, $0					
	j	3b					
	.previous					
	.section	__ex_table,"a"		
	.word	1b, 4b				
	.word	2b, 4b				
	.previous					

 # 0 "" 2
#NO_APP
	move	$5,$6
#APP
 # 112 "arch/mips/kernel/signal.c" 1
	1:	lw	$2, ($fp)				
2:	lw	$3, 4($fp)				
3:	.section	.fixup,"ax"			
4:	li	$5, -14					
	move	$2, $0					
	move	$3, $0					
	j	3b					
	.previous					
	.section	__ex_table,"a"		
	.word	1b, 4b				
	.word	2b, 4b				
	.previous					

 # 0 "" 2
#NO_APP
	move	$3,$6
#APP
 # 113 "arch/mips/kernel/signal.c" 1
	1:	lw	$2, 0($19)				
2:							
	.section .fixup,"ax"				
3:	li	$3, -14					
	j	2b					
	.previous					
	.section __ex_table,"a"			
	.word	1b, 3b				
	.previous					

 # 0 "" 2
#NO_APP
	or	$2,$5,$4
	or	$2,$2,$3
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L28
	or	$2,$2,$21
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L25
	movn	$17,$2,$2
	.set	macro
	.set	reorder

	.end	restore_sigcontext
	.size	restore_sigcontext, .-restore_sigcontext
	.section	.text.unlikely.restore_sigcontext
$LCOLDE2:
	.section	.text.restore_sigcontext
$LHOTE2:
	.section	.text.unlikely.get_sigframe,"ax",@progbits
	.align	2
$LCOLDB3:
	.section	.text.get_sigframe,"ax",@progbits
$LHOTB3:
	.align	2
	.align	5
	.globl	get_sigframe
	.set	nomips16
	.ent	get_sigframe
	.type	get_sigframe, @function
get_sigframe:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	lw	$2,140($5)
	lw	$3,0($4)
	ext	$3,$3,27,1
	beq	$3,$0,$L39
	addiu	$2,$2,-32

	lw	$4,0($28)
	lw	$3,1016($4)
	beq	$3,$0,$L39
	nop

	lw	$4,1012($4)
	subu	$5,$2,$4
	sltu	$5,$5,$3
	addu	$3,$3,$4
	movz	$2,$3,$5
$L39:
	subu	$2,$2,$6
	li	$3,-8			# 0xfffffffffffffff8
	j	$31
	and	$2,$2,$3

	.set	macro
	.set	reorder
	.end	get_sigframe
	.size	get_sigframe, .-get_sigframe
	.section	.text.unlikely.get_sigframe
$LCOLDE3:
	.section	.text.get_sigframe
$LHOTE3:
	.section	.text.unlikely.install_sigtramp,"ax",@progbits
	.align	2
$LCOLDB4:
	.section	.text.install_sigtramp,"ax",@progbits
$LHOTB4:
	.align	2
	.align	5
	.globl	install_sigtramp
	.set	nomips16
	.ent	install_sigtramp
	.type	install_sigtramp, @function
install_sigtramp:
	.frame	$sp,24,$31		# vars= 0, regs= 2/0, args= 16, gp= 0
	.mask	0x80010000,-4
	.fmask	0x00000000,0
	addiu	$sp,$sp,-24
	sw	$31,20($sp)
	sw	$16,16($sp)
	move	$16,$0
	li	$3,604110848			# 0x24020000
	addu	$3,$5,$3
	move	$6,$16
#APP
 # 269 "arch/mips/kernel/signal.c" 1
	1:	sw	$3, 0($4)		# __put_user_asm
2:							
	.section	.fixup,"ax"			
3:	li	$6, -14					
	j	2b					
	.previous					
	.section	__ex_table,"a"		
	.word	1b, 3b				
	.previous					

 # 0 "" 2
#NO_APP
	li	$3,12			# 0xc
#APP
 # 270 "arch/mips/kernel/signal.c" 1
	1:	sw	$3, 4($4)		# __put_user_asm
2:							
	.section	.fixup,"ax"			
3:	li	$16, -14					
	j	2b					
	.previous					
	.section	__ex_table,"a"		
	.word	1b, 3b				
	.previous					

 # 0 "" 2
#NO_APP
	lui	$2,%hi(flush_cache_sigtramp)
	lw	$2,%lo(flush_cache_sigtramp)($2)
	.set	noreorder
	.set	nomacro
	jalr	$2
	or	$16,$16,$6
	.set	macro
	.set	reorder

	move	$2,$16
	lw	$31,20($sp)
	lw	$16,16($sp)
	.set	noreorder
	.set	nomacro
	j	$31
	addiu	$sp,$sp,24
	.set	macro
	.set	reorder

	.end	install_sigtramp
	.size	install_sigtramp, .-install_sigtramp
	.section	.text.unlikely.install_sigtramp
$LCOLDE4:
	.section	.text.install_sigtramp
$LHOTE4:
	.section	.text.unlikely.setup_rt_frame,"ax",@progbits
	.align	2
$LCOLDB5:
	.section	.text.setup_rt_frame,"ax",@progbits
$LHOTB5:
	.align	2
	.align	5
	.set	nomips16
	.ent	setup_rt_frame
	.type	setup_rt_frame, @function
setup_rt_frame:
	.frame	$sp,64,$31		# vars= 8, regs= 10/0, args= 16, gp= 0
	.mask	0xc0ff0000,-4
	.fmask	0x00000000,0
	addiu	$sp,$sp,-64
	sw	$31,60($sp)
	sw	$fp,56($sp)
	sw	$23,52($sp)
	sw	$22,48($sp)
	sw	$21,44($sp)
	sw	$20,40($sp)
	sw	$19,36($sp)
	sw	$18,32($sp)
	sw	$17,28($sp)
	sw	$16,24($sp)
	sw	$4,64($sp)
	move	$17,$5
	sw	$6,72($sp)
	sw	$7,76($sp)
	.set	noreorder
	.set	nomacro
	jal	get_sigframe
	li	$6,784			# 0x310
	.set	macro
	.set	reorder

	move	$16,$2
	addiu	$2,$2,784
	or	$2,$2,$16
	lw	$3,24($28)
	and	$2,$2,$3
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L47
	lw	$4,72($sp)
	.set	macro
	.set	reorder

	addiu	$2,$16,16
	sw	$2,16($sp)
	move	$4,$2
	.set	noreorder
	.set	nomacro
	jal	install_sigtramp
	li	$5,4193			# 0x1061
	.set	macro
	.set	reorder

	sw	$2,20($sp)
	addiu	$fp,$16,24
	move	$4,$fp
	.set	noreorder
	.set	nomacro
	jal	copy_siginfo_to_user
	lw	$5,80($sp)
	.set	macro
	.set	reorder

	move	$23,$2
	move	$20,$0
	move	$18,$20
#APP
 # 537 "arch/mips/kernel/signal.c" 1
	1:	sw	$0, 152($16)		# __put_user_asm
2:							
	.section	.fixup,"ax"			
3:	li	$18, -14					
	j	2b					
	.previous					
	.section	__ex_table,"a"		
	.word	1b, 3b				
	.previous					

 # 0 "" 2
#NO_APP
	move	$19,$20
#APP
 # 538 "arch/mips/kernel/signal.c" 1
	1:	sw	$0, 156($16)		# __put_user_asm
2:							
	.section	.fixup,"ax"			
3:	li	$19, -14					
	j	2b					
	.previous					
	.section	__ex_table,"a"		
	.word	1b, 3b				
	.previous					

 # 0 "" 2
#NO_APP
	lw	$2,0($28)
	lw	$4,1012($2)
#APP
 # 539 "arch/mips/kernel/signal.c" 1
	1:	sw	$4, 160($16)		# __put_user_asm
2:							
	.section	.fixup,"ax"			
3:	li	$20, -14					
	j	2b					
	.previous					
	.section	__ex_table,"a"		
	.word	1b, 3b				
	.previous					

 # 0 "" 2
#NO_APP
	lw	$5,140($17)
	lw	$3,1016($2)
	.set	noreorder
	.set	nomacro
	bne	$3,$0,$L46
	li	$2,2			# 0x2
	.set	macro
	.set	reorder

$L43:
	move	$22,$0
	move	$21,$22
#APP
 # 541 "arch/mips/kernel/signal.c" 1
	1:	sw	$2, 168($16)		# __put_user_asm
2:							
	.section	.fixup,"ax"			
3:	li	$21, -14					
	j	2b					
	.previous					
	.section	__ex_table,"a"		
	.word	1b, 3b				
	.previous					

 # 0 "" 2
 # 543 "arch/mips/kernel/signal.c" 1
	1:	sw	$3, 164($16)		# __put_user_asm
2:							
	.section	.fixup,"ax"			
3:	li	$22, -14					
	j	2b					
	.previous					
	.section	__ex_table,"a"		
	.word	1b, 3b				
	.previous					

 # 0 "" 2
#NO_APP
	move	$4,$17
	.set	noreorder
	.set	nomacro
	jal	setup_sigcontext
	addiu	$5,$16,176
	.set	macro
	.set	reorder

	addiu	$4,$16,768
	lw	$5,76($sp)
	li	$6,16			# 0x10
#APP
 # 546 "arch/mips/kernel/signal.c" 1
	jal	__copy_user
	
 # 0 "" 2
#NO_APP
	lw	$3,20($sp)
	or	$23,$3,$23
	or	$23,$23,$6
	or	$18,$23,$18
	or	$19,$18,$19
	or	$20,$19,$20
	or	$21,$20,$21
	or	$22,$21,$22
	or	$2,$22,$2
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L42
	lw	$4,72($sp)
	.set	macro
	.set	reorder

	lw	$2,72($sp)
	sw	$2,40($17)
	sw	$fp,44($17)
	addiu	$2,$16,152
	sw	$2,48($17)
	sw	$16,140($17)
	lw	$3,16($sp)
	sw	$3,148($17)
	lw	$3,64($sp)
	lw	$2,4($3)
	sw	$2,124($17)
	sw	$2,172($17)
	move	$2,$0
$L44:
	lw	$31,60($sp)
	lw	$fp,56($sp)
	lw	$23,52($sp)
	lw	$22,48($sp)
	lw	$21,44($sp)
	lw	$20,40($sp)
	lw	$19,36($sp)
	lw	$18,32($sp)
	lw	$17,28($sp)
	lw	$16,24($sp)
	.set	noreorder
	.set	nomacro
	j	$31
	addiu	$sp,$sp,64
	.set	macro
	.set	reorder

	.align	5
$L46:
	subu	$2,$5,$4
	.set	noreorder
	.set	nomacro
	j	$L43
	sltu	$2,$2,$3
	.set	macro
	.set	reorder

	.align	5
$L42:
$L47:
	.set	noreorder
	.set	nomacro
	jal	force_sigsegv
	lw	$5,0($28)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L44
	li	$2,-14			# 0xfffffffffffffff2
	.set	macro
	.set	reorder

	.end	setup_rt_frame
	.size	setup_rt_frame, .-setup_rt_frame
	.section	.text.unlikely.setup_rt_frame
$LCOLDE5:
	.section	.text.setup_rt_frame
$LHOTE5:
	.section	.text.unlikely.setup_frame,"ax",@progbits
	.align	2
$LCOLDB6:
	.section	.text.setup_frame,"ax",@progbits
$LHOTB6:
	.align	2
	.align	5
	.set	nomips16
	.ent	setup_frame
	.type	setup_frame, @function
setup_frame:
	.frame	$sp,56,$31		# vars= 0, regs= 9/0, args= 16, gp= 0
	.mask	0x80ff0000,-4
	.fmask	0x00000000,0
	addiu	$sp,$sp,-56
	sw	$31,52($sp)
	sw	$23,48($sp)
	sw	$22,44($sp)
	sw	$21,40($sp)
	sw	$20,36($sp)
	sw	$19,32($sp)
	sw	$18,28($sp)
	sw	$17,24($sp)
	sw	$16,20($sp)
	move	$21,$4
	move	$17,$5
	move	$23,$6
	move	$22,$7
	.set	noreorder
	.set	nomacro
	jal	get_sigframe
	li	$6,632			# 0x278
	.set	macro
	.set	reorder

	move	$18,$2
	addiu	$2,$2,632
	or	$2,$2,$18
	lw	$3,24($28)
	and	$2,$2,$3
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L49
	addiu	$20,$18,16
	.set	macro
	.set	reorder

	move	$4,$20
	.set	noreorder
	.set	nomacro
	jal	install_sigtramp
	li	$5,4119			# 0x1017
	.set	macro
	.set	reorder

	move	$16,$2
	addiu	$19,$18,24
	move	$4,$17
	.set	noreorder
	.set	nomacro
	jal	setup_sigcontext
	move	$5,$19
	.set	macro
	.set	reorder

	or	$16,$16,$2
	addiu	$4,$18,616
	move	$5,$22
	li	$6,16			# 0x10
#APP
 # 489 "arch/mips/kernel/signal.c" 1
	jal	__copy_user
	
 # 0 "" 2
#NO_APP
	or	$16,$16,$6
	.set	noreorder
	.set	nomacro
	bne	$16,$0,$L51
	move	$4,$23
	.set	macro
	.set	reorder

	sw	$23,40($17)
	sw	$0,44($17)
	sw	$19,48($17)
	sw	$18,140($17)
	sw	$20,148($17)
	lw	$2,4($21)
	sw	$2,124($17)
	sw	$2,172($17)
	move	$2,$0
$L50:
	lw	$31,52($sp)
	lw	$23,48($sp)
	lw	$22,44($sp)
	lw	$21,40($sp)
	lw	$20,36($sp)
	lw	$19,32($sp)
	lw	$18,28($sp)
	lw	$17,24($sp)
	lw	$16,20($sp)
	.set	noreorder
	.set	nomacro
	j	$31
	addiu	$sp,$sp,56
	.set	macro
	.set	reorder

	.align	5
$L49:
	move	$4,$23
$L51:
	.set	noreorder
	.set	nomacro
	jal	force_sigsegv
	lw	$5,0($28)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L50
	li	$2,-14			# 0xfffffffffffffff2
	.set	macro
	.set	reorder

	.end	setup_frame
	.size	setup_frame, .-setup_frame
	.section	.text.unlikely.setup_frame
$LCOLDE6:
	.section	.text.setup_frame
$LHOTE6:
	.section	.text.unlikely.sys_sigsuspend,"ax",@progbits
	.align	2
$LCOLDB7:
	.section	.text.sys_sigsuspend,"ax",@progbits
$LHOTB7:
	.align	2
	.align	5
	.globl	sys_sigsuspend
	.set	nomips16
	.ent	sys_sigsuspend
	.type	sys_sigsuspend, @function
sys_sigsuspend:
	.frame	$sp,40,$31		# vars= 16, regs= 1/0, args= 16, gp= 0
	.mask	0x80000000,-4
	.fmask	0x00000000,0
	addiu	$sp,$sp,-40
	sw	$31,36($sp)
	sw	$4,40($sp)
	sw	$5,44($sp)
	sw	$6,48($sp)
	sw	$7,52($sp)
	lw	$5,80($sp)
	addiu	$3,$5,16
	or	$3,$3,$5
	lw	$2,24($28)
	and	$3,$3,$2
	.set	noreorder
	.set	nomacro
	bne	$3,$0,$L53
	li	$2,-14			# 0xfffffffffffffff2
	.set	macro
	.set	reorder

	addiu	$4,$sp,16
	li	$6,16			# 0x10
#APP
 # 295 "arch/mips/kernel/signal.c" 1
	.set	noreorder
	jal	__copy_user
	.set	noat
	addu	$1, $5, $6
	.set	at
	.set	reorder
 # 0 "" 2
#NO_APP
	.set	noreorder
	.set	nomacro
	bne	$6,$0,$L56
	lw	$31,36($sp)
	.set	macro
	.set	reorder

	li	$2,-4259840			# 0xffffffffffbf0000
	ori	$2,$2,0xfeff
	lw	$3,16($sp)
	and	$2,$3,$2
	sw	$2,16($sp)
#APP
 # 102 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/irqflags.h" 1
	raw_local_irq_disable
 # 0 "" 2
#NO_APP
	lw	$2,0($28)
	lw	$7,940($2)
	lw	$6,944($2)
	lw	$5,948($2)
	lw	$4,952($2)
	sw	$7,972($2)
	sw	$6,976($2)
	sw	$5,980($2)
	sw	$4,984($2)
	lw	$2,0($28)
	lw	$3,16($sp)
	sw	$3,940($2)
	lw	$3,20($sp)
	sw	$3,944($2)
	lw	$3,24($sp)
	sw	$3,948($2)
	lw	$3,28($sp)
	.set	noreorder
	.set	nomacro
	jal	recalc_sigpending
	sw	$3,952($2)
	.set	macro
	.set	reorder

#APP
 # 52 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/irqflags.h" 1
	raw_local_irq_enable
 # 0 "" 2
#NO_APP
	lw	$2,0($28)
	li	$3,1			# 0x1
	sw	$3,0($2)
	jal	schedule
	li	$2,-1			# 0xffffffffffffffff
#APP
 # 81 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bitops.h" 1
	1:	ll	$3, 8($28)			# set_bit	
	ins    $3, $2, 9, 1				
	sc	$3, 8($28)					
	beqz	$3, 2f					
	.subsection 2					
2:	b	1b					
	.previous					

 # 0 "" 2
#NO_APP
	li	$2,-514			# 0xfffffffffffffdfe
$L53:
	lw	$31,36($sp)
$L56:
	.set	noreorder
	.set	nomacro
	j	$31
	addiu	$sp,$sp,40
	.set	macro
	.set	reorder

	.end	sys_sigsuspend
	.size	sys_sigsuspend, .-sys_sigsuspend
	.section	.text.unlikely.sys_sigsuspend
$LCOLDE7:
	.section	.text.sys_sigsuspend
$LHOTE7:
	.section	.text.unlikely.sys_rt_sigsuspend,"ax",@progbits
	.align	2
$LCOLDB8:
	.section	.text.sys_rt_sigsuspend,"ax",@progbits
$LHOTB8:
	.align	2
	.align	5
	.globl	sys_rt_sigsuspend
	.set	nomips16
	.ent	sys_rt_sigsuspend
	.type	sys_rt_sigsuspend, @function
sys_rt_sigsuspend:
	.frame	$sp,40,$31		# vars= 16, regs= 1/0, args= 16, gp= 0
	.mask	0x80000000,-4
	.fmask	0x00000000,0
	addiu	$sp,$sp,-40
	sw	$31,36($sp)
	sw	$4,40($sp)
	sw	$5,44($sp)
	sw	$6,48($sp)
	sw	$7,52($sp)
	li	$3,16			# 0x10
	lw	$4,84($sp)
	.set	noreorder
	.set	nomacro
	beq	$4,$3,$L62
	li	$2,-22			# 0xffffffffffffffea
	.set	macro
	.set	reorder

$L58:
	lw	$31,36($sp)
$L63:
	.set	noreorder
	.set	nomacro
	j	$31
	addiu	$sp,$sp,40
	.set	macro
	.set	reorder

	.align	5
$L62:
	lw	$5,80($sp)
	addiu	$3,$5,16
	or	$3,$3,$5
	lw	$2,24($28)
	and	$3,$3,$2
	.set	noreorder
	.set	nomacro
	bne	$3,$0,$L58
	li	$2,-14			# 0xfffffffffffffff2
	.set	macro
	.set	reorder

	addiu	$4,$sp,16
	li	$6,16			# 0x10
#APP
 # 324 "arch/mips/kernel/signal.c" 1
	.set	noreorder
	jal	__copy_user
	.set	noat
	addu	$1, $5, $6
	.set	at
	.set	reorder
 # 0 "" 2
#NO_APP
	.set	noreorder
	.set	nomacro
	bne	$6,$0,$L63
	lw	$31,36($sp)
	.set	macro
	.set	reorder

	li	$2,-4259840			# 0xffffffffffbf0000
	ori	$2,$2,0xfeff
	lw	$3,16($sp)
	and	$2,$3,$2
	sw	$2,16($sp)
#APP
 # 102 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/irqflags.h" 1
	raw_local_irq_disable
 # 0 "" 2
#NO_APP
	lw	$2,0($28)
	lw	$7,940($2)
	lw	$6,944($2)
	lw	$5,948($2)
	lw	$4,952($2)
	sw	$7,972($2)
	sw	$6,976($2)
	sw	$5,980($2)
	sw	$4,984($2)
	lw	$2,0($28)
	lw	$3,16($sp)
	sw	$3,940($2)
	lw	$3,20($sp)
	sw	$3,944($2)
	lw	$3,24($sp)
	sw	$3,948($2)
	lw	$3,28($sp)
	.set	noreorder
	.set	nomacro
	jal	recalc_sigpending
	sw	$3,952($2)
	.set	macro
	.set	reorder

#APP
 # 52 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/irqflags.h" 1
	raw_local_irq_enable
 # 0 "" 2
#NO_APP
	lw	$2,0($28)
	li	$3,1			# 0x1
	sw	$3,0($2)
	jal	schedule
	li	$2,-1			# 0xffffffffffffffff
#APP
 # 81 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bitops.h" 1
	1:	ll	$3, 8($28)			# set_bit	
	ins    $3, $2, 9, 1				
	sc	$3, 8($28)					
	beqz	$3, 2f					
	.subsection 2					
2:	b	1b					
	.previous					

 # 0 "" 2
#NO_APP
	.set	noreorder
	.set	nomacro
	j	$L58
	li	$2,-514			# 0xfffffffffffffdfe
	.set	macro
	.set	reorder

	.end	sys_rt_sigsuspend
	.size	sys_rt_sigsuspend, .-sys_rt_sigsuspend
	.section	.text.unlikely.sys_rt_sigsuspend
$LCOLDE8:
	.section	.text.sys_rt_sigsuspend
$LHOTE8:
	.section	.text.unlikely.sys_sigaction,"ax",@progbits
	.align	2
$LCOLDB9:
	.section	.text.sys_sigaction,"ax",@progbits
$LHOTB9:
	.align	2
	.align	5
	.globl	sys_sigaction
	.set	nomips16
	.ent	sys_sigaction
	.type	sys_sigaction, @function
sys_sigaction:
	.frame	$sp,80,$31		# vars= 48, regs= 3/0, args= 16, gp= 0
	.mask	0x80030000,-4
	.fmask	0x00000000,0
	addiu	$sp,$sp,-80
	sw	$31,76($sp)
	sw	$17,72($sp)
	sw	$16,68($sp)
	move	$16,$4
	.set	noreorder
	.set	nomacro
	beq	$5,$0,$L68
	move	$17,$6
	.set	macro
	.set	reorder

	addiu	$3,$5,24
	or	$3,$3,$5
	lw	$2,24($28)
	and	$3,$3,$2
	.set	noreorder
	.set	nomacro
	bne	$3,$0,$L66
	li	$2,-14			# 0xfffffffffffffff2
	.set	macro
	.set	reorder

	move	$2,$0
	move	$3,$2
#APP
 # 353 "arch/mips/kernel/signal.c" 1
	1:	lw	$4, 4($5)				
2:							
	.section .fixup,"ax"				
3:	li	$3, -14					
	j	2b					
	.previous					
	.section __ex_table,"a"			
	.word	1b, 3b				
	.previous					

 # 0 "" 2
#NO_APP
	sw	$4,20($sp)
	move	$4,$2
#APP
 # 354 "arch/mips/kernel/signal.c" 1
	1:	lw	$6, 0($5)				
2:							
	.section .fixup,"ax"				
3:	li	$4, -14					
	j	2b					
	.previous					
	.section __ex_table,"a"			
	.word	1b, 3b				
	.previous					

 # 0 "" 2
#NO_APP
	sw	$6,16($sp)
	or	$3,$4,$3
#APP
 # 355 "arch/mips/kernel/signal.c" 1
	1:	lw	$4, 8($5)				
2:							
	.section .fixup,"ax"				
3:	li	$2, -14					
	j	2b					
	.previous					
	.section __ex_table,"a"			
	.word	1b, 3b				
	.previous					

 # 0 "" 2
#NO_APP
	or	$3,$3,$2
	.set	noreorder
	.set	nomacro
	bne	$3,$0,$L66
	li	$2,-14			# 0xfffffffffffffff2
	.set	macro
	.set	reorder

	sw	$4,24($sp)
	addiu	$4,$sp,28
	move	$5,$0
	.set	noreorder
	.set	nomacro
	jal	memset
	li	$6,12			# 0xc
	.set	macro
	.set	reorder

	addiu	$5,$sp,16
$L65:
	move	$4,$16
	addiu	$6,$sp,40
	.set	noreorder
	.set	nomacro
	jal	do_sigaction
	movz	$6,$0,$17
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L74
	lw	$31,76($sp)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	beq	$17,$0,$L66
	addiu	$3,$17,24
	.set	macro
	.set	reorder

	or	$3,$3,$17
	lw	$4,24($28)
	and	$3,$3,$4
	.set	noreorder
	.set	nomacro
	bne	$3,$0,$L72
	move	$4,$3
	.set	macro
	.set	reorder

	lw	$5,40($sp)
#APP
 # 367 "arch/mips/kernel/signal.c" 1
	1:	sw	$5, 0($17)		# __put_user_asm
2:							
	.section	.fixup,"ax"			
3:	li	$4, -14					
	j	2b					
	.previous					
	.section	__ex_table,"a"		
	.word	1b, 3b				
	.previous					

 # 0 "" 2
#NO_APP
	move	$5,$3
	lw	$6,44($sp)
#APP
 # 368 "arch/mips/kernel/signal.c" 1
	1:	sw	$6, 4($17)		# __put_user_asm
2:							
	.section	.fixup,"ax"			
3:	li	$5, -14					
	j	2b					
	.previous					
	.section	__ex_table,"a"		
	.word	1b, 3b				
	.previous					

 # 0 "" 2
#NO_APP
	or	$5,$5,$4
	move	$4,$3
	lw	$6,48($sp)
#APP
 # 369 "arch/mips/kernel/signal.c" 1
	1:	sw	$6, 8($17)		# __put_user_asm
2:							
	.section	.fixup,"ax"			
3:	li	$4, -14					
	j	2b					
	.previous					
	.section	__ex_table,"a"		
	.word	1b, 3b				
	.previous					

 # 0 "" 2
#NO_APP
	or	$4,$5,$4
	move	$5,$3
#APP
 # 370 "arch/mips/kernel/signal.c" 1
	1:	sw	$0, 12($17)		# __put_user_asm
2:							
	.section	.fixup,"ax"			
3:	li	$5, -14					
	j	2b					
	.previous					
	.section	__ex_table,"a"		
	.word	1b, 3b				
	.previous					

 # 0 "" 2
#NO_APP
	or	$5,$4,$5
	move	$4,$3
#APP
 # 371 "arch/mips/kernel/signal.c" 1
	1:	sw	$0, 16($17)		# __put_user_asm
2:							
	.section	.fixup,"ax"			
3:	li	$4, -14					
	j	2b					
	.previous					
	.section	__ex_table,"a"		
	.word	1b, 3b				
	.previous					

 # 0 "" 2
#NO_APP
	or	$4,$5,$4
#APP
 # 372 "arch/mips/kernel/signal.c" 1
	1:	sw	$0, 20($17)		# __put_user_asm
2:							
	.section	.fixup,"ax"			
3:	li	$3, -14					
	j	2b					
	.previous					
	.section	__ex_table,"a"		
	.word	1b, 3b				
	.previous					

 # 0 "" 2
#NO_APP
	or	$3,$4,$3
	li	$6,-14			# 0xfffffffffffffff2
	movn	$2,$6,$3
$L66:
	lw	$31,76($sp)
$L74:
	lw	$17,72($sp)
	lw	$16,68($sp)
	.set	noreorder
	.set	nomacro
	j	$31
	addiu	$sp,$sp,80
	.set	macro
	.set	reorder

	.align	5
$L68:
	.set	noreorder
	.set	nomacro
	j	$L65
	move	$5,$0
	.set	macro
	.set	reorder

$L72:
	.set	noreorder
	.set	nomacro
	j	$L66
	li	$2,-14			# 0xfffffffffffffff2
	.set	macro
	.set	reorder

	.end	sys_sigaction
	.size	sys_sigaction, .-sys_sigaction
	.section	.text.unlikely.sys_sigaction
$LCOLDE9:
	.section	.text.sys_sigaction
$LHOTE9:
	.section	.text.unlikely.sys_sigaltstack,"ax",@progbits
	.align	2
$LCOLDB10:
	.section	.text.sys_sigaltstack,"ax",@progbits
$LHOTB10:
	.align	2
	.align	5
	.globl	sys_sigaltstack
	.set	nomips16
	.ent	sys_sigaltstack
	.type	sys_sigaltstack, @function
sys_sigaltstack:
	.frame	$sp,24,$31		# vars= 0, regs= 1/0, args= 16, gp= 0
	.mask	0x80000000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	addiu	$sp,$sp,-24
	sw	$31,20($sp)
	sw	$4,24($sp)
	sw	$5,28($sp)
	sw	$6,32($sp)
	sw	$7,36($sp)
	lw	$4,64($sp)
	lw	$5,68($sp)
	jal	do_sigaltstack
	lw	$6,164($sp)

	lw	$31,20($sp)
	j	$31
	addiu	$sp,$sp,24

	.set	macro
	.set	reorder
	.end	sys_sigaltstack
	.size	sys_sigaltstack, .-sys_sigaltstack
	.section	.text.unlikely.sys_sigaltstack
$LCOLDE10:
	.section	.text.sys_sigaltstack
$LHOTE10:
	.section	.text.unlikely.sys_sigreturn,"ax",@progbits
	.align	2
$LCOLDB11:
	.section	.text.sys_sigreturn,"ax",@progbits
$LHOTB11:
	.align	2
	.align	5
	.globl	sys_sigreturn
	.set	nomips16
	.ent	sys_sigreturn
	.type	sys_sigreturn, @function
sys_sigreturn:
	.frame	$sp,40,$31		# vars= 16, regs= 2/0, args= 16, gp= 0
	.mask	0x80010000,-4
	.fmask	0x00000000,0
	addiu	$sp,$sp,-40
	sw	$31,36($sp)
	sw	$16,32($sp)
	sw	$4,40($sp)
	sw	$5,44($sp)
	sw	$6,48($sp)
	sw	$7,52($sp)
	lw	$16,180($sp)
	addiu	$2,$16,632
	or	$2,$2,$16
	lw	$3,24($28)
	and	$2,$2,$3
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L77
	addiu	$4,$sp,16
	.set	macro
	.set	reorder

	addiu	$5,$16,616
	li	$6,16			# 0x10
#APP
 # 400 "arch/mips/kernel/signal.c" 1
	.set	noreorder
	jal	__copy_user
	.set	noat
	addu	$1, $5, $6
	.set	at
	.set	reorder
 # 0 "" 2
#NO_APP
	.set	noreorder
	.set	nomacro
	beq	$6,$0,$L79
	li	$2,-4259840			# 0xffffffffffbf0000
	.set	macro
	.set	reorder

$L77:
	li	$4,11			# 0xb
$L81:
	.set	noreorder
	.set	nomacro
	jal	force_sig
	lw	$5,0($28)
	.set	macro
	.set	reorder

	lw	$31,36($sp)
	lw	$16,32($sp)
	.set	noreorder
	.set	nomacro
	j	$31
	addiu	$sp,$sp,40
	.set	macro
	.set	reorder

	.align	5
$L79:
	ori	$2,$2,0xfeff
	lw	$3,16($sp)
	and	$2,$3,$2
	sw	$2,16($sp)
#APP
 # 102 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/irqflags.h" 1
	raw_local_irq_disable
 # 0 "" 2
#NO_APP
	lw	$2,0($28)
	lw	$3,16($sp)
	sw	$3,940($2)
	lw	$3,20($sp)
	sw	$3,944($2)
	lw	$3,24($sp)
	sw	$3,948($2)
	lw	$3,28($sp)
	.set	noreorder
	.set	nomacro
	jal	recalc_sigpending
	sw	$3,952($2)
	.set	macro
	.set	reorder

#APP
 # 52 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/irqflags.h" 1
	raw_local_irq_enable
 # 0 "" 2
#NO_APP
	addiu	$4,$sp,40
	.set	noreorder
	.set	nomacro
	jal	restore_sigcontext
	addiu	$5,$16,24
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	bltz	$2,$L81
	li	$4,11			# 0xb
	.set	macro
	.set	reorder

	bne	$2,$0,$L80
	addiu	$2,$sp,40
$L82:
#APP
 # 418 "arch/mips/kernel/signal.c" 1
	move	$29, $2
	j	syscall_exit
 # 0 "" 2
#NO_APP
	.set	noreorder
	.set	nomacro
	j	$L81
	li	$4,11			# 0xb
	.set	macro
	.set	reorder

	.align	5
$L80:
	move	$4,$2
	.set	noreorder
	.set	nomacro
	jal	force_sig
	lw	$5,0($28)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L82
	addiu	$2,$sp,40
	.set	macro
	.set	reorder

	.end	sys_sigreturn
	.size	sys_sigreturn, .-sys_sigreturn
	.section	.text.unlikely.sys_sigreturn
$LCOLDE11:
	.section	.text.sys_sigreturn
$LHOTE11:
	.section	.text.unlikely.sys_rt_sigreturn,"ax",@progbits
	.align	2
$LCOLDB12:
	.section	.text.sys_rt_sigreturn,"ax",@progbits
$LHOTB12:
	.align	2
	.align	5
	.globl	sys_rt_sigreturn
	.set	nomips16
	.ent	sys_rt_sigreturn
	.type	sys_rt_sigreturn, @function
sys_rt_sigreturn:
	.frame	$sp,56,$31		# vars= 32, regs= 2/0, args= 16, gp= 0
	.mask	0x80010000,-4
	.fmask	0x00000000,0
	addiu	$sp,$sp,-56
	sw	$31,52($sp)
	sw	$16,48($sp)
	sw	$4,56($sp)
	sw	$5,60($sp)
	sw	$6,64($sp)
	sw	$7,68($sp)
	lw	$16,196($sp)
	addiu	$2,$16,784
	or	$2,$2,$16
	lw	$3,24($28)
	and	$2,$2,$3
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L84
	addiu	$4,$sp,16
	.set	macro
	.set	reorder

	addiu	$5,$16,768
	li	$6,16			# 0x10
#APP
 # 440 "arch/mips/kernel/signal.c" 1
	.set	noreorder
	jal	__copy_user
	.set	noat
	addu	$1, $5, $6
	.set	at
	.set	reorder
 # 0 "" 2
#NO_APP
	.set	noreorder
	.set	nomacro
	beq	$6,$0,$L86
	li	$2,-4259840			# 0xffffffffffbf0000
	.set	macro
	.set	reorder

$L84:
	li	$4,11			# 0xb
$L88:
	.set	noreorder
	.set	nomacro
	jal	force_sig
	lw	$5,0($28)
	.set	macro
	.set	reorder

	lw	$31,52($sp)
	lw	$16,48($sp)
	.set	noreorder
	.set	nomacro
	j	$31
	addiu	$sp,$sp,56
	.set	macro
	.set	reorder

	.align	5
$L86:
	ori	$2,$2,0xfeff
	lw	$3,16($sp)
	and	$2,$3,$2
	sw	$2,16($sp)
#APP
 # 102 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/irqflags.h" 1
	raw_local_irq_disable
 # 0 "" 2
#NO_APP
	lw	$2,0($28)
	lw	$3,16($sp)
	sw	$3,940($2)
	lw	$3,20($sp)
	sw	$3,944($2)
	lw	$3,24($sp)
	sw	$3,948($2)
	lw	$3,28($sp)
	.set	noreorder
	.set	nomacro
	jal	recalc_sigpending
	sw	$3,952($2)
	.set	macro
	.set	reorder

#APP
 # 52 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/irqflags.h" 1
	raw_local_irq_enable
 # 0 "" 2
#NO_APP
	addiu	$4,$sp,56
	.set	noreorder
	.set	nomacro
	jal	restore_sigcontext
	addiu	$5,$16,176
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	bltz	$2,$L88
	li	$4,11			# 0xb
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L87
	move	$4,$2
	.set	macro
	.set	reorder

	addiu	$4,$sp,32
$L89:
	addiu	$5,$16,160
	li	$6,12			# 0xc
#APP
 # 455 "arch/mips/kernel/signal.c" 1
	.set	noreorder
	jal	__copy_user
	.set	noat
	addu	$1, $5, $6
	.set	at
	.set	reorder
 # 0 "" 2
#NO_APP
	.set	noreorder
	.set	nomacro
	bne	$6,$0,$L84
	addiu	$4,$sp,32
	.set	macro
	.set	reorder

	move	$5,$0
	.set	noreorder
	.set	nomacro
	jal	do_sigaltstack
	lw	$6,196($sp)
	.set	macro
	.set	reorder

	addiu	$2,$sp,56
#APP
 # 464 "arch/mips/kernel/signal.c" 1
	move	$29, $2
	j	syscall_exit
 # 0 "" 2
#NO_APP
	.set	noreorder
	.set	nomacro
	j	$L88
	li	$4,11			# 0xb
	.set	macro
	.set	reorder

	.align	5
$L87:
	.set	noreorder
	.set	nomacro
	jal	force_sig
	lw	$5,0($28)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L89
	addiu	$4,$sp,32
	.set	macro
	.set	reorder

	.end	sys_rt_sigreturn
	.size	sys_rt_sigreturn, .-sys_rt_sigreturn
	.section	.text.unlikely.sys_rt_sigreturn
$LCOLDE12:
	.section	.text.sys_rt_sigreturn
$LHOTE12:
	.section	.text.unlikely.do_notify_resume,"ax",@progbits
	.align	2
$LCOLDB13:
	.section	.text.do_notify_resume,"ax",@progbits
$LHOTB13:
	.align	2
	.align	5
	.globl	do_notify_resume
	.set	nomips16
	.ent	do_notify_resume
	.type	do_notify_resume, @function
do_notify_resume:
	.frame	$sp,192,$31		# vars= 152, regs= 4/0, args= 24, gp= 0
	.mask	0x80070000,-4
	.fmask	0x00000000,0
	addiu	$sp,$sp,-192
	sw	$31,188($sp)
	sw	$18,184($sp)
	sw	$17,180($sp)
	sw	$16,176($sp)
	andi	$6,$6,0x202
	.set	noreorder
	.set	nomacro
	bne	$6,$0,$L107
	move	$16,$4
	.set	macro
	.set	reorder

$L90:
	lw	$31,188($sp)
$L110:
	lw	$18,184($sp)
$L111:
	lw	$17,180($sp)
	lw	$16,176($sp)
	.set	noreorder
	.set	nomacro
	j	$31
	addiu	$sp,$sp,192
	.set	macro
	.set	reorder

	.align	5
$L107:
	lw	$3,152($4)
	andi	$3,$3,0x18
	li	$2,16			# 0x10
	.set	noreorder
	.set	nomacro
	bne	$3,$2,$L110
	lw	$31,188($sp)
	.set	macro
	.set	reorder

	lw	$3,8($28)
	ext	$3,$3,9,1
	beq	$3,$0,$L92
	lw	$18,0($28)
	addiu	$18,$18,972
$L93:
	addiu	$4,$sp,48
	addiu	$5,$sp,24
	move	$6,$16
	.set	noreorder
	.set	nomacro
	jal	get_signal_to_deliver
	move	$7,$0
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	blez	$2,$L94
	move	$17,$2
	.set	macro
	.set	reorder

	lw	$2,24($16)
	li	$3,513			# 0x201
	.set	noreorder
	.set	nomacro
	beq	$2,$3,$L97
	sltu	$3,$2,514
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	beq	$3,$0,$L99
	li	$3,514			# 0x202
	.set	macro
	.set	reorder

	li	$3,512			# 0x200
	.set	noreorder
	.set	nomacro
	beq	$2,$3,$L108
	lw	$2,24($sp)
	.set	macro
	.set	reorder

$L95:
	sw	$0,24($16)
	lw	$2,24($sp)
	andi	$2,$2,0x8
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L100
	addiu	$4,$sp,24
	.set	macro
	.set	reorder

	lw	$2,0($28)
	lw	$2,916($2)
	addiu	$3,$sp,48
	sw	$3,16($sp)
	lw	$2,4($2)
	move	$5,$16
	move	$6,$17
	.set	noreorder
	.set	nomacro
	jalr	$2
	move	$7,$18
	.set	macro
	.set	reorder

	move	$16,$2
$L101:
#APP
 # 102 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/irqflags.h" 1
	raw_local_irq_disable
 # 0 "" 2
#NO_APP
	lw	$2,0($28)
	lw	$4,948($2)
	lw	$6,952($2)
	lw	$5,44($sp)
	or	$5,$6,$5
	sw	$5,952($2)
	lw	$5,40($sp)
	or	$4,$5,$4
	sw	$4,948($2)
	lw	$5,944($2)
	lw	$4,36($sp)
	or	$4,$5,$4
	sw	$4,944($2)
	lw	$5,940($2)
	lw	$4,32($sp)
	or	$4,$5,$4
	sw	$4,940($2)
	lw	$2,24($sp)
	ext	$2,$2,30,1
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L102
	addiu	$17,$17,-1
	.set	macro
	.set	reorder

	lw	$3,0($28)
	srl	$2,$17,5
	sll	$2,$2,2
	addu	$2,$3,$2
	li	$3,1			# 0x1
	sll	$17,$3,$17
	lw	$3,940($2)
	or	$17,$3,$17
	sw	$17,940($2)
$L102:
	jal	recalc_sigpending
#APP
 # 52 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/irqflags.h" 1
	raw_local_irq_enable
 # 0 "" 2
#NO_APP
	.set	noreorder
	.set	nomacro
	bne	$16,$0,$L110
	lw	$31,188($sp)
	.set	macro
	.set	reorder

	lw	$3,8($28)
	ext	$3,$3,9,1
	.set	noreorder
	.set	nomacro
	beq	$3,$0,$L111
	lw	$18,184($sp)
	.set	macro
	.set	reorder

#APP
 # 146 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bitops.h" 1
	1:	ll	$3, 8($28)			# clear_bit	
	ins    $3, $0, 9, 1				
	sc	$3, 8($28)					
	beqz	$3, 2f					
	.subsection 2					
2:	b	1b					
	.previous					

 # 0 "" 2
#NO_APP
	.set	noreorder
	.set	nomacro
	j	$L110
	lw	$31,188($sp)
	.set	macro
	.set	reorder

	.align	5
$L92:
	lw	$18,0($28)
	.set	noreorder
	.set	nomacro
	j	$L93
	addiu	$18,$18,940
	.set	macro
	.set	reorder

	.align	5
$L94:
	lw	$2,24($16)
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L103
	li	$3,514			# 0x202
	.set	macro
	.set	reorder

	lw	$2,32($16)
	.set	noreorder
	.set	nomacro
	beq	$2,$3,$L104
	li	$3,512			# 0x200
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	beq	$2,$3,$L104
	li	$3,513			# 0x201
	.set	macro
	.set	reorder

	beq	$2,$3,$L104
$L105:
	li	$3,516			# 0x204
	beq	$2,$3,$L109
$L106:
	sw	$0,24($16)
$L103:
	lw	$3,8($28)
	ext	$3,$3,9,1
	beq	$3,$0,$L90
#APP
 # 146 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bitops.h" 1
	1:	ll	$3, 8($28)			# clear_bit	
	ins    $3, $0, 9, 1				
	sc	$3, 8($28)					
	beqz	$3, 2f					
	.subsection 2					
2:	b	1b					
	.previous					

 # 0 "" 2
#NO_APP
	lw	$5,0($28)
	li	$4,3			# 0x3
	addiu	$5,$5,972
	.set	noreorder
	.set	nomacro
	jal	sigprocmask
	move	$6,$0
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L110
	lw	$31,188($sp)
	.set	macro
	.set	reorder

	.align	5
$L99:
	.set	noreorder
	.set	nomacro
	beq	$2,$3,$L98
	li	$3,516			# 0x204
	.set	macro
	.set	reorder

	bne	$2,$3,$L95
$L98:
	li	$2,4			# 0x4
	.set	noreorder
	.set	nomacro
	j	$L95
	sw	$2,32($16)
	.set	macro
	.set	reorder

$L109:
	lw	$2,0($28)
	lw	$2,916($2)
	lw	$2,8($2)
	sw	$2,32($16)
	lw	$2,128($16)
	sw	$2,52($16)
	lw	$2,172($16)
	addiu	$2,$2,-4
	.set	noreorder
	.set	nomacro
	j	$L106
	sw	$2,172($16)
	.set	macro
	.set	reorder

	.align	5
$L100:
	lw	$2,0($28)
	lw	$2,916($2)
	lw	$2,0($2)
	move	$5,$16
	move	$6,$17
	.set	noreorder
	.set	nomacro
	jalr	$2
	move	$7,$18
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L101
	move	$16,$2
	.set	macro
	.set	reorder

	.align	5
$L97:
	lw	$2,128($16)
	sw	$2,52($16)
	lw	$2,172($16)
	addiu	$2,$2,-8
	.set	noreorder
	.set	nomacro
	j	$L95
	sw	$2,172($16)
	.set	macro
	.set	reorder

	.align	5
$L104:
	lw	$3,128($16)
	sw	$3,52($16)
	lw	$3,172($16)
	addiu	$3,$3,-8
	.set	noreorder
	.set	nomacro
	j	$L105
	sw	$3,172($16)
	.set	macro
	.set	reorder

$L108:
	ext	$2,$2,28,1
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L97
	li	$2,4			# 0x4
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L95
	sw	$2,32($16)
	.set	macro
	.set	reorder

	.end	do_notify_resume
	.size	do_notify_resume, .-do_notify_resume
	.section	.text.unlikely.do_notify_resume
$LCOLDE13:
	.section	.text.do_notify_resume
$LHOTE13:
	.globl	mips_abi
	.data
	.align	2
	.type	mips_abi, @object
	.size	mips_abi, 12
mips_abi:
	.word	setup_frame
	.word	setup_rt_frame
	.word	4253
	.ident	"GCC: (Buildroot 2011.08) 4.6.1"
