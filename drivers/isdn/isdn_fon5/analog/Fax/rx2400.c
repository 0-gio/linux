/*=====================================================================*\

	2400 Receiver :

	SIGNALFREQUENZ		1800
	BAUDFREQUENZ		1600
	SAMPLEFREQUENZ		8000
	FILTERKOEFFIZIENTEN	   7

	ohne Start und Stopbits

\*=====================================================================*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "faxcapi.h"
#include "modkerne.h"
#include "rx2400.h"
#include "modbase.h"
#include "fdebug.h"

/*---------------------------------------------------------------------*/
/*----- MACROS --------------------------------------------------------*/
/*---------------------------------------------------------------------*/
#define Mabs(a) 	((a) < 0 ? -(a) : (a))

/*---------------------------------------------------------------------*\
	Demodulator: Output:  I/Q - Kanalwert
	I[]s und Q[]s	     um    4 *	512 zu groá
	Filterkoeffizientenn um 	512 zu groá
--->	RECI und RECQ	     um 1024 * 1024 zu groá
\*---------------------------------------------------------------------*/
#define DEMOD( RECI, RECQ )						\
	RECI = F0 * ( r->IQ[ 6] + r->IQ[0] ) + F1 * ( r->IQ[ 5] + r->IQ[1] ) \
	     + F2 * ( r->IQ[ 4] + r->IQ[2] ) + F3 *   r->IQ[ 3];	     \
	RECQ = F0 * ( r->IQ[13] + r->IQ[7] ) + F1 * ( r->IQ[12] + r->IQ[8] ) \
	     + F2 * ( r->IQ[11] + r->IQ[9] ) + F3 *   r->IQ[10];
#ifdef _ICC
#define DEMOD_16( IV, QV )						\
	IV   = ( F0 * ( r->IQ[ 6] + r->IQ[0] ) + F1 * ( r->IQ[ 5] + r->IQ[1] )\
	       + F2 * ( r->IQ[ 4] + r->IQ[2] ) + F3 *	r->IQ[ 3] ) >> 16; \
	QV   = ( F0 * ( r->IQ[13] + r->IQ[7] ) + F1 * ( r->IQ[12] + r->IQ[8] )\
	       + F2 * ( r->IQ[11] + r->IQ[9] ) + F3 *	r->IQ[10] ) >> 16;
#else
#define DEMOD_16( IV, QV )						\
	IV   = ( F0 * ( r->IQ[ 6] + r->IQ[0] ) + F1 * ( r->IQ[ 5] + r->IQ[1] )\
	       + F2 * ( r->IQ[ 4] + r->IQ[2] ) + F3 *	r->IQ[ 3] ) / 65536; \
	QV   = ( F0 * ( r->IQ[13] + r->IQ[7] ) + F1 * ( r->IQ[12] + r->IQ[8] )\
	       + F2 * ( r->IQ[11] + r->IQ[9] ) + F3 *	r->IQ[10] ) / 65536;
#endif
/*---------------------------------------------------------------------*/
/*----- PROTOTYPES ----------------------------------------------------*/
/*---------------------------------------------------------------------*/
static	int	DECODER 		( int bKanal, RXBASE *r );
static	int	BAUD_SYNC2		( RXBASE *r );
static	void	rx2400_InitScrambler	( RXBASE *r );
static	int	rx2400_Scrambler	( int dibit, RXBASE *r );
static	void	rx2400train		( int bKanal, int bit, RXBASE *r );

/*----- xxxx -----*/

