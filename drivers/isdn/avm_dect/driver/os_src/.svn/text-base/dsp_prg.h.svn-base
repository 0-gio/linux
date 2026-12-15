#ifndef DSP_PRG_H
#define DSP_PRG_H
/****************************************************************************
*  Program/file: DSP_PRG.H
*
*  Copyright (C) by RTX TELECOM A/S, Denmark.
*  These computer program listings and specifications, are the property of
*  RTX TELECOM A/S, Denmark and shall not be reproduced or copied or used in
*  whole or in part without written permission from RTX TELECOM A/S, Denmark.
*
*  Programmer: RTX Telecom A/S
*
*  MODULE:
*  CONTROLLING DOCUMENT:
*  SYSTEM DEPENDENCIES:
*
*  DESCRIPTION: DSP SCP-program.
*  GENERATOR  : GENDSPC V0.08
*
****************************************************************************/



/****************************************************************************
* PVCS Info
****************************************************************************/

/*
$Author:   jso  $
$Date:   Oct 13 2006 14:54:42  $
$Revision:   1.2  $
$Modtime:   Oct 13 2006 13:44:46  $
*/


/****************************************************************************
* Includes
****************************************************************************/

#include "driver/os_src/rtxdef.h"

/****************************************************************************
* DSP program code
****************************************************************************/

#define DSP_MAX_SCP_CODE_SIZE 252
extern const uint16 AbsDSPprogram[DSP_MAX_SCP_CODE_SIZE];

/****************************************************************************
* DSP Block Types
****************************************************************************/

//
// DSP block-id type
//
typedef enum
{
  DSP_BLOCK_ID_NONE=0x00,
  DSP_BLOCK_ID_LEC1 = 0x01,
  DSP_BLOCK_ID_NC100HZ = 0x02,
  DSP_BLOCK_ID_ANAGC1 = 0x03,
  DSP_BLOCK_ID_AGC1 = 0x04,
  DSP_BLOCK_ID_AGC2 = 0x05,
  DSP_BLOCK_ID_TONEGEN1 = 0x06,
  DSP_BLOCK_ID_TONEGEN2 = 0x07,
  DSP_BLOCK_ID_SUMM1 = 0x08,
  DSP_BLOCK_ID_SUMM2 = 0x09,
  DSP_BLOCK_ID_TONEDET1 = 0x0a,
  DSP_BLOCK_ID_FSKGEN1 = 0x0b,
  DSP_BLOCK_ID_CONF1 = 0x0c,
  DSP_BLOCK_ID_CONF2 = 0x0d,
  DSP_BLOCK_ID_PFILT6 = 0x0e,
  DSP_BLOCK_ID_PFILT7 = 0x0f,
  DSP_BLOCK_ID_PFILT8 = 0x10,
  DSP_BLOCK_ID_VOLCTRL = 0x11,
  DSP_BLOCK_ID_PLEVDET1 = 0x12,
  DSP_BLOCK_ID_PLEVDET2 = 0x13,
  DSP_BLOCK_ID_PLEVDET5 = 0x14,
  DSP_BLOCK_ID_PLEVDET6 = 0x15,
  DSP_BLOCK_ID_ZCROSS2 = 0x16,
  DSP_BLOCK_ID_ENV = 0x17,
  DSP_BLOCK_ID_CASDET1 = 0x18,
  DSP_BLOCK_ID_FSKDECOD1 = 0x19,
  DSP_BLOCK_ID_FSKFIRFILT = 0x1a,

  DSP_BLOCK_ID_RESERVED

} ENUM8(DspBlockIdType);



//
// DSP block location table type
//
#ifndef DSP_TYPE_DEFINED
typedef struct
{
  DspBlockIdType BlockId;
  uint16         CallOffset;
  uint16         ParmAddr;
  uint16         Cycles;

} ___linux_packed___ DspBlockTblType;
#endif

