/************************************************/
/*                  MetaModem                   */
/*    Copyright 1997,1998 MetaSoft, Co. Ltd.    */
/*             All rights reserved              */
/*                                              */
/* File: v3490.h                                */
/* Protocol: v34,v90                            */
/* Author: Vladimir Mints                       */
/* Comment: v34,v90 implementation (handshaking)*/
/************************************************/

/*1. To maintain compatibility all v90 interface types and procedures has same
     names as in 34
  2. Only digital side of the v90 is supported by this programm. All v90 analogue
     features are implemented to support v90 digital debugging.
*/

#ifndef __v3490__
#define __v3490__

#include "vxx_targ.h"
#include "vxx_type.h"
#include "vxx_tx.h"
#include "vxx_rx.h"
#include "v34_base.h"
#include "v34_enc.h"
#include "v34_dec.h"
#if (_v90d_)
#include "v90dig.h"
#endif
#include "ec.h"
#include "scram.h"
#include "tracer.h"

#ifndef _NoPack_
#pragma pack(push,8)
#endif

typedef enum { /*v34 tx channel status*/
  v34_TxEmpty,      /*00*/

  /***CALLING***/
  v34_TxcZero,      /*01*/
  /*Phase2*/
  v34_Txc75mlsec,   /*02*/  v34_TxcOne,     /*03*/
  v34_TxcINFO0_1st, /*04*/  v34_TxcINFO0_n, /*05*/
  v34_TxcB1,        /*06*/  v34_TxcNB1,     /*07*/
  v34_Txc670,       /*08*/  v34_TxcB2,      /*09*/
  v34_TxcNB2,       /*10*/  v34_TxcL1,      /*11*/
  v34_TxcL2,        /*12*/  v34_TxcINFO1,   /*13*/
  /*Phase3*/
  v34_TxcPh3,       /*14*/  v34_TxcPreS1,   /*15*/
  v34_TxcS1,        /*16*/  v34_TxcNS1,     /*17*/
  v34_TxcMD,        /*18*/  v34_TxcS2,      /*19*/
  v34_TxcNS2,       /*20*/  v34_TxcPP,      /*21*/
  v34_TxcTRN1,      /*22*/  v34_TxcJ,       /*23*/
  /*Rate renegotiations*/
  v34_TxcS4,        /*24*/  v34_TxcNS4,     /*25*/
  /*Phase4*/
  v34_TxcJj,        /*26*/  v34_TxcTRN2,    /*27*/
  v34_TxcMP,        /*28*/  v34_TxcMPp,     /*29*/
  v34_TxcE,         /*30*/  v34_TxcONES,    /*31*/
  v34_TxcData,      /*32*/

  /***ANSWERING***/
  v34_TxaZero=41,   /*41*/
  /*Phase2*/
  v34_Txa75mlsec,   /*42*/  v34_TxaOne,     /*43*/
  v34_TxaINFO0_1st, /*44*/  v34_TxaINFO0_n, /*45*/
  v34_TxaA1,        /*46*/  v34_TxaNA1,     /*47*/
  v34_TxaA2,        /*48*/  v34_TxaL1,      /*49*/
  v34_TxaL2,        /*50*/  v34_TxaA3,      /*51*/
  v34_TxaNA3,       /*52*/  v34_Txa670,     /*53*/
  v34_TxaA4,        /*54*/  v34_TxaINFO1,   /*55*/
  /*Phase3*/
  v34_TxaPh3,       /*56*/  v34_TxaPreS1,   /*57*/
  v34_TxaS1,        /*58*/  v34_TxaNS1,     /*59*/
  v34_TxaMD,        /*60*/  v34_TxaS2,      /*61*/
  v34_TxaNS2,       /*62*/  v34_TxaPP,      /*63*/
  v34_TxaTRN1,      /*64*/  v34_TxaJ,       /*65*/
  v34_TxaAfterJ,    /*66*/  v34_TxaGap1,    /*67*/
  /*Rate renegotiations*/
  v34_TxaS4,        /*68*/  v34_TxaNS4,     /*69*/
  /*Phase4*/
  v34_TxaS3,        /*70*/  v34_TxaNS3,     /*71*/
  v34_TxaTRN2,      /*72*/  v34_TxaMP,      /*73*/
  v34_TxaMPp,       /*74*/  v34_TxaE,       /*75*/
  v34_TxaONES,      /*76*/  v34_TxaData,    /*77*/


  /*v90 specific states*/
      /*digital side*/
  v90_TxdPh3,  /*pause*/
  v90_TxdSd,   /*Sd*/
  v90_TxdNSd,  /*NOT Sd*/
  v90_TxdTRN1d,/*TRN1d*/
  v90_TxdJd,   /*Jd*/
  v90_TxdJdd,  /*Jd'*/
  v90_TxdDIL,  /*DIL*/
  v90_TxdRi,   /*Ri*/
  v90_TxdNRi,  /*NRi*/
  v90_TxdRd,   /*Rd*/
  v90_TxdNRd,  /*NRd*/
  v90_TxdRt,   /*Rt*/
  v90_TxdNRt,  /*NRt*/
  v90_TxdTRN2d,/*TRN2d*/
  v90_TxdMP,   /*MP/MP'*/
  v90_TxdEd,   /*Ed*/
  v90_TxdSilence,/*silence*/
  v90_TxdB1d,  /*B1d*/
  v90_TxdData,
      /*analodue side (for debugging only)*/
  v90_TxaJa,     /*Ja*/
  v90_Txa5s,     /*pause*/
  v90_TxaS,      /*S*/
  v90_TxaNS,     /*NS*/
  v90_TxaSCR0,   /*SCR0*/
  v90_TxaS_CPt,  /*S before CPt*/
  v90_TxaNS_CPt, /*NS before CPt*/
  v90_TxaCPt,    /*CPt*/
  v90_TxaS_rate, /*S in rate*/
  v90_TxaNS_rate,/*NS in rate*/
  v90_TxaSCR,    /*SCR*/
  v90_TxaCP,     /*CP/CP'*/
  v90_TxaE,      /*E*/
  v90_TxaB1,     /*B1*/
  v90_TxaData    /*data transmission*/

} v34TxHsStatus;

