/*
   Copyright (c) 2017 Broadcom Corporation
   All Rights Reserved

   <:label-BRCM:2017:DUAL/GPL:standard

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

/*
 *  Created on: Sep 2017
 *      Author: li.xu@broadcom.com
 */

/*
 * Phy drivers for 10G Active Ethernet Serdes
 */
#include "phy_drv_dsl_serdes.h"
#include "Serdes146Class/phy_drv_merlin16.h"
#include "serdes_access.h"
#include "merlin16_shortfin_diag.h"
#if defined(CONFIG_BCM_PHYDIAG_SERDES_ETH)
#include "BcmDiagSerdesEth.h"
#include "Serdes146Class/merlin16_shortfin_ucode_image.h"
#endif

static void dsl_merlin16_serdes_link_stats(phy_dev_t *phy_dev);
static int dsl_merlin16_speed_set(phy_dev_t *phy_dev, phy_speed_t speed, phy_duplex_t duplex);
static int _merlin_core_power_op(phy_dev_t *phy_dev, int power_level);
static int _phy_txfir_cfg_get(phy_dev_t *phy_dev, int8_t *pre, int8_t *main, int8_t *post1, int8_t *post2, int8_t *hpf);
static int _phy_txfir_cfg_set(phy_dev_t *phy_dev, int8_t pre, int8_t main, int8_t post1, int8_t post2, int8_t hpf);

static int dsl_merlin16_light_detected(phy_dev_t *phy_dev)
{
    phy_serdes_t *phy_serdes = phy_dev->priv;
    if (phy_serdes->signal_detect_gpio == -1 || phy_serdes->sfp_module_type == SFP_FIXED_PHY)
        return 1;

    return merlin_ext_signal_detected(phy_dev);
}

