	.file	1 "unaligned.c"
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
	.ascii	"cpu\000"
	.align	2
$LC1:
	.ascii	"alignment\000"
#NO_APP
	.section	.init.text,"ax",@progbits
	.align	2
$LCOLDB2:
$LHOTB2:
	.align	2
	.set	nomips16
	.ent	alignment_init
	.type	alignment_init, @function
alignment_init:
	.frame	$sp,24,$31		# vars= 0, regs= 1/0, args= 16, gp= 0
	.mask	0x80000000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	addiu	$sp,$sp,-24
	sw	$31,20($sp)
	lui	$4,%hi($LC0)
	addiu	$4,$4,%lo($LC0)
	jal	proc_mkdir
	move	$5,$0

	move	$6,$2
	beq	$6,$0,$L2
	li	$2,-12			# 0xfffffffffffffff4

	lui	$4,%hi($LC1)
	addiu	$4,$4,%lo($LC1)
	jal	create_proc_entry
	li	$5,420			# 0x1a4

	move	$3,$2
	beq	$3,$0,$L2
	li	$2,-12			# 0xfffffffffffffff4

	lui	$2,%hi(proc_alignment_read)
	addiu	$2,$2,%lo(proc_alignment_read)
	sw	$2,68($3)
	lui	$2,%hi(proc_alignment_write)
	addiu	$2,$2,%lo(proc_alignment_write)
	sw	$2,72($3)
	move	$2,$0
$L2:
	lw	$31,20($sp)
	j	$31
	addiu	$sp,$sp,24

	.set	macro
	.set	reorder
	.end	alignment_init
	.size	alignment_init, .-alignment_init
$LCOLDE2:
$LHOTE2:
	.section	.text.unlikely.proc_alignment_write,"ax",@progbits
	.align	2
$LCOLDB3:
	.section	.text.proc_alignment_write,"ax",@progbits
$LHOTB3:
	.align	2
	.align	5
	.set	nomips16
	.ent	proc_alignment_write
	.type	proc_alignment_write, @function
proc_alignment_write:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	beq	$6,$0,$L6
	addiu	$3,$5,1
	.set	macro
	.set	reorder

	or	$3,$3,$5
	lw	$2,24($28)
	and	$3,$3,$2
	.set	noreorder
	.set	nomacro
	bne	$3,$0,$L12
	li	$2,-14			# 0xfffffffffffffff2
	.set	macro
	.set	reorder

#APP
 # 810 "arch/mips/kernel/unaligned.c" 1
	1:	lb	$4, 0($5)				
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
	bne	$3,$0,$L12
	seb	$2,$4
	addiu	$3,$2,-48
	andi	$3,$3,0x00ff
	sltu	$3,$3,6
	.set	noreorder
	.set	nomacro
	beq	$3,$0,$L8
	addiu	$3,$2,-54
	.set	macro
	.set	reorder

	addiu	$2,$2,-48
	lui	$3,%hi(ai_usermode)
	sw	$2,%lo(ai_usermode)($3)
$L6:
	move	$2,$6
$L12:
	j	$31
	.align	5
$L8:
	andi	$3,$3,0x00ff
	sltu	$3,$3,2
	.set	noreorder
	.set	nomacro
	beq	$3,$0,$L6
	lui	$3,%hi(ai_kernelmode)
	.set	macro
	.set	reorder

	addiu	$2,$2,-54
	.set	noreorder
	.set	nomacro
	j	$L6
	sw	$2,%lo(ai_kernelmode)($3)
	.set	macro
	.set	reorder

	.end	proc_alignment_write
	.size	proc_alignment_write, .-proc_alignment_write
	.section	.text.unlikely.proc_alignment_write
$LCOLDE3:
	.section	.text.proc_alignment_write
$LHOTE3:
	.section	.rodata.str1.4
	.align	2
$LC4:
	.ascii	"User:\011\011%lu\012\000"
	.align	2
$LC5:
	.ascii	"System:\011\011%lu\012\000"
	.align	2
$LC6:
	.ascii	"Skipped:\011%lu\012\000"
	.align	2
$LC7:
	.ascii	"Word:\011\011%lu\012\000"
	.align	2
$LC8:
	.ascii	"DWord:\011\011%lu\012\000"
	.align	2
$LC9:
	.ascii	"User faults:\011%i (%s)\012\000"
	.align	2
$LC10:
	.ascii	"Kernel faults:\011%i (%s)\012\000"
	.section	.text.unlikely.proc_alignment_read,"ax",@progbits
	.align	2
$LCOLDB11:
	.section	.text.proc_alignment_read,"ax",@progbits
$LHOTB11:
	.align	2
	.align	5
	.set	nomips16
	.ent	proc_alignment_read
	.type	proc_alignment_read, @function
