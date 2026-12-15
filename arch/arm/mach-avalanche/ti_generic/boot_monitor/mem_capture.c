/*
 *
 * File Name: mem_capture.c
 * Description:
 * Code for available memory measurement for boot_monitor_drv
 *
 *  GPL LICENSE SUMMARY
 *
 *  Copyright(c) 2019 Intel Corporation. All rights reserved.
 *
 *  This program is free software; you can redistribute it and/or modify
 *  it under the terms of version 2 of the GNU General Public License as
 *  published by the Free Software Foundation.
 *
 *  This program is distributed in the hope that it will be useful, but
 *  WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program; if not, write to the Free Software
 *  Foundation, Inc., 51 Franklin St - Fifth Floor, Boston, MA 02110-1301 USA.
 *  The full GNU General Public License is included in this distribution
 *  in the file called LICENSE.GPL.
 *
 *  Contact Information:
 *    Intel Corporation
 *    2200 Mission College Blvd.
 *    Santa Clara, CA  97052
 *
 */

/*
** Available memory monitor starts when driver receive certain event or
** at driver init(if AVAILABLE_MEM_MONITOR_START_EVENT defined to BOOT_MONITOR_EVENTS_COUNT value).
** It measures available memory at regular intervals. When boot event occur
** monitor saves current statistic as boot step statistic and resets it.
*/

#include <linux/limits.h>
#include <linux/types.h>
#include <linux/timer.h>
#include <linux/jiffies.h>
#include <linux/mm.h>
#include <linux/swap.h>
#include <linux/vmstat.h>
#include <linux/math64.h>
#include <linux/proc_fs_macros.h>
#include <linux/uaccess.h>
#include <linux/math64.h>
#include <asm/div64.h>
#include <asm/page.h>

#include "boot_monitor.h"
#include "boot_monitor_internal.h"

/*
** Shifting value left on this value will transform it
** into equal value measured in the correspondiong
** kilo units.
*/
#define KILO_SHIFT 10

/* Enum with IDs for different thresholds in the alarm_count array */
enum
{
    MEM_CAPTURE_EMERGENCY,
    MEM_CAPTURE_ALERT,
    MEM_CAPTURE_WARNING,
    MEM_CAPTURE_THRESHOLDS_COUNT
};

#ifdef CONFIG_INTEL_BOOT_MONITOR_TIME_CAPTURE
/* Titles of events are shown on proc display */
static const char* eventsToString[] =
{
    BOOT_MONITOR_EVENTS(STRING_LITERAL_MOD, COMMA)
};
#endif

/* If this variable is true then memory polling is running  */
static bool                     is_active = false;

/* alarmCount - amounts of different alarm: Emergency\Alert\Warning. */
static Uint64                   alarm_count[MEM_CAPTURE_THRESHOLDS_COUNT];

#ifdef CONFIG_INTEL_BOOT_MONITOR_TIME_CAPTURE
/*
** boot_mem_stat - Array that hold free memory statistic for different boot steps.
** n-th element hold statistic(min/avg/max memory)
** for time interval [n-1 boot event, n boot event]
*/
static MEM_CAPTURE_EVENT_STAT_t boot_mem_stat[BOOT_MONITOR_EVENTS_COUNT];
#endif

/* mem_capture_resolution_time_msec - time between measurements. Saved value is measured in timer interrupts(jiffies)
** while input is threated as amout of milliseconds and to convert between this two values we multiply input
** by (HZ/MSEC_PER_SEC).
*/
static Uint32                   mem_capture_resolution_time_msec = CONFIG_AVAILABLE_MEM_MONITOR_RES_TIME_MSEC;

/* Timestamp of polling start. */
static struct timespec          mem_capture_start_time;

/* Maximum work time of available memory monitor. */
static Uint64                   mem_capture_timeout_sec = CONFIG_AVAILABLE_MEM_MONITOR_TIMEOUT_SEC;