#define MAX_146CORES 3
#define MAX_146USXGMII_PORTS 4
static phy_serdes_t serdes_146class[MAX_146CORES][MAX_146USXGMII_PORTS] =
{
    {{
        .phy_type = PHY_TYPE_146CLASS_SERDES,
#if defined(CONFIG_BCM963146)
        .speed_caps = PHY_CAP_AUTONEG|PHY_CAP_2500|PHY_CAP_1000_FULL|PHY_CAP_100_FULL|PHY_CAP_10_FULL,
        .inter_phy_types = INTER_PHY_TYPES_AUS1KXR2KXR_M,
#elif defined(CONFIG_BCM94912) || defined(CONFIG_BCM96813) || defined(CONFIG_BCM96765) || defined(CONFIG_BCM96766)
        .speed_caps = PHY_CAP_AUTONEG|PHY_CAP_10000|PHY_CAP_5000|PHY_CAP_2500|PHY_CAP_1000_FULL|PHY_CAP_100_FULL|PHY_CAP_10_FULL,
        .inter_phy_types = INTER_PHY_TYPES_AUS1KXR2KXR5KXR10R_M,
#elif defined(CONFIG_BCM96764)
        .speed_caps = PHY_CAP_AUTONEG|PHY_CAP_5000|PHY_CAP_2500|PHY_CAP_1000_FULL|PHY_CAP_100_FULL|PHY_CAP_10_FULL,
        .inter_phy_types = INTER_PHY_TYPES_AQUS1KXR2KXR5KXR_M,
#endif
        .link_stats = dsl_merlin16_serdes_link_stats,
        .config_speed = PHY_SPEED_AUTO,
        .power_mode = SERDES_BASIC_POWER_SAVING,
        .power_admin_on = 1,
        .speed_set = dsl_merlin16_speed_set,
        .power_set = _merlin_core_power_op,
        .cur_power_level = -1,
        .light_detected = dsl_merlin16_light_detected,
        .read_txfir_reg = merlin16_read_txfir_reg,
        .write_txfir_reg = merlin16_write_txfir_reg,
        .txfir_cfg_get = _phy_txfir_cfg_get,
        .txfir_cfg_set = _phy_txfir_cfg_set,
        .silent_start_light_detected = dsl_serdes_sfp_silent_start_light_detected,
        .laser_op = serdes_access_lane_enable,
    }},
    {{
        .phy_type = PHY_TYPE_146CLASS_SERDES,
#if defined(CONFIG_BCM963146)
#define CONFIG_BCM963146_TESTING
#if defined(CONFIG_BCM963146_TESTING)
        .speed_caps = PHY_CAP_AUTONEG|PHY_CAP_5000|PHY_CAP_2500|PHY_CAP_1000_FULL|PHY_CAP_100_FULL|PHY_CAP_10_FULL,
        .inter_phy_types = INTER_PHY_TYPES_AMUS1KXR2KXR5KXR_M,
#else
        .speed_caps = PHY_CAP_AUTONEG|PHY_CAP_2500|PHY_CAP_1000_FULL|PHY_CAP_100_FULL|PHY_CAP_10_FULL,
        .inter_phy_types = INTER_PHY_TYPES_AUS1KXR2KXR_M,
#endif
#elif defined(CONFIG_BCM94912) || defined(CONFIG_BCM96766)
        .speed_caps = PHY_CAP_AUTONEG|PHY_CAP_10000|PHY_CAP_5000|PHY_CAP_2500|PHY_CAP_1000_FULL|PHY_CAP_100_FULL|PHY_CAP_10_FULL,
        .inter_phy_types = INTER_PHY_TYPES_AUS1KXR2KXR5KXR10R_M,
#elif defined(CONFIG_BCM96764)
        //.speed_caps = PHY_CAP_AUTONEG|PHY_CAP_10000|PHY_CAP_5000|PHY_CAP_2500|PHY_CAP_1000_FULL|PHY_CAP_100_FULL|PHY_CAP_10_FULL,
        //.inter_phy_types = INTER_PHY_TYPES_AUS1KXR2KXR5KXR10R_M,
        .speed_caps = PHY_CAP_AUTONEG|PHY_CAP_2500|PHY_CAP_1000_FULL|PHY_CAP_100_FULL|PHY_CAP_10_FULL,
        .inter_phy_types = INTER_PHY_TYPES_AQUS1KXR2KXR_M,
#elif defined(CONFIG_BCM96813)
        .speed_caps = PHY_CAP_AUTONEG|PHY_CAP_10000|PHY_CAP_5000|PHY_CAP_2500|PHY_CAP_1000_FULL|PHY_CAP_100_FULL|PHY_CAP_10_FULL,
        .inter_phy_types = INTER_PHY_TYPES_AMUS1KXR2KXR5KXR10R_M,
#endif
        .link_stats = dsl_merlin16_serdes_link_stats,
        .config_speed = PHY_SPEED_AUTO,
        .power_mode = SERDES_BASIC_POWER_SAVING,
        .power_admin_on = 1,
        .speed_set = dsl_merlin16_speed_set,
        .light_detected = dsl_merlin16_light_detected,
        .cur_power_level = -1,
        .power_set = _merlin_core_power_op,
        .read_txfir_reg = merlin16_read_txfir_reg,
        .write_txfir_reg = merlin16_write_txfir_reg,
        .txfir_cfg_get = _phy_txfir_cfg_get,
        .txfir_cfg_set = _phy_txfir_cfg_set,
        .silent_start_light_detected = dsl_serdes_sfp_silent_start_light_detected,
        .laser_op = serdes_access_lane_enable,
    }},
    {{
        .phy_type = PHY_TYPE_146CLASS_SERDES,
        .speed_caps = PHY_CAP_AUTONEG|PHY_CAP_10000|PHY_CAP_5000|PHY_CAP_2500|PHY_CAP_1000_FULL|PHY_CAP_100_FULL|PHY_CAP_10_FULL,
        .inter_phy_types = INTER_PHY_TYPES_AMUS1KXR2KXR5KXR10R_M,
        .link_stats = dsl_merlin16_serdes_link_stats,
        .config_speed = PHY_SPEED_AUTO,
        .power_mode = SERDES_BASIC_POWER_SAVING,
        .power_admin_on = 1,
        .speed_set = dsl_merlin16_speed_set,
        .light_detected = dsl_merlin16_light_detected,
        .cur_power_level = -1,
        .power_set = _merlin_core_power_op,
        .read_txfir_reg = merlin16_read_txfir_reg,
        .write_txfir_reg = merlin16_write_txfir_reg,
        .txfir_cfg_get = _phy_txfir_cfg_get,
        .txfir_cfg_set = _phy_txfir_cfg_set,
        .silent_start_light_detected = dsl_serdes_sfp_silent_start_light_detected,
        .laser_op = serdes_access_lane_enable,
    }}
};

