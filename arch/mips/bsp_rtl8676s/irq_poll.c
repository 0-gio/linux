/*
 * Realtek Semiconductor Corp.
 *
 * arch/rlx/bsp/irq_poll.c
 *
 * IRQ Polling Module
 * 
 * IRQ polling adds a timer to poll devices whichs interrupts are masked during xDSL handshaking. It keeps a list of IRQs 
 * that it is interested in. Only those devices with the IRQs will be polled when SuspendDevices() is called. 
 * (i.e. xDSL is performing handshaking). These IRQs can be checked by executing command, "cat /proc/irq_poll/list".
 *
 * IRQ polling is built when CONFIG_IRQ_POLL is defined, whcih depends on CONFIG_DEV_xDSL. Once IRQ polling is built, 
 * it embeds functions in request_irq() and free_irq(). The embedded irq_poll_request() adds the IRQ infomation 
 * (e.g. IRQ number, interrupt handler, device) into IRQ polling list when request_irq() is called. When we call free_irq(), 
 * the embedded irq_poll_free() removes the entry with the designated IRQ number in IRQ polling list.
 *
 * Tsung Chan Tsai (tctsai@realtek.com.tw)
 * Sep. 30, 2014
 */

#include <linux/list.h>
#include <linux/proc_fs.h>
#include <linux/interrupt.h>
#include <linux/timer.h>

#include "bspchip.h"

/*define IRQ_POLL_DEBUG to enable the irq poll debug functions*/
//#define IRQ_POLL_DEBUG

#ifdef IRQ_POLL_DEBUG
#include <linux/netdevice.h>

#define BSP_DEBUG_IRQ 99

void SuspendDevices(void);
void ResumeDevices(void);

#endif //IRQ_POLL_DEBUG


/*The IRQs that we are interested. Only those IRQs in this arry will be added to the irq poll list*/
static const unsigned int irq_poll_interested_irq[] = {
	BSP_SW_IRQ,	// 15
#ifdef IRQ_POLL_DEBUG
	BSP_DEBUG_IRQ, // 99, this IRQ is used for irq_poll debug device 
#endif
};

#define IRQ_POLL_INTERESTED_CNT (sizeof(irq_poll_interested_irq)/sizeof(irq_poll_interested_irq[0]))

/*irq poll descriptor struct*/
struct irq_poll_desc
{
	unsigned int 		irq;			//irq number passed from request irq
	irq_handler_t 		callback;		//irq isr passed from request irq
	const char			*irq_name;		//irq name passed from request irq
	void				*dev;			//device passed from request irq
	struct list_head	list;			//list entry for linked list manipulation
};

static struct list_head 	irq_poll_list;		//linked list for storing irq poll descriptors
static struct timer_list	irq_poll_timer;		//timer for device polling

#define IRQ_POLL_INTERVAL 1		//time interval for device polling

/*Debug and test for IRQ_POLL*/
static struct proc_dir_entry *procIrqPollDir = NULL;			//proc directory for irq poll
static struct proc_dir_entry *procIrqPollList = NULL;			//proc entry that dumps irq poll list
#ifdef IRQ_POLL_DEBUG
static struct proc_dir_entry *procIrqPollRequestFree = NULL;	//proc entry for request/free a debug irq for irq poll
static struct proc_dir_entry *procSuspendResumeDev = NULL;		//proc entry for suspend/resume device for debug

static int isIRQPollRequested = 0;				//flag for checking have we requested the debug irq or not 
static int isDevSuspended = 0;					//flag for checking have we suspended devices or not
static struct net_device *irq_poll_debug_dev;	//dummy device for irq poll debug

/*debug interrupt service routine for irq poll debug device*/
static irqreturn_t irq_poll_debug_isr(int irq, void *dev_instance)
{
	printk("%s is called\n", __func__);
	return IRQ_HANDLED;
}

