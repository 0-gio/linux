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

#define CRYPTO_REG_BASE 0x00000000
#define CRYPTO_RAM_PD_CONTROL_REG (CRYPTO_REG_BASE + 0x00000108)

#define CRYPTO_RAM_PD (1 << 0)

/************************************************************************
 *                  D A T A   T Y P E S
 *************************************************************************
 */

struct ecnt_crypto_k {
	struct device *dev;
	void __iomem *base;
	int crypto_k_irq;
};

/* used in ledcetl.h */
unsigned long g_crypto_k_base;
EXPORT_SYMBOL(g_crypto_k_base);

/************************************************************************
 *                  STATIC VARIABLE DECLARATIONS
 *************************************************************************
 */
struct ecnt_crypto_k *ecnt_crypto_k = NULL;

static const struct of_device_id ecnt_crypto_k_of_id[] = {
	{ .compatible = "econet,ecnt-crypto_k" },
	{ /* sentinel */ }
};
MODULE_DEVICE_TABLE(of, ecnt_crypto_k_of_id);

/************************************************************************
 *                  E X T E R N A L   D A T A   D E C L A R A T I O N S
 *************************************************************************
 */
#if IS_ENABLED(CONFIG_TCSUPPORT_DYING_GASP)
extern void dying_gasp_handler_register(char *name, void *fn, void *context);
#endif

/************************************************************************
 *                  F U N C T I O N   D E C L A R A T I O N S
 *************************************************************************
 */
/* don't EXPORT this function. Create API for your purpose instead. */
u32 get_crypto_k_data(u32 reg)
{
	return readl(ecnt_crypto_k->base + reg);
}

/* don't EXPORT this function. Create API for your purpose instead. */
void set_crypto_k_data(u32 reg, u32 val)
{
	writel(val, ecnt_crypto_k->base + reg);
}

struct device *get_crypto_k_dev(void)
{
	if ((ecnt_crypto_k) && (ecnt_crypto_k->dev))
		return ecnt_crypto_k->dev;
	else
		return NULL;
}
EXPORT_SYMBOL(get_crypto_k_dev);

int get_crypto_k_irq(void)
{
	return ecnt_crypto_k->crypto_k_irq;
}
EXPORT_SYMBOL(get_crypto_k_irq);

__attribute__((unused)) static int ecnt_crypto_k_drv_shutdown(struct platform_device *pdev)
{
	unsigned int data = 0;
	data = get_crypto_k_data(CRYPTO_RAM_PD_CONTROL_REG);
	data |= CRYPTO_RAM_PD;
	set_crypto_k_data(CRYPTO_RAM_PD_CONTROL_REG, data);

	return 0;
}

static int ecnt_crypto_k_drv_probe(struct platform_device *pdev)
{
	struct resource *res = NULL;
	int irq = 0;

	if (!pdev->dev.of_node) {
		dev_err(&pdev->dev, "No crypto DT node found");
		return -EINVAL;
	}

	ecnt_crypto_k = devm_kzalloc(&pdev->dev, sizeof(struct ecnt_crypto_k), GFP_KERNEL);
	if (!ecnt_crypto_k)
		return -ENOMEM;

	platform_set_drvdata(pdev, ecnt_crypto_k);

	/* get crypto_k base address */
	res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
	ecnt_crypto_k->base = devm_ioremap_resource(&pdev->dev, res);
	if (IS_ERR(ecnt_crypto_k->base))
		return PTR_ERR(ecnt_crypto_k->base);
	ecnt_crypto_k->dev = &pdev->dev;
	g_crypto_k_base = (unsigned long)ecnt_crypto_k->base;

	/* get irq num */
	irq = platform_get_irq(pdev, 0);
	if (irq <= 0) {
		printk("\n get irq number failed (Keng-Chih)\n");
		return irq;
	}
	ecnt_crypto_k->crypto_k_irq = irq;

#if IS_ENABLED(CONFIG_TCSUPPORT_DYING_GASP)
	dying_gasp_handler_register("crypto", (void *)ecnt_crypto_k_drv_shutdown, 0);
#endif

	// #if 0
	printk("[crypto_k] res->name:%s\n", res->name);
	printk("[crypto_k] res->start:0x%llx ===\n", (unsigned long long)res->start);
	printk("[crypto_k] res->end:0x%llx ===\n", (unsigned long long)res->end);
	printk("[crypto_k] ecnt_crypto_k->base:0x%lx\n", (unsigned long)ecnt_crypto_k->base);
	// #endif

	return 0;
}

static int ecnt_crypto_k_drv_remove(struct platform_device *pdev)
{
	return 0;
}

/************************************************************************
 *      P L A T F O R M   D R I V E R S   D E C L A R A T I O N S
 *************************************************************************
 */

static struct platform_driver ecnt_crypto_k_driver = {
	.probe = ecnt_crypto_k_drv_probe,
	.remove = ecnt_crypto_k_drv_remove,
	.driver = {
		.name = "ecnt-crypto_k",
		.of_match_table = ecnt_crypto_k_of_id },
};

module_platform_driver(ecnt_crypto_k_driver);
MODULE_DESCRIPTION("EcoNet crypto Driver");