proc_alignment_read:
	.frame	$sp,40,$31		# vars= 0, regs= 6/0, args= 16, gp= 0
	.mask	0x801f0000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	addiu	$sp,$sp,-40
	sw	$31,36($sp)
	sw	$20,32($sp)
	sw	$19,28($sp)
	sw	$18,24($sp)
	sw	$17,20($sp)
	sw	$16,16($sp)
	move	$16,$4
	move	$20,$5
	move	$17,$6
	move	$19,$7
	lui	$5,%hi($LC4)
	addiu	$5,$5,%lo($LC4)
	lui	$2,%hi(ai_user)
	jal	sprintf
	lw	$6,%lo(ai_user)($2)

	addu	$18,$16,$2
	move	$4,$18
	lui	$5,%hi($LC5)
	addiu	$5,$5,%lo($LC5)
	lui	$2,%hi(ai_sys)
	jal	sprintf
	lw	$6,%lo(ai_sys)($2)

	addu	$18,$18,$2
	move	$4,$18
	lui	$5,%hi($LC6)
	addiu	$5,$5,%lo($LC6)
	lui	$2,%hi(ai_skipped)
	jal	sprintf
	lw	$6,%lo(ai_skipped)($2)

	addu	$18,$18,$2
	move	$4,$18
	lui	$5,%hi($LC7)
	addiu	$5,$5,%lo($LC7)
	lui	$2,%hi(ai_word)
	jal	sprintf
	lw	$6,%lo(ai_word)($2)

	addu	$18,$18,$2
	move	$4,$18
	lui	$5,%hi($LC8)
	addiu	$5,$5,%lo($LC8)
	lui	$2,%hi(ai_dword)
	jal	sprintf
	lw	$6,%lo(ai_dword)($2)

	addu	$18,$18,$2
	lui	$2,%hi(ai_usermode)
	lw	$6,%lo(ai_usermode)($2)
	sll	$3,$6,2
	lui	$2,%hi(usermode_action)
	addiu	$2,$2,%lo(usermode_action)
	addu	$2,$3,$2
	move	$4,$18
	lui	$5,%hi($LC9)
	addiu	$5,$5,%lo($LC9)
	jal	sprintf
	lw	$7,0($2)

	addu	$18,$18,$2
	lui	$2,%hi(ai_kernelmode)
	lw	$6,%lo(ai_kernelmode)($2)
	li	$2,3			# 0x3
	li	$3,2			# 0x2
	movz	$2,$3,$6
	sll	$2,$2,2
	lui	$3,%hi(usermode_action)
	addiu	$3,$3,%lo(usermode_action)
	addu	$2,$2,$3
	move	$4,$18
	lui	$5,%hi($LC10)
	addiu	$5,$5,%lo($LC10)
	jal	sprintf
	lw	$7,0($2)

	addu	$18,$18,$2
	subu	$18,$18,$16
	subu	$18,$18,$17
	slt	$2,$18,0
	movn	$18,$0,$2
	move	$2,$18
	slt	$19,$19,$18
	xori	$19,$19,0x1
	lw	$3,56($sp)
	sw	$19,0($3)
	addu	$16,$16,$17
	sw	$16,0($20)
	lw	$31,36($sp)
	lw	$20,32($sp)
	lw	$19,28($sp)
	lw	$18,24($sp)
	lw	$17,20($sp)
	lw	$16,16($sp)
	j	$31
	addiu	$sp,$sp,40

	.set	macro
	.set	reorder
	.end	proc_alignment_read
	.size	proc_alignment_read, .-proc_alignment_read
	.section	.text.unlikely.proc_alignment_read
$LCOLDE11:
	.section	.text.proc_alignment_read
$LHOTE11:
	.section	.rodata.str1.4
	.align	2
$LC12:
	.ascii	"Adresse-Segment(%d): 0x%lx: 0x%lx :0x%lx (offset 0x%lx)\000"
	.align	2
$LC13:
	.ascii	" Path='%s'\000"
	.align	2
$LC14:
	.ascii	"\012\000"
	.section	.text.unlikely.print_mem_config,"ax",@progbits
	.align	2
$LCOLDB15:
	.section	.text.print_mem_config,"ax",@progbits
$LHOTB15:
	.align	2
	.align	5
	.globl	print_mem_config
	.set	nomips16
	.ent	print_mem_config
	.type	print_mem_config, @function
print_mem_config:
	.frame	$sp,32,$31		# vars= 0, regs= 2/0, args= 24, gp= 0
	.mask	0x80010000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	addiu	$sp,$sp,-32
	sw	$31,28($sp)
	sw	$16,24($sp)
	move	$7,$5
	beq	$4,$0,$L17
	move	$2,$0

	lw	$16,0($4)
	beq	$16,$0,$L17
	li	$2,1			# 0x1

	move	$5,$0
	.align	5
