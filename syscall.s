	.file	1 "syscall.c"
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

	.text
	.globl	sys_fork
	.align	2
	.type	sys_fork, @function
	.ent	sys_fork, 0
sys_fork:
	.frame	$29, 0, $31
	sw	$16,88($29)			# save_static_function
	sw	$17,92($29)
	sw	$18,96($29)
	sw	$19,100($29)
	sw	$20,104($29)
	sw	$21,108($29)
	sw	$22,112($29)
	sw	$23,116($29)
	sw	$30,144($29)
	j	_sys_fork
	.end	sys_fork
	.size	sys_fork,. - sys_fork
	.text
	.globl	sys_clone
	.align	2
	.type	sys_clone, @function
	.ent	sys_clone, 0
sys_clone:
	.frame	$29, 0, $31
	sw	$16,88($29)			# save_static_function
	sw	$17,92($29)
	sw	$18,96($29)
	sw	$19,100($29)
	sw	$20,104($29)
	sw	$21,108($29)
	sw	$22,112($29)
	sw	$23,116($29)
	sw	$30,144($29)
	j	_sys_clone
	.end	sys_clone
	.size	sys_clone,. - sys_clone
#NO_APP
	.section	.text.unlikely.sysm_pipe,"ax",@progbits
	.align	2
$LCOLDB0:
	.section	.text.sysm_pipe,"ax",@progbits
$LHOTB0:
	.align	2
	.align	5
	.globl	sysm_pipe
	.set	nomips16
	.ent	sysm_pipe
	.type	sysm_pipe, @function
sysm_pipe:
	.frame	$sp,32,$31		# vars= 8, regs= 1/0, args= 16, gp= 0
	.mask	0x80000000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	addiu	$sp,$sp,-32
	sw	$31,28($sp)
	sw	$4,32($sp)
	sw	$5,36($sp)
	sw	$6,40($sp)
	sw	$7,44($sp)
	addiu	$4,$sp,16
	jal	do_pipe_flags
	move	$5,$0

	bne	$2,$0,$L2
	move	$3,$2

	lw	$2,20($sp)
	sw	$2,68($sp)
	lw	$3,16($sp)
$L2:
	move	$2,$3
	lw	$31,28($sp)
	j	$31
	addiu	$sp,$sp,32

	.set	macro
	.set	reorder
	.end	sysm_pipe
	.size	sysm_pipe, .-sysm_pipe
	.section	.text.unlikely.sysm_pipe
$LCOLDE0:
	.section	.text.sysm_pipe
$LHOTE0:
	.section	.text.unlikely.arch_get_unmapped_area,"ax",@progbits
	.align	2
$LCOLDB1:
	.section	.text.arch_get_unmapped_area,"ax",@progbits
$LHOTB1:
	.align	2
	.align	5
	.globl	arch_get_unmapped_area
	.set	nomips16
	.ent	arch_get_unmapped_area
	.type	arch_get_unmapped_area, @function
arch_get_unmapped_area:
	.frame	$sp,40,$31		# vars= 0, regs= 5/0, args= 16, gp= 0
	.mask	0x800f0000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	addiu	$sp,$sp,-40
	sw	$31,36($sp)
	sw	$19,32($sp)
	sw	$18,28($sp)
	sw	$17,24($sp)
	sw	$16,20($sp)
	move	$16,$5
	move	$17,$6
	move	$18,$7
	li	$2,2147418112			# 0x7fff0000
	ori	$2,$2,0x8001
	sltu	$2,$6,$2
	bne	$2,$0,$L22
	lw	$3,56($sp)

$L16:
	li	$16,-12			# 0xfffffffffffffff4
$L6:
	move	$2,$16
$L25:
	lw	$31,36($sp)
	lw	$19,32($sp)
	lw	$18,28($sp)
	lw	$17,24($sp)
	lw	$16,20($sp)
	j	$31
	addiu	$sp,$sp,40

	.align	5
$L22:
	andi	$2,$3,0x10
	beq	$2,$0,$L7
	andi	$19,$3,0x1

	li	$2,65535			# 0xffff
	sll	$2,$2,15
	subu	$17,$2,$6
	sltu	$17,$17,$5
	beq	$17,$0,$L23
	nop

$L17:
	j	$L6
	li	$16,-22			# 0xffffffffffffffea

	.align	5
$L7:
	li	$2,1			# 0x1
	beq	$5,$0,$L9
	movn	$19,$2,$4

	bne	$19,$0,$L24
	lui	$2,%hi(shm_align_mask)

$L10:
	addiu	$16,$5,4095
	li	$2,-4096			# 0xfffffffffffff000
	and	$16,$16,$2
$L11:
	lw	$2,0($28)
	lw	$4,172($2)
	jal	find_vma
	move	$5,$16

	li	$3,65535			# 0xffff
	sll	$3,$3,15
	subu	$3,$3,$17
	sltu	$3,$3,$16
	bne	$3,$0,$L9
	nop

	beq	$2,$0,$L6
	nop

	addu	$3,$16,$17
	lw	$2,4($2)
	sltu	$2,$2,$3
	beq	$2,$0,$L25
	move	$2,$16

	.align	5
$L9:
	beq	$19,$0,$L20
	li	$16,715784192			# 0x2aaa0000

	lui	$2,%hi(shm_align_mask)
	lw	$2,%lo(shm_align_mask)($2)
	sll	$16,$18,12
	and	$16,$16,$2
	nor	$3,$0,$2
	li	$4,715784192			# 0x2aaa0000
	ori	$4,$4,0x8000
	addu	$2,$2,$4
	and	$2,$3,$2
	addu	$16,$16,$2
