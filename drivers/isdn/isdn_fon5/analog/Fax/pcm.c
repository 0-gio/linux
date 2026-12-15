/*=====================================================================*\
	PCM Tabelle hin und zurÅck
	siehe Include File [ wir durch gentab generiert ]
\*=====================================================================*/
#include <string.h>
#include <stdlib.h>
#include "faxcapi.h"
#include "modkerne.h"
#include "fdebug.h"
#include "ccitt.h"
unsigned char *PCMtab = NULL;
#if 0
unsigned char *wHufLUT = NULL;
unsigned char *bHufLUT = NULL;
#endif
/*=====================================================================*\
\*=====================================================================*/
static	int PCMgen( int iVal )
{
	int sign, seg, off;

/*---------------------------------------------------------------------*/
	if( iVal < 0 )
	{ sign = 0x80;
	  iVal = -iVal;
	} else sign = 0;

/*---------------------------------------------------------------------*/
	       if( iVal >= 2048 )
	{ seg = 7; off = ( iVal >> 7 ) & 0x0f;
	} else if( iVal >= 1024 )
	{ seg = 6; off = ( iVal >> 6 ) & 0x0f;
	} else if( iVal >=  512 )
	{ seg = 5; off = ( iVal >> 5 ) & 0x0f;
	} else if( iVal >=  256 )
	{ seg = 4; off = ( iVal >> 4 ) & 0x0f;
	} else if( iVal >=  128 )
	{ seg = 3; off = ( iVal >> 3 ) & 0x0f;
	} else if( iVal >=   64 )
	{ seg = 2; off = ( iVal >> 2 ) & 0x0f;
	} else if( iVal >=  32 )
	{ seg = 1; off = ( iVal >> 1 ) & 0x0f;
	} else
	{ seg = 0; off = ( iVal >> 1 ) & 0x0f;
	}
	iVal = REVBYTE[ sign | ( seg << 4 ) | off ];
	return( iVal ^ 0x0aa );
}
/*=====================================================================*\
\*=====================================================================*/
#if 0
#define MAXHUFLEN	13				/* maximal 13 Bit HufmanCode */
#define LUTENTRIES ( 1<<MAXHUFLEN )	/* 8k LUTSIZE */
#define CCITT_LEN	104
static void	GenerateHufLUTs	( void )
{
	int		 inIndex;

/*---------------------------------------------------------------------*/
	memset( wHufLUT, 0xff, LUTENTRIES );
	memset( bHufLUT, 0xff, LUTENTRIES );

	for( inIndex = 0; inIndex < CCITT_LEN; inIndex++)
	{
		memset(	wHufLUT + ( whiteTable[inIndex].bits >> 3 ), /* in Table auf 16 Bits */
				inIndex,
				1 << ( MAXHUFLEN - whiteTable[inIndex].nbits ));

		memset(	bHufLUT + ( blackTable[inIndex].bits >> 3 ), /* in Table auf 16 Bits */
				inIndex,
				1 << ( MAXHUFLEN - blackTable[inIndex].nbits ));
	}
}
#endif
/*=====================================================================*\
	Generiert PCM Tabelle
\*=====================================================================*/
int	AllocTMPbuffs	( void )
{
	int  i;

	if( PCMtab ) return( 0 );
	PCMtab = (unsigned char * ) CA_MALLOC( 2 * 4096 /* + 2 * 8 * 1024 */ );
	if( !PCMtab )
	{ debug_S( "Kein Speicher f¸r TEMPs\n" );
	  return(-1);
	}
	debug_KS( 8, "TMPbuffs alloced\n" );
#if 0 
	wHufLUT = PCMtab  + 2 * 4096;
	bHufLUT = wHufLUT + 8 * 1024;
	GenerateHufLUTs();
#endif
/*---------------------------------------------------------------------*/
	for( i = -4095; i < 4096; i++ )
		PCMtab[i + 4095 ] = ( unsigned char ) PCMgen(i);
	return( 0 );
}
/*=====================================================================*\
\*=====================================================================*/
void	FreeTMPbuffs	( int nClients )
{
	if( !nClients )
	{ if( PCMtab ) CA_FREE( PCMtab );
	  PCMtab  =
/*	  wHufLUT =
	  bHufLUT = */ ( unsigned char * ) 0;
	  debug_S( "freeTMPbuffs\n" );
	}
}

