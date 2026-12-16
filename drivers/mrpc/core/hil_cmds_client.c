/*
 *
 * hil_cmds_client.c
 * Description:
 * hil command handle mrpc client driver
 *
 *
 * GPL LICENSE SUMMARY
 *
 *  Copyright(c) 2016 Intel Corporation.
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
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program; if not, write to the Free Software
 *  Foundation, Inc., 51 Franklin St - Fifth Floor, Boston, MA 02110-1301 USA.
 *  The full GNU General Public License is included in this distribution
 *  in the file called LICENSE.GPL.
 *
 *  Contact Information:
 *  Intel Corporation
 *  2200 Mission College Blvd.
 *  Santa Clara, CA  97052
 */

#define pr_fmt(fmt) KBUILD_MODNAME ":%s:%d " fmt "\n", __func__, __LINE__

/************************************************/
/**                    Includes                 */
/************************************************/
#include <linux/platform_device.h>
#include <linux/module.h>
#include <linux/moduleparam.h>
#include <linux/kernel.h>
#include <linux/byteorder/generic.h>
#include <linux/sched.h>
#include <linux/slab.h>
#include <linux/types.h>
#include <linux/mutex.h>
#include <linux/workqueue.h>
#include <linux/err.h>
#include <linux/netdevice.h>
#include <linux/ethtool.h>
#include <linux/mrpc.h>
#include <linux/avalanche/generic/avalanche_pp_api.h>

#ifdef DEBUG
#define DBG(fmt, ...) pr_err(fmt, ##__VA_ARGS__)
#else
#define DBG(fmt, ...) pr_debug(fmt, ##__VA_ARGS__)
#endif

#define CMD_LEN 200

/************************************************/
/* PROC Functions                               */
/************************************************/
static ssize_t hil_write_cmds(struct file *file, const char *buffer, size_t count, loff_t *data);

/* driver private database */
struct hil_cmds_private {
    struct platform_device *pdev;   /* platform device */
    struct mrpc_client *mrpc;       /* mrpc client handle */
};

static struct hil_cmds_private *this;

struct hil_cmds_args {
    Int8 pp_cmd[CMD_LEN];
    unsigned int count;
};

static const struct file_operations ti_pp_proc_fops = {
    .write = hil_write_cmds
};

enum {
    HIL_CMDS_HANDLE_PROC = 0,
};

/* args must be in network byte order ! */
static inline int hil_cmds_mrpc_call(__u8 procid, struct hil_cmds_args *args)
{
    struct hil_cmds_private *priv = this;
    int ret, errcode;

    if (!priv) {
        pr_err("ERROR: mrpc hill cmd handle not initialized");
        return PP_RC_FAILURE;
    }

    ret = mrpc_call(priv->mrpc, procid, args, sizeof(*args), NULL, 0, 0, &errcode);

    if (ret || errcode) {
        pr_err("ERROR: ret=%d, errcode=%d", ret, errcode);
        return PP_RC_FAILURE;
    }

    return PP_RC_SUCCESS;
}

static ssize_t hil_write_cmds(struct file *file, const char *buffer, size_t count, loff_t *data)
{
   struct hil_cmds_args ti_pp_cmds;
   memset(&ti_pp_cmds.pp_cmd,0,CMD_LEN);

   if (count > CMD_LEN) {
      return -EINVAL;
   }
       /* Copy from user space. */
   if (copy_from_user (&ti_pp_cmds.pp_cmd, buffer, count)) {
        return -EFAULT;
   }
   ti_pp_cmds.count = htonl(count);
   if (hil_cmds_mrpc_call(HIL_CMDS_HANDLE_PROC, &ti_pp_cmds) == PP_RC_FAILURE) {
      /*command not supported or failed at ARM */
      return -EINVAL;
   }
   return count;
}

/* sysfs for future use */
static ssize_t status_show(struct device *dev,
                           struct device_attribute *attr, char *buf)
{
    struct hil_cmds_private *priv = dev_get_drvdata(dev);

    if (!priv)
        return -EINVAL;

    return scnprintf(buf, PAGE_SIZE, "status ok");
}

static DEVICE_ATTR(status, S_IRUGO, status_show, NULL);