/*=====================================================================*\
	dequeued DATAqueue
	return : 1 BUSY
		 2 IRQ Queue voll
\*=====================================================================*/
void	rx2400		( int bKanal, unsigned char *FIFO, int len )
{
	int		state, val;
	long	SAMPLE;
	RXBASE	act, *r;

/*---------------------------------------------------------------------*/
	act   = T30pars[bKanal]->ms.rb;
	state = act.STATE;
	r     = &act;

/*---------------------------------------------------------------------*/
	while( len-- )
	{


/*------------------------------------------------- 6 Sekunden Test -----*/
if(act.carrier) act.carriercount = 0;
else act.carriercount++;
if(act.carriercount >= 8000l*6l) DCN0_Abbau( 0x11,T30pars[bKanal]);

/*------------------------------------------------- 300 baud Test   -----*/
/*-----  -----*/
/*-----  -----*/
/*-----  -----*/
#ifdef RD_B1
	if( GetCardVersion() ) /* > B1 1.4 */
#endif
	if (test300(revPCMtab[*FIFO],&act.baud300) > 4)
	{ debug_S("Flags detected in 2400 bps\n");
      if(act.RX_SignalDetect) T30pars[ bKanal ]->carrierLost = 1;
      else		    T30pars[ bKanal ]->dochKeinFax = 1;
	  break;
    }

/*------- Werte schieben ( I und Q Array auf einen Schlag !! ) --------*/
	  memcpy( (char *) &act.IQ[0], (char *) &act.IQ[1], 52 );

/*------- IQ berechnen ------------------------------------------------*/
	  val = (int) *FIFO++;
	  if( LongRevPCMtab[ val & 0x0fe ] > act.SIGMAX )
		act.SIGMAX = LongRevPCMtab[ val & 0x0fe ];

	  SAMPLE   = LongRevPCMtab[ val ] / act.AGCVAL;
	  act.IQ[ 6] = SAMPLE * sinRx[ act.SINDEX ];
	  act.IQ[13] = SAMPLE * sinRx[ act.CINDEX ];
	  act.SINDEX = act.nextIND[ act.SINDEX ];
	  act.CINDEX = act.nextIND[ act.CINDEX ];

/*---------------------------------------------------------------------*/
	  switch( state )
	  { case 0 :
		act.restSamples--;
		if( act.restSamples <= 0 ) state = 1;
		break;
	    case 1 :
		r->AGCNEU += r->SIGMAX;
		--r->AGCCNT;
		if( r->AGCCNT )
		{ r->AGCVAL = ( r->AGCVAL + ( r->AGCNEU >> 10 ) ) >> 2;
		  r->AGCCNT = 3;   /*- 1 Interval ð 3Baud    -*/
		  r->AGCNEU = r->SIGMAX = 0;
		  if( r->AGCVAL < 5000 ) r->AGCVAL = 5000;
		}
		r->restSamples	= r->MODULATIONEN ? 3 : 2;
		r->MODULATIONEN = r->MODULATIONEN == 2 ? 0 : r->MODULATIONEN + 1;
		state = 2;
		break;
	    case 2 :
		DEMOD_16( r->LRECI, r->LRECQ );
		state = 3;
		break;
	    case 3 :
		state = DECODER( bKanal, r );
		break;
	    case 4 :
		state = BAUD_SYNC2(r);
		break;
	  }
	}
	act.STATE	  = state;
	T30pars[bKanal]->ms.rb = act;
	CARRIER( bKanal ) = act.carrier;
}
/*=====================================================================*\
	Synchronisieren der Phase
		Bedingung :	41.72ø << Q/I >> 47.98ø
		Regelung  :	ñ1.7øgrad
\*=====================================================================*/
static	int	DECODER 	( int bKanal, RXBASE *r )
{
	int	PHASE, sign, dibit;
	long	RI, RQ;
	static	int DiBi[4] = {  0,  1,  3,  2 };

/*---------------------------------------------------------------------*/
	DEMOD( RI, RQ );

/*----- PhasenSynchronisation -----------------------------------------*/
	sign = ( RQ < 0 && RI >= 0 ) || ( RI < 0 && RQ >= 0 );
	if( ( Mabs( RQ ) > Mabs( RI ) && !sign )
	 || ( Mabs( RQ ) < Mabs( RI ) &&  sign ) )
	{ r->SINDEX++; r->CINDEX++;
	  if( r->SINDEX >= MAXINDS ) r->SINDEX -= MAXINDS;
	  if( r->CINDEX >= MAXINDS ) r->CINDEX -= MAXINDS;
	}
	if( ( Mabs( RQ ) < Mabs( RI ) && !sign )
	 || ( Mabs( RQ ) > Mabs( RI ) &&  sign ) )
	{ r->SINDEX--; if( r->SINDEX < 0 ) r->SINDEX += MAXINDS;
	  r->CINDEX--; if( r->CINDEX < 0 ) r->CINDEX += MAXINDS;
	}

/*----- Decoder -------------------------------------------------------*/
	if( RI >= 0 ) PHASE = RQ >= 0 ? 0 : 1; /*-   0ø:  90ø Grad */
	else	      PHASE = RQ >= 0 ? 3 : 2; /*- 270ø: 180ø Grad */

	dibit	   = DiBi[ ( r->OLDPHAS - PHASE ) & 0x03 ];
	r->OLDPHAS = PHASE;

/*----- Descrambler / Training ----------------------------------------*/
	if( RX_TRAIN( bKanal)  )  rx2400train( bKanal, dibit, r );
	else if( r->carrier  )
	{ T30PARAMS *tp = T30pars[ bKanal ];
	  dibit = rx2400_Scrambler( dibit, r );
	  if( tp->numEOL < 3 )
		  tp->generateSFF( tp, &r->sff, 0x02, dibit );
	}
	return( 4 );
}
/*=====================================================================*\
\*=====================================================================*/
static	int	BAUD_SYNC2	( RXBASE *r )
{
	int	RI, RQ;
	long	B_ERR;

/*---------------------------------------------------------------------*/
	DEMOD_16( RI, RQ );
	r->carrier =
	  Mabs( r->LRECI ) + Mabs( r->LRECQ ) + Mabs( RI ) + Mabs( RQ )
		< SIGLEV ? 0 : 1;
/*---------------------------------------------------------------------*/
	B_ERR = ( (long) ( RI - r->LRECI ) ) * ( RI + r->LRECI )
	      + ( (long) ( RQ - r->LRECQ ) ) * ( RQ + r->LRECQ );
	     if( B_ERR >  SCHWELL ) r->restSamples++;
	else if( B_ERR < -SCHWELL ) r->restSamples--;
	return( 0 );
}
/*=====================================================================*\
	DeScrambler   1 + x-6 + x-7
	rxScramBuf bei Entry

	 123456789012x	x : 1 Guard 32 angeschlagen
	 2109876543210	BitPos
\*=====================================================================*/
static	int	rx2400_Scrambler( int dibit, RXBASE *r )
{
	int  scram, bit1, bit0, mask1, mask2;
	long S;

	S    = r->rxScramBuf;
	bit1 = ( dibit >> 1 ) & 0x01;
	bit0 = dibit & 0x01;

/*---------------------------------------------------------------------*/
       mask1 = mask2 = 0;
       if( r->rxDeltaCnt > 0 ) r->rxDeltaCnt--;
       if(   ( ( S >> 1 ) ^ bit1 )
	   & ( ( S >> 4 ) ^ bit1 )
	   & ( ( S >> 5 ) ^ bit1 ) & 0x01 ) r->rxScramCnt = 32;
       else
       { if( ( r->rxScramCnt-- <= 0 ) && !r->rxDeltaCnt )
	 { r->rxScramCnt = 32;
	   r->rxDeltaCnt = 34;
	   mask1 = 1;
	 }
       }

       if( r->rxDeltaCnt > 0 ) r->rxDeltaCnt--;
       if(   ( ( S >> 2 ) ^ bit0 )
	   & ( ( S >> 5 ) ^ bit0 )
	   & ( ( S >> 6 ) ^ bit0 ) & 0x01 ) r->rxScramCnt = 32;
       else
       { if( r->rxScramCnt-- <= 0 && !r->rxDeltaCnt )
	 { r->rxScramCnt = 32;
	   r->rxDeltaCnt = 34;
	   mask2 = 1;
	 }
       }
       scram = (int)(( (( bit1 ^ (S >> 7) ^ (S >> 6) ^ S )     & 0x01 ) << 1 )
		     | (( bit0 ^ (S >> 8) ^ (S >> 7) ^ mask1 ) & 0x01 ) );
       r->rxScramBuf = ((( S >> 2 ) | ( bit1 << 11 ) | ( bit0 << 12 )) & 0x1ffe )
	       | mask2;
/*---------------------------------------------------------------------*/
	return( scram );
}
/*=====================================================================*\
\*=====================================================================*/
void	rx2400init	( int bKanal )
{
	RXBASE *r = &T30pars[bKanal]->ms.rb;
	int	i, j;

	memset( (char*) r, 0, sizeof( RXBASE ) );
	r->restSamples	 = 1;
	r->AGCVAL	 = 8l * 8000l;
	r->AGCCNT	 = 3;
	r->CINDEX	 = 200;
	rx2400_InitScrambler( r );

	r->nextIND = T30pars[bKanal]->INDICES;
	for( i = 0, j = 20; i < 800; i++, j++ )
	{ if( j >= 800 ) j = 0;
	  r->nextIND[i] = j;
	}
	SFFinitLine( T30pars[bKanal], &r->sff, 1 );
}
/*=====================================================================*\
	Scrambler Vorbesetzung fr Trainingssegment 4
	Bitposition x- 0.1234.5678.9012
	Wert	       0.0111.1000.0000  0x780

\*=====================================================================*/
static	void	rx2400_InitScrambler( RXBASE *r )
{
	r->rxScramBuf = 0x03c;
	r->rxScramCnt = 32;
	r->rxDeltaCnt = 0;
}
/*=====================================================================*\
\*=====================================================================*/
static	void rx2400train     ( int bKanal, int bits, RXBASE *r )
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
		     debug_C('1' );
		   }
		   break;
