#ifndef IDSPCTRL_H
#define IDSPCTRL_H

/****************************************************************************
*  Program/file: iDSPCTRL.H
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
*  DESCRIPTION: Common higher level-driver for DSP handling.
*
****************************************************************************/

/****************************************************************************
*                                  PVCS info
*****************************************************************************

$Author:   JNO  $
$Date:   03 Oct 2006 15:48:40  $
$Revision:   1.12  $
$Modtime:   02 Oct 2006 14:16:14  $
$Archive:   J:/sw/Modules/Interfaces/Drivers/DSP/vcs/idspctrl.h_v  $

*/

/****************************************************************************
* Include
****************************************************************************/

#include "driver/os_src/dspcfg.h"

/****************************************************************************
* Macro
****************************************************************************/
#define DSP_TERMINATE_ADDRESS 0xffff
#define DSP_END_SWITCHTABLE  DSP_TERMINATE_ADDRESS,DSP_TERMINATE_ADDRESS,DSP_TERMINATE_ADDRESS, 0xff,0xff
/****************************************************************************
* Types
****************************************************************************/


typedef  uint8 DspConIdType;

/*typedef enum
{
  DSP_DEVICE_ADPCM1,
  DSP_DEVICE_ADPCM2,
  DSP_DEVICE_ADPCM3,
  DSP_DEVICE_ADPCM4

} ENUM8(DspDeviceType);
*/

typedef enum
{
 DSP_NO_MUTE_ATTRIB,
 DSP_MUTE_ATTRIB_0  = BIT0,
 DSP_MUTE_ATTRIB_1  = BIT1,
 DSP_MUTE_ATTRIB_2  = BIT2,
 DSP_MUTE_ATTRIB_3  = BIT3,
 DSP_MUTE_ATTRIB_4  = BIT4,
 DSP_MUTE_ATTRIB_5  = BIT5,
 DSP_MUTE_ATTRIB_6  = BIT6,
 DSP_MUTE_ATTRIB_7  = BIT7,
 DSP_MUTE_ATTRIB_8  = BIT8,
 DSP_MUTE_ATTRIB_9  = BIT9,
 DSP_MUTE_ATTRIB_10 = BIT10,
 DSP_MUTE_ATTRIB_11 = BIT11,
 DSP_MUTE_ATTRIB_12 = BIT12,
 DSP_MUTE_ATTRIB_13 = BIT13,
 DSP_MUTE_ATTRIB_14 = BIT14,
 DSP_MUTE_ATTRIB_15 = BIT15,
 DSP_MUTE_ATTRIB_ALL = 0xffff,

}ENUM16(DspMuteAttribType);

typedef enum
{
 DSP_NO_TONE_ATTRIB,
 DSP_TONE_ATTRIB_0 = BIT0,
 DSP_TONE_ATTRIB_1 = BIT1,
 DSP_TONE_ATTRIB_2 = BIT2,
 DSP_TONE_ATTRIB_3 = BIT3,
 DSP_TONE_ATTRIB_4 = BIT4,
 DSP_TONE_ATTRIB_5 = BIT5,
 DSP_TONE_ATTRIB_6 = BIT6,
 DSP_TONE_ATTRIB_7 = BIT7
}ENUM8(DspToneAttribType);


typedef struct
{
  uint16 Base;
  uint16 Input;
  uint16 Source;
  DspMuteAttribType  MuteAttrib;
  DspToneAttribType  ToneAttrib;
} ___linux_packed___ DspSwTblListType;

typedef struct
{
  DspConIdType ConId;

#if defined(DSP_DYNAMIC_DSPCONTBL) || defined(__embedded_cplusplus) || defined(PCCOMPILE)
  const DspSwTblListType CODE* LstPtr;    // List of switchpoints in the DSP
#else
  const DspSwTblListType CODE* const LstPtr;    // List of switchpoints in the DSP
#endif

} ___linux_packed___ DspConTblType;


/***********************************************************************\
  TEST_CMD_req(TC_DSP_CMD,..) parameters
\***********************************************************************/

typedef enum
{
  TC_DSPCMD_SWPNT_RD       = 0x00,
  TC_DSPCMD_SWPNT_WR       = 0x01,
  TC_DSPCMD_BLK_ACTIVATE   = 0x02,
  TC_DSPCMD_BLK_DEACTIVATE = 0x03

} ENUM8(TcDspCmdType);


typedef struct
{
  PrimitiveType Primitive; // == TEST_CMD_req
  uint8         Function;  // == TC_DSP_CMD
  TcDspCmdType  DspCmd;
  uint8         Parm[8];

} ___linux_packed___ DspTestCmdReqType;


/****************************************************************************
* Variables
****************************************************************************/
#ifdef DSP_DYNAMIC_DSPCONTBL
  extern DspConTblType DspConTbl[];
#else
  extern const DspConTblType CODE DspConTbl[];
#endif
/****************************************************************************
* Functions
****************************************************************************/


boolean DspConnect(DspConIdType connection,DspMuteAttribType Attrib);
boolean DspDisconnect(DspConIdType connection);


void DspSwitchTone(DspBlockIdType ToneGenId, DspToneAttribType  ToneAttrib, boolean OnOff);
void DspSwitchOutput(DspToneAttribType  ToneAttrib, uint16 BlockOutput, boolean OnOff);

uint8 TcDspCmd(DspTestCmdReqType *MailPtr, uint8 n_MaxResults, uint8 *a_Result);

void DspDbgGetConStatus(DspConIdType ConId,
                  uint8 *n_MuteCnt,uint16 *p_Muted,
                  uint8 *n_ToneCnt,uint16 *p_ToneOut);

/****************************************************************************
* END OF FILE
****************************************************************************/

#endif
