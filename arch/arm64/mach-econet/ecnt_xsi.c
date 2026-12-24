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
#if IS_ENABLED(CONFIG_TCSUPPORT_CPU_AN7583)
#define CR_HSGMII_AE_PHY_BASE (0x1fa08000)
#define CR_HSGMII_AE_PHY_RANGE (0x6E0)
#elif IS_ENABLED(CONFIG_TCSUPPORT_CPU_EN7581) || IS_ENABLED(CONFIG_TCSUPPORT_CPU_AN7552)
#define CR_HSGMII_AE_PHY_BASE (0x1fa08000)
#define CR_HSGMII_AE_PHY_RANGE (0x300)
#elif IS_ENABLED(CONFIG_TCSUPPORT_CPU_EN7523)
#define CR_HSGMII_AE_PHY_BASE (0x1fa60000)
#define CR_HSGMII_AE_PHY_RANGE (0x300)
#endif
#if IS_ENABLED(CONFIG_TCSUPPORT_CPU_AN7583)
#define CR_HSGMII_ETH_PHY_BASE (0x1fa09000)
#define CR_HSGMII_ETH_PHY_RANGE (0x6E0)
#elif IS_ENABLED(CONFIG_TCSUPPORT_CPU_EN7581) || IS_ENABLED(CONFIG_TCSUPPORT_CPU_AN7552)
#define CR_HSGMII_ETH_PHY_BASE (0x1fa09000)
#define CR_HSGMII_ETH_PHY_RANGE (0x300)
#elif IS_ENABLED(CONFIG_TCSUPPORT_CPU_EN7523)
#define CR_HSGMII_ETH_PHY_BASE (0)
#define CR_HSGMII_ETH_PHY_RANGE (0)
#endif
#if IS_ENABLED(CONFIG_TCSUPPORT_CPU_AN7583)
#define CR_HSGMII_USB_PHY_BASE (0x1fa05000)
#define CR_HSGMII_USB_PHY_RANGE (0x6E0)
#elif IS_ENABLED(CONFIG_TCSUPPORT_CPU_EN7581) || IS_ENABLED(CONFIG_TCSUPPORT_CPU_AN7552)
#define CR_HSGMII_USB_PHY_BASE (0x1fa07000)
#define CR_HSGMII_USB_PHY_RANGE (0x300)
#elif IS_ENABLED(CONFIG_TCSUPPORT_CPU_EN7523)
#define CR_HSGMII_USB_PHY_BASE (0x1fa80000)
#define CR_HSGMII_USB_PHY_RANGE (0x300)
#endif
#if IS_ENABLED(CONFIG_TCSUPPORT_CPU_AN7583)
#define CR_HSGMII_PCIE0_PHY_BASE (0x1fa04000)
#define CR_HSGMII_PCIE0_PHY_RANGE (0x6E0)
#elif IS_ENABLED(CONFIG_TCSUPPORT_CPU_EN7581) || IS_ENABLED(CONFIG_TCSUPPORT_CPU_AN7552)
#define CR_HSGMII_PCIE0_PHY_BASE (0x1fa04000)
#define CR_HSGMII_PCIE0_PHY_RANGE (0x300)
#elif IS_ENABLED(CONFIG_TCSUPPORT_CPU_EN7523)
#define CR_HSGMII_PCIE0_PHY_BASE (0x1fa70000)
#define CR_HSGMII_PCIE0_PHY_RANGE (0x300)
#endif
#if IS_ENABLED(CONFIG_TCSUPPORT_CPU_AN7583)
#define CR_HSGMII_PCIE1_PHY_BASE (0x1fa04000)
#define CR_HSGMII_PCIE1_PHY_RANGE (0x6E0)
#elif IS_ENABLED(CONFIG_TCSUPPORT_CPU_EN7581) || IS_ENABLED(CONFIG_TCSUPPORT_CPU_AN7552)
#define CR_HSGMII_PCIE1_PHY_BASE (0x1fa05000)
#define CR_HSGMII_PCIE1_PHY_RANGE (0x300)
#elif IS_ENABLED(CONFIG_TCSUPPORT_CPU_EN7523)
#define CR_HSGMII_PCIE1_PHY_BASE (0x1fa71000)
#define CR_HSGMII_PCIE1_PHY_RANGE (0x300)
#endif
#define CR_HSGMII_AE_PHY_END (CR_HSGMII_AE_PHY_BASE + CR_HSGMII_AE_PHY_RANGE)
#define CR_HSGMII_ETH_PHY_END (CR_HSGMII_ETH_PHY_BASE + CR_HSGMII_ETH_PHY_RANGE)
#define CR_HSGMII_USB_PHY_END (CR_HSGMII_USB_PHY_BASE + CR_HSGMII_USB_PHY_RANGE)
#define CR_HSGMII_PCIE0_PHY_END (CR_HSGMII_PCIE0_PHY_BASE + CR_HSGMII_PCIE0_PHY_RANGE)
#define CR_HSGMII_PCIE1_PHY_END (CR_HSGMII_PCIE1_PHY_BASE + CR_HSGMII_PCIE1_PHY_RANGE)

