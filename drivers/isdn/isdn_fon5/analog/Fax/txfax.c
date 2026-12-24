/*=====================================================================*\
\*=====================================================================*/
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "faxcapi.h"
#include "faxcapi.h"
#include "t30.h"
#include "hdlc.h"
#include "modkerne.h"
#include "fdebug.h"

/*---------------------------------------------------------------------*/
/*----- PROTOTYPES ----------------------------------------------------*/
/*---------------------------------------------------------------------*/
static	void	setRTC	      ( T30PARAMS *tp, CSFF *tf );

/*=====================================================================*\
\*=====================================================================*/
static void	txJPEGinit     ( T30PARAMS *tp, int msg )
{
	TXSFF *tx = &tp->txsff;
	if( !tx->nextPhase )tx->phase  = 0;
}
/*=====================================================================*\
\*=====================================================================*/
static	int	txJPEG	( T30PARAMS *tp, CSFF *tf )
{
	int cmd = E1_TxDatenGetByte(tp);
	TXSFF	  *tx = &tp->txsff;

	if( tx->phase == 2 ) /* Start von einer neuen Seite > 1 */
	{
		debug_S( "Neue Seite !!!!" );
		tx->phase  = 0;
		tp->LASTDOC = 1;
		ECMsaveByte( tp, 0x0ff );
		ECMsaveByte( tp, REVBYTE[ 0x0d8 ] );
	}


	if( cmd >= 0 )
		switch( tx->phase )
		{
		  case 0 :
			  if( cmd == 0x0ff ) tx->phase  = 1; /* CMD ?? nix ausgeben !*/
			  else ECMsaveByte( tp, REVBYTE[ cmd & 0x0ff ] );
			  break;
		  case 1 : /* CMD Phase nach 0xff*/
			  if( cmd == 0x0ff ) ECMsaveByte( tp, 0x0ff ); /* Füllbyte */
			  else if( cmd == 0x0d8 ) /* Neue Seite */
			  {
				  tp->LASTDOC = 0;
				  tx->phase   = 2;
				  tx->nextPhase = 1;
				  debug_S( "neue Seite != 1 -----------------------" );
				  return 0;
			  }
			  else if( cmd == 0x0d9 ) /* Ende der Seite */
			  {
				  ECMsaveByte( tp, 0x0ff );
				  ECMsaveByte( tp, REVBYTE[ cmd & 0x0ff ] );
				  tx->phase   = 3;
				  debug_S( "SeitenEnde -----------------------" );
				  break;
			  }
			  else
			  {
				  ECMsaveByte( tp, 0x0ff );
				  ECMsaveByte( tp, REVBYTE[ cmd & 0x0ff ] );
				  tx->phase  = 0;
			  }
			  break;
		  case 3 : /* Skip bytes nach Seitenende */
			  if( cmd == 0x0ff ) tx->phase  = 1;
			  break;
		}
	return( 1 );
}
/*=====================================================================*\
\*=====================================================================*/
void	txFaxRTC	( T30PARAMS *tp )
{
#ifdef JBIG_T85
	if ( NCPDactJBIG( tp->bKanal ) ) tp->codeRun = sff2jbig;
	else
#endif
	if( NCPDact2D( tp->bKanal ) || NCPDactT6( tp->bKanal )) tp->codeRun = mmh;
	else tp->codeRun = encode1D;

	if( NCPDactECM( tp->bKanal )) tp->EnqCode = EnqCodeECM;
	else						  tp->EnqCode = EnqCodeNoECM;

	switch( FileFormat( tp->bKanal ) )
	{ default	    :
	  case SFF_FORMAT   :
		txSFFinit( tp, 0 );
		tp->txFunk = txSFF;
		break;
#if 0
	  case PCX_FORMAT   :
		txPCXinit( tp, 0 );
		tp->txFunk = txPCX;
		break;
#endif
  	  case JPEG_FORMAT  :
  		debug_S( "TX_FAX_RTC JPEG" );
		tp->txFunk = txJPEG;
		txJPEGinit( tp, 0 );
		break;

	  case DCX_FORMAT   :
	  case TIF_FORMAT   :
	  case EXT_FORMAT   :
	  case DATEV_20     :
	  case DATEV_CONDENSED :
	  case DATEV_CONDENSED_20 :
	  case TRANS_FORMAT :
	  case ASC_FORMAT   :
		txTextInit( tp );
		tp->txFunk = txText;
		break;
	}

	tp->noBytes = 0;
	tp->phase   = 0;
	tp->TXPPR	= 0;
	tp->HUFframeECM = 0;
	tp->ECMframe    = 0;
	tp->ECMfull = 0;
	tp->RTCgesendet = 0;

	tp->pr.HUFactByte = tp->pr.HUFBitPos = tp->HUFbuffPos = tp->HUFframeECM = 0;
	ECMresetdata( tp, &tp->pr, 0 );
	NCPDsetLastResolution( tp->bKanal, NCPDgetResolution( tp->bKanal ));
	tp->PPSblocks = tp->PPSframes = 0;
	txFaxRTCcont( tp, 0 );
}
/*=====================================================================*\
\*=====================================================================*/
#define	V34STARTFLAGS 450

