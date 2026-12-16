#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/timer.h>
#include <asm/processor.h>
#include <linux/proc_fs.h>
#include <bspchip.h>
#include <linux/seq_file.h>
#include "led-generic.h"
#include "pushbutton.h"

//WPS MODE
#define GENERIC_MODEL_WPS		0
#define BIG_MODEL_WPS 			1
#define ALPHA_MODEL_WPS		2
#define E8B_MODEL_WPS			3

#define WPS_MODE				E8B_MODEL_WPS

typedef enum WPS_LED_STATE
{
	WPS_LED_INPROG_BLINK=0,
	WPS_LED_ERROR_BLINK=1,
	WPS_LED_OVERLAP_BLINK=2,
	WPS_LED_STOP_BLINK=3
} WPS_LED_STATE_t;


static WPS_LED_STATE_t	AutoCfg_LED_Toggle_Mode; //blink state
static unsigned int			AutoCfg_LED_Toggle_Step; //current blink step
//cathy
static unsigned char wps_wlan_restart=0;

#if ( WPS_MODE == E8B_MODEL_WPS )
	/*every 0.1 second*/
	#define InprogBlinkTypeStep	3
	int InprogBlinkType[InprogBlinkTypeStep]={ 1,1,0 };
	#define ErrorBlinkTypeStep	2
	int ErrorBlinkType[ErrorBlinkTypeStep]={ 1,0 };
	#define OverlapBlinkTypeStep	15
	int OverlapBlinkType[OverlapBlinkTypeStep]={	1,0,1,0,1,
						 	0,1,0,1,0,
						 	0,0,0,0,0 };
#else //for default
	/*every 50 or 100 ticks*/
	#define InprogBlinkTypeStep	2
	int InprogBlinkType[InprogBlinkTypeStep]={ 1,0 };
	#define ErrorBlinkTypeStep	2
	int ErrorBlinkType[ErrorBlinkTypeStep]={ 1,0 };
	#define OverlapBlinkTypeStep	2
	int OverlapBlinkType[OverlapBlinkTypeStep]={ 1,0 };
#endif //( WPS_MODE == E8B_MODEL_WPS )

struct timer_list wps_led_timer;	

/*start led toggle by initial a timer*/
static void wps_led_timer_func(unsigned long data) 
{

	//printk("AutoCfg_LED_Toggle_Mode :%d",AutoCfg_LED_Toggle_Mode);
	switch( AutoCfg_LED_Toggle_Mode )
	{
		case WPS_LED_INPROG_BLINK:
			AutoCfg_LED_Toggle_Step++;
			AutoCfg_LED_Toggle_Step = AutoCfg_LED_Toggle_Step % InprogBlinkTypeStep;
			if (InprogBlinkType[AutoCfg_LED_Toggle_Step])
				led_on(LED_WPS_YELLOW);
			else
				led_off(LED_WPS_YELLOW);
			break;
		case WPS_LED_ERROR_BLINK:
			AutoCfg_LED_Toggle_Step++;
			AutoCfg_LED_Toggle_Step = AutoCfg_LED_Toggle_Step % ErrorBlinkTypeStep;
			if (ErrorBlinkType[AutoCfg_LED_Toggle_Step])
				led_on(LED_WPS_RED);
			else
				led_off(LED_WPS_RED);
			break;
		case WPS_LED_OVERLAP_BLINK:
			AutoCfg_LED_Toggle_Step++;
			AutoCfg_LED_Toggle_Step = AutoCfg_LED_Toggle_Step % OverlapBlinkTypeStep;		
			if (OverlapBlinkType[AutoCfg_LED_Toggle_Step])
				led_on(LED_WPS_RED);
			else
				led_off(LED_WPS_RED);
			break;
		default:			
			break;
		}//switch( AutoCfg_LED_Toggle_Mode )
	if (AutoCfg_LED_Toggle_Mode != WPS_LED_STOP_BLINK)
		mod_timer(&wps_led_timer, jiffies + msecs_to_jiffies(100));
}

/*start led toggle by initial a timer*/
static void wps_start_led_toggle(void)
{
	init_timer (&wps_led_timer);
	wps_led_timer.expires = jiffies + msecs_to_jiffies(100);
	wps_led_timer.data = (unsigned long)&wps_led_timer;
	wps_led_timer.function = &wps_led_timer_func;
	mod_timer(&wps_led_timer, jiffies + msecs_to_jiffies(100));
}
/*Stop led toggle*/
static void wps_stop_led_toggle(void)
{
	del_timer(&wps_led_timer); 
}



/*WPS autoconfig initial*/
static void autoconfig_gpio_init(void)
{	
	led_off(LED_WPS_GREEN);
	led_off(LED_WPS_RED);
	led_off(LED_WPS_YELLOW);
	AutoCfg_LED_Toggle_Mode = WPS_LED_STOP_BLINK;
	//wps_stop_led_toggle();
}

