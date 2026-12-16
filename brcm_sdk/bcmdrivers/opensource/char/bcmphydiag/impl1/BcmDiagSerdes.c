
/*
   Copyright (c) 2025 Broadcom Corporation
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

#include <linux/string.h>

typedef unsigned short  err_code_t;
typedef void *          srds_access_t;
#include "BcmDiagSerdes.h"

#include "linux/mutex.h"

typedef unsigned short crc_size;
#define POLY_BITREV  0x8408              // CRC-16-CCITT
#define POLY         0x1021              // CRC-16-CCITT
#define WIDTH (8*sizeof(crc_size))
#define MSB   (1 << (WIDTH-1))
#define INITIAL_REMAINDER 0xFFFF
#define SIZE_36KB  36864

static uint16 BcmSerdesDiagCalcCrc16(uint8 *pMem, uint32 memSize)
{
    crc_size crc = INITIAL_REMAINDER;
    unsigned int mem_loc = 0;
    unsigned char  bit_loc = 0;

    /* Calculate CRC for each byte in code memory */
    /* Maybe need to determine BIT_REVERSE from uCode image */
    if (1) { /* BIT_REVERSE */
      for (mem_loc=0; mem_loc<memSize; mem_loc++) {
       crc ^= pMem[mem_loc] & 0xFF;
       for(bit_loc=8; bit_loc>0; --bit_loc)
           crc = (crc >> 1) ^ ((crc & 1) ? POLY_BITREV : 0);
      }
    }
    else {
      for (mem_loc=0; mem_loc<memSize; mem_loc++) {
       crc ^= (((pMem[mem_loc] << (WIDTH - 8)) & 0xFF00));
       for(bit_loc=8; bit_loc>0; --bit_loc) {
           if (crc & MSB) {
               crc = ((crc << 1) ^ POLY);
           } else {
               crc = (crc << 1);
           }
       }
      }
    }

    return crc;
}

static void BcmSerdesDiagUpdateTraceBuffer(bcmSerdesDiagCtrlType *pDiagCtrl)
{
    diag_srds_info_t    srdsInfo;
    srdsDiagApiDepFunctions *pDepApi = pDiagCtrl->pDepApi;
    char         *pTmp;
    char         tmpStr[128];

    if(0 != pDepApi->diagSrdsGetInfoWithCheck(pDiagCtrl->sa, &srdsInfo)) {
      sprintf(tmpStr, "%s: diagSrdsGetInfoWithCheck() failed!\n", __FUNCTION__);
      printk("%s", tmpStr);
      BcmDiagWriteString(pDiagCtrl->diagCoreIdx, pDiagCtrl->diagClientId, tmpStr);
      return;
    }

    pTmp = pDiagCtrl->traceBuf;
    if ((pTmp != NULL) && (pDiagCtrl->traceBufSize < srdsInfo.trace_mem_ram_size)) {
      kfree(pTmp);
      pTmp = NULL;
    }
    if (NULL == pTmp) {
      pDiagCtrl->traceBufSize = srdsInfo.trace_mem_ram_size;
      pTmp = kmalloc(pDiagCtrl->traceBufSize, GFP_KERNEL);
    }
    pDiagCtrl->traceBuf = pTmp;
}

