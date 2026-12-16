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

#ifdef CONFIG_CEVT_EXT
extern int ext_clockevent_init(int);
#endif

#ifdef CONFIG_RTL_TIMER_ADJUSTMENT
#include <rtl_types.h>
#include <rtl865xc_asicregs.h>

void rtl865x_setupTimer1(void)
{
	WRITE_MEM32( TCCNR, READ_MEM32(TCCNR) & ~TC1EN );/* Disable timer1 */
	WRITE_MEM32( TC1DATA, 0xffffff00);	
	WRITE_MEM32( TCCNR, ( READ_MEM32(TCCNR) | TC1EN ) | TC1MODE_TIMER );/* Enable timer1 - timer mode */
	WRITE_MEM32( TCIR, READ_MEM32(TCIR) & ~TC1IE ); /* Disable timer1 interrupt */
}
#endif

#if defined(CONFIG_RTL8685S) && defined(CONFIG_RTK_VOIP_RTL8685G_HIGH_RESOLUTION_TIMER)
void rtl865x_setupVoIP5msTimer(void)
{

	REG32(BSP_TC5CNR) |= (BSP_TC5EN|BSP_TC5MODE_TIMER);
	REG32(BSP_TC5CNR) |= 0x3e8; // N = 1000,  Base clock = System_clock /N.  Base clock = 200KHz = 5 us/times
	REG32(BSP_TC5DATA) |= 0x3e8; // trigger : 5us * 1000 = 5 ms/ times
	
	REG32(BSP_TC5IR) |= (BSP_TC5IE|BSP_TC5IP); 

}
#endif

void inline bsp_timer_ack(void)
{
#ifdef RTL8685_NEWTIMER
	REG32(BSP_TC0IR) |= BSP_TC0IP;
#else /*RTL8685_NEWTIMER*/
	REG32(BSP_TCIR) |= BSP_TC0IP;
#endif /*RTL8685_NEWTIMER*/
}

void __init bsp_timer_init(void)
{
#ifdef RTL8685_NEWTIMER
	/* Clear Timer IP status */
	if (REG32(BSP_TC0IR) & BSP_TC0IP)
		REG32(BSP_TC0IR) |= BSP_TC0IP;
	
	/* disable timer */
	REG32(BSP_TC0CNR) = 0; /* disable timer before setting CDBR */
	
	/* initialize timer registers */
	REG32(BSP_TC0CNR)=(BSP_DIVISOR) << BSP_TC0DIVF_OFFSET;
	REG32(BSP_TC0DATA) = ( (BSP_MHZ)*((BSP_DIVISOR)/HZ)) << BSP_TC0D_OFFSET;

	
#ifdef CONFIG_RTL_TIMER_ADJUSTMENT
	rtl865x_setupTimer1();
#endif
#if defined(CONFIG_RTL8685S) && defined(CONFIG_RTK_VOIP_RTL8685G_HIGH_RESOLUTION_TIMER)
	rtl865x_setupVoIP5msTimer();
#endif   
#if defined(CONFIG_RTL_WTDOG)
#ifdef CONFIG_RTK_VOIP
	{
		extern void bsp_enable_watchdog( void );
		bsp_enable_watchdog();
	}
#else
	REG32(BSP_WDTCTRLR) = WDT_E|WDT_CTRL_DEF;
#endif
#endif
	
	/* hook up timer interrupt handler */
	ext_clockevent_init(BSP_TC0_IRQ);
	
	/* enable timer */
	REG32(BSP_TC0CNR) |= BSP_TC0EN | BSP_TC0MODE_TIMER;
	REG32(BSP_TC0IR) = BSP_TC0IE;
#else /*RTL8685_NEWTIMER*/
	/* Clear Timer IP status */
	if (REG32(BSP_TCIR) & BSP_TC0IP)
		REG32(BSP_TCIR) |= BSP_TC0IP;
	
	/* disable timer */
	REG32(BSP_TCCNR) = 0; /* disable timer before setting CDBR */
	
	/* initialize timer registers */
	REG32(BSP_CDBR)=(BSP_DIVISOR) << BSP_DIVF_OFFSET;
	REG32(BSP_TC0DATA) = ( (BSP_MHZ)*((BSP_DIVISOR)/HZ)) << BSP_TCD_OFFSET;

	
#ifdef CONFIG_RTL_TIMER_ADJUSTMENT
	rtl865x_setupTimer1();
#endif   
#if defined(CONFIG_RTL_WTDOG)
#ifdef CONFIG_RTK_VOIP
	{
		extern void bsp_enable_watchdog( void );
		bsp_enable_watchdog();
	}
#else
	REG32(BSP_WDTCNR) = 0x00600000;
#endif
#endif
	
	/* hook up timer interrupt handler */
	ext_clockevent_init(BSP_TC0_IRQ);
	
	/* enable timer */
	REG32(BSP_TCCNR) = BSP_TC0EN | BSP_TC0MODE_TIMER;
	REG32(BSP_TCIR) = BSP_TC0IE;
#endif  /*RTL8685_NEWTIMER*/
}
#ifdef CONFIG_RTL_TIMER2
void inline bsp_timer_ack_2(void)
{
#ifdef RTL8685_NEWTIMER
    REG32(BSP_TC1IR) |= BSP_TC1IP;
#else  /*RTL8685_NEWTIMER*/
    REG32(BSP_TCIR) |= BSP_TC1IP;
#endif  /*RTL8685_NEWTIMER*/
}

