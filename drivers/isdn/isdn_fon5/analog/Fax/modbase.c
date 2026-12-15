/*=====================================================================*\

	Sinus Cosinus Tabellen fÅr 2400 / 4800 Baud Receiver

	TrÑgerfrequenz 1800 Hertz
	Abtastfrequenz 8000 Hertz
	Amplitudenmultiplikator Sinus Cosinus 512
	mit 20 Zwischenwerten

	siehe Include File [ wir durch gentab generiert ]

\*=====================================================================*/
#include	<stdio.h>
#include	<string.h>
#include	"faxcapi.h"
#include	"modkerne.h"
#include	"modbase.h"
#include	"rxbase.h"

/*=====================================================================*\
	Berechnet Zufallszahlenfolge 3 Bit laut Trainingsegment 4
	Scrambler   1 + x-6 + x-7

	Der Scrambler mu· vor dem 1. Aufruf mit 0x03c vorbesetzt
	werden !

\*=====================================================================*/
int	trainSeg4	( long *scram, int phase1, int phase0  )
{
	long di;
	di = ( 0x07 ^ ( *scram >> 4 ) ^ ( *scram >> 3 )) & 0x07;
	*scram = ( *scram << 3 ) | di;
	return( di & 0x04 ? phase1 : phase0 );
}
/*=====================================================================*\
	Scrambler Vorbesetzung fÅr Trainingssegment 4
	Bitposition x- 2.1098.7654.3210
	Wert	       0.0000.0011.1100  0x3c
\*=====================================================================*/
void	txBaseScramblerInit   ( TXBASE *ax )
{
	ax->ScramBuf = 0x03c;
	ax->txScramCnt = 33;
	ax->txDeltaCnt = 0;
}
/*=====================================================================*\
	Initialisieren der Variablen
\*=====================================================================*/
void	txBaseInit	     ( int bKanal )
{
#if 1
	TXBASE *t = &T30pars[bKanal]->ms.tb;

	memset( t, 0, sizeof( TXBASE ) );
	t->I1	= 1;
	t->COSP = 10;
	txBaseScramblerInit( t );
#endif
}
