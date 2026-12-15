/************************************************/
/*                  MetaModem                   */
/*    Copyright 1997-1999 MetaSoft, Co. Ltd.    */
/*             All rights reserved              */
/*                                              */
/* File: vxx_tx.c                               */
/* Protocol:v8,v21,v23,v22bis,v32bis,v34,v90    */
/* Author: Vladimir Mints, Andrew Zinchenko     */
/* MMX assembler codes: Andrew Matveev          */
/* Comment: set QAM/DPSK/FSK modulators         */
/*                                              */
/************************************************/

#include "vxx_type.h"
#include "vxx_tx.h"
#include "sine1024.h"
#include "cpu_spec.h"
#include "vxx_tfir.h"
#include "vxx_txsc.h"
#include "tracer.h"

/*#define OutBufferingTesting*/

#ifdef OutBufferingTesting
#include "mtrace.h"
#endif

#define pow21        ((card32)1<<(card32)21)
#define TxTdlLim     ((TxTdlSize*2)-1)

#define Ps_0015_8000  (card32)8053064u
#define Ps_0390_8000  (card32)209379656u
#define Ps_0450_8000  (card32)241591910u
#define Ps_0550_8000  (card32)295279002u
#define Ps_0980_8000  (card32)526133494u
#define Ps_1180_8000  (card32)633507676u
#define Ps_1200_8000  (card32)644245094u
#define Ps_1300_8000  (card32)697932186u
#define Ps_1500_8000  (card32)805306368u
#define Ps_1600_8000  (card32)858993459u
#define Ps_1650_8000  (card32)885837005u
#define Ps_1700_8000  (card32)912680550u
#define Ps_1800_8000  (card32)966367642u
#define Ps_1829_8000  (card32)981706811u
#define Ps_1850_8000  (card32)993211187u
#define Ps_1920_8000  (card32)1030792151u
#define Ps_1959_8000  (card32)1051828726u
#define Ps_2000_8000  (card32)1073741824u
#define Ps_2100_8000  (card32)1127428915u
#define Ps_2400_8000  (card32)1288490189u
#define Ps_1600_2400  (card32)2863311531u
#define Ps_1800_2400  (card32)3221225472u
#define Ps_1700_2400  (card32)3042268501u
#define Ps_1829_2400  (card32)3272356035u
#define Ps_1920_2400  (card32)3435973837u
#define Ps_2000_2400  (card32)3579139413u
#define Ps_1959_2400  (card32)3506095752u
#define Ps_1800_3000  (card32)2576980378u
#define Ps_2000_3000  (card32)2863311531u
#define Ps_1829_3200  (card32)2454267026u
#define Ps_1920_3200  (card32)2576980378u
#define Ps_1959_3429  (card32)2454267026u
#define Ps_1200_600   (card32)0u
#define Ps_2400_600   (card32)0u


/*CPU dependent entry point*/
int (__fastcall *vxx_tx_Modulate)(VxxTxChan TxChan, short *TxReIm, int SrcSize, short *DstBuf, int DstSize);

/*references to context descriptor fields*/

