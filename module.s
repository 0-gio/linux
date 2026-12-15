	.file	1 "module.c"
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
	.section	.text.unlikely.apply_r_mips_none,"ax",@progbits
	.align	2
$LCOLDB0:
	.section	.text.apply_r_mips_none,"ax",@progbits
$LHOTB0:
	.align	2
	.align	5
	.set	nomips16
	.ent	apply_r_mips_none
	.type	apply_r_mips_none, @function
apply_r_mips_none:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	j	$31
	move	$2,$0

	.set	macro
	.set	reorder
	.end	apply_r_mips_none
	.size	apply_r_mips_none, .-apply_r_mips_none
	.section	.text.unlikely.apply_r_mips_none
$LCOLDE0:
	.section	.text.apply_r_mips_none
$LHOTE0:
	.section	.text.unlikely.apply_r_mips_32_rel,"ax",@progbits
	.align	2
$LCOLDB1:
	.section	.text.apply_r_mips_32_rel,"ax",@progbits
$LHOTB1:
	.align	2
	.align	5
	.set	nomips16
	.ent	apply_r_mips_32_rel
	.type	apply_r_mips_32_rel, @function
apply_r_mips_32_rel:
	.frame	$sp,8,$31		# vars= 8, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	andi	$2,$5,0x3
	bne	$2,$0,$L6
	addiu	$sp,$sp,-8

$L3:
	lw	$2,0($5)
	addu	$6,$2,$6
	sw	$6,0($5)
$L4:
	move	$2,$0
	j	$31
	addiu	$sp,$sp,8

	.align	5
$L6:
	lbu	$2,0($5)
	sb	$2,0($sp)
	lbu	$2,1($5)
	sb	$2,1($sp)
	lbu	$2,2($5)
	sb	$2,2($sp)
	lbu	$2,3($5)
	sb	$2,3($sp)
	lw	$2,0($sp)
	addu	$6,$2,$6
	srl	$2,$6,24
	sb	$2,0($5)
	srl	$2,$6,16
	sb	$2,1($5)
	srl	$2,$6,8
	sb	$2,2($5)
	j	$L4
	sb	$6,3($5)

	.set	macro
	.set	reorder
	.end	apply_r_mips_32_rel
	.size	apply_r_mips_32_rel, .-apply_r_mips_32_rel
	.section	.text.unlikely.apply_r_mips_32_rel
$LCOLDE1:
	.section	.text.apply_r_mips_32_rel
$LHOTE1:
	.section	.text.unlikely.apply_r_mips_32_rela,"ax",@progbits
	.align	2
$LCOLDB2:
	.section	.text.apply_r_mips_32_rela,"ax",@progbits
$LHOTB2:
	.align	2
	.align	5
	.set	nomips16
	.ent	apply_r_mips_32_rela
	.type	apply_r_mips_32_rela, @function
apply_r_mips_32_rela:
	.frame	$sp,8,$31		# vars= 8, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	andi	$2,$5,0x3
	bne	$2,$0,$L10
	addiu	$sp,$sp,-8

$L8:
	sw	$6,0($5)
$L9:
	move	$2,$0
	j	$31
	addiu	$sp,$sp,8

	.align	5
$L10:
	srl	$2,$6,24
	sb	$2,0($5)
	srl	$2,$6,16
	sb	$2,1($5)
	srl	$2,$6,8
	sb	$2,2($5)
	j	$L9
	sb	$6,3($5)

	.set	macro
	.set	reorder
	.end	apply_r_mips_32_rela
	.size	apply_r_mips_32_rela, .-apply_r_mips_32_rela
	.section	.text.unlikely.apply_r_mips_32_rela
$LCOLDE2:
	.section	.text.apply_r_mips_32_rela
$LHOTE2:
	.section	.rodata.str1.4,"aMS",@progbits,1
	.align	2
$LC3:
	.ascii	"<3>module %s: dangerous relocation\012\000"
	.align	2
$LC4:
	.ascii	"<3>module %s: relocation overflow\012\000"
	.section	.text.unlikely.apply_r_mips_26_rel,"ax",@progbits
	.align	2
$LCOLDB5:
	.section	.text.apply_r_mips_26_rel,"ax",@progbits
$LHOTB5:
	.align	2
	.align	5
	.set	nomips16
	.ent	apply_r_mips_26_rel
	.type	apply_r_mips_26_rel, @function
apply_r_mips_26_rel:
	.frame	$sp,24,$31		# vars= 0, regs= 1/0, args= 16, gp= 0
	.mask	0x80000000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	addiu	$sp,$sp,-24
	sw	$31,20($sp)
	andi	$3,$6,0x3
	bne	$3,$0,$L15
	move	$2,$4