static int irq_poll_request_free_read_proc(char *page, char **start, off_t off, 
		int count, int *eof, void *data)
{
	int len;

	len = sprintf(page, "Is IRQ poll requested? %s\n", isIRQPollRequested?"Y":"N");

	if (len <= off+count) *eof = 1;
	*start = page + off;
	len -= off;
	if (len>count) len = count;
	if (len<0) len = 0;
	return len;

}
static int irq_poll_request_free_write_proc(struct file *file, const char *buffer,
		unsigned long count, void *data)
{
	unsigned char chartmp;
	struct net_device *debug_dev;
	int request;

	if (count > 1)
	{
		if (buffer && !copy_from_user(&chartmp, buffer, 1))
		{
			request = chartmp - '0';
			if(request)
			{
				debug_dev = kzalloc(sizeof(struct net_device), GFP_KERNEL);
				irq_poll_debug_dev = debug_dev;
				irq_poll_debug_dev->irq = BSP_DEBUG_IRQ;
				strcpy(irq_poll_debug_dev->name, "irq_poll_debug_dev");
				request_irq(irq_poll_debug_dev->irq, irq_poll_debug_isr, IRQF_DISABLED, "irq_poll_debug", irq_poll_debug_dev);
				isIRQPollRequested = 1;
			}
			else
			{
				if(!isIRQPollRequested)
				{
					printk("Please request irq_poll first\n");
					return count;
				}

				free_irq(irq_poll_debug_dev->irq, irq_poll_debug_dev);
				isIRQPollRequested = 0;
			}
		}
	}
	else
	{
		printk("%s fail, invalid input count\n", __func__);
		return -EFAULT;
	}

	return count;
}

static int irq_poll_suspend_resume_dev_read_proc(char *page, char **start, off_t off, 
		int count, int *eof, void *data)
{
	int len;
	len = sprintf(page, "Is device(s) suspended? %s\n", isDevSuspended?"Y":"N");

	if (len <= off+count) *eof = 1;
	*start = page + off;
	len -= off;
	if (len>count) len = count;
	if (len<0) len = 0;
	return len;

}
static int irq_poll_suspend_resume_dev_write_proc(struct file *file, const char *buffer,
		unsigned long count, void *data)
{
	unsigned char chartmp;
	int suspend;

	if (count > 1)
	{
		if (buffer && !copy_from_user(&chartmp, buffer, 1))
		{
			suspend = chartmp - '0';
			if(suspend)
			{
				SuspendDevices();
				isDevSuspended = 1;
			}
			else
			{
				if(!isDevSuspended)
				{
					printk("Devices is not supsended\n");
					return count;
				}

				ResumeDevices();
				isDevSuspended = 0;
			}
		}
	}
	else
	{
		printk("%s fail, invalid input count\n", __func__);
		return -EFAULT;
	}
	return count;
}
#endif //IRQ_POLL_DEBUG

static int irq_poll_list_read_proc(char *page, char **start, off_t off, 
		int count, int *eof, void *data)
{
	int len;
	struct irq_poll_desc *desc;

	len = sprintf(page, "\nirq poll list:\n");
	len += sprintf(page+len, "IRQ\tIRQ Name\n");
	len += sprintf(page+len, "--------------------------------------\n");
	list_for_each_entry(desc, &irq_poll_list, list){
		len += sprintf(page+len, "%d\t%s\n", desc->irq, desc->irq_name);
	}
	len += sprintf(page+len, "\n\n");

	if (len <= off+count) *eof = 1;
	*start = page + off;
	len -= off;
	if (len>count) len = count;
	if (len<0) len = 0;
	return len;

}
static int irq_poll_list_write_proc(struct file *file, const char *buffer,
		unsigned long count, void *data)
{
	
	return count;
}

