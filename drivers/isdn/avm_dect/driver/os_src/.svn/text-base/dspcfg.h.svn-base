/****************************************************************************
*  Program/file: DSPCFG.H
*
*  Copyright (C) by RTX TELECOM A/S, Denmark.
*  These computer program listings and specifications, are the property of
*  RTX TELECOM A/S, Denmark and shall not be reproduced or copied or used in
*  whole or in part without written permission from RTX TELECOM A/S, Denmark.
*
*  Programmer: Michael Steen Jensen
*
*  MODULE:
*  CONTROLLING DOCUMENT:
*  SYSTEM DEPENDENCIES:  None
*
*  DESCRIPTION:
****************************************************************************/

/****************************************************************************
* PVCS info
*****************************************************************************

$Author:   jso  $
$Date:   Oct 13 2006 15:00:32  $
$Revision:   1.2  $
$Modtime:   Oct 13 2006 14:16:06  $
*/

#ifndef DSPCFG_H
#define DSPCFG_H

/****************************************************************************
*  DSP-configuration
*****************************************************************************/

#define DSP_HWREGCTRL_ENABLE     1   // 1=enable default HWREGCTRL support
                                     //   in dsp_prg.c + dsp_prg.h.
#define DSP_INITDATA_ENABLE      1   // 1=enable default DSP data
                                     //   initialization in dsp_dat.c

#define DSP_BUFFER_ENABLE        1   // 1=enable gendsp buffer support in dspdrv.c


/* #define DSP_VOX_DETECT_ENABLE    1   // 1=enable DSP VOX detector */

#define CODEC_SAMPLE_FREQUENCY       8000L
#define DSP_TONE_GEN_START_ID        DSP_BLOCK_ID_TONEGEN1 // If possible these defines should be set by gendsp428
#define NUMBER_OF_TONEGENS           3

#define DSP_NUMBER_OF_RING_VOL_STEPS 6
#define DSP_NUMBER_OF_VOL_STEPS      5
#define DSP_NUMBER_OF_TONE_VOL_STEPS 6

#define DSP_DTMF_TONEGEN_ENABLE  1

#define DSP_PATCH_ENABLE         0

#define DSP_NUM_OF_PATCH_PARAMS  64


#ifndef DSP_TONE_GAIN_POLY_1
 #define DSP_TONE_GAIN_POLY_1 0x7FFF;
#endif

#ifndef DSP_TONE_GAIN_POLY_2
 #define DSP_TONE_GAIN_POLY_2 0x3000;
#endif

#ifndef DSP_TONE_GAIN_POLY_3
 #define DSP_TONE_GAIN_POLY_3 0x2000;
#endif


#define DSP_BLOCK_ID_LECFIRFILT1  DSP_BLOCK_ID_FSKFIRFILT

/****************************************************************************
*  DSP VOX detector
*****************************************************************************/

#ifdef DSP_VOX_DETECT_ENABLE
#if (DSP_VOX_DETECT_ENABLE==1)

  // later create VOXDET block !!!
  #define DSP_VOX_DETECT_PLEV1_ID  DSP_BLOCK_ID_PLEVDET1
  #define DSP_VOX_DETECT_PLEV2_ID  DSP_BLOCK_ID_PLEVDET2

#endif
#endif

/****************************************************************************
*  HW-register configuration
*****************************************************************************/


// Note 1: must match const table DspHwRegCfgTbl
// Note 2: R/W registers must be placed first in table
typedef enum
{
  // SCP-program "read/write" registers
#if defined(SC14434)
   DSP_HWREG_CFG_PCM10,
   DSP_HWREG_CFG_PCM11,
   DSP_HWREG_CFG_PCM12,
   DSP_HWREG_CFG_PCM13,
   DSP_HWREG_CFG_PCM20,
   DSP_HWREG_CFG_PCM21,
#else
  DSP_HWREG_CFG_PCM0,
#endif
  DSP_HWREG_CFG_CODEC_DATA,
  DSP_HWREG_CFG_ADPCM0,
  DSP_HWREG_CFG_ADPCM1,

  // SCP program "write-only" registers
  DSP_HWREG_CFG_CODEC_MIC_GAIN,
  DSP_HWREG_CFG_ZCROSS2

} ENUM8(DspHwRegCfgEnumType);


/****************************************************************************
*  Switch Table configuration
*****************************************************************************/