$L12:
	addiu	$3,$5,4
	xor	$3,$3,$6
	li	$4,-268435456			# 0xfffffffff0000000
	and	$3,$3,$4
	bne	$3,$0,$L16
	lui	$3,%hi(_printk)

$L14:
	lw	$2,0($5)
	srl	$6,$6,2
	addu	$6,$6,$2
	ext	$6,$6,0,26
	li	$3,-67108864			# 0xfffffffffc000000
	and	$2,$2,$3
	or	$2,$6,$2
	sw	$2,0($5)
	move	$2,$0
$L13:
	lw	$31,20($sp)
	j	$31
	addiu	$sp,$sp,24

	.align	5
$L15:
	lui	$3,%hi(_printk)
	lw	$3,%lo(_printk)($3)
	lui	$4,%hi($LC3)
	addiu	$4,$4,%lo($LC3)
	jalr	$3
	addiu	$5,$2,12

	j	$L13
	li	$2,-8			# 0xfffffffffffffff8

	.align	5
$L16:
	lw	$3,%lo(_printk)($3)
	lui	$4,%hi($LC4)
	addiu	$4,$4,%lo($LC4)
	jalr	$3
	addiu	$5,$2,12

	j	$L13
	li	$2,-8			# 0xfffffffffffffff8

	.set	macro
	.set	reorder
	.end	apply_r_mips_26_rel
	.size	apply_r_mips_26_rel, .-apply_r_mips_26_rel
	.section	.text.unlikely.apply_r_mips_26_rel
$LCOLDE5:
	.section	.text.apply_r_mips_26_rel
$LHOTE5:
	.section	.text.unlikely.apply_r_mips_26_rela,"ax",@progbits
	.align	2
$LCOLDB6:
	.section	.text.apply_r_mips_26_rela,"ax",@progbits
$LHOTB6:
	.align	2
	.align	5
	.set	nomips16
	.ent	apply_r_mips_26_rela
	.type	apply_r_mips_26_rela, @function
apply_r_mips_26_rela:
	.frame	$sp,24,$31		# vars= 0, regs= 1/0, args= 16, gp= 0
	.mask	0x80000000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	addiu	$sp,$sp,-24
	sw	$31,20($sp)
	andi	$3,$6,0x3
	bne	$3,$0,$L21
	move	$2,$4

$L18:
	addiu	$3,$5,4
	xor	$3,$3,$6
	li	$4,-268435456			# 0xfffffffff0000000
	and	$3,$3,$4
	bne	$3,$0,$L22
	lui	$3,%hi(_printk)

$L20:
	ext	$6,$6,2,26
	lw	$3,0($5)
	li	$2,-67108864			# 0xfffffffffc000000
	and	$2,$3,$2
	or	$6,$6,$2
	sw	$6,0($5)
	move	$2,$0
$L19:
	lw	$31,20($sp)
	j	$31
	addiu	$sp,$sp,24

	.align	5
$L21:
	lui	$3,%hi(_printk)
	lw	$3,%lo(_printk)($3)
	lui	$4,%hi($LC3)
	addiu	$4,$4,%lo($LC3)
	jalr	$3
	addiu	$5,$2,12

	j	$L19
	li	$2,-8			# 0xfffffffffffffff8

	.align	5
$L22:
	lw	$3,%lo(_printk)($3)
	lui	$4,%hi($LC4)
	addiu	$4,$4,%lo($LC4)
	jalr	$3
	addiu	$5,$2,12

	j	$L19
	li	$2,-8			# 0xfffffffffffffff8

	.set	macro
	.set	reorder
	.end	apply_r_mips_26_rela
	.size	apply_r_mips_26_rela, .-apply_r_mips_26_rela
	.section	.text.unlikely.apply_r_mips_26_rela
$LCOLDE6:
	.section	.text.apply_r_mips_26_rela
$LHOTE6:
	.section	.text.unlikely.apply_r_mips_hi16_rela,"ax",@progbits
	.align	2
$LCOLDB7:
	.section	.text.apply_r_mips_hi16_rela,"ax",@progbits
$LHOTB7:
	.align	2
	.align	5
	.set	nomips16
	.ent	apply_r_mips_hi16_rela
	.type	apply_r_mips_hi16_rela, @function
apply_r_mips_hi16_rela:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	li	$3,32768			# 0x8000
	addu	$6,$6,$3
	srl	$2,$6,16
	lw	$6,0($5)
	li	$3,-65536			# 0xffffffffffff0000
	and	$6,$6,$3
	or	$6,$2,$6
	sw	$6,0($5)
	j	$31
	move	$2,$0

	.set	macro
	.set	reorder
	.end	apply_r_mips_hi16_rela
	.size	apply_r_mips_hi16_rela, .-apply_r_mips_hi16_rela
	.section	.text.unlikely.apply_r_mips_hi16_rela
