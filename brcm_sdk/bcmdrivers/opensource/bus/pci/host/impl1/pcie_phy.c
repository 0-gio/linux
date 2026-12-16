/*
   Copyright (c) 2025 Broadcom
   All Rights Reserved

   <:label-BRCM:2025:DUAL/GPL:standard

   Unless you and Broadcom execute a separate written software license
   agreement governing use of this software, this software is licensed
   to you under the terms of the GNU General Public License version 2
   (the "GPL"), available at http://www.broadcom.com/licenses/GPLv2.php,
   with the following added to such license:

   As a special exception, the copyright holders of this software give
   you permission to link this software with independent modules, and
   to copy and distribute the resulting executable under terms of your
   choice, provided that you also meet, for each linked independent
   module, the terms and conditions of the license of that module.
   An independent module is a module which is not derived from this
   software.  The special exception does not apply to any modifications
   of the software.

   Not withstanding the above, under no circumstances may you combine
   this software in any way with any other Broadcom software provided
   under a license other than the GPL, without Broadcom's express prior
   written consent.

   :>
 */
#include <linux/device.h>
#include <linux/firmware.h>
#include <linux/iopoll.h>
#include <linux/mfd/syscon.h>
#include <linux/module.h>
#include <linux/phy.h>
#include <linux/phy/phy.h>
#include <linux/platform_device.h>
#include <linux/regmap.h>
#include <linux/of_device.h>
#include <linux/bitfield.h>
#include <linux/pci.h>

#include <pmc_core_api.h>
#include "pcie_hcd.h"
#include "pcie-bcm963xx.h"
#include "pcie_phy.h"
#include "pcie_phy_dev.h"

/*
 * +-----------------------------------------------------
 *  Defines
 * +-----------------------------------------------------
 */
/* Misc constants and masks */
#define PMI_RETRY                           3
#define PMI_DEV_ID                          1
#define MDIO_PORT_ID                        0
#define MDIO_ADDR_REG                       0x1F

/* pram interface */
#define SERDES_PRAM_INTF_ENABLE             SERDES_PRAM_CTRL_INTF_EN
#define SERDES_PRAM_INTF_DISABLE            0

#define SERDES_PONCODE_DEF                  0xA

#define PCIE_PHY_READ_SLEEP_USECS           100
#define PCIE_PHY_READ_TIMEOUT_USECS         5000

#define SERDES_NAME_LEN_MAX                 16

/* microcode */
#define UC_CMD_CALC_CRC 20
#define UC_CMD_READY_TIMEOUT 100
#define UC_DSC_READY_FOR_CMD 0x80

/*
 * +-----------------------------------------------------
 *  Macros
 * +-----------------------------------------------------
 */
#define pcie_phy_read_poll_timeout(phc, reg, val, cond)               \
	read_poll_timeout(pcie_hcd_read_reg, val, cond,                   \
	    PCIE_PHY_READ_SLEEP_USECS, PCIE_PHY_READ_TIMEOUT_USECS,       \
	    false, phc, reg);

/*
 * Call external phy device operation if exists, otherwise call internal phy
 * device operation
 */
#define PCIE_PHY_OPS(op)                                    \
int noinline pcie_phy_ops_##op(struct pcie_phy *phydev)     \
{                                                           \
	int rc = 0;                                             \
	if (phydev->ext_phy && (phydev->ext_phy->ops)->op) {    \
	    rc = phy_##op(phydev->ext_phy);                     \
	} else if ((phydev->ops)->op) {                         \
	    rc = (phydev->ops)->op(phydev);                     \
	}                                                       \
	return rc;                                              \
}

PCIE_PHY_OPS(init);
PCIE_PHY_OPS(exit);
PCIE_PHY_OPS(power_on);
PCIE_PHY_OPS(power_off);

/*
 * +-----------------------------------------------------
 *  Structures
 * +-----------------------------------------------------
 */
/*
 * VTMON code to rescal PONCODE table entry
 * @poncode:  . Rescal PONCODE
 * @vcode:      VTMON Code
 */
struct rescal_entry {
	u16 vcode;
	u8 poncode;
};

/*
 * +-----------------------------------------------------
 *  Local Function prototype
 * +-----------------------------------------------------
 */
static int pcie_phy_merlin8_power_on(struct pcie_phy *phy);
static int pcie_phy_merlin8_power_off(struct pcie_phy *phy);
static int pcie_phy_merlin8_init(struct pcie_phy *phy);
static int pcie_phy_merlin8_exit(struct pcie_phy *phy);

static u32 pmi_prepare_addr_reg(u16 reg, u16 block, u16 lane, u16 lane_offset,
	u16 cast);
static s32 pmi_read_compare(struct pcie_hc_core *phc, u16 reg, u16 block,
	u16 lane, u16 lane_offset, u16 cast, u16 cmp, u16 retry);

/*
 * +-----------------------------------------------------
 *  external Function prototype
 * +-----------------------------------------------------
 */

/*
 * +-----------------------------------------------------
 *  Global variables
 * +-----------------------------------------------------
 */
static char pcie_phy_serdes_name[PCIE_PHY_SERDES_MAX][SERDES_NAME_LEN_MAX] = {
	"Viper", "BlackShark", "Merlin8", "Merlin8-ext"
};
static char pcie_phy_process_name[PCIE_PHY_PROCESS_MAX][SERDES_NAME_LEN_MAX] = {
	"28HPM", "16FFC", "8NM"
};

static char pcie_phy_freq_name[PCIE_PHY_FREQ_MAX][SERDES_NAME_LEN_MAX] = {
	"50MHz", "80MHz"
};

/* merlin8 (external phy) device oeprations */
const struct pcie_phy_ops pcie_phy_merlin8_ext_ops = {
	.init = pcie_phy_merlin8_init,
	.exit = pcie_phy_merlin8_exit,
	.power_on = NULL,
	.power_off = NULL,
};

/* merlin8 device oeprations */
const struct pcie_phy_ops pcie_phy_merlin8_ops = {
	.init = pcie_phy_merlin8_init,
	.exit = pcie_phy_merlin8_exit,
	.power_on = pcie_phy_merlin8_power_on,
	.power_off = pcie_phy_merlin8_power_off,
};

