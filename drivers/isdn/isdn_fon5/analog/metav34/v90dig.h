/************************************************/
/*                  MetaModem                   */
/*       Copyright 1999 MetaSoft, Co. Ltd.      */
/*             All rights reserved              */
/*                                              */
/* File: v90dig.h                               */
/* Protocol: v90 digital                        */
/* Author: Andrew Zinchenko                     */
/* Comment: v90 digital transmitter             */
/*                                              */
/************************************************/

#ifndef __V90_ENCODER__
#define __V90_ENCODER__

#include "vxx_targ.h"
#include "scram.h"


#ifndef _NoPack_
#pragma pack(push,8)
#endif

/*DIL descriptor*/
typedef struct {
  unsigned  _N;       /*number of DIL segments (1...255)*/
  unsigned  _Lsp;     /*length of SP (1...128)*/
  unsigned  _Ltp;     /*length of TP (1...128)*/
  card16    _Lc[8];   /*8 lenghts of DIL segments for each G.711 code segments*/
  card8     _REF[8];  /*8 reference symbols for each G.711 code segments*/
  card16    _SP[8];   /*sign pattern*/
  card16    _TP[8];   /*tranning pattern*/
  card8     _TS[256]; /*traning symbols*/
  unsigned  _dilCnt1; /*counter*/
  unsigned  _dilCnt2; /*counter*/
  unsigned  _dilCnt3; /*counter*/
  card16    _dilCnt4; /*counter*/
  unsigned  _codeSeg; /*G.711 code segment*/
} DILDescr;

/*v90 encoder data storage union*/
typedef union {
  DILDescr  _dil;           /*DIL descriptor*/
  int64     _mMasks[6*7];   /*7 64-bit masks per each mapping moduli M form 6*/
} V90DigDSDescr;

typedef struct {
  int       _ChannelNumber; /*channel #*/
  Scrambler _scrm;          /*pointer to scrambler*/
  int       _iS;            /*number of spectral shaper input data bits*/
  int       _iSr;           /*spectral shaper' frames per one data frame*/
  int       _alaw;          /*1- a law, 0- u law*/
  const int16 *_ucode2lin;  /*pointer to ucode=>A(u)law_linear_scale convert table */
  int       _Uinfo;         /*Uinfo PCM codeword*/
  /* modulus encoder (ME) & mapper */
  int       _iK;            /*number of modulus encoder input bits per data frame*/
  int       _mModuli[6];    /*6 mapping modulus M*/
  int       _CnstllIndx[6]; /*6 constellation indexes*/
  unsigned char _Constellations[128*6]; /*6 constellation masks. MEout=>UCodes*/
  V90DigDSDescr _dtstrg;    /*data storage (DIL-descriptor or ME masks)*/
  int       _FlagSet;       /*set of binary flags*/
  /* constellation prameters copy*/
  int       _c_iK;          /*number of modulus encoder input bits per data frame*/
  int       _c_mModuli[6];  /*6 mapping modulus M*/
  int       _c_CnstllIndx[6]; /*6 constellation indexes*/
  unsigned char _c_Constellations[128*6]; /*6 constellation masks. MEout=>UCodes*/
  /* spectral shaper & differential encoder */
  int       _fcA1, _fcA2;   /*spectral shaper filter's coefficient*/
  int       _fcB1, _fcB2;   /*spectral shaper filter's coefficient*/
  card32    _bestWn;        /*best spectral shaping metric*/
  int32     _fX,_fY,_fV;    /*spectral shaper filter variables*/
  int32     _fx[4],_fy[4];  /*spectral shaper stack*/
  int32     _fv[4];         /*spectral shaper stack*/
  card32    _fw[4];         /*spectral shaper stack*/
  int       _LookAhead;     /*look ahead depth*/
  short     _mprUTrack[32]; /*mappers' results cycle track (ucode bytes)*/
  unsigned  _difTrack[16];  /*diff encoder results cycle track*/
  int       _pwS,_prS;      /*sign data read/write pointers*/
  int       _pwM,_prM;      /*maper data read/write pointers*/
  unsigned  _last_t;        /*last initial shaper sign bits*/
  int       _JCntr;         /*counter*/
  unsigned  _SRule;         /*the last sign inversion rule*/
  unsigned char const *_diffEncoder; /*pointer to diff encoder tables*/
} v90DigDescr, *v90DigChan;



/*modulate startup signals. (TRN1d,Jd,Jd')
   bits - input bit string (LSB - 1st in time)
   size - number of input bits
   diff_encoding - differential encoder is enabled
   Data - output ucode buffer, format: xxxxxxxs */
void __fastcall v90_StartupSignals(v90DigChan v90DigCx, card32 bits, int size,
                                   short *Data, unsigned diff_encoding);


/*generate one Sd or !Sd frame (6 u-bytes).
   Data - output ucode buffer, format: xxxxxxxs,
   Sd_not_nSd (1/0) => S / !S */
void __fastcall v90_fillSdFrame(v90DigChan v90DigCx, short *Data, int Sd_not_nSd);


/*generate 6 symbols of Rx/NRx
   Data - output ucode buffer
   RxFrameType: 0 - Ri
                1 - Rd or Rt
                2 - NRi
                3 - NRd or NRt
*/
void __fastcall v90_fillRxFrame(v90DigChan v90DigCx, short *Data, int RxFrameType);



/*generate DIL.
   Data: output ucode buffer, format: xxxxxxxs,
   size: desired number of output samples
   handled: resulting number of output samples
   terminate: DIL terminate request (wait for the end of the DIL segment
   return code: 1 - end of the DIL segment
                0 - otherwise*/
int __fastcall v90_GenerateDIL(v90DigChan v90DigCx, short *Data, int size,
                               int *Handled, int terminate);


/*decode Ja and set DIL parameters.
    size - size in 16-bit words;
    return 1 if N==0
          -1 if incorrect size
           0 otherwise*/
int  __fastcall v90_DecodeJa(v90DigChan v90DigCx, unsigned short *Ja_frames, int size);


/*decode CPt and set encoder parameters for train mode.
   size - size in 16-bit words;
   return -1 if incorrect size
           1 cleardown
           0 otherwise*/
int  __fastcall v90_SetTrainParameters(v90DigChan v90DigCx, unsigned short *CPt_frame,
                                       int size);

/*decode CP and set encoder parameters for data mode.
   size - size in 16-bit words;
   return -1 if incorrect size
           1 cleardown
           0 otherwise*/
int  __fastcall v90_SetDataParameters(v90DigChan v90DigCx, unsigned short *CP_frame,
                                      int size);

/*return number of bits per data frame*/
int __fastcall v90_BitsPerDataFrame(v90DigChan v90DigCx);

/*Set encoder parameters for rate renegotiations mode*/
void __fastcall v90_SetRateParameters(v90DigChan v90DigCx);


/*Encode one data frame (6 symbols)*/
void __fastcall v90_GetDataFrame(v90DigChan v90DigCx, short *Data);

/*Encoder init*/
void __fastcall v90_EncoderInit(v90DigChan v90DigCx,
                                int a_not_u_law, short uinfo,
                                Scrambler pSCRM, int TraceChan);

#ifndef _NoPack_
#pragma pack(pop)
#endif

#endif
