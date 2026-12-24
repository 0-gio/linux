#ifndef EXPORT_SYMTAB
#define EXPORT_SYMTAB
#endif

#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/signal.h>
#include <linux/interrupt.h>
#include <linux/irq.h>
#include <linux/init.h>
#include <linux/resource.h>
#include <linux/proc_fs.h>
#include <linux/miscdevice.h>
#include <linux/usb.h>
#include <linux/netdevice.h>
#include <asm/types.h>
#include <asm/irq.h>
#include <asm/delay.h>
#include <asm/system.h>
#include <linux/socket.h>
#include <linux/ioctl.h>
#include <linux/jiffies.h>

#include <atheros.h>


struct proc_dir_entry *g_tplink = NULL;
EXPORT_SYMBOL(g_tplink);

/* added by wuzhiqin, 2014-2-20. ipt_MASQUERADE.c-->masq_device_eventg函数里, 因EWAN支持加速,
 * 由硬件清contrack条目, 因此需要在masq_device_eventg里将软件清contrack条目的代码禁掉. 但我们
 * 还有DSL模式, 因此不能使用宏来控制代码,必须使用变量控制. */
#ifdef CONFIG_ATHRS17_HNAT
static struct proc_dir_entry *tplink_sys_mode = NULL;
unsigned int sys_mode = 0;
EXPORT_SYMBOL(sys_mode);
#endif

static unsigned int tp_led_2g_inited = 0;
static unsigned int tp_led_5g_inited = 0;

struct timer_list tp_wlan_button_timer;
struct timer_list tp_wps_button_timer;

#define ATH_FACTORY_RESET		0x89ABCDEF

static atomic_t ath_fr_status = ATOMIC_INIT(0);
static volatile int ath_fr_opened = 0;
static wait_queue_head_t ath_fr_wq;
static u_int32_t push_time = 0;
struct timer_list os_timer_t;
//static int initial_led_state = 0;
#ifdef POWER_ON_RLED_GPIO
#define POWER_ON_TIMEOUT            60      /* 60 * 0.5 seconds */
#define POWER_LED_BLINK_INTERVAL    500     /* microseconds */
static volatile int power_on_finish = 0;
struct timer_list power_on_timer;
static struct proc_dir_entry *power_on_proc_entry = NULL;
#endif

static int ap_pre_jiffies = 0;
static int wps_pre_jiffies = 0;

#define frdbg printk

#define WPS_LED_OFF 1
#define WPS_LED_ON 0

#define USB_LED_OFF 1
#define USB_LED_ON 0

#define POWER_LED_OFF 1
#define POWER_LED_ON 0

#define READY_LED_OFF 1
#define READY_LED_ON 0

#define SIMPLE_CONFIG_OFF	1
#define SIMPLE_CONFIG_ON	2
#define SIMPLE_CONFIG_BLINK	3
#define SIMPLE_CONFIG_FAIL  4

/* Added by Zeng Yi. 2012-10-24 */
#define TP_WSC_LED_BLINK_HZ			(100)
#define TP_WSC_LED_SUCCESS_TIMEOUT (5 * 60 *(1000 / TP_WSC_LED_BLINK_HZ))
#define TP_WSC_LED_ERROR_TIMEOUT (30 * (1000 / TP_WSC_LED_BLINK_HZ))
#define TP_WSC_LED_PBCOVERLAPED_TIMEOUT (120 * (1000 / TP_WSC_LED_BLINK_HZ))
/* End Added. */

#define OS_TIMER_FUNC(_fn)	\
	void _fn(unsigned long timer_arg)

#define OS_GET_TIMER_ARG(_arg, _type)	\
	(_arg) = (_type)(timer_arg)

#define OS_INIT_TIMER(_osdev, _timer, _fn, _arg)	\
do {							\
	init_timer(_timer);				\
	(_timer)->function = (_fn);			\
	(_timer)->data = (unsigned long)(_arg);		\
} while (0)

#define OS_SET_TIMER(_timer, _ms)	\
	mod_timer(_timer, jiffies + ((_ms)*HZ)/1000)

#define OS_CANCEL_TIMER(_timer)		del_timer(_timer)

/*
 * GPIO interrupt stuff
 */
typedef enum {
    INT_TYPE_EDGE,
    INT_TYPE_LEVEL,
} ath_gpio_int_type_t;

typedef enum {
    INT_POL_ACTIVE_LOW,
    INT_POL_ACTIVE_HIGH,
} ath_gpio_int_pol_t;

/*
** Simple Config stuff
*/
typedef irqreturn_t (*sc_callback_t) (int, void *, void *, void *);

/*
 * Multiple Simple Config callback support
 * For multiple radio scenarios, we need to post the button push to
 * all radios at the same time.  However, there is only 1 button, so
 * we only have one set of GPIO callback pointers.
 *
 * Creating a structure that contains each callback, tagged with the
 * name of the device registering the callback.  The unregister routine
 * will need to determine which element to "unregister", so the device
 * name will have to be passed to unregister also
 */

typedef struct {
	char		*name;
	sc_callback_t	registered_cb;
	void		*cb_arg1;
	void		*cb_arg2;
} multi_callback_t;

/*
 * Specific instance of the callback structure
 */
static multi_callback_t sccallback[3];
static volatile int ignore_pushbutton = 1;
static struct proc_dir_entry *simple_config_entry = NULL;
static struct proc_dir_entry *simulate_push_button_entry = NULL;
static struct proc_dir_entry *simple_config_led_entry = NULL;
static int wps_led_blinking = 0;

/* 
 * By wuzhiqin, 2013-01-30
 */
#if 1
/* wuzhiqin, add for USB LED, from 8990 */
/* assume HZ is 100 */
#define DEFAULT_TIME	20

#define	FAST_SEPPD	2	/* DEFAULT_TIME*2 */
#define	MED_SEPPD	5	/* DEFAULT_TIME*5 */
#define	SLOW_SEPPD	10	/* DEFAULT_TIME*10 */

typedef enum
{
	ONCE_BLINK = 0,
	REPEATED_BLINK,
}blink_type;

typedef struct
{
	int gpio;	/* gpio number */
	blink_type blinkt;	/* blink type */
	int onoff;	/* on or off flag, use it as a counter for 2 ports but 1 led, zjj noted, 20131028 */
	int blinking_set;	/* blinking set flag, 1 means set, 0 means not set */
	int blink_speed;
	int blink_count;	/* Internal use, with the blink_speed to control the blink speed */
}tl_gpio_config;

#define TL_LED_USB1	0
#define TL_LED_USB2 1

#define TL_LED_GPIO_USB1 18
#define TL_LED_GPIO_USB2 18 /* Modified by zjj, 20140102, for two usb ports but one usb led. */

static struct timer_list l_led_timer;

static tl_gpio_config l_gconfig[TL_MAX_USB_NUM+1] = 
{
	{0, ONCE_BLINK, 0, 0, FAST_SEPPD, 0},
	{0, ONCE_BLINK, 0, 0, FAST_SEPPD, 0},
	{0, ONCE_BLINK, 0, 0, FAST_SEPPD, 0}
};

USB_LED_HANDLE g_usbLedTbl[TL_MAX_USB_NUM];

EXPORT_SYMBOL(g_usbLedTbl);
/* add end */
#endif

void ath_gpio_config_int(int gpio,
			 ath_gpio_int_type_t type,
			 ath_gpio_int_pol_t polarity)
{
	u32 val;

	/*
	 * allow edge sensitive/rising edge too
	 */
	if (type == INT_TYPE_LEVEL) {
		/* level sensitive */
		ath_reg_rmw_set(ATH_GPIO_INT_TYPE, (1 << gpio));
	} else {
		/* edge triggered */
		val = ath_reg_rd(ATH_GPIO_INT_TYPE);
		val &= ~(1 << gpio);
		ath_reg_wr(ATH_GPIO_INT_TYPE, val);
	}

	if (polarity == INT_POL_ACTIVE_HIGH) {
		ath_reg_rmw_set(ATH_GPIO_INT_POLARITY, (1 << gpio));
	} else {
		val = ath_reg_rd(ATH_GPIO_INT_POLARITY);
		val &= ~(1 << gpio);
		ath_reg_wr(ATH_GPIO_INT_POLARITY, val);
	}

	ath_reg_rmw_set(ATH_GPIO_INT_ENABLE, (1 << gpio));
}

void ath_gpio_config_output(int gpio)
{
#if defined(CONFIG_MACH_AR934x) || \
    defined(CONFIG_MACH_QCA955x)
	ath_reg_rmw_clear(ATH_GPIO_OE, (1 << gpio));
#else
	ath_reg_rmw_set(ATH_GPIO_OE, (1 << gpio));
#endif
}
EXPORT_SYMBOL(ath_gpio_config_output);

