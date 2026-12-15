/*=====================================================================*\
sendXID( 

	F | A  | C | FIS | DLS | UDS | FCS | F
F	Flag
A	Adress Calling Side 0x03 Called Side 0x01
C	1111 P/F 101 
FIS Format Identifier Subfield = 0x84
DLS DataLink Subfield Annex C T.90
	GI Group Identifier 0x80
	GL Grouplength 2 Byte
UDS User Data Subfield :						UDI TPI
		UDI User Data Identifier 0xff
		TPI Telematic Profile Identifier Block:	TI    LI   G3C   LI
												0x01 0x02 0x12 0x00
		

\*=====================================================================*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hdlc.h"
#include "faxcapi.h"
#include "modkerne.h"
#include "t30.h"
#include "fdebug.h"
#include "txhspeed.h"

#define RETRY3()      (++tp->RETRY < 3)
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
#ifdef FAXGSM
#define FALLBACK24	0	/* Maximal  2400 Baud */
#define FALLBACK48	1	/* Maximal  4800 Baud */
#define FALLBACK96	3	/* Maximal  9600 Baud */
#define MAXFALLBACK	FALLBACK96
static	int	SPEEDS[ FALLBACK96 + 1 ] =
	{ 4800,    /* 0 - 4800	*/
	  4800,    /* 1 - 4800	*/
	  9600,    /* 2 - 9600	*/
	  9600,    /* 3 - 9600	*/
	};
#else
#define FALLBACK24	1	/* Maximal  4800 Baud */
#define FALLBACK48	3	/* Maximal  4800 Baud */
#define FALLBACK72	5	/* Maximal  7200 Baud */
#define FALLBACK96	7	/* Maximal  9600 Baud */
#define FALLBACK14	9	/* Maximal 14400 Baud */
#define FALLBACK64k	10	/* Maximal 64000 Baud */

#define MAXFALLBACK	FALLBACK64k
static	int	SPEEDS[ FALLBACK64k + 1 ] =
	{ 2400,    /* 0 - 2400	*/
	  2400,    /* 1 - 2400	*/
	  4800,    /* 2 - 4800	*/
	  4800,    /* 3 - 4800	*/
	  7200,    /* 4 - 7200	*/
	  7200,    /* 5 - 7200	*/
	  9600,    /* 6 - 9600	*/
	  9600,    /* 7 - 9600	*/
	 14400,    /* 8 - 14400 */
	 14400,    /* 9 - 14400 */
	 64000,    /*10 - 64000 */
	};
static	void	TX_STATE_1	  ( T30PARAMS *tp );
#endif
/*---------------------------------------------------------------------*/
/*----- PROTOTYPES ----------------------------------------------------*/
/*---------------------------------------------------------------------*/
static	void	ModiSetzen	  ( int timer, T30PARAMS *tp );
static	void	ModiSetzen1	  ( T30PARAMS *tp );
static	void	TX_FaxStart	  ( T30PARAMS *tp );
static	void	TX_STATE_2	  ( T30PARAMS *tp );
static	void	TX_STATE_3	  ( T30PARAMS *tp );
static	void	TX_STATE_4	  ( T30PARAMS *tp );
static	void	TX_STATE_6	  ( T30PARAMS *tp );
static	void	TX_STATE_7	  ( T30PARAMS *tp );
#ifdef FAXGSM
static	void	TX_STATE_7gsm ( T30PARAMS *tp );
#endif
static	void	TX_STATE_8	  ( T30PARAMS *tp );
static	void	TX_STATE_9	  ( T30PARAMS *tp );
static	void	TX_PIP		  ( T30PARAMS *tp );
static	void	TX_PIN		  ( T30PARAMS *tp );
static	void	TX_EOM		  ( T30PARAMS *tp );
static	void	TX_EOM_WAIT_MCF   ( T30PARAMS *tp );
static	void	WaitForSignalDown ( T30PARAMS *tp );
static	int	RXNotCompatible   ( T30PARAMS *tp, int poll );
static	void	CTCModiSetzen ( T30PARAMS *tp );
static	void	WaitForCMDsAfterDTC	( T30PARAMS *tp );

