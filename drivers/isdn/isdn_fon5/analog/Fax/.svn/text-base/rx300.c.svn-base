/*============================================================================*\

	RECEIVER PART 300 BAUD Modem   ( mit Frequenzdiskriminator )
	300 Baud MODEM auf 1750Hz +- 100Hz TrÑger

		0 wird auf 1850Hz Åbertragen
		1 wird auf 1650Hz Åbertragen

   created 3.9.96  (mb)

\*============================================================================*/
#include <stdio.h>
#include <string.h>
#include "faxcapi.h"
#include "rx300.h"
#include "modkerne.h"
#include "fdebug.h"

/*---------------------------------------------------------------------*/
/*----- LOCALS --------------------------------------------------------*/
/*---------------------------------------------------------------------*/
static	int NMODS[] = {  1,  2,  0 };
static	int NUMS [] = { 27, 26, 27 };

/*=====================================================================*\
\*=====================================================================*/
void	rx300	( int bKanal, unsigned char *FIFO, int len )
{
	RX300	a;
	long sample,tmp, DiskriminatorOut;
	int BIT;
    /*----- lokale Kopie -> CACHE -----------------------------------------*/
    a	  = T30pars[bKanal]->ms.r3;
    /*----- a = Var300; -----*/

    /*----- OutDebugRx( FIFO ); -----*/

    /*---------------------------------------------------------- 8 kHz -------*/
    while( len-- )
	{
		sample = revPCMtab[ *FIFO++ ];

	/*----------------------------------------------------- Bandpass -----*/
	tmp = ( BP300_B0*(a.BPx0-a.BPx2) - BP300_A1*a.BPy1 - BP300_A2*a.BPy2 ) >> 10;
	a.BPx2 = a.BPx1;
	a.BPx1 = a.BPx0;
	a.BPx0 = sample;
	a.BPy2 = a.BPy1;
	a.BPy1 = tmp;

	tmp = tmp * sample; /*-- Multiplizierstufe --*/

	/*----------------------------------------------------- Tiefpass -----*/
	DiskriminatorOut =(  TP300_B0 * (tmp + a.TPx2) + TP300_B1 * a.TPx1
			   - TP300_A1 * a.TPy1 - TP300_A2 * a.TPy2 ) >> 10;
	a.TPx2 = a.TPx1;
	a.TPx1 = a.TPx0;
	a.TPy2 = a.TPy1;
	a.TPx0	= tmp;
	a.TPy1	= DiskriminatorOut;

	/*----- debug_Out(DiskriminatorOut); -----*/

	/*---------------------------------------------- Signal Detect ?? ----*/
/*----- 27.1.97   (mb) -----*/
	sample -= a.BPx1;      /*----- nur Differenz zum Vorgaenger -----*/
/*----- ende -----*/

	if(!a.carrier) {
	    if(sample>0) a.carrflt = (4*a.carrflt)/5 + sample;
	    else	 a.carrflt = (4*a.carrflt)/5 - sample;
	    if( a.carrflt > (10*_SIG_THRES))
		{
		a.carrier = 1;
		a.carrflt = 0;
		a.carriercount = 0;
		a.SYNCBIT = DiskriminatorOut > 0;
		a.COUNTER = 27;
		}
	    }
	if((sample < -_SIG_THRES) || (sample>_SIG_THRES)) a.carriercount = 0;
	else a.carriercount++;
	if(a.carriercount > 15)   a.carrier=0;

	/*--------------------------------- Bitwechsel - Synchronistaion -----*/
	BIT = DiskriminatorOut > 0;
	if( BIT != a.SYNCBIT )
	    {
	    if(a.carrier) a.COUNTER =  13;
	    a.SYNCBIT = BIT;
	    }

	/*--------------------------------------------------------------------*/
	--a.COUNTER;
	if( !a.COUNTER )
	    {
	    a.COUNTER = NUMS[  a.MODS ];   /* 26.6666 */
	    a.MODS    = NMODS[ a.MODS ];
	    rxHDLC( &a, bKanal, a.carrier ? BIT : NOSIGNAL );
	    }
	}
    T30pars[bKanal]->ms.r3 = a;
    CARRIER( bKanal ) = (int) ( a.carrier );
}
/*=====================================================================*\
		 Test auf Flags
Input:	   sample, Pointer auf freies RAM (vorher memset 0 !!!!)
	   Das aufrufende Programm muss dieses RAM reservieren!!!!!!!
RÅckgabe:  Anzahl der registrierten Flags

\*=====================================================================*/
int    test300	 ( long sample, TESTRX300 *a )
{
	long tmp, DiskriminatorOut;
	int BIT;

	if( a->anz++ < 12000 ) return 0;

	/*----------------------------------------------------- Bandpass -----*/
	tmp = ( BP300_B0*(a->BPx0-a->BPx2) - BP300_A1*a->BPy1 - BP300_A2*a->BPy2 ) >> 10;
	a->BPx2 = a->BPx1;
	a->BPx1 = a->BPx0;
	a->BPx0 = sample;
	a->BPy2 = a->BPy1;
	a->BPy1 = tmp;

	tmp *= sample; /*-- Multiplizierstufe --*/

	/*----------------------------------------------------- Tiefpass -----*/
	DiskriminatorOut =(  TP300_B0 * (tmp + a->TPx2) + TP300_B1 * a->TPx1
			   - TP300_A1 * a->TPy1 - TP300_A2 * a->TPy2 ) >> 10;
	a->TPx2 = a->TPx1;
	a->TPx1 = a->TPx0;
	a->TPy2 = a->TPy1;
	a->TPx0  = tmp;
	a->TPy1  = DiskriminatorOut;

	/*--------------------------------- Bitwechsel - Synchronistaion -----*/
	BIT = DiskriminatorOut > 0;
	if( BIT != a->SYNCBIT )
	    {
	    if(a->COUNTER < 10 && a->COUNTER > -10) {
		if(!BIT) {	       /*----- war ein langes 6 * 1 bit -----*/
		    a->carrflt = 1;	/*--- kein test auf lang - lang -----*/
		    a->carriercount++;
#ifdef FDEBUG
#ifndef RD_B1
			{char s[100]; sprintf( s, "test300_lang n = %d\n", (int) a->carriercount ); debug_S(s );
			}
#endif
#endif
		    }
		else {
		    if(a->carrflt != 1) {	 /*----- kurz auf kurz --*/
			a->carriercount = 0;
			}
		    else { a->carriercount++;
#ifndef RD_B1
			 debug_S(" test300_2 ");
#endif
			}
		    a->carrflt = 0;
		    }
		}
	    else if(a->COUNTER < 48) a->carriercount = 0;

	    if(BIT)  {
		a->COUNTER =  160;  /*----- 6 * 1 bit high -----*/
		}
	    else  {
		a->COUNTER =   53;  /*----- 2 * 1 bit low -----*/
		}
	    a->SYNCBIT = BIT;
	    }
	a->COUNTER--;
	return (int) a->carriercount;
}
/*=====================================================================*\
\*=====================================================================*/
void	rx300init	( int bKanal  )
{
	RX300 *t = &T30pars[bKanal]->ms.r3;
	T30PARAMS *tp = T30pars[ bKanal ];

	memset( t, 0, sizeof( RX300 ) );
	debug_KS( bKanal, "initRX300\n");
	t->COUNTER = 27;
	t->AGCCNT  = 63;
	t->ACTAGC  = 4096l << 6;
	tp->rxFCSfehler = 0;
}

