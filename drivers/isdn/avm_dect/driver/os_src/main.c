/*-----------------------------------------------------------------------------------------------*\
\*-----------------------------------------------------------------------------------------------*/
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/proc_fs.h>
#include <linux/sched.h>
#include <linux/autoconf.h>
#include <asm/uaccess.h>
#include <linux/autoconf.h>
#include <linux/slab.h>
#include <asm/fcntl.h>
#include <asm/ioctl.h>
#include <linux/semaphore.h>
#include <asm/errno.h>
#include <linux/wait.h>
#include <linux/vmalloc.h>
#include <linux/poll.h>
#include <asm/atomic.h>
#include <linux/avm_debug.h>

#include <linux/version.h>

#include <linux/cdev.h>
#include <asm/mach_avm.h>

#if LINUX_VERSION_CODE >= KERNEL_VERSION(2,6,28)
#include <linux/env.h>
#include <asm/prom.h>
#else/*--- #if defined(CONFIG_ARCH_PUMA5) ---*/
#include <asm/mips-boards/prom.h>
#endif/*--- #else ---*//*--- #if defined(CONFIG_ARCH_PUMA5) ---*/

#include <linux/fs.h>
#include "driver/os_src/main.h"
#include "driver/os_src/linux_debug.h"
#include <linux/pcmlink_ul.h>

/* RTX includes */ 
#include "driver/os_src/rtxdef.h"
#include "driver/os_src/projcfg.h"
#include "driver/os_src/kernel.h"
#include "driver/os_src/ipcm.h"
#include "driver/dect_src/ipcmdrv.h"
#include "driver/dect_src/api_fp.h"
/*--- #include "driver/dect_src/protrace.h" ---*/
extern void PROTRACE_Deinit( void);
#include "driver/os_src/dect_debug.h"

#if defined(CONFIG_AVM_SIMPLE_PROFILING) 
#include <linux/avm_profile.h>
#endif/*--- #if defined(CONFIG_AVM_SIMPLE_PROFILING)  ---*/


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
MODULE_DESCRIPTION("AVM DECT Stack");
MODULE_LICENSE("\n(C) Copyright 2007 AVM\n");

static int avm_dect_thread( void *data );
static int avm_dect_open(struct inode *, struct file *);
static int avm_dect_close(struct inode *, struct file *);
static ssize_t avm_dect_write(struct file *, const char *, size_t , loff_t *);
static ssize_t avm_dect_read(struct file *, char *, size_t , loff_t *);


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
struct file_operations avm_dect_fops = {
    owner:   THIS_MODULE,
    open:    avm_dect_open,
    release: avm_dect_close,
    read:    avm_dect_read,
    write:   avm_dect_write,
};

struct _avm_dect_handler {
    unsigned init;
    spinlock_t lock;
    struct semaphore sema;
    dev_t        device;
    struct cdev *cdev;
    struct completion on_exit;
    wait_queue_head_t wait_queue;
    struct task_struct *thread_pid;
    unsigned int Changes;
    unsigned int FastUota;
	void *pcmlink_handle;
	unsigned int pcmlink_maxslotlen;
	unsigned int pcmlink_maxdectslots;
};


/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
/*--- unsigned int printonly; ---*/
/*--- MODULE_PARM(printonly, "i"); ---*/
/*--- MODULE_PARM_DESC(printonly, "no ubik2-ll-transfer (support only debugchan)"); ---*/
#define MAX_CHAN        32

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static struct _avm_dect_handler avm_dect;
static int init_done = 0;

