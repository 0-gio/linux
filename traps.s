	.file	1 "traps.c"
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

		.section	__dbe_table, "a"
	.previous			

#NO_APP
	.section	.init.text,"ax",@progbits
	.align	2
$LCOLDB0:
$LHOTB0:
	.align	2
	.set	nomips16
	.ent	set_raw_show_trace
	.type	set_raw_show_trace, @function
set_raw_show_trace:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	li	$3,1			# 0x1
	lui	$2,%hi(raw_show_trace)
	sw	$3,%lo(raw_show_trace)($2)
	j	$31
	li	$2,1			# 0x1

	.set	macro
	.set	reorder
	.end	set_raw_show_trace
	.size	set_raw_show_trace, .-set_raw_show_trace
$LCOLDE0:
$LHOTE0:
	.section	.rodata.str1.4,"aMS",@progbits,1
	.align	2
$LC1:
	.ascii	"\012Code:\000"
	.align	2
$LC2:
	.ascii	" (Bad address in epc)\012\000"
	.align	2
$LC3:
	.ascii	"%c%0*x%c\000"
	.section	.text.unlikely.show_code,"ax",@progbits
	.align	2
$LCOLDB4:
	.section	.text.show_code,"ax",@progbits
$LHOTB4:
	.align	2
	.align	5
	.set	nomips16
	.ent	show_code
	.type	show_code, @function
show_code:
	.frame	$sp,72,$31		# vars= 8, regs= 10/0, args= 24, gp= 0
	.mask	0xc0ff0000,-4
	.fmask	0x00000000,0
	addiu	$sp,$sp,-72
	sw	$31,68($sp)
	sw	$fp,64($sp)
	sw	$23,60($sp)
	sw	$22,56($sp)
	sw	$21,52($sp)
	sw	$20,48($sp)
	sw	$19,44($sp)
	sw	$18,40($sp)
	sw	$17,36($sp)
	sw	$16,32($sp)
	move	$19,$4
	lui	$2,%hi(_printk)
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC1)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$4,$4,%lo($LC1)
	.set	macro
	.set	reorder

	andi	$2,$19,0x1
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L3
	move	$20,$0
	.set	macro
	.set	reorder

	li	$20,-2			# 0xfffffffffffffffe
	and	$20,$19,$20
$L3:
	addiu	$17,$20,-6
	addiu	$19,$19,-12
	li	$16,-3			# 0xfffffffffffffffd
	li	$18,-2			# 0xfffffffffffffffe
	move	$21,$0
	lui	$22,%hi(_printk)
	li	$23,60			# 0x3c
	li	$2,4			# 0x4
	li	$fp,8			# 0x8
	movn	$fp,$2,$20
	lui	$2,%hi($LC3)
	addiu	$2,$2,%lo($LC3)
	sw	$2,24($sp)
	.align	5
$L4:
	.set	noreorder
	.set	nomacro
	beq	$20,$0,$L5
	move	$2,$21
	.set	macro
	.set	reorder

#APP
 # 215 "arch/mips/kernel/traps.c" 1
	1:	lh	$7, 0($17)				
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
	andi	$7,$7,0xffff
	sltu	$2,$0,$2
$L6:
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L17
	lui	$2,%hi(_printk)
	.set	macro
	.set	reorder

$L7:
	lw	$2,%lo(_printk)($22)
	li	$5,32			# 0x20
	.set	noreorder
	.set	nomacro
	beq	$16,$0,$L11
	movz	$5,$23,$16
	.set	macro
	.set	reorder

	li	$3,32			# 0x20
	sw	$3,16($sp)
	lw	$4,24($sp)
	.set	noreorder
	.set	nomacro
	jalr	$2
	move	$6,$fp
	.set	macro
	.set	reorder

	slt	$2,$18,6
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L2
	addiu	$18,$18,1
	.set	macro
	.set	reorder

$L18:
	addiu	$16,$16,1
	addiu	$17,$17,2
	.set	noreorder
	.set	nomacro
	j	$L4
	addiu	$19,$19,4
	.set	macro
	.set	reorder

	.align	5
$L11:
	li	$3,62			# 0x3e
	sw	$3,16($sp)
	lw	$4,24($sp)
	.set	noreorder
	.set	nomacro
	jalr	$2
	move	$6,$fp
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L18
	addiu	$18,$18,1
	.set	macro
	.set	reorder

	.align	5
$L17:
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC2)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$4,$4,%lo($LC2)
	.set	macro
	.set	reorder

$L2:
	lw	$31,68($sp)
	lw	$fp,64($sp)
	lw	$23,60($sp)
	lw	$22,56($sp)
	lw	$21,52($sp)
	lw	$20,48($sp)
	lw	$19,44($sp)
	lw	$18,40($sp)
	lw	$17,36($sp)
	lw	$16,32($sp)
	.set	noreorder
	.set	nomacro
	j	$31
	addiu	$sp,$sp,72
	.set	macro
	.set	reorder

	.align	5
$L5:
#APP
 # 215 "arch/mips/kernel/traps.c" 1
	1:	lw	$7, 0($19)				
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
	j	$L6
	sltu	$2,$0,$2
	.set	macro
	.set	reorder

	.end	show_code
	.size	show_code, .-show_code
	.section	.text.unlikely.show_code
$LCOLDE4:
	.section	.text.show_code
$LHOTE4:
	.section	.text.unlikely.simulate_rdhwr,"ax",@progbits
	.align	2
$LCOLDB5:
	.section	.text.simulate_rdhwr,"ax",@progbits
$LHOTB5:
	.align	2
	.align	5
	.set	nomips16
	.ent	simulate_rdhwr
	.type	simulate_rdhwr, @function
simulate_rdhwr:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	lw	$2,0($28)
	lw	$7,4($2)
	li	$6,-67108864			# 0xfffffffffc000000
	addiu	$6,$6,63
	and	$6,$5,$6
	li	$3,2080374784			# 0x7c000000
	addiu	$3,$3,59
	.set	noreorder
	.set	nomacro
	bne	$6,$3,$L34
	li	$2,-1			# 0xffffffffffffffff
	.set	macro
	.set	reorder

	ext	$3,$5,16,5
	ext	$5,$5,11,5
	sltu	$2,$5,30
	bne	$2,$0,$L33
$L32:
	li	$2,-1			# 0xffffffffffffffff
$L34:
	j	$31
	.align	5
$L33:
	sll	$5,$5,2
	lui	$2,%hi($L26)
	addiu	$2,$2,%lo($L26)
	addu	$5,$2,$5
	lw	$2,0($5)
	j	$2
	.rdata
	.align	2
	.align	2
$L26:
	.word	$L21
	.word	$L22
	.word	$L23
	.word	$L24
	.word	$L32
	.word	$L32
	.word	$L32
	.word	$L32
	.word	$L32
	.word	$L32
	.word	$L32
	.word	$L32
	.word	$L32
	.word	$L32
	.word	$L32
	.word	$L32
	.word	$L32
	.word	$L32
	.word	$L32
	.word	$L32
	.word	$L32
	.word	$L32
	.word	$L32
	.word	$L32
	.word	$L32
	.word	$L32
	.word	$L32
	.word	$L32
	.word	$L32
	.word	$L25
	.section	.text.simulate_rdhwr
	.align	5
$L25:
	lw	$2,12($7)
	addiu	$3,$3,6
	sll	$3,$3,2
	addu	$4,$4,$3
	sw	$2,0($4)
	.set	noreorder
	.set	nomacro
	j	$31
	move	$2,$0
	.set	macro
	.set	reorder

	.align	5
$L24:
	lui	$2,%hi(cpu_data+24)
	lw	$2,%lo(cpu_data+24)($2)
	addiu	$2,$2,-66
	sltu	$2,$2,2
	beq	$2,$0,$L29
	addiu	$3,$3,6
	sll	$3,$3,2
	addu	$4,$4,$3
	li	$2,1			# 0x1
	sw	$2,0($4)
	.set	noreorder
	.set	nomacro
	j	$31
	move	$2,$0
	.set	macro
	.set	reorder

	.align	5
$L23:
#APP
 # 585 "arch/mips/kernel/traps.c" 1
	mfc0	$2, $9
	
 # 0 "" 2
#NO_APP
	addiu	$3,$3,6
	sll	$3,$3,2
	addu	$4,$4,$3
	sw	$2,0($4)
	.set	noreorder
	.set	nomacro
	j	$31
	move	$2,$0
	.set	macro
	.set	reorder

	.align	5
$L22:
	lui	$5,%hi(cpu_data)
	addiu	$5,$5,%lo(cpu_data)
	lbu	$2,55($5)
	lbu	$5,43($5)
	sltu	$6,$2,$5
	movz	$2,$5,$6
	addiu	$3,$3,6
	sll	$3,$3,2
	addu	$4,$4,$3
	sw	$2,0($4)
	.set	noreorder
	.set	nomacro
	j	$31
	move	$2,$0
	.set	macro
	.set	reorder

	.align	5
$L21:
	addiu	$3,$3,6
	sll	$3,$3,2
	addu	$4,$4,$3
	sw	$0,0($4)
	.set	noreorder
	.set	nomacro
	j	$31
	move	$2,$0
	.set	macro
	.set	reorder

	.align	5
$L29:
	addiu	$3,$3,6
	sll	$3,$3,2
	addu	$4,$4,$3
	li	$2,2			# 0x2
	sw	$2,0($4)
	.set	noreorder
	.set	nomacro
	j	$31
	move	$2,$0
	.set	macro
	.set	reorder

	.end	simulate_rdhwr
	.size	simulate_rdhwr, .-simulate_rdhwr
	.section	.text.unlikely.simulate_rdhwr
$LCOLDE5:
	.section	.text.simulate_rdhwr
$LHOTE5:
	.section	.init.text
	.align	2
$LCOLDB6:
$LHOTB6:
	.align	2
	.set	nomips16
	.ent	nol1parity
	.type	nol1parity, @function
nol1parity:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	lui	$2,%hi(l1parity)
	sw	$0,%lo(l1parity)($2)
	j	$31
	li	$2,1			# 0x1

	.set	macro
	.set	reorder
	.end	nol1parity
	.size	nol1parity, .-nol1parity
$LCOLDE6:
$LHOTE6:
	.align	2
$LCOLDB7:
$LHOTB7:
	.align	2
	.set	nomips16
	.ent	nol2parity
	.type	nol2parity, @function
nol2parity:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	lui	$2,%hi(l2parity)
	sw	$0,%lo(l2parity)($2)
	j	$31
	li	$2,1			# 0x1

	.set	macro
	.set	reorder
	.end	nol2parity
	.size	nol2parity, .-nol2parity
$LCOLDE7:
$LHOTE7:
	.section	.rodata.str1.4
	.align	2
$LC8:
	.ascii	"<6>Disabling ulri\012\000"
	.section	.init.text
	.align	2
$LCOLDB9:
$LHOTB9:
	.align	2
	.set	nomips16
	.ent	ulri_disable
	.type	ulri_disable, @function
ulri_disable:
	.frame	$sp,24,$31		# vars= 0, regs= 1/0, args= 16, gp= 0
	.mask	0x80000000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	addiu	$sp,$sp,-24
	sw	$31,20($sp)
	lui	$2,%hi(_printk)
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC8)
	jalr	$2
	addiu	$4,$4,%lo($LC8)

	li	$3,1			# 0x1
	lui	$2,%hi(noulri)
	sw	$3,%lo(noulri)($2)
	li	$2,1			# 0x1
	lw	$31,20($sp)
	j	$31
	addiu	$sp,$sp,24

	.set	macro
	.set	reorder
	.end	ulri_disable
	.size	ulri_disable, .-ulri_disable
$LCOLDE9:
$LHOTE9:
	.align	2
$LCOLDB10:
$LHOTB10:
	.align	2
	.set	nomips16
	.ent	set_rdhwr_noopt
	.type	set_rdhwr_noopt, @function
set_rdhwr_noopt:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	li	$3,1			# 0x1
	lui	$2,%hi(rdhwr_noopt)
	sw	$3,%lo(rdhwr_noopt)($2)
	j	$31
	li	$2,1			# 0x1

	.set	macro
	.set	reorder
	.end	set_rdhwr_noopt
	.size	set_rdhwr_noopt, .-set_rdhwr_noopt
$LCOLDE10:
$LHOTE10:
	.section	.rodata.str1.4
	.align	2
$LC11:
	.ascii	"Call Trace:\000"
	.align	2
$LC12:
	.ascii	"\012\000"
	.align	2
$LC13:
	.ascii	" (Bad stack address)\000"
	.align	2
$LC14:
	.ascii	"[<%p>] %pS\012\000"
	.align	2
$LC15:
	.ascii	"Call Trace:\012\000"
	.section	.text.unlikely.show_backtrace,"ax",@progbits
	.align	2
$LCOLDB16:
	.section	.text.show_backtrace,"ax",@progbits
$LHOTB16:
	.align	2
	.align	5
	.set	nomips16
	.ent	show_backtrace
	.type	show_backtrace, @function
show_backtrace:
	.frame	$sp,56,$31		# vars= 8, regs= 7/0, args= 16, gp= 0
	.mask	0x803f0000,-4
	.fmask	0x00000000,0
	addiu	$sp,$sp,-56
	sw	$31,52($sp)
	sw	$21,48($sp)
	sw	$20,44($sp)
	sw	$19,40($sp)
	sw	$18,36($sp)
	sw	$17,32($sp)
	sw	$16,28($sp)
	move	$18,$4
	lw	$2,140($5)
	sw	$2,16($sp)
	lw	$2,148($5)
	sw	$2,20($sp)
	lui	$2,%hi(raw_show_trace)
	lw	$2,%lo(raw_show_trace)($2)
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L40
	lw	$16,172($5)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	jal	__kernel_text_address
	move	$4,$16
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L41
	lui	$2,%hi(_printk)
	.set	macro
	.set	reorder

$L40:
	li	$2,-4			# 0xfffffffffffffffc
	lw	$17,16($sp)
	and	$17,$17,$2
	lui	$16,%hi(_printk)
	lw	$2,%lo(_printk)($16)
	lui	$4,%hi($LC11)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$4,$4,%lo($LC11)
	.set	macro
	.set	reorder

	lw	$2,%lo(_printk)($16)
	lui	$4,%hi($LC12)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$4,$4,%lo($LC12)
	.set	macro
	.set	reorder

	move	$19,$0
	move	$20,$16
	lui	$21,%hi($LC14)
	addiu	$21,$21,%lo($LC14)
	.align	5
$L42:
	addiu	$2,$17,3
	andi	$2,$2,0x3ffc
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L53
	lui	$2,%hi(_printk)
	.set	macro
	.set	reorder

$L46:
	addiu	$18,$17,4
	move	$2,$19
#APP
 # 100 "arch/mips/kernel/traps.c" 1
	1:	lw	$16, 0($17)				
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
	bne	$2,$0,$L50
	lui	$2,%hi(_printk)
	.set	macro
	.set	reorder

$L43:
	.set	noreorder
	.set	nomacro
	jal	__kernel_text_address
	move	$4,$16
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L51
	lw	$2,%lo(_printk)($20)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L42
	move	$17,$18
	.set	macro
	.set	reorder

	.align	5
$L51:
	move	$4,$21
	move	$5,$16
	.set	noreorder
	.set	nomacro
	jalr	$2
	move	$6,$16
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L42
	move	$17,$18
	.set	macro
	.set	reorder

	.align	5
$L50:
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC13)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$4,$4,%lo($LC13)
	.set	macro
	.set	reorder

	lui	$2,%hi(_printk)
$L53:
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC12)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$4,$4,%lo($LC12)
	.set	macro
	.set	reorder

	lw	$31,52($sp)
$L52:
	lw	$21,48($sp)
	lw	$20,44($sp)
	lw	$19,40($sp)
	lw	$18,36($sp)
	lw	$17,32($sp)
	lw	$16,28($sp)
	.set	noreorder
	.set	nomacro
	j	$31
	addiu	$sp,$sp,56
	.set	macro
	.set	reorder

	.align	5
$L41:
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC15)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$4,$4,%lo($LC15)
	.set	macro
	.set	reorder

	lui	$17,%hi(_printk)
	lui	$19,%hi($LC14)
	addiu	$19,$19,%lo($LC14)
	.align	5
$L48:
	lw	$2,%lo(_printk)($17)
	move	$4,$19
	move	$5,$16
	.set	noreorder
	.set	nomacro
	jalr	$2
	move	$6,$16
	.set	macro
	.set	reorder

	move	$4,$18
	addiu	$5,$sp,16
	move	$6,$16
	.set	noreorder
	.set	nomacro
	jal	unwind_stack
	addiu	$7,$sp,20
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L48
	move	$16,$2
	.set	macro
	.set	reorder

	lui	$2,%hi(_printk)
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC12)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$4,$4,%lo($LC12)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L52
	lw	$31,52($sp)
	.set	macro
	.set	reorder

	.end	show_backtrace
	.size	show_backtrace, .-show_backtrace
	.section	.text.unlikely.show_backtrace
$LCOLDE16:
	.section	.text.show_backtrace
$LHOTE16:
	.section	.rodata.str1.4
	.align	2
$LC17:
	.ascii	"Stack :\000"
	.align	2
$LC18:
	.ascii	"\012       \000"
	.align	2
$LC19:
	.ascii	" ...\000"
	.align	2
$LC20:
	.ascii	" %0*lx\000"
	.section	.text.unlikely.show_stacktrace,"ax",@progbits
	.align	2
$LCOLDB21:
	.section	.text.show_stacktrace,"ax",@progbits
$LHOTB21:
	.align	2
	.align	5
	.set	nomips16
	.ent	show_stacktrace
	.type	show_stacktrace, @function
show_stacktrace:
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
	move	$22,$4
	move	$20,$5
	lw	$16,140($5)
	lui	$2,%hi(_printk)
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC17)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$4,$4,%lo($LC17)
	.set	macro
	.set	reorder

	andi	$2,$16,0xfff
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L56
	move	$17,$0
	.set	macro
	.set	reorder

$L63:
	lui	$18,%hi(_printk)
	lui	$19,%hi($LC20)
	addiu	$19,$19,%lo($LC20)
	lui	$21,%hi($LC18)
	addiu	$21,$21,%lo($LC18)
	.align	5
$L65:
	move	$2,$0
$L70:
#APP
 # 160 "arch/mips/kernel/traps.c" 1
	1:	lw	$6, 0($16)				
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
	bne	$2,$0,$L66
	lui	$2,%hi(_printk)
	.set	macro
	.set	reorder

$L59:
	addiu	$16,$16,4
	lw	$2,%lo(_printk)($18)
	move	$4,$19
	.set	noreorder
	.set	nomacro
	jalr	$2
	li	$5,8			# 0x8
	.set	macro
	.set	reorder

	andi	$2,$16,0xfff
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L56
	addiu	$17,$17,1
	.set	macro
	.set	reorder

$L60:
	.set	noreorder
	.set	nomacro
	beq	$17,$0,$L65
	andi	$2,$17,0x7
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L67
	lw	$2,%lo(_printk)($18)
	.set	macro
	.set	reorder

	slt	$2,$17,40
$L68:
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L70
	move	$2,$0
	.set	macro
	.set	reorder

	lui	$2,%hi(_printk)
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC19)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$4,$4,%lo($LC19)
	.set	macro
	.set	reorder

$L56:
	lui	$2,%hi(_printk)
$L69:
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC12)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$4,$4,%lo($LC12)
	.set	macro
	.set	reorder

	move	$4,$22
	.set	noreorder
	.set	nomacro
	jal	show_backtrace
	move	$5,$20
	.set	macro
	.set	reorder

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
$L67:
	.set	noreorder
	.set	nomacro
	jalr	$2
	move	$4,$21
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L68
	slt	$2,$17,40
	.set	macro
	.set	reorder

	.align	5
$L66:
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC13)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$4,$4,%lo($LC13)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L69
	lui	$2,%hi(_printk)
	.set	macro
	.set	reorder

	.end	show_stacktrace
	.size	show_stacktrace, .-show_stacktrace
	.section	.text.unlikely.show_stacktrace
$LCOLDE21:
	.section	.text.show_stacktrace
$LHOTE21:
	.section	.text.unlikely.dump_stack,"ax",@progbits
	.align	2
$LCOLDB22:
$LHOTB22:
	.align	2
	.globl	dump_stack
	.set	nomips16
	.ent	dump_stack
	.type	dump_stack, @function
dump_stack:
	.frame	$sp,200,$31		# vars= 176, regs= 1/0, args= 16, gp= 0
	.mask	0x80000000,-4
	.fmask	0x00000000,0
	addiu	$sp,$sp,-200
	sw	$31,196($sp)
#APP
 # 28 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/stacktrace.h" 1
	.set push
	.set noat
	1: la $1, 1b
	sw $1, 188($sp)
	sw $29, 156($sp)
	sw $31, 164($sp)
	.set pop
	
 # 0 "" 2