static void BcmSerdesDiagImageTestMsg(bcmSerdesDiagCtrlType *pDiagCtrl, void *pMsg)
{
    srdsDiagApiDepFunctions *pDepApi = pDiagCtrl->pDepApi;
    diagCommandStruct   *pCmd = (void *) (((char *) pMsg) - sizeof(pCmd->command));
    char                *pSdram;
    diagImageTestData   *pImageData;
    char                tmpStr[128];
    uint32_t            frNum = 0, dataLen = 0, n;

    if ( ((uint32_t) -1 == pCmd->param.diagImageTestSpec.imagePtr0) &&
         ((uint32_t) -1 == pCmd->param.diagImageTestSpec.imagePtr) ) {

        switch (pCmd->param.diagImageTestSpec.type) {
            case kDiagImageTestLoadImage:
            case kDiagImageTestLoadImageOnly:
                if((pCmd->param.diagImageTestSpec.imageSize0) &&
                   (pCmd->param.diagImageTestSpec.imageSize0 < SIZE_36KB)){
                    if(NULL != pDiagCtrl->diagImageParam.pSdram)
                        kfree(pDiagCtrl->diagImageParam.pSdram);
                    pDiagCtrl->diagImageParam.pSdram = kmalloc(pCmd->param.diagImageTestSpec.imageSize0, GFP_KERNEL);
                    if(NULL != pDiagCtrl->diagImageParam.pSdram) {
                        pDiagCtrl->diagImageParam.size = pCmd->param.diagImageTestSpec.imageSize0;
                        pDiagCtrl->diagImageParam.cnt = pDiagCtrl->diagImageParam.frameCnt = 0;
                    }
                    sprintf(tmpStr, "%s: Download ucode starting, pSdram =%p, imageSize0=%d\n", __FUNCTION__, pDiagCtrl->diagImageParam.pSdram, pDiagCtrl->diagImageParam.size);
                    printk("%s", tmpStr);
                    BcmDiagWriteString(pDiagCtrl->diagCoreIdx, pDiagCtrl->diagClientId, tmpStr);
                }
                else {
                    sprintf(tmpStr, "%s: Download ucode size exceeds the limit(%d > %d)\n",
                        __FUNCTION__, pCmd->param.diagImageTestSpec.imageSize0, SIZE_36KB);
                    printk("%s", tmpStr);
                    BcmDiagWriteString(pDiagCtrl->diagCoreIdx, pDiagCtrl->diagClientId, tmpStr);
                }
                break;
            default:
                break;
        }
        return;
    }

    if (0 == pDiagCtrl->diagImageParam.size)
        return;

    if (pCmd->param.diagImageTestSpec.imageSize0 != 0) {
        pImageData = &pDiagCtrl->diagImageParam;
        frNum = (uint)(uintptr_t) (pCmd->param.diagImageTestSpec.imagePtr0) & 0xFF;
        dataLen = pCmd->param.diagImageTestSpec.imageSize0;
    }
    else
        pImageData = NULL;

    if (NULL != pImageData) {
        if (frNum != pImageData->frameCnt) {
            BcmDiagImageTestAck (pDiagCtrl->diagClientId, pImageData, (pImageData->frameCnt - 1) & 0xFF, frNum);
            return;
        }
        n = pImageData->size - pImageData->cnt;
        if (dataLen > n)
            dataLen = n;
        pSdram = pImageData->pSdram + pImageData->cnt;
        memcpy (
            pSdram,
            ((char *) pCmd) + sizeof(pCmd->command) + sizeof(pCmd->param.diagImageTestSpec),
            dataLen);
        pImageData->cnt += dataLen;
        pImageData->frameCnt = (pImageData->frameCnt + 1) & 0xFF;
        BcmDiagImageTestAck (pDiagCtrl->diagClientId, pImageData, frNum, frNum);
    }

    if (pDiagCtrl->diagImageParam.cnt == pDiagCtrl->diagImageParam.size) {
        switch (pCmd->param.diagImageTestSpec.type) {
            case kDiagImageTestLoadImageOnly:
                BcmDiagWriteString(pDiagCtrl->diagCoreIdx, pDiagCtrl->diagClientId, "LoadImageOnly Done");
                break;
            case kDiagImageTestLoadImage:
                {
                char   *pTmp;
                int    ret;
                pDiagCtrl->imageCrc = BcmSerdesDiagCalcCrc16(pDiagCtrl->diagImageParam.pSdram, pDiagCtrl->diagImageParam.size);
                BcmDiagWriteString(pDiagCtrl->diagCoreIdx, pDiagCtrl->diagClientId, "LoadImage Done");
                pTmp = (char *) pDiagCtrl->diagImageParam.pSdram + 20;
                if ((pDiagCtrl->diagSrdsTargetId != *pTmp) && (0 != *pTmp)) {
                  sprintf(tmpStr, "%s: wrong ucode IP(0x%X)\n", __FUNCTION__, *pTmp);
                  printk("%s", tmpStr);
                  BcmDiagWriteString(pDiagCtrl->diagCoreIdx, pDiagCtrl->diagClientId, tmpStr);
                  break;
                }

                sprintf(tmpStr, "%s: Download ucode done. Start loading ucode, size=%d, imageCrc=0x%02x\n",
                    __FUNCTION__, pDiagCtrl->diagImageParam.size, pDiagCtrl->imageCrc);
                printk("%s", tmpStr);
                BcmDiagWriteString(pDiagCtrl->diagCoreIdx, pDiagCtrl->diagClientId, tmpStr);
#ifdef SUPPORT_SERDESDRV_GDB
                if((pDiagCtrl->diagClientId == DIAG_SRDS_ETH_CLIENT) && pDiagCtrl->gdb_attached)
                    pDiagCtrl->evalRunning = 1;
#endif
                ret = pDepApi->srdsInit(pDiagCtrl->sa);
                ret |= pDepApi->srdsPostInit(pDiagCtrl->sa);
                if(0 == ret)
                    BcmSerdesDiagUpdateTraceBuffer(pDiagCtrl);
                }
                break;
        }
        pDiagCtrl->diagImageParam.cnt = 0;
        pDiagCtrl->diagImageParam.frameCnt = 0;
    }
}


#ifdef SUPPORT_SERDESDRV_GDB
void BcmDiagSerdesGdbWriteDebugFlowCtrl(bcmSerdesDiagCtrlType *pDiagCtrl, int flowCtrl)
{
    DiagDebugData  debugData;
    if(pDiagCtrl->evalFlowCtrl != flowCtrl) {
        pDiagCtrl->evalFlowCtrl     = flowCtrl;
        debugData.cmd    = DIAG_DEBUG_CMD_FLOW_CONTROL;
        debugData.cmdId  = 0;
        debugData.param1 = flowCtrl;
        debugData.param2 = 0;
        debugData.diagData[0] = 0;
        BcmDiagWriteData((pDiagCtrl->diagCoreIdx << DIAG_DRV_LINE_SHIFT)|(pDiagCtrl->diagClientId << DIAG_DRV_TYPE_SHIFT)|LOG_CMD_DEBUG,
            (char *)&debugData, sizeof(debugData), NULL, 0);
    }
}
#endif

