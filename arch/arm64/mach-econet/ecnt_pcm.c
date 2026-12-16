// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */

/************************************************************************
 *                  I N C L U D E S
 *************************************************************************
 */
#include <linux/module.h>
#include <linux/types.h>
#include <linux/of_platform.h>
#include <linux/platform_device.h>
#if IS_ENABLED(CONFIG_TCSUPPORT_CPU_ARMV8_64)
#include <linux/syscalls.h>
#endif
#include <asm/io.h>
#include <modules/pcm/ecnt_pcm.h>

/************************************************************************
 *                  D E F I N E S   &   C O N S T A N T S
 *************************************************************************
 */

/************************************************************************
 *                  M A C R O S
 *************************************************************************
 */

/************************************************************************
 *                  D A T A   T Y P E S
 *************************************************************************
 */

struct ecnt_pcm_s {
	struct device *dev;
	void __iomem *base;
	phys_addr_t phys_base;
	int irq;
};

/************************************************************************
 *                  STATIC VARIABLE DECLARATIONS
 *************************************************************************
 */
struct ecnt_pcm_s *ecnt_pcm = NULL;

static const struct of_device_id ecnt_pcm_of_id[] = {
	{ .compatible = "econet,ecnt-pcm" },
	{ /* sentinel */ }
};
MODULE_DEVICE_TABLE(of, ecnt_pcm_of_id);

/************************************************************************
 *                  E X T E R N A L   D A T A   D E C L A R A T I O N S
 *************************************************************************
 */

/************************************************************************
 *                  F U N C T I O N   D E C L A R A T I O N S
 *************************************************************************
 */
u32 GET_PCM_REG(u32 reg)
{
	return readl(ecnt_pcm->base + reg);
}
EXPORT_SYMBOL(GET_PCM_REG);
void SET_PCM_REG(u32 reg, u32 val)
{
	writel(val, ecnt_pcm->base + reg);
}
EXPORT_SYMBOL(SET_PCM_REG);

/**
 */
void __iomem *get_pcm_base(phys_addr_t *phys_base)
{
	if (phys_base)
		*phys_base = ecnt_pcm->phys_base;
	return ecnt_pcm->base;
}
EXPORT_SYMBOL(get_pcm_base);

int get_pcm_irq(void)
{
	return ecnt_pcm->irq;
}
EXPORT_SYMBOL(get_pcm_irq);

struct device *get_pcm_dev(void)
{
	return ecnt_pcm->dev;
}
EXPORT_SYMBOL(get_pcm_dev);

static int ecnt_pcm_drv_probe(struct platform_device *pdev)
{
	struct resource *res = NULL;
	int irq = -1;

	if (!pdev->dev.of_node) {
		dev_err(&pdev->dev, "No pcm DT node found");
		return -EINVAL;
	}

	ecnt_pcm = devm_kzalloc(&pdev->dev, sizeof(struct ecnt_pcm_s), GFP_KERNEL);
	if (!ecnt_pcm)
		return -ENOMEM;

	platform_set_drvdata(pdev, ecnt_pcm);

	/* get pcm base address */
	res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
	ecnt_pcm->base = devm_ioremap_resource(&pdev->dev, res);
	if (IS_ERR(ecnt_pcm->base))
		return PTR_ERR(ecnt_pcm->base);

	ecnt_pcm->phys_base = res->start;
	ecnt_pcm->dev = &pdev->dev;

	irq = platform_get_irq(pdev, 0);
	if (irq <= 0)
		return irq;
	ecnt_pcm->irq = irq;

#if 0
    printk("[pcm] res->name:%s\n", res->name);
    printk("[pcm] res->start:0x%llx ===\n", res->start);
    printk("[pcm] res->end:0x%llx ===\n", res->end);
    printk("[pcm] ecnt_pcm->base:0x%lx\n", (unsigned long)ecnt_pcm->base);
#endif

	return 0;
}

static int ecnt_pcm_drv_remove(struct platform_device *pdev)
{
	return 0;
}

/************************************************************************
 *      P L A T F O R M   D R I V E R S   D E C L A R A T I O N S
 *************************************************************************
 */

static struct platform_driver ecnt_pcm_driver = {
	.probe = ecnt_pcm_drv_probe,
	.remove = ecnt_pcm_drv_remove,
	.driver = {
		.name = "ecnt-pcm",
		.of_match_table = ecnt_pcm_of_id },
};
module_platform_driver(ecnt_pcm_driver);

int ecnt_kernel_delete_file(char *path)
{
#if IS_ENABLED(CONFIG_TCSUPPORT_CPU_ARMV8_64)
	ksys_unlink(path);
#else
	sys_unlink(path);
#endif
	return 0;
}

EXPORT_SYMBOL(ecnt_kernel_delete_file);

MODULE_DESCRIPTION("EcoNet pcm Driver");
