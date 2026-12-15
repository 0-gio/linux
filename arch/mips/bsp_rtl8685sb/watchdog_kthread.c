/*
 * Copyright (C) 2011 Realtek Semiconductor Corp.
 * All Rights Reserved.
 *
 * This program is the proprietary software of Realtek Semiconductor
 * Corporation and/or its licensors, and only be used, duplicated,
 * modified or distributed under the authorized license from Realtek.
 *
 * ANY USE OF THE SOFTWARE OTHER THAN AS AUTHORIZED UNDER
 * THIS LICENSE OR COPYRIGHT LAW IS PROHIBITED.
 *
 *
 *
 * Purpose : watchdog timeout kernel thread
 *
 * Feature : Use kernel thread to perodically kick the watchdog
 *
 */


/*
 * Include Files
 */
#include <linux/module.h> 
#include <linux/kernel.h>
#include <linux/kthread.h>
#include <linux/sched.h>
#include <linux/init.h> 
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include <linux/time.h>
#include <linux/spinlock.h>
#include <bspchip.h>

/*
 * Data Declaration
 */
unsigned int watchdog_flag = 0;
unsigned int kick_wdg_time = 100;

unsigned int wdg_timeout = CONFIG_WDT_PH1_TO;
unsigned int wdg_timeout_ph2 = CONFIG_WDT_PH2_TO;
unsigned int wdg_clk_sc = CONFIG_WDT_CLK_SC;
unsigned int wdg_rest_mode = CONFIG_WDT_RESET_MODE;

struct proc_dir_entry *watchdog_proc_dir = NULL;
struct proc_dir_entry *watchdog_flag_entry = NULL;
struct proc_dir_entry *wdg_timeout_entry = NULL;
struct proc_dir_entry *kick_wdg_time_entry = NULL;
struct proc_dir_entry *wdt_register_entry = NULL;
//#define DEBUG_LOCK_TEST
#ifdef DEBUG_LOCK_TEST
struct proc_dir_entry *wdt_lock_entry = NULL;
DEFINE_SPINLOCK(wdt_lock);
#endif

struct task_struct *pWatchdogTask;

#define RTK_WDG_EN() (*((volatile unsigned int *)(BSP_WDTCTRLR)))|=WDT_E
#define RTK_WDG_DIS() (*((volatile unsigned int *)(BSP_WDTCTRLR)))&=(~WDT_E)
#define RTK_WDG_KICK() (*((volatile unsigned int *)(BSP_WDTCNTRR)))|= WDT_KICK

#define _DEBUG_RTK_WDT_ALWAYS_   0xffffffff

#define DEBUG_RTK_WDT
#ifdef DEBUG_RTK_WDT
static unsigned int _debug_rtk_wdt_ = (_DEBUG_RTK_WDT_ALWAYS_);//|DEBUG_READ|DEBUG_WRITE|DEBUG_ERASE);
static int debug_mask = 0;
#define DEBUG_RTK_WDT_PRINT(mask, string) \
	if ((_debug_rtk_wdt_ & mask) || (mask == _DEBUG_RTK_WDT_ALWAYS_)) \
printk string
#else
#define DEBUG_RTK_WDT_PRINT(mask, string)
#endif

struct timeval start;
struct timeval end;

static void show_usage(void)
{
	unsigned int reg_val = REG32(BSP_WDTCTRLR);	
	printk("************ Watchdog Setting ****************\n");
	printk("WDT_E=%d, (1-enable, 0-disable)\n", ( (reg_val >> 31) & 0x1));
	printk("LX(MHz)=%u\n", BSP_MHZ);
	printk("WDT_CLK_SC=%d\n", ( (reg_val >> 29) & 0x3));
	printk("PH1_TO=%d\n", ( (reg_val >> 22) & 0x1F));
	printk("PH2_TO=%d\n", ( (reg_val >> 15) & 0x1F));
	printk("WDT_RESET_MODE=%d\n", ( (reg_val ) & 0x3));
	printk("**********************************************\n");
}

//for LX 200M Hz
void set_rtk_wdt_ph1_threshold(int sec)
{
	unsigned int reg=0;

	reg = REG32(BSP_WDTCTRLR);
	reg &= ~(WDT_PH12_TO_MSK << WDT_PH1_TO_OFF);

	reg &= ~(WDT_PH12_TO_MSK << WDT_PH2_TO_OFF);
	reg |= (wdg_timeout_ph2 << WDT_PH2_TO_OFF);

	reg |= (wdg_clk_sc << WDT_CLK_SC_OFF);
	reg |= wdg_rest_mode;

	if(sec ==0){
		REG32(BSP_WDTCTRLR) = reg | (31 << WDT_PH1_TO_OFF);
	}else{
		REG32(BSP_WDTCTRLR) = reg | (sec << WDT_PH1_TO_OFF);
	}
	show_usage();
}