void ath_gpio_config_output_func(int gpio, int func)
{
	u32 val;
	ath_reg_rmw_clear(ATH_GPIO_OE, (1 << gpio));
	val = ath_reg_rd(ATH_GPIO_OUT_FUNCTION0 + ((gpio >> 2) << 2));
	val &= ~(0xf << ((gpio & 3) << 3));
	val |= (func << ((gpio & 3) << 3));
	ath_reg_wr(ATH_GPIO_OUT_FUNCTION0 + ((gpio >> 2) << 2), val);
}
EXPORT_SYMBOL(ath_gpio_config_output_func);

void ath_gpio_config_input(int gpio)
{
	/* Add by wuzhiqin, 2013-01-30 */
	if (gpio >= 255)
		return;
	/* End add */
#if defined(CONFIG_MACH_AR934x) || \
    defined(CONFIG_MACH_QCA955x)
	ath_reg_rmw_set(ATH_GPIO_OE, (1 << gpio));
#else
	ath_reg_rmw_clear(ATH_GPIO_OE, (1 << gpio));
#endif
}

void ath_gpio_out_val(int gpio, int val)
{
	if (val & 0x1) {
		ath_reg_rmw_set(ATH_GPIO_OUT, (1 << gpio));
	} else {
		ath_reg_rmw_clear(ATH_GPIO_OUT, (1 << gpio));
	}
}
EXPORT_SYMBOL(ath_gpio_out_val);

int ath_gpio_in_val(int gpio)
{
	return ((1 << gpio) & (ath_reg_rd(ATH_GPIO_IN)));
}

static void
ath_gpio_intr_enable(unsigned int irq)
{
	ath_reg_rmw_set(ATH_GPIO_INT_MASK,
				(1 << (irq - ATH_GPIO_IRQ_BASE)));
}

static void
ath_gpio_intr_disable(unsigned int irq)
{
	ath_reg_rmw_clear(ATH_GPIO_INT_MASK,
				(1 << (irq - ATH_GPIO_IRQ_BASE)));
}

static unsigned int
ath_gpio_intr_startup(unsigned int irq)
{
	ath_gpio_intr_enable(irq);
	return 0;
}

static void
ath_gpio_intr_shutdown(unsigned int irq)
{
	ath_gpio_intr_disable(irq);
}

static void
ath_gpio_intr_ack(unsigned int irq)
{
	ath_gpio_intr_disable(irq);
}

static void
ath_gpio_intr_end(unsigned int irq)
{
	if (!(irq_desc[irq].status & (IRQ_DISABLED | IRQ_INPROGRESS)))
		ath_gpio_intr_enable(irq);
}

static int
ath_gpio_intr_set_affinity(unsigned int irq, const struct cpumask *dest)
{
	/*
	 * Only 1 CPU; ignore affinity request
	 */
	return 0;
}

struct irq_chip /* hw_interrupt_type */ ath_gpio_intr_controller = {
	.name = "ATH GPIO",
	.startup = ath_gpio_intr_startup,
	.shutdown = ath_gpio_intr_shutdown,
	.enable = ath_gpio_intr_enable,
	.disable = ath_gpio_intr_disable,
	.ack = ath_gpio_intr_ack,
	.end = ath_gpio_intr_end,
	.eoi = ath_gpio_intr_end,
	.set_affinity = ath_gpio_intr_set_affinity,
};

void ath_gpio_irq_init(int irq_base)
{
	int i;

	for (i = irq_base; i < irq_base + ATH_GPIO_IRQ_COUNT; i++) {
		irq_desc[i].status = IRQ_DISABLED;
		irq_desc[i].action = NULL;
		irq_desc[i].depth = 1;
		//irq_desc[i].chip = &ath_gpio_intr_controller;
		set_irq_chip_and_handler(i, &ath_gpio_intr_controller,
					 handle_percpu_irq);
	}
}

void
ath_gpio_set_fn(int gpio, int fn)
{
#define gpio_fn_reg(x)	((x) / 4)
#define gpio_lsb(x)	(((x) % 4) * 8)
#define gpio_msb(x)	(gpio_lsb(x) + 7)
#define gpio_mask(x)	(0xffu << gpio_lsb(x))
#define gpio_set(x, f)	(((f) & 0xffu) << gpio_lsb(x))

	uint32_t *reg = ((uint32_t *)GPIO_OUT_FUNCTION0_ADDRESS) +
					gpio_fn_reg(gpio);

	ath_reg_wr(reg, (ath_reg_rd(reg) & ~gpio_mask(gpio)) | gpio_set(gpio, fn));
}

int32_t register_simple_config_callback(char *cbname, void *callback, void *arg1, void *arg2)
{
	int i;
	int cbnum = sizeof(sccallback)/sizeof(multi_callback_t);

	printk("SC Callback Registration for %s\n", cbname);

	for (i = 0; i< cbnum; i++)
	{
		if (!sccallback[i].name) {
			sccallback[i].name = (char*)kmalloc(strlen(cbname), GFP_KERNEL);
			strcpy(sccallback[i].name, cbname);
			sccallback[i].registered_cb = (sc_callback_t) callback;
			sccallback[i].cb_arg1 = arg1;
			sccallback[i].cb_arg2 = arg2;
			break;
		}
	}

	if (i == cbnum)
	{
		printk("@@@@ Failed SC Callback Registration for %s\n", cbname);
		return -1;
	}
	return 0;
}
EXPORT_SYMBOL(register_simple_config_callback);

int32_t unregister_simple_config_callback(char *cbname)
{
	int i;
	int cbnum = sizeof(sccallback)/sizeof(multi_callback_t);

	for (i = 0; i< cbnum; i++)
	{
		if (sccallback[i].name && strcmp(sccallback[i].name, cbname) == 0) {
			kfree(sccallback[i].name);
			sccallback[i].name = NULL;
			sccallback[i].registered_cb = NULL;
			sccallback[i].cb_arg1 = NULL;
			sccallback[i].cb_arg2 = NULL;
			break;
		}
	}

	if (i == cbnum){
		printk("!&!&!&!& ERROR: Unknown callback name %s\n", cbname);
		return -1;
	}
	return 0;
}
EXPORT_SYMBOL(unregister_simple_config_callback);

static OS_TIMER_FUNC(wps_led_blink)
{
	static int WPSled = WPS_LED_ON, sec = 0;
	ath_gpio_out_val(WPS_LED_GPIO, WPSled);
	WPSled = !WPSled;
	sec++;
	if (sec < 130) {
		OS_SET_TIMER(&os_timer_t, 1000);
	} else {
		sec = 0;
		wps_led_blinking = 0;
		OS_CANCEL_TIMER(&os_timer_t);
		ath_gpio_out_val(WPS_LED_GPIO, WPS_LED_OFF);
	}
}

/* Added by Zeng Yi. 2012-10-24 */
static int led_count = 0;
static OS_TIMER_FUNC(wps_led_inprogress_blink)
{
	/* --_--_--_--_--_--_--_ */
	static int WPSled = WPS_LED_ON;

	ath_gpio_out_val(WPS_LED_GPIO, WPSled);

	if (WPS_LED_ON == WPSled)
	{
		OS_SET_TIMER(&os_timer_t, 2 * TP_WSC_LED_BLINK_HZ);	
	}
	else
	{
		OS_SET_TIMER(&os_timer_t, TP_WSC_LED_BLINK_HZ);
	}
	WPSled = !WPSled;
}

static OS_TIMER_FUNC(wps_led_error_blink)
{
	/* -_-_-_-_-_-_-_ last 30s */
	static int WPSled = WPS_LED_ON;
	led_count ++;
	
	if (led_count > TP_WSC_LED_ERROR_TIMEOUT)
	{
		led_count = 0;
		ath_gpio_out_val(WPS_LED_GPIO, WPS_LED_OFF);
		OS_CANCEL_TIMER(&os_timer_t);
		return;
	}
	
	ath_gpio_out_val(WPS_LED_GPIO, WPSled);

	OS_SET_TIMER(&os_timer_t, TP_WSC_LED_BLINK_HZ);
	WPSled = !WPSled;
}

static OS_TIMER_FUNC(wps_led_overlap_blink)
{
	/* -_-_-_-_-______-_-_-_-_-______ last 120s */

	int ledCount = 0;

	if (led_count > TP_WSC_LED_PBCOVERLAPED_TIMEOUT)
	{
		ath_gpio_out_val(WPS_LED_GPIO, WPS_LED_OFF);
    OS_CANCEL_TIMER(&os_timer_t);
		led_count = 0;
		return;
	}

	ledCount = (++led_count) % 15;

	if (10 >= ledCount && ledCount >= 1)
	{
		if (1 == ledCount % 2)
			ath_gpio_out_val(WPS_LED_GPIO, WPS_LED_ON);
		else
			ath_gpio_out_val(WPS_LED_GPIO, WPS_LED_OFF);
	}
	else if ((10 < ledCount && 14 >= ledCount) || 0 == ledCount)
	{
		ath_gpio_out_val(WPS_LED_GPIO, WPS_LED_OFF);
}

	OS_SET_TIMER(&os_timer_t, TP_WSC_LED_BLINK_HZ);
}

