/******************************************************************************
**
** FILE NAME    : ifxmip_pmcu.c
** PROJECT      : IFX UEIP
** MODULES      : PMCU
**
** DATE         : 30 NOV 2009
** AUTHOR       : Lin Mars
** DESCRIPTION  : Power management control unit driver
** COPYRIGHT    :   Copyright (c) 2006
**      Infineon Technologies AG
**      Am Campeon 1-12, 85579 Neubiberg, Germany
**
**    This program is free software; you can redistribute it and/or modify
**    it under the terms of the GNU General Public License as published by
**    the Free Software Foundation; either version 2 of the License, or
**    (at your option) any later version.
**
** HISTORY
** $Date        $Author         $Comment
** 30 NOV 2009  Lin Mars        The first UEIP release
*******************************************************************************/
#ifndef AUTOCONF_INCLUDED
#include <linux/config.h>
#endif /* AUTOCONF_INCLUDED */
#include <linux/module.h>
#include <linux/moduleparam.h>
#include <linux/types.h>
#include <linux/errno.h>
#include <linux/proc_fs.h>
#include <linux/init.h>
#include <linux/ioctl.h>
#include <linux/fs.h>
#include <linux/kernel.h>
#include <linux/semaphore.h>
#include <asm/uaccess.h>
#include <linux/time.h>
#include <linux/timer.h>
#include <linux/poll.h>
#include <linux/interrupt.h>

#include <ifx_types.h>
#include <ifx_pmcu.h>
#include "ifxmips_pmcu.h"

#define PMCU_DYNAMIC_MAJOR_NO
#ifdef PMCU_DYNAMIC_MAJOR_NO
static int ifx_pmcu_major = 0;
#else
#define IFX_PMCU_MAJOR_NO	241
#endif
#define IFX_PMCU_DEVICE_NAME	"ifx_pmcu"
#define IFX_PMCU_DRV_VERSION	"0.9.1"

static DEFINE_RWLOCK(ifx_pmcu_lock);

static wait_queue_head_t ifx_pmcu_wait_q;

static IFX_PMCU_MAP_t ifx_pmcu_map[IFX_PMCU_MODULE_ID_MAX+1] = {
	{ { 0 }, { 0 }, { 0 }, 0x0, "CPU" },
	{ { 0 }, { 0 }, { 0 }, 0x0, "ETH" },
	{ { 0 }, { 0 }, { 0 }, 0x0, "USB" },
	{ { 0 }, { 0 }, { 0 }, 0x0, "DSL" },
	{ { 0 }, { 0 }, { 0 }, 0x0, "WLAN" },
	{ { 0 }, { 0 }, { 0 }, 0x0, "DECT" },
	{ { 0 }, { 0 }, { 0 }, 0x0, "FXS" },
	{ { 0 }, { 0 }, { 0 }, 0x0, "FXO" },
	{ { 0 }, { 0 }, { 0 }, 0x0, "VE" },
	{ { 0 }, { 0 }, { 0 }, 0x0, "PPE" },
	{ { 0 }, { 0 }, { 0 }, 0x0, "SWITCH" },
	{ { 0 }, { 0 }, { 0 }, 0x0, "UART" },
	{ { 0 }, { 0 }, { 0 }, 0x0, "SPI" },
	{ { 0 }, { 0 }, { 0 }, 0x0, "SDIO" },
	{ { 0 }, { 0 }, { 0 }, 0x0, "PCI" },
	{ { 0 }, { 0 }, { 0 }, 0x0, "VYLINQ" },
	{ { 0 }, { 0 }, { 0 }, 0x0, "DEU" },
	{ { 0 }, { 0 }, { 0 }, 0x0, "CPU_PS" },
	{ { 0 }, { 0 }, { 0 }, 0x0, "GPTC" },
	{ { 0 }, { 0 }, { 0 }, 0x0, "USIF_UART" },
	{ { 0 }, { 0 }, { 0 }, 0x0, "USIF_SPI" },
	{ { 0 }, { 0 }, { 0 }, 0x0, "PCIE" },
	{ { 0 }, { 0 }, { 0 }, 0x0, "INVALID" },
};

