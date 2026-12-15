// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */
#ifndef _ECNT_HOOK_EPHY_H
#define _ECNT_HOOK_EPHY_H

/************************************************************************
 *               I N C L U D E S
 *************************************************************************
 */
#include <ecnt_hook/ecnt_hook.h>

#include <asm/tc3162/tc3162.h>

/************************************************************************
 *               D E F I N E S   &   C O N S T A N T S
 *************************************************************************
 */
#define ECNT_DRIVER_API 0

/************************************************************************
 *               M A C R O S
 *************************************************************************
 */

/************************************************************************
 *               D A T A   T Y P E S
 *************************************************************************
 */

/* Warning: same sequence with function array 'qdma_operation' */
typedef enum {
	EPHY_FUNCTION_MONITOR,
	EPHY_FUNCTION_POWER_DOWN,
	EPHY_FUNCTION_PHY_MII_WRITE_TRDBG,
	EPHY_FUNCTION_MT_MII_REG_WRITE,
	EPHY_FUNCTION_MT_MII_REG_READ,
	EPHY_FUNCTION_MT_EMII_REG_WRITE,
	EPHY_FUNCTION_MT_EMII_REG_READ,
	EPHY_FUNCTION_MONITOR_PHY_INIT_FLAG,
#if IS_ENABLED(CONFIG_TCSUPPORT_CPU_EN7583)
	EPHY_FUNCTION_DISABLE_LDPS,
#endif
#if IS_ENABLED(CONFIG_TCSUPPORT_CPU_EN7512) || IS_ENABLED(CONFIG_TCSUPPORT_CPU_EN7521)
#if !IS_ENABLED(CONFIG_TCSUPPORT_CPU_EN7516) && !IS_ENABLED(CONFIG_TCSUPPORT_CPU_EN7527)
	EPHY_FUNCTION_MT7512FE_READ_PROBE,
	EPHY_FUNCTION_MT7512FE_SNR_SUM,
	EPHY_FUNCTION_MT7512_FE_READ_ADC_SUM,
#endif
#endif
	EPHY_FUNCTION_SLT_MODE,
	EPHY_FUNCTION_SET_MODE,
	EPHY_FUNCTION_MAX_NUM,
} EPHY_HookFunction_t;

typedef struct ECNT_EPHY_Data {
	EPHY_HookFunction_t function_id; /* need put at first item */
	int retValue;
	char phy_add;
	union {
		struct {
			uint8 port_num;
			uint8 mode;
		} probe;
		struct {
			uint8 port_num;
			uint16 cnt;
		} snr;
		struct {
			uint8 phyaddr;
			char *type;
			uint32 data_addr;
			uint32 value;
			uint8 ch_num;
		} trDbg;
		struct {
			uint32 port_num;
			uint32 dev_num;
			uint32 reg_num;
			uint32 reg_data;
		} mii;
		struct {
			uint8 port_num;
			uint8 reg_num;
		} miiRead;
		struct {
			uint8 port_num;
		} adc;
		struct {
			uint8 port_num;
			uint16 speed_mode;
		} slt;
		struct {
			uint8 set_mode;
			uint16 parameter;
		} set;
	} ephy_private;
} ECNT_EPHY_Data_s;

/************************************************************************
 *               D A T A   D E C L A R A T I O N S
 *************************************************************************
 */

/************************************************************************
*               F U N C T I O N   D E C L A R A T I O N S
		I N L I N E  F U N C T I O N  D E F I N I T I O N S
*************************************************************************
*/
static inline int EPHY_API_GET_MONITOR(void)
{
	ECNT_EPHY_Data_s in_data;
	int ret = 0;
	in_data.function_id = EPHY_FUNCTION_MONITOR;
	ret = __ECNT_HOOK(ECNT_ETHER_PHY, ECNT_DRIVER_API, (struct ecnt_data *)&in_data);
	if (ret != ECNT_HOOK_ERROR)
		return ECNT_CONTINUE;
	else
		return ECNT_HOOK_ERROR;
}

static inline int EPHY_API_POWER_DOWN(int phy_add)
{
	ECNT_EPHY_Data_s in_data;
	int ret = 0;
	in_data.function_id = EPHY_FUNCTION_POWER_DOWN;
	in_data.phy_add = phy_add;
	ret = __ECNT_HOOK(ECNT_ETHER_PHY, ECNT_DRIVER_API, (struct ecnt_data *)&in_data);
	if (ret != ECNT_HOOK_ERROR)
		return ECNT_CONTINUE;
	else
		return ECNT_HOOK_ERROR;
}

