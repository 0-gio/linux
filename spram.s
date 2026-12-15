	.file	1 "spram.c"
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
	.section	.cpuinit.text,"ax",@progbits
	.align	2
$LCOLDB0:
$LHOTB0:
	.align	2
	.set	nomips16
	.ent	bis_c0_errctl
	.type	bis_c0_errctl, @function
bis_c0_errctl:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
#APP
 # 45 "arch/mips/kernel/spram.c" 1
	mfc0	$2, $26
	
 # 0 "" 2
#NO_APP
	or	$4,$2,$4
#APP
 # 46 "arch/mips/kernel/spram.c" 1
	mtc0	$4, $26
	
 # 0 "" 2
#NO_APP
	j	$31
	.end	bis_c0_errctl
	.size	bis_c0_errctl, .-bis_c0_errctl
$LCOLDE0:
$LHOTE0:
	.align	2
$LCOLDB1:
$LHOTB1:
	.align	2
	.set	nomips16
	.ent	ispram_store_tag
	.type	ispram_store_tag, @function
ispram_store_tag:
	.frame	$sp,32,$31		# vars= 0, regs= 3/0, args= 16, gp= 0
	.mask	0x80030000,-4
	.fmask	0x00000000,0
	addiu	$sp,$sp,-32
	sw	$31,28($sp)
	sw	$17,24($sp)
	sw	$16,20($sp)
	move	$17,$4
	move	$16,$5
	.set	noreorder
	.set	nomacro
	jal	bis_c0_errctl
	li	$4,268435456			# 0x10000000
	.set	macro
	.set	reorder

#APP
 # 254 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsmtregs.h" 1
		.set	mips32r2				
	ehb						
	.set	mips0					

 # 0 "" 2
 # 58 "arch/mips/kernel/spram.c" 1
	mtc0	$16, $28
	
 # 0 "" 2
 # 254 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsmtregs.h" 1
		.set	mips32r2				
	ehb						
	.set	mips0					

 # 0 "" 2
#NO_APP
	li	$3,-2147483648			# 0xffffffff80000000
	or	$17,$17,$3
#APP
 # 61 "arch/mips/kernel/spram.c" 1
		.set	push					
	.set	noreorder				
	.set	mips3
					
	cache	8, 0($17)					
	.set	pop					

 # 0 "" 2
 # 254 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsmtregs.h" 1
		.set	mips32r2				
	ehb						
	.set	mips0					

 # 0 "" 2
 # 64 "arch/mips/kernel/spram.c" 1
	mtc0	$2, $26
	
 # 0 "" 2
 # 254 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsmtregs.h" 1
		.set	mips32r2				
	ehb						
	.set	mips0					

 # 0 "" 2
#NO_APP
	lw	$31,28($sp)
	lw	$17,24($sp)
	lw	$16,20($sp)
	.set	noreorder
	.set	nomacro
	j	$31
	addiu	$sp,$sp,32
	.set	macro
	.set	reorder

	.end	ispram_store_tag
	.size	ispram_store_tag, .-ispram_store_tag
$LCOLDE1:
$LHOTE1:
	.align	2
$LCOLDB2:
$LHOTB2:
	.align	2
	.set	nomips16
	.ent	ispram_load_tag
	.type	ispram_load_tag, @function
ispram_load_tag:
	.frame	$sp,24,$31		# vars= 0, regs= 2/0, args= 16, gp= 0
	.mask	0x80010000,-4
	.fmask	0x00000000,0
	addiu	$sp,$sp,-24
	sw	$31,20($sp)
	sw	$16,16($sp)
	move	$16,$4
	.set	noreorder
	.set	nomacro
	jal	bis_c0_errctl
	li	$4,268435456			# 0x10000000
	.set	macro
	.set	reorder

	move	$3,$2
#APP
 # 254 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsmtregs.h" 1
		.set	mips32r2				
	ehb						
	.set	mips0					

 # 0 "" 2
#NO_APP
	li	$2,-2147483648			# 0xffffffff80000000
	or	$16,$16,$2
