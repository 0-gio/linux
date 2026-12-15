#include <linux/init.h>
#include <linux/proc_fs.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/errno.h>
#include <linux/types.h>
#include <linux/slab.h>
#include <linux/seq_file.h>
#include <linux/fs.h>
#include <linux/time.h>
#include <linux/wait.h>
#include <linux/sched.h>
#include <linux/kthread.h>
#include <linux/mutex.h>

struct log_buffer_t
{
    struct task_struct *thread;
	
	unsigned char *log;
	
	unsigned char buffer[8192];
	unsigned int pw;
	unsigned int pr;

	struct timer_list logsave_timer;
	
	char enabled;	//log_save is startup
	char kicked;	//should log be written to flash

	spinlock_t lock;
};

#define LOG_MAX_BUFSIZE      (200*1024)
#define LOG_FORCE_SAVE_THRESHOLD   (LOG_MAX_BUFSIZE / 2) /* Threshold to force write log to flash */

#define LOG_AVAIL_BUF(n)	(((n)->pr + LOG_MAX_BUFSIZE - 1 - (n)->pw) % LOG_MAX_BUFSIZE)
#define LOG_DATA_SIZE(n)	(((n)->pw - (n)->pr + LOG_MAX_BUFSIZE) % LOG_MAX_BUFSIZE)
#define NEXT_IDX(k)			((k+1)%LOG_MAX_BUFSIZE)

#define LOG_SAVE_TIMER_INTERVAL	1000	//unit:tick=10ms ... 10s
#define LOG_SAVE_WRITE_DELAY_TIME	(1*60*60*100)	//unit:tick 1hour

//spinlock_t log_save_lock;

static struct log_buffer_t *logBuff;
struct proc_dir_entry *log_save_proc = NULL;

static struct file *logfile = NULL;

static char *filePath[2]={"/var/config/trace.log1", "/var/config/trace.log2"};
static int currFileIdx = 0;

static unsigned int file_size=512*1024;	//512KB

static DECLARE_WAIT_QUEUE_HEAD(logsave_wait);

static int is_savelog_enable(void)
{
	if (logBuff && logBuff->enabled)
		return 1;

	return 0;
}

void log_save_event(void)
{
	//unsigned long flags;
	
	//spin_lock_irqsave(&log_save_lock, flags);
	logBuff->kicked = 1;
	//spin_unlock_irqrestore(&log_save_lock, flags);
	wake_up(&logsave_wait);
}

void log_save_inject_char(char c)
{
	unsigned long flags;
	
	if (!is_savelog_enable())
		return;

	if ((!logBuff->kicked) && (LOG_FORCE_SAVE_THRESHOLD < LOG_DATA_SIZE(logBuff))) {
		mod_timer(&logBuff->logsave_timer, jiffies + LOG_SAVE_TIMER_INTERVAL);
		log_save_event();
	}
	
	spin_lock_irqsave(&logBuff->lock, flags);
	logBuff->log[logBuff->pw] = c;
	if (NEXT_IDX(logBuff->pw) == logBuff->pr)
		logBuff->pr = NEXT_IDX(logBuff->pr);
	logBuff->pw = NEXT_IDX(logBuff->pw);
	spin_unlock_irqrestore(&logBuff->lock, flags);
}

static inline int log_save_peek_buf(char *buf, unsigned buflen)
{
	unsigned int bytes_to_read, i;
	unsigned long flags;

	spin_lock_irqsave(&logBuff->lock, flags);
	bytes_to_read = (buflen > LOG_DATA_SIZE(logBuff)) ? LOG_DATA_SIZE(logBuff) : buflen;

	for (i=0; i<bytes_to_read; i++)
	{
		buf[i] = logBuff->log[ (logBuff->pr + i) % LOG_MAX_BUFSIZE ];		
	}
	spin_unlock_irqrestore(&logBuff->lock, flags);

	return bytes_to_read;
}

static void save_console_output_to_flash_thread(void)
{
	unsigned int size;
	mm_segment_t old_fs;
	
    current->flags |= PF_NOFREEZE;
	
    /* main loop */
    do
    {
        wait_event_interruptible(logsave_wait, (logBuff->kicked != 0) || kthread_should_stop());

		if (logBuff->kicked)
		{
			if (logfile == NULL)
				logfile = filp_open(filePath[currFileIdx], O_RDWR|O_CREAT|O_APPEND ,0644);
			if(IS_ERR(logfile))
			{
				/* do nothing */
				printk("%s can not open %s\n", __func__, filePath[currFileIdx]);
				break;
			}
			
			while (1)
			{
				size = log_save_peek_buf(logBuff->buffer, sizeof(logBuff->buffer));
				if (size <= 0)
					break;

				if(logfile->f_dentry->d_inode->i_size > file_size)
				{
					filp_close(logfile, NULL);

					currFileIdx++;
					currFileIdx %= 2;
					
					logfile = filp_open(filePath[currFileIdx], O_RDWR|O_CREAT|O_TRUNC|O_APPEND ,0644);
					if (IS_ERR(logfile))
						break;
				}
				
				old_fs = get_fs();//Save the current FS segment
				set_fs(get_ds());
				vfs_write(logfile, (char *)logBuff->buffer, size, &logfile->f_pos);
				set_fs(old_fs); //Reset to save fs
			}

			logBuff->kicked = 0;
		}
    } while (!kthread_should_stop());

	if (timer_pending(&logBuff->logsave_timer))
		del_timer_sync(&logBuff->logsave_timer);

	printk("LOGSAVE exit!\n");
}

