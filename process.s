	.file	1 "process.c"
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
	.section	.text.unlikely.get_frame_info,"ax",@progbits
	.align	2
$LCOLDB0:
	.section	.text.get_frame_info,"ax",@progbits
$LHOTB0:
	.align	2
	.align	5
	.set	nomips16
	.ent	get_frame_info
	.type	get_frame_info, @function
get_frame_info:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	lw	$3,0($4)
	lw	$10,4($4)
	li	$2,-1			# 0xffffffffffffffff
	sw	$2,12($4)
	beq	$3,$0,$L20
	sw	$0,8($4)

	srl	$2,$10,2
	beq	$2,$0,$L17
	nop

$L3:
	sltu	$10,$2,129
	li	$5,128			# 0x80
	movn	$5,$2,$10
	beq	$5,$0,$L6
	move	$10,$5

$L5:
	move	$5,$0
	li	$8,-67108864			# 0xfffffffffc000000
	li	$9,201326592			# 0xc000000
	li	$13,-1			# 0xffffffffffffffff
	li	$15,-1409286144			# 0xffffffffac000000
	li	$11,67043328			# 0x3ff0000
	li	$25,62849024			# 0x3bf0000
	li	$12,62717952			# 0x3bd0000
	li	$14,603979776			# 0x24000000
	j	$L4
	li	$24,1677721600			# 0x64000000

	.align	5
$L19:
	and	$6,$6,$11
	beq	$6,$12,$L18
	nop

$L10:
	addiu	$5,$5,1
	sltu	$2,$5,$10
	beq	$2,$0,$L7
	addiu	$3,$3,4

$L4:
	lw	$6,0($3)
	and	$2,$6,$8
	beq	$2,$9,$L7
	nop

	bne	$2,$0,$L8
	andi	$7,$6,0x3f

	addiu	$7,$7,-8
	sltu	$7,$7,2
	bne	$7,$0,$L7
	nop

$L8:
	lw	$7,8($4)
	beq	$7,$0,$L19
	nop

$L9:
	lw	$7,12($4)
	bne	$7,$13,$L10
	nop

	beq	$2,$15,$L12
	nop

	bne	$2,$8,$L10
	nop

$L12:
	and	$6,$6,$11
	bne	$6,$25,$L10
	nop

	lh	$2,2($3)
	srl	$2,$2,2
	sw	$2,12($4)
	.align	5
$L7:
	lw	$2,8($4)
	beq	$2,$0,$L6
	nop

	lw	$2,12($4)
	j	$31
	srl	$2,$2,31

	.align	5
$L6:
	lw	$2,12($4)
	slt	$2,$2,0
	li	$3,-1			# 0xffffffffffffffff
	li	$4,1			# 0x1
	movn	$3,$4,$2
	move	$2,$3
$L2 = .
$L20:
	j	$31
	nop

	.align	5
$L17:
	j	$L5
	li	$10,128			# 0x80

	.align	5
$L18:
	beq	$2,$14,$L11
	nop

	bne	$2,$24,$L10
	nop

$L11:
	lh	$2,2($3)
	subu	$2,$0,$2
	j	$L10
	sw	$2,8($4)

	.set	macro
	.set	reorder
	.end	get_frame_info
	.size	get_frame_info, .-get_frame_info
	.section	.text.unlikely.get_frame_info
$LCOLDE0:
	.section	.text.get_frame_info
$LHOTE0:
	.section	.rodata.str1.4,"aMS",@progbits,1
	.align	2
$LC1:
	.ascii	"Can't analyze schedule() prologue at %p\012\000"
	.section	.init.text,"ax",@progbits
	.align	2
$LCOLDB2:
	.text
	.align	2
$LHOTB2:
	.section	.init.text
	.align	2
	.set	nomips16
	.ent	frame_info_init
	.type	frame_info_init, @function
frame_info_init:
	.frame	$sp,40,$31		# vars= 8, regs= 3/0, args= 16, gp= 0
	.mask	0x80030000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	addiu	$sp,$sp,-40
	sw	$31,36($sp)
	sw	$17,32($sp)
	sw	$16,28($sp)
	sw	$0,16($sp)
	lui	$17,%hi(schedule)
	addiu	$4,$17,%lo(schedule)
	addiu	$5,$sp,16
	jal	kallsyms_lookup_size_offset
	addiu	$6,$sp,20

	lui	$16,%hi(schedule_mfi)
	addiu	$17,$17,%lo(schedule)
	sw	$17,%lo(schedule_mfi)($16)
	addiu	$16,$16,%lo(schedule_mfi)
	lw	$2,16($sp)
	sw	$2,4($16)
	jal	get_frame_info
	move	$4,$16

	lw	$2,12($16)
	bgez	$2,$L23
	move	$2,$0

	lui	$2,%hi(_printk)
	lw	$2,%lo(_printk)($2)
	lui	$4,%hi($LC1)
	addiu	$4,$4,%lo($LC1)
	jalr	$2
	move	$5,$17

	move	$2,$0
$L23:
	lw	$31,36($sp)
	lw	$17,32($sp)
	lw	$16,28($sp)
	j	$31
	addiu	$sp,$sp,40

	.set	macro
	.set	reorder
	.end	frame_info_init
	.size	frame_info_init, .-frame_info_init
$LCOLDE2:
	.text
$LHOTE2:
	.section	.init.text
	.section	.text.unlikely.kernel_thread_helper,"ax",@progbits
	.align	2
$LCOLDB3:
	.section	.text.kernel_thread_helper,"ax",@progbits
