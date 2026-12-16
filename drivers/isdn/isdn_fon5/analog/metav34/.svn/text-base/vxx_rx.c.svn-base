/************************************************/
/*                  MetaModem                   */
/*    Copyright 1997-1999 MetaSoft, Co. Ltd.    */
/*             All rights reserved              */
/*                                              */
/* File: vxx_rx.c                               */
/* Protocol: v22,v22bis,v23,v32,v32bis,v34,v90  */
/* Protocol: v21,v27ter,v29,v17,v33,v8          */
/* Author: Vladimir Mints                       */
/* Comment: set of QAM/DPSK/FSK demodulators    */
/*  (integer version only)                      */
/************************************************/

#include "vxx_targ.h"
#include "dftpc.h"
#include "cpu_spec.h"
#include "sine1024.h" /*1024 points sine-wave*/
#include "vxx_type.h" /*usefull types*/
#include "vxx_rx.h"   /*interface*/
#include "vxx_rnam.h" /*names redefinition*/
#include "vxx_rxsc.h" /*scaling constants*/
#include "vxx_rfir.h" /*input filters' coefficients*/

#define InterBankInterpolation    0     /*use linear interpolation to reconstruct*/
                                        /*  point in time with min. error*/

#define ScrChanNum RxChan->_RxTraceChan /*name for screen tracer*/
#define ScrChan    RxChan->ScrTrcDat    /*name for screen tracer*/
#define RxIntTdlLim  (RxIntTdlSize-1)
#define RxSplTdlLim  (RxSplTdlSize-1)
#define TimeScaleShift      (int32)11   /*interpolation phase precision*/
#define TimeScaleAdd      (int32)1024
#define TimeScaleFrac            2048
#define fract                      14   /*most popular precision*/
#define BECM_limit                800   /*BECM hard limiter threshold*/

static int const FskDebounce[8] = {
  /* inp: 000 001 010 011 100 101 110 111  (current,previous,stable)*/
  /* out: 000 100 000 001 010 011 111 011  (change, previous,stable)*/
            0,  4,  0,  1,  2,  3,  7,  3};



    /*** integer implementation of the receiver ***/

#if (USE_INT)

#if (_v22_|_v34h_)
/*v22/v34h specific service: symbol rate equalizer*/

/*5-th order symbol rate equalizer (for v22/v22bis), works at 600 Hz and may be slow*/
static void __fastcall SymEqi(VxxRxChan RxChan, int *re, int *im) {
 int32 vr,vi,v; int16 *h, *h1, *h2;
  /*shift TDL*/
  Yri[0]=Yri[1]; Yii[0]=Yii[1]; Yri[1]=Yri[2]; Yii[1]=Yii[2];
  Yri[2]=Yri[3]; Yii[2]=Yii[3]; Yri[3]=Yri[4]; Yii[3]=Yii[4];
  Yri[4]= (int16)*re; Yii[4]= (int16)*im;
  /*complex convolution*/
  h= Yri; h1= Cri16; h2= Cii16; vr= vi= 0;
  int_convolve2_5(vr,vi,h,h1,h2);
  h= Yii; h1= Cii16; h2= Cri16; v= 0;
  int_convolve2_5(v ,vi,h,h1,h2); vr-= v;
  /*results*/
  *re= (int)frac_rnd(vr,14);
  *im= (int)frac_rnd(vi,14);
}/*SymEqi*/

/*symbol rate equalizer LMS step, used in v22/v22bis only, works at <=600 Hz and may be slow*/ 
static void __fastcall SymEqTraini(VxxRxChan RxChan, int Er, int Ei, int enrm) {
 int32 x,y; int i=4;
  if (enrm>=0) {
    do {
      y= Cri32[i]; x= int_mul16(Er,Yri[i])+int_mul16(Ei,Yii[i]);
      y-= frac_rnd(x,enrm); Cri32[i]= y; Cri16[i]= (int16)frac_rnd(y,16);
      y= Cii32[i]; x= int_mul16(Ei,Yri[i])-int_mul16(Er,Yii[i]);
      y-= frac_rnd(x,enrm); Cii32[i]= y; Cii16[i]= (int16)frac_rnd(y,16);
    } while (--i>=0);
  }else { enrm= -enrm;
    do {
      y= Cri32[i]; x= int_mul16(Er,Yri[i])+int_mul16(Ei,Yii[i]);
      y-= (x<<(int32)enrm); Cri32[i]= y; Cri16[i]= (int16)frac_rnd(y,16);
      y= Cii32[i]; x= int_mul16(Ei,Yri[i])-int_mul16(Er,Yii[i]);
      y-= (x<<(int32)enrm); Cii32[i]= y; Cii16[i]= (int16)frac_rnd(y,16);
    } while (--i>=0);
  }/*if*/
}/*SymEqTraini*/
#endif /*(_v22_|_v34h_)*/

#if (_v32_)
/*v32 specific service: 2-nd splitter*/
static void __fastcall SecondSplitter(VxxRxChan RxChan, int buf_ind) {
 int i,j,sv,cv; unsigned ui; int16 *h; int16 const *h1,*h2;
 int32 re,im;
  /*convolution*/
  h= &Spl_TDL_int[buf_ind];
  h1= chi1; h2= shi1; re= im= 0; i= Spl_Order;
  int_convolve2_N(re,im,h,h1,h2,i);
  re= frac_rnd(re,14); im= frac_rnd(im,14);
  i= (int)re; j= (int)im;
  /*scale to grid*/
  if (i<0) i= -frac_mul16((-i),Scalei,14);
  else     i=  frac_mul16(i,Scalei,14);
  if (j<0) j= -frac_mul16((-j),Scalei,14);
  else     j=  frac_mul16(j,Scalei,14);
  /*complex rotation*/
  ui= (unsigned)((Carrier1>>(card32)22u)&1023);
  sv= int_sine(ui); ui= (ui+256)&1023; cv= int_sine(ui);
  Pr_Ch2_Re= Ch2_Re; Pr_Ch2_Im= Ch2_Im;
  re= int_mul16(i,cv)+int_mul16(j,sv); Ch2_Re= (int)frac_rnd(re,14);
  im= int_mul16(j,cv)-int_mul16(i,sv); Ch2_Im= (int)frac_rnd(im,14);
}/*SecondSplitter*/
#endif

/*BPF implementation (int)*/
#define BPF_stepi(_x,_A,_C,_m1,_m2) {\
 int _w,_t; int32 _w32;\
  _w32= (int32)int_mul16(_A,(_x+_m2)); _w= (int)frac_rnd(_w32,14); \
  _w32= (int32)int_mul16(_C,(_m2-_w)); _t= (int)frac_rnd(_w32,14); \
  _t+= _m1; _m1= _w + _w - _m2; _m2= _t; }

#define BPF_stepi_CmONE(_x,_A,_m1,_m2) {\
 int _w,_t; int32 _w32; \
  _w32= (int32)int_mul16(_A,(_x+_m2)); _w= (int)frac_rnd(_w32,14); \
  _t= _m1 + _w - _m2; \
  _m1= _w + _w - _m2; _m2= _t; }

#if 0
void __fastcall DbgWriteTime(int x); /*debugging*/
#endif

