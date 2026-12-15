/************************************************/
/*                  MetaModem                   */
/*       Copyright 1999 MetaSoft, Co. Ltd.      */
/*             All rights reserved              */
/*                                              */
/* File: v90dig.c                               */
/* Protocol: v90 digital                        */
/* Author: Andrew Zinchenko                     */
/* Comment: v90 digital transmitter             */
/*                                              */
/************************************************/
#include "v90dig.h"
#include "mtrace.h"
#include "v90encdb.h"
#include "alaw.h"
#include "tracer.h"

/*** DEFINITIONS ***/

#define ChannelNumber     v90DigCx->_ChannelNumber
#define TxtChanNum        ChannelNumber
#define scrm              v90DigCx->_scrm
#define iS                v90DigCx->_iS
#define iSr               v90DigCx->_iSr
#define alaw              v90DigCx->_alaw
#define ucode2lin         v90DigCx->_ucode2lin
#define Uinfo             v90DigCx->_Uinfo
/* modulus encoder (ME) & mapper */
#define iK                v90DigCx->_iK
#define mModuli           v90DigCx->_mModuli
#define mMasks            v90DigCx->_dtstrg._mMasks
#define CnstllIndx        v90DigCx->_CnstllIndx
#define Constellations    v90DigCx->_Constellations
#define FlagSet           v90DigCx->_FlagSet
/* constellation prameters copy*/
#define c_iK              v90DigCx->_c_iK
#define c_mModuli         v90DigCx->_c_mModuli
#define c_CnstllIndx      v90DigCx->_c_CnstllIndx
#define c_Constellations  v90DigCx->_c_Constellations
/* spectral shaper (SSh) */
#define fcA1              v90DigCx->_fcA1
#define fcA2              v90DigCx->_fcA2
#define fcB1              v90DigCx->_fcB1
#define fcB2              v90DigCx->_fcB2
#define bestWn            v90DigCx->_bestWn
#define fx                v90DigCx->_fx
#define fy                v90DigCx->_fy
#define fv                v90DigCx->_fv
#define fw                v90DigCx->_fw
#define fX                v90DigCx->_fX
#define fV                v90DigCx->_fV
#define fY                v90DigCx->_fY
#define LookAhead         v90DigCx->_LookAhead
#define mprUTrack         v90DigCx->_mprUTrack
#define difTrack          v90DigCx->_difTrack
#define pwS               v90DigCx->_pwS
#define prS               v90DigCx->_prS
#define pwM               v90DigCx->_pwM
#define prM               v90DigCx->_prM
#define last_t            v90DigCx->_last_t
#define difMask           v90DigCx->_difMask
#define tMask             v90DigCx->_tMask
#define JCntr             v90DigCx->_JCntr
#define diffEncoder       v90DigCx->_diffEncoder
#define SRule             v90DigCx->_SRule

/*FlagSet operations*/
#define fon(x)   (FlagSet&(x))
#define foff(x)  (!(FlagSet&(x)))
#define fset(x)  FlagSet|= (x)
#define fclr(x)  FlagSet&= ~(x)
/*FlagSet bits*/
#define FirstDataFrame 1
#define shortFormat    2
#define PopularFilter  4

/*DIL generator*/
#define dilN              v90DigCx->_dtstrg._dil._N
#define Lsp               v90DigCx->_dtstrg._dil._Lsp
#define Ltp               v90DigCx->_dtstrg._dil._Ltp
#define Lc                v90DigCx->_dtstrg._dil._Lc
#define REF               v90DigCx->_dtstrg._dil._REF
#define SP                v90DigCx->_dtstrg._dil._SP
#define TP                v90DigCx->_dtstrg._dil._TP
#define TS                v90DigCx->_dtstrg._dil._TS
#define dilCnt1           v90DigCx->_dtstrg._dil._dilCnt1
#define dilCnt2           v90DigCx->_dtstrg._dil._dilCnt2
#define dilCnt3           v90DigCx->_dtstrg._dil._dilCnt3
#define dilCnt4           v90DigCx->_dtstrg._dil._dilCnt4
#define codeSeg           v90DigCx->_dtstrg._dil._codeSeg


