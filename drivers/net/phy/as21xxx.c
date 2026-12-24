// SPDX-License-Identifier: GPL-2.0
/*
 * Aeonsemi AS21XXxX PHY Driver
 *
 * Author: Christian Marangi <ansuelsmth@gmail.com>
 */

#include <linux/bitfield.h>
#include <linux/firmware.h>
#include <linux/module.h>
#include <linux/of.h>
#include <linux/phy.h>
#include <linux/debugfs.h>
#include <linux/hwmon.h>

#define VEND1_GLB_REG_CPU_RESET_ADDR_LO_BASEADDR 0x3
#define VEND1_GLB_REG_CPU_RESET_ADDR_HI_BASEADDR 0x4

#define VEND1_GLB_REG_CPU_CTRL		0xe
#define   VEND1_GLB_CPU_CTRL_MASK	GENMASK(4, 0)
#define   VEND1_GLB_CPU_CTRL_LED_POLARITY_MASK GENMASK(12, 8)
#define   VEND1_GLB_CPU_CTRL_LED_POLARITY(_n) FIELD_PREP(VEND1_GLB_CPU_CTRL_LED_POLARITY_MASK, \
							 BIT(_n))

#define VEND1_FW_START_ADDR		0x100

#define VEND1_GLB_REG_MDIO_INDIRECT_ADDRCMD 0x101
#define VEND1_GLB_REG_MDIO_INDIRECT_LOAD 0x102

#define VEND1_GLB_REG_MDIO_INDIRECT_STATUS 0x103

#define VEND1_PTP_CLK			0x142
#define   VEND1_PTP_CLK_EN		BIT(6)

/* 5 LED at step of 0x20
 * FE: Fast-Ethernet (10/100)
 * GE: Gigabit-Ethernet (1000)
 * NG: New-Generation (2500/5000/10000)
 */
#define VEND1_LED_REG(_n)		(0x1800 + ((_n) * 0x10))
#define   VEND1_LED_REG_A_EVENT		GENMASK(15, 11)
#define VEND1_LED_CONF			0x1881
#define   VEND1_LED_CONFG_BLINK		GENMASK(7, 0)

#define VEND1_SPEED_STATUS		0x4002
#define   VEND1_SPEED_MASK		GENMASK(7, 0)
#define   VEND1_SPEED_10000		FIELD_PREP_CONST(VEND1_SPEED_MASK, 0x3)
#define   VEND1_SPEED_5000		FIELD_PREP_CONST(VEND1_SPEED_MASK, 0x5)
#define   VEND1_SPEED_2500		FIELD_PREP_CONST(VEND1_SPEED_MASK, 0x9)
#define   VEND1_SPEED_1000		FIELD_PREP_CONST(VEND1_SPEED_MASK, 0x10)
#define   VEND1_SPEED_100		FIELD_PREP_CONST(VEND1_SPEED_MASK, 0x20)
#define   VEND1_SPEED_10		FIELD_PREP_CONST(VEND1_SPEED_MASK, 0x0)

#define VEND1_IPC_CMD			0x5801
#define   AEON_IPC_CMD_PARITY		BIT(15)
#define   AEON_IPC_CMD_SIZE		GENMASK(10, 6)
#define   AEON_IPC_CMD_OPCODE		GENMASK(5, 0)

#define IPC_CMD_NOOP			0x0  /* Do nothing */
#define IPC_CMD_INFO			0x1  /* Get Firmware Version */
#define IPC_CMD_SYS_CPU			0x2  /* SYS_CPU */
#define IPC_CMD_BULK_DATA		0xa  /* Pass bulk data in ipc registers. */
#define IPC_CMD_BULK_WRITE		0xc  /* Write bulk data to memory */
#define IPC_CMD_CFG_PARAM		0x1a /* Write config parameters to memory */
#define IPC_CMD_NG_TESTMODE		0x1b /* Set NG test mode and tone */
#define IPC_CMD_TEMP_MON		0x15 /* Temperature monitoring function */
#define IPC_CMD_LOG			0x13 /* FW log read / write */
#define IPC_CMD_DBG			0x16 /* Initiate a debug command */
#define IPC_CMD_POLL			0x17 /* Poll readiness after a debug command */
#define IPC_CMD_WBUF			0x18 /* Write data after a debug command */
#define IPC_CMD_RBUF			0x19 /* Read data after a debug command */
#define IPC_CMD_SET_LED			0x23 /* Set led */

#define VEND1_IPC_STS			0x5802
#define   AEON_IPC_STS_PARITY		BIT(15)
#define   AEON_IPC_STS_SIZE		GENMASK(14, 10)
#define   AEON_IPC_STS_OPCODE		GENMASK(9, 4)
#define   AEON_IPC_STS_STATUS		GENMASK(3, 0)
#define   AEON_IPC_STS_STATUS_RCVD	FIELD_PREP_CONST(AEON_IPC_STS_STATUS, 0x1)
#define   AEON_IPC_STS_STATUS_PROCESS	FIELD_PREP_CONST(AEON_IPC_STS_STATUS, 0x2)
#define   AEON_IPC_STS_STATUS_SUCCESS	FIELD_PREP_CONST(AEON_IPC_STS_STATUS, 0x4)
#define   AEON_IPC_STS_STATUS_ERROR	FIELD_PREP_CONST(AEON_IPC_STS_STATUS, 0x8)
#define   AEON_IPC_STS_STATUS_BUSY	FIELD_PREP_CONST(AEON_IPC_STS_STATUS, 0xe)
#define   AEON_IPC_STS_STATUS_READY	FIELD_PREP_CONST(AEON_IPC_STS_STATUS, 0xf)

#define VEND1_IPC_DATA0			0x5808
#define VEND1_IPC_DATA1			0x5809
#define VEND1_IPC_DATA2			0x580a
#define VEND1_IPC_DATA3			0x580b
#define VEND1_IPC_DATA4			0x580c
#define VEND1_IPC_DATA5			0x580d
#define VEND1_IPC_DATA6			0x580e
#define VEND1_IPC_DATA7			0x580f
#define VEND1_IPC_DATA(_n)		(VEND1_IPC_DATA0 + (_n))

/* Sub command of CMD_INFO */
#define IPC_INFO_VERSION		0x1

/* Sub command of CMD_SYS_CPU */
#define IPC_SYS_CPU_REBOOT		0x3
#define IPC_SYS_CPU_IMAGE_OFST		0x4
#define IPC_SYS_CPU_IMAGE_CHECK		0x5
#define IPC_SYS_CPU_PHY_ENABLE		0x6

/* Sub command of CMD_CFG_PARAM */
#define IPC_CFG_PARAM_DIRECT		0x4

