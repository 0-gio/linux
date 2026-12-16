/*=====================================================================*\

	4800 Transmitter :

	SIGNALFREQUENZ		1800
	BAUDFREQUENZ		1600
	SAMPLEFREQUENZ		8000
	FILTERKOEFFIZIENTEN	   7

	ohne Start und Stopbits

	TRIBITS  PHASENŽNDERUNG
	 1 001	     0ø
	 0 000	    45ø
	 2 010	    90ø
	 3 011	   135ø
	 7 111	   180ø
	 6 110	   225ø
	 4 100	   270ø
	 5 101	   315ø

\*=====================================================================*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "faxcapi.h"
#include "tx4800.h"
#include "modkerne.h"
#include "modbase.h"
#include "globals.h"
#include "fdebug.h"
#include "sin1800.h"

/*---------------------------------------------------------------------*/
/*----- Phasenkodierung -----------------------------------------------*/
/*---------------------------------------------------------------------*/
#define PHASE0		 1
#define PHASE45 	 0
#define PHASE90 	 2
#define PHASE135	 3
#define PHASE180	 7
#define PHASE225	 6
#define PHASE270	 4
#define PHASE315	 5

/*---------------------------------------------------------------------*/
/*----- PROTOTYPES ----------------------------------------------------*/
/*---------------------------------------------------------------------*/
static	void	tx4800_Tribit	     ( int bKanal, TXBASE *ax, int tribit );
static	void	tx4800_ScramTribit   ( int bKanal, TXBASE *ax, int tribit );