#ifdef CONFIG_INTEL_BOOT_MONITOR_TIME_CAPTURE
/* Event that will start polling. */
static BOOT_MONITOR_EVENT_e     mem_capture_start_event = (BOOT_MONITOR_EVENT_e)CONFIG_AVAILABLE_MEM_MONITOR_START_EVENT;

/* Event that will stop polling. */
static BOOT_MONITOR_EVENT_e     mem_capture_stop_event = (BOOT_MONITOR_EVENT_e)CONFIG_AVAILABLE_MEM_MONITOR_STOP_EVENT;
#endif

/* Memory statistic for time interval between last boot event and now. */
static MEM_CAPTURE_EVENT_STAT_t mem_capture_curr_free_mem_stat;

/* Timer struct for available memory polling. */
static struct timer_list        mem_capture_timer;

/* Structure for proc_create and proc_remove functions. */
static struct proc_dir_entry    *ptr_dir_entry;

#ifdef CONFIG_INTEL_BOOT_MONITOR_TIME_CAPTURE
/**************************************************************************/
/*! \fn static int boot_monitor_mem_capture_is_stamp_taken(BOOT_MONITOR_EVENT_e event)
 **************************************************************************
 *  \brief  returns true if mem statistic for specified event was captured.
 *  \param [in] event - enum of time event in the system
 *  \return 1 - stat captured, 0 - event didn't occur
 **************************************************************************/
static int boot_monitor_mem_capture_is_stamp_taken(BOOT_MONITOR_EVENT_e event)
{
    if (event < 0 || event >= BOOT_MONITOR_EVENTS_COUNT)
    {
        return (0);
    }
    if (boot_mem_stat[event].amount_of_samples != 0)
    {
        return (1);
    }
    return (0);
}

/**************************************************************************/
/*! \fn int mem_capture_event_before_stop_event(BOOT_MONITOR_EVENT_e event)
 **************************************************************************
 *  \brief  returns true if specified event comes before stop event or
 *          if stop event is unset.
 *  \param [in] event - enum of time event in the system
 *  \return 1 if sepcified event comes before stop event or
            stop event is unset, 0 otherwise
 **************************************************************************/
int mem_capture_event_before_stop_event(BOOT_MONITOR_EVENT_e event)
{
    return (event <= mem_capture_stop_event);
}

/**************************************************************************/
/*! \fn int mem_capture_event_after_start_event(BOOT_MONITOR_EVENT_e event)
 **************************************************************************
 *  \brief  Returns true if specified event comes after event.
 *          Value of mem_capture_start_event bigger or equal to
 *          BOOT_MONITOR_EVENTS_COUNT means that start event is
 *          boot_monitor_drv init.
 *  \param [in] event - enum of time event in the system
 *  \return 1 if sepcified event comes after start event, 0 otherwise
 **************************************************************************/
int mem_capture_event_after_start_event(BOOT_MONITOR_EVENT_e event)
{
    return (mem_capture_start_event == BOOT_MONITOR_EVENT_UNDEFINED || event > mem_capture_start_event);
}
#endif /* CONFIG_INTEL_BOOT_MONITOR_TIME_CAPTURE */

/**************************************************************************/
/*! \fn static int mem_capture_time_before_timeout(struct timespec *time)
 **************************************************************************
 *  \brief  returns true if specified time is smaller than timeout or
 *          if timeout is unset.
 *  \param [in] time - time to check.
 *  \return 1 if given time is smaller than timeout or timeout is unset,
 *          0 otherwise
 **************************************************************************/
static int mem_capture_time_before_timeout(struct timespec *time)
{
    return (mem_capture_timeout_sec == 0 || time->tv_sec < (mem_capture_start_time.tv_sec + mem_capture_timeout_sec));
}

/**************************************************************************/
/*! \fn static inline Uint64 get_mem_available(void)
 **************************************************************************
 *  \brief  This function measures current free available memory.
 *          si_mem_available returns amount of memory pages.
 *          << PAGE_SHIFT transofrms this value into bytes.
 *          >> KILO_SHIF transforms bytes into kilobytes.
 *  \return Available memory in kB.
 **************************************************************************/
