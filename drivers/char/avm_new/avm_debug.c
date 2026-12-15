/*------------------------------------------------------------------------------------------*\
 *   
 *   Copyright (C) 2007 AVM GmbH <fritzbox_info@avm.de>
 *
 *   This program is free software; you can redistribute it and/or modify
 *   it under the terms of the GNU General Public License as published by
 *   the Free Software Foundation; either version 2 of the License, or
 *   (at your option) any later version.
 *
 *   This program is distributed in the hope that it will be useful,
 *   but WITHOUT ANY WARRANTY; without even the implied warranty of
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *   GNU General Public License for more details.
 *
 *   You should have received a copy of the GNU General Public License
 *   along with this program; if not, write to the Free Software
 *   Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA 
\*------------------------------------------------------------------------------------------*/

#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/proc_fs.h>
#include <linux/sched.h>
#include <asm/uaccess.h>
#include <linux/slab.h>
#include <linux/mm.h>
#include <asm/fcntl.h>
#include <asm/ioctl.h>
/*--- #include <asm/semaphore.h> ---*/
#include <asm/errno.h>
#include <linux/wait.h>
#include <linux/poll.h>
#include <linux/version.h>
#include <linux/avm_debug.h>
#include <linux/device.h>
#include <linux/socket.h>
#include <linux/jiffies.h>
#include <linux/un.h>
#include <linux/in.h>
#include <linux/inet.h>
#include <net/sock.h>
#ifdef CONFIG_KALLSYMS
#include <linux/kallsyms.h>
#endif/*--- #ifdef CONFIG_KALLSYMS ---*/
#if defined(CONFIG_SMP) && defined(CONFIG_MIPS)
#include <asm/yield_context.h>
#endif/*--- #else ---*//*--- #if defined(CONFIG_SMP) && defined(CONFIG_MIPS) ---*/
#include <linux/kthread.h>
#include <linux/kmsg_dump.h>

#include <linux/cdev.h>
#include <asm/mach_avm.h>

#include "avm_sammel.h"
#include "avm_debug.h"

#include <linux/fs.h>

#define DBG_ERR(args...)     printk(KERN_ERR args)
/*--- #define DBG_INFO(args...)     printk(KERN_INFO args) ---*/
#define DBG_INFO(args...)
/*--- #define DBG_NOTE(args...)     printk(KERN_INFO args) ---*/
#define DBG_NOTE(args...)

#define MAX_PRE_DMESGBUFFER   (1 << 15) 
/*------------------------------------------------------------------------------------------*\
 * Ersetzt printk: Aufruf per cat /dev/debug &
\*------------------------------------------------------------------------------------------*/
#define TRUE 1
#define FALSE 0

#define SKIP_SPACES(p) while((p) && *(p) && ((*(p) == ' ') || (*(p) == '\t'))) (p)++;
#define SKIP_UNTIL_SPACES(p) while((p) && *(p) && (*(p) != ' ') && (*(p) != '\t')) (p)++;
#define AVM_DBG_MODE     "AVM_PRINTK"
#define PRINTK_DBG_MODE  "STD_PRINTK"
#define AVM_DBG_EOF      "AVMDBG_EOF"
#define AVM_DBG_SIGNAL   "AVMDBG_SIGNAL"
#define AVM_DBG_TORTURE  "AVMDBG_TORTURE"
#define AVM_DBG_RDEV	 "AVMDBG_RDEV"

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _debug_client {
    void *refdata;
    char *prefix;
    void (*CallBackDebug)(char *string, void *refdata);
    struct _debug_client *next;
};
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static struct _avm_debug {
    unsigned int init;
    spinlock_t con_lock;
    spinlock_t client_lock;
    spinlock_t signallock;
    atomic_t   open_flag;
             unsigned char *buffer;
    volatile unsigned int read;
    volatile unsigned int write;
    volatile unsigned int wrap;
             unsigned int size;
             unsigned int lost;
    volatile unsigned int is_open;
             unsigned int major;
             unsigned int written;
             dev_t        device;
             struct cdev *cdev;
            unsigned char *prebuffer;  /* contains kernel-start log */
            unsigned int   prebuffer_len;
            unsigned int   prebuffer_idx;
            unsigned char  tmpbuf[PAGE_SIZE];
    struct class *osclass;
	wait_queue_head_t recvwait;
    struct _debug_client *dbg_clientAnker;
    unsigned int eof_sync;  /*--- erzwinge EOF bei read / liefere kernel-startlog  ---*/
    struct task_struct *kthread;
    unsigned int signal;
    wait_queue_head_t wait_queue;
    struct socket *s_push;
} avm_debug;

static int avm_debug_open(struct inode *inode, struct file *filp);
static int avm_debug_close(struct inode *inode, struct file *filp);
static long avm_debug_ioctl(struct file *, unsigned, unsigned long);
static ssize_t avm_debug_read(struct file *filp, char *read_buffer, size_t max_read_length, loff_t *read_pos);
static unsigned int avm_debug_poll(struct file *file, poll_table * wait);
static ssize_t avm_debug_write(struct file *filp, const char *write_buffer, size_t write_length, loff_t *write_pos);
static struct _debug_client *find_dbgclient_by_prefix(char *prefix);


static int avmdebug_thread( void *data );

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
avm_debug_write_t avm_debug_write_minor[AVM_DEBUG_MAX_MINOR + 1];
avm_debug_read_t avm_debug_read_minor[AVM_DEBUG_MAX_MINOR + 1];
avm_debug_open_t avm_debug_open_minor[AVM_DEBUG_MAX_MINOR + 1];
avm_debug_close_t avm_debug_close_minor[AVM_DEBUG_MAX_MINOR + 1];
avm_debug_ioctl_t avm_debug_ioctl_minor[AVM_DEBUG_MAX_MINOR + 1];

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static ssize_t avm_debug_write_dummy(struct file *filp __attribute__ ((unused)), const char *buff __attribute__ ((unused)), size_t count __attribute__ ((unused)), loff_t *off __attribute__ ((unused))) {
    return -ENOENT;
}

