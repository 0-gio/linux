#include <linux/config.h>
#include <linux/init.h>
#include <linux/threads.h>

#include <asm/asm.h>
#include <asm/regdef.h>
#include <asm/page.h>
#include <asm/mipsregs.h>
#include <asm/stackframe.h>

    .macro ohio_irq_stub name
    .global ohio_handle_\name
ohio_handle_\name:
    lw  	v0, 4(sp)
    addiu	sp, sp, 8
    j       handle_\name
    nop
    .endm

    .text
	.align	5
    ohio_irq_stub mcheck
    ohio_irq_stub watch
    ohio_irq_stub mdmx
    ohio_irq_stub fpe
    ohio_irq_stub tr
    ohio_irq_stub ov
    ohio_irq_stub cpu
    ohio_irq_stub ri
    ohio_irq_stub bp
    ohio_irq_stub sys
    ohio_irq_stub dbe
    ohio_irq_stub ibe
    ohio_irq_stub ades
    ohio_irq_stub adel
    ohio_irq_stub tlbs
    ohio_irq_stub tlbl
    ohio_irq_stub tlbm
    ohio_irq_stub reserved