static OS_TIMER_FUNC(wps_led_success_blink)
{
	/* ------------------------------ last 300s */
	if (0 == led_count)
	{
		ath_gpio_out_val(WPS_LED_GPIO, WPS_LED_ON);
		led_count = 1;
		OS_SET_TIMER(&os_timer_t, TP_WSC_LED_SUCCESS_TIMEOUT * TP_WSC_LED_BLINK_HZ);
	}
	else
{
		ath_gpio_out_val(WPS_LED_GPIO, WPS_LED_OFF);
    OS_CANCEL_TIMER(&os_timer_t);
		led_count = 0;
	}
}
/* End Added. */

int ath_simple_config_invoke_cb(int simplecfg_only, int irq_enable, int cpl)
{
	int i;
	int cbnum = sizeof(sccallback)/sizeof(multi_callback_t);

	printk("%s: sc %d, irq %d, ignorepb %d, jiffies %lu\n", __func__,
		simplecfg_only, irq_enable, ignore_pushbutton, jiffies);
	if (simplecfg_only) {
		if (ignore_pushbutton) {
			ath_gpio_config_int(JUMPSTART_GPIO, INT_TYPE_LEVEL,
						INT_POL_ACTIVE_HIGH);
			ignore_pushbutton = 0;
			push_time = jiffies;
			return IRQ_HANDLED;
		}

		ath_gpio_config_int(JUMPSTART_GPIO, INT_TYPE_LEVEL,
					INT_POL_ACTIVE_LOW);
		ignore_pushbutton = 1;
	}

	if (irq_enable)
		local_irq_enable();

	if (push_time) {
		push_time = jiffies - push_time;
	}
	printk ("simple_config callback.. push dur in sec %d\n", push_time/HZ);


	for (i = 0; i< cbnum; i++)
	{
		if (sccallback[i].registered_cb) {
			if (sccallback[i].cb_arg2) {
				*(u_int32_t *)sccallback[i].cb_arg2 = push_time/HZ;
			}
			sccallback[i].registered_cb (cpl, sccallback[i].cb_arg1, NULL, sccallback[i].cb_arg2);
		}

	}

	return IRQ_HANDLED;
}


/* 
 * By wuzhiqin, 2013-1-30
 */
#if 1
typedef int (*resetCallback_t)(void);
static resetCallback_t resetBtnCallback = NULL;

void setResetBtnCallback(void *callback)
{
	resetBtnCallback = (resetCallback_t)callback;
}
EXPORT_SYMBOL(setResetBtnCallback);
#endif

/* Added by Zeng Yi for wps. 2012-10-25 */
typedef void (* wpsPushButtonCallback_t)(struct net_device *dev, unsigned int push_time);
typedef struct _wpsPushButtonCB
{
	wpsPushButtonCallback_t wpsPushButtonCB;
	struct net_device *dev;
	struct _wpsPushButtonCB *next;
}wpsPushButtonCB_t;	/* For multi dev */
static wpsPushButtonCB_t *wpsPushButtonCB = NULL;
void setWpsPushButtonCallback(void *callback, struct net_device *dev)
{
	wpsPushButtonCB_t *pCB = wpsPushButtonCB;
	wps_pre_jiffies = jiffies;

	if (pCB == NULL)
	{
		wpsPushButtonCB = kmalloc(sizeof(wpsPushButtonCB_t), GFP_KERNEL);
		if (NULL == wpsPushButtonCB)
			printk("%d, Error to kmalloc\n", __LINE__);
		wpsPushButtonCB->wpsPushButtonCB = (wpsPushButtonCallback_t)callback;
		wpsPushButtonCB->dev = dev;
		wpsPushButtonCB->next = NULL;
		
		return;
	}
	while (pCB->next != NULL)
	{
		if(pCB->dev == dev)
		{
			return;
		}
		pCB = pCB->next;
	}

	if(pCB->dev == dev)
	{
		return;
	}

	pCB->next = kmalloc(sizeof(wpsPushButtonCB_t), GFP_KERNEL);
	if (NULL == pCB->next)
		printk("%d, Error to kmlloc\n", __LINE__);	

	pCB->next->wpsPushButtonCB = (wpsPushButtonCallback_t)callback;
	pCB->next->dev = dev;
	pCB->next->next = NULL;

	return;
}
EXPORT_SYMBOL(setWpsPushButtonCallback);

static OS_TIMER_FUNC(tp_wps_button)
{
	if (ath_gpio_in_val(WPS_PUSH_BUTTON_GPIO))
	{
		ath_reg_rmw_set(ATH_GPIO_INT_ENABLE, (1 << WPS_PUSH_BUTTON_GPIO));
		OS_CANCEL_TIMER(&tp_wps_button_timer);
	}
	else
	{
		OS_SET_TIMER(&tp_wps_button_timer, 500);
	}
}
	

#if defined(WPS_PUSH_BUTTON_GPIO) && WPS_PUSH_BUTTON_GPIO != 255
irqreturn_t 
wpsPushButton_intr (int cpl, void *dev_id)
{
	wpsPushButtonCB_t *pCB = wpsPushButtonCB;
	//osif_notify_push_button ((struct net_device *)(((osif_dev *)vap->iv_ifp)->netdev), 0);
	ath_reg_rmw_clear(ATH_GPIO_INT_ENABLE, (1 << WPS_PUSH_BUTTON_GPIO));
	if (time_after(jiffies, wps_pre_jiffies + 2*HZ))
	{
		/* Iterate through all VAPs, since any of them may have WPS enabled */
		while (pCB)
		{
			if((dev_get_flags(pCB->dev) & IFF_UP))
			{
				pCB->wpsPushButtonCB(pCB->dev, 0);
			}
			pCB = pCB->next;
		}
		wps_pre_jiffies = jiffies;
	}	
	OS_INIT_TIMER(NULL, &tp_wps_button_timer, tp_wps_button, NULL);
	OS_SET_TIMER(&tp_wps_button_timer, 500);
    return IRQ_HANDLED;
}
#endif
/* End Added. */

/* 	
 * By wuzhiqin, 2013-1-30
 */
#if 1
static void reset_scan(void)
{
#undef UDELAY_COUNT
#define UDELAY_COUNT 5 * HZ / 10
	static unsigned int delay = 0;

	if (ath_gpio_in_val(JUMPSTART_GPIO))
	{
		delay = 0;
	}
	else
	{
		delay++;
	}

	if (delay > UDELAY_COUNT)
	{
		if (resetBtnCallback)
		{
			printk("\nath: factory configuration restored..\n");
			resetBtnCallback();
		}
	}
}
#endif

/* 
 * reason	no irq now, use poll mode in led_check
 * By wuzhiqin, 2013-1-30
 */
#if 0
/*
 * Irq for front panel SW jumpstart switch
 * Connected to XSCALE through GPIO4
 */
irqreturn_t jumpstart_irq(int cpl, void *dev_id)
{
#ifndef AP_RESET_GPIO
	unsigned int delay;
	if (atomic_read(&ath_fr_status)) {
		local_irq_disable();

#define UDELAY_COUNT 4000
		push_time = jiffies;

		for (delay = UDELAY_COUNT; delay; delay--) {
			if (ath_gpio_in_val(JUMPSTART_GPIO)) {
				break;
			}
			udelay(1000);
		}

		if (!delay) {
			atomic_dec(&ath_fr_status);
			/*
			 * since we are going to reboot the board, we
			 * don't need the interrupt handler anymore,
			 * so disable it.
			 */
			disable_irq(ATH_GPIO_IRQn(JUMPSTART_GPIO));
			wake_up(&ath_fr_wq);
			printk("\nath: factory configuration restored..\n");
			local_irq_enable();
			return IRQ_HANDLED;
		} else {
			return (ath_simple_config_invoke_cb
				(0, 1, cpl));
		}
	} else
#endif
		return (ath_simple_config_invoke_cb(1, 0, cpl));
}
#endif

#ifdef AP_RESET_GPIO
irqreturn_t ath_reset_irq(int cpl, void *dev_id)
{
    local_irq_disable();

    if(push_time == 0){
        ath_gpio_config_int(AP_RESET_GPIO, INT_TYPE_LEVEL,
                 INT_POL_ACTIVE_HIGH);
        push_time = jiffies;
		local_irq_enable();
        return IRQ_HANDLED;
    }else{
        ath_gpio_config_int(AP_RESET_GPIO, INT_TYPE_LEVEL,
                INT_POL_ACTIVE_LOW);
        push_time = jiffies - push_time;
    }

    if(push_time/HZ > 3){
		/*
		 * since we are going to reboot the board, we
		 * don't need the interrupt handler anymore,
		 * so disable it.
		 */
		disable_irq(ATH_GPIO_IRQn(AP_RESET_GPIO));
		wake_up(&ath_fr_wq);
		printk("\nath: factory configuration restored..\n");
        push_time = 0;
		local_irq_enable();
		return IRQ_HANDLED;
	} else if(push_time/HZ < 1){
        push_time = 0;
		local_irq_enable();
		return IRQ_HANDLED;
    }else{
		extern void ath_restart(char *);
		ath_restart(NULL);
		return IRQ_HANDLED;
	}
}
#endif

