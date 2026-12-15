/****************************************************************************
*  Program/file: dspdrv.c  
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
*  DESCRIPTION: SC14428, common low-level drivers for DSP handling.
*   
****************************************************************************/

/****************************************************************************
*                                  PVCS info                                  
*****************************************************************************

$Author:   MSJ  $
$Date:   Apr 18 2005 10:58:28  $
$Revision:   1.22  $
$Modtime:   Apr 18 2005 09:51:18  $
$Archive:   J:/sw/MODULES/DRIVERS/DSP/SCCOMMON/Common/vcs/dspdrv.c_v  $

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
#include <rdbg.h>
#include <stdio.h>


#include <dspdrv.h>
/* #include <modules\Interfaces\Drivers\Dsp\idspdrv.h> */
#if defined(AVM_PCM_PORT)
#include <ipcm.h>
#include <ipcmdrv.h>
#include <dsp_dat.h>
#endif

#ifdef PCCOMPILE
#define __data20
#else
#include <intrinsics.h>
#endif

#include <serial.h>

#if defined(SC14488) || defined(SC14488) || defined(SC14441)

volatile uint16 tClkDiv = SC144XX_CLK_DIV;
volatile uint16 tClkDivLow = SC144XX_CLK_DIV;

#define SC_ClockDiv           tClkDiv
#define SC_ClockDivLow        tClkDivLow 
#define CRYSTAL_FREQUENCY  10368000L

typedef struct
{
  PllClk_t         nPllClk;
  gDspClkFreq_t    nClkFreq;
  gDspSampleFreq_t nSampleFreq;
  uint8           CPUClkHigh; 

} gDspClkCtrl_t;

typedef struct
{
  struct
  {
    bitfield Unused:6;
    bitfield lDipSync:1;
    bitfield Initialized:1;    
   
  } Status1;  // status for GEN2DSP #1

  struct
  { 
    uint16 Int;
    uint16 IntClearFail;
    uint8  WtfOverflow;
    uint8  IrqOverflow;
  } Cnt;

  gDspClkCtrl_t Clk;

  uint8 ANORM_delay;

} gDspCtrl_t;

typedef struct
{
  gDspClkFreq_t    nDspClk;
  gDspSampleFreq_t nSF;
  PllClk_t         nPllClk;
  uint16           ClkCodecDivReg;

} gDsp_ClkTbl_t;

gDspCtrl_t    gDspCtrl;

const gDsp_ClkTbl_t ClkTbl[] =
{
  {GDSP_CLK_10368,
   GDSP_SAMPLE_FREQ_8KHZ,  
   PLL_CLK_OFF    ,  
   9 /* Codec @  1152/ 8Khz*/ 
  }, 
  {GDSP_CLK_41472,
   GDSP_SAMPLE_FREQ_8KHZ,  
   PLL_CLK_82944  ,  
   9 /* Codec @  1152/ 8Khz */
  },
  {GDSP_CLK_41472,
   GDSP_SAMPLE_FREQ_16KHZ, 
   PLL_CLK_82944  ,  
   (1<<7)|36 /* Codec @  2304/ 16Khz */ 
  },
  {
   GDSP_CLK_82944,
   GDSP_SAMPLE_FREQ_8KHZ , 
   PLL_CLK_165888 , 
   9 /* Codec @  1152/ 8Khz */
  },
  {
   GDSP_CLK_82944,
   GDSP_SAMPLE_FREQ_16KHZ , 
   PLL_CLK_165888 , 
   0xC8    // Codec @ 2304 / 16khz
           // 1100 1000 , 01=DIV2_CLK
            //             1001000 = CODEC_DIV = 48H = 72dec
  },
  {
    GDSP_CLK_UNDEF, 0,0,0
  }
} ;

#if defined(SC14488) || defined(SC14480) || defined(SC14441)
DspRegBank1_t *DspRegBank1 = (DspRegBank1_t *) 0x1027F80;
#endif

/*-------------------------------------------------------------------------------------*\
  wait at least 500us
\*-------------------------------------------------------------------------------------*/
static void WaitPllVcoSettle(void)
{
  volatile uint16 i=0x0FFF;

  // since we dont know whether the systemtick is running
  // then use a fixed delay
    
  // Delay 
  while(i--) {}
}


// wait 2 DIP bit clocks, 1.75us
static void WaitPllOff(void)
{
  volatile uint16 i=0x0FFF;

  // since we dont know whether the systemtick is running
  // then use a fixed delay
    
  // Delay 
  while(i--) {}
}

