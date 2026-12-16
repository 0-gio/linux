/*
 *  linux/arch/rlx/rlxocp/time.c
 *
 *  Copyright (C) 1999 Harald Koerfgen
 *  Copyright (C) 2000 Pavel Machek (pavel@suse.cz)
 *  Copyright (C) 2001 Steven J. Hill (sjhill@realitydiluted.com)
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 2 as
 * published by the Free Software Foundation.
 *
 *  Time handling functinos for Philips Nino.
 */
#include <linux/errno.h>
#include <linux/init.h>
#include <linux/sched.h>
#include <linux/kernel.h>
#include <linux/param.h>
#include <linux/string.h>
#include <linux/mm.h>
#include <linux/interrupt.h>
#include <linux/timex.h>
#include <linux/delay.h>
#include <asm/time.h>

#include  "bspchip.h"

extern unsigned int SOC_ID;
extern int ext_clockevent_init(void);
void __init plat_time_init(void)
{
	printk("SOC_ID = 0x%x\n", SOC_ID);
	{
		/* Clear Timer IP status */
		if (REG32(BSP_TC0INT) & BSP_TCIP) {
			REG32(BSP_TC0INT) |= (BSP_TCIP);
		}
	
		/* disable timer */
		REG32(BSP_TC0CTL) = 0x0; /* disable timer before setting CDBR */
	
		/* initialize timer registers */
		REG32(BSP_TC0CTL) |= (BSP_DIVISOR) << 0;
		REG32(BSP_TC0DATA) = ( (BSP_MHZ)*((BSP_DIVISOR)/HZ)) << 0;
	}
	ext_clockevent_init();

	{
		/* enable timer */
		REG32(BSP_TC0CTL) |= BSP_TCEN | BSP_TCMODE_TIMER;
		REG32(BSP_TC0INT) |= BSP_TCIE;
	}


}