/*** CONSTANTS ***/
static unsigned PjMASK[4]={0u,32u,16u,8u};  /*use for forming of dif. encoding index*/
static unsigned TjMASK[4]={63u,63u,7u,3u};  /*sign bits mask in one spec.shaper frame*/
static unsigned TperSF[4]={0u,6u,3u,2u};    /*number of sign bits per one SSh frame*/
static unsigned RULES[4]={0u,0x3fu,0x15u,0x2au}; /*sign inversion rules*/


/*** SPECTRAL SHAPER ***/
/*get one data frame. Sign bits diff. encoded and stored to cycle difTrack buffer.
  Data bits (PCM bits) goes through modulus encoder and stored to mprUTrack buffer*/
static void __fastcall getDataFrame(v90DigChan v90DigCx) {
 int i,j,sign;
 unsigned s,s2,t,meOut[6]= {0u,0u,0u,0u,0u,0u};
 unsigned pjmsk=PjMASK[iSr],tjmsk=TjMASK[iSr],finbit= tjmsk+1, tshft=TperSF[iSr];
 int64 meFrame,*mask, lv2;
 int32 sv, sv2, sx;

  /*sign bits*/
  if (!iSr) { /*disable spectral shaping*/
    s= (GetNbits(scrm,6)^last_t);
    i=6; t= 0u;
    do {
      t>>=1u;
      if ((s2=s&1u)==1u) t|=0x20u;
      s= (s>>1u)^s2;
    } while (--i>0);
    last_t= s2; difTrack[pwS]= (t|finbit); pwS= (pwS+1)&15;
  } else {
    /*get all bits per one SSh frame and first diff.encoding*/
    s= (unsigned)diffEncoder[GetNbits(scrm,(unsigned)iS)|(last_t&pjmsk)];
    i= iSr-1; t= difTrack[(pwS-1)&15];
    do { /*second dif. encoding for each SSh frame sign bits*/
      t^= (s&tjmsk); difTrack[pwS]= (t|finbit); pwS=(pwS+1)&15; s2=s; s>>=tshft;
    } while(--i>=0);
    last_t=s2;
  }/*if*/

  /*PCM bits*/
  i= iK-32;
  if (i<=0) { load64b(meFrame,GetNbits(scrm,(unsigned)iK),0) }
  else      { load64b(meFrame,GetNbits(scrm,32u),GetNbits(scrm,(unsigned)i)) }

  /*modulus encoder. Two versions are implemented: 32bit and 64bit versions.*/
  i= 5;  mask= mMasks+41;
  if (fon(shortFormat)) {    /*32-bit arithmetic*/
    getl64b(sv,meFrame)
    do { j=7;           /*for each moduli Mi*/
      do {               /*modulus division*/
        sv2= sv; meOut[i]<<= 1; getl64b(sx,*mask) mask--; sv-= sx;
        if (sv<0) sv= sv2; else meOut[i]+= 1;
      } while(--j>0);
    } while(--i>=0);
  } else {              /*64-bit arithmetic*/
    do { j=7;           /*for each moduli Mi*/
      do {              /*modulus division*/
        eq64b(lv2,meFrame) meOut[i]<<= 1; sub64b(meFrame,*mask,sign)  mask--;
        if (!sign) {eq64b(meFrame,lv2)} else meOut[i]+= 1;
      } while(--j>0);
    } while(--i>=0);
  }/*if*/
  for (i=0; i<6; ++i) {  /*store to track*/
    mprUTrack[pwM]= (short) Constellations[(CnstllIndx[i]<<7u)+meOut[i]];
    pwM= (pwM+1)&31;
  }/*for*/
}/*getDataFrame*/