$L20:
	lw	$6,4($16)
	sltu	$2,$7,$6
	bne	$2,$0,$L18
	nop

	lw	$2,8($16)
	sltu	$3,$7,$2
	bne	$3,$0,$L24
	lui	$4,%hi($LC12)

$L18:
	lw	$16,12($16)
	bne	$16,$0,$L20
	addiu	$5,$5,1

	li	$2,1			# 0x1
$L17:
	lw	$31,28($sp)
	lw	$16,24($sp)
	j	$31
	addiu	$sp,$sp,32

	.align	5
$L24:
	sw	$2,16($sp)
	subu	$2,$7,$6
	sw	$2,20($sp)
	lui	$2,%hi(_printk)
	lw	$2,%lo(_printk)($2)
	jalr	$2
	addiu	$4,$4,%lo($LC12)

	lw	$2,72($16)
	beq	$2,$0,$L19
	nop

	lw	$3,12($2)
	lui	$2,%hi(_printk)
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC13)
	addiu	$4,$4,%lo($LC13)
	jalr	$2
	lw	$5,32($3)

$L19:
	lui	$2,%hi(_printk)
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC14)
	jalr	$2
	addiu	$4,$4,%lo($LC14)

	j	$L17
	move	$2,$0

	.set	macro
	.set	reorder
	.end	print_mem_config
	.size	print_mem_config, .-print_mem_config
	.section	.text.unlikely.print_mem_config
$LCOLDE15:
	.section	.text.print_mem_config
$LHOTE15:
	.section	.rodata.str1.4
	.align	2
$LC16:
	.ascii	"<3>[%s]\012\000"
	.align	2
$LC17:
	.ascii	"<3>[%s] mips16_epc=0x%x %sopcode=0x%x op_size=%d\012\000"
	.align	2
$LC18:
	.ascii	"extended_\000"
	.align	2
$LC19:
	.ascii	"<3>[unaligned %lu] pc=0x%p(%pF) addr=0x%08lx task=%s pid"
	.ascii	"=%d ra=0x%08lx(%pF)\012Code: %08x <%08x> %08x\012\000"
	.align	2
$LC20:
	.ascii	"Alignment trap: %s (%d) PC=0x%p Instr=0x%08x Address=0x%"
	.ascii	"08lx\012\000"
	.align	2
$LC21:
	.ascii	"<3>[%s] opcode group LX found, unknown element 0x%x.\012"
	.ascii	"\000"
	.align	2
$LC22:
	.ascii	"Unhandled kernel unaligned access\000"
	.align	2
$LC23:
	.ascii	"Unhandled kernel unaligned access or invalid instruction"
	.ascii	"\000"
	.align	2
$LC24:
	.ascii	"Kernel unaligned instruction access\000"
	.align	2
$LC25:
	.ascii	"\000"
	.section	.text.unlikely.do_ade,"ax",@progbits
	.align	2
$LCOLDB26:
	.section	.text.do_ade,"ax",@progbits
$LHOTB26:
	.align	2
	.align	5
	.globl	do_ade
	.set	nomips16
	.ent	do_ade
	.type	do_ade, @function
do_ade:
	.frame	$sp,88,$31		# vars= 16, regs= 5/0, args= 48, gp= 0
	.mask	0x800f0000,-4
	.fmask	0x00000000,0
	addiu	$sp,$sp,-88
	sw	$31,84($sp)
	sw	$19,80($sp)
	sw	$18,76($sp)
	sw	$17,72($sp)
	sw	$16,68($sp)
	lw	$18,172($4)
	lw	$2,164($4)
	.set	noreorder
	.set	nomacro
	beq	$2,$18,$L26
	move	$16,$4
	.set	macro
	.set	reorder

	lw	$2,168($4)
	.set	noreorder
	.set	nomacro
	bltz	$2,$L73
	andi	$2,$18,0x1
	.set	macro
	.set	reorder

$L27:
	lw	$2,152($16)
	andi	$2,$2,0x18
	li	$3,16			# 0x10
	.set	noreorder
	.set	nomacro
	beq	$2,$3,$L30
	move	$17,$18
	.set	macro
	.set	reorder

	lui	$3,%hi(ai_sys)
	lw	$4,%lo(ai_sys)($3)
	addiu	$4,$4,1
	sw	$4,%lo(ai_sys)($3)
$L30:
	lw	$3,172($16)
	andi	$3,$3,0x1
	.set	noreorder
	.set	nomacro
	bne	$3,$0,$L31
	lui	$3,%hi(ai_kernelmode)
	.set	macro
	.set	reorder

	lw	$3,%lo(ai_kernelmode)($3)
	.set	noreorder
	.set	nomacro
	bne	$3,$0,$L74
	li	$3,16			# 0x10
	.set	macro
	.set	reorder

$L32:
	lw	$3,152($16)
$L87:
	andi	$3,$3,0x18
	li	$2,16			# 0x10
	beq	$3,$2,$L75
