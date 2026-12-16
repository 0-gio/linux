/************************************************/
/*                  MetaModem                   */
/*    Copyright 1997,1998 MetaSoft, Co. Ltd.    */
/*             All rights reserved              */
/*                                              */
/* File: v8.c                                   */
/* Protocol: v8                                 */
/* Author: Vladimir Mints                       */
/* Corrected: Andrew Zinchenko                  */
/* Comment: v8 implementation                   */
/************************************************/

#include "v8.h"
#include "mtrace.h"
#include "vxx_code.h"

#define TxtChanNum v8Cx->_TxtTraceChan
#include "tracer.h"

/*Tx names redefinition*/
#define vxxTx        v8Cx->_vxxTx
#define vxxRx        v8Cx->_vxxRx
#define TxHsSeg      v8Cx->_TxHsSeg
#define TxHsCnt      v8Cx->_TxHsCnt
#define TxGo         v8Cx->_TxGo
#define TxRet        v8Cx->_TxRet
#define TxCaps       v8Cx->_TxCaps
#define CI_bits      v8Cx->_CI_bits
#define TxDataSize   v8Cx->_TxDataSize
#define TxDataInd    v8Cx->_TxDataInd
#define TxDataBit    v8Cx->_TxDataBit
#define TxData       v8Cx->_TxData
/*Rx names redefinition*/
#define RxHsSeg      v8Cx->_RxHsSeg
#define RxHsCnt      v8Cx->_RxHsCnt
#define RxHsCnt2     v8Cx->_RxHsCnt2
#define RxHsCnt3     v8Cx->_RxHsCnt3
#define RxHsCnt4     v8Cx->_RxHsCnt4
#define RxAmpl       v8Cx->_RxAmpl
#define RxRet        v8Cx->_RxRet
#define fsk_data     v8Cx->_fsk_data
#define RxCaps       v8Cx->_RxCaps
#define RxDataSize   v8Cx->_RxDataSize
#define RxDataInd    v8Cx->_RxDataInd
#define RxData       v8Cx->_RxData
/*DFT service names*/
#define dftpc        vxxRx->_dftc
#define Ampls        vxxRx->_dftc.value
#define Ampls5Hz     vxxRx->_dftc.value5Hz
/*FSK bit names*/
#define fsk_bit      vxxRx->_fsk_bit
/*average amplitude*/
#define MeanAmpl     vxxRx->_MeanErr


              /*** V8 TRANSMITTER ***/
#define Ps_8000_1100 (card32)590558003u

/*code v8 octets sequence, returns number of octets*/
static int __fastcall Caps2Octets(v8Chan v8Cx, card32 Caps, card16 *Octets) {
 int len= 6; /*min. number of octets*/
  /*first transmitted bit is LSB*/

  /*11 bits 10 info + mark*/
  Octets[0]= 0x7ffu; /*start*/
  Octets[1]= 0x7c0u; /*CM/JM sync*/

  /*call function category must be 1-st*/
  if (Caps&v8cap_data)  Octets[2]= 0x782u; /*V-Series modem*/
  if (Caps&v8cap_T30_t) Octets[2]= 0x702u; /*call DCE wants T30 tx*/
  if (Caps&v8cap_T30_r) Octets[2]= 0x742u; /*call DCE wants T30 rx*/

  /*modulation mode category*/
  Octets[3]= 0x60au; /*modulation modes modn0 octet*/
  if (Caps&v8cap_v90)     Octets[3]|= 0x40u;
  if (Caps&v8cap_v34_fdx) Octets[3]|= 0x80u;
  if (Caps&v8cap_v34_hdx) Octets[3]|= 0x100u;
  Octets[4]= 0x620u; /*modulation modes modn1 octet*/
  if (Caps&v8cap_v32) Octets[4]|= 0x2u;
  if (Caps&v8cap_v22) Octets[4]|= 0x4u;
  if (Caps&v8cap_v17) Octets[4]|= 0x8u;
  if (Caps&v8cap_v29) Octets[4]|= 0x80u;
  if (Caps&v8cap_v27_ter) Octets[4]|= 0x100u;
  Octets[5]= 0x620u; /*modulation modes modn2 octet*/
  if (Caps&v8cap_v26_ter) Octets[5]|= 0x2u;
  if (Caps&v8cap_v26_bis) Octets[5]|= 0x4u;
  if (Caps&v8cap_v23_fdx) Octets[5]|= 0x8u;
  if (Caps&v8cap_v23_hdx) Octets[5]|= 0x80u;
  if (Caps&v8cap_v21)     Octets[5]|= 0x100u;

  /*v90 category*/
  if (Caps&v8cap_v90) { /*v90 category*/
    if (Caps&v8cap_v90_d) Octets[len]= 0x68eu; /*pcm0 octet - v90/digital*/
    if (Caps&v8cap_v90_a) Octets[len]= 0x64eu; /*pcm0 octet - v90/analogue*/
    len++;
  }/*if*/

  /*PSTN access category*/
  if (Caps&(v8cap_PSTN_cell|v8cap_v90)) { /*PSTN must be sent*/
    Octets[len]= 0x61au;
    if (Caps&v8cap_PSTN_cell) { /*cellular connection*/
      if (TxHsSeg<=v8_TxcCJ) Octets[len]|= 0x40u; /*call DCE on cellular*/
      else                   Octets[len]|= 0x80u; /*answ DCE on cellular*/
    }
    if (Caps&v8cap_PSTN_d) Octets[len]|= 0x100u;  /*digital network connection*/ 
    len++; 
  }/*if*/

  /*protocol category*/
  if (Caps&v8cap_LAPM) {
    Octets[len++]= 0x654u; /*protocol category LAPM*/
  }/*if*/

  return len;
}/*Caps2Octets*/