static int __fastcall Demodulate_int(VxxRxChan RxChan, short *Data, int Length, int *Handled) {
 int i, j, Dabs, ret, handled, odd_ind, bi;
 int x, cv, sv, Dre, Dim;
 unsigned ui;
 int16 *h, *h1, *h2;
 int16 const *hi, *hi2;
 int32 v, Re0, Im0, *hh1, *hh2;
 card32 u32;

  handled= 0; ret= 0; RxBlockOffset= 0u;

  for (;;) { /*sample by sample*/

    /*8000->n*Fsym interpolator*/
    if (Length<=0) { *Handled= handled; return 0; } 
    Int_Phase+= Dcm;  /*step in time by one output sample (32-bit)*/
    while (Int_Phase>=Icm) {
      /*read appropriate number of input samples*/
      if (Length<=0) { Int_Phase-= Dcm; *Handled= handled; return 0; }
      i= (int)(*Data++);
      RxSamNum++; RxBlockOffset++;
      if (EF&vxx_EF_EnableDft) { DftpcGoertzelStep(dftc,i) }
      if (Pre_K) { /*preemphasis predfilter*/
        j= i; i= j+frac_mul16(Pr_Sam,Pre_K,14); Pr_Sam= j;
      }/*if*/
      Int_Di= (Int_Di-1)&RxIntTdlSizeMask;
      j= (Int_Di-RxIntTdlSize)&RxIntTdlSizeMask;
      Int_TDL_int[Int_Di]= Int_TDL_int[j]= (int16)i;
      if (j<Int_Di) Int_Di= j; 
      Int_Phase-= Icm; Length--; handled++;
    }/*while*/

#if (USE_MMX)
    i= (Int_Order+3)&0xfffc;
#else
    i= Int_Order;
#endif

#if InterBankInterpolation
    /*calculate cv and sv - neighbours*/ 
    hi= hi2= Int_h_int;
    /*lower in time*/
    hi+= ((int)(Int_Phase>>TimeScaleShift)*i); /*lower bank*/
    h1= &Int_TDL_int[Int_Di+1];
    /*higher (in time)*/
    j= Int_Phase+TimeScaleFrac;
    if (j<Icm) { /*same TDL*/
      h2= h1; hi2+= ((int)(j>>TimeScaleShift)*i);
    }else { /*shifted TDL and zero bank*/
      h2= &Int_TDL_int[Int_Di];
    }/*if*/
    j= i;
    v= 0; int_convolve1_int(v,h1,hi,i);
    v= frac_rnd(v,Gaini_Scale); v= int_mul32(v,Gaini); cv= (int)frac_rnd(v,11);
    v= 0; int_convolve1_int(v,h2,hi2,j);
    v= frac_rnd(v,Gaini_Scale); v= int_mul32(v,Gaini); sv= (int)frac_rnd(v,11);
    /*linear interpolation*/
    x= cv + frac_mul16( (sv-cv), (int)(Int_Phase&(TimeScaleFrac-1)), TimeScaleShift);
#else
    /*calculate x - next m*(1/(n*Fsym)) sample*/
    hi= hi2= Int_h_int; hi+= ((int)(Int_Phase>>TimeScaleShift)*i);
    h= &Int_TDL_int[Int_Di]; v= 0;
    int_convolve1_int(v,h,hi,i);
    v= frac_rnd(v,Gaini_Scale);
    /*power normalization*/
    v= int_mul32(v,Gaini); x= (int)frac_rnd(v,11);
#endif

    /*store in TDL*/
    Spl_TDL_int[(Spl_Di= (Spl_Di-1)&RxSplTdlSizeMask)]= (int16)x;
    Spl_TDL_int[(Spl_Di-RxSplTdlSize)&RxSplTdlSizeMask]= (int16)x;

    /*timinig recovery (point is shifted relative to decoding to compensate delay introduced by BPFs*/
    /*BECM*/
    BPF_stepi(x,Asi,Cli,m1li,m2li); BPF_stepi(m2li,Asi,Cli,m3li,m4li); /*lower BPF*/
    BPF_stepi(x,Asi,Chi,m1hi,m2hi); BPF_stepi(m2hi,Asi,Chi,m3hi,m4hi); /*higher BPF*/
    v= (int32)int_mul16(m4li,m4hi); /*cross correlation*/
    v= frac_rnd(v,6);
    if (v>32767) v= 32767; else if (v< -32767) v= -32767; /*saturation*/
    x= (int)v;
    if (Cci== 0) { /*timing tone BPF with C=-1*/
      BPF_stepi_CmONE(x   ,Aci,m1ci,m2ci);
      BPF_stepi_CmONE(m2ci,Aci,m3ci,m4ci);
    }else { /*timing tone BPF with C!=-1*/
      BPF_stepi(x   ,Aci,Cci,m1ci,m2ci);
      BPF_stepi(m2ci,Aci,Cci,m3ci,m4ci);
    }/*if*/
    TimPhaseErr= x= m4ci; /*current timing tone value*/
    /*timing recovery DPLL*/
    if ((EF&vxx_EF_EnableBecmDPLL) && (Cnt3==BECM_delay)) {
      /*hard limiter*/
      if      (x>  BECM_limit) x=  BECM_limit;
      else if (x< -BECM_limit) x= -BECM_limit;
#if 0
      DbgWriteTime(x); /*debugging*/
#endif
      /*DPLL*/
      v= (int32)frac_rnd(x,TK1); /*1-st order*/
      if (v==0) { v= 1; if (x<0) v= -1; }
      if (TK2) { v+= frac_rnd(Tsum,TK2); Tsum+= (int32)x; }/*2-nd order*/
      /*adjust clock phase*/
#ifdef ShowOnScreen
      i= (int)(Int_Phase>>TimeScaleShift); Int_Phase-= v;
      i= i-(int)(Int_Phase>>TimeScaleShift); /*bank change*/
      if (i) { DbgNewColor }
#else
      Int_Phase-= v;
#endif
    }/*if*/

    /*carrier phase step*/
    Carrier+= Car_Step;
#if (_v32_)
    Carrier1+= Car_Step1;
#endif

    /*middle of symbol*/
    if (++Cnt3 >= Mod3) {
      Cnt3= 0; SymCnt++;

      /*phase splitter*/
      bi= (Spl_Di+1)&RxSplTdlSizeMask;
      i= (bi-RxSplTdlSize)&RxSplTdlSizeMask;
      if (i<bi) bi= i;
      h= &Spl_TDL_int[bi];
      h1= chi16; h2= shi16; Re0= Im0= 0; i= Spl_Order;
      int_convolve2_N(Re0,Im0,h,h1,h2,i);
      Re0= frac_rnd(Re0,13); Im0= frac_rnd(Im0,13);
      Dre= (int)Re0; Dim= (int)Im0;

      /*symbol rate equalizer (for 600 sym/sec only)*/
#if (_v22_|_v34h_)
      if (EF&vxx_EF_SymbolRateEqualizer) SymEqi(RxChan,&Dre,&Dim);
#endif

      /*scale to grid*/
      if (Dre<0) Dre= -frac_mul16((-Dre),Scalei,14);
      else       Dre=  frac_mul16(Dre,Scalei,14);
      if (Dim<0) Dim= -frac_mul16((-Dim),Scalei,14);
      else       Dim=  frac_mul16(Dim,Scalei,14);

#if (_v32_)
      /*2-nd phase splitter*/
      if (EF&vxx_EF_SecondPhaseSplitter) SecondSplitter(RxChan,bi);
#endif

      /*complex rotation*/
      ui= (unsigned)(((Carrier+pow21)>>22u)&1023); /*carrier phase*/
      sv= (int)int_sine(ui); ui= (ui+256)&1023; cv= (int)int_sine(ui); /*sine & cosine*/
      Re0= int_mul16(Dre,cv)+int_mul16(Dim,sv); Re= (int)frac_rnd(Re0,14);
      Im0= int_mul16(Dim,cv)-int_mul16(Dre,sv); Im= (int)frac_rnd(Im0,14);

      /*v34 nonlinear decoder*/
#if (_v34_|_v34h_|_v90d_)
      if (EF&vxx_EF_EnableV34Nonlinear) {
        Re0= (int32)Re; Im0= (int32)Im;
        v= int_mul32(Re0,Re0) + int_mul32(Im0,Im0); /*power*/
        v= frac_rnd(v,8); v= int_mul32((int32)InvEmeani,v)+16383; i= (int)frac_rnd(v,15);
        if (i<=768) { i= (int)NdLowi[i];
        }else { i= (i-768+2)>>2;
          if (i>768) i= 768;
          i= (int)NdHighi[i];
        }/*if*/
        Re= frac_mul16(Re,i,14); /*x.Re (nonlinearly decoded RE component)*/
        Im= frac_mul16(Im,i,14); /*x.Im (nonlinearly decoded IM component)*/
      }/*if*/
#endif

      /*1-st step of the v34 precoder (noise whitening filter)*/
#if ((_v34_|_v34h_|_v90d_)&USE_v34_PRECODER)
      if (EF&vxx_EF_Enable_Precode) {
        /*NWF (precoder) filter complex convolution*/
        h= Yri; h1= Cri16; h2= Cii16; Re0= Im0= 0;
        int_convolve2_3(Re0,Im0,h,h1,h2);
        h= Yii; h1= Cii16; h2= Cri16; v= 0;
        int_convolve2_3(v,  Im0,h,h1,h2); Re0-= v;
        Re0= (int32)frac_rnd(Re0,14); /*c.Re*/
        Im0= (int32)frac_rnd(Im0,14); /*c.Im*/
        /*shift TDL*/
        Yri[2]= Yri[1]; Yii[2]= Yii[1];
        Yri[1]= Yri[0]; Yii[1]= Yii[0];
        Yri[0]= (int16)Re; Yii[0]= (int16)Im;
        /*inverse precoded point*/
        Re= Re+(int)Re0; Im= Im+(int)Im0; /*y.Re, y.Im*/
      }/*if*/
#endif

      /*accept point*/
      MeanAmpl= MeanAmpl-(MeanAmpl>>4u)+(unsigned)((abs(Re)+abs(Im))>>4);
      DbgOut(Re,-Im)            /*debugging output*/
      ret= (*Acceptor)(RxChan); /*standard specific acceptor*/

      /*estimation of the deviation*/
      Dre= Dp_Re-Re; Dim= Dp_Im-Im;
      /*SUM_SQ2(Dabs,Dre,Dim);*/
      Dabs= abs(Dre)+abs(Dim);

      /*process error by the NWF and train it*/
#if ((_v34_|_v34h_|_v90d_)&USE_v34_PRECODER)
      if (EF&vxx_EF_Enable_NWF) {
        /*error prediction filter*/
        h= Yri; h1= Cri16; h2= Cii16; Re0= Im0= 0;
        int_convolve2_3(Re0,Im0,h,h1,h2);
        h= Yii; h1= Cii16; h2= Cri16; v= 0;
        int_convolve2_3(v,  Im0,h,h1,h2); Re0-= v;
        i= Dre + (int)frac_rnd(Re0,14);
        j= Dim + (int)frac_rnd(Im0,14);
        /*processed error*/
        Dabs= abs(i)+abs(j);
        /*LMS train (normalized to 24 bits)*/
        if ((EF&vxx_EF_Enable_NWF_Train)&&(Dabs<300)) {
          Re0= (int32)i; Im0= (int32)j; 
          Cri32[0]-= (int_mul32(Yri[0],Re0)+int_mul32(Yii[0],Im0)); Cri16[0]= (int16)frac_rnd(Cri32[0],8);
          Cii32[0]-= (int_mul32(Yri[0],Im0)-int_mul32(Yii[0],Re0)); Cii16[0]= (int16)frac_rnd(Cii32[0],8);
          Cri32[1]-= (int_mul32(Yri[1],Re0)+int_mul32(Yii[1],Im0)); Cri16[1]= (int16)frac_rnd(Cri32[1],8);
          Cii32[1]-= (int_mul32(Yri[1],Im0)-int_mul32(Yii[1],Re0)); Cii16[1]= (int16)frac_rnd(Cii32[1],8);
          Cri32[2]-= (int_mul32(Yri[2],Re0)+int_mul32(Yii[2],Im0)); Cri16[2]= (int16)frac_rnd(Cri32[2],8);
          Cii32[2]-= (int_mul32(Yri[2],Im0)-int_mul32(Yii[2],Re0)); Cii16[2]= (int16)frac_rnd(Cii32[2],8);
        }/*if*/
        /*shift TDL*/
        Yri[2]= Yri[1]; Yii[2]= Yii[1];
        Yri[1]= Yri[0]; Yii[1]= Yii[0];
        Yri[0]= (int16)Dre;  Yii[0]= (int16)Dim;
/*      Dre= Re0; Dim= Im0;*/
      }/*if*/
#endif
      /*smoothed error*/
      MeanErr= MeanErr-(MeanErr>>6u)+(unsigned)(Dabs>>2);
      if (MeanErr>32767u) MeanErr= 32767u;
      MeanErr1= MeanErr1-(MeanErr1>>6u)+(MeanErr>>6u);

      /*index in the inverse tables*/
      odd_ind= (int)ind_25_25(Odd_Im,Odd_Re);

      /*quality threshold*/
      if (EF&vxx_EF_DataMode) {
        /*data rather than training*/
        GoodCnt= (GoodCnt<<1)&0x3;
        if (Dabs>256) GoodCnt|= 1;
        if ((Odd_Re<13)&&(Odd_Im<13)&&(Dabs<256))
          EFon(vxx_EF_EnableAgc|vxx_EF_EnablePhaseDPLL);
        else
          EFoff(vxx_EF_EnableAgc|vxx_EF_EnablePhaseDPLL);
      }else { GoodCnt= 0;
      }/*if*/

      /*AGC adaptation*/
    /*if ((EF&vxx_EF_EnableAgc)&&((!(EF&vxx_EF_DataMode))||((!(SymCnt&1))&&(!GoodCnt)))) {*/
      if (EF&vxx_EF_EnableAgc) {
        SUM_SQ2(x,Re,Im); SUM_SQ2(i,Dp_Re,Dp_Im); x-= i; /*difference*/
        /*Gain= (1.0 - Gain_Update*Dp_Dg*v);*/
        v= int_mul32(x,((int)Odd_Dgi_Table[odd_ind])); /*Dp_Dgi is mult by 32768*/
        v= frac_rnd(v,Gaini_Update); v= (int32)32768-v;
        v= (int32)16000+int_mul32(v,Gaini); Gaini= frac_rnd(v,15);
        if (Gaini>Gaini_Limit) Gaini= Gaini_Limit;
        if ((Gaini<16000)||(Gaini>40000)) vxx_rx_CorrectGain(RxChan,4096,4096);
        /*stop AGC/Equalizer interference*/
        if (EF&vxx_EF_DataMode) {
          if      (Gaini_Norm>0) Gaini-= (Gaini>>14);
          else if (Gaini_Norm<0) Gaini+= (Gaini>>14);
          if ((SymCnt&2047)==0) { Gaini_Norm= 0;
            if      (Gaini>Gaini_Up)   Gaini_Norm=  1;
            else if (Gaini<Gaini_Down) Gaini_Norm= -1;
          }/*if*/
        }/*if*/
      }/*if*/

      /*carrier phase adaptation*/
      if (EF&vxx_EF_EnablePhaseDPLL) {
        /*phase error estimation*/
        Re0= int_mul16(Dp_Re,Im)-int_mul16(Dp_Im,Re);
        Re0= int_mul32(Re0,(int32)Odd_Dv_Table[odd_ind]);
        /*2-nd order DPLL*/
        if (Re0>=0) { Re0>>= 8; v= Re0>>4; }
        else        { Re0= (-Re0)>>8; v= -(Re0>>4); Re0= -Re0;}
        if (Dp2>=0) { v+= (Dp2>>9);    Dp2= Re0+Dp2-(Dp2>>11); }
        else        { v-= ((-Dp2)>>9); Dp2= Re0+Dp2+((-Dp2)>>11); }
        u32= (card32)(abs(v)); u32<<= 8;
        /*adjust local carrier phase*/
        if (v<0) Carrier= Carrier-u32; else Carrier= Carrier+u32;
      }/*if*/

      /*equalizer adaptation*/
      if (EF&vxx_EF_EnableEqualize) {
        if (EF&vxx_EF_EnableFullEqualize) {
          /*intensive train - all coefficients*/
          if (Dabs>MaxErr) { /*too large error, limit*/
            if (EF&vxx_EF_FastErrorLimit) {
              do {
                if      (Dabs>(MaxErr<<3)) { Dre>>= 3; Dim>>= 3; Dabs>>=3; }
                else if (Dabs>(MaxErr<<2)) { Dre>>= 2; Dim>>= 2; Dabs>>=2; }
                else                       { Dre>>= 1; Dim>>= 1; Dabs>>=1; }
              } while (Dabs>MaxErr);
            }else {
              if (Dre<0) Dre= -128; else Dre= 128;
              if (Dim<0) Dim= -128; else Dim= 128;
            }/*if*/
          }/*if*/
          /*derotate complex error*/
          Re0= int_mul16(Dre,cv)-int_mul16(Dim,sv); Re0= frac_rnd(Re0,14);
          Im0= int_mul16(Dim,cv)+int_mul16(Dre,sv); Im0= frac_rnd(Im0,14);
          Dre= (int)Re0; Dim= (int)Im0;
#if (_v22_|_v34h_)
          if (EF&vxx_EF_SymbolRateEqualizer) SymEqTraini(RxChan,-Dre,-Dim,EQU_mi);
          else
#endif
          { /*fractional rate equalizer train*/
            /*chi32,shi32 - 32-bit versions of coefficients used for training*/
            /*chi16,shi16 - 16-bit versions of coefficients used for filtering*/
            h= &Spl_TDL_int[bi]; h1= chi16; h2= shi16; hh1= chi32; hh2= shi32; i= Spl_Order;
            int_correlation1(h,h1,h2,hh1,hh2,Dre,Dim,EQU_mi,i)
          }
        }else if (!(GoodCnt)) {
          /*data mode trainig*/
#if (_v22_|_v34h_)
          if (EF&vxx_EF_SymbolRateEqualizer) {
            /*symbol rate equalizer train (once per 15 symbols)*/
            if (!(SymCnt&15)) {
              Re0= int_mul16(Dre,cv)-int_mul16(Dim,sv); Re0= frac_rnd(Re0,14);
              Im0= int_mul16(Dim,cv)+int_mul16(Dre,sv); Im0= frac_rnd(Im0,14);
              Dre= (int)Re0; Dim= (int)Im0;
              SymEqTraini(RxChan,-Dre,-Dim,EQU_mi_Normal);
            }/*if*/
          }else
#endif    
          /*fractional rate equalizer train*/
          { /*work mode - single coefficient adaptation*/
            /*derotate complex error*/
            Re0= int_mul16(Dre,cv)-int_mul16(Dim,sv); Re0= frac_rnd(Re0,14);
            Im0= int_mul16(Dim,cv)+int_mul16(Dre,sv); Im0= frac_rnd(Im0,14);
            Dre= (int)Re0; Dim= (int)Im0;
            /*update one coefficient of the fractional rate equalizer*/
            if (++Tap_To_Adapt>=Spl_Order) Tap_To_Adapt= 0;
            i= Tap_To_Adapt; j= (bi+i)&RxSplTdlSizeMask; x= Spl_TDL_int[j];
            v= int_mul16(x,Dre); v= (chi32[i]+= frac_rnd(v,EQU_mi_Normal)); chi16[i]= (int16)frac_rnd(v,16);
            v= int_mul16(x,Dim); v= (shi32[i]+= frac_rnd(v,EQU_mi_Normal)); shi16[i]= (int16)frac_rnd(v,16);
            /*update once more coefficient of the fractional rate equalizer*/
            if (++Tap_To_Adapt>=Spl_Order) Tap_To_Adapt= 0;
            i= Tap_To_Adapt; j= (bi+i)&RxSplTdlSizeMask; x= Spl_TDL_int[j];
            v= int_mul16(x,Dre); v= (chi32[i]+= frac_rnd(v,EQU_mi_Normal)); chi16[i]= (int16)frac_rnd(v,16);
            v= int_mul16(x,Dim); v= (shi32[i]+= frac_rnd(v,EQU_mi_Normal)); shi16[i]= (int16)frac_rnd(v,16);
            if (Spl_Order>100) {
              /*update once more coefficient of the fractional rate equalizer*/
              if (++Tap_To_Adapt>=Spl_Order) Tap_To_Adapt= 0;
              i= Tap_To_Adapt; j= (bi+i)&RxSplTdlSizeMask; x= Spl_TDL_int[j];
              v= int_mul16(x,Dre); v= (chi32[i]+= frac_rnd(v,EQU_mi_Normal)); chi16[i]= (int16)frac_rnd(v,16);
              v= int_mul16(x,Dim); v= (shi32[i]+= frac_rnd(v,EQU_mi_Normal)); shi16[i]= (int16)frac_rnd(v,16);
            }/*if*/
          }
        }/*if*/
      }/*if*/
      Old_Re= Pr_Re; Old_Im= Pr_Im; Pr_Re= Re; Pr_Im= Im;
    }/*if*/
    if (ret) { *Handled= handled; return ret; }
  }/*for*/
  /*return 0;*/ /*to prevent warning in some compilers*/
}/*Demodulate_int*/
#endif /*USE_INT*/

