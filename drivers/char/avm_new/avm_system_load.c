// SPDX-License-Identifier: GPL-2.0-only

#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/moduleparam.h>
#include <linux/slab.h>
#include <linux/timer.h>
#include <linux/kernel_stat.h>
#include <linux/percpu.h>
#include <linux/tick.h>
#include <linux/pid.h>
#include <linux/sched/loadavg.h>
#include <linux/sched/signal.h>
#include <linux/sched/cputime.h>
#include <linux/version.h>
#include <linux/mm.h>
#include <linux/vmstat.h>

#include <avm/sammel/system_load.h>
#include <avm/compat/misc.h>

DEFINE_PER_CPU(unsigned int, pagefault_pending);

/*
 * Print load stats whenever the percentage of time spent idling drops
 * below this value on one or more cpus.
 */
static unsigned int idle_percentage_threshold = 20;
module_param(idle_percentage_threshold, uint, 0644);

/* Assess load across 10 sec intervals */
#define SYSTEM_LOAD_FREQ msecs_to_jiffies(10000)
/* the value of 200 was copied from avm_power */
#define MAX_TASK 200

struct task_info {
	int pid;
	u64 runtime; /* nsecs */
};

/* unaligned information for kernel and user space */
enum unalign {
	UNALIGN_KERNEL,
	UNALIGN_USER,
	UNALIGN_MAX,
};

struct system_load_info_cpu {
	u64                   idle_nsecs;
	unsigned int          max_task;
	unsigned long         pg_fault;
	struct kernel_cpustat kcs;
	unsigned long         pgalloc_normal;
	unsigned int          pg_fault_pending;
	unsigned int          softirqs[NR_SOFTIRQS];
	const char            *last_unalign_comm[UNALIGN_MAX];
	unsigned long         last_unalign_pc[UNALIGN_MAX];
	unsigned long         last_unalign_count[UNALIGN_MAX];
	struct task_info      task_runtime[MAX_TASK];
};

struct system_load_info {
	u64 timestamp;
	struct system_load_info_cpu __percpu *info_cpu;
};

/*
 * Various load stats are internally recorded as absolute values, so we need
 * to compare them across a certain time interval. load_info_last indicates
 * which of the two instances refers to the old and which to the current data.
 */
static struct system_load_info load_info[2];
static int load_info_last;

static void system_load_handle(struct timer_list *timer);
static DEFINE_TIMER(system_load_timer, system_load_handle);

static unsigned int system_load_idle_percentage(int cpu,
				       struct system_load_info *prev,
				       struct system_load_info *curr)
{
	struct system_load_info_cpu *info_cpu_prev, *info_cpu_curr;
	u64 idle, delta_nsecs;

	delta_nsecs = curr->timestamp - prev->timestamp;

	info_cpu_prev = per_cpu_ptr(prev->info_cpu, cpu);
	info_cpu_curr = per_cpu_ptr(curr->info_cpu, cpu);

	/*
	 * The idle values from kernel_cpustat are not reliable when
	 * CONFIG_NO_HZ is enabled, so we need to fallback to the value from
	 * get_cpu_idle_time_us which we have recorded in idle_nsecs.
	 * The function will have returned -1 when it is safe to use the value
	 * from kernel_cpustat so do that then...
	 */
	if (info_cpu_curr->idle_nsecs == -1ULL)
		idle = info_cpu_curr->kcs.cpustat[CPUTIME_IDLE]
		     - info_cpu_prev->kcs.cpustat[CPUTIME_IDLE];
	else
		idle = info_cpu_curr->idle_nsecs
		     - info_cpu_prev->idle_nsecs;

	return div64_u64(idle * 100, delta_nsecs);
}

static const char *softirq_name(int nr)
{
	static const char *to_name[NR_SOFTIRQS] = {
		[HI_SOFTIRQ]       = "hi",
		[TIMER_SOFTIRQ]    = "timer",
		[NET_TX_SOFTIRQ]   = "net-tx",
		[NET_RX_SOFTIRQ]   = "net-rx",
		[BLOCK_SOFTIRQ]    = "block",
		[IRQ_POLL_SOFTIRQ] = "irq-poll",
		[TASKLET_SOFTIRQ]  = "tasklet",
		[SCHED_SOFTIRQ]    = "sched",
		[HRTIMER_SOFTIRQ]  = "hrtimer",
		[RCU_SOFTIRQ]      = "rcu",
	};

	if (nr >= ARRAY_SIZE(to_name) || !to_name[nr])
		return "unknown";

	return to_name[nr];
}

