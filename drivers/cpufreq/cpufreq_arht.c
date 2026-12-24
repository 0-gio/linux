// SPDX-License-Identifier: GPL-2.0-only
/*
 *  drivers/cpufreq/cpufreq_arht.c
 */

#include <linux/cpu.h>
#include <linux/cpufreq.h>
#include <linux/delay.h>
#include <linux/jiffies.h>
#include <linux/kernel.h>
#include <linux/percpu-defs.h>
#include <linux/sched.h>
#include <linux/sched/stat.h>
#include <linux/slab.h>
#include <linux/tick.h>
#include <linux/timer.h>
#include <linux/types.h>
#include <linux/ctype.h>
#include <linux/math64.h>
#include <linux/module.h>
#include <linux/sched/cpufreq.h>
#include <linux/thermal.h>
#include <linux/pm_mode.h>
#include <linux/pm_opp.h>
#include "cpufreq_governor.h"
#include "cpufreq_arht.h"

extern u32 GET_FE_GDM1_TX_OK_BYTE_CNT(void);
extern u32 GET_FE_GDM1_RX_OK_BYTE_CNT(void);
extern u32 GET_FE_GDM2_TX_OK_BYTE_CNT(void);
extern u32 GET_FE_GDM2_RX_OK_BYTE_CNT(void);
extern u32 GET_FE_GDM3_TX_OK_BYTE_CNT(void);
extern u32 GET_FE_GDM3_RX_OK_BYTE_CNT(void);
extern u32 GET_FE_GDM4_TX_OK_BYTE_CNT(void);
extern u32 GET_FE_GDM4_RX_OK_BYTE_CNT(void);
extern u32 GET_FE_CDM4_TX_OK_CNT(void);
extern u32 GET_FE_CDM4_RX_OQ1_OK_CNT(void);

static unsigned int pm_debug_mode = 0;

/* Customize part */
/* Power Mode threshold of each modules */
#define CPUFREQ_THRS_MAX_CPU 100 /* [%]    */
#define CPUFREQ_THRS_MAX_TFC 1024 /* [MB/s] */
#define CPUFREQ_THRS_MAX_TMP 300 /* [°C]   */

static int pm_threshold_profile[DETECT_MODULE_NUM][ARHT_PM_NORMAL_MODE_NUM - 1] = {
	{ 0 }, // CPU [eco < 0% < performance]
	{ 0 }, // Traffic [eco < 0MB/s < performance]
	{ 300 }, // Temperature [eco > 300°C > performance]
};

static unsigned int mode_switch_protect_time = 5; // in sec.
static unsigned int noise_cpu_load_time = 3;
/* Customize part end */
static unsigned int mode_switch_protect_count = 0;
static unsigned int noise_cpu_load_count = 0;

static unsigned int cpufreq_current_mode;
static unsigned int cpufreq_current_normal_mode;

static unsigned long prev_user_time = 0;
static unsigned long prev_nice_time = 0;
static unsigned long prev_system_time = 0;
static unsigned long prev_idle_time = 0;
static unsigned long prev_iowait_time = 0;
static unsigned long prev_irq_time = 0;
static unsigned long prev_softirq_time = 0;
static unsigned long prev_steal_time = 0;
static unsigned long prev_cpu_usage = 0;

static unsigned int GDM1_TX_OK_BYTE_CNT_PREV = 0;
static unsigned int GDM1_RX_OK_BYTE_CNT_PREV = 0;
static unsigned int GDM2_TX_OK_BYTE_CNT_PREV = 0;
static unsigned int GDM2_RX_OK_BYTE_CNT_PREV = 0;
static unsigned int GDM3_TX_OK_BYTE_CNT_PREV = 0;
static unsigned int GDM3_RX_OK_BYTE_CNT_PREV = 0;
static unsigned int GDM4_TX_OK_BYTE_CNT_PREV = 0;
static unsigned int GDM4_RX_OK_BYTE_CNT_PREV = 0;
static unsigned int CDM4_TX_OK_CNT_PREV = 0;
static unsigned int CDM4_RX_OQ1_OK_CNT_PREV = 0;

