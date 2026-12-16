// SPDX-License-Identifier: GPL-2.0-only
#ifndef __BCM_PCMLINK_HAL_H__
#define __BCM_PCMLINK_HAL_H__

#include <linux/types.h>

extern int get_iudma_irq_number(void);
extern void __iomem *get_pcm_base(phys_addr_t *);
extern void __iomem *get_apm_base(phys_addr_t *);
extern void __iomem *get_iudma_base(phys_addr_t *);

#endif
