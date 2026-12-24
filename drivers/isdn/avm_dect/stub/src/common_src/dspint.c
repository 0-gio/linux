/****************************************************************************
*  Program/file: DSPINT.C 
*   
*  Copyright (C) by RTX TELECOM A/S, Denmark.
*  These computer program listings and specifications, are the property of 
*  RTX TELECOM A/S, Denmark and shall not be reproduced or copied or used in 
*  whole or in part without written permission from RTX TELECOM A/S, Denmark.
*
*  Programmer:  RJE,MSJ  
*
*  MODULE: 428 DSP
*  CONTROLLING DOCUMENT:
*  SYSTEM DEPENDENCIES:
*   
*  DESCRIPTION: Dsp interrupt service rutines
*   
****************************************************************************/


/****************************************************************************
*                                  PVCS info                                  
*****************************************************************************

$Author:   aes  $
$Date:   09 Mar 2006 10:36:46  $
$Revision:   1.16  $
$Modtime:   08 Mar 2006 17:04:06  $
$Archive:   J:/sw/MODULES/Drivers/Dsp/ScCommon/Common/vcs/dspint.c_v  $

*/

/****************************************************************************
* Include 
****************************************************************************/
#include <rtxdef.h>
#include <dtmf.h>
#include <projcfg.h>
#include <portdef.h>
#include <interrup.h>

#include <kernel.h>
#include <dspdrv.h>
#if defined(AVM_PCM_PORT)
#include <ipcm.h>
#include <ipcmdrv.h>
#endif
#include <Dsp_dat.h>

/****************************************************************************
* Module compiler-conditional
****************************************************************************/

#ifndef DSP_CUSTOM_INT_HANDLER


/****************************************************************************
* Macro Definitions
****************************************************************************/
#if defined(AVM_STUB) && !defined(NDEBUG)
#define DBG_DSP_INCR_INT_CNT(id) DspIntCntType[id]++
#else
#define DBG_DSP_INCR_INT_CNT(id)
#endif

/****************************************************************************
* Types
****************************************************************************/

#if defined(AVM_STUB) && !defined(NDEBUG)
uint16 DspIntCntType[DSP_INT_CNT_SIZE];
#if defined(CATIQ)
void dsp_wdb_from_pcm_int_handler( void );
void dsp_wdb_to_pcm_int_handler( void );
#endif
#endif

/****************************************************************************
* Variables/Const
****************************************************************************/


/****************************************************************************
* Implementation
****************************************************************************/

