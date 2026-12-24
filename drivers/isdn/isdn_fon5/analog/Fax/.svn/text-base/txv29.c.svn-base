/*=====================================================================*\

  Transmitter :

	SIGNALFREQUENZ		1700
	BAUDFREQUENZ		2400
	SAMPLEFREQUENZ		8000

	ohne Start und Stopbits

	QUADBITS  PHASENŽNDERUNG
	 1 0-001       0ø
	 0 0-000      45ø
	 2 0-010      90ø
	 3 0-011     135ø
	 7 0-111     180ø
	 6 0-110     225ø
	 4 0-100     270ø
	 5 0-101     315ø

	 9 1-001       0ø
	 8 1-000      45ø
	 a 1-010      90ø
	 b 1-011     135ø
	 f 1-111     180ø
	 e 1-110     225ø
	 c 1-100     270ø
	 d 1-101     315ø

\*=====================================================================*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "faxcapi.h"
#include "modkerne.h"
#include "globals.h"
#include "txhspeed.h"
#include "fdebug.h"

/*---------------------------------------------------------------------*/
/*----- Phasenkodierung -----------------------------------------------*/
/*---------------------------------------------------------------------*/
#define FILT(a,b,c) txAnalENQ1( bKanal,PCMtab[t9->t[SP][a][Ind]+t9->t[SP][b][LI1]+t9->t[SP][c][LI2] + 4095 ] );\
	SP = ax->nInd[ SP ];
#define FILT0(b,c)  txAnalENQ1( bKanal,PCMtab[t9->t[SP][b][LI1]+t9->t[SP][c][LI2]+4095 ] ); \
	SP = ax->nInd[SP];
#define FILTn(a,b)  txAnalENQ1( bKanal,PCMtab[t9->t[SP][a][Ind]+t9->t[SP][b][LI1]+4095 ] ); \
	 SP = ax->nInd[SP];

/*---------------------------------------------------------------------*/
/*----- PROTOTYPES ----------------------------------------------------*/
/*---------------------------------------------------------------------*/
static	void	 txV29	       ( int bKanal, TXHSPEED *ax, int qBit );
static	void	 tx9600_Scram  ( int bKanal, TXHSPEED *ax, int qBit );

