	.file	1 "setup.c"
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
	.ascii	"<6> memory: %0*Lx @ %0*Lx \000"
	.align	2
$LC1:
	.ascii	"(usable)\012\000"
	.align	2
$LC2:
	.ascii	"(ROM data)\012\000"
	.align	2
$LC3:
	.ascii	"(reserved)\012\000"
	.align	2
$LC4:
	.ascii	"type %lu\012\000"
#NO_APP
	.section	.init.text,"ax",@progbits
	.align	2
$LCOLDB5:
$LHOTB5:
	.align	2
	.set	nomips16
	.ent	print_memory_map
	.type	print_memory_map, @function
print_memory_map:
	.frame	$sp,64,$31		# vars= 0, regs= 8/0, args= 32, gp= 0
	.mask	0x807f0000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	addiu	$sp,$sp,-64
	sw	$31,60($sp)
	sw	$22,56($sp)
	sw	$21,52($sp)
	sw	$20,48($sp)
	sw	$19,44($sp)
	sw	$18,40($sp)
	sw	$17,36($sp)
	sw	$16,32($sp)
	lui	$16,%hi(boot_mem_map+8)
	addiu	$16,$16,%lo(boot_mem_map+8)
	move	$18,$0
	lui	$19,%hi(boot_mem_map)
	lui	$17,%hi(_printk)
	lui	$20,%hi($LC0)
	addiu	$20,$20,%lo($LC0)
	lui	$21,%hi($LC2)
	addiu	$21,$21,%lo($LC2)
	lui	$22,%hi($LC3)
	j	$L2
	addiu	$22,$22,%lo($LC3)

$L8:
	lw	$7,0($16)
	li	$2,8			# 0x8
	sw	$2,16($sp)
	lw	$2,-4($16)
	sw	$2,28($sp)
	sw	$0,24($sp)
	lw	$2,%lo(_printk)($17)
	move	$4,$20
	jalr	$2
	move	$6,$0

	lw	$5,4($16)
	li	$2,2			# 0x2
	beq	$5,$2,$L5
	li	$2,3			# 0x3

	beq	$5,$2,$L6
	li	$2,1			# 0x1

	bne	$5,$2,$L9
	lw	$2,%lo(_printk)($17)

	lui	$4,%hi($LC1)
	jalr	$2
	addiu	$4,$4,%lo($LC1)

	j	$L10
	addiu	$18,$18,1

$L5:
	lw	$2,%lo(_printk)($17)
	jalr	$2
	move	$4,$21

	j	$L10
	addiu	$18,$18,1

$L6:
	lw	$2,%lo(_printk)($17)
	jalr	$2
	move	$4,$22

	j	$L10
	addiu	$18,$18,1

$L9:
	lui	$4,%hi($LC4)
	jalr	$2
	addiu	$4,$4,%lo($LC4)

	addiu	$18,$18,1
$L10:
	addiu	$16,$16,12
$L2:
	lw	$2,%lo(boot_mem_map)($19)
	slt	$2,$18,$2
	bne	$2,$0,$L8
	li	$5,8			# 0x8

	lw	$31,60($sp)
	lw	$22,56($sp)
	lw	$21,52($sp)
	lw	$20,48($sp)
	lw	$19,44($sp)
	lw	$18,40($sp)
	lw	$17,36($sp)
	lw	$16,32($sp)
	j	$31
	addiu	$sp,$sp,64

	.set	macro
	.set	reorder
	.end	print_memory_map
	.size	print_memory_map, .-print_memory_map
$LCOLDE5:
$LHOTE5:
	.align	2
$LCOLDB6:
$LHOTB6:
	.align	2
	.set	nomips16
	.ent	fpu_disable
	.type	fpu_disable, @function
fpu_disable:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	lui	$2,%hi(cpu_data)
	addiu	$2,$2,%lo(cpu_data)
	lw	$4,8($2)
	li	$3,-33			# 0xffffffffffffffdf
	and	$3,$4,$3
	sw	$3,8($2)
	j	$31
	li	$2,1			# 0x1

	.set	macro
	.set	reorder
	.end	fpu_disable
	.size	fpu_disable, .-fpu_disable