#define ScrChanNum TxChan->_TxTraceChan /*name for screen tracer*/
#define ScrChan    TxChan->ScrTrcDat    /*name for screen tracer*/
#define TxtChanNum 0
/*names redefinition*/
#define TxSamNum       TxChan->_TxSamNum
#define Tx_Fir_Order   TxChan->_Tx_Fir_Order
#define Tx_Int_Factor  TxChan->_Tx_Int_Factor
#define Tx_Di          TxChan->_Tx_Di
#define Tx_Ic          TxChan->_Tx_Ic
#define Tx_Dc          TxChan->_Tx_Dc
#define Tx_Carrier     TxChan->_Tx_Carrier
#define Gt_Carrier     TxChan->_Gt_Carrier
#define Tx_Car_Step    TxChan->_Tx_Car_Step
#define Tx_Car_Step1   TxChan->_Tx_Car_Step1
#define TxInp          TxChan->_TxInp
#define TxOut          TxChan->_TxOut
#define OutBuf         TxChan->_OutBuf
/*specific for float implementation*/
#define Nrmf           TxChan->_VxxTxData.VxxTxf._Nrmf
#define InvEmeanf      TxChan->_VxxTxData.VxxTxf._InvEmeanf
#define Tx_h1f         TxChan->_VxxTxData.VxxTxf._Tx_h1f
#define Tx_h2f         TxChan->_VxxTxData.VxxTxf._Tx_h2f
#define Tx_Re_TDLf     TxChan->_VxxTxData.VxxTxf._Tx_Re_TDLf
#define Tx_Im_TDLf     TxChan->_VxxTxData.VxxTxf._Tx_Im_TDLf
/*specific for int implementation*/
#define Nrmi           TxChan->_VxxTxData.VxxTxi._Nrmi
#define InvEmeani      TxChan->_VxxTxData.VxxTxi._InvEmeani
#define Tx_h1i         TxChan->_VxxTxData.VxxTxi._Tx_h1i
#define Tx_h2i         TxChan->_VxxTxData.VxxTxi._Tx_h2i
#define Tx_Re_TDLi     TxChan->_VxxTxData.VxxTxi._Tx_Re_TDLi
#define Tx_Im_TDLi     TxChan->_VxxTxData.VxxTxi._Tx_Im_TDLi
/*specific for MMX implementation*/
#define Nrmx            TxChan->_VxxTxData.VxxTxx._Nrmx
#define InvEmeanx       TxChan->_VxxTxData.VxxTxx._InvEmeanx
#define Tx_h1x          TxChan->_VxxTxData.VxxTxx._Tx_h1x
#define Tx_h2x          TxChan->_VxxTxData.VxxTxx._Tx_h2x
#define Tx_Re_TDLx      TxChan->_VxxTxData.VxxTxx._Tx_Re_TDLx
#define Tx_Re_TDLx_area TxChan->_VxxTxData.VxxTxx._Tx_Re_TDLx_area
#define Tx_Im_TDLx      TxChan->_VxxTxData.VxxTxx._Tx_Im_TDLx
#define Tx_Im_TDLx_area TxChan->_VxxTxData.VxxTxx._Tx_Im_TDLx_area
#define TxMmxParam      TxChan->_VxxTxData.VxxTxx._TxMmxData

static int __fastcall RefreshOutBuf(VxxTxChan TxChan, short *DstBuf, int DstSize) {
 int Filled;
  Filled= 0;
#ifdef OutBufferingTesting
  if ((TxOut>=_MdmBlockSize)||(TxInp>=_MdmBlockSize)) {
    Mes1Num2D("vxx. Tx overflow",TxInp,TxOut)
  }/*if*/
#endif
  while ((TxOut!=TxInp)&&(DstSize>0)) {
    *DstBuf++= OutBuf[TxOut++]; DstSize--; Filled++;
  }/*while*/
  if (TxOut==TxInp) TxOut= TxInp= 0;
#ifdef OutBufferingTesting
  else {
    Mes1Num2D("vxx. Tx buffering",TxInp,TxOut)
  }
#endif
  return Filled;
}/*RefreshOutBuf*/

