/*
   Copyright (c) 2023 Broadcom Corporation
   All Rights Reserved

    <:label-BRCM:2023:DUAL/GPL:standard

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

#include "BcmDiagSerdesEth.h"

#define SERDES_CORE0    0
#define SERDES_CORE1    1

#if defined(CONFIG_BCM963146) || defined(CONFIG_BCM96813) || defined(CONFIG_BCM968375)
#define  DIAG_SERDES_CORE_BITMAP    ((1 << SERDES_CORE0) | (1 << SERDES_CORE1))
#define  DIAG_SERDES_CORE_MAX       2
#else
#define  DIAG_SERDES_COREBITMAP     0
#define  DIAG_SERDES_CORE_MAX       1
#endif

#if defined(PHY_146CLASS_SERDES)
#define  DIAG_SERDES_ETH_TIMER      TIMER_EXPIRE_20MS
#else
#define  DIAG_SERDES_ETH_TIMER      TIMER_EXPIRE_10MS
#endif

static bcmSerdesDiagCtrlType serdesDiagCtrl[DIAG_SERDES_CORE_MAX] = { 0 };

#if defined(PHY_146CLASS_SERDES)
void BcmDiagSerdesMutexLock(srds_access_t *sa__)
{
    mutex_lock(&serdes_mutex);
}

void BcmDiagSerdesMutexUnlock(srds_access_t *sa__)
{
    mutex_unlock(&serdes_mutex);
}

bool BcmDiagSerdesMutexTrylock(srds_access_t *sa__)
{
    return mutex_trylock(&serdes_mutex);
}

#else
void BcmDiagSerdesMutexLock(srds_access_t *sa__)
{
    phy_dev_mutex_lock((phy_dev_t *)sa__);
}

void BcmDiagSerdesMutexUnlock(srds_access_t *sa__)
{
    phy_dev_mutex_unlock((phy_dev_t *)sa__);
}

bool BcmDiagSerdesMutexTrylock(srds_access_t *sa__)
{
    phy_dev_t *phy_dev = (phy_dev_t *)sa__;
    return mutex_trylock(&phy_dev->lock);
}
#endif

int BcmDiagIsSerdesEthCoreMapped(int serdesCoreId)
{
    return (DIAG_SERDES_CORE_BITMAP & (1 << serdesCoreId));
}

uint8 BcmDiagSerdesEvalRunning(unsigned char diagCoreIdx)
{
    return serdesDiagCtrl[diagCoreIdx].evalRunning;
}

uint8 BcmDiagSerdesRegAcessAllowed(unsigned char diagCoreIdx)
{
    return !serdesDiagCtrl[diagCoreIdx].evalRunning;
}

uint32 BcmSerdesDiagGetDnloadImageVersion(unsigned char diagCoreIdx)
{
	uint32 ver;
	uint32 *pImg = (uint32 *) serdesDiagCtrl[diagCoreIdx].diagImageParam.pSdram;
	uint32 rdata = pImg[4];

	if (rdata == 0)
		rdata = 0x100;
	ver = pImg[(rdata >> 2) + 1];
	ver = ((ver >> 8) & 0xF000) | (ver & 0xF00) | (ver & 0xFF);

	return ver;
}

int BcmSerdesDiagIsDnloadImageAvailable(unsigned char diagCoreIdx)
{
	return (NULL != serdesDiagCtrl[diagCoreIdx].diagImageParam.pSdram);
}

uint8 *BcmSerdesDiagGetDnloadImage(unsigned char diagCoreIdx)
{
	char tmpStr[128];

	sprintf(tmpStr, "%s: pSdram=%p\n",
		__FUNCTION__, serdesDiagCtrl[diagCoreIdx].diagImageParam.pSdram);
	printk("%s", tmpStr);
	BcmDiagWriteString(diagCoreIdx, DIAG_SERDES_CLIENT, tmpStr);

	return serdesDiagCtrl[diagCoreIdx].diagImageParam.pSdram;
}

uint16 BcmSerdesDiagGetDnloadImageSize(unsigned char diagCoreIdx)
{
	char tmpStr[128];
	uint16 res;

	if (serdesDiagCtrl[diagCoreIdx].diagImageParam.pSdram)
		res = serdesDiagCtrl[diagCoreIdx].diagImageParam.size;
	else
		res = 0;

	sprintf(tmpStr, "%s: size=%d\n", __FUNCTION__, res);
	printk("%s", tmpStr);
	BcmDiagWriteString(diagCoreIdx, DIAG_SERDES_CLIENT, tmpStr);

	return res;
}

uint16 BcmSerdesDiagGetDnloadImageCrc(unsigned char diagCoreIdx)
{
	char tmpStr[128];
	uint16 res;

	if (serdesDiagCtrl[diagCoreIdx].diagImageParam.pSdram)
		res = serdesDiagCtrl[diagCoreIdx].imageCrc;
	else
		res = 0;

	sprintf(tmpStr, "%s: crc=0x%02x\n", __FUNCTION__, res);
	printk("%s", tmpStr);
	BcmDiagWriteString(diagCoreIdx, DIAG_SERDES_CLIENT, tmpStr);

	return res;
}

uint8 BcmSerdesDiagPrintToDiag(unsigned char diagCoreIdx)
{
	return serdesDiagCtrl[diagCoreIdx].printfToDiag;
}

#ifdef SUPPORT_SERDESDRV_GDB
uint8 BcmSerdesGdbAttached(unsigned char diagCoreIdx)
{
	return serdesDiagCtrl[diagCoreIdx].gdb_attached;
}
#endif

void BcmDiagSerdesEthDumpUcodeMem(int serdesCoreId)
{
	if(BcmDiagIsSerdesEthCoreMapped(serdesCoreId))
		BcmDiagSerdesDiagDumpUcodeMem(&serdesDiagCtrl[serdesCoreId], 0);
}

static void BcmSerdesDiagCmdCB(unsigned char diagCoreIdx, PDIAGDRV_DIAG pPhyDiag)
{
	if ((diagCoreIdx >= DIAG_SERDES_CORE_MAX) ||
		(!serdesDiagCtrl[diagCoreIdx].registered && (LOG_CMD_DEBUG != pPhyDiag->diagCmd)))
		return;

	switch (pPhyDiag->diagCmd) {
		case LOG_CMD_CONNECT:
			BcmDiagSerdesProcessCmd(&serdesDiagCtrl[diagCoreIdx], pPhyDiag);
#ifdef SUPPORT_SERDESDRV_GDB
			for (diagCoreIdx = 0;
				diagCoreIdx < DIAG_SERDES_CORE_MAX;
				diagCoreIdx++) {
				if (!serdesDiagCtrl[diagCoreIdx].registered)
					continue;
				serdesDiagCtrl[diagCoreIdx].evalFlowCtrl  = 1;  /* 0 - Xoff, 1 - Xon */
				serdesDiagCtrl[diagCoreIdx].evalUcLoad    = 0;  /* UC_LOAD_xxx states */
				serdesDiagCtrl[diagCoreIdx].evalUcLoadCnt = 0;  /* uCode mem writes count */
				serdesDiagCtrl[diagCoreIdx].evalUcMask    = 0;  /* last written mask */
			}
