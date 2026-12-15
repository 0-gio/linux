/*=====================================================================*\

14400 Transmitter :

SIGNALFREQUENZ		1800
BAUDFREQUENZ		2400
SAMPLEFREQUENZ		8000

ohne Start und Stopbits

\*=====================================================================*/
/*
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "utillib.h"

#include "t38.h"

#include "RevByte.h"
#include "transmit.h"
#include "t30.h"
#include "txhspeed.h"
*/

#error 1

#include "T30Modem.h"
#include "txhspeed.h"

/*---------------------------------------------------------------------*/
/*----- Phasenkodierung -----------------------------------------------*/
/*---------------------------------------------------------------------*/
//#define FILT(a,b,c) txAnalENQshort( tp, t9->t[SP][a][Ind] + t9->t[SP][b][LI1]+t9->t[SP][c][LI2] );SP = ( SP+1 ) % 80;

#define FILTER(a,b,c,d) txAnalENQshort(tp,t14->T[a][SI][0][TX0] + t14->T[b][SI][d][TX1] + t14->T[c][SI][1][TX2] )
#define FILT07(a,b)		txAnalENQshort(tp,t14->T[a][SI][0][TX0] + t14->T[b][SI][0][TX1] )
#define FILT17(b,c)		txAnalENQshort(tp,t14->T[b][SI][1][TX1] + t14->T[c][SI][1][TX2] )
#define FILT00()		txAnalENQshort(tp,t14->T[0][SI][0][TX0] + t14->T[10][SI][0][TX1] + t14->T[10][SI][0][TX2] + t14->T[ 0][SI][0][TX3]);


/*---------------------------------------------------------------------*/
#define vTRAIN_A 128
#define vTRAIN_B 129
#define vTRAIN_C 130
#define vTRAIN_D 131

/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
static void	tx14400  ( struct t3x *tp );

