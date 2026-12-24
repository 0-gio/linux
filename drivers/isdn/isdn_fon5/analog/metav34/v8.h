/************************************************/
/*                  MetaModem                   */
/*    Copyright 1997,1998 MetaSoft, Co. Ltd.    */
/*             All rights reserved              */
/*                                              */
/* File: v8.h                                   */
/* Protocol: v8                                 */
/* Author: Vladimir Mints                       */
/* Corrected: Andrew Zinchenko                  */
/* Comment: v8 implementation                   */
/************************************************/

#ifndef __v8__
#define __v8__

#include "vxx_targ.h"
#include "vxx_type.h"
#include "vxx_tx.h"
#include "vxx_rx.h"


/*v8 capabilities*/
/*a) may be set in v8_Init to indicate local capabilities*/
/*b) may be received by v8 (remout capabilities indication)*/

   /*modulation modes*/
#define v8cap_v90       (card32)0x0000001 
#define v8cap_v34_fdx   (card32)0x0000002
#define v8cap_v34_hdx   (card32)0x0000004
#define v8cap_v32       (card32)0x0000008
#define v8cap_v22       (card32)0x0000010
#define v8cap_v17       (card32)0x0000020
#define v8cap_v29       (card32)0x0000040
#define v8cap_v27_ter   (card32)0x0000080
#define v8cap_v26_ter   (card32)0x0000100
#define v8cap_v26_bis   (card32)0x0000200
#define v8cap_v23_fdx   (card32)0x0000400
#define v8cap_v23_hdx   (card32)0x0000800
#define v8cap_v21       (card32)0x0001000
   /*call function*/
#define v8cap_data      (card32)0x0010000   /*data (V-Series modem)*/
#define v8cap_T30_t     (card32)0x0020000   /*call DCE wants T30 transmit*/
#define v8cap_T30_r     (card32)0x0040000   /*call DCE wants T30 receive*/
   /*protocol*/
#define v8cap_LAPM      (card32)0x0100000
   /*v90 avalability*/
#define v8cap_v90_d     (card32)0x1000000   /*v90 digital*/
#define v8cap_v90_a     (card32)0x2000000   /*v90 analogue*/
   /*PSTN access*/
#define v8cap_PSTN_d    (card32)0x4000000   /*digital network connection*/
#define v8cap_PSTN_cell (card32)0x8000000   /*cellular connection*/

/*Request Notes.
1. To request v90 either v8cap_v90_d or v8cap_v90_a must be set to 1.
   Other v90-related octets will be filled automatically (PSTN & modulation).

  Indication Notes.
1. Negotiated opertaion will be defined by modulation bit and call function bit.
   Other bits may be used to clarify some moments.
2. Negotiated v90 is indicated by v8cap_v90 modulation bit. If this bit is 1
   then PSTN bits show remout modem capabilities. If this bit is 0, v90 is not
   available.
*/

#ifndef _NoPack_
#pragma pack(push,8)
#endif

typedef enum { /*v8 tx channel status*/
  v8_TxcZero, v8_TxcCNG, v8_TxcCI, v8_TxcCM, v8_TxcCJ, /*calling*/
  v8_TxaZero, v8_TxaANSam, v8_TxaJM,                   /*answering*/
  v8_Tx75mlsec                                         /*common*/
} v8TxHsStatus;

typedef enum { /*v8 Rx state*/
  v8_RxcANSam, v8_RxcJM,  /*calling*/
  v8_RxaCM, v8_RxaCJ,     /*answering*/
  v8_Rx75mlsec
} v8RxHsStatus;


typedef struct {
  int _TxtTraceChan;/*tracer channel*/
  VxxTxChan _vxxTx; /*vxx Tx descriptor*/
  VxxRxChan _vxxRx; /*vxx Rx descriptor*/
  /*transmitter*/
  v8TxHsStatus _TxHsSeg; /*Tx state*/
  int _TxHsCnt;     /*Tx counter (in mlsec)*/
  int _TxGo;        /*command to change Tx state*/
  int _TxRet;       /*return code (in vxx_codes format) to set by receiver*/
  card32 _TxCaps;   /*mask of capabilities*/
  card32 _CI_bits;  /*CI pattern*/
  int _TxDataSize;  /*number of octets*/
  int _TxDataInd;   /*index of octet*/
  card16 _TxDataBit;/*bit in octet*/
  card16 _TxData[12];/*octets (CM or JM to be transmitted)*/
  /*receiver*/
  v8RxHsStatus _RxHsSeg; /*Rx state*/
  int _RxHsCnt;     /*Rx counter*/
  int _RxHsCnt2;    /*Rx counter*/
  int _RxHsCnt3;    /*Rx counter*/
  int _RxHsCnt4;    /*Rx counter*/
  int _RxAmpl;      /*Ampl meter*/
  int _RxRet;       /*return code (in vxx_codes format)*/
  card32 _fsk_data; /*received FSK bit string*/
  card32 _RxCaps;   /*mask of capabilities*/
  int _RxDataInd;   /*index*/
  int _RxDataSize;
  card16 _RxData[32]; /*octets*/
} v8Descr, *v8Chan;

void __fastcall v8_Init(v8Chan v8Cx, VxxRxChan RxChan, VxxTxChan TxChan,
             int Calling, card32 Capabilities, int TraceChan);
/*both Tx and Rx in v8 starts simultaneously
  Calling: 0 - answering
           1 - calling which starts T30 from the CNG
           2 - calling which starts T30 from the CI
  Capabilities: see v8 capabilities (set connection parameters to be negotiated)
*/

int __fastcall v8_Modulate(v8Chan v8Cx, short *Data, int Size, int *Handled);
/*returns code in vxx_codes format,
  v8Tx calling stops when
    a) after CJ followed by 75 mlsec pause transmission (v8 handshaking)
    b) ANS rather then ANSam (automode handshaking)
  v8Tx answering stops when
    a) after JM followed by 75 mlsec pause tranmission (v8 handshaking)
    b) no CM answer         (automode handshaking)
*/

int __fastcall v8_Demodulate(v8Chan v8Cx, short *Data, int Size, int *Handled);
/*returns code in vxx_codes format,
  v8Rx calling stops when
    a) JM is detected and decoded, next receiver will listen JM (v8 handshaking)
    b) ANS rather then ANSam, next receiver will listen ANS (automode handshaking)
  v8Rx answering stops when
    a) after CJ or 75 mlsec pause receiving (v8 handshaking)
    b) no CM answer         (automode handshaking)
*/

int __fastcall v8_GetRxAmpl(v8Chan v8Cx);
/*returns input signal level estimation*/

#ifndef _NoPack_
#pragma pack(pop)
#endif

#endif