/* phy serdes device oeprations table */
struct pcie_phy pcie_phy_devs[PCIE_PHY_SERDES_MAX] = {
	{ .serdes = PCIE_PHY_VIPER,       .ops = NULL, },
	{ .serdes = PCIE_PHY_BLACKSHARK,  .ops = NULL, },
	{ .serdes = PCIE_PHY_MERLIN8,     .ops = &pcie_phy_merlin8_ops, },
	{ .serdes = PCIE_PHY_MERLIN8_EXT, .ops = &pcie_phy_merlin8_ext_ops, },
};

/*
 * 68375 A0 Variation table provided by PHY team based on the following
 *  parameters
 *
 * PCIE_AVDD0P75    0.75
 * RREF             4530
 * LSB              0.00087890625
 * R                2400
 * Parasitic        0.021
 */
static struct rescal_entry rescal_table[] = {
	/*
	 * R variation (%) Compensate (%)   Measured V  Convert to LSB
	 * ADC Code (DEC)  ADC Code (HEX)   PON CODE
	 */
	{ /* 0.233  -0.233  0.5122925221  582.8750474  583  */ 0x247, 0b0000},
	{ /* 0.194  -0.194  0.5045708186  574.0894648  574  */ 0x23E, 0b0001},
	{ /* 0.156  -0.156  0.4972591982  565.7704656  566  */ 0x236, 0b0010},
	{ /* 0.121  -0.121  0.4907025122  558.3104139  558  */ 0x22E, 0b0011},
	{ /* 0.088  -0.088  0.4846706555  551.4475013  551  */ 0x227, 0b0100},
	{ /* 0.057  -0.057  0.4791324854  545.1462945  545  */ 0x221, 0b0101},
	{ /* 0.028  -0.028  0.4740603252  539.3753034  539  */ 0x21B, 0b0110},
	{ /* 0.000   0.000  0.4692597403  533.9133045  534  */ 0x216, 0b0111},
	{ /* -0.026  0.026  0.4648846748  528.9354522  529  */ 0x211, 0b1000},
	{ /* -0.051  0.051  0.4607508933  524.2321275  524  */ 0x20C, 0b1001},
	{ /* -0.075  0.075  0.4568481013  519.7916174  520  */ 0x208, 0b1010},
	{ /* -0.098  0.098  0.4531668062  515.6031218  516  */ 0x204, 0b1011},
	{ /* -0.11   0.11   0.4512685571  513.4433361  513  */ 0x201, 0b1100},
	{ /* -0.14   0.14   0.4465887696  508.1187779  508  */ 0x1FC, 0b1101},
	{ /* -0.159  0.159  0.4436725751  504.8007965  505  */ 0x1F9, 0b1110},
	{ /* -0.178  0.178  0.4407925298  501.523945   502  */ 0x1F6, 0b1111}
};

/*
 * +-----------------------------------------------------
 *  Local inline functions
 * +-----------------------------------------------------
 */

/*
 * +-----------------------------------------------------
 *  Local Functions
 * +-----------------------------------------------------
 */
/*
 * Function pmi_prepare_addr_reg (reg, block, lane, lane_offset, cast)
 *
 *   Parameters:
 *    reg  ... PHY register corresponding to the given block
 *    block... PHY register block
 *    lane ... Lane number (0,1)
 *    lane_offset... 0 (always) as #lane never exceeds 1
 *    cast ... Unicast (0) broadcast (0xF)
 *
 *   Description:
 *    return PMI_ADDRESS_REG value to be written based on input paramters
 *
 *   Return: register value to be written
 */
static u32 pmi_prepare_addr_reg(u16 reg, u16 block, u16 lane, u16 lane_offset,
	u16 cast)
{
	u32 pmi_addr;

	pmi_addr = RC_DL_SERDES_PMI_ADDR_REG_ADDR(reg) |
	            RC_DL_SERDES_PMI_ADDR_BLOCK_ADDR(block) |
	            RC_DL_SERDES_PMI_ADDR_LANE_NUM(lane) |
	            RC_DL_SERDES_PMI_ADDR_LANE_OFFSET(lane_offset) |
	            RC_DL_SERDES_PMI_ADDR_UNICAST_BCAST(cast) |
	            RC_DL_SERDES_PMI_ADDR_DEV_ID(PMI_DEV_ID);

	return pmi_addr;
}

/*
 * Function pcie_phy_pmi_write (phc, reg, block, lane, lane_offset, cast, data)
 *
 *   Parameters:
 *    phc  ... Pointer to PCI host controller data structure
 *    reg  ... PHY register corresponding to the given block
 *    block... PHY register block
 *    lane ... Lane number (0,1)
 *    lane_offset... 0 (always) as #lane never exceeds 1
 *    cast ... unicast (0) broadcast (0xF)
 *    data ... data value to be written to the register
 *
 *   Description:
 *    Write PHY register contents using PMI interface
 *
 *   Return: 0 - on success, -ve on failure
 */
int pcie_phy_pmi_write(struct pcie_hc_core *phc, u16 reg, u16 block, u16 lane,
	u16 lane_offset, u16 cast, u16 data)
{
	int rc;
	u32 pmi_addr, pmi_cmd, pmi_data;

	pmi_addr = pmi_prepare_addr_reg(reg, block, lane, lane_offset, cast);

	/* Serdes PMI address cycle */
	pcie_hcd_write_reg(pmi_addr, phc, RC_DL_SERDES_PMI_ADDR_REG);

	/* Serdes PMI write command cycle */
	pmi_cmd = data;
	pmi_cmd |= RC_DL_SERDES_PMI_WDATA_WCMD;
	pcie_hcd_write_reg(pmi_cmd, phc, RC_DL_SERDES_PMI_WDATA_REG);

	/* Poll for the write complete */
	rc = pcie_phy_read_poll_timeout(phc, RC_DL_SERDES_PMI_WDATA_REG, pmi_data,
	                ((pmi_data & RC_DL_SERDES_PMI_WDATA_WCMD) == 0));
	if (rc) {
	    HCD_ERROR("Phy [%d] pmi write(0x%x,0x%x,0x%x) error: %d\n",
	        phc->info.id, block, reg, data, rc);
	} else {
	    HCD_LOG_MDIO("Phy [%d]  pmi_write(0x%x, 0x%x, 0x%x, 0x%x, 0x%x)\n",
	        phc->info.id, block, reg, lane, cast, data);
	}

	return rc;
}

