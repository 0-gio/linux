/*=====================================================================*\
\*====================================================================*/
#include <stdio.h>
#include <stdlib.h>
#include "faxcapi.h"
#include "t30.h"
#include "modem.h"
#include "fdebug.h"

/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
#define GETCMD		0
#define LONGLINE	1
#define DATAS		2
#define PAGEHEADER	3
#define PAGE_RESOLVERTICAL		4
#define PAGE_RESOLHORICONTAL	5
#define PAGE_CODING				6
#define PAGE_RESERVED			7
#define PAGE_LINELENGTH			8
#define USERINFO				9
#define DOKUHEADER	10
#define SKIPWHITE	11
#define SKIPBYTES	12
#define NEXTPAGE	13
#define SFF_DOKUHEADER	14
#define MAXLINES     2500

#define	SFF_MARKER	0x66666653
#define JPEG_MARKER	0xe1ffd8ff

/*=====================================================================*\
\*=====================================================================*/
int	E1_RxDatenFree	( T30PARAMS *tp )
{
	if( !tp->E1_RXlength || !tp->E1_RXbuffer )
	{ 
		tp->E1_RXfilled = 0;
		tp->E1_RXbuffer =  ( unsigned char * ) B3_FaxRxBufferRequest( tp->bKanal, &tp->E1_RXlength );
#ifdef FDEBUG
		if( tp->E1_RXlength ) CA_PRINTF( "RXRequest -> %d Bytes\n", tp->E1_RXlength );
#endif
	}
	return( tp->E1_RXlength );
}
/*=====================================================================*\
\*=====================================================================*/
int	E1_TxDatenFill	( T30PARAMS *tp )
{
	if( !tp->E1_TXlength || !tp->E1_TXbuffer )
	{ 
		tp->E1_TXbuffer =  ( unsigned char * ) B3_FaxTxRequest( tp->bKanal, &tp->E1_TXlength );
#ifdef FDEBUG
		if( tp->E1_TXlength ) CA_PRINTF( "TXRequest -> %d Bytes\n", tp->E1_TXlength );
#endif
	}
	return( tp->E1_TXlength );
}
/*=====================================================================*\
\*=====================================================================*/
int	E1_TxDatenGetByte	( T30PARAMS *tp )
{

	if( !E1_TxDatenFill( tp ) ) return( -1 );
	tp->E1_TXlength--;
	return *tp->E1_TXbuffer++;
}
/*=====================================================================*\
\*=====================================================================*/
int	E1_TxDatenGetBytes	( T30PARAMS *tp, unsigned char *buff, unsigned int len )
{
	if( !E1_TxDatenFill( tp )) return 0;
	if( len > tp->E1_TXlength ) len = tp->E1_TXlength;
	memcpy( buff,  tp->E1_TXbuffer, len );
	tp->E1_TXbuffer += len;
	tp->E1_TXlength -= len;
	return len;
}
/*=====================================================================*\
\*=====================================================================*/
void	txSFFinit     ( T30PARAMS *tp, int msg )
{

	TXSFF *tx = &tp->txsff;

	if( msg == M_INIT )
	{ tx->phase  = DOKUHEADER;
	  tx->header = 1;
	} else
	{ tx->phase  = GETCMD;
	  tx->header = 0;
	}
	tx->nLines    = 0;
	tx->maxLines  = NCPDgetResolution( tp->bKanal ) ? 2 * MAXLINES : MAXLINES;
}
/*=====================================================================*\
\*=====================================================================*/
static void	ABBAU	( T30PARAMS *tp )
{	
	setINFO( tp->bKanal, ErrRemoteNotSupp );
	if( NCPDs[ tp->bKanal ].pages ) DCN_Abbau( ErrRemoteNotSupp, tp );
	else							AbbauEnde( tp->bKanal );
}
/*=====================================================================*\
\*=====================================================================*/
#define PARSEBIT() \
	curInd2D = curNode[ curInd2D ].next[ val & 1 ]; \
	huf    	 = curNode[ curInd2D ].token; \
	val >>= 1; \
	if( huf >= 0 ) \
	{ runs2D += huf; \
	  if( huf < TCLIM ) \
	  { tp->codeRun( tp, tf, black, runs2D ); \
	     black = !black; \
		 runs2D  = 0; \
		 curNode = black? BlackHUFS : WhiteHUFS; \
	  } \
	  curInd2D  = 0; \
	}