#define Mapper(_x) {int _s; _s=(int)_x&1; _x=(int32)ucode2lin[_x>>1]; if (!_s) _x=-_x;}


/*spectral shaper. Recursive function. Run over current branch of trellis
  binary tree (sign inversion rules decision).*/
static card32 __fastcall SpectralShaper(v90DigChan v90DigCx, int rule, int mi, int di,
                                        int i) {
 int32 xn, yn, vn;
 card32 wn,wn1;
 unsigned t;

  /*get next sign bits and apply inversion rule*/
  t= difTrack[di]^(RULES[rule]&TjMASK[iSr]); di=(di+1)&15;
  do { /*for each PCM code per one spectral shaper frame*/
    /*get next PCM byte, apply sign and convert to a(u)-law linear value*/
    xn=(int32)((unsigned)mprUTrack[mi]+(t&1u)); mi= (mi+1)&31; Mapper(xn)
    /*spectral shaper filter*/
    if (fon(PopularFilter)) {
      yn=xn+fy[i]; vn= yn;
    }else {
      yn=xn-((fcB1*fx[i])>>6)+((fcA1*fy[i])>>6);
      vn=yn-((fcB2*fy[i])>>6)+((fcA2*fv[i])>>6);
    }/*if*/
    wn= (card32)abs(vn);
    if (wn<(card32)0xffffu) wn= (wn*wn)+fw[i];
    else wn= ~(card32)0u;
    if ((fon(FirstDataFrame))&&(rule==0)) wn= 0u;
    /*compare to best estimation and overflow protection*/
    if ((wn>bestWn)||(wn<fw[i])) return ~(card32)0x0u;
  /*if (wn<fw[i]) wn= ~(card32)0x0u;*/
    fx[i]= xn; fy[i]= yn; fv[i]= vn; fw[i]= wn;
  } while ((t>>=1u)!=1u);
  if (++i>LookAhead) {  /*peak of binary tree*/
    if (wn<bestWn) bestWn=wn;
  } else {              /*next two branches*/
    rule= (rule<<1)&3;
    fx[i]= fx[i-1]; fy[i]= fy[i-1]; fv[i]= fv[i-1]; fw[i]= fw[i-1];
    wn= SpectralShaper(v90DigCx,rule,mi,di,i);
    fx[i]= fx[i-1]; fy[i]= fy[i-1]; fv[i]= fv[i-1]; fw[i]= fw[i-1];
    wn1=SpectralShaper(v90DigCx,rule+1,mi,di,i);
    if (wn1<wn) wn=wn1;
  }/*if*/
  return wn;
}/*SpectralShaper*/


/*v90 encoder. Generate one data frame (>= 1 spectral shaper frame)*/
void __fastcall v90_GetDataFrame(v90DigChan v90DigCx,short *Data) {

 card32 w,w2;
 int32 x,y,v;
 int rule,handled= 0; unsigned t;

  do {
/*  if ((iSr)&&(foff(FirstDataFrame))) {*/ /*spectral shaping enabled*/
    if (iSr) { /*spectral shaping enabled*/
      /*get data frame if it is necessary*/
      while (JCntr<(iSr+LookAhead)) { getDataFrame(v90DigCx); JCntr+= iSr; } JCntr--;
      /*first two branches*/
      rule= (int)(SRule<<1u)&3; bestWn= ~0x0u;

/*    fx[0]= fX = 0; fy[0]= fY = 0; fv[0]= fV = 0; fw[0]= 0u;*/
      fx[0]= fX; fy[0]= fY; fv[0]= fV; fw[0]= 0u;
      w= SpectralShaper(v90DigCx,rule,prM,prS,0);
      x= fx[0]; y= fy[0]; v= fv[0]; SRule= (unsigned)rule;

/*    fx[0]= fX = 0; fy[0]= fY = 0; fv[0]= fV = 0; fw[0]= 0u;*/
      fx[0]= fX; fy[0]= fY; fv[0]= fV; fw[0]= 0u;
      w2= SpectralShaper(v90DigCx,++rule,prM,prS,0);

      /*choose best step and then save best results*/
      if (w2<w) { x= fx[0]; y= fy[0]; v= fv[0]; SRule= (unsigned)rule;}
      fX= x; fY= y; fV= v;

      /*final sign inversion rules applying*/
      t= difTrack[prS]^(RULES[SRule]&TjMASK[iSr]);
    } else { /*spectral shaping disabled*/
      getDataFrame(v90DigCx); t= difTrack[prS];
    }/*if*/
    prS=(prS+1)&15;
    /*store in the output buffer*/
    do {
      *Data++= (short)(mprUTrack[prM]+(short)(t&1u));
      prM=(prM+1)&31u; handled++; t>>= 1u;
    } while(t!=1u);
  } while (handled<6);

  fclr(FirstDataFrame);
}/* v90_GetDataFrame*/