typedef enum
{
  /* 00 */ DSP_CON_NO_CONNECTION,
  /* 01 */ DSP_CON_DEVICE_LU1__OFH,       // LU1 device, offhook
  /* 02 */ DSP_CON_DEVICE_LU1__ONH,       // LU1 device, onhook
  /* 03 */ DSP_CON_ADPCMLINE_LU1,         // ADPCMLINE <-> LU1 device
  /* 04 */ DSP_CON_ADPCMLINE_ADPCM1_LU1,  // ADPCMLINE  <-> ADPCM1     <-> LU1 device
  /* 05 */ DSP_CON_LU1_LOOPBACK,          //  LU1 Loopback
//  /* 06 */ DSP_CON_PCM_LOOPBACK


} ENUM8(DspConEnumType);



typedef enum
{
  DSP_DEVICE_ADPCM0      = BIT0,
  DSP_DEVICE_ADPCM1      = BIT1,
  DSP_DEVICE_ADPCM2      = BIT2,
  DSP_DEVICE_ADPCM3      = BIT3,

  DSP_DEVICE_LU1_A1_IN   = BIT4,
  DSP_DEVICE_LU1_B1_OUT  = BIT5,
  DSP_DEVICE_LU1_B2_IN   = BIT6,
  DSP_DEVICE_LU1_A2_OUT  = BIT7,

  DSP_DEVICE_NONE = 0xffff

} ENUM16(DspDeviceType);


typedef enum
{
  DSP_TONE_ATTRIB_LU1_B1 = BIT0,
  DSP_TONE_ATTRIB_LU1_A2 = BIT1,
  DSP_FSK_OUT_ATTRIB     = BIT2,
} ENUM16(DspFpToneAttribType);







/****************************************************************************
*  Include Interfaces
****************************************************************************/

#include "driver/os_src/rtxdef.h"
#include "driver/os_src/kernel.h"

#include "driver/dect_src/iprodtest.h"

#if defined(SC14428)
#include <modules/drivers/dsp/sc14428/dspgen/common/gendsp428.h>
#else
#include "driver/dect_src/gendsp43x.h"
#endif

// include DSP-RAM program layout
#include "driver/os_src/dsp_prg.h"

// include DSP-RAM parameter-data layout
#include "driver/os_src/dsp_dat.h"


#if defined(DSP_INCL_IF_EXTERNAL)||defined(DSP_INCL_IF_INTERNAL)

  #include <modules/interfaces/drivers/lineintf/pstn/ilinedrv.h>

#endif
#include "driver/dect_src/idspdrv.h"
#if defined(DSP_INCL_IF_INTERNAL)


#endif




/****************************************************************************
*  DSP Interrupt-Handlers
*****************************************************************************/
extern void DspToneIntHandler(DspBlockIdType ToneGenId);
extern void LiDrvFskRxIntHandler(void);
extern void LiDrvFskTxIntHandler(void);
extern void LiDrvDtmfRxIntHandler(uint8 DtmfCode);
extern void LiDrvDualToneIntHandler(boolean l_On);
extern void TamDrvIntHandler(DspBlockIdType BufferId);
extern void TamG723IntHandler(DspBlockIdType BufferId);
extern void LiDrvSingleToneIntHandler(boolean l_On);
extern void LiDrvFskDtasDetIntHandler(void);
extern void LiDrvFskRxTxIntHandler(void);
extern void LiDrvFskNullMsgHandler(void);



//#define DSP_FSKDET1_INT_HANDLER()          LiDrvFskRxIntHandler()

#if defined(USE_DSP_TONEGEN)
#define DSP_TONEGEN1_INT_HANDLER()         DspToneIntHandler(DSP_BLOCK_ID_TONEGEN1)
#define DSP_TONEGEN2_INT_HANDLER()         DspToneIntHandler(DSP_BLOCK_ID_TONEGEN2)
#endif
//#define DSP_TONEGEN3_INT_HANDLER()         DspToneIntHandler(DSP_BLOCK_ID_TONEGEN3)
//#define DSP_BUFF1_INT_HANDLER(BufferId)    TamG723IntHandler(BufferId)
#if defined(USE_LINEINTF)
#if !defined(AVM_PCM_PORT)
#define DSP_DTMFDET1_INT_HANDLER(DtmfCode) LiDrvDtmfRxIntHandler(DtmfCode)
#endif
#define DSP_STDET1_INT_HANDLER(l_On)       LiDrvSingleToneIntHandler(l_On)
#define DSP_CASDET1_INT_HANDLER(l_On)      LiDrvDualToneIntHandler(l_On)
#define DSP_FSKGEN1_INT_HANDLER()          LiDrvFskRxTxIntHandler()
#define DSP_FSK_NULL_MSG_INT_HANDLER()     LiDrvFskNullMsgHandler()
// new CASDET detector
#define DSP_CASDET_INT_HANDLER()           LiDrvFskDtasDetIntHandler()
#endif

/****************************************************************************
*  End Of File
*****************************************************************************/


#endif // #end-ifndef __DSPCFG_H


