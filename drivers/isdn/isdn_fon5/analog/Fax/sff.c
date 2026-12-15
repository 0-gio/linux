/*=====================================================================*\
\*=====================================================================*/
#include <stdio.h>
#include <string.h>
#include "faxcapi.h"
#include "faxparam.h"
#include "t30.h"
#include "ncps.h"
#include "sff.h"
#include "hdlc.h"
#include "modkerne.h"
#include "hufman.h"
#include "ccitt.h"
#include "fdebug.h"


#define _SFFINITLINE(){\
 pr->curNode  = WhiteHUFS;	       \
 pr->white    = pr->EmptyLine  = 1;\
 pr->curInd   = pr->numBytes   =   \
 pr->run0     = pr->run1       =   \
 pr->EOLfound = pr->EOLcount0  =   \
 pr->HUFBitPos = pr->HUFactByte = tp->HUFbuffPos = 0;\
 tp->LineBuffPtr = tp->LineBuff; }

#define LEN_READY() {														\
	    if( !pr->white && pr->run0 ) pr->EmptyLine = 0;						\
		if (pr->white || pr->run0) RXencodeRun( tp, pr, pr->white, pr->run0 );\
		if (pr->blackZero) {												\
			pr->blackZero = 0;												\
			if (pr->pNRL > pr->pStartNRL) pr->pNRL--;						\
			else pr->pStartNRL[0] = 0;										\
			*pr->pNRL += pr->run0; pr->pNRL++;								\
		} else { if (pr->run0 == 0 && !pr->white) pr->blackZero = 1;		\
			else {															\
				*pr->pNRL = pr->run0;										\
				if( pr->pNRL - pr->pStartNRL < MAX_LINE_LEN + 1  ) pr->pNRL++;\
			}																\
		}																	\
		pr->run1 += pr->run0;												\
		if(NCPDactT6( tp->bKanal ))											\
			if (pr->run1 >= MAX_LINE_LEN &&	pr->DecodeMode != DECODE_1D_2X)	\
				pr->wait = EOL_INIT;										\
		pr->run0 = 0;														\
		pr->white = !pr->white; }

#define GETLOCALS(){\
		EOLfound  = pr->EOLfound;	\
		lineValid = tp->lineValid;	\
		curInd	  = pr->curInd;		\
		curNode   = pr->curNode;	\
		white	  = pr->white;		\
		run0	  = pr->run0;		\
		run1	  = pr->run1;		\
		}

#define SAVELOCALS(){\
		pr->EOLfound  = EOLfound;	\
		tp->lineValid = lineValid;	\
		pr->curInd	  = curInd;		\
		pr->curNode   = curNode;	\
		pr->white	  = white;		\
		pr->run0	  = run0;		\
		pr->run1	  = run1;		\
		}


/*=====================================================================*\
\*=====================================================================*/
static void decoder2D(T30PARAMS *tp, CSFF *pr, int token );



