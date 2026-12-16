/************************************************/
/*                  MetaModem                   */
/*    Copyright 1997,1998 MetaSoft, Co. Ltd.    */
/*             All rights reserved              */
/*                                              */
/* File: v34_encoder.c                          */
/* Protocol: v34                                */
/* Author: Yuri Ratsin                          */
/* Comment: v34 encoder implementation          */
/*                                              */
/************************************************/

#include "shellmap.h"
#include "v34_enc.h"

#if defined(SingleChannel)
static v34_mapping_block mp;
static stXXtab_ptr conv_enc;
static int b;
static int K;
static int M;
static int L;
static int SWP;
static int P;
static int AMP;
static int J;
static int q;
static int qmask;
static shell_map_ctx smc;
static int Pcount;
static HDFcount;
static int BIP;
static int BIPshift;
static int Kmask;
static complex x[8+XOFF];
static complex p;
static complex c_new;
static unsigned int v0;
static unsigned int u0;
static int z;
static complex h[3];
static unsigned int state;
static Scrambler Sc;
static int filterON;
#else
#define mp ctx->_mp
#define conv_enc ctx->_conv_enc
#define b ctx->_b
#define K ctx->_K
#define M ctx->_M
#define L ctx->_L
#define SWP ctx->_SWP
#define P ctx->_P
#define AMP ctx->_AMP
#define J ctx->_J
#define q ctx->_q
#define qmask ctx->_qmask
#define smc ctx->_smc
#define Pcount ctx->_Pcount
#define HDFcount ctx->_HDFcount
#define BIP ctx->_BIP
#define BIPshift ctx->_BIPshift
#define Kmask ctx->_Kmask
#define x ctx->_x
#define p ctx->_p
#define c_new ctx->_c_new
#define v0 ctx->_v0
#define u0 ctx->_u0
#define z ctx->_z
#define h ctx->_h
#define state ctx->_state
#define ScDescr ctx->_ScDescr
#define Sc      ctx->_Sc
#define filterON ctx->_filterON
#endif

#include "t163264e.h"