/*=====================================================================*\
\*=====================================================================*/
static	void tx14400_SEX( struct t3x *tp, TXHSPEED *ax, int TX0 )
{
	int    SI, TX1, TX2, TX3;
	T14TAB *t14 = ( T14TAB * ) tp->pTxTab_V29_V14;

	/*----- ENCODER -------------------------------------------------------*/
	TX1 = ax->LI1; TX2  = ax->LQ1; TX3 = ax->LI2;
	SI  = ax->SINP;
	ax->LI1 = TX0; ax->LQ1 = TX1; ax->LI2 = TX2;
	/*---------------------------------------------------------------------*/
	switch( ax->REMAIN )
	{
	case 0 :
		FILT00();
		FILT07( 3,13 );
		FILTER( 6, 14,  4, 1 );
		FILTER( 9, 11,  1, 1 );
		ax->REMAIN = 1;
		break;
	case 1:
		FILTER( 2, 12,  8, 0 );
		FILTER( 5, 15,  5, 0 );
		FILTER( 8, 12,  2, 1 );
		ax->REMAIN = 2;
		break;
	default :
		FILTER( 1, 11,  9, 0 );
		FILTER( 4, 14,  6, 0 );
		FILT17( 13,  3 );
		ax->REMAIN = 0;
		ax->SINP   = ( SI + 1 ) & 3;
	}
	/*---------------------------------------------------------------------*/
	ax->LI1 = TX0; ax->LQ1 = TX1; ax->LI2 = TX2;
}
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
static	int	DIFFC[] =
{
	/* inp | prev - out */
	/* 1 2 | 1 2  - 1 2 */
	/*-----+------------*/
	/* 0 0 | 0 0  - 0 0 */	0x00,
	/* 0 0 | 0 1  - 0 1 */	0x10,
	/* 0 0 | 1 0  - 1 0 */	0x20,
	/* 0 0 | 1 1  - 1 1 */	0x30,

	/* 0 1 | 0 0  - 0 1 */	0x10,
	/* 0 1 | 0 1  - 0 0 */	0x00,
	/* 0 1 | 1 0  - 1 1 */	0x30,
	/* 0 1 | 1 1  - 1 0 */	0x20,

	/* 1 0 | 0 0  - 1 0 */	0x20,
	/* 1 0 | 0 1  - 1 1 */	0x30,
	/* 1 0 | 1 0  - 0 1 */	0x10,
	/* 1 0 | 1 1  - 0 0 */	0x00,

	/* 1 1 | 0 0  - 1 1 */	0x30,
	/* 1 1 | 0 1  - 1 0 */	0x20,
	/* 1 1 | 1 0  - 0 0 */	0x00,
	/* 1 1 | 1 1  - 0 1 */	0x10,
};
/*=====================================================================*\
Scrambler Polynom x-18 ^ x-23
\*=====================================================================*/
static	void	tx14400_Scram ( struct t3x *tp, TXHSPEED *ax, int sex )
{
	int	 SI, DY1, DY2, TX0, TX1, TX2, TX3;
	T14TAB *t14 = ( T14TAB * ) tp->pTxTab_V29_V14;

	/*----- Scrambler -----------------------------------------------------*/
	SI	     = ax->ScramBuf;
	sex	     = (int) ((( SI >> 12 ) ^ ( SI >> 17 ) ^ sex ) & 0x3f );
	ax->ScramBuf = ( SI << 6 ) | sex;
	/*----- Differential Encoder( 2 MS-Bits ) -----------------------------*/
	TX0 = DIFFC[ (( sex & 0x30 ) >> 2 ) | ax->DY1 ];
	ax->DY1 = TX0 >> 4;
	sex = ( sex & 0x0f ) | TX0 | ( ax->r1 << 6 );

	/*----- Register updaten ----------------------------------------------*/
	DY1 = ( TX0 >> 5 ) & 0x01;
	DY2 = ( TX0 >> 4 ) & 0x01;
	TX1  = ax->r2;
	TX2  = ax->r3;
	ax->r3 = ax->r1;
	ax->r2 = (  TX2 ^ ( DY1 ^ DY2) ^ (ax->r1 & (ax->r2 ^ DY2)) );
	ax->r1 = (( TX1 ^   DY2 ) ^ ( DY1 & ax->r1 ) );

	/*----- Signal-Mapping ( 7 Bits )  -----*/
#if 0
	tx14400_SEX( tp, ax, REVBYTE[ sex ] >> 1 );
#else
	TX0 = REVBYTE[ sex ] >> 1;
	TX1 = ax->LI1; TX2  = ax->LQ1; TX3 = ax->LI2;
	SI  = ax->SINP;
	ax->LI1 = TX0; ax->LQ1 = TX1; ax->LI2 = TX2;
	/*---------------------------------------------------------------------*/
	if( ax->REMAIN == 0 )
	{
		FILT00();
		FILT07( 3,13 );
		FILTER( 6, 14,  4, 1 );
		FILTER( 9, 11,  1, 1 );
		ax->REMAIN = 1;
	} else if( ax->REMAIN == 1 )
	{ 
		FILTER( 2, 12,  8, 0 );
		FILTER( 5, 15,  5, 0 );
		FILTER( 8, 12,  2, 1 );
		ax->REMAIN = 2;
	} else
	{
		FILTER( 1, 11,  9, 0 );
		FILTER( 4, 14,  6, 0 );
		FILT17( 13,  3 );
		ax->REMAIN = 0;
		ax->SINP   = ( SI + 1 ) & 3;
	}								
	/*---------------------------------------------------------------------*/
	ax->LI1 = TX0; ax->LQ1 = TX1; ax->LI2 = TX2;
#endif
}
/*=====================================================================*\
Trainscrambler Vorbesetzung  010.1010  0x2a
Scrambler Polynom x-18 ^ x-23 fr Training
Vorbesetzung : 0x2ecdd5l
\*=====================================================================*/
static int	trainSegV17	( unsigned long *scram, int di )
{
	int sex;

	/*---------------------------------------------------------------------*/
	sex    = (int) ((( *scram >> 16 ) ^ ( *scram >> 21 ) ^ di ) & 0x03 );
	*scram = ( *scram << 2 ) | sex;
	return( sex );
}
/*=====================================================================*\
Trainingsphase
!! keine breaks notwendig
\*=====================================================================*/
static	unsigned char TSIG1[4]= { vTRAIN_C, vTRAIN_D, vTRAIN_B, vTRAIN_A,
};
/*----- static	unsigned char Bridge[8] = { 00, 00, 00, 02, 00, 02, 00, 02 }; -----*/
static	unsigned char Bridge[8] = { 00, 00, 00, 01, 00, 01, 00, 01 };
static	unsigned char BridgeZ[64] =
{
	vTRAIN_B, vTRAIN_B, vTRAIN_C, vTRAIN_D, vTRAIN_D, vTRAIN_A, vTRAIN_D, vTRAIN_B, vTRAIN_A, vTRAIN_C,
		vTRAIN_A, vTRAIN_D, vTRAIN_A, vTRAIN_C, vTRAIN_D, vTRAIN_B, vTRAIN_C, vTRAIN_A, vTRAIN_A, vTRAIN_C,
		vTRAIN_D, vTRAIN_A, vTRAIN_D, vTRAIN_C, vTRAIN_B, vTRAIN_C, vTRAIN_B, vTRAIN_C, vTRAIN_B, vTRAIN_B,
		vTRAIN_A, vTRAIN_C, vTRAIN_B, vTRAIN_D, vTRAIN_C, vTRAIN_C, vTRAIN_A, vTRAIN_D, vTRAIN_C, vTRAIN_B,
		vTRAIN_C, vTRAIN_D, vTRAIN_D, vTRAIN_C, vTRAIN_A, vTRAIN_C, vTRAIN_C, vTRAIN_C, vTRAIN_A, vTRAIN_D,
		vTRAIN_C, vTRAIN_A, vTRAIN_D, vTRAIN_C, vTRAIN_C, vTRAIN_B, vTRAIN_C, vTRAIN_A, vTRAIN_A, vTRAIN_A,
		vTRAIN_D, vTRAIN_D, vTRAIN_A, vTRAIN_A,
};
/*=====================================================================*\
\*=====================================================================*/
#define RUHE_FIFO_SIZE 64