static int push_button_read(char *page, char **start, off_t off,
				int count, int *eof, void *data)
{
	return 0;
}

static int push_button_write(struct file *file, const char *buf,
				unsigned long count, void *data)
{
	int i;
	int cbnum = sizeof(sccallback)/sizeof(multi_callback_t);

	for (i = 0; i< cbnum; i++){
		if (sccallback[i].registered_cb) {
			sccallback[i].registered_cb (0, sccallback[i].cb_arg1, 0, sccallback[i].cb_arg2);
		}
	}
	return count;
}

typedef enum {
	LED_STATE_OFF = 1,
	LED_STATE_ON = 2,
	LED_STATE_BLINKING = 3,
} led_state_e;

static led_state_e simple_config_led_state = LED_STATE_OFF;

static int gpio_simple_config_led_read(char *page, char **start, off_t off,
					int count, int *eof, void *data)
{
	return sprintf(page, "%d\n", simple_config_led_state);
}

static int gpio_simple_config_led_write(struct file *file, const char *buf,
					unsigned long count, void *data)
{
	u_int32_t val;

	if (sscanf(buf, "%d", &val) != 1)
		return -EINVAL;
    
	if ((val == SIMPLE_CONFIG_BLINK) && !wps_led_blinking) { /* wps LED blinking */
		wps_led_blinking = 1;
		simple_config_led_state = SIMPLE_CONFIG_BLINK;
		ath_gpio_out_val(WPS_LED_GPIO, WPS_LED_ON);
		OS_INIT_TIMER(NULL, &os_timer_t, wps_led_blink, &os_timer_t);
		OS_SET_TIMER(&os_timer_t, 1000);
	} else if (val == SIMPLE_CONFIG_ON) {	/* WPS Success */
		wps_led_blinking = 0;
		simple_config_led_state = SIMPLE_CONFIG_ON;
		OS_CANCEL_TIMER(&os_timer_t);
		ath_gpio_out_val(WPS_LED_GPIO, WPS_LED_ON);
	} else if (val == SIMPLE_CONFIG_OFF) {	/* WPS failed */
		wps_led_blinking = 0;
		simple_config_led_state = SIMPLE_CONFIG_OFF;
		OS_CANCEL_TIMER(&os_timer_t);
		ath_gpio_out_val(WPS_LED_GPIO, WPS_LED_OFF);
	}

	return count;
}

/* Added by Zeng Yi. 2012-10-23 */

//void (*wlan_button_on)(void *) = NULL;
//void (*wlan_button_off)(void *) = NULL;
void (*wlan_button_action)(void *) = NULL;
void (*wlan_wps)(void *) = NULL;
void *wlan_wps_dev = NULL;
void *wlan_radio_dev = NULL;

void wlan_register_button_action(void (*pfun)(void*), void *dev)
{
	ap_pre_jiffies = jiffies;
	wlan_button_action = pfun;
	wlan_radio_dev = dev;
	return;
}

#if 0
void wlan_register_button_on(void (*pfun)(void*), void *dev)
{
	printk("Register wlan button on function\n");
	wlan_button_on = pfun;
	wlan_radio_dev = dev;

	return;
}

void wlan_register_button_off(void (*pfun)(void*))
{
	printk("Register wlan button off function\n");
	wlan_button_off = pfun;

	return;
}
#endif

void wlan_register_wps(void (*pfun)(void *), void *dev)
{
	printk("Register wlan WPS function, dev=0x%0x\n", (unsigned int)dev);
	
	wlan_wps = pfun;
	wlan_wps_dev = dev;
	return;
}

//EXPORT_SYMBOL(wlan_register_button_on);
//EXPORT_SYMBOL(wlan_register_button_off);
EXPORT_SYMBOL(wlan_register_button_action);
EXPORT_SYMBOL(wlan_register_wps);

static struct proc_dir_entry *tplink_led_wps = NULL;
static struct proc_dir_entry *tplink_wps_status = NULL;
static struct proc_dir_entry *tplink_wps_status_5G = NULL;
/*wps status: 0.WPS_IDLE; 1. WPS_INPROGRESSE; 2.WPS_SUCCESS; 3.WPS_ERROR; 4.WPS_OVERLAP;*/
#if defined(WLAN_SW_BUTTON_GPIO) && WLAN_SW_BUTTON_GPIO != 255
static struct proc_dir_entry *tplink_wlan_status = NULL;
#endif
static int tp_wps_state = 0;
static int tp_wps_state_5G = 0;
static int tp_wlan_state = 0;

static OS_TIMER_FUNC(tp_wlan_button)
{
	if (ath_gpio_in_val(WLAN_SW_BUTTON_GPIO))
	{
		ath_reg_rmw_set(ATH_GPIO_INT_ENABLE, (1 << WLAN_SW_BUTTON_GPIO));
		OS_CANCEL_TIMER(&tp_wlan_button_timer);
	}
	else
	{
		OS_SET_TIMER(&tp_wlan_button_timer, 500);
	}
}

/*add by panxuzhou 2012-11-30*/
#if defined(WLAN_SW_BUTTON_GPIO) && WLAN_SW_BUTTON_GPIO != 255
irqreturn_t 
wlanSwButton_intr (int cpl, void *dev_id)
{
#if 0
	printk("SW button is moving!!!!\n");
	tp_wlan_state = ath_gpio_in_val(WLAN_SW_BUTTON_GPIO);
	if (tp_wlan_state == 1)
	{
		if (wlan_button_on != NULL)
		{
		    printk("wlan_button on\n");
			wlan_button_on(wlan_radio_dev);
		}
	}
	else
	{
		if (wlan_button_off != NULL)
		{
	     	printk("wlan_button_off \n");
			wlan_button_off(wlan_radio_dev);
		}
		tp_wlan_state = 0;
	}
	printk("tp_wlan_state = %d \n", tp_wlan_state);
#endif
	ath_reg_rmw_clear(ATH_GPIO_INT_ENABLE, (1 << WLAN_SW_BUTTON_GPIO));
	if (time_after(jiffies, ap_pre_jiffies + 2*HZ))
	{
		if (wlan_button_action != NULL)
		{
			wlan_button_action(wlan_radio_dev);
		}
		ap_pre_jiffies = jiffies;
	}
	OS_INIT_TIMER(NULL, &tp_wlan_button_timer, tp_wlan_button, NULL);
	OS_SET_TIMER(&tp_wlan_button_timer, 500);
	return IRQ_HANDLED;
}
#endif
/*End of add*/

static int wps_status_read_proc(char *page, char **start, off_t off,
	int count, int *eof, void *data)
{

	return sprintf(page, "%d\n", tp_wps_state);
}

static int wps_status_write_proc(struct file *file, const char *buffer,
	unsigned long count, void *data)
{
	u_int32_t val;	

	if (sscanf(buffer, "%d", &val) != 1)		
		return -EINVAL;

	tp_wps_state = val;
	
	return count;
}

static int wps_status_5G_read_proc(char *page, char **start, off_t off,
	int count, int *eof, void *data)
{

	return sprintf(page, "%d\n", tp_wps_state_5G);
}

static int wps_status_5G_write_proc(struct file *file, const char *buffer,
	unsigned long count, void *data)
{
	u_int32_t val;	

	if (sscanf(buffer, "%d", &val) != 1)		
		return -EINVAL;

	tp_wps_state_5G = val;
	
	return count;
}

#if defined(WLAN_SW_BUTTON_GPIO) && WLAN_SW_BUTTON_GPIO != 255
static int wlan_status_read_proc(char *page, char **start, off_t off,
	int count, int *eof, void *data)
{
    tp_wlan_state = ath_gpio_in_val(WLAN_SW_BUTTON_GPIO);
	if (tp_wlan_state != 0)
	{
		tp_wlan_state = 1;
	}
#ifdef REVERSE_GPIO_VALUE /* make sure 0 stands for wifi off and 1 stands for wifi on */
	tp_wlan_state = tp_wlan_state ? 0 : 1;
#endif
	return sprintf(page, "%d\n", tp_wlan_state);
}
static int wlan_status_write_proc(struct file *file, const char *buffer,
	unsigned long count, void *data)
{
	u_int32_t val;	

	if (sscanf(buffer, "%d", &val) != 1)		
		return -EINVAL;

	tp_wlan_state = val;
	
	return count;
}
#endif

