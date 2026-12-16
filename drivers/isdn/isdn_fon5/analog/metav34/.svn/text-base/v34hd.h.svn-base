/************************************************/
/*                  MetaModem                   */
/*    Copyright 1998,1999 MetaSoft, Co. Ltd.    */
/*             All rights reserved              */
/*                                              */
/* File: v34hd.h                                */
/* Protocol: v34 half-duplex                    */
/* Author: Andrew Zinchenko                     */
/* Comment: v34 half-duplex                     */
/*        implementation  (handshaking)         */
/************************************************/



#ifndef __V34HD__
#define __V34HD__

#include "vxx_targ.h"
#include "vxx_type.h"
#include "vxx_tx.h"
#include "vxx_rx.h"
#include "v34_base.h"
#include "scram.h"
#include "v34_enc.h"
#include "v34_dec.h"
#include "scram.h"
#include "tracer.h"

#ifndef _NoPack_
#pragma pack(push,8)
#endif

typedef enum { /*v34h tx channel status*/
  v34h_TxEmpty,    /*00*/

  /***SOURCE***/
  v34h_TxsZero,    /*01*/
  /*Phase 2*/
  v34h_TxsOne,     /*02*/  v34h_TxsINFO0_1st, /*03*/
  v34h_TxsINFO0_n, /*04*/  v34h_TxsAB1,       /*05*/
  v34h_TxsNAB1,    /*06*/  v34h_TxsL1,        /*07*/
  v34h_TxsL2,      /*08*/  v34h_TxsAB2,       /*09*/
  /*Phase 3*/
  v34h_TxsS,       /*10*/  v34h_TxsNS,        /*11*/
  v34h_TxsPP,      /*12*/  v34h_TxsTRN,       /*13*/
  /*Control Channel Start-up, Resync, Restart and Retrain*/
  v34h_TxsAC,      /*14*/  v34h_TxsSh,        /*15*/
  v34h_TxsNSh,     /*16*/  v34h_TxsPPh,       /*17*/
  v34h_TxsALT,     /*18*/  v34h_TxsMPh,       /*19*/
  v34h_TxsE,       /*20*/
  /*Primary Channel Resync*/
  v34h_TxsSpcr,    /*21*/  v34h_TxsNSpcr,     /*22*/
  v34h_TxsPPpcr,   /*23*/  v34h_TxsB1,        /*24*/
  /*Data Modes*/
  v34h_TxsData,    /*25*/  v34h_TxsCChData,   /*26*/

  /***RECIPIENT***/
  v34h_TxrZero=30, /*30*/
  /*Phase 2*/
  v34h_TxrOne,     /*31*/  v34h_TxrINFO0_1st, /*32*/
  v34h_TxrINFO0_n, /*33*/  v34h_TxrAB1,       /*34*/
  v34h_TxrNAB1,    /*35*/  v34h_Txr670,       /*36*/
  v34h_TxrAB2,     /*37*/  v34h_TxrINFOh,     /*38*/
  /*Control Channel Start-up, Resync, Restart and Retrain*/
  v34h_TxrAC,      /*39*/  v34h_TxrSh,        /*40*/
  v34h_TxrNSh,     /*41*/  v34h_TxrPPh,       /*42*/
  v34h_TxrALT,     /*43*/  v34h_TxrMPh,       /*44*/
  v34h_TxrE,       /*45*/
  /*Data Modes*/
  v34h_TxrData,    /*46*/  v34h_TxrCChData    /*47*/

} v34hTxHsStatus;