$LCOLDE7:
	.section	.text.apply_r_mips_hi16_rela
$LHOTE7:
	.section	.text.unlikely.apply_r_mips_lo16_rela,"ax",@progbits
	.align	2
$LCOLDB8:
	.section	.text.apply_r_mips_lo16_rela,"ax",@progbits
$LHOTB8:
	.align	2
	.align	5
	.set	nomips16
	.ent	apply_r_mips_lo16_rela
	.type	apply_r_mips_lo16_rela, @function
apply_r_mips_lo16_rela:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	andi	$6,$6,0xffff
	lw	$3,0($5)
	li	$2,-65536			# 0xffffffffffff0000
	and	$2,$3,$2
	or	$6,$6,$2
	sw	$6,0($5)
	j	$31
	move	$2,$0

	.set	macro
	.set	reorder
	.end	apply_r_mips_lo16_rela
	.size	apply_r_mips_lo16_rela, .-apply_r_mips_lo16_rela
	.section	.text.unlikely.apply_r_mips_lo16_rela
$LCOLDE8:
	.section	.text.apply_r_mips_lo16_rela
$LHOTE8:
	.section	.text.unlikely.apply_r_mips_64_rela,"ax",@progbits
	.align	2
$LCOLDB9:
	.section	.text.apply_r_mips_64_rela,"ax",@progbits
$LHOTB9:
	.align	2
	.align	5
	.set	nomips16
	.ent	apply_r_mips_64_rela
	.type	apply_r_mips_64_rela, @function
apply_r_mips_64_rela:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	sw	$6,0($5)
	j	$31
	move	$2,$0

	.set	macro
	.set	reorder
	.end	apply_r_mips_64_rela
	.size	apply_r_mips_64_rela, .-apply_r_mips_64_rela
	.section	.text.unlikely.apply_r_mips_64_rela
$LCOLDE9:
	.section	.text.apply_r_mips_64_rela
$LHOTE9:
	.section	.text.unlikely.apply_r_mips_higher_rela,"ax",@progbits
	.align	2
$LCOLDB10:
	.section	.text.apply_r_mips_higher_rela,"ax",@progbits
$LHOTB10:
	.align	2
	.align	5
	.set	nomips16
	.ent	apply_r_mips_higher_rela
	.type	apply_r_mips_higher_rela, @function
apply_r_mips_higher_rela:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	li	$3,-2147483648			# 0xffffffff80000000
	ori	$3,$3,0x8000
	addu	$2,$6,$3
	sltu	$2,$2,$6
	lw	$4,0($5)
	li	$3,-65536			# 0xffffffffffff0000
	and	$3,$4,$3
	or	$2,$2,$3
	sw	$2,0($5)
	j	$31
	move	$2,$0

	.set	macro
	.set	reorder
	.end	apply_r_mips_higher_rela
	.size	apply_r_mips_higher_rela, .-apply_r_mips_higher_rela
	.section	.text.unlikely.apply_r_mips_higher_rela
$LCOLDE10:
	.section	.text.apply_r_mips_higher_rela
$LHOTE10:
	.section	.text.unlikely.apply_r_mips_highest_rela,"ax",@progbits
	.align	2
$LCOLDB11:
	.section	.text.apply_r_mips_highest_rela,"ax",@progbits
$LHOTB11:
	.align	2
	.align	5
	.set	nomips16
	.ent	apply_r_mips_highest_rela
	.type	apply_r_mips_highest_rela, @function
apply_r_mips_highest_rela:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	lw	$3,0($5)
	li	$2,-65536			# 0xffffffffffff0000
	and	$2,$3,$2
	sw	$2,0($5)
	j	$31
	move	$2,$0

	.set	macro
	.set	reorder
	.end	apply_r_mips_highest_rela
	.size	apply_r_mips_highest_rela, .-apply_r_mips_highest_rela
	.section	.text.unlikely.apply_r_mips_highest_rela
$LCOLDE11:
	.section	.text.apply_r_mips_highest_rela
$LHOTE11:
	.section	.text.unlikely.apply_r_mips_lo16_rel,"ax",@progbits
	.align	2
$LCOLDB12:
	.section	.text.apply_r_mips_lo16_rel,"ax",@progbits
$LHOTB12:
	.align	2
	.align	5
	.set	nomips16
	.ent	apply_r_mips_lo16_rel
	.type	apply_r_mips_lo16_rel, @function
