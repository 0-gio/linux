	.file	1 "proc.c"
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
	.section	.text.unlikely.c_start,"ax",@progbits
	.align	2
$LCOLDB0:
	.section	.text.c_start,"ax",@progbits
$LHOTB0:
	.align	2
	.align	5
	.set	nomips16
	.ent	c_start
	.type	c_start, @function
c_start:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	lw	$2,4($5)
	j	$31
	sltu	$2,$2,1

	.set	macro
	.set	reorder
	.end	c_start
	.size	c_start, .-c_start
	.section	.text.unlikely.c_start
$LCOLDE0:
	.section	.text.c_start
$LHOTE0:
	.section	.text.unlikely.c_next,"ax",@progbits
	.align	2
$LCOLDB1:
	.section	.text.c_next,"ax",@progbits
$LHOTB1:
	.align	2
	.align	5
	.set	nomips16
	.ent	c_next
	.type	c_next, @function
c_next:
	.frame	$sp,24,$31		# vars= 0, regs= 1/0, args= 16, gp= 0
	.mask	0x80000000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	addiu	$sp,$sp,-24
	sw	$31,20($sp)
	move	$5,$6
	lw	$6,0($6)
	lw	$3,4($5)
	addiu	$2,$3,1
	sltu	$3,$2,$3
	addu	$3,$3,$6
	sw	$3,0($5)
	jal	c_start
	sw	$2,4($5)

	lw	$31,20($sp)
	j	$31
	addiu	$sp,$sp,24

	.set	macro
	.set	reorder
	.end	c_next
	.size	c_next, .-c_next
	.section	.text.unlikely.c_next
$LCOLDE1:
	.section	.text.c_next
$LHOTE1:
	.section	.text.unlikely.c_stop,"ax",@progbits
	.align	2
$LCOLDB2:
	.section	.text.c_stop,"ax",@progbits
$LHOTB2:
	.align	2
	.align	5
	.set	nomips16
	.ent	c_stop
	.type	c_stop, @function
c_stop:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	j	$31
	nop

	.set	macro
	.set	reorder
	.end	c_stop
	.size	c_stop, .-c_stop
	.section	.text.unlikely.c_stop
$LCOLDE2:
	.section	.text.c_stop
$LHOTE2:
	.section	.rodata.str1.4,"aMS",@progbits,1
	.align	2
$LC3:
	.ascii	"  FPU V%d.%d\000"
	.align	2
$LC4:
	.ascii	"\000"
	.align	2
$LC5:
	.ascii	"yes\000"
	.align	2
$LC6:
	.ascii	"no\000"
	.align	2
$LC7:
	.ascii	"yes, \000"
	.align	2
$LC8:
	.ascii	"no\012\000"
	.align	2
$LC9:
	.ascii	", \000"
	.align	2
$LC10:
	.ascii	" mips16\000"
	.align	2
$LC11:
	.ascii	" mdmx\000"
	.align	2
$LC12:
	.ascii	" mips3d\000"
	.align	2
$LC13:
	.ascii	" smartmips\000"
	.align	2
$LC14:
	.ascii	" dsp\000"
	.align	2
$LC15:
	.ascii	" mt\000"
	.align	2
$LC16:
	.ascii	"system type\011\011: %s\012\000"
	.align	2
$LC17:
	.ascii	"processor\011\011: %ld\012\000"
	.align	2
$LC18:
	.ascii	"cpu model\011\011: %%s V%%d.%%d%s\012\000"
	.align	2
$LC19:
	.ascii	"BogoMIPS\011\011: %lu.%02lu\012\000"
	.align	2
$LC20:
	.ascii	"wait instruction\011: %s\012\000"
	.align	2
$LC21:
	.ascii	"microsecond timers\011: %s\012\000"
	.align	2
$LC22:
	.ascii	"tlb_entries\011\011: %d\012\000"
	.align	2
$LC23:
	.ascii	"extra interrupt vector\011: %s\012\000"
	.align	2
$LC24:
	.ascii	"hardware watchpoint\011: %s\000"
	.align	2
$LC25:
	.ascii	"count: %d, address/irw mask: [\000"
	.align	2
$LC26:
	.ascii	"%s0x%04x\000"
	.align	2
$LC27:
	.ascii	"]\012\000"
	.align	2