$L12:
	lw	$2,0($28)
	lw	$4,172($2)
	jal	find_vma
	move	$5,$16

	li	$5,65535			# 0xffff
	sll	$5,$5,15
	subu	$5,$5,$17
	sltu	$3,$5,$16
	bne	$3,$0,$L21
	nop

	beq	$2,$0,$L6
	nop

	addu	$3,$16,$17
	lw	$4,4($2)
	sltu	$3,$4,$3
	beq	$3,$0,$L6
	sll	$18,$18,12

	lui	$3,%hi(shm_align_mask)
	lw	$6,%lo(shm_align_mask)($3)
	nor	$7,$0,$6
	j	$L13
	and	$18,$18,$6

	.align	5
$L15:
	beq	$2,$0,$L6
	nop

	addu	$4,$16,$17
	lw	$3,4($2)
	sltu	$3,$3,$4
	beq	$3,$0,$L6
	nop

$L13:
	beq	$19,$0,$L14
	lw	$16,8($2)

	addu	$16,$6,$16
	and	$16,$7,$16
	addu	$16,$18,$16
$L14:
	sltu	$3,$5,$16
	beq	$3,$0,$L15
	lw	$2,12($2)

	j	$L6
	li	$16,-12			# 0xfffffffffffffff4

	.align	5
$L20:
	j	$L12
	ori	$16,$16,0x8000

	.align	5
$L23:
	andi	$3,$3,0x1
	beq	$3,$0,$L6
	lui	$2,%hi(shm_align_mask)

	lw	$3,%lo(shm_align_mask)($2)
	and	$3,$5,$3
	li	$2,-22			# 0xffffffffffffffea
	j	$L6
	movn	$16,$2,$3

	.align	5
$L24:
	lw	$2,%lo(shm_align_mask)($2)
	addu	$16,$5,$2
	nor	$3,$0,$2
	and	$3,$16,$3
	sll	$16,$7,12
	and	$16,$16,$2
	j	$L11
	addu	$16,$16,$3

$L21:
	j	$L6
	li	$16,-12			# 0xfffffffffffffff4

	.set	macro
	.set	reorder
	.end	arch_get_unmapped_area
	.size	arch_get_unmapped_area, .-arch_get_unmapped_area
	.section	.text.unlikely.arch_get_unmapped_area
$LCOLDE1:
	.section	.text.arch_get_unmapped_area
$LHOTE1:
	.section	.text.unlikely.old_mmap,"ax",@progbits
	.align	2
$LCOLDB2:
	.section	.text.old_mmap,"ax",@progbits
$LHOTB2:
	.align	2
	.align	5
	.globl	old_mmap
	.set	nomips16
	.ent	old_mmap
	.type	old_mmap, @function
old_mmap:
	.frame	$sp,56,$31		# vars= 0, regs= 8/0, args= 24, gp= 0
	.mask	0x807f0000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	addiu	$sp,$sp,-56
	sw	$31,52($sp)
	sw	$22,48($sp)
	sw	$21,44($sp)
	sw	$20,40($sp)
	sw	$19,36($sp)
	sw	$18,32($sp)
	sw	$17,28($sp)
	sw	$16,24($sp)
	move	$17,$4
	move	$18,$5
	move	$19,$6
	lw	$22,76($sp)
	andi	$2,$22,0xfff
	beq	$2,$0,$L33
	li	$16,-22			# 0xffffffffffffffea

$L27:
	move	$2,$16
$L34:
	lw	$31,52($sp)
	lw	$22,48($sp)
	lw	$21,44($sp)
	lw	$20,40($sp)
	lw	$19,36($sp)
	lw	$18,32($sp)
	lw	$17,28($sp)
	lw	$16,24($sp)
	j	$31
	addiu	$sp,$sp,56

	.align	5
$L33:
	li	$21,-24577			# 0xffffffffffff9fff
	and	$21,$7,$21
	andi	$7,$7,0x800
	bne	$7,$0,$L28
	sra	$22,$22,12

	jal	fget
	lw	$4,72($sp)

	move	$20,$2
	beq	$2,$0,$L27
	li	$16,-9			# 0xfffffffffffffff7

$L32:
	lw	$2,0($28)
	lw	$4,172($2)
	jal	down_write
	addiu	$4,$4,52

	sw	$21,16($sp)
	sw	$22,20($sp)
	move	$4,$20
	move	$5,$17
	move	$6,$18
	jal	do_mmap_pgoff
	move	$7,$19

	move	$16,$2
	lw	$2,0($28)
	lw	$4,172($2)
	jal	up_write
	addiu	$4,$4,52

	jal	fput
	move	$4,$20

	j	$L34
	move	$2,$16

	.align	5
$L28:
	lw	$2,0($28)
	lw	$4,172($2)
	jal	down_write
	addiu	$4,$4,52

	sw	$21,16($sp)
	sw	$22,20($sp)
	move	$4,$0
	move	$5,$17
	move	$6,$18
	jal	do_mmap_pgoff
	move	$7,$19

	move	$16,$2
	lw	$2,0($28)
	lw	$4,172($2)
	jal	up_write
	addiu	$4,$4,52

	j	$L34
	move	$2,$16

	.set	macro
	.set	reorder
	.end	old_mmap
	.size	old_mmap, .-old_mmap
	.section	.text.unlikely.old_mmap
