/*
   Copyright (c) 2024 Broadcom Corporation
   All Rights Reserved

   <:label-BRCM:2024:DUAL/GPL:standard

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

#include <linux/delay.h>
#include "phy_drv.h"

#define srds_access_s phy_dev_s
#define PMD_DEV 1

#include "common/srds_api_err_code.h"
#include "merlin8_phy1_interface.h"
#if defined(CONFIG_BCM_PHYDIAG_SERDES_ETH)
#include "BcmDiagSerdesEth.h"
#include "merlin8_phy1_ucode_image.h"
#endif

err_code_t merlin8_phy1_delay_ms(srds_access_t *sa__, uint32_t delay_ms)
{
    mdelay(delay_ms);

    return ERR_CODE_NONE;
}

err_code_t merlin8_phy1_delay_us(srds_access_t *sa__, uint32_t delay_us)
{
    udelay(delay_us);

    return ERR_CODE_NONE;
}

err_code_t merlin8_phy1_delay_ns(srds_access_t *sa__, uint16_t delay_ns)
{
    ndelay(delay_ns);

    return ERR_CODE_NONE;
}

uint8_t merlin8_phy1_get_core(srds_access_t *sa__)
{
    return sa__->core_index;
}

uint8_t merlin8_phy1_get_lane(srds_access_t *sa__)
{
    return sa__->lane_index;
}

err_code_t merlin8_phy1_set_lane(srds_access_t *sa__, uint8_t lane_index)
{
    return ERR_CODE_NONE;
}

#define WRITE_32(a, r)  (*(volatile uint32_t*)(a) = *(uint32_t*)&(r))
#define READ_32(a, r)   (*(volatile uint32_t*)&(r) = *(volatile uint32_t*)(a))

int pon_core = -1;
static void *pon_base = NULL;

static void *pmi_to_rdb(uint16_t address)
{
	void *mem = NULL;

	if (pon_base && address >= 0x0000 && address <= 0x8000)
		mem = pon_base + 0x04000 + (address - 0x0000) * 4;
	else if (pon_base && address >= 0xd000 && address <= 0xd45a)
		mem = pon_base + 0x34000 + (address - 0xd000) * 4;
	else if (pon_base && address >= 0xffdc && address <= 0xffdf)
		mem = pon_base + 0x3ff70 + (address - 0xffdc) * 4;

	return mem;
}

err_code_t merlin8_phy1_pmd_rdt_reg(srds_access_t *sa__, uint16_t address, uint16_t *val)
{
	phy_dev_t *phy_dev = sa__;
	void *mem;
	uint32_t val32;

	if (phy_dev->core_index != pon_core)
		return phy_dev_c45_read(sa__, PMD_DEV, address, val);

	mem = pmi_to_rdb(address);
	if (!mem)
		return -1;

	READ_32(mem, val32);
	*val = val32;

	return 0;
}

err_code_t merlin8_phy1_pmd_wr_reg(srds_access_t *sa__, uint16_t address, uint16_t val)
{
	phy_dev_t *phy_dev = sa__;
	void *mem;
	uint32_t val32;

	if (phy_dev->core_index != pon_core)
		return phy_dev_c45_write(sa__, PMD_DEV, address, val);

	mem = pmi_to_rdb(address);
	if (!mem)
		return -1;

	val32 = val;
	WRITE_32(mem, val32);

	return 0;
}

err_code_t merlin8_phy1_pmd_mwr_reg(srds_access_t *sa__, uint16_t address, uint16_t mask, uint8_t lsb, uint16_t val)
{
	phy_dev_t *phy_dev = sa__;
	void *mem;
	uint32_t val32;

	if (phy_dev->core_index != pon_core)
		return phy_dev_c45_write_mask(sa__, PMD_DEV, address, mask, lsb, val);

	mem = pmi_to_rdb(address);
	if (!mem)
		return -1;

	READ_32(mem, val32);
	val32 = (val32 & ~mask) | ((val << lsb) & mask);
	WRITE_32(mem, val32);

	return 0;
}

err_code_t merlin8_phy1_pmd_wr_pram(srds_access_t *sa__, int wrCmd, uint32_t val)
{
    return 0;
}

uint8_t merlin8_phy1_get_pll_idx(srds_access_t *sa__)
{
    return 0;
}

err_code_t merlin8_phy1_set_pll_idx(srds_access_t *sa__, uint8_t pll_index)
{
    return ERR_CODE_NONE;
}

void merlin8_phy1_report_raw_eye_scan_stripe(srds_access_t *sa__, uint32_t *buffer, uint16_t size)
{
#if defined(CONFIG_BCM_PHYDIAG_SERDES_ETH)
    uint8_t core_id = sa__->core_index - MERLIN8_PHY1_BASE_CORE;
    BcmDiagWriteData(
        ((DIAG_SERDES_CLIENT << DIAG_DRV_TYPE_SHIFT) | (core_id << DIAG_DRV_LINE_SHIFT) | LOG_CMD_SERDES_EYEDATA),
        (char *)buffer, sizeof(uint32_t) * size, NULL, 0);
#endif
}

#if defined(CONFIG_BCM_PHYDIAG_SERDES_ETH)

uint8 *merlin_get_ucode_image (unsigned char diagCoreIdx)
{
	uint8 *pImage;

	if(BcmSerdesDiagIsDnloadImageAvailable(diagCoreIdx))
		pImage = BcmSerdesDiagGetDnloadImage(diagCoreIdx);
	else
		pImage = merlin8_phy1_ucode_image;

	return pImage;
}

uint16 merlin_get_ucode_image_size (unsigned char diagCoreIdx)
{
	uint16 size;

	if(BcmSerdesDiagIsDnloadImageAvailable(diagCoreIdx))
		size = BcmSerdesDiagGetDnloadImageSize(diagCoreIdx);
	else
		size = MERLIN8_PHY1_UCODE_IMAGE_SIZE;

	return size;
}

uint16 merlin_get_ucode_image_crc (unsigned char diagCoreIdx)
{
	uint16 crc;

	if(BcmSerdesDiagIsDnloadImageAvailable(diagCoreIdx))
		crc = BcmSerdesDiagGetDnloadImageCrc(diagCoreIdx);
	else
		crc = MERLIN8_PHY1_UCODE_IMAGE_CRC;

	return crc;
}

static int merlin8_phy1_serdes_core_reset(phy_dev_t *phy_dev)
{
	int ret = 0;
	srds_info_t *info_ptr = merlin8_phy1_INTERNAL_get_merlin8_phy1_info_ptr(phy_dev);

	info_ptr->signature = 0;
	ret |= phy_dev_power_set(phy_dev, 0);
	ret |= phy_dev_power_set(phy_dev, 1);

	return ret;
}

static int merlin8_phy1_serdes_post_core_reset(phy_dev_t *phy_dev)
{
	return 1; //  Indicate to Diag that serdes core is not actually power on and run yet
}

static err_code_t BcmDiagSerdesPmdRegRead(srds_access_t *sa__, void *pBuf, uint addr, int nBytes)
{
	err_code_t  res = ERR_CODE_NONE;
	uint16_t    *pData = pBuf;
	int         i;
	uint8_t     laneAddr;

	laneAddr = (uint8_t)((addr >> 16) & 0xF);
	merlin8_phy1_set_lane(sa__, laneAddr);
	for (i = 0; i < (nBytes >> 1); i++) {
		*(pData+i) = merlin8_phy1_acc_rde_reg(sa__, (uint16_t)addr+i, &res);
		if (res != ERR_CODE_NONE)
			break;
	}

	return res;
}

static err_code_t BcmDiagSerdesMacRegRead(srds_access_t *sa__, void *pBuf, uint addr, int nBytes)
{
	int        i;
	uint16_t   *pData = pBuf;
	uint16_t   devId = (addr & CMDADDR_DEVID_MASK) >> CMDADDR_DEVID_LSB;

	for (i = 0; i < (nBytes >> 1); i++) {
		if(!phy_dev_c45_read(sa__, devId, (uint16_t)addr+i, pData+i))
			return (err_code_t)-1;
	}

	return ERR_CODE_NONE;
}

static err_code_t BcmDiagSerdesLpMacRegRead(srds_access_t *sa__, void *pBuf, uint addr, int nBytes)
{
	BcmDiagWriteString(sa__->core_index - MERLIN8_PHY1_BASE_CORE, DIAG_SERDES_CLIENT,
		"BcmDiagSerdesLpMacRegRead: Not implemented!");
	return ERR_CODE_NONE;
}

static err_code_t BcmDiagSerdesMemRead(srds_access_t *sa__, void *pBuf, uint addr, int nBytes)
{
	err_code_t  res;
	merlin8_phy1_INTERNAL_rdblk_callback_arg_t   arg;

	arg.mem_ptr = pBuf;
	res = merlin8_phy1_INTERNAL_rdblk_uc_generic_ram(sa__,
		addr, nBytes, 0, nBytes, &arg, merlin8_phy1_INTERNAL_rdblk_callback);

	return res;
}

static int BcmDiagSerdesRdEventLog(srds_access_t *sa__,
	uint8_t micro_num, uint8_t bypass_micro, char *pBuf)
{
	merlin8_phy1_INTERNAL_rdblk_callback_arg_t   arg;
	err_code_t  res;
	int nRead = 0;

	arg.mem_ptr = pBuf;
	res = merlin8_phy1_INTERNAL_read_event_log_with_callback(sa__,
		micro_num, bypass_micro, &arg, merlin8_phy1_INTERNAL_rdblk_callback);
	if (ERR_CODE_NONE == res)
	nRead = (char *)arg.mem_ptr - pBuf;

	return nRead;
}

static err_code_t BcmDiagSerdesMacWrReg(srds_access_t *sa__, uint32_t addr, uint32_t value)
{
	uint16_t   devId = (addr & CMDADDR_DEVID_MASK) >> CMDADDR_DEVID_LSB;
	return (err_code_t)phy_dev_c45_write(sa__, devId, (uint16_t)addr, (uint16_t)value);
}
static err_code_t BcmDiagSerdesLpMacWrReg(srds_access_t *sa__, uint32_t addr, uint32_t value)
{
	BcmDiagWriteString(sa__->core_index - MERLIN8_PHY1_BASE_CORE, DIAG_SERDES_CLIENT,
		"BcmDiagSerdesLpMacWrReg: Not implemented!");
	return ERR_CODE_NONE;
}

static err_code_t BcmDiagSerdesMacMskWrReg(srds_access_t *sa__,
	uint16_t dev, uint16_t reg, uint16_t mask, uint16_t shift, uint16_t val)
{
	return (err_code_t)phy_dev_c45_write_mask(sa__, dev, reg, mask, shift, val);
}

static err_code_t BcmDiagSerdesForceInitInfo(srds_access_t *sa__)
{
	srds_info_t *info_ptr = merlin8_phy1_INTERNAL_get_merlin8_phy1_info_ptr(sa__);
	
	info_ptr->signature = 0;
	return merlin8_phy1_init_merlin8_phy1_info(sa__);
}

static void BcmDiagSerdesClrInfoSignature(srds_access_t *sa__)
{
	srds_info_t *info_ptr = merlin8_phy1_INTERNAL_get_merlin8_phy1_info_ptr(sa__);
	
	info_ptr->signature = 0;
}

static int BcmDiagGetSrdsInfoWithCheck(srds_access_t *sa__, diag_srds_info_t *pDiagSrdsInfo)
{
	srds_info_t *info_ptr;
	int res = 0;

	info_ptr = merlin8_phy1_INTERNAL_get_merlin8_phy1_info_ptr_with_check(sa__);
	if(NULL != info_ptr) {
		pDiagSrdsInfo->hw_exception_mem_ram_base    = info_ptr->hw_exception_mem_ram_base;
		pDiagSrdsInfo->trace_memory_concurrent_read = info_ptr->trace_memory_concurrent_read;
		pDiagSrdsInfo->trace_mem_ram_size           = info_ptr->trace_mem_ram_size;
	}
	else
		res = 1;

	return res;
}

static void BcmDiagSerdesSetTxEqPreset(srds_access_t *sa__, uint32_t txEqPreset)
{
	BcmDiagWriteString(sa__->core_index - MERLIN8_PHY1_BASE_CORE, DIAG_SERDES_CLIENT,
		"BcmDiagSerdesSetTxEqPreset: Not implemented!");
}

static void BcmDiagSerdesMacTxEqPreset(srds_access_t *sa__, int txeq)
{
	BcmDiagWriteString(sa__->core_index - MERLIN8_PHY1_BASE_CORE, DIAG_SERDES_CLIENT,
		"BcmDiagSerdesMacTxEqPreset: Not implemented!");
}

srdsDiagApiDepFunctions serdesDiagMerlin8Phy1ApiFuncs =
{
	.srdsInit       = merlin8_phy1_serdes_core_reset,
	.srdsPostInit   = merlin8_phy1_serdes_post_core_reset,
	.srdsDisplayDiagData    = merlin8_phy1_display_diag_data_core,
	.srdsUcCmd      = (srdsUcCmdType)merlin8_phy1_pmd_uc_cmd,
	.srdsPmdRdReg   = BcmDiagSerdesPmdRegRead,
	.srdsMacRdReg   = BcmDiagSerdesMacRegRead,
	.srdsLpMacRdReg = BcmDiagSerdesLpMacRegRead,
	.srdsRdBlkRam   = BcmDiagSerdesMemRead,
	.srdsRdBlkProgRam   = merlin8_phy1_rdblk_uc_prog_ram,
	.srdsRdEventLog = BcmDiagSerdesRdEventLog,
	.srdsPmdWrReg   = merlin8_phy1_acc_wr_reg,
	.srdsMacWrReg   = BcmDiagSerdesMacWrReg,
	.srdsLpMacWrReg = BcmDiagSerdesLpMacWrReg,
	.srdsPmdMskWrReg    = merlin8_phy1_acc_mwr_reg,
	.srdsMacMskWrReg    = BcmDiagSerdesMacMskWrReg,
	.srdsWrLMem     = merlin8_phy1_wr_long_uc_ram,
	.srdsWrWMem     = merlin8_phy1_wrw_uc_ram,
	.srdsWrBMem     = merlin8_phy1_wrb_uc_ram,
	.srdsClrInfoSig = BcmDiagSerdesClrInfoSignature,
	.diagSrdsGetInfoWithCheck   = BcmDiagGetSrdsInfoWithCheck,
	.srdsForceInitInfo  = BcmDiagSerdesForceInitInfo,
	.srdsSetLane    = merlin8_phy1_set_lane,
	.srdsSetTxEqPreset  = BcmDiagSerdesSetTxEqPreset,
	.srdsMacTxEqPreset  = BcmDiagSerdesMacTxEqPreset,
	.srdsPmdWrPram  = merlin8_phy1_pmd_wr_pram,
	.diagSrdsMutexLock    = BcmDiagSerdesMutexLock,
	.diagSrdsMutexUnlock  = BcmDiagSerdesMutexUnlock,
	.diagSrdsMutexTryLock = BcmDiagSerdesMutexTrylock
};

#endif  // CONFIG_BCM_PHYDIAG_SERDES_ETH

/* API functions used in PON mode */
int merlin_core_init(int core, void *base)
{
	int ret = 0;
	phy_dev_t *phy_dev = phy_dev_get(PHY_TYPE_MERLIN8_PHY1, 0x10 + core);
	int trxbus_save;

	if (!phy_dev)
		return -1;

	/* skip serdes_access_config() gpio config if trxbus exists */
	trxbus_save = phy_dev->trxbus;
	phy_dev->trxbus = -1;

	ret |= phy_dev_power_set(phy_dev, 0);
	ret |= phy_dev_speed_set(phy_dev, PHY_SPEED_10000, PHY_DUPLEX_FULL);
	pon_core = core;
	pon_base = base;

	phy_dev->trxbus = trxbus_save;

	return ret;
}
EXPORT_SYMBOL(merlin_core_init);

