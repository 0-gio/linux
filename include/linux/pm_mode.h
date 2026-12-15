// SPDX-License-Identifier: GPL-2.0-only
/*
 *  linux/include/linux/pm_mode.h
 *
 *  Ray Liu <ray.liu@airoha.com>
 */

#ifndef PM_MODE_H
#define PM_MODE_H

enum ARHT_PM_MODE_SELECT {
	ARHT_PM_NORMAL_MODE,
	ARHT_PM_ERP_MODE,
	ARHT_PM_BATTERY_MODE,
	/* insert new mode if needed */
	ARHT_PM_MODE_NUM,
};

enum ARHT_PM_NORMAL_MODE_SELECT {
	ARHT_PM_NORMAL_MODE_ECO,
	ARHT_PM_NORMAL_MODE_PERFORMANCE,
	/* insert new mode if needed */
	ARHT_PM_NORMAL_MODE_NUM,
};

enum ARHT_PM_MODULE {
	ARHT_PM_MODULE_CPU_VOLT,
	ARHT_PM_MODULE_CPU_FREQ,
	ARHT_PM_MODULE_NPU,
	ARHT_PM_MODULE_FE2X,
	ARHT_PM_MODULE_BUS,
	ARHT_PM_MODULE_EMI,
	ARHT_PM_MODULE_SOE,
	ARHT_PM_MODULE_TOD,
	ARHT_PM_MODULE_AES,
	ARHT_PM_MODULE_GSW2X,
	ARHT_PM_MODULE_DDR3,
	ARHT_PM_MODULE_DDR4,
	/* insert new module if needed */
	ARHT_PM_MODULE_NUM,
};

extern unsigned int get_cpufreq_mode(void);
extern unsigned int get_cpufreq_normal_mode(void);

#endif // PM_MODE_H
