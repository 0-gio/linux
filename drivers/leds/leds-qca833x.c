// SPDX-License-Identifier: GPL-2.0

#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/leds.h>
#include <linux/of_device.h>
#include <linux/leds-qca833x.h>

struct qca833x_led_api *qca833x_api;
struct qca833x_led *qca833x_leds_list[QCA833X_MAX_LEDS];

static void qca833x_led_set(struct led_classdev *led_cdev, enum led_brightness value)
{
	struct qca833x_led *led;
	int new_state;

	if (value)
		new_state = QCA833X_LED_STATE_ON;
	else
		new_state = QCA833X_LED_STATE_OFF;

	led = container_of(led_cdev, struct qca833x_led, cdev);
	if (qca833x_api)
		qca833x_api->led_set(led->id, new_state);
	else
		pr_debug("qca833x_api is not (yet) usable as the switch is not initiated by the vendor module\n");
}

static void qca833x_led_remove(struct device *dev)
{
	int i;

	for (i = 0; i < QCA833X_MAX_LEDS; i++) {
		if (qca833x_leds_list[i]) {
			devm_led_classdev_unregister(dev, &qca833x_leds_list[i]->cdev);
			devm_kfree(dev, qca833x_leds_list[i]);
			qca833x_leds_list[i] = NULL;
			pr_debug("led %d is freed\n", i);
		}
	}
}

static int qca833x_led_probe(struct platform_device *pdev)
{
	struct device *dev = &pdev->dev;
	struct device_node *of_node, *child_node;
	struct qca833x_led *led;
	int ret, count = 0;

	of_node = dev->of_node;
	if (!of_node) {
		dev_err(dev, "missing device tree node\n");
		return -ENODEV;
	}

	for_each_available_child_of_node(of_node, child_node) {
		if (count >= QCA833X_MAX_LEDS) {
			dev_err(dev, "Number of registered LEDs exceeds number of possible LEDs of %d\n",
				QCA833X_MAX_LEDS);
			ret = -EINVAL;
			goto out_led_remove;
		}
		led = devm_kzalloc(dev, sizeof(*led), GFP_KERNEL);
		if (!led) {
			ret = -ENOMEM;
			goto out_led_remove;
		}

		led->cdev.name = of_get_property(child_node, "label", NULL) ?: child_node->name;
		led->cdev.brightness = LED_OFF;
		led->cdev.brightness_set = qca833x_led_set;

		ret = of_property_read_s32(child_node, "led-id", &led->id);
		if (ret < 0) {
			dev_err(dev, "could not read led-id\n");
			goto out_led_id;
		}

		if (led->id < 0 || led->id >= QCA833X_MAX_LEDS) {
			dev_err(dev, "led-id %d is out of range! (0-%d)\n", led->id, QCA833X_MAX_LEDS - 1);
			ret = -EINVAL;
			goto out_led_id;
		}

		dev_info(dev, "initialized qca833x-id: %d\n", led->id);
		ret = devm_of_led_classdev_register(dev, child_node, &led->cdev);
		if (ret < 0) {
			dev_err(dev, "could not register led class device\n");
			goto out_led_id;
		}

		qca833x_leds_list[count] = led;
		count++;
	}

	return 0;

out_led_id:
	devm_kfree(dev, led);

out_led_remove:
	qca833x_led_remove(dev);
	return ret;
}

static const struct of_device_id qca833x_led_class_match[] = {
	{ .compatible = "avm,leds-qca833x" },
	{},
};
MODULE_DEVICE_TABLE(of, qca833x_led_class_match);

static struct platform_driver qca833x_led_driver = {
	.driver	= {
		.name	= "leds-qca833x",
		.of_match_table = qca833x_led_class_match,
	},
	.probe		= qca833x_led_probe,
};

/*
 * register_qca833x_led_api
 * @api: pointer to qca833x_led_api structure
 *
 * This function is called in Vendor to register a set-function for the
 * qca833x led-class device. The led-class device will call this function
 * to set the led state.
 */
int register_qca833x_api(struct qca833x_led_api *api)
{
	qca833x_api = api;
	return 0;
}
EXPORT_SYMBOL(register_qca833x_api);

/*
 * unregister_qca833x_led_api
 * @api: pointer to qca833x_led_api structure
 *
 * This function is called in Vendor to unregister a set-function for the
 * qca833x led-class device.
 */
int unregister_qca833x_api(void)
{
	qca833x_api = NULL;
	return 0;
}
EXPORT_SYMBOL(unregister_qca833x_api);

module_platform_driver(qca833x_led_driver);

MODULE_AUTHOR("Marc Reinsberg <m.reinsberg@avm.de>");
MODULE_DESCRIPTION("LEDS on QCA833X Driver");
MODULE_LICENSE("GPL");
MODULE_ALIAS("platform:qca833x-led");