/*** STARTUP SIGNALS GENERATION ***/

/* modulate startup signals*/
void __fastcall v90_StartupSignals(v90DigChan v90DigCx, card32 frame, int size,
                                   short *Data, unsigned diff_encoding) {
 unsigned b, last_bit= last_t;
  frame=Scrm24_NN(scrm,frame,size);
  do {
    b= (unsigned)frame&1u; b^= (last_bit&diff_encoding);
    *Data++= (short)((unsigned)Uinfo+b); last_bit= b;
    frame>>=1u;
  } while (--size>0);
  last_t= last_bit;
}/*v90_StartupSignals*/


/*generate one Sd or !Sd frame (6 u-bytes).
  Data - output ucode buffer, format: xxxxxxxs,
  Sd_not_nSd (1/0) => S / !S */
void __fastcall v90_fillSdFrame(v90DigChan v90DigCx, short *Data, int Sd_not_nSd) {
 short u= (short)(Uinfo+32);
  if (Sd_not_nSd) {
    Data[0]=Data[2]= (short)(u+1); Data[1]= 1; Data[3]=Data[5]= (short)u; Data[4]=0;
  } else {
    Data[0]=Data[2]= (short)u; Data[1]=0; Data[3]=Data[5]= (short)(u+1); Data[4]=1;
  }/*if*/
}/*v90_fillSdFrame*/

/*generate 6 symbols of Rx/NRx
   Data - output ucode buffer
   RxFrameType: 0 - Ri
                1 - Rd or Rt
                2 - NRi
                3 - NRd or NRt
*/
void __fastcall v90_fillRxFrame(v90DigChan v90DigCx, short *Data, int RxFrameType) {
 short u= (short)Uinfo;
 int i;
  if (RxFrameType&1) {/*Rx/NRx*/
    for (i=0; i<6; ++i) Data[i]=(short) Constellations[(CnstllIndx[i]<<7u)];
    if (RxFrameType&2) { Data[3]++; Data[4]++; Data[5]++; } /*NRx*/
    else               { Data[0]++; Data[1]++; Data[2]++; } /*Rx*/
  }else { /*Ri/NRi*/
    if (RxFrameType&2) { /*NRi*/
      Data[0]=Data[1]=Data[2]= (short)u; Data[3]=Data[4]=Data[5]= (short)(u+1);
    }else { /*Ri*/
      Data[0]=Data[1]=Data[2]= (short)(u+1); Data[3]=Data[4]=Data[5]= (short)u;
    }/*if*/
  }/*if*/
}/*v90_fillRxFrame*/

/*decode Ja and set DIL parameters.
   size - size in short;
   return 1 if dilN==0
         -1 if incorrect size
          0 otherwise */
