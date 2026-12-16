/*=====================================================================*\
	Tonale Funktionen
\*=====================================================================*/
#include <stdio.h>
#include <string.h>
#include "faxcapi.h"
#include "modkerne.h"
#include "fdebug.h"

/*=====================================================================*\
\*=====================================================================*/
int	txTonal ( int bKanal )
{
	unsigned char	 buff[150];
	int	len;
/*---------------------------------------------------------------------*/
	while( txAnalFill( bKanal )  < nMSIZE )
	{
	  if( txDataLeer( bKanal ) )
	  { TXBusy( bKanal )  = 0;
	    return( 0 ); /* finished */
	  }
	  len = txDataDEQ( bKanal, buff, 150 );
	  txAnalENQ( bKanal, buff, len );
	}
	return( 1 );
}
