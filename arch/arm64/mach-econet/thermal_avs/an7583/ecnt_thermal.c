// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */

/************************************************************************
 *                  I N C L U D E S
 *************************************************************************
 */
#include <asm/tc3162/tc3162.h>
#include <linux/module.h>
#include <linux/types.h>
#include <linux/of_platform.h>
#include <linux/platform_device.h>
#include <linux/interrupt.h>

#include <asm/io.h>
#include <modules/avs/avs.h>

#include "scu/ecnt_scu_phy.h"
#include <ecnt_hook/ecnt_hook_cpu_power.h>

/************************************************************************
 *                  D E F I N E S   &   C O N S T A N T S
 *************************************************************************
 */
#define DUMMY_REG 0xf20 // PTPSPARE0 debug 0x1efb d000
#define DUMMY_REG_1 0xf24 // PTPSPARE1 debug 0x1efb d000
#define DUMMY_REG_2 0xf28 // PTPSPARE1 debug 0x1efb d000
#define DUMMY_REG_3 0xf2c // PTPSPARE1 debug 0x1efb d000

#define INT_STATUS 0x810 // TEMPMONINTSTS
#define ptp_RightShift_bits 4 // according to 0x1efbd888 setting

#define EFUSE_THERMAL_VALID_LSB 39
#define EFUSE_BGP_ZERO_MINUS_D1 745
#define EFUSE_GBE_ZERO_MINUS_D1 777
#define EFUSE_CPU_ZERO_MINUS_D1 809

#define ECNT_THERMAL_VERSION "Ver 1.1.240605"
/************************************************************************
 *                  M A C R O S
 *************************************************************************
 */

/************************************************************************
 *                  D A T A   T Y P E S
 *************************************************************************
 */
struct ecnt_thermal_phy {
	struct device *dev;
	// void __iomem *thermal_base;
	void __iomem *ptp_base;
	u32 irq;
};

/************************************************************************
 *                  STATIC VARIABLE DECLARATIONS
 *************************************************************************
 */
struct ecnt_thermal_phy *thermal_phy = NULL;

// struct tasklet_struct *tsklt;
struct work_struct powerworkq;

static u32 ptp_interrupt_status;

static const struct of_device_id ecnt_thermal_phy_of_id[] = {
	{ .compatible = "econet,ecnt-thermal_phy" },
	{ /* sentinel */ }
};
MODULE_DEVICE_TABLE(of, ecnt_thermal_phy_of_id);

/************************************************************************
 *                  E X T E R N A L   D A T A   D E C L A R A T I O N S
 *************************************************************************
 */

/************************************************************************
 *                  F U N C T I O N   D E C L A R A T I O N S
 *************************************************************************
 */
/*****************************************************************
 ****  Reg   a c c e s s ********************************
 ******************************************************************/

u32 get_ptp_dummy(void) // TADC H:Res L:Dio Offset
{
	if (get_phy_efuse(EFUSE_THERMAL_VALID_LSB, 1) == 1)
		return get_phy_efuse(EFUSE_BGP_ZERO_MINUS_D1, 16);
	return 0;
}
EXPORT_SYMBOL(get_ptp_dummy);

u32 get_ptp_dummy1(void) // TADC_CPU H:Res L:Dio Offset
{
	if (get_phy_efuse(EFUSE_THERMAL_VALID_LSB, 1) == 1)
		return get_phy_efuse(EFUSE_GBE_ZERO_MINUS_D1, 16);
	return 0;
}
EXPORT_SYMBOL(get_ptp_dummy1);
u32 get_ptp_dummy2(void) // TADC H:Res L:_CPU RES  Bias
{
	if (get_phy_efuse(EFUSE_THERMAL_VALID_LSB, 1) == 1)
		return get_phy_efuse(EFUSE_CPU_ZERO_MINUS_D1, 16);
	return 0;
}
EXPORT_SYMBOL(get_ptp_dummy2);
// use ptp dummy RG to store AVS ADC efuse value, and get value for AVS calculating voltage.
u32 get_ptp_dummy_AVS(void)
{
	return readl(thermal_phy->ptp_base + (DUMMY_REG_3));
}

// use ptp dummy RG to store iddq efuse value, and get the iddq value.
u32 get_ptp_dummy_iddq(void)
{
	return 0;
}

u32 get_ptp_interrupt_status(void)
{
	return 0;
}

void set_ptp_reg(u32 reg, u32 val)
{
	writel(val, (thermal_phy->ptp_base + (reg)));
}

void set_ptp_high(u16 val)
{
}

EXPORT_SYMBOL(set_ptp_high);

void set_ptp_low(u16 val)
{
}