/*--------------------------------------------------------------------------------*\
 * !!! if nothing to be sent: fill *p_tx initially with silent pattern 
\*--------------------------------------------------------------------------------*/
static void RxTxCallback(unsigned char **p_rx, unsigned char **p_tx) 
{
    static int first_call = 1;
    unsigned int i;

    if ( ! init_done ) 
        return ;

    pcm_rx_tx_handler( avm_dect.pcmlink_maxslotlen, p_rx[0], p_tx[0] );
    if ( first_call )
    {
        for ( i=0; i<avm_dect.pcmlink_maxdectslots; i++ )
        {
            if ( NULL != p_tx[i] )
                memset( &p_tx[i][0], 0xff, avm_dect.pcmlink_maxslotlen );
        }
        first_call = 0;
    }
}
/*-----------------------------------------------------------------------------------------------*\
\*-----------------------------------------------------------------------------------------------*/
int __init avm_dect_init(void) {
#if defined(USE_DEVICE)
    int reason;
#endif/*--- #if defined(USE_DEVICE) ---*/

    DEB_ERR("%s driver init\n", MODULE_NAME);

    avm_dect_debug_register( ); 
#if defined(USE_SUPPORT_DATA)
    avm_support_register( );
#endif

    memset((void *)&avm_dect, 0, sizeof(avm_dect));
    
    spin_lock_init(&avm_dect.lock);
    sema_init(&avm_dect.sema, 1);
	avm_dect.pcmlink_handle = pcmlink_ul_register_dectcontrol(&(avm_dect.pcmlink_maxslotlen), &(avm_dect.pcmlink_maxdectslots),
                              RxTxCallback);

	if (avm_dect.pcmlink_handle == NULL) {
		if (avm_dect.cdev) {
			cdev_del(avm_dect.cdev);
			unregister_chrdev_region(avm_dect.device, MAX_CHAN + 1);
		}
        avm_dect_debug_exit( );
        return -ERESTARTSYS;
	}

    /* pcmlink_ul_config_dectcontrol(avm_dect.pcmlink_handle,  */
                                  /* (enum  _logic_chan_ul)(1UL << logic_chan_DECT_Kanal_1)|  */
                                  /* (enum  _logic_chan_ul)(1UL << logic_chan_DECT_Kanal_2), */
                                  /* (enum _logic_chan_ul)(1UL << logic_chan_DECT_Kanal_1)| */
                                  /* (enum  _logic_chan_ul)(1UL << logic_chan_DECT_Kanal_3)); */

    pcmlink_ul_config_dectcontrol(avm_dect.pcmlink_handle, 
                                  (enum  _logic_chan_ul)(1UL << logic_chan_DECT_Kanal_1), 
                                  (enum _logic_chan_ul)(1UL << logic_chan_DECT_Kanal_1));

    /* crossloop 3 <-> 2 */ 
    /* pcmlink_ul_writeregister( 0x28, 0xecdb << 16, 0xffff << 16 ); */

    init_waitqueue_head(&avm_dect.wait_queue);
    init_completion(&avm_dect.on_exit );
    avm_dect.init = 1;
	kernel_thread(avm_dect_thread, (void *) &avm_dect, CLONE_SIGHAND);

    DEB_INFO("[%s]:(success)\n", MODULE_NAME);
    return 0;
}
module_init(avm_dect_init);