static int led_wps_read_proc(char *page, char **start, off_t off,
	int count, int *eof, void *data)
{
#if 0
	int len = 0;

	//len = sprintf(page, "%d %d\n", internet_led_on, internet_trying_led_on);

	len -= off;
	*start = page + off;

	if (len > count)
		len = count;
	else
		*eof = 1;

	if (len < 0)
		len = 0;

	return len;
#endif
	return sprintf(page, "%d\n", led_count);
}

static int led_wps_write_proc(struct file *file, const char *buffer,
	unsigned long count, void *data)
{
	char val_string[8] = {0};
	int val = 0;

	printk(">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>\n");
	
	if (count > sizeof(val_string) - 1)
		return -EINVAL;

	if (copy_from_user(val_string, buffer, count))
		return -EFAULT;

	val_string[count] = '\0';
	
	if (sscanf(val_string, "%d", &val) != 1) {

		printk("usage: <wps_led_on/off>\n");
		return count;
	}

	if (tp_led_2g_inited == 0 && tp_led_5g_inited == 0)
	{
		val = 0; // wps_led should be off while wifi is off.
	}
	printk("%s led_wps_value: %d\n", __FUNCTION__, val);

	switch(val)
	{
	case 0:
		// OFF
		OS_CANCEL_TIMER(&os_timer_t);
		ath_gpio_out_val(WPS_LED_GPIO, WPS_LED_OFF);
		break;
		
	case 1:
		// ON
		OS_CANCEL_TIMER(&os_timer_t);
		ath_gpio_out_val(WPS_LED_GPIO, WPS_LED_ON);
		break;

	case 2:
		// Blink...	
		// Not use.
		OS_CANCEL_TIMER(&os_timer_t);
		ath_gpio_out_val(WPS_LED_GPIO, WPS_LED_ON);
		OS_INIT_TIMER(NULL, &os_timer_t, wps_led_blink, &os_timer_t);
		OS_SET_TIMER(&os_timer_t, 1000);
		break;
	case 3:
		// InProcess...
		//if ((val == SIMPLE_CONFIG_BLINK) && !wps_led_blinking) 
		OS_CANCEL_TIMER(&os_timer_t);
		OS_INIT_TIMER(NULL, &os_timer_t, wps_led_inprogress_blink, &os_timer_t);
		OS_SET_TIMER(&os_timer_t, TP_WSC_LED_BLINK_HZ);
		break;
	case 4:
		// Error..
		led_count = 0;
		OS_CANCEL_TIMER(&os_timer_t);
		OS_INIT_TIMER(NULL, &os_timer_t, wps_led_error_blink, &os_timer_t);
		OS_SET_TIMER(&os_timer_t, TP_WSC_LED_BLINK_HZ);
		break;
	case 5:
		//Overlap...
		led_count = 0;
		OS_CANCEL_TIMER(&os_timer_t);
		OS_INIT_TIMER(NULL, &os_timer_t, wps_led_overlap_blink, &os_timer_t);
		OS_SET_TIMER(&os_timer_t, TP_WSC_LED_BLINK_HZ);
		break;
	case 6:
		// Success...
		led_count = 0;
		OS_CANCEL_TIMER(&os_timer_t);
		OS_INIT_TIMER(NULL, &os_timer_t, wps_led_success_blink, &os_timer_t);
		OS_SET_TIMER(&os_timer_t, TP_WSC_LED_BLINK_HZ);
		break;
	default:
		printk("WPS LED %d unknow value\n", val);
	}

	return count;
}

/* added by wuzhiqin, 2014-2-20. ipt_MASQUERADE.c-->masq_device_eventg函数里, 因EWAN支持加速,
 * 由硬件清contrack条目, 因此需要在masq_device_eventg里将软件清contrack条目的代码禁掉. 但我们
 * 还有DSL模式, 因此不能使用宏来控制代码,必须使用变量控制. */
#ifdef CONFIG_ATHRS17_HNAT

static int sys_mode_read_proc(char *page, char **start, off_t off,
	int count, int *eof, void *data)
{
	int len = 0;
	len += sprintf(page, "%u\n", sys_mode);
	return len;
}


static int sys_mode_write_proc(struct file *file, const char *buffer,
	unsigned long count, void *data)
{
	int len;
	char str[8];
	char *p;

	len = min(count, (unsigned long)sizeof(str) - 1);
	len -= copy_from_user(str, buffer, len);
	while ( len && str[len - 1] <= ' ' )
	{
		len--;
	}
	
	str[len] = '\0';
	for ( p = str; *p && *p <= ' '; p++, len-- );
	if ( !*p )
	{
		return -EINVAL;
	}
	
	if (*p == '1')
	{
		/* EWAN sys mode */
		sys_mode = 1;
	}
	else
	{
		/* DSL sys mode */
		sys_mode = 0;
	}

	return count;
}
#endif

static int create_tplink_wps_proc_entry(void)
{
	g_tplink = proc_mkdir("tplink", NULL);
	if (NULL == g_tplink)
	{
		printk("Failed to create proc file /proc/tplink\n");
		return -ENOENT;
	}

	/* added by wuzhiqin, 2014-2-20. ipt_MASQUERADE.c-->masq_device_eventg函数里, 因EWAN支持加速,
	 * 由硬件清contrack条目, 因此需要在masq_device_eventg里将软件清contrack条目的代码禁掉. 但我们
	 * 还有DSL模式, 因此不能使用宏来控制代码,必须使用变量控制. */
#ifdef CONFIG_ATHRS17_HNAT
	tplink_sys_mode = create_proc_entry("sys_mode", 0644, g_tplink);
	if (!tplink_sys_mode)
	{
		return -ENOENT;
	}
	tplink_sys_mode->write_proc = sys_mode_write_proc;
	tplink_sys_mode->read_proc = sys_mode_read_proc;
#endif

	/* WPS Status */
	tplink_wps_status = create_proc_entry("wps_status", 0644,
							g_tplink);

	if (!tplink_wps_status)
		return -ENOENT;

	tplink_wps_status->write_proc = wps_status_write_proc;
	tplink_wps_status->read_proc = wps_status_read_proc;

	tplink_wps_status_5G = create_proc_entry("wps_status_5G", 0644,
							g_tplink);

	if (!tplink_wps_status_5G)
		return -ENOENT;

	tplink_wps_status_5G->write_proc = wps_status_5G_write_proc;
	tplink_wps_status_5G->read_proc = wps_status_5G_read_proc;

	/* WPS Led */
	tplink_led_wps = create_proc_entry("led_wps", 0644,
							g_tplink);
	if (!tplink_led_wps)
		return -ENOENT;

	tplink_led_wps->write_proc = led_wps_write_proc;
	tplink_led_wps->read_proc = led_wps_read_proc;
	/* configure gpio as outputs */
	ath_gpio_config_output(WPS_LED_GPIO);

	/* switch off the led */
	ath_gpio_out_val(WPS_LED_GPIO, WPS_LED_OFF);

	return 0;
}
/* End Added. */

/*add by panxuzhou 2012-11-30*/
#if defined(WLAN_SW_BUTTON_GPIO) && WLAN_SW_BUTTON_GPIO != 255
static int create_tplink_wlan_status_proc_entry(void)
{
	/* wlan Status */
	tplink_wlan_status = create_proc_entry("wlan_status", 0644,
							g_tplink);

	if (!tplink_wlan_status)
		return -ENOENT;

	tplink_wlan_status->write_proc = wlan_status_write_proc;
	tplink_wlan_status->read_proc = wlan_status_read_proc;

	return 0;
}
#endif
/*end of add*/


void ap_usb_led_on(void)
{
#ifdef CONFIG_MACH_AR934x
#if !defined(CONFIG_I2S) && defined(AP_USB_LED_GPIO)
	unsigned int rddata;

	if (AP_USB_LED_GPIO == 4) {
		rddata = ath_reg_rd(ATH_GPIO_OUT_FUNCTION1); //87- for USB suspend
		rddata = rddata & 0xffffff00;
		rddata = rddata | ATH_GPIO_OUT_FUNCTION1_ENABLE_GPIO_4(0x0);
		ath_reg_wr(ATH_GPIO_OUT_FUNCTION1, rddata);
	} else if (AP_USB_LED_GPIO == 11) {
		rddata = ath_reg_rd(ATH_GPIO_OUT_FUNCTION2); //87- for USB suspend
		rddata = rddata & 0x00ffffff;
		rddata = rddata | ATH_GPIO_OUT_FUNCTION2_ENABLE_GPIO_11(0x0);
		ath_reg_wr(ATH_GPIO_OUT_FUNCTION2, rddata);
	}

	ath_reg_rmw_clear(ATH_GPIO_OE, (1<<AP_USB_LED_GPIO));
	ath_reg_rmw_clear(ATH_GPIO_OUT, (1<<AP_USB_LED_GPIO));
#endif
#else
#	ifdef AP_USB_LED_GPIO
	ath_gpio_config_output(AP_USB_LED_GPIO);
	ath_gpio_set_fn(AP_USB_LED_GPIO, 0);
	ath_gpio_out_val(AP_USB_LED_GPIO, USB_LED_ON);
#	endif
#endif
}

