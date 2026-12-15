/************************************************/
/*                  MetaModem                   */
/*    Copyright 1997-1999 MetaSoft, Co. Ltd.    */
/*             All rights reserved              */
/*                                              */
/* File: vxx_tx.h                               */
/* Protocol:v8,v21,v23,v22bis,v32bis,v34,v90    */
/* Author: Vladimir Mints, Andrew Zinchenko     */
/* Comment: set QAM/DPSK/FSK modulators         */
/*                                              */
/************************************************/

#ifndef __VXX_TX__
#define __VXX_TX__

#include "vxx_type.h"
#include "tracer.h"

#define TxTdlSize     16  /*power of 2 >= max tx filter order*/
#define TxTdlSizeMask 63  /*TxTdlSizeMask<<1-1*/
#define TxTdlPower2    5  /*(1<<TxTdlPower2)==TxTdlSize*/

#ifndef _NoPack_
#pragma pack(push,8)
#endif

typedef struct { /*int implementation data*/
  int    _Nrmi;          /*norm. multiplier*/
  int    _InvEmeani;     /*inverse Emean*/
  int16 const *_Tx_h1i;  /*h1 filter*/
  int16 const *_Tx_h2i;  /*h2 filter*/
  int16  _Tx_Re_TDLi[TxTdlSize*2];/*TDL for Re*/
  int16  _Tx_Im_TDLi[TxTdlSize*2];/*TDL for Re*/
} VxxTxInt;

typedef union {
#if (USE_FLOAT)
  VxxTxFloat VxxTxf;
#endif
#if (USE_INT)
  VxxTxInt   VxxTxi;
#endif
#if (USE_MMX)
  VxxTxMmx   VxxTxx;
#endif
} VxxTxIntFloat;

typedef struct TagVxxTx { /*tx variables*/
  card32   _TxSamNum;     /*Tx absolute sample number*/
  int      _Tx_Fir_Order; /*order of the output filter*/ 
  int      _Tx_Int_Factor;/*interpolation factor*/
  int      _Tx_Di;        /*index in Tx_TDL*/
  int      _Tx_Ic;        /*interpolation counter*/
  int      _Tx_Dc;        /*decimation counter*/
  card32   _Tx_Carrier;   /*carrier phase*/
  card32   _Gt_Carrier;   /*guard tone phase*/
  card32   _Tx_Car_Step;  /*carrier phase step0*/
  card32   _Tx_Car_Step1; /*carrier phase step1*/
  int      _TxInp, _TxOut;
#ifdef _TxPairEntryPoint
  _TxPairEntryPoint;
#endif
#ifdef _SpcCfg00_
  short    _OutBuf[RD_MAX_FIFO_SIZE]; /*output buffer*/
#else
  short    _OutBuf[_MdmBlockSize]; /*output buffer*/
#endif
  VxxTxIntFloat _VxxTxData;
  int      _TxTraceChan;  /*channel to trace*/
  ScrTraceData            /*screen tracer data (if enabled)*/
} VxxTxDescr, *VxxTxChan;


void __fastcall vxx_tx_Reset(VxxTxChan TxChan, int TraceChan);
/*reset all internal counters, set trace channel*/

void __fastcall vxx_tx_Init(VxxTxChan TxChan, int Baud_Rate, int Carrier_Freq, int GuardTone, int PrefilterIndex);
/*select filters, interpolation/decimation*/

void __fastcall vxx_tx_ResetTdl(VxxTxChan TxChan);
/*reset (to 0) output filters TDLs (standard transition through pause)*/

void __fastcall vxx_tx_SetPowerNorm1(VxxTxChan TxChan, int k_mult_by_256, card32 Emean);
/*select power normalization multiplier and mean power.
  k_mult_by_256 - Re_Im= Re_Im*k_mult_by_256/256;
  Emean         - mean source power for nonlinear encoder.
                  Emean=0 - disable nonlinear encoding.
*/

void __fastcall vxx_tx_SetPowerNorm2(VxxTxChan TxChan, int MeanAmpl8, card32 Emean);
/*same as vxx_tx_SetPowerNorm1 but scaling is calculated automatically
  based on average input amplitude (mult by 8) - MeanAmpl8
*/

extern int (__fastcall *vxx_tx_Modulate)(VxxTxChan TxChan,
                                         short *TxReIm, int SrcSize,  /*source*/
                                         short *DstBuf, int DstSize); /*destination*/
/*modulate set of symbols, returns number of output samples placed into DstBuf*/

int __fastcall vxx_fsk_Modulate(VxxTxChan TxChan,
                                unsigned BitString,          /*source*/
                                short *DstBuf, int DstSize); /*destination*/
/*modulate set of bits, returns number of output samples placed into DstBuf*/

int __fastcall vxx_sine_Modulate(VxxTxChan TxChan,
                                 int number, card32 Step32,   /*source*/
                                 short *DstBuf, int DstSize); /*destination*/
/*modulate sine wave or (zero), returns number of output samples placed into DstBuf*/

int __fastcall vxx_ANSam_Modulate(VxxTxChan TxChan,
                                  int number,                  /*source*/
                                  short *DstBuf, int DstSize); /*destination*/
/*modulate ANSam signal, returns number of output samples placed into DstBuf*/

int __fastcall vxx_copy_Modulate(VxxTxChan TxChan,
                                 short *SrcBuf, int SrcSize,
                                 short *DstBuf, int DstSize);
/*copy SrcSize samples*/

#ifndef _NoPack_
#pragma pack(pop)
#endif

#endif
