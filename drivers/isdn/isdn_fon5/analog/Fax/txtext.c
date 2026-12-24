/*=====================================================================*\
\*=====================================================================*/
#include	<stdio.h>
#include	<stdlib.h>
#include	<string.h>
#include	"faxcapi.h"
#include	"fdebug.h"
#include	"faxparam.h"
#include	"modem.h"
#include	"t30.h"
#include	"font.h"

/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
#define XSIZE	       1728
#define FONTHEIGHT	 14
#define MAXLINES	 80

/*----- STATES txTextCont ---------------------------------------------*/
#define CHAROUT 	0
#define LASTCHAR	1
#define LEERZEILE	2

#define LINESTART	0
#define CHARCOPY	1
#define CODER		2

/*---------------------------------------------------------------------*/
/*----- PROTOTYPES ----------------------------------------------------*/
/*---------------------------------------------------------------------*/
static	void  setOffsets      ( TXTEXT *tx, int special );
static	void  initText	      ( TXTEXT *tx, int breite, int hoehe, int nlines,
				int numLines, int rand );

/*=====================================================================*\
\*=====================================================================*/
void	txHeadline	( T30PARAMS *tp )
{
	int   x, len;
	char  *txt, *TN;
	extern unsigned char AVMTime[];
	TXTEXT	  *tx = &tp->txtext;

/*---------------------------------------------------------------------*/
	x = NCPDgetResolution( tp->bKanal ) ? 2 : 1;
	initText( tx, 2, x, x, 0, 80 );

/*----- Header aufsetzen ----------------------------------------------*/
	txt = (char * ) tx->txt;
	memcpy( txt, NCPDgetHeadline( tp->bKanal ), 32 );
	txt[32] = '\0';
	x = strlen( txt );
	memset( txt + x, ' ', TXTSIZE - x - 1 );

/*---------------------------------------------------------------------*/
	len = AVMTime[0];
	if( len > 16 ) len = 16;
	for( x = 0; x < len; x++ ) txt[65 + x] = AVMTime[x +1];

/*---------------------------------------------------------------------*/
	TN = NCPDgetStationID( tp->bKanal );
	for( x = 19; x >= 0; x-- )
	  txt[ 35 + 19 - x ] = REVBYTE[ TN[x] & 0x0ff ];

/*---------------------------------------------------------------------*/
	memset(  txt + 85, ' ', 7 );
	sprintf( txt + 91, "%04d", tp->SEITEN + 1 );

/*---------------------------------------------------------------------*/
	tx->txtLen     = strlen( txt );
	tx->line       = NCPDgetSpeed(tp->bKanal ) > 9600 ? - 15 : -10; /* Leerzeilen einbauen */
	tx->phase      = LEERZEILE;
	setOffsets( tx, 0 );
}
/*=====================================================================*\
\*=====================================================================*/
void	sendText      ( T30PARAMS *tp,	unsigned char *s )
{
	char  *txt;
	int   len;
	TXTEXT	  *tx = &tp->txtext;

/*---------------------------------------------------------------------*/
	if( !tx->txtLen )
	{ initText( tx, 2, 1, 1, 0, 80 );
	  txt = (char *) tx->txt;
	  len = min( strlen( (char *) s ), TXTSIZE );
	  if( len ) memcpy( txt, s, len );
	  tx->txtLen	 = len;
	}
	tx->phase = CHAROUT;
	setOffsets( tx, 1 );
}
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
#define 	CODE_CHAR(mask) 	\
	c = aChar & mask ? 1 : 0;	\
	if( c != ac )			\
	{ tp->codeRun( tp, tf, ac, run );   \
	  runs += run;			\
	  ac	= c;			\
	  run	= at->BREITE;		\
	} else run += at->BREITE;	\