apply_r_mips_lo16_rel:
	.frame	$sp,56,$31		# vars= 0, regs= 9/0, args= 16, gp= 0
	.mask	0x80ff0000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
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
	move	$23,$4
	move	$21,$5
	move	$22,$6
	lw	$20,0($5)
	lui	$2,%hi(mips_hi16_list)
	lw	$4,%lo(mips_hi16_list)($2)
	beq	$4,$0,$L29
	seh	$18,$20

	lw	$17,8($4)
	beq	$17,$6,$L35
	li	$19,-65536			# 0xffffffffffff0000

	j	$L36
	lui	$2,%hi(_printk)

	.align	5
$L32:
	lw	$2,8($16)
	bne	$2,$17,$L30
	move	$4,$16

$L35:
	lw	$2,4($4)
	lw	$3,0($2)
	sll	$5,$3,16
	addu	$5,$5,$17
	addu	$5,$5,$18
	ext	$6,$5,15,1
	srl	$5,$5,16
	addu	$5,$6,$5
	and	$3,$3,$19
	andi	$5,$5,0xffff
	or	$3,$5,$3
	sw	$3,0($2)
	jal	kfree
	lw	$16,0($4)

	bne	$16,$0,$L32
	lui	$2,%hi(mips_hi16_list)

	sw	$0,%lo(mips_hi16_list)($2)
$L29:
	li	$2,-65536			# 0xffffffffffff0000
	and	$20,$20,$2
	addu	$18,$18,$22
	andi	$18,$18,0xffff
	or	$20,$18,$20
	sw	$20,0($21)
	move	$2,$0
$L33:
	lw	$31,52($sp)
	lw	$23,48($sp)
	lw	$22,44($sp)
	lw	$21,40($sp)
	lw	$20,36($sp)
	lw	$19,32($sp)
	lw	$18,28($sp)
	lw	$17,24($sp)
	lw	$16,20($sp)
	j	$31
	addiu	$sp,$sp,56

	.align	5
$L30:
	lui	$2,%hi(_printk)
$L36:
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC3)
	addiu	$4,$4,%lo($LC3)
	jalr	$2
	addiu	$5,$23,12

	j	$L33
	li	$2,-8			# 0xfffffffffffffff8

	.set	macro
	.set	reorder
	.end	apply_r_mips_lo16_rel
	.size	apply_r_mips_lo16_rel, .-apply_r_mips_lo16_rel
	.section	.text.unlikely.apply_r_mips_lo16_rel
$LCOLDE12:
	.section	.text.apply_r_mips_lo16_rel
$LHOTE12:
	.section	.text.unlikely.apply_r_mips_hi16_rel,"ax",@progbits
	.align	2
$LCOLDB13:
	.section	.text.apply_r_mips_hi16_rel,"ax",@progbits
$LHOTB13:
	.align	2
	.align	5
	.set	nomips16
	.ent	apply_r_mips_hi16_rel
	.type	apply_r_mips_hi16_rel, @function
apply_r_mips_hi16_rel:
	.frame	$sp,32,$31		# vars= 0, regs= 3/0, args= 16, gp= 0
	.mask	0x80030000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	addiu	$sp,$sp,-32
	sw	$31,28($sp)
	sw	$17,24($sp)
	sw	$16,20($sp)
	move	$16,$5
	move	$17,$6
$L38 = .
	lui	$2,%hi(malloc_sizes+4)
	lw	$4,%lo(malloc_sizes+4)($2)
	jal	kmem_cache_alloc
	li	$5,208			# 0xd0

	beq	$2,$0,$L39
	li	$3,-12			# 0xfffffffffffffff4

	sw	$16,4($2)
	sw	$17,8($2)
	lui	$3,%hi(mips_hi16_list)
	lw	$4,%lo(mips_hi16_list)($3)
	sw	$4,0($2)
	sw	$2,%lo(mips_hi16_list)($3)
	move	$3,$0
$L39:
	move	$2,$3
	lw	$31,28($sp)
	lw	$17,24($sp)
	lw	$16,20($sp)
	j	$31
	addiu	$sp,$sp,32

	.set	macro
	.set	reorder
	.end	apply_r_mips_hi16_rel
	.size	apply_r_mips_hi16_rel, .-apply_r_mips_hi16_rel
	.section	.text.unlikely.apply_r_mips_hi16_rel
$LCOLDE13:
	.section	.text.apply_r_mips_hi16_rel
$LHOTE13:
	.section	.text.unlikely.module_alloc,"ax",@progbits
	.align	2
$LCOLDB14:
	.section	.text.module_alloc,"ax",@progbits
$LHOTB14:
	.align	2
	.align	5
	.globl	module_alloc
	.set	nomips16
	.ent	module_alloc
	.type	module_alloc, @function
module_alloc:
	.frame	$sp,24,$31		# vars= 0, regs= 2/0, args= 16, gp= 0
	.mask	0x80010000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	addiu	$sp,$sp,-24
	sw	$31,20($sp)
	sw	$16,16($sp)
	move	$16,$4
	beq	$4,$0,$L42
	move	$2,$0

	li	$2,262144			# 0x40000
	addiu	$2,$2,1
	sltu	$2,$4,$2
	beq	$2,$0,$L45
	nop