EXPORT_SYMBOL(ap_usb_led_on);

void ap_usb_led_off(void)
{
#ifdef CONFIG_MACH_AR934x
#if !defined(CONFIG_I2S) && defined(AP_USB_LED_GPIO)
	ath_reg_rmw_set(ATH_GPIO_OUT, (1<<AP_USB_LED_GPIO));
#endif
#else
#	ifdef AP_USB_LED_GPIO
	ath_gpio_out_val(AP_USB_LED_GPIO, USB_LED_OFF);
#	endif
#endif
}
EXPORT_SYMBOL(ap_usb_led_off);

void ap_ready_led_on(void)
{
#ifdef AP_READY_LED_GPIO
	ath_gpio_out_val(AP_READY_LED_GPIO, READY_LED_ON);
#endif
}
EXPORT_SYMBOL(ap_ready_led_on);

void ap_ready_led_off(void)
{
#ifdef AP_READY_LED_GPIO
	ath_gpio_out_val(AP_READY_LED_GPIO, READY_LED_OFF);
#endif
}
EXPORT_SYMBOL(ap_ready_led_off);

void ath_config_slave_mdio_gpios(void)
{
        unsigned int mask;

        /* Slave MDIO phy address setting */
        ath_reg_wr(MDIO_PHY_ADDR_ADDRESS, ATH_MDIO_PHY_ADDR);

        /* Set the Clock Divisor */
        mask = ath_reg_rd(ATH_MDIO_MAC_MII_MGMT_CFG) & ~(0xf);
        mask |= ATH_MDIO_MGMT_CFG_CLK_DIV_28;
        ath_reg_wr(ATH_MDIO_MAC_MII_MGMT_CFG, mask);

        /* Set External MDIO Multiplexing Register */
        mask = ath_reg_rd(ATH_GPIO_IN_ENABLE3) &
                      ~(GPIO_IN_ENABLE3_BOOT_EXT_MDC_MASK |
                        GPIO_IN_ENABLE3_BOOT_EXT_MDO_MASK);
        mask |= GPIO_IN_ENABLE3_BOOT_EXT_MDC_SET(ATH_MDC_GPIO_PIN) |
                GPIO_IN_ENABLE3_BOOT_EXT_MDO_SET(ATH_MDIO_GPIO_PIN);
        ath_reg_wr(ATH_GPIO_IN_ENABLE3, mask);

        /* Configure the Direction of GPIO Pins */
        ath_gpio_config_input(ATH_MDC_GPIO_PIN);
        ath_gpio_config_output(ATH_MDIO_GPIO_PIN);

        /* Configure GPIO Output function as GPIOs */
        ath_gpio_set_fn(ATH_MDIO_GPIO_PIN, ATH_MDIO_OUPUT_FUNC);
}
EXPORT_SYMBOL(ath_config_slave_mdio_gpios);

#ifdef POWER_ON_RLED_GPIO
static int power_on_finish_read(char *page, char **start, off_t off,
        int count, int *eof, void *data)
{
	return sprintf(page, "%d\n", power_on_finish);
}

static int power_on_finish_write(struct file *file, const char *buf,
        unsigned long count, void *data)
{
	u_int32_t val;

	if (sscanf(buf, "%d", &val) != 1)
		return -EINVAL;

    power_on_finish = 1;

	return count;
}

static OS_TIMER_FUNC(power_led_blink)
{
	static int power_led_status = POWER_LED_OFF, power_on_timeout = 0;

    OS_CANCEL_TIMER(&power_on_timer);

    if (power_on_finish) {
		ath_gpio_out_val(POWER_ON_GLED_GPIO, POWER_LED_ON);
    } else if (++power_on_timeout >= POWER_ON_TIMEOUT) {
        ath_gpio_out_val(POWER_ON_GLED_GPIO, POWER_LED_OFF);  
        ath_gpio_config_input(POWER_ON_GLED_GPIO);
        ath_gpio_config_output(POWER_ON_RLED_GPIO);
        ath_gpio_out_val(POWER_ON_RLED_GPIO, POWER_LED_ON);  
    } else {
		ath_gpio_out_val(POWER_ON_GLED_GPIO, power_led_status);
	    power_led_status = !power_led_status;
		OS_SET_TIMER(&power_on_timer, POWER_LED_BLINK_INTERVAL);
    }
}
#endif

static int create_simple_config_led_proc_entry(void)
{
	if (simple_config_entry != NULL) {
		printk("Already have a proc entry for /proc/simple_config!\n");
		return -ENOENT;
	}

	simple_config_entry = proc_mkdir("simple_config", NULL);
	if (!simple_config_entry)
		return -ENOENT;

	simulate_push_button_entry = create_proc_entry("push_button", 0644,
							simple_config_entry);
	if (!simulate_push_button_entry)
		return -ENOENT;

	simulate_push_button_entry->write_proc = push_button_write;
	simulate_push_button_entry->read_proc = push_button_read;

	simple_config_led_entry = create_proc_entry("simple_config_led", 0644,
							simple_config_entry);
	if (!simple_config_led_entry)
		return -ENOENT;

	simple_config_led_entry->write_proc = gpio_simple_config_led_write;
	simple_config_led_entry->read_proc = gpio_simple_config_led_read;

	/* configure gpio as outputs */
	ath_gpio_config_output(WPS_LED_GPIO);

	/* switch off the led */
	ath_gpio_out_val(WPS_LED_GPIO, WPS_LED_OFF);

#ifdef POWER_ON_RLED_GPIO
	power_on_proc_entry = create_proc_entry("power_on_finish", 0644,
							simple_config_entry);
	if (!power_on_proc_entry)
		return -ENOENT;

	power_on_proc_entry->write_proc = power_on_finish_write;
	power_on_proc_entry->read_proc = power_on_finish_read;
#endif
	return 0;
}

static int
athfr_open(struct inode *inode, struct file *file)
{
	if (MINOR(inode->i_rdev) != FACTORY_RESET_MINOR) {
		return -ENODEV;
	}

	if (ath_fr_opened) {
		return -EBUSY;
	}

	ath_fr_opened = 1;
	return nonseekable_open(inode, file);
}

static int
athfr_close(struct inode *inode, struct file *file)
{
	if (MINOR(inode->i_rdev) != FACTORY_RESET_MINOR) {
		return -ENODEV;
	}

	ath_fr_opened = 0;
	return 0;
}

static ssize_t
athfr_read(struct file *file, char *buf, size_t count, loff_t * ppos)
{
	return -ENOTSUPP;
}

static ssize_t
athfr_write(struct file *file, const char *buf, size_t count, loff_t * ppos)
{
	return -ENOTSUPP;
}

static int
athfr_ioctl(struct inode *inode, struct file *file, unsigned int cmd,
		unsigned long arg)
{
	int ret = 0;

	switch (cmd) {
	case ATH_FACTORY_RESET:
#ifndef AP_RESET_GPIO
		atomic_inc(&ath_fr_status);
#endif
		sleep_on(&ath_fr_wq);
		break;

	default:
		ret = -EINVAL;
	}

	return ret;
}

static struct file_operations athfr_fops = {
	read:	athfr_read,
	write:	athfr_write,
	ioctl:	athfr_ioctl,
	open:	athfr_open,
	release:athfr_close
};

static struct miscdevice athfr_miscdev = {
	FACTORY_RESET_MINOR,
	"Factory reset",
	&athfr_fops
};


/* 
 * By	wuzhiqin, 2013-1-30
 */
#if 1
void tl_gpio_turnon(int led_index)
{
	if (led_index < 0)
		return;

	l_gconfig[led_index].onoff = 1;
	l_gconfig[led_index].blinking_set = 0;
	l_gconfig[led_index].blink_count = 0;
	ath_gpio_out_val(l_gconfig[led_index].gpio, 0);

	return;
}

void tl_gpio_turnoff(int led_index)
{
	int i = 0;
	unsigned char flagLedOn = 0;
	
	if (led_index < 0)
		return;

	l_gconfig[led_index].onoff = 0;
	l_gconfig[led_index].blinking_set = 0;
	l_gconfig[led_index].blink_count = 0;

	#if 0 /* Modified by zjj, 20140102, for two usb ports but one usb led. */
	ath_gpio_out_val(l_gconfig[led_index].gpio, 1);
	#else
	for (i = 0; i < TL_MAX_USB_NUM; i++)
	{
		if (l_gconfig[i].onoff)
		{
			flagLedOn = 1;
			break;
		}
	}

	if (!flagLedOn)
	{
		ath_gpio_out_val(l_gconfig[led_index].gpio, 1);
	}
	#endif

	return;
}

void tl_gpio_blinking(int led_index)
{
	if (led_index < 0)
		return;

	l_gconfig[led_index].blinking_set = 1;
	l_gconfig[led_index].blink_speed = FAST_SEPPD;

	return;
}

