	.file	1 "branch.c"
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

	.section	.rodata.str1.4,"aMS",@progbits,1
	.align	2
$LC0:
	.ascii	"%s: DSP branch but not DSP ASE - sending SIGBUS.\012\000"
#NO_APP
	.section	.text.unlikely.__compute_return_epc,"ax",@progbits
	.align	2
$LCOLDB1:
	.section	.text.__compute_return_epc,"ax",@progbits
$LHOTB1:
	.align	2
	.align	5
	.globl	__compute_return_epc
	.set	nomips16
	.ent	__compute_return_epc
	.type	__compute_return_epc, @function
__compute_return_epc:
	.frame	$sp,24,$31		# vars= 0, regs= 1/0, args= 16, gp= 0
	.mask	0x80000000,-4
	.fmask	0x00000000,0
	addiu	$sp,$sp,-24
	sw	$31,20($sp)
	lw	$2,172($4)
	andi	$3,$2,0x1
	bne	$3,$0,$L55
$L2:
	move	$3,$0
#APP
 # 41 "arch/mips/kernel/branch.c" 1
	1:	lw	$5, 0($2)				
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
	bne	$3,$0,$L56
$L4:
	srl	$3,$5,26
	sltu	$6,$3,24
	.set	noreorder
	.set	nomacro
	bne	$6,$0,$L57
	sw	$0,24($4)
	.set	macro
	.set	reorder

$L49:
	.set	noreorder
	.set	nomacro
	j	$L3
	move	$2,$0
	.set	macro
	.set	reorder

	.align	5
$L57:
	sll	$3,$3,2
	lui	$6,%hi($L14)
	addiu	$6,$6,%lo($L14)
	addu	$3,$6,$3
	lw	$3,0($3)
	j	$3
	.rdata
	.align	2
	.align	2
$L14:
	.word	$L5
	.word	$L6
	.word	$L7
	.word	$L8
	.word	$L9
	.word	$L10
	.word	$L11
	.word	$L12
	.word	$L49
	.word	$L49
	.word	$L49
	.word	$L49
	.word	$L49
	.word	$L49
	.word	$L49
	.word	$L49
	.word	$L49
	.word	$L13
	.word	$L49
	.word	$L49
	.word	$L9
	.word	$L10
	.word	$L11
	.word	$L12
	.section	.text.__compute_return_epc
	.align	5
$L55:
	jal	__compute_return_epc_mips16
$L3:
	lw	$31,20($sp)
	.set	noreorder
	.set	nomacro
	j	$31
	addiu	$sp,$sp,24
	.set	macro
	.set	reorder

	.align	5
$L8:
	addiu	$3,$2,8
	sw	$3,148($4)
$L7:
	addiu	$2,$2,4
	sra	$2,$2,28
	sll	$2,$2,28
	ext	$5,$5,0,26
	sll	$5,$5,2
	or	$5,$2,$5
	sw	$5,172($4)
	.set	noreorder
	.set	nomacro
	j	$L3
	move	$2,$0
	.set	macro
	.set	reorder

	.align	5
$L6:
	ext	$3,$5,16,5
	sltu	$6,$3,29
	.set	noreorder
	.set	nomacro
	bne	$6,$0,$L58
	lui	$6,%hi($L22)
	.set	macro
	.set	reorder

$L51:
	.set	noreorder
	.set	nomacro
	j	$L3
	move	$2,$0
	.set	macro
	.set	reorder

	.align	5
$L13:
	lui	$3,%hi(cpu_data+8)
	lw	$3,%lo(cpu_data+8)($3)
	andi	$3,$3,0x20
	bne	$3,$0,$L59
$L40:
	lw	$3,0($28)
	lw	$8,832($3)
	ext	$3,$5,16,5