#ifdef RD_V34
static	void	 TX_V34TRAINING	( T30PARAMS *tp );
static	void	 TX_START_V8		( T30PARAMS *tp );
static	void	 TX_ENDE_V8		( T30PARAMS *tp );
#endif
#define CMDSIZE 100
/*=====================================================================*\
\*=====================================================================*/
static	int getFallBack ( T30PARAMS *tp )
{
#ifdef FAXGSM
	if( E1_GetFaxSpeed() == 4800 )	return	FALLBACK48;
	switch( tp->RemoteMaxSpeed )
	{ case nRX_2400 : return FALLBACK24;
	  case nRX_4800 : return FALLBACK48;
	  default		: return E1_GetFaxSpeed() == 4800 ? FALLBACK48 : FALLBACK96;
	}
#else

	int fb;
#ifdef RD_64KB
	if( NCPDremoteIsAVMcontroller(tp->bKanal))
	{
		debug_KS( tp->bKanal, "GETFALLBACK AVM --> 64k\n" );
		fb = FALLBACK64k;
	} else
#endif
		if( tp->NewModulation )
	{
		debug_KS( tp->bKanal, "GETFALLBACK new Modulation 14400\n" );
		fb = FALLBACK14;
	}
	else
	{
		fb = tp->RemoteMaxSpeed == nRX_4800 ? FALLBACK48 : FALLBACK96;
		if( tp->RemoteMaxSpeed == 0 || tp->RemoteMaxSpeed == 2 )
			fb = FALLBACK24;
	}
	if( fb == FALLBACK14 && !t14 ) fb = FALLBACK96;
	if( fb == FALLBACK96 && !t9  ) fb = FALLBACK48;
	return( fb > MAXFALLBACK ? MAXFALLBACK : fb );
#endif
}
/*=====================================================================*\
\*=====================================================================*/
void	SENDFAX 	( int msg, T30PARAMS *tp )
{
	if( !tp ) return;
	
	switch( msg )
	{ case	M_INIT :
		tp->LASTDOC    = 1;
		tp->called     = 0;
		tp->bActivated = 0;
		DataQinit( tp->bKanal );
		init96Tabs();

#ifdef RD_V34
		if( tp->useV8 )
		{
			tp->State = TX_START_V8;
			return;
		}
#endif

		FAX1_SetTimer( 90, M_TIMER1, tp ); /* 35 POLLING */
#ifdef FAXGSM
		tp->State	= TX_STATE_2;
		FAX2_SetTimer(	5, M_TIMER4, tp ); /*3*/
		SetModem300( tp->bKanal, RX_HALF_DUPLEX, 1 );
#else

		tp->State      = TX_STATE_1;
		SetModemTonal( tp->bKanal, TX_HALF_DUPLEX );
		sendCNG( tp );
#endif
		break;
	  case	M_ABORT :
debug_KS( tp->bKanal, "M_ABORT\n" );
		txFaxRTCcont( tp, M_ABORT );
		if( tp->State && !tp->DCNsended )
			setINFO( tp->bKanal, ErrLineBroken );
		return;
	}
	if( tp->State ) tp->State( tp );
}
/*=====================================================================*\
	Übergang von TXtonal -> RX300
	Finish CNG
\*=====================================================================*/
static	void	TX_STATE_1	( T30PARAMS *tp )
{
	int msg = CheckTimer( tp );

	if( msg == M_TIMER1 )
	{ debug_KS( tp->bKanal, "TX-TIMEOUTCNG\n" );
	  DCN_Abbau( ErrNoRemoteFax, tp );
	}
#ifdef	FAXGSM
	else
	{ tp->State = TX_STATE_2;
	  FAX2_SetTimer( 5, M_TIMER4, tp ); /*3*/
	}
#else
	else if( !sendCNGcont( tp ) )
	{
	  SetModem300( tp->bKanal, RX_HALF_DUPLEX, 1 );
	  tp->State = TX_STATE_2;
	  FAX2_SetTimer( 3, M_TIMER4, tp );
	}
#endif
}
/*=====================================================================*\
	Auf DIS | DTC warten
\*=====================================================================*/
static	void	TX_STATE_2	( T30PARAMS *tp )
{
	unsigned char	CMDbuff[ CMDSIZE ];
	int		CMD, length;
	int		msg = CheckTimer( tp );

/*---------------------------------------------------------------------*/
	if( msg == M_TIMER4 )
	{
debug_KS( tp->bKanal, "Sender TIMER STATE_2\n" );
	/*--- Bereits flags oder Daten erhalten !!---------------------*/
	  if( CMDinprogress( tp->bKanal ) )
	  { FAX2_SetTimer( 1, M_TIMER4, tp );
debug_KS( tp->bKanal, "CMDinProgress\n" );
	  }
	  else
	  {
#ifndef FAXGSM
	    SetModemTonal( tp->bKanal, TX_HALF_DUPLEX );
	    sendCNG( tp );
#endif
	    tp->State  = TX_STATE_1;
	  }
	  return;
	}

/*---------------------------------------------------------------------*/
	if( msg == M_TIMER1 )
	{ debug_KS( tp->bKanal, "TX-TIMEOUT1\n" );
	  DCN_Abbau( ErrNoRemoteFax, tp );
	  return;
	}

/*---------------------------------------------------------------------*/
	if( ( CMD = getCommand( tp->bKanal, CMDbuff, &length ) ) < 0 )
		return;

	FAX1_StopTimer( tp );
	FAX2_StopTimer( tp );

	switch( CMD )
	{ case NSF : case NSC :
  debug_KS( tp->bKanal, "rNSF\n" );
		checkNSF( tp, CMDbuff );
		break;
	  case CSI : case CIG :
		KennungMerken( tp->bKanal, CMDbuff + 3 );
  debug_KS( tp->bKanal, CMD == CSI ? "rCSI\n" : "rCIG\n" );
		break;
	  case DIS :
	  case DTC :
#ifdef FDEBUG
{ char s[100]; sprintf( s, "CMD %s 0x%02x ", CMD == DIS ? "DIS" : "DTC", CMDbuff[3]  );
 debug_S( s);
}
#endif
#ifndef RD_B1
		if( tp->useV8 && !tp->useV34 && ( CMDbuff[3] & 0x04 ))
		{ debug_S( "V8 nochmal probieren !!!!!!!!!!!" );
#if 0 
		  tp->State = TX_START_V8;
		  break;
#endif
		}
#endif
		if( ModiMerken( tp, CMDbuff + 3 )
		||  RXNotCompatible( tp, NCPDtxPolling( tp->bKanal ) ))
		{	debug_S( "rDIS Sender nicht Kompatibel" ); 
			DCN_Abbau( ErrRemoteFac, tp );
			return;
		}

/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
		if( NCPDtxPolling( tp->bKanal ) )
		{
#ifdef FDEBUG
	char s[100];
	sprintf( s, "Send %d receive %d CMDs %d\n",  tp->RemoteSendG3, tp->RemoteRecvG3,
		CMDinprogress( tp->bKanal ));
	debug_KS( tp->bKanal, s );
#endif
		  if( !tp->RemoteSendG3 )
		  { debug_KS( tp->bKanal, "faxPolling nicht m”glich !!\n" );
		    DCN_Abbau( ErrRemoteNotSupp, tp );
		    return;
		  }
		  startActivePolling( tp );
		  NCPDrxPolling( tp->bKanal ) = 0;
		  break;
		}
		/*-----------------------------------------------------*/
		/*-----------------------------------------------------*/
		/*-----------------------------------------------------*/
		tp->RETRY    = 0;
		tp->FallBack = getFallBack( tp );
		if( CMDbuff[1] == CONTROL0 ) tp->State  = WaitForCMDsAfterDTC;
		else ModiSetzen( 0, tp );
		break;
	  case DCN    : case DCN0 :
  debug_KS( tp->bKanal, "rDCN\n" );
		setINFO( tp->bKanal, ErrRemoteErr );
		FAX1_StopTimer( tp );
		FAX2_StopTimer( tp );
		AbbauEnde( tp->bKanal );
		break;
	  default     :
		debug_KS( tp->bKanal, "TX-1111\n" );
		DCN_Abbau( ErrNoRemoteFax, tp );
		FAX1_StopTimer( tp );
		FAX2_StopTimer( tp );
		break;
	}
}
/*=====================================================================*\
	Übergang von TX_FallBack nach RX300 nach TrainingTCF
\*=====================================================================*/
static	void	TX_STATE_5	( T30PARAMS *tp )
{
	if( !txWorking( tp->bKanal ) )
	{
      debug_KS( tp->bKanal, "TrainDone\n" );
	  tp->State = TX_STATE_6;
#ifdef FAXGSM
	  FAX1_SetTimer( 6, M_TIMER4, tp ); /* 3 + 1.5	war 6 !!!*/
#else
	  FAX1_SetTimer( 3, M_TIMER4, tp ); /* 5 !!!*/
#endif
	  SetModem300( tp->bKanal, RX_HALF_DUPLEX, 1 );
	}
}
/*=====================================================================*\
\*=====================================================================*/
static	void	TX_STATE_6	( T30PARAMS *tp )
{
	unsigned char	CMDbuff[ CMDSIZE ];
	int	CMD, length, rv;
	int msg = CheckTimer( tp );

/*---------------------------------------------------------------------*/
	if( msg == M_TIMER4 )
	{ if( CMDinprogress( tp->bKanal ) )
	  { FAX1_SetTimer( 1, M_TIMER4, tp );
debug_KS( tp->bKanal, "CMDinProgress in State6 \n" );
	    return;
	  }
	  CMD = msg;
	}
	else if( ( CMD = getCommand( tp->bKanal, CMDbuff, &length ) ) < 0 )
		return;

/*---------------------------------------------------------------------*/
	switch( CMD )
	{ case CFR    : case CFR0 :
   debug_KS( tp->bKanal, "rCFR -> Sende Fax\n" );
			tp->SetActualBaud( tp->bKanal, TX_HALF_DUPLEX, 0 );
			txFaxRTC( tp );
			FAX1_StopTimer( tp );
			tp->State = TX_STATE_7;
			break;
	  case M_TIMER4 :
			if( RETRY3() ) ModiSetzen( 1, tp );
			else
			{ DCN_Abbau( ErrRemoteFac, tp );
			  FAX1_StopTimer( tp );
			}
			break;

	  case DIS :
	  case DTC :
#ifdef FDEBUG
     if( CMD == DIS ) debug_KS( tp->bKanal, "rDIS\n" );
else if( CMD == DTC ) debug_KS( tp->bKanal, "rDTC\n" );
#endif
		rv = ModiMerken( tp, CMDbuff + 3 );
		if( rv || RXNotCompatible( tp, 0 ) )
		{ DCN_Abbau( ErrRemoteFac, tp );
		  return;
		}
	  case CRP : case CRP0 :
#ifdef FDEBUG
     if( CMD == CRP || CMD == CRP0 ) debug_KS( tp->bKanal, "rCRP\n" );
#endif
			if( RETRY3() ) ModiSetzen( CMD == M_TIMER4, tp );
			else
			{ DCN_Abbau( CMD == CRP || CMD == CRP0 ?
			     ErrRemoteQual : ErrRemoteErr, tp );
			  FAX1_StopTimer( tp );
			}
			break;
	  case FTT    : case FTT0 :
		 debug_KS( tp->bKanal, "rFTT\n" );
#ifdef FDEBUG
{ extern int TRAINFAILED;
	TRAINFAILED++;
}
#endif
/*---------------------------------------------------------------------*/
			if( --tp->FallBack >= 0 ) ModiSetzen( 0, tp );
			else
			{ DCN_Abbau( ErrTrainFailed, tp );
			  FAX1_StopTimer( tp );
			}
			break;
	  case NSF :
		  checkNSF( tp, CMDbuff );
		  break;
	  case CSI : debug_KS( tp->bKanal, "rCSI\n" ); break;
	  case NSC : debug_KS( tp->bKanal, "rNSC\n" ); break;
	  case CIG : debug_KS( tp->bKanal, "rCIG\n" ); break;
	  case DCN : case DCN0 :
			debug_KS( tp->bKanal, "rDCN\n" );
			setINFO( tp->bKanal , ErrTrainFailed );
			FAX1_StopTimer( tp );
			AbbauEnde( tp->bKanal  );
			break;
	  default     : debug_KS( tp->bKanal, "TX-222\n" );
			DCN_Abbau( ErrNoRemoteFax, tp );
			break;
	}
}
/*=====================================================================*\
\*=====================================================================*/
static	void	SendEOP_MPS	( T30PARAMS *tp )
{
	tp->RETRY = 0;
	tp->State = TX_STATE_8;
	SetModem300( tp->bKanal, TX_HALF_DUPLEX, 1 );
debug_KS( tp->bKanal, "fax gesendet\n" );

	if( tp->ECMfull )
	{ debug_S( "ECM_FULL!! --> PPS" );
	  sendPPS_NULL( tp );
	  return;
	}
	if( tp->LASTDOC )
	{ sendEOP( tp );
	  debug_KS( tp->bKanal, "EOP\n" );
	}
	else
	{  int lResol, aResol;

	   lResol = NCPDgetLastResolution( tp->bKanal );
	   aResol = NCPDgetResolution( tp->bKanal );
	   if( lResol == aResol )
	   { debug_KS( tp->bKanal, "MPS\n" );
	     sendMPS( tp );
	   }
	   else
	   {
#ifdef FDEBUG
	     char s[100]; sprintf( s, "EOM : Resol %d akt Resol %d\n", lResol, aResol ); debug_KS( tp->bKanal, s);
#endif
	     sendEOM( tp );
	     tp->State = TX_EOM;
	   }
	}
debug_KS( tp->bKanal, "Seite gesendet\n" );
}
/*=====================================================================*\
	šbergang von TX_ActualBaud nach RX300 nach Faxbertragung
\*=====================================================================*/
static	void	TX_STATE_7	( T30PARAMS *tp )
{
	if( !txFaxRTCcont( tp, 0 ) )
	{
#ifdef FAXGSM
			tp->State = TX_STATE_7gsm;
			ResetModem( tp->bKanal );
#else
			SendEOP_MPS( tp );
#endif
		return;
	}
}
#ifdef FAXGSM
/*=====================================================================*\
\*=====================================================================*/
static	void	 TX_STATE_7gsm	 ( T30PARAMS *tp )
{
	if( tp->TXPHASE != GSM_SYNC ) return;
	SendEOP_MPS( tp );
}
#endif
/*=====================================================================*\
	Übergang von TX300 nach RX300 nach EOP/MPS
\*=====================================================================*/
static	void	TX_EOM		( T30PARAMS *tp )
{
	if( !txWorking( tp->bKanal ) )
	{
#ifdef FAXGSM
	  FAX1_SetTimer( 3, M_TIMER4, tp ); /* 6 Sek !! */
#else
	  FAX1_SetTimer( 3, M_TIMER4, tp ); /* 3 Sek !! */
#endif
	  SetModem300( tp->bKanal, RX_HALF_DUPLEX, 1 );
	  tp->State   = TX_EOM_WAIT_MCF;
	}
}
/*=====================================================================*\
	Warten auf Confirmation nach EOM -> a1
\*=====================================================================*/
static	void	TX_EOM_WAIT_MCF ( T30PARAMS *tp )
{
	unsigned char	CMDbuff[ CMDSIZE ];
	int	CMD, length;
	int msg = CheckTimer( tp );

/*---------------------------------------------------------------------*/
	if( msg == M_TIMER4 ) CMD = msg;
	else if( ( CMD = getCommand( tp->bKanal, CMDbuff, &length ) ) < 0 )
		return;
	FAX1_StopTimer( tp );

/*---------------------------------------------------------------------*/
	switch( CMD )
	{ case CRP    : case CRP0 :
	  case M_TIMER4 :
   debug_KS( tp->bKanal, "TX-CRP EOM" ); debug_I( tp->RETRY, 10 ); debug_S("\n" );
			if( RETRY3() )
			{ SetModem300( tp->bKanal, TX_HALF_DUPLEX, 1 );
			  sendEOM( tp );
			  tp->State = TX_EOM;
			  break;
			}
/*--------------------- Nach 3 maligem Versuch ------------------------*/
			DCN_Abbau( ErrRemoteErr, tp );
			break;
	  case MCF : case MCF0 :
	  case RTP : case RTP0 :
			tp->PPRcount = 0;
   debug_KS( tp->bKanal, CMD == MCF || CMD == MCF0 ? "MCF nach EOM\n" : "RTP nach EOM\n" );
			NCPDsetPages( tp->bKanal, ++tp->SEITEN );  tp->PPSblocks = 0;
			FAX1_SetTimer( 35, M_TIMER1, tp );
#ifndef FAXGSM
			SetModemTonal( tp->bKanal, TX_HALF_DUPLEX );
			sendCNG( tp );
#endif
			tp->State      = TX_STATE_1;
			break;
	  case RTN : case RTN0 :
   debug_KS( tp->bKanal, "TX-RTN\n" );
			NCPDsetPages( tp->bKanal, ++tp->SEITEN );  tp->PPSblocks = 0;
			setINFO ( tp->bKanal , ErrRemoteQual );
			if( markBadPage( tp->bKanal, tp->SEITEN ) || tp->LASTDOC )
				 DCN_Abbau( ErrRemoteQual, tp );
			else
			{ tp->RETRY    = 0;
			  tp->FallBack = getFallBack( tp );
			  ModiSetzen( 0, tp );
			}
			break;
	  case PIP : case PIP0 :
   debug_KS( tp->bKanal, "TX-PIP\n" );
			NCPDsetPages( tp->bKanal, ++tp->SEITEN );  tp->PPSblocks = 0;
			if( tp->LASTDOC ) DCN_Abbau( 0, tp );
			else
			{ FAX1_SetTimer  ( 40, M_TIMER1, tp );
			  tp->State = TX_PIP;
			}
			break;
	  case PIN : case PIN0 :
   debug_KS( tp->bKanal, "TX-PIN\n" );
			NCPDsetPages( tp->bKanal, ++tp->SEITEN );  tp->PPSblocks = 0;
			setINFO ( tp->bKanal, ErrRemoteQual );
			if( markBadPage( tp->bKanal, tp->SEITEN ) || tp->LASTDOC )
			      DCN_Abbau( ErrRemoteQual, tp );
			else
			{ FAX1_SetTimer( 45, M_TIMER1, tp );
			  tp->State = TX_PIN;
			}
			break;
	  case DCN : case DCN0 :
   debug_KS( tp->bKanal, "TX-DCN\n" );
			AbbauEnde( tp->bKanal  );
			break;

/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
	  case EOP : case EOP0	:
	  case EOM    : case EOM0 :
	  case MPS : case MPS0	:
		debug_KS( tp->bKanal, "ECHO !!!!\n" );
		FAX1_SetTimer( 3, M_TIMER4, tp ); /* 3 Sek !! */
		SetModem300( tp->bKanal, RX_HALF_DUPLEX, 1 );
		tp->State   = TX_EOM_WAIT_MCF;
		break;
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
	  default     :
#ifdef FDEBUG
{  char s[100]; sprintf(s, "TX3 ??? CMD 0x%02x\n", CMD ); debug_KS( tp->bKanal, s );}
#endif
			DCN_Abbau( ErrNoRemoteFax, tp );
			break;
	}
}
/*=====================================================================*\
	Übergang von TX300 nach RX300 nach EOP/MPS
\*=====================================================================*/
static	void	TX_STATE_8	( T30PARAMS *tp )
{

	int msg = CheckTimer( tp );
	if( msg == M_TIMER1 )
	{
debug_KS( tp->bKanal, "STATE 8 mit TIMER1\n" );
	  DCN_Abbau( ErrRemoteErr, tp );
	  return;
	}

	if( !txWorking( tp->bKanal ) )
	{
#ifdef FAXGSM
	  FAX1_SetTimer( 2, M_TIMER4, tp ); /* 5 Sek !! */
#else
	  FAX1_SetTimer( 5, M_TIMER4, tp ); /* 5 Sek !! */
#endif
	  SetModem300( tp->bKanal, RX_HALF_DUPLEX, 1 );
	  tp->State   = TX_STATE_9;
	}
}
/*=====================================================================*\
	Warten auf Confirmation und Abbau oder nächste Seite
\*=====================================================================*/
static	void	TX_STATE_9	( T30PARAMS *tp )
{
	unsigned char	CMDbuff[ CMDSIZE ];
	int	CMD = 0, length;
	int msg = CheckTimer( tp );

/*---------------------------------------------------------------------*/
	if( msg == M_TIMER1 )
	{
debug_KS( tp->bKanal, "STATE 9 mit TIMER1\n" );
	  DCN_Abbau( ErrRemoteErr, tp );
	  return;
	}
	else if( msg == M_TIMER4 )
	{ CMD = msg;
	  if( CMDinprogress( tp->bKanal ) )
	  { FAX1_SetTimer( 1, M_TIMER4, tp );
debug_KS( tp->bKanal, "CMDinProgress in State_9\n" );
	    return;
	  }
	}
	else if( ( CMD = getCommand( tp->bKanal, CMDbuff, &length ) ) < 0 )
		return;
	FAX1_StopTimer( tp );
	if( CMD != RNR && CMD != RNR0 ) FAX2_StopTimer( tp );

/*---------------------------------------------------------------------*/
	switch( CMD )
	{ case MCF    : case MCF0 :
			ECMresetdata( tp, &tp->pr, 1 );
			tp->PPRcount = tp->ECMframe = tp->HUFframeECM = tp->TXPPR = 0;
debug_KS( tp->bKanal, "MCF got !!!!!\n");
			if( tp->ECMfull ) /* Letzte Seite noch nicht komplett */
			{ tp->SetActualBaud( tp->bKanal, TX_HALF_DUPLEX, 0 );
debug_KS( tp->bKanal, "Weiter gehts mit aktueller Seite !!!!!\n");
			  txFaxRTCcont( tp, M_INIT_PPSNULL  );
			  tp->State = TX_STATE_7;
			  break;
			}
			NCPDsetPages( tp->bKanal, ++tp->SEITEN ); tp->PPSblocks = 0;
			if( tp->LASTDOC ) DCN_Abbau( 0, tp );
			else
			{ tp->SetActualBaud( tp->bKanal, TX_HALF_DUPLEX, 0 );
#ifdef FDEBUG
{ char s[100]; sprintf( s, "rMCF -> Seite %d\n", tp->SEITEN +  1 ); debug_KS( tp->bKanal, s );}
#endif
			  txFaxRTC( tp );
			  tp->State   = TX_STATE_7;
			}
			break;
	  case CRP    : case CRP0 :
	  case M_TIMER4 :
   debug_KS( tp->bKanal, "******************* TX-CRP EOP, MPS oder Timeout" ); debug_I( tp->RETRY, 10 ); debug_S("\n");
			if( RETRY3() )
			{ SetModem300( tp->bKanal, TX_HALF_DUPLEX, 1 );
			  if( tp->LASTDOC ) sendEOP( tp );
			  else		    sendMPS( tp );
			  tp->State   = TX_STATE_8;
			  break;
			}
/*--------------------- Nach 3 maligem Versuch ------------------------*/
			DCN_Abbau( ErrRemoteErr, tp );
			break;
	  case RTP    : case RTP0 :
   debug_KS( tp->bKanal, "RTP\n" );
			NCPDsetPages( tp->bKanal, ++tp->SEITEN );  tp->PPSblocks = 0;
			if( tp->LASTDOC ) DCN_Abbau( 0, tp );
			else
			{ tp->RETRY    = 0;
			  tp->FallBack = getFallBack( tp );
			  ModiSetzen( 0, tp );
			}
			break;
	  case RTN    : case RTN0 :
   debug_KS( tp->bKanal, "TX-RTN\n" );
			NCPDsetPages( tp->bKanal, ++tp->SEITEN );  tp->PPSblocks = 0;
			setINFO ( tp->bKanal , ErrRemoteQual );
			if( markBadPage( tp->bKanal, tp->SEITEN ) || tp->LASTDOC )
				 DCN_Abbau( ErrRemoteQual, tp );
			else
			{ tp->RETRY    = 0;
			  tp->FallBack = getFallBack( tp );
			  ModiSetzen( 0, tp );
			}
			break;
	  case PIP    : case PIP0 :
   debug_KS( tp->bKanal, "TX-PIP\n" );
			NCPDsetPages( tp->bKanal, ++tp->SEITEN );  tp->PPSblocks = 0;
			if( tp->LASTDOC ) DCN_Abbau( 0, tp );
			else
			{ FAX1_SetTimer  ( 40, M_TIMER1, tp );
			  tp->State = TX_PIP;
			}
			break;
	  case PIN    : case PIN0 :
   debug_KS( tp->bKanal, "TX-PIN\n" );
			NCPDsetPages( tp->bKanal, ++tp->SEITEN );  tp->PPSblocks = 0;
			setINFO ( tp->bKanal, ErrRemoteQual );
			if( markBadPage( tp->bKanal, tp->SEITEN ) || tp->LASTDOC )
			      DCN_Abbau( ErrRemoteQual, tp );
			else
			{ FAX1_SetTimer  ( 40, M_TIMER1, tp );
			  tp->State = TX_PIN;
			}
			break;
	  case DCN    : case DCN0 :
   debug_KS( tp->bKanal, "TX-DCN\n" );
			if( tp->LASTDOC ) tp->DCNsended = 1;
			AbbauEnde( tp->bKanal  );
			break;
	  case EOP : case EOP0	:
	  case EOM    : case EOM0 :
	  case MPS : case MPS0	:
		debug_KS( tp->bKanal, "ECHO1 !!!!\n" );
		FAX1_SetTimer( 5, M_TIMER4, tp ); /* 3 Sek !! */
		SetModem300( tp->bKanal, RX_HALF_DUPLEX, 1 );
		tp->State   = TX_STATE_9;
		break;
	  case PPR : case PPR0	:
		if( NCPDactECM( tp->bKanal) )
		{ 
		  if( !tp->useV34 ) tp->PPRcount++;

		  if( tp->PPRcount > 3 )
		  { tp->PPRcount = 0;
		    if( --tp->FallBack >= 0 ) CTCModiSetzen( tp );
			else
			{ SetModem300( tp->bKanal, TX_HALF_DUPLEX, 1 );
			  debug_S( "4xPPR -> CTC" );
			  sendEOR_EOP( tp );
			  tp->State = TX_STATE_8;
			}
			break;	    
		  }
		  memcpy( tp->PPRdata, CMDbuff + 3, 32 );
#ifdef FDEBUG
{ char s[100];
sprintf( s,"%02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x\n",	
	tp->PPRdata[0], tp->PPRdata[1],tp->PPRdata[2],tp->PPRdata[3],tp->PPRdata[4], tp->PPRdata[5],tp->PPRdata[6],tp->PPRdata[7],tp->PPRdata[8], tp->PPRdata[9],tp->PPRdata[10],tp->PPRdata[11],tp->PPRdata[12], tp->PPRdata[13],tp->PPRdata[14],tp->PPRdata[15] );
debug_S( s );
sprintf( s,"%02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x\n",	
	tp->PPRdata[16], tp->PPRdata[17],tp->PPRdata[18],tp->PPRdata[19],tp->PPRdata[20], tp->PPRdata[21],tp->PPRdata[22],tp->PPRdata[23],tp->PPRdata[24], tp->PPRdata[25],tp->PPRdata[26],tp->PPRdata[27],tp->PPRdata[28], tp->PPRdata[29],tp->PPRdata[30],tp->PPRdata[31] );
debug_S( s );
}
#endif
		  tp->SetActualBaud( tp->bKanal, TX_HALF_DUPLEX, 0 );
		  txFaxRTCcont( tp, M_INIT_PPR  );
		  tp->State = TX_STATE_7;
		} else
		{ debug_S( "PPR und kein ECM !!" );
		  DCN_Abbau( ErrNoRemoteFax, tp );
		}
		break;
	  case RNR: case RNR0:
		 if( !FAX2_TimerSet(tp ) )
		 { FAX2_SetTimer( 60, M_TIMER1, tp ); /* 60 Sek !! */
		    debug_S( "RNR mi Timer !!!!" );
		 } else 
		 { debug_S( "RNR !!!!" );
		 }
		if( NCPDactECM( tp->bKanal))
		{ SetModem300( tp->bKanal, TX_HALF_DUPLEX, 1 );
		  sendRR( tp );
		  tp->State = TX_STATE_8;
		} else
		{ debug_S( "RNR und kein ECM !!" );
		  DCN_Abbau( ErrNoRemoteFax, tp );
		}
		break;
	  case ERR: case ERR0	:
		debug_S( "ERR !!!!" );
		DCN_Abbau( ErrNoRemoteFax, tp );
		break;
	  default     :
#ifdef FDEBUG
{  char s[100]; sprintf(s, "TX3a ??? CMD 0x%02x\n", CMD ); debug_KS( tp->bKanal, s );}
#endif
			DCN_Abbau( ErrNoRemoteFax, tp );
			break;
	}
}
/*=====================================================================*\
	Warten auf Bedienereingriff auf Gegenseite
\*=====================================================================*/
static	void	TX_PIP	      ( T30PARAMS *tp )
{
	unsigned char	CMDbuff[ CMDSIZE ];
	int	CMD = 0, length, rv;
	int msg = CheckTimer( tp );

/*---------------------------------------------------------------------*/
	if( msg == M_TIMER1 )
	{
	  if( CMDinprogress( tp->bKanal ) )
	  { FAX1_SetTimer  ( 1, M_TIMER1, tp );
debug_KS( tp->bKanal, "CMDinProgress in TX_PIP\n" );
	    return;
	  }
	}
	else if( ( CMD = getCommand( tp->bKanal, CMDbuff, &length ) ) < 0 )
		return;

/*---------------------------------------------------------------------*/
	FAX1_StopTimer( tp );
	switch( CMD )
	{
	  case NSF :
  		checkNSF( tp, CMDbuff );
#ifdef FDEBUG
{ char s[100]; sprintf( s, "NSF int TX-PIP LastDoc = %d\n", tp->LASTDOC );  debug_KS( tp->bKanal, s );}
#endif
	  case CSI :
#ifdef FDEBUG
{ char s[100]; sprintf( s, "CSI int TX-PIP LastDoc = %d\n", tp->LASTDOC );
  debug_KS( tp->bKanal, s );
}
#endif
		break;
	  case DIS :
#ifdef FDEBUG
{ char s[100]; sprintf( s, "DIS int TX-PIP LastDoc = %d\n", tp->LASTDOC );
  debug_KS( tp->bKanal, s );
}
#endif
		rv = ModiMerken( tp, CMDbuff + 3 );
		if( rv || RXNotCompatible( tp, 0 ) )
		{ DCN_Abbau( ErrRemoteFac, tp );
		  return;
		}
		tp->RETRY    = 0;
		tp->FallBack = getFallBack( tp );
		ModiSetzen( 0, tp );
		break;
	  case M_TIMER1 :
	  default	:
#ifdef FDEBUG
{ char s[100]; sprintf( s, "DEFAULT %02x, TX-PIP LastDoc = %d\n", msg, tp->LASTDOC );
  debug_KS( tp->bKanal, s );
}
#endif
		DCN_Abbau( ErrLocalAbort, tp );
		break;
	}
}
/*=====================================================================*\
	Warten auf Bedienereingriff auf Gegenseite
\*=====================================================================*/
static	void	TX_PIN	      ( T30PARAMS *tp )
{
	unsigned char	CMDbuff[ CMDSIZE ];
	int	CMD, length, rv;
	int msg = CheckTimer( tp );

/*---------------------------------------------------------------------*/
	if( msg == M_TIMER1 ) CMD = msg;
	else if( ( CMD = getCommand( tp->bKanal, CMDbuff, &length ) ) < 0 )
		return;
	FAX1_StopTimer( tp );

	switch( CMD )
	{
	  case DIS :
		rv = ModiMerken( tp, CMDbuff + 3 );
		if( rv || RXNotCompatible( tp, 0 ) )
		{ DCN_Abbau( ErrRemoteFac, tp );
		  return;
		}
		if( tp->LASTDOC ) DCN_Abbau( ErrLocalAbort, tp );
		else
		{ tp->RETRY    = 0;
		  tp->FallBack = getFallBack( tp );
		  ModiSetzen( 0, tp );
		}
		break;
	  case M_TIMER1 :
	  default	:
		DCN_Abbau( ErrLocalAbort, tp );
		break;
	}
}
/*=====================================================================*\
\*=====================================================================*/
static int  BestimmeUebertragungsRate( T30PARAMS *tp )
{
	int ub, fb;

/*---------------------------------------------------------------------*/
	fb = SPEEDS[ tp->FallBack ]; /* 2400.. 14400*/
#ifdef FDEBUG
CA_PRINTF( ">>> ako >>>>> fb --- %d", fb );
#endif

#ifdef RD_64KBxxxxxx
	if( NCPDremoteIsAVMcontroller(tp->bKanal) )
	{
	} 
	else 
	{	
		if( fb > 14400 ) fb = 14400;
		if( tp->FallBack > FALLBACK14 ) tp->FallBack = FALLBACK14;
		debug_KS( tp->bKanal, "Gegenstelle kein AVM Controller --> kein 64000********************\n" );
	}

#endif
	ub = NCPDs[ tp->bKanal ].max_speed;
	if( !ub ) ub = fb;
#ifdef FDEBUG
{ char s[100]; sprintf( s, "UserSpeed %d FB %d\n", ub, fb ); debug_KS( tp->bKanal, s );
}
#endif

#ifdef FAXGSM
	if( ub < fb )
	  switch( ub  )
	  { case  2400 : fb =  2400; tp->FallBack = 0;
			 debug_KS( tp->bKanal, "MAXSPEED ->2400 Baud\n" );
			 break;
	    case  4800 : fb =  4800; tp->FallBack = 1;
			 debug_KS( tp->bKanal, "MAXSPEED ->4800 Baud\n" );
			 break;
	    default    :
	    case  7200 :
	    case  9600 : fb =  9600; tp->FallBack = 3; break;
	  }
#else
	if( ub < fb )
	  switch( ub  )
	  { case  2400 : fb =  2400; tp->FallBack = 1; break;
	    case  4800 : fb =  4800; tp->FallBack = 3; break;
	    case  7200 : fb =  7200; tp->FallBack = 5; break;
	    case  9600 : fb =  9600; tp->FallBack = 7; break;
	    case 14400 :
	    default    : fb = 14400; tp->FallBack = 9; break;
	  }
#endif

/*----- Modemkern -----------------------------------------------------*/
    tp->ECMmaxStartFlags = 600; /* 200 ms +- 100 */
	switch( fb  )
	{ case	2400 :
			tp->SetActualBaud = SetModem2400;
			tp->minBits	  = tp->minBits / 4;
			if( !tp->useV34 ) NCPDsetBaudRate(tp->bKanal, 2400 );
			debug_KS( tp->bKanal, "tx2400 Baud\n" );
			tp->ECMmaxStartFlags = 60; /* 200 ms +- 100 */
#ifdef FAXGSM
			tp->RX300BYTES	  = 4;
#endif
			return nB2400;
			break;
	  case	4800 :	tp->SetActualBaud = SetModem4800;
			tp->minBits	  = tp->minBits / 2;
#ifdef FAXGSM
			tp->RX300BYTES	  = 8;
#endif
			if( !tp->useV34 ) NCPDsetBaudRate(tp->bKanal, 4800 );
			debug_KS( tp->bKanal, "tx4800 Baud\n" );
			tp->ECMmaxStartFlags = 120; /* 200 ms +- 100 */
			return nB4800;
			break;
	  case	7200 :
		    tp->ECMmaxStartFlags = 180; /* 200 ms +- 100 */
#ifndef FAXGSM
			tp->SetActualBaud = SetModem7200;
			tp->minBits	  = ( 3 * tp->minBits ) / 4;
			if( !tp->useV34 ) NCPDsetBaudRate(tp->bKanal, 7200 );
			debug_KS( tp->bKanal, "tx7200 Baud\n" );
			return nB7200;
			break;
#else
	  default:
#endif
	  case	9600 :	tp->SetActualBaud = SetModem9600;
			if( !tp->useV34 ) NCPDsetBaudRate(tp->bKanal, 9600 );
			tp->ECMmaxStartFlags = 280; /* 200 ms +- 100 */
#ifdef FAXGSM
			tp->RX300BYTES	  = 16;
#endif
			debug_KS( tp->bKanal, "tx9600 Baud\n" );
			return nB9600;
			break;
#ifndef FAXGSM
#ifdef RD_64KB
		case 64000 :
			tp->ECMmaxStartFlags = 2400; /* 200 ms +- 100 */
			tp->SetActualBaud = SetModem64kb;
			tp->minBits	  = ( 3 * tp->minBits ) / 2;
			if( !tp->useV34 ) NCPDsetBaudRate( tp->bKanal, 64000 );
			debug_KS( tp->bKanal, "tx64000 Baud\n" );
			return nB64000;
			break;
#endif
	  default    :	
#ifdef FDEBUG
			CA_PRINTF( "DEFAULT %d --> 14400 Baud", fb );
#endif
	  case 14400 :
			tp->ECMmaxStartFlags = 300; /* 200 ms +- 100 */
#ifdef RD_B1
			if( RD_DEVID < 100 ) tp->ECMmaxStartFlags = 600; 
#endif
			tp->SetActualBaud = SetModem14400;
			tp->minBits	  = ( 3 * tp->minBits ) / 2;
			if( !tp->useV34 ) NCPDsetBaudRate( tp->bKanal, 14400 );
			debug_KS( tp->bKanal, "tx14400 Baud\n" );
			return nB14400;
			break;
#endif
	}
}
/*=====================================================================*\
\*=====================================================================*/
static	void	ModiSetzen    ( int timer, T30PARAMS *tp )
{
	FAX1_StopTimer( tp );
	if( !tp->bActivated )
	{ ResetModem( tp->bKanal );
	  tp->bActivated = 1;
	  Analog_Activated( tp->bKanal );
	  txFaxInit( tp, M_INIT );
	  BestimmeUebertragungsRate( tp );
	  FAX1_SetTimer( 5, M_TIMER1, tp );
	  tp->State = TX_FaxStart;
	  return;
	}

/*---------------------------------------------------------------------*/
	if( timer )  tp->State = WaitForSignalDown;
	else	     tp->State = ModiSetzen1;
}
/*=====================================================================*\
	Warten auf 1. Seitenheader bei SFF
\*=====================================================================*/
static	void	TX_FaxStart	( T30PARAMS *tp )
{
	int msg = CheckTimer( tp );
	if( msg == M_TIMER1 )
	{ debug_KS( tp->bKanal, "TX-TIMEOUT-DataUnderRun\n" );
	  DCN_Abbau( ErrTXDataUnderRun, tp );
	}
	else if( !txFaxInit( tp, 0 ) )
	{
	  debug_KS( tp-> bKanal, "FAX-INIT-DONE\n" );
debug_KS( tp->bKanal, "FAXSTART -> sender PH_AKT_IND\n");
	  if( NCPDs[ tp->bKanal ].format == JPEG_FORMAT )
	  { if( NCPDremJPEG( tp->bKanal ) /* && NCPDuseJPEG( tp->bKanal ) */ ) debug_S( "Sende JPEG !!!!!!!!!\n" );
		else
		{ debug_S( "JPEG found aber Gegenstelle kanns nicht !!!\n" );
		  DCN_Abbau( ErrRemoteNotSupp, tp );
		  return;
		}
		NCPDactJPEG( tp->bKanal ) = 1;
	  }
	  ModiSetzen( 0, tp );
	}
}
/*=====================================================================*\
	Warten bis Carrier down
\*=====================================================================*/
static	void	WaitForSignalDown     ( T30PARAMS *tp )
{
	if( !CARRIER( tp->bKanal ) )  ModiSetzen( 0, tp );
}
/*=====================================================================*\
	Baudrate und sonstige Parameter setzen
	TSI_DCS setzen
	12000 + 14400 nur wenn REMOTE Extended Modulationssystem
\*=====================================================================*/
static	void	ModiSetzen1   ( T30PARAMS *tp )
{
	int	fine, ms, length, t30Baud;

/*---------------------------------------------------------------------*/
	FAX1_StopTimer( tp );

/*----- Anpassung an Remotefacilities !!!!!!!!!!! ---------------------*/
	fine = NCPDgetResolution( tp->bKanal );
	if( fine && !tp->RemoteFine ) fine = 0;
	NCPDsetResolution( tp->bKanal, fine );

	switch( tp->RemoteLineMS )
	{ case 1 : ms = T_40;			break;
	  case 2 : ms = T_10;			break;
	  case 4 : ms = T_5;			break;
	  case 3 : ms = fine ? T_5  : T_10;	break;
	  case 6 : ms = fine ? T_10 : T_20;	break;
	  case 5 : ms = fine ? T_20 : T_40;	break;
	  case 7 : ms = T_0;			break;
	  default :
	  case 0 : ms = T_20;			break;
	}
#ifdef FDEBUG
{ char s[100];
  sprintf( s, "MS(0x%02x -> 0x%02x)\n", tp->RemoteLineMS, ms );
  debug_KS( tp->bKanal, s );
}
#endif
/*----- minimale Anzahl von Bits / Zeile bzgl 9.600 Baud --------------*/
	switch( ms )
	{ case T_0  : tp->minBits =   0; debug_S( "T 0" );  break;
	  case T_5  : tp->minBits =  48; debug_S( "T 5" );  break;
	  case T_10 : tp->minBits =  96; debug_S( "T 10" ); break;
	  case T_20 : tp->minBits = 192; debug_S( "T 20" ); break;
	  case T_40 : tp->minBits = 384; debug_S( "T 40" ); break;
	}

/*---------------------------------------------------------------------*/
	switch( tp->RemoteHeight & 0x03 )
	{ case L_A4	   :
	  case L_B4	   : length = L_A4;	   break;
	  case L_UNLIMITED :
	  default	   : length = L_UNLIMITED; break;
	}

/*---------------------------------------------------------------------*/
	t30Baud = BestimmeUebertragungsRate( tp );

/*----- TSI DCS -------------------------------------------------------*/
	SetModem300( tp->bKanal, TX_HALF_DUPLEX, 1 );
#ifdef RD_64KB
	if( NCPDremoteIsAVMcontroller(tp->bKanal) )
	{
		debug_KS( tp->bKanal, "NSF senden\n" );
		sendNSF( tp );
	} 
	else debug_KS(  tp->bKanal, "KEIN NSF senden !!!");
#endif


	sendTSI( tp );

#ifndef JBIG_T85
	NCPDremJBIG( tp->bKanal ) = 0;
#endif
	sendDCS( tp, t30Baud, fine, W_A4, length, ms );
	tp->State = TX_STATE_3;
}
/*=====================================================================*\
\*=====================================================================*/
static	void	TX_WAIT_CTR	( T30PARAMS *tp )
{
	unsigned char	CMDbuff[ CMDSIZE ];
	int	CMD, length;
	int msg = CheckTimer( tp );

/*---------------------------------------------------------------------*/
	if( msg == M_TIMER4 )
	{ if( CMDinprogress( tp->bKanal ) )
	  { FAX1_SetTimer( 1, M_TIMER4, tp );
debug_KS( tp->bKanal, "CMDinProgress in WAITCTR\n" );
	    return;
	  }
	  CMD = msg;
	}
	else if( ( CMD = getCommand( tp->bKanal, CMDbuff, &length ) ) < 0 )
		return;

/*---------------------------------------------------------------------*/
	switch( CMD )
	{ case CTR    : case CTR0 :
   debug_KS( tp->bKanal, "rCTR -> reSende Fax\n" );
			tp->SetActualBaud( tp->bKanal, TX_HALF_DUPLEX, 0 );
			txFaxRTCcont( tp, M_INIT_PPR  );
			FAX1_StopTimer( tp );
			tp->State = TX_STATE_7;
			break;
	  default  : 
#ifdef FDEBUG
		  { char s[50]; sprintf( s, "TX- ??? CMD %x\n", CMD ); debug_S( s );
		  }
#endif
			DCN_Abbau( ErrNoRemoteFax, tp );
			break;
	}
}
/*=====================================================================*\
\*=====================================================================*/
static	void	TX_WAIT_CTC	( T30PARAMS *tp )
{
	if( !txWorking( tp->bKanal ) )
	{
      debug_KS( tp->bKanal, "CTC done\n" );
	  tp->State = TX_WAIT_CTR;
#ifdef FAXGSM
	  FAX1_SetTimer( 6, M_TIMER4, tp ); /* 3 + 1.5	war 6 !!!*/
#else
	  FAX1_SetTimer( 3, M_TIMER4, tp ); /* 5 !!!*/
#endif
	  SetModem300( tp->bKanal, RX_HALF_DUPLEX, 1 );
	}
}
/*=====================================================================*\
\*=====================================================================*/
static	void	CTCModiSetzen	( T30PARAMS *tp )
{
	int	t30Baud;

	FAX1_StopTimer( tp );
	t30Baud = BestimmeUebertragungsRate( tp );
	SetModem300( tp->bKanal, TX_HALF_DUPLEX, 1 );
	sendCTC( tp, t30Baud );
	tp->State = TX_WAIT_CTC;
}
/*=====================================================================*\
	Übergang von TX300 nach TX_FallBack
	mind. 75 msec Ruhe vor Modem umschalten
\*=====================================================================*/
static	void	TX_STATE_3	( T30PARAMS *tp )
{
	if( !txWorking( tp->bKanal ) )
	{
#ifdef FAXGSM

	  tp->TX300BYTES = tp->RX300BYTES;
#else
	  SetModemTonal( tp->bKanal, TX_HALF_DUPLEX );
#endif
	  ruhe( tp, 75 ); /*75*/
	  tp->State = TX_STATE_4;
	}
}
/*=====================================================================*\
	Training nach 75 msec Ruhe
\*=====================================================================*/
static	void	TX_STATE_4	( T30PARAMS *tp )
{
	if( !ruheCont( tp ) )
	{
  debug_KS( tp->bKanal, "TX-Train\n" );
	  tp->SetActualBaud( tp->bKanal, TX_HALF_DUPLEX_TCF, 0 );
	  tp->State   = TX_STATE_5;
	}
}
/*=====================================================================*\
	Nicht Kompatibel wenn kein g3 Empfang
	oder Height unzulässig
\*=====================================================================*/
static	int	RXNotCompatible( T30PARAMS *tp, int poll )
{
	if(( tp->RemoteHeight & 0x03 ) == 0x03 ) return( 1 );
/* Telegra TestCase AFSK-BD3 funktioniert dann nicht !!!
	if( !poll && !tp->RemoteRecvG3 ) return( 2 );
*/
	return( 0 );
}
/*=====================================================================*\
	Übergang von Faxsempfang -> Senden
\*=====================================================================*/
void	startPassivePolling	( T30PARAMS *tp, int CEDrcvd )
{
debug_S( "------ Passive Polling ---------\n" );
#ifndef FAXGSM
	init96Tabs();
#endif
	STATES[ tp->bKanal ] = SENDFAX;
	NCPDsetPollBit( tp->bKanal );
	if( CEDrcvd )
	{
	  SetModem300( tp->bKanal, RX_HALF_DUPLEX, 1 );
	  tp->State = TX_STATE_2;
	  FAX1_SetTimer( 90, M_TIMER1, tp ); /* 35 POLLING */
	  FAX2_SetTimer(  3, M_TIMER4, tp );

	} else
	{ tp->FallBack = getFallBack( tp );
	  ModiSetzen( 0, tp );
	}
}
/*=====================================================================*\
	Nach DTC auf letztes T30 CMD warten
\*=====================================================================*/
static	void	WaitForCMDsAfterDTC	( T30PARAMS *tp )
{
	unsigned char	CMDbuff[ CMDSIZE ];
	int		CMD, length;
	int		msg = CheckTimer( tp );

	if( msg == M_TIMER4 )
	{
debug_KS( tp->bKanal, "Sender TIMER STATE_2\n" );
	/*--- Bereits flags oder Daten erhalten !!---------------------*/
	  if( CMDinprogress( tp->bKanal ) )
	  { FAX2_SetTimer( 1, M_TIMER4, tp );
debug_KS( tp->bKanal, "CMDinProgress\n" );
	  }
	  else	ModiSetzen( 0, tp );
	  return;
	}

/*---------------------------------------------------------------------*/
	if( ( CMD = getCommand( tp->bKanal, CMDbuff, &length ) ) < 0 )
		return;

	switch( CMD )
	{ case NSF : case NSC :
  debug_KS( tp->bKanal, "rNSF\n" );
		checkNSF( tp, CMDbuff );
		break;
	  case CSI : case CIG :
		KennungMerken( tp->bKanal, CMDbuff + 3 );
  debug_KS( tp->bKanal, CMD == CSI ? "rCSI\n" : "rCIG\n" );
		break;
	}
	if( CMDbuff[1] == CONTROL1 ) ModiSetzen( 0, tp );
}
/*=====================================================================*\
\*=====================================================================*/
#ifdef RD_V34
static	void	 TX_START_V8	( T30PARAMS *tp )
{
	SetModemV8( tp->bKanal,	0, /* Receiver */
							1, /* V34	*/
							1, /* V17	*/
							1, /* V29	*/
							1, /* V27ter*/
							NCPDtxPolling( tp->bKanal ));
	debug_S( "SetModemV8 fertig--> ENDEV8" );
	FAX2_SetTimer( 35, M_TIMER1, tp ); /* 10 -- wg. CeBit Fax */
	tp->State = TX_ENDE_V8;
}
/*=====================================================================*\
\*=====================================================================*/
static	void	 TX_ENDE_V8	( T30PARAMS *tp )
{

/*----- Nach 10 sec kein V8 ?? ----------------------------------------*/
	if( CheckTimer( tp ) == M_TIMER1 )
	{ debug_KS( tp->bKanal, "TIMEOUT-INIT V.8" );
		FAX1_SetTimer( 70, M_TIMER1, tp ); /* 35 POLLING */
		tp->State      = TX_STATE_1;
		tp->UsedPromille = RES_STDFAX,
		RX_FUNK[tp->bKanal] = NULL; TX_FUNK[tp->bKanal]  = NULL;
		SetModemTonal( tp->bKanal, TX_HALF_DUPLEX );
tp->useV8 = 0;
tp->useV34 = 0;
		sendCNG( tp );
		debug_S( "Von Vorne nochmal !!" );
		return;
/*	DCN0_Abbau( ErrNoRemoteFax, tp );
*/
	}

/*---------------------------------------------------------------------*/
	if( !V8_BUSY( tp->bKanal ))
	{ 
#ifdef FDEBUG
	char s[100 ];	  sprintf( s, "V8 fertig -> V34 %d\n", tp->useV34 ); debug_KS( tp->bKanal, s );
#endif
	  
	  if( tp->useV34 )
	  { //SetModemV34( tp->bKanal, 1 );
		tp->State = TX_V34TRAINING;
	  
	  } else
	  {  tp->useV8 = 0;
		FAX1_SetTimer( 70, M_TIMER1, tp ); /* 35 POLLING */
		tp->State      = TX_STATE_1;
		tp->UsedPromille = RES_STDFAX;
		SetModemTonal( tp->bKanal, TX_HALF_DUPLEX );
		sendCNG( tp );
		debug_S( "Von Vorne nochmal !!" );
	  }
	}
}
/*=====================================================================*\
\*=====================================================================*/
static	void	 TX_V34TRAINING	( T30PARAMS *tp )
{
	int msg = CheckTimer( tp );

/*----- Nach 10 sec kein ControlChannel -------------------------------*/
	if( msg == M_TIMER1 )
	{ debug_KS( tp->bKanal, "TIMEOUT-INIT V.34" );
	  DCN0_Abbau( ErrNoRemoteFax, tp );
	}

/*---------------------------------------------------------------------*/
	if( CONTROL_CHANNEL_READY( tp->bKanal ))
	{ 
		debug_S( "V34 Ready to Send\n" );
	  SetModem300( tp->bKanal, RX_HALF_DUPLEX, 1 );
	  tp->State = TX_STATE_2;
	  FAX2_SetTimer( 5, M_TIMER4, tp );

	}
}
#endif
