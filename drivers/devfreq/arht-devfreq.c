// SPDX-License-Identifier: GPL-2.0
/*
 * AIROHA devfreq driver
 */

#include <linux/clk.h>
#include <linux/devfreq.h>
#include <linux/devfreq-event.h>
#include <linux/io.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/of_device.h>
#include <linux/platform_device.h>
#include <linux/pm_mode.h>
#include <linux/pm_opp.h>
#include <linux/slab.h>

#include "governor.h"

#define ARHT_DEVFREQ_720MHZ (720 * 1000000)
#define ARHT_DEVFREQ_600MHZ (600 * 1000000)
#define ARHT_DEVFREQ_540MHZ (540 * 1000000)
#define ARHT_DEVFREQ_480MHZ (480 * 1000000)
#define ARHT_DEVFREQ_400MHZ (400 * 1000000)
#define ARHT_DEVFREQ_300MHZ (300 * 1000000)
#define ARHT_DEVFREQ_270MHZ (270 * 1000000)
#define ARHT_DEVFREQ_240MHZ (240 * 1000000)
#define ARHT_DEVFREQ_200MHZ (200 * 1000000)

struct arht_devfreq {
	const char *name;
	void (*set_frequency)(unsigned long freq);
	struct device *dev;
	struct devfreq *devfreq;
	unsigned long curr_freq;
	struct mutex lock;
};

static int arht_devfreq_target(struct device *dev, unsigned long *freq,
			       u32 flags)
{
	struct arht_devfreq *arht = dev_get_drvdata(dev);
	struct dev_pm_opp *new_opp;
	unsigned long opp_rate;

	if (!arht)
		return -EINVAL;

	opp_rate = *freq;
	new_opp = devfreq_recommended_opp(dev, &opp_rate, 1);

	if (IS_ERR(new_opp)) {
		dev_err(dev, "failed to get recommended opp instance\n");
		return PTR_ERR(new_opp);
	}

	dev_pm_opp_put(new_opp);
	*freq = opp_rate;

	// Adjust the frequency with register setting
	arht->set_frequency(opp_rate);

	return 0;
}

void arht_devfreq_set_npu_frequency(unsigned long freq)
{
	switch (freq) {
	case ARHT_DEVFREQ_720MHZ:
		SET_SCU_RGS_CLK_NPU(0x400);
		break;
	case ARHT_DEVFREQ_600MHZ:
		SET_SCU_RGS_CLK_NPU(0x600);
		break;
	case ARHT_DEVFREQ_400MHZ:
		SET_SCU_RGS_CLK_NPU(0x201);
		break;
	default:
		break;
	}
}

void arht_devfreq_set_fe2x_frequency(unsigned long freq)
{
	switch (freq) {
	case ARHT_DEVFREQ_600MHZ:
		SET_SCU_RGS_CLK_FE(0x000);
		break;
	case ARHT_DEVFREQ_480MHZ:
		SET_SCU_RGS_CLK_FE(0x200);
		break;
	default:
		break;
	}
}

void arht_devfreq_set_bus_frequency(unsigned long freq)
{
	switch (freq) {
	case ARHT_DEVFREQ_300MHZ:
		SET_SCU_RGS_CLK_BUS(0x001);
		break;
	case ARHT_DEVFREQ_240MHZ:
		SET_SCU_RGS_CLK_BUS(0x201);
		break;
	default:
		break;
	}
}

void arht_devfreq_set_emi_frequency(unsigned long freq)
{
	switch (freq) {
	case ARHT_DEVFREQ_540MHZ:
		SET_SCU_RGS_CLK_EMI(0x000);
		break;
	case ARHT_DEVFREQ_400MHZ:
		SET_SCU_RGS_CLK_EMI(0x200);
		break;
	default:
		break;
	}
}

void arht_devfreq_set_soe_frequency(unsigned long freq)
{
	switch (freq) {
	case ARHT_DEVFREQ_540MHZ:
		SET_SCU_RGS_CLK_SOE(0x000);
		break;
	case ARHT_DEVFREQ_300MHZ:
		SET_SCU_RGS_CLK_SOE(0x100);
		break;
	default:
		break;
	}
}

void arht_devfreq_set_tod_frequency(unsigned long freq)
{
	switch (freq) {
	case ARHT_DEVFREQ_400MHZ:
		SET_SCU_RGS_CLK_TOD(0x000);
		break;
	case ARHT_DEVFREQ_200MHZ:
		SET_SCU_RGS_CLK_TOD(0x060);
		break;
	default:
		break;
	}
}

void arht_devfreq_set_aes_frequency(unsigned long freq)
{
	switch (freq) {
	case ARHT_DEVFREQ_400MHZ:
		SET_SCU_RGS_CLK_AES(0x000);
		break;
	case ARHT_DEVFREQ_300MHZ:
		SET_SCU_RGS_CLK_AES(0x002);
		break;
	default:
		break;
	}
}

