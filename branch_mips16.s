	.file	1 "branch_mips16.c"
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
	.ascii	"X\000"
	.align	2
$LC1:
	.ascii	"\000"
	.align	2
$LC2:
	.ascii	", extended\000"
	.align	2
$LC3:
	.ascii	"<3>[%s] JAL%s 0x%x  =>  GPR=0x%lx, EPC=0x%lx [word=0x%x]"
	.ascii	"\012\000"
	.align	2
$LC4:
	.ascii	"<3>[%s] JR(%d) r%d  =>  JR 0x%lx GPR=0x%lx delay_slot_si"
	.ascii	"ze=%d [word=0x%x]\012\000"
	.align	2
$LC5:
	.ascii	"<3>[%s] JR(%d) ra  =>  JR 0x%lx [word=0x%x]\012\000"
	.align	2
$LC6:
	.ascii	"<3>[%s] ERROR - no unaligned handling for instruction 0x"
	.ascii	"%x (opcode=%d%s) at address 0x%x\012\000"
	.align	2
$LC7:
	.ascii	"[%s] %s: ERROR on reading instruction - sending SIGSEGV."
	.ascii	"\012\000"
#NO_APP
	.section	.text.unlikely.__compute_return_epc_mips16,"ax",@progbits
	.align	2
$LCOLDB8:
	.section	.text.__compute_return_epc_mips16,"ax",@progbits
$LHOTB8:
	.align	2
	.align	5
	.globl	__compute_return_epc_mips16
	.set	nomips16
	.ent	__compute_return_epc_mips16
	.type	__compute_return_epc_mips16, @function
__compute_return_epc_mips16:
	.frame	$sp,80,$31		# vars= 24, regs= 5/0, args= 32, gp= 0
	.mask	0x800f0000,-4
	.fmask	0x00000000,0
	addiu	$sp,$sp,-80
	sw	$31,76($sp)
	sw	$19,72($sp)
	sw	$18,68($sp)
	sw	$17,64($sp)
	sw	$16,60($sp)
	move	$16,$4
	lw	$17,172($4)
	li	$18,-2			# 0xfffffffffffffffe
	and	$18,$17,$18
	addiu	$4,$sp,32
	move	$5,$0
	.set	noreorder
	.set	nomacro
	jal	memset
	li	$6,12			# 0xc
	.set	macro
	.set	reorder

	move	$2,$0
#APP
 # 251 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/inst_mips16.h" 1
	1:	lh	$3, 0($18)				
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
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L59
	sh	$3,32($sp)
	.set	macro
	.set	reorder

$L6:
	lw	$6,0($28)
	lui	$2,%hi(_printk)
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC7)
	addiu	$4,$4,%lo($LC7)
	lui	$5,%hi(__func__.8761)
	addiu	$5,$5,%lo(__func__.8761)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$6,$6,492
	.set	macro
	.set	reorder

	li	$4,11			# 0xb
	.set	noreorder
	.set	nomacro
	jal	force_sig
	lw	$5,0($28)
	.set	macro
	.set	reorder

	li	$2,-14			# 0xfffffffffffffff2
	.align	5
$L14:
	lw	$31,76($sp)
	lw	$19,72($sp)
	lw	$18,68($sp)
	lw	$17,64($sp)
	lw	$16,60($sp)
	.set	noreorder
	.set	nomacro
	j	$31
	addiu	$sp,$sp,80
	.set	macro
	.set	reorder

	.align	5
$L59:
	lw	$2,32($sp)
	srl	$2,$2,27
	li	$3,30			# 0x1e
	.set	noreorder
	.set	nomacro
	beq	$2,$3,$L3
	sw	$2,40($sp)
	.set	macro
	.set	reorder

	li	$3,3			# 0x3
	.set	noreorder
	.set	nomacro
	beq	$2,$3,$L68
	move	$3,$0
	.set	macro
	.set	reorder

$L4:
	move	$19,$17
	li	$5,-2			# 0xfffffffffffffffe
	and	$5,$17,$5
	lw	$4,40($sp)
	xori	$4,$4,0x3