//
// Extern declaration for DspBlockTbl
//
extern const DspBlockTblType DspBlockTbl[];

/****************************************************************************
* DSP SCP-control
****************************************************************************/

#ifndef DSP_TYPE_DEFINED
typedef struct
{
  uint16 CycleCnt;

} ___linux_packed___ DspScpCtrlType;
#endif

extern DspScpCtrlType DspScpCtrl;

/****************************************************************************
*  DSP Initialization for a Block-Type (Fixed)
****************************************************************************/

//---------------------------------------------------------------------------
// FSKGEN TYPE 1
//---------------------------------------------------------------------------
#define DSP_FSKGENTYP1_FSKMSGADDR           0x0014   // (FskGen.FskMsgAddr)=TxBuffer


/****************************************************************************
* DSP RAM
****************************************************************************/


//---------------------------------------------------------------------------
// HWREGCTRL
//---------------------------------------------------------------------------
// *
#define DSPRAM_HWREGCTRL                    0x0000   // 0x0000
#define DSPRAM_HWREGCTRL_COPYP2P_REGIN      0x0000   // 0x0000
#define DSPRAM_HWREGCTRL_COPYP2P_REGIN_SRCENDADDRESS 0x0002   // 0x0001
#define DSPRAM_HWREGCTRL_COPYP2P_REGOUT     0x0006   // 0x0003
#define DSPRAM_HWREGCTRL_COPYP2P_REGOUT_SRCENDADDRESS 0x0008   // 0x0004
#define DSPRAM_HWREGCTRL_REG_IN             0x003C   // 0x001E
#define DSPRAM_HWREGCTRL_REG_OUT            0x004C   // 0x0026
//---------------------------------------------------------------------------
// SILENCE_OUT
//---------------------------------------------------------------------------
#define DSPRAM_SILENCE_OUT                  0x005C   // 0x002E
//---------------------------------------------------------------------------
// SCRATCH_IN
//---------------------------------------------------------------------------
#define DSPRAM_SCRATCH_IN                   0x005E   // 0x002F
//---------------------------------------------------------------------------
// DEBUGFLAG
//---------------------------------------------------------------------------
#define DSPRAM_DEBUGFLAG                    0x0060   // 0x0030
//---------------------------------------------------------------------------
// DEBUGFRAMECNT
//---------------------------------------------------------------------------
#define DSPRAM_DEBUGFRAMECNT                0x0062   // 0x0031
//---------------------------------------------------------------------------
// LEC1
//---------------------------------------------------------------------------
// *
#define DSPRAM_LEC1                         0x020C   // 0x0106
#define DSPRAM_LEC1_B2                      0x020C   // 0x0106
#define DSPRAM_LEC1_B2_IN                   0x0210   // 0x0108
#define DSPRAM_LEC1_A3_OUT                  0x0236   // 0x011B
#define DSPRAM_LEC1_A1                      0x0238   // 0x011C
#define DSPRAM_LEC1_A1_IN                   0x0238   // 0x011C
#define DSPRAM_LEC1_B1_OUT                  0x0240   // 0x0120
#define DSPRAM_LEC1_PLEVDETRX_OUT           0x0260   // 0x0130
#define DSPRAM_LEC1_A2_OUT                  0x0282   // 0x0141
//---------------------------------------------------------------------------
// NC100HZ
//---------------------------------------------------------------------------
// *
#define DSPRAM_NC100HZ                      0x067C   // 0x033E
#define DSPRAM_NC100HZ_A1                   0x067C   // 0x033E
#define DSPRAM_NC100HZ_A1_IN                0x067E   // 0x033F
#define DSPRAM_NC100HZ_RFI_SAMPLE           0x0682   // 0x0341
#define DSPRAM_NC100HZ_RFI_SAMPLE_PTR       0x0682   // 0x0341
#define DSPRAM_NC100HZ_RFI_SILENCE_PTR      0x0684   // 0x0342
#define DSPRAM_NC100HZ_RFI_LAST_SAMPLE_PTR  0x0686   // 0x0343
#define DSPRAM_NC100HZ_RFI_AVERAGE_PTR      0x0688   // 0x0344
#define DSPRAM_NC100HZ_RFI_LAST_AVERAGE_PTR 0x068A   // 0x0345
#define DSPRAM_NC100HZ_RFI_OUTPUT           0x06A2   // 0x0351
//---------------------------------------------------------------------------
// ANAGC1
//---------------------------------------------------------------------------
// *
#define DSPRAM_ANAGC1                       0x0198   // 0x00CC
#define DSPRAM_ANAGC1_IN                    0x0198   // 0x00CC
#define DSPRAM_ANAGC1_OUT                   0x01AE   // 0x00D7
//---------------------------------------------------------------------------
// AGC1
//---------------------------------------------------------------------------
// *
#define DSPRAM_AGC1                         0x01B0   // 0x00D8
#define DSPRAM_AGC1_IN                      0x01B2   // 0x00D9
#define DSPRAM_AGC1_OUT                     0x01DA   // 0x00ED
//---------------------------------------------------------------------------
// AGC2
//---------------------------------------------------------------------------
// *
#define DSPRAM_AGC2                         0x01E8   // 0x00F4
#define DSPRAM_AGC2_IN                      0x01EA   // 0x00F5
#define DSPRAM_AGC2_OUT                     0x0204   // 0x0102
//---------------------------------------------------------------------------
// TONEGEN1
//---------------------------------------------------------------------------
#define DSPRAM_TONEGEN1                     0x007E   // 0x003F
#define DSPRAM_TONEGEN1_TIMERPR_ON          0x007E   // 0x003F
#define DSPRAM_TONEGEN1_TIMERPR_OFF         0x0080   // 0x0040
#define DSPRAM_TONEGEN1_ARGSIN1_1           0x0082   // 0x0041
#define DSPRAM_TONEGEN1_ARGCOS1_1           0x0084   // 0x0042
#define DSPRAM_TONEGEN1_T1ATT_1             0x0086   // 0x0043
#define DSPRAM_TONEGEN1_ARGSIN2_1           0x0088   // 0x0044
#define DSPRAM_TONEGEN1_ARGCOS2_1           0x008A   // 0x0045
#define DSPRAM_TONEGEN1_T2ATT_1             0x008C   // 0x0046
#define DSPRAM_TONEGEN1_ARGSIN3_1           0x008E   // 0x0047
#define DSPRAM_TONEGEN1_ARGCOS3_1           0x0090   // 0x0048
#define DSPRAM_TONEGEN1_T3ATT_1             0x0092   // 0x0049
#define DSPRAM_TONEGEN1_TIMER_ON            0x00A0   // 0x0050
#define DSPRAM_TONEGEN1_TIMER_OFF           0x00A2   // 0x0051
#define DSPRAM_TONEGEN1_TONEOUT             0x00B6   // 0x005B
#define DSPRAM_TONEGEN1_STATEVAR1           0x00B8   // 0x005C
//---------------------------------------------------------------------------
// TONEGEN2
//---------------------------------------------------------------------------
#define DSPRAM_TONEGEN2                     0x00BC   // 0x005E
#define DSPRAM_TONEGEN2_TIMERPR_ON          0x00BC   // 0x005E
#define DSPRAM_TONEGEN2_TIMERPR_OFF         0x00BE   // 0x005F
#define DSPRAM_TONEGEN2_ARGSIN1_1           0x00C0   // 0x0060
#define DSPRAM_TONEGEN2_ARGCOS1_1           0x00C2   // 0x0061
#define DSPRAM_TONEGEN2_T1ATT_1             0x00C4   // 0x0062
#define DSPRAM_TONEGEN2_ARGSIN2_1           0x00C6   // 0x0063
#define DSPRAM_TONEGEN2_ARGCOS2_1           0x00C8   // 0x0064
#define DSPRAM_TONEGEN2_T2ATT_1             0x00CA   // 0x0065
#define DSPRAM_TONEGEN2_ARGSIN3_1           0x00CC   // 0x0066
#define DSPRAM_TONEGEN2_ARGCOS3_1           0x00CE   // 0x0067
#define DSPRAM_TONEGEN2_T3ATT_1             0x00D0   // 0x0068
#define DSPRAM_TONEGEN2_TIMER_ON            0x00DE   // 0x006F
#define DSPRAM_TONEGEN2_TIMER_OFF           0x00E0   // 0x0070
#define DSPRAM_TONEGEN2_TONEOUT             0x00F4   // 0x007A
#define DSPRAM_TONEGEN2_STATEVAR1           0x00F6   // 0x007B
//---------------------------------------------------------------------------
// SUMM1
//---------------------------------------------------------------------------
// *
#define DSPRAM_SUMM1                        0x0066   // 0x0033
#define DSPRAM_SUMM1_IN1                    0x0066   // 0x0033
#define DSPRAM_SUMM1_IN3                    0x0068   // 0x0034
#define DSPRAM_SUMM1_IN4                    0x006A   // 0x0035
#define DSPRAM_SUMM1_ATT1                   0x006C   // 0x0036
#define DSPRAM_SUMM1_OUT                    0x006E   // 0x0037
#define DSPRAM_SUMM1_ATT3                   0x0070   // 0x0038
//---------------------------------------------------------------------------
// SUMM2
//---------------------------------------------------------------------------
// *
#define DSPRAM_SUMM2                        0x0072   // 0x0039
#define DSPRAM_SUMM2_IN1                    0x0072   // 0x0039
#define DSPRAM_SUMM2_IN3                    0x0074   // 0x003A
#define DSPRAM_SUMM2_IN4                    0x0076   // 0x003B
#define DSPRAM_SUMM2_ATT1                   0x0078   // 0x003C
#define DSPRAM_SUMM2_OUT                    0x007A   // 0x003D
#define DSPRAM_SUMM2_ATT3                   0x007C   // 0x003E
//---------------------------------------------------------------------------
// TONEDET1
//---------------------------------------------------------------------------
// *
#define DSPRAM_TONEDET1                     0x0384   // 0x01C2
#define DSPRAM_TONEDET1_A1                  0x0384   // 0x01C2
#define DSPRAM_TONEDET1_A1_IN               0x0384   // 0x01C2
#define DSPRAM_TONEDET1_DTMFINDEX           0x03D0   // 0x01E8
//---------------------------------------------------------------------------
// FSKGEN1
//---------------------------------------------------------------------------
#define DSPRAM_FSKGEN1                      0x0450   // 0x0228
#define DSPRAM_FSKGEN1_FSKGEN               0x0450   // 0x0228
#define DSPRAM_FSKGEN1_FSKGEN_FSKSTATUS     0x0450   // 0x0228
#define DSPRAM_FSKGEN1_FSKGEN_FSKMSGLEN     0x0464   // 0x0232
#define DSPRAM_FSKGEN1_FSKGEN_FSKMSGADDR    0x0468   // 0x0234
#define DSPRAM_FSKGEN1_FSKGEN_FSKGENOUT     0x046A   // 0x0235
#define DSPRAM_FSKGEN1_TXBUFFER             0x0478   // 0x023C
//---------------------------------------------------------------------------
// CONF1
//---------------------------------------------------------------------------
#define DSPRAM_CONF1                        0x00FA   // 0x007D
#define DSPRAM_CONF1_IN1                    0x00FA   // 0x007D
#define DSPRAM_CONF1_IN2                    0x00FC   // 0x007E
#define DSPRAM_CONF1_IN3                    0x00FE   // 0x007F
#define DSPRAM_CONF1_IN4                    0x0100   // 0x0080
#define DSPRAM_CONF1_ATT1                   0x0102   // 0x0081
#define DSPRAM_CONF1_ATT2                   0x0104   // 0x0082
#define DSPRAM_CONF1_ATT3                   0x0106   // 0x0083
#define DSPRAM_CONF1_ATT4                   0x0108   // 0x0084
#define DSPRAM_CONF1_OUT1                   0x010A   // 0x0085
#define DSPRAM_CONF1_OUT2                   0x010C   // 0x0086
#define DSPRAM_CONF1_OUT3                   0x010E   // 0x0087
#define DSPRAM_CONF1_OUT4                   0x0110   // 0x0088
//---------------------------------------------------------------------------
// CONF2
//---------------------------------------------------------------------------
#define DSPRAM_CONF2                        0x0112   // 0x0089
#define DSPRAM_CONF2_IN1                    0x0112   // 0x0089
#define DSPRAM_CONF2_IN2                    0x0114   // 0x008A
#define DSPRAM_CONF2_IN3                    0x0116   // 0x008B
#define DSPRAM_CONF2_IN4                    0x0118   // 0x008C
#define DSPRAM_CONF2_ATT1                   0x011A   // 0x008D
#define DSPRAM_CONF2_ATT2                   0x011C   // 0x008E
#define DSPRAM_CONF2_ATT3                   0x011E   // 0x008F
#define DSPRAM_CONF2_ATT4                   0x0120   // 0x0090
#define DSPRAM_CONF2_OUT1                   0x0122   // 0x0091
#define DSPRAM_CONF2_OUT2                   0x0124   // 0x0092
#define DSPRAM_CONF2_OUT3                   0x0126   // 0x0093
#define DSPRAM_CONF2_OUT4                   0x0128   // 0x0094
//---------------------------------------------------------------------------
// PFILT6
//---------------------------------------------------------------------------
#define DSPRAM_PFILT6                       0x012A   // 0x0095
#define DSPRAM_PFILT6_IN                    0x012A   // 0x0095
#define DSPRAM_PFILT6_OUT                   0x0142   // 0x00A1
//---------------------------------------------------------------------------
// PFILT7
//---------------------------------------------------------------------------
#define DSPRAM_PFILT7                       0x0144   // 0x00A2
#define DSPRAM_PFILT7_IN                    0x0144   // 0x00A2
#define DSPRAM_PFILT7_OUT                   0x015C   // 0x00AE
//---------------------------------------------------------------------------
// PFILT8
//---------------------------------------------------------------------------
#define DSPRAM_PFILT8                       0x015E   // 0x00AF
#define DSPRAM_PFILT8_IN                    0x015E   // 0x00AF
#define DSPRAM_PFILT8_OUT                   0x0176   // 0x00BB
//---------------------------------------------------------------------------
// VOLCTRL
//---------------------------------------------------------------------------
// *
#define DSPRAM_VOLCTRL                      0x0482   // 0x0241
#define DSPRAM_VOLCTRL_IN                   0x0484   // 0x0242
#define DSPRAM_VOLCTRL_OUT                  0x0490   // 0x0248
//---------------------------------------------------------------------------
// PLEVDET1
//---------------------------------------------------------------------------
#define DSPRAM_PLEVDET1                     0x0178   // 0x00BC
#define DSPRAM_PLEVDET1_PIN                 0x0178   // 0x00BC
#define DSPRAM_PLEVDET1_POUT                0x017E   // 0x00BF
//---------------------------------------------------------------------------
// PLEVDET2
//---------------------------------------------------------------------------
#define DSPRAM_PLEVDET2                     0x0180   // 0x00C0
#define DSPRAM_PLEVDET2_PIN                 0x0180   // 0x00C0
#define DSPRAM_PLEVDET2_POUT                0x0186   // 0x00C3
//---------------------------------------------------------------------------
// PLEVDET5
//---------------------------------------------------------------------------
#define DSPRAM_PLEVDET5                     0x0188   // 0x00C4
#define DSPRAM_PLEVDET5_PIN                 0x0188   // 0x00C4
#define DSPRAM_PLEVDET5_POUT                0x018E   // 0x00C7
//---------------------------------------------------------------------------
// PLEVDET6
//---------------------------------------------------------------------------
#define DSPRAM_PLEVDET6                     0x0190   // 0x00C8
#define DSPRAM_PLEVDET6_PIN                 0x0190   // 0x00C8
#define DSPRAM_PLEVDET6_POUT                0x0196   // 0x00CB
//---------------------------------------------------------------------------
// ZCROSS2
//---------------------------------------------------------------------------
#define DSPRAM_ZCROSS2                      0x0492   // 0x0249
#define DSPRAM_ZCROSS2_IN                   0x0492   // 0x0249
#define DSPRAM_ZCROSS2_OUT                  0x0494   // 0x024A
//---------------------------------------------------------------------------
// ENV
//---------------------------------------------------------------------------
#define DSPRAM_ENV                          0x04F4   // 0x027A
#define DSPRAM_ENV_TONE_IN                  0x04F6   // 0x027B
#define DSPRAM_ENV_CNT                      0x04FA   // 0x027D
#define DSPRAM_ENV_TONE_CNT_IN              0x04FA   // 0x027D
#define DSPRAM_ENV_TONE_OUT                 0x0508   // 0x0284
//---------------------------------------------------------------------------
// CASDET1
//---------------------------------------------------------------------------
// *
#define DSPRAM_CASDET1                      0x0496   // 0x024B
#define DSPRAM_CASDET1_CASDET               0x049C   // 0x024E
#define DSPRAM_CASDET1_CASDET_IN            0x049C   // 0x024E
//---------------------------------------------------------------------------
// FSKDECOD1
//---------------------------------------------------------------------------
// *
#define DSPRAM_FSKDECOD1                    0x0538   // 0x029C
#define DSPRAM_FSKDECOD1_FSKDECOD           0x0540   // 0x02A0
#define DSPRAM_FSKDECOD1_FSKDECOD_IN        0x0540   // 0x02A0
//---------------------------------------------------------------------------
// FSKFIRFILT
//---------------------------------------------------------------------------
// *
#define DSPRAM_FSKFIRFILT                   0x0608   // 0x0304
#define DSPRAM_FSKFIRFILT_A1                0x0608   // 0x0304
#define DSPRAM_FSKFIRFILT_A1_IN             0x0608   // 0x0304
#define DSPRAM_FSKFIRFILT_OUT               0x060E   // 0x0307