static inline Uint64 get_mem_available(void)
{
    return (((Uint64)si_mem_available()) << (PAGE_SHIFT - KILO_SHIFT));
}

/**************************************************************************/
/*! \fn static inline void reset_current_stat(void)
 **************************************************************************
 *  \brief  This function sets min, max and sum values to current available
 *          memory and amount of samples to 1 so previously gathered
 *          data wont affect statistic for next boot event.
 *  \return VOID
 **************************************************************************/
static inline void reset_current_stat(void)
{
    mem_capture_curr_free_mem_stat.min_val = get_mem_available();
    mem_capture_curr_free_mem_stat.max_val = mem_capture_curr_free_mem_stat.min_val;
    mem_capture_curr_free_mem_stat.sum = mem_capture_curr_free_mem_stat.min_val;
    mem_capture_curr_free_mem_stat.amount_of_samples = 1;
}

/**************************************************************************/
/*! \fn static inline void check_thresholds(void)
 **************************************************************************
 *  \brief  This function checks and logs whether the given available memory
 *          value violates thresholds.
 *  \return VOID
 **************************************************************************/
static inline void check_thresholds(Uint64 total)
{
    if (total <= CONFIG_AVAILABLE_MEM_MONITOR_EMERG_THRESHOLD_KB)
    {
        printk(KERN_EMERG "Available memory monitor: memory low\n");
        alarm_count[MEM_CAPTURE_EMERGENCY]++;
    }
    else if (total <= CONFIG_AVAILABLE_MEM_MONITOR_ALERT_THRESHOLD_KB)
    {
        printk(KERN_ALERT "Available memory monitor: memory low\n");
        alarm_count[MEM_CAPTURE_ALERT]++;
    }
    else if (total <= CONFIG_AVAILABLE_MEM_MONITOR_WARN_THRESHOLD_KB)
    {
        printk(KERN_WARNING "Available memory monitor: memory low\n");
        alarm_count[MEM_CAPTURE_WARNING]++;
    }
}

/**************************************************************************/
/*! \fn static inline void update_free_mem_statisic(void)
 **************************************************************************
 *  \brief  This function updates saved min/avg/max values with new sample.
 **************************************************************************/
static inline void update_free_mem_statisic(void)
{
    Uint64 curr_free;

    curr_free = get_mem_available();
    check_thresholds(curr_free);
    if (curr_free < mem_capture_curr_free_mem_stat.min_val)
    {
        mem_capture_curr_free_mem_stat.min_val = curr_free;
    }
    mem_capture_curr_free_mem_stat.sum += curr_free;
    mem_capture_curr_free_mem_stat.amount_of_samples++;
    if (curr_free > mem_capture_curr_free_mem_stat.max_val)
    {
        mem_capture_curr_free_mem_stat.max_val = curr_free;
    }
}

/**************************************************************************/
/*! \fn static void mem_capture_timer_func(unsigned long data)
 **************************************************************************
 *  \brief  Function called by mem_capture_timer.
 *          It updates free memory statistic and sets another timer if
 *          stop conditions aren't met.
 *  \param [in] data - data passed to function by timer.
 *  \return VOID
 **************************************************************************/
static void mem_capture_timer_func(unsigned long data)
{
    struct timespec curr_time;

    get_monotonic_boottime(&curr_time);
    update_free_mem_statisic();
    if (!mem_capture_time_before_timeout(&curr_time))
    {
        is_active = false;
    }
    if (is_active)
    {
        mem_capture_timer.expires = jiffies + msecs_to_jiffies(mem_capture_resolution_time_msec);
        add_timer(&mem_capture_timer);
    }
}

#ifdef CONFIG_INTEL_BOOT_MONITOR_TIME_CAPTURE
/**************************************************************************/
/*! \fn static int mem_capture_save_event_stat(BOOT_MONITOR_EVENT_e event)
 **************************************************************************
 *  \brief Save current memory stat to specified event and reset it.
 *  \param [in] event - enum of time event in the system
 *  \return 0 if ok -1 if error
 **************************************************************************/
