/*---------------------------------------------------------------------------*\
	     Equalizer und Baudclock - Routinen
	     9, 15 oder 25 tabs
\*---------------------------------------------------------------------------*/
/*----- #include "stdafx.h" -----*/

#ifdef MSDOS
#include <stdlib.h>
#include <stdio.h>
#endif

#include <string.h>
#include <stdlib.h>

#ifdef _3L
#define TASM asm
#endif
#ifdef MARTINSBLOEDEDEBUGUMGEBUNG
 #include "rxv29a.h"
#else
 #include "transmit.h"
#endif

#include "rxv29.h"
#include "eqlz.h"
#include "rx_tabs.h"
/*-----  -----*/

#define _DAMP_EDF    10000	      /*----- learning Equalizer 2-stufig -----*/
#define _DAMP_EDF_DATA	  40000 	   /*----- learning Equalizer 2-stufig -----*/
#define _SKALE_EQLZ  32768

/*---------------------------------------------------------------------------*\
      10er Sinus+Cosinustabelle fÅr Baudclock (2400Hz Extrakt)
\*---------------------------------------------------------------------------*/
#if 0
static	long const demod_bclk[10][2] = {
 {0, 1000},
 {951, -308},
 {-587, -809},
 {-587, 808},
 {950, 309},
 {0, -999},
 {-951, 308},
 {587, 809},
 {588, -808},
 {-950, -309},
 };
#endif

static	long const Sindemod_bclk[10] = {
    0, 951, -587, -587, 950, 0, -951, 587, 588, -950 };

static	long const Cosdemod_bclk[10] = {
  1000, -308, -809, 808, 309, -999, 308, 809, -808, -309, };

