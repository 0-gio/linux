/*
 *
 * wifi_proxy_client.c
 * Description:
 * wifi_proxy over MRPC client driver
 *
 *
 * GPL LICENSE SUMMARY
 *
 *  Copyright(c) 2016-2018 Intel Corporation.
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

/************************************************/
/**                    Includes                 */
/************************************************/
#include <linux/module.h>
#include <linux/moduleparam.h>
#include <linux/slab.h>
#include <linux/byteorder/generic.h>
#include <linux/types.h>
#include <linux/mutex.h>
#include <linux/err.h>
#include <linux/mrpc.h>
#include <linux/platform_device.h>

#define WIFI_PROXY_MAX_PIDS         (4)
#define WIFI_PROXY_MAX_VAPIDS       (50)
#define WIFI_PROXY_INVALID_PID      (-1)
#define MRPC_WIFI_PROXY_TIMEOUT_MS  (800)
/* driver private database */
struct wifi_proxy_private {
	struct platform_device *pdev;   /* platform device */
	struct mrpc_client *mrpc;       /* mrpc client handle */
	int    pids[WIFI_PROXY_MAX_PIDS];
	int    vpids[WIFI_PROXY_MAX_PIDS][WIFI_PROXY_MAX_VAPIDS];
	int    DevID;
	int    VapID;
};

enum wifi_dev_id {
	WIFI_DEV_ID_0 = 0,
	WIFI_DEV_ID_1,
	WIFI_DEV_ID_2,
	WIFI_DEV_ID_3,
	WIFI_DEV_ID_MAX,
} wifi_dev_id_e;

enum wifi_vap_id {
	WIFI_VAP_ID_0 = 0,
	WIFI_VAP_ID_1,
	WIFI_VAP_ID_2,
	WIFI_VAP_ID_3,
	WIFI_VAP_ID_MAX,
} wifi_vap_id_e;

struct wifi_proxy_args {
	uint32_t devId;
	uint32_t vapId;
	uint32_t rate;
	uint32_t pps;
};

enum wifi_mrpc_id {
	WIFI_PROXY_PID_CREATE_PROC = 0,
	WIFI_PROXY_PID_DELETE_PROC,
	WIFI_PROXY_VAP_CREATE_PROC,
	WIFI_PROXY_VAP_DELETE_PROC,
	WIFI_PROXY_MAX_PROC,
};

static struct wifi_proxy_private *priv;

static void wifi_proxy_initialize_pid_vpids(void)
{
	int i, j;

	if (!priv)
		return;

	for (i = 0; i < WIFI_PROXY_MAX_PIDS; i++) {
		priv->pids[i] = WIFI_PROXY_INVALID_PID;
		for (j = 0; j < WIFI_PROXY_MAX_VAPIDS; j++)
			priv->vpids[i][j] = WIFI_PROXY_INVALID_PID;
	}

}

static int make_mrpc_call(enum wifi_mrpc_id proc_id,
		struct wifi_proxy_args *args, int *reply)
{
	int ret, errorcode;
	int repargs;
	ret = mrpc_call(priv->mrpc, proc_id,
			args, sizeof(struct wifi_proxy_args),
			&repargs, sizeof(repargs),
			MRPC_WIFI_PROXY_TIMEOUT_MS, &errorcode);
	if (ret) {
		*reply = -1;
		pr_err("mrpc call proc %d failed ret = %d errorcode = %08X\n",
				proc_id, ret, errorcode);
	} else {
		*reply = be32_to_cpu(repargs);
		pr_debug("PROC ID %d Received Handle = %d\n", proc_id, repargs);
	}
	return ret;
}
int mrpc_wifi_proxy_pid_create(uint32_t DevID, int *pid_handle)
{
	struct  wifi_proxy_args args;
	if (!priv || !pid_handle)
		return -EINVAL;

	pr_debug("call wifi_proxy_pid_create %u\n", DevID);

	args.devId = cpu_to_be32(DevID);
	/* Create new wifi_proxy pid according to devId,
	 * return actual pid number to be placed in descriptor */
	return make_mrpc_call(WIFI_PROXY_PID_CREATE_PROC, &args, pid_handle);
}
EXPORT_SYMBOL(mrpc_wifi_proxy_pid_create);