static void __fastcall GoV8Tx(v8Chan v8Cx, int TxGoVal, int TxRetVal) {
  TxGo= TxGoVal; TxRet= TxRetVal;
}/*GoV8Tx*/

int __fastcall v8_Modulate(v8Chan v8Cx, short *Data, int Size, int *Handled) {
 int handled, ret;
  ret= 0; *Handled= 0;
  while (Size>0) { handled= 0;
    switch (TxHsSeg) {
      /***CALLING***/
    case v8_TxcZero: /*silence, waiting for the ANSam*/
      if (TxGo<0) { /*signal to escape v8 (ANS rather than ANSam)*/
        Mes1Num1D("v8. TxcZero=>Automode",TxHsCnt)
        ret= TxRet;
      }else if (TxGo) { /*goto CM transmission*/
        Mes1Num1D("v8. TxcZero=>TxcCM",TxHsCnt)
        TxHsSeg= v8_TxcCM; TxHsCnt= TxGo= TxDataInd= TxDataBit= 0;
        TxDataSize= Caps2Octets(v8Cx,TxCaps,TxData);
        vxx_tx_Init(vxxTx,300,1080,0,0); /*v21/low*/
      }else { /*silence*/
        handled= vxx_sine_Modulate(vxxTx,_MdmBlockSize,0u,Data,Size);
      }/*if*/
      break;
    case v8_TxcCNG: /*CNG pulses, waiting for the ANSam*/
      if (TxGo<0) { /*signal to escape v8 (ANS rathet than ANSam)*/
        Mes1("v8. TxcCNG=>T30 (no v8 support)")
        ret= TxRet;
      }else if (TxGo) { /*go to CM transmission*/
        Mes1Num1D("v8. TxcCNG=>TxcCM",TxHsCnt)
        TxHsSeg= v8_TxcCM; TxHsCnt= TxGo= TxDataInd= TxDataBit= 0;
        TxDataSize= Caps2Octets(v8Cx,TxCaps,TxData);
        vxx_tx_Init(vxxTx,300,1080,0,0); /*v21/low*/
      }else {
        if (TxDataSize) { /*CNG ON*/
          handled= vxx_sine_Modulate(vxxTx,_MdmBlockSize,Ps_8000_1100,Data,Size);
          if (TxHsCnt>600) { TxHsCnt= 0; TxDataSize= 0; vxxTx->_Tx_Carrier= 0u; }
        }else { /*CNG OFF*/
          handled= vxx_sine_Modulate(vxxTx,_MdmBlockSize,0u,Data,Size);
          if (TxHsCnt>1600) { TxHsCnt= 0; TxDataSize= 1; vxxTx->_Tx_Carrier= 0u; }
        }/*if*/
      }/*if*/
      break;
    case v8_TxcCI: /*CI pulses, waiting for the ANSam*/
      if (TxGo<0) { /*signal to escape v8 (ANS rathet than ANSam)*/
        Mes1("v8. TxcCI=>T30 (no v8 support)")
        ret= TxRet;
      }else if (TxGo) { /*go to CM transmission*/
        Mes1Num1D("v8. TxcCI=>TxcCM",TxHsCnt)
        TxHsSeg= v8_TxcCM; TxHsCnt= TxGo= TxDataInd= TxDataBit= 0;
        TxDataSize= Caps2Octets(v8Cx,TxCaps,TxData);
        vxx_tx_Init(vxxTx,300,1080,0,0); /*v21/low*/
      }else {
        if (TxDataSize) { /*CI ON*/
          handled= vxx_fsk_Modulate(vxxTx,0x2u|((CI_bits>>TxDataBit)&1u),Data,Size);
          if (++TxDataBit>=(card16)30) { /*end of CI-pattern*/
            TxDataBit= 0;
            if (++TxDataSize>5) { /*end of CI-signal*/
              TxHsCnt= 0; TxDataSize= 0; vxxTx->_Tx_Carrier= 0u;
            }/*if*/
          }/*if*/
        }else { /*CI OFF*/
          handled= vxx_sine_Modulate(vxxTx,_MdmBlockSize,0u,Data,Size);
          if (TxHsCnt>1000) {
            TxHsCnt= 0; TxDataBit= 1; vxxTx->_Tx_Carrier= 0u;
            vxx_tx_Init(vxxTx,300,1080,0,0); /*v21/low*/
            TxDataSize= Caps2Octets(v8Cx,TxCaps,TxData);
            CI_bits= (card32)0x3ffu; /*10 ones*/
            CI_bits|= ((card32)0x200u<<(card32)10u); /*CI sync*/
            CI_bits|= ((card32)(TxData[2]&0x3ffu)<<(card32)20u); /*call fumction octet*/
            TxDataSize= 1; TxDataBit= 0;
          }
        }/*if*/
      }/*if*/
      break;
    case v8_TxcCM: /*CM transmission, waiting for the JM*/
      handled= vxx_fsk_Modulate(vxxTx,0x2u|((TxData[TxDataInd]>>TxDataBit)&1u),Data,Size);
      if (++TxDataBit>=(card16)10) { /*end of octet*/ TxDataBit= 0;
        if (++TxDataInd>=TxDataSize) { /*end of sequence*/ TxDataInd= 0; 
          if (TxGo) { /*goto CJ transmission*/
            Mes1Num1D("v8. TxcCM=>TxcCJ",TxHsCnt)
            TxHsSeg= v8_TxcCJ; TxHsCnt= TxDataInd= TxGo= 0;
          }/*if*/
        }/*if*/
      }/*if*/
      break;
    case v8_TxcCJ: /*CJ*/
      handled= vxx_fsk_Modulate(vxxTx,0x2u|((0x600u>>TxDataBit)&1u),Data,Size);
      if (++TxDataBit>=(card16)10) { /*end of octet*/ TxDataBit= 0;
        if (++TxDataInd>=4) { /*sent 4 times*/
          Mes1Num1D("v8. TxcCJ=>Tx75mlsec",TxHsCnt)
          TxHsSeg= v8_Tx75mlsec; TxHsCnt= TxDataInd= TxGo= TxDataBit= 0;
        }/*if*/
      }/*if*/
      break;
    case v8_Tx75mlsec: /*75 mlsec of silence*/
      handled= vxx_sine_Modulate(vxxTx,_MdmBlockSize,0u,Data,Size);
      TxDataInd+= _MdmBlockMlsec;
      if (TxDataInd>=75) {
        Mes1Num1D("v8. Tx75mlsec=>other",TxHsCnt)
        ret= TxRet; /*end of v8 transmission*/
      }/*if*/
      break;
      /***ANSWERING***/
    case v8_TxaZero: /*500 mlsec of silence*/
      handled= vxx_sine_Modulate(vxxTx,_MdmBlockSize,0u,Data,Size);
      TxDataInd+= _MdmBlockMlsec;
      if (TxDataInd>=1000) {
        Mes1Num1D("v8. TxaZero=>TxaANSam",TxHsCnt)
        TxHsSeg= v8_TxaANSam; TxHsCnt= TxDataInd= TxGo= TxDataBit= 0;
      }/*if*/
      break;
    case v8_TxaANSam: /*ANSam*/
      handled= vxx_ANSam_Modulate(vxxTx,_MdmBlockSize,Data,Size);
      TxDataInd+= _MdmBlockMlsec;
      if (TxGo<0) { /*goto other standard*/
        Mes1Num1D("v8. TxaANSam=>other",TxHsCnt)
        TxHsSeg= v8_Tx75mlsec; TxHsCnt= TxDataInd= TxGo= TxDataBit= 0;
      }else if (TxGo) { /*goto JM*/
        Mes1Num1D("v8. TxaANSam=>TxaJM",TxHsCnt)
        TxHsSeg= v8_TxaJM; TxHsCnt= TxDataInd= TxGo= TxDataBit= 0;
        TxDataSize= Caps2Octets(v8Cx,TxCaps,TxData);
        vxx_tx_Init(vxxTx,300,1750,0,0); /*v21H*/
      }/*if*/
      break;
    case v8_TxaJM: /*JM transmission*/
      handled= vxx_fsk_Modulate(vxxTx,0x2u|((TxData[TxDataInd]>>TxDataBit)&1u),Data,Size);
      if (TxGo) { /*CJ received, goto 75 mlsec of silence*/
        Mes1Num1D("v8. TxaJM=>Tx75mlsec",TxHsCnt)
        TxHsSeg= v8_Tx75mlsec; TxHsCnt= TxGo= 0;
        TxDataBit= 0; TxDataInd= 0;
      }else if (++TxDataBit>=(card16)10) { TxDataBit= 0; /*end of octet*/
        if (++TxDataInd>=TxDataSize) TxDataInd= 0;  /*end of sequence*/
      }/*if*/
      break;
    }/*switch*/
    Data+= handled; Size-= handled; TxHsCnt+= (handled>>3);
    (*Handled)+= handled; handled= 0;
    if (ret) return ret;
  }/*while*/
  return 0;
}/*v8_Modulate*/
        

             /*** V8 RECEIVER ***/