#if defined(CONFIG_BCM_PHYDIAG_SERDES_ETH)

uint8 *merlin_get_ucode_image (unsigned char diagCoreIdx)
{
	uint8 *pImage;

	if(BcmSerdesDiagIsDnloadImageAvailable(diagCoreIdx))
		pImage = BcmSerdesDiagGetDnloadImage(diagCoreIdx);
	else
		pImage = merlin16_shortfin_ucode_image;

	return pImage;
}

uint16 merlin_get_ucode_image_size (unsigned char diagCoreIdx)
{
	uint16 size;

	if(BcmSerdesDiagIsDnloadImageAvailable(diagCoreIdx))
		size = BcmSerdesDiagGetDnloadImageSize(diagCoreIdx);
	else
		size = MERLIN16_SHORTFIN_UCODE_IMAGE_SIZE;

	return size;
}

uint16 merlin_get_ucode_image_crc (unsigned char diagCoreIdx)
{
	uint16 crc;

	if(BcmSerdesDiagIsDnloadImageAvailable(diagCoreIdx))
		crc = BcmSerdesDiagGetDnloadImageCrc(diagCoreIdx);
	else
		crc = MERLIN16_SHORTFIN_UCODE_IMAGE_CRC;

	return crc;
}

static int BcmDiagSerdesInit(srds_access_t *sa__)
{
	srds_info_t *info_ptr = merlin16_shortfin_INTERNAL_get_merlin16_shortfin_info_ptr(sa__);
	phy_serdes_t *phy_serdes = sa__->priv;

	info_ptr->signature = 0;
	phy_serdes->print_log = 1;
	return merlin16_serdes_init(sa__);
}

static int BcmDiagSerdesPostInit(srds_access_t *sa__)
{
	return phy_dsl_serdes_post_init(sa__);
}

