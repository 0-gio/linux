/*---------------------------------------------------------------------------*\
   File V32aaacc.c    created by mb

      Single Tones:		 Filter 2. Stufe eingefÅhrt
      ACAC Detektor:  1.3.98:	 Skalarprodukt Schwellwerte auf 10 000 000
\*---------------------------------------------------------------------------*/
#include <math.h>
#include <string.h>
#include <stdio.h>

#include "modems.h"
#include "fdebug.h"
#include "rxdebug.h"
#include "rxv32.h"
#include "v32decod.h"
#define myabs(x) (((x)>0) ? (x) : (-(x)))
/*---------------------------------------------------------------------------*\
  Filter werden aus 2 Biquads zusammengesetzt, jeweils mit +-15 Hz Bandbreite
  Filterapproximation Tschebbychef nit 0.5 dB Welligkeit

				 fm
  Polstellen::	  fg1l	     fg1h    fg2l	fg2h
		   I	      I   I   I 	 I
		  -36	     -6   0   6 	36 Hz

  effektive Bandbreite ergibt sich zu etwa +-25 Hz
  GAIN	soll 1/B0_ALL sein

  RÅckgabe:  gemittelte Amplitude der Schwingung
	     ergibt die gleiche Amplitude wie bei entsprechnedem Sinus Eingang
	     und Betrags-Mittelung

  Thresholds::
	     2100 Hz und AnsAM mit Phasenreversals
	     -15.48 dBmO Signal ergibt maximal 320 minimal 130
	     ==> grosse Hysterese einstellen !!!

	     3000 Hz (V.32)  enthÑlt nur die halbe Signalenergie ( 0.707 faxh Amplitude)

		-25 dB	      -30 dB	     -35 dB	  -40 dB

   2100 ON	 106	       60	       33	   19
   2100 OFF	  44	2100 OFF < 25 kann bei V22 Signalen fehlerhaft sein !!
			(Abhilfe: in V25 parallel nach 2250 Hz gucken !)

   2250 ON	 106	       60	       33	   19
   2250 OFF	  84	       47	       26	   15

   3000 ON	  75	       42	       24	   13
   3000 OFF	  59	       33	       19
   3000 Hz :  ON_THESHOLD  < 25 fÅhrt zu Fehlinterpretation beim Einschaltknacks)

getestet mit SKALING 4096:  macht bei maximaler Aussteuerung keinen Overflow
			    bei -45 dBmO Signalinput noch gute Auflîsung ( 10 - 12 )
			    (==> Dynamik grîsser als 46 dB)

test auf GAP		    nach 33 msec geht Signal um -22dB  zurÅck
			    nach 50 msec geht Signal um -33dB  zurÅck
			    80 ms GAP werden sicher erkannt
\*---------------------------------------------------------------------------*/


/*----------------------------------------------------------------------------*/
/*----------------------------------------- Koeffizienten fÅr die Filter -----*/
/*----------------------------------------------------------------------------*/
#define GAIN	  86
#define SKALE	4096.0
#define SHIFTSKALE   12

#define A0_ALL	   (int) (1.00000 * SKALE)
#define A1_1800_1  (int) (-0.34141 * SKALE)
#define A1_1800_2  (int) (-0.27700 * SKALE)
#define A1_2100_1  (int) (0.12258 * SKALE)
#define A1_2100_2  (int) (0.18758 * SKALE)
#define A1_2250_1  (int) (0.35363 * SKALE)
#define A1_2250_2  (int) (0.41759 * SKALE)
#define A1_3000_1  (int) (1.37460 * SKALE)
#define A1_3000_2  (int) (1.42071 * SKALE)
#define A2_ALL	   (int) (0.97671 * SKALE)

#define B0_ALL	0.01164
#define B1_ALL	0.00000
#define B2_ALL -0.01164

/*----------------------------------------------------------------------------*/
/*----- 1800 +- 300 Hz:   Signal -14 dBmO ==> Filteroutput max = (7200) -----*/
/*----- THRES_1800 () =  :::: THRES1800(_14 dB) = 7200	-----*/
/*----------------------------------------------------------------------------*/

