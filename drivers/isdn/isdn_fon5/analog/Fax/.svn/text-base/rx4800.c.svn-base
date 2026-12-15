/*=====================================================================*\

	4800 Receiver :

	SIGNALFREQUENZ		1800
	BAUDFREQUENZ		1600
	SAMPLEFREQUENZ		8000
	FILTERKOEFFIZIENTEN	   6

\*=====================================================================*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "faxcapi.h"
#include "modkerne.h"
extern	  long const sinRxF0[200];
#include "rx4800.h"
#include "modbase.h"
#include "globals.h"
#include "fdebug.h"

/*---------------------------------------------------------------------*/
/*----- MACROS --------------------------------------------------------*/
/*---------------------------------------------------------------------*/
#define Mabs(a) 	((a) < 0 ? -(a) : (a))
#define STARTAGC 50
#define RSHIFT( val, nShifts, erg )  TASM{  ldl val; xdble; ldc nShifts; lshr; stl erg; }

/*---------------------------------------------------------------------*/
/*----- IQ sin * sample : sin * 512 und sample ñ 4096 -----------------*/
/*----- Fx um 256 zu groá				---------------*/
/*----- -> Division msste : ( agcval / 2 * 512 * 256 ) ---------------*/
/*----- -> IV QV um 256 * 256 zu groá			---------------*/
/*---------------------------------------------------------------------*/
#define DEMOD(IV,QV)					 \
	IV = ((  r->IQ[0] + r->IQ[ 5]			 \
	    + (  r->IQ[1] + r->IQ[ 4] ) * 3		 \
	    + (( r->IQ[2] + r->IQ[ 3] ) << 2)) ) / r->AGCVAL;	 \
	QV = ((  r->IQ[6] + r->IQ[11]			  \
	    + (  r->IQ[7] + r->IQ[10] ) * 3		  \
	    + (( r->IQ[8] + r->IQ[ 9] ) << 2 )) ) / r->AGCVAL;

#define _LEARNING 0
#define _TRACKING 1

#define MYABS(a)	( (a) < 0 ? -a : a )

/*---------------------------------------------------------------------*/
/*----- PROTOTYPES ----------------------------------------------------*/
/*---------------------------------------------------------------------*/
static	void	Tribit_Decode	( int bKanal, RXBASE *r );
static	void	Baud_Sync2	( RXBASE *r );
static	void	rx4800_InitScrambler( RXBASE *r );
static	int		rx4800_Scrambler( int tribit, RXBASE *r );
static	void	rx4800train	( int bKanal, int tribit, RXBASE *r );
static	const int TriBi[8] = {	1,  0 , 2,  3,	 7,   6,   4,	5 };

/*----- xxxx -----*/
/*============================================================================*/