$LCOLDE6:
$LHOTE6:
	.align	2
$LCOLDB7:
$LHOTB7:
	.align	2
	.set	nomips16
	.ent	dsp_disable
	.type	dsp_disable, @function
dsp_disable:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	lui	$2,%hi(cpu_data)
	addiu	$2,$2,%lo(cpu_data)
	lw	$4,12($2)
	li	$3,-17			# 0xffffffffffffffef
	and	$3,$4,$3
	sw	$3,12($2)
	j	$31
	li	$2,1			# 0x1

	.set	macro
	.set	reorder
	.end	dsp_disable
	.size	dsp_disable, .-dsp_disable
$LCOLDE7:
$LHOTE7:
	.section	.rodata.str1.4
	.align	2
$LC8:
	.ascii	"<4>Trying to add an invalid memory region, skipped\012\000"
	.align	2
$LC9:
	.ascii	"<3>Ooops! Too many entries in the memory map!\012\000"
	.section	.init.text
	.align	2
$LCOLDB10:
	.text
	.align	2
$LHOTB10:
	.section	.init.text
	.align	2
	.globl	add_memory_region
	.set	nomips16
	.ent	add_memory_region
	.type	add_memory_region, @function
add_memory_region:
	.frame	$sp,24,$31		# vars= 0, regs= 1/0, args= 16, gp= 0
	.mask	0x80000000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	addiu	$sp,$sp,-24
	sw	$31,20($sp)
	lui	$2,%hi(boot_mem_map)
	addu	$3,$5,$4
	sltu	$3,$3,$4
	beq	$3,$0,$L14
	lw	$2,%lo(boot_mem_map)($2)

	lui	$2,%hi(_printk)
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC8)
	jalr	$2
	addiu	$4,$4,%lo($LC8)

	j	$L18
	lw	$31,20($sp)

$L14:
	beq	$2,$0,$L19
	lui	$7,%hi(boot_mem_map)

	addiu	$8,$2,-1
	addiu	$7,$7,%lo(boot_mem_map)
	li	$3,12			# 0xc
	mul	$9,$8,$3
	addu	$3,$9,$7
	addiu	$7,$3,4
	lw	$8,8($3)
	lw	$3,4($3)
	addu	$3,$8,$3
	bne	$3,$4,$L20
	li	$3,32			# 0x20

	lw	$3,8($7)
	bne	$3,$6,$L17
	li	$3,32			# 0x20

	addu	$5,$5,$8
	j	$L13
	sw	$5,4($7)

$L17:
$L20:
	bne	$2,$3,$L16
	lui	$7,%hi(boot_mem_map)

	lui	$2,%hi(_printk)
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC9)
	jalr	$2
	addiu	$4,$4,%lo($LC9)

	j	$L18
	lw	$31,20($sp)

$L16:
$L19:
	addiu	$3,$7,%lo(boot_mem_map)
	li	$8,12			# 0xc
	mul	$9,$2,$8
	addu	$3,$9,$3
	sw	$4,4($3)
	sw	$5,8($3)
	sw	$6,12($3)
	addiu	$2,$2,1
	sw	$2,%lo(boot_mem_map)($7)
$L13:
	lw	$31,20($sp)
$L18:
	j	$31
	addiu	$sp,$sp,24

	.set	macro
	.set	reorder
	.end	add_memory_region
	.size	add_memory_region, .-add_memory_region
$LCOLDE10:
	.text
$LHOTE10:
	.section	.init.text
	.align	2
$LCOLDB11:
	.text
	.align	2
$LHOTB11:
	.section	.init.text
	.align	2
	.set	nomips16
	.ent	early_parse_mem
	.type	early_parse_mem, @function