typedef enum { /*v34 Rx state*/
  v34_RxEmpty,

  /***CALLING***/
  /*Phase2*/
  v34_RxcINFO0,     /*01*/  v34_RxcA1,      /*02*/
  v34_RxcNA1,       /*03*/  v34_RxcA2,      /*04*/
  v34_RxcL1,        /*05*/  v34_RxcL2,      /*06*/
  v34_RxcA3,        /*07*/  v34_RxcNA3,     /*08*/
  v34_RxcEchoWait,  /*09*/  v34_RxcEchoDelay,/*10*/
  v34_RxcA4,        /*11*/  v34_RxcINFO1,   /*12*/
  /*Phase 3*/
  v34_RxcPh3,       /*13*/  v34_RxcS1,      /*14*/
  v34_RxcNS1,       /*15*/  v34_RxcMD,      /*16*/
  v34_RxcS2,        /*17*/  v34_RxcNS2,     /*18*/
  v34_RxcPP,        /*19*/  v34_RxcTRN1,    /*20*/
  v34_RxcJ,         /*21*/  v34_RxcEcTrain, /*22*/
  /*Rate renegotiations*/
  v34_RxcPreS4,     /*23*/  v34_RxcS4,      /*24*/
  v34_RxcNS4,       /*25*/  v34_RxcGap1,    /*26*/
  /*Phase 4*/
  v34_RxcPreS3,     /*27*/  v34_RxcS3,      /*24*/
  v34_RxcNS3,       /*29*/  v34_RxcTRN2,    /*26*/
  v34_RxcMP,        /*31*/  v34_RxcMPp,     /*28*/
  v34_RxcE,         /*33*/  v34_RxcOnes,    /*30*/
  v34_RxcData,      /*35*/

  /***ANSWERING***/
  v34_RxaZero= 40,
  /*Phase 2*/
  v34_RxaINFO0,     /*41*/  v34_RxaB1,      /*42*/
  v34_RxaNB1,       /*43*/  v34_RxaEchoWait,/*44*/
  v34_RxaEchoDelay, /*45*/  v34_RxaB2Wait,  /*46*/
  v34_RxaB2,        /*47*/  v34_RxaNB2,     /*48*/
  v34_RxaL1,        /*49*/  v34_RxaL2,      /*50*/
  v34_RxaINFO1,     /*51*/  v34_RxaGap0,    /*52*/
  /*Phase 3*/
  v34_RxaEcTrain,   /*53*/  v34_RxaPreS1,   /*54*/
  v34_RxaS1,        /*55*/  v34_RxaNS1,     /*56*/
  v34_RxaMD,        /*57*/  v34_RxaS2,      /*58*/
  v34_RxaNS2,       /*59*/  v34_RxaPP,      /*60*/
  v34_RxaTRN1,      /*61*/  v34_RxaJ,       /*62*/
  /*Rate renegotiations*/
  v34_RxaPreS4,     /*63*/  v34_RxaS4,      /*64*/
  v34_RxaNS4,       /*65*/  v34_RxaGap2,    /*66*/
  /*Phase 4*/
  v34_RxaJj,        /*67*/  v34_RxaTRN2,    /*68*/
  v34_RxaMP,        /*69*/  v34_RxaMPp,     /*70*/
  v34_RxaE,         /*71*/  v34_RxaOnes,    /*72*/
  v34_RxaData,      /*73*/


  /*v90 digital specific states*/
  v90_RxdJa,       /*Ja*/
  v90_RxdPreS1,    /*pause*/
  v90_RxdS1,       /*S befrore SCR0/silence*/
  v90_RxdNS1,      /*NS befeore SCR0/silence*/
  v90_RxdSCR0,     /*SCR/silence*/
  v90_RxdS_CPt,    /*S before CPt*/
  v90_RxdNS_CPt,   /*NS before CPt*/
  v90_RxdCPt,      /*CPt*/
  v90_RxdPreS_rate,/*wait for S in rate*/
  v90_RxdS_rate,   /*S in rate*/
  v90_RxdNS_rate,  /*NS in rate*/
  v90_RxdSCR,      /*SCR*/
  v90_RxdSCR2,     /*SCR2*/
  v90_RxdCP,       /*CP*/
  v90_RxdE,        /*E*/
  v90_RxdB1,       /*B1*/
  v90_RxdData,

  /*v90 analogue specific states*/
  v90_RxaPreSd,    /*Sd detecion*/
  v90_RxaSd,       /*Sd*/
  v90_RxaNSd,      /*NSd*/
  v90_RxaTRN1d,    /*TRN1d*/
  v90_RxaJd,       /*Jd*/
  v90_RxaJdd,      /*Jd'*/
  v90_RxaDIL,      /*DIL*/
  v90_RxaRi,       /*Ri*/
  v90_RxaNRi,      /*NRi*/
  v90_RxaRd,       /*Rd*/
  v90_RxaNRd,      /*NRd*/
  v90_RxaRt,       /*Rt*/
  v90_RxaNRt,      /*NRt*/
  v90_RxaTRN2d,    /*TRN2d*/
  v90_RxaMP,       /*MP*/
  v90_RxaEd,       /*Ed*/
  v90_RxaB1d,      /*B1d*/
  v90_RxaData

} v34RxHsStatus;

