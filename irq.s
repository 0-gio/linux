	.file	1 "irq.c"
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
	.section	.text.unlikely.allocate_irqno,"ax",@progbits
	.align	2
$LCOLDB0:
	.section	.text.allocate_irqno,"ax",@progbits
$LHOTB0:
	.align	2
	.align	5
	.globl	allocate_irqno
	.set	nomips16
	.ent	allocate_irqno
	.type	allocate_irqno, @function
allocate_irqno:
	.frame	$sp,32,$31		# vars= 0, regs= 3/0, args= 16, gp= 0
	.mask	0x80030000,-4
	.fmask	0x00000000,0
	addiu	$sp,$sp,-32
	sw	$31,28($sp)
	sw	$17,24($sp)
	sw	$16,20($sp)
$L2 = .
	lui	$16,%hi(irq_map)
	addiu	$16,$16,%lo(irq_map)
	li	$17,1			# 0x1
	move	$4,$16
$L8:
	li	$5,128			# 0x80
	.set	noreorder
	.set	nomacro
	jal	find_next_zero_bit
	move	$6,$0
	.set	macro
	.set	reorder

	slt	$3,$2,128
	.set	noreorder
	.set	nomacro
	beq	$3,$0,$L5
	move	$6,$2
	.set	macro
	.set	reorder

#APP
 # 266 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bitops.h" 1
			

 # 0 "" 2
#NO_APP
	srl	$3,$2,5
	sll	$3,$3,2
	addu	$3,$16,$3
	sll	$4,$17,$2
#APP
 # 287 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bitops.h" 1
		.set	push					
	.set	noreorder				
	.set	mips3					
1:	ll	$2, 0($3)		# test_and_set_bit	
	or	$5, $2, $4				
	sc	$5, 0($3)					
	beqz	$5, 2f					
	 and	$5, $2, $4				
	.subsection 2					
2:	b	1b					
	 nop						
	.previous					
	.set	pop					

 # 0 "" 2
 # 317 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bitops.h" 1
			

 # 0 "" 2
#NO_APP
	.set	noreorder
	.set	nomacro
	bne	$5,$0,$L8
	move	$4,$16
	.set	macro
	.set	reorder

$L3:
	move	$2,$6
	lw	$31,28($sp)
	lw	$17,24($sp)
	lw	$16,20($sp)
	.set	noreorder
	.set	nomacro
	j	$31
	addiu	$sp,$sp,32
	.set	macro
	.set	reorder

	.align	5
$L5:
	.set	noreorder
	.set	nomacro
	j	$L3
	li	$6,-28			# 0xffffffffffffffe4
	.set	macro
	.set	reorder

	.end	allocate_irqno
	.size	allocate_irqno, .-allocate_irqno
	.section	.text.unlikely.allocate_irqno
$LCOLDE0:
	.section	.text.allocate_irqno
$LHOTE0:
	.section	.init.text,"ax",@progbits
	.align	2
$LCOLDB1:
	.text
	.align	2
$LHOTB1:
	.section	.init.text
	.align	2
	.globl	alloc_legacy_irqno
	.set	nomips16
	.ent	alloc_legacy_irqno
	.type	alloc_legacy_irqno, @function
alloc_legacy_irqno:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	move	$2,$0
	lui	$8,%hi(irq_map)
	addiu	$8,$8,%lo(irq_map)
	li	$7,1			# 0x1
	li	$6,17			# 0x11
$L10:
#APP
 # 266 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bitops.h" 1
			

 # 0 "" 2
#NO_APP
	srl	$3,$2,5
	sll	$3,$3,2
	addu	$3,$8,$3
	sll	$4,$7,$2
#APP
 # 287 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bitops.h" 1
		.set	push					
	.set	noreorder				
	.set	mips3					
1:	ll	$9, 0($3)		# test_and_set_bit	
	or	$5, $9, $4				
	sc	$5, 0($3)					
	beqz	$5, 2f					
	 and	$5, $9, $4				
	.subsection 2					
2:	b	1b					
	 nop						
	.previous					
	.set	pop					

 # 0 "" 2
 # 317 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bitops.h" 1
			

 # 0 "" 2
