/*
 *
 * avmcfg_server.c
 * Description:
 * AVM config retrieval via MRPC
 *
 *
 * GPL LICENSE SUMMARY
 *
 *  Copyright(c) 2017 AVM GmbH.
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
 *  AVM GmbH
 *  Alt-Moabit 95
 *  10559 Berlin
 *  Germany
 */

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
#include <linux/mrpc.h>
#include <linux/avmcfg_mrpc.h>
#include <linux/env.h>

#define AVMCFG_PROC(proc, func, arglen, replen)    \
{                                               \
		.procid   = proc,                       \
		.p_func   = func,                       \
		.p_arglen = arglen,                     \
		.p_replen = replen,                     \
		.p_name   = #func,                      \
}

/* driver private database */
struct avmcfg_srv_ctx {
	struct kobject          *kobj;      /* kobj for sysfs */
	struct mrpc_server      *mrpc;      /* mrpc server handle */
};

enum {
	AVMCFG_READ_ID_PROC = 0,
};


static struct avmcfg_srv_ctx  *srv_ctx;

/**************************************************************************/
/*! \fn static int mrpc_sgc_GetGroupCounterAmount
 *                  (void *arg, ssize_t arglen, void *rep, ssize_t replen)
 **************************************************************************
 *  \brief Get group counter sessions traffic amount.
 *  \param[in] arg - Pointer to arguments buffer.
 *  \param[in] arglen - Arguments length.
 *  \param[out] rep - Pointer to reply buffer.
 *  \param[out] replen - Reply length.
 *  \return 0 for success, error code otherwise.
 **************************************************************************/
static int mrpc_avmcfg_read_config
			(void *arg, ssize_t arglen, void *rep, ssize_t replen)
{
    struct avmcfg_request *req;
    struct avmcfg_reply *reply;
    enum wlan_dect_type type;
    ssize_t read;
    size_t max_len, remain;
    loff_t offset;
    int result;

    req = (struct avmcfg_request *) arg;
    reply = (struct avmcfg_reply *) rep;
    result = 0;

    max_len = be32_to_cpu(req->maxlen);
    type = be32_to_cpu(req->type);
    offset = be32_to_cpu(req->offset);

    reply->type = cpu_to_be32(type);

    read = get_wlan_dect_config_chunk(type, reply->data, min(max_len, sizeof(reply->data)), offset, &remain);
    if(read < 0){
        reply->status = cpu_to_be32((uint32_t) read);
        result = read;
        goto err_out;
    }

    reply->status = 0;
    reply->offset = cpu_to_be32(offset);
    reply->chunk_len = cpu_to_be32(read);
    reply->remain = cpu_to_be32(remain);

err_out:
    return result;
}


static struct mrpc_procinfo avmcfg_server_procs[] = {
	/* Request, Handle function, Argument length, Reply length */
	AVMCFG_PROC(AVMCFG_READ_ID_PROC,
			 mrpc_avmcfg_read_config,
			 sizeof(struct avmcfg_request),
			 sizeof(struct avmcfg_reply)),
};

/**************************************************************************/
/*! \fn static ssize_t status_show
 *		(struct device *dev, struct device_attribute *attr, char *buf)
 **************************************************************************
 *  \brief Status show function.
 *  \param[in]
 *  \param[out]
 *  \return 0 for success, error code otherwise.
 **************************************************************************/
static ssize_t status_show
		(struct device *dev, struct device_attribute *attr, char *buf)
{
	struct avmcfg_srv_ctx *avmcfg_srv = dev_get_drvdata(dev);

	if (avmcfg_srv == NULL)
		return -EINVAL;

	return scnprintf(buf, PAGE_SIZE, "status ok");
}

static DEVICE_ATTR(status, S_IRUGO, status_show, NULL);

static struct attribute *avmcfg_attrs[] = {
	&dev_attr_status.attr,
	NULL
};

static struct attribute_group avmcfg_attrs_group = {
	.attrs = avmcfg_attrs,
};

/**************************************************************************/
/*! \fn static int __init sgc_server_init(void)
 **************************************************************************
 *  \brief Init function.
 *  \param[in] None
 *  \param[out] None
 *  \0 for success, error code otherwise.
 **************************************************************************/
static int avmcfg_server_init(void)
{
	int ret;

	srv_ctx = kzalloc(sizeof(*srv_ctx), GFP_KERNEL);
	if (!srv_ctx) {
		pr_err("memory allocation failed\n");
		return -ENOMEM;
	}
	srv_ctx->mrpc = mrpc_server_register
		(MRPC_RESERVED_ID_AVMCFG,
		"AVM configuration data",
		avmcfg_server_procs,
		ARRAY_SIZE(avmcfg_server_procs));

	if (!srv_ctx->mrpc) {
		pr_err("failed to register avmcfg\n");
		ret = -ENODEV;
		goto out_free_mem;
	}

	srv_ctx->kobj = kobject_create_and_add("avmcfg_mrpc_server", NULL);
	if (!srv_ctx->kobj) {
		ret = -ENOMEM;
		goto out_mrpc_unreg;
	}

	ret = sysfs_create_group(srv_ctx->kobj, &avmcfg_attrs_group);
	if (ret) {
		pr_err("sysfs_create_group failed (ret=%d)\n", ret);
		goto out_kobj_put;
	}

	return ret;

out_kobj_put:
	kobject_put(srv_ctx->kobj);
out_mrpc_unreg:
	ret = mrpc_server_unregister(srv_ctx->mrpc);
out_free_mem:
	kfree(srv_ctx);

	return ret;
}

/**************************************************************************/
/*! \fn static void __exit sgc_server_exit(void)
 **************************************************************************
 *  \brief Exit function.
 *  \param[in] None
 *  \param[out] None
 *  \0 for success, error code otherwise.
 **************************************************************************/
static void __exit avmcfg_server_exit(void)
{
	int ret;

	ret = mrpc_server_unregister(srv_ctx->mrpc);
	sysfs_remove_group(srv_ctx->kobj, &avmcfg_attrs_group);
	kfree(srv_ctx);
	srv_ctx = NULL;
}

static_notifier_module_init(mrpc_ready, avmcfg_server_init);
module_exit(avmcfg_server_exit);

MODULE_AUTHOR("AVM GmbH");
MODULE_DESCRIPTION("AVM config mrpc server");
MODULE_LICENSE("GPL");
MODULE_VERSION("1.0");