$LCOLDE2:
	.section	.text.old_mmap
$LHOTE2:
	.section	.text.unlikely.sys_mmap2,"ax",@progbits
	.align	2
$LCOLDB3:
	.section	.text.sys_mmap2,"ax",@progbits
$LHOTB3:
	.align	2
	.align	5
	.globl	sys_mmap2
	.set	nomips16
	.ent	sys_mmap2
	.type	sys_mmap2, @function
sys_mmap2:
	.frame	$sp,56,$31		# vars= 0, regs= 8/0, args= 24, gp= 0
	.mask	0x807f0000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	addiu	$sp,$sp,-56
	sw	$31,52($sp)
	sw	$22,48($sp)
	sw	$21,44($sp)
	sw	$20,40($sp)
	sw	$19,36($sp)
	sw	$18,32($sp)
	sw	$17,28($sp)
	sw	$16,24($sp)
	move	$17,$4
	move	$18,$5
	move	$19,$6
	li	$21,-24577			# 0xffffffffffff9fff
	and	$21,$7,$21
	andi	$7,$7,0x800
	bne	$7,$0,$L36
	lw	$22,76($sp)

	jal	fget
	lw	$4,72($sp)

	move	$20,$2
	beq	$2,$0,$L37
	li	$16,-9			# 0xfffffffffffffff7

$L40:
	lw	$2,0($28)
	lw	$4,172($2)
	jal	down_write
	addiu	$4,$4,52

	sw	$21,16($sp)
	sw	$22,20($sp)
	move	$4,$20
	move	$5,$17
	move	$6,$18
	jal	do_mmap_pgoff
	move	$7,$19

	move	$16,$2
	lw	$2,0($28)
	lw	$4,172($2)
	jal	up_write
	addiu	$4,$4,52

	jal	fput
	move	$4,$20

$L37:
	move	$2,$16
$L41:
	lw	$31,52($sp)
	lw	$22,48($sp)
	lw	$21,44($sp)
	lw	$20,40($sp)
	lw	$19,36($sp)
	lw	$18,32($sp)
	lw	$17,28($sp)
	lw	$16,24($sp)
	j	$31
	addiu	$sp,$sp,56

	.align	5
$L36:
	lw	$2,0($28)
	lw	$4,172($2)
	jal	down_write
	addiu	$4,$4,52

	sw	$21,16($sp)
	sw	$22,20($sp)
	move	$4,$0
	move	$5,$17
	move	$6,$18
	jal	do_mmap_pgoff
	move	$7,$19

	move	$16,$2
	lw	$2,0($28)
	lw	$4,172($2)
	jal	up_write
	addiu	$4,$4,52

	j	$L41
	move	$2,$16

	.set	macro
	.set	reorder
	.end	sys_mmap2
	.size	sys_mmap2, .-sys_mmap2
	.section	.text.unlikely.sys_mmap2
$LCOLDE3:
	.section	.text.sys_mmap2
$LHOTE3:
	.section	.text.unlikely._sys_fork,"ax",@progbits
	.align	2
$LCOLDB4:
	.section	.text._sys_fork,"ax",@progbits
$LHOTB4:
	.align	2
	.align	5
	.set	nomips16
	.ent	_sys_fork
	.type	_sys_fork, @function
_sys_fork:
	.frame	$sp,32,$31		# vars= 0, regs= 1/0, args= 24, gp= 0
	.mask	0x80000000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	addiu	$sp,$sp,-32
	sw	$31,28($sp)
	sw	$4,32($sp)
	sw	$5,36($sp)
	sw	$6,40($sp)
	sw	$7,44($sp)
	sw	$0,16($sp)
	sw	$0,20($sp)
	li	$4,18			# 0x12
	lw	$5,172($sp)
	addiu	$6,$sp,32
	jal	do_fork
	move	$7,$0

	lw	$31,28($sp)
	j	$31
	addiu	$sp,$sp,32

	.set	macro
	.set	reorder
	.end	_sys_fork
	.size	_sys_fork, .-_sys_fork
	.section	.text.unlikely._sys_fork
$LCOLDE4:
	.section	.text._sys_fork
$LHOTE4:
	.section	.text.unlikely._sys_clone,"ax",@progbits
	.align	2
$LCOLDB5:
	.section	.text._sys_clone,"ax",@progbits
$LHOTB5:
	.align	2
	.align	5
	.set	nomips16
	.ent	_sys_clone
	.type	_sys_clone, @function
_sys_clone:
	.frame	$sp,32,$31		# vars= 0, regs= 1/0, args= 24, gp= 0
	.mask	0x80000000,-4
	.fmask	0x00000000,0
	addiu	$sp,$sp,-32
	sw	$31,28($sp)
	sw	$4,32($sp)
	sw	$5,36($sp)
	sw	$6,40($sp)
	sw	$7,44($sp)
	lw	$4,72($sp)
	lw	$5,76($sp)
	lw	$2,172($sp)
	movz	$5,$2,$5
	li	$2,18874368			# 0x1200000
	and	$2,$4,$2
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L48
	lw	$7,80($sp)
	.set	macro
	.set	reorder

	li	$2,4000			# 0xfa0
	lw	$6,64($sp)
	.set	noreorder
	.set	nomacro
	beq	$6,$2,$L53
	lw	$3,172($sp)
	.set	macro
	.set	reorder

