#include <stdio.h>
#include "faxcapi.h"
#include "modem.h"
#include "t30.h"
#include "fdebug.h"

/*---------------------------------------------------------------------*/
/*----- PROTOTYPES ----------------------------------------------------*/
/*---------------------------------------------------------------------*/
static	void	finishDCN1    ( T30PARAMS *tp );
static	void	finishDCN     ( T30PARAMS *tp );

/*=====================================================================*\
	DCN senden, warten bis alles raus und Disconnect
\*=====================================================================*/
void	DCN0_Abbau	 ( int INFO, T30PARAMS *tp )
{
	tp->DCNsended = 1;
	debug_KS( tp->bKanal, "DCN0-Abbau\n" );
	setINFO( tp->bKanal, INFO );
	SetModem300( tp->bKanal, TX_HALF_DUPLEX, 1 );
	sendDCN0( tp );
	tp->State     = finishDCN;
#ifdef RD_V34
    if(tp->useV34) {
        debug_S("2. ctr.finishDCN = 1");
        tp->ctr.finishDCN = 1;
    }
#endif
#ifdef FDEBUG
{ extern int TESTS;
  TESTS--;
}
#endif
}
/*=====================================================================*\
	DCN senden, warten bis alles raus und Disconnect
\*=====================================================================*/
void	DCN_Abbau	( int INFO, T30PARAMS *tp )
{
	tp->DCNsended = 1;
	debug_KS( tp->bKanal, "DCN-Abbau\n" );
	setINFO( tp->bKanal, INFO );
	SetModem300( tp->bKanal, TX_HALF_DUPLEX, 1 );
	sendDCN( tp );
FAX1_SetTimer( 2, M_TIMER1, tp );
	tp->State     = finishDCN;
#ifdef FDEBUG
{ extern int TESTS;
  TESTS--;
}
#endif
}
/*=====================================================================*\
	Abbau nach Kompletierung von DCN
\*=====================================================================*/
static	void	finishDCN     ( T30PARAMS *tp )
{
	int msg = CheckTimer( tp );
#ifdef FDEBUG
	if( msg == M_TIMER1 ) 
	{ char s[100]; sprintf( s, "Timeout in FinishDCN length %d Time %d",
			tp->LENGTHS, tp->IRQTimer );
		debug_KS( tp->bKanal, s );
	}
#endif

	if( !txWorking( tp->bKanal ) || msg == M_TIMER1 )
	{
#ifdef FAXGSM
	  ResetModem( tp->bKanal );
	  ruhe( tp, 800 );
#else
	  SetModemTonal( tp->bKanal, TX_HALF_DUPLEX );
	  ruhe( tp, 100 );
#endif
#ifdef DETEWE
	  ruhe( tp, 2000 );
	  debug_KS( tp->bKanal, "raus aus detewe\n" );
#endif
	  FAX1_SetTimer( 1, M_TIMER1, tp );
	  tp->State = finishDCN1;
	}
}
/*=====================================================================*\
\*=====================================================================*/
static	void	finishDCN1	( T30PARAMS *tp  )
{
	int msg = CheckTimer( tp );

#ifdef FDEBUG
	if( msg == M_TIMER1 ) 
	{ char s[100]; sprintf( s, "Timeout in FinishDCN1 length %d Time %d",
			tp->LENGTHS, tp->IRQTimer );
		debug_KS( tp->bKanal, s );
	}
#endif


#ifdef FAXGSM
	if( !ruheCont( tp ) ) AbbauEnde( tp->bKanal );
#else
	ruheCont( tp );
#ifdef RD_V34
	if( !txWorking( tp->bKanal ) && tp->useV34)
	{
        debug_S("1. ctr.finishDCN = 1");
        tp->ctr.finishDCN = 1;
    }
#endif

	if( !txWorking( tp->bKanal ) || msg == M_TIMER1 )
	{ debug_KS( tp->bKanal, "DCN raus -> ABBAU\n" );
	  AbbauEnde( tp->bKanal );
	}
#endif
}
/*=====================================================================*\
	Disconnect the line
\*=====================================================================*/
void	AbbauEnde		( int bKanal )
{
	T30PARAMS *tp = T30pars[ bKanal ];

	debug_KS( bKanal, "ABBAUENDE Start\n" );
	if( tp )
	{ if( !tp->bActivated )
	  { Analog_Activated( bKanal );
	    debug_KS( bKanal, "ABBAU-ENDE PH_AKT_IND\n");
	  }
	  runterfahren( bKanal );
	  tp->State = NULL;
	}
	debug_KS( bKanal, "DEAKT_IND\n" );
	Analog_Deactivated( bKanal );
}
/*=====================================================================*\
	Remote F„higkeiten entschlsseln und merken
\*=====================================================================*/
int	ModiMerken	( T30PARAMS *tp, unsigned char *buff )
{
	NCPDremECM(  tp->bKanal )	= 
	NCPDrem2D(   tp->bKanal )	= 
	NCPDremT6(   tp->bKanal )	= 
	NCPDremJPEG( tp->bKanal )	= 
	NCPDremJBIG( tp->bKanal )	= 0;
	
	tp->RemoteSendG3   = ( buff[1] & 0x80 ) ? 1 : 0; /*b9  */
	tp->RemoteRecvG3   = ( buff[1] & 0x40 ) ? 1 : 0; /*b10 */
	tp->NewModulation  = ( buff[1] & 0x04 ) ? 1 : 0; /*b13,14 früher 0x0c */
	tp->RemoteFine	   = ( buff[1] & 0x02 ) ? 1 : 0; /*b15 */
	NCPDrem2D( tp->bKanal )	= ( buff[1] & 0x01 ) ? 1 : 0; /*b16 */

	tp->RemoteMaxSpeed = ( buff[1] & 0x3c ) >> 2;	 /*b11,12,13,14 */
	tp->RemoteWidth    = ( buff[2] & 0xc0 ) >> 6;	 /*b17,18 */
	tp->RemoteHeight   = ( buff[2] & 0x30 ) >> 4;	 /*b19,20 */
	tp->RemoteLineMS   = ( buff[2] & 0x0e ) >> 1;	 /*b21,22,23 */

/*- Felderweiterungen -------------------------------------------------*/
	if( buff[2] & 0x01 ) /* b24 FeldErweiterung */
	{ NCPDremECM( tp->bKanal ) = ( buff[3] & 0x20 ) ?  1 :   0; /* b27 */
	  tp->ECMlength			   = ( buff[3] & 0x10 ) ? 64 : 256; /* b28 */
	  NCPDremT6( tp->bKanal )  = ( buff[3] & 0x02 ) ?  1 :   0; /* b31 */
	  
	  if(  buff[3] & 0x01 /* Felderweiterung bis Bit 68..75 */
	  	&& buff[4] & 0x01
	  	&& buff[5] & 0x01
	  	&& buff[6] & 0x01
	  	&& buff[7] & 0x01 )
	  { if( buff[8] & 0x10 )
	    { 	NCPDremJPEG( tp->bKanal ) = 1;
			tp->RemoteJPEGFullColorMode 	= buff[8] & 0x08 ? 1 : 0;
			tp->RemoteJPEGPreferedHufman	= buff[8] & 0x04 ? 1 : 0;
			tp->RemoteJPEG12BitsPEL		= buff[8] & 0x02 ? 1 : 0;
			tp->RemoteJPEGnoSubsampling	= buff[9] & 0x80 ? 1 : 0;
			tp->RemoteJPEGcustomIlluminant	= buff[9] & 0x40 ? 1 : 0;
			tp->RemoteJPEGNcustomGamut		= buff[9] & 0x20 ? 1 : 0;
#ifdef FDEBUG
{ char s[100]; sprintf( s, "JPEG FullColor %d PrefHuf %d 12Bit/pel %d noSub %d customIl %d custGam %d\n",
			tp->RemoteJPEGFullColorMode,
			tp->RemoteJPEGPreferedHufman,
			tp->RemoteJPEG12BitsPEL,
			tp->RemoteJPEGnoSubsampling,
			tp->RemoteJPEGcustomIlluminant,
			tp->RemoteJPEGNcustomGamut ); debug_KS( tp->bKanal, s );
}
#endif
		}
		if ( buff[8] & 0x01 ) {
			NCPDremJBIG( tp->bKanal ) |= ( buff[9] & 0x04 ) ? T85_BASIC    : 0; /*b78 */
			NCPDremJBIG( tp->bKanal ) |= ( buff[9] & 0x02 ) ? T85_OPTIONAL : 0; /*b79 */
		}
	  }
	} 
#ifdef FDEBUG
{ char s[100];
sprintf( s, "MODES[0x%02x 0x%02x 0x%02x 0x%02x 0x%02x 0x%02x 0x%02x 0x%02x 0x%02x 0x%02x]\n",
buff[0], buff[1], buff[2], buff[3], buff[4], buff[5], buff[6], buff[7], buff[8], buff[9] );
 debug_KS( tp->bKanal, s );
sprintf( s, "RemoteMaxSpeed 0x%x {%d %x} %s %sECM[%d] %s-Coding, Height %d Receiver %d JPEG %d JBIG %d\n",
 tp->RemoteMaxSpeed,
 buff[3] & 0x01, buff[4],
 tp->NewModulation ? ">9600" : "",
 NCPDremECM( tp->bKanal ) ? "" : "no", tp->ECMlength,
 NCPDrem2D( tp->bKanal  ) ? "2d" : "1D", 
 tp->RemoteHeight, tp->RemoteRecvG3, NCPDremJPEG( tp->bKanal ), NCPDremJBIG( tp->bKanal ));
 debug_KS( tp->bKanal, s );
}
#endif
	return( buff[0] == 0 && buff[1] == 0 && buff[2] == 0 ? 1 : 0 );
}
/*=====================================================================*\
	Ablegen der StationsId in NCPI
\*=====================================================================*/
void	KennungMerken	( int bKanal, unsigned char *buff )
{
	int	 i;
	unsigned char  RemoteID[25];

/*---------------------------------------------------------------------*/
	for( i = 0; i < 20; i++ ) RemoteID[i] = REVBYTE[ buff[ 19 - i ] ];
	RemoteID[20] = '\0';
	setRemoteStationID( bKanal, (char * ) RemoteID );
}