static unsigned int max_softirq(struct system_load_info_cpu *cpu_prev,
		       struct system_load_info_cpu *cpu_curr,
		       unsigned int *percent)
{
	unsigned int max_count, count, sum;
	int nr, max;

	*percent = max_count = sum = 0;
	for (nr = 0; nr < NR_SOFTIRQS; nr++) {
		count = cpu_curr->softirqs[nr] - cpu_prev->softirqs[nr];
		if (count > max_count) {
			max = nr;
			max_count = count;
		}
		sum += count;
	}

	*percent = div_u64(100 * max_count, sum ?: 1);
	return max;
}

static size_t print_task_runtime_info(char *buf, size_t size, int cpu,
				      struct system_load_info *prev)
{
	int idx;
	u64 ut, st;
	size_t len = 0;
	struct system_load_info_cpu *info_cpu;
	struct task_struct *g, *max_runtask = NULL;
	u64 sum_runtime = 0, max_runtime = 0, diff_time, delta_nsecs;

	info_cpu = per_cpu_ptr(prev->info_cpu, cpu);
	delta_nsecs = ktime_get() - prev->timestamp;

	for (idx = 0; idx < info_cpu->max_task; idx++) {
		/*
		 * Inlined version of find_get_pid, but for `init_pid_ns` instead of the current namespace.
		 * This should cover all PIDs found across every namespace.
		 */
		rcu_read_lock();
		g = find_task_by_pid_ns(info_cpu->task_runtime[idx].pid, &init_pid_ns);
		if (g)
			get_task_struct(g);
		rcu_read_unlock();

		if (!g)
			continue;

		thread_group_cputime_adjusted(g, &ut, &st);
		diff_time = (ut + st) - info_cpu->task_runtime[idx].runtime;

		if (max_runtime < diff_time) {
			max_runtime = diff_time;
			if (max_runtask)
				put_task_struct(max_runtask);
			max_runtask = g;
		} else {
			put_task_struct(g);
		}

		sum_runtime += diff_time;
	}

	delta_nsecs *= num_possible_cpus();

	if (sum_runtime && max_runtime && max_runtask)
		len = scnprintf(buf, size, " - task-runtime %llu%% max:%s %llu%%",
			div64_u64(sum_runtime * 100, delta_nsecs),
			max_runtask->comm,
			div64_u64(max_runtime * 100, delta_nsecs));

	if (max_runtask)
		put_task_struct(max_runtask);

	return len;
}

static const char *norm_unalignment_info(unsigned long *val, unsigned int sec)
{
	if (sec >= 60 * 60) {
		*val *= 60 * 60;
		return "h";
	}
	if (sec >= 60) {
		*val *= 60;
		return "min";
	}
	return "s";
}

static size_t print_unalignment_info(char *buf, size_t size, int cpu,
				     struct system_load_info *prev,
				     struct system_load_info *curr,
				     unsigned long sec)
{
	int idx;
	size_t len = 0;
	const char *post_fix;
	unsigned long delta[2];
	struct system_load_info_cpu *info_cpu_prev, *info_cpu_curr;

	info_cpu_prev = per_cpu_ptr(prev->info_cpu, cpu);
	info_cpu_curr = per_cpu_ptr(curr->info_cpu, cpu);

	delta[UNALIGN_USER]   = info_cpu_curr->last_unalign_count[UNALIGN_USER] -
				info_cpu_prev->last_unalign_count[UNALIGN_USER];
	delta[UNALIGN_KERNEL] = info_cpu_curr->last_unalign_count[UNALIGN_KERNEL] -
				info_cpu_prev->last_unalign_count[UNALIGN_KERNEL];

	for (idx = 0; idx < UNALIGN_MAX; idx++) {
		post_fix = norm_unalignment_info(&delta[idx], sec);
		if (delta[idx])
			len += scnprintf(buf+len, size-len, " ai_%s:%lu.%02lu/%s 0x%08lx %s",
				idx == UNALIGN_USER ? "user" : "sys",
				delta[idx] / sec,
				((delta[idx] * 100) / sec) % 100, post_fix,
				info_cpu_curr->last_unalign_pc[idx],
				info_cpu_curr->last_unalign_comm[idx]);
	}

	return len;
}

