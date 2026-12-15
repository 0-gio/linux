/************************************************/
/*                  MetaModem                   */
/*    Copyright 1998,1999 MetaSoft, Co. Ltd.    */
/*             All rights reserved              */
/*                                              */
/* File: v34hd.c                                */
/* Protocol: v34 half-duplex                    */
/* Author: Andrew Zinchenko                     */
/* Comment: v34 half-duplex implementation      */
/************************************************/

#include "vxx_targ.h"
#include "v34hd.h"
#include "vxx_code.h"
#include "vxx_rxsc.h"
#include "hdlc_crc.h"
#include "l_analys.h"
#include "mtrace.h"
#include "tracer.h"


 /*bps limits for all baud rates (implementation restrictions)*/
#define baud_2400_limit bit_21600
#define baud_3000_limit bit_26400
#define baud_3200_limit bit_31200
#define baud_3429_limit bit_33600

#define MaxSndRcvBalance ((card32)(36u*8u))  /*desired reply delay*/


static char *zzzzzzzzzzzzzzz= "MetaModem Copyright(C) 1997-1999 Metasoft, Ltd. All rigths reserved";
static char *ZZZZZZZZZZZZZZZ;

      /***  DEFINITIONS  ***/

typedef unsigned short word; /*very popular type*/

/*FlagSet fields*/
#define TxTrain4          0x0001  /*use 4-points train else 16-points*/
#define TxNonlinear       0x0002  /*use nonlinear encoder else not*/
#define TxExpanded        0x0004  /*use expanded shaping else not*/
#define RxTrain4          0x0008  /*use 4-points train else 16-points*/
#define RxNonlinear       0x0010  /*use nonlinear decoder else not*/
#define RxExpanded        0x0020  /*use expanded shaping else not*/
#define TxTurnOff         0x0400  /*turn off transmition in progress*/
#define Bit28_Sent        0x0800

/*popular constants*/
#define zeroes_32  ((card32)0u)
#define ones_32    (~(card32)0u)

/*FlagSet operations*/
#define fon(x)   (FlagSet&(x))
#define foff(x)  (!(FlagSet&(x)))
#define fset(x)  FlagSet|= (x)
#define fclr(x)  FlagSet&= ~(x)

/*trace*/
#define TxtChanNum      v34Hx->_TxtTraceChan
#define ScrChanNum      TxtChanNum
/*general members*/
#define SourceSide      v34Hx->_SourceSide
#define CallSide        v34Hx->_CallSide
#define TxtTraceChan    v34Hx->_TxtTraceChan
#define FlagSet         v34Hx->_FlagSet
#define dBm             v34Hx->_dBm
#define dBm_Red         v34Hx->_dBm_Red
#define UpperId         v34Hx->_UpperId

/*transmitter*/
#define TxHsSeg         v34Hx->_TxHsSeg
#define User2CCh        v34Hx->_User2CCh
#define TxCChCarrFreq   v34Hx->_TxCChCarrFreq
#define TxCChBitRate    v34Hx->_TxCChBitRate
#define CChUserBitRate  v34Hx->_CChUserBitRate
#define TxGo            v34Hx->_TxGo
#define TRNSize         v34Hx->_TRNSize
#define GuardTone       v34Hx->_GuardTone
#define TxMPhBuff       v34Hx->_TxMPhBuff
#define TxMPhBuffPnt    v34Hx->_TxMPhBuffPnt
#define TxMPhSize       v34Hx->_TxMPhSize

#define vxxTx           v34Hx->_vxxTx
#define User2Line       v34Hx->_User2Line
#define TxHsCnt         v34Hx->_TxHsCnt
#define TxHsCnt1        v34Hx->_TxHsCnt1
#define TxCp            v34Hx->_TxCp
#define TxGoDelay       v34Hx->_TxGoDelay
#define Tx_Caps         v34Hx->_Tx_Caps
#define TxDataSize      v34Hx->_TxDataSize
#define TxDataInd       v34Hx->_TxDataInd
#define TxFrame         v34Hx->_TxFrame
#define v34Ex           v34Hx->_Ex._v34Ex
#define SndRcvBalance   v34Hx->_SndRcvBalance
#define TxBaudRate      v34Hx->_TxBaudRate
#define TxBitRate       v34Hx->_TxBitRate
#define TxBaudSec       v34Hx->_TxBaudSec
#define TxCarrierFreq   v34Hx->_TxCarrierFreq
#define TxScrm          v34Hx->_TxScrm
#define TxTrellis       v34Hx->_TxTrellis
#define TxRateMask      v34Hx->_TxRateMask
#define TxUserRateMask  v34Hx->_TxUserRateMask
#define TxUserBpsLimit  v34Hx->_TxUserBpsLimit
#define TxBitBuf        v34Hx->_TxBitBuf
#define TxBitLen        v34Hx->_TxBitLen
#define Txh1r           v34Hx->_Txh1r
#define Txh1i           v34Hx->_Txh1i
#define Txh2r           v34Hx->_Txh2r
#define Txh2i           v34Hx->_Txh2i
#define Txh3r           v34Hx->_Txh3r
#define Txh3i           v34Hx->_Txh3i

 /*receiver*/
#define RxHsSeg         v34Hx->_RxHsSeg
#define CChHsSeg        v34Hx->_CChHsSeg
#define CCh2User        v34Hx->_CCh2User
#define RxCChCarrFreq   v34Hx->_RxCChCarrFreq
#define RxCChBitRate    v34Hx->_RxCChBitRate
#define GoodEQ          v34Hx->_GoodEQ
#define GoodSymEQ       v34Hx->_GoodSymEQ
#define EQ_FIR_Re       v34Hx->_EQ_FIR_Re
#define EQ_FIR_Im       v34Hx->_EQ_FIR_Im
#define EQ_FIR_size     v34Hx->_EQ_FIR_size
#define SEQ_FIR_Re      v34Hx->_SEQ_FIR_Re
#define SEQ_FIR_Im      v34Hx->_SEQ_FIR_Im
#define SEQ_FIR_size    v34Hx->_SEQ_FIR_size
#define prcdr           v34Hx->_prcdr
#define MyMeanErr       v34Hx->_MyMeanErr
#define v34MeanAmpl     v34Hx->_v34MeanAmpl

#define vxxRx           v34Hx->_vxxRx
#define Line2User       v34Hx->_Line2User
#define RxHsCnt         v34Hx->_RxHsCnt
#define RxHsCnt2        v34Hx->_RxHsCnt2
#define RxHsCnt3        v34Hx->_RxHsCnt3
#define RxRaiseCnt      v34Hx->_RxRaiseCnt
#define RxHsAmpl        v34Hx->_RxHsAmpl
#define RxGainEstim     v34Hx->_RxGainEstim
#define RxCp            v34Hx->_RxCp
#define RxDpskSr        v34Hx->_RxDpskSr
#define RxDataSr        v34Hx->_RxDataSr
#define RxBitLen        v34Hx->_RxBitLen
#define Rx_Caps         v34Hx->_Rx_Caps
#define RxDataSize      v34Hx->_RxDataSize
#define RxDataInd       v34Hx->_RxDataInd
#define RxFrame         v34Hx->_RxFrame
#define RxRTD600        v34Hx->_RxRTD600
#define RxRTD3600       v34Hx->_RxRTD3600
#define RxRTD8000       v34Hx->_RxRTD8000
#define RxRTD           v34Hx->_RxRTD
#define RxRateMask      v34Hx->_RxRateMask
#define v34Dx           v34Hx->_Ex._v34Dx
#define TxRxBaudDiffs   v34Hx->_TxRxBaudDiffs
#define RxBaudRate      v34Hx->_RxBaudRate
#define RxBitRate       v34Hx->_RxBitRate
#define RxBestBitRate   v34Hx->_RxBestBitRate
#define RxBitRateLimit  v34Hx->_RxBitRateLimit
#define UserBitRateLimit v34Hx->_UserBitRateLimit
#define RxBaudSec       v34Hx->_RxBaudSec
#define RxCarrierFreq   v34Hx->_RxCarrierFreq
#define RxScrm          v34Hx->_RxScrm
#define Rs_Re           v34Hx->_Rs_Re
#define Rs_Im           v34Hx->_Rs_Im
#define Bind            v34Hx->_Bind
#define Btrc            v34Hx->_Btrc
#define RxTrellis       v34Hx->_RxTrellis
#define tsum            v34Hx->_tsum
#define Rx_b            v34Hx->_Rx_b

/*DFT service names*/
#define dftpc           RxChan->_dftc

/*vxxRx fields*/
#define EF              RxChan->_EF
#define ReVal           RxChan->_Re
#define ImVal           RxChan->_Im
#define Dp_Re           RxChan->_Dp_Re
#define Dp_Im           RxChan->_Dp_Im
#define Odd_Re          RxChan->_Odd_Re
#define Odd_Im          RxChan->_Odd_Im
#define Pr_Re           RxChan->_Pr_Re
#define Pr_Im           RxChan->_Pr_Im
#define Old_Re          RxChan->_Old_Re
#define Old_Im          RxChan->_Old_Im
#define Carrier         RxChan->_Carrier
#define MaxRe           RxChan->_Max_Re
#define MaxIm           RxChan->_Max_Im
#define MeanErr         RxChan->_MeanErr
#define RxSamNum        v34Hx->_vxxRx->_RxSamNum
#define RxBlockOffset   v34Hx->_vxxRx->_RxBlockOffset
#define MeanAmpl        RxChan->_MeanAmpl
#define Tsum            RxChan->_Tsum
#define TK1             RxChan->_TK1
#define TK2             RxChan->_TK2
#define Mod3            RxChan->_Mod3

/*vxxTx fields*/
#define TxSamNum        v34Hx->_vxxTx->_TxSamNum

/*most popular trace message*/
#define TxMes(txt) Mes1Num1D(txt,TxHsCnt)


	 /*** V34 HALF-DUPLEX TRANSMITTER. Constants. ***/
#define ALTlimit        (card32)900 /*<120T constraints*/
#define _LenTRN35ms     (3*29)      /*recommendation: not less then 2 sec (~57*35ms)*/
#define P4_MeanVal8     1448        /*4-point mean amplitude mult by 8*/
#define P16_MeanVal8    3238        /*16-points mean amplitude mult by 8*/
#define TxTrainAmpl     ((fon(TxTrain4)) ? P4_MeanVal8 : P16_MeanVal8)
#define TxCChDataAmpl   (TxCChBitRate ? P16_MeanVal8 : P4_MeanVal8)
static const int _35ms_2_xT[6]= {84,96,98,105,112,120};
static const int PPh_sequence[8]={0,0,3,0,0,2,3,2};  /*PPh in 90 roattion scale*/


	 /*** V34 HALF-DUPLEX RECEIVER. Constants. ***/

#define _600_div_3600   ((((card32)600u)*((card32)1024u))/((card32)3600u))
#define _8000_div_3600  ((((card32)8000u)*((card32)1024u))/((card32)3600u))
#define TP              (9*256)     /*train point 0 has coordinates TP:TP (4P-trn) or
				      train point 3 has coordinates -TP:-TP (16P-trn)*/
#define TP16            (3*256)     /*trn pnt 0 has coordinates TP16:TP16 in 16P-trn case*/
#define TrnPointDist    ((fon(RxTrain4))? TP:TP16)
#define TPam            3258        /*TP*sqrt(2)*/
#define TP16am          2428        /*TPam*sqrt(MPow16/MPow4)=TPam*sqrt(90/162), use for
				      4P-constellation=>16P-constellation switch scaling*/
#define Train_Ampl      ((fon(RxTrain4))? TPam:TP16am)
#define ErrNorm4P       (1024/9)    /*4P TRN mean error norm*/
#define ErrNorm16P      (1024/3)    /*16P TRN mean error norm*/
#define TrainMeanErrNorm    ((fon(RxTrain4))? ErrNorm4P:ErrNorm16P)
#define Alt2DataErrNorm4P   ErrNorm4P
#define Alt2DataErrNorm16P  254      /*1024/sqrt(MeanPow4P/MeanPow16P)=1024/sqrt(16.2)*/
#define P4_RxAmpl       362         /*real 4P-constellation ampl*/
#define P16_RxAmpl      810         /*real 16P-constellation ampl*/
#define CCh_Ampl        ((RxCChBitRate)? P16_RxAmpl:P4_RxAmpl)
#define EqHighMf        (1024>>1)   /*equalizer high train factor*/
#define EqLowMf         (1024>>2)   /*equalizer low train factor*/
#define EqSlowMf        (1024>>3)   /*equalizer slow train factor*/
#define EqWorkMf        (1024>>4)   /*equalizer data mode train factor*/
#define P4_MeanVal8  1448           /*4-point mean amplitude mult by 8*/
#define Inv_P4_MeanVal8  ((int32)((((card32)65536)+(card32)(P4_MeanVal8>>1))/((card32)P4_MeanVal8)))
#define P16_MeanVal8 3238           /*16-points mean amplitude mult by 8*/
#define Inv_P16_MeanVal8 ((int32)((((card32)65536)+(card32)(P16_MeanVal8>>1))/((card32)P16_MeanVal8)))


/*16-points decision tables*/
static const int Dec16Point[16]= { /*index 4 bits= (im<0),(re<0),i,r; contents QQII*/
/* im,re          11        13        31        33 */
/*angle   0*/  (0<<2)|0, (2<<2)|3, (1<<2)|1, (3<<2)|2,
/*angle 270*/  (0<<2)|3, (1<<2)|0, (2<<2)|2, (3<<2)|1,
/*angle  90*/  (0<<2)|1, (1<<2)|2, (2<<2)|0, (3<<2)|3,
/*angle 180*/  (0<<2)|2, (2<<2)|1, (1<<2)|3, (3<<2)|0};

/*4-states train points (clockwise rotations)*/
static const int TP4Re[4]= { TP, TP,-TP,-TP };
static const int TP4Im[4]= { TP,-TP,-TP, TP };

static const int OnesFrom5[32]= { /*number of ones in 5 bits*/
  0,1,1,2,1,2,2,3,1,2,2,3,2,3,3,4,1,2,2,3,2,3,3,4,2,3,3,4,3,4,4,5};



	 /*** V34 HALF-DUPLEX TRANSMITTER/RECEIVER. Service. ***/
#define bps2caps(bps) (((((unsigned)bps)>>1u)+1u)<<12u);
/*bps => caps decoding*/


	 /*** V34 HALF-DUPLEX TRANSMITTER. Service. ***/

/*tx state transition macro*/
#define NewTxState(NextState) TxHsSeg= NextState; TxHsCnt= 0; TxGo= v34h_TxEmpty;

/*tx state transition macro2*/
#define NextTxState(PrevState,TrueAlt,FalseAlt) {\
  if (TxHsSeg==PrevState) TxHsSeg= TrueAlt; else TxHsSeg= FalseAlt; \
  TxHsCnt= 0; TxGo= v34h_TxEmpty;\
}/*NextTxState*/

/*caps => bps decoding*/
static v34_bit_rates __fastcall caps2bps(unsigned caps) {
  return (v34_bit_rates)((((caps>>12u)&15u)-1u)<<1u);
}/*caps2bps*/

/*select highest bit rate from set of supported*/
static v34_bit_rates __fastcall BestBps(unsigned RateMask, v34_bit_rates desirable) {
 int i;
  i= (int)desirable; i>>= 1;
  do {
    if (RateMask&(unsigned)(1<<i)) return (v34_bit_rates)(i<<1);
  } while (--i>=0);
  return bit_02400;
}/*BestBps*/

/*select control channel's bit rate*/
static void __fastcall SelectCChBestBitRate(v34hChan v34Hx, unsigned deviation) {
  int d,dev;
  /*analize the 2400 bit rate prior quality*/
  if (deviation<32767) dev= (int)deviation; else dev= 32767;
  d= frac_mul16(dev,Alt2DataErrNorm16P,10);
  Mes1Num3D("v34h. Control channel rate selection. Rate,deviation,Dev:",2400,dev,d>>4)
  if ((d<=1696) && (CChUserBitRate>0)) { /*MeanErr less than limit & 2400bps enabled*/
    RxCChBitRate=1;
    return;
  }/*if*/
  d= frac_mul16(dev,Alt2DataErrNorm4P,10);
  Mes1Num3D("v34h. Control channel rate selection. Rate,deviation,Dev:",1200,dev,d>>4)
  RxCChBitRate=0;
}/*SelectCChBestBitRate*/

/*scrambler input stream to generate turn off*/
static card32 __fastcall CChTurnOff(void *id) {
 v34hChan v34Hx= (v34hChan)id;
  if (++TxDataSize==3) return (card32)0x8ffu; else  return (card32)0xffu;
}/*CChTurnOff*/

/*scrambler input stream to generate turn off*/
static card32 __fastcall PChTurnOff(void *id) {
 v34hChan v34Hx= (v34hChan)id;
  if (TxHsCnt--==0) return (card32)0x8ffu; else return (card32)0xffu;
}/*PChTurnOff*/

/*scrambler input stream to generate ones*/
static card32 __fastcall TxOnes(void *id) {
  id= id; return (card32) 0xffu;
}/*TxOnes*/

/*select highest possible bit rate using current SNR estimation*/
static v34_bit_rates __fastcall SelectBestBitRate(v34hChan v34Hx, int deviation) {
 int i,m,d; v34_bit_rates bps; int32 d1;

  i= (int)MaxBps[RxBaudRate]; m= (int)MinBps[RxBaudRate];
  while (i>=m) {
    if (fon(RxExpanded)) d= v34_data[RxBaudRate][i].Es.Aav;
    else                 d= v34_data[RxBaudRate][i].Ms.Aav;
    d1= int_mul16(d,deviation);
    if (fon(RxTrain4)) {d= frac_mul16(Inv_P4_MeanVal8,d1,16);}
    else               {d= frac_mul16(Inv_P16_MeanVal8,d1,16);}
    Mes1Num3D("v34h. rate selection. Rate,deviation,Dev:",bit_sec[i],deviation,d>>4)
    if ((deviation<=2000)&&(d<=1680)&&(i<=(int)RxBitRateLimit)&&(i<=(int)UserBitRateLimit)) { /*1400!!*/
      bps= (v34_bit_rates)i;
      return bps;
    }/*if*/
    i-= 2;
  }/*while*/
  return MinBps[RxBaudRate];
}/*SelectBestBitRate*/

/*set v34 encoder parameters according to seleted tx parameters*/
static void __fastcall SetEncoderParameters(v34hChan v34Hx) {
 int iB, iK, iM, iL, iSWP, iP, iJ, iAMP, Amean;
 card32 Emean;
 v34_baud_rates bauds;
 v34_bit_rates bits;

  /*extract parameters from data base*/
  bauds= TxBaudRate; bits= TxBitRate;
  iB=   (int)v34_data[bauds][bits].B;
  iK=   (int)v34_data[bauds][bits].K;
  iSWP= (int)v34_data[bauds][bits].SWP;
  iJ=   (int)v34_J[bauds];
  iP=   (int)v34_P[bauds];
  iAMP= 0; /*no aux channel*/

  if (fon(TxExpanded)) { /*expanded constellation*/
    iM= (int)v34_data[bauds][bits].Es.M;
    iL= (int)v34_data[bauds][bits].Es.L;
    if (fon(TxNonlinear)) { /*expanded nonlinear scaling*/
      Emean= v34_data[bauds][bits].Es.Pav;
      Amean= (int) v34_data[bauds][bits].Es.Ane;
    }else { /*expanded non nonlinear scaling*/
      Emean= 0;
      Amean= (int) v34_data[bauds][bits].Es.Aav;
    }/*if*/
  }else { /*nonexpanded constellation*/
    iM= (int)v34_data[bauds][bits].Ms.M;
    iL= (int)v34_data[bauds][bits].Ms.L;
    if (fon(TxNonlinear)) { /*nonexpanded nonlinear scaling*/
      Emean= v34_data[bauds][bits].Ms.Pav;
      Amean= (int) v34_data[bauds][bits].Ms.Ane;
    }else { /*nonexpanded non nonlinear scaling*/
      Emean= 0;
      Amean= (int) v34_data[bauds][bits].Ms.Aav;
    }/*if*/
  }/*if*/

  /*set v34 encoder*/
  v34_encode_init(&v34Ex,&TxScrm,iB,iK,iM,iL,iSWP,iP,iAMP,iJ,(TrellisEncoder)TxTrellis);
  /*set precoder*/
  v34_encode_set_precoder(&v34Ex,Txh1r,Txh1i,Txh2r,Txh2i,Txh3r,Txh3i);
  /*set QAM transmitter*/
  vxx_tx_SetPowerNorm2(vxxTx,Amean,Emean);
  TxDataSize= iP; /*mapping frames per data frame*/
  /*set scrambler*/
  SetInpBitStream(&TxScrm,(InputStream_t)TxOnes);
  SetScrmId(&TxScrm,UpperId);
}/*SetEncoderParameters*/


	/*** V34 HALF-DUPLEX TRANSMITTER. Frame transmitting procedures. ***/

/*clockwise n*90 degree rotation*/
static void __fastcall Rotate90(short *ReIm, int n90) {
 short re, im;
  re= ReIm[0]; im= ReIm[1];
  switch(n90&3) {
  case 0: ReIm[0]=           re; ReIm[1]=           im; break;
  case 1: ReIm[0]=           im; ReIm[1]= (short)(-re); break;
  case 2: ReIm[0]= (short)(-re); ReIm[1]= (short)(-im); break;
  case 3: ReIm[0]= (short)(-im); ReIm[1]=           re; break;
  }/*switch*/
}/*Rotate90*/

static void __fastcall S_Point(v34hChan v34Hx, short *where, int S_not_NS) {
 if (S_not_NS) {
   if (TxHsCnt&1) { where[0]=           128; where[1]=           128; } /*0*/
   else           { where[0]= (short)(-128); where[1]=           128; } /*90 counterclockwise*/
 }else {
   if (TxHsCnt&1) { where[0]= (short)(-128); where[1]= (short)(-128); } /*180 counterclockwise*/
   else           { where[0]=           128; where[1]= (short)(-128); } /*270 counterclockwise*/
 }/*if*/
}/*S_Point*/

/*one TRN point in 4 or 16-points constellation*/
static void __fastcall Trn2Point(v34hChan v34Hx, short *where) {
 int i,q;
  if (fon(TxTrain4)) {
    where[0]= where[1]= 128;
    TxCp= (int)Scrm24_02(&TxScrm,3u); Rotate90(where,TxCp);
  }else {
    i= (int)Scrm24_04(&TxScrm,0xfu);
    q= (i>>2)&3; i&= 3; TxCp= i;
    where[0]= (short)(coords[q<<1]<<7);
    where[1]= (short)(coords[(q<<1)+1]<<7);
    Rotate90(where,i);
  }/*if*/
}/*Trn2Point*/

