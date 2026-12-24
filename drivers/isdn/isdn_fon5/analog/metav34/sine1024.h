/************************************************/
/*                  MetaModem                   */
/*    Copyright 1997-1999 MetaSoft, Co. Ltd.    */
/*             All rights reserved              */
/*                                              */
/* File: sine1024.h                             */
/* Protocol: all                                */
/* Author: Vladimir Mints                       */
/* Comment: 1024-points sine_wave               */
/*                                              */
/************************************************/
#ifndef __sine1024__
#define __sine1024__

#include "vxx_targ.h"

extern int16 const sine_int[512];
#define int_sine(p1024)  (((p1024)<512)?(sine_int[(p1024)]):(-sine_int[(p1024)&511]))

#if (USE_FLOAT)
extern float const sine_real[512];
#define real_sine(p1024) (((p1024)<512)?(sine_real[(p1024)]):(-sine_real[(p1024)&511]))
#endif

#endif
