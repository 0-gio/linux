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
#define I2C_NUM 2

/************************************************************************
 *                  M A C R O S
 *************************************************************************
 */

/************************************************************************
 *                  D A T A   T Y P E S
 *************************************************************************
 */
struct ecnt_i2c {
	struct device *dev;
	void __iomem *base;
};

/************************************************************************
 *                  STATIC VARIABLE DECLARATIONS
 *************************************************************************
 */
struct ecnt_i2c *ecnt_i2c_array[I2C_NUM] = { NULL, NULL };

static unsigned int index = 0;

static const struct of_device_id ecnt_i2c_of_id[] = {
	{ .compatible = "econet,ecnt-i2c" },
	{ /* sentinel */ }
};
MODULE_DEVICE_TABLE(of, ecnt_i2c_of_id);

/************************************************************************
 *                  E X T E R N A L   D A T A   D E C L A R A T I O N S
 *************************************************************************
 */

/************************************************************************
 *                  F U N C T I O N   D E C L A R A T I O N S
 *************************************************************************
 */
unsigned long GET_I2C_BASEADDR(void)
{
	if (!ecnt_i2c_array[0])
		return 0;
	return (unsigned long)ecnt_i2c_array[0]->base;
}
EXPORT_SYMBOL(GET_I2C_BASEADDR);

unsigned long GET_I2C_BASEADDR1(void)
{
	if (!ecnt_i2c_array[1])
		return 0;
	return (unsigned long)ecnt_i2c_array[1]->base;
}
EXPORT_SYMBOL(GET_I2C_BASEADDR1);

static int ecnt_i2c_drv_probe(struct platform_device *pdev)
{
	struct resource *res = NULL;
	int ret = 0;

	printk("[i2c] ecnt_i2c_drv_probe\n");
	if (!pdev->dev.of_node) {
		dev_err(&pdev->dev, "No i2c DT node found");
		ret = -EINVAL;
		goto END;
	}

	if (index >= I2C_NUM) {
		printk("[i2c] Invalid index = %d\n", index);
		ret = -EINVAL;
		goto END;
	}

	/* I2C allocate memory */
	ecnt_i2c_array[index] = devm_kzalloc(&pdev->dev, sizeof(struct ecnt_i2c), GFP_KERNEL);
	if (!ecnt_i2c_array[index]) {
		ret = -ENOMEM;
		goto END;
	}

	platform_set_drvdata(pdev, ecnt_i2c_array[index]);

	/* get i2c base address */
	res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
	ecnt_i2c_array[index]->base = devm_ioremap_resource(&pdev->dev, res);

	if (IS_ERR(ecnt_i2c_array[index]->base)) {
		ret = PTR_ERR(ecnt_i2c_array[index]->base);
		goto END;
	}

#if 0
    printk("[i2c] res->name:%s\n", res->name);
    printk("[i2c] res->start:0x%llx ===\n", res->start);
    printk("[i2c] res->end:0x%llx ===\n", res->end);
    printk("[i2c] ecnt_i2c[%d]->base:0x%lx\n", index, (unsigned long)ecnt_i2c_array[0]->base);
#endif

END:
	index++;

	return ret;
}

static int ecnt_i2c_drv_remove(struct platform_device *pdev)
{
	printk("[i2c] ecnt_i2c_drv_remove\n");
	return 0;
}

/************************************************************************
 *      P L A T F O R M   D R I V E R S   D E C L A R A T I O N S
 *************************************************************************
 */

static struct platform_driver ecnt_i2c_driver = {
	.probe = ecnt_i2c_drv_probe,
	.remove = ecnt_i2c_drv_remove,
	.driver = {
		.name = "ecnt-i2c",
		.of_match_table = ecnt_i2c_of_id },
};
module_platform_driver(ecnt_i2c_driver);
MODULE_DESCRIPTION("EcoNet i2c Driver");