static struct proc_dir_entry* g_ifx_pmcu_dir = NULL;

#define CONFIG_IFX_PMCU_DEBUG
#ifdef CONFIG_IFX_PMCU_DEBUG
enum {
	PMCU_MSG_ERROR		= 0x00000001,
	PMCU_MSG_WARNING	= 0x00000002,
	PMCU_MSG_DEBUG		= 0x00000004,  
	PMCU_MSG_CFG		= 0x00000008,  
	PMCU_MSG_CALLBACK	= 0x00000010,  
	PMCU_MSG_ANY		= 0xFFFFFFFF, /* anything */
};

/**
 * \fn static void ifx_pmcu_debug(struct ifx_ssc_port *port, const char *fmt, ...)
 * \brief Debug all kinds of level message
 *
 * \param   port    Pointer to structure #ifx_ssc_port
 * \param   fmt     debug output format
 * 
 * \return  none
 * \ingroup IFX_SSC_INTERNAL
 */
static void ifx_pmcu_print(IFX_PMCU_MODULE_t id, const char *fmt, ...)
{
	IFX_PMCU_MAP_t *entry = NULL;
	static char buf[256] = { 0 };      /* XXX */
	va_list ap;
    
	va_start(ap, fmt);
	vsnprintf(buf, sizeof(buf), fmt, ap);
	va_end(ap);
	buf[255] = '\0';


	if (id == IFX_PMCU_MODULE_PMCU) {
		printk("[PMCU/Core]:\t%s\n", buf);
	} else {
		read_lock(&ifx_pmcu_lock);
		entry = &(ifx_pmcu_map[id]);
		printk("[PMCU/%s]:\t%s\n", entry->pmcuModuleName, buf);
		read_unlock(&ifx_pmcu_lock);
	}


	return;
}

#define IFX_PMCU_PRINT(_id, _m, _fmt, args...) do {						\
	if (((_id) == IFX_PMCU_MODULE_PMCU) || ((ifx_pmcu_map[(_id)].dbgFlag) & (_m))) {	\
		ifx_pmcu_print((_id), (_fmt), ##args);						\
	}											\
} while (0)
#else	/* CONFIG_IFX_PMCU_DEBUG */

#define IFX_PMCU_PRINT(_id, _m, _fmt, ...)

#endif	/* !CONFIG_IFX_PMCU_DEBUG */

#if 0	/* PMCU V1 API */
IFX_return_t ifx_pmcu_info (IFX_PMCU_MODULE_INFO_t* pmcuInfo)
{
	IFX_PMCU_MAP_t *entry = NULL;
	IFX_return_t ret = IFX_ERROR;

	read_lock(&ifx_pmcu_lock);

	entry = &(ifx_pmcu_map[pmcuInfo->pmcuModule]);
	if (entry->pmcuRegister[pmcuInfo->pmcuModuleNr] != NULL) {
		entry->pmcuOldState[pmcuInfo->pmcuModuleNr] = entry->pmcuState[pmcuInfo->pmcuModuleNr];
		entry->pmcuState[pmcuInfo->pmcuModuleNr] = pmcuInfo->pmcuState;
		/* XXX: no clear concept for handling IFX_PMCU_EVENT_t */
	} else {
		ret = IFX_ERROR;
	}

	read_unlock(&ifx_pmcu_lock);

	wake_up_interruptible(&ifx_pmcu_wait_q);

	return ret;
}
#endif

