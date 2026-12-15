	.file	1 "ptrace.c"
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
	.section	.text.unlikely.ptrace_disable,"ax",@progbits
	.align	2
$LCOLDB0:
	.section	.text.ptrace_disable,"ax",@progbits
$LHOTB0:
	.align	2
	.align	5
	.globl	ptrace_disable
	.set	nomips16
	.ent	ptrace_disable
	.type	ptrace_disable, @function
ptrace_disable:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	lw	$2,4($4)
#APP
 # 146 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bitops.h" 1
	1:	ll	$3, 8($2)			# clear_bit	
	ins    $3, $0, 25, 1				
	sc	$3, 8($2)					
	beqz	$3, 2f					
	.subsection 2					
2:	b	1b					
	.previous					

 # 0 "" 2
#NO_APP
	j	$31
	.end	ptrace_disable
	.size	ptrace_disable, .-ptrace_disable
	.section	.text.unlikely.ptrace_disable
$LCOLDE0:
	.section	.text.ptrace_disable
$LHOTE0:
	.section	.text.unlikely.ptrace_getregs,"ax",@progbits
	.align	2
$LCOLDB1:
	.section	.text.ptrace_getregs,"ax",@progbits
$LHOTB1:
	.align	2
	.align	5
	.globl	ptrace_getregs
	.set	nomips16
	.ent	ptrace_getregs
	.type	ptrace_getregs, @function
ptrace_getregs:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	move	$3,$5
	addiu	$8,$5,304
	or	$8,$8,$5
	lw	$2,24($28)
	and	$8,$8,$2
	.set	noreorder
	.set	nomacro
	bne	$8,$0,$L8
	li	$2,-5			# 0xfffffffffffffffb
	.set	macro
	.set	reorder

	lw	$4,4($4)
	addiu	$4,$4,16176
	move	$2,$0
	move	$10,$0
	li	$9,128			# 0x80
	.align	5
$L4:
	addu	$8,$4,$2
	lw	$7,24($8)
	sra	$6,$7,31
	move	$8,$10
#APP
 # 69 "arch/mips/kernel/ptrace.c" 1
	1:	sw	$6, ($3)	# __put_user_asm_ll32	
2:	sw	$7, 4($3)				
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
	addiu	$2,$2,4
	.set	noreorder
	.set	nomacro
	bne	$2,$9,$L4
	addiu	$3,$3,8
	.set	macro
	.set	reorder

	move	$6,$0
	lw	$3,160($4)
	sra	$2,$3,31
	addiu	$8,$5,256
	move	$7,$6
#APP
 # 70 "arch/mips/kernel/ptrace.c" 1
	1:	sw	$2, ($8)	# __put_user_asm_ll32	
2:	sw	$3, 4($8)				
3:							
	.section	.fixup,"ax"			
4:	li	$7, -14					
	j	3b					
	.previous					
	.section	__ex_table,"a"		
	.word	1b, 4b				
	.word	2b, 4b				
	.previous
 # 0 "" 2
#NO_APP
	lw	$3,156($4)
	sra	$2,$3,31
	addiu	$8,$5,264
	move	$7,$6
#APP
 # 71 "arch/mips/kernel/ptrace.c" 1
	1:	sw	$2, ($8)	# __put_user_asm_ll32	
2:	sw	$3, 4($8)				
3:							
	.section	.fixup,"ax"			
4:	li	$7, -14					
	j	3b					
	.previous					
	.section	__ex_table,"a"		
	.word	1b, 4b				
	.word	2b, 4b				
	.previous
 # 0 "" 2
#NO_APP
	lw	$3,172($4)
	sra	$2,$3,31
	addiu	$8,$5,272
	move	$7,$6
#APP
 # 72 "arch/mips/kernel/ptrace.c" 1
	1:	sw	$2, ($8)	# __put_user_asm_ll32	
2:	sw	$3, 4($8)				
3:							
	.section	.fixup,"ax"			
4:	li	$7, -14					
	j	3b					
	.previous					
	.section	__ex_table,"a"		
	.word	1b, 4b				
	.word	2b, 4b				
	.previous
 # 0 "" 2
#NO_APP
	lw	$3,164($4)
	sra	$2,$3,31
	addiu	$8,$5,280
	move	$7,$6
#APP
 # 73 "arch/mips/kernel/ptrace.c" 1
	1:	sw	$2, ($8)	# __put_user_asm_ll32	
2:	sw	$3, 4($8)				
3:							
	.section	.fixup,"ax"			
4:	li	$7, -14					
	j	3b					
	.previous					
	.section	__ex_table,"a"		
	.word	1b, 4b				
	.word	2b, 4b				
	.previous
 # 0 "" 2
#NO_APP
	lw	$3,152($4)
	sra	$2,$3,31
	addiu	$8,$5,288
	move	$7,$6
#APP
 # 74 "arch/mips/kernel/ptrace.c" 1
	1:	sw	$2, ($8)	# __put_user_asm_ll32	
2:	sw	$3, 4($8)				
3:							
	.section	.fixup,"ax"			
4:	li	$7, -14					
	j	3b					
	.previous					
	.section	__ex_table,"a"		
	.word	1b, 4b				
	.word	2b, 4b				
	.previous
 # 0 "" 2
#NO_APP
	lw	$3,168($4)
	sra	$2,$3,31
	addiu	$5,$5,296
#APP
 # 75 "arch/mips/kernel/ptrace.c" 1
	1:	sw	$2, ($5)	# __put_user_asm_ll32	
2:	sw	$3, 4($5)				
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
	move	$2,$0
$L8:
	j	$31
	.end	ptrace_getregs
	.size	ptrace_getregs, .-ptrace_getregs
	.section	.text.unlikely.ptrace_getregs
$LCOLDE1:
	.section	.text.ptrace_getregs
$LHOTE1:
	.section	.text.unlikely.ptrace_setregs,"ax",@progbits
	.align	2
$LCOLDB2:
	.section	.text.ptrace_setregs,"ax",@progbits
$LHOTB2:
	.align	2
	.align	5
	.globl	ptrace_setregs
	.set	nomips16
	.ent	ptrace_setregs
	.type	ptrace_setregs, @function
ptrace_setregs:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	move	$11,$5
	addiu	$3,$5,304
	or	$3,$3,$5
	lw	$2,24($28)
	and	$3,$3,$2
	.set	noreorder
	.set	nomacro
	bne	$3,$0,$L14
	li	$2,-5			# 0xfffffffffffffffb
	.set	macro
	.set	reorder

	lw	$7,4($4)
	addiu	$12,$7,16176
	addiu	$7,$7,16200
	move	$4,$0
	move	$10,$0
	li	$9,256			# 0x100
	.align	5
$L11:
	addu	$8,$4,$11
	move	$6,$10
#APP
 # 96 "arch/mips/kernel/ptrace.c" 1
	1:	lw	$2, ($8)				
2:	lw	$3, 4($8)				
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
	sw	$3,0($7)
	addiu	$4,$4,8
	.set	noreorder
	.set	nomacro
	bne	$4,$9,$L11
	addiu	$7,$7,4
	.set	macro
	.set	reorder

	move	$4,$0
	addiu	$7,$5,256
	move	$6,$4