/*=====================================================================*\
\*=====================================================================*/
static	void  txV29    ( int bKanal, TXHSPEED *ax, int qBit )
{
	static unsigned char Phas[8] = {  1, 0,  2,  3, 6, 7, 5, 4 };
	int    TXPHASE, Ind, SP, LI1, LI2;


/*----- ENCODER -------------------------------------------------------*/
	TXPHASE = ( ax->TXOLDPH + Phas[ qBit & 0x07 ] ) & 0x07;
	Ind	= ( qBit & 0x08 ) + TXPHASE;
	ax->TXOLDPH = TXPHASE;

/*---------------------------------------------------------------------*/
	SP  = ax->SINP;
	LI1 = ax->LI1;
	LI2 = ax->LI2;
/*----- 30 Koeff ------------------------------------------------------*/
	if( ax->REMAIN == 0 )
	{ FILT0(    10,  9 );
	  FILT(  3, 13,  6 );
	  FILT(  6, 13,  3 );
	  FILTn( 9, 10 );
	  ax->REMAIN = 2;
	} else if( ax->REMAIN == 1 )
	{ FILT( 1, 11,	8 );
	  FILT( 4, 14,	5 );
	  FILT( 7, 12,	2 );
	  ax->REMAIN = 0;
	} else
	{ FILT( 2, 12,	7 );
	  FILT( 5, 14,	4 );
	  FILT( 8, 11,	1 );
	  ax->REMAIN = 1;
	}

/*---------------------------------------------------------------------*/
	ax->LI2  = LI1;
	ax->LI1  = Ind;
	ax->SINP = SP;
}
/*=====================================================================*\
	Scrambler Polynom x-18 ^ x-23
\*=====================================================================*/
static	void	 tx9600_Scram  ( int bKanal, TXHSPEED *ax, int quad )
{
	unsigned long sc;

/*---------------------------------------------------------------------*/
	sc	     = ax->ScramBuf;
	quad	     = (int) ((( sc >> 14 ) ^ ( sc >> 19 ) ^ quad ) & 0x0f );
	ax->ScramBuf = ( sc << 4 ) |  quad;
	txV29( bKanal, ax, quad );
}
/*=====================================================================*\
	Scrambler Polynom x-18 ^ x-23
\*=====================================================================*/
static	void	 tx7200_Scram  ( int bKanal, TXHSPEED *ax, int tri )
{
	unsigned long sc;
/*---------------------------------------------------------------------*/
	sc	     = ax->ScramBuf;
	tri	     = (int) ((( sc >> 15 ) ^ ( sc >> 20 ) ^ tri ) & 0x07 );
	ax->ScramBuf = ( sc << 3 ) |  tri;
	txV29( bKanal, ax, tri );
}
/*=====================================================================*\
	Trainingsphase
	!! keine breaks notwendig
\*=====================================================================*/
#define MNUM 8
int	tx9600TrainCont 	( int bKanal )
{
	TXHSPEED    ax;

/*---------------------------------------------------------------------*/
	ax = T30pars[bKanal]->ms.th;
	switch( TRAIN_PHASE( bKanal ) )
	{ case 0 : txHighInit( bKanal );
		   ax = T30pars[bKanal]->ms.th;
		   ax.DataLen		  = TRAIN_TCF( bKanal ) ? 140 : 80 * 8; /* 80 -> 100 wegen TNetBox */
		   TRAIN_PHASE( bKanal )  = 1;
		   TXBusy( bKanal )	  = 1;
/*------- 20 msec kein Tr„ger -> 48 SymbolIntervalle ------------------*/
	  case 1 : while( ax.DataLen )
		   { if( txAnalFill( bKanal ) > nMSIZE ) goto RET;
		     ax.DataLen -= txAnalENQ( bKanal, RUHE_FIFO, min( 32, ax.DataLen ) );
		   }
		   TRAIN_PHASE( bKanal ) =   2;
		   ax.DataLen		 = 128;

/*------- 128 Wechsel A/B -----------------------------------------------*/
	  case 2 : while( ax.DataLen )
		   { if( txAnalFill( bKanal ) > nMSIZE ) goto RET;
		     ax.TXOLDPH  = 0; txV29( bKanal, &ax, TRAIN_A );
		     ax.TXOLDPH  = 0; txV29( bKanal, &ax, TRAIN_BA );
		     ax.DataLen -= 2;
		   }
		   ax.ScramBuf		 = 0x02a;
		   TRAIN_PHASE( bKanal ) = 3;
		   ax.DataLen		 = 384;

/*------- 384 SI random Data C/D --------------------------------------*/
	  case 3 : while( ax.DataLen )
		   { if( txAnalFill( bKanal ) > nMSIZE ) goto RET;
		     ax.TXOLDPH = 0;
		     txV29( bKanal, &ax,
			    trainSegV29( &ax.ScramBuf, TRAIN_DA, TRAIN_C ) );
		     ax.DataLen--;
		   }
		   TRAIN_PHASE( bKanal ) = 4;
		   ax.DataLen	   = 48;
		   ax.ScramBuf	   = 0x00l;

/*------- 48 SI scrambled Eggs ----------------------------------------*/
	  case 4 : while( ax.DataLen )
		   { if( txAnalFill( bKanal ) > nMSIZE ) goto RET;
		     tx9600_Scram( bKanal, &ax, 0x0f );
		     ax.DataLen--;
		   }
		   ax.DataLen		 = TRAIN_TCF( bKanal ) ? 3600 : 55;
		   TRAIN_PHASE( bKanal ) = 5;

/*------- TCF 1.5 sec ñ 10% scrambled 0s -> 3600 QUADBITS - 10% -------*/
	  case 5 : while( ax.DataLen )
		   { if( txAnalFill( bKanal ) > nMSIZE ) goto RET;
		     tx9600_Scram( bKanal, &ax, 0x00 );
		     ax.DataLen--;
		   }

/*---------------- Training finished ----------------------------------*/
		   TX_FUNK[bKanal]  = tx9600;
		   TXBusy( bKanal ) = 0;
		   T30pars[bKanal]->ms.th = ax;
		   tx9600( bKanal );
		   return( 0 );
	}

RET:	T30pars[bKanal]->ms.th = ax;
	return( 1 );
}
/*=====================================================================*\
\*=====================================================================*/
int	tx7200TrainCont 	( int bKanal )
{
	TXHSPEED    ax;


/*---------------------------------------------------------------------*/
	ax = T30pars[bKanal]->ms.th;
	switch( TRAIN_PHASE( bKanal ) )
	{ case 0 : txHighInit( bKanal );
		   ax = T30pars[bKanal]->ms.th;
		   ax.DataLen		  = TRAIN_TCF( bKanal ) ? 140 : 80 * 8; /* 80 -> 100 wegen TNetBox */
		   TRAIN_PHASE( bKanal )  = 1;
		   TXBusy( bKanal )	  = 1;

/*------- 20 msec kein Tr„ger -> 48 SymbolIntervalle ------------------*/
	  case 1 : while( ax.DataLen )
		   { if( txAnalFill( bKanal ) > nMSIZE ) goto RET;
		     ax.DataLen -= txAnalENQ( bKanal, RUHE_FIFO, min( 32, ax.DataLen ) );
		   }
		   TRAIN_PHASE( bKanal ) =   2;
		   ax.DataLen		 = 128;

/*------- 128 Wechsel A/B -----------------------------------------------*/
	  case 2 : while( ax.DataLen )
		   { if( txAnalFill( bKanal ) > nMSIZE ) goto RET;
		     ax.TXOLDPH  = 0; txV29( bKanal, &ax, TRAIN_A );
		     ax.TXOLDPH  = 0; txV29( bKanal, &ax, TRAIN_B );
		     ax.DataLen -= 2;
		   }
		   ax.ScramBuf		 = 0x02a;
		   TRAIN_PHASE( bKanal ) = 3;
		   ax.DataLen		 = 384;

/*------- 384 SI random Data C/D --------------------------------------*/
	  case 3 : while( ax.DataLen )
		   { if( txAnalFill( bKanal ) > nMSIZE ) goto RET;
		     ax.TXOLDPH = 0;
		     txV29( bKanal, &ax,
			    trainSegV29( &ax.ScramBuf, TRAIN_D, TRAIN_C ) );
		     ax.DataLen--;
		   }
		   TRAIN_PHASE( bKanal ) = 4;
		   ax.DataLen	   = 48;
		   ax.ScramBuf	   = 0x00l;

/*------- 48 SI scrambled Eggs ----------------------------------------*/
	  case 4 : while( ax.DataLen )
		   { if( txAnalFill( bKanal ) > nMSIZE ) goto RET;
		     tx7200_Scram( bKanal, &ax, 0x07 );
		     ax.DataLen--;
		   }
		   ax.DataLen		 = TRAIN_TCF( bKanal ) ? 3600 : 0;
		   TRAIN_PHASE( bKanal ) = 5;

/*------- TCF 1.5 sec ñ 10% scrambled 0s -> 3600 QUADBITS - 10% --------*/
	  case 5 : while( ax.DataLen )
		   { if( txAnalFill( bKanal ) > nMSIZE ) goto RET;
		     tx7200_Scram( bKanal, &ax, 0x00 );
		     ax.DataLen--;
		   }

/*---------------- Training finished ----------------------------------*/
		   TX_FUNK[bKanal]  = tx7200;
		   TXBusy( bKanal ) = 0;
		   T30pars[bKanal]->ms.th = ax;
		   tx7200( bKanal );
		   return( 0 );
	}

RET:	T30pars[bKanal]->ms.th = ax;
	return( 1 );
}