/*
 * Function pcie_phy_pmi_read (phc, reg, block, lane, lane_offset, cast, data)
 *
 *   Parameters:
 *    phc  ... Pointer to PCI host controller data structure
 *    reg  ... PHY register corresponding to the given block
 *    block... PHY register block
 *    lane ... Lane number (0,1)
 *    lane_offset... 0 (always) as #lane never exceeds 1
 *    cast ... unicast (0) broadcast (0xF)
 *    data ... pointer to the location where read information is stored
 *
 *   Description:
 *     Read PHY register contents using PMI interface
 *
 *   Return: 0 - on success, -ve on failure
 */
int pcie_phy_pmi_read(struct pcie_hc_core *phc, u16 reg, u16 block, u16 lane,
	u16 lane_offset, u16 cast, u16 *data)
{
	int rc;
	u32 pmi_addr, pmi_cmd, pmi_data;

	pmi_addr = pmi_prepare_addr_reg(reg, block, lane, lane_offset, cast);

	/* Serdes PMI address cycle */
	pcie_hcd_write_reg(pmi_addr, phc, RC_DL_SERDES_PMI_ADDR_REG);

	/* Serdes PMI command cycle */
	pmi_cmd = RC_DL_SERDES_PMI_WDATA_RCMD;
	pcie_hcd_write_reg(pmi_cmd, phc, RC_DL_SERDES_PMI_WDATA_REG);
	rc = pcie_phy_read_poll_timeout(phc, RC_DL_SERDES_PMI_WDATA_REG, pmi_data,
	                ((pmi_data & RC_DL_SERDES_PMI_WDATA_WCMD) == 0));
	if (rc)
	    goto err_pmi_read;

	/* Serdes PMI read cycle */
	rc = pcie_phy_read_poll_timeout(phc, RC_DL_SERDES_PMI_RDATA_REG, pmi_data,
	                (pmi_data & RC_DL_SERDES_PMI_RDATA_VALID));
	if (rc)
	    goto err_pmi_read;

	*data = (u16)(pmi_data & RC_DL_SERDES_PMI_RDATA_DATA_MASK);

	HCD_LOG_MDIO("Phy [%d]  pmi_read(0x%x, 0x%x, 0x%x, 0x%x) = 0x%x\n",
	    phc->info.id, block, reg, lane, cast, *data);


	return rc;

err_pmi_read:
	HCD_ERROR("Phy [%d] pmi read(0x%x, 0x%x) error: %d\n", phc->info.id, block,
	    reg, rc);

	return rc;
}

/*
 * Function pmi_read_compare (phc, reg, block, lane, lane_offset, cast, cmp,
 *                            retry)
 *
 *   Parameters:
 *    phc   ... Pointer to PCIe host controller data structure
 *    reg   ... PHY register corresponding to the given block
 *    block ... PHY register block
 *    lane  ... Lane number (0,1)
 *    lane_offset... 0 (always) as #lane never exceeds 1
 *    cast  ... Unicast (0) broadcast (0xF)
 *    cmp   ... Register value to compare against
 *    retry ... Number of read retries on comparison failure
 *
 *   Description:
 *    Read the register for matching value until the specified number of retries
 *
 *   Return: 0 - on success, -ve on failure
 */
static s32 pmi_read_compare(struct pcie_hc_core *phc, u16 reg, u16 block,
	u16 lane, u16 lane_offset, u16 cast, u16 cmp, u16 retry)
{
	u16 data;
	s32 result;

	HCD_FN_ENT();
	do {
	    result = pcie_phy_pmi_read(phc, reg, block, lane, lane_offset,
	                cast, &data);
	    if (result != 0) {
	        HCD_ERROR("Phy [%d] %s error: %d\n", phc->info.id, __func__,
	            result);
	        return result;
	    }

	    if (data & cmp)
	        break;
	} while (--retry);

	result = result || !(data & cmp);

	HCD_FN_EXT();
	return result;
}

/*
 * Function get_rescal_poncode (phc)
 *
 *   Parameters:
 *    phc   ... Pointer to PCIe host controller data structure
 *
 *   Description:
 *    Read VTMON code and covnvert it to Rescal PONCODE
 *
 *   Return: rescal poncode
 */
static u8 get_rescal_poncode(struct pcie_hc_core *phc)
{
	size_t rescal_table_size = ARRAY_SIZE(rescal_table);
	u8 poncode = rescal_table[rescal_table_size/2].poncode;
	u16 curr_diff = USHRT_MAX;
	int vtmon, i;

	HCD_FN_ENT();

	if (GetRCalSetting_1UM_VERT(&vtmon) == kPMC_NO_ERROR) {
	    u16 vcode = (u16)vtmon;

	    if ((vcode > rescal_table[0].vcode) ||
	        (vcode < rescal_table[rescal_table_size -1].vcode)) {
	        HCD_ERROR("Phy [%d] vtmon code [0x%x] out of range [0x%x - 0x%x]\n",
	            phc->info.id, vcode, rescal_table[0].vcode,
	            rescal_table[rescal_table_size -1].vcode);
	    }

	    for (i = 0; i < rescal_table_size; i++) {
	        s32 diff = abs(rescal_table[i].vcode - vcode);

	        if (diff < curr_diff) {
	            curr_diff = diff;
	            poncode = rescal_table[i].poncode;
	        }
	    }

	    HCD_LOG("Phy [%d] VCODE [0x%x] => PONCODE [0x%x]\n", phc->info.id,
	        vcode, poncode);
	}

	HCD_FN_EXT();
	return poncode;
}

/*
 * +-----------------------------------------------------
 *  Merlin8 PHY device functions
 * +-----------------------------------------------------
 */
/*
 * Function merlin8_enable_tx_dcc (phc, enable)
 *
 *   Parameters:
 *    phc   ... Pointer to PCIe host controller data structure
 *    enable ... flag to enable (1) or disable (0)
 *
 *   Description:
 *    enable/disable tx dcc
 *
 *   Return: 0 - on success, -ve on failure
 */
static int merlin8_enable_tx_dcc(struct pcie_hc_core *phc, u16 enable)
{
	int lane;
	s32 result;
	u16 data;

	HCD_FN_ENT();

	for (lane = 0; lane < phc->res.link_width; lane++) {
	    result = pcie_phy_pmi_read(phc, REG_TX_CTRL_2, BLK_AMS8_TX, lane,
	                0, 0, &data);
	    if (result)
	        return result;

	    data = (data & ~TX_CTRL_2_DCC_EN) | (enable << TX_CTRL_2_DCC_EN_SHIFT);
	    result = pcie_phy_pmi_write(phc, REG_TX_CTRL_2, BLK_AMS8_TX, lane,
	                0, 0, data);
	    if (result)
	        return result;
	}

	HCD_FN_EXT();
	return result;
}