/*---------------------------------------------------------------------------*\
			  Baud-Clock Filter
	Output: Uhrenticks im 24 kHz Takt nachregeln	Ticks48k

Funktionen: (syncphase) (Phase messen) (anpassen) (pause)

    Phase des BCLK Signals wird mit komplexem EmpfÑnger ermittelt
    Synchronisation:
    -> OPT_PHAS=x  ;  Ticks48k einstellen
    Regelung:
    Falls Phase != OPT_PHAS
    ->	Ticks48k , OPT_PHAS und ggf. BSVAL nachstellen
\*---------------------------------------------------------------------------*/
void BaudClock(RXV29 *Var) {
long	 Ticks=0 ;
long	 dPhi;
long	 tmp1;

if(Var->RX_PNR == TRN3) 		   /*-----  Schnellabschaltung!!! -----*/
     {
     if(Var->Bclk_Status != B_ANPASSEN)
	{
	if(Var->BSVAL >= 19) Var->BSVAL -= 20;
	Var->Bclk_Status = B_SYNC;
	return;
	}
     }

switch(Var->Bclk_Status)
    {
/*----------------------------------------------------------------------------*/
    case B_INIT:					    /*----- INIT -----*/
	    Var->Bclk_Status = B_SYNC_ANF;
	    break;

/*----------------------------------------------------------------------------*/
    case B_OFF: 			 /*----- Baudclock ausgeschaltet -----*/
	    if(Var->BSVAL >= 399)
		{
		Var->BSVAL = -1;
		Var->Bclk_Status = B_SYNC;
		}
	    else return;
	    break;


/*----------------------------------------------------------------------------*/
    case B_ANPASSEN:			   /*----- Baudclock nachstellen -----*/
	    break;

/*----------------------------------------------------------------------------*/
    default:
				/*----- Bandpa·-Filter fÅr 1200 Hz (real)-----*/
	    Var->BCLK[2] =    Var->IQArray[12]
			 - (( BP_A12_1 * Var->BCLK[1]
			    + BP_A12_2 * Var->BCLK[0] ) >> 10 );
				/*----- Bandpa·-Filter fÅr 1200 Hz (imag)-----*/
	    Var->BCLK[5] =  Var->IQArray[25]
			 -((  BP_A12_1 * Var->BCLK[4]
			    + BP_A12_2 * Var->BCLK[3] ) >> 10 );
	    break;
    }

/*----------------------------------------------------------------------------*/

switch(Var->Bclk_Status)
    {

/*----------------------------------------------------------------------------*/
    case B_KURZ:
			     /*----- Signalmittelung zur AGC Einstellung -----*/
	if(Var->DATA>0)
	    Var->SIG_AMPL = ( Var->DATA +  Var->SIG_AMPL );
	else
	    Var->SIG_AMPL = ( -Var->DATA + Var->SIG_AMPL );

		      /*----- 2400 Hz extrahieren mit komplexem EmpfÑnger-----*/

	tmp1= ((Var->BCLK[2] - Var->BCLK[0]) * (Var->BCLK[2] - Var->BCLK[0])+
	       (Var->BCLK[5] - Var->BCLK[3]) * (Var->BCLK[5] - Var->BCLK[3]))/40000;
/*	       (Var->BCLK[5] - Var->BCLK[3]) * (Var->BCLK[5] - Var->BCLK[3]))>>16;*/

	Var->Bclk_I +=	tmp1 * Sindemod_bclk[Var->Bclk_count];
	Var->Bclk_Q +=	tmp1 * Cosdemod_bclk[Var->Bclk_count];

/*----- _MIN_MAX(Var->Bclk_Q); -----*/

	Var->Bclk_count++;
	if (Var->Bclk_count > 9) Var->Bclk_count = 0;
	if(Var->BSVAL == 79 )
	    {
	    Var->Phase= arcustan(Var->Bclk_I/40,Var->Bclk_Q/40);
	    Var->Bclk_Status = B_ANPASSEN_INI;
	    Var->BSVAL=-1;
	    }
	memcpy(Var->BCLK,Var->BCLK+1,5*sizeof(long));
	return;


/*----------------------------------------------------------------------------*/
    case B_LANG:
		      /*----- 2400 Hz extrahieren mit komplexem EmpfÑnger-----*/

	tmp1= ((Var->BCLK[2] - Var->BCLK[0]) * (Var->BCLK[2] - Var->BCLK[0])+
/*	       (Var->BCLK[5] - Var->BCLK[3]) * (Var->BCLK[5] - Var->BCLK[3]))>>17; */
	       (Var->BCLK[5] - Var->BCLK[3]) * (Var->BCLK[5] - Var->BCLK[3]))/100000;
	Var->Bclk_I += tmp1 * Sindemod_bclk[Var->Bclk_count];
	Var->Bclk_Q += tmp1 * Cosdemod_bclk[Var->Bclk_count];
/*----- _MIN_MAX(Var->Bclk_Q); -----*/


	if(++Var->Bclk_count>9)
	 {
	 Var->Bclk_count=0;
	 }
	if(Var->BSVAL == 199 )
	    {
	    Var->Phase = arcustan(Var->Bclk_I/40,Var->Bclk_Q/40);
	    Var->Bclk_Status = B_ANPASSEN;
	    Var->BSVAL=-1;
	    }
	memcpy(Var->BCLK,Var->BCLK+1,5*sizeof(long));
	return;

/*----------------------------------------------------------------------------*/
    case B_SYNC:			   /*----- Synchronisationsphase -----*/
	if(Var->BSVAL == 99)
	    {
	    Var->BSVAL = -1;
	    Var->Bclk_Status=B_LANG;
	    Var->Bclk_count=0;
	    Var->Bclk_I=0;
	    Var->Bclk_Q=0;
	    }
	memcpy(Var->BCLK,Var->BCLK+1,5*sizeof(long));
	return;

/*----------------------------------------------------------------------------*/
    case B_SYNC_ANF:			/*----- 1. Synchronisationsphase -----*/
	if(Var->BSVAL == 119)
	    {
	    Var->BSVAL = -1;
	    Var->Bclk_Status=B_KURZ;
	    Var->Bclk_count=0;
	    Var->Bclk_I=0;
	    Var->Bclk_Q=0;
	    }
	memcpy(Var->BCLK,Var->BCLK+1,5*sizeof(long));
	return;

/*----------------------------------------------------------------------------*/
    case  B_ANPASSEN_INI:	/*----- 1. Anpassung von BSVAL, 48kTicks -----*/
	if ( Var->BSVAL==0 ) {
	    Var->Bclk_count=0;
	    Var->Bclk_I=0;
	    Var->Bclk_Q=0;
				   /*----- Mitteln ende ,  AGC einstellen -----*/
	    if(Var->baudflag == _96) Var->AGC_VAL = (Var->AGC_VAL*(Var->SIG_AMPL/100))/600;
	    else		     Var->AGC_VAL = (Var->AGC_VAL*(Var->SIG_AMPL/100))/380;
	    }
	if(Var->BSVAL == 59)
	    {
	    Var->Bclk_Status = B_LANG;
	    Var->BSVAL=-1;
	    Var->RX_PNR = TRN2;
/*----- debug_C('2'); -----*/
	    }
	memcpy(Var->BCLK,Var->BCLK+1,5*sizeof(long));
	break;

/*----------------------------------------------------------------------------*/
    case B_ANPASSEN:		  /*-----  Anpassung von BSVAL, 48kTicks -----*/
	if ( Var->BSVAL==0 ) {
	    Var->Phase = (Var->Phase + 360)%360;
	    Var->Bclk_count=0;
	    Var->Bclk_I=0;
	    Var->Bclk_Q=0;
	    Var->SmplTicks = 0;
	    }
	if(Var->BSVAL == 5)  {Var->BSVAL += Var->SmplTicks;
			      Var->SmplTicks = 0; }
	if(Var->BSVAL == 9)
	    {
	    Var->Bclk_Status = B_OFF;
	    Var->BSVAL=-1;
	    }
	memcpy(Var->BCLK,Var->BCLK+1,5*sizeof(long));
	break;
    default:
	break;
    }

/*----------------------------------------------------------------------------*\
		    BSVAL, Ticks48k, Phase etc. anpassen
\*----------------------------------------------------------------------------*/

    if (Var->BSVAL != 0 )  return;

/*------------------------------------------- Regelung fÅr RX_PNR < TRN2 -----*/

    if(Var->Bclk_Status==B_ANPASSEN_INI)
	{
	Var->OPT_PHAS = Var->Phase ;		    /*----- 1. gemessene -----*/
	Ticks = ((Var->Phase - START_PHAS + 360) / 9)%360;
	Var->Ticks48k = (Var->Ticks48k + Ticks)%40;    /*----- Uhr stellen ---*/
	return ;
	}

/*------------------------------------------ Regelung fÅr RX_PNR >= TRN2 -----*/

    dPhi =  Var->Phase-Var->OPT_PHAS ;
    if( dPhi > 180 ) dPhi -= 360;
    if( dPhi < -180 ) dPhi += 360;
    Ticks = dPhi / 9;			  /*----- keine Fehlerabfrage! -----*/
    Var->AnzTicks += dPhi;
    if( labs(Var->AnzTicks) >= 10 )
	{
	if(Var->AnzTicks > 0)
	    {
	    if(Ticks > 2) Ticks = 2; else Ticks=1;
	    Var->OPT_PHAS = Var->OPT_PHAS + 9*Ticks;
	    if (Var->OPT_PHAS > 359)  Var->OPT_PHAS -= 360;
	    }
	else
	    {
	    if(Ticks < -2) Ticks = -2; else Ticks=-1;
	    Var->OPT_PHAS = Var->OPT_PHAS + 360 + 9*Ticks;
	    if (Var->OPT_PHAS > 359)  Var->OPT_PHAS -= 360;
	    }
/*----- if(Ticks) debug_S("*"); -----*/
	Var->Ticks48k += Ticks; 		  /*---- Baudclock stellen ---*/
	Var->_AnzTicks += Ticks;
	Var->AnzTicks  = 0;
	if(Var->_AnzTicks >= 12 )		     /*----- 8 Khz Ticks! -----*/
	    {
	    Var->SmplTicks = 1;
	    Var->OPT_PHAS = Var->OPT_PHAS + 360 - 108 ;
	    if (Var->OPT_PHAS > 359)  Var->OPT_PHAS -= 360;
	    Var->_AnzTicks = 0;
	    }
	else if( Var->_AnzTicks <= -12 ) {
	    Var->SmplTicks = -1;
	    Var->OPT_PHAS = (Var->OPT_PHAS+108);
	    if (Var->OPT_PHAS > 359)  Var->OPT_PHAS -= 360;
	    Var->_AnzTicks = 0;
	    }
	}
}