/* CFG DIRECT sub command */
#define IPC_CFG_PARAM_DIRECT_NG_PHYCTRL	0x1
#define IPC_CFG_PARAM_DIRECT_CU_AN	0x2
#define IPC_CFG_PARAM_DIRECT_SDS_PCS	0x3
#define IPC_CFG_PARAM_DIRECT_AUTO_EEE	0x4
#define IPC_CFG_PARAM_DIRECT_SDS_PMA	0x5
#define IPC_CFG_PARAM_DIRECT_DPC_RA	0x6
#define IPC_CFG_PARAM_DIRECT_DPC_PKT_CHK 0x7
#define IPC_CFG_PARAM_DIRECT_DPC_SDS_WAIT_ETH 0x8
#define IPC_CFG_PARAM_DIRECT_WDT	0x9
#define IPC_CFG_PARAM_DIRECT_SDS_RESTART_AN 0xa
#define IPC_CFG_PARAM_DIRECT_TEMP_MON	0xb
#define IPC_CFG_PARAM_DIRECT_WOL	0xc

/* Sub command of CFG_PARAM_DIRECT_CU_AN */
#define IPC_CMD_CFG_CU_AN_RESTART	0xa
#define IPC_CMD_CFG_CU_AN_TOP_SPD	0xc

#define IPC_CFG_SPD_T10			0x2
#define IPC_CFG_SPD_T100		0x4
#define IPC_CFG_SPD_T1G			0x8
#define IPC_CFG_SPD_T2P5G		0x10
#define IPC_CFG_SPD_T5G			0x20
#define IPC_CFG_SPD_T10G		0x40

/* Sub command of CFG_PARAM_DIRECT_TEMP_MON */
#define IPC_CFG_PARAM_DIRECT_TEMP_MON_START	0x1
#define IPC_CFG_PARAM_DIRECT_TEMP_MON_STOP	0x2
#define IPC_CFG_PARAM_DIRECT_TEMP_MON_CONFIG	0x3
#define IPC_CFG_PARAM_DIRECT_TEMP_MON_GET	0x4

#define IPC_CFG_PARAM_DIRECT_TEMP_MON_ONCE		0x0
#define IPC_CFG_PARAM_DIRECT_TEMP_MON_CONTINUOUS	0x1

/* Sub command of CMD_TEMP_MON */
#define IPC_CMD_TEMP_MON_GET		0x4

/* Sub command of CMD_LOG */
#define IPC_CMD_LOG_SIZE		0x1
#define IPC_CMD_LOG_READ		0x2
#define IPC_CMD_LOG_CLEAN		0x3

/* Sub command of CMD_DBG */
#define IPC_CMD_DBG_KIND		GENMASK(15, 8)
#define IPC_CMD_DBG_OP			GENMASK(7, 0)

#define IPC_CMD_DBG_SYS			0x20

/* Sub command of CMD_DBG_SYS */
#define IPC_CMD_DBG_SYS_PWR_MODE	0x6 /* Enable or disable the optimized power mode */

#define AS21XXX_MDIO_AN_C22		0xffe0

#define PHY_ID_AS21XXX			0x75009410
#define PHY_ID_AS22XXX			0x750094A1
/* AS21xxx ID Legend
 * AS21x1xxB1
 *     ^ ^^
 *     | |J: Supports SyncE/PTP
 *     | |P: No SyncE/PTP support
 *     | 1: Supports 2nd Serdes
 *     | 2: Not 2nd Serdes support
 *     0: 10G, 5G, 2.5G
 *     5: 5G, 2.5G
 *     2: 2.5G
 */
#define PHY_ID_AS21011JB1		0x75009402
#define PHY_ID_AS21011PB1		0x75009412
#define PHY_ID_AS21010JB1		0x75009422
#define PHY_ID_AS21010PB1		0x75009432
#define PHY_ID_AS21511JB1		0x75009442
#define PHY_ID_AS21511PB1		0x75009452
#define PHY_ID_AS21510JB1		0x75009462
#define PHY_ID_AS21510PB1		0x75009472
#define PHY_ID_AS21210JB1		0x75009482
#define PHY_ID_AS21210PB1		0x75009492
#define PHY_VENDOR_AEONSEMI		0x75009400

#define AEON_MAX_LEDS			5
#define AEON_IPC_DELAY			10000
#define AEON_IPC_TIMEOUT		(AEON_IPC_DELAY * 100)
#define AEON_IPC_DATA_NUM_REGISTERS	8
#define AEON_IPC_DATA_MAX		(AEON_IPC_DATA_NUM_REGISTERS * sizeof(u16))

#define AEON_BOOT_ADDR			0x1000
#define AEON_CPU_BOOT_ADDR		0x2000
#define AEON_CPU_CTRL_FW_LOAD		(BIT(4) | BIT(2) | BIT(1) | BIT(0))
#define AEON_CPU_CTRL_FW_START		BIT(0)

#define AS22XXX_FIRMWARE		"aeonsemi/as22xxx_fw.bin"

struct as21xxx_priv {
	bool parity_status;
	/* Protect concurrent IPC access */
	struct mutex ipc_lock;
	/* Protect concurrent IPC_DBG commands */
	struct mutex ipc_dbg_lock;

#if IS_ENABLED(CONFIG_DEBUG_FS)
	struct dentry *debugfs_dir;
#endif
};

static int aeon_firmware_boot(struct phy_device *phydev, const u8 *data,
			      size_t size)
{
	int i, ret;
	u16 val;

	ret = phy_modify_mmd(phydev, MDIO_MMD_VEND1, VEND1_GLB_REG_CPU_CTRL,
			     VEND1_GLB_CPU_CTRL_MASK, AEON_CPU_CTRL_FW_LOAD);
	if (ret)
		return ret;

	ret = phy_write_mmd(phydev, MDIO_MMD_VEND1, VEND1_FW_START_ADDR,
			    AEON_BOOT_ADDR);
	if (ret)
		return ret;

	ret = phy_modify_mmd(phydev, MDIO_MMD_VEND1,
			     VEND1_GLB_REG_MDIO_INDIRECT_ADDRCMD,
			     0x3ffc, 0xc000);
	if (ret)
		return ret;

	val = phy_read_mmd(phydev, MDIO_MMD_VEND1,
			   VEND1_GLB_REG_MDIO_INDIRECT_STATUS);
	if (val > 1) {
		phydev_err(phydev, "wrong origin mdio_indirect_status: %x\n", val);
		return -EINVAL;
	}

	/* Firmware is always aligned to u16 */
	for (i = 0; i < size; i += 2) {
		val = data[i + 1] << 8 | data[i];

		ret = phy_write_mmd(phydev, MDIO_MMD_VEND1,
				    VEND1_GLB_REG_MDIO_INDIRECT_LOAD, val);
		if (ret)
			return ret;

		cond_resched();
	}

	ret = phy_write_mmd(phydev, MDIO_MMD_VEND1,
			    VEND1_GLB_REG_CPU_RESET_ADDR_LO_BASEADDR,
			    lower_16_bits(AEON_CPU_BOOT_ADDR));
	if (ret)
		return ret;

	ret = phy_write_mmd(phydev, MDIO_MMD_VEND1,
			    VEND1_GLB_REG_CPU_RESET_ADDR_HI_BASEADDR,
			    upper_16_bits(AEON_CPU_BOOT_ADDR));
	if (ret)
		return ret;

	return phy_modify_mmd(phydev, MDIO_MMD_VEND1, VEND1_GLB_REG_CPU_CTRL,
			      VEND1_GLB_CPU_CTRL_MASK, AEON_CPU_CTRL_FW_START);
}