$LHOTB3:
	.align	2
	.align	5
	.set	nomips16
	.ent	kernel_thread_helper
	.type	kernel_thread_helper, @function
kernel_thread_helper:
	.frame	$sp,24,$31		# vars= 0, regs= 1/0, args= 16, gp= 0
	.mask	0x80000000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	addiu	$sp,$sp,-24
	sw	$31,20($sp)
	jalr	$5
	nop

	jal	do_exit
	move	$4,$2

	.set	macro
	.set	reorder
	.end	kernel_thread_helper
	.size	kernel_thread_helper, .-kernel_thread_helper
	.section	.text.unlikely.kernel_thread_helper
$LCOLDE3:
	.section	.text.kernel_thread_helper
$LHOTE3:
	.section	.rodata.str1.4
	.align	2
$LC4:
	.ascii	"system-load 100 %% curr: %s runnable: %ld\012\000"
	.align	2
$LC5:
	.ascii	"system-load %d curr: %s runnable: %ld\012\000"
	.section	.text.unlikely.cpu_wait_end,"ax",@progbits
	.align	2
$LCOLDB6:
	.section	.text.cpu_wait_end,"ax",@progbits
$LHOTB6:
	.align	2
	.align	5
	.globl	cpu_wait_end
	.set	nomips16
	.ent	cpu_wait_end
	.type	cpu_wait_end, @function
cpu_wait_end:
	.frame	$sp,32,$31		# vars= 0, regs= 4/0, args= 16, gp= 0
	.mask	0x80070000,-4
	.fmask	0x00000000,0
	addiu	$sp,$sp,-32
	sw	$31,28($sp)
	sw	$18,24($sp)
	sw	$17,20($sp)
	sw	$16,16($sp)
#APP
 # 266 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bitops.h" 1
			

 # 0 "" 2
#NO_APP
	lui	$2,%hi(cpu_idlecount)
	addiu	$2,$2,%lo(cpu_idlecount)
	li	$3,1			# 0x1
#APP
 # 287 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bitops.h" 1
		.set	push					
	.set	noreorder				
	.set	mips3					
1:	ll	$5, 4($2)		# test_and_set_bit	
	or	$4, $5, $3				
	sc	$4, 4($2)					
	beqz	$4, 2f					
	 and	$4, $5, $3				
	.subsection 2					
2:	b	1b					
	 nop						
	.previous					
	.set	pop					

 # 0 "" 2
 # 317 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bitops.h" 1
			

 # 0 "" 2
#NO_APP
	beq	$4,$0,$L32
$L26:
#APP
 # 38 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/timex.h" 1
	mfc0	$3, $9
	
 # 0 "" 2
#NO_APP
	lui	$2,%hi(cpu_idlecount)
	lw	$2,%lo(cpu_idlecount)($2)
	subu	$3,$3,$2
	li	$2,249954304			# 0xee60000
	ori	$2,$2,0xb281
	sltu	$3,$3,$2
	.set	noreorder
	.set	nomacro
	beq	$3,$0,$L33
	li	$2,1			# 0x1
	.set	macro
	.set	reorder

$L27:
	lw	$31,28($sp)
	lw	$18,24($sp)
	lw	$17,20($sp)
	lw	$16,16($sp)
	.set	noreorder
	.set	nomacro
	j	$31
	addiu	$sp,$sp,32
	.set	macro
	.set	reorder

	.align	5
$L33:
#APP
 # 38 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/timex.h" 1
	mfc0	$2, $9
	
 # 0 "" 2
#NO_APP
	lui	$16,%hi(cpu_idlecount)
	sw	$2,%lo(cpu_idlecount)($16)
	li	$4,14			# 0xe
	.set	noreorder
	.set	nomacro
	jal	PowerManagmentRessourceInfo
	li	$5,100			# 0x64
	.set	macro
	.set	reorder

	addiu	$16,$16,%lo(cpu_idlecount)
	lw	$17,24($16)
	addiu	$17,$17,1
	sw	$17,24($16)
	lui	$2,%hi(jiffies)
	lw	$3,%lo(jiffies)($2)
	lw	$2,28($16)
	subu	$3,$3,$2
	slt	$3,$3,2500
	.set	noreorder
	.set	nomacro
	bne	$3,$0,$L27
	li	$2,1			# 0x1
	.set	macro
	.set	reorder

	lui	$2,%hi(jiffies)
	lw	$3,%lo(jiffies)($2)
	lui	$2,%hi(cpu_idlecount+28)
	sw	$3,%lo(cpu_idlecount+28)($2)
	sltu	$2,$17,10
	bne	$2,$0,$L28
	lui	$2,%hi(_printk)
	lw	$17,%lo(_printk)($2)
	lw	$16,0($28)
	.set	noreorder
	.set	nomacro
	jal	nr_running
	addiu	$16,$16,492
	.set	macro
	.set	reorder

	lui	$4,%hi($LC4)
	addiu	$4,$4,%lo($LC4)
	move	$5,$16
	.set	noreorder
	.set	nomacro
	jalr	$17
	move	$6,$2
	.set	macro
	.set	reorder

	lui	$2,%hi(cpu_idlecount+24)
$L34:
	sw	$0,%lo(cpu_idlecount+24)($2)
	.set	noreorder
	.set	nomacro
	j	$L27
	li	$2,1			# 0x1
	.set	macro
	.set	reorder

	.align	5
$L32:
#APP
 # 38 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/timex.h" 1
	mfc0	$4, $9
	
 # 0 "" 2
