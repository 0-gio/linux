/**
 */
#include <linux/kernel.h>
#include <linux/notifier.h>
#include <linux/kdebug.h>
#include <linux/reboot.h>
#include <linux/uaccess.h>
#include <linux/sched.h>
#include <asm/avm_enh/avm_enh.h>
#include <linux/version.h>
#include <linux/delay.h>

/*
 * NMI exception handler.
 */
static RAW_NOTIFIER_HEAD(nmi_chain);
/*--- #define DBG_TRC(args...) pr_err(args) ---*/
#define DBG_TRC(args...) no_printk(args)

static DEFINE_PER_CPU(struct pt_regs *, nmi_regs);
#define NO_CPU -1
atomic_t nmi_cpu = ATOMIC_INIT(NO_CPU);

/**
 */
int register_nmi_notifier(struct notifier_block *nb)
{
	return raw_notifier_chain_register(&nmi_chain, nb);
}

static unsigned char nmi_stack[NR_CPUS][THREAD_SIZE] __aligned(THREAD_SIZE);

/**
 * attention! result can be zero
 * will called in raw_notifier_call_chain()
 */
struct pt_regs *nmi_exception_get_cpustacks(int cpu)
{
	return per_cpu(nmi_regs, cpu);
}

/**
 * will called outside nmi-context
 */
static void __noreturn nmi_exception_handler(void)
{
	struct pt_regs *regs;
	unsigned int cpu;

	rmb();
	cpu = atomic_read(&nmi_cpu);
	regs = per_cpu(nmi_regs, cpu);
	per_cpu(nmi_regs, cpu) = NULL;

	bust_spinlocks(1);
	DBG_TRC("%s NMI: cpu=%d ip=%pS stack=%pS current_stack_pointer=%pS\n", __func__,
		cpu, (void *)regs->ip,
	       (void *)kernel_stack_pointer(regs), (void *)current_stack_pointer);

	raw_notifier_call_chain(&nmi_chain, cpu, regs);
	die("NMI", regs, DIE_NMI);
	machine_restart(NULL);
	/*--- prevent noreturn-gcc-warning: ---*/
	for(;;)
		;
}

static inline void *current_stack(void)
{
	return (void *)(current_stack_pointer & ~(THREAD_SIZE - 1));
}

/**
 * nmi-context
 * All online cpus have to enter this function, the last cpu will trigger nmi_exception_handler().
 * The other cpus set the per_cpu-nmiregs and never go back.
 * It's not safly possible to manage access of virtual address in nmi-context (page-fault-expection).
 * So we have to copy complete stack of last cpu and manipulate ip to jump to nmi_exception_handler() after nmi.
 * The complete die-handling now can do in nmi_exception_handler().
 *
 * attention! do not use printk - maybe deadlock.
 */
void nmi_exception_prepare(struct pt_regs *regs)
{
	static atomic_t cpus_running = ATOMIC_INIT(NR_CPUS);
	void *stack, *sp, *local_nmi_stack;
	unsigned long stack_regs_offset, stack_offset;
	int cpu = smp_processor_id();
	bool is_user;
	bool cpu_is_last;

	rmb();
	atomic_cmpxchg(&nmi_cpu, NO_CPU, cpu);
	cpu_is_last = atomic_dec_return(&cpus_running) == 0;
	wmb();

	if (!cpu_is_last) {
		unsigned wait_secs = 10;
		bool backtracing_started;

		per_cpu(nmi_regs, cpu) = regs;

		DBG_TRC("CPU%d stopped regs=%pS !!!!\n", cpu, regs);

		/* Wait for other cpus */
		mdelay(wait_secs * 1000);

		rmb();
		backtracing_started = atomic_read(&cpus_running) == 0;
		if (backtracing_started)
			for(;;)
				cpu_relax();

		/* No backtrace yet? Ouch! Then fall through */
	}

	is_user = user_mode_vm(regs);
	if (is_user) {
		stack = task_stack_page(current);
		sp = (void *)regs->sp;
	} else {
		stack = current_stack();
		sp = (void *)kernel_stack_pointer(regs);
	}
	/*--- bust_spinlocks(1); ---*/
	stack_regs_offset = (void *)regs - stack;
	stack_offset	  = sp - stack;
	local_nmi_stack = nmi_stack[cpu];
	DBG_TRC("%s %pS nmi_stack=%p comm='%s' reg_offset=%lx stack_offset=%lx\n",
		__func__, (void *)regs->ip, local_nmi_stack, current->comm,
		stack_regs_offset, stack_offset);

	memcpy(local_nmi_stack, stack, THREAD_SIZE);
	per_cpu(nmi_regs, cpu) = (struct pt_regs *)(local_nmi_stack + stack_regs_offset);

	local_irq_disable(); /*--- prevent pending irq-exceptions after nmi ---*/
	regs->ip = (unsigned long)nmi_exception_handler;
	if (is_user)
		regs->sp = (unsigned long)local_nmi_stack + stack_offset;
}
