/*
 *
 * File Name: boot_monitor_drv.c
 * Description:
 * Used to measure the boot time of certain events in the system
 * and available memory between boot events.
 *
 *  GPL LICENSE SUMMARY
 *
 *  Copyright(c) 2014-2019 Intel Corporation. All rights reserved.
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

#include <linux/kernel.h>
#include <linux/io.h>
#include <linux/version.h>
#include <linux/module.h>   /* for modules */
#include <linux/fs.h>       /* file_operations */
#include <linux/uaccess.h>  /* copy_(to,from)_user */
#include <linux/init.h>     /* module_init, module_exit */
#include <linux/cdev.h>     /* cdev utilities */
#include <linux/device.h>
#include <linux/ioctl.h>
#include <linux/proc_fs_macros.h>
#include <linux/interrupt.h>
#include <linux/kthread.h>
#include <linux/sys.h>
#include <linux/time.h>
#include <linux/compat.h>

#include "boot_monitor.h"
#include "boot_monitor_internal.h"
#include "_tistdtypes.h"

/* Used by IOCTL */

/*! \var static struct cdev * boot_monitor_cdev
    \brief Boot monitor character device */
static struct cdev *    boot_monitor_cdev;

/*! \var static dev_t boot_monitor_dev_t
    \brief Boot monitor device number */
static dev_t            boot_monitor_dev_t;

/*! \var static struct class * boot_monitor_udev_class
    \brief Boot monitor device class */
static struct class *   boot_monitor_udev_class;

static unsigned int     count = 1;

/* ******************************************************************** */
/*                                                                      */
/*                                                                      */
/*           IOCTL Implementation                                       */
/*                                                                      */
/*                                                                      */
/* ******************************************************************** */

/**************************************************************************/
/*! \fn static long boot_monitor_ioctl(struct file *filp, unsigned int cmd, unsigned long arg)
 **************************************************************************
 *  \brief This function handles device requests.
 *  \param [in] filp - the device file pointer.
 *  \param [in] cmd - the command to be performed.
 *  \param [in] arg - pointer to the user request.
 *  \return 0 on success else negative number.
 **************************************************************************/
static long boot_monitor_ioctl(struct file *filp, unsigned int cmd, unsigned long arg)
{
    long ret = 0;

    switch ( cmd ) 
    {
#ifdef CONFIG_INTEL_BOOT_MONITOR_TIME_CAPTURE
        case BOOT_MONITOR_EVENT_CMD:
        {
            ret = BM_setEventTime( (BOOT_MONITOR_EVENT_e) arg );
            break;
        }
#endif
#ifdef CONFIG_AVAILABLE_MEM_MONITOR
#ifdef CONFIG_INTEL_BOOT_MONITOR_TIME_CAPTURE
        case BOOT_MONITOR_SET_MEM_CAPTURE_STOP_EVENT_CMD:
        {
            ret = set_mem_capture_stop_event((BOOT_MONITOR_EVENT_e) arg);
            break;
        }
#endif
        case BOOT_MONITOR_SET_MEM_CAPTURE_TIMEOUT_CMD:
        {
            set_mem_capture_timeout(arg);
            break;
        }
        case BOOT_MONITOR_SET_MEM_CAPTURE_RES_TIME_CMD:
        {
            ret = set_mem_capture_resolution_time(arg);
            break;
        }
        case BOOT_MONITOR_GET_MEM_STAT_CMD:
        {
            ret = get_mem_capture_stat((MEM_CAPTURE_STAT_t*) arg);
            break;
        }
        case BOOT_MONITOR_SET_MEM_CAPTURE_ACTIVE_CMD:
        {
            ret = set_mem_capture_active(arg);
            break;
        }
#endif
        default:
        {
            printk(KERN_ERR "%s:%d Invalid IOCTL(0x%08X) has been received \n", __FUNCTION__, __LINE__, cmd);
            ret = -1;
            break;
        }
    }
    return ret;
}

