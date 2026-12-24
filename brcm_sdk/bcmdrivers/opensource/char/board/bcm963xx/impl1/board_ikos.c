/*
* <:copyright-BRCM:2016:DUAL/GPL:standard
*
*	Copyright (c) 2016 Broadcom
*	All Rights Reserved
*
* Unless you and Broadcom execute a separate written software license
* agreement governing use of this software, this software is licensed
* to you under the terms of the GNU General Public License version 2
* (the "GPL"), available at http://www.broadcom.com/licenses/GPLv2.php,
* with the following added to such license:
*
* As a special exception, the copyright holders of this software give
* you permission to link this software with independent modules, and
* to copy and distribute the resulting executable under terms of your
* choice, provided that you also meet, for each linked independent
* module, the terms and conditions of the license of that module.
* An independent module is a module which is not derived from this
* software. The special exception does not apply to any modifications
* of the software.
*
* Not withstanding the above, under no circumstances may you combine
* this software in any way with any other Broadcom software provided
* under a license other than the GPL, without Broadcom's express prior
* written consent.
*
* :>
*/

#include <linux/version.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/fs.h>
#include <linux/cdev.h>
#include <linux/errno.h>
#include <linux/module.h>
#include <linux/ctype.h>
#include <linux/sched.h>
#include <linux/device.h>
#include <linux/dma-mapping.h>
#include <linux/uaccess.h>
#include <linux/slab.h>
#include <bcmtypes.h>
#if defined(CONFIG_COMPAT)
#include "compat_board.h"
#endif
#include <board.h>
#include <linux/proc_fs.h>
#include <linux/delay.h>
#include <asm/arch_timer.h>
#include <bcm_ext_timer.h>


#if LINUX_VERSION_CODE < KERNEL_VERSION(5,17,0)
#define pde_data PDE_DATA
#endif

/* brcmboard device driver related variables */
static struct cdev brcmboard_cdev;
static struct device *brcmboard_device = NULL;
static struct class *brcmboard_cl	 = NULL;
static dev_t brcmboard_devId;

int add_proc_files(void);


static int board_open( struct inode *inode, struct file *filp )
{
	return 0;
}

static int board_release(struct inode *inode, struct file *filp)
{
	return 0;
}

int eNvramGet(char *param, char *value, int len)
{
	return 0;
}
EXPORT_SYMBOL(eNvramGet);

unsigned long long kerSysGetSdramSize(void)
{
	return 256*1024*1024;
}
EXPORT_SYMBOL(kerSysGetSdramSize);

int board_ioctl_mem_access(BOARD_MEMACCESS_IOCTL_PARMS* parms, char* kbuf, int len)
{
int i, j;
unsigned char *cp,*bcp;
unsigned short *sp,*bsp;
unsigned int *ip,*bip;
void *va;

	bcp = (unsigned char *)kbuf;
	bsp = (unsigned short *)bcp;
	bip = (unsigned int *)bcp;

	switch(parms->space) {
		case BOARD_MEMACCESS_IOCTL_SPACE_REG:
			va = ioremap((long)parms->address, len);
			break;
		case BOARD_MEMACCESS_IOCTL_SPACE_KERN:
			va = (void*)(uintptr_t)parms->address;
			break;
		default:
			va = NULL;
			return EFAULT;
	}
	//printk("memacecssioctl address started %08x mapped to %08x size is %d count is %d\n",(int)parms->address, (int)va, parms->size, parms->count);
	cp = (unsigned char *)va;
	sp = (unsigned short *)((long)va & ~1);
	ip = (unsigned int *)((long)va & ~3);
	for (i=0; i < parms->count; i++) {
		if ((parms->op == BOARD_MEMACCESS_IOCTL_OP_WRITE)
			|| (parms->op == BOARD_MEMACCESS_IOCTL_OP_FILL)) {
			j = 0;
			if (parms->op == BOARD_MEMACCESS_IOCTL_OP_WRITE)
			{
				j = i;
			}
			switch(parms->size) {
				case 1:
					cp[i] = bcp[j];
					break;
				case 2:
					sp[i] = bsp[j];
					break;
				case 4:
					ip[i] = bip[j];
					break;
			}
		} else {
				switch(parms->size) {
				case 1:
					bcp[i] = cp[i];
					break;
				case 2:
					bsp[i] = sp[i];
					break;
				case 4:
					bip[i] = ip[i];
					break;
			}
		}
	}

	if (va != (void*)(uintptr_t)parms->address)
	{
		iounmap(va);
	}
	return 0;
}

