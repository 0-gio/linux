/*---------------------------------------------------------------------------*\
	       V32 spezifischer Teil des Trellisdecoders
\*---------------------------------------------------------------------------*/
#include <string.h>
#include <stdio.h>
#include <math.h>

#include "rxdebug.h"
#include "fdebug.h"
#include "modems.h"

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void  V32InitTrellisDecoder( RXV32 *r ) {
    _TRELLIS *T;

    TRACE2(" V32InitTrell(%d) ",r->BaudRate);

    T = &r->TrellisVar;

    T->DY1 = 0; T->DY2 = 0;
    T->Q1 = 0; T->Q2=0;

    T->DY1p = 0; T->DY2p = 0;	 /*----- (1=LSB 2=MSB) letzte werte! -----*/
    switch(r->BaudRate) {
	case _BAUD_T14400:
	    TrellisInit(&r->TrellisVar,12,(int *)&V17Signr14400[0]);
	    break;
	case _BAUD_T12000:
	    TrellisInit(&r->TrellisVar,8,(int *)&V17Signr12000[0]);
	    break;
	case _BAUD_T9600:
	    TrellisInit(&r->TrellisVar,6,(int *)&V17Signr9600[0]);
	    break;
	case _BAUD_T7200:
	    TrellisInit(&r->TrellisVar,4,(int *)&V17Signr7200[0]);
	    break;
	default: TRACE1(" Wassn frn trellis init"); break;
	}

}

/*---------------------------------------------------------------------------*\
	    Trellis_Decoder  &	Differential Decoder

	    Input:  -	Yi, Yq fr Trellis-Dec
	    Output: -	SeptBit fr Convolution-Decoder

\*---------------------------------------------------------------------------*/
int  V32TrellisDecoder( RXV32 *RxV ) {
int SEPTB,SEXTB;
_TRELLIS *T;
T=&RxV->TrellisVar;

#if 1
    /*------------------------------------ mit Trellis	(SkaleIQ = 1024) -----*/
    switch(RxV->BaudRate) {
	case _BAUD_T14400:
	    TrellisCompareDistQuer( RxV->Yi, RxV->Yq,
			RxV->DecX,   RxV->DecY,  RxV->Codenummer, T );
	    TrellisAccuDist(T);
	    SEPTB = TrellisGetSymbol(T);
	    SEXTB = TrellisUpdateReg(T,SEPTB>>1);
	    break;
	case _BAUD_T12000:
	    TrellisCompareDist_8x8( RxV->Yi, RxV->Yq,
			RxV->DecX,   RxV->DecY,  RxV->Codenummer, T );
	    TrellisAccuDist(T);
	    SEPTB = TrellisGetSymbol(T);
	    SEXTB = TrellisUpdateReg(T,SEPTB>>1);
	    break;
	case _BAUD_T9600:
	    TrellisCompareDistQuer( RxV->Yi/2l, RxV->Yq/2l,
			RxV->DecX,   RxV->DecY,  RxV->Codenummer, T );
	    TrellisAccuDist(T);
	    SEPTB = TrellisGetSymbol(T);
	    SEXTB = TrellisUpdateReg(T,SEPTB>>1);
	    break;
	case _BAUD_T7200:
	    TrellisCompareDist_4x4( RxV->Yi/2l, RxV->Yq/2l,
			RxV->DecX,   RxV->DecY,  RxV->Codenummer, T );
	    TrellisAccuDist(T);
	    SEPTB = TrellisGetSymbol(T);
	    SEXTB = TrellisUpdateReg(T,SEPTB>>1);
	    break;
	default: SEPTB = 0;/*----- wegen compiler warnung -----*/
	    SEXTB = 0;
	    TRACE1("Aerscha beim V32 trellis");
	}

  return SEXTB;

#else
    /*---------------------------------------------- ohne Trellis  -----------*/
    SEPTB = RxV->Signr;
    SEXTB = TrellisUpdateReg(T,SEPTB>>1);
return SEXTB ;
#endif
}

