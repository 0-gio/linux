/*=====================================================================*\
	RECEIVER PART HDLC
\*=====================================================================*/
#include <stdio.h>
#include <string.h>
#include "faxcapi.h"
#include "hdlc.h"
#include "modkerne.h"
#include "t30.h"
#include "fdebug.h"

/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
#define FCS_ERROR 0x02
#define MIN0	  20
#define MAX0	  80

/*---------------------------------------------------------------------*/
static	void	FCS_FEHLER	( T30PARAMS *tp );

/*=====================================================================*\
\*=====================================================================*/
#ifdef FAXGSM	
static	void	rxHDLCinit	( GSMRX300 *ax )
{
	ax->BYTESYNC = ax->INBYTE      = ax->CMDLENGTH =
	ax->ANZBITS  = ax->NUMFLAGS    = ax->BITSTUFF  =
	ax->COUNT1   = ax->CARRIERWAIT = 0;
#else
static	void	rxHDLCinit	( RX300 *ax )
{
	ax->CMDLENGTH = 0;
	ax->CARRIERWAIT = ax->BYTESYNC  = ax->INBYTE =
	ax->ANZBITS     = ax->NUMFLAGS	=
	ax->COUNT1	= ax->finished =  0;
#endif
	memset( ax->buff, 0, HDLC_BUFFSIZE );
}
/*=====================================================================*\
	wird von rx300 aufgerufen ( IRQ ) und arbeitet 1 Bit ab
\*=====================================================================*/
#ifdef FAXGSM
void	GSMrxHDLC	( GSMRX300 *ax, int bKanal, int BIT )
{
	if( ax->CARRIERWAIT )
	{ T30PARAMS *tp = T30pars[ bKanal ];
	  if( tp->TXPHASE !=GSM_BCS_REC )
	  { if( ax->CMDLENGTH > 2 ) rxDataENQ( bKanal, ax->buff, ax->CMDLENGTH - 2 );
	    rxHDLCinit( ax );
	  }
	  return;
	}
#else
void	rxHDLC	( RX300 *ax, int bKanal, int BIT )
{
	if( ax->CARRIERWAIT )
	{
	  if( BIT == NOSIGNAL || ax->CARRIERWAIT++ > 100 )
	  { if( ax->CMDLENGTH > 2 )
	    { if( ax->CARRIERWAIT )
		 rxDataENQ( bKanal, ax->buff, ax->CMDLENGTH - 2 );
	      ax->finished = 1;
	    }
	    rxHDLCinit( ax );
	  }
	  return;
	}
#endif
/*---------------------------------------------------------------------*/
	if( BIT == NOSIGNAL )
	{ rxHDLCinit( ax );
	debug_C( 'n' );
	  ax->FCSerrorOccured = 0;
	  return;
	}

/*- Flags checken !! --------------------------------------------------*/
	ax->TSTflag = (( ax->TSTflag << 1 ) | BIT ) & 0x0ff;

	/*-----------------------------------------------------------------*/
	if( ax->TSTflag == FLAG )
	{
	  if( !ax->BYTESYNC )
	  {
		  ax->BYTESYNC = 1;
	      ax->ANZBITS  = ax->INBYTE = ax->COUNT1 =
	      ax->NUMFLAGS = ax->CMDLENGTH = 0;
	      CRCinit( &ax->iCRC );
		  return;
	  }

	  if( ax->CMDLENGTH )
	  {
	    if( ax->FCSerrorOccured || CRCcompare( (int) ax->iCRC, ax->buff + ax->CMDLENGTH - 2 ))
	    {
		  ax->FCSerrorOccured = 1;
	      debug_KS( bKanal, "****************************** FCS error\n");
	      ax->buff[0] = FCS_ERROR;
	    }
#ifdef FDEBUG
{
	char s[100];
	sprintf( s, "CMD CNTRL %02x len %d  Flags %d\n",ax->buff[1], ax->CMDLENGTH, ax->NUMFLAGS);
	debug_S( s );
}
#endif
	    if( ax->buff[1] == CONTROL0 )
	    { rxDataENQ( bKanal, ax->buff, ax->CMDLENGTH - 2 );
	      ax->CMDLENGTH = 0;
	      memset( ax->buff, 0, HDLC_BUFFSIZE );
	    }
	    else ax->CARRIERWAIT = 1;
	    CRCinit( &ax->iCRC );
	  } else ax->NUMFLAGS++;

	  ax->INBYTE = ax->ANZBITS = ax->COUNT1 = 0;
	  return;
	}


/*- BITSTUFFING ( darf bei FLAGS nicht auftreten ) --------------------*/
	if( !ax->BYTESYNC ) return;
	if( ax->COUNT1 == 5 && !BIT )
	{ ax->COUNT1   = 0;
	  return;
	}

	if( BIT ) ax->COUNT1++;
	else	  ax->COUNT1 = 0;

/*----- BYTE Synchronisierung -----------------------------------------*/
	ax->INBYTE = (( ax->INBYTE << 1 ) | BIT ) & 0x0ff;
	if( ++ax->ANZBITS < 8 ) return;

/*----- add Byte to Buffer --------------------------------------------*/
#ifdef FDEBUG
CA_PRINTF( "0x%02x\n", ax->INBYTE );
#endif
	if( ax->NUMFLAGS < 20	    /* No valid Preamble */
	  ||  ( ax->CMDLENGTH == 1 && ax->INBYTE != CONTROL0 && ax->INBYTE != CONTROL1 )
	  ||  ( ax->CMDLENGTH == 0 && ax->INBYTE != 0x0ff ))
	{ 
#ifdef FDEBUG
	  { char s[100]; sprintf( s, "No Preamble %d FLAGS Byte 0x%02x INDEX %d\n", ax->NUMFLAGS, ax->INBYTE, ax->CMDLENGTH );
	    debug_S( s );
	  }
#endif
	  ax->NUMFLAGS = ax->CMDLENGTH = 0;
	  memset( ax->buff, 0, HDLC_BUFFSIZE );
	  CRCinit( &ax->iCRC );
	} else 	  if( ax->CMDLENGTH < HDLC_BUFFSIZE )
	{
		if( ax->CMDLENGTH > 1 )	CRCupdate( ax->buff[ ax->CMDLENGTH - 2 ], &ax->iCRC );
	    ax->buff[ ax->CMDLENGTH++ ] = ( unsigned char ) ax->INBYTE;
	}
	ax->INBYTE = ax->ANZBITS = 0;
}
/*=====================================================================*\
\*=====================================================================*/
int	getCommand	( int bKanal, unsigned char *buff, int *length )
{
	int len;

/*---------------------------------------------------------------------*/
	len = rxDataFILL( bKanal );
	if( len )
	{ *length = rxDataDEQ( bKanal, buff, len );

	  if( buff[0] == FCS_ERROR )
	  { T30PARAMS *tp = T30pars[ bKanal ];

    debug_KS( bKanal, "* FCS error1\n" );
	    if( STATES[ bKanal ] == SENDFAX ) return( NODATA );
	    tp->lastState = tp->State;
	    tp->State = FCS_FEHLER;
	    return( NODATA );
	  }
	  return( buff[2] );
	}
	return( NODATA );
}
/*=====================================================================*\
\*=====================================================================*/
int	getCommand2	( int bKanal, unsigned char *buff, int *length )
{
	int len;

/*---------------------------------------------------------------------*/
	len = rxDataFILL( bKanal );
	if( len )
	{ T30PARAMS *tp = T30pars[ bKanal ];
	  *length = rxDataDEQ( bKanal, buff, len );
	  if( buff[0] == FCS_ERROR )
	  { tp->rxFCSfehler = 1;
	    debug_KS( bKanal, "* FCS error2\n" );
	  }
	  else	tp->rxFCSfehler = 0;
	  return( buff[2] );
	}
	return( NODATA );
}
/*=====================================================================*\
\*=====================================================================*/
int	CMDavailable	( T30PARAMS *tp )
{	return	rxDataFILL( tp->bKanal )
#ifdef FAXGSM
	    ||	tp->TXPHASE == GSM_BCS_TRA
#endif
	;
}
/*=====================================================================*\
\*=====================================================================*/
int	CMDinprogress	( int bKanal )
{
	T30PARAMS *tp = T30pars[bKanal];

#ifdef	FAXGSM
	GSMRX300 *ax;
	ax = &T30pars[bKanal]->ms.g3;
#else
	RX300  *ax;
	ax = &tp->ms.r3;
#endif
	if( tp->useV34 )
	{ CSFF  *pr = &tp->pr;
	  if( rxDataFILL( bKanal ) || pr->ECMnumFlags > 2 ) return(1);
	} else
	{ if( rxDataFILL( bKanal ) || ax->NUMFLAGS > 2 ) return(1);
	}
	return( 0 );
}
/*=====================================================================*\
\*=====================================================================*/
static	void WaitSendCRP	( T30PARAMS *tp )
{
	if( !txWorking( tp->bKanal ) )
	{
  debug_KS( tp->bKanal, "CRPDone\n" );
	  tp->State = tp->lastState;
	  SetModem300( tp->bKanal, RX_HALF_DUPLEX, 1 );
	}
}
/*=====================================================================*\
\*=====================================================================*/
static	void	 FCS_FEHLER	( T30PARAMS *tp )
{
	if( !CARRIER( tp->bKanal ) )
	{
debug_KS( tp->bKanal, "Carrier Weg -> CRP senden" );
	  SetModem300( tp->bKanal, TX_HALF_DUPLEX, 1 );
	  sendCRP( tp );
	  tp->State = WaitSendCRP;
	}
}
/*=====================================================================*\
\*=====================================================================*/
void	rxHDLCV34init	( T30PARAMS *tp )
{
	CSFF *pr = &tp->pr;

	pr->ECMnBytes	 = 0;
    pr->ECMcrc 	 = 0xffff;
	pr->ECMnumBits = 0;
	pr->ECMbyte	 = 0;
	pr->ECMrun1 	 = 0;
	pr->ECMnumFlags = 0;
    pr->ECMsync    = 0;
}
/*=====================================================================*\
\*=====================================================================*/
#ifdef RD_V34
void	rxHDLCV34	( T30PARAMS *tp, int bit )
{
	CSFF *pr = &tp->pr;

/*- Flags checken !! --------------------------------------------------*/
	pr->ECMflag = ( pr->ECMflag << 1 ) & 0x0ff;
	if( bit ) pr->ECMflag |= 0x01;

	if( pr->ECMflag == FLAG )
	{ if( !pr->ECMsync )
	  { debug_S( "INSYNC!!" );			
	    pr->ECMsync    = 1;
	    pr->ECMnBytes  = 0;
 	    pr->ECMnumFlags = 0;

	  }	
	
	  pr->ECMnumFlags++;
	  if( pr->ECMnBytes )
	  { if( CRCcompare( pr->ECMcrc, pr->ECMauxBuff + pr->ECMnBytes - 2 ) )
	  	{ debug_KS( tp->bKanal, "****************************** FCS error\n");
//   pr->ECMauxBuff[0] = FCS_ERROR;
	    }
		rxDataENQ( tp->bKanal, pr->ECMauxBuff, pr->ECMnBytes - 2 );
#ifdef FDEBUG
{ char s[100]; sprintf( s, "Got %d Bytes %02x %02x CMD %02x", pr->ECMnBytes, 
    pr->ECMauxBuff[0],    pr->ECMauxBuff[1],    pr->ECMauxBuff[2] ); debug_S( s );
}  
#endif
      }
	  pr->ECMnBytes	 = 0;
	  pr->ECMcrc 	 = 0xffff;
	  pr->ECMnumBits = 0;
	  pr->ECMbyte	 = 0;
	  pr->ECMrun1 	 = 0;
	  pr->ECMnumFlags = 0;
	  return;
	}

/*- check BitStuffing -------------------------------------------------*/
	if( pr->ECMrun1 == 5 && !bit )
	{ pr->ECMrun1 = 0; /* Remove stuffed 0 Bit */
	  return;
	}

/*- Update Statistics and Byte ----------------------------------------*/
	pr->ECMbyte = ( pr->ECMbyte << 1 ) & 0x0ff;
	if( bit )
	{ pr->ECMbyte |= 0x01;
	  pr->ECMrun1++;
	} 
	else pr->ECMrun1 = 0;

/*- Hier sammeln wir 8 ungestafte Bits --------------------------------*/
	pr->ECMnumBits++;
	if( pr->ECMnumBits < 8 ) return;
	pr->ECMnumBits = 0;

	if( pr->ECMnBytes < 264 ) pr->ECMauxBuff[ pr->ECMnBytes++ ] = ( unsigned char ) pr->ECMbyte;
	if( pr->ECMnBytes > 2 )   CRCupdate( pr->ECMauxBuff[ pr->ECMnBytes - 3], &pr->ECMcrc );
 	pr->ECMbyte = 0;
}

#endif