$L33:
	move	$2,$28
	lw	$18,24($28)
	.align	5
$L71:
	sw	$0,24($2)
	lw	$3,172($16)
$L88:
	andi	$4,$3,0x1
	.set	noreorder
	.set	nomacro
	beq	$4,$0,$L39
	move	$4,$0
	.set	macro
	.set	reorder

	move	$4,$16
	lw	$5,164($16)
	.set	noreorder
	.set	nomacro
	jal	emulate_load_store_insn_mips16
	move	$6,$17
	.set	macro
	.set	reorder

$L40:
	.set	noreorder
	.set	nomacro
	j	$L25
	sw	$18,24($28)
	.set	macro
	.set	reorder

	.align	5
$L74:
	beq	$2,$3,$L32
$L31:
	lw	$3,0($28)
	lw	$2,148($16)
	lui	$4,%hi(ai_sys)
	lw	$5,%lo(ai_sys)($4)
	lw	$4,164($16)
	sw	$4,16($sp)
	addiu	$4,$3,492
	sw	$4,20($sp)
	lw	$3,208($3)
	sw	$3,24($sp)
	sw	$2,28($sp)
	sw	$2,32($sp)
	lw	$2,-4($17)
	sw	$2,36($sp)
	lw	$2,0($17)
	sw	$2,40($sp)
	lw	$2,4($17)
	sw	$2,44($sp)
	lui	$2,%hi(_printk)
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC19)
	addiu	$4,$4,%lo($LC19)
	move	$6,$17
	.set	noreorder
	.set	nomacro
	jalr	$2
	move	$7,$17
	.set	macro
	.set	reorder

	lw	$2,0($28)
	lw	$4,176($2)
	.set	noreorder
	.set	nomacro
	jal	print_mem_config
	move	$5,$18
	.set	macro
	.set	reorder

	beq	$2,$0,$L32
	lw	$2,0($28)
	lw	$4,172($2)
	.set	noreorder
	.set	nomacro
	jal	print_mem_config
	move	$5,$18
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L87
	lw	$3,152($16)
	.set	macro
	.set	reorder

	.align	5
$L75:
	lw	$2,8($28)
	ext	$2,$2,20,1
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L76
	lui	$2,%hi(ai_user)
	.set	macro
	.set	reorder

$L26:
	lw	$3,152($16)
	andi	$3,$3,0x18
	li	$2,16			# 0x10
	.set	noreorder
	.set	nomacro
	bne	$3,$2,$L77
	lui	$4,%hi($LC24)
	.set	macro
	.set	reorder

$L68:
	li	$4,10			# 0xa
	.set	noreorder
	.set	nomacro
	jal	force_sig
	lw	$5,0($28)
	.set	macro
	.set	reorder

$L25:
	lw	$31,84($sp)
	lw	$19,80($sp)
	lw	$18,76($sp)
	lw	$17,72($sp)
	lw	$16,68($sp)
	.set	noreorder
	.set	nomacro
	j	$31
	addiu	$sp,$sp,88
	.set	macro
	.set	reorder

	.align	5
$L39:
	lw	$5,164($16)
	sw	$0,24($16)
#APP
 # 132 "arch/mips/kernel/unaligned.c" 1
	1:	lw	$17, 0($17)				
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
	srl	$4,$17,26
	addiu	$4,$4,-26
	sltu	$6,$4,36
	.set	noreorder
	.set	nomacro
	bne	$6,$0,$L78
	sll	$4,$4,2
	.set	macro
	.set	reorder

$L41:
	lw	$4,152($16)
	andi	$4,$4,0x18
	li	$3,16			# 0x10
	.set	noreorder
	.set	nomacro
	bne	$4,$3,$L79
	lui	$4,%hi($LC23)
	.set	macro
	.set	reorder

$L67:
	li	$4,4			# 0x4
	lw	$5,0($2)
	.set	noreorder
	.set	nomacro
	jal	send_sig
	li	$6,1			# 0x1
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L25
	sw	$18,24($28)
	.set	macro
	.set	reorder

	.align	5
$L78:
	lui	$6,%hi($L49)
	addiu	$6,$6,%lo($L49)
	addu	$4,$6,$4
	lw	$4,0($4)
	j	$4
	.rdata
	.align	2
	.align	2
$L49:
	.word	$L42
	.word	$L42
	.word	$L41
	.word	$L41
	.word	$L41
	.word	$L43
	.word	$L42
	.word	$L44
	.word	$L42
	.word	$L45
	.word	$L42
	.word	$L46
	.word	$L42
	.word	$L41
	.word	$L42
	.word	$L47
	.word	$L42
	.word	$L48
	.word	$L42
	.word	$L42
	.word	$L42
	.word	$L41
	.word	$L42
	.word	$L42
	.word	$L41
	.word	$L41
	.word	$L42
	.word	$L42
	.word	$L41
	.word	$L41
	.word	$L42
	.word	$L42
	.word	$L41
	.word	$L41
	.word	$L42
	.word	$L42
	.section	.text.do_ade
	.align	5
