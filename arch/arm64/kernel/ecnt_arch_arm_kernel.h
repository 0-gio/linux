// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */
#ifndef _LINUX_ECNT_ARCH_ARM_KERNEL_H
#define _LINUX_ECNT_ARCH_ARM_KERNEL_H

#include <linux/smp.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/percpu.h>
#include <linux/spinlock.h>
#include <asm/ptrace.h>
#include <linux/io.h>
#include <linux/sched.h>
#include <linux/gpio.h>
#include <linux/gpio/consumer.h>
#include <linux/gpio/driver.h>

void ecnt_reset_btn_dumpstack_hook(int cpu, struct pt_regs *regs);

#endif
