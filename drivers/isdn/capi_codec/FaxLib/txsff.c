/*=====================================================================*\
\*====================================================================*/
//#include <stdio.h>
//#include <stdlib.h>
//#include "faxcapi.h"
//#include "t30.h"
//#include "modem.h"
//#include "fdebug.h"

#include "T30Modem.h"
#include <linux/zugriff.h>

static int	SFFQ_DeqByte( SffQueue * q );


/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
#define GETCMD					0
#define LONGLINE				1
//#define SFF_PHASE_DATA			2
#define PAGEHEADER				3
//#define PAGE_RESOLVERTICAL		4
#define PAGE_RESOLHORIZONTAL	5
#define PAGE_CODING				6
#define PAGE_RESERVED			7
#define PAGE_LINELENGTH			8
#define USERINFO				9
#define DOKUHEADER				10
#define SKIPBYTES				12
#define NEXTPAGE				13
#define SFF_DOKUHEADER			14

#define	SFF_MARKER				0x66666653
#define JPEG_MARKER				0xe1ffd8ff




#if 0

/*=====================================================================*\
\*=====================================================================*/
int	E1_RxDatenFree	( T3x *tp )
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
int	E1_TxDatenFill	( T3x *tp )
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
int	E1_TxDatenGetByte	( T3x *tp )
{

	if( !E1_TxDatenFill( tp ) ) return( -1 );
	tp->E1_TXlength--;
	return *tp->E1_TXbuffer++;
}
/*=====================================================================*\
\*=====================================================================*/
int	E1_TxDatenGetBytes	( T3x *tp, unsigned char *buff, unsigned int len )
{
	if( !E1_TxDatenFill( tp )) return 0;
	if( len > tp->E1_TXlength ) len = tp->E1_TXlength;
	memcpy( buff,  tp->E1_TXbuffer, len );
	tp->E1_TXbuffer += len;
	tp->E1_TXlength -= len;
	return len;
}
#endif



/*=====================================================================*\
\*=====================================================================*/
void txSFFinit( TXSFF * tx, int msg )
//void	txSFFinit     ( T3x *tp, int msg )
{
	//TXSFF *tx = tp->pTxsff;

	if( msg == M_INIT )
	{ tx->phase  = DOKUHEADER;
	  tx->header = 1;
	} else
	{ tx->phase  = GETCMD;
	  tx->header = 0;
	}
	tx->nLines    = 0;
}



#if 0
/*=====================================================================*\
\*=====================================================================*/
static void	ABBAU	( T3x *tp )
{	
	setINFO( tp->bKanal, ErrRemoteNotSupp );
	if( NCPDs[ tp->bKanal ].pages ) DCN_Abbau( ErrRemoteNotSupp, tp );
	else							AbbauEnde( tp->bKanal );
}
#endif
/*=====================================================================*\
\*=====================================================================*/
#define PARSEBIT() \
	curInd2D = curNode[ curInd2D ].next[ val & 1 ]; \
	huf    	 = curNode[ curInd2D ].token; \
	val >>= 1; \
	if( huf >= 0 ) \
	{ runs2D += huf; \
	  if( huf < TCLIM ) \
	  { tp->codeRun( tp, black, runs2D ); \
	     black = !black; \
		 runs2D  = 0; \
		 curNode = black? BlackHUFS : WhiteHUFS; \
	  } \
	  curInd2D  = 0; \
	}

	// Peter: codeRun() can be encode1D()
	// run2D is the number of pixels with same colour