$L76:
	lw	$3,%lo(ai_user)($2)
	addiu	$3,$3,1
	sw	$3,%lo(ai_user)($2)
	lui	$2,%hi(ai_usermode)
	lw	$2,%lo(ai_usermode)($2)
	andi	$2,$2,0x1
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L80
	lui	$4,%hi($LC20)
	.set	macro
	.set	reorder

$L34:
	lui	$2,%hi(ai_usermode)
$L89:
	lw	$2,%lo(ai_usermode)($2)
	.set	noreorder
	.set	nomacro
	bltz	$2,$L35
	slt	$3,$2,2
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	beq	$3,$0,$L81
	addiu	$2,$2,-4
	.set	macro
	.set	reorder

$L36:
	lui	$2,%hi(ai_skipped)
	lw	$3,%lo(ai_skipped)($2)
	addiu	$3,$3,1
	.set	noreorder
	.set	nomacro
	j	$L25
	sw	$3,%lo(ai_skipped)($2)
	.set	macro
	.set	reorder

$L85:
	.set	noreorder
	.set	nomacro
	beq	$6,$2,$L82
	ext	$2,$17,21,5
	.set	macro
	.set	reorder

$L72:
	lui	$2,%hi(_printk)
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC21)
	addiu	$4,$4,%lo($LC21)
	lui	$5,%hi(__func__.14316)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$5,$5,%lo(__func__.14316)
	.set	macro
	.set	reorder

	.align	5
$L42:
	lw	$3,152($16)
	andi	$3,$3,0x18
	li	$2,16			# 0x10
	.set	noreorder
	.set	nomacro
	bne	$3,$2,$L83
	lui	$4,%hi($LC22)
	.set	macro
	.set	reorder

$L66:
	li	$4,10			# 0xa
	lw	$5,0($28)
	.set	noreorder
	.set	nomacro
	jal	send_sig
	li	$6,1			# 0x1
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L25
	sw	$18,24($28)
	.set	macro
	.set	reorder

	.align	5
$L81:
	sltu	$2,$2,2
	bne	$2,$0,$L26
$L35:
	move	$2,$28
	lw	$4,152($16)
	andi	$4,$4,0x18
	li	$3,16			# 0x10
	.set	noreorder
	.set	nomacro
	bne	$4,$3,$L71
	lw	$18,24($28)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L88
	lw	$3,172($16)
	.set	macro
	.set	reorder

	.align	5
$L73:
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L27
	addiu	$18,$18,4
	.set	macro
	.set	reorder

	lui	$17,%hi(_printk)
	lw	$2,%lo(_printk)($17)
	lui	$4,%hi($LC16)
	addiu	$4,$4,%lo($LC16)
	lui	$5,%hi(__func__.13680)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$5,$5,%lo(__func__.13680)
	.set	macro
	.set	reorder

	lw	$18,172($16)
	li	$6,-2			# 0xfffffffffffffffe
	and	$6,$18,$6
	move	$2,$0
#APP
 # 235 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/inst_mips16.h" 1
	1:	lh	$3, 0($6)				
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
	sh	$3,48($sp)
	li	$3,-134217728			# 0xfffffffff8000000
	lw	$4,48($sp)
	and	$3,$4,$3
	li	$4,-268435456			# 0xfffffffff0000000
	.set	noreorder
	.set	nomacro
	beq	$3,$4,$L84
	lw	$2,%lo(_printk)($17)
	.set	macro
	.set	reorder

$L29:
	lw	$4,48($sp)
	li	$5,402653184			# 0x18000000
	.set	noreorder
	.set	nomacro
	beq	$3,$5,$L69
	srl	$4,$4,27
	.set	macro
	.set	reorder

	sw	$4,16($sp)
	li	$3,2			# 0x2
	sw	$3,20($sp)
	lui	$4,%hi($LC17)
	addiu	$4,$4,%lo($LC17)
	lui	$5,%hi(__func__.13638)
	addiu	$5,$5,%lo(__func__.13638)
	lui	$7,%hi($LC25)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$7,$7,%lo($LC25)
	.set	macro
	.set	reorder

	li	$2,2			# 0x2
$L70:
	.set	noreorder
	.set	nomacro
	j	$L27
	addu	$18,$2,$18
	.set	macro
	.set	reorder

	.align	5