#ifdef _MSC_VER
#pragma optimize("",off)
#endif
/*---------------------------------------------------------------------------*\
		     Komplexer Eualizer (optimiert)
\*---------------------------------------------------------------------------*/
void equalizer09(RXV29 *Var){

#ifdef xxxRD_B1	 
int i; 

Var->Yi = Var->Yq =0;
for(i=0;i<_EQZLEN;i++) {
Var->Yi +=(Var->Wi[i]*Var->UUiq[_EQZLEN-1-i])-Var->Wq[i]*Var->UUiq[2*_EQZLEN-1-i];
Var->Yq += Var->Wi[i]*Var->UUiq[2*_EQZLEN-1-i] + Var->Wq[i]* Var->UUiq[_EQZLEN-1-i];
}
#else
	 Var->Yi =(Var->Wi[0]*Var->UUiq[9])-Var->Wq[0]*Var->UUiq[19]
	 + (Var->Wi[1] * Var->UUiq[8]) - Var->Wq[1] * Var->UUiq[18]
	 + (Var->Wi[2] * Var->UUiq[7]) - Var->Wq[2] * Var->UUiq[17]
	 + (Var->Wi[3] * Var->UUiq[6]) - Var->Wq[3] * Var->UUiq[16]
	 + (Var->Wi[4] * Var->UUiq[5]) - Var->Wq[4] * Var->UUiq[15]
	 + (Var->Wi[5] * Var->UUiq[4]) - Var->Wq[5] * Var->UUiq[14]
	 + (Var->Wi[6] * Var->UUiq[3]) - Var->Wq[6] * Var->UUiq[13]
	 + (Var->Wi[7] * Var->UUiq[2]) - Var->Wq[7] * Var->UUiq[12]
	 + (Var->Wi[8] * Var->UUiq[1]) - Var->Wq[8] * Var->UUiq[11]
	 + (Var->Wi[9] * Var->UUiq[0]) - Var->Wq[9] * Var->UUiq[10];

      Var->Yq = Var->Wi[0]*Var->UUiq[19] + Var->Wq[0]* Var->UUiq[9]
	 +  Var->Wi[1] * Var->UUiq[18] + Var->Wq[1] * Var->UUiq[8]
	  + Var->Wi[2] * Var->UUiq[17] + Var->Wq[2] * Var->UUiq[7]
	  + Var->Wi[3] * Var->UUiq[16] + Var->Wq[3] * Var->UUiq[6]
	  + Var->Wi[4] * Var->UUiq[15] + Var->Wq[4] * Var->UUiq[5]
	  + Var->Wi[5] * Var->UUiq[14] + Var->Wq[5] * Var->UUiq[4]
	  + Var->Wi[6] * Var->UUiq[13] + Var->Wq[6] * Var->UUiq[3]
	  + Var->Wi[7] * Var->UUiq[12] + Var->Wq[7] * Var->UUiq[2]
	  + Var->Wi[8] * Var->UUiq[11]  + Var->Wq[8] * Var->UUiq[1]
	  + Var->Wi[9] * Var->UUiq[10]  + Var->Wq[9] * Var->UUiq[0];
#endif
	}