early_parse_mem:
	.frame	$sp,24,$31		# vars= 0, regs= 2/0, args= 16, gp= 0
	.mask	0x80010000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	addiu	$sp,$sp,-24
	sw	$31,20($sp)
	sw	$16,16($sp)
	sw	$4,24($sp)
	lui	$2,%hi(usermem)
	lw	$2,%lo(usermem)($2)
	bne	$2,$0,$L22
	lui	$2,%hi(boot_mem_map)

	sw	$0,%lo(boot_mem_map)($2)
	li	$3,1			# 0x1
	lui	$2,%hi(usermem)
	sw	$3,%lo(usermem)($2)
$L22:
	lw	$4,24($sp)
	jal	memparse
	addiu	$5,$sp,24

	move	$16,$3
	lw	$2,24($sp)
	lb	$5,0($2)
	li	$3,64			# 0x40
	bne	$5,$3,$L23
	move	$4,$0

	addiu	$4,$2,1
	jal	memparse
	addiu	$5,$sp,24

	move	$4,$3
$L23:
	move	$5,$16
	jal	add_memory_region
	li	$6,1			# 0x1

	move	$2,$0
	lw	$31,20($sp)
	lw	$16,16($sp)
	j	$31
	addiu	$sp,$sp,24

	.set	macro
	.set	reorder
	.end	early_parse_mem
	.size	early_parse_mem, .-early_parse_mem
$LCOLDE11:
	.text
$LHOTE11:
	.section	.init.text
	.section	.rodata.str1.4
	.align	2
$LC12:
	.ascii	"<6>Determined physical RAM map:\012\000"
	.align	2
$LC13:
	.ascii	"<6>User-defined physical RAM map:\012\000"
	.align	2
$LC14:
	.ascii	"Incorrect memory mapping !!!\000"
	.align	2
$LC15:
	.ascii	"<6>Wasting %lu bytes for tracking %lu unused pages\012\000"
	.align	2
$LC16:
	.ascii	"System RAM\000"
	.align	2
$LC17:
	.ascii	"reserved\000"
	.section	.init.text
	.align	2
$LCOLDB18:
	.text
	.align	2
$LHOTB18:
	.section	.init.text
	.align	2
	.globl	setup_arch
	.set	nomips16
	.ent	setup_arch
	.type	setup_arch, @function
setup_arch:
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
	.set	noreorder
	.set	nomacro
	jal	cpu_probe
	move	$17,$4
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	jal	prom_init
	lui	$16,%hi(command_line)
	.set	macro
	.set	reorder

	jal	cpu_report
	jal	plat_mem_setup
	lui	$2,%hi(_printk)
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC12)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$4,$4,%lo($LC12)
	.set	macro
	.set	reorder

	jal	print_memory_map
	addiu	$4,$16,%lo(command_line)
	lui	$5,%hi(arcs_cmdline)
	addiu	$5,$5,%lo(arcs_cmdline)
	.set	noreorder
	.set	nomacro
	jal	strlcpy
	li	$6,512			# 0x200
	.set	macro
	.set	reorder

	lui	$4,%hi(boot_command_line)
	addiu	$4,$4,%lo(boot_command_line)
	addiu	$5,$16,%lo(command_line)
	.set	noreorder
	.set	nomacro
	jal	strlcpy
	li	$6,512			# 0x200
	.set	macro
	.set	reorder

	addiu	$16,$16,%lo(command_line)
	.set	noreorder
	.set	nomacro
	jal	parse_early_param
	sw	$16,0($17)
	.set	macro
	.set	reorder

	lui	$2,%hi(usermem)
	lw	$2,%lo(usermem)($2)
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L26
	lui	$4,%hi($LC13)
	.set	macro
	.set	reorder

	lui	$2,%hi(_printk)
	lw	$2,%lo(_printk)($2)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$4,$4,%lo($LC13)
	.set	macro
	.set	reorder

	jal	print_memory_map
$L26:
	lui	$2,%hi(_end)
	addiu	$2,$2,%lo(_end)
	li	$23,-2147483648			# 0xffffffff80000000
	addiu	$23,$23,4095
	addu	$23,$2,$23
	srl	$23,$23,12
	lui	$18,%hi(boot_mem_map)
	lw	$7,%lo(boot_mem_map)($18)
	li	$6,-1			# 0xffffffffffffffff
	addiu	$18,$18,%lo(boot_mem_map)
	move	$2,$18
	move	$9,$0
	move	$3,$0
	li	$fp,-1			# 0xffffffffffffffff
	.set	noreorder
	.set	nomacro
	j	$L28
	li	$8,1			# 0x1
	.set	macro
	.set	reorder

