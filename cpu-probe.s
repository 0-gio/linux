	.file	1 "cpu-probe.c"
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
	.section	.text.unlikely.r3081_wait,"ax",@progbits
	.align	2
$LCOLDB0:
	.section	.text.r3081_wait,"ax",@progbits
$LHOTB0:
	.align	2
	.align	5
	.set	nomips16
	.ent	r3081_wait
	.type	r3081_wait, @function
r3081_wait:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
#APP
 # 41 "arch/mips/kernel/cpu-probe.c" 1
	mfc0	$3, $3
	
 # 0 "" 2
#NO_APP
	li	$2,33554432			# 0x2000000
	or	$2,$3,$2
#APP
 # 42 "arch/mips/kernel/cpu-probe.c" 1
	mtc0	$2, $3
	
 # 0 "" 2
#NO_APP
	j	$31
	.end	r3081_wait
	.size	r3081_wait, .-r3081_wait
	.section	.text.unlikely.r3081_wait
$LCOLDE0:
	.section	.text.r3081_wait
$LHOTE0:
	.section	.text.unlikely.au1k_wait,"ax",@progbits
	.align	2
$LCOLDB1:
	.section	.text.au1k_wait,"ax",@progbits
$LHOTB1:
	.align	2
	.align	5
	.set	nomips16
	.ent	au1k_wait
	.type	au1k_wait, @function
au1k_wait:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	lui	$2,%hi(au1k_wait)
	addiu	$2,$2,%lo(au1k_wait)
#APP
 # 104 "arch/mips/kernel/cpu-probe.c" 1
		.set	mips3			
	cache	0x14, 0($2)		
	cache	0x14, 32($2)		
	sync				
	nop				
	wait				
	nop				
	nop				
	nop				
	nop				
	.set	mips0			

 # 0 "" 2
#NO_APP
	j	$31
	.end	au1k_wait
	.size	au1k_wait, .-au1k_wait
	.section	.text.unlikely.au1k_wait
$LCOLDE1:
	.section	.text.au1k_wait
$LHOTE1:
	.section	.init.text,"ax",@progbits
	.align	2
$LCOLDB2:
$LHOTB2:
	.align	2
	.set	nomips16
	.ent	wait_disable
	.type	wait_disable, @function
wait_disable:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	li	$3,1			# 0x1
	lui	$2,%hi(nowait)
	sw	$3,%lo(nowait)($2)
	j	$31
	li	$2,1			# 0x1

	.set	macro
	.set	reorder
	.end	wait_disable
	.size	wait_disable, .-wait_disable
$LCOLDE2:
$LHOTE2:
	.section	.cpuinit.text,"ax",@progbits
	.align	2
$LCOLDB3:
	.text
	.align	2
$LHOTB3:
	.section	.cpuinit.text
	.align	2
	.set	nomips16
	.ent	decode_configs
	.type	decode_configs, @function
decode_configs:
	.frame	$sp,24,$31		# vars= 0, regs= 1/0, args= 16, gp= 0
	.mask	0x80000000,-4
	.fmask	0x00000000,0
	addiu	$sp,$sp,-24
	sw	$31,20($sp)
	li	$2,65536			# 0x10000
	addiu	$2,$2,8842
	sw	$2,8($4)
	li	$2,1			# 0x1
	sb	$2,69($4)
#APP
 # 615 "arch/mips/kernel/cpu-probe.c" 1
	mfc0	$5, $16
	
 # 0 "" 2
#NO_APP
	ext	$3,$5,7,3
	li	$2,1			# 0x1
	.set	noreorder
	.set	nomacro
	bne	$3,$2,$L31
	ext	$2,$5,13,2
	.set	macro
	.set	reorder

	li	$2,65536			# 0x10000
	addiu	$2,$2,8843
	sw	$2,8($4)
	ext	$2,$5,13,2
$L31:
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L7
	li	$3,2			# 0x2
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	bne	$2,$3,$L6
	ext	$2,$5,10,3
	.set	macro
	.set	reorder

	j	$L28
$L7:
	ext	$2,$5,10,3
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L9
	li	$3,1			# 0x1
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	bne	$2,$3,$L6
	li	$2,64			# 0x40
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L11
	sw	$2,28($4)
	.set	macro
	.set	reorder

$L9:
	li	$2,32			# 0x20
	.set	noreorder
	.set	nomacro
	j	$L11
	sw	$2,28($4)
	.set	macro
	.set	reorder

$L28:
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L12
	li	$3,1			# 0x1
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	bne	$2,$3,$L6
	li	$2,256			# 0x100
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L30
	sw	$2,28($4)
	.set	macro
	.set	reorder

$L12:
	li	$2,128			# 0x80
	sw	$2,28($4)
$L30:
$L11:
	li	$2,-2147483648			# 0xffffffff80000000
	and	$5,$5,$2
	sltu	$2,$5,1
#APP
 # 30 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bug.h" 1
	tne $0, $2, 512
 # 0 "" 2
#NO_APP
	bne	$5,$0,$L14
	j	$L22
$L6:
	lui	$4,%hi(unknown_isa)
	.set	noreorder
	.set	nomacro
	jal	panic
	addiu	$4,$4,%lo(unknown_isa)
	.set	macro
	.set	reorder

$L14:
#APP
 # 659 "arch/mips/kernel/cpu-probe.c" 1
	.set	mips32
	mfc0	$2, $16, 1
	.set	mips0
	
 # 0 "" 2
#NO_APP
	andi	$3,$2,0x20
	.set	noreorder
	.set	nomacro
	beq	$3,$0,$L32
	andi	$3,$2,0x8
	.set	macro
	.set	reorder

	lw	$3,12($4)
	ori	$3,$3,0x2
	sw	$3,12($4)
	andi	$3,$2,0x8
$L32:
	.set	noreorder
	.set	nomacro
	beq	$3,$0,$L33
	andi	$3,$2,0x4
	.set	macro
	.set	reorder

	lw	$3,8($4)
	ori	$3,$3,0x100
	sw	$3,8($4)
	andi	$3,$2,0x4
$L33:
	.set	noreorder
	.set	nomacro
	beq	$3,$0,$L34
	andi	$3,$2,0x2
	.set	macro
	.set	reorder

	lw	$3,12($4)
	ori	$3,$3,0x1
	sw	$3,12($4)
	andi	$3,$2,0x2
$L34:
	.set	noreorder
	.set	nomacro
	beq	$3,$0,$L35
	andi	$3,$2,0x1
	.set	macro
	.set	reorder

	lw	$3,8($4)
	ori	$3,$3,0x4000
	sw	$3,8($4)
	andi	$3,$2,0x1
$L35:
	.set	noreorder
	.set	nomacro
	beq	$3,$0,$L36
	ext	$3,$2,25,6
	.set	macro
	.set	reorder

	lw	$3,8($4)
	ori	$3,$3,0x60
	sw	$3,8($4)
	ext	$3,$2,25,6
$L36:
	addiu	$3,$3,1
	.set	noreorder
	.set	nomacro
	bgez	$2,$L22
	sw	$3,32($4)
	.set	macro
	.set	reorder

#APP
 # 683 "arch/mips/kernel/cpu-probe.c" 1
	.set	mips32
	mfc0	$2, $16, 2
	.set	mips0
	
 # 0 "" 2
#NO_APP
	andi	$3,$2,0xf0
	beq	$3,$0,$L21
	lbu	$3,69($4)
	andi	$3,$3,0xfe
	sb	$3,69($4)
$L21:
	bgez	$2,$L22
#APP
 # 695 "arch/mips/kernel/cpu-probe.c" 1
	.set	mips32
	mfc0	$2, $16, 3
	.set	mips0
	
 # 0 "" 2
#NO_APP
	andi	$3,$2,0x2
	.set	noreorder
	.set	nomacro
	beq	$3,$0,$L37
	andi	$3,$2,0x400
	.set	macro
	.set	reorder

	lw	$3,12($4)
	ori	$3,$3,0x8
	sw	$3,12($4)
	andi	$3,$2,0x400
$L37:
	.set	noreorder
	.set	nomacro
	beq	$3,$0,$L38
	andi	$3,$2,0x20
	.set	macro
	.set	reorder

	lw	$3,12($4)
	ori	$3,$3,0x10
	sw	$3,12($4)
	andi	$3,$2,0x20
$L38:
	.set	noreorder
	.set	nomacro
	beq	$3,$0,$L39
	andi	$3,$2,0x40
	.set	macro
	.set	reorder

	lw	$5,8($4)
	li	$3,524288			# 0x80000
	or	$3,$5,$3
	sw	$3,8($4)
	andi	$3,$2,0x40
$L39:
	.set	noreorder
	.set	nomacro
	beq	$3,$0,$L40
	andi	$3,$2,0x4
	.set	macro
	.set	reorder

	lw	$5,8($4)
	li	$3,1048576			# 0x100000
	or	$3,$5,$3
	sw	$3,8($4)
	andi	$3,$2,0x4
$L40:
	beq	$3,$0,$L27
	lw	$3,12($4)
	ori	$3,$3,0x20
	sw	$3,12($4)
$L27:
	andi	$2,$2,0x2000
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L22
	li	$2,2097152			# 0x200000
	.set	macro
	.set	reorder

	lw	$3,8($4)
	or	$2,$3,$2
	sw	$2,8($4)
$L22:
	jal	mips_probe_watch_registers
	lw	$31,20($sp)
	.set	noreorder
	.set	nomacro
	j	$31
	addiu	$sp,$sp,24
	.set	macro
	.set	reorder

	.end	decode_configs
	.size	decode_configs, .-decode_configs
$LCOLDE3:
	.text
$LHOTE3:
	.section	.cpuinit.text
	.section	.text.unlikely.r39xx_wait,"ax",@progbits
	.align	2
$LCOLDB4:
	.section	.text.r39xx_wait,"ax",@progbits
$LHOTB4:
	.align	2
	.align	5
	.set	nomips16
	.ent	r39xx_wait
	.type	r39xx_wait, @function
r39xx_wait:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
#APP
 # 102 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/irqflags.h" 1
	raw_local_irq_disable
 # 0 "" 2
#NO_APP
	lw	$2,8($28)
	ext	$2,$2,2,1
	bne	$2,$0,$L42
#APP
 # 49 "arch/mips/kernel/cpu-probe.c" 1
	mfc0	$2, $3
	
 # 0 "" 2
#NO_APP
	ori	$2,$2,0x100
#APP
 # 49 "arch/mips/kernel/cpu-probe.c" 1
	mtc0	$2, $3
	
 # 0 "" 2