int  __fastcall v90_DecodeJa(v90DigChan v90DigCx, unsigned short *Ja_frames, int size) {
  unsigned short crd;
  unsigned i, imax;

#if 0
  for (i=0u; i<(unsigned)size; i++) {
    mtbegin(1) mtwordH(Ja_frames[i]) mtend
  }
#endif

  dilCnt1= dilCnt2= dilCnt3= dilCnt4= 0u;
  /*dilN*/
  if (--size<0) return -1;
  dilN= (*Ja_frames++)&0xffu;
  Mes1Num1D("v90. Ja dilN:",dilN)
  if(!dilN) return 1;
  /*Lsp, Ltp*/
  if (--size<0) return -1;
  crd= (*Ja_frames++);
  Lsp= (crd&0x7fu)+1u;
  Ltp= ((crd>>8u)&0x7fu)+1u;
  Mes1Num2D("v90. Ja Lsp,Ltp:",Lsp,Ltp)
  /*SP*/
  for (i=0u, imax= (Lsp+15u)>>4u; i<imax; ++i) {
    if (--size<0) return -1;
    SP[i]= (*Ja_frames++);
    mtbegin(1) mtstr("v90. Ja i,SP[i]:") mtdwordD(i) mtwordH(SP[i]) mtend
  }/*for*/
  /*TP*/
  for (i=0u, imax= (Ltp+15u)>>4u; i<imax; ++i) {
    if (--size<0) return -1;
    TP[i]= (*Ja_frames++);
    mtbegin(1) mtstr("v90. Ja i,TP[i]:") mtdwordD(i) mtwordH(TP[i]) mtend
  }/*for*/
  /*Lc*/
  i= 0u;
  do {
    if (--size<0) return -1;
    crd= (*Ja_frames++);
    Lc[i++]= (card16)(((crd&0x7fu)+1u)*6u);
    Lc[i++]= (card16)((((crd>>8u)&0x7fu)+1u)*6u);
  } while (i<8u);
  Mes1Num4D("v90. Ja Lc[0],...,Lc[3]:",Lc[0],Lc[1],Lc[2],Lc[3])
  Mes1Num4D("v90. Ja Lc[4],...,Lc[7]:",Lc[4],Lc[5],Lc[6],Lc[7])
  /*REFc*/
  i= 0u;
  do {
    if (--size<0) return -1;
    crd= (*Ja_frames++);
    REF[i++]= (card8)((crd&0x7fu)<<1u); REF[i++]= (card8)(((crd>>8u)&0x7fu)<<1u);
  } while (i<8u);
  Mes1Num4D("v90. Ja REF[0],...,REF[3]:",REF[0],REF[1],REF[2],REF[3])
  Mes1Num4D("v90. Ja REF[4],...,REF[7]:",REF[4],REF[5],REF[6],REF[7])
  /*traning symbols TS*/
  i= 0u;
  do {
    if (--size<0) return -1;
    crd= (*Ja_frames++);
    TS[i++]= (card8)((crd&0x7fu)<<1u); TS[i++]= (card8)(((crd>>8u)&0x7fu)<<1u);
/*  Mes1Num3D("v90. Ja i,TS[i],TS[i+1]:",i-2,TS[i-2],TS[i-1])*/
  } while (i<dilN);

  codeSeg= (unsigned)TS[0]>>5u;
  return 0;
}/*v90_DecodeJa*/