static int irq_poll_debug_proc_init(void)
{
	int retval;

	if(procIrqPollDir == NULL)
	{
		procIrqPollDir = proc_mkdir("irq_poll", NULL);
	}

	if(procIrqPollDir)
	{	
		procIrqPollList = create_proc_entry("list", 0, procIrqPollDir);
		if(procIrqPollList != NULL)
		{
			procIrqPollList->read_proc = irq_poll_list_read_proc;
			procIrqPollList->write_proc = irq_poll_list_write_proc;

			retval = 0;	
		}
		else
		{
			printk("%s creates proc entry for irq list failed\n", __func__);
			retval = -1;
		}

#ifdef IRQ_POLL_DEBUG
		procIrqPollRequestFree = create_proc_entry("request_free_irq", 0, procIrqPollDir);
		if(procIrqPollRequestFree != NULL)
		{
			procIrqPollRequestFree->read_proc = irq_poll_request_free_read_proc;
			procIrqPollRequestFree->write_proc = irq_poll_request_free_write_proc;

			retval = 0;	
		}
		else
		{
			printk("%s creates proc entry for request_free_irq failedi\n", __func__);
			retval = -1;
		}

		procSuspendResumeDev = create_proc_entry("suspend_resume_dev", 0, procIrqPollDir);
		if(procSuspendResumeDev!= NULL)
		{
			procSuspendResumeDev->read_proc = irq_poll_suspend_resume_dev_read_proc;
			procSuspendResumeDev->write_proc = irq_poll_suspend_resume_dev_write_proc;

			retval = 0;	
		}
		else
		{
			printk("%s creates proc entry for suspend_resume_dev failed\n", __func__);
			retval = -1;
		}
#endif //IRQ_POLL_DEBUG
	}
	else
	{
		printk("%s creates proc dir failed\n", __func__);
		retval = -1;
	}

	return retval;
}

/*End of Debug and Test*/

static void irq_poll_timer_expired(void)
{
	struct irq_poll_desc *desc;
	mod_timer(&irq_poll_timer, jiffies + IRQ_POLL_INTERVAL*HZ);

	list_for_each_entry(desc, &irq_poll_list, list)
	{
		desc->callback(desc->irq, desc->dev);
#ifdef IRQ_POLL_DEBUG
		printk("%s's isr has been handled\n",desc->irq_name);
#endif
	}	

	return;
}

void irq_poll_request(unsigned int irq, irq_handler_t callback, const char *irq_name, void *dev)
{
	struct irq_poll_desc *desc;
	int i;
	
	for(i = 0; i < IRQ_POLL_INTERESTED_CNT; i++)
	{
		if(irq == irq_poll_interested_irq[i])
			break;
	}	

	if(i == IRQ_POLL_INTERESTED_CNT)
	{
#ifdef IRQ_POLL_DEBUG
		printk("%s(%d) the irq %d is not interesting\n", __func__, __LINE__, irq);
#endif
		return;
	}

	desc = kzalloc(sizeof(struct irq_poll_desc), GFP_KERNEL);
	
	desc->irq = irq;
	desc->callback = callback;
	desc->irq_name = irq_name;
	desc->dev = dev;
	INIT_LIST_HEAD(&desc->list);

	list_add_tail(&desc->list, &irq_poll_list);
}

void irq_poll_free(unsigned int irq)
{
	struct irq_poll_desc *desc;
	struct irq_poll_desc *next;
	
	list_for_each_entry_safe(desc, next, &irq_poll_list, list)
	{
		if(desc->irq == irq)
		{
			list_del(&desc->list);
			kfree(desc);
			break;
		}
	}
}

static void irq_poll_start(void)
{
	add_timer(&irq_poll_timer);	
}

static void irq_poll_stop(void)
{
	del_timer(&irq_poll_timer);
}

static void __init irq_poll_init(void)
{
	/*init irq poll list*/
	INIT_LIST_HEAD(&irq_poll_list);

	/*init irq poll timer*/
	init_timer(&irq_poll_timer);
	irq_poll_timer.data = (unsigned long)NULL;
	irq_poll_timer.expires = jiffies + IRQ_POLL_INTERVAL*HZ;
	irq_poll_timer.function = (void *)irq_poll_timer_expired;
	
	/*init proc files*/
	irq_poll_debug_proc_init();
}

static void __exit irq_poll_exit(void)
{
	struct irq_poll_desc *desc;
	struct irq_poll_desc *next;
	
	list_for_each_entry_safe(desc, next, &irq_poll_list, list)
	{
		list_del(&desc->list);
		kfree(desc);
	}
}

module_init(irq_poll_init);
module_exit(irq_poll_exit);


/*For xDSL driver refered, moved from irq.c*/
extern void bsp_ictl_irq_mask(unsigned int irq);
extern void bsp_ictl_irq_unmask(unsigned int irq);
#define rtl8672_disable_irq bsp_ictl_irq_mask
#define rtl8672_enable_irq bsp_ictl_irq_unmask