#NO_APP
$L42:
#APP
 # 52 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/irqflags.h" 1
	raw_local_irq_enable
 # 0 "" 2
#NO_APP
	j	$31
	.end	r39xx_wait
	.size	r39xx_wait, .-r39xx_wait
	.section	.text.unlikely.r39xx_wait
$LCOLDE4:
	.section	.text.r39xx_wait
$LHOTE4:
	.section	.text.unlikely.r4k_wait_irqoff,"ax",@progbits
	.align	2
$LCOLDB5:
	.section	.text.r4k_wait_irqoff,"ax",@progbits
$LHOTB5:
	.align	2
	.align	5
	.globl	r4k_wait_irqoff
	.set	nomips16
	.ent	r4k_wait_irqoff
	.type	r4k_wait_irqoff, @function
r4k_wait_irqoff:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
#APP
 # 102 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/irqflags.h" 1
	raw_local_irq_disable
 # 0 "" 2
#NO_APP
	lw	$2,8($28)
	ext	$2,$2,2,1
	bne	$2,$0,$L45
#APP
 # 66 "arch/mips/kernel/cpu-probe.c" 1
		.set	push		
	.set	mips3		
	wait			
	.set	pop		

 # 0 "" 2
#NO_APP
$L45:
#APP
 # 52 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/irqflags.h" 1
	raw_local_irq_enable
 # 0 "" 2
 # 71 "arch/mips/kernel/cpu-probe.c" 1
	 	.globl __pastwait	
__pastwait:			

 # 0 "" 2
#NO_APP
	j	$31
	.end	r4k_wait_irqoff
	.size	r4k_wait_irqoff, .-r4k_wait_irqoff
	.section	.text.unlikely.r4k_wait_irqoff
$LCOLDE5:
	.section	.text.r4k_wait_irqoff
$LHOTE5:
	.section	.text.unlikely.rm7k_wait_irqoff,"ax",@progbits
	.align	2
$LCOLDB6:
	.section	.text.rm7k_wait_irqoff,"ax",@progbits
$LHOTB6:
	.align	2
	.align	5
	.set	nomips16
	.ent	rm7k_wait_irqoff
	.type	rm7k_wait_irqoff, @function
rm7k_wait_irqoff:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
#APP
 # 102 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/irqflags.h" 1
	raw_local_irq_disable
 # 0 "" 2
#NO_APP
	lw	$2,8($28)
	ext	$2,$2,2,1
	bne	$2,$0,$L47
#APP
 # 84 "arch/mips/kernel/cpu-probe.c" 1
		.set	push					
	.set	mips3					
	.set	noat					
	mfc0	$1, $12					
	sync						
	mtc0	$1, $12		# stalls until W stage	
	wait						
	mtc0	$1, $12		# stalls until W stage	
	.set	pop					

 # 0 "" 2
#NO_APP
$L47:
#APP
 # 52 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/irqflags.h" 1
	raw_local_irq_enable
 # 0 "" 2
#NO_APP
	j	$31
	.end	rm7k_wait_irqoff
	.size	rm7k_wait_irqoff, .-rm7k_wait_irqoff
	.section	.text.unlikely.rm7k_wait_irqoff
$LCOLDE6:
	.section	.text.rm7k_wait_irqoff
$LHOTE6:
	.section	.rodata.str1.4,"aMS",@progbits,1
	.align	2
$LC7:
	.ascii	"Wait instruction disabled.\012\000"
	.align	2
$LC8:
	.ascii	"<3>[%s] cpu_wait already set up %pF\012\000"
	.section	.init.text
	.align	2
$LCOLDB9:
	.text
	.align	2
$LHOTB9:
	.section	.init.text
	.align	2
	.globl	check_wait
	.set	nomips16
	.ent	check_wait
	.type	check_wait, @function
check_wait:
	.frame	$sp,24,$31		# vars= 0, regs= 1/0, args= 16, gp= 0
	.mask	0x80000000,-4
	.fmask	0x00000000,0
	addiu	$sp,$sp,-24
	sw	$31,20($sp)
	lui	$2,%hi(nowait)
	lw	$2,%lo(nowait)($2)
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L49
	lui	$2,%hi(cpu_data+24)
	.set	macro
	.set	reorder

	lui	$2,%hi(_printk)
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC7)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$4,$4,%lo($LC7)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L63
	lw	$31,20($sp)
	.set	macro
	.set	reorder

$L49:
	lw	$2,%lo(cpu_data+24)($2)
	addiu	$2,$2,-7
	sltu	$3,$2,61
	.set	noreorder
	.set	nomacro
	beq	$3,$0,$L64
	lw	$31,20($sp)
	.set	macro
	.set	reorder

	sll	$2,$2,2
	lui	$3,%hi($L60)
	addiu	$3,$3,%lo($L60)
	addu	$2,$3,$2
	lw	$2,0($2)
	j	$2
	.rdata
	.align	2
	.align	2
$L60:
	.word	$L51
	.word	$L51
	.word	$L48
	.word	$L48
	.word	$L48
	.word	$L48
	.word	$L48
	.word	$L52
	.word	$L48
	.word	$L48
	.word	$L48
	.word	$L48
	.word	$L48
	.word	$L52
	.word	$L52
	.word	$L52
	.word	$L52
	.word	$L52
	.word	$L48
	.word	$L48
	.word	$L52
	.word	$L48
	.word	$L48
	.word	$L48
	.word	$L48
	.word	$L48
	.word	$L48
	.word	$L48
	.word	$L48
	.word	$L48
	.word	$L48
	.word	$L48
	.word	$L48
	.word	$L53
	.word	$L48
	.word	$L54
	.word	$L55
	.word	$L48
	.word	$L48
	.word	$L48
	.word	$L56
	.word	$L52
	.word	$L52
	.word	$L52
	.word	$L57
	.word	$L57
	.word	$L57
	.word	$L58
	.word	$L59
	.word	$L59
	.word	$L59
	.word	$L59
	.word	$L59
	.word	$L59
	.word	$L59
	.word	$L52
	.word	$L52
	.word	$L48
	.word	$L52
	.word	$L48
	.word	$L52
	.section	.init.text
$L51:
	lui	$3,%hi(r3081_wait)
	addiu	$3,$3,%lo(r3081_wait)
	lui	$2,%hi(cpu_wait)
	.set	noreorder
	.set	nomacro
	j	$L48
	sw	$3,%lo(cpu_wait)($2)
	.set	macro
	.set	reorder

$L56:
	lui	$3,%hi(r39xx_wait)
	addiu	$3,$3,%lo(r39xx_wait)
	lui	$2,%hi(cpu_wait)
	.set	noreorder
	.set	nomacro
	j	$L48
	sw	$3,%lo(cpu_wait)($2)
	.set	macro
	.set	reorder

$L52:
	lui	$3,%hi(r4k_wait)
	addiu	$3,$3,%lo(r4k_wait)
	lui	$2,%hi(cpu_wait)
	.set	noreorder
	.set	nomacro
	j	$L48
	sw	$3,%lo(cpu_wait)($2)
	.set	macro
	.set	reorder

$L53:
	lui	$3,%hi(rm7k_wait_irqoff)
	addiu	$3,$3,%lo(rm7k_wait_irqoff)
	lui	$2,%hi(cpu_wait)
	.set	noreorder
	.set	nomacro
	j	$L48
	sw	$3,%lo(cpu_wait)($2)
	.set	macro
	.set	reorder

$L57:
	lui	$2,%hi(cpu_wait)
	lw	$6,%lo(cpu_wait)($2)
	.set	noreorder
	.set	nomacro
	bne	$6,$0,$L61
	lui	$2,%hi(_printk)
	.set	macro
	.set	reorder

#APP
 # 172 "arch/mips/kernel/cpu-probe.c" 1
	.set	mips32
	mfc0	$2, $16, 7
	.set	mips0
	
 # 0 "" 2
#NO_APP
	.set	noreorder
	.set	nomacro
	bgez	$2,$L62
	lui	$3,%hi(r4k_wait)
	.set	macro
	.set	reorder

	lui	$3,%hi(r4k_wait_irqoff)
	addiu	$3,$3,%lo(r4k_wait_irqoff)
	lui	$2,%hi(cpu_wait)
	.set	noreorder
	.set	nomacro
	j	$L48
	sw	$3,%lo(cpu_wait)($2)
	.set	macro
	.set	reorder

$L62:
	addiu	$3,$3,%lo(r4k_wait)
	lui	$2,%hi(cpu_wait)
	.set	noreorder
	.set	nomacro
	j	$L48
	sw	$3,%lo(cpu_wait)($2)
	.set	macro
	.set	reorder

$L61:
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC8)
	addiu	$4,$4,%lo($LC8)
	lui	$5,%hi(__func__.9471)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$5,$5,%lo(__func__.9471)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L63
	lw	$31,20($sp)
	.set	macro
	.set	reorder

$L58:
	lui	$3,%hi(r4k_wait)
	addiu	$3,$3,%lo(r4k_wait)
	lui	$2,%hi(cpu_wait)
	sw	$3,%lo(cpu_wait)($2)
	lui	$2,%hi(cpu_data+16)
	lbu	$2,%lo(cpu_data+19)($2)
	sltu	$2,$2,68
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L64
	lw	$31,20($sp)
	.set	macro
	.set	reorder

	lui	$3,%hi(r4k_wait_irqoff)
	addiu	$3,$3,%lo(r4k_wait_irqoff)
	lui	$2,%hi(cpu_wait)
	.set	noreorder
	.set	nomacro
	j	$L48
	sw	$3,%lo(cpu_wait)($2)
	.set	macro
	.set	reorder

$L55:
	lui	$3,%hi(r4k_wait_irqoff)
	addiu	$3,$3,%lo(r4k_wait_irqoff)
	lui	$2,%hi(cpu_wait)
	.set	noreorder
	.set	nomacro
	j	$L48
	sw	$3,%lo(cpu_wait)($2)
	.set	macro
	.set	reorder

$L59:
	lui	$2,%hi(allow_au1k_wait)
	lw	$2,%lo(allow_au1k_wait)($2)
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L64
	lw	$31,20($sp)
	.set	macro
	.set	reorder

	lui	$3,%hi(au1k_wait)
	addiu	$3,$3,%lo(au1k_wait)
	lui	$2,%hi(cpu_wait)
	.set	noreorder
	.set	nomacro
	j	$L48
	sw	$3,%lo(cpu_wait)($2)
	.set	macro
	.set	reorder