/* load detection return the load percentage */
static int cpu_load_detection(struct cpufreq_policy *policy)
{
	unsigned long user_time, nice_time, system_time, idle_time, iowait_time, irq_time, softirq_time, steal_time;
	unsigned long total_time, total_idle_time;
	unsigned long delta_user, delta_nice, delta_system, delta_idle, delta_iowait, delta_irq, delta_softirq, delta_steal;
	unsigned long delta_total, delta_total_idle;
	int cpu_usage;
	int i;

	user_time = nice_time = system_time = idle_time = iowait_time = irq_time = softirq_time = steal_time = 0;

	for_each_possible_cpu(i) {
		user_time += kcpustat_cpu(i).cpustat[CPUTIME_USER];
		nice_time += kcpustat_cpu(i).cpustat[CPUTIME_NICE];
		system_time += kcpustat_cpu(i).cpustat[CPUTIME_SYSTEM];
		idle_time += kcpustat_cpu(i).cpustat[CPUTIME_IDLE];
		iowait_time += kcpustat_cpu(i).cpustat[CPUTIME_IOWAIT];
		irq_time += kcpustat_cpu(i).cpustat[CPUTIME_IRQ];
		softirq_time += kcpustat_cpu(i).cpustat[CPUTIME_SOFTIRQ];
		steal_time += kcpustat_cpu(i).cpustat[CPUTIME_STEAL];
	}

	total_time = user_time + nice_time + system_time + idle_time + iowait_time + irq_time + softirq_time + steal_time;
	total_idle_time = idle_time + iowait_time;

	delta_user = user_time - prev_user_time;
	delta_nice = nice_time - prev_nice_time;
	delta_system = system_time - prev_system_time;
	delta_idle = idle_time - prev_idle_time;
	delta_iowait = iowait_time - prev_iowait_time;
	delta_irq = irq_time - prev_irq_time;
	delta_softirq = softirq_time - prev_softirq_time;
	delta_steal = steal_time - prev_steal_time;

	delta_total = delta_user + delta_nice + delta_system + delta_idle + delta_iowait + delta_irq + delta_softirq + delta_steal;
	delta_total_idle = delta_idle + delta_iowait;

	cpu_usage = 100 * (delta_total - delta_total_idle) / delta_total;

	prev_user_time = user_time;
	prev_nice_time = nice_time;
	prev_system_time = system_time;
	prev_idle_time = idle_time;
	prev_iowait_time = iowait_time;
	prev_irq_time = irq_time;
	prev_softirq_time = softirq_time;
	prev_steal_time = steal_time;

	if (cpu_usage > pm_threshold_profile[DETECT_MODULE_CPU][ARHT_PM_NORMAL_MODE_ECO]) {
		noise_cpu_load_count++;
		if (noise_cpu_load_count > noise_cpu_load_time) {
			prev_cpu_usage = cpu_usage;
		} else {
			cpu_usage = prev_cpu_usage; // replace current cpu_usage with prev_cpu_usage
		}
	} else {
		noise_cpu_load_count = 0;
		prev_cpu_usage = cpu_usage;
	}

	return cpu_usage;
}