int __fastcall vxx_rx_Demodulate(VxxRxChan RxChan, short *Data, int Length, int *Handled) {
  /*CPU dependend procedure*/
  return (*Demodulate)(RxChan,Data,Length,Handled);
}/*vxx_rx_Demodulate*/

/*fsk_demodulator - simplified demodulator without:
   - input interpolator/resampler
   - any adaptation
  may be used to demodulate "long bit" FSK standards such as v21 or v23/75
*/
int __fastcall vxx_fsk_Demodulate(VxxRxChan RxChan, short *Data, int Length, int *Handled) {
 int i,j,n,v,xi,xj,sv,cv,handled,ret;
 int16 const *h1,*h2;
 unsigned ui;
 int32 Re0, Im0, Re1, Im1;

  handled= 0; RxBlockOffset= 0u;
  for (;;) {
    if (Length<=0) { *Handled= handled; return 0; }
    /*extract next sample, rotate carrier*/
    i= (int)(*Data++);
    RxSamNum++; RxBlockOffset++;
    Spl_TDL_fsk[(Spl_Di= (Spl_Di-1)&RxSplTdlSizeMask)]= (int16)i;
    Spl_TDL_fsk[((Spl_Di-RxSplTdlSize)&RxSplTdlSizeMask)]= (int16)i;
    if (EF&vxx_EF_EnableDft) { DftpcGoertzelStep(dftc,i); }
    if (EF&vxx_EF_EnableDft15) { n= i+i; n= abs(n); DftpcDftStep(dftc,n) }
    handled++; Length--; Carrier+= Car_Step;
    Int_Phase+= Dcm;  /*step in time by one sample*/
    if (Int_Phase>=Icm) {
      Int_Phase-= Icm;
      /*convolution, FIR order= 2*Order+1*/
      Re0= Im0= 0; h1= fsk_h1; h2= fsk_h2;
      i= Spl_Di; j= (i-RxSplTdlSize)&RxSplTdlSizeMask; if (j<i) i= j;
      j= i+Spl_Order-1; v= Spl_Order>>1;
      for (n=0; n<v; n++) {
        xi= Spl_TDL_fsk[i++]; xj= Spl_TDL_fsk[j--];
        Re0+= int_mul16((xi+xj),(*h1++));
        Im0+= int_mul16((xi-xj),(*h2++));
      }/*for*/
      Re0+= int_mul16(Spl_TDL_fsk[i],(*h1));
      Re0= frac_rnd(Re0,10);
      Im0= frac_rnd(Im0,10);
      /*complex rotation, no adaptation - no precision*/
      ui= (unsigned)(((Carrier+pow21)>>22u)&1023);
      sv= int_sine(ui); ui= (ui+256)&1023; cv= int_sine(ui);
      Re1= frac_mul32(Re0,cv,14)+frac_mul32(Im0,sv,14);
      Im1= frac_mul32(Re0,sv,14)-frac_mul32(Im0,cv,14);
      Re= (int)(Re1>>1); Im= (int)(Im1>>1);
      /*average amplitude (for example,CD off detection)*/
      ui= MeanErr;
      MeanErr= MeanErr-(MeanErr>>4)+((abs(Re)+abs(Im))>>3);
      if (MeanErr>32767u) MeanErr= 32767u;
      MeanAmpl= MeanErr;
      DbgOut(Re>>1,-(Im>>1))
      /*bit value estimation & debouncing*/
      fsk_debounce&= 0x3;
      Re0= (int32)int_mul16(Re,Pr_Im)-(int32)int_mul16(Im,Pr_Re); /*sign=rotation direction*/
      if (Re0 < 0) fsk_debounce|= 0x4;
      fsk_debounce= (unsigned)FskDebounce[fsk_debounce];
      /*bit synchronization*/
      if (fsk_debounce&0x4) Cnt3= 0; else if (++Cnt3>=5) Cnt3-= 5;
      if (Cnt3==2) fsk_bit= (int)(fsk_debounce&1); else fsk_bit= -1;
      /*accept data*/
      ret= (*Acceptor)(RxChan);
      Old_Re= Pr_Re; Old_Im= Pr_Im; Pr_Re= Re; Pr_Im= Im;
      if (ret) { *Handled= handled; return ret; }
    }/*if*/
  }/*for*/
  /*return 0;*/ /*to prevent warning in some compilers*/
}/*vxx_fsk_Demodulate*/

