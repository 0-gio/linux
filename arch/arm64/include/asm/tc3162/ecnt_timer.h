// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */

#ifndef _ECNT_TIMER_H_
#define _ECNT_TIMER_H_

#define TIMER_ENABLE 1
#define TIMER_DISABLE 0
#define TIMER_TOGGLEMODE 1
#define TIMER_INTERVALMODE 0
#define TIMER_TICKENABLE 1
#define TIMER_TICKDISABLE 0
#define TIMER_WDENABLE 1
#define TIMER_WDDISABLE 0
#define TIMER_HALTENABLE 1
#define TIMER_HALTDISABLE 0

#define TIMERTICKS_1MS 1
#define TIMERTICKS_10MS 10 // set timer ticks as 10 ms
#define TIMERTICKS_100MS 100
#define TIMERTICKS_1S 1000
#define TIMERTICKS_10S 10000

#define ENABLE 1
#define DISABLE 0

#if IS_ENABLED(CONFIG_TCSUPPORT_CPU_AN7583) || IS_ENABLED(CONFIG_TCSUPPORT_CPU_AN7552)
#define NUM_TIMERS (8)
#define NUM_WDOGS (4)
#else
#define NUM_TIMERS (4)
#define NUM_WDOGS (1)
#endif

#include <linux/types.h>
#include <asm/tc3162/tc3162.h>

extern void wdog_kick(void);
int ecnt_timer_register_callback(void (*cb)(struct pt_regs *), void *data);
void set_wdogTimer_threshold(u32 val);
void timerSet(uint32 timer_no, uint32 timerTime, uint32 enable, uint8 timer_halt);
void timer_WatchDogConfigure(uint8 tick_enable, uint8 watchdog_enable);

#if IS_ENABLED(CONFIG_TCSUPPORT_CPU_AN7583) || IS_ENABLED(CONFIG_TCSUPPORT_CPU_AN7552)
#include <linux/interrupt.h>

extern int arht_timer_request_irq(int tmr_no, irq_handler_t handler);
extern void arht_timer_free_irq(int tmr_no);
extern int arht_timer_intr_sts_check(int tmr_no);
extern int arht_timer_intr_sts_clear(int tmr_no);
extern int arht_irq_to_tmrNo(int irq, void *dev_id);
extern int is_arht_timer_en(int tmr_no);
extern void arht_timer_en_set(int tmr_no, int tmr_en);
extern void arht_wdog_en_set(int wdog_no, int wdog_en);
extern unsigned int arht_msec_to_ticks(unsigned int msec, unsigned int clk_freq /*MHz*/);
extern void arht_timer_load_ms_set(int tmr_no, unsigned int msec);
extern void arht_wdog_thsld_ms_set(int wdog_no, unsigned int msec);
extern void arht_wdog_reload(int wdog_no);
#endif

#endif /* _ECNT_TIMER_H_ */