/****************************************************************************
* DSP HW-REG control (Type 2)
****************************************************************************/

#if (DSP_HWREGCTRL_ENABLE==1)

/****************************************************************************
* Pre-defined DSPRAM_ defines for all DSP-support HW-registers
****************************************************************************/

// any other implementation of the HW-register control must use the
// same names !!!

#define GET_DSPRAM_HWREG_IN(reg)    (DSPRAM_HWREGCTRL_REG_IN+2*reg)
#define GET_DSPRAM_HWREG_OUT(reg)   (DSPRAM_HWREGCTRL_REG_OUT+2*reg)

// DSPRAM_HWREG is the base address for any hwreg switchpnt
#define DSPRAM_HWREG  DSPRAM_HWREGCTRL_COPYP2P_REGIN

#define DSPRAM_HWREG_PCM0               DSPRAM_HWREG
#if defined(SC14434)
#define DSPRAM_HWREG_PCM0_IN            GET_DSPRAM_HWREG_IN(DSP_HWREG_CFG_PCM10)
#define DSPRAM_HWREG_PCM0_OUT           GET_DSPRAM_HWREG_OUT(DSP_HWREG_CFG_PCM10)
#else
#define DSPRAM_HWREG_PCM0_IN            GET_DSPRAM_HWREG_IN(DSP_HWREG_CFG_PCM0)
#define DSPRAM_HWREG_PCM0_OUT           GET_DSPRAM_HWREG_OUT(DSP_HWREG_CFG_PCM0)
#endif
#define DSPRAM_HWREG_PCM1               DSPRAM_HWREG
#define DSPRAM_HWREG_PCM1_IN            GET_DSPRAM_HWREG_IN(DSP_HWREG_CFG_PCM1)
#define DSPRAM_HWREG_PCM1_OUT           GET_DSPRAM_HWREG_OUT(DSP_HWREG_CFG_PCM1)
#define DSPRAM_HWREG_PCM2               DSPRAM_HWREG
#define DSPRAM_HWREG_PCM2_IN            GET_DSPRAM_HWREG_IN(DSP_HWREG_CFG_PCM2)
#define DSPRAM_HWREG_PCM2_OUT           GET_DSPRAM_HWREG_OUT(DSP_HWREG_CFG_PCM2)
#define DSPRAM_HWREG_PCM3               DSPRAM_HWREG
#define DSPRAM_HWREG_PCM3_IN            GET_DSPRAM_HWREG_IN(DSP_HWREG_CFG_PCM3)
#define DSPRAM_HWREG_PCM3_OUT           GET_DSPRAM_HWREG_OUT(DSP_HWREG_CFG_PCM3)

