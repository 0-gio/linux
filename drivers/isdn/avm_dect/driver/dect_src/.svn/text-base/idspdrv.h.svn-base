#ifndef IDSPDRV_H
#define IDSPDRV_H

/****************************************************************************
*  Program/file: idspdrv.h
*
*  Copyright (C) by RTX TELECOM A/S, Denmark.
*  These computer program listings and specifications, are the property of
*  RTX TELECOM A/S, Denmark and shall not be reproduced or copied or used in
*  whole or in part without written permission from RTX TELECOM A/S, Denmark.
*
*  Programmer: MSJ
*
*  MODULE: DspDrv
*  CONTROLLING DOCUMENT:
*  SYSTEM DEPENDENCIES:
*
*  DESCRIPTION: Common low level drivers for DSP handling.
*
****************************************************************************/

/****************************************************************************
*                                  PVCS info
*****************************************************************************

$Author:   jso  $
$Date:   Sep 19 2005 13:42:48  $
$Revision:   1.25  $
$Modtime:   Sep 15 2005 15:17:16  $
$Archive:   J:/sw/MODULES/INTERFACES/DRIVERS/DSP/vcs/idspdrv.h_v  $

*/

/****************************************************************************
* Include
****************************************************************************/

#include "driver/os_src/dspcfg.h"

/****************************************************************************
* Macro
****************************************************************************/




/****************************************************************************
* Types
****************************************************************************/

typedef uint16 DspRamType;
typedef uint16 DspRamAddrType;

typedef struct
{
  uint16 Freq;
  uint16 ArgSin;
  uint16 ArgCos;

} ___linux_packed___ DspFreqTblType;


typedef enum
{
  TONEGEN_TONE1 = 1,
  TONEGEN_TONE2 = 2,
  TONEGEN_TONE3 = 3,
  TONEGEN_TONE4 = 4,
  TONEGEN_TONE5 = 5,
  TONEGEN_TONE6 = 6

} ENUM8(DspToneGen123456Type);


#define DSP_CLK_FREQ_10MHZ  DSP_CLK_FREQ_LOSPEED
#define DSP_CLK_FREQ_40MHZ  DSP_CLK_FREQ_HISPEED

typedef enum
{
  DSP_CLK_FREQ_UNDEF = 0x00,
  DSP_CLK_FREQ_LOSPEED,       // DSP low-speed, PLL usually disabled
  DSP_CLK_FREQ_HISPEED,       // DSP high-speed , PLL enabled

} ENUM8(DspClkFreqType);


typedef enum
{
  DSP_SAMPLE_FREQ_UNDEF = 0x00,
  DSP_SAMPLE_FREQ_8KHZ ,
  DSP_SAMPLE_FREQ_9KHZ,
  DSP_SAMPLE_FREQ_16KHZ

} ENUM8(DspSampleFreqType);

typedef enum
{
  DSP_BUFFER_PLAYBACK,
  DSP_BUFFER_RECORD,
  DSP_BUFFER_DELAY,

}ENUM8(BufferModeType);

typedef struct
{
  uint16 * StartAddr;
  uint32 Length;
  uint32 Offset;
} ___linux_packed___ DspBufferControlType;

/****************************************************************************
* Variables
****************************************************************************/


/****************************************************************************
* Basic Functions
****************************************************************************/

const DspBlockTblType *DspLookupBlock(DspBlockIdType n_BlockId);

void   DspWrite(uint16 addr, uint16 dat);
void   DspWriteBlock(uint16 DestAddr, uint16* OrgAddr,  uint16 NumberOfWords);
void   DspSetBlock(uint16 DestAddr, uint16 FillPattern,  uint16 NumberOfWords);
uint16 DspRead(uint16 addr);

void   DspWriteSwPnt(uint16 block_addr, uint16 inp_addr, uint16 outp_addr);
uint16 DspReadSwPnt(uint16 block_addr, uint16 inp_addr);
void   DspWriteSwPntCr16(uint16 block_addr, uint16 inp_addr, uint32 out_cr16addr);

void  *DspGetBlockParmAddrPtr(DspBlockIdType n_BlockId);
uint16 DspCr16ToDspAddr(void * n_addr);
uint16 DspDspAddrToUint16(void * n_addr);

