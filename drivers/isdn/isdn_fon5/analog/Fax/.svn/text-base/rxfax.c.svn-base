/*=====================================================================*\
\*=====================================================================*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "faxcapi.h"
#include "modkerne.h"
#include "sff.h"
#include "t30.h"
#include "fdebug.h"

/*=====================================================================*\
\*=====================================================================*/
int	rxFaxOK 	( T30PARAMS *tp )
{
	int   maxCum;

	maxCum = NCPDgetResolution( tp->bKanal ) ? 12 : 6;
#ifdef FDEBUG
{ char s[100];
	sprintf( s, "RXFAXOK( %d, cum %d, lines %d )\n", tp->numErrs, tp->cumErrs, tp->actLine );
	debug_KS( tp->bKanal, s );
}
#endif
	return( tp->carrierLost ||
		tp->cumErrs > maxCum ||
		tp->numErrs > tp->actLine / 10 ? 0 : 1 );
}
/*=====================================================================*\
\*=====================================================================*/
int	rxFaxRTCcont	( T30PARAMS *tp )
{
	if( tp->RXfinish ) /* SQDataFILL(tp) <= 0 ) */
	{
	  if( tp->numEOL >= 2 )  /* RTC */
	  { debug_KS( 0, "END-OF-FAX\n" );
	    return( 0 );
	  }
	}
#ifdef FAXGSM
	if( !gsmRX_FUNK )
#else
	if( !RX_FUNK[ tp->bKanal ] )
#endif
	{ debug_S( "RX_FUNK finished" );
	  return( 0 );
	}
	return( 1 );
}