#NO_APP
	lw	$4,0($28)
	.set	noreorder
	.set	nomacro
	jal	show_backtrace
	addiu	$5,$sp,16
	.set	macro
	.set	reorder

	lw	$31,196($sp)
	.set	noreorder
	.set	nomacro
	j	$31
	addiu	$sp,$sp,200
	.set	macro
	.set	reorder

	.end	dump_stack
	.size	dump_stack, .-dump_stack
$LCOLDE22:
$LHOTE22:
	.section	.rodata.str1.4
	.align	2
$LC23:
	.ascii	"Cpu %d\012\000"
	.align	2
$LC24:
	.ascii	"$%2d   :\000"
	.align	2
$LC25:
	.ascii	" %*s\000"
	.align	2
$LC26:
	.ascii	"\000"
	.align	2
$LC27:
	.ascii	"Hi    : %0*lx\012\000"
	.align	2
$LC28:
	.ascii	"Lo    : %0*lx\012\000"
	.align	2
$LC29:
	.ascii	"epc   : %0*lx %pS\012\000"
	.align	2
$LC30:
	.ascii	"    %s\012\000"
	.align	2
$LC31:
	.ascii	"ra    : %0*lx %pS\012\000"
	.align	2
$LC32:
	.ascii	"Status: %08x    \000"
	.align	2
$LC33:
	.ascii	"KUo \000"
	.align	2
$LC34:
	.ascii	"IEo \000"
	.align	2
$LC35:
	.ascii	"KUp \000"
	.align	2
$LC36:
	.ascii	"IEp \000"
	.align	2
$LC37:
	.ascii	"KUc \000"
	.align	2
$LC38:
	.ascii	"IEc \000"
	.align	2
$LC39:
	.ascii	"KX \000"
	.align	2
$LC40:
	.ascii	"SX \000"
	.align	2
$LC41:
	.ascii	"UX \000"
	.align	2
$LC42:
	.ascii	"USER \000"
	.align	2
$LC43:
	.ascii	"SUPERVISOR \000"
	.align	2
$LC44:
	.ascii	"KERNEL \000"
	.align	2
$LC45:
	.ascii	"BAD_MODE \000"
	.align	2
$LC46:
	.ascii	"ERL \000"
	.align	2
$LC47:
	.ascii	"EXL \000"
	.align	2
$LC48:
	.ascii	"IE \000"
	.align	2
$LC49:
	.ascii	"Cause : %08x\012\000"
	.align	2
$LC50:
	.ascii	"BadVA : %0*lx\012\000"
	.align	2
$LC51:
	.ascii	"PrId  : %08x (%s)\012\000"
	.section	.text.unlikely.__show_regs,"ax",@progbits
	.align	2
$LCOLDB52:
	.section	.text.__show_regs,"ax",@progbits
$LHOTB52:
	.align	2
	.align	5
	.set	nomips16
	.ent	__show_regs
	.type	__show_regs, @function
__show_regs:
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
	move	$22,$4
	lw	$2,168($4)
	sw	$2,16($sp)
	lui	$2,%hi(_printk)
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC23)
	addiu	$4,$4,%lo($LC23)
	.set	noreorder
	.set	nomacro
	jalr	$2
	move	$5,$0
	.set	macro
	.set	reorder

	addiu	$19,$22,24
	li	$18,1			# 0x1
	move	$16,$0
	lui	$17,%hi(_printk)
	lui	$23,%hi($LC24)
	addiu	$23,$23,%lo($LC24)
	lui	$fp,%hi($LC12)
	addiu	$fp,$fp,%lo($LC12)
	lui	$21,%hi($LC20)
	addiu	$21,$21,%lo($LC20)
	.align	5
$L78:
	andi	$2,$16,0x3
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L99
	move	$20,$16
	.set	macro
	.set	reorder

$L73:
	.set	noreorder
	.set	nomacro
	beq	$20,$0,$L100
	lw	$2,%lo(_printk)($17)
	.set	macro
	.set	reorder

$L74:
	addiu	$2,$16,-26
	sltu	$2,$2,2
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L101
	lw	$2,%lo(_printk)($17)
	.set	macro
	.set	reorder

$L76:
	lw	$2,%lo(_printk)($17)
	move	$4,$21
	li	$5,8			# 0x8
	.set	noreorder
	.set	nomacro
	jalr	$2
	lw	$6,0($19)
	.set	macro
	.set	reorder

	andi	$2,$18,0x3
$L116:
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L75
	lw	$2,%lo(_printk)($17)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	jalr	$2
	move	$4,$fp
	.set	macro
	.set	reorder

$L75:
	addiu	$16,$16,1
$L115:
	addiu	$18,$18,1
	li	$2,32			# 0x20
	.set	noreorder
	.set	nomacro
	bne	$16,$2,$L78
	addiu	$19,$19,4
	.set	macro
	.set	reorder

	lui	$17,%hi(_printk)
	lw	$2,%lo(_printk)($17)
	lui	$4,%hi($LC27)
	addiu	$4,$4,%lo($LC27)
	li	$5,8			# 0x8
	.set	noreorder
	.set	nomacro
	jalr	$2
	lw	$6,156($22)
	.set	macro
	.set	reorder

	lw	$2,%lo(_printk)($17)
	lui	$4,%hi($LC28)
	addiu	$4,$4,%lo($LC28)
	li	$5,8			# 0x8
	.set	noreorder
	.set	nomacro
	jalr	$2
	lw	$6,160($22)
	.set	macro
	.set	reorder

	lw	$7,172($22)
	lw	$2,%lo(_printk)($17)
	lui	$4,%hi($LC29)
	addiu	$4,$4,%lo($LC29)
	li	$5,8			# 0x8
	.set	noreorder
	.set	nomacro
	jalr	$2
	move	$6,$7
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	jal	print_tainted
	lw	$16,%lo(_printk)($17)
	.set	macro
	.set	reorder

	lui	$4,%hi($LC30)
	addiu	$4,$4,%lo($LC30)
	.set	noreorder
	.set	nomacro
	jalr	$16
	move	$5,$2
	.set	macro
	.set	reorder

	lw	$7,148($22)
	lw	$2,%lo(_printk)($17)
	lui	$4,%hi($LC31)
	addiu	$4,$4,%lo($LC31)
	li	$5,8			# 0x8
	.set	noreorder
	.set	nomacro
	jalr	$2
	move	$6,$7
	.set	macro
	.set	reorder

	lw	$2,%lo(_printk)($17)
	lui	$4,%hi($LC32)
	addiu	$4,$4,%lo($LC32)
	.set	noreorder
	.set	nomacro
	jalr	$2
	lw	$5,152($22)
	.set	macro
	.set	reorder

	lui	$2,%hi(cpu_data+28)
	lw	$3,%lo(cpu_data+28)($2)
	li	$2,1			# 0x1
	beq	$3,$2,$L102
$L79:
	lw	$2,152($22)
	andi	$2,$2,0x80
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L103
	lui	$2,%hi(_printk)
	.set	macro
	.set	reorder

	lw	$2,152($22)
$L117:
	andi	$2,$2,0x40
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L104
	lui	$2,%hi(_printk)
	.set	macro
	.set	reorder

	lw	$2,152($22)
$L119:
	andi	$2,$2,0x20
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L105
	lui	$2,%hi(_printk)
	.set	macro
	.set	reorder

	lw	$2,152($22)
$L118:
	andi	$2,$2,0x18
	li	$3,8			# 0x8
	.set	noreorder
	.set	nomacro
	beq	$2,$3,$L91
	li	$3,16			# 0x10
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	beq	$2,$3,$L92
	lui	$4,%hi($LC42)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L90
	lui	$2,%hi(_printk)
	.set	macro
	.set	reorder

	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC45)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$4,$4,%lo($LC45)
	.set	macro
	.set	reorder

	lw	$2,152($22)
$L120:
	andi	$2,$2,0x4
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L106
	lui	$2,%hi(_printk)
	.set	macro
	.set	reorder

	lw	$2,152($22)
$L122:
	andi	$2,$2,0x2
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L107
	lui	$2,%hi(_printk)
	.set	macro
	.set	reorder

	lw	$2,152($22)
$L121:
	andi	$2,$2,0x1
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L85
	lui	$2,%hi(_printk)
	.set	macro
	.set	reorder

	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC48)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$4,$4,%lo($LC48)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L114
	lui	$16,%hi(_printk)
	.set	macro
	.set	reorder

	.align	5
$L99:
	lw	$2,%lo(_printk)($17)
	move	$4,$23
	.set	noreorder
	.set	nomacro
	jalr	$2
	move	$5,$16
	.set	macro
	.set	reorder

	j	$L73
	.align	5
$L100:
	move	$4,$21
	li	$5,8			# 0x8
	.set	noreorder
	.set	nomacro
	jalr	$2
	move	$6,$0
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L115
	addiu	$16,$16,1
	.set	macro
	.set	reorder

	.align	5
$L101:
	lui	$3,%hi($LC25)
	addiu	$4,$3,%lo($LC25)
	li	$5,8			# 0x8
	lui	$6,%hi($LC26)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$6,$6,%lo($LC26)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L116
	andi	$2,$18,0x3
	.set	macro
	.set	reorder

$L102:
	lw	$2,152($22)
	andi	$2,$2,0x20
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L108
	lw	$2,%lo(_printk)($17)
	.set	macro
	.set	reorder

	lw	$2,152($22)
$L125:
	andi	$2,$2,0x10
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L109
	lui	$2,%hi(_printk)
	.set	macro
	.set	reorder

	lw	$2,152($22)
$L124:
	andi	$2,$2,0x8
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L110
	lui	$2,%hi(_printk)
	.set	macro
	.set	reorder

	lw	$2,152($22)
$L123:
	andi	$2,$2,0x4
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L111
	lui	$2,%hi(_printk)
	.set	macro
	.set	reorder

	lw	$2,152($22)
$L127:
	andi	$2,$2,0x2
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L112
	lui	$2,%hi(_printk)
	.set	macro
	.set	reorder

	lw	$2,152($22)
$L126:
	andi	$2,$2,0x1
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L113
	lui	$2,%hi(_printk)
	.set	macro
	.set	reorder

	.align	5
$L85:
	lui	$16,%hi(_printk)
$L114:
	lw	$2,%lo(_printk)($16)
	lui	$4,%hi($LC12)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$4,$4,%lo($LC12)
	.set	macro
	.set	reorder

	lw	$2,%lo(_printk)($16)
	lui	$4,%hi($LC49)
	addiu	$4,$4,%lo($LC49)
	.set	noreorder
	.set	nomacro
	jalr	$2
	lw	$5,16($sp)
	.set	macro
	.set	reorder

	lw	$3,16($sp)
	ext	$2,$3,2,5
	addiu	$2,$2,-1
	sltu	$2,$2,5
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L96
	lw	$2,%lo(_printk)($16)
	.set	macro
	.set	reorder

	lui	$4,%hi($LC50)
	addiu	$4,$4,%lo($LC50)
	li	$5,8			# 0x8
	.set	noreorder
	.set	nomacro
	jalr	$2
	lw	$6,164($22)
	.set	macro
	.set	reorder

$L96:
#APP
 # 315 "arch/mips/kernel/traps.c" 1
	mfc0	$5, $15
	
 # 0 "" 2
#NO_APP
	lui	$2,%hi(_printk)
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC51)
	addiu	$4,$4,%lo($LC51)
	lui	$3,%hi(__cpu_name)
	.set	noreorder
	.set	nomacro
	jalr	$2
	lw	$6,%lo(__cpu_name)($3)
	.set	macro
	.set	reorder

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

$L103:
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC39)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$4,$4,%lo($LC39)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L117
	lw	$2,152($22)
	.set	macro
	.set	reorder

$L105:
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC41)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$4,$4,%lo($LC41)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L118
	lw	$2,152($22)
	.set	macro
	.set	reorder

$L104:
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC40)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$4,$4,%lo($LC40)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L119
	lw	$2,152($22)
	.set	macro
	.set	reorder

$L90:
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC44)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$4,$4,%lo($LC44)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L120
	lw	$2,152($22)
	.set	macro
	.set	reorder

$L92:
	lui	$2,%hi(_printk)
	lw	$2,%lo(_printk)($2)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$4,$4,%lo($LC42)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L120
	lw	$2,152($22)
	.set	macro
	.set	reorder

$L107:
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC47)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$4,$4,%lo($LC47)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L121
	lw	$2,152($22)
	.set	macro
	.set	reorder

$L106:
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC46)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$4,$4,%lo($LC46)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L122
	lw	$2,152($22)
	.set	macro
	.set	reorder

$L91:
	lui	$2,%hi(_printk)
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC43)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$4,$4,%lo($LC43)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L120
	lw	$2,152($22)
	.set	macro
	.set	reorder

$L110:
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC35)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$4,$4,%lo($LC35)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L123
	lw	$2,152($22)
	.set	macro
	.set	reorder

$L109:
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC34)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$4,$4,%lo($LC34)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L124
	lw	$2,152($22)
	.set	macro
	.set	reorder

$L108:
	lui	$4,%hi($LC33)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$4,$4,%lo($LC33)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L125
	lw	$2,152($22)
	.set	macro
	.set	reorder

$L113:
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC38)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$4,$4,%lo($LC38)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L114
	lui	$16,%hi(_printk)
	.set	macro
	.set	reorder

$L112:
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC37)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$4,$4,%lo($LC37)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L126
	lw	$2,152($22)
	.set	macro
	.set	reorder

$L111:
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC36)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$4,$4,%lo($LC36)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L127
	lw	$2,152($22)
	.set	macro
	.set	reorder

	.end	__show_regs
	.size	__show_regs, .-__show_regs
	.section	.text.unlikely.__show_regs
$LCOLDE52:
	.section	.text.__show_regs
$LHOTE52:
	.section	.text.unlikely.show_stack,"ax",@progbits
	.align	2
$LCOLDB53:
	.section	.text.show_stack,"ax",@progbits
$LHOTB53:
	.align	2
	.align	5
	.globl	show_stack
	.set	nomips16
	.ent	show_stack
	.type	show_stack, @function
show_stack:
	.frame	$sp,200,$31		# vars= 176, regs= 1/0, args= 16, gp= 0
	.mask	0x80000000,-4
	.fmask	0x00000000,0
	addiu	$sp,$sp,-200
	.set	noreorder
	.set	nomacro
	beq	$5,$0,$L129
	sw	$31,196($sp)
	.set	macro
	.set	reorder

	sw	$5,156($sp)
	sw	$0,164($sp)
	sw	$0,188($sp)
$L130:
	.set	noreorder
	.set	nomacro
	jal	show_stacktrace
	addiu	$5,$sp,16
	.set	macro
	.set	reorder

	lw	$31,196($sp)
	.set	noreorder
	.set	nomacro
	j	$31
	addiu	$sp,$sp,200
	.set	macro
	.set	reorder

	.align	5
$L129:
	beq	$4,$0,$L131
	lw	$2,0($28)
	beq	$4,$2,$L131
	lw	$2,560($4)
	sw	$2,156($sp)
	sw	$0,164($sp)
	lw	$2,568($4)
	.set	noreorder
	.set	nomacro
	j	$L130
	sw	$2,188($sp)
	.set	macro
	.set	reorder

	.align	5
$L131:
#APP
 # 28 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/stacktrace.h" 1
	.set push
	.set noat
	1: la $1, 1b
	sw $1, 188($sp)
	sw $29, 156($sp)
	sw $31, 164($sp)
	.set pop
	
 # 0 "" 2
#NO_APP
	j	$L130
	.end	show_stack
	.size	show_stack, .-show_stack
	.section	.text.unlikely.show_stack
$LCOLDE53:
	.section	.text.show_stack
$LHOTE53:
	.section	.text.unlikely.show_regs,"ax",@progbits
	.align	2
$LCOLDB54:
	.section	.text.show_regs,"ax",@progbits
$LHOTB54:
	.align	2
	.align	5
	.globl	show_regs
	.set	nomips16
	.ent	show_regs
	.type	show_regs, @function
show_regs:
	.frame	$sp,24,$31		# vars= 0, regs= 1/0, args= 16, gp= 0
	.mask	0x80000000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	addiu	$sp,$sp,-24
	sw	$31,20($sp)
	jal	__show_regs
	nop

	lw	$31,20($sp)
	j	$31
	addiu	$sp,$sp,24

	.set	macro
	.set	reorder
	.end	show_regs
	.size	show_regs, .-show_regs
	.section	.text.unlikely.show_regs
$LCOLDE54:
	.section	.text.show_regs
$LHOTE54:
	.section	.rodata.str1.4
	.align	2
$LC55:
	.ascii	"Process %s (pid: %d, threadinfo=%p, task=%p, tls=%0*lx)\012"
	.ascii	"\000"
	.align	2
$LC56:
	.ascii	"*HwTLS: %0*lx\012\000"
	.section	.text.unlikely.show_registers,"ax",@progbits
	.align	2
$LCOLDB57:
	.section	.text.show_registers,"ax",@progbits
$LHOTB57:
	.align	2
	.align	5
	.globl	show_registers
	.set	nomips16
	.ent	show_registers
	.type	show_registers, @function
show_registers:
	.frame	$sp,40,$31		# vars= 0, regs= 2/0, args= 32, gp= 0
	.mask	0x80010000,-4
	.fmask	0x00000000,0
	addiu	$sp,$sp,-40
	sw	$31,36($sp)
	sw	$16,32($sp)
	.set	noreorder
	.set	nomacro
	jal	__show_regs
	move	$16,$4
	.set	macro
	.set	reorder

	jal	print_modules
	move	$7,$28
	lw	$5,0($28)
	lw	$6,208($5)
	sw	$5,16($sp)
	li	$2,8			# 0x8
	sw	$2,20($sp)
	lw	$2,12($28)
	sw	$2,24($sp)
	lui	$2,%hi(_printk)
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC55)
	addiu	$4,$4,%lo($LC55)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$5,$5,492
	.set	macro
	.set	reorder

	lui	$2,%hi(cpu_data+8)
	lw	$2,%lo(cpu_data+8)($2)
	ext	$2,$2,21,1
	beq	$2,$0,$L134
#APP
 # 339 "arch/mips/kernel/traps.c" 1
	.set	mips32
	mfc0	$6, $4, 2
	.set	mips0
	
 # 0 "" 2
#NO_APP
	lw	$2,12($28)
	.set	noreorder
	.set	nomacro
	beq	$2,$6,$L134
	lui	$2,%hi(_printk)
	.set	macro
	.set	reorder

	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC56)
	addiu	$4,$4,%lo($LC56)
	.set	noreorder
	.set	nomacro
	jalr	$2
	li	$5,8			# 0x8
	.set	macro
	.set	reorder

$L134:
	lw	$4,0($28)
	.set	noreorder
	.set	nomacro
	jal	show_stacktrace
	move	$5,$16
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	jal	show_code
	lw	$4,172($16)
	.set	macro
	.set	reorder

	lui	$2,%hi(_printk)
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC12)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$4,$4,%lo($LC12)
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

	.end	show_registers
	.size	show_registers, .-show_registers
	.section	.text.unlikely.show_registers
$LCOLDE57:
	.section	.text.show_registers
$LHOTE57:
	.section	.rodata.str1.4
	.align	2
$LC58:
	.ascii	"%s[#%d]:\012\000"
	.align	2
$LC59:
	.ascii	"Fatal exception in interrupt\000"
	.align	2
$LC60:
	.ascii	"<0>Fatal exception: panic in 5 seconds\012\000"
	.align	2
$LC61:
	.ascii	"Fatal exception\000"
	.section	.text.unlikely.die,"ax",@progbits
	.align	2
$LCOLDB62:
	.section	.text.die,"ax",@progbits
$LHOTB62:
	.align	2
	.align	5
	.globl	die
	.set	nomips16
	.ent	die
	.type	die, @function
die:
	.frame	$sp,32,$31		# vars= 0, regs= 3/0, args= 16, gp= 0
	.mask	0x80030000,-4
	.fmask	0x00000000,0
	addiu	$sp,$sp,-32
	sw	$31,28($sp)
	sw	$17,24($sp)
	sw	$16,20($sp)
	move	$16,$4
	lui	$2,%hi(console_printk)
	lw	$2,%lo(console_printk)($2)
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L136
	move	$17,$5
	.set	macro
	.set	reorder

	li	$3,15			# 0xf
	lui	$2,%hi(console_printk)
	sw	$3,%lo(console_printk)($2)
$L136:
#APP
 # 102 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/irqflags.h" 1
	raw_local_irq_disable
 # 0 "" 2
#NO_APP
	.set	noreorder
	.set	nomacro
	jal	bust_spinlocks
	li	$4,1			# 0x1
	.set	macro
	.set	reorder

	lui	$2,%hi(_printk)
	lw	$2,%lo(_printk)($2)
	lui	$3,%hi(die_counter.17185)
	lw	$6,%lo(die_counter.17185)($3)
	addiu	$6,$6,1
	sw	$6,%lo(die_counter.17185)($3)
	lui	$4,%hi($LC58)
	addiu	$4,$4,%lo($LC58)
	.set	noreorder
	.set	nomacro
	jalr	$2
	move	$5,$16
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	jal	show_registers
	move	$4,$17
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	jal	add_taint
	li	$4,7			# 0x7
	.set	macro
	.set	reorder