/*=====================================================================*\
	Pageheader
\*=====================================================================*/
void	SFFpageHeader	( T30PARAMS *tp, int lastPage )
{
	SFF_PAGE sp;
	int	 len;

/*- Wird auch bei JPEG aufgerufen -------------------------------------*/
	if( NCPDactJPEG( tp->bKanal ))
	{	
		if( lastPage )
		{
			tp->rxFAXcompleted = 1;
			debug_KS( tp->bKanal, "JPEG EnfOfDokument\n" );
		}
		return;
	}

/*- Check DokuHeader --------------------------------------------------*/
	if( lastPage && ( !tp->SFFHeaderWritten || tp->rxFAXcompleted ) ) return;
	if( !tp->SFFHeaderWritten )
	{
		SFF_HEADER  header;
#ifdef FDEBUG
		char s[100]; sprintf( s, "DokumentHeader geschrieben Queue vorher %d\n", SQDataFILL( tp ));
		debug_S( s );
#endif
		len    = sizeof( SFF_HEADER );
		memset( ( char * ) &header, 0, len );
		memcpy( header.Kennung,  SFFID, 4 );
		header.Version	 =   1;
		header.numPages  =   0;        /* Weisnix erst am Ende */
		header.firstPage = (unsigned short) len;
		memcpy( header.ID, "(c) AVM ", 8 );
		SQDataENQU( tp, (unsigned char * ) &header, len );

		tp->SFFHeaderWritten = 1;
		NCPDFileFormat(tp->bKanal ) = SFF_FORMAT;
	}
/*---------------------------------------------------------------------*/
	if( tp->EmptyLines ) SQDataENQU1( tp, 216 + tp->EmptyLines );
    tp->EmptyLines = 0;

/*---------------------------------------------------------------------*/
	len = sizeof( SFF_PAGE );
	SQDataENQU1( tp, 254 );
	SQDataENQU1( tp, lastPage ? 0 : len );
	if( lastPage )
	{ debug_KS( tp->bKanal, "-- lastPage set !!\n" );
	  tp->rxFAXcompleted = 1;
debug_S( "EndOfDokument geschrieben\n" );
	  return;
	}
/*---------------------------------------------------------------------*/
	memset( ( char * ) &sp, 0, len );
	sp.vert_res  =	(unsigned char) ( tp->RemoteFine ? FEIN_VER_RES : STANDARD_VER_RES );
	sp.horiz_res = STANDARD_HOR_RES;
	sp.coding    = MH_CODING;
	sp.xsize     = 1728;
	SQDataENQU( tp, ( unsigned char * ) &sp, len );
debug_S( "Seitenheader geschrieben\n" );
}
/*=====================================================================*\
	Fehlerhafte Zeile 0xff 0x00
\*=====================================================================*/
static	void	SFFenqError ( T30PARAMS *tp )
{
#ifdef FDEBUG
if( !tp->SFFHeaderWritten ) debug_S( "noch kein header geschrieben (EnqError)!!!!!!!!!!\n" );
#endif
	if( tp->EmptyLines )
	{ SQDataENQU1( tp, 216 + tp->EmptyLines );
	  tp->EmptyLines = 0;
	}
	SQDataENQU1( tp, 0x0ff );
	SQDataENQU1( tp, 0x000 );
}
/*=====================================================================*\
\*=====================================================================*/
static	void	SFFenqLine  ( T30PARAMS *tp, int len, int leer )
{
#ifdef FDEBUG
if( !tp->SFFHeaderWritten ) debug_S( "noch kein header geschrieben (EnqLine)!!!!!!!!!!\n" );
#endif
	if( len <= 0 )
	{ if( tp->EmptyLines )
	  { SQDataENQU1( tp, 216 + tp->EmptyLines );
	    tp->EmptyLines = 0;
	  }
	  return;
	}

/*----- Leerzeilenbehandlung ------------------------------------------*/
	if( leer )
	{ if( ++tp->EmptyLines >= 37 )
	  { SQDataENQU1( tp, 216 + tp->EmptyLines );
	    tp->EmptyLines = 0;
	  }
	  return;
	}

/*---------------------------------------------------------------------*/
	len++;
	if( tp->EmptyLines )
	{ SQDataENQU1( tp, 216 + tp->EmptyLines );
	  tp->EmptyLines = 0;
	}

	if( len > 216 )
	{ SQDataENQU1( tp, 0x00 );
	  SQDataENQU1( tp, len & 0x0ff	);
	  SQDataENQU1( tp, len >> 8	);
	} else SQDataENQU1( tp, len );
	SQDataENQU( tp, tp->LineBuff, len );
	tp->LineBuffPtr = tp->LineBuff;
}
/*=====================================================================*\
\*=====================================================================*/
static	void ECMinvalidate	( T30PARAMS *tp, int FrameNo, unsigned char *bb, int len )
{

#ifdef FDEBUG
#ifdef RD_B1
  debug_C( 'i' );
#else
CA_PRINTF( "inVALID[%d] FRAMES %d %d\n", FrameNo, tp->PPSframes, len  );
{ char s[100]; sprintf( s, "inVALID[%d/%d] %d\n", FrameNo, tp->PPSframes, len  );
  debug_KS( tp->bKanal, s );
}
#endif
#endif
	if( tp->ecmdata[FrameNo].valid != 1 )
	{

#if defined( FDEBUG ) && !defined( RD_B1 )
		if( len <= 0 || len > 256 )	  debug_S( "falsche Länge!!!!" );
#endif
	  if( len > 0 && len <= 256 )
	  { memcpy( tp->ecmdata[FrameNo].data, bb, len );
	    tp->ecmdata[FrameNo].dataLen = len;
	  } else  tp->ecmdata[FrameNo].dataLen = len;
	  tp->ecmdata[FrameNo].valid   = -1;
	}
}
/*=====================================================================*\
\*=====================================================================*/
static	void ECMvalidate	( T30PARAMS *tp, int FrameNo, unsigned char *bb, int len )
{
	if( len <= 0 || len > 256 )
	{ tp->ECM_CRCerror = 1;
#if defined( FDEBUG ) && !defined( RD_B1 )
{ char s[100]; sprintf( s, "--not----- VALID[%d/%d] %d\n", FrameNo, tp->PPSframes, len  );  debug_KS( tp->bKanal, s );
}
#endif
	  ECMinvalidate( tp, FrameNo, bb, len );
      return;
	}

	memcpy( tp->ecmdata[FrameNo].data, bb, len );
	tp->ecmdata[FrameNo].dataLen = len;
	tp->ecmdata[FrameNo].valid   = 1;
	tp->PPSframes++;

#if defined(FDEBUG ) && !defined( RD_B1 )
{ char s[100]; sprintf( s, "VALID[%d/%d] %d\n", FrameNo, tp->PPSframes, len  );
  debug_KS( tp->bKanal, s );
}
#endif
}
/*=====================================================================*\
	EOL dekodiert !!
\*=====================================================================*/
void	checkEOL	( T30PARAMS *tp, CSFF *pr )
{
	if( !tp->lineValid )
	{ tp->lineValid = 1;
	  tp->actLine = pr->numEOL = tp->cumErrs = pr->actCum  = 0;
	  debug_S( "lV\n" );
	  if( !tp->SFFHeaderWritten ) SFFpageHeader( tp, 0 );
	  _SFFINITLINE();
	  return;
	}

/*- Zeile korrekt ?? --------------------------------------------------*/
	if( pr->run1 && pr->run1 != 1728 )
	{ tp->numErrs++;
	  pr->actCum++;
#ifdef FDEBUG
#ifndef RD_B1
	CA_PRINTF( "%4d %4d <%d> nicht ok !!!!\n", tp->actLine, pr->run1, pr->Comp2D );
#else
	debug_S( "+\n" );
#endif
#endif
	    SFFenqError( tp );
	} else if( !pr->run1 )
	{
#ifdef FDEBUG
	  if( pr->numEOL ) debug_C( (unsigned char) (pr->numEOL + '1') );
#endif
	  pr->numEOL++;
	  if( !NCPDactECM( tp->bKanal) && pr->numEOL > 2 ) tp->RXfinish = 1;
	}
	else
	{ RXEncodeFlush( tp, pr );
	  SFFenqLine( tp, tp->HUFbuffPos - 1, pr->EmptyLine );
	  if( pr->actCum > tp->cumErrs ) tp->cumErrs = pr->actCum;
	  pr->actCum = 0;
	}
	tp->actLine++;
	_SFFINITLINE();
}
/*=====================================================================*\
\*=====================================================================*/
#define decodeHufman() { \
	curInd = curNode[ curInd ].next[ bit ];		\
	huf	   = curNode[ curInd ].token;			\
	if( huf >= 0 )								\
	{	if( huf == EOL ) EOLfound = 1;			\
		else									\
		{	run0 += huf;						\
			if( huf < TCLIM )					\
			{	RXencodeRun( tp, pr, white, run0 );		\
				if( !white && run0 ) pr->EmptyLine = 0;	\
				white = !white;							\
				curNode = white ? WhiteHUFS : BlackHUFS;\
				run1 += run0;							\
				run0  = 0;								\
				if( pr->numEOL )						\
				{	tp->numErrs++; pr->actCum++; debug_C( '>');	\
				}										\
				if( pr->numEOL	< 3 ) pr->numEOL  = 0;	\
			}											\
			curInd  = 0;								\
		}												\
	}													\
}
/*===========================================================================*\
	Decoder 1D
\*===========================================================================*/
static void decoder1D(T30PARAMS *tp, CSFF *pr, int token )
{
	pr->run0 += token;
	pr->a0   += token;
	if (token < TCLIM) {
		LEN_READY();
		pr->curHUFS = pr->white ? WhiteHUFS : BlackHUFS;
		if (pr->DecodeMode == DECODE_1D_2X) {
			pr->DecodeMode = DECODE_1D_1X;
		}
		else if (pr->DecodeMode == DECODE_1D_1X) {
			pr->DecodeMode = DECODE_2D;
			pr->decoder = decoder2D;
			pr->curHUFS = HUFS_2D;
		}
	}
}
/*===========================================================================*\
	Decoder 2D
\*===========================================================================*/
static void decoder2D(T30PARAMS *tp, CSFF *pr, int token )
{
	if (pr->a0 > MAX_LINE_LEN) { if (!NCPDactT6( tp->bKanal )) return; }

 /*---------- Detect b1 and b2 ----------------------------------------*/
	else if (pr->a0 == -1) {

		pr->RefColor	= WHITE;
		pr->b1			= *pr->pRL;
		pr->pRL++;
		pr->b2			= pr->b1 + *pr->pRL;
		pr->pRL++;
		pr->a0			= 0;
	} else {
		if (pr->pRL - pr->pStartRL > 1) {
			pr->b2  = pr->b1;
			pr->pRL--;
			pr->b1 -= *(pr->pRL - 1);
			pr->RefColor = !pr->RefColor;
		}
		while (pr->b1 <= pr->a0 || pr->RefColor == pr->white) {
			pr->b1 = pr->b2;
			pr->b2 = pr->b1 + *pr->pRL;
			pr->pRL++;
			pr->RefColor = !pr->RefColor;
		}
	}

 /*--------------------------------------------------------------------------*/
	if (token == PASS) {
		pr->run0 += pr->b2 - pr->a0;
		pr->a0 = pr->b2;
	}
	else if (token == HORZ) {
		pr->DecodeMode = DECODE_1D_2X;
		pr->decoder = decoder1D;
		pr->curHUFS = pr->white ? WhiteHUFS : BlackHUFS;
	}
	else {	/* token == V... */
		pr->a1 = (token - V0) + pr->b1;
		pr->run0 += pr->a1 - pr->a0;
		pr->a0 = pr->a1;
		LEN_READY();
	}
}