static void BcmSerdesDiagDebugReadMem(bcmSerdesDiagCtrlType *pDiagCtrl, DiagDebugData *pDbgCmd)
{
    DiagDebugData   *pDbgRsp;
    uint16_t        n, dataSize, adScale;
    uint8_t         testFrame[508], *pData;
    uint32_t        startAddr, endAddr;
    mem_read_t      fMemRead;
    err_code_t      res;
    void            *sa = pDiagCtrl->sa;
    srdsDiagApiDepFunctions *pDepApi = pDiagCtrl->pDepApi;

    pDbgRsp = (DiagDebugData *) testFrame;
    pData   = pDbgRsp->diagData;

    pDbgRsp->cmd   = pDbgCmd->cmd;
    n              = pDbgCmd->cmdId & CMDID_WREAD_SIZE_MASK;
    pDbgRsp->cmdId = n;
    dataSize       = sizeof(testFrame) - (pData - testFrame);

    startAddr = pDbgCmd->param1;
    if (CMDADDR_REG == (pDbgCmd->param1 & CMDADDR_REG_MASK)) {
      // PMD register read
      adScale  = 1;
      endAddr  = startAddr + pDbgCmd->param2;  /* each address for 2 byte register */
      fMemRead = pDepApi->srdsPmdRdReg;
    }
    else {
      adScale = 0;
      if(CMDID_READ_MEM_16BITS == n)
        endAddr  = startAddr + (pDbgCmd->param2 << 1);
      else if(CMDID_READ_MEM_32BITS == n)
        endAddr  = startAddr + (pDbgCmd->param2 << 2);
      else // default to CMDID_READ_MEM_8BITS
        endAddr  = startAddr + pDbgCmd->param2;

      if (CMDID_WREAD_REGION_MAC == (pDbgCmd->cmdId & CMDID_WREAD_REGION_MASK))
        fMemRead = pDepApi->srdsMacRdReg;
      else if (CMDID_WREAD_REGION_LP_MAC == (pDbgCmd->cmdId & CMDID_WREAD_REGION_MASK)) {
        fMemRead = pDepApi->srdsLpMacRdReg;
      }
      else  // Memory read
        fMemRead = pDepApi->srdsRdBlkRam;
    }

    while (startAddr < endAddr) {
        n = (endAddr - startAddr) << adScale;
        if (n > dataSize)
          n = dataSize;
        pDbgRsp->param1 = startAddr;
        pDbgRsp->param2 = n;
        res = fMemRead(sa, pData, startAddr, n);
        if(res != DIAG_ERR_CODE_NONE)
            break;
        startAddr += n;
        n += (pData - testFrame);
        BcmDiagWriteData((pDiagCtrl->diagCoreIdx << DIAG_DRV_LINE_SHIFT)|(pDiagCtrl->diagClientId << DIAG_DRV_TYPE_SHIFT)|LOG_CMD_DEBUG, testFrame, n, NULL, 0);
    }
}