static ssize_t avm_debug_read_dummy(struct file *filp __attribute__ ((unused)), char *buff __attribute__ ((unused)), size_t count __attribute__ ((unused)), loff_t *off __attribute__ ((unused))) {
    return -ENOENT;
}

static long avm_debug_ioctl_dummy(struct file *filp __attribute__ ((unused)), unsigned cmd __attribute__ ((unused)), unsigned long arg __attribute__ ((unused))) {
    return -ENOENT;
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
struct file_operations avm_debug_fops = {
    owner:   THIS_MODULE,
    open:    avm_debug_open,
    release: avm_debug_close,
    write:   avm_debug_write,
    read:    avm_debug_read,
    unlocked_ioctl:   avm_debug_ioctl,
    poll:    avm_debug_poll,
};
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline int avmdebug_lock(spinlock_t *lock, unsigned long *flags, unsigned int force) {
#if defined(CONFIG_SMP)
    int try = 0;
#if defined(CONFIG_MIPS) 
    if(!yield_is_linux_context()) {
        *flags = 0;
        yield_spin_lock(lock);
        return 1;
    }
#endif/*--- #if defined(CONFIG_MIPS)  ---*/
    if(force) {
        spin_lock_irqsave(lock, *flags);
        return 1;
    }
    /*--- if interrupted with a fatal error on this vpe (and the other vpe is already disabled) ---*/
	while(!spin_trylock_irqsave(lock, *flags)) {
        if(try++ > 3) {
            return 0;
        }
        mdelay(1);
    }
#else/*--- #if defined(CONFIG_SMP)  ---*/
    spin_lock_irqsave(lock, *flags);
#endif /*--- #else ---*//*--- #if defined(CONFIG_SMP)  ---*/
    return 1;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline void avmdebug_unlock(spinlock_t *lock, unsigned long flags) {
#if defined(CONFIG_SMP) && defined(CONFIG_MIPS)
    yield_spin_unlock_irqrestore(lock, flags);
#else
    spin_unlock_irqrestore(lock, flags);
#endif/*--- #if defined(CONFIG_SMP) && defined(CONFIG_MIPS) ---*/
}
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int avm_debug_register_minor(int minor, 
                             avm_debug_open_t open,
                             avm_debug_close_t close,
                             avm_debug_write_t write,
                             avm_debug_read_t read,
                             avm_debug_ioctl_t ioctl
                             ) {

    if((minor < 1) || (minor > AVM_DEBUG_MAX_MINOR)) {
        return -ENXIO;
    }

    if((avm_debug_write_minor[minor] != avm_debug_write_dummy) ||
       (avm_debug_read_minor[minor] != avm_debug_read_dummy) ||
       (avm_debug_ioctl_minor[minor] != avm_debug_ioctl_dummy) ||
       (avm_debug_open_minor[minor] != NULL) ||
       (avm_debug_close_minor[minor] != NULL)) {
        return -EEXIST;
    }
    avm_debug_write_minor[minor] = write ? write : avm_debug_write_dummy;
    avm_debug_read_minor[minor]  = read ? read : avm_debug_read_dummy;
    avm_debug_ioctl_minor[minor] = ioctl ? ioctl : avm_debug_ioctl_dummy;
    avm_debug_open_minor[minor]  = open;
    avm_debug_close_minor[minor] = close;
    return 0;
}
EXPORT_SYMBOL(avm_debug_register_minor);

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int avm_debug_release_minor(int minor) {
    if((minor < 1) || (minor > AVM_DEBUG_MAX_MINOR)) {
        return -ENXIO;
    }
    avm_debug_write_minor[minor] = avm_debug_write_dummy;
    avm_debug_read_minor[minor]  = avm_debug_read_dummy;
    avm_debug_ioctl_minor[minor] = avm_debug_ioctl_dummy;
    avm_debug_open_minor[minor]  = NULL;
    avm_debug_close_minor[minor] = NULL;
    return 0;
}

EXPORT_SYMBOL(avm_debug_release_minor);

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int __init avm_debug_init(void) {
    int reason, minor;

    for(minor = 1 ; minor <= AVM_DEBUG_MAX_MINOR ; minor++) {
        avm_debug_write_minor[minor] = avm_debug_write_dummy;
        avm_debug_read_minor[minor]  = avm_debug_read_dummy;
        avm_debug_ioctl_minor[minor] = avm_debug_ioctl_dummy;
        avm_debug_open_minor[minor]  = NULL;
        avm_debug_close_minor[minor] = NULL;
    }

    memset((void *)&avm_debug, 0, sizeof(avm_debug));
    DBG_INFO("[avm_debug] register_chrdev_region()\n");
#ifndef CONFIG_MACH_BCM963138
    reason = alloc_chrdev_region(&avm_debug.device, 0, AVM_DEBUG_MINOR_COUNT, "debug");
#else
    avm_debug.device = MKDEV(AVM_DEBUG_MAJOR, 0);
    reason = register_chrdev_region(avm_debug.device, AVM_DEBUG_MINOR_COUNT, "debug");
#endif
    if(reason) {
        DBG_ERR("[avm_debug] register_chrdev_region failed: reason %d!\n", reason);
        return -ERESTARTSYS;
    }
	avm_debug.cdev = cdev_alloc();
	if (!avm_debug.cdev) {
        unregister_chrdev_region(avm_debug.device, AVM_DEBUG_MINOR_COUNT);
        DBG_ERR("[avm_debug] cdev_alloc failed!\n");
        return -ERESTARTSYS;
    }
    spin_lock_init(&avm_debug.client_lock);
    spin_lock_init(&avm_debug.con_lock);
    spin_lock_init(&avm_debug.signallock);
    init_waitqueue_head(&avm_debug.recvwait);

    avm_debug.cdev->owner = avm_debug_fops.owner;
    avm_debug.cdev->ops = &avm_debug_fops;
    kobject_set_name(&(avm_debug.cdev->kobj), "debug");
		
    avm_debug.size = 256 * 1024;
    avm_debug.buffer = kzalloc(avm_debug.size + MAX_PRE_DMESGBUFFER, GFP_KERNEL);
    if(avm_debug.buffer == NULL) {
        DBG_ERR("[avm_debug] Could not allocate debug buffer space!\n");
        return -ENOMEM;
    }
    DBG_INFO("[avm_debug] major %d (success)\n", MAJOR(avm_debug.device));
    avm_debug.prebuffer = avm_debug.buffer + avm_debug.size;    /* contains kernel-start log */
    if(cdev_add(avm_debug.cdev, avm_debug.device, AVM_DEBUG_MINOR_COUNT)) {
        kobject_put(&avm_debug.cdev->kobj);
        unregister_chrdev_region(avm_debug.device, AVM_DEBUG_MINOR_COUNT);
        DBG_ERR("[avm_debug] cdev_add failed!\n");
        return -ERESTARTSYS;
    }
    /*--- Geraetedatei anlegen: ---*/
    avm_debug.osclass = class_create(THIS_MODULE, "debug");
    device_create(avm_debug.osclass, NULL, 1, NULL, "%s%d", "debug", 0);
    init_waitqueue_head(&avm_debug.wait_queue);

	avm_debug.kthread = kthread_run(avmdebug_thread, &avm_debug,
					"avm_debugd");
	BUG_ON((avm_debug.kthread == NULL) || IS_ERR(avm_debug.kthread));

    atomic_set(&avm_debug.open_flag, 0);
    avm_debug.init = 1;
    return 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline int avm_debug_kthread_exit(struct task_struct **_kthread) {
	struct task_struct *kthread = *_kthread;

	if (!kthread) {
		return -EINVAL;
    }
	return kthread_stop(kthread);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void avm_debug_cleanup(void) {
    if(avm_debug.init == 0) {
        return;
    }
    avm_debug.init = 0;

	avm_debug_kthread_exit(&avm_debug.kthread);

    DBG_INFO("[avm_debug] unregister_chrdev(%u)\n", MAJOR(avm_debug.device));
    device_destroy(avm_debug.osclass, 1);
    class_destroy(avm_debug.osclass);
    cdev_del(avm_debug.cdev);
    unregister_chrdev_region(avm_debug.device, AVM_DEBUG_MINOR_COUNT);
    if(avm_debug.buffer != NULL)
        kfree(avm_debug.buffer);
}
/*-----------------------------------------------------------------------------------------------*\
\*-----------------------------------------------------------------------------------------------*/
static int avm_debug_open(struct inode *inode, struct file *filp) {
    int minor = MINOR(inode->i_rdev);
    filp->private_data = (void *)minor;

    if(avm_debug_open_minor[minor]) {
        return (*avm_debug_open_minor[minor])(inode, filp);
    }
    /*--- printk_linux(KERN_ERR"[avm_debug]: avm_debug_open: %x %d\n", filp->f_mode, atomic_read(&avm_debug.open_flag)); ---*/
    if(filp->f_mode & FMODE_READ){
        if(atomic_add_return(1, &avm_debug.open_flag) > 1) {
            return -EBUSY;
        }
    }
    DBG_INFO("[avm_debug]: avm_debug_open:\n");
    return 0;
}
/*-----------------------------------------------------------------------------------------------*\
\*-----------------------------------------------------------------------------------------------*/
static int avm_debug_close(struct inode *inode, struct file *filp) {
    unsigned int minor = (unsigned int)filp->private_data;
    DBG_INFO("[avm_debug]: avm_debug_close:\n");

    if(avm_debug_close_minor[minor]) {
        return (*avm_debug_close_minor[minor])(inode, filp);
    }
    if(filp->f_mode & FMODE_READ){
        atomic_set(&avm_debug.open_flag, 0);
    }
    return 0;
}
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static long avm_debug_ioctl(struct file *filp, unsigned cmd, unsigned long args) {
    unsigned int minor = (unsigned int)filp->private_data;

    if(avm_debug_ioctl_minor[minor])
        return (*avm_debug_ioctl_minor[minor])(filp, cmd, args);

    return -ENXIO;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline unsigned int inc_idx(unsigned int idx, unsigned int max_idx) {
    if(++idx >= max_idx) {
        return 0;
    }
    return idx;
}

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void avm_debug_enable_avm_printk(void) {
#ifdef CONFIG_PRINTK
	printk_avm_console_bend(1);
#endif /* CONFIG_PRINTK */
}

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void avm_debug_disable_avm_printk(void) {
#ifdef CONFIG_PRINTK
	printk_avm_console_bend(0);
#endif /* CONFIG_PRINTK */
}

static struct timer_list torture_Timer[NR_CPUS];
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void torture(void *info) {
    unsigned long timer = (unsigned long)info;
    unsigned long flags;

    local_irq_save(flags);

    /* Always use original Linux printk */
    printk_linux(KERN_ERR "\nblock cpu%x for %lu ms\n",
		raw_smp_processor_id(), timer);

    while(timer--) {
        udelay(1000);
    }

    printk_linux(KERN_ERR "end block\n");

    local_irq_restore(flags);
}

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void torture_function(unsigned long context)
{
	printk_linux(KERN_ERR "\nblock timer on cpu%x for %lu ms\n",
		     raw_smp_processor_id(), context);

	while (context--)
		udelay(1000);

	printk_linux(KERN_ERR "end timerblock\n");
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static int avmdebug_get_kmsg(unsigned char *buf, unsigned long maxlen) {
#if LINUX_VERSION_CODE >= KERNEL_VERSION(3, 10, 0)
    size_t len;
    if(kmsg_dump_get_buffer_nocontext(0, buf, maxlen, &len) == true) {
        maxlen = len;
    }
#elif defined(CONFIG_TFFS_PANIC_LOG)
    char *log_buf;
    unsigned long log_end, log_anzahl, len;

    len = printk_get_buffer(&log_buf, &log_end, &log_anzahl);
    if(log_anzahl < len) {  /*--- alles im Buffer ---*/
        maxlen = min(maxlen, log_anzahl);
        log_end = 0;
    } else {
        maxlen = min(maxlen, len - log_end);
    }
    memcpy(buf, log_buf + log_end, maxlen);
#else/*--- #ifdef CONFIG_TFFS_PANIC_LOG ---*/
    maxlen = 0;
#endif/*--- #else ---*//*--- #ifdef CONFIG_TFFS_PANIC_LOG ---*/
    return maxlen;
}
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static ssize_t avm_debug_write(struct file *filp, const char *write_buffer, size_t write_length, loff_t *write_pos) {
    char Buffer[512], *p, *pa = NULL;
	
	if(filp) {
		unsigned int minor = (unsigned int)filp->private_data;
		if(avm_debug_write_minor[minor])
			return (*avm_debug_write_minor[minor])(filp, write_buffer, write_length, write_pos);
	}
    if(write_pos != NULL) {
        DBG_INFO("[avm_debug]: write_length = %u *write_pos = 0x%LX\n", write_length, *write_pos);
    }

    if(write_length >= sizeof(Buffer)) {
        write_length = sizeof(Buffer) - 1;
        DBG_NOTE("[avm_debug] long line reduce to %u bytes\n", write_length);
    }
    if(filp == NULL) {
        memcpy(Buffer, write_buffer, write_length);
    } else {
        if(copy_from_user(Buffer, write_buffer, write_length)) {
            DBG_ERR("[avm_debug]: write: copy_from_user failed\n");
            return -EFAULT;
        }
    }
    /*--------------------------------------------------------------------------------------*\
    \*--------------------------------------------------------------------------------------*/
    Buffer[write_length] = '\0';
    DBG_NOTE("[avm_debug] len %u = '%s'\n", write_length, Buffer);
    p = strchr(Buffer, 0x0A);
    if(p) {
        *p = '\0';
        pa = p + 1;
        write_length = strlen(Buffer) + 1;
        DBG_NOTE("[avm_debug] multi line reduce to %u bytes. remain %s\n", write_length, pa);
    }
    p = Buffer;
    /*--------------------------------------------------------------------------------------*\
     * cmd extrahieren
    \*--------------------------------------------------------------------------------------*/
    SKIP_SPACES(p);
    if(!strncmp(AVM_DBG_MODE, p, sizeof(AVM_DBG_MODE) - 1)) {
        p += sizeof(AVM_DBG_MODE) - 1;

        SKIP_SPACES(p);
        if(avm_debug.prebuffer_len == 0) {
            /*--- get kernel-start log ---*/
            avm_debug.prebuffer_len = avmdebug_get_kmsg(avm_debug.prebuffer, MAX_PRE_DMESGBUFFER);
            /*--- printk(KERN_ERR"[avm_debug] save kernel-start log: %d bytes\n", __func__, avm_debug.prebuffer_len); ---*/
        }
        printk(KERN_ERR "\n[avm_debug] redirecting kernel-messages (/dev/debug)\n");
        avm_debug_enable_avm_printk();
    } else if(!strncmp(PRINTK_DBG_MODE, p, sizeof(PRINTK_DBG_MODE) - 1)) {
        printk_linux("[avm_debug] standard kernel-messages\n");
        avm_debug_disable_avm_printk();
    } else if(!strncmp(AVM_DBG_EOF, p, sizeof(AVM_DBG_EOF) - 1)) {
        int val;
        p += sizeof(AVM_DBG_EOF) - 1;
        SKIP_SPACES(p);
        val = *p - '0';
        if(val == 1) {
            /*--- abwaertskompatibel: '1+'  entspricht 2  ---*/
            if((p[1]) == '+') {
                val = 2;
            }
        }
        if(val == 1) {
        } else if(val == 2) {
            avm_debug.prebuffer_idx = 0;
        } else {
            val = 0;
        }
        avm_debug.eof_sync = val;
        /*--- printk(KERN_ERR"\n[avm_debug]eofsync %d\n", avm_debug.eof_sync); ---*/
    } else if(!strncmp(AVM_DBG_SIGNAL, p, sizeof(AVM_DBG_SIGNAL) - 1)) {
        int val = -1;
        p += sizeof(AVM_DBG_SIGNAL) - 1;
        SKIP_SPACES(p);
        if(*p) sscanf(p, "%d", &val);
        if(val != -1) {
            if(pa) avm_DebugPrintf(KERN_ERR"avm_DebugSignal: %s\n", pa);
            avm_DebugSignal(val | 0x80000000);
        }
    } else if(!strncmp(AVM_DBG_TORTURE, p, sizeof(AVM_DBG_TORTURE) - 1)) {
        unsigned int cpu   =  0;
        unsigned int timer =  0;
        int val   = -1;
        p += sizeof(AVM_DBG_TORTURE) - 1;
        SKIP_SPACES(p);
        if(*p) sscanf(p, "%d", &val);
        SKIP_UNTIL_SPACES(p);
        SKIP_SPACES(p);
        if(*p) sscanf(p, "%x", &cpu);
        SKIP_UNTIL_SPACES(p);
        SKIP_SPACES(p);
        if(*p) sscanf(p, "%x", &timer);
        if(val != -1) {
            /*--- printk("%d %d\n", val, cpu); ---*/
            if(timer && (cpu < NR_CPUS)) {
                init_timer(&torture_Timer[cpu]);
                torture_Timer[cpu].data     = (unsigned long)val;
                torture_Timer[cpu].function = torture_function;
                torture_Timer[cpu].expires  = jiffies + HZ * timer;
                add_timer_on(&torture_Timer[cpu], cpu);
            } else 
#if defined(CONFIG_SMP)
            if(cpu != raw_smp_processor_id()) {
                smp_call_function_single(cpu, torture, (void *)val, 0);
            } else 
#endif /*--- #if defined(CONFIG_SMP) ---*/
                torture((void *)val);
        }
#if defined(REMOTEDEV_SERVER_TEST)
    } else if(!strncmp(AVM_DBG_RDEV, p, sizeof(AVM_DBG_RDEV) - 1)) {
        int val   = -1;
		unsigned int proto = 0;
        p += sizeof(AVM_DBG_RDEV) - 1;
        SKIP_SPACES(p);
        if(*p) sscanf(p, "%d", &val);
        SKIP_UNTIL_SPACES(p);
        SKIP_SPACES(p);
        if(*p) sscanf(p, "%x", &proto);

		remotedev_servertest(val, proto, p);
#endif/*--- #if defined(REMOTEDEV_SERVER_TEST) ---*/
    } else {
        struct _debug_client *pdbg = find_dbgclient_by_prefix(p);
        if(pdbg) {
            pdbg->CallBackDebug(p + strlen(pdbg->prefix), pdbg->refdata);
#ifdef CONFIG_PRINTK
        } else {
            printk(KERN_ERR"\n[avm_debug]unknown mode: use: %s, %s or %s <on>\n", PRINTK_DBG_MODE, AVM_DBG_MODE, AVM_DBG_EOF);
#endif /*--- #ifdef CONFIG_PRINTK ---*/
        }
    }
    return write_length;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static struct _debug_client *find_dbgclient_by_prefix(char *prefix){
    struct _debug_client *pdbg;
    unsigned long flags;

    avmdebug_lock(&avm_debug.client_lock, &flags, 1);
    pdbg = avm_debug.dbg_clientAnker;
    while(pdbg) {
        if(strncmp(prefix, pdbg->prefix, strlen(pdbg->prefix)) == 0) {
            avmdebug_unlock(&avm_debug.client_lock, flags);
            return pdbg;
        }
        pdbg = pdbg->next;
    }
    avmdebug_unlock(&avm_debug.client_lock, flags);
    return NULL;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static struct _debug_client *add_dbgclient(char *prefix, void (*CallBackDebug)(char *string, void *refdata), void *refdata){
    struct _debug_client *pdbg;
    unsigned long flags;
    pdbg = kmalloc(sizeof(struct _debug_client) + strlen(prefix) + 1, GFP_KERNEL);
    if(pdbg == NULL) {
        return NULL;
    }
    pdbg->CallBackDebug = CallBackDebug;
    pdbg->refdata       = refdata;
    pdbg->prefix        = (char *)pdbg + sizeof(struct _debug_client);
    strcpy(pdbg->prefix, prefix);
    pdbg->next = NULL;
    avmdebug_lock(&avm_debug.client_lock, &flags, 1);
    pdbg->next                = avm_debug.dbg_clientAnker;
    avm_debug.dbg_clientAnker = pdbg;
    avmdebug_unlock(&avm_debug.client_lock, flags);
    return pdbg;
}
/*-------------------------------------------------------------------------------------*\
 * Debug-Funktion am Treiber anmelden
 * prefix: der Inputdaten werden nach diesem Prefix durchsucht, und bei Match 
 * wird die CallbackFkt aufgerufen
 * um also den string 'blabla=haha' zum Treiber angemeldet mit prefix 'unicate_' zu transportieren
 * ist einfach ein "echo unicate_blabla=haha >/dev/debug" auf der Konsole auszufuehren
 * ret: handle (fuer UnRegister)
\*-------------------------------------------------------------------------------------*/
void *avm_DebugCallRegister(char *prefix, void (*CallBackDebug)(char *string, void *refdata), void *refdata){
    struct _debug_client *client;
    DBG_INFO("[avm_debug] DebugCallRegister(\"%s\", 0x%p, %p)\n",prefix, CallBackDebug, refdata);

    if(prefix == NULL || CallBackDebug == NULL) {
        DBG_ERR("[avm_debug] DebugCallRegister(\"%s\", 0x%p, %p): invalid param\n",prefix, CallBackDebug, refdata);
        return NULL;
    }
    SKIP_SPACES(prefix);
    client = find_dbgclient_by_prefix(prefix);
    if(client) {
        DBG_ERR("[avm_debug]DebugCallRegister: prefix '%s' already exist\n", prefix);
        return NULL;
    }
    return add_dbgclient(prefix, CallBackDebug, refdata);
}
EXPORT_SYMBOL(avm_DebugCallRegister);

/*--------------------------------------------------------------------------------*\
 * Debug-Funktion am Treiber abmelden
\*--------------------------------------------------------------------------------*/
void avm_DebugCallUnRegister(void *handle){
    struct _debug_client *pdbg, *prev = NULL;
    unsigned long flags;
    DBG_INFO("[avm_debug]avm_DebugCallUnRegister: %p done\n", handle);
    avmdebug_lock(&avm_debug.client_lock, &flags, 1);
    pdbg = avm_debug.dbg_clientAnker;
    while(pdbg) {
        if(pdbg == handle) {
            if(prev == NULL) {
                avm_debug.dbg_clientAnker = pdbg->next;
            } else {
                prev->next = pdbg->next;
            }
            avmdebug_unlock(&avm_debug.client_lock, flags);
            kfree(pdbg);
            DBG_INFO("[avm_debug]avm_DebugCallUnRegister: %p done\n", pdbg);
            return;
        }
        prev = pdbg;
        pdbg = pdbg->next;
    }
    avmdebug_unlock(&avm_debug.client_lock, flags);
    DBG_ERR("[avm_debug]avm_DebugCallUnRegister: error: no handle for %p found\n", pdbg);
}
EXPORT_SYMBOL(avm_DebugCallUnRegister);

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static unsigned int avm_debug_poll(struct file *file, poll_table * wait) {
    unsigned int mask = POLLOUT;

    poll_wait(file, &avm_debug.recvwait, wait);
	if (avm_debug.read != avm_debug.write) {
        mask |= POLLIN | POLLRDNORM;
    }
    return mask;
}
#define AVM_DBGWRAP_STR "[AVMDBG_OVR]"

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static ssize_t avm_debug_read(struct file *filp, char *read_buffer, size_t max_read_length, loff_t *read_pos) {
    unsigned int copy_length = 0;
    unsigned int local_read, local_write;
    unsigned long flags;
    unsigned int minor = (unsigned int)filp->private_data;

    if(avm_debug_read_minor[minor]) {
        return (*avm_debug_read_minor[minor])(filp, read_buffer, max_read_length, read_pos);
    }
    if(max_read_length > sizeof(avm_debug.tmpbuf)) {
        max_read_length = sizeof(avm_debug.tmpbuf);
    }
    for( ;; ) {
        if(avm_debug.eof_sync == 2) {
            /*--- we want the start-log of kernel ---*/
            copy_length = min(max_read_length, avm_debug.prebuffer_len - avm_debug.prebuffer_idx);
            if(copy_length) {
                if(copy_to_user(read_buffer, avm_debug.prebuffer + avm_debug.prebuffer_idx, copy_length)) {
                    return -EFAULT;
                }
                avm_debug.prebuffer_idx += copy_length;
                return copy_length;
            }
            return -EPIPE;
        }
        if(avmdebug_lock(&avm_debug.con_lock, &flags, 0) == 0) {
            /*--- printk_linux(KERN_ERR"%s: #no lock get\n\n", __func__); ---*/
            if (filp->f_flags & O_NONBLOCK) {
                return -EAGAIN;
            }
            interruptible_sleep_on_timeout(&avm_debug.recvwait, HZ / 10);
            if (signal_pending(current)) {
                return -ERESTARTNOHAND;
            }
            continue;
        }
        local_read  = avm_debug.read;
        local_write = avm_debug.write;
        if(local_read == local_write) {
            if(avm_debug.eof_sync == 1) {
                avm_debug.eof_sync = 3;
                /*--- Debugbuffer nochmal reaktivieren ---*/
                if(avm_debug.written >= avm_debug.size) {
                    avm_debug.read = inc_idx(avm_debug.write, avm_debug.size);
                } else {
                    avm_debug.read = 0;
                }
                printk(KERN_ERR"---> reanimated debugbuffer: read=%d write=%d, written=%d <---\n", avm_debug.read, avm_debug.write, avm_debug.written);
            }
            avmdebug_unlock(&avm_debug.con_lock, flags);
            if(avm_debug.eof_sync) {
                /*--- erzwinge Beenden von cat etc. ---*/
                return -EPIPE;
            }
            if (filp->f_flags & O_NONBLOCK) {
                return -EAGAIN;
            }
            interruptible_sleep_on_timeout(&avm_debug.recvwait, HZ / 10);
            if (signal_pending(current)) {
                return -ERESTARTNOHAND;
            }
            continue;
        }
        if(unlikely(avm_debug.wrap)) {
            if(max_read_length >= sizeof(AVM_DBGWRAP_STR) - 1) {
                avm_debug.wrap = 0;
                copy_length = sizeof(AVM_DBGWRAP_STR) - 1;
                memcpy(avm_debug.tmpbuf, AVM_DBGWRAP_STR, copy_length);
                goto wrap_continue;
            }
        }
        if(local_read <= local_write) {
            copy_length = local_write - local_read;
        } else {
            copy_length = avm_debug.size - local_read;
        }
        /*--- printk_linux(KERN_ERR"%s: filp=%p(%s) #copy_length=%u local_read=%u local_write=%u\n\n\n\n", __func__, filp, current->comm, copy_length, local_read, local_write); ---*/
        if(copy_length > max_read_length) {
            copy_length = max_read_length;
        }
        memcpy(avm_debug.tmpbuf, avm_debug.buffer + local_read, copy_length);
        if(avm_debug.read + copy_length >= avm_debug.size) {
            avm_debug.read = 0;
        } else {
            avm_debug.read += copy_length;
        }
wrap_continue:
        wmb();
        avmdebug_unlock(&avm_debug.con_lock, flags);
        /*--- copy_to_user() maybe sleep - tmpbuf needed ---*/
        if(copy_to_user(read_buffer, avm_debug.tmpbuf, copy_length)) {
            /*--- DBG_ERR("[avm_debug]: copy_to_user failed (read_pos %llu / copy length %u)\n", read_pos ? *read_pos : 0, copy_length); ---*/
            return -EFAULT;
        }
        break;
    }
    if(read_pos)*read_pos += copy_length;
    return copy_length;
}
#if 0
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static unsigned int avm_debugfill(void) {
    unsigned long size;
    
    if(avm_debug.read > avm_debug.write) {
        size = avm_debug.size - (avm_debug.read - avm_debug.write);
    } else {
        size = avm_debug.write - avm_debug.read;
    }
    return size;
}
#endif
/*------------------------------------------------------------------------------------------*\
 * console-output from printk to debug-device
 * ret: 0  consumed
 *      1: Ausgabe ueber Standardkonsole
\*------------------------------------------------------------------------------------------*/
int avm_debug_console_write(const char *text, int len){
    unsigned int local_read, local_write, wrap = 0;
    unsigned long flags;

    if(oops_in_progress) {
        return 1;
    }
    if(unlikely(avm_debug.init == 0)) {
        return 0;
    }
    if(unlikely(text == NULL) || unlikely(len == 0)) {
        return 0;
    }
    if(avmdebug_lock(&avm_debug.con_lock, &flags, 0)) {
        local_write = avm_debug.write;
        local_read  = avm_debug.read;
        avm_debug.written += len;
        while(len--) {
            avm_debug.buffer[local_write] = *text++;
            local_write = inc_idx(local_write, avm_debug.size);
            if(local_write == local_read) {
                wrap++;
            }
        }
        if(unlikely(wrap)) {
            avm_debug.read = inc_idx(local_write, avm_debug.size);
            avm_debug.wrap = wrap;
        }
        avm_debug.write = local_write;
        mb();
        avmdebug_unlock(&avm_debug.con_lock, flags);
#if defined(CONFIG_SMP) && defined(CONFIG_MIPS)
        /*--- somit darf avmDebug_Printf auch im yield-context verwendet werden ---*/
        if(yield_is_linux_context())
#endif/*--- #if defined(CONFIG_SMP)  ---*/
            wake_up(&avm_debug.recvwait);
    }
    return 0;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#if LINUX_VERSION_CODE >= KERNEL_VERSION(3, 10, 0)
int vprintk_avm(const char *format, va_list args)
{
	return vprintk_emit(FORCE_PRINTK_AVM_FACILITIES_VALUE, -1, NULL, 0,
			    format, args);
}
EXPORT_SYMBOL(vprintk_avm);
#endif
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
inline void avm_DebugvPrintf(const char *format, va_list args)
{
        vprintk_avm(format, args);
}
EXPORT_SYMBOL(avm_DebugvPrintf);
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
int printk_avm(const char *format, ...)
{
	int ret;
	va_list args;

	va_start(args, format);
	ret = vprintk_avm(format, args);
	va_end(args);

	return ret;
}
EXPORT_SYMBOL(printk_avm);
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void avm_DebugPrintf(const char *format, ...) {
    va_list args;
    va_start(args, format);
    vprintk_avm(format, args);
    va_end(args);
}
EXPORT_SYMBOL(avm_DebugPrintf);
/*--------------------------------------------------------------------------------*\
 * signal 0 .. 31
 * signal: 0 -> pushmail 2
 * signal: 1 -> crashreport
\*--------------------------------------------------------------------------------*/
void avm_DebugSignal(unsigned int signal){
    if(avm_debug.init) {
        unsigned long flags;
        avm_DebugPrintf(KERN_ERR"%s: %x %s %d\n", __func__, signal & 0x1F, signal & 0x80000000 ? "user pid:" : "kernel info:", (signal & ~0x80000000) >> 8);
        signal &= 0x1F;
        avmdebug_lock(&avm_debug.signallock, &flags, 1);
        avm_debug.signal |= 0x1 << signal;
        avmdebug_unlock(&avm_debug.signallock, flags);
#if defined(CONFIG_AVM_IPI_YIELD)
        yield_wake_up_interruptible(&avm_debug.wait_queue);
#else/*--- #if defined(CONFIG_AVM_IPI_YIELD) ---*/
        wake_up_interruptible(&avm_debug.wait_queue);
#endif/*--- #else ---*//*--- #if defined(CONFIG_AVM_IPI_YIELD) ---*/
    }
}
EXPORT_SYMBOL(avm_DebugSignal);

/*--------------------------------------------------------------------------------*\
 * signal 0 .. 31
\*--------------------------------------------------------------------------------*/
void avm_DebugSignalLog(unsigned int signal, char *fmt, ...){
    if(avm_debug.init) {
        va_list marker;
        va_start(marker,fmt);
        avm_DebugPrintf("avm_DebugSignal:");
        avm_DebugvPrintf(fmt, marker);
        avm_DebugPrintf("\n");
        va_end(marker);
        avm_DebugSignal(signal);
    }
}
EXPORT_SYMBOL(avm_DebugSignalLog);

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static int send_buf(struct socket *sock, struct sockaddr_un *paddr, unsigned char *buffer, unsigned length, unsigned wait) {
	struct msghdr		msg;
	struct iovec		iov;
	mm_segment_t oldfs;

	if (sock->sk == NULL) {
		return 0;
	}
    iov.iov_base = (void *)buffer;
    iov.iov_len = length;

	msg.msg_name        = paddr;
	msg.msg_namelen     = sizeof(*paddr);
    msg.msg_iov         = &iov;
    msg.msg_iovlen      = 1;
    msg.msg_control     = NULL;
    msg.msg_controllen  = 0;
	msg.msg_flags       = wait ? 0 : MSG_DONTWAIT;

    oldfs = get_fs(); set_fs(KERNEL_DS);
    length = sock_sendmsg(sock, &msg, length);
    set_fs(oldfs);
    return length;
}
#define ARRAY_EL(a) (sizeof(a) / sizeof((a)[0]))
#define PUSHMSG(a) { str: "\x80"a, size: sizeof(a) + 1 }
static struct _pushmsg {
    char *str;
    int size;
}  pushmsg[] =  {
    PUSHMSG("pushmail 2"),
    PUSHMSG("crashreport")
}; 
/*--------------------------------------------------------------------------------*\
 * aus dem Thread-Kontext pushmsg an den ctrlmgr
\*--------------------------------------------------------------------------------*/
static void push_mail(struct _avm_debug *pdbg, unsigned int mode) {
    struct sockaddr_un addr;
    int err;
#if defined(CONFIG_ARCH_GEN3)
    avm_DebugPrintf(KERN_ERR"[avmdebug] x86: mysterious crash when push_mail send active-> todo ????\n", __func__);
	return;
#endif/*--- #if defined(CONFIG_ARCH_GEN3) ---*/
    memset(&addr, 0x0, sizeof(addr));
    if(pdbg->s_push == NULL) {
        if((err = sock_create(AF_UNIX, SOCK_DGRAM, 0, &pdbg->s_push)) < 0) {
            avm_DebugPrintf(KERN_ERR"[avmdebug]%s: error during creation of socket %d\n", __func__, err);
            return;
        }
        addr.sun_family = AF_UNIX;
        snprintf(addr.sun_path, sizeof(addr.sun_path), "/var/tmp/me_avmdebug.ctl");
        if((pdbg->s_push->ops == NULL) || 
		   (pdbg->s_push->ops->bind == NULL) ||
		   (err = pdbg->s_push->ops->bind(pdbg->s_push, (struct sockaddr *)&addr, sizeof(addr))) < 0) {
            avm_DebugPrintf(KERN_ERR"[avmdebug]%s:bind failed %d\n", __func__, err);
            sock_release(pdbg->s_push);
            pdbg->s_push = NULL;
            return;
        }
    }
    if(mode >= ARRAY_EL(pushmsg)) {
        mode = 0;
    }
    avm_DebugPrintf(KERN_ERR"[avmdebug] push: %s\n", pushmsg[mode].str + 1);
    addr.sun_family = AF_UNIX;
    snprintf(addr.sun_path, sizeof(addr.sun_path), "/var/tmp/me_ctlmgr.ctl");

   if((err = send_buf(pdbg->s_push, &addr, pushmsg[mode].str, pushmsg[mode].size, 1)) != pushmsg[mode].size) {
      avm_DebugPrintf(KERN_ERR"[avmdebug]%s: failed with ret=%d\n", __func__, err);
   }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void push_mailexit(struct _avm_debug *pdbg) {
#if 0
   if(pdbg->s_push->file && s_push->file->f_dentry && s_push->file->f_dentry->d_op && s_push->file->f_dentry->d_op->d_release) {
       avm_DebugPrintf("unlink %s\n", addr.sun_path);
       s_push->file->f_dentry->d_op->d_release(s_push->file->f_dentry);
       /*--- s_push->file->f_dentry->d_op->d_delete(s_push->file->f_dentry); ---*/
   }
   err = sys_unlink(addr.sun_path);
   avm_DebugPrintf("sys_unlink %s %d\n", addr.sun_path, err);
#endif
    if(pdbg->s_push) {
        sock_release(pdbg->s_push);
        pdbg->s_push = NULL;
    }
}
#define TIME_DIFF(act, old) ((unsigned long)(act) - (unsigned long)(old)) 
#define PUSHMAIL_RETRIGGER  (300 * HZ)      /*--- alle 5 Minuten ---*/
#define AVMDEBUGTHREAD_WAKE_UP  (60 * 60 * HZ)
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static int avmdebug_thread(void *data) {
	struct _avm_debug *pdbg = (struct _avm_debug *)data;
	int ret;
	unsigned long flags, sig = 0;
	unsigned long timeout = AVMDEBUGTHREAD_WAKE_UP;
	unsigned long pushmail_lastjiffies = jiffies - PUSHMAIL_RETRIGGER;
	unsigned long timeoutsignal = 0;

	set_user_nice(current, 19);

	while (!kthread_should_stop()) {
		ret = wait_event_interruptible_timeout(pdbg->wait_queue, pdbg->signal, timeout);
		if (ret == -ERESTARTSYS) {
			/* interrupted by signal -> exit */
			return ret;
		}
        spin_lock_irqsave(&avm_debug.signallock, flags);
		sig = pdbg->signal | timeoutsignal;
		pdbg->signal = 0;
        spin_unlock_irqrestore(&avm_debug.signallock, flags);

		/* avm_DebugPrintf("[avmdebug]sig %lx tsig %lx timeout %ld\n", sig,
				timeoutsignal, timeout); */
		while (sig) {
			switch (sig) {
				case 0x1 << 0: {
					unsigned long diff_last_pushmail_jiffies =
						TIME_DIFF(jiffies, pushmail_lastjiffies);

					if (diff_last_pushmail_jiffies > PUSHMAIL_RETRIGGER) {
						push_mail(pdbg, 0);
						timeout = AVMDEBUGTHREAD_WAKE_UP;
						timeoutsignal &= ~0x1 << 0;
						pushmail_lastjiffies = jiffies;
					} else {
						timeoutsignal |= 0x1 << 0;
						timeout = min(timeout, PUSHMAIL_RETRIGGER - diff_last_pushmail_jiffies);
						/* avm_DebugPrintf("[avmdebug] trigger too "
								"early: wait %d sec",
								timeout / HZ); */
					}
					sig &= ~(0x1 << 0);
					break;
				}
				case 0x1 << 1:
					push_mail(pdbg, 1); /*--- Crashreport ---*/
					sig &= ~(0x1 << 1);
					break;
				default:
					sig = 0;
					break;
				}
			}
    }
	push_mailexit(pdbg);
	pdbg->kthread = NULL;
	return 0;
}