/* int mtPhyMiiWrite_TrDbg(uint8 phyaddr, char *type, uint32 data_addr ,uint32 value, uint8 ch_num) */
static inline int EPHY_API_PHY_MII_WRITE_TRDBG(uint8 phyaddr, char *type, uint32 data_addr, uint32 value, uint8 ch_num)
{
	ECNT_EPHY_Data_s in_data;
	int ret = 0;
	in_data.function_id = EPHY_FUNCTION_PHY_MII_WRITE_TRDBG;

	in_data.ephy_private.trDbg.phyaddr = phyaddr;
	in_data.ephy_private.trDbg.type = type;
	in_data.ephy_private.trDbg.data_addr = data_addr;
	in_data.ephy_private.trDbg.value = value;
	in_data.ephy_private.trDbg.ch_num = ch_num;
	ret = __ECNT_HOOK(ECNT_ETHER_PHY, ECNT_DRIVER_API, (struct ecnt_data *)&in_data);

	return in_data.retValue;
}

/* void mtMiiRegWrite(uint32 port_num, uint32 reg_num, uint32 reg_data) */
static inline int EPHY_API_MT_MII_REG_WRITE(uint32 port_num, uint32 reg_num, uint32 reg_data)
{
	ECNT_EPHY_Data_s in_data;
	int ret = 0;
	in_data.function_id = EPHY_FUNCTION_MT_MII_REG_WRITE;
	in_data.ephy_private.mii.port_num = port_num;
	in_data.ephy_private.mii.reg_num = reg_num;
	in_data.ephy_private.mii.reg_data = reg_data;

	ret = __ECNT_HOOK(ECNT_ETHER_PHY, ECNT_DRIVER_API, (struct ecnt_data *)&in_data);

	return in_data.retValue;
}

/* uint32 mtMiiRegRead(uint8 port_num,uint8 reg_num) */
static inline int EPHY_API_MT_MII_REG_READ(uint8 port_num, uint8 reg_num)
{
	ECNT_EPHY_Data_s in_data;
	int ret = 0;
	in_data.function_id = EPHY_FUNCTION_MT_MII_REG_READ;
	in_data.ephy_private.miiRead.port_num = port_num;
	in_data.ephy_private.miiRead.reg_num = reg_num;

	ret = __ECNT_HOOK(ECNT_ETHER_PHY, ECNT_DRIVER_API, (struct ecnt_data *)&in_data);

	return in_data.retValue;
}

/* void mtEMiiRegWrite(uint32 port_num, uint32 dev_num, uint32 reg_num, uint32 reg_data) */
static inline int EPHY_API_MT_EMII_REG_WRITE(uint32 port_num, uint32 dev_num, uint32 reg_num, uint32 reg_data)
{
	ECNT_EPHY_Data_s in_data;
	int ret = 0;
	in_data.function_id = EPHY_FUNCTION_MT_EMII_REG_WRITE;
	in_data.ephy_private.mii.port_num = port_num;
	in_data.ephy_private.mii.dev_num = dev_num;
	in_data.ephy_private.mii.reg_num = reg_num;
	in_data.ephy_private.mii.reg_data = reg_data;
	ret = __ECNT_HOOK(ECNT_ETHER_PHY, ECNT_DRIVER_API, (struct ecnt_data *)&in_data);

	return in_data.retValue;
}

/* uint32 mtEMiiRegRead(uint32 port_num, uint32 dev_num, uint32 reg_num) */
static inline int EPHY_API_MT_EMII_REG_READ(uint32 port_num, uint32 dev_num, uint32 reg_num)
{
	ECNT_EPHY_Data_s in_data;
	int ret = 0;
	in_data.function_id = EPHY_FUNCTION_MT_EMII_REG_READ;
	in_data.ephy_private.mii.port_num = port_num;
	in_data.ephy_private.mii.dev_num = dev_num;
	in_data.ephy_private.mii.reg_num = reg_num;
	ret = __ECNT_HOOK(ECNT_ETHER_PHY, ECNT_DRIVER_API, (struct ecnt_data *)&in_data);

	return in_data.retValue;
}

static inline int EPHY_API_GET_MONITOR_PHY_INIT_FLAG(void)
{
	ECNT_EPHY_Data_s in_data;
	int ret = 0;
	in_data.function_id = EPHY_FUNCTION_MONITOR_PHY_INIT_FLAG;
	ret = __ECNT_HOOK(ECNT_ETHER_PHY, ECNT_DRIVER_API, (struct ecnt_data *)&in_data);

	if (ret == ECNT_HOOK_ERROR)
		return ECNT_HOOK_ERROR;
	else
		return in_data.retValue;
}

