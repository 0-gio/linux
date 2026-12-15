// SPDX-License-Identifier: GPL-2.0
// Copyright (C) 2025 AVM GmbH
#define pr_fmt(fmt) "sdei: backtrace: " fmt

#include <linux/arm_sdei.h>
#include <linux/sched/debug.h>
#include <linux/nmi.h>

#include <asm/smp.h>

#define SDEI_EVENT_0 0

static int sdei_backtrace_handler(u32 event, struct pt_regs *regs, void *arg)
{
	pr_info("cpu %d received backtrace request\n", smp_processor_id());
	nmi_cpu_backtrace(regs);

	return 0;
}

static void sdei_backtrace_signal(cpumask_t *mask)
{
	int cpu;

	for_each_cpu(cpu, mask) {
		if (sdei_event_signal(SDEI_EVENT_0, cpu))
			pr_warn("failed to signal cpu %d\n", cpu);
	}
}

void sdei_backtrace_probe(void)
{
	if (sdei_event_register(SDEI_EVENT_0, sdei_backtrace_handler, NULL)) {
		pr_err("failed to register event 0\n");
		return;
	}

	if (sdei_event_enable(SDEI_EVENT_0)) {
		pr_err("failed to enable event 0\n");
		return;
	}

	pr_info("registered event handler\n");
	__smp_backtrace = sdei_backtrace_signal;
}