/*------- 50 SI Phasenwechsel von 180ø ----------------------------------*/
	  case 1 : if( bits == PHASE180 || r->Zaehler < 30 )
		   { if( bits == PHASE180 ) r->Zaehler++;
		     else		    r->Zaehler = 0;
		     break;
		   }
/*----- debug_S("2400 er Signal"); -----*/
/*----- xxxx -----*/
r->RX_SignalDetect = 1;

		   debug_C('2' );
		   r->Zaehler = 0;
		   rx2400_InitScrambler( r );
		   TRAIN_PHASE( bKanal ) = 2;
		   /* kein break */

/*------- 1074 SI Phasenwechsel von 0ø + 180ø -------------------------*/
	  case 2 : di = trainSeg4( &r->rxScramBuf, PHASE180, PHASE0 );
		   if( ++r->Zaehler >= 1074 )
		   { TRAIN_PHASE( bKanal ) = 3;
		     /* debug_C('3' ); */
		     r->Zaehler     = 0;
		     r->rxScramBuf &= 0x0fff;	/* ca 2% */
debug_I( r->numErrs, 10 );
		     RX_TRAIN_OK(bKanal) = (unsigned char) ( r->numErrs > 20 ? 0 : 1 );
		   }
		   else if( di != bits ) r->numErrs++;
		   break;