/*generate DIL.
   Data - output ucode buffer, format: xxxxxxxs,
   terminate - flag to terminate genaration (on segment boundary)
   return 1 if DIL generation is terminated
          0 otherwise
*/
int __fastcall v90_GenerateDIL(v90DigChan v90DigCx, short *Data, int size,
                               int *Handled, int terminate) {
  unsigned sign, tp, pcm;
  *Handled=0;
  while (size--) {
    sign= ((unsigned)SP[dilCnt1>>4u]>>(dilCnt1&0xfu))&1u; if (++dilCnt1>=Lsp) dilCnt1=0u;
    tp= ((unsigned)TP[dilCnt2>>4u]>>(dilCnt2&0xfu))&1u;   if (++dilCnt2>=Ltp) dilCnt2=0u;
    if (tp) pcm= (unsigned)TS[dilCnt3]; else pcm= (unsigned)REF[codeSeg];
    *Data++= (short)(pcm|sign); (*Handled)++;
    if (++dilCnt4>=Lc[codeSeg]) {
      dilCnt1= dilCnt2= 0u; dilCnt4= 0u;
      if (++dilCnt3>=dilN) dilCnt3= 0u;
      codeSeg= (unsigned)TS[dilCnt3]>>5u;
      if (terminate) return 1;
    }/*if*/
  }/*while*/
  return 0;
}/*v90_GenerateDIL*/




/*** INITS ***/


#define DifEncAndSShprReset  fV= fX= fY= (int32)0; SRule= last_t= 0u; pwS= prS= pwM= prM= JCntr= 0; fset(FirstDataFrame)

/*x_64= x_64*y_int*/
#define mult64(_x64,_y32) { \
 int64 s,a; unsigned b; \
  load64b(s,0,0) eq64b(a,_x64) b= (unsigned)(_y32); \
  while (b) { \
    if (b&1u) { add64b(s,a) } \
    lshift64b(a) b>>= 1u; \
  }/*while*/ \
  eq64b(_x64,s) \
}

/* modulus encoder parameters setting */
static void __fastcall SetMEParameters(v90DigChan v90DigCx) {
 int64 x, x2, *mask;
 int32 sx;
 unsigned i,j;
  load64b(x,1,0)  mask= mMasks;
  for (i=0u; i<6u; ++i) {
    eq64b(x2,x)  j= 7u;
    do { eq64b(*mask,x2)  lshift64b(x2)  mask++; } while (--j>0);
    mult64(x,mModuli[i])
  }/*for*/
  mask--; geth64b(sx,*mask)
  if (sx==0) fset(shortFormat); else fclr(shortFormat);
}/*SetMEParameters*/


