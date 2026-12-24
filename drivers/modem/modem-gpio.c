/*
 * MODEM GPIO driver 
 *
 * Copyright (C) TP-Link Technologies inc.
 * wang xiang 
 * Copyright (C) 2020 TP-Link Technologies Inc.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 2 as
 * published by the Free Software Foundation.
 *
 */
#include <linux/module.h>
#include <linux/init.h>
#include <linux/of.h>
#include <linux/of_gpio.h>
#include <linux/platform_device.h>
#include <linux/kernel.h>
#include <linux/slab.h>
#include <linux/errno.h>
#include <linux/gpio.h>
#include <linux/sysfs.h>

#define LABEL_MODEM_RESET "modem_reset"
#define LABEL_W_DISABLE "w_disable"

struct gpio_modems_data
{
	unsigned int gpio_num;
	enum of_gpio_flags gpio_flag;
	const char *label;
};

struct gpio_modems_priv
{
	struct gpio_modems_data modem_reset;
	struct gpio_modems_data w_disable;
};

static ssize_t modem_reset_store(struct device *dev,
    struct device_attribute *attr, const char *buf, size_t count)
{
    struct gpio_modems_priv *modem = dev_get_drvdata(dev);
	int value;
	
	sscanf(buf,"%d", &value);
	printk("modem_reset_store ==>gpio %d value %d  buf %s \n", modem->modem_reset.gpio_num, value, buf);
	gpio_set_value(modem->modem_reset.gpio_num, value);

    return strlen(buf);
}
static DEVICE_ATTR(modem_reset, 0644, NULL, modem_reset_store);

static ssize_t w_disable_store(struct device *dev,
    struct device_attribute *attr, const char *buf, size_t count)
{
    struct gpio_modems_priv *modem = dev_get_drvdata(dev);
	int value;

	sscanf(buf,"%d", &value);
	printk("w_disable_store ==>gpio %d value %d  buf %s \n", modem->w_disable.gpio_num, value, buf);
	gpio_set_value(modem->w_disable.gpio_num, value);

    return strlen(buf);
}
static DEVICE_ATTR(w_disable, 0644, NULL, w_disable_store);

static struct attribute *gpio_attrs[] = {
    &dev_attr_modem_reset.attr,
	&dev_attr_w_disable.attr,
    NULL
};

static struct attribute_group attr_grp = {
    .attrs = gpio_attrs,
};

static int gpio_modem_probe(struct platform_device *pdev)
{
	struct gpio_modems_priv *priv;
	struct device *dev = &pdev->dev;
	struct device_node *np = dev->of_node, *child;
    int ret;
	struct gpio_modems_data* data;
	const char *lable;

	priv = devm_kzalloc(&pdev->dev, sizeof(struct gpio_modems_priv), GFP_KERNEL);

	if (!priv)
		return -ENOMEM;

	for_each_available_child_of_node(np, child)
	{
		ret = of_property_read_string(child, "label", &lable);
		if (ret)
		{
			dev_err(dev, "failed to read property of label\n");
			goto fail;
		}
		
		// There are smarter ways, but keep code style consistent...
		if (!strncmp(lable, LABEL_MODEM_RESET, strlen(LABEL_MODEM_RESET)))
		{
			data = &priv->modem_reset;
		}
		else if (!strncmp(lable, LABEL_W_DISABLE, strlen(LABEL_W_DISABLE)))
		{
			data = &priv->w_disable;
		}
		else
		{
			continue;
		}

		ret = of_property_read_string(child, "label", &data->label);
		if (ret)
		{
			dev_err(dev, "failed to read property of label\n");
			goto fail;
		}

		data->gpio_num = of_get_named_gpio_flags(child, "gpios", 0, &data->gpio_flag);

		if (gpio_is_valid(data->gpio_num)) 
		{
			ret = gpio_request(data->gpio_num, data->label);
			if (ret)
			{
				dev_err(dev, "failed to request gpio number %d\n", data->gpio_num);
				goto fail;
			}

			// There are smarter ways, but keep code style consistent...
			ret = gpio_direction_output(data->gpio_num, 0);
			if (ret)
			{
				dev_err(dev, "failed to set gpio direction for output\n");
				goto fail;
			}
		}
		else
		{
			dev_err(dev, "gpio_is_invalid %d\n", data->gpio_num);
			goto fail;
		}
	}

	platform_set_drvdata(pdev, priv);
    ret = sysfs_create_group(&dev->kobj, &attr_grp);

    if (ret)
	{
        dev_err(dev, "failed to create sysfs files\n");
        goto fail;
    }
	dev_err(dev, "gpio_fan_probe success\n");
	return 0;

fail:
	if (gpio_is_valid(priv->modem_reset.gpio_num))
	{
		gpio_free(priv->modem_reset.gpio_num);
	}
	if (gpio_is_valid(priv->w_disable.gpio_num))
	{
		gpio_free(priv->w_disable.gpio_num);
	}
    kfree(priv);

	return 1;
}

static int gpio_modem_remove(struct platform_device *pdev)
{
	struct gpio_modems_priv *priv = platform_get_drvdata(pdev);
	
	sysfs_remove_group(&pdev->dev.kobj, &attr_grp);
	
	if (gpio_is_valid(priv->modem_reset.gpio_num))
	{
		gpio_free(priv->modem_reset.gpio_num);
	}
	if (gpio_is_valid(priv->w_disable.gpio_num))
	{
		gpio_free(priv->w_disable.gpio_num);
	}
    kfree(priv);
    priv = NULL;
	
	return 0;
}

static const struct of_device_id of_gpio_modem_match[] = {
	{ .compatible = "gpio-modem", },
	{},
};

MODULE_DEVICE_TABLE(of, of_gpio_modem_match);

static struct platform_driver gpio_modem_driver = {
	.probe		= gpio_modem_probe,
	.remove		= gpio_modem_remove,
	.driver		= {
		.name	= "modem-gpio",
		.of_match_table = of_gpio_modem_match,
	},
};

module_platform_driver(gpio_modem_driver);

MODULE_AUTHOR("wangxiang<wangxiang@tp-link.com.cn>");
MODULE_DESCRIPTION("MODEM GPIO driver");
MODULE_LICENSE("GPL");
MODULE_ALIAS("platform:modem-gpio");