$L80:
	lw	$5,0($28)
	lw	$6,208($5)
	lw	$2,0($17)
	sw	$2,16($sp)
	lw	$2,164($16)
	sw	$2,20($sp)
	lui	$2,%hi(_printk)
	lw	$2,%lo(_printk)($2)
	addiu	$4,$4,%lo($LC20)
	addiu	$5,$5,492
	.set	noreorder
	.set	nomacro
	jalr	$2
	move	$7,$17
	.set	macro
	.set	reorder

	lw	$2,0($28)
	lw	$4,176($2)
	.set	noreorder
	.set	nomacro
	jal	print_mem_config
	move	$5,$18
	.set	macro
	.set	reorder

	beq	$2,$0,$L34
	lw	$2,0($28)
	lw	$4,172($2)
	.set	noreorder
	.set	nomacro
	jal	print_mem_config
	move	$5,$18
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L89
	lui	$2,%hi(ai_usermode)
	.set	macro
	.set	reorder

	.align	5
$L47:
	addiu	$6,$5,2
	or	$6,$6,$5
	lw	$4,24($2)
	and	$2,$6,$4
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L42
	lui	$2,%hi(ai_word)
	.set	macro
	.set	reorder

	lw	$4,%lo(ai_word)($2)
	addiu	$4,$4,1
	sw	$4,%lo(ai_word)($2)
	ext	$2,$17,16,5
	addiu	$2,$2,6
	sll	$2,$2,2
	addu	$2,$16,$2
	lw	$2,0($2)
#APP
 # 470 "arch/mips/kernel/unaligned.c" 1
	.set	noat
1:	sb	$2, 1($5)
	srl	$1, $2, 0x8
2:	sb	$1, 0($5)
	.set	at
	li	$5, 0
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
	bne	$5,$0,$L56
	lw	$2,168($16)
	.set	noreorder
	.set	nomacro
	bltz	$2,$L63
	addiu	$3,$3,4
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L40
	sw	$3,172($16)
	.set	macro
	.set	reorder

	.align	5
$L46:
	addiu	$6,$5,2
	or	$6,$6,$5
	lw	$4,24($2)
	and	$2,$6,$4
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L42
	lui	$2,%hi(ai_word)
	.set	macro
	.set	reorder

	lw	$4,%lo(ai_word)($2)
	addiu	$4,$4,1
	sw	$4,%lo(ai_word)($2)
#APP
 # 349 "arch/mips/kernel/unaligned.c" 1
	.set	noat
1:	lbu	$19, 0($5)
2:	lbu	$1, 1($5)
	sll	$19, 0x8
	or	$19, $1
	li	$5, 0
3:	.set	at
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
	bne	$5,$0,$L56
	lw	$2,168($16)
	.set	noreorder
	.set	nomacro
	bltz	$2,$L61
	addiu	$3,$3,4
	.set	macro
	.set	reorder

	sw	$3,172($16)
	ext	$2,$17,16,5
$L90:
	addiu	$2,$2,6
	sll	$2,$2,2
	addu	$16,$16,$2
	.set	noreorder
	.set	nomacro
	j	$L40
	sw	$19,0($16)
	.set	macro
	.set	reorder

	.align	5
$L45:
	addiu	$6,$5,4
	or	$6,$6,$5
	lw	$4,24($2)
	and	$2,$6,$4
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L42
	lui	$2,%hi(ai_dword)
	.set	macro
	.set	reorder

	lw	$4,%lo(ai_dword)($2)
	addiu	$4,$4,1
	sw	$4,%lo(ai_dword)($2)
#APP
 # 288 "arch/mips/kernel/unaligned.c" 1
	1:	lwl	$19, ($5)
2:	lwr	$19, 3($5)
	li	$5, 0
3:	.section	.fixup,"ax"
	4:	li	$5, -14
	j	3b
	.previous
	.section	__ex_table,"a"
	.word	1b, 4b
	.word	2b, 4b
	.previous
 # 0 "" 2
#NO_APP
	bne	$5,$0,$L56
	lw	$2,168($16)
	.set	noreorder
	.set	nomacro
	bltz	$2,$L59
	addiu	$3,$3,4
	.set	macro
	.set	reorder

	sw	$3,172($16)
	ext	$2,$17,16,5
$L92:
	addiu	$2,$2,6
	sll	$2,$2,2
	addu	$16,$16,$2
	.set	noreorder
	.set	nomacro
	j	$L40
	sw	$19,0($16)
	.set	macro
	.set	reorder

	.align	5
$L44:
	addiu	$6,$5,2
	or	$6,$6,$5
	lw	$4,24($2)
	and	$2,$6,$4
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L42
	lui	$2,%hi(ai_word)
	.set	macro
	.set	reorder

	lw	$4,%lo(ai_word)($2)
	addiu	$4,$4,1
	sw	$4,%lo(ai_word)($2)
#APP
 # 255 "arch/mips/kernel/unaligned.c" 1
	.set	noat
1:	lb	$19, 0($5)
2:	lbu	$1, 1($5)
	sll	$19, 0x8
	or	$19, $1
	li	$5, 0
