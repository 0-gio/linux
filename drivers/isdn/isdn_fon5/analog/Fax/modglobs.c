/*=====================================================================*\
	Modem Globals
\*=====================================================================*/
#include	<stdio.h>
#include	"faxcapi.h"
#include	"modkerne.h"
/*---------------------------------------------------------------------*/
void ( *RX_FUNK[MAX_CHANNELS]  )( int bKanal, unsigned char *F, int len ) = { NULL, NULL };
int	 ( *TX_FUNK[MAX_CHANNELS]  )( int bKanal )	   = { NULL, NULL };
int	 ( *TX_TRAIN[MAX_CHANNELS] )( int bKanal )	   = { NULL, NULL };

/*---------------------------------------------------------------------*/
/*----- STATUSREGISTER ------------------------------------------------*/
/*---------------------------------------------------------------------*/
MODEMSTATUS ModemStatus[ MAX_CHANNELS ];

/*=====================================================================*\
\*=====================================================================*/
void	ResetModem	( int bKanal )
{
	CARRIER( bKanal ) = 0;
	if( T30pars[ bKanal ] )
    {
		if( !T30pars[bKanal]->useV34)
		{
			RX_FUNK[bKanal]   = NULL;
			TX_FUNK[bKanal]   = TX_TRAIN[bKanal] = NULL;
			RX_TRAIN(bKanal ) = 0;
		}
		txDataQinit( bKanal );
		rxDataQinit( bKanal );
		T30pars[ bKanal ]->dochKeinFax = 0;
	}
}