static int aeon_firmware_load(struct phy_device *phydev, const char *fw_name)
{
	struct device *dev = &phydev->mdio.dev;
	const struct firmware *fw;
	int ret;

	ret = request_firmware(&fw, fw_name, dev);
	if (ret) {
		phydev_err(phydev, "failed to find FW file %s (%d)\n",
			   fw_name, ret);
		return ret;
	}

	ret = aeon_firmware_boot(phydev, fw->data, fw->size);

	release_firmware(fw);

	return ret;
}

static bool aeon_ipc_ready(u16 val, bool parity_status)
{
	u16 status;

	if (FIELD_GET(AEON_IPC_STS_PARITY, val) != parity_status)
		return false;

	status = val & AEON_IPC_STS_STATUS;

	return status != AEON_IPC_STS_STATUS_RCVD &&
	       status != AEON_IPC_STS_STATUS_PROCESS &&
	       status != AEON_IPC_STS_STATUS_BUSY;
}

static int aeon_ipc_wait_cmd(struct phy_device *phydev, bool parity_status)
{
	u16 val;

	/* Exit condition logic:
	 * - Wait for parity bit equal
	 * - Wait for status success, error OR ready
	 */
	return phy_read_mmd_poll_timeout(phydev, MDIO_MMD_VEND1, VEND1_IPC_STS, val,
					 aeon_ipc_ready(val, parity_status),
					 AEON_IPC_DELAY, AEON_IPC_TIMEOUT, false);
}

static int aeon_ipc_send_cmd(struct phy_device *phydev,
			     struct as21xxx_priv *priv,
			     u16 cmd, u16 *ret_sts)
{
	bool curr_parity;
	int ret;

	/* The IPC sync by using a single parity bit.
	 * Each CMD have alternately this bit set or clear
	 * to understand correct flow and packet order.
	 */
	curr_parity = priv->parity_status;
	if (priv->parity_status)
		cmd |= AEON_IPC_CMD_PARITY;

	/* Always update parity for next packet */
	priv->parity_status = !priv->parity_status;

	ret = phy_write_mmd(phydev, MDIO_MMD_VEND1, VEND1_IPC_CMD, cmd);
	if (ret)
		return ret;

	/* Wait for packet to be processed */
	usleep_range(AEON_IPC_DELAY, AEON_IPC_DELAY + 5000);

	/* With no ret_sts, ignore waiting for packet completion
	 * (ipc parity bit sync)
	 */
	if (!ret_sts)
		return 0;

	ret = aeon_ipc_wait_cmd(phydev, curr_parity);
	if (ret)
		return ret;

	ret = phy_read_mmd(phydev, MDIO_MMD_VEND1, VEND1_IPC_STS);
	if (ret < 0)
		return ret;

	*ret_sts = ret;
	if ((*ret_sts & AEON_IPC_STS_STATUS) != AEON_IPC_STS_STATUS_SUCCESS)
		return -EINVAL;

	return 0;
}

/* If ret_data is NULL, return 0 or negative error.
 * If ret_data not NULL, return number of Bytes received from IPC or
 * a negative error.
 */
static int aeon_ipc_send_msg(struct phy_device *phydev,
			     u16 opcode, u16 *data, unsigned int data_len,
			     u16 *ret_data)
{
	struct as21xxx_priv *priv = phydev->priv;
	unsigned int ret_size;
	u16 cmd, ret_sts;
	int ret;
	int i;

	/* IPC have a max of 8 register to transfer data,
	 * make sure we never exceed this.
	 */
	if (data_len > AEON_IPC_DATA_MAX)
		return -EINVAL;

	mutex_lock(&priv->ipc_lock);

	for (i = 0; i < DIV_ROUND_UP(data_len, sizeof(u16)); i++)
		phy_write_mmd(phydev, MDIO_MMD_VEND1, VEND1_IPC_DATA(i),
			      data[i]);

	cmd = FIELD_PREP(AEON_IPC_CMD_SIZE, data_len) |
	      FIELD_PREP(AEON_IPC_CMD_OPCODE, opcode);

	ret = aeon_ipc_send_cmd(phydev, priv, cmd, &ret_sts);
	if (ret) {
		phydev_err(phydev, "failed to send ipc msg for %x: %d\n",
			   opcode, ret);
		goto out;
	}

	if ((ret_sts & AEON_IPC_STS_STATUS) == AEON_IPC_STS_STATUS_ERROR) {
		ret = -EINVAL;
		goto out;
	}

	if (!ret_data)
		goto out;

	/* Prevent IPC from stack smashing the kernel.
	 * We can't trust IPC to return a good value and we always
	 * preallocate space for 16 Bytes.
	 */
	ret_size = FIELD_GET(AEON_IPC_STS_SIZE, ret_sts);
	if (ret_size > AEON_IPC_DATA_MAX) {
		ret = -EINVAL;
		goto out;
	}

	/* Read data from IPC data register for ret_size value from IPC */
	for (i = 0; i < DIV_ROUND_UP(ret_size, sizeof(u16)); i++) {
		ret = phy_read_mmd(phydev, MDIO_MMD_VEND1, VEND1_IPC_DATA(i));
		if (ret < 0)
			goto out;

		ret_data[i] = ret;
	}

	ret = ret_size;

out:
	mutex_unlock(&priv->ipc_lock);

	return ret;
}

static int aeon_ipc_noop(struct phy_device *phydev,
			 struct as21xxx_priv *priv, u16 *ret_sts)
{
	u16 cmd;

	cmd = FIELD_PREP(AEON_IPC_CMD_SIZE, 0) |
	      FIELD_PREP(AEON_IPC_CMD_OPCODE, IPC_CMD_NOOP);

	return aeon_ipc_send_cmd(phydev, priv, cmd, ret_sts);
}

/* Logic to sync parity bit with IPC.
 * We send 2 NOP cmd with same partity and we wait for IPC
 * to handle the packet only for the second one. This way
 * we make sure we are sync for every next cmd.
 */
static int aeon_ipc_sync_parity(struct phy_device *phydev,
				struct as21xxx_priv *priv)
{
	u16 ret_sts;
	int ret;

	mutex_lock(&priv->ipc_lock);

	/* Send NOP with no parity */
	aeon_ipc_noop(phydev, priv, NULL);

	/* Reset packet parity */
	priv->parity_status = false;

	/* Send second NOP with no parity */
	ret = aeon_ipc_noop(phydev, priv, &ret_sts);

	mutex_unlock(&priv->ipc_lock);

	/* We expect to return -EINVAL */
	if (ret != -EINVAL)
		return ret;

	if ((ret_sts & AEON_IPC_STS_STATUS) != AEON_IPC_STS_STATUS_READY) {
		phydev_err(phydev, "Invalid IPC status on sync parity: %x\n",
			   ret_sts);
		return -EINVAL;
	}

	return 0;
}