/*WPS autoconfig off, turn off all leds*/
static void autoconfig_gpio_off(void)
{
	led_off(LED_WPS_GREEN);
	led_off(LED_WPS_RED);
	led_off(LED_WPS_YELLOW);
	AutoCfg_LED_Toggle_Mode = WPS_LED_STOP_BLINK;
	wps_stop_led_toggle();
}

/* WPS autoconfig, on means green led on*/
static void autoconfig_gpio_on(void)
{
	led_on(LED_WPS_GREEN);
	/*stop blinking*/
	AutoCfg_LED_Toggle_Mode = WPS_LED_STOP_BLINK;
	wps_stop_led_toggle();
}
/* WPS autoconfig, InProgress, yellow led blinking*/
static void autoconfig_gpio_blink(void)
{
	AutoCfg_LED_Toggle_Mode = WPS_LED_INPROG_BLINK;
	AutoCfg_LED_Toggle_Step = 0;

	wps_stop_led_toggle();
	if (InprogBlinkType[0])	
		led_on(LED_WPS_YELLOW);
	else 
		led_off(LED_WPS_YELLOW);
	wps_start_led_toggle();
}
/* WPS autoconfig, red led(err) led blinking*/
static void autoconfig_gpio_error_blink(void)
{
	AutoCfg_LED_Toggle_Mode = WPS_LED_ERROR_BLINK;
	AutoCfg_LED_Toggle_Step = 0;

	wps_stop_led_toggle();
	if (ErrorBlinkType[0])	
		led_on(LED_WPS_RED);
	else 
		led_off(LED_WPS_RED);	
	wps_start_led_toggle();
}
/* WPS autoconfig, red led(overmap) led blinking*/
static void autoconfig_gpio_overlap_blink(void)
{
	AutoCfg_LED_Toggle_Mode = WPS_LED_OVERLAP_BLINK;
	AutoCfg_LED_Toggle_Step = 0;

	wps_stop_led_toggle();
	if (OverlapBlinkType[0])	
		led_on(LED_WPS_RED);
	else 
		led_off(LED_WPS_RED);	
	wps_start_led_toggle();
}

static int IsPushButtonPressed(void) 
{
	if (pb_is_pushed(PB_WPS) == 1)
		return 1;
	else
		return 0;
}

static int gpio_read_proc(struct seq_file *s, void *v)
{
	char flag;

//cathy
	if(wps_wlan_restart) {
		flag = '2';
	}
	else if (IsPushButtonPressed()) {
		flag = '1';
	} else {
		flag = '0';
	}

	seq_printf(s, "%c\n", flag);
	
	return 0;
}

static int gpio_single_open(struct inode *inode, struct file *file)
{
	return(single_open(file, gpio_read_proc, NULL));
}


static int gpio_write_proc(struct file *file, const char *buffer,
				unsigned long count, void *data)
{
	char flag;

	if (count < 2)
		return -EFAULT;
	if (buffer && !copy_from_user(&flag, buffer, 1)) {
		if (flag == 'E')
			autoconfig_gpio_init();
		else if (flag == '0') {
			wps_wlan_restart = 0;
			autoconfig_gpio_off();
		}
		else if (flag == '1')
			autoconfig_gpio_on();
		else if (flag == '2')
			autoconfig_gpio_blink();

#if defined (CONFIG_USB_RTL8187SU_SOFTAP) || defined (CONFIG_USB_RTL8192SU_SOFTAP) || defined(CONFIG_RTL8192CD) || defined(CONFIG_RTL8192CD_MODULE)
		else if (flag == '3')
			autoconfig_gpio_error_blink();
		else if (flag == '4')
			autoconfig_gpio_overlap_blink();
#endif //CONFIG_USB_RTL8187SU_SOFTAP
		//cathy
		else if (flag == 'R') 
			wps_wlan_restart = 1;
		return count;
	}
	else
		return -EFAULT;
}

static ssize_t gpio_single_write(struct file * file, const char __user * userbuf,
                size_t count, loff_t * off)
{
	return gpio_write_proc(file, userbuf, count, off);
}


static struct file_operations gpio_fops = {
	.open           = gpio_single_open,
	.write          = gpio_single_write,
	.read           = seq_read,
	.llseek         = seq_lseek,
	.release        = single_release,
};


static int __init led_wps_init(void) 
{
	struct proc_dir_entry *entry=NULL;	
	entry = proc_create_data("gpio", 0, NULL, &gpio_fops, NULL);
	if (!entry) {
		printk("can't create proc entry for gpio\n");
    }

	return 0;
}

static void __exit led_wps_exit(void) {
}

void wps_led_off(void){
	autoconfig_gpio_off();
}


module_init(led_wps_init);
module_exit(led_wps_exit);


MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("WPS LED BEHAVIOR");

