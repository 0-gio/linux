/************************************************/
/*                  MetaModem                   */
/*    Copyright 1997,1998 MetaSoft, Co. Ltd.    */
/*             All rights reserved              */
/*                                              */
/* File: Scram.c                                */
/* Protocol: v34, v90, v32, v32bis              */
/* Author: Vladimir Mints                       */
/* Comment:     scramblers, bit-oriented CRC    */
/*                                              */
/************************************************/

/*BM. 03-04.99. Scramblers/Descramblers modified in following manner:
  - scrambler reads Nbits of unscrambled data (using 32 bit intermediate buffer),
    then scrambles them and return to modulator;
  - scrambler uses ScrmXX_NN procedure rather then ScrmXX_32;
  - ResetScrmInputStream operations enables bit buffer clearing;
  - descrambler unscrambles Nbits bits received from demodulator then stores them
    into intermediate 32 bit buffer and passes to upper layer (by 16 bit);
    descrambler uses DscrmXX_NN procedure rather then DscrnXX_16;
  - descrambler may work in zero buffering mode - all data are passed to user
    without any delay, to do this descrambler (in this mode) send to used one
    finished bit straing rather then 16 bits;
  - ResetScrmInputStream operations enables bit buffer clearing;
 
  This is done to fit v90 requirement - stream of 8000Hz samples must be 
  strongly syncronized with bit stream. Now at data frame boundary we may
  correctly change stream (change stream procedure and reset stream).

  BM. 01.09.99. 8-bit scramblers/descramblesr were added (for half-duplex v34)

*/

#include "scram.h"


  /*scrambling/descrambling procedures for 24-bit scrambler (v32,v32bis,v34,v90)*/

card32 __fastcall Scrm24_01(Scrambler Sc, card32 Bits01) {
  if (Bits01) Bits01= 1u;
  Bits01=(Bits01^Sc->Sr^(Sc->Sr>>Sc->Sh));
  if (Bits01) Sc->Sr|=0x800000u; Sc->Sr>>= 1u;
  return Bits01&1u;
}/*Scrm24_01*/

card32 __fastcall Scrm24_02(Scrambler Sc, card32 Bits02) {
  Bits02= (Bits02^Sc->Sr^(Sc->Sr>>Sc->Sh))&3u;
  Sc->Sr= (Sc->Sr>>2u)|(Bits02<<21u);
  return Bits02;
}/*Scrm24_02*/

card32 __fastcall Scrm24_04(Scrambler Sc, card32 Bits04) {
  Bits04= (Bits04^Sc->Sr^(Sc->Sr>>Sc->Sh))&0xf;
  Sc->Sr= (Sc->Sr>>4u)|(Bits04<<19u);
  return Bits04;
}/*Scrm24_04*/

#if 0
card32 __fastcall Scrm24_32(Scrambler Sc, card32 Bits32) {
 card32 r,Bits04; unsigned s;
  r= 0u; s= 0u;
  do {
    Bits04= (Bits32^Sc->Sr^(Sc->Sr>>Sc->Sh))&0xf;
    Sc->Sr= (Sc->Sr>>4u)|(Bits04<<19u);
    r|= (Bits04<<s); Bits32>>= 4u; s+= 4;
  } while (s<32);
  return r;
}/*Scrm24_32*/
#endif

card32 __fastcall Scrm24_NN(Scrambler Sc, card32 bitN, int Nbits) {
 card32 r= 0u, bts; unsigned s= 0u;
  while (Nbits>=4) {
    bts= (bitN^Sc->Sr^(Sc->Sr>>Sc->Sh))&0xf;
    Sc->Sr= (Sc->Sr>>4u)|(bts<<19u);
    r|= (bts<<s); bitN>>= 4u; s+= 4; Nbits-= 4;
  }/*while*/
  while (Nbits>=2) {
    bts= (bitN^Sc->Sr^(Sc->Sr>>Sc->Sh))&3u;
    Sc->Sr= (Sc->Sr>>2u)|(bts<<21u);
    r|= (bts<<s); bitN>>= 2u; s+= 2; Nbits-= 2;
  }/*while*/
  while (Nbits> 0) {
    bts=((bitN^Sc->Sr^(Sc->Sr>>Sc->Sh))&1u);
    if (bts) Sc->Sr|=0x800000u;
    Sc->Sr>>= 1u; r|= (bts<<s); bitN>>= 1; s++; Nbits--;
  }/*while*/
  return r;
}/*Scrm24_NN*/