/* CP, CPt, CP' frames decoding and encoder parameters setting*/
static int __fastcall DecodeCP(v90DigChan v90DigCx, unsigned short *CP_frame,
                                   int size) {
 unsigned crd, i, j, transcode, imax=0u;
 int mski, idsr, onesPerMask[6];
 unsigned char *p, *p1, ak;
 unsigned short msk[8];
 signed char scx;

  Mes1Num1D("v90. CP frame decoding. size:",size)
  /*word1: CP/CPt,drn,Sr*/
  if (--size<0) return -1;
  i= (unsigned)(*CP_frame++);
  idsr= (int)(i>>2u)&0x1f; /*this is drn*/
  iSr= (int)(i>>13u)&3;

  mtbegin(1)
    mtstr("     CP/CPt:") mtdwordD((i>>1u)&1u)
    mtstr(", drn:")       mtdwordD(idsr)
    mtstr(", silent:")    mtdwordD((i>>12u)&1u)
    mtstr(", Sr: ")       mtdwordD(iSr)
    mtstr(", Ack:")       mtdwordD((i>>15u)&1u)
  mtend
  if (idsr==0) return 1;
  if (i&2u) /*CP*/ idsr+= 20; else /*CPt*/ idsr+= 8;

  /*word2: Codec, TxaRateMask, Id*/
  if (--size<0) return -1;
  i= (unsigned)(*CP_frame++);
  LookAhead= (int)(i>>14u)&3;
  mtbegin(1)
    mtstr("     Codec:")    mtwordD(i&1u)
    mtstr(", TxaRateMask:") mtdwordH((i>>1)&0x1fffu)
    mtstr(", ld:")          mtwordD(LookAhead)
  mtend

  /*word3: RMS ... not analyzed*/
  if (--size<0) return -1;
  i= (unsigned)(*CP_frame++);
  mtbegin(1) mtstr("     RMS:") mtdwordD(i) mtend

  /*word4: a1,a2*/
  if (--size<0) return -1;
  i= (unsigned)(*CP_frame++);
  scx= (signed char)(i&0xffu); fcA1= scx;
  scx= (signed char)((i>>8u)&0xffu); fcA2= scx;
  mtbegin(1) mtstr("     a1:") mtwordD(fcA1) mtstr(", a2:") mtwordD(fcA2) mtend

  /*word5: b1,b2*/
  if (--size<0) return -1;
  i= (unsigned)(*CP_frame++);
  scx= (signed char)(i&0xffu); fcB1= scx;
  scx= (signed char)((i>>8u)&0xffu); fcB2= scx;
  mtbegin(1) mtstr("     b1:") mtwordD(fcB1) mtstr(", b2:") mtwordD(fcB2) mtend
  if ((fcA1==64)&&(fcA2==0)&&(fcB1==0)&&(fcB2==0)) fset(PopularFilter);
  else                                             fclr(PopularFilter);

  /*word6: constellation indices 0-3*/
  if (--size<0) return -1;
  i= (unsigned)(*CP_frame++);
  j= i&0xfu; i>>= 4u; CnstllIndx[0]= (int)j; imax= j;
  j= i&0xfu; i>>= 4u; CnstllIndx[1]= (int)j; if (j>imax) imax= j;
  j= i&0xfu; i>>= 4u; CnstllIndx[2]= (int)j; if (j>imax) imax= j;
  j= i&0xfu;          CnstllIndx[3]= (int)j; if (j>imax) imax= j;

  /*word7: constellation indices 4,5; transcode*/
  if (--size<0) return -1;
  i= (unsigned)(*CP_frame++);
  j= i&0xfu; i>>= 4u; CnstllIndx[4]= (int)j; if (j>imax) imax= j;
  j= i&0xfu; i>>= 4u; CnstllIndx[5]= (int)j; if (j>imax) imax= j;
  transcode= i&1u;
  mtbegin(1)
    mtstr("     ci0:") mtwordD(CnstllIndx[0])
    mtstr(", ci1:")    mtwordD(CnstllIndx[1])
    mtstr(", ci2:")    mtwordD(CnstllIndx[2])
    mtstr(", ci3:")    mtwordD(CnstllIndx[3])
    mtstr(", ci4:")    mtwordD(CnstllIndx[4])
    mtstr(", ci5:")    mtwordD(CnstllIndx[5])
    mtstr(", transcode:") mtdwordD(transcode)
  mtend

  if (transcode) {
    for (i=0u; i<=imax; i++) {
      mtbegin(1)
      mtstr("1-st const:") mtwordD(i)
      mtwordH((unsigned)CP_frame[0]) mtwordH((unsigned)CP_frame[1])
      mtwordH((unsigned)CP_frame[2]) mtwordH((unsigned)CP_frame[3])
      mtwordH((unsigned)CP_frame[4]) mtwordH((unsigned)CP_frame[5])
      mtwordH((unsigned)CP_frame[6]) mtwordH((unsigned)CP_frame[7])
      mtend
      CP_frame+= 8;
    }/*for*/
  }/*if*/

  /*word8,..: constellation masks*/
  for (i=0u; i<=imax; i++) { /*constellation by constellation*/
    onesPerMask[i]= 0; p= Constellations+(i<<7u); mski= 0; crd= 0;
    for (j=0u; j<128u; j++) { /*Ucode by Ucode*/
      if (!(j&15u)) { /*next word*/
        if (--size<0) return -1;
        crd= (unsigned)(*CP_frame++);
        msk[mski++]= (unsigned short)crd;
      }/*if*/
      if (crd&1u) { onesPerMask[i]++; *p++= (unsigned char) (j<<1u);}
      crd>>=1u;
    }/*for*/
    /*debug trace*/
    mtbegin(1)
      mtstr("     const:") mtwordD(i)
      mtwordH((unsigned)msk[0]) mtwordH((unsigned)msk[1])
      mtwordH((unsigned)msk[2]) mtwordH((unsigned)msk[3])
      mtwordH((unsigned)msk[4]) mtwordH((unsigned)msk[5])
      mtwordH((unsigned)msk[6]) mtwordH((unsigned)msk[7])
    mtend
    /*descending order sort*/
    p1= Constellations+(i<<7u); j= (unsigned)(onesPerMask[i]>>1);
    while (j>0) { ak= *(--p); *p= *p1; *p1++=ak; j--; }
  }/*for*/

  /*parameters setting*/
  iS= 6-iSr; iK= idsr-iS;
  Mes1Num2D("     S,K:",iS,iK)

  if      (iSr==1) { diffEncoder= diffEncoderSr1; }
  else if (iSr==2) { diffEncoder= diffEncoderSr2; }
  else if (iSr==3) { diffEncoder= diffEncoderSr3; }

  /*modulus encoder parameters*/
  for (i=0u; i<6u; ++i) mModuli[i]=onesPerMask[CnstllIndx[i]];
  SetMEParameters(v90DigCx);
  return 0;
}/*DecodeCP*/