$L67:
	li	$2,4			# 0x4
	li	$3,2			# 0x2
	move	$18,$2
	movn	$18,$3,$4
$L7:
	addu	$18,$18,$5
	addiu	$4,$sp,44
	move	$5,$0
	.set	noreorder
	.set	nomacro
	jal	memset
	li	$6,12			# 0xc
	.set	macro
	.set	reorder

	move	$2,$0
#APP
 # 251 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/inst_mips16.h" 1
	1:	lh	$3, 0($18)				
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
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L6
	sh	$3,44($sp)
	.set	macro
	.set	reorder

	lw	$2,44($sp)
	srl	$2,$2,27
	li	$3,30			# 0x1e
	.set	noreorder
	.set	nomacro
	beq	$2,$3,$L9
	sw	$2,52($sp)
	.set	macro
	.set	reorder

	li	$3,3			# 0x3
	.set	noreorder
	.set	nomacro
	beq	$2,$3,$L69
	move	$3,$0
	.set	macro
	.set	reorder

$L10:
	sw	$0,24($16)
	lw	$2,40($sp)
	sltu	$3,$2,30
	.set	noreorder
	.set	nomacro
	bne	$3,$0,$L60
	sll	$4,$2,2
	.set	macro
	.set	reorder

$L16:
	lui	$2,%hi(_printk)
$L70:
	lw	$2,%lo(_printk)($2)
	lw	$6,32($sp)
	lw	$3,36($sp)
	.set	noreorder
	.set	nomacro
	bne	$3,$0,$L61
	lw	$7,40($sp)
	.set	macro
	.set	reorder

$L55:
	lui	$3,%hi($LC1)
	addiu	$3,$3,%lo($LC1)
$L35:
	sw	$3,16($sp)
	sw	$17,20($sp)
	lui	$4,%hi($LC6)
	addiu	$4,$4,%lo($LC6)
	lui	$5,%hi(__func__.8761)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$5,$5,%lo(__func__.8761)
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
	j	$L14
	li	$2,-14			# 0xfffffffffffffff2
	.set	macro
	.set	reorder

	.align	5
$L3:
	move	$3,$0
$L68:
#APP
 # 256 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/inst_mips16.h" 1
	1:	lh	$4, 2($18)				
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
	.set	noreorder
	.set	nomacro
	bne	$3,$0,$L6
	sh	$4,34($sp)
	.set	macro
	.set	reorder

	li	$3,30			# 0x1e
	.set	noreorder
	.set	nomacro
	beq	$2,$3,$L62
	lw	$2,32($sp)
	.set	macro
	.set	reorder

$L5:
	move	$19,$17
	li	$5,-2			# 0xfffffffffffffffe
	and	$5,$17,$5
	lw	$4,40($sp)
	li	$2,30			# 0x1e
	.set	noreorder
	.set	nomacro
	beq	$4,$2,$L7
	li	$18,4			# 0x4
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L67
	xori	$4,$4,0x3
	.set	macro
	.set	reorder

	.align	5
$L9:
	move	$3,$0
$L69:
#APP
 # 256 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/inst_mips16.h" 1
	1:	lh	$4, 2($18)				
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
	.set	noreorder
	.set	nomacro
	bne	$3,$0,$L6
	sh	$4,46($sp)
	.set	macro
	.set	reorder

	li	$3,30			# 0x1e
	.set	noreorder
	.set	nomacro
	bne	$2,$3,$L10
	lw	$2,44($sp)
	.set	macro
	.set	reorder

	ext	$2,$2,11,5
	sw	$2,52($sp)
	li	$2,1			# 0x1
	.set	noreorder
	.set	nomacro
	j	$L10
	sw	$2,48($sp)
	.set	macro
	.set	reorder

	.align	5
$L60:
	lui	$3,%hi($L38)
	addiu	$3,$3,%lo($L38)
	addu	$3,$3,$4
	lw	$3,0($3)
	j	$3
	.rdata
	.align	2
	.align	2