IFX_return_t ifx_pmcu_state_req (IFX_PMCU_MODULE_STATE_t pmcuState)
{
	IFX_PMCU_RETURN_t ret = IFX_PMCU_RETURN_ERROR;
	IFX_PMCU_MAP_t *entry = NULL;

	read_lock(&ifx_pmcu_lock);

	entry = &(ifx_pmcu_map[pmcuState.pmcuModule]);
	ret = ifx_pmcu_prechange(pmcuState.pmcuModule, pmcuState.pmcuState, entry->pmcuState[pmcuState.pmcuModuleNr]);
	if (ret != IFX_PMCU_RETURN_SUCCESS) {
		read_unlock(&ifx_pmcu_lock);
		return IFX_ERROR;
	}
	if (entry->pmcuRegister[pmcuState.pmcuModuleNr]->ifx_pmcu_state_req != NULL) {
		ret = entry->pmcuRegister[pmcuState.pmcuModuleNr]->ifx_pmcu_state_req(pmcuState.pmcuState);
		if (ret != IFX_PMCU_RETURN_SUCCESS) {
			read_unlock(&ifx_pmcu_lock);
			return IFX_ERROR;
		}
	}
	ret = ifx_pmcu_postchange(pmcuState.pmcuModule, pmcuState.pmcuState, entry->pmcuState[pmcuState.pmcuModuleNr]);

	read_unlock(&ifx_pmcu_lock);

	return ret;
}

IFX_return_t ifx_pmcu_register (IFX_PMCU_REGISTER_t* pmcuRegister)
{
	IFX_PMCU_MAP_t *entry = NULL;

	write_lock_irq(&ifx_pmcu_lock);

	entry = &(ifx_pmcu_map[pmcuRegister->pmcuModule]);

	if ((entry->pmcuRegister[pmcuRegister->pmcuModuleNr] == NULL) || (entry->pmcuRegister[pmcuRegister->pmcuModuleNr] == pmcuRegister)) {
		IFX_PMCU_RETURN_t ret = IFX_PMCU_RETURN_ERROR;
		IFX_PMCU_STATE_t newState = IFX_PMCU_STATE_INVALID;
		if ((pmcuRegister->ifx_pmcu_state_get == NULL) || (pmcuRegister->ifx_pmcu_destroy == NULL) || (pmcuRegister->pre == NULL) || (pmcuRegister->post == NULL)) {
			IFX_PMCU_PRINT((pmcuRegister->pmcuModule), PMCU_MSG_ERROR, "Registration: registered without enough callback functions!\n");
			write_unlock_irq(&ifx_pmcu_lock);
			return IFX_ERROR;
		}
		ret = pmcuRegister->ifx_pmcu_state_get((&newState));
		if (ret != IFX_PMCU_RETURN_SUCCESS) {
			IFX_PMCU_PRINT((pmcuRegister->pmcuModule), PMCU_MSG_ERROR, "Registration: retrive state failed!\n");
			write_unlock_irq(&ifx_pmcu_lock);
			return IFX_ERROR;
		}
		entry->pmcuOldState[pmcuRegister->pmcuModuleNr] = entry->pmcuState[pmcuRegister->pmcuModuleNr];
		entry->pmcuState[pmcuRegister->pmcuModuleNr] = newState;
	}

	write_unlock_irq(&ifx_pmcu_lock);

	return IFX_SUCCESS;
}

IFX_return_t ifx_pmcu_unregister (IFX_PMCU_REGISTER_t* pmcuUnregister)
{
	IFX_PMCU_MAP_t *entry = NULL;

	write_lock_irq(&ifx_pmcu_lock);

	entry = &(ifx_pmcu_map[pmcuUnregister->pmcuModule]);

	if (entry->pmcuRegister[pmcuUnregister->pmcuModuleNr] == pmcuUnregister) {
		entry->pmcuOldState[pmcuUnregister->pmcuModuleNr] = entry->pmcuState[pmcuUnregister->pmcuModuleNr];
		entry->pmcuState[pmcuUnregister->pmcuModuleNr] = IFX_PMCU_STATE_INVALID;
		entry->pmcuRegister[pmcuUnregister->pmcuModuleNr] = NULL;
	} else {
		write_unlock_irq(&ifx_pmcu_lock);
		IFX_PMCU_PRINT((pmcuUnregister->pmcuModule), PMCU_MSG_ERROR, "Unregistration: incorrect callee for unregisteration!!\n");
		return IFX_ERROR;
	}

	write_unlock_irq(&ifx_pmcu_lock);
	
	return IFX_SUCCESS;
};

