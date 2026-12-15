/************************************************/
/*                  MetaModem                   */
/*    Copyright 1997-1999 MetaSoft, Co. Ltd.    */
/*             All rights reserved              */
/*                                              */
/* File: vxx_rx.h                               */
/* Protocol: v21,v27ter,v29,v17,v33,v8          */
/* Protocol: v23,v22,v22bis,v32,v32bis,v34,v90  */
/* Author: Vladimir Mints                       */
/* Comment: set of QAM/DPSK/FSK demodulators    */
/*    (integer version only)                    */
/************************************************/

#ifndef __vxx_rx__
#define __vxx_rx__

#include "vxx_type.h"
#include "dftpc.h"
#include "tracer.h"

#if (_v34_|_v34h_|_v90d_)
/*v34 receiver has largest equalizer order*/
#define RxSplTdlSize     128  /*input filter TDL size*/
#define RxSplTdlPower2     7  /*log2(RxSplTdlSize)*/
#define RxSplTdlSizeMask 255  /*RxSplTdlSize+RxSplTdlSize-1*/
#else
#define RxSplTdlSize      64  /*input filter TDL size*/
#define RxSplTdlPower2     6  /*log2(RxSplTdlSize)*/
#define RxSplTdlSizeMask 127  /*RxSplTdlSize+RxSplTdlSize-1*/
#endif

#define RxIntTdlSize      16  /*interpolator TDL size*/
#define RxIntTdlPower2     4  /*log2(RxIntTdlSize)*/
#define RxIntTdlSizeMask  31  /*RxIntTdlSize+RxIntTdlSize-1*/

     /*** Vxx_rx data structures ***/

#ifndef _NoPack_
#pragma pack(push,8)
#endif

typedef struct { /*int implementation data*/
  /*interpolator*/
  int16 _Int_TDL_int[RxIntTdlSize*2]; /*interpolator TDL*/
  int16 const *_Int_h_int;            /*interpolator LPF*/
  /*AGC*/
  int   _Scalei;          /*grid scale factor*/
  int   _Gaini_Scale;     /*AGC normalization*/
  int   _Gaini_Update;    /*gain update factor*/
  int   _Gaini_Norm;      /*gain normalization*/
  int32 _Gaini;           /*AGC gain*/
  int32 _Gaini_S;         /*stable AGC gain*/
  int32 _Gaini_Up;        /*gain upper limit*/
  int32 _Gaini_Down;      /*gain down limit*/
  int32 _Gaini_Limit;     /*gain growth limit*/
  /*timing recovery*/
  int  _Asi,_Aci,_A40i;  /*bandwidth*/
  int  _Cli, _m1li, _m2li, _m3li, _m4li; /*lower BPF*/
  int  _Chi, _m1hi, _m2hi, _m3hi, _m4hi; /*higher BPF*/
  int  _Cci, _m1ci, _m2ci, _m3ci, _m4ci; /*timing tone BPF*/
  /*nonlinear decoder*/
#if (_v34_|_v34h_|_v90d_)
  int32 _InvEmeani;          /*inverse mean power*/
#endif
  /*phase splitter*/
  int16 _chi16[RxSplTdlSize]; /*current phase splitter (16-bit)*/
  int16 _shi16[RxSplTdlSize];
  int32 _chi32[RxSplTdlSize]; /*current phase splitter (32-bit)*/
  int32 _shi32[RxSplTdlSize];
  int   _EQU_mi_Normal;      /*normalized equalization coefficient*/
  int   _EQU_mi;             /*currenr equalization coefficient*/ 
  /*phase splitter 2*/
#if (_v32_)
  int16 const *_chi1, *_shi1;/*pointers to constant coefficient filters*/
#endif
#if (_v22_|_v34_|_v34h_|_v90d_)
  /*symbol rate equalizer (v22/v22bis) or noise whitening filter (v34)*/
  int16 _Cri16[5], _Cii16[5];/*real/imaginary coefficients (16-bits)*/
  int16 _Yri[5],   _Yii[5];  /*real/imaginary TDL*/
  int32 _Cri32[5], _Cii32[5];/*real/imaginary coefficients (32-bits)*/
#endif
} VxxRxInt;