#APP
 # 52 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/irqflags.h" 1
	raw_local_irq_enable
 # 0 "" 2
#NO_APP
	lw	$3,20($28)
	li	$2,268369920			# 0xfff0000
	ori	$2,$2,0xff00
	and	$2,$3,$2
	bne	$2,$0,$L139
$L137:
	lui	$2,%hi(panic_on_oops)
	lw	$2,%lo(panic_on_oops)($2)
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L140
	lui	$2,%hi(_printk)
	.set	macro
	.set	reorder

$L138:
	.set	noreorder
	.set	nomacro
	jal	do_exit
	li	$4,11			# 0xb
	.set	macro
	.set	reorder

$L139:
	lui	$4,%hi($LC59)
	.set	noreorder
	.set	nomacro
	jal	panic
	addiu	$4,$4,%lo($LC59)
	.set	macro
	.set	reorder

$L140:
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC60)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$4,$4,%lo($LC60)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	jal	msleep
	li	$4,5000			# 0x1388
	.set	macro
	.set	reorder

	lui	$4,%hi($LC61)
	.set	noreorder
	.set	nomacro
	jal	panic
	addiu	$4,$4,%lo($LC61)
	.set	macro
	.set	reorder

	.end	die
	.size	die, .-die
	.section	.text.unlikely.die
$LCOLDE62:
	.section	.text.die
$LHOTE62:
	.section	.rodata.str1.4
	.align	2
$LC63:
	.ascii	"%s instruction in kernel code\000"
	.align	2
$LC64:
	.ascii	"Kernel bug detected\000"
	.align	2
$LC65:
	.ascii	"Math emu break/trap\000"
	.section	.text.unlikely.do_trap_or_bp,"ax",@progbits
	.align	2
$LCOLDB66:
	.section	.text.do_trap_or_bp,"ax",@progbits
$LHOTB66:
	.align	2
	.align	5
	.set	nomips16
	.ent	do_trap_or_bp
	.type	do_trap_or_bp, @function
do_trap_or_bp:
	.frame	$sp,208,$31		# vars= 168, regs= 4/0, args= 24, gp= 0
	.mask	0x80070000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	addiu	$sp,$sp,-208
	sw	$31,204($sp)
	sw	$18,200($sp)
	sw	$17,196($sp)
	sw	$16,192($sp)
	move	$17,$4
	move	$16,$5
	move	$18,$6
	sw	$0,16($sp)
	sw	$0,20($sp)
	li	$4,3			# 0x3
	move	$5,$6
	move	$6,$17
	jal	notify_die
	move	$7,$16

	li	$3,32769			# 0x8001
	beq	$2,$3,$L141
	li	$2,512			# 0x200

	beq	$16,$2,$L145
	sltu	$2,$16,513

	bne	$2,$0,$L155
	addiu	$2,$16,-6

$L147:
	li	$2,514			# 0x202
	beq	$16,$2,$L156
	addiu	$4,$sp,152

$L163:
	li	$5,40			# 0x28
	lui	$6,%hi($LC63)
	addiu	$6,$6,%lo($LC63)
	jal	scnprintf
	move	$7,$18

	lw	$3,152($17)
	andi	$3,$3,0x18
	li	$2,16			# 0x10
	bne	$3,$2,$L157
	addiu	$4,$sp,152

$L152:
	li	$4,5			# 0x5
	jal	force_sig
	lw	$5,0($28)

$L141:
	lw	$31,204($sp)
$L162:
	lw	$18,200($sp)
	lw	$17,196($sp)
	lw	$16,192($sp)
	j	$31
	addiu	$sp,$sp,208

	.align	5
$L155:
	sltu	$2,$2,2
	beq	$2,$0,$L163
	addiu	$4,$sp,152

	li	$5,40			# 0x28
	lui	$6,%hi($LC63)
	addiu	$6,$6,%lo($LC63)
	jal	scnprintf
	move	$7,$18

	lw	$3,152($17)
	andi	$3,$3,0x18
	li	$2,16			# 0x10
	bne	$3,$2,$L158
	addiu	$4,$sp,152

$L148:
	li	$2,7			# 0x7
	beq	$16,$2,$L159
	li	$2,196608			# 0x30000

$L153:
	li	$2,196608			# 0x30000
	addiu	$2,$2,2
$L149:
	sw	$2,28($sp)
	li	$2,8			# 0x8
	sw	$2,24($sp)
	sw	$0,32($sp)
	lw	$2,172($17)
	sw	$2,36($sp)
	li	$4,8			# 0x8
	addiu	$5,$sp,24
	jal	force_sig_info
	lw	$6,0($28)

	j	$L162
	lw	$31,204($sp)

	.align	5
$L156:
	jal	do_dsemulret
	move	$4,$17

	bne	$2,$0,$L141
	li	$2,16			# 0x10

	lw	$3,152($17)
	andi	$3,$3,0x18
	bne	$3,$2,$L160
	lui	$4,%hi($LC65)

$L151:
	li	$4,5			# 0x5
	jal	force_sig
	lw	$5,0($28)

	j	$L162
	lw	$31,204($sp)

	.align	5
$L145:
	lw	$3,152($17)
	andi	$3,$3,0x18
	li	$2,16			# 0x10
	bne	$3,$2,$L161
	lui	$4,%hi($LC64)

$L150:
	li	$4,5			# 0x5
	jal	force_sig
	lw	$5,0($28)

	j	$L162
	lw	$31,204($sp)

	.align	5
$L159:
	j	$L149
	addiu	$2,$2,1

$L161:
	addiu	$4,$4,%lo($LC64)
	jal	die
	move	$5,$17

$L157:
	jal	die
	move	$5,$17

$L158:
	jal	die
	move	$5,$17

$L160:
	addiu	$4,$4,%lo($LC65)
	jal	die
	move	$5,$17

	.set	macro
	.set	reorder
	.end	do_trap_or_bp
	.size	do_trap_or_bp, .-do_trap_or_bp
	.section	.text.unlikely.do_trap_or_bp
$LCOLDE66:
	.section	.text.do_trap_or_bp
$LHOTE66:
	.section	.rodata.str1.4
	.align	2
$LC67:
	.ascii	"Data\000"
	.align	2
$LC68:
	.ascii	"Instruction\000"
	.align	2
$LC69:
	.ascii	"<3>[%s]\012\000"
	.align	2
$LC70:
	.ascii	"<3>[%s] mips16_epc=0x%x %sopcode=0x%x op_size=%d\012\000"
	.align	2
$LC71:
	.ascii	"extended_\000"
	.align	2
$LC72:
	.ascii	"<1>%s bus error, epc == %0*lx, ra == %0*lx\012\000"
	.align	2
$LC73:
	.ascii	"bus error\000"
	.align	2
$LC74:
	.ascii	"Oops\000"
	.section	.text.unlikely.do_be,"ax",@progbits
	.align	2
$LCOLDB75:
	.section	.text.do_be,"ax",@progbits
$LHOTB75:
	.align	2
	.align	5
	.globl	do_be
	.set	nomips16
	.ent	do_be
	.type	do_be, @function
do_be:
	.frame	$sp,64,$31		# vars= 16, regs= 5/0, args= 24, gp= 0
	.mask	0x800f0000,-4
	.fmask	0x00000000,0
	addiu	$sp,$sp,-64
	sw	$31,60($sp)
	sw	$19,56($sp)
	sw	$18,52($sp)
	sw	$17,48($sp)
	sw	$16,44($sp)
	lw	$2,168($4)
	andi	$18,$2,0x4
	.set	noreorder
	.set	nomacro
	beq	$18,$0,$L178
	move	$16,$4
	.set	macro
	.set	reorder

	lw	$4,152($4)
	andi	$4,$4,0x18
	li	$3,16			# 0x10
	.set	noreorder
	.set	nomacro
	beq	$4,$3,$L179
	move	$17,$0
	.set	macro
	.set	reorder

	bltz	$2,$L166
	lw	$19,172($16)
$L167:
	lui	$4,%hi(__start___dbe_table)
	addiu	$4,$4,%lo(__start___dbe_table)
	lui	$5,%hi(__stop___dbe_table-8)
	addiu	$5,$5,%lo(__stop___dbe_table-8)
	.set	noreorder
	.set	nomacro
	jal	search_extable
	move	$6,$19
	.set	macro
	.set	reorder

	move	$17,$2
	.set	noreorder
	.set	nomacro
	bne	$17,$0,$L165
	li	$2,1			# 0x1
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	jal	search_module_dbetables
	move	$4,$19
	.set	macro
	.set	reorder

	move	$17,$2
	li	$2,2			# 0x2
	li	$3,1			# 0x1
	.set	noreorder
	.set	nomacro
	j	$L165
	movn	$2,$3,$17
	.set	macro
	.set	reorder

	.align	5
$L178:
	move	$17,$0
	li	$2,2			# 0x2
$L165:
	lui	$3,%hi(board_be_handler)
	lw	$3,%lo(board_be_handler)($3)
	.set	noreorder
	.set	nomacro
	beq	$3,$0,$L170
	move	$4,$16
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	jalr	$3
	sltu	$5,$0,$17
	.set	macro
	.set	reorder

$L170:
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L186
	lw	$31,60($sp)
	.set	macro
	.set	reorder

	li	$3,1			# 0x1
	.set	noreorder
	.set	nomacro
	beq	$2,$3,$L183
	lui	$2,%hi(_printk)
	.set	macro
	.set	reorder

$L187:
	.set	noreorder
	.set	nomacro
	beq	$18,$0,$L182
	lw	$2,%lo(_printk)($2)
	.set	macro
	.set	reorder

	lui	$5,%hi($LC67)
	addiu	$5,$5,%lo($LC67)
$L174:
	lw	$7,172($16)
	li	$3,8			# 0x8
	sw	$3,16($sp)
	lw	$3,148($16)
	sw	$3,20($sp)
	lui	$4,%hi($LC72)
	addiu	$4,$4,%lo($LC72)
	.set	noreorder
	.set	nomacro
	jalr	$2
	li	$6,8			# 0x8
	.set	macro
	.set	reorder

	sw	$0,16($sp)
	sw	$0,20($sp)
	li	$4,1			# 0x1
	lui	$5,%hi($LC73)
	addiu	$5,$5,%lo($LC73)
	move	$6,$16
	.set	noreorder
	.set	nomacro
	jal	notify_die
	li	$7,10			# 0xa
	.set	macro
	.set	reorder

	li	$3,32769			# 0x8001
	.set	noreorder
	.set	nomacro
	beq	$2,$3,$L164
	li	$2,16			# 0x10
	.set	macro
	.set	reorder

	lw	$3,152($16)
	andi	$3,$3,0x18
	.set	noreorder
	.set	nomacro
	bne	$3,$2,$L184
	lui	$4,%hi($LC74)
	.set	macro
	.set	reorder

$L175:
	li	$4,10			# 0xa
	.set	noreorder
	.set	nomacro
	jal	force_sig
	lw	$5,0($28)
	.set	macro
	.set	reorder

$L164:
	lw	$31,60($sp)
$L186:
	lw	$19,56($sp)
	lw	$18,52($sp)
	lw	$17,48($sp)
	lw	$16,44($sp)
	.set	noreorder
	.set	nomacro
	j	$31
	addiu	$sp,$sp,64
	.set	macro
	.set	reorder

	.align	5
$L183:
	beq	$17,$0,$L187
	lw	$2,4($17)
	.set	noreorder
	.set	nomacro
	j	$L164
	sw	$2,172($16)
	.set	macro
	.set	reorder

	.align	5
$L182:
	lui	$5,%hi($LC68)
	.set	noreorder
	.set	nomacro
	j	$L174
	addiu	$5,$5,%lo($LC68)
	.set	macro
	.set	reorder

	.align	5
$L179:
	.set	noreorder
	.set	nomacro
	j	$L165
	li	$2,2			# 0x2
	.set	macro
	.set	reorder

	.align	5
$L166:
	lw	$19,172($16)
	andi	$2,$19,0x1
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L167
	addiu	$19,$19,4
	.set	macro
	.set	reorder

	lui	$17,%hi(_printk)
	lw	$2,%lo(_printk)($17)
	lui	$4,%hi($LC69)
	addiu	$4,$4,%lo($LC69)
	lui	$5,%hi(__func__.16304)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$5,$5,%lo(__func__.16304)
	.set	macro
	.set	reorder

	lw	$19,172($16)
	li	$6,-2			# 0xfffffffffffffffe
	and	$6,$19,$6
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
	sh	$3,24($sp)
	li	$3,-134217728			# 0xfffffffff8000000
	lw	$4,24($sp)
	and	$3,$4,$3
	li	$4,-268435456			# 0xfffffffff0000000
	.set	noreorder
	.set	nomacro
	beq	$3,$4,$L185
	lw	$2,%lo(_printk)($17)
	.set	macro
	.set	reorder

$L169:
	lw	$4,24($sp)
	srl	$5,$4,27
	li	$4,402653184			# 0x18000000
	.set	noreorder
	.set	nomacro
	beq	$3,$4,$L176
	li	$3,2			# 0x2
	.set	macro
	.set	reorder

	sw	$5,16($sp)
	sw	$3,20($sp)
	lui	$4,%hi($LC70)
	addiu	$4,$4,%lo($LC70)
	lui	$5,%hi(__func__.16262)
	addiu	$5,$5,%lo(__func__.16262)
	lui	$7,%hi($LC26)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$7,$7,%lo($LC26)
	.set	macro
	.set	reorder

	li	$2,2			# 0x2
$L177:
	.set	noreorder
	.set	nomacro
	j	$L167
	addu	$19,$2,$19
	.set	macro
	.set	reorder

$L185:
	lw	$3,24($sp)
	srl	$3,$3,27
	sw	$3,16($sp)
	li	$3,4			# 0x4
	sw	$3,20($sp)
	lui	$4,%hi($LC70)
	addiu	$4,$4,%lo($LC70)
	lui	$5,%hi(__func__.16262)
	addiu	$5,$5,%lo(__func__.16262)
	lui	$7,%hi($LC71)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$7,$7,%lo($LC71)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L177
	li	$2,4			# 0x4
	.set	macro
	.set	reorder

$L176:
	sw	$5,16($sp)
	li	$3,4			# 0x4
	sw	$3,20($sp)
	lui	$4,%hi($LC70)
	addiu	$4,$4,%lo($LC70)
	lui	$5,%hi(__func__.16262)
	addiu	$5,$5,%lo(__func__.16262)
	lui	$7,%hi($LC26)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$7,$7,%lo($LC26)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L177
	li	$2,4			# 0x4
	.set	macro
	.set	reorder

$L184:
	addiu	$4,$4,%lo($LC74)
	.set	noreorder
	.set	nomacro
	jal	die
	move	$5,$16
	.set	macro
	.set	reorder

	.end	do_be
	.size	do_be, .-do_be
	.section	.text.unlikely.do_be
$LCOLDE75:
	.section	.text.do_be
$LHOTE75:
	.section	.rodata.str1.4
	.align	2
$LC76:
	.ascii	"Integer overflow\000"
	.section	.text.unlikely.do_ov,"ax",@progbits
	.align	2
$LCOLDB77:
	.section	.text.do_ov,"ax",@progbits
$LHOTB77:
	.align	2
	.align	5
	.globl	do_ov
	.set	nomips16
	.ent	do_ov
	.type	do_ov, @function
do_ov:
	.frame	$sp,152,$31		# vars= 128, regs= 1/0, args= 16, gp= 0
	.mask	0x80000000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	addiu	$sp,$sp,-152
	sw	$31,148($sp)
	lw	$3,152($4)
	andi	$3,$3,0x18
	li	$2,16			# 0x10
	bne	$3,$2,$L190
	move	$5,$4

$L189:
	li	$2,196608			# 0x30000
	addiu	$2,$2,2
	sw	$2,20($sp)
	li	$2,8			# 0x8
	sw	$2,16($sp)
	sw	$0,24($sp)
	lw	$2,172($4)
	sw	$2,28($sp)
	li	$4,8			# 0x8
	addiu	$5,$sp,16
	jal	force_sig_info
	lw	$6,0($28)

	lw	$31,148($sp)
	j	$31
	addiu	$sp,$sp,152

$L190:
	lui	$4,%hi($LC76)
	jal	die
	addiu	$4,$4,%lo($LC76)

	.set	macro
	.set	reorder
	.end	do_ov
	.size	do_ov, .-do_ov
	.section	.text.unlikely.do_ov
$LCOLDE77:
	.section	.text.do_ov
$LHOTE77:
	.section	.rodata.str1.4
	.align	2
$LC78:
	.ascii	"FP exception\000"
	.align	2
$LC79:
	.ascii	"FP exception in kernel code\000"
	.section	.text.unlikely.do_fpe,"ax",@progbits
	.align	2
$LCOLDB80:
	.section	.text.do_fpe,"ax",@progbits
$LHOTB80:
	.align	2
	.align	5
	.globl	do_fpe
	.set	nomips16
	.ent	do_fpe
	.type	do_fpe, @function
do_fpe:
	.frame	$sp,168,$31		# vars= 128, regs= 3/0, args= 24, gp= 0
	.mask	0x80030000,-4
	.fmask	0x00000000,0
	addiu	$sp,$sp,-168
	sw	$31,164($sp)
	sw	$17,160($sp)
	sw	$16,156($sp)
	move	$16,$4
	move	$17,$5
	sw	$0,16($sp)
	sw	$0,20($sp)
	li	$4,2			# 0x2
	lui	$5,%hi($LC78)
	addiu	$5,$5,%lo($LC78)
	move	$6,$16
	.set	noreorder
	.set	nomacro
	jal	notify_die
	li	$7,8			# 0x8
	.set	macro
	.set	reorder

	li	$3,32769			# 0x8001
	.set	noreorder
	.set	nomacro
	beq	$2,$3,$L191
	li	$2,16			# 0x10
	.set	macro
	.set	reorder

	lw	$3,152($16)
	andi	$3,$3,0x18
	.set	noreorder
	.set	nomacro
	bne	$3,$2,$L203
	lui	$4,%hi($LC79)
	.set	macro
	.set	reorder

$L193:
	ext	$2,$17,17,1
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L204
	lui	$2,%hi(cpu_data+8)
	.set	macro
	.set	reorder

$L194:
	ext	$2,$17,16,1
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L197
	andi	$2,$17,0x8000
	.set	macro
	.set	reorder

	li	$2,196608			# 0x30000
	addiu	$2,$2,7
	sw	$2,28($sp)
$L198:
	li	$2,8			# 0x8
	sw	$2,24($sp)
	sw	$0,32($sp)
	lw	$2,172($16)
	sw	$2,36($sp)
	li	$4,8			# 0x8
	addiu	$5,$sp,24
	.set	noreorder
	.set	nomacro
	jal	force_sig_info
	lw	$6,0($28)
	.set	macro
	.set	reorder

$L191:
	lw	$31,164($sp)
$L209:
	lw	$17,160($sp)
	lw	$16,156($sp)
	.set	noreorder
	.set	nomacro
	j	$31
	addiu	$sp,$sp,168
	.set	macro
	.set	reorder

	.align	5
$L204:
	lw	$2,%lo(cpu_data+8)($2)
	andi	$2,$2,0x20
	beq	$2,$0,$L195
	lw	$3,8($28)
	ext	$3,$3,16,1
	bne	$3,$0,$L205
$L195:
	lw	$5,0($28)
$L210:
	move	$4,$16
	addiu	$5,$5,576
	.set	noreorder
	.set	nomacro
	jal	fpu_emulator_cop1Handler
	li	$6,1			# 0x1
	.set	macro
	.set	reorder

	lw	$3,0($28)
	lw	$5,832($3)
	li	$4,-262144			# 0xfffffffffffc0000
	addiu	$4,$4,4095
	and	$4,$5,$4
	sw	$4,832($3)
	lui	$3,%hi(cpu_data+8)
	lw	$3,%lo(cpu_data+8)($3)
	andi	$3,$3,0x20
	.set	noreorder
	.set	nomacro
	beq	$3,$0,$L196
	move	$16,$2
	.set	macro
	.set	reorder

	lw	$3,8($28)
	ext	$3,$3,16,1
	beq	$3,$0,$L206
$L196:
	.set	noreorder
	.set	nomacro
	beq	$16,$0,$L191
	move	$4,$16
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	jal	force_sig
	lw	$5,0($28)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L209
	lw	$31,164($sp)
	.set	macro
	.set	reorder

	.align	5
$L197:
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L207
	li	$2,196608			# 0x30000
	.set	macro
	.set	reorder

$L199:
	andi	$2,$17,0x4000
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L200
	andi	$2,$17,0x2000
	.set	macro
	.set	reorder

	li	$2,196608			# 0x30000
	addiu	$2,$2,4
	.set	noreorder
	.set	nomacro
	j	$L198
	sw	$2,28($sp)
	.set	macro
	.set	reorder

	.align	5
$L205:
	.set	noreorder
	.set	nomacro
	jal	_save_fp
	lw	$4,0($28)
	.set	macro
	.set	reorder

	lw	$3,0($28)
	lw	$4,4($3)
	lw	$5,16328($4)
	li	$3,-536936448			# 0xffffffffdfff0000
	ori	$3,$3,0xffff
	and	$5,$5,$3
	sw	$5,16328($4)
