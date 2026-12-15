/************************************************/
/*                  MetaModem                   */
/*    Copyright 1997-1999 MetaSoft, Co. Ltd.    */
/*             All rights reserved              */
/*                                              */
/* File: EC.c                                   */
/* Protocol: v34,v32,v32bis,v90                 */
/* Author: Vladimir Mints                       */
/* Comment: passband echo canceller             */
/*                                              */
/************************************************/

#include "vxx_targ.h"
#include "vxx_type.h"
#include "alaw.h"
#include "cpu_spec.h"
#include "ec.h"

_EcDpInit

#define DelayLim   (MaxEcDelay-1)
#define TdlLim     (EcTdlSize-1)
#define AvPeriod   (unsigned)((unsigned)EcFirSize*512u)
#define AvPow2     9
#define EcFirLim   (EcFirSize-1)

#define Shift               4    /*input value shift size*/
#define RndAdd              8    /*input value rounding*/

#define TxSamNum      Ec->_EcTxSamNum
#define RxSamNum      Ec->_EcRxSamNum
#define TxMark        Ec->_EcTxMark
#define RxMark1       Ec->_EcRxMark1
#define RxMark2       Ec->_EcRxMark2
#define TxInd         Ec->_EcTxInd
#define RxInd         Ec->_EcRxInd
#define TdlInd        Ec->_EcTdlInd
#define TapToAdapt    Ec->_EcTapToTrain
#define AvCnt         Ec->_EcAvCnt
#define Mode          Ec->_EcMode
#define EcOutAmpl     Ec->_EcOutAmpl
#define Buf           Ec->_EcBuf
#define TrainEnabled  Ec->_EcTrainEnabled

#define iNrm          Ec->_Ecx.Eci._EciNrm
#define iXlaw         Ec->_Ecx.Eci._iXlaw
#define ih16          Ec->_Ecx.Eci._Ecih16
#define ih32          Ec->_Ecx.Eci._Ecih32
#define is            Ec->_Ecx.Eci._Ecis
#define iTdl          Ec->_Ecx.Eci._EciTdl
#define iTxShift      Ec->_Ecx.Eci._EciTxShift
#define iRxShift      Ec->_Ecx.Eci._EciRxShift
#define iRxAdd        Ec->_Ecx.Eci._EciRxAdd
#define iRxDc         Ec->_Ecx.Eci._EciRxDc

/*remove DC from block of samples*/
static void __fastcall DelDC(short *Data, int size, int32 *DC) {
 int x; int32 dc;
  dc= *DC;
  while (--size>=0) {
    x= (int)(*Data);
    if (dc>=0) {
      dc= dc- (dc>>14) + (int32)x;
      x-= (int)((dc+8191)>>14);
    }else {
      dc= dc + ((-dc)>>14) + (int32)x;
      x+= (int)((8191-dc)>>14);
    }/*if*/
    *Data++= (short)x;
  }/*while*/
  *DC= dc;
}/*DelDC*/

/*store block of output samples (ExTxSamNum+= size;)*/
void __fastcall EcLoadTxBlock(EcChan Ec, unsigned char *block, int size) {
 card32 sam_num, tx_mark; int tx_ind;
  sam_num= TxSamNum; tx_mark= TxMark; tx_ind= TxInd;
#if (_DAA16_)
  if (sam_num>tx_mark) {
    short *block16= (short*)block;
    while (--size>=0) { sam_num++;
      Buf[(tx_ind=(tx_ind+1)&DelayLim)]= *block16++;
    }/*while*/
  }else {
    short *block16= (short*)block;
    while (--size>=0) {
      if (++sam_num>=tx_mark) Buf[(tx_ind=(tx_ind+1)&DelayLim)]= *block16++;
      else block16++;
    }/*while*/
  }/*if*/
#else
  if (sam_num>tx_mark) {
    while (--size>=0) { sam_num++;
      Buf[(tx_ind=(tx_ind+1)&DelayLim)]= *block++;
    }/*while*/
  }else {
    while (--size>=0) {
      if (++sam_num>=tx_mark) Buf[(tx_ind=(tx_ind+1)&DelayLim)]= *block++;
      else block++;
    }/*while*/
  }/*if*/
#endif
  TxSamNum= sam_num; TxInd= tx_ind;
}/*EcLoadTxBlock*/