void tx14400Train	( struct t3x *tp )	// Peter: Von t38 übernommen
{
	TXHSPEED    *pAX = &tp->ms.txh;
	int			di, toSend;
	short	RUHE_FIFO[ RUHE_FIFO_SIZE ];

	infomsg( "tx14400Train\n" );

	assert( tp->TRAIN_PHASE >= 0 );
	assert( tp->TRAIN_PHASE <= 8 );
	assert( tp->TRAIN_PHASE != 1 );
	assert( tp->TRAIN_PHASE != 2 );

	switch( tp->TRAIN_PHASE )
	{
	case 0 :
		txHighInit( tp );
		infomsg( "ALT: tx14400Train()\n" );
		generateTXv17Tab( tp );
		pAX->SINP		= 0;
		pAX->DataLen	= tp->TRAIN_TCF ? 25 * 8 : 80 * 8;
		tp->TRAIN_PHASE = 3;	// Peter: without case 1 and case 3, no echo protecotor tone, we could not
								//  not successfullyl implement it 
		pAX->LI1		= pAX->LQ1 = pAX->LI2 = pAX->LQ2 = 9; // Peter : added

#if 0  	// Peter
	case 1 : // Ruhe
		memset( RUHE_FIFO, 0, sizeof( RUHE_FIFO ));
		while( pAX->DataLen > 0 )
		{
			if( AQDataFILL(tp) > AQ_SETPOINT )
				//return 1;
				return;

			toSend = pAX->DataLen;
			if(toSend > RUHE_FIFO_SIZE) toSend = RUHE_FIFO_SIZE;
			txAnalENQ( tp, RUHE_FIFO, toSend );
			pAX->DataLen -= toSend;
		}
		tp->TRAIN_PHASE =   2;
		pAX->DataLen	= 200 * 8; // 250 bis 400 msec EchoProtector

	case 2: // Echo Protector Tone raus
		while( pAX->DataLen > 0 )
		{
			if( AQDataFILL(tp) > AQ_SETPOINT )
				//return 1;
				return;
			GenEchoProtectorTone( tp, &pAX->SINP, RUHE_FIFO, RUHE_FIFO_SIZE );
			pAX->DataLen -= RUHE_FIFO_SIZE;
		}
		pAX->SINP		= 0;
		pAX->LI1		= pAX->LQ1 = pAX->LI2 = pAX->LQ2 = 9;
		pAX->DataLen	= 25 * 8;
		tp->TRAIN_PHASE = 3;
#endif
		/*------- 25 msec kein Träger -> 48 SymbolIntervalle ------------------*/
	case 3 :
		memset( RUHE_FIFO, 0, sizeof( RUHE_FIFO ));
		while( pAX->DataLen > 0 )
		{
			if( AQDataFILL(tp) > AQ_SETPOINT )
				//return 1;
				return;
			toSend = pAX->DataLen;
			if(toSend > RUHE_FIFO_SIZE) 
				toSend = RUHE_FIFO_SIZE;
			txAnalENQ( tp, RUHE_FIFO, toSend );
			pAX->DataLen -= toSend;
		}
		tp->TRAIN_PHASE =   4;
		pAX->DataLen	= 256;

/*------- 256 Wechsel A/B -----------------------------------------------*/
	case 4 :
		while( pAX->DataLen )
		{
			if( AQDataFILL(tp) > AQ_SETPOINT )
				//return 1;
				return;
			tx14400_SEX( tp, pAX, vTRAIN_A );
			tx14400_SEX( tp, pAX, vTRAIN_B );
			pAX->DataLen -= 2;
		}
		pAX->ScramBuf	= 0x2ecdd5l;
		tp->TRAIN_PHASE = 5;
		pAX->DataLen	= tp->TRAIN_TCF ? 2976 : 38;

		/*------- 2976 Equalizer training signal ------------------------------*/
	case 5 :
		while( pAX->DataLen )
		{
			if( AQDataFILL(tp) > AQ_SETPOINT )
				//return 1;
				return;
			di = trainSegV17(	&pAX->ScramBuf, 0x03 );
			tx14400_SEX( tp, pAX, TSIG1[ di ] );
			pAX->DataLen--;
		}
		tp->TRAIN_PHASE = 6;
		pAX->DataLen	= tp->TRAIN_TCF ? 64 : 0;
		pAX->COSP       = 0;

		/*------- 8 * 16 Bit Bridge signal ------------------------------------*/
	case 6 :
		while( pAX->DataLen )
		{
			if( AQDataFILL(tp) > AQ_SETPOINT ) 
				//return 1;
				return;
			di = trainSegV17( &pAX->ScramBuf, Bridge[ pAX->COSP & 0x07 ] );
			tx14400_SEX( tp, pAX, BridgeZ[ pAX->COSP++ ] );
			pAX->DataLen--;
		}
		pAX->DataLen		 = 48;
		tp->TRAIN_PHASE =  7;
		pAX->r1 = pAX->r2 = pAX->r3 =  0;
		pAX->DY1 = tp->TRAIN_TCF ? 2 : 0; /*----- !!! (mb) -----*/

		/*------- 48 Scrambled ones -------------------------------------------*/
	case 7 :
		while( pAX->DataLen )
		{
			if( AQDataFILL(tp) > AQ_SETPOINT ) 
				//return 1;
				return;
			tx14400_Scram( tp, pAX, 0x3f );
			pAX->DataLen--;
		}
		//pAX->DataLen		 = tp->TRAIN_TCF ? 3300 : 0;		// Hier mehr als 3300
		pAX->DataLen		 = tp->TRAIN_TCF ? 3400 : 0;		
		tp->TRAIN_PHASE = 8;

		/*------- TCF 1.5 sec ñ 10% scrambled 0s -> 3600 SEXTBITS - 10 % -----*/
	case 8 :
		while( pAX->DataLen )
		{
			if( AQDataFILL(tp) > AQ_SETPOINT ) 
				//return 1;
				return;
			tx14400_Scram( tp, pAX, 0x00 );
			pAX->DataLen--;
		}
		/*---------------- Training finished ----------------------------------*/
		if( tp->TRAIN_TCF ) 
		{
			tp->txFUNC = NULL;
			MSGG(  Set_txFUNC, "NULL, tx14400Train(), end of long training\n" );

			//tp->ModemTXBusy = 0;
			//infomsg( "TCF 14400 finished TX-FUNC : NULL!!\n" );

			MSGG(  Call_T3xState, "tx14400Train() T30_TXTRAIN_END\n" );
			tp->T3xState( tp, T30_TXTRAIN_END );
		}
		else
		{
			tp->txFUNC = tx14400;
			MSGG(  Set_txFUNC, "tx14400, tx14400Train(), end of short training, dataphase\n" );
			if( !tp->actualCaps.ECM )
			{
				infomsg( "TX-FUNC : TX14400! ohne ECM\n" );
				/* Peter Voigt: Auf Andreas' Anraten herausgenommen

				memset( RUHE_FIFO, 0x00, sizeof( RUHE_FIFO ) ); // Zeit kompensieren bis Gateway Daten hat !!
				for( i = 0; i < 10; i++ ) 
					TXDataENQU( tp, RUHE_FIFO,  sizeof( RUHE_FIFO ) );
				//#define TXDataENQU(t,b,l)	ENQUEUE( &t->TX, ( unsigned char  * ) b, l )
				*/

			}
			else {
               infomsg( "TX-FUNC : TX14400! mit ECM\n" );
            }
			tp->txFUNC( tp );
		}
		return;
	}
	return;
}