static void led_check(unsigned long val)
{
	int i = 0;

	reset_scan();
	//TL_LEDD("led check \n\n");

	for (i = 0; i < TL_MAX_USB_NUM; i++)
	{
		if ((1 == l_gconfig[i].onoff) && (1 == l_gconfig[i].blinking_set))
		{
			if (++l_gconfig[i].blink_count >= l_gconfig[i].blink_speed)
			{
				if ((ONCE_BLINK == l_gconfig[i].blinkt) 
						|| (REPEATED_BLINK== l_gconfig[i].blinkt))
				{
					if (l_gconfig[i].blink_count == l_gconfig[i].blink_speed)
					{
						ath_gpio_out_val(l_gconfig[i].gpio, 1);
					}
					else if (l_gconfig[i].blink_count == l_gconfig[i].blink_speed + 1)
					{
						ath_gpio_out_val(l_gconfig[i].gpio, 0);

						if (ONCE_BLINK == l_gconfig[i].blinkt)
						{
							l_gconfig[i].blinking_set = 0;
						}
						l_gconfig[i].blink_count = 0;
					}
					else
					{
						printk("Error led check %d, %d, %d, %d\n", l_gconfig[i].onoff, 
							l_gconfig[i].blinking_set, l_gconfig[i].blink_count, l_gconfig[i].blink_speed);
					}
				}

			}
		}
	}
		
	mod_timer(&l_led_timer, jiffies + 10);

	return;
}
#endif

int __init ath_simple_config_init(void)
{
#ifdef CONFIG_CUS100
	u32 mask = 0;
#endif
	int req, ret;
#ifdef AP_RESET_GPIO
    int req2;
#endif
	ret = misc_register(&athfr_miscdev);

	if (ret < 0) {
		printk("*** ath misc_register failed %d *** \n", ret);
		return -1;
	}

#ifdef AP_RESET_GPIO
    ath_gpio_config_input(AP_RESET_GPIO);
    ath_gpio_config_int(AP_RESET_GPIO, INT_TYPE_LEVEL, INT_POL_ACTIVE_LOW);
    printk("%s (%s) AP_RESET_GPIO: %d\n", __FILE__, __func__, AP_RESET_GPIO);
#endif

#ifdef CONFIG_CUS100
	mask = ath_reg_rd(ATH_MISC_INT_MASK);
	ath_reg_wr(ATH_MISC_INT_MASK, mask | (1 << 2));
	ath_gpio_config_int(JUMPSTART_GPIO, INT_TYPE_LEVEL,
				INT_POL_ACTIVE_HIGH);
	ath_gpio_intr_enable(JUMPSTART_GPIO);
	ath_gpio_config_input(JUMPSTART_GPIO);
#else
	ath_gpio_config_input(JUMPSTART_GPIO);
#if defined(WPS_PUSH_BUTTON_GPIO) && WPS_PUSH_BUTTON_GPIO != 255
	ath_gpio_config_input(WPS_PUSH_BUTTON_GPIO);	// Added by Zeng Yi. 2012-10-25
#endif
#if defined(WLAN_SW_BUTTON_GPIO) && WLAN_SW_BUTTON_GPIO != 255
	ath_gpio_config_input(WLAN_SW_BUTTON_GPIO);	// Added by panxuzhou. 2012-11-30
#endif
	/* configure Jumpstart GPIO as level triggered interrupt */
/* 
 * By wuzhiqin, 3013-1-30
 */
#if 0
	ath_gpio_config_int(JUMPSTART_GPIO, INT_TYPE_LEVEL,
				INT_POL_ACTIVE_LOW);
#else
/* 
 * reason	no irq now, use poll mode in led_check
 * By	wangwenhao, 10Dec12
 */
#if 0
	ath_gpio_config_int(JUMPSTART_GPIO, INT_TYPE_EDGE,
				INT_POL_ACTIVE_LOW);
#endif
#if defined(WPS_PUSH_BUTTON_GPIO) && WPS_PUSH_BUTTON_GPIO != 255
	ath_gpio_config_int(WPS_PUSH_BUTTON_GPIO, INT_TYPE_LEVEL, INT_POL_ACTIVE_LOW);	// Added by Zeng Yi. 2012-10-25
#endif
#if defined(WLAN_SW_BUTTON_GPIO) && WLAN_SW_BUTTON_GPIO != 255
	ath_gpio_config_int(WLAN_SW_BUTTON_GPIO, INT_TYPE_LEVEL, INT_POL_ACTIVE_LOW);
	//ath_gpio_config_int(WLAN_SW_BUTTON_GPIO, INT_TYPE_EDGE, INT_POL_ACTIVE_LOW);	// Added by panxuzhou. 2012-11-30
	//ath_gpio_config_int(WLAN_SW_BUTTON_GPIO, INT_TYPE_EDGE, INT_POL_ACTIVE_HIGH);	// Added by panxuzhou. 2012-11-30
#endif	
#endif
	printk("%s (%s) JUMPSTART_GPIO: %d\n", __FILE__, __func__,
		JUMPSTART_GPIO);
#ifndef CONFIG_MACH_AR934x
	ath_reg_rmw_clear(ATH_GPIO_FUNCTIONS, (1 << 2));
	ath_reg_rmw_clear(ATH_GPIO_FUNCTIONS, (1 << 16));
	ath_reg_rmw_clear(ATH_GPIO_FUNCTIONS, (1 << 20));
#endif
#endif
#if defined(WPS_PUSH_BUTTON_GPIO) && WPS_PUSH_BUTTON_GPIO != 255
	/* Added by Zeng Yi. For WPS. 2012-10-25 */
	req = request_irq(ATH_GPIO_IRQn(WPS_PUSH_BUTTON_GPIO), wpsPushButton_intr, 0,
			"SW WPS", NULL);
	if (req != 0) {
		printk("request_irq for wpsPushButton failed (error %d)\n", req);
		//misc_deregister(&athfr_miscdev);
		ath_gpio_intr_shutdown(ATH_GPIO_IRQn(WPS_PUSH_BUTTON_GPIO));
		return -1;
	}
	/* End Added. */
#endif	
#if defined(WLAN_SW_BUTTON_GPIO) && WLAN_SW_BUTTON_GPIO != 255
	/* Added by panxuzhou. For wlan sw btn. 2012-11-30 */
	req = request_irq(ATH_GPIO_IRQn(WLAN_SW_BUTTON_GPIO), wlanSwButton_intr, 0,
			"SW wlan", NULL);
	if (req != 0) {
		printk("request_irq for wlanSwButton failed (error %d)\n", req);
		//misc_deregister(&athfr_miscdev);
		ath_gpio_intr_shutdown(ATH_GPIO_IRQn(WLAN_SW_BUTTON_GPIO));
		return -1;
	}
	/* End Added. */
#endif
/* 
 * reason	no irq now, use poll mode in led_check
 * By wuzhiqin, 3013-1-30
 */
#if 0
	req = request_irq(ATH_GPIO_IRQn(JUMPSTART_GPIO), jumpstart_irq, 0,
#ifdef AP_RESET_GPIO
			"SW JUMPSTART", NULL);
#else
			"SW JUMPSTART/FACTORY RESET", NULL);
#endif
	if (req != 0) {
		printk("request_irq for jumpstart failed (error %d)\n", req);
		misc_deregister(&athfr_miscdev);
		ath_gpio_intr_shutdown(ATH_GPIO_IRQn(JUMPSTART_GPIO));
		return -1;
	}
#endif

#ifdef AP_RESET_GPIO
    req2 = request_irq(ATH_GPIO_IRQn(AP_RESET_GPIO), ath_reset_irq, 0,
            "FACTORY RESET", NULL);
    if (req2 != 0) {
        printk("request_irq for factory reset failed (error %d)\n", req);
        misc_deregister(&athfr_miscdev);
        free_irq(req, NULL);
        return -1;
    }
#endif

#if !defined(CONFIG_I2S) && defined(AP_USB_LED_GPIO)
	ath_gpio_config_output(AP_USB_LED_GPIO);
#endif

#ifdef AP_READY_LED_GPIO
    ath_gpio_config_output(AP_READY_LED_GPIO);
    ap_ready_led_on();
#endif
	init_waitqueue_head(&ath_fr_wq);

	create_simple_config_led_proc_entry();

/* 
 * By wuzhiqin, 2013-1-30
 */