/*
 * Function merlin8_init_microcontroller (phc)
 *
 *   Parameters:
 *    phc   ... Pointer to PCIe host controller data structure
 *
 *   Description:
 *    Initialize PHY microcontroller
 *
 *   Return: 0 - on success, -ve on failure
 */
static int merlin8_init_microcontroller(struct pcie_hc_core *phc)
{
	s32 result;

	HCD_FN_ENT();

	/* Enable the clk to the microcontroller: set 'micro_master_clk_en' */
	result = pcie_phy_pmi_write(phc, REG_CLOCK_CONTROL0, BLK_MICRO_A_COM,
	            0, 0, 0, 1);
	if (result)
	    return result;

	/* De-assert the rst to the microcontroller: set 'micro_master_rstb' */
	result = pcie_phy_pmi_write(phc, REG_RESET_CONTROL0, BLK_MICRO_A_COM,
	            0, 0, 0, 1);

	HCD_FN_EXT();
	return result;
}

/*
 * Function merlin8_zero_pram_mem (phc)
 *
 *   Parameters:
 *    phc   ... Pointer to PCIe host controller data structure
 *
 *   Description:
 *    Zero out PRAM memories (including data and code)
 *
 *   Return: 0 - on success, -ve on failure
 */
static int merlin8_zero_pram_mem(struct pcie_hc_core *phc)
{
	s32 result;

	HCD_FN_ENT();

	result = pcie_phy_pmi_write(phc, REG_AHB_CONTROL0, BLK_MICRO_A_COM,
	            0, 0, 0, 0x0100);
	if (result)
	    return result;

	result = pmi_read_compare(phc, REG_AHB_STATUS0, BLK_MICRO_A_COM, 0,
	            0, 0, BIT(0), PMI_RETRY);
	if (result)
	    return result;

	result = pcie_phy_pmi_write(phc, REG_AHB_CONTROL0, BLK_MICRO_A_COM,
	            0, 0, 0, 0x0200);
	if (result)
	    return result;

	result = pmi_read_compare(phc, REG_AHB_STATUS0, BLK_MICRO_A_COM, 0,
	            0, 0, BIT(0), PMI_RETRY);
	if (result)
	    return result;

	result = pcie_phy_pmi_write(phc, REG_AHB_CONTROL0, BLK_MICRO_A_COM,
	            0, 0, 0, 0);
	HCD_FN_EXT();

	return result;
}

/*
 * Function merlin8_enable_pram_intf (phc)
 *
 *   Parameters:
 *    phc   ... Pointer to PCIe host controller data structure
 *
 *   Description:
 *    Enable interface to PRAM (called before ucode download)
 *
 *   Return: 0 - on success, -ve on failure
 */
static int merlin8_enable_pram_intf(struct pcie_hc_core *phc)
{
	s32 result;

	HCD_FN_ENT();

	/* Initialize PRAM with all zeros */
	result = merlin8_zero_pram_mem(phc);
	if (result)
	    return result;

	/* De-assert the rst to the pRAM I/F: set 'micro_pram_if_rstb' */
	result = pcie_phy_pmi_write(phc, REG_RESET_CONTROL0, BLK_MICRO_A_COM,
	            0, 0, 0, 0x9);
	if (result)
	    return result;

	/* Enable external pRAM I/F: set 'micro_pramif_en' to '1' */
	result = pcie_phy_pmi_write(phc, REG_PRAMIF_CONTROL0, BLK_MICRO_A_COM,
	            0, 0, 0, 0x1);
	if (result)
	    return result;

	/* Enable PCIe Serdes PRAM_DATA/PRAM_STATUS: set SERDES_PRAM_INTF_EN */
	pcie_hcd_write_reg(SERDES_PRAM_INTF_ENABLE, phc, SERDES_PRAM_CTRL_REG);

	HCD_FN_EXT();
	return result;
}

/*
 * Function merlin8_disable_pram_intf (phc)
 *
 *   Parameters:
 *    phc   ... Pointer to PCIe host controller data structure
 *
 *   Description:
 *    Disable Interface to PRAM (called after ucode download)
 *
 *   Return: 0 - on success, -ve on failure
 */
static int merlin8_disable_pram_intf(struct pcie_hc_core *phc)
{
	s32 result;

	HCD_FN_ENT();

	/* Disable PCIe Serdes PRAM_DATA/PRAM_STATUS */
	pcie_hcd_write_reg(SERDES_PRAM_INTF_DISABLE, phc, SERDES_PRAM_CTRL_REG);

	/* Disable external pRAM I/F: set 'micro_pramif_en' to '0' */
	result = pcie_phy_pmi_write(phc, REG_PRAMIF_CONTROL0, BLK_MICRO_A_COM,
	            0, 0, 0, 0x0);

	HCD_FN_EXT();
	return result;
}

/*
 * Function merlin8_load_pram_microcode (phc, image, size)
 *
 *   Parameters:
 *    phc   ... Pointer to PCIe host controller data structure
 *    image ... ucode image location
 *    size  ... size of ucode
 *
 *   Description:
 *    Download ucode to PRAM memory
 *
 *   Return: None
 */
static void merlin8_load_pram_microcode(struct pcie_hc_core *phc,
	const u8 *image, size_t size)
{
	size_t num_words = size / sizeof(uint32_t);
	size_t num_bytes = size % sizeof(uint32_t);
	const u32 *ucode = (const u32 *)image;
	size_t i;

	HCD_FN_ENT();

	/* write program microcode image */
	for (i = 0; i < num_words; i++)
	    pcie_hcd_write_reg(ucode[i], phc, SERDES_PRAM_DATA_REG);

	/* write the last word padded with '0' if it exists in the image */
	if (num_bytes) {
	    u32 tmp = 0;

	    memcpy((u8 *)&tmp, image + (num_words * sizeof(u32)),
	            num_bytes);
	    pcie_hcd_write_reg(tmp, phc, SERDES_PRAM_DATA_REG);
	}

	usleep_range(500, 1500);

	HCD_FN_EXT();
	return;
}

/*
 * Function merlin8_execute_pram_microcode (phc)
 *
 *   Parameters:
 *    phc   ... Pointer to PCIe host controller data structure
 *
 *   Description:
 *    Execute the microcode (to be called after download)
 *
 *   Return: 0 - on success, -ve on failure
 */