#if (USE_INT)
/*use multiplication by carrier before filtering algorithm*/
static int __fastcall Modulatei(VxxTxChan TxChan, short *TxReIm, int SrcSize, short *DstBuf, int DstSize) {
 int i, n, Re0, Im0, cv, sv;
 int32 Re32, Im32;
 int16 *TDL1, *TDL2;
 int16 const *h1,*h2;
 unsigned ui;

  if (TxInp==TxOut) { n= 0; TxInp= TxOut= 0;
  }else { n= RefreshOutBuf(TxChan,DstBuf,DstSize);
    DstSize-= n; DstBuf+= n;
  }/*if*/
  while (--SrcSize>=0) {
    TDL1= Tx_Re_TDLi; TDL2= Tx_Im_TDLi;
    /*next Re/Im pair*/
    Re0= (int)(*TxReIm++); Im0= (int)(*TxReIm++);
#if (_v34_)
    /*v34 nonlinear encoder*/
    if (InvEmeani) {
      Re32= Re0; Im32= Im0;
      Re32= int_mul32(Re32,Re32) + int_mul32(Im32,Im32); Re32= frac_rnd(Re32,8);
      Re32= int_mul32(Re32,(int32)InvEmeani) + 4095;
      i= (int)frac_rnd(Re32,13);
      if (i<=768) { i= (int)NeLowi[i];
      }else { i= (i-768+2)>>2;
        if (i>768) i= 768;
        i= (int)NeHighi[i];
      }/*if*/
      Re0= frac_mul16(Re0,i,14); Im0= frac_mul16(Im0,i,14);
    }/*if*/
#endif
    /*multiplication by carrier and store in TDL*/
    Tx_Carrier+= Tx_Car_Step; ui= (unsigned)(((Tx_Carrier+pow21)>>22u)&1023);
    sv= int_sine(ui); ui= (ui+256)&1023; cv= int_sine(ui);
    Tx_Di= (Tx_Di-1)&TxTdlLim; i= (Tx_Di-TxTdlSize)&TxTdlLim;
    Re0= frac_mul16(Re0,Nrmi,9);
    Im0= frac_mul16(Im0,Nrmi,9);
    TDL1[i]= TDL1[Tx_Di]= (int16)frac_rnd((int_mul16(Re0,cv)-int_mul16(Im0,sv)),14);
    TDL2[i]= TDL2[Tx_Di]= (int16)frac_rnd((int_mul16(Im0,cv)+int_mul16(Re0,sv)),14);
    if (i<Tx_Di) Tx_Di= i;
    /*modulate one symbol*/
    while (Tx_Ic<Tx_Int_Factor) {
      /*convolution*/
#if (USE_MMX)
      i= Tx_Ic*((Tx_Fir_Order+3)&0xfffffffc);
#else
      i= Tx_Ic*Tx_Fir_Order;
#endif
      h1= Tx_h1i; h1+= i; h2= Tx_h2i; h2+= i;
      TDL1= &Tx_Re_TDLi[Tx_Di]; TDL2= &Tx_Im_TDLi[Tx_Di];
      Re32= Im32= 0; i= Tx_Fir_Order;
      int_convolve_tx(Re32,Im32,TDL1,TDL2,h1,h2,i)
      Re32+= Im32; i= (int)frac_rnd(Re32,13);
      /*guard tone*/
      if (Tx_Car_Step1) {
        Gt_Carrier+= Tx_Car_Step1;
        ui= (unsigned)((Gt_Carrier>>(card32)22u)&1023);
        i+= (int)(int_sine(ui)>>2);
      }/*if*/
      /*place sample into output buffer*/ TxSamNum++;
      if (DstSize>0) { *DstBuf++= (short)i; n++; DstSize--; }
      else           { OutBuf[TxInp++]= (short)i; }
      Tx_Ic+= Tx_Dc;
    }/*while*/
    Tx_Ic-= Tx_Int_Factor;
  }/*while*/
  return n;
}/*Modulatei*/
#endif


/*FSK modulation*/
int __fastcall vxx_fsk_Modulate(VxxTxChan TxChan,
                                unsigned BitString,           /*source*/
                                short *DstBuf, int DstSize) { /*destination*/
 int n,v;
 unsigned ui;
 card32 usi;
  /*refresh output buffer*/
  if (TxInp==TxOut) { n= 0; TxInp= TxOut= 0;
  }else { n= RefreshOutBuf(TxChan,DstBuf,DstSize);
    DstSize-= n; DstBuf+= n;
  }/*if*/
  /*bit output string*/
  do {
    if (BitString&1u) usi= Tx_Car_Step1; else usi= Tx_Car_Step;
    while (Tx_Ic<Tx_Int_Factor) {
      Tx_Carrier+= usi;
      ui= (unsigned)(((Tx_Carrier+pow21)>>22u)&0x3ffu);
      v= int_sine(ui)>>1;
      /*place sample into output buffer*/ TxSamNum++;
      if (DstSize>0) { *DstBuf++= (short)v; n++; DstSize--; }
      else           { OutBuf[TxInp++]= (short)v; }
      Tx_Ic+= Tx_Dc;
    }/*while*/
    Tx_Ic-= Tx_Int_Factor;
  } while ((BitString>>=1u)>1u);
  return n;
}/*vxx_fsk_Modulate*/