#NO_APP
	lui	$3,%hi(cpu_idlecount)
	lw	$5,%lo(cpu_idlecount)($3)
	subu	$5,$4,$5
	lw	$6,8($2)
	addu	$6,$5,$6
	sw	$6,8($2)
	lw	$6,16($2)
	addu	$5,$5,$6
	sw	$5,16($2)
	sw	$4,%lo(cpu_idlecount)($3)
	.set	noreorder
	.set	nomacro
	j	$L27
	move	$2,$0
	.set	macro
	.set	reorder

	.align	5
$L28:
	lui	$2,%hi(_printk)
	lw	$18,%lo(_printk)($2)
	lw	$16,0($28)
	.set	noreorder
	.set	nomacro
	jal	nr_running
	addiu	$16,$16,492
	.set	macro
	.set	reorder

	lui	$4,%hi($LC5)
	addiu	$4,$4,%lo($LC5)
	move	$5,$17
	move	$6,$16
	.set	noreorder
	.set	nomacro
	jalr	$18
	move	$7,$2
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L34
	lui	$2,%hi(cpu_idlecount+24)
	.set	macro
	.set	reorder

	.end	cpu_wait_end
	.size	cpu_wait_end, .-cpu_wait_end
	.section	.text.unlikely.cpu_wait_end
$LCOLDE6:
	.section	.text.cpu_wait_end
$LHOTE6:
	.section	.text.unlikely.cpu_idle,"ax",@progbits
	.align	2
$LCOLDB7:
	.section	.text.cpu_idle,"ax",@progbits
$LHOTB7:
	.align	2
	.align	5
	.globl	cpu_idle
	.set	nomips16
	.ent	cpu_idle
	.type	cpu_idle, @function
cpu_idle:
	.frame	$sp,48,$31		# vars= 0, regs= 7/0, args= 16, gp= 0
	.mask	0x803f0000,-4
	.fmask	0x00000000,0
	addiu	$sp,$sp,-48
	sw	$31,44($sp)
	sw	$21,40($sp)
	sw	$20,36($sp)
	sw	$19,32($sp)
	sw	$18,28($sp)
	sw	$17,24($sp)
	sw	$16,20($sp)
	lui	$16,%hi(cpu_idlecount)
	lui	$19,%hi(jiffies)
	lui	$17,%hi(pm_idle)
	lui	$18,%hi(cpu_wait)
	li	$21,536870912			# 0x20000000
	addiu	$21,$21,1
$L43:
	.set	noreorder
	.set	nomacro
	jal	tick_nohz_stop_sched_tick
	li	$4,1			# 0x1
	.set	macro
	.set	reorder

	lw	$2,8($28)
	andi	$2,$2,0x4
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L46
	addiu	$2,$16,%lo(cpu_idlecount)
	.set	macro
	.set	reorder

	.align	5
$L44:
#APP
 # 38 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/timex.h" 1
	mfc0	$2, $9
	
 # 0 "" 2
#NO_APP
	lw	$3,%lo(cpu_idlecount)($16)
	.set	noreorder
	.set	nomacro
	beq	$3,$0,$L37
	subu	$3,$2,$3
	.set	macro
	.set	reorder

	addiu	$4,$16,%lo(cpu_idlecount)
	lw	$5,12($4)
	addu	$5,$3,$5
	sw	$5,12($4)
	lw	$5,16($4)
	addu	$3,$3,$5
	sw	$3,16($4)
$L37:
	sw	$2,%lo(cpu_idlecount)($16)
	addiu	$2,$16,%lo(cpu_idlecount)
	sw	$0,4($2)
	lw	$2,28($2)
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L47
	lw	$2,%lo(pm_idle)($17)
	.set	macro
	.set	reorder

	lw	$3,%lo(jiffies)($19)
	addiu	$2,$16,%lo(cpu_idlecount)
	sw	$3,28($2)
	lw	$2,%lo(pm_idle)($17)
$L47:
	beq	$2,$0,$L39
	jalr	$2
$L39:
	lw	$2,%lo(cpu_wait)($18)
	beq	$2,$0,$L40
	jalr	$2
$L40:
	jal	cpu_wait_end
	lw	$2,8($28)
	andi	$2,$2,0x4
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L44
	addiu	$2,$16,%lo(cpu_idlecount)
	.set	macro
	.set	reorder

$L46:
	lw	$2,16($2)
	sltu	$3,$2,$21
	.set	noreorder
	.set	nomacro
	bne	$3,$0,$L42
	addiu	$20,$16,%lo(cpu_idlecount)
	.set	macro
	.set	reorder

	lw	$4,8($20)
	srl	$4,$4,8
	sll	$3,$4,2
	sll	$4,$4,4
	addu	$3,$3,$4
	sll	$4,$3,2
	addu	$3,$3,$4
	srl	$2,$2,8
	divu	$0,$3,$2
	teq	$2,$0,7
	mflo	$2
	li	$3,100			# 0x64
	subu	$2,$3,$2
	slt	$5,$2,0
	li	$4,14			# 0xe
	movn	$2,$0,$5
	.set	noreorder
	.set	nomacro
	jal	PowerManagmentRessourceInfo
	move	$5,$2
	.set	macro
	.set	reorder

	lw	$2,16($20)
	srl	$2,$2,8
	sw	$2,16($20)
	lw	$2,8($20)
	srl	$2,$2,8
	sw	$2,8($20)
	lw	$2,12($20)
	srl	$2,$2,8
	sw	$2,12($20)
