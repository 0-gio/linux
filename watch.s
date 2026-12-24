	.file	1 "watch.c"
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
	.section	.text.unlikely.mips_install_watch_registers,"ax",@progbits
	.align	2
$LCOLDB0:
	.section	.text.mips_install_watch_registers,"ax",@progbits
$LHOTB0:
	.align	2
	.align	5
	.globl	mips_install_watch_registers
	.set	nomips16
	.ent	mips_install_watch_registers
	.type	mips_install_watch_registers, @function
mips_install_watch_registers:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	lui	$3,%hi(cpu_data+100)
	lw	$3,%lo(cpu_data+100)($3)
	li	$4,2			# 0x2
	.set	noreorder
	.set	nomacro
	beq	$3,$4,$L4
	lw	$2,0($28)
	.set	macro
	.set	reorder

	sltu	$4,$3,3
	.set	noreorder
	.set	nomacro
	beq	$4,$0,$L7
	li	$4,3			# 0x3
	.set	macro
	.set	reorder

	li	$4,1			# 0x1
	beq	$3,$4,$L3
$L2:
#APP
 # 12 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bug.h" 1
	break 512
 # 0 "" 2
	.align	5
#NO_APP
$L8:
	j	$L8
$L7:
	.set	noreorder
	.set	nomacro
	beq	$3,$4,$L5
	li	$4,4			# 0x4
	.set	macro
	.set	reorder

	bne	$3,$4,$L2
$L6:
	lw	$3,880($2)
#APP
 # 26 "arch/mips/kernel/watch.c" 1
	.set	mips32
	mtc0	$3, $18, 3
	.set	mips0
 # 0 "" 2
#NO_APP
	lhu	$4,890($2)
	li	$3,1073741824			# 0x40000000
	addiu	$3,$3,7
	or	$3,$4,$3
#APP
 # 29 "arch/mips/kernel/watch.c" 1
	.set	mips32
	mtc0	$3, $19, 3
	.set	mips0
 # 0 "" 2
#NO_APP
$L5:
	lw	$3,876($2)
#APP
 # 31 "arch/mips/kernel/watch.c" 1
	.set	mips32
	mtc0	$3, $18, 2
	.set	mips0
 # 0 "" 2
#NO_APP
	lhu	$4,888($2)
	li	$3,1073741824			# 0x40000000
	addiu	$3,$3,7
	or	$3,$4,$3
#APP
 # 32 "arch/mips/kernel/watch.c" 1
	.set	mips32
	mtc0	$3, $19, 2
	.set	mips0
 # 0 "" 2
#NO_APP
$L4:
	lw	$3,872($2)
#APP
 # 34 "arch/mips/kernel/watch.c" 1
	.set	mips32
	mtc0	$3, $18, 1
	.set	mips0
 # 0 "" 2
#NO_APP
	lhu	$4,886($2)
	li	$3,1073741824			# 0x40000000
	addiu	$3,$3,7
	or	$3,$4,$3
#APP
 # 35 "arch/mips/kernel/watch.c" 1
	.set	mips32
	mtc0	$3, $19, 1
	.set	mips0
 # 0 "" 2
#NO_APP
$L3:
	lw	$3,868($2)
#APP
 # 37 "arch/mips/kernel/watch.c" 1
	mtc0	$3, $18
	
 # 0 "" 2
#NO_APP
	lhu	$3,884($2)
	li	$2,1073741824			# 0x40000000
	addiu	$2,$2,7
	or	$2,$3,$2
#APP
 # 38 "arch/mips/kernel/watch.c" 1
	mtc0	$2, $19
	
 # 0 "" 2
#NO_APP
	j	$31
	.end	mips_install_watch_registers
	.size	mips_install_watch_registers, .-mips_install_watch_registers
	.section	.text.unlikely.mips_install_watch_registers
$LCOLDE0:
	.section	.text.mips_install_watch_registers
$LHOTE0:
	.section	.text.unlikely.mips_read_watch_registers,"ax",@progbits
	.align	2
$LCOLDB1:
	.section	.text.mips_read_watch_registers,"ax",@progbits
$LHOTB1:
	.align	2
	.align	5
	.globl	mips_read_watch_registers
	.set	nomips16
	.ent	mips_read_watch_registers
	.type	mips_read_watch_registers, @function
