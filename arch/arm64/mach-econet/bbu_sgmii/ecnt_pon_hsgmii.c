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
#include <linux/interrupt.h>

#include <asm/io.h>
#include <ecnt_event_global/ecnt_event_system.h>
/************************************************************************
 *                  D E F I N E S   &   C O N S T A N T S
 *************************************************************************
 */

/************************************************************************
 *                  M A C R O S
 *************************************************************************
 */
#define PON_PCS1_BASE_OFFSET 0x100
#define PON_INT_EN 0x5f0
#define PON_INT_STA_CLR 0x5f4
#define PON_INT_STA 0x5f8

/************************************************************************
 *                  D A T A   T Y P E S
 *************************************************************************
 */
struct ecnt_hsgmii {
	struct device *dev;
	void __iomem *pcs1_base;
	void __iomem *pcs2_base;
	void __iomem *an_base;
	void __iomem *ra_base;
	int irq;
};

/************************************************************************
 *                  STATIC VARIABLE DECLARATIONS
 *************************************************************************
 */
struct ecnt_hsgmii *ecnt_pon_hsgmii = NULL;

static const struct of_device_id ecnt_pon_hsgmii_of_id[] = {
	{ .compatible = "econet,ecnt-pon_hsgmii" },
	{ /* sentinel */ }
};
MODULE_DEVICE_TABLE(of, ecnt_pon_hsgmii_of_id);
/************************************************************************
 *                  E X T E R N A L   D A T A   D E C L A R A T I O N S
 *************************************************************************
 */

/************************************************************************
 *                  F U N C T I O N   D E C L A R A T I O N S
 *************************************************************************
 */
static void sgmii_init(void);
extern void SET_SSR3(u32 val);
extern u32 GET_SSR3(void);
extern u32 get_chip_scu_data(u32 reg);
extern void set_chip_scu_data(u32 reg, u32 val);
extern void sgmii_ver(void);

/*****************************************************************
 ****  N P    S C U    a c c e s s ********************************
 ******************************************************************/

u32 get_pon_pcs1_data(u32 reg)
{
	return readl(ecnt_pon_hsgmii->pcs1_base + (reg - PON_PCS1_BASE_OFFSET));
}

void set_pon_pcs1_data(u32 reg, u32 val)
{
	writel(val, (ecnt_pon_hsgmii->pcs1_base + (reg - PON_PCS1_BASE_OFFSET)));
}

u32 get_pon_pcs2_data(u32 reg)
{
	return readl(ecnt_pon_hsgmii->pcs2_base + reg);
}
EXPORT_SYMBOL(get_pon_pcs2_data);

void set_pon_an_data(u32 reg, u32 val)
{
	writel(val, ecnt_pon_hsgmii->an_base + reg);
}
EXPORT_SYMBOL(set_pon_an_data);

u32 get_pon_an_data(u32 reg)
{
	return readl(ecnt_pon_hsgmii->an_base + reg);
}
EXPORT_SYMBOL(get_pon_an_data);

u32 get_pon_ra_data(u32 reg)
{
	return readl(ecnt_pon_hsgmii->ra_base + reg);
}

/* APIs */
static void sgmii_init(void)
{
	printk("sgmii: pon_sgmii_init\n");

	int serdes_ret;
#if IS_ENABLED(CONFIG_TCSUPPORT_CPU_EN7581)
	/* ToDO */
#else
	serdes_ret = get_serdes_interface_sel(ECNT_EVENT_PON_HSGMII);
#endif
	u32 val_default = 0;
	if (serdes_ret == ECNT_EVENT_SERDES_PON_HSGMII) {
		printk("enable!\n");
		val_default = GET_SSR3();
		SET_SSR3((val_default & 0xFFFF9FFF) | 0x00004000);
#if 0
		val_default = get_chip_scu_data(0x1e4);
		set_chip_scu_data(0x1e4, val_default | 0x4000);
		val_default = get_chip_scu_data(0x1e8);
		set_chip_scu_data(0x1e8, val_default & 0x20000);
#endif
	} else if (serdes_ret == ECNT_EVENT_SERDES_PON_PON) {
		printk("close!\n");
		// val_default = GET_SSR3();
		// SET_SSR3(val_default | SSR3_mask_dis);

		val_default = get_chip_scu_data(0x1e4);
		set_chip_scu_data(0x1e4, val_default & 0xFFFFBFFF);
		val_default = get_chip_scu_data(0x1e8);
		set_chip_scu_data(0x1e8, val_default & 0xFFFDFFFF);

	} else {
		printk("ret error!\n");
	}

	printk("sgmii: sgmii_serdes_sel: exit!\n");
}

