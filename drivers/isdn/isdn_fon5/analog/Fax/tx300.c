/*=====================================================================*\

	RECEIVER PART 300 BAUD Modem
	300 Baud MODEM auf 1750Hz +- 100Hz TrÑger

		0 wird auf 1850Hz Åbertragen
		1 wird auf 1650Hz Åbertragen

\*=====================================================================*/
#include <stdio.h>
#include <string.h>
#include "faxcapi.h"
#ifndef FAXGSM
#include "tx300.h"
#endif
#include "modkerne.h"
#include "fdebug.h"

/*=====================================================================*\
	1 Bit in 3.333 msec -> 26.666 Punkte bei 8kHz
	---->	bei jedem 3. Bit 27 Punkte rausgeben
\*=====================================================================*/
void   itx300	( TX300 *tx, int bKanal, int Bit )
{


#ifdef FAXGSM
	T30PARAMS *tp = T30pars[ bKanal ];
	unsigned char b[16];

	tx->lastBit = tx->lastBit << 1;
	if( Bit ) tx->lastBit |=  1;

/*---------------------------------------------------------------------*/
	if( ++tx->nBits >= 8 )
	{ b[0] = b[2] = b[4] = b[6] = b[8] = b[10] = b[12] = b[14] = 0x11;
	  b[1] = b[3] = b[5] = b[7] = b[9] = b[11] = b[13] = b[15] = (unsigned char )( tx->lastBit & 0x0ff );
	  tx->nBits = tx->lastBit = 0;

	  switch( tp->TX300BYTES )	/* ohne breaks !! */
	  { case 16 : txAnalENQ( bKanal, b, 16 );
	    case  8 : txAnalENQ( bKanal, b,  8 );
	    case  4 : txAnalENQ( bKanal, b,  8 );
	  }

	}
#else
	int	i, points,phi,sind;
	unsigned char	 sinT[27];

	/*--------------------------------------------------------------------*/
	points	  = tx->nBits ? 27 : 26;
	if( ++tx->nBits > 2 ) tx->nBits = 0;

	if(Bit) phi = 33;  /*----- 1650 Hz -----*/
	else	phi = 37;  /*----- 1850 Hz -----*/

	/*--------------------------------------------------------------------*/
	sind  = tx->SININD;
	for(i=0;i<points;i++) {
	    sinT[i] = sin50[sind];
	    sind += phi;
	    if(sind >= MAXSIN50) sind -= MAXSIN50;
	    }
	tx->SININD = sind;

	txAnalENQ( bKanal, sinT, points );

	/*---------------------------------------------------------------------*/
#endif
}
/*=====================================================================*\
\*=====================================================================*/
void	tx300init	( int bKanal )
{
	memset( &T30pars[bKanal]->ms.t3, 0, sizeof( TX300 ) );


#ifndef FAXGSM
	{ unsigned char tt[300];
	  memset( tt, 0xaa, 300 );
	  txAnalENQ( bKanal, tt, 300 );
	  txAnalENQ( bKanal, tt, 300 );
	}
#else
#ifdef FDEBUG
{ char s[100]; sprintf( s, "TX300 Init RX %d TX %d\n",T30pars[bKanal]->RX300BYTES, T30pars[bKanal]->TX300BYTES ); debug_KS(bKanal,s);}
#endif
#endif
}

