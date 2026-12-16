// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */

/************************************************************************
 *                  I N C L U D E S
 *************************************************************************
 */
#include <linux/types.h>
#include <linux/kernel.h>
#include <linux/ioctl.h>
#include <linux/fs.h>
#include <asm/tc3162/tc3162.h>
#include <linux/uaccess.h>
#include <asm/uaccess.h>
#include <ecnt_event_global/ecnt_event_board.h>

/************************************************************************
 *                  D E F I N E S   &   C O N S T A N T S
 *************************************************************************
 */

/************************************************************************
 *                  M A C R O S
 *************************************************************************
 */

/************************************************************************
 *                  D A T A   T Y P E S
 *************************************************************************
 */

/************************************************************************
 *                  STATIC VARIABLE DECLARATIONS
 *************************************************************************
 */
static char rfb_no;
static RFB_ID_t rfb_id;
/************************************************************************
 *                  E X T E R N A L   D A T A   D E C L A R A T I O N S
 *************************************************************************
 */

/************************************************************************
 *                  F U N C T I O N   D E C L A R A T I O N S
 *************************************************************************
 */

static int __init early_rfb_no(char *p)
{
	int ret;

	ret = sscanf(p, "%hhd", &rfb_no);
	if (ret != 1) {
		printk("parse %s error:%d\n", BOOTARGS_RFB_NO_STR, ret);
		return -1;
	}

	return 0;
}
early_param(BOOTARGS_RFB_NO_STR, early_rfb_no);

static int __init early_rfb_id1(char *p)
{
	int ret;

	ret = sscanf(p, "%02hhx", &rfb_id.id1);
	if (ret != 1) {
		printk("parse %s error:%d\n", BOOTARGS_RFB_ID1_STR, ret);
		return -1;
	}

	return 0;
}
early_param(BOOTARGS_RFB_ID1_STR, early_rfb_id1);

static int __init early_rfb_id2(char *p)
{
	int ret;

	ret = sscanf(p, "%02hhx", &rfb_id.id2);
	if (ret != 1) {
		printk("parse %s error:%d\n", BOOTARGS_RFB_ID2_STR, ret);
		return -1;
	}

	return 0;
}
early_param(BOOTARGS_RFB_ID2_STR, early_rfb_id2);

void get_rfb_id(RFB_ID_t *_rfb_id)
{
	_rfb_id->id1 = rfb_id.id1;
	_rfb_id->id2 = rfb_id.id2;
}
EXPORT_SYMBOL(get_rfb_id);

long boardCfgIoctl(struct file *file, unsigned int cmd, unsigned long arg)
{
	long ret = 0;
	boardCfgIoctl_t __boardCfg;
	boardCfgIoctl_t *userCfg = (boardCfgIoctl_t *)arg;
	RFB_ID_t rfb_id;

	if (_IOC_TYPE(cmd) != BOARD_CFG_IOC_MAGIC) {
		return -ENOTTY;
	}

	if ((_IOC_DIR(cmd) & _IOC_READ) ||
	    (_IOC_DIR(cmd) & _IOC_WRITE)) {
		ret = !access_ok((void __user *)userCfg, _IOC_SIZE(cmd));
		if (ret) {
			printk("_IOC_READ or _IOC_WRITE check error.\n");
			return -EFAULT;
		}
	}

	if (copy_from_user(&__boardCfg, userCfg, sizeof(boardCfgIoctl_t))) {
		printk("copy_from_user failed\n");
		return -EFAULT;
	}

	// printk("__boardCfg.port_idx:%d\n", __boardCfg.port_idx);
	// printk("__boardCfg.rfb_no:%d\n", __boardCfg.rfb_no);

	switch (cmd) {
	case BOARD_CFG_IOCTL_GET_RFB_NO:
		get_rfb_id(&rfb_id);
		ret = copy_to_user((void __user *)&userCfg->rfb_id, &rfb_id, sizeof(RFB_ID_t));
		if (ret) {
			printk("copy rfb id error.\n");
		}

		// printk("BOARD_CFG_IOCTL_GET_RFB_NO env_rfb_no:%d\n", env_rfb_no);
		break;
	default:
		printk("unknown cmd:%d.\n", cmd);
		return -EFAULT;
	}
	return ret;
}

static struct file_operations boardCfgFops = {
	.owner = THIS_MODULE,
	.write = NULL,
	.read = NULL,
	.unlocked_ioctl = boardCfgIoctl,
#if IS_ENABLED(CONFIG_TCSUPPORT_CPU_ARMV8_64)
	.compat_ioctl = boardCfgIoctl,
#endif
	.open = NULL,
	.release = NULL,
};

static int ECNT_BOARD_CFG_PROBE(void)
{
	int ret = 0;

	ret = register_chrdev(BOARD_CFG_MAJOR, "board_cfg", &boardCfgFops);
	if (ret < 0) {
		printk("board cfg create ioctl fail\n");
		return ret;
	}

	return 0;
}

subsys_initcall(ECNT_BOARD_CFG_PROBE);
