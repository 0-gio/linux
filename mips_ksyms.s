	.file	1 "mips_ksyms.c"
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
	.type	__ksymtab_invalid_pte_table, @object
	.size	__ksymtab_invalid_pte_table, 8
__ksymtab_invalid_pte_table:
	.word	invalid_pte_table
	.word	__kstrtab_invalid_pte_table
	.align	2
	.type	__ksymtab___csum_partial_copy_user, @object
	.size	__ksymtab___csum_partial_copy_user, 8
__ksymtab___csum_partial_copy_user:
	.word	__csum_partial_copy_user
	.word	__kstrtab___csum_partial_copy_user
	.align	2
	.type	__ksymtab_csum_partial_copy_nocheck, @object
	.size	__ksymtab_csum_partial_copy_nocheck, 8
__ksymtab_csum_partial_copy_nocheck:
	.word	csum_partial_copy_nocheck
	.word	__kstrtab_csum_partial_copy_nocheck
	.align	2
	.type	__ksymtab_csum_partial, @object
	.size	__ksymtab_csum_partial, 8
__ksymtab_csum_partial:
	.word	csum_partial
	.word	__kstrtab_csum_partial
	.align	2
	.type	__ksymtab___strnlen_user_asm, @object
	.size	__ksymtab___strnlen_user_asm, 8
__ksymtab___strnlen_user_asm:
	.word	__strnlen_user_asm
	.word	__kstrtab___strnlen_user_asm
	.align	2
	.type	__ksymtab___strnlen_user_nocheck_asm, @object
	.size	__ksymtab___strnlen_user_nocheck_asm, 8
__ksymtab___strnlen_user_nocheck_asm:
	.word	__strnlen_user_nocheck_asm
	.word	__kstrtab___strnlen_user_nocheck_asm
	.align	2
	.type	__ksymtab___strlen_user_asm, @object
	.size	__ksymtab___strlen_user_asm, 8
__ksymtab___strlen_user_asm:
	.word	__strlen_user_asm
	.word	__kstrtab___strlen_user_asm
	.align	2
	.type	__ksymtab___strlen_user_nocheck_asm, @object
	.size	__ksymtab___strlen_user_nocheck_asm, 8
__ksymtab___strlen_user_nocheck_asm:
	.word	__strlen_user_nocheck_asm
	.word	__kstrtab___strlen_user_nocheck_asm
	.align	2
	.type	__ksymtab___strncpy_from_user_asm, @object
	.size	__ksymtab___strncpy_from_user_asm, 8
__ksymtab___strncpy_from_user_asm:
	.word	__strncpy_from_user_asm
	.word	__kstrtab___strncpy_from_user_asm
	.align	2
	.type	__ksymtab___strncpy_from_user_nocheck_asm, @object
	.size	__ksymtab___strncpy_from_user_nocheck_asm, 8
__ksymtab___strncpy_from_user_nocheck_asm:
	.word	__strncpy_from_user_nocheck_asm
	.word	__kstrtab___strncpy_from_user_nocheck_asm
	.align	2
	.type	__ksymtab___bzero, @object
	.size	__ksymtab___bzero, 8
__ksymtab___bzero:
	.word	__bzero
	.word	__kstrtab___bzero
	.align	2
	.type	__ksymtab___copy_user_inatomic, @object
	.size	__ksymtab___copy_user_inatomic, 8
__ksymtab___copy_user_inatomic:
	.word	__copy_user_inatomic
	.word	__kstrtab___copy_user_inatomic
	.align	2
	.type	__ksymtab___copy_user, @object
	.size	__ksymtab___copy_user, 8
__ksymtab___copy_user:
	.word	__copy_user
	.word	__kstrtab___copy_user
	.align	2
	.type	__ksymtab_kernel_thread, @object
	.size	__ksymtab_kernel_thread, 8
__ksymtab_kernel_thread:
	.word	kernel_thread
	.word	__kstrtab_kernel_thread
	.align	2
	.type	__ksymtab_memmove, @object
	.size	__ksymtab_memmove, 8