static struct attribute *hil_cmds_attrs[] = {
    &dev_attr_status.attr,
    NULL
};

static struct attribute_group hil_cmds_attrs_group = {
    .attrs = hil_cmds_attrs,
};

/**
 * hil_cmds_mrpc_probe
 *
 * @param pdev   platform device
 *
 * @return 0 for success, error code otherwise
 */
static int hil_cmds_mrpc_probe(struct platform_device *pdev)
{
    struct hil_cmds_private *priv;
    struct proc_dir_entry*  ptr_dir_entry;
    int ret;

    priv = devm_kzalloc(&pdev->dev, sizeof(*priv), GFP_KERNEL);
    if (!priv) {
        pr_err("memory allocation failed");
        return -ENOMEM;
    }

    dev_set_drvdata(&pdev->dev, priv);
    priv->pdev = pdev;

    ret = sysfs_create_group(&priv->pdev->dev.kobj, &hil_cmds_attrs_group);
    if (ret) {
        pr_err("sysfs_create_group failed (ret=%d)", ret);
        return ret;
    }

    priv->mrpc = mrpc_client_register(MRPC_RESERVED_ID_HILCMDS,
                                      "Hill Command Handler");
    if (!priv->mrpc) {
        pr_err("failed to register hil cmds handle");
        ret = -ENODEV;
        goto out_remove_group;
    }

    ptr_dir_entry = proc_create("ti_pp" ,0644, init_net.proc_net, &ti_pp_proc_fops);
    if(!ptr_dir_entry)
    {
        printk ("Error: Unable to create Packet Processor proc entry.\n");
        goto out_remove_mrpc_client;
    }

    this = priv;
    return 0;

out_remove_group:
    sysfs_remove_group(&priv->pdev->dev.kobj, &hil_cmds_attrs_group);
    return 0;
out_remove_mrpc_client:
    sysfs_remove_group(&priv->pdev->dev.kobj, &hil_cmds_attrs_group);
    mrpc_client_unregister(priv->mrpc);
    return 0;

}

/**
 * pp_mrpc_remove
 *
 * This function is called when the hil cmds handle mrpc driver is
 * removed.
 *
 * @param pdev   platform device
 *
 * @return 0 for success, error code otherwise
 */
static int hil_cmds_mrpc_remove(struct platform_device *pdev)
{
    struct hil_cmds_private *priv = platform_get_drvdata(pdev);
    mrpc_client_unregister(priv->mrpc);
    sysfs_remove_group(&priv->pdev->dev.kobj, &hil_cmds_attrs_group);
    dev_set_drvdata(&pdev->dev, NULL);
    this = NULL;

    return 0;
}

static struct platform_driver hil_cmds_driver = {
    .driver = {
        .name   = "hil_cmds_mrpc_client",
    },
    .probe = hil_cmds_mrpc_probe,
    .remove = hil_cmds_mrpc_remove,
};

static struct platform_device *hil_cmds_device;

static int __init hil_cmds_mrpc_init(void)
{
    int ret;

    ret = platform_driver_register(&hil_cmds_driver);
    if (ret < 0) {
        pr_err("Failed to register hil cmds handle platform driver: %d\n", ret);
        return ret;
    }

    hil_cmds_device = platform_device_register_simple("hil_cmds_mrpc_client", -1, NULL, 0);
    if (IS_ERR(hil_cmds_device)) {
        pr_err("Failed to register hil cmds handle platform device\n");
        platform_driver_unregister(&hil_cmds_driver);
        return PTR_ERR(hil_cmds_device);
    }

    return 0;
}

static void __exit hil_cmds_mrpc_exit(void)
{
    platform_device_unregister(hil_cmds_device);
    platform_driver_unregister(&hil_cmds_driver);
}

/******************************************************/
/**    Module Declarations                           **/
/******************************************************/
module_init(hil_cmds_mrpc_init);
module_exit(hil_cmds_mrpc_exit);

MODULE_AUTHOR("Intel Corporation");
MODULE_AUTHOR("Arunkumar Velayutham arunkumar.velayutham@intel.com");
MODULE_DESCRIPTION("Hil cmds handle mrpc client");
MODULE_LICENSE("GPL");
MODULE_VERSION("1.0");
