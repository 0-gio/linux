/************************************************/
/*                  MetaModem                   */
/*    Copyright 1997,1998 MetaSoft, Co. Ltd.    */
/*             All rights reserved              */
/*                                              */
/* File: vxx_targ.h                             */
/* Protocol: all                                */
/* Author: Vladimir Mints                       */
/* Comment: configuration file                  */
/*             (AVM C4 project)                 */
/************************************************/

#ifndef __vxx_targ__
#define __vxx_targ__
#include "globals.h"


#define _SpcCfg00_    /*preprocessor mark for AVM*/


   /*processor specific features*/
#define USE_FLOAT          0
#define USE_INT            1
#define USE_MMX            0
#define R3000              0


   /*32-bit processor*/
typedef int            int16;
typedef unsigned       card16;
typedef int            int32;
typedef unsigned       card32;
typedef signed char    int8;
typedef unsigned char  card8;

   /*operations*/
/*z=(x*y)>>n; x,y,z - int (16 or 32); (x*y) - int32*/
#define frac_mul16(x,y,n) (((int)(x)*(int)(y))>>n)

/*z=(x*y)>>n; x or y - int32; z - int32*/
#define frac_mul32(x,y,n) (((int)(x)*(int)(y))>>n)

/*z=x*y; x,y - int or int16 (16 or 32); z - int32*/
#define int_mul16(x,y)    (int32)((int)(x)*(int)(y))

/*z=x*y; x or y - int32; z - int32*/
#define int_mul32(x,y)    (int32)((int)(x)*(int)(y))

/*signed rounding*/
#define frac_rnd(x,n)     (((x)<0)?-((-(x))>>n):((x)>>n))

/*y=x*20; x,y - int*/
#define mul_by_20(x)      (((x)<<4)+((x)<<2))

/*external convolution cycles*/

/*int16 *d,*h; int32 v; int i; v=d@h,N=i*/
#define int_convolve1(v,d,h,i) \
  do { v+= int_mul16((*d++),(*h++)); } while (--i>0);
/*echo canceller*/
#define int_convolve1_ec(v,d,h,i) int_convolve1(v,d,h,i)
/*interpolator*/
#define int_convolve1_int(v,d,h,i) int_convolve1(v,d,h,i)

/*int16 *d,*h1,*h2; int32 a,b; int i; a=d@h1,b=d@h2,N=i*/
#define int_convolve2(a,b,d,h1,h2,i) \
  do { \
    a+= int_mul16((*d),  (*h1++)); \
    b+= int_mul16((*d++),(*h2++)); \
  } while (--i>0);
/*precoder*/
#define int_convolve2_3(a,b,d,h1,h2) { int _i= 3; int_convolve2(a,b,d,h1,h2,_i) }
/*symbol rate equalizer*/
#define int_convolve2_5(a,b,d,h1,h2) { int _i= 5; int_convolve2(a,b,d,h1,h2,_i) }
/*fractional rate equalizer*/
#define int_convolve2_N(a,b,d,h1,h2,i) int_convolve2(a,b,d,h1,h2,i)

/*int16 *d1,*d2,*h1,*h2; int32 a,b; int i; a=d1@h1,b=d2@h2,N=i*/
/*modulator*/
#define int_convolve_tx(a,b,d1,d2,h1,h2,i) \
  do { \
    a+= int_mul16((*d1++),(*h1++)); \
    b+= int_mul16((*d2++),(*h2++)); \
  } while (--i>0);

/*int16 *h,*h1,*h2; int32 *hh1,*hh2; int Dre,Dim,nrm,i;*/
/* nur im Eq Training*/
#define int_correlation1(d,h1,h2,hh1,hh2,Dre,Dim,nrm,i) \
  { int32 w= 0; \
    do { \
      w= int_mul16((*d),  Dre); w= ((*hh1++)+= frac_rnd(w,nrm)); *h1++ = (int16)frac_rnd(w,16); \
      w= int_mul16((*d++),Dim); w= ((*hh2++)+= frac_rnd(w,nrm)); *h2++ = (int16)frac_rnd(w,16); \
    } while (--i>0); \
  }

/*int16 *h,*h1; int32 *hh1; int Er,nrm,i;*/
/* nur Echocanceller*/
#define int_correlation2(d,h1,hh1,Er,nrm,i) \
  { int32 w= 0; \
    do { \
      w= int_mul16((*d++),Er); w= ((*hh1++)+= frac_rnd(w,nrm)); *h1++ = (int16)frac_rnd(w,16); \
    } while (--i>0); \
  }

   /*compiler specific features*/
#define _NoPack_              /*ifdef then all "#pragma pack" disabled*/
#define __fastcall            /*delete Microsoft specific keyword*/
#define __stdcall
#define _NOPAR(p) (void)(p)       /*unused parameters*/


   /*v90 64-bit arithmetic (int64 type and operations)*/