/*=====================================================================*\
\*=====================================================================*/
void	rx4800		( int bKanal, unsigned char *FIFO,int len )
{
	RXBASE	a48;
	RXBASE *r = &a48;
	int		state, SINDEX, CINDEX;
	long	sample, I1, Q1;

/*----------------------------------------------------------------------------*/
	if( T30pars[ bKanal ]->RXfinish ) return;
	a48    = T30pars[bKanal]->ms.rb;
	state  = a48.STATE;
	SINDEX = a48.SINDEX;
	CINDEX = a48.CINDEX;
/*---------------------------------------------------------------------*/
	while( len-- )
	{
/*------- I/Q berechnen -----------------------------------------------*/

	  sample = revPCMtab[ *FIFO++ ];
	  memcpy( a48.IQ, a48.IQ + 1, 44 );
	  a48.IQ[ 5] = sample * sinRxF0[ SINDEX ];
	  a48.IQ[11] = sample * sinRxF0[ CINDEX ];
	  SINDEX = a48.nextIND[ SINDEX ];
	  CINDEX = a48.nextIND[ CINDEX ];


/*------- Maximales Signal fr AGC ------------------------------------*/
	  if( MYABS( sample ) > a48.SIGMAX ) a48.SIGMAX = MYABS( sample );


/*------------------------------------------------- 6 Sekunden Test -----*/
	if(a48.carrier) a48.carriercount = 0;
	else {a48.carriercount++;
     /*----- a48.baud300.carrflt = a48.baud300.carriercount = 0; -----*/
     }
	if(a48.carriercount >= 8000l*6l)
	{ DCN0_Abbau( 0x11,T30pars[bKanal]);
	  break;
	}

/*------------------------------------------------- 300 baud Test   -----*/
#ifdef RD_B1
	if( GetCardVersion() ) /* > B1 1.4 */
#endif
	{
		if (test300(sample,&a48.baud300) > 4)
		{
			debug_S("Flags detected in 4800 bps\n");
			if(a48.RX_SignalDetect) T30pars[ bKanal ]->carrierLost = 1;
			else					T30pars[ bKanal ]->dochKeinFax = 1;
			break;
		}
	}
#ifdef RD_B1 /* 1.4 */
	else if(a48.carriercount >= 8000l*3l)
	{ if(a48.RX_SignalDetect) T30pars[ bKanal ]->carrierLost = 1;
	  else					{ T30pars[ bKanal ]->dochKeinFax = 1; break; /* goto FINI; */ }
	}
#endif

/*---------------------------------------------------------------------*/
	  switch( state )
	  { case 0 : /* 15 */
		     a48.AGCNEU += a48.SIGMAX;		state = 1;
		     --a48.AGCCNT;
		     if( !a48.AGCCNT )
		     {
		       if( a48.NEWAGC == 2 )
		       { a48.AGCVAL = ( a48.AGCVAL + a48.AGCNEU ) >> 4;
		       } else
		       { a48.AGCVAL = ( a48.AGCVAL + a48.AGCNEU ) >> 2;
			 if( a48.NEWAGC == 1 ) a48.NEWAGC = 2;
		       }
		       a48.AGCCNT =  a48.NEWAGC ? 15 : 3;

		       if( a48.AGCVAL < STARTAGC )
		       { a48.AGCVAL  = STARTAGC;
			 a48.carrier = 0;
		       }
		       a48.AGCNEU = a48.SIGMAX = 0;
		     }
		     break;
	    case 1 : /* 36 */
		     DEMOD( I1, Q1 );			state = 2;
		     a48.ERG1 = (int)( MYABS( I1 ) + MYABS( Q1 ) );
		     break;
	    case 2 : /* 497 */
		     Tribit_Decode( bKanal, r );	state = 3;
		     if( a48.EQZ_STAT != _TRACKING )
		     { if( a48.PHI_ERR_SIG < -P_SCHWELL )
		       { SINDEX = a48.pIND[ SINDEX ];
			 CINDEX = a48.pIND[ CINDEX ];
			 r->PHI_ERR_SIG = 0;
		       }
		       else if( a48.PHI_ERR_SIG > P_SCHWELL )
		       { SINDEX = a48.mIND[ SINDEX ];
			 CINDEX = a48.mIND[ CINDEX ];
			 a48.PHI_ERR_SIG = 0;
		       }
		     }
		     break;
	    case 3 : /* 150 */
		     Baud_Sync2( r );
		     state = a48.SNCWERT == -1 ? 0 : 4;
		     break;
	    case 4 :
		     if( a48.SNCWERT != 1 )	state = 0;
		     a48.SNCWERT = 0;
		     break;
	  }
	}
/*---------------------------------------------------------------------*/
	a48.STATE  = state;
	a48.SINDEX = SINDEX;
	a48.CINDEX = CINDEX;
	CARRIER(bKanal) = a48.carrier;
	T30pars[bKanal]->ms.rb = a48;
}
/*=====================================================================*\
\*=====================================================================*/
static	void	Tribit_Decode	( int bKanal, RXBASE *r )
{
	int	PHASE, TRIBIT, doEQU;
	long	aI, aQ, RECI, RECQ, Yi = 0, Yq = 0;

/*----- PhasenSync ----------------------------------------------------*/
	DEMOD( RECI, RECQ );
	memcpy( r->EQU, r->EQU + 1, 12 * sizeof( long ) );

	doEQU = TRAIN_PHASE( bKanal );
	if( doEQU > 1 || !RX_TRAIN( bKanal ) )
	{
	  r->EQU[4] = RECI;
	  r->EQU[9] = RECQ;

    /*----- komplexer Equalizer-Filter	-----*/
#ifndef _3L
	  Yi = ( r->Wi0 * r->EQU[0] - r->Wq0 * r->EQU[5]
	       + r->Wi1 * r->EQU[1] - r->Wq1 * r->EQU[6]
	       + r->Wi2 * r->EQU[2] - r->Wq2 * r->EQU[7]
	       + r->Wi3 * r->EQU[3] - r->Wq3 * r->EQU[8]
	       + r->Wi4 * RECI	    - r->Wq4 * RECQ	) >> 12;

	  Yq = ( r->Wi0 * r->EQU[5] + r->Wq0 * r->EQU[0]
	       + r->Wi1 * r->EQU[6] + r->Wq1 * r->EQU[1]
	       + r->Wi2 * r->EQU[7] + r->Wq2 * r->EQU[2]
	       + r->Wi3 * r->EQU[8] + r->Wq3 * r->EQU[3]
	       + r->Wi4 * RECQ	    + r->Wq4 * RECI	) >> 12;
#else
	  Yi = ( r->Wi0 * r->EQU[0] - r->Wq0 * r->EQU[5]
	       + r->Wi1 * r->EQU[1] - r->Wq1 * r->EQU[6]
	       + r->Wi2 * r->EQU[2] - r->Wq2 * r->EQU[7]
	       + r->Wi3 * r->EQU[3] - r->Wq3 * r->EQU[8]
	       + r->Wi4 * RECI	    - r->Wq4 * RECQ	);

	  Yq = ( r->Wi0 * r->EQU[5] + r->Wq0 * r->EQU[0]
	       + r->Wi1 * r->EQU[6] + r->Wq1 * r->EQU[1]
	       + r->Wi2 * r->EQU[7] + r->Wq2 * r->EQU[2]
	       + r->Wi3 * r->EQU[8] + r->Wq3 * r->EQU[3]
	       + r->Wi4 * RECQ	    + r->Wq4 * RECI	);
	  RSHIFT( Yi, 12, Yi );
	  RSHIFT( Yq, 12, Yq );
#endif
	  if( r->EQZ_STAT == _TRACKING )
	  { RECI = Yi;
	    RECQ = Yq;
	  }
	}

/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
	if( r->EQZ_STAT != _TRACKING )
	{
	  aI = RECI < 0 ? -RECI : RECI;
	  aQ = RECQ < 0 ? -RECQ : RECQ;
#ifndef _3L
	  r->PHI_ERR_SIG = ( r->PHI_ERR_SIG * r->PLL1 ) >> 10;
#else
	  r->PHI_ERR_SIG = ( r->PHI_ERR_SIG * r->PLL1 ) / PLLMULT;
#endif
	  if( ( RECQ < 0 && RECI >= 0 ) || ( RECI < 0 && RECQ >= 0 ) )
	  { r->PHI_ERR_SIG += aQ >= aI ? ( r->PLL2 * ( ( aQ << 1 ) / 5 - aI ) ) / aQ :
					 ( r->PLL2 * ( aQ - ( aI << 1 ) / 5 ) ) / aI;
	  } else
	  { r->PHI_ERR_SIG += aI >= aQ ? ( r->PLL2 * ( ( aI << 1 ) / 5 - aQ ) ) / aI :
					 ( r->PLL2 * ( aI - ( aQ << 1 ) / 5 ) ) / aQ;
	  }
	}
/*---------------------------------------------------------------------*/
/*----- Decoder -------------------------------------------------------*/
/*---------------------------------------------------------------------*/
	if( RECI > 0 )
	{ if(RECQ >= 0 ) PHASE =  RECQ >  RECI ? 6 : 7; /*-- 270ø 315ø --*/
	  else		 PHASE =  RECI > -RECQ ? 0 : 1; /*--   0ø  45ø --*/
	} else
	{ if( RECQ < 0 ) PHASE =  RECQ <  RECI ? 2 : 3; /*--  90ø 135ø --*/
	  else		 PHASE = -RECI >  RECQ ? 4 : 5; /*-- 180ø 225ø --*/
	}
	TRIBIT = TriBi[ ( r->EQU[11] - PHASE ) & 0x07 ];
	r->EQU[12] = PHASE;

/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
	if( doEQU )
	{ aI   = aQ = 0;
	  if( r->EQZ_STAT != _TRACKING ) PHASE =  (int) r->EQU[10];

	  Yi -= RXSIG[PHASE][0];
	  if( Yi ) aI = r->EDF / Yi;
	  Yq -= RXSIG[PHASE][1];
	  if( Yq ) aQ = r->EDF / Yq;
	  if( !aI && !aQ ) goto SCRAM;

	  if( !aQ )
	  { r->Wi0 -= r->EQU[0] / aI; r->Wq0 += r->EQU[5] / aI;
	    r->Wi1 -= r->EQU[1] / aI; r->Wq1 += r->EQU[6] / aI;
	    r->Wi2 -= r->EQU[2] / aI; r->Wq2 += r->EQU[7] / aI;
	    r->Wi3 -= r->EQU[3] / aI; r->Wq3 += r->EQU[8] / aI;
	    r->Wi4 -= r->EQU[4] / aI; r->Wq4 += r->EQU[9] / aI;
	  } else if( !aI )
	  { r->Wi0 -= r->EQU[5] / aQ; r->Wq0 -= r->EQU[0] / aQ;
	    r->Wi1 -= r->EQU[6] / aQ; r->Wq1 -= r->EQU[1] / aQ;
	    r->Wi2 -= r->EQU[7] / aQ; r->Wq2 -= r->EQU[2] / aQ;
	    r->Wi3 -= r->EQU[8] / aQ; r->Wq3 -= r->EQU[3] / aQ;
	    r->Wi4 -= r->EQU[9] / aQ; r->Wq4 -= r->EQU[4] / aQ;

	  } else
	  { r->Wi0 -= r->EQU[0] / aI + r->EQU[5] / aQ;
	    r->Wi1 -= r->EQU[1] / aI + r->EQU[6] / aQ;
	    r->Wi2 -= r->EQU[2] / aI + r->EQU[7] / aQ;
	    r->Wi3 -= r->EQU[3] / aI + r->EQU[8] / aQ;
	    r->Wi4 -= r->EQU[4] / aI + r->EQU[9] / aQ;

	    r->Wq0 -= r->EQU[0] / aQ - r->EQU[5] / aI;
	    r->Wq1 -= r->EQU[1] / aQ - r->EQU[6] / aI;
	    r->Wq2 -= r->EQU[2] / aQ - r->EQU[7] / aI;
	    r->Wq3 -= r->EQU[3] / aQ - r->EQU[8] / aI;
	    r->Wq4 -= r->EQU[4] / aQ - r->EQU[9] / aI;
	  }
	}
/*----- Descrambler / Training ----------------------------------------*/
SCRAM :
	if( RX_TRAIN( bKanal ))
	{ rx4800train( bKanal, TRIBIT, r );
	  if( TRAIN_PHASE( bKanal ) < 3 )
	  {
/*--------- Mittlere Signalst„rke updaten -----------------------------*/
	    RECI = Mabs( RECI );
	    RECQ = Mabs( RECQ );
	    if( RECI < UPSCHWELL && RECQ < UPSCHWELL )
	    { r->sumI += RECI;
	      r->sumQ += RECQ;
	      r->nSum++;
	    }
/*--------- NOT ! -----------------------------------------------------*/
	    if( RECI < BCLEPS  && RECQ < BCLEPS ) r->SNCWERT = 99;
	  }
	}
	else if( r->carrier )
	{ T30PARAMS *tp = T30pars[ bKanal ];
	  TRIBIT   = rx4800_Scrambler( TRIBIT, r );
	  if( tp->numEOL < 3 )
		tp->generateSFF( tp, &r->sff, 0x04, TRIBIT );
	}
}
/*=====================================================================*\
\*=====================================================================*/
static	void	Baud_Sync2	( RXBASE *r )
{
	long	ERG2, I2, Q2;

/*---------------------------------------------------------------------*/
	DEMOD( I2, Q2 );
	ERG2 = Mabs( I2 ) + Mabs( Q2 );

/*---------------------------------------------------------------------*/
/*----- NOT -----------------------------------------------------------*/
/*---------------------------------------------------------------------*/
	if( r->SNCWERT == 99 )
	{ if( ERG2 > r->ERG1 ) r->SNCWERT =  1;
	  else		       r->SNCWERT = -1;
	  return;
	}
/*---------------------------------------------------------------------*/
/*----- NOT -----------------------------------------------------------*/
/*---------------------------------------------------------------------*/
#ifndef _3L
	r->B_ERR_SIG = ( ERG2 - r->ERG1 ) / r->BPLL2
		     + (( r->B_ERR_SIG * r->BPLL1 ) >> 10 );
#else
	r->B_ERR_SIG = ( ERG2 - r->ERG1 ) / r->BPLL2
		     + ( r->B_ERR_SIG * r->BPLL1 ) / PLLMULT;
#endif
	if( r->B_ERR_SIG < -r->BTRESH )
	{ r->SNCWERT   = -1;
	  r->B_ERR_SIG =  0;
	} else if( r->B_ERR_SIG > r->BTRESH )
	{ r->SNCWERT   = 1;
	  r->B_ERR_SIG = 0;
	} else	r->SNCWERT = 0;

/*----- SIGNAL DETECT -------------------------------------------------*/
	r->carrier = r->ERG1 + ERG2 >= SIG_LEV ? 1 : 0;
	if( !r->carrier )
	{ r->PLL1  = PLL1A;
	  r->PLL2  = PLL2A;
	  r->BPLL1 = BPLL1A;
	  r->BPLL2 = BPLL2A;
	  r->B_ERR_SIG = r->PHI_ERR_SIG = r->ERG1 = 0;
	  r->delay = 0;
	  memset( r->IQ, 0, 12 * sizeof( long ));
	} else if( r->delay < 20  )
	{ if( ++r->delay == 20 )
	  { r->PLL1  = PLL1B;
	    r->PLL2  = PLL2B;
	    r->BPLL1 = BPLL1B;
	    r->BPLL2 = BPLL2B;
	  }
	}
}
/*=====================================================================*\
\*=====================================================================*/
void	rx4800init	( int bKanal )
{
	RXBASE *r = &T30pars[bKanal]->ms.rb;
	int i, j;

/*---------------------------------------------------------------------*/
	memset( (char*) r, 0, sizeof( RXBASE ) );
	r->AGCVAL   = STARTAGC;
	r->AGCCNT   = 3;
	r->PLL1     =  PLL1A;
	r->PLL2     =  PLL2A;
	r->BPLL1    = BPLL1A;
	r->BPLL2    = BPLL2A;
	r->CINDEX   = COS_START;
	r->BTRESH   = B_SCHWELL1;
	r->EDF	    = DF1;
	r->EQZ_STAT = _LEARNING;
	CARRIER( bKanal ) = 0;

/*---------------------------------------------------------------------*/
	r->nextIND = T30pars[bKanal]->INDICES;
	r->pIND    = r->nextIND + 200;
	r->mIND    = r->nextIND + 400;

	for( i = 0, j = 5; i < 200; i++ )
	{ r->nextIND[i] = j;
	  j++; if( j > 199 ) j = 0;
	  r->pIND[i] = i < 199 ? i + 1 : 0;
	  r->mIND[i] = i ? i - 1 : 199;
	}
	SFFinitLine( T30pars[bKanal], &r->sff, 1 );
}
/*=====================================================================*\
	DeScrambler   1 + x-6 + x-7
	rxScramBuf bei Entry

	 1110000000000
	 x109876543210	x : 1 Guard 32 angeschlagen

\*=====================================================================*/
static	int	rx4800_Scrambler	( int tribit, RXBASE *r )
{
	int	sBit, masks, mask3, guard;
	int	S;

/*---------------------------------------------------------------------*/
	S     = (int) r->rxScramBuf;
	mask3 = 0;
	masks = (int)( (  S >> 10 ) & 0x04 );
	guard = (int)( (( S >>	9 ) ^ tribit )
		     & (( S >>	6 ) ^ tribit )
		     & (( S >>	5 ) ^ tribit ) & 0x07 );

/*----- BIT 1 ---------------------------------------------------------*/
	if( guard & 0x04 ) r->rxScramCnt = 33;
	if( ( r->rxScramCnt-- <= 0 ) && !r->rxDeltaCnt )
	{ masks |= 0x02;
	  r->rxScramCnt = r->rxDeltaCnt = 33;
	} else if( r->rxDeltaCnt > 0 ) r->rxDeltaCnt--;

/*----- BIT 2 ---------------------------------------------------------*/
	if( guard & 0x02 ) r->rxScramCnt = 33;
	if( ( r->rxScramCnt-- <= 0 ) && !r->rxDeltaCnt )
	{ masks |= 0x01;
	  r->rxScramCnt = r->rxDeltaCnt = 33;
	} else if( r->rxDeltaCnt > 0 ) r->rxDeltaCnt--;

/*----- BIT 3 ---------------------------------------------------------*/
	if( guard & 0x01 ) r->rxScramCnt = 33;
	if( ( r->rxScramCnt-- <= 0 ) && !r->rxDeltaCnt )
	{ mask3 = 0x1000;
	  r->rxScramCnt = r->rxDeltaCnt = 33;
	} else if( r->rxDeltaCnt > 0 ) r->rxDeltaCnt--;

/*---------------------------------------------------------------------*/
	sBit = (int)( ( tribit ^ ( S >> 3 ) ^ ( S >> 4 ) ^ masks ) & 0x07 );
	r->rxScramBuf = (((((long) S ) << 3 ) | tribit ) & 0x0fff ) | mask3;
	return( sBit );
}
/*=====================================================================*\
\*=====================================================================*/
static	void rx4800train     ( int bKanal, int bits, RXBASE *r )
{
	int	di;

/*---------------------------------------------------------------------*/
	if( !r->carrier && TRAIN_PHASE( bKanal )  < 2 )
		TRAIN_PHASE(bKanal)  = 0;

/*---------------------------------------------------------------------*/
	switch( TRAIN_PHASE( bKanal ) )
	{
/*------- Auf 1. Phasenwechsel von 180ø warten ------------------------*/
	  case 0 : RX_TRAIN_OK(bKanal) = 0;
		   if( r->carrier  && bits == PHASE180 )
		   { TRAIN_PHASE( bKanal ) = 1;
		     r->Zaehler = 1;
		     r->numErrs = 0;
		     r->sumI =	r->sumQ = r->nSum = 0;
		   }
		   break;
/*------- 50 SI Phasenwechsel von 180ø ----------------------------------*/
	  case 1 : if( bits == PHASE180 || r->Zaehler < 30 )
		   { if( bits == PHASE180 ) r->Zaehler++;
		     else		    r->Zaehler = 0;
		     break;
		   }
/*----- xxxxx -----*/
r->RX_SignalDetect = 1;

		   debug_C('2' );
		   r->Zaehler = 0;
		   rx4800_InitScrambler( r );
		   TRAIN_PHASE( bKanal ) = 2;
		   /* kein break */

/*------- 1074 SI Phasenwechsel von 0ø + 180ø -------------------------*/
	  case 2 : di = trainSeg4( &r->rxScramBuf, PHASE180, PHASE0 );
		   if( ++r->Zaehler >= 1074 )
		   { unsigned long ra, li, lq;

		     TRAIN_PHASE( bKanal ) = 3;
		     r->Zaehler        = 0;
		     r->rxScramBuf &= 0x0fff;	/* ca 2% */

	/*----- Equalizer tracking --------------------------------------------*/
		     r->EDF = DF2;
		     r->EQZ_STAT = _TRACKING;
		     r->NEWAGC	 = 1;
		     RX_TRAIN_OK(bKanal) = (unsigned char) ( r->numErrs > 100 ? 0 : 1 );
		     li = r->sumI / r->nSum;
		     lq = r->sumQ / r->nSum;
#ifndef _3L
		     ra = ( li * li + lq * lq ) >> 16;
#else
		     ra = ( li * li + lq * lq ) / SKAL;
#endif
		     if( ra < FALL_BACKVAL )
		     { r->BTRESH  = B_SCHWELL2;
		       debug_S(" Fallback !!");
		     }
		   }
		   else if( di != bits ) r->numErrs++;
		   break;

/*------- 8 SI scrambled Eggs -----------------------------------------*/
	  case 3 : di = rx4800_Scrambler( bits, r );
		   r->Zaehler++;
		   if( di != 7 )
		   { if( ++r->Zaehler >= 8 )
		     { TRAIN_PHASE( bKanal ) = TRAIN_TCF( bKanal ) ? 4 : 5;
		       debug_C('4' );
		       r->Zaehler = 0;
		       if( TRAIN_TCF( bKanal ) ) goto next;
		     }
		  }
		  break;

/*------- TCF 1.5 sec ñ 10% scrambled 0s -> ~2400 TRIBITS -------------*/
	  case 4 : di = rx4800_Scrambler( bits, r );
next :		   r->Zaehler++;

/*----- tcf failerer  -----*/
/*----- xxxx -----*/
/*----- RX_TRAIN_OK(bKanal) = 0; -----*/

		   if( di )
		   { if( r->Zaehler > 1000 )
		     { TRAIN_PHASE( bKanal ) = 5;
		       debug_C( '5' );
		     }
		   }
		   break;
/*---------------- nach TCF bis Ende Carrier Warten !! ----------------*/
	  case 5 : if( r->carrier && TRAIN_TCF( bKanal ) ) break;
		   InitializeECMparams( T30pars[ bKanal] );
		   RX_TRAIN( bKanal ) = 0;
		   TRAIN_PHASE( bKanal ) = 0xffff;
		   debug_C( 'x' );
		   break;
	}
}
/*=====================================================================*\
	Scrambler Vorbesetzung fr Trainingssegment 4
		       1 1100 0000 0000
	Bitposition x- 2.1098.7654.3210
	Wert	       0.0000.0011.1100  0x3c

\*=====================================================================*/
static	void	rx4800_InitScrambler	( RXBASE *r )
{
	r->rxScramBuf = 0x03c;
	r->rxScramCnt = 33;
	r->rxDeltaCnt = 0;
}