#define DSPRAM_HWREG_CODEC1_MICGAIN     DSPRAM_HWREG
#define DSPRAM_HWREG_CODEC1_MICGAIN_IN  GET_DSPRAM_HWREG_IN(DSP_HWREG_CFG_CODEC_MIC_GAIN)

#define DSPRAM_HWREG_CODEC1             DSPRAM_HWREG
#define DSPRAM_HWREG_CODEC1_IN          GET_DSPRAM_HWREG_IN(DSP_HWREG_CFG_CODEC_DATA)
#define DSPRAM_HWREG_CODEC1_OUT         GET_DSPRAM_HWREG_OUT(DSP_HWREG_CFG_CODEC_DATA)

#define DSPRAM_HWREG_CODEC2             DSPRAM_HWREG
#define DSPRAM_HWREG_CODEC2_IN          GET_DSPRAM_HWREG_IN(DSP_HWREG_CFG_CODEC2_DATA)
#define DSPRAM_HWREG_CODEC2_OUT         GET_DSPRAM_HWREG_OUT(DSP_HWREG_CFG_CODEC2_DATA)

#define DSPRAM_HWREG_ADPCM0             DSPRAM_HWREG
#define DSPRAM_HWREG_ADPCM0_IN          GET_DSPRAM_HWREG_IN(DSP_HWREG_CFG_ADPCM0)
#define DSPRAM_HWREG_ADPCM0_OUT         GET_DSPRAM_HWREG_OUT(DSP_HWREG_CFG_ADPCM0)
#define DSPRAM_HWREG_ADPCM1             DSPRAM_HWREG
#define DSPRAM_HWREG_ADPCM1_IN          GET_DSPRAM_HWREG_IN(DSP_HWREG_CFG_ADPCM1)
#define DSPRAM_HWREG_ADPCM1_OUT         GET_DSPRAM_HWREG_OUT(DSP_HWREG_CFG_ADPCM1)
#define DSPRAM_HWREG_ADPCM2             DSPRAM_HWREG
#define DSPRAM_HWREG_ADPCM2_IN          GET_DSPRAM_HWREG_IN(DSP_HWREG_CFG_ADPCM2)
#define DSPRAM_HWREG_ADPCM2_OUT         GET_DSPRAM_HWREG_OUT(DSP_HWREG_CFG_ADPCM2)
#define DSPRAM_HWREG_ADPCM3             DSPRAM_HWREG
#define DSPRAM_HWREG_ADPCM3_IN          GET_DSPRAM_HWREG_IN(DSP_HWREG_CFG_ADPCM3)
#define DSPRAM_HWREG_ADPCM3_OUT         GET_DSPRAM_HWREG_OUT(DSP_HWREG_CFG_ADPCM3)