$L43:
	jal	alloc_pages_exact
	move	$5,$0

	beq	$2,$0,$L46
	nop

$L42:
	lw	$31,20($sp)
$L47:
	lw	$16,16($sp)
	j	$31
	addiu	$sp,$sp,24

	.align	5
$L45:
	jal	vmalloc
	nop

	j	$L47
	lw	$31,20($sp)

	.align	5
$L46:
	jal	vmalloc
	move	$4,$16

	j	$L47
	lw	$31,20($sp)

	.set	macro
	.set	reorder
	.end	module_alloc
	.size	module_alloc, .-module_alloc
	.section	.text.unlikely.module_alloc
$LCOLDE14:
	.section	.text.module_alloc
$LHOTE14:
	.section	.text.unlikely.module_free,"ax",@progbits
	.align	2
$LCOLDB15:
	.section	.text.module_free,"ax",@progbits
$LHOTB15:
	.align	2
	.align	5
	.globl	module_free
	.set	nomips16
	.ent	module_free
	.type	module_free, @function
module_free:
	.frame	$sp,24,$31		# vars= 0, regs= 1/0, args= 16, gp= 0
	.mask	0x80000000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	addiu	$sp,$sp,-24
	move	$2,$4
	li	$4,-536870912			# 0xffffffffe0000000
	and	$4,$5,$4
	li	$3,-1073741824			# 0xffffffffc0000000
	beq	$4,$3,$L54
	sw	$31,20($sp)

$L49:
	lw	$4,188($2)
	beq	$4,$5,$L55
	nop

$L53:
	lw	$4,184($2)
	beq	$4,$5,$L56
	nop

	lw	$31,20($sp)
$L59:
	j	$31
	addiu	$sp,$sp,24

	.align	5
$L54:
	lw	$4,188($2)
	beq	$4,$5,$L57
	nop

$L50:
	lw	$4,184($2)
	beq	$4,$5,$L58
	nop

$L52:
	jal	vfree
	move	$4,$2

	j	$L59
	lw	$31,20($sp)

	.align	5
$L56:
	jal	free_pages_exact
	lw	$5,192($2)

	j	$L59
	lw	$31,20($sp)

	.align	5
$L58:
	jal	vfree
	nop

	j	$L59
	lw	$31,20($sp)

	.align	5
$L55:
	jal	free_pages_exact
	lw	$5,196($2)

	j	$L59
	lw	$31,20($sp)

	.align	5
$L57:
	jal	vfree
	nop

	j	$L59
	lw	$31,20($sp)

	.set	macro
	.set	reorder
	.end	module_free
	.size	module_free, .-module_free
	.section	.text.unlikely.module_free
$LCOLDE15:
	.section	.text.module_free
$LHOTE15:
	.section	.text.unlikely.module_frob_arch_sections,"ax",@progbits
	.align	2
$LCOLDB16:
	.section	.text.module_frob_arch_sections,"ax",@progbits
$LHOTB16:
	.align	2
	.align	5
	.globl	module_frob_arch_sections
	.set	nomips16
	.ent	module_frob_arch_sections
	.type	module_frob_arch_sections, @function
module_frob_arch_sections:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	j	$31
	move	$2,$0

	.set	macro
	.set	reorder
	.end	module_frob_arch_sections
	.size	module_frob_arch_sections, .-module_frob_arch_sections
	.section	.text.unlikely.module_frob_arch_sections
$LCOLDE16:
	.section	.text.module_frob_arch_sections
$LHOTE16:
	.section	.rodata.str1.4
	.align	2
$LC17:
	.ascii	"<4>%s: Unknown symbol %s\012\000"
	.section	.text.unlikely.apply_relocate,"ax",@progbits
	.align	2
$LCOLDB18:
	.section	.text.apply_relocate,"ax",@progbits
$LHOTB18:
	.align	2
	.align	5
	.globl	apply_relocate
	.set	nomips16
	.ent	apply_relocate
	.type	apply_relocate, @function
apply_relocate:
	.frame	$sp,56,$31		# vars= 0, regs= 10/0, args= 16, gp= 0
	.mask	0xc0ff0000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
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
	move	$20,$4
	move	$fp,$5
	lw	$23,72($sp)
	sll	$16,$7,3
	sll	$7,$7,5
	addu	$16,$16,$7
	addu	$16,$4,$16
	lw	$17,12($16)
	lw	$3,20($16)
	sltu	$3,$3,8
	bne	$3,$0,$L62
	move	$2,$0

	sll	$19,$6,3
	sll	$6,$6,5
	addu	$19,$19,$6
	addu	$19,$4,$19
	move	$18,$0
	lui	$22,%hi(reloc_handlers_rel)
	addiu	$22,$22,%lo(reloc_handlers_rel)
	j	$L65
	li	$21,2			# 0x2

	.align	5