#APP
 # 97 "arch/mips/kernel/ptrace.c" 1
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
	sw	$3,160($12)
	addiu	$7,$5,264
	move	$6,$4
#APP
 # 98 "arch/mips/kernel/ptrace.c" 1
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
	sw	$3,156($12)
	addiu	$5,$5,272
#APP
 # 99 "arch/mips/kernel/ptrace.c" 1
	1:	lw	$2, ($5)				
2:	lw	$3, 4($5)				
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
	sw	$3,172($12)
	move	$2,$0
$L14:
	j	$31
	.end	ptrace_setregs
	.size	ptrace_setregs, .-ptrace_setregs
	.section	.text.unlikely.ptrace_setregs
$LCOLDE2:
	.section	.text.ptrace_setregs
$LHOTE2:
	.section	.text.unlikely.ptrace_getfpregs,"ax",@progbits
	.align	2
$LCOLDB3:
	.section	.text.ptrace_getfpregs,"ax",@progbits
$LHOTB3:
	.align	2
	.align	5
	.globl	ptrace_getfpregs
	.set	nomips16
	.ent	ptrace_getfpregs
	.type	ptrace_getfpregs, @function
ptrace_getfpregs:
	.frame	$sp,32,$31		# vars= 0, regs= 4/0, args= 16, gp= 0
	.mask	0x80070000,-4
	.fmask	0x00000000,0
	addiu	$sp,$sp,-32
	sw	$31,28($sp)
	sw	$18,24($sp)
	sw	$17,20($sp)
	sw	$16,16($sp)
	move	$17,$4
	move	$18,$5
	move	$16,$5
	addiu	$4,$5,264
	or	$4,$4,$5
	lw	$2,24($28)
	and	$4,$4,$2
	.set	noreorder
	.set	nomacro
	bne	$4,$0,$L16
	li	$2,-5			# 0xfffffffffffffffb
	.set	macro
	.set	reorder

	lw	$2,12($17)
	andi	$2,$2,0x2000
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L17
	move	$8,$0
	.set	macro
	.set	reorder

	lw	$2,0($28)
	.set	noreorder
	.set	nomacro
	beq	$17,$2,$L29
	lui	$2,%hi(cpu_data+8)
	.set	macro
	.set	reorder

	move	$4,$0
$L32:
	move	$8,$0
$L35:
	li	$7,256			# 0x100
	addu	$2,$17,$4
$L33:
	lw	$3,580($2)
	lw	$2,576($2)
	addu	$6,$16,$4
	move	$5,$8
#APP
 # 117 "arch/mips/kernel/ptrace.c" 1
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
	addiu	$4,$4,8
	.set	noreorder
	.set	nomacro
	bne	$4,$7,$L33
	addu	$2,$17,$4
	.set	macro
	.set	reorder

	lw	$3,832($17)
$L31:
	move	$2,$0
#APP
 # 123 "arch/mips/kernel/ptrace.c" 1
	1:	sw	$3, 256($18)		# __put_user_asm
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
	lui	$2,%hi(cpu_data+8)
	lw	$2,%lo(cpu_data+8)($2)
	andi	$2,$2,0x20
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L21
	move	$3,$0
	.set	macro
	.set	reorder

	lui	$2,%hi(cpu_data+12)
	lw	$2,%lo(cpu_data+12)($2)
	andi	$2,$2,0x20
	beq	$2,$0,$L22
#APP
 # 172 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsmtregs.h" 1
		.set	push						
	.set	noreorder					
	.set	noat						
	.set	mips32r2					
	.word	0x41610001		# dvpe $1		
	move	$2, $1						
	ehb							
	.set	pop						

 # 0 "" 2
 # 183 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsmtregs.h" 1
		.set	mips64r2				
	dla	$3, 1f					
	jr.hb	$3					
	.set	mips0					
1:							

 # 0 "" 2
 # 131 "arch/mips/kernel/ptrace.c" 1
	mfc0	$4, $12
	
 # 0 "" 2
 # 1533 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsregs.h" 1
	mfc0	$5, $12
	
 # 0 "" 2
#NO_APP
	li	$3,536870912			# 0x20000000
	or	$3,$5,$3
#APP
 # 1533 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsregs.h" 1
	mtc0	$3, $12
	
 # 0 "" 2
 # 256 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/hazards.h" 1
	enable_fpu_hazard
 # 0 "" 2
 # 133 "arch/mips/kernel/ptrace.c" 1
	cfc1	$3,$0
 # 0 "" 2
 # 134 "arch/mips/kernel/ptrace.c" 1
	mtc0	$4, $12
	
 # 0 "" 2
#NO_APP
	andi	$2,$2,0x1
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L30
	move	$2,$0
	.set	macro
	.set	reorder

#APP
 # 190 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsmtregs.h" 1
		.set	push						
	.set	noreorder					
	.set	noat						
	.set	mips32r2					
	.word	0x41600021		# evpe			
	ehb							
	.set	pop						

 # 0 "" 2
	.align	5
#NO_APP
$L21:
	move	$2,$0
$L30:
#APP
 # 146 "arch/mips/kernel/ptrace.c" 1
	1:	sw	$3, 260($18)		# __put_user_asm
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
	move	$2,$0
$L16:
	lw	$31,28($sp)
	lw	$18,24($sp)
	lw	$17,20($sp)
	lw	$16,16($sp)
	.set	noreorder
	.set	nomacro
	j	$31
	addiu	$sp,$sp,32
	.set	macro
	.set	reorder

	.align	5
$L22:
#APP
 # 137 "arch/mips/kernel/ptrace.c" 1
	mfc0	$2, $12
	
 # 0 "" 2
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
 # 139 "arch/mips/kernel/ptrace.c" 1
	cfc1	$3,$0
 # 0 "" 2
 # 140 "arch/mips/kernel/ptrace.c" 1
	mtc0	$2, $12
	
 # 0 "" 2
#NO_APP
	.set	noreorder
	.set	nomacro
	j	$L30
	move	$2,$0
	.set	macro
	.set	reorder

	.align	5
$L17:
	li	$3,-1			# 0xffffffffffffffff
	li	$2,-1			# 0xffffffffffffffff
	li	$7,256			# 0x100
	addu	$6,$16,$4
$L34:
	move	$5,$8
#APP
 # 120 "arch/mips/kernel/ptrace.c" 1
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
	addiu	$4,$4,8
	.set	noreorder
	.set	nomacro
	bne	$4,$7,$L34
	addu	$6,$16,$4
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L31
	lw	$3,832($17)
	.set	macro
	.set	reorder

$L29:
	lw	$2,%lo(cpu_data+8)($2)
	andi	$2,$2,0x20
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L32
	move	$4,$0
	.set	macro
	.set	reorder

	lw	$2,8($28)
	ext	$2,$2,16,1
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L35
	move	$8,$0
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	jal	_save_fp
	move	$4,$17
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L32
	move	$4,$0
	.set	macro
	.set	reorder

	.end	ptrace_getfpregs
	.size	ptrace_getfpregs, .-ptrace_getfpregs
	.section	.text.unlikely.ptrace_getfpregs
$LCOLDE3:
	.section	.text.ptrace_getfpregs