$L46:
	addiu	$2,$3,16
	addiu	$6,$3,20
	or	$6,$6,$2
	lw	$2,24($28)
	and	$6,$6,$2
	.set	noreorder
	.set	nomacro
	bne	$6,$0,$L47
	li	$2,-14			# 0xfffffffffffffff2
	.set	macro
	.set	reorder

#APP
 # 210 "arch/mips/kernel/syscall.c" 1
	1:	lw	$3, 16($3)				
2:							
	.section .fixup,"ax"				
3:	li	$6, -14					
	j	2b					
	.previous					
	.section __ex_table,"a"			
	.word	1b, 3b				
	.previous					

 # 0 "" 2
#NO_APP
	.set	noreorder
	.set	nomacro
	bne	$6,$0,$L54
	lw	$31,28($sp)
	.set	macro
	.set	reorder

$L45:
	sw	$7,16($sp)
	sw	$3,20($sp)
	addiu	$6,$sp,32
	.set	noreorder
	.set	nomacro
	jal	do_fork
	move	$7,$0
	.set	macro
	.set	reorder

$L47:
	lw	$31,28($sp)
$L54:
	.set	noreorder
	.set	nomacro
	j	$31
	addiu	$sp,$sp,32
	.set	macro
	.set	reorder

	.align	5
$L48:
	.set	noreorder
	.set	nomacro
	j	$L45
	move	$3,$0
	.set	macro
	.set	reorder

	.align	5
$L53:
	addiu	$2,$3,20
	addiu	$6,$3,24
	or	$6,$6,$2
	lw	$2,24($28)
	and	$6,$6,$2
	.set	noreorder
	.set	nomacro
	bne	$6,$0,$L47
	li	$2,-14			# 0xfffffffffffffff2
	.set	macro
	.set	reorder

#APP
 # 207 "arch/mips/kernel/syscall.c" 1
	1:	lw	$3, 20($3)				
2:							
	.section .fixup,"ax"				
3:	li	$6, -14					
	j	2b					
	.previous					
	.section __ex_table,"a"			
	.word	1b, 3b				
	.previous					

 # 0 "" 2
#NO_APP
	.set	noreorder
	.set	nomacro
	beq	$6,$0,$L45
	lw	$31,28($sp)
	.set	macro
	.set	reorder

	j	$L54
	.end	_sys_clone
	.size	_sys_clone, .-_sys_clone
	.section	.text.unlikely._sys_clone
$LCOLDE5:
	.section	.text._sys_clone
$LHOTE5:
	.section	.text.unlikely.sys_execve,"ax",@progbits
	.align	2
$LCOLDB6:
	.section	.text.sys_execve,"ax",@progbits
$LHOTB6:
	.align	2
	.align	5
	.globl	sys_execve
	.set	nomips16
	.ent	sys_execve
	.type	sys_execve, @function
sys_execve:
	.frame	$sp,32,$31		# vars= 0, regs= 3/0, args= 16, gp= 0
	.mask	0x80030000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	addiu	$sp,$sp,-32
	sw	$31,28($sp)
	sw	$17,24($sp)
	sw	$16,20($sp)
	sw	$4,32($sp)
	sw	$5,36($sp)
	sw	$6,40($sp)
	sw	$7,44($sp)
	jal	getname
	lw	$4,72($sp)

	move	$16,$2
	sltu	$2,$2,-4095
	beq	$2,$0,$L57
	move	$17,$16

	move	$4,$16
	lw	$5,76($sp)
	lw	$6,80($sp)
	jal	do_execve
	addiu	$7,$sp,32

	move	$17,$2
	lui	$2,%hi(names_cachep)
	lw	$4,%lo(names_cachep)($2)
	jal	kmem_cache_free
	move	$5,$16

$L57:
	move	$2,$17
	lw	$31,28($sp)
	lw	$17,24($sp)
	lw	$16,20($sp)
	j	$31
	addiu	$sp,$sp,32

	.set	macro
	.set	reorder
	.end	sys_execve
	.size	sys_execve, .-sys_execve
	.section	.text.unlikely.sys_execve
$LCOLDE6:
	.section	.text.sys_execve
$LHOTE6:
	.section	.text.unlikely.sys_uname,"ax",@progbits
	.align	2
$LCOLDB7:
	.section	.text.sys_uname,"ax",@progbits
$LHOTB7:
	.align	2
	.align	5
	.globl	sys_uname
	.set	nomips16
	.ent	sys_uname
	.type	sys_uname, @function
sys_uname:
	.frame	$sp,8,$31		# vars= 0, regs= 1/0, args= 0, gp= 0
	.mask	0x80000000,-4
	.fmask	0x00000000,0
	addiu	$sp,$sp,-8
	sw	$31,4($sp)
	.set	noreorder
	.set	nomacro
	beq	$4,$0,$L59
	li	$2,-14			# 0xfffffffffffffff2
	.set	macro
	.set	reorder

	lw	$3,0($28)
	lw	$3,928($3)
	lw	$5,4($3)
	addiu	$3,$4,325
	or	$3,$3,$4
	lw	$2,24($28)
	and	$3,$3,$2
	.set	noreorder
	.set	nomacro
	bne	$3,$0,$L59
	li	$2,-14			# 0xfffffffffffffff2
	.set	macro
	.set	reorder

	addiu	$5,$5,4
	li	$6,325			# 0x145
#APP
 # 245 "arch/mips/kernel/syscall.c" 1
	jal	__copy_user
	
 # 0 "" 2
#NO_APP
	movz	$2,$0,$6