$L69:
	lbu	$3,12($2)
	srl	$3,$3,4
	bne	$3,$21,$L68
	lui	$4,%hi($LC17)

	addiu	$18,$18,1
$L70:
	lw	$2,20($16)
	srl	$2,$2,3
	sltu	$2,$18,$2
	beq	$2,$0,$L62
	addiu	$17,$17,8

$L65:
	lw	$2,28($16)
	sll	$3,$2,3
	sll	$2,$2,5
	addu	$2,$3,$2
	addu	$2,$20,$2
	lw	$3,12($2)
	lw	$4,4($17)
	srl	$2,$4,8
	sll	$2,$2,4
	lw	$6,12($19)
	addu	$2,$2,$6
	lw	$6,4($2)
	beq	$6,$0,$L69
	lw	$5,0($17)

$L63:
	andi	$4,$4,0xff
	sll	$4,$4,2
	addu	$4,$4,$22
	lw	$2,0($4)
	move	$4,$23
	jalr	$2
	addu	$5,$5,$3

	beq	$2,$0,$L70
	addiu	$18,$18,1

	.align	5
$L62:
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
	j	$31
	addiu	$sp,$sp,56

	.align	5
$L68:
	lw	$6,0($2)
	lui	$2,%hi(_printk)
	lw	$2,%lo(_printk)($2)
	addiu	$4,$4,%lo($LC17)
	addiu	$5,$23,12
	jalr	$2
	addu	$6,$fp,$6

	j	$L62
	li	$2,-2			# 0xfffffffffffffffe

	.set	macro
	.set	reorder
	.end	apply_relocate
	.size	apply_relocate, .-apply_relocate
	.section	.text.unlikely.apply_relocate
$LCOLDE18:
	.section	.text.apply_relocate
$LHOTE18:
	.section	.text.unlikely.apply_relocate_add,"ax",@progbits
	.align	2
$LCOLDB19:
	.section	.text.apply_relocate_add,"ax",@progbits
$LHOTB19:
	.align	2
	.align	5
	.globl	apply_relocate_add
	.set	nomips16
	.ent	apply_relocate_add
	.type	apply_relocate_add, @function
apply_relocate_add:
	.frame	$sp,56,$31		# vars= 0, regs= 10/0, args= 16, gp= 0
	.mask	0xc0ff0000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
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
	move	$20,$4
	sw	$5,60($sp)
	lw	$fp,72($sp)
	sll	$17,$7,3
	sll	$7,$7,5
	addu	$17,$17,$7
	addu	$17,$4,$17
	lw	$16,12($17)
	lw	$3,20($17)
	sltu	$3,$3,12
	bne	$3,$0,$L72
	move	$2,$0

	sll	$19,$6,3
	sll	$6,$6,5
	addu	$19,$19,$6
	addu	$19,$4,$19
	move	$18,$0
	lui	$23,%hi(reloc_handlers_rela)
	addiu	$23,$23,%lo(reloc_handlers_rela)
	li	$22,2			# 0x2
	li	$21,-1431699456			# 0xffffffffaaaa0000
	j	$L75
	ori	$21,$21,0xaaab

	.align	5
$L79:
	lbu	$3,12($2)
	srl	$3,$3,4
	bne	$3,$22,$L78
	lui	$4,%hi($LC17)

	addiu	$18,$18,1
$L80:
	lw	$2,20($17)
	multu	$2,$21
	mfhi	$2
	srl	$2,$2,3
	sltu	$2,$18,$2
	beq	$2,$0,$L72
	addiu	$16,$16,12

$L75:
	lw	$2,28($17)
	sll	$3,$2,3
	sll	$2,$2,5
	addu	$2,$3,$2
	addu	$2,$20,$2
	lw	$5,12($2)
	lw	$4,4($16)
	srl	$2,$4,8
	sll	$2,$2,4
	lw	$3,12($19)
	addu	$2,$2,$3
	lw	$3,4($2)
	beq	$3,$0,$L79
	lw	$7,0($16)

$L73:
	andi	$4,$4,0xff
	sll	$4,$4,2
	addu	$4,$4,$23
	lw	$6,8($16)
	lw	$2,0($4)
	move	$4,$fp
	addu	$5,$7,$5
	jalr	$2
	addu	$6,$3,$6

	beq	$2,$0,$L80
	addiu	$18,$18,1

	.align	5
$L72:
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
	j	$31
	addiu	$sp,$sp,56

	.align	5
