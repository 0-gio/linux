// SPDX-License-Identifier: GPL-2.0
#include <linux/device.h>
#include <linux/interrupt.h>
#include <linux/of_device.h>
#include <linux/platform_device.h>

#include <avm/enh/reboot_status.h>

static irqreturn_t avm_gpio_powermon_irqhandler(int irq, void *data)
{
	struct platform_device *pdev = (struct platform_device *) data;

	// this uses the global `struct reboot_status[]` in
	// "drivers/char/avm_new/reboot_status/reboot_status.c"
	// without locking, which could in theory cause reentrancy
	// issues if this interrupt handler is called from a cpu tasked
	// with reading or writing that struct from somewhere else.
	// it could also just plain race with another cpu doing so, which
	// could be fixed with proper locking, but that might turn this
	// interrupt handler into a locking hazard.
	avm_set_reset_status(RS_DYING_GASP);
	dev_emerg(&pdev->dev, "voltage drop detected\n");
	return IRQ_HANDLED;
}

static const struct of_device_id avm_gpio_powermon_of_match[] = {
	{ .compatible = "avm,gpio-powermonitor", },
	{},
};
MODULE_DEVICE_TABLE(of, avm_gpio_powermon_of_match);

static int __init avm_gpio_powermon_probe(struct platform_device *pdev)
{
	struct device *dev = &pdev->dev;
	const struct of_device_id *of_id;
	int res, irqline;

	of_id = of_match_device(avm_gpio_powermon_of_match, dev);
	if (!of_id)
		return -ENODEV;

	res = platform_get_irq_byname(pdev, "power-alert");
	if (res < 0) {
		dev_err(dev, "unable to locate irq line (errno = %d)\n", res);
		return res;
	}
	irqline = res;

	// don't use threaded irq here since we probably won't have much time left when it fires
	res = devm_request_irq(dev,
			       irqline,
			       avm_gpio_powermon_irqhandler,
			       IRQF_TRIGGER_FALLING,
			       "avm_gpio_powermon",
			       pdev);
	if (res < 0) {
		dev_err(dev, "unable to request irq line (errno = %d)\n", res);
		return res;
	}

	dev_info(dev, "enabled power loss monitoring via gpio (irq line %d)\n", irqline);

	return 0;
}

static struct platform_driver avm_gpio_powermon_driver = {
	.driver = {
		.name = "avm_gpio_powermon",
		.of_match_table = of_match_ptr(avm_gpio_powermon_of_match),
	},
	.probe = avm_gpio_powermon_probe,
	// no `.remove` since devres manages everything
};

module_platform_driver_probe(avm_gpio_powermon_driver, avm_gpio_powermon_probe);

MODULE_AUTHOR("Daniel Busch <d.busch@avm.de>");
MODULE_DESCRIPTION("Monitors specified GPIO pin for power loss signal");
MODULE_LICENSE("GPL");