$L59:
	lw	$31,4($sp)
	.set	noreorder
	.set	nomacro
	j	$31
	addiu	$sp,$sp,8
	.set	macro
	.set	reorder

	.end	sys_uname
	.size	sys_uname, .-sys_uname
	.section	.text.unlikely.sys_uname
$LCOLDE7:
	.section	.text.sys_uname
$LHOTE7:
	.section	.text.unlikely.sys_olduname,"ax",@progbits
	.align	2
$LCOLDB8:
	.section	.text.sys_olduname,"ax",@progbits
$LHOTB8:
	.align	2
	.align	5
	.globl	sys_olduname
	.set	nomips16
	.ent	sys_olduname
	.type	sys_olduname, @function
sys_olduname:
	.frame	$sp,8,$31		# vars= 0, regs= 1/0, args= 0, gp= 0
	.mask	0x80000000,-4
	.fmask	0x00000000,0
	addiu	$sp,$sp,-8
	sw	$31,4($sp)
	move	$3,$4
	.set	noreorder
	.set	nomacro
	beq	$4,$0,$L64
	li	$2,-14			# 0xfffffffffffffff2
	.set	macro
	.set	reorder

	addiu	$5,$3,45
	or	$5,$5,$3
	lw	$2,24($28)
	and	$5,$5,$2
	.set	noreorder
	.set	nomacro
	bne	$5,$0,$L64
	li	$2,-14			# 0xfffffffffffffff2
	.set	macro
	.set	reorder

	lw	$2,0($28)
	lw	$2,928($2)
	lw	$5,4($2)
	move	$4,$3
	addiu	$5,$5,4
	li	$6,8			# 0x8
#APP
 # 262 "arch/mips/kernel/syscall.c" 1
	jal	__copy_user
	
 # 0 "" 2
#NO_APP
	move	$2,$0
	move	$4,$2
#APP
 # 264 "arch/mips/kernel/syscall.c" 1
	1:	sb	$0, 8($3)		# __put_user_asm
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
	lw	$4,0($28)
	lw	$4,928($4)
	lw	$5,4($4)
	addiu	$4,$3,9
	addiu	$5,$5,69
	li	$6,8			# 0x8
#APP
 # 265 "arch/mips/kernel/syscall.c" 1
	jal	__copy_user
	
 # 0 "" 2
#NO_APP
	move	$4,$2
#APP
 # 267 "arch/mips/kernel/syscall.c" 1
	1:	sb	$0, 17($3)		# __put_user_asm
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
	lw	$4,0($28)
	lw	$4,928($4)
	lw	$5,4($4)
	addiu	$4,$3,18
	addiu	$5,$5,134
	li	$6,8			# 0x8
#APP
 # 268 "arch/mips/kernel/syscall.c" 1
	jal	__copy_user
	
 # 0 "" 2
#NO_APP
	move	$4,$2
#APP
 # 270 "arch/mips/kernel/syscall.c" 1
	1:	sb	$0, 26($3)		# __put_user_asm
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
	lw	$4,0($28)
	lw	$4,928($4)
	lw	$5,4($4)
	addiu	$4,$3,27
	addiu	$5,$5,199
	li	$6,8			# 0x8
#APP
 # 271 "arch/mips/kernel/syscall.c" 1
	jal	__copy_user
	
 # 0 "" 2
#NO_APP
	move	$4,$2
#APP
 # 273 "arch/mips/kernel/syscall.c" 1
	1:	sb	$0, 35($3)		# __put_user_asm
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
	lw	$4,0($28)
	lw	$4,928($4)
	lw	$5,4($4)
	addiu	$4,$3,36
	addiu	$5,$5,264
	li	$6,8			# 0x8
#APP
 # 274 "arch/mips/kernel/syscall.c" 1
	jal	__copy_user
	
 # 0 "" 2
 # 276 "arch/mips/kernel/syscall.c" 1
	1:	sb	$0, 44($3)		# __put_user_asm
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
	li	$3,-14			# 0xfffffffffffffff2
	movz	$3,$0,$2
	move	$2,$3
$L64:
	lw	$31,4($sp)
	.set	noreorder
	.set	nomacro
	j	$31
	addiu	$sp,$sp,8
	.set	macro
	.set	reorder

	.end	sys_olduname
	.size	sys_olduname, .-sys_olduname
	.section	.text.unlikely.sys_olduname
$LCOLDE8:
	.section	.text.sys_olduname
$LHOTE8:
	.section	.text.unlikely.sys_set_thread_area,"ax",@progbits
	.align	2
$LCOLDB9:
	.section	.text.sys_set_thread_area,"ax",@progbits
$LHOTB9:
	.align	2
	.align	5
	.globl	sys_set_thread_area
	.set	nomips16
	.ent	sys_set_thread_area
	.type	sys_set_thread_area, @function
sys_set_thread_area:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	lw	$2,0($28)
	lw	$2,4($2)
	sw	$4,12($2)
	lui	$2,%hi(cpu_data+8)
	lw	$2,%lo(cpu_data+8)($2)
	ext	$2,$2,21,1
	beq	$2,$0,$L69
#APP
 # 288 "arch/mips/kernel/syscall.c" 1
	.set	mips32
	mtc0	$4, $4, 2
	.set	mips0
 # 0 "" 2