mips_read_watch_registers:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	lui	$3,%hi(cpu_data+100)
	lw	$3,%lo(cpu_data+100)($3)
	li	$4,2			# 0x2
	.set	noreorder
	.set	nomacro
	beq	$3,$4,$L13
	lw	$2,0($28)
	.set	macro
	.set	reorder

	sltu	$4,$3,3
	.set	noreorder
	.set	nomacro
	beq	$4,$0,$L16
	li	$4,3			# 0x3
	.set	macro
	.set	reorder

	li	$4,1			# 0x1
	beq	$3,$4,$L12
$L11:
#APP
 # 12 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bug.h" 1
	break 512
 # 0 "" 2
	.align	5
#NO_APP
$L17:
	j	$L17
$L16:
	.set	noreorder
	.set	nomacro
	beq	$3,$4,$L14
	li	$4,4			# 0x4
	.set	macro
	.set	reorder

	bne	$3,$4,$L11
$L15:
#APP
 # 55 "arch/mips/kernel/watch.c" 1
	.set	mips32
	mfc0	$4, $19, 3
	.set	mips0
	
 # 0 "" 2
#NO_APP
	andi	$4,$4,0xfff
	sh	$4,890($2)
$L14:
#APP
 # 57 "arch/mips/kernel/watch.c" 1
	.set	mips32
	mfc0	$4, $19, 2
	.set	mips0
	
 # 0 "" 2
#NO_APP
	andi	$4,$4,0xfff
	sh	$4,888($2)
$L13:
#APP
 # 59 "arch/mips/kernel/watch.c" 1
	.set	mips32
	mfc0	$4, $19, 1
	.set	mips0
	
 # 0 "" 2
#NO_APP
	andi	$4,$4,0xfff
	sh	$4,886($2)
$L12:
#APP
 # 61 "arch/mips/kernel/watch.c" 1
	mfc0	$4, $19
	
 # 0 "" 2
#NO_APP
	andi	$4,$4,0xfff
	li	$5,1			# 0x1
	.set	noreorder
	.set	nomacro
	beq	$3,$5,$L19
	sh	$4,884($2)
	.set	macro
	.set	reorder

$L20:
	j	$31
$L19:
	andi	$3,$4,0x7
	bne	$3,$0,$L20
	lw	$3,868($2)
	andi	$3,$3,0x7
	or	$4,$4,$3
	.set	noreorder
	.set	nomacro
	j	$31
	sh	$4,884($2)
	.set	macro
	.set	reorder

	.end	mips_read_watch_registers
	.size	mips_read_watch_registers, .-mips_read_watch_registers
	.section	.text.unlikely.mips_read_watch_registers
$LCOLDE1:
	.section	.text.mips_read_watch_registers
$LHOTE1:
	.section	.text.unlikely.mips_clear_watch_registers,"ax",@progbits
	.align	2
$LCOLDB2:
	.section	.text.mips_clear_watch_registers,"ax",@progbits
$LHOTB2:
	.align	2
	.align	5
	.globl	mips_clear_watch_registers
	.set	nomips16
	.ent	mips_clear_watch_registers
	.type	mips_clear_watch_registers, @function
mips_clear_watch_registers:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	lui	$2,%hi(cpu_data)
	addiu	$2,$2,%lo(cpu_data)
	lw	$3,96($2)
	sltu	$3,$3,9
	bne	$3,$0,$L33
$L22:
#APP
 # 12 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bug.h" 1
	break 512
 # 0 "" 2
	.align	5
#NO_APP
$L32:
	j	$L32
$L33:
	lw	$3,96($2)
	sll	$3,$3,2
	lui	$2,%hi($L31)
	addiu	$2,$2,%lo($L31)
	addu	$2,$2,$3
	lw	$2,0($2)
	j	$2
	.rdata
	.align	2
	.align	2
$L31:
	.word	$L22
	.word	$L23
	.word	$L24
	.word	$L25
	.word	$L26
	.word	$L27
	.word	$L28
	.word	$L29
	.word	$L30
	.section	.text.mips_clear_watch_registers
$L30:
#APP
 # 85 "arch/mips/kernel/watch.c" 1
	.set	mips32
	mtc0	$0, $18, 7
	.set	mips0
 # 0 "" 2
#NO_APP
$L29:
#APP
 # 87 "arch/mips/kernel/watch.c" 1
	.set	mips32
	mtc0	$0, $18, 6
	.set	mips0
 # 0 "" 2
#NO_APP
$L28:
#APP
 # 89 "arch/mips/kernel/watch.c" 1
	.set	mips32
	mtc0	$0, $18, 5
	.set	mips0
 # 0 "" 2
