/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
#include <linux/version.h>
#include <linux/proc_fs.h>
#include <linux/timer.h>
#include <linux/sched.h>
#include <linux/mm.h>
#include <linux/fs.h>
#include <linux/slab.h>
#include <linux/avm_profile.h>
#include <linux/avm_debug.h>
#include <linux/kallsyms.h>
#include <asm/uaccess.h>
#include <asm/performance.h>

#include "avm_profile.h"

#if defined(CONFIG_ARCH_PUMA5) || defined(CONFIG_MACH_PUMA6)
static const struct _cpucore_profile arm_cpu_config[1] = {
    { cpu_nr_offset: 0, vpe_nr: 1, next_core: NULL },
};
#else/*--- #if defined(CONFIG_ARCH_PUMA5) || defined(CONFIG_MACH_PUMA6) ---*/
static const struct _cpucore_profile arm_cpu_config[2] = {
    { cpu_nr_offset: 0, vpe_nr: 1, next_core: &arm_cpu_config[1] },
    { cpu_nr_offset: 1, vpe_nr: 1, next_core: NULL },
};
#endif/*--- #else ---*//*--- #if defined(CONFIG_ARCH_PUMA5) || defined(CONFIG_MACH_PUMA6) ---*/

/*--------------------------------------------------------------------------------*\
 * liefert Anzahl der Performance-Counter
\*--------------------------------------------------------------------------------*/
static unsigned int arm_get_performance_counter_nr(void){
    return 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
int arm_get_performance_counter_mode(char *str, unsigned int str_len, unsigned int nr __maybe_unused){
    if(str_len) str[0] = 0;
    return 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void arm_performance_counter_action(char *p __maybe_unused) {
}

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void arm_performance_counter_help(struct seq_file *seq __maybe_unused) {
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void arm_profiling_special_enable(enum _simple_profile_enable_mode on __maybe_unused, unsigned int enable_perfcnt __maybe_unused) {
#if defined(CONFIG_ARCH_PUMA5) || defined(CONFIG_MACH_PUMA6)
    if(on) {
        union __performance_monitor_control C;

        write_secure_debug_enable_register(0, 1);
        C.Register = read_p15_performance_monitor_control();
        C.Bits.CycleCounterDivider = 1; /*--- / 64 * 32 = takt / 2 ->  wie get_cycle() auf dem MIPS ---*/
        C.Bits.EvtCount0 = 0xB;  /*--- Data  cache miss ---*/
        C.Bits.EvtCount1 = 0x0;  /*--- Instruction cache miss ---*/
        C.Bits.EnableCounters      = 1;
        write_p15_performance_monitor_control(C.Register);
    }
#endif/*--- #if defined(CONFIG_ARCH_PUMA5) || defined(CONFIG_MACH_PUMA6) ---*/
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static int __init arch_arm_profiler_init(void) {

    arch_profile_ctrl.cpu_profile                   = arm_cpu_config;
    arch_profile_ctrl.performance_counter_action    = arm_performance_counter_action;
    arch_profile_ctrl.performance_counter_help      = arm_performance_counter_help;
    arch_profile_ctrl.get_performance_counter_nr    = arm_get_performance_counter_nr;
    arch_profile_ctrl.get_performance_counter_mode  = arm_get_performance_counter_mode;
    arch_profile_ctrl.profiling_special_enable      = arm_profiling_special_enable;
    return 0;
}
late_initcall(arch_arm_profiler_init);
