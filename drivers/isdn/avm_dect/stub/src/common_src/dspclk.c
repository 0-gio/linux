/****************************************************************************
*  Program/file: DSPCLK.C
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
*  DESCRIPTION: SC14428/29/3X, common low-level drivers for DSP clock and
*               sample-frequency handling.
*
*  NOTES :     SYSPLUS=1 supported but not tested
****************************************************************************/

/****************************************************************************
*                                  PVCS info
*****************************************************************************

$Author:   MHP  $
$Date:   18 May 2005 10:25:26  $
$Revision:   1.3  $
$Modtime:   18 May 2005 10:21:10  $
$Archive:   J:/sw/modules/DRIVERS/DSP/SCCOMMON/Clock/vcs/dspclk.c_v  $

*/

/****************************************************************************
* Include
****************************************************************************/

#include <rtxdef.h>
#include <projcfg.h>
#include <portdef.h>
#include <interrup.h>
#include <string.h>
#include <kernel.h>
#include <IError.h>
#include <stdio.h>


#include <dspcfg.h>
#include <idspdrv.h>


#ifdef PCCOMPILE
#define __data20
#else
#include <intrinsics.h>
#endif

/****************************************************************************
* Macro Definitions
****************************************************************************/


#define DSP_DEAD_LOCK_TICKS 0x0020


#ifdef DSP_CLK_FREQ_10MHZ
  #undef DSP_CLK_FREQ_10MHZ
#endif
#ifdef DSP_CLK_FREQ_40MHZ
  #undef DSP_CLK_FREQ_40MHZ
#endif



/****************************************************************************
* Type Definitions
***************************************************************************/

typedef void (* FuncSafeIntPtr)(void);


typedef struct
{
  uint16            CrystalFreq;   // crystal freq in Khz
  uint8             ClkCtrlReg;    // bit3= PLL_BYPASS, 0=use xtal, 1=use PLL as main clock
                                   // 1A = VCO on , use PLL , XDIV affected by U_PSC

  uint16            PllDivReg;     // PLL config
  uint8             PerDivReg;     // bit7 = PER_CLK_SEL   , 0=Fin, 1=PLL
  uint8             CodecDivReg;   // bit7 = CODEC_CLK_SEL , 0=Fin, 1=PLL
  DspSampleFreqType SampleFreqId;
  uint16            Fsys;
} DspClockCfgEntryType;


typedef struct
{
  DspClkFreqType    ClkFreq;
  DspSampleFreqType SampleFreq;

  struct
  {
    bitfield PendingClkShift:1;
    bitfield Pll:1;
    bitfield Unused:6;

  } Status;


} DspClkCtrlType;


/****************************************************************************
* Variables/Const
***************************************************************************/

//
//
// a) DSP high-speed/low-speed entry is given by CLK_CTRL_REG.CODEC_DIV_CLK_SEL_PLL(bit3)
// b) in cases where TIM_CTRL_REG.SYSPLUS matters the value of PER_DIV/CODEC_DIV
//    is specified for SYSPLUS=0, the actual value programmed into PER_DIV_REG/CODEC_DIV_REG
//    will be multiplied by 2 if SYSPLUS=1
//
// c) PLL_DIV_VD12_XD3=6180
//
#if defined(SC14434)
#define CODECDIV_PLL   CODEC_DIV_CLK_SEL_PLL
#define CLKCTRL_1A     (CLK_CTRL_VCO_ON|CLK_CTRL_PLL_SCK|CLK_CTRL_CP_ON)   // 0001 1010 , slow loop-filter
#elif defined(SC14480) || defined(SC14488)  || defined(SC14441)
#define CODECDIV_PLL   0
#define CLKCTRL_1A     (CLK_CTRL_VCO_ON|CLK_CTRL_PLL_SCK|CLK_CTRL_CP_ON)   // 0001 1010 , slow loop-filter
#endif