/*if (EcTxSamNum==AbsSamNum) { start sample of training process }*/
void __fastcall EcSetTxMark(EcChan Ec, card32 AbsSamNum) {
  TxMark= AbsSamNum;
}/*EcSetTxMark*/

/*if (EcRxSamNum==AbsSamNum) { begin to train }*/
void __fastcall EcSetRxFastTrainMark(EcChan Ec, card32 AbsSamNum) {
  RxMark1= AbsSamNum;
}/*EcSetRxFastTrainMark*/

/*on/off trainig*/
void __fastcall EcSwitchSlowTrain(EcChan Ec, int On_not_Off) {
  AvCnt= 0; TrainEnabled= On_not_Off;
  Fill32(is,EcFirSize,0); /*reset cumulated errors*/
}/*EcSwitchSlowTrain*/

/*if (EcRxSamNum==AbsSamNum) { switch to slow train }*/
void __fastcall EcSetRxSlowTrainMark(EcChan Ec, card32 AbsSamNum) {
  RxMark2= AbsSamNum;
}/*EcSetRxSlowTrainMark*/

static void __fastcall EcGetPosVal(EcChan Ec, int *Pos, int *Val) {
 int i= EcFirSize-1, m=0, v, max= 0;
  do {
    v= (int)ih16[i]; v= abs(v);
    if (v>=max) { max= v; m= i; }
  } while (--i>=0);
  *Pos= m; *Val= max;
}/*EcGetCenter*/

int __fastcall EcGetCenter(EcChan Ec) {
 int Pos,Val;
  EcGetPosVal(Ec,&Pos,&Val);
  return Pos;
}/*EcGetCenter*/

int __fastcall EcGetCenterValue(EcChan Ec) {
 int Pos,Val;
  EcGetPosVal(Ec,&Pos,&Val);
  return Val;
}/*EcGetCenterValue*/


#if (USE_INT)

