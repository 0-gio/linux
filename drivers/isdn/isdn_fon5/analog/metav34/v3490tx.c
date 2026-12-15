/************************************************/
/*                  MetaModem                   */
/*    Copyright 1997,1998 MetaSoft, Co. Ltd.    */
/*             All rights reserved              */
/*                                              */
/* File: v3490tx.c                              */
/* Protocol: v34,v90                            */
/* Author: Vladimir Mints                       */
/* Comment: v34,v90 transmitter implementation  */
/*      (handshaking)                           */
/************************************************/

#include "v3490.h"
#include "v3490tx.h"

_v34DpInit

static const char *const zzzzzzzzzzzzzzz= "MetaModem Copyright(C) 1997-1999 Metasoft, Ltd. All rigths reserved";
static const char *ZZZZZZZZZZZZZZZ;


              /*** V34/V90 TRANSMITTER (constants) ***/

#define P4_MeanVal8  1448       /*4-point mean amplitude mult by 8*/
/*#define Inv_P4_MeanVal8  ((65536+(1900>>1))/1900)*/
#define Inv_P4_MeanVal8  ((65536+(1667>>1))/1667)
#define P16_MeanVal8 3238       /*16-points mean amplitude mult by 8*/
/*#define Inv_P16_MeanVal8 ((65536+(3067>>1))/3067)*/
#define Inv_P16_MeanVal8 ((65536+(3238>>1))/3238)

#define J4         0x8990u      /*J bit pattern for 4-point train*/
#define J16        0x89b0u      /*J bit pattern for 16-point train*/
#define Jj         0x899fu      /*J' bit pattern*/

#define MyTRN2size (TxBaudSec+TxBaudSec)   /*length of my TRN2 signal (in bauds)*/

#define PPsize8000  (((288*8000)+(TxBaudSec>>1))/TxBaudSec)

/*#define EcOffsetShift (unsigned)(-100+(EcFirSize>>1))*/
#define EcOffsetShift (unsigned)(-36-(EcFirSize>>1))
/*offset (in 8kHz samples) to achieve full i/o streams syncronization
  (compensate TDL in transmitter and receiver)
*/

#define TRN1d_size        16008u                 /*size of TRN1d in 8000*/
#define TRN1d_sym         (TRN1d_size/6u)        /*size of TRN1d in 8000/6*/
#define v90_EcOffsetShift (-36-(EcFirSize>>1))   /*digital EcOffsetShift*/
#define TRN2d_size        12000 /*8160*/         /*size of TRN2d in 8000*/

#define TxTrainAmpl ((fon(TxTrain4)) ? P4_MeanVal8 : P16_MeanVal8)
/*select Tx amplitude 4 or 16 points*/

#define TxMes(txt) Mes1Num1D(txt,TxHsCnt)
/*most popular trace message*/



                /*** V34/V90 TRANSMITTER. Service. ***/

/*caps => bps decoding*/
static v34_bit_rates __fastcall caps2bps(unsigned caps) {
  return (v34_bit_rates)((((caps>>12u)&15u)-1u)<<1u);
}/*caps2bps*/

/*select highest bit rate from set of supported*/
int __fastcall BestBps(card32 RateMask, v34_bit_rates desirable) {
 int32 i;
  i= (int32)desirable; i>>= 1u;
  do {
    if (RateMask&(1<<i)) return (i<<1);
  } while (--i>=0);
  return -1;
}/*BestBps*/

/*convert drn to BPS*/
unsigned __fastcall v90_drn2bps(int drn, int CP_not_CPt) {
  if (CP_not_CPt) drn+= 20; else drn+= 8;
  return (unsigned)(((int32)drn*(int32)8000)/(int32)6);
}/*v90_drn2bps*/

/*tx state transition procedure1*/
static void __fastcall NewTxState(v34Chan v34Cx, v34TxHsStatus NextTxState) {
  TxHsSeg= NextTxState; TxHsCnt= 0; TxGo= v34_TxEmpty;
}/*NewTxState*/

/*tx state transition procedure2*/
static void __fastcall NextTxState(v34Chan v34Cx, v34TxHsStatus PrevTxState,
                                   v34TxHsStatus TrueAlt, v34TxHsStatus FalseAlt) {
  if (TxHsSeg==PrevTxState) TxHsSeg= TrueAlt; else TxHsSeg= FalseAlt;
  TxHsCnt= 0; TxGo= v34_TxEmpty;
}/*NextTxState*/

/*scrambler input stream to generate ones*/
static card32 __fastcall TxOnes(void *id) {
  id= id; return 0xffffffffu;
}/*TxOnes*/

/*scrambler input stream to generate zeroes*/
#if (_v90d_)
static card32 __fastcall TxZeroes(void *id) {
  id= id; return 0u;
}/*TxZeroes*/
#endif

/*invoked after INFO1c/INFO1a exchange to set negotiated parameters*/
void __fastcall SetTxRxParameters(v34Chan v34Cx) {
 int i;
  if ((fon(v90))&&(fon(v90d))) {
    /*we are digital side of the v90*/

    /*select Tx BaudRate/carrier*/
    TxBaudSec= 8000;
    /*calc TxRateMask using user defined highest desirable speed*/
    i= (int)(TxUserBpsLimit-28000); if (i<0) i= 0; /*offset from 28000*/
    i= 1+(((i*6)+3999)/8000);
    TxRateMask= (unsigned)((1<<i)-1);
/*  TxRateMask= 0x003fffff;*/ /* all from 28000 up to 56000*/
/*  TxRateMask= 0x3f;*/       /* all from 28800 up to 36000*/

    TxBitRate= (v34_bit_rates)TxUserBpsLimit; /*use this field to store bps*/
    /*RxBaudRate is selected in ProcessReceivedL. select carrier*/
    RxBaudSec= baud_sec[RxBaudRate];
    RxBitRate= MaxBps[RxBaudRate];
    RxBitRateLimit= BpsLimit(RxBaudRate,RxBitRate);

    RxRateMask= baud_rate_mask[RxBaudRate];

    RxRTD= (RxRTD3600*RxBaudSec+1800)/3600;
    if (Rx_Caps[RxBaudRate]&0x20) RxCarrierFreq= high_carrier[RxBaudRate];
    else                          RxCarrierFreq= low_carrier[RxBaudRate];
    /*probing/ranging report*/
    Mes2("v90. Probing/Ranging results in:")
    Mes2Num1D("     Tx Bauds   (Hz)",TxBaudSec)
    Mes2Num1D("     Rx Bauds   (Hz)",RxBaudSec)
    Mes2Num1D("     Rx Carrier (Hz)",RxCarrierFreq)
    Mes2Num1D("     Rx Speed  (bps)",bit_sec[RxBitRate])

  }else if ((fon(v90))&&(fon(v90a))) {
    /*we are analogue side of the v90*/

    /*select Tx BaudRate/carrier*/
    TxBaudSec= baud_sec[TxBaudRate];
    TxRateMask= TxUserRateMask[TxBaudRate]&baud_rate_mask[TxBaudRate];
    TxBitRate= caps2bps(Tx_Caps[TxBaudRate]);
    TxBitRate= (v34_bit_rates)BestBps(TxRateMask,TxBitRate);
    if (Tx_Caps[TxBaudRate]&0x20) TxCarrierFreq= high_carrier[TxBaudRate];
    else                          TxCarrierFreq= low_carrier[TxBaudRate];
    /*RxBaudRate is selected in ProcessReceivedL. select carrier*/
    RxBaudSec= 8000;
    RxRateMask= 0x003fffff; /* all from 28800 up to 56000*/
    RxRTD= (RxRTD3600*RxBaudSec+1800)/3600;
    /*probing/ranging report*/
    Mes2("v90. Probing/Ranging results in:")
    Mes2Num1D("     Tx Bauds   (Hz)",TxBaudSec)
    Mes2Num1D("     Tx Carrier (Hz)",TxCarrierFreq)
    Mes2Num1D("     Tx Speed  (bps)",bit_sec[TxBitRate])
    Mes2Num1D("     Rx Bauds   (Hz)",RxBaudSec)

  }else {
    /*normal v34*/

    /*select Tx BaudRate/carrier*/
    TxBaudSec= baud_sec[TxBaudRate];
#if (Use_INFO1_Tx_Limit)
    TxBitRate= caps2bps(Tx_Caps[TxBaudRate]);
#else
    TxBitRate= MaxBps[TxBaudRate];
#endif
    TxRateMask= TxUserRateMask[TxBaudRate]&baud_rate_mask[TxBaudRate];
    TxBitRate= (v34_bit_rates)BestBps(TxRateMask,TxBitRate);
    if (Tx_Caps[TxBaudRate]&0x20) TxCarrierFreq= high_carrier[TxBaudRate];
    else                          TxCarrierFreq= low_carrier[TxBaudRate];
    /*RxBaudRate is selected in ProcessReceivedL. select carrier*/
    RxBaudSec= baud_sec[RxBaudRate];
    RxBitRate= MaxBps[RxBaudRate];
    RxBitRateLimit= BpsLimit(RxBaudRate,RxBitRate);
    RxRateMask= baud_rate_mask[RxBaudRate];
    RxRTD= (RxRTD3600*RxBaudSec+1800)/3600;
    if (Rx_Caps[RxBaudRate]&0x20) RxCarrierFreq= high_carrier[RxBaudRate];
    else                          RxCarrierFreq= low_carrier[RxBaudRate];
    /*probing/ranging report*/
    Mes2("v34. Probing/Ranging results in:")
    Mes2Num1D("     Tx Bauds   (Hz)",TxBaudSec)
    Mes2Num1D("     Tx Carrier (Hz)",TxCarrierFreq)
    Mes2Num1D("     Tx Speed  (bps)",bit_sec[TxBitRate])
    Mes2Num1D("     Rx Bauds   (Hz)",RxBaudSec)
    Mes2Num1D("     Rx Carrier (Hz)",RxCarrierFreq)
    Mes2Num1D("     Rx Speed  (bps)",bit_sec[RxBitRate])
  }/*if*/
}/*SetTxRxParameters*/

/*set 4/16 point analogue tx constellations, init - initial or rate*/
static void __fastcall SetAnalogueTxConstellation(v34Chan v34Cx, int init_not_rate) {
  if ((fon(v90))&&(fon(v90a))) { /*we are v90 analogue*/
    /*tx - use Jd-frame values (from FlagSet2)*/
    if (init_not_rate) { /*handshaking*/
      if (f2on(v90a_InitTrain4)) fset(TxTrain4); else fclr(TxTrain4);
    }else { /*rate renegotiations*/
      if (f2on(v90a_RateTrain4)) fset(TxTrain4); else fclr(TxTrain4);
    }/*if*/
  }else { /*we are v34 (or v90d where these parameters are not used)*/
    if (init_not_rate) { /*handshaking*/
      /*tx handshaking - use value from J-pattern*/
      if (f2on(v34_InitTrain4)) fset(TxTrain4); else fclr(TxTrain4);
    }else { /*v34 rate always uses 4-point*/
      fset(TxTrain4);
    }/*if*/
  }/*if*/
}/*SetAnalogueTxConstellation*/

/*complex rotation*/
static void __fastcall rotate_complex(int *re, int *im, int angle) {
 int v,r,i,s,c;
  r= *re; i= *im;
  while (angle<0) angle+= 1024; angle&= 1023;
  s= int_sine(angle); angle= (angle+256)&1023; c= int_sine(angle);
  v= r*c-i*s; *re= frac_rnd(v,14);
  v= r*s+i*c; *im= frac_rnd(v,14);
}/*rotate_complex*/

