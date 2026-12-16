/************************************************/
/*                  MetaModem                   */
/*    Copyright 1997,1998 MetaSoft, Co. Ltd.    */
/*             All rights reserved              */
/*                                              */
/* File: vxx_code.h                             */
/* Protocol:v8,v21,v22,v22bis,v23,v32,v32bis,v34*/
/* Author: Vladimir Mints                       */
/*                                              */
/************************************************/

/*BM. vxx_codes.h - return codes for modulators/demodulators
  return code structure:
    bits  0-15 - new modulator/demodulator
    bits 16-32 - event bits to be reported to user
*/
#ifndef __vxx_codes__
#define __vxx_codes__

#if 0
/*v8 capabilities*/
#define v8cap_v34_fdx   0x000002
#define v8cap_v34_hdx   0x000004
#define v8cap_v32       0x000008
#define v8cap_v22       0x000010
#define v8cap_v17       0x000020
#define v8cap_v29       0x000040
#define v8cap_v27_ter   0x000080
#define v8cap_v26_ter   0x000100
#define v8cap_v26_bis   0x000200
#define v8cap_v23_fdx   0x000400
#define v8cap_v23_hdx   0x000800
#define v8cap_v21       0x001000
#define v8cap_LAPM      0x002000
#define v8cap_cell_answ 0x004000
#define v8cap_cell_call 0x008000
#define v8cap_data      0x010000 

#else


/*v8 capabilities*/
/*a) may be set in v8_Init to indicate local capabilities*/
/*b) may be received by v8 (remout capabilities indication)*/
   /*modulation modes*/
#define v8cap_v90       (unsigned)0x0000001 
#define v8cap_v34_fdx   (unsigned)0x0000002
#define v8cap_v34_hdx   (unsigned)0x0000004
#define v8cap_v32       (unsigned)0x0000008
#define v8cap_v22       (unsigned)0x0000010
#define v8cap_v17       (unsigned)0x0000020
#define v8cap_v29       (unsigned)0x0000040
#define v8cap_v27_ter   (unsigned)0x0000080
#define v8cap_v26_ter   (unsigned)0x0000100
#define v8cap_v26_bis   (unsigned)0x0000200
#define v8cap_v23_fdx   (unsigned)0x0000400
#define v8cap_v23_hdx   (unsigned)0x0000800
#define v8cap_v21       (unsigned)0x0001000
   /*call function*/
#define v8cap_data      (unsigned)0x0010000   /*data (V-Series modem)*/
#define v8cap_T30_t     (unsigned)0x0020000   /*call DCE wants T30 transmit*/
#define v8cap_T30_r     (unsigned)0x0040000   /*call DCE wants T30 receive*/
   /*protocol*/
#define v8cap_LAPM      (unsigned)0x0100000
   /*v90 avalability*/
#define v8cap_v90_d     (unsigned)0x1000000   /*v90 digital*/
#define v8cap_v90_a     (unsigned)0x2000000   /*v90 analogue*/
   /*PSTN access*/
#define v8cap_PSTN_d    (unsigned)0x4000000   /*digital network connection*/
#define v8cap_PSTN_cell (unsigned)0x8000000   /*cellular connection*/
#define v8cap_cell_answ 0x004000
#define v8cap_cell_call 0x008000

#endif



#if 0

#define vxx_event_CD_ON                    0x00020000
#define vxx_event_CD_OFF                   0x00040000
#define vxx_event_RTS_ON                   0x00080000
#define vxx_event_RTS_OFF                  0x00100000
#define vxx_event_RTR_ON                   0x00200000
#define vxx_event_RTR_OFF                  0x00400000
#define vxx_event_LAPM                     0x00800000
#endif

#define vxx_event_hdxV34gotBitRate         0x01000000
#define vxx_event_hdxV34control            0x02000000 
#define vxx_event_hdxV34image              0x04000000 
#define vxx_event_hdxV34trained            0x08000000
#define vxx_event_hdxV34controlCleardown   0x10000000


#if 0
typedef enum { /*all possible modulators*/
  same_mdm,     /*don't change modulator*/
  v8_mdm,       /*v8*/
  v21_mdm,      /*v21*/
  v23_mdm,      /*v23*/
  v22_mdm,      /*v22/v22bis*/ 
  v22_v8_mdm,   /*v22/v22bis after v8*/
  v32_auto_mdm, /*v32 automode (v22/v22bis,v32/v32bis)*/
  v32_mdm,      /*v32/v32bis*/
  v32_v8_mdm,   /*v32/v32bis after v8*/
  v34_mdm,      /*v34*/
  v34ctr_mdm,      /*v34*/
  v34hdx_mdm,      /*v34*/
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
  v34_dmd,      /*v34*/
  v34ctr_dmd,      /*v34*/
  v34hdx_dmd,      /*v34*/
  cleardown_dmd /*stop*/
} vxx_dmd_type;
#endif
#if 0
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
  v34_mdm,      /*v34*/

v34hdx_mdm,      /*v34 fuer v8b1*/
v34ctr_mdm,      /*v34*/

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
  v34_dmd,      /*v34*/

v34hdx_dmd,      /*v34hdx fuer v8b1*/
v34ctr_dmd,      /*v34*/

  v90a_dmd,     /*v90 analogue*/
  v90d_dmd,     /*v90 digital*/
  uPCM_dmd,     /*switch receiver to v90 style ucode*/
  cleardown_dmd /*stop*/
} vxx_dmd_type;
#endif

#define vxx_event_CD_ON   0x0200
#define vxx_event_CD_OFF  0x0400
#define vxx_event_RTS_ON  0x0800
#define vxx_event_RTS_OFF 0x1000
#define vxx_event_RTR_ON  0x2000
#define vxx_event_RTR_OFF 0x4000
#define vxx_event_LAPM    0x8000

#define v34hdx_mdm 29      /*v34 fuer v8b1*/
#define v34ctr_mdm 19      /*v34*/
#define v34hdx_dmd 39      /*v34 fuer v8b1*/
#define v34ctr_dmd 49      /*v34*/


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
  v34_dmd,      /*v34*/
  v90a_dmd,     /*v90 analogue*/
  v90d_dmd,     /*v90 digital*/
  uPCM_dmd,     /*switch receiver to v90 style ucode*/
  cleardown_dmd /*stop*/
} vxx_dmd_type;




#endif