/*encode 17 bits in 4 -points constellation (MPh frames)*/
static int __fastcall  MPh_Encode(v34hChan v34Hx, short *where) {
 card32 data; int j,nbits;

  data= (card32)TxFrame[(TxDataInd>>4)]; data<<= (card32)1u; /*get 17 bit*/
  if (TxDataInd==0) data|= (card32)1u;          /*sync rather then start-bit*/
  nbits= TxDataSize-TxDataInd;                  /*bits to be sent*/
  if (nbits>16) nbits= 16; nbits++;             /*bits to be encoded*/
  data= Scrm24_NN(&TxScrm,data,nbits);          /*scramble them*/
  TxBitBuf|= (data<<((card32)TxBitLen));        /*add to bit buffer*/
  TxBitLen+= (unsigned)nbits;
  TxDataInd+= 16; j= 0;
  do {
    TxCp= (TxCp+(int)(TxBitBuf&((card32)3)))&3;
    where[0]= where[1]= 128;
    Rotate90(where,TxCp);
    TxBitBuf>>= ((card32)2u); TxBitLen-= 2u; where+= 2; j++;
  } while (TxBitLen>=2u);
  return j;
}/*MPh_Encode*/


	 /*** V34 HALF-DUPLEX TRANSMITTER. Frame fill procedures ***/

/*fill INFO0 frame in TxFrame array and set TxDataSize = frame length in bits*/
static void __fastcall Fill_INFO0(v34hChan v34Hx, int Bit28) {
  Fill_short((short*)TxFrame,4,0); TxDataInd= 0;
  LBIS(TxFrame,0,0x0fu,4);   /*fill bits*/
  LBIS(TxFrame,4,0x4eu,8);   /*sync*/
/*LBIS(TxFrame,12,0x03u,2);*/ /*no 2743 and 2800 symbol rates*/
  if (Rx_Caps[baud_3429]&0x30u) LBIS(TxFrame,14,1u,1); /*3429 symbol rate is supported*/
  if (Tx_Caps[baud_3000]&0x10u) LBIS(TxFrame,15,1u,1); /*3000 can transmit at the lower carrier*/
  if (Tx_Caps[baud_3000]&0x20u) LBIS(TxFrame,16,1u,1); /*3000 can transmit at the higher carrier*/
  if (Tx_Caps[baud_3200]&0x10u) LBIS(TxFrame,17,1u,1); /*3200 can transmit at the lower carrier*/
  if (Tx_Caps[baud_3200]&0x20u) LBIS(TxFrame,18,1u,1); /*3200 can transmit at the higher carrier*/
  if (Tx_Caps[baud_3429]&0x30u) LBIS(TxFrame,19,1u,1); /*can transmit at 3429*/
  LBIS(TxFrame,20,1u,1);      /*can reduce transmit power in v34*/
  LBIS(TxFrame,21,5u,3);      /*any symbol rates difference in v34 (not tested)*/
/*LBIS(TxFrame,24,0x00u,1);*/ /*no CME(?!)*/
  LBIS(TxFrame,25,1u,1);      /*v34 expanded constellation*/
/*LBIS(TxFrame,26,0u,2);*/    /*internal transmit clock*/
  if (Bit28) { LBIS(TxFrame,28,0x01u,1); fset(Bit28_Sent); }/*error recovery bit*/
  else       { fclr(Bit28_Sent); }

  LBIS(TxFrame,29,(unsigned)BitCRC(TxFrame,12,29-12),16); /*CRC*/
  LBIS(TxFrame,45,0x0fu,4); /*fill bits*/
  TxDataSize= 49;
  Mes1Num4H("v34h. Tx INFO0:",TxFrame[0],TxFrame[1],TxFrame[2],Bit28)
}/*Fill_INFO0*/

/*fill INFOh frame in TxFrame array and set TxDataSize = frame length in bits*/
static void __fastcall Fill_INFOh(v34hChan v34Hx) {
  Fill_short((short*)TxFrame,4,0);
  LBIS(TxFrame,0,0x0fu,4); /*fill*/
  LBIS(TxFrame,4,0x4eu,8); /*sync*/
  /*LBIS(TxFrame,12,0x00u,3);*/ /*power reduction, not yet needed*/
  /*length of TRN in 35 ms increments*/
  LBIS(TxFrame,15,_LenTRN35ms,7);
  if (Rx_Caps[RxBaudRate]&0x20u) LBIS(TxFrame,22,1u,1); /*high frequency*/
  LBIS(TxFrame,23,(Rx_Caps[RxBaudRate]>>8u)&0xfu,4);    /*preemphasis filter*/
  LBIS(TxFrame,27,0xfu&(unsigned)RxBaudRate,3);         /*baud rate*/
  if (foff(RxTrain4)) LBIS(TxFrame,30,1u,1); /*TRN constellation size (4/16) (constant)*/
  LBIS(TxFrame,31,(unsigned)BitCRC(TxFrame,12,31-12),16); /*CRC*/
  LBIS(TxFrame,47,0xfu,4);  /*fill*/
  TxDataSize= 51;
  Mes1Num3H("v34h. Tx INFOh:",TxFrame[0],TxFrame[1],TxFrame[2])
}/*Fill_INFOh*/


/*reset tx bit buffering*/
#define TxBitBufReset TxBitBuf= (card32)0; TxBitLen= 0u; TxDataInd= 0


/*fill MP or MPp frame in TxFrame array and set TxDataSize=frame length in bits (excluding start bits)*/
static void __fastcall Fill_MPh(v34hChan v34Hx) {
 unsigned short Type;
 int v;
 VxxRxChan RxChan= vxxRx;

  TxDataInd= 0;
  /*select control channel' bit rate*/
  SelectCChBestBitRate(v34Hx,MeanErr);
  /*select MP type*/ Type= 0u;
#if (USE_v34_PRECODER)
  if (SourceSide==0) {
    Type= 1u; /*send precoder coefficients*/
  }/*if*/
#endif
  Fill_short((short*)TxFrame,16,0); /*fill by zeroes*/
  TxFrame[0]= 0xffffu;              /*frame sync*/
  TxFrame[1]= Type;                 /*type of MP*/
  /*max tx/rx bit rates and rate masks*/
  if (SourceSide) {
    /*can transmit at maximum speed*/
    TxBitRate= caps2bps(Tx_Caps[TxBaudRate]);
    if (TxBitRate>UserBitRateLimit) TxBitRate=UserBitRateLimit; /*not above than user defined*/
    v= TxBitRate; TxFrame[2]= (word)(TxRateMask&0x3fffu);
  } else {
    v= RxBitRate; TxFrame[2]= (word)(RxRateMask&0x3fffu);
  }/*if*/
  TxFrame[1]|= (word)(((v>>1)+1)<<2); /*v34h max rate*/
  /*Control channel properties*/
  TxFrame[1]|= (word)((RxCChBitRate&1)<<9); /*control channel speed (1200/2400 bps)*/
  TxFrame[2]|= (word)bit15; /*asymmetric control channel data rates are supported*/

  /*v34 properties*/
  if (fon(RxNonlinear)) TxFrame[1]|= (word)bit13; /*our rx requires nonlinear encoder*/
  if (fon(RxExpanded))  TxFrame[1]|= (word)bit14; /*our rx requires expanded constellation shaping*/
  TxFrame[1]|=(word)((RxTrellis&3)<<11);  /*set Trellis state*/
  mtbegin(1)
    mtstr("v34h. Send MPh. Tx(Rx)BitRate,TxRateMask:")
    mtdwordD(bit_sec[v]) mtdwordH(TxRateMask)
  mtend
#if (USE_v34_PRECODER)
  if (Type) { /*type1 MPh*/
    /*precoder coefficients*/
    TxFrame[3]= (word)prcdr[0]; TxFrame[4]= (word)prcdr[1];
    TxFrame[5]= (word)prcdr[2]; TxFrame[6]= (word)prcdr[3];
    TxFrame[7]= (word)prcdr[4]; TxFrame[8]= (word)prcdr[5];
    Mes1Num6D("v34h. Local precoder:",prcdr[0],prcdr[1],prcdr[2],prcdr[3],prcdr[4],prcdr[5])
  }/*if*/
#endif
  /*calc CRC*/
  if (Type) { /*CRC - all bits except: frame sync, start, fill*/
    TxFrame[10]= (word)ByteCRC(&TxFrame[1],18);
    TxDataSize= (16*11); /*length in bits= 11 words + 1 fill - 1 stop*/
  }else { /*CRC - all bits except: frame sync, start, fill*/
    TxFrame[4]= (word)ByteCRC(&TxFrame[1],6);
    TxDataSize= (16*5)+2; /*5 words + 3 fills - 1 stop*/
  }/*if*/
}/*Fill_MPh*/



	 /*** V34 HALF-DUPLEX TRANSMITTER. Handshaking. ***/

static int __fastcall v34hd_Hs_Modulate(v34hChan v34Hx, short *Data, int Size, int *Handled) {
 int i, handled, ret, dst, SrcSize;
 unsigned ui;
 VxxRxChan RxChan;
 short TxReIm[32], *SrcBuf= 0;

  ret= 0; *Handled= 0; RxChan= vxxRx;
  while (Size>0) { handled= 0; TxHsCnt++;
    /*dst= QAM modulator*/
    dst= 0; SrcSize= 1; TxReIm[0]= TxReIm[1]= 0;

    /*tx state machine*/
    switch (TxHsSeg) {
    case v34h_TxsZero: /*unlimited silence*/
    case v34h_TxrZero:
      if (TxHsCnt<=1) { /*no guard tone, silence only*/
	vxx_tx_Init(vxxTx,600,TxCChCarrFreq,0,0); vxx_tx_ResetTdl(vxxTx);
      }/*if*/
      if ((TxGo!=v34h_TxEmpty)&&(TxSamNum>=TxGoDelay)) {
	Mes1Num2D("v34h. TxZero=>next state. NextState, TxHsCnt:",TxGo,TxHsCnt)
	NewTxState(TxGo);
      }/*if*/
      break;
    /*** SOURCE Phase 2 ***/
    case v34h_TxsOne: /*One symbol preceding 1-st INFO0 (Fb=600)*/
      Mes1("v34h. TxsOne=>TxsINFO0_1st")
      NewTxState(v34h_TxsINFO0_1st);
      TxCp= 8192; TxReIm[0]= 8192;
      break;
    case v34h_TxsINFO0_1st: /*single INFO0 frame, Fb=600*/
      fclr(Bit28_Sent);
    case v34h_TxsINFO0_n:   /*sequence of INFO0 frames*/
      if (TxHsCnt<=1) { /*set normal Fb=600 (v22bis) modulator*/
	vxx_tx_Init(vxxTx,600,TxCChCarrFreq,GuardTone,0);
	vxx_tx_SetPowerNorm1(vxxTx,256,0);
	if (TxCp>=0) TxCp= 8192; else TxCp= -8192;
	if ((TxHsSeg==v34h_TxsINFO0_1st)||(Rx_Caps[baud_2400]==0u)) i= 0; else i= 1;
	Fill_INFO0(v34Hx,i);
      }/*if*/
      if (BIR(TxFrame,TxDataInd)) TxCp= -TxCp; /*1 means phase inversion*/
      if (TxDataInd==0) { Mes1("v34h. Tx INFO0") }
      TxReIm[0]= (short)TxCp;
      if (++TxDataInd>=TxDataSize) { /*end of INFO0 frame*/
	if ((TxHsSeg==v34h_TxsINFO0_1st)||(TxGo==v34h_TxsAB1)) {
	  /*goto AB1 transmission*/
	  TxMes("v34h. TxsINFO0=>TxsAB1") NewTxState(v34h_TxsAB1);
	}else { /*repeat INFO0s*/
	  TxDataInd= 0; TxHsSeg= v34h_TxsINFO0_n;
	  if (Rx_Caps[baud_2400]) Fill_INFO0(v34Hx,1);
	  if (TxGo) TxGo= v34h_TxsAB1;
	}/*if*/
      }/*if*/
      break;
    case v34h_TxsAB1: /*AB1 transmission, Fb=600*/
      if (TxHsCnt==10) vxx_tx_Init(vxxTx,601,TxCChCarrFreq,GuardTone,0); /*set unlimited band modulator*/
      TxReIm[0]= (short)TxCp;
      if ((TxGo==v34h_TxsNAB1)&&(TxSamNum>=TxGoDelay)) {
	/*go to NAB1 transmission*/
	TxMes("v34h. TxsAB1=>TxsNAB1")
	NewTxState(v34h_TxsNAB1);
	TxReIm[0]= (short)(TxCp= -TxCp);
      }/*if*/
      break;
    case v34h_TxsNAB1: /*10 mlsec of NAB1 transmission, Fb=600*/
      TxReIm[0]= (short)TxCp;
      if (TxHsCnt>=6) { /*10 mlsec*/
	TxMes("v34h. TxsNAB1=>TxsL1") NewTxState(v34h_TxsL1); TxDataInd= 0;
      }/*if*/
      break;
    case v34h_TxsL1: /*160 mlsec of L1*/
      /*transmitted by 32 samples (4 mlsec), L-pattern is mult by 2*/
      i= TxDataInd; TxDataInd+= 32; if (TxDataInd>=160) TxDataInd= 0; /*index*/
      for (dst=0; dst<32; dst++) TxReIm[dst]= (short)((int)L1_L2[i++]<<1); /*copy*/
      SrcSize= 32; SrcBuf= TxReIm; dst= 1; /*copy rather then modulation*/
      if (TxHsCnt>=40) { /*4mlsec*40= 160 mlsec*/
	TxMes("v34h. TxsL1=>TxsL2") NewTxState(v34h_TxsL2);
      }/*if*/
      break;
    case v34h_TxsL2: /*L2*/
      /*transmitted by 32 samples, L-pattern as is*/
      i= TxDataInd; TxDataInd+= 32; if (TxDataInd>=160) TxDataInd= 0; /*index*/
      SrcSize= 32; SrcBuf= (short*)&L1_L2[i]; dst= 1; /*copy directly from L1_L2*/
      if ((TxGo==v34h_TxsAB2) && (TxSamNum>=TxGoDelay)) {
	/*next step - AB2 transmission*/
	TxMes("v34h. TxsL2=>TxsAB2") NewTxState(v34h_TxsAB2);
      }/*if*/
      break;
    case v34h_TxsAB2: /*AB2 transmission, Fb=600*/
      TxReIm[0]= (short)TxCp;
      if ((TxGo==v34h_TxsZero) && (TxSamNum>=TxGoDelay)) {
	TxMes("v34h. TxsAB2=>Phase3 (70ms of silence)")
	NewTxState(v34h_TxsZero);
	TxGo= v34h_TxsS; TxGoDelay= TxSamNum+(card32)560u;
      }/*if*/
      break;

    /*** SOURCE Phase 3 & Primary Channel Resync ***/
    case v34h_TxsSpcr:
    case v34h_TxsS: /*S1 - 128 alternations 0 - 90 (counterclockwise)*/
      S_Point(v34Hx,TxReIm,1);
      if (TxHsCnt<=1) { /*set transmitter*/
	mtbegin(1)
	  mtstr("v34h. Txs70ms=>TxsS. baud,carrier,caps:")
	  mtdwordD(TxBaudSec) mtdwordD(TxCarrierFreq) mtdwordH(Tx_Caps[TxBaudRate])
	mtend
	vxx_tx_Init(vxxTx,TxBaudSec,TxCarrierFreq,0,(int)((Tx_Caps[TxBaudRate]>>8u)&0xfu));
	vxx_tx_SetPowerNorm2(vxxTx,P4_MeanVal8,0); /*set 4P-constellation power*/
      }/*if*/
      if (TxHsCnt>=128) {
	TxMes("v34h. TxsS=>TxsNS")
	NextTxState(v34h_TxsS,v34h_TxsNS,v34h_TxsNSpcr);
      }/*if*/
      break;
    case v34h_TxsNSpcr:
    case v34h_TxsNS: /*NS1 16 alternations 180 - 270 (counterclockwise)*/
      S_Point(v34Hx,TxReIm,0);
      if (TxHsCnt>=16) { TxMes("v34h. TxsNS=>TxsPP")
	NextTxState(v34h_TxsNS,v34h_TxsPP,v34h_TxsPPpcr);
      }/*if*/
      break;
    case v34h_TxsPPpcr:
    case v34h_TxsPP: /*PP-signal transmission*/
      i= (int)PP_sequence[TxHsCnt-1]; TxReIm[0]= PI12_Re[i]; TxReIm[1]= PI12_Im[i];
      if (TxHsCnt<=1) { /*PP is already normalized*/
	vxx_tx_SetPowerNorm1(vxxTx,256,0);
      }else if (TxHsCnt>=288) {
	NextTxState(v34h_TxsPP,v34h_TxsTRN,v34h_TxsB1);
      }/*if*/
      break;
    case v34h_TxsTRN: /*TRN 4/16-point pseudo-random signal*/
      if (TxHsCnt<=1) {
	Mes1("v34h. TxsPP=>TxsTRN")
	TxScrm.Sr= 0u; /*scrambler must start from 0*/
	vxx_tx_SetPowerNorm2(vxxTx,TxTrainAmpl,0); /*set 4P/16P constellation power*/
      }/*if*/
      Trn2Point(v34Hx,TxReIm);
      if (TxHsCnt>=TRNSize) { /*limit of TRN*/
	TxMes("v34h. TxsTRN=>ControlChannelStartup (70ms of silence)")
	NewTxState(v34h_TxsZero);
	TxGo=v34h_TxsPPh; TxGoDelay= TxSamNum+(card32)560u; /*70ms at 8000sym/s*/
      }/*if*/
      break;
    case v34h_TxsB1: /*one data frame of scrembled ones*/
      if (TxHsCnt<=1) {
	Mes1("v34h. TxsPP=>TxsB1")
	SetEncoderParameters(v34Hx);
	ResetScrm(&TxScrm,0); ResetScrmInputStream(&TxScrm);
	ret= vxx_event_RTS_ON; /*report ready to send state*/
      }/*if*/
      SrcBuf= v34_encode(&v34Ex); SrcSize= 8;
      for (i=0; i<16; i++) TxReIm[i]= SrcBuf[i];
      if (++TxHsCnt>=TxDataSize) {
	/*TxDataSize= sizeof(data frame) in mapping frames*/
	Mes2("v34h. start of data transmission")
	NewTxState(v34h_TxsData);
	fclr(TxTurnOff); TxScrm.Szb= 0;
	SetInpBitStream(&TxScrm,User2Line);
	ResetScrmInputStream(&TxScrm);
	ret= -1;
      }/*if*/
      break;

    /*** RECIPIENT Phase 2 ***/
    case v34h_TxrOne: /*one symbol preceding 1-st INFO0, Fb=600*/
      Mes1("v34h. TxrOne=>TxrINFO0_1st")
      TxCp= 8192; TxReIm[0]= 8192;
      NewTxState(v34h_TxrINFO0_1st);
      break;
    case v34h_TxrINFO0_1st: /*single INFO0 frame, Fb=600*/
      fclr(Bit28_Sent);
    case v34h_TxrINFO0_n:   /*sequence of INFO0 frames*/
      if (TxHsCnt<=1) { /*normal Fb=600 modulation mode*/
	vxx_tx_Init(vxxTx,600,TxCChCarrFreq,GuardTone,0);
	vxx_tx_SetPowerNorm1(vxxTx,256,0);
	if (TxCp>=0) TxCp= 8192; else TxCp= -8192;
	if ((TxHsSeg==v34h_TxrINFO0_1st)||(Rx_Caps[baud_2400]==0u)) i= 0; else i= 1;
	Fill_INFO0(v34Hx,i);
      }/*if*/
      if (BIR(TxFrame,TxDataInd)) TxCp= -TxCp; /*1 means phase inversion*/
      TxReIm[0]= (short)TxCp;
      if (TxDataInd==0) { Mes1("v34h. Tx INFO0") }
      if (++TxDataInd>TxDataSize) { /*end of INFO0*/
	if ((TxHsSeg==v34h_TxrINFO0_1st)||(TxGo==v34h_TxrAB1)) {
	  /*goto AB1 transmission*/
	  TxMes("v34h. TxrINFO0=>TxrAB1") NewTxState(v34h_TxrAB1);
	}else { /*repeat INFO0r*/
	  TxDataInd= 0; TxHsSeg= v34h_TxrINFO0_n;
	  if (Rx_Caps[baud_2400]) Fill_INFO0(v34Hx,1);
	  if (TxGo) TxGo= v34h_TxrAB1;
	}/*if*/
      }/*if*/
      break;
    case v34h_TxrAB1: /*AB1 transmission*/
      if (TxHsCnt==10) vxx_tx_Init(vxxTx,601,TxCChCarrFreq,GuardTone,0);
      TxReIm[0]= (short)TxCp;
      if ((TxGo==v34h_TxrNAB1)&&(TxSamNum>=TxGoDelay)&&(TxHsCnt>30)) { /*>=50ms*/
	/*next step - phase inversion*/
	TxMes("v34h. TxrAB1=>TxrNAB1")
	NewTxState(v34h_TxrNAB1); TxReIm[0]= (short)(TxCp= -TxCp);
      }/*if*/
      break;
    case v34h_TxrNAB1: /*NAB1 transmission*/
      TxReIm[0]= (short)TxCp;
      if (TxHsCnt>=6) {  /*10ms*/
	TxMes("v34h. TxrNAB1=>TxrZero")
	TxHsSeg= v34h_TxrZero; TxHsCnt= 0;
	if (TxGo!=v34h_Txr670) TxGo= v34h_TxEmpty;
      }/*if*/
      break;
    case v34h_Txr670:
      if (TxHsCnt>=402) { /*670ms at 600Hz symbol rate*/
	TxMes("v34h. Txr670ms=>TxrAB2")
	NewTxState(v34h_TxrAB2);
      }/*if*/
      break;
    case v34h_TxrAB2:  /*AB2, Fb=600*/
      if (TxHsCnt<=1) vxx_tx_Init(vxxTx,601,TxCChCarrFreq,GuardTone,0); /*unlimited band modulation*/
      TxReIm[0]= (short)TxCp;
      if ((TxGo==v34h_TxrINFOh) && (TxSamNum>=TxGoDelay)) {
	TxMes("v34h. TxrAB2=>TxrINFOh") NewTxState(v34h_TxrINFOh);
      }/*if*/
      break;
    case v34h_TxrINFOh:
      if (TxHsCnt<=1) { /*normal Fb=600 modulation mode*/
	vxx_tx_Init(vxxTx,600,TxCChCarrFreq,GuardTone,0);
	if (TxCp>=0) TxCp= 8192; else TxCp= -8192;
	TxDataInd= 0; Fill_INFOh(v34Hx);
      }/*if*/
      if (BIR(TxFrame,TxDataInd)) TxCp= -TxCp; TxReIm[0]= (short)TxCp;
      if (++TxDataInd>=TxDataSize) { /*goto phase 3 (silence transmission)*/
	TxMes("v34h. TxrINFOh=>TxrZero") NewTxState(v34h_TxrZero);
      }/*if*/
      break;

    /*** SOURCE & RECIPIENT Control Channel Startup,Restart,Resync & Retrain ***/
    case v34h_TxsAC:  /*send AC signal by active retrained side*/
    case v34h_TxrAC:
      if (TxHsCnt<=1) { /*set transmitter*/
	Mes1("v34h. TxCChData=>TxAC.")
	vxx_tx_Init(vxxTx,600,TxCChCarrFreq,GuardTone,0); /*set unlimited band modulator*/
	vxx_tx_SetPowerNorm2(vxxTx,P4_MeanVal8,0); /*set 4P-constellation power*/
      }/*if*/
      if (TxHsCnt&1) { TxReIm[0]= TxReIm[1]=           128;}
      else           { TxReIm[0]= TxReIm[1]= (short)(-128);}
      if ((TxGo!=v34h_TxEmpty) && (TxSamNum>=TxGoDelay)) {
	Mes1Num2D("v34h. TxAC=>next. TxHsCnt, TxGo",TxHsCnt,TxGo)
	NextTxState(v34h_TxsAC,v34h_TxsPPh,v34h_TxrPPh);
      }/*if*/
      break;
    case v34h_TxsSh:  /*transmit Sh at 600 bps symbol rate*/
    case v34h_TxrSh:
      S_Point(v34Hx,TxReIm,1);
      if (TxHsCnt<=1) { /*set transmitter*/
	Mes1("v34h. Txs70ms=>TxsSh.")
	vxx_tx_Init(vxxTx,600,TxCChCarrFreq,GuardTone,0); /*set unlimited band modulator*/
	vxx_tx_SetPowerNorm2(vxxTx,P4_MeanVal8,0); /*set 4P-constellation*/
      }/*if*/
      if (TxHsCnt>=24) { /*Sh length = 24 symbols*/
	TxMes("v34h. TxSh=>TxNSh")
	NextTxState(v34h_TxsSh,v34h_TxsNSh,v34h_TxrNSh);
      }/*if*/
      break;
    case v34h_TxsNSh: /*inverse Sh*/
    case v34h_TxrNSh:
      S_Point(v34Hx,TxReIm,0);
      if (TxHsCnt>=8) { TxMes("v34h. TxNSh=>TxALT")
	NextTxState(v34h_TxsNSh,v34h_TxsALT,v34h_TxrALT);
      }/*if*/
      break;
    case v34h_TxsPPh: /*send PPh*/
    case v34h_TxrPPh:
      TxReIm[0]= TxReIm[1]= 128; Rotate90(TxReIm,PPh_sequence[(TxHsCnt-1)&7]);
      if (TxHsCnt<=1) {
	vxx_tx_Init(vxxTx,600,TxCChCarrFreq,GuardTone,0);
	vxx_tx_SetPowerNorm2(vxxTx,P4_MeanVal8,0);
	RxCChBitRate= TxCChBitRate= CChUserBitRate;
      } else if (TxHsCnt>=32) {
	TxMes("v34h. TxPPh=>TxALT")
	NextTxState(v34h_TxsPPh,v34h_TxsALT,v34h_TxrALT);
      }/*if*/
      break;
    case v34h_TxsALT: /*ALT*/
    case v34h_TxrALT:
      if (TxHsCnt<=1) {
	ResetScrm(&TxScrm,0u); /*reset scrambler*/
	TxCp=0; /*reset diff encoder*/
	/*select CCh handshaking scenario*/
	switch (CChHsSeg) {
	case v34h_CChrStartUp:
	  TxGoDelay=TxSamNum+ALTlimit; TxGo= v34h_TxrMPh; /*120T @ 600bps*/
	  break;
	case v34h_CChsRestart:
	  TxGoDelay=TxSamNum+ALTlimit; TxGo= v34h_TxsMPh; /*120T @ 600bps*/
	  break;
	case v34h_CChrResync:
	  TxGoDelay=TxSamNum+ALTlimit; TxGo= v34h_TxrE; /*120T @ 600bps*/
	  break;
	case v34h_CChRTrnAct:
	  TxGoDelay=TxSamNum+ALTlimit; /*120T @ 600bps*/
	  if (SourceSide) TxGo= v34h_TxsMPh; else TxGo= v34h_TxrMPh;
	  break;
	default:  TxGo= v34h_TxEmpty; break; /*unlimited ALT (while TxGo==0)*/
	}/*switch*/
      }/*if*/
      TxReIm[0]= TxReIm[1]= 128; /*point 0*/
      i= (int) Scrm24_02(&TxScrm,1u); /*scrambled sequence of 01 : 01010101...*/
      TxCp= (TxCp+i)&3; /*diff encoding*/
      Rotate90(TxReIm,TxCp);
      if ((TxGo!=v34h_TxEmpty) && (TxSamNum>=TxGoDelay) && (TxHsCnt>=16)) {
	Mes1Num2D("v34h. TxALT=>next. TxHsCnt, TxGo",TxHsCnt,TxGo)
	NewTxState(TxGo);
      }/*if*/
      break;
    case v34h_TxsMPh:
    case v34h_TxrMPh: /*MP frame transmission; send point by point*/
      if (TxHsCnt<=1) { /*inits*/
	Fill_MPh(v34Hx); TxBitBufReset; TxMPhSize=0; TxHsCnt1=0;
      }/*if*/
      if (--TxMPhSize<=0) { /*MPh buffer is empty*/
	TxMPhSize= MPh_Encode(v34Hx,TxMPhBuff); TxMPhBuffPnt=TxMPhBuff;
      }/*if*/
      TxReIm[0]= *TxMPhBuffPnt++; TxReIm[1]= *TxMPhBuffPnt++; /*next point*/
      if ((TxDataInd>TxDataSize)&&(TxMPhSize==1)) { /*frame bound & buffer is empty*/
	TxDataInd= 0; TxHsCnt1++; /*end of MPh frame*/
	if ((TxGo) && (TxHsCnt>=24) && (TxSamNum>=TxGoDelay) && (TxHsCnt1>2)) {
	  TxMes("v34h. TxMP=>TxE") NewTxState(TxGo);
	}/*if*/
      }/*if*/
      break;
    case v34h_TxsE:
    case v34h_TxrE: /*20 scrambled ones*/
      if (TxHsCnt<=1) {
	ret|=vxx_event_CRTS_ON; /*report ready to CCh send state*/
      }/*if*/
      TxReIm[0]= TxReIm[1]= 128; /*point 0*/
      i= (int) Scrm24_02(&TxScrm,3u); /*scrambled ones*/
      TxCp= (TxCp+i)&3; /*diff encoding*/
      Rotate90(TxReIm,TxCp);
      if (TxHsCnt>=10) { /*E signal contain 20 bits only*/
	TxMes("v34h. TxE=>TxData")
	NextTxState(v34h_TxsE,v34h_TxsCChData,v34h_TxrCChData);
      }/*if*/
      break;
    case v34h_TxsCChData: /*control channel data + turn off*/
    case v34h_TxrCChData:
      if (TxHsCnt<=1) { /*set bit stream and scaling*/
	SetInpBitStream(&TxScrm,User2CCh);
	vxx_tx_SetPowerNorm2(vxxTx,TxCChDataAmpl,0);
	fclr(TxTurnOff);
      }/*if*/
      if (TxCChBitRate) { /*2400bps*/
	ui= (unsigned) GetNbits(&TxScrm,4u);
	i= (int)(ui>>2u)&3;
	TxReIm[0]= (short)(coords[i<<1]<<7); TxReIm[1]= (short)(coords[(i<<1)+1]<<7);
      } else { /*1200bps*/
	ui= (unsigned) GetNbits(&TxScrm,2u);
	TxReIm[0]= TxReIm[1]= 128; /*point 0*/
      }/*if*/
      TxCp= (TxCp+(int)(ui&3u))&3; /*diff encoding*/
      Rotate90(TxReIm,TxCp);
      if (GetStreamReturnCode(TxScrm)) { /*end of input stream*/
	ResetScrmInputStream(&TxScrm);
	if (fon(TxTurnOff)) { /*end of TURN_OFF stream*/
	  SetScrmId(&TxScrm, UpperId);
	  TxMes("v34h. EndOfInputStream. goto PChResync")
	  if (TxHsSeg==v34h_TxsCChData) {
	    TxHsSeg=v34h_TxsZero; TxGo= v34h_TxsSpcr;
	    TxGoDelay= TxSamNum+(card32)620u; /*70ms*/
	  } else { NewTxState(v34h_TxrZero);
	  }/*if*/
	} else {  /*end of control channel data stream*/
	  SetScrmId(&TxScrm, (void*)v34Hx);
	  SetInpBitStream(&TxScrm,CChTurnOff);
	  if (TxCChBitRate)  TxDataSize= 0; else TxDataSize= 1;
	  fset(TxTurnOff);
	  ret|= vxx_event_CRTS_OFF; /*don't send control channel data*/
	}/*if*/
      }/*if*/
      break;
    default:
      break;
    }/*switch*/
    if (!dst) { /*modulate*/
      handled= (*vxx_tx_Modulate)(vxxTx,TxReIm,SrcSize,Data,Size);
    }else { /*copy (L1/L2)*/
      handled= vxx_copy_Modulate(vxxTx,SrcBuf,SrcSize,Data,Size);
    }/*if*/
    Data+= handled; Size-= handled; *Handled+= handled; handled= 0;
    if (ret) {if (ret== -1) ret= 0; return ret;}
  }/*while*/
  return 0;
}/*v34hd_Hs_Modulate*/



    /*** V34 HALF-DUPLEX TRANSMITTER. Modulation entry point. ***/