#define XSI_MAC_INT_MAX_NUM (3)

/************************************************************************
 *                  D A T A   T Y P E S
 *************************************************************************
 */
#if IS_ENABLED(CONFIG_TCSUPPORT_CPU_EN7581) || IS_ENABLED(CONFIG_TCSUPPORT_CPU_AN7552)
struct ecnt_xsi_str {
	struct device *dev;
	void __iomem *hsgmii_ae_base;
	void __iomem *hsgmii_pcie0_base;
	void __iomem *hsgmii_pcie1_base;
	void __iomem *hsgmii_usb_base;
	void __iomem *hsgmii_eth_base;
	int mac_eee_irq[XSI_MAC_INT_MAX_NUM];
};
#elif IS_ENABLED(CONFIG_TCSUPPORT_CPU_EN7523)
struct ecnt_xsi_str {
	struct device *dev;
	void __iomem *hsgmii_ae_base;
	void __iomem *hsgmii_pcie0_base;
	void __iomem *hsgmii_pcie1_base;
	void __iomem *hsgmii_usb_base;
};
#endif

/************************************************************************
 *                  STATIC VARIABLE DECLARATIONS
 *************************************************************************
 */
struct ecnt_xsi_str *ecnt_xsi = NULL;

static const struct of_device_id ecnt_xsi_of_id[] = {
	{ .compatible = "econet,ecnt-xsi" },
	{ /* sentinel */ }
};
MODULE_DEVICE_TABLE(of, ecnt_xsi_of_id);

/************************************************************************
 *                  E X T E R N A L   D A T A   D E C L A R A T I O N S
 *************************************************************************
 */

/************************************************************************
 *                  F U N C T I O N   D E C L A R A T I O N S
 *************************************************************************
 */
/* don't EXPORT this function. Create API for your purpose instead. */

/* don't EXPORT this function. Create API for your purpose instead. */
u32 get_hsgmii_ae_data(u32 reg)
{
	return readl(ecnt_xsi->hsgmii_ae_base + reg);
}

/* don't EXPORT this function. Create API for your purpose instead. */
void set_hsgmii_ae_data(u32 reg, u32 val)
{
	writel(val, ecnt_xsi->hsgmii_ae_base + reg);
}

/* don't EXPORT this function. Create API for your purpose instead. */
u32 get_hsgmii_pcie0_data(u32 reg)
{
	return readl(ecnt_xsi->hsgmii_pcie0_base + reg);
}

/* don't EXPORT this function. Create API for your purpose instead. */
void set_hsgmii_pcie0_data(u32 reg, u32 val)
{
	writel(val, ecnt_xsi->hsgmii_pcie0_base + reg);
}

/* don't EXPORT this function. Create API for your purpose instead. */
u32 get_hsgmii_pcie1_data(u32 reg)
{
	return readl(ecnt_xsi->hsgmii_pcie1_base + reg);
}

/* don't EXPORT this function. Create API for your purpose instead. */
void set_hsgmii_pcie1_data(u32 reg, u32 val)
{
	writel(val, ecnt_xsi->hsgmii_pcie1_base + reg);
}

/* don't EXPORT this function. Create API for your purpose instead. */
u32 get_hsgmii_usb_data(u32 reg)
{
	return readl(ecnt_xsi->hsgmii_usb_base + reg);
}

/* don't EXPORT this function. Create API for your purpose instead. */
void set_hsgmii_usb_data(u32 reg, u32 val)
{
	writel(val, ecnt_xsi->hsgmii_usb_base + reg);
}

#if IS_ENABLED(CONFIG_TCSUPPORT_CPU_EN7581) || IS_ENABLED(CONFIG_TCSUPPORT_CPU_AN7552)
/* don't EXPORT this function. Create API for your purpose instead. */
u32 get_hsgmii_eth_data(u32 reg)
{
	return readl(ecnt_xsi->hsgmii_eth_base + reg);
}