static void SendStartFlags	(  T30PARAMS *tp )
{
	unsigned char bb[100];
	int      len, txLen;

	memset( bb, FLAG, 100 );
	len = tp->ECMmaxStartFlags;
	if( tp->useV34 ) len = V34STARTFLAGS;
	while( len > 0 )
	{ txLen = len > 100 ? 100 : len;
	  TXDataENQU( tp, bb, txLen );
	  len -= txLen;
	}
}
/*=====================================================================*\
\*=====================================================================*/
int	txFaxRTCcont	  (  T30PARAMS *tp, int msg )
{
	CSFF *tf = &tp->pr;

/*----- TIMER !! ------------------------------------------------------*/
	if( msg == M_ABORT )  return( 0 );
	else if( msg == M_INIT_PPR )
	{ debug_S( "Init Retransmission" );
	  tp->phase  = 1;
	  tp->TXPPR    = 1;
	  tp->HUFframeECM = 0;
	  tp->PPSframes   = 0;
   	  tp->HUFbyte = tp->HUFbits = tp->HUFones = 0;
	  SendStartFlags( tp );
	}  else if( msg == M_INIT_PPSNULL )
	{  ECMresetdata( tp, tf, 1 );
	  tp->HUFframeECM = 0;
	  tp->ECMframe    = 0;
	  tp->ECMfull = 0;
	  tp->phase   = 3;
 	  tp->HUFbyte = tp->HUFbits = tp->HUFones = 0;
	  tp->PPSblocks++;
	  tp->PPSframes   = 0;
	  SendStartFlags( tp );
	}

	if( txDataFILL( tp->bKanal ) > FSIZE ) return( 99 );

	if( NCPDactECM( tp->bKanal)) ECMsendData( tp );

	  switch( tp->phase )
	  {
/*---------------------------------------------------------------------*/
	  case	0 :
		tf->HUFactByte=tf->HUFBitPos=tp->HUFbuffPos = tp->HUFframeECM = 0;
		tp->LASTDOC = 1;
	  	if( NCPDactECM( tp->bKanal) )
		{ SendStartFlags( tp );
		  tp->HUFbyte = tp->HUFbits = 0;
	  	}

		if( FileFormat( tp->bKanal ) == JPEG_FORMAT )
		{ 
		  if( !tp->txsff.nextPhase )
		  { ECMsaveByte( tp, REVBYTE[ 0x0ff ] );
		    ECMsaveByte( tp, REVBYTE[ 0x0d8 ] );
			ECMsaveByte( tp, REVBYTE[ 0x0ff ] );
			ECMsaveByte( tp, REVBYTE[ 0x0e1 ] );
		  }
		  tp->phase = 3; 
		  break;
		}
#ifdef JBIG_T85
		if ( NCPDactJBIG( tp->bKanal ) ) {
			InitJBIGEncoder(&(tp->se));
			JBIGMakeBIH(tp, tf, &(tp->se));
		}
		else
#endif
		if(  NCPDact2D( tp->bKanal ) || NCPDactT6( tp->bKanal ) ) mmhInit( tp, tf );
	    tf->LineBits = 0; EnqEOL ( tp, tf );     /* Start mit EOL */
		if( NCPDheadLineLen( tp->bKanal ) )
		{ txHeadline( tp );
		  tp->phase = 2;
		} else tp->phase = 3;
		break;
/*--- PPR -------------------------------------------------------------*/
	  case 1:
		if( tp->HUFframeECM >= tp->ECMframe )
		{ debug_S( "PPR finished!!!" );
		  tp->phase = 4;
		}
		break;
/*------- Header schreiben --------------------------------------------*/
	  case 2  :
		if( !txTextCont( tp, tf ) ) tp->phase = 3;
		break;
/*------- Bildübertragung --------------------------------------------*/
	  case 3 :
		if( NCPDactECM( tp->bKanal))
		{ 	if( tp->ECMfull )
			{ debug_S( "FRAMES voll!!!" );
			  tp->phase = 4;
			  break;
			}
			ECMsendData( tp );
		}
		if( !E1_TxDatenFill( tp ) )
		{
/* Daten werden in FormatFAXg3.. eigequeued */
		  if( AbbauWunsch( tp ) )
		  { tp->noBytes = 0;
			debug_KS( tp->bKanal, "NODATA --> Phase 5\n");
     		setRTC( tp, tf );
		  }
		  else
		  {
		    if( txDataFILL( tp->bKanal ) < LSIZE )
		    { if( tp->noBytes++ > 100 )
		      { tp->noBytes = 0;
				debug_KS( tp->bKanal, "Keine Eine Queue Data\n");
				DCN_Abbau( ErrTXDataUnderRun, tp );
				return( 99 );
		      }
			 if( NCPDactECM( tp->bKanal )) debug_C( 'A' );
		      return( -1 );
		    } else tp->noBytes = 0;
		  }
		} else 
		{ int i = 0;

		  
		  do 
		  {	  if( !tp->txFunk( tp, tf ) )
			  {
				  setRTC( tp, tf );
				  break;
			  }
#define NUMLOOPS 16		/* 16 8 */
#define FILLSIZE 1500
		  	if( NCPDactECM( tp->bKanal)) ECMsendData( tp );
		  } while( ++i < NUMLOOPS && txDataFILL( tp->bKanal ) < FILLSIZE ); /* 2 und 400 */
#if 0
		  { char s[100]; if( i > 10 ) { sprintf( s, "<%d-%d>", i,txDataFILL( tp->bKanal ) ); debug_S( s);}}
#endif
		}  
		break;


/*--- RCP raus --------------------------------------------------------*/
	  case 4 :
		if( ECMsendRCP( tp )) break;
		tp->phase = 5;

/*------- RTC ---------------------------------------------------------*/
	  case 5 :
#ifdef FAXGSM
		if( txWorking( tp->bKanal ) || TX_TRAIN[tp->bKanal] ||
			tp->TXPHASE != GSM_SYNC ) break;
		ResetModem( tp->bKanal );
		ruhe( tp, 800 ); /* 800 ); */
#else
		if( txWorking( tp->bKanal ) ) break;
		SetModemTonal( tp->bKanal, TX_HALF_DUPLEX );
		ruhe( tp, 10 );
#endif
debug_KS( tp->bKanal, "RUHE\n" );
		tp->phase = 6;

/*------- 20 msec Ruhe ------------------------------------------------*/
	  case 6 :
		if( !ruheCont( tp ) )
#ifndef FAXGSM
		if( !txWorking( tp->bKanal ) )
#endif
		{ txDataQinit( tp->bKanal );
		  debug_KS( tp->bKanal, "Fax done --> 0\n" );
		   return( 0 );
		}
		break;
	  }

	if( NCPDactECM( tp->bKanal)) ECMsendData( tp );
	return( 99 );
}
/*=====================================================================*\
\*=====================================================================*/
static	void setRTC   ( T30PARAMS *tp, CSFF *tf )
{

	tp->RTCgesendet = 1;
/*----- RTC 6 x 0000.0000 0001 ( EOL ) --------------------------------*/
	if ( !NCPDactJBIG( tp->bKanal ) ) {
		EnqRTC( tp, tf );
	}
#ifdef JBIG_T85
	else sff2jbig(tp, tf, -1, -1);
#endif
	if( NCPDactECM( tp->bKanal) )
	{ tp->EnqCode( tp, tf, 16, 0x0000 );tp->phase = 4; 
	}
	else
	{
/*----- 10..15 msec scrambled 1 -> 48 Bit bei  4800 in 10 msec --------*/
/*-------------------------------- 96 Bit bei  9600 in 10 msec --------*/
/*--------------------------------144 Bit bei 14400 in 10 msec --------*/
#ifndef FAXGSM
/*----- 14400  12xff anstatt 8xff -------------------------------------*/
	  if( NCPDgetSpeed( tp->bKanal ) > 9600 )
	  { tp->EnqCode( tp, tf, 16, 0xffff );
	    tp->EnqCode( tp, tf, 16, 0xffff );
	    tp->EnqCode( tp, tf, 16, 0xffff );
	    tp->EnqCode( tp, tf, 16, 0xffff );
	  }
/*---------------------------------------------------------------------*/
	  tp->EnqCode( tp, tf, 16, 0xffff );
	  tp->EnqCode( tp, tf, 16, 0xffff );
#endif
  	  tp->phase = 5;

	}
}
/*=====================================================================*\
\*=====================================================================*/
int	txFaxInit	( T30PARAMS *tp, int msg )
{

	CSFF *tf = &tp->pr;

	if( msg == M_INIT )
	{
#ifdef FDEBUG
{ char s[100]; sprintf( s, "FileFORMAT<%d>\n", FileFormat( tp->bKanal )); debug_KS( tp->bKanal, s );}
#endif
	  tp->phase = 0; /* tp->restLen = 0; */
	  switch( FileFormat( tp->bKanal ) )
	  {
	    case SFF_FORMAT :
			txSFFinit( tp, M_INIT );
			tp->txFunk = txSFF;
			break;
	    case JPEG_FORMAT :
			txJPEGinit( tp, M_INIT );
			tp->txFunk = txSFF;
			break;
#if 0
	    case PCX_FORMAT :
		txPCXinit( tp, M_INIT );
		tp->txFunk = txPCX;
		break;
#endif
	    default :
		tp->phase = 3;
		break;
	  }
	  return( 1 );
	}

/*---------------------------------------------------------------------*/
	switch( tp->phase )
	{ case 0 :
		if( !E1_TxDatenFill( tp ) ) break;
		if( tp->txFunk( tp, tf )  ) break;
		tp->phase = 3;
	  default : return( 0 );
	}
	return( 1 );
}