#APP
 # 77 "arch/mips/kernel/spram.c" 1
		.set	push					
	.set	noreorder				
	.set	mips3
					
	cache	4, 0($16)					
	.set	pop					

 # 0 "" 2
 # 254 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsmtregs.h" 1
		.set	mips32r2				
	ehb						
	.set	mips0					

 # 0 "" 2
 # 79 "arch/mips/kernel/spram.c" 1
	mfc0	$2, $28
	
 # 0 "" 2
 # 254 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsmtregs.h" 1
		.set	mips32r2				
	ehb						
	.set	mips0					

 # 0 "" 2
 # 81 "arch/mips/kernel/spram.c" 1
	mtc0	$3, $26
	
 # 0 "" 2
 # 254 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsmtregs.h" 1
		.set	mips32r2				
	ehb						
	.set	mips0					

 # 0 "" 2
#NO_APP
	lw	$31,20($sp)
	lw	$16,16($sp)
	.set	noreorder
	.set	nomacro
	j	$31
	addiu	$sp,$sp,24
	.set	macro
	.set	reorder

	.end	ispram_load_tag
	.size	ispram_load_tag, .-ispram_load_tag
$LCOLDE2:
$LHOTE2:
	.align	2
$LCOLDB3:
$LHOTB3:
	.align	2
	.set	nomips16
	.ent	dspram_store_tag
	.type	dspram_store_tag, @function
dspram_store_tag:
	.frame	$sp,32,$31		# vars= 0, regs= 3/0, args= 16, gp= 0
	.mask	0x80030000,-4
	.fmask	0x00000000,0
	addiu	$sp,$sp,-32
	sw	$31,28($sp)
	sw	$17,24($sp)
	sw	$16,20($sp)
	move	$17,$4
	move	$16,$5
	.set	noreorder
	.set	nomacro
	jal	bis_c0_errctl
	li	$4,268435456			# 0x10000000
	.set	macro
	.set	reorder

#APP
 # 254 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsmtregs.h" 1
		.set	mips32r2				
	ehb						
	.set	mips0					

 # 0 "" 2
 # 94 "arch/mips/kernel/spram.c" 1
	.set	mips32
	mtc0	$16, $28, 2
	.set	mips0
 # 0 "" 2
 # 254 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsmtregs.h" 1
		.set	mips32r2				
	ehb						
	.set	mips0					

 # 0 "" 2
#NO_APP
	li	$3,-2147483648			# 0xffffffff80000000
	or	$17,$17,$3
#APP
 # 96 "arch/mips/kernel/spram.c" 1
		.set	push					
	.set	noreorder				
	.set	mips3
					
	cache	9, 0($17)					
	.set	pop					

 # 0 "" 2
 # 254 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsmtregs.h" 1
		.set	mips32r2				
	ehb						
	.set	mips0					

 # 0 "" 2
 # 98 "arch/mips/kernel/spram.c" 1
	mtc0	$2, $26
	
 # 0 "" 2
 # 254 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsmtregs.h" 1
		.set	mips32r2				
	ehb						
	.set	mips0					

 # 0 "" 2
#NO_APP
	lw	$31,28($sp)
	lw	$17,24($sp)
	lw	$16,20($sp)
	.set	noreorder
	.set	nomacro
	j	$31
	addiu	$sp,$sp,32
	.set	macro
	.set	reorder

	.end	dspram_store_tag
	.size	dspram_store_tag, .-dspram_store_tag
$LCOLDE3:
$LHOTE3:
	.align	2
$LCOLDB4:
$LHOTB4:
	.align	2
	.set	nomips16
	.ent	dspram_load_tag
	.type	dspram_load_tag, @function
dspram_load_tag:
	.frame	$sp,24,$31		# vars= 0, regs= 2/0, args= 16, gp= 0
	.mask	0x80010000,-4
	.fmask	0x00000000,0
	addiu	$sp,$sp,-24
	sw	$31,20($sp)
	sw	$16,16($sp)
	move	$16,$4
	.set	noreorder
	.set	nomacro
	jal	bis_c0_errctl
	li	$4,268435456			# 0x10000000
	.set	macro
	.set	reorder

	move	$3,$2