/*v90 requires 64-bit arithmetics. All required operations are used as set*/
/*    of following macros: */

/*32 bits based implementation*/

typedef struct {
  card32 l32;
  int32  h32;
} int64;

/*assignment: x= y;*/
#define eq64b(_x, _y) { (_x).l32= (_y).l32; (_x).h32= (_y).h32; }

/*load: x= l+(h<<32); int64 x; int32 l,h;*/
#define load64b(_x,_l,_h) { (_x).l32= (card32)(_l); (_x).h32= (int32)(_h); }

/*extract lower 32 bits: x= y; int32 x; int64 y;*/
#define getl64b(_x,_y) {_x= (int32)(_y).l32; }

/*extract higher 32 bits: x= (y>>32); int32 x; int64 y;*/
#define geth64b(_x,_y) { _x= (_y).h32; }

/*subtract: x-= y; sign= (x>=0); int64 x,y; int sign;*/
#define sub64b(_x,_y,_sign) { \
  if ((_x).l32 < (_y).l32) { /*with carry bit*/ \
    (_x).l32-= (_y).l32; (_x).h32--; (_x).h32-= (_y).h32; \
  }else { /*without carry*/ \
    (_x).l32-= (_y).l32; (_x).h32-= (_y).h32; \
  }/*if*/ \
  _sign= ((_x).h32>=0); \
}

/*add: x+= y; int64 x,y*/
#define add64b(_x,_y) { \
 card32 _w; \
  _w= (_x).l32; (_x).l32+= (_y).l32; \
  if ((_x).l32<_w) (_x).h32++; \
  (_x).h32+= (_y).h32; \
}

/*left shift: x<<= 1; int64 x;*/
#define lshift64b(_x) { \
  (_x).h32<<= 1; /*shift higher*/ \
  if ((_x).l32&0x80000000u) (_x).h32|= 1; /*carry*/ \
  (_x).l32<<= 1u;/*lower*/ \
}


   /*block mode features*/
#define _MdmBlockSize     nFIFOSIZE     /*Tx block size*/
#define _MdmBlockMlsec    (_MdmBlockSize>>3)
#define _DmdBlockSize     nFIFOSIZE     /*Rx block size*/
#define _DAA16_           0     /*16-bit sampling*/


   /*supported standards*/
#define _v8_               1
#define _v17_              0
#define _v21_              0
#define _v22_              0
#define _v23_              0
#define _v27_              0
#define _v29_              0
#define _v32_              0
#define _v34_              1
#define _v34h_             1
#define _v90d_             1
#define _v90a_             0  /*for demonstration purposes only*/


    /*max possible echo delay*/
#define MaxEcDelay       8192   /*must be power of 2*/


   /*v34 standard specific features*/
#define v34_UseTrain4      0  /*use 4-points TRN, else 16-points*/
#define v34h_UseTrain4     1  /*use 4-points TRN in the v34h, else 16-points*/
#define v34_UseExpanded    1  /*use expanded constellation shaping in the receiver*/
#define v34_UseNonlinear   1  /*use nonlinear encoder in the receiver*/
#define USE_v34_PRECODER   1  /*make use of v34 precoder*/
#define Expand3429         1  /*use enlarged equalizer for 3429 baud rate*/
#define V34_Enable16States 1  /*enable 16-states Viterbi decoder*/
#define V34_Enable32States 0  /*enable 32-states Viterbi decoder*/
#define V34_Enable64States 0  /*enable 64-states Viterbi decoder*/


   /*v90 standard specific features*/
#define v90_InitTrain4     0  /*initial v90a constellation size (4/16-points)*/
#define v90_RateTrain4     1  /*rate renegotiations v90a constellation size (4/16)*/
#define v90_ld             1u /*max supported lookaheed depth (1<= ld <=3)*/

   /*trace support*/
#if 1
/*turn on trace support*/

#if 0
  /*binary trace*/
  #ifndef MTF_ACTIVE
    #define MTF_ACTIVE
  #endif
#endif

  /*text trace*/
  #ifndef MTRACE_ACTIVE
    #define MTRACE_ACTIVE           /*ifdef then trace support enable*/
  #endif
  #ifdef  MTRACE_MASK
    #undef  MTRACE_MASK
  #endif
  #ifdef _DEBUG
    #define MTRACE_MASK  0x3
  #else
    #define MTRACE_MASK      0x1d35110f
  #endif
  #ifdef  LevelOfTrace
    #undef  LevelOfTrace
  #endif
  #define LevelOfTrace     2    /*kind of messages generated through tracer*/
/*#define ShowOnScreen     0*/

#else
  /*turn off trace support*/
  #define LevelOfTrace       0
#endif


/*debug points*/

#define _FdxDpInit
#define _FdxDpDemodulate
#define _EcDpInit
#define _EcDpTxBlock
#define _v34DpInit
#define _v34DpModulate
#define _v34DpDemodulate1
#define _v34DpDemodulate2

#endif

