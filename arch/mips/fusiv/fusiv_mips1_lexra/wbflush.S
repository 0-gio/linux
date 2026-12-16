#include <linux/autoconf.h>

#include <asm/asm.h>
#include <asm/errno.h>
#include <asm/fpregdef.h>
#include <asm/mipsregs.h>
#include <asm/asm-offsets.h>
#include <asm/regdef.h>
#include <asm/addrspace.h>

        .text
        .align 4
        .set    mips1
	LEAF(lx4189_wbflush)
	la	v0, KSEG1
	lw	v0, 0(v0)
	jr	ra
	END(lx4189_wbflush)
