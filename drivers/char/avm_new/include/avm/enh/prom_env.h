/* SPDX-License-Identifier: GPL-2.0-only */

#ifndef __LINUX_AVM_NEW_ENH_PROM_ENV_H
#define __LINUX_AVM_NEW_ENH_PROM_ENV_H

#include <linux/kernel.h>

#if IS_ENABLED(CONFIG_AVM_PROM_ENV_SAMMEL) || IS_ENABLED(CONFIG_AVM_PROM_ENVIRONMENT)
extern const char *prom_getenv(const char *envname);
#else
#pragma message "AVM PROM environment support is NOT enabled!"
static inline const char *prom_getenv(const char *envname)
{
	return NULL;
}
#endif

#endif /* __LINUX_AVM_ENH_PROM_ENV_H */