static int traffic_load_detection(struct cpufreq_policy *policy)
{
	struct policy_dbs_info *policy_dbs = policy->governor_data;
	struct dbs_data *dbs_data = policy_dbs->dbs_data;
	unsigned int
		GDM1_TX_OK_BYTE_CNT_CUR,
		GDM1_RX_OK_BYTE_CNT_CUR,
		GDM2_TX_OK_BYTE_CNT_CUR, GDM2_RX_OK_BYTE_CNT_CUR,
		GDM3_TX_OK_BYTE_CNT_CUR, GDM3_RX_OK_BYTE_CNT_CUR,
		GDM4_TX_OK_BYTE_CNT_CUR, GDM4_RX_OK_BYTE_CNT_CUR,
		CDM4_TX_OK_CNT_CUR, CDM4_RX_OQ1_OK_CNT_CUR;
	unsigned int gdm1_tx_diff, gdm1_rx_diff, gdm2_tx_diff, gdm2_rx_diff, gdm3_tx_diff, gdm3_rx_diff, gdm4_tx_diff, gdm4_rx_diff, cdm4_tx_diff, cdm4_rx_diff;
	unsigned long long int max_packet_rate, result;

	GDM1_TX_OK_BYTE_CNT_CUR = GET_FE_GDM1_TX_OK_BYTE_CNT();
	GDM1_RX_OK_BYTE_CNT_CUR = GET_FE_GDM1_RX_OK_BYTE_CNT();
	GDM2_TX_OK_BYTE_CNT_CUR = GET_FE_GDM2_TX_OK_BYTE_CNT();
	GDM2_RX_OK_BYTE_CNT_CUR = GET_FE_GDM2_RX_OK_BYTE_CNT();
	GDM3_TX_OK_BYTE_CNT_CUR = GET_FE_GDM3_TX_OK_BYTE_CNT();
	GDM3_RX_OK_BYTE_CNT_CUR = GET_FE_GDM3_RX_OK_BYTE_CNT();
	GDM4_TX_OK_BYTE_CNT_CUR = GET_FE_GDM4_TX_OK_BYTE_CNT();
	GDM4_RX_OK_BYTE_CNT_CUR = GET_FE_GDM4_RX_OK_BYTE_CNT();
	CDM4_TX_OK_CNT_CUR = GET_FE_CDM4_TX_OK_CNT();
	CDM4_RX_OQ1_OK_CNT_CUR = GET_FE_CDM4_RX_OQ1_OK_CNT();

	gdm1_tx_diff = (GDM1_TX_OK_BYTE_CNT_CUR - GDM1_TX_OK_BYTE_CNT_PREV);
	gdm1_rx_diff = (GDM1_RX_OK_BYTE_CNT_CUR - GDM1_RX_OK_BYTE_CNT_PREV);
	gdm2_tx_diff = (GDM2_TX_OK_BYTE_CNT_CUR - GDM2_TX_OK_BYTE_CNT_PREV);
	gdm2_rx_diff = (GDM2_RX_OK_BYTE_CNT_CUR - GDM2_RX_OK_BYTE_CNT_PREV);
	gdm3_tx_diff = (GDM3_TX_OK_BYTE_CNT_CUR - GDM3_TX_OK_BYTE_CNT_PREV);
	gdm3_rx_diff = (GDM3_RX_OK_BYTE_CNT_CUR - GDM3_RX_OK_BYTE_CNT_PREV);
	gdm4_tx_diff = (GDM4_TX_OK_BYTE_CNT_CUR - GDM4_TX_OK_BYTE_CNT_PREV);
	gdm4_rx_diff = (GDM4_RX_OK_BYTE_CNT_CUR - GDM4_RX_OK_BYTE_CNT_PREV);
	cdm4_tx_diff = (CDM4_TX_OK_CNT_CUR - CDM4_TX_OK_CNT_PREV);
	cdm4_rx_diff = (CDM4_RX_OQ1_OK_CNT_CUR - CDM4_RX_OQ1_OK_CNT_PREV);

	GDM1_TX_OK_BYTE_CNT_PREV = GDM1_TX_OK_BYTE_CNT_CUR;
	GDM1_RX_OK_BYTE_CNT_PREV = GDM1_RX_OK_BYTE_CNT_CUR;
	GDM2_TX_OK_BYTE_CNT_PREV = GDM2_TX_OK_BYTE_CNT_CUR;
	GDM2_RX_OK_BYTE_CNT_PREV = GDM2_RX_OK_BYTE_CNT_CUR;
	GDM3_TX_OK_BYTE_CNT_PREV = GDM3_TX_OK_BYTE_CNT_CUR;
	GDM3_RX_OK_BYTE_CNT_PREV = GDM3_RX_OK_BYTE_CNT_CUR;
	GDM4_TX_OK_BYTE_CNT_PREV = GDM4_TX_OK_BYTE_CNT_CUR;
	GDM4_RX_OK_BYTE_CNT_PREV = GDM4_RX_OK_BYTE_CNT_CUR;
	CDM4_TX_OK_CNT_PREV = CDM4_TX_OK_CNT_CUR;
	CDM4_RX_OQ1_OK_CNT_PREV = CDM4_RX_OQ1_OK_CNT_CUR;

	max_packet_rate = 0;
	max_packet_rate = max(max_packet_rate, (((unsigned long long int)cdm4_tx_diff) << 10)); // KB/s -> B/s
	max_packet_rate = max(max_packet_rate, (((unsigned long long int)cdm4_rx_diff) << 10)); // KB/s -> B/s
	max_packet_rate = max(max_packet_rate, gdm1_tx_diff);
	max_packet_rate = max(max_packet_rate, gdm1_rx_diff);
	max_packet_rate = max(max_packet_rate, gdm2_tx_diff);
	max_packet_rate = max(max_packet_rate, gdm2_rx_diff);
	max_packet_rate = max(max_packet_rate, gdm3_tx_diff);
	max_packet_rate = max(max_packet_rate, gdm3_rx_diff);
	max_packet_rate = max(max_packet_rate, gdm4_tx_diff);
	max_packet_rate = max(max_packet_rate, gdm4_rx_diff);

	result = (max_packet_rate * (1000000 / dbs_data->sampling_rate)); // byte/s
	result = (result >> 20); // Mbyte/s

	return (int)result;
}

