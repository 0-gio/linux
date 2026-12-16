/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Copyright (c) 2017-2019 AVM GmbH <fritzbox_info@avm.de> */

#ifndef AVM_NEW_REBOOT_STATUS_PLATFORM_PUMA7X_H
#define AVM_NEW_REBOOT_STATUS_PLATFORM_PUMA7X_H

#include <linux/string.h>
#include <linux/env.h>
#include <asm/avm_enh/avm_enh.h>
#if LINUX_VERSION_CODE >= KERNEL_VERSION(4, 11, 0)
#include <linux/sched/debug.h>
#endif

#define MAILBOX_STRING_YEAR "2017"
#define EFIVAR_REBOOTSTATUS "reboot_status"


static char *arch_get_mailbox(void)
{
	static u8 mb[MAILBOX_SIZE];

	return (char *)mb;
}

#define arch_read_mailbox puma7_read_mailbox
static int puma7_read_mailbox(char *mbox, size_t size)
{
	char *static_mbox;
	int mblen;

	if (size > MAILBOX_SIZE)
		size = MAILBOX_SIZE;

	mblen = avm_efivar_get_one(EFIVAR_REBOOTSTATUS, mbox, size);
	if (mblen < 0)
		return mblen;
	if (mblen > size)
		return -ERANGE;

	static_mbox = arch_get_mailbox();
	memcpy(static_mbox, mbox, mblen);

	return 0;
}

static int arch_flush_mailbox(char *mbox, size_t len)
{
	int ret;

	ret = avm_efivar_set_one_atomic(EFIVAR_REBOOTSTATUS,
					(uint8_t *)mbox,
					len);
	if (ret != 0)
		pr_err("Error setting value for %s: %d\n",
		       EFIVAR_REBOOTSTATUS, ret);

	return ret;
}

static int arch_x86_die_notifier(struct notifier_block *self,
				 unsigned long cmd,
				 void *ptr)
{
	struct die_args *args = (struct die_args *)ptr;
	struct pt_regs *regs = args->regs;

	if (cmd != DIE_OOPS)
		return NOTIFY_DONE;

	oops_enter();

	console_verbose();
	bust_spinlocks(1);

	show_regs(regs);
	add_taint(TAINT_DIE, LOCKDEP_NOW_UNRELIABLE);
	avm_oom_show_memstat(AVM_OOM_MEMSTAT_ONCE);

	/* oops_exit triggers kmsg_dump() -> last chance to get infos
	 * for panic-log */
	oops_exit();
	panic("Fatal exception %s", in_interrupt() ? "in interrupt" : "");

	return NOTIFY_OK;
}
#define arch_die_notifier arch_x86_die_notifier
#endif

/* vim: set ts=8 sw=8 noet cino=>8\:0l1(0: */
