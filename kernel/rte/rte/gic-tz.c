// SPDX-License-Identifier: GPL-2.0+
#include "rte_gic.h"

#include <linux/kernel.h>
#include <linux/module.h>

void __iomem *avm_gic_fiq_dist_base(void)
{
	return 0;
}

void __iomem *avm_gic_fiq_cpu_base(void)
{
	return 0;
}
