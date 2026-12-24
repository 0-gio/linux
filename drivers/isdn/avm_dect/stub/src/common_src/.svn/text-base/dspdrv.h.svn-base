#ifndef DSPDRV_H
#define DSPDRV_H

/****************************************************************************
*  Program/file: dspdrv.h  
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
*  DESCRIPTION: Local dsp-driver definitions
*   
****************************************************************************/

/****************************************************************************
*                                  PVCS info                                  
*****************************************************************************

$Author:   MSJ  $
$Date:   Apr 08 2005 12:25:32  $
$Revision:   1.1  $
$Modtime:   Apr 08 2005 11:25:58  $
$Archive:   J:/sw/MODULES/DRIVERS/DSP/SCCOMMON/Common/vcs/dspdrv.h_v  $

*/

/****************************************************************************
* Include 
****************************************************************************/

#include <dspcfg.h>
#include <idspdrv.h>

/****************************************************************************
* Macro
****************************************************************************/


/****************************************************************************
* Types
****************************************************************************/


typedef struct
{
 
  struct
  {
    bitfield Unused:6;
    bitfield GenDspOverflow:1;
    bitfield Initialized:1;    
   
  } Status;


} DspDrvCtrlType;

typedef enum
{
  DSP_TOTAL_INT_CNT,
  DSP_OVERFLOW_INT_CNT,
  DSP_TONEGEN1_ON_INT_CNT,
#if !defined(AVM_STUB)
  DSP_TONEGEN2_ON_INT_CNT,
  DSP_TONEGEN3_ON_INT_CNT,
  DSP_DTMFDET_ON_INT_CNT,
  DSP_DTMFDET_OFF_INT_CNT,
  DSP_CASDET_ON_INT_CNT,
  DSP_CASDET_OFF_INT_CNT,
  DSP_BUFF1_INT_CNT,
  DSP_BUFF2_INT_CNT,
  DSP_STDET_ON_INT_CNT,
  DSP_STDET_OFF_INT_CNT,
  DSP_FSKGEN_INT_CNT,
  DSP_CASDET_INT_CNT,
  DSP_FSKDET_INT_CNT,
  DSP_NULL_MESSAGE_INT_CNT,
  DSP_MIDI_INT_CNT,
#endif
#if defined(AVM_PCM_PORT)
  DSP_PCM_TX_CNT,
  DSP_PCM_RX_CNT,
#endif
#if defined(CATIQ)
  DSP_PCM_WDB_FROM_PCM_CNT,
  DSP_PCM_WDB_TO_PCM_CNT,
#endif
#if !defined(AVM_STUB)
  DSP_MODEM_300_BAUD_INT_CNT,
#endif
  DSP_INT_CNT_SIZE

} DBG_DSP_INCR_INT_CNTType;



/****************************************************************************
* Variables
****************************************************************************/

extern volatile DspDrvCtrlType DspDrvCtrl;

/****************************************************************************
* Functions
****************************************************************************/

/****************************************************************************
* 
****************************************************************************/




#endif  // DSPDRV_H