/*subtract echo from block (integer-based implementation)*/
static void __fastcall SubtractInt(EcChan Ec, short *block, int size) {
 int tdl_ind, rx_ind, i, mode;
 int nrm, tx_shift, rx_shift, rx_add;
 card32 rx_sam_num;
 int16 e, *tdl, *h16;
 int32 v, *h32, *is32;

  /*remove DC level*/
#if (!_DAA16_)
  /*_DAA16_ mode has it's own DC remover, we must avoid interference*/
  DelDC(block,size,&iRxDc);
#endif
  /*local copy*/
  tdl_ind= TdlInd; rx_ind= RxInd;
  nrm= iNrm; mode= Mode; rx_sam_num= RxSamNum;
  tx_shift= iTxShift; rx_shift= iRxShift; rx_add= iRxAdd;

  while (size>0) {
    if (mode<0) {
      /*duplex operation mode (averaging)*/
      while (--size>=0) { rx_sam_num++;
        /*next output sample*/
        tdl_ind= (tdl_ind-1)&EcTdlSizeMask; i= (tdl_ind-EcTdlSize)&EcTdlSizeMask;
#if (_DAA16_)
        iTdl[tdl_ind]= iTdl[i]= (int16)(Buf[(rx_ind=(rx_ind+1)&DelayLim)])<<tx_shift;
#else
        iTdl[tdl_ind]= iTdl[i]= (int16)(iXlaw[Buf[(rx_ind=(rx_ind+1)&DelayLim)]]<<tx_shift);
#endif
        if (i<tdl_ind) tdl_ind= i;
        /*calculate echo estimation = error*/
        h16= ih16; tdl= &iTdl[tdl_ind]; i= EcFirSize; v= 0;
        int_convolve1_ec(v,tdl,h16,i) v= frac_rnd(v,14); /*v=(echo<<rx_shift)*/
        /*subtract echo from input sample*/
        v= ((int32)(*block)<<rx_shift)-v; /*v= (sample-echo)<<rx_shift)*/
        if (v<0) *block++= (short)( -(((int32)rx_add-v)>>rx_shift) );
        else     *block++= (short)(  (((int32)rx_add+v)>>rx_shift) );
        /*4 coefficients signed LMS adaptation (with averaging)*/
        if (TrainEnabled) {
          e= 0; if (v<0) e= -1; /*error sign*/
          i= TapToAdapt; tdl= &iTdl[tdl_ind+i];
          if ((e^(*tdl++))<0) is[i++]-= v; else is[i++]+= v;
          if ((e^(*tdl++))<0) is[i++]-= v; else is[i++]+= v;
          if ((e^(*tdl++))<0) is[i++]-= v; else is[i++]+= v;
          if ((e^(*tdl++))<0) is[i++]-= v; else is[i++]+= v;
          if (i>=EcFirSize) i= 0; TapToAdapt= i;
          AvCnt+= 4;
          if (AvCnt>=AvPeriod) { /*average period*/
            /*update all coefficients*/
            AvCnt= 0; h16= ih16; h32= ih32; is32= is; i= EcFirSize;
            do {
              v= *is32; *is32++= 0; v= frac_rnd(v,nrm); /*normalize sum*/
              v+= (*h32); *h32++= v;        /*update 32-bit coefficient*/
              *h16++= (int16)frac_rnd(v,16);/*update 16-bit coefficient*/
            } while (--i>0);
          }/*if*/
        }/*if*/
      }/*while*/
    }else if (mode>64) {
      /*pure echo signal (intensive train)*/
      while (--size>=0) { rx_sam_num++;
        /*next output sample*/
        tdl_ind= (tdl_ind-1)&EcTdlSizeMask; i= (tdl_ind-EcTdlSize)&EcTdlSizeMask;
#if (_DAA16_)
        iTdl[tdl_ind]= iTdl[i]= (int16)(Buf[(rx_ind=(rx_ind+1)&DelayLim)])<<tx_shift;
#else
        iTdl[tdl_ind]= iTdl[i]= (int16)(iXlaw[Buf[(rx_ind=(rx_ind+1)&DelayLim)]]<<tx_shift);
#endif
        if (i<tdl_ind) tdl_ind= i;
        /*convolution*/
        h16= ih16; tdl= &iTdl[tdl_ind]; v= 0; i= EcFirSize;
        int_convolve1_ec(v,tdl,h16,i) v= frac_rnd(v,14); /*v= echo estimation*/
        /*subtract echo to obtain error*/
        v= ((int32)(*block)<<rx_shift)-v; /*v=sample-echo=echo_canceller_error*/
        *block++= (short)(v>>(int32)rx_shift);
        /*error limit (for better stability)*/
        e= (int16)v; if (v>4000) e= 4000; else if (v< -4000) e= -4000;
        /*LMS adaptation*/
        h16= ih16; h32= ih32; tdl= &iTdl[tdl_ind]; i= EcFirSize;
        int_correlation2(tdl,h16,h32,(int)e,nrm,i)
        /*LMS adaptation step falling scheme*/
        if (((++mode)&2047)==0) nrm++;
        /*end of pure echo mode, go to duplex mode*/
        if (rx_sam_num>=RxMark2) {
          mode= -1; AvCnt= 0; TrainEnabled= 0;

          v= (int32)EcOutAmpl<<(int32)tx_shift;
          v= v*(int32)EcFirSize; nrm= 0;
          while (v>0) { v>>= 1; nrm++; }
          nrm+= AvPow2; /*averaging*/
          nrm+= 5;      /*LMS train factor= 1/32*/
          nrm-= 30;     /*normalize*/
          if (nrm<0) nrm= 0; else if (nrm>30) nrm= 30;

          break;
        }/*if*/
      }/*while*/
    }else if ((mode>0)&&(mode<=64)) {
      /*echo level estimation - to achive close to 1 equalizer gain  */
      /*we must scale input signal, scaling factor is calculated here*/
      while (--size>=0) { rx_sam_num++;
        i= (int)(*block++); is[0]+= (int32)abs(i);
#if (_DAA16_)
        e= (int16)Buf[(rx_ind=(rx_ind+1)&DelayLim)];
#else
        e= (int16)iXlaw[Buf[(rx_ind=(rx_ind+1)&DelayLim)]];
#endif
        iTdl[(tdl_ind=(tdl_ind-1)&EcTdlSizeMask)]= (int16)(e<<tx_shift);
        if (++mode>64) {
          /*average over 64 sample*/
          i= (int)((is[0]+(int32)32)>>(int32)6); i<<= 1; is[0]= 0;
          if (i) {
            rx_shift= 0; while (i<8192) { i= i+i; rx_shift++; }
            if (rx_shift) rx_add= (1<<(rx_shift-1))-1; else rx_add= 0;
          }else {
            RxMark1= 0u; RxMark1--; mode= 0;
          }/*if*/
          break;
        }/*if*/
      }/*while*/
    }else { /*idle mode, no any action wait for end of mode*/
      while (--size>=0) {   block++;
        if (++rx_sam_num>=RxMark1) {
          is[0]= 0; mode= 1; /*go to pure echo mode*/
          break;
        }/*if*/
      }/*while*/
    }/*if*/
  }/*while*/

  TdlInd= tdl_ind; RxInd= rx_ind;
  iNrm= nrm; Mode= mode; RxSamNum= rx_sam_num;
  iRxShift= rx_shift; iRxAdd= rx_add;

}/*SubtractInt*/
#endif