/*decode v8 octets sequence*/
static card32 __fastcall Octets2Caps(v8Chan v8Cx, card16 *Octets, int Number) {
 card32 Caps; int i, v, vv, modn;
  /*MSB is first received bit (no start-stop included)*/
  i= 0; Caps= 0; modn= 0;
  while (i<Number) {
    v= (int)Octets[i++];
    if ((v&0x8)==0) { /*this is a category octet (extension bit is 0)*/
      vv= v&0xf8; modn= 0;
      if       (vv==0x80) { /*call function*/
        if (v==0x83) Caps|= v8cap_data;
        if (v==0x81) Caps|= v8cap_T30_t;
        if (v==0x85) Caps|= v8cap_T30_r;
      }else if (vv==0xa0) { /*modulation modes*/
        modn= 1; /*next extension will be modn1 octet*/
        if (v&0x4) Caps|= (v8cap_v34_fdx|v8cap_v90); /*v90 assumes v34*/
        if (v&0x2) Caps|= v8cap_v34_fdx;
        if (v&0x1) Caps|= v8cap_v34_hdx;
      }else if (vv==0x50) { /*protocol category*/
        if (v&0x54) Caps|= v8cap_LAPM;
      }else if (vv==0xb0) { /*GSTN access*/
        if (v&0x1) Caps|= v8cap_PSTN_d;
        if (RxHsSeg<=v8_RxcJM) { 
          /*we are call side, remout modem - answering side*/
          if (v&0x2) Caps|= v8cap_PSTN_cell;
        }else {
          /*we are answering side, remout modem - call side*/
          if (v&0x4) Caps|= v8cap_PSTN_cell;
        }/*if*/
      }else if (vv==0xe0) { /*v90 availability*/
        if (v&0x2) Caps|= (v8cap_v90_d|v8cap_v90);
        if (v&0x4) Caps|= (v8cap_v90_a|v8cap_v90);
      }/*if*/
    }else if ((v&0x1c)==0x8) { /*extension octet*/
      /*we are ready to process modulation category extension octets*/
      if (modn==1) { modn= 2;
        if (v&0x80) Caps|= v8cap_v32;
        if (v&0x40) Caps|= v8cap_v22;
        if (v&0x10) Caps|= v8cap_v17;
        if (v&0x02) Caps|= v8cap_v29;
        if (v&0x01) Caps|= v8cap_v27_ter;
      }else if (modn==2) { modn= 0;
        if (v&0x80) Caps|= v8cap_v26_ter;
        if (v&0x40) Caps|= v8cap_v26_bis;
        if (v&0x10) Caps|= v8cap_v23_fdx;
        if (v&0x02) Caps|= v8cap_v23_hdx;
        if (v&0x01) Caps|= v8cap_v21;
      }/*if*/
    }/*if*/
  }/*while*/

  return Caps;
}/*Octets2Caps*/