$L54:
	lui	$2,%hi(cpu_data+16)
	lbu	$2,%lo(cpu_data+19)($2)
	sltu	$2,$2,64
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L48
	lui	$3,%hi(r4k_wait)
	.set	macro
	.set	reorder

	addiu	$3,$3,%lo(r4k_wait)
	lui	$2,%hi(cpu_wait)
	sw	$3,%lo(cpu_wait)($2)
$L48:
	lw	$31,20($sp)
$L63:
$L64:
	.set	noreorder
	.set	nomacro
	j	$31
	addiu	$sp,$sp,24
	.set	macro
	.set	reorder

	.end	check_wait
	.size	check_wait, .-check_wait
$LCOLDE9:
	.text
$LHOTE9:
	.section	.init.text
	.align	2
$LCOLDB10:
	.text
	.align	2
$LHOTB10:
	.section	.init.text
	.align	2
	.globl	check_bugs32
	.set	nomips16
	.ent	check_bugs32
	.type	check_bugs32, @function
check_bugs32:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	lui	$2,%hi(cpu_data+24)
	lw	$3,%lo(cpu_data+24)($2)
	li	$2,52			# 0x34
	.set	noreorder
	.set	nomacro
	bne	$3,$2,$L68
	lui	$2,%hi(cpu_data+16)
	.set	macro
	.set	reorder

	lbu	$2,%lo(cpu_data+19)($2)
	sltu	$2,$2,35
	beq	$2,$0,$L68
#APP
 # 239 "arch/mips/kernel/cpu-probe.c" 1
	.set	mips32
	mfc0	$2, $16, 7
	.set	mips0
	
 # 0 "" 2
#NO_APP
	ori	$2,$2,0x4
#APP
 # 239 "arch/mips/kernel/cpu-probe.c" 1
	.set	mips32
	mtc0	$2, $16, 7
	.set	mips0
 # 0 "" 2
#NO_APP
$L68:
	j	$31
	.end	check_bugs32
	.size	check_bugs32, .-check_bugs32
$LCOLDE10:
	.text
$LHOTE10:
	.section	.init.text
	.section	.rodata.str1.4
	.align	2
$LC11:
	.ascii	"R2000\000"
	.align	2
$LC12:
	.ascii	"R3000A\000"
	.align	2
$LC13:
	.ascii	"R3000\000"
	.align	2
$LC14:
	.ascii	"R4400PC\000"
	.align	2
$LC15:
	.ascii	"R4000PC\000"
	.align	2
$LC16:
	.ascii	"R4400SC\000"
	.align	2
$LC17:
	.ascii	"R4000SC\000"
	.align	2
$LC18:
	.ascii	"NEC VR4111\000"
	.align	2
$LC19:
	.ascii	"NEC VR4121\000"
	.align	2
$LC20:
	.ascii	"NEC VR4122\000"
	.align	2
$LC21:
	.ascii	"NEC VR4181A\000"
	.align	2
$LC22:
	.ascii	"NEC VR4131\000"
	.align	2
$LC23:
	.ascii	"NEC VR4133\000"
	.align	2
$LC24:
	.ascii	"<6>Unexpected CPU of NEC VR4100 series\012\000"
	.align	2
$LC25:
	.ascii	"NEC Vr41xx\000"
	.align	2
$LC26:
	.ascii	"R4300\000"
	.align	2
$LC27:
	.ascii	"R4600\000"
	.align	2
$LC28:
	.ascii	"TX3927\000"
	.align	2
$LC29:
	.ascii	"TX3912\000"
	.align	2
$LC30:
	.ascii	"TX3922\000"
	.align	2
$LC31:
	.ascii	"R4700\000"
	.align	2
$LC32:
	.ascii	"R49XX\000"
	.align	2
$LC33:
	.ascii	"R5000\000"
	.align	2
$LC34:
	.ascii	"R5432\000"
	.align	2
$LC35:
	.ascii	"R5500\000"
	.align	2
$LC36:
	.ascii	"Nevada\000"
	.align	2
$LC37:
	.ascii	"R6000\000"
	.align	2
$LC38:
	.ascii	"R6000A\000"
	.align	2
$LC39:
	.ascii	"RM7000\000"
	.align	2
$LC40:
	.ascii	"RM9000\000"
	.align	2
$LC41:
	.ascii	"RM8000\000"
	.align	2
$LC42:
	.ascii	"R10000\000"
	.align	2
$LC43:
	.ascii	"R12000\000"
	.align	2
$LC44:
	.ascii	"R14000\000"
	.align	2
$LC45:
	.ascii	"ICT Loongson-2\000"
	.align	2
$LC46:
	.ascii	"MIPS 4Kc\000"
	.align	2
$LC47:
	.ascii	"MIPS 4KEc\000"
	.align	2
$LC48:
	.ascii	"MIPS 4KSc\000"
	.align	2
$LC49:
	.ascii	"MIPS 5Kc\000"
	.align	2
$LC50:
	.ascii	"MIPS 20Kc\000"
	.align	2
$LC51:
	.ascii	"MIPS 24Kc\000"
	.align	2
$LC52:
	.ascii	"MIPS 25Kc\000"
	.align	2
$LC53:
	.ascii	"MIPS 34Kc\000"
	.align	2
$LC54:
	.ascii	"MIPS 74Kc\000"
	.align	2
$LC55:
	.ascii	"MIPS 1004Kc\000"
	.align	2
$LC56:
	.ascii	"Au1000\000"
	.align	2
$LC57:
	.ascii	"Au1500\000"
	.align	2
$LC58:
	.ascii	"Au1100\000"
	.align	2
$LC59:
	.ascii	"Au1550\000"
	.align	2
$LC60:
	.ascii	"Au1200\000"
	.align	2
$LC61:
	.ascii	"Au1250\000"
	.align	2
$LC62:
	.ascii	"Au1210\000"
	.align	2
$LC63:
	.ascii	"Unknown Au Core!\000"
	.align	2
$LC64:
	.ascii	"SiByte SB1\000"
	.align	2
$LC65:
	.ascii	"SiByte SB1A\000"
	.align	2
$LC66:
	.ascii	"Broadcom BCM3302\000"
	.align	2
$LC67:
	.ascii	"Broadcom BCM4710\000"
	.align	2
$LC68:
	.ascii	"Sandcraft SR71000\000"
	.align	2
$LC69:
	.ascii	"Philips PR4450\000"
	.section	.cpuinit.text
	.align	2
$LCOLDB70:
	.text
	.align	2
$LHOTB70:
	.section	.cpuinit.text
	.align	2
	.globl	cpu_probe
	.set	nomips16
	.ent	cpu_probe
	.type	cpu_probe, @function
cpu_probe:
	.frame	$sp,24,$31		# vars= 0, regs= 2/0, args= 16, gp= 0
	.mask	0x80010000,-4
	.fmask	0x00000000,0
	addiu	$sp,$sp,-24
	sw	$31,20($sp)
	sw	$16,16($sp)
	lui	$2,%hi(cpu_data)
	addiu	$2,$2,%lo(cpu_data)
	sw	$0,20($2)
	sw	$0,24($2)
#APP
 # 909 "arch/mips/kernel/cpu-probe.c" 1
	mfc0	$3, $15
	
 # 0 "" 2
#NO_APP
	sw	$3,16($2)
	li	$2,16711680			# 0xff0000
	and	$2,$3,$2
	li	$4,196608			# 0x30000
	.set	noreorder
	.set	nomacro
	beq	$2,$4,$L74
	addiu	$4,$4,1
	.set	macro
	.set	reorder

	sltu	$4,$2,$4
	.set	noreorder
	.set	nomacro
	beq	$4,$0,$L78
	li	$4,65536			# 0x10000
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	beq	$2,$4,$L72
	li	$4,131072			# 0x20000
	.set	macro
	.set	reorder

	beq	$2,$4,$L73
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L71
	li	$4,4096			# 0x1000
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L181
	lui	$2,%hi(__cpu_name)
	.set	macro
	.set	reorder

$L78:
	li	$3,327680			# 0x50000
	.set	noreorder
	.set	nomacro
	beq	$2,$3,$L76
	li	$3,393216			# 0x60000
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	beq	$2,$3,$L77
	li	$3,262144			# 0x40000
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	bne	$2,$3,$L181
	lui	$2,%hi(__cpu_name)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L166
	lui	$16,%hi(cpu_data)
	.set	macro
	.set	reorder

$L71:
	andi	$2,$3,0xff00
	.set	noreorder
	.set	nomacro
	beq	$2,$4,$L89
	sltu	$4,$2,4097
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	beq	$4,$0,$L101
	li	$4,10240			# 0x2800
	.set	macro
	.set	reorder

	li	$4,1536			# 0x600
	.set	noreorder
	.set	nomacro
	beq	$2,$4,$L83
	sltu	$4,$2,1537
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	beq	$4,$0,$L102
	li	$4,3072			# 0xc00
	.set	macro
	.set	reorder

	li	$4,512			# 0x200
	.set	noreorder
	.set	nomacro
	beq	$2,$4,$L80
	sltu	$4,$2,513
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	beq	$4,$0,$L103
	li	$4,768			# 0x300
	.set	macro
	.set	reorder

	li	$3,256			# 0x100
	.set	noreorder
	.set	nomacro
	bne	$2,$3,$L70
	lui	$2,%hi(cpu_data)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L167
	addiu	$2,$2,%lo(cpu_data)
	.set	macro
	.set	reorder

$L103:
	.set	noreorder
	.set	nomacro
	beq	$2,$4,$L81
	li	$4,1024			# 0x400
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	bne	$2,$4,$L181
	lui	$2,%hi(__cpu_name)
	.set	macro
	.set	reorder

	j	$L168
$L102:
	beq	$2,$4,$L86
	sltu	$3,$2,3073
	.set	noreorder
	.set	nomacro
	beq	$3,$0,$L104
	li	$3,3584			# 0xe00
	.set	macro
	.set	reorder

	li	$3,2304			# 0x900
	.set	noreorder
	.set	nomacro
	beq	$2,$3,$L84
	li	$3,2816			# 0xb00
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	bne	$2,$3,$L70
	lui	$2,%hi(cpu_data)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L169
	addiu	$2,$2,%lo(cpu_data)
	.set	macro
	.set	reorder

$L104:
	.set	noreorder
	.set	nomacro
	beq	$2,$3,$L87
	li	$3,3840			# 0xf00
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	bne	$2,$3,$L70
	lui	$2,%hi(cpu_data)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L170
	addiu	$2,$2,%lo(cpu_data)
	.set	macro
	.set	reorder