void kick_rtk_watchdog(void)
{
	if (_debug_rtk_wdt_ & debug_mask){
		do_gettimeofday(&end);
		printk("[%d]tv_sec:%u.%u\n",smp_processor_id(),(unsigned int)end.tv_sec, (unsigned int)end.tv_usec);		
	}
	RTK_WDG_KICK();
}

int watchdog_timeout_thread(void *data)
{


	while(!kthread_should_stop())
	{
		//gettimeofday(&start,NULL);
		/* No need to wake up earlier */
		set_current_state(TASK_UNINTERRUPTIBLE);
		schedule_timeout(msecs_to_jiffies(kick_wdg_time));    
		if(watchdog_flag){
			kick_rtk_watchdog();
		}
	}
	return 0;
}

static void wdt_thread_maintain(int flag){

	if(flag){
		if( pWatchdogTask == NULL){
			pWatchdogTask = kthread_create(watchdog_timeout_thread, NULL, "watchdog");
			if(IS_ERR(pWatchdogTask))
			{
				printk("[Kthread : watchdog] init failed %ld!\n", PTR_ERR(pWatchdogTask));
			}
			else
			{
				wake_up_process(pWatchdogTask);
				printk("[Kthread : watchdog ] init complete!\n");
			}
		}
	}else{
		if( pWatchdogTask != NULL){
			kthread_stop(pWatchdogTask);
			pWatchdogTask = NULL;
		}		
	}

}

/* Kthread watchdog */

static int kick_wdg_time_read(struct seq_file *seq, void *offset)
{
	seq_printf(seq,"[kick_wdg_time = %d ms]\n", kick_wdg_time);
	seq_printf(seq,"set watchdog kick time to 1~999 msec\n");

	return 0;
}

static int kick_wdg_time_write(struct file *file, const char *buffer, unsigned long count, void *data)
{
	unsigned char tmpBuf[16] = {0};
	int len = (count > 15) ? 15 : count;

	if (buffer && !copy_from_user(tmpBuf, buffer, len))
	{
		kick_wdg_time = simple_strtoul(tmpBuf, NULL, 10);
		printk("write kick_wdg_time to %d\n", kick_wdg_time);
		//set_wdt_ph1_threshold(wdg_timeout);
		return count;
	}
	return -EFAULT;
}

static int read_proc_open_kick_wdg_time(struct inode *inode, struct file *file) {
	return(single_open(file, kick_wdg_time_read, NULL));
}

static ssize_t write_proc_kick_wdg_time(struct file *file, const char __user * userbuf, size_t count, loff_t * off) { 
    return kick_wdg_time_write(file, userbuf, count, NULL);
}

static struct file_operations fops_proc_kick_wdg_time = {
	.open     = read_proc_open_kick_wdg_time,
	.read     = seq_read,
	.llseek   = seq_lseek,
	.release  = single_release,
	.write	  = write_proc_kick_wdg_time,
};

/* ƒÜ	Watch Dog Timer Control Register: PH1 */
static int wdg_timeout_read(struct seq_file *seq, void *offset)
{
	unsigned int reg_val;	

	reg_val = REG32(BSP_WDTCTRLR);
	seq_printf(seq, "WDT_E=%d, (1-enable, 0-disable)\n", ( (reg_val >> 31) & 0x1));
	seq_printf(seq, "LX(MHz)=%u\n", BSP_MHZ);
	seq_printf(seq, "WDT_CLK_SC=%d\n", ( (reg_val >> 29) & 0x3));
	seq_printf(seq, "PH1_TO=%d\n", ( (reg_val >> 22) & 0x1F));
	seq_printf(seq, "PH2_TO=%d\n", ( (reg_val >> 15) & 0x1F));
	seq_printf(seq, "WDT_RESET_MODE=%d\n", ( (reg_val ) & 0x3));
	
	return 0;
}