/*=====================================================================*\
	    adaptive Koeffizientenanpassung
	    -------------------------------
    Input:  DECI	- Signal nach Entscheidung  (I-Kanal)
	    DECQ	- Signal nach Entscheidung  (Q-Kanal)

    Output: Wi[EQZANZ]	- Satz neuer I-Kanal Koeffizienten
	    Wq[EQZANZ]	- Satz neuer Q-Kanal Koeffizienten

    kein Update in der datenphase beim 9er Equalizer vorgesehen
\*=====================================================================*/
void Change_EquKoef(RXV29 *Var) {
long INT_EVI,INT_EVQ,INT_DEVI,INT_DEVQ;
    /*-----------------------------------------------*/
    /*----- Errorvektor fÅr adaptiven Equalizer -----*/
    /*-----------------------------------------------*/

if(Var->EQZLFLAG == 3)
    {
    INT_EVI =  (Var->Yi - 1000000*(long)Var->DECI)/20 ;
    INT_EVQ =  (Var->Yq - 1000000*(long)Var->DECQ)/20;
    }
else if(Var->EQZLFLAG == 2)
    {
    INT_EVI =(long)  (Var->Yi - 1000000*(long)Var->DECI)/16;
    INT_EVQ =(long)  (Var->Yq - 1000000*(long)Var->DECQ)/16;
    }
else
    {
    INT_EVI =(long)  (Var->Yi - 1000000*(long)Var->DECI)/12;
    INT_EVQ =(long)  (Var->Yq - 1000000*(long)Var->DECQ)/12 ;
    }

/*-------------------------------------------------------------- neu !!! -----*/
/*-------------------------------------------------------------- neu !!! -----*/
/*-------------------------------------------------------------- neu !!! -----*/
#if 0
    INT_DEVI = (  INT_EVI*PCVEC[Var->drehindex][0]	    /*- ≥PCVEC≥ = 1 -*/
		+ INT_EVQ*PCVEC[Var->drehindex][1] )/_DAMP_EDF; 				      /*----- ErrorVector / CorrectVector -----*/
    INT_DEVQ = (  INT_EVQ*PCVEC[Var->drehindex][0]
		- INT_EVI*PCVEC[Var->drehindex][1] )/_DAMP_EDF;
#else
    INT_DEVI = ( - INT_EVI*SinTab360[Var->drehindex + 90]	   /*- ≥PCVEC≥ = 1 -*/
		+ INT_EVQ*SinTab360[Var->drehindex] )/_DAMP_EDF;				       /*----- ErrorVector / CorrectVector -----*/
    INT_DEVQ = ( - INT_EVQ*SinTab360[Var->drehindex + 90]
		- INT_EVI*SinTab360[Var->drehindex] )/_DAMP_EDF;
#endif
/*-------------------------------------------------------------- neu !!! -----*/
/*-------------------------------------------------------------- neu !!! -----*/
/*-------------------------------------------------------------- neu !!! -----*/
#ifdef _3L
    Var->Wi[0] -=  ((INT_DEVI*Var->UUiq[8]) + (INT_DEVQ*Var->UUiq[17]))/_SKALE_EQLZ ;
    Var->Wi[1] -=  ((INT_DEVI*Var->UUiq[7]) + (INT_DEVQ*Var->UUiq[16]))/_SKALE_EQLZ ;
    Var->Wi[2] -=  ((INT_DEVI*Var->UUiq[6]) + (INT_DEVQ*Var->UUiq[15]))/_SKALE_EQLZ ;
    Var->Wi[3] -=  ((INT_DEVI*Var->UUiq[5]) + (INT_DEVQ*Var->UUiq[14]))/_SKALE_EQLZ ;
    Var->Wi[4] -=  ((INT_DEVI*Var->UUiq[4]) + (INT_DEVQ*Var->UUiq[13]))/_SKALE_EQLZ ;
    Var->Wi[5] -=  ((INT_DEVI*Var->UUiq[3]) + (INT_DEVQ*Var->UUiq[12]))/_SKALE_EQLZ ;
    Var->Wi[6] -=  ((INT_DEVI*Var->UUiq[2]) + (INT_DEVQ*Var->UUiq[11]))/_SKALE_EQLZ ;
    Var->Wi[7] -=  ((INT_DEVI*Var->UUiq[1]) + (INT_DEVQ*Var->UUiq[10]))/_SKALE_EQLZ ;
    Var->Wi[8] -=  ((INT_DEVI*Var->UUiq[0]) + (INT_DEVQ*Var->UUiq[ 9]))/_SKALE_EQLZ ;

    Var->Wq[0] -= ((INT_DEVQ*Var->UUiq[8]) - (INT_DEVI*Var->UUiq[17]))/_SKALE_EQLZ ;
    Var->Wq[1] -= ((INT_DEVQ*Var->UUiq[7]) - (INT_DEVI*Var->UUiq[16]))/_SKALE_EQLZ ;
    Var->Wq[2] -= ((INT_DEVQ*Var->UUiq[6]) - (INT_DEVI*Var->UUiq[15]))/_SKALE_EQLZ ;
    Var->Wq[3] -= ((INT_DEVQ*Var->UUiq[5]) - (INT_DEVI*Var->UUiq[14]))/_SKALE_EQLZ ;
    Var->Wq[4] -= ((INT_DEVQ*Var->UUiq[4]) - (INT_DEVI*Var->UUiq[13]))/_SKALE_EQLZ ;
    Var->Wq[5] -= ((INT_DEVQ*Var->UUiq[3]) - (INT_DEVI*Var->UUiq[12]))/_SKALE_EQLZ ;
    Var->Wq[6] -= ((INT_DEVQ*Var->UUiq[2]) - (INT_DEVI*Var->UUiq[11]))/_SKALE_EQLZ ;
    Var->Wq[7] -= ((INT_DEVQ*Var->UUiq[1]) - (INT_DEVI*Var->UUiq[10]))/_SKALE_EQLZ ;
    Var->Wq[8] -= ((INT_DEVQ*Var->UUiq[0]) - (INT_DEVI*Var->UUiq[ 9]))/_SKALE_EQLZ ;
#else
#ifdef xxxxxxxxRD_B1
{
int i;
for(i=0;i<_EQZLEN;i++) {
    Var->Wi[i] -=  ((INT_DEVI*Var->UUiq[_EQZLEN-1-i]) + (INT_DEVQ*Var->UUiq[2*_EQZLEN-1-i])) >> 16;
    Var->Wq[i] -= ((INT_DEVQ*Var->UUiq[_EQZLEN-1-i]) - (INT_DEVI*Var->UUiq[2*_EQZLEN-1-i])) >> 16;
}
}
#else
    Var->Wi[0] -=  ((INT_DEVI*Var->UUiq[9]) + (INT_DEVQ*Var->UUiq[19])) >> 16;
    Var->Wi[1] -=  ((INT_DEVI*Var->UUiq[8]) + (INT_DEVQ*Var->UUiq[18])) >> 16;
    Var->Wi[2] -=  ((INT_DEVI*Var->UUiq[7]) + (INT_DEVQ*Var->UUiq[17])) >> 16;
    Var->Wi[3] -=  ((INT_DEVI*Var->UUiq[6]) + (INT_DEVQ*Var->UUiq[16])) >> 16;
    Var->Wi[4] -=  ((INT_DEVI*Var->UUiq[5]) + (INT_DEVQ*Var->UUiq[15])) >> 16;
    Var->Wi[5] -=  ((INT_DEVI*Var->UUiq[4]) + (INT_DEVQ*Var->UUiq[14])) >> 16;
    Var->Wi[6] -=  ((INT_DEVI*Var->UUiq[3]) + (INT_DEVQ*Var->UUiq[13])) >> 16;
    Var->Wi[7] -=  ((INT_DEVI*Var->UUiq[2]) + (INT_DEVQ*Var->UUiq[12])) >> 16;
    Var->Wi[8] -=  ((INT_DEVI*Var->UUiq[1]) + (INT_DEVQ*Var->UUiq[11])) >> 16;
    Var->Wi[9] -=  ((INT_DEVI*Var->UUiq[0]) + (INT_DEVQ*Var->UUiq[10])) >> 16;

    Var->Wq[0] -= ((INT_DEVQ*Var->UUiq[9]) - (INT_DEVI*Var->UUiq[19])) >> 16;
    Var->Wq[1] -= ((INT_DEVQ*Var->UUiq[8]) - (INT_DEVI*Var->UUiq[18])) >> 16;
    Var->Wq[2] -= ((INT_DEVQ*Var->UUiq[7]) - (INT_DEVI*Var->UUiq[17])) >> 16;
    Var->Wq[3] -= ((INT_DEVQ*Var->UUiq[6]) - (INT_DEVI*Var->UUiq[16])) >> 16;
    Var->Wq[4] -= ((INT_DEVQ*Var->UUiq[5]) - (INT_DEVI*Var->UUiq[15])) >> 16;
    Var->Wq[5] -= ((INT_DEVQ*Var->UUiq[4]) - (INT_DEVI*Var->UUiq[14])) >> 16;
    Var->Wq[6] -= ((INT_DEVQ*Var->UUiq[3]) - (INT_DEVI*Var->UUiq[13])) >> 16;
    Var->Wq[7] -= ((INT_DEVQ*Var->UUiq[2]) - (INT_DEVI*Var->UUiq[12])) >> 16;
    Var->Wq[8] -= ((INT_DEVQ*Var->UUiq[1]) - (INT_DEVI*Var->UUiq[11])) >> 16;
    Var->Wq[9] -= ((INT_DEVQ*Var->UUiq[0]) - (INT_DEVI*Var->UUiq[10])) >> 16;
#endif
#endif
}
