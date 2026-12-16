/*-----------------------------------------------------------------------------------------------*\
  author: mbahr@avm.de
    LL-Protokoll Emulator (nur zum ISDN-Treiber) 
    Managed die angemeldeten ll_link-Callbacks: siehe pcmlink_main.c

\*-----------------------------------------------------------------------------------------------*/
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/interrupt.h>
#include <linux/delay.h>
#include <linux/init.h>
#include <linux/proc_fs.h>
#include <linux/sched.h>
#include <asm/uaccess.h>
#include <linux/slab.h>
#include <asm/fcntl.h>
#include <asm/ioctl.h>
#include <asm/errno.h>
#include <linux/wait.h>
#include <linux/vmalloc.h>
#include <linux/poll.h>
#include <linux/ar7wdt.h>
#include <linux/wait.h>
#include <asm/atomic.h>

#if defined(CONFIG_AVM_POWER)
#include <linux/avm_power.h>
#endif/*--- #if defined(CONFIG_AVM_POWER) ---*/

#include <linux/version.h>

#include <linux/cdev.h>
#include <asm/mach_avm.h>

#include <linux/fs.h>
#include <linux/dma-mapping.h>

#include <linux/pcmlink_ul.h>
#include <linux/avm_debug.h>

#include "pcmlink_main.h"
#include "pcmlink_ll.h"
#if defined(CONFIG_MIPS_UR8) || defined(CONFIG_ARCH_PUMA5) || defined(CONFIG_LANTIQ)
#include "mcsptdm_link.h"
#endif

#if defined(CONFIG_AVM_SIMPLE_PROFILING) 
#include <linux/avm_profile.h>
#endif/*--- #if defined(CONFIG_AVM_SIMPLE_PROFILING)  ---*/

#define PRINTK printk


/*--- #define DBG_TRC(args...)   PRINTK(args) ---*/
#define DBG_TRC(args...)
#define DBG_ERR(args...)   PRINTK(args)

/*--- #define LL_V3_STATISTIC ---*/
/*--- #define SW_IRQUBIK2         20 ---*/

#define TIME_DIFF(act, old) ((unsigned)(act) - (unsigned)(old)) 
#define MAX(a, b) ((a) > (b)) ? (a) : (b) 
#define MIN(a, b) ((a) < (b)) ? (a) : (b) 
#if defined(LL_V3_STATISTIC)
struct _ll_statistic {
    volatile unsigned long last_hardirqtrigger;
    unsigned long act_hardirqtrigger;
    unsigned long sum_hardirqtrigger;
    unsigned long tasklet_triggered;
    unsigned long max_tasklet_trigger_delay_fromhardirq;
    unsigned long sum_tasklet_trigger_delay_fromhardirq;
    unsigned long max_tasklet_delay;
    unsigned long sum_tasklet_delay;
    unsigned long max_tasklet_consumption;
    unsigned long sum_tasklet_consumption;
    unsigned int *min_stackpointer;
    volatile unsigned long hardirqtrigger_without_tasklettrigger;
    unsigned int count;
} llv3_Statistic;
#endif/*--- #if defined(LL_V3_STATISTIC) ---*/

extern void pcmroute_statistic_disp(void);

/*---  * muss regelmaessig z.B. per Timerrequest getriggert werden! (context = 0) ---*/
static void rx_thread_function(unsigned long thread_argument);

#if !defined(USE_HARDIRQ)
static DECLARE_TASKLET (rx_tasklet, rx_thread_function, 0);
#endif/*--- #if !defined(USE_HARDIRQ) ---*/

unsigned int pcmlink_ll_rxtxtrigger(void);

#if defined(CONFIG_RTC_DRV_AVM_REF_CLOCK_MODULE)
extern void *avm_rtc_register_external_interrupt(char *Name) __attribute__((weak));
extern int avm_rtc_external_interrupt(void *handle, unsigned int interval, unsigned int failed) __attribute__((weak));
extern int avm_rtc_release_external_interrupt(void *handle) __attribute__((weak));