$LHOTE3:
	.section	.text.unlikely.ptrace_setfpregs,"ax",@progbits
	.align	2
$LCOLDB4:
	.section	.text.ptrace_setfpregs,"ax",@progbits
$LHOTB4:
	.align	2
	.align	5
	.globl	ptrace_setfpregs
	.set	nomips16
	.ent	ptrace_setfpregs
	.type	ptrace_setfpregs, @function
ptrace_setfpregs:
	.frame	$sp,32,$31		# vars= 0, regs= 4/0, args= 16, gp= 0
	.mask	0x80070000,-4
	.fmask	0x00000000,0
	addiu	$sp,$sp,-32
	sw	$31,28($sp)
	sw	$18,24($sp)
	sw	$17,20($sp)
	sw	$16,16($sp)
	move	$16,$4
	move	$18,$5
	move	$17,$5
	addiu	$4,$5,264
	or	$4,$4,$5
	lw	$2,24($28)
	and	$4,$4,$2
	.set	noreorder
	.set	nomacro
	bne	$4,$0,$L37
	li	$2,-5			# 0xfffffffffffffffb
	.set	macro
	.set	reorder

	lw	$2,0($28)
	.set	noreorder
	.set	nomacro
	beq	$16,$2,$L42
	lui	$2,%hi(cpu_data+8)
	.set	macro
	.set	reorder

	move	$4,$0
$L43:
	move	$8,$0
$L44:
	li	$7,256			# 0x100
	.align	5
$L39:
	addu	$6,$17,$4
	move	$5,$8
#APP
 # 162 "arch/mips/kernel/ptrace.c" 1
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
	addu	$5,$16,$4
	sw	$2,576($5)
	addiu	$4,$4,8
	.set	noreorder
	.set	nomacro
	bne	$4,$7,$L39
	sw	$3,580($5)
	.set	macro
	.set	reorder

	move	$2,$0
#APP
 # 164 "arch/mips/kernel/ptrace.c" 1
	1:	lw	$3, 256($18)				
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
	sw	$3,832($16)
	move	$2,$0
$L37:
	lw	$31,28($sp)
	lw	$18,24($sp)
	lw	$17,20($sp)
	lw	$16,16($sp)
	.set	noreorder
	.set	nomacro
	j	$31
	addiu	$sp,$sp,32
	.set	macro
	.set	reorder

$L42:
	lw	$2,%lo(cpu_data+8)($2)
	andi	$2,$2,0x20
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L43
	move	$4,$0
	.set	macro
	.set	reorder

	lw	$2,8($28)
	ext	$2,$2,16,1
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L44
	move	$8,$0
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	jal	_save_fp
	move	$4,$16
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L43
	move	$4,$0
	.set	macro
	.set	reorder

	.end	ptrace_setfpregs
	.size	ptrace_setfpregs, .-ptrace_setfpregs
	.section	.text.unlikely.ptrace_setfpregs
$LCOLDE4:
	.section	.text.ptrace_setfpregs
$LHOTE4:
	.section	.text.unlikely.ptrace_get_watch_regs,"ax",@progbits
	.align	2
$LCOLDB5:
	.section	.text.ptrace_get_watch_regs,"ax",@progbits
$LHOTB5:
	.align	2
	.align	5
	.globl	ptrace_get_watch_regs
	.set	nomips16
	.ent	ptrace_get_watch_regs
	.type	ptrace_get_watch_regs, @function
ptrace_get_watch_regs:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	lui	$2,%hi(cpu_data+8)
	lw	$3,%lo(cpu_data+8)($2)
	andi	$3,$3,0x100
	.set	noreorder
	.set	nomacro
	beq	$3,$0,$L57
	li	$2,-5			# 0xfffffffffffffffb
	.set	macro
	.set	reorder

	lui	$2,%hi(cpu_data+100)
	lw	$13,%lo(cpu_data+100)($2)
	.set	noreorder
	.set	nomacro
	beq	$13,$0,$L57
	li	$2,-5			# 0xfffffffffffffffb
	.set	macro
	.set	reorder

	addiu	$3,$5,80
	or	$3,$3,$5
	lw	$2,24($28)
	and	$3,$3,$2
	.set	noreorder
	.set	nomacro
	bne	$3,$0,$L57
	li	$2,-5			# 0xfffffffffffffffb
	.set	macro
	.set	reorder

	move	$2,$0
	move	$3,$2
#APP
 # 190 "arch/mips/kernel/ptrace.c" 1
	1:	sw	$0, 0($5)		# __put_user_asm
2:							
	.section	.fixup,"ax"			
3:	li	$3, -14					
	j	2b					
	.previous					
	.section	__ex_table,"a"		
	.word	1b, 3b				
	.previous					

 # 0 "" 2
 # 191 "arch/mips/kernel/ptrace.c" 1
	1:	sw	$13, 72($5)		# __put_user_asm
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
	move	$8,$4
	lui	$7,%hi(cpu_data+104)
	addiu	$7,$7,%lo(cpu_data+104)
	move	$12,$13
	move	$2,$0
	move	$3,$0
	move	$6,$0
$L47:
	lw	$10,868($4)
	addiu	$11,$2,2
	sll	$11,$11,2
	addu	$11,$5,$11
	move	$9,$6
#APP
 # 194 "arch/mips/kernel/ptrace.c" 1
	1:	sw	$10, 0($11)		# __put_user_asm
2:							
	.section	.fixup,"ax"			
3:	li	$9, -14					
	j	2b					
	.previous					
	.section	__ex_table,"a"		
	.word	1b, 3b				
	.previous					

 # 0 "" 2
#NO_APP
	lhu	$10,884($8)
	andi	$10,$10,0xfff
	addiu	$11,$2,20
	sll	$11,$11,1
	addu	$11,$5,$11
	move	$9,$6
#APP
 # 196 "arch/mips/kernel/ptrace.c" 1
	1:	sh	$10, 0($11)		# __put_user_asm
2:							
	.section	.fixup,"ax"			
3:	li	$9, -14					
	j	2b					
	.previous					
	.section	__ex_table,"a"		
	.word	1b, 3b				
	.previous					

 # 0 "" 2
#NO_APP
	lhu	$10,0($7)
	addiu	$2,$2,28
	sll	$2,$2,1
	addu	$2,$5,$2
	move	$9,$6
#APP
 # 198 "arch/mips/kernel/ptrace.c" 1
	1:	sh	$10, 0($2)		# __put_user_asm
2:							
	.section	.fixup,"ax"			
3:	li	$9, -14					
	j	2b					
	.previous					
	.section	__ex_table,"a"		
	.word	1b, 3b				
	.previous					

 # 0 "" 2
#NO_APP
	addiu	$3,$3,1
	move	$2,$3
	addiu	$4,$4,4
	addiu	$8,$8,2
	.set	noreorder
	.set	nomacro
	bne	$3,$12,$L47
	addiu	$7,$7,2
	.set	macro
	.set	reorder

	slt	$13,$13,8
	.set	noreorder
	.set	nomacro
	beq	$13,$0,$L57
	move	$2,$0
	.set	macro
	.set	reorder

	li	$7,8			# 0x8
	addiu	$6,$3,2
