/************************************************/
/*                  MetaModem                   */
/*    Copyright 1997-1999 MetaSoft, Co. Ltd.    */
/*             All rights reserved              */
/*                                              */
/* File: EC.h                                   */
/* Protocol: v32,v32bis,v34,v90                 */
/* Author: Vladimir Mints                       */
/* Comment: passband echo canceller             */
/*                                              */
/************************************************/

#ifndef __EC__
#define __EC__

#include "vxx_targ.h"
#include "vxx_type.h"

#ifndef _NoPack_
#pragma pack(push,8)
#endif

                                /*EcFirSize must be n*4*/                                
                                /*EcTdlSize must be >= EcFirSize*/
#define EcFirSize           64  /*filter order*/
#define EcTdlSize          128  /*filter TDL size*/
#define EcTdlPower2          7  /*same as power of 2*/
#define EcTdlSizeMask      255  /*EcTdlSize*2-1*/
#define EcFirSizeLen4       16  /*EcFirSize>>2*/  

typedef struct {
  int      _EciNrm;             /*normalization coefficient*/
  int      _EciTxShift;         /*tx signal normalization shift*/
  int      _EciRxShift;         /*rx signal normalization shift*/
  int      _EciRxAdd;           /*rx signal normalization add*/
  int32    _EciRxDc;            /*DC estimation*/
  int16 const *_iXlaw;          /*a/u laws*/
  int16    _EciTdl[EcTdlSize*2];/*TDL*/
  int16    _Ecih16[EcFirSize];  /*16-bit FIR coefficients*/
  int32    _Ecih32[EcFirSize];  /*32-bit FIR coefficients*/
  int32    _Ecis[EcFirSize];    /*cumulated errors*/
} EcInt;

typedef struct {
  card32   _EcTxSamNum;         /*Tx absolute sample number*/
  card32   _EcRxSamNum;         /*Rx absolute sample number*/
  card32   _EcTxMark;           /*mark in output*/
  card32   _EcRxMark1;          /*mark in input*/
  card32   _EcRxMark2;          /*mark in input*/
  int      _EcTxInd;            /*input index*/
  int      _EcRxInd;            /*output index*/
  int      _EcTdlInd;           /*index in small TDL*/
  int      _EcTapToTrain;       /*current tap to be adapted*/
  unsigned _EcAvCnt;            /*averaging counter*/
  int      _EcMode;             /*mode*/
  int      _EcTrainEnabled;     /*train enable flag*/
  int      _EcOutAmpl;          /*out amplitude estimation*/
  union {
#if (USE_INT)
    EcInt   Eci;
#endif
  } _Ecx;                       /*CPU dependent parts of EC*/
#if (_DAA16_)
  short _EcBuf[MaxEcDelay];        /*16-bit bulk delay*/
#else
  unsigned char _EcBuf[MaxEcDelay];/*Xlaw bulk delay*/
#endif
} EcDescr, *EcChan;

void __fastcall EcInit(EcChan Ec, int A_not_U_law, int TxAmplitude);
/*init all internal structures (EcTxSamNum= EcRxSamNum= 0u;), invoked once per connection*/

void __fastcall EcReset(EcChan Ec);
/*reset echo canceller (for example during retrain)*/

void __fastcall EcSetNrm(EcChan Ec, int TxAmplitude);
/*invoked if output power differ from defined in the EcInit*/

void __fastcall EcLoadTxBlock(EcChan Ec, unsigned char *block, int size);
/*store block of output samples (ExTxSamNum+= size;)*/

void __fastcall EcSetTxMark(EcChan Ec, card32 AbsSamNum);
/*if (EcTxSamNum==AbsSamNum) { start sample of training process }*/

void __fastcall EcSetRxFastTrainMark(EcChan Ec, card32 AbsSamNum);
/*if (EcRxSamNum==AbsSamNum) { begin to train }*/

void __fastcall EcSetRxSlowTrainMark(EcChan Ec, card32 AbsSamNum);
/*if (EcRxSamNum==AbsSamNum) { switch to slow train }*/

void __fastcall EcSwitchSlowTrain(EcChan Ec, int On_not_Off);
/*on/off trainig*/

/*subtract echo from block*/
extern void (__fastcall *EcLoadRxBlock)(EcChan Ec, short *block, int size);

int  __fastcall EcGetCenter(EcChan Ec);
/*returns number of central coefficient*/

int  __fastcall EcGetCenterValue(EcChan Ec);
/*returns value of central coefficient*/

#ifndef _NoPack_
#pragma pack(pop)
#endif

#endif