static int merlin8_execute_pram_microcode(struct pcie_hc_core *phc)
{
	s32 result;
	u32 data;

	HCD_FN_ENT();

	/*
	 * Assert the rst to the microcontroller subsystem and PRAM interface:
	 * set 'micro_master_rstb' and micro_pram_if_rstb' to '0'
	 */
	result = pcie_phy_pmi_write(phc, REG_RESET_CONTROL0, BLK_MICRO_A_COM,
	            0, 0, 0, 0x0);
	if (result)
	    return result;

	/*
	 * Enable the clk to the microcontroller: set 'micro_master_clk_en' to
	 * '1' and 'micro_core_clk_en' to '1'
	 */
	result = pcie_phy_pmi_write(phc, REG_CLOCK_CONTROL0, BLK_MICRO_A_COM,
	            0, 0, 0, 0x3);
	if (result)
	    return result;

	/*
	 * De-assert the rst to the microcontroller: set 'microo_master_rstb'
	 * and 'micro_core_rstb' to '1'
	 */
	result = pcie_phy_pmi_write(phc, REG_RESET_CONTROL0, BLK_MICRO_A_COM,
	            0, 0, 0, 0x3);
	if (result)
	    return result;

	/* Check SERDES_PRAM_STATUS_PROGRAMMING_DONE here or in load? */
	result = pcie_phy_read_poll_timeout(phc, SERDES_PRAM_STATUS_REG, data,
	                (data & SERDES_PRAM_STATUS_PROGRAMMING_DONE));

	HCD_FN_EXT();
	return result;
}

/*
 * Function merlin8_verify_microcode_crc (phc)
 *
 *   Parameters:
 *    phc   ... Pointer to PCIe host controller data structure
 *
 *   Description:
 *    Calculate CRC and check if it matches expected CRC
 *
 *   Return: 0 - on success, -ve on failure
 */
int merlin8_verify_microcode_crc(struct pcie_hc_core *phc)
{
	int result = -1;
	u16 val;
	u16 timeout = 100;

	HCD_FN_ENT();

	/* Check if ucode is ready for command */
	do {
	    pcie_phy_pmi_read(phc, REG_DSC_UC_CTRL, BLK_DSC_A, 0, 0, 0, &val);
	    udelay(10);
	} while (timeout-- && !(val & UC_DSC_READY_FOR_CMD));

	if (val & UC_DSC_READY_FOR_CMD) {
	    /* Send CRC Calculate command with size to ucode */
	    pcie_phy_pmi_write(phc, REG_DSC_SCRATCH, BLK_DSC_A, 0, 0, 0,
	        MERLIN8_PCIEG3_UCODE_IMAGE_SIZE);

	    pcie_phy_pmi_write(phc, REG_DSC_UC_CTRL, BLK_DSC_A, 0, 0, 0,
	        UC_CMD_CALC_CRC);

	    /* Check if ucode is finished and ready for next command */
	    do {
	        pcie_phy_pmi_read(phc, REG_DSC_UC_CTRL, BLK_DSC_A, 0, 0, 0, &val);
	        udelay(10);
	    } while (timeout-- && !(val & UC_DSC_READY_FOR_CMD));

	    if (val & UC_DSC_READY_FOR_CMD) {
	        /* Read ucode CRC */
	        pcie_phy_pmi_read(phc, REG_DSC_SCRATCH, BLK_DSC_A, 0, 0, 0, &val);
	        if (val == MERLIN8_PCIEG3_UCODE_IMAGE_CRC) {
	            result = 0;
	        } else {
	            HCD_ERROR("Phy [%d] CRC exp [0x%x] != CRC ucode [0x%x]\n",
	                phc->info.id, MERLIN8_PCIEG3_UCODE_IMAGE_CRC, val);
			}
		}
	}

	HCD_FN_EXT();
	return result;
}

/*
 * Function merlin8_read_microcode_version (phc, ver)
 *
 *   Parameters:
 *    phc   ... Pointer to PCIe host controller data structure
 *    ver   ... Pointer to location where version information to be written
 *
 *   Description:
 *    Read merlin8 PHY micro code version
 *
 *   Return: 0 - on success, -ve on failure
 */
static int merlin8_read_microcode_version(struct pcie_hc_core *phc, u16 *ver)
{
	s32 result;

	HCD_FN_ENT();

	result = pmi_read_compare(phc, REG_COM_CTRL0, BLK_MICRO_INFO_COM,
	            0, 0, 0, GENMASK(15, 0), PMI_RETRY);
	if (result)
	    return result;

	result = pcie_phy_pmi_read(phc, REG_COM_CTRL0, BLK_MICRO_INFO_COM,
	            0, 0, 0, ver);

	HCD_FN_EXT();
	return result;
}

/*
 * Function pcie_phy_merlin8_power_on (phy)
 *
 *   Parameters:
 *    phy   ... Pointer to PCI phy device data structure
 *
 *   Description:
 *    Power On PCIe phy device instance including download of firmware and
 *    necessary configuration of PHY
 *
 *   Return: 0 - on success, -ve on failure
 */