static void BcmSerdesDiagDebugSetMem(bcmSerdesDiagCtrlType *pDiagCtrl, DiagDebugData *pDbgCmd)
{
    void *sa = pDiagCtrl->sa;
    srdsDiagApiDepFunctions *pDepApi = pDiagCtrl->pDepApi;

    if (CMDID_WREAD_REGION_PRAM == (pDbgCmd->cmdId & CMDID_WREAD_REGION_MASK)) {
        // pDbgCmd->param1 : 1 - PRAM start, 2 - finish
        pDepApi->srdsPmdWrPram(sa, pDbgCmd->param1, pDbgCmd->param2);
#ifdef SUPPORT_SERDESDRV_GDB
        if (UC_LOAD_NOT_STARTED == pDiagCtrl->evalUcLoad) {
          if (0 == pDbgCmd->param1) {
            pDiagCtrl->evalUcLoadCnt++;
            if (200 == pDiagCtrl->evalUcLoadCnt)
              pDiagCtrl->evalUcLoad = UC_LOAD_STARTED;
          }
          else if (pDiagCtrl->evalUcLoadCnt > 200)
            pDiagCtrl->evalUcLoadCnt = 0;
        }
#endif
    }
    else if (CMDADDR_REG == (pDbgCmd->param1 & CMDADDR_REG_MASK)) {
        // Register write.
        uint16_t mask = pDbgCmd->param2 >> 16;
        uint16_t regAddr  = pDbgCmd->param1 & 0xFFFF;
        uint8_t  laneAddr = (uint8_t)((pDbgCmd->param1 & CMDADDR_LANE_MASK) >> CMDADDR_LANE_LSB);
        int      devId    = (pDbgCmd->param1 & CMDADDR_DEVID_MASK) >> CMDADDR_DEVID_LSB;

        if (0 == devId) /* default to PMD */
            devId = 1;
        pDepApi->srdsSetLane(sa, laneAddr);

        if (0xd0f3 == regAddr)
            pDiagCtrl->wrRegMask = pDbgCmd->param2;
        else {
#ifdef SUPPORT_SERDESDRV_GDB
            /*
            **  uCode loading detection
            */
            if (UC_LOAD_NOT_STARTED == pDiagCtrl->evalUcLoad) {
              if (0xD206 == regAddr) {
                pDiagCtrl->evalUcLoadCnt++;
                if (200 == pDiagCtrl->evalUcLoadCnt) {
                  pDiagCtrl->evalUcLoad = UC_LOAD_STARTED;
                  printk("Core%d: Eval start Loading code\n", pDiagCtrl->diagCoreIdx);
                }
              }
              else
                pDiagCtrl->evalUcLoadCnt = 0;
            }
            else if (UC_LOAD_STARTED == pDiagCtrl->evalUcLoad) {
              if (0xD206 != regAddr)
                pDiagCtrl->evalUcLoad = UC_LOAD_FINISHED;
              else
                pDiagCtrl->evalUcLoadCnt++;
              if (UC_LOAD_FINISHED == pDiagCtrl->evalUcLoad)
                printk("Core%d: Eval uCode loading finished cnt = %d reg=0x%X\n",
                  pDiagCtrl->diagCoreIdx, pDiagCtrl->evalUcLoadCnt*2, regAddr);
            }
            /*
            **  uController power up detection for GDB
            */
            if ( (UC_LOAD_FINISHED == pDiagCtrl->evalUcLoad) && (0xD201 == regAddr) &&
                 ((pDbgCmd->param2 & 0xFFFF) != 0) ) {
              if (pDiagCtrl->gdb_attached) {
                uint16_t  reg;
                pDepApi->srdsPmdRdReg(sa, &reg, 0xD201, 2);
                
                printk("Core%d: Eval reg[0xd201]=0x%X p2=0x%X mask=0x%X evalUcMask=0x%X\n",
                    pDiagCtrl->diagCoreIdx, reg, pDbgCmd->param2, mask, pDiagCtrl->evalUcMask);
                if (0 == mask)
                  reg = (reg & pDiagCtrl->evalUcMask) | (pDbgCmd->param2 & ~pDiagCtrl->evalUcMask);
                else
                  reg = (reg & ~mask) | (pDbgCmd->param2 & 0xFFFF & mask);

                if (3 == (reg & 3)) {
                  pDepApi->srdsClrInfoSig(sa);
                  printk("Core%d: uController power up. Pausing remote eval reg[0xd201]=0x%X p2=0x%X\n",
                      pDiagCtrl->diagCoreIdx, reg, pDbgCmd->param2);
                  BcmDiagSerdesGdbWriteDebugFlowCtrl(pDiagCtrl, 0);
                  if (0 == mask)
                      pDepApi->srdsPmdWrReg(sa, 0xD0F3, 0);     /* clear mask */
                  BcmDiagSerdesGdbTrapOnBoot(pDiagCtrl);
                  if (0 == mask)
                      pDepApi->srdsPmdWrReg(sa, 0xD0F3, pDiagCtrl->evalUcMask);    /* restore mask */
                }
              }
              else {
                if (0 == mask)
                  pDepApi->srdsPmdWrReg(sa, 0xd0f3, 0); /* clear mask */
                //wrc_micro_rmi_to_micro_mbox0(0);
                pDepApi->srdsPmdWrReg(sa, 0xd211, 0);
                if (0 == mask) 
                  pDepApi->srdsPmdWrReg(sa, 0xd0f3, pDiagCtrl->wrRegMask); /* restore mask */
              }
            }
#endif /* SUPPORT_SERDESDRV_GDB */
            if (1 == devId) {
              if (0 != mask)
                pDepApi->srdsPmdMskWrReg(sa, regAddr, mask, 0, (uint16_t)pDbgCmd->param2);
              else {
                if (0 == pDiagCtrl->wrRegMask)
                  pDepApi->srdsPmdWrReg(sa, regAddr, (uint16_t)pDbgCmd->param2);
                else {
                  pDepApi->srdsPmdMskWrReg(sa, regAddr, ~pDiagCtrl->wrRegMask, 0, (uint16_t)pDbgCmd->param2);
                  pDiagCtrl->wrRegMask = 0;
                }
              }
            }
            else {
              if (0 != mask)
                pDepApi->srdsMacMskWrReg(sa, devId, regAddr, mask, 0, (uint16_t)pDbgCmd->param2);
              else {
                if (0 == pDiagCtrl->wrRegMask)
                  pDepApi->srdsMacWrReg(sa, pDbgCmd->param1, pDbgCmd->param2);
                else {
                  pDepApi->srdsMacMskWrReg(sa, devId, regAddr, ~pDiagCtrl->wrRegMask, 0, (uint16_t)pDbgCmd->param2);
                  pDiagCtrl->wrRegMask = 0;
                }
              }
            }
        }// Not mask register
    }
    else if (CMDID_WREAD_REGION_MAC == (pDbgCmd->cmdId & CMDID_WREAD_REGION_MASK))
        pDepApi->srdsMacWrReg(sa, pDbgCmd->param1, pDbgCmd->param2);
    else if (CMDID_WREAD_REGION_LP_MAC == (pDbgCmd->cmdId & CMDID_WREAD_REGION_MASK))
        pDepApi->srdsLpMacWrReg(sa, pDbgCmd->param1, pDbgCmd->param2);
    else {
        // Memory write
        if ((CMDID_SET_MEM_32BITS == pDbgCmd->cmdId) || (CMDID_SET_MEM_32BITS_1 == pDbgCmd->cmdId))
            pDepApi->srdsWrLMem(sa, pDbgCmd->param1, pDbgCmd->param2);
        else if(CMDID_SET_MEM_16BITS == pDbgCmd->cmdId)
            pDepApi->srdsWrWMem(sa, pDbgCmd->param1, (uint16_t)pDbgCmd->param2);
        else    // default to CMDID_SET_MEM_8BITS
            pDepApi->srdsWrBMem(sa, pDbgCmd->param1, (uint8_t)pDbgCmd->param2);
    }
}

static void BcmSerdesDiagDebugFileWriteMem(bcmSerdesDiagCtrlType *pDiagCtrl, int dumpId)
{
    uint8_t  ucData[1024];
    char     fname[32];
    uint32_t ucStack, size, ucMemPtr;
    srdsDiagApiDepFunctions *pDepApi = pDiagCtrl->pDepApi;

    pDepApi->srdsRdBlkRam(pDiagCtrl->sa, (void *) &ucStack, 0, 4);
    BcmDiagWriteString(pDiagCtrl->diagCoreIdx, pDiagCtrl->diagClientId, "ucode mem_dump: ucStack=0x%X", ucStack);

    if (0 == dumpId)
      dumpId = ucStack;
    snprintf(fname, sizeof(fname), "uc_data_%X", dumpId);
    BcmDiagOpenFile(pDiagCtrl->diagCoreIdx, pDiagCtrl->diagClientId, fname);

    ucMemPtr = ((ucStack & 0x20000000) != 0) ? 0x20000000 : 0;
    size = ucStack - ucMemPtr;
    while (size > 0) {
      if (size > sizeof(ucData))
        size = sizeof(ucData);
      pDepApi->srdsRdBlkRam(pDiagCtrl->sa, (void *) ucData, ucMemPtr, size);
      BcmDiagWriteFile(pDiagCtrl->diagCoreIdx, pDiagCtrl->diagClientId, fname, ucData, size);
      ucMemPtr += size;
      size = ucStack - ucMemPtr;
    }
}