/*------- 8 SI scrambled Eggs -----------------------------------------*/
	  case 3 : di = rx2400_Scrambler( bits, r );
		   r->Zaehler++;
		   if( di != 3 )
		   { if( ++r->Zaehler >= 8 )
		     { TRAIN_PHASE( bKanal ) =
			( unsigned char ) ( TRAIN_TCF( bKanal ) ? 4 : 5 );
		       debug_C('4' );
		       r->Zaehler = 0;
		       if( TRAIN_TCF( bKanal ) ) goto next;
		     }
		   }
		   break;

/*------- TCF 1.5 sec ñ 10% scrambled 0s -> ~2400 TRI - ~1800 DIBITS --*/
	  case 4 : di = rx2400_Scrambler( bits, r );
next :		   r->Zaehler++;
		   if( di )
		   { if( r->Zaehler > 1000 )
		     { TRAIN_PHASE( bKanal ) = 5;
		       debug_C( '5' );
		     }
		   }
		   break;
/*---------------- nach TCF bis Ende Carrier Warten !! ----------------*/
	  case 5 : if( r->carrier && TRAIN_TCF( bKanal ) ) break;
debug_I( r->Zaehler, 10 );
		   InitializeECMparams( T30pars[ bKanal] );
		   RX_TRAIN( bKanal ) = 0;
		   TRAIN_PHASE( bKanal ) = 0xffff;
		   debug_C( 'x' );
		   break;
	}
}
