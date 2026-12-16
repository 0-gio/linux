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

#include <asm/io.h>

/************************************************************************
 *                  D E F I N E S   &   C O N S T A N T S
 *************************************************************************
 */

/************************************************************************
 *                  M A C R O S
 *************************************************************************
 */
#define IPSEC_BASE_OFFSET 0x0000

/************************************************************************
 *                  D A T A   T Y P E S
 *************************************************************************
 */
struct ecnt_ipsec_str {
	struct device *dev;
	void __iomem *ipsec_base;
	unsigned int ipsec_irq;
};

/************************************************************************
 *                  STATIC VARIABLE DECLARATIONS
 *************************************************************************
 */
struct ecnt_ipsec_str *ecnt_ipsec = NULL;

static const struct of_device_id ecnt_ipsec_of_id[] = {
	{ .compatible = "econet,ecnt-ipsec" },
	{ /* sentinel */ }
};
MODULE_DEVICE_TABLE(of, ecnt_ipsec_of_id);

/************************************************************************
 *                  E X T E R N A L   D A T A   D E C L A R A T I O N S
 *************************************************************************
 */

/************************************************************************
 *                  F U N C T I O N   D E C L A R A T I O N S
 *************************************************************************
 */
/*****************************************************************
 ****  N P    S C U    a c c e s s ********************************
 ******************************************************************/
unsigned int get_ipsec_data(unsigned int reg)
{
	reg = reg - IPSEC_BASE_OFFSET;
	return readl(ecnt_ipsec->ipsec_base + reg);
}
EXPORT_SYMBOL(get_ipsec_data);

void set_ipsec_data(unsigned int reg, unsigned int val)
{
	reg = reg - IPSEC_BASE_OFFSET;
	writel(val, ecnt_ipsec->ipsec_base + reg);
}
EXPORT_SYMBOL(set_ipsec_data);

int get_ipsec_irq(void)
{
	return ecnt_ipsec->ipsec_irq;
}
EXPORT_SYMBOL(get_ipsec_irq);

struct device *get_ipsec_dev(void)
{
	if ((ecnt_ipsec) && (ecnt_ipsec->dev))
		return ecnt_ipsec->dev;
	else
		return NULL;
}
EXPORT_SYMBOL(get_ipsec_dev);

static int ecnt_ipsec_drv_probe(struct platform_device *pdev)
{
	struct resource *res = NULL;
	int irq_idx = 0;
	int irq = -1;

	if (!pdev->dev.of_node) {
		dev_err(&pdev->dev, "No ipsec DT node found");
		return -EINVAL;
	}

	ecnt_ipsec = devm_kzalloc(&pdev->dev, sizeof(struct ecnt_ipsec_str), GFP_KERNEL);
	if (!ecnt_ipsec)
		return -ENOMEM;

	platform_set_drvdata(pdev, ecnt_ipsec);

	/* get IPSec base address */
	res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
	ecnt_ipsec->ipsec_base = devm_ioremap_resource(&pdev->dev, res);
	if (IS_ERR(ecnt_ipsec->ipsec_base))
		return PTR_ERR(ecnt_ipsec->ipsec_base);

	ecnt_ipsec->dev = &pdev->dev;

	/* get irq num */
	irq = platform_get_irq(pdev, irq_idx);
	if (irq <= 0)
		return irq;

	ecnt_ipsec->ipsec_irq = irq;
	printk("irq-%d: %d ", irq_idx, irq);

	return 0;
}

static int ecnt_ipsec_drv_remove(struct platform_device *pdev)
{
	return 0;
}

/************************************************************************
 *      P L A T F O R M   D R I V E R S   D E C L A R A T I O N S
 *************************************************************************
 */
static struct platform_driver ecnt_ipsec_driver = {
	.probe = ecnt_ipsec_drv_probe,
	.remove = ecnt_ipsec_drv_remove,
	.driver = {
		.name = "ecnt-ipsec",
		.of_match_table = ecnt_ipsec_of_id },
};
module_platform_driver(ecnt_ipsec_driver);

MODULE_DESCRIPTION("EcoNet IPSec Driver");