/*=====================================================================*\
\*=====================================================================*/
int	txSFF( T3x *tp )
{
	int					cmd	= 0, len, resol;
	CSFF *				tf			= tp->pCsff;
	SffQueue *			sffq		= &tf->sffQueue;
	TXSFF	  *			tx			= tp->pTxsff;
	unsigned  char		buff[20];
	SFF_QUEUE *			q			= &tp->SFF;
	SActualCaps	*		a			= &tp->actualCaps;
	

	if( !SFF_FILL( q ) ) 
	{
		return 1;
	}
	//infomsg( "Ü" );

//{
//	int fill	= SFF_FILL( q );
//	infomsg( "Ü%d ", fill );
//}

	//infomsg( "[SFF]tx->phase %d\n", tx->phase );
	//infomsg( "Ü%d", tx->phase );
	switch( tx->phase )
	{
	case GETCMD	  :
		//infomsg( "[SFF]GETCMD\n" );
		cmd = SFFQ_DeqByte( sffq );
		//infomsg( "[SFF]GETCMD cmd %d\n", cmd );
		if( cmd == 0 )
		{
			tx->toRead = 2;
			tx->phase  = LONGLINE;
			//infomsg( "[SFF]LONGLINE\n" );
		}
		else if( cmd >=	1 && cmd <= 216 )
		{ 
			tx->numBytes = cmd;
			tx->phase    = SFF_PHASE_DATA;
			//{ char s[100]; sprintf( s, "[SFF]SL<%d>\n", tx->numBytes ); infomsg( s );	  }
		}
		else if( cmd >= 217 && cmd <= 253 )
		{ 
			tx->numBytes = cmd - 216;
			tx->phase    = SKIPWHITE;
			//{ char s[100]; sprintf( s, "[SFF]White<%d>\n", tx->numBytes ); infomsg( s );	  }
		}
		else if( cmd == 254 ) 
		{ 
			tx->phase = PAGEHEADER;
			//infomsg( "txSFF(): GETCMD: tx->phase = PAGEHEADER\n" );
		}
		else if( cmd == 255 ) 
			tx->phase = USERINFO;
		break;
/*---------------------------------------------------------------------*/
	case LONGLINE  :
		//infomsg( "[SFF]LONGLINE\n" );

		tx->toRead--;
		if( tx->toRead )  
		{
			tx->numBytes = SFFQ_DeqByte( sffq );
		}
		else
		{ 
			tx->numBytes |= ( SFFQ_DeqByte( sffq ) << 8 );
			tx->phase = SFF_PHASE_DATA;
			//{ char s[100]; sprintf( s, "[SFF]LL<%d>\n", tx->numBytes ); infomsg( s );	  }
		}
	    break;
/*---------------------------------------------------------------------*/
	case	SFF_PHASE_DATA:
		{ 
			int	    qBytes, huf, val, black, runs2D, curInd2D;
			const struct inode *curNode;
			int		fill	= SFF_FILL( q );

			//infomsg( "[SFF] SFF_PHASE_DATA\n" );

			qBytes = min( tx->numBytes, fill );		// number of bytes in line or in queue

			if( a->ECM )
			{ 
				const int quarterFrameLen	= ( ECM_NBYTES_IN_FRAME );	// never take more than the quarter of
												// the bytes in the ECM frame
				if( qBytes > quarterFrameLen )
				{
					qBytes = quarterFrameLen;
				}
			} 
			else if( qBytes> 400 ) 
			{
				qBytes = 400;
			}

			curNode = tf->white2D ? WhiteHUFS : BlackHUFS;
			black   = !tf->white2D;
			runs2D  = tf->runs2D;
			curInd2D= tf->curInd2D;

			//infomsg( "black %d, runs2D %d, curInd2D %d\n", black, runs2D, curInd2D );

			//infomsg( "qBytes %d numBytes %d\n", qBytes, tx->numBytes );

			while( qBytes-- )			// all bytes in line or in queue
			{ 
				val = SFFQ_DeqByte( sffq );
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

			if( !tx->numBytes )		// end of line parsed
			{
				assert( tx->maxLines );

				if( !tx->header )	// Peter (not sure): header = 0 if txSFFinit() is called with GETCMD, normal case
				{ 
					//infomsg( "txSFF(): tx->header = 1, new line\n" );
					EnqEOL( tp );	// Peter
					//tx->phase = ++tx->nLines > tx->maxLines ? NEXTPAGE : GETCMD;	// Peter: assert that the number of
															// lines read surmounts maxLines
		
					if( ++tx->nLines > tx->maxLines )	// orig
					{
						tx->phase = NEXTPAGE;
						//infomsg( "txSFF(): ++tx->nLines %d > tx->maxLines %d, NEXTPAGE\n", tx->nLines, tx->maxLines );
					}
					else
					{
						tx->phase = GETCMD;
						//infomsg( "txSFF(): NOT ++tx->nLines > tx->maxLines, GETCMD \n" );
					}


					if( tx->nLines > tx->maxLines ){ 
						//infomsg( "<FF>");
					}
				} 
				else						// Peter: When does this occur?
				{
					tx->phase = GETCMD;
					infomsg( "error? !tx->header\n" );
				}
			}
		}
		break;



		/*---------------------------------------------------------------------*/
		case PAGEHEADER :
			tx->numBytes = SFFQ_DeqByte( sffq );		// PageHeaderLen
			//infomsg( "txSFF(): PAGEHEADER \n" );


			if( !tx->numBytes ) /* letzte Seite */
			{ 
				SM_NTF_Notify( tp, NTF_ID_txSFF_PAGEHEADER_lastPage );

				//msgNoArg( "[SFF] PageHeader --> EndOfDocument" );
				//infomsg( "nSentPages no error %d\n", tp->nSentPages );
			  return 0;
			}
			else
			{
				tp->nSentPages++;
				SM_NTF_Notify( tp, NTF_ID_txSFF_PAGEHEADER_notLastPage );

				if( tp->nSentPages > 1 )
				{	
					EnqRTC( tp );
					//mmhInit( tp );	// kommt dies wieder hier her?
				}
			}

			tx->phase = PAGE_RESOLVERTICAL;
			//{ char s[100]; sprintf( s, "[SFF]PageHeader<%d>\n", tx->numBytes ); infomsg( s );	  }


			break;

		/*---------------------------------------------------------------------*/
		case PAGE_RESOLVERTICAL :
			resol = SFFQ_DeqByte( sffq );
			tp->pDCSParms->fineFromSFFFile	= resol;

			SM_NTF_Notify( tp, NTF_ID_txSFF_PAGE_RESOLVERTICAL );

			//{ char s[100]; sprintf( s, "[SFF] Resolution %d\n", resol ); infomsg( s ); }

			tx->numBytes--;
			tx->phase     = PAGE_RESOLHORIZONTAL;
			if( resol > 1 ) 
			{
				infomsg( "Falsche Vertikale Auflösung !\n" );
				tx->bError	= 1;
				return 0;
			}
		break;


		case PAGE_RESOLHORIZONTAL :
			resol = SFFQ_DeqByte( sffq );
			tx->numBytes--;
			tx->phase     = PAGE_CODING;

			
			//PrepareNewPage( tp );
			tx->nLines	= 0;		// added by Peter


			if( resol )
			{
				infomsg( "Falsche Horizontale Auflösung !\n" );
				tx->bError	= 1;
				return 0;
			}
			break;

		case PAGE_CODING:
			resol = SFFQ_DeqByte( sffq );
			tx->numBytes--;
			tx->phase     = PAGE_RESERVED;
			if( resol ) 
			{
				infomsg( "Falsches CodierVerfahren !\n" );
				tx->bError	= 1;
				return 0;
			}
			break;

		case PAGE_RESERVED:
			resol = SFFQ_DeqByte( sffq );
			tx->numBytes--;
			tx->phase     = PAGE_LINELENGTH;
			tx->toRead = 2;
			if( resol ) 
			{
				infomsg( "Reserved falsch codiert !\n" );
				tx->bError	= 1;
				return 0;
			}
			break;

		case PAGE_LINELENGTH :
			tx->toRead--;
			tx->numBytes--;
			if( tx->toRead ) 
			{
				tx->LineLength = SFFQ_DeqByte( sffq );
				//infomsg( "tx->LineLength = SFFQ_DeqByte( sffq ), %d\n", tx->LineLength );
			}
			else
			{
				tx->LineLength |= ( SFFQ_DeqByte( sffq ) << 8 );
				//infomsg( "[SFF]tx->LineLength %d\n", tx->LineLength );

				tx->phase     = SKIPBYTES;
				//tx->nextPhase = NEXTPAGE;		// orig	
				tx->nextPhase = GETCMD;			// Peter
				tx->header = 0;
				if( tx->LineLength != 1728  )
				{
					infomsg( "Falsche Zeilenlänge !\n" );
					tx->bError	= 1;
					return 0;
				}
			}
			break;


/*--------UserInfo toSkip = 0 Fehlerhafte Zeile -----------------------*/
		case USERINFO   :
			tx->numBytes  = SFFQ_DeqByte( sffq );
			if( !tx->numBytes )
			{ 
				tx->numBytes = 1;
				tx->phase    = SKIPWHITE;
			}  else 
				tx->phase = SKIPBYTES;
			break;

/*--------Dokuheader Skippen ( es müssen 11 bytes da sein ) -----------*/
	  case DOKUHEADER :

#if ROBUST_ENDIANESS
		  {
			  unsigned int fourBytesFromQ	= 0;
			  SFF_DEQUEUE( tp, (unsigned char * ) &fourBytesFromQ, sizeof( fourBytesFromQ ) );
			  cmd	= (int) extract_le_unaligned_dword( (void*)&fourBytesFromQ );
		  }
#else
		  SFF_DEQUEUE( tp, (unsigned char * ) &cmd, sizeof( cmd ) );
#endif
		  tx->phase     = SFF_DOKUHEADER;

		  //{ char s[100]; sprintf( s, "[SFF]HEAD<%04x>\n", cmd ); infomsg( s );	  }

		  if( cmd == SFF_MARKER  ) 
		  {
			  //infomsg( "[SFF] SFF header!!\n" );
		  }
		  else
		  {
			  infomsg( "Das Format kenn ich nicht !!" );
			  tx->bError	= 1;
			  return 0;
		  }
		  break;

	  case SFF_DOKUHEADER :
		  SFF_DEQUEUE( tp, buff, 8 );
		  tx->nLines    = 0;
		  tx->numBytes  = ( ((int) buff[6] ) | (((int) buff[7] ) << 8 ) ) - 12;
		  tx->phase     = SKIPBYTES;
		  tx->nextPhase = GETCMD;
		  { 
			  //char s[100]; 
				  //sprintf( s, "[SFF] Ver %02x Res %02x UI 0x%02x 0x%02x nPages 0x%02x 0x%02x Offset 0x%02x 0x%02x SKIP %d\n", 
				  //buff[0], /* Version == 1 !! */
				  //buff[1], /* reserved        */
				  //buff[2], buff[3], /* User Info */
				  //buff[4], buff[5], /* numPages  */
				  //buff[6], buff[7], /* FirstPage */
				  //tx->numBytes );
			  //infomsg( s );
		  }
		  if( tx->numBytes < 8	/* Offset zur 1. Seite */
			  || buff[0] != 1		/* Version  = 1 */
			  || buff[1] != 0	)	/* Reserved = 0 */
		  {
			  infomsg( "SFF Dokuheader Problem **************** !!\n" );
			  tx->bError	= 1;
			  return 0;
		  }

		break;
/*--------tx[bKanal].numBytes Leerzeilen -> GETCMD --------------------*/
	  case SKIPWHITE  :
		  if( !tx->header ) 
			  EnqWhite( tp );
		  tx->numBytes--;
		  tx->phase = tx->numBytes ? SKIPWHITE : GETCMD;
		  break;
/*--------SKIP toSkip Bytes -> GETCMD ---------------------------------*/
	  case SKIPBYTES  :
		  while( tx->numBytes > 0 )
		  {
			len = tx->numBytes > 20 ? 20 : tx->numBytes;
			len = SFF_DEQUEUE( tp, buff, len );
			//infomsg( "[SFF] %d bytes skipped\n", len );
			if( len <= 0 ) 
			{
				//infomsg( "[SFF]	case SKIPBYTES len <= 0\n" );
				break;
			}
			tx->numBytes -= len;
		  }
		if( tx->numBytes <= 0 ) 
			tx->phase = tx->nextPhase;	// Peter: return 1
	
		//infomsg( "SKIPBYTES: numBytes %d\n", tx->numBytes );

		break;
/*---------------------------------------------------------------------*/
	  case NEXTPAGE :
	      tx->nLines  = 0;
		  //infomsg( "[SFF]NEXTPAGE-------------------------------------------\n" );

	      return 0;
	  default:
		  infomsg( "[SFF] error phase not yet implemented \n" );
		  tx->bError	= 1;
		  return 0;
		  //break;
	}
	return 1;
}

void PrepareNewPage( T3x *tp )
{
	const SActualCaps * a	= &tp->actualCaps;

	//infomsg( "PrepareNewPage() no error \n" );

	if( a->_2D || a->T6 )
	{
		mmhInit( tp );
	}
	
	EnqEOLAtStartOfPage( tp );
}


void SFFQ_Init(	SffQueue * q, struct T3x_ * tp )
{
	static const int maxDeqBytes	= 1024;

	memset( q, 0, sizeof( *q ) );

	q->tp						= tp;
	q->maxDeqBytes				= maxDeqBytes;
	q->nDeqBytes				= 0;
}

static int	SFFQ_DeqByte( SffQueue * q )
{
	q->nDeqBytes++;
	return SFF_DEQUEUE1( q->tp );
}

void SFFQ_Reset(			SffQueue * q )
{
	q->nDeqBytes	= 0;
}


int	SFFQ_BMaxDequeued(	SffQueue * q )
{
	int bMax	= ( q->nDeqBytes > q->maxDeqBytes );
	if( bMax )
	{
		//infomsg( "SFFQ_BMaxDequeued() %d\n", q->nDeqBytes );
		SFFQ_Reset( q );
	}
	return bMax;
}
