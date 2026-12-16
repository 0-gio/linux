/*---------------------------------------------------------------------------*\
 *    Modul:	  v8b1.c    V8 fuers faxen mit B1                            *
 *                          SampleTakt 8kHz fest                             *
 *                          PLL version mit define DO_PLL anschalten(h-file) *
 *                          B1 typischer Programmstil                        *
 *                          Tx: Call generiert maximal 32 samples            *
 *    Created    :  30.04.1998  by -mb-                                      *
 *    last Change:  01.01.1998  by -rd-                                      *
 *                                                                           *
 *    return werte: Rxv8 gibt next demodulator zurück, wenn fertig           *
 *                  Txv8 gibt next modulator zurück                          *
 *                  (defined in vxx_code.h wie bei Yuri)                     *
\*---------------------------------------------------------------------------*/
#if defined(__linux__)
#include <linux/string.h>
#else
#include <string.h>
#endif
/*--- #include <stdio.h> ---*/
#include "globals.h"
#include "fdebug.h"
#include "v8b1.h"
#include "avmvxx_code.h"
#include "modutil.h"
#include "pcm.h"

/*-------------------------------------------------------------------------*/
#define Tx_Int_Factor 8000 
#define Tx_Dc          300

#define Ps_0015_8000  8053064u
#define Ps_0980_8000  526133494u
#define Ps_1080_8000  579820585u
#define Ps_1180_8000  633507676u
#define Ps_1650_8000  885837005u
#define Ps_1750_8000  939524096u
#define Ps_1850_8000  993211187u

#define Ps_1750_2000  3758096384u
#define Ps_1080_2000  2319282340u

#define Ps_2100_8000  1127428915u
#define pow21  (unsigned) (1<<21)

/*Tx names redefinition*/
#define TxHsSeg      v->_TxHsSeg
#define TxHsCnt      v->_TxHsCnt
#define TxGo         v->_TxGo
#define TxRet        v->_TxRet
#define TxCaps       v->_TxCaps
#define TxDataSize   v->_TxDataSize
#define TxDataInd    v->_TxDataInd
#define TxDataBit    v->_TxDataBit
#define TxData       v->_TxData

/*Rx names redefinition*/
#define RxHsSeg      v->_RxHsSeg
#define RxHsCnt      v->_RxHsCnt
#define RxHsCnt2     v->_RxHsCnt2
#define RxHsCnt3     v->_RxHsCnt3
#define RxHsCnt4     v->_RxHsCnt4
#define RxAmpl       v->_RxAmpl
#define RxRet        v->_RxRet
#define fsk_data     v->_fsk_data
#define RxCaps       v->_RxCaps
#define RxDataSize   v->_RxDataSize
#define RxDataInd    v->_RxDataInd
#define RxData       v->_RxData
#define fsk_bit      v->_fsk_bit

static int ANSam_Modulate(rxtxV8 *v,int number) ;
static int SendRuhe(rxtxV8 *v,int number) ;
static int fsk_Modulate( rxtxV8 *v,  unsigned BitString);