/*precoder estimation procedure returns max gain*/
int __fastcall EstimatePrecoder(short *ph) {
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

/*to take into consideration implementation limits*/
v34_bit_rates __fastcall BpsLimit(v34_baud_rates rx_baud, v34_bit_rates rx_bit) {
  switch (rx_baud) {
  case baud_2400: if (rx_bit>baud_2400_limit) rx_bit= baud_2400_limit; break;
  case baud_3000: if (rx_bit>baud_3000_limit) rx_bit= baud_3000_limit; break;
  case baud_3200: if (rx_bit>baud_3200_limit) rx_bit= baud_3200_limit; break;
  case baud_3429: if (rx_bit>baud_3429_limit) rx_bit= baud_3429_limit; break;
  default: break;
  }/*if*/
  return rx_bit;
}/*BpsLimit*/

/*select highest possible bit rate using current SNR estimation*/
static v34_bit_rates __fastcall SelectBestBitRate(v34Chan v34Cx, unsigned deviation) {
 int i,m,d,dev,lim; v34_bit_rates bps;
  i= (int)MaxBps[RxBaudRate]; m= (int)MinBps[RxBaudRate];
  dev= (int)deviation;
  while (i>=m) {
    if (fon(RxExpanded)) d= v34_data[RxBaudRate][i].Es.Aav;
    else                 d= v34_data[RxBaudRate][i].Ms.Aav;
    if (fon(RxTrain4)) { d*= Inv_P4_MeanVal8; lim= 104*16; }
    else               { d*= Inv_P16_MeanVal8; lim= 108*16; }
    d= (d*dev)>>16;
    if (fon(v90)) {
      Mes1Num3D("v90. rate selection. Rate,deviation,Dev:",bit_sec[i],dev,d>>4)
    }else {
      Mes1Num3D("v34. rate selection. Rate,deviation,Dev:",bit_sec[i],dev,d>>4)
    }/*if*/
    if ((dev<=1500)&&(d<=lim)&&(i<=(int)RxBitRateLimit)&&(i<=(int)UserBitRateLimit)) { /*1400!!*/
      bps= (v34_bit_rates)i;
      return bps;
    }/*if*/
    i-= 2;
  }/*while*/
  return MinBps[RxBaudRate];
}/*SelectBestBitRate*/

/*set v34 encoder parameters according to seleted tx parameters*/
static void __fastcall SetEncoderParameters(v34Chan v34Cx) {
 int iB, iK, iM, iL, iSWP, iP, iJ, iAMP, Amean;
 card32 Emean;
 v34_baud_rates bauds;
 v34_bit_rates bits;

  /*extract parameters from data base*/
  bauds= TxBaudRate; bits= TxBitRate;
  if (fon(UseAuxChannel)) bits= (v34_bit_rates)((unsigned)bits+1u);
  iB=   (int)v34_data[bauds][bits].B;
  iK=   (int)v34_data[bauds][bits].K;
  iSWP= (int)v34_data[bauds][bits].SWP;
  iJ=   (int)v34_J[bauds];
  iP=   (int)v34_P[bauds];
  if (fon(UseAuxChannel)) iAMP= (int)v34_AMP[bauds]; else iAMP= 0;

  if (fon(TxExpanded)) { /*expanded constellation*/
    iM= (int)v34_data[bauds][bits].Es.M;
    iL= (int)v34_data[bauds][bits].Es.L;
    if (fon(TxNonlinear)) { /*expanded nonlinear scaling*/
      Emean= v34_data[bauds][bits].Es.Pav;
      Amean= v34_data[bauds][bits].Es.Ane;
    }else { /*expanded non nonlinear scaling*/
      Emean= 0;
      Amean= v34_data[bauds][bits].Es.Aav;
    }/*if*/
  }else { /*nonexpanded constellation*/
    iM= (int)v34_data[bauds][bits].Ms.M;
    iL= (int)v34_data[bauds][bits].Ms.L;
    if (fon(TxNonlinear)) { /*nonexpanded nonlinear scaling*/
      Emean= v34_data[bauds][bits].Ms.Pav;
      Amean= v34_data[bauds][bits].Ms.Ane;
    }else { /*nonexpanded non nonlinear scaling*/
      Emean= 0;
      Amean= v34_data[bauds][bits].Ms.Aav;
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
  SetInpBitAux(&TxScrm,(InputStream_t)TxOnes);
  SetScrmId(&TxScrm,UpperId);
}/*SetEncoderParameters*/



             /*** V34/V90 TRANSMITTER. Frame fill procedures ***/

/*fill INFO0 frame in TxFrame array and set TxDataSize = frame length in bits*/
/*used to fill INFO0c,INFO0a or INFO0d/INFO0a*/
static void __fastcall Fill_INFO0(v34Chan v34Cx, int Bit28) {
  Fill_short((short*)TxFrame,4,0); TxDataInd= 0;
  LBIS(TxFrame,0,0x0fu,4);   /*fill bits*/
  LBIS(TxFrame,4,0x4eu,8);   /*sync*/
/*LBIS(TxFrame,12,0x03u,2);*/ /*no 2743 and 2800 symbol rates*/
  if (Rx_Caps[baud_3429]&0x30) LBIS(TxFrame,14,1u,1); /*3429 symbol rate is supported*/
  if (Tx_Caps[baud_3000]&0x10) LBIS(TxFrame,15,1u,1); /*3000 can transmit at the lower carrier*/
  if (Tx_Caps[baud_3000]&0x20) LBIS(TxFrame,16,1u,1); /*3000 can transmit at the higher carrier*/
  if (Tx_Caps[baud_3200]&0x10) LBIS(TxFrame,17,1u,1); /*3200 can transmit at the lower carrier*/
  if (Tx_Caps[baud_3200]&0x20) LBIS(TxFrame,18,1u,1); /*3200 can transmit at the higher carrier*/
  if (Tx_Caps[baud_3429]&0x30) LBIS(TxFrame,19,1u,1); /*can transmit at 3429*/
  LBIS(TxFrame,20,1u,1);      /*can reduce transmit power in v34*/
  LBIS(TxFrame,21,5u,3);      /*any symbol rates difference in v34 (not tested)*/
/*LBIS(TxFrame,24,0x00u,1);*/ /*no CME(?!)*/
  LBIS(TxFrame,25,1u,1);      /*v34 expanded constellation*/
/*LBIS(TxFrame,26,0u,2);*/    /*internal transmit clock*/
  if (Bit28) LBIS(TxFrame,28,1u,1); /*error recovery bit*/

  if ((fon(v90))&&(fon(v90d))) {
    /*IFO0d - we are v90 digital*/
    int i;
    i= dBm-6; if (i<0) i= 0; else if (i>15) i= 15;
    LBIS(TxFrame,29,(unsigned)i,4); /*phase 2 nominal power (0 = -6dBm)*/
    i= dBm_Max2-1; if (i<0) i= 0; else if (i>31) i= 31;
    LBIS(TxFrame,33,(unsigned)i,5); /*max digital power (0 = -0.5dBm)*/
   /*LBIS(TxFrame,38,1,1);*/ /*power is measured at codec*/
    if (fon(Alaw)) LBIS(TxFrame,39,1,1); /*A law*/
    if (Rx_Caps[baud_3429]&0x30) LBIS(TxFrame,40,1,1); /*3429 symbol rate for v90 upstream*/
    LBIS(TxFrame,42,(unsigned)BitCRC(TxFrame,12,42-12),16); /*CRC*/
    LBIS(TxFrame,58,0x0fu,4); /*fill bits*/
    TxDataSize= 62;
    Mes1Num4H("v90. Tx INFO0d:",TxFrame[0],TxFrame[1],TxFrame[2],TxFrame[3])
  }else if ((fon(v90))&&(fon(v90a))) {
    /*INFO0a - we are v90 analogue*/
    LBIS(TxFrame,29,(unsigned)BitCRC(TxFrame,12,29-12),16); /*CRC*/
    LBIS(TxFrame,45,0xfu,4); /*fill bits*/
    TxDataSize= 49;
    Mes1Num3H("v90. Tx INFO0a:",TxFrame[0],TxFrame[1],TxFrame[2])
  }else {
    /*INFO0 - we are v34*/
    unsigned info_crc;
    info_crc= (unsigned)BitCRC(TxFrame,12,29-12);
    LBIS(TxFrame,29,info_crc,16); /*CRC*/
    LBIS(TxFrame,45,0x0fu,4); /*fill bits*/
    TxDataSize= 49;
    Mes1Num4H("v34. Tx INFO0[0,1,2],CRC:",TxFrame[0],TxFrame[1],TxFrame[2],info_crc)
  }/*if*/
}/*Fill_INFO0*/

/*fill INFO1c/INFO1d frame in TxFrame array and set TxDataSize = frame length in bits*/
void __fastcall Fill_INFO1c(v34Chan v34Cx) {
 unsigned i;
  Fill_short((short*)TxFrame,8,0);
  LBIS(TxFrame, 0,0x0fu,4);   /*fill*/
  LBIS(TxFrame, 4,0x4eu,8);   /*sync*/
/*LBIS(TxFrame,12,0x06u,3);*/ /*min power reduction, not yet implemented*/
/*LBIS(TxFrame,15,0x00u,3);*/ /*add power reduction, not yet implemented*/

  /*current version doesn't use MD signal!*/

  /*2400*/ i= Rx_Caps[baud_2400];
  Mes1Num2H("v34. fill INFO1c. Rx_Caps[2400], Tx_Caps[2400]:",i,Tx_Caps[baud_2400])
  if (i&0x20) { /*better high frequency*/
    Rx_Caps[baud_2400]&= ~0x10u; LBIS(TxFrame,25,1u,1);
  }else { Rx_Caps[baud_2400]&= ~0x20u;
  }/*if*/
  LBIS(TxFrame,26,(i>> 8u)&0xfu,4); /*preemphasis filter*/
  if (i&0xf000) { LBIS(TxFrame,30,(Tx_Caps[baud_2400]>>12u)&0xfu,4); } /*projected bit rate*/

  /*3000*/ i= Rx_Caps[baud_3000];
  Mes1Num2H("v34. fill INFO1c. Rx_Caps[3000], Tx_Caps[3000]:",i,Tx_Caps[baud_3000])
  if (i&0x20) { /*better high frequency*/
    Rx_Caps[baud_3000]&= ~0x10u; LBIS(TxFrame,52,1u,1);
  }else { Rx_Caps[baud_3000]&= ~0x20u;
  }/*if*/
  LBIS(TxFrame,53,(i>> 8u)&0xfu,4); /*preemphasis filter*/
  if (i&0xf000) { LBIS(TxFrame,57,(Tx_Caps[baud_3000]>>12u)&0xfu,4); } /*projected bit rate*/

  /*3200*/ i= Rx_Caps[baud_3200];
  Mes1Num2H("v34. fill INFO1c. Rx_Caps[3200], Tx_Caps[3200]:",i,Tx_Caps[baud_3200])
  if (i&0x20) { /*better high frequency*/
    Rx_Caps[baud_3200]&= ~0x10u; LBIS(TxFrame,61,1u,1);
  }else { Rx_Caps[baud_3200]&= ~0x20u;
  }/*if*/
  LBIS(TxFrame,62,(i>> 8u)&0xfu,4); /*preemphasis filter*/
  if (i&0xf000) { LBIS(TxFrame,66,(Tx_Caps[baud_3200]>>12u)&0xfu,4); } /*projected bit rate*/

  /*3429*/ i= Rx_Caps[baud_3429];
  Mes1Num2H("v34. fill INFO1c. Rx_Caps[3429], Tx_Caps[3429]:",i,Tx_Caps[baud_3429])
/*if (i&0x20) LBIS(TxFrame,70,1u,1);*/ /*high frequency*/
  LBIS(TxFrame,71,(i>> 8u)&0xfu,4);      /*preemphasis filter*/
  if (i&0xf000) { LBIS(TxFrame,75,(Tx_Caps[baud_3429]>>12u)&0xfu,4); } /*projected bit rate*/
  /*other baud rates are omitted*/

  /*frequency offset measurement not yet implemented (must be small - no FDM hardware in the ISDN environment)*/
/*LBIS(TxFrame,79,(unsigned)(-512),10);*/ /*frequency offset must be ignored*/
/*LBIS(TxFrame,79,0u,10);*/               /*frequency offset 0 (some modems can't accept -512!!!)*/

  LBIS(TxFrame,89,(unsigned)BitCRC(TxFrame,12,89-12),16); /*CRC*/
  LBIS(TxFrame,105,0xfu,4); /*fill*/
  TxDataSize= 109;
}/*Fill_INFO1c*/

/*fill INFO1a frame in TxFrame array and set TxDataSize - frame length in bits*/
void __fastcall Fill_INFO1a(v34Chan v34Cx) {
  Fill_short((short*)TxFrame,6,0);
  LBIS(TxFrame, 0,0x0fu,4); /*fill*/
  LBIS(TxFrame, 4,0x4eu,8); /*sync*/

  /*current version doesn't use MD signal!*/

  if ((fon(v90))&&(fon(v90a))) {
    /*v90 analogue*/
    LBIS(TxFrame,25,96,7);  /*Uinfo*/
    LBIS(TxFrame,37, 6,3);  /*symbol rate 6 - remote modem must use v90 digital*/
  }else {
    /*normal v34*/
/*  LBIS(TxFrame,12,0x00u,3);*/ /*min power reduction, not yet implemented*/
/*  LBIS(TxFrame,15,0x00u,3);*/ /*add power reduction, not yet implemented*/
    /*call=>answer*/
    if (Rx_Caps[RxBaudRate]&0x20) LBIS(TxFrame,25,1u,1); /*high frequency*/
    LBIS(TxFrame,26,(Rx_Caps[RxBaudRate]>>8)&0xf,4);     /*preemphasis filter*/
    LBIS(TxFrame,30,(Tx_Caps[RxBaudRate]>>12)&0xf,4);    /*projected bit rate*/
    LBIS(TxFrame,37,0xfu&(unsigned)RxBaudRate,3);        /*baud rate*/
  }/*if*/

  /*Tx (answer=>call or analogue=>digital) parameters*/
  LBIS(TxFrame,34,0xfu&(unsigned)TxBaudRate,3);          /*baud rate*/

  /*frequency offset measurement not yet implemented (must be small - no FDM hardware in ISDN environment)*/
  /*LBIS(TxFrame,40,(unsigned)(-512),10);*/ /*frequency offset must be ignored*/
                                            /*frequency offset 0 (some modems can't accept -512)*/

  LBIS(TxFrame,50,(unsigned)BitCRC(TxFrame,12,50-12),16); /*CRC*/
  LBIS(TxFrame,66,0xfu,4);  /*fill*/
  TxDataSize= 70;
}/*Fill_INFO1a*/

/*fill MP or MPp frame (without start bits) in TxFrame array and set TxDataSize=frame length in bits (excluding start bits)*/
/*MP/MP' frames are common for both v34 and v90 but transmitted differently*/
static void __fastcall Fill_MP(v34Chan v34Cx, int AkBit) {
 unsigned bn1,bn2;
 unsigned short Type;
 short ph[6];
 VxxRxChan RxChan;

  RxChan= vxxRx; TxDataInd= 0;

  if ((AkBit==0)||(fon(ClearDownRequest))) { /*fill new MP frame*/

    /*select MP type*/ Type= 0u;
#if (USE_v34_PRECODER)
    /*this is initial handshaking or retrain, we must send precoder*/
    Type= 1u; vxx_rx_GetPrecoderCoefficients(RxChan,ph); /*get coefficients*/
    if (!(EstimatePrecoder(ph))) {
      /*precoder isn't need - disable*/
      vxx_rx_ResetPrecoderCoefficients(RxChan);
      EFoff(vxx_EF_Enable_NWF);
    }/*if*/
#else
    Fill_short(ph,6,0);
#endif
    EFoff(vxx_EF_Enable_NWF_Train); /*freeze precoder*/
    Fill_short((short*)TxFrame,32,0); /*fill by zeroes*/
    TxFrame[0]= 0xffffu;     /*frame sync*/
    TxFrame[1]= Type;        /*type of MP*/

    /*max tx/rx bit rates*/
    if (fon(ClearDownRequest)) {
      Mes1("v34. Send ClearDown MP")
    }else {
      if (CallSide) { bn1= 2u; bn2= 6u; } else { bn1= 6u; bn2= 2u; }
      if (foff(v90)) TxFrame[1]|= (word)(((TxBitRate>>1)+1)<<bn1); /*v34 max tx rate*/
      TxFrame[1]|= (word)(((RxBitRate>>1)+1)<<bn2); /*max rx rate*/
      if (fon(v90)) TxFrame[2]= (word)(RxRateMask&0x3ffe); /*our rates enable mask*/
      else          TxFrame[2]= (word)(TxRateMask&0x3fff);
    }/*if*/

    /*v34 properties*/
    if ((foff(v90))&&(f2on(RequestAuxChannel))) TxFrame[1]|= bit10; /*auxiliary channel request*/
    TxFrame[1]= (word)((int)TxFrame[1] | ((RxTrellis&3)<<11)); /*current trellis decoder*/
    if (fon(RxNonlinear)) TxFrame[1]|= bit13; /*our rx requires nonlinear encoder*/
    if (fon(RxExpanded))  TxFrame[1]|= bit14; /*our rx requires expanded constellation shaping*/
    if (foff(v90d))       TxFrame[2]|= bit15; /*asymmetric rates are supported*/
    if (fon(v90)) {
      mtbegin(1)
        mtstr("v90. Send MP. TxBitRate,RxRateMask,RxBitRate:")
        mtdwordD(TxBitRate) mtdwordH(RxRateMask) mtdwordD(bit_sec[RxBitRate])
      mtend
    }else {
      mtbegin(1)
        mtstr("v34. Send MP. TxBitRate,TxRateMask,RxBitRate:")
        mtdwordD(bit_sec[TxBitRate]) mtdwordH(TxRateMask) mtdwordD(bit_sec[RxBitRate])
      mtend
    }/*if*/
    if (Type) { /*type1 MP*/
      /*precoder coefficients*/
      TxFrame[3]= (word)ph[0]; TxFrame[4]= (word)ph[1];
      TxFrame[5]= (word)ph[2]; TxFrame[6]= (word)ph[3];
      TxFrame[7]= (word)ph[4]; TxFrame[8]= (word)ph[5];
      Mes1Num6D("v34. Local Precoder:",ph[0],ph[1],ph[2],ph[3],ph[4],ph[5])
    }/*if*/
  }else { /*MPp correct previously filled MP frame*/
    TxFrame[1]|= bit15; /*acknowledge bit*/
    Type= (unsigned short)(TxFrame[1]&1);
  }/*if*/
  /*calc CRC*/
  if (Type) { /*CRC - all bits except: frame sync, start, fill*/
    TxFrame[10]= ByteCRC(&TxFrame[1],18);
    if ((fon(v90))&&(fon(v90d))) TxDataSize= 189; /*MP length in bits*/
    else TxDataSize= (16*11); /*length in bits= 11 words + 1 fill - 1 stop*/
  }else { /*CRC - all bits except: frame sync, start, fill*/
    TxFrame[4]= ByteCRC(&TxFrame[1],6);
    if ((fon(v90))&&(fon(v90d))) TxDataSize= 87; /*MP length in bits*/
    else           TxDataSize= (16*5)+2; /*5 words + 3 fills - 1 stop*/
  }/*if*/
}/*Fill_MP*/

#if (_v90a_)
/*fill DIL descriptor (v90 analogue - debugging only)*/
static void __fastcall Fill_DIL_Descr(v34Chan v34Cx) {
 int i,len;
#include "dil_dscr.h"
  TxDataInd= 0; len= sizeof(DIL_descriptor)/sizeof(unsigned short);
  TxFrame[0]= 0xffffu;
  for (i=0; i<len; i++) TxFrame[i+1]= DIL_descriptor[i];
  TxFrame[len+1]= ByteCRC(&TxFrame[1],len<<1);
  TxFrame[len+2]= 0;
  TxDataSize= 16*(len+2)+4;
  if (TxDataSize&1) TxDataSize++;
}/*Fill_DIL_Descr*/
#endif

/*fill Jd frame*/
#if (_v90d_)
static void __fastcall Fill_Jd(v34Chan v34Cx) {
  TxFrame[0]= 0xffffu; /*sync*/
  TxFrame[1]=  (word)(TxRateMask&0xffff);    /*lower 16 rates*/
  TxFrame[2]=  (word)((TxRateMask>>16)&0x3f);/*higher 6 rates*/
#if (v90_InitTrain4==0)
  TxFrame[2]|= (word)(1<<12); /*16 points for training*/
#endif
#if (v90_RateTrain4==0)
  TxFrame[2]|= (word)(1<<13); /*16 points for rate renegotiations*/
#endif
  TxFrame[2]|= (word)(v90_ld<<14u);   /*lookaheed depth*/
  TxFrame[3]= ByteCRC(&TxFrame[1],4); /*CRC*/
  TxFrame[4]= 0;                      /*fill*/
  TxDataInd= 0; TxDataSize= (16*4)+3;
  Mes1Num3H("v90. Jd[1],Jd[2],Jd[3]:",TxFrame[1],TxFrame[2],TxFrame[3])
}/*Fill_Jd*/
#endif


        /*** V34/V90 TRANSMITTER. Frame transmitting procedures. ***/

/*clockwise n*90 degree rotation*/
static void __fastcall Rotate90(short *ReIm, int n90) {
 short re, im;
  re= ReIm[0]; im= ReIm[1];
  switch(n90&3) {
  case 0: ReIm[0]= (short)re;    ReIm[1]= (short)im;    break;
  case 1: ReIm[0]= (short)im;    ReIm[1]= (short)(-re); break;
  case 2: ReIm[0]= (short)(-re); ReIm[1]= (short)(-im); break;
  case 3: ReIm[0]= (short)(-im); ReIm[1]= (short)re;    break;
  }/*switch*/
}/*Rotate90*/

/*one point of S signal*/
static void __fastcall S_Point(v34Chan v34Cx, short *where, int S_not_NS) {
 if (S_not_NS) {
   if (TxHsCnt&1) { where[0]=  128; where[1]= 128; } /*0*/
   else           { where[0]= -128; where[1]= 128; } /*90 counterclockwise*/
 }else {
   if (TxHsCnt&1) { where[0]= -128; where[1]= -128; } /*180 counterclockwise*/
   else           { where[0]=  128; where[1]= -128; } /*270 counterclockwise*/
 }/*if*/
}/*S_Point*/

/*one point of TRN1 (4-points constellation)*/
static void __fastcall P4_TrnPoint(v34Chan v34Cx, short *where) {
  where[0]= where[1]= 128; TxCp= (int)Scrm24_02(&TxScrm,3u); Rotate90(where,TxCp);
}/*P4_TrnPoint*/

/*reset tx bit buffering*/
#define TxBitBufReset TxBitBuf= TxBitLen= 0u; TxDataInd= 0

/*one point of TRN2 using 4 or 16-points constellation*/
static void __fastcall Trn2Point(v34Chan v34Cx, short *where) {
 int i,q;
  if (fon(TxTrain4)) {
    where[0]= where[1]= 128;
    TxCp= (int)Scrm24_02(&TxScrm,3u); Rotate90(where,TxCp);
  }else {
    i= (int)Scrm24_04(&TxScrm,0xfu);
    q= (i>>2)&3; i&= 3; TxCp= i;
    q<<= 1; where[0]= (short)(coords[q]<<7); where[1]= (short)(coords[q+1]<<7);
    Rotate90(where,i);
  }/*if*/
}/*Trn2Point*/

/*encode Nbits bits in 4-points constellation (J/Jj/Ja signals)*/
static int __fastcall P4_Encode16bits(v34Chan v34Cx, card32 data, int Nbits, short *where) {
 int i= 0;
  data= Scrm24_NN(&TxScrm,(data&used_bits[Nbits]),Nbits); /*scramble*/
  TxBitBuf|= (data<<TxBitLen); TxBitLen+= (card32)Nbits;
  do {
    where[0]= where[1]= 128;
    TxCp= (TxCp+((int)TxBitBuf&3))&3; /*diff.encoder*/
    Rotate90(where,TxCp);        /*rotate*/
    where+= 2; TxBitBuf>>= 2u; TxBitLen-= 2u;
    i++;
  } while ((i<9)&&(TxBitLen>0u));
  return i;
}/*P4_Encode16bits*/

/*encode 17 bits in 4/16-points constellation (MP frames)*/
static int __fastcall MP_Encode(v34Chan v34Cx, short *where) {
 card32 data; int i,j,q,nbits;

  data= (card32)TxFrame[(TxDataInd>>4)]; data<<= 1u; /*get 17 bit*/
  if (TxDataInd==0) data|= 1u;                  /*sync rather then start-bit*/
  nbits= TxDataSize-TxDataInd;                  /*bits to be sent*/
  if (nbits>16) nbits= 16; nbits++;             /*bits to be encoded*/
  data= Scrm24_NN(&TxScrm,data,nbits);          /*scramble them*/
  TxBitBuf|= (data<<TxBitLen); TxBitLen+= (unsigned)nbits;/*add to bit buffer*/
  TxDataInd+= 16; j= 0;
  if ((fon(TxTrain4))||(TxHsSeg==v90_TxaJa)) {
    do {
      TxCp= (TxCp+((int)TxBitBuf&3))&3;
      where[0]= where[1]= 128;
      Rotate90(where,TxCp);
      TxBitBuf>>= 2u; TxBitLen-= 2; where+= 2; j++;
    } while (TxBitLen>=2);
  }else {
    do {
      i= (int)TxBitBuf&3; q= ((int)TxBitBuf>>2)&3;
      q<<= 1; where[0]= (short)(coords[q]<<7); where[1]= (short)(coords[q+1]<<7);
      TxCp= (TxCp+i)&3; Rotate90(where,TxCp);
      TxBitBuf>>= 4u; TxBitLen-= 4; where+= 2; j++;
    } while (TxBitLen>=4);
  }/*if*/
  return j;
}/*MP_Encode*/

/*scrambler input stream to encode v90 MP,MP' frames*/
#if (_v90d_)
static card32 __fastcall v90_MP_Data(v34Chan v34Cx) {
 card32 r=0u; /*32 bit buffer*/
 int rl= 0;   /*number of bits in this buffer*/
  /*we must store 32 bits in r through intermediate bit buffer TxBitBuf*/
  do {
    if (TxBitLen==0) { /*bit buffer is empty, fill*/
      TxBitBuf= (unsigned)TxFrame[TxDataInd];          /*next 16 data bit*/
      TxBitBuf<<= 1u; if (TxDataInd==0) TxBitBuf|= 1u; /*start bit*/
      TxDataInd++; TxBitLen= 17;
    }/*if*/
    r|= (TxBitBuf<<rl);
    if ((32-rl)>=(int)TxBitLen) {
      /*all bits from TxBitBuf may be stored in r*/
      rl+= TxBitLen; TxBitLen= 0;
    }else {
      /*r is shorter than TxBitBuf*/
      rl= 32-rl; /*number of bit moved from TxBitBuf to r*/
      TxBitLen-= rl; TxBitBuf>>= (unsigned)rl; rl= 32;
    }/*if*/
  } while (rl<32);
  return r;
}/*v90_MP_Data*/
#endif


         /*** V34/V90 TRANSMITTER. Handshaking. ***/

static int __fastcall v34_Hs_Modulate(v34Chan v34Cx, short *Data, int Size, int *Handled) {
 int i, handled, ret, dst, SrcSize;
 VxxRxChan RxChan;
 short TxReIm[32], *SrcBuf;
 card32 bstr;

  RxChan= vxxRx; ret= 0; *Handled= 0; SrcBuf= TxReIm;
  while (Size>0) { handled= 0; TxHsCnt++;
    /*select modulator*/
    if ((TxHsSeg>=v90_TxdPh3)&&(TxHsSeg<=v90_TxdData)) {
      dst= 2; SrcSize= 6; /*dst= v90-style digital transmitter*/
    }else {
      dst= 0; SrcSize= 1; TxReIm[0]= TxReIm[1]= 0; /*dst= QAM modulator*/
    }/*if*/

    /*tx state machine*/
    switch (TxHsSeg) {
    case v34_TxcZero: /*unlimited silence*/
    case v34_TxaZero:
      break;

    /*** CALLING Phase 2 ***/
    case v34_Txc75mlsec: /*75 mlsec of silence (Fb=600)*/
      if (TxHsCnt<=1) { ret= amPCM_mdm;
      }else if (TxHsCnt>=45) { /*45=75mlsec*/
        TxMes("v34. Txc75mlsec=>TxcB1")
        NewTxState(v34Cx,v34_TxcB1); TxCp= 8192;
        vxx_tx_Init(vxxTx,601,1200,0,0); /*unlimited band modulation*/
      }/*if*/
      break;
    case v34_TxcOne: /*One symbol preceding 1-st INFO0c (Fb=600)*/
      Mes1("v34. TxcOne=>TxcINFO0_1st")
      NewTxState(v34Cx,v34_TxcINFO0_1st);
      TxCp= 8192; TxReIm[0]= 8192;
      break;
    case v34_TxcINFO0_1st: /*single INFO0 frame, Fb=600*/
    case v34_TxcINFO0_n:   /*sequence of INFO0 frames*/
      if (TxHsCnt<=1) { /*set normal Fb=600 (v22bis) modulator*/
        vxx_tx_Init(vxxTx,600,1200,0,0); TxEcMark= 0u;
        if (TxCp>=0) TxCp= 8192; else TxCp= -8192;
        if ((TxHsSeg==v34_TxcINFO0_1st)||(Rx_Caps[baud_2400]==0)) i= 0; else i= 1;
        Fill_INFO0(v34Cx,i);
      }/*if*/
      if (BIR(TxFrame,TxDataInd)) TxCp= -TxCp; /*1 means phase inversion*/
      if (TxDataInd==0) { Mes1("v34. Tx INFO0") }
      TxReIm[0]= (short)TxCp;
      if (++TxDataInd>=TxDataSize) { /*end of INFO0 frame*/
        if ((TxHsSeg==v34_TxcINFO0_1st)||(TxGo==v34_TxcB1)) {
          /*goto B1 transmission*/
          TxMes("v34. TxcINFO0=>TxcB1") NewTxState(v34Cx,v34_TxcB1);
        }else { /*repeat INFO0c*/
          TxDataInd= 0; TxHsSeg= v34_TxcINFO0_n;
          if (Rx_Caps[baud_2400]) Fill_INFO0(v34Cx,1);
          if (TxGo) TxGo= v34_TxcB1;
        }/*if*/
      }/*if*/
      break;
    case v34_TxcB1: /*B1 transmission, Fb=600*/
      if (TxHsCnt==10) vxx_tx_Init(vxxTx,601,1200,0,0); /*set unlimited band modulator*/
      TxReIm[0]= (short)TxCp;
      if ((TxGo==v34_TxcNB1)&&(TxSamNum>=TxGoDelay)) {
        /*go to NB transmission*/
        TxMes("v34. TxcB1=>TxcNB1") vxx_tx_Init(vxxTx,601,1200,0,0);
        NewTxState(v34Cx,v34_TxcNB1); TxReIm[0]= (short)(TxCp= -TxCp); TxEcMark= 0u;
      }/*if*/
      break;
    case v34_TxcNB1: /*10 mlsec of NB1 transmission, Fb=600*/
      TxReIm[0]= (short)TxCp;
      if (TxHsCnt>=6) { /*10 mlsec*/
        TxMes("v34. TxcNB1=>Txc670") NewTxState(v34Cx,v34_Txc670);
      }/*if*/
      break;
    case v34_Txc670: /*pause, Fb=600*/
      if ((TxGo)&&(TxSamNum>=TxGoDelay)) { /*goto B2*/
        TxMes("v34. Txc670=>TxcB2") NewTxState(v34Cx,v34_TxcB2);
      }/*if*/
      break;
    case v34_TxcB2: /*B2, Fb=600*/
      if (TxHsCnt<=1) vxx_tx_Init(vxxTx,601,1200,0,0); /*unlimited band modulation*/
      TxReIm[0]= (short)TxCp;
      if ((TxGo)&&(TxSamNum>=TxGoDelay)) { TxMes("v34. TxcB2=>TxcNB2")
        NewTxState(v34Cx,v34_TxcNB2); TxReIm[0]= (short)(TxCp= -TxCp);
        TxEcMark= TxSamNum; /*B2=>NB2 transition used as time mark event*/
      }/*if*/
      break;
    case v34_TxcNB2:/*10 mlsec of NB2, Fb= 600*/
      TxReIm[0]= (short)TxCp;
      if (TxHsCnt>=6) { /*6=10 mlsec*/
        TxMes("v34. TxcNB2=>TxcL1") NewTxState(v34Cx,v34_TxcL1); TxDataInd= 0;
      }/*if*/
      break;
    case v34_TxcL1: /*160 mlsec of L1*/
      /*transmitted by 32 samples (4 mlsec), L-pattern is mult by 2*/
      i= TxDataInd; TxDataInd+= 32; if (TxDataInd>=160) TxDataInd= 0; /*index*/
      for (dst=0; dst<32; dst++) TxReIm[dst]= (short)((int)L1_L2[i++]<<1); /*copy*/
      SrcSize= 32; SrcBuf= TxReIm; dst= 1; /*copy rather then modulation*/
      if (TxHsCnt>=40) { /*4mlsec*40= 160 mlsec*/
        TxMes("v34. TxcL1=>TxcL2") NewTxState(v34Cx,v34_TxcL2);
      }/*if*/
      break;
    case v34_TxcL2: /*L2*/
      /*transmitted by 32 samples, L-pattern as is*/
      i= TxDataInd; TxDataInd+= 32; if (TxDataInd>=160) TxDataInd= 0; /*index*/
      SrcSize= 32; SrcBuf= (short*)&L1_L2[i]; dst= 1; /*copy directly from L1_L2*/
      if (TxGo==v34_Txc75mlsec) {
        /*something strange - phase 2 restart*/
        TxMes("v34. TxcL2=>Txa75mlsec") NewTxState(v34Cx,v34_Txc75mlsec);
      }else if ((TxGo)&&(TxSamNum>=TxGoDelay)) {
        /*goto INFO1c transmission*/
        TxMes("v34. TxcL2=>TxcINFO1")
        NewTxState(v34Cx,v34_TxcINFO1); TxDataInd= 0;
        /*send 1-st reference bit*/
        vxx_tx_Init(vxxTx,600,1200,0,0);
        vxx_tx_ResetTdl(vxxTx); /*!!! Hi, SpeedCom+ (this modem requires a pause!!!)*/
        dst= 0; TxCp= 8192;
        TxReIm[0]= TxReIm[2]= (short)TxCp;
        TxReIm[1]= TxReIm[3]= 0; SrcSize= 2;
      }/*if*/
      break;
    case v34_TxcINFO1: /*INFO1c transmission Fb=600*/
      if (TxHsCnt<=1) TxDataInd= 0;
      if (BIR(TxFrame,TxDataInd)) TxCp= -TxCp; TxReIm[0]= (short)TxCp;
      if (++TxDataInd>=TxDataSize) { /*goto phase 3*/
        TxMes("v34. TxcINFO1=>TxcPh3") NewTxState(v34Cx,v34_TxcPh3);
      }/*if*/
      break;


    /***ANSWERING Phase2***/
    case v34_Txa75mlsec: /*75 mlsec of silence, Fb=600)*/
      if (TxHsCnt<=1) { ret= amPCM_mdm;
      }else if (TxHsCnt>=45) { /*45=75mlsec*/
        TxMes("v34. Txa75mlsec=>TxaA1")
        NewTxState(v34Cx,v34_TxaA1); TxCp= 8192;
        vxx_tx_Init(vxxTx,601,2400,1800,0); /*unlimited band mode*/
      }/*if*/
      break;
    case v34_TxaOne: /*one symbol preceding 1-st INFO0a, Fb=600*/
      Mes1("v34. TxaOne=>TxaINFO0_1st")
      TxCp= 8192; TxReIm[0]= 8192;
      NewTxState(v34Cx,v34_TxaINFO0_1st);
      break;
    case v34_TxaINFO0_1st: /*single INFO0a frame, Fb=600*/
    case v34_TxaINFO0_n:   /*sequence of INFO0a frames*/
      if (TxHsCnt<=1) { /*normal Fb=600 modulation mode*/
        vxx_tx_Init(vxxTx,600,2400,1800,0);
        if (TxCp>=0) TxCp= 8192; else TxCp= -8192;
        if ((TxHsSeg==v34_TxaINFO0_1st)||(Rx_Caps[baud_2400]==0)) i= 0; else i= 1;
        Fill_INFO0(v34Cx,i);
      }/*if*/
      if (BIR(TxFrame,TxDataInd)) TxCp= -TxCp; /*1 means phase inversion*/
      TxReIm[0]= (short)TxCp;
      if (TxDataInd==0) { Mes1("v34. Tx INFO0") }
      if (++TxDataInd>TxDataSize) { /*end of INFO0*/
        if ((TxHsSeg==v34_TxaINFO0_1st)||(TxGo==v34_TxaA1)) {
          /*goto B1 transmission*/
          TxMes("v34. TxaINFO0=>TxaA1") NewTxState(v34Cx,v34_TxaA1);
        }else { /*repeat INFO0c*/
          TxDataInd= 0; TxHsSeg= v34_TxaINFO0_n;
          if (Rx_Caps[baud_2400]) Fill_INFO0(v34Cx,1);
          if (TxGo) TxGo= v34_TxaA1;
        }/*if*/
      }/*if*/
      break;
    case v34_TxaA1: /*A1 transmission*/
      if (TxHsCnt==10) vxx_tx_Init(vxxTx,601,2400,1800,0);
      TxReIm[0]= (short)TxCp;
      if ((TxGo==v34_TxaNA1)&&(TxSamNum>=TxGoDelay)&&(TxHsCnt>40)) {
        /*next step - generate phase inversion*/
        TxMes("v34. TxaA1=>TxaNA1") TxEcMark= 0u;
        NewTxState(v34Cx,v34_TxaNA1); TxReIm[0]= (short)(TxCp= -TxCp);
      }/*if*/
      break;
    case v34_TxaNA1: /*NA1 transmission*/
      TxReIm[0]= (short)TxCp;
      if ((TxGo==v34_TxaA2)&&(TxSamNum>=TxGoDelay)) {
        /*generate 2-nd phase inversion, NA1=>A2 transition is used as time mark*/
        TxMes("v34. TxaNA1=>TxaA2")
        TxEcMark= TxSamNum; TxReIm[0]= (short)(TxCp= -TxCp);
        NewTxState(v34Cx,v34_TxaA2);
      }/*if*/
      break;
    case v34_TxaA2: /*10 mlsec of A2*/
      TxReIm[0]= (short)TxCp;
      if (TxHsCnt>=6) { /*6 = 10 mlsec*/
        TxMes("v34. TxaA2=>TxaL1") NewTxState(v34Cx,v34_TxaL1);
        TxDataInd= 0;
      }/*if*/
      break;
    case v34_TxaL1: /*160 mlsec of L1*/
      /*transmitted by 32 samples (4 mlsec), L-pattern is mult by 2*/
      i= TxDataInd; TxDataInd+= 32; if (TxDataInd>=160) TxDataInd= 0; /*index*/
      for (dst=0; dst<32; dst++) TxReIm[dst]= (short)((int)L1_L2[i++]<<1); /*copy*/
      SrcSize= 32; SrcBuf= TxReIm; dst= 1; /*copy rather then modulation*/
      if (TxHsCnt>=40) { /*4mlsec*40= 160 mlsec*/
        TxMes("v34. TxaL1=>TxaL2") NewTxState(v34Cx,v34_TxaL2);
      }/*if*/
      break;
    case v34_TxaL2: /*L2*/
      /*transmitted by 32 samples, L-pattern as is*/
      i= TxDataInd; TxDataInd+= 32; if (TxDataInd>=160) TxDataInd= 0; /*index*/
      SrcSize= 32; SrcBuf= (short*)&L1_L2[i]; dst= 1; /*copy directly from L1_L2*/
      if (TxGo==v34_Txa75mlsec) {
        /*something strange - phase 2 restart*/
        TxMes("v34. TxaL2=>Txa75mlsec") NewTxState(v34Cx,v34_Txa75mlsec);
      }else if ((TxGo==v34_TxaA3)&&(TxSamNum>=TxGoDelay)) {
        /*next step - A3 transmission*/
        TxMes("v34. TxaL2=>TxaA3") NewTxState(v34Cx,v34_TxaA3);
      }/*if*/
      break;
    case v34_TxaA3: /*50 mlsec of A3*/
      if (TxHsCnt<=1) vxx_tx_Init(vxxTx,601,2400,1800,0);
      TxReIm[0]= (short)TxCp;
      if (TxHsCnt>=30) { /*30=50mlsec*/
        TxMes("v34. TxaA3=>TxaNA3")
        NewTxState(v34Cx,v34_TxaNA3); TxReIm[0]= (short)(TxCp= -TxCp);
      }/*if*/
      break;
    case v34_TxaNA3:/*10 mlsec of NA3*/
      TxReIm[0]= (short)TxCp;
      if (TxHsCnt>=6) { /*6=10mlsec*/
        TxMes("v34. TxaNA3=>Txa670") NewTxState(v34Cx,v34_Txa670);
        vxx_tx_Init(vxxTx,601,2400,0,0); /*pure silence (no guard tone)*/
        TxEcMark= TxSamNum;
      }/*if*/
      break;
    case v34_Txa670: /*pause*/
      if (TxGo==v34_Txa75mlsec) {
        TxMes("v34. Txa670=>Txa75mlsec") NewTxState(v34Cx,v34_Txa75mlsec);
      }else if ((TxGo)&&(TxSamNum>=TxGoDelay)) {
        TxMes("v34. Txa670=>TxcA4") NewTxState(v34Cx,v34_TxaA4);
        vxx_tx_Init(vxxTx,600,2400,1800,0); TxReIm[0]= (short)TxCp;
      }/*if*/
      break;
    case v34_TxaA4: /*A4*/
      TxReIm[0]= (short)TxCp;
      if (TxGo==v34_Txa75mlsec) {
        TxMes("v34. TxaA4=>Txa75mlsec") NewTxState(v34Cx,v34_Txa75mlsec);
      }else if ((TxGo==v34_TxaINFO1)&&(TxSamNum>=TxGoDelay)) {
        TxMes("v34. TxaA4=>TxaINFO1") NewTxState(v34Cx,v34_TxaINFO1);
        TxDataInd= 0;
      }/*if*/
      break;
    case v34_TxaINFO1: /*INFO1a transmission*/
      if (TxHsCnt<=1) TxDataInd= 0;
      if (BIR(TxFrame,TxDataInd)) TxCp= -TxCp; TxReIm[0]= (short)TxCp;
      if (++TxDataInd>=TxDataSize) {
        TxMes("v34. TxaINFO1=>TxaPh3") NewTxState(v34Cx,v34_TxaPh3);
      }/*if*/
      break;


    /***CALLING Phase3***/

    case v34_TxcPh3: /*Phase 3 starting pause*/
      if (TxGo==v34_TxcINFO1) {
        /*return to phase 2*/
        TxMes("v34. TxcPh3=>TxcINFO1") NewTxState(v34Cx,v34_TxcINFO1);
        /*send 1-st reference bit*/
        vxx_tx_Init(vxxTx,600,1200,0,0);
        dst= 0; TxCp= 8192; TxReIm[0]= (short)TxCp; TxReIm[1]= 0;
      }else if ((TxGo)&&(TxSamNum>=TxGoDelay)) {
        /*phase3 start*/
#if (_v90d_)
        if ((fon(v90))&&(fon(v90d))) { /*goto v90 digital phase3*/
          TxMes("v34. TxcPh3=>TxdPh3") NewTxState(v34Cx,v90_TxdPh3);
          /*switch from modulation to Ucode transmission, init v90 encoder*/
          ret= uPCM_mdm;
          v90_EncoderInit(&v90Ex,((FlagSet&Alaw)!=0),(short)Uinfo,&TxScrm,TxtChanNum);
        }else
#endif
        { /*goto v34 phase3*/
          TxMes("v34. TxcPh3=>TxcPreS1") NewTxState(v34Cx,v34_TxcPreS1);
          if (dBm_Red) ret= dBm_mdm|((dBm_Red&0xf)<<5); /*dBm reduction*/
        }/*if*/
      }/*if*/
      break;
    case v34_TxcPreS1: /*pause before S*/
      if (TxHsCnt>=1) {
        TxMes("v34. TxcPreS1=>TxcS1") NewTxState(v34Cx,v34_TxcS1);
      }/*if*/
      break;


    /***ANSWERING Phase3***/

    case v34_TxaPh3: /*70 mlsec pause at 600 sym/sec*/
      if (TxHsCnt<=1) { /*disable guard tone*/
        vxx_tx_Init(vxxTx,600,2400,0,0);
      }else if (TxHsCnt>=42) { /*42=70 mlsec*/
        TxMes("v34. TxaPh3=>TxaPreS") NewTxState(v34Cx,v34_TxaPreS1);
        if (dBm_Red) { /*dBm reduction*/
          ret= dBm_mdm; ret|= ((dBm_Red&0xf)<<5);
        }/*if*/
      }/*if*/
      break;
    case v34_TxaPreS1: /*turn on selected baud rate*/
      /*!!!This pause is introduced for compatibility with ZyXel only*/
      /*   ZyXel doesn' like 75 ms when round-trip delay is large*/
      if (TxHsCnt>=87) { /*140*/
        TxMes("v34. TxaPreS1=>TxaS1") NewTxState(v34Cx,v34_TxaS1);
      }/*if*/
      break;

    /***CALLING AND ANSWERING Phase3***/
    case v34_TxcS1: /*S1 - 128 alternations 0 - 90 (counterclockwise)*/
    case v34_TxaS1:
      S_Point(v34Cx,TxReIm,1);
      if (TxHsCnt<=1) { /*set transmitter*/
        mtbegin(1)
          mtstr("v34. TxPreS1=>TxS1. baud,carrier,caps:")
          mtdwordD(TxBaudSec) mtdwordD(TxCarrierFreq) mtdwordH(Tx_Caps[TxBaudRate])
        mtend
        vxx_tx_Init(vxxTx,TxBaudSec,TxCarrierFreq,0,((int)Tx_Caps[TxBaudRate]>>8)&0xf);
        vxx_tx_SetPowerNorm2(vxxTx,P4_MeanVal8,0);
      }/*if*/
      if (TxHsCnt>=128) {
        /*"new" version (without MD)*/
        TxMes("v34. TxS1=>TxNS2")
        NextTxState(v34Cx,v34_TxcS1,v34_TxcNS2,v34_TxaNS2);
      }/*if*/
      break;
    case v34_TxcNS1: /*NS1 16 alternations 180 - 270 (counterclockwise)*/
    case v34_TxaNS1:
      S_Point(v34Cx,TxReIm,0);
      if (TxHsCnt>=20) { TxMes("v34. TxNS1=>TxMD")
        NextTxState(v34Cx,v34_TxcNS1,v34_TxcMD,v34_TxaMD);
      }/*if*/
      break;
    case v34_TxcS2: /*S2 - 128 alternations 0 - 90 (counterclockwise!)*/
    case v34_TxaS2:
      S_Point(v34Cx,TxReIm,1);
      if (TxHsCnt<=1) { /*turn on selected baud/carrier*/
        Mes1Num1D("v34. Tx baud",TxBaudSec)
        vxx_tx_Init(vxxTx,TxBaudSec,TxCarrierFreq,0,((int)Tx_Caps[TxBaudRate]>>8)&0xf);
      }else if (TxHsCnt>=128) {
        TxMes("v34. TxS2=>TxNS2")
        NextTxState(v34Cx,v34_TxcS2,v34_TxcNS2,v34_TxaNS2);
      }/*if*/
      break;
    case v34_TxcNS2: /*NS2 16 alternations 180 - 270 (counterclockwise)*/
    case v34_TxaNS2:
      S_Point(v34Cx,TxReIm,0);
      if (TxHsCnt>=16) {
        TxMes("v34. TxNS2=>TxPP")
        /*set Echo Canceller*/
        if (RxEchoDelay) {
          /*near echo was found, set start sample for Ec Tx&Rx*/
          /*tx EC start point*/
          bstr= TxSamNum+PPsize8000+RxRTD8000; EcSetTxMark(EcCx,bstr);
          /*rx EC start point*/
          bstr+= (RxEchoDelay+EcOffsetShift); EcSetRxFastTrainMark(EcCx,bstr);
          /*rx EC stop point*/
          EcSetRxSlowTrainMark(EcCx,TxSamNum+PPsize8000+MyTRN1size8000+RxEchoDelay);
          bstr= TxSamNum+PPsize8000+MyTRN1size8000+RxEchoDelay-bstr;
          Mes1Num1D("v34. Echo Train Length:",bstr)
        }/*if*/
        NextTxState(v34Cx,v34_TxcNS2,v34_TxcPP,v34_TxaPP);
      }/*if*/
      break;
    case v34_TxcPP: /*PP-signal transmission*/
    case v34_TxaPP:
      i= (int)PP_sequence[TxHsCnt-1]; TxReIm[0]= PI12_Re[i]; TxReIm[1]= PI12_Im[i];
      if (TxHsCnt<=1) { /*PP is already normalized*/
        vxx_tx_SetPowerNorm1(vxxTx,256,0);
      }else if (TxHsCnt>=288) { TxMes("v34. TxPP=>TxTRN1")
        NextTxState(v34Cx,v34_TxcPP,v34_TxcTRN1,v34_TxaTRN1);
      }/*if*/
      break;
    case v34_TxcTRN1: /*TRN1 4-points pseudo random*/
    case v34_TxaTRN1:
      if (TxHsCnt<=1) { /*power and nil scrambler*/
        vxx_tx_SetPowerNorm2(vxxTx,P4_MeanVal8,0); TxScrm.Sr= 0u;
        MyTRN1size= MyTRN1sizeBauds;
      }/*if*/
      P4_TrnPoint(v34Cx,TxReIm);
      if (TxHsCnt>=(int)MyTRN1size) {
        if ((fon(v90))&&(fon(v90a))) {
          TxMes("v90. TxaTRN1=>TxaJa")
          NewTxState(v34Cx,v90_TxaJa);
        }else {
          TxMes("v34. TxTRN1=>TxJ")
          NextTxState(v34Cx,v34_TxcTRN1,v34_TxcJ,v34_TxaJ);
        }/*if*/
      }/*if*/
      break;
    case v34_TxcJ: /*J-signal*/
    case v34_TxaJ:
      if (RxHsCnt<=1) {
        TxBitBufReset;
#if (v34_UseTrain4)
        fset(RxTrain4);
#else
        fclr(RxTrain4);
#endif
      }/*if*/
      SrcSize= P4_Encode16bits(v34Cx,(FlagSet&RxTrain4)?(card32)J4:(card32)J16,16,TxReIm);
      if ((TxGo)&&(TxSamNum>=TxGoDelay)) {
        if (TxHsSeg==v34_TxcJ) {
          TxMes("v34. TxcJ=>TxcJj") NewTxState(v34Cx,v34_TxcJj);
        }else {
          TxMes("v34. TxaJ=>TxaAfterJ") NewTxState(v34Cx,v34_TxaAfterJ);
        }/*if*/
      }/*if*/
      break;

    /***CALLING RATE RENEGOTIATIONS***/
    case v34_TxcS4: /*S4 - 128 alternations 0 - 90 (counterclockwise)*/
      S_Point(v34Cx,TxReIm,1);
      if (TxHsCnt<=1) {
        vxx_tx_SetPowerNorm2(vxxTx,P4_MeanVal8,0);
      }else if (TxHsCnt>=128) {
        TxMes("v34. TxcS4=>TxcNS4") NewTxState(v34Cx,v34_TxcNS4);
      }/*if*/
      break;
    case v34_TxcNS4: /*NS2 16 alternations 180 - 270 (counterclockwise)*/
      S_Point(v34Cx,TxReIm,0);
      if (TxHsCnt>=16) {
        SetAnalogueTxConstellation(v34Cx,0); /*set rate constellation*/
        if (fon(ClearDownRequest)) {
          TxMes("v34. TxcNS4=>TxcMP") NewTxState(v34Cx,v34_TxcMP);
        }else {
          TxMes("v34. TxcNS4=>TxcTRN2") NewTxState(v34Cx,v34_TxcTRN2);
        }/*if*/
      }/*if*/
      break;


    /***CALLING Phase4*/
    case v34_TxcJj: /*Jj-signal*/
      SrcSize= P4_Encode16bits(v34Cx,Jj,16,TxReIm); /*8-points*/
      TxMes("v34. TxcJj=>TxcTRN2") NewTxState(v34Cx,v34_TxcTRN2);
      SetAnalogueTxConstellation(v34Cx,1); /*set handshaking constellation*/
      break;
    case v34_TxcTRN2: /*TRN2*/
      if (TxHsCnt<=1) {
        ResetScrm(&TxScrm,0u); /*scrambler must start from 0*/
        vxx_tx_SetPowerNorm2(vxxTx,TxTrainAmpl,0);
      }/*if*/
      Trn2Point(v34Cx,TxReIm);
      if ((TxHsCnt>=MyTRN2size)||((TxHsCnt>=1024)&&(RxHsSeg>v34_RxcTRN2)&&(RxHsSeg<v34_RxcE)&&(RxHsCnt>4096))) {
        /*limit of TRN2 or received train large enough*/
        RxBitRate= SelectBestBitRate(v34Cx,MeanErr1);
        Mes1Num2D("v34. TxcTRN2=>TxcMP. TxHsCnt,RxBitRate:",TxHsCnt,bit_sec[RxBitRate])
        NewTxState(v34Cx,v34_TxcMP);
      }/*if*/
      break;
    case v34_TxcMP: /*MP frame transmission*/
      if (TxHsCnt<=1) {
        if (fon(ClearDownRequest)) { /*no TRN2 has been transmitted*/
          TxCp= 1; TxScrm.Sr= 0u;
          vxx_tx_SetPowerNorm2(vxxTx,TxTrainAmpl,0);
        }/*if*/
        Fill_MP(v34Cx,0); TxBitBufReset;
      }/*if*/
      SrcSize= MP_Encode(v34Cx,TxReIm);
      if (TxDataInd>TxDataSize) {
        TxDataInd= 0; /*end of MP frame*/
        if ((RxHsSeg>v34_RxcMP)&&(TxHsCnt>=24)) {
          TxMes("v34. TxcMP=>TxcMPp") NewTxState(v34Cx,v34_TxcMPp);
        }/*if*/
      }/*if*/
      break;
    case v34_TxcMPp: /*MPp frame*/
      if (TxHsCnt<=1) Fill_MP(v34Cx,1);
      SrcSize= MP_Encode(v34Cx,TxReIm);
      if (TxDataInd>TxDataSize) {
        TxDataInd= 0; /*end of MP frame*/
        if ((RxHsSeg>v34_RxcMPp)&&(TxSamNum>=TxGoDelay)&&(foff(ClearDownRequest))) {
          TxMes("v34. TxcMPp=>TxcE") NewTxState(v34Cx,v34_TxcE);
        }/*if*/
      }/*if*/
      break;
    case v34_TxcE: /*20 ones*/
      if (TxHsCnt<=1) TxDataSize= 11; else TxDataSize=7;
      TxFrame[0]= 0xfffu; TxDataInd= 0;
      SrcSize= MP_Encode(v34Cx,TxReIm);
      if (TxHsCnt>1) {
        TxMes("v34. TxcE=>TxcONES") NewTxState(v34Cx,v34_TxcONES);
      }/*if*/
      break;

    /***ANSWERING RATE RENEGOTIATIONS***/
    case v34_TxaS4: /*S4 - 128 alternations 0 - 90 (counterclockwise)*/
      S_Point(v34Cx,TxReIm,1);
      if (TxHsCnt<=1) {
        vxx_tx_SetPowerNorm2(vxxTx,P4_MeanVal8,0);
      }else if (TxHsCnt>=128) {
        TxMes("v34. TxaS4=>TxaNS4") NewTxState(v34Cx,v34_TxaNS4);
      }/*if*/
      break;
    case v34_TxaNS4: /*NS2 16 alternations 180 - 270 (counterclockwise)*/
      S_Point(v34Cx,TxReIm,0);
      if (TxHsCnt>=16) {
        SetAnalogueTxConstellation(v34Cx,0); /*set rate constellation*/
        if (fon(ClearDownRequest)) {
          TxMes("v34. TxaNS4=>TxaMP") NewTxState(v34Cx,v34_TxaMP);
        }else {
          TxMes("v34. TxaNS4=>TxaTRN2") NewTxState(v34Cx,v34_TxaTRN2);
        }/*if*/
      }/*if*/
      break;

    /***ANSWERING Phase4***/
    case v34_TxaAfterJ: /*pause*/
      if ((TxGo)&&(TxSamNum>=TxGoDelay)) {
        TxMes("v34. TxaAfterJ=>TxaS3") NewTxState(v34Cx,v34_TxaS3);
      }/*if*/
      break;
    case v34_TxaS3:  /*S3 - 128 alternations 0 - 90 (counterclockwise)*/
      S_Point(v34Cx,TxReIm,1);
      if (TxHsCnt<=1) { /*turn on selected baud/carrier*/
        Mes1Num1D("v34. Tx baud",TxBaudSec)
        vxx_tx_Init(vxxTx,TxBaudSec,TxCarrierFreq,0,((int)Tx_Caps[TxBaudRate]>>8)&0xf);
      }else if (TxHsCnt>=128) {
        TxMes("v34. TxaS3=>TxaNS3") NewTxState(v34Cx,v34_TxaNS3);
      }/*if*/
      break;
    case v34_TxaNS3: /*NS3 - 16 alternations 180-270 (counterclockwise)*/
      S_Point(v34Cx,TxReIm,0);
      if (TxHsCnt>=16) {
        SetAnalogueTxConstellation(v34Cx,1); /*set handshaking constellation*/
        TxMes("v34. TxaNS3=>TxaTRN2") NewTxState(v34Cx,v34_TxaTRN2);
      }/*if*/
      break;
    case v34_TxaTRN2: /*TRN2*/
      if (TxHsCnt<=1) {
        ResetScrm(&TxScrm,0u); /*scrambler must start from 0*/
        vxx_tx_SetPowerNorm2(vxxTx,TxTrainAmpl,0);
      }/*if*/
      Trn2Point(v34Cx,TxReIm);
      if ((TxHsCnt>=MyTRN2size)||((TxHsCnt>=512)&&(RxHsSeg>v34_RxaTRN2)&&(RxHsSeg<v34_RxaE)&&(RxHsCnt>1536))) {
        RxBitRate= SelectBestBitRate(v34Cx,MeanErr1);
        Mes1Num2D("v34. TxaTRN2=>TxaMP. TxHsCnt,RxBitRate:",TxHsCnt,bit_sec[RxBitRate])
        NewTxState(v34Cx,v34_TxaMP);
      }/*if*/
      break;
    case v34_TxaMP: /*MP frame transmission*/
      if (TxHsCnt<=1) {
        if (fon(ClearDownRequest)) { /*no TRN2 has been sent*/
          TxCp= 1; TxScrm.Sr= 0u;
          vxx_tx_SetPowerNorm2(vxxTx,TxTrainAmpl,0);
        }/*if*/
        Fill_MP(v34Cx,0); TxBitBufReset;
      }/*if*/
      SrcSize= MP_Encode(v34Cx,TxReIm);
      if (TxDataInd>TxDataSize) {
        TxDataInd= 0; /*end of MP frame*/
        if ((RxHsSeg>v34_RxaMP)&&(TxHsCnt>=24)) {
          TxMes("v34. TxaMP=>TxaMPp") NewTxState(v34Cx,v34_TxaMPp);
        }/*if*/
      }/*if*/
      break;
    case v34_TxaMPp: /*MPp frame transmission*/
      if (TxHsCnt<=1) Fill_MP(v34Cx,1);
      SrcSize= MP_Encode(v34Cx,TxReIm);
      if (TxDataInd>TxDataSize) {
        TxDataInd= 0; /*end of MP frame*/
        if ((RxHsSeg>v34_RxaMPp)&&(TxSamNum>=TxGoDelay)&&(foff(ClearDownRequest))) {
          TxMes("v34. TxaMPp=>TxaE") NewTxState(v34Cx,v34_TxaE);
        }/*if*/
      }/*if*/
      break;
    case v34_TxaE: /*20 ones*/
      if (TxHsCnt<=1) TxDataSize= 11; else TxDataSize= 7;
      TxFrame[0]= 0xfffu; TxDataInd= 0;
      SrcSize= MP_Encode(v34Cx,TxReIm);
      if (TxHsCnt>1) {
        TxMes("v34. TxaE=>TxaONES") NewTxState(v34Cx,v34_TxaONES);
      }/*if*/
      break;

    case v34_TxcONES: /*B1 transmission*/
    case v34_TxaONES:
      if (TxHsCnt<=1) {
        SetEncoderParameters(v34Cx);
      }/*if*/
      SrcBuf= v34_encode(&v34Ex); SrcSize= 8;
      for (i=0; i<16; i++) TxReIm[i]= SrcBuf[i];
      if (++TxHsCnt>=TxDataSize) {
        /*TxDataSize= sizeof(data frame) in mapping frames*/
        Mes2("v34. start of data transmission")
        if (TxHsSeg==v34_TxcONES) TxHsSeg= v34_TxcData; else TxHsSeg= v34_TxaData;
        SetInpBitStream(&TxScrm,User2Line);
        SetInpBitAux(&TxScrm,User2Aux);
        ResetScrmInputStream(&TxScrm);
        SetAnalogueTxConstellation(v34Cx,0); /*set rate constellation*/
        ret= vxx_event_RTS_ON;
      }/*if*/
      break;

    /***v90 digital specific states***/
#if (_v90d_)
    case v90_TxdPh3: /*silence generation*/
      /*we send a silence and wait for the end of the remote trainig sequence (Ja)*/
      for (i=0; i<6; i++) TxReIm[i]= 0;
      if ((TxGo)&&(TxSamNum>=TxGoDelay)) {
        /*Ja received, we must phase3 - Sd,NSd,TRN1d,...*/
        TxMes("v90. TxdPh3=>TxdSd") NewTxState(v34Cx,v90_TxdSd);
      }/*if*/
      break;
    case v90_TxdSd: /*Sd - 64 frames*/
      v90_fillSdFrame(&v90Ex,TxReIm,1);
      if (TxHsCnt>=64) {
        TxMes("v90. TxdSd=>TxdNSd") NewTxState(v34Cx,v90_TxdNSd);
      }/*if*/
      break;
    case v90_TxdNSd: /*NSd - 8 frames*/
      v90_fillSdFrame(&v90Ex,TxReIm,0);
      if (TxHsCnt>=8) {
        /*prepare to start TRN1d - reset scrambler*/
        TxMes("v90. TxdNSd=>TxdTRN1d") NewTxState(v34Cx,v90_TxdTRN1d);
        ResetScrm(&TxScrm,0);
        if (RxEchoDelay) {
          card32 ui;
          /*echo exists, set start sample for echo canceller Tx&Rx*/
          /*tx EC start point*/
          bstr= TxSamNum+RxRTD8000; EcSetTxMark(EcCx,bstr);
          /*rx EC start point*/
          bstr+= (RxEchoDelay+v90_EcOffsetShift); EcSetRxFastTrainMark(EcCx,bstr);
          /*rx EC stop point*/
          ui= TxSamNum+TRN1d_size+RxEchoDelay; /*+(RxRTD8000>>2)*/
          EcSetRxSlowTrainMark(EcCx,ui);
          Mes1Num1D("v90. Echo Train Length:",(ui-bstr))
        }/*if*/
      }/*if*/
      break;
    case v90_TxdTRN1d: /*TRN1d*/
      v90_StartupSignals(&v90Ex,0x3fu,6,TxReIm,0u);
      if (TxHsCnt>=TRN1d_sym) {
        TxMes("v90. TxdTRN1d=>TxdJd") NewTxState(v34Cx,v90_TxdJd);
        Fill_Jd(v34Cx); TxDataInd= 0; /*fill tx buffer by our Jd*/
      }/*if*/
      break;
    case v90_TxdJd: /*Jd*/
      /*send Jd (as sign bits of output samples) by 17 bits*/
      bstr= TxFrame[TxDataInd]; bstr<<= 1u; /*get next 16 data bit + start*/
      if (TxDataInd==0) bstr|= 1u;
      if (TxDataInd<=3) SrcSize= 17; else SrcSize= 4;
      v90_StartupSignals(&v90Ex,bstr,SrcSize,TxReIm,1u);/*encode*/
      if (++TxDataInd>=5) { TxDataInd= 0;
        if ((TxGo)&&(TxSamNum>=TxGoDelay)) {
          TxMes("v90. TxdJd=>TxdJdd") NewTxState(v34Cx,v90_TxdJdd);
        }/*if*/
      }/*if*/
      break;
    case v90_TxdJdd: /*Jd'*/
      SrcSize= 12; /*Jd' - 12 zeroes*/
      v90_StartupSignals(&v90Ex,0u,SrcSize,TxReIm,1u);/*encode*/
      if (f2on(with_DIL)) { /*DIL requested by remote modem*/
        TxMes("v90. TxdJdd=>TxdDIL") NewTxState(v34Cx,v90_TxdDIL);
      }else { /*no DIL requested goto phase 4*/
        TxMes("v90. TxdJdd=>TxdRi") NewTxState(v34Cx,v90_TxdRi);
      }/*if*/
      break;
    case v90_TxdDIL: /*DIL*/
      i= v90_GenerateDIL(&v90Ex,TxReIm,6,&SrcSize,((TxGo)&&(TxSamNum>=TxGoDelay)));
      if (i) {
        TxMes("v90. TxdDIL=>TxdRi") NewTxState(v34Cx,v90_TxdRi);
      }/*if*/
      break;
    case v90_TxdRi: /*Ri*/
      /*Ri composed from Uinfo, no constellation used => no encoder settings*/
      v90_fillRxFrame(&v90Ex,TxReIm,0); /*fragment of Ri*/
      if ((TxGo)&&(TxSamNum>=TxGoDelay)) {
        /*CPt received, we are ready to start phase 4*/
        TxMes("v90. TxdRi=>TxdNRi") NewTxState(v34Cx,v90_TxdNRi);
      }/*if*/
      break;
    case v90_TxdNRi: /*NRi*/
      v90_fillRxFrame(&v90Ex,TxReIm,2);
      if (TxHsCnt>=4) {
        TxMes("v90. TxdNRi=>TxdTRN2d") NewTxState(v34Cx,v90_TxdTRN2d);
        /*set v90 encoder to the constellation/shaper from CPt*/
        i= v90_SetTrainParameters(&v90Ex,last_CP_MP,size_CP_MP);
        if (i) {
          Mes1Num1D("v90. TxdNRi=>Stop invalid CP:",i)
          NewTxState(v34Cx,v90_TxdPh3); ret= vxx_event_CD_OFF;
        }/*if*/
      }/*if*/
      break;
    case v90_TxdRd: /*Rd*/
      /*rate renegotiation state. encoder must use current (data) constellation*/
      if (TxHsCnt<=1) { TxMes("v90. TxdRd") }
      v90_fillRxFrame(&v90Ex,TxReIm,1); /*fragment of Rd*/
      if (TxHsCnt>=64) { /*384T (6*64)*/
        TxMes("v90. TxdRd=>TxdNRd") NewTxState(v34Cx,v90_TxdNRd);
      }/*if*/
      break;
    case v90_TxdNRd: /*NRd*/
      v90_fillRxFrame(&v90Ex,TxReIm,3);
      if (TxHsCnt>=4) {
        TxMes("v90. TxdNRd=>TxdTRN2d") NewTxState(v34Cx,v90_TxdTRN2d);
        /*encoder has to use special rate encoder mode (constellations from CPt and
          shaper parameters from previous data mode)*/
        v90_SetRateParameters(&v90Ex);
      }/*if*/
      break;
    case v90_TxdRt: /*Rt*/
      /*we may use current (rate=CPt) constellation*/
      v90_fillRxFrame(&v90Ex,TxReIm,1); /*fragment of Rd/Rt*/
      if (TxHsCnt>=64) {
        TxMes("v90. TxdRt=>TxdNRt") NewTxState(v34Cx,v90_TxdNRt);
      }/*if*/
      break;
    case v90_TxdNRt: /*NRt*/
      v90_fillRxFrame(&v90Ex,TxReIm,3);
      if (TxHsCnt>=4) {
        TxMes("v90. TxdNRt=>TxdMP") NewTxState(v34Cx,v90_TxdMP);
        v90_SetRateParameters(&v90Ex);
      }/*if*/
      break;
    case v90_TxdTRN2d:/*TRN2d*/
      if (TxHsCnt<=1) { TxDataInd= 0;
        /*prepare to generate scrambled ones*/
        ResetScrm(&TxScrm,0u); ResetScrmInputStream(&TxScrm); /*reset scrambler*/
        SetInpBitStream(&TxScrm,(InputStream_t)TxOnes);       /*ones generator*/
        SetScrmId(&TxScrm,(void*)v34Cx);
      }/*if*/
      v90_GetDataFrame(&v90Ex,TxReIm); TxDataInd+= 6;
    /*if ((TxDataInd>=TRN2d_size)||((RxHsSeg==v90_RxdCP)&&(RxHsCnt>3000))) {*/
      if ((TxDataInd>=TRN2d_size)&&(RxHsSeg==v90_RxdCP)) {
        /*if TRN2d > limit or we have train large enough for good training*/
        /*this trainig enlargement is used to achieve better reception quality*/
        TxMes("v90. TxdTRN2d=>TxdMP") NewTxState(v34Cx,v90_TxdMP);
        RxBitRate= SelectBestBitRate(v34Cx,MeanErr1);
      }/*if*/
      break;
    case v90_TxdMP: /*MP/MP'*/
      if (TxHsCnt<=1) { /*prepare to send 1-st MP*/
        Fill_MP(v34Cx,0); TxBitBufReset; /*prepare MP frame to send*/
        TxTrellis= 0; TxCarrierFreq= v90_BitsPerDataFrame(&v90Ex); TxCp= 0;
        Mes1Num1D("v90. D:",TxCarrierFreq)
        SetInpBitStream(&TxScrm,(InputStream_t)v90_MP_Data); /*MP sender*/
        ResetScrmInputStream(&TxScrm); /*clear scrambler bit buffer*/
        SetScrmId(&TxScrm,(void*)v34Cx); f2clr(MP_CP_transmitted);
      }/*if*/
      v90_GetDataFrame(&v90Ex,TxReIm); /*encode next portion*/
      TxTrellis+= TxCarrierFreq; /*bits sent*/
      if (TxTrellis>=TxDataSize) {/*end of MP/MP' frame*/
        TxBitBufReset; TxTrellis= 0; ResetScrmInputStream(&TxScrm);
        if ((f2on(MP_CP_received))&&(f2off(MP_CP_transmitted))&&(++TxCp>5)) {
          /*we have correctly received CP, convert MP to MP'*/
          TxMes("v90. TxdMP=>TxdMPp")
          f2set(MP_CP_transmitted); Fill_MP(v34Cx,1); TxCp= 0;
          TxBitBufReset; ResetScrmInputStream(&TxScrm);
        }else if ((f2on(MP_CP_transmitted))&&(f2on(MPp_CPp_received))&&(TxSamNum>=TxGoDelay)&&(foff(ClearDownRequest))&&(++TxCp>=5)) {
          /*stop MP' transmission if:
            1) MP'/CP' received
            2) round-trip delay timer has elapsed
            3) this is not cleardown
            if this is cleardown we remain in this state forever
          */
          TxMes("v90. TxdMPp=>TxdEd") NewTxState(v34Cx,v90_TxdEd);
          SetInpBitStream(&TxScrm,(InputStream_t)TxZeroes); /*Ed - scrambled zeroes*/
          ResetScrmInputStream(&TxScrm);
        }/*if*/
      }/*if*/
      break;
    case v90_TxdEd: /*Ed - 2 data frames of zeroes*/
      v90_GetDataFrame(&v90Ex,TxReIm);
    /*if (TxHsCnt>=2) {*/ /*sent*/
      if (TxHsCnt>=4) { /*sent*/
        if (f2on(silence_request)) {
          /*this is rate with silence request, go to silence*/
          TxMes("v90. TxdEd=>TxdSilence") NewTxState(v34Cx,v90_TxdSilence);
          f2clr((MP_CP_received|MPp_CPp_received));
        }else { /*end of phase4/rate, go to B1d*/
          /*set v90 encoder to constellation/shaper from the last CP/CP'*/
          i= v90_SetDataParameters(&v90Ex,last_CP_MP,size_CP_MP);
          if (i) {
            Mes1Num1D("v90. TxdEd=>Stop invalid CP:",i)
            NewTxState(v34Cx,v90_TxdPh3); ret= vxx_event_CD_OFF;
          }else {
            TxMes("v90. TxdEd=>TxdB1") NewTxState(v34Cx,v90_TxdB1d);
            ResetScrm(&TxScrm,0u); ResetScrmInputStream(&TxScrm); /*reset scrambler*/
            SetInpBitStream(&TxScrm,(InputStream_t)TxOnes); /*B1d = scrambled ones*/
          }/*if*/
        }/*if*/
      }/*if*/
      break;
    case v90_TxdSilence:/*silence generation - rate renegotiation with silence*/
      for (i=0; i<6; i++) TxReIm[i]= 0;
      if ((TxGo)&&(TxGoDelay>=TxSamNum)) {
        TxMes("v90. TxdSilence=>TxdRt") NewTxState(v34Cx,v90_TxdRt);
        /*I don't know what must we do with encoder shaper state, left as is*/
      }/*if*/
      break;
    case v90_TxdB1d: /*B1d= 48 data frames*/
      v90_GetDataFrame(&v90Ex,TxReIm);
      if (TxHsCnt>=48) {
        /*B1d finished go to data transmission*/
        NewTxState(v34Cx,v90_TxdData);
        Mes2("v90. start of data transmission")
        if ((RxHsSeg==v90_RxdData)||(RxHsSeg==v90_RxdB1)) f2clr((MP_CP_received|MPp_CPp_received));
        ResetScrmInputStream(&TxScrm);
        SetScrmId(&TxScrm,UpperId);
        SetInpBitStream(&TxScrm,User2Line);
        ret= vxx_event_RTS_ON; /*to inform upper layer*/
      }/*if*/
      break;
#endif

#if (_v90a_)
    /***v90 analogue specific states***/

    case v90_TxaJa: /*Ja transmission*/
      if (TxHsCnt<=1) {
        Fill_DIL_Descr(v34Cx); TxDataInd= 0; TxBitBufReset;
      }/*if*/
      SrcSize= MP_Encode(v34Cx,TxReIm);
      if (TxDataInd>TxDataSize) TxDataInd= 0;
      if ((TxGo)&&(TxSamNum>=TxGoDelay)) {
        TxMes("v90. TxaJa=>Txa5s") NewTxState(v34Cx,v90_Txa5s);
      }/*if*/
      break;
    case v90_Txa5s: /*pause*/
      if ((TxGo)&&(TxSamNum>=TxGoDelay)) {
        TxMes("v90. Txa5s=>TxaS1") NewTxState(v34Cx,v90_TxaS);
      }/*if*/
      break;
    case v90_TxaS: /*S*/
      S_Point(v34Cx,TxReIm,1);
      if ((TxGo)&&(TxSamNum>=TxGoDelay)&&(!(TxHsCnt&1))) {
        TxMes("v90. TxaS=>TxaNS") NewTxState(v34Cx,v90_TxaNS);
      }/*if*/
      break;
    case v90_TxaNS: /*NS*/
      S_Point(v34Cx,TxReIm,0);
      if (TxHsCnt>=16) {
        TxMes("v90. TxaNS=>TxaSCR0")
        TxHsSeg= v90_TxaSCR0; TxHsCnt= 0;
      }/*if*/
      break;
    case v90_TxaSCR0: /*SCR0 - implemented as scrambled ones*/
      if (TxHsCnt<=1) { /*select handshaking constellation*/
        SetAnalogueTxConstellation(v34Cx,1);
        vxx_tx_SetPowerNorm2(vxxTx,TxTrainAmpl,0);
      }/*if*/
      Trn2Point(v34Cx,TxReIm);
      if ((TxGo)&&(TxSamNum>=TxGoDelay)) {
        TxMes("v90. TxaSCR0=>TxaS_CPt") NewTxState(v34Cx,v90_TxaS_CPt);
     }/*if*/
      break;
    case v90_TxaS_CPt: /*S before CPt*/
      if (TxHsCnt<=1) vxx_tx_SetPowerNorm2(vxxTx,P4_MeanVal8,0);
      S_Point(v34Cx,TxReIm,1);
      if (TxHsCnt>=128) {
        TxMes("v90. TxaS_CPt=>TxaNS_CPt") NewTxState(v34Cx,v90_TxaNS_CPt);
      }/*if*/
      break;
    case v90_TxaNS_CPt: /*NS before CPt*/
      S_Point(v34Cx,TxReIm,0);
      if (TxHsCnt>=16) {
        TxMes("v90. TxaNS_CPt=>TxaCPt") NewTxState(v34Cx,v90_TxaCPt);
        f2set(CPs_sent);
      }/*if*/
      break;
    case v90_TxaCPt: /*CPt*/
      if (TxHsCnt<=1) {
        vxx_tx_SetPowerNorm2(vxxTx,TxTrainAmpl,0); /*constellation/power*/
        TxDataSize= v90_GenerateCP(TxFrame,1/*CPt*/,0/*CPs*/,0/*Ack*/,TxRateMask);
        RxBitRate= (v34_bit_rates)v90_drn2bps((TxFrame[1]>>2)&0x1f,0);
        TxBitBufReset;
      }/*if*/
      SrcSize= MP_Encode(v34Cx,TxReIm);
      if (TxDataInd>TxDataSize) { TxDataInd= 0; /*end of CPt frame*/
        if ((TxGo)&&(TxGoDelay>=TxSamNum)) { /*Ri=>NRi found*/
          TxMes("v90. TxaCPt=>TxaSCR") NewTxState(v34Cx,v90_TxaSCR);
        }/*if*/
      }/*if*/
      break;
    case v90_TxaS_rate: /*S in rate*/
      S_Point(v34Cx,TxReIm,1);
      if (TxHsCnt<=1) { /*select 4-point constellation*/
        TxMes("v90. TxaS_rate")
        SetAnalogueTxConstellation(v34Cx,0);
        vxx_tx_SetPowerNorm2(vxxTx,P4_MeanVal8,0);
      }else if (TxHsCnt>=128) {
        TxMes("v90. TxaS_rate=>TxaNS_rate") NewTxState(v34Cx,v90_TxaNS_rate);
      }/*if*/
      break;
    case v90_TxaNS_rate: /*NS in rate*/
      S_Point(v34Cx,TxReIm,0);
      if (TxHsCnt>=16) {
        TxMes("v90. TxaNS_rate=>TxaSCR") NewTxState(v34Cx,v90_TxaSCR);
/*      f2clr(CPs_sent);   rate with silence*/
        f2set(CPs_sent); /*rate witout silence*/
      }/*if*/
      break;
    case v90_TxaSCR: /*SCR in handshaking/rate*/
      if (TxHsCnt<=1) {
        vxx_tx_SetPowerNorm2(vxxTx,TxTrainAmpl,0);      /*constellation/power*/
        ResetScrmInputStream(&TxScrm);                  /*reset scrambler*/
        SetInpBitStream(&TxScrm,(InputStream_t)TxOnes); /*ones generator*/
      }/*if*/
      Trn2Point(v34Cx,TxReIm);
      if (TxHsCnt>=(TxBaudSec>>1)) {
        TxMes("v90. TxaSCR=>TxaCP") NewTxState(v34Cx,v90_TxaCP);
      }/*if*/
      break;
    case v90_TxaCP: /*CP/CP'*/
      if (TxHsCnt<=1) { /*prepare to send 1-st CP*/
        if (f2off(CPs_sent)) i= 1; else i= 0;
        TxDataSize= v90_GenerateCP(TxFrame,0/*CPt*/,i/*CPs*/,0/*Ack*/,TxRateMask);
        RxBitRate= (v34_bit_rates)v90_drn2bps((TxFrame[1]>>2)&0x1f,1);
        TxBitBufReset; f2clr(MP_CP_transmitted);
      }/*if*/
      SrcSize= MP_Encode(v34Cx,TxReIm);
      if (TxDataInd>TxDataSize) { TxDataInd= 0; /*end of CP/CP' frame*/
        if ((f2on(MP_CP_received))&&(f2off(MP_CP_transmitted))) {
          /*we have correctly received MP, convert CP to CP'*/
          TxMes("v90. TxaCP=>TxaCPp") f2set(MP_CP_transmitted);
          if (f2off(CPs_sent)) i= 1; else i= 0;
          TxDataSize= v90_GenerateCP(TxFrame,0/*CPt*/,i/*CPs*/,1/*Ack*/,TxRateMask);
        }else if ((f2on(MP_CP_transmitted))&&(f2on(MPp_CPp_received))&&(TxSamNum>=TxGoDelay)&&(foff(ClearDownRequest))) {
          /*stop CP' transmission if:
            1) MP' recived
            2) round-trip delay timer has elapsed
            3) this is not cleardown
            if this is cleardown we remain in this state forever
          */
          if (f2off(CPs_sent)) { f2set(CPs_sent);
            TxMes("v90. TxaCPs=>TxaSCR") NewTxState(v34Cx,v90_TxaSCR);
            f2clr(MP_CP_transmitted);
            f2clr(MP_CP_received|MPp_CPp_received);
          }else {
            TxMes("v90. TxaCPp=>TxaE") NewTxState(v34Cx,v90_TxaE);
          }/*if*/
        }/*if*/
      }/*if*/
      break;
    case v90_TxaE: /*20 ones*/
      if (TxHsCnt<=1) TxDataSize= 11; else TxDataSize= 7;
      TxFrame[0]= 0xfffu; TxDataInd= 0;
      SrcSize= MP_Encode(v34Cx,TxReIm);
      if (TxHsCnt>1) {
        TxMes("v90. TxaE=>TxaB1") NewTxState(v34Cx,v90_TxaB1);
      }/*if*/
      break;
    case v90_TxaB1: /*B1*/
      if (TxHsCnt<=1) {
        SetEncoderParameters(v34Cx);
      }/*if*/
      SrcBuf= v34_encode(&v34Ex); SrcSize= 8;
      for (i=0; i<16; i++) TxReIm[i]= SrcBuf[i];
      if (++TxHsCnt>=TxDataSize) {
        /*TxDataSize= sizeof(data frame) in mapping frames*/
        Mes2("v90. start of data transmission")
        TxHsSeg= v90_TxaData;
        SetInpBitStream(&TxScrm,User2Line);
        ResetScrmInputStream(&TxScrm);
        SetAnalogueTxConstellation(v34Cx,0); /*set rate constellation*/
        ret= vxx_event_RTS_ON;
      }/*if*/
      break;

#endif /*_v90a_*/


    default:
      break;
    }/*switch*/

    if (!dst) { /*modulate*/
      handled= (*vxx_tx_Modulate)(vxxTx,TxReIm,SrcSize,Data,Size);
    }else if (dst==2) { /*v90 style copy */
      handled= vxx_copy_Modulate(vxxTx,TxReIm,SrcSize,Data,Size);
    }else { /*copy (L1/L2)*/
      handled= vxx_copy_Modulate(vxxTx,SrcBuf,SrcSize,Data,Size);
    }
    Data+= handled; Size-= handled; *Handled+= handled; handled= 0;

    if (ret)
      return ret;
  }/*while*/
  return 0;
}/*v34_Hs_Modulate*/



    /*** V34/V90 TRANSMITTER. Modultion entry point. ***/

/*common entry point for all kinds of modulation in v34*/
int __fastcall v34_Modulate(v34Chan v34Cx, short *Data, int Size, int *Handled) {
 short *TxReIm; int i, handled;
  handled= 0;
  if ((TxHsSeg==v34_TxcData)||(TxHsSeg==v34_TxaData)||(TxHsSeg==v90_TxaData)) {
    /*v34/v90_analogue data transmission mode*/
    while (Size>0) {
      TxReIm= v34_encode(&v34Ex);
      i= (*vxx_tx_Modulate)(vxxTx,TxReIm,8,Data,Size);
      Data+= i; Size-= i; handled+= i;
    }/*while*/
    _v34DpModulate
    *Handled= handled; return 0;
#if (_v90d_)
  }else if (TxHsSeg==v90_TxdData) {
    /*v90_digital data transmission mode*/
    short TxBuf[6];
    while (Size>0) {
      v90_GetDataFrame(&v90Ex,TxBuf);
      i= vxx_copy_Modulate(vxxTx,TxBuf,6,Data,Size);
      Data+= i; Size-= i; handled+= i;
    }/*while*/
    *Handled= handled; return 0;
#endif
  }else { /*handshaking*/
    return v34_Hs_Modulate(v34Cx,Data,Size,Handled);
  }/*if*/
}/*v34_Modulate*/


      /*** V34/V90 TRANSMITTER. External control. ***/

/*set bit stream to be transmitted*/
void __fastcall v34_SetUser2Line(v34Chan v34Cx, InputStream_t BitProc) {
  User2Line= BitProc;
  if ((TxHsSeg==v34_TxcData)||(TxHsSeg==v34_TxaData)||
      (TxHsSeg==v90_TxdData)||(TxHsSeg==v90_TxaData)) {
    SetInpBitStream(&TxScrm,BitProc);
  }/*if*/
}/*v34_SetUser2Line*/

/*set auxiliary bit stream to be transmitted*/
void __fastcall v34_SetUser2Aux(v34Chan v34Cx, InputStream_t BitProc) {
  User2Aux= BitProc; f2set(RequestAuxChannel);
  if ((TxHsSeg==v34_TxcData)||(TxHsSeg==v34_TxaData)) SetInpBitAux(&TxScrm,BitProc);
}/*v34_SetUser2Aux*/

/*transmitter initial setting*/
void __fastcall v34_tx_Init(v34Chan v34Cx, int Calling, int Capabilities) {
 int CrrFreq;
  ZZZZZZZZZZZZZZZ= zzzzzzzzzzzzzzz;
  Mes1Num2H("v34. TxInit. Calling,Caps:",Calling,Capabilities)
  fclr((RetrainInProgress|RateInProgress));
  if      (Capabilities==2) { fset((v90d|v90)); fclr(v90a); }
  else if (Capabilities==1) { fset((v90a|v90)); fclr(v90d); }
  else                      { fclr((v90a|v90d|v90)); }
  if (fon(v90d)) Calling= 1;
  if (fon(v90a)) Calling= 0;
  Txh1r= Txh1i= Txh2r= Txh2i= Txh3r= Txh3i= 0; /*tx precoder*/

  TxHsCnt= TxRet= 0; TxGo= (v34TxHsStatus)0;
  if (Calling) { CallSide= 1;
    TxHsSeg= v34_TxcOne; CrrFreq= 1200;
  }else { CallSide= 0;
    TxHsSeg= v34_TxaOne; CrrFreq= 2400;
  }/*if*/
  vxx_tx_Init(vxxTx,600,CrrFreq,0,0); /*guard tone will be enabled after 1-st bit*/
  vxx_tx_SetPowerNorm1(vxxTx,256,0);
  if (Calling) SetScrm(&TxScrm,UpperId,0, 5,Scrm24_NN); /*GPC*/
  else         SetScrm(&TxScrm,UpperId,0,18,Scrm24_NN); /*GPA*/
}/*v34_tx_Init*/