#if 1
	/* wuzhiqin, add for USB LED */
	l_gconfig[TL_LED_USB1].gpio = TL_LED_GPIO_USB1;
	l_gconfig[TL_LED_USB2].gpio = TL_LED_GPIO_USB2;

	g_usbLedTbl[0].arg = TL_LED_USB1;
	g_usbLedTbl[0].fpLetOn = tl_gpio_turnon;
	g_usbLedTbl[0].fpLetOff = tl_gpio_turnoff;
	g_usbLedTbl[0].fpLetBlink = tl_gpio_blinking;

	g_usbLedTbl[1].arg = TL_LED_USB2;
	g_usbLedTbl[1].fpLetOn = tl_gpio_turnon;
	g_usbLedTbl[1].fpLetOff = tl_gpio_turnoff;
	g_usbLedTbl[1].fpLetBlink = tl_gpio_blinking;

	/* init led check timer for led blink */
	init_timer(&l_led_timer);
	l_led_timer.expires = jiffies + (HZ * 5);
	l_led_timer.function = led_check;
	l_led_timer.data = 0x0;
	add_timer(&l_led_timer);
	/* add end */
#endif

	/*  Modified by Zeng Yi. 2012-10-23 */
	//create_simple_config_led_proc_entry();
	create_tplink_wps_proc_entry();
#if defined(WLAN_SW_BUTTON_GPIO) && WLAN_SW_BUTTON_GPIO != 255
	create_tplink_wlan_status_proc_entry();
#endif

#ifdef POWER_ON_GLED_GPIO
	printk("%s (%s) POWER_ON_GLED_GPIO: %d\n", __FILE__, __func__, POWER_ON_GLED_GPIO);
    ath_gpio_config_output(POWER_ON_GLED_GPIO);
    ath_gpio_out_val(POWER_ON_GLED_GPIO, POWER_LED_ON);
#endif

#ifdef POWER_ON_RLED_GPIO
	printk("%s (%s) POWER_ON_RLED_GPIO: %d\n", __FILE__, __func__, POWER_ON_RLED_GPIO);
    ath_gpio_config_output(POWER_ON_RLED_GPIO);
    ath_gpio_out_val(POWER_ON_RLED_GPIO, POWER_LED_OFF);
    OS_INIT_TIMER(NULL, &power_on_timer, power_led_blink, NULL);
    OS_SET_TIMER(&power_on_timer, POWER_LED_BLINK_INTERVAL);
#endif

	return 0;
}

/* add by YangTao for wifi led. 2013-10-10 */
#define TP_WLAN_LED_GPIO 12

#define TP_WLAN_LED_ON 0
#define TP_WLAN_LED_OFF 1

#define WLAN_BAND_2G 1
#define WLAN_BAND_5G 2

#if 0 /* WLAN led doesn't need blink now, yangtao, 2013-12-27 */
#define TP_LED_BLINK_NUM 4 

#define WLAN_LED_BLINK_DEFAULT 500 
#endif

#if 0 /* WLAN led doesn't need blink now, yangtao, 2013-12-27 */
static unsigned long tp_pre_jiffies = 0;
static unsigned long pkt_cnt_prev = 0;
static unsigned long pkt_cnt;
static int tp_led_stat = 0;
static int blink_index;

struct timer_list tp_wlan_led_timer;

struct tp_led_blink_type{
	unsigned int blink_slot; // ms
	unsigned int re_cal_cnt;
	unsigned int re_cal_num;
	unsigned int rate;	// pkt_num per second.
};

struct tp_led_blink_type blink_config[TP_LED_BLINK_NUM] =
{
	{
		.blink_slot = 500,
		.re_cal_cnt = 0,
		.re_cal_num = 4,
		.rate = 1,
	},
	{
		.blink_slot = 250,
		.re_cal_cnt = 0,
		.re_cal_num = 4,
		.rate = 100,
	},
	{
		.blink_slot = 100,
		.re_cal_cnt = 0,
		.re_cal_num = 10,
		.rate = 1000,
	},
	{
		.blink_slot = 50,
		.re_cal_cnt = 0,
		.re_cal_num = 20,
		.rate = 10000,
	},
};

unsigned int tp_get_diff(unsigned long pre, unsigned long rec)
{
	return (rec >= pre ? rec - pre : 0xffffffff - (pre - rec));
}

OS_TIMER_FUNC(tp_wlan_led_blink)
{
	unsigned int pkt_num = tp_get_diff(pkt_cnt_prev, pkt_cnt);
	unsigned int jiffies_cnt = tp_get_diff(tp_pre_jiffies, jiffies);
	int loop = 0;

	pkt_cnt_prev = pkt_cnt;
	tp_pre_jiffies = jiffies;
	tp_led_stat = !tp_led_stat;
	
	if (tp_led_2g_inited || tp_led_5g_inited)
	{	
		if (blink_config[blink_index].re_cal_cnt > 0)
		{
			ath_gpio_out_val(TP_WLAN_LED_GPIO, tp_led_stat);
			blink_config[blink_index].re_cal_cnt--;

			if (pkt_num < blink_config[blink_index].re_cal_cnt)
			{
				blink_config[blink_index].re_cal_cnt = pkt_num;
			}
			
			OS_SET_TIMER(&tp_wlan_led_timer, blink_config[blink_index].blink_slot);
			return;
		}

		blink_index = TP_LED_BLINK_NUM - 1;
		for (loop = 0; loop < TP_LED_BLINK_NUM - 1; loop++)
		{
			if (pkt_num * HZ < blink_config[0].rate * jiffies_cnt)
			{
				blink_index = 0;
				break;
			}
			else if( (pkt_num * HZ > blink_config[loop].rate * jiffies_cnt) && (pkt_num * 100 < blink_config[loop+1].rate * jiffies_cnt))
			{
				blink_index = loop;
				break;
			}	
		}

		blink_config[blink_index].re_cal_cnt = blink_config[blink_index].re_cal_num;
		ath_gpio_out_val(TP_WLAN_LED_GPIO, tp_led_stat);
		OS_SET_TIMER(&tp_wlan_led_timer, blink_config[blink_index].blink_slot);
	}
	else
	{
		ath_gpio_out_val(TP_WLAN_LED_GPIO, TP_WLAN_LED_OFF);
		tp_led_stat = TP_WLAN_LED_OFF;
	}
}

void tp_pkt_cnt_add()
{
	pkt_cnt++;
}
EXPORT_SYMBOL (tp_pkt_cnt_add);
#endif

void tp_wlan_led_init(unsigned int band)
{
	if ((!tp_led_2g_inited) && !(tp_led_5g_inited))
	{
#if 0 /* WLAN led doesn't need blink now, yangtao, 2013-12-27 */
		tp_pre_jiffies = jiffies;
		pkt_cnt_prev = 0;
		pkt_cnt = 0;
#endif
		ath_gpio_config_output(TP_WLAN_LED_GPIO);
		ath_gpio_out_val(TP_WLAN_LED_GPIO, TP_WLAN_LED_ON);
#if 0 /* WLAN led doesn't need blink now, yangtao, 2013-12-27 */
		tp_led_stat = TP_WLAN_LED_ON;
		
		OS_INIT_TIMER(NULL, &tp_wlan_led_timer, tp_wlan_led_blink, NULL);
		OS_SET_TIMER(&tp_wlan_led_timer, WLAN_LED_BLINK_DEFAULT);
#endif
	}
	if (band == WLAN_BAND_2G)
	{
		tp_led_2g_inited = 1;
	}
	else if (band == WLAN_BAND_5G)
	{
		tp_led_5g_inited = 1;
	}
}
EXPORT_SYMBOL (tp_wlan_led_init);

void tp_wlan_led_exit(unsigned int band)
{
	if (tp_led_2g_inited || tp_led_5g_inited)
	{	
		if ((band == WLAN_BAND_2G && !tp_led_5g_inited) || (band == WLAN_BAND_5G && !tp_led_2g_inited))
		{
#if 0 /* WLAN led doesn't need blink now, yangtao, 2013-12-27 */
			OS_CANCEL_TIMER(&tp_wlan_led_timer);
#endif
			ath_gpio_out_val(TP_WLAN_LED_GPIO,TP_WLAN_LED_OFF);
			/* turn off wps_led when wifi is off.*/
			OS_CANCEL_TIMER(&os_timer_t);
			ath_gpio_out_val(WPS_LED_GPIO, WPS_LED_OFF);
			/* reset wps status */
#define WPS_STATUS_IDLE	0
			tp_wps_state = WPS_STATUS_IDLE;
			tp_wps_state_5G = WPS_STATUS_IDLE;
#if 0 /* WLAN led doesn't need blink now, yangtao, 2013-12-27 */
			tp_led_stat = TP_WLAN_LED_OFF;
#endif
		}
	}
	if (band == WLAN_BAND_2G)
	{
		tp_led_2g_inited = 0;
	}
	else if (band == WLAN_BAND_5G)
	{
		tp_led_5g_inited = 0;
	}
}
EXPORT_SYMBOL (tp_wlan_led_exit);
/* end added */

/*
 * used late_initcall so that misc_register will succeed
 * otherwise, misc driver won't be in a initializated state
 * thereby resulting in misc_register api to fail.
 */
#if !defined(CONFIG_ATH_EMULATION)
late_initcall(ath_simple_config_init);
#endif