IFX_PMCU_RETURN_t ifx_pmcu_prechange (IFX_PMCU_MODULE_t pmcuModule, IFX_PMCU_STATE_t newState, IFX_PMCU_STATE_t oldState)
{
	IFX_PMCU_MAP_t *entry = NULL;
	IFX_PMCU_RETURN_t ret = IFX_PMCU_RETURN_ERROR;
	int i = 0, j = 0;

	read_lock(&ifx_pmcu_lock);

	entry = &(ifx_pmcu_map[pmcuModule]);
	for (j = 0; j < MAX_PMCU_SUB_MODULE; j++) {
		if (entry->pmcuRegister[j] != NULL) {
			if (entry->pmcuRegister[j]->pre != NULL) {
				IFX_PMCU_PRINT(pmcuModule, PMCU_MSG_CALLBACK, "SUB[%d]: CALLBACK pre[D%d -> D%d]", j, oldState, newState);
				ret = entry->pmcuRegister[j]->pre(pmcuModule, newState, oldState);
				if (ret != IFX_PMCU_RETURN_SUCCESS) {
					read_unlock(&ifx_pmcu_lock);
					IFX_PMCU_PRINT(pmcuModule, PMCU_MSG_CALLBACK, "SUB[%d]: CALLBACK pre[D%d -> D%d] FAILED: 0x%X", j, oldState, newState, ret);
					return ret;
				}
				IFX_PMCU_PRINT(pmcuModule, PMCU_MSG_CALLBACK, "SUB[%d]: CALLBACK pre[D%d -> D%d] SUCCESS", j, oldState, newState, ret);
			}
		}
	}

	for (i = 0; i < IFX_PMCU_MODULE_ID_MAX; i++) {
		if ( i == pmcuModule)
			continue;
		entry = &(ifx_pmcu_map[i]);
		for (j = 0; j < MAX_PMCU_SUB_MODULE; j++) {
			if (entry->pmcuRegister[j] != NULL) {
				if (entry->pmcuRegister[j]->pre != NULL) {
					IFX_PMCU_PRINT(i, PMCU_MSG_CALLBACK, "SUB[%d]: CALLBACK pre[D%d -> D%d]", j, oldState, newState);
					ret = entry->pmcuRegister[j]->pre(pmcuModule, newState, oldState);
					if (ret != IFX_PMCU_RETURN_SUCCESS) {
						read_unlock(&ifx_pmcu_lock);
						IFX_PMCU_PRINT(i, PMCU_MSG_CALLBACK, "SUB[%d]: CALLBACK pre[D%d -> D%d] FAILED: 0x%X", j, oldState, newState, ret);
						return ret;
					}
					IFX_PMCU_PRINT(i, PMCU_MSG_CALLBACK, "SUB[%d]: CALLBACK pre[D%d -> D%d] SUCCESS", j, oldState, newState, ret);
				}
			}
		}
	}

	read_unlock(&ifx_pmcu_lock);

	return ret;
}