short const coords[2*416]={
  1,   1,    -3,   1,     1,  -3,    -3,  -3,     1,   5,
  5,   1,    -3,   5,     5,  -3,     5,   5,    -7,   1,
  1,  -7,    -7,  -3,    -3,  -7,    -7,   5,     5,  -7,
  1,   9,     9,   1,    -3,   9,     9,  -3,    -7,  -7,
  5,   9,     9,   5,   -11,   1,     1, -11,    -7,   9,
-11,  -3,     9,  -7,    -3, -11,   -11,   5,     5, -11,
  9,   9,     1,  13,    13,   1,   -11,  -7,    -7, -11,
 -3,  13,    13,  -3,     5,  13,    13,   5,   -11,   9,
  9, -11,    -7,  13,    13,  -7,   -15,   1,     1, -15,
-15,  -3,    -3, -15,   -11, -11,     9,  13,    13,   9,
-15,   5,     5, -15,   -15,  -7,    -7, -15,     1,  17,
-11,  13,    17,   1,    13, -11,    -3,  17,    17,  -3,
-15,   9,     9, -15,     5,  17,    17,   5,    -7,  17,
 13,  13,    17,  -7,   -15, -11,   -11, -15,   -19,   1,
  1, -19,     9,  17,    17,   9,   -19,  -3,    -3, -19,
-19,   5,     5, -19,   -15,  13,    13, -15,   -11,  17,
-19,  -7,    17, -11,    -7, -19,     1,  21,   -19,   9,
 21,   1,     9, -19,    -3,  21,    21,  -3,   -15, -15,
 13,  17,    17,  13,     5,  21,    21,   5,   -19, -11,
-11, -19,    -7,  21,    21,  -7,   -15,  17,    17, -15,
  9,  21,    21,   9,   -19,  13,   -23,   1,    13, -19,
  1, -23,   -23,  -3,    -3, -23,   -23,   5,     5, -23,
-11,  21,    21, -11,    17,  17,   -23,  -7,    -7, -23,
-19, -15,   -15, -19,    13,  21,    21,  13,   -23,   9,
  9, -23,     1,  25,    25,   1,    -3,  25,    25,  -3,
  5,  25,   -19,  17,    25,   5,   -23, -11,    17, -19,
-11, -23,   -15,  21,    21, -15,    -7,  25,    25,  -7,
-23,  13,    13, -23,     9,  25,    25,   9,   -19, -19,
 17,  21,    21,  17,   -27,   1,     1, -27,   -27,  -3,
 -3, -27,   -11,  25,    25, -11,   -27,   5,   -23, -15,
-15, -23,     5, -27,   -27,  -7,    -7, -27,    13,  25,
 25,  13,   -19,  21,    21, -19,   -27,   9,     9, -27,
-23,  17,    17, -23,     1,  29,    29,   1,    -3,  29,
-15,  25,    29,  -3,   -27, -11,    25, -15,   -11, -27,
  5,  29,    29,   5,    21,  21,    -7,  29,    29,  -7,
-23, -19,   -19, -23,   -27,  13,    13, -27,    17,  25,
 25,  17,     9,  29,    29,   9,   -27, -15,   -15, -27,
-11,  29,   -31,   1,    29, -11,     1, -31,   -23,  21,
-31,  -3,    21, -23,    -3, -31,   -19,  25,   -31,   5,
 25, -19,     5, -31,    13,  29,    29,  13,   -31,  -7,
 -7, -31,   -27,  17,    17, -27,   -31,   9,     9, -31,
-23, -23,   -15,  29,    21,  25,    25,  21,    29, -15,
-31, -11,   -11, -31,     1,  33,    33,   1,   -27, -19,
-19, -27,    -3,  33,    33,  -3,     5,  33,    33,   5,
 17,  29,    29,  17,   -31,  13,    13, -31,    -7,  33,
 33,  -7,   -23,  25,    25, -23,     9,  33,   -27,  21,
 33,   9,    21, -27,   -31, -15,   -15, -31,   -19,  29,
 29, -19,   -11,  33,    33, -11,   -35,   1,     1, -35,
/*240*/-35, -3,/*241*/ -3,-35,/*242*/ 25, 25,/*243*/-31, 17,/*244*/-35,  5,
/*245*/ 17,-31,/*246*/  5,-35,/*247*/ 13, 33,/*248*/ 33, 13,/*249*/-27,-23,
/*250*/-23,-27,/*251*/-35, -7,/*252*/ -7,-35,/*253*/ 21, 29,/*254*/ 29, 21,
/*255*/-35,  9,/*256*/  9,-35,/*257*/-15, 33,/*258*/ 33,-15,/*259*/-31,-19,
/*260*/-19,-31,/*261*/-35,-11,/*262*/-11,-35,/*263*/-27, 25,/*264*/ 25,-27,
/*265*/  1, 37,/*266*/-23, 29,/*267*/ 37,  1,/*268*/ 29,-23,/*269*/ -3, 37,
/*270*/ 17, 33,/*271*/ 33, 17,/*272*/ 37, -3,/*273*/  5, 37,/*274*/-35, 13,
/*275*/ 37,  5,/*276*/ 13,-35,/*277*/-31, 21,/*278*/ 21,-31,/*279*/ -7, 37,
/*280*/ 37, -7,/*281*/  9, 37,/*282*/-19, 33,/*283*/ 37,  9,/*284*/-35,-15,
/*285*/ 33,-19,/*286*/-15,-35,/*287*/-27,-27,/*288*/ 25, 29,/*289*/ 29, 25,
/*290*/-11, 37,/*291*/ 37,-11,/*292*/-31,-23,/*293*/-23,-31,/*294*/-35, 17,
/*295*/ 17,-35,/*296*/-39,  1,/*297*/  1,-39,/*298*/ 21, 33,/*299*/ 33, 21,
/*300*/-39, -3,/*301*/ -3,-39,/*302*/ 13, 37,/*303*/ 37, 13,/*304*/-39,  5,
/*305*/  5,-39,/*306*/-27, 29,/*307*/-39, -7,/*308*/ 29,-27,/*309*/ -7,-39,
/*310*/-31, 25,/*311*/-35,-19,/*312*/ 25,-31,/*313*/-19,-35,/*314*/-15, 37,
/*315*/ 37,-15,/*316*/-39,  9,/*317*/  9,-39,/*318*/-23, 33,/*319*/ 33,-23,
/*320*/-39,-11,/*321*/-11,-39,/*322*/ 17, 37,/*323*/ 37, 17,/*324*/-35, 21,
/*325*/ 21,-35,/*326*/  1, 41,/*327*/ 29, 29,/*328*/ 41,  1,/*329*/ -3, 41,
/*330*/-39, 13,/*331*/ 41, -3,/*332*/-31,-27,/*333*/-27,-31,/*334*/ 13,-39,
/*335*/  5, 41,/*336*/ 41,  5,/*337*/ 25, 33,/*338*/ 33, 25,/*339*/ -7, 41,
/*340*/-19, 37,/*341*/ 41, -7,/*342*/ 37,-19,/*343*/-39,-15,/*344*/-15,-39,
/*345*/-35,-23,/*346*/-23,-35,/*347*/  9, 41,/*348*/ 41,  9,/*349*/-11, 41,
/*350*/-31, 29,/*351*/ 41,-11,/*352*/ 29,-31,/*353*/ 21, 37,/*354*/ 37, 21,
/*355*/-39, 17,/*356*/ 17,-39,/*357*/-27, 33,/*358*/ 33,-27,/*359*/ 13, 41,
/*360*/-35, 25,/*361*/ 41, 13,/*362*/-43,  1,/*363*/ 25,-35,/*364*/  1,-43,
/*365*/-43, -3,/*366*/ -3,-43,/*367*/-43,  5,/*368*/  5,-43,/*369*/-39,-19,
/*370*/-19,-39,/*371*/-23, 37,/*372*/-43, -7,/*373*/ 37,-23,/*374*/ -7,-43,
/*375*/-15, 41,/*376*/ 41,-15,/*377*/-31,-31,/*378*/ 29, 33,/*379*/ 33, 29,
/*380*/-43,  9,/*381*/  9,-43,/*382*/-35,-27,/*383*/-27,-35,/*384*/-39, 21,
/*385*/ 21,-39,/*386*/ 17, 41,/*387*/ 41, 17,/*388*/-43,-11,/*389*/-11,-43,
/*390*/ 25, 37,/*391*/ 37, 25,/*392*/-43, 13,/*393*/ 13,-43,/*394*/  1, 45,
/*395*/ 45,  1,/*396*/ -3, 45,/*397*/ 45, -3,/*398*/-19, 41,/*399*/ 41,-19,
/*400*/  5, 45,/*401*/-31, 33,/*402*/ 45,  5,/*403*/-39,-23,/*404*/ 33,-31,
/*405*/-23,-39,/*406*/-35, 29,/*407*/ 29,-35,/*408*/ -7, 45,/*409*/ 45, -7,
/*410*/-43,-15,/*411*/-15,-43,/*412*/-27, 37,/*413*/ 37,-27,/*414*/  9, 45,
/*415*/ 45,  9
};

