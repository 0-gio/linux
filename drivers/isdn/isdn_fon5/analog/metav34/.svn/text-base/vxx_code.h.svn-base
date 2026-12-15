/************************************************/
/*                  MetaModem                   */
/*    Copyright 1997-1999 MetaSoft, Co. Ltd.    */
/*             All rights reserved              */
/*                                              */
/* File: vxx_code.h                             */
/* Protocol:v8,v21,v22,v22bis,v23,v32,v32bis,v34*/
/*          v90                                 */
/* Author: Vladimir Mints                       */
/*                                              */
/************************************************/

/*BM. vxx_code.h - return codes for modulators/demodulators
  return code structure:
    bits  0-4  - new modulator/demodulator
    bits  5-15 - event bits to be reported to user
*/
#ifndef __vxx_codes__
#define __vxx_codes__

/*common event flags*/
#define vxx_event_CD_ON    0x0020
#define vxx_event_CD_OFF   0x0040
#define vxx_event_RTS_ON   0x0080
#define vxx_event_RTS_OFF  0x0100
#define vxx_event_RTR_ON   0x0200
#define vxx_event_RTR_OFF  0x0400
#define vxx_event_LAPM     0x0800
#define vxx_event_SIG0     0x1000
#define vxx_event_SIG1     0x2000
/*v34h only flags*/
#define vxx_event_CRTS_ON  0x0800
#define vxx_event_CRTS_OFF 0x1000
#define vxx_event_CRTR_ON  0x2000
#define vxx_event_CRTR_OFF 0x4000

typedef enum { /*all possible modulators/actions*/
  same_mdm,     /*don't change modulator*/
  v8_mdm,       /*v8*/
  v21_mdm,      /*v21*/
  v23_mdm,      /*v23*/
  v22_mdm,      /*v22/v22bis*/ 
  v22_v8_mdm,   /*v22/v22bis after v8*/
  v32_auto_mdm, /*v32 automode (v22/v22bis,v32/v32bis)*/
  v32_mdm,      /*v32/v32bis*/
  v32_v8_mdm,   /*v32/v32bis after v8*/
  v34h_mdm,     /*v34h*/
  v17_mdm,      /*v17*/
  v29_mdm,      /*v29*/
  v27_mdm,      /*v27ter*/
  v34_mdm,      /*v34*/
  v90a_mdm,     /*v90 analogue*/
  v90d_mdm,     /*v90 digital*/
  uPCM_mdm,     /*switch transmitter to v90 style ucode*/
  amPCM_mdm,    /*switch transmitter to v34 style pass-band modulation*/
  dBm_mdm,      /*change output signal power level (level+=(rc>>8))*/ 
  cleardown_mdm /*stop*/
} vxx_mdm_type;

typedef enum { /*all possible demodulators*/
  same_dmd,     /*don't change demodulator*/
  v8_dmd,       /*v8*/
  v21_dmd,      /*v21*/
  v23_dmd,      /*v23*/
  v22_dmd,      /*v22/v22bis*/
  v22_v8_dmd,   /*v22/v22bis after v8*/
  v32_auto_dmd, /*v32 automode (v22/v22bis,v32/v32bis)*/
  v32_dmd,      /*v32/v32bis*/
  v32_v8_dmd,   /*v32/v32bis after v8*/
  v34h_dmd,     /*v34h*/
  v17_dmd,      /*v17*/
  v29_dmd,      /*v29*/
  v27_dmd,      /*v27ter*/
  v34_dmd,      /*v34*/
  v90a_dmd,     /*v90 analogue*/
  v90d_dmd,     /*v90 digital*/
  uPCM_dmd,     /*switch receiver to v90 style ucode*/
  cleardown_dmd /*stop*/
} vxx_dmd_type;

#endif