#NO_APP
$L27:
#APP
 # 91 "arch/mips/kernel/watch.c" 1
	.set	mips32
	mtc0	$0, $18, 4
	.set	mips0
 # 0 "" 2
#NO_APP
$L26:
#APP
 # 93 "arch/mips/kernel/watch.c" 1
	.set	mips32
	mtc0	$0, $18, 3
	.set	mips0
 # 0 "" 2
#NO_APP
$L25:
#APP
 # 95 "arch/mips/kernel/watch.c" 1
	.set	mips32
	mtc0	$0, $18, 2
	.set	mips0
 # 0 "" 2
#NO_APP
$L24:
#APP
 # 97 "arch/mips/kernel/watch.c" 1
	.set	mips32
	mtc0	$0, $18, 1
	.set	mips0
 # 0 "" 2
#NO_APP
$L23:
#APP
 # 99 "arch/mips/kernel/watch.c" 1
	mtc0	$0, $18
	
 # 0 "" 2
#NO_APP
	j	$31
	.end	mips_clear_watch_registers
	.size	mips_clear_watch_registers, .-mips_clear_watch_registers
	.section	.text.unlikely.mips_clear_watch_registers
$LCOLDE2:
	.section	.text.mips_clear_watch_registers
$LHOTE2:
	.section	.cpuinit.text,"ax",@progbits
	.align	2
$LCOLDB3:
	.text
	.align	2
$LHOTB3:
	.section	.cpuinit.text
	.align	2
	.globl	mips_probe_watch_registers
	.set	nomips16
	.ent	mips_probe_watch_registers
	.type	mips_probe_watch_registers, @function
mips_probe_watch_registers:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	lw	$2,8($4)
	andi	$2,$2,0x100
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L36
	li	$2,7			# 0x7
	.set	macro
	.set	reorder

#APP
 # 113 "arch/mips/kernel/watch.c" 1
	mtc0	$2, $18
	
 # 0 "" 2
 # 114 "arch/mips/kernel/watch.c" 1
	mfc0	$3, $18
	
 # 0 "" 2
 # 115 "arch/mips/kernel/watch.c" 1
	mtc0	$0, $18
	
 # 0 "" 2
#NO_APP
	li	$2,1			# 0x1
	sw	$2,96($4)
	sw	$2,100($4)
#APP
 # 122 "arch/mips/kernel/watch.c" 1
	mfc0	$2, $19
	
 # 0 "" 2
#NO_APP
	ori	$2,$2,0xff8
#APP
 # 123 "arch/mips/kernel/watch.c" 1
	mtc0	$2, $19
	
 # 0 "" 2
 # 124 "arch/mips/kernel/watch.c" 1
	mfc0	$2, $19
	
 # 0 "" 2
#NO_APP
	andi	$5,$2,0xff8
	andi	$3,$3,0x7
	or	$3,$5,$3
	.set	noreorder
	.set	nomacro
	bgez	$2,$L36
	sh	$3,104($4)
	.set	macro
	.set	reorder

	li	$2,7			# 0x7
#APP
 # 129 "arch/mips/kernel/watch.c" 1
	.set	mips32
	mtc0	$2, $18, 1
	.set	mips0
 # 0 "" 2
 # 130 "arch/mips/kernel/watch.c" 1
	.set	mips32
	mfc0	$3, $18, 1
	.set	mips0
	
 # 0 "" 2
 # 131 "arch/mips/kernel/watch.c" 1
	.set	mips32
	mtc0	$0, $18, 1
	.set	mips0
 # 0 "" 2
#NO_APP
	li	$2,2			# 0x2
	sw	$2,96($4)
	sw	$2,100($4)
#APP
 # 136 "arch/mips/kernel/watch.c" 1
	.set	mips32
	mfc0	$2, $19, 1
	.set	mips0
	
 # 0 "" 2
#NO_APP
	ori	$2,$2,0xff8
#APP
 # 137 "arch/mips/kernel/watch.c" 1
	.set	mips32
	mtc0	$2, $19, 1
	.set	mips0
 # 0 "" 2
 # 138 "arch/mips/kernel/watch.c" 1
	.set	mips32
	mfc0	$2, $19, 1
	.set	mips0
	
 # 0 "" 2
#NO_APP
	andi	$5,$2,0xff8
	andi	$3,$3,0x7
	or	$3,$5,$3
	.set	noreorder
	.set	nomacro
	bgez	$2,$L36
	sh	$3,106($4)
	.set	macro
	.set	reorder

	li	$2,7			# 0x7