/*common entry point for all kinds of modulation in v34 half-duplex*/
int __fastcall v34hd_Modulate(v34hChan v34Hx, short *Data, int Size, int *Handled) {
 short *TxReIm; int i, handled,ret=0;
  handled= 0;
  if (TxHsSeg==v34h_TxsData) {
    /*v34h data transmission mode*/
    while (Size>0) {
      TxReIm= v34_encode(&v34Ex);
      if (GetStreamReturnCode(TxScrm)) { /*end of input stream*/
	if (fon(TxTurnOff)) { /*end of TURN_OFF stream*/
	  SetScrmId(&TxScrm, UpperId);
	  Mes1("v34h. End of input stream")
	  NewTxState(v34h_TxsZero);
	  switch (CChHsSeg) {
	  case v34h_CChsResync:  TxGo=v34h_TxsSh; break;
	  case v34h_CChsStartUp: TxGo=v34h_TxsPPh; break;
	  default: break;
	  }/*switch*/
	  TxGoDelay= TxSamNum+(card32)620u; /*70ms at 8000sym/s*/
	  *Handled= handled;
	} else {  /*end of primary channel data stream*/
	  TxHsCnt= (int)((((bit_sec[TxBitRate])>>3u)*36u)>>10u);
	  SetScrmId(&TxScrm, (void*)v34Hx);
	  SetInpBitStream(&TxScrm,PChTurnOff);
	  fset(TxTurnOff);
	  ret= vxx_event_RTS_OFF; /*don't send user data*/
	}/*if*/
      }/*if*/
      i= (*vxx_tx_Modulate)(vxxTx,TxReIm,8,Data,Size);
      Data+= i; Size-= i; handled+= i;
      if (ret) { *Handled= handled; return ret;}
    }/*while*/
    *Handled= handled; return 0;
  }else { /*handshaking*/
    return v34hd_Hs_Modulate(v34Hx,Data,Size,Handled);
  }/*if*/
}/*v34hd_Modulate*/




    /*** V34 HALF-DUPLEX RECEIVER. Function prototypes. ***/

static int __fastcall v34hd_Hs_Acceptor(VxxRxChan);


    /*** V34 HALF-DUPLEX RECEIVER. Service. ***/

/*usefull macros*/
#define RxMes(txt) Mes1Num2D(txt,RxHsCnt,TxHsSeg)
#define NewRxState(NewState) RxHsSeg= NewState; RxHsCnt= 0
#define NextRxState(PrevState,TrueAlt,FalseAlt) {\
  if (RxHsSeg==PrevState) RxHsSeg= TrueAlt; else RxHsSeg= FalseAlt; RxHsCnt= 0;\
}


/*timinig mode settings*/
#define SetInitTiming  /*timing sync (S/NS) receiving*/ \
  vxx_rx_SetTimingRecovery(RxChan, 2,2, 0, 0,1); Tsum= 0; EFoff(vxx_EF_EnableBecmDPLL)

#define SetTiming1 /*intermediate 1 for the beginning of TRN*/ \
  vxx_rx_SetTimingRecovery(RxChan, 2,2, 1,12,0)
#define SetTiming2 /*intermediate 2 for the middle of TRN*/ \
  vxx_rx_SetTimingRecovery(RxChan, 2,1, 2,14,0); Tsum<<= 2
#define SetTiming3 /*final for the end of TRN*/ \
  vxx_rx_SetTimingRecovery(RxChan, 2,1, 4,16,0); Tsum<<= 2
#define SetTiming4 /*final for page reception*/ \
  vxx_rx_SetTimingRecovery(RxChan, 2,1, 4,17,0); Tsum<<= 1

#define SetPageStartTiming /*for Si*/ \
{ int i= 0; if (tsum) i= 17; vxx_rx_SetTimingRecovery(RxChan, 3,2, 0,i,0); }
#define SetPageInterimTiming1 /*for PPi reception*/ \
{ int i= 0; if (tsum) i= 17; vxx_rx_SetTimingRecovery(RxChan, 2,1, 1,i,0); }
#define SetPageInterimTiming2 /*for B1 reception*/ \
{ int i= 0; if (tsum) i= 17; vxx_rx_SetTimingRecovery(RxChan, 2,1, 2,i,0); }
#define SetPageFinalTiming /*for page reception*/ \
{ int i= 0; if (tsum) i= 17; vxx_rx_SetTimingRecovery(RxChan, 2,1, 4,i,0); }

#define CChSetInitTiming  /*for Sh/PPh receiving*/ \
{ vxx_rx_SetTimingRecovery(RxChan, 2,1, 1,12,1); Tsum= 0; EFoff(vxx_EF_EnableBecmDPLL); }


/*slice Re/Im pair to odd labelled grid, return Dp_Dv*/
static int __fastcall v34_Slicer(VxxRxChan RxChan) {
 int re, im;
  /*x=n*256, where n= 0,1,3,5,...,37,...*/
  re= (abs(ReVal)+511)>>9; if (re<1) re= 1; else if (re>MaxRe) re= MaxRe;
  im= (abs(ImVal)+511)>>9; if (im<1) im= 1; else if (im>MaxIm) im= MaxIm;
  /*grid values*/
  Odd_Re= re; Odd_Im= im;
  /*sliced values*/
  Dp_Re= ((re+re-1)<<8); if (ReVal<0) Dp_Re= -Dp_Re;
  Dp_Im= ((im+im-1)<<8); if (ImVal<0) Dp_Im= -Dp_Im;
  return (int)Odd_Dv_Table[ind_25_25(im,re)];
}/*v34_Slicer*/

/*empty bit receivers (scrambler's streams) to skip signal like B1*/
static void __fastcall EmptyBitReceiver(void *id, unsigned Bits) {
  _NOPAR(id); _NOPAR(Bits);
}/*CallEmptyBitReceiver*/

/*to take into consideration implementation limits*/
static v34_bit_rates __fastcall BpsLimit(v34_baud_rates rx_baud, v34_bit_rates rx_bit) {
  switch (rx_baud) {
  case baud_2400: if (rx_bit>baud_2400_limit) rx_bit= baud_2400_limit; break;
  case baud_3000: if (rx_bit>baud_3000_limit) rx_bit= baud_3000_limit; break;
  case baud_3200: if (rx_bit>baud_3200_limit) rx_bit= baud_3200_limit; break;
  case baud_3429: if (rx_bit>baud_3429_limit) rx_bit= baud_3429_limit; break;
  default: break;
  }/*if*/
  return rx_bit;
}/*BpsLimit*/

/*set negotiated parameters*/
static void __fastcall SetRxParameters(v34hChan v34Hx) {
  RxBaudSec= baud_sec[RxBaudRate];
  RxBitRate= MaxBps[RxBaudRate];
  RxBitRateLimit= BpsLimit(RxBaudRate,RxBitRate);
  RxRateMask= (unsigned)baud_rate_mask[RxBaudRate];
  if (Rx_Caps[RxBaudRate]&0x20u) RxCarrierFreq= high_carrier[RxBaudRate];
  else                           RxCarrierFreq= low_carrier[RxBaudRate];
  /*probing/ranging report*/
  Mes2("v34h. Probing/Ranging results in:")
  Mes2Num1D("v34h.   Rx Bauds   (Hz)",RxBaudSec)
  Mes2Num1D("v34h.   Rx Carrier (Hz)",RxCarrierFreq)
  Mes2Num1D("v34h.   Rx Speed  (bps)",bit_sec[RxBitRate])
  /*RTD calculation*/
  RxRTD= (RxRTD3600*((card32)RxBaudSec)+((card32)1800))/((card32)3600);
}/*SetRxParameters*/

/*turn on control channel retrain mode*/
static void __fastcall CCh_Retrain(v34hChan v34Hx, int act) {
 VxxRxChan RxChan; VxxTxChan TxChan;
  RxChan= vxxRx; TxChan= vxxTx;
  Mes1Num1D("v34h. CCh retrain. active_mode:", act)
  vxx_rx_Init(vxxRx,600,RxCChCarrFreq,0,vxx_rx_spec_ResetEqualizer|vxx_rx_spec_SymbolRateEqualizer);
  vxx_rx_SetScaling(RxChan,TPam,EqHighMf,EqSlowMf,TP,0);
  vxx_rx_CorrectGain(RxChan,TPam,RxGainEstim);
  Mod3= 12; RxHsCnt2= RxHsCnt3= 0; RxDataSr= 0; RxRaiseCnt=0;
  /*set Rx and Tx state and select CCh handshaking scenario*/
  if (act) {
    CChHsSeg= v34h_CChRTrnAct;
    if (SourceSide) { NewTxState(v34h_TxsAC); NewRxState(v34h_RxsXxPPh); }
    else            { NewTxState(v34h_TxrAC); NewRxState(v34h_RxrXxPPh); }
  }else {
    CChHsSeg= v34h_CChRTrnPas;
    if (SourceSide) { NewRxState(v34h_RxsAC); }
    else            { NewRxState(v34h_RxrAC); }
  }/*if*/
}/*CCh_Retrain*/

/*phase 4 retrain detect and start procedure. returns vxx_event*/
/*any scrambled CC signals must be passed through this procedure*/
static int __fastcall CChCheckRetrain(v34hChan v34Hx) {
 VxxRxChan RxChan= vxxRx; int ret= 0;
  if (RxHsCnt<=1) RxDpskSr= 0u;
  /*retrain request check (AC detection)*/
  RxDpskSr<<= (card32)1u;
  if (((Pr_Im^ImVal)<0) && ((Pr_Re^ReVal)<0)) RxDpskSr|= (card32)1u;
  if (RxDpskSr==(card32)0xffffffffu) {
    Mes2("v34h. CCh retrain (request detected)")
    CCh_Retrain(v34Hx,0);
    /*report unready to CCh send and CCh receive state*/
    ret= (vxx_event_CRTR_OFF|vxx_event_CRTS_OFF);
  }/*if*/
  return ret;
}/*CChCheckRetrain*/


/*Primary Channel retain detection init*/
static void __fastcall PChSCheckRetrainInit(v34hChan v34Hx) {
 VxxRxChan RxChan; VxxTxChan TxChan;
  RxChan= vxxRx; TxChan= vxxTx;
  vxx_rx_Init(RxChan,600,RxCChCarrFreq,0,vxx_rx_spec_ResetEqualizer|vxx_rx_spec_SymbolRateEqualizer);
  vxx_rx_SetScaling(RxChan,TPam,EqHighMf,EqSlowMf,TP,0);
  vxx_rx_CorrectGain(RxChan,TPam,RxGainEstim);
  vxxRx->_Mod3= 12; /*once per symbol*/
  RxChan->_Car_Step+= (card32) 44739243; /*+75Hz=>phase shift is Pi/4 per symbol*/
  RxDpskSr=(card32)0xaaaaaaaau;
}/*PChSCheckRetrainInit*/

/*Primary Channel retain detection*/
static int __fastcall PChCheckRetrain(v34hChan v34Hx) {
 VxxRxChan RxChan= vxxRx; int ret=0;
  if (MeanAmpl<=(TPam>>2)) {
    RxDpskSr= (card32)0xaaaaaaaau;
  }else {
    RxDpskSr<<= (card32)1u;
    if (int_mul16(Pr_Re,ImVal)<int_mul16(Pr_Im,ReVal)) RxDpskSr|= (card32)1u;
    if ((RxDpskSr==0u) || (RxDpskSr==(card32)0xffffffffu)) ret= 1;
  }/*if*/
  return ret;
}/*PChCheckRetrain*/