static int aeon_ipc_get_fw_version(struct phy_device *phydev)
{
	u16 ret_data[AEON_IPC_DATA_NUM_REGISTERS], data[1];
	char fw_version[AEON_IPC_DATA_MAX + 1];
	int ret;

	data[0] = IPC_INFO_VERSION;

	ret = aeon_ipc_send_msg(phydev, IPC_CMD_INFO, data,
				sizeof(data), ret_data);
	if (ret < 0)
		return ret;

	/* Make sure FW version is NULL terminated */
	memcpy(fw_version, ret_data, ret);
	fw_version[ret] = '\0';

	phydev_info(phydev, "Firmware Version: %s\n", fw_version);

	return 0;
}

static int aeon_dpc_ra_enable(struct phy_device *phydev)
{
	u16 data[2];

	data[0] = IPC_CFG_PARAM_DIRECT;
	data[1] = IPC_CFG_PARAM_DIRECT_DPC_RA;

	return aeon_ipc_send_msg(phydev, IPC_CMD_CFG_PARAM, data,
				 sizeof(data), NULL);
}

static int aeon_cu_an_top_speed(struct phy_device *phydev, u16 speed)
{
	u16 data[4];

	data[0] = IPC_CFG_PARAM_DIRECT;
	data[1] = IPC_CFG_PARAM_DIRECT_CU_AN;
	data[2] = IPC_CMD_CFG_CU_AN_TOP_SPD;
	data[3] = speed;

	return aeon_ipc_send_msg(phydev, IPC_CMD_CFG_PARAM, data,
				 sizeof(data), NULL);
}

static int aeon_cu_an_restart(struct phy_device *phydev)
{
	u16 data[3];

	data[0] = IPC_CFG_PARAM_DIRECT;
	data[1] = IPC_CFG_PARAM_DIRECT_CU_AN;
	data[2] = IPC_CMD_CFG_CU_AN_RESTART;

	return aeon_ipc_send_msg(phydev, IPC_CMD_CFG_PARAM, data,
				 sizeof(data), NULL);
}

static int aeon_ipc_dbg(struct phy_device *phydev, u8 dbg_kind, u8 dbg_cmd, u16 *wdata,
			u16 wdata_len, u16 *rdata)
{
	struct as21xxx_priv *priv = phydev->priv;
	u16 data_cmd[] = {
		FIELD_PREP(IPC_CMD_DBG_KIND, dbg_kind) |
		FIELD_PREP(IPC_CMD_DBG_OP, dbg_cmd),
		wdata_len,
		0
	};
	u16 data_poll[AEON_IPC_DATA_NUM_REGISTERS];
	int ret;

	mutex_lock(&priv->ipc_dbg_lock);

	ret = aeon_ipc_send_msg(phydev, IPC_CMD_DBG, data_cmd, sizeof(data_cmd), NULL);
	if (ret)
		goto out;
	ret = aeon_ipc_sync_parity(phydev, priv);
	if (ret)
		goto out;

	if (wdata_len) {
		ret = aeon_ipc_send_msg(phydev, IPC_CMD_WBUF, wdata, wdata_len, NULL);
		if (ret)
			goto out;
	}
	ret = aeon_ipc_sync_parity(phydev, priv);
	if (ret)
		goto out;

	ret = read_poll_timeout(aeon_ipc_send_msg, ret, data_poll[0], 1000, 100000, 0, phydev,
				IPC_CMD_POLL, NULL, 0, data_poll);
	if (ret)
		goto out;

	if (rdata) {
		ret = aeon_ipc_send_msg(phydev, IPC_CMD_RBUF, NULL, 0, rdata);
		if (ret)
			goto out;
	}
	ret = aeon_ipc_sync_parity(phydev, priv);
	if (ret)
		goto out;

out:
	mutex_unlock(&priv->ipc_dbg_lock);
	return ret;
}

static int aeon_ipc_pwr_mode_set(struct phy_device *phydev, bool pwr_mode)
{
	u16 data[] = { pwr_mode };
	int ret;

	ret = aeon_ipc_dbg(phydev, IPC_CMD_DBG_SYS, IPC_CMD_DBG_SYS_PWR_MODE, data, 1, NULL);
	if (ret)
		return ret;
	/* the setting only takes effect after the next autoneg */
	return phy_restart_aneg(phydev);
}

#ifdef CONFIG_HWMON
static int as21xxx_ipc_config_temp(struct phy_device *phydev)
{
	u16 data[4];

	data[0] = IPC_CFG_PARAM_DIRECT;
	data[1] = IPC_CFG_PARAM_DIRECT_TEMP_MON;
	data[2] = IPC_CFG_PARAM_DIRECT_TEMP_MON_CONFIG;
	data[3] = IPC_CFG_PARAM_DIRECT_TEMP_MON_CONTINUOUS;

	return aeon_ipc_send_msg(phydev, IPC_CMD_CFG_PARAM, data,
				 sizeof(data), NULL);
}

static int as21xxx_ipc_start_temp(struct phy_device *phydev)
{
	u16 data[3];

	data[0] = IPC_CFG_PARAM_DIRECT;
	data[1] = IPC_CFG_PARAM_DIRECT_TEMP_MON;
	data[2] = IPC_CFG_PARAM_DIRECT_TEMP_MON_START;

	return aeon_ipc_send_msg(phydev, IPC_CMD_CFG_PARAM, data,
				 sizeof(data), NULL);
}

static int as21xxx_get_temp(struct phy_device *phydev, long *temp)
{
	u16 ret_data[3], data[3];
	long extended;
	int ret;

	ret = aeon_ipc_sync_parity(phydev, phydev->priv);
	if (ret)
		return ret;

	data[0] = IPC_CFG_PARAM_DIRECT;
	data[1] = IPC_CFG_PARAM_DIRECT_TEMP_MON;
	data[2] = IPC_CFG_PARAM_DIRECT_TEMP_MON_GET;

	ret = aeon_ipc_send_msg(phydev, IPC_CMD_CFG_PARAM, data,
				sizeof(data), ret_data);
	if (ret < 0)
		return ret;

	if (ret != sizeof(ret_data))
		return -EIO;

	extended = (s32)ret_data[2] << 16 | ret_data[1];
	*temp = DIV_ROUND_CLOSEST(1000 * extended, 1 << 16);

	return 0;
}

static int as21xxx_hwmon_read(struct device *dev,
			      enum hwmon_sensor_types type,
			      u32 attr, int channel, long *temp)
{
	struct phy_device *phydev = dev_get_drvdata(dev);

	if (type == hwmon_temp && attr == hwmon_temp_input)
		return as21xxx_get_temp(phydev, temp);

	return -EOPNOTSUPP;
}

static umode_t as21xxx_hwmon_is_visible(const void *data,
					enum hwmon_sensor_types type,
					u32 attr, int channel)
{
	if (type == hwmon_temp && attr == hwmon_temp_input)
		return 0444;

	return 0;
}

static const struct hwmon_channel_info *as21xxx_hwmon_info[] = {
	HWMON_CHANNEL_INFO(chip, HWMON_C_REGISTER_TZ),
	HWMON_CHANNEL_INFO(temp, HWMON_T_INPUT),
	NULL
};