static int thermal_zone_detection(struct cpufreq_policy *policy)
{
	struct thermal_zone_device *thermal_dev;
	int temperature;
	int ret;

	thermal_dev = thermal_zone_get_zone_by_name("cpu-thermal");
	if (!thermal_dev) {
		// printk("Unable get thermal zone to get temperature, return eco temperature\n");
		return 90;
	}

	ret = thermal_zone_get_temp(thermal_dev, &temperature);
	if (ret) {
		// printk("Unable to get temperature from thermal_dev, return eco temperature\n");
		return 90;
	}

	return (temperature / 1000);
}

static void check_normal_mode_switch(struct cpufreq_policy *policy, int cpu_load, int traffic_load, int temperature)
{
	struct policy_dbs_info *policy_dbs = policy->governor_data;
	struct dbs_data *dbs_data = policy_dbs->dbs_data;
	int cpu_detected_level = 0;
	int traffic_detected_level = 0;
	int temperature_detected_level = 0;
	int total_detected_level = 0;
	int i;

	for (i = 0; i < (ARHT_PM_NORMAL_MODE_NUM - 1); i++) {
		if (cpu_load > pm_threshold_profile[DETECT_MODULE_CPU][i]) {
			cpu_detected_level = i + 1;
		}
	}
	for (i = 0; i < (ARHT_PM_NORMAL_MODE_NUM - 1); i++) {
		if (traffic_load > pm_threshold_profile[DETECT_MODULE_TRAFFIC][i]) {
			traffic_detected_level = i + 1;
		}
	}
	for (i = 0; i < (ARHT_PM_NORMAL_MODE_NUM - 1); i++) {
		if (temperature < pm_threshold_profile[DETECT_MODULE_THERMAL][i]) {
			temperature_detected_level = i + 1;
		}
	}
	if (cpu_detected_level > total_detected_level)
		total_detected_level = cpu_detected_level;
	if (traffic_detected_level > total_detected_level)
		total_detected_level = traffic_detected_level;
	if (temperature_detected_level < total_detected_level)
		total_detected_level = temperature_detected_level;

	if ((cpufreq_current_normal_mode > total_detected_level) && (temperature_detected_level >= cpufreq_current_normal_mode)) {
		if (mode_switch_protect_count >= (mode_switch_protect_time * 1000000)) {
			mode_switch_protect_count = 0;
			cpufreq_current_normal_mode = total_detected_level;
		} else {
			mode_switch_protect_count += dbs_data->sampling_rate;
		}
	} else {
		cpufreq_current_normal_mode = total_detected_level;
	}
	// printk("[cpufreq governor arht] cpu_detected_level=%d, traffic_detected_level=%d, temperature_detected_level=%d\n", cpu_detected_level, traffic_detected_level, temperature_detected_level);
	if (pm_debug_mode) {
		printk("[cpufreq governor arht] cpu_load=%d, traffic_load=%d, temperature=%d, cpufreq_current_normal_mode=%d\n", cpu_load, traffic_load, temperature, cpufreq_current_normal_mode);
	}
}
/* load detection end */