#APP
 # 146 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bitops.h" 1
	1:	ll	$4, 8($28)			# clear_bit	
	ins    $4, $0, 16, 1				
	sc	$4, 8($28)					
	beqz	$4, 2f					
	.subsection 2					
2:	b	1b					
	.previous					

 # 0 "" 2
 # 1533 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsregs.h" 1
	mfc0	$2, $12
	
 # 0 "" 2
#NO_APP
	and	$3,$2,$3
#APP
 # 1533 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsregs.h" 1
	mtc0	$3, $12
	
 # 0 "" 2
 # 259 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/hazards.h" 1
	disable_fpu_hazard
 # 0 "" 2
#NO_APP
	.set	noreorder
	.set	nomacro
	j	$L210
	lw	$5,0($28)
	.set	macro
	.set	reorder

	.align	5
$L207:
	addiu	$2,$2,3
	.set	noreorder
	.set	nomacro
	j	$L198
	sw	$2,28($sp)
	.set	macro
	.set	reorder

	.align	5
$L206:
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

	j	$L196
	.align	5
$L200:
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L208
	li	$2,196608			# 0x30000
	.set	macro
	.set	reorder

$L201:
	andi	$17,$17,0x1000
	.set	noreorder
	.set	nomacro
	beq	$17,$0,$L202
	li	$2,196608			# 0x30000
	.set	macro
	.set	reorder

	addiu	$2,$2,6
	.set	noreorder
	.set	nomacro
	j	$L198
	sw	$2,28($sp)
	.set	macro
	.set	reorder

	.align	5
$L208:
	addiu	$2,$2,5
	.set	noreorder
	.set	nomacro
	j	$L198
	sw	$2,28($sp)
	.set	macro
	.set	reorder

	.align	5
$L202:
	.set	noreorder
	.set	nomacro
	j	$L198
	sw	$2,28($sp)
	.set	macro
	.set	reorder

$L203:
	addiu	$4,$4,%lo($LC79)
	.set	noreorder
	.set	nomacro
	jal	die
	move	$5,$16
	.set	macro
	.set	reorder

	.end	do_fpe
	.size	do_fpe, .-do_fpe
	.section	.text.unlikely.do_fpe
$LCOLDE80:
	.section	.text.do_fpe
$LHOTE80:
	.section	.rodata.str1.4
	.align	2
$LC81:
	.ascii	"Break\000"
	.section	.text.unlikely.do_bp,"ax",@progbits
	.align	2
$LCOLDB82:
	.section	.text.do_bp,"ax",@progbits
$LHOTB82:
	.align	2
	.align	5
	.globl	do_bp
	.set	nomips16
	.ent	do_bp
	.type	do_bp, @function
do_bp:
	.frame	$sp,56,$31		# vars= 16, regs= 4/0, args= 24, gp= 0
	.mask	0x80070000,-4
	.fmask	0x00000000,0
	addiu	$sp,$sp,-56
	sw	$31,52($sp)
	sw	$18,48($sp)
	sw	$17,44($sp)
	sw	$16,40($sp)
	lw	$2,168($4)
	.set	noreorder
	.set	nomacro
	bltz	$2,$L212
	move	$16,$4
	.set	macro
	.set	reorder

	lw	$18,172($4)
$L213:
	move	$3,$0
#APP
 # 752 "arch/mips/kernel/traps.c" 1
	1:	lw	$2, 0($18)				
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
	bne	$3,$0,$L216
	ext	$2,$2,6,20
	.set	macro
	.set	reorder

	sltu	$5,$2,1024
	srl	$3,$2,10
	move	$4,$16
	movz	$2,$3,$5
	move	$5,$2
	lui	$6,%hi($LC81)
	.set	noreorder
	.set	nomacro
	jal	do_trap_or_bp
	addiu	$6,$6,%lo($LC81)
	.set	macro
	.set	reorder

	lw	$31,52($sp)
$L222:
	lw	$18,48($sp)
	lw	$17,44($sp)
	lw	$16,40($sp)
	.set	noreorder
	.set	nomacro
	j	$31
	addiu	$sp,$sp,56
	.set	macro
	.set	reorder

	.align	5
$L216:
	li	$4,11			# 0xb
	.set	noreorder
	.set	nomacro
	jal	force_sig
	lw	$5,0($28)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L222
	lw	$31,52($sp)
	.set	macro
	.set	reorder

	.align	5
$L212:
	lw	$18,172($4)
	andi	$2,$18,0x1
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L213
	addiu	$18,$18,4
	.set	macro
	.set	reorder

	lui	$17,%hi(_printk)
	lw	$2,%lo(_printk)($17)
	lui	$4,%hi($LC69)
	addiu	$4,$4,%lo($LC69)
	lui	$5,%hi(__func__.16304)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$5,$5,%lo(__func__.16304)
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
	sh	$3,24($sp)
	li	$3,-134217728			# 0xfffffffff8000000
	lw	$4,24($sp)
	and	$3,$4,$3
	li	$4,-268435456			# 0xfffffffff0000000
	.set	noreorder
	.set	nomacro
	beq	$3,$4,$L221
	lw	$2,%lo(_printk)($17)
	.set	macro
	.set	reorder

$L215:
	lw	$4,24($sp)
	srl	$5,$4,27
	li	$4,402653184			# 0x18000000
	.set	noreorder
	.set	nomacro
	beq	$3,$4,$L219
	li	$3,2			# 0x2
	.set	macro
	.set	reorder

	sw	$5,16($sp)
	sw	$3,20($sp)
	lui	$4,%hi($LC70)
	addiu	$4,$4,%lo($LC70)
	lui	$5,%hi(__func__.16262)
	addiu	$5,$5,%lo(__func__.16262)
	lui	$7,%hi($LC26)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$7,$7,%lo($LC26)
	.set	macro
	.set	reorder

	li	$2,2			# 0x2
$L220:
	.set	noreorder
	.set	nomacro
	j	$L213
	addu	$18,$2,$18
	.set	macro
	.set	reorder

	.align	5
$L219:
	sw	$5,16($sp)
	li	$3,4			# 0x4
	sw	$3,20($sp)
	lui	$4,%hi($LC70)
	addiu	$4,$4,%lo($LC70)
	lui	$5,%hi(__func__.16262)
	addiu	$5,$5,%lo(__func__.16262)
	lui	$7,%hi($LC26)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$7,$7,%lo($LC26)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L220
	li	$2,4			# 0x4
	.set	macro
	.set	reorder

	.align	5
$L221:
	lw	$3,24($sp)
	srl	$3,$3,27
	sw	$3,16($sp)
	li	$3,4			# 0x4
	sw	$3,20($sp)
	lui	$4,%hi($LC70)
	addiu	$4,$4,%lo($LC70)
	lui	$5,%hi(__func__.16262)
	addiu	$5,$5,%lo(__func__.16262)
	lui	$7,%hi($LC71)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$7,$7,%lo($LC71)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L220
	li	$2,4			# 0x4
	.set	macro
	.set	reorder

	.end	do_bp
	.size	do_bp, .-do_bp
	.section	.text.unlikely.do_bp
$LCOLDE82:
	.section	.text.do_bp
$LHOTE82:
	.section	.rodata.str1.4
	.align	2
$LC83:
	.ascii	"Trap\000"
	.section	.text.unlikely.do_tr,"ax",@progbits
	.align	2
$LCOLDB84:
	.section	.text.do_tr,"ax",@progbits
$LHOTB84:
	.align	2
	.align	5
	.globl	do_tr
	.set	nomips16
	.ent	do_tr
	.type	do_tr, @function
do_tr:
	.frame	$sp,56,$31		# vars= 16, regs= 4/0, args= 24, gp= 0
	.mask	0x80070000,-4
	.fmask	0x00000000,0
	addiu	$sp,$sp,-56
	sw	$31,52($sp)
	sw	$18,48($sp)
	sw	$17,44($sp)
	sw	$16,40($sp)
	lw	$2,168($4)
	.set	noreorder
	.set	nomacro
	bltz	$2,$L224
	move	$16,$4
	.set	macro
	.set	reorder

	lw	$18,172($4)
$L225:
	move	$2,$0
#APP
 # 776 "arch/mips/kernel/traps.c" 1
	1:	lw	$3, 0($18)				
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
	bne	$2,$0,$L228
	li	$2,-67108864			# 0xfffffffffc000000
	.set	macro
	.set	reorder

	and	$2,$3,$2
	ext	$5,$3,6,10
	movn	$5,$0,$2
	move	$4,$16
	lui	$6,%hi($LC83)
	.set	noreorder
	.set	nomacro
	jal	do_trap_or_bp
	addiu	$6,$6,%lo($LC83)
	.set	macro
	.set	reorder

	lw	$31,52($sp)
$L235:
	lw	$18,48($sp)
	lw	$17,44($sp)
	lw	$16,40($sp)
	.set	noreorder
	.set	nomacro
	j	$31
	addiu	$sp,$sp,56
	.set	macro
	.set	reorder

	.align	5
$L228:
	li	$4,11			# 0xb
	.set	noreorder
	.set	nomacro
	jal	force_sig
	lw	$5,0($28)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L235
	lw	$31,52($sp)
	.set	macro
	.set	reorder

	.align	5
$L224:
	lw	$18,172($4)
	andi	$2,$18,0x1
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L225
	addiu	$18,$18,4
	.set	macro
	.set	reorder

	lui	$17,%hi(_printk)
	lw	$2,%lo(_printk)($17)
	lui	$4,%hi($LC69)
	addiu	$4,$4,%lo($LC69)
	lui	$5,%hi(__func__.16304)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$5,$5,%lo(__func__.16304)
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
	sh	$3,24($sp)
	li	$3,-134217728			# 0xfffffffff8000000
	lw	$4,24($sp)
	and	$3,$4,$3
	li	$4,-268435456			# 0xfffffffff0000000
	.set	noreorder
	.set	nomacro
	beq	$3,$4,$L234
	lw	$2,%lo(_printk)($17)
	.set	macro
	.set	reorder

$L227:
	lw	$4,24($sp)
	srl	$5,$4,27
	li	$4,402653184			# 0x18000000
	.set	noreorder
	.set	nomacro
	beq	$3,$4,$L231
	li	$3,2			# 0x2
	.set	macro
	.set	reorder

	sw	$5,16($sp)
	sw	$3,20($sp)
	lui	$4,%hi($LC70)
	addiu	$4,$4,%lo($LC70)
	lui	$5,%hi(__func__.16262)
	addiu	$5,$5,%lo(__func__.16262)
	lui	$7,%hi($LC26)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$7,$7,%lo($LC26)
	.set	macro
	.set	reorder

	li	$2,2			# 0x2
$L232:
	.set	noreorder
	.set	nomacro
	j	$L225
	addu	$18,$2,$18
	.set	macro
	.set	reorder

	.align	5
$L231:
	sw	$5,16($sp)
	li	$3,4			# 0x4
	sw	$3,20($sp)
	lui	$4,%hi($LC70)
	addiu	$4,$4,%lo($LC70)
	lui	$5,%hi(__func__.16262)
	addiu	$5,$5,%lo(__func__.16262)
	lui	$7,%hi($LC26)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$7,$7,%lo($LC26)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L232
	li	$2,4			# 0x4
	.set	macro
	.set	reorder

	.align	5
$L234:
	lw	$3,24($sp)
	srl	$3,$3,27
	sw	$3,16($sp)
	li	$3,4			# 0x4
	sw	$3,20($sp)
	lui	$4,%hi($LC70)
	addiu	$4,$4,%lo($LC70)
	lui	$5,%hi(__func__.16262)
	addiu	$5,$5,%lo(__func__.16262)
	lui	$7,%hi($LC71)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$7,$7,%lo($LC71)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L232
	li	$2,4			# 0x4
	.set	macro
	.set	reorder

	.end	do_tr
	.size	do_tr, .-do_tr
	.section	.text.unlikely.do_tr
$LCOLDE84:
	.section	.text.do_tr
$LHOTE84:
	.section	.rodata.str1.4
	.align	2
$LC85:
	.ascii	"RI Fault\000"
	.align	2
$LC86:
	.ascii	"Reserved instruction in kernel code\000"
	.section	.text.unlikely.do_ri,"ax",@progbits
	.align	2
$LCOLDB87:
	.section	.text.do_ri,"ax",@progbits
$LHOTB87:
	.align	2
	.align	5
	.globl	do_ri
	.set	nomips16
	.ent	do_ri
	.type	do_ri, @function
do_ri:
	.frame	$sp,72,$31		# vars= 24, regs= 5/0, args= 24, gp= 0
	.mask	0x800f0000,-4
	.fmask	0x00000000,0
	addiu	$sp,$sp,-72
	sw	$31,68($sp)
	sw	$19,64($sp)
	sw	$18,60($sp)
	sw	$17,56($sp)
	sw	$16,52($sp)
	lw	$2,168($4)
	.set	noreorder
	.set	nomacro
	bltz	$2,$L237
	move	$16,$4
	.set	macro
	.set	reorder

	lw	$17,172($4)
$L238:
	lw	$19,172($16)
	sw	$0,16($sp)
	sw	$0,20($sp)
	li	$4,4			# 0x4
	lui	$5,%hi($LC85)
	addiu	$5,$5,%lo($LC85)
	move	$6,$16
	.set	noreorder
	.set	nomacro
	jal	notify_die
	li	$7,11			# 0xb
	.set	macro
	.set	reorder

	li	$3,32769			# 0x8001
	.set	noreorder
	.set	nomacro
	beq	$2,$3,$L267
	lw	$31,68($sp)
	.set	macro
	.set	reorder

	lw	$3,152($16)
	andi	$3,$3,0x18
	li	$2,16			# 0x10
	.set	noreorder
	.set	nomacro
	bne	$3,$2,$L261
	lui	$4,%hi($LC86)
	.set	macro
	.set	reorder

$L242:
	lw	$2,168($16)
	bltz	$2,$L243
	lw	$18,172($16)
	andi	$2,$18,0x1
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L262
	li	$6,-2			# 0xfffffffffffffffe
	.set	macro
	.set	reorder

$L244:
	addiu	$18,$18,4
	sw	$18,172($16)
$L254:
	addiu	$2,$17,4
	or	$2,$2,$17
	lw	$3,24($28)
	and	$2,$2,$3
	bne	$2,$0,$L257
#APP
 # 806 "arch/mips/kernel/traps.c" 1
	1:	lw	$17, 0($17)				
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
	bltz	$2,$L256
	li	$2,11			# 0xb
	.set	macro
	.set	reorder

$L260:
	move	$4,$16
	.set	noreorder
	.set	nomacro
	jal	simulate_rdhwr
	move	$5,$17
	.set	macro
	.set	reorder

	bltz	$2,$L264
$L256:
	bgtz	$2,$L249
	lw	$31,68($sp)
$L267:
	lw	$19,64($sp)
$L268:
	lw	$18,60($sp)
	lw	$17,56($sp)
	lw	$16,52($sp)
	.set	noreorder
	.set	nomacro
	j	$31
	addiu	$sp,$sp,72
	.set	macro
	.set	reorder

	.align	5
$L262:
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
	sh	$3,24($sp)
	lui	$2,%hi(_printk)
	li	$3,-134217728			# 0xfffffffff8000000
	lw	$4,24($sp)
	and	$3,$4,$3
	li	$4,-268435456			# 0xfffffffff0000000
	.set	noreorder
	.set	nomacro
	beq	$3,$4,$L265
	lw	$2,%lo(_printk)($2)
	.set	macro
	.set	reorder

$L245:
	lw	$4,24($sp)
	li	$5,402653184			# 0x18000000
	.set	noreorder
	.set	nomacro
	beq	$3,$5,$L252
	srl	$4,$4,27
	.set	macro
	.set	reorder

	sw	$4,16($sp)
	li	$3,2			# 0x2
	sw	$3,20($sp)
	lui	$4,%hi($LC70)
	addiu	$4,$4,%lo($LC70)
	lui	$5,%hi(__func__.16262)
	addiu	$5,$5,%lo(__func__.16262)
	lui	$7,%hi($LC26)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$7,$7,%lo($LC26)
	.set	macro
	.set	reorder

	li	$2,2			# 0x2
$L253:
	addu	$18,$2,$18
	.set	noreorder
	.set	nomacro
	j	$L254
	sw	$18,172($16)
	.set	macro
	.set	reorder

	.align	5
$L264:
	li	$2,-67108864			# 0xfffffffffc000000
	addiu	$2,$2,63
	and	$17,$17,$2
	li	$2,15			# 0xf
	bne	$17,$2,$L259
	.set	noreorder
	.set	nomacro
	j	$L256
	move	$2,$0
	.set	macro
	.set	reorder

	.align	5
$L237:
	lw	$17,172($4)
	andi	$2,$17,0x1
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L238
	addiu	$17,$17,4
	.set	macro
	.set	reorder

	lui	$17,%hi(_printk)
	lw	$2,%lo(_printk)($17)
	lui	$4,%hi($LC69)
	addiu	$4,$4,%lo($LC69)
	lui	$5,%hi(__func__.16304)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$5,$5,%lo(__func__.16304)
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
	sh	$3,36($sp)
	li	$3,-134217728			# 0xfffffffff8000000
	lw	$4,36($sp)
	and	$3,$4,$3
	li	$4,-268435456			# 0xfffffffff0000000
	.set	noreorder
	.set	nomacro
	beq	$3,$4,$L266
	lw	$2,%lo(_printk)($17)
	.set	macro
	.set	reorder

$L240:
	lw	$4,36($sp)
	srl	$5,$4,27
	li	$4,402653184			# 0x18000000
	.set	noreorder
	.set	nomacro
	beq	$3,$4,$L250
	li	$3,2			# 0x2
	.set	macro
	.set	reorder

	sw	$5,16($sp)
	sw	$3,20($sp)
	lui	$4,%hi($LC70)
	addiu	$4,$4,%lo($LC70)
	lui	$5,%hi(__func__.16262)
	addiu	$5,$5,%lo(__func__.16262)
	lui	$7,%hi($LC26)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$7,$7,%lo($LC26)
	.set	macro
	.set	reorder

	li	$17,2			# 0x2
$L251:
	.set	noreorder
	.set	nomacro
	j	$L238
	addu	$17,$17,$18
	.set	macro
	.set	reorder

	.align	5
$L252:
	sw	$4,16($sp)
	li	$3,4			# 0x4
	sw	$3,20($sp)
	lui	$4,%hi($LC70)
	addiu	$4,$4,%lo($LC70)
	lui	$5,%hi(__func__.16262)
	addiu	$5,$5,%lo(__func__.16262)
	lui	$7,%hi($LC26)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$7,$7,%lo($LC26)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L253
	li	$2,4			# 0x4
	.set	macro
	.set	reorder

	.align	5
$L243:
	.set	noreorder
	.set	nomacro
	jal	__compute_return_epc
	move	$4,$16
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	bgez	$2,$L254
	lw	$31,68($sp)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L268
	lw	$19,64($sp)
	.set	macro
	.set	reorder

	.align	5
$L265:
	lw	$3,24($sp)
	srl	$3,$3,27
	sw	$3,16($sp)
	li	$3,4			# 0x4
	sw	$3,20($sp)
	lui	$4,%hi($LC70)
	addiu	$4,$4,%lo($LC70)
	lui	$5,%hi(__func__.16262)
	addiu	$5,$5,%lo(__func__.16262)
	lui	$7,%hi($LC71)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$7,$7,%lo($LC71)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L253
	li	$2,4			# 0x4
	.set	macro
	.set	reorder

	.align	5
$L259:
	li	$2,4			# 0x4
$L249:
	sw	$19,172($16)
	move	$4,$2
	.set	noreorder
	.set	nomacro
	jal	force_sig
	lw	$5,0($28)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L267
	lw	$31,68($sp)
	.set	macro
	.set	reorder

	.align	5
$L250:
	sw	$5,16($sp)
	li	$3,4			# 0x4
	sw	$3,20($sp)
	lui	$4,%hi($LC70)
	addiu	$4,$4,%lo($LC70)
	lui	$5,%hi(__func__.16262)
	addiu	$5,$5,%lo(__func__.16262)
	lui	$7,%hi($LC26)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$7,$7,%lo($LC26)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L251
	li	$17,4			# 0x4
	.set	macro
	.set	reorder

	.align	5
$L266:
	lw	$3,36($sp)
	srl	$3,$3,27
	sw	$3,16($sp)
	li	$3,4			# 0x4
	sw	$3,20($sp)
	lui	$4,%hi($LC70)
	addiu	$4,$4,%lo($LC70)
	lui	$5,%hi(__func__.16262)
	addiu	$5,$5,%lo(__func__.16262)
	lui	$7,%hi($LC71)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$7,$7,%lo($LC71)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L251
	li	$17,4			# 0x4
	.set	macro
	.set	reorder

$L257:
	.set	noreorder
	.set	nomacro
	j	$L256
	li	$2,11			# 0xb
	.set	macro
	.set	reorder