#APP
 # 254 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsmtregs.h" 1
		.set	mips32r2				
	ehb						
	.set	mips0					

 # 0 "" 2
#NO_APP
	li	$2,-2147483648			# 0xffffffff80000000
	or	$16,$16,$2
#APP
 # 110 "arch/mips/kernel/spram.c" 1
		.set	push					
	.set	noreorder				
	.set	mips3
					
	cache	5, 0($16)					
	.set	pop					

 # 0 "" 2
 # 254 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsmtregs.h" 1
		.set	mips32r2				
	ehb						
	.set	mips0					

 # 0 "" 2
 # 112 "arch/mips/kernel/spram.c" 1
	.set	mips32
	mfc0	$2, $28, 2
	.set	mips0
	
 # 0 "" 2
 # 254 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsmtregs.h" 1
		.set	mips32r2				
	ehb						
	.set	mips0					

 # 0 "" 2
 # 114 "arch/mips/kernel/spram.c" 1
	mtc0	$3, $26
	
 # 0 "" 2
 # 254 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsmtregs.h" 1
		.set	mips32r2				
	ehb						
	.set	mips0					

 # 0 "" 2
#NO_APP
	lw	$31,20($sp)
	lw	$16,16($sp)
	.set	noreorder
	.set	nomacro
	j	$31
	addiu	$sp,$sp,24
	.set	macro
	.set	reorder

	.end	dspram_load_tag
	.size	dspram_load_tag, .-dspram_load_tag
$LCOLDE4:
$LHOTE4:
	.section	.rodata.str1.4,"aMS",@progbits,1
	.align	2
$LC5:
	.ascii	",enabled\000"
	.align	2
$LC6:
	.ascii	"\000"
	.align	2
$LC7:
	.ascii	"DSPRAM\000"
	.align	2
$LC8:
	.ascii	"<3>vp=%p wrote=%08x got=%08x\012\000"
	.align	2
$LC9:
	.ascii	"<6>%s%d: PA=%08x,Size=%08x%s\012\000"
	.section	.cpuinit.text
	.align	2
$LCOLDB10:
	.text
	.align	2
$LHOTB10:
	.section	.cpuinit.text
	.align	2
	.set	nomips16
	.ent	probe_spram
	.type	probe_spram, @function
probe_spram:
	.frame	$sp,80,$31		# vars= 16, regs= 10/0, args= 24, gp= 0
	.mask	0xc0ff0000,-4
	.fmask	0x00000000,0
	addiu	$sp,$sp,-80
	sw	$31,76($sp)
	sw	$fp,72($sp)
	sw	$23,68($sp)
	sw	$22,64($sp)
	sw	$21,60($sp)
	sw	$20,56($sp)
	sw	$19,52($sp)
	sw	$18,48($sp)
	sw	$17,44($sp)
	sw	$16,40($sp)
	sw	$4,80($sp)
	move	$fp,$5
	move	$21,$6
	sw	$7,92($sp)
	move	$18,$0
	move	$16,$0
	move	$22,$0
	move	$20,$0
	move	$23,$0
	lui	$2,%hi($LC7)
	addiu	$2,$2,%lo($LC7)
	sw	$2,24($sp)
	lui	$2,%hi($LC8)
	addiu	$2,$2,%lo($LC8)
	sw	$2,32($sp)
	lui	$2,%hi($LC9)
	addiu	$2,$2,%lo($LC9)
	sw	$2,28($sp)
$L17:
	sll	$19,$18,4
	.set	noreorder
	.set	nomacro
	jalr	$21
	move	$4,$19
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	jalr	$21
	addiu	$4,$19,8
	.set	macro
	.set	reorder

	li	$17,-4096			# 0xfffffffffffff000
	and	$17,$2,$17
	.set	noreorder
	.set	nomacro
	beq	$17,$0,$L18
	lw	$31,76($sp)
	.set	macro
	.set	reorder

	beq	$18,$0,$L8
	bne	$16,$22,$L9
	beq	$17,$23,$L18
