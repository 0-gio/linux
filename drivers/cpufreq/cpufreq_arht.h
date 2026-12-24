/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * Header file for CPUFreq arht governor and related code.
 *
 * Author: Ray Liu <ray.liu@airoha.com>
 */

#include "cpufreq_governor.h"

enum cpu_freq_direction {
	CPU_FREQ_DIR_L,
	CPU_FREQ_DIR_H,
};

enum module_detection {
	DETECT_MODULE_CPU,
	DETECT_MODULE_TRAFFIC,
	DETECT_MODULE_THERMAL,
	DETECT_MODULE_NUM,
};

enum { ARHT_NORMAL_SAMPLE,
       ARHT_SUB_SAMPLE };

struct arht_policy_dbs_info {
	struct policy_dbs_info policy_dbs;
};

static inline struct arht_policy_dbs_info *to_dbs_info(struct policy_dbs_info *policy_dbs)
{
	return container_of(policy_dbs, struct arht_policy_dbs_info, policy_dbs);
}

struct arht_dbs_tuners {
	unsigned int select_mode;
	unsigned int normal_mode_status;
	int cpu_threshold;
	int traffic_threshold;
	int temperature_threshold;
	unsigned int mode_switch_protect;
};