$LC28:
	.ascii	"ASEs implemented\011:%s%s%s%s%s%s\012\000"
	.align	2
$LC29:
	.ascii	"shadow register sets\011: %d\012\000"
	.align	2
$LC30:
	.ascii	"core\011\011\011: %d\012\000"
	.align	2
$LC31:
	.ascii	"VCE%%c exceptions\011\011: %s\012\000"
	.align	2
$LC32:
	.ascii	"not available\000"
	.align	2
$LC33:
	.ascii	"\012\000"
	.section	.text.unlikely.show_cpuinfo,"ax",@progbits
	.align	2
$LCOLDB34:
	.section	.text.show_cpuinfo,"ax",@progbits
$LHOTB34:
	.align	2
	.align	5
	.set	nomips16
	.ent	show_cpuinfo
	.type	show_cpuinfo, @function
show_cpuinfo:
	.frame	$sp,136,$31		# vars= 64, regs= 9/0, args= 32, gp= 0
	.mask	0x80ff0000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	addiu	$sp,$sp,-136
	sw	$31,132($sp)
	sw	$23,128($sp)
	sw	$22,124($sp)
	sw	$21,120($sp)
	sw	$20,116($sp)
	sw	$19,112($sp)
	sw	$18,108($sp)
	sw	$17,104($sp)
	sw	$16,100($sp)
	move	$17,$4
	addiu	$18,$5,-1
	sll	$3,$18,7
	lui	$2,%hi(cpu_data)
	addiu	$2,$2,%lo(cpu_data)
	addu	$2,$3,$2
	lw	$19,16($2)
	beq	$18,$0,$L32
	lw	$16,20($2)

	move	$4,$17
$L36:
	lui	$5,%hi($LC17)
	addiu	$5,$5,%lo($LC17)
	jal	seq_printf
	move	$6,$18

	sll	$3,$18,7
	lui	$2,%hi(cpu_data)
	addiu	$2,$2,%lo(cpu_data)
	addu	$2,$3,$2
	lw	$2,8($2)
	andi	$2,$2,0x20
	beq	$2,$0,$L20
	lui	$6,%hi($LC4)

	lui	$6,%hi($LC3)
	addiu	$6,$6,%lo($LC3)
$L6:
	addiu	$4,$sp,32
	lui	$5,%hi($LC18)
	jal	sprintf
	addiu	$5,$5,%lo($LC18)

	sll	$3,$18,2
	lui	$2,%hi(__cpu_name)
	addiu	$2,$2,%lo(__cpu_name)
	addu	$2,$3,$2
	lw	$6,0($2)
	andi	$2,$19,0xf
	sw	$2,16($sp)
	ext	$2,$16,4,4
	sw	$2,20($sp)
	andi	$16,$16,0xf
	sw	$16,24($sp)
	move	$4,$17
	addiu	$5,$sp,32
	jal	seq_printf
	ext	$7,$19,4,4

	sll	$3,$18,7
	lui	$2,%hi(cpu_data)
	addiu	$2,$2,%lo(cpu_data)
	addu	$2,$3,$2
	lw	$3,0($2)
	li	$6,274857984			# 0x10620000
	addiu	$6,$6,19923
	multu	$3,$6
	mfhi	$6
	li	$2,-859045888			# 0xffffffffcccc0000
	ori	$2,$2,0xcccd
	multu	$3,$2
	mfhi	$2
	srl	$2,$2,4
	li	$7,1374355456			# 0x51eb0000
	ori	$7,$7,0x851f
	multu	$2,$7
	mfhi	$7
	srl	$7,$7,5
	sll	$3,$7,2
	sll	$7,$7,4
	addu	$7,$3,$7
	sll	$3,$7,2
	addu	$7,$7,$3
	move	$4,$17
	lui	$5,%hi($LC19)
	addiu	$5,$5,%lo($LC19)
	srl	$6,$6,7
	jal	seq_printf
	subu	$7,$2,$7

	lui	$2,%hi(cpu_wait)
	lw	$2,%lo(cpu_wait)($2)
	beq	$2,$0,$L21
	nop

	lui	$6,%hi($LC5)
	addiu	$6,$6,%lo($LC5)