$L261:
	addiu	$4,$4,%lo($LC86)
	.set	noreorder
	.set	nomacro
	jal	die
	move	$5,$16
	.set	macro
	.set	reorder

	.end	do_ri
	.size	do_ri, .-do_ri
	.section	.text.unlikely.do_ri
$LCOLDE87:
	.section	.text.do_ri
$LHOTE87:
	.section	.rodata.str1.4
	.align	2
$LC88:
	.ascii	"do_cpu invoked from kernel context!\000"
	.section	.text.unlikely.do_cpu,"ax",@progbits
	.align	2
$LCOLDB89:
	.section	.text.do_cpu,"ax",@progbits
$LHOTB89:
	.align	2
	.align	5
	.globl	do_cpu
	.set	nomips16
	.ent	do_cpu
	.type	do_cpu, @function
do_cpu:
	.frame	$sp,72,$31		# vars= 24, regs= 5/0, args= 24, gp= 0
	.mask	0x800f0000,-4
	.fmask	0x00000000,0
	addiu	$sp,$sp,-72
	sw	$31,68($sp)
	sw	$19,64($sp)
	sw	$18,60($sp)
	sw	$17,56($sp)
	sw	$16,52($sp)
	lw	$3,152($4)
	andi	$3,$3,0x18
	li	$2,16			# 0x10
	.set	noreorder
	.set	nomacro
	bne	$3,$2,$L302
	move	$16,$4
	.set	macro
	.set	reorder

$L270:
	lw	$3,168($4)
	ext	$2,$3,28,2
	bne	$2,$0,$L303
$L272:
	bltz	$3,$L274
	lw	$17,172($4)
	move	$19,$17
	move	$18,$17
$L275:
	andi	$2,$17,0x1
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L304
	li	$6,-2			# 0xfffffffffffffffe
	.set	macro
	.set	reorder

$L279:
	addiu	$2,$17,4
	sw	$2,172($16)
$L294:
	addiu	$2,$18,4
$L316:
	or	$18,$2,$18
	lw	$2,24($28)
	and	$18,$18,$2
	.set	noreorder
	.set	nomacro
	bne	$18,$0,$L283
	li	$2,11			# 0xb
	.set	macro
	.set	reorder

	move	$2,$0
#APP
 # 878 "arch/mips/kernel/traps.c" 1
	1:	lw	$5, 0($19)				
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
	bltz	$2,$L283
	li	$2,11			# 0xb
	.set	macro
	.set	reorder

$L300:
	.set	noreorder
	.set	nomacro
	jal	simulate_rdhwr
	move	$4,$16
	.set	macro
	.set	reorder

	bltz	$2,$L306
$L301:
	blez	$2,$L269
	.set	noreorder
	.set	nomacro
	j	$L312
	sw	$17,172($16)
	.set	macro
	.set	reorder

	.align	5
$L303:
	li	$3,1			# 0x1
	beq	$2,$3,$L307
$L299:
	li	$4,4			# 0x4
	.set	noreorder
	.set	nomacro
	jal	force_sig
	lw	$5,0($28)
	.set	macro
	.set	reorder

$L269:
	lw	$31,68($sp)
$L313:
	lw	$19,64($sp)
	lw	$18,60($sp)
	lw	$17,56($sp)
	lw	$16,52($sp)
	.set	noreorder
	.set	nomacro
	j	$31
	addiu	$sp,$sp,72
	.set	macro
	.set	reorder

	.align	5
$L307:
	lw	$3,0($28)
	lw	$4,12($3)
	andi	$4,$4,0x2000
	.set	noreorder
	.set	nomacro
	bne	$4,$0,$L308
	lui	$4,%hi(cpu_data+8)
	.set	macro
	.set	reorder

$L285:
	lui	$4,%hi(cpu_data+8)
	lw	$4,%lo(cpu_data+8)($4)
	andi	$4,$4,0x20
	beq	$4,$0,$L288
#APP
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
#NO_APP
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
	jal	_init_fpu
	lw	$2,0($28)
$L315:
	lw	$3,12($2)
	ori	$3,$3,0x2000
	sw	$3,12($2)
	lui	$2,%hi(cpu_data+8)
$L314:
	lw	$2,%lo(cpu_data+8)($2)
	andi	$2,$2,0x20
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L313
	lw	$31,68($sp)
	.set	macro
	.set	reorder

$L286:
	lw	$5,0($28)
	move	$4,$16
	addiu	$5,$5,576
	.set	noreorder
	.set	nomacro
	jal	fpu_emulator_cop1Handler
	move	$6,$0
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L269
	move	$4,$2
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	jal	force_sig
	lw	$5,0($28)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L313
	lw	$31,68($sp)
	.set	macro
	.set	reorder

	.align	5
$L308:
	lw	$4,%lo(cpu_data+8)($4)
	andi	$4,$4,0x20
	beq	$4,$0,$L286
	lw	$4,8($28)
	ext	$4,$4,16,1
	.set	noreorder
	.set	nomacro
	bne	$4,$0,$L313
	lw	$31,68($sp)
	.set	macro
	.set	reorder

#APP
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
#NO_APP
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

	.set	noreorder
	.set	nomacro
	j	$L314
	lui	$2,%hi(cpu_data+8)
	.set	macro
	.set	reorder

	.align	5
$L304:
	and	$6,$17,$6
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
	sh	$3,24($sp)
	lui	$2,%hi(_printk)
	li	$3,-134217728			# 0xfffffffff8000000
	lw	$4,24($sp)
	and	$3,$4,$3
	li	$4,-268435456			# 0xfffffffff0000000
	.set	noreorder
	.set	nomacro
	beq	$3,$4,$L309
	lw	$2,%lo(_printk)($2)
	.set	macro
	.set	reorder

$L280:
	lw	$4,24($sp)
	li	$5,402653184			# 0x18000000
	.set	noreorder
	.set	nomacro
	beq	$3,$5,$L292
	srl	$4,$4,27
	.set	macro
	.set	reorder

	sw	$4,16($sp)
	li	$3,2			# 0x2
	sw	$3,20($sp)
	lui	$4,%hi($LC70)
	addiu	$4,$4,%lo($LC70)
	lui	$5,%hi(__func__.16262)
	addiu	$5,$5,%lo(__func__.16262)
	lui	$7,%hi($LC26)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$7,$7,%lo($LC26)
	.set	macro
	.set	reorder

	li	$2,2			# 0x2
$L293:
	addu	$2,$2,$17
	.set	noreorder
	.set	nomacro
	j	$L294
	sw	$2,172($16)
	.set	macro
	.set	reorder

	.align	5
$L274:
	lw	$17,172($4)
	andi	$2,$17,0x1
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L310
	lui	$4,%hi($LC69)
	.set	macro
	.set	reorder

$L276:
	addiu	$18,$17,4
	move	$19,$18
$L278:
	.set	noreorder
	.set	nomacro
	jal	__compute_return_epc
	move	$4,$16
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	bgez	$2,$L316
	addiu	$2,$18,4
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L313
	lw	$31,68($sp)
	.set	macro
	.set	reorder

	.align	5
$L306:
	li	$2,4			# 0x4
$L283:
	sw	$17,172($16)
$L312:
	move	$4,$2
	.set	noreorder
	.set	nomacro
	jal	force_sig
	lw	$5,0($28)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L313
	lw	$31,68($sp)
	.set	macro
	.set	reorder

	.align	5
$L288:
	jal	fpu_emulator_init_fpu
	.set	noreorder
	.set	nomacro
	j	$L315
	lw	$2,0($28)
	.set	macro
	.set	reorder

	.align	5
$L309:
	lw	$3,24($sp)
	srl	$3,$3,27
	sw	$3,16($sp)
	li	$3,4			# 0x4
	sw	$3,20($sp)
	lui	$4,%hi($LC70)
	addiu	$4,$4,%lo($LC70)
	lui	$5,%hi(__func__.16262)
	addiu	$5,$5,%lo(__func__.16262)
	lui	$7,%hi($LC71)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$7,$7,%lo($LC71)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L293
	li	$2,4			# 0x4
	.set	macro
	.set	reorder

	.align	5
$L292:
	sw	$4,16($sp)
	li	$3,4			# 0x4
	sw	$3,20($sp)
	lui	$4,%hi($LC70)
	addiu	$4,$4,%lo($LC70)
	lui	$5,%hi(__func__.16262)
	addiu	$5,$5,%lo(__func__.16262)
	lui	$7,%hi($LC26)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$7,$7,%lo($LC26)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L293
	li	$2,4			# 0x4
	.set	macro
	.set	reorder

	.align	5
$L310:
	lui	$17,%hi(_printk)
	lw	$2,%lo(_printk)($17)
	addiu	$4,$4,%lo($LC69)
	lui	$5,%hi(__func__.16304)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$5,$5,%lo(__func__.16304)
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
	sh	$3,36($sp)
	li	$3,-134217728			# 0xfffffffff8000000
	lw	$4,36($sp)
	and	$3,$4,$3
	li	$4,-268435456			# 0xfffffffff0000000
	.set	noreorder
	.set	nomacro
	beq	$3,$4,$L311
	lw	$2,%lo(_printk)($17)
	.set	macro
	.set	reorder

$L277:
	lw	$4,36($sp)
	li	$5,402653184			# 0x18000000
	.set	noreorder
	.set	nomacro
	beq	$3,$5,$L290
	srl	$4,$4,27
	.set	macro
	.set	reorder

	sw	$4,16($sp)
	li	$3,2			# 0x2
	sw	$3,20($sp)
	lui	$4,%hi($LC70)
	addiu	$4,$4,%lo($LC70)
	lui	$5,%hi(__func__.16262)
	addiu	$5,$5,%lo(__func__.16262)
	lui	$7,%hi($LC26)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$7,$7,%lo($LC26)
	.set	macro
	.set	reorder

	li	$2,2			# 0x2
$L291:
	addu	$18,$2,$18
	move	$19,$18
	lw	$2,168($16)
	.set	noreorder
	.set	nomacro
	bgez	$2,$L275
	lw	$17,172($16)
	.set	macro
	.set	reorder

	j	$L278
	.align	5
$L311:
	lw	$3,36($sp)
	srl	$3,$3,27
	sw	$3,16($sp)
	li	$3,4			# 0x4
	sw	$3,20($sp)
	lui	$4,%hi($LC70)
	addiu	$4,$4,%lo($LC70)
	lui	$5,%hi(__func__.16262)
	addiu	$5,$5,%lo(__func__.16262)
	lui	$7,%hi($LC71)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$7,$7,%lo($LC71)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L291
	li	$2,4			# 0x4
	.set	macro
	.set	reorder

$L290:
	sw	$4,16($sp)
	li	$3,4			# 0x4
	sw	$3,20($sp)
	lui	$4,%hi($LC70)
	addiu	$4,$4,%lo($LC70)
	lui	$5,%hi(__func__.16262)
	addiu	$5,$5,%lo(__func__.16262)
	lui	$7,%hi($LC26)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$7,$7,%lo($LC26)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L291
	li	$2,4			# 0x4
	.set	macro
	.set	reorder

$L302:
	lui	$4,%hi($LC88)
	addiu	$4,$4,%lo($LC88)
	.set	noreorder
	.set	nomacro
	jal	die
	move	$5,$16
	.set	macro
	.set	reorder

	.end	do_cpu
	.size	do_cpu, .-do_cpu
	.section	.text.unlikely.do_cpu
$LCOLDE89:
	.section	.text.do_cpu
$LHOTE89:
	.section	.text.unlikely.do_mdmx,"ax",@progbits
	.align	2
$LCOLDB90:
	.section	.text.do_mdmx,"ax",@progbits
$LHOTB90:
	.align	2
	.align	5
	.globl	do_mdmx
	.set	nomips16
	.ent	do_mdmx
	.type	do_mdmx, @function
do_mdmx:
	.frame	$sp,24,$31		# vars= 0, regs= 1/0, args= 16, gp= 0
	.mask	0x80000000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	addiu	$sp,$sp,-24
	sw	$31,20($sp)
	li	$4,4			# 0x4
	jal	force_sig
	lw	$5,0($28)

	lw	$31,20($sp)
	j	$31
	addiu	$sp,$sp,24

	.set	macro
	.set	reorder
	.end	do_mdmx
	.size	do_mdmx, .-do_mdmx
	.section	.text.unlikely.do_mdmx
$LCOLDE90:
	.section	.text.do_mdmx
$LHOTE90:
	.section	.text.unlikely.do_watch,"ax",@progbits
	.align	2
$LCOLDB91:
	.section	.text.do_watch,"ax",@progbits
$LHOTB91:
	.align	2
	.align	5
	.globl	do_watch
	.set	nomips16
	.ent	do_watch
	.type	do_watch, @function
do_watch:
	.frame	$sp,24,$31		# vars= 0, regs= 1/0, args= 16, gp= 0
	.mask	0x80000000,-4
	.fmask	0x00000000,0
	addiu	$sp,$sp,-24
	sw	$31,20($sp)
#APP
 # 938 "arch/mips/kernel/traps.c" 1
	mfc0	$3, $13
	
 # 0 "" 2
#NO_APP
	li	$2,-4259840			# 0xffffffffffbf0000
	ori	$2,$2,0xffff
	and	$2,$3,$2
#APP
 # 940 "arch/mips/kernel/traps.c" 1
	mtc0	$2, $13
	
 # 0 "" 2
#NO_APP
	lw	$2,0($28)
	lw	$2,4($2)
	lw	$2,8($2)
	ext	$2,$2,25,1
	bne	$2,$0,$L321
$L319:
	jal	mips_clear_watch_registers
#APP
 # 52 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/irqflags.h" 1
	raw_local_irq_enable
 # 0 "" 2
#NO_APP
	lw	$31,20($sp)
$L322:
	.set	noreorder
	.set	nomacro
	j	$31
	addiu	$sp,$sp,24
	.set	macro
	.set	reorder

	.align	5
$L321:
	jal	mips_read_watch_registers
#APP
 # 52 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/irqflags.h" 1
	raw_local_irq_enable
 # 0 "" 2
#NO_APP
	li	$4,5			# 0x5
	.set	noreorder
	.set	nomacro
	jal	force_sig
	lw	$5,0($28)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L322
	lw	$31,20($sp)
	.set	macro
	.set	reorder

	.end	do_watch
	.size	do_watch, .-do_watch
	.section	.text.unlikely.do_watch
$LCOLDE91:
	.section	.text.do_watch
$LHOTE91:
	.section	.rodata.str1.4
	.align	2
$LC92:
	.ascii	"not \000"
	.align	2
$LC93:
	.ascii	"Index   : %0x\012\000"
	.align	2
$LC94:
	.ascii	"Pagemask: %0x\012\000"
	.align	2
$LC95:
	.ascii	"EntryHi : %0*lx\012\000"
	.align	2
$LC96:
	.ascii	"EntryLo0: %0*lx\012\000"
	.align	2
$LC97:
	.ascii	"EntryLo1: %0*lx\012\000"
	.align	2
$LC98:
	.ascii	"Caught Machine Check exception - %scaused by multiple ma"
	.ascii	"tching entries in the TLB.\000"
	.section	.text.unlikely.do_mcheck,"ax",@progbits
	.align	2
$LCOLDB99:
	.section	.text.do_mcheck,"ax",@progbits
$LHOTB99:
	.align	2
	.align	5
	.globl	do_mcheck
	.set	nomips16
	.ent	do_mcheck
	.type	do_mcheck, @function
do_mcheck:
	.frame	$sp,32,$31		# vars= 0, regs= 3/0, args= 16, gp= 0
	.mask	0x80030000,-4
	.fmask	0x00000000,0
	addiu	$sp,$sp,-32
	sw	$31,28($sp)
	sw	$17,24($sp)
	sw	$16,20($sp)
	move	$17,$4
	lw	$16,152($4)
	li	$2,2097152			# 0x200000
	.set	noreorder
	.set	nomacro
	jal	show_regs
	and	$16,$16,$2
	.set	macro
	.set	reorder

	bne	$16,$0,$L326
$L324:
	.set	noreorder
	.set	nomacro
	jal	show_code
	lw	$4,172($17)
	.set	macro
	.set	reorder

	lui	$5,%hi($LC92)
	addiu	$5,$5,%lo($LC92)
$L325:
	lui	$4,%hi($LC98)
	.set	noreorder
	.set	nomacro
	jal	panic
	addiu	$4,$4,%lo($LC98)
	.set	macro
	.set	reorder

$L326:
#APP
 # 965 "arch/mips/kernel/traps.c" 1
	mfc0	$5, $0
	
 # 0 "" 2
#NO_APP
	lui	$16,%hi(_printk)
	lw	$2,%lo(_printk)($16)
	lui	$4,%hi($LC93)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$4,$4,%lo($LC93)
	.set	macro
	.set	reorder

#APP
 # 966 "arch/mips/kernel/traps.c" 1
	mfc0	$5, $5
	
 # 0 "" 2
#NO_APP
	lw	$2,%lo(_printk)($16)
	lui	$4,%hi($LC94)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$4,$4,%lo($LC94)
	.set	macro
	.set	reorder

#APP
 # 967 "arch/mips/kernel/traps.c" 1
	mfc0	$6, $10
	
 # 0 "" 2
#NO_APP
	lw	$2,%lo(_printk)($16)
	lui	$4,%hi($LC95)
	addiu	$4,$4,%lo($LC95)
	.set	noreorder
	.set	nomacro
	jalr	$2
	li	$5,8			# 0x8
	.set	macro
	.set	reorder

#APP
 # 968 "arch/mips/kernel/traps.c" 1
	mfc0	$6, $2
	
 # 0 "" 2
#NO_APP
	lw	$2,%lo(_printk)($16)
	lui	$4,%hi($LC96)
	addiu	$4,$4,%lo($LC96)
	.set	noreorder
	.set	nomacro
	jalr	$2
	li	$5,8			# 0x8
	.set	macro
	.set	reorder

#APP
 # 969 "arch/mips/kernel/traps.c" 1
	mfc0	$6, $3
	
 # 0 "" 2
#NO_APP
	lw	$2,%lo(_printk)($16)
	lui	$4,%hi($LC97)
	addiu	$4,$4,%lo($LC97)
	.set	noreorder
	.set	nomacro
	jalr	$2
	li	$5,8			# 0x8
	.set	macro
	.set	reorder

	lw	$2,%lo(_printk)($16)
	lui	$4,%hi($LC12)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$4,$4,%lo($LC12)
	.set	macro
	.set	reorder

	jal	dump_tlb_all
	.set	noreorder
	.set	nomacro
	jal	show_code
	lw	$4,172($17)
	.set	macro
	.set	reorder

	lui	$5,%hi($LC26)
	.set	noreorder
	.set	nomacro
	j	$L325
	addiu	$5,$5,%lo($LC26)
	.set	macro
	.set	reorder

	.end	do_mcheck
	.size	do_mcheck, .-do_mcheck
	.section	.text.unlikely.do_mcheck
$LCOLDE99:
	.section	.text.do_mcheck
$LHOTE99:
	.section	.rodata.str1.4
	.align	2
$LC100:
	.ascii	"<7>Thread Underflow\012\000"
	.align	2
$LC101:
	.ascii	"<7>Thread Overflow\012\000"
	.align	2
$LC102:
	.ascii	"<7>Invalid YIELD Qualifier\012\000"
	.align	2
$LC103:
	.ascii	"<7>Gating Storage Exception\012\000"
	.align	2
$LC104:
	.ascii	"<7>YIELD Scheduler Exception\012\000"
	.align	2
$LC105:
	.ascii	"<7>Gating Storage Schedulier Exception\012\000"
	.align	2
$LC106:
	.ascii	"<7>*** UNKNOWN THREAD EXCEPTION %d ***\012\000"
	.align	2
$LC107:
	.ascii	"MIPS MT Thread exception in kernel\000"
	.section	.text.unlikely.do_mt,"ax",@progbits
	.align	2
$LCOLDB108:
	.section	.text.do_mt,"ax",@progbits
$LHOTB108:
	.align	2
	.align	5
	.globl	do_mt
	.set	nomips16
	.ent	do_mt
	.type	do_mt, @function
do_mt:
	.frame	$sp,24,$31		# vars= 0, regs= 2/0, args= 16, gp= 0
	.mask	0x80010000,-4
	.fmask	0x00000000,0
	addiu	$sp,$sp,-24
	sw	$31,20($sp)
	sw	$16,16($sp)
	move	$16,$4
#APP
 # 989 "arch/mips/kernel/traps.c" 1
		.set	push					
	.set	mips32r2				
	.set	noat					
	# mftc0	$1, $1, 1			
	.word	0x41000800 | (1 << 16) | 1	
	move	$5, $1					
	.set	pop					

 # 0 "" 2
#NO_APP
	ext	$5,$5,16,3
	sltu	$2,$5,6
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L338
	lui	$2,%hi($L335)
	.set	macro
	.set	reorder

$L328:
	lui	$2,%hi(_printk)
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC106)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$4,$4,%lo($LC106)
	.set	macro
	.set	reorder

	lw	$3,152($16)
$L340:
	andi	$3,$3,0x18
	li	$2,16			# 0x10
	.set	noreorder
	.set	nomacro
	bne	$3,$2,$L339
	lui	$4,%hi($LC107)
	.set	macro
	.set	reorder