card32 __fastcall Dscrm24_01(Scrambler Sc, card32 Bits01) {
 /*polynomial = 1+x**(-18)+x**(-23)  or  1+x**(-5)+x**(-23) */
  if (Bits01) Sc->Sr|= 0x800000u;
  Bits01= (Bits01^Sc->Sr^(Sc->Sr>>Sc->Sh))&1u;
  Sc->Sr>>= 1u; return Bits01;
}/*Dscrm24_01*/

card32 __fastcall Dscrm24_02(Scrambler Sc, card32 Bits02) {
  Sc->Sr|= ((Bits02&3u)<<23u);
  Bits02= (Bits02^Sc->Sr^(Sc->Sr>>Sc->Sh))&3u;
  Sc->Sr>>= 2u; return Bits02;
}/*Dscrm24_02*/

card32 __fastcall Dscrm24_04(Scrambler Sc, card32 Bits04) {
  Sc->Sr|= ((Bits04&0xf)<<23u);
  Bits04= (Bits04^Sc->Sr^(Sc->Sr>>Sc->Sh))&0xfu;
  Sc->Sr>>= 4u; return Bits04;
}/*Dscrm24_04*/

#if 0
card32 __fastcall Dscrm24_16(Scrambler Sc, card32 Bits16) {
 card32 r= 0u, Bits04; unsigned s=0u;
  do {
    Sc->Sr|= ((Bits16&0xf)<<23u);
    Bits04= (Bits16^Sc->Sr^(Sc->Sr>>Sc->Sh))&0xfu;
    Sc->Sr>>= 4u;
    r|= (Bits04<<s); Bits16>>= 4u; s+= 4;
  } while (s<16);
  return r;
}/*Dscrm24_16*/
#endif

card32 __fastcall Dscrm24_NN(Scrambler Sc, card32 bitN, int Nbit) {
 card32 r=0u, bts; unsigned s=0u;
  while (Nbit>=4) {
    Sc->Sr|= ((bitN&0xf)<<23u);
    bts= (bitN^Sc->Sr^(Sc->Sr>>Sc->Sh))&0xfu;
    Sc->Sr>>= 4u;
    r|= (bts<<s); bitN>>= 4u; s+= 4; Nbit-= 4;
  }/*while*/
  while (Nbit>=2) {
    Sc->Sr|= ((bitN&3u)<<23u);
    bts= (bitN^Sc->Sr^(Sc->Sr>>Sc->Sh))&3u; Sc->Sr>>= 2u;
    r|= (bts<<s); bitN>>= 2u; s+= 2; Nbit-= 2;
  }/*while*/
  while (Nbit> 0) {
    if (bitN&1) Sc->Sr|= 0x800000u;
    bts= (bitN^Sc->Sr^(Sc->Sr>>Sc->Sh))&1u;
    Sc->Sr>>= 1u;
    r|= (bts<<s); bitN>>= 1u; s++; Nbit--;
  }/*while*/
  return r;
}/*Dscrm24_NN*/


   /*scrambling/descrambling procedures for 16-bit scrambler (v22,v22bis)*/

static card32 __inline scrm16_step(Scrambler Sc, card32 B01) {
  B01= (B01^Sc->Sr^(Sc->Sr>>3u)^Sc->Sh)&1u;
  Sc->Sh= 0u; Sc->Sr>>= 1u;
  if (B01) { Sc->Sr|= 65536u;
    if (++Sc->Scnt>=64) { Sc->Sh= 1u; Sc->Scnt= 0u; }
  }else Sc->Scnt= 0u;
  return B01;
}/*scrm16_step*/

card32 __fastcall Scrm16_NN(Scrambler Sc, card32 Bits, int NumOfBits) {
 card32 b, r=0u; unsigned s=0u;
  do {
    b= Bits&1u; Bits>>=1u; b= scrm16_step(Sc,b); r|= (b<<s); s++;
  } while (--NumOfBits>0);
  return r;
}/*Scrm16_NN*/

