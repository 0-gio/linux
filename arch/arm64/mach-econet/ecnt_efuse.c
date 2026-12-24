// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */

/************************************************************************
 *                  I N C L U D E S
 *************************************************************************
 */

/*
#include <linux/module.h>
#include <linux/types.h>
#include <linux/of_platform.h>
#include <linux/platform_device.h>

#include <asm/io.h>
#include <linux/proc_fs.h>
#include <asm/uaccess.h>
#include "scu/ecnt_scu.h"
*/
#include <linux/arm-smccc.h>

/************************************************************************
 *                  D E F I N E S   &   C O N S T A N T S
 *************************************************************************
 */

/************************************************************************
 *                  M A C R O S
 *************************************************************************
 */

#define SMC_EFUSE_FID 0x82000001
#define SMC_EFUSE_SUB_ID_READ 0x44414552

/************************************************************************
 *                  D A T A   T Y P E S
 *************************************************************************
 */

/************************************************************************
 *                  STATIC VARIABLE DECLARATIONS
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

u64 readout_efuse(u32 buffer)
{
	struct arm_smccc_res res;

#ifdef __aarch64__

	arm_smccc_smc(SMC_EFUSE_FID, SMC_EFUSE_SUB_ID_READ, buffer, 256, 0, 0, 0, 0, &res);

	// printk(" \033[32;1m readout_efuse_test => 0x%llx\033[0m\n",res.a0);

	return res.a0;
#else
	printk("not support yet\n");
	return 0;
#endif
}

EXPORT_SYMBOL(readout_efuse);