IFX_PMCU_RETURN_t ifx_pmcu_postchange (IFX_PMCU_MODULE_t pmcuModule, IFX_PMCU_STATE_t newState, IFX_PMCU_STATE_t oldState)
{
	IFX_PMCU_MAP_t *entry = NULL;
	IFX_PMCU_RETURN_t ret = IFX_PMCU_RETURN_ERROR;
	int i = 0, j = 0;

	read_lock(&ifx_pmcu_lock);

	entry = &(ifx_pmcu_map[pmcuModule]);
	for (j = 0; j < MAX_PMCU_SUB_MODULE; j++) {
		if (entry->pmcuRegister[j] != NULL) {
			if (entry->pmcuRegister[j]->post != NULL) {
				IFX_PMCU_PRINT(pmcuModule, PMCU_MSG_CALLBACK, "SUB[%d]: CALLBACK post[D%d -> D%d]", j, oldState, newState);
				ret = entry->pmcuRegister[j]->post(pmcuModule, newState, oldState);
				if (ret != IFX_PMCU_RETURN_SUCCESS) {
					read_unlock(&ifx_pmcu_lock);
					IFX_PMCU_PRINT(pmcuModule, PMCU_MSG_CALLBACK, "SUB[%d]: CALLBACK post[D%d -> D%d] FAILED: 0x%X", j, oldState, newState, ret);
					return ret;
				}
				IFX_PMCU_PRINT(pmcuModule, PMCU_MSG_CALLBACK, "SUB[%d]: CALLBACK post[D%d -> D%d] SUCCESS", j, oldState, newState, ret);
			}
		}
	}

	for (i = 0; i < IFX_PMCU_MODULE_ID_MAX; i++) {
		if ( i == pmcuModule)
			continue;
		entry = &(ifx_pmcu_map[i]);
		for (j = 0; j < MAX_PMCU_SUB_MODULE; j++) {
			if (entry->pmcuRegister[j] != NULL) {
				if (entry->pmcuRegister[j]->post != NULL) {
					IFX_PMCU_PRINT(i, PMCU_MSG_CALLBACK, "SUB[%d]: CALLBACK post[D%d -> D%d]", j, oldState, newState);
					ret = entry->pmcuRegister[j]->post(pmcuModule, newState, oldState);
					if (ret != IFX_PMCU_RETURN_SUCCESS) {
						read_unlock(&ifx_pmcu_lock);
						IFX_PMCU_PRINT(i, PMCU_MSG_CALLBACK, "SUB[%d]: CALLBACK post[D%d -> D%d] FAILED: 0x%X", j, oldState, newState, ret);
						return ret;
					}
					IFX_PMCU_PRINT(i, PMCU_MSG_CALLBACK, "SUB[%d]: CALLBACK post[D%d -> D%d] SUCCESS", j, oldState, newState, ret);
				}
			}
		}
	}

	read_unlock(&ifx_pmcu_lock);

	/* XXX: send INFO to PM application */

	wake_up_interruptible(&ifx_pmcu_wait_q);

	return ret;
}

static ssize_t ifx_pmcu_read( struct file *filp, char *buf, size_t count, loff_t *ppos )
{
	return count;
}

static ssize_t ifx_pmcu_write( struct file *filp, const char *buf, size_t count, loff_t *ppos )
{
	return 0;
}