static const struct hwmon_ops as21xxx_hwmon_hwmon_ops = {
	.is_visible = as21xxx_hwmon_is_visible,
	.read = as21xxx_hwmon_read,
};

static const struct hwmon_chip_info as21xxx_hwmon_chip_info = {
	.ops = &as21xxx_hwmon_hwmon_ops,
	.info = as21xxx_hwmon_info,
};

static int as21xxx_hwmon_probe(struct phy_device *phydev)
{
	struct device *dev = &phydev->mdio.dev;
	struct device *hwmon_dev;
	char *hwmon_name;
	int ret, i;

	ret = as21xxx_ipc_config_temp(phydev);
	if (ret)
		return ret;

	ret = as21xxx_ipc_start_temp(phydev);
	if (ret)
		return ret;

	hwmon_name = devm_kstrdup(dev, dev_name(dev), GFP_KERNEL);
	if (!hwmon_name)
		return -ENOMEM;

	for (i = 0; i < strlen(hwmon_name); i++) {
		if (hwmon_is_bad_char(hwmon_name[i]))
			hwmon_name[i] = '_';
	}

	hwmon_dev = devm_hwmon_device_register_with_info(
		dev, hwmon_name, phydev, &as21xxx_hwmon_chip_info, NULL);
	return PTR_ERR_OR_ZERO(hwmon_dev);
}
#else
static int as21xxx_hwmon_probe(struct phy_device *phydev)
{
	return 0;
}
#endif

#if IS_ENABLED(CONFIG_DEBUG_FS)
static int aeon_ipc_log_size(struct phy_device *phydev)
{
	u16 query[] = { IPC_CMD_LOG_SIZE, };
	u16 reply[AEON_IPC_DATA_NUM_REGISTERS];
	int rv;

	rv = aeon_ipc_send_msg(phydev, IPC_CMD_LOG, query, sizeof(query), reply);
	if (rv < 0)
		return rv;
	else if (rv > sizeof(u16))
		return -EIO;

	return reply[0];
}

static int aeon_ipc_log_read(struct phy_device *phydev, u16 buf[AEON_IPC_DATA_NUM_REGISTERS],
			     u16 size)
{
	u16 query[] = { IPC_CMD_LOG_READ, size, };
	int rv;

	rv = aeon_ipc_send_msg(phydev, IPC_CMD_LOG, query, sizeof(query), buf);
	if (rv < 0)
		return rv;
	else if (rv > size)
		return -EIO;

	return rv;
}

static int aeon_log_open(struct inode *inode, struct file *file)
{
	file->private_data = inode->i_private;
	return nonseekable_open(inode, file);
}

static int aeon_log_release(struct inode *inode, struct file *file)
{
	return 0;
}

static ssize_t aeon_log_read(struct file *file, char __user *buf, size_t count, loff_t *ppos)
{
	struct phy_device *phydev = file->private_data;
	size_t remaining, chunk;
	int rv;

	if (!count)
		return 0;

	for (;;) {
		rv = aeon_ipc_log_size(phydev);
		if (rv < 0)
			return rv;
		else if (rv)
			break;
		/* wait for more data to be available */
		if (msleep_interruptible(1000))
			return -EINTR;
	}
	count = min_t(size_t, count, rv);

	for (remaining = count;
	     remaining > 0;
	     remaining -= chunk, buf += chunk) {
		u16 block[AEON_IPC_DATA_NUM_REGISTERS];

		chunk = min(remaining, sizeof(block));
		rv = aeon_ipc_log_read(phydev, block, chunk);
		if (rv < 0)
			break;
		if (copy_to_user(buf, block, chunk))
			return -EFAULT;
	}
	/* On error: If we already read some data, return it, otherwise
	 * return the error. This is done because the log is cleared on
	 * the PHY side, so all data that is not returned here is lost.
	 */
	if (count == remaining)
		return rv;

	return count - remaining;
}

static const struct file_operations aeon_log_fops = {
	.owner = THIS_MODULE,
	.llseek = no_llseek,
	.read = aeon_log_read,
	.open = aeon_log_open,
	.release = aeon_log_release,
};

static int aeon_pwr_mode_set(void *data, u64 val)
{
	struct phy_device *phydev = data;

	return aeon_ipc_pwr_mode_set(phydev, !!val);
}

DEFINE_DEBUGFS_ATTRIBUTE(aeon_pwr_mode_fops, NULL, aeon_pwr_mode_set, "%llu\n");

static int as21xxx_debugfs_init(struct phy_device *phydev)
{
	struct as21xxx_priv *priv = phydev->priv;
	struct dentry *entry;
	int rv = -ENOMEM;

	priv->debugfs_dir = debugfs_create_dir(dev_name(&phydev->mdio.dev), NULL);
	if (IS_ERR(priv->debugfs_dir)) {
		rv = PTR_ERR(priv->debugfs_dir);
		goto fail;
	}

	entry = debugfs_create_file("log", 0400, priv->debugfs_dir, phydev, &aeon_log_fops);
	if (IS_ERR(entry))
		phydev_err(phydev, "failed to create 'log' in debugfs: %pe", entry);

	entry = debugfs_create_file("pwr_mode", 0600, priv->debugfs_dir, phydev,
				    &aeon_pwr_mode_fops);
	if (IS_ERR(entry))
		phydev_err(phydev, "failed to create 'pwr_mode' in debugfs: %pe", entry);

	return 0;

fail:
	return rv;
}

static void as21xxx_debugfs_remove(struct phy_device *phydev)
{
	struct as21xxx_priv *priv = phydev->priv;

	debugfs_remove_recursive(priv->debugfs_dir);
}
#else
static inline int as21xxx_debugfs_init(struct phy_device *phydev)
{
	return 0;
}

static void as21xxx_debugfs_remove(struct phy_device *phydev)
{}
#endif

static int as21xxx_probe(struct phy_device *phydev)
{
	struct as21xxx_priv *priv;
	int ret;

	priv = devm_kzalloc(&phydev->mdio.dev,
			    sizeof(*priv), GFP_KERNEL);
	if (!priv)
		return -ENOMEM;
	phydev->priv = priv;

	ret = devm_mutex_init(&phydev->mdio.dev,
			      &priv->ipc_lock);
	if (ret)
		return ret;

	ret = devm_mutex_init(&phydev->mdio.dev,
			      &priv->ipc_dbg_lock);
	if (ret)
		return ret;

	/* Even if PHY declare support for Clause 22 register,
	 * Clause 45 register should be used for ANEG configuration
	 * and restart. Clear the C22 bit for devices_in_package to
	 * force C45 generic OPs in generic PHY ANGE OPs.
	 */
	phydev->c45_ids.devices_in_package &= ~BIT(0);

	ret = aeon_ipc_sync_parity(phydev, priv);
	if (ret)
		return ret;

	ret = aeon_ipc_get_fw_version(phydev);
	if (ret)
		return ret;

	/* Enable PTP clk if not already Enabled */
	ret = phy_set_bits_mmd(phydev, MDIO_MMD_VEND1, VEND1_PTP_CLK,
			       VEND1_PTP_CLK_EN);
	if (ret)
		return ret;

	ret = aeon_dpc_ra_enable(phydev);
	if (ret)
		return ret;

	ret = as21xxx_hwmon_probe(phydev);
	if (ret < 0) {
		phydev_err(phydev, "Failed to setup hwmon: %d\n", ret);
		return ret;
	}

	ret = as21xxx_debugfs_init(phydev);
	if (ret < 0)
		phydev_err(phydev, "Failed to create the debugfs directory: %d\n", ret);

	return ret;
}