int __fastcall vxx_sine_Modulate(VxxTxChan TxChan,
                                 int number, card32 Step32,   /*source*/
                                 short *DstBuf, int DstSize) { /*destination*/
 int v,n;
 unsigned ui;
  /*refresh output buffer*/
  if (TxInp==TxOut) { n= 0; TxInp= TxOut= 0;
  }else { n= RefreshOutBuf(TxChan,DstBuf,DstSize);
    DstSize-= n; DstBuf+= n;
  }/*if*/
  /*sine wave*/
  do {
    if (Step32) {
      Tx_Carrier+= Step32;
      ui= (unsigned)(((Tx_Carrier+pow21)>>22u)&0x3ffu);
      v= int_sine(ui)>>1;
    }else { v= 0;
    }/*if*/
    /*place sample into output buffer*/ TxSamNum++;
    if (DstSize>0) { *DstBuf++= (short)v; n++; DstSize--; }
    else           { OutBuf[TxInp++]= (short)v; }
  } while (--number>0);
  return n;
}/*vxx_sine_Modulate*/

int __fastcall vxx_ANSam_Modulate(VxxTxChan TxChan,
                                  int number,                   /*source*/
                                  short *DstBuf, int DstSize) { /*destination*/
 int v,vv,n;
 unsigned ui;
  /*refresh output buffer*/
  if (TxInp==TxOut) { n= 0; TxInp= TxOut= 0;
  }else { n= RefreshOutBuf(TxChan,DstBuf,DstSize);
    DstSize-= n; DstBuf+= n;
  }/*if*/
  /*ANSam is generated directly as sine wave rather then as QAM signal*/
  do {
    if (++Tx_Di>=3600) { Tx_Di= 0; Tx_Carrier+= (card32)0x80000000u; }
    Tx_Carrier+= Ps_2100_8000; Tx_Car_Step1+= Ps_0015_8000;
    ui= (unsigned)((Tx_Carrier>>22u)&0x3ffu);   v= int_sine(ui);
    ui= (unsigned)((Tx_Car_Step1>>22u)&0x3ffu); vv= int_sine(ui);
    vv= 16384+(vv>>2)-(vv>>5);
    v= frac_mul16(v,vv,15);
    /*place sample into output buffer*/ TxSamNum++;
    if (DstSize>0) { *DstBuf++= (short)v; n++; DstSize--; }
    else           { OutBuf[TxInp++]= (short)v; }
  } while (--number>0);
  return n;
}/*vxx_ANSam_Modulate*/

int __fastcall vxx_copy_Modulate(VxxTxChan TxChan,
                                 short *SrcBuf, int SrcSize,
                                 short *DstBuf, int DstSize) {
 int n;
  /*refresh output buffer*/
  if (TxInp==TxOut) { n= 0; TxInp= TxOut= 0;
  }else { n= RefreshOutBuf(TxChan,DstBuf,DstSize);
    DstSize-= n; DstBuf+= n;
  }/*if*/
  /*copy*/
  while (--SrcSize>=0) {
    /*place sample into output buffer*/ TxSamNum++;
    if (DstSize>0) { *DstBuf++= *SrcBuf++; n++; DstSize--; }
    else           { OutBuf[TxInp++]= *SrcBuf++; }
  }/*while*/
  return n;
}/*vxx_copy_Modulate*/

void __fastcall vxx_tx_Reset(VxxTxChan TxChan, int TrcChan) {
  ScrChanNum= TrcChan;
  vxx_tx_Modulate= Modulatei;
  vxx_tx_ResetTdl(TxChan);
  TxSamNum= 0u;
  Tx_Di= 0; Tx_Carrier= Gt_Carrier= 0u;
  TxInp= TxOut= 0;
}/*vxx_tx_Reset*/

void __fastcall vxx_tx_ResetTdl(VxxTxChan TxChan) {
  Fill16(Tx_Re_TDLi,TxTdlSize<<1,0);
  Fill16(Tx_Im_TDLi,TxTdlSize<<1,0);
}/*vxx_tx_ResetTdl*/

void __fastcall vxx_tx_SetPowerNorm1(VxxTxChan TxChan, int k_mult_by_256, card32 Emean) {
/*Nrmi= k_mult_by_256<<2; replaced*/
  Nrmi= k_mult_by_256<<1; /*to avoid Nrmi overflow*/
  _NOPAR(Emean); 
}/*vxx_tx_SetPowerNorm1*/

