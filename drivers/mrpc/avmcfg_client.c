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
#include <linux/mrpc/mrpc.h>
#include <linux/avmcfg_mrpc.h>
#include <linux/env.h>

struct avmcfg_client{
    struct kobject *kobj;
    struct mrpc_client *mrpc;
    char *name;
};

struct avmcfg_client client;

enum {
	AVMCFG_READ_ID_PROC = 0,
};

ssize_t mrpc_avmcfg_get_chunk(enum wlan_dect_type type,
                              char *buff,
                              size_t len,
                              loff_t offset,
                              size_t *remain)
{
    struct avmcfg_request req;
    struct avmcfg_reply reply;
    ssize_t read;
    int result, retcode;

    read = 0;

    req.type = cpu_to_be32(type);
    req.maxlen = cpu_to_be32(min_t(size_t, len, sizeof(reply.data)));
    req.offset = be32_to_cpu(offset);

    result = mrpc_call(client.mrpc, AVMCFG_READ_ID_PROC, &req, sizeof(req), &reply, sizeof(reply), 60000, &retcode);
    if(result != 0){
        pr_debug("[%s] mrpc_call() failed: %d\n", __func__, result);
        read = (int) be32_to_cpu((uint32_t) result);
        goto err_out;
    }

    if(be32_to_cpu(reply.offset) != offset || be32_to_cpu(reply.type) != type){
        pr_err("[%s] mismatch in reply. expected type 0x%x, offset 0x%llx. Received type 0x%x, offset 0x%x\n",
               __func__, type, offset, be32_to_cpu(reply.type), be32_to_cpu(reply.offset));
        read = -EIO;
        goto err_out;
    }

    if(be32_to_cpu(reply.chunk_len) > len){
        pr_err("[%s] Asked for 0x%x bytes, received 0x%x\n", __func__, len, be32_to_cpu(reply.chunk_len));
        read = -EIO;
        goto err_out;
    }

    read = be32_to_cpu(reply.chunk_len);
    *remain = be32_to_cpu(reply.remain);
    memcpy(buff, reply.data, read);

err_out:
    return read;
}
EXPORT_SYMBOL(mrpc_avmcfg_get_chunk);

static ssize_t status_show
		(struct device *dev, struct device_attribute *attr, char *buf)
{
	struct avmcfg_client *avmcfg_clnt = dev_get_drvdata(dev);

	if (avmcfg_clnt == NULL)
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

static int __init avmcfg_client_init(void)
{
	int result;

	client.kobj = NULL;
	client.name = "AVM configuration client";
    client.mrpc = mrpc_client_register(MRPC_RESERVED_ID_AVMCFG, client.name);
    if (client.mrpc == NULL) {
        pr_err("[%s] failed to register %s", __func__, client.name);
        result = -EACCES;
        goto err_out;
    }
//    pr_err("[%s] max_size: 0x%x\n", __func__, client.mrpc->mrpc->rxch_cfg->memBuff->size);
    client.kobj = kobject_create_and_add("mrpc_avmcfg_client", NULL);
    if(client.kobj == NULL){
        result = -ENOMEM;
        goto err_out;
    }

    result = sysfs_create_group(client.kobj, &avmcfg_attrs_group);
    if(result){
        pr_err("[%s] sysfs_create_group failed: %d", __func__, result);
        goto err_out;
    }

err_out:
    if(result != 0){
        if(client.kobj != NULL){
            kobject_put(client.kobj);
            client.kobj = NULL;
        }

        if(client.mrpc != NULL){
            mrpc_client_unregister(client.mrpc);
            client.mrpc = NULL;
        }
    }

    return result;
}

static void __exit avmcfg_client_exit(void)
{
	(void) mrpc_client_unregister(client.mrpc);
	sysfs_remove_group(client.kobj, &avmcfg_attrs_group);

	client.mrpc = NULL;
	client.kobj = NULL;
}

module_init(avmcfg_client_init);
module_exit(avmcfg_client_exit);

MODULE_AUTHOR("AVM GmbH");
MODULE_DESCRIPTION("AVM config mrpc client");
MODULE_LICENSE("GPL");
MODULE_VERSION("1.0");