static int ifx_pmcu_ioctl(struct inode *inode, struct file *file, unsigned int cmd, unsigned long arg)
{
	int ret = IFX_ERROR;
	IFX_PMCU_MODULE_STATE_t usrModuleState;
//	IFX_PMCU_MODULE_INFO_t usrModuleInfo;
	IFX_PMCU_MAP_t* target = NULL;

	switch (cmd)
	{
	case IFX_PMCU_IOCTL_STATE_GET:
		copy_from_user(&usrModuleState, (IFX_PMCU_MODULE_STATE_t *)arg, sizeof(IFX_PMCU_MODULE_STATE_t));
		read_lock(&ifx_pmcu_lock);
		target = &(ifx_pmcu_map[usrModuleState.pmcuModule]);
		/* XXX: state already store within maintained table */
		usrModuleState.pmcuState = target->pmcuState[usrModuleState.pmcuModuleNr];
		read_unlock(&ifx_pmcu_lock);
		copy_to_user((IFX_PMCU_MODULE_STATE_t *)arg, &usrModuleState, sizeof(IFX_PMCU_MODULE_STATE_t));
		ret = IFX_SUCCESS;
		break;
	case IFX_PMCU_IOCTL_STATE_SET:
		copy_from_user(&usrModuleState, (IFX_PMCU_MODULE_STATE_t *)arg, sizeof(IFX_PMCU_MODULE_STATE_t));
		read_lock(&ifx_pmcu_lock);
		ret = ifx_pmcu_state_req (usrModuleState);
		read_unlock(&ifx_pmcu_lock);
		break;
#if 0	/* XXX: Not implemented in original PMCU */
	case IFX_PMCU_IOCTL_INFO_GET:
		copy_from_user(&usrModuleInfo, (IFX_PMCU_MODULE_INFO_t *)arg, sizeof(IFX_PMCU_MODULE_INFO_t));
		read_lock(&ifx_pmcu_lock);
		target = &(ifx_pmcu_map[usrModuleInfo.pmcuModule]);
		read_unlock(&ifx_pmcu_lock);
		copy_to_user((IFX_PMCU_MODULE_INFO_t *)arg, &usrModuleInfo, sizeof(IFX_PMCU_MODULE_INFO_t));
		break;
#endif
	default:
		ret = IFX_ERROR;
	}

	return ret;
}

static int ifx_pmcu_open(struct inode * inode, struct file * file)
{
	return 0;
}

static int ifx_pmcu_release(struct inode *inode, struct file *file)
{
	return 0;
}

static unsigned int ifx_pmcu_poll(struct file *filp, poll_table *wait)
{
	poll_wait(filp, &ifx_pmcu_wait_q, wait);

	return 0;
}

static struct file_operations ifx_pmcu_fops = {
#ifdef MODULE
	owner:
		THIS_MODULE,
#endif	/* MODULE */
	read:
		ifx_pmcu_read,
	write:
		ifx_pmcu_write,
	ioctl:
		ifx_pmcu_ioctl,
	open:
		ifx_pmcu_open,
	release:
		ifx_pmcu_release,
	poll:
		ifx_pmcu_poll,
};

static int ifx_pmcu_device_list_proc_read(char *buf, char **start, off_t offset, int count, int *eof, void *data)
{
	int len = 0;
	int i = 0, j = 0;

	len += sprintf(buf+len, "M/sub\t0\t1\t2\t3\t4\t5\n");

	read_lock(&ifx_pmcu_lock);

	for (i = 0; i < IFX_PMCU_MODULE_ID_MAX ; i++) {
		len += sprintf(buf + len, "%s", ifx_pmcu_map[i].pmcuModuleName);
		for (j = 0; j < MAX_PMCU_SUB_MODULE; j++) {
			if(ifx_pmcu_map[i].pmcuState[j] == IFX_PMCU_STATE_INVALID)
				len += sprintf(buf+len,"\t ");
			else
				len += sprintf(buf+len,"\t%d",ifx_pmcu_map[i].pmcuState[j]);
		}
		len += sprintf(buf+len,"\n");
	}

	read_unlock(&ifx_pmcu_lock);

	return len;
}

