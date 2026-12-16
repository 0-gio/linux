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
#include "./mtk-phy_hook.h"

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
 *                  STATIC VARIABLE DECLARATIONS
 *************************************************************************
 */
static const struct mtk_usb_phy_ops *ops;

/************************************************************************
 *                  E X T E R N A L   D A T A   D E C L A R A T I O N S
 *************************************************************************
 */

/************************************************************************
 *                  F U N C T I O N   D E C L A R A T I O N S
 *************************************************************************
 */
void ecnt_u3h_phy_init(void)
{
	if (ops->init != NULL) {
		ops->init();
	} else {
		printk("mtk_usb_phy_init ops is NULL!\n");
	}
}
EXPORT_SYMBOL(ecnt_u3h_phy_init);

void ecnt_u3h_phy_PowerDown(unsigned int port_num)
{
	if (ops->PowerDown != NULL) {
		ops->PowerDown(port_num);
	} else {
		printk("ecnt_u3h_phy_PowerDown ops is NULL!\n");
	}
}
EXPORT_SYMBOL(ecnt_u3h_phy_PowerDown);

void ecnt_u3h_phy_PowerUp(unsigned int port_num)
{
	if (ops->PowerUp != NULL) {
		ops->PowerUp(port_num);
	} else {
		printk("ecnt_u3h_phy_PowerUp ops is NULL!\n");
	}
}
EXPORT_SYMBOL(ecnt_u3h_phy_PowerUp);

int mtk_usb_phy_ops_init(const struct mtk_usb_phy_ops *ops_ptr)
{
	if ((ops_ptr != NULL) && (ops_ptr->init != NULL) &&
	    (ops_ptr->PowerDown != NULL) && (ops_ptr->PowerUp != NULL)) {
		ops = ops_ptr;
	} else {
		printk("mtk_usb_phy_ops_init fail!\n");
		return -1;
	}

	return 0;
}
