	.file	1 "topology.c"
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
	.ascii	"<4>topology_init: register_cpu %d failed (%d)\012\000"
#NO_APP
	.section	.init.text,"ax",@progbits
	.align	2
$LCOLDB1:
$LHOTB1:
	.align	2
	.set	nomips16
	.ent	topology_init
	.type	topology_init, @function
topology_init:
	.frame	$sp,24,$31		# vars= 0, regs= 1/0, args= 16, gp= 0
	.mask	0x80000000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	addiu	$sp,$sp,-24
	sw	$31,20($sp)
	lui	$4,%hi(per_cpu__cpu_devices)
	addiu	$4,$4,%lo(per_cpu__cpu_devices)
	jal	register_cpu
	move	$5,$0

	beq	$2,$0,$L2
	lui	$3,%hi(_printk)

	lw	$3,%lo(_printk)($3)
	lui	$4,%hi($LC0)
	addiu	$4,$4,%lo($LC0)
	move	$5,$0
	jalr	$3
	move	$6,$2

$L2:
	move	$2,$0
	lw	$31,20($sp)
	j	$31
	addiu	$sp,$sp,24

	.set	macro
	.set	reorder
	.end	topology_init
	.size	topology_init, .-topology_init
$LCOLDE1:
$LHOTE1:
	.section	.initcall4.init,"aw",@progbits
	.align	2
	.type	__initcall_topology_init4, @object
	.size	__initcall_topology_init4, 4
__initcall_topology_init4:
	.word	topology_init
	.local	per_cpu__cpu_devices
	.comm	per_cpu__cpu_devices,52,4
	.ident	"GCC: (Buildroot 2011.08) 4.6.1"