$L337:
	li	$4,4			# 0x4
	.set	noreorder
	.set	nomacro
	jal	force_sig
	lw	$5,0($28)
	.set	macro
	.set	reorder

	lw	$31,20($sp)
	lw	$16,16($sp)
	.set	noreorder
	.set	nomacro
	j	$31
	addiu	$sp,$sp,24
	.set	macro
	.set	reorder

	.align	5
$L338:
	sll	$5,$5,2
	addiu	$2,$2,%lo($L335)
	addu	$5,$2,$5
	lw	$2,0($5)
	j	$2
	.rdata
	.align	2
	.align	2
$L335:
	.word	$L329
	.word	$L330
	.word	$L331
	.word	$L332
	.word	$L333
	.word	$L334
	.section	.text.do_mt
	.align	5
$L333:
	lui	$2,%hi(_printk)
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC104)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$4,$4,%lo($LC104)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L340
	lw	$3,152($16)
	.set	macro
	.set	reorder

	.align	5
$L334:
	lui	$2,%hi(_printk)
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC105)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$4,$4,%lo($LC105)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L340
	lw	$3,152($16)
	.set	macro
	.set	reorder

	.align	5
$L329:
	lui	$2,%hi(_printk)
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC100)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$4,$4,%lo($LC100)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L340
	lw	$3,152($16)
	.set	macro
	.set	reorder

	.align	5
$L330:
	lui	$2,%hi(_printk)
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC101)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$4,$4,%lo($LC101)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L340
	lw	$3,152($16)
	.set	macro
	.set	reorder

	.align	5
$L331:
	lui	$2,%hi(_printk)
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC102)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$4,$4,%lo($LC102)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L340
	lw	$3,152($16)
	.set	macro
	.set	reorder

	.align	5
$L332:
	lui	$2,%hi(_printk)
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC103)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$4,$4,%lo($LC103)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L340
	lw	$3,152($16)
	.set	macro
	.set	reorder

$L339:
	addiu	$4,$4,%lo($LC107)
	.set	noreorder
	.set	nomacro
	jal	die
	move	$5,$16
	.set	macro
	.set	reorder

	.end	do_mt
	.size	do_mt, .-do_mt
	.section	.text.unlikely.do_mt
$LCOLDE108:
	.section	.text.do_mt
$LHOTE108:
	.section	.rodata.str1.4
	.align	2
$LC109:
	.ascii	"Unexpected DSP exception\012\000"
	.section	.text.unlikely.do_dsp,"ax",@progbits
	.align	2
$LCOLDB110:
	.section	.text.do_dsp,"ax",@progbits
$LHOTB110:
	.align	2
	.align	5
	.globl	do_dsp
	.set	nomips16
	.ent	do_dsp
	.type	do_dsp, @function
do_dsp:
	.frame	$sp,24,$31		# vars= 0, regs= 1/0, args= 16, gp= 0
	.mask	0x80000000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	addiu	$sp,$sp,-24
	sw	$31,20($sp)
	lui	$2,%hi(cpu_data+12)
	lw	$2,%lo(cpu_data+12)($2)
	andi	$2,$2,0x10
	bne	$2,$0,$L343
	lui	$4,%hi($LC109)

$L342:
	li	$4,4			# 0x4
	jal	force_sig
	lw	$5,0($28)

	lw	$31,20($sp)
	j	$31
	addiu	$sp,$sp,24

$L343:
	jal	panic
	addiu	$4,$4,%lo($LC109)

	.set	macro
	.set	reorder
	.end	do_dsp
	.size	do_dsp, .-do_dsp
	.section	.text.unlikely.do_dsp
$LCOLDE110:
	.section	.text.do_dsp
$LHOTE110:
	.section	.rodata.str1.4
	.align	2
$LC111:
	.ascii	"Caught reserved exception %ld - should not happen.\000"
	.section	.text.unlikely.do_reserved,"ax",@progbits
	.align	2
$LCOLDB112:
	.section	.text.do_reserved,"ax",@progbits
$LHOTB112:
	.align	2
	.align	5
	.globl	do_reserved
	.set	nomips16
	.ent	do_reserved
	.type	do_reserved, @function
do_reserved:
	.frame	$sp,24,$31		# vars= 0, regs= 2/0, args= 16, gp= 0
	.mask	0x80010000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	addiu	$sp,$sp,-24
	sw	$31,20($sp)
	sw	$16,16($sp)
	jal	show_regs
	move	$16,$4

	lw	$5,168($16)
	lui	$4,%hi($LC111)
	addiu	$4,$4,%lo($LC111)
	jal	panic
	ext	$5,$5,2,5

	.set	macro
	.set	reorder
	.end	do_reserved
	.size	do_reserved, .-do_reserved
	.section	.text.unlikely.do_reserved
$LCOLDE112:
	.section	.text.do_reserved
$LHOTE112:
	.section	.rodata.str1.4
	.align	2
$LC113:
	.ascii	"secondary\000"
	.align	2
$LC114:
	.ascii	"primary\000"
	.align	2
$LC115:
	.ascii	"data\000"
	.align	2
$LC116:
	.ascii	"insn\000"
	.align	2
$LC117:
	.ascii	"ED \000"
	.align	2
$LC118:
	.ascii	"ET \000"
	.align	2
$LC119:
	.ascii	"EE \000"
	.align	2
$LC120:
	.ascii	"EB \000"
	.align	2
$LC121:
	.ascii	"EI \000"
	.align	2
$LC122:
	.ascii	"E1 \000"
	.align	2
$LC123:
	.ascii	"Cache error exception:\012\000"
	.align	2
$LC124:
	.ascii	"cp0_errorepc == %0*lx\012\000"
	.align	2
$LC125:
	.ascii	"c0_cacheerr == %08x\012\000"
	.align	2
$LC126:
	.ascii	"Decoded c0_cacheerr: %s cache fault in %s reference.\012"
	.ascii	"\000"
	.align	2
$LC127:
	.ascii	"Error bits: %s%s%s%s%s%s%s\012\000"
	.align	2
$LC128:
	.ascii	"E0 \000"
	.align	2
$LC129:
	.ascii	"IDX: 0x%08x\012\000"
	.align	2
$LC130:
	.ascii	"DErrAddr0: 0x%0*lx\012\000"
	.align	2
$LC131:
	.ascii	"DErrAddr1: 0x%0*lx\012\000"
	.align	2
$LC132:
	.ascii	"Can't handle the cache error!\000"
	.section	.text.unlikely.cache_parity_error,"ax",@progbits
	.align	2
$LCOLDB133:
	.section	.text.cache_parity_error,"ax",@progbits
$LHOTB133:
	.align	2
	.align	5
	.globl	cache_parity_error
	.set	nomips16
	.ent	cache_parity_error
	.type	cache_parity_error, @function
cache_parity_error:
	.frame	$sp,48,$31		# vars= 0, regs= 4/0, args= 32, gp= 0
	.mask	0x80070000,-4
	.fmask	0x00000000,0
	addiu	$sp,$sp,-48
	sw	$31,44($sp)
	sw	$18,40($sp)
	sw	$17,36($sp)
	sw	$16,32($sp)
	lui	$17,%hi(_printk)
	lw	$2,%lo(_printk)($17)
	lui	$4,%hi($LC123)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$4,$4,%lo($LC123)
	.set	macro
	.set	reorder

#APP
 # 1147 "arch/mips/kernel/traps.c" 1
	mfc0	$6, $30
	
 # 0 "" 2
#NO_APP
	lw	$2,%lo(_printk)($17)
	lui	$4,%hi($LC124)
	addiu	$4,$4,%lo($LC124)
	.set	noreorder
	.set	nomacro
	jalr	$2
	li	$5,8			# 0x8
	.set	macro
	.set	reorder

#APP
 # 1148 "arch/mips/kernel/traps.c" 1
	mfc0	$16, $27
	
 # 0 "" 2
#NO_APP
	lw	$2,%lo(_printk)($17)
	lui	$4,%hi($LC125)
	addiu	$4,$4,%lo($LC125)
	.set	noreorder
	.set	nomacro
	jalr	$2
	move	$5,$16
	.set	macro
	.set	reorder

	ext	$3,$16,30,1
	.set	noreorder
	.set	nomacro
	beq	$3,$0,$L357
	lw	$2,%lo(_printk)($17)
	.set	macro
	.set	reorder

	lui	$5,%hi($LC113)
	addiu	$5,$5,%lo($LC113)
$L346:
	.set	noreorder
	.set	nomacro
	bltz	$16,$L365
	lui	$6,%hi($LC115)
	.set	macro
	.set	reorder

$L358:
	lui	$6,%hi($LC116)
	addiu	$6,$6,%lo($LC116)
$L347:
	lui	$4,%hi($LC126)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$4,$4,%lo($LC126)
	.set	macro
	.set	reorder

	lui	$2,%hi(_printk)
	ext	$3,$16,29,1
	.set	noreorder
	.set	nomacro
	beq	$3,$0,$L359
	lw	$2,%lo(_printk)($2)
	.set	macro
	.set	reorder

	lui	$5,%hi($LC117)
	addiu	$5,$5,%lo($LC117)
$L348:
	ext	$3,$16,28,1
	.set	noreorder
	.set	nomacro
	beq	$3,$0,$L360
	lui	$6,%hi($LC26)
	.set	macro
	.set	reorder

	lui	$6,%hi($LC118)
	addiu	$6,$6,%lo($LC118)
$L349:
	ext	$3,$16,26,1
	.set	noreorder
	.set	nomacro
	beq	$3,$0,$L361
	lui	$7,%hi($LC26)
	.set	macro
	.set	reorder

	lui	$7,%hi($LC119)
	addiu	$7,$7,%lo($LC119)
$L350:
	ext	$3,$16,25,1
	.set	noreorder
	.set	nomacro
	beq	$3,$0,$L362
	lui	$8,%hi($LC26)
	.set	macro
	.set	reorder

	lui	$8,%hi($LC120)
	addiu	$8,$8,%lo($LC120)
$L351:
	ext	$3,$16,24,1
	.set	noreorder
	.set	nomacro
	beq	$3,$0,$L363
	lui	$4,%hi($LC26)
	.set	macro
	.set	reorder

	lui	$4,%hi($LC121)
	addiu	$4,$4,%lo($LC121)
$L352:
	li	$17,8388608			# 0x800000
	and	$17,$16,$17
	.set	noreorder
	.set	nomacro
	beq	$17,$0,$L364
	lui	$3,%hi($LC26)
	.set	macro
	.set	reorder

	lui	$3,%hi($LC122)
	addiu	$3,$3,%lo($LC122)
$L353:
	ext	$9,$16,22,1
	beq	$9,$0,$L354
	sw	$8,16($sp)
	sw	$4,20($sp)
	sw	$3,24($sp)
	lui	$3,%hi($LC128)
	addiu	$3,$3,%lo($LC128)
	sw	$3,28($sp)
	lui	$4,%hi($LC127)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$4,$4,%lo($LC127)
	.set	macro
	.set	reorder

	lui	$18,%hi(_printk)
	lw	$2,%lo(_printk)($18)
	lui	$4,%hi($LC129)
	addiu	$4,$4,%lo($LC129)
	.set	noreorder
	.set	nomacro
	jalr	$2
	ext	$5,$16,0,22
	.set	macro
	.set	reorder

#APP
 # 1166 "arch/mips/kernel/traps.c" 1
	.set	mips32
	mfc0	$6, $26, 1
	.set	mips0
	
 # 0 "" 2
#NO_APP
	lw	$2,%lo(_printk)($18)
	lui	$4,%hi($LC130)
	addiu	$4,$4,%lo($LC130)
	.set	noreorder
	.set	nomacro
	jalr	$2
	li	$5,8			# 0x8
	.set	macro
	.set	reorder

$L356:
	bne	$17,$0,$L366
	lui	$4,%hi($LC132)
$L367:
	.set	noreorder
	.set	nomacro
	jal	panic
	addiu	$4,$4,%lo($LC132)
	.set	macro
	.set	reorder

$L354:
	sw	$8,16($sp)
	sw	$4,20($sp)
	sw	$3,24($sp)
	lui	$3,%hi($LC26)
	addiu	$3,$3,%lo($LC26)
	sw	$3,28($sp)
	lui	$4,%hi($LC127)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$4,$4,%lo($LC127)
	.set	macro
	.set	reorder

	lui	$2,%hi(_printk)
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC129)
	addiu	$4,$4,%lo($LC129)
	.set	noreorder
	.set	nomacro
	jalr	$2
	ext	$5,$16,0,22
	.set	macro
	.set	reorder

	j	$L356
$L364:
	.set	noreorder
	.set	nomacro
	j	$L353
	addiu	$3,$3,%lo($LC26)
	.set	macro
	.set	reorder

$L363:
	.set	noreorder
	.set	nomacro
	j	$L352
	addiu	$4,$4,%lo($LC26)
	.set	macro
	.set	reorder

$L362:
	.set	noreorder
	.set	nomacro
	j	$L351
	addiu	$8,$8,%lo($LC26)
	.set	macro
	.set	reorder

$L361:
	.set	noreorder
	.set	nomacro
	j	$L350
	addiu	$7,$7,%lo($LC26)
	.set	macro
	.set	reorder

$L360:
	.set	noreorder
	.set	nomacro
	j	$L349
	addiu	$6,$6,%lo($LC26)
	.set	macro
	.set	reorder

$L359:
	lui	$5,%hi($LC26)
	.set	noreorder
	.set	nomacro
	j	$L348
	addiu	$5,$5,%lo($LC26)
	.set	macro
	.set	reorder

$L357:
	lui	$5,%hi($LC114)
	.set	noreorder
	.set	nomacro
	j	$L346
	addiu	$5,$5,%lo($LC114)
	.set	macro
	.set	reorder

$L366:
#APP
 # 1169 "arch/mips/kernel/traps.c" 1
	.set	mips32
	mfc0	$6, $27, 1
	.set	mips0
	
 # 0 "" 2
#NO_APP
	lui	$2,%hi(_printk)
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC131)
	addiu	$4,$4,%lo($LC131)
	.set	noreorder
	.set	nomacro
	jalr	$2
	li	$5,8			# 0x8
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L367
	lui	$4,%hi($LC132)
	.set	macro
	.set	reorder

$L365:
	.set	noreorder
	.set	nomacro
	j	$L347
	addiu	$6,$6,%lo($LC115)
	.set	macro
	.set	reorder

	.end	cache_parity_error
	.size	cache_parity_error, .-cache_parity_error
	.section	.text.unlikely.cache_parity_error
$LCOLDE133:
	.section	.text.cache_parity_error
$LHOTE133:
	.section	.rodata.str1.4
	.align	2
$LC134:
	.ascii	"<7>SDBBP EJTAG debug exception - not handled yet, just i"
	.ascii	"gnored!\012\000"
	.align	2
$LC135:
	.ascii	"<7>c0_depc = %0*lx, DEBUG = %08x\012\000"
	.section	.text.unlikely.ejtag_exception_handler,"ax",@progbits
	.align	2
$LCOLDB136:
	.section	.text.ejtag_exception_handler,"ax",@progbits
$LHOTB136:
	.align	2
	.align	5
	.globl	ejtag_exception_handler
	.set	nomips16
	.ent	ejtag_exception_handler
	.type	ejtag_exception_handler, @function
ejtag_exception_handler:
	.frame	$sp,40,$31		# vars= 0, regs= 5/0, args= 16, gp= 0
	.mask	0x800f0000,-4
	.fmask	0x00000000,0
	addiu	$sp,$sp,-40
	sw	$31,36($sp)
	sw	$19,32($sp)
	sw	$18,28($sp)
	sw	$17,24($sp)
	sw	$16,20($sp)
	move	$19,$4
	lui	$16,%hi(_printk)
	lw	$2,%lo(_printk)($16)
	lui	$4,%hi($LC134)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$4,$4,%lo($LC134)
	.set	macro
	.set	reorder

#APP
 # 1186 "arch/mips/kernel/traps.c" 1
	mfc0	$17, $24
	
 # 0 "" 2
 # 1187 "arch/mips/kernel/traps.c" 1
	mfc0	$18, $23
	
 # 0 "" 2
#NO_APP
	lw	$2,%lo(_printk)($16)
	lui	$4,%hi($LC135)
	addiu	$4,$4,%lo($LC135)
	li	$5,8			# 0x8
	move	$6,$17
	.set	noreorder
	.set	nomacro
	jalr	$2
	move	$7,$18
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	bltz	$18,$L371
	addiu	$2,$17,4
	.set	macro
	.set	reorder

$L370:
#APP
 # 1203 "arch/mips/kernel/traps.c" 1
	mtc0	$2, $24
	
 # 0 "" 2
#NO_APP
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
$L371:
	lw	$16,172($19)
	sw	$17,172($19)
	.set	noreorder
	.set	nomacro
	jal	__compute_return_epc
	move	$4,$19
	.set	macro
	.set	reorder

	lw	$2,172($19)
	.set	noreorder
	.set	nomacro
	j	$L370
	sw	$16,172($19)
	.set	macro
	.set	reorder

	.end	ejtag_exception_handler
	.size	ejtag_exception_handler, .-ejtag_exception_handler
	.section	.text.unlikely.ejtag_exception_handler
$LCOLDE136:
	.section	.text.ejtag_exception_handler
$LHOTE136:
	.section	.rodata.str1.4
	.align	2
$LC137:
	.ascii	"HardwareWatchDog - NMI taken!!!!\012\000"
	.align	2
$LC138:
	.ascii	"<current pid %d name %s>\012\000"
	.align	2
$LC139:
	.ascii	"<no current found>\012\000"
	.align	2
$LC140:
	.ascii	"HardwareWatchDog\000"
	.section	.text.unlikely.nmi_exception_handler,"ax",@progbits
	.align	2
$LCOLDB141:
	.section	.text.nmi_exception_handler,"ax",@progbits
$LHOTB141:
	.align	2
	.align	5
	.globl	nmi_exception_handler
	.set	nomips16
	.ent	nmi_exception_handler
	.type	nmi_exception_handler, @function
nmi_exception_handler:
	.frame	$sp,24,$31		# vars= 0, regs= 2/0, args= 16, gp= 0
	.mask	0x80010000,-4
	.fmask	0x00000000,0
	addiu	$sp,$sp,-24
	sw	$31,20($sp)
	sw	$16,16($sp)
	sw	$4,24($sp)
#APP
 # 1222 "arch/mips/kernel/traps.c" 1
	mfc0	$2, $30
	
 # 0 "" 2
#NO_APP
	sw	$2,172($4)
	.set	noreorder
	.set	nomacro
	jal	bust_spinlocks
	li	$4,1			# 0x1
	.set	macro
	.set	reorder

	jal	ar7wdt_hw_trigger
	lui	$2,%hi(_printk)
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC137)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$4,$4,%lo($LC137)
	.set	macro
	.set	reorder

#APP
 # 1228 "arch/mips/kernel/traps.c" 1
	mfc0	$3, $12
	
 # 0 "" 2
#NO_APP
	li	$2,-4784128			# 0xffffffffffb70000
	ori	$2,$2,0xfffe
	and	$2,$3,$2
#APP
 # 1232 "arch/mips/kernel/traps.c" 1
	mtc0	$2, $12
	
 # 0 "" 2
#NO_APP
	lw	$16,0($28)
	.set	noreorder
	.set	nomacro
	beq	$16,$0,$L373
	lui	$2,%hi(_printk)
	.set	macro
	.set	reorder

	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC138)
	addiu	$4,$4,%lo($LC138)
	lw	$5,208($16)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$6,$16,492
	.set	macro
	.set	reorder

$L374:
	jal	restore_printk
	move	$4,$16
	.set	noreorder
	.set	nomacro
	jal	show_stacktrace
	addiu	$5,$sp,24
	.set	macro
	.set	reorder

	lui	$4,%hi($LC140)
	.set	noreorder
	.set	nomacro
	jal	panic
	addiu	$4,$4,%lo($LC140)
	.set	macro
	.set	reorder

$L373:
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC139)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$4,$4,%lo($LC139)
	.set	macro
	.set	reorder

	j	$L374
	.end	nmi_exception_handler
	.size	nmi_exception_handler, .-nmi_exception_handler
	.section	.text.unlikely.nmi_exception_handler
$LCOLDE141:
	.section	.text.nmi_exception_handler
$LHOTE141:
	.section	.text.unlikely.set_except_vector,"ax",@progbits
	.align	2
$LCOLDB142:
	.section	.text.set_except_vector,"ax",@progbits
$LHOTB142:
	.align	2
	.align	5
	.globl	set_except_vector
	.set	nomips16
	.ent	set_except_vector
	.type	set_except_vector, @function