int merlin_core_uninit(int core)
{
	phy_dev_t *phy_dev = phy_dev_get(PHY_TYPE_MERLIN8_PHY1, 0x10 + core);
	int trxbus_save;

	if (!phy_dev)
		return -1;

	/* skip serdes_access_config() gpio config if trxbus exists */
	trxbus_save = phy_dev->trxbus;
	phy_dev->trxbus = -1;

	phy_dev_power_set(phy_dev, 0);
	phy_dev_speed_set(phy_dev, PHY_SPEED_UNKNOWN, PHY_DUPLEX_UNKNOWN);
	pon_core = -1;
	pon_base = NULL;

	phy_dev->trxbus = trxbus_save;

	return 0;
}
EXPORT_SYMBOL(merlin_core_uninit);

int merlin_core_txfir_get(int core, int8_t *pre, int8_t *main, int8_t *post1, int8_t *post2)
{
	phy_dev_t *phy_dev = phy_dev_get(PHY_TYPE_MERLIN8_PHY1, 0x10 + core);

	if (!phy_dev)
		return -1;

	return merlin8_phy1_read_tx_afe(phy_dev, MERLIN8_PHY1_TX_AFE_PRE, pre) ||
		merlin8_phy1_read_tx_afe(phy_dev, MERLIN8_PHY1_TX_AFE_MAIN, main) ||
		merlin8_phy1_read_tx_afe(phy_dev, MERLIN8_PHY1_TX_AFE_POST1, post1) ||
		merlin8_phy1_read_tx_afe(phy_dev, MERLIN8_PHY1_TX_AFE_POST2, post2);
}
EXPORT_SYMBOL(merlin_core_txfir_get);