static int BcmSerdesDiagGetEvents(bcmSerdesDiagCtrlType *pDiagCtrl)
{
    diag_srds_info_t    srdsInfo;
    srdsDiagApiDepFunctions *pDepApi = pDiagCtrl->pDepApi;
    int     nTotal = 0, nRead, flags, evRdFlag;
    char         tmpStr[128];

    if(0 != pDepApi->diagSrdsGetInfoWithCheck(pDiagCtrl->sa, &srdsInfo)) {
      sprintf(tmpStr, "%s: diagSrdsGetInfoWithCheck() failed!\n", __FUNCTION__);
      printk("%s", tmpStr);
      BcmDiagWriteString(pDiagCtrl->diagCoreIdx, pDiagCtrl->diagClientId, tmpStr);
      return 0;
    }

    if (NULL == pDiagCtrl->traceBuf)
      BcmSerdesDiagUpdateTraceBuffer(pDiagCtrl);
    evRdFlag = 2 | (srdsInfo.trace_memory_concurrent_read ? 1 : 0);
    do {
      nRead = pDepApi->srdsRdEventLog(pDiagCtrl->sa, 0, evRdFlag, pDiagCtrl->traceBuf);
      if (nRead) {
        flags = (nRead == srdsInfo.trace_mem_ram_size) ? kDiagDbgSerdesEventBufOverflow : 0;
        BcmDiagEventData(pDiagCtrl->diagCoreIdx, pDiagCtrl->diagClientId, pDiagCtrl->traceBuf, nRead, flags | kDiagDbgDataFormatHex);
      }
      nTotal += nRead;
      if (!srdsInfo.trace_memory_concurrent_read)
        break;
    } while (nRead != 0);
    return nTotal;
}

#ifdef SUPPORT_SERDESDRV_GDB

void BcmDiagSerdesGdbGenInterrupt(bcmSerdesDiagCtrlType *pDiagCtrl)
{
    //wrc_micro_gen_intr_rmi_mbox0wr(1);
    pDiagCtrl->pDepApi->srdsPmdMskWrReg(pDiagCtrl->sa, 0xd215, 0x0002, 1, 1);   // merlin7_pcieg3_acc_mwr_reg_u8(sa__, 0xd215,0x0002,1,wr_val)
    //wrc_micro_rmi_to_micro_mbox0(0x0109);
    pDiagCtrl->pDepApi->srdsPmdWrReg(pDiagCtrl->sa, 0xd211, 0x0109);    // merlin7_pcieg3_acc_wr_reg(sa__, 0xd211,wr_val)
}

void BcmDiagSerdesGdbClearInterrupt(bcmSerdesDiagCtrlType *pDiagCtrl)
{
    //wrc_micro_gen_intr_rmi_mbox0wr(0);
    pDiagCtrl->pDepApi->srdsPmdMskWrReg(pDiagCtrl->sa, 0xd215, 0x0002, 1, 0);   // merlin7_pcieg3_acc_mwr_reg_u8(sa__, 0xd215,0x0002,1,wr_val)
}

void BcmDiagSerdesGdbWriteMbox(bcmSerdesDiagCtrlType *pDiagCtrl, uint16_t val)
{
    //wrc_micro_rmi_to_micro_mbox0(val);
    pDiagCtrl->pDepApi->srdsPmdWrReg(pDiagCtrl->sa, 0xd211, val);    // merlin7_pcieg3_acc_wr_reg(sa__, 0xd211, wr_val)
}

uint16_t BcmDiagSerdesGdbReadMbox(bcmSerdesDiagCtrlType *pDiagCtrl)
{
    uint16_t    buf;
    //rdc_micro_to_rmi_mbox0();
    pDiagCtrl->pDepApi->srdsPmdRdReg(pDiagCtrl->sa, &buf, 0xd213, 2);  // merlin7_pcieg3_acc_rde_reg(sa__, 0xd213,__ERR)
    return buf;
}