int memaccess(BOARD_MEMACCESS_IOCTL_PARMS *parms, int blen)
{

	unsigned char* kbuf=NULL;
	int ret=0;

	kbuf = (unsigned char *)kmalloc(blen, GFP_KERNEL);
	if (kbuf == NULL) {
		ret = -EFAULT;
		goto err;
	}

	/* Here we are overloading BOARD_IOCTL_PARMS with BOARD_MEMACCESS_IOCTL_PARMS
	 * so we need to copy it manually
	 */

	if (__copy_from_user((void*)kbuf, (void*)parms->buf, blen)) {
		printk("copy_from_user failed %s:%d\n", __FILE__, __LINE__);
		ret = -EFAULT;
		goto ext;
	}

	ret = board_ioctl_mem_access(parms, kbuf, blen);

	/* Here we are overloading BOARD_IOCTL_PARMS with BOARD_MEMACCESS_IOCTL_PARMS
	* so we need to copy it manually
	*/

	if(__copy_to_user((void *)parms->buf, (void*)kbuf, blen))
		printk("copy_to_user failed %s:%d \n", __FILE__, __LINE__);

ext:
	kfree(kbuf);
err:
	return ret;
}

int board_ioctl( struct inode *inode, struct file *flip,
		unsigned int command, unsigned long arg )
{
	int ret = 0;

	switch (command) {
	case BOARD_IOCTL_MEM_ACCESS:
		{
			BOARD_MEMACCESS_IOCTL_PARMS parms;
			int blen;

			/* Here we are overloading BOARD_IOCTL_PARMS with BOARD_MEMACCESS_IOCTL_PARMS
			* so we need to copy it manually
			*/
			if (copy_from_user((void*)&parms, (void*)arg, sizeof(parms))) {
				ret = -EFAULT;
				break;
			}

			if (parms.op == BOARD_MEMACCESS_IOCTL_OP_FILL) {
				blen = parms.size;
			} else {
				blen = parms.size * parms.count;
			}

			ret = memaccess(&parms, blen);

			if (copy_to_user((void *)(arg), (void*)&parms, sizeof(parms))) {
				printk("copy_to_user failed %s:%d \n", __FILE__, __LINE__);
				ret=-EFAULT;
			}
		}
		break;
	default:
		ret = -EINVAL;
		printk("board_ioctl: invalid command %x, cmd %d .\n",command,_IOC_NR(command));
		break;

	} /* switch */

	return ret;
} /* board_ioctl */

static DEFINE_MUTEX(ioctlMutex);

long board_unlocked_ioctl(struct file *filep, unsigned int cmd, unsigned long arg)
{
	struct inode *inode;
	long rt;

	inode = file_inode(filep);

	mutex_lock(&ioctlMutex);
	rt = board_ioctl( inode, filep, cmd, arg );
	mutex_unlock(&ioctlMutex);
	return rt;

}

static struct file_operations board_fops =
{
	open:	board_open,
	unlocked_ioctl: board_unlocked_ioctl,
#if defined(CONFIG_COMPAT)
	compat_ioctl: compat_board_ioctl,
#endif
	release:	board_release,
};

static spinlock_t lock;
static EXT_TIMER_NUMBER tmr=-1;
static u64 freq=0;
#define PERIPH_TIMER_CNT_MAX           ((0x1 << 30) - 1)
#define PERIPH_TIMER_PERIOD_MAX (PERIPH_TIMER_CNT_MAX/200)


