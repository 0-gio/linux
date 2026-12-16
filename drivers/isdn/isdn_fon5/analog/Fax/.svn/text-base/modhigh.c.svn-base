/*=====================================================================*\
\*=====================================================================*/
#include <string.h>
#include "faxcapi.h"
#include "modkerne.h"
#include "txhspeed.h"
#include "fdebug.h"

/*=====================================================================*\
	Initialisieren der Variablen
\*=====================================================================*/
void	txHighInit    ( int bKanal )
{
	TXHSPEED *r = &T30pars[bKanal]->ms.th;
	int	 i;

	memset( r, 0, sizeof( TXHSPEED ) );
	r->nInd = T30pars[ bKanal ]->INDICES;
	for( i = 0; i < 80; i++ ) r->nInd[i] = i + 1;
	r->nInd[79] = 0;
}
/*=====================================================================*\
	Trainscrambler Vorbesetzung  010.1010  0x2a
\*=====================================================================*/
int	trainSegV29	( unsigned long *scram, int phase1, int phase0	)
{
	int	di;

	di	 = (int ) ( *scram & 0x01 );
	*scram >>= 1;
	*scram	|= ( (( *scram ) ^ di ) & 0x01 ) << 6;
	return( di ? phase1 : phase0 );
}