#if 0
#define _A1_1800_300	((int)( -0.25947 * 1024.0 ))	  /*----- 1800 Hz -----*/
#define _A2_1800_300	((int)(  0.61280 * 1024.0 ))
#define _V_1800_300	((int)( 1.0 / 0.1936 ))
#else
#define _A1_1800_300	-266	  /*----- 1800 Hz -----*/
#define _A2_1800_300	 627
#define _V_1800_300	       5
#endif


#define _THRES_1800_300  1000

#define  _ACCA_ThresCarrierDown  1024

/*---------------------------------------------------------------------------*\
------------------------------------------------------ Modem Filter ---------
beim Aufruf muss der Zwischenbuffer zur VerfÅgung gestellt werden ( 11 * long )
\*---------------------------------------------------------------------------*/
int ModemDetect(int f, int x,int * Var) {
int y;
     int A1l,A1h;
     if(f==3000)       { A1l=A1_3000_1; A1h=A1_3000_2; }
     else if(f==2250)  { A1l=A1_2250_1; A1h=A1_2250_2; }
     else if(f==2100)  { A1l=A1_2100_1; A1h=A1_2100_2; }
     else	       { A1l=A1_1800_1; A1h=A1_1800_2; }

     /*------------------------------------------------------- 1. BiQuad -----*/
     y =  Var[0] - Var[2]
	 - (( A1l * Var[3] + A2_ALL * Var[4]) >> SHIFTSKALE);
     Var[2] = Var[1];
     Var[1] = Var[0];
     Var[4] = Var[3];
     Var[3] = y;
     Var[0] = x;

     /*------------------------------------------------------- 2. BiQuad -----*/
     x = y/GAIN;

     y =  Var[5] - Var[7]
	 - (( A1h * Var[8] + A2_ALL * Var[9]) >> SHIFTSKALE);
     Var[7] = Var[6];
     Var[6] = Var[5];
     Var[9] = Var[8];
     Var[8] = y;
     Var[5] = x;

     /*---------------------------------------------------- Signalfilter -----*/
     Var[10] = ((63 * Var[10]) >> 6) + myabs(y);   /*----- 3000 Hz Energie -----*/

     return Var[10] / (21*GAIN) ;  /*--- korrektur 64->21 wg Tschebbychef --*/
}


/*---------------------------------------------------------------------------*\
		     öberprÅfung mit Skalarprodukt !!!
	       Return : ergebnisse int countAAACC countACCA
\*---------------------------------------------------------------------------*/
void TestACCA(RXV32 *r) {
   int tmp;
   tmp = r->RecI * r->LastRecI + r->RecQ * r->LastRecQ;
   if( tmp < -10000000 )  r->CountACCA++;
   else r->CountACCA = 0;
   if(tmp > 10000000 ) r->CountAAACC++;
   else r->CountAAACC = 0;
   r->LastRecI = r->RecI;
   r->LastRecQ = r->RecQ;
}

/*---------------------------------------------------------------------------*\
----------------------------------------------- 1800 +- 300 Hz Filter ---------
\*---------------------------------------------------------------------------*/
static int ModemFilter1800_300(int x,int * Var) {
int y; /*------------------------------------------------------ BiQuad -----*/
     y =  Var[0] - Var[2]
	 + (- _A1_1800_300 * Var[3] - _A2_1800_300 * Var[4]) / 1024;
     Var[2] = Var[1];
     Var[1] = Var[0];
     Var[4] = Var[3];
     Var[3] = y;
     Var[0] = x;
return y/_V_1800_300;
}