#NO_APP
	sltu	$3,$0,$5
#APP
 # 30 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bug.h" 1
	tne $0, $3, 512
 # 0 "" 2
#NO_APP
	addiu	$2,$2,1
	bne	$2,$6,$L10
	j	$31
	.end	alloc_legacy_irqno
	.size	alloc_legacy_irqno, .-alloc_legacy_irqno
$LCOLDE1:
	.text
$LHOTE1:
	.section	.init.text
	.section	.text.unlikely.free_irqno,"ax",@progbits
	.align	2
$LCOLDB2:
	.section	.text.free_irqno,"ax",@progbits
$LHOTB2:
	.align	2
	.align	5
	.globl	free_irqno
	.set	nomips16
	.ent	free_irqno
	.type	free_irqno, @function
free_irqno:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
#APP
 # 67 "arch/mips/kernel/irq.c" 1
			

 # 0 "" 2
#NO_APP
	srl	$3,$4,5
	sll	$3,$3,2
	lui	$2,%hi(irq_map)
	addiu	$2,$2,%lo(irq_map)
	addu	$2,$2,$3
	li	$3,1			# 0x1
	sll	$4,$3,$4
	nor	$4,$0,$4
#APP
 # 158 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bitops.h" 1
		.set	mips3					
1:	ll	$3, 0($2)			# clear_bit	
	and	$3, $4					
	sc	$3, 0($2)					
	beqz	$3, 2f					
	.subsection 2					
2:	b	1b					
	.previous					
	.set	mips0					

 # 0 "" 2
 # 69 "arch/mips/kernel/irq.c" 1
			

 # 0 "" 2
#NO_APP
	j	$31
	.end	free_irqno
	.size	free_irqno, .-free_irqno
	.section	.text.unlikely.free_irqno
$LCOLDE2:
	.section	.text.free_irqno
$LHOTE2:
	.section	.rodata.str1.4,"aMS",@progbits,1
	.align	2
$LC3:
	.ascii	"unexpected IRQ # %d\012\000"
	.section	.text.unlikely.ack_bad_irq,"ax",@progbits
	.align	2
$LCOLDB4:
	.section	.text.ack_bad_irq,"ax",@progbits
$LHOTB4:
	.align	2
	.align	5
	.globl	ack_bad_irq
	.set	nomips16
	.ent	ack_bad_irq
	.type	ack_bad_irq, @function
ack_bad_irq:
	.frame	$sp,24,$31		# vars= 0, regs= 1/0, args= 16, gp= 0
	.mask	0x80000000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	addiu	$sp,$sp,-24
	sw	$31,20($sp)
	move	$5,$4
	lui	$2,%hi(_printk)
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC3)
	jalr	$2
	addiu	$4,$4,%lo($LC3)

	lw	$31,20($sp)
	j	$31
	addiu	$sp,$sp,24

	.set	macro
	.set	reorder
	.end	ack_bad_irq
	.size	ack_bad_irq, .-ack_bad_irq
	.section	.text.unlikely.ack_bad_irq
$LCOLDE4:
	.section	.text.ack_bad_irq
$LHOTE4:
	.section	.rodata.str1.4
	.align	2
$LC5:
	.ascii	"           \000"
	.align	2
$LC6:
	.ascii	"CPU%d       \000"
	.align	2
$LC7:
	.ascii	"%3d: \000"
	.align	2
$LC8:
	.ascii	"%10u \000"
	.align	2
$LC9:
	.ascii	" %14s\000"
	.align	2
$LC10:
	.ascii	"  %s\000"
	.align	2
$LC11:
	.ascii	", %s\000"
	.align	2
$LC12:
	.ascii	"ERR: %10u\012\000"
	.section	.text.unlikely.show_interrupts,"ax",@progbits
	.align	2
$LCOLDB13:
	.section	.text.show_interrupts,"ax",@progbits
$LHOTB13:
	.align	2
	.align	5
	.globl	show_interrupts
	.set	nomips16
	.ent	show_interrupts
	.type	show_interrupts, @function