int mrpc_wifi_proxy_vap_create(uint32_t DevID, uint32_t VapID,
				uint32_t rate, uint32_t pps,
				int *vpid_handle)
{
	struct  wifi_proxy_args args;
	if (!priv || !vpid_handle)
		return -EINVAL;
	pr_debug("call wifi_proxy_vpid_create %u %u\n", DevID, VapID);

	args.devId = cpu_to_be32(DevID);
	args.vapId = cpu_to_be32(VapID);
	args.rate  = cpu_to_be32(rate);
	args.pps   = cpu_to_be32(pps);
	/* Create new wifi_proxy pid according to devId,
	 * return actual pid number to be placed in descriptor */
	return make_mrpc_call(WIFI_PROXY_VAP_CREATE_PROC, &args, vpid_handle);
}
EXPORT_SYMBOL(mrpc_wifi_proxy_vap_create);

int mrpc_wifi_proxy_pid_delete(uint32_t DevID, int *retCode)
{
	struct wifi_proxy_args args;
	if (!priv || !retCode)
		return -EINVAL;

	pr_debug("call wifi_proxy_pid_delete %u\n", DevID);

	args.devId = cpu_to_be32(DevID);
	args.vapId = 0xFFFFFFFF;

	return make_mrpc_call(WIFI_PROXY_PID_DELETE_PROC, &args, retCode);
}
EXPORT_SYMBOL(mrpc_wifi_proxy_pid_delete);

int mrpc_wifi_proxy_vap_delete(uint32_t DevID, uint32_t VapID, int *retCode)
{
	struct wifi_proxy_args args;
	if (!priv || !retCode)
		return -EINVAL;

	pr_debug("call wifi_proxy_vap_delete %u %u\n", DevID, VapID);

	args.devId = cpu_to_be32(DevID);
	args.vapId = cpu_to_be32(VapID);

	return make_mrpc_call(WIFI_PROXY_VAP_DELETE_PROC, &args, retCode);
}
EXPORT_SYMBOL(mrpc_wifi_proxy_vap_delete);

static ssize_t wifi_proxy_client_call(struct device *dev,
               struct device_attribute *attr, const char *buf, size_t cnt)
{
	ssize_t ret;
	int retCode;
	enum wifi_mrpc_id proc_id;
	unsigned long attribute_value;

	ret = kstrtoul(buf, 0, &attribute_value);
	if (ret != 0)
		return ret;

	proc_id = attribute_value;

	if (!priv || proc_id >= WIFI_PROXY_MAX_PROC)
		return -EINVAL;
	switch (proc_id) {
	case WIFI_PROXY_PID_CREATE_PROC:
		if (priv->pids[priv->DevID] == WIFI_PROXY_INVALID_PID) {
			ret = mrpc_wifi_proxy_pid_create(priv->DevID,
					&priv->pids[priv->DevID]);
		} else {
			pr_info(
			"Already Allocated PID DevID:Handle [%d:%d]\n",
			priv->DevID,
			priv->pids[priv->DevID]);
		}
		break;
	case WIFI_PROXY_VAP_CREATE_PROC:
		if (priv->pids[priv->DevID] != WIFI_PROXY_INVALID_PID) {
			if (priv->vpids[priv->DevID][priv->VapID] ==
					WIFI_PROXY_INVALID_PID)
				ret = mrpc_wifi_proxy_vap_create(
				priv->DevID, priv->VapID, 0, 0,
				&priv->vpids[priv->DevID][priv->VapID]);
			else
				pr_info(
				"Already Allocated VapID:Handle [%d]:[%d]\n",
				priv->VapID,
				priv->vpids[priv->DevID][priv->VapID]);
		} else {
			pr_info("Invalid DevID:Handle [%d:%d]\n",
					priv->DevID,
					priv->pids[priv->DevID]);
		}
		break;
	case WIFI_PROXY_PID_DELETE_PROC:
		if (priv->pids[priv->DevID] != WIFI_PROXY_INVALID_PID) {
			ret = mrpc_wifi_proxy_pid_delete(priv->DevID, &retCode);
			if (!ret)
				priv->pids[priv->DevID] =
					WIFI_PROXY_INVALID_PID;
		} else {
			pr_info("Invalid DevID:Handle [%d:%d]\n",
					priv->DevID, priv->pids[priv->DevID]);
		}
		break;
	case WIFI_PROXY_VAP_DELETE_PROC:
		if (priv->pids[priv->DevID] != WIFI_PROXY_INVALID_PID &&
			priv->vpids[priv->DevID][priv->VapID] !=
					WIFI_PROXY_INVALID_PID) {
			ret = mrpc_wifi_proxy_vap_delete(priv->DevID,
					priv->VapID, &retCode);
			if (!ret)
				priv->vpids[priv->DevID][priv->VapID] =
					WIFI_PROXY_INVALID_PID;
		} else {
			pr_info(
			"Invalid DevID:Handle [%d:%d] VapiID:Handle [%d:%d]\n",
			priv->DevID, priv->pids[priv->DevID],
			priv->VapID,
			priv->vpids[priv->DevID][priv->VapID]);
		}
		break;
	default:
		break;
	}
	if (!ret)
		ret = cnt;
	return ret;
}

