// SPDX-License-Identifier: GPL-2.0+
/* Copyright (c) 2018-2019 AVM GmbH <fritzbox_info@avm.de> */

#include <linux/kernel.h>
#include <linux/sched.h>
#include <linux/swap.h>
#include <linux/oom.h>
#include <linux/types.h>
#include <linux/gfp.h>
#include <linux/uaccess.h>
#include <linux/magic.h>
#include <linux/seq_file.h>
#include <linux/version.h>
#include <linux/kallsyms.h>
#if LINUX_VERSION_CODE >= KERNEL_VERSION(4, 11, 0)
#include <linux/sched/task_stack.h>
#endif

#include <avm/sammel/simple_proc.h>
#include <avm/sammel/helpers.h>
#include <linux/mm.h>
#include <avm/rte/rte.h>
#include <avm/compat/misc.h>
#if !defined(print_memory_classifier)
#include <avm/rte/bthelper.h>
#endif
#include "avm_sammel.h"

#if LINUX_VERSION_CODE < KERNEL_VERSION(4, 8, 0) && \
	!LINUX_STABLE_VERSION_HAS_SUBLEVEL(4, 4, 207)
static inline void *try_get_task_stack(struct task_struct *tsk)
{
	return task_stack_page(tsk);
}

static inline void put_task_stack(struct task_struct *tsk)
{
}
#endif

#ifdef CONFIG_VMAP_STACK
#define stack_addr_to_pfn(addr) vmalloc_to_pfn(addr)
#elif defined(CONFIG_X86) || defined(CONFIG_MIPS) /* WTF, no virt_to_pfn */
#include <asm/io.h>
#define stack_addr_to_pfn(addr) PFN_DOWN(virt_to_phys(addr))
#else
#define stack_addr_to_pfn(addr) virt_to_pfn(addr)
#endif
#define stack_addr_valid(addr) pfn_valid(stack_addr_to_pfn(addr))


#if defined(AVM_RTE) && defined(print_memory_classifier)
/**
 * @brief in case of a corrupted stack end marker, dump all stack pages,
 *        including memory classification of contained values.
 */
static void dump_corrupted_stack(void *stack_page)
{
	u32 *row_unsafe, *word_unsafe;
	int zero_row_count = 0;

	/* 8 words of 4 bytes per row */
	for (row_unsafe = stack_page; (void*) row_unsafe < stack_page + THREAD_SIZE; row_unsafe += 8) {
		unsigned long row_offset = (void*) row_unsafe - stack_page;
		u32 row[8] = {};
		bool row_is_bad = false;

		if (copy_from_kernel_nofault(row, row_unsafe, sizeof(row)) < 0)
			row_is_bad = true;

		if (!row_is_bad && mem_is_zero(row, sizeof(row))) {
			if (!zero_row_count)
				pr_emerg("%4lx: 0", row_offset);
			zero_row_count++;
			continue;
		}

		if (zero_row_count > 1)
			pr_emerg("%4lx: .. 0 (continued for %d bytes)\n", row_offset - 8 * 4, zero_row_count * 8 * 4);
		zero_row_count = 0;

		if (row_is_bad) {
			pr_emerg("%4lx: can't access this row!\n", row_offset);
			continue;
		}

		pr_emerg("%4lx: %08x %08x %08x %08x %08x %08x %08x %08x\n",
			 row_offset, row[0], row[1], row[2], row[3], row[4], row[5], row[6], row[7]);
	}

	pr_emerg("Classified pointer on stack:\n");
	for (word_unsafe = stack_page; (void*) word_unsafe < stack_page + THREAD_SIZE; word_unsafe++) {
		char classifier_msg[KSYM_SYMBOL_LEN];
		u32 word;

		if (get_kernel_nofault(word, word_unsafe) < 0)
			continue;

		print_memory_classifier(classifier_msg, sizeof(classifier_msg), word, 0);
		if (classifier_msg[0] == '\0')
			continue;

		pr_emerg("%08x %s\n", word, classifier_msg);
	}

	pr_emerg("Classified pointer before task:\n");
	for (word_unsafe = stack_page - 10 * PAGE_SIZE; (void*) word_unsafe < stack_page; word_unsafe += PAGE_SIZE / 4) {
		char classifier_msg[KSYM_SYMBOL_LEN];
		u32 word;

		if (!virt_addr_valid(word_unsafe))
			continue;

		if (get_kernel_nofault(word, word_unsafe) < 0)
			continue;

		print_memory_classifier(classifier_msg, sizeof(classifier_msg), *word_unsafe, 0);
		if (classifier_msg[0])
			pr_emerg("-%4lx: %08x %s\n", (unsigned long) (stack_page - (void*) word_unsafe), word, classifier_msg);
	}
}
#else
static void dump_corrupted_stack(void *stack_page) {}
#endif /* defined(print_memory_classifier) */