static int mem_capture_save_event_stat(BOOT_MONITOR_EVENT_e event)
{
    if ((event < 0) || (event >= BOOT_MONITOR_EVENTS_COUNT))
    {
        return (-1);
    }
    boot_mem_stat[event] = mem_capture_curr_free_mem_stat;
    reset_current_stat();
    if (event == CONFIG_AVAILABLE_MEM_MONITOR_BOOT_END)
    {
        mem_capture_resolution_time_msec = CONFIG_AVAILABLE_MEM_MONITOR_POST_BOOT_RES_TIME_MSEC;
    }
    return (0);
}

/**************************************************************************/
/*! \fn long set_mem_capture_stop_event(BOOT_MONITOR_EVENT_e event)
 **************************************************************************
 *  \brief This function sets mem_capture_stop_event to given event.
 *  \param [in] event - event to set.
 *  \return 0 if ok -1 if error
 **************************************************************************/
long set_mem_capture_stop_event(BOOT_MONITOR_EVENT_e event)
{
    if (event >= BOOT_MONITOR_EVENTS_COUNT &&
        event != BOOT_MONITOR_EVENT_UNDEFINED)
    {
        printk(KERN_ERR "MemCapture/set stop event IOCTL: Invalid IOCTL event has been received: event(%lu) >= BOOT_MONITOR_EVENTS_COUNT(%lu) \n", (unsigned long) event, (unsigned long) BOOT_MONITOR_EVENTS_COUNT);
        return (-1);
    }
    else
    {
        mem_capture_stop_event = event;
        return (0);
    }
}
#endif /* CONFIG_INTEL_BOOT_MONITOR_TIME_CAPTURE */

/**************************************************************************/
/*! \fn void set_mem_capture_timeout(unsigned long time_in_sec)
 **************************************************************************
 *  \brief This function sets mem_capture_timeout to given value in seconds.
 *  \param [in] time_in_sec - time to set.
 *  \return VOID
 **************************************************************************/
void set_mem_capture_timeout(unsigned long time_in_sec)
{
    mem_capture_timeout_sec = time_in_sec;
}

/**************************************************************************/
/*! \fn long set_mem_capture_resolution_time(unsigned long res_time)
 **************************************************************************
 *  \brief This function sets mem_capture_resolution_time to given
 *         time value in msec.
 *  \param [in] res_time - resolution time to set.
 *  \return 0 if ok -1 if error
 **************************************************************************/
long set_mem_capture_resolution_time(unsigned long res_time)
{
    if (res_time > 0)
    {
        mem_capture_resolution_time_msec = res_time;
        return (0);
    }
    else
    {
        printk(KERN_ERR "MemCapture/set resolution time IOCTL: argument shouldnt be 0\n");
        return (-1);
    }
}

/**************************************************************************/
/*! \fn long get_mem_capture_stat(MEM_CAPTURE_STAT_t* memStat)
 **************************************************************************
 *  \brief  This function copies mem capture stat to userspace buffer
 *          pointed by memStat.
 *  \param [out] memStat - pointer to a buffer that will contain mem capture stat.
 *  \return 0 if ok -1 if error
 **************************************************************************/
long get_mem_capture_stat(MEM_CAPTURE_STAT_t* memStat)
{
    MEM_CAPTURE_STAT_t res;

    if (NULL != memStat)
    {
#ifdef CONFIG_INTEL_BOOT_MONITOR_TIME_CAPTURE
        memcpy(res.boot, boot_mem_stat, sizeof(res.boot));
        if (boot_mem_stat[CONFIG_AVAILABLE_MEM_MONITOR_BOOT_END].amount_of_samples != 0)
        {
            res.post_boot = mem_capture_curr_free_mem_stat;
        }
        else
        {
            memset(&res.post_boot, 0, sizeof(res.post_boot));
        }
#else
        res.post_boot = mem_capture_curr_free_mem_stat;
#endif
        if (copy_to_user((void*)memStat, (void*)&res, sizeof(res)))
        {
            printk(KERN_ERR "MemCapture/get stat IOCTL: failed to copy to user\n");
            return (-1);
        }
        return (0);
    }

    printk(KERN_ERR "MemCapture/get stat IOCTL: received NULL pointer\n");
    return (-1);
}