boolean DspDeactivateBlock(DspBlockIdType BlockId);
void    DspActivateBlock(DspBlockIdType BlockId);

void   DspActivateCustomJsr(uint16* JsrAddr);
void   DspDeactivateCustomJsr(void);

void   DspInitializeBlock(DspBlockIdType n_BlockId, const uint16 *p_Tbl);


void   DspInitData(void);
void   DspInit(boolean BmcReset);
void   DspStartup(void);

void  DspSetSampleFreq(DspSampleFreqType n_SampleFreq);
DspSampleFreqType DspGetSampleFreq(void);

void   DspSetClock(DspClkFreqType ClkFreq,DspSampleFreqType SampleFreq);

void   DspCfgInit(void);
void   DspCfgStartup(void);

boolean  DspIsGenDspOverflow(void);

/****************************************************************************
* Tone Generator Functions
****************************************************************************/

#ifdef USE_TONEGEN_TYPE_2
void  DspToneGenSetToneParm(DspParamToneGenType2Type *pToneGen,
                         DspToneGen123456Type Tone123456,
                         uint16 ArgCos,
                         uint16 ArgSin,
                         uint16 Att,
                         boolean l_Init);
void  DspToneGenSetToneFreq(DspParamToneGenType2Type *pToneGen,
                         DspToneGen123456Type Tone123456,
                         uint16  Freq,
                         uint16  Att,
                         boolean l_Init);
void   DspToneGenSetToneLen(DspParamToneGenType2Type *pToneGen,
                            uint16 ToneLen);

void   DspToneGenInit(DspBlockIdType BlockId,
                      DspParamToneGenType2Type *pToneGen);
void   DspToneGenStop(DspBlockIdType BlockId,
                      DspParamToneGenType2Type *pToneGen);
#else
void  DspToneGenSetToneParm(DspParamToneGenType1Type *pToneGen,
                         DspToneGen123456Type Tone123456,
                         uint16 ArgCos,
                         uint16 ArgSin,
                         uint16 Att,
                         boolean l_Init);
void  DspToneGenSetToneFreq(DspParamToneGenType1Type *pToneGen,
                         DspToneGen123456Type Tone123456,
                         uint16  Freq,
                         uint16  Att,
                         boolean l_Init);
void   DspToneGenSetToneLen(DspParamToneGenType1Type *pToneGen,
                            uint16 ToneLen);

void   DspToneGenInit(DspBlockIdType BlockId,
                      DspParamToneGenType1Type *pToneGen);
void   DspToneGenStop(DspBlockIdType BlockId,
                      DspParamToneGenType1Type *pToneGen);
#endif
void   DspToneGenStart(DspBlockIdType BlockId);

/****************************************************************************
* Buffer Functions
****************************************************************************/
extern DspBufferControlType BufferCtrl;

void DspBufferInit(DspBlockIdType BufferId, BufferModeType Mode);
void DspActivateBufferPlayback(DspBlockIdType BufferId, uint16 IrqSize);
void DspActivateBufferRecord(DspBlockIdType BufferId, uint16 IrqSize);
void DspDeactivateBuffer(DspBlockIdType BufferId);
void DspFillBuffer(DspBlockIdType BufferId);
void DspEmptyBuffer(DspBlockIdType BufferId);

// new Buffer interface (Drivers\Dsp\ScCommon\Buffer) -->
void DspBufferPlaybackInit(DspBlockIdType BufferId, uint32 n_BufAddr, uint16 n_BufSize,  uint16 IrqSize);
void DspBufferPlaybackActivate(DspBlockIdType BufferId);
void DspBufferPlaybackDeactivate(DspBlockIdType BufferId);
void DspBufferRecordInit(DspBlockIdType BufferId, uint32 n_BufAddr, uint16 n_BufSize,  uint16 IrqSize);
void DspBufferRecordActivate(DspBlockIdType BufferId);
void DspBufferRecordDeactivate(DspBlockIdType BufferId);
// <-----------------------------------------------------

/****************************************************************************
*
****************************************************************************/




#endif  // IDSPDRV_H