$L56:
	sll	$6,$6,2
	addu	$6,$5,$6
	move	$4,$2
#APP
 # 202 "arch/mips/kernel/ptrace.c" 1
	1:	sw	$0, 0($6)		# __put_user_asm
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
	addiu	$6,$3,20
	sll	$6,$6,1
	addu	$6,$5,$6
	move	$4,$2
#APP
 # 203 "arch/mips/kernel/ptrace.c" 1
	1:	sh	$0, 0($6)		# __put_user_asm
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
	addiu	$6,$3,28
	sll	$6,$6,1
	addu	$6,$5,$6
	move	$4,$2
#APP
 # 204 "arch/mips/kernel/ptrace.c" 1
	1:	sh	$0, 0($6)		# __put_user_asm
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
	addiu	$3,$3,1
	.set	noreorder
	.set	nomacro
	bne	$3,$7,$L56
	addiu	$6,$3,2
	.set	macro
	.set	reorder

	move	$2,$0
$L57:
	j	$31
	.end	ptrace_get_watch_regs
	.size	ptrace_get_watch_regs, .-ptrace_get_watch_regs
	.section	.text.unlikely.ptrace_get_watch_regs
$LCOLDE5:
	.section	.text.ptrace_get_watch_regs
$LHOTE5:
	.section	.text.unlikely.ptrace_set_watch_regs,"ax",@progbits
	.align	2
$LCOLDB6:
	.section	.text.ptrace_set_watch_regs,"ax",@progbits
$LHOTB6:
	.align	2
	.align	5
	.globl	ptrace_set_watch_regs
	.set	nomips16
	.ent	ptrace_set_watch_regs
	.type	ptrace_set_watch_regs, @function
ptrace_set_watch_regs:
	.frame	$sp,24,$31		# vars= 24, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	addiu	$sp,$sp,-24
	lui	$2,%hi(cpu_data+8)
	lw	$3,%lo(cpu_data+8)($2)
	andi	$3,$3,0x100
	.set	noreorder
	.set	nomacro
	beq	$3,$0,$L59
	li	$2,-5			# 0xfffffffffffffffb
	.set	macro
	.set	reorder

	lui	$2,%hi(cpu_data+100)
	lw	$13,%lo(cpu_data+100)($2)
	.set	noreorder
	.set	nomacro
	beq	$13,$0,$L59
	li	$2,-5			# 0xfffffffffffffffb
	.set	macro
	.set	reorder

	addiu	$3,$5,80
	or	$3,$3,$5
	lw	$2,24($28)
	and	$3,$3,$2
	.set	noreorder
	.set	nomacro
	bne	$3,$0,$L59
	li	$2,-5			# 0xfffffffffffffffb
	.set	macro
	.set	reorder

	move	$2,$0
#APP
 # 224 "arch/mips/kernel/ptrace.c" 1
	1:	lw	$3, 8($5)				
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
	sw	$3,0($sp)
	.set	noreorder
	.set	nomacro
	bltz	$3,$L59
	li	$2,-22			# 0xffffffffffffffea
	.set	macro
	.set	reorder

	addiu	$7,$sp,16
	addiu	$8,$sp,4
	move	$12,$13
	move	$6,$0
	move	$2,$0
	move	$10,$0
	.set	noreorder
	.set	nomacro
	j	$L60
	li	$11,-4089			# 0xfffffffffffff007
	.set	macro
	.set	reorder

	.align	5
$L74:
	.set	noreorder
	.set	nomacro
	beq	$2,$12,$L73
	move	$6,$2
	.set	macro
	.set	reorder

$L61:
	addiu	$9,$2,2
	sll	$9,$9,2
	addu	$9,$5,$9
	move	$3,$10
#APP
 # 224 "arch/mips/kernel/ptrace.c" 1
	1:	lw	$9, 0($9)				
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
	sw	$9,0($8)
	addiu	$7,$7,2
	.set	noreorder
	.set	nomacro
	bltz	$9,$L69
	addiu	$8,$8,4
	.set	macro
	.set	reorder

$L60:
	addiu	$6,$6,20
	sll	$6,$6,1
	addu	$6,$5,$6
	move	$3,$10
#APP
 # 237 "arch/mips/kernel/ptrace.c" 1
	1:	lh	$6, 0($6)				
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
	andi	$3,$6,0xffff
	sh	$3,0($7)
	and	$3,$3,$11
	.set	noreorder
	.set	nomacro
	beq	$3,$0,$L74
	addiu	$2,$2,1
	.set	macro
	.set	reorder

$L70:
	li	$2,-22			# 0xffffffffffffffea
$L59:
	.set	noreorder
	.set	nomacro
	j	$31
	addiu	$sp,$sp,24
	.set	macro
	.set	reorder

	.align	5
$L73:
	move	$5,$sp
	move	$3,$4
	sll	$13,$13,1
	move	$2,$0
	move	$7,$0
	li	$9,1			# 0x1
$L63:
	lw	$6,0($5)
	andi	$8,$6,0x7
	movn	$7,$9,$8
	sw	$6,868($3)
	addu	$6,$4,$2
	addiu	$10,$sp,16
	addu	$8,$10,$2
	lhu	$8,0($8)
	sh	$8,884($6)
	addiu	$5,$5,4
	addiu	$2,$2,2
	.set	noreorder
	.set	nomacro
	bne	$2,$13,$L63
	addiu	$3,$3,4
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	bne	$7,$0,$L75
	li	$3,-1			# 0xffffffffffffffff
	.set	macro
	.set	reorder

$L64:
	lw	$2,4($4)
#APP
 # 146 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bitops.h" 1
	1:	ll	$3, 8($2)			# clear_bit	
	ins    $3, $0, 25, 1				
	sc	$3, 8($2)					
	beqz	$3, 2f					
	.subsection 2					
2:	b	1b					
	.previous					

 # 0 "" 2
#NO_APP
	.set	noreorder
	.set	nomacro
	j	$L59
	move	$2,$0
	.set	macro
	.set	reorder

	.align	5
$L69:
	.set	noreorder
	.set	nomacro
	j	$L59
	li	$2,-22			# 0xffffffffffffffea
	.set	macro
	.set	reorder

	.align	5
$L75:
	lw	$2,4($4)
#APP
 # 81 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bitops.h" 1
	1:	ll	$4, 8($2)			# set_bit	
	ins    $4, $3, 25, 1				
	sc	$4, 8($2)					
	beqz	$4, 2f					
	.subsection 2					
2:	b	1b					
	.previous					

 # 0 "" 2
#NO_APP
	.set	noreorder
	.set	nomacro
	j	$L59
	move	$2,$0
	.set	macro
	.set	reorder

	.end	ptrace_set_watch_regs
	.size	ptrace_set_watch_regs, .-ptrace_set_watch_regs
	.section	.text.unlikely.ptrace_set_watch_regs
$LCOLDE6:
	.section	.text.ptrace_set_watch_regs
$LHOTE6:
	.section	.text.unlikely.arch_ptrace,"ax",@progbits
	.align	2
$LCOLDB7:
	.section	.text.arch_ptrace,"ax",@progbits
$LHOTB7:
	.align	2
	.align	5
	.globl	arch_ptrace
	.set	nomips16
	.ent	arch_ptrace
	.type	arch_ptrace, @function