/**************************************************************************/
/*! \fn static void mem_capture_start_polling(void)
 **************************************************************************
 *  \brief This function starts polling timer. Average free memory value
 *         should be initialized with some  real value because otherwise
 *         exponentially weighted moving average formula wont work well.
 *  \return VOID
 **************************************************************************/
void mem_capture_start_polling(void)
{
    reset_current_stat();
    is_active = true;
    get_monotonic_boottime(&mem_capture_start_time);
    mem_capture_timer.expires = jiffies + msecs_to_jiffies(mem_capture_resolution_time_msec);
    add_timer(&mem_capture_timer);
}

/**************************************************************************/
/*! \fn long set_mem_capture_active(unsigned long set_active)
 **************************************************************************
 *  \brief  This function starts or stop available memory monitor.
 *  \param [in] set_active - 1 to start monitor, 0 to stop.
 *  \return 0 if ok -1 if error
 **************************************************************************/
long set_mem_capture_active(unsigned long set_active)
{
    if (is_active && set_active == 0)
    {
        is_active = false;
        return (0);
    }
    if (is_active == false && set_active)
    {
        mem_capture_start_polling();
        return (0);
    }
    return (-1);
}

#ifdef CONFIG_INTEL_BOOT_MONITOR_TIME_CAPTURE
/**************************************************************************/
/*! \fn int mem_capture_handle_event(BOOT_MONITOR_EVENT_e event)
 **************************************************************************
 *  \brief  Handling of occured event: it includes saving event stat(if
 *          necessary) and polling start(if necessary)
 *  \param [in] event - enum of time event in the system
 *  \return 0 if ok -1 if error
 **************************************************************************/
int mem_capture_handle_event(BOOT_MONITOR_EVENT_e event)
{
    if (event < 0 || event >= BOOT_MONITOR_EVENTS_COUNT)
    {
        return (-1);
    }
    if (is_active)
    {
        mem_capture_save_event_stat(event);
    }
    if (is_active == false &&
        mem_capture_start_event < BOOT_MONITOR_EVENTS_COUNT &&
        event == mem_capture_start_event)
    {
        mem_capture_start_polling();
    }
    if (event == CONFIG_AVAILABLE_MEM_MONITOR_STOP_EVENT)
    {
        is_active = false;
    }
    return (0);
}
#endif

/**************************************************************************/
/*! \fn static int put_coma_separated_unsigned_number(struct seq_file *m, Uint64 val, char *suffix)
 **************************************************************************
 *  \brief  This function prints given number with right three digits
 *          separated with comma and followed by suffix.
 *  \param [in] m - seq_file for print.
 *  \param [in] val - number to print.
 *  \param [in] suffix - suffix to print.
 *  \return 0 if ok -1 if error
 **************************************************************************/
static int put_coma_separated_unsigned_number(struct seq_file *m, Uint64 val, char *suffix)
{
    Uint64 quotient;
    Uint64 remainder;

    if (m == NULL)
    {
        return (-1);
    }
    quotient = div64_u64_rem(val, 1000, &remainder);
    if (suffix)
    {
        seq_printf(m, "%3llu,%03llu%s", quotient, remainder, suffix);
    }
    else
    {
        seq_printf(m, "%3llu,%03llu", quotient, remainder);
    }
    return (0);
}

/**************************************************************************/
/*! \fn int boot_monitor_mem_capture_dump(struct seq_file *m, void *v)
 **************************************************************************
 *  \brief  procfs read handler.
 *  \return 0 if ok -1 if error
 **************************************************************************/