const DspClockCfgEntryType DSP_CLOCK_CFG_TBL[]=
{
//  9.216Mhz, lo-speed (9.216), 8khz , S1out=9.216, codec=1152
  { 9216,     0x00,       0x0000         ,   8   ,  8,                 DSP_SAMPLE_FREQ_8KHZ,  9216},

//  9.216Mhz, hi-speed (36.864), 8khz, S1out=9.216 , codec=1152
  { 9216,     CLKCTRL_1A, PLL_DIV_VD12_XD3,  8   ,  8,                 DSP_SAMPLE_FREQ_8KHZ , 36864},

// 10.368Mhz, lo-speed (10.368), 8Khz, S1out=10.368, codec=1152
  {10368,     0x00,       0x0000 ,           9   ,  9,                 DSP_SAMPLE_FREQ_8KHZ , 10368}, // verified

// 10.368Mhz, hi-speed (41.472), 8Khz , S1out=10.368, codec=1152
  {10368,     CLKCTRL_1A, PLL_DIV_VD12_XD3,  9   ,  9,                 DSP_SAMPLE_FREQ_8KHZ , 41472}, // verified

// 10.368Mhz, hi-speed (41.472), 16Khz , S1out=10.368, codec=2304
  {10368,     CLKCTRL_1A, PLL_DIV_VD12_XD3,  9   ,  CODECDIV_PLL|18,   DSP_SAMPLE_FREQ_16KHZ, 41472}, // verified

// 12.288Mhz, hi-speed (46.080), 8Khz
  {12288,     CLKCTRL_1A, 0x3C30,           10   , 10     ,            DSP_SAMPLE_FREQ_8KHZ , 46080}, // verified

// 12.288Mhz, hi-speed (46.080Mhz), 16Khz
  {12288,     CLKCTRL_1A, 0x3C30,           10   ,  5     ,            DSP_SAMPLE_FREQ_16KHZ, 46080},

  {0,0,0,0,0,0}
};


volatile DspClkCtrlType DspClkCtrl;

static const uint16 CrystalFreq = CRYSTAL_FREQUENCY/1000; // might be necessary to change CrystalFreq setting
                                                          // at run-time


/****************************************************************************
* Externals
****************************************************************************/


// Mac function for safe interrupt
extern void RequestSharedRamSafeInt(FuncSafeIntPtr CallbackFunction);



/****************************************************************************
* Implementation
****************************************************************************/


/****************************************************************************
*  FUNCTION: FindClockCfg
*
*  INPUTS  : <n_Clock> low/high speed, <n_SampleFreq> sample frequency
*  OUTPUTS : none
*  RETURNS : Pointer to DSP_CLOCK_CFG_TBL entry or NULL if failure.
*
*  DESCRIPTION :  Finds the needed clock-configuration in DSP_CLOCK_CFG_TBL.
****************************************************************************/
const DspClockCfgEntryType *
FindClockCfg( DspClkFreqType n_Clock, DspSampleFreqType n_SampleFreq)
{
  const DspClockCfgEntryType *lp;

  lp=DSP_CLOCK_CFG_TBL;

  while (lp->CrystalFreq!=0)
  {
    if ((lp->CrystalFreq==CrystalFreq) && (lp->SampleFreqId==n_SampleFreq))
    {
      if (n_Clock==DSP_CLK_FREQ_LOSPEED)
      {
        if ((lp->ClkCtrlReg & CLK_CTRL_PLL_SCK)==0)
        {
          return(lp);
        }
      }
      else
      {
        if ((lp->ClkCtrlReg & CLK_CTRL_PLL_SCK)!=0)
        {
          return(lp);
        }
      }
    }
    lp++;
  }

  return(NULL);
}




/****************************************************************************
*  FUNCTION: DspSetClockCallBack
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION :  Callback function for Clock control
*---------------------------------------------------------------------------
*  INFO :
*         Problem:
*           In the 428 an error can occur when the clock is switched dynamically from
*           xtal to pll during DIP access to RAM. For both sequencer and data RAM
*           wrong data can be fetched ,which can result in a bad DECT link.
*           Also dynamic switching from pll to xtal can result in accessing wrong data
*           from RAM.
*         Solution
*           1.Switching on or off the PLL (CLK_CTRL_REG[3]) should be synchronised with
*             the DIP in such a way that when CLK_CTRL_REG[3] is switched no RAM access
*             from DIP takes place. This means that the clock switching takes place
*             during a blind slot.
*           2.IF CLKDIV =1 :
*             IF PLL_BYPASSn goes 0->1 or 1->0 then :
*             CR16 access to/from shared/sequencer RAM can go wrong the first 10 cycles
*             after the clock switching.
*
****************************************************************************/
void
DspSetClockCallBack(void)
{
#if defined (SC14434)
  if (DspClkCtrl.Status.Pll)
  {
     SET_CLK_CTRL_PLL_BYPASS_OFF(); // set PLL-bypass OFF and let PLL-CLK be SCLK
                                   // CLK_CTRL_PLL_SCK = 1, use PLL clock as SCLK
                                   // macro has the needed 10xNOPs buildin

  }
  else
  {
    SET_CLK_CTRL_PLL_BYPASS_ON(); // set PLL-bypass ON and let Xtal be SCLK
                                  // CLK_CTRL_PLL_SCK = 0 , use FxTal clock as SCLK
                                  // macro has the needed 10xNOPs buildin
    //
    // 43X/4.1.8, shifting back to XTAL, wait 2 DIP-bit clock cycles (DECT 1.75us, 2G4 2us) if DIP is on
    //            otherwise 5xNOPs.
    // 20Mhz ~ 40xNOP's, 10 already so 30
    CR16_NOP();CR16_NOP();CR16_NOP();CR16_NOP();CR16_NOP();
    CR16_NOP();CR16_NOP();CR16_NOP();CR16_NOP();CR16_NOP();
    CR16_NOP();CR16_NOP();CR16_NOP();CR16_NOP();CR16_NOP();
    CR16_NOP();CR16_NOP();CR16_NOP();CR16_NOP();CR16_NOP();
    CR16_NOP();CR16_NOP();CR16_NOP();CR16_NOP();CR16_NOP();
    CR16_NOP();CR16_NOP();CR16_NOP();CR16_NOP();CR16_NOP();
  }
#elif defined(SC14480) || defined (SC14488) || defined(SC14441)
    /* to do */
#endif

  DspClkCtrl.Status.PendingClkShift = FALSE;
}


