	.file	1 "irq_cpu.c"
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
	.section	.text.unlikely.unmask_mips_irq,"ax",@progbits
	.align	2
$LCOLDB0:
	.section	.text.unmask_mips_irq,"ax",@progbits
$LHOTB0:
	.align	2
	.align	5
	.set	nomips16
	.ent	unmask_mips_irq
	.type	unmask_mips_irq, @function
unmask_mips_irq:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
#APP
 # 1533 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsregs.h" 1
	mfc0	$2, $12
	
 # 0 "" 2
#NO_APP
	li	$3,256			# 0x100
	sll	$4,$3,$4
	or	$4,$2,$4
#APP
 # 1533 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsregs.h" 1
	mtc0	$4, $12
	
 # 0 "" 2
 # 60 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/hazards.h" 1
	irq_enable_hazard
 # 0 "" 2
#NO_APP
	j	$31
	.end	unmask_mips_irq
	.size	unmask_mips_irq, .-unmask_mips_irq
	.section	.text.unlikely.unmask_mips_irq
$LCOLDE0:
	.section	.text.unmask_mips_irq
$LHOTE0:
	.section	.text.unlikely.mask_mips_irq,"ax",@progbits
	.align	2
$LCOLDB1:
	.section	.text.mask_mips_irq,"ax",@progbits
$LHOTB1:
	.align	2
	.align	5
	.set	nomips16
	.ent	mask_mips_irq
	.type	mask_mips_irq, @function
mask_mips_irq:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
#APP
 # 1533 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsregs.h" 1
	mfc0	$2, $12
	
 # 0 "" 2
#NO_APP
	li	$3,256			# 0x100
	sll	$4,$3,$4
	nor	$4,$0,$4
	and	$4,$2,$4
#APP
 # 1533 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsregs.h" 1
	mtc0	$4, $12
	
 # 0 "" 2
 # 63 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/hazards.h" 1
	irq_disable_hazard
 # 0 "" 2
#NO_APP
	j	$31
	.end	mask_mips_irq
	.size	mask_mips_irq, .-mask_mips_irq
	.section	.text.unlikely.mask_mips_irq
$LCOLDE1:
	.section	.text.mask_mips_irq
$LHOTE1:
	.section	.text.unlikely.mips_mt_cpu_irq_startup,"ax",@progbits
	.align	2
$LCOLDB2:
	.section	.text.mips_mt_cpu_irq_startup,"ax",@progbits
$LHOTB2:
	.align	2
	.align	5
	.set	nomips16
	.ent	mips_mt_cpu_irq_startup
	.type	mips_mt_cpu_irq_startup, @function
mips_mt_cpu_irq_startup:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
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
#NO_APP
	li	$3,256			# 0x100
	sll	$4,$3,$4
#APP
 # 1534 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsregs.h" 1
	mfc0	$5, $13
	
 # 0 "" 2
#NO_APP
	nor	$3,$0,$4
	and	$3,$5,$3
#APP
 # 1534 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsregs.h" 1
	mtc0	$3, $13
	
 # 0 "" 2
#NO_APP
	andi	$2,$2,0x1
	beq	$2,$0,$L4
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
$L4:
#APP
 # 1533 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsregs.h" 1
	mfc0	$2, $12
	
 # 0 "" 2
#NO_APP
	or	$4,$2,$4
#APP
 # 1533 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsregs.h" 1
	mtc0	$4, $12
	
 # 0 "" 2
 # 60 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/hazards.h" 1
	irq_enable_hazard
 # 0 "" 2
#NO_APP
	.set	noreorder
	.set	nomacro
	j	$31
	move	$2,$0
	.set	macro
	.set	reorder

	.end	mips_mt_cpu_irq_startup
	.size	mips_mt_cpu_irq_startup, .-mips_mt_cpu_irq_startup
	.section	.text.unlikely.mips_mt_cpu_irq_startup
$LCOLDE2:
	.section	.text.mips_mt_cpu_irq_startup
$LHOTE2:
	.section	.text.unlikely.mips_mt_cpu_irq_ack,"ax",@progbits
	.align	2
$LCOLDB3:
	.section	.text.mips_mt_cpu_irq_ack,"ax",@progbits
$LHOTB3:
	.align	2
	.align	5
	.set	nomips16
	.ent	mips_mt_cpu_irq_ack
	.type	mips_mt_cpu_irq_ack, @function
mips_mt_cpu_irq_ack:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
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
 # 1534 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsregs.h" 1
	mfc0	$3, $13
	
 # 0 "" 2
#NO_APP
	li	$5,256			# 0x100
	sll	$4,$5,$4
	nor	$4,$0,$4
	and	$3,$3,$4
#APP
 # 1534 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsregs.h" 1
	mtc0	$3, $13
	
 # 0 "" 2
#NO_APP
	andi	$2,$2,0x1
	beq	$2,$0,$L7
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
$L7:
#APP
 # 1533 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsregs.h" 1
	mfc0	$2, $12
	
 # 0 "" 2
#NO_APP
	and	$4,$2,$4
#APP
 # 1533 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsregs.h" 1
	mtc0	$4, $12
	
 # 0 "" 2
 # 63 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/hazards.h" 1
	irq_disable_hazard
 # 0 "" 2
#NO_APP
	j	$31
	.end	mips_mt_cpu_irq_ack
	.size	mips_mt_cpu_irq_ack, .-mips_mt_cpu_irq_ack
	.section	.text.unlikely.mips_mt_cpu_irq_ack