typedef struct TagVxxRx { /*rx variables*/
  /*implementation dependend entry point*/
  int (__fastcall *_Demodulate)(struct TagVxxRx*,short*,int,int*);
  /*status*/
  card32    _RxSamNum;     /*sample number*/
  unsigned  _RxBlockOffset;/*offset within block*/
  int       _Rx_Status;    /*status bits*/
  unsigned  _EF;           /*enable flags*/
  unsigned  _mode;         /*mode flags*/
  unsigned  _SymCnt;       /*symbol counter*/
  int       _GoodCnt;      /*lockup debouncing counter*/
  /*interpolator*/
#ifdef _IntEntryPoint
  _IntEntryPoint;
#endif
  int       _Int_Order;    /*interpolator order*/
  int32     _Int_Phase;    /*interpolation phase*/
  int32     _Icm;          /*interpolation factor*/
  int32     _Dcm;          /*decimation factor*/
  int       _Int_Di;       /*interpolator dest index*/
  int       _Cnt3;         /*mod Mod (Fsam/Fsym) counter*/
  int       _Mod3;         /*Fsam/Fsym*/
  int       _Pr_Sam;       /*previous sample (for input prefilter)*/
  int       _Pre_K;        /*input prefilter coefficient*/
  /*timing recovery*/
  int       _BECM_delay;   /*timing tone delay*/
  int       _TimPhaseErr;  /*timing tone value*/
  int       _TK1, _TK2;    /*timing recovery DPLL*/
  int32     _Tsum;
  /*carrier DPLL*/
  int32     _Dp2,_Dp2S,_Dp1L; /*carrier phase DPLL variables*/
  /*phase splitter*/
  int       _Spl_Order;    /*filter order*/
  int       _Spl_Di;       /*index in TDL*/
  card32    _Carrier;      /*carrier phase*/
  card32    _Car_Step;     /*carrier phase increment for 1/(Fsam/Fsym) symbol*/
  int       _Tap_To_Adapt; /*number of tap to be equalized*/
  /*slicer*/
  int       _Re, _Im;      /*received point*/
  int       _Dp_Re, _Dp_Im;/*sliced Re,Im*/
  int       _Odd_Re, _Odd_Im;/*coordinates in odd grid*/
  unsigned  _MeanAmpl;     /*mean value of input signal*/
  unsigned  _MeanErr;      /*smoothed error*/
  unsigned  _MeanErr1;     /*smoothed error*/
  int       _MaxErr;       /*max allowed deviation*/
  int       _Max_Re, _Max_Im; /*slicing limit*/
  int       _Pr_Re, _Pr_Im;/*previous version of Re, Im*/
  int       _Old_Re,_Old_Im;/*previous previous version of Re, Im*/
  /*data processing*/
  int  (__fastcall *_Acceptor)(struct TagVxxRx*); /*pointer to current data acceptor*/
  void     *_AcceptorChan; /*acceptor channel*/
  /*implementation specific (integer only)*/
  union {
#if (USE_INT)
    VxxRxInt   VxxRxi;
#endif
  } _VxxRxData;

  /*DFT*/
  DftpcProperties _dftc;  /*DFT channel descriptor*/
  /*FSK*/
  int16     _Spl_TDL_fsk[RxSplTdlSize*2]; /*TDL for FSK*/
  int16 const *_fsk_h1;   /*h1 for FSK standards*/
  int16 const *_fsk_h2;   /*h2 for FSK standards*/
  int       _fsk_bit;     /*rezult of FSK demodulation (0,1,-1)*/
  unsigned  _fsk_debounce;/*debouncing*/
#if (_v22_|_v32_)
  /*2-nd phase splitter*/
  card32    _Carrier1;    /*carrier phase for 2-nd phase splitter*/
  card32    _Car_Step1;   /*carrier phase increment for 2-nd phase splitter*/
  int       _Ch2_Re;      /*2-nd splitter received point (real)*/
  int       _Ch2_Im;      /*2-nd splitter received point (imag)*/ 
  int       _Pr_Ch2_Re;   /*previous version of Ch2_Re*/ 
  int       _Pr_Ch2_Im;   /*previous version of Ch2_Im*/ 
#endif
  /*tracer data*/
  int      _RxTraceChan;  /*channel to trace*/
  ScrTraceData            /*screen tracer data (if enabled)*/
} VxxRxDescr, *VxxRxChan;

typedef int  (__fastcall *AcceptorType)(VxxRxChan RxChan);
/*acceptor must perform slicer functions and return
  Dp_Re, Dp_Im - sliced coorinates
  Dp_Dv        - inverse magnitude (for phase DPLL)
  Dp_Dg        - inverse amplitude (for AGC)
*/

             /*** Vxx_rx interface ***/

void __fastcall vxx_rx_Reset(VxxRxChan RxChan, int TraceChan);
/*reset all internal structures*/

void __fastcall vxx_rx_Init(VxxRxChan RxChan,      
                            int Baud_Rate,        /*2400,3000,...*/
                            int Carrier_Freq,     /*1600,1700,...*/
                            int InpFilter_K,      /*input prefilter*/
                            int spec_operations); 
#define vxx_rx_spec_ResetEqualizer      0x1
#define vxx_rx_spec_SymbolRateEqualizer 0x2
/*init to signal parameters and special operations defined by vxx_rx_spec_... flags*/