show_interrupts:
	.frame	$sp,40,$31		# vars= 0, regs= 5/0, args= 16, gp= 0
	.mask	0x800f0000,-4
	.fmask	0x00000000,0
	addiu	$sp,$sp,-40
	sw	$31,36($sp)
	sw	$19,32($sp)
	sw	$18,28($sp)
	sw	$17,24($sp)
	sw	$16,20($sp)
	lw	$16,4($5)
	.set	noreorder
	.set	nomacro
	beq	$16,$0,$L25
	move	$17,$4
	.set	macro
	.set	reorder

$L15:
	slt	$2,$16,128
	bne	$2,$0,$L16
$L17:
	li	$2,128			# 0x80
	beq	$16,$2,$L26
	move	$2,$0
$L27:
	lw	$31,36($sp)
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
$L25:
	lui	$5,%hi($LC5)
	.set	noreorder
	.set	nomacro
	jal	seq_printf
	addiu	$5,$5,%lo($LC5)
	.set	macro
	.set	reorder

	move	$4,$17
	lui	$5,%hi($LC6)
	addiu	$5,$5,%lo($LC6)
	.set	noreorder
	.set	nomacro
	jal	seq_printf
	move	$6,$0
	.set	macro
	.set	reorder

	move	$4,$17
	.set	noreorder
	.set	nomacro
	jal	seq_putc
	li	$5,10			# 0xa
	.set	macro
	.set	reorder

$L16:
#APP
 # 102 "arch/mips/kernel/irq.c" 1
	raw_local_irq_save	$19
 # 0 "" 2
#NO_APP
	sll	$2,$16,2
	sll	$3,$16,6
	subu	$2,$3,$2
	lui	$3,%hi(irq_desc)
	addiu	$3,$3,%lo(irq_desc)
	addu	$2,$2,$3
	lw	$18,24($2)
	.set	noreorder
	.set	nomacro
	beq	$18,$0,$L18
	move	$4,$17
	.set	macro
	.set	reorder

	lui	$5,%hi($LC7)
	addiu	$5,$5,%lo($LC7)
	.set	noreorder
	.set	nomacro
	jal	seq_printf
	move	$6,$16
	.set	macro
	.set	reorder

	addiu	$3,$16,18
	sll	$3,$3,2
	lui	$2,%hi(per_cpu__kstat)
	addiu	$2,$2,%lo(per_cpu__kstat)
	addu	$2,$3,$2
	move	$4,$17
	lui	$5,%hi($LC8)
	addiu	$5,$5,%lo($LC8)
	.set	noreorder
	.set	nomacro
	jal	seq_printf
	lw	$6,0($2)
	.set	macro
	.set	reorder

	sll	$2,$16,2
	sll	$16,$16,6
	subu	$16,$16,$2
	lui	$2,%hi(irq_desc)
	addiu	$2,$2,%lo(irq_desc)
	addu	$16,$16,$2
	lw	$2,8($16)
	move	$4,$17
	lui	$5,%hi($LC9)
	addiu	$5,$5,%lo($LC9)
	.set	noreorder
	.set	nomacro
	jal	seq_printf
	lw	$6,0($2)
	.set	macro
	.set	reorder

	move	$4,$17
	lui	$5,%hi($LC10)
	addiu	$5,$5,%lo($LC10)
	.set	noreorder
	.set	nomacro
	jal	seq_printf
	lw	$6,12($18)
	.set	macro
	.set	reorder

	lw	$16,20($18)
	.set	noreorder
	.set	nomacro
	beq	$16,$0,$L19
	lui	$18,%hi($LC11)
	.set	macro
	.set	reorder

	addiu	$18,$18,%lo($LC11)
	move	$4,$17
$L28:
	move	$5,$18
	.set	noreorder
	.set	nomacro
	jal	seq_printf
	lw	$6,12($16)
	.set	macro
	.set	reorder

	lw	$16,20($16)
	.set	noreorder
	.set	nomacro
	bne	$16,$0,$L28
	move	$4,$17
	.set	macro
	.set	reorder