/*initial reset: reset all TDL*/
void __fastcall vxx_rx_Reset(VxxRxChan RxChan, int TrcChan) { /*reset all TDL*/
  RxSamNum= 0u;
  Int_Phase= 0; Int_Di= 0;
  Fill16(Spl_TDL_int,RxSplTdlSize*2,0);
  Fill16(Int_TDL_int,RxIntTdlSize*2,0);
  ScrChanNum= TrcChan;
  DbgInit
  DbgClrScr
}/*vxx_rx_Reset*/

/*to maintain compatibility with older versions*/
void __fastcall vxx_rx_NewEF(VxxRxChan RxChan, unsigned OnFlags, unsigned OffFlags) {
  EF|= OnFlags; EF&= ~OffFlags;
}/*vxx_rx_NewEF*/

/*switch demodulator from tarin mode to data reception mode*/
void __fastcall vxx_rx_ToDataMode(VxxRxChan RxChan) {
  /*data mode flag set*/
  EFon(vxx_EF_DataMode);
  EFoff(vxx_EF_FastErrorLimit|vxx_EF_EnableFullEqualize);
  EFoff(vxx_EF_Enable_Precode|vxx_EF_Enable_NWF|vxx_EF_Enable_NWF_Train);
  /*equalizer tap to update, busrt error chek*/
  Tap_To_Adapt= 0; GoodCnt= 0; Dp2S= Dp2;
  /*AGC parameters*/
  Gaini_S= Gaini; Gaini_Norm= 0;
  Gaini_Up= Gaini+(Gaini>>2); Gaini_Down= Gaini-(Gaini>>2);
  Gaini_Limit= Gaini+(Gaini>>1);
  /*reset and turn on NWF*/
#if (_v34_|_v34h_|_v90d_)
  if (!(EF&vxx_EF_SymbolRateEqualizer)) {
    Yri[0]= Yii[0]= Yri[1]= Yii[1]= Yri[2]= Yii[2]= 0;
    if ((Cri16[0])||(Cii16[0])||(Cri16[1])||(Cii16[1])||(Cri16[2])||(Cii16[2]))
      EFon(vxx_EF_Enable_Precode);
  }/*if*/
#endif
}/*ToDataMode*/