3:	.set	at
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
	bne	$5,$0,$L56
	lw	$2,168($16)
	.set	noreorder
	.set	nomacro
	bltz	$2,$L57
	addiu	$3,$3,4
	.set	macro
	.set	reorder

	sw	$3,172($16)
	ext	$2,$17,16,5
$L91:
	addiu	$2,$2,6
	sll	$2,$2,2
	addu	$16,$16,$2
	.set	noreorder
	.set	nomacro
	j	$L40
	sw	$19,0($16)
	.set	macro
	.set	reorder

	.align	5
$L48:
	addiu	$6,$5,4
	or	$6,$6,$5
	lw	$4,24($2)
	and	$2,$6,$4
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L42
	lui	$2,%hi(ai_dword)
	.set	macro
	.set	reorder

	lw	$4,%lo(ai_dword)($2)
	addiu	$4,$4,1
	sw	$4,%lo(ai_dword)($2)
	ext	$2,$17,16,5
	addiu	$2,$2,6
	sll	$2,$2,2
	addu	$2,$16,$2
	lw	$2,0($2)
#APP
 # 507 "arch/mips/kernel/unaligned.c" 1
	1:	swl	$2,($5)
2:	swr	$2, 3($5)
	li	$5, 0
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
	bne	$5,$0,$L56
	lw	$2,168($16)
	.set	noreorder
	.set	nomacro
	bltz	$2,$L64
	addiu	$3,$3,4
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L40
	sw	$3,172($16)
	.set	macro
	.set	reorder

	.align	5
$L43:
	andi	$4,$17,0x3f
	li	$2,10			# 0xa
	.set	noreorder
	.set	nomacro
	bne	$4,$2,$L42
	ext	$6,$17,6,5
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	bne	$6,$0,$L85
	li	$2,4			# 0x4
	.set	macro
	.set	reorder

$L52:
	ext	$2,$17,21,5
	addiu	$2,$2,6
	sll	$2,$2,2
	addu	$2,$16,$2
	lw	$4,0($2)
	ext	$2,$17,16,5
	addiu	$2,$2,6
	sll	$2,$2,2
	addu	$2,$16,$2
	lw	$2,0($2)
	addu	$2,$4,$2
	lbu	$5,0($2)
	sll	$5,$5,24
	lbu	$4,1($2)
	sll	$4,$4,16
	or	$5,$5,$4
	lbu	$4,3($2)
	or	$5,$5,$4
	ext	$4,$17,11,5
	addiu	$4,$4,6
	sll	$4,$4,2
	addu	$4,$16,$4
	lbu	$2,2($2)
	sll	$2,$2,8
	or	$2,$5,$2
	sw	$2,0($4)
	lw	$2,168($16)
	.set	noreorder
	.set	nomacro
	bltz	$2,$L54
	addiu	$3,$3,4
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L40
	sw	$3,172($16)
	.set	macro
	.set	reorder

	.align	5
$L84:
	lw	$3,48($sp)
	srl	$3,$3,27
	sw	$3,16($sp)
	li	$3,4			# 0x4
	sw	$3,20($sp)
	lui	$4,%hi($LC17)
	addiu	$4,$4,%lo($LC17)
	lui	$5,%hi(__func__.13638)
	addiu	$5,$5,%lo(__func__.13638)
	lui	$7,%hi($LC18)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$7,$7,%lo($LC18)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L70
	li	$2,4			# 0x4
	.set	macro
	.set	reorder

	.align	5
$L56:
	.set	noreorder
	.set	nomacro
	jal	fixup_exception
	move	$4,$16
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L40
	li	$2,16			# 0x10
	.set	macro
	.set	reorder

	lw	$3,152($16)
	andi	$3,$3,0x18
	.set	noreorder
	.set	nomacro
	bne	$3,$2,$L86
	lui	$4,%hi($LC22)
	.set	macro
	.set	reorder

$L65:
	li	$4,11			# 0xb
	lw	$5,0($28)
	.set	noreorder
	.set	nomacro
	jal	send_sig
	li	$6,1			# 0x1
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L25
	sw	$18,24($28)
	.set	macro
	.set	reorder

	.align	5
$L69:
	sw	$4,16($sp)
	li	$3,4			# 0x4
	sw	$3,20($sp)
	lui	$4,%hi($LC17)
	addiu	$4,$4,%lo($LC17)
	lui	$5,%hi(__func__.13638)
	addiu	$5,$5,%lo(__func__.13638)
	lui	$7,%hi($LC25)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$7,$7,%lo($LC25)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L70
	li	$2,4			# 0x4
	.set	macro
	.set	reorder

