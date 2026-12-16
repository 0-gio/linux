/*
 *
 * File Name: time_capture.c
 * Description:
 * Code for boot time measurement for Boot Monitor.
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

#include <linux/cdev.h>
#include <linux/device.h>
#include <linux/proc_fs_macros.h>
#include <linux/time.h>

#include "boot_monitor.h"
#include "boot_monitor_internal.h"
#include "_tistdtypes.h"

/*! \var static struct timespec ctimes[]
    \brief Array holding capturing times for each event
    \note index in the array is BOOT_MONITOR_EVENT_e.
*/
static struct timespec ctimes[BOOT_MONITOR_EVENTS_COUNT];

/* Structure for proc_create and proc_remove functions. */
static struct proc_dir_entry *ptr_dir_entry;

#define IS_STAMP_TAKEN(eventId)           ( (ctimes[eventId].tv_sec != 0) || (ctimes[eventId].tv_nsec != 0) )
#define SET_TIME_STAMP(eventId)           get_monotonic_boottime(&ctimes[eventId])

/*! \var static const char* eventsToString[]
    \brief A string array containing Boot Monitor event
           names that corresponds to event index.
    \note Titles of events are shown on proc display.
*/
static const char* eventsToString[] =
{
    BOOT_MONITOR_EVENTS(STRING_LITERAL_MOD, COMMA)
};

/*! \fn static int time_capture_dump(struct seq_file *m, void *v)
    \brief dump time capture boot time information */
static int time_capture_dump(struct seq_file *m, void *v)
{
    int id;

    seq_printf(m, "\n-----------------------------------------------------------\n\n");
    seq_printf(m, "                   Boot time information\n");
    seq_printf(m, "\n-----------------------------------------------------------\n\n");
    seq_printf(m, " * Time measurement starts with kernel initialization,\n   Bootram & UBoot boot times are not measured.\n");
    seq_printf(m, "\n-----------------------------------------------------------\n\n");
    seq_printf(m, "%-35s%s\n\n", " Name", " Value");
    for (id = 0; id < BOOT_MONITOR_EVENTS_COUNT; id++)
    {
        if ( IS_STAMP_TAKEN(id) )
        {
            seq_printf(m, " %-35s%d.%d %s\n", eventsToString[id], (int)(ctimes[id].tv_sec), (int)(ctimes[id].tv_nsec/NSEC_PER_CENTISEC), "sec");
        }
        else
        {
            seq_printf(m, " %-35s%s\n", eventsToString[id], "N/A");
        }
    }
    seq_printf(m, "\n-----------------------------------------------------------\n\n");
    return 0;
}

DECLARE_PROCFS_READ_ENTRY(time_capture, time_capture_dump)

/**************************************************************************/
/*! \fn int BM_setEventTime(BOOT_MONITOR_EVENT_e event)
 **************************************************************************
 *  \brief  Takes a time stamp measurement and adds it to TIME CAPTURE times db.
 *          If CONFIG_AVAILABLE_MEM_MONITOR is enabled it also starts
 *          free available memory polling timer (if received event
 *          is mem_capture start event) and saves boot step mem statistic.
 *  \param [in] event - enum value of time event in the system
 *  \return 0 if ok -1 if error
 **************************************************************************/
int BM_setEventTime(BOOT_MONITOR_EVENT_e event)
{
    /* Check if event is valid */
    if ( (event < 0) || (event >= BOOT_MONITOR_EVENTS_COUNT) )
    {
        printk(KERN_ERR "Boot monitor: received wrong event for time capture: %d, event should be 0 <= event < %d(BOOT_MONITOR_EVENTS_COUNT)\n", (int)event, (int)BOOT_MONITOR_EVENTS_COUNT);
        return -1;
    }

    if ( !IS_STAMP_TAKEN(event) )
    {
        SET_TIME_STAMP(event);
#ifdef CONFIG_AVAILABLE_MEM_MONITOR
        mem_capture_handle_event(event);
#endif
    }

    return 0;
}

/**************************************************************************/
/*! \fn int boot_monitor_time_capture_get_time_stamp(BOOT_MONITOR_EVENT_e event, struct timespec *res)
 **************************************************************************
 *  \brief Returns timestamp of specified event.
 *  \param [in] event - enum of time event in the system.
 *  \param [out] res - pointer to buffer which will hold the timestamp of the specified event.
 *  \return 0 if ok -1 if fail
 **************************************************************************/
int boot_monitor_time_capture_get_timestamp(BOOT_MONITOR_EVENT_e event, struct timespec *res)
{
    if (event < 0 || event >= BOOT_MONITOR_EVENTS_COUNT || res == NULL)
    {
        return (-1);
    }

    *res = ctimes[event];

    return (0);
}

/**************************************************************************/
/*! \fn int time_capture_init(void)
 **************************************************************************
 *  \brief  Initialize Boot Monitor time capture functionality.
 *  \return 0 if ok -1 if error
 **************************************************************************/
int time_capture_init(void)
{
    /* Initialize capturing times db */
    memset(ctimes, 0, sizeof(ctimes));
    /* Proc filesystem utilities.... */
    ptr_dir_entry = proc_create(BOOT_MONITOR_TIME_CAPTURE_PROC_NAME , 0, NULL, &time_capture_proc_fops);
    if (NULL == ptr_dir_entry)
    {
        printk(KERN_ERR "%s:%d ERROR ....\n", __FUNCTION__, __LINE__);
        return (-1);
    }
    printk(KERN_DEBUG "BOOT_MONITOR: Create proc file: /proc/%s\n", BOOT_MONITOR_TIME_CAPTURE_PROC_NAME);
    return (0);
}

/**************************************************************************/
/*! \fn void time_capture_exit(void)
 **************************************************************************
 *  \brief  Exit Boot Monitor time capture functionality.
 *  \return VOID
 **************************************************************************/
void time_capture_exit(void)
{
    proc_remove(ptr_dir_entry);
}
