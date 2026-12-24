	.file	1 "init_task.c"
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
	.section	__ksymtab,"a",@progbits
	.align	2
	.type	__ksymtab_init_task, @object
	.size	__ksymtab_init_task, 8
__ksymtab_init_task:
	.word	init_task
	.word	__kstrtab_init_task
	.globl	init_task
	.data
	.align	3
	.type	init_task, @object
	.size	init_task, 1160
init_task:
	.word	0
	.word	init_thread_union
	.word	2
	.word	2097152
	.space	4
	.word	-1
	.word	120
	.word	120
	.word	120
	.space	12
	.space	20
	.word	init_task+68
	.word	init_task+68
	.space	52
	.word	init_task+128
	.word	init_task+128
	.space	4
	.word	250
	.word	1
	.space	4
	.space	4
	.word	0
	.word	1
	.word	init_task+164
	.word	init_task+164
	.word	0
	.word	init_mm
	.space	36
	.word	init_task
	.word	init_task
	.word	init_task+224
	.word	init_task+224
	.word	init_task+232
	.word	init_task+232
	.word	init_task
	.word	init_task+244
	.word	init_task+244
	.word	init_task+252
	.word	init_task+252
	.word	0
	.word	init_struct_pid+8
	.word	init_struct_pid
	.word	0
	.word	init_struct_pid+12
	.word	init_struct_pid
	.word	0
	.word	init_struct_pid+16
	.word	init_struct_pid
	.space	96
	.word	init_task+392
	.word	init_task+392
	.word	init_task+400
	.word	init_task+400
	.word	init_task+408
	.word	init_task+408
	.space	32
	.word	init_groups
	.word	-257
	.word	-1
	.word	0
	.word	0
	.word	-1
	.word	-1
	.word	-257
	.word	-1
	.word	root_user
	.word	0
	.ascii	"swapper\000"
	.space	8
	.space	20
	.word	0
	.word	0
	.word	0
	.word	0
	.word	0
	.word	0
	.word	0
	.word	0
	.word	0
	.word	0
	.word	0
	.word	0
	.word	0
	.word	0
	.space	248
	.word	0
	.space	4
	.word	0
	.space	20
	.word	0
	.word	0
	.space	12
	.space	8
	.word	0
	.word	0
	.word	0
	.word	0
	.word	0
	.word	0
	.space	4
	.word	init_fs
	.word	init_files
	.word	init_nsproxy
	.word	init_signals
	.word	init_sighand
	.word	0
	.space	12
	.space	32
	.word	init_task+988
	.word	init_task+988
	.word	0
	.space	12
	.space	52
	.word	0
	.space	44
	.word	0
	.space	12
	.space	12
	.space	4
	.word	50000
	.space	12
	.globl	init_thread_union
	.section	.data.init_task,"aw",@progbits
	.align	14
	.type	init_thread_union, @object
	.size	init_thread_union, 16384
init_thread_union:
	.word	init_task
	.word	default_exec_domain
	.word	1048576
	.space	4
	.word	0
	.word	1
	.word	0
	.space	4
	.word	do_no_restart_syscall
	.space	28
	.space	8
	.space	16312
	.section	__ksymtab
	.align	2
	.type	__ksymtab_init_mm, @object
	.size	__ksymtab_init_mm, 8
__ksymtab_init_mm:
	.word	init_mm
	.word	__kstrtab_init_mm
	.globl	init_mm
	.data
	.align	2
	.type	init_mm, @object
	.size	init_mm, 356
init_mm:
	.space	4
	.word	0
	.space	28
	.word	swapper_pg_dir
	.word	2
	.word	1
	.space	4
	.word	0
	.word	init_mm+56
	.word	init_mm+56
	.word	init_mm+64
	.word	init_mm+64
	.space	244
	.word	1
	.space	36
	.section	__ksymtab_strings,"a",@progbits
	.type	__kstrtab_init_task, @object
	.size	__kstrtab_init_task, 10
__kstrtab_init_task:
	.ascii	"init_task\000"
	.data
	.align	2
	.type	init_fs, @object
	.size	init_fs, 24
init_fs:
	.word	1
	.word	18
	.space	16
	.align	3
	.type	init_signals, @object
	.size	init_signals, 448
init_signals:
	.word	1
	.space	4
	.word	init_signals+8
	.word	init_signals+8
	.space	4
	.word	init_signals+20
	.word	init_signals+20
	.word	0
	.space	12
	.space	20
	.word	init_signals+64
	.word	init_signals+64
	.space	112
	.word	init_signals+184
	.word	init_signals+184
	.word	init_signals+192
	.word	init_signals+192
	.word	init_signals+200
	.word	init_signals+200
	.space	84
	.word	2147483647
	.word	2147483647
	.word	2147483647
	.word	2147483647
	.word	2147483647
	.word	2147483647
	.word	8388608
	.word	2147483647
	.word	0
	.word	2147483647
	.word	1024
	.word	1024
	.word	2147483647
	.word	2147483647
	.word	2147483647
	.word	2147483647
	.word	0
	.word	0
	.word	65536
	.word	65536
	.word	2147483647
	.word	2147483647
	.word	0
	.word	0
	.word	819200
	.word	819200
	.word	0
	.word	0
	.word	0
	.word	0
	.word	2147483647
	.word	2147483647
	.space	28
	.align	2
	.type	init_sighand, @object
	.size	init_sighand, 3084
init_sighand:
	.word	1
	.space	4
	.word	0
	.space	16
	.space	3048
	.word	init_sighand+3076
	.word	init_sighand+3076
	.section	__ksymtab_strings
	.type	__kstrtab_init_mm, @object
	.size	__kstrtab_init_mm, 8
__kstrtab_init_mm:
	.ascii	"init_mm\000"
	.ident	"GCC: (Buildroot 2011.08) 4.6.1"