static void _SET_CODEC_CLK_REG(uint16 n_Value)
{ /* see datasheet p162 note 58, set all CLK_CODEC_*_EN=0 */ 
  /* n_Value |= CLK_CODEC_REG & ~0x3ff; */
  CLK_CODEC_REG = 0;             /* alle enables auf 0 */ 
  CLK_CODEC_REG |= (n_Value & 0x3FF);  /* nur setzen */ 
  CLK_CODEC_REG |=(n_Value & ~0x3FF); /* jetzt neu enable */ 
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void SetCPU_Clk(PllClk_t nPllClk, uint8 high) {
    /*--- Wenn PLL_CLK_UNDEF == nPllClk ---*/
	/*--- 	und high == 0 -> runterschalten im OS_Idle ---*/
	/*--- 	und high == 1 -> Sofort hochschalten ---*/
	/*--- 	und high == 2 -> Sofort runterschalten ---*/ 
    /*--- Wenn PLL_CLK_UNDEF != nPllClk ---*/
	/*--- 	und high == 0 -> sofort umstellen mit vorherigem high-Wert ---*/
	/*--- 	und high != 1 -> sofort hochschalten ---*/
	// note CR16 clock PLL_CLK/2, max allowed CR16 speed is 40Mhz!

  	// SC_ClockDivLow and SC_ClockDiv will be used in DIP-IRQ at ppslotsw.c
	if (PLL_CLK_UNDEF == nPllClk) {
		if (gDspCtrl.Clk.CPUClkHigh == high) return;
		nPllClk = gDspCtrl.Clk.nPllClk;
		gDspCtrl.Clk.CPUClkHigh = (high & 0x01);
	} else if (high == 0) { /* aus PLL_Umschaltung high-Wert erhalten */
		high = (gDspCtrl.Clk.CPUClkHigh | 0x02); /* auf jeden Fall umsetzen */
	} else { /* aus PLL_Umschaltung sofort auf high */
		high = 1;
		gDspCtrl.Clk.CPUClkHigh = 1;
	}

	switch (gDspCtrl.Clk.nPllClk) {
    case PLL_CLK_OFF:
		if (high & 0x01) {
            /*--- SC_ClockDivLow = SC144XX_CLK_DIV; ---*/
			SC_ClockDivLow = 1;
		} else
        /*--- if(EEIR_VAL(PowerParameters)&EEP_ENABLE_DIV_8) ---*/
        {
			SC_ClockDivLow = 0x00;
        /*--- } ---*/
        /*--- else ---*/
        /*--- { ---*/
            /*--- SC_ClockDivLow = 0x04; ---*/
		}
        /*--- SC_ClockDiv = SC144XX_CLK_DIV; ---*/
    	SC_ClockDiv = 1;
	    break;
	case PLL_CLK_82944:
		if (high & 0x01) {
			SC_ClockDivLow = 1;
    		SC_ClockDiv = 1;
		} else {
			SC_ClockDivLow = 0x00;
            /*--- SC_ClockDiv = ((SC144XX_CLK_DIV << 1) & 0x07); ---*/
    		SC_ClockDiv = 1;
		}
		break;
	case PLL_CLK_165888:
		if (high & 0x01) {
			SC_ClockDivLow = 2;
    		SC_ClockDiv = 2;
		} else {
			SC_ClockDivLow = 0x2;
            /*--- SC_ClockDiv = ((SC144XX_CLK_DIV << 1) & 0x07); ---*/
    		SC_ClockDiv = 2;
		}
		break;
	}
	if (high & 0x01) { /* Sofort hochschalten */
		SET_CLK_AMBA_HCLK_DIV(SC_ClockDiv);
	} else if (high) { /* Sofort runterschalten */
		SET_CLK_AMBA_HCLK_DIV(SC_ClockDivLow);
	} else {
		/* runterschalten im os_Idle */
        /*--- SET_CLK_AMBA_HCLK_DIV(SC_ClockDivLow); ---*/
	}
}



 

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
const gDsp_ClkTbl_t * _gDsp_ClkTbl_Lookup(gDspClkFreq_t n_ClkFreq,  gDspSampleFreq_t n_SF)
{
  const gDsp_ClkTbl_t *lpTbl;

  lpTbl = ClkTbl;
  while (lpTbl->nDspClk!=GDSP_CLK_UNDEF)
  {
    if ((lpTbl->nDspClk == n_ClkFreq) && (lpTbl->nSF==n_SF))
    {
      return(lpTbl);
    }
    lpTbl++;
  }
  return(NULL);
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static void _SetupClk_Sync( const gDsp_ClkTbl_t *p_ClkTbl)
{
#if defined(SC14480) || defined(SC14488) || defined(SC14441)
  uint8 bit_clk_pcm_sel = ( ee_id_mode & 0x08 ) != 0;
#endif
  switch (p_ClkTbl->nSF)
  {
    case GDSP_SAMPLE_FREQ_8KHZ:
      DspRegBank1->DSP_MAIN_SYNC1_REG = (DSP_MAIN_SYNC1_SYNC_8KHZ<<DSP_MAIN_SYNC1_DSP_SYNC0_BIT)|
#ifdef USE_SIGMA_DELTA     
                                   (DSP_MAIN_SYNC1_SYNC_32KHZ<<DSP_MAIN_SYNC1_DSP_SYNC1_BIT)|
#else
                                   (DSP_MAIN_SYNC1_SYNC_8KHZ<<DSP_MAIN_SYNC1_DSP_SYNC1_BIT)|
#endif
                                   (DSP_MAIN_SYNC1_SYNC_8KHZ<<DSP_MAIN_SYNC1_DSP_SYNC2_BIT)|
                                   (DSP_MAIN_SYNC1_SYNC_8KHZ<<DSP_MAIN_SYNC1_AD_SYNC_BIT)|
                                   (DSP_MAIN_SYNC1_SYNC_8KHZ<<DSP_MAIN_SYNC1_DA_CLSD_SYNC_BIT)|
#ifdef DEBUG_OUT_TO_CODEC     
                                   (DSP_MAIN_SYNC1_SYNC_32KHZ<<DSP_MAIN_SYNC1_DA_LSR_SYNC_BIT)|
#else
                                   (DSP_MAIN_SYNC1_SYNC_8KHZ<<DSP_MAIN_SYNC1_DA_LSR_SYNC_BIT)|
#endif
                                   (DSP_MAIN_SYNC1_SYNC_8KHZ<<DSP_MAIN_SYNC1_ADC_SYNC_BIT)|      /* FIXME: powerdown */ 
                                   (DSP_MAIN_SYNC1_SYNC_8KHZ<<DSP_MAIN_SYNC1_PCM_SYNC_BIT);
#if defined(SC14480) || defined(SC14488) || defined(SC14441)
      _SET_CODEC_CLK_REG( CLK_CODEC_PCM_EN | ( bit_clk_pcm_sel << 9 ) |
#else
      _SET_CODEC_CLK_REG( CLK_CODEC_PCM_EN |
#endif
                      /*--- CLK_CODEC_DA_LSR_EN| ---*/
                      /*--- CLK_CODEC_AD_EN| ---*/
                      /*--- CLK_CODEC_MAIN_EN| ---*/
                      /*--- CLK_CODEC_DA_CLASSD_EN| ---*/
                      (CLK_CODEC_CLK_SEL_1152<<CLK_CODEC_PCM_SEL_BIT)|
#ifdef DEBUG_OUT_TO_CODEC
                      (CLK_CODEC_CLK_SEL_4608<<CLK_CODEC_LSR_SEL_BIT)|
#else
                      (CLK_CODEC_CLK_SEL_1152<<CLK_CODEC_LSR_SEL_BIT)|
#endif
                      (CLK_CODEC_CLK_SEL_1152<<CLK_CODEC_DA_CLASSD_SEL_BIT)|
                      (CLK_CODEC_CLK_SEL_1152<<CLK_CODEC_AD_SEL_BIT)|
                      (CLK_CODEC_CLK_SEL_1152<<CLK_CODEC_MAIN_SEL_BIT));
      break;
    
    case GDSP_SAMPLE_FREQ_16KHZ:
      DspRegBank1->DSP_MAIN_SYNC1_REG = (DSP_MAIN_SYNC1_SYNC_16KHZ<<DSP_MAIN_SYNC1_DSP_SYNC0_BIT)|
                                       (DSP_MAIN_SYNC1_SYNC_16KHZ<<DSP_MAIN_SYNC1_DSP_SYNC1_BIT)|
                                       (DSP_MAIN_SYNC1_SYNC_16KHZ<<DSP_MAIN_SYNC1_DSP_SYNC2_BIT)|
                                       (DSP_MAIN_SYNC1_SYNC_16KHZ<<DSP_MAIN_SYNC1_AD_SYNC_BIT)|
                                       (DSP_MAIN_SYNC1_SYNC_16KHZ<<DSP_MAIN_SYNC1_DA_CLSD_SYNC_BIT)|
                                       (DSP_MAIN_SYNC1_SYNC_16KHZ<<DSP_MAIN_SYNC1_DA_LSR_SYNC_BIT)|
                                       (DSP_MAIN_SYNC1_SYNC_16KHZ<<DSP_MAIN_SYNC1_ADC_SYNC_BIT)|
                                       (DSP_MAIN_SYNC1_SYNC_PD<<DSP_MAIN_SYNC1_PCM_SYNC_BIT);     
      
#if defined(SC14480) || defined(SC14488) || defined(SC14441)
      _SET_CODEC_CLK_REG( CLK_CODEC_PCM_EN | ( bit_clk_pcm_sel << 9 ) |
#else
      _SET_CODEC_CLK_REG( CLK_CODEC_PCM_EN |
#endif
                         /*--- CLK_CODEC_DA_LSR_EN| ---*/
                         /*--- CLK_CODEC_AD_EN| ---*/
                         /*--- CLK_CODEC_MAIN_EN| ---*/
                         /*--- CLK_CODEC_DA_CLASSD_EN| ---*/
                        (CLK_CODEC_CLK_SEL_2304<<CLK_CODEC_PCM_SEL_BIT)|
                        (CLK_CODEC_CLK_SEL_2304<<CLK_CODEC_LSR_SEL_BIT)|
                        (CLK_CODEC_CLK_SEL_2304<<CLK_CODEC_DA_CLASSD_SEL_BIT)|
                        (CLK_CODEC_CLK_SEL_2304<<CLK_CODEC_AD_SEL_BIT)|
                        (CLK_CODEC_CLK_SEL_1152<<CLK_CODEC_MAIN_SEL_BIT));
      break;
  }
#ifndef USE_SIGMA_DELTA     
  DspRegBank1->DSP_INT_PRIO1_REG = 0x0773;  /*  give PCM_FSC prio 2 */ 
#endif
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static void _SetupClk_Pll( const gDsp_ClkTbl_t *p_ClkTbl)
{
  register uint16 w;
  
  if ( gDspCtrl.Clk.nPllClk == p_ClkTbl->nPllClk)
  {
    return;
  }
  /*--- w = __GET_PROCESSOR_REGISTER(Reg_PSR); ---*/

  /*--- DISABLE_INTERRUPTS; ---*/ 
  SET_CLK_AMBA_MEM_STROBE(0);  // "safe" value 
  CLK_PLL_CTRL_REG &= ~CLK_PLL_CTRL_PLL_CLK_SEL; // PLL off, XTAL mode
  CR16_NOP();  
  CR16_NOP();  
  CR16_NOP();  
  CR16_NOP();  
  CR16_NOP();  
  WaitPllOff();
  CLK_PLL_CTRL_REG  = CLK_PLL_CTRL_DYN_SW;  // HF_SEL=0!
#if defined(USE_SIGMA_DELTA)
  CLK_CODEC_DIV_REG = 72 | ( 1 << 7 );
#else
  CLK_CODEC_DIV_REG = 9;
#endif
  MEM_CONFIG_REG    = 0; // no wait cycles for flash access 
  CLK_PER_DIV_REG   = 9;
  CLK_PER10_DIV_REG = (1 << 5)|1; /* setup divider for SPI max. 41MHz */ 

  CLK_DSP_REG=CLK_DSP_CLK_DSP_EN|1;   // divide "XTAL or PLL/2" by 1

  gDspCtrl.Clk.nPllClk = p_ClkTbl->nPllClk;
  switch (p_ClkTbl->nPllClk)
  {
    case PLL_CLK_OFF:       
	  SetCPU_Clk(p_ClkTbl->nPllClk, 1);
      SET_CLK_AMBA_MEM_STROBE(1); // recommended value for PLL off
      break;


    case PLL_CLK_82944:
      /*--- CLK_PER10_DIV_REG = (2 << 5)|1; ---*/ /* setup divider for SPI max. 41MHz */ 
	  SetCPU_Clk(p_ClkTbl->nPllClk, 1);
      //CLK_PLL_DIV_REG   = 0x001D; // PLL @ 80 Mhz , sitel source example+mdl2code output
      CLK_PLL_DIV_REG   = 0x0004; // PLL @ 80 Mhz , recommended value in datasheet
 
#if !defined(USE_SIGMA_DELTA)
      CLK_CODEC_DIV_REG = p_ClkTbl->ClkCodecDivReg;
#endif
      CLK_PLL_CTRL_REG = (CLK_PLL_CTRL_DYN_SW | CLK_PLL_CTRL_HF_SEL | CLK_PLL_CTRL_VCO_ON | CLK_PLL_CTRL_CP_ON) |
                          (8<<CLK_PLL_CTRL_PLL_DIP_DIV_BIT)  // DIP clock @ 10.368
                          ;
      WaitPllVcoSettle();

      MEM_CONFIG_REG  = 1;   // Insert wait cycles for flash access  
      CLK_PLL_CTRL_REG |= CLK_PLL_CTRL_PLL_CLK_SEL; // PLL on

      SET_CLK_AMBA_MEM_STROBE(2); // recommended value for PLL @ 80Mhz

      break;


    case PLL_CLK_165888:
      /*--- CLK_PER10_DIV_REG = (3 << 5)|1; ---*/ /* setup divider for SPI max. 27MHz */ 
#ifdef USE_SIGMA_DELTA
      CLK_PER10_DIV_REG = (3 << 5)|1; /* SPI clk = 1728 * 8 = 82944 / ( 3 * 2 ) */ 
#endif
   
#ifndef USE_SIGMA_DELTA
	  SetCPU_Clk(p_ClkTbl->nPllClk, 1);
#else
	  SetCPU_Clk(p_ClkTbl->nPllClk, 0);
#endif

      CLK_PLL_DIV_REG   = 0x001C; // PLL @ 165.888 Mhz
 
#if !defined(USE_SIGMA_DELTA)
      CLK_CODEC_DIV_REG = p_ClkTbl->ClkCodecDivReg;
#endif

      CLK_PLL_CTRL_REG = (CLK_PLL_CTRL_DYN_SW | CLK_PLL_CTRL_HF_SEL | CLK_PLL_CTRL_VCO_ON | CLK_PLL_CTRL_CP_ON) |
                          (0<<CLK_PLL_CTRL_PLL_DIP_DIV_BIT)  // DIP clock @ 10.368
                                                             // note : 0 is divide by 16!
                          ;
      MEM_CONFIG_REG  = 1;   // Insert wait cycles for flash access   
      WaitPllVcoSettle();

      CLK_PLL_CTRL_REG |= CLK_PLL_CTRL_PLL_CLK_SEL; // PLL on
      SET_CLK_AMBA_MEM_STROBE(4); // recommended value for PLL @ 165Mhz 
      break;
  }
  /*--- __SET_PROCESSOR_REGISTER(Reg_PSR,w); ---*/
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void gDsp_SetClkFreq( gDspClkFreq_t n_ClkFreq,  gDspSampleFreq_t n_SampleFreq)
{
  const gDsp_ClkTbl_t *lpTbl;

  if (( gDspCtrl.Clk.nClkFreq == n_ClkFreq ) && ( gDspCtrl.Clk.nSampleFreq == n_SampleFreq ))
  {
    return;
  }
  gDspCtrl.Clk.nClkFreq    = n_ClkFreq;
  gDspCtrl.Clk.nSampleFreq = n_SampleFreq;
  /* something has changed */ 

  {
  lpTbl=_gDsp_ClkTbl_Lookup(n_ClkFreq,n_SampleFreq);
  /* lpTbl=_gDsp_ClkTbl_Lookup(GDSP_CLK_41472,GDSP_SAMPLE_FREQ_8KHZ); */
  if (lpTbl==NULL)
  {
    ASSERT( 0 );  
    return;
  }
  _SetupClk_Pll(lpTbl);
  _SetupClk_Sync(lpTbl);
  }
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void gDsp_SetClkMode(gDspClkMode_t n_Mode)
{

  DspRegBank1->DSP_MAIN_CTRL_REG &= 0xffCF;  /* reset DSP_MAIN_CTRL */ 

  switch (n_Mode)
  {
 
    case GDSP_CLK_MODE_ANORM_PRESET:
 
      if (gDspCtrl.Status1.lDipSync)
      {
        break; // already in-sync
      }
      CLK_CODEC_REG |= (CLK_CODEC_DA_LSR_EN| CLK_CODEC_AD_EN| CLK_CODEC_MAIN_EN| CLK_CODEC_DA_CLASSD_EN);
      CLK_AMBA_REG |= CLK_AMBA_MCRAM1_EN;  // micro-code RAM1 interface on
      DspRegBank1->DSP_CTRL_REG |= DSP_CTRL_DSP_EN | DSP_CTRL_DSP_CLK_EN; // power-up DSP

      DspRegBank1->DSP_MAIN_CTRL_REG |= (DSP_MAIN_CTRL_MCNTR_RESET<<DSP_MAIN_CTRL_MCNTR_BIT)|
                                        gDspCtrl.ANORM_delay;
      CR16_NOP();  // not needed
      CR16_NOP();  // not needed
      CR16_NOP();  // not needed
      
      DspRegBank1->DSP_MAIN_CTRL_REG |= (DSP_MAIN_CTRL_MCNTR_ANORM<<DSP_MAIN_CTRL_MCNTR_BIT)|
                                        gDspCtrl.ANORM_delay ;
      gDspCtrl.Status1.lDipSync=1;
      break;

    case GDSP_CLK_MODE_FREERUN:
      CLK_CODEC_REG |= (CLK_CODEC_DA_LSR_EN| CLK_CODEC_AD_EN| CLK_CODEC_MAIN_EN| CLK_CODEC_DA_CLASSD_EN);
      CLK_AMBA_REG |= CLK_AMBA_MCRAM1_EN;  // micro-code RAM1 interface on
      DspRegBank1->DSP_CTRL_REG |= DSP_CTRL_DSP_EN | DSP_CTRL_DSP_CLK_EN; // power-up DSP
      DspRegBank1->DSP_MAIN_CTRL_REG |= (DSP_MAIN_CTRL_MCNTR_FREERUN<<DSP_MAIN_CTRL_MCNTR_BIT)|
                                        gDspCtrl.ANORM_delay;
      /* DspRegBank1->DSP_MAIN_SYNC0_REG =0x0;  */
      break;

    case GDSP_CLK_MODE_OFF:
    default:
      DspRegBank1->DSP_MAIN_CTRL_REG |= (DSP_MAIN_CTRL_MCNTR_RESET<<DSP_MAIN_CTRL_MCNTR_BIT)|
                                        gDspCtrl.ANORM_delay;
      gDspCtrl.Status1.lDipSync=0;

      DspRegBank1->DSP_MAIN_SYNC0_REG =0xFFFF; // adpcm on/off is handled by the adpcm audio-unit so
                                               // this is just for safety reasons. DSP is set off so 
                                               // can just as well disable the RAMIO interface.

      DspRegBank1->DSP_CTRL_REG &=~DSP_CTRL_DSP_EN; // power-down DSP

      CLK_AMBA_REG &= ~CLK_AMBA_MCRAM1_EN;  // micro-code RAM1 interface off
      CLK_CODEC_REG &= ~(CLK_CODEC_DA_LSR_EN| CLK_CODEC_AD_EN| CLK_CODEC_MAIN_EN| CLK_CODEC_DA_CLASSD_EN);
      break;

  }
}


#endif


/****************************************************************************
* Types
****************************************************************************/

extern uint16 _dsp_scp_code;  /* see dsp_prg.s45 */ 
extern uint16 _dsp_scp_loop;
extern uint16 _dsp_scp_end;
extern uint16 _dsp_irq_table;
/****************************************************************************
* Variables/Const
***************************************************************************/

volatile DspDrvCtrlType DspDrvCtrl; // DSP driver control

/****************************************************************************
* Implementation
****************************************************************************/

/****************************************************************************
*  FUNCTION: DspIsGenDspOverflow
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION :  
****************************************************************************/
boolean 
DspIsGenDspOverflow(void)
{
  return(DspDrvCtrl.Status.GenDspOverflow); 
}

/****************************************************************************
* Init
****************************************************************************/

#ifdef POTS_CHIP_INTEGRATION
#ifndef SC14441
#error to be implemented for other chips than SC14441
#endif
/*-------------------------------------------------------------------------------------*\
 * IA3223                                      SC14441
 * POTS_CS             input, low active    -> QSPI_CS mapped to SPI_EN/P0[4]
 * POTS_SCLK           input                -> QSPI_SCK mapped to SPI_CLK/P0[5] 
 * POTS_DIN            input                -> QSPI_IO0 mapped to SPI_DO/P0[6]
 * POTS_DOUT           output               -> QSPI_IO1 mapped to SPI_DI/P0[7]
 * POTS_LINESTAT       output               -> P1[1]/INT1
 * POTS_OFHK           input                -> P1[2]/INT2
 * POTS_VREF           input                -> VREFP
 *
 * programming the chip is done by SPI
 *
\*-------------------------------------------------------------------------------------*/
/* data sent initially to chip */ 
static const uint8 pots_ctrl_init[] = 
{   /* NOTE: reseved bits must be 0 */ 
    ( 0x00 | 0x0 ),    /* control: onhook | LACT | Low-gain Caller ID, Normal transmit gain | Not power down */ 
    ( 0x10 | 0x6 ),    /* Line side programming MSB: LP5 | LP4 --> normal transmit voltage  */ 
    ( 0x20 | 0x0 ),    /* Line side programming LSB: LP3,2,0 == 100 --> TBR21, Australia or China complex impedance*/ 
    ( 0x30 | 0x5 ),    /* Thresholds:  LTH1,LTH0 == 01 -> 30 ±10V, RTH1,RTH0 == 01 --> 12.5V/25V Ring Threshold */ 
    ( 0x50 | 0x0 ),    /* F2 F1 F0 == 000 -> internal clock */ 
};
/*-------------------------------------------------------------------------------------*\
 * returns number of verify errors
\*-------------------------------------------------------------------------------------*/
static uint8 pots_ctrl_write( const uint8 *p_ctrl_data, uint8 n_bytes )
{
    uint8 i;
#ifndef NO_POTS_VERIFY
    static uint8 n_verify_errors = 0;  /* fixme: not static */ 
#endif
    register uint16 w = __get_processor_register(Reg_PSR); 

    DisableInterrupt( );
    /* 
     * programming POTS chip  via SPI ..
     */ 
    P0_DIR_REG_bit.Px_4_DIR = 1; /* input */ 
    P0_DATA_REG_bit.Px_4_DATA = 1;
    P0_MODE_REG_bit.P0_7_MODE = 1;  /* SPI_DI  */ 
    P0_MODE_REG_bit.P0_6_MODE = 1;  /* SPI_DO  */ 
    P0_MODE_REG_bit.P0_5_MODE = 1;  /* SPI_CLK */ 
    PAD_CTRL_REG_bit.P04567_OD = 0;
    P0_DIR_REG_bit.Px_7_DIR = 2; /* input, pull down */ 
    P0_DATA_REG_bit.Px_5_DATA = 1;
    P0_DIR_REG_bit.Px_4_DIR = 3; /* output */ 
    P0_DIR_REG_bit.Px_5_DIR = 3; /* output */ 
    P0_DIR_REG_bit.Px_6_DIR = 3; /* output */ 
    P0_MODE_REG_bit.P0_4_MODE = 0;  /* output /POTS_CS */ 

    SPI_CTRL_REG_bit.SPI_CLK = 3; /* (PLL/2) / (PER_DIV20 * 14) */ 
    SPI_CTRL_REG_bit.SPI_SMN = 0;   /* master */ 
    /* mode selection */ 
    SPI_CTRL_REG_bit.SPI_WORD = 0;  /* 8 bits */ 
    SPI_CTRL_REG_bit.SPI_POL = 1; /* clk initially high */ 
    SPI_CTRL_REG_bit.SPI_PHA = 1; /* 0 -> 1 flanke benutzt */ 
    SPI_CTRL_REG_bit.SPI_MINT = 0; /* disable SPI int to ICU */ 
    SPI_CTRL_REG1_bit.SPI_FIFO_MODE = 3; /* no FIFO */ 
    SPI_CTRL_REG1_bit.SPI_PRIORITY = 1; /* high priority */ 
    SPI_CTRL_REG_bit.SPI_ON = 1;   /* activate SPI */ 

    /* output data */ 
    i = 0;
    while ( i < n_bytes )
    {
        P0_DATA_REG_bit.Px_4_DATA = 0;  /* output /POTS_CS active */ 
        SPI_RX_TX_REG0 = p_ctrl_data[i++] & 0x7f; /* bit7 == 0 -> write */ 
        while ( SPI_CTRL_REG_bit.SPI_INT_BIT == 0 );
        SPI_CLEAR_INT_REG = 0;
        P0_DATA_REG_bit.Px_4_DATA = 1;  /* output /POTS_CS inactive */ 
        for ( uint8 j=0; j<50; j++ ) ;
    }
#ifndef NO_POTS_VERIFY
    n_verify_errors = 0;
    i = 0;
    while ( i < n_bytes )
    {
        P0_DATA_REG_bit.Px_4_DATA = 0;  /* output /POTS_CS active */ 
        SPI_RX_TX_REG0 =  ( p_ctrl_data[i] & 0x70 ) | 0x80;  /* bit7 == 1 -> read */ 
        while ( SPI_CTRL_REG_bit.SPI_INT_BIT == 0 ) ;
        SPI_CLEAR_INT_REG = 0;
        if ((( p_ctrl_data[i] & 0xf0 ) >> 4 ) == 2 ) {
            if (( SPI_RX_TX_REG0 & 0xd ) != ( p_ctrl_data[i] & 0xd )) n_verify_errors++;
        } else {
            if (( SPI_RX_TX_REG0 & 0xf ) != ( p_ctrl_data[i] & 0xf )) n_verify_errors++;
        }
        i++;
        P0_DATA_REG_bit.Px_4_DATA = 1;  /* output /POTS_CS inactive */ 
        for ( uint8 j=0; j<50; j++ ) ;
    }
#endif
    P0_DIR_REG_bit.Px_4_DIR = 1; /* input pull up, deactivate cs for pots chip */ 
    SPI_CTRL_REG_bit.SPI_ON = 0;
    __set_processor_register(Reg_PSR,w);
#ifndef NO_POTS_VERIFY
    return n_verify_errors;
#else
    return 0;
#endif
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void pots_init( void )
{
    P1_DIR_REG_bit.Px_1_DIR = DIR_INPUT_PULLDOWN;   /* LINESTAT, 0 --> No change in line-in-use status */ 
    P1_DIR_REG_bit.Px_3_DIR = DIR_INPUT_PULLDOWN;   /* rng, 0 --> Voltage below ring threshold */ 
    P1_DIR_REG_bit.Px_4_DIR = DIR_INPUT_PULLUP;     /* LIU, 0 --> Voltage above LIU threshold */
    P1_DIR_REG_bit.Px_5_DIR = DIR_INPUT_PULLDOWN;     /* LP, 0 --> Line reversed, but pulldown  */ 

    P0_DIR_REG_bit.Px_3_DIR = 3;  /* POTS_OFHK mit open drain */ 
    PAD_CTRL_REG_bit.P023_OD = 1;
   
    if ( pots_ctrl_write( pots_ctrl_init, sizeof( pots_ctrl_init ))) {
        PRINTF( "POTS: error initializing POTS\n" );
    }
}
#endif

#ifdef USE_SIGMA_DELTA

extern __no_init uint16 wait_sigma_delta_startup;

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void spi_init_early( void )
{
    wait_sigma_delta_startup = 3;  /* setup synchron. between DSP and SPI */ 
}
/*-------------------------------------------------------------------------------------*\
 * SPI is used at init to setup POTS chip (Integration) and afterwards to output 
 * sigma delta output from DSP
\*-------------------------------------------------------------------------------------*/
void spi_init( void )
{ /* SPI1 used ( supports DMA ) */

    /* setup clock, * basic rate: [1728000|864000] = 32 kHz * [54|27]
     * DSP outputs one byte for every sigma-delta output bit: 1728 * 8 = 13824 kHz
     * SPI clock is output of PER20_DIV / [2,4,8,14] = 82944 / 3 * [2|4] = [13824|6912]
     */ 
    /* PER20_DIV = 3 -> /3 is set in _SetupClk_Pll() */ 
#ifdef SIGMA_DELTA_RATE_LOW
    SPI_CTRL_REG_bit.SPI_CLK = 1; /* (PLL/2) / (PER_DIV20 *4) */ 
#else 
    SPI_CTRL_REG_bit.SPI_CLK = 2; /* (PLL/2) / (PER_DIV20 *2) */
#endif
    /* master / slave */ 
    SPI_CTRL_REG_bit.SPI_SMN = 0;   /* master */ 
    /* mode selection */ 
    SPI_CTRL_REG_bit.SPI_WORD = 0;  /* 8 bits */ 
    SPI_CTRL_REG_bit.SPI_POL = 1; /* clk initially high */ 
    SPI_CTRL_REG_bit.SPI_PHA = 0; /* 1 -> 0 flanke benutzt */ 
    SPI_CTRL_REG_bit.SPI_MINT = 1; /* disable SPI int to ICU */ 
    SPI_CTRL_REG1_bit.SPI_FIFO_MODE = 2; /* write only mode */ 
    SPI_CTRL_REG1_bit.SPI_PRIORITY = 1; /* high priority */ 
#ifdef SC14441
#if 0   /* output SPI to pin SPI_DO */ 
    /* SPI outputs P0[6]/SPI_DO, P0[5]/SPI_CLK */
    P0_MODE_REG_bit.P0_6_MODE = 1;
    P0_MODE_REG_bit.P0_5_MODE = 1;
    PAD_CTRL_REG_bit.P04567_OD = 0;
    P0_DIR_REG_bit.Px_6_DIR = 3; /* output */ 
    P0_DIR_REG_bit.Px_5_DIR = 3; /* output */ 
#else
    /* POTS_TX -> QSPI_IO0 */ 
    QSPIC_GP_REG_bit.SWITCH_QSPI_SPI = 1;       /* SPIx pins are mapped to QSPI */ 
    QSPIC_GP_REG_bit.SWITCH_SPI1_SPI2 = 0;      /* SPI 1 is mapped to QSPI */ 
    QSPIC_GP_REG_bit.QSPI_PIN_CUR = 0;          /* 4 mA */ 
#endif
#else
#error defined for SC14441 only
#endif
    /* SP1 DMA TX */ 
    DMA1_A_STARTL_REG = ( uint16 )((( uint32 )( &spi_dma_tx_buf[0] )) & 0xffff );
    DMA1_A_STARTH_REG = ( uint16 )(((( uint32 )( &spi_dma_tx_buf[0] )) >> 16 ) & 0xffff );
    DMA1_B_STARTL_REG = ( uint16  )((( uint32 ) &SPI_RX_TX_REG0 ) & 0xffff );
    DMA1_B_STARTH_REG = ( uint16 )(((( uint32 ) &SPI_RX_TX_REG0 ) >> 16 ) & 0xffff );
    DMA1_LEN_REG = SPI_DMA_TX_BUF_SIZE-1;

    DMA1_CTRL_REG_bit.DMA_ON = 0;    /* keep off */ 
    DMA1_CTRL_REG_bit.BW     = 0;    /* 8 bits */ 
    DMA1_CTRL_REG_bit.DINT_MODE = 0; /* no interrupt from DMA channel */ 
    DMA1_CTRL_REG_bit.DREQ_MODE = 1; /* DMA triggered immediatly */ 
    DMA1_CTRL_REG_bit.BINC = 0;      /* no autoincr. of dest. addr. */ 
    DMA1_CTRL_REG_bit.AINC = 1;      /* enable autoincr. by BW of source addr. */ 
    DMA1_CTRL_REG_bit.CIRCULAR = 1;  /* circular mode, addr. range is transferred repeatedly  */ 
    DMA1_CTRL_REG_bit.DMA_PRIO = 3;  /* highest prio */ 
    DMA1_CTRL_REG_bit.DMA_IDLE = 0;  /* ??? */ 
    DMA1_CTRL_REG_bit.DMA_INIT = 0;  /* normal operation A1->B1, A2->B2 */ 

    DspRegBank1->DSP_INT_PRIO1_REG = 0x0777;
    RESET_INT_PENDING_REG = SPI_INT_PEND;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void spi_start( void )
{
    /* enable 32 kHz interrupt on DSP */ 
#ifdef DSP_NESTED_INTS
    DspRegBank1->DSP_INT_PRIO1_REG = 0x0731;
#else
    DspRegBank1->DSP_INT_PRIO1_REG = 0x0713;    /* Bit0..2: DSP_INT2_PRIO=PCM_SYNC < BIT 4..6: DSP_SYNC1 */
#endif
    /* wait until first interrupt is completed -> first block of sigma delta ouput data is generated */ 
    while ( wait_sigma_delta_startup ) 
        ;
    DMA1_CTRL_REG_bit.DMA_ON = 1;   /* is switched on in sync. with dsp */ 
    SPI_CTRL_REG_bit.SPI_ON = 1;   /* activate SPI */ 
}
#endif /* USE_SIGMA_DELTA */ 
/****************************************************************************
*  FUNCTION: DspInit
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: First part of the DSP initialization. Carries out the first 
*               five steps of the startup-sequence (AN-D-60, v1.0, p109)
*---------------------------------------------------------------------------
* 
*        - STOP DIP - InitIO()
*        - CODEC_ADDA_REG.ADDA_COFF=1, GENDSP_PD=1
*  [1]   - Clear the DSP-RAM (DspParamRam).
*        - Load the SCP-program into DSP-RAM
*        - Initialize DSP-RAM with initialization-values - DspInitData()
*  [2]   - Set DSP_ADDR_REG
*        - Deactivate all DSP-blocks
* [3+4]  - call DspCfgInit(), project specific DSP-parameter initialization +
*          initialization of the PCM control registers if the PCM interface 
*          is used     
*  [3]   - CODEC_ADDA_REG.ADDA_COFF=1, GENDSP_PD=1
*  [5]   - Initialize PCM0_CTRL_REG so that the PCM interface is in master mode 
*
******************************************************************************/
extern void pcmdrv_hw_init( void );
void DspInit(boolean BmcReset) @ "LOWLEVELINIT"
{
#if defined(SC14434)
  uint16 i;
#endif
  
  /*--- PRINTF( "{DspInit}\n" ); ---*/

  if(BmcReset)
  {
    DIP_CTRL_REG = BMCRESET;   // stop BMC before Dsp initialisation 
  }

#if defined(SC14434)
  CODEC_ADDA_REG |=  CODEC_ADDA_ADDA_COFF; // power-down digital codec part 
  DSP_CTRL_REG |= (POWER_DOWN_GENDSP|POWER_DOWN_CODEC);       // power-down GENDSP+CODEC
#elif defined(SC14480) || defined(SC14488) || defined(SC14441)
  DspRegBank1->DSP_CTRL_REG &= ~DSP_CTRL_DSP_EN;       // power-down GENDSP
  CODEC_ADDA_REG |= 3;  /* DA_PD, AD_PD ( DA/AD PD ) ToDo: restlichen Codec in Powerdown */ 
#endif                     

#if defined(SC14434)
  i = DSP_STATUS_REG;                    // Clear DSP status register
  DSP_STATUS_REG = 0x0000;               // Clear DSP status register 
#elif defined(SC14480) || defined(SC14488) || defined(SC14441)
  DspRegBank1->DSP_INT_REG = 0xffff;
#endif
  pcmdrv_hw_init();
  
  dsp_init_alg();

  /* point 2 in chapter 4.32.2 of [1] */
  /* The DSP registers */
  /* This is a difference of pointers to 16 bit entities, so it is already
     divided by two from the byte difference. */

#if defined(SC14434)
  DSP_ADDR_REG = (uint16)((&_dsp_scp_loop - DSP_SHARED_RAM_BASE) & 0x00001fffL);
#elif defined(SC14480) || defined(SC14488) || defined(SC14441)
  DspRegBank1->DSP_PC_START_REG = (uint16)(((uint16 __data24 *)&_dsp_scp_loop - DSP_MCRAM_BASE)+0x0000); /* relative to the Micro Code RAM Address */ 
#endif

//
// power-down digital codec and
// GENDSP+CODEC
//
#if defined(SC14434)
  /* FIXME: das gleiche nochmal?, siehe oben */ 
  CODEC_ADDA_REG |=  CODEC_ADDA_ADDA_COFF; // power-down digital codec part 
  DSP_CTRL_REG |= (POWER_DOWN_GENDSP|POWER_DOWN_CODEC);       // power-down GENDSP+CODEC

  DspSetClock(DSP_CLK_FREQ_40MHZ,DSP_SAMPLE_FREQ_8KHZ);  /* OPTIMIZE SIZE: Function is called once only */ 
  /* DspCfgInit();      // project-specific initialization of DSP-parameter RAM, PCM0_CTRL_REG and  */
                     // the PCM interface 
 if ( ((CODEC_ADDA_REG & CODEC_ADDA_ADDA_COFF)==0)||
       (DSP_CTRL_REG & (POWER_DOWN_GENDSP|POWER_DOWN_CODEC))!=(POWER_DOWN_GENDSP|POWER_DOWN_CODEC))
  {
    // in case DspCfgInit fools around ie. has powered up the digital codec or
    // GENDSP+CODEC make a runtime error !
    Error_RunTimeError( ERROR_DSP_DRIVER );
  }
#elif defined(SC14480) || defined(SC14488) || defined(SC14441)

#endif

  DspDrvCtrl.Status.Initialized=1;
}

/****************************************************************************
*  FUNCTION: DspStartup
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: Second part of the DSP initialization. Carries out the last 
*               steps of the startup-sequence (AN-D-60, v1.0, p109)
*
*  NOTE!!!!  : Call this function from init_StartInterrupts() or later !!!!! 
*
*---------------------------------------------------------------------------
* 
*  [6]  - Set DSP_INT_PRIO =  DSP_INTERRUPT_PRIORITY
*       - RESET_INT_PENDING_REG = CLR_DSP_INT_PENDING
*  [7]  - Clear the DSP_STATUS_REG
*  [8]  - Power up the GENDSP
*  [9]  - Power up the Digital CODEC.
*       
*       - CODEC_VREF_REG|=(CODEC_VREF_VBUF_INIT|CODEC_VREF_AGND_INIT);  
****************************************************************************/
void
DspStartup(void) @ "LOWLEVELINIT_2"
{
#if defined(SC14434)
  SET_DSP_INT_PRIO(DSP_INTERRUPT_PRIORITY);

  CLEAR_PENDING_DSP_INTERRUPT;

  // enable the overflow interrupts
  DSP_INT_MASK_REG |= DSP_OVERFLOW_INT
#if defined(AVM_PCM_PORT)
  | DSP_PCM_TX_INT | DSP_PCM_RX_INT 
#endif
#if defined(CATIQ)
  | DSP_WDB_FROM_PCM_INT | DSP_WDB_TO_PCM_INT 
#endif
#if defined(USE_DTMF_GEN)
  | DSP_TONEGEN1_INT
#endif
  ;

#if defined(AVM_PCM_PORT)
  DSP_CTRL_REG &= ~(POWER_DOWN_GENDSP);    // power-up GENDSP
#else
  DSP_CTRL_REG &= ~(POWER_DOWN_GENDSP|POWER_DOWN_CODEC);    // power-up GENDSP+CODEC
  /* DSP_CTRL_REG &= ~(POWER_DOWN_CODEC);    // power-up GENDSP+CODEC */
#endif

  /* DspCfgStartup();   */

  DSP_CTRL_REG &= ~(
#if !defined(AVM_PCM_PORT)
                    POWER_DOWN_CODEC  |
#endif
                    POWER_DOWN_ADPCM0 |
                    POWER_DOWN_ADPCM1 |
#if defined(SC14434) 
                    POWER_DOWN_ADPCM2 |
                    POWER_DOWN_ADPCM3
#else
                    POWER_DOWN_PCM_0
#endif
    );

  if ((DSP_CTRL_REG&POWER_DOWN_GENDSP)==0)
  {
     // GENDSP still powered up, meaning that DspCfgStartup wants it
     // to be powered up - usually this is the case in the FP where
     // power-consumption does not matter 
         
     //
     // Power-up digital codec part 
     //
     // Note: CODEC_ADDA_ADDA_COFF = 0  + at least one of the _PD bits mentioned in AN-D-77
     //       note 2.  
     // 

     CODEC_ADDA_REG &= ~(CODEC_ADDA_ADDA_COFF|CODEC_ADDA_DA_PD|CODEC_ADDA_AD_PD|CODEC_ADDA_REFINT_PD); 
  }
  else
  {
    // GENDSP powered down by DspCfgStartup so dont powerup 
    // the digital codec  - usually this is the case in the 
    // PP in order to reduce power-consumption
  }                                            

  // set VBUF_INIT and AGND init to normal operation (datasheet v0.50, p109)
  CODEC_VREF_REG|=(CODEC_VREF_VBUF_INIT|CODEC_VREF_AGND_INIT);   

#elif defined(SC14480) || defined(SC14488) || defined(SC14441)

  SET_DSP_INT_PRIO(DSP_INTERRUPT_PRIORITY);

  CLEAR_PENDING_DSP_INTERRUPT;

  // enable the overflow interrupts
  DspRegBank1->DSP_INT_MASK_REG |= DSP_OVERFLOW_INT
#if defined(AVM_PCM_PORT)
  | DSP_PCM_TX_INT | DSP_PCM_RX_INT 
#endif
#if defined(CATIQ)
  | DSP_WDB_FROM_PCM_INT | DSP_WDB_TO_PCM_INT 
#endif
#if defined(USE_DTMF_GEN)
  | DSP_TONEGEN1_INT
#endif
  ;
  CLK_DSP_REG=CLK_DSP_CLK_DSP_EN|1;   // divide "XTAL or PLL/2" by 1
#if defined(AVM_PCM_PORT)
  DspRegBank1->DSP_CTRL_REG |= DSP_EN;    // power-up GENDSP
#else
#error not set
  /* DSP_CTRL_REG &= ~(POWER_DOWN_GENDSP|POWER_DOWN_CODEC);    // power-up GENDSP+CODEC */
#endif

  if ( DspRegBank1->DSP_CTRL_REG & DSP_EN )
  {  /* FIXME: richtig? */ 
     // GENDSP still powered up, meaning that DspCfgStartup wants it
     // to be powered up - usually this is the case in the FP where
     // power-consumption does not matter 
         
     //
     // Power-up digital codec part 
     //
     // Note: CODEC_ADDA_ADDA_COFF = 0  + at least one of the _PD bits mentioned in AN-D-77
     //       note 2.  
     // 
     CODEC_ADDA_REG &= ~(CODEC_ADDA_DA_PD|CODEC_ADDA_AD_PD|CODEC_ADDA_AUTO_SYNC); 
  }
  else
  {
    // GENDSP powered down by DspCfgStartup so dont powerup 
    // the digital codec  - usually this is the case in the 
    // PP in order to reduce power-consumption
  }  

  // set VBUF_INIT and AGND init to normal operation (datasheet v0.50, p109)
  CODEC_VREF_REG &= ~CODEC_VREF_VREF_INIT; /* see: AN-D-135, 10.3.2 Recommended baseband settings */ 

  DspRegBank1->DSP_MAIN_CTRL_REG = 0x0400;  /* PCM_DOMAIN = extern */ 

#ifndef USE_SIGMA_DELTA
  gDsp_SetClkFreq( GDSP_CLK_41472, GDSP_SAMPLE_FREQ_8KHZ );
#else
  gDsp_SetClkFreq( GDSP_CLK_82944, GDSP_SAMPLE_FREQ_8KHZ );
#endif
  gDsp_SetClkMode( GDSP_CLK_MODE_FREERUN );

    /* Mic offset compensation */
    uint16 w = CODEC_MIC_REG;

    dsp_ab_ctrl_data_from_pcm_t dsp_ab_ctrl_data_from_pcm_backup = dsp_ab_ctrl_data_from_pcm;
    /* AB1 keep constant level at input */ 
    dsp_ab_ctrl_data_from_pcm.ab1_ringa = 0;
    dsp_ab_ctrl_data_from_pcm.ab1_ringb = 0;   
#if defined(USE_SIGMA_DELTA) 
#if defined(POTS_CHIP_INTEGRATION)
    P0_DATA_REG_bit.Px_3_DATA = 1;  /* POTS_OFHK --> idle */ 
#endif
#endif
    /* settle  */ 
    uint16 cnt = 0xffff;
    while ( cnt-- );

    CODEC_TEST_CTRL_REG |= CODEC_TEST_CTRL_COR_ON;
    if (( CLK_CODEC_REG & ( CLK_CODEC_AD_EN| CLK_CODEC_MAIN_EN)) == (CLK_CODEC_AD_EN| CLK_CODEC_MAIN_EN)) 
    {
        CODEC_MIC_REG = w | CODEC_MIC_MIC_MUTE; /* erzeugt 153µs Delay */
#ifdef USE_SIGMA_DELTA
        CODEC_MIC2_REG_bit.MIC2_MUTE = 1;
#endif
        while ( CODEC_TEST_CTRL_REG & CODEC_TEST_CTRL_COR_STAT ); 
        CODEC_OFFSET2_REG = CODEC_OFFSET1_REG;
#ifdef USE_SIGMA_DELTA
        CODEC_MIC2_OFFSET2_REG = CODEC_MIC2_OFFSET1_REG;
#endif
    }
    CODEC_MIC_REG = w;
#ifdef USE_SIGMA_DELTA
    CODEC_MIC2_REG_bit.MIC2_MUTE = 0;
#ifdef POTS_CHIP_INTEGRATION
    P0_DATA_REG_bit.Px_3_DATA = dsp_ab_ctrl_data_from_pcm.pots_ofhk;  /* restore .. */ 
#endif
#endif
    dsp_ab_ctrl_data_from_pcm = dsp_ab_ctrl_data_from_pcm_backup;

    DspRegBank1->DSP_CTRL_REG &= ~DSP_CTRL_DSP_CLK_EN; 
#endif  
}