$L38:
	.word	$L16
	.word	$L16
	.word	$L26
	.word	$L11
	.word	$L57
	.word	$L37
	.word	$L16
	.word	$L16
	.word	$L16
	.word	$L16
	.word	$L16
	.word	$L16
	.word	$L29
	.word	$L16
	.word	$L16
	.word	$L16
	.word	$L16
	.word	$L16
	.word	$L16
	.word	$L16
	.word	$L16
	.word	$L16
	.word	$L16
	.word	$L16
	.word	$L16
	.word	$L16
	.word	$L16
	.word	$L16
	.word	$L16
	.word	$L15
	.section	.text.__compute_return_epc_mips16
	.align	5
$L61:
	lui	$3,%hi($LC2)
	.set	noreorder
	.set	nomacro
	j	$L35
	addiu	$3,$3,%lo($LC2)
	.set	macro
	.set	reorder

	.align	5
$L15:
	li	$2,2031616			# 0x1f0000
	lw	$3,32($sp)
	and	$2,$3,$2
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L16
	ext	$6,$3,21,3
	.set	macro
	.set	reorder

	sltu	$2,$6,7
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L70
	lui	$2,%hi(_printk)
	.set	macro
	.set	reorder

	sll	$3,$6,2
	lui	$2,%hi($L21)
	addiu	$2,$2,%lo($L21)
	addu	$2,$2,$3
	lw	$2,0($2)
	j	$2
	.rdata
	.align	2
	.align	2
$L21:
	.word	$L43
	.word	$L18
	.word	$L19
	.word	$L16
	.word	$L43
	.word	$L18
	.word	$L44
	.section	.text.__compute_return_epc_mips16
	.align	5
$L29:
	lw	$3,32($sp)
	ext	$3,$3,24,3
	.set	noreorder
	.set	nomacro
	beq	$3,$0,$L30
	li	$4,1			# 0x1
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	bne	$3,$4,$L16
	move	$4,$0
	.set	macro
	.set	reorder

$L30:
	li	$3,-134217728			# 0xfffffffff8000000
	lw	$5,32($sp)
	and	$5,$5,$3
	li	$3,-268435456			# 0xfffffffff0000000
	.set	noreorder
	.set	nomacro
	beq	$5,$3,$L63
	lw	$3,32($sp)
	.set	macro
	.set	reorder

$L32:
	lbu	$5,33($sp)
$L33:
	lw	$3,120($16)
	.set	noreorder
	.set	nomacro
	beq	$3,$4,$L16
	sll	$5,$5,1
	.set	macro
	.set	reorder

	lw	$4,172($16)
	li	$6,30			# 0x1e
	.set	noreorder
	.set	nomacro
	beq	$2,$6,$L34
	li	$3,4			# 0x4
	.set	macro
	.set	reorder

	xori	$2,$2,0x3
	li	$6,4			# 0x4
	li	$3,2			# 0x2
	movz	$3,$6,$2
$L34:
	addu	$3,$3,$5
	addu	$3,$3,$4
	.set	noreorder
	.set	nomacro
	j	$L16
	sw	$3,172($16)
	.set	macro
	.set	reorder

	.align	5
$L11:
	lw	$2,52($sp)
	li	$3,30			# 0x1e
	.set	noreorder
	.set	nomacro
	beq	$2,$3,$L12
	li	$4,4			# 0x4
	.set	macro
	.set	reorder

	xori	$4,$2,0x3
	li	$3,4			# 0x4
	li	$5,2			# 0x2
	movn	$3,$5,$4
	move	$4,$3
$L12:
	addiu	$19,$19,4
	addu	$4,$19,$4
	sw	$4,148($16)
	li	$2,-268435456			# 0xfffffffff0000000
	and	$19,$19,$2
	lw	$3,32($sp)
	ext	$7,$3,21,5
	sll	$7,$7,16
	ext	$2,$3,16,5
	sll	$2,$2,21
	or	$7,$7,$2
	lhu	$2,34($sp)
	or	$7,$7,$2
	sll	$2,$7,2
	or	$19,$2,$19
	lui	$2,%hi(_printk)
	ext	$3,$3,26,1
	.set	noreorder
	.set	nomacro
	bne	$3,$0,$L64
	lw	$2,%lo(_printk)($2)
	.set	macro
	.set	reorder