#if IS_ENABLED(CONFIG_TCSUPPORT_CPU_EN7583)
static inline int EPHY_API_DISABLE_LDPS(void)
{
	ECNT_EPHY_Data_s in_data;
	int ret = 0;
	in_data.function_id = EPHY_FUNCTION_DISABLE_LDPS;
	ret = __ECNT_HOOK(ECNT_ETHER_PHY, ECNT_DRIVER_API, (struct ecnt_data *)&in_data);
	if (ret != ECNT_HOOK_ERROR)
		return ECNT_CONTINUE;
	else
		return ECNT_HOOK_ERROR;
}
#endif

#if IS_ENABLED(CONFIG_TCSUPPORT_CPU_EN7512) || IS_ENABLED(CONFIG_TCSUPPORT_CPU_EN7521)
#if !IS_ENABLED(CONFIG_TCSUPPORT_CPU_EN7516) && !IS_ENABLED(CONFIG_TCSUPPORT_CPU_EN7527)
/* int32 mt7512FEReadProbe(uint8 port_num, uint8 mode) */
static inline int EPHY_API_MT7512FE_READ_PROBE(uint8 port_num, uint8 mode)
{
	ECNT_EPHY_Data_s in_data;
	int ret = 0;
	in_data.function_id = EPHY_FUNCTION_MT7512FE_READ_PROBE;
	in_data.ephy_private.probe.port_num = port_num;
	in_data.ephy_private.probe.mode = mode;
	ret = __ECNT_HOOK(ECNT_ETHER_PHY, ECNT_DRIVER_API, (struct ecnt_data *)&in_data);

	return in_data.retValue;
}

/* uint16 mt7512FEReadSnrSum(uint8 port_num, uint16 cnt) */
static inline int EPHY_API_MT7512FE_SNR_SUM(uint8 port_num, uint16 cnt)
{
	ECNT_EPHY_Data_s in_data;
	int ret = 0;
	in_data.function_id = EPHY_FUNCTION_MT7512FE_SNR_SUM;
	in_data.ephy_private.snr.port_num = port_num;
	in_data.ephy_private.snr.cnt = cnt;
	ret = __ECNT_HOOK(ECNT_ETHER_PHY, ECNT_DRIVER_API, (struct ecnt_data *)&in_data);

	return in_data.retValue;
}

/* int32 mt7512FEReadAdcSum(uint8 port_num); */
static inline int EPHY_API_MT7512_FE_READ_ADC_SUM(uint8 port_num)
{
	ECNT_EPHY_Data_s in_data;
	int ret = 0;
	in_data.function_id = EPHY_FUNCTION_MT7512_FE_READ_ADC_SUM;
	in_data.ephy_private.adc.port_num = port_num;

	ret = __ECNT_HOOK(ECNT_ETHER_PHY, ECNT_DRIVER_API, (struct ecnt_data *)&in_data);

	return in_data.retValue;
}

#endif
#endif
/* void ephySLTMode(uint8 port_num, uint16 speed_mode); */
static inline int EPHY_API_SLT_MODE(uint8 port_num, uint16 speed_mode)
{
	ECNT_EPHY_Data_s in_data;
	int ret = 0;
	in_data.function_id = EPHY_FUNCTION_SLT_MODE;
	in_data.ephy_private.slt.port_num = port_num;
	in_data.ephy_private.slt.speed_mode = speed_mode;

	ret = __ECNT_HOOK(ECNT_ETHER_PHY, ECNT_DRIVER_API, (struct ecnt_data *)&in_data);

	if (ret != ECNT_HOOK_ERROR)
		return ECNT_CONTINUE;
	else
		return ECNT_HOOK_ERROR;
}

/* void ephySETMode(uint8 port_num, uint16 speed_mode); */
static inline int EPHY_API_SET_MODE(uint8 set_mode, uint16 parameter)
{
	ECNT_EPHY_Data_s in_data;
	int ret = 0;
	in_data.function_id = EPHY_FUNCTION_SET_MODE;
	in_data.ephy_private.set.set_mode = set_mode;
	in_data.ephy_private.set.parameter = parameter;

	ret = __ECNT_HOOK(ECNT_ETHER_PHY, ECNT_DRIVER_API, (struct ecnt_data *)&in_data);

	if (ret != ECNT_HOOK_ERROR)
		return ECNT_CONTINUE;
	else
		return ECNT_HOOK_ERROR;
}

#endif /*_TCETHERPHY_HOOK_H*/
