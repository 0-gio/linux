// SPDX-License-Identifier: GPL-2.0

#include <linux/of.h>
#include <linux/wait.h>
#include <linux/mutex.h>
#include <linux/sysfs.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/device.h>
#include <linux/kobject.h>
#include <linux/platform_device.h>
#include <linux/pinctrl/consumer.h>
#include <linux/avm_uart1_switch.h>

static const char *const modes[] = {
	AVM_UART1_MODE_GPIO, AVM_UART1_MODE_UART, AVM_UART1_MODE_PON1,
	AVM_UART1_MODE_VCODEC, AVM_UART1_MODE_TEP, AVM_UART1_MODE_QOS,
	AVM_UART1_MODE_PON0, AVM_UART1_MODE_GPHY
};

static struct device *device;

static const char *sysfs_set_mode;
static const char *kernel_set_mode;

static DECLARE_WAIT_QUEUE_HEAD(kernel_waitq);

static const char *check_mode(const char *mode, size_t len)
{
	size_t i;

	for (i = 0; i < ARRAY_SIZE(modes); i++) {
		if (!strncmp(modes[i], mode, len))
			return modes[i];
	}

	return NULL;
}

static int __set_mode(const struct device *dev, const char *mode)
{
	struct pinctrl_state *state;

	state = pinctrl_lookup_state(dev->pins->p, mode);
	if (IS_ERR(state))
		return PTR_ERR(state);

	return pinctrl_select_state(dev->pins->p, state);
}

static int check_kernel_set_mode(bool is_kernel, bool wait)
{
	if (!kernel_set_mode)
		return 0;

	dev_dbg(device, "claimed by kernel user\n");

	if (!is_kernel || !wait)
		return -EBUSY;

	wait_event_cmd(kernel_waitq, !kernel_set_mode,
		       mutex_unlock(&device->mutex),
		       mutex_lock(&device->mutex));

	return 0;
}

static int set_mode(const char *mode, size_t len, bool is_kernel, bool wait)
{
	const char *checked;
	int ret;

	if (!device) {
		pr_err("%s: No uart device registered! Probe failed?\n",
		       __func__);
		return -ENODEV;
	}

	checked = check_mode(mode, len);
	if (!checked) {
		dev_dbg(device, "unknown mode: %s\n", mode);
		return -EINVAL;
	}

	mutex_lock(&device->mutex);

	ret = check_kernel_set_mode(is_kernel, wait);
	if (ret)
		goto unlock;

	ret = __set_mode(device, (char *)checked);
	if (ret < 0) {
		dev_dbg(device, "cannot set mode: %d\n", ret);
		goto unlock;
	}

	if (is_kernel)
		kernel_set_mode = checked;
	else
		sysfs_set_mode = checked;

unlock:
	mutex_unlock(&device->mutex);

	return ret;
}

int avm_uart1_claim(const char *mode)
{
	return set_mode(mode, strlen(mode), true, true);
}
EXPORT_SYMBOL(avm_uart1_claim);

int avm_uart1_try_claim(const char *mode)
{
	return set_mode(mode, strlen(mode), true, false);
}
EXPORT_SYMBOL(avm_uart1_try_claim);

void avm_uart1_release(void)
{
	if (!device)
		return;

	mutex_lock(&device->mutex);
	if (!kernel_set_mode)
		goto unlock;

	__set_mode(device, sysfs_set_mode);

	kernel_set_mode = NULL;
	wake_up(&kernel_waitq);

unlock:
	mutex_unlock(&device->mutex);
}
EXPORT_SYMBOL(avm_uart1_release);

static ssize_t mode_show(struct device *dev,
			 struct device_attribute *attr __always_unused,
			 char *buf)
{
	size_t i, avail = PAGE_SIZE;
	char *next = buf;
	int ret;

	if (!device) {
		buf[0] = '\0';
		return -ENODEV;
	}

	for (i = 0; i < ARRAY_SIZE(modes); i++) {
		const char *format;

		if (modes[i] == kernel_set_mode)
			format = "[%s]%s";
		else if (modes[i] == sysfs_set_mode && !kernel_set_mode)
			format = "[%s]%s";
		else
			format = "%s%s";

		ret = snprintf(next, avail, format, modes[i],
			       i < ARRAY_SIZE(modes) - 1 ? " " : "\n");

		if (ret < 0) {
			buf[0] = '\0';
			return ret;
		}

		avail -= ret;
		next += ret;
	}

	return next - buf;
}

static ssize_t mode_store(struct device *dev,
			  struct device_attribute *attr __always_unused,
			  const char *buf,
			  size_t count)
{
	size_t len = count;
	int ret;

	if (buf[count - 1] == '\n')
		len -= 1;

	ret = set_mode(buf, len, false, false);

	return ret ? : count;
}

static DEVICE_ATTR_RW(mode);

static int uart1_switch_probe(struct platform_device *pdev)
{
	const char *of_default, *initial;
	int ret;

	if (!pdev->dev.pins) {
		dev_err(&pdev->dev, "no pinctrl available\n");
		return -ENODEV;
	}

	ret = of_property_read_string(pdev->dev.of_node, "default",
				      &of_default);
	if (ret < 0)
		return ret;

	initial = check_mode(of_default, strlen(of_default));
	if (!initial)
		return -EINVAL;

	ret = __set_mode(&pdev->dev, initial);
	if (ret < 0)
		return ret;
	sysfs_set_mode = initial;

	ret = sysfs_create_file(&pdev->dev.kobj, &dev_attr_mode.attr);
	if (ret)
		return ret;

	ret = sysfs_create_link(kernel_kobj, &pdev->dev.kobj, "uart1_switch");
	if (ret) {
		sysfs_remove_file(&pdev->dev.kobj, &dev_attr_mode.attr);
		return ret;
	}

	device = &pdev->dev;
	return 0;
}

static int uart1_switch_remove(struct platform_device *pdev)
{
	sysfs_delete_link(kernel_kobj, &pdev->dev.kobj, "uart1_switch");
	sysfs_remove_file(&pdev->dev.kobj, &dev_attr_mode.attr);

	device = NULL;
	return 0;
}

static const struct of_device_id uart1_switch_match[] = {
	{ .compatible = "avm,uart1_switch" },
	{ },
};
MODULE_DEVICE_TABLE(of, uart1_switch_match);

static struct platform_driver uart1_switch_driver = {
	.probe		= uart1_switch_probe,
	.remove		= uart1_switch_remove,
	.driver		= {
		.name			= "uart1_switch",
		.of_match_table		= uart1_switch_match,
		.owner = THIS_MODULE,
	},
};

module_platform_driver(uart1_switch_driver);

MODULE_DESCRIPTION("Switch between modes on UART1 using pinctrl");
MODULE_AUTHOR("Henrik Claßen <h.classen@avm.de>");
MODULE_LICENSE("GPL");