static int wdg_timeout_write(struct file *file, const char *buffer, unsigned long count, void *data)
{
	unsigned char tmpBuf[16] = {0};
	int len = (count > 15) ? 15 : count;

	if (buffer && !copy_from_user(tmpBuf, buffer, len))
	{
		wdg_timeout = simple_strtoul(tmpBuf, NULL, 10);
		printk("write wdg_timeout to value(%d)\n", wdg_timeout);
		set_rtk_wdt_ph1_threshold(wdg_timeout);
		return count;
	}
	return -EFAULT;
}

static int read_proc_open_wdg_timeout(struct inode *inode, struct file *file) {
	return(single_open(file, wdg_timeout_read, NULL));
}

static ssize_t write_proc_wdg_timeout(struct file *file, const char __user * userbuf, size_t count, loff_t * off) { 
    return wdg_timeout_write(file, userbuf, count, NULL);
}

static struct file_operations fops_proc_wdg_timeout = {
	.open     = read_proc_open_wdg_timeout,
	.read     = seq_read,
	.llseek   = seq_lseek,
	.release  = single_release,
	.write	  = write_proc_wdg_timeout,
};


static int watchdog_read(struct seq_file *seq, void *offset)
{
	seq_printf(seq,  "[watchdog_flag = 0x%08x]\n", watchdog_flag);
	seq_printf(seq,  "0x1: enable hw watchdog timeout\n");
	seq_printf(seq,  "0x3: enable hw watchdog timeout debug message\n");

	return 0;
}

static int watchdog_write(struct file *file, const char *buffer, unsigned long count, void *data)
{
	unsigned char tmpBuf[16] = {0};
	int len = (count > 15) ? 15 : count;

	if (buffer && !copy_from_user(tmpBuf, buffer, len))
	{
		watchdog_flag = simple_strtoul(tmpBuf, NULL, 10);
		printk("write watchdog_flag to 0x%08x\n", watchdog_flag);
		if(watchdog_flag){
			wdt_thread_maintain(1);
			RTK_WDG_EN();
			RTK_WDG_KICK();
		}else{
			RTK_WDG_DIS();
			wdt_thread_maintain(0); //stop thread
		}

		if(watchdog_flag & 0x02)
			debug_mask = 1;
		else 
			debug_mask = 0;

		return count;
	}
	return -EFAULT;
}

static int read_proc_open_watchdog(struct inode *inode, struct file *file) {
	return(single_open(file, watchdog_read, NULL));
}

static ssize_t write_proc_watchdog(struct file *file, const char __user * userbuf, size_t count, loff_t * off) { 
    return watchdog_write(file, userbuf, count, NULL);
}

static struct file_operations fops_proc_watchdog = {
	.open     = read_proc_open_watchdog,
	.read     = seq_read,
	.llseek   = seq_lseek,
	.release  = single_release,
	.write	  = write_proc_watchdog,
};

static int wdt_registers_read(struct seq_file *seq, void *offset)
{	
	int i;

	for(i=0; i<3; i++) {
		seq_printf(seq, "REG32(0x%08x)=0x%08x\n", (0xb8003260+(i*4)), REG32((0xb8003260+(i*4))));
	}

	return 0;
}

static int read_proc_open_wdt_registers(struct inode *inode, struct file *file) {
	return(single_open(file, wdt_registers_read, NULL));
}

static struct file_operations fops_proc_wdt_registers = {
	.open     = read_proc_open_wdt_registers,
	.read     = seq_read,
	.llseek   = seq_lseek,
	.release  = single_release,
};

#ifdef DEBUG_LOCK_TEST
static int wdt_lock_read(struct seq_file *seq, void *offset)
{
	seq_printf(seq, "[watchdog_flag = 0x%08x]\n", watchdog_flag);

	return 0;
}
static void wdt_lock_func(void){
	spin_lock(&wdt_lock);
	printk("[Watchdog Timeout Testing]Dead lock forever.");
	while(1);

}

static int wdt_lock_write(struct file *file, const char *buffer, unsigned long count, void *data)
{
	unsigned char tmpBuf[16] = {0};
	int len = (count > 15) ? 15 : count;
	int lock_flag = 0;
	if (buffer && !copy_from_user(tmpBuf, buffer, len))
	{
		lock_flag = simple_strtoul(tmpBuf, NULL, 10);
		printk("write lock_flag to 0x%08x\n", lock_flag);
		if(lock_flag){
			wdt_lock_func();
		}
		return count;
	}
	return -EFAULT;
}

static int read_proc_open_wdt_lock(struct inode *inode, struct file *file) {
	return(single_open(file, wdt_lock_read, NULL));
}

