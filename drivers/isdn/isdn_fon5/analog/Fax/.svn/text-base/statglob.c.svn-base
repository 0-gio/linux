#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/*---------------------------------------------------------------------*/
#include "faxcapi.h"
#include "modem.h"
#include "faxcapi.h"
#include "fdebug.h"
#include "modkerne.h"

/*---------------------------------------------------------------------*/
/*----- GLOBALS -------------------------------------------------------*/
/*---------------------------------------------------------------------*/
T30PARAMS *T30pars[MAX_CHANNELS] = {(T30PARAMS *) 0 };
void	( *STATES[ MAX_CHANNELS ] ) ( int msg, T30PARAMS *tp )
	 = { NULL };

/*=====================================================================*\
\*=====================================================================*/
int	AllocT30	( int bKanal )
{
	T30PARAMS *tmp;

	if( T30pars[bKanal] ) tmp = T30pars[bKanal];
	else				  tmp = (T30PARAMS * ) CA_MALLOC( sizeof( T30PARAMS ) );

	if( tmp )
	{
#ifdef FDEBUG
{ char s[100]; sprintf( s, "AllocT30 %d Bytes ok\n", sizeof( T30PARAMS ) ); debug_KS( bKanal, s );
}
#endif
	  memset( tmp, 0, sizeof( T30PARAMS ));
	  T30pars[bKanal] = tmp;
	  T30pars[bKanal]->inUse     = MAGIC_INUSE;
	  T30pars[bKanal]->bKanal    = bKanal;

#ifdef FAXGSM
	  initIRQs( T30pars[ bKanal ] );
#endif
	  return( 0 );
	}
	return( 1 );
}
/*=====================================================================*\
\*=====================================================================*/
void	FreeT30 	( int bKanal )
{
	if( T30pars[bKanal] )
	{ CA_FREE( T30pars[bKanal] );
debug_KS( bKanal, "FreeT30\n" );
	}
	T30pars[ bKanal ] = NULL;
}
/*=====================================================================*\
\*=====================================================================*/
void	runterfahren  ( int bKanal )
{
	T30PARAMS *tp = T30pars[ bKanal ];
/*---------------------------------------------------------------------*/
	ResetModem( bKanal );
	RX_FUNK[bKanal]   = NULL;
	TX_FUNK[bKanal]   = TX_TRAIN[bKanal] = NULL;
	RX_TRAIN(bKanal ) = 0;

	if( STATES[ bKanal ] )
	{ if( tp ) ( STATES[ bKanal ] ) ( M_ABORT, tp );
	  STATES[ bKanal ] = NULL;
	}
	debug_KS( bKanal, "RunterGefahren\n" );
}