static ssize_t pid_vpid_show(struct device *dev,
               struct device_attribute *attr, char *buf)
{
	int ret = 0, i, j;
	char *ptr = buf;
	char *end = buf + PAGE_SIZE;

	if (!priv)
		return -EINVAL;
	if (!strncmp(attr->attr.name, "PIDS", 4)) {
		for (i = 0; i < WIFI_PROXY_MAX_PIDS; i++)
			ptr += scnprintf(ptr, (end-ptr), "%02d:%03d ",
							i, priv->pids[i]);
		ptr += scnprintf(ptr, (end-ptr), "\n");
	} else if (!strncmp(attr->attr.name, "VPIDS", 6)) {
		for (i = 0; i < WIFI_PROXY_MAX_PIDS; i++) {
			ptr += scnprintf(ptr, (end-ptr),
					"\nDevID-%02d:%3d\n", i,
					priv->pids[i]);
			for (j = 0; j < WIFI_PROXY_MAX_VAPIDS; j++) {
				ptr += scnprintf(ptr, (end-ptr),
						"%02d:%03d ",
						j, priv->vpids[i][j]);
			}
		}
		ptr += scnprintf(ptr, (end-ptr), "\n");
	} else if (!strncmp(attr->attr.name, "DevID", 5)) {
		ptr += scnprintf(buf, (end-ptr), "%d\n", priv->DevID);
	} else if (!strncmp(attr->attr.name, "VapID", 5)) {
		ptr += scnprintf(buf, (end-ptr), "%d\n", priv->VapID);
	}
	ret = ptr - buf;

	return ret;
}

static ssize_t devid_vapid_store(struct device *dev,
               struct device_attribute *attr, const char *buf,size_t cnt)
{
	int ret = 0;
	unsigned long attribute_value;

	ret = kstrtoul(buf, 0, &attribute_value);
	if (ret != 0)
		return ret;

	if (!priv)
		return -EINVAL;
	if (!strncmp(attr->attr.name, "DevID", 5)) {
		if (attribute_value < WIFI_PROXY_MAX_PIDS)
			priv->DevID = attribute_value;
		else
			ret = -EINVAL;
	} else if (!strncmp(attr->attr.name, "VapID", 5)) {
		if (attribute_value < WIFI_PROXY_MAX_VAPIDS)
			priv->VapID = attribute_value;
		else
			ret = -EINVAL;
	}
	if (!ret)
		ret = cnt;
	return ret;
}


static DEVICE_ATTR(client_call, S_IWUSR, NULL, wifi_proxy_client_call);
static DEVICE_ATTR(PIDS, S_IRUSR, pid_vpid_show, NULL);
static DEVICE_ATTR(VPIDS, S_IRUSR, pid_vpid_show, NULL);
static DEVICE_ATTR(DevID, S_IWUSR|S_IRUSR, pid_vpid_show, devid_vapid_store);
static DEVICE_ATTR(VapID, S_IWUSR|S_IRUSR, pid_vpid_show, devid_vapid_store);