static unsigned int arht_dbs_update(struct cpufreq_policy *policy)
{
	struct policy_dbs_info *policy_dbs = policy->governor_data;
	struct dbs_data *dbs_data = policy_dbs->dbs_data;
	int cpu_load, traffic_load, temperature;
	unsigned int freq_next;
	struct device *cpu_dev;
	struct opp_table *cpu_opp_table;
	unsigned long *freq_table;
	int max_state = 0;

	switch (cpufreq_current_mode) {
	case ARHT_PM_NORMAL_MODE: {
		cpu_load = cpu_load_detection(policy);
		traffic_load = traffic_load_detection(policy);
		temperature = thermal_zone_detection(policy);
		check_normal_mode_switch(policy, cpu_load, traffic_load, temperature);

		/* Calculate the next frequency proportional to cpu_load */
		cpu_dev = get_cpu_device(policy->cpu);
		cpu_opp_table = dev_pm_opp_get_opp_table(cpu_dev);
		freq_table = dev_pm_opp_to_freq_table(cpu_opp_table, &max_state);

		if (cpufreq_current_normal_mode < max_state)
			freq_next = freq_table[cpufreq_current_normal_mode] / 1000;
		else
			freq_next = freq_table[max_state - 1] / 1000;

		__cpufreq_driver_target(policy, freq_next, CPUFREQ_RELATION_L);
		kfree(freq_table);
		break;
	}
	case ARHT_PM_ERP_MODE: {
		// here we run the script to set to the mode
		// system call to run the script
		freq_next = 500000000 / 1000; // 500Mhz
		__cpufreq_driver_target(policy, freq_next, CPUFREQ_RELATION_L);
		break;
	}
	case ARHT_PM_BATTERY_MODE: {
		// here we run the script to set to the mode
		// system call to run the script
		freq_next = 500000000 / 1000; // 500Mhz
		__cpufreq_driver_target(policy, freq_next, CPUFREQ_RELATION_L);
		break;
	}
	default: {
		break;
	}
	}

	return dbs_data->sampling_rate;
}

/************************** sysfs interface ************************/
static ssize_t store_select_mode(struct gov_attr_set *attr_set,
				 const char *buf, size_t count)
{
	struct dbs_data *dbs_data = to_dbs_data(attr_set);
	struct arht_dbs_tuners *arht_tuners = dbs_data->tuners;
	unsigned int input;
	int ret;
	ret = sscanf(buf, "%u", &input);

	if (ret != 1)
		return -EINVAL;

	if (input > (ARHT_PM_MODE_NUM - 1))
		input = ARHT_PM_NORMAL_MODE;

	arht_tuners->select_mode = input;
	cpufreq_current_mode = arht_tuners->select_mode;
	switch (cpufreq_current_mode) {
	case ARHT_PM_NORMAL_MODE:
		printk("[cpufreq governor arht] switch to mode: Normal\n");
		break;
	case ARHT_PM_ERP_MODE:
		printk("[cpufreq governor arht] switch to mode: ERP\n");
		break;
	case ARHT_PM_BATTERY_MODE:
		printk("[cpufreq governor arht] switch to mode: Battery\n");
		break;
	default:
		break;
	}

	return count;
}

static int isNumeric(const char *str)
{
	while (*str) {
		if (isprint(*str) && !isdigit(*str)) {
			return 0;
		}
		str++;
	}
	return 1;
}

