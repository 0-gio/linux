/*=====================================================================*\

	2400 Transmitter :

	SIGNALFREQUENZ		1800
	BAUDFREQUENZ		1200
	SAMPLEFREQUENZ		8000
	FILTERKOEFFIZIENTEN	   7

	ohne Start und Stopbits

	DIBITS	  PHASENŽNDERUNG
	 0  00	      0ø
	 1  01	     90ø
	 2  10	    270ø
	 3  11	    180ø

\*=====================================================================*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "faxcapi.h"
#include "tx2400.h"
#include "modkerne.h"
#include "modbase.h"
#include "globals.h"
#include "sin1800.h"

/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
#define PHASE0		0
#define PHASE90 	1
#define PHASE180	3
#define PHASE270	2

/*---------------------------------------------------------------------*/
/*----- PROTOTYPES ----------------------------------------------------*/
/*---------------------------------------------------------------------*/
#ifndef _ICC
static	void	tx2400_Dibit	      ( TXBASE *ax, int bKanal, int dibit );
#endif
static	void	tx2400_ScramDibit     ( TXBASE *ax, int bKanal, int dibit );

/*=====================================================================*\
\*=====================================================================*/
static	void	tx2400_ScramDibit	( TXBASE *ax, int bKanal, int di )
{
	int    sDi, bit;
	long   sc, mask;

/*---------------------------------------------------------------------*/
	sc   = ax->ScramBuf;
	mask = sc >> 12;

/*---------------------------------------------------------------------*/
	bit   = (int) (( ( ((long) di ) >> 1 )	^ ( sc >> 5 ) ^ ( sc >> 6 ) ^ mask ) & 0x01 );
	mask  = 0;
	if( ( (( sc >> 11 ) ^ bit )
	    & (( sc >>	8 ) ^ bit )
	    & (( sc >>	7 ) ^ bit ) ) & 0x01 ) ax->txScramCnt = 33;
	if( ax->txScramCnt-- <= 0 && !ax->txDeltaCnt )
	{ mask = 1;
	  ax->txScramCnt = ax->txDeltaCnt = 33;
	} else if( ax->txDeltaCnt ) ax->txDeltaCnt--;
	sDi = bit << 1;

/*---------------------------------------------------------------------*/
	bit  = (int)( ( di ^ ( sc >> 4 ) ^ ( sc >> 5 ) ^ mask ) & 0x01 );
	mask = 0;
	if( ( (( sc >> 10 ) ^ bit )
	    & (( sc >>	7 ) ^ bit )
	    & (( sc >>	6 ) ^ bit ) ) & 0x01 ) ax->txScramCnt = 33;
	if( ax->txScramCnt-- <= 0 && !ax->txDeltaCnt )
	{ mask = 0x1000;
	  ax->txScramCnt = ax->txDeltaCnt = 33;
	} else if( ax->txDeltaCnt ) ax->txDeltaCnt--;
	sDi |= bit;

/*---------------------------------------------------------------------*/
	ax->ScramBuf = ((( sc << 2 ) | sDi ) & 0x0fff ) | mask;
	tx2400_Dibit( ax, bKanal, sDi );
}
/*=====================================================================*\

	DIBIT  CHANGE		I	Q
	 00	  0ø	0	1	0
	 01	 90ø	1	0      -1
	 11	180ø	3      -1	0
	 10	270ø	2	0	1

	 TXI / TXQ INDEX
	   -1.0      0
	    0.0      1
	    1.0      2

\*=====================================================================*/
static	void	tx2400_Dibit	 ( TXBASE *ax, int bKanal, int dibit )
{
	unsigned char ob[7];
	short	*lpI, *lpQ;
	int	 loops;
	static	 unsigned char Phas[4] = { 0, 1, 3, 2 };

/*----- Phasenwechsel kodieren ----------------------------------------*/
	ax->TXOLDPH = ( ax->TXOLDPH + Phas[dibit] ) & 0x03;
	switch( ax->TXOLDPH )
	{ case 0 : 
		lpI = (short * )(lp2400cos[ ax->I1 ][ 2 ] + ax->INDEX ); ax->I1 = 2;
		lpQ = (short * )(lp2400sin[ ax->Q1 ][ 1 ] + ax->INDEX ); ax->Q1 = 1;
		break;
	  case 1 :
		lpI = (short * )(lp2400cos[ ax->I1 ][ 1 ] + ax->INDEX ); ax->I1 = 1;
		lpQ = (short * )(lp2400sin[ ax->Q1 ][ 0 ] + ax->INDEX ); ax->Q1 = 0; 
		break;
	  case 2 : 
		lpI = (short * )(lp2400cos[ ax->I1 ][ 0 ] + ax->INDEX ); ax->I1 = 0;
		lpQ = (short * )(lp2400sin[ ax->Q1 ][ 1 ] + ax->INDEX ); ax->Q1 = 1;
		break;
	  case 3 :
	  default:
		lpI = (short * )(lp2400cos[ ax->I1 ][ 1 ] + ax->INDEX ); ax->I1 = 1;
		lpQ = (short * )(lp2400sin[ ax->Q1 ][ 2 ] + ax->INDEX ); ax->Q1 = 2;
		break;
	}

/*----- LOWPASSFILTER und 6 / 7 Modulationen --------------------------*/
	loops = ax->MODS == 1 ? 6 : 7;
	ax->MODS  = ax->MODS == 2 ? 0 : ax->MODS + 1;

	ob[0] = PCMtab[ *lpI++ + *lpQ++ ];
	ob[1] = PCMtab[ *lpI++ + *lpQ++ ];
	ob[2] = PCMtab[ *lpI++ + *lpQ++ ];
	ob[3] = PCMtab[ *lpI++ + *lpQ++ ];
	ob[4] = PCMtab[ *lpI++ + *lpQ++ ];
	ob[5] = PCMtab[ *lpI++ + *lpQ++ ];
	if( loops == 7 )
		ob[6] = PCMtab[ *lpI + *lpQ ];
	ax->INDEX += loops;
	if( ax->INDEX >= MAXIND ) ax->INDEX = 0;

/*----- Enqueue -> ANALOG Queue ---------------------------------------*/
	txAnalENQ( bKanal, ob, loops );
}
/*=====================================================================*\
	Trainingsphase
	!! keine breaks notwendig
\*=====================================================================*/
int	tx2400TrainCont ( int bKanal  )
{
	int	len;
	TXBASE	ax;

	ax = T30pars[bKanal]->ms.tb;

/*---------------------------------------------------------------------*/
	switch( TRAIN_PHASE( bKanal ) )
	{ case 0 : txBaseInit( bKanal );
		   TXBusy( bKanal )	  = 1;
		   ax.DataLen		  = 80;
		   TRAIN_PHASE( bKanal )  = 7;

/*------- 20 msec kein Tr„ger -> 48 SymbolIntervalle ------------------*/
	  case 7 : while( ax.DataLen )
		   { if( txAnalFill( bKanal ) > nMSIZE ) goto RET;
		     ax.DataLen -= txAnalENQ( bKanal, RUHE_FIFO, min( 32, ax.DataLen ) );
		   }
		   ax.DataLen		  = 185 * 8; /* 185 msec Tr„ger */
		   TRAIN_PHASE( bKanal )  = 1;

/*------- 185..200 ms unmodulierter Tr„ger 1800 Hertz -----------------*/
	  case 1 : while( ax.DataLen )
		   { if( txAnalFill( bKanal ) > nMSIZE ) goto RET;
		     len = MAXSIN1800 > ax.DataLen ? ax.DataLen : MAXSIN1800;
		     if( txAnalQFree( bKanal ) < len ) goto RET;
		     ax.DataLen -= txAnalENQ( bKanal, sin1800, len );
		   }
		   TRAIN_PHASE( bKanal ) = 2;
		   ax.DataLen		 = 20 * 8;

/*------- 20..25 ms kein Tr„ger ---------------------------------------*/
	  case 2 : while( ax.DataLen )
		   { if( txAnalFill( bKanal ) > nMSIZE ) goto RET;
		     ax.DataLen -= txAnalENQ( bKanal, RUHE_FIFO, min( 32, ax.DataLen ) );
		   }
		   TRAIN_PHASE( bKanal ) = 3;
		   ax.DataLen	= 50;

/*------- 50 SI Phasenwechsel von 180ø ----------------------------------*/
	  case 3 : while( ax.DataLen )
		   { if( txAnalFill( bKanal ) > nMSIZE ) goto RET;
		     tx2400_Dibit( &ax, bKanal, 0x03 );
		     ax.DataLen--;
		   }
		   txBaseScramblerInit( &ax );
		   TRAIN_PHASE( bKanal )  = 4;
		   ax.DataLen	 = 1074;

/*------- 1074 SI Phasenwechsel von 0ø + 180ø -------------------------*/
	  case 4 : while( ax.DataLen )
		   { if( txAnalFill( bKanal )  > nMSIZE ) goto RET;
		     tx2400_Dibit( &ax, bKanal,
			 trainSeg4( &ax.ScramBuf, PHASE180, PHASE0 ) );
		     ax.DataLen--;
		   }
		   TRAIN_PHASE( bKanal ) = 5;
		   ax.DataLen	= 8;

/*------- 8 SI scrambled Eggs -----------------------------------------*/
	  case 5 : while( ax.DataLen )
		   { if( txAnalFill( bKanal ) > nMSIZE ) goto RET;
		     tx2400_ScramDibit( &ax, bKanal, 0x03 );
		     ax.DataLen--;
		   }
		   ax.DataLen	= TRAIN_TCF( bKanal ) ? 1700 : 0;
		   TRAIN_PHASE( bKanal ) = 6;

/*------- TCF 1.5 sec ñ 10% scrambled 0s -> ~1800 DIBITs---------------*/
	  case 6 : while( ax.DataLen )
		   { if( txAnalFill( bKanal ) > nMSIZE ) goto RET;
		     tx2400_ScramDibit( &ax, bKanal, 0x00 );
		     ax.DataLen--;
		   }

/*---------------- Training finished ----------------------------------*/
		   TX_FUNK[bKanal] = tx2400;
		   TXBusy( bKanal )  = 0;
		   T30pars[bKanal]->ms.tb = ax;
		   return( 0 );
	}

/*---------------------------------------------------------------------*/
RET :	T30pars[bKanal]->ms.tb = ax;
	return( 99 );
}
/*=====================================================================*\
	dequeued DATAqueue
	return : 1 BUSY
		 2 IRQ Queue voll
\*=====================================================================*/
int	tx2400	( int bKanal )
{
	TXBASE ax;

/*---------------------------------------------------------------------*/
	ax = T30pars[bKanal]->ms.tb;
	while( txAnalFill( bKanal ) < nMSIZE )
	{
	  if( ax.outBits <= 0 )
	  { ax.outByte = txDataDEQ1( bKanal );
	    if( ax.outByte < 0 )
	    { TXBusy( bKanal ) = 0;
	      T30pars[bKanal]->ms.tb = ax;
	      return( 0 ); /* finished */
	    }
	    ax.outBits = 8;
	  }
	  tx2400_ScramDibit( &ax, bKanal, ax.outByte >> 6 );
	  ax.outByte <<= 2;
	  ax.outBits  -= 2;
	}

/*---------------------------------------------------------------------*/
	T30pars[bKanal]->ms.tb = ax;
	return( 1 );
}
