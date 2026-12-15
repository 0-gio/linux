/************************************************/
/*                  MetaModem                   */
/*    Copyright 1997,1998 MetaSoft, Co. Ltd.    */
/*             All rights reserved              */
/*                                              */
/* File: fft.h                                  */
/* Protocol: v8,v22,v22bis,v32,v32bis,v34       */
/* Protocol: v27ter,v29,v17,v33                 */
/* Author: Andrew Zinchenko                     */
/* Comment: 80 points integer FFT               */
/*                                              */
/************************************************/

#ifndef __FFT
#define __FFT

#include "vxx_targ.h"

void __fastcall FFT80int(int32 *xRe, int32 *xIm, int32 *tmpRe, int32 *tmpIm);
/*FFT for N=80*/

#endif