int pcie_phy_merlin8_power_on(struct pcie_phy *phy_dev)
{
	struct pcie_hc_core *phc;
	int result;
	u16 rev, ver;
	int id;

	HCD_FN_ENT();

	phc = container_of(phy_dev, struct pcie_hc_core, phy_dev);
	id = phc->info.id;

	/* Read core revision */
	result = pcie_phy_pmi_read(phc, REG_REVID2, BLK_DIG_COM,
	            0, 0, 0, &rev);
	if (result) {
	    HCD_ERROR("Phy [%d] failed to read serdes revid2\n", id);
	    return result;
	}

	HCD_INFO("Phy [%d] Core Revision: %d.%d.%d\n", id,
	    ((rev>>12)&0xF), ((rev>>8)&0xF), (rev&0xF));

	/* Read ucode version */
	result = pcie_phy_pmi_read(phc, REG_COM_CTRL0, BLK_MICRO_INFO_COM,
	            0, 0, 0, &ver);
	if (result) {
	    HCD_ERROR("Phy [%d] failed to get microcode version\n", phc->info.id);
	    return result;
	}

	HCD_INFO("Phy [%d] ucode version 0x%x\n", phc->info.id, ver);
	HCD_INFO("Phy [%d] downloading ucode %s\n", phc->info.id,
	    MERLIN8_PCIEG3_UCODE_IMAGE_VERSION);

	/* Init uc */
	result = merlin8_init_microcontroller(phc);
	if (result) {
	    HCD_ERROR("Phy [%d] failed to init microcontroller\n", id);
	    goto error;
	}
	HCD_INFO("Phy [%d] uc init success\n", id);

	/* Enable PRAM interface for ucode download */
	result = merlin8_enable_pram_intf(phc);
	if (result) {
	    HCD_ERROR("Phy [%d] failed to enable pRAM interface\n", phc->info.id);
	    goto error;
	}
	HCD_INFO("Phy [%d] pram interface enable success\n", id);

	/* Load ucode through PRAM interface */
	merlin8_load_pram_microcode(phc, merlin8_pcieg3_ucode_image,
	            MERLIN8_PCIEG3_UCODE_IMAGE_SIZE);
	HCD_INFO("Phy [%d] ucode download complete\n", id);

	/* Disable PRAM interface for ucode download */
	result = merlin8_disable_pram_intf(phc);
	if (result) {
	    HCD_ERROR("Phy [%d] failed to disable pRAM interface\n", id);
	    goto error;
	}
	HCD_INFO("Phy [%d] pram interface disable success\n", id);

	/* Execute ucode */
	result = merlin8_execute_pram_microcode(phc);
	if (result) {
	    HCD_ERROR("Phy [%d] failed to execute microcode\n", id);
	    goto error;
	}
	HCD_INFO("Phy [%d] execute ucode success\n", id);

	/* Verify CRC */
	result = merlin8_verify_microcode_crc(phc);
	if (result) {
	    HCD_ERROR("Phy [%d] CRC verification failure\n", id);
	    goto error;
	}
	HCD_INFO("Phy [%d] ucode crc verification success\n", id);

	/* Read new ucode version */
	result = merlin8_read_microcode_version(phc, &ver);
	if (result) {
	    HCD_ERROR("Phy [%d] failed to get microcode version\n", id);
	    goto error;
	}
	HCD_INFO("Phy [%d] Ucode Version: 0x%x\n", id, ver);

	{
	    char *name = pcie_phy_serdes_name[PCIE_PHY_SERDES(phc)];

	    snprintf(name, SERDES_NAME_LEN_MAX, "Merlin8-%d.%d", (ver&0xFF),
	        ((ver >> 8) & 0xFF));
	    HCD_LOG("Phy [%d] %s ucode download Success\n", id, name);
	}

	goto done;

error:
	HCD_LOG("Phy [%d] ucode %s download Failed\n", phc->info.id,
	    MERLIN8_PCIEG3_UCODE_IMAGE_VERSION);

done:
	HCD_FN_EXT();
	return result;
}

/*
 * Function pcie_phy_merlin8_power_off (phy)
 *
 *   Parameters:
 *    phy   ... Pointer to PCI phy device data structure
 *
 *   Description:
 *    Power Off PCIe phy device instance
 *
 *   Return: 0 - on success, -ve on failure
 */
int pcie_phy_merlin8_power_off(struct pcie_phy *phy_dev)
{
	int result = 0;

	HCD_FN_ENT();

	HCD_FN_EXT();
	return result;
}

/*
 * Function pcie_phy_merlin8_init (phy)
 *
 *   Parameters:
 *    phy   ... Pointer to PCI phy device data structure
 *
 *   Description:
 *    Initialize PCIe phy device instance
 *
 *   Return: 0 - on success, -ve on failure
 */
int pcie_phy_merlin8_init(struct pcie_phy *phy_dev)
{
	struct pcie_hc_core *phc;
	int result = 0;
	u8 poncode;
	u16 rev;
	u32 reg_val;

	HCD_FN_ENT();

	phc = container_of(phy_dev, struct pcie_hc_core, phy_dev);

	/* Check if Gen3 PLL state powered on and is locked */
	reg_val = pcie_hcd_read_reg(phc, M8G3_PLL_PLL_STATUS0_REG);
	if (reg_val & M8G3_PLL_PLL_STATUS0_LOCK) {
	    HCD_INFO("Phy [%d] G3 PLL locked\n", phc->info.id);
	} else {
	    HCD_ERROR("Phy [%d] G3 PLL not locked (0x%x)\n", phc->info.id, reg_val);
	    HCD_FN_EXT();
	    return -EBUSY;
	}

	/* Configure rescal poncode */
	poncode = get_rescal_poncode(phc);
	reg_val = poncode & MISC_HARD_RESCAL_PONCODE_MASK;
	reg_val |= MISC_HARD_RESCAL_PONCODE_VALID;
	pcie_hcd_write_reg(reg_val, phc, MISC_HARD_RESCAL_PONCODE_REG);

	/* Apply workarounds based on PHY core revision */
	/* Read core revision */
	result = pcie_phy_pmi_read(phc, REG_REVID2, BLK_DIG_COM,
	            0, 0, 0, &rev);
	if (result) {
	    HCD_ERROR("Phy [%d] failed to read serdes revid2\n", phc->info.id);
	    return result;
	}

	/* BCM68375A0 */
	if ((rev >> 8) == 0x11) {
	    /*
	     * WAR: Disable 'duty cycle correction circuit'
	     * On B0, dcc is disabled by default (chip reset)
	     */
	    result = merlin8_enable_tx_dcc(phc, 0);
	    if (result) {
	        HCD_ERROR("Phy [%d] failed to disable tx_dcc\n", phc->info.id);
	    }  else {
	        HCD_LOG("Phy [%d] Applied disable tx_dcc WAR for all lanes\n",
	            phc->info.id);
	    }

	    /*
	     * WAR: Switch Serdes CPU Clock to 100MHz to avoid
	     * uCode crash during Gen2 -> Gen3 transition
	     */
	    pcie_phy_pmi_write(phc, REG_BLK0_EXT_CTRL1, BLK0_PCIE_EXT,
	        0, 0, 0, 0x1);
	    HCD_LOG("Phy [%d] Applied 100MHz Serdes CPU Clock WAR\n",
	        phc->info.id);
	}

	HCD_FN_EXT();

	return result;
}

/*
 * Function pcie_phy_merlin8_exit (phy)
 *
 *   Parameters:
 *    phy   ... Pointer to PCI phy device data structure
 *
 *   Description:
 *    de-initialize PCIe phy device instance
 *
 *   Return: 0 - on success, -ve on failure
 */
