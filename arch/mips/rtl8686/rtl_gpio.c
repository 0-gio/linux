#include <linux/module.h>
#include <linux/moduleparam.h>
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/seq_file.h>
#include <linux/proc_fs.h>
#include <linux/gpio.h>
#include <linux/gpio/consumer.h>
#include <asm/uaccess.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("SD5 Realtek");

struct rtk_gpio_data {
	struct timer_list reset_timer;
	struct gpio_desc *gpio_reset;
	int gpio_reset_pin;
};

static int power_flag;
static char internet_flag='0';
static char internet_flag_state='0';
static int default_flag;
static int reboot_flag;
static int power_pin = -1;
static int internet_pin = -1;
static struct rtk_gpio_data reset_data;

static ssize_t proc_led_power_write(struct file *file, const char __user *ubuf, size_t count, loff_t *ppos)
{
	char buf[16];
	int tmp;
	struct gpio_desc *desc = gpio_to_desc(power_pin);

	if (count > (sizeof(buf)-1))
		return -EFAULT;
	if(copy_from_user(buf, ubuf, count))
		return -EFAULT;

	tmp = simple_strtol(buf, NULL, 0);
	switch (tmp) {
	case 0:
		gpiod_set_value(desc, 1);
		break;
	case 2:
		gpiod_set_value(desc, 0);
		break;
	}
	//printk("%s(%d): buf=%s(%d) tmp=%d\n",__func__,__LINE__,buf,count,tmp);
	power_flag = tmp;
	return count;
}

static int proc_led_power_show(struct seq_file *m, void *v)
{
    seq_printf(m, "%d\n", power_flag);
    return 0;
}

static int proc_led_power_open(struct inode *inode, struct file *file)
{
	return single_open(file, proc_led_power_show, NULL);
}

static struct proc_ops power_led_ops =
{
	.proc_open    = proc_led_power_open,
	.proc_read    = seq_read,
	.proc_lseek   = seq_lseek,
	.proc_release = single_release,
	.proc_write   = proc_led_power_write,
};

static void tr068_internet_led(char state) {

	struct gpio_desc *desc = gpio_to_desc(internet_pin);

#ifdef CONFIG_APOLLO_MP_TEST
	if (led_test_start)
		return;
#endif
	switch(state) {
	case '0':
		gpiod_set_value(desc, 0);
		//led_off(LED_INTERNET_GREEN);
		//led_off(LED_INTERNET_RED);
		break;
	case '1':
		gpiod_set_value(desc, 1);
		//led_on(LED_INTERNET_GREEN);
		//led_off(LED_INTERNET_RED);
		break;
	case '2':
		gpiod_set_value(desc, 0);
		//led_off(LED_INTERNET_GREEN);
		//led_on(LED_INTERNET_RED);
		break;
	default:
		return;
	}

	internet_flag = state;
}

static ssize_t proc_led_internet_write(struct file *file, const char __user *ubuf, size_t count, loff_t *ppos)
{
	char input;

	if(copy_from_user(&input, ubuf, 1))
		return -EFAULT;

	if(input == 'r') // restore
	{
		internet_flag_state = '0';
		tr068_internet_led(internet_flag);
	} else if (input == 'o') // off
	{
		internet_flag_state = '1';
		tr068_internet_led(0);
	} else
	{
		if(internet_flag_state == '0')
			tr068_internet_led(input);
		else
			internet_flag = input;
	}

	//printk("%s(%d): buf=%c(%d)\n",__func__,__LINE__,input,count);

	return count;
}

static int proc_led_internet_show(struct seq_file *m, void *v)
{
    seq_printf(m, "%d\n", power_flag);
    return 0;
}

static int proc_led_internet_open(struct inode *inode, struct file *file)
{
	return single_open(file, proc_led_internet_show, NULL);
}

static struct proc_ops internet_led_ops =
{
	.proc_open    = proc_led_internet_open,
	.proc_read    = seq_read,
	.proc_lseek   = seq_lseek,
	.proc_release = single_release,
	.proc_write   = proc_led_internet_write,
};

static ssize_t proc_simple_write(struct file *file, const char __user *ubuf, size_t count, loff_t *ppos)
{
	struct seq_file *seq = file->private_data;
	int *priv_data = seq->private;
	char buf[8];

	if (count > (sizeof(buf)-1))
		return -EFAULT;
	if(copy_from_user(buf, ubuf, count))
		return -EFAULT;

	*priv_data = simple_strtol(buf, NULL, 0);

	return count;
}