/*receive octets, return code:
  -1 - intermediate
   0 - CM/JM received
   1 - CJ received
   2 - CI received
   3 - flag received
  At start: fsk_data= 0; RxHsCnt2= -2; RxHsCnt3= 0;
*/
static int __fastcall CM_JM_rx(v8Chan v8Cx) {
 unsigned Data;
  if (fsk_bit<0) return -1;
  if (RxHsCnt2>0) RxHsCnt2++; /*bit count*/
  fsk_data= (fsk_data<<(card32)1u)|(card32)(fsk_bit&1); /*next received bit*/
  if ((fsk_data&(card32)0xffffffffu)==(card32)0x7e7e7e7eu) return 3;
  Data= (unsigned)fsk_data;
  if ((Data&0xffu)==0xffu) { /*8 ones - preambule*/
    RxHsCnt2= -1;
  }else if ((RxHsCnt2== -1)&&((Data&0x7ffu)==0x401u)) { /*CI received*/
    return 2;
  }else if ((RxHsCnt2== -1)&&((Data&0x7ffu)==0x40fu)) { /*CM/JM sync*/
    if ((RxDataInd)&&(++RxCaps>=3)) return 0; /*CM/JM is received twice*/
    RxHsCnt2= 0; RxDataInd= 0;
  }else if (RxHsCnt2==0) { /*waiting for the start bit*/
    if ((Data&3u)==2u) RxHsCnt2= 1; /*stop,start combination*/
  }else if (RxHsCnt2>=10) { /*start+octet+stop*/
    /*prepare next bit receiving*/
    if (fsk_data&1u) RxHsCnt2= 0; else RxHsCnt2= 1;
    /*process octet*/
    Data= (Data>>1u)&0xff; /*octet*/
    if ((Data!=(unsigned)RxData[RxDataInd])||(Data==0xFFu)) {
      RxCaps= 0;
    }/*if*/
    if (Data) RxData[RxDataInd++]= (card16)Data;
    if (RxDataInd>=32) { RxDataInd= 0; RxCaps= 0; }
    if (RxDataInd>RxDataSize) RxDataSize= RxDataInd;
    /*CJ test*/
    if (Data) RxHsCnt3= 0; else if (++RxHsCnt3>=2) return 1;
  }/*if*/
  return -1;  
}/*CM_JM_rx*/