/*Force Primary Channel retrain (request detected [source] or activate [recipient])*/
static void __fastcall PCh_Retrain(v34hChan v34Hx, int act) {
 VxxRxChan RxChan= vxxRx;
 VxxTxChan TxChan= vxxTx;

  Mes2Num1D("v34h. start of retrain. Active mode:", act)
  Txh1r= Txh1i= Txh2r= Txh2i= Txh3r= Txh3i= 0; /*tx precoder*/
  if (act) { /*retrain activate*/
    /*retrain in handshaking, decrease baud rate*/
    if      (RxBaudRate>baud_3200) { Rx_Caps[baud_3429]&= 0xf; Tx_Caps[baud_3429]&= 0xf; }
    else if (RxBaudRate>baud_3000) { Rx_Caps[baud_3200]&= 0xf; Tx_Caps[baud_3200]&= 0xf; }
    else if (RxBaudRate>baud_2400) { Rx_Caps[baud_3000]&= 0xf; Tx_Caps[baud_3000]&= 0xf; }
  }/*if*/
  if (SourceSide) {
    TxHsSeg= v34h_TxsZero; TxGo= v34h_TxsAB1; RxHsSeg= v34h_RxsINFO0;
  }else {
    TxHsSeg= v34h_TxrZero; TxGo= v34h_TxrAB1; RxHsSeg= v34h_RxrINFO0;
  }/*if*/
  TxHsCnt= 0; TxGoDelay= TxSamNum+ (card32)560u; /*70ms@8000Hz*/
  vxx_tx_SetPowerNorm1(TxChan,256,0);
  TxCp= 8192;
  vxx_rx_Init(RxChan,600,RxCChCarrFreq,0,vxx_rx_spec_ResetEqualizer);
  vxx_rx_SetAcceptor(RxChan,v34hd_Hs_Acceptor,(void*)v34Hx);
  vxx_rx_ResetPrecoderCoefficients(RxChan);
  vxx_rx_SetScaling(RxChan,TPam,1,1,TP,0);
  vxx_rx_CorrectGain(RxChan,TPam,RxGainEstim);
  SetInitTiming; fclr(Bit28_Sent);
  RxHsCnt= 0; RxChan->_Max_Re= RxChan->_Max_Im= 19; RxChan->_Mod3= 2;
  EFoff(vxx_EF_Enable_NWF|vxx_EF_Enable_NWF_Train|vxx_EF_Enable_Precode);
}/*PCh_Retrain*/


    /*** V34 HALF-DUPLEX RECEIVER. Frame decoders. ***/

/*INFO0_decoder, set rx/tx caps*/
void __fastcall v34_INFO0_decode(v34hChan v34Hx) {
 unsigned caps; card32 dl, dh;

  /*debugging output of the INFO0 structure*/
  dl= (unsigned)RxFrame[0]; dh= (unsigned)RxFrame[1];
  Mes1Num1D("v34h. INFO0. 2743 rx ",(dl>>12u)&1u)
  Mes1Num1D("v34h. INFO0. 2800 rx ",(dl>>13u)&1u)
  Mes1Num1D("v34h. INFO0. 3429 rx ",(dl>>14u)&1u)
  Mes1Num1D("v34h. INFO0. 3000 txl",(dl>>15u)&1u)
  Mes1Num1D("v34h. INFO0. 3000 txh",(dh>> 0u)&1u)
  Mes1Num1D("v34h. INFO0. 3200 txl",(dh>> 1u)&1u)
  Mes1Num1D("v34h. INFO0. 3200 txh",(dh>> 2u)&1u)
  Mes1Num1D("v34h. INFO0. 3429 tx ",(dh>> 3u)&1u)
  Mes1Num1D("v34h. INFO0. power   ",(dh>> 4u)&1u)
  Mes1Num1D("v34h. INFO0. sym diff",(dh>> 5u)&7u)
  Mes1Num1D("v34h. INFO0. CME     ",(dh>> 8u)&1u)
  Mes1Num1D("v34h. INFO0. bit25   ",(dh>> 9u)&1u)
  Mes1Num1D("v34h. INFO0. tx clock",(dh>>10u)&3u)
  Mes1Num1D("v34h. INFO0. bit28   ",(dh>>12u)&1u)

  /*decode INFO0 parameters, set caps*/
  /*2400*/
  Rx_Caps[baud_2400]= 0x30u|(unsigned)(baud_2400)|bps2caps(bit_21600);
  Tx_Caps[baud_2400]= 0x30u|(unsigned)(baud_2400)|bps2caps(bit_21600);

  /*3000*/ caps= Rx_Caps[baud_3000];
  if ((dl&((unsigned)bit15))&&(caps&0x10u)) caps|= 0x10u; else caps&= ~0x10u;
  if ((dh&((unsigned)bit0 ))&&(caps&0x20u)) caps|= 0x20u; else caps&= ~0x20u;
  if ((caps&0x30u)==0u) caps&= 0xfu;
  Rx_Caps[baud_3000]= caps;

  /*3200*/ caps= Rx_Caps[baud_3200];
  if ((dh&((unsigned)bit1))&&(caps&0x10u)) caps|= 0x10u; else caps&= ~0x10u;
  if ((dh&((unsigned)bit2))&&(caps&0x20u)) caps|= 0x20u; else caps&= ~0x20u;
  if ((caps&0x30u)==0u) caps&= 0xfu;
  Rx_Caps[baud_3200]= caps;

  /*3429*/
  if ((dl&((unsigned)bit14))==0) Tx_Caps[baud_3429]&= 0xfu;
  if ((dh&((unsigned)bit3 ))==0) Rx_Caps[baud_3429]&= 0xfu;

  TxRxBaudDiffs= (int)LBIR(RxFrame,21,3); /*max baud difference*/

}/*INFO0_decode*/


/*INFOh_decoder, set rx/tx caps*/
static void __fastcall INFOh_decode(v34hChan v34Hx) {
 int x;
 v34_baud_rates baud;
 unsigned bps, hcf, emf, caps;

  dBm_Red= (int)LBIR(RxFrame,12,3);
  Mes1Num1D("v34h. INFOh. reduce power [dBm] ",dBm_Red)

  TRNSize= (int)LBIR(RxFrame,15,7);
  Mes1Num1D("v34h. INFOh. len of TRN [ms]    ",TRNSize*35)

  hcf= LBIR(RxFrame,22,1);
  Mes1Num1D("v34h. INFOh. high carrier       ",hcf)

  emf= LBIR(RxFrame,23,4);
  Mes1Num1D("v34h. INFOh. prefilter          ",emf)

  x= (int)LBIR(RxFrame,27,3); baud= (v34_baud_rates)x;
  Mes1Num1D("v34h. INFOh. baud rate index    ",x)

  if (BIR(RxFrame,30)) { fclr(TxTrain4); }
  else                 { fset(TxTrain4); }
  Mes1Num1D("v34h. INFOh. TRN constell.(4/16)",((fon(TxTrain4))!=0))

  bps= (MaxBps[baud]>>1u)+1u;
  Mes1Num4D("v34h. INFOh. baud, crr, emf, bps",baud_sec[baud],hcf,emf,bps*2400)

  /*fill Tx_Caps*/
  caps= Tx_Caps[baud];
  caps&= 0xfu; if (hcf) caps|= 0x20u; else caps|= 0x10u;
  caps|= emf<<8u; caps|= bps<<12u;
  Tx_Caps[baud]= caps;
  /*select Tx BaudRate/carrier*/
  TxBaudRate= baud;
  TxBaudSec= baud_sec[baud];
  TxBitRate= caps2bps(Tx_Caps[baud]);
  if (TxBitRate>UserBitRateLimit) TxBitRate= UserBitRateLimit; /*user defined limit*/
  TxRateMask= TxUserRateMask&(unsigned)baud_rate_mask[baud];
  if (hcf) TxCarrierFreq= high_carrier[baud];
  else     TxCarrierFreq= low_carrier[baud];

  /*probing/ranging report*/
  Mes2("v34h. Probing/Ranging results in:")
  Mes2Num1D("v34h.   Tx Bauds   (Hz)",TxBaudSec)
  Mes2Num1D("v34h.   Tx Carrier (Hz)",TxCarrierFreq)
  Mes2Num1D("v34h.   Tx Speed  (bps)",bit_sec[TxBitRate])

  /*RTD calculation*/
  RxRTD= (RxRTD3600*((card32)TxBaudSec)+((card32)1800))/((card32)3600);
  /*size of TRN*/
  TRNSize*= _35ms_2_xT[baud];
  Mes2Num1D("v34h. TRNSize:",TRNSize);
}/*INFOh_decode*/


/*Decode MPh and select tx/rx parameters.
  Frame CRC assumed to be valid.
*/
static int __fastcall MPh_decode(v34hChan v34Hx) {
 unsigned rmask; int asymm,maxbr;
 v34_bit_rates br_maxbr;
  /*title*/
  Mes1("v34h. received MPh frame:")
  /*fields extraction*/
  /*max bit rate*/
  maxbr= (int)((unsigned)RxFrame[1]>>2u)&0xf;
  br_maxbr= (v34_bit_rates)((maxbr-1)<<1);
  /*rate mask*/
  rmask= (unsigned)RxFrame[2]&0x7fffu;
  /*v34 properties*/
  TxTrellis= (int)((unsigned)RxFrame[1]>>11u)&3;
  Mes1Num1D("v34h.    TxTrellis:",TxTrellis)
  if (RxFrame[1]&(unsigned short)bit13) fset(TxNonlinear);
  else                                  fclr(TxNonlinear);
  Mes1Num1D("v34h.    TxNonlinear:",(fon(TxNonlinear)!=0))
  if (RxFrame[1]&(unsigned short)bit14) fset(TxExpanded);
  else                                  fclr(TxExpanded);
  Mes1Num1D("v34h.    TxExpanded:",(fon(TxExpanded)!=0))
  /*precoder*/
  if (RxFrame[1]&1u) { /*type1*/
    Txh1r= (short)RxFrame[3]; Txh1i= (short)RxFrame[4];
    Txh2r= (short)RxFrame[5]; Txh2i= (short)RxFrame[6];
    Txh3r= (short)RxFrame[7]; Txh3i= (short)RxFrame[8];
    Mes1Num6D("v34h.    precoder:",Txh1r,Txh1i,Txh2r,Txh2i,Txh3r,Txh3i)
  }/*if*/
  /*control channel*/
  if (RxFrame[1]&(unsigned short)bit9) TxCChBitRate= 1; else TxCChBitRate= 0;
  if (RxFrame[2]&(unsigned short)bit15) {
    asymm= 1;
  } else {
    asymm= 0; RxCChBitRate= (TxCChBitRate&=RxCChBitRate);
  }/*if*/
  Mes1Num2D("v34h.    CntrCh RxBitRate,TxBitRate:",(RxCChBitRate+1)*1200,(TxCChBitRate+1)*1200)
  Mes1Num1D("v34h.    CntrCh asymm:",asymm)
  /*speed adjustment*/
  if (SourceSide) {
    Mes1Num2D("v34h.    WantedBitRate,TxBitRate:",bit_sec[TxBitRate],((unsigned)maxbr)*2400u)
    if (br_maxbr<TxBitRate) TxBitRate= br_maxbr;
    TxRateMask&=rmask;  TxBitRate= BestBps(TxRateMask,TxBitRate);
    Mes2Num1D("v34h. selected tx speed:",bit_sec[TxBitRate])
  } else {
    Mes1Num2D("v34h.    WantedBitRate,RxBitRate:",bit_sec[RxBitRate],((unsigned)maxbr)*2400u)
    if (br_maxbr<RxBitRate) RxBitRate= br_maxbr;
    RxRateMask&=rmask;  RxBitRate= BestBps(RxRateMask,RxBitRate);
    Mes2Num1D("v34h. selected rx speed:",bit_sec[RxBitRate])
    if (RxBitRate>RxBestBitRate) RxBestBitRate= RxBitRate;
  }/*if*/
  return 1;
}/*MPh_decode*/


    /*** V34 HALF-DUPLEX RECEIVER. Frame receivers. ***/

/*INFO0/INFOh receiver. Works at 3600. return code:
    <0 - intermediate
     0 - frame sync received
    >0 - frame received
       1 - CRC is valid
       2 - invalid
  Parameters: RxDataInd= -1, RxDataSize= frame length (with fill and sync).
first CRC bit= RxDataSize-16
*/
static int __fastcall INFO01_rx(v34hChan v34Hx) {
 VxxRxChan RxChan= vxxRx;
 int i, re, im, dp_re, dp_dv;
 int32 v,i32;

  /*input baseband signal processing*/
  re= ReVal; im= ImVal;

  /*slice to grid*/
  dp_dv= v34_Slicer(RxChan);
  SUM_SQ2(i,re,im);
  if (re<0) dp_re= -i; else dp_re= i;
  Dp_Re= dp_re; Dp_Im= 0;

  v= int_mul16(dp_re,im); i32= abs(v); i32= frac_mul32(i32,(int32)dp_dv,2);
  if (v<0) Carrier-= (card32)i32; else Carrier+= (card32)i32;

  /*phase inversion test - timing recovery*/
  RxDpskSr<<= (card32)1u;
  if ((re<0)&&(Pr_Re<0)) {
    /*left half of plane (PI) is marked by 1, right by 0*/
    RxDpskSr|= (card32)1u;
  }else if ((re^Pr_Re)<0) {
    /*Re sign change = bit boundary*/
    RxHsCnt3= 2;
  }/*if*/
  if (++RxHsCnt3>=6) RxHsCnt3= 0;
  if (RxHsCnt3) return -1; /*all intermediate points except bit middle are ignored*/

  /*accept bit*/
  RxDataSr<<= (card32)1u; /*shift received bits register*/
  if (MeanAmpl>500) { /*amplitude threshold to prevent noise demodulation*/
    if ((dp_re^RxCp)<0) RxDataSr|= (card32)1u; /*phase inversion means 1*/
  }else { /*assumed to be noise*/
    RxDataSr|= ((RxDataSr>>((card32)1u))^((card32)1u))&((card32)1u);
  }/*if*/
  RxCp= dp_re;

  /*received bit processing*/
  if (RxDataInd<0) { /*waiting for the sync*/
    if ((RxDataSr&((card32)0x7ffu))==((card32)0x772u)) { /*(111 0111 0010) sync is found*/
      RxDataInd= 12; return 0;
    }/*if*/
    return -1;
  }/*if*/
  BIS(RxFrame,RxDataInd,RxDataSr&((card32)1u));
  if (++RxDataInd>=RxDataSize) { /*CRC check*/
    RxDataInd= -1;
    Mes1Num4H("v34h. INFO frame",RxFrame[0],RxFrame[1],RxFrame[2],RxFrame[3])
    if (BitCRC(RxFrame,12,RxDataSize-12)) {
      Mes1("v34h. INFO 0/1 with invalid CRC") return 2;
    }else {
/*    if ((!CallSide)&&(dbg_)) { dbg_= 0; return 2; }*/
      return 1;
    }/*if*/
  }/*if*/
  return 0;
}/*INFO01_rx*/


/*MPh receiver. Contains slicer, diff decoder, etc.
  Parameters: RxDataInd= 0.
  Return code: described by MPrx_type
*/
typedef enum {
  MPhrx_empty,   /*intermediate state*/
  MPhrx_valid,   /*valid MP/CP frame received*/
  MPhrx_invalid, /*invalid (wrong CRC) frame received*/
  MPhrx_ones     /*long string of ones (E/SCR)*/
} MPhrx_type;

static MPhrx_type __fastcall MPh_rx(v34hChan v34Hx) {
 MPhrx_type rc;
 int i, re, im;
 unsigned data;
 unsigned short bt;
 VxxRxChan RxChan= vxxRx;

  /*slicer: x=n*256, where n= 0,1,3,5,...*/
  re= (abs(ReVal)+511)>>9; if (re<1) re= 1; else if (re>MaxRe) re= MaxRe;
  im= (abs(ImVal)+511)>>9; if (im<1) im= 1; else if (im>MaxIm) im= MaxIm;
  /*sliced values*/ i= 0;
  Odd_Re= re; Odd_Im= im;
  Dp_Re=TP; if (ReVal<0) { Dp_Re= -Dp_Re; i|= 4; }
  Dp_Im=TP; if (ImVal<0) { Dp_Im= -Dp_Im; i|= 8; }

  /*decision*/
  if (re>>1) i|= 1; if (im>>1) i|= 2; i= Dec16Point[i];

  /*decoder*/
  i&= 3; /*II-bits*/
  data= 4u|((unsigned)Dscrm24_02(&RxScrm,(unsigned)((i-RxCp+4)&3)));
  RxCp= i; /*prev point for diff decoder*/

  /*bit receiver*/ rc= MPhrx_empty;
  while (data>1u) {
    RxDataSr= (RxDataSr<<((card32)1u))|((card32)(data&1u)); data>>= 1u;
    if ((RxDataSr&((card32)0xfffffu))==((card32)0xfffffu)) return MPhrx_ones; /*20 ones - E or SCR signal*/
    if ((RxDataSr&((card32)0x3ffffu))==((card32)0x3fffeu)) {
      /*17 ones follwed by zero - frame sync sequence*/
      /*prepare to receive next frame*/
      RxDataInd= 1; RxBitLen= 1;
    }else if (RxDataInd>0) {
      /*data reception*/
      if (RxBitLen) { /*data rather then start bit*/
	bt= (unsigned short)bits16[RxBitLen-1];
	RxFrame[RxDataInd]&= ~((unsigned short)bt);
	if (RxDataSr&((card32)1u)) RxFrame[RxDataInd]|= ((unsigned short)bt);
      }/*if*/
      if (++RxBitLen>=17) {
	RxBitLen= 0;
	if (++RxDataInd>127) RxDataInd= 127;
	if (((RxDataInd==5)&&(!(RxFrame[1]&1)))||((RxDataInd==11)&&(RxFrame[1]&1))) {
	  /*MPh type0/type1 frame*/
	  RxDataSize= RxDataInd-1; rc= MPhrx_valid;
	  if (ByteCRC(&RxFrame[1],(RxDataSize<<1))) rc= MPhrx_invalid;
	}/*if*/
      }/*if*/
    }/*if*/
  }/*while*/
  return rc;
}/*MPh_rx*/



    /*** V34 HALF-DUPLEX RECEIVER. Signal receivers. ***/

/*point 0 rotations receiving*/
static void __fastcall P4_decision(v34hChan v34Hx) {
 VxxRxChan RxChan= vxxRx; unsigned r;
  v34_Slicer(RxChan);
  /*find 4-points decision*/
  if (ReVal<0) { /*left half of the complex plane*/
    if (ImVal<0) r= 2u; /*180*/ else r= 3u; /*270*/
  }else {        /*right half of the complex plane*/
    if (ImVal<0) r= 1u; /* 90*/ else r= 0u; /*  0*/
  }/*if*/
  Dp_Re= TP4Re[r]; Dp_Im= TP4Im[r];
  /*retrain request check*/
  RxDpskSr<<= (card32)1u;
  if ((int_mul16(Pr_Re,ImVal))<(int_mul16(Pr_Im,ReVal))) RxDpskSr|= (card32)1u;
}/*P4_decision*/

/*16-points traning receiving*/
static void __fastcall P16_decision(v34hChan v34Hx) {
 VxxRxChan RxChan= vxxRx;
 int abs_re,abs_im;
  v34_Slicer(RxChan);
  abs_re= abs(Dp_Re); abs_im= abs(Dp_Im);
  if (abs_re<=1280) abs_re=768; else abs_re=2304;
  if (abs_im<=1280) abs_im=768; else abs_im=2304;
  if (ReVal<0) Dp_Re= -abs_re; else Dp_Re= abs_re;
  if (ImVal<0) Dp_Im= -abs_im; else Dp_Im= abs_im;
  /*retrain request check*/
  RxDpskSr<<= (card32)1u;
  if (int_mul16(Pr_Re,ImVal)<int_mul16(Pr_Im,ReVal)) RxDpskSr|= (card32)1u;
}/*P16_decision*/

/*phase inversion detector, use 3 from 5 median filter*/
static int __fastcall IsPhaseInverse(v34hChan v34Hx) {
 int nl,nh;
  nl= (int)RxDpskSr; nl= OnesFrom5[nl&0x1f];
  nh= (int)RxDpskSr; nh= OnesFrom5[(nh>>5)&0x1f];
  if (((nl<2)&&(nh>3))||((nl>3)&&(nh<2))) return 1; else return 0;
}/*IsPhaseInverse*/

/*L-signal processor (our probing)*/
static void __fastcall ProcessReceivedL(v34hChan v34Hx, int L1) {
 PntrDftpcProperties tp;
  tp= &vxxRx->_dftc;
  if (L1) { Mes1("v34h. L1 values:") }
  else    { Mes1("v34h. L2 values:") }
  Mes1Num1D("v34h. L1/L2 0150:",tp->value[ 0])
  Mes1Num1D("v34h. L1/L2 0300:",tp->value[ 1])
  Mes1Num1D("v34h. L1/L2 0450:",tp->value[ 2])
  Mes1Num1D("v34h. L1/L2 0600:",tp->value[ 3])
  Mes1Num1D("v34h. L1/L2 0750:",tp->value[ 4])
  Mes1Num1D("v34h. L1/L2 0900:",tp->value[ 5])
  Mes1Num1D("v34h. L1/L2 1050:",tp->value[ 6])
  Mes1Num1D("v34h. L1/L2 1200:",tp->value[ 7])
  Mes1Num1D("v34h. L1/L2 1350:",tp->value[ 8])
  Mes1Num1D("v34h. L1/L2 1500:",tp->value[ 9])
  Mes1Num1D("v34h. L1/L2 1650:",tp->value[10])
  Mes1Num1D("v34h. L1/L2 1800:",tp->value[11])
  Mes1Num1D("v34h. L1/L2 1950:",tp->value[12])
  Mes1Num1D("v34h. L1/L2 2100:",tp->value[13])
  Mes1Num1D("v34h. L1/L2 2250:",tp->value[14])
  Mes1Num1D("v34h. L1/L2 2400:",tp->value[15])
  Mes1Num1D("v34h. L1/L2 2550:",tp->value[16])
  Mes1Num1D("v34h. L1/L2 2700:",tp->value[17])
  Mes1Num1D("v34h. L1/L2 2850:",tp->value[18])
  Mes1Num1D("v34h. L1/L2 3000:",tp->value[19])
  Mes1Num1D("v34h. L1/L2 3150:",tp->value[20])
  Mes1Num1D("v34h. L1/L2 3300:",tp->value[21])
  Mes1Num1D("v34h. L1/L2 3450:",tp->value[22])
  Mes1Num1D("v34h. L1/L2 3600:",tp->value[23])
  Mes1Num1D("v34h. L1/L2 3750:",tp->value[24])

  /*find prefilters and other caps*/
  if (L1==0) {
    Mes1Num2D("v34h. Am150,Am300:",Rs_Re[0],Rs_Re[1])
    Select_Rx_Caps(Rx_Caps,tp->value,Rs_Re[0],Rs_Re[1]);
    Mes1Num6H("v34h. Rx_Caps:",Rx_Caps[0],Rx_Caps[1],Rx_Caps[2],Rx_Caps[3],Rx_Caps[4],Rx_Caps[5])
    /*select rx baud rate and bit rate*/
    if       (Rx_Caps[baud_3429]&0xf000u) { /*3429 is enabled*/
      RxBaudRate= baud_3429; RxBaudSec= 3429;
    }else if (Rx_Caps[baud_3200]&0xf000u) { /*3200 is enabled*/
      RxBaudRate= baud_3200; RxBaudSec= 3200;
    }else if (Rx_Caps[baud_3000]&0xf000u) { /*3000 is enabled*/
      RxBaudRate= baud_3000; RxBaudSec= 3000;
    }else { /*2400 is enabled*/
      RxBaudRate= baud_2400; RxBaudSec= 2400;
    }/*if*/
    RxBitRate= MaxBps[RxBaudRate];
    RxBitRateLimit= BpsLimit(RxBaudRate,RxBitRate);
  }/*if*/
}/*ProcessReceivedL*/