static unsigned char const way8label[4][4]={
 {0, 5, 4, 1},
 {7, 2, 3, 6},
 {4, 1, 0, 5},
 {3, 6, 7, 2}
};

static unsigned char const conv_enc_input[8][8]={
{ 0, 0, 1, 1, 8, 8, 9, 9},
{ 3, 2, 2, 3,11,10,10,11},
{ 5, 5, 4, 4,13,13,12,12},
{ 6, 7, 7, 6,14,15,15,14},
{ 8, 8, 9, 9, 0, 0, 1, 1},
{11,10,10,11, 3, 2, 2, 3},
{13,13,12,12, 5, 5, 4, 4},
{14,15,15,14, 6, 7, 7, 6}
};

#define quantize(j,i) \
/* rounding 7 fractional to the nearest multiple of 2w */\
/* w=1, when b<56; w=2, when b>=56. Result is integer. */\
  if (b<56) {\
    i=((j<0)?((j+(1<<(8-1)))>>7):((j+((1<<(8-1))-1))>>7)); i&=/*0xFFFFFFFE*/(~1);\
  } else {\
    i=((j<0)?((j+(1<<(9-1)))>>7):((j+((1<<(9-1))-1))>>7)); i&=/*0xFFFFFFFC*/(~3);\
  }