/* Structure to map driver functions to kernel */
struct file_operations boot_monitor_drv_fops =
{
        .owner   = THIS_MODULE,
        .unlocked_ioctl   = boot_monitor_ioctl,
        .open    = NULL,
        .release = NULL,
};

static int __init boot_monitor_init(void)
{

    printk(KERN_DEBUG "TIME-CAPTURE: Initializing Intel(R) TIME-CAPTURE driver\n");

    if (alloc_chrdev_region(&boot_monitor_dev_t, 0, count, BOOT_MONITOR_DEV_NAME) < 0)
    { 
        /* count indicates how many minors we get */
        printk(KERN_ERR "%s:%d Failed to register character device region %s\n", __FUNCTION__, __LINE__, BOOT_MONITOR_DEV_NAME);
        return (-1);
    }

    if (!(boot_monitor_cdev = cdev_alloc()))
    {
        printk(KERN_ERR "%s:%d Failed to allocate character device %s\n", __FUNCTION__, __LINE__, BOOT_MONITOR_DEV_NAME);
        goto free_region;
    }

    /* Connect the file operations with the cdev */
    cdev_init(boot_monitor_cdev, &boot_monitor_drv_fops);

    /* Connect the major/minor number to the cdev  - Activates the device */
    if (cdev_add(boot_monitor_cdev, boot_monitor_dev_t, count) < 0)
    {
        printk(KERN_ERR "%s:%d Failed to add character device %s\n", __FUNCTION__, __LINE__, BOOT_MONITOR_DEV_NAME);
        goto free_cdev;
    }

    /* connection to the udev */
    /* creates a class directory under /sys/class */
    boot_monitor_udev_class = class_create(THIS_MODULE, BOOT_MONITOR_DEV_NAME);

    /* creates a class directory under /sys/class/BOOT_MONITOR_DEV_NAME named BOOT_MONITOR_DEV_NAME */
    /* creates 3 files: dev, uevent, subsystem */
    device_create(boot_monitor_udev_class, NULL, boot_monitor_dev_t, NULL, "%s", BOOT_MONITOR_DEV_NAME);

    printk(KERN_DEBUG "BOOT_MONITOR: Create device: /dev/%s\n", BOOT_MONITOR_DEV_NAME);

#ifdef CONFIG_INTEL_BOOT_MONITOR_TIME_CAPTURE
    if (time_capture_init())
    {
        printk(KERN_ERR "Boot Monitor: time_capture_init ERROR\n");
        goto free_cdev;
    }
#endif

#ifdef CONFIG_AVAILABLE_MEM_MONITOR
    if (mem_capture_init())
    {
        goto free_time_capture_proc;
    };
#endif
    return 0;

#ifdef CONFIG_AVAILABLE_MEM_MONITOR
free_time_capture_proc:
#endif
#ifdef CONFIG_INTEL_BOOT_MONITOR_TIME_CAPTURE
    time_capture_exit();
#endif
free_cdev:
    device_destroy(boot_monitor_udev_class, boot_monitor_dev_t);
    class_destroy(boot_monitor_udev_class);
    cdev_del(boot_monitor_cdev);
free_region:
    unregister_chrdev_region(boot_monitor_dev_t, count);
    return (-1);
}

static void __exit boot_monitor_exit(void)
{
#ifdef CONFIG_INTEL_BOOT_MONITOR_TIME_CAPTURE
    time_capture_exit();
#endif
#ifdef CONFIG_AVAILABLE_MEM_MONITOR
    mem_capture_exit();
#endif
    device_destroy(boot_monitor_udev_class, boot_monitor_dev_t);
    class_destroy(boot_monitor_udev_class);
    cdev_del(boot_monitor_cdev);
    unregister_chrdev_region(boot_monitor_dev_t, count);
    printk(KERN_INFO "Exit Boot Monitor Driver\n");
}

module_init(boot_monitor_init);
module_exit(boot_monitor_exit);

/* Driver identification */
MODULE_DESCRIPTION("Boot Monitor Capture Driver");
MODULE_LICENSE("GPL");