/*AGC adaptation mode*/
void __fastcall vxx_rx_SetSlowAgc(VxxRxChan RxChan, int Slow_not_Fast) {
  if (Slow_not_Fast) Gaini_Update= 8; else Gaini_Update= 4;
}/*vxx_rx_SetSlowAgc*/

void __fastcall vxx_rx_SetAcceptor(VxxRxChan RxChan, AcceptorType Acc, void *AccChan) {
  Acceptor= Acc; AcceptorChan= AccChan;
}/*vxx_rx_SetAcceptor*/

static int __fastcall DivBy(int x, int n1024) {
  if       (n1024<= 32) { x+= 5;
  }else if (n1024<= 64) { x+= 4;
  }else if (n1024<=128) { x+= 3;
  }else if (n1024<=256) { x+= 2;
  }else if (n1024<=512) { x+= 1;
  }else if (n1024>1024) { x-= 1;
  }/*if*/
  return x;
}/*DivBy*/

static int __fastcall Norm14_16(int x, int NegDisabled) {
  x-= 30; 
  if ((x<0)&&(NegDisabled)) x= 0; else if (x>30) x= 30;
  return x;
}/*Norm14_16*/

void __fastcall vxx_rx_SetScaling(VxxRxChan RxChan,
                                  int       GridMeanAmpl,
                                  int       EquTrainFactor,
                                  int       EquWorkFactor,
                                  int       PointDistance,
                                  int32     Emean) {
 /*we must calculate 3 values:
   Scale    - InpValue*Scale must give grid values
   InvScale - AGC normalization coefficient
   EQU_mf   - equalizer tap updating coefficient
 */
 int32 p; int i,ss;

  /*grid scale factor*/
  Scalei= (int)((((int32)GridMeanAmpl<<(int32)15)+(int32)(Nominal_Ampl>>1))/(int32)Nominal_Ampl);
  /*max deviation*/
  MaxErr= PointDistance-(PointDistance>>2);
  /*inverse magnitude*/
#if (_v34_|_v34h_|_v90d_)
  InvEmeani= 0;
  if (Emean) InvEmeani= (((int32)512*((int32)1<<(int32)21))+(Emean>>1))/Emean;
#else
  _NOPAR(Emean);
#endif
  /*set LMS algoritm parameters*/
  if (EF&vxx_EF_SymbolRateEqualizer) {
    /*highest LMS step for symbol rate equalizer as negative power of 2*/
    p= int_mul16((Nominal_Ampl>>8),GridMeanAmpl); p= int_mul32(p,5);
    ss= 8; while (((int32)1<<(int32)ss)<p) ss++; ss+= 6;
    /*scale to 14.16 representation*/
    i= DivBy(ss,EquTrainFactor); EQU_mi= Norm14_16(i,0);
    i= DivBy(i,EquWorkFactor); EQU_mi_Normal= Norm14_16(i,0);
  }else {
    /*highest LMS step for fractional rate equalizer as negative power of 2*/
    p= int_mul16((Nominal_Ampl>>8),GridMeanAmpl); p= int_mul32(p,Spl_Order);
    ss= 8; while (((int32)1<<(int32)ss)<p) ss++; ss+= 6;
    /*scale to 14.16 representation*/
    i= DivBy(ss,EquTrainFactor); EQU_mi= Norm14_16(i,1);
    i= DivBy(i,EquWorkFactor); EQU_mi_Normal= Norm14_16(i,1);
  }/*if*/
}/*vxx_rx_SetScaling*/