/*=====================================================================*\
	dequeued DATAqueue
	return : 1 BUSY
		 0 Finished
\*=====================================================================*/
int	tx9600	( int bKanal )
{
	int	qb;
	TXHSPEED  ax;

	ax = T30pars[bKanal]->ms.th;
/*---------------------------------------------------------------------*/
	while( txAnalFill( bKanal ) < nMSIZE )
	{
	   qb = txDataDEQ1( bKanal );
	   if( qb < 0 )
	   { TXBusy( bKanal )  = 0;
	     T30pars[bKanal]->ms.th = ax;
	      return( 0 ); /* finished */
	   }
	   tx9600_Scram( bKanal, &ax, ( qb >> 4 ) );
	   tx9600_Scram( bKanal, &ax,	qb	  );
	}

/*---------------------------------------------------------------------*/
	T30pars[bKanal]->ms.th = ax;
	return( 1 );
}
/*=====================================================================*\
	dequeued DATAqueue
	return : 1 BUSY
		 0 Finished
\*=====================================================================*/
int	tx7200	( int bKanal )
{
	TXHSPEED  ax;
	int	TRIBIT, restBits;

	ax = T30pars[bKanal]->ms.th;

/*---------------------------------------------------------------------*/
	while( txAnalFill( bKanal ) < nMSIZE )
	{
	  if( ax.outBits < 3 )
	  { TRIBIT   = ax.outByte >> 5;
	    restBits = 3 - ax.outBits;

	    ax.outByte = txDataDEQ1( bKanal );
	    if( ax.outByte < 0 )
	    { TXBusy( bKanal )	= 0;
	      T30pars[bKanal]->ms.th = ax;
	      return( 0 ); /* finished */
	    }

	    TRIBIT |= ax.outByte >> ( 8 - restBits );
	    ax.outBits	 = 8 - restBits;
	    ax.outByte <<= restBits;
	    tx7200_Scram( bKanal, &ax, TRIBIT );
	  } else
	  { tx7200_Scram( bKanal, &ax, ax.outByte >> 5 );
	    ax.outBits	-= 3;
	    ax.outByte <<= 3;
	  }
	}

/*---------------------------------------------------------------------*/
	T30pars[bKanal]->ms.th = ax;
	return( 1 );
}
