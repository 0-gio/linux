	.file	1 "reset.c"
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
	.section	.text.unlikely.machine_restart,"ax",@progbits
	.align	2
$LCOLDB0:
	.section	.text.machine_restart,"ax",@progbits
$LHOTB0:
	.align	2
	.align	5
	.globl	machine_restart
	.set	nomips16
	.ent	machine_restart
	.type	machine_restart, @function
machine_restart:
	.frame	$sp,24,$31		# vars= 0, regs= 1/0, args= 16, gp= 0
	.mask	0x80000000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	addiu	$sp,$sp,-24
	sw	$31,20($sp)
	lui	$2,%hi(_machine_restart)
	lw	$2,%lo(_machine_restart)($2)
	beq	$2,$0,$L4
	lw	$31,20($sp)

	jalr	$2
	nop

	lw	$31,20($sp)
$L4:
	j	$31
	addiu	$sp,$sp,24

	.set	macro
	.set	reorder
	.end	machine_restart
	.size	machine_restart, .-machine_restart
	.section	.text.unlikely.machine_restart
$LCOLDE0:
	.section	.text.machine_restart
$LHOTE0:
	.section	.text.unlikely.machine_halt,"ax",@progbits
	.align	2
$LCOLDB1:
	.section	.text.machine_halt,"ax",@progbits
$LHOTB1:
	.align	2
	.align	5
	.globl	machine_halt
	.set	nomips16
	.ent	machine_halt
	.type	machine_halt, @function
machine_halt:
	.frame	$sp,24,$31		# vars= 0, regs= 1/0, args= 16, gp= 0
	.mask	0x80000000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	addiu	$sp,$sp,-24
	sw	$31,20($sp)
	lui	$2,%hi(_machine_halt)
	lw	$2,%lo(_machine_halt)($2)
	beq	$2,$0,$L7
	lw	$31,20($sp)

	jalr	$2
	nop

	lw	$31,20($sp)
$L7:
	j	$31
	addiu	$sp,$sp,24

	.set	macro
	.set	reorder
	.end	machine_halt
	.size	machine_halt, .-machine_halt
	.section	.text.unlikely.machine_halt
$LCOLDE1:
	.section	.text.machine_halt
$LHOTE1:
	.section	.text.unlikely.machine_power_off,"ax",@progbits
	.align	2
$LCOLDB2:
	.section	.text.machine_power_off,"ax",@progbits
$LHOTB2:
	.align	2
	.align	5
	.globl	machine_power_off
	.set	nomips16
	.ent	machine_power_off
	.type	machine_power_off, @function
machine_power_off:
	.frame	$sp,24,$31		# vars= 0, regs= 1/0, args= 16, gp= 0
	.mask	0x80000000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	addiu	$sp,$sp,-24
	sw	$31,20($sp)
	lui	$2,%hi(pm_power_off)
	lw	$2,%lo(pm_power_off)($2)
	beq	$2,$0,$L10
	lw	$31,20($sp)

	jalr	$2
	nop

	lw	$31,20($sp)
$L10:
	j	$31
	addiu	$sp,$sp,24

	.set	macro
	.set	reorder
	.end	machine_power_off
	.size	machine_power_off, .-machine_power_off
	.section	.text.unlikely.machine_power_off
$LCOLDE2:
	.section	.text.machine_power_off
$LHOTE2:
	.section	__ksymtab,"a",@progbits
	.align	2
	.type	__ksymtab_pm_power_off, @object
	.size	__ksymtab_pm_power_off, 8
__ksymtab_pm_power_off:
	.word	pm_power_off
	.word	__kstrtab_pm_power_off
	.globl	pm_power_off
	.section	.bss,"aw",@nobits
	.align	2
	.type	pm_power_off, @object
	.size	pm_power_off, 4
pm_power_off:
	.space	4
	.globl	_machine_halt
	.align	2
	.type	_machine_halt, @object
	.size	_machine_halt, 4
_machine_halt:
	.space	4
	.globl	_machine_restart
	.align	2
	.type	_machine_restart, @object
	.size	_machine_restart, 4
_machine_restart:
	.space	4
	.section	__ksymtab_strings,"a",@progbits
	.type	__kstrtab_pm_power_off, @object
	.size	__kstrtab_pm_power_off, 13
__kstrtab_pm_power_off:
	.ascii	"pm_power_off\000"
	.ident	"GCC: (Buildroot 2011.08) 4.6.1"