set_except_vector:
	.frame	$sp,24,$31		# vars= 0, regs= 2/0, args= 16, gp= 0
	.mask	0x80010000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	addiu	$sp,$sp,-24
	sw	$31,20($sp)
	sw	$16,16($sp)
	sll	$3,$4,2
	lui	$2,%hi(exception_handlers)
	addiu	$2,$2,%lo(exception_handlers)
	addu	$2,$3,$2
	lw	$16,0($2)
	bne	$4,$0,$L376
	sw	$5,0($2)

	lui	$2,%hi(ebase)
	lw	$3,%lo(ebase)($2)
	ext	$5,$5,2,26
	li	$4,134217728			# 0x8000000
	or	$5,$5,$4
	sw	$5,512($3)
	lw	$5,%lo(ebase)($2)
	lui	$2,%hi(local_flush_icache_range)
	lw	$2,%lo(local_flush_icache_range)($2)
	addiu	$4,$5,512
	jalr	$2
	addiu	$5,$5,516

$L376:
	move	$2,$16
	lw	$31,20($sp)
	lw	$16,16($sp)
	j	$31
	addiu	$sp,$sp,24

	.set	macro
	.set	reorder
	.end	set_except_vector
	.size	set_except_vector, .-set_except_vector
	.section	.text.unlikely.set_except_vector
$LCOLDE142:
	.section	.text.set_except_vector
$LHOTE142:
	.section	.text.unlikely.set_vi_handler,"ax",@progbits
	.align	2
$LCOLDB143:
	.section	.text.set_vi_handler,"ax",@progbits
$LHOTB143:
	.align	2
	.align	5
	.globl	set_vi_handler
	.set	nomips16
	.ent	set_vi_handler
	.type	set_vi_handler, @function
set_vi_handler:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
#APP
 # 12 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bug.h" 1
	break 512
 # 0 "" 2
	.align	5
#NO_APP
$L378:
	j	$L378
	.end	set_vi_handler
	.size	set_vi_handler, .-set_vi_handler
	.section	.text.unlikely.set_vi_handler
$LCOLDE143:
	.section	.text.set_vi_handler
$LHOTE143:
	.section	.cpuinit.text,"ax",@progbits
	.align	2
$LCOLDB144:
	.text
	.align	2
$LHOTB144:
	.section	.cpuinit.text
	.align	2
	.globl	per_cpu_trap_init
	.set	nomips16
	.ent	per_cpu_trap_init
	.type	per_cpu_trap_init, @function
per_cpu_trap_init:
	.frame	$sp,24,$31		# vars= 0, regs= 1/0, args= 16, gp= 0
	.mask	0x80000000,-4
	.fmask	0x00000000,0
	addiu	$sp,$sp,-24
	sw	$31,20($sp)
	lui	$2,%hi(cpu_data+28)
	lw	$3,%lo(cpu_data+28)($2)
	xori	$5,$3,0x8
	li	$4,268435456			# 0x10000000
	li	$2,-1879048192			# 0xffffffff90000000
	movn	$2,$4,$5
	lui	$4,%hi(cpu_data+12)
	lw	$4,%lo(cpu_data+12)($4)
	andi	$5,$4,0x10
	.set	noreorder
	.set	nomacro
	beq	$5,$0,$L381
	li	$5,16777216			# 0x1000000
	.set	macro
	.set	reorder

	or	$2,$2,$5
$L381:
#APP
 # 1533 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsregs.h" 1
	mfc0	$6, $12
	
 # 0 "" 2
#NO_APP
	li	$5,144637952			# 0x89f0000
	ori	$5,$5,0xff1f
	and	$5,$6,$5
	or	$2,$5,$2
#APP
 # 1533 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsregs.h" 1
	mtc0	$2, $12
	
 # 0 "" 2
#NO_APP
	andi	$3,$3,0x140
	.set	noreorder
	.set	nomacro
	beq	$3,$0,$L382
	lui	$2,%hi(noulri)
	.set	macro
	.set	reorder

	lw	$5,%lo(noulri)($2)
	.set	noreorder
	.set	nomacro
	bne	$5,$0,$L383
	li	$2,15			# 0xf
	.set	macro
	.set	reorder

	lui	$2,%hi(cpu_data+8)
	lw	$2,%lo(cpu_data+8)($2)
	ext	$2,$2,21,1
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L383
	li	$2,15			# 0xf
	.set	macro
	.set	reorder

	li	$2,536870912			# 0x20000000
	addiu	$2,$2,15
$L383:
#APP
 # 1526 "arch/mips/kernel/traps.c" 1
	mtc0	$2, $7
	
 # 0 "" 2
#NO_APP
$L382:
	lui	$2,%hi(ebase)
	lw	$2,%lo(ebase)($2)
#APP
 # 1539 "arch/mips/kernel/traps.c" 1
	.set	mips32
	mtc0	$2, $15, 1
	.set	mips0
 # 0 "" 2
#NO_APP
	andi	$4,$4,0x20
	beq	$4,$0,$L384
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
	dla	$4, 1f					
	jr.hb	$4					
	.set	mips0					
1:							

 # 0 "" 2
 # 1534 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsregs.h" 1
	mfc0	$5, $13
	
 # 0 "" 2
#NO_APP
	li	$4,8388608			# 0x800000
	or	$4,$5,$4
#APP
 # 1534 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsregs.h" 1
	mtc0	$4, $13
	
 # 0 "" 2
#NO_APP
	andi	$2,$2,0x1
	beq	$2,$0,$L385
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
	j	$L385
$L384:
#APP
 # 1534 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsregs.h" 1
	mfc0	$4, $13
	
 # 0 "" 2
#NO_APP
	li	$2,8388608			# 0x800000
	or	$2,$4,$2
#APP
 # 1534 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsregs.h" 1
	mtc0	$2, $13
	
 # 0 "" 2
#NO_APP
$L385:
	.set	noreorder
	.set	nomacro
	beq	$3,$0,$L386
	li	$3,7			# 0x7
	.set	macro
	.set	reorder

#APP
 # 1559 "arch/mips/kernel/traps.c" 1
	.set	mips32
	mfc0	$2, $12, 1
	.set	mips0
	
 # 0 "" 2
#NO_APP
	srl	$2,$2,29
	lui	$3,%hi(cp0_compare_irq)
	sw	$2,%lo(cp0_compare_irq)($3)
#APP
 # 1560 "arch/mips/kernel/traps.c" 1
	.set	mips32
	mfc0	$3, $12, 1
	.set	mips0
	
 # 0 "" 2
#NO_APP
	ext	$3,$3,26,3
	lui	$4,%hi(cp0_perfcount_irq)
	.set	noreorder
	.set	nomacro
	bne	$3,$2,$L387
	sw	$3,%lo(cp0_perfcount_irq)($4)
	.set	macro
	.set	reorder

	li	$3,-1			# 0xffffffffffffffff
	.set	noreorder
	.set	nomacro
	j	$L387
	sw	$3,%lo(cp0_perfcount_irq)($4)
	.set	macro
	.set	reorder

$L386:
	lui	$2,%hi(cp0_compare_irq)
	sw	$3,%lo(cp0_compare_irq)($2)
	li	$3,-1			# 0xffffffffffffffff
	lui	$2,%hi(cp0_perfcount_irq)
	sw	$3,%lo(cp0_perfcount_irq)($2)
$L387:
	li	$3,256			# 0x100
	lui	$2,%hi(cpu_data+4)
	sw	$3,%lo(cpu_data+4)($2)
#APP
 # 1573 "arch/mips/kernel/traps.c" 1
	mtc0	$0, $4
	
 # 0 "" 2
#NO_APP
	lui	$3,%hi(swapper_pg_dir)
	addiu	$3,$3,%lo(swapper_pg_dir)
	lui	$2,%hi(pgd_current)
	sw	$3,%lo(pgd_current)($2)
	lui	$2,%hi(init_mm)
	addiu	$2,$2,%lo(init_mm)
#APP
 # 68 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/atomic.h" 1
		.set	mips3					
1:	ll	$3, 44($2)		# atomic_add		
	addu	$3, 1					
	sc	$3, 44($2)					
	beqz	$3, 2f					
	.subsection 2					
2:	b	1b					
	.previous					
	.set	mips0					

 # 0 "" 2
#NO_APP
	lw	$4,0($28)
	sw	$2,176($4)
	lw	$2,0($28)
	lw	$2,172($2)
#APP
 # 30 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bug.h" 1
	tne $0, $2, 512
 # 0 "" 2
#NO_APP
	jal	cpu_cache_init
	jal	tlb_init
	lw	$31,20($sp)
	.set	noreorder
	.set	nomacro
	j	$31
	addiu	$sp,$sp,24
	.set	macro
	.set	reorder

	.end	per_cpu_trap_init
	.size	per_cpu_trap_init, .-per_cpu_trap_init
$LCOLDE144:
	.text
$LHOTE144:
	.section	.cpuinit.text
	.section	.init.text
	.align	2
$LCOLDB145:
$LHOTB145:
	.align	2
	.globl	set_handler
	.set	nomips16
	.ent	set_handler
	.type	set_handler, @function
set_handler:
	.frame	$sp,32,$31		# vars= 0, regs= 4/0, args= 16, gp= 0
	.mask	0x80070000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	addiu	$sp,$sp,-32
	sw	$31,28($sp)
	sw	$18,24($sp)
	sw	$17,20($sp)
	sw	$16,16($sp)
	move	$17,$4
	move	$18,$6
	lui	$16,%hi(ebase)
	lw	$4,%lo(ebase)($16)
	jal	memcpy
	addu	$4,$17,$4

	lw	$2,%lo(ebase)($16)
	addu	$17,$17,$2
	lui	$2,%hi(local_flush_icache_range)
	lw	$2,%lo(local_flush_icache_range)($2)
	move	$4,$17
	jalr	$2
	addu	$5,$18,$17

	lw	$31,28($sp)
	lw	$18,24($sp)
	lw	$17,20($sp)
	lw	$16,16($sp)
	j	$31
	addiu	$sp,$sp,32

	.set	macro
	.set	reorder
	.end	set_handler
	.size	set_handler, .-set_handler
$LCOLDE145:
$LHOTE145:
	.section	.cpuinit.text
	.align	2
$LCOLDB146:
	.text
	.align	2
$LHOTB146:
	.section	.cpuinit.text
	.align	2
	.globl	set_uncached_handler
	.set	nomips16
	.ent	set_uncached_handler
	.type	set_uncached_handler, @function
set_uncached_handler:
	.frame	$sp,24,$31		# vars= 0, regs= 1/0, args= 16, gp= 0
	.mask	0x80000000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	addiu	$sp,$sp,-24
	sw	$31,20($sp)
	lui	$2,%hi(ebase)
	bne	$5,$0,$L393
	lw	$2,%lo(ebase)($2)

	lui	$4,%hi(panic_null_cerr)
	jal	panic
	addiu	$4,$4,%lo(panic_null_cerr)

$L393:
	ext	$2,$2,0,29
	li	$3,-1610612736			# 0xffffffffa0000000
	or	$2,$2,$3
	jal	memcpy
	addu	$4,$4,$2

	lw	$31,20($sp)
	j	$31
	addiu	$sp,$sp,24

	.set	macro
	.set	reorder
	.end	set_uncached_handler
	.size	set_uncached_handler, .-set_uncached_handler
$LCOLDE146:
	.text
$LHOTE146:
	.section	.cpuinit.text
	.section	.rodata.str1.4
	.align	2
$LC147:
	.ascii	"en\000"
	.align	2
$LC148:
	.ascii	"dis\000"
	.align	2
$LC149:
	.ascii	"[%s] cpu_has_ejtag \012\000"
	.align	2
$LC150:
	.ascii	"[%s] cpu_has_watch\012\000"
	.align	2
$LC151:
	.ascii	"[%s] cpu_has_divec\012\000"
	.align	2
$LC152:
	.ascii	"[%s] cpu_has_vtag_icache \012\000"
	.align	2
$LC153:
	.ascii	"[%s] cpu_has_fpu \012\000"
	.align	2
$LC154:
	.ascii	"[%s] cpu_has_mcheck\012\000"
	.align	2
$LC155:
	.ascii	"[%s] cpu_has_mipsmt\012\000"
	.align	2
$LC156:
	.ascii	"[%s] cpu_has_4kex\012\000"
	.align	2
$LC157:
	.ascii	"<6>Writing ErrCtl register=%08lx\012\000"
	.align	2
$LC158:
	.ascii	"<6>Readback ErrCtl register=%08lx\012\000"
	.align	2
$LC159:
	.ascii	"<6>Cache parity protection %sabled\012\000"
	.align	2
$LC160:
	.ascii	"<6>L2 cache parity protection %sabled\012\000"
	.align	2
$LC161:
	.ascii	"<6>Enable cache parity protection for MIPS 20KC/25KF CPU"
	.ascii	"s.\012\000"
	.section	.init.text
	.align	2
$LCOLDB162:
	.text
	.align	2
$LHOTB162:
	.section	.init.text
	.align	2
	.globl	trap_init
	.set	nomips16
	.ent	trap_init
	.type	trap_init, @function
trap_init:
	.frame	$sp,40,$31		# vars= 0, regs= 6/0, args= 16, gp= 0
	.mask	0x801f0000,-4
	.fmask	0x00000000,0
	addiu	$sp,$sp,-40
	sw	$31,36($sp)
	sw	$20,32($sp)
	sw	$19,28($sp)
	sw	$18,24($sp)
	sw	$17,20($sp)
	.set	noreorder
	.set	nomacro
	jal	check_wait
	sw	$16,16($sp)
	.set	macro
	.set	reorder

	lui	$2,%hi(cpu_wait)
	lw	$19,%lo(cpu_wait)($2)
	lui	$2,%hi(cpu_data+8)
	lw	$2,%lo(cpu_data+8)($2)
	andi	$2,$2,0x4000
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L440
	lui	$2,%hi(cpu_data+8)
	.set	macro
	.set	reorder

	lui	$2,%hi(_printk)
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC149)
	addiu	$4,$4,%lo($LC149)
	lui	$5,%hi(__func__.17724)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$5,$5,%lo(__func__.17724)
	.set	macro
	.set	reorder

	lui	$2,%hi(cpu_data+8)
$L440:
	lw	$2,%lo(cpu_data+8)($2)
	andi	$2,$2,0x100
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L441
	lui	$2,%hi(_printk)
	.set	macro
	.set	reorder

	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC150)
	addiu	$4,$4,%lo($LC150)
	lui	$5,%hi(__func__.17724)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$5,$5,%lo(__func__.17724)
	.set	macro
	.set	reorder

	lui	$2,%hi(_printk)
$L441:
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC151)
	addiu	$4,$4,%lo($LC151)
	lui	$5,%hi(__func__.17724)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$5,$5,%lo(__func__.17724)
	.set	macro
	.set	reorder

	lui	$2,%hi(cpu_data+45)
	lbu	$2,%lo(cpu_data+45)($2)
	andi	$2,$2,0x2
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L442
	lui	$2,%hi(cpu_data+8)
	.set	macro
	.set	reorder

	lui	$2,%hi(_printk)
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC152)
	addiu	$4,$4,%lo($LC152)
	lui	$5,%hi(__func__.17724)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$5,$5,%lo(__func__.17724)
	.set	macro
	.set	reorder

	lui	$2,%hi(cpu_data+8)
$L442:
	lw	$2,%lo(cpu_data+8)($2)
	andi	$2,$2,0x20
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L443
	lui	$2,%hi(_printk)
	.set	macro
	.set	reorder

	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC153)
	addiu	$4,$4,%lo($LC153)
	lui	$5,%hi(__func__.17724)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$5,$5,%lo(__func__.17724)
	.set	macro
	.set	reorder

	lui	$2,%hi(_printk)
$L443:
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC154)
	addiu	$4,$4,%lo($LC154)
	lui	$5,%hi(__func__.17724)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$5,$5,%lo(__func__.17724)
	.set	macro
	.set	reorder

	lui	$2,%hi(cpu_data+12)
	lw	$2,%lo(cpu_data+12)($2)
	andi	$2,$2,0x20
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L444
	lui	$2,%hi(_printk)
	.set	macro
	.set	reorder

	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC155)
	addiu	$4,$4,%lo($LC155)
	lui	$5,%hi(__func__.17724)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$5,$5,%lo(__func__.17724)
	.set	macro
	.set	reorder

	lui	$2,%hi(_printk)
$L444:
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC156)
	addiu	$4,$4,%lo($LC156)
	lui	$5,%hi(__func__.17724)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$5,$5,%lo(__func__.17724)
	.set	macro
	.set	reorder

	li	$4,768			# 0x300
	li	$5,65536			# 0x10000
	.set	noreorder
	.set	nomacro
	jal	__alloc_bootmem
	move	$6,$0
	.set	macro
	.set	reorder

	lui	$3,%hi(ebase)
	.set	noreorder
	.set	nomacro
	jal	per_cpu_trap_init
	sw	$2,%lo(ebase)($3)
	.set	macro
	.set	reorder

	li	$4,384			# 0x180
	lui	$5,%hi(except_vec3_generic)
	addiu	$5,$5,%lo(except_vec3_generic)
	.set	noreorder
	.set	nomacro
	jal	set_handler
	li	$6,128			# 0x80
	.set	macro
	.set	reorder

	move	$16,$0
	lui	$17,%hi(handle_reserved)
	addiu	$17,$17,%lo(handle_reserved)
	li	$18,32			# 0x20
	move	$4,$16
$L445:
	.set	noreorder
	.set	nomacro
	jal	set_except_vector
	move	$5,$17
	.set	macro
	.set	reorder

	addiu	$16,$16,1
	.set	noreorder
	.set	nomacro
	bne	$16,$18,$L445
	move	$4,$16
	.set	macro
	.set	reorder

	lui	$2,%hi(cpu_data+8)
	lw	$2,%lo(cpu_data+8)($2)
	andi	$2,$2,0x4000
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L446
	lui	$2,%hi(cpu_data+8)
	.set	macro
	.set	reorder

	lui	$2,%hi(board_ejtag_handler_setup)
	lw	$2,%lo(board_ejtag_handler_setup)($2)
	beq	$2,$0,$L401
	jalr	$2
$L401:
	lui	$2,%hi(cpu_data+8)
$L446:
	lw	$2,%lo(cpu_data+8)($2)
	andi	$2,$2,0x100
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L447
	li	$4,512			# 0x200
	.set	macro
	.set	reorder

	li	$4,23			# 0x17
	lui	$5,%hi(handle_watch)
	.set	noreorder
	.set	nomacro
	jal	set_except_vector
	addiu	$5,$5,%lo(handle_watch)
	.set	macro
	.set	reorder

	li	$4,512			# 0x200
$L447:
	lui	$5,%hi(except_vec4)
	addiu	$5,$5,%lo(except_vec4)
	.set	noreorder
	.set	nomacro
	jal	set_handler
	li	$6,8			# 0x8
	.set	macro
	.set	reorder

	lui	$2,%hi(cpu_data+24)
	lw	$2,%lo(cpu_data+24)($2)
	li	$3,65			# 0x41
	.set	noreorder
	.set	nomacro
	beq	$2,$3,$L405
	sltu	$3,$2,66
	.set	macro
	.set	reorder

	beq	$3,$0,$L407
	addiu	$2,$2,-51
	sltu	$2,$2,4
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L439
	lui	$2,%hi(board_be_init)
	.set	macro
	.set	reorder

	j	$L437
$L407:
	sltu	$2,$2,68
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L403
	lui	$2,%hi(_printk)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L438
	lw	$2,%lo(_printk)($2)
	.set	macro
	.set	reorder

$L437:
#APP
 # 1073 "arch/mips/kernel/traps.c" 1
	mfc0	$16, $26
	
 # 0 "" 2
#NO_APP
	li	$2,2139029504			# 0x7f7f0000
	ori	$2,$2,0xffff
	and	$16,$16,$2
	li	$2,-2147483648			# 0xffffffff80000000
	or	$2,$16,$2
#APP
 # 1077 "arch/mips/kernel/traps.c" 1
	mtc0	$2, $26
	
 # 0 "" 2
 # 66 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/hazards.h" 1
	back_to_back_c0_hazard
 # 0 "" 2
 # 1079 "arch/mips/kernel/traps.c" 1
	mfc0	$17, $26
	
 # 0 "" 2
#NO_APP
	li	$3,-2147483648			# 0xffffffff80000000
	and	$17,$17,$3
	li	$3,8388608			# 0x800000
	or	$3,$16,$3
#APP
 # 1082 "arch/mips/kernel/traps.c" 1
	mtc0	$3, $26
	
 # 0 "" 2
 # 66 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/hazards.h" 1
	back_to_back_c0_hazard
 # 0 "" 2
 # 1084 "arch/mips/kernel/traps.c" 1
	mfc0	$18, $26
	
 # 0 "" 2
#NO_APP
	li	$4,8388608			# 0x800000
	.set	noreorder
	.set	nomacro
	beq	$17,$0,$L408
	and	$18,$18,$4
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	beq	$18,$0,$L409
	lui	$3,%hi(l1parity)
	.set	macro
	.set	reorder

	lw	$3,%lo(l1parity)($3)
	movz	$2,$16,$3
	lui	$4,%hi(l2parity)
	lw	$4,%lo(l2parity)($4)
	.set	noreorder
	.set	nomacro
	beq	$3,$4,$L411
	move	$16,$2
	.set	macro
	.set	reorder

	li	$16,8388608			# 0x800000
	.set	noreorder
	.set	nomacro
	j	$L411
	or	$16,$2,$16
	.set	macro
	.set	reorder

