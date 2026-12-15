	.file	1 "time.c"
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
	.section	.text.unlikely.null_perf_irq,"ax",@progbits
	.align	2
$LCOLDB0:
	.section	.text.null_perf_irq,"ax",@progbits
$LHOTB0:
	.align	2
	.align	5
	.set	nomips16
	.ent	null_perf_irq
	.type	null_perf_irq, @function
null_perf_irq:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	j	$31
	move	$2,$0

	.set	macro
	.set	reorder
	.end	null_perf_irq
	.size	null_perf_irq, .-null_perf_irq
	.section	.text.unlikely.null_perf_irq
$LCOLDE0:
	.section	.text.null_perf_irq
$LHOTE0:
	.section	.text.unlikely.rtc_mips_set_time,"ax",@progbits
	.align	2
$LCOLDB1:
	.section	.text.rtc_mips_set_time,"ax",@progbits
$LHOTB1:
	.align	2
	.align	5
	.weak	rtc_mips_set_time
	.set	nomips16
	.ent	rtc_mips_set_time
	.type	rtc_mips_set_time, @function
rtc_mips_set_time:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	j	$31
	move	$2,$0

	.set	macro
	.set	reorder
	.end	rtc_mips_set_time
	.size	rtc_mips_set_time, .-rtc_mips_set_time
	.section	.text.unlikely.rtc_mips_set_time
$LCOLDE1:
	.section	.text.rtc_mips_set_time
$LHOTE1:
	.section	.text.unlikely.rtc_mips_set_mmss,"ax",@progbits
	.align	2
$LCOLDB2:
	.section	.text.rtc_mips_set_mmss,"ax",@progbits
$LHOTB2:
	.align	2
	.align	5
	.weak	rtc_mips_set_mmss
	.set	nomips16
	.ent	rtc_mips_set_mmss
	.type	rtc_mips_set_mmss, @function
rtc_mips_set_mmss:
	.frame	$sp,24,$31		# vars= 0, regs= 1/0, args= 16, gp= 0
	.mask	0x80000000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	addiu	$sp,$sp,-24
	sw	$31,20($sp)
	jal	rtc_mips_set_time
	nop

	lw	$31,20($sp)
	j	$31
	addiu	$sp,$sp,24

	.set	macro
	.set	reorder
	.end	rtc_mips_set_mmss
	.size	rtc_mips_set_mmss, .-rtc_mips_set_mmss
	.section	.text.unlikely.rtc_mips_set_mmss
$LCOLDE2:
	.section	.text.rtc_mips_set_mmss
$LHOTE2:
	.section	.text.unlikely.update_persistent_clock,"ax",@progbits
	.align	2
$LCOLDB3:
	.section	.text.update_persistent_clock,"ax",@progbits
$LHOTB3:
	.align	2
	.align	5
	.globl	update_persistent_clock
	.set	nomips16
	.ent	update_persistent_clock
	.type	update_persistent_clock, @function
update_persistent_clock:
	.frame	$sp,24,$31		# vars= 0, regs= 1/0, args= 16, gp= 0
	.mask	0x80000000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	addiu	$sp,$sp,-24
	sw	$31,20($sp)
	sw	$4,24($sp)
	jal	rtc_mips_set_mmss
	sw	$5,28($sp)

	lw	$31,20($sp)
	j	$31
	addiu	$sp,$sp,24

	.set	macro
	.set	reorder
	.end	update_persistent_clock
	.size	update_persistent_clock, .-update_persistent_clock
	.section	.text.unlikely.update_persistent_clock
$LCOLDE3:
	.section	.text.update_persistent_clock
$LHOTE3:
	.section	.init.text,"ax",@progbits
	.align	2
$LCOLDB4:
	.text
	.align	2
$LHOTB4:
	.section	.init.text
	.align	2
	.globl	plat_timer_setup
	.set	nomips16
	.ent	plat_timer_setup
	.type	plat_timer_setup, @function
plat_timer_setup:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
#APP
 # 12 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bug.h" 1
	break 512
 # 0 "" 2
#NO_APP
$L6:
	j	$L6
	.end	plat_timer_setup
	.size	plat_timer_setup, .-plat_timer_setup
$LCOLDE4:
	.text
$LHOTE4:
	.section	.init.text
	.align	2
$LCOLDB5:
$LHOTB5:
	.align	2
	.globl	time_init
	.set	nomips16
	.ent	time_init
	.type	time_init, @function
time_init:
	.frame	$sp,24,$31		# vars= 0, regs= 1/0, args= 16, gp= 0
	.mask	0x80000000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	addiu	$sp,$sp,-24
	sw	$31,20($sp)
	jal	plat_time_init
	nop

	lw	$31,20($sp)
	j	$31
	addiu	$sp,$sp,24

	.set	macro
	.set	reorder
	.end	time_init
	.size	time_init, .-time_init
$LCOLDE5:
$LHOTE5:
	.globl	mips_hpt_frequency
	.section	.bss,"aw",@nobits
	.align	2
	.type	mips_hpt_frequency, @object
	.size	mips_hpt_frequency, 4
mips_hpt_frequency:
	.space	4
	.section	__ksymtab,"a",@progbits
	.align	2
	.type	__ksymtab_perf_irq, @object
	.size	__ksymtab_perf_irq, 8
__ksymtab_perf_irq:
	.word	perf_irq
	.word	__kstrtab_perf_irq
	.globl	perf_irq
	.data
	.align	2
	.type	perf_irq, @object
	.size	perf_irq, 4
perf_irq:
	.word	null_perf_irq
	.section	__ksymtab
	.align	2
	.type	__ksymtab_rtc_lock, @object
	.size	__ksymtab_rtc_lock, 8
__ksymtab_rtc_lock:
	.word	rtc_lock
	.word	__kstrtab_rtc_lock
	.globl	rtc_lock
	.section	.bss
	.align	2
	.type	rtc_lock, @object
	.size	rtc_lock, 0
rtc_lock:
	.section	__ksymtab_strings,"a",@progbits
	.type	__kstrtab_perf_irq, @object
	.size	__kstrtab_perf_irq, 9
__kstrtab_perf_irq:
	.ascii	"perf_irq\000"
	.type	__kstrtab_rtc_lock, @object
	.size	__kstrtab_rtc_lock, 9
__kstrtab_rtc_lock:
	.ascii	"rtc_lock\000"
	.ident	"GCC: (Buildroot 2011.08) 4.6.1"