/*decode CPt and set encoder parameters for train mode.
   size - size in 16-bit words;
   return -1 if incorrect size
           1 cleardown
           0 otherwise*/
int  __fastcall v90_SetTrainParameters(v90DigChan v90DigCx, unsigned short *CPt_frame,
                                       int size) {
  int ret,i;
  ret= DecodeCP(v90DigCx, CPt_frame, size);
  if (ret==0) {
    c_iK= iK;
    for (i=0; i<(128*6);++i) c_Constellations[i]= Constellations[i];
    for (i=0; i<6; ++i) {c_mModuli[i]= mModuli[i]; c_CnstllIndx[i]= CnstllIndx[i];}
  }/*if*/
  DifEncAndSShprReset;
  return ret;
}/*v90_SetTrainParameters*/


/*decode CP and set encoder parameters for data mode.
   size - size in 16-bit words;
   return -1 if incorrect size
           1 cleardown
           0 otherwise*/
int  __fastcall v90_SetDataParameters(v90DigChan v90DigCx, unsigned short *CP_frame,
                                      int size) {
  DifEncAndSShprReset;
  return DecodeCP(v90DigCx, CP_frame, size);
}/*v90_SetDataParameters*/


/*Set encoder parameters for rate renegotiations mode*/
void __fastcall v90_SetRateParameters(v90DigChan v90DigCx) {
  int i;
  iK= c_iK;
  for (i=0; i<(128*6);++i) Constellations[i]= c_Constellations[i];
  for (i=0; i<6; ++i) {mModuli[i]= c_mModuli[i]; CnstllIndx[i]= c_CnstllIndx[i];}
  SetMEParameters(v90DigCx);
  DifEncAndSShprReset;
  Mes1Num3D("v90. new tx mode. S,Sr,K:",iS,iSr,iK)
}/*v90_SetRateParameters*/

/*return number of bits per data frame*/
int __fastcall v90_BitsPerDataFrame(v90DigChan v90DigCx) {
  return iS+iK;
}/*v90_BitsPerDataFrame*/


/* start encoder initialization for handshaking signals generation*/
void __fastcall v90_EncoderInit(v90DigChan v90DigCx,
                                int a_not_u_law, short uinfo,
                                Scrambler pSCRM, int TraceChan) {
  alaw= a_not_u_law;
  Uinfo= uinfo<<1;
  scrm= pSCRM;
  if (a_not_u_law) ucode2lin= ucode2linalaw; else ucode2lin= ucode2linulaw;
  ChannelNumber= TraceChan;
  DifEncAndSShprReset;
}/*v90_EncoderInit*/