$L30:
	lw	$4,12($2)
	bne	$4,$8,$L29
	lw	$4,4($2)
	addiu	$5,$4,4095
	srl	$5,$5,12
	lw	$10,8($2)
	addu	$4,$4,$10
	srl	$4,$4,12
	sltu	$10,$9,$4
	movn	$9,$4,$10
	sltu	$10,$5,$6
	sltu	$4,$23,$4
	.set	noreorder
	.set	nomacro
	beq	$4,$0,$L29
	movn	$6,$5,$10
	.set	macro
	.set	reorder

	sltu	$4,$5,$fp
	beq	$4,$0,$L29
	sltu	$fp,$5,$23
	movn	$5,$23,$fp
	move	$fp,$5
$L29:
	addiu	$3,$3,1
	addiu	$2,$2,12
$L28:
	slt	$4,$3,$7
	bne	$4,$0,$L30
	lui	$2,%hi(max_low_pfn)
	sw	$9,%lo(max_low_pfn)($2)
	lui	$2,%hi(min_low_pfn)
	sltu	$9,$6,$9
	.set	noreorder
	.set	nomacro
	bne	$9,$0,$L31
	sw	$6,%lo(min_low_pfn)($2)
	.set	macro
	.set	reorder

	lui	$4,%hi($LC14)
	.set	noreorder
	.set	nomacro
	jal	panic
	addiu	$4,$4,%lo($LC14)
	.set	macro
	.set	reorder

$L31:
	.set	noreorder
	.set	nomacro
	beq	$6,$0,$L46
	lui	$2,%hi(min_low_pfn)
	.set	macro
	.set	reorder

	lui	$2,%hi(_printk)
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC15)
	addiu	$4,$4,%lo($LC15)
	.set	noreorder
	.set	nomacro
	jalr	$2
	sll	$5,$6,5
	.set	macro
	.set	reorder

	lui	$2,%hi(min_low_pfn)
$L46:
	sw	$0,%lo(min_low_pfn)($2)
	lui	$2,%hi(max_low_pfn)
	lw	$2,%lo(max_low_pfn)($2)
	lui	$3,%hi(max_pfn)
	sw	$2,%lo(max_pfn)($3)
	li	$3,131072			# 0x20000
	addiu	$3,$3,1
	sltu	$2,$2,$3
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L33
	li	$3,131072			# 0x20000
	.set	macro
	.set	reorder

	lui	$2,%hi(max_low_pfn)
	sw	$3,%lo(max_low_pfn)($2)
$L33:
	lui	$4,%hi(contig_page_data)
	addiu	$4,$4,%lo(contig_page_data)
	move	$5,$fp
	move	$6,$0
	lui	$2,%hi(max_low_pfn)
	.set	noreorder
	.set	nomacro
	jal	init_bootmem_node
	lw	$7,%lo(max_low_pfn)($2)
	.set	macro
	.set	reorder

	sw	$2,16($sp)
	lui	$17,%hi(boot_mem_map+4)
	addiu	$17,$17,%lo(boot_mem_map+4)
	move	$16,$17
	move	$19,$0
	lui	$20,%hi(boot_mem_map)
	lui	$21,%hi(min_low_pfn)
	.set	noreorder
	.set	nomacro
	j	$L34
	lui	$22,%hi(max_low_pfn)
	.set	macro
	.set	reorder