static void as21xxx_remove(struct phy_device *phydev)
{
	as21xxx_debugfs_remove(phydev);
}

static int as22xxx_probe(struct phy_device *phydev)
{
	struct as21xxx_priv *priv;
	int ret = 0;

	priv = devm_kzalloc(&phydev->mdio.dev,
			    sizeof(*priv), GFP_KERNEL);
	if (!priv)
		return -ENOMEM;
	phydev->priv = priv;

	ret = aeon_firmware_load(phydev, AS22XXX_FIRMWARE);
	if (ret)
		return ret;

	ret = devm_mutex_init(&phydev->mdio.dev,
			      &priv->ipc_lock);
	if (ret)
		return ret;

	ret = devm_mutex_init(&phydev->mdio.dev,
			      &priv->ipc_dbg_lock);
	if (ret)
		return ret;

	/* Even if PHY declare support for Clause 22 register,
	 * Clause 45 register should be used for ANEG configuration
	 * and restart. Clear the C22 bit for devices_in_package to
	 * force C45 generic OPs in generic PHY ANGE OPs.
	 */
	phydev->c45_ids.devices_in_package &= ~BIT(0);

	ret = aeon_ipc_sync_parity(phydev, priv);
	if (ret)
		return ret;

	ret = aeon_ipc_get_fw_version(phydev);
	if (ret)
		return ret;

	ret = aeon_dpc_ra_enable(phydev);
	if (ret)
		return ret;

	ret = aeon_ipc_pwr_mode_set(phydev, true);
	if (ret)
		return ret;

	ret = as21xxx_hwmon_probe(phydev);
	if (ret < 0) {
		phydev_err(phydev, "Failed to setup hwmon: %d\n", ret);
		return ret;
	}

	ret = as21xxx_debugfs_init(phydev);
	if (ret < 0)
		phydev_err(phydev, "Failed to create the debugfs directory: %d\n", ret);

	return ret;
}

static int as21xxx_get_features(struct phy_device *phydev)
{
	int ret;

	ret = genphy_c45_pma_read_abilities(phydev);

	/* The PHY lies about supporting half duplex and 10baseT, but fails
	 * to negotiate them. Remove those link speeds. This was only tested
	 * with AN8831 (AS21010PB1).
	 */
	linkmode_clear_bit(ETHTOOL_LINK_MODE_100baseT_Half_BIT, phydev->supported);
	linkmode_clear_bit(ETHTOOL_LINK_MODE_10baseT_Full_BIT, phydev->supported);
	linkmode_clear_bit(ETHTOOL_LINK_MODE_10baseT_Half_BIT, phydev->supported);

	return ret;
}

static int as21xxx_read_link(struct phy_device *phydev, int *bmcr)
{
	int status;

	/* Normal C22 BMCR report inconsistent data, use
	 * the mapped C22 in C45 to have more consistent link info.
	 */
	*bmcr = phy_read_mmd(phydev, MDIO_MMD_AN,
			     AS21XXX_MDIO_AN_C22 + MII_BMCR);
	if (*bmcr < 0)
		return *bmcr;

	/* Autoneg is being started, therefore disregard current
	 * link status and report link as down.
	 */
	if (*bmcr & BMCR_ANRESTART) {
		phydev->link = 0;
		return 0;
	}

	status = phy_read_mmd(phydev, MDIO_MMD_AN, MDIO_STAT1);
	if (status < 0)
		return status;

	phydev->link = !!(status & MDIO_STAT1_LSTATUS);
	phydev->autoneg_complete = !!(status & MDIO_AN_STAT1_COMPLETE);

	/* Consider the case that autoneg was started and "aneg complete"
	 * bit has been reset, but "link up" bit not yet.
	 */
	if (phydev->autoneg == AUTONEG_ENABLE && !phydev->autoneg_complete)
		phydev->link = 0;

	return 0;
}

static int as21xxx_read_c22_lpa(struct phy_device *phydev)
{
	int lpagb, lpa;

	/* MII_STAT1000 are only filled in the mapped C22
	 * in C45, use that to fill lpagb values and check.
	 */
	lpagb = phy_read_mmd(phydev, MDIO_MMD_AN,
			     AS21XXX_MDIO_AN_C22 + MII_STAT1000);
	if (lpagb < 0)
		return lpagb;

	if (lpagb & LPA_1000MSFAIL) {
		int adv = phy_read_mmd(phydev, MDIO_MMD_AN,
				       AS21XXX_MDIO_AN_C22 + MII_CTRL1000);

		if (adv < 0)
			return adv;

		if (adv & CTL1000_ENABLE_MASTER)
			phydev_err(phydev, "Master/Slave resolution failed, maybe conflicting manual settings?\n");
		else
			phydev_err(phydev, "Master/Slave resolution failed\n");
		return -ENOLINK;
	}

	mii_stat1000_mod_linkmode_lpa_t(phydev->lp_advertising,
					lpagb);

	lpa = phy_read_mmd(phydev, MDIO_MMD_AN,
			   AS21XXX_MDIO_AN_C22 + MII_LPA);
	if (lpa < 0)
		return lpa;

	mii_lpa_mod_linkmode_lpa_t(phydev->lp_advertising, lpa);

	return 0;
}

static int as21xxx_read_status(struct phy_device *phydev)
{
	int bmcr, old_link = phydev->link;
	int speed;
	int ret;

	ret = as21xxx_read_link(phydev, &bmcr);
	if (ret)
		return ret;

	/* why bother the PHY if nothing can have changed */
	if (phydev->autoneg == AUTONEG_ENABLE && old_link && phydev->link)
		return 0;

	phydev->speed = SPEED_UNKNOWN;
	phydev->duplex = DUPLEX_UNKNOWN;
	phydev->pause = 0;
	phydev->asym_pause = 0;

	if (phydev->autoneg == AUTONEG_ENABLE) {
		if (!phydev->autoneg_complete) {
			mii_10gbt_stat_mod_linkmode_lpa_t(phydev->lp_advertising,
							  0);
			mii_stat1000_mod_linkmode_lpa_t(phydev->lp_advertising,
							0);
			mii_lpa_mod_linkmode_lpa_t(phydev->lp_advertising, 0);
			return 0;
		}

		ret = as21xxx_read_c22_lpa(phydev);
		if (ret)
			return ret;
		ret = phy_read_mmd(phydev, MDIO_MMD_AN, MDIO_AN_10GBT_STAT);
		if (ret < 0)
			return ret;
		mii_10gbt_stat_mod_linkmode_lpa_t(phydev->lp_advertising, ret);
	} else {
		linkmode_zero(phydev->lp_advertising);
	}

	speed = phy_read_mmd(phydev, MDIO_MMD_VEND1,
			     VEND1_SPEED_STATUS);
	if (speed < 0)
		return speed;

	switch (speed & VEND1_SPEED_MASK) {
	case VEND1_SPEED_10000:
		phydev->speed = SPEED_10000;
		phydev->duplex = DUPLEX_FULL;
		break;
	case VEND1_SPEED_5000:
		phydev->speed = SPEED_5000;
		phydev->duplex = DUPLEX_FULL;
		break;
	case VEND1_SPEED_2500:
		phydev->speed = SPEED_2500;
		phydev->duplex = DUPLEX_FULL;
		break;
	case VEND1_SPEED_1000:
		phydev->speed = SPEED_1000;
		if (bmcr & BMCR_FULLDPLX)
			phydev->duplex = DUPLEX_FULL;
		else
			phydev->duplex = DUPLEX_HALF;
		break;
	case VEND1_SPEED_100:
		phydev->speed = SPEED_100;
		phydev->duplex = DUPLEX_FULL;
		break;
	case VEND1_SPEED_10:
		phydev->speed = SPEED_10;
		phydev->duplex = DUPLEX_FULL;
		break;
	default:
		return -EINVAL;
	}

	if (phydev->autoneg == AUTONEG_ENABLE)
		phy_resolve_aneg_pause(phydev);

	return 0;
}