void BcmDiagSerdesGdbReadRegs(bcmSerdesDiagCtrlType *pDiagCtrl, int32_t *regs)
{
    uint32_t            sp, sp_addr, reg_addr;
    diag_srds_info_t    srdsInfo;
    srdsDiagApiDepFunctions *pDepApi = pDiagCtrl->pDepApi;
    char         tmpStr[128];

    if(0 != pDepApi->diagSrdsGetInfoWithCheck(pDiagCtrl->sa, &srdsInfo)) {
      sprintf(tmpStr, "%s: diagSrdsGetInfoWithCheck() failed!\n", __FUNCTION__);
      printk("%s", tmpStr);
      BcmDiagWriteString(pDiagCtrl->diagCoreIdx, pDiagCtrl->diagClientId, tmpStr);
      return;
    }

    sp_addr = srdsInfo.hw_exception_mem_ram_base + MERLIN_SP_OFFSET;

    //mutex_lock(&serdes_mutex);
    pDepApi->srdsRdBlkRam(pDiagCtrl->sa, (char *)&sp, sp_addr, 4);
    //printk("***%s sp_addr=0x%X sp=%x\n", __FUNCTION__, sp_addr, sp);
    reg_addr = sp;
    /* read registers r0-r3 */
    pDepApi->srdsRdBlkRam(pDiagCtrl->sa, (char *)regs, reg_addr, 4*4);
    /* read registers r4-r7 */
    reg_addr = srdsInfo.hw_exception_mem_ram_base + MERLIN_R4_OFFSET;
    pDepApi->srdsRdBlkRam(pDiagCtrl->sa, (char *)(regs + 4), reg_addr, 4*4);
    /* read register r12 */
    reg_addr = sp + 16;
    pDepApi->srdsRdBlkRam(pDiagCtrl->sa, (char *)(regs+12), reg_addr, 4);
    /* read register r14, r15(pc) */
    reg_addr = sp + 20;
    pDepApi->srdsRdBlkRam(pDiagCtrl->sa, (char *)(regs+14), reg_addr, 4*2);
    /* read register cpsr */
    reg_addr = sp + 28;
    pDepApi->srdsRdBlkRam(pDiagCtrl->sa, (char *)(regs+41), reg_addr, 4);
    regs[41] |= 0x00000020;
    /* save sp (r13) */
    sp += 0x20;
    regs[13] = sp;
    //mutex_unlock(&serdes_mutex);

}

int BcmDiagSerdesGdbReadMem(bcmSerdesDiagCtrlType *pDiagCtrl, char *buf, int len, uint32_t addr)
{
    srdsDiagApiDepFunctions *pDepApi = pDiagCtrl->pDepApi;

    if ((addr >> 28) == 0x5) {
        uint32_t devId = (addr & CMDADDR_DEVID_MASK) >> CMDADDR_DEVID_LSB;
        if (0 == devId) /* default to PMD */
            devId = 1;
        if (devId == 1) {
            pDepApi->srdsPmdRdReg(pDiagCtrl->sa, buf, addr, len);
            //printk("***%s: %x:%x\n", __FUNCTION__, addr, *(uint16_t *)buf);
        }
        else {
            pDepApi->srdsMacRdReg(pDiagCtrl->sa, buf, addr, len);
        }
    }
    else
    //mutex_lock(&serdes_mutex);
        pDepApi->srdsRdBlkRam(pDiagCtrl->sa, buf, addr, len);
    //mutex_unlock(&serdes_mutex);
    return 1;
}

int BcmDiagSerdesGdbWriteMem(bcmSerdesDiagCtrlType *pDiagCtrl, char *buf, int len, uint32_t addr)
{
    srdsDiagApiDepFunctions *pDepApi = pDiagCtrl->pDepApi;
    //int i;
    //printk("***%s: addr=%x len=%d\n", __FUNCTION__, addr, len);
    //for (i=0; i < len; i++)
    //printk("buf[%d]=%x\n", i, buf[i]);
    //mutex_lock(&serdes_mutex);
    if ((addr >> 28) == 0x5) {
        //printk("***%s: %x: %x\n", __FUNCTION__, (uint16_t)(addr & 0xffff), *(uint16_t *)buf);
        uint32_t devId = (addr & CMDADDR_DEVID_MASK) >> CMDADDR_DEVID_LSB;
        if (0 == devId) /* default to PMD */
            devId = 1;
        if (devId == 1)
            pDepApi->srdsPmdWrReg(pDiagCtrl->sa, (uint16_t)(addr & 0xffff), *(uint16_t *)buf);
        else
            pDepApi->srdsMacWrReg(pDiagCtrl->sa, addr, *(uint32_t *)buf);
    }
    else {
        while (len > 0) {
            pDepApi->srdsWrBMem(pDiagCtrl->sa, addr, *buf);
            len--;
            buf++;
            addr++;
        }
    }
    //mutex_unlock(&serdes_mutex);
    return 1;
}
#endif

