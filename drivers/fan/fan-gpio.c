/*
 * FAN driver for GPIOs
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

#define FAN_GPIO_NUM 3
#define FAN_GPIO_HIGH 41

struct gpio_fans_data {
	unsigned int gpio_num;
	enum of_gpio_flags gpio_flag;
	const char *label;
};
struct gpio_fans_priv {
	int num_fans;
	struct gpio_fans_data pfans[FAN_GPIO_NUM];
};

static ssize_t fan1_store(struct device *dev,
    struct device_attribute *attr, const char *buf, size_t count)
{
    struct gpio_fans_priv *fan = dev_get_drvdata(dev);
	int value;
	 sscanf(buf,"%d", &value);
//	printk("fan1_store ==>gpio %d value %d  buf %s \n", fan->pfans[0].gpio_num,value,buf);
	gpio_set_value(fan->pfans[0].gpio_num, value);

    return strlen(buf);
}
static ssize_t fan1_show(struct device *dev,
    struct device_attribute *attr, char *buf)
{
    struct gpio_fans_priv *fan = dev_get_drvdata(dev);
	int value;

	value = gpio_get_value(fan->pfans[0].gpio_num);
	printk("gpio %d  value = %d \n", fan->pfans[0].gpio_num,value);
    return 0;
}
static DEVICE_ATTR(fan1, 0644, fan1_show, fan1_store);

static ssize_t fan2_store(struct device *dev,
    struct device_attribute *attr, const char *buf, size_t count)
{
    struct gpio_fans_priv *fan = dev_get_drvdata(dev);
	int value;
	sscanf(buf,"%d", &value);
//	printk("fan1_store ==>gpio %d value %d  buf %s \n", fan->pfans[1].gpio_num,value,buf);
	gpio_set_value(fan->pfans[1].gpio_num,value);

    return strlen(buf);
}
static ssize_t fan2_show(struct device *dev,
    struct device_attribute *attr, char *buf)
{
    struct gpio_fans_priv *fan = dev_get_drvdata(dev);
	int value;

	value = gpio_get_value(fan->pfans[1].gpio_num);
	printk("gpio %d  value = %d \n", fan->pfans[1].gpio_num,value);
    return 0;
}
static DEVICE_ATTR(fan2, 0644, fan2_show, fan2_store);

static ssize_t fan3_store(struct device *dev,
    struct device_attribute *attr, const char *buf, size_t count)
{
    struct gpio_fans_priv *fan = dev_get_drvdata(dev);
	int value;
	sscanf(buf,"%d", &value);
//	printk("fan1_store ==>gpio %d value %d  buf %s \n", fan->pfans[2].gpio_num,value,buf);
	gpio_set_value(fan->pfans[2].gpio_num,value);

    return strlen(buf);
}
static ssize_t fan3_show(struct device *dev,
    struct device_attribute *attr, char *buf)
{
    struct gpio_fans_priv *fan = dev_get_drvdata(dev);
	int value;

	value = gpio_get_value(fan->pfans[2].gpio_num);
	printk("gpio %d  value = %d \n", fan->pfans[2].gpio_num,value);
    return 0;
}
static DEVICE_ATTR(fan3, 0644, fan3_show, fan3_store);

static struct attribute *gpio_attrs[] = {
    &dev_attr_fan1.attr,
    &dev_attr_fan2.attr,
    &dev_attr_fan3.attr,
    NULL
};

static struct attribute_group attr_grp = {
    .attrs = gpio_attrs,
};
/*
static inline int sizeof_gpio_fans_priv(int num_gpios)
{
	return sizeof(struct gpio_fans_priv) +
		(sizeof(struct gpio_fans_data) * num_gpios);
}
*/
static int gpio_fan_probe(struct platform_device *pdev)
{
	struct gpio_fans_priv *priv;
	struct device *dev = &pdev->dev;
	struct device_node *np = dev->of_node, *child;
    int ret;
	int index =0;
	struct gpio_fans_data* fan;

	priv = devm_kzalloc(&pdev->dev, sizeof(struct gpio_fans_priv),GFP_KERNEL);
			
	if (!priv)
		return -ENOMEM;
		
	for_each_available_child_of_node(np, child) {
		if(index >= FAN_GPIO_NUM){
			dev_err(dev, "index exceed fan gpio num \n");
			goto fail;
		}		
		fan = &priv->pfans[index];
		fan->gpio_num = of_get_named_gpio_flags(child, "gpios",
						0, &fan->gpio_flag);
						
		ret = of_property_read_string(child, "label", &fan->label);
		
		if (ret) {
			dev_err(dev, "failed to read property of label\n");
			goto fail;
		}					
		
		if (gpio_is_valid(fan->gpio_num)) {
			ret = gpio_request(fan->gpio_num, fan->label);
			if (ret) {
				dev_err(dev, "failed to request gpio number %d\n",
					fan->gpio_num);
				goto fail;
			}
			if(FAN_GPIO_HIGH == fan->gpio_num)
				ret = gpio_direction_output(fan->gpio_num, 1);
			else
				ret = gpio_direction_output(fan->gpio_num, 0);
			if (ret) {
				dev_err(dev, "failed to set gpio direction for output\n");
				goto fail;
			}
			priv->num_fans++;
			index ++;
		}
		else{
			dev_err(dev, "gpio_is_invalid %d\n",fan->gpio_num);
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

	for (index = 0; index < priv->num_fans; index++)
	{
		if (gpio_is_valid(priv->pfans[index].gpio_num)) {
			gpio_free(priv->pfans[index].gpio_num);
		}
	}
    kfree(priv);
	return 1;
}

static int gpio_fan_remove(struct platform_device *pdev)
{
	struct gpio_fans_priv *priv = platform_get_drvdata(pdev);
	int i;
	sysfs_remove_group(&pdev->dev.kobj, &attr_grp);
	for (i = 0; i < priv->num_fans; i++)
	{
		if (gpio_is_valid(priv->pfans[i].gpio_num)) {
			gpio_free(priv->pfans[i].gpio_num);
		}
    kfree(priv);
    priv = NULL;
	}
	return 0;
}

static const struct of_device_id of_gpio_fan_match[] = {
	{ .compatible = "gpio-fan", },
	{},
};

MODULE_DEVICE_TABLE(of, of_gpio_fan_match);

static struct platform_driver gpio_fan_driver = {
	.probe		= gpio_fan_probe,
	.remove		= gpio_fan_remove,
	.driver		= {
		.name	= "fan-gpio",
		.of_match_table = of_gpio_fan_match,
	},
};

module_platform_driver(gpio_fan_driver);

MODULE_AUTHOR("wangxiang<wangxiang@tp-link.com.cn>");
MODULE_DESCRIPTION("GPIO FAN driver");
MODULE_LICENSE("GPL");
MODULE_ALIAS("platform:fan-gpio");
