/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#include <string.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include "faxcapi.h"
#include "modkerne.h"
#include "globals.h"
#include "txhspeed.h"
#include "fdebug.h"

/*=====================================================================*\
\*=====================================================================*/
void	rx64kbInit(int bKanal )
{
    RXV17 *r = &T30pars[bKanal]->ms.r14;
    memset( r, 0, sizeof(RXV17));
    r->bKanal = bKanal;
    debug_KS( bKanal, "RX64kbInit - SFFinit-------------\n" );
    SFFinitLine( T30pars[bKanal], &r->sff, 1 );
}
/*=====================================================================*\
\*=====================================================================*/
void	rx64kb	(int bKanal, unsigned char *fifo, int len  )
{
	T30PARAMS *tp = T30pars[ bKanal ];
    RXV17     *r  = &T30pars[bKanal]->ms.r14;
	int		  i;


	if( RX_TRAIN( bKanal ) )
	{
/*---------------------------------------------------------------------*/
		if( TRAIN_TCF( bKanal ) )
		{
			switch( TRAIN_PHASE( bKanal ) )
			{
			   case 0 :
				   r->count = r->Signr = 0;
				   TRAIN_PHASE( bKanal ) = 1; /* kein break ! */
			   case 1: /* max 1 Sek = 1*8000 Samples FF zählen */
#ifdef FDEBUG
{ char s[100]; sprintf( s, "Num %d %d", r->Signr, r->count ); debug_KS( bKanal, s );
#if 0
for( i = 0; i < len; i += 8 )
	CA_PRINTF( "0x%02x 0x%02x 0x%02x 0x%02x 0x%02x 0x%02x 0x%02x 0x%02x",
		fifo[i  ],fifo[i+1],fifo[i+2],fifo[i+3], fifo[i+4],fifo[i+5],fifo[i+6],fifo[i+7] );
#endif
}
#endif
				   for( i = 0; i < len; i += 4 ) 
					   if( fifo[i] == 0x0ff ) r->count++;
				   r->Signr += len;
				   if( r->Signr < 8000 && r->count <= 110 ) return;
			}
			RX_TRAIN_OK(bKanal) = r->count > 110 ? 1 : 0;
			RX_TRAIN( bKanal ) = 0;
#ifdef FDEBUG
{ char s[100]; sprintf( s, "RX64k TRAIN TCF finished - Count %d Samples %d\n", r->count, r->Signr );
	debug_KS( bKanal, s );
}
#endif
			return;
		}
		InitializeECMparams( tp );
		RX_TRAIN( bKanal ) = 0;
		debug_KS( bKanal, "RX64k TRAIN finished ----------\n" );
		tp->numEOL = 0;
		r->RX_SignalDetect = r->count = 0;
	}


/*---------------------------------------------------------------------*/
	if( !r->RX_SignalDetect )
	{
		r->count += len;
#ifdef FDEBUGxx
		CA_PRINTF( "B%d : NoSigLen  %d", bKanal, r->count );
		for( i = 0; i < len; i += 8 )
			CA_PRINTF( "0x%02x 0x%02x 0x%02x 0x%02x 0x%02x 0x%02x 0x%02x 0x%02x",
			fifo[i  ],fifo[i+1],fifo[i+2],fifo[i+3], fifo[i+4],fifo[i+5],fifo[i+6],fifo[i+7] );
#endif
	}

/*---------------------------------------------------------------------*/
	while( len-- )
    {
	  if( tp->numEOL < 3 )
		  tp->generateSFF( tp, &r->sff, 0x80, *fifo++ );
	  else { debug_C( '3' ); break; }
    }

/*---------------------------------------------------------------------*/
	if( !r->RX_SignalDetect )
	{
		if( tp->PPSframes ) 
		{
#ifdef FDEBUG
char s[100]; sprintf( s, "Fax in Sync after %d Samples!!\n", r->count ); debug_KS( bKanal, s );
#endif
			r->RX_SignalDetect = 1;
		}
		else if( r->count > 3*8000 ) /* nach 3 Sek kein gültiges Frame */
		{
			debug_KS( bKanal, "Doch Kein Fx in rx64k\n" );
			tp->dochKeinFax = 1;
		}
	}
}
/*=====================================================================*\
\*=====================================================================*/
#define BSIZE 128
int	tx64kbTrainCont	 ( int bKanal )
{
	T30PARAMS	  *tp = T30pars[bKanal];
	unsigned char buffer[BSIZE];
	int i;

	memset( buffer, 0xff, BSIZE );
	for( i = 0; i < 4; i++ ) AQDataENQU( tp, buffer, BSIZE );
	TX_FUNK[bKanal]  = tx64kb;
	TXBusy( bKanal ) = TRAIN_TCF( bKanal ) ? 1 : 0;
	debug_KS( bKanal, "Tx64k train DONE\n" );

	return( 0 );
}
/*=====================================================================*\
\*=====================================================================*/
int	tx64kb  ( int bKanal )
{
	T30PARAMS	  *tp = T30pars[bKanal];
	unsigned char buffer[BSIZE];
	int			  len;
#ifdef FDEBUG
	static int fini[MAX_CHANNELS] = { 0, 0 };
#endif

/*---------------------------------------------------------------------*/
	while( txAnalFill( bKanal ) < nMSIZE )
	{
	  len = txDataFILL( bKanal );
	  if ( len <= 0 )
	  { 
#ifdef FDEBUG
		char *s = "---- 6464646464646464646646---------\n";
		if( !fini[bKanal] ) { debug_KS( bKanal, s  ); }
		fini[bKanal] = 1;
#endif
		TXBusy( bKanal ) = 0;
	    return( 0 ); /* finished */
	  }

	  if( len > BSIZE ) len = BSIZE;
	  TXDataDEQ(tp, buffer, len );
	  AQDataENQU( tp, buffer, len );
	}

/*---------------------------------------------------------------------*/
#ifdef FDEBUG
	fini[bKanal] = 0;
#endif
	return( 1 );
}