$L36:
	lw	$2,0($16)
	addiu	$5,$2,4095
	srl	$5,$5,12
	lw	$3,4($16)
	addu	$2,$2,$3
	srl	$3,$2,12
	lw	$2,%lo(min_low_pfn)($21)
	sltu	$4,$5,$2
	movn	$5,$2,$4
	sltu	$2,$5,$3
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L35
	lw	$2,%lo(max_low_pfn)($22)
	.set	macro
	.set	reorder

	sltu	$6,$2,$3
	movz	$2,$3,$6
	move	$6,$2
	sltu	$2,$5,$2
	beq	$2,$0,$L35
	.set	noreorder
	.set	nomacro
	jal	add_active_range
	move	$4,$0
	.set	macro
	.set	reorder

$L35:
	addiu	$19,$19,1
	addiu	$16,$16,12
$L34:
	lw	$2,%lo(boot_mem_map)($20)
	slt	$2,$19,$2
	bne	$2,$0,$L36
	move	$16,$0
	lui	$19,%hi(boot_mem_map)
	li	$20,1			# 0x1
	.set	noreorder
	.set	nomacro
	j	$L37
	lui	$21,%hi(max_low_pfn)
	.set	macro
	.set	reorder

$L39:
	lw	$2,12($18)
	.set	noreorder
	.set	nomacro
	bne	$2,$20,$L38
	lw	$2,%lo(max_low_pfn)($21)
	.set	macro
	.set	reorder

	lw	$5,4($18)
	addiu	$3,$5,4095
	srl	$3,$3,12
	sltu	$4,$3,$2
	.set	noreorder
	.set	nomacro
	beq	$4,$0,$L38
	lw	$6,8($18)
	.set	macro
	.set	reorder

	sltu	$4,$3,$23
	movn	$3,$23,$4
	addu	$5,$6,$5
	srl	$5,$5,12
	sltu	$6,$2,$5
	movn	$5,$2,$6
	sltu	$2,$3,$5
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L38
	sll	$4,$3,12
	.set	macro
	.set	reorder

	subu	$5,$5,$3
	.set	noreorder
	.set	nomacro
	jal	free_bootmem
	sll	$5,$5,12
	.set	macro
	.set	reorder

$L38:
	addiu	$16,$16,1
	addiu	$18,$18,12
$L37:
	lw	$2,%lo(boot_mem_map)($19)
	slt	$2,$16,$2
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L39
	sll	$4,$fp,12
	.set	macro
	.set	reorder

	lw	$5,16($sp)
	.set	noreorder
	.set	nomacro
	jal	reserve_bootmem
	move	$6,$0
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	jal	paging_init
	move	$18,$0
	.set	macro
	.set	reorder

	lui	$3,%hi(_text)
	addiu	$3,$3,%lo(_text)
	lui	$4,%hi(code_resource)
	li	$5,-2147483648			# 0xffffffff80000000
	addu	$3,$3,$5
	sw	$3,%lo(code_resource)($4)
	lui	$2,%hi(_etext)
	addiu	$2,$2,%lo(_etext)
	addiu	$4,$4,%lo(code_resource)
	li	$3,2147418112			# 0x7fff0000
	ori	$3,$3,0xffff
	addu	$6,$2,$3
	sw	$6,4($4)
	lui	$4,%hi(data_resource)
	addu	$2,$2,$5
	sw	$2,%lo(data_resource)($4)
	lui	$2,%hi(_edata)
	addiu	$2,$2,%lo(_edata)
	addiu	$4,$4,%lo(data_resource)
	addu	$2,$2,$3
	sw	$2,4($4)
	lui	$20,%hi(boot_mem_map)
	lui	$22,%hi(iomem_resource)
	addiu	$22,$22,%lo(iomem_resource)
	lui	$23,%hi(code_resource)
	lui	$fp,%hi($LC17)
	addiu	$fp,$fp,%lo($LC17)
	lui	$2,%hi($LC16)
	addiu	$2,$2,%lo($LC16)
	.set	noreorder
	.set	nomacro
	j	$L40
	sw	$2,16($sp)
	.set	macro
	.set	reorder