static ssize_t store_normal_mode_status(struct gov_attr_set *attr_set,
					const char *buf, size_t count)
{
	struct dbs_data *dbs_data = to_dbs_data(attr_set);
	struct arht_dbs_tuners *arht_tuners = dbs_data->tuners;
	unsigned int input;
	int ret;

	ret = sscanf(buf, "%u", &input);

	if (ret != 1)
		return -EINVAL;

	arht_tuners->normal_mode_status = input;
	pm_debug_mode = arht_tuners->normal_mode_status;
	if (pm_debug_mode)
		printk("[cpufreq governor arht] Enabled debug mode\n");

	return count;
}

static ssize_t store_cpu_threshold(struct gov_attr_set *attr_set,
				   const char *buf, size_t count)
{
	struct dbs_data *dbs_data = to_dbs_data(attr_set);
	struct arht_dbs_tuners *arht_tuners = dbs_data->tuners;
	int input;
	int ret;

	if (!isNumeric(buf))
		return -EINVAL;

	ret = sscanf(buf, "%d", &input);

	if (ret != 1)
		return -EINVAL;

	if (input > CPUFREQ_THRS_MAX_CPU)
		return -EINVAL;

	arht_tuners->cpu_threshold = input;
	pm_threshold_profile[DETECT_MODULE_CPU][ARHT_PM_NORMAL_MODE_ECO] = arht_tuners->cpu_threshold;
	printk("[cpufreq governor arht] set cpu threshold to %d\n", pm_threshold_profile[DETECT_MODULE_CPU][ARHT_PM_NORMAL_MODE_ECO]);

	return count;
}

static ssize_t store_traffic_threshold(struct gov_attr_set *attr_set,
				       const char *buf, size_t count)
{
	struct dbs_data *dbs_data = to_dbs_data(attr_set);
	struct arht_dbs_tuners *arht_tuners = dbs_data->tuners;
	int input;
	int ret;

	if (!isNumeric(buf))
		return -EINVAL;

	ret = sscanf(buf, "%d", &input);

	if (ret != 1)
		return -EINVAL;

	if (input > CPUFREQ_THRS_MAX_TFC)
		return -EINVAL;

	arht_tuners->traffic_threshold = input;
	pm_threshold_profile[DETECT_MODULE_TRAFFIC][ARHT_PM_NORMAL_MODE_ECO] = arht_tuners->traffic_threshold;
	printk("[cpufreq governor arht] set traffic threshold to %d\n", pm_threshold_profile[DETECT_MODULE_TRAFFIC][ARHT_PM_NORMAL_MODE_ECO]);

	return count;
}

static ssize_t store_temperature_threshold(struct gov_attr_set *attr_set,
					   const char *buf, size_t count)
{
	struct dbs_data *dbs_data = to_dbs_data(attr_set);
	struct arht_dbs_tuners *arht_tuners = dbs_data->tuners;
	int input;
	int ret;

	if (!isNumeric(buf))
		return -EINVAL;

	ret = sscanf(buf, "%u", &input);

	if (ret != 1)
		return -EINVAL;

	if (input > CPUFREQ_THRS_MAX_TMP)
		return -EINVAL;

	arht_tuners->temperature_threshold = input;
	pm_threshold_profile[DETECT_MODULE_THERMAL][ARHT_PM_NORMAL_MODE_ECO] = arht_tuners->temperature_threshold;
	printk("[cpufreq governor arht] set temperature threshold to %d\n", pm_threshold_profile[DETECT_MODULE_THERMAL][ARHT_PM_NORMAL_MODE_ECO]);

	return count;
}

static ssize_t store_mode_switch_protect(struct gov_attr_set *attr_set,
					 const char *buf, size_t count)
{
	struct dbs_data *dbs_data = to_dbs_data(attr_set);
	struct arht_dbs_tuners *arht_tuners = dbs_data->tuners;
	unsigned int input;
	int ret;
	ret = sscanf(buf, "%u", &input);

	if (ret != 1)
		return -EINVAL;

	arht_tuners->mode_switch_protect = input;
	mode_switch_protect_time = arht_tuners->mode_switch_protect;
	printk("[cpufreq governor arht] set mode_switch_protect_time to %d sec.\n", mode_switch_protect_time);

	return count;
}