static int proc_simple_show(struct seq_file *m, void *v)
{
	int *priv = m->private;
    seq_printf(m, "%d\n", *priv);
    return 0;
}

static int proc_simple_open(struct inode *inode, struct file *file)
{
	return single_open(file, proc_simple_show, PDE_DATA(inode));
}

static struct proc_ops simple_ops =
{
	.proc_open    = proc_simple_open,
	.proc_read    = seq_read,
	.proc_lseek   = seq_lseek,
	.proc_release = single_release,
	.proc_write   = proc_simple_write,
};

#define PROBE_NULL	0
#define PROBE_ACTIVE	1
#define PROBE_RESET	2
#define PROBE_RELOAD	3

static void pb_reset_event(int event)
{
	static int pb_state = PROBE_NULL;
	static unsigned int pb_counter = 0;

	switch(pb_state) {
	case PROBE_NULL:
		if (event) {
			pb_state = PROBE_ACTIVE;
			pb_counter++;
		}
		break;
	case PROBE_ACTIVE:
		if (event) {
			pb_counter++;
		} else {
#ifdef CONFIG_APOLLO_MP_TEST
			if (led_test_start)
			{
				if(pb_counter >= 1)
				{
					default_flag=1;
			        printk("led test: Set default_flag = '1'\n");
				}
			}
			else if (pb_counter < 2)
#else
			if (pb_counter < 2)
#endif
			{
				printk("Push Button do nothing.\n");
			}
			else if (pb_counter >= 5)
			{
				//reload default
				default_flag=1;
				printk("Set default_flag = '1'\n");
			}
			else//2<=probe_counter<5
			{
				reboot_flag=1;
				printk("Set reboot_flag = '1'\n");
			}

			pb_state = PROBE_NULL;
			pb_counter = 0;
		}
		break;
	}
}

static void reset_timeout(struct timer_list *t) {
	struct rtk_gpio_data *d = from_timer(d, t, reset_timer);
	int v;

	v = gpiod_get_value(d->gpio_reset);
	pb_reset_event(v);
	mod_timer(t, jiffies+HZ);
}

__weak int plat_get_gpio(const char *name, unsigned int *gpio, unsigned long *flags) {
	return -1;
}

static int rtk_gpio_init(void)
{
	unsigned int gpio_pin;
	unsigned long gpio_flags;
	int res;
	printk("Realtek GPIO Driver for Flash Reload Default\n");
	if (plat_get_gpio("led:power:green", &gpio_pin, &gpio_flags)==0) {
		res = gpio_request_one(gpio_pin, gpio_flags, "led:power:green");
		if (res==0) {
			power_pin = gpio_pin;
			proc_create("power_flag", 0644, NULL, &power_led_ops);
		} else {
			printk("Failed to get GPIO%d, err=%d\n", gpio_pin, res);
		}
	}

	if (plat_get_gpio("led:internet:green", &gpio_pin, &gpio_flags)==0) {
		res = gpio_request_one(gpio_pin, gpio_flags, "led:internet:green");
		if (res==0) {
			internet_pin = gpio_pin;
			proc_create("internet_flag", 0644, NULL, &internet_led_ops);
		} else {
			printk("Failed to get GPIO%d, err=%d\n", gpio_pin, res);
		}
	}

	if (plat_get_gpio("button:reset", &gpio_pin, &gpio_flags)==0) {
		res = gpio_request_one(gpio_pin, gpio_flags, "button:reset");
		if (res==0) {
			proc_create_data("load_default", 0644, NULL, &simple_ops, &default_flag);
			proc_create_data("load_reboot", 0644, NULL, &simple_ops, &reboot_flag);
			reset_data.gpio_reset = gpio_to_desc(gpio_pin);
			reset_data.gpio_reset_pin = gpio_pin;
			timer_setup(&reset_data.reset_timer, reset_timeout, 0);
			mod_timer(&reset_data.reset_timer, jiffies+HZ);
		} else {
			printk("Failed to get GPIO%d, err=%d\n", gpio_pin, res);
		}
	}
	return 0;
}

static void rtk_gpio_exit(void)
{
	remove_proc_entry("power_flag", NULL);
	remove_proc_entry("load_default", NULL);
	remove_proc_entry("load_reboot", NULL);
	if (reset_data.gpio_reset) {
		del_timer_sync(&reset_data.reset_timer);
		gpio_free(reset_data.gpio_reset_pin);
	}
}

late_initcall(rtk_gpio_init);
__exitcall(rtk_gpio_exit);