$L66:
	sra	$6,$3,2
	sltu	$7,$0,$6
	addiu	$6,$6,23
	addu	$6,$6,$7
	andi	$3,$3,0x3
	li	$7,1			# 0x1
	.set	noreorder
	.set	nomacro
	beq	$3,$7,$L42
	slt	$7,$3,2
	.set	macro
	.set	reorder

	bne	$7,$0,$L60
$L43:
	li	$7,2			# 0x2
	.set	noreorder
	.set	nomacro
	beq	$3,$7,$L41
	li	$7,3			# 0x3
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	beq	$3,$7,$L67
	li	$7,1			# 0x1
	.set	macro
	.set	reorder

$L52:
	.set	noreorder
	.set	nomacro
	j	$L3
	move	$2,$0
	.set	macro
	.set	reorder

	.align	5
$L12:
	ext	$3,$5,21,5
	addiu	$3,$3,6
	sll	$3,$3,2
	addu	$3,$4,$3
	lw	$6,0($3)
	.set	noreorder
	.set	nomacro
	blez	$6,$L39
	addiu	$3,$2,8
	.set	macro
	.set	reorder

	addiu	$2,$2,4
	seh	$5,$5
	sll	$5,$5,2
	addu	$3,$2,$5
$L39:
	sw	$3,172($4)
	.set	noreorder
	.set	nomacro
	j	$L3
	move	$2,$0
	.set	macro
	.set	reorder

	.align	5
$L5:
	andi	$3,$5,0x3f
	li	$6,8			# 0x8
	.set	noreorder
	.set	nomacro
	beq	$3,$6,$L15
	li	$6,9			# 0x9
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	beq	$3,$6,$L61
	ext	$3,$5,11,5
	.set	macro
	.set	reorder

$L53:
	.set	noreorder
	.set	nomacro
	j	$L3
	move	$2,$0
	.set	macro
	.set	reorder

	.align	5
$L11:
	ext	$3,$5,21,5
	addiu	$3,$3,6
	sll	$3,$3,2
	addu	$3,$4,$3
	lw	$6,0($3)
	.set	noreorder
	.set	nomacro
	blez	$6,$L62
	addiu	$3,$2,8
	.set	macro
	.set	reorder

$L37:
	sw	$3,172($4)
	.set	noreorder
	.set	nomacro
	j	$L3
	move	$2,$0
	.set	macro
	.set	reorder

	.align	5
$L9:
	ext	$6,$5,21,5
	addiu	$6,$6,6
	sll	$6,$6,2
	addu	$6,$4,$6
	ext	$3,$5,16,5
	addiu	$3,$3,6
	sll	$3,$3,2
	addu	$3,$4,$3
	lw	$7,0($6)
	lw	$6,0($3)
	.set	noreorder
	.set	nomacro
	beq	$7,$6,$L63
	addiu	$3,$2,8
	.set	macro
	.set	reorder

$L33:
	sw	$3,172($4)
	.set	noreorder
	.set	nomacro
	j	$L3
	move	$2,$0
	.set	macro
	.set	reorder

	.align	5
$L10:
	ext	$6,$5,21,5
	addiu	$6,$6,6
	sll	$6,$6,2
	addu	$6,$4,$6
	ext	$3,$5,16,5
	addiu	$3,$3,6
	sll	$3,$3,2
	addu	$3,$4,$3
	lw	$7,0($6)
	lw	$6,0($3)
	.set	noreorder
	.set	nomacro
	beq	$7,$6,$L35
	addiu	$3,$2,8
	.set	macro
	.set	reorder

	addiu	$2,$2,4
	seh	$5,$5
	sll	$5,$5,2
	addu	$3,$2,$5
$L35:
	sw	$3,172($4)
	.set	noreorder
	.set	nomacro
	j	$L3
	move	$2,$0
	.set	macro
	.set	reorder

	.align	5
$L61:
	addiu	$3,$3,6
	sll	$3,$3,2
	addu	$3,$4,$3
	addiu	$2,$2,8
	sw	$2,0($3)