/*-----------------------------------------------------------------------------------------------*\
\*-----------------------------------------------------------------------------------------------*/
static void __exit avm_dect_cleanup(void) {
    DEB_INFO("[%s]: unregister_chrdev(%u)\n", MODULE_NAME, MAJOR(avm_dect.device));
    if(avm_dect.init == 0) {
        return;
    }
    avm_dect.init = 0;
    if(avm_dect.thread_pid) {
		send_sig(SIGTERM, avm_dect.thread_pid, 1);
        avm_dect.thread_pid = NULL;
        wait_for_completion( &avm_dect.on_exit );
    }
    if (avm_dect.cdev) {
    	cdev_del(avm_dect.cdev);
    	unregister_chrdev_region(avm_dect.device, MAX_CHAN + 1);
	}
	if (avm_dect.pcmlink_handle != NULL) {
		pcmlink_ul_release_dectcontrol(avm_dect.pcmlink_handle);
	}
    avm_dect_debug_exit( );
#if defined(USE_SUPPORT_DATA)
    avm_support_exit( );
#endif
    return;
}
module_exit(avm_dect_cleanup);
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void avm_dect_trigger_thread (avm_dect_signal_src_t signal_src) {
    if(avm_dect.init) {
        if (signal_src == AVM_DECT_SIGNAL_SRC_FAST_UOTA) {
          avm_dect.FastUota = 1;
        } else {
          avm_dect.Changes = 1;
        }
        wake_up_interruptible(&avm_dect.wait_queue);
    }
}
#define DECT_TIMEOUT        (HZ / 100) 
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static int avm_dect_thread( void *data ) 
{
    struct _avm_dect_handler *pavm_dect = (struct _avm_dect_handler *)data;
    /*--- long flags; ---*/
    /*--- unsigned long irq_flags; ---*/
    unsigned long timeout;

    DEB_ERR("[%s]avm_dect_thread: start\n", MODULE_NAME);
    pavm_dect->thread_pid = current;
    daemonize("avm_dect_thread");
    allow_signal(SIGTERM );
    set_user_nice(current, -20);
    dect_os_init();

    init_done = 1;
    timeout   = DECT_TIMEOUT;
    for(;;) {
        unsigned int i;
        /*--- DEB_ERR("[avm_dect]wait_event_interruptible_timeout: %d %d\n", timeout, pavm_dect->Changes); ---*/
        timeout = wait_event_interruptible_timeout( pavm_dect->wait_queue, 
            ((timeout == 0) || pavm_dect->Changes || pavm_dect->FastUota), timeout);
        if(timeout == (unsigned long)-ERESTARTSYS) {
            /* interrupted by signal -> exit */ 
            break;
        }

        if(pavm_dect->Changes) {
            /*--- DEB_ERR("[avm_dect]wake per change\n"); ---*/
            pavm_dect->Changes = 0;
        }
        if(pavm_dect->FastUota) {
            pavm_dect->FastUota = 0;
            ApiFpFastUotaHandleRxTrigger ();
        }
        /* rtx os loop */ 
        if(timeout == 0) {
            /*--- DEB_ERR("[avm_dect]wake per timer\n"); ---*/
            timeout= DECT_TIMEOUT;
            dect_os_main_handle_timer ();   /* nur einmal pro 10ms */
        }
        /* HACK, HACK, HACK: damit pro msg nicht 10ms sinnlos gewartet wird */
        for (i=0; i<10; i++) {
          dect_os_main_loop( );
        }
        /*--- local_irq_restore (irq_flags); ---*/
        /* spin_unlock_irqrestore(&pavm_dect->lock, flags); */
    }
    init_done = 0;

    DEB_ERR("[%s]avm_dect_thread: exit\n", MODULE_NAME);
    dect_os_deinit();
    PROTRACE_Deinit();
    pavm_dect->thread_pid = NULL;
    complete_and_exit(&pavm_dect->on_exit, 0 );
}
/*-----------------------------------------------------------------------------------------------*\
\*-----------------------------------------------------------------------------------------------*/
static int avm_dect_open(struct inode *inode, struct file *filp) {
    unsigned int minor = inode->i_rdev & 0xFF;

    /*-------------------------------------------------------------------------------------------*\
    \*-------------------------------------------------------------------------------------------*/
    if(filp->f_flags & O_APPEND) {
        DEB_ERR("[%s]: avm_dect_open: open O_APPEND not supported\n", MODULE_NAME);
        return -EFAULT;
    }
    if(filp->f_flags & O_RDWR) {
        DEB_ERR("[%s]: avm_dect_open: open O_RDWR not supported\n", MODULE_NAME);
        return -EFAULT;
    }
    if(minor > MAX_CHAN) {
        DEB_ERR("[%s]: avm_dect_open: invalid logical chan\n", MODULE_NAME);
        return -EFAULT;
    }
    if(filp->f_flags & O_WRONLY) {
        /*--- open_index = UBIK2_OPEN_WRITE; ---*/
    } else {
        /*--- open_index = UBIK2_OPEN_READ; ---*/
    }
    /*-------------------------------------------------------------------------------------------*\
    \*-------------------------------------------------------------------------------------------*/
    if(down_interruptible(&avm_dect.sema)) {
        DEB_ERR("[%s] down_interruptible() failed\n", MODULE_NAME);
        return -ERESTARTSYS;
    }
    /*--- open_data->stack = stack; ---*/
    /*--- open_data->pf_owner = &(filp->f_owner); ---*/
    filp->private_data = (void *)NULL;
    up(&avm_dect.sema);
    return 0;
}
/*-----------------------------------------------------------------------------------------------*\
\*-----------------------------------------------------------------------------------------------*/
static int avm_dect_close(struct inode *inode, struct file *filp) {

    DEB_INFO("[%s]: avm_dect_close:\n", MODULE_NAME);
    if(down_interruptible(&avm_dect.sema)) {
        DEB_ERR("%s down_interruptible() failed\n", MODULE_NAME);
        return -ERESTARTSYS;
    }
    if(filp->private_data) {
        Free(filp->private_data);
        filp->private_data = NULL;
    }
    up(&avm_dect.sema);
    UNUSED_PARAM(inode);
    return 0;
}
/*-----------------------------------------------------------------------------------------------*\
\*-----------------------------------------------------------------------------------------------*/
static ssize_t avm_dect_write(struct file *filp, const char *write_buffer, size_t write_length, loff_t *write_pos) {
    /*--- struct _avm_dect_open_data *open_data = (struct _avm_dect_open_data *)filp->private_data; ---*/

    DEB_INFO("[avm_dect_write]: filp = 0x%p, write_buffer = 0x%p, write_length = %u - %02x %02x %02x %02x\n", 
            filp, write_buffer, write_length, write_buffer[0] & 0xFF, write_buffer[1] & 0xFF, write_buffer[2] & 0xFF, write_buffer[3] & 0xFF );

    if(down_interruptible(&avm_dect.sema)) {
        DEB_ERR("%s down_interruptible() failed\n", "avm_dect_write");
        return -ERESTARTSYS;
    }
    up(&avm_dect.sema);
    UNUSED_PARAM(filp);
    UNUSED_PARAM(write_buffer);
    UNUSED_PARAM(write_pos);
    return write_length;
}
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static ssize_t avm_dect_read(struct file *filp, char *read_buffer, size_t max_read_length, loff_t *read_pos) {
    /*--- struct _avm_dect_open_data *open_data = (struct _avm_dect_open_data *)filp->private_data; ---*/

    DEB_INFO("[%s]: entry\n", "avm_dect.read");
    if(down_interruptible(&avm_dect.sema)) {
        DEB_ERR("[avm_dect_read]down_interruptible() failed\n");
        return -ERESTARTSYS;
    }
    up(&avm_dect.sema);
    UNUSED_PARAM(filp);
    UNUSED_PARAM(read_buffer);
    UNUSED_PARAM(max_read_length);
    UNUSED_PARAM(read_pos);
    return 0;
}