static int as21xxx_match_phy_device(struct phy_device *phydev,
				    const struct phy_driver *phydrv)
{
	struct as21xxx_priv *priv;
	const char *fw_name;
	u16 ret_sts;
	u32 phy_id;
	int ret;

	/* Skip PHY that are not AS21xxx */
	if (!phy_id_compare_vendor(phydev->c45_ids.device_ids[MDIO_MMD_PCS],
				   PHY_VENDOR_AEONSEMI))
		return genphy_match_phy_device(phydev, phydrv);

	/* Read PHY ID to handle firmware loaded or HW reset */
	ret = phy_read_mmd(phydev, MDIO_MMD_PCS, MII_PHYSID1);
	if (ret < 0)
		return ret;
	phy_id = ret << 16;

	ret = phy_read_mmd(phydev, MDIO_MMD_PCS, MII_PHYSID2);
	if (ret < 0)
		return ret;
	phy_id |= ret;

	/* With PHY ID not the generic AS21xxx one assume
	 * the firmware just loaded
	 */
	if (phy_id != PHY_ID_AS21XXX)
		return phy_id == phydrv->phy_id;

	/* Allocate temp priv and load the firmware */
	priv = kzalloc(sizeof(*priv), GFP_KERNEL);
	if (!priv)
		return -ENOMEM;

	mutex_init(&priv->ipc_lock);

	ret = of_property_read_string(phydev->mdio.dev.of_node, "firmware-name",
				      &fw_name);
	if (ret)
		return ret;

	ret = aeon_firmware_load(phydev, fw_name);
	if (ret)
		goto out;

	/* Sync parity... */
	ret = aeon_ipc_sync_parity(phydev, priv);
	if (ret)
		goto out;

	/* ...and send a third NOOP cmd to wait for firmware finish loading */
	ret = aeon_ipc_noop(phydev, priv, &ret_sts);
	if (ret)
		goto out;

out:
	mutex_destroy(&priv->ipc_lock);
	kfree(priv);

	/* Return can either be 0 or a negative error code.
	 * Returning 0 here means THIS is NOT a suitable PHY.
	 *
	 * For the specific case of the generic Aeonsemi PHY ID that
	 * needs the firmware the be loaded first to have a correct PHY ID,
	 * this is OK as a matching PHY ID will be found right after.
	 * This relies on the driver probe order where the first PHY driver
	 * probed is the generic one.
	 */
	return ret;
}

static int as21xxx_config_aneg(struct phy_device *phydev)
{
	bool changed = false;
	u16 speed;
	int ret;

	if (phydev->autoneg == AUTONEG_DISABLE)
		return genphy_c45_pma_setup_forced(phydev);

	/* Find the highest speed requested, and set it in the vendor
	 * IPC interface. The hardware seems to ignore the standard
	 * registers.
	 *
	 * We can't reject unsupported combinations with holes early, as
	 * setting the link mode from userspace is implemented in
	 * phy_ethtool_ksettings_set(), and does not reach the PHY driver.
	 */
	if (linkmode_test_bit(ETHTOOL_LINK_MODE_10000baseT_Full_BIT, phydev->advertising))
		speed = IPC_CFG_SPD_T10G;
	else if (linkmode_test_bit(ETHTOOL_LINK_MODE_5000baseT_Full_BIT, phydev->advertising))
		speed = IPC_CFG_SPD_T5G;
	else if (linkmode_test_bit(ETHTOOL_LINK_MODE_2500baseT_Full_BIT, phydev->advertising))
		speed = IPC_CFG_SPD_T2P5G;
	else if (linkmode_test_bit(ETHTOOL_LINK_MODE_1000baseT_Full_BIT, phydev->advertising))
		speed = IPC_CFG_SPD_T1G;
	else if (linkmode_test_bit(ETHTOOL_LINK_MODE_100baseT_Full_BIT, phydev->advertising))
		speed = IPC_CFG_SPD_T100;
	else
		speed = 0;

	/* Do not lie about the advertised modes. The IPC behind
	 * aeon_cu_an_top_speed() only supports setting a maximum speed,
	 * so add all supported modes with a lower speed back.
	 */
	switch (speed) {
	case IPC_CFG_SPD_T10G:
		linkmode_set_bit(ETHTOOL_LINK_MODE_10000baseT_Full_BIT, phydev->advertising);
		fallthrough;
	case IPC_CFG_SPD_T5G:
		linkmode_set_bit(ETHTOOL_LINK_MODE_5000baseT_Full_BIT, phydev->advertising);
		fallthrough;
	case IPC_CFG_SPD_T2P5G:
		linkmode_set_bit(ETHTOOL_LINK_MODE_2500baseT_Full_BIT, phydev->advertising);
		fallthrough;
	case IPC_CFG_SPD_T1G:
		linkmode_set_bit(ETHTOOL_LINK_MODE_1000baseT_Full_BIT, phydev->advertising);
		fallthrough;
	case IPC_CFG_SPD_T100:
		linkmode_set_bit(ETHTOOL_LINK_MODE_100baseT_Full_BIT, phydev->advertising);
	}

	ret = genphy_c45_an_config_aneg(phydev);
	if (ret < 0)
		return ret;
	if (ret > 0)
		changed = true;

	ret = aeon_cu_an_top_speed(phydev, speed);
	if (ret < 0)
		return ret;

	if (changed) {
		ret = aeon_cu_an_restart(phydev);
		if (ret < 0)
			return ret;
	}

	return genphy_c45_check_and_restart_aneg(phydev, changed);
}

static int as21xxx_read_mmd(struct phy_device *phydev, int devad,
			    u16 regnum)
{
	struct mii_bus *bus = phydev->mdio.bus;
	int val;

	val = __mdiobus_c45_read(bus, phydev->mdio.addr, devad,
				 regnum);

	/* FIXME: verify if it's actually ok to limit this to MII_BMSR */
	__mdiobus_write(bus, 0x0, MII_BMSR, 0x1);

	return val;
}