$L78:
	lw	$6,0($2)
	lui	$2,%hi(_printk)
	lw	$2,%lo(_printk)($2)
	addiu	$4,$4,%lo($LC17)
	addiu	$5,$fp,12
	lw	$3,60($sp)
	jalr	$2
	addu	$6,$3,$6

	j	$L72
	li	$2,-2			# 0xfffffffffffffffe

	.set	macro
	.set	reorder
	.end	apply_relocate_add
	.size	apply_relocate_add, .-apply_relocate_add
	.section	.text.unlikely.apply_relocate_add
$LCOLDE19:
	.section	.text.apply_relocate_add
$LHOTE19:
	.section	.text.unlikely.search_module_dbetables,"ax",@progbits
	.align	2
$LCOLDB20:
	.section	.text.search_module_dbetables,"ax",@progbits
$LHOTB20:
	.align	2
	.align	5
	.globl	search_module_dbetables
	.set	nomips16
	.ent	search_module_dbetables
	.type	search_module_dbetables, @function
search_module_dbetables:
	.frame	$sp,40,$31		# vars= 0, regs= 5/0, args= 16, gp= 0
	.mask	0x800f0000,-4
	.fmask	0x00000000,0
	addiu	$sp,$sp,-40
	sw	$31,36($sp)
	sw	$19,32($sp)
	sw	$18,28($sp)
	sw	$17,24($sp)
	sw	$16,20($sp)
	move	$17,$4
#APP
 # 434 "arch/mips/kernel/module.c" 1
	raw_local_irq_save	$19
 # 0 "" 2
#NO_APP
	lui	$2,%hi(dbe_list)
	lw	$16,%lo(dbe_list)($2)
	lw	$2,0($16)
#APP
 # 273 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/processor.h" 1
		.set	mips4		
	pref	0, ($2)	
	.set	mips0		

 # 0 "" 2
#NO_APP
	lui	$3,%hi(dbe_list)
	addiu	$3,$3,%lo(dbe_list)
	.set	noreorder
	.set	nomacro
	beq	$16,$3,$L82
	move	$2,$0
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L83
	move	$18,$3
	.set	macro
	.set	reorder

	.align	5
$L88:
	lw	$16,0($16)
	lw	$3,0($16)
#APP
 # 273 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/processor.h" 1
		.set	mips4		
	pref	0, ($3)	
	.set	mips0		

 # 0 "" 2
#NO_APP
	.set	noreorder
	.set	nomacro
	beq	$16,$18,$L91
	andi	$3,$19,0x1
	.set	macro
	.set	reorder

$L83:
	lw	$5,12($16)
	lw	$4,8($16)
	addiu	$5,$5,-8
	.set	noreorder
	.set	nomacro
	jal	search_extable
	move	$6,$17
	.set	macro
	.set	reorder

	beq	$2,$0,$L88
$L82:
	andi	$3,$19,0x1
$L91:
	beq	$3,$0,$L89
$L84:
#APP
 # 213 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/irqflags.h" 1
	raw_local_irq_restore	$19
 # 0 "" 2
#NO_APP
	lw	$31,36($sp)
$L90:
	lw	$19,32($sp)
	lw	$18,28($sp)
	lw	$17,24($sp)
	lw	$16,20($sp)
	.set	noreorder
	.set	nomacro
	j	$31
	addiu	$sp,$sp,40
	.set	macro
	.set	reorder

	.align	5
$L89:
#APP
 # 213 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/irqflags.h" 1
	raw_local_irq_restore	$19
 # 0 "" 2
#NO_APP
	.set	noreorder
	.set	nomacro
	j	$L90
	lw	$31,36($sp)
	.set	macro
	.set	reorder

	.end	search_module_dbetables
	.size	search_module_dbetables, .-search_module_dbetables
	.section	.text.unlikely.search_module_dbetables
$LCOLDE20:
	.section	.text.search_module_dbetables
$LHOTE20:
	.section	.rodata.str1.4
	.align	2
$LC21:
	.ascii	"__dbe_table\000"
	.section	.text.unlikely.module_finalize,"ax",@progbits
	.align	2
$LCOLDB22:
	.section	.text.module_finalize,"ax",@progbits
$LHOTB22:
	.align	2
	.align	5
	.globl	module_finalize
	.set	nomips16
	.ent	module_finalize
	.type	module_finalize, @function