#define DSPRAM_HWREG_ZCROSS1            DSPRAM_HWREG
#define DSPRAM_HWREG_ZCROSS1_IN         GET_DSPRAM_HWREG_IN(DSP_HWREG_CFG_ZCROSS1)
#define DSPRAM_HWREG_ZCROSS2            DSPRAM_HWREG
#define DSPRAM_HWREG_ZCROSS2_IN         GET_DSPRAM_HWREG_IN(DSP_HWREG_CFG_ZCROSS2)
#define DSPRAM_HWREG_FSK1RAW            DSPRAM_HWREG
#define DSPRAM_HWREG_FSK1RAW_IN         GET_DSPRAM_HWREG_IN(DSP_HWREG_CFG_FSK1RAW)
#define DSPRAM_HWREG_FSK1CD             DSPRAM_HWREG
#define DSPRAM_HWREG_FSK1CD_IN          GET_DSPRAM_HWREG_IN(DSP_HWREG_CFG_FSK1CD)
#define DSPRAM_HWREG_FSK1MARK           DSPRAM_HWREG
#define DSPRAM_HWREG_FSK1MARK_IN        GET_DSPRAM_HWREG_IN(DSP_HWREG_CFG_FSK1MARK)
#define DSPRAM_HWREG_FSK2RAW            DSPRAM_HWREG
#define DSPRAM_HWREG_FSK2RAW_IN         GET_DSPRAM_HWREG_IN(DSP_HWREG_CFG_FSK2RAW)
#define DSPRAM_HWREG_FSK2CD             DSPRAM_HWREG
#define DSPRAM_HWREG_FSK2CD_IN          GET_DSPRAM_HWREG_IN(DSP_HWREG_CFG_FSK2CD)
#define DSPRAM_HWREG_FSK2MARK           DSPRAM_HWREG
#define DSPRAM_HWREG_FSK2MARK_IN        GET_DSPRAM_HWREG_IN(DSP_HWREG_CFG_FSK2MARK)