int pcie_phy_merlin8_exit(struct pcie_phy *phy_dev)
{
	int rc = 0;

	HCD_FN_ENT();

	HCD_FN_EXT();
	return rc;
}

/*
 * +-----------------------------------------------------
 *  External exported Functions
 * +-----------------------------------------------------
 */
/*
 *
 * Function pcie_phy_name (phc)
 *
 *
 *   Parameters:
 *    phc ... pointer to PCIe core HC data structure
 *
 *   Description:
 *    return the name of the pcie phy device
 *
 *   Return: +ve -  success, serdes index
 *           -ve  - failure
 */
char *pcie_phy_name(struct pcie_hc_core *phc)
{
	char *name = NULL;
	int serdes;

	HCD_FN_ENT();

	serdes = PCIE_PHY_SERDES(phc);

	if (serdes < PCIE_PHY_SERDES_MAX)
	    name = pcie_phy_serdes_name[serdes];

	HCD_FN_EXT();
	return name;
}

/*
 *
 * Function pcie_phy_of_get_serdes (phc, np)
 *
 *
 *   Parameters:
 *    phc ... pointer to PCIe core HC data structure
 *    np  ... pointer to PCIe core device tree node
 *
 *   Description:
 *    Read device tree serdes information convert to sedes type
 *
 *   Return: +ve -  success, serdes index
 *           -ve  - failure
 */
int pcie_phy_of_get_serdes(struct pcie_hc_core *phc, struct device_node *np)
{
	const char *np_serdes;
	char *serdes;
	int index;

	HCD_FN_ENT();

	index = of_property_read_string(np, "brcm,serdes", &np_serdes);
	if (index == 0) {
	    for (index = 0; index < PCIE_PHY_SERDES_MAX; index++) {
	        serdes = pcie_phy_serdes_name[index];
	        if ((strlen(serdes) == strlen(np_serdes)) &&
	            (strcasecmp(serdes, np_serdes) == 0))
	            break;
	    }

	    if (index >= PCIE_PHY_SERDES_MAX)
	        index = -ENODATA;
	}

	HCD_FN_EXT();
	return index;
}

/*
 *
 * Function pcie_phy_start (phc)
 *
 *
 *   Parameters:
 *    phc ... Pointer to PCIe core HC data structure
 *
 *   Description:
 *     Start the PHY with firmware download if needed
 *
 *   Return: 0 - on success, -ve on failure
 */
int pcie_phy_start(struct pcie_hc_core *phc)
{
	struct pcie_phy *phy_dev = &phc->phy_dev;
	int rc;
	HCD_FN_ENT();

	if (!phy_dev->ops) {
	    HCD_FN_EXT();
	    return 0;
	}

	/* Initialize the PHY */
	rc = pcie_phy_ops_init(phy_dev);
	if (rc) {
	    HCD_ERROR("Core [%d] failed to initialize PCIe PHY err: %d\n",
	        phc->info.id, rc);
	    return rc;
	}

	/* Check if user has disabled ucode download */
	if (phc->cfg.phy_ucode_disable) {
	    HCD_LOG("Phy [%d] skip ucode download due to configuration\n",
	        phc->info.id);
	    return rc;
	}

	/* Power On the PHY */
	rc = pcie_phy_ops_power_on(phy_dev);
	if (rc) {
	    HCD_ERROR("Core [%d] failed to power on PCIe PHY\n", phc->info.id);
	    pcie_phy_ops_exit(phy_dev);
	} else if (!phc->cfg.speed) {
#ifdef MERLIN8_PCIEG3_UCODE_TXPRESET_VALUE
	    u32 eqctl;

	    /*
	     * Update RC TxEqualization presets to ucode default value. User choice
	     * of TxEqualization settings will be applied later, if available
	     */
	    eqctl = pcie_hcd_read_reg(phc, RC_CFG_PRIV1_PCIER_SECPCE_EQ_CONTROL_0);
	    eqctl &= ~0xF000F;
	    eqctl |= (MERLIN8_PCIEG3_UCODE_TXPRESET_VALUE);
	    eqctl |= (MERLIN8_PCIEG3_UCODE_TXPRESET_VALUE << 16);
	    pcie_hcd_write_reg(eqctl, phc, RC_CFG_PRIV1_PCIER_SECPCE_EQ_CONTROL_0);
#endif /* MERLIN8_PCIEG3_UCODE_TXPRESET_VALUE */

	    /*
	     * If user has not specified the speed, set to GEN3
	     * Speed capability will be set part of reset core initialization
	     */
	    HCD_LOG("Core [%d] Switching to GEN3", phc->info.id);
	    phc->cfg.speed = PCIE_LINK_SPEED_GEN3;
	    phc->info.gen = PCIE_LINK_SPEED_GEN3;
	}

	HCD_FN_EXT();
	return rc;
}

/*
 *
 * Function pcie_phy_stop (phc)
 *
 *
 *   Parameters:
 *    phc ... Pointer to PCIe core HC data structure
 *
 *   Description:
 *     Stop the PHY
 *
 *   Return: 0 - on success, -ve on failure
 */
int pcie_phy_stop(struct pcie_hc_core *phc)
{
	struct pcie_phy *phy_dev = &phc->phy_dev;
	int rc = 0;

	HCD_FN_ENT();

	if (!phy_dev->ops) {
	    HCD_FN_EXT();
	    return 0;
	}

	/* Power Off the PHY */
	rc = pcie_phy_ops_power_off(phy_dev);
	if (rc) {
	    HCD_ERROR("Core [%d] failed to power off PCIe PHY\n", phc->info.id);
	}

	rc = pcie_phy_ops_exit(phy_dev);
	if (rc) {
	    HCD_ERROR("Core [%d] failed to de-initialize PCIe PHY err: %d\n",
	        phc->info.id, rc);
	}

	HCD_FN_EXT();
	return rc;
}

/*
 * Function pcie_phy_probe (phc)
 *
 *   Parameters:
 *    phc  ... Pointer to PCI host controller data structure
 *
 *   Description:
 *     Determine the serdes type and initialize phy instance and its operations
 *     based on the serdes type
 *
 *   Return: 0 - on success, -ve on failure
 */