#ifndef DO_PLL
/*--------------------------------------------------------  filter phasensplitter -----*/
/*--------------------------------------------------------  filter phasensplitter -----*/
static int BPcos1080[47] = {
    -5, -12, -9, 7, 28, 32, 10, -20, -33, -19, 0, -5, -31, -35, 20, 112, 155,
    74, -107, -260, -243, -39, 216, 331, 216, -39, -243, -260, -107, 74, 155,
    112, 20, -35, -31, -5, 0, -19, -33, -20, 10, 32, 28, 7, -9, -12, -5
};
static int BPsin1080[47] = {
    4, -2, -16, -24, -12, 15, 37, 32, 5, -16, -11, 5, -3, -49, -91, -62,
    56, 188, 211, 66, -165, -312, -245,   0, 245, 312, 165, -66, -211, -188, -56,
    62, 91, 49, 3, -5, 11, 16, -5, -32, -37, -15, 12, 24, 16, 2, -4 
};
static int BPcos1750[47] = {
    -7, -4, 15, 18, -17, -33, 7, 38, 6, -23, -6, -5, -26, 23,
    91, 0, -162, -77, 197, 189, -163, -290, 63, 331, 63, -290, 
    -163, 189, 197, -77, -162, 0, 91, 23, -26, -5, -6, -23, 6,
    38, 7, -33, -17, 18, 15, -4, -7 
};
static int BPsin1750[47] = {
    1, -11, -10, 18, 26, -13, -37, 0, 33, 9, -9, 5, -17, -56, 18, 128,
    32, -187, -131, 189, 245, -120, -320, 0, 320, 120, -245, -189, 131,
    187, -32, -128, -18, 56, 17, -5, 9, -9, -33, 0, 37, 13, -26, -18, 10, 11, -1
};
#endif

              /*** V8 TRANSMITTER ***/
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
/*code v8 octets sequence, returns number of octets*/
static int Caps2Octets(int Caps, unsigned *Octets) {
  /*first transmitted bit is LSB*/
  /*11 bits 10 info + mark*/
  Octets[0]= 0x7ffu; /*start*/
  Octets[1]= 0x7c0u; /*CM/JM sync*/
  Octets[2]= 0x782u; /*call function-transmit and receive data*/


Octets[2]= 0x742u; /*call function- receive fax*/

Octets[2]= 0x702u; /*call function- transmit fax*/
/* xxx mb   !!!!! faxerei !! */

  Octets[3]= 0x60au; /*modulation modes modn0 octet*/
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
  if (Caps&v8cap_LAPM) {
    Octets[6]= 0x654u; /*protocol category LAPM*/
    return 7;
  }/*if*/
  return 6;
}/*Caps2Octets*/

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void GoV8Tx(rxtxV8 *v, int TxGoVal, int TxRetVal) {
  TxGo= TxGoVal; TxRet= TxRetVal;
}/*GoV8Tx*/


/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static int SendRuhe(rxtxV8 *v,int number) {
 int n;
  /*nix*/
  n=0;
  do {
    v->buffer[n++] = 0;
  } while (--number>0);
  return n;
}/*vxx_ANSam_Modulate*/

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static int ANSam_Modulate(rxtxV8 *v,int number) {
 int v1,vv,n;
  /*sine wave*/
  n=0;
  do {
    if (++v->Tx_Di>=3600) { v->Tx_Di= 0; v->Tx_Carrier+= 0x80000000u; }
    v->Tx_Carrier+= Ps_2100_8000; v->Tx_Carrier2+= Ps_0015_8000;
    v1= int_sine[((v->Tx_Carrier+pow21)>>(unsigned)22)&0x3ff];
    vv= int_sine[((v->Tx_Carrier2+pow21)>>(unsigned)22)&0x3ff];
    vv= 16384+(vv>>2)-(vv>>5);
    v1= (v1*vv)>>15;
    v->buffer[n++] = (short)(v1>>4); /*----- amplitude etwa 1000 -----*/
  } while (--number>0);
  return n;
}/*vxx_ANSam_Modulate*/


/*--------------------------------------------------------------------------------*\
  Moduliert n bits Bitstring :
  Bit n+1 muss gesetzt sein, alle anderen 0 (Terminator Bit)
\*--------------------------------------------------------------------------------*/
static int fsk_Modulate( rxtxV8 *v,  unsigned BitString) { /*destination*/
 int n,v1;
 unsigned usi;
 unsigned Step1,Step2;

 if(v->Initiator) {
    Step2= Ps_1180_8000; /*0*/
    Step1= Ps_0980_8000; /*1*/
    }
 else {  
    Step2= Ps_1850_8000; /*0*/ 
    Step1= Ps_1650_8000; /*1*/      
    }

  n=0;  
  do {
    if (BitString&1u) usi= Step1; else usi= Step2;
    while (v->Tx_Ic < Tx_Int_Factor) {
      v->Tx_Carrier+= usi;
      v1= int_sine[((v->Tx_Carrier+pow21)>>22u)&0x3ff]>>1;
      v->Tx_Ic+= Tx_Dc;
      v->buffer[n++] = (short)(v1>>4);  
    }/*while*/
    v->Tx_Ic-= Tx_Int_Factor;
  } while ((BitString>>=1u)>1u);
  return n;
}

