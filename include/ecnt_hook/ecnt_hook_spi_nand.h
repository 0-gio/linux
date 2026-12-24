// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */
#ifndef _ECNT_HOOK_SPI_NAND_H_
#define _ECNT_HOOK_SPI_NAND_H_

/************************************************************************
 *                  I N C L U D E S
 *************************************************************************
 */
#include "ecnt_hook.h"
#include "ecnt_hook_spi_nand_type.h"

/************************************************************************
 *                  D E F I N E S   &   C O N S T A N T S
 *************************************************************************
 */

/************************************************************************
 *                  M A C R O S
 *************************************************************************
 */

/************************************************************************
 *                  D A T A	 T Y P E S
 *************************************************************************
 */

static inline int AUTOBENCH_FLASH_API_CHECK(void)
{
	struct ECNT_SPI_NAND_DATA spi_nand_data;
	int ret = 0;

	spi_nand_data.function_id = AUTOBENCH_FLASH_FUNCTION_CHECK;

	ret = __ECNT_HOOK(ECNT_SPI_NAND, ECNT_DRIVER_API, (struct ecnt_data *)&spi_nand_data);
	if (ret != ECNT_HOOK_ERROR)
		return spi_nand_data.retValue;
	else
		return ECNT_HOOK_ERROR;
}

static inline int AUTOBENCH_FLASH_PARALLEL_CHECK(void)
{
	struct ECNT_SPI_NAND_DATA spi_nand_data;
	int ret = 0;

	spi_nand_data.function_id = AUTOBENCH_PARALLEL_FUNCTION_CHECK;

	ret = __ECNT_HOOK(ECNT_SPI_NAND, ECNT_DRIVER_API, (struct ecnt_data *)&spi_nand_data);
	if (ret != ECNT_HOOK_ERROR)
		return spi_nand_data.retValue;
	else
		return ECNT_HOOK_ERROR;
}
/************************************************************************
 *                  D A T A   D E C L A R A T I O N S
 *************************************************************************
 */

/************************************************************************
*                  F U N C T I O N    D E C L A R A T I O N S
#                  I N L I N E    F U N C T I O N   D E F I N I T I O N S
*************************************************************************
*/

#endif /* _ECNT_HOOK_SPI_NAND_H_ */
