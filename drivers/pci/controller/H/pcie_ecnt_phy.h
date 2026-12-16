// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */
#ifndef PCIE_ECNT_PHY_H
#define PCIE_ECNT_PHY_H

/************************************************************************
 *               I N C L U D E S
 *************************************************************************
 */

/************************************************************************
 *               D E F I N E S   &   C O N S T A N T S
 *************************************************************************
 */
#define ANA_OFFSET 0
#define PMA_OFFSET 0xb000

/************************************************************************
 *               M A C R O S
 *************************************************************************
 */

/************************************************************************
 *               D A T A   T Y P E S
 *************************************************************************
 */
typedef unsigned int u32;
#define uint32 u32

struct BIT {
	u32 b0 : 1;
	u32 b1 : 1;
	u32 b2 : 1;
	u32 b3 : 1;
	u32 b4 : 1;
	u32 b5 : 1;
	u32 b6 : 1;
	u32 b7 : 1;

	u32 b8 : 1;
	u32 b9 : 1;
	u32 b10 : 1;
	u32 b11 : 1;
	u32 b12 : 1;
	u32 b13 : 1;
	u32 b14 : 1;
	u32 b15 : 1;

	u32 b16 : 1;
	u32 b17 : 1;
	u32 b18 : 1;
	u32 b19 : 1;
	u32 b20 : 1;
	u32 b21 : 1;
	u32 b22 : 1;
	u32 b23 : 1;

	u32 b24 : 1;
	u32 b25 : 1;
	u32 b26 : 1;
	u32 b27 : 1;
	u32 b28 : 1;
	u32 b29 : 1;
	u32 b30 : 1;
	u32 b31 : 1;
};

typedef union {
	u32 value;
	struct BIT bit;
} RGDATA_t;

typedef struct {
	u32 base;
	u32 base_start;
	u32 addr;
	RGDATA_t data;
} REG_t;

/************************************************************************
 *               D A T A   D E C L A R A T I O N S
 *************************************************************************
 */
struct pcie_phy_ops {
	void (*init)(unsigned int port_num);
	void (*PowerDown)(unsigned int port_num);
	void (*PowerUp)(unsigned int port_num);
	void (*PhyDebug)(unsigned int sel);
};

#define rg_type_t(type)       \
	union type##_t {      \
		type hal;     \
		RGDATA_t dat; \
	}

/************************************************************************
*               F U N C T I O N   D E C L A R A T I O N S
		I N L I N E  F U N C T I O N  D E F I N I T I O N S
*************************************************************************
*/
int pcie_phy_ops_init(const struct pcie_phy_ops *ops_ptr);

#endif /* PCIE_ECNT_PHY_H */
