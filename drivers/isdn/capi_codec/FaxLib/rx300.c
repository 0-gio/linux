/*============================================================================*\

	RECEIVER PART 300 BAUD Modem   ( mit Frequenzdiskriminator )
	300 Baud MODEM auf 1750Hz +- 100Hz Tr„ger

		0 wird auf 1850Hz bertragen
		1 wird auf 1650Hz bertragen

   created 3.9.96  (mb)

    
   15.7.10  conny
   rx300 entfernt, test300 für internes Fax angepasst

\*============================================================================*/

#include "T30Modem.h"
#include "transmit.h"

/*----- Multiplikator Filterkoeffizienten -----------------------------*/
#define _MULT	 1024
#define MAXSINS 160
#define TXLEN 32

/*----- SIGTHRES 10 --> 20 wg diff CarierDetect   28.1.97 (mb) -----*/
#define _SIG_THRES  10

/*----- Filterkoeffizienten * _MULT = 1024 ------------------------------------*/
#define BP300_A0   1024
#define BP300_A1   -410
#define BP300_A2    847
#define BP300_B0     88

#define TP300_A0   1024
#define TP300_A1  -1821
#define TP300_A2    820
#define TP300_B0      6
#define TP300_B1     11

#if 0
/*=====================================================================*\
		 Test auf Flags
Input:	   sample, Pointer auf freies RAM (vorher memset 0 !!!!)
	   Das aufrufende Programm muss dieses RAM reservieren!!!!!!!
Rckgabe:  Anzahl der registrierten Flags

\*=====================================================================*/
int    rxTest300	 ( long sample, testrx300 *a )
{
	long tmp, DiskriminatorOut;
	int BIT;
    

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
	if( BIT != a->syncbit )
    {
	    if(a->counter < 10 && a->counter > -10) {
            if(!BIT) {	       /*----- war ein langes 6 * 1 bit -----*/
                a->carrflt = 1;	/*--- kein test auf lang - lang -----*/
                a->carriercount++;
            }
            else {
                if(a->carrflt != 1) {	 /*----- kurz auf kurz --*/
                    a->carriercount = 0;
                }
                else { 
                    a->carriercount++;
                }
                a->carrflt = 0;
            }
        }
	    else if(a->counter < 48) 
            a->carriercount = 0;

	    if(BIT)  {
            a->counter =  160;  /*----- 6 * 1 bit high -----*/
		}
	    else  {
            a->counter =   53;  /*----- 2 * 1 bit low -----*/
		}
        a->syncbit = BIT;
    }
	a->counter--;
	return (int) a->carriercount;
}
#endif
#if 0
/*=====================================================================*\
\*=====================================================================*/
void	rx300init	( T3x *tp )
{
    testrx300  *t = tp->baud300;
	memset( t, 0, sizeof( testrx300 ) );
	t->counter = 27;
}
#endif