#if (_v32_)
void __fastcall vxx_rx_InitSecondPhSplitter(VxxRxChan RxChan, int Baud_Rate, int Carrier_Freq);
/*init 2-nd phase splitter
  notes: 1) Baud_Rate must be the same as main channel's baud rate 
         2) this function must be called after vxx_rx_Init call
 */
#endif

int __fastcall vxx_rx_Demodulate(VxxRxChan RxChan, short *Data, int Length, int *Handled);
/*demodulate block of data as QAM/DPSK signal*/

int __fastcall vxx_fsk_Demodulate(VxxRxChan RxChan, short *Data, int Length, int *Handled);
/*demodulate block of data as FSK signal*/

void __fastcall vxx_rx_NewEF(VxxRxChan RxChan, unsigned OnFlags, unsigned OffFlags);

#define EFon(on) EF|= (on)
#define EFoff(off) EF&= ~(off)
#define NewEF(on,off) EFon(on); EFoff(off)

#define vxx_EF_DataMode            0x0001u
#define vxx_EF_EnableAgc           0x0002u
#define vxx_EF_EnableBecmDPLL      0x0004u
#define vxx_EF_EnablePhaseDPLL     0x0008u
#define vxx_EF_EnableEqualize      0x0010u
#define vxx_EF_EnableFullEqualize  0x0020u
#define vxx_EF_LockupHint          0x0040u
#define vxx_EF_EnableV34Nonlinear  0x0080u
#define vxx_EF_EnableDft           0x0100u
#define vxx_EF_EnableDft15         0x0200u
#define vxx_EF_FastErrorLimit      0x0400u
#define vxx_EF_SymbolRateEqualizer 0x0800u
#define vxx_EF_Enable_Precode      0x1000u
#define vxx_EF_Enable_NWF          0x2000u
#define vxx_EF_Enable_NWF_Train    0x4000u
#define vxx_EF_SecondPhaseSplitter 0x8000u


void __fastcall vxx_rx_SetTimingRecovery(VxxRxChan RxChan, int As_mul, int Ac_mul, int K1, int K2, int reset);
/*set timing recovery parameters:
  As_mul- Fc+-Fs/2 filter bandwidth multiplier (x1 - 40Hz bandwidth)
  Ac_mul- Fs filter bandwidth multiplier (x1 - 40Hz bandwidth)
  K1,K2 - timing DPLL coefficients
  reset - reset or save current timing recovery state (filters and DPLL)
 */

void __fastcall vxx_rx_SetSlowAgc(VxxRxChan RxChan, int Slow_not_Fast);
/*set slow AGC*/
 
void __fastcall vxx_rx_ToDataMode(VxxRxChan RxChan);
/*end of handshaking*/

void __fastcall vxx_rx_SetAcceptor(VxxRxChan RxChan, AcceptorType Acc, void *AccChan);
/*set new received data acceptor*/

void __fastcall vxx_rx_SetScaling(VxxRxChan RxChan,
                                  int       GridMeanAmpl,
                                  int       EquTrainFactor,
                                  int       EquNormFactor,
                                  int       PointDist,
                                  int32     Emean);
/*set grid dependend values, must be invoked only AFTER vxx_rx_Init
  GridMeanAmpl   - average grid amplitude mult by 256 (GridUnit)
  EquTrainFactor - additional coefficient (mult by 1024) to obtain equlaizer
                   initial trainig coefficient
  EquNormFactor  - additional coefficient (mult by 1024) to obtain equlaizer
                   work trainig coefficient
  PointDist      - distance between nearest points (mult by GridUnit)
  Emean          - mean power for nonlinear decoder
                   Emean=0 - disable nonlinear decoding
*/

void __fastcall vxx_rx_CorrectGain(VxxRxChan RxChan, int Desirable, int Real);
/*Desirable - desirable amplitude; Real - real amplitude*/

void __fastcall vxx_rx_SaveFIR(VxxRxChan RxChan, void *ReFIR, void *ImFIR, int *FIRsize);
/*save input FIR (2xFIRsize of short)*/

void __fastcall vxx_rx_SetFIR(VxxRxChan RxChan, void *ReFIR, void *ImFIR, int FIRsize);
/*set input FIR*/

void __fastcall vxx_rx_ResetPrecoderCoefficients(VxxRxChan RxChan);
/*set precoder to 0*/

#if ((_v34_|_v34h_|_v90d_)&USE_v34_PRECODER)
/*v34 precoder service*/

void __fastcall vxx_rx_GetPrecoderCoefficients(VxxRxChan RxChan, short *reim);
/*read 6 precoder coefficients (re1,im1,re2,im2,re3,im3)*/

void __fastcall vxx_rx_SetPrecoderCoefficients(VxxRxChan RxChan, short *reim);
/*set 6 precoder coefficients (re1,im1,re2,im2,re3,im3)*/

#endif

#ifndef _NoPack_
#pragma pack(pop)
#endif

#endif
