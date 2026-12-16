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
#include <linux/delay.h>
#include <asm/io.h>
// #include <assert.h>
#include "./H/pcie_ecnt_phy.h"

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

/************************************************************************
 *                  E X T E R N A L   D A T A   D E C L A R A T I O N S
 *************************************************************************
 */

/************************************************************************
 *                  F U N C T I O N   D E C L A R A T I O N S
 *************************************************************************
 */

/************************************************************************
 *                  P U B L I C   D A T A
 *************************************************************************
 */

/************************************************************************
 *                  P R I V A T E   D A T A
 *************************************************************************
 */
static const struct pcie_phy_ops *ops;

/************************************************************************
 *                  F U N C T I O N   D E F I N I T I O N S
 *************************************************************************
 */
void pcie_phy_init(unsigned int port_num)
{
	if (ops->init != NULL) {
		ops->init(port_num);
	} else {
		printk("pcie_phy_init ops is NULL!\n");
	}
}
EXPORT_SYMBOL(pcie_phy_init);

void pcie_PowerDown(unsigned int port_num)
{
	if (ops->PowerDown != NULL) {
		ops->PowerDown(port_num);
	} else {
		printk("pcie_PowerDown ops is NULL!\n");
	}
}
EXPORT_SYMBOL(pcie_PowerDown);

void pcie_PowerUp(unsigned int port_num)
{
	if (ops->PowerUp != NULL) {
		ops->PowerUp(port_num);
	} else {
		printk("pcie_PowerUp ops is NULL!\n");
	}
}
EXPORT_SYMBOL(pcie_PowerUp);

void pcie_PhyDebug(unsigned int sel)
{
	if (ops->PhyDebug != NULL) {
		ops->PhyDebug(sel);
	} else {
		printk("pcie_PhyDebug ops is NULL!\n");
	}
}
EXPORT_SYMBOL(pcie_PhyDebug);

int pcie_phy_ops_init(const struct pcie_phy_ops *ops_ptr)
{
	if ((ops_ptr != NULL) && (ops_ptr->init != NULL) &&
	    (ops_ptr->PowerDown != NULL) && (ops_ptr->PowerUp != NULL) && (ops_ptr->PhyDebug != NULL)) {
		ops = ops_ptr;
	} else {
		printk("pcie_phy_ops_init fail!\n");
		return -1;
	}

	return 0;
}
