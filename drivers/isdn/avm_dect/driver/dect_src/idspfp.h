#ifndef IDSPFP_H
#define IDSPFP_H

/****************************************************************************
*  Program/file: IDSPFP.H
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
*  DESCRIPTION: Common higher level drivers for DSP handling in the FP
*
****************************************************************************/

/****************************************************************************
*                                  PVCS info
*****************************************************************************

$Author:   MSJ  $
$Date:   May 21 2003 16:15:42  $
$Revision:   1.8  $
$Modtime:   May 21 2003 14:12:02  $
$Archive:   J:/sw/MODULES/INTERFACES/DRIVERS/DSP/vcs/idspfp.h_v  $

*/

/****************************************************************************
* Include
****************************************************************************/

#include "driver/os_src/dspcfg.h"
#include "driver/dect_src/idspctrl.h"
#include "driver/dect_src/dtmf.h"

#if (DSP_VOX_DETECT_ENABLE==1)
  #include <modules/interfaces/lineintf/pstn/sigdetec/isigdetc.h>
#endif

/****************************************************************************
* Macro
****************************************************************************/

#ifdef TaskIdType
  #undef TaskIdType
#endif
#define  TaskIdType TaskIdentifier



/****************************************************************************
* Types
****************************************************************************/

typedef enum
{
  DSP_CMD_LEC_EC_OFF,
  DSP_CMD_LEC_SUPP_OFF,
  DSP_CMD_LEC_READRMS

} ENUM8(DspCmdLecType);





typedef enum
{
  VOX_DETECTMODE_SILENCE,
  VOX_DETECTMODE_VOICE

} ENUM8(VoxDetectModeType);


typedef struct
{
  uint16 SignalInPtr;
  uint16 SignalOutPtr;

  uint16 SilenceInLevelMax;  // max input signal level for accepting silence
  uint16 VoiceInLevelMin;    // min input signal level for accepting voice
  uint16 VoiceOutLevelMax;   // max output signal level for a allowing
                             // silence detection - if level is higher
                             // voice is immediately assumed

  uint8  IntegratorOnTime;   // integrator on time in 20 ms steps
  uint8  IntegratorOffTime;  // integrator on time in 20 ms steps

} ___linux_packed___ DspVoxDetCfgType;






/****************************************************************************
* Variables
****************************************************************************/


/****************************************************************************
* Functions
****************************************************************************/


DtmfType DspToneDetDtmfIndex(uint16 DtmfIndex);


#if (DSP_VOX_DETECT_ENABLE==1)

void     DspVoxDetectorPoll10Ms(void);
boolean  DspStartVoxDetector(TaskIdType        TaskId,
	                SigDrvIdType      DrvSigId,
                    DspVoxDetCfgType  *p_Cfg,
                    VoxDetectModeType VoxDetectMode);
void     DspStopVoxDetector(boolean SilenceDetector);

#endif

uint16 DspGetPLevDet_POut(DspBlockIdType n_BlkId);


uint16 DspRunCmd_Lec(DspBlockIdType n_LecId,
                     DspCmdLecType  n_Cmd);


/****************************************************************************
* END OF FILE
****************************************************************************/

#endif