typedef enum { /*v34h Rx state*/
  v34h_RxEmpty,      /*00*/

  /***SOURCE***/
  /*Phase 2*/
  v34h_RxsINFO0,     /*01*/  v34h_RxsAB1,     /*02*/
  v34h_RxsNAB1,      /*03*/  v34h_RxsAB2,     /*04*/
  v34h_RxsINFOh,     /*05*/
  /*Phase 3*/
  v34h_RxsPh3,       /*06*/
  /*Control Channel Start-up, Resync, Restart and Retrain*/
  v34h_RxsAC,        /*07*/  v34h_RxsShPPh,   /*08*/
  v34h_RxsSh,        /*09*/  v34h_RxsNSh,     /*10*/
  v34h_RxsPPh,       /*11*/  v34h_RxsXxPPh,   /*12*/
  v34h_RxsALT,       /*13*/  v34h_RxsMPh,     /*14*/
  v34h_RxsE,         /*15*/
  /*Data Modes*/
  v34h_RxsData,      /*16*/  v34h_RxsCChData, /*17*/

  /***RECIPIENT***/
  /*Phase 2*/
  v34h_RxrINFO0=20,  /*20*/  v34h_RxrAB1,     /*21*/
  v34h_RxrNAB1,      /*22*/  v34h_RxrL1,      /*23*/
  v34h_RxrL2,        /*24*/  v34h_RxrAB2,     /*25*/
  /*Phase 3*/
  v34h_RxrPh3,       /*26*/  v34h_RxrS,       /*27*/
  v34h_RxrNS,        /*28*/  v34h_RxrPP,      /*29*/
  v34h_RxrTRN,       /*30*/
  /*Control Channel Start-up, Resync, Restart and Retrain*/
  v34h_RxrAC,        /*31*/  v34h_RxrShPPh,   /*32*/
  v34h_RxrSh,        /*33*/  v34h_RxrNSh,     /*34*/
  v34h_RxrPPh,       /*35*/  v34h_RxrXxPPh,   /*36*/
  v34h_RxrALT,       /*37*/  v34h_RxrAltPPh,  /*38*/
  v34h_RxrMPh,       /*39*/  v34h_RxrE,       /*40*/
  /*Primary Channel Resync*/
  v34h_RxrPChResync, /*41*/  v34h_RxrSpcr,    /*42*/
  v34h_RxrNSpcr,     /*43*/  v34h_RxrPPpcr,   /*44*/
  v34h_RxrB1,        /*45*/
  /*Data Modes*/
  v34h_RxrData,      /*46*/  v34h_RxrCChData  /*47*/

} v34hRxHsStatus;


typedef enum { /*v34h Control Channel handshaking state (used only for Rx-machine)*/
  v34h_CChVoid,      /*00*/

  /*SOURCE*/
  v34h_CChsStartUp,  /*01*/  v34h_CChsRestart,  /*02*/
  v34h_CChsResync,   /*03*/

  /*RECIPIENT*/
  v34h_CChrStartUp,  /*04*/  v34h_CChrRestart,  /*05*/
  v34h_CChrResync,   /*06*/

  /*SOURCE & RECIPIENT (active/passive retrain) */
  v34h_CChRTrnAct,   /*07*/  v34h_CChRTrnPas    /*08*/

} v34hCChHsStatus;


