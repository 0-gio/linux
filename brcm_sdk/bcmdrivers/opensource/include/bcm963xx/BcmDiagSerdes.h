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


#ifndef _BCM_DIAG_SERDES_H
#define _BCM_DIAG_SERDES_H

#include "BcmDiagDrv.h"
#include "DiagDef.h"

#define DIAG_ERR_CODE_NONE      (0)
#define DIAG_EYE_FORMAT_REG     (0)
#define DIAG_EYE_FORMAT_RAW     (1)
#define DIAG_SRDS_DIAG_EYE      (1<<3)

typedef struct {
    unsigned int trace_mem_ram_size;
    unsigned int hw_exception_mem_ram_base; // /    shortfin16 uses micro_var_ram_base;
    unsigned char  trace_memory_concurrent_read;
} diag_srds_info_t;

typedef err_code_t (* mem_read_t) (srds_access_t *sa__, void *pBuf, uint addr, int nBytes);
typedef err_code_t (*srdsRdBlkRamType)(srds_access_t *sa__, void *pBuf, uint addr, int nBytes);
typedef err_code_t (*srdsRdBlkProgRamType)(srds_access_t *sa__, unsigned char *mem, unsigned int addr, unsigned int cnt);
typedef int (*srdsRdEventLogType)(srds_access_t *sa__, unsigned char micro_num, unsigned char bypass_micro, char *pBuf);

typedef int (*srdsInitType) (srds_access_t *sa__);
typedef int (*srdsPostInitType) (srds_access_t *sa__);
typedef err_code_t (*srdsDisplayDiagDataType)(srds_access_t *sa__, unsigned short diag_level, unsigned short lane_select);
typedef err_code_t (*srdsUcCmdType)(srds_access_t *sa__, int cmd, unsigned char supp_info, unsigned int timeout_ms);
typedef err_code_t (*srdsPmdRdRegType)(srds_access_t *sa__, void *pBuf, uint addr, int nBytes);
typedef err_code_t (*srdsMacRdRegType)(srds_access_t *sa__, void *pBuf, uint addr, int nBytes);
typedef err_code_t (*srdsLpMacRdRegType)(srds_access_t *sa__, void *pBuf, uint addr, int nBytes);
typedef err_code_t (*srdsPmdWrRegType)(srds_access_t *sa__, unsigned short addr, unsigned short valu16);
typedef err_code_t (*srdsMacWrRegType)(srds_access_t *sa__, unsigned int addr, unsigned int value);
typedef err_code_t (*srdsLpMacWrRegType)(srds_access_t *sa__, unsigned int addr, unsigned int value);
typedef err_code_t (*srdsPmdMskWrRegType)(srds_access_t *sa__, unsigned short addr, unsigned short mask, unsigned char lsb, unsigned short valu16);
typedef err_code_t (*srdsMacMskWrRegType)(srds_access_t *sa__, unsigned short dev, unsigned short reg, unsigned short mask, unsigned short shift, unsigned short val);
typedef err_code_t (*srdsWrLMemType)(srds_access_t *sa__, unsigned int addr, unsigned int wr_val);
typedef err_code_t (*srdsWrWMemType)(srds_access_t *sa__, unsigned int addr, unsigned short wr_val);
typedef err_code_t (*srdsWrBMemType)(srds_access_t *sa__, unsigned int addr, unsigned char wr_val);
typedef void (*srdsClrInfoSigType)(srds_access_t *sa__);
typedef int (*diagSrdsGetInfoWithCheckType) (srds_access_t *sa__, diag_srds_info_t *pDiagSrdsInfo);
typedef err_code_t (*srdsForceInitInfoType)(srds_access_t *sa__);
typedef err_code_t (*srdsSetLaneType)(srds_access_t *sa__, unsigned char lane_index);
typedef void (*srdsSetTxEqPresetType)(srds_access_t *sa__, unsigned int txEqPreset);
typedef void (*srdsMacTxEqPresetType)(srds_access_t *sa__, int txeq);
typedef err_code_t (*srdsPmdWrPramType)(srds_access_t *sa__, int wrCmd, unsigned int val);
typedef void (*diagSrdsMutexLockType) (srds_access_t *sa__);
typedef void (*diagSrdsMutexUnlockType) (srds_access_t *sa__);
typedef bool (*diagSrdsMutexTryLockType) (srds_access_t *sa__);