static void pon_hsgmii_int_init(void)
{
	// enable lof & phyrdy int
	set_pon_pcs1_data(PON_INT_EN, 0x22);
}

static irqreturn_t pon_hsgmii_interrupt(int irq, void *dev_id)
{
	u32 pcs1_int_sts = 0;

	/* read to clear interrupt */
	pcs1_int_sts = get_pon_pcs1_data(PON_INT_STA);
	set_pon_pcs1_data(PON_INT_STA_CLR, 0x3ff);

	printk("pon hsgmii interrupt status=0x%x\n", pcs1_int_sts);

	return IRQ_HANDLED;
}

static int ecnt_pon_hsgmii_drv_probe(struct platform_device *pdev)
{
	struct resource *res = NULL;
	int ret = 0;
	sgmii_ver();
	if (!pdev->dev.of_node) {
		dev_err(&pdev->dev, "No pon_hsgmii DT node found");
		return -EINVAL;
	}

	ecnt_pon_hsgmii = devm_kzalloc(&pdev->dev, sizeof(struct ecnt_hsgmii), GFP_KERNEL);
	if (!ecnt_pon_hsgmii)
		return -ENOMEM;

	platform_set_drvdata(pdev, ecnt_pon_hsgmii);

	/* get pcs1 base address */
	res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
	ecnt_pon_hsgmii->pcs1_base = devm_ioremap_resource(&pdev->dev, res);
	if (IS_ERR(ecnt_pon_hsgmii->pcs1_base))
		return PTR_ERR(ecnt_pon_hsgmii->pcs1_base);

	/* get pcs2 base address */
	res = platform_get_resource(pdev, IORESOURCE_MEM, 1);
	ecnt_pon_hsgmii->pcs2_base = devm_ioremap_resource(&pdev->dev, res);
	if (IS_ERR(ecnt_pon_hsgmii->pcs2_base))
		return PTR_ERR(ecnt_pon_hsgmii->pcs2_base);

	/* get AN base address */
	res = platform_get_resource(pdev, IORESOURCE_MEM, 2);
	ecnt_pon_hsgmii->an_base = devm_ioremap_resource(&pdev->dev, res);
	if (IS_ERR(ecnt_pon_hsgmii->an_base))
		return PTR_ERR(ecnt_pon_hsgmii->an_base);

	/* get RA base address */
	res = platform_get_resource(pdev, IORESOURCE_MEM, 3);
	ecnt_pon_hsgmii->ra_base = devm_ioremap_resource(&pdev->dev, res);
	if (IS_ERR(ecnt_pon_hsgmii->ra_base))
		return PTR_ERR(ecnt_pon_hsgmii->ra_base);

	ecnt_pon_hsgmii->dev = &pdev->dev;

	/* get irq num */
	ecnt_pon_hsgmii->irq = platform_get_irq(pdev, 0);
	if (ecnt_pon_hsgmii->irq <= 0) {
		printk("\n get pon hsgmii irq number failed\n");
		return ecnt_pon_hsgmii->irq;
	}

	sgmii_init();
	// pon_hsgmii_int_init();

	/* request irq */
	/*ret = request_irq(ecnt_pon_hsgmii->irq, pon_hsgmii_interrupt, 0, "PonHsgmiiInt", ecnt_pon_hsgmii->dev);
	if(ret) {
		printk("\n request_irq() (irq number: %d) failed (ret: %d)\n", ecnt_pon_hsgmii->irq, ret);
		return (ret);
	}
    */
	return 0;
}
static int ecnt_pon_hsgmii_drv_remove(struct platform_device *pdev)
{
	return 0;
}

/************************************************************************
 *      P L A T F O R M   D R I V E R S   D E C L A R A T I O N S
 *************************************************************************
 */
static struct platform_driver ecnt_pon_hsgmii_driver = {
	.probe = ecnt_pon_hsgmii_drv_probe,
	.remove = ecnt_pon_hsgmii_drv_remove,
	.driver = {
		.name = "ecnt-pon_hsgmii",
		.of_match_table = ecnt_pon_hsgmii_of_id },
};
module_platform_driver(ecnt_pon_hsgmii_driver);

MODULE_DESCRIPTION("EcoNet pon HSGMII Driver");