/*S-signal processing service*/

/*mod 3 without division*/
static int __fastcall mod3(int x) {
  while (x< 3) x+= 3; while (x>=3) x-= 3; return x;
}/*mod3*/

/*Select best timing position (from 3 possible) and correct receiver gain.
  Receiver gain correction is used to facilitate AGC adaptation and prevent
  undesirable equalizer gain hints.
 */
static void __fastcall SetBestTiming(v34hChan v34Hx) {
 VxxRxChan RxChan;
 int i, j, a= 0, re, im= 0, Best= 0, BestAmpl, l, m, r;
 int32 a32;
  RxChan= vxxRx;
  /*find best time position*/
  j= Bind; BestAmpl= 0;
  for (i=0; i<3; i++) {
    re= Btrc[mod3(Bind-i)]; a= abs(re);
    if (a>BestAmpl) { BestAmpl= a; im= re; Best= i; }
  }/*for*/
  if (im>0) Best++; else if (im<0) Best--; Best= mod3(Best);
  i= mod3(Bind-Best); l= Btrc[mod3(i-1)]; m= Btrc[i]; r= Btrc[mod3(i+1)];
  switch (RxBaudRate) {
  default:
  case baud_2400: a32= 11001; break; /*(180*3*2048/(2*pi))>>4*/
  case baud_3000: a32= 10756; break; /*(176*3*2048/(2*pi))>>4*/
  case baud_3200: a32= 11001; break; /*(180*3*2048/(2*pi))>>4*/
  case baud_3429: a32= 11123; break; /*(182*3*2048/(2*pi))>>4*/
  }/*switch*/
  a32= a32*((int32)m)/((int32)BestAmpl); a32<<=(int32)4; j= (int)frac_rnd(a32,11);

  RxChan->_Int_Phase-= a32;

  Best-= 1; if (Best<0) Best+= 3;
  RxChan->_Mod3= 3; RxChan->_Cnt3= Best;
#if 0
  /*find gain correction*/
  BestAmpl= 0;
  for (i=0; i<3; i++) {
    j= (RxHsCnt-i)&7; re= Rs_Re[j]; im= Rs_Im[j]; j= (j-3)&7;
    SUM_SQ2(a,(Rs_Re[j]-re),(Rs_Im[j]-im)); /*distance*/
    if (a>BestAmpl) BestAmpl= a;
  }/*for*/
  vxx_rx_CorrectGain(RxChan,TP+TP,BestAmpl>>2);
#endif
}/*SetBestTiming*/

/*set S waiting mode*/
static void __fastcall InitWaitForS(v34hChan v34Hx) {
 VxxRxChan RxChan= vxxRx;
 int i;
  SetInitTiming;
  for (i=0; i<3; i++) Btrc[i]= 0; Bind= 0;
  Fill_int(Rs_Re,8,0); Fill_int(Rs_Im,8,0); RxHsCnt2= RxHsCnt3= 0; RxDataSize= 0;
}/*InitWaitForS*/

/*S-signal detector - find 6-points ellipsys on the complex plane*/
static int __fastcall WaitForS(v34hChan v34Hx) {
 VxxRxChan RxChan;
 int i, re, im, xx,yy;
  RxChan= vxxRx;
  /*store timing data*/
  if (++Bind>=3) Bind= 0;
  Btrc[Bind]= Btrc[Bind] - (Btrc[Bind]>>2) + (RxChan->_TimPhaseErr>>2);
  /*store point*/
  i= RxHsCnt&7; Rs_Re[i]= re= (ReVal<<2); Rs_Im[i]= im= (ImVal<<2);
  /*1 symbol difference (RxHsCnt2(Xdiff))*/ i= (RxHsCnt-3)&7;
  xx= re-Rs_Re[i]; yy= im-Rs_Im[i];
  RxHsCnt2+= ((abs(xx)+abs(yy))>>4)-(RxHsCnt2>>4);
  /*2 symbol difference (RxHsCnt3(Ydiff))*/ i= (RxHsCnt-6)&7;
  xx= re-Rs_Re[i]; yy= im-Rs_Im[i];
  RxHsCnt3+= ((abs(xx)+abs(yy))>>4)-(RxHsCnt3>>4);
  /*ellipsys detector*/
  if ((RxHsCnt2>125)&&((RxHsCnt2>>3)>RxHsCnt3)) { /*ellipsys?*/
    if (++RxDataSize>=62) {
      RxHsCnt2= RxHsCnt3= 0;
      SetBestTiming(v34Hx);
      return 1;
    }/*if*/
  }else { RxDataSize= 0;
  }/*if*/
  return 0;
}/*WaitForS*/

/*S-signal receiver. GoodEq - we have good (i.e. trained) equalizer.
  BM. The main purpose of this procedure - find S=>NS transition in the case
  when we have not trained equalizer. This is not a simple task when ISI
  is large. Invalid S=>NS transition detection results in lost of PP-based train.
 */
static int __fastcall S_rx(v34hChan v34Hx, int GoodEq) {
 VxxRxChan RxChan= vxxRx; int i,v,rc; int32 i32, v32;

  P4_decision(v34Hx);

  /*S-statistics*/
  if (GoodEq==0) {
    SUM_SQ2(v,ReVal-Pr_Re,ImVal-Pr_Im);
    RxHsCnt2= RxHsCnt2-(RxHsCnt2>>5)+(v>>5);
    SUM_SQ2(v,ReVal-Old_Re,ImVal-Old_Im);
    RxHsCnt3= RxHsCnt3-(RxHsCnt3>>5)+(v>>5);
    Rs_Im[3]= Rs_Im[2]; Rs_Im[2]= Rs_Im[1]; Rs_Im[1]= Rs_Im[0];
    if (v>(RxHsCnt2>>1)) Rs_Im[0]= v; else Rs_Im[0]= 0;
  }/*if*/

  /*0 or -90 rotation rather than slicer*/
  if (RxDpskSr&((card32)1u)) i= 0; else i= 3;
  Dp_Re= TP4Re[i]; Dp_Im= TP4Im[i]; Odd_Re= Odd_Im= 6;

  /*fast carrier recovery*/
  if ((RxHsCnt<=45)&&((i)||(GoodEq))) {
    v32= int_mul32((int_mul16(Dp_Re,ImVal)-int_mul16(Dp_Im,ReVal)),
		   (int32)Odd_Dv_Table[ind_25_25(6,6)]);
    i32= abs(v32);
    if (v32<0) Carrier-= (card32)i32; else Carrier+= (card32)i32;
  }/*if*/

  /*zero amplitude protection*/
  if ((RxHsCnt>45)&&(!GoodEq)) {
    if (i) EFon(vxx_EF_EnablePhaseDPLL);
    else   EFoff(vxx_EF_EnablePhaseDPLL);
  }/*if*/

  /*time dependend actions*/ rc= 0;
  if (RxHsCnt==16) {
    EFon(vxx_EF_EnableAgc); /*turn on AGC adaptation*/
    if (GoodEq==0) vxx_rx_SetSlowAgc(RxChan,1);
    else           vxx_rx_SetSlowAgc(RxChan,0);
  }else if (RxHsCnt==45) {
    if (GoodEq) EFon(vxx_EF_EnablePhaseDPLL); /*turn on carrier recovery*/
    RxChan->_Dp2= 0; MeanErr= 0u;
  }else if (RxHsCnt==70) {
    EFon(vxx_EF_EnableBecmDPLL); /*turn on timing recovery*/
    if (GoodEq) { SetPageStartTiming; }
  }else if (RxHsCnt>80) { /*wait for 180/270 (S=>NS transition)*/
    if (GoodEq) { /*we have trained equalizer, use rotation direction*/
      v= (int)(RxDpskSr&((card32)3u));
      if ((v==3)||(v==0)) { /*S=>NS found*/
	P4_decision(v34Hx); rc= 1;
      }/*if*/
    }else { /*large ISI, use heuristics*/
      v= (Rs_Im[1]-Rs_Im[2]); v=abs(v);
      if ((Rs_Im[1]>Rs_Im[0])&&(Rs_Im[2]>Rs_Im[3])&&((Rs_Im[1]-Rs_Im[0])>v)) {
	Dp_Re= TP4Re[2]; Dp_Im= TP4Im[2]; rc= 1;
      }/*if*/
    }/*if*/
  }/*if*/
  if (rc) EFon(vxx_EF_EnablePhaseDPLL|vxx_EF_EnableBecmDPLL);
  return rc;
}/*S_rx*/


	 /*** V34/V90 RECEIVER. Service. ***/

/*complex rotation*/
static void __fastcall rotate_complex(int *re, int *im, int angle) {
 int v,r,i,s,c;
  r= *re; i= *im;
  while (angle<0) angle+= 1024; angle&= 1023;
  s= int_sine(angle); angle= (angle+256)&1023;  c= int_sine(angle);
  v= r*c-i*s; *re= frac_rnd(v,14);
  v= r*s+i*c; *im= frac_rnd(v,14);
}/*rotate_complex*/


#if (USE_v34_PRECODER)
/*precoder estimation procedure returns max gain*/
static int __fastcall EstimatePrecoder(short *ph) {
 int j, w, re, im, r, i, min_gain, max_gain;
  min_gain= 16384; max_gain= 0;
  for (j=0; j<6; j++) {
    r= (int)ph[j]; r= abs(r);
    if (r>16384) {
      for (j=0; j<6; j++) ph[j]= 0; return 0;
    }/*if*/
  }/*for*/
  for (w=0; w<1024; w+= 16) {
    re= 16384; im= 0;
    for (j= 0; j<3; j++) {
      r= (int)ph[j+j]; i= (int)ph[j+j+1];
      rotate_complex(&r,&i,-w*(j+1));
      re+=r; im+= i;
    }/*for*/
    SUM_SQ2(r,re,im);
    if (r>= max_gain) max_gain= r;
    if (r<  min_gain) min_gain= r;
  }/*for*/
  if ((max_gain-min_gain)<200) {
    for (j=0; j<6; j++) ph[j]= 0; return 0;
  }/*if*/
  return max_gain;
}/*EstimatePrecoder*/
#endif

/*set v34 decoder parameters according to seleted rx parameters*/
static void __fastcall SetDecoderParameters(v34hChan v34Hx) {
 int i, j, m, v, g, iB, iK, iM, iL, iSWP, iP, iJ, iAMP, Amean;
 int32 Emean, m32;
 short ph[6];
 VxxRxChan RxChan= vxxRx;
 v34_baud_rates bauds;
 v34_bit_rates bits;

  /*extract parameters from data base*/
  bauds= RxBaudRate; bits= RxBitRate;
  iB=   (int)v34_data[bauds][bits].B; Rx_b= iB;
  iK=   (int)v34_data[bauds][bits].K;
  iSWP= (int)v34_data[bauds][bits].SWP;
  iJ=   (int)v34_J[bauds];
  iP=   (int)v34_P[bauds];
  iAMP= 0; /*no aux channel*/
  if (fon(RxExpanded)) { /*expanded constellation*/
    iM= (int)v34_data[bauds][bits].Es.M;
    iL= (int)v34_data[bauds][bits].Es.L;
    if (fon(RxNonlinear)) { /*expanded nonlinear scaling*/
      Emean= (int32)v34_data[bauds][bits].Es.Pav;
      Amean= (int) v34_data[bauds][bits].Es.Ane;
    }else { /*expanded non nonlinear scaling*/
      Emean= 0;
      Amean= (int)v34_data[bauds][bits].Es.Aav;
    }/*if*/
  }else {
    iM= (int)v34_data[bauds][bits].Ms.M;
    iL= (int)v34_data[bauds][bits].Ms.L;
    if (fon(RxNonlinear)) { /*unexpanded nonlinear scaling*/
      Emean= (int32)v34_data[bauds][bits].Ms.Pav;
      Amean= (int)v34_data[bauds][bits].Ms.Ane;
    }else { /*unexpanded non nonlinear scaling*/
      Emean= 0;
      Amean= (int)v34_data[bauds][bits].Ms.Aav;
    }/*if*/
  }/*if*/

  v34MeanAmpl= Amean; /*save mean amplitude for use as CD_OFF detection level*/

  v34_decode_init(&v34Dx,&RxScrm,iB,iK,iM,iL,iSWP,iP,iAMP,iJ,(TrellisEncoder)RxTrellis);

#if (USE_v34_PRECODER)
  /*read precoder coefficients*/
  EFoff(vxx_EF_Enable_NWF_Train);
  vxx_rx_GetPrecoderCoefficients(RxChan,ph);
  /*analyze precoder coefficients*/
  g= EstimatePrecoder(ph);
  if (g==0) { g= 16384;
    vxx_rx_ResetPrecoderCoefficients(RxChan);
    EFoff(vxx_EF_Enable_NWF|vxx_EF_Enable_NWF_Train);
  }/*if*/
#else
  Fill_short(ph,6,0); g= 16384;
#endif
  /*pass precoder coefficients to the decoder*/
  v34_decode_filter_init(&v34Dx,ph[0],ph[1],ph[2],ph[3],ph[4],ph[5]);
  /*set slicer parameters*/
  m= 1; i= (iL>>2); j= 0; /*find max Re/Im for current constellation*/
  while ((++j<=16)&&(--i>=0)) {
    if ((v=abs(coords[i<<1])) > m)     m= v;
    if ((v=abs(coords[(i<<1)+1])) > m) m= v;
  }/*while*/
  m32= int_mul16(m,g); m32+= (int32)8192; m= (int) frac_rnd(m32,14);
  m+= 2; m= (m+1)>>1;
  MaxRe= MaxIm= m;

  /*set QAM receiver*/
  vxx_rx_SetScaling(vxxRx,(Amean+2)>>2,EqWorkMf,1024,256,Emean);
  if (Emean) vxx_rx_NewEF(vxxRx,vxx_EF_EnableV34Nonlinear,0);

  SetScrmId(&RxScrm,UpperId);
  RxDataSize= (iP<<2)+37; /*2D points in data frame + Viterbi delay*/

}/*SetDecoderParameters*/

/*Control Channel startup procedure. Fsym= 7200 Hz. Detects Sh or PPh signals.
  Returns  1 if Sh detected,
	  -1 if PPh detected,
	   0 otherwise
 */
static int __fastcall WaitForShPPh(v34hChan v34Hx) {
 VxxRxChan RxChan= vxxRx;
 int i, re, im, xx,yy,best=0, p, c, n, ret=0;
 unsigned ui;

  if (RxHsCnt<=1) {
    /*set 12 times per symbol mode, restore equalizer, turn off all adjustments*/
    vxx_rx_Init(vxxRx,600,RxCChCarrFreq,0,vxx_rx_spec_ResetEqualizer|vxx_rx_spec_SymbolRateEqualizer);
    if (GoodSymEQ) vxx_rx_SetFIR(RxChan,(void *)SEQ_FIR_Re,(void *)SEQ_FIR_Im,SEQ_FIR_size);
    vxx_rx_SetScaling(RxChan,TPam,EqHighMf,EqSlowMf,TP,0);
    vxx_rx_CorrectGain(RxChan,TPam,RxGainEstim);
    Mod3= 0; RxHsCnt2= RxHsCnt3= 0; RxDataSr= 0;
    RxRaiseCnt=0; /*CD_ON counter*/
    CChSetInitTiming;
    for (i=0; i<12; i++) Btrc[i]= 0; Bind= 0;
    Fill_int(Rs_Re,32,0); Fill_int(Rs_Im,32,0);
    EFoff(vxx_EF_Enable_NWF|vxx_EF_Enable_NWF_Train|vxx_EF_Enable_Precode);
    EFoff(vxx_EF_DataMode|vxx_EF_EnableAgc|vxx_EF_EnableBecmDPLL|vxx_EF_EnablePhaseDPLL);
    EFoff(vxx_EF_EnableEqualize|vxx_EF_EnableFullEqualize|vxx_EF_FastErrorLimit);
  }/*if*/
  /*store timing data*/
  if (++Bind>=12) Bind= 0;
  Btrc[Bind]= Btrc[Bind] - (Btrc[Bind]>>2) + (RxChan->_TimPhaseErr>>2);
  /*fill buffer*/
  re= ReVal<<2; im= ImVal<<2;
  i= RxHsCnt&31; Rs_Re[i]= re; Rs_Im[i]= im; /*store point*/
  if (RxHsCnt<24) return 0; /*first 24 points just fill buffer*/
  if (RxHsCnt2>=0) { /*wait for Sh or PPh*/
    /*1-st symbol difference (RxHsCnt2(Xdiff))*/ i= (RxHsCnt-12)&31;
    xx= re-Rs_Re[i]; yy= im-Rs_Im[i];
    RxHsCnt2+= ((abs(xx)+abs(yy))>>2)-(RxHsCnt2>>2);
    /*2-nd symbol difference (RxHsCnt3(Ydiff))*/ i= (RxHsCnt-24)&31;
    xx= re-Rs_Re[i]; yy= im-Rs_Im[i];
    RxHsCnt3+= ((abs(xx)+abs(yy))>>2)-(RxHsCnt3>>2);
    if ((RxHsCnt2>125) && ((RxHsCnt2>>3)>RxHsCnt3)) RxDataSr++; /*ellipsys?*/
    else                                            RxDataSr= 0u;
    if (RxDataSr>(card32)(12*6)) { /*more than 6 symbols of Sh*/
      RxMes("v34h. Sh detected");
      RxHsCnt3= 0; /*use this counter for 6 symbols of Sh skipping*/
      RxHsCnt2= -2; ui= ((unsigned)RxHsCnt)&31u;
      for (i=0; i<12; i++) {
	SUM_SQ2(xx,(Rs_Re[ui]-Rs_Re[(ui-12)&31]),(Rs_Im[ui]-Rs_Im[(ui-12)&31]));
	if (xx>best) best=xx;
	ui=(ui-1)&31u;
      }/*for*/
    }/*if*/
    /*CD ON but not Sh => PPh probably*/
    if (MeanAmpl<(TPam>>1))  { RxRaiseCnt=0;
    }else if ((++RxRaiseCnt)>=(12*12)) { /*more than 12 symbols*/
      RxMes("v34h. PPh detected");
      RxHsCnt2= RxHsCnt3= -1;
      MeanErr= 0u;
    }/*if*/
  }else if (RxHsCnt2== -2) { /*skip 3 symbols of */
    if (++RxHsCnt3>=(12*4)) {
      RxHsCnt2= -1; RxHsCnt3= 1; /*report about Sh detection*/
    }/*if*/
  }else { /*Sh or PPh detected => timing recovery*/
    /*after 12 symbols (we work at 12 points per symbol)*/
    p= Bind-1; if (p<0) p+= 12;  /*previous point*/
    c= Bind;                     /*current point*/
    n= Bind+1; if (n>=12) n-= 12;/*next point*/
    p= Btrc[p]; c= Btrc[c]; n= Btrc[n];
    if ((p<0)&&(n>0)&&(abs(c)<abs(p))&&(abs(c)<abs(n))) {
      /*cross section found*/
      ret= RxHsCnt3; RxHsCnt2= RxHsCnt3= 0;
      RxChan->_Cnt3= 5; RxChan->_Mod3= 12; /*goto 1 point per symbol*/
      /*vxx_rx_CorrectGain(RxChan,TPam,RxHsCnt1);*/ /*correct gain*/
      /*SetLockupTiming;*/
    }/*if*/
  }/*if*/
  return ret;
}/*WaitForShPPh*/

/*Sh-signal receiver.
  Notes: ~7 symbols of Sh used by Sh-detector; AGC(fast),BECM(4) switched ON
  in Sh-detector*/
int __fastcall Sh_rx(v34hChan v34Hx) {
 VxxRxChan RxChan= vxxRx; int i,v,ret; int32 v32, i32;

  P4_decision(v34Hx); ret= 0;

  /*0 or -90 rotation rather than slicer*/
  if (RxDpskSr&((card32)1u)) i= 0; else i= 3;
  Dp_Re= TP4Re[i]; Dp_Im= TP4Im[i]; Odd_Re= Odd_Im= 6;

  if (RxHsCnt>2) {
    if (RxHsCnt==3) vxx_rx_SetSlowAgc(RxChan,0);
    v= (int)(RxDpskSr&((card32)3u));
    if (((RxHsCnt>8)&&((v==3)||(v==0)))||(RxHsCnt>=20)) {
      /*S=>NS found or timer is elapsed*/
      EFon((vxx_EF_EnablePhaseDPLL|vxx_EF_EnableBecmDPLL));
      P4_decision(v34Hx); MeanErr= 0u;
      ret= 1;
    }/*if*/
    /*fast carrier recovery*/
    if ((RxHsCnt&1)||(RxHsCnt>7)) {
      v32=int_mul32((int_mul16(Dp_Re,ImVal)-int_mul16(Dp_Im,ReVal)),
		    (int32)Odd_Dv_Table[ind_25_25(6,6)]);
      i32= abs(v32);
      if (v32<0) Carrier-= (card32)i32; else Carrier+= (card32)i32;
    }/*if*/
  }/*if*/
  return ret;
}/*Sh_rx*/

