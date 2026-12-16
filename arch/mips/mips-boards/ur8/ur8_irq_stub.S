#include <linux/config.h>
#include <linux/init.h>
#include <linux/threads.h>

#include <asm/asm.h>
#include <asm/regdef.h>
#include <asm/page.h>
#include <asm/mipsregs.h>
#include <asm/stackframe.h>

    .macro ur8_irq_stub name
    .global ur8_handle_\name
ur8_handle_\name:
    lw  	v0, 4(sp)
    addiu	sp, sp, 8
    j       handle_\name
    nop
    .endm

    .text
	.align	5
    ur8_irq_stub mcheck
    ur8_irq_stub watch
    ur8_irq_stub mdmx
    ur8_irq_stub fpe
    ur8_irq_stub tr
    ur8_irq_stub ov
    ur8_irq_stub cpu
    ur8_irq_stub ri
    ur8_irq_stub bp
    ur8_irq_stub sys
    ur8_irq_stub dbe
    ur8_irq_stub ibe
    ur8_irq_stub ades
    ur8_irq_stub adel
    ur8_irq_stub tlbs
    ur8_irq_stub tlbl
    ur8_irq_stub tlbm
    ur8_irq_stub reserved