void BcmDiagSerdesProcessCmd(bcmSerdesDiagCtrlType *pDiagCtrl, PDIAGDRV_DIAG pPhyDiag)
{
    int     res;
    char    tmpStr[128];
    srdsDiagApiDepFunctions *pDepApi = pDiagCtrl->pDepApi;

    switch (pPhyDiag->diagCmd) {
        case LOG_CMD_CONNECT:
        {
            if(pPhyDiag->diagMap & DIAG_DATA_GDB_ID) {
#ifdef SUPPORT_SERDESDRV_GDB
                pDepApi->diagSrdsMutexLock(pDiagCtrl->sa);
                BcmDiagSerdesGdbStubInit(pDiagCtrl);
                pDepApi->diagSrdsMutexUnlock(pDiagCtrl->sa);
#endif
                sprintf(tmpStr, "%s: GDB Connecting to client(%d) core%d\n", __FUNCTION__, pDiagCtrl->diagClientId, pDiagCtrl->diagCoreIdx);
            }
            else {
                BcmSerdesDiagUpdateTraceBuffer(pDiagCtrl);
                sprintf(tmpStr, "%s: Diag Connecting to client(%d) core%d\n", __FUNCTION__, pDiagCtrl->diagClientId, pDiagCtrl->diagCoreIdx);
            }
            printk("%s", tmpStr);
            BcmDiagWriteString(pDiagCtrl->diagCoreIdx, pDiagCtrl->diagClientId, tmpStr);
#ifdef SUPPORT_SERDESDRV_GDB
            pDiagCtrl->evalFlowCtrl     = 1;  /* 0 - Xoff, 1 - Xon */
            pDiagCtrl->evalUcLoad       = 0;  /* UC_LOAD_xxx states */
            pDiagCtrl->evalUcLoadCnt    = 0;  /* uCode mem writes count */
            pDiagCtrl->evalUcMask       = 0;  /* last written mask */
#endif
        }
            break;
        case LOG_CMD_ENABLE_CLIENT: /* sent after connect command */
        {
            printk("*** %s: Diag enable SERDES client(%d) request received ***\n", __FUNCTION__, pDiagCtrl->diagClientId);
        }
            break;
        case LOG_CMD_DISABLE_CLIENT:
        {
            printk("*** %s: Diag disable SERDES client(%d) request received ***\n", __FUNCTION__, pDiagCtrl->diagClientId);
        }
            break;

        case LOG_CMD_DISCONNECT:
            break;

        case LOG_CMD_DEBUG:
        {
            DiagDebugData *pDbgCmd = (void *)pPhyDiag->diagMap;

            switch (pDbgCmd->cmd) {
                case DIAG_DEBUG_CMD_RESET_PHY:
                {
                    sprintf(tmpStr, "%s: Resetting PHY, sa=%08x coreid=%d\n", __FUNCTION__, (uint32_t)(uint64)pDiagCtrl->sa, pDiagCtrl->diagCoreIdx);
                    printk("%s", tmpStr);
                    BcmDiagWriteString(pDiagCtrl->diagCoreIdx, pDiagCtrl->diagClientId, tmpStr);
                    pDepApi->diagSrdsMutexLock(pDiagCtrl->sa);
                    if(NULL != pDiagCtrl->diagImageParam.pSdram) {
                        kfree(pDiagCtrl->diagImageParam.pSdram);
                        pDiagCtrl->diagImageParam.pSdram = NULL;
                    }
                    res = pDepApi->srdsInit(pDiagCtrl->sa);
                    res |= pDepApi->srdsPostInit(pDiagCtrl->sa);
                    if(0 == res)
                        BcmSerdesDiagUpdateTraceBuffer(pDiagCtrl);
                    pDepApi->diagSrdsMutexUnlock(pDiagCtrl->sa);
                }
                    break;
                case DIAG_DEBUG_CMD_LOG_DATA:
                    if(pDbgCmd->param1 & 1) {   // eyeData
                        pDepApi->diagSrdsMutexLock(pDiagCtrl->sa);
                        pDiagCtrl->printfToDiag = 1;
                        res = pDepApi->srdsDisplayDiagData(pDiagCtrl->sa, DIAG_SRDS_DIAG_EYE, 1 | (DIAG_EYE_FORMAT_RAW << 8));    // default to lane 0
                        pDiagCtrl->printfToDiag = 0;
                        pDepApi->diagSrdsMutexUnlock(pDiagCtrl->sa);
                        sprintf(tmpStr, "%s: merlin_display_diag_data_core( , SRDS_DIAG_EYE, 1), ret=%d\n", __FUNCTION__, res);
                        printk("%s", tmpStr);
                        BcmDiagWriteString(pDiagCtrl->diagCoreIdx, pDiagCtrl->diagClientId, tmpStr);
                    }
                    break;
                case DIAG_DEBUG_CMD_SERDES_DIAG:
                {
                    pDepApi->diagSrdsMutexLock(pDiagCtrl->sa);
                    pDiagCtrl->printfToDiag = (pDbgCmd->cmdId != 0);    // Print output to serial console(0)/Diag(1)/Diags in console format(2)
                    res = pDepApi->srdsDisplayDiagData(pDiagCtrl->sa, pDbgCmd->param1,
                        pDbgCmd->param2 | (((1 == pDbgCmd->cmdId) ? DIAG_EYE_FORMAT_RAW: DIAG_EYE_FORMAT_REG) << 8)); // pDbgCmd->param2 = lane_select
                    pDiagCtrl->printfToDiag = 0;
                    pDepApi->diagSrdsMutexUnlock(pDiagCtrl->sa);
                    sprintf(tmpStr, "%s: merlin_display_diag_data_core( , 0x%X, 0x%X), ret=%d\n", __FUNCTION__, pDbgCmd->param1, pDbgCmd->param2, res);
                    printk("%s", tmpStr);
                    BcmDiagWriteString(pDiagCtrl->diagCoreIdx, pDiagCtrl->diagClientId, tmpStr);
                }
                    break;
                case DIAG_DEBUG_CMD_READ_MEM:
                    pDepApi->diagSrdsMutexLock(pDiagCtrl->sa);
                    BcmSerdesDiagDebugReadMem(pDiagCtrl, pDbgCmd);
                    pDepApi->diagSrdsMutexUnlock(pDiagCtrl->sa);
                    break;
                case DIAG_DEBUG_CMD_SET_MEM:
                    pDepApi->diagSrdsMutexLock(pDiagCtrl->sa);
                    BcmSerdesDiagDebugSetMem(pDiagCtrl, pDbgCmd);
                    pDepApi->diagSrdsMutexUnlock(pDiagCtrl->sa);
                    break;
                case DIAG_DEBUG_CMD_SERDES_CMD:
                    {
                    pDepApi->diagSrdsMutexLock(pDiagCtrl->sa);
                    //reg_wr_DSC_A_DSC_SCRATCH(pDbgCmd->param2);
                    pDepApi->srdsPmdWrReg(pDiagCtrl->sa, 0xd00e, pDbgCmd->param2);   // merlin7_pcieg3_acc_wr_reg(sa__, 0xd00e,wr_val)
                    pDepApi->srdsUcCmd(pDiagCtrl->sa, pDbgCmd->cmdId, pDbgCmd->param1, 200);
                    pDepApi->diagSrdsMutexUnlock(pDiagCtrl->sa);
                    }
                    break;
                case DIAG_DEBUG_CMD_SERDES_CTRL:
                    pDiagCtrl->ctrl = pDbgCmd->param1;
                    break;

                case DIAG_DEBUG_CMD_WRITE_FILE:
                    if ((int) pDbgCmd->param1 < 0)
                      BcmDiagSerdesDiagDumpUcodeMem(pDiagCtrl, -pDbgCmd->param1);
                    else {
                      pDepApi->diagSrdsMutexLock(pDiagCtrl->sa);
                      BcmSerdesDiagDebugFileWriteMem(pDiagCtrl, pDbgCmd->param1);
                      pDepApi->diagSrdsMutexUnlock(pDiagCtrl->sa);
                    }
                    break;

                case DIAG_DEBUG_CMD_READ_EVENTS:
                    pDepApi->diagSrdsMutexLock(pDiagCtrl->sa);
                    BcmSerdesDiagGetEvents(pDiagCtrl);
                    pDepApi->diagSrdsMutexUnlock(pDiagCtrl->sa);
                    break;

                case DIAG_DEBUG_CMD_RESET_UCODE_INFO:
                    pDepApi->srdsForceInitInfo(pDiagCtrl->sa);
                    BcmSerdesDiagUpdateTraceBuffer(pDiagCtrl);
                    break;

                case DIAG_DEBUG_CMD_SET_TXEQ_PRESETS:
                    if (1 == pDbgCmd->cmdId)
                      pDepApi->srdsSetTxEqPreset(pDiagCtrl->sa, pDbgCmd->param1);
                    else
                      pDepApi->srdsMacTxEqPreset(pDiagCtrl->sa, pDbgCmd->param1);
                    break;

                case DIAG_DEBUG_CMD_TIMER_EXPIRE:
                    if (pDiagCtrl->ctrl & SRDS_CTRL_EVENT_MONITORING) {
                        if (0 == pDepApi->diagSrdsMutexTryLock(pDiagCtrl->sa))
                            break;
                        BcmSerdesDiagGetEvents(pDiagCtrl);
                        pDepApi->diagSrdsMutexUnlock(pDiagCtrl->sa);
                    }
#ifdef SUPPORT_SERDESDRV_GDB
                    if (0 == pDepApi->diagSrdsMutexTryLock(pDiagCtrl->sa))
                        break;
                    BcmDiagSerdesGdbTask(pDiagCtrl);
                    pDepApi->diagSrdsMutexUnlock(pDiagCtrl->sa);
#endif
                    break;
                case DIAG_DEBUG_CMD_EVAL_TEST:
                    if (-1 == pDbgCmd->param1) {
#ifdef SUPPORT_SERDESDRV_GDB
                        BcmDiagWriteString(pDiagCtrl->diagCoreIdx, pDiagCtrl->diagClientId, "eval=%d gdb=%d",
                          pDiagCtrl->evalRunning, pDiagCtrl->gdb_attached);
#else
                        BcmDiagWriteString(pDiagCtrl->diagCoreIdx, pDiagCtrl->diagClientId, "eval=%d",
                          pDiagCtrl->evalRunning);
#endif
                    }
                    else if (0 == pDbgCmd->param1) {
                        pDiagCtrl->evalRunning = 0;
                        pDepApi->srdsForceInitInfo(pDiagCtrl->sa);
                        BcmSerdesDiagUpdateTraceBuffer(pDiagCtrl);
                    }
                    else
                        pDiagCtrl->evalRunning = 1;
                    break;
                default:
                    break;
            }
        }
            break;
        case LOG_CMD_GDB:
#ifdef SUPPORT_SERDESDRV_GDB
            pDepApi->diagSrdsMutexLock(pDiagCtrl->sa);
            BcmDiagSerdesGdbCmd(pDiagCtrl, (void *)pPhyDiag->diagMap, pPhyDiag->logTime);
            pDepApi->diagSrdsMutexUnlock(pDiagCtrl->sa);
#endif
            break;
        case (kDiagLoadPhyTestCmd - kFirstDiagCommandCode):
            BcmSerdesDiagImageTestMsg(pDiagCtrl, (void *)pPhyDiag->diagMap);
            break;
        default:
            break;
    }
}