$L19:
	move	$4,$17
	.set	noreorder
	.set	nomacro
	jal	seq_putc
	li	$5,10			# 0xa
	.set	macro
	.set	reorder

$L18:
	andi	$2,$19,0x1
	bne	$2,$0,$L21
#APP
 # 213 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/irqflags.h" 1
	raw_local_irq_restore	$19
 # 0 "" 2
#NO_APP
	.set	noreorder
	.set	nomacro
	j	$L27
	move	$2,$0
	.set	macro
	.set	reorder

	.align	5
$L21:
#APP
 # 213 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/irqflags.h" 1
	raw_local_irq_restore	$19
 # 0 "" 2
#NO_APP
	.set	noreorder
	.set	nomacro
	j	$L27
	move	$2,$0
	.set	macro
	.set	reorder

	.align	5
$L26:
	.set	noreorder
	.set	nomacro
	jal	seq_putc
	li	$5,10			# 0xa
	.set	macro
	.set	reorder

	lui	$2,%hi(irq_err_count)
	lw	$6,%lo(irq_err_count)($2)
	move	$4,$17
	lui	$5,%hi($LC12)
	.set	noreorder
	.set	nomacro
	jal	seq_printf
	addiu	$5,$5,%lo($LC12)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L27
	move	$2,$0
	.set	macro
	.set	reorder

	.end	show_interrupts
	.size	show_interrupts, .-show_interrupts
	.section	.text.unlikely.show_interrupts
$LCOLDE13:
	.section	.text.show_interrupts
$LHOTE13:
	.section	.text.unlikely.spurious_interrupt,"ax",@progbits
	.align	2
$LCOLDB14:
	.section	.text.spurious_interrupt,"ax",@progbits
$LHOTB14:
	.align	2
	.align	5
	.globl	spurious_interrupt
	.set	nomips16
	.ent	spurious_interrupt
	.type	spurious_interrupt, @function
spurious_interrupt:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	lui	$2,%hi(irq_err_count)
#APP
 # 68 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/atomic.h" 1
		.set	mips3					
1:	ll	$3, %lo(irq_err_count)($2)		# atomic_add		
	addu	$3, 1					
	sc	$3, %lo(irq_err_count)($2)					
	beqz	$3, 2f					
	.subsection 2					
2:	b	1b					
	.previous					
	.set	mips0					

 # 0 "" 2
#NO_APP
	j	$31
	.end	spurious_interrupt
	.size	spurious_interrupt, .-spurious_interrupt
	.section	.text.unlikely.spurious_interrupt
$LCOLDE14:
	.section	.text.spurious_interrupt
$LHOTE14:
	.section	.init.text
	.align	2
$LCOLDB15:
	.text
	.align	2
$LHOTB15:
	.section	.init.text
	.align	2
	.globl	init_IRQ
	.set	nomips16
	.ent	init_IRQ
	.type	init_IRQ, @function
init_IRQ:
	.frame	$sp,32,$31		# vars= 0, regs= 3/0, args= 16, gp= 0
	.mask	0x80030000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	addiu	$sp,$sp,-32
	sw	$31,28($sp)
	sw	$17,24($sp)
	sw	$16,20($sp)
	move	$16,$0
	li	$17,128			# 0x80
$L31:
	jal	set_irq_noprobe
	move	$4,$16

	addiu	$16,$16,1
	bne	$16,$17,$L31
	nop

	jal	arch_init_irq
	nop

	lw	$31,28($sp)
	lw	$17,24($sp)
	lw	$16,20($sp)
	j	$31
	addiu	$sp,$sp,32

	.set	macro
	.set	reorder
	.end	init_IRQ
	.size	init_IRQ, .-init_IRQ
$LCOLDE15:
	.text
$LHOTE15:
	.section	.init.text
	.globl	irq_err_count
	.section	.bss,"aw",@nobits
	.align	2
	.type	irq_err_count, @object
	.size	irq_err_count, 4
irq_err_count:
	.space	4
	.local	irq_map
	.comm	irq_map,16,4
	.ident	"GCC: (Buildroot 2011.08) 4.6.1"