void __fastcall vxx_tx_SetPowerNorm2(VxxTxChan TxChan, int MeanAmpl8, card32 Emean) {
/*Nrmi= (int)((((int32)8192*(int32)1024*(int32)8)+((int32)MeanAmpl8>>(int32)1))/(int32)MeanAmpl8);*/
  Nrmi= (int)((((int32)8192*(int32) 512*(int32)8)+((int32)MeanAmpl8>>(int32)1))/(int32)MeanAmpl8); /*to avoid Nrmi overflow*/
  InvEmeani= 0;
  if (Emean) InvEmeani= (int)((((int32)512*((int32)1<<(int32)21))+((int32)Emean>>(int32)1))/(int32)Emean);
}/*vxx_tx_SetPowerNorm2*/

#ifndef _NoPack_
#pragma pack(push,1)
#endif

typedef enum { /*all standards supported by this module*/
/* 0*/ x_nil,
/* 1*/ x_v23_75,    /* 2*/ x_v21L,      /* 3*/ x_v21H,      /* 4*/ x_v23_600,
/* 5*/ x_v23_1200,  /* 6*/ x_v22_1200,  /* 7*/ x_v22_2400,  /* 8*/ x_v34_1200,
/* 9*/ x_v34_2400,  /*10*/ x_2400_1600, /*11*/ x_2400_1700, /*12*/ x_2400_1800,
/*13*/ x_3000_1800, /*14*/ x_3000_2000, /*15*/ x_3200_1829, /*16*/ x_3200_1920,
/*17*/ x_3429_1959
} x_std_type;

typedef struct {
  short ICM;  /*interpolation factor*/
  short DCM;  /*decimation factor*/
  short Ford; /*fiter order or 0 for FSK*/
  card32 CPS; /*carrier phase step*/
  card32 CPS1;/*carrier2 phase step*/ 
} x_std_descr;

static const x_std_descr x_data[18]= {
/* ICM   DCM   Ford      CPS          CPS1*/
  {0,    0,    0,        0,           0           }, /*x_nil*/
  {8000, 75*4, 0,        Ps_0450_8000,Ps_0390_8000}, /*x_v23_75*/
  {8000, 300,  0,        Ps_1180_8000,Ps_0980_8000}, /*x_v21L*/
  {8000, 300,  0,        Ps_1850_8000,Ps_1650_8000}, /*x_v21H*/
  {8000, 600,  0,        Ps_1700_8000,Ps_1300_8000}, /*x_v23_600*/
  {8000, 1200, 0,        Ps_2100_8000,Ps_1300_8000}, /*x_v23_1200*/
  {40,   3,    sth_600,  Ps_1200_600, 0           }, /*x_v22_1200*/
  {40,   3,    sth_600,  Ps_2400_600, Ps_1800_8000}, /*x_v22_2400*/
  {40,   3,    sth_601,  Ps_1200_600, 0           }, /*x_v34_1200*/
  {40,   3,    sth_601,  Ps_2400_600, Ps_1800_8000}, /*x_v34_2400*/
  {10,   3,    sth_2400, Ps_1600_2400,0           }, /*x_2400_1600*/
  {10,   3,    sth_2400, Ps_1700_2400,0           }, /*x_2400_1700*/
  {10,   3,    sth_2400, Ps_1800_2400,0           }, /*x_2400_1800*/
  { 8,   3,    sth_3000, Ps_1800_3000,0           }, /*x_3000_1800*/
  { 8,   3,    sth_3000, Ps_2000_3000,0           }, /*x_3000_2000*/
  { 5,   2,    sth_3200, Ps_1829_3200,0           }, /*x_3200_1829*/
  { 5,   2,    sth_3200, Ps_1920_3200,0           }, /*x_3200_1910*/
  { 7,   3,    sth_3429, Ps_1959_3429,0           }  /*x_3429_19159*/
};

/*Notes.
 1. Each v23/75 bit must be modulted 4 times.
*/

#ifndef _NoPack_
#pragma pack(pop)
#endif

#if (USE_INT)