#endif
			break;
		case LOG_CMD_DEBUG:
		{
			DiagDebugData *pDbgCmd = (void *)pPhyDiag->diagMap;
			if (!serdesDiagCtrl[diagCoreIdx].registered &&
				(DIAG_DEBUG_CMD_TIMER_EXPIRE != pDbgCmd->cmd))
				return;

			switch (pDbgCmd->cmd) {
				case DIAG_DEBUG_CMD_TIMER_EXPIRE:
					if (DIAG_SERDES_ETH_TIMER == pDbgCmd->param1) {
						for (diagCoreIdx = 0;
							diagCoreIdx < DIAG_SERDES_CORE_MAX;
							diagCoreIdx++) {
							if (!serdesDiagCtrl[diagCoreIdx].registered)
								continue;
							BcmDiagSerdesProcessCmd(
								&serdesDiagCtrl[diagCoreIdx],
								pPhyDiag);
						}
					}
					break;
				case DIAG_DEBUG_CMD_RESET_GET_CAPS:
				{
					uint8_t       testFrame[sizeof(DiagDebugData) + 2];
					DiagDebugData *pDbgRsp = (DiagDebugData *) testFrame;
					uint16_t      *pData   = (uint16_t *) pDbgRsp->diagData;
			
					pDbgRsp->cmd = DIAG_DEBUG_CMD_READ_MEM;
					pDbgRsp->cmdId = CMDID_READ_MEM_16BITS;
					pDbgRsp->param1 = pDbgCmd->param1;
					pDbgRsp->param2 = 2;
					//*pData = SYSCAP_RESET_DONE + SYSCAP_UCLOAD;
					*pData = SYSCAP_RESET_DONE + SYSCAP_UCLOAD + SYSCAP_MASKED_WRITE;
					BcmDiagWriteData((diagCoreIdx << DIAG_DRV_LINE_SHIFT)|(DIAG_SERDES_CLIENT << DIAG_DRV_TYPE_SHIFT)|LOG_CMD_DEBUG,
						testFrame, sizeof(DiagDebugData) + 2, NULL, 0);
				}
					break;
				case DIAG_DEBUG_CMD_SET_MEM:
					if (CMDID_WREAD_BCAST == (pDbgCmd->cmdId & CMDID_WREAD_BCAST_MASK)) { /* core broadcast */
						pDbgCmd->cmdId &= CMDID_WREAD_SIZE_MASK;
						for (diagCoreIdx = 0;
							diagCoreIdx < DIAG_SERDES_CORE_MAX;
							diagCoreIdx++) {
							if (!serdesDiagCtrl[diagCoreIdx].registered)
								continue;
							BcmDiagSerdesProcessCmd(
								&serdesDiagCtrl[diagCoreIdx],
								pPhyDiag);
						}
					}
					else
						BcmDiagSerdesProcessCmd(&serdesDiagCtrl[diagCoreIdx], pPhyDiag);
					break;
				default:
					BcmDiagSerdesProcessCmd(
						&serdesDiagCtrl[diagCoreIdx], pPhyDiag);
					break;
			}
		}
			break;
		default:
			BcmDiagSerdesProcessCmd(&serdesDiagCtrl[diagCoreIdx], pPhyDiag);
			break;
	}
}