arch_ptrace:
	.frame	$sp,32,$31		# vars= 0, regs= 4/0, args= 16, gp= 0
	.mask	0x80070000,-4
	.fmask	0x00000000,0
	addiu	$sp,$sp,-32
	sw	$31,28($sp)
	sw	$18,24($sp)
	sw	$17,20($sp)
	sw	$16,16($sp)
	move	$16,$4
	move	$18,$6
	li	$2,8			# 0x8
	.set	noreorder
	.set	nomacro
	beq	$5,$2,$L83
	move	$17,$7
	.set	macro
	.set	reorder

	slt	$2,$5,9
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L141
	slt	$2,$5,6
	.set	macro
	.set	reorder

$L91:
	li	$2,15			# 0xf
	beq	$5,$2,$L87
	slt	$2,$5,16
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L142
	li	$2,13			# 0xd
	.set	macro
	.set	reorder

$L93:
	li	$2,25			# 0x19
	beq	$5,$2,$L88
	slt	$2,$5,26
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L143
	li	$2,24			# 0x18
	.set	macro
	.set	reorder

$L94:
	li	$2,208			# 0xd0
	beq	$5,$2,$L89
	li	$2,209			# 0xd1
	bne	$5,$2,$L77
	.set	noreorder
	.set	nomacro
	jal	ptrace_set_watch_regs
	move	$5,$6
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L154
	lw	$31,28($sp)
	.set	macro
	.set	reorder

	.align	5
$L141:
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L144
	slt	$2,$5,4
	.set	macro
	.set	reorder

$L92:
	li	$2,6			# 0x6
	.set	noreorder
	.set	nomacro
	beq	$5,$2,$L81
	li	$2,7			# 0x7
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	beq	$5,$2,$L159
	sltu	$3,$17,129
	.set	macro
	.set	reorder

$L77:
	move	$4,$16
$L160:
	move	$6,$18
	.set	noreorder
	.set	nomacro
	jal	ptrace_request
	move	$7,$17
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L154
	lw	$31,28($sp)
	.set	macro
	.set	reorder

	.align	5
$L144:
	bne	$2,$0,$L145
$L80:
	move	$5,$6
	.set	noreorder
	.set	nomacro
	jal	generic_ptrace_pokedata
	move	$6,$7
	.set	macro
	.set	reorder

	.align	5
$L95:
	lw	$31,28($sp)
$L154:
	lw	$18,24($sp)
	lw	$17,20($sp)
	lw	$16,16($sp)
	.set	noreorder
	.set	nomacro
	j	$31
	addiu	$sp,$sp,32
	.set	macro
	.set	reorder

	.align	5
$L142:
	beq	$5,$2,$L85
	slt	$2,$5,14
	beq	$2,$0,$L86
	li	$2,12			# 0xc
	bne	$5,$2,$L77
	.set	noreorder
	.set	nomacro
	jal	ptrace_getregs
	move	$5,$7
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L154
	lw	$31,28($sp)
	.set	macro
	.set	reorder

	.align	5
$L86:
	.set	noreorder
	.set	nomacro
	jal	ptrace_getfpregs
	move	$5,$7
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L154
	lw	$31,28($sp)
	.set	macro
	.set	reorder

	.align	5
$L145:
	blez	$5,$L77
	slt	$5,$5,3
	.set	noreorder
	.set	nomacro
	beq	$5,$0,$L146
	sltu	$3,$6,78
	.set	macro
	.set	reorder

$L78:
	move	$5,$6
	.set	noreorder
	.set	nomacro
	jal	generic_ptrace_peekdata
	move	$6,$7
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L154
	lw	$31,28($sp)
	.set	macro
	.set	reorder

	.align	5
$L146:
	lw	$2,4($4)
	addiu	$4,$2,16176
	.set	noreorder
	.set	nomacro
	beq	$3,$0,$L95
	li	$2,-5			# 0xfffffffffffffffb
	.set	macro
	.set	reorder

	sll	$3,$6,2
	lui	$2,%hi($L107)
	addiu	$2,$2,%lo($L107)
	addu	$2,$2,$3
	lw	$2,0($2)
	j	$2
	.rdata
	.align	2
	.align	2
$L107:
	.word	$L96
	.word	$L96
	.word	$L96
	.word	$L96
	.word	$L96
	.word	$L96
	.word	$L96
	.word	$L96
	.word	$L96
	.word	$L96
	.word	$L96
	.word	$L96
	.word	$L96
	.word	$L96
	.word	$L96
	.word	$L96
	.word	$L96
	.word	$L96
	.word	$L96
	.word	$L96
	.word	$L96
	.word	$L96
	.word	$L96
	.word	$L96
	.word	$L96
	.word	$L96
	.word	$L96
	.word	$L96
	.word	$L96
	.word	$L96
	.word	$L96
	.word	$L96
	.word	$L97
	.word	$L97
	.word	$L97
	.word	$L97
	.word	$L97
	.word	$L97
	.word	$L97
	.word	$L97
	.word	$L97
	.word	$L97
	.word	$L97
	.word	$L97
	.word	$L97
	.word	$L97
	.word	$L97
	.word	$L97
	.word	$L97
	.word	$L97
	.word	$L97
	.word	$L97
	.word	$L97
	.word	$L97
	.word	$L97
	.word	$L97
	.word	$L97
	.word	$L97
	.word	$L97
	.word	$L97
	.word	$L97
	.word	$L97
	.word	$L97
	.word	$L97
	.word	$L98
	.word	$L99
	.word	$L100
	.word	$L101
	.word	$L102
	.word	$L103
	.word	$L104
	.word	$L105
	.word	$L105
	.word	$L105
	.word	$L105
	.word	$L105
	.word	$L105
	.word	$L106
	.section	.text.arch_ptrace
	.align	5
$L87:
	.set	noreorder
	.set	nomacro
	jal	ptrace_setfpregs
	move	$5,$7
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L154
	lw	$31,28($sp)
	.set	macro
	.set	reorder

	.align	5
$L83:
	lw	$4,184($4)
	li	$3,16			# 0x10
	.set	noreorder
	.set	nomacro
	beq	$4,$3,$L95
	move	$2,$0
	.set	macro
	.set	reorder

	li	$2,9			# 0x9
	sw	$2,188($16)
	.set	noreorder
	.set	nomacro
	jal	wake_up_process
	move	$4,$16
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L95
	move	$2,$0
	.set	macro
	.set	reorder

	.align	5
$L143:
	.set	noreorder
	.set	nomacro
	bne	$5,$2,$L160
	move	$4,$16
	.set	macro
	.set	reorder

	sltu	$3,$17,129
$L159:
	.set	noreorder
	.set	nomacro
	beq	$3,$0,$L95
	li	$2,-5			# 0xfffffffffffffffb
	.set	macro
	.set	reorder

	li	$2,24			# 0x18
	.set	noreorder
	.set	nomacro
	beq	$5,$2,$L147
	li	$3,-1			# 0xffffffffffffffff
	.set	macro
	.set	reorder

$L126:
	lw	$2,4($16)