/*control channel data receiver. return vxx_event*/
static int __fastcall CChData_rx(v34hChan v34Hx) {
 int i, q, re, im, ret= 0;
 VxxRxChan RxChan= vxxRx;

  /*slicer: x=n*256, where n= 0,1,3,5,...*/
  re= (abs(ReVal)+511)>>9; if (re<1) re= 1; else if (re>MaxRe) re= MaxRe;
  im= (abs(ImVal)+511)>>9; if (im<1) im= 1; else if (im>MaxIm) im= MaxIm;
  /*sliced values*/ i= 0;
  Odd_Re= re; Odd_Im= im;
  Dp_Re= ((re+re-1)<<8); if (ReVal<0) { Dp_Re= -Dp_Re; i|= 4; }
  Dp_Im= ((im+im-1)<<8); if (ImVal<0) { Dp_Im= -Dp_Im; i|= 8; }
  /*decision*/
  if (re>>1) i|= 1; if (im>>1) i|= 2; i= Dec16Point[i];
  /*decoder*/
  if (!RxCChBitRate) { /*4-ponts constellation*/
    i&= 3; /*II-bits*/
    PutNbits(&RxScrm,(card32)((i-RxCp+4)&3),2u);
    RxCp= i; /*prev point for diff decoder*/
  }else { /*16-points constellation*/
    q= i&12; i&= 3;   /*QQ and II bits*/
    PutNbits(&RxScrm,(card32)(((i-RxCp+4)&3)|q),4u);
    RxCp= i;          /*prev point for diff decoder*/
  }/*if*/
  /*"is wrong quality" test*/
  if (MeanErr>(130*16)) RxRaiseCnt++;
  else if ((RxRaiseCnt-=2)<0) RxRaiseCnt= 0;
  if (RxRaiseCnt>=(300)) {
    CCh_Retrain(v34Hx,1); GoodSymEQ= 0;
    /*report unready to CCh send and CCh receive state*/
    ret= (vxx_event_CRTR_OFF|vxx_event_CRTS_OFF);
  }/*if*/
  ret|= CChCheckRetrain(v34Hx);
  return ret;
}/*CChData_rx*/



     /*** V34 HALF-DUPLEX RECEIVER. Data reception. ***/

/*data mode QAM receiver acceptor*/
static int __fastcall v34hd_Data_Acceptor(VxxRxChan RxChan){
 int wdt, re, im, are, aim, i;
 v34hChan v34Hx;
  v34Hx= (v34hChan)RxChan->_AcceptorChan; /*get v34 channel descriptor*/

  /*slicer: x=n*256, where n= 0,1,3,5,...,37*/
  are= abs(ReVal);
  re= (are+511)>>9; if (re<1) re= 1; else if (re>MaxRe) re= MaxRe;
  aim= abs(ImVal);
  im= (aim+511)>>9; if (im<1) im= 1; else if (im>MaxIm) im= MaxIm;
  /*sliced values*/
  Odd_Re= re; Odd_Im= im;
  if (Odd_Re<Odd_Im) { Odd_Re= im; Odd_Im= re; }
  if (Odd_Re>24) {
    Odd_Im+= (Odd_Re-24); Odd_Re= 24;
    if (Odd_Im>24) Odd_Im= 24;
  }/*if*/
  Dp_Re= ((re+re-1)<<8);
  if (ReVal<0) { Dp_Re= -Dp_Re; are= -are; }
  Dp_Im= ((im+im-1)<<8);
  if (ImVal<0) { Dp_Im= -Dp_Im; aim= -aim; }

  /*v34 decoder*/
  wdt= v34_decode(&v34Dx,are>>1,aim>>1,0);

  RxHsCnt++;
  if (RxHsSeg==v34h_RxrB1) {
    /*B1=scrambled ones receiving, RxDataSize = length of B1*/
    if ((RxHsCnt&31)==0) {
      Mes1Num2D("v34h. B1. quality:",MeanErr>>4,Tsum>>((int32)TK2))
    }/*if*/
    Tsum= tsum; /*timing offset*/
    if (RxHsCnt>=RxDataSize) {
      /*end of B1 - goto data user data reception*/
      Mes2("v34h. start of data reception")
      NewRxState(v34h_RxrData);
      EFon(vxx_EF_EnableEqualize);        /*unlock equalizer train*/
      vxx_rx_SetSlowAgc(RxChan,1);        /*turn on normal (slow) AGC mode*/
      RxHsCnt2= 0; RxHsCnt3= 0;           /*CD_OFF counter*/
      RxHsCnt= RxDataInd= RxDataSize= 0;  /*reset counters*/
      MyMeanErr= MeanErr;                 /*init MyMeanErr by MeanErr*/
      RxBitRateLimit= BpsLimit(RxBaudRate,MaxBps[RxBaudRate]);
      SetOutBitStream(&RxScrm,Line2User); /*switch scrambler stream to user*/
      ResetScrmOutputStream(&RxScrm,0);   /*reset scrambler bit stream*/
      return vxx_event_RTR_ON;            /*report ready to receive state*/
    }/*if*/

  }else {

    /*if CD ON then MeanError smoothing*/
    if (RxHsCnt3==0) MyMeanErr= MyMeanErr-(MyMeanErr>>6u)+(MeanErr>>6u); /*smoothed error*/

    RxHsCnt2++;
    if (RxHsCnt2<400) Tsum= tsum;
    if (RxHsCnt2==400) { SetPageFinalTiming; }
    if (RxHsCnt2<=(RxBaudSec>>2)) RxDataSize= (int)MyMeanErr; /*startup error*/

    /*data reception*/
    if (RxHsCnt>=(RxBaudSec>>1)) { RxHsCnt= 0;
      Mes1Num2D("v34h. quality:",(MeanErr>>4),Tsum>>((int32)TK2))
      if ((RxHsCnt3==0)&&(MeanErr<(150*16))) { /*CD_ON and good enough quality*/
	/*save equalizer and Tsum*/
	vxx_rx_SaveFIR(RxChan,(void*)EQ_FIR_Re,(void*)EQ_FIR_Im,&EQ_FIR_size);
	GoodEQ= 1; tsum= Tsum;
      }/*if*/
    }/*if*/

    /*CD ON/OFF detection*/
    if ((MeanAmpl<<3u)>=(unsigned)v34MeanAmpl) {
      RxHsCnt3=0;
    }else if ((++RxHsCnt3)>=34) { /*10ms-14ms of silence*/
      Mes2Num2D("v34h. PPh CD OFF. AverErr,BegErr:",MyMeanErr>>4u,RxDataSize>>4)
      /*quality estimation and CCh handshaking selection...*/
      CChHsSeg= v34h_CChrResync; /*default is normal CCh scenario (between pages)*/
      if ((RxDataSize>(140*16)) || (MyMeanErr>(145*16))) {
	/*"wrong quality" test gave "yes"*/
	if (RxBitRate>MinBps[RxBaudRate]) {
	  /*current bit rate isn't minimal one, fallback*/
	  Mes2("v34h. wrong quality, goto CCh restart")
	  i= ((int)RxBitRate)-2; if (i<0) i= 0;
	  RxBitRate= RxBitRateLimit= (v34_bit_rates)i;
	  CChHsSeg= v34h_CChrRestart;
	}else { /*fallback impossible, retrain*/
	}/*if*/
      }else if ((MyMeanErr<(75*16))&&(RxDataSize<(100*16))) {
	/*"good quality" test*/
	RxBitRateLimit= BpsLimit(RxBaudRate,BestBps(RxRateMask,MaxBps[RxBaudRate]));
	if ((RxBitRate<RxBitRateLimit)&&(RxBitRate<UserBitRateLimit)) {
	  Mes2("v34h. good quality, goto CCh restart")
	  RxBitRate= (v34_bit_rates)((int)RxBitRate+2);
	  if (RxBitRate>RxBestBitRate) RxBestBitRate= RxBitRate;
	  CChHsSeg= v34h_CChrRestart;
	}/*if*/
      }/*if*/
      if (CChHsSeg==v34h_CChRTrnAct) { NewRxState(v34h_RxrAltPPh); }
      else                           { NewRxState(v34h_RxrShPPh); }

      vxx_rx_SetAcceptor(vxxRx,v34hd_Hs_Acceptor,(void*)v34Hx);
      return vxx_event_RTR_OFF; /*report unready to receive state*/

    }/*if*/
  }/*if*/
  return 0;
}/*v34hd_Data_Acceptor*/


    /*** V34 HALF-DUPLEX RECEIVER. Handshaking. ***/