/*===========================================================================*\
	Initialisierung fuer 2D-Modus
\*===========================================================================*/
static void InitHuffmanDecoder2D(T30PARAMS *tp, CSFF *pr )
{
	if (NCPDactT6( tp->bKanal ))	{
		debug_S("!!! INIT T6 Decoder !!!\n");
		pr->DecodeMode = DECODE_2D;
		pr->decoder = decoder2D;
		pr->curHUFS = HUFS_2D;
	}
	else {
		debug_S("!!! INIT 2D Decoder !!!\n");
		pr->DecodeMode = DECODE_1D;
		pr->decoder = decoder1D;
		pr->curHUFS = WhiteHUFS;
		pr->Comp2D  = 0;
	}
	pr->RefColor		= WHITE;
	tp->RefLenBuf1[0]	= MAX_LINE_LEN;
	tp->RefLenBuf1[1]	= 0;
	tp->RefLenBuf2[0]	= MAX_LINE_LEN;
	tp->RefLenBuf2[1]	= 0;
	pr->pStartRL		= tp->RefLenBuf1;
	pr->pStartNRL		= tp->RefLenBuf2;
	pr->pRL				= pr->pStartRL;
	pr->pNRL			= pr->pStartNRL;
	pr->a0				= -1;
	pr->wait			= NO_WAIT;
}
/*===========================================================================*\
	Huffman Decoder fuer 2D-Modus
\*===========================================================================*/
static void HuffmanDecoder2D ( T30PARAMS *tp, CSFF *pr, int bit)
{
	int		token;

/*---------- auf Tag-Bit oder letztes EOL-Bit warten ------------------------*/
	if( pr->wait != NO_WAIT)
	{

	  if( pr->wait == EOL_ENDBIT )
	  {
		if (bit)
		{
			if (NCPDactT6( tp->bKanal )) pr->wait = NO_WAIT;
			else
			{
				pr->wait = EOL_INIT;
				pr->EOLfound = 1;
			}
		}
		return;
	  } else if( pr->wait == EOL_INIT )
	  {
		*pr->pNRL		= 0;  /* set last len to Zero */
		pr->pRL			= pr->pStartNRL;
		pr->pNRL		= pr->pStartRL;
		pr->pStartRL	= pr->pRL;
		pr->pStartNRL	= pr->pNRL;
		pr->wait		= NO_WAIT;
		pr->a0			= -1;
		if (!NCPDactT6( tp->bKanal ))
		{
		   if( pr->Comp2D )
		   { pr->DecodeMode = DECODE_2D;
		     pr->decoder    = decoder2D;
			 pr->curHUFS    = HUFS_2D;
		   } else
		   { pr->DecodeMode = DECODE_1D;
		     pr->decoder    = decoder1D;
			 pr->curHUFS    = WhiteHUFS;
		   }
		}
		else checkEOL(tp, pr);
	  }
	}

/*---------- Token auswerten ------------------------------------------------*/
	pr->curInd	= pr->curHUFS[pr->curInd].next[bit];
	token		= pr->curHUFS[pr->curInd].token;

	if (token != EMPTY)
	{
		pr->curInd = 0;
		if (token == EOL) pr->wait = EOL_ENDBIT;
		else pr->decoder( tp, pr, token );

	}
}
/*=====================================================================*\
	Interpretiert ECM Daten im Scheduler
\*=====================================================================*/
static	void generateSFFbuff	( T30PARAMS *tp, CSFF *pr, unsigned char *bb, int len )
{
	int i, bit, val;

#ifdef JBIG_T85
	if (NCPDactJBIG( tp->bKanal )) {
		if( !tp->lineValid ) checkEOL(tp, pr);
		jbig2sff(tp, pr, &(tp->sd), bb, len);
	}
	else
#endif
	if(NCPDactT6( tp->bKanal ))
	{
		while( len-- )
		{ val = *bb++;
		  for( i = 0; i < 8; i++ )
		  {
			bit = val & 0x01; val >>= 1;
			if( !tp->lineValid ) checkEOL(tp, pr);
			HuffmanDecoder2D( tp, pr, bit );
		  }
		}
	}
	else if( NCPDact2D( tp->bKanal ) )
	{
	  while( len-- )
	  {
		val = *bb++;
		for( i = 0; i < 8; i++ )
		{
			bit = val & 0x01;
			val >>= 1;
			if( !pr->EOLfound && tp->lineValid && pr->EOLstate == 0 )
					HuffmanDecoder2D( tp, pr, bit );

/*- EOL parallel checken ----------------------------------------------*/
			if( pr->EOLstate ) /* im 2D Fall 2d extension checken !! 1 bei 1dim 0 bei 2Dim */
			{ pr->Comp2D = !bit;
			  pr->EOLstate = 0;
			} else
			{
				if( bit )
				{
					if( pr->EOLcount0 >= 11 )
					{
						checkEOL( tp, pr );
						pr->EOLstate = 1;
					}
					pr->EOLcount0 = 0;
				}
				else pr->EOLcount0++;
			}
		}
	  }
	}
	else
	{
		int	huf;
		int EOLfound, lineValid, curInd, run0, run1, white;
		INODE *curNode;

		GETLOCALS();

		while( len-- ) /* 1D !!!*/
		{
		  val = *bb++;
		  for( i = 0; i < 8; i++ )
		  {
			bit = val & 0x01;
			val >>= 1;
			if( !EOLfound && lineValid ) decodeHufman();

/*- EOL parallel checken ----------------------------------------------*/
			if( bit )
			{	if( pr->EOLcount0 >= 11 )
				{ SAVELOCALS();
				  checkEOL( tp, pr );
				  GETLOCALS();
				}
				pr->EOLcount0 = 0;
			}
			else pr->EOLcount0++;
		  }

		}
		SAVELOCALS();
	}
}
/*=====================================================================*\
	T6 nur mit ECM !!!!
\*=====================================================================*/
static	void generateT6	( T30PARAMS *tp, CSFF *pr, int maske, int val )
{
	int bit;

	do
	{ bit = val & maske ? 1 : 0;
	  if( !tp->lineValid ) checkEOL(tp, pr);
		HuffmanDecoder2D( tp, pr, bit );
	  maske >>=1;
	} while( maske );
}
/*=====================================================================*\
\*=====================================================================*/
static	void generate2D	( T30PARAMS *tp, CSFF *pr, int maske, int val )
{
	int bit, token;
	do
	{ bit = val & maske ? 1 : 0;
	  maske >>=1;
	  if( pr->EOLstate == 0 )
	  {
		if( !pr->EOLfound && tp->lineValid )
		{
			if( pr->wait != NO_WAIT)
			{  if( pr->wait == EOL_ENDBIT )
			   {  if (bit)
				  { pr->wait = EOL_INIT;
					pr->EOLfound = 1;
				  }
				  goto CHECK;
				}
			    else if( pr->wait == EOL_INIT )
				{
				  *pr->pNRL		= 0;  /* set last len to Zero */
				  pr->pRL		= pr->pStartNRL;
				  pr->pNRL		= pr->pStartRL;
				  pr->pStartRL	= pr->pRL;
				  pr->pStartNRL	= pr->pNRL;
				  pr->wait		= NO_WAIT;
				  pr->a0		= -1;
				  if( pr->Comp2D )
				  { pr->DecodeMode = DECODE_2D;
				    pr->decoder    = decoder2D;
					pr->curHUFS    = HUFS_2D;
				  } else
				  { pr->DecodeMode = DECODE_1D;
				    pr->decoder    = decoder1D;
					pr->curHUFS    = WhiteHUFS;
				  }
				}
			}

/*---------- Token auswerten ------------------------------------------------*/
			pr->curInd	= pr->curHUFS[pr->curInd].next[bit];
			token		= pr->curHUFS[pr->curInd].token;
			if (token != EMPTY)
			{
				pr->curInd = 0;
				if (token == EOL) pr->wait = EOL_ENDBIT;
				else pr->decoder( tp, pr, token );
			}
		}
CHECK:
/*- EOL parallel checken ----------------------------------------------*/
		if( bit )
		{
			if( pr->EOLcount0 >= 11 )
			{ checkEOL( tp, pr );
			  pr->EOLstate = 1;
			}
			pr->EOLcount0 = 0;
		} else pr->EOLcount0++;
	  } else /* im 2D Fall 2d extension checken !! 1 bei 1dim 0 bei 2Dim */
	  { pr->Comp2D = !bit;
		pr->EOLstate = 0;
	  }
	} while( maske );

}
/*=====================================================================*\
\*=====================================================================*/
static	void generate1D	( T30PARAMS *tp, CSFF *pr, int maske, int val )
{
	int bit, huf;
	int EOLfound, lineValid, curInd, run0, run1, white;
	INODE *curNode;


	if( tp->RXfinish ) return;
	GETLOCALS();

	do
	{ bit = val & maske ? 1 : 0;
	  if( !EOLfound && lineValid )
		  decodeHufman();

/*- EOL parallel checken ----------------------------------------------*/
	  if( bit )
	  {	  if( pr->EOLcount0 >= 11 )
		  {	SAVELOCALS();
			checkEOL( tp, pr );
			GETLOCALS();
		  }
	      pr->EOLcount0 = 0;
	  } else pr->EOLcount0++;
	  maske >>=1;
	} while( maske );
	SAVELOCALS()
}
/*=====================================================================*\
\*=====================================================================*/
static	void generateECM ( T30PARAMS *tp, CSFF *pr, int maske, int val )
{
	int bit, ECMflag, ECMbyte, ECMrun1, ECMnumBits;


	if( tp->RXfinish ) return;
	ECMbyte = pr->ECMbyte;
	ECMrun1 = pr->ECMrun1;
	ECMflag = pr->ECMflag;
	ECMnumBits = pr->ECMnumBits;

	do
	{ bit = val & maske ? 1 : 0;
	  maske >>= 1;

/*- Flags checken !! --------------------------------------------------*/
	  ECMflag = (( ECMflag << 1 ) | bit ) & 0x0ff;

	  if( ECMflag == FLAG )
	  {
		  if( !pr->ECMsync )
		  { debug_C( '*' );
		    pr->ECMsync    = 1;
			pr->ECMnBytes  = 0;
		  }

		  if( pr->ECMnBytes )
			  switch( REVBYTE[ pr->ECMauxBuff[2] & 0x0ff ] )
			  {
			    case FCD :
					if( pr->ECMnBytes < 7 || pr->ECMnBytes > 262 || CRCcompareREV( pr->ECMcrc, pr->ECMauxBuff + pr->ECMnBytes - 2 ) )
					{ ECMinvalidate( tp,pr->ECMauxBuff[3] & 0x0ff,
										pr->ECMauxBuff + 4, pr->ECMnBytes - 6 );
					  tp->ECM_CRCerror = 1;
					}
					else
						ECMvalidate( tp,pr->ECMauxBuff[3] & 0x0ff,
										pr->ECMauxBuff + 4, pr->ECMnBytes - 6 );
					tp->numEOL = 0;
					break;
				case RCP :
					tp->numEOL++;
					if( tp->numEOL > 2 )
					{ tp->RXfinish = 1;
#ifdef RD_B1
					  debug_C( 'F' );
#else
					  debug_S( "RCP FINISH !!" );
#endif
					}
					break;
				default :
#ifndef RD_B1
					debug_S( "WRONG CMD" );
#endif
					break;
				}
		  pr->ECMcrc 	 = 0xffff;
		  pr->ECMnBytes	 = ECMnumBits = ECMbyte = ECMrun1 	 = 0;
		  continue;
	  }

/*--- check BitStuffing -----------------------------------------------*/
	  if( ECMrun1 == 5 && !bit )
	  { ECMrun1 = 0; /* Remove stuffed 0 Bit */
	    continue;
	  }

/*--- Update Statistics and Byte --------------------------------------*/
	  ECMbyte <<= 1;
	  if( bit )
	  { ECMbyte |= 0x01;
	    ECMrun1++;
	  }
	  else ECMrun1 = 0;

/*--- Hier sammeln wir 8 ungestafte Bits ------------------------------*/
	  if( ++ECMnumBits  == 8 )
	  { if( pr->ECMnBytes < 264 ) pr->ECMauxBuff[ pr->ECMnBytes++ ] = REVBYTE[ ECMbyte ];
	    if( pr->ECMnBytes > 2   ) CRCupdate( REVBYTE[ pr->ECMauxBuff[ pr->ECMnBytes - 3 ]], &pr->ECMcrc );
	    ECMnumBits = ECMbyte = 0;
	  }
	} while( maske );
	pr->ECMflag    = ECMflag;
	pr->ECMbyte    = ECMbyte;
	pr->ECMrun1    = ECMrun1;
	pr->ECMnumBits = ECMnumBits;
}
/*=====================================================================*\
	Aufruf von MODEM-Init und lokal aus sff.c-
\*=====================================================================*/
void	SFFinitLine	( T30PARAMS *tp, CSFF *pr, int first )
{

		if( first )
		{
#if defined(  FDEBUG ) && !defined( RD_B1 )
		CA_PRINTF( "SFF-INITLINE PPR %d PPSCMD %d\n", tp->PPRgesendet, tp->PPScmd );
#endif
		  tp->carrierLost = tp->RXfinish = 0;
		  if (!tp->PPRgesendet && tp->PPScmd != PPS_NULL )
		  { memset( pr, 0, sizeof( CSFF ));
		    tp->cumErrs = tp->numErrs = tp->actLine = 0;
		  }

			   if( NCPDactECM(tp->bKanal))	{ tp->generateSFF = generateECM; debug_KS( tp->bKanal, "generateECM\n" );}
		  else if( NCPDactT6( tp->bKanal ))	{ tp->generateSFF = generateT6;  debug_KS( tp->bKanal, "generateT6\n" ); }
		  else if( NCPDact2D( tp->bKanal ))	{ tp->generateSFF = generate2D;  debug_KS( tp->bKanal, "generate2D\n" ); }
		  else								{ tp->generateSFF = generate1D;  debug_KS( tp->bKanal, "generate1D\n" ); }

		  if (!tp->PPRgesendet && tp->PPScmd != PPS_NULL)
		  {
#ifdef JBIG_T85
			  if (NCPDactJBIG( tp->bKanal )){ InitJBIGDecoder(&(tp->sd));   debug_KS( tp->bKanal, "!!! INIT T.85 Decoder !!!\n"); }
			  else
#endif
			  if( NCPDact2D( tp->bKanal ) || NCPDactT6( tp->bKanal )) InitHuffmanDecoder2D(tp, pr );
		  }

		  if( pr != &tp->pr )
		  {
			if (!tp->PPRgesendet && tp->PPScmd != PPS_NULL )
			{ memset( &tp->pr, 0, sizeof( CSFF ));
			  _SFFINITLINE();
			  pr = &tp->pr;
			  _SFFINITLINE();
			}
			if( !tp->PPRgesendet && tp->PPScmd != PPS_NULL ) {
#ifdef JBIG_T85
				if (NCPDactJBIG( tp->bKanal )) { InitJBIGDecoder(&(tp->sd));   debug_KS( tp->bKanal, "!!! INIT T.85 Decoder !!!\n"); }
				else
#endif
				if( NCPDact2D( tp->bKanal ) || NCPDactT6( tp->bKanal )) InitHuffmanDecoder2D(tp, &tp->pr );
			}
		  }
		}
		if( !tp->PPRgesendet && tp->PPScmd != PPS_NULL ) _SFFINITLINE();
}

