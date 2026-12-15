/*=====================================================================*\
\*=====================================================================*/
#include "T30Modem.h"
//#include <stdio.h>	/* debug */
//#include <string.h>
//
//#include "t38.h"
//#include "t38asn1.h"
//#include "utillib.h"
//#include "T38toFax.h"
//#include "hdlc.h"
//#include "t30.h"
//#include "T38Fax.h"
#include "ccitt.h"
//#include "RevByte.h"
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
#define W0			0x3500	/* 00110101 */
#define W0len		     8

/*---------------------------------------------------------------------*/
/*---------- fuer 2-dim. Codierung ------------------------------------*/
/*---------------------------------------------------------------------*/
#define NO_WAIT		0
#define WAIT_HORZ	1

static void mmh_core(	T3x *tp, int color, int len );

static const HUFCODES d2Table[] =
{
  { 4,  0x1000},	      /* PASS,	"0001",        */
  { 3,  0x2000},	      /* HORZ,	"001",         */
  { 7,  0x0400},	      /*  VL3,	"0000010",     */
  { 6,  0x0800},	      /*  VL2,	"000010",      */
  { 3,  0x4000},	      /*  VL1,	"010",         */
  { 1,  0x8000},	      /*   V0,	"1",           */
  { 3,  0x6000},	      /*  VR1,	"011",         */
  { 6,  0x0c00},	      /*  VR2,	"000011",      */
  { 7,  0x0600}		      /*  VR3,	"0000011"      */
};
#if 0
static void PrintToken( int nBits, unsigned int code );
#endif
static void mmhInit_1D_DoNothing(	T3x *tp );
static void mmhInit_T6(				T3x *tp );
static void mmhInit_2DnoT6(			T3x *tp );
static void mmhInit_Core (			T3x *tp );
static void EnqWhite_2DorT6(		T3x *tp );
static void EnqWhite_1D(			T3x *tp );


const FctCollectionTx	fctCollTx_1D		= { /*EnqEOLCore	=*/	EnqEOLCore_1D,				
												/*EnqRTC		=*/	EnqRTC_1D,					
												/*CodeRun		=*/ encode1D,					
												/*MmhInit		=*/ mmhInit_1D_DoNothing,		
												/*EnqWhite		=*/ EnqWhite_1D,				
												/*name			=*/ CDS( "1D" )				
											  };

const FctCollectionTx	fctCollTx_2DnoT6	= { /*EnqEOLCore	=*/	EnqEOLCore_2DnoT6,		
												/*EnqRTC		=*/	EnqRTC_2DnoT6,			
												/*CodeRun		=*/ mmh,				
												/*MmhInit		=*/ mmhInit_2DnoT6,
												/*EnqWhite		=*/ EnqWhite_2DorT6,
												/*name			=*/ CDS( "2DnoT6" )
											  };

const FctCollectionTx	fctCollTx_T6		= { /*EnqEOLCore	=*/	EnqEOLCore_T6,		
												/*EnqRTC		=*/	EnqRTC_T6,				
												/*CodeRun		=*/ mmh,				
												/*MmhInit		=*/ mmhInit_T6,
												/*EnqWhite		=*/ EnqWhite_2DorT6,
												/*name			=*/ CDS( "T6" )
											   };

const FctCollectionRx	fctCollRx_ECM_1D		= { /*generateSFF	=*/generateECM,		
													/*ECM_Decode	=*/DecodeECM_1D,	
													/*name			=*/CDS( "ECM_1D" )	
												  };

const FctCollectionRx	fctCollRx_ECM_2DnoT6	= { /*generateSFF	=*/generateECM,
													/*ECM_Decode	=*/DecodeECM_2DnoT6,
													/*name			=*/CDS( "ECM_2DnoT6" )
												  };

const FctCollectionRx	fctCollRx_ECM_T6		= { /*generateSFF	=*/generateECM,
													/*ECM_Decode	=*/DecodeECM_T6,
													/*name			=*/CDS( "ECM_T6" )
												  };

const FctCollectionRx	fctCollRx_ECM_JPEG		= { /*generateSFF	=*/generateECM,
													/*ECM_Decode	=*/EnqJPEG,
													/*name			=*/CDS( "ECM_JPEG" )
												  };

const FctCollectionRx	fctCollRx_noECM_1D		= { /*generateSFF	=*/generate1D,
													/*ECM_Decode	=*/NULL,
													/*name			=*/CDS( "noECM_1D" )
												  };

const FctCollectionRx	fctCollRx_noECM_2DnoT6	= { /*generateSFF	=*/generate2D,
													/*ECM_Decode	=*/NULL,
													/*name			=*/CDS( "noECM_2DnoT6" )
												  };


static void AddFillBits( T3x *tp, int EOLsize );



