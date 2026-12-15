/*=====================================================================*\

	14400 Transmitter :

	SIGNALFREQUENZ		1800
	BAUDFREQUENZ		2400
	SAMPLEFREQUENZ		8000

	ohne Start und Stopbits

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
#define FILTER(a,b,c,d) txAnalENQbyte(tp,PCMtab[4095+t14->T[a][SI][0][TX0] + t14->T[b][SI][d][TX1] + t14->T[c][SI][1][TX2]])
#define FILT07(a,b)		txAnalENQbyte(tp,PCMtab[4095+t14->T[a][SI][0][TX0] + t14->T[b][SI][0][TX1] ] )
#define FILT17(b,c)		txAnalENQbyte(tp,PCMtab[4095+t14->T[b][SI][1][TX1] + t14->T[c][SI][1][TX2]])
#define FILT00()		txAnalENQbyte(tp,PCMtab[4095+t14->T[0][SI][0][TX0] + t14->T[10][SI][0][TX1] + t14->T[10][SI][0][TX2] + t14->T[ 0][SI][0][TX3] ]);

/*---------------------------------------------------------------------*/
#define vTRAIN_A 128
#define vTRAIN_B 129
#define vTRAIN_C 130
#define vTRAIN_D 131

/*=====================================================================*\
\*=====================================================================*/
static	void tx14400_SEX( T30PARAMS *tp, TXHSPEED *ax, int TX0 )
{
	int    SI, TX1, TX2, TX3;
/*----- ENCODER -------------------------------------------------------*/
	TX1 = ax->LI1; TX2  = ax->LQ1; TX3 = ax->LI2;
	SI  = ax->SINP;
	ax->LI1 = TX0; ax->LQ1 = TX1; ax->LI2 = TX2;
/*---------------------------------------------------------------------*/
	switch( ax->REMAIN )
	{ case 0 :
		FILT00();
		FILT07( 3,13 );
		FILTER( 6, 14,  4, 1 );
		FILTER( 9, 11,  1, 1 );
		ax->REMAIN = 1;
		break;
	  case 1 :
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
static	void	tx14400_Scram ( T30PARAMS *tp, TXHSPEED *ax, int sex )
{
	int	 SI, DY1, DY2, TX0, TX1, TX2, TX3;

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
int	trainSegV17	( unsigned long *scram, int di )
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
int	tx14400TrainCont	 ( int bKanal )
{
	T30PARAMS *tp = T30pars[bKanal];
	TXHSPEED    ax, *pAX;
	int	    di;

/*---------------------------------------------------------------------*/
	ax = tp->ms.th;
	pAX = &ax;
	switch( TRAIN_PHASE( bKanal ) )
	{ case 0 : txHighInit( bKanal );
		   ax.SINP = 0;
		   ax.LI1  = ax.LQ1 = ax.LI2 = ax.LQ2 = 9;
		   ax.DataLen		  = TRAIN_TCF( bKanal ) ? 25 * 8 : 80 * 8;
		   TRAIN_PHASE( bKanal )  = 3;
		   TXBusy( bKanal )	  = 1;

/*------- 25 msec kein Tr„ger -> 48 SymbolIntervalle ------------------*/
	  case 3 : while( ax.DataLen )
		   { if( txAnalFill( bKanal ) > nMSIZE ) goto RET;
		     ax.DataLen -= txAnalENQ( bKanal, RUHE_FIFO, min( 32, ax.DataLen ) );
		   }
		   TRAIN_PHASE( bKanal ) =   4;
		   ax.DataLen		 = 256;

/*------- 256 Wechsel A/B -----------------------------------------------*/
	  case 4 : while( ax.DataLen )
		   { if( txAnalFill( bKanal ) > nMSIZE ) goto RET;
		     tx14400_SEX( tp, pAX, vTRAIN_A );
		     tx14400_SEX( tp, pAX, vTRAIN_B );
		     ax.DataLen -= 2;
		   }
		   ax.ScramBuf		 = 0x2ecdd5l;
		   TRAIN_PHASE( bKanal ) = 5;
		   ax.DataLen		 = TRAIN_TCF( bKanal ) ? 2976 : 38;

/*------- 2976 Equalizer training signal ------------------------------*/
	  case 5 : while( ax.DataLen )
		   { if( txAnalFill( bKanal ) > nMSIZE ) goto RET;
		     di = trainSegV17(	&ax.ScramBuf, 0x03 );
		     tx14400_SEX( tp, pAX, TSIG1[ di ] );
		     ax.DataLen--;
		   }
		   TRAIN_PHASE( bKanal ) = 6;
		   ax.DataLen		 = TRAIN_TCF( bKanal ) ? 64 : 0;
		   ax.COSP    = 0;

/*------- 8 * 16 Bit Bridge signal ------------------------------------*/
	  case 6 : while( ax.DataLen )
		   { if( txAnalFill( bKanal ) > nMSIZE ) goto RET;
		     di = trainSegV17( &ax.ScramBuf, Bridge[ ax.COSP & 0x07 ] );
		     tx14400_SEX( tp, pAX, BridgeZ[ ax.COSP++ ] );
		     ax.DataLen--;
		   }
		   ax.DataLen		 = 48;
		   TRAIN_PHASE( bKanal ) =  7;
		   ax.r1 = ax.r2 = ax.r3 =  0;
		   ax.DY1 = TRAIN_TCF( bKanal ) ? 2 : 0; /*----- !!! (mb) -----*/

/*------- 48 Scrambled ones -------------------------------------------*/
	  case 7 : while( ax.DataLen )
		   { if( txAnalFill( bKanal ) > nMSIZE ) goto RET;
		     tx14400_Scram( tp, pAX, 0x3f );
		     ax.DataLen--;
		   }
		   ax.DataLen		 = TRAIN_TCF( bKanal ) ? 3300 : 0;
		   TRAIN_PHASE( bKanal ) = 8;

/*------- TCF 1.5 sec ñ 10% scrambled 0s -> 3600 SEXTBITS - 10 % -----*/
	  case 8 : while( ax.DataLen )
		   { if( txAnalFill( bKanal ) > nMSIZE ) goto RET;
		     tx14400_Scram( tp, pAX, 0x00 );
		     ax.DataLen--;
		   }
#if 0
		   ax.DataLen		 = TRAIN_TCF( bKanal ) ? 32 : 0;
		   TRAIN_PHASE( bKanal ) =  9;

/*------- TURN OFF Sequence -------------------------------------------*/
	  case 9 : while( ax.DataLen )
		   { if( txAnalFill( bKanal ) > nMSIZE ) goto RET;
		     tx14400_Scram( bKanal, pAX,  0x3f );
		     ax.DataLen--;
		   }
#endif
/*---------------- Training finished ----------------------------------*/
		   TX_FUNK[bKanal]  = tx14400;
		   TXBusy( bKanal ) = TRAIN_TCF( bKanal ) ? 1 : 0;
		   T30pars[bKanal]->ms.th = ax;
		   tx14400( bKanal );

/*		   debug_I( txDataFILL( bKanal ), 10 );
	debug_KS( bKanal, "T14train DONE\n" );
*/
		   return( 0 );
	}


RET:	tp->ms.th = ax;
	return( 1 );
}
/*=====================================================================*\
\*=====================================================================*/
int	tx14400  ( int bKanal )
{
	TXHSPEED  ax, *Pax;
	T30PARAMS *tp = T30pars[bKanal];
	int	b1, b2;
#if !defined( RD_B1 ) && defined( FDEBUG)
	static int fini[MAX_CHANNELS] = { 0, 0 };
#endif
	ax  = tp->ms.th;
	Pax = &ax;

/*---------------------------------------------------------------------*/
#ifdef RD_B1
	while( txAnalFill( bKanal ) < MSIZE )
#else
	while( txAnalFill( bKanal ) < nMSIZE )
#endif
	{
	  b1 = txDataDEQ1( bKanal );
	  tx14400_Scram( tp, Pax,	b1 >> 2 );

	  b2 = txDataDEQ1( bKanal );
	  tx14400_Scram( tp, Pax, (( b1 & 0x03 ) << 4 )
						    | (( b2 & 0xf0 ) >> 4 ) );
	
	  b1 = txDataDEQ1( bKanal );
	  tx14400_Scram( tp, Pax, (( b2 & 0x0f ) << 2 )
						    | (( b1 & 0xc0 ) >> 6 ) );
	  tx14400_Scram( tp, Pax,	 b1 );

	  if( b1 < 0 )
	  { 
#if !defined( RD_B1 ) && defined( FDEBUG)
		char *s = "----- 1414144144144144144 ----------\n";
		if( !fini[bKanal] ) { debug_S( s  ); }
		fini[bKanal] = 1;
#endif
		TXBusy( bKanal ) = 0;
	    tp->ms.th = ax;
	    return( 0 ); /* finished */
	  }
	}

/*---------------------------------------------------------------------*/
#if !defined( RD_B1 ) && defined( FDEBUG)
	fini[bKanal] = 0;
#endif
	tp->ms.th = ax;
	return( 1 );
}