module_finalize:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	lhu	$2,50($4)
	sll	$3,$2,3
	sll	$2,$2,5
	addu	$2,$3,$2
	addu	$2,$5,$2
	lw	$11,16($2)
	addiu	$9,$6,212
	sw	$9,212($6)
	sw	$9,216($6)
	lhu	$2,48($4)
	sll	$3,$2,3
	sll	$2,$2,5
	addu	$2,$3,$2
	addu	$2,$5,$2
	sltu	$2,$5,$2
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L93
	addu	$11,$4,$11
	.set	macro
	.set	reorder

	move	$2,$5
	lui	$12,%hi($LC21)
	addiu	$12,$12,%lo($LC21)
	lui	$10,%hi(dbe_list)
	addiu	$13,$10,%lo(dbe_list)
	.align	5
$L95:
	lw	$7,0($2)
	addu	$7,$11,$7
	move	$3,$12
#APP
 # 77 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/string.h" 1
	.set	noreorder
	.set	noat
	lbu	$8,($3)
1:	lbu	$1,($7)
	addiu	$3,1
	bne	$1,$8,2f
	addiu	$7,1
	bnez	$8,1b
	lbu	$8,($3)
	move	$8,$1
2:	subu	$8,$1
3:	.set	at
	.set	reorder
 # 0 "" 2
#NO_APP
	bne	$8,$0,$L94
	lw	$3,12($2)
	sw	$3,220($6)
	lw	$7,12($2)
	lw	$3,20($2)
	addu	$3,$7,$3
	sw	$3,224($6)
#APP
 # 102 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/irqflags.h" 1
	raw_local_irq_disable
 # 0 "" 2
#NO_APP
	lw	$3,%lo(dbe_list)($10)
	sw	$9,4($3)
	sw	$3,212($6)
	sw	$13,216($6)
	sw	$9,%lo(dbe_list)($10)
#APP
 # 52 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/irqflags.h" 1
	raw_local_irq_enable
 # 0 "" 2
#NO_APP
$L94:
	addiu	$2,$2,40
	lhu	$3,48($4)
	sll	$7,$3,3
	sll	$3,$3,5
	addu	$3,$7,$3
	addu	$3,$5,$3
	sltu	$3,$2,$3
	bne	$3,$0,$L95
$L93:
	.set	noreorder
	.set	nomacro
	j	$31
	move	$2,$0
	.set	macro
	.set	reorder

	.end	module_finalize
	.size	module_finalize, .-module_finalize
	.section	.text.unlikely.module_finalize
$LCOLDE22:
	.section	.text.module_finalize
$LHOTE22:
	.section	.text.unlikely.module_arch_cleanup,"ax",@progbits
	.align	2
$LCOLDB23:
	.section	.text.module_arch_cleanup,"ax",@progbits
$LHOTB23:
	.align	2
	.align	5
	.globl	module_arch_cleanup
	.set	nomips16
	.ent	module_arch_cleanup
	.type	module_arch_cleanup, @function
module_arch_cleanup:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
#APP
 # 102 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/irqflags.h" 1
	raw_local_irq_disable
 # 0 "" 2
#NO_APP
	lw	$2,216($4)
	lw	$3,212($4)
	sw	$2,4($3)
	sw	$3,0($2)
	li	$2,1048576			# 0x100000
	addiu	$2,$2,256
	sw	$2,212($4)
	li	$2,2097152			# 0x200000
	addiu	$2,$2,512
	sw	$2,216($4)
#APP
 # 52 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/irqflags.h" 1
	raw_local_irq_enable
 # 0 "" 2
#NO_APP
	j	$31
	.end	module_arch_cleanup
	.size	module_arch_cleanup, .-module_arch_cleanup
	.section	.text.unlikely.module_arch_cleanup
$LCOLDE23:
	.section	.text.module_arch_cleanup
$LHOTE23:
	.rdata
	.align	2
	.type	reloc_handlers_rel, @object
	.size	reloc_handlers_rel, 28
reloc_handlers_rel:
	.word	apply_r_mips_none
	.space	4
	.word	apply_r_mips_32_rel
	.space	4
	.word	apply_r_mips_26_rel
	.word	apply_r_mips_hi16_rel
	.word	apply_r_mips_lo16_rel
	.local	mips_hi16_list
	.comm	mips_hi16_list,4,4
	.align	2
	.type	reloc_handlers_rela, @object
	.size	reloc_handlers_rela, 120
reloc_handlers_rela:
	.word	apply_r_mips_none
	.space	4
	.word	apply_r_mips_32_rela
	.space	4
	.word	apply_r_mips_26_rela
	.word	apply_r_mips_hi16_rela
	.word	apply_r_mips_lo16_rela
	.space	44
	.word	apply_r_mips_64_rela
	.space	36
	.word	apply_r_mips_higher_rela
	.word	apply_r_mips_highest_rela
	.data
	.align	2
	.type	dbe_list, @object
	.size	dbe_list, 8
dbe_list:
	.word	dbe_list
	.word	dbe_list
	.ident	"GCC: (Buildroot 2011.08) 4.6.1"
