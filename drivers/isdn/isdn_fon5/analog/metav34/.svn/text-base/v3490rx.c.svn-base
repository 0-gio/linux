/************************************************/
/*                  MetaModem                   */
/*    Copyright 1997,1998 MetaSoft, Co. Ltd.    */
/*             All rights reserved              */
/*                                              */
/* File: v3490rx.c                              */
/* Protocol: v34,v90                            */
/* Author: Vladimir Mints                       */
/* Comment: v34,v90 receiver implementation     */
/*      (handshaking)                           */
/************************************************/

#include "v3490.h"
#include "v3490tx.h"

#define ScrChan    v34Cx->ScrTrcDat    /*name for screen tracer*/

_v34DpInit

static const char *const zzzzzzzzzzzzzzz= "MetaModem Copyright(C) 1997-1999 Metasoft, Ltd. All rigths reserved";
static const char *ZZZZZZZZZZZZZZZ;

/*forward declared entry points*/
static  int __fastcall v34_Hs_Acceptor(VxxRxChan RxChan);
#if (_v90d_)
static  int __fastcall v90d_Hs_Acceptor(VxxRxChan RxChan);
#endif
static  int __fastcall v34_v90_Data_Acceptor(VxxRxChan RxChan);


             /*** V34/V90 RECEIVER (constants) ***/

#define _3600_div_8000 ((3600u*1024u)/8000u)
#define _600_div_3600  ((600u*1024u)/3600u)
#define _8000_div_3600 ((8000u*1024u)/3600u)

#define TP           (9*256)    /*train point - 0 has coordinates TP:TP*/
#define TPam         3258       /*TP*sqrt(2)*/

#if 0
/*equal amplitude, invalid*/
#define P4_RxAmpl    362    /*sqrt(2)*256*/
#define P16_RxAmpl   767    /*16-points constellation mean amplitude*/
#else
/*equal magnitude, valid*/
#define P4_RxAmpl    362
#define P16_RxAmpl   810
#endif

#define Train_Ampl ((FlagSet&RxTrain4)? P4_RxAmpl:P16_RxAmpl)

#define EqHighMf   (1024>>1) /*equalizer high train factor*/
#define EqLowMf    (1024>>2) /*equalizer low train factor*/
#define EqSlowMf   (1024>>3) /*equalizer slow train factor*/
#define EqWorkMf   (1024>>4) /*equalizer data mode train factor*/

/*4-states train points (clockwise rotations)*/
static const int TP4Re[4]= { TP, TP,-TP,-TP };
static const int TP4Im[4]= { TP,-TP,-TP, TP };

/*phase inversion decision points*/
/*static const int DPp = TP, DPm = -TP;*/

/*16-points decision tables*/
static const int Dec16Point[16]= { /*index 4 bits= (im<0),(re<0),i,r; contents QQII*/
/* im,re          11        13        31        33 */
/*angle   0*/  (0<<2)|0, (2<<2)|3, (1<<2)|1, (3<<2)|2,
/*angle 270*/  (0<<2)|3, (1<<2)|0, (2<<2)|2, (3<<2)|1,
/*angle  90*/  (0<<2)|1, (1<<2)|2, (2<<2)|0, (3<<2)|3,
/*angle 180*/  (0<<2)|2, (2<<2)|1, (1<<2)|3, (3<<2)|0};


static const int OnesFrom5[32]= { /*number of ones in 5 bits*/
  0,1,1,2,1,2,2,3,1,2,2,3,2,3,3,4,1,2,2,3,2,3,3,4,2,3,3,4,3,4,4,5};



         /*** V34/V90 RECEIVER. Service. ***/

/*usefull macroes*/
#define RxMes(txt) Mes1Num2D(txt,RxHsCnt,TxHsSeg)
#define NewRxState(NewState) RxHsSeg= NewState; RxHsCnt= 0

/*timinig mode settings*/

#define Set_S1_Timing /*for 1-st S receiving*/ \
  vxx_rx_SetTimingRecovery(RxChan,3,2,0, 0,1); Tsum= 0; EFoff(vxx_EF_EnableBecmDPLL)
#define Set_S2_Timing /*for S after training*/ \
  vxx_rx_SetTimingRecovery(RxChan,3,2,0,14,0); EFoff(vxx_EF_EnableBecmDPLL)

#define Set_PP_Timing /*for PP reception*/ \
  vxx_rx_SetTimingRecovery(RxChan,3,2,1, 0,0)
#define Set_TRN1_1_Timing /*start of TRN1 (~600T)*/ \
  vxx_rx_SetTimingRecovery(RxChan,2,1,1,10,0)
#define Set_TRN1_2_Timing /*middle of TRN1 (~1000T)*/ \
  vxx_rx_SetTimingRecovery(RxChan,2,1,2,12,0); Tsum<<= 2
#define Set_TRN1_3_Timing /*end of TRN1*/ \
  vxx_rx_SetTimingRecovery(RxChan,2,1,2,14,0); Tsum<<= 2

#define Set_TRN2_1_Timing /*start of TRN2*/ \
  vxx_rx_SetTimingRecovery(RxChan,2,1,1,14,0)
#define Set_TRN2_2_Timing /*middle of TRN2*/ \
  vxx_rx_SetTimingRecovery(RxChan,2,1,2,14,0)
#define Set_TRN2_3_Timing /*end of TRN2*/ \
  vxx_rx_SetTimingRecovery(RxChan,2,1,3,14,0)


#define Set_Final_Timing /*end of TRN*/ \
  if (TK2) { vxx_rx_SetTimingRecovery(RxChan,2,1,3,16,0); Tsum<<= 2; } \
  else     { vxx_rx_SetTimingRecovery(RxChan,2,1,3, 0,0); Tsum= 0; tsum=0; }
#define Set_Data_Timing /*data mode*/ \
  if (TK2) { vxx_rx_SetTimingRecovery(RxChan,2,1,5,17,0); Tsum <<= 1; }\
  else     vxx_rx_SetTimingRecovery(RxChan,2,1,5, 0,0)



/*empty bit receivers (scrambler's streams) to skip signal like B1*/
static void __fastcall CallEmptyBitReceiver(void *id, unsigned Bits) {
  id=id; Bits=Bits;
}/*CallEmptyBitReceiver*/

static void __fastcall AnswEmptyBitReceiver(void *id, unsigned Bits) {
  id=id; Bits=Bits;
}/*AnswEmptyBitReceiver*/

/*scrambler input stream to generate zeroes*/
static card32 __fastcall TxZeroes(void *id) {
  id= id; return 0u;
}/*TxZeroes*/

/*set 4/16 point analogue rx constellations, init - initial or rate*/
static void __fastcall SetAnalogueRxConstellation(v34Chan v34Cx, int init_not_rate) {
  if ((fon(v90))&&(fon(v90d))) { /*we are v90 digital*/
    /*rx constellations (init and rate) are sent in our Jd frame,
      real values of these parameters are defined in the vxx.targ.h*/
    if (init_not_rate) { /*handshaking*/
#if (v90_InitTrain4)
      fset(RxTrain4);
#else
      fclr(RxTrain4);
#endif
    }else { /*rate renegotiations*/
#if (v90_RateTrain4)
      fset(RxTrain4);
#else
      fclr(RxTrain4);
#endif
    }/*if*/
  }else { /*we are v34 (or v90 analogue where these paremeters are not used*/
    if (init_not_rate) { /*handshaking*/
      /*rx use preprocessor defined value from vxx_targ.h (sent in our J-frame)*/
#if (v34_UseTrain4)
      fset(RxTrain4);
#else
      fclr(RxTrain4);
#endif
    }else { /*v34 rate always uses 4-point*/
      fset(RxTrain4);
    }/*if*/
  }/*if*/
}/*SetAnalogueRxConstellation*/