#if 0
card32 __fastcall Scrm16_32(Scrambler Sc, card32 Bits) {
 card32 b, r=0u; unsigned s=0u;
  do {
    b= Bits&1u; Bits>>=1u; b= scrm16_step(Sc,b); r|= (b<<s); s++;
  } while (s<32);
  return r;
}/*Scrm16_32*/
#endif

static card32 __inline dscrm16_step(Scrambler Sc, card32 B1) {
 card32 r;
  r= (B1^Sc->Sr^(Sc->Sr>>3)^Sc->Sh)&1u;
  Sc->Sh= 0u; Sc->Sr>>= 1u;
  if (B1) { Sc->Sr|= 65536u;
    if (++Sc->Scnt>=64) { Sc->Sh= 1; Sc->Scnt= 0u; }
  }else Sc->Scnt= 0u;
  return r;
}/*dscrm16_step*/

card32 __fastcall Dscrm16_NN(Scrambler Sc, card32 Bits, int NumOfBits) {
 card32 r= 0u, b; unsigned s= 0u;
  do {
    b= Bits&1u; Bits>>=1u; b= dscrm16_step(Sc,b); r|= (b<<s); s++;
  } while (--NumOfBits>0);
  return r;
}/*Dscrm16_NN*/

#if 0
card32 __fastcall Dscrm16_16(Scrambler Sc, card32 Bits) {
 card32 r=0u, b; unsigned s=0u;
  do {
    b= Bits&1u; Bits>>=1u; b= dscrm16_step(Sc,b); r|= (b<<s); s++;
  } while (s<16);
  return r;
}/*Dscrm16_16*/
#endif


   /*empty scrambling/descrambling procedures (v21,v23)*/

#if 0
card32 __fastcall Scrm00_32(Scrambler Sc, card32 Bits32) {
  Sc; return Bits32;
}/*Scrm00_32*/
#endif

card32 __fastcall Scrm00_NN(Scrambler Sc, card32 Bits, int NumOfBits) {
  Sc= Sc; NumOfBits= NumOfBits; return Bits;
}/*Scrm00_NN*/

#if 0
card32 __fastcall Dscrm00_16(Scrambler Sc, card32 Bits16) {
  Sc; return Bits16;
}/*Dscrm00_16*/
#endif

card32 __fastcall Dscrm00_NN(Scrambler Sc, card32 Bits, int NumOfBits) {
  Sc= Sc; NumOfBits= NumOfBits; return Bits;
}/*Dscrm00_NN*/




   /*** scrambling/descrambling operations ***/

void __fastcall ResetScrm(Scrambler Sc, card32 SrVal) {
  Sc->Sr= SrVal;
}/*ResetScrm24*/

void __fastcall SetScrm(Scrambler Sc, void *id, card32 SrVal, int ShVal, ScrmType ScrmProc) {
  Sc->Sr= SrVal; Sc->Sh= (unsigned)ShVal; Sc->Sb= 0u; Sc->Sl= 0; Sc->Id= id; Sc->Scnt= 0u;
  Sc->Szb= 0; Sc->Tl= 0; Sc->Scrm= ScrmProc;
}/*SetScrm24*/

void __fastcall SetScrmId(Scrambler Sc, void *id) {
  Sc->Id= id;
}/*SetScrmId*/

void __fastcall ResetScrmInputStream(Scrambler Sc) {
  Sc->Sl= 0; /*reset - clear input bit buffer*/
}/*ResetScrmInputStream*/

void __fastcall ResetScrmOutputStream(Scrambler Sc, int ZeroBufMode) {
  Sc->Sb= 0; Sc->Sl= 0; Sc->Szb= ZeroBufMode; /*reset - clear output bit buffer*/
}/*ResetScrmOutputStream*/

void __fastcall SetInpBitStream(Scrambler Sc, InputStream_t IS ) {
  Sc->Str.InpStr.GetBitString= IS;
  if (!Sc->Tl) Sc->Tl= 32; /*default trasfer length*/
  Sc->Szb= 0;
}/*SetInpBitStream*/

void __fastcall SetInpBitAux(Scrambler Sc, InputStream_t IS) {
  Sc->Str.InpStr.GetBitAux= IS;
}/*SetInpBitAux*/