/*=====================================================================*\
\*=====================================================================*/
void RXEncodeFlush	( T3x *tp )
{   
    CSFF *tcsff = tp->pCsff;
	if( tcsff->HUFBitPos )
		tp->LineBuff[ tp->HUFbuffPos++ ] = REVBYTE[ tcsff->HUFactByte & 0x0ff ];
}
/*=====================================================================*\
	1-dimensionale Codierung
\*=====================================================================*/
void RXencodeRun	( T3x *tp, int color, int len )
{
	const HUFCODES *ht;
	int  ind;

	//infomsg( "%d %d ", color, len );
	//infomsg( "%d\n", len );

/*---------------------------------------------------------------------*/
	if( len < 0 || len > MAX_LINE_LEN  )
	{
		infomsg( "Falsche Länge in RxEncodeRun <%d> in Zeile %d ========\n",
			len, tp->actLine ); 
		return;
	}
	ht = color ? whiteTable : blackTable;
	if( len >= 64 )
	{ ind = ( len >> 6 ) + 63;
    
	RXEnqCode( tp, ht[ind].nbits, ht[ind].bits );
	len &= 0x3f;
	}
	RXEnqCode( tp, ht[len].nbits, ht[len].bits );
}
/*=====================================================================*\
Enqueue von code -> LINEBUFF
\*=====================================================================*/
void	RXEnqCode ( T3x *tp, int nBits, unsigned int code )
{
	int	bits;
    CSFF *tcsff = tp->pCsff;
#if 0
	//PrintToken( nBits, code );
#endif
	while( nBits )
	{
		bits = 8 - ( tcsff->HUFBitPos );
		tcsff->HUFactByte |= ( code >> ( 16 - bits ) );
		if( bits > nBits ) bits = nBits;
		nBits  -= bits;
		tcsff->HUFBitPos += bits;

		if( tcsff->HUFBitPos > 7 )
		{ 

			if( tp->HUFbuffPos >= tp->maxBytesPerLine )
			{ 
				infomsg( "Zeile > 13.1 sek [%d:%d] %d\n",
					tp->maxBytesPerLine, tp->HUFbuffPos, tp->LineBuffPtr - tp->LineBuff );
				tp->RXfinish = 1;
		//		SFFpageHeader( tp, 1 );
				tcsff->HUFactByte = tcsff->HUFBitPos = 0;
				DCN_EnterState_Unspecified( tp );
			//	DCN0_Abbau( tp, ErrNoRemoteFax );
				return;
			}

			//infomsg( "%02x ", tcsff->HUFactByte & 0x0ff );

			*tp->LineBuffPtr++ = REVBYTE[ tcsff->HUFactByte & 0x0ff ];	// ABCD

			tcsff->HUFactByte = tcsff->HUFBitPos = 0;
			tp->HUFbuffPos++;
		}
		code = ( code << bits ) & 0x0ffff;
	}
}


static void AddFillBits( T3x *tp, int EOLsize )
{
	int	fB, fillBits;

	fB = tp->minBitsPerLine - ( tp->pCsff->LineBits + EOLsize );

	//infomsg( "EnqEOL no error minBitsPerLine %d, LineBits %d\n", tp->minBitsPerLine, tp->pCsff->LineBits );

	while( fB > 0 )
	{ fillBits = fB > 16 ? 16 : fB;
	  fB -= fillBits;
	  //infomsg( "fillBits %d ", fillBits );
	  //infomsg( "fb " );
	  tp->EnqCode( tp, fillBits, 0x0000 );
	}
}



void EnqEOLCore_T6( T3x *tp )
{
	const int EOLSize	= 0;
	AddFillBits( tp, EOLSize );
}

void EnqEOLCore_2DnoT6( T3x *tp )
{
	const int EOLSize	= EOLLEN2D;
	CSFF * tf	= tp->pCsff;

	AddFillBits( tp, EOLSize );

	if ( tf->count2D == tf->kMax2D )
	{
		tf->count2D = 0;
		tp->EnqCode( tp, EOLLEN2D, EOL1 );	/* Marker 1Dim */
	}
	else tp->EnqCode( tp, EOLLEN2D, EOL0 );	/* Marker 2Dim */
	{
		tf->count2D++;
	}
}

void EnqEOLCore_1D( T3x *tp )
{
	const int EOLSize	= EOLLEN;
	AddFillBits( tp, EOLSize );
	tp->EnqCode( tp, EOLLEN, EOL0 );	// Peter

}


void EnqEOL( T3x *tp )
{
	tp->fctCollTx->EnqEOLCore( tp );

	SFFdecodeBufInit( tp->pCsff );
	tp->pCsff->LineBits = 0;
}