#NO_APP
$L69:
	.set	noreorder
	.set	nomacro
	j	$31
	move	$2,$0
	.set	macro
	.set	reorder

	.end	sys_set_thread_area
	.size	sys_set_thread_area, .-sys_set_thread_area
	.section	.text.unlikely.sys_set_thread_area
$LCOLDE9:
	.section	.text.sys_set_thread_area
$LHOTE9:
	.section	.rodata.str1.4,"aMS",@progbits,1
	.align	2
$LC10:
	.ascii	"<2>How did I get here?\012\000"
	.section	.text.unlikely._sys_sysmips,"ax",@progbits
	.align	2
$LCOLDB11:
	.section	.text._sys_sysmips,"ax",@progbits
$LHOTB11:
	.align	2
	.align	5
	.globl	_sys_sysmips
	.set	nomips16
	.ent	_sys_sysmips
	.type	_sys_sysmips, @function
_sys_sysmips:
	.frame	$sp,24,$31		# vars= 0, regs= 1/0, args= 16, gp= 0
	.mask	0x80000000,-4
	.fmask	0x00000000,0
	addiu	$sp,$sp,-24
	li	$2,7			# 0x7
	.set	noreorder
	.set	nomacro
	beq	$4,$2,$L73
	sw	$31,20($sp)
	.set	macro
	.set	reorder

	li	$2,2001			# 0x7d1
	.set	noreorder
	.set	nomacro
	beq	$4,$2,$L74
	lui	$2,%hi(_printk)
	.set	macro
	.set	reorder

	li	$2,3			# 0x3
	.set	noreorder
	.set	nomacro
	beq	$4,$2,$L81
	lui	$2,%hi(__flush_cache_all)
	.set	macro
	.set	reorder

$L80:
	li	$2,-22			# 0xffffffffffffffea
$L71:
	lw	$31,20($sp)
	.set	noreorder
	.set	nomacro
	j	$31
	addiu	$sp,$sp,24
	.set	macro
	.set	reorder

	.align	5
$L81:
	lw	$2,%lo(__flush_cache_all)($2)
	jalr	$2
	.set	noreorder
	.set	nomacro
	j	$L71
	move	$2,$0
	.set	macro
	.set	reorder

	.align	5
$L74:
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC10)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$4,$4,%lo($LC10)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L71
	li	$2,-22			# 0xffffffffffffffea
	.set	macro
	.set	reorder

	.align	5
$L73:
	li	$3,-4			# 0xfffffffffffffffc
	and	$3,$5,$3
	.set	noreorder
	.set	nomacro
	bne	$3,$0,$L71
	li	$2,-22			# 0xffffffffffffffea
	.set	macro
	.set	reorder

	andi	$2,$5,0x1
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L82
	li	$2,-1			# 0xffffffffffffffff
	.set	macro
	.set	reorder

$L75:
#APP
 # 146 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bitops.h" 1
	1:	ll	$2, 8($28)			# clear_bit	
	ins    $2, $0, 20, 1				
	sc	$2, 8($28)					
	beqz	$2, 2f					
	.subsection 2					
2:	b	1b					
	.previous					

 # 0 "" 2
#NO_APP
	andi	$5,$5,0x2
$L83:
	beq	$5,$0,$L77
	li	$2,-1			# 0xffffffffffffffff
#APP
 # 81 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bitops.h" 1
	1:	ll	$3, 8($28)			# set_bit	
	ins    $3, $2, 21, 1				
	sc	$3, 8($28)					
	beqz	$3, 2f					
	.subsection 2					
2:	b	1b					
	.previous					

 # 0 "" 2
#NO_APP
	.set	noreorder
	.set	nomacro
	j	$L71
	move	$2,$0
	.set	macro
	.set	reorder

	.align	5
$L82:
#APP
 # 81 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bitops.h" 1
	1:	ll	$3, 8($28)			# set_bit	
	ins    $3, $2, 20, 1				
	sc	$3, 8($28)					
	beqz	$3, 2f					
	.subsection 2					
2:	b	1b					
	.previous					

 # 0 "" 2
#NO_APP
	.set	noreorder
	.set	nomacro
	j	$L83
	andi	$5,$5,0x2
	.set	macro
	.set	reorder

	.align	5
$L77:
#APP
 # 146 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bitops.h" 1
	1:	ll	$2, 8($28)			# clear_bit	
	ins    $2, $0, 20, 1				
	sc	$2, 8($28)					
	beqz	$2, 2f					
	.subsection 2					
2:	b	1b					
	.previous					

 # 0 "" 2
#NO_APP
	.set	noreorder
	.set	nomacro
	j	$L71
	move	$2,$0
	.set	macro
	.set	reorder

	.end	_sys_sysmips
	.size	_sys_sysmips, .-_sys_sysmips
	.section	.text.unlikely._sys_sysmips
$LCOLDE11:
	.section	.text._sys_sysmips
$LHOTE11:
	.section	.text.unlikely.sys_ipc,"ax",@progbits
	.align	2
$LCOLDB12:
	.section	.text.sys_ipc,"ax",@progbits
$LHOTB12:
	.align	2
	.align	5
	.globl	sys_ipc
	.set	nomips16
	.ent	sys_ipc
	.type	sys_ipc, @function
sys_ipc:
	.frame	$sp,48,$31		# vars= 16, regs= 2/0, args= 24, gp= 0
	.mask	0x80010000,-4
	.fmask	0x00000000,0
	addiu	$sp,$sp,-48
	sw	$31,44($sp)
	sw	$16,40($sp)
	move	$13,$5
	move	$3,$6
	move	$16,$7
	lw	$6,64($sp)
	srl	$5,$4,16
	andi	$4,$4,0xffff
	sltu	$2,$4,25
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L113
	lw	$7,68($sp)
	.set	macro
	.set	reorder

