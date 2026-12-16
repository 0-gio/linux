/*=====================================================================*\

	1200 Receiver :

	SIGNALFREQUENZ	Called	1200
	SIGNALFREQUENZ	Calling 2400
	BAUDFREQUENZ		 600
	SAMPLEFREQUENZ		8000

\*=====================================================================*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "rx1200.h"
#include "fdebug.h"
#include "modems.h"

/*---------------------------------------------------------------------------*\
		                       Bits_From_Line
\*---------------------------------------------------------------------------*/
static void V22_Bits_From_Line(MODEMS *ax, unsigned Bits) {
 int mask,nBits;

    ax->RxOutByte |= ((Bits & ((1<<ax->nRxBits) - 1)) << ax->RxOutBits);
    ax->RxOutBits += ax->nRxBits;

    mask=0xff;
    mask = (ax->DataBits==7) ? 0x7f : 0xff;
    nBits =     (ax->Parity) ? ax->DataBits + 1 : ax->DataBits; // ohne stopbit

    while(ax->RxOutBits > 12) {

	 if((ax->RxOutByte & 1)==0) {
		MODEMrxDataENQ1( ax,  (ax->RxOutByte >> 1)&mask);
		ax->RxOutBits -=  nBits;                             /*---- alle ----*/ 
		ax->RxOutByte >>= nBits;    /* kein test der parität */
		}	
	 ax->RxOutByte >>= 1;
	 ax->RxOutBits--;
	}
}/*Bits_From_Line*/



/*---------------------------------------------------------------------*/
/*----- MACROS --------------------------------------------------------*/
/*---------------------------------------------------------------------*/
#define csign(a,b) (a < 0 ? -b : b )
#define  sign(a)   (a < 0 ? -1 : 1 )
static	int  DiBi[4] = {  1,  0,  2,  3};
#ifndef max
#define max(a,b) ((a)>(b)?(a):(b))
#endif
/*---------------------------------------------------------------------*/
#define Demod(i,q)\
i = (int)(\
  ( ( r->IQ[ 0] + r->IQ[24] + r->IQ[ 2] + r->IQ[22] ) / B00 \
  + ( r->IQ[ 1] + r->IQ[23] ) / B01 \
  + ( r->IQ[ 3] + r->IQ[21] ) / B03 \
  + ( r->IQ[ 5] + r->IQ[19] ) / B05 \
  + ( r->IQ[ 6] + r->IQ[18] ) / B06 \
  + ( r->IQ[ 7] + r->IQ[17] ) / B07 \
  + ( r->IQ[ 8] + r->IQ[16] + r->IQ[ 9] + r->IQ[15] ) / B08 \
  + ( r->IQ[10] + r->IQ[14] + r->IQ[11] + r->IQ[13] + r->IQ[12] ) / B0c ) / r->AGCVAL ); \
q = (int)(\
  ( ( r->IQ[25 + 0] + r->IQ[25 + 24] + r->IQ[25 + 2] + r->IQ[25 + 22] ) / B00 \
  + ( r->IQ[25 + 1] + r->IQ[25 + 23] ) / B01  \
  + ( r->IQ[25 + 3] + r->IQ[25 + 21] ) / B03  \
  + ( r->IQ[25 + 5] + r->IQ[25 + 19] ) / B05  \
  + ( r->IQ[25 + 6] + r->IQ[25 + 18] ) / B06  \
  + ( r->IQ[25 + 7] + r->IQ[25 + 17] ) / B07  \
  + ( r->IQ[25 + 8] + r->IQ[25 + 16] + r->IQ[25 + 9] + r->IQ[25 + 15] ) / B08  \
  + ( r->IQ[25 +10] + r->IQ[25 + 14] + r->IQ[25 +11] + r->IQ[25 + 13] + r->IQ[25 +12] ) / B0c ) / r->AGCVAL);