int pcie_phy_probe(struct pcie_hc_core *phc)
{
	struct pcie_phy *phy_dev;
	struct phy *ext_phy = NULL;

	HCD_FN_ENT();

	/* Determine the serdes type based on revision */
	if (phc->cfg.serdes == PCIE_PHY_INV) {
	    /* All early cores are Viper gen2 */
	    PCIE_PHY_SERDES(phc) = PCIE_PHY_VIPER;
	    if ((phc->info.rev > 0x402) && (phc->info.rev <= 0x408)) {
	        if (phc->info.gen == PCIE_LINK_SPEED_GEN3) {
	            /* Gen3 until 4.08 are Black shark */
	            PCIE_PHY_SERDES(phc) = PCIE_PHY_BLACKSHARK;
	        }
	    } else if (phc->info.rev >= 0x409) {
	        /* 4.09 is Merlin 8 gen3 */
	        PCIE_PHY_SERDES(phc) = PCIE_PHY_MERLIN8;
	    }
	} else {
	    /* User specified the serdes type */
	    PCIE_PHY_SERDES(phc) = phc->cfg.serdes;
	}

	/* So far until 4.02, all SoC's are 28nm, and all are GEN2 ports */
	if (PCIE_PHY_SERDES(phc) == PCIE_PHY_VIPER) {
	    if (phc->info.rev <= 0x402) {
	        PCIE_PHY_PROCESS(phc) = PCIE_PHY_28HPM;
	        PCIE_PHY_FREQUENCY(phc) = PCIE_PHY_REFCLK_50MHZ;
	    } else {
	        PCIE_PHY_PROCESS(phc) = PCIE_PHY_16FFC;

	        if (phc->info.rev < 0x408) {
	            PCIE_PHY_FREQUENCY(phc) = PCIE_PHY_REFCLK_50MHZ;
	        } else {
	            /* Currently: BCM96764, need to use chip_id/rev later */
	            PCIE_PHY_FREQUENCY(phc) = PCIE_PHY_REFCLK_80MHZ;
	        }
	    }
	} else if (PCIE_PHY_SERDES(phc) == PCIE_PHY_BLACKSHARK) {
	    uint32 xtal_freq, rddata;

	    PCIE_PHY_PROCESS(phc) = PCIE_PHY_16FFC;

	    /*
	     * xtal freq = (100 * PDIV * MDIV)/NDIV
	     *
	     * Where PDIV = 1, MDIV = 0x40, NDIV from PLL_LOOP_NDIV_INT
	     */
	    rddata = pcie_hcd_read_reg(phc, G3_PLL_PLL_LOOP_FREQ_REG);
	    rddata &= G3_PLL_PLL_LOOP_FREQ_NDIV_INT_MASK;
	    xtal_freq = (0x40 * 100)/rddata;
	    if (xtal_freq == 80) {
	        PCIE_PHY_FREQUENCY(phc) = PCIE_PHY_XTAL_80MHZ;
	    } else {
	        PCIE_PHY_FREQUENCY(phc) = PCIE_PHY_XTAL_50MHZ;
	    }
	} else if (PCIE_PHY_SERDES(phc) == PCIE_PHY_MERLIN8) {
	    PCIE_PHY_PROCESS(phc) = PCIE_PHY_8NM;
	    PCIE_PHY_FREQUENCY(phc) = PCIE_PHY_REFCLK_50MHZ; /* Unknown */
	} else if (PCIE_PHY_SERDES(phc) == PCIE_PHY_MERLIN8_EXT) {
	    int rc = 0;
	    struct device_node *np;

	    PCIE_PHY_PROCESS(phc) = PCIE_PHY_8NM;
	    PCIE_PHY_FREQUENCY(phc) = PCIE_PHY_REFCLK_50MHZ; /* unknown */

	    /*
	     * Quirk: merlin8 pcieg3 external phy is not device tree based
	     * Use non-dt based phy driver search
	     */
	    np = phc->pdev->dev.of_node;
	    phc->pdev->dev.of_node = NULL;
	    ext_phy = devm_phy_get(&phc->pdev->dev, "merlin8-pcieg3");
	    phc->pdev->dev.of_node = np;

	    if (IS_ERR(ext_phy)) {
	        HCD_ERROR("Core [%d] Failed to get external phy rc [%ld]\n",
	            phc->info.id, PTR_ERR(ext_phy));
	        rc = IS_ERR(ext_phy);
	    } else {
	        HCD_LOG("Core [%d] Found external phy [%s]\n",
	            phc->info.id, dev_name(&ext_phy->dev));
	    }

	    /* Fall back to internal merlin8 if external merlin8 is not avaibale */
	    if (rc != 0) {
	        HCD_ERROR("Core [%d] %s Failed, rc = %d switching to %s\n",
	            phc->info.id, pcie_phy_serdes_name[PCIE_PHY_MERLIN8_EXT],
	            rc, pcie_phy_serdes_name[PCIE_PHY_MERLIN8]);
	        ext_phy = NULL;
	        PCIE_PHY_SERDES(phc) = PCIE_PHY_MERLIN8;
	    }
	} else {
	    HCD_ERROR("Core [%d] unknown Serdes\n", phc->info.id);
	    return -ENODEV;
	}

	phy_dev = &phc->phy_dev;
	phy_dev->ops = pcie_phy_devs[PCIE_PHY_SERDES(phc)].ops;
	phy_dev->ext_phy = ext_phy;

	HCD_LOG("Core [%d] using %s %s%s%s Serdes\n", phc->info.id,
	    pcie_phy_serdes_name[PCIE_PHY_SERDES(phc)],
	    pcie_phy_process_name[PCIE_PHY_PROCESS(phc)],
	    ((PCIE_PHY_SERDES(phc) == PCIE_PHY_VIPER) ? ", RefClk : " :
	    ((PCIE_PHY_SERDES(phc) == PCIE_PHY_BLACKSHARK) ? ", Xtal : " : "")),
	    (PCIE_PHY_SERDES(phc) >= PCIE_PHY_MERLIN8) ? "" :
	    pcie_phy_freq_name[PCIE_PHY_FREQUENCY(phc)]);

	HCD_FN_EXT();
	return 0;
}

/*
 * Function pcie_phy_remove (phc)
 *
 *   Parameters:
 *    phc  ... Pointer to PCI host controller data structure
 *
 *   Description:
 *    Remove pcie phy device resources and detach the phy instance
 *
 *   Return: 0 - on success, -ve on failure
 */
int pcie_phy_remove(struct pcie_hc_core *phc)
{
	HCD_FN_ENT();

	PCIE_PHY_SERDES(phc) = PCIE_PHY_INV;
	phc->phy_dev.ops = NULL;

	HCD_FN_EXT();
	return 0;
}