gov_show_one_common(sampling_rate);
gov_show_one(arht, select_mode);
gov_show_one(arht, normal_mode_status);
gov_show_one(arht, cpu_threshold);
gov_show_one(arht, traffic_threshold);
gov_show_one(arht, temperature_threshold);
gov_show_one(arht, mode_switch_protect);

gov_attr_rw(sampling_rate);
gov_attr_rw(select_mode);
gov_attr_rw(normal_mode_status);
gov_attr_rw(cpu_threshold);
gov_attr_rw(traffic_threshold);
gov_attr_rw(temperature_threshold);
gov_attr_rw(mode_switch_protect);

static struct attribute *arht_attributes[] = {
	&sampling_rate.attr,
	&select_mode.attr,
	&normal_mode_status.attr,
	&cpu_threshold.attr,
	&traffic_threshold.attr,
	&temperature_threshold.attr,
	&mode_switch_protect.attr,
	NULL
};

/************************** sysfs end ************************/

static struct policy_dbs_info *arht_alloc(void)
{
	struct arht_policy_dbs_info *dbs_info;

	dbs_info = kzalloc(sizeof(*dbs_info), GFP_KERNEL);
	return dbs_info ? &dbs_info->policy_dbs : NULL;
}

static void arht_free(struct policy_dbs_info *policy_dbs)
{
	kfree(to_dbs_info(policy_dbs));
}

static int arht_init(struct dbs_data *dbs_data)
{
	struct arht_dbs_tuners *tuners;

	tuners = kzalloc(sizeof(*tuners), GFP_KERNEL);
	if (!tuners)
		return -ENOMEM;

	tuners->select_mode = ARHT_PM_NORMAL_MODE;
	tuners->normal_mode_status = 0;
	tuners->cpu_threshold = pm_threshold_profile[DETECT_MODULE_CPU][ARHT_PM_NORMAL_MODE_ECO];
	tuners->traffic_threshold = pm_threshold_profile[DETECT_MODULE_TRAFFIC][ARHT_PM_NORMAL_MODE_ECO];
	tuners->temperature_threshold = pm_threshold_profile[DETECT_MODULE_THERMAL][ARHT_PM_NORMAL_MODE_ECO];
	tuners->mode_switch_protect = mode_switch_protect_time;

	dbs_data->tuners = tuners;

	return 0;
}

static void arht_exit(struct dbs_data *dbs_data)
{
	kfree(dbs_data->tuners);
}

static void arht_start(struct cpufreq_policy *policy)
{
	struct arht_policy_dbs_info *dbs_info __attribute__((unused)) = to_dbs_info(policy->governor_data);
}

static struct dbs_governor arht_governor = {
	.gov = CPUFREQ_DBS_GOVERNOR_INITIALIZER("arht"),
	.kobj_type = { .default_attrs = arht_attributes },
	.gov_dbs_update = arht_dbs_update,
	.alloc = arht_alloc,
	.free = arht_free,
	.init = arht_init,
	.exit = arht_exit,
	.start = arht_start,
};

#define CPU_FREQ_GOV_ARHT (&arht_governor.gov)

static int __init cpufreq_gov_dbs_init(void)
{
	return cpufreq_register_governor(CPU_FREQ_GOV_ARHT);
}

static void __exit cpufreq_gov_dbs_exit(void)
{
	cpufreq_unregister_governor(CPU_FREQ_GOV_ARHT);
}

MODULE_AUTHOR("Ray Liu <ray.liu@airoha.com>");
MODULE_DESCRIPTION("'cpufreq_arht' - A dynamic cpufreq governor for "
		   "Low Latency Frequency Transition capable processors "
		   "optimised for use in a battery environment");
MODULE_LICENSE("GPL");

#ifdef CONFIG_CPU_FREQ_DEFAULT_GOV_ARHT
struct cpufreq_governor *cpufreq_default_governor(void)
{
	return CPU_FREQ_GOV_ARHT;
}

fs_initcall(cpufreq_gov_dbs_init);
#else
module_init(cpufreq_gov_dbs_init);
#endif
module_exit(cpufreq_gov_dbs_exit);
