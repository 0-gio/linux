/*------------------------------------------------------------------------------------------*\
 *   
 *   Copyright (C) 2006 AVM GmbH <fritzbox_info@avm.de>
 *
 *   This program is free software; you can redistribute it and/or modify
 *   it under the terms of the GNU General Public License as published by
 *   the Free Software Foundation; either version 2 of the License, or
 *   (at your option) any later version.
 *
 *   This program is distributed in the hope that it will be useful,
 *   but WITHOUT ANY WARRANTY; without even the implied warranty of
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *   GNU General Public License for more details.
 *
 *   You should have received a copy of the GNU General Public License
 *   along with this program; if not, write to the Free Software
 *   Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA 
\*------------------------------------------------------------------------------------------*/

#if defined(CONFIG_AVM_WATCHDOG)
/*-----------------------------------------------------------------------------------------------*\
\*-----------------------------------------------------------------------------------------------*/
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <asm/fcntl.h>
#include <asm/ioctl.h>
#include <asm/errno.h>
#include <asm/uaccess.h>
#include <linux/wait.h>
#include <linux/poll.h>
#include <linux/timer.h>
#include <linux/sysctl.h>
#include <linux/sched.h>
#include <linux/mm.h>
#include <linux/vmalloc.h>
#include <linux/swap.h>
#include <linux/ar7wdt.h>
#include <linux/kmsg_dump.h>
#include <linux/avm_debug.h>
#include <linux/simple_proc.h>
#include <linux/avm_profile.h>
#include <linux/avm_event.h>
#include <linux/kallsyms.h>
#include <linux/avm_reboot_status.h>

/*--- #include <linux/proc_fs.h> ---*/
#include <linux/hardirq.h>
#include <linux/unistd.h>
/*--- #include <linux/devfs_fs_kernel.h> ---*/
#include <linux/fs.h>
#include <linux/delay.h>

#include <linux/mm.h>
#include <linux/vmstat.h>
#include <linux/slab.h>
#include <linux/oom.h>
#include <linux/avm_profile.h>
#include <asm/mach_avm.h>

#if LINUX_VERSION_CODE >= KERNEL_VERSION(3, 10, 0) && defined(CONFIG_MIPS)
#include <linux/avm_kernel_config.h>
#endif/*--- #if LINUX_VERSION_CODE >= KERNEL_VERSION(3, 10, 0) ---*/

#if defined(CONFIG_AVM_EVENTNODE_PUMA6) && defined(CONFIG_MACH_PUMA6) || defined(CONFIG_AVM_EVENTNODE_PUMA7) && defined(CONFIG_ARCH_AVALANCHE) 
#define REMOTE_WATCHDOG_HOST
#endif/*--- #if defined(CONFIG_AVM_EVENTNODE_PUMA6) && defined(CONFIG_MACH_PUMA6) ---*/

#if defined(AVM_WATCHDOG_DEBUG)
#define DBG(...)  printk(__VA_ARGS__)
#else /*--- #if defined(AVM_WATCHDOG_DEBUG) ---*/
#define DBG(...)  
#endif /*--- #else ---*/ /*--- #if defined(AVM_WATCHDOG_DEBUG) ---*/

#include "avm_sammel.h"
#include "ar7wdt.h"
#include "avm_profile.h"

/*--- #define DBG_TRIGGER(args...)     printk(args) ---*/
#define DBG_TRIGGER(args...)

unsigned int watchdog_in_progress;
EXPORT_SYMBOL(watchdog_in_progress);
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static struct _ar7wdt_data ar7wdt_data;
static struct timer_list ar7wdt_timer;
static struct timer_list PanicTimer;

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static void AVM_WATCHDOG_timer_handler(unsigned long data);
static struct semaphore ar7wdt_sema;
extern int ar7wdt_no_reboot;

/*--- #define WATCHDOG_LIST_TASK_STATISTIC ---*/
#if defined(WATCHDOG_LIST_TASK_STATISTIC)
static void show_task_statistic(void);
#endif/*--- #if defined(WATCHDOG_LIST_TASK_STATISTIC) ---*/
static unsigned long get_act_pagefaults(void);

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static void AVM_WATCHDOG_timer_handler_action(unsigned int idx);
volatile unsigned int AVM_WATCHDOG_locked = 0;