#APP
 # 146 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bitops.h" 1
	1:	ll	$3, 8($2)			# clear_bit	
	ins    $3, $0, 31, 1				
	sc	$3, 8($2)					
	beqz	$3, 2f					
	.subsection 2					
2:	b	1b					
	.previous					

 # 0 "" 2
#NO_APP
	sw	$17,188($16)
$L155:
	.set	noreorder
	.set	nomacro
	jal	wake_up_process
	move	$4,$16
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L95
	move	$2,$0
	.set	macro
	.set	reorder

	.align	5
$L81:
	lw	$2,4($4)
	addiu	$3,$2,16176
	sltu	$2,$6,78
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L148
	sll	$4,$6,2
	.set	macro
	.set	reorder

$L134:
	.set	noreorder
	.set	nomacro
	j	$L95
	li	$2,-5			# 0xfffffffffffffffb
	.set	macro
	.set	reorder

	.align	5
$L85:
	.set	noreorder
	.set	nomacro
	jal	ptrace_setregs
	move	$5,$7
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L154
	lw	$31,28($sp)
	.set	macro
	.set	reorder

	.align	5
$L88:
	lw	$2,4($4)
	lw	$3,12($2)
	addiu	$4,$7,4
	or	$4,$4,$7
	lw	$2,24($28)
	and	$4,$4,$2
	.set	noreorder
	.set	nomacro
	bne	$4,$0,$L95
	li	$2,-14			# 0xfffffffffffffff2
	.set	macro
	.set	reorder

	move	$2,$0
#APP
 # 527 "arch/mips/kernel/ptrace.c" 1
	1:	sw	$3, 0($7)		# __put_user_asm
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
	j	$L154
	lw	$31,28($sp)
	.set	macro
	.set	reorder

	.align	5
$L148:
	lui	$2,%hi($L121)
	addiu	$2,$2,%lo($L121)
	addu	$2,$2,$4
	lw	$2,0($2)
	j	$2
	.rdata
	.align	2
	.align	2
$L121:
	.word	$L113
	.word	$L113
	.word	$L113
	.word	$L113
	.word	$L113
	.word	$L113
	.word	$L113
	.word	$L113
	.word	$L113
	.word	$L113
	.word	$L113
	.word	$L113
	.word	$L113
	.word	$L113
	.word	$L113
	.word	$L113
	.word	$L113
	.word	$L113
	.word	$L113
	.word	$L113
	.word	$L113
	.word	$L113
	.word	$L113
	.word	$L113
	.word	$L113
	.word	$L113
	.word	$L113
	.word	$L113
	.word	$L113
	.word	$L113
	.word	$L113
	.word	$L113
	.word	$L114
	.word	$L114
	.word	$L114
	.word	$L114
	.word	$L114
	.word	$L114
	.word	$L114
	.word	$L114
	.word	$L114
	.word	$L114
	.word	$L114
	.word	$L114
	.word	$L114
	.word	$L114
	.word	$L114
	.word	$L114
	.word	$L114
	.word	$L114
	.word	$L114
	.word	$L114
	.word	$L114
	.word	$L114
	.word	$L114
	.word	$L114
	.word	$L114
	.word	$L114
	.word	$L114
	.word	$L114
	.word	$L114
	.word	$L114
	.word	$L114
	.word	$L114
	.word	$L115
	.word	$L134
	.word	$L134
	.word	$L116
	.word	$L117
	.word	$L118
	.word	$L134
	.word	$L119
	.word	$L119
	.word	$L119
	.word	$L119
	.word	$L119
	.word	$L119
	.word	$L120
	.section	.text.arch_ptrace
	.align	5
$L147:
	lw	$2,4($16)
#APP
 # 81 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bitops.h" 1
	1:	ll	$4, 8($2)			# set_bit	
	ins    $4, $3, 31, 1				
	sc	$4, 8($2)					
	beqz	$4, 2f					
	.subsection 2					
2:	b	1b					
	.previous					

 # 0 "" 2
#NO_APP
	.set	noreorder
	.set	nomacro
	j	$L155
	sw	$17,188($16)
	.set	macro
	.set	reorder

$L120:
	lui	$2,%hi(cpu_data+12)
	lw	$3,%lo(cpu_data+12)($2)
	andi	$3,$3,0x10
	.set	noreorder
	.set	nomacro
	beq	$3,$0,$L95
	li	$2,-5			# 0xfffffffffffffffb
	.set	macro
	.set	reorder

	sw	$7,864($16)
	.set	noreorder
	.set	nomacro
	j	$L95
	move	$2,$0
	.set	macro
	.set	reorder

$L119:
	lui	$2,%hi(cpu_data+12)
	lw	$3,%lo(cpu_data+12)($2)
	andi	$3,$3,0x10
	.set	noreorder
	.set	nomacro
	beq	$3,$0,$L95
	li	$2,-5			# 0xfffffffffffffffb
	.set	macro
	.set	reorder

	lw	$3,0($28)
	beq	$16,$3,$L149
$L125:
	addiu	$18,$18,139
	sll	$18,$18,2
	addu	$16,$16,$18
	sw	$17,0($16)
	.set	noreorder
	.set	nomacro
	j	$L95
	move	$2,$0
	.set	macro
	.set	reorder

$L118:
	sw	$7,832($16)
	.set	noreorder
	.set	nomacro
	j	$L95
	move	$2,$0
	.set	macro
	.set	reorder

$L117:
	sw	$7,160($3)
	.set	noreorder
	.set	nomacro
	j	$L95
	move	$2,$0
	.set	macro
	.set	reorder

$L116:
	sw	$7,156($3)
	.set	noreorder
	.set	nomacro
	j	$L95
	move	$2,$0
	.set	macro
	.set	reorder

$L115:
	sw	$7,172($3)
	.set	noreorder
	.set	nomacro
	j	$L95
	move	$2,$0
	.set	macro
	.set	reorder

$L114:
	lw	$3,0($28)
	.set	noreorder
	.set	nomacro
	beq	$16,$3,$L150
	lui	$3,%hi(cpu_data+8)
	.set	macro
	.set	reorder

$L122:
	lw	$2,12($16)
$L157:
	andi	$2,$2,0x2000
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L151
	addiu	$4,$16,576
	.set	macro
	.set	reorder

$L123:
	andi	$2,$18,0x1
	beq	$2,$0,$L124
	li	$2,-2			# 0xfffffffffffffffe
	and	$2,$18,$2
	addiu	$2,$2,40
	sll	$2,$2,3
	addu	$16,$16,$2
	sw	$17,0($16)
	.set	noreorder
	.set	nomacro
	j	$L95
	move	$2,$0
	.set	macro
	.set	reorder

$L113:
	addiu	$18,$6,6
	sll	$18,$18,2
	addu	$3,$3,$18
	sw	$7,0($3)
	.set	noreorder
	.set	nomacro
	j	$L95
	move	$2,$0
	.set	macro
	.set	reorder

$L105:
	lui	$2,%hi(cpu_data+12)
	lw	$3,%lo(cpu_data+12)($2)
	andi	$3,$3,0x10
	.set	noreorder
	.set	nomacro
	beq	$3,$0,$L95
	li	$2,-5			# 0xfffffffffffffffb
	.set	macro
	.set	reorder

	lw	$3,0($28)
	beq	$16,$3,$L152