/****************************************************************************
*  FUNCTION: DspSetSampleFreq
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION :  Changes the sample-frequency. This should only be done when
*                 the ADPCM is not active !!!.
*  NOTE        :  16Khz, assumes that the PLL is enabled.
****************************************************************************/
void
DspSetSampleFreq(DspSampleFreqType n_SampleFreq)
{
#if defined(SC14434)
  boolean ll;
  const DspClockCfgEntryType *lp;

  if (!(DSP_CTRL_REG & POWER_DOWN_ADPCM))
  {
    if (DspClkCtrl.SampleFreq != n_SampleFreq)
    {
      // changing the sample-freq when the DIP-ADPCM is active is not
      // allowed!
      Error_RunTimeError( ERROR_DSP_DRIVER );
    }
  }

  lp = FindClockCfg( DspClkCtrl.ClkFreq , n_SampleFreq);
  if (!lp)
  {
    Error_RunTimeError( ERROR_DSP_DRIVER );
    return;
  }

  DspClkCtrl.SampleFreq = n_SampleFreq;

  ll = (CODEC_ADDA_REG & CODEC_ADDA_ADDA_COFF) ? 1:0;

  SETBIT(CODEC_ADDA_REG, CODEC_ADDA_ADDA_COFF);   // digital codec off - maybe not needed ?

  CODEC_DIV_REG = lp->CodecDivReg;
  if ((CODEC_DIV_REG & CODEC_DIV_CLK_SEL_PLL)==0)
  {
    // SYSPLUS matters
    if (TIM_CTRL_REG & TIM_CTRL_SYSPLUS)
    {
      CODEC_DIV_REG = CODEC_DIV_REG*2;
    }
  }

  if (!ll)
  {
    CLRBIT(CODEC_ADDA_REG, CODEC_ADDA_ADDA_COFF);        // digital codec on
  }
#elif defined(SC14480) || defined(SC14488) || defined(SC14441)
  /* to do */
#endif
}



/****************************************************************************
*  FUNCTION: DspGetSampleFreq
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION :  Returns the current sample-frequency - an id not the abs value!
****************************************************************************/
DspSampleFreqType
DspGetSampleFreq(void)
{
  return(   DspClkCtrl.SampleFreq );
}


/****************************************************************************
*  FUNCTION: DspRequestSafeClockShift
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION :
****************************************************************************/
#if defined(SC14434)
static void
DspRequestSafeClockShift(void)
{
  uint16 MailTimerTickSave = MailTimerTick;

  DspClkCtrl.Status.PendingClkShift = TRUE;

  if (DIP_STATUS_REG & BMCRESET)
 //if (DspDrvCtrl.Status.Initialized==0)
  {
    // DSP and MAC is not running yet so just change
    // the clock frequency
    DspSetClockCallBack();
  }
  else
  {
    // DSP and MAC is up and running so request
    // safe MAC-int to enable PLL
    DspSetClockCallBack();
    /* RequestSharedRamSafeInt(DspSetClockCallBack); */

#ifndef PCCOMPILE
    // Wait for interrupt
    while(DspClkCtrl.Status.PendingClkShift)
    {
      // Ensure that deadlock is not entered if protocol callback fails
      if(MailTimerTick > (MailTimerTickSave + DSP_DEAD_LOCK_TICKS))
      {
        // Call callcback function anyway and continue
        DspSetClockCallBack();
        break;
      }
    }
#else
    DspSetClockCallBack();
#endif
  }
}