void __fastcall vxx_rx_CorrectGain(VxxRxChan RxChan, int Desirable, int Real) {
 int32 v;
  if ((Real<=0)||(Desirable<=0)) return;
  /*normalize gain factor*/
  v= (int32)Desirable;
  v= (v<<(int32)10)/(int32)Real;
  v= frac_mul32(v,Gaini,10);
  while (v<  (int32)32768) { v<<= 1; Gaini_Scale++; }
  while (v>= (int32)40000) { v>>= 1; Gaini_Scale--; }
  Gaini= v;
}/*vxx_rx_CorrectGain*/

/*init FSK demodulator (v21,v23/75)*/
static void InitFsk(VxxRxChan RxChan, int Baud_Rate, int Carrier_Freq) {
  Int_Phase= 0; Carrier= 0u; Icm= 8000;
  fsk_bit= -1; fsk_debounce= 0; Cnt3= 0;

#if (_v21_|_v8_)
  if (Baud_Rate==300) { /*v21*/
    Dcm= (int32)(300*5); Spl_Order= sh_300_1080; /*47*/
    if (Carrier_Freq<1750) { /*v21L*/
      fsk_h1= hi1_300_1080; fsk_h2= hi2_300_1080; Car_Step= Ps_8000_1080;
    }else { /*v21H*/
      fsk_h1= hi1_300_1750; fsk_h2= hi2_300_1750; Car_Step= Ps_8000_1750;
    }/*if*/
  }/*if*/
#endif
#if (_v23_)
  if (Baud_Rate==75) { /*v23/75*/
    Carrier_Freq= Carrier_Freq;
    Dcm= (int32)(75*5); Spl_Order= sh_75_420; /*99*/
    fsk_h1= hi1_75_420; fsk_h2= hi2_75_420; Car_Step= Ps_8000_0420;
  }/*if*/
#endif
}/*InitFsk*/

#ifndef _NoPack_
#pragma pack(push,1)
#endif

typedef enum {/*all standards supported by vxx_rx_Demodulate*/
/* 0*/ x_nil,
/* 1*/ x_v27_2400,  /* 2*/ x_v27_4800,  /* 3*/ x_v29,       /* 4*/ x_v17,
/* 5*/ x_v23_600,   /* 6*/ x_v23_1200,  /* 7*/ x_v22L,      /* 8*/ x_v22H,
/* 9*/ x_v32,       /*10*/ x_v32_0600,  /*11*/ x_v32_1800,  /*12*/ x_v34_2400L,
/*13*/ x_v34_2400H, /*14*/ x_v34_3000L, /*15*/ x_v34_3000H, /*16*/ x_v34_3200L,
/*17*/ x_v34_3200H, /*18*/ x_v34_3429
} x_std_type;

typedef struct {
  short ICM, DCM;      /*interpolation/decimation ratio*/
  short Iord;          /*interpolator order*/
  short Sord;          /*splitter order*/
  card32 PS;           /*carrier phase step*/
  short A40;           /*BECM BPF bandwidth*/
  short Cl, Ch, Cc;    /*BECM BPF centers*/
  short Delay;         /*BECM delay*/
} x_std_descr;

static const x_std_descr x_data[19] = {
              /* ICM  DCM,         Iord,         Sord,           PS,    A40,          Cl,          Ch,          Cc Delay*/
/*x_nil*/       {  0,   0,            0,            0,            0,      0,           0,           0,           0,  -1 },
/*x_v27_2400*/  {135, 180, I_6000_Order, sh_1200_1800, Ps_6000_1800, A_1200,Cl_1200_1800,Ch_1200_1800,Cc_1200_1800, 5-1 }, /*x_v27_2400*/
/*x_v27_4800*/  {180, 180, I_8000_Order, sh_1600_1800, Ps_8000_1800, A_1600,Cl_1600_1800,Ch_1600_1800,Cc_1600_1800, 5-1 }, /*x_v27_4800*/
/*x_v29*/       {162, 180, I_7200_Order, sh_2400_1700, Ps_7200_1700, A_2400,Cl_2400_1700,Ch_2400_1700,Cc_2400_1700, 3-2 }, /*x_v29*/
/*x_v17*/       {162, 180, I_7200_Order, sh_2400_1800, Ps_7200_1800, A_2400,Cl_2400_1800,Ch_2400_1800,Cc_2400_1800, 3-2 }, /*x_v17*/
/*x_v23_600*/   {135, 180, I_6000_Order, sh_600_1500,  Ps_6000_1500,      0,           0,           0,           0,  -1 }, /*x_v23_600*/
/*x_v23_1200*/  {135, 180, I_6000_Order, sh_1200_1700, Ps_6000_1700,      0,           0,           0,           0,  -1 }, /*x_v23_1200*/
/*x_v22L*/      {162, 180, I_7200_Order, sh_600_1200,  Ps_7200_1200, A_0600,Cl_0600_1200,Ch_0600_1200,Cc_0600_1200,12-8 }, /*x_v22L*/
/*x_v22H*/      {162, 180, I_7200_Order, sh_600_1200,  Ps_7200_2400, A_0600,Cl_0600_2400,Ch_0600_2400,Cc_0600_2400,12-8 }, /*x_v22H*/
/*x_v32*/       {162, 180, I_7200_Order, sh_2400_1800, Ps_7200_1800, A_2400,Cl_2400_1800,Ch_2400_1800,Cc_2400_1800, 3-2 }, /*x_v32*/
/*x_v32_0600*/  {162, 180, I_7200_Order, sh_2406_0600, Ps_7200_0600,      0,           0,           0,           0,  -1 }, /*x_v32_0600*/
/*x_v32_1800*/  {162, 180, I_7200_Order, sh_2406_1800, Ps_7200_1800,      0,           0,           0,           0,  -1 }, /*x_v32_1800*/
/*x_v34_2400L*/ {162, 180, I_7200_Order, sh_2400_1600, Ps_7200_1600, A_2400,Cl_2400_1600,Ch_2400_1600,Cc_2400_1600, 3-2 }, /*x_v34_2400L*/
/*x_v34_2400H*/ {162, 180, I_7200_Order, sh_2400_1800, Ps_7200_1800, A_2400,Cl_2400_1800,Ch_2400_1800,Cc_2400_1800, 3-2 }, /*x_v34_2400H*/
/*x_v34_3000L*/ {198, 176, I_9000_Order, sh_3000_1800, Ps_9000_1800, A_3000,Cl_3000_1800,Ch_3000_1800,Cc_3000_1800, 3-2 }, /*x_v34_3000L*/
/*x_v34_3000H*/ {198, 176, I_9000_Order, sh_3000_2000, Ps_9000_2000, A_3000,Cl_3000_2000,Ch_3000_2000,Cc_3000_2000, 3-2 }, /*x_v34_3000H*/
/*x_v34_3200L*/ {216, 180, I_9600_Order, sh_3200_1829, Ps_9600_1829, A_3200,Cl_3200_1829,Ch_3200_1829,Cc_3200_1829, 3-2 }, /*x_v34_3200L*/
/*x_v34_3200H*/ {216, 180, I_9600_Order, sh_3200_1920, Ps_9600_1920, A_3200,Cl_3200_1920,Ch_3200_1920,Cc_3200_1920, 3-2 }, /*x_v34_3200H*/
/*x_v34_3429*/  {234, 182,I_10286_Order, sh_3429_1959,Ps_10286_1959, A_3429,Cl_3429_1959,Ch_3429_1959,Cc_3429_1959, 3-2 }  /*x_v34_3429*/
};

