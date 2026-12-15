// SPDX-License-Identifier: GPL-2.0+
/* Copyright (C) 2004 AVM GmbH <fritzbox_info@avm.de> */
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/proc_fs.h>
#include <linux/kthread.h>
#include <linux/module.h>
#include <linux/uaccess.h>
#include <linux/slab.h>
#include <asm/fcntl.h>
#include <asm/ioctl.h>
#include <linux/semaphore.h>
#include <asm/errno.h>
#include <linux/wait.h>
#include <linux/cdev.h>
#include <linux/fs.h>
#include <avm/tffs/tffs.h>
#include <linux/zlib.h>
#include <linux/version.h>
#if defined(CONFIG_TFFS_EFI_SYNC)
#include <linux/env.h>
#endif
#if defined(CONFIG_PROC_FS)
#include <linux/proc_fs.h>
#endif /*--- #if defined(CONFIG_PROC_FS) ---*/
#include <linux/seq_file.h>

#include <avm/compat/misc.h>

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#include "local.h"
#include "nand_stat.h"

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
//MODULE_PARM_DESC (tffs_mtd, "MTD device used for tiny flash file system with double buffering");
MODULE_DESCRIPTION("TFFS 'tiny flash file system with double buffering' driver version 2.2");
MODULE_LICENSE("GPL");
#define TFFS3_MODULE_VERSION "3.0"
MODULE_VERSION(TFFS3_MODULE_VERSION);

/*-----------------------------------------------------------------------------------------------*\
\*-----------------------------------------------------------------------------------------------*/

struct tffs_cdev tffs;

static const struct tffs_name_table tffs_fs_name_table[] =
	TFFS_FS_NAMETABLE_INITIALIZER;

/*-----------------------------------------------------------------------------------------------*\
\*-----------------------------------------------------------------------------------------------*/
static int tffs_thread(void *data)
{
	struct tffs_cdev *my_tffs;
	int result;
	struct tffs_core_handle *handle;

	my_tffs = (struct tffs_cdev *)data;

	my_tffs->thread_state = tffs3_thread_state_init;

	handle = TFFS3_Open(0, tffs3_mode_write);
	BUG_ON(IS_ERR_OR_NULL(handle));

	result = 0;
	do {
		pr_debug("[%s] waiting for events\n", __func__);
		my_tffs->thread_state = tffs3_thread_state_idle;
		if (wait_event_interruptible(my_tffs->event_wq,
					     test_and_clear_bit(TFFS_EVENT_BIT_TRIGGER,
								&my_tffs->pending_events))) {
			pr_err("[%s] interrupted while waiting for events, exiting\n", __func__);
			result = -EINTR;
			break;
		}

		my_tffs->thread_state = tffs3_thread_state_process;
		my_tffs->request_count++;

		/*--- auswerten des Events ---*/
		pr_debug("[%s] processing events 0x%08lx\n", __func__, my_tffs->pending_events);

		if (test_and_clear_bit(TFFS_EVENT_BIT_PANIC, &my_tffs->pending_events)) {
			pr_emerg("[%s] panic triggered\n", __func__);
			panic("Async panic triggered.\n");
		}

		if (kthread_should_stop() ||
		    test_and_clear_bit(TFFS_EVENT_BIT_CLEANUP, &my_tffs->pending_events)) {
			pr_debug("[%s] Cleanup\n", __func__);
			(void)TFFS3_Cleanup(handle);
		}

	} while (!kthread_should_stop());

	TFFS3_Close(handle);

	pr_info("[%s] event thread dead\n", __func__);

	my_tffs->thread_state = tffs3_thread_state_down;

	return result;
}

/*-----------------------------------------------------------------------------------------------*\
\*-----------------------------------------------------------------------------------------------*/
void tffs_send_event(unsigned long event)
{
	unsigned int i;

	pr_debug("[%s] Called with event 0x%08lx\n", __func__, event);

	event &= ~TFFS_EVENT_TRIGGER;
	if (!event)
		return;

	for_each_set_bit(i, &event, BITS_PER_LONG)
		set_bit(i, &tffs.pending_events);
	set_bit(TFFS_EVENT_BIT_TRIGGER, &tffs.pending_events);

	// call wake.._sync so caller won't be scheduled out immediately
	// and gets a chance to release the tffs core mutex
	wake_up_interruptible_sync(&tffs.event_wq);
}

/*-----------------------------------------------------------------------------------------------*\
\*-----------------------------------------------------------------------------------------------*/