/*FSK demodulator acceptor, invoked 1500 times per second*/
static int __fastcall v8_Acceptor(VxxRxChan RxChan) {
 v8Chan v8Cx;
 int32 *Am, *Am5, am, am5;
 card32 CmnCaps;
 int ret, r;

  v8Cx= (v8Chan)RxChan->_AcceptorChan; /*get v8 channel descriptor*/
  RxHsCnt++; ret= 0;
  switch (RxHsSeg) {
  case v8_RxcANSam: /*waiting for the ANSam*/
    /*100Hz grid: 0-600Hz, 1-1000Hz, 2-1800Hz, 3-2100Hz, 4-3000Hz*/
    /*5Hz grid: 0-5Hz, 1-15Hz, 2-25Hz*/
    Am= Ampls; Am5= Ampls5Hz; /*DFT rezults*/
    am= Am[3]>>2; /*2100Hz*/
    if ((am>100)&&(am>Am[0])&&(am>Am[1])&&(am>Am[2])&&(am>Am[4])) {
      /*RxHsCnt2 - ANS length in 1/1500 units*/
      /*RxHsCnt3 - ANSam length in 1/1500 units*/
      if (++RxHsCnt2>100) { am5= Am5[1]>>1;
        if ((am5>(am>>3))&&(am5>Am5[0])&&(am5>Am5[2])) RxHsCnt3++;
      }/*if*/
      if (RxHsCnt2>=1400) { /*Te= 1sec*/
        if (RxHsCnt3>700) { /*ANSam found*/
          Mes1Num1D("v8. RxcANSam=>RxcJM",RxHsCnt)
          ret|= (vxx_event_CD_ON|vxx_event_SIG0);
          GoV8Tx(v8Cx,1,0); /*force Tx to transmit CM*/
          /*force Rx to receive JM*/
          RxHsSeg= v8_RxcJM;
          RxHsCnt= RxHsCnt3= 0; RxHsCnt2= -2; fsk_data= 0u;
          RxDataInd= RxDataSize= 0; RxCaps= 0;
        }else { /*ANS rather then ANSam*/
          Mes2("v8. v8 not supported, go to automode handshaking")
          GoV8Tx(v8Cx,-1,v32_auto_mdm);
          ret|= v32_auto_dmd; ret|= vxx_event_CD_ON;
        }/*if*/
      }/*if*/
    }else {
      if (--RxHsCnt2<0) RxHsCnt2= 0;
    }/*if*/
    if (fsk_bit>=0) { /*try to found v21H modulated flags*/
      fsk_data= (fsk_data<<(card32)1u)|(card32)(fsk_bit&1); /*next received bit*/
      if ((fsk_data&(card32)0xffffffffu)==(card32)0x7e7e7e7eu) ret|= vxx_event_SIG1; /*flags*/
    }/*if*/
    break;
  case v8_RxcJM: /*waiting for the JM*/
    if (fsk_bit>=0) r= CM_JM_rx(v8Cx); else r= -1;
    if (r == 3) {
      ret|= vxx_event_SIG1; /*flags*/
    }else if (r==0) { /*JM received*/
      RxAmpl= (int)(MeanAmpl>>2u); /*store signal amplitude*/
      RxCaps= Octets2Caps(v8Cx,RxData,RxDataSize);
      if (RxCaps&(v8cap_v90_d|v8cap_v90_a)) RxCaps|= v8cap_v90;
      RxHsSeg= v8_Rx75mlsec; RxHsCnt= RxHsCnt2= 0;
      CmnCaps= RxCaps&TxCaps; /*common capabilities*/
      fsk_data= 0x55555555u;
      Mes1Num2H("v8. RxcJM=>Rx75. Caps,Common:",RxCaps,CmnCaps)
      /*investigate common capibilities mask*/
      if ((CmnCaps&v8cap_data)==0) {
        /*call function FAX (T30)*/
        if (CmnCaps&v8cap_v34_hdx) { /*half-duplex v34*/
          Mes2("v8. v8 results in half-duplex v34")
          RxRet= v34h_dmd; GoV8Tx(v8Cx,1,v34h_mdm); CmnCaps= 0;
        }/*if*/
        if (CmnCaps&v8cap_v17) { /*FAX v17*/
          Mes2("v8. v8 results in v17")
          RxRet= v17_dmd; GoV8Tx(v8Cx,1,v17_mdm); CmnCaps= 0;
        }/*if*/
        if (CmnCaps&v8cap_v29) { /*FAX v29*/
          Mes2("v8. v8 results in v29")
          RxRet= v29_dmd; GoV8Tx(v8Cx,1,v29_mdm); CmnCaps= 0;
        }/*if*/
        if (CmnCaps&v8cap_v27_ter) { /*FAX v17*/
          Mes2("v8. v8 results in v27")
          RxRet= v27_dmd; GoV8Tx(v8Cx,1,v27_mdm); CmnCaps= 0;
        }/*if*/
      }else {
        /*call function == modem data exchange*/
        if (CmnCaps&v8cap_v90) { /*both sides have v90 capabilities, clarify*/
          /*1) check full symmetry*/
          if ((CmnCaps&v8cap_v90_d)&&(CmnCaps&v8cap_PSTN_d)&&(CmnCaps&v8cap_v90_a)) {
            /*both modems have full v90 functionality*/
            /*decision: remote modem - digital, our - analogue (see v90)*/
            Mes2("v8. v8 results in v90 (tx-a,rx-d)")
            RxCaps&= ~v8cap_v90_a; CmnCaps= 0;
            RxRet= v90d_dmd; GoV8Tx(v8Cx,1,v90a_mdm);
          }/*if*/
          /*2) check digital/analogue pair*/
          if ((CmnCaps)&&(TxCaps&v8cap_v90_d)&&(TxCaps&v8cap_PSTN_d)&&
                    (RxCaps&v8cap_v90_a)&&(!(RxCaps&v8cap_PSTN_d))) {
            /*decision: remote modem - analogue, our - digital*/
            Mes2("v8. v8 results in v90 (tx-d,rx-a)")
            RxCaps&= ~v8cap_v90_d; CmnCaps= 0;
            RxRet= v90a_dmd; GoV8Tx(v8Cx,1,v90d_mdm);
          }/*if*/
          if ((CmnCaps)&&(RxCaps&v8cap_v90_d)&&(RxCaps&v8cap_PSTN_d)&&
                    (TxCaps&v8cap_v90_a)&&(!(TxCaps&v8cap_PSTN_d))) {
            /*decision: remote modem - digital, our - analogue*/
            Mes2("v8. v8 results in v90 (tx-a,rx-d)")
            RxCaps&= ~v8cap_v90_a; CmnCaps= 0;
            RxRet= v90d_dmd; GoV8Tx(v8Cx,1,v90a_mdm);
          }/*if*/
        }/*if*/
        if (CmnCaps&v8cap_v34_fdx) { /*full-duplex v34*/
          Mes2("v8. v8 results in full-duplex v34")
          RxRet= v34_dmd; GoV8Tx(v8Cx,1,v34_mdm); CmnCaps= 0;
        }/*if*/
        if (CmnCaps&v8cap_v32) { /*v32*/
          Mes2("v8. v8 results in v32/v32bis")
          RxRet= v32_v8_dmd; GoV8Tx(v8Cx,1,v32_v8_mdm); CmnCaps= 0;
        }/*if*/
        if (CmnCaps&v8cap_v22) { /*v22*/
          Mes2("v8. v8 results in v22/v22bis")
          RxRet= v22_v8_dmd; GoV8Tx(v8Cx,1,v22_v8_mdm); CmnCaps= 0;
        }/*if*/
        if (CmnCaps&v8cap_v23_fdx) { /*v23*/
          Mes2("v8. v8 results in full-duplex v23")
          RxRet= v23_dmd; GoV8Tx(v8Cx,1,v23_mdm); CmnCaps= 0;
        }/*if*/
        if (CmnCaps&v8cap_v21) { /*v21*/
          Mes2("v8. v8 results in v21")
          RxRet= v21_dmd; GoV8Tx(v8Cx,1,v21_mdm); CmnCaps= 0;
        }/*if*/
        /*LAPM negotiated or disabled at v8 level*/
        if (TxCaps&RxCaps&v8cap_LAPM) RxRet|= vxx_event_LAPM;
      }/*if*/
      if (CmnCaps) {
        Mes2("v8. no common standards available, cleardown")
        RxRet= (cleardown_dmd|vxx_event_CD_OFF|vxx_event_RTR_OFF|vxx_event_RTS_OFF);
        GoV8Tx(v8Cx,-1,cleardown_mdm);
      }/*if*/
    }/*if*/
    break;
  case v8_RxaCM: /*waiting for the CM*/
    /*100Hz grid: 0-1100Hz, 1-1200Hz, 2-1800Hz, 3-3000Hz*/
    Am= Ampls; /*DFT rezults*/
    am= Am[2]>>2; /*1800Hz*/
    /*RxHsCnt2 - AA length in 1/1500 units*/
    if((am>100)&(am>Am[0])&(am>Am[1])&(am>Am[3])) ++RxHsCnt4;
    if (fsk_bit>=0) r= CM_JM_rx(v8Cx); else r= -1;
    if (r==2) {
      ret|= vxx_event_SIG0; /*CI*/
    }else if (r==0) {
      /*CM received*/
      RxAmpl= (int)(MeanAmpl>>2u); /*store signal amplitude*/
      RxHsCnt= RxHsCnt2= 0; RxHsSeg= v8_RxaCJ;
      RxCaps= Octets2Caps(v8Cx,RxData,RxDataSize);
      if (RxCaps&(v8cap_v90_d|v8cap_v90_a)) RxCaps|= v8cap_v90;
      CmnCaps= RxCaps&TxCaps; /*common capabilities*/
      /*force Tx to transmit JM, waiting for the CJ*/
      ret= vxx_event_CD_ON; fsk_data= 0x5555555u;
      Mes1Num2H("v8. RxaCM=>RxaCJ. Caps,Common:",RxCaps,CmnCaps)
      /*investigate common capibilities mask*/
      if ((CmnCaps&v8cap_data)==0) {
        /*call function = T30 FAX*/
        if (CmnCaps&v8cap_v34_hdx) { /*half_duplex v34*/
          Mes2("v8. v8 results in half-duplex v34")
          TxCaps= CmnCaps; CmnCaps= 0; GoV8Tx(v8Cx,1,v34h_mdm); RxRet= v34h_dmd;
        }/*if*/
        if (CmnCaps&v8cap_v17) { /*FAX v17*/
          Mes2("v8. v8 results in v17")
          TxCaps= CmnCaps; CmnCaps= 0; GoV8Tx(v8Cx,1,v17_mdm); RxRet= v17_dmd;
        }/*if*/
        if (CmnCaps&v8cap_v29) { /*FAX v29*/
          Mes2("v8. v8 results in v29")
          TxCaps= CmnCaps; CmnCaps= 0; GoV8Tx(v8Cx,1,v29_mdm); RxRet= v29_dmd;
        }/*if*/
        if (CmnCaps&v8cap_v27_ter) { /*FAX v27*/
          Mes2("v8. v8 results in v27")
          TxCaps= CmnCaps; CmnCaps= 0; GoV8Tx(v8Cx,1,v27_mdm); RxRet= v27_dmd;
        }/*if*/
      }else {
        /*call fuction = modem*/
        if (CmnCaps&v8cap_v90) { /*both sides have v90 capabilities, clarify*/
          /*1) check full symmetry*/
          if ((CmnCaps&v8cap_v90_d)&&(CmnCaps&v8cap_PSTN_d)&&(CmnCaps&v8cap_v90_a)) {
            /*both modems have full v90 funcionality*/
            /*decision: remote modem - analogue, our - digital (see v90)*/
            Mes2("v8. v8 results in v90 (tx-d,rx-a)")
            RxCaps&= ~v8cap_v90_d;
            TxCaps= (CmnCaps|v8cap_v90_d|v8cap_PSTN_d); CmnCaps= 0;
            RxRet= v90a_dmd; GoV8Tx(v8Cx,1,v90d_mdm);
          }/*if*/
          /*2) check digital/analogue pairs*/
          if ((CmnCaps)&&(RxCaps&v8cap_v90_d)&&(RxCaps&v8cap_PSTN_d)&&
                    (TxCaps&v8cap_v90_a)&&(!(TxCaps&v8cap_PSTN_d))) {
            /*decision: remote modem - digital, our - analogue*/
            Mes2("v8. v8 results in v90 (tx-a,rx-d)")
            RxCaps&= ~v8cap_v90_a;
            TxCaps= (CmnCaps|v8cap_v90_a); CmnCaps= 0;
            RxRet= v90d_dmd; GoV8Tx(v8Cx,1,v90a_mdm);
          }/*if*/
          if ((CmnCaps)&&(TxCaps&v8cap_v90_d)&&(TxCaps&v8cap_PSTN_d)&&
                    (RxCaps&v8cap_v90_a)&&(!(RxCaps&v8cap_PSTN_d))) {
            /*decision: remote modem - analogue, our - digital*/
            Mes2("v8. v8 results in v90 (tx-d,rx-a)")
            RxCaps&= ~v8cap_v90_d; CmnCaps= 0;
            RxRet= v90a_dmd; GoV8Tx(v8Cx,1,v90d_mdm);
          }/*if*/
        }/*if*/
        if (CmnCaps&v8cap_v34_fdx) { /*v34*/
          Mes2("v8. v8 results in full-duplex v34")
          TxCaps= CmnCaps; CmnCaps= 0; GoV8Tx(v8Cx,1,v34_mdm); RxRet= v34_dmd;
        }/*if*/
        if (CmnCaps&v8cap_v32) { /*v32*/
          Mes2("v8. v8 results in v32/v32bis")
          TxCaps= CmnCaps; CmnCaps= 0; GoV8Tx(v8Cx,1,v32_v8_mdm); RxRet= v32_v8_dmd;
        }/*if*/
        if (CmnCaps&v8cap_v22) { /*v22*/
          Mes2("v8. v8 results in v22/v22bis")
          TxCaps= CmnCaps; CmnCaps= 0; GoV8Tx(v8Cx,1,v22_v8_mdm); RxRet= v22_v8_dmd;
        }/*if*/
        if (CmnCaps&v8cap_v23_fdx) { /*v23*/
          Mes2("v8. v8 results in full-duplex v23")
          TxCaps= CmnCaps; CmnCaps= 0; GoV8Tx(v8Cx,1,v23_mdm); RxRet= v23_dmd;
        }/*if*/
        if (CmnCaps&v8cap_v21) { /*v21*/
          Mes2("v8. v8 results in v21")
          TxCaps= CmnCaps; CmnCaps= 0; GoV8Tx(v8Cx,1,v21_mdm); RxRet= v21_dmd;
        }/*if*/
        /*LAPM negotiated or disabled at v8 level*/
        if (TxCaps&RxCaps&v8cap_LAPM) RxRet|= vxx_event_LAPM;
      }/*if*/
      if (CmnCaps) { /*no another capabilities*/
        Mes2("v8. no common standards available, cleardown")
        RxRet= (cleardown_dmd|vxx_event_CD_OFF|vxx_event_RTR_OFF|vxx_event_RTS_OFF);
        TxCaps= 0;
        GoV8Tx(v8Cx,-1,cleardown_mdm);
        RxHsSeg= v8_Rx75mlsec; RxHsCnt= RxHsCnt2= 0;
      }/*if*/
    }else if ((TxHsSeg==v8_TxaANSam)&&(TxDataInd>5500)) {
      /*no CM detected*/
      if (RxHsCnt4>700)  { /*AA found*/
        Mes2Num1D("v8. AA detected, go to v32/v32bis",RxHsCnt)
        GoV8Tx(v8Cx,-1,v32_mdm); ret|= v32_dmd;
      }else { /*no AA or CM detected*/
        Mes2Num1D("v8. No CM or AA detected, go to v22/v22bis",RxHsCnt)
        GoV8Tx(v8Cx,-1,v22_mdm); ret|= v22_dmd;
      }/*if*/
    }/*if*/
    break;
  case v8_RxaCJ: /*waiting for the CJ or amplitude drop*/
    if (fsk_bit>=0) {
      fsk_data= (fsk_data<<1u)|(unsigned)(fsk_bit&1);
      if (((fsk_data&0x1ffu)==1u)&&(++RxHsCnt2>1)) {
        Mes1Num1D("v8. RxaCJ=>Rx75 (CJ received)",RxHsCnt)
        GoV8Tx(v8Cx,1,TxRet); RxHsSeg= v8_Rx75mlsec; RxHsCnt= RxHsCnt2= 0;
      }/*if*/
    }else if (MeanAmpl<(unsigned)RxAmpl) {
      Mes1Num1D("v8. RxaCJ=>Rx75 (ampl drop)",RxHsCnt)
      GoV8Tx(v8Cx,1,TxRet); RxHsSeg= v8_Rx75mlsec; RxHsCnt= RxHsCnt2= 0;
    }/*if*/
    break;
  case v8_Rx75mlsec:
    if (fsk_bit>=0) {
      fsk_data<<= 1u; 
      fsk_data= ((fsk_data&0xffffu)|(unsigned)(fsk_bit&1));
    }/*if*/
    if (MeanAmpl<=(unsigned)RxAmpl) ++RxHsCnt2; else RxHsCnt2= 0;
    if ((RxHsCnt2>30)||(fsk_data==0u)||(fsk_data==0xffffu)) {
      ret= RxRet; Mes1Num1H("v8. end of v8",fsk_data)
    }/*if*/
    break;
  }/*switch*/
  return ret;
}/*v8_Acceptor*/