static int __init ifx_pmcu_init(void)
{
	int err = 0;
	int i = 0, j = 0;
	
	write_lock_irq(&ifx_pmcu_lock);

	/* PMCU device map table is initialized during declartion */

	/* register port device */
#ifdef PMCU_DYNAMIC_MAJOR_NO
	err = register_chrdev (0, IFX_PMCU_DEVICE_NAME, &ifx_pmcu_fops);
	if (err < 0) {
		printk ("ifx-pmcu: Error! Could not register pmcu device. #%d\n", err);
		return err;
	}
	ifx_pmcu_major = err;
#else
	err = register_chrdev (IFX_PMCU_MAJOR_NO, IFX_PMCU_DEVICE_NAME, &ifx_pmcu_fops);
	if (err != 0) {
		printk ("ifx-pmcu: Error! Could not register pmcu device. #%d\n", err);
		return err;
	}
#endif

	/*create pmcu proc entry*/
	g_ifx_pmcu_dir = proc_mkdir("pmcu", NULL);
	create_proc_read_entry("device_list", 0, g_ifx_pmcu_dir, ifx_pmcu_device_list_proc_read, NULL);

	/* Init PMCU device map table */
	for (i = 0; i < IFX_PMCU_MODULE_ID_MAX; i++) {
		for (j = 0; j < MAX_PMCU_SUB_MODULE; j++) {
			ifx_pmcu_map[i].pmcuState[j] = IFX_PMCU_STATE_INVALID;
			ifx_pmcu_map[i].pmcuOldState[j] = IFX_PMCU_STATE_INVALID;
			ifx_pmcu_map[i].pmcuRegister[j] = NULL;
#ifdef CONFIG_IFX_PMCU_DEBUG
			ifx_pmcu_map[i].dbgFlag = PMCU_MSG_ANY;
#endif
		}
	}

	init_waitqueue_head(&ifx_pmcu_wait_q);

	write_unlock_irq(&ifx_pmcu_lock);

	printk(KERN_INFO "LANTIQ PMCU Device Driver Version %s\n", IFX_PMCU_DRV_VERSION);

	return 0;
}

static void __exit ifx_pmcu_exit (void)
{
	int i = 0, j = 0;

	write_lock_irq(&ifx_pmcu_lock);

	/* clear PMCU device map table */
	for (i = 0; i < IFX_PMCU_MODULE_ID_MAX; i++) {
		for (j = 0; j < MAX_PMCU_SUB_MODULE; j++) {
			ifx_pmcu_map[i].pmcuState[j] = IFX_PMCU_STATE_INVALID;
			ifx_pmcu_map[i].pmcuOldState[j] = IFX_PMCU_STATE_INVALID;
			if (ifx_pmcu_map[i].pmcuRegister[j] != NULL) {
				if (ifx_pmcu_map[i].pmcuRegister[j]->ifx_pmcu_destroy != NULL) {
					/* XXX: assume always success */
					ifx_pmcu_map[i].pmcuRegister[j]->ifx_pmcu_destroy();
				}
				ifx_pmcu_map[i].pmcuRegister[j] = NULL;
			}
		}
	}

	remove_proc_entry("device_list", g_ifx_pmcu_dir);
	remove_proc_entry(g_ifx_pmcu_dir->name, NULL);
	g_ifx_pmcu_dir = NULL;

#ifdef PMCU_DYNAMIC_MAJOR_NO
	if (ifx_pmcu_major != 0)
		unregister_chrdev(ifx_pmcu_major, IFX_PMCU_DEVICE_NAME);
#else
	unregister_chrdev(IFX_PMCU_MAJOR_NO, IFX_PMCU_DEVICE_NAME);
#endif

	write_unlock_irq(&ifx_pmcu_lock);

	return;
}

module_init (ifx_pmcu_init);
module_exit (ifx_pmcu_exit);

#if 0	/* PMCU V1 API */
EXPORT_SYMBOL(ifx_pmcu_info);
#endif
EXPORT_SYMBOL(ifx_pmcu_state_req);
EXPORT_SYMBOL(ifx_pmcu_register);
EXPORT_SYMBOL(ifx_pmcu_unregister);
EXPORT_SYMBOL(ifx_pmcu_prechange);
EXPORT_SYMBOL(ifx_pmcu_postchange);

MODULE_LICENSE ("GPL");
MODULE_AUTHOR ("Lin Mars, mars.lin@lantiq.com");
MODULE_DESCRIPTION ("LANTIQ PMCU device driver");
MODULE_SUPPORTED_DEVICE ("LANTIQ XRX100 & XRX200");