#ifdef CONFIG_TFFS_HAS_CONFIG_FILES
static void __tffs_init tffs_create_config_files(void)
{
	const struct tffs_name_table *tbl;
	struct device *dev;
	dev_t devt;
	int i;

	for (i = 0; i < ARRAY_SIZE(tffs_fs_name_table); ++i) {
		tbl = &tffs_fs_name_table[i];
		devt = MKDEV(MAJOR(tffs.device), tbl->id);

		dev = device_create(tffs.osclass, NULL, devt, NULL,
				    "%s/%s", TFFS_ROOT_DIR, tbl->name);
		if (IS_ERR(dev))
			pr_err("Error creating device %s/%s: %ld\n",
			       TFFS_ROOT_DIR, tbl->name, PTR_ERR(dev));
	}
}
#else
static void __tffs_init tffs_create_config_files(void) { }
#endif

static int __tffs_init tffs_do_init(void)
{
	unsigned int dummy __maybe_unused;
	const char *action;
	struct device *dev;
	int major;
	int reason;

	memset(&tffs, 0x0, sizeof(tffs));

	/*--- reason = register_chrdev_region(tffs.device, 1, "tffs"); ---*/
	major = register_chrdev(0, "tffs", &tffs_fops);
	if (major < 0) {
		pr_err("[%s] __register_chrdev failed: %d\n", __func__, major);
		return major;
	}
	tffs.device = MKDEV(major, 0);

	reason = -ENODEV;

	init_waitqueue_head(&tffs.event_wq);

	if (TFFS3_Init()) {
		action = "Calling TFFS_Init";
		goto unregister_chrdev;
	}

	pr_debug("[tffs] Character device init successful\n");

	tffs.thread_state = tffs3_thread_state_off;
	tffs.kthread	  = kthread_run(tffs_thread, (void *)&tffs, "tffsd");
	if ((reason = PTR_ERR_OR_ZERO(tffs.kthread))) {
		action = "Creating kthread";
		goto unregister_chrdev;
	}

	tffs.osclass = class_create(THIS_MODULE, "tffs");
	if ((reason = PTR_ERR_OR_ZERO(tffs.osclass))) {
		action = "Creating class";
		goto stop_kthread;
	}

	action = "Creating devices";
	dev = device_create(tffs.osclass, NULL, tffs.device, NULL, "tffs");
	if ((reason = PTR_ERR_OR_ZERO(dev)))
		goto destroy_class;
	dev = device_create(tffs.osclass, NULL,
			    MKDEV(major, FLASH_FS_ID_PANIC_LOG),
			    NULL, "tffs_panic");
	if ((reason = PTR_ERR_OR_ZERO(dev)))
		goto destroy_devs1;
	dev = device_create(tffs.osclass, NULL,
			    MKDEV(major, FLASH_FS_ID_USER_LOG),
			    NULL, "tffs_userlog");
	if ((reason = PTR_ERR_OR_ZERO(dev)))
		goto destroy_devs2;

#ifdef CONFIG_PROC_FS
	tffs_proc_init(&tffs);
#endif
	avm_urlader_env_init();

	pr_info("TFFS: tiny flash file system driver. GPL (c) AVM Berlin (Version %s)\n",
		TFFS3_MODULE_VERSION);

#if defined(CONFIG_TFFS_EFI_SYNC)
	/* Check for TFFS marker set by bootloader. If this is found, the *\
	\* eMMC TFFS is handled there directly, so no sync is needed.     */
	reason = avm_efivar_get_one("AVM_EVA_TFFS", (uint8_t *)&dummy, sizeof(dummy));
	if (reason < 0) {
		pr_info("[%s] Eva TFFS marker not found, syncing EFI to TFFS.\n", __func__);
		avm_prom_tffs_sync();
	}
#endif

	if (tffs_erase_stat_init())
		pr_err("[%s] Failed to init NAND erase_cnt stats\n", __func__);

	tffs_create_config_files();

	return 0;

destroy_devs2:
	device_destroy(tffs.osclass, MKDEV(major, FLASH_FS_ID_PANIC_LOG));
destroy_devs1:
	device_destroy(tffs.osclass, tffs.device);
destroy_class:
	class_destroy(tffs.osclass);
stop_kthread:
	kthread_stop(tffs.kthread);
unregister_chrdev:
	unregister_chrdev(major, "tffs");
	pr_err("Error initializing tffs: %s: %d\n", action, reason);
	return reason;
}

#ifdef CONFIG_TFFS_AUTO_INIT
late_initcall(tffs_do_init);

int tffs_init(void)
{
	return 0;
}
#else
int tffs_init(void)
{
	return tffs_do_init();
}
#endif