typedef struct {
  int   _CallSide;       /*calling rather then answering*/
  int   _TxtTraceChan;   /*tracer channel*/
  int   _FlagSet;        /*set of binary variables*/
  int   _FlagSet2;       /*set of binary variables*/
  int   _dBm;            /*nominal power*/
  int   _dBm_Max2;       /*max power in 1/2 dBm*/
  int   _dBm_Red;        /*power reduction*/
  void *_UpperId;        /*upper layer identifier*/

  /*transmitter*/
  VxxTxChan _vxxTx;      /*vxx Tx descriptor*/
  EcChan    _EcCx;       /*echo canceller descriptor*/
  InputStream_t _User2Line; /*user=>line bit stream*/
  InputStream_t _User2Aux;  /*user=>line bit stream*/
  ScrmDescr     _TxScrm; /*scrambler*/
  v34TxHsStatus _TxHsSeg;/*Tx state*/
  int _TxHsCnt;          /*Tx counter*/
  int _TxCp;             /*Tx point*/
  int _TxDataSize;       /*number of data*/
  int _TxDataInd;        /*index of data*/
  v34TxHsStatus _TxGo;   /*command to change Tx state*/
  card32 _TxGoDelay;     /*synchronization delay (time stamp)*/
  card32 _SndRcvBalance; /*answer delay in  samples (40 mlsec if possible)*/
  card32 _TxEcMark;      /*mark for echo canceller, number of Tx sample*/
  int _TxRet;            /*return code (in vxx_codes format) to set by receiver*/
  v34_baud_rates _TxBaudRate; /*baud rate for transmitter*/
  card32 _MyTRN1size;    /*size of TRN1 in bauds*/
  int _TxBaudSec;        /*baud rate as sym/sec*/
  int _TxCarrierFreq;    /*carrier in Hz*/
  int _TxRxBaudDiffs;    /*max baud difference*/
  v34_bit_rates  _TxBitRate;/*bit rate for transmitter*/
  unsigned _TxRateMask;  /*our rate mask*/
  unsigned _TxUserBpsLimit; /*user defined upper limit*/
  int _TxTrellis;        /*0-16,1-32,2-64 state*/
  unsigned _Tx_Caps[6];  /*our ability to transmit*/
  unsigned _TxUserRateMask[6]; /*user defined*/
  card32   _TxBitBuf;    /*tx bit buffer*/
  unsigned _TxBitLen;    /*number of bits in this buffer*/
  unsigned short _TxFrame[128]; /*INFO/MP to be transmitted*/
  short _Txh1r, _Txh1i;  /*precoder coefficinet 1 for tx*/
  short _Txh2r, _Txh2i;  /*precoder coefficinet 2 for tx*/
  short _Txh3r, _Txh3i;  /*precoder coefficinet 3 for tx*/
  union {
    v34_encode_ctx _v34Ex; /*v34 encoder descriptor*/
#if (_v90d_)
    v90DigDescr    _v90Ex; /*v90 encoder descriptor*/
#endif
  } _Ex;

  /*receiver*/
  VxxRxChan _vxxRx;      /*vxx Rx descriptor*/
  OutputStream_t _Line2User; /*line=>user bit stream*/
  OutputStream_t _Aux2User;  /*line=>user bit stream*/
  ScrmDescr     _RxScrm; /*descrambler*/
  v34RxHsStatus _RxHsSeg;/*Rx state*/
  int _RxHsCnt;          /*Rx counter*/
  int _RxHsCnt2;         /*Rx counter*/
  int _RxHsCnt3;         /*Rx counter*/
  int _RxRaiseCnt;       /*Rx counter*/
  int _RxHsAmpl;         /*Rx amplitude estimation*/
  int _RxGainEstim;      /*Rx gain estimation*/
  int _RxCp;             /*Rx point*/
  int _RxRet;            /*return code (in vxx_codes format)*/
  v34_baud_rates _RxBaudRate; /*baud rate for receiver*/
  int _RxBaudSec;        /*baud rate in sym/sec*/
  int _RxCarrierFreq;    /*carrier in Hz*/
  v34_bit_rates _RxBitRate;       /*bit rate for receiver*/
  v34_bit_rates _RxBitRateLimit;  /*bit rate limit*/
  v34_bit_rates _RxBestBitRate;   /*best bit rate achieved in this connection*/
  v34_bit_rates _UserBitRateLimit;/*user defined bit rate limit*/
  int _Rx_b;             /*b-parameter (bits per mapping frame)*/
  unsigned _RxRateMask;  /*received_in_MP&TxRateMask*/
  int _RxTrellis;        /*0-16,1-32,2-64 state*/
  int _RxMdLength;       /*remote MD length in mlsec*/
  card32 _RxDpskSr;      /*phase estimation shift register*/
  card32 _RxDataSr;      /*received bit string*/
  card32 _RxBitLen;      /*length of this string*/
  int _RxDataInd;        /*index of data*/
  int _RxDataSize;       /*number of data*/
  card32 _RxGoDelay;     /*synchronization delay (time stamp)*/
  card32 _RxRTD600;      /*round-trip delay in 1/600 units*/
  card32 _RxRTD3600;     /*round-trip delay in 1/3600 units*/
  card32 _RxRTD8000;     /*round-trip delay in 1/8000 units*/
  card32 _RxRTD;         /*round-trip delay in Rx bauds*/
  card32 _RxEcMark;      /*mark for echo canceller, Rx sample number*/
  card32 _RxEchoDelay;   /*near echo delay in 8 kHz samples*/
  int _hsize;            /*size of equalizer/MP_decode_flag*/
  int _tsum;             /*cumulated timing error*/
  unsigned char _Uinfo;  /*Uinfo Ucode for v90*/
  unsigned _Rx_Caps[6];  /*our ability to receive*/
  int            _size_CP_MP;     /*last correct CP/MP frame size*/
  unsigned short _RxFrame[156];/*received INFO/MP*/
  unsigned short _last_CP_MP[104]; /*last correct CP/MP frame content*/
  int _Rs_Re[8], _Rs_Im[8]; /*intermediate buffers*/
  int _Bind, _Btrc[3];      /*timing recovery buffer*/
  v34_decode_ctx _v34Dx;    /*v34 decoder descriptor*/
  ScrTraceData              /*screen tracer data (if enabled)*/
} v34Descr, *v34Chan;

  /*ability coding:
     0x12345678
           ||||
           |||---- baud rate
           ||----- low/high carrier 0- baud rate unsupported
           ||                       1- low carrier
           ||                       2- high carrier
           |------ preemphasis filter
           ------- bit rate as n*2400 (0<=n<=12)
  */