static int __fastcall v34hd_Hs_Acceptor(VxxRxChan RxChan) {
 int ret,i; int32 i32, v32;
 v34hChan v34Hx;
 PntrDftpcProperties tp;

  v34Hx= (v34hChan)RxChan->_AcceptorChan; /*get v34 channel descriptor*/
  tp= &RxChan->_dftc;
  RxHsCnt++; ret= 0;

  switch (RxHsSeg) {
  /*** SOURCE phase2 (symbol rate= 3600 or 600)***/
  case v34h_RxsINFO0: /*INFO0r then AB1r receiving, Fb=3600*/
    if (RxHsCnt<=1) {
      RxDataInd= -1; RxDpskSr= RxDataSr= (card32)0x5555555u;
      RxDataSize= 45; /*size of INFO0 (recipient) = 45*/
    }/*if*/
    i= INFO01_rx(v34Hx);
    /*RxDpskSr - bit=half of plane (at 3600Hz)*/
    /*RxDataSr - bit=same/other half of plane (at 600Hz)*/
    /*RxDataInd- number of bit within INFO0 (-1 - outside INFO0)*/
    if ((i<0)&&(RxDataInd<0)&&((RxDataSr&((card32)0xffff))==0u)&&
	((RxDpskSr==zeroes_32)||(RxDpskSr== ones_32))) {
      /*we have 16bit=26.7ms of pure carrier (probably ABr)*/
      if (Rx_Caps[baud_2400]) {
	/*we have valid INFO0r followed by AB*/
	mtbegin(1)
	  mtstr("v34h. RxsINFO0=>RxsAB1, RxHsCnt,RxDpskSr")
	  mtdwordD(RxHsCnt) mtdwordH(RxDpskSr)
	mtend
	/*reset roundtrip delay counter*/
	RxRTD3600= RxRTD= 0;
	/*switch transmitter*/
	if (TxHsSeg<=v34h_TxsINFO0_n) {
	  TxGo= v34h_TxsAB1; /*to AB1*/
	  /*INFO0 remainder in 3600bps view, used for RTD3600 correction*/
	  RxRTD= (card32)((TxDataSize-TxDataInd)*6);
	} else if (TxHsSeg>v34h_TxsAB1) {
	  NewTxState(v34h_TxsAB1);
	} else { /*TxHsseg==v34h_TxsAB1*/
	  RxRTD3600=(card32)(TxHsCnt*6);
	}/*if*/
	/*switch receiver*/
	NewRxState(v34h_RxsAB1);
	/*turn on 1200 or 2400 Hz tone and power harmonics estimation*/
	RxHsAmpl= 0; DftpcConstructor(tp);
	if (CallSide) DftpcSetFreq50Hz(tp,48); /*2400*/
	else          DftpcSetFreq50Hz(tp,24); /*1200*/
	EFon(vxx_EF_EnableDft);
      }else {
	/*ABr before INFO0r or INFO0r was corrupted*/
	/*switch transmitter to transmit INFO0 continuously*/
	TxGo= v34h_TxEmpty; /*clear TxGo*/
	if (TxHsSeg==v34h_TxsINFO0_1st) TxHsSeg= v34h_TxsINFO0_n;
	if (TxHsSeg>v34h_TxsINFO0_n) { TxHsSeg= v34h_TxsINFO0_n; TxHsCnt= 0; }
      }/*if*/
    }else if (i==1) {
      /*valid INFO0r received*/
      mtbegin(1)
	mtstr("v34h. RxsINFO0 valid. RxHsCnt,INFO0:")
	mtdwordD(RxHsCnt) mtwordH(RxFrame[0]) mtwordH(RxFrame[1]) mtwordH(RxFrame[2])
      mtend
      if (BIR(RxFrame,28)) {
	/*INFO0 witn bit28 - our INFO0 received, switch transmitter to TxAB1*/
	if (fon(Bit28_Sent)) {
	  TxGo= v34h_TxsAB1;
	}else if (TxHsSeg>v34h_TxsINFO0_n) {
	  TxHsSeg= v34h_TxsINFO0_n; TxHsCnt= 0;
	}/*if*/
      }else if (Rx_Caps[baud_2400]) {
	/*several INFO0r - our INFO0 not received correctly, repeat INFO0*/
	RxMes("v34h. n-nd INFO0 received")
	TxGo= v34h_TxEmpty;
	if (TxHsSeg==v34h_TxsINFO0_1st) TxHsSeg= v34h_TxsINFO0_n;
	if (TxHsSeg>v34h_TxsINFO0_n) { TxHsSeg= v34h_TxsINFO0_n; TxHsCnt= 0; }
      }else {
	/*normal INFO0 received*/
	RxMes("v34h. 1-st INFO0 received")
      }/*if*/
      v34_INFO0_decode(v34Hx);
    }else if (i==2) {
      /*corrupted INFO0r received, nothing to do*/
      RxMes("v34h. RxsINFO0 invalid")
    }/*if*/
    break;
  case v34h_RxsAB1: /*wait for the phase inversion, Fb=3600*/
    ++RxRTD3600;
    if (RxHsAmpl==0) RxHsAmpl= (int)frac_rnd(tp->value[0],2); /*A/B tone estimation*/
    if (INFO01_rx(v34Hx)>=0) {
      /*INFOr once more? Return to INFO0 exchange*/
      RxMes("v34h. RxsAB1=>RxsINFO0 (>1INFO0)") NewRxState(v34h_RxsINFO0);
    }else if (IsPhaseInverse(v34Hx)) {
      /*AB1=>NAB1 detected*/
      /*set internal delay*/
      SndRcvBalance= TxSamNum-RxSamNum+RxBlockOffset+_DmdBlockSize;
      if (SndRcvBalance<MaxSndRcvBalance) SndRcvBalance= MaxSndRcvBalance;
      mtbegin(1)
	mtstr("v34h. RxsAB1=>RxsNAB1. RxHsCnt,RxDpskSr,TxHsSeg,SndRcvBalance:")
	mtdwordD(RxHsCnt) mtdwordH(RxDpskSr)
	mtdwordD(TxHsSeg) mtdwordD(SndRcvBalance)
      mtend
      /*roundtrip estimation*/
      RxRTD3600-=RxRTD; /*correction*/
      RxRTD600=  (RxRTD3600* _600_div_3600)>>((card32)10u); /*same in 1/600 sec*/
      RxRTD8000= (RxRTD3600*_8000_div_3600)>>((card32)10u); /*same in 1/8000 sec*/
      Mes1Num3D("v34h. round-trip delay (3600,600,8000)",RxRTD3600,RxRTD600,RxRTD8000)
      /*switch receiver*/
      NewRxState(v34h_RxsNAB1);
      RxDataSr= 0u; if (RxDpskSr&1u) RxDpskSr= ones_32; else RxDpskSr= zeroes_32;
      /*force ABs1=>NABs1 transition in Tx*/
      TxGo= v34h_TxsNAB1;
      TxGoDelay= RxSamNum+SndRcvBalance;
    }/*if*/
    break;
  case v34h_RxsNAB1: /*skip 10ms of NAB1r and wait for the AB2r, Fb=3600*/
    INFO01_rx(v34Hx);
    if (RxHsAmpl==0) RxHsAmpl= (int)frac_rnd(tp->value[0],2); /*A/B tone estimation*/
    if ((RxHsCnt<30)&&(RxDataSr)&&(RxDpskSr!= zeroes_32)&&(RxDpskSr!= ones_32)) {
      /*we are receiving something strange (not pure tone), restart phase2*/
      RxMes("v34h. RxsNAB1=>RxsINFO (no AB tone)")
      if (TxHsSeg!=v34h_TxsINFO0_n) { TxHsSeg= v34h_TxsINFO0_n; TxHsCnt= 0; }
      NewRxState(v34h_RxsINFO0);
      EFoff(vxx_EF_EnableDft);
    }else if (RxHsCnt>=36) { /*after 10ms of NAB1r*/
      RxMes("v34h. RxsNAB1=>RxsAB2Wait")
      /*prepare analyzer to detect A(1200Hz tone) or B(2400Hz tone)*/
      DftpcConstructor(tp);
      if (CallSide) {
	DftpcSetFreq50Hz(tp,47); /*2350*/
	DftpcSetFreq50Hz(tp,48); /*2400*/
	DftpcSetFreq50Hz(tp,49); /*2450*/
      }else {
	DftpcSetFreq50Hz(tp,23); /*1150*/
	DftpcSetFreq50Hz(tp,24); /*1200*/
	DftpcSetFreq50Hz(tp,25); /*1250*/
      }/*if*/
      EFon(vxx_EF_EnableDft);
      NewRxState(v34h_RxsAB2);
    }/*if*/
    break;
  case v34h_RxsAB2: /*wait for AB2r tone, Fb=3600*/
    if (TxHsSeg>=v34h_TxsL2) {
      /*B2 detector*/ i32= tp->value[1]>>((int32)1);
      if ((i32>(int32)RxHsAmpl)&&(i32>tp->value[0])&&(i32>tp->value[2])) {
	RxMes("v34h. RxsAB2Wait=>RxsAB2=>RxsINFOhWait") NewRxState(v34h_RxsINFOh);
	EFoff(vxx_EF_EnableDft);
	TxGo= v34h_TxsAB2; TxGoDelay= RxSamNum+SndRcvBalance;
      }/*if*/
    }/*if*/
    if (TxHsCnt>=9864) { /*2700ms+40ms(transmission delay)+RoundTrip(!?)*/
      RxMes("v34h. RxsAB2Wait=>RxsAB1 (2700ms over), force Tx to TxsAB1")
      EFoff(vxx_EF_EnableDft);
      NewRxState(v34h_RxsINFO0); /*wait for AB1r*/
      NewTxState(v34h_TxsAB1);
    }/*if*/
    break;
  case v34h_RxsINFOh: /*wait for INFOh, Fb=3600*/
    if (RxHsCnt<=1) {
      RxDataInd= -1; RxDpskSr= RxDataSr= (card32)0x5555555u;
      RxDataSize= 47; /*size of INFOh = 47*/
    }else if (RxHsCnt>7200) { /*2000ms + RoundTrip(!?)*/
      NewRxState(v34h_RxsAB2); EFon(vxx_EF_EnableDft);
    }/*if*/
    i= INFO01_rx(v34Hx);
    if (i==1) { /*correct INFOh*/
      RxMes("v34h. RxsINFOh=>RxsPh3")
      TxGo= v34h_TxsZero; TxGoDelay= RxSamNum+SndRcvBalance;
      INFOh_decode(v34Hx); NewRxState(v34h_RxsPh3);
    }else if (i==2) { /*invalid CRC*/
      RxMes("v34h. RxsINFOh=>??? (INFOh with invalid CRC)")
    }/*if*/
    break;

  /*** RECIPIENT phase2 (symbol rate= 3600 or 600)***/
  case v34h_RxrINFO0: /*INFO0s then AB1, Fb=3600*/
    if (RxHsCnt<=1) {
      RxDataInd= -1; RxDpskSr= RxDataSr= (card32)0x5555555u; RxDataSize= 45;
    }/*if*/
    i= INFO01_rx(v34Hx);
    /*RxDpskSr - bit=half of plane (at 3600Hz)*/
    /*RxDataSr - bit=same/other half of plane (at 600Hz)*/
    /*RxDataInd- number of bit within INFO0 (-1 - outside INFO0)*/
    if ((i<0)&&(RxDataInd<0)&&((RxDataSr&((card32)0xffffu))==0u)&&
	((RxDpskSr== zeroes_32)||(RxDpskSr== ones_32)) ) {
      /*we have 16bit=26.7ms of pure carrier (probably AB1s)*/
      if (Rx_Caps[baud_2400]) {
	/*we have correct INFO0s followed by AB*/
	mtbegin(1)
	  mtstr("v34h. RxrINFO0=>RxrAB1, RxHsCnt,RxDpskSr")
	  mtdwordD(RxHsCnt) mtdwordH(RxDpskSr)
	mtend
	/*switch Tx*/
	if (TxHsSeg<=v34h_TxrINFO0_n) TxGo= v34h_TxrAB1; /*to AB1r*/
	if (TxHsSeg>v34h_TxrAB1) NewTxState(v34h_TxrAB1);
	/*switch Rx*/
	NewRxState(v34h_RxrAB1);
	/*prepare harmonics estimation*/
	RxHsAmpl= 0; DftpcConstructor(tp);
	if (CallSide) DftpcSetFreq50Hz(tp,48);/*2400*/
	else          DftpcSetFreq50Hz(tp,24);/*1200*/
	DftpcSetFreq50Hz(tp, 3); /*150*/
	DftpcSetFreq50Hz(tp, 6); /*300*/
	EFon(vxx_EF_EnableDft);
      }else {
	/*B before INFO0s or INFO0s was corrupted*/
	/*switch transmitter to transmit INFO0 continuously*/
	TxGo= v34h_TxEmpty;
	if (TxHsSeg==v34h_TxrINFO0_1st) TxHsSeg= v34h_TxrINFO0_n;
	if (TxHsSeg>v34h_TxrINFO0_n) { TxHsSeg= v34h_TxrINFO0_n; TxHsCnt= 0; }
      }/*if*/
    }else if (i==1) {
      /*valid INFO0s received*/
      mtbegin(1)
	mtstr("v34h. INFO0s valid. RxHsCnt,INFO0s:")
	mtdwordD(RxHsCnt) mtwordH(RxFrame[0]) mtwordH(RxFrame[1]) mtwordH(RxFrame[2])
      mtend
      if (BIR(RxFrame,28)) {
	/*INFO witn bit28: our INFO0 was received correctly*/
	if (fon(Bit28_Sent)) {
	  TxGo= v34h_TxrAB1;
	}else if (TxHsSeg>v34h_TxrINFO0_n) {
	  TxHsSeg= v34h_TxrINFO0_n; TxHsCnt= 0;
	}/*if*/
      }else if (Rx_Caps[baud_2400]) {
	/*several INFO0s, continue to send INFO0r*/
	Mes1("v34h. n-nd INFO0s")
	TxGo= v34h_TxEmpty;
	if (TxHsSeg==v34h_TxrINFO0_1st) TxHsSeg= v34h_TxrINFO0_n;
	if (TxHsSeg>v34h_TxrINFO0_n) { TxHsSeg= v34h_TxrINFO0_n; TxHsCnt= 0; }
      }else {
	/*normal 1-st INFO0*/
	RxMes("v34h. 1-st INFO0s received")
      }/*if*/
      v34_INFO0_decode(v34Hx);
    }else if (i==2) {
      /*corrupted INFO0s received, nothing to do*/
      RxMes("v34h. Rx invalid INFO0")
    }/*if*/
    break;
  case v34h_RxrAB1: /*wait for the AB1s/NAB1s or next INFO0s, Fb=3600*/
    ++RxRTD3600;

    if (RxHsAmpl==0) { /*read harmonics values*/
      RxHsAmpl= (int) frac_rnd(tp->value[0],2);
      Rs_Re[0]= (int)tp->value[1]; Rs_Re[1]= (int)tp->value[2];
    }/*if*/

    if (RxHsCnt<=1) {
      RxHsCnt2=0x7fff;
    }else if (RxHsCnt>=RxHsCnt2) {/*2000ms after ABr/NABr transmission*/
      RxMes("v34h. RxrNAB1Wait=>RxrAB1Wait (2000ms timeout)");
      NewRxState(v34h_RxrINFO0);
      NewTxState(v34h_TxrAB1);
    }/*if*/

    if (INFO01_rx(v34Hx)>=0) {
      /*INFOc once more? Return to INFO0 exchange*/
      RxMes("v34h. RxrAB1=>RxrINFO0 (INFO0s received again)")
      NewRxState(v34h_RxrINFO0); TxGo= v34h_TxrINFO0_n;
    }else if (IsPhaseInverse(v34Hx)) {
      /*AB1s=>NAB1s found, force NAB1r=>670ms*/
      mtbegin(1)
	mtstr("v34h. RxrAB1=>RxrNAB1. RxHsCnt,RxDpskSr:")
	mtdwordD(RxHsCnt) mtdwordH(RxDpskSr)
      mtend
      /*roundtrip estimaton*/
      RxRTD600=  (RxRTD3600* _600_div_3600)>>((card32)10u); /*same in 1/600 sec*/
      RxRTD8000= (RxRTD3600*_8000_div_3600)>>((card32)10u); /*same in 1/8000 sec*/
      Mes1Num3D("v34h. round-trip delay (3600,600,8000)",RxRTD3600,RxRTD600,RxRTD8000)
      NewRxState(v34h_RxrNAB1);
      TxGo= v34h_Txr670; TxGoDelay= RxSamNum+SndRcvBalance;
      RxDataSr= 0u; if (RxDpskSr&1u) RxDpskSr= ones_32; else RxDpskSr= zeroes_32;
    }/*if*/

    if ((TxGo==v34h_TxEmpty) && (TxHsSeg==v34h_TxrAB1)) {
      /*force AB1r=>NAB1r transition, set internal delay*/
      SndRcvBalance= TxSamNum-RxSamNum+RxBlockOffset+_DmdBlockSize;
      if (SndRcvBalance<MaxSndRcvBalance) SndRcvBalance= MaxSndRcvBalance;
      Mes1Num2D("v34h. RxrAB1. RxHsCnt, SndRcvBalance:",RxHsCnt,SndRcvBalance)
      /*go to the next state*/
      TxGo= v34h_TxrNAB1; TxGoDelay= RxSamNum+SndRcvBalance;
      RxHsCnt2= RxHsCnt+7200;  /*2000ms+RoundTrip(!?)*/
      /*reset roundtrip delay counter*/
      RxRTD3600= 0;
    }/*if*/
    break;
  case v34h_RxrNAB1: /*skip 10 mlsec of NAB1s, Fb=3600*/
    INFO01_rx(v34Hx);
    if (RxHsAmpl==0) { /*read harmonics values*/
      RxHsAmpl= (int) frac_rnd(tp->value[0],2);
      Rs_Re[0]= (int)tp->value[1]; Rs_Re[1]= (int)tp->value[2];
    }/*if*/
    if ((RxHsCnt<30)&&(RxDataSr)&&(RxDpskSr!= zeroes_32)&&(RxDpskSr!= ones_32)) {
      /*we are receiving something strange (not pure tone), restart phase2*/
      RxMes("v34h. RxrNAB1=>RxrINFO (no AB tone)")
	  if (TxHsSeg!=v34h_TxrINFO0_n) { TxHsSeg= v34h_TxrINFO0_n; TxHsCnt= 0; }
      NewRxState(v34h_RxrINFO0); EFoff(vxx_EF_EnableDft);
    }else if (RxHsCnt>=36) {
      RxMes("v34h. RxrNAB1=>RxrL1") NewRxState(v34h_RxrL1);
    }/*if*/
    break;
  case v34h_RxrL1: /*160 mlsec of L1, Fb=600*/
    if (RxHsCnt<=1) { RxChan->_Mod3= 12; /*to 600 sym/sec*/
      /*set Goertzel 150 Hz grid to investigate L1*/
      DftpcConstructor(tp); EFon(vxx_EF_EnableDft);
      for (i=3; i<=75; i+= 3) DftpcSetFreq50Hz(tp,i);
    }else if (RxHsCnt>=96) { /*96=160 mlsec at 600 sym/sec*/
      RxMes("v34h. RxrL1=>RxrL2") NewRxState(v34h_RxrL2);
    }else { /*L1 investigation*/
      if (RxHsCnt==80) ProcessReceivedL(v34Hx,1);
    }/*if*/
    break;
  case v34h_RxrL2:
    if (RxHsCnt<150) { /*L2 investigation*/
      if (RxHsCnt==100) {
	ProcessReceivedL(v34Hx,0); SetRxParameters(v34Hx);
	TRNSize= _LenTRN35ms*_35ms_2_xT[RxBaudRate];
      }/*if*/
    }else if (RxHsCnt==150) {
      /*150=250mlsec*/
      RxChan->_Mod3= 2; /*to 3600 sym/sec*/
      DftpcConstructor(tp); EFon(vxx_EF_EnableDft);
      if (CallSide) {
	DftpcSetFreq50Hz(tp,47); /*2350*/
	DftpcSetFreq50Hz(tp,48); /*2400*/
	DftpcSetFreq50Hz(tp,49); /*2450*/
      }else {
	DftpcSetFreq50Hz(tp,23); /*1150*/
	DftpcSetFreq50Hz(tp,24); /*1200*/
	DftpcSetFreq50Hz(tp,25); /*1250*/
      }/*if*/
    }else if (RxHsCnt>=(150+8100)) {
      /* 2000ms(timeout)+670ms(tx pause)-10ms(rx NBA1s)-160ms(rx L1)+RoundTrip(!?)
	 250ms (150 symbols) received at 600bps
	 other 2250ms (8100 symbols) +RoundTrip (!?) received at 3600bps
      */
      EFoff(vxx_EF_EnableDft);
      RxMes("v34h. RxrL2=>Wait70msPause (timeout)") NewRxState(v34h_RxrAB2);
      TxGo= v34h_TxrINFOh; TxGoDelay= RxSamNum+SndRcvBalance;
    }else { /*waiting for the sAB2 */
      i32= frac_rnd(tp->value[1],1);
      if ((i32>(int32)RxHsAmpl)&&(i32>tp->value[0])&&(i32>tp->value[2])) {
	EFoff(vxx_EF_EnableDft);
	RxMes("v34h. RxrL2=>RxrAB2") NewRxState(v34h_RxrAB2);
	TxGo= v34h_TxrINFOh;
	TxGoDelay= RxSamNum+SndRcvBalance+(card32)200; /*+25ms at 8000Hz*/
      }/*if*/
    }/*if*/
    break;
  case v34h_RxrAB2: /*wait for 70ms pause at 3600 sym/sec*/
    if (RxHsCnt<=1) {
      RxHsCnt3= 0; RxHsCnt2= 36; /*10ms*/
    }/*if*/
    if (MeanAmpl>=(TPam>>1))  { RxHsCnt3=0;
    }else if ((++RxHsCnt3)>=RxHsCnt2) {
      RxMes("v34h. RxrAB2=>RxrPh3 (signal drop)") NewRxState(v34h_RxrPh3);
    }/*if*/
    break;

  /*** SOURCE phase3 (symbol rate= 600Hz)***/
  case v34h_RxsPh3:
    if (RxHsCnt<=1) {
      PChSCheckRetrainInit(v34Hx); RxHsCnt2= 0;
    }/*if*/
    if ((RxHsCnt2==0) && (TxHsSeg==v34h_TxsTRN)) RxHsCnt2=1;
    if ((RxHsCnt2==1) && ((TxHsSeg==v34h_TxsZero)||(TxHsSeg>=v34h_TxsPPh))) {
      RxMes("v34h. Ph3=>Control Channel Startup");
      NewRxState(v34h_RxrShPPh);
    }/*if*/
    if (PChCheckRetrain(v34Hx)) { /*retrain request detected*/
      RxMes("v34h. Primary Channel retrain request detected");
      PCh_Retrain(v34Hx,0);
    }/*if*/
    break;

  /*** RECIPIENT phase3 (symbol rate= 3*Fs or Fs)***/
  case v34h_RxrPChResync: /*primary channel startup*/
  case v34h_RxrPh3:       /*waiting for the S, Fb=3Fs*/
    if (RxHsCnt<=1) { /*init to 3*symbol_rate*/
      vxx_rx_Init(RxChan,RxBaudSec,RxCarrierFreq,0,vxx_rx_spec_ResetEqualizer);
      vxx_rx_CorrectGain(RxChan,TPam,RxGainEstim); /*restore gain*/
      InitWaitForS(v34Hx); Mod3= 0; RxDataInd= 0; /*S waiting mode*/
      /*restore equalizer*/
      if (GoodEQ) vxx_rx_SetFIR(RxChan,(void*)EQ_FIR_Re,(void*)EQ_FIR_Im,EQ_FIR_size);

      if (RxHsSeg==v34h_RxrPh3) { /*initial primary channel startup*/
	Mes2Num1D("v34h. Phase3. WaitForS. Rx baud:",RxBaudSec)
	vxx_rx_SetScaling(RxChan,TPam,EqHighMf,EqSlowMf,TP,0);
      }else { /*primary channel restart*/
	Mes2Num1D("v34h. PChResync. WaitForS. Rx baud:",RxBaudSec)
	vxx_rx_SetScaling(RxChan,TPam,EqWorkMf,EqWorkMf,TP,0);
#if (USE_v34_PRECODER)
	/*turn on NWF and restore precoder coefficients*/
	EFon(vxx_EF_Enable_NWF);
	EFoff(vxx_EF_Enable_Precode|vxx_EF_Enable_NWF_Train);
	vxx_rx_SetPrecoderCoefficients(RxChan,(short*)prcdr);
#endif
      }/*if*/
    }else {
      if (WaitForS(v34Hx)) { /*S found*/
	RxMes("v34h. WaitForS=>RxrS")
	NextRxState(v34h_RxrPChResync,v34h_RxrSpcr,v34h_RxrS);
      }/*if*/
      if (RxHsCnt>(RxBaudSec*6)) PCh_Retrain(v34Hx,1);
    }/*if*/
    break;

  case v34h_RxrS:    /*S before train*/
    if (S_rx(v34Hx,0)) {
      RxMes("v34h. RxrS=>RxrNS")
      NewRxState(v34h_RxrNS); RxHsCnt= 3; SetTiming1;
    }/*if*/
    break;
  case v34h_RxrSpcr: /*S before next page*/
    Tsum= tsum;
    if (S_rx(v34Hx,1)) {
      RxMes("v34h. RxrS=>RxrNS")
      NewRxState(v34h_RxrNSpcr); RxHsCnt= 1;
    }/*if*/
    break;

  case v34h_RxrNSpcr: /*NS before next page*/
    Tsum= tsum;
  case v34h_RxrNS:    /*NS before train*/
    P4_decision(v34Hx);
    if (RxHsCnt>=16) {
      RxMes("v34h. RxrNS=>RxrPP")
      NextRxState(v34h_RxrNS,v34h_RxrPP,v34h_RxrPPpcr);
    }/*if*/
    break;

  case v34h_RxrPP: /*PP-signal before train*/
    if ((RxHsCnt&31)==1) {
      Mes1Num2D("v34h. PP train quality",MeanErr>>4,Tsum>>((int32)TK2))
    }/*if*/
    v34_Slicer(RxChan);
    i= (int)PP_sequence[RxHsCnt-1]; Dp_Re= PP_Re[i]; Dp_Im= PP_Im[i];
    if (RxHsCnt==15) { /*start equalizer train*/
      EFon(vxx_EF_EnableEqualize|vxx_EF_EnableFullEqualize|vxx_EF_FastErrorLimit);
    }else if (RxHsCnt>=288) { /*end of PP*/
      RxMes("v34h. RxrPP=>RxrTRN")
      NewRxState(v34h_RxrTRN);
    }/*if*/
    break;

  case v34h_RxrPPpcr: /*PP before next page*/
    /*we start PP reception with large timing error and hence gain error*/
    /*we must support fast timing recovery mode and fast AGC mode*/
    Tsum= tsum;
    if ((RxHsCnt&31)==1) {
      Mes1Num2D("v34h. PP train quality",MeanErr>>4,Tsum>>((int32)TK2))
    }/*if*/
    v34_Slicer(RxChan);
    i= (int)PP_sequence[RxHsCnt-1]; Dp_Re= PP_Re[i]; Dp_Im= PP_Im[i];
    if (RxHsCnt==10) {
      SetPageInterimTiming1; /*next timing recovery mode*/
    }else if (RxHsCnt==200) {
      vxx_rx_SetSlowAgc(RxChan,1); /*normal AGC mode*/
      SetPageInterimTiming2; /*next timing recovery mode*/
    }else if (RxHsCnt>=288) { /*end of PP*/
      RxMes("v34h. RxrPP=>RxrB1")
      NewRxState(v34h_RxrB1);
      SetDecoderParameters(v34Hx);
      EFon(vxx_EF_Enable_Precode);
      vxx_rx_ToDataMode(RxChan);
      /*BM. Some modems transmit E and B1 signals at slightly different power.
	To save our equalizer we temporary disable equalizer training and
	enable fast AGC adaptation.
      */
      vxx_rx_SetSlowAgc(RxChan,0);
      EFoff(vxx_EF_EnableEqualize);
      vxx_rx_SetAcceptor(vxxRx,v34hd_Data_Acceptor,(void*)v34Hx);
      /*set descrambler*/
      SetOutBitStream(&RxScrm,(OutputStream_t) EmptyBitReceiver);
      ResetScrm(&RxScrm,0);
      ResetScrmOutputStream(&RxScrm,0);
    }/*if*/
    break;

  case v34h_RxrTRN: /*3 sec of 4/16-points TRN*/
    if (fon(RxTrain4)) P4_decision(v34Hx); else P16_decision(v34Hx);
    if ((RxHsCnt&127)==0) {
      Mes1Num2D("v34h. TRN train quality",MeanErr>>4,Tsum>>((int32)TK2))
    }/*if*/

    MyMeanErr= MyMeanErr-(MyMeanErr>>4u)+(MeanErr>>4u); /*smoothed err*16*/
    if ((RxHsCnt>4000)&&(RxHsCnt<6600)) tsum= tsum - (tsum>>9) + (Tsum>>TK2);

    if (RxHsCnt<=1) {
      /*initial startup*/
      MyMeanErr= 0u; RxHsCnt3=0; RxHsCnt2=36; /*limit: 10ms of silence*/
#if 0
    }else if (RxHsCnt==10) {
      /*turn on equalizer train*/
      EFon(vxx_EF_EnableEqualize|vxx_EF_EnableFullEqualize|vxx_EF_FastErrorLimit);
#endif
    }else if (RxHsCnt==1500) {
      /*gain is stable, set normal AGC mode*/
      vxx_rx_SetSlowAgc(RxChan,1);
      EFon(vxx_EF_Enable_NWF);
    }else if (RxHsCnt==4000) {
      /*timing error is small, set next timing mode,         */
      /*intermediate  equalizer train mode, turn on NWF train*/
      vxx_rx_SetScaling(RxChan,TPam,EqSlowMf,EqSlowMf,TP,0);
      SetTiming2;
      EFon(vxx_EF_Enable_NWF_Train);
    }else if (RxHsCnt==5000) {
      /*final train mode*/
      vxx_rx_SetScaling(RxChan,TPam,EqWorkMf,EqWorkMf,TP,0);
    }else if (RxHsCnt==6600) {
      /*final timing recovery mode*/
      SetTiming3;
      /*reset cumulated timing error if small enough*/
      i= (tsum>>9); i= abs(i); if (i<5) { Tsum= 0; /*TK2= 0;*/ }
    }else if (RxHsCnt==(TRNSize-100)) { /*end of TRN*/
      /*save timing*/
      SetTiming4; tsum= Tsum;
      /*save equalizer*/ GoodEQ=1;
      vxx_rx_SaveFIR(RxChan,(void*)EQ_FIR_Re,(void*)EQ_FIR_Im,&EQ_FIR_size);
      /*save NWF (precoder)*/
#if (USE_v34_PRECODER)
      vxx_rx_GetPrecoderCoefficients(RxChan,(short*)prcdr);
#endif
      /*turn off adaptations*/
      EFoff(vxx_EF_Enable_NWF_Train);
      EFoff(vxx_EF_FastErrorLimit|vxx_EF_EnableEqualize|vxx_EF_EnableFullEqualize);
      EFoff(vxx_EF_EnableAgc|vxx_EF_EnableBecmDPLL|vxx_EF_EnablePhaseDPLL);
      /*select best possible bit rate*/
      i= frac_mul16(MyMeanErr,TrainMeanErrNorm,10);
      RxBitRate= SelectBestBitRate(v34Hx,i);
      Mes2Num3D("v34h. Training completed. RxHsCnt,tsum,RxBitRate:",RxHsCnt,Tsum>>TK2,bit_sec[RxBitRate])

    }else if (RxHsCnt>(TRNSize-100)) {
      /*wait for the signal drop*/
      if ((MeanAmpl<<1u)>=(unsigned)Train_Ampl) {
	RxHsCnt3= 0;
      }else if ((++RxHsCnt3)>=RxHsCnt2) {
	RxMes("v34h. RxrTRN=>Control Channel Startup")
	NewRxState(v34h_RxrShPPh);
      }/*if*/
    }/*if*/
    break;

    /*** SOURCE Primary Channel Resync and Data modes ***/
  case v34h_RxsData: /*receiver in the page transmission mode*/
    if (RxHsCnt<=1) {
      CChHsSeg= v34h_CChVoid;
    }else if ((TxHsSeg==v34h_TxsData) && (CChHsSeg==v34h_CChVoid)) {
      /*select scenario*/
      CChHsSeg= v34h_CChsResync;PChSCheckRetrainInit(v34Hx);
    }else if (((TxHsSeg==v34h_TxsZero)||(TxHsSeg>=v34h_TxsSh)) &&
	       (CChHsSeg!=v34h_CChVoid)) {
      RxMes("v34h. RxsData=>Control Channel Resync")
      switch (CChHsSeg) {
      case v34h_CChsStartUp:  /*NO break;*/
      case v34h_CChsResync: NewRxState(v34h_RxsShPPh); break;
      default: break;
      }/*switch*/
    }/*if*/
    if (PChCheckRetrain(v34Hx)) { /*retrain request detected*/
      RxMes("v34h. Primary Channel retrain request detected");
      PCh_Retrain(v34Hx,0);
    }/*if*/
    break;

    /*** SOURCE & RECIPIENT Control Channel Startup, Resync, Restart and Retrain ***/
  case v34h_RxsAC: /*AC receiving*/
  case v34h_RxrAC:
    P4_decision(v34Hx);
    if (RxHsCnt<=1) {
      EFoff(vxx_EF_EnableEqualize|vxx_EF_EnableFullEqualize|vxx_EF_FastErrorLimit);
      EFon((vxx_EF_EnablePhaseDPLL|vxx_EF_EnableBecmDPLL));
      /*restore old possibly good equalizer*/
      vxx_rx_SetFIR(RxChan,(void*)SEQ_FIR_Re,(void*)SEQ_FIR_Im,SEQ_FIR_size);
    }else if (RxHsCnt==3) {
      EFon(vxx_EF_EnableAgc);
      vxx_rx_SetSlowAgc(RxChan,0);
    }else if (RxHsCnt==48) { /*80ms*/
      RxCp=0;
      vxx_rx_SetSlowAgc(RxChan,1);
      if  (SourceSide) { NewTxState(v34h_TxsPPh); }
      else             { NewTxState(v34h_TxrPPh); }
    }else if (RxHsCnt>48) {
      if (ReVal<0) { if (ImVal<0) i=2; else i=1; }
      else         { if (ImVal<0) i=3; else i=0; }
      RxDataSr= (RxDataSr<<((card32)2u))|(card32)((i-RxCp)&3); RxCp=i;
      if (RxDataSr==(card32)0x1cb61cb6u) { /* Data=>PPh(2 periods)*/
	RxMes("v34h. RxCChData=>RxPPh");
	NextRxState(v34h_RxsAC,v34h_RxsPPh,v34h_RxrPPh);
      }/*if*/
    }/*if*/
    break;
  case v34h_RxsShPPh: /*wait for Sh or PPh signals (Fsym=6*600)*/
  case v34h_RxrShPPh:
    if ((i=WaitForShPPh(v34Hx))!=0) { /*Sh or PPh found*/
      if (i<0) { /*PPh rather than Sh*/
	Mes2("v34h. WaitForSh(PPh)=>RxPPh");
	NextRxState(v34h_RxsShPPh,v34h_RxsPPh,v34h_RxrPPh);
	switch (CChHsSeg) {
	case v34h_CChsResync: CChHsSeg= v34h_CChsRestart;  break;
	case v34h_CChrRestart: CChHsSeg= v34h_CChrStartUp; /*NO break;*/
	case v34h_CChrResync:  CChHsSeg= v34h_CChrStartUp; /*NO break;*/
	case v34h_CChrStartUp:
	  TxGo= v34h_TxrPPh; TxGoDelay= RxSamNum+SndRcvBalance;
	  break;
	default: break;
	}/*switch*/
      }else { /*Sh*/
	Mes2("v34h. WaitForSh(PPh)=>RxSh");
	NextRxState(v34h_RxsShPPh,v34h_RxsSh,v34h_RxrSh);
      }/*if*/
    }/*if*/
    break;

  case v34h_RxsSh:  /*receive Sh and wait for NSh (Fsym=600)*/
  case v34h_RxrSh:
    if (RxHsCnt<3) MeanErr= 0u;
    if (Sh_rx(v34Hx)) {
      RxMes("v34h. RxSh=>RxNSh");
      NextRxState(v34h_RxsSh,v34h_RxsNSh,v34h_RxrNSh);
      switch (CChHsSeg) {
      case v34h_CChrRestart:
	TxGo= v34h_TxrPPh; TxGoDelay= RxSamNum+SndRcvBalance;  break;
      case v34h_CChrResync:
	TxGo=v34h_TxrSh; TxGoDelay= RxSamNum+SndRcvBalance;    break;
      case v34h_CChsResync:
	TxGo= v34h_TxsE;
	TxGoDelay= RxSamNum+SndRcvBalance+ALTlimit; /*120T @ 8000Hz*/
	break;
      default: break;
      }/*switch*/
    }/*if*/
    if (RxHsCnt>=(3*600)) CCh_Retrain(v34Hx,1);  /*more than 3 sec*/
    break;

  case v34h_RxsNSh: /*skip 8 points of NSh (Fsym=600)*/
  case v34h_RxrNSh:
    P4_decision(v34Hx);
    if (RxHsCnt>=8) {
      RxMes("v34h. RxNSh=>RxALT")
      vxx_rx_SetSlowAgc(RxChan,1);
      if (CChHsSeg==v34h_CChrRestart) { NewRxState(v34h_RxrAltPPh); }
      else { NextRxState(v34h_RxsNSh,v34h_RxsALT,v34h_RxrALT); }
    }/*if*/
    break;

  case v34h_RxsPPh:  /*receive PPh (Fsym=600)*/
  case v34h_RxrPPh:
    P4_decision(v34Hx);
    if (RxHsCnt<3) {
      MeanErr= 0u;
    }else if (RxHsCnt==10) {
      EFon(vxx_EF_EnableBecmDPLL);
    }else if (RxHsCnt==18) {
      EFon((vxx_EF_EnablePhaseDPLL|vxx_EF_EnableEqualize|vxx_EF_EnableFullEqualize|vxx_EF_FastErrorLimit));
      RxMes("v34h. RxPPh=>RxALT")
      NextRxState(v34h_RxsPPh,v34h_RxsALT,v34h_RxrALT);
      switch (CChHsSeg) {
      case v34h_CChsStartUp:
	TxGo= v34h_TxsMPh;
	TxGoDelay= RxSamNum+SndRcvBalance+ALTlimit; /*120T @ 8000Hz*/
	break;
      case v34h_CChsRestart:
	TxGo= v34h_TxsPPh; TxGoDelay= RxSamNum+SndRcvBalance; break;
      case v34h_CChRTrnPas:
	if (SourceSide) TxGo= v34h_TxsMPh; else TxGo= v34h_TxrMPh;
	TxGoDelay= RxSamNum+SndRcvBalance+ALTlimit; /*120T @ 8000Hz*/
	break;
      default: break;
      }/*switch*/
    }else { /*fast carrier rotate*/
      if (RxHsCnt==3) { EFon(vxx_EF_EnableAgc); vxx_rx_SetSlowAgc(RxChan,0); }
      v32=int_mul32((int_mul16(Dp_Re,ImVal)-int_mul16(Dp_Im,ReVal)),
		    (int32)Odd_Dv_Table[ind_25_25(Odd_Im,Odd_Re)]);
      i32= abs(v32); if (v32<0) Carrier-= (card32)i32; else Carrier+= (card32)i32;
    }/*if*/
    break;

  case v34h_RxsXxPPh: /*wait and Rx PPh after CCh bad data*/
  case v34h_RxrXxPPh:
    v34_Slicer(RxChan);
    if (RxHsCnt<=1) {
      EFoff(vxx_EF_EnableEqualize|vxx_EF_EnableFullEqualize|vxx_EF_FastErrorLimit);
      EFon(vxx_EF_EnablePhaseDPLL|vxx_EF_EnableBecmDPLL);
      /*restore old possibly good equalizer*/
      vxx_rx_SetFIR(RxChan,(void *)SEQ_FIR_Re,(void *)SEQ_FIR_Im,SEQ_FIR_size);
    }else if (RxHsCnt==48) { /*80ms*/
      RxCp=0;
    }else if (RxHsCnt>48) {
      if (ReVal<0) { if (ImVal<0) i=2; else i=1;}
      else         { if (ImVal<0) i=3; else i=0;}
      RxDataSr= (RxDataSr<<((card32)2u))|(card32)((i-RxCp)&3); RxCp=i;
      if (RxDataSr==(card32)0x1cb61cb6u) { /* Data=>PPh(2 periods)*/
	RxMes("v34h. RxCChData=>RxPPh")
	NextRxState(v34h_RxsXxPPh,v34h_RxsPPh,v34h_RxrPPh);
	TxGo= v34h_TxsPPh; /*no difference (s) or (r) => see Txs(r)AC;*/
	TxGoDelay= RxSamNum+SndRcvBalance+(card32)213; /*16T*/
	EFon(vxx_EF_EnableAgc); vxx_rx_SetSlowAgc(RxChan,0);
      }/*if*/
    }/*if*/
    break;

  case v34h_RxrAltPPh: /*wait PPh after ALT, RxPPh, RxALT2 (Fsym=600)*/
    P4_decision(v34Hx);
    if (ReVal<0) { if (ImVal<0) i=2; else i=1;}
    else         { if (ImVal<0) i=3; else i=0;}
    RxDataSr= (RxDataSr<<((card32)2u))|(card32)((i-RxCp)&3); RxCp=i;

    if (RxHsCnt<=1) {
      RxHsCnt2= -1; RxCp=0; RxDataSr=0;
    }else if (RxHsCnt==16) {
      vxx_rx_SetSlowAgc(RxChan,1);
      EFon(vxx_EF_EnableEqualize|vxx_EF_EnableFullEqualize|vxx_EF_FastErrorLimit);
    }/*if*/
    if ((RxHsCnt2<0) && (RxDataSr==(card32)0x1cb61cb6u)) { /* ALT=>PPh(2 periods)*/
      RxMes("v34h. RxrALT=>RxrPPh (CCh restart)")
      RxHsCnt2++;
    }else if (RxHsCnt2>=0) {
      if (++RxHsCnt2==16) { /*end of PPh*/
	if (CChHsSeg==v34h_CChrRestart) {
	  TxGo= v34h_TxrMPh;
	  TxGoDelay= RxSamNum+SndRcvBalance+ALTlimit; /*120T @ 8000Hz*/
	}/*if*/
      }else if (RxHsCnt2==32) { /*length_of_PPh+min_length_of_ALT*/
	NewRxState(v34h_RxrMPh);
      }/*if*/
    }/*if*/
    CChCheckRetrain(v34Hx);
    break;

  case v34h_RxsALT:
  case v34h_RxrALT:
    if (RxHsCnt<=1) { ResetScrm(&RxScrm,0); RxDataSr= 0u; }
    MPh_rx(v34Hx);
    if (RxHsCnt>=16) {
      if (GoodSymEQ) {  /*after Sh/NSh*/
	vxx_rx_SetSlowAgc(RxChan,1);
	EFon((vxx_EF_EnableEqualize|vxx_EF_EnableFullEqualize|vxx_EF_FastErrorLimit));
      }/*if*/
      Mes1Num3D("v34h. RxALT=>RxMPh(RxE). RxHsCnt,train quality:",RxHsCnt,MeanErr>>4,Tsum>>((int32)TK2))
      switch (CChHsSeg) {
      case v34h_CChsRestart: /*NO break;*/
      case v34h_CChsStartUp: NewRxState(v34h_RxsMPh); break;
      case v34h_CChrStartUp: NewRxState(v34h_RxrMPh); break;
      case v34h_CChsResync:  NewRxState(v34h_RxsE);   break;
      case v34h_CChrResync:  NewRxState(v34h_RxrE);   break;
      case v34h_CChRTrnAct:
      case v34h_CChRTrnPas:  NextRxState(v34h_RxsALT,v34h_RxsMPh,v34h_RxrMPh); break;
      default: break;
      }/*switch*/
    }/*if*/
    CChCheckRetrain(v34Hx);
    break;

  case v34h_RxsMPh:
  case v34h_RxrMPh:
    if (RxHsCnt<=1) RxDataInd= 0;
    if ((RxHsCnt&63)==1) {
      Mes1Num3D("v34h. RxMPh RxHsCnt,quality:",RxHsCnt,MeanErr>>4,Tsum>>((int32)TK2))
    }/*if*/
    switch (MPh_rx(v34Hx)) {
    case MPhrx_valid: /*valid MP frame received*/
      i= MPh_decode(v34Hx);
      if ((SourceSide  && (TxHsSeg>=v34h_TxsMPh)) ||
	  (!SourceSide && (TxHsSeg>=v34h_TxrMPh)) ) { /*must be shure in MPh transmition*/
	if (i>0) {
	  Mes1Num1D("v34h. RxMPh=>RxE",RxHsCnt)
	  switch (CChHsSeg) {
	  case v34h_CChsRestart: /*NO break;*/
	  case v34h_CChsStartUp: NewRxState(v34h_RxsE);
	    TxGo=v34h_TxsE; TxGoDelay= RxSamNum+SndRcvBalance;
	    break;
	  case v34h_CChrRestart: /*NO break;*/
	  case v34h_CChrStartUp:
	    NewRxState(v34h_RxrE); TxGo= v34h_TxrE; TxGoDelay= RxSamNum+SndRcvBalance;
	    break;
	  case v34h_CChRTrnAct:
	  case v34h_CChRTrnPas:
	    if (SourceSide) { NewRxState(v34h_RxsE); TxGo= v34h_TxsE; }
	    else            { NewRxState(v34h_RxrE); TxGo= v34h_TxrE; }
	    TxGoDelay= RxSamNum+SndRcvBalance;
	    break;
	  default: break;
	  }/*switch*/
	}/*if*/
      }/*if*/
      break;
    case MPhrx_invalid: /*invalid frame received*/
      Mes1("v34h. MPh with wrong CRC")
      break;
    case MPhrx_ones: /*E received before MPh*/
      Mes1("v34h. E before MPh")
      break;
    default: break;
    }/*switch*/
    if (RxHsCnt>=(3*600)) CCh_Retrain(v34Hx,1); /*more than 3 sec*/
    CChCheckRetrain(v34Hx);
    break;

  case v34h_RxsE:
  case v34h_RxrE:
    if ((RxHsCnt&63)==1) {
      Mes1Num3D("v34h. RxE RxHsCnt,quality:",RxHsCnt,MeanErr>>4,Tsum>>((int32)TK2))
    }/*if*/
    if (MPh_rx(v34Hx)==MPhrx_ones) {
      Mes2Num1D("v34h. RxrE=>RxrCChData",RxHsCnt)
      NextRxState(v34h_RxsE,v34h_RxsCChData,v34h_RxrCChData);
      SetOutBitStream(&RxScrm,CCh2User);
      ResetScrmOutputStream(&RxScrm,0);
      vxx_rx_ToDataMode(RxChan); vxx_rx_SetSlowAgc(RxChan,1);
      EFoff(vxx_EF_Enable_Precode);
      vxx_rx_SetScaling(RxChan,CCh_Ampl,EqHighMf,EqSlowMf,256,0);
      MeanErr>>= 2u;
      /*save equalizers*/
      vxx_rx_SaveFIR(RxChan,(void*)SEQ_FIR_Re,(void*)SEQ_FIR_Im,&SEQ_FIR_size);
      GoodSymEQ=1;
      /*calculate RxCp*/
      i=0; if (Dp_Re<0) i|= 4; if (Dp_Im<0) i|=8; RxCp= Dec16Point[i]&3;
      ret|= vxx_event_CRTR_ON; /*report ready to CCh receive state*/
    }/*if*/
    if (RxHsCnt>=(3*600)) CCh_Retrain(v34Hx,1); /*more than 3 sec*/
    CChCheckRetrain(v34Hx);
    break;

  /*** SOURCE & RECIPIENT Control Channel Data Modes (symbol rate= 600)***/
  case v34h_RxsCChData:
  case v34h_RxrCChData:
    if ((RxHsCnt&255)==1) {
      Mes1Num2D("v34h. CChData,quality:",MeanErr>>4,Tsum>>((int32)TK2));
      if ((RxHsCnt3==0) && MeanErr<(80*16)) { /*save symbol equalizer*/
	vxx_rx_SaveFIR(RxChan,(void*)SEQ_FIR_Re,(void*)SEQ_FIR_Im,&SEQ_FIR_size);
	GoodSymEQ=1;
      }/*if*/
    }/*if*/
    if (RxHsCnt<=1) { RxHsCnt3= RxRaiseCnt= 0; RxHsCnt2=6; } /*limit: 10ms of silence*/
    if ((MeanAmpl<<1u)>=(unsigned)CCh_Ampl) {
      RxHsCnt3=0;
    }else if ((++RxHsCnt3)>=RxHsCnt2) {
      Mes2("v34h. CD OFF. CChData=>PChResync")
      CChHsSeg= v34h_CChVoid;
      NextRxState(v34h_RxsCChData,v34h_RxsData,v34h_RxrPChResync);
      ret|= vxx_event_CRTR_OFF; /*report unready to CCh receive state*/
    }/*if*/
    ret|= CChData_rx(v34Hx);
    break;
  default:
    break;
  }/*switch*/
  return ret;
}/*v34hd_Hs_Acceptor*/



     /*** V34 HALF-DUPLEX RECEIVER. Demodultion entry point. ***/

