// SPDX-License-Identifier: GPL-2.0-only
// Copyright (c) 2025 AVM GmbH <fritzbox_info@avm.de>

#include <linux/cpumask.h>
#include <linux/errno.h>

#include <avm/rte/rte.h>
#include <linux/export.h>

int rte_request_interrupt(int irq, const struct cpumask *mask,
			  irq_handler_t handler, const char *name,
			  void *dev_id)
{
	int ret, flags;

	if (!system_uses_irq_prio_masking()) {
		pr_warn("[RTE] Pseudo NMI is not configured!");
		return -EINVAL;
	}

	flags = IRQF_PERCPU | IRQF_NO_AUTOEN;

	ret = request_nmi(irq, handler, flags, name, dev_id);
	if (ret)
		return ret;

	irq_set_affinity(irq, mask);
	enable_nmi(irq);

	return 0;
}
EXPORT_SYMBOL(rte_request_interrupt);

int rte_free_interrupt(int irq, void *dev_id)
{
	return free_nmi(irq, dev_id) == NULL ? -EINVAL : 0;
}
EXPORT_SYMBOL(rte_free_interrupt);