static void __fastcall vxx_tx_Initi(VxxTxChan TxChan, int Baud_Rate, int Carrier_Freq, int Gt_Freq, int prefilterN) {
 x_std_type xstd;
  xstd= x_nil; Tx_Car_Step1= 0u;
  if ((Carrier_Freq)||(prefilterN)) xstd= x_nil;

#if (_v23_)
  if (Baud_Rate==75) { /*v23/75*/
    xstd= x_v23_75;
  }/*if*/
#endif

#if (_v21_|_v8_)
  if (Baud_Rate==300) {  /*v21*/
    if (Carrier_Freq==1080) xstd= x_v21L; else xstd= x_v21H;
  }/*if*/
#endif

#if (_v22_|_v34_|_v34h_)
  if (Baud_Rate==600) { /*(8000/600)= (40/3)*/
    if (Carrier_Freq==1200) {
      xstd= x_v22_1200; Tx_h1i= hi2_600_1200; Tx_h2i= hi1_600_1200;
    }else { /*2400*/ 
      xstd= x_v22_2400; Tx_h1i= hi2_600_2400; Tx_h2i= hi1_600_2400;
    }/*if*/
  }/*if*/
#endif

#if (_v34_|_v34h_)
  if (Baud_Rate==601) { /*(8000/600)= (40/3) (special for phase inversions)*/
    if (Carrier_Freq==1200)   {
      xstd= x_v34_1200; Tx_h1i= hi2_601_1200; Tx_h2i= hi1_601_1200;
    }else {/*2400*/
      xstd= x_v34_2400; Tx_h1i= hi2_601_2400; Tx_h2i= hi1_601_2400;
    }/*if*/
  }/*if*/
#endif

#if (_v23_)
  if (Baud_Rate==623) { /*v23/600*/
    xstd= x_v23_600;
  }/*if*/
#endif

#if (_v23_)
  if (Baud_Rate==1223) { /*v23/1200*/
    xstd= x_v23_1200;
  }/*if*/
#endif

#if (_v32_|_v34_|_v34h_)
  if (Baud_Rate==2400) { /*v32,v34*/
    Tx_h1i= hi_1_2400[prefilterN]; Tx_h2i= hi_0_2400[prefilterN];
    if      (Carrier_Freq==1600) { xstd= x_2400_1600; }
    else if (Carrier_Freq==1700) { xstd= x_2400_1700; }
    else                         { xstd= x_2400_1800; }
  }/*if*/
#endif

#if (_v34_|_v34h_)
  if (Baud_Rate==3000) { /*v34*/
    Tx_h1i= hi_1_3000[prefilterN]; Tx_h2i= hi_0_3000[prefilterN];
    if (Carrier_Freq==1800) xstd= x_3000_1800;
    else                    xstd= x_3000_2000;
  }/*if*/
#endif

#if (_v34_|_v34h_)
  if (Baud_Rate==3200) { /*v34*/
    Tx_h1i= hi_1_3200[prefilterN]; Tx_h2i= hi_0_3200[prefilterN];
    if (Carrier_Freq==1829) xstd= x_3200_1829;
    else                    xstd= x_3200_1920;
  }/*if*/
#endif

#if (_v34_|_v34h_)
  if (Baud_Rate==3429) { /*v34*/
    Tx_h1i= hi_1_3429[prefilterN]; Tx_h2i= hi_0_3429[prefilterN];
    xstd= x_3429_1959;
  }/*if*/
#endif

  Tx_Int_Factor= (int)x_data[xstd].ICM; /*interpolation factor*/
  Tx_Dc= (int)x_data[xstd].DCM;         /*decimation factor*/
  Tx_Fir_Order= (int)x_data[xstd].Ford; /*filter order*/
#ifdef _AssignTxPairEntryPoint
  _AssignTxPairEntryPoint;
#endif
  Tx_Car_Step=  x_data[xstd].CPS;       /*carrier step*/
  Tx_Car_Step1= x_data[xstd].CPS1;      /*carrier step*/
  if ((xstd==x_v22_1200)||(xstd==x_v22_2400)) {
    /*Tx_Car_Step1 defines guard tone frequency*/ Tx_Car_Step1= 0;
    if      (Gt_Freq== 550) Tx_Car_Step1= Ps_0550_8000;
    else if (Gt_Freq==1800) Tx_Car_Step1= Ps_1800_8000;
  }/*if*/
}/*vxx_tx_Initi*/
#endif


void __fastcall vxx_tx_Init(VxxTxChan TxChan, int Baud_Rate, int Carrier_Freq, int Gt_Freq, int prefilterN) {
  vxx_tx_Initi(TxChan,Baud_Rate,Carrier_Freq,Gt_Freq,prefilterN);
}/*vxx_tx_Init*/