static ssize_t write_proc_wdt_lock(struct file *file, const char __user * userbuf, size_t count, loff_t * off) { 
    return wdt_lock_write(file, userbuf, count, NULL);
}

static struct file_operations fops_proc_wdt_lock = {
	.open     = read_proc_open_wdt_lock,
	.read     = seq_read,
	.llseek   = seq_lseek,
	.release  = single_release,
	.write	  = write_proc_wdt_lock,
};

#endif

static void watchdog_dbg_init(void)
{
	/* Create proc debug commands */
	if(NULL == watchdog_proc_dir)
	{
		watchdog_proc_dir = proc_mkdir("watchdog", NULL);
	}
	if(watchdog_proc_dir)
	{
		watchdog_flag_entry = proc_create_data("watchdog_flag", 0644, watchdog_proc_dir, &fops_proc_watchdog, NULL);
		if(watchdog_flag_entry == NULL) {
			printk("can't create proc entry for watchdog_flag\n");
		}
		
		wdg_timeout_entry = proc_create_data("wdg_timeout", 0644, watchdog_proc_dir, &fops_proc_wdg_timeout, NULL);
		if(wdg_timeout_entry == NULL) {
			printk("can't create proc entry for wdg_timeout\n");
		}
		
		kick_wdg_time_entry = proc_create_data("kick_wdg_time", 0644, watchdog_proc_dir, &fops_proc_kick_wdg_time, NULL);
		if(kick_wdg_time_entry == NULL){
			printk("can't create proc entry for kick_wdg_time\n");
		}

		wdt_register_entry = proc_create_data("registers", 0644, watchdog_proc_dir, &fops_proc_wdt_registers, NULL);
		if(wdt_register_entry == NULL){
			printk("can't create proc entry for registers\n");
		}


#ifdef DEBUG_LOCK_TEST
		wdt_lock_entry = proc_create_data("wdt_lock_test", 0644, watchdog_proc_dir, &fops_proc_wdt_lock, NULL);
		if(!wdt_lock_entry == NULL){
			printk("can't create proc entry for wdt_lock_test\n");
		}
#endif
	}
}

static void watchdog_dbg_exit(void)
{
	/* Remove proc debug commands */
	if(watchdog_flag_entry)
	{
		remove_proc_entry("watchdog_flag", watchdog_flag_entry);
		watchdog_flag_entry = NULL;
	}
	if(wdg_timeout_entry)
	{
		remove_proc_entry("wdg_timeout", wdg_timeout_entry);
		wdg_timeout_entry = NULL;
	}
	if(kick_wdg_time_entry)
	{
		remove_proc_entry("kick_wdg_time", kick_wdg_time_entry);
		kick_wdg_time_entry = NULL;
	}
	if(wdt_register_entry)
	{
		remove_proc_entry("registers", wdt_register_entry);
		wdt_register_entry = NULL;
	}
#ifdef DEBUG_LOCK_TEST
	if(wdt_lock_entry)
	{
		remove_proc_entry("wdt_lock_test", wdt_lock_entry);
		wdt_lock_entry = NULL;
	}
#endif
	if(watchdog_proc_dir)
	{
		remove_proc_entry("watchdog", NULL);
		watchdog_proc_dir = NULL;
	}
}



int __init watchdog_timeout_init(void)
{
	int i = 0;
	if(CONFIG_WDT_ENABLE){
		wdt_thread_maintain(1);
		set_rtk_wdt_ph1_threshold(wdg_timeout);
		RTK_WDG_EN();
		watchdog_flag = 1;
	}
	watchdog_dbg_init();
	//set_rtk_wdt_ph1_threshold(wdg_timeout);
	printk("=================================\n");
	printk("%s\n", __FUNCTION__);
	for(i=0; i<3; i++) {
		printk("REG32(0x%08x)=0x%08x\n", (0xb8003260+(i*4)), REG32((0xb8003260+(i*4))));
	}
	printk("=================================\n");
	return 0;
}

void __exit watchdog_timeout_exit(void)
{
	printk("[%s-%d] exit!\n", __FILE__, __LINE__);
	RTK_WDG_DIS();
	wdt_thread_maintain(0);
	watchdog_dbg_exit();
}


MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("RealTek watchdog timeout module");
MODULE_AUTHOR("David Chen <david_cw@realtek.com>");
module_init(watchdog_timeout_init);
module_exit(watchdog_timeout_exit);
