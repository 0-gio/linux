/************************************************/
/*                  MetaModem                   */
/*    Copyright 1997,1998 MetaSoft, Co. Ltd.    */
/*             All rights reserved              */
/*                                              */
/* File: dftpc.c                                */
/* Protocol: v8,v22,v22bis,v32,v32bis,v34       */
/* Protocol: v27ter,v29,v17,v33                 */
/* Author: Andrew Zinchenko                     */
/* Corrected: Vladimir Mints                    */
/* Comment: signal analyzer                     */
/*                                              */
/************************************************/

#include "dftpc.h"
#include "vxx_type.h"
#include "fft.h"

/*Signal anayzer estimates signal power within set of defined bands.
  There are 4 possible set of bands:
    1) n*5 Hz   - used in v8 ANSam detection, implemented as DFT for N= 1600;
    2) n*50 Hz  - used in v8,v34, implemented as Goertzel's algoritm for N= 160;
    3) n*100 Hz - used in v27,v29,v32,v32bis, implemented as FFT for N=80;
    4) n*125Hz  - used in v22, implemented as Goertzel's algoritm for N= 40.
  Notes.
   1. n*5 Hz can't be implemented as Goertzel (finite precision problem).
   2. All other cases was previously implemented as Goertzel's algoritms.
   3. To improve performance n*100Hz was rewritten as FFT80.
   4. To my mind (BM) all Goertzel's must be replaced by FFT followed by Hann's
      windowing in frequency domain.
 */

static int16 const _cos80[80] = {
    2048, 2046, 2042, 2034, 2023, 2009, 1991, 1971, 1948, 1921, 1892, 1860,
    1825, 1787, 1746, 1703, 1657, 1608, 1557, 1504, 1448, 1390, 1330, 1268,
    1204, 1138, 1070, 1001,  930,  857,  784,  709,  633,  556,  478,  400,
     320,  241,  161,   80,    0,  -80, -161, -241, -320, -400, -478, -556,
    -633, -709, -784, -857, -930,-1001,-1070,-1138,-1204,-1268,-1330,-1390,
   -1448,-1504,-1557,-1608,-1657,-1703,-1746,-1787,-1825,-1860,-1892,-1921,
   -1948,-1971,-1991,-2009,-2023,-2034,-2042,-2046};

static int16 const _sin80[80] = {
       0,   80,  161,  241,  320,  400,  478,  556,  633,  709,  784,  857,
     930, 1001, 1070, 1138, 1204, 1268, 1330, 1390, 1448, 1504, 1557, 1608,
    1657, 1703, 1746, 1787, 1825, 1860, 1892, 1921, 1948, 1971, 1991, 2009,
    2023, 2034, 2042, 2046, 2048, 2046, 2042, 2034, 2023, 2009, 1991, 1971,
    1948, 1921, 1892, 1860, 1825, 1787, 1746, 1703, 1657, 1608, 1557, 1504,
    1448, 1390, 1330, 1268, 1204, 1138, 1070, 1001,  930,  857,  784,  709,
     633,  556,  478,  400,  320,  241,  161,   80};
/* for 100 Hz grid Goertzel
static short _cos40[40] = {
    2048, 2042, 2023, 1991, 1948, 1892, 1825, 1746, 1657, 1557, 1448, 1330,
    1204, 1070,  930,  784,  633,  478,  320,  161,    0, -161, -320, -478,
    -633, -784, -930,-1070,-1204,-1330,-1448,-1557,-1657,-1746,-1825,-1892,
   -1948,-1991,-2023,-2042};

static short _sin40[40] = {
       0,  161,  320,  478,  633,  784,  930, 1070, 1204, 1330, 1448, 1557,
    1657, 1746, 1825, 1892, 1948, 1991, 2023, 2042, 2048, 2042, 2023, 1991,
    1948, 1892, 1825, 1746, 1657, 1557, 1448, 1330, 1204, 1070,  930,  784,
     633,  478,  320,  161};
*/
static int16 const _cos32[32] = {
    2048, 2038, 2009, 1960, 1892, 1806, 1703, 1583, 1448, 1299, 1138,  965,
     784,  595,  400,  201,    0, -201, -400, -595, -784, -965,-1138,-1299,
   -1448,-1583,-1703,-1806,-1892,-1960,-2009,-2038};

static int16 const _sin32[32] = {
       0,  201,  400,  595,  784,  965, 1138, 1299, 1448, 1583, 1703, 1806,
    1892, 1960, 2009, 2038, 2048, 2038, 2009, 1960, 1892, 1806, 1703, 1583,
    1448, 1299, 1138,  965,  784,  595,  400,  201};