void arht_devfreq_set_gsw2x_frequency(unsigned long freq)
{
	switch (freq) {
	case ARHT_DEVFREQ_540MHZ:
		SET_SCU_RGS_CLK_GSW(0x000);
		break;
	case ARHT_DEVFREQ_400MHZ:
		SET_SCU_RGS_CLK_GSW(0x200);
		break;
	case ARHT_DEVFREQ_270MHZ:
		SET_SCU_RGS_CLK_GSW(0x100);
		break;
	default:
		break;
	}
}

static const struct arht_devfreq npu_data = {
	.name = "npu",
	.set_frequency = arht_devfreq_set_npu_frequency,
};

static const struct arht_devfreq fe2x_data = {
	.name = "fe2x",
	.set_frequency = arht_devfreq_set_fe2x_frequency,
};

static const struct arht_devfreq bus_data = {
	.name = "bus",
	.set_frequency = arht_devfreq_set_bus_frequency,
};

static const struct arht_devfreq emi_data = {
	.name = "emi",
	.set_frequency = arht_devfreq_set_emi_frequency,
};

static const struct arht_devfreq soe_data = {
	.name = "soe",
	.set_frequency = arht_devfreq_set_soe_frequency,
};

static const struct arht_devfreq tod_data = {
	.name = "tod",
	.set_frequency = arht_devfreq_set_tod_frequency,
};

static const struct arht_devfreq aes_data = {
	.name = "aes",
	.set_frequency = arht_devfreq_set_aes_frequency,
};

static const struct arht_devfreq gsw2x_data = {
	.name = "gsw2x",
	.set_frequency = arht_devfreq_set_gsw2x_frequency,
};

static const struct of_device_id arht_devfreq_of_match[] = {
	{ .compatible = "airoha,arht-devfreq-npu", .data = &npu_data },
	{ .compatible = "airoha,arht-devfreq-fe2x", .data = &fe2x_data },
	{ .compatible = "airoha,arht-devfreq-bus", .data = &bus_data },
	{ .compatible = "airoha,arht-devfreq-emi", .data = &emi_data },
	{ .compatible = "airoha,arht-devfreq-soe", .data = &soe_data },
	{ .compatible = "airoha,arht-devfreq-tod", .data = &tod_data },
	{ .compatible = "airoha,arht-devfreq-aes", .data = &aes_data },
	{ .compatible = "airoha,arht-devfreq-gsw2x", .data = &gsw2x_data },
	{},
};

MODULE_DEVICE_TABLE(of, arht_devfreq_of_match);

static int arht_devfreq_probe(struct platform_device *pdev)
{
	const struct of_device_id *match;
	struct arht_devfreq *arht;
	struct devfreq_dev_profile *profile;
	struct devfreq_passive_data *passive_data;
	struct dev_pm_opp *opp;

	match = of_match_device(arht_devfreq_of_match, &pdev->dev);
	if (!match)
		return -ENODEV;

	arht = (struct arht_devfreq *)match->data;
	arht->dev = &pdev->dev;
	mutex_init(&arht->lock);
	platform_set_drvdata(pdev, arht);

	profile = devm_kzalloc(arht->dev, sizeof(*profile), GFP_KERNEL);
	if (!profile)
		return -ENOMEM;

	if (dev_pm_opp_of_add_table(arht->dev))
		return -EINVAL;

	opp = devfreq_recommended_opp(arht->dev, &arht->curr_freq, 0);
	if (IS_ERR(opp))
		return PTR_ERR(opp);

	arht->curr_freq = dev_pm_opp_get_freq(opp);
	dev_pm_opp_put(opp);

	passive_data = devm_kzalloc(arht->dev, sizeof(*passive_data), GFP_KERNEL);
	if (!passive_data)
		return -ENOMEM;

	passive_data->parent_type = CPUFREQ_PARENT_DEV;

	/* Initialize the struct profile and governor data for parent device */
	profile->polling_ms = 500;
	profile->target = arht_devfreq_target;

	arht->devfreq = devm_devfreq_add_device(arht->dev, profile,
						DEVFREQ_GOV_PASSIVE, passive_data);
	if (IS_ERR(arht->devfreq))
		return PTR_ERR(arht->devfreq);

	printk("AIROHA %s devfreq driver initialized\n", arht->name);
	return 0;
}

static int arht_devfreq_remove(struct platform_device *pdev)
{
	struct arht_devfreq *arht = platform_get_drvdata(pdev);

	dev_pm_opp_of_remove_table(arht->dev);
	devfreq_remove_device(arht->devfreq);

	return 0;
}

static struct platform_driver arht_devfreq_driver = {
	.probe = arht_devfreq_probe,
	.remove = arht_devfreq_remove,
	.driver = {
		.name = "arht-devfreq",
		.of_match_table = arht_devfreq_of_match,
	},
};
module_platform_driver(arht_devfreq_driver);

MODULE_ALIAS("platform:arht-devfreq");
MODULE_AUTHOR("Ray Liu <ray.liu@airoha.com>");
MODULE_DESCRIPTION("AIROHA devfreq driver");
MODULE_LICENSE("GPL v2");