$L42:
	lui	$6,%hi($LC1)
	addiu	$6,$6,%lo($LC1)
$L13:
	sw	$4,16($sp)
	lw	$3,32($sp)
	ext	$4,$3,26,1
	xori	$4,$4,0x1
	or	$4,$19,$4
	sw	$4,20($sp)
	sw	$3,24($sp)
	lui	$4,%hi($LC3)
	addiu	$4,$4,%lo($LC3)
	lui	$5,%hi(__func__.8761)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$5,$5,%lo(__func__.8761)
	.set	macro
	.set	reorder

	lw	$2,32($sp)
	ext	$2,$2,26,1
	xori	$2,$2,0x1
	or	$19,$19,$2
	sw	$19,172($16)
	.set	noreorder
	.set	nomacro
	j	$L14
	move	$2,$0
	.set	macro
	.set	reorder

	.align	5
$L26:
	li	$3,-134217728			# 0xfffffffff8000000
	lw	$4,32($sp)
	and	$4,$4,$3
	li	$3,-268435456			# 0xfffffffff0000000
	beq	$4,$3,$L65
$L27:
	lw	$4,172($16)
	lw	$5,32($sp)
	ext	$5,$5,16,11
	sll	$5,$5,1
	li	$6,30			# 0x1e
	.set	noreorder
	.set	nomacro
	beq	$2,$6,$L28
	li	$3,4			# 0x4
	.set	macro
	.set	reorder

	xori	$2,$2,0x3
	li	$6,4			# 0x4
	li	$3,2			# 0x2
	movz	$3,$6,$2
$L28:
	addu	$3,$5,$3
	addu	$3,$3,$4
	sw	$3,172($16)
	.set	noreorder
	.set	nomacro
	j	$L14
	move	$2,$0
	.set	macro
	.set	reorder

	.align	5
$L37:
	move	$5,$0
$L22:
	li	$2,-134217728			# 0xfffffffff8000000
	lw	$3,32($sp)
	and	$3,$3,$2
	li	$2,-268435456			# 0xfffffffff0000000
	.set	noreorder
	.set	nomacro
	beq	$3,$2,$L66
	lw	$2,32($sp)
	.set	macro
	.set	reorder

$L23:
	lbu	$4,33($sp)
$L24:
	lw	$3,32($sp)
	ext	$3,$3,24,3
	addiu	$3,$3,6
	sll	$3,$3,2
	addu	$3,$16,$3
	lw	$3,0($3)
	.set	noreorder
	.set	nomacro
	beq	$3,$5,$L14
	move	$2,$0
	.set	macro
	.set	reorder

	lw	$5,172($16)
	sll	$4,$4,1
	lw	$3,40($sp)
	li	$6,30			# 0x1e
	.set	noreorder
	.set	nomacro
	beq	$3,$6,$L25
	li	$2,4			# 0x4
	.set	macro
	.set	reorder

	xori	$2,$3,0x3
	li	$6,4			# 0x4
	li	$7,2			# 0x2
	movn	$6,$7,$2
	move	$2,$6
$L25:
	addu	$2,$2,$4
	addu	$2,$2,$5
	sw	$2,172($16)
	.set	noreorder
	.set	nomacro
	j	$L14
	move	$2,$0
	.set	macro
	.set	reorder

	.align	5
$L57:
	.set	noreorder
	.set	nomacro
	j	$L22
	li	$5,1			# 0x1
	.set	macro
	.set	reorder

	.align	5
$L66:
	ext	$4,$2,21,6
	sll	$4,$4,5
	ext	$3,$2,16,5
	sll	$3,$3,11
	or	$4,$4,$3
	ext	$2,$2,0,5
	andi	$2,$2,0x00ff
	or	$4,$4,$2
	.set	noreorder
	.set	nomacro
	j	$L24
	seh	$4,$4
	.set	macro
	.set	reorder

	.align	5