$L101:
	.set	noreorder
	.set	nomacro
	beq	$2,$4,$L95
	sltu	$4,$2,10241
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	beq	$4,$0,$L105
	li	$4,21504			# 0x5400
	.set	macro
	.set	reorder

	li	$4,8704			# 0x2200
	beq	$2,$4,$L92
	sltu	$3,$2,8705
	.set	noreorder
	.set	nomacro
	beq	$3,$0,$L106
	li	$3,8960			# 0x2300
	.set	macro
	.set	reorder

	li	$3,8192			# 0x2000
	.set	noreorder
	.set	nomacro
	beq	$2,$3,$L90
	li	$3,8448			# 0x2100
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	bne	$2,$3,$L70
	lui	$2,%hi(cpu_data)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L171
	addiu	$2,$2,%lo(cpu_data)
	.set	macro
	.set	reorder

$L106:
	.set	noreorder
	.set	nomacro
	beq	$2,$3,$L93
	li	$3,9984			# 0x2700
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	bne	$2,$3,$L70
	lui	$2,%hi(cpu_data)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L172
	addiu	$2,$2,%lo(cpu_data)
	.set	macro
	.set	reorder

$L105:
	.set	noreorder
	.set	nomacro
	beq	$2,$4,$L98
	sltu	$4,$2,21505
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	beq	$4,$0,$L107
	li	$4,11520			# 0x2d00
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	beq	$2,$4,$L96
	li	$4,43			# 0x2b
	.set	macro
	.set	reorder

	li	$3,13312			# 0x3400
	.set	noreorder
	.set	nomacro
	bne	$2,$3,$L70
	lui	$2,%hi(cpu_data)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L173
	addiu	$2,$2,%lo(cpu_data)
	.set	macro
	.set	reorder

$L107:
	li	$3,21760			# 0x5500
	.set	noreorder
	.set	nomacro
	beq	$2,$3,$L99
	li	$3,25344			# 0x6300
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	bne	$2,$3,$L70
	lui	$2,%hi(cpu_data)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L174
	addiu	$2,$2,%lo(cpu_data)
	.set	macro
	.set	reorder

$L167:
	li	$3,1			# 0x1
	sw	$3,24($2)
	lui	$5,%hi($LC11)
	addiu	$5,$5,%lo($LC11)
	lui	$4,%hi(__cpu_name)
	sw	$5,%lo(__cpu_name)($4)
	sw	$3,28($2)
	li	$3,32773			# 0x8005
	sw	$3,8($2)
#APP
 # 280 "arch/mips/kernel/cpu-probe.c" 1
	mfc0	$3, $12
	
 # 0 "" 2
 # 1533 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsregs.h" 1
	mfc0	$4, $12
	
 # 0 "" 2
#NO_APP
	li	$2,536870912			# 0x20000000
	or	$2,$4,$2
#APP
 # 1533 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsregs.h" 1
	mtc0	$2, $12
	
 # 0 "" 2
 # 256 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/hazards.h" 1
	enable_fpu_hazard
 # 0 "" 2
 # 282 "arch/mips/kernel/cpu-probe.c" 1
	.set	push
	.set	reorder
	cfc1	$2,$0
	.set	pop
 # 0 "" 2
 # 283 "arch/mips/kernel/cpu-probe.c" 1
	mtc0	$3, $12
	
 # 0 "" 2
#NO_APP
	andi	$2,$2,0xff00
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L183
	li	$3,64			# 0x40
	.set	macro
	.set	reorder

	li	$3,32805			# 0x8025
	lui	$2,%hi(cpu_data+8)
	sw	$3,%lo(cpu_data+8)($2)
	li	$3,64			# 0x40
$L183:
	lui	$2,%hi(cpu_data+32)
	.set	noreorder
	.set	nomacro
	j	$L70
	sw	$3,%lo(cpu_data+32)($2)
	.set	macro
	.set	reorder

$L80:
	andi	$3,$3,0xff
	li	$2,48			# 0x30
	.set	noreorder
	.set	nomacro
	bne	$3,$2,$L109
	lui	$2,%hi(cpu_data)
	.set	macro
	.set	reorder

	li	$3,3			# 0x3
	lui	$2,%hi(cpu_data+24)
	sw	$3,%lo(cpu_data+24)($2)
	lui	$3,%hi($LC12)
	addiu	$3,$3,%lo($LC12)
	lui	$2,%hi(__cpu_name)
	.set	noreorder
	.set	nomacro
	j	$L181
	sw	$3,%lo(__cpu_name)($2)
	.set	macro
	.set	reorder

$L109:
	addiu	$2,$2,%lo(cpu_data)
	li	$3,2			# 0x2
	sw	$3,24($2)
	lui	$4,%hi($LC13)
	addiu	$4,$4,%lo($LC13)
	lui	$3,%hi(__cpu_name)
	sw	$4,%lo(__cpu_name)($3)
	li	$3,1			# 0x1
	sw	$3,28($2)
	li	$3,32773			# 0x8005
	sw	$3,8($2)
#APP
 # 280 "arch/mips/kernel/cpu-probe.c" 1
	mfc0	$3, $12
	
 # 0 "" 2
 # 1533 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsregs.h" 1
	mfc0	$4, $12
	
 # 0 "" 2
#NO_APP
	li	$2,536870912			# 0x20000000
	or	$2,$4,$2
#APP
 # 1533 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsregs.h" 1
	mtc0	$2, $12
	
 # 0 "" 2
 # 256 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/hazards.h" 1
	enable_fpu_hazard
 # 0 "" 2
 # 282 "arch/mips/kernel/cpu-probe.c" 1
	.set	push
	.set	reorder
	cfc1	$2,$0
	.set	pop
 # 0 "" 2
 # 283 "arch/mips/kernel/cpu-probe.c" 1
	mtc0	$3, $12
	
 # 0 "" 2
#NO_APP
	andi	$2,$2,0xff00
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L184
	li	$3,64			# 0x40
	.set	macro
	.set	reorder

	li	$3,32805			# 0x8025
	lui	$2,%hi(cpu_data+8)
	sw	$3,%lo(cpu_data+8)($2)
	li	$3,64			# 0x40
$L184:
	lui	$2,%hi(cpu_data+32)
	.set	noreorder
	.set	nomacro
	j	$L70
	sw	$3,%lo(cpu_data+32)($2)
	.set	macro
	.set	reorder

$L168:
#APP
 # 333 "arch/mips/kernel/cpu-probe.c" 1
	mfc0	$2, $16
	
 # 0 "" 2
#NO_APP
	ext	$2,$2,17,1
	beq	$2,$0,$L111
	andi	$3,$3,0xff
	sltu	$3,$3,64
	.set	noreorder
	.set	nomacro
	bne	$3,$0,$L112
	li	$3,11			# 0xb
	.set	macro
	.set	reorder

	li	$3,17			# 0x11
	lui	$2,%hi(cpu_data+24)
	sw	$3,%lo(cpu_data+24)($2)
	lui	$3,%hi($LC14)
	addiu	$3,$3,%lo($LC14)
	lui	$2,%hi(__cpu_name)
	.set	noreorder
	.set	nomacro
	j	$L113
	sw	$3,%lo(__cpu_name)($2)
	.set	macro
	.set	reorder

$L112:
	lui	$2,%hi(cpu_data+24)
	sw	$3,%lo(cpu_data+24)($2)
	lui	$3,%hi($LC15)
	addiu	$3,$3,%lo($LC15)
	lui	$2,%hi(__cpu_name)
	.set	noreorder
	.set	nomacro
	j	$L113
	sw	$3,%lo(__cpu_name)($2)
	.set	macro
	.set	reorder

$L111:
	andi	$3,$3,0xff
	sltu	$3,$3,64
	.set	noreorder
	.set	nomacro
	bne	$3,$0,$L114
	li	$3,12			# 0xc
	.set	macro
	.set	reorder

	li	$3,18			# 0x12
	lui	$2,%hi(cpu_data+24)
	sw	$3,%lo(cpu_data+24)($2)
	lui	$3,%hi($LC16)
	addiu	$3,$3,%lo($LC16)
	lui	$2,%hi(__cpu_name)
	.set	noreorder
	.set	nomacro
	j	$L113
	sw	$3,%lo(__cpu_name)($2)
	.set	macro
	.set	reorder

$L114:
	lui	$2,%hi(cpu_data+24)
	sw	$3,%lo(cpu_data+24)($2)
	lui	$3,%hi($LC17)
	addiu	$3,$3,%lo($LC17)
	lui	$2,%hi(__cpu_name)
	sw	$3,%lo(__cpu_name)($2)
$L113:
	lui	$2,%hi(cpu_data)
	addiu	$2,$2,%lo(cpu_data)
	li	$3,4			# 0x4
	sw	$3,28($2)
	li	$3,65536			# 0x10000
	addiu	$3,$3,1515
	sw	$3,8($2)
	li	$3,48			# 0x30
	.set	noreorder
	.set	nomacro
	j	$L70
	sw	$3,32($2)
	.set	macro
	.set	reorder

$L86:
	andi	$2,$3,0xf0
	li	$4,96			# 0x60
	beq	$2,$4,$L117
	sltu	$4,$2,97
	beq	$4,$0,$L120
	li	$3,80			# 0x50
	.set	noreorder
	.set	nomacro
	bne	$2,$3,$L185
	lui	$2,%hi(_printk)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L175
	li	$3,33			# 0x21
	.set	macro
	.set	reorder

$L120:
	li	$4,112			# 0x70
	.set	noreorder
	.set	nomacro
	beq	$2,$4,$L118
	li	$4,128			# 0x80
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	bne	$2,$4,$L115
	lui	$2,%hi(_printk)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L176
	andi	$3,$3,0xf
	.set	macro
	.set	reorder

$L175:
	lui	$2,%hi(cpu_data+24)
	sw	$3,%lo(cpu_data+24)($2)
	lui	$3,%hi($LC18)
	addiu	$3,$3,%lo($LC18)
	lui	$2,%hi(__cpu_name)
	.set	noreorder
	.set	nomacro
	j	$L121
	sw	$3,%lo(__cpu_name)($2)
	.set	macro
	.set	reorder

$L117:
	li	$3,34			# 0x22
	lui	$2,%hi(cpu_data+24)
	sw	$3,%lo(cpu_data+24)($2)
	lui	$3,%hi($LC19)
	addiu	$3,$3,%lo($LC19)
	lui	$2,%hi(__cpu_name)
	.set	noreorder
	.set	nomacro
	j	$L121
	sw	$3,%lo(__cpu_name)($2)
	.set	macro
	.set	reorder