$LCOLDE3:
	.section	.text.mips_mt_cpu_irq_ack
$LHOTE3:
	.section	.rodata.str1.4,"aMS",@progbits,1
	.align	2
$LC4:
	.ascii	"[%s] irq_base %d\012\000"
	.section	.init.text,"ax",@progbits
	.align	2
$LCOLDB5:
	.text
	.align	2
$LHOTB5:
	.section	.init.text
	.align	2
	.globl	mips_cpu_irq_init
	.set	nomips16
	.ent	mips_cpu_irq_init
	.type	mips_cpu_irq_init, @function
mips_cpu_irq_init:
	.frame	$sp,40,$31		# vars= 0, regs= 5/0, args= 16, gp= 0
	.mask	0x800f0000,-4
	.fmask	0x00000000,0
	addiu	$sp,$sp,-40
	sw	$31,36($sp)
	sw	$19,32($sp)
	sw	$18,28($sp)
	sw	$17,24($sp)
	sw	$16,20($sp)
	lui	$2,%hi(_printk)
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC4)
	addiu	$4,$4,%lo($LC4)
	lui	$5,%hi(__func__.8901)
	addiu	$5,$5,%lo(__func__.8901)
	.set	noreorder
	.set	nomacro
	jalr	$2
	move	$6,$0
	.set	macro
	.set	reorder

#APP
 # 1533 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsregs.h" 1
	mfc0	$3, $12
	
 # 0 "" 2
#NO_APP
	li	$2,-65536			# 0xffffffffffff0000
	addiu	$2,$2,255
	and	$2,$3,$2
#APP
 # 1533 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsregs.h" 1
	mtc0	$2, $12
	
 # 0 "" 2
 # 1534 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsregs.h" 1
	mfc0	$3, $13
	
 # 0 "" 2
#NO_APP
	li	$2,-65536			# 0xffffffffffff0000
	addiu	$2,$2,255
	and	$2,$3,$2
#APP
 # 1534 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsregs.h" 1
	mtc0	$2, $13
	
 # 0 "" 2
#NO_APP
	lui	$2,%hi(cpu_data+12)
	lw	$2,%lo(cpu_data+12)($2)
	andi	$2,$2,0x20
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L9
	move	$4,$0
	.set	macro
	.set	reorder

	li	$16,2			# 0x2
$L13:
	lui	$17,%hi(mips_cpu_irq_controller)
	addiu	$17,$17,%lo(mips_cpu_irq_controller)
	lui	$18,%hi(handle_percpu_irq)
	addiu	$18,$18,%lo(handle_percpu_irq)
	.set	noreorder
	.set	nomacro
	j	$L10
	li	$19,8			# 0x8
	.set	macro
	.set	reorder

$L9:
	lui	$16,%hi(mips_mt_cpu_irq_controller)
	addiu	$5,$16,%lo(mips_mt_cpu_irq_controller)
	lui	$17,%hi(handle_percpu_irq)
	.set	noreorder
	.set	nomacro
	jal	set_irq_chip_and_handler
	addiu	$6,$17,%lo(handle_percpu_irq)
	.set	macro
	.set	reorder

	li	$4,1			# 0x1
	addiu	$5,$16,%lo(mips_mt_cpu_irq_controller)
	.set	noreorder
	.set	nomacro
	jal	set_irq_chip_and_handler
	addiu	$6,$17,%lo(handle_percpu_irq)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L13
	li	$16,2			# 0x2
	.set	macro
	.set	reorder

$L10:
	move	$4,$16
$L14:
	move	$5,$17
	.set	noreorder
	.set	nomacro
	jal	set_irq_chip_and_handler
	move	$6,$18
	.set	macro
	.set	reorder

	addiu	$16,$16,1
	.set	noreorder
	.set	nomacro
	bne	$16,$19,$L14
	move	$4,$16
	.set	macro
	.set	reorder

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

	.end	mips_cpu_irq_init
	.size	mips_cpu_irq_init, .-mips_cpu_irq_init
$LCOLDE5:
	.text
$LHOTE5:
	.section	.init.text
	.rdata
	.align	2
	.type	__func__.8901, @object
	.size	__func__.8901, 18
__func__.8901:
	.ascii	"mips_cpu_irq_init\000"
	.section	.rodata.str1.4
	.align	2
$LC6:
	.ascii	"MIPS\000"
	.data
	.align	2
	.type	mips_mt_cpu_irq_controller, @object
	.size	mips_mt_cpu_irq_controller, 64
mips_mt_cpu_irq_controller:
	.word	$LC6
	.word	mips_mt_cpu_irq_startup
	.space	12
	.word	mips_mt_cpu_irq_ack
	.word	mask_mips_irq
	.word	mips_mt_cpu_irq_ack
	.word	unmask_mips_irq
	.word	unmask_mips_irq
	.space	24
	.align	2
	.type	mips_cpu_irq_controller, @object
	.size	mips_cpu_irq_controller, 64
mips_cpu_irq_controller:
	.word	$LC6
	.space	16
	.word	mask_mips_irq
	.word	mask_mips_irq
	.word	mask_mips_irq
	.word	unmask_mips_irq
	.word	unmask_mips_irq
	.space	24
	.ident	"GCC: (Buildroot 2011.08) 4.6.1"