$L7:
	move	$4,$17
	lui	$5,%hi($LC20)
	jal	seq_printf
	addiu	$5,$5,%lo($LC20)

	move	$4,$17
	lui	$5,%hi($LC21)
	addiu	$5,$5,%lo($LC21)
	lui	$16,%hi($LC5)
	jal	seq_printf
	addiu	$6,$16,%lo($LC5)

	sll	$2,$18,7
	lui	$19,%hi(cpu_data)
	addiu	$19,$19,%lo(cpu_data)
	addu	$2,$2,$19
	move	$4,$17
	lui	$5,%hi($LC22)
	addiu	$5,$5,%lo($LC22)
	jal	seq_printf
	lw	$6,32($2)

	move	$4,$17
	lui	$5,%hi($LC23)
	addiu	$5,$5,%lo($LC23)
	jal	seq_printf
	addiu	$6,$16,%lo($LC5)

	lw	$2,8($19)
	andi	$2,$2,0x100
	beq	$2,$0,$L22
	lui	$6,%hi($LC8)

	lui	$6,%hi($LC7)
	addiu	$6,$6,%lo($LC7)
$L8:
	move	$4,$17
	lui	$5,%hi($LC24)
	jal	seq_printf
	addiu	$5,$5,%lo($LC24)

	lui	$2,%hi(cpu_data+8)
	lw	$2,%lo(cpu_data+8)($2)
	andi	$2,$2,0x100
	bne	$2,$0,$L33
	lui	$2,%hi(cpu_data+12)

$L35:
	lw	$2,%lo(cpu_data+12)($2)
	andi	$3,$2,0x1
	beq	$3,$0,$L24
	lui	$6,%hi($LC4)

	lui	$6,%hi($LC10)
	addiu	$6,$6,%lo($LC10)
$L14:
	andi	$3,$2,0x2
	beq	$3,$0,$L25
	lui	$7,%hi($LC4)

	lui	$7,%hi($LC11)
	addiu	$7,$7,%lo($LC11)
$L15:
	andi	$3,$2,0x4
	beq	$3,$0,$L26
	lui	$5,%hi($LC4)

	lui	$5,%hi($LC12)
	addiu	$5,$5,%lo($LC12)
$L16:
	andi	$3,$2,0x8
	beq	$3,$0,$L27
	lui	$4,%hi($LC4)

	lui	$4,%hi($LC13)
	addiu	$4,$4,%lo($LC13)
$L17:
	andi	$3,$2,0x10
	beq	$3,$0,$L28
	lui	$3,%hi($LC4)

	lui	$3,%hi($LC14)
	addiu	$3,$3,%lo($LC14)
$L18:
	andi	$2,$2,0x20
	bne	$2,$0,$L34
	lui	$2,%hi($LC15)

$L29:
	lui	$2,%hi($LC4)
	addiu	$2,$2,%lo($LC4)
$L19:
	sw	$5,16($sp)
	sw	$4,20($sp)
	sw	$3,24($sp)
	sw	$2,28($sp)
	move	$4,$17
	lui	$5,%hi($LC28)
	jal	seq_printf
	addiu	$5,$5,%lo($LC28)

	sll	$18,$18,7
	lui	$2,%hi(cpu_data)
	addiu	$2,$2,%lo(cpu_data)
	addu	$18,$18,$2
	move	$4,$17
	lui	$5,%hi($LC29)
	addiu	$5,$5,%lo($LC29)
	jal	seq_printf
	lw	$6,84($18)

	move	$4,$17
	lui	$5,%hi($LC30)
	addiu	$5,$5,%lo($LC30)
	jal	seq_printf
	lw	$6,88($18)

	addiu	$4,$sp,32
	lui	$5,%hi($LC31)
	addiu	$5,$5,%lo($LC31)
	lui	$6,%hi($LC32)
	jal	sprintf
	addiu	$6,$6,%lo($LC32)

	move	$4,$17
	addiu	$5,$sp,32
	li	$6,68			# 0x44
	lui	$2,%hi(vced_count)
	jal	seq_printf
	lw	$7,%lo(vced_count)($2)

	move	$4,$17
	addiu	$5,$sp,32
	li	$6,73			# 0x49
	lui	$2,%hi(vcei_count)
	jal	seq_printf
	lw	$7,%lo(vcei_count)($2)

	move	$4,$17
	lui	$5,%hi($LC33)
	jal	seq_printf
	addiu	$5,$5,%lo($LC33)

	move	$2,$0
	lw	$31,132($sp)
	lw	$23,128($sp)
	lw	$22,124($sp)
	lw	$21,120($sp)
	lw	$20,116($sp)
	lw	$19,112($sp)
	lw	$18,108($sp)
	lw	$17,104($sp)
	lw	$16,100($sp)
	j	$31
	addiu	$sp,$sp,136

	.align	5