$L118:
	andi	$3,$3,0xf
	sltu	$3,$3,3
	.set	noreorder
	.set	nomacro
	beq	$3,$0,$L122
	li	$3,39			# 0x27
	.set	macro
	.set	reorder

	li	$3,35			# 0x23
	lui	$2,%hi(cpu_data+24)
	sw	$3,%lo(cpu_data+24)($2)
	lui	$3,%hi($LC20)
	addiu	$3,$3,%lo($LC20)
	lui	$2,%hi(__cpu_name)
	.set	noreorder
	.set	nomacro
	j	$L121
	sw	$3,%lo(__cpu_name)($2)
	.set	macro
	.set	reorder

$L122:
	lui	$2,%hi(cpu_data+24)
	sw	$3,%lo(cpu_data+24)($2)
	lui	$3,%hi($LC21)
	addiu	$3,$3,%lo($LC21)
	lui	$2,%hi(__cpu_name)
	.set	noreorder
	.set	nomacro
	j	$L121
	sw	$3,%lo(__cpu_name)($2)
	.set	macro
	.set	reorder

$L176:
	sltu	$3,$3,4
	.set	noreorder
	.set	nomacro
	beq	$3,$0,$L123
	li	$3,37			# 0x25
	.set	macro
	.set	reorder

	li	$3,36			# 0x24
	lui	$2,%hi(cpu_data+24)
	sw	$3,%lo(cpu_data+24)($2)
	lui	$3,%hi($LC22)
	addiu	$3,$3,%lo($LC22)
	lui	$2,%hi(__cpu_name)
	.set	noreorder
	.set	nomacro
	j	$L121
	sw	$3,%lo(__cpu_name)($2)
	.set	macro
	.set	reorder

$L123:
	lui	$2,%hi(cpu_data+24)
	sw	$3,%lo(cpu_data+24)($2)
	lui	$3,%hi($LC23)
	addiu	$3,$3,%lo($LC23)
	lui	$2,%hi(__cpu_name)
	.set	noreorder
	.set	nomacro
	j	$L121
	sw	$3,%lo(__cpu_name)($2)
	.set	macro
	.set	reorder

$L115:
$L185:
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC24)
	.set	noreorder
	.set	nomacro
	jalr	$2
	addiu	$4,$4,%lo($LC24)
	.set	macro
	.set	reorder

	li	$3,32			# 0x20
	lui	$2,%hi(cpu_data+24)
	sw	$3,%lo(cpu_data+24)($2)
	lui	$3,%hi($LC25)
	addiu	$3,$3,%lo($LC25)
	lui	$2,%hi(__cpu_name)
	sw	$3,%lo(__cpu_name)($2)
$L121:
	lui	$2,%hi(cpu_data)
	addiu	$2,$2,%lo(cpu_data)
	li	$3,4			# 0x4
	sw	$3,28($2)
	li	$3,139			# 0x8b
	sw	$3,8($2)
	li	$3,32			# 0x20
	.set	noreorder
	.set	nomacro
	j	$L70
	sw	$3,32($2)
	.set	macro
	.set	reorder

$L169:
	li	$3,15			# 0xf
	sw	$3,24($2)
	lui	$4,%hi($LC26)
	addiu	$4,$4,%lo($LC26)
	lui	$3,%hi(__cpu_name)
	sw	$4,%lo(__cpu_name)($3)
	li	$3,4			# 0x4
	sw	$3,28($2)
	li	$3,65536			# 0x10000
	addiu	$3,$3,235
	sw	$3,8($2)
	li	$3,32			# 0x20
	.set	noreorder
	.set	nomacro
	j	$L70
	sw	$3,32($2)
	.set	macro
	.set	reorder

$L90:
	lui	$2,%hi(cpu_data)
	addiu	$2,$2,%lo(cpu_data)
	li	$3,20			# 0x14
	sw	$3,24($2)
	lui	$4,%hi($LC27)
	addiu	$4,$4,%lo($LC27)
	lui	$3,%hi(__cpu_name)
	sw	$4,%lo(__cpu_name)($3)
	li	$3,4			# 0x4
	sw	$3,28($2)
	li	$3,65536			# 0x10000
	addiu	$3,$3,235
	sw	$3,8($2)
	li	$3,48			# 0x30
	.set	noreorder
	.set	nomacro
	j	$L70
	sw	$3,32($2)
	.set	macro
	.set	reorder

$L92:
	lui	$2,%hi(cpu_data)
	addiu	$2,$2,%lo(cpu_data)
	li	$4,1			# 0x1
	sw	$4,28($2)
	li	$4,17			# 0x11
	sw	$4,8($2)
	andi	$4,$3,0xf0
	li	$2,64			# 0x40
	.set	noreorder
	.set	nomacro
	bne	$4,$2,$L124
	andi	$3,$3,0xff
	.set	macro
	.set	reorder

	lui	$2,%hi(cpu_data)
	addiu	$2,$2,%lo(cpu_data)
	li	$3,47			# 0x2f
	sw	$3,24($2)
	lui	$4,%hi($LC28)
	addiu	$4,$4,%lo($LC28)
	lui	$3,%hi(__cpu_name)
	sw	$4,%lo(__cpu_name)($3)
	li	$3,64			# 0x40
	.set	noreorder
	.set	nomacro
	j	$L70
	sw	$3,32($2)
	.set	macro
	.set	reorder

$L124:
	li	$2,16			# 0x10
	.set	noreorder
	.set	nomacro
	beq	$3,$2,$L125
	li	$2,48			# 0x30
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	bne	$3,$2,$L70
	lui	$2,%hi(cpu_data)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L177
	addiu	$2,$2,%lo(cpu_data)
	.set	macro
	.set	reorder

$L125:
	lui	$2,%hi(cpu_data)
	addiu	$2,$2,%lo(cpu_data)
	li	$3,45			# 0x2d
	sw	$3,24($2)
	lui	$4,%hi($LC29)
	addiu	$4,$4,%lo($LC29)
	lui	$3,%hi(__cpu_name)
	sw	$4,%lo(__cpu_name)($3)
	li	$3,32			# 0x20
	.set	noreorder
	.set	nomacro
	j	$L70
	sw	$3,32($2)
	.set	macro
	.set	reorder

$L177:
	li	$3,46			# 0x2e
	sw	$3,24($2)
	lui	$4,%hi($LC30)
	addiu	$4,$4,%lo($LC30)
	lui	$3,%hi(__cpu_name)
	sw	$4,%lo(__cpu_name)($3)
	li	$3,64			# 0x40
	.set	noreorder
	.set	nomacro
	j	$L70
	sw	$3,32($2)
	.set	macro
	.set	reorder

$L171:
	li	$3,23			# 0x17
	sw	$3,24($2)
	lui	$4,%hi($LC31)
	addiu	$4,$4,%lo($LC31)
	lui	$3,%hi(__cpu_name)
	sw	$4,%lo(__cpu_name)($3)
	li	$3,4			# 0x4
	sw	$3,28($2)
	li	$3,65536			# 0x10000
	addiu	$3,$3,235
	sw	$3,8($2)
	li	$3,48			# 0x30
	.set	noreorder
	.set	nomacro
	j	$L70
	sw	$3,32($2)
	.set	macro
	.set	reorder

$L96:
	lui	$2,%hi(cpu_data)
	addiu	$2,$2,%lo(cpu_data)
	sw	$4,24($2)
	lui	$5,%hi($LC32)
	addiu	$5,$5,%lo($LC32)
	lui	$4,%hi(__cpu_name)
	sw	$5,%lo(__cpu_name)($4)
	li	$4,4			# 0x4
	sw	$4,28($2)
	li	$4,65536			# 0x10000
	addiu	$4,$4,139
	andi	$3,$3,0x8
	.set	noreorder
	.set	nomacro
	bne	$3,$0,$L127
	sw	$4,8($2)
	.set	macro
	.set	reorder

	li	$3,65536			# 0x10000
	addiu	$3,$3,235
	lui	$2,%hi(cpu_data+8)
	sw	$3,%lo(cpu_data+8)($2)
$L127:
	li	$3,48			# 0x30
	lui	$2,%hi(cpu_data+32)
	.set	noreorder
	.set	nomacro
	j	$L70
	sw	$3,%lo(cpu_data+32)($2)
	.set	macro
	.set	reorder

$L93:
	lui	$2,%hi(cpu_data)
	addiu	$2,$2,%lo(cpu_data)
	li	$3,24			# 0x18
	sw	$3,24($2)
	lui	$4,%hi($LC33)
	addiu	$4,$4,%lo($LC33)
	lui	$3,%hi(__cpu_name)
	sw	$4,%lo(__cpu_name)($3)
	li	$3,8			# 0x8
	sw	$3,28($2)
	li	$3,65536			# 0x10000
	addiu	$3,$3,235
	sw	$3,8($2)
	li	$3,48			# 0x30
	.set	noreorder
	.set	nomacro
	j	$L70
	sw	$3,32($2)
	.set	macro
	.set	reorder

$L98:
	lui	$2,%hi(cpu_data)
	addiu	$2,$2,%lo(cpu_data)
	li	$3,28			# 0x1c
	sw	$3,24($2)
	lui	$4,%hi($LC34)
	addiu	$4,$4,%lo($LC34)
	lui	$3,%hi(__cpu_name)
	sw	$4,%lo(__cpu_name)($3)
	li	$3,8			# 0x8
	sw	$3,28($2)
	li	$3,65536			# 0x10000
	addiu	$3,$3,491
	sw	$3,8($2)
	li	$3,48			# 0x30
	.set	noreorder
	.set	nomacro
	j	$L70
	sw	$3,32($2)
	.set	macro
	.set	reorder

$L99:
	lui	$2,%hi(cpu_data)
	addiu	$2,$2,%lo(cpu_data)
	li	$3,26			# 0x1a
	sw	$3,24($2)
	lui	$4,%hi($LC35)
	addiu	$4,$4,%lo($LC35)
	lui	$3,%hi(__cpu_name)
	sw	$4,%lo(__cpu_name)($3)
	li	$3,8			# 0x8
	sw	$3,28($2)
	li	$3,65536			# 0x10000
	addiu	$3,$3,491
	sw	$3,8($2)
	li	$3,48			# 0x30
	.set	noreorder
	.set	nomacro
	j	$L70
	sw	$3,32($2)
	.set	macro
	.set	reorder

