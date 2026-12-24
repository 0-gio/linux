/*
 *	LED test function for testing purpose.
 *	Create /proc/led_test for use application interface.
 */
#include <linux/module.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include <bspchip.h>
#include "led-generic.h"

#define LED_UNDEFINED	printk("LED undefined !\n")
unsigned char led_test_start=0;

// enable SWLED 0~4
static void enable_SWLED_0_4(void)
{
#if defined(CONFIG_RTL8685)
	if (IS_RTL8685_256Package())
		REG32(BSP_PINMUX1) |= ((1 << 1) | (1 << 2) | (1 << 3) | (1 << 4) | (1 << 5)) ; // Enable 292p SWLED0-4	
	else
#endif
		REG32(BSP_PINMUX1) |= ((1 << 26) | (1 << 27) | (1 << 28) | (1 << 29) | (1 << 5));
}

// disable SWLED 0~4
static void disable_SWLED_0_4(void)
{
#if defined(CONFIG_RTL8685)
	if (IS_RTL8685_256Package())
		REG32(BSP_PINMUX1) &= ~((1 << 1) | (1 << 2) | (1 << 3) | (1 << 4) | (1 << 5)) ; // Enable 292p SWLED0-4	
	else
#endif
		REG32(BSP_PINMUX1) &= ~((1 << 26) | (1 << 27) | (1 << 28) | (1 << 29) | (1 << 5));
}

static int rtk_proc_ledtest_read(struct seq_file *s, void *v)
{
	return 0;
}

int ledtest_single_open(struct inode *inode, struct file *file)
{
        return(single_open(file, rtk_proc_ledtest_read, NULL));
}

static int rtk_proc_ledtest_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
	char	tmpbuf[512];
	char	*strptr, *tokptr;
	
	if (copy_from_user(tmpbuf, buff, len))
		return -EFAULT;
	tmpbuf[len] = '\0';
	strptr=tmpbuf;
	tokptr = strsep(&strptr," ");
	if (tokptr == NULL)
		goto errout;
	
	/*parse command*/
	if(strncmp(tokptr, "start", 5) == 0)
	{
		// disable SWLED 0~4
		//REG32(BSP_PINMUX1) &= ~((1 << 26) | (1 << 27) | (1 << 28) | (1 << 29) | (1 << 5));
		disable_SWLED_0_4();
		led_test_start = 1;
	}
	else if(strncmp(tokptr, "stop", 4) == 0)
	{
		// enable SWLED 0~4
		//REG32(BSP_PINMUX1) |= ((1 << 26) | (1 << 27) | (1 << 28) | (1 << 29) | (1 << 5));
		enable_SWLED_0_4();
		led_test_start = 0;
	}
	else if (strncmp(tokptr, "on", 2) == 0)
	{
		if (0 == led_test_start)
		{
			printk("Error! Not in ledtest mode!\n");
			goto errout;
		}
		
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
			goto errout;
		else if ( !strncmp(tokptr, "internet", 8)) {
			led_on(LED_INTERNET_GREEN);
		}
		else if ( !strncmp(tokptr, "lan0", 4)) {
			led_on(LED_LAN0);
		}
		else if ( !strncmp(tokptr, "lan1", 4)) {
			led_on(LED_LAN1);
		}
		else if ( !strncmp(tokptr, "lan2", 4)) {
			led_on(LED_LAN2);
		}
		else if ( !strncmp(tokptr, "lan3", 4)) {
			led_on(LED_LAN3);
		}
		else if( !strncmp(tokptr, "wan", 3)) {
			led_on(LED_LAN4);
		}
		else if ( !strncmp(tokptr, "fxs1", 4)) {
		}
		else if ( !strncmp(tokptr, "fxs2", 4)) {
		}
		else if ( !strncmp(tokptr, "wifi0", 5)) {
		}
		else if ( !strncmp(tokptr, "wifi1", 5)) {
		}
#ifdef CONFIG_RTL8672_SW_USB_LED
		else if ( !strncmp(tokptr, "usb0", 4)) {
			led_on(LED_USB_0);
		}
		else if ( !strncmp(tokptr, "usb1", 4)) {
			led_on(LED_USB_1);
		}
#endif
		else if ( !strncmp(tokptr, "3g", 2)) {
			LED_UNDEFINED;
		}
#if defined (CONFIG_RTL8192CD) || defined (CONFIG_RTL8192CD_MODULE)
		else if ( !strncmp(tokptr, "wps", 3)) {
			led_on(LED_WPS_GREEN);
		}
#endif
		else if ( !strncmp(tokptr, "dsl", 3)) {
			led_on(LED_DSL);
		}
		else
		{
			goto errout;
		}
	}
	else if (strncmp(tokptr, "off", 3) == 0)
	{
		if (0 == led_test_start)
		{
			printk("Error! Not in ledtest mode!\n");
			goto errout;
		}
		
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
			goto errout;
		else if ( !strncmp(tokptr, "internet", 8)) {
			led_off(LED_INTERNET_GREEN);
		}
		else if ( !strncmp(tokptr, "lan0", 4)) {
			led_off(LED_LAN0);
		}
		else if ( !strncmp(tokptr, "lan1", 4)) {
			led_off(LED_LAN1);
		}
		else if ( !strncmp(tokptr, "lan2", 4)) {
			led_off(LED_LAN2);
		}
		else if ( !strncmp(tokptr, "lan3", 4)) {
			led_off(LED_LAN3);
		}
		else if( !strncmp(tokptr, "wan", 3)) {
			led_off(LED_LAN4);
		}
		else if ( !strncmp(tokptr, "fxs1", 4)) {
		}
		else if ( !strncmp(tokptr, "fxs2", 4)) {
		}
		else if ( !strncmp(tokptr, "wifi0", 5)) {
		}
		else if ( !strncmp(tokptr, "wifi1", 5)) {
		}
#ifdef CONFIG_RTL8672_SW_USB_LED
		else if ( !strncmp(tokptr, "usb0", 4)) {
			led_off(LED_USB_0);
		}
		else if ( !strncmp(tokptr, "usb1", 4)) {
			led_off(LED_USB_1);
		}
#endif
		else if ( !strncmp(tokptr, "3g", 2)) {
			LED_UNDEFINED;
		}
#if defined (CONFIG_RTL8192CD) || defined (CONFIG_RTL8192CD_MODULE)
		else if ( !strncmp(tokptr, "wps", 3)) {
			led_off(LED_WPS_GREEN);
		}
#endif
		else if ( !strncmp(tokptr, "dsl", 3)) {
			led_off(LED_DSL);
		}
		else
		{
			goto errout;
		}
	}
	else
		goto errout;
	
	return len;
errout:
	printk("Error command !\n");
	return len;
}

static ssize_t ledtest_single_write(struct file * file, const char __user * userbuf,
		     size_t count, loff_t * off)
{
	    return rtk_proc_ledtest_write(file, userbuf, count, off);
}

struct file_operations ledtest_proc_fops= {
        .open           = ledtest_single_open,
        .write		= ledtest_single_write,
        .read           = seq_read,
        .llseek         = seq_lseek,
        .release        = single_release,
};

static int __init led_test_init(void) {
	struct proc_dir_entry *entry;
	
	entry = proc_create_data("led_test", 0, NULL, &ledtest_proc_fops,NULL);
	if (!entry)
	{
		printk("can't create proc entry for ledtest\n");
		return -EFAULT;
	}
	
	return 0;
}

static void __exit led_test_exit(void) {
}


module_init(led_test_init);
module_exit(led_test_exit);


MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("RTK LED test");