/*=====================================================================*\

	TRIBIT	CHANGE		I	Q
	 001	   0ø	1	1	0
	 000	  45ø	0	1      -1
	 010	  90ø	2	0      -1
	 011	 135ø	3      -1      -1
	 111	 180ø	7      -1	0
	 110	 225ø	6      -1	1
	 100	 270ø	4	0	1
	 101	 315ø	5	1	1

	 TXI / TXQ INDEX
	   -1.0      0
	   -0.7      1
	    0.0      2
	    0.7      3
	    1.0      4

\*=====================================================================*/
static	void tx4800_Tribit    ( int bKanal, TXBASE *ax, int tribit )
{
	static	 unsigned char Phas[8] = {  1,	0,  2,	3,  6,	7,  5,	4 };
	int	 AP;

/*----- Phasenwechsel kodieren ----------------------------------------*/
	AP = ( ax->TXOLDPH + Phas[ tribit ]  ) & 0x07;
	txAnalENQ( bKanal, T48[ ax->SINP ][AP][ax->TXOLDPH], 5 );
	ax->SINP = ( ax->SINP + 1 ) & 0x07;
	ax->TXOLDPH = AP;
}
/*=====================================================================*\
	Scrambler   1 + x-6 + x-7	-> identisch mit 2400 BAUD
	ScramBuf bei Entry

	 123456789012x	x : 1 Guard 32 angeschlagen
	 2109876543210	BitPos
\*=====================================================================*/
static	void	tx4800_ScramTribit  ( int bKanal, TXBASE *ax, int tri )
{
	int	bit, mask, sTri;
	long	sc;

/*---------------------------------------------------------------------*/
	sc   = ax->ScramBuf;
	mask = (int)( sc >> 12 );
/*---------------------------------------------------------------------*/
	bit   = (int)(( ( ((long) tri ) >> 2 )	^ ( sc >> 5 ) ^ ( sc >> 6 ) ^ mask ) & 0x01 );
	mask  = 0;
	if( ( (( sc >> 11 ) ^ bit )
	    & (( sc >>	8 ) ^ bit )
	    & (( sc >>	7 ) ^ bit ) ) & 0x01 ) ax->txScramCnt = 33;
	if( ax->txScramCnt-- <= 0 && !ax->txDeltaCnt )
	{ mask = 1;
	  ax->txScramCnt = ax->txDeltaCnt = 33;
	} else if( ax->txDeltaCnt ) ax->txDeltaCnt--;
	sTri  = bit << 2;

/*---------------------------------------------------------------------*/
	bit   = (int) (( ( ((long) tri) >> 1 )	^ ( sc >> 4 ) ^ ( sc >> 5 ) ^ mask ) & 0x01 );
	mask  = 0;
	if( ( (( sc >> 10 ) ^ bit )
	    & (( sc >>	7 ) ^ bit )
	    & (( sc >>	6 ) ^ bit ) ) & 0x01 ) ax->txScramCnt = 33;

	if( ax->txScramCnt-- <= 0 &&  !ax->txDeltaCnt )
	{ mask = 1;
	  ax->txScramCnt = ax->txDeltaCnt = 33;
	} else if( ax->txDeltaCnt ) ax->txDeltaCnt--;
	sTri |= bit << 1;

/*---------------------------------------------------------------------*/
	bit  = (int) (( tri ^ ( sc >> 3 ) ^ ( sc >> 4 ) ^ mask ) & 0x01 );
	mask = 0;
	if( ( (( sc >>	9 ) ^ bit )
	    & (( sc >>	6 ) ^ bit )
	    & (( sc >>	5 ) ^ bit ) ) & 0x01 ) ax->txScramCnt = 33;
	if( ax->txScramCnt-- <= 0 && !ax->txDeltaCnt )
	{ mask = 0x1000;
	  ax->txScramCnt = ax->txDeltaCnt = 33;
	} else if( ax->txDeltaCnt ) ax->txDeltaCnt--;
	sTri |= bit;

/*---------------------------------------------------------------------*/
	ax->ScramBuf = ((( sc << 3 ) | sTri ) & 0x0fff ) | mask;
	tx4800_Tribit( bKanal, ax, sTri );
}
/*=====================================================================*\
	Trainingsphase
\*=====================================================================*/
int	tx4800TrainCont 	( int bKanal )
{
	int	  len;
	TXBASE	  ax;

/*---------------------------------------------------------------------*/
	ax = T30pars[bKanal]->ms.tb;
	switch( TRAIN_PHASE( bKanal ) )
	{ case 0 : txBaseInit( bKanal );
		   TXBusy( bKanal )	 = 1;
		   ax.DataLen		 = 80;
		   TRAIN_PHASE( bKanal ) = 7;

/*------- 20 msec kein Tr„ger -> 48 SymbolIntervalle ------------------*/
	  case 7 : while( ax.DataLen )
		   { if( txAnalFill( bKanal ) > nMSIZE ) goto RET;
		     ax.DataLen -= txAnalENQ( bKanal, RUHE_FIFO, min( 32, ax.DataLen ) );
		   }
		   ax.DataLen		 = 8 * 193; /* 185..200 msec Tr„ger */
		   TRAIN_PHASE( bKanal ) = 1;

/*------- 185..200 ms unmodulierter Tr„ger 1800 Hz --------------------*/
	  case 1 : while( ax.DataLen )
		   { if( txAnalFill( bKanal ) > nMSIZE ) goto RET;
		     len = MAXSIN1800 > ax.DataLen ? ax.DataLen : MAXSIN1800;
		     /* if( txAnalQFree( bKanal ) < len ) goto RET; */
		     txAnalENQ( bKanal, sin1800, len );
		     ax.DataLen -= len;
		   }
		   TRAIN_PHASE( bKanal ) = 2;
		   ax.DataLen		 = 22 * 8;

/*------- 20..25 ms kein Tr„ger ---------------------------------------*/
	  case 2 : while( ax.DataLen )
		   { if( txAnalFill( bKanal ) > nMSIZE ) goto RET;
		     ax.DataLen -= txAnalENQ( bKanal, RUHE_FIFO, min( 32, ax.DataLen ) );
		   }
		   TRAIN_PHASE( bKanal ) =  3;
		   ax.DataLen		 = 50;

/*------- 50 SI Phasenwechsel von 180ø ----------------------------------*/
	  case 3 : while( ax.DataLen )
		   { if( txAnalFill( bKanal ) > nMSIZE ) goto RET;
		     tx4800_Tribit( bKanal, &ax, PHASE180 );
		     ax.DataLen--;
		   }
		   txBaseScramblerInit( &ax );
		   TRAIN_PHASE( bKanal ) = 4;
		   ax.DataLen		 = 1074;

/*------- 1074 SI Phasenwechsel von 0ø + 180ø -------------------------*/
	  case 4 : while( ax.DataLen )
		   { if( txAnalFill( bKanal ) > nMSIZE ) goto RET;
		     tx4800_Tribit( bKanal, &ax,
			    trainSeg4( &ax.ScramBuf, PHASE180, PHASE0 ) );
		     ax.DataLen--;
		   }
		   TRAIN_PHASE( bKanal ) = 5;
		   ax.DataLen	   = 8;

/*------- 8 SI scrambled Eggs -----------------------------------------*/
	  case 5 : while( ax.DataLen )
		   { if( txAnalFill( bKanal ) > nMSIZE ) goto RET;
		     tx4800_ScramTribit( bKanal, &ax, 0x07 );
		     ax.DataLen--;
		   }
		   ax.DataLen	   = TRAIN_TCF( bKanal ) ? 2400 : 0;
		   TRAIN_PHASE( bKanal ) = 6;

/*------- TCF 1.5 sec ñ 10% scrambled 0s -> ~2400 TRIBITS -------------*/
	  case 6 : while( ax.DataLen )
		   { if( txAnalFill( bKanal ) > nMSIZE ) goto RET;
		     tx4800_ScramTribit( bKanal, &ax, 0x00 );
		     ax.DataLen--;
		   }

/*---------------- Training finished ----------------------------------*/
		   if( TRAIN_TCF( bKanal ) )
		   { TX_FUNK[bKanal]  =  NULL;
		     TXBusy( bKanal ) = 0;
		   } else
		   { TX_FUNK[bKanal] = tx4800;
		   }
		   T30pars[bKanal]->ms.tb = ax;
		   return( 0 );
	}

RET:	T30pars[bKanal]->ms.tb = ax;
	return( 1 );
}
/*=====================================================================*\
	dequeued DATAqueue
	return : 1 BUSY
		 0 Finished
\*=====================================================================*/
int	tx4800	( int bKanal )
{
	int	TRIBIT, restBits;
	TXBASE	ax;

	ax = T30pars[bKanal]->ms.tb;

/*---------------------------------------------------------------------*/
	while( txAnalFill( bKanal )  < nMSIZE )
	{
	  if( ax.outBits < 3 )
	  { TRIBIT   = ax.outByte >> 5;
	    restBits = 3 - ax.outBits;

	    ax.outByte = txDataDEQ1( bKanal );
	    if( ax.outByte < 0 )
	    { TXBusy( bKanal )	= 0;
debug_S( "48" );
	      T30pars[bKanal]->ms.tb = ax;
	      return( 0 ); /* finished */
	    }

	    TRIBIT |= ax.outByte >> ( 8 - restBits );
	    ax.outBits	 = 8 - restBits;
	    ax.outByte <<= restBits;
	    tx4800_ScramTribit( bKanal, &ax, TRIBIT );
	  } else
	  { tx4800_ScramTribit( bKanal, &ax, ax.outByte >> 5 );
	    ax.outBits	-= 3;
	    ax.outByte <<= 3;
	  }
	}
/*---------------------------------------------------------------------*/
	T30pars[bKanal]->ms.tb = ax;
	return( 1 );
}
