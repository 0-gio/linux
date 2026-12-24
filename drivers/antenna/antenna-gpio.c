/*
 * ANTENNA driver for GPIOs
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

struct gpio_antennas_data {
	unsigned int gpio_num;
	enum of_gpio_flags gpio_flag;
	const char *label;
};
struct gpio_antennas_priv {
	struct gpio_antennas_data ext_antenna_en;
};

static ssize_t ext_antenna_en_store(struct device *dev,
    struct device_attribute *attr, const char *buf, size_t count)
{
    struct gpio_antennas_priv *antenna = dev_get_drvdata(dev);
	int value;
	
	sscanf(buf,"%d", &value);
	printk("ext_antenna_en_store ==>gpio %d value %d  buf %s \n", antenna->ext_antenna_en.gpio_num, value, buf);
	gpio_set_value(antenna->ext_antenna_en.gpio_num, value);

    return strlen(buf);
}
static DEVICE_ATTR(ext_antenna_en, 0644, NULL, ext_antenna_en_store);

static struct attribute *gpio_attrs[] = {
    &dev_attr_ext_antenna_en.attr,
    NULL
};

static struct attribute_group attr_grp = {
    .attrs = gpio_attrs,
};

static int gpio_antenna_probe(struct platform_device *pdev)
{
	struct gpio_antennas_priv *priv;
	struct device *dev = &pdev->dev;
	struct device_node *np = dev->of_node, *child;
    int ret;
	struct gpio_antennas_data* antenna;

	priv = devm_kzalloc(&pdev->dev, sizeof(struct gpio_antennas_priv),GFP_KERNEL);
			
	if (!priv)
		return -ENOMEM;
		
	for_each_available_child_of_node(np, child) {	
		antenna = &priv->ext_antenna_en;
		antenna->gpio_num = of_get_named_gpio_flags(child, "gpios",
						0, &antenna->gpio_flag);
						
		ret = of_property_read_string(child, "label", &antenna->label);
		
		if (ret) {
			dev_err(dev, "failed to read property of label\n");
			goto fail;
		}					
		
		if (gpio_is_valid(antenna->gpio_num)) {
			ret = gpio_request(antenna->gpio_num, antenna->label);
			if (ret) {
				dev_err(dev, "failed to request gpio number %d\n",
					antenna->gpio_num);
				goto fail;
			}
			
			ret = gpio_direction_output(antenna->gpio_num, 0);
			if (ret) {
				dev_err(dev, "failed to set gpio direction for output\n");
				goto fail;
			}
		}
		else{
			dev_err(dev, "gpio_is_invalid %d\n", antenna->gpio_num);
			goto fail;
		}
	}

	platform_set_drvdata(pdev, priv);
    ret = sysfs_create_group(&dev->kobj, &attr_grp);

    if (ret) {
        dev_err(dev, "failed to create sysfs files\n");
        goto fail;
    }
	 dev_err(dev, "gpio_fan_probe success\n");
	 return 0;
	 
fail:
	if (gpio_is_valid(priv->ext_antenna_en.gpio_num)) {
		gpio_free(priv->ext_antenna_en.gpio_num);
	}
    kfree(priv);
	
	return 1;
}

static int gpio_antenna_remove(struct platform_device *pdev)
{
	struct gpio_antennas_priv *priv = platform_get_drvdata(pdev);
	
	sysfs_remove_group(&pdev->dev.kobj, &attr_grp);
	
	if (gpio_is_valid(priv->ext_antenna_en.gpio_num)) {
		gpio_free(priv->ext_antenna_en.gpio_num);
	}
    kfree(priv);
    priv = NULL;
	
	return 0;
}

static const struct of_device_id of_gpio_antenna_match[] = {
	{ .compatible = "gpio-antenna", },
	{},
};

MODULE_DEVICE_TABLE(of, of_gpio_antenna_match);

static struct platform_driver gpio_antenna_driver = {
	.probe		= gpio_antenna_probe,
	.remove		= gpio_antenna_remove,
	.driver		= {
		.name	= "antenna-gpio",
		.of_match_table = of_gpio_antenna_match,
	},
};

module_platform_driver(gpio_antenna_driver);

MODULE_AUTHOR("wangxiang<wangxiang@tp-link.com.cn>");
MODULE_DESCRIPTION("GPIO ANTENNA driver");
MODULE_LICENSE("GPL");
MODULE_ALIAS("platform:antenna-gpio");