$L9:
	.set	noreorder
	.set	nomacro
	beq	$17,$20,$L18
	lw	$31,76($sp)
	.set	macro
	.set	reorder

$L8:
	addiu	$fp,$fp,-1
	addu	$fp,$fp,$17
	subu	$16,$0,$17
	and	$16,$16,$fp
	li	$20,-4096			# 0xfffffffffffff000
	and	$5,$16,$20
	move	$4,$19
	lw	$2,92($sp)
	.set	noreorder
	.set	nomacro
	jalr	$2
	ori	$5,$5,0x80
	.set	macro
	.set	reorder

	addu	$fp,$16,$17
	.set	noreorder
	.set	nomacro
	jalr	$21
	move	$4,$19
	.set	macro
	.set	reorder

	and	$16,$2,$20
	andi	$20,$2,0x80
	movz	$22,$16,$18
	movz	$23,$17,$18
	lw	$2,80($sp)
	lw	$3,24($sp)
#APP
 # 77 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/string.h" 1
	.set	noreorder
	.set	noat
	lbu	$4,($2)
1:	lbu	$1,($3)
	addiu	$2,1
	bne	$1,$4,2f
	addiu	$3,1
	bnez	$4,1b
	lbu	$4,($2)
	move	$4,$1
2:	subu	$4,$1
3:	.set	at
	.set	reorder
 # 0 "" 2
#NO_APP
	.set	noreorder
	.set	nomacro
	bne	$4,$0,$L19
	lui	$3,%hi(_printk)
	.set	macro
	.set	reorder

	li	$19,-1610612736			# 0xffffffffa0000000
	or	$19,$16,$19
	li	$2,1515847680			# 0x5a5a0000
	ori	$2,$2,0xa5a5
	sw	$2,0($19)
	li	$3,-1515913216			# 0xffffffffa5a50000
	addiu	$3,$3,23130
	sw	$3,4($19)
#APP
 # 184 "arch/mips/kernel/spram.c" 1
	.set	push
	.set	noreorder
	.set	mips2
	sync
	.set	pop
 # 0 "" 2
#NO_APP
	lw	$7,0($19)
	.set	noreorder
	.set	nomacro
	beq	$7,$2,$L12
	lui	$3,%hi(_printk)
	.set	macro
	.set	reorder

	lw	$2,%lo(_printk)($3)
	lw	$4,32($sp)
	move	$5,$19
	li	$6,1515847680			# 0x5a5a0000
	.set	noreorder
	.set	nomacro
	jalr	$2
	ori	$6,$6,0xa5a5
	.set	macro
	.set	reorder

$L12:
	lw	$7,4($19)
	li	$2,-1515913216			# 0xffffffffa5a50000
	addiu	$2,$2,23130
	.set	noreorder
	.set	nomacro
	beq	$7,$2,$L11
	lui	$4,%hi(_printk)
	.set	macro
	.set	reorder

	lw	$2,%lo(_printk)($4)
	lw	$4,32($sp)
	addiu	$5,$19,4
	li	$6,-1515913216			# 0xffffffffa5a50000
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$6,$6,23130
	.set	macro
	.set	reorder

$L11:
	lui	$3,%hi(_printk)
$L19:
	lw	$2,%lo(_printk)($3)
	lui	$4,%hi($LC6)
	.set	noreorder
	.set	nomacro
	beq	$20,$0,$L13
	addiu	$3,$4,%lo($LC6)
	.set	macro
	.set	reorder

	lui	$3,%hi($LC5)
	addiu	$3,$3,%lo($LC5)