#define s_early labels[0]
#define s_late  labels[1]

static unsigned const BitsPerI[20] = { 2,2,2,2, 3,2,2,2, 0,0,0,0, 3,3,3,2, 3,3,3,3 };

short* __fastcall v34_encode( v34_encode_ctx_ptr ctx) {
 rings mjk;
 int i,j,n,m;
 unsigned ibits[4];
 unsigned qbits[8];

#if 1
  {/*parser (with AMP)*/
    card32 r0;
    if (K) { /*shell mapper is active*/
      /*Si,1,...,Si,k-1 bits*/
      if ((SWP>>Pcount)&1) r0= (card32)K; else r0= (card32)(K-1);
      r0= GetNbits(Sc,(unsigned)r0);
      /*1-st groups of I & Q bits*/
      if ((AMP)&&((AMP>>Pcount)&1)) { /*AMP bit*/
	ibits[0]= (unsigned)(GetAuxBit(Sc))|((unsigned)GetNbits(Sc,2)<<1);
      }else { /*no AMP - all 3 I bits - data bits*/
	ibits[0]= (unsigned)GetNbits(Sc,3);
      }/*if*/
      qbits[0]= (unsigned)GetNbits(Sc,(unsigned)q); qbits[1]= (unsigned)GetNbits(Sc,(unsigned)q);
      /*groups 2,3,4 of I & Q bits*/
      for (i=1; i<4; i++) {
	ibits[i]= (unsigned)GetNbits(Sc,3); j= i<<1;
	qbits[j]= (unsigned)GetNbits(Sc,(unsigned)q); qbits[j+1]= (unsigned)GetNbits(Sc,(unsigned)q);
      }/*for*/
      /*shell mapper*/
      shell_map(&smc, r0, mjk); /*r0->mjk convertion*/
    }else {
      int fr=b-1+((SWP>>Pcount)&1);
      r0= (card32)0;
      for (i=0;i<8;i++) { qbits[i]=0; mjk[i]= 0; }
      i= (fr-8)<<2;

      /*1-st group*/
      if ((AMP)&&((AMP>>Pcount)&1)) { /*AMP bit*/
	ibits[0]= (unsigned)(GetAuxBit(Sc))||((unsigned)GetNbits(Sc,BitsPerI[i++]-1u)<<1);
      }else { /*no AMP - all 3 I bits - data bits*/
	ibits[0]= (unsigned)GetNbits(Sc,BitsPerI[i++]);
      }/*if*/
      /*groups 2,3,4*/
      for (j=1; j<4; j++) ibits[j]= (unsigned)GetNbits(Sc,BitsPerI[i++]);
    }
    /*mapping frame index (within data frame)*/
    if (--Pcount<0) Pcount= P-1;
  }
#else
  {/*parse data (no AMP assumed !!!)*/
    card32 r0;
    if (K) {
      if ((SWP>>Pcount)&1) { r0= GetNbits(Sc,K); }
      else                 { r0= GetNbits(Sc,K-1); }
      for (i=0; i<4; i++) {
	ibits[i]= (unsigned)GetNbits(Sc,3); j= i<<1;
	qbits[j]= (unsigned)GetNbits(Sc,q); qbits[j+1]= (unsigned)GetNbits(Sc,q);
      }/*for*/
      shell_map(&smc, r0, mjk); /*r0->mjk convertion*/
    }else {
      int fr=b-1+((SWP>>Pcount)&1);
      r0=(card32)0;
      for (i=0;i<8;i++) { qbits[i]=0; mjk[i]= 0; }
      i= (fr-8)<<2;
      for (j=0; j<4; j++) ibits[j]= (unsigned)GetNbits(Sc,BitsPerI[i++]);
    }
    if (--Pcount<0) Pcount= P-1;
  }
#endif

  n=0;
  for (m=0; m<4; m++) { /*4 4D point cycle*/

    unsigned int labels[2];
    complex c_old;
    complex v; /*unrotated points*/
    complex u; /*rotated points*/
    int w;     /*rotation*/
    for (;;) {
      { /*get initial point*/
	int map_index = ((mjk[n]<<q) + (int)qbits[n])<<1;
	v.Re=coords[map_index];
	v.Im=coords[map_index + 1];
      }
      if (n&1) { /*calc rotational factor, update z*/
	w=(int)((z+((ibits[m]&1)<<1)+u0)&3);
      }else {
	w=z=(z+(int)(ibits[m]>>1))&3;
      }
      if      (w==0) { u.Re =  v.Re; u.Im =  v.Im; }
      else if (w==1) { u.Re =  v.Im; u.Im = -v.Re; }
      else if (w==2) { u.Re = -v.Re; u.Im = -v.Im; }
      else           { u.Re = -v.Im; u.Im =  v.Re; }
      /*calc y(n)*/
      u.Re += c_new.Re;
      u.Im += c_new.Im;
      /*calc encoder output*/
      mp[(n<<1)]  = (short) (x[XOFF+n].Re= (u.Re<<7) - p.Re);
      mp[(n<<1)+1]= (short) (x[XOFF+n].Im= (u.Im<<7) - p.Im);

      labels[n&1]=way8label[(u.Re>>1)&3][(u.Im>>1)&3]; /* calc label */
      n++; /* feed back for next 2D symbol */
      c_old = c_new;
      if (filterON) {
	int32 L_temp;
	/* precoder_filter_real(i) */
	/* h's are stored 2:14 = */
	/* 1 sign bit, 1 magnitude bit, 14 fractional */
	/* x's are stored  9:7 = 1 */
	/* sign bit, 8 magnitude bits, 7 fractional */
	/* not sure about x's */
	/* so product is 11:21 - 2 sign bits (?) */
	/* 9 magnitude, 21 fractional */
	/*p.Re*/L_temp= int_mul16(x[XOFF+n-1].Re,h[0].Re)-int_mul16(x[XOFF+n-1].Im,h[0].Im) +
	      int_mul16(x[XOFF+n-2].Re,h[1].Re)-int_mul16(x[XOFF+n-2].Im,h[1].Im) +
	      int_mul16(x[XOFF+n-3].Re,h[2].Re)-int_mul16(x[XOFF+n-3].Im,h[2].Im);
	p.Re=(int)((L_temp<0L)?((L_temp+(1<<(14-1)))>>14):((L_temp+((1<<(14-1))-1))>>14));
	quantize(p.Re, c_new.Re);
	/*p.Im*/L_temp= int_mul16(x[XOFF+n-1].Im,h[0].Re)+int_mul16(x[XOFF+n-1].Re,h[0].Im) +
	      int_mul16(x[XOFF+n-2].Im,h[1].Re)+int_mul16(x[XOFF+n-2].Re,h[1].Im) +
	      int_mul16(x[XOFF+n-3].Im,h[2].Re)+int_mul16(x[XOFF+n-3].Re,h[2].Im);
	p.Im=(int)((L_temp<0)?((L_temp+(1<<(14-1)))>>14):((L_temp+((1<<(14-1))-1))>>14));
	quantize(p.Im, c_new.Im);
      }else {
	p.Re=p.Im=c_new.Re=c_new.Im=0;
      }
      if (n&1) {
#define c0 (((c_old.Re+c_old.Im)>>1)^((c_new.Re+c_new.Im)>>1))
/* #define y0 (state&1) */
	v0=0;
	if (--HDFcount<=0) {
/*      if (!(--HDFcount)) {*/
	  HDFcount=2*P;
	  v0=(unsigned)((BIP>>BIPshift)&1);
	  if (BIPshift) BIPshift--; else BIPshift=(2*J-1);
	}
	u0 = (state^c0^v0)&1;
      }else {
	int y1234=conv_enc_input[s_early][s_late];
/* #define y1234 (conv_enc_input[s_early][s_late]) */
	state = conv_enc->tab[state][y1234];
	break;
      }
    }
  }
  x[XOFF-3] = x[XOFF+5];
  x[XOFF-2] = x[XOFF+6];
  x[XOFF-1] = x[XOFF+7];
  return mp;
}