$L42:
	jal	tick_nohz_restart_sched_tick
	jal	schedule
	j	$L43
	.end	cpu_idle
	.size	cpu_idle, .-cpu_idle
	.section	.text.unlikely.cpu_idle
$LCOLDE7:
	.section	.text.cpu_idle
$LHOTE7:
	.section	.text.unlikely.start_thread,"ax",@progbits
	.align	2
$LCOLDB8:
	.section	.text.start_thread,"ax",@progbits
$LHOTB8:
	.align	2
	.align	5
	.globl	start_thread
	.set	nomips16
	.ent	start_thread
	.type	start_thread, @function
start_thread:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	lw	$3,152($4)
	li	$2,-872480768			# 0xffffffffcbff0000
	ori	$2,$2,0xffe7
	and	$2,$3,$2
	ori	$2,$2,0x10
	sw	$2,152($4)
	lw	$3,0($28)
	lw	$8,12($3)
	li	$7,-8193			# 0xffffffffffffdfff
	and	$7,$8,$7
	sw	$7,12($3)
#APP
 # 146 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bitops.h" 1
	1:	ll	$3, 8($28)			# clear_bit	
	ins    $3, $0, 16, 1				
	sc	$3, 8($28)					
	beqz	$3, 2f					
	.subsection 2					
2:	b	1b					
	.previous					

 # 0 "" 2
#NO_APP
	lui	$2,%hi(cpu_data+12)
	lw	$2,%lo(cpu_data+12)($2)
	andi	$2,$2,0x10
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L49
	move	$2,$0
	.set	macro
	.set	reorder

#APP
 # 28 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/dsp.h" 1
		.set	push					
	.set	noat					
	move	$1, $2					
	# mthi	$1, $ac1				
	.word	0x00200811				
	.set	pop					

 # 0 "" 2
 # 29 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/dsp.h" 1
		.set	push					
	.set	noat					
	move	$1, $2					
	# mtlo	$1, $ac1				
	.word	0x00200813				
	.set	pop					

 # 0 "" 2
 # 30 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/dsp.h" 1
		.set	push					
	.set	noat					
	move	$1, $2					
	# mthi	$1, $ac2				
	.word	0x00201011				
	.set	pop					

 # 0 "" 2
 # 31 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/dsp.h" 1
		.set	push					
	.set	noat					
	move	$1, $2					
	# mtlo	$1, $ac2				
	.word	0x00201013				
	.set	pop					

 # 0 "" 2
 # 32 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/dsp.h" 1
		.set	push					
	.set	noat					
	move	$1, $2					
	# mthi	$1, $ac3				
	.word	0x00201811				
	.set	pop					

 # 0 "" 2
 # 33 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/dsp.h" 1
		.set	push					
	.set	noat					
	move	$1, $2					
	# mtlo	$1, $ac3				
	.word	0x00201813				
	.set	pop					

 # 0 "" 2
 # 34 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/dsp.h" 1
		.set	push					
	.set	noat					
	move	$1, $2					
	# wrdsp $1, 0x3ff					
	.word	0x7c2004f8 | (0x3ff << 11)		
	.set	pop					

 # 0 "" 2
#NO_APP
$L49:
	sw	$5,172($4)
	sw	$6,140($4)
	li	$2,-2147483648			# 0xffffffff80000000
	.set	noreorder
	.set	nomacro
	j	$31
	sw	$2,24($28)
	.set	macro
	.set	reorder

	.end	start_thread
	.size	start_thread, .-start_thread
	.section	.text.unlikely.start_thread
$LCOLDE8:
	.section	.text.start_thread
$LHOTE8:
	.section	.text.unlikely.exit_thread,"ax",@progbits
	.align	2
$LCOLDB9:
	.section	.text.exit_thread,"ax",@progbits
$LHOTB9:
	.align	2
	.align	5
	.globl	exit_thread
	.set	nomips16
	.ent	exit_thread
	.type	exit_thread, @function
exit_thread:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	j	$31
	nop

	.set	macro
	.set	reorder
	.end	exit_thread
	.size	exit_thread, .-exit_thread
	.section	.text.unlikely.exit_thread
$LCOLDE9:
	.section	.text.exit_thread
$LHOTE9:
	.section	.text.unlikely.flush_thread,"ax",@progbits
	.align	2
$LCOLDB10:
	.section	.text.flush_thread,"ax",@progbits
$LHOTB10:
	.align	2
	.align	5
	.globl	flush_thread
	.set	nomips16
	.ent	flush_thread
	.type	flush_thread, @function
flush_thread:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	j	$31
	nop

	.set	macro
	.set	reorder
	.end	flush_thread
	.size	flush_thread, .-flush_thread
	.section	.text.unlikely.flush_thread
$LCOLDE10:
	.section	.text.flush_thread
$LHOTE10:
	.section	.text.unlikely.copy_thread,"ax",@progbits
	.align	2
$LCOLDB11:
	.section	.text.copy_thread,"ax",@progbits
$LHOTB11:
	.align	2
	.align	5
	.globl	copy_thread
	.set	nomips16
	.ent	copy_thread
	.type	copy_thread, @function
copy_thread:
	.frame	$sp,40,$31		# vars= 0, regs= 6/0, args= 16, gp= 0
	.mask	0x801f0000,-4
	.fmask	0x00000000,0
	addiu	$sp,$sp,-40
	sw	$31,36($sp)
	sw	$20,32($sp)
	sw	$19,28($sp)
	sw	$18,24($sp)
	sw	$17,20($sp)
	sw	$16,16($sp)
	move	$17,$5
	lw	$16,56($sp)
	lw	$20,60($sp)
	lw	$19,4($16)
	sw	$0,312($16)
	sw	$0,308($16)
	lui	$2,%hi(cpu_data+8)
	lw	$2,%lo(cpu_data+8)($2)
	andi	$2,$2,0x20
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L53
	move	$18,$6
	.set	macro
	.set	reorder

	lw	$2,8($28)
	ext	$2,$2,16,1
	bne	$2,$0,$L60