int merlin_core_txfir_set(int core, int8_t pre, int8_t main, int8_t post1, int8_t post2)
{
	phy_dev_t *phy_dev = phy_dev_get(PHY_TYPE_MERLIN8_PHY1, 0x10 + core);

	if (!phy_dev)
		return -1;
	
	return merlin8_phy1_apply_txfir_cfg(phy_dev, pre, main, post1, post2);
}
EXPORT_SYMBOL(merlin_core_txfir_set);

#include "merlin8_phy1_diag.h"
#include "merlin8_phy1_access.h"
#include "merlin8_phy1_functions.h"

static int merlin_pon_link;

static err_code_t merlin8_phy1_get_eye_scan(srds_access_t *sa__, uint32_t buf[64][63])
{
	INIT_SRDS_ERR_CODE
	uint32_t stripe[EYE_SCAN_DISPLAY_SRIPE_SIZE] = { 0 };
	uint16_t status = 0;
	int16_t x,y;
	uint8_t dig_lpbk_en;
	int16_t slicer_range_mV;
	err_code_t ret;

	dig_lpbk_en = rd_dig_lpbk_en();
	if (dig_lpbk_en) {
		printk("Eye scan is not supported while digital loopback is enabled\n");
		return ERR_CODE_INVALID_DIG_LPBK_STATE;
	}

	ret = merlin8_phy1_INTERNAL_ladder_setting_to_mV(sa__, 31, rd_p1_thresh_sel(), INVALID_SLICER, &slicer_range_mV);
	if (ret)
		goto Exit;

	ret = merlin8_phy1_meas_eye_scan_start(sa__, EYE_SCAN_HORIZ);
	if (ret)
		goto Exit;

	for (y = EYE_SCAN_NRZ_VERTICAL_IDX_MAX * 2; y >= 0; y -= EYE_SCAN_NRZ_VERTICAL_STEP) {
		if (!merlin_pon_link) {
			printk("Eye scan is not supported while Merlin PON link is down\n");
			ret = -1;
			goto Exit;
		}

		ret = merlin8_phy1_read_eye_scan_stripe(sa__, stripe, &status);
		if (ret)
			goto Exit;

		for (x = 0; x < EYE_SCAN_DISPLAY_SRIPE_SIZE; x++) {
			buf[x][y] = stripe[x];
		}
	}

Exit:
	merlin8_phy1_meas_eye_scan_done(sa__);
	return ret;
}

int merlin_pon_eye(uint32_t buf[64][63])
{
	phy_dev_t *phy_dev;
	int core = 0;

	if (pon_core > 0)
		core = pon_core;

	phy_dev = phy_dev_get(PHY_TYPE_MERLIN8_PHY1, 0x10 + core);
	if (!phy_dev)
		return -1;

	if (!merlin_pon_link)
		return -1;

	return merlin8_phy1_get_eye_scan(phy_dev, buf);
}
EXPORT_SYMBOL(merlin_pon_eye);

void merlin_pon_link_set(int enable)
{
	merlin_pon_link = enable;
}