static struct attribute *wifi_proxy_attrs[] = {
	&dev_attr_client_call.attr,
	&dev_attr_PIDS.attr,
	&dev_attr_VPIDS.attr,
	&dev_attr_DevID.attr,
	&dev_attr_VapID.attr,
	NULL,
};

static struct attribute_group wifi_proxy_attrs_group = {
	.attrs = wifi_proxy_attrs,
};

/**
 * wifi_proxy_mrpc_probe
 *
 * This function is called when the wifi_proxy_driver driver is
 * probed.
 * @return 0 for success, error code otherwise
 */
static int wifi_proxy_mrpc_probe(struct platform_device *pdev)
{
	int ret;

	priv = devm_kzalloc(&pdev->dev, sizeof(*priv), GFP_KERNEL);
	if (!priv) {
		pr_err("memory allocation failed");
		return -ENOMEM;
	}

	dev_set_drvdata(&pdev->dev, priv);
	priv->pdev = pdev;

	ret = sysfs_create_group(&priv->pdev->dev.kobj, &wifi_proxy_attrs_group);
	if (ret) {
		pr_err("sysfs_create_group failed (ret=%d)", ret);
		return ret;
	}

	priv->mrpc = mrpc_client_register(MRPC_RESERVED_ID_WIFI_PROXY_FUNC_CALL,
			"Wifi Proxy");
	if (!priv->mrpc) {
		pr_err("failed to register wifi_proxy");
		ret = -ENODEV;
		goto out_remove_group;
	}

	wifi_proxy_initialize_pid_vpids();

	return 0;

out_remove_group:
	sysfs_remove_group(&priv->pdev->dev.kobj, &wifi_proxy_attrs_group);
	return ret;
}

/**
 * wifi_proxy_mrpc_remove
 *
 * This function is called when the wifi_proxy_driver driver is
 * removed.
 * @return 0
 */
static int wifi_proxy_mrpc_remove(struct platform_device *pdev)
{
	struct wifi_proxy_private *this = platform_get_drvdata(pdev);
	mrpc_client_unregister(this->mrpc);
	sysfs_remove_group(&this->pdev->dev.kobj, &wifi_proxy_attrs_group);
	dev_set_drvdata(&pdev->dev, NULL);
	priv = NULL;

	return 0;
}


static struct platform_driver wifi_proxy_driver = {
	.driver = {
	.name   = "wifi_proxy",
	},
	.probe = wifi_proxy_mrpc_probe,
	.remove = wifi_proxy_mrpc_remove,
};

static struct platform_device *wifi_proxy_device;

/**
 * wifi_proxy_client_init
 *
 * This function is called when the wifi_proxy_client module is
 * initialized.
 * @return 0 for success, error code otherwise
 */
static int wifi_proxy_client_init(void)
{
	int ret;

	ret = platform_driver_register(&wifi_proxy_driver);
	if (ret < 0) {
		pr_err("Failed to register wifi proxy platform driver: %d\n", ret);
		return ret;
	}

	pr_debug("wifi proxy platform driver is registered");

	wifi_proxy_device = platform_device_register_simple("wifi_proxy", -1, NULL, 0);
	if (IS_ERR(wifi_proxy_device)) {
		pr_err("Failed to register wifi proxy platform device\n");
		platform_driver_unregister(&wifi_proxy_driver);
		return PTR_ERR(wifi_proxy_device);
	}

	dev_info(&wifi_proxy_device->dev, "platform device is registered\n");

	return 0;
}

/**
 * wifi_proxy_client_exit
 *
 * This function is called when the wifi_proxy_client module is
 * removed.
 * @return none
 */
static void __exit wifi_proxy_client_exit(void)
{
	platform_device_unregister(wifi_proxy_device);
	platform_driver_unregister(&wifi_proxy_driver);

}
static_notifier_module_init(mrpc_ready, wifi_proxy_client_init);
module_exit(wifi_proxy_client_exit);

MODULE_AUTHOR("Intel Corporation");
MODULE_DESCRIPTION("wifi_proxy mrpc client");
MODULE_LICENSE("GPL");
MODULE_VERSION("1.0");