$L45:
	lw	$19,0($17)
	li	$2,536870912			# 0x20000000
	sltu	$2,$19,$2
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L41
	lw	$21,4($17)
	.set	macro
	.set	reorder

	addu	$21,$19,$21
	addiu	$2,$21,-1
	li	$21,536870912			# 0x20000000
	sltu	$21,$2,$21
	li	$3,536805376			# 0x1fff0000
	ori	$3,$3,0xffff
	movn	$3,$2,$21
	move	$21,$3
	li	$4,28			# 0x1c
	li	$5,32			# 0x20
	.set	noreorder
	.set	nomacro
	jal	__alloc_bootmem
	li	$6,16777216			# 0x1000000
	.set	macro
	.set	reorder

	move	$16,$2
	lw	$2,8($17)
	addiu	$2,$2,-1
	sltu	$2,$2,2
	lw	$3,16($sp)
	movz	$3,$fp,$2
	sw	$3,8($16)
	sw	$19,0($16)
	sw	$21,4($16)
	li	$2,-2147483648			# 0xffffffff80000000
	addiu	$2,$2,512
	sw	$2,12($16)
	move	$4,$22
	.set	noreorder
	.set	nomacro
	jal	request_resource
	move	$5,$16
	.set	macro
	.set	reorder

	move	$4,$16
	.set	noreorder
	.set	nomacro
	jal	request_resource
	addiu	$5,$23,%lo(code_resource)
	.set	macro
	.set	reorder

	move	$4,$16
	lui	$5,%hi(data_resource)
	.set	noreorder
	.set	nomacro
	jal	request_resource
	addiu	$5,$5,%lo(data_resource)
	.set	macro
	.set	reorder

$L41:
	addiu	$18,$18,1
	addiu	$17,$17,12
$L40:
	lw	$2,%lo(boot_mem_map)($20)
	slt	$2,$18,$2
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L45
	lw	$31,60($sp)
	.set	macro
	.set	reorder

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

	.end	setup_arch
	.size	setup_arch, .-setup_arch
$LCOLDE18:
	.text
$LHOTE18:
	.section	.init.text
	.globl	fw_arg3
	.section	.bss,"aw",@nobits
	.align	2
	.type	fw_arg3, @object
	.size	fw_arg3, 4
fw_arg3:
	.space	4
	.globl	fw_arg2
	.align	2
	.type	fw_arg2, @object
	.size	fw_arg2, 4
fw_arg2:
	.space	4
	.globl	fw_arg1
	.align	2
	.type	fw_arg1, @object
	.size	fw_arg1, 4
fw_arg1:
	.space	4
	.globl	fw_arg0
	.align	2
	.type	fw_arg0, @object
	.size	fw_arg0, 4
fw_arg0:
	.space	4
	.globl	kernelsp
	.align	2
	.type	kernelsp, @object
	.size	kernelsp, 4
kernelsp:
	.space	4
	.section	.init.setup,"aw",@progbits
	.align	2
	.type	__setup_dsp_disable, @object
	.size	__setup_dsp_disable, 12
__setup_dsp_disable:
	.word	__setup_str_dsp_disable
	.word	dsp_disable
	.word	0
	.align	2
	.type	__setup_fpu_disable, @object
	.size	__setup_fpu_disable, 12
__setup_fpu_disable:
	.word	__setup_str_fpu_disable
	.word	fpu_disable
	.word	0
	.align	2
	.type	__setup_early_parse_mem, @object
	.size	__setup_early_parse_mem, 12
__setup_early_parse_mem:
	.word	__setup_str_early_parse_mem
	.word	early_parse_mem
	.word	1
	.section	__ksymtab,"a",@progbits
	.align	2
	.type	__ksymtab_mips_io_port_base, @object
	.size	__ksymtab_mips_io_port_base, 8
__ksymtab_mips_io_port_base:
	.word	mips_io_port_base
	.word	__kstrtab_mips_io_port_base
	.globl	mips_io_port_base
	.rdata
	.align	2
	.type	mips_io_port_base, @object
	.size	mips_io_port_base, 4
mips_io_port_base:
	.word	-1
	.globl	arcs_cmdline
	.data
	.align	2
	.type	arcs_cmdline, @object
	.size	arcs_cmdline, 512