int __fastcall v8_Demodulate(v8Chan v8Cx, short *Data, int Size, int *Handled) {
  return vxx_fsk_Demodulate(vxxRx,Data,Size,Handled);
}/*v8_Demodulate*/

         /*** V8 INIT ***/
void __fastcall v8_Init(v8Chan v8Cx, VxxRxChan RxChan, VxxTxChan TxChan,
             int Calling, card32 Capabilities, int TraceChan) {
  /*transmitter*/
  TxtChanNum= TraceChan; /*tracer channel*/
  mtbegin(2) mtstr("v8. Init. Calling,Capabilities,TraceChan:")
    mtdwordD(Calling) mtdwordH(Capabilities) mtdwordD(TraceChan)
  mtend
  vxxTx= TxChan; /*pointer to vxx transmitter*/
  TxHsCnt= TxGo= TxRet= 0; TxDataSize= TxDataInd= 0;

  /*v90 preprocessing*/
  TxCaps= Capabilities;
  if (TxCaps&(v8cap_v90_d|v8cap_v90_a)) TxCaps|= (v8cap_v90|v8cap_v34_fdx);
  if (TxCaps&v8cap_v90_d) TxCaps|= v8cap_PSTN_d;

  /*transmitter*/
  if (Calling) {
    TxHsSeg= v8_TxcZero;
    if (TxCaps&(v8cap_T30_t|v8cap_T30_r)) { /*T30*/
      TxHsCnt= 1000;
      if (Calling>1) TxHsSeg= v8_TxcCI; else TxHsSeg= v8_TxcCNG;
    }/*if*/
  }else {
    TxHsSeg= v8_TxaZero;
  }/*if*/
  vxx_tx_Init(vxxTx,300,1080,0,0); /*don't matter v21L or v21H*/

  /*receiver*/
  vxxRx= RxChan; /*pointer to vxx receiver*/
  RxHsCnt= RxHsCnt3= RxHsCnt4=0; RxHsCnt2= -2; RxRet= 0; fsk_data= 0u;
  RxDataSize= RxDataInd= 0;
  DftpcConstructor(&dftpc);
  if (Calling) { RxHsSeg= v8_RxcANSam;
    vxx_rx_Init(RxChan,300,1750,0,0); /*listen v21H*/
    /*DFT frequences set*/
    vxx_rx_NewEF(RxChan,vxx_EF_EnableDft|vxx_EF_EnableDft15,0);
    DftpcSetFreq100Hz(&dftpc, 6); /*0  600 Hz*/
    DftpcSetFreq100Hz(&dftpc,10); /*1 1000 Hz*/
    DftpcSetFreq100Hz(&dftpc,18); /*2 1800 Hz*/
    DftpcSetFreq100Hz(&dftpc,21); /*3 2100 Hz*/
    DftpcSetFreq100Hz(&dftpc,30); /*4 3000 Hz*/
    DftpcSetFreq5Hz(&dftpc, 2684355u); /*0  5 Hz*/
    DftpcSetFreq5Hz(&dftpc, 8053064u); /*1 15 Hz*/
    DftpcSetFreq5Hz(&dftpc,13421773u); /*2 25 Hz*/
  }else { RxHsSeg= v8_RxaCM;
    vxx_rx_Init(RxChan,300,1080,0,0); /*listen v21L*/
    /*DFT frequences set*/
    vxx_rx_NewEF(RxChan,vxx_EF_EnableDft,0);
    DftpcSetFreq100Hz(&dftpc,11);   /*0 1100 Hz*/
    DftpcSetFreq100Hz(&dftpc,12);   /*1 1200 Hz*/
    DftpcSetFreq100Hz(&dftpc,18);   /*2 1800 Hz*/
    DftpcSetFreq100Hz(&dftpc,30);   /*3 3000 Hz*/
  }/*if*/
  vxx_rx_SetAcceptor(RxChan,v8_Acceptor,(void*)v8Cx);

}/*v8_Init*/

int __fastcall v8_GetRxAmpl(v8Chan v8Cx) {
  return RxAmpl;
}/*v8_GetRxAmpl*/