int __fastcall v34hd_Demodulate(v34hChan v34Hx, short *Data, int Size, int *Handled) {
  return vxx_rx_Demodulate(vxxRx,Data,Size,Handled);
}/*v34hd_Demodulate*/



      /***  EXTERNAL CONTROL ***/

/*set bit stream to be transmitted*/
void __fastcall v34hd_SetUser2Line(v34hChan v34Hx, InputStream_t BitProc, int CntrlChan) {
  if (CntrlChan) User2CCh=BitProc;
  else           User2Line= BitProc;
  if ((TxHsSeg==v34h_TxsData)||(TxHsSeg==v34h_TxsCChData)||
      (TxHsSeg==v34h_TxrData)||(TxHsSeg==v34h_TxrCChData)) {
    SetInpBitStream(&TxScrm,BitProc);
  }/*if*/
}/*v34hd_SetUser2Line*/


/*set bit stream to be received by user*/
void __fastcall v34hd_SetLine2User(v34hChan v34Hx, OutputStream_t BitProc, int CntrlChan) {
  if (CntrlChan) CCh2User=BitProc;
  else           Line2User= BitProc;
  if ((RxHsSeg==v34h_RxsData)||(RxHsSeg==v34h_RxsCChData)||
      (RxHsSeg==v34h_RxrData)||(RxHsSeg==v34h_RxrCChData)) {
    SetOutBitStream(&RxScrm,BitProc);
  }/*if*/
}/*v34hd_SetLine2User*/


/*transmitter initial setting*/
void __fastcall v34hd_tx_Init(v34hChan v34Hx, int Calling, int Source) {
  Txh1r= Txh1i= Txh2r= Txh2i= Txh3r= Txh3i= (short)0; /*tx precoder*/
  TxHsCnt= 0; TxGo= v34h_TxEmpty;
  if (Calling) { CallSide= 1; TxCChCarrFreq= 1200; GuardTone= 0;
  } else { CallSide= 0; TxCChCarrFreq= 2400; GuardTone= 1800;
  }/*if*/
  if (Source) { SourceSide= 1; TxHsSeg= v34h_TxsOne;
  } else { SourceSide=0; TxHsSeg= v34h_TxrOne;
  }/*if*/
  vxx_tx_Init(vxxTx,600,TxCChCarrFreq,0,0); /*guard tone will be enabled after 1-st bit*/
  vxx_tx_SetPowerNorm1(vxxTx,256,0);
  if (Calling) SetScrm(&TxScrm,UpperId,0, 5,Scrm24_NN); /*GPC*/
  else         SetScrm(&TxScrm,UpperId,0,18,Scrm24_NN); /*GPA*/
  SetInpBit8(&TxScrm,(unsigned)-1);
}/*v34hd_tx_Init*/


/*receiver initial setting*/
void __fastcall v34hd_rx_Init(v34hChan v34Hx, int Calling, int Source, int RxAmplEstim) {
 VxxRxChan RxChan;
  RxChan= vxxRx;
  RxHsCnt= RxHsCnt2= RxHsCnt3= RxRaiseCnt= GoodEQ= GoodSymEQ= 0;
  RxBestBitRate= bit_02400;
#if (v34_UseNonlinear)
  fset(RxNonlinear);
#else
  fclr(RxNonlinear);
#endif
#if (v34_UseExpanded)
  fset(RxExpanded);
#else
  fclr(RxExpanded);
#endif
  if (Calling) { CallSide= 1; RxCChCarrFreq= 2400; }
  else         { CallSide= 0; RxCChCarrFreq= 1200; }

  if (Source) {SourceSide= 1; RxHsSeg= v34h_RxsINFO0;
    CChHsSeg= v34h_CChsStartUp;
  } else { SourceSide= 0; RxHsSeg= v34h_RxrINFO0;
#if (v34h_UseTrain4)
  fset(RxTrain4);
#else
  fclr(RxTrain4);
#endif

    CChHsSeg= v34h_CChrStartUp;
  }/*if*/

  RxTrellis=0;
#if (V34_Enable64States)
  RxTrellis=2;
#elif (V34_Enable32States)
  RxTrellis=1;
#endif

  RxGainEstim= (RxAmplEstim>>2)+(RxAmplEstim>>3);
  /*vxx initialization*/
  vxx_rx_Init(vxxRx,600,RxCChCarrFreq,0,vxx_rx_spec_ResetEqualizer);
  vxx_rx_SetAcceptor(vxxRx,v34hd_Hs_Acceptor,(void*)v34Hx);
  vxx_rx_ResetPrecoderCoefficients(vxxRx);
  vxx_rx_SetScaling(vxxRx,TPam,1,1,TP,0);
  vxx_rx_CorrectGain(vxxRx,TPam,RxGainEstim);
  vxxRx->_Max_Re= vxxRx->_Max_Im= 19;
  vxxRx->_Mod3= 2; /*INFO are demodulated at 3600 sym/sec*/
  SetInitTiming; /*turn on timing recovery*/
  if (Calling) SetScrm(&RxScrm,UpperId,0,18,Dscrm24_NN); /*GPA*/
  else         SetScrm(&RxScrm,UpperId,0, 5,Dscrm24_NN); /*GPC*/
  SetOutBit8(&RxScrm);
}/*v34hd_rx_Init*/



/*Debug symbol rates disabling*/
/*#define __DBG_Disable_3000_Baud_rate*/
/*#define __DBG_Disable_3200_Baud_rate*/
/*#define __DBG_Disable_3429_Baud_rate*/

/*common reset*/
void __fastcall v34hd_Reset(v34hChan v34Hx, void *UpId,
			  VxxRxChan RxChan, VxxTxChan TxChan, unsigned MaxBitsPerSecond,
			  int cch_bit_rate,int Nom_dBm, int TraceChan) {
 unsigned rx_rate, tx_rate;

  ZZZZZZZZZZZZZZZ= zzzzzzzzzzzzzzz;
  vxxTx= TxChan; vxxRx= RxChan; /*pointers to vxx descriptors*/
  TxtChanNum= TraceChan; /*tracer channel*/
  UpperId= UpId;
  dBm= Nom_dBm;
  FlagSet= 0;

  TxHsSeg= v34h_TxEmpty; RxHsSeg= v34h_RxEmpty;

  Mes2Num1D("v34h. Reset. bps:",MaxBitsPerSecond)
  mtbegin(1) mtstr("v34h. build date: ") mtstr(__DATE__) mtend

  /*Control channel bit rate*/
  RxCChBitRate= TxCChBitRate= CChUserBitRate= (cch_bit_rate!=0);

  rx_rate= MaxBitsPerSecond;
  if (rx_rate>33600u) rx_rate= 33600u;
  rx_rate= rx_rate/2400u;

  TxRateMask= TxUserRateMask= (unsigned)bit_rate_mask[rx_rate];
  UserBitRateLimit= bps_to_std[rx_rate];
/*if (UserBitRateLimit>bit_31200) UserBitRateLimit= bit_31200;*/
  /*set caps (preliminary - limit baud rate)*/
  RxBaudRate= baud_2400;
  /*2400 - all rates, both carriers, filled at INFO0_decode*/
  Rx_Caps[baud_2400]= Tx_Caps[baud_2400]= 0u;
  /*2743 - not implemented*/
  Rx_Caps[baud_2743]= Tx_Caps[baud_2743]= (unsigned)baud_2743;
  /*2800 - not implemented*/
  Rx_Caps[baud_2800]= Tx_Caps[baud_2800]= (unsigned)baud_2800;
  /*3000 - excluded for debugging*/
  Rx_Caps[baud_3000]= Tx_Caps[baud_3000]= (unsigned)baud_3000;
#ifndef __DBG_Disable_3000_Baud_rate
  if (MaxBitsPerSecond>21600u) {
    tx_rate= bps2caps(bit_26400);
    rx_rate= bps2caps(bit_26400);
    RxBaudRate= baud_3000;
    Rx_Caps[baud_3000]|= (rx_rate|0x30u); /*both carriers*/
    Tx_Caps[baud_3000]|= (tx_rate|0x30u); /*both carriers*/
  }/*if*/
#endif
  /*3200 - enabled if desirable bps > 21600*/
  Rx_Caps[baud_3200]= Tx_Caps[baud_3200]= (unsigned)baud_3200;
#ifndef __DBG_Disable_3200_Baud_rate
  if (MaxBitsPerSecond>26400u) {
    tx_rate= bps2caps(bit_31200);
    rx_rate= bps2caps(bit_28800);
    RxBaudRate= baud_3200;
    Rx_Caps[baud_3200]|= (rx_rate|0x30u); /*both carriers*/
    Tx_Caps[baud_3200]|= (tx_rate|0x30u); /*both carriers*/
  }/*if*/
#endif
  /*3429 - enabled if desirable bps > 31200*/
  Rx_Caps[baud_3429]= Tx_Caps[baud_3429]= (unsigned)baud_3429;
#ifndef __DBG_Disable_3429_Baud_rate
  if (MaxBitsPerSecond>31200u) {
    tx_rate= bps2caps(bit_33600);
    rx_rate= bps2caps(bit_33600);
    RxBaudRate= baud_3429;
    Rx_Caps[baud_3429]|= (rx_rate|0x30u); /*both carriers*/
    Tx_Caps[baud_3429]|= (tx_rate|0x30u); /*both carriers*/
  }/*if*/
#endif
}/*v34hd_Reset*/

/*connection parameters*/
void __fastcall v34hd_ConnectionInfo(v34hChan v34Hx, int *PrimBPS, int *CtrlBPS, int *RTD) {
  if (SourceSide) *PrimBPS= (int)bit_sec[TxBitRate];
  else            *PrimBPS= (int)bit_sec[RxBitRate];
  *CtrlBPS= (RxCChBitRate+1)*1200;
  *RTD= (int)(RxRTD8000>>(card32)3);
}/*v34hd_ConnectionInfo*/