arcs_cmdline:
	.ascii	"console=ttyS1,115200n8r\000"
	.space	488
	.globl	boot_mem_map
	.section	.bss
	.align	2
	.type	boot_mem_map, @object
	.size	boot_mem_map, 388
boot_mem_map:
	.space	388
	.section	__ksymtab
	.align	2
	.type	__ksymtab_mips_machtype, @object
	.size	__ksymtab_mips_machtype, 8
__ksymtab_mips_machtype:
	.word	mips_machtype
	.word	__kstrtab_mips_machtype
	.globl	mips_machtype
	.section	.bss
	.align	2
	.type	mips_machtype, @object
	.size	mips_machtype, 4
mips_machtype:
	.space	4
	.section	__ksymtab
	.align	2
	.type	__ksymtab_PCI_DMA_BUS_IS_PHYS, @object
	.size	__ksymtab_PCI_DMA_BUS_IS_PHYS, 8
__ksymtab_PCI_DMA_BUS_IS_PHYS:
	.word	PCI_DMA_BUS_IS_PHYS
	.word	__kstrtab_PCI_DMA_BUS_IS_PHYS
	.globl	PCI_DMA_BUS_IS_PHYS
	.section	.bss
	.align	2
	.type	PCI_DMA_BUS_IS_PHYS, @object
	.size	PCI_DMA_BUS_IS_PHYS, 4
PCI_DMA_BUS_IS_PHYS:
	.space	4
	.section	__ksymtab
	.align	2
	.type	__ksymtab_cpu_data, @object
	.size	__ksymtab_cpu_data, 8
__ksymtab_cpu_data:
	.word	cpu_data
	.word	__kstrtab_cpu_data
	.globl	cpu_data
	.section	.bss
	.align	5
	.type	cpu_data, @object
	.size	cpu_data, 128
cpu_data:
	.space	128
	.local	command_line
	.comm	command_line,512,4
	.section	.init.data,"aw",@progbits
	.align	2
	.type	usermem, @object
	.size	usermem, 4
usermem:
	.space	4
	.section	.rodata.str1.4
	.align	2
$LC19:
	.ascii	"Kernel code\000"
	.data
	.align	2
	.type	code_resource, @object
	.size	code_resource, 28
code_resource:
	.space	8
	.word	$LC19
	.space	16
	.section	.rodata.str1.4
	.align	2
$LC20:
	.ascii	"Kernel data\000"
	.data
	.align	2
	.type	data_resource, @object
	.size	data_resource, 28
data_resource:
	.space	8
	.word	$LC20
	.space	16
	.section	.init.data
	.type	__setup_str_dsp_disable, @object
	.size	__setup_str_dsp_disable, 6
__setup_str_dsp_disable:
	.ascii	"nodsp\000"
	.type	__setup_str_fpu_disable, @object
	.size	__setup_str_fpu_disable, 6
__setup_str_fpu_disable:
	.ascii	"nofpu\000"
	.type	__setup_str_early_parse_mem, @object
	.size	__setup_str_early_parse_mem, 4
__setup_str_early_parse_mem:
	.ascii	"mem\000"
	.section	__ksymtab_strings,"a",@progbits
	.type	__kstrtab_mips_io_port_base, @object
	.size	__kstrtab_mips_io_port_base, 18
__kstrtab_mips_io_port_base:
	.ascii	"mips_io_port_base\000"
	.type	__kstrtab_mips_machtype, @object
	.size	__kstrtab_mips_machtype, 14
__kstrtab_mips_machtype:
	.ascii	"mips_machtype\000"
	.type	__kstrtab_PCI_DMA_BUS_IS_PHYS, @object
	.size	__kstrtab_PCI_DMA_BUS_IS_PHYS, 20
__kstrtab_PCI_DMA_BUS_IS_PHYS:
	.ascii	"PCI_DMA_BUS_IS_PHYS\000"
	.type	__kstrtab_cpu_data, @object
	.size	__kstrtab_cpu_data, 9
__kstrtab_cpu_data:
	.ascii	"cpu_data\000"
	.ident	"GCC: (Buildroot 2011.08) 4.6.1"
