/************************************************/
/*                  MetaModem                   */
/*    Copyright 1997,1998 MetaSoft, Co. Ltd.    */
/*             All rights reserved              */
/*                                              */
/* File: Scram.h                                */
/* Protocol: v34, v90, v32bis                   */
/* Author: Vladimir Mints                       */
/* Comment: scramblers, bit-oriented CRC        */
/*                                              */
/************************************************/
#ifndef __scrm__
#define __scrm__

#include "vxx_targ.h"
#include "vxx_type.h"

#ifndef _NoPack_
#pragma pack(push,8)
#endif

   /*** bit-strings oriented interface (new) ***/

typedef card32 (__fastcall *InputStream_t)(void *UpCtx);
 /*32 bits to be transmitted*/

typedef void  (__fastcall *OutputStream_t)(void *UpCtx, card32 Bits);
/*16 bits to be received (to simplify HDLC deframing) - normal mode*/
/*bit string with trailing one - zero buffering mode*/

typedef struct tagScrmDescr *Scrambler;
typedef card32 (__fastcall *ScrmType)(Scrambler Sc, card32 Bits, int NumOfBits);
/*scrambler/descrambler unversal call*/

typedef struct tagScrmDescr {
  int       Szb;  /*put:zero buffering mode, get:source=pattern*/
  unsigned  Sl;   /*string buffer length*/
  unsigned  Tl;   /*transfer length (8/16/32)*/ 
  int       Scnt; /*counter*/
  unsigned  Sh;   /*polynomial*/
  void     *Id;   /*upper layer id*/
  card32    Sb;   /*string buffer*/
  card32    Sr;   /*shift register*/
  ScrmType  Scrm; /*current scrambling/descrambling procedure*/
  unsigned  fill_pattern; /*pattern to fill empty data*/
  union {
    struct {
      InputStream_t  GetBitString; /*procedure to get bits from user*/
      InputStream_t  GetBitAux;    /*procedure to get one bit from user*/
    } InpStr;
    struct {
      OutputStream_t PutBitString; /*procedure to put bits to user*/
      OutputStream_t PutBitAux;    /*procedure to put one to user*/
    } OutStr;
  } Str;  /*i/o bit stream*/
} ScrmDescr;

   /*** set of scrambling procedures ***/

/*scrambling procedures for 24-bit scrambler (v32,v32bis,v34,v90)*/
card32 __fastcall Scrm24_01(Scrambler Sc, card32 Bits01); /* 1 bit*/
card32 __fastcall Scrm24_02(Scrambler Sc, card32 Bits02); /* 2 bits*/
card32 __fastcall Scrm24_04(Scrambler Sc, card32 Bits04); /* 4 bits*/
/*card32 __fastcall Scrm24_32(Scrambler Sc, card32 Bits32); 32 bits*/
card32 __fastcall Scrm24_NN(Scrambler Sc, card32 Bits, int NumOfBits); /*N bits*/
/*scrambling procedures for 16-bit scrambler (v22,v22bis)*/
/*card32 __fastcall Scrm16_32(Scrambler Sc, card32 Bits32); 32 bits*/
card32 __fastcall Scrm16_NN(Scrambler Sc, card32 Bits, int NumOfBits); /*N bits*/
/*scrambling procedures for empty  scrambler (v21,v23)*/
/*card32 __fastcall Scrm00_32(Scrambler Sc, card32 Bits32);*/
card32 __fastcall Scrm00_NN(Scrambler Sc, card32 Bits, int NumOfBits); /*N bits*/

   /*** set of descrambling procedures ***/

/*descrambling procedures for 24-bit scrambler (v32,v32bis,v34,v90)*/
card32 __fastcall Dscrm24_01(Scrambler Sc, card32 Bits01); /* 1 bit*/
card32 __fastcall Dscrm24_02(Scrambler Sc, card32 Bits02); /* 2 bits*/
card32 __fastcall Dscrm24_04(Scrambler Sc, card32 Bits04); /* 4 bits*/
/*card32 __fastcall Dscrm24_16(Scrambler Sc, card32 Bits16); 16 bits*/
card32 __fastcall Dscrm24_NN(Scrambler Sc, card32 Bits, int NumOfBits); /*N bits*/
/*descrambling procedures for 16-bit scrambler (v22,v22bis*/
/*card32 __fastcall Dscrm16_16(Scrambler Sc, card32 Bits16); 16 bits*/
card32 __fastcall Dscrm16_NN(Scrambler Sc, card32 Bits, int NumOfBits); /*N bits*/
/*descrambling procedures for empty scrambler (v21,v23)*/
/*card32 __fastcall Dscrm00_16(Scrambler Sc, card32 Bits16);*/
card32 __fastcall Dscrm00_NN(Scrambler Sc, card32 Bits, int NumOfBits); /*N bits*/


    /*** scrambling/descrambling operations ***/

void __fastcall SetScrm(Scrambler Sc, void *Id, card32 SrVal, int ShVal, ScrmType ScrmProc);
/*init scrambler/descrambler*/

void __fastcall ResetScrm(Scrambler Sc, card32 SrVal); 
/*Sr= SrVal*/

void __fastcall SetScrmId(Scrambler Sc, void *Id);
/*set new scrambler Id*/

void __fastcall ResetScrmInputStream(Scrambler Sc);
/*reset internal bit buffer*/

void __fastcall ResetScrmOutputStream(Scrambler Sc, int ZeroBufMode);
/*reset internal bit buffer*/

void __fastcall SetInpBitStream(Scrambler Sc, InputStream_t InpStr);
/*set input stream*/

void __fastcall SetInpBitAux(Scrambler Sc, InputStream_t InpStr);
/*set auxiliary input stream*/

void __fastcall SetOutBitStream(Scrambler Sc, OutputStream_t OutStr);
/*set output stream*/

void __fastcall SetOutBitAux(Scrambler Sc, OutputStream_t OutStr);
/*set auxiliary stream*/

void __fastcall SetInpBit8(Scrambler Sc, unsigned pat);
/*set input stream into 8-bits mode and assigign gap pattern*/

void __fastcall SetOutBit8(Scrambler Sc);
/*set output stream into 8-bit mode*/

#define InpBitEnd(_Sc) (_Sc->Szb)
/*end of input bit *8-bits only)*/

#define GetStreamReturnCode(_Sc_) (_Sc_.Szb)


card32 __fastcall GetNbits(Scrambler Sc, unsigned Nbits);
/*used by modulators to get Nbits (<=32) scrambled data bits*/

#define GetAuxBit(_Sc_) (1u&(*_Sc_->Str.InpStr.GetBitAux)(_Sc_->Id))
/*used by modulators to get one data bit for auxiliary channel*/

void __fastcall PutNbits(Scrambler Sc, card32 bits, unsigned Nbits);
/*used by demodulators to put Nbits (<=32) received scrambled data bits to upper layer*/

#define PutAuxBit(_Sc_,_bs_) (*_Sc_->Str.OutStr.PutBitAux)(_Sc_->Id,(_bs_&1u))
/*used by demodulators to put one received auxuiliary channel bit to upper layer*/

#ifndef _NoPack_
#pragma pack(pop)
#endif

#endif
