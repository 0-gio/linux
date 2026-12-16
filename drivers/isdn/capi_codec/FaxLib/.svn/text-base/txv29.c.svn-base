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
//#include <stdio.h>
//#include <string.h>
//#include <stdlib.h>
//#include "t38.h"
//
//#include "RevByte.h"
//#include "transmit.h"
//#include "t30.h"
//#include "txhspeed.h"
//#include "rxv29.h"


#include "T30Modem.h"
#include "txhspeed.h"

/*---------------------------------------------------------------------*/
/*----- Phasenkodierung -----------------------------------------------*/
/*---------------------------------------------------------------------*/
#define FILT(a,b,c) txAnalENQshort( tp, t9->t[SP][a][Ind] + t9->t[SP][b][LI1]+t9->t[SP][c][LI2] );SP = ( SP+1 ) % 80;
#define FILT0(b,c)  txAnalENQshort( tp, t9->t[SP][b][LI1] + t9->t[SP][c][LI2] ); SP = ( SP+1 ) % 80;
#define FILTn(a,b)  txAnalENQshort( tp, t9->t[SP][a][Ind] + t9->t[SP][b][LI1] ); SP = ( SP+1 ) % 80;

/*---------------------------------------------------------------------*/
/*----- PROTOTYPES ----------------------------------------------------*/
/*---------------------------------------------------------------------*/
static	void	 txV29	       ( T3x *tp, TXHSPEED *ax, int qBit );
static	void	 tx9600_Scram  ( T3x *tp, TXHSPEED *ax, int qBit );
static	void	 tx7200_Scram  ( T3x *tp, TXHSPEED *ax, int tri );
//void infomsg( char const *s, ... );

/*=====================================================================*\
dequeued DATAqueue
return : 1 BUSY
0 Finished
\*=====================================================================*/
static void	tx9600	( T3x *tp )
{
	int	qb;
	TXHSPEED  *ax = &tp->ms.txh;
	int bTxDataQFilled	= 1;

	/*---------------------------------------------------------------------*/
	while( ( AQDataFILL(tp) < AQ_SETPOINT ) && bTxDataQFilled )
	{
		qb = TXDataDEQ1( tp );
		if( qb < 0 )
		{
			bTxDataQFilled	= 0;

			infomsg( "tx9600(): " );
			TxRate_OnTxDataQEmpty( tp );
			return;
			
//if( AQDataFILL(tp) > 256 ) return;
		}
		tx9600_Scram( tp, ax, ( qb >> 4 ) );
		tx9600_Scram( tp, ax,	qb	  );
	}
}


/*=====================================================================*\
dequeued DATAqueue
return : 1 BUSY
0 Finished
\*=====================================================================*/
#if 0
static void	tx9600_orig	( T3x *tp )
{
	int	qb;
	TXHSPEED  *ax = &tp->ms.txh;
int info = 0;

	/*---------------------------------------------------------------------*/
	while( AQDataFILL(tp) < AQ_SETPOINT )
	{
		qb = TXDataDEQ1( tp );
		if( qb < 0 )
		{
			if( tp->TX_SIGEND || tp->numRCP >= 3 )
			{
				tp->txFUNC = NULL;
				for( qb = 0; qb < 20 * 8; qb++ ) txAnalENQshort( tp, 0 );
				infomsg("V29 Finished" );
				tp->ModemTXBusy = 0;
				return;
			}
			if( AQDataFILL(tp) > 256 ) return;
			if( !info )
			{
				infomsg( "<<<V29 %d>>>", AQDataFILL(tp)  );
				info = 1;
			}
		}
		tx9600_Scram( tp, ax, ( qb >> 4 ) );
		tx9600_Scram( tp, ax,	qb	  );
	}
}
#endif
/*=====================================================================*\
dequeued DATAqueue
return : 1 BUSY
0 Finished
\*=====================================================================*/
static void tx7200	( T3x *tp )
{
	TXHSPEED  *ax = &tp->ms.txh;
	int	TRIBIT, restBits;
	int bTxDataQFilled	= 1;


	/*---------------------------------------------------------------------*/
	while( ( AQDataFILL(tp) < AQ_SETPOINT ) && bTxDataQFilled )
	{
		if( ax->outBits < 3 )
		{
			TRIBIT   = ax->outByte >> 5;
			restBits = 3 - ax->outBits;

			ax->outByte = TXDataDEQ1( tp );
			if( ax->outByte < 0 )
			{

				bTxDataQFilled	= 0;

				TxRate_OnTxDataQEmpty( tp );

				//if( AQDataFILL(tp) > 256 ) return;
				ax->outByte &= 0x0ff;
			}
			TRIBIT |= ax->outByte >> ( 8 - restBits );
			ax->outBits	 = 8 - restBits;
			ax->outByte <<= restBits;
			tx7200_Scram( tp, ax, TRIBIT );
		} else
		{
			tx7200_Scram( tp, ax, ax->outByte >> 5 );
			ax->outBits	-= 3;
			ax->outByte <<= 3;
		}
	}
}