$L64:
	lui	$6,%hi($LC0)
	.set	noreorder
	.set	nomacro
	j	$L13
	addiu	$6,$6,%lo($LC0)
	.set	macro
	.set	reorder

	.align	5
$L44:
	move	$4,$0
$L20:
	addiu	$17,$17,2
	addu	$17,$17,$4
	sw	$17,148($16)
$L17:
	lw	$2,32($sp)
	ext	$7,$2,24,3
	addiu	$3,$7,6
	sll	$3,$3,2
	addu	$3,$16,$3
	lw	$3,0($3)
	sw	$3,172($16)
	sw	$3,16($sp)
	lw	$3,148($16)
	sw	$3,20($sp)
	sw	$4,24($sp)
	sw	$2,28($sp)
	lui	$2,%hi(_printk)
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC4)
	addiu	$4,$4,%lo($LC4)
	lui	$5,%hi(__func__.8761)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$5,$5,%lo(__func__.8761)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L22
	li	$5,1			# 0x1
	.set	macro
	.set	reorder

	.align	5
$L19:
	lw	$2,52($sp)
	li	$3,30			# 0x1e
	.set	noreorder
	.set	nomacro
	beq	$2,$3,$L20
	li	$4,4			# 0x4
	.set	macro
	.set	reorder

	xori	$2,$2,0x3
	li	$3,4			# 0x4
	li	$4,2			# 0x2
	.set	noreorder
	.set	nomacro
	j	$L20
	movz	$4,$3,$2
	.set	macro
	.set	reorder

	.align	5
$L18:
	lw	$7,148($16)
	sw	$7,172($16)
	lw	$2,32($sp)
	sw	$2,16($sp)
	lui	$2,%hi(_printk)
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC5)
	addiu	$4,$4,%lo($LC5)
	lui	$5,%hi(__func__.8761)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$5,$5,%lo(__func__.8761)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L22
	li	$5,1			# 0x1
	.set	macro
	.set	reorder

	.align	5
$L43:
	.set	noreorder
	.set	nomacro
	j	$L17
	move	$4,$0
	.set	macro
	.set	reorder

	.align	5
$L65:
	lw	$4,172($16)
	lw	$2,32($sp)
	ext	$5,$2,21,6
	sll	$5,$5,5
	ext	$3,$2,16,5
	sll	$3,$3,11
	or	$5,$5,$3
	ext	$2,$2,0,5
	andi	$2,$2,0x00ff
	or	$5,$5,$2
	seh	$5,$5
	sll	$5,$5,1
	.set	noreorder
	.set	nomacro
	j	$L28
	li	$3,2			# 0x2
	.set	macro
	.set	reorder

	.align	5
$L62:
	ext	$2,$2,11,5
	sw	$2,40($sp)
	li	$2,1			# 0x1
	.set	noreorder
	.set	nomacro
	j	$L5
	sw	$2,36($sp)
	.set	macro
	.set	reorder

	.align	5
$L63:
	ext	$6,$3,21,6
	sll	$6,$6,5
	ext	$5,$3,16,5
	sll	$5,$5,11
	or	$5,$6,$5
	ext	$3,$3,0,5
	andi	$3,$3,0x00ff
	or	$5,$5,$3
	.set	noreorder
	.set	nomacro
	j	$L33
	seh	$5,$5
	.set	macro
	.set	reorder

	.end	__compute_return_epc_mips16
	.size	__compute_return_epc_mips16, .-__compute_return_epc_mips16
	.section	.text.unlikely.__compute_return_epc_mips16
$LCOLDE8:
	.section	.text.__compute_return_epc_mips16
$LHOTE8:
	.rdata
	.align	2
	.type	__func__.8761, @object
	.size	__func__.8761, 28
__func__.8761:
	.ascii	"__compute_return_epc_mips16\000"
	.ident	"GCC: (Buildroot 2011.08) 4.6.1"