$L409:
	lw	$3,%lo(l1parity)($3)
	.set	noreorder
	.set	nomacro
	j	$L411
	movn	$16,$2,$3
	.set	macro
	.set	reorder

$L408:
	.set	noreorder
	.set	nomacro
	beq	$18,$0,$L448
	lui	$2,%hi(_printk)
	.set	macro
	.set	reorder

	lui	$2,%hi(l2parity)
	lw	$2,%lo(l2parity)($2)
	movn	$16,$3,$2
$L411:
	lui	$2,%hi(_printk)
$L448:
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC157)
	addiu	$4,$4,%lo($LC157)
	.set	noreorder
	.set	nomacro
	jalr	$2
	move	$5,$16
	.set	macro
	.set	reorder

#APP
 # 1103 "arch/mips/kernel/traps.c" 1
	mtc0	$16, $26
	
 # 0 "" 2
 # 66 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/hazards.h" 1
	back_to_back_c0_hazard
 # 0 "" 2
 # 1105 "arch/mips/kernel/traps.c" 1
	mfc0	$16, $26
	
 # 0 "" 2
#NO_APP
	move	$20,$16
	lui	$2,%hi(_printk)
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC158)
	addiu	$4,$4,%lo($LC158)
	.set	noreorder
	.set	nomacro
	jalr	$2
	move	$5,$16
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	beq	$17,$0,$L412
	lui	$2,%hi(_printk)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	bgez	$16,$L428
	lw	$2,%lo(_printk)($2)
	.set	macro
	.set	reorder

	lui	$5,%hi($LC147)
	.set	noreorder
	.set	nomacro
	j	$L413
	addiu	$5,$5,%lo($LC147)
	.set	macro
	.set	reorder

$L428:
	lui	$5,%hi($LC148)
	addiu	$5,$5,%lo($LC148)
$L413:
	lui	$4,%hi($LC159)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$4,$4,%lo($LC159)
	.set	macro
	.set	reorder

$L412:
	.set	noreorder
	.set	nomacro
	beq	$18,$0,$L439
	lui	$2,%hi(board_be_init)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	beq	$17,$0,$L449
	lui	$2,%hi(_printk)
	.set	macro
	.set	reorder

	lui	$2,%hi(l1parity)
	lw	$2,%lo(l1parity)($2)
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L449
	lui	$2,%hi(_printk)
	.set	macro
	.set	reorder

	li	$20,8388608			# 0x800000
	xor	$20,$16,$20
$L449:
	ext	$20,$20,23,1
	.set	noreorder
	.set	nomacro
	beq	$20,$0,$L429
	lw	$2,%lo(_printk)($2)
	.set	macro
	.set	reorder

	lui	$5,%hi($LC147)
	.set	noreorder
	.set	nomacro
	j	$L415
	addiu	$5,$5,%lo($LC147)
	.set	macro
	.set	reorder

$L429:
	lui	$5,%hi($LC148)
	addiu	$5,$5,%lo($LC148)
$L415:
	lui	$4,%hi($LC160)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$4,$4,%lo($LC160)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L439
	lui	$2,%hi(board_be_init)
	.set	macro
	.set	reorder

$L405:
	li	$2,-2147483648			# 0xffffffff80000000
#APP
 # 1122 "arch/mips/kernel/traps.c" 1
	mtc0	$2, $26
	
 # 0 "" 2
 # 66 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/hazards.h" 1
	back_to_back_c0_hazard
 # 0 "" 2
#NO_APP
	lui	$2,%hi(_printk)
	lw	$2,%lo(_printk)($2)
#APP
 # 1126 "arch/mips/kernel/traps.c" 1
	mfc0	$3, $26
	
 # 0 "" 2
#NO_APP
	.set	noreorder
	.set	nomacro
	bgez	$3,$L430
	lui	$5,%hi($LC147)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L416
	addiu	$5,$5,%lo($LC147)
	.set	macro
	.set	reorder

$L430:
	lui	$5,%hi($LC148)
	addiu	$5,$5,%lo($LC148)
$L416:
	lui	$4,%hi($LC159)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$4,$4,%lo($LC159)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L439
	lui	$2,%hi(board_be_init)
	.set	macro
	.set	reorder

$L438:
	lui	$4,%hi($LC161)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$4,$4,%lo($LC161)
	.set	macro
	.set	reorder

#APP
 # 1533 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsregs.h" 1
	mfc0	$3, $12
	
 # 0 "" 2
#NO_APP
	li	$2,-131072			# 0xfffffffffffe0000
	ori	$2,$2,0xffff
	and	$2,$3,$2
#APP
 # 1533 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsregs.h" 1
	mtc0	$2, $12
	
 # 0 "" 2
#NO_APP
$L403:
	lui	$2,%hi(board_be_init)
$L439:
	lw	$2,%lo(board_be_init)($2)
	beq	$2,$0,$L417
	jalr	$2
$L417:
	lui	$2,%hi(r4k_wait)
	addiu	$2,$2,%lo(r4k_wait)
	bne	$19,$2,$L431
	lui	$5,%hi(rollback_handle_int)
	.set	noreorder
	.set	nomacro
	j	$L418
	addiu	$5,$5,%lo(rollback_handle_int)
	.set	macro
	.set	reorder

$L431:
	lui	$5,%hi(handle_int)
	addiu	$5,$5,%lo(handle_int)
$L418:
	.set	noreorder
	.set	nomacro
	jal	set_except_vector
	move	$4,$0
	.set	macro
	.set	reorder

	li	$4,1			# 0x1
	lui	$5,%hi(handle_tlbm)
	.set	noreorder
	.set	nomacro
	jal	set_except_vector
	addiu	$5,$5,%lo(handle_tlbm)
	.set	macro
	.set	reorder

	li	$4,2			# 0x2
	lui	$5,%hi(handle_tlbl)
	.set	noreorder
	.set	nomacro
	jal	set_except_vector
	addiu	$5,$5,%lo(handle_tlbl)
	.set	macro
	.set	reorder

	li	$4,3			# 0x3
	lui	$5,%hi(handle_tlbs)
	.set	noreorder
	.set	nomacro
	jal	set_except_vector
	addiu	$5,$5,%lo(handle_tlbs)
	.set	macro
	.set	reorder

	li	$4,4			# 0x4
	lui	$5,%hi(handle_adel)
	.set	noreorder
	.set	nomacro
	jal	set_except_vector
	addiu	$5,$5,%lo(handle_adel)
	.set	macro
	.set	reorder

	li	$4,5			# 0x5
	lui	$5,%hi(handle_ades)
	.set	noreorder
	.set	nomacro
	jal	set_except_vector
	addiu	$5,$5,%lo(handle_ades)
	.set	macro
	.set	reorder

	li	$4,6			# 0x6
	lui	$5,%hi(handle_ibe)
	.set	noreorder
	.set	nomacro
	jal	set_except_vector
	addiu	$5,$5,%lo(handle_ibe)
	.set	macro
	.set	reorder

	li	$4,7			# 0x7
	lui	$5,%hi(handle_dbe)
	.set	noreorder
	.set	nomacro
	jal	set_except_vector
	addiu	$5,$5,%lo(handle_dbe)
	.set	macro
	.set	reorder

	li	$4,8			# 0x8
	lui	$5,%hi(handle_sys)
	.set	noreorder
	.set	nomacro
	jal	set_except_vector
	addiu	$5,$5,%lo(handle_sys)
	.set	macro
	.set	reorder

	li	$4,9			# 0x9
	lui	$5,%hi(handle_bp)
	.set	noreorder
	.set	nomacro
	jal	set_except_vector
	addiu	$5,$5,%lo(handle_bp)
	.set	macro
	.set	reorder

	lui	$2,%hi(rdhwr_noopt)
	lw	$2,%lo(rdhwr_noopt)($2)
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L432
	lui	$2,%hi(cpu_data+45)
	.set	macro
	.set	reorder

	lbu	$2,%lo(cpu_data+45)($2)
	andi	$2,$2,0x2
	beq	$2,$0,$L433
	lui	$5,%hi(handle_ri_rdhwr_vivt)
	.set	noreorder
	.set	nomacro
	j	$L419
	addiu	$5,$5,%lo(handle_ri_rdhwr_vivt)
	.set	macro
	.set	reorder

$L432:
	lui	$5,%hi(handle_ri)
	.set	noreorder
	.set	nomacro
	j	$L419
	addiu	$5,$5,%lo(handle_ri)
	.set	macro
	.set	reorder

$L433:
	lui	$5,%hi(handle_ri_rdhwr)
	addiu	$5,$5,%lo(handle_ri_rdhwr)
$L419:
	.set	noreorder
	.set	nomacro
	jal	set_except_vector
	li	$4,10			# 0xa
	.set	macro
	.set	reorder

	li	$4,11			# 0xb
	lui	$5,%hi(handle_cpu)
	.set	noreorder
	.set	nomacro
	jal	set_except_vector
	addiu	$5,$5,%lo(handle_cpu)
	.set	macro
	.set	reorder

	li	$4,12			# 0xc
	lui	$5,%hi(handle_ov)
	.set	noreorder
	.set	nomacro
	jal	set_except_vector
	addiu	$5,$5,%lo(handle_ov)
	.set	macro
	.set	reorder

	li	$4,13			# 0xd
	lui	$5,%hi(handle_tr)
	.set	noreorder
	.set	nomacro
	jal	set_except_vector
	addiu	$5,$5,%lo(handle_tr)
	.set	macro
	.set	reorder

	lui	$2,%hi(board_nmi_handler_setup)
	lw	$2,%lo(board_nmi_handler_setup)($2)
	beq	$2,$0,$L420
	jalr	$2
$L420:
	lui	$2,%hi(cpu_data+8)
	lw	$2,%lo(cpu_data+8)($2)
	andi	$2,$2,0x20
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L450
	li	$4,22			# 0x16
	.set	macro
	.set	reorder

	li	$4,15			# 0xf
	lui	$5,%hi(handle_fpe)
	.set	noreorder
	.set	nomacro
	jal	set_except_vector
	addiu	$5,$5,%lo(handle_fpe)
	.set	macro
	.set	reorder

	li	$4,22			# 0x16
$L450:
	lui	$5,%hi(handle_mdmx)
	.set	noreorder
	.set	nomacro
	jal	set_except_vector
	addiu	$5,$5,%lo(handle_mdmx)
	.set	macro
	.set	reorder

	li	$4,24			# 0x18
	lui	$5,%hi(handle_mcheck)
	.set	noreorder
	.set	nomacro
	jal	set_except_vector
	addiu	$5,$5,%lo(handle_mcheck)
	.set	macro
	.set	reorder

	lui	$2,%hi(cpu_data+12)
	lw	$2,%lo(cpu_data+12)($2)
	andi	$2,$2,0x20
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L451
	li	$4,26			# 0x1a
	.set	macro
	.set	reorder

	li	$4,25			# 0x19
	lui	$5,%hi(handle_mt)
	.set	noreorder
	.set	nomacro
	jal	set_except_vector
	addiu	$5,$5,%lo(handle_mt)
	.set	macro
	.set	reorder

	li	$4,26			# 0x1a
$L451:
	lui	$5,%hi(handle_dsp)
	.set	noreorder
	.set	nomacro
	jal	set_except_vector
	addiu	$5,$5,%lo(handle_dsp)
	.set	macro
	.set	reorder

	lui	$2,%hi(ebase)
	lw	$4,%lo(ebase)($2)
	addiu	$4,$4,384
	lui	$5,%hi(except_vec3_generic)
	addiu	$5,$5,%lo(except_vec3_generic)
	.set	noreorder
	.set	nomacro
	jal	memcpy
	li	$6,128			# 0x80
	.set	macro
	.set	reorder

	lui	$2,%hi(cpu_data+8)
	lw	$2,%lo(cpu_data+8)($2)
	andi	$2,$2,0x20
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L423
	lui	$3,%hi(fpu_emulator_save_context)
	.set	macro
	.set	reorder

	lui	$3,%hi(_save_fp_context)
	addiu	$3,$3,%lo(_save_fp_context)
	lui	$2,%hi(save_fp_context)
	sw	$3,%lo(save_fp_context)($2)
	lui	$3,%hi(_restore_fp_context)
	addiu	$3,$3,%lo(_restore_fp_context)
	lui	$2,%hi(restore_fp_context)
	.set	noreorder
	.set	nomacro
	j	$L424
	sw	$3,%lo(restore_fp_context)($2)
	.set	macro
	.set	reorder

$L423:
	addiu	$3,$3,%lo(fpu_emulator_save_context)
	lui	$2,%hi(save_fp_context)
	sw	$3,%lo(save_fp_context)($2)
	lui	$3,%hi(fpu_emulator_restore_context)
	addiu	$3,$3,%lo(fpu_emulator_restore_context)
	lui	$2,%hi(restore_fp_context)
	sw	$3,%lo(restore_fp_context)($2)
$L424:
	lui	$2,%hi(ebase)
	lw	$5,%lo(ebase)($2)
	lui	$2,%hi(local_flush_icache_range)
	lw	$2,%lo(local_flush_icache_range)($2)
	move	$4,$5
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$5,$5,1024
	.set	macro
	.set	reorder

	jal	flush_tlb_handlers
	lui	$4,%hi(__start___dbe_table)
	addiu	$4,$4,%lo(__start___dbe_table)
	lui	$5,%hi(__stop___dbe_table)
	.set	noreorder
	.set	nomacro
	jal	sort_extable
	addiu	$5,$5,%lo(__stop___dbe_table)
	.set	macro
	.set	reorder

	lw	$31,36($sp)
	lw	$20,32($sp)
	lw	$19,28($sp)
	lw	$18,24($sp)
	lw	$17,20($sp)
	lw	$16,16($sp)
	.set	noreorder
	.set	nomacro
	j	$31
	addiu	$sp,$sp,40
	.set	macro
	.set	reorder

	.end	trap_init
	.size	trap_init, .-trap_init
$LCOLDE162:
	.text
$LHOTE162:
	.section	.init.text
	.section	.init.setup,"aw",@progbits
	.align	2
	.type	__setup_set_rdhwr_noopt, @object
	.size	__setup_set_rdhwr_noopt, 12
__setup_set_rdhwr_noopt:
	.word	__setup_str_set_rdhwr_noopt
	.word	set_rdhwr_noopt
	.word	0
	.align	2
	.type	__setup_ulri_disable, @object
	.size	__setup_ulri_disable, 12
__setup_ulri_disable:
	.word	__setup_str_ulri_disable
	.word	ulri_disable
	.word	0
	.section	__ksymtab_gpl,"a",@progbits
	.align	2
	.type	__ksymtab_cp0_perfcount_irq, @object
	.size	__ksymtab_cp0_perfcount_irq, 8
__ksymtab_cp0_perfcount_irq:
	.word	cp0_perfcount_irq
	.word	__kstrtab_cp0_perfcount_irq
	.globl	cp0_perfcount_irq
	.section	.bss,"aw",@nobits
	.align	2
	.type	cp0_perfcount_irq, @object
	.size	cp0_perfcount_irq, 4
cp0_perfcount_irq:
	.space	4
	.globl	cp0_compare_irq
	.align	2
	.type	cp0_compare_irq, @object
	.size	cp0_compare_irq, 4
cp0_compare_irq:
	.space	4
	.globl	restore_fp_context
	.align	2
	.type	restore_fp_context, @object
	.size	restore_fp_context, 4
restore_fp_context:
	.space	4
	.globl	save_fp_context
	.align	2
	.type	save_fp_context, @object
	.size	save_fp_context, 4
save_fp_context:
	.space	4
	.globl	vi_handlers
	.align	2
	.type	vi_handlers, @object
	.size	vi_handlers, 256
vi_handlers:
	.space	256
	.globl	exception_handlers
	.align	2
	.type	exception_handlers, @object
	.size	exception_handlers, 128
exception_handlers:
	.space	128
	.globl	ebase
	.align	2
	.type	ebase, @object
	.size	ebase, 4
ebase:
	.space	4
	.section	.init.setup
	.align	2
	.type	__setup_nol2parity, @object
	.size	__setup_nol2parity, 12
__setup_nol2parity:
	.word	__setup_str_nol2parity
	.word	nol2parity
	.word	0
	.align	2
	.type	__setup_nol1parity, @object
	.size	__setup_nol1parity, 12
__setup_nol1parity:
	.word	__setup_str_nol1parity
	.word	nol1parity
	.word	0
	.globl	ll_bit
	.section	.bss
	.align	2
	.type	ll_bit, @object
	.size	ll_bit, 4
ll_bit:
	.space	4
	.section	__ksymtab,"a",@progbits
	.align	2
	.type	__ksymtab_dump_stack, @object
	.size	__ksymtab_dump_stack, 8
__ksymtab_dump_stack:
	.word	dump_stack
	.word	__kstrtab_dump_stack
	.section	.init.setup
	.align	2
	.type	__setup_set_raw_show_trace, @object
	.size	__setup_set_raw_show_trace, 12
__setup_set_raw_show_trace:
	.word	__setup_str_set_raw_show_trace
	.word	set_raw_show_trace
	.word	0
	.globl	raw_show_trace
	.section	.bss
	.align	2
	.type	raw_show_trace, @object
	.size	raw_show_trace, 4
raw_show_trace:
	.space	4
	.globl	board_bind_eic_interrupt
	.align	2
	.type	board_bind_eic_interrupt, @object
	.size	board_bind_eic_interrupt, 4
board_bind_eic_interrupt:
	.space	4
	.globl	board_ejtag_handler_setup
	.align	2
	.type	board_ejtag_handler_setup, @object
	.size	board_ejtag_handler_setup, 4
board_ejtag_handler_setup:
	.space	4
	.globl	board_nmi_handler_setup
	.align	2
	.type	board_nmi_handler_setup, @object
	.size	board_nmi_handler_setup, 4
board_nmi_handler_setup:
	.space	4
	.globl	board_be_handler
	.align	2
	.type	board_be_handler, @object
	.size	board_be_handler, 4
board_be_handler:
	.space	4
	.globl	board_be_init
	.align	2
	.type	board_be_init, @object
	.size	board_be_init, 4
board_be_init:
	.space	4
	.local	die_counter.17185
	.comm	die_counter.17185,4,4
	.section	.init.data,"aw",@progbits
	.align	2
	.type	l1parity, @object
	.size	l1parity, 4
l1parity:
	.word	1
	.rdata
	.align	2
	.type	__func__.16304, @object
	.size	__func__.16304, 14
__func__.16304:
	.ascii	"exception_epc\000"
	.align	2
	.type	__func__.16262, @object
	.size	__func__.16262, 25
__func__.16262:
	.ascii	"compute_mips16_insn_size\000"
	.section	.init.data
	.align	2
	.type	l2parity, @object
	.size	l2parity, 4
l2parity:
	.word	1
	.section	.cpuinit.data,"aw",@progbits
	.align	2
	.type	noulri, @object
	.size	noulri, 4
noulri:
	.space	4
	.section	.init.data
	.align	2
	.type	rdhwr_noopt, @object
	.size	rdhwr_noopt, 4
rdhwr_noopt:
	.space	4
	.section	.cpuinit.data
	.align	2
	.type	panic_null_cerr, @object
	.size	panic_null_cerr, 49
panic_null_cerr:
	.ascii	"Trying to set NULL cache error exception handler\000"
	.rdata
	.align	2
	.type	__func__.17724, @object
	.size	__func__.17724, 10
__func__.17724:
	.ascii	"trap_init\000"
	.section	.init.data
	.type	__setup_str_set_rdhwr_noopt, @object
	.size	__setup_str_set_rdhwr_noopt, 12
__setup_str_set_rdhwr_noopt:
	.ascii	"rdhwr_noopt\000"
	.type	__setup_str_ulri_disable, @object
	.size	__setup_str_ulri_disable, 7
__setup_str_ulri_disable:
	.ascii	"noulri\000"
	.section	__ksymtab_strings,"a",@progbits
	.type	__kstrtab_cp0_perfcount_irq, @object
	.size	__kstrtab_cp0_perfcount_irq, 18
__kstrtab_cp0_perfcount_irq:
	.ascii	"cp0_perfcount_irq\000"
	.section	.init.data
	.type	__setup_str_nol2parity, @object
	.size	__setup_str_nol2parity, 8
__setup_str_nol2parity:
	.ascii	"nol2par\000"
	.type	__setup_str_nol1parity, @object
	.size	__setup_str_nol1parity, 8
__setup_str_nol1parity:
	.ascii	"nol1par\000"
	.section	__ksymtab_strings
	.type	__kstrtab_dump_stack, @object
	.size	__kstrtab_dump_stack, 11
__kstrtab_dump_stack:
	.ascii	"dump_stack\000"
	.section	.init.data
	.type	__setup_str_set_raw_show_trace, @object
	.size	__setup_str_set_raw_show_trace, 15
__setup_str_set_raw_show_trace:
	.ascii	"raw_show_trace\000"
	.ident	"GCC: (Buildroot 2011.08) 4.6.1"