/*=====================================================================*\
\*=====================================================================*/
static	void  txV29    ( T3x *tp, TXHSPEED *ax, int qBit )
{
	static unsigned char Phas[8] = {  1, 0,  2,  3, 6, 7, 5, 4 };
	int    TXPHASE, Ind, SP, LI1, LI2;
	T96TAB *t9 = ( T96TAB *)tp->pTxTab_V29_V14;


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
	{
		FILT0(    10,  9 );
		FILT(  3, 13,  6 );
		FILT(  6, 13,  3 );
		FILTn( 9, 10 );
		ax->REMAIN = 2;
	} else if( ax->REMAIN == 1 )
	{
		FILT( 1, 11,	8 );
		FILT( 4, 14,	5 );
		FILT( 7, 12,	2 );
		ax->REMAIN = 0;
	} else
	{
		FILT( 2, 12,	7 );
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
static	void	 tx9600_Scram  ( T3x *tp, TXHSPEED *ax, int quad )
{
	unsigned long sc;

	/*---------------------------------------------------------------------*/
	sc	     = ax->ScramBuf;
	quad	     = (int) ((( sc >> 14 ) ^ ( sc >> 19 ) ^ quad ) & 0x0f );
	ax->ScramBuf = ( sc << 4 ) |  quad;
	txV29( tp, ax, quad );
}
/*=====================================================================*\
Scrambler Polynom x-18 ^ x-23
\*=====================================================================*/
static	void	 tx7200_Scram  ( T3x *tp, TXHSPEED *ax, int tri )
{
	unsigned long sc;
	/*---------------------------------------------------------------------*/
	sc	     = ax->ScramBuf;
	tri	     = (int) ((( sc >> 15 ) ^ ( sc >> 20 ) ^ tri ) & 0x07 );
	ax->ScramBuf = ( sc << 3 ) |  tri;
	txV29( tp, ax, tri );
}
/*=====================================================================*\
Trainingsphase
!! keine breaks notwendig
\*=====================================================================*/
#define MNUM 8
#define RUHE_FIFO_SIZE 64
void txV29_9600_7200_Train 	( T3x *tp )
{
	TXHSPEED    *ax = &tp->ms.txh;
	short	RUHE_FIFO[ RUHE_FIFO_SIZE ];
	int toSend;
	
	int usedBaudRate	= tp->pModemFactory->pCurr->rate;

	/*---------------------------------------------------------------------*/
	switch( tp->TRAIN_PHASE )
	{
	case 0 :
		txHighInit( tp );
		generateTXv29Tab( tp );
		//ax->DataLen		  = tp->TRAIN_TCF ? 140 : 80 * 8; /* 80 -> 100 wegen TNetBox */
		ax->DataLen		  = 75 * 8; /* 75 ms warten*/
		tp->TRAIN_PHASE  = 1;
		infomsg( "TrainPhase 1 %d Baud\n", usedBaudRate );

/*------- 20 msec kein Tr„ger -> 48 SymbolIntervalle ------------------*/
	case 1 :
		memset( RUHE_FIFO, 0, sizeof( RUHE_FIFO ));
		while( ax->DataLen > 0 )
		{
			if( AQDataFILL(tp) > AQ_SETPOINT ) 
				//return 1;
				return;
			toSend = ax->DataLen;
			if(toSend > RUHE_FIFO_SIZE)
				toSend = RUHE_FIFO_SIZE;
			txAnalENQ( tp, RUHE_FIFO, toSend );
			ax->DataLen -= toSend;
		}
		tp->TRAIN_PHASE =   2;
		ax->DataLen		 = 128;
/*------- 128 Wechsel A/B -----------------------------------------------*/
	case 2 :
		while( ax->DataLen )
		{
			if( AQDataFILL(tp) > AQ_SETPOINT ) 
				//return 1;
				return;
			ax->TXOLDPH  = 0; txV29( tp, ax, TRAIN_A );
			ax->TXOLDPH  = 0; txV29( tp, ax, usedBaudRate == 9600 ? TRAIN_BA : TRAIN_B );
			ax->DataLen -= 2;
		}
		ax->ScramBuf		 = 0x02a;
		tp->TRAIN_PHASE = 3;
		ax->DataLen		 = 384;

/*------- 384 SI random Data C/D --------------------------------------*/
	case 3 :
		while( ax->DataLen )
		{
			if( AQDataFILL(tp) > AQ_SETPOINT ) 
				//return 1;
				return;
			ax->TXOLDPH = 0;
			txV29( tp, ax,
				trainSegV29( &ax->ScramBuf, usedBaudRate == 9600 ? TRAIN_DA : TRAIN_D, TRAIN_C ) );
			ax->DataLen--;
		}
		tp->TRAIN_PHASE = 4;
		ax->DataLen	   = 48;
		ax->ScramBuf	   = 0x00l;

/*------- 48 SI scrambled Eggs ----------------------------------------*/
	case 4 :
		while( ax->DataLen )
		{
			if( AQDataFILL(tp) > AQ_SETPOINT ) 
				//return 1;
				return;
			if( usedBaudRate == 9600 )	
				tx9600_Scram( tp, ax, 0x0f );
			else
				tx7200_Scram( tp, ax, 0x07 );
			ax->DataLen--;
		}

			ax->DataLen		 = tp->TRAIN_TCF ? 3600 : 55; // hier 0 für 7200


		tp->TRAIN_PHASE = 5;
		//if( tp->TRAIN_TCF ) infomsg( "TCFTraining" );

/*------- TCF 1.5 sec ñ 10% scrambled 0s -> 3600 QUADBITS - 10% -------*/
	case 5 :
		while( ax->DataLen )
		{
			if( AQDataFILL(tp) > AQ_SETPOINT ) 
				//return 1;
				return;
			if( usedBaudRate == 9600 )	
				tx9600_Scram( tp, ax, 0x00 );
			else
				tx7200_Scram( tp, ax, 0x00 );
			ax->DataLen--;
		}

/*---------------- Training finished ----------------------------------*/
		if( tp->TRAIN_TCF ) 
		{
			//tp->state->fct( tp, T30_TXTRAIN_END );
			Call( tp, T30_TXTRAIN_END, CDS( "txV29_9600_7200_Train(), T30_TXTRAIN_END" ) );
			txFUNC_Off( tp, CDS( "txV29_9600_7200_Train(), end of long training" ) );

			infomsg( "<<< V29 TCF Training done >>>>\n" );
		}
		else
		{
			if( usedBaudRate == 9600 ) 
			{
				infomsg( "TX-FUNC : TX9600!!\n" );
				txFUNC_Set( tp, tx9600, CDS( "tx9600, txV29_9600_7200_Train(), end of short training, dataphase" ) );

			} 
			else
			{
				infomsg( "TX-FUNC : TX7200!!\n" );
				txFUNC_Set( tp, tx7200, CDS( "tx7200, txV29_9600_7200_Train(), end of short training, dataphase" ) );

			}

			if( !tp->actualCaps.ECM )
			{
				/* Peter Voigt: Auf Andreas' Anraten herausgenommen
				memset( RUHE_FIFO, 0x00, sizeof( RUHE_FIFO ) ); // Zeit kompensieren bis Gateway Daten hat !!
				for( i = 0; i < 6; i++ ) 
					TXDataENQU( tp, RUHE_FIFO,  sizeof( RUHE_FIFO ) );
				*/
			}
			tp->txFUNC( tp );
		}
		//return( 0 );
		return;
	}
	//return( 1 );
	return;
}