$L95:
	lui	$2,%hi(cpu_data)
	addiu	$2,$2,%lo(cpu_data)
	li	$3,27			# 0x1b
	sw	$3,24($2)
	lui	$4,%hi($LC36)
	addiu	$4,$4,%lo($LC36)
	lui	$3,%hi(__cpu_name)
	sw	$4,%lo(__cpu_name)($3)
	li	$3,8			# 0x8
	sw	$3,28($2)
	li	$3,65536			# 0x10000
	addiu	$3,$3,747
	sw	$3,8($2)
	li	$3,48			# 0x30
	.set	noreorder
	.set	nomacro
	j	$L70
	sw	$3,32($2)
	.set	macro
	.set	reorder

$L81:
	lui	$2,%hi(cpu_data)
	addiu	$2,$2,%lo(cpu_data)
	li	$3,9			# 0x9
	sw	$3,24($2)
	lui	$4,%hi($LC37)
	addiu	$4,$4,%lo($LC37)
	lui	$3,%hi(__cpu_name)
	sw	$4,%lo(__cpu_name)($3)
	li	$3,2			# 0x2
	sw	$3,28($2)
	li	$3,65536			# 0x10000
	addiu	$3,$3,33
	sw	$3,8($2)
	li	$3,32			# 0x20
	.set	noreorder
	.set	nomacro
	j	$L70
	sw	$3,32($2)
	.set	macro
	.set	reorder

$L83:
	lui	$2,%hi(cpu_data)
	addiu	$2,$2,%lo(cpu_data)
	li	$3,10			# 0xa
	sw	$3,24($2)
	lui	$4,%hi($LC38)
	addiu	$4,$4,%lo($LC38)
	lui	$3,%hi(__cpu_name)
	sw	$4,%lo(__cpu_name)($3)
	li	$3,2			# 0x2
	sw	$3,28($2)
	li	$3,65536			# 0x10000
	addiu	$3,$3,33
	sw	$3,8($2)
	li	$3,32			# 0x20
	.set	noreorder
	.set	nomacro
	j	$L70
	sw	$3,32($2)
	.set	macro
	.set	reorder

$L172:
	li	$3,40			# 0x28
	sw	$3,24($2)
	lui	$4,%hi($LC39)
	addiu	$4,$4,%lo($LC39)
	lui	$3,%hi(__cpu_name)
	sw	$4,%lo(__cpu_name)($3)
	li	$3,8			# 0x8
	sw	$3,28($2)
	li	$3,65536			# 0x10000
	addiu	$3,$3,235
	sw	$3,8($2)
#APP
 # 528 "arch/mips/kernel/cpu-probe.c" 1
	mfc0	$4, $7
	
 # 0 "" 2
#NO_APP
	li	$2,536870912			# 0x20000000
	and	$4,$4,$2
	li	$2,64			# 0x40
	li	$3,48			# 0x30
	movn	$3,$2,$4
	lui	$2,%hi(cpu_data+32)
	.set	noreorder
	.set	nomacro
	j	$L70
	sw	$3,%lo(cpu_data+32)($2)
	.set	macro
	.set	reorder

$L173:
	li	$3,42			# 0x2a
	sw	$3,24($2)
	lui	$4,%hi($LC40)
	addiu	$4,$4,%lo($LC40)
	lui	$3,%hi(__cpu_name)
	sw	$4,%lo(__cpu_name)($3)
	li	$3,8			# 0x8
	sw	$3,28($2)
	li	$3,65536			# 0x10000
	addiu	$3,$3,235
	sw	$3,8($2)
#APP
 # 543 "arch/mips/kernel/cpu-probe.c" 1
	mfc0	$4, $7
	
 # 0 "" 2
#NO_APP
	li	$2,536870912			# 0x20000000
	and	$4,$4,$2
	li	$2,64			# 0x40
	li	$3,48			# 0x30
	movn	$3,$2,$4
	lui	$2,%hi(cpu_data+32)
	.set	noreorder
	.set	nomacro
	j	$L70
	sw	$3,%lo(cpu_data+32)($2)
	.set	macro
	.set	reorder

$L89:
	lui	$2,%hi(cpu_data)
	addiu	$2,$2,%lo(cpu_data)
	li	$3,44			# 0x2c
	sw	$3,24($2)
	lui	$4,%hi($LC41)
	addiu	$4,$4,%lo($LC41)
	lui	$3,%hi(__cpu_name)
	sw	$4,%lo(__cpu_name)($3)
	li	$3,8			# 0x8
	sw	$3,28($2)
	li	$3,65536			# 0x10000
	addiu	$3,$3,99
	sw	$3,8($2)
	li	$3,384			# 0x180
	.set	noreorder
	.set	nomacro
	j	$L70
	sw	$3,32($2)
	.set	macro
	.set	reorder

$L84:
	lui	$2,%hi(cpu_data)
	addiu	$2,$2,%lo(cpu_data)
	li	$3,29			# 0x1d
	sw	$3,24($2)
	lui	$4,%hi($LC42)
	addiu	$4,$4,%lo($LC42)
	lui	$3,%hi(__cpu_name)
	sw	$4,%lo(__cpu_name)($3)
	li	$3,8			# 0x8
	sw	$3,28($2)
	li	$3,65536			# 0x10000
	addiu	$3,$3,491
	sw	$3,8($2)
	li	$3,64			# 0x40
	.set	noreorder
	.set	nomacro
	j	$L70
	sw	$3,32($2)
	.set	macro
	.set	reorder

$L87:
	lui	$2,%hi(cpu_data)
	addiu	$2,$2,%lo(cpu_data)
	li	$3,30			# 0x1e
	sw	$3,24($2)
	lui	$4,%hi($LC43)
	addiu	$4,$4,%lo($LC43)
	lui	$3,%hi(__cpu_name)
	sw	$4,%lo(__cpu_name)($3)
	li	$3,8			# 0x8
	sw	$3,28($2)
	li	$3,65536			# 0x10000
	addiu	$3,$3,491
	sw	$3,8($2)
	li	$3,64			# 0x40
	.set	noreorder
	.set	nomacro
	j	$L70
	sw	$3,32($2)
	.set	macro
	.set	reorder

$L170:
	li	$3,31			# 0x1f
	sw	$3,24($2)
	lui	$4,%hi($LC44)
	addiu	$4,$4,%lo($LC44)
	lui	$3,%hi(__cpu_name)
	sw	$4,%lo(__cpu_name)($3)
	li	$3,8			# 0x8
	sw	$3,28($2)
	li	$3,65536			# 0x10000
	addiu	$3,$3,491
	sw	$3,8($2)
	li	$3,64			# 0x40
	.set	noreorder
	.set	nomacro
	j	$L70
	sw	$3,32($2)
	.set	macro
	.set	reorder

$L174:
	li	$3,70			# 0x46
	sw	$3,24($2)
	lui	$4,%hi($LC45)
	addiu	$4,$4,%lo($LC45)
	lui	$3,%hi(__cpu_name)
	sw	$4,%lo(__cpu_name)($3)
	li	$3,4			# 0x4
	sw	$3,28($2)
	li	$3,65536			# 0x10000
	addiu	$3,$3,235
	sw	$3,8($2)
	li	$3,64			# 0x40
	.set	noreorder
	.set	nomacro
	j	$L70
	sw	$3,32($2)
	.set	macro
	.set	reorder

$L72:
	lui	$16,%hi(cpu_data)
	.set	noreorder
	.set	nomacro
	jal	decode_configs
	addiu	$4,$16,%lo(cpu_data)
	.set	macro
	.set	reorder

	addiu	$16,$16,%lo(cpu_data)
	lw	$2,16($16)
	andi	$2,$2,0xff00
	li	$3,36864			# 0x9000
	.set	noreorder
	.set	nomacro
	beq	$2,$3,$L137
	li	$3,36865			# 0x9001
	.set	macro
	.set	reorder

	sltu	$3,$2,$3
	.set	noreorder
	.set	nomacro
	beq	$3,$0,$L142
	li	$3,38144			# 0x9500
	.set	macro
	.set	reorder

	li	$3,33280			# 0x8200
	.set	noreorder
	.set	nomacro
	beq	$2,$3,$L133
	li	$3,33281			# 0x8201
	.set	macro
	.set	reorder

	sltu	$3,$2,$3
	.set	noreorder
	.set	nomacro
	beq	$3,$0,$L143
	li	$3,34304			# 0x8600
	.set	macro
	.set	reorder

	li	$3,32768			# 0x8000
	.set	noreorder
	.set	nomacro
	beq	$2,$3,$L131
	li	$3,33024			# 0x8100
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	bne	$2,$3,$L130
	li	$3,65			# 0x41
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L178
	lui	$2,%hi(cpu_data+24)
	.set	macro
	.set	reorder

$L143:
	.set	noreorder
	.set	nomacro
	beq	$2,$3,$L135
	li	$3,34816			# 0x8800
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	beq	$2,$3,$L136
	li	$3,33792			# 0x8400
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	bne	$2,$3,$L130
	li	$3,49			# 0x31
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L179
	lui	$2,%hi(cpu_data+24)
	.set	macro
	.set	reorder

$L142:
	.set	noreorder
	.set	nomacro
	beq	$2,$3,$L139
	li	$3,38145			# 0x9501
	.set	macro
	.set	reorder

	sltu	$3,$2,$3
	.set	noreorder
	.set	nomacro
	beq	$3,$0,$L144
	li	$3,38656			# 0x9700
	.set	macro
	.set	reorder

	li	$3,37376			# 0x9200
	.set	noreorder
	.set	nomacro
	beq	$2,$3,$L135
	li	$3,37632			# 0x9300
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	bne	$2,$3,$L130
	li	$3,51			# 0x33
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L197
	lui	$2,%hi(cpu_data+24)
	.set	macro
	.set	reorder

$L144:
	.set	noreorder
	.set	nomacro
	beq	$2,$3,$L140
	li	$3,39168			# 0x9900
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	beq	$2,$3,$L141
	li	$3,38400			# 0x9600
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	bne	$2,$3,$L130
	li	$3,51			# 0x33
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L138
	lui	$2,%hi(cpu_data+24)
	.set	macro
	.set	reorder

$L131:
	li	$3,48			# 0x30
	lui	$2,%hi(cpu_data+24)
	sw	$3,%lo(cpu_data+24)($2)
	lui	$3,%hi($LC46)
	addiu	$3,$3,%lo($LC46)
	lui	$2,%hi(__cpu_name)
	.set	noreorder
	.set	nomacro
	j	$L130
	sw	$3,%lo(__cpu_name)($2)
	.set	macro
	.set	reorder

