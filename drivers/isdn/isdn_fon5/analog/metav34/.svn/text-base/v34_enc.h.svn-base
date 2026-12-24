/************************************************/
/*                  MetaModem                   */
/*    Copyright 1997,1998 MetaSoft, Co. Ltd.    */
/*             All rights reserved              */
/*                                              */
/* File: v34_encoder.h                          */
/* Protocol: v34                                */
/* Author: Yuri Ratsin                          */
/* Comment: v34 encoder implementation          */
/*                                              */
/************************************************/

#ifndef __v34_encoder__
#define __v34_encoder__

#include "scram.h"
#include "shellmap.h"
#include "vxx_targ.h"

#ifndef _NoPack_
#pragma pack(push,8)
#endif

extern short const coords[2*416];

typedef short v34_mapping_block[16];

typedef struct {
  unsigned char tab[64][16];
} stXXtab, *stXXtab_ptr;

typedef struct {
  unsigned char tab[16][16];
} st16tab, *st16tab_ptr;

typedef struct {
  unsigned char tab[32][16];
} st32tab, *st32tab_ptr;

typedef struct {
  unsigned char tab[64][16];
} st64tab, *st64tab_ptr;

#if !defined(complex_defined)

#define complex_defined 1
typedef struct {
  int Re, Im;
} complex, *complex_ptr;

typedef enum { state16, state32, state64 } TrellisEncoder;

#endif


#define XOFF 3

typedef struct {
  v34_mapping_block _mp;  
  stXXtab_ptr _conv_enc;
  int _b;
  int _K;
  int _M;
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
  /*int*/int32 _Kmask;
  complex _x[8+XOFF];
  complex _p;
  complex _c_new;
  unsigned _v0;
  unsigned _u0;
  int _z;
  complex _h[3];
  unsigned _state;
  int _filterON;
  Scrambler _Sc;
} v34_encode_ctx,*v34_encode_ctx_ptr;

void __fastcall v34_encode_init( /* initiate V.34 encoder */
  v34_encode_ctx_ptr ctx, /*encoding channel context*/
  Scrambler scrm,         /*scrambler*/
  int ib,                 /*number of bits per mapping frame*/
  int iK,                 /*number of bits put into shell mapper*/
  int iM,                 /*number of rings*/
  int iL,                 /*number of signal points*/
  int iSWP,               /*switch pattern*/
  int iP,                 /*number of mapping frames per data frame*/
  int iAMP,               /*auxiliary channel multiplexing pattern, AMP==0 - no auxiliary channel*/
  int iJ,                 /*number of data frames in superframe*/
  TrellisEncoder te       /*trellis encoder to be used*/
         );

void __fastcall v34_encode_set_precoder( v34_encode_ctx_ptr ctx,
             short hr0, short hi0, short hr1, short hi1, short hr2, short hi2);

short* __fastcall v34_encode( v34_encode_ctx_ptr ctx); 

#ifndef _NoPack_
#pragma pack(pop)
#endif

#endif