static unsigned char const q_tab[32]=
{0,1,0,2,0,0,0,3,0,0,0,0,0,0,0,4,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,5};

void __fastcall v34_encode_init( /*initiate V.34 encoder*/
  v34_encode_ctx_ptr ctx, /*encoding channel context*/
  Scrambler scrm,         /*scrambler*/
  int ib,                 /*number of bits per mapping frame*/
  int iK,                 /*number of bits put into shell mapper*/
  int iM,                 /*number of rings*/
  int iL,                 /*number of signal points*/
  int iSWP,               /*switch pattern*/
  int iP,                 /*number of mapping frames per data frame*/
  int iAMP,               /*auxiliary channel multiplexing pattern*/
  int iJ,                 /*number of data frames in superframe*/
  TrellisEncoder stateXX /*trellis encoder to be used*/
	 )
{

 int i;
  b=ib; K=iK; M=iM; L=iL; SWP=iSWP; P=iP; AMP=iAMP; J=iJ;
  if      (stateXX==state16) { conv_enc=(stXXtab_ptr)&conv_enc16; }
  else if (stateXX==state32) { conv_enc=(stXXtab_ptr)&conv_enc32; }
  else if (stateXX==state64) { conv_enc=(stXXtab_ptr)&conv_enc64; }
  Sc= scrm;
  qmask=((L/M)>>2)-1; q=q_tab[qmask];
  Pcount= P-1;
  if (J==7) BIP=0x1DFE; else BIP=0x77FA;
  HDFcount=1;
  BIPshift=1;
  Kmask=((int32)1<<K)-1;
  c_new.Re=0;c_new.Im=0;p.Re=0;p.Im=0;state=0;
  u0=0;z=0;
  for(i=0; i<11; i++) x[i].Re = x[i].Im = 0;
  for(i=0; i<3; i++)  h[i].Im = h[i].Re = 0;
  shell_map_init(&smc,M,K);
}

void __fastcall v34_encode_set_precoder( v34_encode_ctx_ptr ctx,
	     short hr0, short hi0, short hr1, short hi1, short hr2, short hi2) {

  h[0].Re= hr0; h[0].Im= hi0; h[1].Re= hr1; h[1].Im= hi1; h[2].Re= hr2; h[2].Im= hi2;
  if (h[0].Re||h[0].Im||h[1].Re||h[1].Im||h[2].Re||h[2].Im)
    filterON=1;
  else
    filterON=0;
}/*v34_encode_set_precoder*/