$L112:
	addiu	$18,$18,139
	sll	$18,$18,2
	addu	$16,$16,$18
	lw	$4,0($16)
	.align	5
$L108:
	addiu	$3,$17,4
$L156:
	or	$3,$3,$17
	lw	$2,24($28)
	and	$3,$3,$2
	.set	noreorder
	.set	nomacro
	bne	$3,$0,$L95
	li	$2,-14			# 0xfffffffffffffff2
	.set	macro
	.set	reorder

	move	$2,$0
#APP
 # 389 "arch/mips/kernel/ptrace.c" 1
	1:	sw	$4, 0($17)		# __put_user_asm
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
	j	$L154
	lw	$31,28($sp)
	.set	macro
	.set	reorder

$L104:
	lui	$2,%hi(cpu_data+8)
	lw	$2,%lo(cpu_data+8)($2)
	andi	$2,$2,0x20
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L108
	move	$4,$0
	.set	macro
	.set	reorder

	lui	$2,%hi(cpu_data+12)
	lw	$2,%lo(cpu_data+12)($2)
	andi	$2,$2,0x20
	beq	$2,$0,$L111
#APP
 # 172 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsmtregs.h" 1
		.set	push						
	.set	noreorder					
	.set	noat						
	.set	mips32r2					
	.word	0x41610001		# dvpe $1		
	move	$2, $1						
	ehb							
	.set	pop						

 # 0 "" 2
 # 183 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsmtregs.h" 1
		.set	mips64r2				
	dla	$3, 1f					
	jr.hb	$3					
	.set	mips0					
1:							

 # 0 "" 2
 # 346 "arch/mips/kernel/ptrace.c" 1
	mfc0	$3, $12
	
 # 0 "" 2
 # 1533 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsregs.h" 1
	mfc0	$5, $12
	
 # 0 "" 2
#NO_APP
	li	$4,536870912			# 0x20000000
	or	$4,$5,$4
#APP
 # 1533 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsregs.h" 1
	mtc0	$4, $12
	
 # 0 "" 2
 # 256 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/hazards.h" 1
	enable_fpu_hazard
 # 0 "" 2
 # 348 "arch/mips/kernel/ptrace.c" 1
	cfc1	$4,$0
 # 0 "" 2
 # 349 "arch/mips/kernel/ptrace.c" 1
	mtc0	$3, $12
	
 # 0 "" 2
#NO_APP
	andi	$2,$2,0x1
	beq	$2,$0,$L108
#APP
 # 190 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsmtregs.h" 1
		.set	push						
	.set	noreorder					
	.set	noat						
	.set	mips32r2					
	.word	0x41600021		# evpe			
	ehb							
	.set	pop						

 # 0 "" 2
#NO_APP
	.set	noreorder
	.set	nomacro
	j	$L156
	addiu	$3,$17,4
	.set	macro
	.set	reorder

$L103:
	.set	noreorder
	.set	nomacro
	j	$L108
	lw	$4,832($16)
	.set	macro
	.set	reorder

$L102:
	.set	noreorder
	.set	nomacro
	j	$L108
	lw	$4,160($4)
	.set	macro
	.set	reorder

$L101:
	.set	noreorder
	.set	nomacro
	j	$L108
	lw	$4,156($4)
	.set	macro
	.set	reorder

$L100:
	.set	noreorder
	.set	nomacro
	j	$L108
	lw	$4,164($4)
	.set	macro
	.set	reorder

$L99:
	.set	noreorder
	.set	nomacro
	j	$L108
	lw	$4,168($4)
	.set	macro
	.set	reorder

$L98:
	.set	noreorder
	.set	nomacro
	j	$L108
	lw	$4,172($4)
	.set	macro
	.set	reorder

$L97:
	lw	$2,12($16)
	andi	$2,$2,0x2000
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L108
	li	$4,-1			# 0xffffffffffffffff
	.set	macro
	.set	reorder

	lw	$3,0($28)
	.set	noreorder
	.set	nomacro
	beq	$16,$3,$L153
	lui	$3,%hi(cpu_data+8)
	.set	macro
	.set	reorder

$L109:
	andi	$2,$18,0x1
$L158:
	beq	$2,$0,$L110
	li	$2,-2			# 0xfffffffffffffffe
	and	$2,$18,$2
	addiu	$2,$2,40
	sll	$2,$2,3
	addu	$16,$16,$2
	.set	noreorder
	.set	nomacro
	j	$L108
	lw	$4,0($16)
	.set	macro
	.set	reorder

$L96:
	addiu	$18,$6,6
	sll	$18,$18,2
	addu	$4,$4,$18
	.set	noreorder
	.set	nomacro
	j	$L108
	lw	$4,0($4)
	.set	macro
	.set	reorder

$L106:
	lui	$2,%hi(cpu_data+12)
	lw	$3,%lo(cpu_data+12)($2)
	andi	$3,$3,0x10
	.set	noreorder
	.set	nomacro
	beq	$3,$0,$L95
	li	$2,-5			# 0xfffffffffffffffb
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L108
	lw	$4,864($16)
	.set	macro
	.set	reorder

	.align	5
$L89:
	.set	noreorder
	.set	nomacro
	jal	ptrace_get_watch_regs
	move	$5,$6
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L154
	lw	$31,28($sp)
	.set	macro
	.set	reorder

$L124:
	addiu	$18,$18,40
	sll	$18,$18,3
	addu	$16,$16,$18
	lw	$3,0($16)
	sra	$2,$17,31
	or	$2,$3,$2
	sw	$2,0($16)
	sw	$17,4($16)
	.set	noreorder
	.set	nomacro
	j	$L95
	move	$2,$0
	.set	macro
	.set	reorder

$L151:
	li	$5,-1			# 0xffffffffffffffff
	.set	noreorder
	.set	nomacro
	jal	memset
	li	$6,264			# 0x108
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L123
	sw	$0,832($16)
	.set	macro
	.set	reorder

$L149:
#APP
 # 461 "arch/mips/kernel/ptrace.c" 1
		.set	push			
	.set	noat			
	# mfhi	$3, $ac1		
	.word	0x00200810		
	move	$3, $1			
	.set	pop			

 # 0 "" 2
#NO_APP
	sw	$3,840($16)
	lw	$3,0($28)
#APP
 # 461 "arch/mips/kernel/ptrace.c" 1
		.set	push			
	.set	noat			
	# mflo	$4, $ac1		
	.word	0x00200812		
	move	$4, $1			
	.set	pop			

 # 0 "" 2
#NO_APP
	sw	$4,844($3)
	lw	$3,0($28)
#APP
 # 461 "arch/mips/kernel/ptrace.c" 1
		.set	push			
	.set	noat			
	# mfhi	$4, $ac2		
	.word	0x00400810		
	move	$4, $1			
	.set	pop			

 # 0 "" 2
#NO_APP
	sw	$4,848($3)
	lw	$3,0($28)
#APP
 # 461 "arch/mips/kernel/ptrace.c" 1
		.set	push			
	.set	noat			
	# mflo	$4, $ac2		
	.word	0x00400812		
	move	$4, $1			
	.set	pop			

 # 0 "" 2
#NO_APP
	sw	$4,852($3)
	lw	$3,0($28)