/*=====================================================================*\
\*=====================================================================*/
void	SFFdecodeBufInit	( CSFF *pr )
{
	pr->white2D    = 1;
	pr->curInd2D   = 0;
	pr->runs2D     = 0;
}
/*=====================================================================*\
\*=====================================================================*/
int	ECMnumData	( T30PARAMS *tp  )
{
	int i, num;

	for( num = 0, i = tp->ECMframe; i  < 256; i++  )
	{ /* if( !(tp->ecmdata[i].valid)   ) return num; */
	  if( tp->ecmdata[i].valid == 1 ) num++;
	  else return num;
	}
	return num;
}
/*=====================================================================*\
\*=====================================================================*/
#if 0
void ECMvalidateErrData	( T30PARAMS *tp  )
{
	int i;
	for( i = 0; i  < 256; i++  )
	  if( tp->ecmdata[i].valid == -1 )
	  { tp->ecmdata[i].dataLen = 0;
	    tp->ecmdata[i].valid   = 1;
	  }
}
#endif
/*=====================================================================*\
\*=====================================================================*/
int	ECMgenDATA	( T30PARAMS *tp  )
{
	CSFF *tf = &tp->pr;
	ECMDATA *ed;

	if( !NCPDactECM( tp->bKanal) )  return 0;
	if( tp->ECMframe >= 256 ) return 0;

	  ed = &tp->ecmdata[ tp->ECMframe];
	  if( ed->valid != 1 ) return 0;

/*	  if( SQDataFree( tp ) < 300 )return 1; */
	  if( SQDataFILL( tp ) > LFSIZE ) return 1;

#ifdef FDEBUG
{ char s[100]; sprintf( s, "ECMgenDATA[%3d len %4d cum %4d] FILL<%d>\n", 
					   tp->ECMframe, ed->dataLen, tp->cumErrs, SQDataFILL( tp ) ); debug_KS( tp->bKanal, s );
}
//	if( tp->ECMframe == 0 )
//	{ int i;
//		for( i = 0; i < ed->dataLen; i += 8 )
//			CA_PRINTF( "=== 0x%02x 0x%02x 0x%02x 0x%02x 0x%02x 0x%02x 0x%02x 0x%02x",
//			ed->data[i  ],ed->data[i+1],ed->data[i+2],ed->data[i+3],
//			ed->data[i+4],ed->data[i+5],ed->data[i+6],ed->data[i+7] );
//	}
#endif

/*- JPEG - Bits drehen !! ---------------------------------------------*/
		  if( NCPDactJPEG( tp->bKanal ) )
			  SQDataENQU( tp, ed->data, ed->dataLen );
		  else
			  generateSFFbuff( tp, tf, ed->data, ed->dataLen );
	  if( tp->cumErrs > 1000 ) DCN0_Abbau( ErrRemoteErr, tp );


	  tp->ECMframe++ ;
	  return 1;
}