/*---------------------------------------------------------------------*/
/*----- PROTOTYPES ----------------------------------------------------*/
/*---------------------------------------------------------------------*/
static	void	rx1200Func	 ( MODEMS *ax, V22BIS *r, int di );
static	void	rx2400Func	 ( MODEMS *ax, V22BIS *r, int qb );
static	void	rx1200train	 ( void *vv, int di );
static	void	rx1200trainCalled( void *vv, int di );
#ifndef _ICC
static	void	Decode1200	 ( void *ax );
static	void	Decode2400	 ( void *ax );
static	int	rx1200_Scrambler ( int dibit, V22BIS *r );
static	int	rx2400_Scrambler ( int qbit,  V22BIS *r );
#endif

/*=====================================================================*\
	Calling -> RX im HIGH Channel
	Kanalfilter [ Hochpass ] fr 2400 Hz Tr„ger
\*=====================================================================*/
static	int	KanalFlt2400	(  V22BIS  *r )
{
	return(   r->HP[ 1] + r->HP[15] ) / BP1
	      + ( r->HP[ 3] + r->HP[13] ) / BP3
	      + ( r->HP[ 5] + r->HP[11] ) / BP5
	      + ( r->HP[ 7] + r->HP[ 9] ) / BP7
	      +   r->HP[ 8]		  / BP8;
}
/*=====================================================================*\
	Called -> RX im LOW Channel
	Kanalfilter [ Tiefpass ] fr 1200 Hz Tr„ger
	!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
\*=====================================================================*/
static	int	KanalFlt1200	(  V22BIS  *r )
{
	return(( r->HP[4] + r->HP[16] ) / LP0
	     + ( r->HP[6] + r->HP[14] ) / LP2
	     + ( r->HP[7] + r->HP[13] ) / LP3
	     + ( r->HP[8] + r->HP[12] ) / LP4
	     + ( r->HP[9] + r->HP[11] + r->HP[10] ) / LP6 );
}
/*=====================================================================*\
	dequeued DATAqueue
	return : 1 BUSY
		 2 IRQ Queue voll
\*=====================================================================*/
void	rx1200		( MODEMS *ax, unsigned char *FIFO, int fifolen )
{
	static	int NMOD[3] = { 1, 2, 0 };
	int	i, val, IRECI, IRECQ, ERG2;
	V22BIS	*r = &ax->ms.v22;

/*---------------------------------------------------------------------*/
	for( i = 0; i < fifolen; i++ )
	{
/*------- Tiefpassfilter fr Duplex -----------------------------------*/
	  memcpy( r->HP, r->HP + 1, 16 * sizeof( int ) );
	  r->HP[16] = revPCMtab[ *FIFO++ ];
	  val = r->KanalFLT( r );
	  r->SIGMAX = max( r->SIGMAX, abs( val ));

/*------- AGC in DEMOD ------------------------------------------------*/
	  memcpy( r->IQ, r->IQ + 1, ( 2 * 25 - 1) * sizeof( int ) );
	  r->IQ[24] = ((long) val ) * SINCOS[ r->SP ];
	  r->IQ[49] = ((long) val ) * SINCOS[ r->CP ];
	  r->SP = r->nextZwert[ r->SP ];
	  r->CP = r->nextZwert[ r->CP ];

/*---------------------------------------------------------------------*/
	   switch( r->STATE )
	   { case  4 :
		Demod( IRECI, IRECQ );
		r->ERG1 = abs( IRECI ) + abs( IRECQ );
		r->STATE = 5;
		break;
	     case  6 :
		r->Decoder( ax );
		r->STATE = 7;
		break;
	     case  8 :
		if( r->aussen )
		{
		  Demod( IRECI, IRECQ );
		  ERG2	       = abs( IRECI ) +  abs( IRECQ );
		  r->B_ERR_SIG = r->BPLL2 * ( ERG2 - r->ERG1 ) + r->B_ERR_SIG / r->BPLL1;
		       if( r->B_ERR_SIG < -r->B_TRESH ) r->SNCWERT = -1;
		  else if( r->B_ERR_SIG >  r->B_TRESH ) r->SNCWERT =  1;
		  ERG2 += r->ERG1;
		       if( ERG2 > SIGLEV ) r->carrier = 1;
		  else if( ERG2 < SIGLEV ) r->carrier = 0;
		}
		r->STATE = 9;
		break;
	     case  9 :
		if( !r->V22BIS || ax->rxTRAIN  )
		{
		  r->AGCVAL = ( 3 * r->AGCVAL + r->SIGMAX / 6 ) >> 2;
		  if( r->AGCVAL < 5 ) r->AGCVAL = 5;
		  r->SIGMAX  = 0;
		}
		r->STATE = 10;
		if( r->SNCWERT < 0 )
		{ r->STATE = 11;
		  r->SNCWERT = 0;
		}
		break;
	     case 12 :
		if( r->SNCWERT > 0 )
		{ r->SNCWERT = 0;
		  break;
		}
		r->STATE = r->rxMODS == 1 ? 13 : 0;
		r->rxMODS = NMOD[ r->rxMODS ];
		break;
	     case 13 :
		r->STATE = 0;
		break;
	     default :
		r->STATE++;
		break;
	   }
	}

/*---------------------------------------------------------------------*/
	ax->CARRIER = r->carrier;
}
/*=====================================================================*\
\*=====================================================================*/
static	void	Decode1200	( void *vv )
{
	int	index, PHASE, IRECI, IRECQ;
	int	ERR, BITS;
	MODEMS *ax = ( MODEMS * ) vv;
	V22BIS *r  = &ax->ms.v22;

/*----- Phasen Synchronisation ----------------------------------------*/
	Demod( IRECI, IRECQ);
	ERR	       = csign( IRECI, IRECQ ) - csign( IRECQ, IRECI );
	r->PHI_ERR_SIG = ERR * r->PLL2	+ ( r->PLL1 * r->PHI_ERR_SIG ) / 10;

/*---------------------------------------------------------------------*/
	if( r->PHI_ERR_SIG >  r->P_TRESH )
	{ r->SP = nextPP[r->SP];
	  r->CP = nextPP[r->CP];
	}
	else if( r->PHI_ERR_SIG < -r->P_TRESH )
	{ r->SP = nextMM[r->SP];
	  r->CP = nextMM[r->CP];
	}

/*----- DECODE --------------------------------------------------------*/
	if( IRECI > 0  ) PHASE = IRECQ > 0 ? 0 : 1;  /*-   0ø :  90ø -----*/
	else		 PHASE = IRECQ > 0 ? 3 : 2;  /*- 270ø : 180ø -----*/
	index = ( r->OLDPHAS - PHASE ) & 3;
	BITS  = DiBi[index];
	r->OLDPHAS = PHASE;
	if( ax->rxTRAIN ) r->trn     ( ax, BITS );
	else		  rx1200Func ( ax, r, BITS );
}
/*=====================================================================*\
\*=====================================================================*/
static	void	Decode2400	( void *vv )
{
	int	index, PHASE, IRECI, IRECQ;
	int	ERR, BITS, DECI, DECQ;
	static	int	qb[] = { 0, 9, 1, 9, 2, 9, 3 };
	static	int	QB[4][4] =
	{ { 11 ,  9 , 6, 7 },	 /*----- ( 8+'11')( 8+'01')(4+'10')(4+'11') -----*/
	  { 10 ,  8 , 4, 5 },	 /*----- ( 8+'10')( 8+'00')(4+'00')(4+'01') -----*/
	  { 13 , 12 , 0, 2 },	 /*----- (12+'01')(12+'00')(0+'00')(0+'10') -----*/
	  { 15 , 14 , 1, 3 },	 /*----- (12+'11')(12+'10')(0+'01')(0+'11') -----*/
	};
	MODEMS *ax = ( MODEMS * ) vv;
	V22BIS	*r = &ax->ms.v22;

/*----- Phasen Synchronisation ----------------------------------------*/
	Demod( IRECI, IRECQ);

/*---------------------------------------------------------------------*/
	if( IRECI > 0 ) DECI = IRECI >	IQT ?  3 :  1;
	else		DECI = IRECI < -IQT ? -3 : -1;
	if( IRECQ > 0 ) DECQ = IRECQ >	IQT ?  3 :  1;
	else		DECQ = IRECQ < -IQT ? -3 : -1;


/*----- AGC -----------------------------------------------------------*/
	r->aussen = abs( DECI ) == 3 && abs( DECQ ) == 3;
	if( r->aussen && !ax->rxTRAIN )
	{ int i, q;

	  i = abs( IRECI ) - 3 * 512;
	  q = abs( IRECQ ) - 3 * 512;

	  if( abs( i ) > 110 && abs( q ) > 110 )
	  { if( i > 0 ) r->AGCVAL++;
	    else	r->AGCVAL--;
	    if( r->AGCVAL < 5 ) r->AGCVAL = 5;
	  }
	}
	BITS = QB[ qb[ DECI + 3 ] ][ qb[ DECQ + 3 ] ];
	if( !r->aussen	) goto xxx;
	ERR = ( IRECQ * DECI - IRECI * DECQ ) / ( DECI * DECI + DECQ * DECQ );
	r->PHI_ERR_SIG = ERR * r->PLL2	+ ( r->PLL1 * r->PHI_ERR_SIG ) / 10;

/*---------------------------------------------------------------------*/
	if( r->PHI_ERR_SIG >  r->P_TRESH )
	{ r->SP = nextPP[r->SP]; r->CP = nextPP[r->CP];
	}
	else if( r->PHI_ERR_SIG < -r->P_TRESH )
	{ r->SP = nextMM[r->SP]; r->CP = nextMM[r->CP];
	}

/*----- DECODE --------------------------------------------------------*/
xxx:	PHASE = BITS >> 2;
	index = ( PHASE - r->OLDPHAS ) & 0x03;
	r->OLDPHAS = PHASE;
	BITS  = ( DiBi[ index ] << 2) + ( BITS & 0x03 ) ;
	if( ax->rxTRAIN ) r->trn    ( ax, BITS );
	else rx2400Func( ax, r, BITS );
}
/*=====================================================================*\
\*=====================================================================*/
static	int	rx2400_Scrambler( int quad, V22BIS *r )
{
	int  squ;
	long S;
	S   = r->rxScramBuf;
	squ = (int) (( quad ^ ( S >> 10 ) ^ ( S >> 13 )) & 0x0f );
	r->rxScramBuf = ( S << 4 ) | quad;
	return( squ );
}
/*=====================================================================*\
\*=====================================================================*/
static	int	rx1200_Scrambler( int di, V22BIS *r )
{
	int  sdi;
	long S;

	S   = r->rxScramBuf;
	sdi = (int) (( di ^ ( S >> 12 ) ^ ( S >> 15 )) & 0x03 );
	r->rxScramBuf = ( S << 2 ) | di;
	return( sdi );
}
/*=====================================================================*\
\*=====================================================================*/
static	void	PLLinit ( V22BIS *r )
{
	r->PLL1    = PLL1_V22b;
	r->PLL2    = PLL2_V22b;
	r->P_TRESH = PHI_TRESH_V22b;

	r->BPLL1   = BPLL1_1200A;
	r->BPLL2   = BPLL2_1200A;
	r->B_TRESH = B_TRESH_1200A;
}
/*=====================================================================*\
\*=====================================================================*/
void	V22BISinit	( MODEMS *ax )
{
	V22BIS	*r = &ax->ms.v22;

/*---------------------------------------------------------------------*/
	memset( (char*) r, 0, sizeof( V22BIS ) );
	r->AGCACT = 2048;
	r->AGCVAL = 100;
	r->AGCCNT = 3;
	r->CP	  = 50;
	PLLinit( r );
	r->aussen = 1;

	if( ax->DataBits == 8 )
	{ r->NUMBITS = ax->Parity ? 10 : 9;
	  r->MASK    = 0xff;
	} else
	{ r->NUMBITS = ax->Parity ?  9 : 9;
	  r->MASK    = 0x7f;
	}

/*---------------------------------------------------------------------*/
	if( !ax->Initiator )
	{ r->trn       = rx1200trainCalled;
	  r->KanalFLT  = KanalFlt1200;
	  r->zwerte    = ZWERTE1200;
	  r->nextZwert = next30;
r->fc = 60;
debug_S( "RXINIT CALLED\n" );
	}
	else
	{ r->trn       = rx1200train;
	  r->KanalFLT  = KanalFlt2400;
	  r->zwerte    = ZWERTE2400;
	  r->nextZwert = next60;
r->fc = 30;
debug_S( "RXINIT CALLING\n" );
	}

/*---------------------------------------------------------------------*/
	r->Decoder = Decode1200;
	r->rxScramBuf = 0x00;
	r->txScramBuf = 0x03c;
}
/*=====================================================================*\
\*=====================================================================*/
static	void	rx1200train	( void *vv, int di )
{

	MODEMS *ax = ( MODEMS * ) vv;
	V22BIS *r  = &ax->ms.v22;

/*---------------------------------------------------------------------*/
	if( !r->carrier && ax->rxTRAINPHASE < 2 )
	{ ax->rxTRAINPHASE = 0;
	  PLLinit( r );
	  return;
	}

/*---------------------------------------------------------------------*/
	switch( ax->rxTRAINPHASE )
	{
/*------- Auf 1. ungescrambelte 11 warten -----------------------------*/
	  case 0 :
		if( di != 0x03 ) break;
		ax->rxTRAINPHASE = 1;
		r->Zaehler = 1;
		break;

/*------- 155 + 456 = 511 msec unscrambled 11s abwarten ---------------*/
	  case 1 :
		if( di == 0x03 ) r->Zaehler++;
		else		 r->Zaehler = 0;
		if( r->Zaehler < 365 ) break;

	     /*- Sender einschalten -----------------------------------*/
		 ax->txTRAINPHASE = 0;
		 ax->TXFUNK	  = tx1200TrainCont;
debug_S("TXFUNK=tx1200TrainCont --> rxTRN2\n");
		 ax->rxTRAINPHASE  = 2;
		 r->Zaehler = 0;
		 r->lastDib = di;
		 r->nS1     =  0;
		 r->rxScramBuf = 0x00;
		 break;

/*------- CHECK auf S1 : 100 msec 00 11 -> 60 Dibits ------------------*/
	  case 2 :
		if( ax->txTRAINPHASE < 2 ) break;
		if( di == 0 && r->lastDib == 3 ) r->nS1++;
		else if( di != 3 )

		{ if( r->nS1 > 20 )
		  { ax->rxTRAINPHASE = 4;
		    r->Zaehler	     = 0;
		    r->EXTENDEDMODE  = 1;
debug_S( " rx1200train():TRN4->V22bis " );
		    r->V22BIS  = 1;
		    r->aussen  = 0;
		    r->PLL1    = PLL1_2400;
		    r->PLL2    = PLL2_2400;
		    r->P_TRESH = PHI_TRESH_2400;
		    r->BPLL1   = BPLL1_1200B;
		    r->BPLL2   = BPLL2_1200B;
		    r->B_TRESH = B_TRESH_1200B;
		    r->Decoder = Decode2400;
		    r->SP+=14; r->CP +=14;
		    if( r->SP >= MAXINDEX ) r->SP -= MAXINDEX;
		    if( r->CP >= MAXINDEX ) r->CP -= MAXINDEX;
		    break;
		  }
		  else r->nS1 = 0;
		}
		r->lastDib = di;

		if( r->Zaehler++ >= 250 )    /*xxxxx mb round-trip delay mgl bis S1 !!! --*/
		{
		  ax->rxTRAINPHASE = 3;
		  r->Zaehler	   = 0;
		  r->EXTENDEDMODE  = 0;
debug_S( " rx1200train():TRN3->V22 " );
		  r->V22BIS  = 0;
		  r->aussen  = 1;
		  r->PLL1    = PLL1_1200;
		  r->PLL1    = PLL1_1200;
		  r->PLL2    = PLL2_1200;
		  r->P_TRESH = PHI_TRESH_1200;
		  r->BPLL1   = BPLL1_1200B;
		  r->BPLL2   = BPLL2_1200B;
		  r->B_TRESH = B_TRESH_1200B;
		  r->Decoder = Decode1200;
		  break;
		}
		break;

/*------- 270 ms +- 40 scrambled 11 - ca 150 Dibits -------------------*/
	  case 3 :
		di = rx1200_Scrambler( di, r );
        if( di == 0x03 ) r->Zaehler++;
	    else	      r->Zaehler = 0;

		if(r->Zaehler > 40) {
            debug_S( " rx1200train():TRN4 " );
            ax->rxTRAINPHASE  = 4;
		    r->Zaehler = 0;
        }
        break; 
/*------- WAIT 756 +- 10 ms -------------------------------------------*/
	  case 4 : di = rx1200_Scrambler( di, r );

		   if( r->EXTENDEDMODE ) {
                r->Zaehler = 0;
                debug_S(" EXTENDED MODE!! --> rxTRN5");
           }
		   else {
		         if( r->Zaehler++ < 300 ) break;
		         ax->rxTRAIN	    = 0;
           		 MODEMestablish( ax, 1200, "CONNECT 1200/V.22\r\n" );
           }
		   ax->rxTRAINPHASE = 5;
		   break;

	  case 5 :   /*---------------- eingefuegt (mb) ----*/ 
      	    di = rx2400_Scrambler( di, r );
            if(di == 0xf) r->Zaehler ++;
            else          r->Zaehler = 0;
            if(r->Zaehler > 100) {
	            ax->rxTRAIN	    = 0;
                MODEMestablish( ax, 2400, "CONNECT 2400/V.22b\r\n" );
            }    
            break;
	}
}
/*=====================================================================*\
\*=====================================================================*/
static	void	rx1200trainCalled	( void *vv, int di )
{
	MODEMS *ax = ( MODEMS * ) vv;
	V22BIS *r  = &ax->ms.v22;

	if( !r->carrier && ax->rxTRAINPHASE  < 2 )
	{ ax->rxTRAINPHASE  = 0;
	  PLLinit( r );
	  return;
	}

/*---------------------------------------------------------------------*/
	switch( ax->rxTRAINPHASE )
	{

/*------- Auf 1. ungescrambelte 11 warten -----------------------------*/
	  case 0 :
		   ax->rxTRAINPHASE = 1;
		   r->Zaehler = 0;
		   r->nS1     = 0;
		   r->lastDib = di;
debug_S( " rx1200trainCalled():TRN1 " );
		   break;
/*------- Detect S1 ---------------------------------------------------*/
	  case 1 :
		if( di == 0 && r->lastDib == 3 ) r->nS1++;
		else if( di != 3 )
		{ if( r->nS1 > 20 )
		  { ax->rxTRAINPHASE = 5;
		    r->Zaehler		   = 0;
		    r->EXTENDEDMODE	   = 1;
		    r->V22BIS  = 1;
		    r->aussen  = 0;
		    r->PLL1    = PLL1_2400;
		    r->PLL2    = PLL2_2400;
		    r->P_TRESH = PHI_TRESH_2400;
		    r->BPLL1   = BPLL1_1200B;
		    r->BPLL2   = BPLL2_1200B;
		    r->B_TRESH = B_TRESH_1200B;
		    r->Decoder = Decode2400;
		    r->SP+=14; r->CP +=14;
		    if( r->SP >= MAXINDEX ) r->SP -= MAXINDEX;
		    if( r->CP >= MAXINDEX ) r->CP -= MAXINDEX;
debug_S( " rx1200trainCalled():TRN5->V22bis " );
		    break;
		  }
		  else r->nS1 = 0;
		}
		r->lastDib = di;

/*------------- wenn in TX-Trainphase 5 ( unscr eggs ) kein S1 -> V22 -*/
		if( ax->txTRAINPHASE == 5 )
		{
		  ax->rxTRAINPHASE = 2;
		  r->Zaehler		 = 0;
		  r->EXTENDEDMODE	 = 0;
debug_S( " rx1200trainCalled():TRN2 " );
		  break;
		}
		break;

/*------- 155 ms +- 50 unscrambled 11 ---------------------------------*/
	  case 2 :
		r->Zaehler++;
		if( r->Zaehler > 20 )
		{ r->PLL1  = r->V22BIS ? PLL1_2400 : PLL1_1200;
		  r->PLL2  = r->V22BIS ? PLL2_2400 : PLL2_1200;
		  r->BPLL1 = BPLL1_1200B;
		  r->BPLL2 = BPLL2_1200B;
		}
		if( r->Zaehler < 90 ) break;
debug_S( " rx1200trainCalled():TRN3 " );
		r->Zaehler = 0;
		ax->rxTRAINPHASE  = 3;
		r->rxScramBuf = 0x00;

/*------- 2 Sec descramblen -------------------------------------------*/
	  case 3 :
		di = rx1200_Scrambler( di, r );
		if( r->Zaehler++ >= 1800 )
		{
debug_S( " rx1200trainCalled():TRN4 " );
		  ax->rxTRAINPHASE = 4;
		  r->Zaehler		 = 0;
		} else break;

/*------- 270 ms +- 40 scrambled 11 ( WAIT 756 +- 10 ms ) -------------*/
	  case 4 :
		ax->rxTRAINPHASE = 8;
		ax->rxTRAIN	 = 0;
		MODEMestablish( ax, 1200, "CONNECT 1200/V.22\r\n" );
		break;

/*------ V22Bis : detect 32 Bits gescrambled 1 ------------------------*/
	  case 5 :
		di = rx2400_Scrambler( di, r );
		if( di == 0x0f ) r->Zaehler++;
		else		 r->Zaehler = 0;
		if( r->Zaehler >= 8 )
		{
/*----- debug_S( "Í6Í" ); -----*/
debug_S( " rx1200trainCalled():TRN6 " );
		  ax->rxTRAINPHASE = 6;
		  r->Zaehler	   = 0;
		} else break;

/*---------------------------------------------------------------------*/
	  case 6 :
		di = rx2400_Scrambler( di, r );
		if( r->Zaehler++ >= 1800 )
		{ ax->rxTRAINPHASE = 8;
debug_S( " rx1200trainCalled():TRN8 " );
		  ax->rxTRAIN	   = 0;
		  MODEMestablish( ax, 2400, "CONNECT 2400/V.22b\r\n" );
		}
	}
}
/*=====================================================================*\
\*=====================================================================*/
static	void rx1200Func      ( MODEMS *ax, V22BIS *r, int di )
{
	static	int REV[4] = { 0, 2, 1, 3 };
	if( !r->carrier )
	{
	  r->nCarrier++;
	  if( r->nCarrier > 20 )
	  { MODEMfinishNoCarrier( ax );
	    ax->TXFUNK = NULL;
	    ax->RXFUNK = NULL;
debug_S("RXFUNK=NULL und TXFUNK=NULL\n");
	  }
	  return;
	} else r->nCarrier = 0;

/*---------------------------------------------------------------------*/
	di = rx1200_Scrambler( di, r );
    ax->nRxBits = 2;
    V22_Bits_From_Line(ax,  REV[ di ]);
}
/*=====================================================================*\
\*=====================================================================*/
static	void rx2400Func      ( MODEMS *ax, V22BIS *r, int qb )
{

/*---------------------------------------------------------------------*/
	if( !r->carrier )
	{
	  r->nCarrier++;
	  if( r->nCarrier > 20 )
	  { MODEMfinishNoCarrier( ax );
	    ax->TXFUNK = NULL;
	    ax->RXFUNK = NULL;
debug_S("RXFUNK=NULL und TXFUNK=NULL\n");
	  }
	  return;
	} else r->nCarrier = 0;

/*---------------------------------------------------------------------*/
	qb = rx2400_Scrambler( qb, r );

    ax->nRxBits = 4;
    V22_Bits_From_Line(ax, REVBYTE[(qb<<4)]);
}