static size_t print_page_info(char *buf, size_t size, int cpu,
			      struct system_load_info *prev,
			      struct system_load_info *curr,
			      unsigned long sec)
{
	size_t len = 0;
	unsigned long pg_alloc_per_sec, pg_fault_per_sec;
	struct system_load_info_cpu *info_cpu_prev, *info_cpu_curr;

	info_cpu_prev = per_cpu_ptr(prev->info_cpu, cpu);
	info_cpu_curr = per_cpu_ptr(curr->info_cpu, cpu);

	pg_alloc_per_sec = div_u64(info_cpu_curr->pgalloc_normal - info_cpu_prev->pgalloc_normal, sec);
	pg_fault_per_sec = div_u64(info_cpu_curr->pg_fault - info_cpu_prev->pg_fault, sec);

	len = scnprintf(buf, size, " pgstat: sum=%lu free=%lu slab=%lu",
		totalram_pages(),
		global_zone_page_state(NR_FREE_PAGES),
		total_slab_pages()
	   );

	if (pg_alloc_per_sec)
		len += scnprintf(buf+len, size-len, " alloc=%lu/s", pg_alloc_per_sec);

	if (pg_fault_per_sec)
		len += scnprintf(buf+len, size-len, " fault=%lu/s", pg_fault_per_sec);

	if (info_cpu_curr->pg_fault_pending)
		len += scnprintf(buf+len, size-len, " (sleep %u)", info_cpu_curr->pg_fault_pending);

	return len;
}

static void system_load_show(struct system_load_info *prev,
			     struct system_load_info *curr)
{
	int cpu;
	char buf[512];
	size_t len = 0;
	u64 idle, softirq, delta_nsecs;
	unsigned long avnrun[3], delta_jiffies;
	unsigned int softirq_percent, softirq_max;
	struct kernel_cpustat *kcs_prev, *kcs_curr;
	struct system_load_info_cpu *cpu_prev, *cpu_curr;

	get_avenrun(avnrun, FIXED_1 / 200, 0);
	delta_nsecs   = curr->timestamp - prev->timestamp;
	delta_jiffies = div_u64(delta_nsecs * HZ, NSEC_PER_SEC);

	for_each_online_cpu(cpu) {
		cpu_prev = per_cpu_ptr(prev->info_cpu, cpu);
		cpu_curr = per_cpu_ptr(curr->info_cpu, cpu);
		kcs_prev = &cpu_prev->kcs;
		kcs_curr = &cpu_curr->kcs;

		idle    = system_load_idle_percentage(cpu, prev, curr);

		softirq = kcs_curr->cpustat[CPUTIME_SOFTIRQ]
			- kcs_prev->cpustat[CPUTIME_SOFTIRQ];
		softirq = div64_u64(100 * softirq, delta_nsecs);

		/* Softirqs are reported as invocations/sec */
		softirq_max = max_softirq(cpu_prev, cpu_curr, &softirq_percent);

		len = scnprintf(buf, sizeof(buf),
			"[%x]system-load %llu%%"\
			" - loadavg %lu.%02lu %lu.%02lu %lu.%02lu",
			cpu,
			(100 - idle),
			LOAD_INT(avnrun[0]), LOAD_FRAC(avnrun[0]),
			LOAD_INT(avnrun[1]), LOAD_FRAC(avnrun[1]),
			LOAD_INT(avnrun[2]), LOAD_FRAC(avnrun[2]));

		len += print_task_runtime_info(buf+len, sizeof(buf)-len, cpu, prev);

		len += scnprintf(buf+len, sizeof(buf)-len, " softirqs: %llu%% (%s %u%%)",
					softirq, softirq_name(softirq_max), softirq_percent);

		len += print_page_info(buf+len, sizeof(buf)-len, cpu, prev, curr, delta_jiffies / HZ);

		len += print_unalignment_info(buf+len, sizeof(buf)-len, cpu, prev, curr, delta_jiffies / HZ);

		pr_info("%s\n", buf);
	}
}

