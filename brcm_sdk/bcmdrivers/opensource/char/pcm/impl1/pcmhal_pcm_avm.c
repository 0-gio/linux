// SPDX-License-Identifier: GPL-2.0-only

#include <linux/module.h>

#include <linux/of_device.h>
#include <linux/regmap.h>
#include <linux/io.h>
#if !(defined(CONFIG_BRCM_SMC_BOOT))
#include "bcm_ubus4.h"
#endif

#include "dsphal_chip.h"
#include "bcm_pcmlink_hal.h"

static int iudma_irq_number;
static void __iomem *apm_reg;
static phys_addr_t apm_phys_base;

int get_iudma_irq_number(void)
{
	return iudma_irq_number;
}
EXPORT_SYMBOL(get_iudma_irq_number);

void __iomem *get_pcm_base(phys_addr_t *phys_base)
{
	if (phys_base)
		*phys_base = apm_phys_base + APM_PCM_CTRL;

	return apm_reg + APM_PCM_CTRL;
}
EXPORT_SYMBOL(get_pcm_base);

void __iomem *get_apm_base(phys_addr_t *phys_base)
{
	if (phys_base)
		*phys_base = apm_phys_base;

	return apm_reg;
}
EXPORT_SYMBOL(get_apm_base);

void __iomem *get_iudma_base(phys_addr_t *phys_base)
{
	if (phys_base)
		*phys_base = apm_phys_base + APM_DMA_CTRL;

	return apm_reg + APM_DMA_CTRL;
}
EXPORT_SYMBOL(get_iudma_base);

static void pcm_set_endianness(void)
{
#if !(defined(CONFIG_BRCM_SMC_BOOT))
#if defined(UBUS_PORT_ID_PER)
	ubus_master_decode_cfg_set_ctrl_cd(UBUS_PORT_ID_PER, 5);
#endif
#endif
}

static struct of_device_id const bcm_pcm_match[] = {
	{ .compatible = "brcm,bcm63xx-apm-pcm" },
	{}
};
MODULE_DEVICE_TABLE(of, bcm_pcm_match);

static int bcm_pcm_probe(struct platform_device *pdev)
{
	struct resource *reg_base;
	struct device *dev = &pdev->dev;

	if (!of_match_device(bcm_pcm_match, dev)) {
		dev_err(dev, "bcm_pcm dev: Failed to match.\n");
		return -ENODEV;
	}

	iudma_irq_number = platform_get_irq(pdev, 0);
	if (iudma_irq_number < 0) {
		dev_err(dev, "Failed to get iudma_get_irq_number.\n");
		return -ENXIO;
	}

	reg_base = platform_get_resource(pdev, IORESOURCE_MEM, 0);
	if (!reg_base) {
		dev_err(dev, "Unable to get register resource.\n");
		return -ENODEV;
	}

	apm_reg = devm_ioremap_resource(&pdev->dev, reg_base);
	if (IS_ERR(apm_reg)) {
		dev_err(dev, "Failed to map the pcm resource.\n");
		return -ENXIO;
	}
	return 0;
}

static struct platform_driver bcm_pcm_driver = {
	.driver = {
		.name = "brcm,bcm63xx-apm-pcm",
		.of_match_table = bcm_pcm_match,
	},
	.probe = bcm_pcm_probe,
};

static int __init pcmhal_init(void)
{
	if(platform_driver_register(&bcm_pcm_driver))
		return -EINVAL;

	pcm_set_endianness();
	return 0;
}

static void __exit pcmhal_deinit(void)
{
}

module_init(pcmhal_init);
module_exit(pcmhal_deinit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Broadcom");
MODULE_DESCRIPTION("BRCM PCM Verification driver");