int boot_monitor_mem_capture_dump(struct seq_file *m, void *v)
{
#ifdef CONFIG_INTEL_BOOT_MONITOR_TIME_CAPTURE
    int     id;
    Uint64  min = ULLONG_MAX;
    Uint64  max = 0;
    struct timespec tmp;
#endif

    seq_printf(m, "\n-----------------------------------------------------------\n\n");
    seq_printf(m, "                   Boot Monitor information\n");
    seq_printf(m, "\n-----------------------------------------------------------\n\n");
#ifdef CONFIG_INTEL_BOOT_MONITOR_TIME_CAPTURE
    seq_printf(m, " * Time measurement starts with kernel initialization,\n");
    seq_printf(m, "   Bootram & UBoot boot times are not measured.\n");
#endif
    seq_printf(m, " * Memory measurement starts with kernel initialization,\n");
    seq_printf(m, "   Memory information are calculated using Kernel available memory (MemAvailable)\n");
    seq_printf(m, "\n-----------------------------------------------------------\n\n");
#ifdef CONFIG_INTEL_BOOT_MONITOR_TIME_CAPTURE
    seq_printf(m, " %-35s%-15s%-33s\n\n", "Name", "Boot time", "Available Memory (Min / Max / Avg)");
    for (id = 0; id < BOOT_MONITOR_EVENTS_COUNT; id++)
    {
        if (boot_monitor_time_capture_get_timestamp(id, &tmp) ||
            (tmp.tv_sec == 0 && tmp.tv_nsec == 0))
        {
            seq_printf(m, " %-35s%6s\n", eventsToString[id], "N/A");
        }
        else
        {
            seq_printf(m, " %-35s%6d.%-3d%-5s", eventsToString[id], (int)(tmp.tv_sec), (int)(tmp.tv_nsec/NSEC_PER_CENTISEC), " sec");
            if (boot_monitor_mem_capture_is_stamp_taken(id))
            {
                put_coma_separated_unsigned_number(m, boot_mem_stat[id].min_val, " kB ");
                put_coma_separated_unsigned_number(m, boot_mem_stat[id].max_val, " kB ");
                put_coma_separated_unsigned_number(m, div64_u64(boot_mem_stat[id].sum, boot_mem_stat[id].amount_of_samples), " kB");
                if (boot_mem_stat[id].min_val < min)
                {
                    min = boot_mem_stat[id].min_val;
                }
                if (boot_mem_stat[id].max_val > max)
                {
                    max = boot_mem_stat[id].max_val;
                }
            }
            seq_printf(m, "\n");
        }
    }
#endif
    seq_printf(m, "\nAvailable Memory Information:\n");
    seq_printf(m, "-----------------------------\n");
#ifdef CONFIG_INTEL_BOOT_MONITOR_TIME_CAPTURE
    seq_printf(m, "Boot time available Memory (Min / Max): ");
    if (min != (Uint64)(-1) || max != 0)
    {
        put_coma_separated_unsigned_number(m, min, " kB  / ");
        put_coma_separated_unsigned_number(m, max, " kB\n");
    }
    else
    {
        seq_printf(m, "N/A\n");
    }
#endif
    seq_printf(m, "Post boot available Memory (Min / Max / Avg): ");
    if (mem_capture_curr_free_mem_stat.amount_of_samples == 0)
    {
        seq_printf(m, "N/A\n");
    }
#ifdef CONFIG_INTEL_BOOT_MONITOR_TIME_CAPTURE
    else if (boot_mem_stat[CONFIG_AVAILABLE_MEM_MONITOR_BOOT_END].amount_of_samples == 0)
    {
        seq_printf(m, "N/A\n");
    }
#endif
    else
    {
        put_coma_separated_unsigned_number(m, mem_capture_curr_free_mem_stat.min_val, " kB  / ");
        put_coma_separated_unsigned_number(m, mem_capture_curr_free_mem_stat.max_val, " kB  / ");
        put_coma_separated_unsigned_number(m, div64_u64(mem_capture_curr_free_mem_stat.sum, mem_capture_curr_free_mem_stat.amount_of_samples), " kB\n");
    }
    seq_printf(m, "Available Memory Alarms: Emergency: %llu ;  Alert: %llu ;  Warning: %llu\n\n", alarm_count[MEM_CAPTURE_EMERGENCY], alarm_count[MEM_CAPTURE_ALERT], alarm_count[MEM_CAPTURE_WARNING]);
    seq_printf(m, "Memory measurement configuration:\n");
    seq_printf(m, "---------------------------------\n");
    seq_printf(m, "Memory measurement still active: %s\n", (is_active ? "Yes": "No"));
    seq_printf(m, "Memory measurement resolution time: %lu msec\n", (unsigned long int)mem_capture_resolution_time_msec);
    seq_printf(m, "Memory measurement stop event(timeout):");
#ifdef CONFIG_INTEL_BOOT_MONITOR_TIME_CAPTURE
    if (mem_capture_stop_event < BOOT_MONITOR_EVENTS_COUNT)
    {
        seq_printf(m, " %s", eventsToString[mem_capture_stop_event]);
    }
    else
    {
        seq_printf(m, " N/A");
    }
#else
    seq_printf(m, " N/A");
#endif
    if (mem_capture_timeout_sec)
    {
        seq_printf(m, " (%llu sec)\n", mem_capture_timeout_sec);
    }
    else
    {
        seq_printf(m, " (N/A)\n");
    }
    seq_printf(m, "Memory Alarms thresholds (Below kB Free MemAvailable):\n");
    seq_printf(m, "    Emergency:  ");
    put_coma_separated_unsigned_number(m, CONFIG_AVAILABLE_MEM_MONITOR_EMERG_THRESHOLD_KB, " kB\n");
    seq_printf(m, "    Alert:      ");
    put_coma_separated_unsigned_number(m, CONFIG_AVAILABLE_MEM_MONITOR_ALERT_THRESHOLD_KB, " kB\n");
    seq_printf(m, "    Warning:    ");
    put_coma_separated_unsigned_number(m, CONFIG_AVAILABLE_MEM_MONITOR_WARN_THRESHOLD_KB, " kB\n");
    return (0);
}

