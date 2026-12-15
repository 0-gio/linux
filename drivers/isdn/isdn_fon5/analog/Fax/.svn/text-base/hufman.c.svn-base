/*=====================================================================*\
\*=====================================================================*/
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "faxcapi.h"
#include "modkerne.h"
#include "t30.h"
#include "fdebug.h"
#include "hdlc.h"
#include "ccitt.h"
#include "sff.h"

/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
#define EOL0		0x0010
#define EOL1		0x0018
#define EOLLEN		    12
#define EOLLEN2D	    13
#define W1728		0x4d80	/* 010011011 */
#define W1728len	     9
#define W0		0x3500	/* 00110101 */
#define W0len		     8

/*---------------------------------------------------------------------*/
/*---------- fuer 2-dim. Codierung ------------------------------------*/
/*---------------------------------------------------------------------*/
#define NO_WAIT		0
#define WAIT_HORZ	1

static HUFCODES d2Table[] =
{
  4,  0x1000,	      /* PASS,	"0001",        */
  3,  0x2000,	      /* HORZ,	"001",         */
  7,  0x0400,	      /*  VL3,	"0000010",     */
  6,  0x0800,	      /*  VL2,	"000010",      */
  3,  0x4000,	      /*  VL1,	"010",         */
  1,  0x8000,	      /*   V0,	"1",           */
  3,  0x6000,	      /*  VR1,	"011",         */
  6,  0x0c00,	      /*  VR2,	"000011",      */
  7,  0x0600	      /*  VR3,	"0000011"      */
};