void __fastcall SetOutBitStream(Scrambler Sc, OutputStream_t OS) {
  Sc->Str.OutStr.PutBitString= OS;
  if (!Sc->Tl) Sc->Tl= 16;/*default transfer length*/
}/*SetOutBitStream*/

void __fastcall SetOutBitAux(Scrambler Sc, OutputStream_t OS) {
  Sc->Str.OutStr.PutBitAux= OS;
}/*SetOutBitAux*/

void __fastcall SetInpBit8(Scrambler Sc, unsigned pat) {
  Sc->Tl= 8; /*transfer length*/
  Sc->fill_pattern= pat;
}/*SetInpBit8*/

void __fastcall SetOutBit8(Scrambler Sc) {
  Sc->Tl= 8; /*transfer length*/
}/*SetOutBit8*/

/*user=>line bit stream, 1<=Nbits<=32*/
card32 __fastcall GetNbits(Scrambler Sc, unsigned Nbits) {
 card32 r= 0u, sb= Sc->Sb; int sz= Sc->Szb;
 unsigned s= 0u, sl= Sc->Sl, tl= Sc->Tl, nbits= Nbits;

  if (nbits==0u) return 0u; /*v34/v90 empty request protection*/
  do {
    if (sl==0) { /*bit buffer is empty*/
      sl= tl;
      if (sz) {
        sb= Sc->fill_pattern; /*fill by pattern*/
      }else {
        sb= (*Sc->Str.InpStr.GetBitString)(Sc->Id); /*read el bits*/
        if ((tl==8u)&&(sb>0xff)) { /*end of data*/
#if 1
          sl= sb>>8u; if (sl>tl) sl= tl; /*sl= number of valuable bits*/
#else
          sl= 0u; /*discard all bits*/
#endif
          sz= 1; sb&= 0xff;
        }/*if*/
      }/*if*/
    }/*if*/
    if (sl>= nbits) { /*all requested bits are available*/
      if (s) r|= (sb&used_bits[nbits])<<s;
      else   r= sb&used_bits[nbits];
      sb>>= nbits; sl-= nbits; nbits= 0u;
    }else if (sl) { /*get available bits, rest will be added at next pass*/
      if (s) r|= (sb&used_bits[sl])<<s;
      else   r= sb&used_bits[sl];
      sb= 0u; nbits-= sl; s+= sl; sl= 0u;
    }/*if*/
  } while (nbits);
  Sc->Sb= sb; Sc->Sl= sl; Sc->Szb= sz;
  r= (*Sc->Scrm)(Sc,r,(int)Nbits); /*scramble*/
  return r;
}/*GetNbits*/

/*line=>user bit stream, 1<=Nbits<=32*/
void __fastcall PutNbits(Scrambler Sc, card32 bits, unsigned Nbits) {
 card32 sb= Sc->Sb; unsigned sl= Sc->Sl, tl= Sc->Tl; int sz= Sc->Szb;
  if (Nbits==0u) return; /*v34 empty request protection*/
  bits= (*Sc->Scrm)(Sc,bits,(int)Nbits); /*descramble*/
  do {
    if (sl>=tl) { /*bit buffer is full*/
      if (sz) sb|= ((card32)1u<<(card32)tl);
      (*Sc->Str.OutStr.PutBitString)(Sc->Id,sb); /*write tl bits*/
      sl= 0u; sb= 0u;
    }/*if*/
    if ((tl-sl)>=Nbits) { /*sb has enough room for all bits*/
      sb|= (bits&used_bits[Nbits])<<sl;
      sl+= Nbits; Nbits= 0u;
    }else { /*store only sl bits, rest will be stored at next pass*/
      sb|= (bits&used_bits[tl-sl])<<sl;
      bits>>= (tl-sl); Nbits-= (tl-sl); sl= tl;
    }/*if*/
  } while (Nbits);
  if ((sz)&&(sl)) {
    sb|= (card32)(1u<<sl);
    (*Sc->Str.OutStr.PutBitString)(Sc->Id,sb); /*write bit string*/
    sl= 0u; sb= 0u;
  }/*if*/
  Sc->Sb= sb; Sc->Sl= sl;
}/*PutNbits*/



