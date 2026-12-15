/*
 *  linux/arch/arm/kernel/gprof.S
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 2 as
 * published by the Free Software Foundation.
 *
 *  Kernel startup code for all 32-bit CPUs
 */
#include <linux/linkage.h>
#include <linux/init.h>

#include <asm/assembler.h>
#include <asm/domain.h>
#include <asm/ptrace.h>
#include <asm/asm-offsets.h>
#include <asm/memory.h>
#include <asm/thread_info.h>
#include <asm/system.h>

	.section ".text"
    .globl __gnu_mcount_nc
ENTRY(__gnu_mcount_nc)
    mov ip, lr
    pop { lr }
    bx ip
ENDPROC(__gnu_mcount_nc)