/*--------------------------------------------------------------------------------*\
 Rückgabe: next modulator, keine CD_ON events !
\*--------------------------------------------------------------------------------*/
int V8TxShorts(void *Myvars,short *buf,int *Filled) {
int ret,handled;
rxtxV8 *v = (rxtxV8 *)Myvars;

v->buffer = buf;
ret=handled=0;
    switch (TxHsSeg) {
      /***CALLING***/
    case v8_TxcZero: /*silence, waiting for the ANSam*/
      if (TxGo<0) { /*signal to escape v8 (ANS rather then ANSam)*/
        TRACE2("v8. TxcZero=>Automode %d\n",TxHsCnt);
        ret= TxRet;
      }else if (TxGo) { /*goto CM transmission*/
        TRACE2("v8. TxcZero=>TxcCM %d\n",TxHsCnt);
        TxHsSeg= v8_TxcCM; TxHsCnt= TxGo= TxDataInd= TxDataBit= 0;
        TxDataSize= Caps2Octets(TxCaps,TxData);
      }else { /*silence*/
        handled = SendRuhe(v,32);
      }/*if*/
      break;
    case v8_TxcCM: /*CM transmission, waiting for the JM*/
      handled= fsk_Modulate(v,0x2u|((TxData[TxDataInd]>>TxDataBit)&1u));
      if (++TxDataBit>=10) { /*end of octet*/ TxDataBit= 0u;
        if (++TxDataInd>=TxDataSize) { /*end of sequence*/ TxDataInd= 0; 
          if (TxGo) { /*goto CJ transmission*/
            TRACE2("v8. TxcCM=>TxcCJ %d\n",TxHsCnt);
            TxHsSeg= v8_TxcCJ; TxHsCnt= TxDataInd= TxGo= 0;
          }/*if*/
        }/*if*/
      }/*if*/
      break;
    case v8_TxcCJ: /*CJ*/
      handled= fsk_Modulate(v,0x2u|((0x600u>>TxDataBit)&1u));
      if (++TxDataBit>=10) { /*end of octet*/ TxDataBit= 0u;
        if (++TxDataInd>=4) { /*sent 4 times*/
          TRACE2("v8. TxcCJ=>Tx75mlsec %d\n",TxHsCnt);
          TxHsSeg= v8_Tx75mlsec; TxHsCnt= TxDataInd= TxGo= TxDataBit= 0;
        }/*if*/
      }/*if*/
      break;
    case v8_Tx75mlsec: /*75 mlsec of silence*/
      handled= SendRuhe(v,32);

      TxDataInd+= 4;
      if (TxDataInd>=75) {
        TRACE2("v8. Tx75mlsec=>other %d\n",TxHsCnt);
        ret= TxRet; /*end of v8 transmission*/
      }/*if*/

      break;
      /***ANSWERING***/
    case v8_TxaZero: /*500 mlsec of silence*/
      handled= SendRuhe(v,32);
      TxDataInd+= 4;
      if (TxDataInd>=500) {
        TRACE2("v8. TxaZero=>TxaANSam %d\n",TxHsCnt);
        TxHsSeg= v8_TxaANSam; TxHsCnt= TxDataInd= TxGo= TxDataBit= 0;
      }/*if*/
      break;
    case v8_TxaANSam: /*ANSam*/
      handled= ANSam_Modulate(v,32);
      TxDataInd+= 4;
      if (TxGo<0) { /*goto other standard*/
        TRACE2("v8. TxaANSam=>other %d\n",TxHsCnt);
        TxHsSeg= v8_Tx75mlsec; TxHsCnt= TxDataInd= TxDataBit= TxGo= 0;
      }else if (TxGo) { /*goto JM*/
        TRACE2("v8. TxaANSam=>TxaJM %d\n",TxHsCnt);
        TxHsSeg= v8_TxaJM; TxHsCnt= TxDataInd= TxDataBit= TxGo= 0;
        TxDataSize= Caps2Octets(TxCaps,TxData);
      }/*if*/
      break;
    case v8_TxaJM: /*JM transmission*/
      handled= fsk_Modulate(v,0x2u|((TxData[TxDataInd]>>TxDataBit)&1u));
      if (++TxDataBit>=10) { /*end of octet*/ TxDataBit= 0u;
        if (++TxDataInd>=TxDataSize) { /*end of sequence*/ TxDataInd= 0; 
          if (TxGo) { /*goto 75 mlsec of silence*/
            TRACE2("v8. TxaJM=>Tx75mlsec %d\n",TxHsCnt);
            TxHsSeg= v8_Tx75mlsec; TxHsCnt= TxGo= 0;
          }/*if*/
        }/*if*/
      }/*if*/
      break;
    }/*switch*/
*Filled = (short)handled;
return (ret&0xff); /* dont matter CD_ON etc --*/
}

