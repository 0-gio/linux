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

#include <dspcfg.h>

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

} DspFreqTblType;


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
  DSP_SAMPLE_FREQ_UNDEF = 0x00,
  DSP_SAMPLE_FREQ_8KHZ ,
  DSP_SAMPLE_FREQ_9KHZ,
  DSP_SAMPLE_FREQ_16KHZ

} ENUM8(DspSampleFreqType);

typedef enum
{
  DSP_CLK_FREQ_UNDEF = 0x00,
  DSP_CLK_FREQ_LOSPEED,       // DSP low-speed, PLL usually disabled
  DSP_CLK_FREQ_HISPEED,       // DSP high-speed , PLL enabled

} ENUM8(DspClkFreqType);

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
}DspBufferControlType;

#if defined(SC14488) || defined(SC14480) || defined(SC14441)
typedef enum
{ 
  GDSP_CLK_MODE_OFF,
  GDSP_CLK_MODE_ANORM_PRESET,
  GDSP_CLK_MODE_FREERUN
} ENUM8(gDspClkMode_t);

typedef enum
{
  GDSP_CLK_UNDEF,
  GDSP_CLK_10368,
  GDSP_CLK_20736,
  GDSP_CLK_41472,
  GDSP_CLK_82944,

} ENUM8(gDspClkFreq_t);

typedef enum
{
  GDSP_SAMPLE_FREQ_UNDEF = 0x00,
  GDSP_SAMPLE_FREQ_8KHZ ,
  GDSP_SAMPLE_FREQ_9KHZ,
  GDSP_SAMPLE_FREQ_16KHZ

} ENUM8(gDspSampleFreq_t);

typedef enum
{
  PLL_CLK_UNDEF,
  PLL_CLK_OFF,
  PLL_CLK_41472,
  PLL_CLK_82944,
  PLL_CLK_165888

} ENUM8(PllClk_t);



#endif

/****************************************************************************
* Variables
****************************************************************************/

/****************************************************************************
* Basic Functions
****************************************************************************/

void   DspInitData(void);
void   DspInit(boolean BmcReset);
void   DspStartup(void);
#ifdef USE_SIGMA_DELTA
void spi_init_early( void );
void spi_init( void );
void spi_start( void );
#endif
#ifdef POTS_CHIP_INTEGRATION
#define POTS_ONHOOK     0
#define POTS_OFFHOOK    1

uint8 pots_get_linestat( void );
void pots_init( void );
#endif


void  DspSetSampleFreq(DspSampleFreqType n_SampleFreq);
DspSampleFreqType DspGetSampleFreq(void);

void   DspSetClock(DspClkFreqType ClkFreq,DspSampleFreqType SampleFreq);

void   DspCfgInit(void);
void   DspCfgStartup(void);

boolean  DspIsGenDspOverflow(void);

/****************************************************************************
* Tone Generator Functions 
****************************************************************************/

#endif  // IDSPDRV_H
