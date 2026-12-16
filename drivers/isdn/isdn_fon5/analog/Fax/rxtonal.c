/*---------------------------------------------------------------------------*\
       rxtonal.c	2100 Hz und 1100 Hz Detektor
\*---------------------------------------------------------------------------*/
#include <time.h>
#include <string.h>
#include <stdlib.h>
#include "faxcapi.h"
#include "transmit.h"
#include "modkerne.h"

#include "fdebug.h"

/*--------------------------- FilterKoeffs -----------------------------------*/
/*----------------------------------------------------------------------------*/
/*----- #define _A1_1100_20    ((long)( -1.27896 * 1024.0 ))	  -----*//*----- 1800 Hz -----*/
/*----- #define _A2_1100_20    ((long)(  0.96907 * 1024.0 )) -----*/
/*----- #define _V_1100_20     ((long)( 1.0 / 0.01547 )) -----*/
#define _A1_1100_20    -1310l
#define _A2_1100_20	 995l
#define _V_1100_20	  64l

/*----- #define _A1_2100    ((long)( 0.15570 * 1024.0 ))	  -----*//*----- 2100 Hz -----*/
/*----- #define _A2_2100    ((long)( 0.98441 * 1024.0 )) -----*/
/*----- #define _V_2100     ((long)( 1.0 / 0.00779 )) -----*/
#define _A1_2100       159l
#define _A2_2100      1008l
#define _V_2100        128l

/*---------------------------------------------------------------------------*\
		64 * 200 entspricht Schwelle bei -18.7 dBmO
			 gilt fuer beide Frequenzen
			 bei Phasenshifts geht Carrier runter
		64 * 40  etwa -33 dB  eigene Echoes werden i.d.R. unterdrckt
\*---------------------------------------------------------------------------*/
#define _THRES_TONE (64l * 40l)
#define _THRES_1100_ON	(_THRES_TONE * 64l)
#define _THRES_1100_OFF (_THRES_TONE * 32l)
#define _THRES_2100_ON	(_THRES_TONE * 128l)
#define _THRES_2100_OFF (_THRES_TONE * 64l)

static long SingleTone1100(long x,long * Var);
static long SingleTone2100(long x,long * Var);

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void	RxTonalInit(int bKanal) {
    RXTONAL *r = &T30pars[bKanal]->ms.rTonal;
    debug_S(" RxTonalInit ");
    memset (r,0,sizeof(RXTONAL) );	/*----- Baudclock etc -----*/
    RX_TONAL( bKanal ) = 0;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void	RxTonal  (int bKanal, unsigned char *fifo, int len ) {
    RXTONAL r;
    long RxData, tmp;

    r = T30pars[bKanal]->ms.rTonal;

	while( len-- ) {
    /*----------------------------------------------------- Anfang 8 kHz -----*/
    RxData = revPCMtab[(int)*fifo++];		     /*----- pcm data -----*/

    /*---------------------------------------------------------- 1100 Hz -----*/
    tmp = SingleTone1100(RxData,&r.Rx1100buf[0]);

    if ( r.Rx1100buf[5] > _THRES_1100_ON ) {
	if(!r.Carrier1100) debug_S(" 1100Hz ");
	r.Carrier1100 = 1;
	RX_TONAL( bKanal ) = M_CNG;
	}
    else if ( r.Rx1100buf[5] <	_THRES_1100_OFF ) {
	if(r.Carrier1100) debug_S(" !1100Hz ");
	r.Carrier1100 = 0;
	}
    /*---------------------------------------------------------- 2100 Hz -----*/
    tmp = SingleTone2100(RxData,&r.Rx2100buf[0]);

    if ( tmp > _THRES_2100_ON) {
	if(!r.Carrier2100) debug_S(" 2100Hz ");
	r.Carrier2100 = 1;
	RX_TONAL( bKanal ) = M_CED;
	}
    else if ( tmp < _THRES_2100_OFF ) {
	if(r.Carrier2100) debug_S(" !2100Hz ");
	r.Carrier2100 = 0;
	}

    }
  T30pars[bKanal]->ms.rTonal = r;
}

/*---------------------------------------------------------------------------*\
------------------------------------------------------ 1100 Hz Filter ---------
\*---------------------------------------------------------------------------*/
static long SingleTone2100(long x,long * Var) {
long y;
     /*--------------------------------------------------------- BiQuad -----*/
     y =  Var[0] - Var[2]
	 + (- _A1_2100 * Var[3] - _A2_2100 * Var[4]) / 1024l;
     Var[2] = Var[1];
     Var[1] = Var[0];
     Var[4] = Var[3];
     Var[3] = y;
     Var[0] = x;

     /*---------------------------------------------------- Signalfilter -----*/
     /*----- Var[5] = (63* Var[5]) / 64; -----*/
     /*----- if(y>0) Var[5] +=	y; -----*/
     /*----- else    Var[5] -=	y; -----*/
     /*----- y = _V_2100*Var[1] - y; -----*/
     /*----- if(y>0) Var[5] +=	y; -----*/
     /*----- else    Var[5] -=	y; -----*/

     Var[5] = (63* Var[5]) / 64 +  labs(y) - labs(_V_1100_20*Var[1] - y) ;

     return Var[5];
}

/*---------------------------------------------------------------------------*\
------------------------------------------------------ 1100 Hz Filter ---------
\*---------------------------------------------------------------------------*/
long SingleTone1100(long x,long * Var) {
long y;
     /*--------------------------------------------------------- BiQuad -----*/
     y =  Var[0] - Var[2]
	 + (- _A1_1100_20 * Var[3] - _A2_1100_20 * Var[4]) / 1024l;
     Var[2] = Var[1];
     Var[1] = Var[0];
     Var[4] = Var[3];
     Var[3] = y;
     Var[0] = x;
     /*---------------------------------------------------- Signalfilter -----*/
     /*----- Var[5] = (63* Var[5]) / 64; -----*/
     /*----- if(y>0) Var[5] +=	y; -----*/
     /*----- else    Var[5] -=	y; -----*/
     /*----- y = _V_2100*Var[1] - y; -----*/
     /*----- if(y>0) Var[5] +=	y; -----*/
     /*----- else    Var[5] -=	y; -----*/

     Var[5] = (63* Var[5]) / 64 +  labs(y) - labs(_V_1100_20*Var[1] - y) ;
     return Var[5];
}

