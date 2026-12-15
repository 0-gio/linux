/************************************************/
/*                  MetaModem                   */
/*    Copyright 1997,1998 MetaSoft, Co. Ltd.    */
/*             All rights reserved              */
/*                                              */
/* File: dftpc.h                                */
/* Protocol: v8,v22,v22bis,v32,v32bis,v34       */
/* Protocol: v27ter,v29,v17,v33                 */
/* Author: Andrew Zinchenko                     */
/* Corrected: Vladimir Mints                    */
/* Comment: signal analyzer                     */
/*                                              */
/************************************************/


#ifndef _DFTPC
#define _DFTPC

#include "vxx_targ.h"
#include "sine1024.h"

#ifndef _NoPack_
#pragma pack(push,8)
#endif

/*  Return values of Step methods (return int)
 *
 *  0 - Ok  (step completed and process not completed)
 *  _______________________________
 * | 31 | 30 | ... | 3 | 2 | 1 | 0 |   - return value is a int
 *  -------------------------------
 *                       |   |   |_______ N-80   process completed
 *                       |   |___________ N-64   process completed
 *                       |_______________ N-1600 process completed
 *
 * AZ. historical remarks ...
 */

#define _DFTPC_NOT_CMPLTD      0
#define _DFTPC_50Hz_CMPLTD     1
#define _DFTPC_100Hz_CMPLTD    2
#define _DFTPC_125Hz_CMPLTD    4
#define _DFTPC_5Hz_CMPLTD      8


/*  Working constants */
#define _dftpc_freq_max       40
#define _dftpc_5Hz_freq_max    3

/*context*/
typedef struct {
  /*public*/
  int32   value     [_dftpc_freq_max];      /*Analysis' results*/
  int32   value5Hz  [_dftpc_5Hz_freq_max];
  int     fft80Flag;
  /*private*/
  int32   re1[80],im1[80];                  /*buffer for 100Hz FFT*/
  int32   q1Var[_dftpc_freq_max];           /*working array*/
  int32   q2Var[_dftpc_freq_max];           /*working array*/
  int     cosConst [_dftpc_freq_max];       /*cos(2*Pi/N*k)*/
  int     sinConst [_dftpc_freq_max];       /*sin(2*Pi/N*k)*/
  int32   dftRe[_dftpc_5Hz_freq_max];       /*direct Fourie result*/
  int32   dftIm[_dftpc_5Hz_freq_max];       /*direct Fourie result*/
  card32  const5Hz [_dftpc_5Hz_freq_max];   /*5Hz-analys' sine-step (1024/N*k)<<22*/
  card32  sineIndx5Hz[_dftpc_5Hz_freq_max];
  int32   ftmp1[128], ftmp2[128];           /*buffers for FFT*/
  int     maskNNNHz[_dftpc_freq_max];       /* 1-50Hz,(-1)-100Hz,3-125Hz*/
  int     NumOf50Hz, NumOf100Hz;            /*number of components*/
  int     NumOf125Hz;                       /*number of components*/
  int     count50Hz, count100Hz;            /*Steps counters*/
  int     count125Hz, count5Hz;             /*Steps counters*/
  int     freqsNumber, freqsNumber5Hz;      /*Number of components in table*/
} DftpcProperties, *PntrDftpcProperties;


/* FFT cycle finalizers */
void __fastcall DftpcGoertzelCompleeted(PntrDftpcProperties tp, int NNNHz);
void __fastcall DftpcDftCompleeted(PntrDftpcProperties tp);

/* init */
void __fastcall DftpcConstructor(PntrDftpcProperties tp);

/* one component loaders */
void __fastcall DftpcSetFreq50Hz(PntrDftpcProperties tp,  int Freq_50);
void __fastcall DftpcSetFreq100Hz(PntrDftpcProperties tp, int Freq_100);
void __fastcall DftpcSetFreq125Hz(PntrDftpcProperties tp, int Freq_125);
void __fastcall DftpcSetFreq5Hz(PntrDftpcProperties tp,   card32 SineStep);

/* run */
/* Return values see on the top */
/*BM. No any return code.
      __inline was replaced by defines for better R3000 performance
 */
#define DftpcGoertzelStep(_tp,_sample) { \
 int _i; \
 int32 _qVar; \
  _i= _tp.freqsNumber; \
  if (_i) { \
    _tp.re1[_tp.count100Hz]= (int32) _sample; \
    if ((_tp.NumOf50Hz)||(_tp.NumOf125Hz)) { _i--; \
      do { \
	if(_tp.maskNNNHz[_i]>0) { \
	  _qVar= (int32)_sample-_tp.q2Var[_i]; \
	  _qVar+= frac_mul32(_tp.q1Var[_i],_tp.cosConst[_i],10); \
	  _tp.q2Var[_i]= _tp.q1Var[_i]; \
	  _tp.q1Var[_i]= _qVar; \
	}/*if*/ \
      } while(--_i>=0); \
    }/*if*/ \
    if (--_tp.count50Hz<=0) { \
      if (_tp.NumOf50Hz) DftpcGoertzelCompleeted(&_tp,1); \
      _tp.count50Hz= 160; \
    } \
    if (++_tp.count100Hz>=80) { \
      if (_tp.NumOf100Hz) DftpcGoertzelCompleeted(&_tp,-1); \
      _tp.count100Hz= 0; \
    } \
    if (--_tp.count125Hz<=0) { \
      if (_tp.NumOf125Hz) DftpcGoertzelCompleeted(&_tp,3); \
      _tp.count125Hz = 64; \
    } \
  }/*if*/ \
}/*DftpcGoertzelStep*/

#define DftpcDftStep(_tp,_sample) { \
 unsigned _isin; int _i; \
  _i= _tp.freqsNumber5Hz; \
  if (_i) { _i--; \
    do { \
      _isin= (unsigned)(_tp.sineIndx5Hz[_i]>>22u); \
      _tp.dftIm[_i]-= frac_mul32(_sample,int_sine(_isin&1023u),14); \
      _tp.dftRe[_i]+= frac_mul32(_sample,int_sine((_isin+256u)&1023u),14); \
      _tp.sineIndx5Hz[_i]+=  _tp.const5Hz[_i]; \
    } while(--_i>=0); \
    if (--_tp.count5Hz<=0) { \
      DftpcDftCompleeted(&_tp);  \
      _tp.count5Hz= 1600;  \
    } \
  }/*if*/  \
}/*DftpcDftStep*/

#ifndef _NoPack_
#pragma pack(pop)
#endif

#endif