/*--------------------------------------------------------------------------------*\
                               V8 RECEIVER 
decode v8 octets sequence
\*--------------------------------------------------------------------------------*/
static int Octets2Caps(unsigned  *Octets, int Number) {
 int Caps, i, v, vv, modn;
  /*MSB is first received bit (no start-stop included)*/
  i= 0; Caps= 0; modn= 0;
  while (i<Number) {
    v= Octets[i++];
    if ((v&0x8)==0) { /*category octet*/
      vv= v&0xf8; modn= 0;
      if       (vv==0x80) { /*call function*/
        if (v==0x83) Caps|= v8cap_data;
      }else if (vv==0xa0) { /*modulation modes*/
        if (v&2) Caps|= v8cap_v34_fdx;
        if (v&1) Caps|= v8cap_v34_hdx;
        modn= 1;
      }else if (vv==0x50) { /*protocol category*/
        if (v&0x54) Caps|= v8cap_LAPM;
      }else if (vv==0xb0) { /*GSTN access*/
        if (v&0x4) Caps|= v8cap_cell_call;
        if (v&0x2) Caps|= v8cap_cell_answ;
      }/*if*/
    }else if ((v&0x1c)==0x8) { /*extension octet*/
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

/*--------------------------------------------------------------------------------*\
receive octets, return code:           -1 - intermediate
                                        0 - CM/JM received
                                        1 - CJ received
At start: fsk_data= 0; RxHsCnt2= -2; RxHsCnt3= 0;
\*--------------------------------------------------------------------------------*/
static int CM_JM_rx(rxtxV8 *v) {
 unsigned Data;
  if (fsk_bit<0) return -1;
  /*if (TxtChanNum) fputc(fsk_bit+060,trcf2); else fputc(fsk_bit+060,trcf1);*/
  if (RxHsCnt2>0) RxHsCnt2++; /*bit count*/
  fsk_data= (fsk_data<<1u)|(unsigned)(fsk_bit&1); /*next received bit*/
  Data= fsk_data;
  if ((Data&0xffu)==0xffu) { /*8 ones - preambule*/
    RxHsCnt2= -1;
  }else if ((RxHsCnt2==-1)&&((Data&0x7ffu)==0x40fu)) { /*CM/JM sync*/
    if ((RxDataInd)&&(++RxCaps>=4)) return 0; /*CM/JM is received twice*/
    RxHsCnt2= 0; RxDataInd= 0;
/*  if ((Data&0x3ffffu)==0x3fc0fu) { */ /*8 ones + 6 zeros + 4 ones - preamble+synchro*/
/*    RxHsCnt2= 0; RxDataInd= 0; */
/*    if (++RxCaps>=4) return 0; */ /*CM / JM is received twice*/
  }else if (RxHsCnt2==0) { /*waiting for the start bit*/
    if ((Data&3u)==2u) RxHsCnt2= 1; /*stop,start combination*/
  }else if (RxHsCnt2>=10) { /*start+octet+stop*/
    /*prepare next bit receiving*/
    if (fsk_data&1u) RxHsCnt2= 0; else RxHsCnt2= 1;
    /*process octet*/
    Data= (Data>>1u)&0xff; /*octet*/
    if ((Data!=(unsigned)RxData[RxDataInd])||(Data==0u)||(Data==0xFFu)) {
      RxCaps= 0;
    }/*if*/
    RxData[RxDataInd++]= (unsigned short)Data;
    if (RxDataInd>=32) { RxDataInd= 0; RxCaps= 0; }
    if (RxDataInd>RxDataSize) RxDataSize= RxDataInd;
    /*CJ test*/
    if (Data) RxHsCnt3= 0; else if (++RxHsCnt3>=2) return 1;
  }/*if*/
  return -1;  
}/*CM_JM_rx*/

/*--------------------------------------------------------------------------------*\
             FSK demodulator acceptor, invoked 2000 times per second
 Rückgabe: next demodulator, keine CD_ON events !
\*--------------------------------------------------------------------------------*/
static int v8_Acceptor(rxtxV8 *v) {
 int am, ret;
  RxHsCnt++; ret= 0;
  switch (RxHsSeg) {
  case v8_RxcANSam: /*waiting for the ANSam*/
    /*100Hz grid: 0-600Hz, 1-1000Hz, 2-1800Hz, 3-2100Hz, 4-3000Hz*/
    /*5Hz grid: 0-5Hz, 1-15Hz, 2-25Hz*/
    if ((v->Amf > v->Ampl) && (v->Ampl > 100)) {
      /*RxHsCnt2 - ANS length in 1/1500 units*/
      /*RxHsCnt3 - ANSam length in 1/1500 units*/
      if (++RxHsCnt2>100) { 
        if(v->Ampl15 > v->Ampl) RxHsCnt3++;
        else RxHsCnt3 = 0;
      }/*if*/
      if (RxHsCnt2>=1800) { /*Te= 1sec*/ ret= vxx_event_CD_ON;
        if (RxHsCnt3>1200) { /*ANSam found*/
          TRACE2("v8. RxcANSam=>RxcJM %d\n",RxHsCnt);
          GoV8Tx(v,1,0); /*force Tx to transmit CM*/
          /*force Rx to receive JM*/
          RxHsSeg= v8_RxcJM;
          RxHsCnt= RxHsCnt3= 0; RxHsCnt2= -2; fsk_data= 0u;
          RxDataInd= RxDataSize= 0; RxCaps= 0;
        }else { /*ANS rather then ANSam*/
          TRACE1("v8. v8 not supported, go to automode handshaking\n");
          GoV8Tx(v,-1,v32_auto_mdm); ret|= v32_auto_dmd;
        }/*if*/
      }/*if*/
    }else {
      RxHsCnt2= 0;
      RxHsCnt3= 0;
    }/*if*/
    break;
  case v8_RxcJM: /*waiting for the JM*/
    if ((fsk_bit>=0)&&(CM_JM_rx(v)>=0)) { /*JM received*/
       RxAmpl= v->Ampl>>2; /*store signal amplitude*/
      RxHsSeg= v8_Rx75mlsec; RxHsCnt= RxHsCnt2= 0;
      RxCaps= Octets2Caps(RxData,RxDataSize);
      am= RxCaps&TxCaps; /*common capabilities*/
      fsk_data= 0x55555555u;
      TRACE3("v8. RxcJM=>Rx75. Caps,Common %x %x\n",RxCaps,am);
      if (am&v8cap_data) { /*some common capabilities*/
        if (am&v8cap_v34_fdx) { /*v34*/
          TRACE1("v8. v8 results in full-duplex v34\n");
          RxRet= v34_dmd; GoV8Tx(v,1,v34_mdm);
        }else if (am&v8cap_v32) { /*v32*/
          TRACE1("v8. v8 results in v32/v32bis\n");
          RxRet= v32_v8_dmd; GoV8Tx(v,1,v32_v8_mdm);
        }else if (am&v8cap_v22) { /*v22*/
          TRACE1("v8. v8 results in v22/v22bis\n");
          RxRet= v22_v8_dmd; GoV8Tx(v,1,v22_v8_mdm);
        }else if (am&v8cap_v23_fdx) { /*v23*/
          TRACE1("v8. v8 results in full-duplex v23\n");
          RxRet= v23_dmd; GoV8Tx(v,1,v23_mdm);
       }else if (am&v8cap_v21) { /*v21*/
          TRACE1("v8. v8 results in v21\n");
          RxRet= v21_dmd; GoV8Tx(v,1,v21_mdm);
               }/*if*/





/*----------- xxx mb für v34 faxen ------------*/        
      }else if (am&v8cap_v34_hdx) { /* v34 hdx fax */
          TRACE1("v8. v8 results in v34hdx\n");
          RxHsSeg= v8_RxaCJ; GoV8Tx(v,1,v34hdx_mdm); RxRet= v34hdx_dmd;





      }else { /*no another capabilities*/
        TRACE1("v8. no common standards available, cleardown\n");
        RxRet= (cleardown_dmd|vxx_event_CD_OFF|vxx_event_RTR_OFF|vxx_event_RTS_OFF);
        GoV8Tx(v,-1,cleardown_mdm);
      }/*if*/
    }/*if*/      
    break;
  case v8_RxaCM: /*waiting for the CM*/
    /*RxHsCnt2 - AA length in 1/2000 units*/
    if(v->Amf > v->Ampl) ++RxHsCnt4;
    if ((fsk_bit>=0)&&(CM_JM_rx(v)==0)) {
      /*CM received*/
      RxAmpl= v->Ampl>>2; /*store signal amplitude*/
      RxHsCnt= RxHsCnt2= 0;
      RxCaps= Octets2Caps(RxData,RxDataSize);
      am= RxCaps&TxCaps; /*common capabilities*/
      ret= vxx_event_CD_ON; fsk_data= 0x5555555u;
      TRACE3("v8. RxaCM=>RxaCJ. Caps,Common,v->Ampl %x %x\n",RxCaps,am);
      if (am&v8cap_data) { /*some common capabilities*/
        TxCaps= am;
        if (am&v8cap_v34_fdx) { /*v34*/
          /*force Tx to transmit JM, waiting for the CJ*/
          TRACE1("v8. v8 results in full-duplex v34\n");
          RxHsSeg= v8_RxaCJ; GoV8Tx(v,1,v34_mdm); RxRet= v34_dmd;
        }else if (am&v8cap_v32) { /*v32*/
          TRACE1("v8. v8 results in v32/v32bis\n");
          RxHsSeg= v8_RxaCJ; GoV8Tx(v,1,v32_v8_mdm); RxRet= v32_v8_dmd;
        }else if (am&v8cap_v22) { /*v22*/
          TRACE1("v8. v8 results in v22/v22bis\n");
          RxHsSeg= v8_RxaCJ; GoV8Tx(v,1,v22_v8_mdm); RxRet= v22_v8_dmd;
        }else if (am&v8cap_v23_fdx) { /*v23*/
          TRACE1("v8. v8 results in full-duplex v23\n");
          RxHsSeg= v8_RxaCJ; GoV8Tx(v,1,v23_mdm); RxRet= v23_dmd;
        }else if (am&v8cap_v21) { /*v21*/
          TRACE1("v8. v8 results in v21\n");
          RxHsSeg= v8_RxaCJ; GoV8Tx(v,1,v21_mdm); RxRet= v21_dmd;
        }/*if*/




        
/*----------- xxx mb für v34 faxen ------------*/        
      }else if (am&v8cap_v34_hdx) { /* v34 hdx fax */
          TRACE1("v8. v8 results in v34hdx\n");
          RxHsSeg= v8_RxaCJ; GoV8Tx(v,1,v34hdx_mdm); RxRet= v34hdx_dmd;


        
      }else { /*no another capabilities*/
        TRACE1("v8. no common standards available, cleardown\n");
        RxRet= (cleardown_dmd|vxx_event_CD_OFF|vxx_event_RTR_OFF|vxx_event_RTS_OFF);
        GoV8Tx(v,-1,cleardown_mdm);
        RxHsSeg= v8_Rx75mlsec; RxHsCnt= RxHsCnt2= 0;
      }/*if*/
    }else if ((TxHsSeg==v8_TxaANSam)&&(TxDataInd>4000)) {
      /*no CM detected*/
      if(RxHsCnt4>700)  { /*AA found*/
        TRACE2("v8. AA detected, go to v32/v32bis %d\n",RxHsCnt);
        GoV8Tx(v,-1,v32_mdm); ret|= v32_dmd;
      } else {            /*no AA or CM detected*/
        TRACE2("v8. No CM or AA detected, go to v22/v22bis %d\n",RxHsCnt);
        GoV8Tx(v,-1,v22_mdm); ret|= v22_dmd;
        /*RxHsSeg= v8_Rx75mlsec; RxHsCnt= 0;*/
        /*RxRet= (cleardown_dmd|vxx_event_CD_OFF|vxx_event_RTR_OFF|vxx_event_RTS_OFF);*/
        /*GoV8Tx(v8Cx,-1,cleardown_mdm);*/
      } /*if*/
    }/*if*/
    break;
  case v8_RxaCJ: /*waiting for the CJ or amplitude drop*/
//TRACE1(".");   
    if (fsk_bit>=0) {
      fsk_data= (fsk_data<<1u)|(unsigned)(fsk_bit&1);
      if (((fsk_data&0x1ffu)==1u)&&(++RxHsCnt2>1)) {
        TRACE2("v8. RxaCJ=>Rx75 (CJ received) %d\n",RxHsCnt);
        GoV8Tx(v,1,TxRet); RxHsSeg= v8_Rx75mlsec; RxHsCnt= RxHsCnt2= 0;
      }/*if*/
    }else if (v->Ampl<RxAmpl) {
      TRACE2("v8. RxaCJ=>Rx75 (ampl drop) %d\n",RxHsCnt);
      GoV8Tx(v,1,TxRet); RxHsSeg= v8_Rx75mlsec; RxHsCnt= RxHsCnt2= 0;
    }/*if*/
    break;
  case v8_Rx75mlsec:
    if (fsk_bit>=0) {
      fsk_data<<= 1u; 
      fsk_data= ((fsk_data&0xffffu)|(unsigned)(fsk_bit&1));
    }
    if (v->Ampl<=RxAmpl) ++RxHsCnt2; else RxHsCnt2= 0;

    if ((RxHsCnt2>30)||(fsk_data==0u)||(fsk_data==0xffffu)) {
      ret= RxRet; TRACE2("v8. end of v8 %x\n",fsk_data);
    }/*if*/
    break;
  }/*switch*/
  return (ret&0xff);
}/*v8_Acceptor*/

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void fskDemod(rxtxV8 *v) {
int rot;
#ifdef DO_PLL
/*-------------------------------------------- PLL version --------------*/
    if(v->PllOut > 0) rot = 1;
    else              rot = 0;
    v->PllOut = 0;
#else
/*--------------------------------- Passbandfilter version --------------*/
int i,Re,Re0,Im0,Im;
int ui,sv,cv;
Re0=Im0=0;
Re=Im=0;
    if(v->Initiator) {   
        for(i=0;i<47;i++) {
            Re0 += v->DecoderShiftRegister[i] * BPcos1750[i];    
            Im0 -= v->DecoderShiftRegister[i] * BPsin1750[i];   
            }
        v->RxCarrier+= Ps_1750_2000;
        }
    else{
        for(i=0;i<47;i++) {
            Re0 += v->DecoderShiftRegister[i] * BPcos1080[i];    
            Im0 -= v->DecoderShiftRegister[i] * BPsin1080[i];   
            }
        v->RxCarrier+= Ps_1080_2000;
        }
    Re0 >>= 11;    
    Im0 >>= 11;
    /*complex derotation*/
    ui= ((v->RxCarrier+pow21)>>22u);
    sv= int_sine[ui&1023]; cv= int_sine[(ui+256)&1023];
    Re= ((Re0*cv)+(Im0*sv))>>14; Im= ((Re0*sv)-(Im0*cv))>>14;

    rot = 0;
    if((Re*v->oldIm - Im*v->oldRe) > 0)    rot=1;
    v->oldRe = Re; v->oldIm = Im;
#endif
    /*---------------------------------------------------------------------------*/
    if(!rot &&  v->oldrot) {/*----- bitwechsel 1->0-----*/
        v->Cnt300 = 0;
        }
    v->oldrot=rot;
    v->Cnt300 += 3;
    if(v->Cnt300 >= 60) v->Cnt300 = 0;
    if(v->Cnt300 == 9 || v->Cnt300 == 30 || v->Cnt300 == 51 ) {
        v->_fsk_bit = !rot;    
        }
    else v->_fsk_bit = -1;
}

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
int V8Rx(void *Myvars,unsigned char *buf,int fifolen) {
int i,dat,x,Sample;
int ret=0;
rxtxV8 *v = (rxtxV8 *)Myvars;

for(i=0;i<fifolen;i++) {
    Sample = revPCMtab[0xff&buf[i]];
    dat = (int)(Sample - v->LastDat);
    v->LastDat = Sample;
    if(dat>0)  v->Ampl = ((15*v->Ampl)>>4) + dat;  /*----- diff Amplitude -----*/
    else       v->Ampl = ((15*v->Ampl)>>4) - dat; 
    
    /*---------------------------------------------------------- Tonedecoder -----------*/
    if(v->FreqDetect) {
        if(v->FreqDetect == 2100)     
            v->RxAmplf = dat + ((-141 * v->RxAmplfbuf[0] - 1004 * v->RxAmplfbuf[1])>>10);
        else if (v->FreqDetect == 1800) 
            v->RxAmplf = dat + ((320 * v->RxAmplfbuf[0] - 1004 * v->RxAmplfbuf[1])>>10);
        v->RxAmplfbuf[1] = v->RxAmplfbuf[0];    v->RxAmplfbuf[0] = v->RxAmplf;
        
        if(v->RxAmplf > 0)   v->Amf = ((15*v->Amf)>>4) + (v->RxAmplf>>4); 
        else                 v->Amf = ((15*v->Amf)>>4) - (v->RxAmplf>>4); 
        }


#ifdef DO_PLL
    /*---------------------------------------------------------- Pll version --------------*/
    if(v->Ampl > 10) x = (Sample * int_sine[((v->RxCarrier+pow21)>>(unsigned)22)&0x3ff])/v->Ampl;
    else x=0;
    v->PllFilt = ((901*v->PllFilt)>>10) + x;
    if(v->Initiator) {
        v->RxCarrier +=  Ps_1750_8000 ;
        }
    else {
        v->RxCarrier +=  Ps_1080_8000 ;
        }
    v->RxCarrier += ((unsigned)x*155000);    /* von 90000 bis 270000 OK*/
    v->PllOut += x;
#else    
    /*--------------------------------------------- Passbandfilter version --------------*/
    memcpy(&v->DecoderShiftRegister[0] ,&v->DecoderShiftRegister[1],46*sizeof(int));
    v->DecoderShiftRegister[46] = Sample;
#endif     
    /*--------------------------------------------------------- decimation /4 -----------*/
    if((i&3)==0) {
        /*---------------------------------------------------------- 15 Hz Ansam ??? -----*/
        if(v->FreqDetect==2100) {
            if(v->AnsAmCnt++ > 133) {
                if(v->AnsAm[0] < 0) v->AnsAm[0]  = -v->AnsAm[0];
                if(v->AnsAm[1] < 0) v->AnsAm[1]  = -v->AnsAm[1];
                if(v->AnsAm[1] < v->AnsAm[0]) v->Ampl15 = v->AnsAm[0] + (v->AnsAm[1]>>1);
                else                          v->Ampl15 = v->AnsAm[1] + (v->AnsAm[0]>>1);
                v->AnsAm[1] =  v->AnsAm[0] =0;
                v->AnsAmCnt = 0;
                }
            else {
                if(v->AnsAmCnt <= 66)   v->AnsAm[0] += v->Ampl>>4;
                else                    v->AnsAm[0] -= v->Ampl>>4;
                if((v->AnsAmCnt <= (66-33)) && (v->AnsAmCnt < (66+33)))
                            v->AnsAm[1] += v->Ampl>>4;
                else        v->AnsAm[1] -= v->Ampl>>4;
                }
          }
        fskDemod(v);
        ret = (v8_Acceptor(v) & 0xff);  /*--- dont matter CDON etc */
        if(ret) break; /*----------- rest vom block wegschmeissen -----*/
        }
    }
return ret;
}

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void V8Init(void *Myvars,int bKanal,int Initiator,int caps) {

    rxtxV8 *v = (rxtxV8 *)Myvars;

    memset (v,0,sizeof(rxtxV8));
  //  TRACE4("v8. V8init bKanal=%d Initiator = %d caps %x\n",bKanal,Initiator,caps);
    v->Initiator = Initiator;
    v->bKanal = bKanal;

//v->FIFO_SIZE = 128;

    TxCaps = caps;
    if(Initiator)TxHsSeg= v8_TxcZero; 
    else         TxHsSeg= v8_TxaZero; 

    RxHsCnt2= -2; 
    if(Initiator){ 
        RxHsSeg= v8_RxcANSam;
        v->FreqDetect = 2100;
        }
    else {
        RxHsSeg= v8_RxaCM;
        v->FreqDetect = 1800;
        }
}


	