$L15:
	ext	$2,$5,21,5
	addiu	$2,$2,6
	sll	$2,$2,2
	addu	$2,$4,$2
	lw	$2,0($2)
	sw	$2,172($4)
	.set	noreorder
	.set	nomacro
	j	$L3
	move	$2,$0
	.set	macro
	.set	reorder

	.align	5
$L58:
	sll	$3,$3,2
	addiu	$6,$6,%lo($L22)
	addu	$3,$6,$3
	lw	$3,0($3)
	j	$3
	.rdata
	.align	2
	.align	2
$L22:
	.word	$L17
	.word	$L18
	.word	$L17
	.word	$L18
	.word	$L51
	.word	$L51
	.word	$L51
	.word	$L51
	.word	$L51
	.word	$L51
	.word	$L51
	.word	$L51
	.word	$L51
	.word	$L51
	.word	$L51
	.word	$L51
	.word	$L19
	.word	$L20
	.word	$L19
	.word	$L20
	.word	$L51
	.word	$L51
	.word	$L51
	.word	$L51
	.word	$L51
	.word	$L51
	.word	$L51
	.word	$L51
	.word	$L21
	.section	.text.__compute_return_epc
	.align	5
$L59:
	lw	$3,8($28)
	ext	$3,$3,16,1
	beq	$3,$0,$L40
#APP
 # 183 "arch/mips/kernel/branch.c" 1
	cfc1	$8,$31
 # 0 "" 2
#NO_APP
	.set	noreorder
	.set	nomacro
	j	$L66
	ext	$3,$5,16,5
	.set	macro
	.set	reorder

	.align	5
$L63:
	addiu	$2,$2,4
	seh	$5,$5
	sll	$5,$5,2
	.set	noreorder
	.set	nomacro
	j	$L33
	addu	$3,$2,$5
	.set	macro
	.set	reorder

	.align	5
$L62:
	addiu	$2,$2,4
	seh	$5,$5
	sll	$5,$5,2
	.set	noreorder
	.set	nomacro
	j	$L37
	addu	$3,$2,$5
	.set	macro
	.set	reorder

	.align	5
$L60:
	bne	$3,$0,$L52
$L41:
	nor	$8,$0,$8
	li	$7,1			# 0x1
	sll	$6,$7,$6
	and	$6,$8,$6
	.set	noreorder
	.set	nomacro
	beq	$6,$0,$L45
	addiu	$3,$2,8
	.set	macro
	.set	reorder

	addiu	$2,$2,4
	seh	$5,$5
	sll	$5,$5,2
	addu	$3,$2,$5
$L45:
	sw	$3,172($4)
	.set	noreorder
	.set	nomacro
	j	$L3
	move	$2,$0
	.set	macro
	.set	reorder

	.align	5
$L42:
	li	$7,1			# 0x1
$L67:
	sll	$6,$7,$6
	and	$8,$8,$6
	.set	noreorder
	.set	nomacro
	beq	$8,$0,$L47
	addiu	$3,$2,8
	.set	macro
	.set	reorder

	addiu	$2,$2,4
	seh	$5,$5
	sll	$5,$5,2
	addu	$3,$2,$5
$L47:
	sw	$3,172($4)
	.set	noreorder
	.set	nomacro
	j	$L3
	move	$2,$0
	.set	macro
	.set	reorder

$L21:
	lui	$3,%hi(cpu_data+12)
	lw	$3,%lo(cpu_data+12)($3)
	andi	$3,$3,0x10
	beq	$3,$0,$L29
#APP
 # 110 "arch/mips/kernel/branch.c" 1
		.set	push				
	.set	noat				
	# rddsp $1, 0x1				
	.word	0x7c000cb8 | (0x1 << 16)	
	move	$6, $1				
	.set	pop				

 # 0 "" 2
#NO_APP
	sltu	$6,$6,32
	.set	noreorder
	.set	nomacro
	bne	$6,$0,$L31
	addiu	$3,$2,8
	.set	macro
	.set	reorder

	addiu	$2,$2,4
	seh	$5,$5
	sll	$5,$5,2
	addu	$3,$2,$5