/*=====================================================================*\
\*=====================================================================*/
void EnqEOL_orig( T3x *tp )
{
//	if( !NCPDactT6( tp->bKanal ) && !NCPDactJBIG( tp->bKanal ) ) 

	if( !tp->actualCaps.T6 )
	{
		int	fB, fillBits,  EOLsize;
	
		//infomsg( "eol " );

		//EOLsize = /* NCPDact2D( tp->bKanal ) ? EOLLEN2D : */ EOLLEN;
		EOLsize = tp->actualCaps._2D ? EOLLEN2D : EOLLEN;
		fB = tp->minBitsPerLine - ( tp->pCsff->LineBits + EOLsize );

		//infomsg( "EnqEOL no error minBitsPerLine %d, LineBits %d\n", tp->minBitsPerLine, tp->pCsff->LineBits );

		while( fB > 0 )
		{ fillBits = fB > 16 ? 16 : fB;
		  fB -= fillBits;
		  infomsg( "fillBits %d\n", fillBits );
		  tp->EnqCode( tp, fillBits, 0x0000 );
		}
		//if( NCPDact2D( tp->bKanal ) )
		if(	tp->actualCaps._2D )
		{
			CSFF * tf	= tp->pCsff;
			if ( tf->count2D == tf->kMax2D )
			{
				tf->count2D = 0;
				tp->EnqCode( tp, EOLLEN2D, EOL1 );	/* Marker 1Dim */
				//infomsg( "1 " );
			}
			else 
			{
				tp->EnqCode( tp, EOLLEN2D, EOL0 );	/* Marker 2Dim */
				//infomsg( "2 " );
	
			}
			tf->count2D++;
			//infomsg( "count2D %d\n", tf->count2D );
		}
		else
		{
//			tp->EnqCode( tp, EOLLEN, EOL0 );	// orig: auskommentiert
			//infomsg( "EOL0" );
			tp->EnqCode( tp, EOLLEN, EOL0 );	// Peter
		}
	}
	else
	{

		int	fB, fillBits,  EOLsize;
	
		//infomsg( "EnqEOL\n" );

		//EOLsize = /* NCPDact2D( tp->bKanal ) ? EOLLEN2D : */ EOLLEN;
		EOLsize = 0;
		fB = tp->minBitsPerLine - ( tp->pCsff->LineBits + EOLsize );
 
		//infomsg( "EnqEOL no error minBitsPerLine %d, LineBits %d\n", tp->minBitsPerLine, tp->pCsff->LineBits );

		while( fB > 0 )
		{ fillBits = fB > 16 ? 16 : fB;
		  fB -= fillBits;
		  infomsg( "fillBits %d\n", fillBits );
		  tp->EnqCode( tp, fillBits, 0x0000 );
		}
	}

	SFFdecodeBufInit( tp->pCsff );
	tp->pCsff->LineBits = 0;
}

void EnqEOLAtStartOfPage( T3x *tp )
{
//	if( !NCPDactT6( tp->bKanal ) && !NCPDactJBIG( tp->bKanal ) ) 

	if( !tp->actualCaps.T6 )
	{
		//infomsg( "EOL at new page 0\n" );

		if(	tp->actualCaps._2D )
		{
			CSFF * tf	= tp->pCsff;
			if ( tf->count2D == tf->kMax2D )
			{
				tf->count2D = 0;
				tp->EnqCode( tp, EOLLEN2D, EOL1 );	/* Marker 1Dim */

			}
			else
			{
				tp->EnqCode( tp, EOLLEN2D, EOL0 );	/* Marker 2Dim */
			}
			tf->count2D++;
		}
		else
		{
			tp->EnqCode( tp, EOLLEN, EOL0 );	// Peter
		}
		//infomsg( "EOL at new page 1\n" );

	}
}

/*=====================================================================*\
\*=====================================================================*/
void	EnqRTC_1D( T3x *tp )
{
	const int numEOL	= 6;
	int i;
	
	//infomsg( "EnqRTC_1D()\n" );

	for( i = 0; i < numEOL; i++ )
	{
		//infomsg( "RTC EOL0\n" );

	  tp->EnqCode( tp, EOLLEN, EOL0 );
	}
}

/*=====================================================================*\
\*=====================================================================*/
void EnqRTC_2DnoT6	( T3x *tp )
{
	CSFF * tf	= tp->pCsff;

	//msgNoArg( "EnqRTC_2DnoT6" );
	
	if( tf->a0 )
	{
		int len = MAX_LINE_LEN - tf->a0;

		infomsg( "RTC-_2D A0 %d + %d\n", tf->a0, len );

		tf->whiteRunLen = 0;
		if( len > 0 ) 
		{
			mmh( tp, 0, len );
		}
		EnqEOL( tp );
	}

	mmh( tp, 0, 1728 ); EnqEOL( tp );
	mmh( tp, 0, 1728 ); tf->count2D = tf->kMax2D;  EnqEOL( tp );
	tp->EnqCode( tp, EOLLEN2D, EOL1 );
	tp->EnqCode( tp, EOLLEN2D, EOL1 );
	tp->EnqCode( tp, EOLLEN2D, EOL1 );
	tp->EnqCode( tp, EOLLEN2D, EOL1 );
	tp->EnqCode( tp, EOLLEN2D, EOL1 );
	tp->EnqCode( tp, EOLLEN2D, EOL1 );
}


void EnqRTC_T6( T3x *tp )
{
	CSFF * tf	= tp->pCsff;

	//infomsg( "EnqRTC_T6()\n" );

	if( tf->a0 )
	{
		int len = MAX_LINE_LEN - tf->a0;

		infomsg( "RTC-T6 A0 %d + %d\n", tf->a0, len );

		tf->whiteRunLen = 0;
		if( len > 0 ) 
		{
			mmh( tp, 0, len );
		}
	}
	mmh( tp, 0, 1728 );
	mmh( tp, 0, 1728 );
	tp->EnqCode( tp, EOLLEN, EOL0 );
	tp->EnqCode( tp, EOLLEN, EOL0 );
}