void BcmDiagSerdesDiagDumpUcodeMem(bcmSerdesDiagCtrlType *pDiagCtrl, int dumpId)
{
    int  i;
    pDiagCtrl->pDepApi->diagSrdsMutexLock(pDiagCtrl->sa);
    //wrc_micro_gen_intr_rmi_mbox0wr(1);
    pDiagCtrl->pDepApi->srdsPmdMskWrReg(pDiagCtrl->sa, 0xd215, 0x0002, 1, 1);   // merlin7_pcieg3_acc_mwr_reg_u8(sa__, 0xd215,0x0002,1,wr_val)
    //wrc_micro_rmi_to_micro_mbox0(0x1234);
    pDiagCtrl->pDepApi->srdsPmdWrReg(pDiagCtrl->sa, 0xd211, 0x1234);    // merlin7_pcieg3_acc_wr_reg(sa__, 0xd211,wr_val)
    for (i = 0; i < 10000; i++)
      ;
    BcmSerdesDiagDebugFileWriteMem(pDiagCtrl, dumpId);
    pDiagCtrl->pDepApi->diagSrdsMutexUnlock(pDiagCtrl->sa);
}

EXPORT_SYMBOL(BcmDiagSerdesProcessCmd);
EXPORT_SYMBOL(BcmDiagSerdesDiagDumpUcodeMem);