#ifdef CONFIG_RTL8672NIC
// Kaohj -- for Ethernet poll mode
extern int eth_poll;
#endif
static int orig_rxmode;
#define ETHBASE 0xb8018000
#define RTL_W32(reg, value)			(*(volatile u32*)(ETHBASE+reg)) = (u32)value
#define RTL_R32(reg)				(*(volatile u32*)(ETHBASE+reg))
#define RCR		0x44
#define ACCEPT_BROADCAST	0x08
#define ACCEPT_MYPHYS		0x02

atomic_t activeFlag=ATOMIC_INIT(1);
#if defined (CONFIG_USB_RTL8187SU_SOFTAP) || defined (CONFIG_USB_RTL8192SU_SOFTAP)
	extern int wifi_poll;
	extern void kick_usb_poll_timer(void);
#endif
void SuspendDevices(void)
{
	//int rx_mode;

	if (!test_and_clear_bit(0, &activeFlag))
	    return;

	#ifdef CONFIG_RTL867X_PACKET_PROCESSOR	
	rtl8672_disable_irq(BSP_PKT_NIC100_IRQ);
	rtl8672_disable_irq(BSP_PKT_NIC100MII_IRQ);
	rtl8672_disable_irq(BSP_PKT_SAR_IRQ);
	#else
	rtl8672_disable_irq(BSP_SW_IRQ);
	rtl8672_disable_irq(BSP_SAR_IRQ);
	#endif

	// save RCR
	orig_rxmode = RTL_R32(RCR);
	// Kaohj -- accept broadcast and myphy only
	//rx_mode = (ACCEPT_BROADCAST | ACCEPT_MYPHYS);
	//RTL_W32(RCR, rx_mode);
	// transfer to poll mode for rate control
	#ifdef CONFIG_RTL8672NIC
	eth_poll = 1;
	#endif
	
	#if defined (CONFIG_USB_RTL8187SU_SOFTAP) || defined (CONFIG_USB_RTL8192SU_SOFTAP)
		wifi_poll = 1;
		kick_usb_poll_timer();
		#ifdef CONFIG_USB_OTG_HOST_RTL8672
		rtl8672_disable_irq(BSP_USB_D_IRQ);	//otg host
		#else
		rtl8672_disable_irq(BSP_USB_H_IRQ);	//usb host
		#endif
	#endif

	#ifdef CONFIG_USB_ETH
	rtl8672_disable_irq(BSP_USB_D_IRQ);
	#endif

	#ifdef CONFIG_PCI//for RTL8190
	rtl8672_disable_irq(PCI_IRQ);
	#endif
	
	irq_poll_start();
}

//enable devices IRQ and their tasklet, called by mm_task()
void ResumeDevices(void)
{
	if (test_and_set_bit(0, &activeFlag))
	    return;

	#ifdef CONFIG_RTL8672NIC
	// Kaohj -- return to interrupt mode
	eth_poll = 0;
	#endif
		
	#ifdef CONFIG_RTL867X_PACKET_PROCESSOR
	rtl8672_enable_irq(BSP_PKT_NIC100_IRQ);
	rtl8672_enable_irq(BSP_PKT_NIC100MII_IRQ);
	rtl8672_enable_irq(BSP_PKT_SAR_IRQ);	
	#else
	rtl8672_enable_irq(BSP_SW_IRQ);
	rtl8672_enable_irq(BSP_SAR_IRQ);
	#endif
	// restore RCR
	//RTL_W32(RCR, orig_rxmode);
	

	#if defined (CONFIG_USB_RTL8187SU_SOFTAP) || defined (CONFIG_USB_RTL8192SU_SOFTAP)
		wifi_poll = 0;
		#ifdef CONFIG_USB_OTG_HOST_RTL8672
		rtl8672_enable_irq(BSP_USB_D_IRQ);	//otg host
		#else
		rtl8672_enable_irq(BSP_USB_H_IRQ);	//usb host
		#endif
	#endif

	#ifdef CONFIG_USB_ETH
	rtl8672_enable_irq(BSP_USB_D_IRQ);
	#endif
	#ifdef CONFIG_PCI	//for RTL8190
	rtl8672_enable_irq(PCI_IRQ);
	#endif
	
	irq_poll_stop();
}