static err_code_t BcmDiagSerdesPmdRegRead(srds_access_t *sa__, void *pBuf, uint addr, int nBytes)
{
	err_code_t  res = ERR_CODE_NONE;
	uint16_t    *pData = pBuf;
	int         i;
	uint8_t     laneAddr;

	laneAddr = (uint8_t)((addr >> 16) & 0xF);
	merlin16_shortfin_set_lane(sa__, laneAddr);
	for (i = 0; i < (nBytes >> 1); i++) {
		*(pData+i) = _merlin16_shortfin_pmd_rde_reg(sa__, (uint16_t)addr+i, &res);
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
	BcmDiagWriteString(sa__->core_index, DIAG_SERDES_CLIENT,
		"BcmDiagSerdesLpMacRegRead: Not implemented!");
	return ERR_CODE_NONE;
}

static err_code_t BcmDiagSerdesMemRead(srds_access_t *sa__, void *pBuf, uint addr, int nBytes)
{
	err_code_t  res;
	merlin16_shortfin_INTERNAL_rdblk_callback_arg_t   arg;

	arg.mem_ptr = pBuf;
	arg.sa      = sa__;
	res = merlin16_shortfin_INTERNAL_rdblk_uc_generic_ram(sa__,
		addr, (uint16_t)nBytes, 0, (uint16_t)nBytes, &arg, merlin16_shortfin_INTERNAL_rdblk_callback);

	return res;
}

static int BcmDiagSerdesRdEventLog(srds_access_t *sa__,
	uint8_t micro_num, uint8_t bypass_micro, char *pBuf)
{
	merlin16_shortfin_INTERNAL_rdblk_callback_arg_t   arg;
	err_code_t  res;
	int nRead = 0;

	arg.mem_ptr = pBuf;
	arg.sa      = sa__;
	res = merlin16_shortfin_INTERNAL_read_event_log_with_callback(sa__,
		micro_num, bypass_micro, &arg, merlin16_shortfin_INTERNAL_rdblk_callback);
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
	BcmDiagWriteString(sa__->core_index, DIAG_SERDES_CLIENT,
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
	srds_info_t *info_ptr = merlin16_shortfin_INTERNAL_get_merlin16_shortfin_info_ptr(sa__);
	
	info_ptr->signature = 0;
	return merlin16_shortfin_init_merlin16_shortfin_info(sa__);
}

static void BcmDiagSerdesClrInfoSignature(srds_access_t *sa__)
{
	srds_info_t *info_ptr = merlin16_shortfin_INTERNAL_get_merlin16_shortfin_info_ptr(sa__);
	
	info_ptr->signature = 0;
}

static int BcmDiagGetSrdsInfoWithCheck(srds_access_t *sa__, diag_srds_info_t *pDiagSrdsInfo)
{
	srds_info_t *info_ptr;
	int res = 0;

	info_ptr = merlin16_shortfin_INTERNAL_get_merlin16_shortfin_info_ptr_with_check(sa__);
	if(NULL != info_ptr) {
		pDiagSrdsInfo->hw_exception_mem_ram_base    = info_ptr->micro_var_ram_base;		// GDB stub uses micro_var_ram_base for regs read
		pDiagSrdsInfo->trace_memory_concurrent_read = info_ptr->trace_memory_concurrent_read;
		pDiagSrdsInfo->trace_mem_ram_size           = info_ptr->trace_mem_ram_size;
	}
	else
		res = 1;

	return res;
}

static void BcmDiagSerdesSetTxEqPreset(srds_access_t *sa__, uint32_t txEqPreset)
{
	BcmDiagWriteString(sa__->core_index, DIAG_SERDES_CLIENT,
		"BcmDiagSerdesSetTxEqPreset: Not implemented!");
}

static void BcmDiagSerdesMacTxEqPreset(srds_access_t *sa__, int txeq)
{
	BcmDiagWriteString(sa__->core_index, DIAG_SERDES_CLIENT,
		"BcmDiagSerdesMacTxEqPreset: Not implemented!");
}

static err_code_t BcmDiagSerdesPmdWrPram(srds_access_t *sa__, int wrCmd, unsigned int val)
{
	return merlin16_shortfin_pmd_wr_pram(sa__, (uint8_t)val);
}

srdsDiagApiDepFunctions serdesDiag146DepApiFuncs =
{
	.srdsInit       = BcmDiagSerdesInit,
	.srdsPostInit   = BcmDiagSerdesPostInit,
	.srdsDisplayDiagData    = merlin16_shortfin_display_diag_data_core,
	.srdsUcCmd      = (srdsUcCmdType)merlin16_shortfin_pmd_uc_cmd,
	.srdsPmdRdReg   = BcmDiagSerdesPmdRegRead,
	.srdsMacRdReg   = BcmDiagSerdesMacRegRead,
	.srdsLpMacRdReg = BcmDiagSerdesLpMacRegRead,
	.srdsRdBlkRam   = BcmDiagSerdesMemRead,
	.srdsRdBlkProgRam   = (srdsRdBlkProgRamType)BcmDiagSerdesMemRead,
	.srdsRdEventLog = BcmDiagSerdesRdEventLog,
	.srdsPmdWrReg   = merlin16_shortfin_acc_wr_reg,
	.srdsMacWrReg   = BcmDiagSerdesMacWrReg,
	.srdsLpMacWrReg = BcmDiagSerdesLpMacWrReg,
	.srdsPmdMskWrReg    = merlin16_shortfin_acc_mwr_reg,
	.srdsMacMskWrReg    = BcmDiagSerdesMacMskWrReg,
	.srdsWrLMem     = merlin16_shortfin_wr_long_uc_mem,
	.srdsWrWMem     = merlin16_shortfin_wrw_uc_mem,
	.srdsWrBMem     = merlin16_shortfin_wrb_uc_mem,
	.srdsClrInfoSig = BcmDiagSerdesClrInfoSignature,
	.diagSrdsGetInfoWithCheck   = BcmDiagGetSrdsInfoWithCheck,
	.srdsForceInitInfo  = BcmDiagSerdesForceInitInfo,
	.srdsSetLane    = merlin16_shortfin_set_lane,
	.srdsSetTxEqPreset  = BcmDiagSerdesSetTxEqPreset,
	.srdsMacTxEqPreset  = BcmDiagSerdesMacTxEqPreset,
	.srdsPmdWrPram  = BcmDiagSerdesPmdWrPram,
	.diagSrdsMutexLock    = BcmDiagSerdesMutexLock,
	.diagSrdsMutexUnlock  = BcmDiagSerdesMutexUnlock,
	.diagSrdsMutexTryLock = BcmDiagSerdesMutexTrylock
};

void merlin16_shortfin_report_raw_eye_scan_stripe(srds_access_t *sa__, uint32_t *buffer, uint16_t size)
{
    BcmDiagWriteData(((DIAG_SERDES_CLIENT << DIAG_DRV_TYPE_SHIFT) | (sa__->core_index << DIAG_DRV_LINE_SHIFT) | LOG_CMD_SERDES_EYEDATA), (char *)buffer, sizeof(uint32_t) * size, NULL, 0);
}

#endif  // CONFIG_BCM_PHYDIAG_SERDES_ETH

static int total_cores;
int phy_drv_serdes146_get_total_cores(void)
{
    return total_cores;
}

phy_dev_t *phy_drv_serdes146_get_phy_dev(int core_num, int port_num)
{
    phy_serdes_t *phy_serdes = &serdes_146class[core_num][port_num];
    phy_dev_t *phy_dev = phy_serdes->phy_dev;
    return phy_dev;
}

// extern uint32_t *lxDbgBase;
static int phy_drv_serdes_146class_init_lock(phy_dev_t *phy_dev)
{
    phy_dev_t *phy_dev_mmaster = mphy_get_master(phy_dev);
    phy_serdes_t *phy_serdes, *phy_serdes_mmaster = phy_dev_mmaster->priv;
    int i, j;

    mutex_lock(&serdes_mutex);

    phy_serdes = &serdes_146class[phy_dev->core_index][phy_dev->usxgmii_m_index];
    if (phy_serdes->inited)
    {
        printk("****** Duplicated Serdes at address %d defined in board parameter.\n", phy_dev->addr);
        BUG();
    }

#if defined(CONFIG_BCM_PHYDIAG_SERDES_ETH)
    BcmDiagSerdesEthRegister(phy_dev, phy_dev->core_index, &serdesDiag146DepApiFuncs);
#endif

    /* Polulate all non defined arrays */
    if (serdes_146class[0][1].speed_caps == 0)
    {
        for(i=0; i<ARRAY_SIZE(serdes_146class[0]); i++)
            for(j=1; j<ARRAY_SIZE(serdes_146class); j++)
                if (serdes_146class[j][i].speed_caps == 0)
                    memcpy(&serdes_146class[j][i], &serdes_146class[j][0], sizeof(phy_serdes_t));
    }

    phy_serdes->print_log = 1;
    phy_serdes->power_admin_on = 1;

    phy_serdes->usxgmii_m_index = phy_dev->usxgmii_m_index;
    phy_serdes->core_num = phy_dev->core_index;
    phy_serdes->handle = phy_dev->priv;
    phy_dev->priv = phy_serdes;

    phy_drv_serdes_adjust_speed(phy_dev, 0);

    phy_serdes->phy_dev = phy_dev;
    printk("\n" NtcClr "=== Start of 10G Active Ethernet Initialization for core %d port %d ===" DflClr "\n",
        phy_serdes->core_num, phy_dev->usxgmii_m_index);

    if (total_cores <= phy_serdes->core_num)
        total_cores = phy_serdes->core_num + 1;

    phy_dsl_serdes_init(phy_dev);

    if (!phy_dev_is_mphy(phy_dev) || mphy_is_master(phy_dev))
        merlin16_serdes_init(phy_dev);
    else
    {
        phy_serdes->cur_power_level = phy_serdes_mmaster->cur_power_level;
        phy_serdes->inited = 1; /* 1 means finished basic init other than the final speed */
    }

    phy_dsl_serdes_post_init(phy_dev);

    if (phy_serdes->inited == 1)
        phy_serdes->inited = 2;
    printk(NtcClr "=== End of 10G Active Ethernet Initialization for core %d port %d ===" DflClr "\n",
        phy_serdes->core_num, phy_dev->usxgmii_m_index);

    mutex_unlock(&serdes_mutex);

    return 0;
}

static int dsl_merlin16_xfi_polarity_set(phy_dev_t *phy_dev, int inverse, int tx_dir)
{
    int ret;
    uint16_t val;
    int reg;

    reg = tx_dir? 0xd0e3: 0xd0d3;
    val = merlin_pmi_read16(phy_dev->core_index, phy_dev->lane_index, 1, reg);
    val &= ~1;
    val |= inverse? 1:0;
    ret = merlin_pmi_write16(phy_dev->core_index, phy_dev->lane_index, 1, reg, val, 0);
    val = merlin_pmi_read16(phy_dev->core_index, phy_dev->lane_index, 1, reg);
    return ret;
}

static int dsl_merlin16_xfi_tx_polarity_set(phy_dev_t *phy_dev, int inverse)
{
    return dsl_merlin16_xfi_polarity_set(phy_dev, inverse, 1);
}

static int dsl_merlin16_xfi_rx_polarity_set(phy_dev_t *phy_dev, int inverse)
{
    return dsl_merlin16_xfi_polarity_set(phy_dev, inverse, 0);
}

static int dsl_merlin16_priv_fun_lock(phy_dev_t *phy_dev, int op_code, va_list ap)
{
    phy_serdes_t *phy_serdes = phy_dev->priv;
    int reg;
    int val;
    uint32_t *valp;
    int ret = 0;
    phy_txfir_t *txfir;

    mutex_lock(&serdes_mutex);

    if ((op_code == PHY_OP_RD_MDIO ||
            op_code == PHY_OP_WR_MDIO) &&
            (ret = dsl_serdes_check_power(phy_dev)))
        goto end;

    switch(op_code)
    {
        case PHY_OP_RD_MDIO:
            reg = va_arg(ap, int);
            valp = va_arg(ap, uint32_t *);
            *valp = merlin_pmi_read16(phy_serdes->core_num, 0, reg >> 16, reg & 0xffff);
            break;
        case PHY_OP_WR_MDIO:
            reg = va_arg(ap, int);
            val = va_arg(ap, int);
            ret = merlin_pmi_write16(phy_serdes->core_num, 0, reg >> 16, reg & 0xffff, (uint16_t)val, 0);
            break;
        case PHY_OP_SET_TXFIR:
            txfir = va_arg(ap, phy_txfir_t *);
            ret = dsl_txfir_set(phy_dev, txfir);
            break;
        case PHY_OP_GET_TXFIR:
            txfir = va_arg(ap, phy_txfir_t *);
            ret = dsl_txfir_get(phy_dev, txfir);
            break;
        default:
            ret = dsl_serdes_priv_fun(phy_dev, op_code, ap);
    }

end:
    mutex_unlock(&serdes_mutex);
    return ret;
}

static int _phy_diag_lock(phy_dev_t *phy_dev, int level)
{
    int ret;
    mutex_lock(&serdes_mutex);
    ret = merlin16_shortfin_display_diag_data(phy_dev, level);
    mutex_unlock(&serdes_mutex);
    return ret;
}

static int _phy_txfir_cfg_set(phy_dev_t *phy_dev, int8_t pre, int8_t main, int8_t post1, int8_t post2, int8_t hpf)
{
    int rc;

    if(!(rc = merlin16_shortfin_apply_txfir_cfg(phy_dev, pre, main, post1, post2)))
        rc = merlin16_shortfin_config_tx_hpf(phy_dev, hpf);
    return rc;
}

static int _phy_txfir_cfg_get(phy_dev_t *phy_dev, int8_t *pre, int8_t *main, int8_t *post1, int8_t *post2, int8_t *hpf)
{
    int rc;
    rc = merlin16_shortfin_read_tx_afe(phy_dev, TX_AFE_PRE, pre) ||
        merlin16_shortfin_read_tx_afe(phy_dev, TX_AFE_MAIN, main) ||
        merlin16_shortfin_read_tx_afe(phy_dev, TX_AFE_POST1, post1) ||
        merlin16_shortfin_read_tx_afe(phy_dev, TX_AFE_POST2, post2) ||
        merlin16_shortfin_rd_tx_hpf_config(phy_dev, hpf);
    return 0;
}

static int _phy_shared_clock_set(phy_dev_t *phy_dev)
{
    phy_dev_t *phy_next = cascade_phy_get_next(phy_dev);

    if (PhyIsSharedRefClkSet(phy_dev))
        return 0;

    if (!phy_dev->shared_ref_clk_mhz)
    {
        if (phy_next)
            phy_dev->shared_ref_clk_mhz = phy_next->shared_ref_clk_mhz;
        else
            return 0;
    }

	PhySetSharedRefClk(phy_dev);
    printk("Set Serdes at address %d shared reference clock %dMHz.\n", phy_dev->addr, phy_dev->shared_ref_clk_mhz);
    return merlin16_shortfin_set_shared_clock(phy_dev);
}

static int _phy_temp_get(phy_dev_t *phy_dev, int16_t *temp)
{
	srds_access_t *sa__ = phy_dev;
	uint16_t tmon;

	ESTM(tmon=rdc_micro_pvt_tempdata_rmi());
	*temp = (int16_t)((45000000 - (54956 * tmon))/100000);
	return 0;
}

phy_drv_t phy_drv_serdes_146class =
{
    .init = phy_drv_serdes_146class_init_lock,
    .phy_type = PHY_TYPE_146CLASS_SERDES,
    .read_status = phy_dsl_serdes_read_status_lock,
    .apd_get = dsl_serdes_apd_get,
    .apd_set = dsl_serdes_apd_set_lock,
    .speed_set = dsl_serdes_cfg_speed_set_lock,
    .caps_get = dsl_serdes_caps_get,
    .caps_set = dsl_serdes_caps_set_lock,
    .config_speed_get = dsl_serdes_speed_get,
    .priv_fun = dsl_merlin16_priv_fun_lock,
    .power_set = phy_dsl_serdes_power_set_lock,
    .power_get = phy_dsl_serdes_power_get,
    .inter_phy_types_get = dsl_serdes_inter_phy_types_get,
    .get_phy_name = dsl_serdes_get_phy_name,
    .dev_add = phy_dsl_serdes_dev_add_lock,
    .dt_priv = phy_dsl_serdes_dt_priv,
    .leds_init = dsl_phy_leds_init,
    .diag = _phy_diag_lock,
    .c45_read = serdes_access_read,
    .c45_write = serdes_access_write,
    .c45_read_mask = serdes_access_read_mask,
    .c45_write_mask = serdes_access_write_mask,
    .configured_inter_phy_speed_type_set = dsl_serdes_cfg_speed_mode_set_lock,
    .xfi_tx_polarity_inverse_set = dsl_merlin16_xfi_tx_polarity_set,
    .xfi_rx_polarity_inverse_set = dsl_merlin16_xfi_rx_polarity_set,
    .txfir_cfg_get = _phy_txfir_cfg_get,
    .txfir_cfg_set = dsl_serdes_txfir_set_lock,
    .shared_clock_set = _phy_shared_clock_set,
    .phy_temp_get = _phy_temp_get,
    .silent_start_get = phy_dev_sltstt_get,
    .silent_start_set = phy_dev_sltstt_set_lock,
#if defined(CONFIG_BCM963146)
    .name = "2.5GAE",
#else
    .name = "10GAE",
#endif
};

static void dsl_merlin16_serdes_link_stats(phy_dev_t *phy_dev)
{
    merlin_chk_lane_link_status(phy_dev);
}

static void merlin_set_msbus_clk_source(phy_dev_t *phy_dev, int power_level)
{
#if defined(ETH_PHY_TOP_XPORT0_CLK_CNTRL)
    uint32_t v32;
    phy_serdes_t *phy_serdes = phy_dev->priv;
    int power_level0, power_level1;
    int cur_source;
    phy_serdes_t *phy_serdes0, *phy_serdes1;

    if(phy_dev->core_index > 1)
        return;

    if (phy_serdes->cur_power_level == power_level)
        return;

    phy_serdes0 = &serdes_146class[0][0];
    phy_serdes1 = &serdes_146class[1][0];

    if (phy_dev->core_index)
    {
        power_level1 = power_level;
        if (phy_serdes0->inited)
            power_level0 = serdes_146class[0][0].cur_power_level;
        else
            power_level0 = 0;
    }
    else
    {
        power_level0 = power_level;
        if (phy_serdes1->inited)
            power_level1 = serdes_146class[1][0].cur_power_level;
        else
            power_level1 = 0;
    }

    v32 = *ETH_PHY_TOP_XPORT0_CLK_CNTRL;
    cur_source = v32 & ETHSW_XPORT0_CLK_CNTRL_MSBUS_CLK_SEL;

    /* We want to set MSBUS clock source to external XGPHY if both are available because
        SFP module needs to scan different speedand will constantly affect peer Serdes */
    if (power_level0 && power_level1 &&
        ((phy_serdes0->sfp_module_type == SFP_FIXED_PHY && phy_serdes1->sfp_module_type != SFP_FIXED_PHY) ||
        (phy_serdes1->sfp_module_type == SFP_FIXED_PHY && phy_serdes0->sfp_module_type != SFP_FIXED_PHY)) &&
        ((cur_source == 0 && phy_serdes0->sfp_module_type != SFP_FIXED_PHY) ||
        (cur_source == 1 && phy_serdes1->sfp_module_type != SFP_FIXED_PHY)))
        goto flip;

    if ((cur_source && power_level1) || (!cur_source && power_level0) || (!power_level0 && !power_level1))
        return;

    /* We need to flip source */
flip:
    if (cur_source)
        v32 &= ~ETHSW_XPORT0_CLK_CNTRL_MSBUS_CLK_SEL;
    else
        v32 |= ETHSW_XPORT0_CLK_CNTRL_MSBUS_CLK_SEL;

    *ETH_PHY_TOP_XPORT0_CLK_CNTRL = v32;
#endif
}

static int _merlin_core_power_op(phy_dev_t *phy_dev, int power_level)
{
    int ret;
    /*
        For USXGMII-M mode, we will let cascading PHY do the power down and keep
        Serdes on all the time, because Serdes is the aggregation of four ports of
        cascaded Copper PHY, while cascaded Copper PHY has separate four ports
    */
    if (phy_dev_is_mphy(phy_dev))
    {
        if (power_level == 0)
            return 0;
        phy_dev = mphy_get_master(phy_dev);
    }

    merlin_set_msbus_clk_source(phy_dev, power_level);
    ret = merlin_core_power_op(phy_dev, power_level);
    if (power_level == SERDES_POWER_UP)
    {
        phy_serdes_polarity_config(phy_dev);
        phy_dsl_txfir_init(phy_dev);
    }

    return ret;
}

static int dsl_merlin16_speed_set(phy_dev_t *phy_dev, phy_speed_t speed, phy_duplex_t duplex)
{
    int rc;
    phy_serdes_t *phy_serdes = phy_dev->priv;

    rc = merlin_speed_set(phy_dev, speed, duplex);

    phy_serdes->inited = 3;
    phy_serdes->print_log = 0;
    return rc;
}

