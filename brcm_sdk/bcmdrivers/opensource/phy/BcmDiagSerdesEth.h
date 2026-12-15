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

#ifndef _BCM_DIAG_SERDES_ETH_H
#define _BCM_DIAG_SERDES_ETH_H

#if defined(PHY_146CLASS_SERDES)

#include "phy_drv_dsl_serdes.h"
#include "Serdes146Class/phy_drv_merlin16.h"
#include "merlin16_shortfin_diag.h"

#elif defined(PHY_MERLIN8_PHY1)

#include "phy_drv.h"
#include "serdes_access.h"
#include "merlin8_phy1_interface.h"

#endif

#include "BcmDiagSerdes.h"

#define DIAG_SERDES_CLIENT  DIAG_SRDS_ETH_CLIENT

uint8 *merlin_get_ucode_image (unsigned char diagCoreIdx);
uint16 merlin_get_ucode_image_size (unsigned char diagCoreIdx);
uint16 merlin_get_ucode_image_crc (unsigned char diagCoreIdx);

#if defined(PHY_146CLASS_SERDES)

#define SRDS_TARGET_ID      SRDS_MERLIN16_SHORTFIN_ID

#define _merlin16_shortfin_ucode_image(x)       merlin_get_ucode_image(x)
#define _MERLIN16_SHORTFIN_UCODE_IMAGE_SIZE(x)  merlin_get_ucode_image_size(x)
#define _MERLIN16_SHORTFIN_UCODE_IMAGE_CRC(x)   merlin_get_ucode_image_crc(x)

#elif defined(PHY_MERLIN8_PHY1)

#define SRDS_TARGET_ID      SRDS_MERLIN8_PHY1_ID

#define _merlin8_phy1_ucode_image(x)       merlin_get_ucode_image(x)
#define _MERLIN8_PHY1_UCODE_IMAGE_SIZE(x)  merlin_get_ucode_image_size(x)
#define _MERLIN8_PHY1_UCODE_IMAGE_CRC(x)   merlin_get_ucode_image_crc(x)

#endif

void BcmDiagSerdesEthRegister(srds_access_t *phy_dev,  int diagCoreIdx,
                                      srdsDiagApiDepFunctions *pSrdsDiagDepApiFuncs);
int BcmSerdesDiagIsDnloadImageAvailable(unsigned char diagCoreIdx);
uint8 *BcmSerdesDiagGetDnloadImage(unsigned char diagCoreIdx);
uint16 BcmSerdesDiagGetDnloadImageSize(unsigned char diagCoreIdx);
uint16 BcmSerdesDiagGetDnloadImageCrc(unsigned char diagCoreIdx);
uint32 BcmSerdesDiagGetDnloadImageVersion(unsigned char diagCoreIdx);
uint8 BcmSerdesDiagPrintToDiag(unsigned char diagCoreIdx);
uint8 BcmSerdesGdbAttached(unsigned char diagCoreIdx);

uint8 BcmDiagSerdesEvalRunning(unsigned char diagCoreIdx);
uint8 BcmDiagSerdesRegAcessAllowed(unsigned char diagCoreIdx);
void BcmDiagSerdesEthDumpUcodeMem(int serdesCoreId);

void BcmDiagSerdesMutexLock(srds_access_t *sa__);
void BcmDiagSerdesMutexUnlock(srds_access_t *sa__);
bool BcmDiagSerdesMutexTrylock(srds_access_t *sa__);

#endif

