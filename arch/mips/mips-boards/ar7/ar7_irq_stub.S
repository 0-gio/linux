#include <linux/config.h>
#include <linux/init.h>
#include <linux/threads.h>

#include <asm/asm.h>
#include <asm/regdef.h>
#include <asm/page.h>
#include <asm/mipsregs.h>
#include <asm/stackframe.h>

    .macro ar7_irq_stub name
    .global ar7_handle_\name
ar7_handle_\name:
    lw  	v0, 4(sp)
    addiu	sp, sp, 8
    j       handle_\name
    nop
    .endm

    .text
	.align	5
    ar7_irq_stub mcheck
    ar7_irq_stub watch
    ar7_irq_stub mdmx
    ar7_irq_stub fpe
    ar7_irq_stub tr
    ar7_irq_stub ov
    ar7_irq_stub cpu
    ar7_irq_stub ri
    ar7_irq_stub bp
    ar7_irq_stub sys
    ar7_irq_stub dbe
    ar7_irq_stub ibe
    ar7_irq_stub ades
    ar7_irq_stub adel
    ar7_irq_stub tlbs
    ar7_irq_stub tlbl
    ar7_irq_stub tlbm
    ar7_irq_stub reserved