void __fastcall v34_Reset(v34Chan v34Cx, void *UpperId,
                          VxxRxChan RxChan, VxxTxChan TxChan, EcChan EcDx,
                          unsigned MaxBitsPerSecond,
                          int dBm_Nominal, int dBm_Max,
                          int A_not_U_law,
                          int TraceChan);
/*Fill v34 channel descriptor. Parameters:
    v34Cx   - channel
    UpperId - upper layer channel
    RxChan  - receiver channel
    TxChan  - transmitter channel
    EcDx    - echo canceller channel
    dBm_Nominal - nominal output power in dBm
    dBm_Max - max possible output power in 1/2 dBm, used in v90
    A_not_U_law - code (A/u law), used in v90
    TraceChan - channel number (trace channel)
*/

void __fastcall v34_tx_Init(v34Chan v34Cx, int Calling, int Capabilities);
/*Init transmitter to phase 2. Parameters:
    v34Cx   - channel
    Calling - calling/answering
    Capabilities - bit0: v90 analogue, bit1: v90 digital, 00- means v34
*/

void __fastcall v34_rx_Init(v34Chan v34Cx, int Calling, int Capabilities, int RxAmplEstimation);
/*Init receiver to phase 2. Parameters:
    v34Cx   - channel
    Calling - calling/answering
    Capabilities - bit0: v90 digital, bit1: v90 analogue, 00 - means v34
    RxAmplEstimation - estimation of power (amplitude) of received signal (from v8)
*/