static void log_save_timeout(unsigned long data)
{
	static unsigned int logSaveTime = 0;

	if (0 == logSaveTime)
		logSaveTime = jiffies;
	
	if ((LOG_DATA_SIZE(logBuff) >= LOG_FORCE_SAVE_THRESHOLD) || ((jiffies - logSaveTime) >= LOG_SAVE_WRITE_DELAY_TIME))
	{
		logSaveTime = jiffies;
		
		log_save_event();
	}
	
	mod_timer(&logBuff->logsave_timer, jiffies + LOG_SAVE_TIMER_INTERVAL);
}

int log_save_read_proc(struct seq_file *seq, void *v)
{
	if (NULL == logBuff)
		seq_printf(seq, "log_save = disabled\n");
	else
	{
		seq_printf(seq, "log_save = %s\n", logBuff->enabled?"enabled":"disabled");
		seq_printf(seq, "kicked = %d\n", logBuff->kicked);
		seq_printf(seq, "pw=%d pr=%d\n", logBuff->pw, logBuff->pr);
		seq_printf(seq, "thread=%p\n", logBuff->thread);
		seq_printf(seq, "logfile=%p\n", logfile);
		seq_printf(seq, "currFileIdx=%d\n", currFileIdx);
	}
	return 0;
}

static int proc_log_save_open(struct inode *inode, struct file *file)
{
	return single_open(file, log_save_read_proc, inode->i_private);
}

int log_save_write_proc(struct file *file, const char __user *buffer, size_t len, loff_t *ppos)
{	
	unsigned char tmpBuf[16] = {0};
	unsigned int enable;
	int count = (len > 15) ? 15 : len;

	if (buffer && !copy_from_user(tmpBuf, buffer, count))
	{
		enable = simple_strtoul(tmpBuf, NULL, 10);
		printk("%s enable=%d\n", __func__, enable);

		if (enable != logBuff->enabled)
		{
			logBuff->enabled = enable;
			if (logBuff->enabled)
			{
				logBuff->log = kmalloc(LOG_MAX_BUFSIZE, GFP_KERNEL);
				if (!logBuff->log) {
					printk("log_save: cannot alloc memory\n");
					logBuff->enabled = 0;
					return -ENOMEM;
				}

				if (NULL == logBuff->thread)
				{
					logBuff->thread = kthread_run((void *)save_console_output_to_flash_thread, NULL, "KLOG");
					if (IS_ERR(logBuff->thread)) 
					{
						printk(KERN_INFO "LOGSAVE: unable to start kernel thread\n");
						return -ENOMEM;
					}
				}
				
				mod_timer(&logBuff->logsave_timer, jiffies + LOG_SAVE_TIMER_INTERVAL);
			}
			else
			{
				if (logBuff->thread==NULL)
					printk(KERN_INFO "LOGSAVE: no kernel thread to kill\n");
				else 
				{
					kthread_stop(logBuff->thread);
					logBuff->thread = NULL;
				}
				
				kfree(logBuff->log);
			}
			logBuff->pw = logBuff->pr = 0;
			logBuff->kicked = 0;
		}
		else
			log_save_event();
		
		return count;
	}	
	return -EFAULT;
}

static const struct file_operations log_save_fops = {
    .owner          = THIS_MODULE,
    .open           = proc_log_save_open,
    .read           = seq_read,
    .write          = log_save_write_proc,
    .llseek         = seq_lseek,
    .release        = single_release,
};

static int __init log_save_init(void)
{
	int ret = 0;

	log_save_proc = proc_create_data("log_save", 0644, NULL, &log_save_fops,NULL);
	if (log_save_proc == NULL)
	{
		printk("%s-%d create proc log_save fail!\n", __func__, __LINE__);	
		remove_proc_entry("log_save", NULL);
		return -ENOMEM;
	}
	
	logBuff = kmalloc(sizeof(struct log_buffer_t), GFP_KERNEL);
	if (NULL == logBuff)
		return -1;
	memset(logBuff, 0, sizeof(struct log_buffer_t));

	currFileIdx = 0;
	//logfile = filp_open(filePath[currFileIdx], O_RDWR|O_CREAT|O_APPEND ,0644);
	//if (IS_ERR(logfile)) {
	//	printk("error occured while opening file %s, exiting...\n", filePath[currFileIdx]);
	//	return -1;
    //}
	
	init_timer(&logBuff->logsave_timer);
	logBuff->logsave_timer.data = (unsigned long)0;
	logBuff->logsave_timer.function = log_save_timeout;

	spin_lock_init(&logBuff->lock);
	//spin_lock_init(&log_save_lock);
	
	return ret;
}

static void __exit log_save_exit(void)
{
	if (log_save_proc)
		remove_proc_entry("log_save", NULL);
	
	if (logBuff)
	{
		if (logBuff->thread==NULL)
			printk(KERN_INFO "LOGSAVE: no kernel thread to kill\n");
		else 
		{
			kthread_stop(logBuff->thread);
		}
		
		if (timer_pending(&logBuff->logsave_timer))
			del_timer_sync(&logBuff->logsave_timer);

		filp_close(logfile, NULL);
		
		kfree(logBuff);
	}
}

module_init(log_save_init);
module_exit(log_save_exit);