$L53:
	lui	$2,%hi(cpu_data+12)
$L62:
	lw	$2,%lo(cpu_data+12)($2)
	andi	$2,$2,0x10
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L63
	addiu	$3,$19,16176
	.set	macro
	.set	reorder

#APP
 # 213 "arch/mips/kernel/process.c" 1
		.set	push			
	.set	noat			
	# mfhi	$2, $ac1		
	.word	0x00200810		
	move	$2, $1			
	.set	pop			

 # 0 "" 2
#NO_APP
	sw	$2,840($16)
#APP
 # 213 "arch/mips/kernel/process.c" 1
		.set	push			
	.set	noat			
	# mflo	$2, $ac1		
	.word	0x00200812		
	move	$2, $1			
	.set	pop			

 # 0 "" 2
#NO_APP
	sw	$2,844($16)
#APP
 # 213 "arch/mips/kernel/process.c" 1
		.set	push			
	.set	noat			
	# mfhi	$2, $ac2		
	.word	0x00400810		
	move	$2, $1			
	.set	pop			

 # 0 "" 2
#NO_APP
	sw	$2,848($16)
#APP
 # 213 "arch/mips/kernel/process.c" 1
		.set	push			
	.set	noat			
	# mflo	$2, $ac2		
	.word	0x00400812		
	move	$2, $1			
	.set	pop			

 # 0 "" 2
#NO_APP
	sw	$2,852($16)
#APP
 # 213 "arch/mips/kernel/process.c" 1
		.set	push			
	.set	noat			
	# mfhi	$2, $ac3		
	.word	0x00600810		
	move	$2, $1			
	.set	pop			

 # 0 "" 2
#NO_APP
	sw	$2,856($16)
#APP
 # 213 "arch/mips/kernel/process.c" 1
		.set	push			
	.set	noat			
	# mflo	$2, $ac3		
	.word	0x00600812		
	move	$2, $1			
	.set	pop			

 # 0 "" 2
#NO_APP
	sw	$2,860($16)
#APP
 # 213 "arch/mips/kernel/process.c" 1
		.set	push				
	.set	noat				
	# rddsp $1, 0x3ff				
	.word	0x7c000cb8 | (0x3ff << 16)	
	move	$2, $1				
	.set	pop				

 # 0 "" 2
#NO_APP
	sw	$2,864($16)
	addiu	$3,$19,16176
$L63:
	move	$2,$20
	move	$4,$3
	addiu	$5,$20,176
$L55:
	lw	$9,0($2)
	lw	$8,4($2)
	lw	$7,8($2)
	lw	$6,12($2)
	sw	$9,0($4)
	sw	$8,4($4)
	sw	$7,8($4)
	sw	$6,12($4)
	addiu	$2,$2,16
	.set	noreorder
	.set	nomacro
	bne	$2,$5,$L55
	addiu	$4,$4,16
	.set	macro
	.set	reorder

	sw	$0,52($3)
	sw	$0,32($3)
	lw	$2,208($16)
	sw	$2,32($20)
	lw	$2,152($3)
	ext	$2,$2,28,1
	bne	$2,$0,$L61
$L56:
	sw	$18,140($3)
	li	$2,-2147483648			# 0xffffffff80000000
	sw	$2,24($19)
$L57:
	sw	$3,560($16)
	lui	$2,%hi(ret_from_fork)
	addiu	$2,$2,%lo(ret_from_fork)
	sw	$2,568($16)
#APP
 # 241 "arch/mips/kernel/process.c" 1
	mfc0	$4, $12
	
 # 0 "" 2
#NO_APP
	li	$2,-1610678272			# 0xffffffff9fff0000
	ori	$2,$2,0xffff
	and	$4,$4,$2
	sw	$4,572($16)
	lw	$4,152($3)
	and	$2,$4,$2
	sw	$2,152($3)
	lw	$2,4($16)
#APP
 # 146 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bitops.h" 1
	1:	ll	$3, 8($2)			# clear_bit	
	ins    $3, $0, 16, 1				
	sc	$3, 8($2)					
	beqz	$3, 2f					
	.subsection 2					
2:	b	1b					
	.previous					

 # 0 "" 2
#NO_APP
	ext	$17,$17,19,1
	.set	noreorder
	.set	nomacro
	beq	$17,$0,$L64
	move	$2,$0
	.set	macro
	.set	reorder

	lw	$2,52($20)
	sw	$2,12($19)
	move	$2,$0
$L64:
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

	.align	5
$L61:
	sw	$19,136($3)
	sw	$3,140($3)
	.set	noreorder
	.set	nomacro
	j	$L57
	sw	$0,24($19)
	.set	macro
	.set	reorder

	.align	5
$L60:
	.set	noreorder
	.set	nomacro
	jal	_save_fp
	move	$4,$16
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L62
	lui	$2,%hi(cpu_data+12)
	.set	macro
	.set	reorder

	.end	copy_thread
	.size	copy_thread, .-copy_thread
	.section	.text.unlikely.copy_thread
$LCOLDE11:
	.section	.text.copy_thread
$LHOTE11:
	.section	.text.unlikely.dump_fpu,"ax",@progbits
	.align	2
