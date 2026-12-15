/*
 * Realtek Semiconductor Corp.
 */
#ifndef __BSPINIT_H_
#define __BSPINIT_H_

.macro  kernel_entry_setup
        .set    push
        .set    noreorder

	#--- initialize and start COP3
    mfc0	$8,$12
    nop
    or		$8,0x80000000
    mtc0	$8,$12
    nop
    nop
        
        
        # IRAM off
	mtc0	$0, $20 # CCTL
	nop
	nop
	li		$8,0x00000020 
	mtc0	$8, $20
	nop
	nop

	
    # DRAM off
	mtc0	$0, $20 # CCTL
	nop
	nop
	li		$8,0x00000800 
	mtc0	$8, $20
	nop
	nop	

#ifdef CONFIG_CPU_RLX5281
        # IRAM1 off
	mtc0	$0, $20, 1 # CCTL
	nop
	nop
	li		$8,0x00000020 
	mtc0	$8, $20, 1
	nop
	nop

	
        # DRAM1 off
	mtc0	$0, $20, 1 # CCTL
	nop
	nop
	li		$8,0x00000800 
	mtc0	$8, $20, 1
	nop
	nop	
#endif
	

	#--- invalidate the icache and dcache with a 0->1 transition
	mtc0	$0, $20 # CCTL
	nop
	nop
	li		$8,0x00000003 # Invalid ICACHE and DCACHE
	mtc0	$8, $20
	nop
	nop
	
# Enable RX5281's NBLOn(bit 28)+LUBOn(bit 26)
	mtc0	$0, $20 # CCTL
	nop
	sync
	nop
	li		$8,0x14000000  # Enable NBLOn(bit 28)+LUBOn(bit 26)
	mtc0	$8, $20
	nop
	nop
	nop
	sync
	nop
	nop
	
	
	.set	pop
.endm

.macro  smp_slave_setup
.endm

#endif