static DEFINE_SPINLOCK(ar7_wdt_lock);
static DEFINE_SPINLOCK(ar7_wdt_timer_lock);
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static int _AVM_WATCHDOG_atoi(char *p) {
    int value = 0;

    while(p && *p && ((*p < '0') || (*p > '9')))
        p++;

    while(p && *p) {
        if(*p >= '0' && *p <= '9') {
            value *= 10;
            value += *p - '0';
        } else {
            break;
        }
        p++;
    }
    return value;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#define AVM_WATCHDOG_DEL_TIMER    0x01
#define AVM_WATCHDOG_SET_TIMER    0x02
static void _AVM_WATCHDOG_ctrl_timer(int flags, int i) {
    unsigned long lockflags;
    struct timer_list *timer;
    unsigned long default_time;

    DBG(KERN_INFO "%s(flags=0x%x, handle=%d)\n", __func__, flags, i + 1);

    if(i == -1) {
        timer        = &ar7wdt_timer;
        default_time = WDT_DEFAULT_TIME;
        if(jiffies - ar7wdt_data.last_hw_wd_trigger > (default_time + default_time / 2) * HZ) {
            int this_cpu = get_cpu();
            printk(KERN_ERR"[%x][%s]Warning! last hw-trigger before %lu s (WDT_DEFAULT_TIME %lu s)\n", 
                    this_cpu, __func__, (jiffies - ar7wdt_data.last_hw_wd_trigger) / HZ, default_time);
            put_cpu();
        }
        ar7wdt_data.last_hw_wd_trigger = jiffies;
    } else {
        timer        = &(ar7wdt_data.appl[i].Timer);
        default_time = ar7wdt_data.appl[i].default_time;
    }
    spin_lock_irqsave(&ar7_wdt_timer_lock, lockflags);
    if(flags & AVM_WATCHDOG_DEL_TIMER) {
        del_timer(timer);
    }
    if(flags & AVM_WATCHDOG_SET_TIMER) {
        mod_timer(timer, jiffies + HZ * default_time);
    }
    spin_unlock_irqrestore(&ar7_wdt_timer_lock, lockflags);
}
/**
 */
void set_watchdog_in_progress(void){
	watchdog_in_progress++;
}
#if defined(REMOTE_WATCHDOG_HOST)
static void *wdt_remote_event_sink_handle;
static int remote_cpu_handle;
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void avm_event_wdt_remote_sink(void *private __attribute__((unused)), unsigned char *buf, unsigned int len){
    struct _avm_event_remotewatchdog event;

    if(len < sizeof(struct _avm_event_remotewatchdog)) {
        printk(KERN_ERR"%s: incompatible event len=%u sizeof=%u\n", __func__, len, 
                            sizeof(struct _avm_event_remotewatchdog)); 
        return;
    }
    memcpy(&event, buf, min(len, sizeof(event)));
	if(event.event_header.id != avm_event_id_remotewatchdog) {
        printk(KERN_ERR"%s: incompatible event (id=%u)\n", __func__, event.event_header.id); 
        return;
    }
    /*--- printk(KERN_ERR"%s: cmd %d name %s param %d\n", __func__, event.cmd, event.name, event.param);  ---*/
    switch(event.cmd) {
        case wdt_register:
            remote_cpu_handle = AVM_WATCHDOG_register(0, event.name, strlen(event.name));
            if((remote_cpu_handle >= 0) && event.param) { 
                char param[32];
                snprintf(param, sizeof(param), "%d", event.param);
                AVM_WATCHDOG_set_timeout(remote_cpu_handle, param, strlen(param));
            }
            break;
        case wdt_release:
            AVM_WATCHDOG_release(remote_cpu_handle, event.name, strlen(event.name));
            break;
        case wdt_trigger:
            AVM_WATCHDOG_trigger(remote_cpu_handle, event.name, strlen(event.name));
            break;
        default:
            printk(KERN_ERR"%s: incompatible remote_cmd(%u)\n", __func__, event.cmd); 
            break;
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
#define is_handle_from_remote_cpu(idx) (((idx+1) == remote_cpu_handle) ? 1 : 0)
#else
#define is_handle_from_remote_cpu(idx) 0
#endif/*--- #if defined(REMOTE_WATCHDOG_HOST) ---*/
static void lproc_wdt(struct seq_file *seq, void *priv);
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void AVM_WATCHDOG_init(void) {
    DBG(KERN_INFO "AVM_WATCHDOG_init:\n");
    memset(&ar7wdt_data, 0x00, sizeof(ar7wdt_data));
    ar7wdt_data.last_hw_wd_trigger = jiffies;
    sema_init(&ar7wdt_sema, 1);
	init_timer(&ar7wdt_timer);
    init_timer(&PanicTimer);


	if(ar7wdt_no_reboot == 0) {
		ar7wdt_timer.function = AVM_WATCHDOG_timer_handler;
		ar7wdt_timer.data     = -1;
		_AVM_WATCHDOG_ctrl_timer(AVM_WATCHDOG_SET_TIMER, -1);
	}
#if defined(REMOTE_WATCHDOG_HOST)
	{
	struct _avm_event_id_mask id_mask;
    wdt_remote_event_sink_handle = avm_event_sink_register("avm_event_remotewatchdog_sink",
												avm_event_build_id_mask(&id_mask, 1, avm_event_id_remotewatchdog),
												avm_event_wdt_remote_sink,
												NULL
                                                          );
    if(wdt_remote_event_sink_handle == NULL) {
        printk(KERN_ERR"%s not registered\n", __func__);
    }
	}
#endif/*--- #if defined(REMOTE_WATCHDOG_HOST) ---*/
    add_simple_proc_file( "avm/wdt", NULL, lproc_wdt, NULL);
	if(ar7wdt_no_reboot == 0) {
		ar7wdt_hw_init();
		ar7wdt_hw_trigger();
	}
}
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void AVM_WATCHDOG_deinit(void) {
    DBG(KERN_INFO "AVM_WATCHDOG_deinit:\n");
    _AVM_WATCHDOG_ctrl_timer(AVM_WATCHDOG_DEL_TIMER, -1);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int AVM_WATCHDOG_find_handle(char *name, int len __attribute__((unused))) {
    int i;
    DBG(KERN_ERR "AVM_WATCHDOG_find_handle('%s', len=%u):\n", name, len);
    for( i = 0 ; i < MAX_WDT_APPLS ; i++) {
        if(ar7wdt_data.mask & (1 << i)) {
            if(!strcmp(ar7wdt_data.appl[i].Name, name)) {
                DBG(" handle=%u\n", i + 1);
                return i + 1;
            }
        }
    }
    DBG(KERN_ERR" handle= not found\n");
    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int AVM_WATCHDOG_strip_name(char **name, int len) {
    DBG(KERN_ERR "AVM_WATCHDOG_strip_name('%s', len=%u): ", *name, len);
    while((*name)[len - 1] == '\n' || (*name)[len - 1] == '\r')
        (*name)[len - 1] = '\0', len = strlen(*name);
    len = min(len, MAX_WDT_NAME_LEN - 1);
    (*name)[len] = '\0';
    len = strlen(*name);
    DBG(KERN_INFO"-->('%s', len=%u)", *name, len);
    while(len && (**name == ' ' || **name == '\t' || **name == '\n' || **name == '\r'))
        (*name)++, len--;
    DBG(KERN_INFO"-->('%s', len=%u):\n", *name, len);
    return len;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static void AVM_WATCHDOG_timer_init_ctrl_handler(unsigned long _handle __attribute__((unused))) {
    if(ar7wdt_no_reboot == 0) {
        panic("ar7wdt_hw_reboot: init sequence hangs !\n");
    }
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int AVM_WATCHDOG_init_start(int handle __attribute__((unused)), char *name, int len __attribute__((unused))) {
    /*--- ignore handle ---*/
    unsigned int Sekunden = _AVM_WATCHDOG_atoi(name);
    if(Sekunden == 0) Sekunden = 120; /*--- 2 Minuten ---*/

	if(ar7wdt_no_reboot == 0) {
		if(!ar7wdt_hw_is_wdt_running()) {
			ar7wdt_hw_init();
			ar7wdt_hw_trigger();
		}
	}
    init_waitqueue_head(&(ar7wdt_data.appl[MAX_WDT_APPLS].wait_queue));
    ar7wdt_data.appl[MAX_WDT_APPLS].fasync         = NULL;
    ar7wdt_data.appl[MAX_WDT_APPLS].default_time   = Sekunden;
    ar7wdt_data.appl[MAX_WDT_APPLS].Timer.function = AVM_WATCHDOG_timer_init_ctrl_handler;
    ar7wdt_data.appl[MAX_WDT_APPLS].Timer.data     = MAX_WDT_APPLS + 1; /*--- handle ---*/

    init_timer(&(ar7wdt_data.appl[MAX_WDT_APPLS].Timer));

    strcpy(ar7wdt_data.appl[MAX_WDT_APPLS].Name, "init-ctrl");

#ifdef CONFIG_PRINTK
    printk(KERN_CRIT"AVM_WATCHDOG: System Init Ueberwachung %u Sekunden\n", Sekunden);
#endif /*--- #ifdef CONFIG_PRINTK ---*/
    _AVM_WATCHDOG_ctrl_timer(AVM_WATCHDOG_SET_TIMER, MAX_WDT_APPLS);
    return MAX_WDT_APPLS + 1;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int AVM_WATCHDOG_init_done(int handle, char *name __attribute__((unused)), int len __attribute__((unused))) {
#ifdef CONFIG_PRINTK
    printk("AVM_WATCHDOG: System Init Ueberwachung abgeschlossen (%lu ms noch verfuegbar)\n", 
            10 * (ar7wdt_data.appl[MAX_WDT_APPLS].Timer.expires - jiffies));
#endif /*--- #ifdef CONFIG_PRINTK ---*/
#if defined(CONFIG_AVM_SIMPLE_PROFILING)
    boot_profiling_stop();
#endif/*--- #if defined(CONFIG_AVM_SIMPLE_PROFILING) ---*/
    _AVM_WATCHDOG_ctrl_timer(AVM_WATCHDOG_DEL_TIMER, MAX_WDT_APPLS);
    return handle;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void AVM_WATCHDOG_ungraceful_release(int handle)
{
    int idx = handle - 1;
    DBG(KERN_INFO "AVM_WATCHDOG_ungraceful_release(%u)\n", handle);
    if(handle < 1 || handle > MAX_WDT_APPLS) {
        DBG(KERN_ERR "AVM_WATCHDOG_ungraceful_release(hdl=%u): invalid handle\n", handle);
        return;
    }
    if (ar7wdt_data.mask & (1 << idx)) {
		ar7wdt_data.appl[idx].crashflag = 1;
#ifdef CONFIG_PRINTK
        printk(KERN_EMERG "AVM_WATCHDOG_ungraceful_release: handle %u (%s) still registered!\n", handle, 
                          ar7wdt_data.appl[idx].Name);
#endif /*--- #ifdef CONFIG_PRINTK ---*/
    }
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int AVM_WATCHDOG_register(int handle __attribute__((unused)), char *name, int len) {
    unsigned long flags;
    int i;
    DBG(KERN_INFO "%s(%s): start\n", __func__, name);

    if(ar7wdt_no_reboot >= 2) {
        return -EINVAL; /*--- inval argument ---*/
    }
    AVM_WATCHDOG_strip_name(&name, len);

    for( i = 1 ; i < MAX_WDT_APPLS ; i++) {
        spin_lock_irqsave(&ar7_wdt_lock, flags);
        if(ar7wdt_data.mask & (1 << i)) {
            if(strcmp(ar7wdt_data.appl[i].Name, name)) {
                spin_unlock_irqrestore(&ar7_wdt_lock, flags);
                continue;
            }
			ar7wdt_data.appl[i].crashflag = 0;
            spin_unlock_irqrestore(&ar7_wdt_lock, flags);
            DBG(KERN_INFO "%s(%s): already registered (accept) handle=%u\n", __func__, name, i + 1);
            return i + 1;
        }
        spin_unlock_irqrestore(&ar7_wdt_lock, flags);
    }
    DBG(KERN_INFO "%s(%s): not yet registered\n", __func__, name);

    for( i = 1 ; i < MAX_WDT_APPLS ; i++) {
        spin_lock_irqsave(&ar7_wdt_lock, flags);
        if(ar7wdt_data.mask & (1 << i)) {
            spin_unlock_irqrestore(&ar7_wdt_lock, flags);
            continue;
        }
        ar7wdt_data.mask      |=  (1 << i);
        ar7wdt_data.triggered &= ~(1 << i);
        ar7wdt_data.requested |=  (1 << i);
        spin_unlock_irqrestore(&ar7_wdt_lock, flags);

	    init_timer(&(ar7wdt_data.appl[i].Timer));

        ar7wdt_data.appl[i].req_jiffies = jiffies;
        ar7wdt_data.appl[i].avg_trigger = 0;
        ar7wdt_data.appl[i].pagefaults  = get_act_pagefaults();
		ar7wdt_data.appl[i].crashflag   = 0;

        ar7wdt_data.appl[i].wait_condition = 0;
        init_waitqueue_head(&(ar7wdt_data.appl[i].wait_queue));
        ar7wdt_data.appl[i].fasync         = NULL;
        ar7wdt_data.appl[i].default_time   = WDT_DEFAULT_TIME;
        ar7wdt_data.appl[i].Timer.function = AVM_WATCHDOG_timer_handler;
        ar7wdt_data.appl[i].Timer.data     = i + 1; /*--- handle ---*/
        strncpy(ar7wdt_data.appl[i].Name, name, MAX_WDT_NAME_LEN);
        ar7wdt_data.appl[i].Name[MAX_WDT_NAME_LEN] = '\0';

        _AVM_WATCHDOG_ctrl_timer(AVM_WATCHDOG_SET_TIMER, i);

        DBG(KERN_INFO "%s(%s): handle=%u mask=0x%08x\n", __func__, name, i + 1, ar7wdt_data.mask);

        return i + 1;
    }
    DBG(KERN_ERR "%s(%s): not registered, too many appls\n", __func__, name);
    return -EUSERS; /*--- to many users ---*/
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
struct fasync_struct **AVM_WATCHDOG_get_fasync_ptr(int handle) {
    int idx = handle - 1;
    if(handle < 1 || handle > MAX_WDT_APPLS) {
        DBG(KERN_ERR "AVM_WATCHDOG_get_fasync_ptr(hdl=%u): invalid handle\n", handle);
        return NULL; /*--- io error ---*/
    }
    if((ar7wdt_data.mask & (1 << idx)) == 0) {
        DBG(KERN_ERR "AVM_WATCHDOG_get_fasync_ptr(hdl=%u): invalid handle (not set in mask)\n", handle);
        return NULL; /*--- io error ---*/
    }
    return &(ar7wdt_data.appl[idx].fasync);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
wait_queue_head_t *AVM_WATCHDOG_get_wait_queue(int handle) {
    int idx = handle - 1;
    if(handle < 1 || handle > MAX_WDT_APPLS) {
        DBG(KERN_ERR "AVM_WATCHDOG_get_wait_queue(hdl=%u): invalid handle\n", handle);
        return NULL; /*--- io error ---*/
    }
    if((ar7wdt_data.mask & (1 << idx)) == 0) {
        DBG(KERN_ERR "AVM_WATCHDOG_get_wait_queue(hdl=%u): invalid handle (not set in mask)\n", handle);
        return NULL; /*--- io error ---*/
    }
    return &(ar7wdt_data.appl[idx].wait_queue);
}
/**--------------------------------------------------------------------------------**\
\**--------------------------------------------------------------------------------**/
int AVM_WATCHDOG_wait_event_interruptible(int handle){
    int idx = handle - 1;
    int ret = -EINVAL;
    printk(KERN_ERR"%s(hdl=%u)\n", __func__, handle);
    if(handle < 1 || handle > MAX_WDT_APPLS) {
        printk(KERN_ERR"%s(hdl=%u): invalid handle\n", __func__, handle);
        return ret; /*--- io error ---*/
    }
    if((ar7wdt_data.mask & (1 << idx)) == 0) {
        printk(KERN_ERR"%s(hdl=%u): invalid handle (not set in mask)\n", __func__, handle);
        return ret; /*--- io error ---*/
    }
    ret = wait_event_interruptible(ar7wdt_data.appl[idx].wait_queue, ar7wdt_data.appl[idx].wait_condition);
    ar7wdt_data.appl[idx].wait_condition = 0;
    DBG(KERN_ERR"%s(hdl=%u) done\n", __func__, handle);
    return ret;
}
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int AVM_WATCHDOG_poll(int handle) {
    int idx = handle - 1;
    if(handle < 1 || handle > MAX_WDT_APPLS) {
        DBG(KERN_ERR "AVM_WATCHDOG_poll(hdl=%u): invalid handle\n", handle);
        return -EINVAL; /*--- inval argument ---*/
    }
    if((ar7wdt_data.mask & (1 << idx)) == 0) {
        DBG(KERN_ERR "AVM_WATCHDOG_poll(hdl=%u): invalid handle (not set in mask)\n", handle);
        return -EINVAL; /*--- inval argument ---*/
    }
    return (ar7wdt_data.requested & (1 << idx)) ? 1 : 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int AVM_WATCHDOG_release(int handle, char *name, int len) {
    int idx = handle - 1;
    unsigned long flags;
    DBG(KERN_INFO "%s(hdl=%u): name='%s', len=%u\n", __func__, handle, name, len);
    len = AVM_WATCHDOG_strip_name(&name, len);

    if(handle < 1 || handle > MAX_WDT_APPLS) {
        DBG(KERN_ERR "%s(hdl=%u): invalid handle\n", __func__, handle);
        return -EINVAL; /*--- inval argument ---*/
    }
    if(len) {
        if(strcmp(name, ar7wdt_data.appl[idx].Name)) {
            DBG(KERN_INFO "AVM_WATCHDOG_release(hdl=%u): name='%s', len=%u (name and handle to not correspond)\n", 
                           idx + 1, name, len);
            handle = AVM_WATCHDOG_find_handle(name, len);
            if(handle == 0) {
                DBG(KERN_ERR "%s(hdl=%u): invalid name\n", __func__, handle);
                return -EINVAL; /*--- inval argument ---*/
            }
            idx = handle - 1;
        }
    }
    spin_lock_irqsave(&ar7_wdt_lock, flags);
    if((ar7wdt_data.mask & (1 << idx)) == 0) {
        spin_unlock_irqrestore(&ar7_wdt_lock, flags);
        DBG(KERN_ERR "%s(hdl=%u): invalid handle (not set in mask)\n", __func__, handle);
        return -EINVAL; /*--- inval argument ---*/
    }
    ar7wdt_data.mask      &= ~(1 << idx);
    ar7wdt_data.requested &= ~(1 << idx);
    ar7wdt_data.states    &= ~(1 << idx);
    ar7wdt_data.triggered &= ~(1 << idx);
    spin_unlock_irqrestore(&ar7_wdt_lock, flags);

    /*--- timer stoppen ---*/
    _AVM_WATCHDOG_ctrl_timer(AVM_WATCHDOG_DEL_TIMER, idx);

    printk(KERN_ERR "%s(hdl=%u %s): success\n", __func__, handle, ar7wdt_data.appl[idx].Name);
    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int AVM_WATCHDOG_set_timeout(int handle, char *time, int len __attribute__((unused))) {
    int idx = handle - 1;
    unsigned long flags;
    if(handle < 1 || handle > MAX_WDT_APPLS) {
        DBG(KERN_ERR "%s(hdl=%u): invalid handle\n", __func__, handle);
        return -EINVAL; /*--- inval argument ---*/
    }
    spin_lock_irqsave(&ar7_wdt_lock, flags);
    if((ar7wdt_data.mask & (1 << idx)) == 0) {
        spin_unlock_irqrestore(&ar7_wdt_lock, flags);
        DBG(KERN_ERR "%s(hdl=%u): invalid handle\n", __func__, handle);
        return -EINVAL; /*--- inval argument ---*/
    }
    ar7wdt_data.appl[idx].default_time = _AVM_WATCHDOG_atoi(time) / 2; 
    spin_unlock_irqrestore(&ar7_wdt_lock, flags);

    _AVM_WATCHDOG_ctrl_timer(AVM_WATCHDOG_SET_TIMER | AVM_WATCHDOG_DEL_TIMER, idx);
    DBG(KERN_INFO "%s(hdl=%u): success (new timeout=%u)\n", __func__, handle, 
                                                                      ar7wdt_data.appl[idx].default_time);
    return handle;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static unsigned long get_act_pagefaults(void) {
    unsigned long page_faults = 0;
#if defined(CONFIG_VM_EVENT_COUNTERS) && defined(CONFIG_AVM_POWERMETER)
   struct vm_event_state new;
   __all_vm_events((unsigned long *)&new);
   page_faults = new.event[PGFAULT];
#endif/*--- #ifdef CONFIG_VM_EVENT_COUNTERS ---*/
   return page_faults;
}
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int AVM_WATCHDOG_trigger(int handle, char *time __attribute__((unused)), int len __attribute__((unused))) {
    int idx = handle - 1;
    unsigned long flags;
    
    if(ar7wdt_no_reboot >= 2) {
        return -EINVAL; /*--- inval argument ---*/
    }
    if(handle < 1 || handle > MAX_WDT_APPLS) {
        DBG(KERN_ERR "%s(hdl=%u): invalid handle\n", __func__, handle);
        return -EINVAL; /*--- inval argument ---*/
    }
    spin_lock_irqsave(&ar7_wdt_lock, flags);
    if((ar7wdt_data.mask & (1 << idx)) == 0) {
        spin_unlock_irqrestore(&ar7_wdt_lock, flags);
        DBG(KERN_ERR "%s(hdl=%u): invalid handle (not set in mask)\n", __func__, handle);
        return -EINVAL; /*--- inval argument ---*/
    }
    ar7wdt_data.triggered |=  (1 << idx);
    ar7wdt_data.states    &= ~(1 << idx);
    spin_unlock_irqrestore(&ar7_wdt_lock, flags);

    if(likely(ar7wdt_data.appl[idx].avg_trigger)) {
        ar7wdt_data.appl[idx].avg_trigger += ((signed long)((jiffies - ar7wdt_data.appl[idx].req_jiffies) - 
                                                                    ar7wdt_data.appl[idx].avg_trigger)) >> 3;
    } else {
        ar7wdt_data.appl[idx].avg_trigger = (jiffies - ar7wdt_data.appl[idx].req_jiffies);
    }
    ar7wdt_data.appl[idx].req_jiffies = jiffies;
    ar7wdt_data.appl[idx].pagefaults  = get_act_pagefaults();
    /*--- timer neu aufsetzen ---*/
    _AVM_WATCHDOG_ctrl_timer(AVM_WATCHDOG_DEL_TIMER | AVM_WATCHDOG_SET_TIMER, idx);

#if defined(WATCHDOG_LIST_TASK_STATISTIC)
    show_task_statistic();
#endif/*--- #if defined(WATCHDOG_LIST_TASK_STATISTIC) ---*/
    DBG_TRIGGER(KERN_ERR "%s(hdl=%u): %s avg_trigger = %lu success\n", __func__, handle,
                                                                                 ar7wdt_data.appl[idx].Name, 
                                                                                 ar7wdt_data.appl[idx].avg_trigger);
    return handle;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int AVM_WATCHDOG_disable(int handle __attribute__((unused)), char *time __attribute__((unused)), 
                         int len __attribute__((unused))) {
    unsigned long flags;
    int i;
    printk(KERN_CRIT "%s()\n", __func__);
    printk(KERN_INFO "registered appls:\n");
    for (i = 0; i < MAX_WDT_APPLS; i++) {
        spin_lock_irqsave(&ar7_wdt_lock, flags);
        if((ar7wdt_data.mask & (1 << i))) {
            ar7wdt_data.mask      &= ~(1 << i);
            ar7wdt_data.requested &= ~(1 << i);
            ar7wdt_data.states    &= ~(1 << i);
            ar7wdt_data.triggered &= ~(1 << i);
            spin_unlock_irqrestore(&ar7_wdt_lock, flags);
            _AVM_WATCHDOG_ctrl_timer(AVM_WATCHDOG_DEL_TIMER, i);
            printk(KERN_INFO "  hdl=%u, %s, disabled.\n", i + 1, ar7wdt_data.appl[i].Name);
        } else {
            spin_unlock_irqrestore(&ar7_wdt_lock, flags);
        }
    }
#ifndef CONFIG_MACH_BCM963138
    _AVM_WATCHDOG_ctrl_timer(AVM_WATCHDOG_DEL_TIMER, -1);
#endif
    ar7wdt_hw_deinit();
    ar7wdt_no_reboot = 3;
    return 1; /*--- sonst Endlosschleife, weil private_data == 0 ---*/
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int AVM_WATCHDOG_read(int handle, char *Buffer, int max_len) {
    unsigned long flags;
    int idx = handle - 1;
    if(handle < 1 || handle > MAX_WDT_APPLS) {
        DBG(KERN_ERR "%s(hdl=%u): invalid handle\n", __func__, handle);
        return -EINVAL; /*--- inval argument ---*/
    }
    spin_lock_irqsave(&ar7_wdt_lock, flags);
    if((ar7wdt_data.mask & (1 << idx)) == 0) {
        spin_unlock_irqrestore(&ar7_wdt_lock, flags);
        DBG(KERN_ERR "%s(hdl=%u): invalid handle (not set in mask)\n", __func__, handle);
        return -EINVAL; /*--- inval argument ---*/
    }
    if((ar7wdt_data.requested & (1 << idx)) == 0) {
        spin_unlock_irqrestore(&ar7_wdt_lock, flags);
        Buffer[0] = '\0';
        DBG(KERN_INFO "%s(hdl=%u): no request\n", __func__, handle);
        return handle;
    }
    ar7wdt_data.requested &= ~(1 << idx);
    spin_unlock_irqrestore(&ar7_wdt_lock, flags);
    max_len = min(max_len - 1, (int)sizeof("alive ?"));
    strncpy(Buffer, "alive ?", max_len);
    Buffer[max_len] = '\0';
    DBG(KERN_INFO "%s(hdl=%u): request='%s'\n", __func__, handle, Buffer);
    return handle;
}

/*--------------------------------------------------------------------------------*\
 * mode = 0: in jiffies
 * sonst in usec (aber liefere msec)
\*--------------------------------------------------------------------------------*/
static char *human_timediff(char *buf, long timediff, int mode) {
    if(mode == 0) {
        if(timediff >= 0) { 
            long msec = (timediff * 1000) / HZ;
            sprintf(buf, "%3lu.%03lu s", msec / 1000, msec % 1000);
        } else {
            strcpy(buf, "never");
        }
    } else if(mode == 1) {
        sprintf(buf, "%10lu.%03lu ms", timediff / 1000, (timediff % 1000));
    } else {
        sprintf(buf, "%10lu.%03lu us", timediff / 1000, (timediff % 1000));
    }
    return buf;
}

#if LINUX_VERSION_CODE <= KERNEL_VERSION(2, 6, 19)
#define TASK_STATE_TO_CHAR_STR "RSDTtZX"
#endif/*--- #if LINUX_VERSION_CODE <= KERNEL_VERSION(2, 6, 19) ---*/
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static unsigned char task_state(unsigned int state) {
    static const char stat_nam[] = TASK_STATE_TO_CHAR_STR;
	return state < sizeof(stat_nam) - 1 ? stat_nam[state] : '?';
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static int cmp_wdt_name(char *name) {
    int i;
    for (i = 0; i < MAX_WDT_APPLS; i++) {
        if((ar7wdt_data.mask & (1 << i))) {
            if(strcmp(name, ar7wdt_data.appl[i].Name) == 0) {
                return i + 1;
            }
        }
    }
    return 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void show_page_statistic(int now __attribute__((unused))) {
#if defined(CONFIG_VM_EVENT_COUNTERS) && defined(CONFIG_AVM_POWERMETER)
    static int lastjiffies;
    int tdiff =  (jiffies - lastjiffies);
    if(now || (tdiff > 10 * HZ)) {
        int i;
        static struct vm_event_state old;
        struct vm_event_state new;
        lastjiffies = jiffies;

        __all_vm_events((unsigned long *)&new);
        for(i = 0; i < NR_VM_EVENT_ITEMS; i++){ 
            old.event[i] = new.event[i] - old.event[i];
        }
        tdiff /= HZ;
        if(tdiff == 0) tdiff = 1;
        printk(KERN_ERR"PGIN %lu(%lu) PGOUT %lu(%lu) PGFAULT %lu(%lu) SWPIN %lu(%lu) SWPOUT %lu(%lu) PGREFILL %lu(%lu)\n", 
                new.event[PGPGIN],  old.event[PGPGIN] / tdiff,
                new.event[PGPGOUT], old.event[PGPGOUT] / tdiff,
                new.event[PGFAULT], old.event[PGFAULT] / tdiff,
                new.event[PSWPIN],  old.event[PSWPIN] / tdiff,
                new.event[PSWPOUT], old.event[PSWPOUT] / tdiff,
                new.event[PGREFILL_NORMAL], old.event[PGREFILL_NORMAL] / tdiff
            );
            memcpy(&old, &new, sizeof(old));
        }
#endif/*--- #ifdef CONFIG_VM_EVENT_COUNTERS ---*/
}
#if defined(WATCHDOG_LIST_TASK_STATISTIC)
static struct _hist_task_times {
    unsigned long stime_act;
    unsigned long utime_act;
    unsigned long stime_last;
    unsigned long utime_last;
    unsigned int pid;
    char         name[13];
    unsigned int mark;
} hist_task_times[120];

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _hist_task_times *get_histtask_by_pid(unsigned int pid, char *name) {
    static unsigned int last;
    unsigned int i;
    for(i = last; i < ARRAY_SIZE(hist_task_times); i++) {
        if(hist_task_times[i].pid == pid) {
            last = i;
            hist_task_times[i].mark = 2;
            return &hist_task_times[i];
        }
    }
    for(i = 0; i < last; i++) {
        if(hist_task_times[i].pid == pid) {
            last = i;
            hist_task_times[i].mark = 2;
            return &hist_task_times[i];
        }
    }
    /*--- Create ---*/
    for(i = 0; i < ARRAY_SIZE(hist_task_times); i++) {
        if(hist_task_times[i].mark == 0) {
            last = i;
            hist_task_times[i].utime_last = 0;
            hist_task_times[i].stime_last = 0;
            hist_task_times[i].mark = 2;
            hist_task_times[i].pid  = pid;
            strncpy(hist_task_times[i].name, name, sizeof(hist_task_times[i].name));
            return &hist_task_times[i];
        } 

    }
    printk("<error pid %d>", pid);
    return NULL;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void show_task_statistic(void) {
	struct task_struct *g, *p; 
    /*--- Summiere alle utime/stime ermittle maxrun ---*/
    static unsigned long lastjiffies;
    unsigned long flags;
    unsigned long utime_sum = 0, stime_sum = 0;
    unsigned int i;

    unsigned long tdiff =  (jiffies - lastjiffies);
    if(tdiff < 20 * HZ) {
        return;
    }
    lastjiffies = jiffies;

	read_lock_irqsave(&tasklist_lock, flags);

	do_each_thread(g, p) {
        struct _hist_task_times *pht = get_histtask_by_pid(p->pid, p->comm);
        if(pht) {
            pht->stime_act = task_stime(p);
            pht->utime_act = task_utime(p);

            utime_sum += pht->utime_act - pht->utime_last;
            stime_sum += pht->stime_act - pht->stime_last;
        }
	} while_each_thread(g, p);

	read_unlock_irqrestore(&tasklist_lock, flags);

    printk(KERN_EMERG "[%lu]%s: sum utime=%lu stime=%lu %lu (%lu %% from system - measure time %lu s)\n", 
            jiffies, __func__, 
            utime_sum, stime_sum, (utime_sum + stime_sum), ((utime_sum + stime_sum) * 100 ) / tdiff, tdiff / HZ);

    utime_sum |= 1;
    stime_sum |= 1;

    for(i = 0; i < ARRAY_SIZE(hist_task_times); i++) {
        struct _hist_task_times *pht = &hist_task_times[i];
        if(pht->mark == 2) {
            if(((pht->stime_act - pht->stime_last) * 100 > (unsigned long)stime_sum) || 
               ((pht->utime_act - pht->utime_last) * 100 > (unsigned long)utime_sum)) {
                printk(KERN_EMERG "name: %-13s pid %4d s/u %3lu %%%% %3lu %%%%)\n", 
                    pht->name, pht->pid,
                    ((pht->stime_act - pht->stime_last) * 1000) / (unsigned long)stime_sum,
                    ((pht->utime_act - pht->utime_last) * 1000) / (unsigned long)utime_sum);
            }
            pht->stime_last = pht->stime_act;
            pht->utime_last = pht->utime_act;
        }
        if(pht->mark) pht->mark--;
    }
}
#endif/*--- #if defined(WATCHDOG_LIST_TASK_STATISTIC) ---*/

volatile struct task_struct *hungingtask = NULL;
#if defined(CONFIG_MIPS) & 0
#define IS_MIPS16_EXTEND_OR_JAL(a) ((((a) >> (27 - 16)) == 30) | (((a) >> (27 - 16)) == 3))  /*--- Opcode EXTEND oder JAL ---*/
#if 0
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void print_stack(struct mm_struct *mm, unsigned long stackaddr) {
	int start = 1;
	char txtbuf[64];
	unsigned int i, value;
	for(i = 0; i < 10; i++) {
		if(__get_user(value, (unsigned int __user *)stackaddr)) {
			return;
		}
		if(__get_userinfo(txtbuf, sizeof(txtbuf), mm, value)) {
			txtbuf[0] = 0;
		}
		if(start) {
			printk(KERN_ERR"Userstack:\n");
			start = 0;
		}
		printk(KERN_ERR"%lx %x %s\n", stackaddr, value, txtbuf);
		stackaddr += 4;
	}
}
#endif
#endif
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void __sched_show_user_task(struct task_struct *task){
	char txtbuf[2][64];
	struct pt_regs *preg __maybe_unused;
	struct mm_struct *mm;
	mm = get_task_mm(task);
	if(mm == NULL) {
		printk(KERN_CONT"no usercontext\n");
		return;
	}
#if defined(CONFIG_MIPS)
	preg = ((struct pt_regs *)__KSTK_TOS(task));
#endif/*--- #if defined(CONFIG_MIPS) ---*/

#ifdef CONFIG_AVM_SIMPLE_PROFILING
	if(__get_userinfo(txtbuf[0], sizeof(txtbuf[0]), mm, KSTK_EIP(task))) {
		txtbuf[0][0] = 0;
	}
#if defined(CONFIG_MIPS)
	if(__get_userinfo(txtbuf[1], sizeof(txtbuf[1]), mm, preg->regs[31])) {
		txtbuf[1][0] = 0;
	}
#endif/*--- #if defined(CONFIG_MIPS) ---*/
#else /*--- #ifdef CONFIG_AVM_SIMPLE_PROFILING ---*/
    txtbuf[0][0] = txtbuf[1][0] = '\0';
#endif /*--- CONFIG_AVM_SIMPLE_PROFILING ---*/

	printk(KERN_CONT "\n"
#if defined(CONFIG_MIPS)
				   "\tat: %08lx v0: %08lx v1: %08lx\n"
				   "\ta0: %08lx a1: %08lx a2: %08lx a3: %08lx\n"
				   "\tt0: %08lx t1: %08lx t2: %08lx t3: %08lx\n"
				   "\tt4: %08lx t5: %08lx t6: %08lx t7: %08lx\n"
				   "\ts0: %08lx s1: %08lx s2: %08lx s3: %08lx\n"
				   "\ts4: %08lx s5: %08lx s6: %08lx s7: %08lx\n"
				   "\tt8: %08lx t9: %08lx\n"
				   "\tgp: %08lx fp: %08lx\n"
#endif/*--- #if defined(CONFIG_MIPS) ---*/
				  "\tsp:  %p (start_stack %p)\n" 
				  "\tepc: %p %s\n"
#if defined(CONFIG_MIPS)
				  "\tra:  %p %s\n",
				  preg->regs[ 1], preg->regs[ 2], preg->regs[ 3],
				  preg->regs[ 4], preg->regs[ 5], preg->regs[ 6], preg->regs[ 7], 
				  preg->regs[ 8], preg->regs[ 9], preg->regs[10], preg->regs[11], 
				  preg->regs[12], preg->regs[13], preg->regs[14], preg->regs[15], 
				  preg->regs[16], preg->regs[17], preg->regs[18], preg->regs[19], 
				  preg->regs[20], preg->regs[21], preg->regs[22], preg->regs[23], 
				  preg->regs[24], preg->regs[25], 
				  preg->regs[28], preg->regs[30]
#endif/*--- #if defined(CONFIG_MIPS) ---*/
				 ,(void *)KSTK_ESP(task), (void *)mm->start_stack, 
				  (void *)KSTK_EIP(task), txtbuf[0]
#if defined(CONFIG_MIPS)
				  ,(void *)preg->regs[31], txtbuf[1]
#endif/*--- #if defined(CONFIG_MIPS) ---*/
				  );
/*--- 	print_stack(mm, KSTK_ESP(task)); ---*/
	mmput_avm_context(mm);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static struct task_struct *watchdog_task_list(int notrigger_idx) {
    char txtbuf[2][64];
	struct task_struct *g, *p, *hungtask = NULL, *rtnl_cur = NULL;
	unsigned long flags, page_faults;
    int handle, idx, delayed = 0;
    unsigned int handle_mask = 0;
    unsigned int old_printk_status;
	unsigned long oom_score, totalpages = totalram_pages + total_swap_pages;
	
	read_lock_irqsave(&tasklist_lock, flags);
    watchdog_in_progress = 1;
    old_printk_status = printk_avm_console_bend(0); /* folgende Ausgaben seriell */
    console_verbose();
    /*--- printk("utime_sum: %lld unorm %d\n", utime_sum, unorm); ---*/
	oom_score = _oom_score(current, totalpages);
    printk(KERN_EMERG "[%x]AVM_WATCHDOG_reboot(hdl=%u, %s): reboot (current: %s pgfault %lu oom_score %lu)\n", 
                                    smp_processor_id(),
                                    notrigger_idx + 1, ar7wdt_data.appl[notrigger_idx].Name, 
                                    current->comm,
                                    current->signal->cmaj_flt, 
									oom_score
            );
    page_faults =  get_act_pagefaults();
    printk(KERN_EMERG "pagefaults absolut %lu since last %s-trigger %lu\n", 
                                                        page_faults, 
                                                        ar7wdt_data.appl[notrigger_idx].Name, 
                                                        page_faults - ar7wdt_data.appl[notrigger_idx].pagefaults);
	do_each_thread(g, p) {
        if((handle = cmp_wdt_name(p->comm)) == 0) {
			continue;
        }
        idx = handle - 1;
        handle_mask |= (1 << idx); 
		if(thread_group_leader(p)) {
			oom_score = _oom_score(current, totalpages);
			printk(KERN_EMERG "  hdl=%2u %-13s pid %4d triggered before: %s(avg %s) state %c cpu%x"
                              " pgfault %lu oom_score %lu\n", handle, 
								ar7wdt_data.appl[idx].Name, p->pid,
								human_timediff(txtbuf[0], jiffies - ar7wdt_data.appl[idx].req_jiffies, 0),
								human_timediff(txtbuf[1], ar7wdt_data.appl[idx].avg_trigger, 0),
								task_state(p->state), task_cpu(p), 
								p->signal->cmaj_flt,
								oom_score
								);
			if((notrigger_idx == idx) && (delayed == 0)) {
				delayed = 1;
				printk(KERN_EMERG " force SIGBUS for %s (pid= %d)\n", p->comm, p->pid);
				hungtask = p;
			}
		}
	} while_each_thread(g, p);

    for(idx = 0; idx < MAX_WDT_APPLS; idx++) {
        if((ar7wdt_data.mask & (1 << idx))) {
            if((handle_mask & (1 << idx)) == 0) {
                printk(KERN_EMERG "  hdl=%2u %-13s%s triggered before: %s(avg %s) %s\n", 
									 idx + 1, ar7wdt_data.appl[idx].Name,
                                     is_handle_from_remote_cpu(idx) ? " (remote)" : "",
                                     human_timediff(txtbuf[0], jiffies - ar7wdt_data.appl[idx].req_jiffies, 0),
                                     human_timediff(txtbuf[1], ar7wdt_data.appl[idx].avg_trigger, 0),
                                     is_handle_from_remote_cpu(idx)  ? "" :
									 ar7wdt_data.appl[idx].crashflag ? "maybe crashed" : ""
                                     );
            }
        }
    }
    if(hungtask) {
        printk(KERN_EMERG "ar7wdt_hw_reboot: kernel context for %s (pid= %d):\n", hungtask->comm, hungtask->pid);
        sched_show_task(hungtask);
		printk(KERN_EMERG "ar7wdt_hw_reboot: user context for %s:", hungtask->comm);
		__sched_show_user_task(hungtask);
    }
	read_unlock_irqrestore(&tasklist_lock, flags);
	/*--- printk(KERN_EMERG "ar7wdt_hw_reboot: kernel context for all blocked tasks:\n"); ---*/
	/*--- 	show_state_filter(TASK_UNINTERRUPTIBLE); ---*/
	{
		extern struct task_struct *rtnl_debug_is_locked(unsigned int *count, unsigned long *ra) __attribute__ ((weak));
		if(!IS_ERR_OR_NULL(&rtnl_debug_is_locked)) {
			unsigned int count;
			unsigned long ra;
			rtnl_cur = rtnl_debug_is_locked(&count, &ra);
			if(rtnl_cur) {
				printk(KERN_EMERG "ar7wdt_hw_reboot: RTNL_LOCK: locked by '%s' (%pS) %d waiting\n", 
										rtnl_cur->comm, 
										(void *)ra,
										count);
				printk(KERN_EMERG "ar7wdt_hw_reboot: kernel context for all blocked tasks:\n");
				show_state_filter(TASK_UNINTERRUPTIBLE);
			}
		}
	}
	avm_oom_show_memstat(rtnl_cur ? 0x1 : (0x1 | 0x2));
	printk_avm_console_bend(old_printk_status);
	ar7wdt_hw_trigger();
	return hungtask;
}
/*--------------------------------------------------------------------------------*\
 * 2 stufig:
 * context != 0: hartes wakeup des haengenden Tasks (auch wenn TASK_UNINTERRUPTIBLE)
 * context  == 0: panic
\*--------------------------------------------------------------------------------*/
static void panic_function(unsigned long context) {
    ar7wdt_hw_trigger();
    avm_debug_disable_avm_printk();
    ar7wdt_hw_trigger();
    if(context) {
        struct task_struct *hungtask = (struct task_struct *)context; 
        siginfo_t info;

        info.si_signo = SIGBUS;
        info.si_errno = ETIME;
        info.si_code  = BUS_OBJERR;
        info.si_addr  = (void *)0xEBADEBAD;

        force_sig_info(SIGBUS, &info, hungtask);
        if(hungtask->state == TASK_UNINTERRUPTIBLE) {
            printk(KERN_EMERG "ar7wdt_hw_reboot: wake up task %s (pid= %d):\n", hungtask->comm, hungtask->pid);
            wake_up_process(hungtask);
        }
        /*--- und nun noch panic verzoegert triggern ---*/
        PanicTimer.data     = 0;
        PanicTimer.function = panic_function;
        PanicTimer.expires  = jiffies + HZ * 5;
        add_timer(&PanicTimer);
    } else {
	#if defined(CONFIG_ARCH_AVALANCHE) && defined(CONFIG_AVM_WATCHDOG)
	ar7wdt_hw_reboot();
	#else
        panic("ar7wdt_hw_reboot: delayed watchdog expired\n");
	#endif
    }
}
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int AVM_WATCHDOG_reboot(int handle) {
    int idx = handle - 1;
    if(handle < 1 || handle > MAX_WDT_APPLS) {
        DBG(KERN_ERR "AVM_WATCHDOG_reboot(hdl=%u): invalid handle\n", handle);
        return -EINVAL; /*--- inval argument ---*/
    }
    if((ar7wdt_data.mask & (1 << idx)) == 0) {
        DBG(KERN_ERR "AVM_WATCHDOG_reboot(hdl=%u): invalid handle (not set in mask)\n", handle);
        return -EINVAL; /*--- inval argument ---*/
    }
    if(ar7wdt_data.states & (1 << idx)) {
        struct task_struct *hungtask;
        ar7wdt_hw_trigger();
        hungtask = watchdog_task_list(idx);
#ifdef CONFIG_SCHEDSTATS
        if (ar7wdt_no_reboot == 1) {
#if KERNEL_VERSION(2, 6, 19) >= LINUX_VERSION_CODE
            show_sched_stats();
#endif
            show_state();
        }
#endif
#if defined(CONFIG_PROC_FS)
#if defined(CONFIG_MIPS_OHIO) && defined(CONFIG_SCHEDSTATS)
        show_process_eip(ar7wdt_data.appl[idx].Name);
#endif
#endif /*--- #if defined(CONFIG_PROC_FS) ---*/
        if(ar7wdt_no_reboot == 0) {
            avm_set_reset_status(RS_SOFTWATCHDOG);
			avm_stack_check(NULL);
            AVM_WATCHDOG_deinit();
            if (PanicTimer.function == NULL) {
                PanicTimer.data     = (unsigned long)hungtask;
                PanicTimer.function = panic_function;
                PanicTimer.expires  = hungtask ? (jiffies + HZ * 1) : (jiffies + HZ * 5);
                add_timer(&PanicTimer);
            }
            return 0;
        }
    }
    printk(KERN_ERR "AVM_WATCHDOG_reboot(hdl=%u): timer not triggered\n", handle);
    return 0;
}
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static void AVM_WATCHDOG_timer_handler_action(unsigned int idx) {
    unsigned long flags;
    spin_lock_irqsave(&ar7_wdt_lock, flags);
    ar7wdt_data.states    |= 1 << idx;
    ar7wdt_data.requested |= 1 << idx;
    spin_unlock_irqrestore(&ar7_wdt_lock, flags);

    if(ar7wdt_data.appl[idx].fasync) {
        kill_fasync(&(ar7wdt_data.appl[idx].fasync), SIGIO, POLL_IN);
    } else {
        ar7wdt_data.appl[idx].wait_condition = 1;
        wake_up_interruptible(&(ar7wdt_data.appl[idx].wait_queue));
    }
    _AVM_WATCHDOG_ctrl_timer(AVM_WATCHDOG_SET_TIMER, idx);
    DBG_TRIGGER(KERN_INFO "%s(hdl=%u): timer triggered once\n", __func__, idx + 1);
}
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static void AVM_WATCHDOG_timer_handler(unsigned long _handle) {
    unsigned long flags;
    int idx, handle = (int)_handle;

    DBG(KERN_INFO "%s(hdl=%d)\n", __func__, handle);

    if(handle == -1) {
        _AVM_WATCHDOG_ctrl_timer(AVM_WATCHDOG_SET_TIMER, handle);
        ar7wdt_hw_trigger();
        return;
    }
    if(handle < 1 || handle > MAX_WDT_APPLS) {
        DBG(KERN_ERR "%s(hdl=%u): invalid handle\n", __func__, handle);
        return;
    }
    idx = handle - 1;

    spin_lock_irqsave(&ar7_wdt_lock, flags);
    if((ar7wdt_data.mask & (1 << idx)) == 0) {
        spin_unlock_irqrestore(&ar7_wdt_lock, flags);
        DBG(KERN_ERR "%s(hdl=%u): invalid handle\n", __func__, handle);
        return;
    }
    if(ar7wdt_data.states & (1 << idx)) {
        spin_unlock_irqrestore(&ar7_wdt_lock, flags);
        DBG(KERN_INFO "%s(hdl=%u): timer triggered twice (reboot)\n", __func__, handle);
        AVM_WATCHDOG_reboot(handle);
        return;
    }
    spin_unlock_irqrestore(&ar7_wdt_lock, flags);
    _AVM_WATCHDOG_ctrl_timer(AVM_WATCHDOG_DEL_TIMER, idx);
    AVM_WATCHDOG_timer_handler_action(idx);
    return;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void AVM_WATCHDOG_emergency_retrigger(void) {
    ar7wdt_hw_trigger();
}
EXPORT_SYMBOL(AVM_WATCHDOG_emergency_retrigger);
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void lproc_wdt(struct seq_file *seq, void *priv __attribute__((unused))){
    int idx;
    char txtbuf[2][64];
	struct task_struct *g, *p; 
    unsigned long flags;
    unsigned int handle ,handle_mask = 0;
	unsigned long oom_score, totalpages = totalram_pages + total_swap_pages;


	read_lock_irqsave(&tasklist_lock, flags);
	do_each_thread(g, p) {
        if((handle = cmp_wdt_name(p->comm)) == 0) {
			continue;
        }
        idx = handle - 1;
        handle_mask |= (1 << idx);
		oom_score = _oom_score(current, totalpages);
        seq_printf(seq, "hdl=%2u %-13s pid %4d triggered before: %s(avg %s) state: %c cpu%x pgfault %lu oom_score %lu\n"
                            ,handle, 
                            ar7wdt_data.appl[idx].Name, p->pid,
                            human_timediff(txtbuf[0], jiffies - ar7wdt_data.appl[idx].req_jiffies, 0),
                            human_timediff(txtbuf[1], ar7wdt_data.appl[idx].avg_trigger, 0),
                            task_state(p->state), task_cpu(p), 
                            p->signal->cmaj_flt,
							oom_score
							);
	} while_each_thread(g, p);

	read_unlock_irqrestore(&tasklist_lock, flags);
    for(idx = 0; idx < MAX_WDT_APPLS; idx++) {
        if((ar7wdt_data.mask & (1 << idx))) {
            if((handle_mask & (1 << idx)) == 0) {
                seq_printf(seq, "hdl=%2u %-13s%s triggered before: %s(avg %s) %s\n", idx + 1, 
                                     ar7wdt_data.appl[idx].Name,
                                     is_handle_from_remote_cpu(idx) ? " (remote)" : "",
                                     human_timediff(txtbuf[0], jiffies - ar7wdt_data.appl[idx].req_jiffies, 0),
                                     human_timediff(txtbuf[1], ar7wdt_data.appl[idx].avg_trigger, 0),
                                     is_handle_from_remote_cpu(idx)  ? "" :
									 ar7wdt_data.appl[idx].crashflag ? "maybe crashed" : ""
									);
			}
		}
	}
}
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
EXPORT_SYMBOL(AVM_WATCHDOG_register);
EXPORT_SYMBOL(AVM_WATCHDOG_release);
EXPORT_SYMBOL(AVM_WATCHDOG_set_timeout);
EXPORT_SYMBOL(AVM_WATCHDOG_trigger);
EXPORT_SYMBOL(AVM_WATCHDOG_read);
EXPORT_SYMBOL(AVM_WATCHDOG_reboot);
EXPORT_SYMBOL(AVM_WATCHDOG_poll);

#endif /*--- #if defined(CONFIG_AVM_WATCHDOG) ---*/