$LCOLDB12:
	.section	.text.dump_fpu,"ax",@progbits
$LHOTB12:
	.align	2
	.align	5
	.globl	dump_fpu
	.set	nomips16
	.ent	dump_fpu
	.type	dump_fpu, @function
dump_fpu:
	.frame	$sp,24,$31		# vars= 0, regs= 1/0, args= 16, gp= 0
	.mask	0x80000000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	addiu	$sp,$sp,-24
	sw	$31,20($sp)
	lw	$2,0($28)
	move	$4,$5
	addiu	$5,$2,576
	jal	memcpy
	li	$6,264			# 0x108

	li	$2,1			# 0x1
	lw	$31,20($sp)
	j	$31
	addiu	$sp,$sp,24

	.set	macro
	.set	reorder
	.end	dump_fpu
	.size	dump_fpu, .-dump_fpu
	.section	.text.unlikely.dump_fpu
$LCOLDE12:
	.section	.text.dump_fpu
$LHOTE12:
	.section	.text.unlikely.elf_dump_regs,"ax",@progbits
	.align	2
$LCOLDB13:
	.section	.text.elf_dump_regs,"ax",@progbits
$LHOTB13:
	.align	2
	.align	5
	.globl	elf_dump_regs
	.set	nomips16
	.ent	elf_dump_regs
	.type	elf_dump_regs, @function
elf_dump_regs:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	move	$2,$0
	li	$6,24			# 0x18
	.align	5
$L67:
	addu	$3,$4,$2
	addiu	$2,$2,4
	bne	$2,$6,$L67
	sw	$0,0($3)

	sw	$0,24($4)
	move	$2,$0
	li	$7,124			# 0x7c
	.align	5
$L68:
	addu	$3,$5,$2
	lw	$6,28($3)
	addu	$3,$4,$2
	addiu	$2,$2,4
	bne	$2,$7,$L68
	sw	$6,28($3)

	sw	$0,128($4)
	sw	$0,132($4)
	lw	$2,160($5)
	sw	$2,152($4)
	lw	$2,156($5)
	sw	$2,156($4)
	lw	$2,172($5)
	sw	$2,160($4)
	lw	$2,164($5)
	sw	$2,164($4)
	lw	$2,152($5)
	sw	$2,168($4)
	lw	$2,168($5)
	sw	$2,172($4)
	j	$31
	sw	$0,176($4)

	.set	macro
	.set	reorder
	.end	elf_dump_regs
	.size	elf_dump_regs, .-elf_dump_regs
	.section	.text.unlikely.elf_dump_regs
$LCOLDE13:
	.section	.text.elf_dump_regs
$LHOTE13:
	.section	.text.unlikely.dump_task_regs,"ax",@progbits
	.align	2
$LCOLDB14:
	.section	.text.dump_task_regs,"ax",@progbits
$LHOTB14:
	.align	2
	.align	5
	.globl	dump_task_regs
	.set	nomips16
	.ent	dump_task_regs
	.type	dump_task_regs, @function
dump_task_regs:
	.frame	$sp,24,$31		# vars= 0, regs= 1/0, args= 16, gp= 0
	.mask	0x80000000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	addiu	$sp,$sp,-24
	sw	$31,20($sp)
	lw	$2,4($4)
	move	$4,$5
	jal	elf_dump_regs
	addiu	$5,$2,16176

	li	$2,1			# 0x1
	lw	$31,20($sp)
	j	$31
	addiu	$sp,$sp,24

	.set	macro
	.set	reorder
	.end	dump_task_regs
	.size	dump_task_regs, .-dump_task_regs
	.section	.text.unlikely.dump_task_regs
$LCOLDE14:
	.section	.text.dump_task_regs
$LHOTE14:
	.section	.text.unlikely.dump_task_fpu,"ax",@progbits
	.align	2
$LCOLDB15:
	.section	.text.dump_task_fpu,"ax",@progbits
$LHOTB15:
	.align	2
	.align	5
	.globl	dump_task_fpu
	.set	nomips16
	.ent	dump_task_fpu
	.type	dump_task_fpu, @function
dump_task_fpu:
	.frame	$sp,24,$31		# vars= 0, regs= 1/0, args= 16, gp= 0
	.mask	0x80000000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	addiu	$sp,$sp,-24
	sw	$31,20($sp)
	addiu	$2,$4,576
	move	$4,$5
	move	$5,$2
	jal	memcpy
	li	$6,264			# 0x108

	li	$2,1			# 0x1
	lw	$31,20($sp)
	j	$31
	addiu	$sp,$sp,24

	.set	macro
	.set	reorder
	.end	dump_task_fpu
	.size	dump_task_fpu, .-dump_task_fpu
	.section	.text.unlikely.dump_task_fpu
$LCOLDE15:
	.section	.text.dump_task_fpu
$LHOTE15:
	.section	.text.unlikely.kernel_thread,"ax",@progbits
	.align	2
$LCOLDB16:
	.section	.text.kernel_thread,"ax",@progbits
$LHOTB16:
	.align	2
	.align	5
	.globl	kernel_thread
	.set	nomips16
	.ent	kernel_thread
	.type	kernel_thread, @function