/* Constructor */
void __fastcall DftpcConstructor(PntrDftpcProperties tp) {
 int i;
  tp->count50Hz= 160; tp->count100Hz= 0; tp->count125Hz= 64; tp->count5Hz = 1600;
  tp->freqsNumber= tp->freqsNumber5Hz= 0;
  tp->NumOf50Hz= tp->NumOf100Hz= tp->NumOf125Hz= tp->fft80Flag= 0;
  for (i=0; i<_dftpc_freq_max; i++) tp->value[i]= (int32)(tp->maskNNNHz[i]= 0);
  for (i=0; i<_dftpc_5Hz_freq_max; i++) tp->value5Hz[i]= 0;
}/*DftpcConstructor*/

/* One component load methods */
void __fastcall DftpcSetFreq50Hz(PntrDftpcProperties tp, int index) {
 int i;
  if (tp->freqsNumber>=_dftpc_freq_max) return;
  i= tp->freqsNumber; tp->freqsNumber++; tp->NumOf50Hz++;
  tp->cosConst[i]= _cos80[index];
  tp->sinConst[i]= _sin80[index];
  tp->q1Var[i]= tp->q2Var[i]= 0; tp->maskNNNHz[i]= 1;
}/*DftpcSetFreq50Hz*/

void __fastcall DftpcSetFreq100Hz(PntrDftpcProperties tp, int index) {
 int i;
  if (tp->freqsNumber>=_dftpc_freq_max) return;
  i= tp->freqsNumber; tp->freqsNumber++; tp->NumOf100Hz++;
  tp->cosConst[i]= index; /*new*/
  tp->maskNNNHz[i]= -1;
}/*DftpcSetFreq100Hz*/

void __fastcall DftpcSetFreq125Hz(PntrDftpcProperties tp, int index) {
 int i;
  if(tp->freqsNumber>=_dftpc_freq_max) return;
  i= tp->freqsNumber; tp->freqsNumber++; tp->NumOf125Hz++;
  tp->cosConst[i]= _cos32[index];
  tp->sinConst[i]= _sin32[index];
  tp->q1Var[i]= tp->q2Var[i]= 0; tp->maskNNNHz[i]= 3;
}/*DftpcSetFreq125Hz*/

void __fastcall DftpcSetFreq5Hz(PntrDftpcProperties tp, card32 sinestep) {
 int i;
  if(tp->freqsNumber5Hz>=_dftpc_5Hz_freq_max) return;
  i= tp->freqsNumber5Hz; tp->freqsNumber5Hz++;
  tp->const5Hz[i]= sinestep;
  tp->sineIndx5Hz[i]= 0; tp->dftRe[i]= tp->dftIm[i] = 0;
}/*DftpcSetFreq5Hz*/

void __fastcall DftpcGoertzelCompleeted( PntrDftpcProperties tp, int NNNHz) {
 int i;
 int32 real, imag;

  i=tp->freqsNumber-1;
  if (NNNHz==-1) { /*100Hz grid*/
    FFT80int(tp->re1,tp->im1,tp->ftmp1,tp->ftmp2);
    tp->fft80Flag=1;
    do { /*convert Re:Im pairs to amplitudes*/
      if (NNNHz==tp->maskNNNHz[i]) {
	SUM_SQ32(tp->value[i],tp->re1[tp->cosConst[i]],tp->im1[tp->cosConst[i]]);
      }/*if*/
    } while(--i>=0);
  }else {
    do { /*50 or 125Hz grid, 2-nd Goertzel's step*/
      if (NNNHz==tp->maskNNNHz[i]) {
	real= tp->q1Var[i]-frac_mul32(tp->q2Var[i],tp->cosConst[i],11);
	imag= frac_mul32(tp->q2Var[i],tp->sinConst[i],11);
	SUM_SQ32(tp->value[i],real,imag);
	tp->q1Var[i]= tp->q2Var[i]= 0;
      }/*if*/
    } while(--i>=0);
  }/*if*/
}/*DftpcGoertzelCompleeted*/

void __fastcall DftpcDftCompleeted(PntrDftpcProperties tp) {
 int i=tp->freqsNumber5Hz-1;
  do {
    SUM_SQ32(tp->value5Hz[i],tp->dftRe[i],tp->dftIm[i]);
    tp->dftRe[i]= tp->dftIm[i]= 0;
    tp->sineIndx5Hz[i]= 0;
  } while(--i>=0);
}/*DftpcDftCompleeted*/