/*slice Re/Im pair to odd labelled grid, return Dp_Dv*/
static __inline int v34_Slicer(VxxRxChan RxChan) {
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

/*Retrain = handshaking restart*/
static void __fastcall Force_v34_Retrain(v34Chan v34Cx) {
 VxxRxChan RxChan= vxxRx;

  fclr(RateInProgress); /*this is not rate renegotiations*/
  FlagSet2= 0;          /*all flags are handshaking dependent*/
  if (FlagSet&ClearDownRequest) {
    /*retrain request during cleardown procedure*/
    /*Rx fixed at WaitForE state, Tx fixed at empty state*/
    if ((fon(v90))&&(fon(v90d))) { /*we are v90 digital*/
      RxHsSeg= v90_RxdE; TxHsSeg= v90_TxdPh3;
/*  }else if ((fon(v90))&&(fon(v90a))) {*/ /*we are v90 analogue*/
    }else { /*we are v34*/
      if (CallSide) { RxHsSeg= v34_RxcE; TxHsSeg= v34_TxcZero; }
      else          { RxHsSeg= v34_RxaE; TxHsSeg= v34_TxaZero; }
    }/*if*/
    RxHsCnt= TxHsCnt= 0;
    return;
  }/*if*/

  if (fon(v90)) { Mes2("v90. start of retrain") }
  else          { Mes2("v34. start of retrain") }

  if (FlagSet&(v90a|v90d)) fset(v90); /*retrain returns modem into v90 mode*/

  SetAnalogueRxConstellation(v34Cx,1);
  Txh1r= Txh1i= Txh2r= Txh2i= Txh3r= Txh3i= 0; /*tx precoder*/

  if ((fon(v90))&&(fon(v90d))) {
    TxUserRateMask[baud_3429]&= 0x1fffu;
    TxUserRateMask[baud_3200]&= 0x0fffu;
    if (TxUserBpsLimit>40000u) TxUserBpsLimit= 40000u;
  }/*if*/

  if ((foff(RetrainInProgress))&&(foff(v90a))) {
    /*retrain in handshaking, decrease baud rate*/
    if      (RxBaudRate>baud_3200) { Rx_Caps[baud_3429]&= 0xfu; Tx_Caps[baud_3429]&= 0xfu; }
    else if (RxBaudRate>baud_3000) { Rx_Caps[baud_3200]&= 0xfu; Tx_Caps[baud_3200]&= 0xfu; }
    else if (RxBaudRate>baud_2400) { Rx_Caps[baud_3000]&= 0xfu; Tx_Caps[baud_3000]&= 0xfu; }
  }/*if*/

  if (CallSide) {
    vxx_tx_Init(vxxTx,600,1200,0,0);
    vxx_rx_Init(vxxRx,600,2400,0,vxx_rx_spec_ResetEqualizer);
    TxHsSeg= v34_Txc75mlsec; RxHsSeg= v34_RxcINFO0;
  }else {
    vxx_tx_Init(vxxTx,600,2400,0,0); /*pure pause (no guard tone)*/
    vxx_rx_Init(vxxRx,600,1200,0,vxx_rx_spec_ResetEqualizer);
    TxHsSeg= v34_Txa75mlsec; RxHsSeg= v34_RxaINFO0;
  }/*if*/

  vxx_tx_SetPowerNorm1(vxxTx,256,0);
  TxHsCnt= 0; TxGo= v34_TxEmpty; TxCp= 8192;

  vxx_rx_SetAcceptor(RxChan,v34_Hs_Acceptor,(void*)v34Cx);
  vxx_rx_ResetPrecoderCoefficients(RxChan);
  vxx_rx_SetScaling(RxChan,TPam,1,1,TP,0);
  vxx_rx_CorrectGain(RxChan,TPam,RxGainEstim);
  Set_S1_Timing;

  RxHsCnt= 0; RxChan->_Max_Re= RxChan->_Max_Im= 19; RxChan->_Mod3= 2;
  EFoff(vxx_EF_Enable_NWF|vxx_EF_Enable_NWF_Train|vxx_EF_Enable_Precode);

  EcReset(EcCx);
}/*Force_v34_Retrain*/

/*set v34/v90d decoder parameters according to seleted rx parameters*/
static void __fastcall SetDecoderParameters(v34Chan v34Cx) {
 int i, j, m, v, g, iB, iK, iM, iL, iSWP, iP, iJ, iAMP, Emean, Amean;
 short ph[6];
 VxxRxChan RxChan;
 v34_baud_rates bauds;
 v34_bit_rates bits;

  /*extract parameters from data base*/
  RxChan= vxxRx; bauds= RxBaudRate; bits= RxBitRate;
  if (fon(UseAuxChannel)) bits= (v34_bit_rates)((unsigned)bits+1u);

  iB=   (int)v34_data[bauds][bits].B; Rx_b= iB;
  iK=   (int)v34_data[bauds][bits].K;
  iSWP= (int)v34_data[bauds][bits].SWP;
  iJ=   (int)v34_J[bauds];
  iP=   (int)v34_P[bauds];
  if (fon(UseAuxChannel)) iAMP= (int)v34_AMP[bauds]; else iAMP= 0;

  if (fon(RxExpanded)) { /*expanded constellation*/
    iM= (int)v34_data[bauds][bits].Es.M;
    iL= (int)v34_data[bauds][bits].Es.L;
    if (fon(RxNonlinear)) { /*expanded nonlinear scaling*/
      Emean= (int)v34_data[bauds][bits].Es.Pav;
      Amean= v34_data[bauds][bits].Es.Ane;
    }else { /*expanded non nonlinear scaling*/
      Emean= 0;
      Amean= v34_data[bauds][bits].Es.Aav;
    }/*if*/
  }else {
    iM= (int)v34_data[bauds][bits].Ms.M;
    iL= (int)v34_data[bauds][bits].Ms.L;
    if (fon(RxNonlinear)) { /*unexpanded nonlinear scaling*/
      Emean= (int)v34_data[bauds][bits].Ms.Pav;
      Amean= v34_data[bauds][bits].Ms.Ane;
    }else { /*unexpanded non nonlinear scaling*/
      Emean= 0;
      Amean= v34_data[bauds][bits].Ms.Aav;
    }/*if*/
  }/*if*/

  /*set v34 decoder*/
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
  m= ((m*g)+8192)>>14;
  m+= 2; m= (m+1)>>1;
  MaxRe= MaxIm= m;

  /*set QAM receiver*/
  vxx_rx_SetScaling(vxxRx,(Amean+2)>>2,EqWorkMf,1024,256,Emean);
  if (Emean) vxx_rx_NewEF(vxxRx,vxx_EF_EnableV34Nonlinear,0);
  vxx_rx_SetAcceptor(vxxRx,v34_v90_Data_Acceptor,(void*)v34Cx);

  /*set descrambler*/
  if (CallSide) {
    SetOutBitStream(&RxScrm,CallEmptyBitReceiver);
    SetOutBitAux(&RxScrm,CallEmptyBitReceiver);
  }else {
    SetOutBitStream(&RxScrm,AnswEmptyBitReceiver);
    SetOutBitAux(&RxScrm,AnswEmptyBitReceiver);
  }/*if*/
  SetScrmId(&RxScrm,UpperId);
  RxDataSize= (iP<<3)+30; /*2D points in data frame + Viterbi delay*/
  RxDataSize+= 400;
}/*SetDecoderParameters*/

/*phase 4 retrain detect and start procedure*/
static int __fastcall CheckRetrain1(v34Chan v34Cx) {
  if ((RxDpskSr==0u)||(RxDpskSr==0xffffffffu)) {
    if (fon(v90)) { Mes2("v90. retrain (request detected)") }
    else          { Mes2("v34. retrain (request detected)") }
    Force_v34_Retrain(v34Cx); return 1;
  }/*if*/
  if ((fon(v90))&&(fon(v90d))) {
    if (RxHsCnt>(int)(RxBaudSec<<4)) {
      Mes2("v90. Retrain (handshaking timeout)")
      Force_v34_Retrain(v34Cx); return 1;
    }/*if*/
  }else {
    if (RxHsCnt>(int)((RxRTD<<1)+(RxBaudSec<<3))) {
      if (fon(v90)) { Mes2("v90. Retrain (handshaking timeout)") }
      else          { Mes2("v34. Retrain (handshaking timeout)") }
      Force_v34_Retrain(v34Cx); return 1;
    }/*if*/
  }/*if*/
  return 0;
}/*CheckRetrain1*/

/*switch to rate renegotiations. FromOurSide - is this request or response*/
static void __fastcall Force_v34_RateRenegotiations(v34Chan v34Cx, int FromOurSide) {
 VxxRxChan RxChan;
  RxChan= vxxRx;

  fset(RateInProgress);
  if ( (foff(v90)) || ((fon(v90))&&(fon(v90d))) ) {
    /*our receiver - analogue - we are either v34 or v90 digital*/
    if (foff(v90)) { /*v34 = tx&rx analogue*/
      /*select tx state*/
      if (CallSide) TxHsSeg= v34_TxcS4; else TxHsSeg= v34_TxaS4;
      TxHsCnt= 0; TxBitRate= MaxBps[TxBaudRate];
      TxBitRate= (v34_bit_rates)BestBps(TxRateMask,TxBitRate);
      /*select rx state*/
      if (FromOurSide) { /*we are initiating rate renegotiations*/
        if (CallSide) RxHsSeg= v34_RxcPreS4; else RxHsSeg= v34_RxaPreS4;
        RxDpskSr= 0x12345678u;
      }else { /*reaction to rate renegotiation request*/
        if (CallSide) RxHsSeg= v34_RxcS4; else RxHsSeg= v34_RxaS4;
      }/*if*/
      /*select acceptor*/
      vxx_rx_SetAcceptor(RxChan,v34_Hs_Acceptor,(void*)v34Cx);
    }
#if (_v90d_)
    else { /*v90 digital = tx - digital, rx - analogue*/
      /*select tx state*/
      TxHsSeg= v90_TxdRd; TxHsCnt= 0; /*tx must start from Rd*/
      TxBitRate= (v34_bit_rates)56000u;
      /*select rx state*/
      if (FromOurSide) { /*waiting for the S*/
        RxHsSeg= v90_RxdPreS_rate; RxDpskSr= 0x12345678u;
      }else { /*S receiving*/
        RxHsSeg= v90_RxdS_rate;
      }/*if*/
      /*select acceptor*/
      vxx_rx_SetAcceptor(RxChan,v90d_Hs_Acceptor,(void*)v34Cx);
    }/*if*/
#endif
    /*turn off echo canceller training*/
    EcSwitchSlowTrain(EcCx,0);
    /*rx setting*/
    vxx_rx_SetScaling(RxChan,TPam,EqHighMf,EqSlowMf,TP,0); /*S-scaling*/
    RxHsCnt= 0;
    /*turn off adaptation*/
    EFoff(vxx_EF_EnableAgc);
    EFoff(vxx_EF_EnableDft|vxx_EF_EnableDft15);
    EFoff(vxx_EF_EnableEqualize|vxx_EF_EnableFullEqualize);
    EFoff(vxx_EF_EnableV34Nonlinear|vxx_EF_DataMode);
    EFoff(vxx_EF_LockupHint|vxx_EF_EnablePhaseDPLL);
    EFoff(vxx_EF_Enable_NWF|vxx_EF_Enable_Precode);
  }else { /*v90 analogue = digital receiver, analogue transmitter*/
    /*select tx state*/
    TxHsSeg= v90_TxaS_rate; TxHsCnt= 0; /*tx must start from S sending*/
    TxBitRate= MaxBps[TxBaudRate];
    /*select rx state*/
    RxHsSeg= v90_RxaRd; RxHsCnt= 0;     /*v90_RxaRd - Rd detector & receiver*/
  }/*if*/
  RxHsCnt2= RxHsCnt3= 0;
  f2clr((MP_CP_received|MPp_CPp_received|silence_request));
  Mes1Num1H("xxx. EF:",EF)
}/*Force_v34_RateRenegotiations*/


   /*** V34/V90 RECEIVER. Frame decoders. ***/

/*INFO0_decoder, set rx/tx caps*/
static void __fastcall INFO0_decode(v34Chan v34Cx) {
 unsigned dl, dh, caps;

  /*debugging output of the INFO0 structure*/
  dl= (unsigned)RxFrame[0]; dh= (unsigned)RxFrame[1];

  Mes1Num1D("v34. INFO0. 2743 rx ",(dl>>12u)&1u)
  Mes1Num1D("v34. INFO0. 2800 rx ",(dl>>13u)&1u)
  Mes1Num1D("v34. INFO0. 3429 rx ",(dl>>14u)&1u)
  Mes1Num1D("v34. INFO0. 3000 txl",(dl>>15u)&1u)
  Mes1Num1D("v34. INFO0. 3000 txh",(dh>>00u)&1u)
  Mes1Num1D("v34. INFO0. 3200 txl",(dh>> 1u)&1u)
  Mes1Num1D("v34. INFO0. 3200 txh",(dh>> 2u)&1u)
  Mes1Num1D("v34. INFO0. 3429 tx ",(dh>> 3u)&1u)
  Mes1Num1D("v34. INFO0. power   ",(dh>> 4u)&1u)
  Mes1Num1D("v34. INFO0. sym diff",(dh>> 5u)&7u)
  Mes1Num1D("v34. INFO0. CME     ",(dh>> 8u)&1u)
  Mes1Num1D("v34. INFO0. bit25   ",(dh>> 9u)&1u)
  Mes1Num1D("v34. INFO0. tx clock",(dh>>10u)&3u)
  Mes1Num1D("v34. INFO0. bit28   ",(dh>>12u)&1u)

  if ((fon(v90))&&(fon(v90a))) {
    /*we are v90a side and receive INFO0d*/
    Mes1Num1D("v90. INFO0d. Nom. power",6+LBIR(RxFrame,29,4))
    caps= LBIR(RxFrame,33,5); caps+= 1;
    Mes1Num1D("v90. INFO0d. Max. power x 2",caps)
    Mes1Num1D("v90. INFO0d. Mes. point",BIR(RxFrame,38))
    Mes1Num1D("v90. INFO0d. PCM coding",BIR(RxFrame,39))
    Mes1Num1D("v90. INFO0d. v90/3429  ",BIR(RxFrame,40))
  }/*if*/

  /*decode INFO0 parameters, set caps*/
  /*2400*/
  Rx_Caps[baud_2400]= 0x30u|(unsigned)(baud_2400)|bps2caps(bit_21600);
  Tx_Caps[baud_2400]= 0x30u|(unsigned)(baud_2400)|bps2caps(bit_21600);

  /*3000*/ caps= Rx_Caps[baud_3000];
  if ((dl&bit15)&&(caps&0x10u)) caps|= 0x10u; else caps&= ~0x10u;
  if ((dh&bit0)&&(caps&0x20u))  caps|= 0x20u; else caps&= ~0x20u;
  Rx_Caps[baud_3000]= caps;

  /*3200*/ caps= Rx_Caps[baud_3200];
  if ((dh&bit1)&&(caps&0x10u)) caps|= 0x10u; else caps&= ~0x10u;
  if ((dh&bit2)&&(caps&0x20u)) caps|= 0x20u; else caps&= ~0x20u;
  Rx_Caps[baud_3200]= caps;

  /*3429*/
  if ((dl&bit14)==0) Tx_Caps[baud_3429]&= 0xfu;
  if ((dh&bit3)==0)  Rx_Caps[baud_3429]&= 0xfu;

  TxRxBaudDiffs= (int)LBIR(RxFrame,21,3); /*max baud difference*/

}/*INFO0_decode*/

/*decode INFO1c and select baud rate for ans=>call transmission*/
static void __fastcall INFO1c_decode(v34Chan v34Cx) {
 int beg_bit,x;
 v34_baud_rates baud;
 unsigned best_bps, bps, hcf, emf, caps, d;

  dBm_Red= x= (int)LBIR(RxFrame,12,3);
  Mes1Num1D("v34. INFO1c. min_pow_red:",x)
  x= (int)LBIR(RxFrame,15,3); dBm_Red+= x;
  Mes1Num1D("v34. INFO1c. add_pow_red:",x)

  RxMdLength= (int)LBIR(RxFrame,18,7);
  Mes1Num1D("v34. INFO1c. MD length in mlsec:",RxMdLength*35)
  /*select baud rate from our tx caps which gives best bit rate*/
  /*at this point we have already selected RxDaudRate*/
  beg_bit= 25; best_bps= 0u;
  for (baud= baud_2400; baud<=baud_3429; baud= (v34_baud_rates)((unsigned)baud+1u)) {
    hcf= LBIR(RxFrame,beg_bit,1);
    emf= LBIR(RxFrame,beg_bit+1,4);
    bps= LBIR(RxFrame,beg_bit+5,4);
    Mes1Num4D("v34. INFO1c. baud, crr, emf, bps",baud_sec[baud],hcf,emf,bps*2400)
    caps= Tx_Caps[baud];
    if ((bps>=best_bps)&&(caps&0xf0u)&&(Rx_Caps[baud]&0x30u)) {
      best_bps= bps; RxBaudRate= TxBaudRate= baud;
      caps&= 0xfu;
      if (hcf) caps|= 0x20u; else caps|= 0x10u;
      caps|= (emf<<8u);
      caps|= (bps<<12u);
    }else { caps&= 0xfu;
    }/*if*/
    beg_bit+= 9; Tx_Caps[baud]= caps;
  }/*for*/
  d= LBIR(RxFrame,79,10); if (d&0x200u) d|= 0xfffffc00u;
  Mes1Num1D("v34. INFO1c. freq offset",d)
  SetTxRxParameters(v34Cx);
}/*INFO1c_decode*/

/*decode INFO1a and set baud rates for both directions*/
static void __fastcall INFO1a_decode(v34Chan v34Cx) {
 unsigned d,crr,emf,bps,caps,scaps;
  dBm_Red= 0; Mes1("v34. INFO1a")
  /*extract v90 specific information*/
  if ((fon(v90d))&&(fon(v90))) {
    crr= LBIR(RxFrame,37,3);
    if (crr==6) {
      /*remote modem has selected v90*/
      Mes1Num1D("v90.         v90 selected:",crr)
      Uinfo= (unsigned char)LBIR(RxFrame,25,7);
      Mes1Num1D("v90.         Uinfo",(unsigned)Uinfo)
      if (Uinfo<(unsigned char)66) Uinfo= (unsigned char)66;
    }else {
      /*remote modem has selected v34 mode of v90*/
      Mes1Num1D("v34.         v34 selected:",crr)
      fclr(v90);
    }/*if*/
  }/*if*/

  /*extract v34 specific information*/
  if (foff(v90)) {
    /*normal v34*/
    caps= LBIR(RxFrame,12,3); dBm_Red= (int)caps;
    Mes1Num1D("v34.         min_pow_red:",caps)
    caps= LBIR(RxFrame,15,3); dBm_Red+= (int)caps;
    Mes1Num1D("v34.         add_pow_red:",caps)
    /*call=>ans stream parameters*/
    TxBaudRate= (v34_baud_rates)LBIR(RxFrame,37,3);
    Mes1Num1D("v34.         call=>ans baud rate:",baud_sec[TxBaudRate])
    crr= LBIR(RxFrame,25,1);
    emf= LBIR(RxFrame,26,4);
    bps= LBIR(RxFrame,30,4);
    scaps= caps= Tx_Caps[TxBaudRate]; caps&= 0xfu;
    Mes1Num4D("v34.         TxBaudRate,crr,emf,bps:",baud_sec[TxBaudRate],crr,emf,bps*2400)
    if (crr) caps|= 0x20u; else caps|= 0x10u; /*carrier*/
    caps|= (unsigned)(emf<<8u);               /*peemphasis*/
    caps|= (unsigned)(bps<<12u);              /*bit rate*/
    d= LBIR(RxFrame,40,10); if (d&0x200u) d|= 0xfffffc00u;
    Mes1Num1D("v34.         freq offset",d)
    if (scaps&0xf0) { /*yes*/
      Tx_Caps[TxBaudRate]= caps;
    }else { /*v34 error - partner seleted disabled rate!!!*/
      Mes1("v34. ERROR-partner has seleted disabled rate, change to 2400")
      TxBaudRate= baud_2400; Tx_Caps[baud_2400]= caps;
    }/*if*/
  }/*if*/

  /*extract common to v34&v90 information*/
  RxMdLength= (int)LBIR(RxFrame,18,7);
  Mes1Num1D("v34.         MD length (in mlsec):",RxMdLength*35)

  /*ans=>call or analogue=>digital baud rate*/
  RxBaudRate= (v34_baud_rates)LBIR(RxFrame,34,3);
  Mes1Num1D("v34.         ans=>call baud rate:",baud_sec[RxBaudRate])

  SetTxRxParameters(v34Cx);
}/*INFO1a_decode*/


/*Decode MP/MP' and select tx/rx parameters.
  Frame CRC assumed to be valid.
  AckOnly:     we need ack-bit only
  There may be 2 cases: v34 or v90 analogue side.
  return code: 1 - ack-bit (33) is 1 (MP' rather then MP)
              -1 - this is cleardown request
               0 - elsewhere
*/
static int __fastcall MP_decode(v34Chan v34Cx, int AckOnly) {
 unsigned ui;
 v34_bit_rates ca, ac, ack, asymm;
 int aci, cai;

  if (AckOnly) {
    if (RxFrame[1]&bit15) return 1; else return 0;
  }/*if*/

  /*title*/
  if (fon(v90)) {
    Mes1("v90. MP frame:")
  }else {
    if (CallSide) { Mes1("v34. Rxc received MP frame:") }
    else          { Mes1("v34. Rxa received MP frame:") }
  }/*if*/

  /*fields extraction*/
  if (foff(v90)) {/*fields specific for v34 only*/
    /*call=>answer bit rate*/
    ui= (unsigned)(RxFrame[1]>>2u)&0xfu; ca= (v34_bit_rates)((ui-1u)<<1u);
    Mes1Num1D("         call=>answer rate:",ui*2400)
    if (RxFrame[1]&bit10) {
      Mes1("         auxiliary channel request")
      if (f2on(RequestAuxChannel)) {
        fset(UseAuxChannel); Mes1("         auxiliary channel enabled")
      }/*if*/
    }/*if*/
    /*rate mask*/
    RxRateMask= (unsigned)RxFrame[2]&0x7fffu;
    Mes1Num2H("         RxRateMask,TxRateMask:",RxRateMask,TxRateMask)
    RxRateMask&= TxRateMask; /*common rate mask*/
  }else {/*v90 analogue specific*/
    /*call answer rate not used in v90*/
    ca= bit_02400;
    /*rate mask*/
    ui= (unsigned)RxFrame[2]&0x7ffeu; /*2400 bps doesn't exist in v90*/
    Mes1Num3H("         TxRateMask,DigRxRateMask,Common:",TxRateMask,ui,ui&TxRateMask)
    TxRateMask&= ui;
  }/*if*/

  ui= (unsigned)(RxFrame[1]>>6u)&0xfu; ac= (v34_bit_rates)((ui-1u)<<1u);
  Mes1Num1D("         answer=>call rate:",ui*2400)
  TxTrellis= (int)(RxFrame[1]>>11u)&3;
  Mes1Num1D("         TxTrellis:",TxTrellis)
  if (RxFrame[1]&bit13) fset(TxNonlinear); else fclr(TxNonlinear);
  Mes1Num1D("         TxNonlinear:",(fon(TxNonlinear)!=0))
  if (RxFrame[1]&bit14) fset(TxExpanded); else fclr(TxExpanded);
  Mes1Num1D("         TxExpanded:",(fon(TxExpanded)!=0))
  if (RxFrame[1]&bit15) ack= (v34_bit_rates)1; else ack= (v34_bit_rates)0;
  Mes1Num1D("         ack:",ack)
  if (RxFrame[2]&bit15) asymm= (v34_bit_rates)1; else asymm= (v34_bit_rates)0;
  Mes1Num1D("         asymm:",asymm)

  if (RxFrame[1]&1) { /*type1*/
    Txh1r= (short)RxFrame[3]; Txh1i= (short)RxFrame[4];
    Txh2r= (short)RxFrame[5]; Txh2i= (short)RxFrame[6];
    Txh3r= (short)RxFrame[7]; Txh3i= (short)RxFrame[8];
    Mes1Num6D("         precoder:",Txh1r,Txh1i,Txh2r,Txh2i,Txh3r,Txh3i)
  }/*if*/

  /*clreardown test*/
  aci= (int)ac; cai= (int)ca;
  if (foff(v90)) {
    if ((aci<0)||(aci>40)||(cai<0)||(cai>40)) {
      Mes2("v34. cleardown request received") return -1;
    }/*if*/
  }else {
    if ((aci<0)||(aci>40)) {
      Mes2("v90. cleardown request received") return -1;
    }/*if*/
  }/*if*/

  /*speed adjustment*/
  if (foff(v90)) { /*v34 rit rate selection*/
    if (CallSide) {
      if (ca<TxBitRate) TxBitRate= ca;
      if (ac<RxBitRate) RxBitRate= ac;
    }else {
      if (ac<TxBitRate) TxBitRate= ac;
      if (ca<RxBitRate) RxBitRate= ca;
    }/*if*/
    if (asymm==0) { /*symmetrical bps*/
      if (TxBitRate<RxBitRate) RxBitRate= TxBitRate;
      if (RxBitRate<TxBitRate) TxBitRate= RxBitRate;
    }/*if*/
    aci= BestBps(RxRateMask,TxBitRate);
    if (aci>=0) TxBitRate= (v34_bit_rates)aci;
    cai= BestBps(RxRateMask,RxBitRate);
    if (cai>=0) RxBitRate= (v34_bit_rates)cai;
    if ((aci<0)||(cai<0)) {
      Mes2("v34. No common bit rates, cleardown") return -1;
    }/*if*/
    if (RxBitRate>RxBestBitRate) RxBestBitRate= RxBitRate;
    Mes2Num1D("v34. selected tx speed:",bit_sec[TxBitRate])
    Mes2Num1D("v34. selected rx speed:",bit_sec[RxBitRate])
  }else {
    /*we must select tx rate only, rx rate is fully determited by our CP*/
    if (ac<TxBitRate) TxBitRate= ac;
    aci= BestBps(TxRateMask,TxBitRate);
    if (aci>=0) TxBitRate= (v34_bit_rates)aci;
    else {
      Mes2("v90. No common bit rates, cleardown") return -1;
    }/*if*/
    Mes2Num1D("v90. select tx speed:",bit_sec[TxBitRate])
  }/*if*/
  if (ack) return 1; else return 0;
}/*MP_decode*/

/*Decode CP/CP',CPs/CPs',CPt/CPt'and select tx/rx parameters.
  Frame CRC assumed to be valid.
  return code: bits 7-0 - frame type, bit 8 - ack-bit
*/
#if (_v90d_)
/*type of received frame*/
typedef enum { fr_CPt, fr_CPs, fr_CP, fr_ClearDownRequest } v90_frame_type;

/*name of received frame*/
static const char* const v90_frame_name[]= {"CPt","CPt`","CPs","CPs`","CP","CP`"};
 
static int __fastcall CP_decode(v34Chan v34Cx, int trace, int CPtWait) {
 v90_frame_type ft;
 int ack, i;

  /*frame type*/
  if (CPtWait) ft= fr_CPt; else ft= fr_CP;
  if (RxFrame[1]&bit1) ft= fr_CP;
  if ((ft!=fr_CPt)&&(RxFrame[1]&bit12)) ft= fr_CPs;
  /*ak-bit*/
  if (RxFrame[1]&bit15) ack= 1; else ack= 0;
  if (trace) {
    mtbegin(1)
      mtstr("v90. received frame:")
      mtstr(v90_frame_name[((int)ft<<1)+ack])
    mtend
  }/*if*/
  if (ft==fr_CPs) return (ack<<8)|(int)ft;
  /*tx rate (drn)*/
  i= ((RxFrame[1]>>2)&0x1f);
  if (i==0) ft= fr_ClearDownRequest;
  TxBitRate= (v34_bit_rates)v90_drn2bps(i,(ft==fr_CP));
  if (trace) { Mes1Num2D("v90.   drn,tx_bit_rate:",i,TxBitRate) }
  if (ft==fr_CP) { /*rates are significant in CP only*/
    /*extract rx rate mask*/
    i= (int)RxFrame[2]&0x3fff; RxRateMask&= (unsigned)i;
    if (trace) { Mes1Num2H("v90.   AnRateMask,RxRateMask:",i,RxRateMask) }
    /*select rx bit rate*/
    i= BestBps(RxRateMask,RxBitRate);
    if (i>=0) { RxBitRate= (v34_bit_rates)i;
      if (RxBitRate>RxBestBitRate) RxBestBitRate= RxBitRate;
      if (trace) { Mes2Num1D("v90.   selected rx speed:",bit_sec[RxBitRate]) }
    }else {
      Mes2("v90. No common bit rates") ft= fr_ClearDownRequest;
    }/*if*/
  }/*if*/
  /*return code*/
  return (ack<<8)|(int)ft;
}/*CP_decode*/
#endif

/*v90 analogue Jd decoder*/
#if (_v90a_)
static void __fastcall Jd_decode(v34Chan v34Cx) {
 card32 remote_rate_mask;
  Mes1("v90. Jd received")
  remote_rate_mask= (card32)RxFrame[2]&0x3fu; /*high 6 bits*/
  remote_rate_mask= (remote_rate_mask<<16u)|(card32)RxFrame[1];
  RxRateMask&= remote_rate_mask;
  Mes1Num2H("       remote rates, common rates:",remote_rate_mask,RxRateMask)
  if (RxFrame[2]&bit12) f2clr(v90a_InitTrain4); else f2set(v90a_InitTrain4);
  if (RxFrame[2]&bit13) f2clr(v90a_RateTrain4); else f2set(v90a_RateTrain4);
  Mes1Num2D("       constellations init,rate:",f2off(v90a_InitTrain4),f2off(v90a_RateTrain4))
}/*Jd_decode*/
#endif


   /*** V34/V90 RECEIVER. Frame receivers. ***/

/*INFO0/INFO1 receiver. Works at 3600. return code:
    <0 - intermediate
     0 - frame sync received
    >0 - frame received
       1 - CRC is valid
       2 - invalid
  Parameters: RxDataInd= -1, RxDataSize= frame length (with fill and sync).
first CRC bit= RxDataSize-16
*/
static int __fastcall INFO01_rx(v34Chan v34Cx) {
 VxxRxChan RxChan;
 int i,v, re, im, dp_re, dp_dv;
  RxChan= vxxRx;

  /*input baseband signal processing*/
  /*RxHsCnt3==Cnt3==number of points within symbol (0-middle)*/
  /*ReVal<<=2; ImVal<<=2;*/ /*scale to facilitate carrier phase adaptation*/
  re= ReVal; im= ImVal;

  /*slice to grid*/
  dp_dv= v34_Slicer(RxChan);
  SUM_SQ2(i,re,im);
  if (re<0) dp_re= -i; else dp_re= i;
  Dp_Re= dp_re; Dp_Im= 0;

  /*carrier phase adaptation*/
  v= (dp_re*im)*dp_dv; i= (abs(v))>>2;
  if (v<0) Carrier-= (unsigned)i; else Carrier+= (unsigned)i;

  /*phase inversion test - timing recovery*/
  RxDpskSr<<= 1u;
  if ((re<0)&&(Pr_Re<0)) {
    /*left half of plane (PI) is marked by 1, rigth by 0*/
    RxDpskSr|= 1u;
  }else if ((re^Pr_Re)<0) {
    /*Re sign change = bit boundary*/
    RxHsCnt3= 2;
    /*RxDpskSr|= ((RxDpskSr>>1u)&1u);*/ /*debouncing (not necessary)*/
  }/*if*/
  if (++RxHsCnt3>=6) RxHsCnt3= 0;
  if (RxHsCnt3) return -1; /*all intermediate points except bit middle are ignored*/

  /*accept bit*/
  RxDataSr<<= 1u; /*shift received bits register*/
  if (MeanAmpl>500) { /*amplitude threshold to prevent noise demodulation*/
    if ((dp_re^RxCp)<0) RxDataSr|= 1u; /*phase inversion means 1*/
  }else { /*assumed to be noise*/
    RxDataSr|= ((RxDataSr>>1u)^1u)&1u;
  }/*if*/
  RxCp= dp_re;

  /*received bit processing*/
  if (RxDataInd<0) { /*waiting for the sync*/
    if ((RxDataSr&0x7ffu)==0x772u) { /*(111 0111 0010) sync is found*/
      RxDataInd= 12; return 0;
    }/*if*/
    return -1;
  }/*if*/
  BIS(RxFrame,RxDataInd,RxDataSr&1u);
  if (++RxDataInd>=RxDataSize) { /*CRC check*/
    RxDataInd= -1;
    Mes1Num4H("v34. INFO frame",RxFrame[0],RxFrame[1],RxFrame[2],RxFrame[3])
    if (BitCRC(RxFrame,12,RxDataSize-12)) {
      Mes1("v34. INFO 0/1 with invalid CRC") return 2;
    }else { return 1;
    }/*if*/
  }/*if*/
  return 0;
}/*INFO01_rx*/



/*MP/MPp receiver. Contains slicer, diff decoder, etc.
  Parameters: RxDataInd= 0.
  Return code: described by MPrx_type
*/

typedef enum {
  MPrx_empty,   /*intermediate state*/
  MPrx_valid,   /*valid MP/CP frame received*/
  MPrx_invalid, /*invalid (wrong CRC) frame received*/
  MPrx_ones     /*long string of ones (E/SCR)*/
} MPrx_type;

static MPrx_type __fastcall MP_rx(v34Chan v34Cx) {
 MPrx_type rc;
 int i, q, re, im;
 unsigned data;
 unsigned short bt;
 VxxRxChan RxChan;
  RxChan= vxxRx;

  /*slicer: x=n*256, where n= 0,1,3,5,...*/
  re= (abs(ReVal)+511)>>9; if (re<1) re= 1; else if (re>MaxRe) re= MaxRe;
  im= (abs(ImVal)+511)>>9; if (im<1) im= 1; else if (im>MaxIm) im= MaxIm;
  /*sliced values*/ i= 0;
  Odd_Re= re; Odd_Im= im;
  Dp_Re= ((re+re-1)<<8); if (ReVal<0) { Dp_Re= -Dp_Re; i|= 4; }
  Dp_Im= ((im+im-1)<<8); if (ImVal<0) { Dp_Im= -Dp_Im; i|= 8; }

  /*retrain request cheking*/
  RxDpskSr<<= 1u; if (((Pr_Re*ImVal)-(Pr_Im*ReVal))<0) RxDpskSr|= 1u;

  /*decision*/
  if (re>>1) i|= 1; if (im>>1) i|= 2; i= Dec16Point[i];

  /*decoder*/
  if ((fon(RxTrain4))||(RxHsSeg==v90_RxdJa)) { /*4-ponts constellation*/
    i&= 3; /*II-bits*/
    data= 4u|Dscrm24_02(&RxScrm,(unsigned)((i-RxCp+4)&3));
    RxCp= i; /*prev point for diff decoder*/
  }else { /*16-points constellation*/
    q= i&12; i&= 3;   /*QQ and II bits*/
    re= (i-RxCp+4)&3; /*diff decoder*/
    RxCp= i;          /*prev point for diff decoder*/
    data= 16u|Dscrm24_04(&RxScrm,(unsigned)(re|q));
  }/*if*/

  /*bit receiver*/ rc= MPrx_empty;
  while (data>1u) {
    RxDataSr= (RxDataSr<<1u)|(data&1u); data>>= 1u;
    if ((RxDataSr&0xfffffu)==0xfffffu) return MPrx_ones; /*20 ones - E or SCR signal*/
    if ((RxDataSr&0x3ffffu)==0x3fffeu) {
      /*17 ones follwed by zero - frame sync sequence*/
      if (RxDataInd>3) { /*check previous frame*/
        RxDataSize= RxDataInd-1; rc= MPrx_valid;
        if (ByteCRC(&RxFrame[1],((RxDataSize-1)<<1))) rc= MPrx_invalid;
      }/*if*/
      /*prepare to receive next frame*/
      RxDataInd= 1; RxBitLen= 1;
    }else if (RxDataInd>0) {
      /*data reception*/
      if (RxBitLen) { /*data rather then start bit*/
        bt= (unsigned short)bits16[RxBitLen-1];
        RxFrame[RxDataInd]= (unsigned short)(RxFrame[RxDataInd] & (~bt));
        if (RxDataSr&1u) RxFrame[RxDataInd]= (unsigned short)(RxFrame[RxDataInd] | bt);
      }/*if*/
      if (++RxBitLen>=17) {
        RxBitLen= 0;
        if (++RxDataInd>155) RxDataInd= 155;
      }/*if*/
    }/*if*/
  }/*while*/
  return rc;
}/*MP_rx*/

/*v90a MP,Jd receiver. Implemented as scrambler bit stream (in zero buffering mode)*/
/*Return code in RxRet*/
#if (_v90a_)
static void __fastcall MPd_rx(v34Chan v34Cx, card32 data) {
 unsigned short bt;

  RxRet= (int)MPrx_empty;
  while (data>1u) {
    RxDataSr= (RxDataSr<<1u)|(data&1u); data>>= 1u;
    if ((RxDataSr&0x3ffffu)==0x3fffeu) {
      /*17 ones follwed by zero - frame sync sequence*/
      if (RxDataInd>3) {
        /*start of the next frame, check previous frame*/
        /*we don't know index of CRC within RxFrame array*/
        /*(number of filling bits may be large), use predefined length*/
        RxRet= (int)MPrx_valid; RxDataSize= 4; /*MP type 0*/
        if ((RxHsSeg==v90_RxaTRN1d)||(RxHsSeg==v90_RxaJd)) RxDataSize= 3; /*Jd*/
        else if (RxFrame[1]&1) RxDataSize= 10; /*MP type 1*/
        if (ByteCRC(&RxFrame[1],(RxDataSize<<1))) RxRet= (int)MPrx_invalid;
      }/*if*/
      /*prepare to receive next frame*/
      RxDataInd= 1; RxBitLen= 1;
    }else if (RxDataInd>0) {
      /*data reception*/
      if (RxBitLen) { /*data rather then start bit*/
        bt= (unsigned short)bits16[RxBitLen-1];
        RxFrame[RxDataInd]&= ~bt; if (RxDataSr&1u) RxFrame[RxDataInd]|= bt;
      }/*if*/
      if (++RxBitLen>=17) { RxBitLen= 0;
        if (++RxDataInd>127) RxDataInd= 127;
      }/*if*/
    }/*if*/
  }/*for*/
  return;
}/*MPd_rx*/
#endif


     /*** V34/V90 RECEIVER. Signal receivers. ***/

/*phase inversion detector, use 3 from 5 median filter*/
static int __fastcall IsPhaseInverse(v34Chan v34Cx) {
 int nl,nh;
  nl= (int)RxDpskSr; nl= OnesFrom5[nl&0x1f];
  nh= (int)RxDpskSr; nh= OnesFrom5[(nh>>5)&0x1f];
  if (((nl<2)&&(nh>3))||((nl>3)&&(nh<2))) return 1; else return 0;
}/*IsPhaseInverse*/

/*MD (echo) receiver*/
static int __fastcall MD_rx(v34Chan v34Cx, int InversionSearch) {
 VxxRxChan RxChan;
 int re,im;
  RxChan= vxxRx;

  /*plane half detector*/
  ReVal<<= 1; ImVal<<= 1; /*to facilitate low-level signal processing*/
  re= ReVal; im= ImVal; RxDpskSr<<= 1u;
  if ((re<0)&&(Pr_Re<0)) RxDpskSr|= 1u;
/*else if ((re^Pr_Re)<0) RxDpskSr|= ((RxDpskSr>>1u)&1u);*/

  /*carrier phase adaptation*/
  if (re<0) { /*left (valid) half*/
    if (InversionSearch) {
      if (im<0) Carrier+= (8u<<22u); else Carrier-= (8u<<22u);
    }else {
      if (im<0) Carrier+= (32u<<22u); else Carrier-= (32u<<22u);
    }/*if*/
  }else { /*right (invalid) half*/
    if (InversionSearch) {
      if (im<0) Carrier-= (2u<<22u); else Carrier+= (2u<<22u);
    }else {
      if (im<0) Carrier+= (32u<<22u); else Carrier-= (32u<<22u);
    }/*if*/
  }/*if*/
  if (InversionSearch) return IsPhaseInverse(v34Cx);
  return 0;
}/*MD_rx*/

/*point 0 rotations receiving*/
static int __fastcall P4_decision(v34Chan v34Cx) {
 VxxRxChan RxChan; unsigned r;
  RxChan= vxxRx; v34_Slicer(RxChan);
  /*find 4-points decision*/
  if (ReVal<0) { /*left half of the complex plane*/
    if (ImVal<0) r= 2; /*180*/ else r= 3; /*270*/
  }else {        /*right half of the complex plane*/
    if (ImVal<0) r= 1; /* 90*/ else r= 0; /*  0*/
  }/*if*/
  Dp_Re= TP4Re[r]; Dp_Im= TP4Im[r];
  /*retrain request check*/
  RxDpskSr<<= 1u; if (((Pr_Re*ImVal)-(Pr_Im*ReVal))<0) RxDpskSr|= 1u;
  return ((int)r);
}/*P4_decision*/

/*Jd signal processing*/
#if (_v90a_)
static void __fastcall Jd_rx(v34Chan v34Cx, int v) {
  RxDpskSr>>= 1u;
  if (v<0) v= 0; else v= 1; /*sign*/
  if (RxCp^v) RxDpskSr|= 0x20u; else RxDpskSr&= ~0x20u;
  RxCp= v;
}/*Jd_rx*/
#endif

/*S-signal processing service*/

/*set S waiting mode*/
static void __fastcall InitWaitForS(v34Chan v34Cx) {
 VxxRxChan RxChan;
 int i;
  RxChan= vxxRx;
  for (i=0; i<3; i++) Btrc[i]= 0; Bind= 0;
  Fill_int(Rs_Re,8,0); Fill_int(Rs_Im,8,0); RxHsCnt2= RxHsCnt3= 0; RxDataSize= 0;
}/*InitWaitForS*/

/*mod 3 without division*/
static int __fastcall mod3(int x) {
  while (x< 3) x+= 3;
  while (x>=3) x-= 3;
  return x;
}/*mod3*/

/*select best timing position*/
static void __fastcall SetBestTiming(v34Chan v34Cx) {
 VxxRxChan RxChan;
 int i, j, a, re, im, Best, BestAmpl, l, m, r;
  RxChan= vxxRx;
  /*find best time position*/
  j= Bind; BestAmpl= Best= im= 0;
  for (i=0; i<3; i++) {
    re= Btrc[mod3(Bind-i)]; a= abs(re);
    if (a>BestAmpl) { BestAmpl= a; im= re; Best= i; }
  }/*for*/
  if (im>0) Best++; else if (im<0) Best--; Best= mod3(Best);
  i= mod3(Bind-Best); l= Btrc[mod3(i-1)]; m= Btrc[i]; r= Btrc[mod3(i+1)];
  switch (RxBaudRate) {
  default:
  case baud_2400: a= 11001; break; /*(180*3*2048/(2*pi))>>4*/
  case baud_3000: a= 10756; break; /*(176*3*2048/(2*pi))>>4*/
  case baud_3200: a= 11001; break; /*(180*3*2048/(2*pi))>>4*/
  case baud_3429: a= 11123; break; /*(182*3*2048/(2*pi))>>4*/
  }/*switch*/

  a= a*m/BestAmpl; a<<=4; j= a>>11;
  RxChan->_Int_Phase-= a;

  Best-= 1; if (Best<0) Best+= 3;
  RxChan->_Mod3= 3; RxChan->_Cnt3= Best;
  /*find gain correction*/
  BestAmpl= 0;
  for (i=0; i<3; i++) {
    j= (RxHsCnt-i)&7; re= Rs_Re[j]; im= Rs_Im[j]; j= (j-3)&7;
    SUM_SQ2(a,(Rs_Re[j]-re),(Rs_Im[j]-im)); /*distance*/
    if (a>BestAmpl) BestAmpl= a;
  }/*for*/
  vxx_rx_CorrectGain(RxChan,TP+TP,BestAmpl>>4);
}/*SetBestTiming*/


/*S-signal detector - find 6-points ellipsys on the complex plane*/
static int __fastcall WaitForS(v34Chan v34Cx) {
 VxxRxChan RxChan;
 int i, re, im, xx,yy;
  RxChan= vxxRx;
  /*store timing data*/
  if (++Bind>=3) Bind= 0;
  Btrc[Bind]= Btrc[Bind] - (Btrc[Bind]>>2) + (RxChan->_TimPhaseErr>>2);
  /*store point*/
  i= RxHsCnt&7; Rs_Re[i]= re= (ReVal<<4); Rs_Im[i]= im= (ImVal<<4);
  /*1 symbol difference (RxHsCnt2(Xdiff))*/ i= (RxHsCnt-3)&7;
  xx= re-Rs_Re[i]; yy= im-Rs_Im[i];
  RxHsCnt2+= ((abs(xx)+abs(yy))>>4)-(RxHsCnt2>>4);
  /*2 symbol difference (RxHsCnt3(Ydiff))*/ i= (RxHsCnt-6)&7;
  xx= re-Rs_Re[i]; yy= im-Rs_Im[i];
  RxHsCnt3+= ((abs(xx)+abs(yy))>>4)-(RxHsCnt3>>4);
  /*ellipsys detector*/
  if ((RxHsCnt2>500)&&((RxHsCnt2>>3)>RxHsCnt3)) { /*ellipsys?*/
    if (++RxDataSize>=62) {
      RxHsCnt2= RxHsCnt3= 0;
      SetBestTiming(v34Cx);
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
static int __fastcall S_rx(v34Chan v34Cx, int GoodEq) {
 VxxRxChan RxChan; int i,v,rc;
  RxChan= vxxRx; P4_decision(v34Cx);

  /*S-statistics*/
  if (GoodEq==0) {
    SUM_SQ2(v,ReVal-Pr_Re,ImVal-Pr_Im);
    RxHsCnt2= RxHsCnt2-(RxHsCnt2>>5)+(v>>5);
    SUM_SQ2(v,ReVal-Old_Re,ImVal-Old_Im);
    RxHsCnt3= RxHsCnt3-(RxHsCnt3>>5)+(v>>5);
    Rs_Im[3]= Rs_Im[2]; Rs_Im[2]= Rs_Im[1]; Rs_Im[1]= Rs_Im[0];
    if (v>(RxHsCnt2>>1)) Rs_Im[0]= v; else Rs_Im[0]= 0;
  }/*if*/

  /*0 or -90 rotation rather then slicer*/
  if (RxDpskSr&1u) i= 0; else i= 3;
  Dp_Re= TP4Re[i]; Dp_Im= TP4Im[i]; Odd_Re= Odd_Im= 6;

  /*fast carrier recovery*/
  if ((RxHsCnt<=45)&&((i)||(GoodEq))) {
    v= ((Dp_Re*ImVal)-(Dp_Im*ReVal))*(int)Odd_Dv_Table[ind_25_25(6,6)]; i= abs(v);
    if (v<0) Carrier-= (unsigned)i; else Carrier+= (unsigned)i;
  }/*if*/
  if ((RxHsCnt>45)&&(!GoodEq)) {
    if (i) EFon(vxx_EF_EnablePhaseDPLL);
    else   EFoff(vxx_EF_EnablePhaseDPLL);
  }/*if*/

  /*time dependend actions*/ rc= 0;
  if (RxHsCnt==16) {
    EFon(vxx_EF_EnableAgc); /*turn on AGC adaptation*/
    if (GoodEq==0) vxx_rx_SetSlowAgc(RxChan,1);
  }else if (RxHsCnt==45) {
    if (GoodEq) EFon(vxx_EF_EnablePhaseDPLL); /*turn on carrier recovery*/
  }else if (RxHsCnt==75) {
    EFon(vxx_EF_EnableBecmDPLL);
  }else if (RxHsCnt>80) { /*wait for 180/270 (S=>NS transition)*/
    if (GoodEq) { /*we have trained equalizer, use rotation direction*/
      v= (int)(RxDpskSr&3u);
      if ((v==3)||(v==0)) { /*S=>NS found*/
        vxx_rx_SetSlowAgc(RxChan,1); P4_decision(v34Cx); rc= 1;
      }/*if*/
    }else { /*large ISI, use heuristics*/
      ABS(v,(Rs_Im[1]-Rs_Im[2]));
      if ((Rs_Im[1]>Rs_Im[0])&&(Rs_Im[2]>Rs_Im[3])&&((Rs_Im[1]-Rs_Im[0])>v)) {
        Dp_Re= TP4Re[2]; Dp_Im= TP4Im[2]; rc= 1;
      }/*if*/
    }/*if*/
  }/*if*/
  if (rc) { EFon(vxx_EF_EnablePhaseDPLL|vxx_EF_EnableBecmDPLL); }
  return rc;
}/*S_rx*/


/*S4 S-signal in rate renegotiations, we must detect and use this signal*/

/*waiting for the S4 (part of the rate renegotiations)
  return 1 - S found or 2 - retrain request detected
*/
static int __fastcall PreS4_rx(v34Chan v34Cx) {
 VxxRxChan RxChan; unsigned ui;
  RxChan= vxxRx;
  if (RxHsCnt<=1) RxDpskSr= 0x12345678u;
  RxDpskSr<<= 1u; if (((Pr_Re*ImVal)-(Pr_Im*ReVal))<0) RxDpskSr|= 1u;
  ui= (RxDpskSr&0xffffffu);
  if ((ui==0x555555u)||(ui==0xaaaaaau)) return 1;        /*phase signes interleaving=S*/
  if ((RxDpskSr==0u)||(RxDpskSr==0xffffffffu)) return 2; /*same phase signes = retrain*/
  return 0;
}/*PreS4_rx*/

/*S4 receiver, timing assumed to be good (part of the rate renegotiations)*/
static int __fastcall S4_rx(v34Chan v34Cx) {
 VxxRxChan RxChan; int i,v;
  RxChan= vxxRx; P4_decision(v34Cx);
  /*0 or -90 rotation rather then slicer*/
  if (RxDpskSr&1u) i= 0; else i= 3;
  Dp_Re= TP4Re[i]; Dp_Im= TP4Im[i];
  if (RxHsCnt<25) {
    /*fast carrier recovery*/
    /*for point -90/+270 only (+-180 hints)*/
    v= ((Dp_Re*ImVal)-(Dp_Im*ReVal))*(int)Odd_Dv_Table[ind_25_25(Odd_Im,Odd_Re)];
    i= abs(v);
    if (v<0) Carrier-= (unsigned)i; else Carrier+= (unsigned)i;
  }else if (RxHsCnt==25) {
    /*turn on carrier recovery,AGC*/
    EFon(vxx_EF_EnablePhaseDPLL|vxx_EF_EnableAgc);
    vxx_rx_SetSlowAgc(RxChan,0);
  }else if (RxHsCnt==60) {
    vxx_rx_SetSlowAgc(RxChan,1);
  }else if (RxHsCnt>70) { /*wait for 180/270*/
    v= (int)(RxDpskSr&3u);
    if ((v==3)||(v==0)) { /*S=>NS found*/
      P4_decision(v34Cx); return 1;
    }/*if*/
  }/*if*/
  return 0;
}/*S4_rx*/


/*PP-signal (48*6=288 training sequence) receiver*/
static void __fastcall PP_rx(v34Chan v34Cx) {
/*BM. Now we can't use fast trainig algoritm - spectral division too expensive
  procedure for small-block systems. This is an attempt to use this sequence for
  LMS-based training. PP sequence is not good for LMS train but sometimes it is
  better then nothing.
*/
 VxxRxChan RxChan; int i;
  RxChan= vxxRx; v34_Slicer(RxChan);
  if (RxHsCnt==10) {
    /*turn on equalizer train*/
    EFon(vxx_EF_EnableEqualize|vxx_EF_EnableFullEqualize|vxx_EF_FastErrorLimit);
    Set_PP_Timing;
  }else if (RxHsCnt==256) { /*turn off adaptation*/
    EFoff(vxx_EF_EnableEqualize|vxx_EF_EnableFullEqualize|vxx_EF_FastErrorLimit);
  }/*if*/
  i= (int)PP_sequence[RxHsCnt-1];
  Dp_Re= (int)PP_Re[i]; Dp_Im= (int)PP_Im[i];
}/*PP_rx*/

/*L-signal processor (our probing)*/
static void __fastcall ProcessReceivedL(v34Chan v34Cx, int L1) {
 PntrDftpcProperties tp;
  tp= &vxxRx->_dftc;
  if (L1) { Mes1("v34. L1 values:") }
  else    { Mes1("v34. L2 values:") }
  Mes1Num1D("v34. L1/L2 0150:",tp->value[ 0])
  Mes1Num1D("v34. L1/L2 0300:",tp->value[ 1])
  Mes1Num1D("v34. L1/L2 0450:",tp->value[ 2])
  Mes1Num1D("v34. L1/L2 0600:",tp->value[ 3])
  Mes1Num1D("v34. L1/L2 0750:",tp->value[ 4])
  Mes1Num1D("v34. L1/L2 0900:",tp->value[ 5])
  Mes1Num1D("v34. L1/L2 1050:",tp->value[ 6])
  Mes1Num1D("v34. L1/L2 1200:",tp->value[ 7])
  Mes1Num1D("v34. L1/L2 1350:",tp->value[ 8])
  Mes1Num1D("v34. L1/L2 1500:",tp->value[ 9])
  Mes1Num1D("v34. L1/L2 1650:",tp->value[10])
  Mes1Num1D("v34. L1/L2 1800:",tp->value[11])
  Mes1Num1D("v34. L1/L2 1950:",tp->value[12])
  Mes1Num1D("v34. L1/L2 2100:",tp->value[13])
  Mes1Num1D("v34. L1/L2 2250:",tp->value[14])
  Mes1Num1D("v34. L1/L2 2400:",tp->value[15])
  Mes1Num1D("v34. L1/L2 2550:",tp->value[16])
  Mes1Num1D("v34. L1/L2 2700:",tp->value[17])
  Mes1Num1D("v34. L1/L2 2850:",tp->value[18])
  Mes1Num1D("v34. L1/L2 3000:",tp->value[19])
  Mes1Num1D("v34. L1/L2 3150:",tp->value[20])
  Mes1Num1D("v34. L1/L2 3300:",tp->value[21])
  Mes1Num1D("v34. L1/L2 3450:",tp->value[22])
  Mes1Num1D("v34. L1/L2 3600:",tp->value[23])
  Mes1Num1D("v34. L1/L2 3750:",tp->value[24])

  /*find prefilters and other caps*/
  if (L1==0) {
    Mes1Num2D("v34. Am150,Am300:",Rs_Re[0],Rs_Re[1])
    Select_Rx_Caps(Rx_Caps,tp->value,Rs_Re[0],Rs_Re[1]);
    Mes1Num6H("v34. Rx_Caps:",Rx_Caps[0],Rx_Caps[1],Rx_Caps[2],Rx_Caps[3],Rx_Caps[4],Rx_Caps[5])
    /*select rx baud rate and bit rate*/
    if       (Rx_Caps[baud_3429]&0xf000) { /*3429 is enabled*/
      RxBaudRate= baud_3429; RxBaudSec= 3429;
    }else if (Rx_Caps[baud_3200]&0xf000) { /*3200 is enabled*/
      RxBaudRate= baud_3200; RxBaudSec= 3200;
    }else if (Rx_Caps[baud_3000]&0xf000) { /*3000 is enabled*/
      RxBaudRate= baud_3000; RxBaudSec= 3000;
    }else { /*2400 is enabled*/
      RxBaudRate= baud_2400; RxBaudSec= 2400;
    }/*if*/
    RxBitRate= MaxBps[RxBaudRate];
    RxBitRateLimit= BpsLimit(RxBaudRate,RxBitRate);
  }/*if*/
}/*ProcessReceivedL*/

/*v34 procedure to process E-signal*/
static int __fastcall v34_WaitForE(v34Chan v34Cx, MPrx_type rcvd) {
 VxxRxChan RxChan; int ret;

  RxChan= vxxRx; ret= 0;
  if (fon(ClearDownRequest)) { /*we are in the cleardown state*/
    if ((rcvd==MPrx_ones)||(RxHsCnt>(int)(RxRTD<<1u))) {
      /*if we are in E waiting state then skip 2 roundtrips */
      /*else (we are in MP/MP' waiting state then we may use any delay*/
      if (CallSide) { Mes1("v34. RxcE=>cleardown") TxHsSeg= v34_TxcZero; }
      else          { Mes1("v34. RxaE=>cleardown") TxHsSeg= v34_TxaZero; }
      RxHsSeg= v34_RxEmpty;
      ret= (vxx_event_CD_OFF|vxx_event_RTS_OFF|vxx_event_RTR_OFF);
      ret|= (int)cleardown_dmd;
    }/*if*/
    return ret;
  }/*if*/
  if (rcvd==MPrx_ones) { /*E found, goto data mode*/
    if (CallSide) { RxMes("v34. RxcE=>RxcOnes") NewRxState(v34_RxcOnes); }
    else          { RxMes("v34. RxaE=>RxaOnes") NewRxState(v34_RxaOnes); }
    SetDecoderParameters(v34Cx); SetAnalogueRxConstellation(v34Cx,0);
    fset(RxTrain4|RetrainInProgress);
    EFon(vxx_EF_Enable_Precode);
    vxx_rx_ToDataMode(RxChan);
    /*BM. Some modems transmit E and B1 signals at slightly different power.
      To save our equalizer we temporary disable equalizer training and
      enable fast AGC adaptation.
    */
    vxx_rx_SetSlowAgc(RxChan,0);
    EFoff(vxx_EF_EnableEqualize);
  }/*if*/
  return ret;
}/*v34_WaitForE*/

/*v90 procedure to process E-signal*/
#if (_v90d_)
static int __fastcall v90d_WaitForE(v34Chan v34Cx, MPrx_type rcvd) {
 VxxRxChan RxChan; int ret;

  RxChan= vxxRx; ret= 0;
  if (fon(ClearDownRequest)) { /*we are in the cleardown state*/
    if ((rcvd==MPrx_ones)||(RxHsCnt>(int)(RxRTD<<1u))) {
      /*if we are in E waiting state then skip 2 roundtrips */
      /*else (we are in MP/MP' waiting state then we may use any delay*/
      Mes1("v90. RxdE=>cleardown")
      TxHsSeg= v34_TxcZero; RxHsSeg= v34_RxEmpty;
      ret= (vxx_event_CD_OFF|vxx_event_RTS_OFF|vxx_event_RTR_OFF);
      ret|= (int)cleardown_dmd;
    }/*if*/
    return ret;
  }/*if*/
  /*we waiting for the E*/
  if ((rcvd==MPrx_ones)&&(f2on(MP_CP_received))) {
    /*E found, goto data mode*/
    RxMes("v90. RxdE=>RxdB1") NewRxState(v90_RxdB1);
    if ((TxHsSeg==v90_TxdData)||(TxHsSeg==v90_TxdB1d)) f2clr((MP_CP_received|MPp_CPp_received));
    SetDecoderParameters(v34Cx); SetAnalogueRxConstellation(v34Cx,0);
    fset(RxTrain4|RetrainInProgress);
    EcSwitchSlowTrain(EcCx,1);
    EFon(vxx_EF_Enable_Precode);
    vxx_rx_ToDataMode(RxChan);
    /*BM. Some modems transmit E and B1 signals at slightly different power.
      This may be a result of different interpretation of power calculation.
      To save our equalizer we temporary disable equalizer training and
      enable fast AGC adaptation.
    */
    vxx_rx_SetSlowAgc(RxChan,0);
    EFoff(vxx_EF_EnableEqualize);
  }/*if*/
  return ret;
}/*v90d_WaitForE*/
#endif


     /*** V34/V90 RECEIVER. Handshaking. ***/


/*v90d receiver - QAM acceptor which receives v90 analogue signal*/
#if (_v90d_)
static int __fastcall v90d_Hs_Acceptor(VxxRxChan RxChan) {
 int ret,i;
 v34Chan v34Cx;

  v34Cx= (v34Chan)RxChan->_AcceptorChan; /*get v34 channel descriptor*/
  RxHsCnt++; ret= 0;

  switch (RxHsSeg) {

  case v90_RxdJa: /*waiting for the Ja (and receiving)*/
    if (RxHsCnt<=1) RxDataInd= 0;
    if ((RxHsCnt&255)==1) { Mes1Num2D("v90. Ja train quality:",MeanErr>>4,(Tsum>>TK2)) }
    /*tsum= tsum-(tsum>>10)+(Tsum>>TK2);*/ /*clock offset estimation*/
    i= (int)MP_rx(v34Cx);
    if ((RxHsCnt2==0)&&(i==(int)MPrx_valid)) {
      /*valid frame received*/
      Mes1("v90. Ja received")
      i= v90_DecodeJa(&v90Ex,&RxFrame[1],RxDataSize-2);
      if (i>=0) {
        /*valid Ja received, start digital transmitter*/
        if (i) f2clr(with_DIL); else f2set(with_DIL);
        TxGo= v90_TxdPh3; TxGoDelay= RxSamNum+SndRcvBalance+800u;
        RxHsCnt2= (int)(RxRTD>>1u);
      }else { /*debugging trap*/
        Mes1("v90. Incorrect Ja format")
      }/*if*/
    }else if (RxHsCnt2>0) {
      if (++RxHsCnt2>(int)RxRTD) {
        NewRxState(v90_RxdPreS1);
        /*prepare to detect S signal*/
        /*tsum= (tsum>>10)<<TK2;*/ /*save cumulated timing error*/
        tsum= Tsum;
        Mes1Num1D("v90. Tsum:",(Tsum>>TK2))
        vxx_rx_SetScaling(RxChan,TPam,EqHighMf,EqSlowMf,TP,0);
        /*disable all receiver adaptations (to skip silence)*/
        EFoff(vxx_EF_EnableAgc|vxx_EF_EnableBecmDPLL|vxx_EF_EnablePhaseDPLL);
        EFoff(vxx_EF_EnableEqualize|vxx_EF_EnableFullEqualize|vxx_EF_FastErrorLimit);
        EFoff(vxx_EF_LockupHint|vxx_EF_EnableDft|vxx_EF_EnableDft15);
        EFoff(vxx_EF_Enable_NWF|vxx_EF_Enable_NWF_Train);
      }/*if*/
    }/*if*/
    if (RxHsCnt>(RxBaudSec<<3)) { /*8sec timer*/
      RxMes("v90. RxcTRN1=>Retrain (Ja not found)") Force_v34_Retrain(v34Cx);
    }/*if*/
    break;
  case v90_RxdPreS1: /*echo canceller train then wait for the S*/
    if (TxHsSeg<v90_TxdJd) {
      /*we are transmitting TRN1d and train our echo canceller*/
      if ((RxHsCnt&511)==1) {
        /*trace residual incoming signal level*/
        Mes1Num1D("v90. EchoAmpl:",MeanAmpl)
      }/*if*/
    }else {
      if (Mod3) { /*3T demodulation rate to detect S*/
        Mod3= 0; InitWaitForS(v34Cx); Set_S2_Timing;
      }else {
        /*we are transmitting Jd and waiting for the S*/
        if (WaitForS(v34Cx)) { /*S found*/
          RxMes("v90. RxdPreS1=>RxdS1") NewRxState(v90_RxdS1);
          /*force tx to Jd and transmit Jd',DIL,...*/
          TxGo= v90_TxdJdd; TxGoDelay= RxSamNum+SndRcvBalance;
          Mes1Num2D("v90. EchoCenter,EchoValue:",EcGetCenter(EcCx),EcGetCenterValue(EcCx))
        }/*if*/
      }/*if*/
    }/*if*/
    if (RxHsCnt>(RxBaudSec<<5)) {
      RxMes("v90. RxdPreS1=>Retrain") Force_v34_Retrain(v34Cx);
    }/*if*/
    break;
  case v90_RxdS1: /*sync, waiting for the NS1, Fb=Fs*/
    Tsum= tsum;
    if (S_rx(v34Cx,1)) {
      /*S=>NS transition found, force transmitter to send Jd',...*/
      RxMes("v90. RxdS1=>RxdNS1") NewRxState(v90_RxdNS1); RxHsCnt= 2;
    }else if (RxHsCnt>(int)(RxRTD<<1u)) {
      RxMes("v90. RxdS1=>Retrain (S=>NS not found)") Force_v34_Retrain(v34Cx);
    }/*if*/
    break;
  case v90_RxdNS1: /*skip 16 points*/
    Tsum= tsum;
    P4_decision(v34Cx);
    if (RxHsCnt>=15) {
      if (f2on(with_DIL)) { /*DIL requested, we must receive SCR*/
        RxMes("v90. RxdNS1=>RxdSCR0") NewRxState(v90_RxdSCR0);
        /*disable all receicver adaptations (silence)*/
        EFoff((vxx_EF_EnableAgc|vxx_EF_EnableBecmDPLL|vxx_EF_EnablePhaseDPLL));
        EFoff((vxx_EF_EnableEqualize|vxx_EF_EnableFullEqualize|vxx_EF_FastErrorLimit));
        EFoff((vxx_EF_LockupHint|vxx_EF_EnableDft|vxx_EF_EnableDft15));
        /*prepare to detect S-signal*/
        InitWaitForS(v34Cx); Mod3= 0; RxDataInd= 0;
      }else { /*DIL absent, goto CPt receiving*/
        RxMes("v90. RxdNS1=>RxdCPt") NewRxState(v90_RxdCPt);
      }/*if*/
    }/*if*/
    break;
  case v90_RxdSCR0: /*SCR0 is silence or ones - skip (wait for the next S)*/
    /*this is not so good but we are using 3T demodulation rate*/
    if ((RxHsCnt>200)&&(WaitForS(v34Cx))) { /*S found*/
      RxMes("v90. RxdSCR0=>RxdS_CPt") NewRxState(v90_RxdS_CPt);
    }/*if*/
    if (RxHsCnt>(RxBaudSec<<4)) {
      RxMes("v90. RxdSCR0=>Retrain") Force_v34_Retrain(v34Cx);
    }/*if*/
    break;
  case v90_RxdS_CPt: /*S before CPt*/
    Tsum= tsum;
    if (S_rx(v34Cx,1)) {
      /*S=>NS found, force transmitter to finish DIL and start Ri*/
      RxMes("v90. RxdS_CPt=>RxdNS_CPt") NewRxState(v90_RxdNS_CPt); RxHsCnt= 2;
      TxGo= v90_TxdRi; TxGoDelay= RxSamNum+SndRcvBalance;
    }else if (RxHsCnt>1000) {
      RxMes("v90. RxdS2=>Retrain (S=>NS not found)") Force_v34_Retrain(v34Cx);
    }/*if*/
    break;
  case v90_RxdNS_CPt: /*NS before CPt*/
    Tsum= tsum;
    P4_decision(v34Cx);
    if (RxHsCnt>=15) {
      /*start of CPt reception, set handshaking constellation*/
      RxMes("v90. RxdNS_CPt=>RxdCPt") NewRxState(v90_RxdCPt);
      Set_TRN2_1_Timing;
    }/*if*/
    break;
  case v90_RxdCPt: /*wait for CPt*/
    Tsum= tsum; /*timing reovery*/
    if (RxHsCnt<=1) {
      /*set rx scaling according to requested in Jd*/
      SetAnalogueRxConstellation(v34Cx,1); /*set init (handshaking) constellation*/
      vxx_rx_SetScaling(vxxRx,Train_Ampl,EqLowMf,EqSlowMf,256,0);
      Mes1Num1D("v90. TrainAmpl:",Train_Ampl)
      RxDataInd= 0; /*init frame receiver*/
    }/*if*/
    if (((MP_rx(v34Cx))==MPrx_valid)&&(TxHsSeg==v90_TxdRi)) {
      /*valid frame received and we are transmitting Ri*/
      i= CP_decode(v34Cx,1,1)&0xf;
      if ((v90_frame_type)i==fr_ClearDownRequest) {
        Mes2("v90. Cleardown")
        ret= (vxx_event_CD_OFF|vxx_event_RTS_OFF|vxx_event_RTR_OFF);
        ret|= (int)cleardown_dmd;
      }else if ((v90_frame_type)i==fr_CPt) {
        /*this is CPt, store for future use*/
        size_CP_MP= RxDataSize-2;
        Move_short((short*)&RxFrame[1],(short*)last_CP_MP,size_CP_MP);
        /*force tx to send TRN2d*/
        TxGo= v90_TxdTRN2d; TxGoDelay= RxSamNum+SndRcvBalance;
        /*next rx state*/
        RxMes("v90. RxdCPt=>RxdSCR") NewRxState(v90_RxdSCR);
        Set_TRN2_2_Timing;
      }/*if*/
    }/*if*/
    if (RxHsCnt>=(RxBaudSec<<1)) {
      RxMes("v90. RxdCpt=>Retrain (CPt not found)") Force_v34_Retrain(v34Cx);
    }/*if*/
    break;
  case v90_RxdPreS_rate: /*wait for S in rate*/
    /*rate renegotiation initiated by me, we send Rd,NRd,TRN2d,... and wait S*/
    if (RxHsCnt<=1) { RxMes("v90. RxdPreS_rate") }
    i= PreS4_rx(v34Cx);
    if (i) { /*something found*/
      if (i>1) { RxMes("v90. RxdPreS_rate=>Retrain (request)") Force_v34_Retrain(v34Cx); }
      else     { RxMes("v90. RxdPreS_rate=>RxdS_rate") NewRxState(v90_RxdS_rate); }
    }else if (RxHsCnt>(RxBaudSec<<4)) {
      RxMes("v90. RxdPreS_rate=>Retrain (no S)") Force_v34_Retrain(v34Cx);
    }/*if*/
    break;
  case v90_RxdS_rate: /*S_rate - 128 0-90 alternations*/
    /*receiving S and waiting for the S=>NS transition*/
    if (S4_rx(v34Cx)) { /*S=>NS*/
      RxMes("v90. RxdS_rate=>RxdNS_rate") NewRxState(v90_RxdNS_rate);
    }else if (RxHsCnt>(int)(RxRTD+(RxBaudSec>>1))) { /*timeout= roudtrip+0.5sec*/
      RxMes("v90. RxdS_rate=>Retrain (NS not found)") Force_v34_Retrain(v34Cx);
    }/*if*/
    break;
  case v90_RxdNS_rate: /*16 180-270 alternations*/
    P4_decision(v34Cx);
    if (RxHsCnt>=15) {
      RxMes("v90. RxdNS_rate=>RxdSCR") NewRxState(v90_RxdSCR);
      RxDataInd= 0; RxDpskSr= 0x55555555; hsize= 1;
      /*set rx to rate scaling*/
      SetAnalogueRxConstellation(v34Cx,0);
      vxx_rx_SetScaling(vxxRx,Train_Ampl,EqLowMf,EqSlowMf,256,0);
      Mes1Num1D("v90. TrainAmpl:",Train_Ampl)
    }/*if*/
    break;
  case v90_RxdSCR: /*SCR-scrambled ones*/
    /*we are receiveing SCR and use it as TRN2 in the v34*/
    if (RxHsCnt<=1) RxDataInd= 0; /*reset frame receiver*/
    if ((RxHsCnt<1200)&&(foff(RateInProgress))) Tsum= tsum;
    if ((RxHsCnt&127)==1) { Mes1Num2D("v90. RxdSCR quality",MeanErr>>4,Tsum>>TK2) }
    MP_rx(v34Cx);
    if (RxHsCnt==300) {
      /*enable equalizer train*/
      EFon((vxx_EF_EnableEqualize|vxx_EF_EnableFullEqualize));
      /*turn on NWF train*/
      EFon(vxx_EF_Enable_NWF);
      vxx_rx_SetScaling(vxxRx,Train_Ampl,EqLowMf,EqLowMf,256,0);
    }else if (RxHsCnt==2500) {
      vxx_rx_SetScaling(vxxRx,Train_Ampl,EqSlowMf,EqSlowMf,256,0);
      if (foff(RateInProgress)) {
        Set_TRN2_3_Timing;
        EFon(vxx_EF_Enable_NWF_Train);
      }/*if*/
    }else if (RxHsCnt>=3600) {
      RxMes("v90. RxdSCR=>RxdCP") NewRxState(v90_RxdCP);
      if (foff(RateInProgress)) { Set_Final_Timing; }
    }else {
#if 0
      if ((foff(RateInProgress))&&(RxHsCnt>1500)) {
        i= Tsum>>TK2; i= abs(i);
        if (i<4) { /*TK2= 0;*/ Tsum= 0; tsum= 0; }
      }/*if*/
#endif
      CheckRetrain1(v34Cx);
    }/*if*/
    break;
  case v90_RxdCP: /*CP/MP exchange*/
    /*we are receiving CP/CP' and controlling our transmitter*/
    if ((RxHsCnt&511)==1) {
      Mes1Num2D("v90. CP receiving. RxHsCnt, Quality:",RxHsCnt,(MeanErr>>4))
    }/*if*/
    switch (MP_rx(v34Cx)) {
    case MPrx_valid: /*valid MP/CP frame received*/
      i= CP_decode(v34Cx,1,1); /*decode frame*/
      size_CP_MP= RxDataSize-2;
      Move_short((short*)&RxFrame[1],(short*)last_CP_MP,size_CP_MP);
      if (f2off(MP_CP_received)) { /*wait for the 1-st CP/CPs*/
        switch ((v90_frame_type)(i&0xf)) {
        case fr_CP: /*CP*/
          f2set(MP_CP_received); break;
        case fr_CPs: /*CPs*/
          f2set((MP_CP_received|silence_request)); break;
        case fr_ClearDownRequest: /*cleardown*/
          f2set(MP_CP_received); fset(ClearDownRequest); break;
        default:  break;
        }/*switch*/
      }/*if*/
      if ((f2off(MPp_CPp_received))&&(i&0x100)) { /*1-st CP'/Cps' received*/
        switch ((v90_frame_type)(i&0xf)) {
        case fr_CP: /*1-st CP' received*/
          /*fix & store CP for future use*/
          f2set(MPp_CPp_received); RxHsCnt= RxHsCnt2= RxHsCnt3= 0;
          TxGo= v90_TxdEd; TxGoDelay= RxSamNum+SndRcvBalance;
          RxMes("v90. RxdCp=>RxdE") NewRxState(v90_RxdE);
          break;
        case fr_CPs: /*1-st CPs' received*/
          /*fix & goto SCR2 receiving*/
          f2set(MPp_CPp_received); RxHsCnt= RxHsCnt2= RxHsCnt3= 0;
          TxGo= v90_TxdSilence; TxGoDelay= RxSamNum+SndRcvBalance;
          RxMes("v90. RxdCp=>RxdSCR2") NewRxState(v90_RxdSCR2);
          break;
        case fr_ClearDownRequest: /*ClearDownRequest acknowledged*/
          ret= (vxx_event_CD_OFF|vxx_event_RTS_OFF|vxx_event_RTR_OFF);
          ret|= (int)cleardown_dmd;
          break;
        default: break;
        }/*switch*/
      }/*if*/
      break;
    case MPrx_invalid: /*invalid*/
      Mes1("v90. CP with invalid CRC")
      break;
    case MPrx_ones:
      ret= v90d_WaitForE(v34Cx,MPrx_ones);
      if (RxHsSeg!=v90_RxdCP) {
        Mes1("v90. RxdCp=>RxdB1 (E before CPp received)")
        f2set(MPp_CPp_received);
        TxGo= v90_TxdEd; TxGoDelay= RxSamNum+SndRcvBalance;
      }/*if*/
      break;
    default:
      break;
    }/*switch*/
    CheckRetrain1(v34Cx);
    break;
  case v90_RxdSCR2: /*training during rate with silence requested*/
    /*we are waiting for the SCR and then return to the CP/CP' exchange*/
    if ((RxHsCnt&511)==1) {
      Mes1Num2D("v90. SCR2 receiving. RxHsCnt, Quality:",RxHsCnt,(MeanErr>>4))
    }/*if*/
    if ((MP_rx(v34Cx)==MPrx_valid)&&(TxHsSeg==v90_TxdSilence)&&(CP_decode(v34Cx,0,1)==fr_CP)) {
      /*we are transmitting silence and receiving valid frame(s)*/
      CP_decode(v34Cx,1,1); /*trace*/
      TxGo= v90_TxdRt; TxGoDelay= RxSamNum+SndRcvBalance;
      f2clr((MP_CP_received|MPp_CPp_received|silence_request));
      RxMes("v90. RxdSCR2=>RxdCP") NewRxState(v90_RxdCP);
    }/*if*/
    CheckRetrain1(v34Cx);
    break;
  case v90_RxdE: /*waiting for the E*/
    if ((RxHsCnt&511)==1) {
      Mes1Num2D("v90. E waiting. RxHsCnt, Quality:",RxHsCnt,(MeanErr>>4))
    }/*if*/
    ret= v90d_WaitForE(v34Cx,MP_rx(v34Cx));
    if (CheckRetrain1(v34Cx)) {
      ret= (vxx_event_CD_OFF|vxx_event_RTS_OFF|vxx_event_RTR_OFF);
      ret|= (int)cleardown_dmd;
    }/*if*/
    break;

  default:
    break;
  }/*switch*/

  return ret;
}/*v90d_Hs_Acceptor*/
#endif

/*v90 analogue receiver - "digital" demodulator (for debugging only)*/
#if (_v90a_)
static int __fastcall v90a_Hs_Demodulate(v34Chan v34Cx, short *Data, int Size, int *Handled) {
 int i, v, x, ret= 0, handled= 0;

  while (Size>0) {
    RxHsCnt++; if (++RxHsCnt2>=6) RxHsCnt2= 0; /*data frame counter*/
    RxSamNum++; v= (int)(*Data++); handled++; Size--;
    DbgScan(v>>5)
    switch(RxHsSeg) {
    case v90_RxaPreSd: /*Sd detector*/
      if (RxHsCnt<=1) {
        RxDpskSr= 0u; Fill_int(Rs_Im,8,0); Fill_int(Rs_Re,8,0);
      }/*if*/
      /*use AMDF to detect 6T period - Sd*/
      i= RxHsCnt&7; Rs_Re[i]= v;
      x= v-Rs_Re[(i-3)&7]; x= abs(x);
      Rs_Im[0]+= ((x>>4)-(Rs_Im[0]>>4)); /*3 sym difference*/
      x= v-Rs_Re[(i-6)&7]; x= abs(x);
      Rs_Im[1]+= ((x>>4)-(Rs_Im[1]>>4)); /*6 sym difference*/
      if (Rs_Im[0]>(Rs_Im[1]<<4)) { /*Sd found*/
        RxMes("v90. RxaPreSd=>RxaSd") NewRxState(v90_RxaSd);
        TxGo= v90_Txa5s; TxGoDelay= RxSamNum+SndRcvBalance;
        RxHsAmpl= Rs_Im[0]>>1; /*threshold*/ RxDpskSr= 0u;
      }/*if*/
      if (RxHsCnt>16000) {
        RxMes("v90. RxaPreSd=>Retrain") Force_v34_Retrain(v34Cx);
      }/*if*/
      break;
    case v90_RxaSd: /*Sd=>NSd transition detector, find 6*T syncronization*/
      RxDpskSr<<= 2u;
      if (v< -RxHsAmpl) RxDpskSr|= 2u; /*negative*/
      if (v>  RxHsAmpl) RxDpskSr|= 1u; /*posiitive*/
      x= (int)RxDpskSr&0xffffff;
      if ((x==0x462891)||(x==0x891462)) {
        RxMes("v90. RxaSd=>RxaNSd") NewRxState(v90_RxaNSd);
        RxHsCnt= 6; RxHsCnt2= 0; /*this is 1-st data frame of the NSd*/
      }/*if*/
      if (RxHsCnt>400) {
        RxMes("v90. RxaSd=>Retrain") Force_v34_Retrain(v34Cx);
      }/*if*/
      break;
    case v90_RxaNSd: /*skip NSd*/
      if ((RxHsCnt2==0)&&(RxHsCnt>=48)) {
        RxMes("v90. RxaNSd=>RxaTRN1d") NewRxState(v90_RxaTRN1d);
        ResetScrmOutputStream(&RxScrm,1); /*descrambler into zero buf mode*/
        SetOutBitStream(&RxScrm,(OutputStream_t)MPd_rx); /*bit stream*/
        SetScrmId(&RxScrm,(void*)v34Cx);  /*channel id to v34*/
        /*prepare Jd receiver*/
        RxDataInd= 0; RxRet= (int)MPrx_empty;
        RxDpskSr= 0u; RxDataSr= 0x5555u;
      }/*if*/
      break;
    case v90_RxaTRN1d: /*skip TRN1d, Jd detector*/
      Jd_rx(v34Cx,v);
      if ((RxHsCnt2==0)&&(TxHsSeg==v90_Txa5s)) {
        /*data frame boundary & we are transmitting silence*/
        PutNbits(&RxScrm,(card32)RxDpskSr,6);
        if (RxRet==(int)MPrx_valid) { /*valid Jd received*/
          Jd_decode(v34Cx); /*decode Jd*/
          RxMes("v90. RxaJd=>RxaJdd") NewRxState(v90_RxaJd);
          /*force tx to send S*/
          TxGo= v90_TxaS; TxGoDelay= RxSamNum+SndRcvBalance;
        }else if (RxRet==(int)MPrx_invalid) {
          Mes2("v90. wrong Jd received")
        }/*if*/
      }/*if*/
      if (RxHsCnt>40000) {
        RxMes("v90. RxaTRN1d=>Retrain") Force_v34_Retrain(v34Cx);
      }/*if*/
      break;
    case v90_RxaJd: /*receiving Jd, Jd' detection*/
      Jd_rx(v34Cx,v);
      if (RxHsCnt2==0) { /*data frame boundary*/
        PutNbits(&RxScrm,(card32)RxDpskSr,6);
        if ((RxDataSr&0xfffu)==0u) { /*Jd' = 12 zeroes*/
          RxMes("v90. RxaJd=>RxaDIL") NewRxState(v90_RxaDIL);
          /*force tx to send NS,SCR0*/
          TxGo= v90_TxaNS; TxGoDelay= RxSamNum+SndRcvBalance;
        }/*if*/
      }/*if*/
      if (RxHsCnt>8000) {
        RxMes("v90. RxaJd=>Retrain") Force_v34_Retrain(v34Cx);
      }/*if*/
      break;
    case v90_RxaDIL: /*skip DIL signal*/
      if ((RxHsCnt2==0)&&(RxHsCnt>=2000)&&(TxHsSeg==v90_TxaSCR0)) {
        /*data frame boundary&DIL limit*/
        RxMes("v90. RxaDIL=>RxaRi") NewRxState(v90_RxaRi);
        /*force tx to send S,NS,CPt*/
        TxGo= v90_TxaS_CPt; TxGoDelay= RxSamNum+SndRcvBalance; RxDpskSr= 0u;
      }/*if*/
      break;
    case v90_RxaRi: /*Ri detection*/
      RxDpskSr<<= 1u; if (v>=0) RxDpskSr|= 1u;
      if ((TxHsSeg==v90_TxaCPt)&&(RxHsCnt2==0)) {
        RxDpskSr&= 0xffffffu; /*24 bits*/
        if ((RxDpskSr==0x1c71c7u)||(RxDpskSr==0xe38e38u)) {
          /* ..000111000111 or ..111000111000*/
          RxMes("v90. RxaRi=>RxaNRi") NewRxState(v90_RxaNRi); RxHsCnt3= 0;
          /*at this point we have to set valid constellation*/
        }/*if*/
      }/*if*/
      if (RxHsCnt>16000) {
        RxMes("v90. RxaRi=>Retrain") Force_v34_Retrain(v34Cx);
      }/*if*/
      break;
    case v90_RxaNRi: /*Ri=>NRi transition detector*/
      RxDpskSr<<= 1u; if (v>=0) RxDpskSr|= 1u;
      if (RxHsCnt2==0) { /*frame boundary*/
        if (RxHsCnt3==0) {
          if (((RxDpskSr^(RxDpskSr>>6u))&0x3fu)==0x3fu) {
            /*Ri=>NRi transition found*/
            RxHsCnt3= 1;
            /*force stop CPt transmission and begin SCR*/
            TxGo= v90_TxaSCR; TxGoDelay= RxSamNum+SndRcvBalance;
          }/*if*/
        }else if (++RxHsCnt3>=4) {
          RxMes("v90. RxaNri=>RxaTRN2d") NewRxState(v90_RxaTRN2d);
          v90_DecoderInit(&RxScrm); /*we have to set valid contellation*/
        }/*if*/
      }/*if*/
      if (RxHsCnt>8000) {
        RxMes("v90. RxaNRi=>Retrain") Force_v34_Retrain(v34Cx);
      }/*if*/
      break;
    case v90_RxaRd: /*Rd detector*/
      /*this is a part of rate renegotiations*/
      /*data frame syncronization may be lost*/
      if (RxHsCnt<=1) {
        RxDpskSr= 0u;
        /*at this point we have to set valid constellation*/
        RxMes("v90. RxaRd")
      }/*if*/
      RxDpskSr= (RxDpskSr<<1u)&0xffffffu; if (v>=0) RxDpskSr|= 1u;
      if ((RxDpskSr==0x1c71c7u)||(RxDpskSr==0xe38e38u)) {
        /* ..000111000111 or ..111000111000*/
        /*Rd detected but frame syncronization not, wait for the NRd*/
        RxMes("v90. RxaRd=>RxaNRd") NewRxState(v90_RxaNRd); RxHsCnt2= RxHsCnt3= 0;
      }/*if*/
      if (RxHsCnt>8000) {
        RxMes("v90. RxaRd=>Retrain") Force_v34_Retrain(v34Cx);
      }/*if*/
      break;
    case v90_RxaNRd: /*Rd=>NRd transition detector*/
      /*this is a part of rate renegotiations*/
      /*we have to recover data frame syncronization*/
      RxDpskSr= (RxDpskSr<<1u)&0xffffffu; if (v>=0) RxDpskSr|= 1u;
      if (RxHsCnt3==0) { /*transition detector*/
        if (((RxHsCnt2==0)||(RxHsCnt2==3))&&(((RxDpskSr^(RxDpskSr>>6u))&0x3fu)==0x3fu)) {
          RxHsCnt2= 0; RxHsCnt3= 1; /*fill 6 bit inversion == Rd=>NRd*/
        }/*if*/
      }else if (++RxHsCnt3>=4) { /*skip NRd*/
        RxMes("v90. RxaNRd=>RxaTRN2d") NewRxState(v90_RxaTRN2d);
        v90_DecoderInit(&RxScrm); /*we have to set valid contellation*/
      }/*if*/
      if (RxHsCnt>400) {
        RxMes("v90. RxaNRd=>Retrain") Force_v34_Retrain(v34Cx);
      }/*if*/
      break;
    case v90_RxaRt: /*Rt detector*/
      /*this is a part of rate renegotiations*/
      /*data frame syncronization must be valid*/
      if (RxHsCnt<=1) {
        RxDpskSr= 0u;
        /*at this point we have to set rate constellation*/
      }/*if*/
      RxDpskSr= (RxDpskSr<<1u)&0xffffffu; if (v>=0) RxDpskSr|= 1u;
      if ((RxHsCnt2==0)&&((RxDpskSr==0x1c71c7u)||(RxDpskSr==0xe38e38u))) {
        /* ..000111000111 or ..111000111000*/
        RxMes("v90. RxaRt=>RxaNRt") NewRxState(v90_RxaNRt); RxHsCnt2= RxHsCnt3= 0;
      }/*if*/
      if (RxHsCnt>40000) {
        RxMes("v90. RxaRt=>Retrain") Force_v34_Retrain(v34Cx);
      }/*if*/
      break;
    case v90_RxaNRt: /*Rt=>NRt transition detector*/
      /*this is a part of rate renegotiations*/
      RxDpskSr= (RxDpskSr<<1u)&0xffffffu; if (v>=0) RxDpskSr|= 1u;
      if (RxHsCnt3==0) { /*transition detector*/
        if (((RxHsCnt2==0)||(RxHsCnt2==3))&&(((RxDpskSr^(RxDpskSr>>6u))&0x3fu)==0x3fu)) {
          RxHsCnt2= 0; RxHsCnt3= 1; /*fill 6 bit inversion == Rt=>NRt*/
        }/*if*/
      }else if (++RxHsCnt3>=4) { /*skip NRt*/
        RxMes("v90. RxaNRt=>RxaMP") NewRxState(v90_RxaMP);
        v90_DecoderInit(&RxScrm); /*we have to set valid contellation*/
      }/*if*/
      if (RxHsCnt>400) {
        RxMes("v90. RxaNRt=>Retrain") Force_v34_Retrain(v34Cx);
      }/*if*/
      break;
    case v90_RxaTRN2d: /*TRN2d receiver*/
      /*skip some frames and go to the MP receiving*/
      if ((RxHsCnt2==0)&&(RxHsCnt>=1000)) {
        RxMes("v90. RxaTRN2d=>RxaMP") NewRxState(v90_RxaMP);
      }/*if*/
      break;
    case v90_RxaMP: /*MP/MP' receiver*/
      if (RxHsCnt<=1) {
        ResetScrmOutputStream(&RxScrm,1); /*descrambler into zero buf mode*/
        SetOutBitStream(&RxScrm,(OutputStream_t)MPd_rx);
        SetScrmId(&RxScrm,(void*)v34Cx);
        RxDataInd= 0; /*prepare MP receiver*/
        f2clr((MP_CP_received|MPp_CPp_received));
      }/*if*/
      /*decode one sample*/
      v90_Decode((short)v);
      switch ((MPrx_type)RxRet) {
      case MPrx_invalid: /*invalid MP frame (wrong CRC)*/
        Mes1("v90. wrong MP received")
        break;
      case MPrx_valid: /*valid MP frame received*/
        if (f2off(MP_CP_received)) { /*wait for the 1-st MP*/
          i= MP_decode(v34Cx,0);
          if (i>=0) { /*this is normal MP*/
            f2set(MP_CP_received);
          }else if (i<0) { /*this is cleardown request*/
            f2set(MP_CP_received); fset(ClearDownRequest);
          }/*if*/
        }/*if*/
        if (f2off(MPp_CPp_received)) { /*wait for the MP'*/
          i= MP_decode(v34Cx,1);
          if (i>0) { /*MP' received*/
            RxMes("v90. RxaMPp=>RxaEd") NewRxState(v90_RxaEd);
            f2set(MPp_CPp_received); /*fix event*/
            TxGo= v90_TxaE; TxGoDelay= RxSamNum+SndRcvBalance; /*go tx*/
          }else if (i<0) { /*cleardown request is processed, stop*/
            ret= (vxx_event_CD_OFF|vxx_event_RTS_OFF|vxx_event_RTR_OFF);
            ret|= (int)cleardown_dmd;
          }/*if*/
        }/*if*/
        break;
      default:
        break;
      }/*switch*/
      if (RxHsCnt>48000) {
        RxMes("v90. RxaMP=>Retrain") Force_v34_Retrain(v34Cx);
      }/*if*/
      break;
    case v90_RxaEd: /*wait for the Ed*/
      v90_Decode((short)v);
      if (RxHsCnt2==0) { /*data frame boundary*/
        if ((RxDataInd>=RxDataSize)&&((RxDataSr&0x1ffu)==0)) {
          /*9 zeroes out of MP frame - probably Ed*/
          if (++RxHsCnt3>=2) {
            if (f2on(CPs_sent)) {
              RxMes("v90. RxaEd=>RxaB1d") NewRxState(v90_RxaB1d);
              v90_DecoderInit(&RxScrm); /*we have to set data contellation*/
              ResetScrmOutputStream(&RxScrm,0); /*descrambler into normal mode*/
              SetOutBitStream(&RxScrm,AnswEmptyBitReceiver); /*empty receiver*/
            }else {
              RxMes("v90. RxaEd=>RxaRt") NewRxState(v90_RxaRt);
/*            f2clr(MP_CP_received|MPp_CPp_received);*/
            }/*if*/
          }/*if*/
        }else { RxHsCnt3= 0;
        }/*if*/
      }/*if*/
      if (RxHsCnt>16000) {
        RxMes("v90. RxaEd=>Retrain") Force_v34_Retrain(v34Cx);
      }/*if*/
      break;
    case v90_RxaB1d: /*skip B1d*/
      v90_Decode((short)v);
      if ((RxHsCnt2==0)&&(RxHsCnt>=(48*6))) {
        /*B1d=48 data frames*/
        RxMes("v90. RxaB1d=>RxaData") NewRxState(v90_RxaData);
        RxDpskSr= 0u;
        SetOutBitStream(&RxScrm,Line2User); /*switch scrambler stream to user*/
        SetScrmId(&RxScrm,UpperId);         /*user supplied Id*/
        ResetScrmOutputStream(&RxScrm,0);   /*descrambler into normal mode*/
        *Handled= handled; return vxx_event_RTR_ON; /*report ready to receive state*/
      }/*if*/
      break;
    case v90_RxaData: /*data reception*/
      v90_Decode((short)v);
      /*rate request detector*/
      RxDpskSr<<= 1u; if (v>=0) RxDpskSr|= 1u;
      if ((RxDpskSr&0xffffffu)==0x1c71c7) { /*sign pattern found*/
        Mes2("v90. rate renegotiations request detected")
        Force_v34_RateRenegotiations(v34Cx,0);
        return (vxx_event_RTS_OFF|vxx_event_RTR_OFF);
      }/*if*/
      break;
    default:
      i= 0;
      break;
    }/*switch*/

  }/*while*/
  *Handled= handled;
  return ret;

}/*v90a_Hs_Demodulate*/
#endif

/*v34 QAM demodulator acceptor*/
static int __fastcall v34_Hs_Acceptor(VxxRxChan RxChan) {
 int ret,i; unsigned ui;
 v34Chan v34Cx;
 PntrDftpcProperties tp;

  v34Cx= (v34Chan)RxChan->_AcceptorChan; /*get v34 channel descriptor*/
  tp= &RxChan->_dftc;
  RxHsCnt++; ret= 0;
  switch (RxHsSeg) {

  /***CALLING phase2 (symbol rate= 3600 or 600)***/
  case v34_RxcINFO0: /*INFO0 then A receiving, Fb=3600*/
    if (RxHsCnt<=1) {
      RxDataInd= -1; RxDpskSr= RxDataSr= 0x5555555u;
      RxDataSize= 45; /*we are calling or v90 digital - size of INFO0a = 45*/
    }/*if*/
    i= INFO01_rx(v34Cx);
    /*RxDpskSr - bit=direction of the rotation (at 3600Hz)*/
    /*RxDataSr - bit=same/other half of plane (at 600Hz)*/
    if ((i<0)&&(RxDataInd<0)&&(RxDataSr==0u)&&((RxDpskSr==0u)||(RxDpskSr==0xffffffffu))) {
      /*we have 32bit=53mlsec of pure carrier (probably A)*/
      if (Rx_Caps[baud_2400]) {
        /*we have valid INFO0a followed by A*/
        mtbegin(1)
          mtstr("v34. RxcINFO0=>RxcA1, RxHsCnt,RxDpskSr")
          mtdwordD(RxHsCnt) mtdwordH(RxDpskSr)
        mtend
        /*switch transmitter*/
        if (TxHsSeg<=v34_TxcINFO0_n) TxGo= v34_TxcB1; /*to B1*/
        if (TxHsSeg>v34_TxcB1) { TxHsSeg= v34_TxcB1; TxHsCnt= 0; TxGo= v34_TxEmpty; }
        /*switch receiver*/
        NewRxState(v34_RxcA1);
      }else {
        /*A before INFO0a or INFO0a was corrupted*/
        /*switch transmitter to transmit INFO0 continuously*/
        TxGo= v34_TxEmpty;
        if (TxHsSeg==v34_TxcINFO0_1st) TxHsSeg= v34_TxcINFO0_n;
        if (TxHsSeg>v34_TxcINFO0_n) { TxHsSeg= v34_TxcINFO0_n; TxHsCnt= 0; }
      }/*if*/
    }else if (i==1) {
      /*valid INFO0a received*/
      mtbegin(1)
        mtstr("v34. RxcINFO0 valid. RxHsCnt,INFO0a:")
        mtdwordD(RxHsCnt)
        mtdwordH(RxFrame[0]) mtdwordH(RxFrame[1]) mtdwordH(RxFrame[2])
      mtend
      if (BIR(RxFrame,28)) {
        /*INFO0 witn bit28 - our INFO0 received, switch transmitter to TxB1*/
        INFO0_decode(v34Cx); TxGo= v34_TxcB1;
        if (TxHsSeg>v34_TxcINFO0_n) { TxHsSeg= v34_TxcINFO0_n; TxHsCnt= 0; }
      }else if (Rx_Caps[baud_2400]) {
        /*several INFO0a - our INFO0 not received correctly, repeat INFO0*/
        RxMes("v34. n-nd INFO0a received")
        INFO0_decode(v34Cx);
        TxGo= v34_TxEmpty;
        if (TxHsSeg==v34_TxcINFO0_1st) TxHsSeg= v34_TxcINFO0_n;
        if (TxHsSeg>v34_TxcINFO0_n) { TxHsSeg= v34_TxcINFO0_n; TxHsCnt= 0; }
      }else {
        /*normal INFO0 received, decode it*/
        RxMes("v34. 1-st INFO0a received")
        INFO0_decode(v34Cx);
      }/*if*/
    }else if (i==2) {
      /*corrupted INFO0a received, nothing to do*/
      RxMes("v34. RxcINFO0 invalid")
/*    if (TxHsSeg==v34_TxcB1) TxGo= v34_TxcINFO0_n;*/
    }/*if*/
    break;
  case v34_RxcA1: /*wait for the phase inversion, Fb=3600*/
    if (INFO01_rx(v34Cx)>=0) {
      /*INFOa once more? Return to INFO0 exchange*/
      RxMes("v34. RxcA1=>RxcINFO0 (>1INFO0)") NewRxState(v34_RxcINFO0);
    }else if (IsPhaseInverse(v34Cx)) {
      /*A1=>NA1 detected*/
      /*set internal delay*/
      SndRcvBalance= TxSamNum-RxSamNum;
      SndRcvBalance+= RxBlockOffset;
      SndRcvBalance+=_DmdBlockSize;
      if (SndRcvBalance<MaxSndRcvBalance) SndRcvBalance= MaxSndRcvBalance;
      RxRTD600= (SndRcvBalance*_3600_div_8000)>>10u; /*same 1/3600 units - lower RTD limit*/

      mtbegin(1)
        mtstr("v34. RxcA1=>RxcNA1. RxHsCnt,RxDpskSr,TxHsSeg,SndRcvBalance:")
        mtdwordD(RxHsCnt) mtdwordH(RxDpskSr)
        mtdwordD(TxHsSeg) mtdwordD(SndRcvBalance)
      mtend
      /*next Rx state - roundtrip estimation*/
      NewRxState(v34_RxcNA1); RxRTD3600= 0u;
      /*prepare harmonics estimation*/
      RxHsAmpl= 0; DftpcConstructor(tp);
      DftpcSetFreq50Hz(tp,48);/*2400*/
      DftpcSetFreq50Hz(tp, 3); /*150*/
      DftpcSetFreq50Hz(tp, 6); /*300*/
      /*force B=>NB transition in Tx*/
      TxGo= v34_TxcNB1; TxGoDelay= RxSamNum+SndRcvBalance;
    }/*if*/
    break;
  case v34_RxcNA1: /*wait for the second phase inversion, Fb=3600*/
    /*round-trip estimation in 1/3600 sec units*/ RxRTD3600++;
    if (INFO01_rx(v34Cx)>=0) {
      /*INFOa once more? Return to INFO0 exchange*/
      RxMes("v34. RxcNA1=>RxcINFO0") NewRxState(v34_RxcINFO0);
    }else if (RxHsCnt==6) {
      /*turn on A and power harmonics estimation*/
      EFon(vxx_EF_EnableDft);
    }else if (RxHsAmpl==0) {
      /*read harmonics values*/
      RxHsAmpl= tp->value[0]; Rs_Re[0]= (int)tp->value[1]; Rs_Re[1]= (int)tp->value[2];
    }else if ((RxHsAmpl)&&(RxRTD3600>=RxRTD600)) {
      /*more then internal delay (40 mlsec in ideal case)*/
      if (IsPhaseInverse(v34Cx)) {
        /*NA1=>A2 detected: calc round-trip*/
        mtbegin(1)
          mtstr("v34. RxcNA1=>RxcA2. RxHsCnt,RxDpskSr:")
          mtdwordD(RxHsCnt) mtdwordH(RxDpskSr)
        mtend
        RxRTD600=  (RxRTD3600* _600_div_3600)>>10u; /*same in 1/600 sec*/
        RxRTD8000= (RxRTD3600*_8000_div_3600)>>10u; /*same in 1/8000 sec*/
        Mes1Num2D("v34. round-trip delay (3600,8000)",RxRTD3600,RxRTD8000)
        NewRxState(v34_RxcA2); RxHsAmpl>>=1;
      }else if (RxRTD3600>7200u) {
        /*2sec= v34 round-trip limit: retrain*/
        Mes2("v34. handshaking restart (round-trip estimation failure)")
        RxMes("v34. RxcNA1=>RxcINFO0 (round-trip>2sec)")
        NewRxState(v34_RxcINFO0); TxGo= v34_Txc75mlsec;
      }/*if*/
    }/*if*/
    break;
  case v34_RxcA2: /*skip 10 mlsec of A2, Fb=3600*/
    if (RxHsCnt>=36) { /*36=10mlsec*/
      RxMes("v34. RxcA2=>RxcL1") NewRxState(v34_RxcL1);
    }/*if*/
    break;
  case v34_RxcL1: /*160 mlsec of L1, Fb=600*/
    if (RxHsCnt<=1) { RxChan->_Mod3= 12; /*to 600 sym/sec*/
      /*set Goertzel 150 Hz grid to investigate L1*/
      DftpcConstructor(tp); EFon(vxx_EF_EnableDft);
      for (i=3; i<=75; i+= 3) DftpcSetFreq50Hz(tp,i);
    }else if (RxHsCnt>=96) { /*96=160 mlsec at 600 sym/sec*/
      RxMes("v34. RxcL1=>RxcL2") NewRxState(v34_RxcL2);
    }else { /*L1 investigation*/
      if (RxHsCnt==80) ProcessReceivedL(v34Cx,1);
    }/*if*/
    break;
  case v34_RxcL2: /*>250 mlsec of L1, Fb=600 then 3600*/
    if (RxHsCnt<150) { /*L2 investigation*/
      if (RxHsCnt==100) ProcessReceivedL(v34Cx,0);
    }else if (RxHsCnt==150) {
      /*150=250mlsec, begin to send B2 and go to A3 search*/
      RxChan->_Mod3= 2; /*to 3600 sym/sec*/
      DftpcConstructor(tp);
      DftpcSetFreq50Hz(tp,47); /*2350*/
      DftpcSetFreq50Hz(tp,48); /*2400*/
      DftpcSetFreq50Hz(tp,49); /*2450*/
      /*force Tx to send B2*/
      TxGo= v34_TxcB2; TxGoDelay= RxSamNum+SndRcvBalance;
    }else if (RxHsCnt>(int)(RxRTD3600+(150+90*36))) {
      /*>round-trip + 900 mlsec*/
      Mes2("v34. handshaking restart (no A3 found)")
      Force_v34_Retrain(v34Cx);
    }else { /*waiting for the A3 ((2400>threshold)&&(2400 is peak))*/
      INFO01_rx(v34Cx); i= tp->value[1];
      if ((i>RxHsAmpl)&&((i>>1)>tp->value[0])&&((i>>1)>tp->value[2])) {
        RxMes("v34. RxcL2=>RxcA3") NewRxState(v34_RxcA3);
      }/*if*/
    }/*if*/
    break;
  case v34_RxcA3: /*waiting for the A3=>NA3 transition, Fb=3600*/
    INFO01_rx(v34Cx);
    if (RxHsCnt>36) { /*36=10mlsec*/
      if (IsPhaseInverse(v34Cx)) { /*phase inversion found*/
        RxMes("v34. RxcA3=>RxcNA3") NewRxState(v34_RxcNA3);
        TxGo= v34_TxcNB2; TxGoDelay= RxSamNum+SndRcvBalance;
      }else if (tp->value[1]<RxHsAmpl) { /*drop of signal*/
        RxMes("v34. RxcA3=>RcxA4") NewRxState(v34_RxcA4);
        TxGo= v34_TxcNB2; TxGoDelay= RxSamNum+SndRcvBalance;
      }/*if*/
    }else if (RxHsCnt>7200) { /*more then 2 sec*/
      RxMes("v34. RxcA3=>Retrain") Force_v34_Retrain(v34Cx);
    }/*if*/
    break;
  case v34_RxcNA3: /*skip 10 mlsec*/
    if (RxHsCnt>=36) { /*36=10 mlsec*/
      RxMes("v34. RxcNA3=>RxcEchoWait") NewRxState(v34_RxcEchoWait);
    }/*if*/
    break;
  case v34_RxcEchoWait: /*wait for the echo of our B, Fb=7200*/
    if (RxHsCnt<=1) {
      /*prepare Rx to receive B at Fb=7200*/
      vxx_rx_Init(RxChan,600,1200,0,vxx_rx_spec_ResetEqualizer);
      vxx_rx_SetScaling(RxChan,TPam,1024,1024,TP,0);
      vxx_rx_CorrectGain(RxChan,TPam<<1,RxGainEstim);
      RxChan->_Max_Re= RxChan->_Max_Im= 19;
      RxChan->_Mod3= 0; RxDpskSr= 0x55555555u; RxEcMark= 0u;
      EFoff(vxx_EF_EnableDft); MeanAmpl= 0;
    }/*if*/
    if (TxEcMark) { /*B2=>NB2 transition is already sent*/
      MD_rx(v34Cx,0);
      if ((MeanAmpl>30)&&(RxDpskSr==0xffffffffu)) { /*echo is found*/
        RxMes("v34. RxcEchoWait=>RxcEchoDelay")
        NewRxState(v34_RxcEchoDelay);
      }else if ((TxSamNum-TxEcMark)>(RxRTD8000+320u)) { /*no echo*/
        RxMes("v34. RxcEchoWait=>RxcA4 (no echo)")
        NewRxState(v34_RxcA4);
      }/*if*/
    }/*if*/
    break;
  case v34_RxcEchoDelay: /*try to find phase inversion, Fb=7200*/
    if (MD_rx(v34Cx,1)) { /*time stamp found*/
      RxEcMark= RxSamNum; RxEchoDelay= RxEcMark-TxEcMark;
      Mes1Num2D("v34. RxcEchoDelay=>RxcA4 (near echo found). RxHsCnt,EchoDelay:",RxHsCnt,RxEchoDelay)
      NewRxState(v34_RxcA4);
    }else if ((TxSamNum-TxEcMark)>(RxRTD8000+320u)) { /*no time stamp*/
      RxMes("v34. RxcEchoDelay=>RxcA4 (no echo)")
      NewRxState(v34_RxcA4);
    }/*if*/
    break;
  case v34_RxcA4: /*waiting for the A4, Fb=3600*/
    if (RxHsCnt<=1) {
      /*prepare Rx to receive A*/
      vxx_rx_Init(RxChan,600,2400,0,vxx_rx_spec_ResetEqualizer);
      vxx_rx_SetScaling(RxChan,TPam,1,1,TP,0);
      vxx_rx_CorrectGain(RxChan,TPam,RxGainEstim);
      RxChan->_Mod3= 2;
      DftpcConstructor(tp);
      DftpcSetFreq50Hz(tp,47); /*2350*/
      DftpcSetFreq50Hz(tp,48); /*2400*/
      DftpcSetFreq50Hz(tp,49); /*2450*/
      EFon(vxx_EF_EnableDft);
    }/*if*/
    if (TxHsSeg>=v34_TxcL2) { /*we are transmitting L2*/
      i= tp->value[1]; /*search 2400Hz tone*/
      if ((i>RxHsAmpl)&&((i>>1)>tp->value[0])&&((i>>1)>tp->value[2])) {
        /*2400Hz tone (A) found, send INFO1c*/
        RxMes("v34. RxcA4=>RxcINFO1")
        Fill_INFO1c(v34Cx); TxGo= v34_TxcINFO1; TxGoDelay= RxSamNum+SndRcvBalance;
        NewRxState(v34_RxcINFO1); RxDataSize= 66;
        EFoff(vxx_EF_EnableDft);
      }else if ((TxSamNum-TxEcMark)>(((10u+160u+650u)<<3u)+RxRTD8000)) {
        /*we can't receive A during 650mlsec+roundtrip from the start of L2 (see v34)*/
        RxMes("v34. RxcA4=>Retrain (A4 not found)") Force_v34_Retrain(v34Cx);
      }/*if*/
    }else if (RxHsCnt>(3600*5)) { /*debugging trap*/
      RxMes("v34. RxcA4=>Retrain") Force_v34_Retrain(v34Cx);
    }/*if*/
    break;
  case v34_RxcINFO1: /*INFO1 receiving and decoding*/
    i= INFO01_rx(v34Cx);
    if (i==1) { /*correct INFO1a*/
      RxMes("v34. RxcINFO1=>RxcPh3")
      INFO1a_decode(v34Cx); NewRxState(v34_RxcPh3);
    }else if (RxDataSr==0xffffffffu) { /*INFOMARKSa ?*/
      RxMes("v34. RxcINFO1=>RxcINFO1 (INFOMARKS received)")
      RxDataSr= 0u; RxHsCnt= 0;
      if (TxHsSeg!= v34_TxcINFO1) {
        Fill_INFO1c(v34Cx); TxGo= v34_TxcINFO1; TxDataInd= 0;
      }/*if*/
    }else if (i==2) { /*invalid CRC*/
      RxMes("v34. RxcINFO1=>Retrain (INFO1a with invalid CRC)")
      Force_v34_Retrain(v34Cx);
    }else if (RxHsCnt>(int)(RxRTD3600+(140*36))) { /*RTD+1400mlsec*/
      RxMes("v34. RxcINFO1=>Retrain (no INFO1a received)")
      Force_v34_Retrain(v34Cx);
    }/*if*/
    break;

  /***CALLING phase 3***/
  case v34_RxcPh3: /*INFO1a-S pause, waiting for the S, Fb=3Fs*/
    if (RxHsCnt<=1) { /*init to 3*symbol_rate*/
      Mes1Num1D("v34. RxcPh3. Rx baud",RxBaudSec)
      vxx_rx_Init(RxChan,RxBaudSec,RxCarrierFreq,0,vxx_rx_spec_ResetEqualizer);
      vxx_rx_SetScaling(RxChan,TPam,EqHighMf,EqSlowMf,TP,0);
      vxx_rx_CorrectGain(RxChan,TPam,RxGainEstim);
      InitWaitForS(v34Cx); Set_S1_Timing; Mod3= 0; RxDataInd= 0;
    }else if (RxHsCnt>(RxBaudSec+(RxBaudSec>>1))) { /*no S found during 0.5 sec, retrain*/
      RxMes("v34. RxcPh3=>Retrain (S not found)") Force_v34_Retrain(v34Cx);
    }else if (RxHsCnt>100) { /*waiting for the S*/
      if (WaitForS(v34Cx)) { /*S found*/
        RxMes("v34. RxcPh3=>RxcS1") NewRxState(v34_RxcS1);
      }/*if*/
    }/*if*/
    break;
  case v34_RxcS1: /*sync, waiting for the NS1, Fb=Fs*/
    if (S_rx(v34Cx,0)) {
      RxMes("v34. RxcS1=>RxcNS1") NewRxState(v34_RxcNS1); RxHsCnt= 2;
      if (RxMdLength) { /*turn off adaptation*/
        EFoff((vxx_EF_EnableAgc|vxx_EF_EnableBecmDPLL|vxx_EF_EnablePhaseDPLL));
      }/*if*/
    }else if (RxHsCnt>1000) {
      RxMes("v34. RxcS1=>Retrain (NS not found)") Force_v34_Retrain(v34Cx);
    }/*if*/
    break;
  case v34_RxcNS1: /*skip 16 points*/
    P4_decision(v34Cx);
    if (RxHsCnt>=15) {
      if (RxMdLength) {
        RxMes("v34. RxcNS1=>RxcMD") NewRxState(v34_RxcMD);
      }else {
        RxMes("v34. RxcNS1=>RxcPP") NewRxState(v34_RxcPP);
      }/*if*/
    }/*if*/
    break;
  case v34_RxcMD: /*skip MD-signal*/
    if (RxHsCnt<=1) {
      RxHsAmpl= (RxMdLength*35*RxBaudSec+500)/1000;/*MD length in symbols+10*/
    }else if (RxHsCnt<(RxHsAmpl+1000)) {
      if (RxHsCnt==RxHsAmpl) {
        /*MD may have fractional length, restart syncronization*/
        InitWaitForS(v34Cx); Set_S1_Timing; RxChan->_Mod3= 0; RxDataInd= 0;
      }else if (RxHsCnt>RxHsAmpl) {
        /*S-signal detection*/
        if (WaitForS(v34Cx)) {
          RxMes("v34. RxcMd=>RxcS2") NewRxState(v34_RxcS2);
        }/*if*/
      }/*if*/
    }else {
      RxMes("v34. RxcMD=>Retrain (S2 not found)") Force_v34_Retrain(v34Cx);
    }/*if*/
    break;
  case v34_RxcS2: /*sync, waiting for the NS2*/
    if (S_rx(v34Cx,0)) {
      RxMes("v34. RxcS2=>RxcNS2") NewRxState(v34_RxcNS2); RxHsCnt= 2;
    }else if (RxHsCnt>1000) {
      RxMes("v34. RxcS2=>Retrain (NS not found)") Force_v34_Retrain(v34Cx);
    }/*if*/
    break;
  case v34_RxcNS2: /*skip 16 points*/
    P4_decision(v34Cx);
    if (RxHsCnt>=15) {
      RxMes("v34. RxcNS2=>RxcPP") NewRxState(v34_RxcPP);
    }/*if*/
    break;
  case v34_RxcPP: /*PP-signal*/
    PP_rx(v34Cx);
    if ((RxHsCnt&31)==1) { Mes1Num1D("v34. PP train quality",MeanErr>>4) }
    if (RxHsCnt>=288) {
      RxMes("v34. RxcPP=>RxcTRN1") NewRxState(v34_RxcTRN1);
    }/*if*/
    break;
  case v34_RxcTRN1: /*4-points TRN*/
    RxCp= P4_decision(v34Cx);
    if ((RxHsCnt&255)==1) { Mes1Num2D("v34. TRN1 train quality",MeanErr>>4,Tsum>>TK2) }
    if (RxHsCnt==10) {
      /*turn on equalizer and precoder train*/
      EFon(vxx_EF_EnableEqualize|vxx_EF_EnableFullEqualize|vxx_EF_FastErrorLimit);
      Set_TRN1_1_Timing;
    }else if (RxHsCnt==600) {
      vxx_rx_SetSlowAgc(RxChan,1);
      Set_TRN1_2_Timing;
    }else if (RxHsCnt==1024) {
      /*turn on NWF train*/
      EFon(vxx_EF_Enable_NWF);
    }else if (RxHsCnt>=1600) {
      Set_TRN1_3_Timing; RxHsCnt2= 0; /*tsum= (Tsum>>TK2)<<10;*/
      EFon(vxx_EF_Enable_NWF_Train);
#if (_v90d_)
      if ((fon(v90))&&(fon(v90d))) {
        RxMes("v90. RxcTRN1=>RxdJa") NewRxState(v90_RxdJa);
        vxx_rx_SetAcceptor(vxxRx,v90d_Hs_Acceptor,(void*)v34Cx);
        vxx_rx_SetScaling(vxxRx,P4_RxAmpl,EqHighMf,EqSlowMf,256,0);
        TxGo= v90_TxdPh3; TxGoDelay= 0u;
      }else
#endif
      {
        RxMes("v34. RxcTRN1=>RxcJ") NewRxState(v34_RxcJ);
      }/*if*/
      EFoff(vxx_EF_FastErrorLimit);
    }/*if*/
    break;
  case v34_RxcJ: /*J receiving*/
    if ((RxHsCnt&255)==1) { Mes1Num2D("v34. J train quality",MeanErr>>4,Tsum>>TK2) }
    /*tsum= tsum-(tsum>>10)+(Tsum>>TK2);*/ /*clock offset estimation*/
    i= P4_decision(v34Cx);
    RxDataSr= (RxDataSr>>2u)|(Dscrm24_02(&RxScrm,(unsigned)((i-RxCp+4)&3))<<30u);
    RxCp= i; i= 0; ui= RxDataSr&0xffffu;
    if ((RxHsCnt2==0)&&(RxHsCnt>400)&&((RxDataSr>>16u)==ui)) { /*repeated 16-bit sequence*/
      if       ((ui==0x8990u)||(ui==(0x8990u>>1u))) {
        mtbegin(1)
          mtstr("v34. RxcJ4=>RxcAfterJ. RxHsCnt,J:")
          mtdwordD(RxHsCnt) mtdwordH(RxDataSr)
        mtend
        i= 1; fset(TxTrain4); f2set(v34_InitTrain4);
      }else if ((ui==0x89b0u)||(ui==(0x89b0u>>1u))) {
        mtbegin(1)
          mtstr("v34. RxcJ16=>RxcAfterJ. RxHsCnt,J:")
          mtdwordD(RxHsCnt) mtdwordH(RxDataSr)
        mtend
        i= 1; fclr(TxTrain4); f2clr(v34_InitTrain4);
      }/*if*/
      if (i) { /*J/Jj found*/
        /*force Tx to send S,NS,PP,...*/
        TxGo= v34_TxcPreS1; TxGoDelay= RxSamNum+SndRcvBalance;
        RxHsCnt2= (int)(RxRTD>>1u);
      }/*if*/
    }else if (RxHsCnt2>0) {
      if (++RxHsCnt2>(int)RxRTD) {
        /*tsum= (tsum>>10)<<TK2;*/ /*save cumulated timing error*/
        tsum= Tsum;
        NewRxState(v34_RxcEcTrain); /*next state*/
        Mes1Num1D("v34. tsum:",(tsum>>TK2))
        /*prepare Rx to skip Echo, freeze NWF (precoder train)*/
        Mod3= 6;
        EFoff(vxx_EF_EnableBecmDPLL|vxx_EF_EnableAgc|vxx_EF_EnablePhaseDPLL|vxx_EF_EnableEqualize);
        EFoff(vxx_EF_Enable_NWF|vxx_EF_Enable_NWF_Train|vxx_EF_EnableDft);
      }/*if*/
    }/*if*/
    if (RxHsCnt>(RxBaudSec<<2)) {
      RxMes("v34. RxcTRN1=>Retrain (J not found)") Force_v34_Retrain(v34Cx);
    }/*if*/
    break;
  case v34_RxcEcTrain: /*echo canceller training*/
    ReVal<<=2; ImVal<<=2;
    if ((RxHsCnt&127)==1) { Mes1Num1D("v34. EchoAmpl",MeanAmpl) }
    if (((TxHsSeg==v34_TxcTRN1)&&(TxHsCnt>1)&&(TxHsCnt>(int)(MyTRN1size-100)))||(TxHsSeg>=v34_TxcJ)) {
      RxMes("v34. RxcEcTrain=>RxcPreS3")
      if (RxEchoDelay) { Mes1Num3D("v34. EchoAmpl, Center, Value:",MeanAmpl,EcGetCenter(EcCx),EcGetCenterValue(EcCx)) }
      NewRxState(v34_RxcPreS3);
    }/*if*/
    break;

  /***CALLING RATE RENEGOTIATIONS***/
  case v34_RxcPreS4: /*wait for S4*/
    if (RxHsCnt<=1) { RxMes("v34. RxcPreS4") }
    i=PreS4_rx(v34Cx);
    if (i) {
      if (i>1) { RxMes("v34. RxcPreS4=>Retrain (request)") Force_v34_Retrain(v34Cx); }
      else     { RxMes("v34. RxcPreS4=>RxcS4") NewRxState(v34_RxcS4); }
    }else if (RxHsCnt>(RxBaudSec<<3)) {
      RxMes("v34. RxcS4=>Retrain (no S4)") Force_v34_Retrain(v34Cx);
    }/*if*/
    break;
  case v34_RxcS4:/*S4 - 128 0-90 alternations*/
    if (S4_rx(v34Cx)) {
      RxMes("v34. RxcS4=>RxcNS4") NewRxState(v34_RxcNS4);
    }else if (RxHsCnt>(int)(RxRTD+(RxBaudSec>>1))) { /*timeout= roudtrip+0.5sec*/
      RxMes("v34. RxcS4=>Retrain (NS not found)") Force_v34_Retrain(v34Cx);
    }/*if*/
    break;
  case v34_RxcNS4: /*16 180-270 alternations*/
    P4_decision(v34Cx);
    if (RxHsCnt>=15) {
      RxMes("v34. RxcNS4=>RxcTRN2") NewRxState(v34_RxcTRN2);
      RxDataInd= -1; RxDpskSr= 0x55555555; hsize= 1;
      /*set rx to working scaling*/
      SetAnalogueRxConstellation(v34Cx,0);
      vxx_rx_SetScaling(vxxRx,Train_Ampl,EqLowMf,EqSlowMf,256,0);
    }/*if*/
    break;


  /*** CALLING phase 4 ***/
  case v34_RxcPreS3:/*wait for the S3*/
    if (RxHsCnt<=1) { /*init rx*/
      /*init to Fb=3Fs*/
      InitWaitForS(v34Cx); RxChan->_Mod3= 0; RxDataInd= 0; Set_S2_Timing;
      vxx_rx_SetScaling(RxChan,TPam,EqLowMf,EqSlowMf,TP,0);
    }/*if*/
    if (WaitForS(v34Cx)) {
      RxMes("v34. RxcPreS3=>RxcS3") NewRxState(v34_RxcS3);
    }else if ((RxHsCnt>>2)>(int)(RxRTD+RxBaudSec)) { /*timeout= roundtrip+1 sec*/
      RxMes("v34. RxcPreS3=>Retrain (S not found)") Force_v34_Retrain(v34Cx);
    }/*if*/
    break;
  case v34_RxcS3:/*S3 - 128 0-90 alternations*/
    Tsum= tsum;
    if (S_rx(v34Cx,1)) {
      RxMes("v34. RxcS3=>RxcNS3") NewRxState(v34_RxcNS3); RxHsCnt= 2;
      TxGo= v34_TxcJj; TxGoDelay= RxSamNum+SndRcvBalance;
    }else if (RxHsCnt>(int)(RxRTD+(RxBaudSec>>1))) { /*timeout= roudtrip+0.5sec*/
      RxMes("v34. RxcS3=>Retrain (NS not found)") Force_v34_Retrain(v34Cx);
    }/*if*/
    break;
  case v34_RxcNS3: /*16 180-270 alternations*/
    Tsum= tsum;
    P4_decision(v34Cx);
    if (RxHsCnt>=15) {
      RxMes("v34. RxcNS3=>RxcTRN2") NewRxState(v34_RxcTRN2);
      RxDataInd= -1; RxDpskSr= 0x55555555; hsize= 1;
      /*set rx to working scaling*/
      SetAnalogueRxConstellation(v34Cx,1);
      vxx_rx_SetScaling(RxChan,Train_Ampl,EqLowMf,EqLowMf,256,0);
      Set_TRN2_1_Timing;
    }/*if*/
    break;
  case v34_RxcTRN2: /*TRN2-intensive equalizer train*/
    if ((RxHsCnt&255)==1) { RxDataInd= 0;
      Mes1Num3D("v34. RxcTRN2 quality",RxHsCnt,MeanErr>>4,Tsum>>TK2)
    }/*if*/
    if ((RxHsCnt<1500)&&(foff(RateInProgress))) Tsum= tsum;
    MP_rx(v34Cx);
    if (RxHsCnt<=1) {
      EcSwitchSlowTrain(EcCx,1); /*turn on echo canceller training*/
    }else if (RxHsCnt==300) {
      /*enable equalizer train*/
      EFon(vxx_EF_EnableEqualize|vxx_EF_EnableFullEqualize);
      /*enable NWF (precoder)*/
      EFon(vxx_EF_Enable_NWF);
      MeanErr= 0u; vxx_rx_SetSlowAgc(RxChan,1);
    }else if ((RxHsCnt==1000)&&(foff(RateInProgress))) {
      Set_TRN2_2_Timing;
    }else if ((RxHsCnt==2450)&&(foff(RateInProgress))) {
      Set_TRN2_3_Timing;
    }else if (RxHsCnt==2500) {
      vxx_rx_SetScaling(RxChan,Train_Ampl,EqSlowMf,EqSlowMf,256,0);
      if (foff(RateInProgress)) EFon(vxx_EF_Enable_NWF_Train);
    }else if (RxHsCnt>=3600) {
      RxMes("v34. RxcTRN2=>RxcMP") NewRxState(v34_RxcMP);
      if (foff(RateInProgress)) { Set_Final_Timing; }
    }else {
#if 0
      if ((foff(RateInProgress))&&(RxHsCnt>1800)) {
        i= (Tsum>>TK2); i= abs(i);
        if (i<4) { Tsum= 0; tsum= 0; /*TK2= 0;*/ }
      }/*if*/
#endif
      CheckRetrain1(v34Cx);
    }/*if*/
    break;
  case v34_RxcMP: /*waiting for the MP*/
    if ((RxHsCnt&255)==1) {
      Mes1Num3D("v34. RxcMP RxHsCnt,quality:",RxHsCnt,MeanErr>>4,Tsum>>TK2)
    }/*if*/
    switch (MP_rx(v34Cx)) {
    case MPrx_valid: /*valid MP frame received*/
      if (TxHsSeg>v34_TxcTRN2) { /*enalge exchange*/
        i= MP_decode(v34Cx,0);
        if (i>0) {
          Mes1Num1D("v34. RxcMP=>RxcE",RxHsCnt) NewRxState(v34_RxcE);
          TxGoDelay= RxSamNum+SndRcvBalance+400u;
        }else if (i==0) {
          Mes1Num1D("v34. RxcMP=>RxcMPp",RxHsCnt) NewRxState(v34_RxcMPp);
        }else if (i<0) { fset(ClearDownRequest);
          Mes1("v34. RxcMP=>RxcMPp. cleardown request") NewRxState(v34_RxcMPp);
        }/*if*/
      }/*if*/
      break;
    case MPrx_invalid: /*invalid frame received*/
      Mes1("v34. MP with wrong CRC")
      break;
    default: break;
    }/*switch*/
    CheckRetrain1(v34Cx);
    break;
  case v34_RxcMPp: /*waiting for the MPp*/
    switch (MP_rx(v34Cx)) {
    case MPrx_valid: /*this is valid MP*/
      if (MP_decode(v34Cx,1)) { /*MPp received*/
        RxMes("v34. RxcMPp=>RxcE")
        MP_decode(v34Cx,0); /*1-st MPp*/ NewRxState(v34_RxcE);
        TxGoDelay= RxSamNum+SndRcvBalance+400u;
/*    }else {*/ /*disabled - normal situation*/
/*      Mes1Num3("v34. RxcMPp? RxHsCnt,RxData[0],RxData[1]",RxHsCnt,RxData[0],RxData[1])*/
      }/*if*/
      break;
    case MPrx_invalid: /*invalid MP*/
      Mes1("v34. MP/MPp with wrong CRC")
      break;
    case MPrx_ones: /*E before MPp ?!!*/
      RxMes("v34. RxcMPp=>RxcOnes (no MPp)") NewRxState(v34_RxcOnes);
      ret= v34_WaitForE(v34Cx, MPrx_ones);
      break;
    default:
      break;
    }/*switch*/
    CheckRetrain1(v34Cx);
    break;
  case v34_RxcE: /*waiting for the E*/
    ret= v34_WaitForE(v34Cx,MP_rx(v34Cx));
    if (CheckRetrain1(v34Cx)) {
      ret= (vxx_event_CD_OFF|vxx_event_RTS_OFF|vxx_event_RTR_OFF);
      ret|= (int)cleardown_dmd;
    }/*if*/
    break;
  case v34_RxcData: /*debugging*/
  case v34_RxcOnes:
    break;




  /***ANSWERING phase2 ***/
  case v34_RxaINFO0: /*INFO0c then B1, Fb=3600*/
    if (RxHsCnt<=1) {
      RxDataInd= -1; RxDpskSr= RxDataSr= 0x5555555u;
      if (fon(v90a)) RxDataSize= 58; else RxDataSize= 45;
    }/*if*/
    i= INFO01_rx(v34Cx);
    if ((i<0)&&(RxDataInd<0)&&(RxDataSr==0u)&&((RxDpskSr==0u)||(RxDpskSr==0xffffffffu)) ) {
      /*we have 32bit=53mlsec of pure carrier (probably B)*/
      if (Rx_Caps[baud_2400]) {
        /*we have correct INFO0c followed by B*/
        mtbegin(1)
          mtstr("v34. RxaINFO0=>RxaB1, RxHsCnt,RxDpskSr")
          mtdwordD(RxHsCnt) mtdwordH(RxDpskSr)
        mtend
        /*switch Tx*/
        if (TxHsSeg<=v34_TxaINFO0_n) TxGo= v34_TxaA1; /*to A1*/
        if (TxHsSeg>v34_TxaA1) { TxHsSeg= v34_TxaA1; TxHsCnt= 0; TxGo= v34_TxEmpty; }
        /*turn on 1200 Hz tone and power harmonics estimation*/
        RxHsAmpl= 0; DftpcConstructor(tp);
        DftpcSetFreq50Hz(tp,24); /*1200*/
        DftpcSetFreq50Hz(tp, 3); /* 150*/
        DftpcSetFreq50Hz(tp, 6); /* 300*/
        EFon(vxx_EF_EnableDft);
        NewRxState(v34_RxaB1);
      }else {
        /*B before INFO0c or INFO0c was corrupted*/
        /*switch transmitter to transmit INFO0 continuously*/
        TxGo= v34_TxEmpty;
        if (TxHsSeg==v34_TxaINFO0_1st) TxHsSeg= v34_TxaINFO0_n;
        if (TxHsSeg>v34_TxaINFO0_n) { TxHsSeg= v34_TxaINFO0_n; TxHsCnt= 0; }
      }/*if*/
    }else if (i==1) {
      /*valid INFO0c received*/
      mtbegin(1)
        mtstr("v34. RxaINFO0c valid. RxHsCnt,INFO0c:")
        mtdwordD(RxHsCnt)
        mtdwordH(RxFrame[0]) mtdwordH(RxFrame[1]) mtdwordH(RxFrame[2])
      mtend
      if (BIR(RxFrame,28)) {
        /*INFO witn bit28: our INFO0 was received correctly*/
        INFO0_decode(v34Cx); TxGo= v34_TxaA1;
        if (TxHsSeg>v34_TxaINFO0_n) { TxHsSeg= v34_TxaINFO0_n; TxHsCnt= 0; }
      }else if (Rx_Caps[baud_2400]) {
        /*several INFO0a, continue to send INFO0c*/
        Mes1("v34. n-nd INFO0c")
        INFO0_decode(v34Cx); TxGo= v34_TxEmpty;
        if (TxHsSeg==v34_TxaINFO0_1st) TxHsSeg= v34_TxaINFO0_n;
        if (TxHsSeg>v34_TxaINFO0_n) { TxHsSeg= v34_TxaINFO0_n; TxHsCnt= 0; }
      }else {
        /*normal 1-st INFO0*/
        RxMes("v34. 1-st INFO0c received")
        INFO0_decode(v34Cx);
      }/*if*/
    }else if (i==2) {
      /*corrupted INFO0c received, nothing to do*/
      RxMes("v34. Rx invalid INFO0")
/*    if (TxHsSeg==v34_TxaA1) TxGo= v34_TxaINFO0_n;*/
    }/*if*/
    break;
  case v34_RxaB1: /*wait for the B1 or next INFO0c, Fb=3600*/
    if (INFO01_rx(v34Cx)>=0) {
      /*INFOc once more? Return to INFO0 exchange*/
      RxMes("v34. RxaB1=>RxaINFO0 (INFO0c received)")
      NewRxState(v34_RxaINFO0); TxGo= v34_TxaINFO0_n;
    }else if (RxHsAmpl==0) {
      /*read harmonics values*/
      RxHsAmpl= tp->value[0]; Rs_Re[0]= (int)tp->value[1]; Rs_Re[1]= (int)tp->value[2];
    }else if ((RxHsAmpl)&&(RxHsCnt>=(36*10))&&(TxHsSeg==v34_TxaA1)&&(TxHsCnt>30)) {
      /*more then 100 mlsec of B1 receiving and more then 50mlsec of A1 trasmission*/
      /*force A1=>NA1 transition, set internal delay*/
      SndRcvBalance= TxSamNum-RxSamNum;
      SndRcvBalance+= RxBlockOffset;
      SndRcvBalance+=_DmdBlockSize;
      if (SndRcvBalance<MaxSndRcvBalance) SndRcvBalance= MaxSndRcvBalance;
      RxRTD600= (SndRcvBalance*_3600_div_8000)>>10u; /*same in 1/3600 units - lower RTD limit*/

      Mes1Num2D("v34. RxaB1=>RxaNB1. RxHsCnt, SndRcvBalance:",RxHsCnt,SndRcvBalance)
      /*go to the next state*/
      TxGo= v34_TxaNA1; TxGoDelay= RxSamNum+SndRcvBalance;
      NewRxState(v34_RxaNB1); RxRTD3600= RxRTD8000= 0u;
    }/*if*/
    break;
  case v34_RxaNB1: /*wait for the phase inversion (B=>NB), Fb=3600*/
    RxRTD3600++;
    if (INFO01_rx(v34Cx)>=0) { /*INFO0c once more?*/
      RxMes("v34. RxaNB1=>RxaINFO (INFO0c received)")
      NewRxState(v34_RxaINFO0); TxGo= v34_TxaINFO0_n;
    }else if (TxHsSeg==v34_TxaNA1) {
      if (RxHsCnt>(3600*3)) { /*v34 limit: round-trip>2 sec*/
        Mes2("v34. handshaking restart (round-trip estimation failure)")
        Force_v34_Retrain(v34Cx);
      }else if ((RxRTD3600>=RxRTD600)&&(IsPhaseInverse(v34Cx))) {
        /*B1=>NB1 found, force NA1=>A2*/
        mtbegin(1)
          mtstr("v34. RxaNB1=>Rxa670. RxHsCnt,RxDpskSr,Am150,Am300:")
          mtdwordD(RxHsCnt) mtdwordH(RxDpskSr)
          mtdwordD(Rs_Re[0]) mtdwordD(Rs_Re[1])
        mtend
        NewRxState(v34_RxaEchoWait); RxHsAmpl>>= 1;
        TxGo= v34_TxaA2; TxGoDelay= RxSamNum+SndRcvBalance;
        RxRTD600=  (RxRTD3600* _600_div_3600)>>10u; /*same in 1/600 sec*/
        RxRTD8000= (RxRTD3600*_8000_div_3600)>>10u; /*same in 1/8000 sec*/
        Mes1Num2D("v34. round-trip delay (3600,8000):",RxRTD3600,RxRTD8000)
      }/*if*/
    }/*if*/
    break;
  case v34_RxaEchoWait: /*wait for the echo of NA1*/
    if (RxHsCnt==36) { /*skip 10 mlsec of NB*/
      /*prepare Rx to receive A at Fb=7200*/
      vxx_rx_Init(RxChan,600,2400,0,vxx_rx_spec_ResetEqualizer);
      vxx_rx_SetScaling(RxChan,TPam,1024,1024,TP,0);
      vxx_rx_CorrectGain(RxChan,TPam<<1,RxGainEstim);
      RxChan->_Max_Re= RxChan->_Max_Im= 19;
      RxChan->_Mod3= 0; RxDpskSr= 0x55555555u; RxEcMark= 0u; RxEchoDelay= 0u;
      EFoff(vxx_EF_EnableDft); MeanAmpl= 0;
    }else if (RxHsCnt>36) {
      if (TxEcMark) { /*NA1=>A2 transition is already sent*/
        MD_rx(v34Cx,0);
        if ((MeanAmpl>30)&&(RxDpskSr==0xffffffffu)) { /*echo is found*/
          RxMes("v34. RxaEchoWait=>RxaEchoDelay")
          NewRxState(v34_RxaEchoDelay);
        }else if ((TxSamNum-TxEcMark)>(RxRTD8000+320u)) { /*no echo*/
          RxMes("v34. RxaEchoWait=>RxaB2Wait (no echo)")
          NewRxState(v34_RxaB2Wait);
        }/*if*/
      }/*if*/
    }/*if*/
    break;
  case v34_RxaEchoDelay: /*try to find phase inversion, Fb=7200*/
    if (MD_rx(v34Cx,1)) { /*time stamp found*/
      RxEcMark= RxSamNum; RxEchoDelay= RxEcMark-TxEcMark;
      Mes1Num2D("v34. RxaEchoDelay=>RxaB2Wait (near echo found). RxHsCnt,EchoDelay:",RxHsCnt,RxEchoDelay)
      NewRxState(v34_RxaB2Wait);
    }else if ((TxSamNum-TxEcMark)>(RxRTD8000+320u)) { /*no time stamp*/
      RxMes("v34. RxaEchoDelay=>RxaB2Wait (no echo)")
      NewRxState(v34_RxcA4);
    }/*if*/
    break;
  case v34_RxaB2Wait: /*waiting for the B2, Fb=3600*/
    if (RxHsCnt<=1) {
      /*prepare Rx to receive B*/
      vxx_rx_Init(RxChan,600,1200,0,vxx_rx_spec_ResetEqualizer);
      vxx_rx_SetScaling(RxChan,TPam,1,1,TP,0);
      vxx_rx_CorrectGain(RxChan,TPam,RxGainEstim);
      RxChan->_Mod3= 2;
      /*prepare analyzer to detect A (1200Hz tone)*/
      DftpcConstructor(tp);
      DftpcSetFreq50Hz(tp,23); /*1150*/
      DftpcSetFreq50Hz(tp,24); /*1200*/
      DftpcSetFreq50Hz(tp,25); /*1250*/
      EFon(vxx_EF_EnableDft);
    }else if (TxHsSeg>=v34_TxaL2) {
      /*B2 detector*/ i= tp->value[1];
      if ((i>RxHsAmpl)&&((i>>1)>tp->value[0])&&((i>>1)>tp->value[2])) {
        RxMes("v34. RxaB2Wait=>RxaB2") NewRxState(v34_RxaB2);
        TxGo= v34_TxaA3; TxGoDelay= RxSamNum+SndRcvBalance;
      }/*if*/
      if ((TxSamNum-TxEcMark)>(RxRTD8000+(670u<<3u))) {
        /*no answer at round-trip+670 mlsec (see v34)*/
        RxMes("v34. RxaB2Wait=>Retrain (no B2 detected)")
        Force_v34_Retrain(v34Cx);
      }/*if*/
    }/*if*/
    break;
  case v34_RxaB2: /*waiting for the phase inversion B2=>NB2, Fb=3600*/
    INFO01_rx(v34Cx);
    if (RxHsCnt>(int)(RxRTD3600+(36u*60u))) { /*roundtrip+600mlsec*/
      RxMes("v34. RxaB2=>Retrain (no phase inversion)")
      Force_v34_Retrain(v34Cx);
    }else if ((TxHsSeg>=v34_Txa670)&&((TxSamNum-TxEcMark)>RxEchoDelay)) {
      /*our echo is finished*/
      if (IsPhaseInverse(v34Cx)) {
        /*B2=>NB2 transition found*/
        RxMes("v34. RxaB2=>RxaNB2") NewRxState(v34_RxaNB2);
      }else if (tp->value[1]<RxHsAmpl) {
        /*drop of 1200Hz tone (B) found, NB2 lost*/
        RxMes("v34. RxaB2=>RxaL1 (no phase inversion)")
        NewRxState(v34_RxaNB2); RxHsCnt= 36;
      }/*if*/
    }/*if*/
    break;
  case v34_RxaNB2: /*NB2, Fb=3600*/
    if (RxHsCnt>=36) { /*skip 36=10mlsec*/
      RxMes("v34. RxaNB2=>RxaL1")  NewRxState(v34_RxaL1);
      /*set Goertzel 150 Hz grid to investigate L1*/
      DftpcConstructor(tp); RxChan->_Mod3= 12; /*set Fb=600*/
      for (i=3; i<=75; i+= 3) DftpcSetFreq50Hz(tp,i);
      EFon(vxx_EF_EnableDft);
    }/*if*/
    break;
  case v34_RxaL1: /*160 mlsec of L1*/
    if (RxHsCnt>=96) { /*96=160 mlsec at 600 sym/sec*/
      RxMes("v34. RxaL1=>RxcL2") NewRxState(v34_RxaL2);
    }else { /*L1 investigation*/
      if (RxHsCnt==80) ProcessReceivedL(v34Cx,1);
    }/*if*/
    break;
  case v34_RxaL2: /*L2 reception*/
    if (RxHsCnt<150) { /*L2 investigation*/
      if (RxHsCnt==100) ProcessReceivedL(v34Cx,0);
    }else { /*more then 250 mlsec*/
      RxMes("v34. RxaL2=>RxaINFO1")
      NewRxState(v34_RxaINFO1);
      DftpcConstructor(tp); /*reset Goertzel*/
      EFoff(vxx_EF_EnableDft); /*disable Goertzel*/
      RxChan->_Mod3= 2; /*at 3600 sym/sec*/
      TxGo= v34_TxaA4; TxGoDelay= RxSamNum+SndRcvBalance;
      RxDataSize= 105;
    }/*if*/
    break;
  case v34_RxaINFO1:
    i= INFO01_rx(v34Cx);
    if (i==1) { /*correct INFO1a*/
      Mes1Num1D("v34. RxaINFO1=>RxaPh3",RxHsCnt)
      INFO1c_decode(v34Cx); NewRxState(v34_RxaEcTrain);
      Fill_INFO1a(v34Cx);
      TxGo= v34_TxaINFO1; TxGoDelay= RxSamNum+SndRcvBalance;
#if 0
    }else if ((RxDataSr&0xffffu)==0xffffu) { /*INFOMARKSa ?*/
      Mes1Num1("v34. RxaINFO1=>Retrain (INFOMARKS received)",RxHsCnt)
      Force_v34_Retrain(v34Cx);
#endif
    }else if (i==2) { /*invalid CRC*/
      Mes1Num1D("v34. RxaINFO1=>Retrain (INFO1c with invalid CRC)",RxHsCnt)
      Force_v34_Retrain(v34Cx);
    }else if (RxHsCnt>(int)(RxRTD3600+(150*36))) { /*RTD+1.5sec*/
      Mes1Num1D("v34. RxaINFO1=>Retrain (no INFO1 received)",RxHsCnt)
      Force_v34_Retrain(v34Cx);
    }/*if*/
    break;

  /***ANSWERING phase 3***/
  case v34_RxaEcTrain: /*Echo Canceller Training*/
    if (RxHsCnt<=1) {
      /*prepare Rx to receive S,NS,...*/
      if ((fon(v90))&&(fon(v90a))) {
        /*v90 analogue, we haven't v34-style RxBaud/RxCarrier, use TxBaud/TxCarrier*/
        vxx_rx_Init(RxChan,TxBaudSec,TxCarrierFreq,0,vxx_rx_spec_ResetEqualizer);
      }else { /*v34*/
        vxx_rx_Init(RxChan,RxBaudSec,RxCarrierFreq,0,vxx_rx_spec_ResetEqualizer);
      }/*if*/
      vxx_rx_SetScaling(RxChan,TPam,EqHighMf,EqSlowMf,TP,0);
      vxx_rx_CorrectGain(RxChan,TPam,RxGainEstim);
      RxChan->_Mod3= 6; RxDpskSr= 0x55555555u; RxHsAmpl= 0;
    }/*if*/
    ReVal<<=2; ImVal<<=2;
    if ((RxHsCnt&127)==1) { Mes1Num1D("v34. EchoAmpl",MeanAmpl) }
    if (((TxHsSeg==v34_TxaTRN1)&&(TxHsCnt>1)&&(TxHsCnt>(int)(MyTRN1size-100)))||(TxHsSeg>=v34_TxaJ)) {
      if (fon(v90a)) {
        RxMes("v90. RxaEcTrain=>RxaPreSd");
        NewRxState(v90_RxaPreSd);
        ret= v90a_dmd;
      }else {
        RxMes("v34. RxaEcTrain=>RxaPreS1")
        NewRxState(v34_RxaPreS1);
      }/*if*/
      if (RxEchoDelay) { Mes1Num3D("v34. EchoAmpl,Center,Value:",MeanAmpl,EcGetCenter(EcCx),EcGetCenterValue(EcCx)) }
    }/*if*/
    break;
  case v34_RxaPreS1: /*wait for the S1, Fb=3Fs*/
    if (RxHsCnt<=1) { /*init to 3*symbol_rate*/
      InitWaitForS(v34Cx); RxChan->_Mod3= 0; RxDataInd= 0; Set_S1_Timing;
    }/*if*/
    if (WaitForS(v34Cx)) {
      RxMes("v34. RxaMd=>RxaS1") NewRxState(v34_RxaS1);
    }else if (RxHsCnt>(RxBaudSec<<3)) {
      RxMes("v34. RxaPreS1=>Retrain (S not found)") Force_v34_Retrain(v34Cx);
    }/*if*/
    break;
  case v34_RxaS1:
    if (S_rx(v34Cx,0)) {
      RxMes("v34. RxaS1=>RxaNS1") NewRxState(v34_RxaNS1); RxHsCnt= 2;
      TxGo= v34_TxaAfterJ; TxGoDelay= RxSamNum+SndRcvBalance;
      if (RxMdLength) { /*turn off adaptation*/
        EFoff((vxx_EF_EnableAgc|vxx_EF_EnableBecmDPLL|vxx_EF_EnablePhaseDPLL));
      }/*if*/
    }else if (RxHsCnt>(RxBaudSec<<2)) {
      RxMes("v34. RxaS1=>Retrain (NS not found)") Force_v34_Retrain(v34Cx);
    }/*if*/
    break;
  case v34_RxaNS1: /*skip 16 points*/
    P4_decision(v34Cx);
    if (RxHsCnt>=15) {
      if (RxMdLength) {
        RxMes("v34. RxaNS1=>RxaMD") NewRxState(v34_RxaMD);
      }else {
        RxMes("v34. RxaNS1=>RxaPP") NewRxState(v34_RxaPP);
      }/*if*/
    }/*if*/
    break;
  case v34_RxaMD: /*skip MD-signal*/
    if (RxHsCnt<=1) {
      RxHsAmpl= 10+(RxMdLength*35*RxBaudSec+500)/1000;/*MD length in symbols+10*/
    }else if (RxHsCnt<(RxHsAmpl+500)) {
      if (RxHsCnt==RxHsAmpl) { /*turn on S-search*/
        InitWaitForS(v34Cx); vxxRx->_Mod3= 0; RxDataInd= 0; Set_S1_Timing;
      }else if (RxHsCnt>RxHsAmpl) {
        if (WaitForS(v34Cx)) { /*S found*/
          RxMes("v34. RxaMd=>RxaS2") NewRxState(v34_RxaS2);
        }/*if*/
      }/*if*/
    }else {
      RxMes("v34. RxaMD=>Retrain (S2 not found)") Force_v34_Retrain(v34Cx);
    }/*if*/
    break;
  case v34_RxaS2: /*sync, waiting for the NS1*/
    if (S_rx(v34Cx,0)) {
      RxMes("v34. RxaS2=>RxaNS2") NewRxState(v34_RxaNS2); RxHsCnt= 2;
    }else if (RxHsCnt>1000) {
      RxMes("v34. RxaS2=>Retrain (NS not found)") Force_v34_Retrain(v34Cx);
    }/*if*/
    break;
  case v34_RxaNS2: /*skip 16 points*/
    P4_decision(v34Cx);
    if (RxHsCnt>=15) {
      RxMes("v34. RxaNS2=>RxaPP") NewRxState(v34_RxaPP);
    }/*if*/
    break;
  case v34_RxaPP: /*PP-signal*/
    PP_rx(v34Cx);
    if ((RxHsCnt&31)==1) { Mes1Num1D("v34. PP train quality:",MeanErr>>4) }
    if (RxHsCnt>=288) {
      RxMes("v34. RxaPP=>RxaTRN1") NewRxState(v34_RxaTRN1);
    }/*if*/
    break;
  case v34_RxaTRN1: /*4-points TRN*/
    RxCp= P4_decision(v34Cx);
    if ((RxHsCnt&255)==1) { Mes1Num2D("v34. TRN1 train quality:",MeanErr>>4,Tsum>>TK2) }
    if (RxHsCnt==10) {
      /*turn on equalizer & precoder train*/
      EFon(vxx_EF_EnableEqualize|vxx_EF_EnableFullEqualize|vxx_EF_FastErrorLimit);
      Set_TRN1_1_Timing;
    }else if (RxHsCnt==600) {
      vxx_rx_SetSlowAgc(RxChan,1);
      Set_TRN1_2_Timing;
    }else if (RxHsCnt==1024) {
      /*turn on NWF train*/
      EFon(vxx_EF_Enable_NWF);
    }else if (RxHsCnt>=1400) {
      RxMes("v34. RxaTRN1=>RxaJ") NewRxState(v34_RxaJ);
      EFon(vxx_EF_Enable_NWF_Train);
      EFoff(vxx_EF_FastErrorLimit);
      Set_TRN1_3_Timing;
    }/*if*/
    break;
  case v34_RxaJ: /*waiting for the J*/
    if ((RxHsCnt&511)==1) { Mes1Num2D("v34. J train quality:",MeanErr>>4,Tsum>>TK2) }
    i= P4_decision(v34Cx);
    RxDataSr= (RxDataSr>>2u)|(Dscrm24_02(&RxScrm,(unsigned)((i-RxCp+4)&3))<<30u);
    RxCp= i; ui= RxDataSr&0xffffu;
    if ((RxDataSr>>16u)==ui) { /*repeated 16-bit sequence*/
      if       ((ui==0x8990u)||(ui==(0x8990u>>1u))) {
        mtbegin(1)
          mtstr("v34. RxaJ4=>RxaJj. RxHsCnt,J:")
          mtdwordD(RxHsCnt) mtdwordH(RxDataSr)
        mtend
        NewRxState(v34_RxaJj);
        fset(TxTrain4); f2set(v34_InitTrain4);
        TxGo= v34_TxaS3; TxGoDelay= RxSamNum+SndRcvBalance+800u;
      }else if ((ui==0x89b0u)||(ui==(0x89b0u>>1u))) {
        mtbegin(1)
          mtstr("v34. RxaJ16=>RxaJj. RxHsCnt,J:")
          mtdwordD(RxHsCnt) mtdwordH(RxDataSr)
        mtend
        NewRxState(v34_RxaJj);
        fclr(TxTrain4); f2clr(v34_InitTrain4);
        TxGo= v34_TxaS3; TxGoDelay= RxSamNum+SndRcvBalance+800u;
      }/*if*/
    }/*if*/
    if ((RxHsCnt>1000)&&((RxDpskSr==0x0)||(RxDpskSr==0xffffffff))) {
      RxMes("v34. RxaTRN1=>Retrain (J not found)") Force_v34_Retrain(v34Cx);
    }/*if*/
    break;

  /***RATE RENEGOTIATIONS ANSWERING***/
  case v34_RxaPreS4: /*wait for S4*/
    if (RxHsCnt<=1) { RxMes("v34. RxaPreS4") }
    i= PreS4_rx(v34Cx);
    if (i) {
      if (i>1) { RxMes("v34. RxaPreS4=>Retrain (request)") Force_v34_Retrain(v34Cx); }
      else     { RxMes("v34. RxaPreS4=>RxaS4") NewRxState(v34_RxaS4); }
    }else if (RxHsCnt>(RxBaudSec<<3)) {
      RxMes("v34. RxaS4=>Retrain (no S4)") Force_v34_Retrain(v34Cx);
    }/*if*/
    break;
  case v34_RxaS4:/*S4 - 128 0-90 alternations*/
    if (S4_rx(v34Cx)) {
      RxMes("v34. RxaS4=>RxaNS4") NewRxState(v34_RxaNS4);
    }else if (RxHsCnt>(int)(RxRTD+(RxBaudSec>>1))) { /*timeout= roudtrip+0.5sec*/
      RxMes("v34. RxaS4=>Retrain (NS not found)") Force_v34_Retrain(v34Cx);
    }/*if*/
    break;
  case v34_RxaNS4: /*16 180-270 alternations*/
    P4_decision(v34Cx);
    if (RxHsCnt>=15) {
      RxMes("v34. RxaNS4=>RxaTRN2") NewRxState(v34_RxaTRN2);
      RxDataInd= -1; RxDpskSr= 0x55555555; hsize= 1;
      /*set rx to working scaling*/
      SetAnalogueRxConstellation(v34Cx,0);
      vxx_rx_SetScaling(vxxRx,Train_Ampl,EqLowMf,EqLowMf,256,0);
    }/*if*/
    break;


  /***ANSWERING Phase 4***/
  case v34_RxaJj: /*Jj receivind*/
    if (RxHsCnt<=1) RxHsAmpl= 0;
    i= P4_decision(v34Cx);
    RxDataSr= (RxDataSr>>2u)|(Dscrm24_02(&RxScrm,(unsigned)((i-RxCp+4)&3))<<30u);
    RxCp= i; ui= (RxDataSr>>16u)&0x1fu; /*last 5 bits*/
    if (OnesFrom5[ui]>=5) { /*Jj found*/
      RxMes("v34. RxaJj=>RxaTRN2") NewRxState(v34_RxaTRN2);
      RxDataInd= -1; RxDpskSr= 0x55555555;
      /*set rx to working scaling*/
      SetAnalogueRxConstellation(v34Cx,1);
      vxx_rx_SetScaling(RxChan,Train_Ampl,EqLowMf,EqLowMf,256,0);
    }/*if*/
    if ((TxHsSeg>=v34_TxaNS3)&&(++RxHsAmpl>(int)(RxRTD+(RxBaudSec>>1)))) {
      /*timeout= roundtrip+0.5sec*/
      RxMes("v34. RxaJj=>Retrain (Jj not found)") Force_v34_Retrain(v34Cx);
    }/*if*/
    break;
  case v34_RxaTRN2: /*TRN2-intensive equalizer train*/
    if ((RxHsCnt&255)==1) { RxDataInd= 0;
      Mes1Num2D("v34. RxaTRN2 quality:",MeanErr>>4,Tsum>>TK2)
    }/*if*/
    MP_rx(v34Cx);
    if (RxHsCnt<=1) { /*turn on echo canceller traininig*/
      EcSwitchSlowTrain(EcCx,1);
    }else if (RxHsCnt==300) { /*enable equalizer*/
      EFon(vxx_EF_EnableEqualize|vxx_EF_EnableFullEqualize);
      EFon(vxx_EF_Enable_NWF);
      MeanErr= 0u;
    }else if ((RxHsCnt==1800)&&(foff(RateInProgress))) {
      Set_TRN2_3_Timing;
    }else if ((RxHsCnt==2500)&&(foff(RateInProgress))) {
      Set_Final_Timing;
      EFon(vxx_EF_Enable_NWF_Train);
    }else if (RxHsCnt>=3000) {
      RxMes("v34. RxaTRN2=>RxaMP") NewRxState(v34_RxaMP);
      vxx_rx_SetScaling(RxChan,Train_Ampl,EqSlowMf,EqSlowMf,256,0);
    }else {
#if 0
      if ((RxHsCnt>1500)&&(foff(RateInProgress))) {
        i= (Tsum>>TK2); i= abs(i);
        if (i<4) { Tsum= 0; tsum= 0; /*TK2= 0;*/ }
      }/*if*/
#endif
      CheckRetrain1(v34Cx);
    }/*if*/
    break;
  case v34_RxaMP: /*waiting for the MP*/
    if ((RxHsCnt&511)==1) {
      Mes1Num3D("v34. RxaMP RxHsCnt,quality:",RxHsCnt,MeanErr>>4,Tsum>>TK2)
    }/*if*/
    switch (MP_rx(v34Cx)) {
    case MPrx_valid: /*valid MP frame received*/
      if (TxHsSeg>v34_TxaTRN2) { /*enlarged train*/
        i= MP_decode(v34Cx,0);
        if (i>0) {
          Mes1Num1D("v34. RxaMP=>RxaE",RxHsCnt) NewRxState(v34_RxaE);
          TxGoDelay= RxSamNum+SndRcvBalance+400u;
        }else if (i==0) {
          Mes1Num1D("v34. RxaMP=>RxaMPp",RxHsCnt) NewRxState(v34_RxaMPp);
        }else if (i<0) { fset(ClearDownRequest);
          Mes1("v34. RxaMP=>RxaMPp clreardown request") NewRxState(v34_RxaMPp);
        }/*if*/
      }/*if*/
      break;
    case MPrx_invalid:
      Mes1("v34. MP with wrong CRC")
/*    MP_decode(v34Cx,0);*/ /*debugging*/
    default:
      break;
    }/*switch*/
    CheckRetrain1(v34Cx);
    break;
  case v34_RxaMPp: /*waiting for the MPp*/
    switch (MP_rx(v34Cx)) {
    case MPrx_valid: /*valid MP*/
      if (MP_decode(v34Cx,1)) { /*MPp received*/
        MP_decode(v34Cx,0); /*1-st MPp*/
        RxMes("v34. RxaMPp=>RxaE") NewRxState(v34_RxaE);
        TxGoDelay= RxSamNum+SndRcvBalance+400u;
/*    }else {*/ /*debugging*/
/*      Mes1Num3("v34. RxaMPp? RxHsCnt,RxData[0],RxData[1]",RxHsCnt,RxData[0],RxData[1])*/
      }/*if*/
      break;
    case MPrx_invalid: /*invalid MP*/
      Mes1("v34. MP/MPp with wrong CRC")
      break;
    case MPrx_ones: /*E before MPp ?!!*/
      RxMes("v34. RxaMPp=>RxaOnes (no MPp!!!)") NewRxState(v34_RxaOnes);
      ret= v34_WaitForE(v34Cx,MPrx_ones);
      break;
    default:
      break;
    }/*switch*/
    CheckRetrain1(v34Cx);
    break;
  case v34_RxaE: /*waiting for the E*/
    ret= v34_WaitForE(v34Cx,MP_rx(v34Cx));
    if (CheckRetrain1(v34Cx)) {
      ret= (vxx_event_CD_OFF|vxx_event_RTS_OFF|vxx_event_RTR_OFF);
      ret|= (int)cleardown_dmd;
    }/*if*/

    break;
  case v34_RxaData: /*debugging*/
  case v34_RxaOnes:
    break;


  default:
    break;
  }/*switch*/
  if (ret)
    i= 0;
  return ret;
}/*v34_Hs_Acceptor*/


     /*** V34/V90 RECEIVER. Data reception. ***/
#if 0
static int dbgcnt= 0; /*debugging*/
#endif


/*data mode QAM receiver acceptor*/
static int __fastcall v34_v90_Data_Acceptor(VxxRxChan RxChan){
 int i, wdt, re, im, are, aim;
 v34Chan v34Cx;
  v34Cx= (v34Chan)RxChan->_AcceptorChan; /*get v34 channel descriptor*/

  /*slicer: x=n*256, where n= 0,1,3,5,...,37*/
  are= abs(ReVal); re= (are+511)>>9;
  if (re<1) re= 1; else if (re>MaxRe) re= MaxRe;

  aim= abs(ImVal); im= (aim+511)>>9;
  if (im<1) im= 1; else if (im>MaxIm) im= MaxIm;

  /*grid index*/
#if 0
  Odd_Re= re; if (Odd_Re>24) Odd_Re= 24;
  Odd_Im= im; if (Odd_Im>24) Odd_Im= 24;
#else
  Odd_Re= re; Odd_Im= im;
  if (Odd_Re<Odd_Im) { Odd_Re= im; Odd_Im= re; }
  if (Odd_Re>24) {
    Odd_Im+= (Odd_Re-24); Odd_Re= 24;
    if (Odd_Im>24) Odd_Im= 24;
  }
#endif
  /*sliced values*/
  Dp_Re= ((re+re-1)<<8); if (ReVal<0) { Dp_Re= -Dp_Re; are= -are; }
  Dp_Im= ((im+im-1)<<8); if (ImVal<0) { Dp_Im= -Dp_Im; aim= -aim; }

  /*v34 decoder*/
  wdt= v34_decode(&v34Dx,are>>1,aim>>1,0);

  RxHsCnt++;
  if ((RxHsSeg==v34_RxcOnes)||(RxHsSeg==v34_RxaOnes)||(RxHsSeg==v90_RxdB1)) {
    /*B1=scrambled ones receiving, RxDataSize - length of B1 in mapping frames*/
    if ((RxHsCnt&31)==0) {
      if (fon(v90)) { Mes1Num2D("v90. B1. quality:",MeanErr>>4,Tsum>>TK2) }
      else          { Mes1Num2D("v34. B1. quality:",MeanErr>>4,Tsum>>TK2) }
    }
    if (RxHsCnt>=RxDataSize) {

      /*end of B1 - goto data user data reception*/
      if (fon(v90)) { Mes2("v90. start of data reception") }
      else          { Mes2("v34. start of data reception") }
      switch (RxHsSeg) {
      case v90_RxdB1:   RxHsSeg= v90_RxdData; break;
      case v34_RxcOnes: RxHsSeg= v34_RxcData; break;
      default:          RxHsSeg= v34_RxaData; break;
      }/*switch*/
      if (foff(RateInProgress)) { Set_Data_Timing; }/*timing recovery mode*/
      SetOutBitStream(&RxScrm,Line2User); /*switch scrambler stream to user*/
      SetOutBitAux(&RxScrm,Aux2User);     /*switch scrambler stream to user*/
      ResetScrmOutputStream(&RxScrm,0);   /*reset scrambler bit stream*/
      RxHsCnt= RxHsCnt2= RxHsCnt3= RxDataInd= RxDataSize= 0; /*reset counters*/
      EFon(vxx_EF_EnableEqualize);        /*unlock equalizer train*/
      fclr(RateInProgress);
      vxx_rx_SetSlowAgc(RxChan,1);        /*turn on normal (slow) AGC mode*/
      RxBitRateLimit= BpsLimit(RxBaudRate,MaxBps[RxBaudRate]);
      /*EFoff(vxx_EF_EnableBecmDPLL);*/   /*debugging*/
      return vxx_event_RTR_ON;            /*report ready to send state*/
    }/*if*/
  }else {
    /*data reception*/
    if (RxHsCnt>=(RxBaudSec>>1)) { RxHsCnt= 0;
      if (fon(v90)) {
        if (fon(v90d)) {
          Mes1Num4D("v90. tx,rx,quality:",TxBitRate,bit_sec[RxBitRate],(MeanErr>>4),(Tsum>>TK2))
        }else {
          Mes1Num3D("v90. tx,rx,quality:",bit_sec[TxBitRate],RxBitRate,(MeanErr>>4))
        }/*if*/
      }else {
        Mes1Num4D("v34. tx,rx,quality:",bit_sec[TxBitRate],bit_sec[RxBitRate],(MeanErr>>4),(Tsum>>TK2))
      }/*if*/
    }/*if*/

    /*set of receiving quality tests*/
    /*"wrong quality" test*/
    /*"is the demodulation quality good enough to support desired BER?"*/
    if (MeanErr>(140*16)) RxHsCnt2++; /*this quality assumed to be dangerous*/
    else if ((RxHsCnt2-=2)<0) RxHsCnt2= 0;
    if (RxHsCnt2>=RxBaudSec) {
      /*demodulation quality is wrong, change bit rate*/
      if (RxBitRate>MinBps[RxBaudRate]) {
        /*current bit rate isn't minimal one, fallback*/
        if (fon(v90)) { Mes2("v90. wrong quality, start rate renegotiations") }
        else          { Mes2("v34. wrong quality, start rate renegotiations") }
        i= ((int)RxBitRate)-2; if (i<0) i= 0;
        RxBitRateLimit= (v34_bit_rates)i;
        Force_v34_RateRenegotiations(v34Cx,1);
      }else { /*fallback impossible, retrain*/
        if (fon(v90)) { Mes2("v90. wrong quality, start retrain") }
        else          { Mes2("v34. wrong quality, start retrain") }
        Force_v34_Retrain(v34Cx);
      }/*if*/
      return (vxx_event_RTS_OFF|vxx_event_RTR_OFF);
    }/*if*/
    /*"superframe syncronization failure" test*/
    if (wdt) { wdt--; /*end of super frame*/
      _v34DpDemodulate1
      if (wdt) {
        Mes1Num2D("v3490. superframe sync hint",wdt,(MeanErr>>4))
        if ((wdt>5)&&(RxDataInd>5)&&(RxDataSize>5)) {
          if (fon(v90)) { Mes2("v90. superframe sync failure, start rate renegotiations") }
          else          { Mes2("v34. superframe sync failure, start rate renegotiations") }
          i= ((int)RxBitRate)-2; if (i<0) i= 0;
          RxBitRateLimit= (v34_bit_rates)i;
          Force_v34_RateRenegotiations(v34Cx,1);
          return (vxx_event_RTS_OFF|vxx_event_RTR_OFF);
        }/*if*/
      }/*if*/
      RxDataInd= RxDataSize; RxDataSize= wdt;
    }/*if*/

    /*"good quality" test*/
    if (MeanErr<(80*16)) { /*this quality assumed to be "good"*/
      if (++RxHsCnt3>(RxBaudSec<<4)) { /*16 sec in best case*/
        RxBitRateLimit= BpsLimit(RxBaudRate,(v34_bit_rates)BestBps(RxRateMask,MaxBps[RxBaudRate]));
        if ((RxBitRate<RxBitRateLimit)&&(RxBitRate<UserBitRateLimit)) {
          if (fon(v90)) { Mes2("v90. good quality, start rate renegotiations") }
          else          { Mes2("v34. good quality, start rate renegotiations") }
          Force_v34_RateRenegotiations(v34Cx,1);
          return (vxx_event_RTS_OFF|vxx_event_RTR_OFF);
        }else { RxHsCnt3= 0;
        }/*if*/
      }/*if*/
    }else {
      RxHsCnt3-= 2; if (RxHsCnt3<0) RxHsCnt3= 0;
    }/*if*/

    /*"unrecoverable fallback" test*/
    i= (int)RxBestBitRate-(int)RxBitRate; i>>=1;
    if (i<=2) { RxRaiseCnt= 0;
    }else { RxRaiseCnt+= i;
      if (RxRaiseCnt>(RxBaudSec<<9)) {
        if (fon(v90)) { Mes2("v90. unrecoverable fallback, start retrain") }
        else          { Mes2("v34. unrecoverable fallback, start retrain") }
        RxRaiseCnt= 0; Force_v34_Retrain(v34Cx);
        return (vxx_event_RTS_OFF|vxx_event_RTR_OFF);
      }/*if*/
    }/*if*/
    _v34DpDemodulate2
  }/*if*/

  /*retrain/rate renegotiation requests check*/
  RxDpskSr<<= 1u; if (((Pr_Re*ImVal)-(Pr_Im*ReVal))<0) RxDpskSr|= 1u;
  if ((RxDpskSr==0u)||(RxDpskSr==0xffffffffu)) {
    /*permanent rotation = A or B = retrain request*/
    if (fon(v90)) { Mes2("v90. retrain request detected") }
    else          { Mes2("v34. retrain request detected") }
    Force_v34_Retrain(v34Cx);
    return (vxx_event_RTS_OFF|vxx_event_RTR_OFF);
  }else if (RxDpskSr==0x55555555u) {
    /*strong interleaving = S = rate renegotiations request*/
    if (fon(v90)) { Mes2("v90. rate renegotiation request detected") }
    else          { Mes2("v34. rate renegotiation request detected") }
    Force_v34_RateRenegotiations(v34Cx,0);
    return (vxx_event_RTS_OFF|vxx_event_RTR_OFF);
  }/*if*/

  /*our user cleardown request*/
  if (fon(ClearDownRequest)) {
    if (fon(v90)) { Mes2("v90. cleardown requested") }
    else          { Mes2("v34. cleardown requested") }
    Force_v34_RateRenegotiations(v34Cx,1);
    return (vxx_event_RTS_OFF|vxx_event_RTR_OFF);
  }/*if*/

#if 0
  if (++dbgcnt>= 40000) {
    dbgcnt=0;
    Mes1("dbg rate start")
    Force_v34_Retrain(v34Cx);
    /*Force_v34_RateRenegotiations(v34Cx,1);*/
    return (vxx_event_RTS_OFF|vxx_event_RTR_OFF);
  }/*if*/
#endif
  return 0;
}/*v34_v90_Data_Acceptor*/



     /*** V34/V90 RECEIVER. Demodultion entry point. ***/

int __fastcall v34_Demodulate(v34Chan v34Cx, short *Data, int Size, int *Handled) {
#if (_v90a_)
  if (RxHsSeg>=v90_RxaPreSd) return v90a_Hs_Demodulate(v34Cx,Data,Size,Handled);
#endif
  return vxx_rx_Demodulate(vxxRx,Data,Size,Handled);
}/*v34_Demodulate*/



     /*** V34/V90 RECEIVER. External control. ***/

/*set bit stream to be received by user*/
void __fastcall v34_SetLine2User(v34Chan v34Cx, OutputStream_t BitProc) {
  Line2User= BitProc;
  if ((RxHsSeg==v34_RxcData)||(RxHsSeg==v34_RxaData)||
      (RxHsSeg==v90_RxdData)||(RxHsSeg==v90_RxaData)) {
    SetOutBitStream(&RxScrm,BitProc);
  }
}/*v34_SetLine2User*/

/*set auxiliary channel bit stream to be received by user*/
void __fastcall v34_SetAux2User(v34Chan v34Cx, OutputStream_t BitProc) {
  Aux2User= BitProc; f2set(RequestAuxChannel);
  if ((RxHsSeg==v34_RxcData)||(RxHsSeg==v34_RxaData)) SetOutBitAux(&RxScrm,BitProc);
}/*v34_SetAux2User*/

/*receiver initial setting*/
void __fastcall v34_rx_Init(v34Chan v34Cx, int Calling, int Capabilities, int RxAmplEstim) {
 VxxRxChan RxChan= vxxRx;
 int CrrFreq;

  Mes1Num2H("v34. RxInit. Calling,Caps:",Calling,Capabilities)
  Mes1Num1D("v34. RxInit. Ampl:",RxAmplEstim)
  if      (Capabilities==1) { fset((v90d|v90)); fclr(v90a); }
  else if (Capabilities==2) { fset((v90a|v90)); fclr(v90d); }
  else                      { fclr((v90a|v90d|v90)); }
  if (fon(v90d)) Calling= 1;
  if (fon(v90a)) Calling= 0;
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
  RxHsCnt= RxHsCnt2= RxHsCnt3= 0; RxRet= 0;
  RxRaiseCnt= 0; RxBestBitRate= bit_02400;
  /*vxx initialization*/
  if (Calling) { CallSide= 1;
    RxHsSeg= v34_RxcINFO0; CrrFreq= 2400;
  }else { CallSide= 0;
    RxHsSeg= v34_RxaINFO0; CrrFreq= 1200;
  }/*if*/
  RxGainEstim= (RxAmplEstim>>2)+(RxAmplEstim>>3);
  vxx_rx_Init(RxChan,600,CrrFreq,0,vxx_rx_spec_ResetEqualizer);
  vxx_rx_SetAcceptor(RxChan,v34_Hs_Acceptor,(void*)v34Cx);
  vxx_rx_ResetPrecoderCoefficients(RxChan);
  vxx_rx_SetScaling(RxChan,TPam,1,1,TP,0);
  vxx_rx_CorrectGain(RxChan,TPam,RxGainEstim);
  RxChan->_Max_Re= RxChan->_Max_Im= 19;
  RxChan->_Mod3= 2; /*INFOs are demodulated at 3600 sym/sec*/
  Set_S1_Timing; /*turn on timing recovery*/
  if (Calling) SetScrm(&RxScrm,UpperId,0,18,Dscrm24_NN); /*GPA*/
  else         SetScrm(&RxScrm,UpperId,0, 5,Dscrm24_NN); /*GPC*/
  SetAnalogueRxConstellation(v34Cx,1);
}/*v34_rx_Init*/

/*common reset*/
void __fastcall v34_Reset(v34Chan v34Cx, void *UpId,
                          VxxRxChan RxChan, VxxTxChan TxChan, EcChan EcDx,
                          unsigned MaxBitsPerSecond,
                          int Nom_dBm, int Max_dBm2,
                          int A_not_U_law,
                          int TraceChan) {
 unsigned rx_rate, tx_rate;

  ZZZZZZZZZZZZZZZ= zzzzzzzzzzzzzzz;
  FlagSet= FlagSet2= 0;
  vxxTx= TxChan; vxxRx= RxChan; /*pointers to vxx descriptors*/
  EcCx= EcDx; /*pointer to Echo Canceller descriptor*/
  UpperId= UpId;
  dBm= Nom_dBm;
  dBm_Max2= Max_dBm2;
  if (A_not_U_law) fset(Alaw);

  TxHsSeg= v34_TxEmpty; RxHsSeg= v34_RxEmpty;
  TxtChanNum= TraceChan; /*tracer channel*/
  User2Line= TxZeroes; SetInpBitStream(&TxScrm,TxZeroes);

  Mes2Num6D("v34. Reset. bps,Nom_dBm,Max_dBm2,Alaw,chan,0:",MaxBitsPerSecond,Nom_dBm,Max_dBm2,A_not_U_law,TraceChan,0)

  mtbegin(1) mtstr("v34. build date: ") mtstr(__DATE__) mtend

#if (V34_Enable16States)
  RxTrellis= (int)state16;
#endif
#if (V34_Enable32States)
  RxTrellis= (int)state32;
#endif
#if (V34_Enable64States)
  RxTrellis= (int)state64;
#endif

  rx_rate= TxUserBpsLimit= MaxBitsPerSecond;
  if (rx_rate>33600u) rx_rate= 33600u;
  rx_rate= rx_rate/2400u;

  TxRateMask= bit_rate_mask[rx_rate];
  TxUserRateMask[baud_2400]= TxRateMask&baud_rate_mask[baud_2400];
  TxUserRateMask[baud_2743]= 0u;
  TxUserRateMask[baud_2800]= 0u;
  TxUserRateMask[baud_3000]= TxRateMask&baud_rate_mask[baud_3000];
  TxUserRateMask[baud_3200]= TxRateMask&baud_rate_mask[baud_3200];
  TxUserRateMask[baud_3429]= TxRateMask&baud_rate_mask[baud_3429];

  UserBitRateLimit= bps_to_std[rx_rate];
  /*set caps (preliminary - limit baud rate)*/ RxBaudRate= baud_2400;
  /*2400 - all rates, both carriers, filled at INFO0_decode*/
  Rx_Caps[baud_2400]= Tx_Caps[baud_2400]= 0;
  /*2743 - not implemented*/
  Rx_Caps[baud_2743]= Tx_Caps[baud_2743]= (unsigned)baud_2743;
  /*2800 - not implemented*/
  Rx_Caps[baud_2800]= Tx_Caps[baud_2800]= (unsigned)baud_2800;
  /*3000 - excluded for debugging*/
  Rx_Caps[baud_3000]= Tx_Caps[baud_3000]= (unsigned)baud_3000;
/*#if 0*/
  if (MaxBitsPerSecond>21600u) {
    tx_rate= bps2caps(bit_26400);
    rx_rate= bps2caps(bit_26400);
    RxBaudRate= baud_3000;
    Rx_Caps[baud_3000]|= (rx_rate|0x30u); /*both*/
    Tx_Caps[baud_3000]|= (tx_rate|0x30u); /*high*/
  }/*if*/
/*#endif*/
  /*3200 - enabled if desirable bps > 21600*/
  Rx_Caps[baud_3200]= Tx_Caps[baud_3200]= (unsigned)baud_3200;
/*#if 0*/
  if (MaxBitsPerSecond>26400u) {
    tx_rate= bps2caps(bit_31200);
    rx_rate= bps2caps(bit_31200);
    RxBaudRate= baud_3200;
    Rx_Caps[baud_3200]|= (rx_rate|0x30u); /*both*/
    Tx_Caps[baud_3200]|= (tx_rate|0x30u); /*high*/
  }/*if*/
/*#endif*/
  /*3429 - enabled if desirable bps > 31200*/
  Rx_Caps[baud_3429]= Tx_Caps[baud_3429]= (unsigned)baud_3429;
#if Expand3429
  if (MaxBitsPerSecond>31200u) {
    tx_rate= bps2caps(bit_33600);
    rx_rate= bps2caps(bit_33600);
    RxBaudRate= baud_3429;
    Rx_Caps[baud_3429]|= (rx_rate|0x30u); /*both*/
    Tx_Caps[baud_3429]|= (tx_rate|0x30u); /*both*/
  }/*if*/
#endif
}/*v34_Reset*/

/*connection parameters*/
void __fastcall v34_ConnectionInfo(v34Chan v34Cx, int *Tx_BPS, int *Rx_BPS, int *RTD, int *Aux) {
  if ((fon(v90))&&(fon(v90d))) { /*v90 digital*/
    *Rx_BPS= (int)bit_sec[RxBitRate];
    *Tx_BPS= (int)TxBitRate;
  }else if ((fon(v90))&&(fon(v90a))) { /*v90 analogue*/
    *Rx_BPS= (int)RxBitRate;
    *Tx_BPS= (int)bit_sec[TxBitRate];
  }else { /*v34*/
    *Rx_BPS= (int)bit_sec[RxBitRate];
    *Tx_BPS= (int)bit_sec[TxBitRate];
  }/*if*/
  *RTD= (int)(RxRTD8000>>3);
  *Aux= (fon(UseAuxChannel));
}/*v34_ConnectionInfo*/

/*switch to cleardown*/
void __fastcall v34_ForceClearDown(v34Chan v34Cx) {
  fset(ClearDownRequest);
}/*v34_ForceClearDown*/