/****************************************************************************
*  FUNCTION: DspInterrupt
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION : DSP interrupt function.
****************************************************************************/
INTERRUPT_FUNC(DspInterrupt,DSPINTERRUPT_VECTOR_NR)
{
  uint16 Vector;
#if defined(CATIQ) && !defined(NDEBUG)
  uint16 _vector, i;
#endif
  
  #ifdef USE_DSP_INTERRUPT_TASK
    TaskIdentifier OrgCurrentTask = CurrentTask;
    CurrentTask = DSP_INTERRUPT_TASK;
  #endif
  
#if defined(SC14434)
  // Test vector interrupt
  Vector = DSP_STATUS_REG;            // read status register, auto-cleared
#elif defined(SC14480) || defined (SC14488) || defined(SC14441)
  Vector = DspRegBank1->DSP_INT_REG;
  DspRegBank1->DSP_INT_REG = Vector;             /* to do: clear int (no auto clear) */
#endif

  EnableNestingInterrupt();

#if defined(CATIQ) && !defined(NDEBUG)
  _vector = Vector & 0x1fff;
  for ( i=0; i<13; i++ )
  {
      if ( _vector & 0x1 ) {
        DBG_DSP_INCR_INT_CNT(DSP_TOTAL_INT_CNT);
      }
      _vector >>= 1;
  }
#endif

#if defined(AVM_STUB)   /* NOTE: this error is not seen without debugger */ 
#if defined(CATIQ) && !defined(NDEBUG)
  if (( Vector & ( DSP_PCM_TX_INT | DSP_PCM_RX_INT | DSP_TONEGEN1_INT | DSP_WDB_FROM_PCM_INT | DSP_WDB_TO_PCM_INT )) == 0 )
#else
  if (( Vector & ( DSP_PCM_TX_INT | DSP_PCM_RX_INT | DSP_TONEGEN1_INT )) == 0 )
#endif
  {
#if defined(USE_PCM_STATUS)
      g_pcm_status.n_dsp_int_errors++;
#endif
      Vector |= (DSP_PCM_TX_INT | DSP_PCM_RX_INT);
  }
#endif

  #ifdef DSP_MIDI_SUPPORT
    if (Vector & MIDI_IRQ)
    {
      DBG_DSP_INCR_INT_CNT(DSP_MIDI_INT_CNT);
      DSP_MIDI_INT_HANDLER();
      Vector |= DSP_STATUS_REG; // Don't clear other int's
    }
  #endif

    if (Vector & DSP_OVERFLOW_INT)
    {
      DBG_DSP_INCR_INT_CNT(DSP_OVERFLOW_INT_CNT);
      DspDrvCtrl.Status.GenDspOverflow=1;
#if defined(USE_PCM_STATUS)
      g_pcm_status.n_dsp_overflows++;
#endif
    }
 
#if defined(SC14434)
    Vector = Vector & DSP_INT_MASK_REG; // mask  vector (work-around for 428 problem)
#endif

  #ifdef DSP_PCM_TX_INT_HANDLER
    if (Vector & DSP_PCM_TX_INT)
    {
      DBG_DSP_INCR_INT_CNT(DSP_PCM_TX_CNT);
      DSP_PCM_TX_INT_HANDLER();
    }
  #endif
  #ifdef DSP_PCM_RX_INT_HANDLER
    if (Vector & DSP_PCM_RX_INT)
    {
      DBG_DSP_INCR_INT_CNT(DSP_PCM_RX_CNT);
      DSP_PCM_RX_INT_HANDLER();
    }
  #endif

#if defined(CATIQ)
    if (Vector & DSP_WDB_FROM_PCM_INT)
    {
      DBG_DSP_INCR_INT_CNT(DSP_PCM_WDB_FROM_PCM_CNT);
#if defined( DSP_WDB_FROM_PCM_INT_HANDLER)
      DSP_WDB_FROM_PCM_INT_HANDLER(  );
#endif
    }
    if (Vector & DSP_WDB_TO_PCM_INT)
    {
#if defined( DSP_WDB_TO_PCM_INT_HANDLER)
      DSP_WDB_TO_PCM_INT_HANDLER(  );
#endif
      DBG_DSP_INCR_INT_CNT(DSP_PCM_WDB_TO_PCM_CNT);
    }
#endif

  #ifdef DSP_FSKDET1_INT_HANDLER
    if (Vector & DSP_FSKDET1_INT)
    {
      DBG_DSP_INCR_INT_CNT(DSP_FSKDET_INT_CNT);
      DSP_FSKDET1_INT_HANDLER();
    }
  #endif

  #ifdef DSP_FSK_NULL_MSG_INT_HANDLER
    if (Vector & DSP_FSK_NULL_MSG_INT)
    {
      DBG_DSP_INCR_INT_CNT(DSP_NULL_MESSAGE_INT_CNT);
      DSP_FSK_NULL_MSG_INT_HANDLER();
    }
  #endif

  #ifdef DSP_FSKGEN1_INT_HANDLER
    if (Vector & DSP_FSKGEN1_INT)
    {
      DBG_DSP_INCR_INT_CNT(DSP_FSKGEN_INT_CNT);
      DSP_FSKGEN1_INT_HANDLER();
    }
  #endif

  #ifdef DSP_TONEGEN1_INT_HANDLER
    if (Vector & DSP_TONEGEN1_INT)
    {
      DBG_DSP_INCR_INT_CNT(DSP_TONEGEN1_ON_INT_CNT);
      {
        DSP_TONEGEN1_INT_HANDLER();
      }
    }
  #endif

  #ifdef DSP_TONEGEN2_INT_HANDLER
    if (Vector & DSP_TONEGEN2_INT)
    {
      DBG_DSP_INCR_INT_CNT(DSP_TONEGEN2_ON_INT_CNT);
      {
        DSP_TONEGEN2_INT_HANDLER();
      }
    }
  #endif
  #ifdef DSP_TONEGEN3_INT_HANDLER
    if (Vector & DSP_TONEGEN3_INT)
    {
      DBG_DSP_INCR_INT_CNT(DSP_TONEGEN3_ON_INT_CNT);
      {
        DSP_TONEGEN3_INT_HANDLER();
      }
    }
  #endif


  #ifdef DSP_INT10_HANDLER
    if (Vector & BIT10)
    {
      {
        DSP_INT10_HANDLER;
      }
    }
  #endif

  #ifdef DSP_CASDET1_INT_HANDLER
    if (Vector & DSP_CASDET1_ON_INT)
    {    
      DBG_DSP_INCR_INT_CNT(DSP_CASDET_ON_INT_CNT);
      DSP_CASDET1_INT_HANDLER(TRUE);
    }

    if (Vector & DSP_CASDET1_OFF_INT)
    {
      DBG_DSP_INCR_INT_CNT(DSP_CASDET_OFF_INT_CNT);
      DSP_CASDET1_INT_HANDLER(FALSE);
    }
  #endif

  #ifdef DSP_DTMFDET1_INT_HANDLER
    if (Vector & DSP_DTMFDET1_ON_INT)
    {    
      // To save interrupts DTMF on/off vector can been combined. 
      // This requires in ISR checks ToneDet status
      #ifdef DSP_DTMF_SINGLE_INTERRRUPT  
                                         
      if((DspParamRam.ToneDet1.ToneDet.DtmfInt & BIT15 ))
      {
      #endif
        DSP_DTMFDET1_INT_HANDLER(DspToneDetDtmfIndex(DspRead(DSPRAM_TONEDET1_DTMFINDEX)));
        DBG_DSP_INCR_INT_CNT(DSP_DTMFDET_ON_INT_CNT);

      #ifdef DSP_DTMF_SINGLE_INTERRRUPT
      }
      else
      {
        DSP_DTMFDET1_INT_HANDLER(DTMF_NONE);
      }
      #endif
    }

    if (Vector & DSP_DTMFDET1_OFF_INT)
    {
      DBG_DSP_INCR_INT_CNT(DSP_DTMFDET_OFF_INT_CNT);

      DSP_DTMFDET1_INT_HANDLER(DTMF_NONE);
    }
  #endif

  #ifdef DSP_DTMFDET1_INT_ONOFF_HANDLER // Common int for on/off
    if (Vector & DSP_DTMFDET1_ONOFF_INT)
    {    
      if(DspParamRam.ToneDet1.ToneDet.DtmfInt & 0x8000)
      {
        DSP_DTMFDET1_INT_ONOFF_HANDLER(DspToneDetDtmfIndex(DspRead(DSPRAM_TONEDET1_DTMFINDEX)));
      }
      else
      {
        DSP_DTMFDET1_INT_ONOFF_HANDLER(DTMF_NONE);
      }
      DBG_DSP_INCR_INT_CNT(DSP_DTMFDET_ON_INT_CNT);
    }
  #endif

  #ifdef DSP_BUFF1_INT_HANDLER
    if (Vector & DSP_BUFF1_INT)
    {
      DBG_DSP_INCR_INT_CNT(DSP_BUFF1_INT_CNT);
      {
        DSP_BUFF1_INT_HANDLER(DSP_BLOCK_ID_BUFF1);
      }
    }
  #endif

  #ifdef DSP_BUFF2_INT_HANDLER
    if (Vector & DSP_BUFF2_INT)
    {
      DBG_DSP_INCR_INT_CNT(DSP_BUFF2_INT_CNT);
      {
        DSP_BUFF2_INT_HANDLER(DSP_BLOCK_ID_BUFF2);
      }
    }
  #endif


  #ifdef DSP_STDET1_INT_HANDLER
    if (Vector & DSP_STDET1_ON_INT)
    {    
      DBG_DSP_INCR_INT_CNT(DSP_STDET_ON_INT_CNT);
      DSP_STDET1_INT_HANDLER(TRUE);
    }

    if (Vector & DSP_STDET1_OFF_INT)
    {
      DBG_DSP_INCR_INT_CNT(DSP_STDET_OFF_INT_CNT);
      DSP_STDET1_INT_HANDLER(FALSE);
    }
  #endif


  // new CASDET algorithm
  #ifdef DSP_CASDET_INT_HANDLER
    if (Vector & DSP_CASDET_INT)
    {    
      DBG_DSP_INCR_INT_CNT(DSP_CASDET_INT_CNT);
      DSP_CASDET_INT_HANDLER();
    }
  #endif

  #ifdef DSP_BUZZER_INT_HANDLER 
    if (Vector & DSP_BUZZER_INT)
    {    
      DBG_DSP_INCR_INT_CNT(DSP_BUZZER_INT_CNT);
      DSP_BUZZER_INT_HANDLER(); 
    }
  #endif

  #ifdef DSP_MODEM_300_BAUD_INT_HANDLER
    if (Vector & DSP_MODEM_300_BAUD_INT)
    {    
      DBG_DSP_INCR_INT_CNT(DSP_MODEM_300_BAUD_INT_CNT);
      DSP_MODEM_300_BAUD_INT_HANDLER(); 
    }
  #endif


  /* DBG_DSP_INCR_INT_CNT(DSP_TOTAL_INT_CNT);
 */

  
#ifdef USE_DSP_INTERRUPT_TASK
  CurrentTask = OrgCurrentTask;
#endif
  CLEAR_PENDING_DSP_INTERRUPT;

}


/****************************************************************************
*  Module compiler-conditional
****************************************************************************/

#endif // #ifndef DSP_CUSTOM_INT_HANDLER

/****************************************************************************
* END OF FILE
****************************************************************************/