$L20:
	j	$L6
	addiu	$6,$6,%lo($LC4)

	.align	5
$L28:
	j	$L18
	addiu	$3,$3,%lo($LC4)

	.align	5
$L27:
	j	$L17
	addiu	$4,$4,%lo($LC4)

	.align	5
$L26:
	j	$L16
	addiu	$5,$5,%lo($LC4)

	.align	5
$L25:
	j	$L15
	addiu	$7,$7,%lo($LC4)

	.align	5
$L24:
	j	$L14
	addiu	$6,$6,%lo($LC4)

	.align	5
$L22:
	j	$L8
	addiu	$6,$6,%lo($LC8)

	.align	5
$L34:
	j	$L19
	addiu	$2,$2,%lo($LC15)

	.align	5
$L33:
	sll	$2,$18,7
	lui	$16,%hi(cpu_data)
	addiu	$16,$16,%lo(cpu_data)
	addu	$16,$2,$16
	move	$4,$17
	lui	$5,%hi($LC25)
	addiu	$5,$5,%lo($LC25)
	jal	seq_printf
	lw	$6,96($16)

	lw	$2,96($16)
	beq	$2,$0,$L10
	lui	$6,%hi($LC4)

	sll	$2,$18,7
	addiu	$19,$16,104
	move	$16,$0
	addiu	$6,$6,%lo($LC4)
	lui	$21,%hi($LC26)
	addiu	$21,$21,%lo($LC26)
	lui	$20,%hi(cpu_data)
	addiu	$20,$20,%lo(cpu_data)
	addu	$20,$2,$20
	lui	$22,%hi($LC4)
	lui	$23,%hi($LC9)
	move	$4,$17
	move	$5,$21
	jal	seq_printf
	lhu	$7,0($19)

	addiu	$16,$16,1
	lw	$2,96($20)
	sltu	$2,$16,$2
	beq	$2,$0,$L10
	addiu	$19,$19,2

$L13:
	addiu	$2,$23,%lo($LC9)
	addiu	$6,$22,%lo($LC4)
	movn	$6,$2,$16
	move	$4,$17
	move	$5,$21
	jal	seq_printf
	lhu	$7,0($19)

	addiu	$16,$16,1
	lw	$2,96($20)
	sltu	$2,$16,$2
	bne	$2,$0,$L13
	addiu	$19,$19,2

$L10:
	move	$4,$17
	lui	$5,%hi($LC27)
	jal	seq_printf
	addiu	$5,$5,%lo($LC27)

	j	$L35
	lui	$2,%hi(cpu_data+12)

	.align	5
$L32:
	jal	get_system_type
	nop

	move	$4,$17
	lui	$5,%hi($LC16)
	addiu	$5,$5,%lo($LC16)
	jal	seq_printf
	move	$6,$2

	j	$L36
	move	$4,$17

	.align	5
$L21:
	lui	$6,%hi($LC6)
	j	$L7
	addiu	$6,$6,%lo($LC6)

	.set	macro
	.set	reorder
	.end	show_cpuinfo
	.size	show_cpuinfo, .-show_cpuinfo
	.section	.text.unlikely.show_cpuinfo
$LCOLDE34:
	.section	.text.show_cpuinfo
$LHOTE34:
	.globl	cpuinfo_op
	.rdata
	.align	2
	.type	cpuinfo_op, @object
	.size	cpuinfo_op, 16
cpuinfo_op:
	.word	c_start
	.word	c_stop
	.word	c_next
	.word	show_cpuinfo
	.globl	vcei_count
	.section	.bss,"aw",@nobits
	.align	2
	.type	vcei_count, @object
	.size	vcei_count, 4
vcei_count:
	.space	4
	.globl	vced_count
	.align	2
	.type	vced_count, @object
	.size	vced_count, 4
vced_count:
	.space	4
	.ident	"GCC: (Buildroot 2011.08) 4.6.1"