/****************************************************************************
*  FUNCTION: DspDelayPllVcoSettle
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION : Waits for the PLL VCO frequency to settle
*  REQUIREMENT :
*                428 , 4.1.7, settle delay 0.5ms
*                43X , 4.1.8,    -     -   0.5ms
*
* --------------------------------------------------------------------------
*  LIST-FILE   :
*                            94                volatile uint16 i=0x0FFF;
*    709             \   000094 B05AFF0F      	MOVW	$0xfff, R0
*    710             \   000098 0FD0          	STORW	R0, 0(SP)
*    711              295                while(i--);
*    712             \                     `??ProjLowLevelInit_2`:
*    713             \   00009A 1F90          	LOADW	0(SP), R1
*    714             \   00009C 105B          	MOVW	R1, R0
*    715             \   00009E 9032          	ADDW	$0xffff, R0
*    716             \   0000A0 0FD0          	STORW	R0, 0(SP)
*    717             \   0000A2 0152          	CMPW	$0, R1
*    718             \   0000A4 1B1F          	BNE	`??ProjLowLevelInit_2`:S
*
* INSTR-TIME: (absolute minimum)
*		                 EX
*     LOADW 0(SP),R1  ,  2
*     MOVW	R1, R0       1
*     ADDW	$0xffff, R0  1
*     STORW	R0, 0(SP)    2
*     CMPW	$0, R1       1
*     BNE	             2
*
*     Total 9x FFFh =  36855 cycles  , (1/20Mhz) * 36855 = 1.8ms.  (with 8x , 1.6ms).
*
****************************************************************************/
static void
DspDelayPllVcoSettle(void)
{
  volatile uint16 i=0x0FFF;

  // since we dont know whether the systemtick is running
  // then use a fixed delay

  // Delay
  while(i--) {}
}
#endif



/****************************************************************************
*  FUNCTION: DspSetClock
*
*  INPUTS  : DSP clock-frequency (high/low), DSP sample frequency
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION : Changes the DSP clk/sample-frequency.
*  NOTES       : Don't change the sample-freq when the DIP-ADPCM is active
*
****************************************************************************/
void
DspSetClock( DspClkFreqType n_ClkFreq, DspSampleFreqType n_SampleFreq)
{
#if defined(SC14434)
  const DspClockCfgEntryType *lp;


  lp = FindClockCfg(  n_ClkFreq , n_SampleFreq);
  if (!lp)
  {
    Error_RunTimeError( ERROR_DSP_DRIVER );
    return;
  }


  DspClkCtrl.ClkFreq = n_ClkFreq;

  if (lp->ClkCtrlReg & CLK_CTRL_PLL_SCK)
  {
    // PLL is to be activated/used
    DspClkCtrl.Status.Pll = 1;

    if ( (CLK_CTRL_REG & (CLK_CTRL_PLL_SCK | CLK_CTRL_VCO_ON|CLK_CTRL_CP_ON)) !=
                           (CLK_CTRL_PLL_SCK | CLK_CTRL_VCO_ON|CLK_CTRL_CP_ON)
         )
    {
      // powerup VCO and wait 0,5 msec
      PLL_DIV_REG  = lp->PllDivReg;

      // Power up VCO
      CLK_CTRL_REG |=(CLK_CTRL_VCO_ON|CLK_CTRL_CP_ON); // power up PLL

      DspDelayPllVcoSettle();


      // request safe int to enable PLL
      DspRequestSafeClockShift();
    }
  }
  else
  {
    // no PLL
    DspClkCtrl.Status.Pll = 0;

    if(CLK_CTRL_REG & (CLK_CTRL_PLL_SCK | CLK_CTRL_VCO_ON|CLK_CTRL_CP_ON))
    {
      // request safe int to disable PLL
      DspRequestSafeClockShift();

      // Power down VCO
      CLK_CTRL_REG &=~(CLK_CTRL_VCO_ON|CLK_CTRL_CP_ON); // power down PLL

     //   if (SampleFreq != DSP_SAMPLE_FREQ_8KHZ)
    //    {
          //Only 8 Khz allowed!
    //      Error_RunTimeError( ERROR_DSP_DRIVER );
    //    }

    }
    else
    {
      // PLL is already inactive

      // assume PLL_DIV_REG value is not to be changed
    }
  }

  DspSetSampleFreq(n_SampleFreq);


  PER_DIV_REG = lp->PerDivReg;
#elif defined(SC14480) || defined(SC14488) || defined(SC14441)
    /* to do */
#endif
}

/****************************************************************************
*  End Of File
*****************************************************************************/