void BcmDiagSerdesEthRegister(
		srds_access_t *sa__, int diagCoreIdx,
		srdsDiagApiDepFunctions *pSrdsDiagDepApiFuncs)
{
	printk("*** %s: sa__=%08x, diagCoreIdx=%d registered=%d gSrdsDiagDepApiFuncs=%08x***\n",
		__FUNCTION__, (uint32_t)(uint64)sa__, diagCoreIdx,
		serdesDiagCtrl[diagCoreIdx].registered, (uint32_t)(uint64)pSrdsDiagDepApiFuncs);
	if (BcmDiagIsSerdesEthCoreMapped(diagCoreIdx) &&
		(serdesDiagCtrl[diagCoreIdx].registered == 0)) {
		serdesDiagCtrl[diagCoreIdx].pDepApi = pSrdsDiagDepApiFuncs;
		serdesDiagCtrl[diagCoreIdx].sa = sa__;
		serdesDiagCtrl[diagCoreIdx].wrRegMask = 0;
		serdesDiagCtrl[diagCoreIdx].traceBuf = NULL;
		serdesDiagCtrl[diagCoreIdx].diagCoreIdx = diagCoreIdx;
		serdesDiagCtrl[diagCoreIdx].diagClientId = DIAG_SERDES_CLIENT;
		serdesDiagCtrl[diagCoreIdx].diagSrdsTargetId = SRDS_TARGET_ID;
		BcmDiagRegisterClient(DIAG_SERDES_CLIENT, BcmSerdesDiagCmdCB, DIAG_SERDES_ETH_TIMER);
		serdesDiagCtrl[diagCoreIdx].registered = 1;
	}
}