void __init rlx_setup_timer2(void) {
#ifdef RTL8685_NEWTIMER
	if (REG32(BSP_TC1IR) & BSP_TC1IP)
		REG32(BSP_TC1IR) |= BSP_TC1IP;
	REG32(BSP_TC1CNR) = 0;
	REG32(BSP_TC1CNR)=(BSP_DIVISOR) << BSP_TC1DIVF_OFFSET;
	REG32(BSP_TC1DATA) = ( (BSP_MHZ)*((BSP_DIVISOR)/250)) << BSP_TC1D_OFFSET;
	rlx_clockevent_init_2(BSP_TC1_IRQ);
	REG32(BSP_TC1CNR) |= BSP_TC1EN | BSP_TC1MODE_TIMER;
	REG32(BSP_TC1IR) = BSP_TC1IE;
#else /*RTL8685_NEWTIMER*/
	if (REG32(BSP_TCIR) & BSP_TC1IP)
		REG32(BSP_TCIR) |= BSP_TC1IP;
	REG32(BSP_TC1DATA) = ( (BSP_MHZ)*((BSP_DIVISOR)/250)) << BSP_TCD_OFFSET;
	rlx_clockevent_init_2(BSP_TC1_IRQ);

	REG32(BSP_TCCNR) = REG32(BSP_TCCNR) | BSP_TC1EN | BSP_TC1MODE_TIMER;
	REG32(BSP_TCIR) = REG32(BSP_TCIR) | BSP_TC1IE;
#endif /*RTL8685_NEWTIMER*/
}
#endif

#ifdef CONFIG_RTK_VOIP
void timer1_enable(void)
{
	printk( "timer1_enable not implement!!\n" );
}

void timer1_disable(void)
{
	printk( "timer1_disable not implement!!\n" );
}

#ifdef CONFIG_RTL_WTDOG
int bBspWatchdog = 0;

void bsp_enable_watchdog( void )
{
	bBspWatchdog = 1;
#ifdef RTL8685_NEWTIMER
	*(volatile unsigned long *)(BSP_WDTCTRLR)=WDT_E|WDT_CTRL_DEF;
#else /*RTL8685_NEWTIMER*/
	*(volatile unsigned long *)(0xb800311C)=0x00600000;
#endif /*RTL8685_NEWTIMER*/
}

void bsp_disable_watchdog( void )
{
#ifdef RTL8685_NEWTIMER
	*(volatile unsigned long *)(BSP_WDTCTRLR)=WDT_CTRL_DEF;
#else /*RTL8685_NEWTIMER*/
	*(volatile unsigned long *)(0xb800311C)=0xA5600000;
#endif /*RTL8685_NEWTIMER*/
	bBspWatchdog = 0;
}
#endif // CONFIG_RTL_WTDOG

#endif  // CONFIG_RTK_VOIP