$L179:
	sw	$3,%lo(cpu_data+24)($2)
	lui	$3,%hi($LC47)
	addiu	$3,$3,%lo($LC47)
	lui	$2,%hi(__cpu_name)
	.set	noreorder
	.set	nomacro
	j	$L130
	sw	$3,%lo(__cpu_name)($2)
	.set	macro
	.set	reorder

$L137:
	li	$3,49			# 0x31
	lui	$2,%hi(cpu_data+24)
	sw	$3,%lo(cpu_data+24)($2)
	lui	$3,%hi($LC47)
	addiu	$3,$3,%lo($LC47)
	lui	$2,%hi(__cpu_name)
	.set	noreorder
	.set	nomacro
	j	$L130
	sw	$3,%lo(__cpu_name)($2)
	.set	macro
	.set	reorder

$L135:
	li	$3,50			# 0x32
	lui	$2,%hi(cpu_data+24)
	sw	$3,%lo(cpu_data+24)($2)
	lui	$3,%hi($LC48)
	addiu	$3,$3,%lo($LC48)
	lui	$2,%hi(__cpu_name)
	.set	noreorder
	.set	nomacro
	j	$L130
	sw	$3,%lo(__cpu_name)($2)
	.set	macro
	.set	reorder

$L178:
	sw	$3,%lo(cpu_data+24)($2)
	lui	$3,%hi($LC49)
	addiu	$3,$3,%lo($LC49)
	lui	$2,%hi(__cpu_name)
	.set	noreorder
	.set	nomacro
	j	$L130
	sw	$3,%lo(__cpu_name)($2)
	.set	macro
	.set	reorder

$L133:
	li	$3,66			# 0x42
	lui	$2,%hi(cpu_data+24)
	sw	$3,%lo(cpu_data+24)($2)
	lui	$3,%hi($LC50)
	addiu	$3,$3,%lo($LC50)
	lui	$2,%hi(__cpu_name)
	.set	noreorder
	.set	nomacro
	j	$L130
	sw	$3,%lo(__cpu_name)($2)
	.set	macro
	.set	reorder

$L138:
$L197:
	sw	$3,%lo(cpu_data+24)($2)
	lui	$3,%hi($LC51)
	addiu	$3,$3,%lo($LC51)
	lui	$2,%hi(__cpu_name)
	.set	noreorder
	.set	nomacro
	j	$L130
	sw	$3,%lo(__cpu_name)($2)
	.set	macro
	.set	reorder

$L136:
	li	$3,67			# 0x43
	lui	$2,%hi(cpu_data+24)
	sw	$3,%lo(cpu_data+24)($2)
	lui	$3,%hi($LC52)
	addiu	$3,$3,%lo($LC52)
	lui	$2,%hi(__cpu_name)
	.set	noreorder
	.set	nomacro
	j	$L130
	sw	$3,%lo(__cpu_name)($2)
	.set	macro
	.set	reorder

$L139:
	li	$3,52			# 0x34
	lui	$2,%hi(cpu_data+24)
	sw	$3,%lo(cpu_data+24)($2)
	lui	$3,%hi($LC53)
	addiu	$3,$3,%lo($LC53)
	lui	$2,%hi(__cpu_name)
	.set	noreorder
	.set	nomacro
	j	$L130
	sw	$3,%lo(__cpu_name)($2)
	.set	macro
	.set	reorder

$L140:
	li	$3,54			# 0x36
	lui	$2,%hi(cpu_data+24)
	sw	$3,%lo(cpu_data+24)($2)
	lui	$3,%hi($LC54)
	addiu	$3,$3,%lo($LC54)
	lui	$2,%hi(__cpu_name)
	.set	noreorder
	.set	nomacro
	j	$L130
	sw	$3,%lo(__cpu_name)($2)
	.set	macro
	.set	reorder

$L141:
	li	$3,53			# 0x35
	lui	$2,%hi(cpu_data+24)
	sw	$3,%lo(cpu_data+24)($2)
	lui	$3,%hi($LC55)
	addiu	$3,$3,%lo($LC55)
	lui	$2,%hi(__cpu_name)
	sw	$3,%lo(__cpu_name)($2)
$L130:
	jal	spram_config
	.set	noreorder
	.set	nomacro
	j	$L181
	lui	$2,%hi(__cpu_name)
	.set	macro
	.set	reorder

$L74:
	lui	$16,%hi(cpu_data)
	.set	noreorder
	.set	nomacro
	jal	decode_configs
	addiu	$4,$16,%lo(cpu_data)
	.set	macro
	.set	reorder

	addiu	$16,$16,%lo(cpu_data)
	lw	$2,16($16)
	andi	$3,$2,0xff00
	li	$4,256			# 0x100
	.set	noreorder
	.set	nomacro
	beq	$3,$4,$L145
	li	$4,512			# 0x200
	.set	macro
	.set	reorder

	bne	$3,$4,$L70
$L145:
	srl	$3,$2,24
	sltu	$4,$3,6
	.set	noreorder
	.set	nomacro
	beq	$4,$0,$L146
	lui	$4,%hi($LC63)
	.set	macro
	.set	reorder

	sll	$3,$3,2
	lui	$4,%hi($L153)
	addiu	$4,$4,%lo($L153)
	addu	$3,$4,$3
	lw	$3,0($3)
	j	$3
	.rdata
	.align	2
	.align	2
$L153:
	.word	$L147
	.word	$L148
	.word	$L149
	.word	$L150
	.word	$L151
	.word	$L152
	.section	.cpuinit.text
$L147:
	li	$3,55			# 0x37
	lui	$2,%hi(cpu_data+24)
	sw	$3,%lo(cpu_data+24)($2)
	lui	$3,%hi($LC56)
	addiu	$3,$3,%lo($LC56)
	lui	$2,%hi(__cpu_name)
	.set	noreorder
	.set	nomacro
	j	$L187
	sw	$3,%lo(__cpu_name)($2)
	.set	macro
	.set	reorder

$L148:
	li	$3,60			# 0x3c
	lui	$2,%hi(cpu_data+24)
	sw	$3,%lo(cpu_data+24)($2)
	lui	$3,%hi($LC57)
	addiu	$3,$3,%lo($LC57)
	lui	$2,%hi(__cpu_name)
	.set	noreorder
	.set	nomacro
	j	$L188
	sw	$3,%lo(__cpu_name)($2)
	.set	macro
	.set	reorder

$L149:
	li	$3,56			# 0x38
	lui	$2,%hi(cpu_data+24)
	sw	$3,%lo(cpu_data+24)($2)
	lui	$3,%hi($LC58)
	addiu	$3,$3,%lo($LC58)
	lui	$2,%hi(__cpu_name)
	.set	noreorder
	.set	nomacro
	j	$L189
	sw	$3,%lo(__cpu_name)($2)
	.set	macro
	.set	reorder

$L150:
	li	$3,61			# 0x3d
	lui	$2,%hi(cpu_data+24)
	sw	$3,%lo(cpu_data+24)($2)
	lui	$3,%hi($LC59)
	addiu	$3,$3,%lo($LC59)
	lui	$2,%hi(__cpu_name)
	.set	noreorder
	.set	nomacro
	j	$L190
	sw	$3,%lo(__cpu_name)($2)
	.set	macro
	.set	reorder

$L151:
	li	$4,57			# 0x39
	lui	$3,%hi(cpu_data+24)
	sw	$4,%lo(cpu_data+24)($3)
	lui	$4,%hi($LC60)
	addiu	$4,$4,%lo($LC60)
	lui	$3,%hi(__cpu_name)
	sw	$4,%lo(__cpu_name)($3)
	andi	$2,$2,0xff
	li	$3,2			# 0x2
	.set	noreorder
	.set	nomacro
	bne	$2,$3,$L181
	lui	$2,%hi(__cpu_name)
	.set	macro
	.set	reorder

	li	$3,59			# 0x3b
	lui	$2,%hi(cpu_data+24)
	sw	$3,%lo(cpu_data+24)($2)
	lui	$3,%hi($LC61)
	addiu	$3,$3,%lo($LC61)
	lui	$2,%hi(__cpu_name)
	.set	noreorder
	.set	nomacro
	j	$L191
	sw	$3,%lo(__cpu_name)($2)
	.set	macro
	.set	reorder

$L152:
	li	$3,58			# 0x3a
	lui	$2,%hi(cpu_data+24)
	sw	$3,%lo(cpu_data+24)($2)
	lui	$3,%hi($LC62)
	addiu	$3,$3,%lo($LC62)
	lui	$2,%hi(__cpu_name)
	.set	noreorder
	.set	nomacro
	j	$L192
	sw	$3,%lo(__cpu_name)($2)
	.set	macro
	.set	reorder

$L146:
	.set	noreorder
	.set	nomacro
	jal	panic
	addiu	$4,$4,%lo($LC63)
	.set	macro
	.set	reorder

$L166:
	.set	noreorder
	.set	nomacro
	jal	decode_configs
	addiu	$4,$16,%lo(cpu_data)
	.set	macro
	.set	reorder

	addiu	$16,$16,%lo(cpu_data)
	lw	$2,16($16)
	andi	$3,$2,0xff00
	li	$4,256			# 0x100
	.set	noreorder
	.set	nomacro
	beq	$3,$4,$L154
	andi	$2,$2,0xff
	.set	macro
	.set	reorder

	li	$2,4352			# 0x1100
	.set	noreorder
	.set	nomacro
	bne	$3,$2,$L181
	lui	$2,%hi(__cpu_name)
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L180
	li	$3,69			# 0x45
	.set	macro
	.set	reorder

$L154:
	li	$4,68			# 0x44
	lui	$3,%hi(cpu_data+24)
	sw	$4,%lo(cpu_data+24)($3)
	lui	$4,%hi($LC64)
	addiu	$4,$4,%lo($LC64)
	lui	$3,%hi(__cpu_name)
	sltu	$2,$2,2
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L70
	sw	$4,%lo(__cpu_name)($3)
	.set	macro
	.set	reorder

	lui	$2,%hi(cpu_data)
	addiu	$2,$2,%lo(cpu_data)
	lw	$4,8($2)
	li	$3,-97			# 0xffffffffffffff9f
	and	$3,$4,$3
	.set	noreorder
	.set	nomacro
	j	$L70
	sw	$3,8($2)
	.set	macro
	.set	reorder