static struct phy_driver as21xxx_drivers[] = {
	{
		/* PHY expose in C45 as 0x7500 0x9410
		 * before firmware is loaded.
		 * This driver entry must be attempted first to load
		 * the firmware and thus update the ID registers.
		 */
		PHY_ID_MATCH_EXACT(PHY_ID_AS21XXX),
		.name		= "Aeonsemi AS21xxx",
		.match_phy_device = as21xxx_match_phy_device,
	},
	{
		PHY_ID_MATCH_EXACT(PHY_ID_AS21011JB1),
		.name		= "Aeonsemi AS21011JB1",
		.probe		= as21xxx_probe,
		.remove		= as21xxx_remove,
		.get_features	= as21xxx_get_features,
		.match_phy_device = as21xxx_match_phy_device,
		.config_aneg	= as21xxx_config_aneg,
		.read_status	= as21xxx_read_status,
		.read_mmd	= as21xxx_read_mmd,
		.flags = PHY_DETACH_NO_HW_RESET,
	},
	{
		PHY_ID_MATCH_EXACT(PHY_ID_AS21011PB1),
		.name		= "Aeonsemi AS21011PB1",
		.probe		= as21xxx_probe,
		.remove		= as21xxx_remove,
		.get_features	= as21xxx_get_features,
		.match_phy_device = as21xxx_match_phy_device,
		.config_aneg	= as21xxx_config_aneg,
		.read_status	= as21xxx_read_status,
		.read_mmd	= as21xxx_read_mmd,
		.flags = PHY_DETACH_NO_HW_RESET,
	},
	{
		PHY_ID_MATCH_EXACT(PHY_ID_AS21010PB1),
		.name		= "Aeonsemi AS21010PB1",
		.probe		= as21xxx_probe,
		.remove		= as21xxx_remove,
		.get_features	= as21xxx_get_features,
		.match_phy_device = as21xxx_match_phy_device,
		.config_aneg	= as21xxx_config_aneg,
		.read_status	= as21xxx_read_status,
		.read_mmd	= as21xxx_read_mmd,
		.flags = PHY_DETACH_NO_HW_RESET,
	},
	{
		PHY_ID_MATCH_EXACT(PHY_ID_AS21010JB1),
		.name		= "Aeonsemi AS21010JB1",
		.probe		= as21xxx_probe,
		.remove		= as21xxx_remove,
		.get_features	= as21xxx_get_features,
		.match_phy_device = as21xxx_match_phy_device,
		.config_aneg	= as21xxx_config_aneg,
		.read_status	= as21xxx_read_status,
		.read_mmd	= as21xxx_read_mmd,
		.flags = PHY_DETACH_NO_HW_RESET,
	},
	{
		PHY_ID_MATCH_EXACT(PHY_ID_AS21210PB1),
		.name		= "Aeonsemi AS21210PB1",
		.probe		= as21xxx_probe,
		.remove		= as21xxx_remove,
		.get_features	= as21xxx_get_features,
		.match_phy_device = as21xxx_match_phy_device,
		.config_aneg	= as21xxx_config_aneg,
		.read_status	= as21xxx_read_status,
		.read_mmd	= as21xxx_read_mmd,
		.flags = PHY_DETACH_NO_HW_RESET,
	},
	{
		PHY_ID_MATCH_EXACT(PHY_ID_AS21510JB1),
		.name		= "Aeonsemi AS21510JB1",
		.probe		= as21xxx_probe,
		.remove		= as21xxx_remove,
		.get_features	= as21xxx_get_features,
		.match_phy_device = as21xxx_match_phy_device,
		.config_aneg	= as21xxx_config_aneg,
		.read_status	= as21xxx_read_status,
		.read_mmd	= as21xxx_read_mmd,
		.flags = PHY_DETACH_NO_HW_RESET,
	},
	{
		PHY_ID_MATCH_EXACT(PHY_ID_AS21510PB1),
		.name		= "Aeonsemi AS21510PB1",
		.probe		= as21xxx_probe,
		.remove		= as21xxx_remove,
		.get_features	= as21xxx_get_features,
		.match_phy_device = as21xxx_match_phy_device,
		.config_aneg	= as21xxx_config_aneg,
		.read_status	= as21xxx_read_status,
		.read_mmd	= as21xxx_read_mmd,
		.flags = PHY_DETACH_NO_HW_RESET,
	},
	{
		PHY_ID_MATCH_EXACT(PHY_ID_AS21511JB1),
		.name		= "Aeonsemi AS21511JB1",
		.probe		= as21xxx_probe,
		.remove		= as21xxx_remove,
		.get_features	= as21xxx_get_features,
		.match_phy_device = as21xxx_match_phy_device,
		.config_aneg	= as21xxx_config_aneg,
		.read_status	= as21xxx_read_status,
		.read_mmd	= as21xxx_read_mmd,
		.flags = PHY_DETACH_NO_HW_RESET,
	},
	{
		PHY_ID_MATCH_EXACT(PHY_ID_AS21210JB1),
		.name		= "Aeonsemi AS21210JB1",
		.probe		= as21xxx_probe,
		.remove		= as21xxx_remove,
		.get_features	= as21xxx_get_features,
		.match_phy_device = as21xxx_match_phy_device,
		.config_aneg	= as21xxx_config_aneg,
		.read_status	= as21xxx_read_status,
		.read_mmd	= as21xxx_read_mmd,
		.flags = PHY_DETACH_NO_HW_RESET,
	},
	{
		PHY_ID_MATCH_EXACT(PHY_ID_AS21511PB1),
		.name		= "Aeonsemi AS21511PB1",
		.probe		= as21xxx_probe,
		.remove		= as21xxx_remove,
		.get_features	= as21xxx_get_features,
		.match_phy_device = as21xxx_match_phy_device,
		.config_aneg	= as21xxx_config_aneg,
		.read_status	= as21xxx_read_status,
		.read_mmd	= as21xxx_read_mmd,
		.flags = PHY_DETACH_NO_HW_RESET,
	},
	{
		PHY_ID_MATCH_EXACT(PHY_ID_AS22XXX),
		.name		= "Aeonsemi AS22XXX",
		.probe		= as22xxx_probe,
		.remove		= as21xxx_remove,
		.config_aneg	= as21xxx_config_aneg,
		.read_status	= as21xxx_read_status,
		.flags = PHY_DETACH_NO_HW_RESET,
	},
};
module_phy_driver(as21xxx_drivers);

static struct mdio_device_id __maybe_unused as21xxx_tbl[] = {
	{ PHY_ID_MATCH_VENDOR(PHY_VENDOR_AEONSEMI) },
	{ }
};
MODULE_DEVICE_TABLE(mdio, as21xxx_tbl);

MODULE_DESCRIPTION("Aeonsemi AS21xxx PHY driver");
MODULE_AUTHOR("Christian Marangi <ansuelsmth@gmail.com>");
MODULE_LICENSE("GPL");
MODULE_FIRMWARE(AS22XXX_FIRMWARE);