/*=====================================================================*\
\*=====================================================================*/
int	txSFF	      ( T30PARAMS *tp, CSFF *tf )
{
	int	      cmd = 0, len, resol;
	TXSFF	  *tx = &tp->txsff;
	unsigned  char buff[20];

	if( !E1_TxDatenFill( tp )) return 1;

	switch( tx->phase )
	{
	  case GETCMD	  :
		cmd = E1_TxDatenGetByte( tp );
	    if( cmd == 0 )
	    { tx->toRead = 2;
		  tx->phase  = LONGLINE;
	    }
	    else if( cmd >=	1 && cmd <= 216 )
	    { tx->numBytes = cmd;
		  tx->phase    = DATAS;
#ifdef FDEBUGxx
{ char s[100]; sprintf( s, "[SFF]SL<%d>\n", tx->numBytes ); debug_KS( tp->bKanal, s );	  }
#endif
	    }
	    else if( cmd >= 217 && cmd <= 253 )
	    { tx->numBytes = cmd - 216;
		  tx->phase    = SKIPWHITE;
#ifdef FDEBUGxx
{ char s[100]; sprintf( s, "[SFF]White<%d>\n", tx->numBytes ); debug_KS( tp->bKanal, s );	  }
#endif
		}
	    else if( cmd == 254 ) tx->phase = PAGEHEADER;
	    else if( cmd == 255 ) tx->phase = USERINFO;
	    break;
/*---------------------------------------------------------------------*/
	  case LONGLINE  :
		tx->toRead--;
	    if( tx->toRead ) tx->numBytes = E1_TxDatenGetByte( tp );
	    else
	    { tx->numBytes |= ( E1_TxDatenGetByte( tp ) << 8 );
		  tx->phase = DATAS;
#ifdef FDEBUGxx
{ char s[100]; sprintf( s, "[SFF]LL<%d>\n", tx->numBytes ); debug_KS( tp->bKanal, s );	  }
#endif
	    }
	    break;
/*---------------------------------------------------------------------*/
	  case DATAS	  :
	  { int	    qBytes, huf, val, black, runs2D, curInd2D;
	    struct inode *curNode;

		qBytes = min( tx->numBytes, (int) tp->E1_TXlength );
		if( NCPDactECM( tp->bKanal ) )
		{ /* if( tp->ECMfull ) break; */
		  if( qBytes > 100 ) qBytes = 100;
		} else   if( qBytes> 400 ) qBytes = 400;

		curNode = tf->white2D ? WhiteHUFS : BlackHUFS;
		black   = !tf->white2D;
		runs2D  = tf->runs2D;
		curInd2D= tf->curInd2D;
		while( qBytes-- )
		{ val = E1_TxDatenGetByte( tp );
		  PARSEBIT();
		  PARSEBIT();
		  PARSEBIT();
		  PARSEBIT();
		  PARSEBIT();
		  PARSEBIT();
		  PARSEBIT();
		  PARSEBIT();
		  tx->numBytes--;
		}
		tf->white2D = !black;
		tf->runs2D  = runs2D;
		tf->curInd2D= curInd2D;

		if( !tx->numBytes )
		{
		  if( !tx->header )
		  { EnqEOL( tp, tf );
		    tx->phase = ++tx->nLines > tx->maxLines ?
			NEXTPAGE : GETCMD;
		    if( tx->nLines > tx->maxLines ) debug_S( "<FF>");
		  } else tx->phase = GETCMD;
		}
	   }
	    break;
/*---------------------------------------------------------------------*/
	  case PAGEHEADER :
		tx->numBytes = E1_TxDatenGetByte( tp );
		if( !tx->numBytes ) /* letzte Seite */
		{ tp->LASTDOC = 1;
		 debug_KS( tp->bKanal, "PageHeader --> EndOfDocument\n" );
		  return( 0 );
		}
		tx->phase = PAGE_RESOLVERTICAL;
#ifdef FDEBUG
{ char s[100]; sprintf( s, "[SFF]PageHeader<%d>\n", tx->numBytes ); debug_KS( tp->bKanal, s );	  }
#endif
		break;

/*---------------------------------------------------------------------*/
	  case PAGE_RESOLVERTICAL :
		resol = E1_TxDatenGetByte( tp );
		NCPDsetResolution( tp->bKanal, resol );

{ char s[100]; sprintf( s, "Resolution %d\n", resol ); debug_S( s ); }

		tx->numBytes--;
		tx->phase     = PAGE_RESOLHORICONTAL;
		if( resol > 1 ) 
		{
			debug_KS( tp->bKanal, "Falsche Vertikale Auflösung !\n" );
			ABBAU( tp );
			return( 0 );
		}
		break;

	  case PAGE_RESOLHORICONTAL :
		resol = E1_TxDatenGetByte( tp );
		tx->numBytes--;
		tx->phase     = PAGE_CODING;
		if( resol )
		{
			debug_KS( tp->bKanal, "Falsche Horizontale Auflösung !\n" );
			ABBAU( tp );
			return( 0 );
		}
		break;

	  case PAGE_CODING:
		resol = E1_TxDatenGetByte( tp );
		tx->numBytes--;
		tx->phase     = PAGE_RESERVED;
		if( resol ) 
		{
			debug_KS( tp->bKanal, "Falsches CodierVerfahren !\n" );
			ABBAU( tp );
			return( 0 );
		}
		break;

	  case PAGE_RESERVED:
		resol = E1_TxDatenGetByte( tp );
		tx->numBytes--;
		tx->phase     = PAGE_LINELENGTH;
		tx->toRead = 2;
		if( resol ) 
		{
			debug_KS( tp->bKanal, "Reserved falsch codiert !\n" );
			ABBAU( tp );
			return( 0 );
		}
		break;

	  case PAGE_LINELENGTH :
  		tx->toRead--;
		tx->numBytes--;
	    if( tx->toRead ) tx->LineLength = E1_TxDatenGetByte( tp );
	    else
	    {
			tx->LineLength |= ( E1_TxDatenGetByte( tp ) << 8 );
			tx->phase     = SKIPBYTES;
			tx->nextPhase = NEXTPAGE;
			tx->header = 0;
			if( tx->LineLength != 1728  )
			{
			   debug_KS( tp->bKanal, "Falsche Zeilenlänge !\n" );
			   ABBAU( tp );
			   return( 0 );
			}
		}
		break;

/*--------UserInfo toSkip = 0 Fehlerhafte Zeile -----------------------*/
	  case USERINFO   :
		tx->numBytes  = E1_TxDatenGetByte( tp );
		if( !tx->numBytes )
		{ tx->numBytes = 1;
		  tx->phase    = SKIPWHITE;
		}  else tx->phase = SKIPBYTES;
		break;
/*--------Dokuheader Skippen ( es müssen 11 bytes da sein ) -----------*/
	  case DOKUHEADER :
		E1_TxDatenGetBytes( tp, (unsigned char * ) &cmd, 4 );
		tx->phase     = SFF_DOKUHEADER;
#ifdef FDEBUG
{ char s[100]; sprintf( s, "[SFF]HEAD<%04xd>\n", cmd ); debug_KS( tp->bKanal, s );	  }
#endif
			 if( cmd == SFF_MARKER  ) debug_S( "SFF header!!\n" );
		else if( ( cmd & 0x0ffff ) == ( JPEG_MARKER & 0x0ffff ))
		{ debug_S( "JPEG header\n" );
		  NCPDs[ tp->bKanal ].format = JPEG_FORMAT;
		  return 0 ;
		}
		else
		{
			debug_S( "Das Format kenn ich nicht !!" );
			setINFO( tp->bKanal, ErrRemoteNotSupp );
			ABBAU( tp );
			return( 0 );
		}
		break;

	  case SFF_DOKUHEADER :
		E1_TxDatenGetBytes( tp, buff, 8 );
		tx->nLines    = 0;
		tx->numBytes  = ( ((int) buff[6] ) |
						 (((int) buff[7] ) << 8 ) ) - 12;
		tx->phase     = SKIPBYTES;
		tx->nextPhase = GETCMD;
#ifdef FDEBUG
		{ char s[100]; sprintf( s, "[SFF]Ver %02x Res %02x UI 0x%02x 0x%02x nPages 0x%02x 0x%02x Offset 0x%02x 0x%02x SKIP %d\n", 
			buff[0], /* Version == 1 !! */
			buff[1], /* reserved        */
			buff[2], buff[3], /* User Info */
			buff[4], buff[5], /* numPages  */
			buff[6], buff[7], /* FirstPage */
			tx->numBytes );
debug_KS( tp->bKanal, s );
		}
#endif
		if( tx->numBytes < 8	/* Offset zur 1. Seite */
			|| buff[0] != 1		/* Version  = 1 */
			|| buff[1] != 0	)	/* Reserved = 0 */
		{
			debug_S( "SFF Dokuheader Problem **************** !!\n" );
			setINFO( tp->bKanal, ErrRemoteNotSupp );
			AbbauEnde( tp->bKanal );
			return( 0 );
		}

		break;

/*--------tx[bKanal].numBytes Leerzeilen -> GETCMD --------------------*/
	  case SKIPWHITE  :
		if( !tx->header ) EnqWhite( tp, tf );
		tx->numBytes--;
		tx->phase = tx->numBytes ? SKIPWHITE : GETCMD;
		break;

/*--------SKIP toSkip Bytes -> GETCMD ---------------------------------*/
	  case SKIPBYTES  :
	      while( tx->numBytes > 0 )
	      {
			  len = tx->numBytes > 20 ? 20 : tx->numBytes;
			  len = E1_TxDatenGetBytes( tp, buff, len );
			  if( len <= 0 ) break;
			  tx->numBytes -= len;
	      }
	      if( tx->numBytes <= 0 ) tx->phase = tx->nextPhase;
	      break;
/*---------------------------------------------------------------------*/
	  case NEXTPAGE :
	      tx->nLines  = 0;
	      tp->LASTDOC = 0;
		  debug_KS( tp->bKanal, "NEXTPAGE-------------------------------------------\n" );

	      return( 0 );
	}
	return( 1 );
}