/*---------------------------------------------------------------------------*\
    Sperrfilter mit Biquad fÅr TrnACCA		    Version fÅr 1800 Hz+- 600
    ausgetestet und gut !!!!
\*---------------------------------------------------------------------------*/
static int SperrBiQuad_1800(int x,int * Var) {
int y; /*------------------------------------------------------ BiQuad -----*/
     y =  Var[0] - Var[2]
	 + ( -(int)( -0.23262 * 1024.0) * Var[3]
	     -(int) ( 0.32492 * 1024.0)   * Var[4]  ) / 1024;
     Var[2] = Var[1];
     Var[1] = Var[0];
     Var[4] = Var[3];
     Var[3] = y;
     Var[0] = x;
     return (3 * Var[1] - y) / 3;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void	RxV32_AAACC(MODEMS *ax, unsigned char *fifo,int fifolen) {
    int fifocount;
    int phi,dphi;
    int RxData;
    int Rx1800;
    RXV32 *r = &ax->ms.v32.rV32;
#ifdef _SOLO
int *kkk;
kkk=(int *) fifo;
#endif

 for(fifocount=0;fifocount < fifolen;fifocount++)
    {
#ifndef _SOLO
    RxData = (int)revPCMtab[(int)*fifo];	  /*----- pcm data -----*/
    fifo ++;
#else
    RxData = *kkk; kkk++;	/*----- int data !!! -----*/
#endif
    if(++ax->EchoRD>(_ECHOBUFLEN-1)) ax->EchoRD = 0;

    /*-------------------------------------------------- Filter 1800 Hz -----*/
    RxData = ModemFilter1800_300(RxData,&r->UUiq[_EqzLen]); /*-- Achtung !!!-*/

    /*------------------------------------------------------- Carrier? ------*/
    Rx1800 = ModemDetect(1800,RxData,r->FilterArr1800);

    if(Rx1800 > 60)	  {
	if(!r->RX_PNR) {
	    TRACE2(" t=%d Carrier1800ON\n",ax->DebugTimer);
	    r->RX_PNR = 1;
	    }
	}
    if(Rx1800 < 25 ) {
	if(r->RX_PNR < 3) {
	    if(r->RX_PNR) TRACE2(" t=%d Carrier1800OFF ",ax->DebugTimer);
	    r->RX_PNR = 0;
	    }
	else {					       /*----- Ende CCC -----*/
	    if(ax->rxTRAINPHASE != _GOT_CC_OFF) TRACE2(" t=%d _GOT_CC_OFF\n",ax->DebugTimer);
	    ax->rxTRAINPHASE = _GOT_CC_OFF;
	    }
	}
    /*---------------------------------------------------- Demodulator	-----*/
    memcpy(r->IQArray,r->IQArray+1,33*sizeof(int));
    r->IQArray[16]  =  (RxData * SinTab80[r->Sindex]);
    r->IQArray[33]  =  (RxData * CosTab80[r->Sindex]);
    r->Sindex += r->DeltaModPhase;
    if(r->Sindex >= 80) r->Sindex -= 80;

    /*-------------------------------------------------------------- AGC -----*/
    r->IQArray[16] = (r->IQArray[16] * r->b2400.AGC_Val) >> 20;
    r->IQArray[33] = (r->IQArray[33] * r->b2400.AGC_Val) >> 20;

    /*----------------------------------------------------------- Action -----*/
    if( (fifocount & 3) == 0)
    {
	RxFilter2400(&r->RecI,&r->RecQ,0,&r->IQArray[0]);

	/*---------------------------------------------------- phi, dphi -----*/
	phi  =	(int)XYtoPHI(r->RecI,r->RecQ);
	dphi = r->DecPhi - phi;
	if(dphi > 180) dphi -= 360;
	if(dphi < -179) dphi += 360;


//	dispIQ((double)r->RecI/_SkaleIQ, (double)r->RecQ/_SkaleIQ, 4);
//	dispIQ((double)r->RecI/_SkaleIQ, (double)r->RecQ/_SkaleIQ, 2);

	/*--------------------------------------------------- Statusmasch ----*/
	switch(r->RX_PNR) {    /*----- use UUIQ als variablen -----*/
	    case 0:    r->count = 0;
		       break;
	    case 1:    if(r->count++ > 60) {   /*----- aaaa einschwingen -----*/
			    r->RX_PNR = 2;
			    TRACE2(" t=%d AAAs\n",ax->DebugTimer);
			    ax->rxTRAINPHASE = _GOT_AAA;
			    debug_Taste("xxx");
			    r->count = 0;
			    }
		       break;
	    case 2:   /*--------------------------------- AAACC detect -------*/
		      if( dphi > 45 || dphi < -45)  {
			    ax->EchoRD = 213;		/*----- 64 SI -----*/
			    TRACE3(" t=%d WR =%d ",ax->DebugTimer,ax->EchoWR);
			    ax->TimeFIFO = (fifocount * 3)/10;
			    TRACE2("tFIFO=%d AAACC found\n",ax->TimeFIFO) ;
			    ax->rxTRAINPHASE = _GOT_AAACC;
			    r->RX_PNR = 3;
			    r->count = 0;
			    debug_Taste("xxx");
			    }
		       break;
	    case 3:  /*---------------------------------------- Leerlauf -----*/
		     break;
	    }
	r->DecPhi = phi;
	/*----- debug_Taste("xxx"); -----*/
	}
    }
}



/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void	RxV32_ACCA   (MODEMS *ax, unsigned char *fifo,int fifolen) {
    int fifocount;
    int RxData,*kkk;
    int x2400;
    int Rx3000,Rx2250,Rx2100;
    RXV32 *r = &ax->ms.v32.rV32;
kkk=(int *) fifo;

for(fifocount=0;fifocount < fifolen;fifocount++)
    {
    /*----------------------------------------------------- Anfang 8 kHz -----*/
    if(++ax->EchoRD>(_ECHOBUFLEN-1)) ax->EchoRD = 0;   /*----- fÅrs echo!!!! -----*/

#ifndef _SOLO
    RxData = (int)revPCMtab[(int)*fifo];	  /*----- pcm data -----*/
    fifo ++;
#else
    RxData = *kkk; kkk++;	/*----- int data !!! -----*/
#endif
    /*-----------------------------------------------------------------------*/
    /*----------------------------------------------- Test 2100 2250 Hz -----*/
    Rx2100 = ModemDetect(2100,RxData,r->FilterArr2100);
    Rx2250 = ModemDetect(2250,RxData,r->FilterArr2250);
    /*--------------------------------------------------------- 2100 ??? -----*/
    if((Rx2100 > 33) && (Rx2250 < Rx2100)) {
	if(!r->count2100) TRACE2(" t=%d 2100ON\n",ax->DebugTimer);
	r->count2100++;
	}
    else if( Rx2100 < 14) {
	 if(r->count2100 && r->count2100 < 8000) TRACE2(" t=%d 2100OFF mit t<1sec\n",ax->DebugTimer);
	 if(r->count2100 < 8000) r->count2100 = 0;
	 }
    /*--------------------------------------------------- 1 sec 2100 ??? -----*/
    if(r->count2100 == 8000) {
	 TRACE2(" t=%d 1 sec 2100Hz\n",ax->DebugTimer);
	 ax->rxTRAINPHASE = _GOT_V25Signal;  /*----- los mit 1800 Hz -----*/
	 r->RX_PNR = 1;
	 }
    /*--------------------------------------------------------- USB1 ??? -----*/
    if((Rx2250 > 43) && (Rx2100 < Rx2250)) {
	 if(!r->count2250) TRACE2(" t=%d 2250ON\n",ax->DebugTimer);
	 r->count2250++;
	 }
    else if( Rx2250 < 16) {
	 if(r->count2250) TRACE2(" t=%d 2250OFF\n",ax->DebugTimer);
	 r->count2250 = 0;
	 }
    if(r->count2250 == (156 * 8)) {			  /*- 156 ms USB1 !! -*/
	 TRACE2(" t=%d 156 ms USB1->V22bis\n",ax->DebugTimer);
	 ax->ModemTimer = 15000;
	 if(r->count2100 < 8000) {
	    TRACE2(" t=%d kein 2100Hz Ton vorher -> V22 Modem probieren",ax->DebugTimer);
	    ax->MaxBaudRate = _BAUD_Q2400;
	    SetModemV22bis(ax);
	    return;
	    }
	 if(r->count2100 > (18*800)) {
	    TRACE2(" t=%d langer Antwortton -> nur V22 Modem\n",ax->DebugTimer);
	    ax->MaxBaudRate = _BAUD_Q2400;
	    SetModemV22bis(ax);
	    return;
	    }
	 else {
	    TRACE2(" t=%d kurzer Antwortton -> Automode oder V22 Modem,ax->DebugTimer\n",ax->DebugTimer);
	    }
	 }
    if(r->count2250 == (3100 * 8)) {		    /*----- 3100 ms USB1 ! ----*/
	 if(r->count2100 <= (18*800)) {
	    TRACE2(" t=%d 3100 ms USB1 kurzer Antworttone --> V22 Modem!!!\n",ax->DebugTimer);
	    ax->MaxBaudRate = _BAUD_Q2400;
	    SetModemV22bis(ax);  /*- xxxx mb mit kurzem S1 direkt auf AAAA!!! -*/
	    return;
	    }
	 }
    /*---------------------------------------------------- 1800 Hz raus -----*/
    /*--------------------------------------------- zur EchounterdrÅckung----*/
    RxData = SperrBiQuad_1800(RxData,&r->UUiq[_EqzLen]); /*--  !!!!! Achtung -*/

    /*------------------------------------------------------ Demodulator  -----*/
    memcpy(r->IQArray,r->IQArray+1,33*sizeof(int));
    r->IQArray[16]  =  (RxData * SinTab80[r->Sindex]);
    r->IQArray[33]  =  (RxData * CosTab80[r->Sindex]);
    r->Sindex += r->DeltaModPhase;
    if(r->Sindex >= 80) r->Sindex -= 80;

    /*------------------------------------------------------- Baudfilter -----*/
    x2400 = BaudFilter2400(&r->b2400, r->IQArray[16], r->IQArray[33]);

    /*---------------------------------------------------- V32 Carrier ? -----*/
    if(r->RX_PNR < 2) {
	Rx3000 = ModemDetect(3000,RxData,r->FilterArr3000);
	if( Rx3000 > 43) {
	    if(r->count3000++ > 80) {	/*----- 10 ms 3000 Hz testen !!! -----*/
		r->RX_PNR = 2;
		ax->rxTRAINPHASE = _GOT_V25Signal;  /*----- los mit 1800 Hz -----*/
		TRACE2(" t=%d 3000 Hz\n",ax->DebugTimer);
		}
	    }
	else if(Rx3000 < 25) r->count3000 = 0;
	continue;
	}

    /*----------------------------------------------------- Baudclock --------*/
    r->b2400.tAbtast -= 18;
    BaudClock2400(&r->b2400, x2400);

    /*-------------------------------------------------------------- AGC -----*/
    if(r->b2400.locked == 0) r->b2400.SigAmpl += myabs(RxData);
    r->IQArray[16] = (r->IQArray[16] * r->b2400.AGC_Val) >> 20;
    r->IQArray[33] = (r->IQArray[33] * r->b2400.AGC_Val) >> 20;

    /*--------------------------------------------- grafische Ausgabe IQs ----*/
#ifdef _DEBUG_GRAF
    { float dt; int flag; int l;
    flag = 1;
    if(GraphLine)  {
	for (l=0;l<18;l++) {
	    dt = (float)l/18.0f;
	    RxFilter2400(&r->RecI,&r->RecQ,l,&r->IQArray[0]);
	    if(l >= r->b2400.tAbtast)  flag = 2;
	    lineiq( (double)r->RecI/_SkaleIQ, (double)r->RecQ/_SkaleIQ, flag );
	    }
	}
    if(r->RX_PNR > 6) GraphLine=0;
    }
#endif

    /*--------------------------------------------- Decimation auf 2400 Hz ---*/

    if(r->b2400.tAbtast < 18) {
	/*------------------------------------------------------ filtern -----*/

	RxFilter2400(&r->RecI,&r->RecQ,r->b2400.tAbtast,&r->IQArray[0]);
	r->b2400.tAbtast += r->b2400.DiffAbtast;

	if( !r->b2400.locked ) continue; /*--- falls carrier & baudclock not ok ---*/

//	if(r->RX_PNR < TRN4) dispIQ(_SkaleIQ*(double)r->RecI, _SkaleIQ*(double)r->RecQ, 4);

TRACE_BOX3("pnr=%3.3d",r->RX_PNR,1);
TRACE_BOX3("count = %5.5d",r->count,4);

TestACCA(r);
	switch(r->RX_PNR) {
	    case 2:	      /*---- warte bis synchronisation von 15 AC -----*/
		if(r->CountACCA > 15) {
		    r->RX_PNR = 3;
		    TRACE2( " t=%d ACCAsync\n",ax->DebugTimer );
		    }
		break;
	    /*--------------------------------------- 1. Phasensprung --------*/
	    case 3:
		if(r->CountACCA == 0) {
		    r->RX_PNR = 4;
		    TRACE2( " t=%d ACCA1\n" ,ax->DebugTimer);
		    ax->TimeFIFO = (fifocount * 3)/10;
		    ax->TimeMT = 0;
		    ax->rxTRAINPHASE = _GOT_ACCA;
#ifdef _SOLO
TRACE2("\nfp(ACCA1) = %ld\n",fpINcount + (long)fifocount);
#endif
		    }
		break;
	    /*--------------------------------------- Syncpause --------*/
	    case 4:
		ax->TimeMT ++;
		if(r->CountACCA > 5) {
		    TRACE2(" t=%d ACCAsync2\n",ax->DebugTimer);
		    r->RX_PNR = 5;
		    }
		break;

	    /*--------------------------------------- 2. Phasensprung --------*/
	    case 5:
		ax->TimeMT ++;
		if(r->CountACCA == 0) {
			ax->rxTRAINPHASE = _GOT_CAAC;
			ax->TimeFIFO = (fifocount * 3)/10;
			r->RX_PNR = 6;
			r->count = 0;
			/*----- TRACE2(" MT =%ld\n",ax->TimeMT); -----*/
			ax->EchoRD = 213;		   /*----- 64 SI -----*/
			TRACE3(" t=%d ACCA2: WR =%d\n",ax->DebugTimer,ax->EchoWR);
#ifdef _SOLO
TRACE2("\nfp(ACCA2) = %ld\n",fpINcount + (long)fifocount);
#endif
			}
		break;
	    /*---------------------------------------- Carrier down ? --------*/
	    case 6:
		if(	(myabs(r->RecI) < _ACCA_ThresCarrierDown)
		     && (myabs(r->RecQ) <  _ACCA_ThresCarrierDown) )
		    {
		    if(r->count++ > 3) {  /*----- carrier is wech! -----*/
			RxV32init(ax);
			ax->RXFUNK	 = RxV32Training;
TRACE3(" t=%d ->Rxv32(MaxBR=%d)\n",ax->DebugTimer,ax->MaxBaudRate);
#ifdef _SOLO
TRACE2("\nfp(Carrier doown bei %ld\n",fpINcount + (long)fifocount);
#endif
debug_Taste("xxx");
			ax->EchoRD += (nFIFOSIZE - 1 -fifocount);
			if(ax->EchoRD>(_ECHOBUFLEN-1)) ax->EchoRD -= _ECHOBUFLEN;
			return;
			}
		    }
		break;
	     }
/*---------------------------------------------------------------------------*/

	/*------------------------------------------------ Ende 2400 Hz ------*/
	debug_Taste(NULL);
	}
    /*------------------------------------------------------- Ende 8 kHz -----*/
    }
}
