/*---------------------------------------------------------------------------*\
*   MODUL	rxvv29.c    Modul: QAM-Routinen  FaxG3 - Receiver  V.29      *
*				   9600 und 7200 baud			     *
    File: rxvv29.h
			    last change:  31.01.1996  by mb
\*---------------------------------------------------------------------------*/
#ifndef RXV29_H
#define RXV29_H


void NOEXPORT rxflt			( long l, RXV29 *);
void NOEXPORT equalizer		( RXV29 *);
void NOEXPORT equalizer09	( RXV29 *Var);
void NOEXPORT Change_EquKoef( RXV29 *);
void NOEXPORT BaudClock		( RXV29 *Var);
int	 NOEXPORT trainSegV29	( unsigned long *scram, int phase1, int phase0 );
long NOEXPORT arcustan		( long x, long y);
extern long NOEXPORT const SinTab360[451];

#define TRN_INIT   -1
#define TRN0	    0
#define TRN1	    1
#define TRN2	    2
#define TRN3	    3
#define TRN4	    4
#define TRN5	    5
#define TRN6	    6
#define TRN7	    7
#define TRNDUMM     8
#define DATAPHASE   9

#define _96	    1
#define _72	    0

/*---------------------------------------------------------------------------*\
Einstellung der Schwellwerte mit differentiellem Carrier-Detector
Signal -6dBmO wird erkannt bei	      CARRIER_LEVEL_ON = 2000 ( -> Fehler Datenphase)
Signal -6dBmO wird sicher erkannt bei CARRIER_LEVEL_ON = 1350
==> 43 dBmO Schwelle bei LEVEL = 19
==> 30 dBmO Schwelle bei LEVEL = 85

Signal -6dBmO kann als OFF erkannt werden bei CARRIER_LEVEL_OFF = 900
==> 48 dBmO Schwelle bei LEVEL = 7

Damits kein Gezappel gibt:   LEVEL_ON > 1.50 * LEVEL_OFF
\*---------------------------------------------------------------------------*/

#define CARRIER_LEVEL_OFF 15		/*----- Schwelle fÅr Carrier aus -----*/
#define CARRIER_COUNT_MAX 15
#define CARRIER_LEVEL_ON  25	    /*- Schwelle fÅr Carrier ein (SIG_AMPL) --*/
#define INIT_INT_AGC_VAL  16384 				 /*----- -----*/

#define _SIG_QUAL_THRES  900000

#define TR3ANZ	   384		    /*----- Anzahl der Symbole fÅr TrainPhas 3 -----*/
#define APPROX	    10
#define TR4ANZ	    48

#define _SWITCH_LRN   100
#define _SWITCH_LRN2  200
#define RSHIFT( val, nShifts, erg )  TASM{  ldl val; xdble; ldc nShifts; lshr; stl erg; }
/*--------------------------------------------------- baudclock defines  -----*/
#define START_PHAS	100
#define B_LANG		  1
#define B_KURZ		  5
#define B_SYNC		  3
#define B_SYNC_ANF	  4
#define B_ANPASSEN	  0
#define B_ANPASSEN_INI	  6
#define B_OFF		  2
#define B_INIT		 -1


/*--------------------------- Filterkoeffizienten 1200Hz Baudclockfilter -----*/
#define BP_A12_0  1024
#define BP_A12_1 -1168
#define BP_A12_2   962
#define BP_B12_0    31
#define BP_B12_1     0
#define BP_B12_2   -31

#endif