__ksymtab_memmove:
	.word	memmove
	.word	__kstrtab_memmove
	.align	2
	.type	__ksymtab_memcpy, @object
	.size	__ksymtab_memcpy, 8
__ksymtab_memcpy:
	.word	memcpy
	.word	__kstrtab_memcpy
	.align	2
	.type	__ksymtab_memset, @object
	.size	__ksymtab_memset, 8
__ksymtab_memset:
	.word	memset
	.word	__kstrtab_memset
	.section	__ksymtab_strings,"a",@progbits
	.type	__kstrtab_invalid_pte_table, @object
	.size	__kstrtab_invalid_pte_table, 18
__kstrtab_invalid_pte_table:
	.ascii	"invalid_pte_table\000"
	.type	__kstrtab___csum_partial_copy_user, @object
	.size	__kstrtab___csum_partial_copy_user, 25
__kstrtab___csum_partial_copy_user:
	.ascii	"__csum_partial_copy_user\000"
	.type	__kstrtab_csum_partial_copy_nocheck, @object
	.size	__kstrtab_csum_partial_copy_nocheck, 26
__kstrtab_csum_partial_copy_nocheck:
	.ascii	"csum_partial_copy_nocheck\000"
	.type	__kstrtab_csum_partial, @object
	.size	__kstrtab_csum_partial, 13
__kstrtab_csum_partial:
	.ascii	"csum_partial\000"
	.type	__kstrtab___strnlen_user_asm, @object
	.size	__kstrtab___strnlen_user_asm, 19
__kstrtab___strnlen_user_asm:
	.ascii	"__strnlen_user_asm\000"
	.type	__kstrtab___strnlen_user_nocheck_asm, @object
	.size	__kstrtab___strnlen_user_nocheck_asm, 27
__kstrtab___strnlen_user_nocheck_asm:
	.ascii	"__strnlen_user_nocheck_asm\000"
	.type	__kstrtab___strlen_user_asm, @object
	.size	__kstrtab___strlen_user_asm, 18
__kstrtab___strlen_user_asm:
	.ascii	"__strlen_user_asm\000"
	.type	__kstrtab___strlen_user_nocheck_asm, @object
	.size	__kstrtab___strlen_user_nocheck_asm, 26
__kstrtab___strlen_user_nocheck_asm:
	.ascii	"__strlen_user_nocheck_asm\000"
	.type	__kstrtab___strncpy_from_user_asm, @object
	.size	__kstrtab___strncpy_from_user_asm, 24
__kstrtab___strncpy_from_user_asm:
	.ascii	"__strncpy_from_user_asm\000"
	.type	__kstrtab___strncpy_from_user_nocheck_asm, @object
	.size	__kstrtab___strncpy_from_user_nocheck_asm, 32
__kstrtab___strncpy_from_user_nocheck_asm:
	.ascii	"__strncpy_from_user_nocheck_asm\000"
	.type	__kstrtab___bzero, @object
	.size	__kstrtab___bzero, 8
__kstrtab___bzero:
	.ascii	"__bzero\000"
	.type	__kstrtab___copy_user_inatomic, @object
	.size	__kstrtab___copy_user_inatomic, 21
__kstrtab___copy_user_inatomic:
	.ascii	"__copy_user_inatomic\000"
	.type	__kstrtab___copy_user, @object
	.size	__kstrtab___copy_user, 12
__kstrtab___copy_user:
	.ascii	"__copy_user\000"
	.type	__kstrtab_kernel_thread, @object
	.size	__kstrtab_kernel_thread, 14
__kstrtab_kernel_thread:
	.ascii	"kernel_thread\000"
	.type	__kstrtab_memmove, @object
	.size	__kstrtab_memmove, 8
__kstrtab_memmove:
	.ascii	"memmove\000"
	.type	__kstrtab_memcpy, @object
	.size	__kstrtab_memcpy, 7
__kstrtab_memcpy:
	.ascii	"memcpy\000"
	.type	__kstrtab_memset, @object
	.size	__kstrtab_memset, 7
__kstrtab_memset:
	.ascii	"memset\000"
	.ident	"GCC: (Buildroot 2011.08) 4.6.1"