/* don't EXPORT this function. Create API for your purpose instead. */
void set_hsgmii_eth_data(u32 reg, u32 val)
{
	writel(val, ecnt_xsi->hsgmii_eth_base + reg);
}
#endif

/* APIs */
u32 get_xsi_data(u32 reg)
{
	u32 reg_phy = 0;
	u32 reg_offset = 0;

	/* translate addr to physical addr */
	if (reg > 0xa0000000)
		reg_phy = (reg & 0x1fffffff);
	else
		reg_phy = reg;

	reg_offset = reg_phy % 4;
	if (reg_offset != 0) {
		printk("\nDatapath(%s) get reg error, error reg=0x%08X\n", __func__, reg);
		return 0;
	}

	if ((CR_HSGMII_AE_PHY_BASE <= reg_phy) && (reg_phy < CR_HSGMII_AE_PHY_END))
		return get_hsgmii_ae_data(reg_phy - CR_HSGMII_AE_PHY_BASE);
	else if ((CR_HSGMII_PCIE0_PHY_BASE <= reg_phy) && (reg_phy < CR_HSGMII_PCIE0_PHY_END))
		return get_hsgmii_pcie0_data(reg_phy - CR_HSGMII_PCIE0_PHY_BASE);
	else if ((CR_HSGMII_PCIE1_PHY_BASE <= reg_phy) && (reg_phy < CR_HSGMII_PCIE1_PHY_END))
		return get_hsgmii_pcie1_data(reg_phy - CR_HSGMII_PCIE1_PHY_BASE);
	else if ((CR_HSGMII_USB_PHY_BASE <= reg_phy) && (reg_phy < CR_HSGMII_USB_PHY_END))
		return get_hsgmii_usb_data(reg_phy - CR_HSGMII_USB_PHY_BASE);
#if IS_ENABLED(CONFIG_TCSUPPORT_CPU_EN7581) || IS_ENABLED(CONFIG_TCSUPPORT_CPU_AN7552)
	else if ((CR_HSGMII_ETH_PHY_BASE <= reg_phy) && (reg_phy < CR_HSGMII_ETH_PHY_END))
		return get_hsgmii_eth_data(reg_phy - CR_HSGMII_ETH_PHY_BASE);
#endif
	else
		printk("\nDatapath(%s) get reg error, reg=0x%08X\n", __func__, reg);

	return 0;
}
EXPORT_SYMBOL(get_xsi_data);

void set_xsi_data(u32 reg, u32 val)
{
	u32 reg_phy = 0;
	u32 reg_offset = 0;

	/* translate addr to physical addr */
	if (reg > 0xa0000000)
		reg_phy = (reg & 0x1fffffff);
	else
		reg_phy = reg;

	reg_offset = reg_phy % 4;
	if (reg_offset != 0) {
		printk("\nDatapath(%s) set reg error, error reg=0x%08X\n", __func__, reg);
		return 0;
	}

	if ((CR_HSGMII_AE_PHY_BASE <= reg_phy) && (reg_phy < CR_HSGMII_AE_PHY_END))
		set_hsgmii_ae_data(reg_phy - CR_HSGMII_AE_PHY_BASE, val);
	else if ((CR_HSGMII_PCIE0_PHY_BASE <= reg_phy) && (reg_phy < CR_HSGMII_PCIE0_PHY_END))
		set_hsgmii_pcie0_data(reg_phy - CR_HSGMII_PCIE0_PHY_BASE, val);
	else if ((CR_HSGMII_PCIE1_PHY_BASE <= reg_phy) && (reg_phy < CR_HSGMII_PCIE1_PHY_END))
		set_hsgmii_pcie1_data(reg_phy - CR_HSGMII_PCIE1_PHY_BASE, val);
	else if ((CR_HSGMII_USB_PHY_BASE <= reg_phy) && (reg_phy < CR_HSGMII_USB_PHY_END))
		set_hsgmii_usb_data(reg_phy - CR_HSGMII_USB_PHY_BASE, val);
#if IS_ENABLED(CONFIG_TCSUPPORT_CPU_EN7581) || IS_ENABLED(CONFIG_TCSUPPORT_CPU_AN7552)
	else if ((CR_HSGMII_ETH_PHY_BASE <= reg_phy) && (reg_phy < CR_HSGMII_ETH_PHY_END))
		set_hsgmii_eth_data(reg_phy - CR_HSGMII_ETH_PHY_BASE, val);
#endif
	else
		printk("\nDatapath(%s) set reg error, reg=0x%08X\n", __func__, reg);
}
EXPORT_SYMBOL(set_xsi_data);