#ifndef _NoPack_
#pragma pack(pop)
#endif


#if (USE_INT)
 
/*init QAM/DPSK demodulator as int*/
static void Initi(VxxRxChan RxChan,
                  int Baud_Rate,   int Carrier_Freq,
                  int InpFilter_K, int spec_operations) {
 int i; x_std_type xstd= x_nil;
 int16 const *hi1, *hi2;

  hi1= (int16 const*)0; hi2= (int16 const*)0;

  i= InpFilter_K;
  /*AGC*/
  Gaini_Update= 4;
  /*BECM*/
  m1li= m2li= m3li= m4li= 0;
  m1hi= m2hi= m3hi= m4hi= 0;
  m1ci= m2ci= m3ci= m4ci= 0;
  Asi= Aci= A40i= Cli= Chi= Cci= 0;
  /*carrer*/
  Carrier= 0;

#if (_v22_|_v34_|_v34h_|_v90d_)
  if (Baud_Rate==600) { /*Fsym= 600 (v22,v22bis,v34h)*/
    Int_h_int= hi_7200;
    if (Carrier_Freq==1200) {
      xstd= x_v22L; hi1= hi1_600_1200; hi2= hi2_600_1200;
    }else { /*2400*/
      xstd= x_v22H; hi1= hi1_600_2400; hi2= hi2_600_2400;
    }/*if*/
  }/*if*/
#endif /*(_v22_|_v34_|_v90d_)*/

#if (_v23_)
  if (Baud_Rate==623) { /*v23/600*/
    xstd= x_v23_600;
    Int_h_int= hi_6000; hi1= hi1_600_1500; hi2= hi2_600_1500;
  }/*if*/
#endif

#if (_v27_)
  if (Baud_Rate==1200) { /*Fsym=1200 (v27ter/2400)*/
    xstd= x_v27_2400;
    Int_h_int= hi_6000; hi1= hi1_1200_1800; hi2= hi2_1200_1800;
  }/*if*/
#endif

#if (_v23_)
  if (Baud_Rate==1223) { /*v23/1200*/
    xstd= x_v23_1200;
    Int_h_int= hi_6000; hi1= hi1_1200_1700; hi2= hi2_1200_1700;
  }/*if*/
#endif

#if (_v27_)
  if (Baud_Rate==1600) { /*Fsym= 1600 (v27ter/4800)*/
    xstd= x_v27_4800;
    Int_h_int= hi_8000; hi1= hi1_1600_1800; hi2= hi2_1600_1800;
  }/*if*/
#endif /*(_v27_)*/

#if (_v29_|_v17_)
  if (Baud_Rate==2401) { /*Fsym= 2400 (v29, v17)*/
    Int_h_int= hi_7200;
    if (Carrier_Freq==1700) {
#if (_v29_)
      xstd= x_v29; hi1= hi1_2400_1700; hi2= hi2_2400_1700;
#endif /*(_v29_)*/
    }else {
#if (_v17_)
      xstd= x_v17; hi1= hi1_2400_1800; hi2= hi2_2400_1800;
#endif /*(_v17_)*/
    }/*if*/
  }/*if*/
#endif /*(_v29_|_v17_)*/

#if (_v32_|_v34_|_v34h_|_v90d_)
  if (Baud_Rate==2400) { /*Fsym= 2400 (v32,v32bis,v34/2400,v34h/2400)*/
    Int_h_int= hi_7200;
#if (_v34_|_v34h_|_v90d_)
    if (Carrier_Freq==1600) {
      xstd= x_v34_2400L; hi1= hi1_2400_1600; hi2= hi2_2400_1600;
    }else
#endif
    { xstd= x_v32; hi1= hi1_2400_1800; hi2= hi2_2400_1800; } /*v32 or v34_2400H*/
  }/*if*/
#endif

#if (_v32_)
  if (Baud_Rate==2406) { /*v32,v32bis special mode*/
    Int_h_int= hi_7200;
    if (Carrier_Freq==600) {
      xstd= x_v32_0600; hi1= hi1_2406_0600; hi2= hi2_2406_0600;
    }else {
      xstd= x_v32_1800; hi1= hi1_2406_1800; hi2= hi2_2406_1800;
    }/*if*/
  }/*if*/
#endif

#if (_v34_|_v34h_|_v90d_)
  if (Baud_Rate==3000) { /*Fsym= 3000 (v34)*/
    Int_h_int= hi_9000;
    if (Carrier_Freq==1800) {
      xstd= x_v34_3000L; hi1= hi1_3000_1800; hi2= hi2_3000_1800;
    }else { /*2000*/
      xstd= x_v34_3000H; hi1= hi1_3000_2000; hi2= hi2_3000_2000;
    }/*if*/
  }/*if*/
#endif

#if (_v34_|_v34h_|_v90d_)
  if (Baud_Rate==3200) { /*Fsym= 3200 (v34)*/
    Int_h_int= hi_9600;
    if (Carrier_Freq==1829) {
      xstd= x_v34_3200L; hi1= hi1_3200_1829; hi2= hi2_3200_1829;
    }else { /*1920*/
      xstd= x_v34_3200H; hi1= hi1_3200_1920; hi2= hi2_3200_1920;
    }/*if*/
  }/*if*/
#endif

#if (_v34_|_v34h_|_v90d_)
  if (Baud_Rate==3429) { /*Fsym= 3429 (v34)*/
    Int_h_int= hi_10286;
    xstd= x_v34_3429; hi1= hi1_3429_1959; hi2= hi2_3429_1959;
  }/*if*/
#endif

  /*BECM*/
  A40i= (int)x_data[xstd].A40; Asi= A40i<<1; Aci= A40i;
  Cci= (int)x_data[xstd].Cc; if (Cci== -16384) Cci= 0;
  Cli= (int)x_data[xstd].Cl; Chi= (int)x_data[xstd].Ch;
  BECM_delay= (int)x_data[xstd].Delay;
  /*carrier*/
  Car_Step= x_data[xstd].PS;
  /*interpolator*/
  Int_Order= x_data[xstd].Iord;
#ifdef _AssignIntEntryPoint
  _AssignIntEntryPoint
#endif
  Icm= (int32)x_data[xstd].ICM; Icm= (Icm<<TimeScaleShift);
  Dcm= (int32)x_data[xstd].DCM; Dcm= (Dcm<<TimeScaleShift);
  /*splitter*/
  Spl_Order= x_data[xstd].Sord;

  /*fill equalizer*/
#if (Expand3429)
  if (Baud_Rate==3429) {
    /*order manipulation*/
    int NewOrder= 35*3+2;
    int ii= (NewOrder-Spl_Order)>>1;
    if (spec_operations&vxx_rx_spec_ResetEqualizer) {
      Fill16(chi16,RxSplTdlSize,0); Fill16(shi16,RxSplTdlSize,0);
      Fill32(chi32,RxSplTdlSize,0); Fill32(shi32,RxSplTdlSize,0);
      for (i=0; i<Spl_Order; i++) {
        chi32[i+ii]= (int32)(chi16[i+ii]= (int16)hi1[i])<<(int32)16;
        shi32[i+ii]= (int32)(shi16[i+ii]= (int16)hi2[i])<<(int32)16;
      }/*for*/
    }/*if*/
    Spl_Order= NewOrder;
  }else
#endif
  {
    if (spec_operations&vxx_rx_spec_ResetEqualizer) {
      Fill16(chi16,RxSplTdlSize,0); Fill16(shi16,RxSplTdlSize,0);
      Fill32(chi32,RxSplTdlSize,0); Fill32(shi32,RxSplTdlSize,0);
      for (i=0; i<Spl_Order; i++) {
        chi32[i]= (int32)(chi16[i]= (int16)hi1[i])<<(int32)16;
        shi32[i]= (int32)(shi16[i]= (int16)hi2[i])<<(int32)16;
      }/*for*/
    }/*if*/
  }/*if*/

}/*Initi*/
#endif