typedef struct
{
    srdsInitType        srdsInit;
    srdsPostInitType    srdsPostInit;
    srdsDisplayDiagDataType srdsDisplayDiagData;
    srdsUcCmdType       srdsUcCmd;
    srdsPmdRdRegType    srdsPmdRdReg;
    srdsMacRdRegType    srdsMacRdReg;
    srdsLpMacRdRegType  srdsLpMacRdReg;
    srdsRdBlkRamType        srdsRdBlkRam;
    srdsRdBlkProgRamType    srdsRdBlkProgRam;
    srdsRdEventLogType  srdsRdEventLog;
    srdsPmdWrRegType    srdsPmdWrReg;
    srdsMacWrRegType    srdsMacWrReg;
    srdsLpMacWrRegType  srdsLpMacWrReg;
    srdsPmdMskWrRegType srdsPmdMskWrReg;
    srdsMacMskWrRegType srdsMacMskWrReg;
    srdsWrLMemType      srdsWrLMem;
    srdsWrWMemType      srdsWrWMem;
    srdsWrBMemType      srdsWrBMem;
    srdsClrInfoSigType  srdsClrInfoSig;
    diagSrdsGetInfoWithCheckType    diagSrdsGetInfoWithCheck;
    srdsForceInitInfoType   srdsForceInitInfo;
    srdsSetLaneType     srdsSetLane;
    srdsSetTxEqPresetType   srdsSetTxEqPreset;
    srdsMacTxEqPresetType   srdsMacTxEqPreset;
    srdsPmdWrPramType   srdsPmdWrPram;
    diagSrdsMutexLockType     diagSrdsMutexLock;
    diagSrdsMutexUnlockType   diagSrdsMutexUnlock;
    diagSrdsMutexTryLockType  diagSrdsMutexTryLock;
} srdsDiagApiDepFunctions;

typedef struct {
    srds_access_t       *sa;
    char                *traceBuf;
    int                 traceBufSize;
    int                 ctrl;
    int                 wrRegMask;
    unsigned char       registered;
    unsigned char       printfToDiag;
    unsigned char       diagCoreIdx;
    unsigned char       diagClientId;
    unsigned char       diagSrdsTargetId;
    unsigned char       evalRunning;
    unsigned short      imageCrc;
    diagImageTestData   diagImageParam;
    srdsDiagApiDepFunctions *pDepApi;
#ifdef SUPPORT_SERDESDRV_GDB
    int                 evalFlowCtrl;   /* 0 - Xoff, 1 - Xon */
    int                 evalUcLoad;     /* UC_LOAD_xxx states */
    int                 evalUcLoadCnt;  /* uCode mem writes count */
    int                 evalUcMask;     /* last written mask */

    unsigned char               gdb_attached;
    unsigned char               gdb_first_entry;
    unsigned char               gdb_check_target;
    unsigned char               evaltool_on;
#endif
} bcmSerdesDiagCtrlType;

void BcmDiagSerdesProcessCmd(bcmSerdesDiagCtrlType *pDiagCtrl, PDIAGDRV_DIAG pPhyDiag);
void BcmDiagSerdesDiagDumpUcodeMem(bcmSerdesDiagCtrlType *pDiagCtrl, int dumpId);

#ifdef SUPPORT_SERDESDRV_GDB
/* uCode load via eval detection */
#define UC_LOAD_NOT_STARTED    0
#define UC_LOAD_STARTED        1
#define UC_LOAD_FINISHED       2

void BcmDiagSerdesGdbStubInit(bcmSerdesDiagCtrlType *pDiagCtrl);
void BcmDiagSerdesGdbWriteMbox(bcmSerdesDiagCtrlType *pDiagCtrl, unsigned short cmd);
unsigned short BcmDiagSerdesGdbReadMbox(bcmSerdesDiagCtrlType *pDiagCtrl);
void BcmDiagSerdesGdbCmd(bcmSerdesDiagCtrlType *pDiagCtrl, void *pCmd, int cmdLen);
void BcmDiagSerdesGdbTask(bcmSerdesDiagCtrlType *pDiagCtrl);
void BcmDiagSerdesGdbReadRegs(bcmSerdesDiagCtrlType *pDiagCtrl, int32_t *regs);
int BcmDiagSerdesGdbReadMem(bcmSerdesDiagCtrlType *pDiagCtrl, char *buf, int len, unsigned int addr);
int BcmDiagSerdesGdbWriteMem(bcmSerdesDiagCtrlType *pDiagCtrl, char *buf, int len, unsigned int addr);
void BcmDiagSerdesGdbGenInterrupt(bcmSerdesDiagCtrlType *pDiagCtrl);
void BcmDiagSerdesGdbClearInterrupt(bcmSerdesDiagCtrlType *pDiagCtrl);
int BcmDiagSerdesGdbTrapOnBoot(bcmSerdesDiagCtrlType *pDiagCtrl);
void BcmDiagSerdesGdbWriteDebugFlowCtrl(bcmSerdesDiagCtrlType *pDiagCtrl, int flowCtrl);
#endif

#define GDB_MBOX_OFFSET 48
#define MERLIN_SP_OFFSET 12
#define MERLIN_R4_OFFSET 32

#endif

