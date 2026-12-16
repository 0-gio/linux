#if defined(__linux__)
#include <linux/string.h>
#else
#include <string.h>
#endif
/*--- #include <math.h> ---*/

#include "fdebug.h"

#include "modutil.h"

/*---------------------------------------------------------------------------*\
  last changes:  21.8.97   1200 Hz Filter auf grosse Bandbreite gestellt !!
\*---------------------------------------------------------------------------*/

/*----- _PhiReSync maximaler messwert war 50 !!!! -----*/
#define _PhiReSync  60

/*---------------------------------------------------------------------------*\
######################################### Integer ##############################
\*---------------------------------------------------------------------------*/
/*----- Bandbreite auf 19 symbole angepasst -----*/
#define BP_IntA12_1 (int)(-1.02749f*1024.0f)
#define BP_IntA12_2 (int)( 0.72654f*1024.0f)

/* //////#define _IntFilterKorr2400 10	     wert > 0 !! default = 10-----*/

/* #define _IntFilterKorr2400 16 	----- wert > 0 !! default = 10-----*/
#define _IntFilterKorr2400 5	     /*- wert fr neuen filter typ 6 Fg=xxx -*/

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int BaudFilter2400(BAUD2400 *Var, int I,int Q ) {

int x,y;

/*---------------------------------------------- Bandpaá Filter 1200 Hz -----*/

    x = BP_IntA12_1 * Var->BCLK[1] + BP_IntA12_2  * Var->BCLK[0];  /*----- real -----*/
    x = x/1024;
    Var->BCLK[2] = I/128 - x;	/*----- Pegelanpassung mit shiften -----*/

    x = BP_IntA12_1 * Var->BCLK[4] + BP_IntA12_2 * Var->BCLK[3];  /*----- imag -----*/
    x = x/1024;
    Var->BCLK[5] = Q/128  - x;

    x = (Var->BCLK[2] - Var->BCLK[0]) / 4;	      /*----- Output berechnen -----*/
    y = (Var->BCLK[5] - Var->BCLK[3]) / 4;

    memcpy(Var->BCLK,Var->BCLK+1,5*sizeof(int));	 /*----- shiften -----*/

    /*----------------------- 2400 Hz extrahieren mit komplexem Empf„nger-----*/
    return( (x*x + y*y) >> 8 );
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void BaudClock2400(BAUD2400 *Var, int x) {
   int y;
   int index;
#ifdef _SOLO
static int kkkcounter = 0;
#endif

/*--------------------------- 2400 Hz extrahieren mit komplexem Empf„nger-----*/
    index = (Var->Bclk_count*24)%80;
    Var->Bclk_I_19 += (x * (SinTab80[ index ]))>>12;
    Var->Bclk_Q_19 += (x * (CosTab80[ index ]))>>12;

    Var->Bclk_count++;

/*----------------------------------------------------------- Auswertung-----*/
    if(Var->Bclk_count	> 19) { 		/*----- neuer BCLKIQ ?? -----*/

	/*---------------------------------- gleitende Filterung von I,Q -----*/
	Var->Bclk_I = (15 * Var->Bclk_I   + Var->Bclk_I_19)/16;
	Var->Bclk_Q = (15 * Var->Bclk_Q   + Var->Bclk_Q_19)/16;

	/*--------------------------------- Winkelberechnung I,Q,I19,Q19 -----*/
	/*----- x = (long)XYtoPHI(Var->Bclk_I_19, Var->Bclk_Q_19); -----*/
	y = (int)XYtoPHI(Var->Bclk_I, Var->Bclk_Q);

	/*----- x=labs(x-y); -----*/
	/*-------------------------------------- Baudclock Resyncen ???? -----*/
	/*----- if(x > _PhiReSync && x < 360 - _PhiReSync) { -----*/
	    /*----- TRACE2("BclkResync dPHI=%ld\n",x); -----*/
	    /*----- Var->Bclk_I = Var->Bclk_I_19; -----*/
	    /*----- Var->Bclk_Q = Var->Bclk_Q_19; -----*/
	    /*----- Var->tAbtast = (long)(_IntFilterKorr2400 + (360 - y)/6); -----*/
	    /*----- y = (long)XYtoPHI(Var->Bclk_I_19, Var->Bclk_Q_19); -----*/
	    /*----- } -----*/

/*----- TRACE3(" phi19 = %ld\n",x,y); -----*/

	/*-------------------------------------- Baudclock locken ------------*/
	if( !Var->locked ) {		   /*----- Baudclock locking -----*/
	    /* TRACE2("\tBaudclock(): Phi = %ld\n",y); */
	    Var->locked = 1;
	    Var->tAbtast = (_IntFilterKorr2400 + (360 - y)/6); /*----- naechster Sample -----*/
	    TRACE2("tAbtast=%d\n",Var->tAbtast);
	    TRACE2("Signal = %d\n",Var->SigAmpl/20);
	    if(Var->SigAmpl) Var->AGC_Val = (100*75000)/Var->SigAmpl;
	    TRACE2("AGC_Val = %d\n",Var->AGC_Val);
	    }
	/*------------------------------------- Baudclock nachregeln ??! -----*/
	else {
	    x =( _IntFilterKorr2400 + (360 - y)/ 6);
	    if((Var->tAbtast - x) >  30)  x+=60;  /*----- Absch grosse Aenderung -----*/
	    if((Var->tAbtast - x) < -30)  x-=60;

	    x -= Var->tAbtast;	       /*----- Zeitdifferenz (Regelabweichung) -----*/
#if 0
   if( x<-18 || x > 18) TRACE1("H„??bclk");
#endif
	    if	    (x<-1)  Var->tAbtast -= 2;
	    else if (x> 1)  Var->tAbtast += 2;
	    else	    Var->tAbtast += x;

#ifdef _SOLO
if	(x<-1)	kkkcounter -= 2;
else if (x> 1)	kkkcounter += 2;
else		kkkcounter += x;
TRACE_BOX3("bclk %3.3d",kkkcounter,3);
#endif

	    }
	Var->Bclk_count = 0;
	Var->Bclk_I_19 = 0;
	Var->Bclk_Q_19 = 0;
	}
}