kernel_thread:
	.frame	$sp,216,$31		# vars= 176, regs= 4/0, args= 24, gp= 0
	.mask	0x80070000,-4
	.fmask	0x00000000,0
	addiu	$sp,$sp,-216
	sw	$31,212($sp)
	sw	$18,208($sp)
	sw	$17,204($sp)
	sw	$16,200($sp)
	move	$17,$4
	move	$16,$5
	move	$18,$6
	addiu	$4,$sp,24
	move	$5,$0
	.set	noreorder
	.set	nomacro
	jal	memset
	li	$6,176			# 0xb0
	.set	macro
	.set	reorder

	sw	$16,64($sp)
	sw	$17,68($sp)
	lui	$2,%hi(kernel_thread_helper)
	addiu	$2,$2,%lo(kernel_thread_helper)
	sw	$2,196($sp)
#APP
 # 323 "arch/mips/kernel/process.c" 1
	mfc0	$2, $12
	
 # 0 "" 2
#NO_APP
	ori	$2,$2,0x2
	sw	$2,176($sp)
	sw	$0,16($sp)
	sw	$0,20($sp)
	li	$4,8388608			# 0x800000
	addiu	$4,$4,256
	or	$4,$18,$4
	move	$5,$0
	addiu	$6,$sp,24
	.set	noreorder
	.set	nomacro
	jal	do_fork
	move	$7,$0
	.set	macro
	.set	reorder

	lw	$31,212($sp)
	lw	$18,208($sp)
	lw	$17,204($sp)
	lw	$16,200($sp)
	.set	noreorder
	.set	nomacro
	j	$31
	addiu	$sp,$sp,216
	.set	macro
	.set	reorder

	.end	kernel_thread
	.size	kernel_thread, .-kernel_thread
	.section	.text.unlikely.kernel_thread
$LCOLDE16:
	.section	.text.kernel_thread
$LHOTE16:
	.section	.text.unlikely.thread_saved_pc,"ax",@progbits
	.align	2
$LCOLDB17:
	.section	.text.thread_saved_pc,"ax",@progbits
$LHOTB17:
	.align	2
	.align	5
	.globl	thread_saved_pc
	.set	nomips16
	.ent	thread_saved_pc
	.type	thread_saved_pc, @function
thread_saved_pc:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	lw	$2,568($4)
	lui	$3,%hi(ret_from_fork)
	addiu	$3,$3,%lo(ret_from_fork)
	beq	$2,$3,$L77
	nop

	lui	$2,%hi(schedule_mfi+12)
	lw	$3,%lo(schedule_mfi+12)($2)
	bltz	$3,$L77
	move	$2,$0

	lw	$2,560($4)
	sll	$3,$3,2
	addu	$3,$3,$2
	lw	$2,0($3)
$L77:
	j	$31
	nop

	.set	macro
	.set	reorder
	.end	thread_saved_pc
	.size	thread_saved_pc, .-thread_saved_pc
	.section	.text.unlikely.thread_saved_pc
$LCOLDE17:
	.section	.text.thread_saved_pc
$LHOTE17:
	.section	.text.unlikely.unwind_stack,"ax",@progbits
	.align	2
$LCOLDB18:
	.section	.text.unwind_stack,"ax",@progbits
$LHOTB18:
	.align	2
	.align	5
	.globl	unwind_stack
	.set	nomips16
	.ent	unwind_stack
	.type	unwind_stack, @function
unwind_stack:
	.frame	$sp,64,$31		# vars= 24, regs= 6/0, args= 16, gp= 0
	.mask	0x801f0000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	addiu	$sp,$sp,-64
	sw	$31,60($sp)
	sw	$20,56($sp)
	sw	$19,52($sp)
	sw	$18,48($sp)
	sw	$17,44($sp)
	sw	$16,40($sp)
	move	$18,$5
	move	$17,$6
	move	$19,$7
	lw	$20,4($4)
	beq	$20,$0,$L79
	move	$16,$0

	lui	$2,%hi(ret_from_irq)
	addiu	$2,$2,%lo(ret_from_irq)
	beq	$6,$2,$L80
	lui	$2,%hi(ret_from_exception)

	addiu	$2,$2,%lo(ret_from_exception)
	beq	$6,$2,$L80
	nop

$L81:
	move	$4,$6
	addiu	$5,$sp,32
	jal	kallsyms_lookup_size_offset
	addiu	$6,$sp,36

	beq	$2,$0,$L79
	move	$16,$0

	lw	$2,36($sp)
	beq	$2,$0,$L93
	nop

$L82:
	subu	$3,$17,$2
	sw	$3,16($sp)
	sw	$2,20($sp)
	jal	get_frame_info
	addiu	$4,$sp,16

	bltz	$2,$L79
	move	$16,$0

	lw	$3,0($18)
	sltu	$4,$3,$20
	bne	$4,$0,$L79
	addiu	$20,$20,16352

	lw	$4,24($sp)
	addu	$4,$3,$4
	sltu	$20,$20,$4
	bne	$20,$0,$L79
	nop

	beq	$2,$0,$L83
	lw	$2,28($sp)

	lw	$16,0($19)
	xor	$17,$16,$17
	movz	$16,$0,$17
$L84:
	sw	$4,0($18)
	sw	$0,0($19)
	jal	__kernel_text_address
	move	$4,$16

	movz	$16,$0,$2
	.align	5
$L79:
	move	$2,$16
$L94:
	lw	$31,60($sp)
	lw	$20,56($sp)
	lw	$19,52($sp)
	lw	$18,48($sp)
	lw	$17,44($sp)
	lw	$16,40($sp)
	j	$31
	addiu	$sp,$sp,64

	.align	5