/*=====================================================================*\
	1 Zeile Konvertieren und einqueuen
\*=====================================================================*/
int	txTextCont  ( T30PARAMS *tp, CSFF *tf )
{
	int	c, ac, run, runs, aChar;
	TXTEXT *at = &tp->txtext;

/*---------------------------------------------------------------------*/
	switch( at->phase )
	{
	  case LEERZEILE :
		if( at->line < 0 )
		{ EnqWhite( tp, tf );
		  at->line++;
		  break;
		} 
		at->phase = CHAROUT;
/*---------------------------------------------------------------------*/
	  case CHAROUT :
		ac   = at->actColor;
		run  = at->actRun;
		runs = at->runs;
		if( at->actChar >= at->txtLen ) goto NEXT;

AGAIN:		aChar = at->offs[ at->actChar ][at->line] & 0x0ff;
		if( !aChar )
		{ if( ac )
		  { tp->codeRun( tp, tf, ac, run );
		    runs += run;
		    ac	  =  run = 0;
		  }
		  run += at->CWIDTH;
		}
		else if( aChar == 0x0ff )
		{ if( !ac )
		  { tp->codeRun( tp, tf, ac, run );
		    runs += run;
		    ac	  =  1;
		    run = 0;
		  }
		  run += at->CWIDTH;
		}
		else
		{ CODE_CHAR( 0x80 );
		  CODE_CHAR( 0x40 );
		  CODE_CHAR( 0x20 );
		  CODE_CHAR( 0x10 );
		  CODE_CHAR( 0x08 );
		  CODE_CHAR( 0x04 );
		  CODE_CHAR( 0x02 );
		  CODE_CHAR( 0x01 );
		  if( at->FONTWIDTH > 8 )
		  { CODE_CHAR( at->MASK9[ at->actChar ] );
		  }
		}

NEXT :		if( ++at->actChar >= at->txtLen ) at->phase = LASTCHAR;
		else if( txDataFree( tp->bKanal ) > 150 ) goto AGAIN;
		at->actColor = ac;
		at->actRun   = run;
		at->runs     = runs;
		if( at->phase != LASTCHAR ) break;

	/*----- Zeile abschliessen ------------------------------------*/
	  case LASTCHAR :
		if( at->actColor )
		{ tp->codeRun( tp, tf, at->actColor, at->actRun );
		  at->runs += at->actRun;
		}

	/*----- fill to end of line with white -------------------------*/
		at->actRun = XSIZE - at->runs;
		if( at->actRun > 0 ) tp->codeRun( tp, tf, 0, at->actRun );

/*---------------------------------------------------------------------*/
		EnqEOL( tp, tf );
/*		EnqInit( tp ); */
		--at->nLines;
		if( at->nLines )
		{ at->phase    = CHAROUT;
		  at->actChar  = at->runs =
		  at->actColor = 0;
		  at->actRun   = at->lRand;
		  break;
		}

		if( ++at->line < FONTHEIGHT )
		{ at->phase    = CHAROUT;
		  at->actChar  = at->runs =
		  at->actColor = 0;
		  at->nLines   = at->HOEHE;
		  at->actRun   = at->lRand;
		} else
		{ at->txtLen = 0;
		  return( 0 );
		}
		break;
	}
	return( 1 );
}
/*=====================================================================*\
\*=====================================================================*/
static	void	setOffsets( TXTEXT *tx, int special )
{
	int i;
	unsigned char *font;

/*---------------------------------------------------------------------*/
	font = _fnt8x14;
	if( special &&	tx->maxChar > TXTSIZENORM ) tx->FONTWIDTH = 9;
	else					    tx->FONTWIDTH = 8;

/*---------------------------------------------------------------------*/
	for( i = 0; i < tx->txtLen; i++ )
	{ tx->offs[i]  =  font + ((unsigned ) 14 ) * tx->txt[i];
	  tx->MASK9[i] = (unsigned char) ( tx->txt[i] & 0x80 ? 0x01 : 0x00 );
	}
	tx->CWIDTH = tx->FONTWIDTH * tx->BREITE;
}
/*=====================================================================*\
\*=====================================================================*/
void	txTextInit    ( T30PARAMS *tp )
{
	TXTEXT *tx = &tp->txtext;
	int	format = FileFormat( tp->bKanal );

	tp->LASTDOC = 1;
	tx->numLines =	0;
#if 0
	tx->lochRand =
		format == DATEV_CONDENSED_20 ||
		format == DATEV_20 ? 190 : 80;
#else
	switch( format )
	{ case DATEV_CONDENSED_20 : tx->lochRand = 160; break;
	  case DATEV_20 	  : tx->lochRand = 190; break;
	  default		  : tx->lochRand =  80; break;
	}
#endif
	tx->maxChar  =
		format == DATEV_CONDENSED_20 ||
		format == DATEV_CONDENSED  ? TXTSIZEMAX : TXTSIZENORM;
	tx->cMult =
#if 0
		2;
#else
		format == DATEV_CONDENSED_20 ||
		format == DATEV_CONDENSED  ? 1 : 2;
#endif
}
/*=====================================================================*\
\*=====================================================================*/
int	txText	      ( T30PARAMS *tp, CSFF *tf )
{
	char *txt;
	int  b;
	TXTEXT	  *tx = &tp->txtext;

/*---------------------------------------------------------------------*/
	txt = (char *) tx->txt;

/*---------------------------------------------------------------------*/
	switch( tx->tState )
	{
	  case LINESTART : /* Spaces setzen */
		b = NCPDgetResolution( tp->bKanal ) ? 2 : 1;
		initText( tx,
			tx->cMult,
			b, b,
			tx->numLines,
			tx->lochRand );
		tx->tState   = CHARCOPY;
		/* kein break */
	  case CHARCOPY : /* Bis EOL Zeichen kopieren */
		while( E1_TxDatenFill( tp ) )
		{
		  b = E1_TxDatenGetByte( tp );
		  switch( b )
		  { case 0x0d : break;
		    case 0x0a :
			tx->tState = CODER;
			tx->phase  = CHAROUT;
			setOffsets( tx, 1 );
/*			EnqInit( tp ); */
			return( 1 );
		    case 0x0c :   /* FORMFEED */
			tp->LASTDOC = 0;
			if( !tx->txtLen ) return( 0 );
			tx->tState = CODER;
			tx->phase  = CHAROUT;
			setOffsets( tx, 1 );
/*			EnqInit( tp ); */
			return( 1 );
		    case '\t':
			b = 8 - ( tx->txtLen % 8 );
			while( b-- )
				txt[ tx->txtLen++ ] = ' ';
			if( tx->txtLen >= tx->maxChar )
			{ tx->tState = CODER;
			  tx->phase  = CHAROUT;
			  setOffsets( tx, 1 );
/*			  EnqInit( tp ); */
			  return( 1 );
			}
			break;
		    default :
			txt[ tx->txtLen++ ] = ( unsigned char ) b;
			if( tx->txtLen >= tx->maxChar )
			{
/*======================= Look Ahead ==================================*\
xxxxxxxxxxxxxxxxxxxxxxxx  b = *tp->buff & 0x0ff;
xxxxxxxxxxxxxxxxxxxxxxxx  if( b == 0x0d ||  b == 0x0a || b == 0x0c ) break;
\*=====================================================================*/
			  tx->tState = CODER;
			  tx->phase  = CHAROUT;
			  setOffsets( tx, 1 );
/*			  EnqInit( tp ); */
			  return( 1 );
			}
			break;
		  }
		}
		break;
	  case CODER : /* Zeichen kodieren */
		if( !txTextCont( tp, tf ) )
		{
		  tx->numLines++;
		  if( !tp->LASTDOC || ( tx->numLines >= MAXLINES ) )
		  { tp->LASTDOC = 0;
		    return( 0 );
		  }
		  else tx->tState = LINESTART;
		}
		return( 1 );
	}
	return( 1 );
}
/*=====================================================================*\
\*=====================================================================*/
static	void  initText	      ( TXTEXT *tx, int breite,
				int hoehe, int nlines,
				int numLines, int rand )
{
	int lr, mc, cm;

	lr = tx->lochRand;
	mc = tx->maxChar;
	cm = tx->cMult;
	memset( tx, 0, sizeof( TXTEXT ) );
	tx->BREITE   = breite;
	tx->HOEHE    = hoehe;
	tx->nLines   = nlines;
	tx->numLines = numLines;
	tx->lRand    = rand;
	tx->actRun   = rand;

	tx->lochRand = lr;
	tx->maxChar  = mc;
	tx->cMult    = cm;
}