$L82:
	addiu	$2,$2,6
	sll	$2,$2,2
	addu	$2,$16,$2
	lw	$5,0($2)
	ext	$2,$17,16,5
	addiu	$2,$2,6
	sll	$2,$2,2
	addu	$2,$16,$2
	lw	$2,0($2)
	ext	$4,$17,11,5
	addiu	$4,$4,6
	sll	$4,$4,2
	addu	$4,$16,$4
	addu	$2,$5,$2
	lbu	$5,0($2)
	sll	$5,$5,8
	lbu	$2,1($2)
	or	$2,$5,$2
	sw	$2,0($4)
	lw	$2,168($16)
	.set	noreorder
	.set	nomacro
	bltz	$2,$L55
	addiu	$3,$3,4
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L40
	sw	$3,172($16)
	.set	macro
	.set	reorder

$L61:
	.set	noreorder
	.set	nomacro
	jal	__compute_return_epc
	move	$4,$16
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L90
	ext	$2,$17,16,5
	.set	macro
	.set	reorder

$L57:
	.set	noreorder
	.set	nomacro
	jal	__compute_return_epc
	move	$4,$16
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L91
	ext	$2,$17,16,5
	.set	macro
	.set	reorder

$L59:
	.set	noreorder
	.set	nomacro
	jal	__compute_return_epc
	move	$4,$16
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L92
	ext	$2,$17,16,5
	.set	macro
	.set	reorder

$L64:
	.set	noreorder
	.set	nomacro
	jal	__compute_return_epc
	move	$4,$16
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L25
	sw	$18,24($28)
	.set	macro
	.set	reorder

$L63:
	.set	noreorder
	.set	nomacro
	jal	__compute_return_epc
	move	$4,$16
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L25
	sw	$18,24($28)
	.set	macro
	.set	reorder

$L55:
	.set	noreorder
	.set	nomacro
	jal	__compute_return_epc
	move	$4,$16
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L25
	sw	$18,24($28)
	.set	macro
	.set	reorder

$L54:
	.set	noreorder
	.set	nomacro
	jal	__compute_return_epc
	move	$4,$16
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L25
	sw	$18,24($28)
	.set	macro
	.set	reorder

$L77:
	addiu	$4,$4,%lo($LC24)
	.set	noreorder
	.set	nomacro
	jal	die
	move	$5,$16
	.set	macro
	.set	reorder

$L86:
	addiu	$4,$4,%lo($LC22)
	.set	noreorder
	.set	nomacro
	jal	die
	move	$5,$16
	.set	macro
	.set	reorder

$L83:
	addiu	$4,$4,%lo($LC22)
	.set	noreorder
	.set	nomacro
	jal	die
	move	$5,$16
	.set	macro
	.set	reorder

$L79:
	addiu	$4,$4,%lo($LC23)
	.set	noreorder
	.set	nomacro
	jal	die
	move	$5,$16
	.set	macro
	.set	reorder

	.end	do_ade
	.size	do_ade, .-do_ade
	.section	.text.unlikely.do_ade
$LCOLDE26:
	.section	.text.do_ade
$LHOTE26:
	.section	.initcall6.init,"aw",@progbits
	.align	2
	.type	__initcall_alignment_init6, @object
	.size	__initcall_alignment_init6, 4
__initcall_alignment_init6:
	.word	alignment_init
	.rdata
	.align	2
	.type	__func__.13680, @object
	.size	__func__.13680, 14
__func__.13680:
	.ascii	"exception_epc\000"
	.align	2
	.type	__func__.13638, @object
	.size	__func__.13638, 25
__func__.13638:
	.ascii	"compute_mips16_insn_size\000"
	.local	ai_sys
	.comm	ai_sys,4,4
	.local	ai_kernelmode
	.comm	ai_kernelmode,4,4
	.local	ai_user
	.comm	ai_user,4,4
	.data
	.align	2
	.type	ai_usermode, @object
	.size	ai_usermode, 4
ai_usermode:
	.word	2
	.local	ai_skipped
	.comm	ai_skipped,4,4
	.rdata
	.align	2
	.type	__func__.14316, @object
	.size	__func__.14316, 24
__func__.14316:
	.ascii	"emulate_load_store_insn\000"
	.local	ai_word
	.comm	ai_word,4,4
	.local	ai_dword
	.comm	ai_dword,4,4
	.section	.rodata.str1.4
	.align	2
$LC27:
	.ascii	"ignored\000"
	.align	2
$LC28:
	.ascii	"warn\000"
	.align	2
$LC29:
	.ascii	"fixup\000"
	.align	2
$LC30:
	.ascii	"fixup+warn\000"
	.align	2
$LC31:
	.ascii	"signal\000"
	.align	2
$LC32:
	.ascii	"signal+warn\000"
	.rdata
	.align	2
	.type	usermode_action, @object
	.size	usermode_action, 24
usermode_action:
	.word	$LC27
	.word	$LC28
	.word	$LC29
	.word	$LC30
	.word	$LC31
	.word	$LC32
	.ident	"GCC: (Buildroot 2011.08) 4.6.1"