$L80:
	lw	$17,0($18)
	sltu	$2,$17,$20
	bne	$2,$0,$L79
	move	$16,$0

	addiu	$2,$17,176
	addiu	$20,$20,16352
	sltu	$20,$20,$2
	bne	$20,$0,$L94
	move	$2,$16

	lw	$16,172($17)
	jal	__kernel_text_address
	move	$4,$16

	beq	$2,$0,$L88
	nop

	lw	$2,140($17)
	sw	$2,0($18)
	lw	$2,148($17)
	j	$L79
	sw	$2,0($19)

	.align	5
$L88:
	j	$L79
	move	$16,$0

	.align	5
$L83:
	sll	$2,$2,2
	addu	$3,$2,$3
	j	$L84
	lw	$16,0($3)

$L93:
	lw	$16,0($19)
	j	$L79
	sw	$0,0($19)

	.set	macro
	.set	reorder
	.end	unwind_stack
	.size	unwind_stack, .-unwind_stack
	.section	.text.unlikely.unwind_stack
$LCOLDE18:
	.section	.text.unwind_stack
$LHOTE18:
	.section	.text.unlikely.get_wchan,"ax",@progbits
	.align	2
$LCOLDB19:
	.section	.text.get_wchan,"ax",@progbits
$LHOTB19:
	.align	2
	.align	5
	.globl	get_wchan
	.set	nomips16
	.ent	get_wchan
	.type	get_wchan, @function
get_wchan:
	.frame	$sp,40,$31		# vars= 8, regs= 3/0, args= 16, gp= 0
	.mask	0x80030000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	addiu	$sp,$sp,-40
	sw	$31,36($sp)
	sw	$17,32($sp)
	sw	$16,28($sp)
	move	$17,$4
	sw	$0,20($sp)
	beq	$4,$0,$L96
	move	$16,$0

	lw	$2,0($28)
	beq	$4,$2,$L103
	move	$2,$16

	lw	$2,0($4)
	beq	$2,$0,$L103
	move	$2,$16

	lw	$2,4($4)
	beq	$2,$0,$L103
	move	$2,$16

	jal	thread_saved_pc
	nop

	move	$16,$2
	lui	$2,%hi(schedule_mfi+8)
	lw	$3,%lo(schedule_mfi+8)($2)
	lw	$2,560($17)
	addu	$2,$3,$2
	j	$L97
	sw	$2,16($sp)

	.align	5
$L98:
	move	$4,$17
	move	$6,$16
	jal	unwind_stack
	addiu	$7,$sp,20

	move	$16,$2
$L97:
	jal	in_sched_functions
	move	$4,$16

	bne	$2,$0,$L98
	addiu	$5,$sp,16

$L96:
	move	$2,$16
$L103:
	lw	$31,36($sp)
	lw	$17,32($sp)
	lw	$16,28($sp)
	j	$31
	addiu	$sp,$sp,40

	.set	macro
	.set	reorder
	.end	get_wchan
	.size	get_wchan, .-get_wchan
	.section	.text.unlikely.get_wchan
$LCOLDE19:
	.section	.text.get_wchan
$LHOTE19:
	.section	.text.unlikely.arch_align_stack,"ax",@progbits
	.align	2
$LCOLDB20:
	.section	.text.arch_align_stack,"ax",@progbits
$LHOTB20:
	.align	2
	.align	5
	.globl	arch_align_stack
	.set	nomips16
	.ent	arch_align_stack
	.type	arch_align_stack, @function
arch_align_stack:
	.frame	$sp,24,$31		# vars= 0, regs= 2/0, args= 16, gp= 0
	.mask	0x80010000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	addiu	$sp,$sp,-24
	sw	$31,20($sp)
	sw	$16,16($sp)
	lw	$2,0($28)
	lw	$2,200($2)
	ext	$2,$2,18,1
	bne	$2,$0,$L105
	move	$16,$4

	lui	$2,%hi(randomize_va_space)
	lw	$2,%lo(randomize_va_space)($2)
	bne	$2,$0,$L106
	nop

$L105:
	li	$2,-8			# 0xfffffffffffffff8
	and	$2,$16,$2
	lw	$31,20($sp)
	lw	$16,16($sp)
	j	$31
	addiu	$sp,$sp,24

	.align	5
$L106:
	jal	get_random_int
	nop

	andi	$2,$2,0xfff
	j	$L105
	subu	$16,$16,$2

	.set	macro
	.set	reorder
	.end	arch_align_stack
	.size	arch_align_stack, .-arch_align_stack
	.section	.text.unlikely.arch_align_stack
$LCOLDE20:
	.section	.text.arch_align_stack
$LHOTE20:
	.section	.initcall3.init,"aw",@progbits
	.align	2
	.type	__initcall_frame_info_init3, @object
	.size	__initcall_frame_info_init3, 4
__initcall_frame_info_init3:
	.word	frame_info_init
	.section	__ksymtab,"a",@progbits
	.align	2
	.type	__ksymtab_pm_idle, @object
	.size	__ksymtab_pm_idle, 8
__ksymtab_pm_idle:
	.word	pm_idle
	.word	__kstrtab_pm_idle
	.globl	pm_idle
	.section	.bss,"aw",@nobits
	.align	2
	.type	pm_idle, @object
	.size	pm_idle, 4
pm_idle:
	.space	4
	.local	cpu_idlecount
	.comm	cpu_idlecount,32,4
	.local	schedule_mfi
	.comm	schedule_mfi,16,4
	.section	__ksymtab_strings,"a",@progbits
	.type	__kstrtab_pm_idle, @object
	.size	__kstrtab_pm_idle, 8
__kstrtab_pm_idle:
	.ascii	"pm_idle\000"
	.ident	"GCC: (Buildroot 2011.08) 4.6.1"