static ssize_t __proc_set_profile(struct file *f, const char *buf, unsigned long cnt, void *data)
{
	unsigned long flags;
	char input[32] = {0};
	unsigned int delay_value;
	u64 gt_start, gt_end;
	u64 pt_start=0, pt_end=0;
	u64 ktime_start, ktime_end;

	if (__copy_from_user((void*)input, buf, cnt > sizeof(input)-1 ? sizeof(input)-1:cnt))
		return -EFAULT;

	if (0 != kstrtouint(input, 10, &delay_value))
		return -EFAULT;
	spin_lock_irqsave(&lock, flags);
	if (tmr == -1)
		tmr=ext_timer_alloc(-1, PERIPH_TIMER_PERIOD_MAX, NULL, 0);
	ext_timer_read_count(tmr, &pt_start);
	gt_start = arch_timer_read_counter();
	ktime_start = ktime_get_ns();
	udelay(delay_value);
	ktime_end = ktime_get_ns();
	ext_timer_read_count(tmr, &pt_end);
	gt_end = arch_timer_read_counter();
	if (freq == 0)
	 	freq=arch_timer_get_rate();
	spin_unlock_irqrestore(&lock, flags);

	printk("udelay %dus:\n", delay_value);
	printk("ktime(ns) %lld - %lld = %lld\n", ktime_end, ktime_start, (ktime_end-ktime_start));
	printk("generic timer cycle %lld - %lld = %lld\n", gt_end, gt_start, (gt_end-gt_start));
	printk("perf timer %lld - %lld = %lld\n", pt_end, pt_start, (pt_end-pt_start));
	printk("generic timer frequecny %lldHz\n", freq);
	return cnt;
}

static ssize_t proc_set_profile(struct file *file, const char *buff, size_t len, loff_t *offset)
{
	int ret=-1;
	if(*offset == 0) {
		*offset=__proc_set_profile(file, buff, len, pde_data(file_inode(file)));
		if(likely(*offset != 0)) //something went wrong
			ret=*offset;
	}
	return ret;

}

static struct proc_ops profile_proc = {
	.proc_write=proc_set_profile,
};

static int add_profile_proc_file(void)
{
	struct proc_dir_entry *p1;
	p1 = proc_create("profile", S_IWUSR | S_IRUSR, NULL, &profile_proc);
	if (p1 == NULL)
		return -1;
	return 0;
}

static int __init brcm_board_init( void )
{
	int ret;

	alloc_chrdev_region(&brcmboard_devId, 0, 2, "brcmboard");


	add_profile_proc_file();


	/* Create class and device ( /sys entries ) */
#if LINUX_VERSION_CODE >= KERNEL_VERSION(6,4,0)
	brcmboard_cl = class_create( "brcmboard");
#else
	brcmboard_cl = class_create(THIS_MODULE, "brcmboard");
#endif
	if(brcmboard_cl == NULL) {
		printk(KERN_ERR "Error creating device class\n");
		goto err_cdev_cleanup;
	}

	brcmboard_device = device_create(brcmboard_cl, NULL, brcmboard_devId, NULL, "brcmboard");
	if(brcmboard_device == NULL) {
		printk(KERN_ERR "Error creating device\n");
		goto err_class_cleanup;
	}

	/* Set the DMA masks for this device */
	dma_coerce_mask_and_coherent(brcmboard_device, DMA_BIT_MASK(32));

	/* Init the character device */
	cdev_init(&brcmboard_cdev, &board_fops);
	brcmboard_cdev.owner = THIS_MODULE;
	ret = cdev_add(&brcmboard_cdev, brcmboard_devId, 1);
	if(ret != 0) {
		printk(KERN_ERR "Error %d adding brcmboard driver", ret);
		goto err_device_cleanup;
	}
	else {
	printk("brcm_board_init done\n");
		return 0;
	}

err_device_cleanup:
	device_destroy(brcmboard_cl, brcmboard_devId);
err_class_cleanup:
	class_destroy(brcmboard_cl);
err_cdev_cleanup:
	cdev_del(&brcmboard_cdev);

	return -1;
}

module_init(brcm_board_init);