/*=====================================================================*\
\*=====================================================================*/
void	EnqEOL	( T30PARAMS *tp, CSFF *tf )
{
	if( !NCPDactT6( tp->bKanal ) && !NCPDactJBIG( tp->bKanal ) ) 
	{
		int	fB, fillBits,  EOLsize;
		
		EOLsize = NCPDact2D( tp->bKanal ) ? EOLLEN2D : EOLLEN;
		fB = tp->minBits - ( tf->LineBits + EOLsize );
#ifdef RD_B1
		if( tp->phase == 3 && txDataFILL( tp->bKanal ) < 300 ) fB += 480;
#endif

		while( fB > 0 )
		{ fillBits = fB > 16 ? 16 : fB;
		  fB -= fillBits;
		  tp->EnqCode( tp, tf, fillBits, 0x0000 );
		}

		if( NCPDact2D( tp->bKanal ) )
		{
			if ( tf->count2D == tf->kMax2D )
			{
				tf->count2D = 0;
				tp->EnqCode( tp, tf, EOLLEN2D, EOL1 );	/* Marker 1Dim */
			}
			else tp->EnqCode( tp, tf, EOLLEN2D, EOL0 );	/* Marker 2Dim */
			tf->count2D++;
		}
		else tp->EnqCode( tp, tf, EOLLEN, EOL0 );
	}
	SFFdecodeBufInit( tf );
	tf->LineBits = 0;
}
/*=====================================================================*\
\*=====================================================================*/
void	EnqRTC	( T30PARAMS *tp, CSFF *tf )
{
	
	if( FileFormat( tp->bKanal ) == JPEG_FORMAT ) return;
	if( NCPDactT6( tp->bKanal ) )
	{	debug_S( "RTC_T6" );

		if( tf->a0 )
		{
			int len = MAX_LINE_LEN - tf->a0;

#ifdef FDEBUG
			CA_PRINTF( "RTC-T6 A0 %d + %d\n", tf->a0, len );
#endif
			tf->whiteRunLen = 0;
			if( len > 0 ) mmh( tp, tf, 0, len );
		}
		mmh( tp, tf, 0, 1728 );
		mmh( tp, tf, 0, 1728 );
		tp->EnqCode( tp, tf, EOLLEN, EOL0 );
		tp->EnqCode( tp, tf, EOLLEN, EOL0 );
	} else 
	{
		if( NCPDact2D( tp->bKanal ) )
		{ debug_S( "RTC2d" );
		
		  if( tf->a0 )
		  {
			  int len = MAX_LINE_LEN - tf->a0;

#ifdef FDEBUG
			CA_PRINTF( "RTC-2D A0 %d + %d\n", tf->a0, len );
#endif
			tf->whiteRunLen = 0;
			if( len > 0 ) mmh( tp, tf, 0, len );
			EnqEOL( tp, tf );
		  }

		  mmh( tp, tf, 0, 1728 ); EnqEOL( tp, tf );
		  mmh( tp, tf, 0, 1728 ); tf->count2D = tf->kMax2D;  EnqEOL( tp, tf );
		  tp->EnqCode( tp, tf, EOLLEN2D, EOL1 );
		  tp->EnqCode( tp, tf, EOLLEN2D, EOL1 );
		  tp->EnqCode( tp, tf, EOLLEN2D, EOL1 );
		  tp->EnqCode( tp, tf, EOLLEN2D, EOL1 );
		  tp->EnqCode( tp, tf, EOLLEN2D, EOL1 );
		  tp->EnqCode( tp, tf, EOLLEN2D, EOL1 );
		}
		else
		{ debug_S( "ENQRTC" );
		  tp->EnqCode( tp, tf, EOLLEN, EOL0 );
		  tp->EnqCode( tp, tf, EOLLEN, EOL0 );
		  tp->EnqCode( tp, tf, EOLLEN, EOL0 );
		  tp->EnqCode( tp, tf, EOLLEN, EOL0 );
		  tp->EnqCode( tp, tf, EOLLEN, EOL0 );
		  tp->EnqCode( tp, tf, EOLLEN, EOL0 );
		  tp->EnqCode( tp, tf, EOLLEN, EOL0 );
		  tp->EnqCode( tp, tf, EOLLEN, EOL0 );
		}
	}
}
/*=====================================================================*\
	ECM Bytes wegen evtl. Retransmissions zwischenspeichern
\*=====================================================================*/
void		ECMsaveByte	( T30PARAMS *tp, int actByte )
{

	tp->HUFbuff[ tp->HUFbuffPos++ ] = ( unsigned char ) actByte;
	if( tp->HUFbuffPos >= 256 )
	{
		tp->HUFbuffPos = 0;
		memcpy( tp->ecmdata[ tp->ECMframe ].data, tp->HUFbuff, 256 );

		tp->ecmdata[ tp->ECMframe ].dataLen = 256;
		tp->ecmdata[ tp->ECMframe ].valid = 1;
		if( tp->ECMframe < 255 )
		{ tp->ECMframe++;
#ifdef FDEBUG
		{ char s[100]; sprintf( s, "ECMframe %3d\n", tp->ECMframe ); debug_KS( tp->bKanal, s );
		}
#endif
		}
		else tp->ECMfull = 1;
	}
}
/*=====================================================================*\
	FAX Frames generieren
\*=====================================================================*/
void ECMappByte( T30PARAMS *tp, int bb )
{
	int i;

	CRCupdateMacro( bb, tp->HUFcrc );
	if( (( bb & 0x81 ) == 0 ) && ( bb != 0x7c ) && (bb != 0x3e) && (bb != 0x7e )) 
	{	tp->HUFbyte <<= ( 8   - tp->HUFbits );
		tp->HUFbyte  |= ( bb >> tp->HUFbits );
		TXDataENQU1( tp, tp->HUFbyte ); 
		tp->HUFbyte = bb;
		tp->HUFones = 0;
		return;
	}

	for( i = 0; i < 8; i++ )
	{
		tp->HUFbyte <<= 1;
		if( bb & 0x080 )
		{	tp->HUFbyte |= 1;
			tp->HUFones++;
		} else 
			tp->HUFones = 0;
		bb <<= 1;
		tp->HUFbits++;

		if( tp->HUFbits >= 8 ) 
		{ TXDataENQU1( tp, tp->HUFbyte ); 
		  tp->HUFbyte = tp->HUFbits = 0;
		}
		
		if( tp->HUFones >= 5 )
		{
			tp->HUFbyte <<= 1;
			tp->HUFones = 0;
			tp->HUFbits++;
			if( tp->HUFbits >= 8 ) 
			{	TXDataENQU1( tp, tp->HUFbyte ); 
				tp->HUFbyte = tp->HUFbits = 0;
			}
		}
	}
}
/*=====================================================================*\
\*=====================================================================*/
void ECMappFlags( T30PARAMS *tp, int number )
{
	tp->HUFones = 0;
	switch( tp->HUFbits )
	{ case 0 : default :
		while( number-- ) TXDataENQU1( tp, FLAG );
		tp->HUFbyte = tp->HUFbits = 0;
		return;
	  case 7 :
		while( number-- )
		{ TXDataENQU1( tp, ( tp->HUFbyte << 1 ));
		  tp->HUFbyte = FLAG;
		}
		return;
	  case 6 :
		while( number-- )
		{ TXDataENQU1( tp, ( tp->HUFbyte << 2 ) | 0x01);
		  tp->HUFbyte = FLAG;
		}
		return;
	  case 5 :
		while( number-- )
		{ TXDataENQU1( tp, ( tp->HUFbyte << 3 ) | 0x03);
		  tp->HUFbyte = FLAG;
		}
		return;
	  case 4 :
		while( number-- )
		{ TXDataENQU1( tp, ( tp->HUFbyte << 4 ) | 0x07);
		  tp->HUFbyte = FLAG;
		}
		return;
	  case 3 :
		while( number-- )
		{ TXDataENQU1( tp, ( tp->HUFbyte << 5 ) | 0x0f);
		  tp->HUFbyte = FLAG;
		}
		return;
	  case 2 :
		while( number-- )
		{ TXDataENQU1( tp, ( tp->HUFbyte << 6 ) | 0x1f);
		  tp->HUFbyte = FLAG;
		}
		return;
	  case 1 :
		while( number-- )
		{ TXDataENQU1( tp, ( tp->HUFbyte << 7 ) | 0x3f);
		  tp->HUFbyte = FLAG;
		}
		return;
	}
}
/*=====================================================================*\
\*=====================================================================*/
void ECMresetdata	( T30PARAMS *tp, CSFF *pr, int TX )
{
	tp->ECM_CRCerror = tp->ECMframe     = 0;
	if( !TX ) SFFinitLine( tp, pr, 1 );

	if( NCPDactECM( tp->bKanal ) )
	{ int i;
	  
	  debug_KS( tp->bKanal, "RESET ECM DATA\n" );
	  for( i = 0; i < 256; i++ )
		  tp->ecmdata[i].valid = tp->ecmdata[i].dataLen = 0;
	}
}
/*=====================================================================*\
\*=====================================================================*/
static	void	checkQueue	( T30PARAMS *tp )
{
	if( tp->phase 
	 && tp->phase < 5 
	 && !tp->RTCgesendet
	 && !tp->useV34 /* akokokokok*/
	 && txDataFILL( tp->bKanal ) < 150 )
	{
		NCPD_FILLFRAMES( tp->bKanal )++; debug_S( "====== FILL ======" );
		ECMappFlags( tp, 550 - txDataFILL( tp->bKanal ));
	}
}
/*=====================================================================*\
\*=====================================================================*/
void ECMsendData	( T30PARAMS *tp )
{
	unsigned char *p;
	int		 crc, len, num, ff;
#ifdef FDEBUG
char *s1 = "", *s2 = "";
#endif

	if( txDataFree( tp->bKanal ) < 400 ) return;
	if( tp->ECMframe < tp->HUFframeECM || !tp->ecmdata[ tp->HUFframeECM ].valid ) 
	{ checkQueue( tp );
	  return;
	}
	if( tp->TXPPR )
	{ int shifts = tp->HUFframeECM & 7;
	  int tPPP   = tp->PPRdata[ tp->HUFframeECM / 8 ];

      if( !( tPPP & ( 0x80 >> shifts ) ))
	  {	tp->HUFframeECM++;
	     checkQueue( tp );
	     return;
	  }
	}

/*- ADDRESS CONTROL FCD FrameNO ---------------------------------------*/
	ff = txDataFILL( tp->bKanal );
	if( ff < 150 )
	{ ECMappFlags( tp, 350 - ff ); 
#ifdef FDEBUG
	  s1 = "--- F1 ---";
#endif
	}

	tp->PPSframes++;
	tp->HUFcrc = 0x0ffff;
	ECMappByte( tp, ADDRESS  );
	ECMappByte( tp, CONTROL0 );
	ECMappByte( tp, FCD		 );
	ECMappByte( tp, REVBYTE[ tp->HUFframeECM ] );

/*- DATA    256 Byte --------------------------------------------------*/
	p	= tp->ecmdata[ tp->HUFframeECM ].data;
	len = tp->ecmdata[ tp->HUFframeECM ].dataLen;
	for( num = 0; num < len; num++ ) 	ECMappByte( tp, p[num ] );

/*- FCS     2   Byte --------------------------------------------------*/
	crc = ~tp->HUFcrc;
	ECMappByte( tp, ( crc >> 8 ) & 0x0ff );
	ECMappByte( tp,   crc        & 0x0ff );

/*- FLAGs   max 4 -----------------------------------------------------*/
	ff = txDataFILL( tp->bKanal );
	if( ff < 350 )
	{ 
#ifdef FDEBUG		
	  s2 = "+++ F2 +++";
#endif
	  ECMappFlags( tp, 550 - ff );
	} else ECMappFlags( tp, 1 );
	tp->HUFframeECM++;

#ifdef FDEBUG
	{ char s[100];
	  sprintf( s, "HUFframe[%3d-%3d]%4d %s%s\n",
		  tp->HUFframeECM, len, txDataFILL( tp->bKanal ), s1, s2 );
	  debug_KS( tp->bKanal, s );
	}
#endif
}
/*=====================================================================*\
\*=====================================================================*/
int	ECMsendRCP	( T30PARAMS *tp )
{
	int i, crc;

	if( tp->HUFbuffPos && !tp->ECMfull )
	{
		memset( tp->ecmdata[ tp->ECMframe ].data, 0x00, 256 );
		memcpy( tp->ecmdata[ tp->ECMframe ].data, tp->HUFbuff, tp->HUFbuffPos );
		tp->ecmdata[ tp->ECMframe ].dataLen = tp->HUFbuffPos; /* 256 */
		tp->ecmdata[ tp->ECMframe ].valid = 1;
#ifdef FDEBUG
		{ char  s[100]; sprintf( s, "ECMframe %3d-%3d apppp\n", tp->ECMframe, tp->HUFbuffPos ); debug_S( s );
		}
#endif
		tp->HUFbuffPos = 0;
		if( tp->ECMframe < 255 ) tp->ECMframe++;
		ECMsendData( tp );
	}

	if( tp->ECMframe > tp->HUFframeECM ) 
	{ ECMsendData( tp ); debug_S( "Da hatten wir noch eins!!" );
	  return 1;
	}

	for( i = 0; i < 3; i++ )
	{ tp->HUFcrc = 0x0ffff;
	  ECMappByte( tp, ADDRESS );
	  ECMappByte( tp, i < 2 ? CONTROL0 : CONTROL1 );
	  ECMappByte( tp, RCP );
	  crc = ~tp->HUFcrc;
	  ECMappByte( tp, ( crc >> 8 ) & 0x0ff );
	  ECMappByte( tp,   crc        & 0x0ff );
	  ECMappFlags( tp, 1 );
	}
	ECMappFlags( tp, 10 );
	return 0;
}
/*=====================================================================*\
	Enqueue von code -> TXqueue
\*=====================================================================*/
void	EnqCodeNoECM( T30PARAMS *tp, CSFF *tf, int nBits, unsigned code )
{
	int	bits;

/*---------------------------------------------------------------------*/
	while( nBits )
	{ bits = 8 - tf->HUFBitPos;
	  tf->HUFactByte |= ( code >> ( 16 - bits ) );
	  if( bits > nBits ) bits = nBits;
	  nBits  -= bits;
	  tf->HUFBitPos += bits;
	  tf->LineBits  += bits;

	  if( tf->HUFBitPos > 7 )
	  { TXDataENQU1( tp, tf->HUFactByte & 0x0ff );
	    tf->HUFactByte = tf->HUFBitPos = 0;
	  }
	  code <<= bits;
	}
}
/*=====================================================================*\
	Enqueue von code -> TXqueue
\*=====================================================================*/
void	EnqCodeECM  ( T30PARAMS *tp, CSFF *tf, int nBits, unsigned code )
{
	int	bits, HUFactByte, HUFBitPos;

	HUFactByte = tf->HUFactByte;
	HUFBitPos  = tf->HUFBitPos;
/*---------------------------------------------------------------------*/
	while( nBits )
	{ bits = 8 - HUFBitPos;
	  HUFactByte |= ( code >> ( 16 - bits ) );
	  if( bits > nBits ) bits = nBits;
	  nBits     -= bits;
	  HUFBitPos += bits;
	  tf->LineBits  += bits;

	  if( HUFBitPos > 7 )
	  {	tp->HUFbuff[ tp->HUFbuffPos++ ] = (unsigned char ) HUFactByte;
		if( tp->HUFbuffPos >= 256 )
		{ tp->HUFbuffPos = 0;
		  memcpy( tp->ecmdata[ tp->ECMframe ].data, tp->HUFbuff, 256 );

		  tp->ecmdata[ tp->ECMframe ].dataLen = 256;
		  tp->ecmdata[ tp->ECMframe ].valid = 1;
		  if( tp->ECMframe < 255 )
		  { tp->ECMframe++;
#ifdef xFDEBUG
		  { char s[100]; sprintf( s, "ECMframe %3d\n", tp->ECMframe ); debug_S( s );
		  }
#endif
		  }
		  else tp->ECMfull = 1;
		}

	    HUFactByte = HUFBitPos = 0;
	  }
	  code <<= bits;
	}
	tf->HUFactByte = HUFactByte;
	tf->HUFBitPos  = HUFBitPos;
}
/*=====================================================================*\
	White Run fr eine Zeile versenden und EOL anh„ngen
\*=====================================================================*/
void	EnqWhite	( T30PARAMS *tp, CSFF *tf )
{
#ifdef JBIG_T85
	if ( NCPDactJBIG( tp->bKanal ) ) sff2jbig(tp, tf, 0, 1728);
	else
#endif
	{
		if( NCPDactT6( tp->bKanal ) || NCPDact2D( tp->bKanal )) mmh( tp, tf, 0, 1728 );
		else
		{ tp->EnqCode( tp, tf, W1728len, W1728 );
		  tp->EnqCode( tp, tf, W0len,	  W0 );
		}
		EnqEOL ( tp, tf);
	}
}
/*=====================================================================*\
	1-dimensionale Codierung
\*=====================================================================*/
void encode1D ( T30PARAMS *tp, CSFF *tf, int color, int len )
{
	HUFCODES *ht;
	int  ind;

/*---------------------------------------------------------------------*/
	if( len < 0 || len > MAX_LINE_LEN  )
	{
#ifdef FDEBUG
		char s[100];
		sprintf( s, "Falsche Länge in encode1D <%d> =========================", len ); debug_S( s );
#endif
			return;
	}
/*---------------------------------------------------------------------*/
	ht = color ? blackTable : whiteTable;
	if( len >= 64 )
	{ ind = ( len >> 6 ) + 63;
	  tp->EnqCode( tp, tf, ht[ind].nbits, ht[ind].bits );
	  len &= 0x3f;
	}
	tp->EnqCode( tp, tf, ht[len].nbits, ht[len].bits );
}
/*=====================================================================*\
	1-dimensionale Codierung
\*=====================================================================*/
void RXencodeRun	( T30PARAMS *tp, CSFF *tf, int color, int len )
{
	HUFCODES *ht;
	int  ind;
/*---------------------------------------------------------------------*/
	if( len < 0 || len > MAX_LINE_LEN  )
	{
#ifdef FDEBUG
		char s[100];
		sprintf( s, "Falsche Länge in RxEncodeRun <%d> =========================", len ); debug_S( s );
#endif
			return;
	}
	ht = color ? whiteTable : blackTable;
	if( len >= 64 )
	{ ind = ( len >> 6 ) + 63;
	  RXEnqCode( tp, tf, ht[ind].nbits, ht[ind].bits );
	  len &= 0x3f;
	}
	RXEnqCode( tp, tf, ht[len].nbits, ht[len].bits );
}
/*=====================================================================*\
	Enqueue von code -> LINEBUFF
\*=====================================================================*/
void	RXEnqCode ( T30PARAMS *tp, CSFF *tf, int nBits, unsigned int code )
{
	int	bits;

	while( nBits )
	{
		bits = 8 - ( tf->HUFBitPos );
		tf->HUFactByte |= ( code >> ( 16 - bits ) );
		if( bits > nBits ) bits = nBits;
		nBits  -= bits;
		tf->HUFBitPos += bits;

		if( tf->HUFBitPos > 7 )
		{ 

			if( tp->HUFbuffPos >= tp->maxBytesPerLine )
			{ 
#ifdef FDEBUG
				CA_PRINTF( "Zeile > 13.1 sek [%d:%d] %d", tp->maxBytesPerLine, tp->HUFbuffPos, tp->LineBuffPtr - tp->LineBuff );
#endif
				tp->RXfinish = 1;
				SFFpageHeader( tp, 1 );
				tf->HUFactByte = tf->HUFBitPos = 0;
				DCN0_Abbau( ErrNoRemoteFax, tp );
				return;
			}
			*tp->LineBuffPtr++ = REVBYTE[ tf->HUFactByte & 0x0ff ];
			tf->HUFactByte = tf->HUFBitPos = 0;
			tp->HUFbuffPos++;
		}
		code = ( code << bits ) & 0x0ffff;
	}
}
/*=====================================================================*\
\*=====================================================================*/
void RXEncodeFlush	( T30PARAMS *tp, CSFF *tf )
{
	if( tf->HUFBitPos )
		tp->LineBuff[ tp->HUFbuffPos++ ] = REVBYTE[ tf->HUFactByte & 0x0ff ];
}

