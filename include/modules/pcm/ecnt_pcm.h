/* SPDX-License-Identifier: GPL-2.0-only */

#ifndef __ECNT_PCM_H__
#define __ECNT_PCM_H__

#include <linux/types.h>

/**
 * function exported for pcmlink (avm)
 */
extern void __iomem *get_pcm_base(phys_addr_t *phys_base);
extern int get_pcm_irq(void);

#endif