/**
 * @brief check if stackpointer valid and no stack overflow detected
 * return 0 success
 *      < 0 corrupt
 */
static int check_task_stack_consistence(struct task_struct *task)
{
	void *stack_page = task_stack_page(task);

	if (!stack_addr_valid(stack_page)) {
		/*--- invalid stackpointer on task ---*/
		pr_emerg("FATAL ERROR: task_struct maybe corrupt: invalid stackpointer on %s (%d) (stack=%p) task_struct: %pS(%80ph)\n",
			 task->comm, task_pid_nr(task), stack_page, task, task);
		return -EFAULT;
	}
	if (task != &init_task && task_stack_end_corrupted(task)) {
		pr_emerg("FATAL ERROR: corrupt stack on %s (%d) (stack=%p)\n",
			 task->comm, task_pid_nr(task), stack_page);
		dump_corrupted_stack(stack_page);
		/* for overflow detection */
		return -EINVAL;
	}
	return 0;
}

static int rte_tasklist_read_trylock(void)
{
	if (rte_rcu_read_lock_is_unsafe())
		return read_trylock(&tasklist_lock);
	rcu_read_lock();
	return 1;
}

static void rte_tasklist_read_unlock(void)
{
	if (rte_rcu_read_lock_is_unsafe())
		read_unlock(&tasklist_lock);
	else
		rcu_read_unlock();
}

/**
 * @brief get the task where consumed most of stack
 *	      stackusage only valid if CONFIG_DEBUG_STACK_USAGE set
 *	      stack-corruption independend
 * @param	  comm      task-name (reserve TASK_COMM_LEN)
 * @return > 0 minimal stack is free
 *	   < 0 -EBUSY can't get lock
 *	       -EINVAL stack-corruption
 *	       -EFAULT invalid stack-address or task-address
 */
static int get_taskstack_minfree(char *comm, int *pid,
				 struct seq_file *seq)
{
	int err;
	int stack_free __maybe_unused, min_stack_free = THREAD_SIZE,
				       min_pid = 0;
	struct task_struct *g, *task, *err_task = NULL, *prev_task = NULL, *min_task = NULL;

	if (comm)
		comm[0] = 0;

	if (!rte_tasklist_read_trylock())
		return -EBUSY;

	for_each_process_thread(g, task) {
		if (!virt_addr_valid(task)) {
			min_stack_free = -EFAULT;
			err_task = task;
			goto stackfree_return;
		}
		if (!try_get_task_stack(task))
			continue;

		err = check_task_stack_consistence(task);
		if (err) {
			min_task = task;
			min_stack_free = err;
			min_pid = task_pid_nr(task);
			put_task_stack(task);
			goto stackfree_return;
		}
#if defined(CONFIG_DEBUG_STACK_USAGE)
		stack_free = stack_not_used(task);
		if (seq) {
			seq_printf(
				seq,
				"%-16s (%5d) stack depth: %5lu (%5u bytes left)\n",
				task->comm, task_pid_nr(task),
				THREAD_SIZE - stack_free, stack_free);
		}
		if (stack_free < min_stack_free) {
			min_task = task;
			min_stack_free = stack_free;
			min_pid = task_pid_nr(task);
		}
		prev_task = task;
#endif /*--- #if defined(CONFIG_DEBUG_STACK_USAGE) ---*/
		put_task_stack(task);
	}
stackfree_return:
	if (min_task && comm)
		strscpy(comm, min_task->comm, TASK_COMM_LEN);
	rte_tasklist_read_unlock();
	if (pid)
		*pid = min_pid;
	if (err_task) {
		pr_emerg("%s: FATAL ERROR: bad task-pointer %p\n", __func__, task);
		if (prev_task)
			pr_emerg("%s: previous task: %s %pS %64ph\n", __func__, prev_task->comm, prev_task, prev_task);
	}
	return min_stack_free;
}

/**
 * @brief stack checking
 * @param task == NULL over all threads
 */