$L180:
	lui	$2,%hi(cpu_data+24)
	sw	$3,%lo(cpu_data+24)($2)
	lui	$3,%hi($LC65)
	addiu	$3,$3,%lo($LC65)
	lui	$2,%hi(__cpu_name)
	.set	noreorder
	.set	nomacro
	j	$L193
	sw	$3,%lo(__cpu_name)($2)
	.set	macro
	.set	reorder

$L73:
	lui	$16,%hi(cpu_data)
	.set	noreorder
	.set	nomacro
	jal	decode_configs
	addiu	$4,$16,%lo(cpu_data)
	.set	macro
	.set	reorder

	addiu	$16,$16,%lo(cpu_data)
	lw	$2,16($16)
	andi	$2,$2,0xff00
	li	$3,16384			# 0x4000
	.set	noreorder
	.set	nomacro
	beq	$2,$3,$L156
	li	$3,36864			# 0x9000
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	bne	$2,$3,$L181
	lui	$2,%hi(__cpu_name)
	.set	macro
	.set	reorder

	li	$3,63			# 0x3f
	lui	$2,%hi(cpu_data+24)
	sw	$3,%lo(cpu_data+24)($2)
	lui	$3,%hi($LC66)
	addiu	$3,$3,%lo($LC66)
	lui	$2,%hi(__cpu_name)
	.set	noreorder
	.set	nomacro
	j	$L194
	sw	$3,%lo(__cpu_name)($2)
	.set	macro
	.set	reorder

$L156:
	li	$3,64			# 0x40
	lui	$2,%hi(cpu_data+24)
	sw	$3,%lo(cpu_data+24)($2)
	lui	$3,%hi($LC67)
	addiu	$3,$3,%lo($LC67)
	lui	$2,%hi(__cpu_name)
	.set	noreorder
	.set	nomacro
	j	$L195
	sw	$3,%lo(__cpu_name)($2)
	.set	macro
	.set	reorder

$L76:
	lui	$16,%hi(cpu_data)
	.set	noreorder
	.set	nomacro
	jal	decode_configs
	addiu	$4,$16,%lo(cpu_data)
	.set	macro
	.set	reorder

	addiu	$16,$16,%lo(cpu_data)
	lw	$3,16($16)
	andi	$3,$3,0xff00
	li	$2,1024			# 0x400
	.set	noreorder
	.set	nomacro
	bne	$3,$2,$L181
	lui	$2,%hi(__cpu_name)
	.set	macro
	.set	reorder

	li	$3,41			# 0x29
	sw	$3,24($16)
	lui	$4,%hi($LC68)
	addiu	$4,$4,%lo($LC68)
	lui	$3,%hi(__cpu_name)
	sw	$4,%lo(__cpu_name)($3)
	li	$3,8			# 0x8
	sb	$3,66($16)
	li	$3,64			# 0x40
	.set	noreorder
	.set	nomacro
	j	$L196
	sw	$3,32($16)
	.set	macro
	.set	reorder

$L77:
	lui	$16,%hi(cpu_data)
	.set	noreorder
	.set	nomacro
	jal	decode_configs
	addiu	$4,$16,%lo(cpu_data)
	.set	macro
	.set	reorder

	addiu	$16,$16,%lo(cpu_data)
	lw	$3,16($16)
	andi	$3,$3,0xff00
	li	$2,4608			# 0x1200
	.set	noreorder
	.set	nomacro
	bne	$3,$2,$L181
	lui	$2,%hi(__cpu_name)
	.set	macro
	.set	reorder

	li	$3,62			# 0x3e
	sw	$3,24($16)
	lui	$4,%hi($LC69)
	addiu	$4,$4,%lo($LC69)
	lui	$3,%hi(__cpu_name)
	sw	$4,%lo(__cpu_name)($3)
	li	$3,32			# 0x20
	sw	$3,28($16)
$L70:
	lui	$2,%hi(__cpu_name)
$L181:
$L187:
$L188:
$L189:
$L190:
$L191:
$L192:
$L193:
$L194:
$L195:
$L196:
	lw	$2,%lo(__cpu_name)($2)
	sltu	$2,$2,1
#APP
 # 30 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bug.h" 1
	tne $0, $2, 512
 # 0 "" 2
#NO_APP
	lui	$2,%hi(cpu_data+24)
	lw	$2,%lo(cpu_data+24)($2)
	sltu	$2,$2,1
#APP
 # 30 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bug.h" 1
	tne $0, $2, 512
 # 0 "" 2
#NO_APP
	lui	$2,%hi(cpu_data+8)
	lw	$2,%lo(cpu_data+8)($2)
	andi	$2,$2,0x20
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L186
	lui	$2,%hi(cpu_data+28)
	.set	macro
	.set	reorder

#APP
 # 280 "arch/mips/kernel/cpu-probe.c" 1
	mfc0	$2, $12
	
 # 0 "" 2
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
 # 282 "arch/mips/kernel/cpu-probe.c" 1
	.set	push
	.set	reorder
	cfc1	$3,$0
	.set	pop
 # 0 "" 2
 # 283 "arch/mips/kernel/cpu-probe.c" 1
	mtc0	$2, $12
	
 # 0 "" 2
#NO_APP
	lui	$2,%hi(cpu_data)
	addiu	$2,$2,%lo(cpu_data)
	sw	$3,20($2)
	lw	$2,28($2)
	li	$4,32			# 0x20
	.set	noreorder
	.set	nomacro
	beq	$2,$4,$L161
	li	$4,64			# 0x40
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	beq	$2,$4,$L161
	li	$4,128			# 0x80
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	beq	$2,$4,$L161
	li	$4,256			# 0x100
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	bne	$2,$4,$L186
	lui	$2,%hi(cpu_data+28)
	.set	macro
	.set	reorder

$L161:
	ext	$3,$3,19,1
	.set	noreorder
	.set	nomacro
	beq	$3,$0,$L186
	lui	$2,%hi(cpu_data+28)
	.set	macro
	.set	reorder

	lui	$2,%hi(cpu_data)
	addiu	$2,$2,%lo(cpu_data)
	lw	$3,12($2)
	ori	$3,$3,0x4
	sw	$3,12($2)
	lui	$2,%hi(cpu_data+28)
$L186:
	lw	$2,%lo(cpu_data+28)($2)
	andi	$2,$2,0x140
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L162
	li	$3,1			# 0x1
	.set	macro
	.set	reorder

#APP
 # 957 "arch/mips/kernel/cpu-probe.c" 1
	.set	mips32
	mfc0	$3, $12, 2
	.set	mips0
	
 # 0 "" 2
#NO_APP
	ext	$3,$3,26,4
	addiu	$3,$3,1
	lui	$2,%hi(cpu_data+84)
	.set	noreorder
	.set	nomacro
	j	$L69
	sw	$3,%lo(cpu_data+84)($2)
	.set	macro
	.set	reorder

$L162:
	lui	$2,%hi(cpu_data+84)
	sw	$3,%lo(cpu_data+84)($2)
$L69:
	lw	$31,20($sp)
	lw	$16,16($sp)
	.set	noreorder
	.set	nomacro
	j	$31
	addiu	$sp,$sp,24
	.set	macro
	.set	reorder

	.end	cpu_probe
	.size	cpu_probe, .-cpu_probe
$LCOLDE70:
	.text
$LHOTE70:
	.section	.cpuinit.text
	.section	.rodata.str1.4
	.align	2
$LC71:
	.ascii	"<6>CPU revision is: %08x (%s)\012\000"
	.align	2
$LC72:
	.ascii	"<6>FPU revision is: %08x\012\000"
	.section	.cpuinit.text
	.align	2
$LCOLDB73:
	.text
	.align	2
$LHOTB73:
	.section	.cpuinit.text
	.align	2
	.globl	cpu_report
	.set	nomips16
	.ent	cpu_report
	.type	cpu_report, @function
cpu_report:
	.frame	$sp,24,$31		# vars= 0, regs= 2/0, args= 16, gp= 0
	.mask	0x80010000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	addiu	$sp,$sp,-24
	sw	$31,20($sp)
	sw	$16,16($sp)
	lui	$16,%hi(cpu_data)
	addiu	$16,$16,%lo(cpu_data)
	lui	$2,%hi(_printk)
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC71)
	addiu	$4,$4,%lo($LC71)
	lw	$5,16($16)
	lui	$3,%hi(__cpu_name)
	jalr	$2
	lw	$6,%lo(__cpu_name)($3)

	lw	$2,8($16)
	andi	$2,$2,0x20
	beq	$2,$0,$L200
	lw	$31,20($sp)

	lui	$2,%hi(_printk)
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC72)
	addiu	$4,$4,%lo($LC72)
	lui	$3,%hi(cpu_data+20)
	jalr	$2
	lw	$5,%lo(cpu_data+20)($3)

	lw	$31,20($sp)
$L200:
	lw	$16,16($sp)
	j	$31
	addiu	$sp,$sp,24

	.set	macro
	.set	reorder
	.end	cpu_report
	.size	cpu_report, .-cpu_report
$LCOLDE73:
	.text
$LHOTE73:
	.section	.cpuinit.text
	.globl	__cpu_name
	.section	.bss,"aw",@nobits
	.align	2
	.type	__cpu_name, @object
	.size	__cpu_name, 4
__cpu_name:
	.space	4
	.section	.init.setup,"aw",@progbits
	.align	2
	.type	__setup_wait_disable, @object
	.size	__setup_wait_disable, 12
__setup_wait_disable:
	.word	__setup_str_wait_disable
	.word	wait_disable
	.word	0
	.globl	allow_au1k_wait
	.section	.bss
	.align	2
	.type	allow_au1k_wait, @object
	.size	allow_au1k_wait, 4
allow_au1k_wait:
	.space	4
	.globl	cpu_wait
	.align	2
	.type	cpu_wait, @object
	.size	cpu_wait, 4
cpu_wait:
	.space	4
	.section	.init.data,"aw",@progbits
	.align	2
	.type	nowait, @object
	.size	nowait, 4
nowait:
	.space	4
	.rdata
	.align	2
	.type	__func__.9471, @object
	.size	__func__.9471, 11
__func__.9471:
	.ascii	"check_wait\000"
	.section	.cpuinit.data,"aw",@progbits
	.align	2
	.type	unknown_isa, @object
	.size	unknown_isa, 41
unknown_isa:
	.ascii	"<3>Unsupported ISA type, c0.config0: %d.\000"
	.section	.init.data
	.type	__setup_str_wait_disable, @object
	.size	__setup_str_wait_disable, 7
__setup_str_wait_disable:
	.ascii	"nowait\000"
	.ident	"GCC: (Buildroot 2011.08) 4.6.1"
