/************************************************/
/*                  MetaModem                   */
/*    Copyright 1997,1998 MetaSoft, Co. Ltd.    */
/*             All rights reserved              */
/*                                              */
/* File: v34_decoder.h                          */
/* Protocol: v34                                */
/* Author: Yuri Ratsin                          */
/* Comment: v34 decoder implementation          */
/*                                              */
/************************************************/

#ifndef __v34_decoder__
#define __v34_decoder__

#include "scram.h"
#include "vxx_targ.h"

#ifndef _NoPack_
#pragma pack(push,8)
#endif

#define M_SIZE 8
#if V34_Enable32States
#undef M_SIZE
#define M_SIZE 16
#endif
#if V34_Enable64States
#undef M_SIZE
#define M_SIZE 32
#endif


#if !defined(complex_defined)
#define complex_defined 1

typedef struct {
  int Re, Im;
} complex, *complex_ptr;

typedef enum { state16, state32, state64 } TrellisEncoder;

#endif

typedef struct {
  int16 Re, Im;
} complex16, *complex16_ptr;

typedef struct {
  complex16 Fi;
  complex16 Se;
} symbol_4D;

typedef struct {
  complex16 Po[8];
  int Er[8];
} pe;

typedef struct {
  card16 vt_ppp;
  card16 vt_pts;
} vit_arr;

typedef struct {
  TrellisEncoder _stateNN;
  unsigned int _b_err[M_SIZE];
  symbol_4D _br[16][M_SIZE];
  unsigned int _vt_cpm[M_SIZE*2];/*array[64]*/
  vit_arr _vt_a[16][M_SIZE*2];
  int _b;
  int _K;
  unsigned int _M;
  int _L;
  int _SWP;
  int _P;
  int _AMP;
  int _J;
  int _q;
  int _qmask;
  shell_map_ctx _smc;
  int _Pcount;
  int _HDFcount;
  int _BIP;
  int _BIPshift;
  int32 _Kmask;
  int _pa;
  pe _PE[2];
  complex _xt[3];
  complex _x[3];
  int _n;
  int _m;
  complex _h[3];
  int _zold;
  unsigned int _v0;
  unsigned int _qbits[8];
  unsigned int _ibits[4];
  rings _mjk;
  int _vcurrent;
  int _filterON;
  Scrambler _Sc;
  unsigned _state;
  int _HDFcount_r;
  int _HDFbadflag;
  int _HDFbadcount;
  int _BIPshift_r;
  unsigned _c0_old;
} v34_decode_ctx, *v34_decode_ctx_ptr;

void __fastcall v34_decode_init( /*initiate V.34 decoder*/
  v34_decode_ctx_ptr ctx,        /*decoding channel context*/
  Scrambler scrm,                /*scrambler*/
  int ib,                        /*number of bits per mapping frame*/
  int iK,                        /*number of bits put into shell mapper*/
  int iM,                        /*number of rings*/
  int iL,                        /*number of signal points*/
  int iSWP,                      /*switch pattern*/
  int iP,                        /*number of mapping frames per data frame*/
  int iAMP,                      /*auxiliary channel multiplexing pattern*/
  int iJ,                        /*number of data frames in superframe*/
  TrellisEncoder stateXX         /* 0 - 16, 1 - 32 or 2 - 64 */
        );

void __fastcall v34_decode_filter_init(
  v34_decode_ctx_ptr ctx,   /*encoding channel context*/
  short hr1, short hi1,     /*1-st precoder coefficient (coded as in v34)*/
  short hr2, short hi2,     /*2-nd precoder coefficient*/
  short hr3, short hi3      /*3-rd precoder coefficient*/
  );

int __fastcall v34_decode( /*decode one 2D point*/
  v34_decode_ctx_ptr ctx,  /*decoding channel context*/
  int re_coord,            /*format 9.7 (7 fractional bits)*/
  int im_coord,             /*format 9.7 (7 fractional bits)*/
  int c0
        );
 /*return code: 0 - OK, 1 - superframe syncronization problem*/ 

#ifndef _NoPack_
#pragma pack(pop)
#endif

#endif