void __fastcall vxx_rx_Init(VxxRxChan RxChan,
                            int Baud_Rate,   int Carrier_Freq,
                            int InpFilter_K, int spec_operations) {
  mode= (unsigned)spec_operations;
  Rx_Status= 0;
  Dp2=Pr_Re=Pr_Im= 0;            /*phase DPLL*/
  Pr_Sam= 0; Pre_K= InpFilter_K; /*input prfilter*/
  GoodCnt= 0; EF= 0; Mod3= 0; Cnt3= 0; MeanErr= 0; MeanAmpl= 0;
  if (Baud_Rate<=300) { /*FSK*/
    InitFsk(RxChan,Baud_Rate,Carrier_Freq);
  }else {
    Gaini= 4096; Gaini_Limit= 0x7fffffff; Gaini_Scale= 14;
    Demodulate= Demodulate_int; /*implementation*/
    Initi(RxChan,Baud_Rate,Carrier_Freq,InpFilter_K,spec_operations);
#if (_v22_|_v34h_)
    if (spec_operations&vxx_rx_spec_SymbolRateEqualizer) {
      Fill16(Cri16,5,0); Fill16(Cii16,5,0);
      Fill32(Cri32,5,0); Fill32(Cii32,5,0);
      Fill16(Yri,5,0);   Fill16(Yii,5,0);
      Cri16[2]= 16384; Cri32[2]= 0x40000000; /*1<<30*/
    }/*if*/
#endif
  }/*if*/
  if (spec_operations&vxx_rx_spec_SymbolRateEqualizer) EF|= vxx_EF_SymbolRateEqualizer;
}/*vxx_rx_Init*/

void __fastcall vxx_rx_SetTimingRecovery(VxxRxChan RxChan, int As_mul, int Ac_mul, int K1, int K2, int reset) {
  TK1= K1; TK2= K2; Asi= A40i*As_mul; Aci= A40i*Ac_mul;
  if (reset) {
    Tsum= 0;
    m1li= m2li= m3li= m4li= 0;
    m1hi= m2hi= m3hi= m4hi= 0;
    m1ci= m2ci= m3ci= m4ci= 0;
  }/*if*/
}/*vxx_rx_SetTimingRecovery*/

#if (_v32_)
void __fastcall vxx_rx_InitSecondPhSplitter(VxxRxChan RxChan, int Baud_Rate, int Carrier_Freq) {
  Carrier1= 0u;
  if (Baud_Rate==2406) {
    EF|= vxx_EF_SecondPhaseSplitter;
    /*symbol rate 3*2400=7200, phase_splitter_band_width=600Hz*/
    if (Carrier_Freq==600) {
      chi1= hi1_2406_0600; shi1= hi2_2406_0600; Car_Step1= Ps_7200_0600;
    }else {
      chi1= hi1_2406_1800; shi1= hi2_2406_1800; Car_Step1= Ps_7200_1800;
    }/*if*/
  }/*if*/
}/*vxx_rx_InitSecondPhSplitter*/
#endif

static void __fastcall int2short(int16 *src, short *dst, int len) {
  while (--len>=0) *dst++= (short)*src++;
}/*int2short*/

static void __fastcall short2int(short *src, int16 *dst, int len) {
  while (--len>=0) *dst++= (int16)*src++;
}/*short2int*/

void __fastcall vxx_rx_SaveFIR(VxxRxChan RxChan, void *ReFIR, void *ImFIR, int *FIRsize) {
  *FIRsize= Spl_Order;
  if (EF&vxx_EF_SymbolRateEqualizer) {
#if (_v22_|_v34h_)
    int2short(Cri16,(short*)ReFIR,5);
    int2short(Cii16,(short*)ImFIR,5);
#endif
  }else {
    int2short(chi16,(short*)ReFIR,Spl_Order);
    int2short(shi16,(short*)ImFIR,Spl_Order);
  }/*if*/
}/*Vxx_rx_SaveFIR*/

void __fastcall vxx_rx_SetFIR(VxxRxChan RxChan, void *ReFIR, void *ImFIR, int FIRsize) {
 int i;
  Spl_Order= FIRsize;
  if (EF&vxx_EF_SymbolRateEqualizer) {
#if (_v22_|_v34h_)
    short2int((short*)ReFIR,Cri16,5);
    short2int((short*)ImFIR,Cii16,5); i= 4;
    do { /*convert 16 to 32*/
      Cri32[i]= (int32)Cri16[i]<<(int32)16;
      Cii32[i]= (int32)Cii16[i]<<(int32)16;
    } while (--i>=0);
#endif
  }else {
    short2int((short*)ReFIR,chi16,Spl_Order);
    short2int((short*)ImFIR,shi16,Spl_Order); i= Spl_Order-1;
    do {
      chi32[i]= (int32)chi16[i]<<(int32)16;
      shi32[i]= (int32)shi16[i]<<(int32)16;
    } while (--i>=0);
  }/*if*/
}/*Vxx_rx_SetFIR*/

void __fastcall vxx_rx_ResetPrecoderCoefficients(VxxRxChan RxChan) {
#if (USE_v34_PRECODER&(_v34_|_v34h_|_v90d_|_v90a_))
  Fill16(Cri16,3,0); Fill16(Cii16,3,0);
  Fill32(Cri32,3,0); Fill32(Cii32,3,0);
  Fill16(Yri,3,0);   Fill16(Yii,3,0);
#else
  _NOPAR(RxChan);
#endif
}/*vxx_rx_ResetPrecoderCoefficients*/

#if ((_v34_|_v34h_|_v90d_)&USE_v34_PRECODER)
void __fastcall vxx_rx_GetPrecoderCoefficients(VxxRxChan RxChan, short *reim) {
 int i= 2;
  do { reim[i+i]= (short)Cri16[i]; reim[i+i+1]= (short)Cii16[i]; } while (--i>=0);
}/*vxx_rx_GetPrecoderCoefficients*/

void __fastcall vxx_rx_SetPrecoderCoefficients(VxxRxChan RxChan, short *reim) {
 int i= 2;
  do {
    Cri16[i]= (int16)reim[i+i];   Cri32[i]= (int32)Cri16[i]<<(int32)16;
    Cii16[i]= (int16)reim[i+i+1]; Cii32[i]= (int32)Cii16[i]<<(int32)16;
  } while (--i>=0);
  Fill16(Yri,3,0); Fill16(Yii,3,0);
}/*vxx_rx_GetPrecoderCoefficients*/

#endif /*(_v34_|_v34h_|_v90d_)&USE_v34_PRECODER)*/