typedef struct {
  int   _SourceSide;              /*source rather than recipient*/
  int   _CallSide;                /*calling rather than answering*/
  int   _TxtTraceChan;            /*tracer channel*/
  int   _FlagSet;                 /*set of binary variables*/
  int   _dBm;                     /*nominal power*/
  int   _dBm_Red;                 /*power reduction*/
  void *_UpperId;                 /*upper layer identifier*/

  /*transmitter*/
  VxxTxChan       _vxxTx;         /*vxx Tx descriptor*/
  InputStream_t   _User2Line;     /*user=>line bit stream*/
  InputStream_t   _User2CCh;      /*control channel input stream*/
  ScrmDescr       _TxScrm;        /*scrambler*/
  v34hTxHsStatus  _TxHsSeg;       /*Tx state*/
  int             _TxHsCnt;       /*Tx counter*/
  int             _TxHsCnt1;      /*Tx counter*/
  int             _TxCChBitRate;  /*Tx bit rate 1200/2400 bps*/
  int             _TxCChCarrFreq; /*Tx control channel carrier frequency*/
  int             _CChUserBitRate;/*bit rate wanted by user*/
  v34hTxHsStatus  _TxGo;          /*command to change Tx state*/
  int             _TRNSize;       /*TRN length in symbols*/
  int             _GuardTone;     /*guard tone frequency*/
  short          *_TxMPhBuffPnt;  /*pointer to TxMPhBuff*/
  int             _TxMPhSize;     /*number of points in TxMPhBuff*/
  int             _TxCp;          /*Tx point*/
  int             _TxDataSize;    /*number of data*/
  int             _TxDataInd;     /*index of data*/
  card32          _TxGoDelay;     /*synchronization delay (time stamp)*/
  card32          _SndRcvBalance; /*answer delay in  samples (40 mlsec if possible)*/
  v34_baud_rates  _TxBaudRate;    /*baud rate for transmitter*/
  int             _TxBaudSec;     /*baud rate as sym/sec*/
  int             _TxCarrierFreq; /*carrier in Hz*/
  int             _TxRxBaudDiffs; /*max baud difference*/
  v34_bit_rates   _TxBitRate;     /*bit rate for transmitter*/
  unsigned        _TxRateMask;    /*our rate mask*/
  unsigned        _TxUserRateMask;/*user defined*/
  unsigned        _TxUserBpsLimit;/*user defined upper limit*/
  int             _TxTrellis;     /*0-16,1-32,2-64 state*/
  unsigned        _Tx_Caps[6];    /*our ability to transmit*/
  card32          _TxBitBuf;      /*tx bit buffer*/
  unsigned        _TxBitLen;      /*number of bits in this buffer*/
  short           _TxMPhBuff[32]; /*MPh complex points buffer*/
  unsigned short  _TxFrame[128];  /*INFO/MP to be transmitted*/
  short           _Txh1r, _Txh1i; /*precoder coefficinet 1 for tx*/
  short           _Txh2r, _Txh2i; /*precoder coefficinet 2 for tx*/
  short           _Txh3r, _Txh3i; /*precoder coefficinet 3 for tx*/

  /*receiver*/
  VxxRxChan _vxxRx;               /*vxx Rx descriptor*/
  OutputStream_t  _Line2User;     /*line=>user bit stream*/
  OutputStream_t  _CCh2User;      /*control channel output stream*/
  ScrmDescr       _RxScrm;        /*descrambler*/
  v34hRxHsStatus  _RxHsSeg;       /*Rx state*/
  v34hCChHsStatus _CChHsSeg;      /*RxCCh state*/
  int             _RxHsCnt;       /*Rx counter*/
  int             _RxHsCnt2;      /*Rx counter*/
  int             _RxHsCnt3;      /*Rx counter*/
  int             _RxRaiseCnt;    /*Rx counter*/
  int             _RxCChCarrFreq; /*Rx control channel carrier frequency*/
  int             _RxCChBitRate;  /*Rx bit rate 1200/2400 bps*/
  int             _GoodEQ;        /*we have already trained EQ*/
  int             _GoodSymEQ;     /*we have already trained symbol rate EQ*/
  unsigned        _MyMeanErr;     /*highly smoothed error (smoothed _vxxRx->_MeanErr)*/
  int             _v34MeanAmpl;   /*current constellation mean amplitude*/
  int             _RxHsAmpl;      /*Rx amplitude estimation*/
  int             _RxGainEstim;   /*Rx gain estimation*/
  int             _RxCp;          /*Rx point*/
  v34_baud_rates  _RxBaudRate;    /*baud rate for receiver*/
  int             _RxBaudSec;     /*baud rate in sym/sec*/
  int             _RxCarrierFreq; /*carrier in Hz*/
  v34_bit_rates   _RxBitRate;     /*bit rate for receiver*/
  v34_bit_rates   _RxBitRateLimit;/*bit rate limit*/
  v34_bit_rates   _RxBestBitRate; /*best bit rate achieved in this connection*/
  v34_bit_rates   _UserBitRateLimit;/*user defined bit rate limit*/
  int             _Rx_b;          /*b-parameter (bits per mapping frame)*/
  unsigned        _RxRateMask;    /*received_in_MP&TxRateMask*/
  int             _RxTrellis;     /*0-16,1-32,2-64 state*/
  card32          _RxDpskSr;      /*phase estimation shift register*/
  card32          _RxDataSr;      /*received bit string*/
  int             _RxBitLen;      /*length of this string*/
  int             _RxDataInd;     /*index of data*/
  int             _RxDataSize;    /*number of data*/
  card32          _RxRTD600;      /*round-trip delay in 1/600 units*/
  card32          _RxRTD3600;     /*round-trip delay in 1/3600 units*/
  card32          _RxRTD8000;     /*round-trip delay in 1/8000 units*/
  card32          _RxRTD;         /*round-trip delay in Rx bauds*/
  unsigned        _Rx_Caps[6];    /*our ability to receive*/
  int32           _tsum;          /*cumulated timing error*/

  union {
    v34_encode_ctx _v34Ex;        /*v34 encoder descriptor*/
    v34_decode_ctx _v34Dx;        /*v34 decoder descriptor*/
  } _Ex;

  unsigned short  _RxFrame[156];  /*received INFO/MP*/
  int             _Rs_Re[32];     /*intermediate buffer*/
  int             _Rs_Im[32];     /*intermediate buffer*/
  int             _Bind, _Btrc[12]; /*timing recovery buffer*/
  short           _prcdr[6];      /*save precoder coefficients*/
  int             _EQ_FIR_size;   /*size of saved equalizer*/
  short           _EQ_FIR_Re[128];/*saved eqalizer*/
  short           _EQ_FIR_Im[128];/*saved eqalizer*/
  int             _SEQ_FIR_size;  /*size of saved symbol rate equalizer*/
  short           _SEQ_FIR_Re[6]; /*saved symbol rate eqalizer*/
  short           _SEQ_FIR_Im[6]; /*saved symbol rate eqalizer*/

  ScrTraceData                    /*screen tracer data (if enabled)*/

} v34hDescr, *v34hChan;