#if 0
/*=====================================================================*\
\*=====================================================================*/
static void	EnqRTC_orig	( T3x *tp )
{
	if( fileFormat( tp->bKanal ) == JPEG_FORMAT ) return;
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
			CA_PRINTF( "RTC-_2D A0 %d + %d\n", tf->a0, len );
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
void		ECMsaveByte	( T3x *tp, int actByte ) // Peter: anscheinend nur für JPEG
{

	tp->HUFbuff[ tp->HUFbuffPos++ ] = ( unsigned char ) actByte;
	if( tp->HUFbuffPos >= 256 )
	{
		tp->HUFbuffPos = 0;
		memcpy( tp->ecmdata[ e->ECMframe ].data, tp->HUFbuff, 256 );

		tp->ecmdata[ e->ECMframe ].dataLen = 256;
		tp->ecmdata[ e->ECMframe ].valid = 1;
		if( e->ECMframe < 255 )
		{ e->ECMframe++;
#ifdef FDEBUG
		{ char s[100]; sprintf( s, "ECMframe %3d\n", e->ECMframe ); debug_KS( tp->bKanal, s );
		}
#endif
		}
		else tp->ECMfull = 1;
	}
}
/*=====================================================================*\
\*=====================================================================*/
void ECMresetdata	( T3x *tp, CSFF *pr, int TX )
{
	tp->ECM_CRCerror = e->ECMframe     = 0;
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
static	void	checkQueue	( T3x *tp )
{
	if( tp->phase 
	 && tp->phase < 5 
	 && !tp->RTCgesendet
	 && !tp->useV34 /* akokokokok*/
	 && txDataFILL( tp->bKanal ) < 150 )
	{
		NCPD_FILLFRAMES( tp->bKanal )++; debug_S( "====== FILL ======" );
		TxECM_EnqFlags( tp, 550 - txDataFILL( tp->bKanal ));
	}
}
#endif

#if 0
/*=====================================================================*\
\*=====================================================================*/
void ECMsendData	( T3x *tp )
{
	unsigned char *p;
	int		 crc, len, num, ff;
#ifdef FDEBUG
char *s1 = "", *s2 = "";
#endif

	if( txDataFree( tp->bKanal ) < 400 ) return;
	if( e->ECMframe < tp->HUFframeECM || !tp->ecmdata[ tp->HUFframeECM ].valid ) 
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
	{ TxECM_EnqFlags( tp, 350 - ff ); 
#ifdef FDEBUG
	  s1 = "--- F1 ---";
#endif
	}

	e->PPSframes++;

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
	  TxECM_EnqFlags( tp, 550 - ff );
	} else TxECM_EnqFlags( tp, 1 );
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
int	ECMsendRCP	( T3x *tp )
{
	int i, crc;

	if( tp->HUFbuffPos && !tp->ECMfull )
	{
		memset( tp->ecmdata[ e->ECMframe ].data, 0x00, 256 );
		memcpy( tp->ecmdata[ e->ECMframe ].data, tp->HUFbuff, tp->HUFbuffPos );
		tp->ecmdata[ e->ECMframe ].dataLen = tp->HUFbuffPos; /* 256 */
		tp->ecmdata[ e->ECMframe ].valid = 1;
#ifdef FDEBUG
		{ char  s[100]; sprintf( s, "ECMframe %3d-%3d apppp\n", e->ECMframe, tp->HUFbuffPos ); debug_S( s );
		}
#endif
		tp->HUFbuffPos = 0;
		if( e->ECMframe < 255 ) e->ECMframe++;
		ECMsendData( tp );
	}

	if( e->ECMframe > tp->HUFframeECM ) 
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
	  TxECM_EnqFlags( tp, 1 );
	}
	TxECM_EnqFlags( tp, 10 );
	return 0;
}
#endif


/*=====================================================================*\
	Enqueue von code -> TXqueue
\*=====================================================================*/
//void	EnqCodeNoECM( T3x *tp, CSFF *tf, int nBits, unsigned code )	// orig
void	EnqCodeNoECM( T3x *tp, int nBits, unsigned code )	
{
	int	bits;
	CSFF *	tf			= tp->pCsff;

	//infomsg( "\n\t\t\tEnqCodeNoECM(): nBits %d, code 0x%04x tf->HUFBitPos %d \n", nBits, code, tf->HUFBitPos );

	/*---------------------------------------------------------------------*/
	while( nBits )
	{ 
		bits = 8 - tf->HUFBitPos;
		tf->HUFactByte |= ( code >> ( 16 - bits ) );
		if( bits > nBits ) bits = nBits;
		nBits  -= bits;
		tf->HUFBitPos += bits;
		tf->LineBits  += bits;

		if( tf->HUFBitPos > 7 )
		{
			TXDataENQU1( tp, tf->HUFactByte & 0x0ff );
			tf->HUFactByte = tf->HUFBitPos = 0;
		}
		code <<= bits;
	}
}




#if 1
/*=====================================================================*\
	Enqueue von code -> TXqueue
\*=====================================================================*/
void	EnqCodeECM_orig  ( T3x *tp, int nBits, unsigned code )
{
	int	bits, HUFactByte, HUFBitPos;
	CSFF *	tf	= tp->pCsff;
   	SRxECM *		e	= tp->pRxECM;


	HUFactByte = tf->HUFactByte;
	HUFBitPos  = tf->HUFBitPos;
	/*---------------------------------------------------------------------*/
	while( nBits )
	{ 
		bits = 8 - HUFBitPos;
		HUFactByte |= ( code >> ( 16 - bits ) );
		if( bits > nBits ) bits = nBits;
		nBits     -= bits;
		HUFBitPos += bits;
		tf->LineBits  += bits;

		if( HUFBitPos > 7 )
		{	
			tf->HUFbuff[ tp->HUFbuffPos++ ] = (unsigned char ) HUFactByte;
			if( tp->HUFbuffPos >= 256 )
			{ 
				tp->HUFbuffPos = 0;
				memcpy( tp->ecmdata[ e->ECMframe ].data, tf->HUFbuff, 256 );

				tp->ecmdata[ e->ECMframe ].dataLen = 256;
				tp->ecmdata[ e->ECMframe ].valid = 1;
				if( e->ECMframe < 255 )
				{ 
					e->ECMframe++;
					infomsg( "EnqCodeECM_orig no error: new ECMframe %d\n", e->ECMframe ); 
				}
				else
				{
					tf->ECMfull = 1;
					infomsg( "EnqCodeECM_orig no error: ECM full\n" ); 

				}
			}

			HUFactByte = HUFBitPos = 0;
		}
		code <<= bits;
	}
	tf->HUFactByte = HUFactByte;
	tf->HUFBitPos  = HUFBitPos;
}
#endif




static void EnqWhite_2DorT6( T3x *tp )
{
	infomsg( "EnqWhite_2DorT6()\n" );
	mmh( tp, 0, 1728 );		// orig
	EnqEOL ( tp );			// Peter
}


static void EnqWhite_1D( T3x *tp )
{
	infomsg( "EnqWhite()\n" );
	tp->EnqCode( tp, W1728len, W1728 );
	tp->EnqCode( tp, W0len,	  W0 );
	EnqEOL ( tp );			// Peter
}


void EnqWhite( T3x * tp )
{
	infomsg( "EnqWhite\n" );
	tp->fctCollTx->EnqWhite( tp );
}


/*=====================================================================*\
	White Run fr eine Zeile versenden und EOL anh„ngen
\*=====================================================================*/
//void EnqWhite_orig_nicht_loeschen_JBIG( T3x *tp )
void EnqWhite_orig( T3x *tp )
{
	
		infomsg( "EnqWhite()\n" );

#ifdef JBIG_T85
	if ( NCPDactJBIG( tp->bKanal ) ) sff2jbig(tp, tf, 0, 1728);
	else
#endif
	{
		//if( NCPDactT6( tp->bKanal ) || NCPDact2D( tp->bKanal ))	// orig
		if( tp->actualCaps._2D || tp->actualCaps.T6 )									// Peter
		{
			infomsg( "EnqWhite() no error mmh( tp, 0, 1728 )\n" );
			mmh( tp, 0, 1728 );	// orig
		
		}
		else
		{ 
			infomsg( "EnqWhite() no error tp->EnqCode( tp, W1728len, W1728 )\n" );
			tp->EnqCode( tp, W1728len, W1728 );
			tp->EnqCode( tp, W0len,	  W0 );
		}
		EnqEOL ( tp );			// Peter
	}
}
/*=====================================================================*\
	1-dimensionale Codierung
\*=====================================================================*/
void encode1D ( T3x *tp, int color, int len )
{
	const HUFCODES *ht;
	int  ind;

//infomsg( "1D " );

	//infomsg( "encode1D(): color %d len %4d\n", color, len );

/*---------------------------------------------------------------------*/
	if( len < 0 || len > MAX_LINE_LEN  )
	{
		char s[100];
		sprintf( s, "Falsche Länge in encode1D <%d> =========================", len ); infomsg( s );
		return;
	}
/*---------------------------------------------------------------------*/
	ht = color ? blackTable : whiteTable;
	if( len >= 64 )
	{ ind = ( len >> 6 ) + 63;

		//infomsg( "encode1D(): ind %d\n", ind );
	
	  tp->EnqCode( tp, ht[ind].nbits, ht[ind].bits );		// Peter: EnqCodeNoECM()
	  len &= 0x3f;
	}
	//infomsg( "encode1D(): len %d\n", len );
	tp->EnqCode( tp, ht[len].nbits, ht[len].bits );			// Peter: EnqCodeNoECM()



}


/*=====================================================================*\
	2-dimensionale Codierung
\*=====================================================================*/
static void mmh_core ( T3x *tp, int color, int len )
{
	CSFF *	tf	= tp->pCsff;

//infomsg( "Ü" );

	if( !tf->pNRL )
	{
		infomsg( "mmh_core() error: null pointer \n" );
		return;
	}

	*(tf->pNRL) = len;
	tf->pNRL++;

	if( tf->a0 < 0 || tf->a0 + len > MAX_LINE_LEN)
	{
//infomsg( "mmhCore A0 %d len %d\n", tf->a0, len );
		mmhInit( tp );
		return;
	}

/*---------- 2nd 1-dim. Code for Horizontal Mode ---------------------*/
	if (tf->wait == WAIT_HORZ) {
		tf->wait = NO_WAIT;
//infomsg( "2nd 1-dim a0 (%d) + len (%d) ", tf->a0, len );
		tf->a0 += len;
//infomsg( "= a0 (%d)\n", tf->a0 );

		encode1D(tp, color, len);
	}

 /*---------- 1st Reference Line --------------------------------------*/
	else if (tf->count2D == 1) {
//infomsg( "1st ref line a0 (%d) + len (%d) ", tf->a0, len );
		tf->a0 += len;
//infomsg( "= a0 (%d)\n", tf->a0 );


		//infomsg( "1st Reference Line\n" );


		encode1D(tp, color, len);
	}

//else if( ( tf->count2D == -1 ) && tp->actualCaps.T6 )
//{
//		tf->a0 += len;
////infomsg( "= a0 (%d)\n", tf->a0 );
//
//		infomsg( "T6, first line\n" );
//
//		encode1D(tp, color, len);
//	
//}

	else 
	{
		int dif, a0tmp, b1tmp, nPassModes=0;

		//infomsg( "2D_%d ", len );
		//infomsg( "2D " );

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
				tp->EnqCode( tp, d2Table[0].nbits, d2Table[0].bits );
			tf->a0 = a0tmp;
			tf->b1 = b1tmp;
/*		}	*/

 /*---------- HORIZONTAL Mode -----------------------------------------*/
		dif = tf->a1 - tf->b1;
		tf->b1 = b1tmp;
		if ((dif < -3) || (dif > 3)) {
			tp->EnqCode( tp, d2Table[1].nbits, d2Table[1].bits );
			encode1D(tp, color, tf->a1 - tf->a0);
//infomsg( "hor e1D a color %d len %d\n", color, tf->a1 - tf->a0 );
			tf->a0 = tf->a1;
			if (tf->a0 < MAX_LINE_LEN) 
			{
				tf->wait = WAIT_HORZ;
			}
			else 
			{
	
//infomsg( "hor e1D b color %d len 0\n", color^1 );
				encode1D(tp, color^1, 0);
			}
		}

 /*---------- VERTICAL Mode -------------------------------------------*/
		else {
			tp->EnqCode( tp, d2Table[5+dif].nbits, d2Table[5+dif].bits );
//infomsg( "ver 2D a0 %d a1 %d\n", tf->a0, tf->a1 );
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
	_2D-Encodierung auf
\*=====================================================================*/
void mmh( T3x *tp, int color, int len )
{
	CSFF *	tf	= tp->pCsff;

	//infomsg( "mmh " );

	if (color == WHITE) {
		tf->whiteRunLen += len;
		if ( tf->a0 + tf->whiteRunLen >= MAX_LINE_LEN ) {
			mmh_core(tp, WHITE, tf->whiteRunLen);
			tf->whiteRunLen = 0;
		}
	} else {
		if (len) {
			mmh_core(tp, WHITE, tf->whiteRunLen);
			mmh_core(tp, BLACK, len);
			tf->whiteRunLen = 0;
		}
	}
}

/*=====================================================================*\
	Aufruf Seitenanfang
\*=====================================================================*/

void mmhInit( T3x *tp )
{
	tp->fctCollTx->MmhInit( tp );
}


static void mmhInit_1D_DoNothing( T3x *tp )
{
	// does nothing
}

/*=====================================================================*\
	Aufruf Seitenanfang
\*=====================================================================*/
static void mmhInit_T6( T3x *tp )
{
	CSFF *	tf	= tp->pCsff;
	tf->kMax2D  = -1;
	tf->count2D = -1;
	mmhInit_Core( tp );

}

/*=====================================================================*\
	Aufruf Seitenanfang
\*=====================================================================*/
static void mmhInit_2DnoT6( T3x *tp )
{
	CSFF *	tf	= tp->pCsff;
	tf->kMax2D  = 4;
	tf->count2D = tf->kMax2D;
	mmhInit_Core( tp );
}



static void mmhInit_Core ( T3x *tp )
{
	CSFF *			tf	= tp->pCsff;
	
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




void mmhInit_orig( T3x *tp )
{

	CSFF *	tf	= tp->pCsff;
	SActualCaps	*	a	= &tp->actualCaps;
	
	infomsg( "mmhInit no error\n" );
	//if (NCPDactT6( tp->bKanal )) {
	if( a->T6 )
	{
		msgNoArg("MMH T6 Init Encoder !!!!!");
		tf->kMax2D  = -1;
		tf->count2D = -1;
	}
	else {
		msgNoArg("MMH _2D Init Encoder !!!!!");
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


/*=====================================================================*\
 * bb   Facsimile coded data (FCD)
\*=====================================================================*/
static	void ECMinvalidate	( T3x *tp, int FrameNo, unsigned char *bb, int len )
{

#if ECM_DEBUG
    SRxECM * e	= tp->pRxECM;
    infomsg("[T30_ECM] inVALID[%d] FRAMES %d %d\n", FrameNo, e->PPSframes, len  );
#else
#endif

	if( tp->ecmdata[FrameNo].valid != 1 )
	{

#if ECM_DEBUG
        if( len <= 0 || len > 256 )
		{
			infomsg( "[T30_ECM] falsche Länge! \n" );
		}
#endif
	  if( len > 0 && len <= 256 )
        {
            memcpy( tp->ecmdata[FrameNo].data, bb, len );
            tp->ecmdata[FrameNo].dataLen = len;
        } 
        else
            tp->ecmdata[FrameNo].dataLen = len;
	  tp->ecmdata[FrameNo].valid   = -1;
	}
}

/*=====================================================================*\
 * bb   Facsimile coded data (FCD)
\*=====================================================================*/
static	void ECMvalidate	( T3x *tp, int FrameNo, unsigned char *bb, int len )
{
   	SRxECM * e	= tp->pRxECM;

    if( len <= 0 || len > 256 )     //|| (tp->count == 0)) // simulate error testing
    { //tp->ECM_CRCerror = 1;
#if ECM_DEBUG
        infomsg("[T30_ECM] NOT VALID[%d/%d] %d\n", FrameNo, e->PPSframes, len  );
#endif

        infomsg( "ECMvalidate  ECMinvalidate error\n" );
		ECMinvalidate( tp, FrameNo, bb, len );
        return;
    }

	memcpy( tp->ecmdata[FrameNo].data, bb, len );
	tp->ecmdata[FrameNo].dataLen = len;
	tp->ecmdata[FrameNo].valid   = 1;
	e->PPSframes++;

#if ECM_DEBUG
    infomsg("[T30_ECM] VALID[%d/%d] %d \n", FrameNo, e->PPSframes, len  );
#endif
}

/*=====================================================================*\
\*=====================================================================*/
void generateECM (T3x *tp, int maske, int val )
{
	int bit, ECMflag, ECMbyte, ECMrun1, ECMnumBits;
    CSFF *	tcsff	= tp->pCsff;
	SRxECM *		e		= tp->pRxECM;
#if TEST_RX_ECM
	static int cnt	= 0;
#endif/*--- #if TEST_RX_ECM ---*/
	
	if( tp->RXfinish ) return;
    ECMbyte = tcsff->ECMbyte;
    ECMrun1 = tcsff->ECMrun1;
    ECMflag = tcsff->ECMflag;
    ECMnumBits = tcsff->ECMnumBits;
	do  { 
		bit = val & maske ? 1 : 0;
		maske >>= 1;

		/*- Flags checken !! --------------------------------------------------*/
		ECMflag = (( ECMflag << 1 ) | bit ) & 0x0ff;

		if( ECMflag == FLAG )
		{
			if( !tcsff->ECMsync )	// Peter: If not yet synchronized, this sets  ECMnBytes to 0 after finding 
			{						// the first flag of a frame
				tcsff->ECMsync    = 1;
				tcsff->ECMnBytes  = 0;
			}

			if( tcsff->ECMnBytes )
			{
				unsigned char cmd	= REVBYTE[ tcsff->ECMauxBuff[2] & 0x0ff ];
				switch( cmd )
						{
							case FCD :
								{
									const int		FrameNo	= (int)tcsff->ECMauxBuff[3];
									unsigned char *	pFIF	= tcsff->ECMauxBuff + 4;
									const int		len		= tcsff->ECMnBytes - 6;
#if TEST_RX_ECM
									static int	cnt				= -1;
									const int	log2Period		= 3;
									int			bMarkInvalid	= 0;
									cnt++;
									bMarkInvalid	= !( cnt & ( ( 1 << log2Period ) - 1 ) );

									if( tcsff->ECMnBytes < 7 || tcsff->ECMnBytes > 262 || 
										CRCcompareREV( tcsff->ECMcrc, tcsff->ECMauxBuff + tcsff->ECMnBytes - 2 )  
										|| bMarkInvalid )
#else
									if( tcsff->ECMnBytes < 7 || tcsff->ECMnBytes > 262 || 
										CRCcompareREV( tcsff->ECMcrc, tcsff->ECMauxBuff + tcsff->ECMnBytes - 2 ) )
#endif

									{ 
										//infomsg( "generateECM ECMinvalidate error cnt %d tcsff->ECMnBytes %d\n", cnt, tcsff->ECMnBytes );
										ECMinvalidate( tp, FrameNo, pFIF, len );
									}
									else
									{
										//ECMvalidate( tp,tcsff->ECMauxBuff[3] & 0x0ff, tcsff->ECMauxBuff + 4, tcsff->ECMnBytes - 6 );
										ECMvalidate( tp, FrameNo, pFIF, len );
									}
									e->nConsecRCP = 0;
								}
								break;
							case RCP:
								e->nConsecRCP++;
								//infomsg( "RCP, e->nConsecRCP %d\n", e->nConsecRCP );
								if( e->nConsecRCP > 2 )
								{ 
									tp->RXfinish = 1;
			#if ECM_DEBUG
									infomsg( "[T30_ECM] RCP FINISH \n");
			#endif
								}
								break;
							default :

			#if ECM_DEBUG
								infomsg("[T30_ECM] WRONG CMD 0x%08x\n", cmd );
			#endif
								break;
						}		
			}
			
			tcsff->ECMcrc 		= 0xffff;
			tcsff->ECMnBytes	= ECMnumBits = ECMbyte = ECMrun1 	 = 0;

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
		{ 
			ECMbyte |= 0x01;
			ECMrun1++;
		}
		else ECMrun1 = 0;

		/*--- Hier sammeln wir 8 ungestafte Bits ------------------------------*/
		if( ++ECMnumBits  == 8 )
		{
#if TEST_RX_ECM
			cnt++;
#endif/*--- #if TEST_RX_ECM ---*/
			if( tcsff->ECMnBytes < 264 ) tcsff->ECMauxBuff[ tcsff->ECMnBytes++ ] = REVBYTE[ ECMbyte ];
			if( tcsff->ECMnBytes > 2   ) CRCupdate( REVBYTE[ tcsff->ECMauxBuff[ tcsff->ECMnBytes - 3 ]], &tcsff->ECMcrc );
			ECMnumBits = ECMbyte = 0;
		}
	} while( maske );
    tcsff->ECMflag    = ECMflag;
    tcsff->ECMbyte    = ECMbyte;
    tcsff->ECMrun1    = ECMrun1;
    tcsff->ECMnumBits = ECMnumBits;
}

/*=====================================================================*\
 * check the sum of valid frames which are not yet generated
\*=====================================================================*/
int	ECMnumDataGen	( T3x *tp)
{
	int i, num;

	for( num = 0, i = tp->pRxECM->ECMframe; i  < 256; i++  )
	{ /* if( !(tp->ecmdata[i].valid)   ) return num; */
	  if( tp->ecmdata[i].valid == 1 ) num++;
	  else return num;
	}
	return num;
}
/*=====================================================================*\
 * check the sum of valid frames for retransmission
\*=====================================================================*/
int	ECMnumData	( T3x *tp)
{
	int i;

    if (tp->pRxECM->PPSframes > 256)
        tp->pRxECM->PPSframes = 256;        // fix für PPR-Frames 
	for( i = 0; i  < tp->pRxECM->PPSframes; i++  )
	{ 
		if( !(tp->ecmdata[i].valid)   )
			return i;
	}
	return i;
}
/*=====================================================================*\
  \*=====================================================================*/
void ECMresetdata	(T3x *tp)
{
    int i;
	SRxECM * e	= tp->pRxECM;
    infomsg( "[T30_ECM] RESET ECM DATA\n" );
    e->ECMframe     = 0;
    if( e->PPScmd == MPS ) { 
        if( !tp->SFFHeaderWritten ) 
			SFFpageHeader( tp, 0 );     // Document + PageHeader
    }

	if( !e->numConseqAnsweredPPRs ) { // do not reset the ecm buffer after receiving PPR
        e->PPSframes = 0;
        for( i = 0; i < 256; i++ )
            tp->ecmdata[i].valid = tp->ecmdata[i].dataLen = 0;
    }
}
/*=====================================================================*\
  \*=====================================================================*/
void ECMvalidateErrData	( T3x *tp  )
{
    int i;
    for( i = 0; i  < 256; i++  )
        if( tp->ecmdata[i].valid == -1 )
        { tp->ecmdata[i].dataLen = 0;
            tp->ecmdata[i].valid   = 1;
        }
}
/*=====================================================================*\
 * Generate (decode) the ECM data
 \*=====================================================================*/
int	ECMgenData	(T3x *tp  )
{
    ECMDATA *ed;
   	SRxECM * e	= tp->pRxECM;

    if( e->ECMframe >= 256 ) return 0;
#if ECM_DEBUG
    infomsg("[T30_ECM] ECMgenData %d ",e->ECMframe);
#endif
    ed = &(tp->ecmdata[ e->ECMframe  ]);
    if( ed->valid != 1 ) 
	{
		return 0;
	}
		
#if 0
    /*- JPEG - Bits drehen !! ---------------------------------------------*/
    if( NCPDactJPEG( tp->bKanal ) )
        SQDataENQU( tp, ed->data, ed->dataLen );
    else
#endif

	//if( a->JPEG && a->JPEGFullColorMode )
	//{
	//	//SQDataENQU( tp, ed->data, ed->dataLen );
	//	SFF_ENQUEUE( tp, ed->data, ed->dataLen );	// direct enqueueing for JPEG
	//}
	//else
	//{
	//	generateSFFbuff( tp, ed->data, ed->dataLen );
	//}

	generateSFFbuffOrJPEG( tp, ed->data, ed->dataLen ); 

    if( tp->cumErrs > 1000 ) 
	{
		tp->pRxECM->ecmDec	= 0;
		msgNoArg_( "ECMgenData() error tp->cumErrs > 1000\n" );
		DCN_EnterState_Unspecified( tp );	// todo co testen
	}

    e->ECMframe++ ;
    return 1;
}

#if 0
static void PrintToken( int nBits, unsigned int code )
{
	int i	= nBits;

	infomsg( "_" );

	for( i = 0; i < nBits; i++ )
	{
		infomsg( "%d", ( code >> ( 16 - i - 1 ) ) & 1 );
	}
	infomsg( " " );
}
#endif