int __fastcall v34_Modulate(v34Chan v34Cx, short *Data, int Size, int *Handled);
/*returns code in vxx_codes format*/

int __fastcall v34_Demodulate(v34Chan v34Cx, short *Data, int Size, int *Handled);
/*returns code in vxx_codes format*/

void __fastcall v34_SetUser2Line(v34Chan v34Cx, InputStream_t BitProc);
/*set bit stream to be transmitted*/

void __fastcall v34_SetUser2Aux(v34Chan v34Cx, InputStream_t BitProc);
/*set auxiliary channel bit stream to be transmitted
  calling of this procedure enables auxiliary channel*/

void __fastcall v34_SetLine2User(v34Chan v34Cx, OutputStream_t BitProc);
/*set bit stream to be received by user*/

void __fastcall v34_SetAux2User(v34Chan v34Cx, OutputStream_t BitProc);
/*set auxiliary channel bit stream to be received by user*/

void __fastcall v34_ConnectionInfo(v34Chan v34Cx, int *Tx_BPS, int *Rx_BPS, int *RTD, int *AuxChannel);
/*returns connection parameters, return:
    Tx_BPS - tx speed in bits per second
    Rx_BPS - rx speed in bits per second
    RTD    - round trip delay estimation in milliseconds
    AuxChannel - if !=0 then auxiliary channel is available
*/

void __fastcall v34_ForceClearDown(v34Chan v34Cx);
/*initiate cleardown procedure*/

#ifndef _NoPack_
#pragma pack(pop)
#endif

#endif