struct device *get_xsi_dev(void)
{
	if ((ecnt_xsi) && (ecnt_xsi->dev))
		return ecnt_xsi->dev;
	else
		return NULL;
}
EXPORT_SYMBOL(get_xsi_dev);

int get_xsi_mac_eee_irq(int index)
{
#if IS_ENABLED(CONFIG_TCSUPPORT_CPU_AN7583)
	return ecnt_xsi->mac_eee_irq[index];
#else
	return 0;
#endif
}
EXPORT_SYMBOL(get_xsi_mac_eee_irq);

static int ecnt_xsi_probe(struct platform_device *pdev)
{
	struct resource *res = NULL;
	int irq = 0;
	int irq_idx = 0;

	if (!pdev->dev.of_node) {
		dev_err(&pdev->dev, "No frame engine DT node found");
		return -EINVAL;
	}

	ecnt_xsi = devm_kzalloc(&pdev->dev, sizeof(struct ecnt_xsi_str), GFP_KERNEL);
	if (!ecnt_xsi)
		return -ENOMEM;

	platform_set_drvdata(pdev, ecnt_xsi);

	/* get hsgmii ae base address */
	res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
	ecnt_xsi->hsgmii_ae_base = devm_ioremap_resource(&pdev->dev, res);
	if (IS_ERR(ecnt_xsi->hsgmii_ae_base))
		return PTR_ERR(ecnt_xsi->hsgmii_ae_base);

	/* get hsgmii pcie0 base address */
	res = platform_get_resource(pdev, IORESOURCE_MEM, 1);
	ecnt_xsi->hsgmii_pcie0_base = devm_ioremap_resource(&pdev->dev, res);
	if (IS_ERR(ecnt_xsi->hsgmii_pcie0_base))
		return PTR_ERR(ecnt_xsi->hsgmii_pcie0_base);

	/* get hsgmii pcie1 base address */
	res = platform_get_resource(pdev, IORESOURCE_MEM, 2);
	ecnt_xsi->hsgmii_pcie1_base = devm_ioremap_resource(&pdev->dev, res);
	if (IS_ERR(ecnt_xsi->hsgmii_pcie1_base))
		return PTR_ERR(ecnt_xsi->hsgmii_pcie1_base);

	/* get hsgmii usb base address */
	res = platform_get_resource(pdev, IORESOURCE_MEM, 3);
	ecnt_xsi->hsgmii_usb_base = devm_ioremap_resource(&pdev->dev, res);
	if (IS_ERR(ecnt_xsi->hsgmii_usb_base))
		return PTR_ERR(ecnt_xsi->hsgmii_usb_base);

#if IS_ENABLED(CONFIG_TCSUPPORT_CPU_EN7581) || IS_ENABLED(CONFIG_TCSUPPORT_CPU_AN7552)
	/* get hsgmii eth base address */
	res = platform_get_resource(pdev, IORESOURCE_MEM, 4);
	ecnt_xsi->hsgmii_eth_base = devm_ioremap_resource(&pdev->dev, res);
	if (IS_ERR(ecnt_xsi->hsgmii_eth_base))
		return PTR_ERR(ecnt_xsi->hsgmii_eth_base);
#endif

	ecnt_xsi->dev = &pdev->dev;

#if IS_ENABLED(CONFIG_TCSUPPORT_CPU_AN7583)
	/* get irq num */
	for (irq_idx = 0; irq_idx < XSI_MAC_INT_MAX_NUM; irq_idx++) {
		irq = platform_get_irq(pdev, irq_idx);
		if (irq <= 0)
			irq = -1;
		ecnt_xsi->mac_eee_irq[irq_idx] = irq;
	}
#endif

	return 0;
}

static int ecnt_xsi_remove(struct platform_device *pdev)
{
	return 0;
}

/************************************************************************
 *      P L A T F O R M   D R I V E R S   D E C L A R A T I O N S
 *************************************************************************
 */

static struct platform_driver ecnt_xsi_driver = {
	.probe = ecnt_xsi_probe,
	.remove = ecnt_xsi_remove,
	.driver = {
		.name = "ecnt-xsi",
		.of_match_table = ecnt_xsi_of_id },
};
module_platform_driver(ecnt_xsi_driver);

MODULE_DESCRIPTION("EcoNet XSI Driver");