#APP
 # 143 "arch/mips/kernel/watch.c" 1
	.set	mips32
	mtc0	$2, $18, 2
	.set	mips0
 # 0 "" 2
 # 144 "arch/mips/kernel/watch.c" 1
	.set	mips32
	mfc0	$3, $18, 2
	.set	mips0
	
 # 0 "" 2
 # 145 "arch/mips/kernel/watch.c" 1
	.set	mips32
	mtc0	$0, $18, 2
	.set	mips0
 # 0 "" 2
#NO_APP
	li	$2,3			# 0x3
	sw	$2,96($4)
	sw	$2,100($4)
#APP
 # 150 "arch/mips/kernel/watch.c" 1
	.set	mips32
	mfc0	$2, $19, 2
	.set	mips0
	
 # 0 "" 2
#NO_APP
	ori	$2,$2,0xff8
#APP
 # 151 "arch/mips/kernel/watch.c" 1
	.set	mips32
	mtc0	$2, $19, 2
	.set	mips0
 # 0 "" 2
 # 152 "arch/mips/kernel/watch.c" 1
	.set	mips32
	mfc0	$2, $19, 2
	.set	mips0
	
 # 0 "" 2
#NO_APP
	andi	$5,$2,0xff8
	andi	$3,$3,0x7
	or	$3,$5,$3
	.set	noreorder
	.set	nomacro
	bgez	$2,$L36
	sh	$3,108($4)
	.set	macro
	.set	reorder

	li	$2,7			# 0x7
#APP
 # 157 "arch/mips/kernel/watch.c" 1
	.set	mips32
	mtc0	$2, $18, 3
	.set	mips0
 # 0 "" 2
 # 158 "arch/mips/kernel/watch.c" 1
	.set	mips32
	mfc0	$3, $18, 3
	.set	mips0
	
 # 0 "" 2
 # 159 "arch/mips/kernel/watch.c" 1
	.set	mips32
	mtc0	$0, $18, 3
	.set	mips0
 # 0 "" 2
#NO_APP
	li	$2,4			# 0x4
	sw	$2,96($4)
	sw	$2,100($4)
#APP
 # 164 "arch/mips/kernel/watch.c" 1
	.set	mips32
	mfc0	$2, $19, 3
	.set	mips0
	
 # 0 "" 2
#NO_APP
	ori	$2,$2,0xff8
#APP
 # 165 "arch/mips/kernel/watch.c" 1
	.set	mips32
	mtc0	$2, $19, 3
	.set	mips0
 # 0 "" 2
 # 166 "arch/mips/kernel/watch.c" 1
	.set	mips32
	mfc0	$2, $19, 3
	.set	mips0
	
 # 0 "" 2
#NO_APP
	andi	$5,$2,0xff8
	andi	$3,$3,0x7
	or	$3,$5,$3
	.set	noreorder
	.set	nomacro
	bgez	$2,$L36
	sh	$3,110($4)
	.set	macro
	.set	reorder

	li	$2,5			# 0x5
	sw	$2,96($4)
#APP
 # 173 "arch/mips/kernel/watch.c" 1
	.set	mips32
	mfc0	$2, $19, 4
	.set	mips0
	
 # 0 "" 2
#NO_APP
	.set	noreorder
	.set	nomacro
	bgez	$2,$L36
	li	$2,6			# 0x6
	.set	macro
	.set	reorder

	sw	$2,96($4)
#APP
 # 178 "arch/mips/kernel/watch.c" 1
	.set	mips32
	mfc0	$2, $19, 5
	.set	mips0
	
 # 0 "" 2
#NO_APP
	.set	noreorder
	.set	nomacro
	bgez	$2,$L36
	li	$2,7			# 0x7
	.set	macro
	.set	reorder

	sw	$2,96($4)
#APP
 # 183 "arch/mips/kernel/watch.c" 1
	.set	mips32
	mfc0	$2, $19, 6
	.set	mips0
	
 # 0 "" 2
#NO_APP
	.set	noreorder
	.set	nomacro
	bgez	$2,$L36
	li	$2,8			# 0x8
	.set	macro
	.set	reorder

	sw	$2,96($4)
$L36:
	j	$31
	.end	mips_probe_watch_registers
	.size	mips_probe_watch_registers, .-mips_probe_watch_registers
$LCOLDE3:
	.text
$LHOTE3:
	.section	.cpuinit.text
	.ident	"GCC: (Buildroot 2011.08) 4.6.1"
