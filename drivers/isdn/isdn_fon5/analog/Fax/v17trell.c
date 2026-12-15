/*---------------------------------------------------------------------------*\
	       V17 spezifischer Teil des Trellisdecoders
\*---------------------------------------------------------------------------*/
#include <stdio.h>
#include "faxcapi.h"
#include "transmit.h"
#include "modkerne.h"
#include "fdebug.h"
#include "rxdebug.h"
#include "rxv17.h"

/*=====================================================================*\
		      DeScrambler
		      x^18 + x^23
\*=====================================================================*/
static int  V17DeScram144( unsigned long *descram, int sext ) {
int sextb;
unsigned long _DSCR;

    _DSCR    = *descram;
    sextb    = (int) (( sext ^ ( _DSCR >> 12 ) ^ ( _DSCR >> 17 )  ) & 0x3f );
    *descram = ( _DSCR << 6 ) | sext;
    return( sextb );
}

static int  V17DeScram120( unsigned long *descram, int sext ) {
int sextb;
unsigned long _DSCR;
    _DSCR    = *descram;
    sextb    = (int) (( sext ^ ( _DSCR >> 13 ) ^ ( _DSCR >> 18 )  ) & 0x1f );
    *descram = ( _DSCR << 5 ) | sext;
    return( sextb );
}


static int  V17DeScram96( unsigned long *descram, int sext ) {
int sextb;
unsigned long _DSCR;
    _DSCR    = *descram;
    sextb    = (int) (( sext ^ ( _DSCR >> 14 ) ^ ( _DSCR >> 19 )  ) & 0x0f );
    *descram = ( _DSCR << 4 ) | sext;
    return( sextb );
}

static int  V17DeScram72( unsigned long *descram, int sext ) {
int sextb;
unsigned long _DSCR;
    _DSCR    = *descram;
    sextb    = (int) (( sext ^ ( _DSCR >> 15 ) ^ ( _DSCR >> 20 )  ) & 0x07 );
    *descram = ( _DSCR << 3 ) | sext;
    return( sextb );
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void  V17InitTrellisDecoder( RXV17 *RxV ) {
    _TRELLIS *T;
    T = &RxV->TrellisVar;

    T->DY1 = 0; T->DY2 = 0;
    T->DY1p = 0; T->DY2p = 0;
    T->Q1 = 0; T->Q2=0;

    switch(RxV->BaudRate) {
	case _BAUD_T14400:
	    TrellisInit(&RxV->TrellisVar,12,(int * ) &V17Signr14400[0]);
	    break;
	case _BAUD_T12000:
	    TrellisInit(&RxV->TrellisVar,8,(int * )&V17Signr12000[0]);
	    break;
	case _BAUD_T9600:
	    TrellisInit(&RxV->TrellisVar,6,(int * )&V17Signr9600[0]);
	    break;
	case _BAUD_T7200:
	    TrellisInit(&RxV->TrellisVar,4,(int * )&V17Signr7200[0]);
	    break;
	default: TRACE1(" Wassn frn trellis init"); break;
	}

}

/*---------------------------------------------------------------------------*\
	    Trellis_Decoder  &	Differential Decoder

	    Input:  -	Yi, Yq fr Trellis-Dec
	    Output: -	SeptBit fr Convolution-Decoder

\*---------------------------------------------------------------------------*/
int  V17TrellisDecoder( RXV17 *RxV ) {
int SEPTB,SEXTB = 0;
_TRELLIS *T;
T=&RxV->TrellisVar;

#ifndef RD_B1
    /*------------------------------------ mit Trellis	(SkaleIQ = 1024) -----*/

    switch(RxV->BaudRate) {
	case _BAUD_T14400:
	    TrellisCompareDistQuer( RxV->Yi, RxV->Yq,
			RxV->DecX,   RxV->DecY,  RxV->Codenummer, T );
	    TrellisAccuDist(T);
	    SEPTB = TrellisGetSymbol(T);
	    SEXTB = TrellisUpdateReg(T,SEPTB>>1);
	    SEXTB = V17DeScram144( &RxV->ScramBuf, ((int)REVBYTE[ SEXTB ]>>2) );
	    break;
	case _BAUD_T12000:
	    TrellisCompareDist_8x8( RxV->Yi, RxV->Yq,
			RxV->DecX,   RxV->DecY,  RxV->Codenummer, T );
	    TrellisAccuDist(T);
	    SEPTB = TrellisGetSymbol(T);
	    SEXTB = TrellisUpdateReg(T,SEPTB>>1);
	    SEXTB = V17DeScram120( &RxV->ScramBuf, ((int)REVBYTE[ SEXTB ]>>3) );
	    break;
	case _BAUD_T9600:
	    TrellisCompareDistQuer( RxV->Yi/2l, RxV->Yq/2l,
			RxV->DecX,   RxV->DecY,  RxV->Codenummer, T );
	    TrellisAccuDist(T);
	    SEPTB = TrellisGetSymbol(T);
	    SEXTB = TrellisUpdateReg(T,SEPTB>>1);
	    SEXTB = V17DeScram96( &RxV->ScramBuf, ((int)REVBYTE[ SEXTB ]>>4) );
	    break;
	case _BAUD_T7200:
	    TrellisCompareDist_4x4( RxV->Yi/2l, RxV->Yq/2l,
			RxV->DecX,   RxV->DecY,  RxV->Codenummer, T );
	    TrellisAccuDist(T);
	    SEPTB = TrellisGetSymbol(T);
	    SEXTB = TrellisUpdateReg(T,SEPTB>>1);
	    SEXTB = V17DeScram72( &RxV->ScramBuf, ((int)REVBYTE[ SEXTB ]>>5) );
	    break;
	}
  return SEXTB;

#else
    /*---------------------------------------------- ohne Trellis  -----------*/
    SEPTB=RxV->Signr;
    SEXTB = TrellisUpdateReg(T,SEPTB>>1);

    /*------------------------------------------------------ Descrambler -----*/
    switch(RxV->BaudRate) {
	case _BAUD_T14400:
	    SEXTB = V17DeScram144( &RxV->ScramBuf, ((int)REVBYTE[ SEXTB ]>>2) );
	    break;
	case _BAUD_T12000:
	    SEXTB = V17DeScram120( &RxV->ScramBuf, ((int)REVBYTE[ SEXTB ]>>3) );
	    break;
	case _BAUD_T9600:
	    SEXTB = V17DeScram96( &RxV->ScramBuf, ((int)REVBYTE[ SEXTB ]>>4) );
	    break;
	case _BAUD_T7200:
	    SEXTB = V17DeScram72( &RxV->ScramBuf, ((int)REVBYTE[ SEXTB ]>>5) );
	    break;
	}
  return SEXTB;
#endif
}