$L103:
	li	$2,-89			# 0xffffffffffffffa7
	.align	5
$L85:
	lw	$31,44($sp)
$L114:
	lw	$16,40($sp)
	.set	noreorder
	.set	nomacro
	j	$31
	addiu	$sp,$sp,48
	.set	macro
	.set	reorder

	.align	5
$L113:
	sll	$4,$4,2
	lui	$2,%hi($L98)
	addiu	$2,$2,%lo($L98)
	addu	$4,$2,$4
	lw	$2,0($4)
	j	$2
	.rdata
	.align	2
	.align	2
$L98:
	.word	$L103
	.word	$L86
	.word	$L87
	.word	$L88
	.word	$L89
	.word	$L103
	.word	$L103
	.word	$L103
	.word	$L103
	.word	$L103
	.word	$L103
	.word	$L90
	.word	$L91
	.word	$L92
	.word	$L93
	.word	$L103
	.word	$L103
	.word	$L103
	.word	$L103
	.word	$L103
	.word	$L103
	.word	$L94
	.word	$L95
	.word	$L96
	.word	$L97
	.section	.text.sys_ipc
	.align	5
$L86:
	move	$4,$13
	move	$5,$6
	move	$6,$3
	.set	noreorder
	.set	nomacro
	jal	sys_semtimedop
	move	$7,$0
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L114
	lw	$31,44($sp)
	.set	macro
	.set	reorder

	.align	5
$L87:
	move	$4,$13
	move	$5,$3
	.set	noreorder
	.set	nomacro
	jal	sys_semget
	move	$6,$16
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L114
	lw	$31,44($sp)
	.set	macro
	.set	reorder

	.align	5
$L88:
	.set	noreorder
	.set	nomacro
	beq	$6,$0,$L85
	li	$2,-22			# 0xffffffffffffffea
	.set	macro
	.set	reorder

	addiu	$4,$6,4
	or	$4,$4,$6
	lw	$2,24($28)
	and	$4,$4,$2
	.set	noreorder
	.set	nomacro
	bne	$4,$0,$L85
	li	$2,-14			# 0xfffffffffffffff2
	.set	macro
	.set	reorder

#APP
 # 350 "arch/mips/kernel/syscall.c" 1
	1:	lw	$7, 0($6)				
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
	bne	$4,$0,$L85
	move	$4,$13
	move	$5,$3
	.set	noreorder
	.set	nomacro
	jal	sys_semctl
	move	$6,$16
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L114
	lw	$31,44($sp)
	.set	macro
	.set	reorder

	.align	5
$L89:
	move	$4,$13
	move	$5,$6
	.set	noreorder
	.set	nomacro
	jal	sys_semtimedop
	move	$6,$3
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L114
	lw	$31,44($sp)
	.set	macro
	.set	reorder

	.align	5
$L90:
	move	$4,$13
	move	$5,$6
	move	$6,$3
	.set	noreorder
	.set	nomacro
	jal	sys_msgsnd
	move	$7,$16
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L114
	lw	$31,44($sp)
	.set	macro
	.set	reorder

	.align	5
$L91:
	.set	noreorder
	.set	nomacro
	bne	$5,$0,$L112
	move	$4,$13
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	beq	$6,$0,$L85
	li	$2,-22			# 0xffffffffffffffea
	.set	macro
	.set	reorder

	addiu	$4,$6,8
	or	$4,$4,$6
	lw	$2,24($28)
	and	$4,$4,$2
	.set	noreorder
	.set	nomacro
	bne	$4,$0,$L85
	li	$2,-14			# 0xfffffffffffffff2
	.set	macro
	.set	reorder

	addiu	$4,$sp,28
	move	$5,$6
	li	$6,8			# 0x8
#APP
 # 365 "arch/mips/kernel/syscall.c" 1
	.set	noreorder
	jal	__copy_user
	.set	noat
	addu	$1, $5, $6
	.set	at
	.set	reorder
 # 0 "" 2
#NO_APP
	bne	$6,$0,$L85
	sw	$16,16($sp)
	move	$4,$13
	lw	$5,28($sp)
	move	$6,$3
	.set	noreorder
	.set	nomacro
	jal	sys_msgrcv
	lw	$7,32($sp)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L114
	lw	$31,44($sp)
	.set	macro
	.set	reorder

	.align	5
$L92:
	move	$4,$13
	.set	noreorder
	.set	nomacro
	jal	sys_msgget
	move	$5,$3
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L114
	lw	$31,44($sp)
	.set	macro
	.set	reorder

	.align	5
$L93:
	move	$4,$13
	.set	noreorder
	.set	nomacro
	jal	sys_msgctl
	move	$5,$3
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L114
	lw	$31,44($sp)
	.set	macro
	.set	reorder

	.align	5
$L94:
	li	$2,1			# 0x1
	.set	noreorder
	.set	nomacro
	beq	$5,$2,$L102
	move	$4,$13
	.set	macro
	.set	reorder

	move	$5,$6
	move	$6,$3
	.set	noreorder
	.set	nomacro
	jal	do_shmat
	addiu	$7,$sp,24
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L114
	lw	$31,44($sp)
	.set	macro
	.set	reorder

	lw	$3,24($sp)
	addiu	$4,$16,4
	or	$4,$4,$16
	lw	$2,24($28)
	and	$4,$4,$2
	.set	noreorder
	.set	nomacro
	bne	$4,$0,$L85
	li	$2,-14			# 0xfffffffffffffff2
	.set	macro
	.set	reorder

	move	$2,$0