#if 0
void tx14400TrainOrig	( struct t3x *tp )	// Peter: Von t38 übernommen
{
	TXHSPEED    *pAX = &tp->ms.txh;
	int			di, toSend;
	short	RUHE_FIFO[ RUHE_FIFO_SIZE ];

	switch( tp->TRAIN_PHASE )
	{
	case 0 :
		txHighInit( tp );
		generateTXv17Tab( tp );
		pAX->SINP		= 0;
		pAX->DataLen	= tp->TRAIN_TCF ? 25 * 8 : 80 * 8;
		tp->TRAIN_PHASE = 1;	
	case 1 : // Ruhe
		memset( RUHE_FIFO, 0, sizeof( RUHE_FIFO ));
		while( pAX->DataLen > 0 )
		{
			if( AQDataFILL(tp) > AQ_SETPOINT )
				//return 1;
				return;

			toSend = pAX->DataLen;
			if(toSend > RUHE_FIFO_SIZE) toSend = RUHE_FIFO_SIZE;
			txAnalENQ( tp, RUHE_FIFO, toSend );
			pAX->DataLen -= toSend;
		}
		tp->TRAIN_PHASE =   2;
		pAX->DataLen	= 200 * 8; // 250 bis 400 msec EchoProtector

	case 2: // Echo Protector Tone raus
		while( pAX->DataLen > 0 )
		{
			if( AQDataFILL(tp) > AQ_SETPOINT )
				//return 1;
				return;
			GenEchoProtectorTone( tp, &pAX->SINP, RUHE_FIFO, RUHE_FIFO_SIZE );
			pAX->DataLen -= RUHE_FIFO_SIZE;
		}
		pAX->SINP		= 0;
		pAX->LI1		= pAX->LQ1 = pAX->LI2 = pAX->LQ2 = 9;
		pAX->DataLen	= 25 * 8;
		tp->TRAIN_PHASE = 3;

		/*------- 25 msec kein Träger -> 48 SymbolIntervalle ------------------*/
	case 3 :
		memset( RUHE_FIFO, 0, sizeof( RUHE_FIFO ));
		while( pAX->DataLen > 0 )
		{
			if( AQDataFILL(tp) > AQ_SETPOINT )
				//return 1;
				return;
			toSend = pAX->DataLen;
			if(toSend > RUHE_FIFO_SIZE) 
				toSend = RUHE_FIFO_SIZE;
			txAnalENQ( tp, RUHE_FIFO, toSend );
			pAX->DataLen -= toSend;
		}
		tp->TRAIN_PHASE =   4;
		pAX->DataLen	= 256;

/*------- 256 Wechsel A/B -----------------------------------------------*/
	case 4 :
		while( pAX->DataLen )
		{
			if( AQDataFILL(tp) > AQ_SETPOINT )
				//return 1;
				return;
			tx14400_SEX( tp, pAX, vTRAIN_A );
			tx14400_SEX( tp, pAX, vTRAIN_B );
			pAX->DataLen -= 2;
		}
		pAX->ScramBuf	= 0x2ecdd5l;
		tp->TRAIN_PHASE = 5;
		pAX->DataLen	= tp->TRAIN_TCF ? 2976 : 38;

		/*------- 2976 Equalizer training signal ------------------------------*/
	case 5 :
		while( pAX->DataLen )
		{
			if( AQDataFILL(tp) > AQ_SETPOINT )
				//return 1;
				return;
			di = trainSegV17(	&pAX->ScramBuf, 0x03 );
			tx14400_SEX( tp, pAX, TSIG1[ di ] );
			pAX->DataLen--;
		}
		tp->TRAIN_PHASE = 6;
		pAX->DataLen	= tp->TRAIN_TCF ? 64 : 0;
		pAX->COSP       = 0;

		/*------- 8 * 16 Bit Bridge signal ------------------------------------*/
	case 6 :
		while( pAX->DataLen )
		{
			if( AQDataFILL(tp) > AQ_SETPOINT ) 
				//return 1;
				return;
			di = trainSegV17( &pAX->ScramBuf, Bridge[ pAX->COSP & 0x07 ] );
			tx14400_SEX( tp, pAX, BridgeZ[ pAX->COSP++ ] );
			pAX->DataLen--;
		}
		pAX->DataLen		 = 48;
		tp->TRAIN_PHASE =  7;
		pAX->r1 = pAX->r2 = pAX->r3 =  0;
		pAX->DY1 = tp->TRAIN_TCF ? 2 : 0; /*----- !!! (mb) -----*/

		/*------- 48 Scrambled ones -------------------------------------------*/
	case 7 :
		while( pAX->DataLen )
		{
			if( AQDataFILL(tp) > AQ_SETPOINT ) 
				//return 1;
				return;
			tx14400_Scram( tp, pAX, 0x3f );
			pAX->DataLen--;
		}
		pAX->DataLen		 = tp->TRAIN_TCF ? 3300 : 0;
		tp->TRAIN_PHASE = 8;

		/*------- TCF 1.5 sec ñ 10% scrambled 0s -> 3600 SEXTBITS - 10 % -----*/
	case 8 :
		while( pAX->DataLen )
		{
			if( AQDataFILL(tp) > AQ_SETPOINT ) 
				//return 1;
				return;
			tx14400_Scram( tp, pAX, 0x00 );
			pAX->DataLen--;
		}
		/*---------------- Training finished ----------------------------------*/
		if( tp->TRAIN_TCF ) 
		{
			//tp->T38state( tp, T30_TXSIGEND );
			MSGG(  Call_T3xState, "tx14400Train(), case 8\n" );
			tp->T3xState( tp, T30_TXSIGEND );
			tp->txFUNC = NULL;
			MSGG(  Set_txFUNC, "NULL, tx14400Train() case 8\n" );

			//tp->ModemTXBusy = 0;
			//infomsg( "TCF 14400 finished TX-FUNC : NULL!!\n" );
		}
		else
		{
			tp->txFUNC = tx14400;
			if( !tp->actualCaps.ECM )
			{
				infomsg( "TX-FUNC : TX14400! ohne ECM\n" );
				/* Peter Voigt: Auf Andreas' Anraten herausgenommen

				memset( RUHE_FIFO, 0x00, sizeof( RUHE_FIFO ) ); // Zeit kompensieren bis Gateway Daten hat !!
				for( i = 0; i < 10; i++ ) 
					TXDataENQU( tp, RUHE_FIFO,  sizeof( RUHE_FIFO ) );
				//#define TXDataENQU(t,b,l)	ENQUEUE( &t->TX, ( unsigned char  * ) b, l )
				*/

			}
			else infomsg( "TX-FUNC : TX14400! mit ECM\n" );
			tp->txFUNC( tp );
		}
		return;
	}
	return;
}
#endif
/*=====================================================================*\
\*=====================================================================*/
static void	tx14400  ( struct t3x *tp )
{
	TXHSPEED  *Pax = &tp->ms.txh;
	int b1, b2;
	int bTxDataQFilled	= 1;

	/*---------------------------------------------------------------------*/
	while( ( AQDataFILL(tp) < AQ_SETPOINT ) && bTxDataQFilled )
	{
		b1 = ( TXDataDEQ1( tp ) );
		if( b1 < 0 )
		{
			bTxDataQFilled	= 0;

			TxRate_OnTxDataQEmpty( tp );

		}
		b1 &= 0x0ff;
		tx14400_Scram( tp, Pax,	b1 >> 2 );

		b2 = ( TXDataDEQ1( tp ) ) & 0x0ff;
		if( b2 < 0 )
		{
			infomsg( "tx14400(): b2 < 0\n" );
		}
		tx14400_Scram( tp, Pax, (( b1 & 0x03 ) << 4 )
			| (( b2 & 0xf0 ) >> 4 ) );

		b1 = ( TXDataDEQ1( tp ) ) & 0x0ff;
		if( b1 < 0 )
		{
			infomsg( "tx14400(): b1 < 0\n" );
		}
		tx14400_Scram( tp, Pax, (( b2 & 0x0f ) << 2 )
			| (( b1 & 0xc0 ) >> 6 ) );
		tx14400_Scram( tp, Pax,	 b1 );

	}
}