$L31:
	sw	$3,172($4)
	.set	noreorder
	.set	nomacro
	j	$L3
	move	$2,$0
	.set	macro
	.set	reorder

$L20:
	addiu	$3,$2,8
	sw	$3,148($4)
	ext	$6,$5,21,5
	addiu	$6,$6,6
	sll	$6,$6,2
	addu	$6,$4,$6
	lw	$6,0($6)
	.set	noreorder
	.set	nomacro
	bltz	$6,$L28
	seh	$5,$5
	.set	macro
	.set	reorder

	addiu	$2,$2,4
	sll	$5,$5,2
	addu	$3,$2,$5
$L28:
	sw	$3,172($4)
	.set	noreorder
	.set	nomacro
	j	$L3
	move	$2,$0
	.set	macro
	.set	reorder

$L19:
	addiu	$3,$2,8
	sw	$3,148($4)
	ext	$6,$5,21,5
	addiu	$6,$6,6
	sll	$6,$6,2
	addu	$6,$4,$6
	lw	$6,0($6)
	bltz	$6,$L64
$L27:
	sw	$3,172($4)
	.set	noreorder
	.set	nomacro
	j	$L3
	move	$2,$0
	.set	macro
	.set	reorder

$L18:
	ext	$3,$5,21,5
	addiu	$3,$3,6
	sll	$3,$3,2
	addu	$3,$4,$3
	lw	$6,0($3)
	.set	noreorder
	.set	nomacro
	bltz	$6,$L26
	addiu	$3,$2,8
	.set	macro
	.set	reorder

	addiu	$2,$2,4
	seh	$5,$5
	sll	$5,$5,2
	addu	$3,$2,$5
$L26:
	sw	$3,172($4)
	.set	noreorder
	.set	nomacro
	j	$L3
	move	$2,$0
	.set	macro
	.set	reorder

$L17:
	ext	$3,$5,21,5
	addiu	$3,$3,6
	sll	$3,$3,2
	addu	$3,$4,$3
	lw	$6,0($3)
	.set	noreorder
	.set	nomacro
	bltz	$6,$L65
	addiu	$3,$2,8
	.set	macro
	.set	reorder

$L24:
	sw	$3,172($4)
	.set	noreorder
	.set	nomacro
	j	$L3
	move	$2,$0
	.set	macro
	.set	reorder

$L65:
	addiu	$2,$2,4
	seh	$5,$5
	sll	$5,$5,2
	.set	noreorder
	.set	nomacro
	j	$L24
	addu	$3,$2,$5
	.set	macro
	.set	reorder

$L64:
	addiu	$2,$2,4
	seh	$5,$5
	sll	$5,$5,2
	.set	noreorder
	.set	nomacro
	j	$L27
	addu	$3,$2,$5
	.set	macro
	.set	reorder

	.align	5
$L56:
	li	$4,11			# 0xb
	.set	noreorder
	.set	nomacro
	jal	force_sig
	lw	$5,0($28)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L3
	li	$2,-14			# 0xfffffffffffffff2
	.set	macro
	.set	reorder

$L29:
	lw	$5,0($28)
	lui	$2,%hi(_printk)
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC0)
	addiu	$4,$4,%lo($LC0)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$5,$5,492
	.set	macro
	.set	reorder

	li	$4,10			# 0xa
	.set	noreorder
	.set	nomacro
	jal	force_sig
	lw	$5,0($28)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L3
	li	$2,-14			# 0xfffffffffffffff2
	.set	macro
	.set	reorder

	.end	__compute_return_epc
	.size	__compute_return_epc, .-__compute_return_epc
	.section	.text.unlikely.__compute_return_epc
$LCOLDE1:
	.section	.text.__compute_return_epc
$LHOTE1:
	.ident	"GCC: (Buildroot 2011.08) 4.6.1"