void *(*pavm_rtc_register_external_interrupt)(char *Name);
int (*pavm_rtc_external_interrupt)(void *handle, unsigned int interval, unsigned int failed);
int (*pavm_rtc_release_external_interrupt)(void *handle);
#endif/*--- #if defined(CONFIG_RTC_DRV_AVM_REF_CLOCK_MODULE) ---*/

/*--- #define PCMLINK_MEMORY_CHECK ---*/
#if defined(PCMLINK_MEMORY_CHECK)
#define MEMFIELD_SIZE (1 << 23)
unsigned char memfield[MEMFIELD_SIZE] __attribute__((aligned(4096)));
unsigned char *memp = memfield;
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void init_memory(void) {
    memset(memfield, 0x5a, MEMFIELD_SIZE);
    __io_remap_setwriteprotect(memfield, MEMFIELD_SIZE, 1);
    __io_remap_setwriteprotect(memfield, MEMFIELD_SIZE, 0);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned char *increase_memp(unsigned char *p) {
    p++;
    if(p >= memfield + MEMFIELD_SIZE) {
        p = memfield;
    }

    return p;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void poke_memory(void) {
    /*--- static int i = 1; ---*/
    /*--- if(i++ > 1250) { ---*/
        /*--- while(i--) { ---*/
            /*--- memfield[i & 0xFF] = 0x12 + i; ---*/
            memfield[0] = 0x10;
            printk("%p: %x \n", &memfield[0], memfield[0]);
        /*--- } ---*/
    /*--- } ---*/
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void disp_memory(unsigned char *start, unsigned int len) {
    static int fault;
    unsigned int i;
    unsigned char *p = start;
    if(fault == 0) {
        printk("ERROR: MEMORY-DESTROYED: addr=%p(%p) len=%u\n", start, page_address(vmalloc_to_page(start)), len);
        for(i = 0 ;i < len; i++) {
            printk("%02x ", *p++);
        }
        printk("\n\n\n");
        /*--- fault = 1; ---*/
    }
    /*--- memset(start, 0x5A, len); ---*/
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void check_memory(void) {
    unsigned int i, len = 0;
    unsigned char *start = NULL; 
    for(i = 0; i < (1 << 15); i++) {
        if((*memp != 0x5A)) {
            if(len == 0) {
                start = memp;
            }
            len++;
        } else if(len) {
            disp_memory(start, len);
            len = 0;
        }
        memp = increase_memp(memp);
    }
    if(len) {
        disp_memory(start, len);
    }
}
#endif/*--- #if defined PCMLINK_MEMORY_CHECK ---*/
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _ll_handler {
    volatile void *read_thread;
    struct _ll_link *actlink;
    struct timer_list ControlTimer;
    /*--- int irq_count; ---*/
    unsigned long last_trigger;
    unsigned long defmax_trigger;
    unsigned long rtc_time;
    unsigned long max_consumption;
    unsigned long long cum_consumption;
    unsigned long cum_cnt;
    unsigned long max_trigger_delay;
    unsigned long min_trigger_delay;
    unsigned long max_trigger_violation;
    unsigned long violation;
    unsigned long violation_cnt;
    volatile unsigned long flags;
    unsigned int async_suspend;
    unsigned int sync_suspend;
    atomic_t   critical;
    spinlock_t lock;
#if defined(CONFIG_RTC_DRV_AVM_REF_CLOCK_MODULE)
    void *rtc_handle;
#endif/*--- #if defined(CONFIG_RTC_DRV_AVM_REF_CLOCK_MODULE) ---*/
};
static void *LL_Handle;

/*------------------------------------------------------------------------------------------*\
 * Link_Poll() muss regelmäßig getriggert werden, damit Messages auch ohne angeschalteter 
 * MCSP bearbeitet werden
\*------------------------------------------------------------------------------------------*/
void pcmlink_ll_poll(unsigned long context) {
    struct _ll_handler *ll_handle = (struct _ll_handler *) context;
    if(ll_handle->actlink->llLink_Poll)ll_handle->actlink->llLink_Poll(0);
    ll_handle->ControlTimer.function = pcmlink_ll_poll;
    ll_handle->ControlTimer.data     = (unsigned long) ll_handle;
    ll_handle->ControlTimer.expires  = jiffies + HZ / 10;
    if(LL_Handle != NULL) {
        add_timer(&ll_handle->ControlTimer);
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void pcmlink_ll_clockchange(void){
    struct _ll_handler *ll_handle = (struct _ll_handler *) LL_Handle;
    if(ll_handle == NULL) {
        return;
    }
    ll_handle->last_trigger = 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void *pcmlink_ll_init(struct _ll_link *linkcallbacks){
    struct _ll_handler *ll_handle = (struct _ll_handler *)LL_Handle;
#if defined(PCMLINK_MEMORY_CHECK)
    init_memory();
#endif/*--- #if defined(PCMLINK_MEMORY_CHECK) ---*/
    DBG_TRC("pcmlink_ll_init()\n");
    if(ll_handle) {
        DBG_ERR("pcmlink_ll_init: only one init\n");
        return NULL;
    }
    if(linkcallbacks == NULL) {
        DBG_ERR("pcmlink_ll_init: no callbacks\n");
        return NULL;
    }
    ll_handle = vmalloc(sizeof(struct _ll_handler));
    if(ll_handle == NULL) {
        DBG_ERR("pcmlink_ll_init: Could not allocate memory for ll_handle-struct.\n");
        return NULL;
    }
    memset(ll_handle, 0, sizeof(struct _ll_handler));
    ll_handle->actlink = linkcallbacks; 
    atomic_set(&ll_handle->critical, 0);
    spin_lock_init(&ll_handle->lock);
    DBG_TRC("CPU-Clk: %lu * 2 MHz\n", USEC_TO_CLK(1));
    ll_handle->defmax_trigger = (USEC_TO_CLK(ll_handle->actlink->llLink_maxdelay));
    ll_handle->rtc_time       = CLK_TO_MSEC(ll_handle->defmax_trigger / 2);
#if defined(CONFIG_RTC_DRV_AVM_REF_CLOCK_MODULE)
    if(!IS_ERR(&avm_rtc_register_external_interrupt) && &avm_rtc_register_external_interrupt) {/*--- Die Adresse der Variable muss auf Fehler und NULL geprüft werden ---*/
        pavm_rtc_register_external_interrupt = avm_rtc_register_external_interrupt;
    }
    if(!IS_ERR(&avm_rtc_release_external_interrupt) && &avm_rtc_release_external_interrupt) {/*--- Die Adresse der Variable muss auf Fehler und NULL geprüft werden ---*/
        pavm_rtc_release_external_interrupt = avm_rtc_release_external_interrupt;
    }
    if(!IS_ERR(&avm_rtc_external_interrupt) && &avm_rtc_external_interrupt) {/*--- Die Adresse der Variable muss auf Fehler und NULL geprüft werden ---*/
        pavm_rtc_external_interrupt = avm_rtc_external_interrupt;
    }
    if(pavm_rtc_register_external_interrupt && pavm_rtc_release_external_interrupt && pavm_rtc_external_interrupt) {
        PRINTK("[pcmlink]chrony-support\n");
        ll_handle->rtc_handle = pavm_rtc_register_external_interrupt("MCDMA-RX");
    }
    /*--- PRINTK("[pcmlink] %p %p %p\n", pavm_rtc_register_external_interrupt, pavm_rtc_release_external_interrupt, pavm_rtc_external_interrupt); ---*/
#endif/*--- #if defined(CONFIG_RTC_DRV_AVM_REF_CLOCK_MODULE) ---*/
    if(ll_handle->actlink->llLink_Init)ll_handle->actlink->llLink_Init();
#if !defined(USE_HARDIRQ)
    /* Starte Threads */
    tasklet_init (&rx_tasklet, rx_thread_function, (unsigned long)ll_handle);
#endif/*--- #if !defined(USE_HARDIRQ) ---*/
    LL_Handle               = ll_handle; /*--- vor dem Aufsetzen vom McBSP-Link, sonst kann Irq verloren gehen! ---*/
    init_timer(&ll_handle->ControlTimer);
    DBG_TRC("pcmlink_ll_init(%p) done\n", ll_handle);
    return ll_handle;
}

/*--------------------------------------------------------------------------------*\
 * cacheable_len: Adressebereich cacheable
 *  0 uncachable
\*--------------------------------------------------------------------------------*/
unsigned long pcmlink_ll_dsp_to_mips_addr(void * ll_Handle, unsigned long addr, unsigned int cacheable_len){
    struct _ll_handler *ll_handle = (struct _ll_handler *)ll_Handle;
    if(ll_handle) {
        if(ll_handle->actlink->llLink_DSP_HOST_ADDR) {
            return ll_handle->actlink->llLink_DSP_HOST_ADDR(addr, cacheable_len);
        }
    }
    return addr;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _pcmlink_dsp_mips *pcmlink_ll_sharedmemory(void *ll_Handle){
    struct _ll_handler *ll_handle = (struct _ll_handler *)ll_Handle;
    if(ll_Handle) {
        if(ll_handle->actlink->llLink_SharedMemory) { 
            return ll_handle->actlink->llLink_SharedMemory();
        }
    }
    return NULL;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void pcmlink_ll_activate(void *ll_Handle) {
    struct _ll_handler *ll_handle = (struct _ll_handler *) ll_Handle;
    /*--- DBG_TRC("pcmlink_ll_activate(%p)\n", ll_handle); ---*/
    if(ll_handle == NULL) {
        DBG_ERR("pcmlink_ll_activate: gave a NULL pointer!\n");
        return;
    }
    if(ll_handle->actlink->llLink_Activate)ll_handle->actlink->llLink_Activate(pcmlink_ll_rxtxtrigger);
    pcmlink_ll_poll((unsigned long)ll_handle);
}
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void pcmlink_ll_exit(void *ll_Handle) {
    struct _ll_handler *ll_handle = (struct _ll_handler *) ll_Handle;

    DBG_TRC("pcmlink_ll_exit(%p)\n", ll_handle);
    if(ll_handle == NULL) {
        DBG_ERR("pcmlink_ll_exit: gave a NULL pointer!\n");
        return;
    }
#if !defined(USE_HARDIRQ)
	tasklet_kill (&rx_tasklet);
#endif/*--- #if !defined(USE_HARDIRQ) ---*/
    pcmlink_ll_resumesuspend(1);
    if(ll_handle->actlink->llLink_Exit)ll_handle->actlink->llLink_Exit();
    if(ll_handle->actlink->llLink_Poll)ll_handle->actlink->llLink_Poll(0);

    LL_Handle = NULL;
    del_timer_sync(&ll_handle->ControlTimer);
#if defined(CONFIG_RTC_DRV_AVM_REF_CLOCK_MODULE)
    if(ll_handle->rtc_handle) {
        pavm_rtc_release_external_interrupt(ll_handle->rtc_handle);
    }
#endif/*--- #if defined(CONFIG_RTC_DRV_AVM_REF_CLOCK_MODULE) ---*/
    vfree(ll_handle);
    DBG_TRC("pcmlink_ll_exit(%p) done\n", ll_handle);
}
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void pcmlink_tasklet_control(enum _pcmlink_tasklet_control ctrl) {
    struct _ll_handler *ll_handle = (struct _ll_handler *) LL_Handle;
    int ret;
    if(ll_handle) {
        switch(ctrl) {
            case pcmlink_tasklet_control_enter_critical: {
#if defined(USE_HARDIRQ)
                if((ret = atomic_add_return(1, &ll_handle->critical)) == 1) {
#if defined(PCMLINK_FRAME_IRQ)
#if !defined(CONFIG_SMP)
#error only with SMP
#endif/*--- #if !defined(CONFIG_SMP) ---*/
                    /*--- wir duerfen die lokalen Irqs NICHT sperren: 125 usec-Frame-Irqs muessen weiterlaufen! ---*/
                    mcsptdm_linkentercritical();
#else /*--- #if defined(PCMLINK_NO_FRAME_IRQ_BLOCK) ---*/
                    unsigned long flags;
                    spin_lock_irqsave(&ll_handle->lock, flags);
                    ll_handle->flags = flags;
#endif/*--- #else  ---*//*--- #if defined(PCMLINK_NO_FRAME_IRQ_BLOCK) ---*/
#if defined(CONFIG_AVM_SIMPLE_PROFILING)
                    avm_simple_profiling_log(avm_profile_data_type_func_begin, (unsigned int)pcmlink_tasklet_control, 0);
#endif /*--- #if defined(CONFIG_AVM_SIMPLE_PROFILING) ---*/
                }
                /*--- if(ret > 1) printk("<p %d>", ret); ---*/
#else/*--- #if defined(USE_HARDIRQ) ---*/
                tasklet_disable(&rx_tasklet);
#endif/*--- #else ---*//*--- #if defined(USE_HARDIRQ) ---*/
                break;
            }
            case pcmlink_tasklet_control_leave_critical: {
#if defined(USE_HARDIRQ)
#if defined(CONFIG_AVM_SIMPLE_PROFILING)
                avm_simple_profiling_log(avm_profile_data_type_func_end, (unsigned int)pcmlink_tasklet_control, 1);
#endif /*--- #if defined(CONFIG_AVM_SIMPLE_PROFILING) ---*/
                if(atomic_sub_return(1, &ll_handle->critical) == 0) {
                    /*--- printk("<P %d>", atomic_read(&ll_handle->critical)); ---*/
#if defined(PCMLINK_FRAME_IRQ)
                    mcsptdm_linkleavecritical();
#else/*--- #if defined(PCMLINK_FRAME_IRQ) ---*/
                    spin_unlock_irqrestore(&ll_handle->lock, ll_handle->flags);
#endif/*--- #else ---*//*--- #if defined(PCMLINK_FRAME_IRQ) ---*/
                }
#else/*--- #if defined(USE_HARDIRQ) ---*/
                tasklet_enable(&rx_tasklet);
#endif/*--- #else ---*//*--- #if defined(USE_HARDIRQ) ---*/
                break;
            }
        }
    }
}
EXPORT_SYMBOL(pcmlink_tasklet_control);

/*------------------------------------------------------------------------------------------*\
 * Dies ist der Einstiegspunkt des Interrupts egal welches Modul verwendet wird
\*------------------------------------------------------------------------------------------*/
unsigned int pcmlink_ll_rxtxtrigger(void) {
    struct _ll_handler *ll_handle = (struct _ll_handler *) LL_Handle;
    if(ll_handle == NULL) {
        return 0;
    }
    /*--- ll_handle->irq_count++; ---*/
    /*--- if ((ll_handle->irq_count & 0x01) == 0) { ---*/
#if defined(LL_V3_STATISTIC)
    {
    unsigned long act_cycle;
    act_cycle = get_cycles();
    llv3_Statistic.sum_hardirqtrigger += CLK_TO_USEC(TIME_DIFF(act_cycle, llv3_Statistic.act_hardirqtrigger));
    if(llv3_Statistic.last_hardirqtrigger == 0) {
        llv3_Statistic.last_hardirqtrigger = get_cycles();
        llv3_Statistic.last_hardirqtrigger = act_cycle | 1;
    } else {
        llv3_Statistic.hardirqtrigger_without_tasklettrigger++;
    }
    llv3_Statistic.act_hardirqtrigger = act_cycle;
    }
#endif/*--- #if defined(LL_V3_STATISTIC) ---*/
#if defined(USE_HARDIRQ)
    rx_thread_function((unsigned long)ll_handle);
#else/*--- #if defined(USE_HARDIRQ) ---*/
    tasklet_hi_schedule(&rx_tasklet);
#endif/*--- #else ---*//*--- #if defined(USE_HARDIRQ) ---*/
    /*--- } ---*/

#if defined(PCMLINK_MEMORY_CHECK)
    check_memory();
#endif/*--- #if defined(PCMLINK_MEMORY_CHECK) ---*/
    return 0;
}
/*--------------------------------------------------------------------------------*\
 * ret: 1 : suspended (aber noch Irqs alle 32 msec)
 *      2 : suspended (gar kein Irq mehr)
\*--------------------------------------------------------------------------------*/
int pcmlink_ll_resumesuspend(unsigned int resume){
    struct _ll_handler *ll_handle = (struct _ll_handler *) LL_Handle;
    if(ll_handle && ll_handle->actlink->llLink_ResumeSuspend) {
        ll_handle->async_suspend = ll_handle->actlink->llLink_ResumeSuspend(resume);
        return ll_handle->async_suspend;
    }
    return 0;
}
/*--------------------------------------------------------------------------------*\
 * PCM-Bus reinitialisieren
\*--------------------------------------------------------------------------------*/
void pcmlink_ll_reinit_pcmbus(void){
    struct _ll_handler *ll_handle = (struct _ll_handler *) LL_Handle;
    if(ll_handle && ll_handle->actlink->llLink_ReinitPCMBus) {
        ll_handle->actlink->llLink_ReinitPCMBus();
    }
}

/*--------------------------------------------------------------------------------*\
 * PCM-Bus Status ausgeben (d.h. HW-Register etc.)
 * prefix:   Text zur Anzeige
 * checktdm: inklusive Ausmessen von FS und Clock. Achtung danach geht PCM-Bus nicht mehr !!!
\*--------------------------------------------------------------------------------*/
void pcmlink_ll_status_pcmbus(char *prefix, unsigned int checktdm){
    struct _ll_handler *ll_handle = (struct _ll_handler *) LL_Handle;
    if(ll_handle && ll_handle->actlink->llLink_StatusPCMBus) {
        ll_handle->actlink->llLink_StatusPCMBus(prefix, checktdm);
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void pcmlink_ll_stat(void) {
    struct _ll_handler *ll_handle = (struct _ll_handler *) LL_Handle;
    if(ll_handle == NULL) {
        return;
    }
    avm_DebugPrintf("\n");
    avm_DebugPrintf("max consumption %lu usec\n", CLK_TO_USEC(ll_handle->max_consumption));
    if(ll_handle->cum_cnt) {
        unsigned long cum_cnt = ll_handle->cum_cnt;
        /*--- long long div existiert nicht  ---*/
        while(ll_handle->cum_consumption > ((1ULL << 32) - 1)) {
            ll_handle->cum_consumption >>= 1;
            cum_cnt >>= 1;
        }
        avm_DebugPrintf("avg consumption %lu usec (measurement period %lu sec)\n", CLK_TO_USEC((unsigned long)ll_handle->cum_consumption / (cum_cnt | 1)), ll_handle->cum_cnt / 125);
    }
    avm_DebugPrintf("max well      delay between irq<->irq %lu usec\n", CLK_TO_USEC(ll_handle->max_trigger_delay));
    avm_DebugPrintf("min           delay between irq<->irq %lu usec\n", CLK_TO_USEC(ll_handle->min_trigger_delay));
    avm_DebugPrintf("max violation delay between irq<->irq %lu usec\n", CLK_TO_USEC(ll_handle->max_trigger_violation));
    avm_DebugPrintf("trigger violations %lu\n", ll_handle->violation);
    ll_handle->max_consumption       = 0;
    ll_handle->cum_consumption       = 0;
    ll_handle->cum_cnt               = 0;
    ll_handle->max_trigger_delay     = 0;
    ll_handle->min_trigger_delay     = (unsigned long)(-1);
    ll_handle->max_trigger_violation = 0;
    ll_handle->violation             = 0;
    pcmroute_statistic_disp();
}
/*------------------------------------------------------------------------------------------*\
 * Tx und Rx werden gemeinsam abgearbeitet: Vorraussetzung Framesync vom McBSP von Rx und Tx verbunden
\*------------------------------------------------------------------------------------------*/
static void rx_thread_function(unsigned long thread_argument) {
    struct _ll_handler *ll_handle = (struct _ll_handler *) thread_argument;
    unsigned long act_trigger, end_trigger, defmax_trigger, rtc_time;
    act_trigger = get_cycles();
#if defined(LL_V3_STATISTIC)

    llv3_Statistic.count++;
    if(llv3_Statistic.last_hardirqtrigger) {
        llv3_Statistic.max_tasklet_trigger_delay_fromhardirq  = MAX(llv3_Statistic.max_tasklet_trigger_delay_fromhardirq, TIME_DIFF(act_trigger, llv3_Statistic.last_hardirqtrigger)); 
        llv3_Statistic.sum_tasklet_trigger_delay_fromhardirq += CLK_TO_USEC(TIME_DIFF(act_trigger, llv3_Statistic.last_hardirqtrigger));
        llv3_Statistic.last_hardirqtrigger = 0;
    }
    llv3_Statistic.max_tasklet_delay  = MAX(llv3_Statistic.max_tasklet_delay, TIME_DIFF(act_trigger, llv3_Statistic.tasklet_triggered));  
    llv3_Statistic.sum_tasklet_delay += CLK_TO_USEC(TIME_DIFF(act_trigger, llv3_Statistic.tasklet_triggered));  
    /*--- if(llv3_Statistic.count >= 125 * 10) { ---*/
    /*---     avm_DebugPrintf("act=%u last=%u %d us\n", act_trigger, llv3_Statistic.tasklet_triggered, CLK_TO_USEC(TIME_DIFF(act_trigger, llv3_Statistic.tasklet_triggered))); ---*/
    /*--- } ---*/
    llv3_Statistic.tasklet_triggered = act_trigger;
#endif/*--- #if defined(LL_V3_STATISTIC) ---*/

    if(ll_handle->actlink->llLink_Poll)ll_handle->actlink->llLink_Poll(1);
    if(ll_handle->actlink->llLink_UpperLayer)ll_handle->actlink->llLink_UpperLayer((void *)ll_handle);

    end_trigger = get_cycles();
    ll_handle->max_consumption   = MAX(ll_handle->max_consumption, TIME_DIFF(end_trigger, act_trigger));
    ll_handle->cum_consumption  += TIME_DIFF(end_trigger, act_trigger);
    ll_handle->cum_cnt++;
    ll_handle->max_trigger_delay = MAX(ll_handle->max_trigger_delay, TIME_DIFF(act_trigger, ll_handle->last_trigger));
    ll_handle->min_trigger_delay = MIN(ll_handle->min_trigger_delay, TIME_DIFF(act_trigger, ll_handle->last_trigger));
    if(ll_handle->sync_suspend == 1) {
        defmax_trigger = ll_handle->defmax_trigger * 4; /*--- triggere nur noch alle 32 msec ---*/
        rtc_time       = CLK_TO_MSEC(TIME_DIFF(end_trigger, ll_handle->last_trigger));
        /*--- avm_DebugPrintf("<%d>", rtc_time); ---*/
    } else {
        defmax_trigger = ll_handle->defmax_trigger;
        rtc_time = ll_handle->rtc_time;
    }
    if(ll_handle->defmax_trigger && (ll_handle->max_trigger_delay >= defmax_trigger)) {
        if(ll_handle->last_trigger) {
            ll_handle->defmax_trigger = (USEC_TO_CLK(ll_handle->actlink->llLink_maxdelay)); /*--- evtl. Clk-Change ---*/
            avm_DebugPrintf("[pcmlink]error: trigger too late %lu usec (%x %x %x)\n", CLK_TO_USEC(ll_handle->max_trigger_delay), ll_handle->last_trigger, act_trigger, end_trigger);
            ll_handle->max_trigger_violation = MAX(ll_handle->max_trigger_violation, ll_handle->max_trigger_delay);
            ll_handle->violation++;
            ll_handle->violation_cnt += 4;
            if(ll_handle->violation_cnt > 800) {
                pcmlink_ll_status_pcmbus("PANIC:", 1);
                PANIC("\nTo much trigger-violation - failed pcm-framesync ???\n");
            }
            if(jiffies & ~0xF) {
                avm_DebugSignal(0);      /*--- "pushmail 2" -> ctlmgr ---*/
            }
#if defined(CONFIG_MIPS_UR8) || defined(CONFIG_ARCH_PUMA5)
            mcsptdm_linkactivate(pcmlink_ll_rxtxtrigger);  /*--- doofer patch: falls Verschiebung dadurch auftritt jetzt neu aufsetzen ---*/
#endif/*--- #if defined(CONFIG_MIPS_UR8) ---*/
#if defined(CONFIG_RTC_DRV_AVM_REF_CLOCK_MODULE)
            if(ll_handle->rtc_handle) {
                if(ll_handle->max_trigger_delay > USEC_TO_CLK(100000)) {
                    rtc_time = ll_handle->rtc_time;
                } else {
                    rtc_time = CLK_TO_MSEC(ll_handle->max_trigger_delay);
                }
                pavm_rtc_external_interrupt(ll_handle->rtc_handle, rtc_time, 1); /*--- todo: genauere Bestimmung ?  ---*/
            }
#endif/*--- #if defined(CONFIG_RTC_DRV_AVM_REF_CLOCK_MODULE) ---*/
        }
        ll_handle->max_trigger_delay = 0;
    } else {
        if(ll_handle->violation_cnt)ll_handle->violation_cnt--;
#if defined(CONFIG_RTC_DRV_AVM_REF_CLOCK_MODULE)
        if(ll_handle->rtc_handle) {
            pavm_rtc_external_interrupt(ll_handle->rtc_handle, rtc_time, 0);
        }
#endif/*--- #if defined(CONFIG_RTC_DRV_AVM_REF_CLOCK_MODULE) ---*/
    }
    if(ll_handle->sync_suspend > ll_handle->async_suspend) {
        ll_handle->last_trigger = 0;
    } else {
        ll_handle->last_trigger = act_trigger;
    }
    ll_handle->sync_suspend = ll_handle->async_suspend;
#if defined(LL_V3_STATISTIC)
    llv3_Statistic.max_tasklet_consumption = MAX(llv3_Statistic.max_tasklet_consumption, TIME_DIFF(end_trigger, act_trigger));
    llv3_Statistic.sum_tasklet_consumption += CLK_TO_USEC(TIME_DIFF(end_trigger, act_trigger));

    if(llv3_Statistic.count >= 125 * 10) {
        avm_DebugPrintf("Avg. Delay between HardIrq<->HardIrq %d us\n", llv3_Statistic.sum_hardirqtrigger / llv3_Statistic.count);
        avm_DebugPrintf("Max Delay between HardIrq<->Tasklet %d us (avg: %d us)\n", CLK_TO_USEC(llv3_Statistic.max_tasklet_trigger_delay_fromhardirq), llv3_Statistic.sum_tasklet_trigger_delay_fromhardirq / llv3_Statistic.count);
        avm_DebugPrintf("Max Delay between Tasklet<->Tasklet %d us (avg: %d us)\n", CLK_TO_USEC(llv3_Statistic.max_tasklet_delay), llv3_Statistic.sum_hardirqtrigger / llv3_Statistic.count);
        avm_DebugPrintf("Max consumption Tasklet %d us (avg: %d us)\n", CLK_TO_USEC(llv3_Statistic.max_tasklet_consumption), llv3_Statistic.sum_tasklet_consumption / llv3_Statistic.count);
        if(llv3_Statistic.hardirqtrigger_without_tasklettrigger)avm_DebugPrintf("New HarIrqTrigger before Tasklet-End %d\n", llv3_Statistic.hardirqtrigger_without_tasklettrigger);
        llv3_Statistic.max_tasklet_trigger_delay_fromhardirq = 0; 
        llv3_Statistic.sum_tasklet_trigger_delay_fromhardirq = 0;
        llv3_Statistic.sum_hardirqtrigger = 0;
        llv3_Statistic.max_tasklet_delay = 0;
        llv3_Statistic.max_tasklet_consumption = 0; llv3_Statistic.sum_tasklet_consumption = 0;
        llv3_Statistic.hardirqtrigger_without_tasklettrigger = 0;
        llv3_Statistic.count = 0;
    }
#endif/*--- #if defined(LL_V3_STATISTIC) ---*/
}