/* Declaration of boot_monitor_proc_fops structure for procfs entry */
DECLARE_PROCFS_READ_ENTRY(boot_monitor, boot_monitor_mem_capture_dump)

/**************************************************************************/
/*! \fn int mem_capture_init(void)
 **************************************************************************
 *  \brief  mem capture initialization.
 *
 *  \return 0 if ok -1 if error
 **************************************************************************/
int mem_capture_init(void)
{
    ptr_dir_entry = proc_create(BOOT_MONITOR_PROC_NAME , 0, NULL, &boot_monitor_proc_fops);
    if (NULL == ptr_dir_entry)
    {
        return (-1);
    }
    init_timer(&mem_capture_timer);
    mem_capture_timer.function = &mem_capture_timer_func;
    memset(alarm_count, 0, sizeof(alarm_count));
    printk(KERN_DEBUG "BOOT_MONITOR: Create proc file: /proc/%s\n", BOOT_MONITOR_PROC_NAME);
#ifdef CONFIG_INTEL_BOOT_MONITOR_TIME_CAPTURE
    memset(boot_mem_stat, 0, sizeof(boot_mem_stat));
    if (mem_capture_start_event == BOOT_MONITOR_EVENT_UNDEFINED)
    {
        mem_capture_start_polling();
    }
#else
    mem_capture_start_polling();
#endif
    return (0);
}

/**************************************************************************/
/*! \fn void mem_capture_exit(void)
 **************************************************************************
 *  \brief  mem capture exit.
 *
 *  \return VOID
 **************************************************************************/
void mem_capture_exit(void)
{
    proc_remove(ptr_dir_entry);
}