void __fastcall v34hd_Reset(v34hChan v34Hx, void *UpperId,
                            VxxRxChan RxChan, VxxTxChan TxChan,
                            unsigned MaxBitsPerSecond, int cch_bit_rate,
                            int dBm, int TraceChan);
/*Fill v34h channel descriptor. Parameters:
    v34Hx   - channel
    UpperId - upper layer channel
    RxChan  - receiver channel
    TxChan  - transmitter channel
    MaxBitsPerSecond - primary channel maximum bit rate
    cch_bit_rate - control channel bit rate (0 - 1200, 1- 2400 bps)
    dBm      - nominal output power in dBm
    TraceChan - channel number (trace channel)

*/

void __fastcall v34hd_tx_Init(v34hChan v34Hx, int Calling, int Source);
/*Init transmitter to phase 2. Parameters:
    v34Hx   - channel
    Calling - calling/answering
    Source  - source/recipient
*/

void __fastcall v34hd_rx_Init(v34hChan v34Hx, int Calling, int Source, int RxAmplEstimation);
/*Init receiver to phase 2. Parameters:
    v34Hx   - channel
    Calling - calling/answering
    Source  - source/recipient
    RxAmplEstimation - estimation of power (amplitude) of received signal (from v8)
*/

int __fastcall v34hd_Modulate(v34hChan v34Hx, short *Data, int Size, int *Handled);
/*returns code in vxx_codes format*/

int __fastcall v34hd_Demodulate(v34hChan v34Hx, short *Data, int Size, int *Handled);
/*returns code in vxx_codes format*/

void __fastcall v34hd_SetUser2Line(v34hChan v34Hx, InputStream_t BitProc, int CntrlChan);
/*set bit stream to be transmitted (by control or primary channel)*/

void __fastcall v34hd_SetLine2User(v34hChan v34Hx, OutputStream_t BitProc, int CntrlChan);
/*set bit stream to be received by user (from control or primary channel)*/

void __fastcall v34hd_ConnectionInfo(v34hChan v34Hx, int *PrimBPS, int *CtrlBPS, int *RTD);
/*returns connection parameters, return:
    PrimBPS - primary channel speed in bits per second
    CtrlBPS - control channel speed in bits per second
    RTD     - round trip delay in milliseconds
*/




#ifndef _NoPack_
#pragma pack(pop)
#endif

#endif