void __weak __all_vm_events(unsigned long *ret)
{
	pr_warn_once("default %s called\n", __func__);
	memset(ret, 0, NR_VM_EVENT_ITEMS * sizeof(unsigned long));
}

const char __weak *get_last_unaligned_info(unsigned long *unalign_count, unsigned long *last_pc, int user)
{
	pr_warn_once("default %s called\n", __func__);
	*unalign_count = 0;
	*last_pc = 0;
	return "";
}

static void system_load_record(struct system_load_info *info)
{
	int cpu, nr, idx;
	struct kernel_cpustat *kcs;
	struct system_load_info_cpu *info_cpu;
	unsigned long vmevents[NR_VM_EVENT_ITEMS];

	__all_vm_events(vmevents);

	for_each_possible_cpu(cpu) {
		struct task_struct *g;
		u64 idle, ut, st;

		info_cpu = per_cpu_ptr(info->info_cpu, cpu);

		for (nr = 0; nr < NR_SOFTIRQS; nr++)
			info_cpu->softirqs[nr] = kstat_softirqs_cpu(nr, cpu);

		kcs = &kcpustat_cpu(cpu);
		info_cpu->kcs = *kcs;

		idle = get_cpu_idle_time_us(cpu, NULL);
		info_cpu->idle_nsecs = (idle == -1ULL) ? idle : idle * NSEC_PER_USEC;

		info_cpu->pg_fault         = vmevents[PGFAULT];
		info_cpu->pgalloc_normal   = vmevents[PGALLOC_NORMAL];
		info_cpu->pg_fault_pending = pagefault_pending_get_and_reset();

		info_cpu->last_unalign_comm[UNALIGN_KERNEL] = get_last_unaligned_info(
								&info_cpu->last_unalign_count[UNALIGN_KERNEL],
								&info_cpu->last_unalign_pc[UNALIGN_KERNEL],
								UNALIGN_KERNEL);

		info_cpu->last_unalign_comm[UNALIGN_USER] = get_last_unaligned_info(
								&info_cpu->last_unalign_count[UNALIGN_USER],
								&info_cpu->last_unalign_pc[UNALIGN_USER],
								UNALIGN_USER);
		idx = 0;
		rcu_read_lock();
		for_each_process(g) {
			if (idx >= ARRAY_SIZE(info_cpu->task_runtime))
				break;

			thread_group_cputime_adjusted(g, &ut, &st);
			info_cpu->task_runtime[idx].pid = g->pid;
			info_cpu->task_runtime[idx].runtime = ut + st;
			idx++;
		}
		rcu_read_unlock();
		info_cpu->max_task = idx;

	}

	info->timestamp = ktime_get();
}

static void system_load_rearm_timer(void)
{
	mod_timer(&system_load_timer, jiffies + SYSTEM_LOAD_FREQ);
}

static bool system_load_is_high(struct system_load_info *prev,
				      struct system_load_info *curr)
{
	u64 idle_percentage;
	int cpu;

	for_each_online_cpu(cpu) {
		idle_percentage = system_load_idle_percentage(cpu, prev, curr);
		if (idle_percentage < idle_percentage_threshold)
			return true;
	}

	return false;
}

static void system_load_handle(struct timer_list *timer)
{
	struct system_load_info *curr, *prev;

	prev = &load_info[load_info_last];
	load_info_last = load_info_last ? 0 : 1;
	curr = &load_info[load_info_last];

	system_load_record(curr);

	/* First invocation, skip... */
	if (!prev->timestamp)
		goto rearm;

	if (system_load_is_high(prev, curr))
		system_load_show(prev, curr);

rearm:
	system_load_rearm_timer();
}

int __init system_load_init(void)
{
	int i;

	for (i = 0; i < ARRAY_SIZE(load_info); i++) {
		load_info[i].info_cpu = alloc_percpu(struct system_load_info_cpu);
		if (!load_info[i].info_cpu)
			return -ENOMEM;
	}

	system_load_rearm_timer();

	return 0;
}

void __exit system_load_exit(void)
{
	int i;

	del_timer_sync(&system_load_timer);

	for (i = 0; i < ARRAY_SIZE(load_info); i++)
		free_percpu(load_info[i].info_cpu);
}

module_init(system_load_init);
module_exit(system_load_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("FRITZ GmbH");
MODULE_DESCRIPTION("Log system load information to dmesg.");