$L13:
	sw	$17,16($sp)
	sw	$3,20($sp)
	lw	$4,28($sp)
	lw	$5,80($sp)
	move	$6,$18
	.set	noreorder
	.set	nomacro
	jalr	$2
	move	$7,$16
	.set	macro
	.set	reorder

	addiu	$18,$18,1
	li	$2,8			# 0x8
	.set	noreorder
	.set	nomacro
	bne	$18,$2,$L17
	move	$20,$17
	.set	macro
	.set	reorder

	lw	$31,76($sp)
$L18:
	lw	$fp,72($sp)
	lw	$23,68($sp)
	lw	$22,64($sp)
	lw	$21,60($sp)
	lw	$20,56($sp)
	lw	$19,52($sp)
	lw	$18,48($sp)
	lw	$17,44($sp)
	lw	$16,40($sp)
	.set	noreorder
	.set	nomacro
	j	$31
	addiu	$sp,$sp,80
	.set	macro
	.set	reorder

	.end	probe_spram
	.size	probe_spram, .-probe_spram
$LCOLDE10:
	.text
$LHOTE10:
	.section	.cpuinit.text
	.section	.rodata.str1.4
	.align	2
$LC11:
	.ascii	"ISPRAM\000"
	.section	.cpuinit.text
	.align	2
$LCOLDB12:
	.text
	.align	2
$LHOTB12:
	.section	.cpuinit.text
	.align	2
	.globl	spram_config
	.set	nomips16
	.ent	spram_config
	.type	spram_config, @function
spram_config:
	.frame	$sp,24,$31		# vars= 0, regs= 2/0, args= 16, gp= 0
	.mask	0x80010000,-4
	.fmask	0x00000000,0
	addiu	$sp,$sp,-24
	sw	$31,20($sp)
	sw	$16,16($sp)
	lui	$2,%hi(cpu_data+24)
	lw	$2,%lo(cpu_data+24)($2)
	addiu	$2,$2,-51
	sltu	$3,$2,4
	.set	noreorder
	.set	nomacro
	beq	$3,$0,$L20
	li	$3,1			# 0x1
	.set	macro
	.set	reorder

	sll	$2,$3,$2
	andi	$2,$2,0xb
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L24
	lw	$31,20($sp)
	.set	macro
	.set	reorder

#APP
 # 211 "arch/mips/kernel/spram.c" 1
	mfc0	$16, $16
	
 # 0 "" 2
#NO_APP
	ext	$2,$16,24,1
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L23
	lui	$4,%hi($LC11)
	.set	macro
	.set	reorder

	addiu	$4,$4,%lo($LC11)
	li	$5,469762048			# 0x1c000000
	lui	$6,%hi(ispram_load_tag)
	addiu	$6,$6,%lo(ispram_load_tag)
	lui	$7,%hi(ispram_store_tag)
	.set	noreorder
	.set	nomacro
	jal	probe_spram
	addiu	$7,$7,%lo(ispram_store_tag)
	.set	macro
	.set	reorder

$L23:
	ext	$16,$16,23,1
	.set	noreorder
	.set	nomacro
	beq	$16,$0,$L24
	lw	$31,20($sp)
	.set	macro
	.set	reorder

	lui	$4,%hi($LC7)
	addiu	$4,$4,%lo($LC7)
	li	$5,470810624			# 0x1c100000
	lui	$6,%hi(dspram_load_tag)
	addiu	$6,$6,%lo(dspram_load_tag)
	lui	$7,%hi(dspram_store_tag)
	.set	noreorder
	.set	nomacro
	jal	probe_spram
	addiu	$7,$7,%lo(dspram_store_tag)
	.set	macro
	.set	reorder

$L20:
	lw	$31,20($sp)
$L24:
	lw	$16,16($sp)
	.set	noreorder
	.set	nomacro
	j	$31
	addiu	$sp,$sp,24
	.set	macro
	.set	reorder

	.end	spram_config
	.size	spram_config, .-spram_config
$LCOLDE12:
	.text
$LHOTE12:
	.section	.cpuinit.text
	.ident	"GCC: (Buildroot 2011.08) 4.6.1"