void avm_stack_check(struct task_struct *task)
{
	char comm[TASK_COMM_LEN];
	int min_stack_free, pid;

	if (virt_addr_valid(task)) {
		if (!try_get_task_stack(task)) {
			pr_emerg("ERROR: no refcount on %s (%d) (stack=%pS)\n",
				 task->comm, task_pid_nr(task), task_stack_page(task));
			return;
		}
		check_task_stack_consistence(task);
		put_task_stack(task);
		return;
	}
	min_stack_free = get_taskstack_minfree(comm, &pid, NULL);
	switch (min_stack_free) {
	case -EBUSY:
	case -EFAULT:
	case -EINVAL:
		break;
	default:
		if (comm[0]) {
			pr_emerg(
				"%s (%d) used greatest stack depth: %6u bytes left\n",
				comm, pid, min_stack_free);
		}
		break;
	}
}

/**
 */
static unsigned long check_task_area(struct task_struct *task,
				     unsigned long addr, char *comm,
				     unsigned int commlen)
{
	if ((addr >= (unsigned long)task) &&
	    (addr < (unsigned long)(task + 1))) {
		if (comm)
			snprintf(comm, commlen, "task_struct(%s)", task->comm);
		return (unsigned long)task;
	}
	return 0;
}

/**
 */
static unsigned long check_stack_area(struct task_struct *task,
				      unsigned long addr, char *comm,
				      unsigned int commlen)
{
	unsigned long stack = (unsigned long)task_stack_page(task);

	/*--- pr_err("%s: %u: %s: %lx %lx\n", __func__, __LINE__, task->comm, stack, addr); ---*/
	if ((addr >= stack) && (addr < (stack + THREAD_SIZE))) {
		if (comm) {
			snprintf(comm, commlen, "%s(%s)",
				 addr < (unsigned long)
				(task_thread_info(task) + 1) ?
					 "threadinfo" :
					 "stack",
				 task->comm);
		}
		return stack;
	}
	return 0;
}

/**
 * @brief check if pointer inside a task_page
 * @param	comm      task-name
 *		commlen   len of comm (please reserve 10 bytes more than TASK_COMM_LEN)
 * @return = 0  outside
 */
unsigned long get_taskstack_area(unsigned long addr, char *comm,
				 unsigned int commlen, int only_current)
{
	unsigned long start = 0;
	struct task_struct *g, *task, *prev_task = NULL, *err_task = NULL;

	if (only_current) {
		start = check_task_area(current, addr, comm, commlen);
		if (start)
			return start;
		return check_stack_area(current, addr, comm, commlen);
	}

	if (!rte_tasklist_read_trylock())
		return 0;

	for_each_process_thread(g, task) {
		if (!virt_addr_valid(task)) {
			err_task = task;
			goto end_task;
		}
		start = check_task_area(task, addr, comm, commlen);
		if (start)
			goto end_task;
		start = check_stack_area(task, addr, comm, commlen);
		if (start)
			goto end_task;
		prev_task = task;
	}
end_task:
	rte_tasklist_read_unlock();
	if (err_task) {
		pr_emerg("%s: FATAL ERROR: bad task-pointer %p\n", __func__, err_task);
		if (prev_task)
			pr_emerg("%s: previous task: %s %pS %64ph\n", __func__, prev_task->comm, prev_task, prev_task);
	}
	return start;
}

#if defined(CONFIG_DEBUG_STACK_USAGE) && defined(CONFIG_PROC_FS)
/**
 * @brief show tack-usage over all tasks
 * @param seq for proc-device
 */
static void avm_stack_all_tasks(struct seq_file *seq, void *priv)
{
	char comm[TASK_COMM_LEN];
	int min_stack_free, pid;

	if (!seq)
		return;
	min_stack_free = get_taskstack_minfree(comm, &pid, seq);
	switch (min_stack_free) {
	case -EBUSY:
		break;
	case -EFAULT:
	case -EINVAL:
		seq_printf(seq, "ERROR: %s on %s\n", comm, min_stack_free == -EFAULT ?
			   "invalid stackaddress" : "stack overflow");
		break;
	default:
		if (comm[0]) {
			seq_printf(
				seq,
				"%-16s (%5d) used greatest stack depth: %5u bytes left\n",
				comm, pid, min_stack_free);
		}
		break;
	}
}

/**
 */
static int __init avm_stack_usage_init(void)
{
	add_simple_proc_file("avm/stack_usage", NULL, avm_stack_all_tasks,
			     NULL);
	return 0;
}

late_initcall(avm_stack_usage_init);
#endif /*--- #if defined(CONFIG_DEBUG_STACK_USAGE) && defined(CONFIG_PROC_FS) ---*/