/*=====================================================================*\
	2-dimensionale Codierung
\*=====================================================================*/
static void mmh_core ( T30PARAMS *tp, CSFF *tf, int color, int len )
{
	*tf->pNRL = len;
	tf->pNRL++;

#ifndef RD_B1
if( tf->a0 < 0 || tf->a0 + len > MAX_LINE_LEN)
{
#ifdef FDEBUG
	CA_PRINTF( "mmhCore A0 %d len %d\n", tf->a0, len );
#endif
	mmhInit( tp, tf );
	return;
}
#endif

 /*---------- 2nd 1-dim. Code for Horizontal Mode ---------------------*/
	if (tf->wait == WAIT_HORZ) {
		tf->wait = NO_WAIT;
		tf->a0 += len;
		encode1D(tp, tf, color, len);
	}

 /*---------- 1st Reference Line --------------------------------------*/
	else if (tf->count2D == 1) {
		tf->a0 += len;
		encode1D(tp, tf, color, len);
	}

	else {

		int dif, a0tmp, b1tmp, nPassModes=0;

 /*---------- Detect a1, b1 and b2 ------------------------------------*/
		if (tf->firstRun) {
			tf->firstRun = 0;
			tf->a1 = len;
			tf->b1 = *tf->pRL;
			tf->pRL++;
			tf->b2 = tf->b1 + *tf->pRL;
			tf->pRL++;
		} else {
			tf->a1 = tf->a0 + len;
			if (tf->pRL - tf->pStartRL > 1) {
				tf->b2  = tf->b1;
				tf->pRL--;
				tf->b1 -= *(tf->pRL - 1);
				tf->RefColor = !tf->RefColor;
			}
			while (tf->b1 <= tf->a0 || tf->RefColor != color) {
				tf->b1  = tf->b2;
				tf->b2 += *tf->pRL;
				tf->pRL++;
				tf->RefColor = !tf->RefColor;
			}
		}

/*---------- PASS Mode -----------------------------------------------*/
		a0tmp = tf->a0;
		b1tmp = tf->b1;
		while (tf->b2 < tf->a1) {
			nPassModes++;
			a0tmp = tf->b2;
			while (b1tmp <= a0tmp || tf->RefColor != color) {
				b1tmp = tf->b2;
				tf->b2 += *tf->pRL;
				tf->pRL++;
				tf->RefColor = !tf->RefColor;
			}
		}
		/* HORIZONTAL Mode kuerzer als x-mal PASS Mode ? */
/*		if (nPassModes < 5 || ((tf->a0+len >= MAX_LINE_LEN) && (nPassModes < 8))) { */
			while (nPassModes--)
				tp->EnqCode( tp, tf, d2Table[0].nbits, d2Table[0].bits );
			tf->a0 = a0tmp;
			tf->b1 = b1tmp;
/*		}	*/

 /*---------- HORIZONTAL Mode -----------------------------------------*/
		dif = tf->a1 - tf->b1;
		tf->b1 = b1tmp;
		if ((dif < -3) || (dif > 3)) {
			tp->EnqCode( tp, tf, d2Table[1].nbits, d2Table[1].bits );
			encode1D(tp, tf, color, tf->a1 - tf->a0);
			tf->a0 = tf->a1;
			if (tf->a0 < MAX_LINE_LEN) tf->wait = WAIT_HORZ;
			else encode1D(tp, tf, color^1, 0);
		}

 /*---------- VERTICAL Mode -------------------------------------------*/
		else {
			tp->EnqCode( tp, tf, d2Table[5+dif].nbits, d2Table[5+dif].bits );
			tf->a0 = tf->a1;
		}
	}

 /*---------- EOL -----------------------------------------------------*/
	if (tf->a0 >= MAX_LINE_LEN) {
		*tf->pNRL		= 0;  /* set last len to Zero */
		tf->a0			= 0;
		tf->firstRun	= 1;
		tf->RefColor	= WHITE;
		tf->pRL			= tf->pStartNRL;
		tf->pNRL		= tf->pStartRL;
		tf->pStartRL	= tf->pRL;
		tf->pStartNRL	= tf->pNRL;
	}
}
/*=====================================================================*\
	Eliminiert schwarze Runs der Laenge 0 und ruft die eigentliche
	2D-Encodierung auf
\*=====================================================================*/
void mmh ( T30PARAMS *tp, CSFF *tf, int color, int len )
{
	if (color == WHITE) {
		tf->whiteRunLen += len;
		if ( tf->a0 + tf->whiteRunLen >= MAX_LINE_LEN ) {
			mmh_core(tp, tf, WHITE, tf->whiteRunLen);
			tf->whiteRunLen = 0;
		}
	} else {
		if (len) {
			mmh_core(tp, tf, WHITE, tf->whiteRunLen);
			mmh_core(tp, tf, BLACK, len);
			tf->whiteRunLen = 0;
		}
	}
}
/*=====================================================================*\
	Aufruf Seitenanfang
\*=====================================================================*/
void	mmhInit ( T30PARAMS *tp, CSFF *tf )
{
	
	if (NCPDactT6( tp->bKanal )) {
		debug_S("MMH T6 Init Encoder !!!!!");
		tf->kMax2D  = -1;
		tf->count2D = -1;
	}
	else {
		debug_S("MMH 2D Init Encoder !!!!!");
		tf->kMax2D  = 4;
		tf->count2D = tf->kMax2D;
	}
	tp->RefLenBuf1[0] = MAX_LINE_LEN;
	tp->RefLenBuf1[1] = 0;
	tp->RefLenBuf2[0] = MAX_LINE_LEN;
	tp->RefLenBuf2[1] = 0;

	tf->RefColor	= WHITE;
	tf->pStartRL	= tp->RefLenBuf1;
	tf->pStartNRL	= tp->RefLenBuf2;
	tf->pRL			= tf->pStartRL;
	tf->pNRL		= tf->pStartNRL;
	tf->wait		= NO_WAIT;
	tf->a0			= 0;
	tf->firstRun	= 1;
	tf->whiteRunLen = 0;
}