typedef uint16 DspHwRegCfgTblType;
extern const DspHwRegCfgTblType DspHwRegCfgTbl[];

extern void DspInitHwRegCtrlData(void);

#endif // #if (DSP_HWREGCTRL_ENABLE==1)


/****************************************************************************
* DSP init-data
****************************************************************************/

typedef enum
{
  DSP_DATAINIT_CFG0 = 0x01,
  DSP_DATAINIT_CFG1 = 0x02,
  DSP_DATAINIT_CFG2 = 0x04,
  DSP_DATAINIT_CFG3 = 0x08,
  DSP_DATAINIT_CFG4 = 0x10,
  DSP_DATAINIT_CFG5 = 0x20,
  DSP_DATAINIT_CFG6 = 0x40,
  DSP_DATAINIT_CFG7 = 0x80

} ENUM8(DspDataInitCfgType);


typedef enum
{
  DSP_DATAINIT_DATA,
  DSP_DATAINIT_FILL,
  DSP_DATAINIT_END

} ENUM8(DspDataInitType);

typedef struct
{
  uint16             DspAddress;
  DspDataInitCfgType Config;   // configuration

  const uint16       *Tbl;

} ___linux_packed___ DspInitDataTblType;

extern const DspInitDataTblType DspInitDataTbl[];


extern void DspInitBlkData(uint16 n_Addr, const uint16 *p_Tbl);

extern void DspInitDataExtend(DspDataInitCfgType Config);
extern void DspInitData(void);


/****************************************************************************
* END OF FILE
****************************************************************************/

#endif // #ifndef DSP_PRG_H