EXPORT_SYMBOL(set_ptp_low);

u32 get_ptp_pdid(void)
{
	return GET_PDIDR();
}
EXPORT_SYMBOL(get_ptp_pdid);

void set_ptp_dis(void)
{
	set_ptp_reg(0x800, 0x0);
}
EXPORT_SYMBOL(set_ptp_dis);

void ptp_init(u32 high_thd, u32 low_thd)
{
	if (GET_PDIDR() > 1) {
	}
	printk(" ptp_init finished \n");
}
EXPORT_SYMBOL(ptp_init);

static void thermal_powerctrl(void)
{
	int iddq;
	static int hight_temp_flag = 0;

	if (((ptp_interrupt_status & 0x1) == 1) && (hight_temp_flag == 0)) { // Temp too High

		// flag for high
		hight_temp_flag = 1;

		printk(" High temp interrupt trigged, ADC code: %x \n", get_thermal_ADC());
		set_ptp_reg(0x80c, 0x13); // enable interrupt bit 0, 1, 4
	} else if (((ptp_interrupt_status & 0x2) == 0x2) && (hight_temp_flag == 1)) { // Temp from high back to normal

		// clear hight_temp_flag
		hight_temp_flag = 0;

		printk(" Back to normal interrupt trigged, ADC code: %x \n", get_thermal_ADC());
		set_ptp_reg(0x80c, 0x1); // enable interrupt bit 0
	}
}

static irqreturn_t thermal_interrupt_handler(int irq, void *dev_id)
{
	ptp_interrupt_status = get_ptp_interrupt_status();
	set_ptp_reg(0x80c, 0x0); // disable interrupt bit 0, 1, 4
	// clear int status
	set_ptp_reg(0x810, 0x1fffffff);
	printk("ptp_interrupt_status = %u\n", ptp_interrupt_status);
	// tasklet_schedule(tsklt);
	schedule_work(&powerworkq);
	// set_ptp_reg(0x80c,  0x13);	//enable interrupt bit 0, 1, 4
	return IRQ_HANDLED;
}

int ptp_register_interrupt(void)
{
	int ret = 0;

	ret = request_irq(thermal_phy->irq, thermal_interrupt_handler, 0,
			  "Thermal_PTP", thermal_phy->dev);

	return ret;
}

/* APIs */
static int thermal_phy_drv_probe(struct platform_device *pdev)
{
	struct resource *res = NULL;
	int ret = 0;
	int irq;
	int iddq;

	printk("7583 Thermal PHY probe Start %s\n", ECNT_THERMAL_VERSION);

	if (!pdev->dev.of_node) {
		dev_err(&pdev->dev, "No thermal_phy DT node found");
		return -EINVAL;
	}

	thermal_phy = devm_kzalloc(&pdev->dev, sizeof(struct ecnt_thermal_phy), GFP_KERNEL);
	if (!thermal_phy)
		return -ENOMEM;

	platform_set_drvdata(pdev, thermal_phy);

	res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
	thermal_phy->ptp_base = devm_ioremap_resource(&pdev->dev, res);
	if (IS_ERR(thermal_phy->ptp_base))
		return PTR_ERR(thermal_phy->ptp_base);

	thermal_phy->dev = &pdev->dev;

	printk("7583 Thermal Sensor address probe done\n");
	printk("thermal_phy addr:%px", thermal_phy->ptp_base);

	/* get irq num */
	thermal_phy->irq = platform_get_irq(pdev, 0);
	printk("[thermal] thermal_phy->irq: %d\n", thermal_phy->irq);

	// tsklt = kmalloc(sizeof(struct tasklet_struct), GFP_KERNEL);
	// tasklet_init(tsklt, thermal_powerctrl, 0);

	TADC_init();
#if 0
	if(avs_debug_init()!=0)
	{
		printk("AVS proc init fail\n");
	}
#endif
	return 0;
}

static int thermal_phy_drv_remove(struct platform_device *pdev)
{
	if (thermal_phy) {
		printk("thermal_phy_drv_remove\n");
	}
	return 0;
}

/************************************************************************
 *      P L A T F O R M   D R I V E R S   D E C L A R A T I O N S
 *************************************************************************
 */
static struct platform_driver thermal_phy_driver = {
	.probe = thermal_phy_drv_probe,
	.remove = thermal_phy_drv_remove,
	.driver = {
		.name = "ecnt-thermal_phy",
		.of_match_table = ecnt_thermal_phy_of_id },
};

// builtin_platform_driver(thermal_phy_driver);
module_platform_driver(thermal_phy_driver);

MODULE_DESCRIPTION("EcoNet thermal Driver");
