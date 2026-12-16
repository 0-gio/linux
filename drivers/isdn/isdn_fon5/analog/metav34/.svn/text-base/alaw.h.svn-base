/************************************************/
/*                  MetaModem                   */
/*    Copyright 1997-1999 MetaSoft, Co. Ltd.    */
/*             All rights reserved              */
/*                                              */
/* File: alaw.h                                 */
/* Protocol: all                                */
/* Author: Vladimir Mints                       */
/* Comment: A/u laws service                    */
/*                                              */
/************************************************/

#ifndef __ALAW__
#define __ALAW__

#include "vxx_targ.h"

         /*** BM Alaw support ***/

     /*Alaw => linear scale transform*/
extern int16 const AlawValues[256],  MlawValues[256];

/*for single sample*/
#define Alaw2Lin(alaw)    (AlawValues[alaw])
#define Mlaw2Lin(mlaw)    (MlawValues[mlaw])

/*for array of samples*/
void __fastcall Alaw2Lins(unsigned char *src, short *dst, int Size);
void __fastcall Mlaw2Lins(unsigned char *src, short *dst, int Size);

     /*linear scale => Alaw transforn*/
extern unsigned char const AlawBegTable[256], AlawEndTable[256];
extern unsigned char const MlawBegTable[256], MlawEndTable[256];

/*for single sample*/
#define Lin2Alaw(_res,_val) { \
 int _abs_val; unsigned char _r; \
  _abs_val= _val; if (_val<0) _abs_val= -_abs_val; \
  if (_abs_val < 256) _r= AlawBegTable[_abs_val]; \
  else                _r= AlawEndTable[(_abs_val>>4)]; \
  if (_val>0) _r++; \
  _res= _r; \
}/*Lin2Alaw*/

#define Lin2Mlaw(_res,_val) { \
 int _abs_val; unsigned char _r; \
  _abs_val= _val; if (_val<0) _abs_val= -_abs_val; _abs_val+= 33; \
  if (_abs_val < 512) _r= MlawBegTable[_abs_val>>1]; \
  else                _r= MlawEndTable[(_abs_val>>5)]; \
  if (_val>0) _r++; \
  _res= _r; \
}/*Lin2Mlaw*/

/*for array of samples*/
void __fastcall Lin2Alaws (short *src, unsigned char *dst, int Size, int Nrm1024);
void __fastcall Lin2Mlaws (short *src, unsigned char *dst, int Size, int Nrm1024);

     /*Ucode services*/
extern int16 const ucode2linalaw[128], ucode2linulaw[128];
void __fastcall Ucode2Alaws(short *src, unsigned char *dst, int Size, int Nrm1024);
void __fastcall Ucode2Mlaws(short *src, unsigned char *dst, int Size, int Nrm1024);

#endif