#APP
 # 461 "arch/mips/kernel/ptrace.c" 1
		.set	push			
	.set	noat			
	# mfhi	$4, $ac3		
	.word	0x00600810		
	move	$4, $1			
	.set	pop			

 # 0 "" 2
#NO_APP
	sw	$4,856($3)
	lw	$3,0($28)
#APP
 # 461 "arch/mips/kernel/ptrace.c" 1
		.set	push			
	.set	noat			
	# mflo	$4, $ac3		
	.word	0x00600812		
	move	$4, $1			
	.set	pop			

 # 0 "" 2
#NO_APP
	sw	$4,860($3)
	lw	$2,0($28)
#APP
 # 461 "arch/mips/kernel/ptrace.c" 1
		.set	push				
	.set	noat				
	# rddsp $1, 0x3ff				
	.word	0x7c000cb8 | (0x3ff << 16)	
	move	$3, $1				
	.set	pop				

 # 0 "" 2
#NO_APP
	.set	noreorder
	.set	nomacro
	j	$L125
	sw	$3,864($2)
	.set	macro
	.set	reorder

$L111:
#APP
 # 352 "arch/mips/kernel/ptrace.c" 1
	mfc0	$2, $12
	
 # 0 "" 2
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
 # 354 "arch/mips/kernel/ptrace.c" 1
	cfc1	$4,$0
 # 0 "" 2
 # 355 "arch/mips/kernel/ptrace.c" 1
	mtc0	$2, $12
	
 # 0 "" 2
#NO_APP
	.set	noreorder
	.set	nomacro
	j	$L156
	addiu	$3,$17,4
	.set	macro
	.set	reorder

$L110:
	addiu	$18,$18,40
	sll	$18,$18,3
	addu	$16,$16,$18
	.set	noreorder
	.set	nomacro
	j	$L108
	lw	$4,4($16)
	.set	macro
	.set	reorder

$L150:
	lw	$3,%lo(cpu_data+8)($3)
	andi	$3,$3,0x20
	beq	$3,$0,$L122
	lw	$2,8($28)
	ext	$2,$2,16,1
	beq	$2,$0,$L122
	.set	noreorder
	.set	nomacro
	jal	_save_fp
	move	$4,$16
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L157
	lw	$2,12($16)
	.set	macro
	.set	reorder

$L152:
#APP
 # 372 "arch/mips/kernel/ptrace.c" 1
		.set	push			
	.set	noat			
	# mfhi	$3, $ac1		
	.word	0x00200810		
	move	$3, $1			
	.set	pop			

 # 0 "" 2
#NO_APP
	sw	$3,840($16)
	lw	$3,0($28)
#APP
 # 372 "arch/mips/kernel/ptrace.c" 1
		.set	push			
	.set	noat			
	# mflo	$4, $ac1		
	.word	0x00200812		
	move	$4, $1			
	.set	pop			

 # 0 "" 2
#NO_APP
	sw	$4,844($3)
	lw	$3,0($28)
#APP
 # 372 "arch/mips/kernel/ptrace.c" 1
		.set	push			
	.set	noat			
	# mfhi	$4, $ac2		
	.word	0x00400810		
	move	$4, $1			
	.set	pop			

 # 0 "" 2
#NO_APP
	sw	$4,848($3)
	lw	$3,0($28)
#APP
 # 372 "arch/mips/kernel/ptrace.c" 1
		.set	push			
	.set	noat			
	# mflo	$4, $ac2		
	.word	0x00400812		
	move	$4, $1			
	.set	pop			

 # 0 "" 2
#NO_APP
	sw	$4,852($3)
	lw	$3,0($28)
#APP
 # 372 "arch/mips/kernel/ptrace.c" 1
		.set	push			
	.set	noat			
	# mfhi	$4, $ac3		
	.word	0x00600810		
	move	$4, $1			
	.set	pop			

 # 0 "" 2
#NO_APP
	sw	$4,856($3)
	lw	$3,0($28)
#APP
 # 372 "arch/mips/kernel/ptrace.c" 1
		.set	push			
	.set	noat			
	# mflo	$4, $ac3		
	.word	0x00600812		
	move	$4, $1			
	.set	pop			

 # 0 "" 2
#NO_APP
	sw	$4,860($3)
	lw	$2,0($28)
#APP
 # 372 "arch/mips/kernel/ptrace.c" 1
		.set	push				
	.set	noat				
	# rddsp $1, 0x3ff				
	.word	0x7c000cb8 | (0x3ff << 16)	
	move	$3, $1				
	.set	pop				

 # 0 "" 2
#NO_APP
	.set	noreorder
	.set	nomacro
	j	$L112
	sw	$3,864($2)
	.set	macro
	.set	reorder

$L153:
	lw	$3,%lo(cpu_data+8)($3)
	andi	$3,$3,0x20
	.set	noreorder
	.set	nomacro
	beq	$3,$0,$L158
	andi	$2,$18,0x1
	.set	macro
	.set	reorder

	lw	$2,8($28)
	ext	$2,$2,16,1
	beq	$2,$0,$L109
	.set	noreorder
	.set	nomacro
	jal	_save_fp
	move	$4,$16
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L158
	andi	$2,$18,0x1
	.set	macro
	.set	reorder

	.end	arch_ptrace
	.size	arch_ptrace, .-arch_ptrace
	.section	.text.unlikely.arch_ptrace
$LCOLDE7:
	.section	.text.arch_ptrace
$LHOTE7:
	.section	.text.unlikely.do_syscall_trace,"ax",@progbits
	.align	2
$LCOLDB8:
	.section	.text.do_syscall_trace,"ax",@progbits
$LHOTB8:
	.align	2
	.align	5
	.globl	do_syscall_trace
	.set	nomips16
	.ent	do_syscall_trace
	.type	do_syscall_trace, @function
do_syscall_trace:
	.frame	$sp,24,$31		# vars= 0, regs= 1/0, args= 16, gp= 0
	.mask	0x80000000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	addiu	$sp,$sp,-24
	sw	$31,20($sp)
	lw	$3,0($28)
	lw	$4,16($3)
	andi	$3,$4,0x1
	beq	$3,$0,$L166
	lw	$31,20($sp)

	lw	$2,8($28)
	bgez	$2,$L166
	li	$2,133			# 0x85

	andi	$4,$4,0x4
	li	$3,5			# 0x5
	movz	$2,$3,$4
	jal	ptrace_notify
	move	$4,$2

	lw	$5,0($28)
	lw	$4,188($5)
	bne	$4,$0,$L165
	nop

$L161:
	lw	$31,20($sp)
$L166:
	j	$31
	addiu	$sp,$sp,24

	.align	5
$L165:
	jal	send_sig
	li	$6,1			# 0x1

	lw	$2,0($28)
$L162 = .
	j	$L161
	sw	$0,188($2)

	.set	macro
	.set	reorder
	.end	do_syscall_trace
	.size	do_syscall_trace, .-do_syscall_trace
	.section	.text.unlikely.do_syscall_trace
$LCOLDE8:
	.section	.text.do_syscall_trace
$LHOTE8:
	.ident	"GCC: (Buildroot 2011.08) 4.6.1"