#APP
 # 391 "arch/mips/kernel/syscall.c" 1
	1:	sw	$3, 0($16)		# __put_user_asm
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
	j	$L114
	lw	$31,44($sp)
	.set	macro
	.set	reorder

	.align	5
$L95:
	.set	noreorder
	.set	nomacro
	jal	sys_shmdt
	move	$4,$6
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L114
	lw	$31,44($sp)
	.set	macro
	.set	reorder

	.align	5
$L96:
	move	$4,$13
	move	$5,$3
	.set	noreorder
	.set	nomacro
	jal	sys_shmget
	move	$6,$16
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L114
	lw	$31,44($sp)
	.set	macro
	.set	reorder

	.align	5
$L97:
	move	$4,$13
	.set	noreorder
	.set	nomacro
	jal	sys_shmctl
	move	$5,$3
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L114
	lw	$31,44($sp)
	.set	macro
	.set	reorder

	.align	5
$L102:
	lw	$4,24($28)
	.set	noreorder
	.set	nomacro
	bne	$4,$0,$L85
	li	$2,-22			# 0xffffffffffffffea
	.set	macro
	.set	reorder

	move	$4,$13
	move	$5,$6
	move	$6,$3
	.set	noreorder
	.set	nomacro
	jal	do_shmat
	move	$7,$16
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L114
	lw	$31,44($sp)
	.set	macro
	.set	reorder

	.align	5
$L112:
	sw	$16,16($sp)
	move	$5,$6
	.set	noreorder
	.set	nomacro
	jal	sys_msgrcv
	move	$6,$3
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L114
	lw	$31,44($sp)
	.set	macro
	.set	reorder

	.end	sys_ipc
	.size	sys_ipc, .-sys_ipc
	.section	.text.unlikely.sys_ipc
$LCOLDE12:
	.section	.text.sys_ipc
$LHOTE12:
	.section	.text.unlikely.sys_cachectl,"ax",@progbits
	.align	2
$LCOLDB13:
	.section	.text.sys_cachectl,"ax",@progbits
$LHOTB13:
	.align	2
	.align	5
	.globl	sys_cachectl
	.set	nomips16
	.ent	sys_cachectl
	.type	sys_cachectl, @function
sys_cachectl:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	j	$31
	li	$2,-89			# 0xffffffffffffffa7

	.set	macro
	.set	reorder
	.end	sys_cachectl
	.size	sys_cachectl, .-sys_cachectl
	.section	.text.unlikely.sys_cachectl
$LCOLDE13:
	.section	.text.sys_cachectl
$LHOTE13:
	.section	.text.unlikely.bad_stack,"ax",@progbits
	.align	2
$LCOLDB14:
	.section	.text.bad_stack,"ax",@progbits
$LHOTB14:
	.align	2
	.align	5
	.globl	bad_stack
	.set	nomips16
	.ent	bad_stack
	.type	bad_stack, @function
bad_stack:
	.frame	$sp,24,$31		# vars= 0, regs= 1/0, args= 16, gp= 0
	.mask	0x80000000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	addiu	$sp,$sp,-24
	sw	$31,20($sp)
	jal	do_exit
	li	$4,11			# 0xb

	.set	macro
	.set	reorder
	.end	bad_stack
	.size	bad_stack, .-bad_stack
	.section	.text.unlikely.bad_stack
$LCOLDE14:
	.section	.text.bad_stack
$LHOTE14:
	.section	.text.unlikely.kernel_execve,"ax",@progbits
	.align	2
$LCOLDB15:
	.section	.text.kernel_execve,"ax",@progbits
$LHOTB15:
	.align	2
	.align	5
	.globl	kernel_execve
	.set	nomips16
	.ent	kernel_execve
	.type	kernel_execve, @function
kernel_execve:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
#APP
 # 440 "arch/mips/kernel/syscall.c" 1
						
	.set	noreorder				
	li	$2, 4011		# __NR_execve		
	syscall						
	move	$3, $2					
	.set	reorder					

 # 0 "" 2
#NO_APP
	subu	$2,$0,$3
	.set	noreorder
	.set	nomacro
	j	$31
	movz	$2,$3,$7
	.set	macro
	.set	reorder

	.end	kernel_execve
	.size	kernel_execve, .-kernel_execve
	.section	.text.unlikely.kernel_execve
$LCOLDE15:
	.section	.text.kernel_execve
$LHOTE15:
	.section	__ksymtab,"a",@progbits
	.align	2
	.type	__ksymtab_shm_align_mask, @object
	.size	__ksymtab_shm_align_mask, 8
__ksymtab_shm_align_mask:
	.word	shm_align_mask
	.word	__kstrtab_shm_align_mask
	.globl	shm_align_mask
	.data
	.align	2
	.type	shm_align_mask, @object
	.size	shm_align_mask, 4
shm_align_mask:
	.word	4095
	.section	__ksymtab_strings,"a",@progbits
	.type	__kstrtab_shm_align_mask, @object
	.size	__kstrtab_shm_align_mask, 15
__kstrtab_shm_align_mask:
	.ascii	"shm_align_mask\000"
	.ident	"GCC: (Buildroot 2011.08) 4.6.1"