void (__fastcall *EcLoadRxBlock)(EcChan Ec, short *block, int size);

void __fastcall EcSetNrm(EcChan Ec, int TxAmpl) {
 int i;
 int32 v,x;
  i= EcOutAmpl= TxAmpl; /*selected tx amplitude*/
  iTxShift= 0; while (i<8192) { i= i+i; iTxShift++; }
  /*select LMS parameters*/
  i>>=2; v= (int32)i*(int32)i*(int32)EcFirSize;
  iNrm= 0; x=1; while (x<v) { x= x+x; iNrm++; } iNrm+= 4;
  iNrm-= 30; if (iNrm<0) iNrm= 0; else if (iNrm>30) iNrm= 30;
  iRxAdd= 0;
}/*EcSetNrm*/

/*reset echo canceller*/
void __fastcall EcReset(EcChan Ec) {
  RxInd= TxInd= 0u; Buf[0]= 0; TrainEnabled= 1;
  RxMark1= RxMark2= TxMark= 0xffffffffu; Mode= 0;

  Fill16(iTdl,EcTdlSize*2,0);
  Fill16(ih16,EcFirSize,0);
  Fill32(ih32,EcFirSize,0);
  Fill32(is,EcFirSize,0);

  EcSetNrm(Ec,EcOutAmpl);
}/*EcReset*/

/*init all internal structures (EcTxSamNum= EcRxSamNum= 0u;), invoked once per connection*/
void __fastcall EcInit(EcChan Ec, int A_not_U_law, int TxAmpl) {
  TxSamNum= RxSamNum= 0u; RxInd= TxInd= 0; Buf[0]= 0;
  RxMark1= RxMark2= TxMark= 0xffffffffu; Mode= 0; iRxDc= 0;
  TrainEnabled= 1; EcOutAmpl= TxAmpl;

  if (A_not_U_law) iXlaw= AlawValues; else iXlaw= MlawValues;
  EcLoadRxBlock= SubtractInt;

  EcReset(Ec);
}/*EcInit*/

