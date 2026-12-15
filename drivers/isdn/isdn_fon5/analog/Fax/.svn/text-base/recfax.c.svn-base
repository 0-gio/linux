/*=====================================================================*\
	Fax G3 Empfänger
\*=====================================================================*/
#include <stdio.h>
#include <string.h>
#include "hdlc.h"
#include "faxcapi.h"
#include "modkerne.h"
#include "t30.h"
#include "fdebug.h"
#include "sff.h"
#include "ncps.h"
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
#if defined( FAXGSM )
#define MAX_RX_BAUDRATE  nRX_9600
#else
#define MAX_RX_BAUDRATE  nRX_14400
#endif

#ifdef RD_FRITZ
#define MAXTODO	10
#else
#define MAXTODO	41
#endif
/*---------------------------------------------------------------------*/
/*----- PROTOTYPES ----------------------------------------------------*/
/*---------------------------------------------------------------------*/
#ifndef FAXGSM
extern	int   GetCardVersion  ( void );
static	void  RX_STATE_0	( T30PARAMS *tp );
static	void  WaitCarrier	( T30PARAMS *tp );
static	void  WAIT_CNG_CED	( T30PARAMS *tp );
static	void  RX_FINISH_RNR	( T30PARAMS *tp );

#ifdef RD_V34
static	void  RX_ENDE_V8	( T30PARAMS *tp );
static	void  RX_V34TRAINING( T30PARAMS *tp );
#endif

#endif
static	void  RX_STATE_1	( T30PARAMS *tp );
static	void  RX_STATE_2	( T30PARAMS *tp );
static	void  RX_STATE_3	( T30PARAMS *tp );
static	void  RX_STATE_4	( T30PARAMS *tp );
static	void  RX_STATE_5	( T30PARAMS *tp );
static	void  RX_STATE_7	( T30PARAMS *tp );
static	void  RX_ENDE		( T30PARAMS *tp );
static	void  RX_ENDE1		( T30PARAMS *tp );
static	void  RX_WAIT_CMD	( T30PARAMS *tp );
static	void  RX_WAIT_CFR	( T30PARAMS *tp );
static	void  RX_CFRtraining(  T30PARAMS *tp );
static	void  RX_WAIT_AFTER_EOM ( T30PARAMS *tp );
static	void  sendPageConf	( T30PARAMS *tp, int mps );
static	void  sendCSIDIS_CIGDTC ( T30PARAMS *tp );

#ifdef RD_B1
#define	B1_2KANALCHECK() {if( STATES[0] && STATES[1]  && RD_DEVID < 100 ){ DCN0_Abbau( ErrLineBroken, tp ); return; }}
#else
#define	B1_2KANALCHECK();
#endif
/*=====================================================================*\
\*=====================================================================*/
static	int	MaxSpeedPossible  ( void )
{

/*---------------------------------------------------------------------*/
#if defined( FAXGSM )
	if( E1_GetFaxSpeed() == 4800 )	return	nRX_4800;
	return( nRX_9600 );

/*---------------------------------------------------------------------*/
#elif  defined( RD_B1 )
	if( !GetCardVersion() )
	{
debug_S( "rxMAX 4800 wegen B1 V1.4\n" );
	 return nRX_4800;
	}
	if( RD_DEVID > 200 )
	{ debug_S( "rxMAX 14400 auf B1 mit STRONG Tea" );
	  return nRX_14400;
	}
	debug_S( "rxMAX 9600 auf B1 odr GSM\n" );
	return nRX_9600;
#else
	debug_S( "rxMAX 14400 auf nicht B1 und GSM\n" );
	return( nRX_14400 );
#endif
}
/*=====================================================================*\
\*=====================================================================*/
void	RECEIVEFAX	( int msg, T30PARAMS *tp )
{
	if( !tp ) return;

	switch( msg )
	{ case	M_INIT :
		tp->called		= 1;
		tp->bActivated	= 0;
		tp->rxFCSfehler = 0;
		tp->ECMframe	= 0;
		tp->PPScmd		= 0xff;
		NCPDsetResolution( tp->bKanal, 0 );
#ifdef RD_B1
		if( !GetCardVersion() )
		{
			debug_S( "INIT B1 V1.4\n" );
			NCPDs[ tp->bKanal ].useECM  =
			NCPDs[ tp->bKanal ].use2D   =
			NCPDs[ tp->bKanal ].useT6   =
			NCPDs[ tp->bKanal ].useJBIG =
			NCPDs[ tp->bKanal ].useJPEG = 0;
		}
#endif
		SQDataQinit(tp);

#ifdef FAXGSM
		tp->State = RX_STATE_1;
		FAX3_SetTimer( 15, M_TIMER3, tp );
#else
		DataQinit( tp->bKanal );
#ifdef RD_V34
		if( tp->useV8 )
		{ SetModemV8( tp->bKanal,	1, /* Receiver */
									1, /* V34	   */
									1, /* V17	   */
									1, /* V29	   */
									1, /* V27ter   */
									NCPDrxPolling( tp->bKanal )	);

		  FAX2_SetTimer( 30, M_TIMER1, tp ); /* 10 -- wg. CeBit Fax */
		  tp->State = RX_ENDE_V8;
		  break;
		}
#endif		
/*---------------------------------------------------------------------*/
/*----- ERICHSEN ------------------------------------------------------*/
/*---------------------------------------------------------------------*/
		if( NCPDrxPolling( tp->bKanal ))
		{ FAX2_SetTimer( 20, M_TIMER1, tp );
		  SetModemTonal( tp->bKanal, RX_HALF_DUPLEX );
		  tp->State = WAIT_CNG_CED;
debug_KS( tp->bKanal, "CNG-CED\n" );
		} else
#endif
		{ FAX2_SetTimer( 10, M_TIMER1, tp );
		  SetModemTonal( tp->bKanal, TX_HALF_DUPLEX );
		  ruhe( tp, 2000 );
		  tp->State = RX_STATE_0;
		}
debug_KS( tp->bKanal, "M_INIT\n" );
		return;
	  case	M_ABORT :
		if( !tp->rxFAXcompleted )
			SFFpageHeader( tp, 1 );
		DataQinit( tp->bKanal );
		if(( tp->State && !tp->DCNsended ) || tp->PPRgesendet )
		{ 
#ifdef FDEBUG
			CA_PRINTF( "State %s DCNsended %d PPRsendet %d\n", 
				tp->State ? "OK" : "FINI", tp->DCNsended, tp->PPRgesendet );
#endif
			setINFO( tp->bKanal, ErrLineBroken );
		}
	
debug_KS( tp->bKanal, " Reveiver-ABORTed\n" );
		return;
	}
	if( tp->State ) tp->State( tp );
}
/*=====================================================================*\
\*=====================================================================*/
#ifndef FAXGSM
static	void	 WAIT_CNG_CED	( T30PARAMS *tp )
{
	int msg = CheckTimer( tp );

/*----- Nach 20 sec kein CNG-CED -------------------------------------*/
	if( msg == M_TIMER1 )
	{ FAX2_SetTimer( 2, M_TIMER1, tp );
	  debug_KS( tp->bKanal, "TIMEOUT-CNG-CED" );
	  SetModemTonal( tp->bKanal, TX_HALF_DUPLEX );
	  ruhe( tp, 10 );
	  tp->State = RX_STATE_0;
	  return;
	}

/*---------------------------------------------------------------------*/
	if( RX_CED( tp-> bKanal ))
	{ debug_S( "rxCED !!!\n" );
	  startPassivePolling( tp, 1 );
	  return;
	}
	if( RX_CNG( tp-> bKanal ))
	{ FAX2_SetTimer( 2, M_TIMER1, tp );
	  SetModemTonal( tp->bKanal, TX_HALF_DUPLEX );
	  ruhe( tp, 10 );
	  tp->State = RX_STATE_0;
	  debug_S( "rxCNG !!!\n" );
	}
}
/*=====================================================================*\
\*=====================================================================*/
#ifdef RD_V34
static	void	 RX_ENDE_V8	( T30PARAMS *tp )
{
	int msg = CheckTimer( tp );

/*----- Nach 10 sec kein V8 ?? ----------------------------------------*/
	if( msg == M_TIMER1 )
	{ debug_KS( tp->bKanal, "TIMEOUT-INIT V.8" );
	  DCN0_Abbau( ErrNoRemoteFax, tp );
	}

/*---------------------------------------------------------------------*/
	if( !V8_BUSY( tp->bKanal ))
	{ 
#ifdef FDEBUG
	char s[100 ];	  sprintf( s, "V8 fertig -> V34 %d\n", tp->useV34 ); debug_KS( tp->bKanal, s );
#endif
	  
	  if( tp->useV34 )
	  { //SetModemV34( tp->bKanal, 1 );
		tp->State = RX_V34TRAINING;
	  
	  } else
	  { tp->useV8 = 0;
		tp->UsedPromille = RES_STDFAX;
		sendCSIDIS_CIGDTC( tp );
	    tp->State = RX_STATE_2;
		FAX2_SetTimer( 35, M_TIMER1, tp );	/* 35 wegen POLLING */
		debug_S( "Von Vorne nochmal !!" );
	  }
	}
}
/*=====================================================================*\
\*=====================================================================*/
static	void	 RX_V34TRAINING	( T30PARAMS *tp )
{
	int msg = CheckTimer( tp );

/*----- Nach 10 sec kein V8 ?? ----------------------------------------*/
	if( msg == M_TIMER1 )
	{ debug_KS( tp->bKanal, "TIMEOUT-INIT V.34" );
	  DCN0_Abbau( ErrNoRemoteFax, tp );
	}

/*---------------------------------------------------------------------*/
	if( CONTROL_CHANNEL_READY( tp->bKanal ))
	{ 
#ifdef FDEBUG
	char s[100 ];	  sprintf( s, "V34 Ready to Send\n" );	  debug_S( s );
#endif
		sendCSIDIS_CIGDTC( tp );
	    tp->State = RX_STATE_2;
		FAX2_SetTimer( 35, M_TIMER1, tp );	/* 35 wegen POLLING */
		debug_S( "Jetzt gehts aber los!!" );
/*	  DCN0_Abbau( ErrNoRemoteFax, tp ); */
 
	}
}
#endif
/*=====================================================================*\
\*=====================================================================*/
static	void	 RX_STATE_0	 ( T30PARAMS *tp )
{
	int msg = CheckTimer( tp );

/*----- Nach 10 sec kein Ruhe raus ------------------------------------*/
	if( msg == M_TIMER1 )
	{ debug_KS( tp->bKanal, "TIMEOUT-INIT" );
	  DCN0_Abbau( ErrNoRemoteFax, tp );
	}

	if( !ruheCont( tp ) )
	{ SetModemTonal( tp->bKanal, TX_HALF_DUPLEX );
	  tp->RETRY  = 0;
debug_KS( tp->bKanal, "--> SEND CED\n" );
	  sendCED( tp, 1 );
	  tp->State  = RX_STATE_1;
	  FAX2_SetTimer( 90, M_TIMER1, tp );	/* 35 wegen POLLING */
	}
}
#endif
/*=====================================================================*\
	Übergang von TXtonal -> TX300
	CSI / DIS senden
\*=====================================================================*/
static	void	 RX_STATE_1	 ( T30PARAMS *tp )
{
	int msg = CheckTimer( tp );

#ifdef FAXGSM
/*----- Kein Sync -----------------------------------------------------*/
	if( msg == M_TIMER3 )
	{ debug_S( "no sync in State 0\n" );
	  DCN_Abbau( ErrRemoteErr, tp );
	  return;
	}
/*---------------------------------------------------------------------*/
	if( tp->SyncBitsOK  )
	{ FAX3_StopTimer( tp );
	  FAX2_SetTimer( 90, M_TIMER1, tp );	/* 35 wegen POLLING */

	  SetModem300( tp->bKanal, TX_HALF_DUPLEX, 1 );
	  sendCSI( tp );
	  sendDIS( tp, 1, MAX_RX_BAUDRATE, 1, W_A4, L_UNLIMITED, T_0 );
	  tp->State = RX_STATE_2;
	}
#else
/*----- Sollte nicht vorkommen -> IRQs funktionieren nicht ------------*/
	if( msg == M_TIMER1 )
	{ debug_KS( tp->bKanal, "TIMEOUTCED" );
	  DCN0_Abbau( ErrNoRemoteFax, tp );
	}

/*----- nach CED und 75 msec Pause ------------------------------------*/
	if( !sendCEDcont( tp ) )
	{
	  SetModem300( tp->bKanal, TX_HALF_DUPLEX, 1 );
#ifdef RD_64KB
	  sendNSF( tp );
#endif
	  sendCSI( tp );
	  sendDIS( tp, 1, MaxSpeedPossible(), 1, W_A4, L_UNLIMITED, T_0 );
	  tp->State = RX_STATE_2;
	}
#endif
}
/*=====================================================================*\
	Übergang von TX300 nach RX300
	nach CSI / DIS oder FTT / CFR
\*=====================================================================*/
static	void	 RX_STATE_2	 ( T30PARAMS *tp )
{
	int msg = CheckTimer( tp );

	if( msg == M_TIMER1 )
	{ debug_KS( tp->bKanal, "TIMEOUT1 in state2\n" );
	  DCN0_Abbau( ErrRemoteErr, tp );
	  return;
	}
	if( !txWorking( tp->bKanal ) )
	{ SetModem300( tp->bKanal, RX_HALF_DUPLEX, 1 );
	  
	
	FAX3_SetTimer( 9 /* 3   T38AKOAKOAKOAKOAKOAKOAKOAKO */, M_TIMER3, tp );
debug_S( "STATE2 -> WAIT_CMD\n" );
	  tp->State = RX_WAIT_CMD;
	}
}
/*=====================================================================*\
	Warten auf Command nach CSI / DIS
\*=====================================================================*/
static	void	 RX_WAIT_CMD	 ( T30PARAMS *tp )
{
	int msg = CheckTimer( tp );

/*----- nach 3 sec keine Response -------------------------------------*/
	if( msg == M_TIMER3 )
	{
	  if( CMDinprogress( tp->bKanal ) )
	  { FAX3_SetTimer( 1, M_TIMER3, tp );
debug_KS( tp->bKanal, "CMDinProgress\n" );
	  } else
	  { sendCSIDIS_CIGDTC( tp );
debug_S( "WAIT_CMD -> STATE_2\n" );
	    tp->State = RX_STATE_2;
	  }
	  return;
	}

	if( msg == M_TIMER1 )
	{ debug_KS( tp->bKanal, "TIMEOUT1" );
	  DCN0_Abbau( ErrRemoteErr, tp );
	  return;
	}
/*---------------------------------------------------------------------*/
	if( CMDavailable( tp ) )
	{ FAX3_StopTimer( tp ); /* response rec timer */
debug_S( "WAIT_CMD -> STATE_3\n" );
	  tp->State = RX_STATE_3;
	}
}
/*=====================================================================*\
	MinBits -> Bytes in 13.1 Sek
	Wegen maximales Zeilenl„nge von 13.1 Sek
\*=====================================================================*/
static	void	setBaudParameter	( T30PARAMS *tp )
{
	switch( tp->RemoteMaxSpeed )
	{
#if !defined( FAXGSM )  && !defined( RD_B1 )
	  case nB14400 :
	  case nB14400V33 :
		debug_KS( tp->bKanal, "SETBAUD 14400\n" );
		tp->SetActualBaud = SetModem14400;
		tp->maxBytesPerLine = 23560;
		if( !tp->useV34 ) NCPDsetBaudRate( tp->bKanal, 14400 );
		break;
	  case nB12000 :
	  case nB12000V33 :
		debug_KS( tp->bKanal, "SETBAUD 12000\n" );
		tp->SetActualBaud = SetModem12000;
		tp->maxBytesPerLine = 19630;
		if( !tp->useV34 ) NCPDsetBaudRate( tp->bKanal, 12000 );
		break;
	  case tB9600 :
		debug_KS( tp->bKanal, "SETBAUD 9600 V.17\n" );
		tp->SetActualBaud = SetModemT9600;
		tp->maxBytesPerLine = 15700;
		if( !tp->useV34 ) NCPDsetBaudRate( tp->bKanal, 9600 );
		break;
	  case tB7200 :
		debug_KS( tp->bKanal, "SETBAUD 7200 V.17\n" );
		tp->SetActualBaud = SetModemT7200;
		tp->maxBytesPerLine = 11770;
		if( !tp->useV34 ) NCPDsetBaudRate( tp->bKanal, 7200 );
		break;
#endif
	  case nB9600 :
		debug_KS(  tp->bKanal,"SETBAUD 9600 V.29\n" );
		tp->SetActualBaud = SetModem9600;
		tp->maxBytesPerLine = 15700;
		if( !tp->useV34 ) NCPDsetBaudRate( tp->bKanal, 9600 );
		break;
	  case nB7200 :
		debug_KS( tp->bKanal, "SETBAUD 7200 V.29\n" );
		tp->SetActualBaud = SetModem7200;
		tp->maxBytesPerLine = 11770;
		if( !tp->useV34 ) NCPDsetBaudRate( tp->bKanal, 7200 );
		break;
	  case nB4800 :
		debug_KS( tp->bKanal, "SETBAUD 4800\n" );
		tp->SetActualBaud = SetModem4800;
		tp->maxBytesPerLine = 7840;
		if( !tp->useV34 ) NCPDsetBaudRate( tp->bKanal, 4800 );
		break;
	  case nB2400 :
		debug_KS( tp->bKanal, "SETBAUD 2400\n" );
		tp->SetActualBaud = SetModem2400;
		tp->maxBytesPerLine = 3910;
		if( !tp->useV34 ) NCPDsetBaudRate( tp->bKanal, 2400 );
		break;
#ifdef RD_64KB
	  case nB64000 :
		  if( NCPDremoteIsAVMcontroller(tp->bKanal) )
		  { 
			  debug_KS( tp->bKanal, "SETBAUD 64000\n" );
			  tp->SetActualBaud = SetModem64kb;
			  tp->maxBytesPerLine = 23560;
			  if( !tp->useV34 ) NCPDsetBaudRate( tp->bKanal, 64000 );
			  break;
		  }
#endif
	  default:
#ifdef FDEBUG
{ char s[50]; sprintf( s, "SETBaud ??? 0x%x --> 9600\n", tp->RemoteMaxSpeed );  debug_KS( tp->bKanal, s);
}
#endif
		tp->SetActualBaud = SetModem9600;
		tp->maxBytesPerLine = 15700;
		if( !tp->useV34 ) NCPDsetBaudRate( tp->bKanal, 9600 );
		break;
	}
#ifdef FAXGSM
	FAX3_SetTimer( 10, M_TIMER3, tp ); /* 6 sec akoako*/
#else
	FAX3_SetTimer( 4, M_TIMER3, tp ); /* 4 */
#endif
}
/*=====================================================================*\
\*=====================================================================*/
static	void	 RX_FCS_FEHLER	 ( T30PARAMS *tp )
{
	int msg = CheckTimer( tp );

	if( msg == M_TIMER1 )
	{ debug_KS( tp->bKanal, "TIMEOUT im FCS-FEHLER" );
	  DCN0_Abbau( ErrRemoteErr, tp );
	  return;
	}
	if( !CARRIER( tp->bKanal ) )
	{
debug_KS( tp->bKanal, "Carrier Weg -> CRP senden" );
	  SetModem300( tp->bKanal, TX_HALF_DUPLEX, 1 );
	  sendCRP( tp );
	  tp->State = RX_STATE_2;
	}
}
/*=====================================================================*\
	Warten auf Ende PPR -> Fax Emfang
\*=====================================================================*/
static	void	 RX_FINISH_PPR	( T30PARAMS *tp )
{
	if( !txWorking( tp->bKanal ) )
	{ B1_2KANALCHECK();
	  tp->SetActualBaud( tp->bKanal, RX_HALF_DUPLEX, 1 );
	  tp->State = RX_STATE_5;
#ifdef FDEBUG
{ char s[50]; sprintf( s, "Empfange Seite: %d nochmal !!\n", tp->SEITEN + 1 );  debug_KS( tp->bKanal, s);
}
#endif
	}
}
/*=====================================================================*\
\*=====================================================================*/
static void AnswerPPS	( T30PARAMS *tp )
{
	
	if( ECMgenDATA( tp ))
	{ tp->State = AnswerPPS;
	  return;
	}
	tp->PPRgesendet = 0;
	SetModem300( tp->bKanal, TX_HALF_DUPLEX, 1 );
	switch( tp->PPScmd )
	{
		case EOP : 
			NCPDsetPages( tp->bKanal, ++tp->SEITEN );
			debug_KS( tp->bKanal, "PPS-EOP\n" );
			SFFpageHeader( tp, 1 );
			if( tp->EORreceived )	sendERR( tp );
			else					sendMCF( tp );
			tp->State = RX_ENDE;
			break;
		case PPS_NULL : 
			debug_KS( tp->bKanal, "PPS-NULL\n" );
			tp->FAX_EXPECTED = 1;
			if( tp->EORreceived )	sendERR( tp );
			else					sendMCF( tp );
			tp->State = RX_WAIT_CFR;
			break;
	  	case EOM :
	  	case MPS :
			tp->NEWPAGE = 1;
			debug_KS( tp->bKanal, "PPS-MPS\n" );
			tp->FAX_EXPECTED = 1;
			tp->lineValid = 0;
			if( tp->EORreceived )	sendERR( tp );
			else					sendMCF( tp );
			if( tp->PPScmd == EOM )
			{ FAX3_SetTimer(  7, M_TIMER3, tp );
			  FAX2_SetTimer( 35, M_TIMER1, tp );
			  tp->State = RX_WAIT_AFTER_EOM;
			} else	tp->State = RX_WAIT_CFR;
			break;
		default :
#ifdef FDEBUG
{ char s[50]; sprintf( s, "PPS2 - CMD 0x%x ???\n", tp->PPScmd );  debug_KS( tp->bKanal, s);
}
#endif
			DCN0_Abbau( ErrNoRemoteFax, tp );
			break;
	}
	tp->EORreceived = 0;
	ECMresetdata( tp, &tp->pr, tp->PPScmd == MPS ? 0 : 1 );
}	
/*=====================================================================*\
\*=====================================================================*/
static	void	HandlePPS2	( T30PARAMS *tp )
{
	int	 CMD, length, num;
	unsigned char	 CMDbuff[100];
	
	ECMgenDATA( tp );
	if( ( CMD = getCommand2( tp->bKanal, CMDbuff, &length ) ) < 0 ) return;

	if(  CMD != RR && CMD != RR0 )
	{
#ifdef FDEBUG
{ char s[50]; sprintf( s, "RNR - CMD 0x%x ???\n", CMD );  debug_KS( tp->bKanal, s);
}
#endif
	  DCN0_Abbau( ErrRemoteErr, tp );
	  return;
	}

	if( ECMgenDATA( tp ))
	{ 	num = ECMnumData( tp );
#ifdef FDEBUG
		{ char s[100]; sprintf( s, "RR CMT got TODO %d", num ); debug_KS( tp->bKanal, s ); }
#endif
		SetModem300( tp->bKanal, TX_HALF_DUPLEX, 1 );
		if( num > MAXTODO )
		{ sendRNR( tp );
		  tp->State = RX_FINISH_RNR;
		} else AnswerPPS( tp );
		return;
	}
	debug_S( "Jetzt gehts weiter nach RR" );
	AnswerPPS( tp );
}
/*=====================================================================*\
*=====================================================================*/
static	void	 RX_FINISH_RNR	 ( T30PARAMS *tp )
{
	ECMgenDATA( tp );
	if( !txWorking( tp->bKanal ) )
	{ SetModem300( tp->bKanal, RX_HALF_DUPLEX, 1 );
debug_KS( tp->bKanal, "RNR gesendet" );
	  tp->State = HandlePPS2;
	}
	ECMgenDATA( tp );
}
/*=====================================================================*\
\*=====================================================================*/
void	InitializeECMparams	( T30PARAMS *tp )
{
	if( tp->NEWPAGE )
	{	NCPDsetPages( tp->bKanal, ++tp->SEITEN );
		SFFpageHeader( tp, 0 );
#if defined( FDEBUG ) && !defined( RD_B1 )
	CA_PRINTF( "xEmpfange Seite: %d\n", tp->SEITEN + 1);
#endif
	}
	tp->ECM_CRCerror = 
	tp->PPSframes	 =
	tp->NEWPAGE		 = 0;

}
/*=====================================================================*\
\*=====================================================================*/
static	void	 HandlePPS	( T30PARAMS *tp, unsigned char *bb )
{
	int CMD = bb[3] & 0x0ff, num;
	int Frames = REVBYTE[ bb[6] & 0x0ff ];

	SetModem300( tp->bKanal, TX_HALF_DUPLEX, 1 );

	tp->PPRgesendet = 0;
	tp->PPScmd      = 0xff;
#ifdef FDEBUG
	CA_PRINTF( "PPS <%x> got Frames %d TXFRAMES %d\n", 	CMD, Frames, tp->PPSframes );
#endif

	if( /* tp->ECM_CRCerror || */ tp->PPSframes != Frames + 1 ) /* Problem wenn fehler ausserhalb des Bereichs der empfangenen Frames liegt !! */
	{ SetModem300( tp->bKanal, TX_HALF_DUPLEX, 1 );
	  tp->PPRgesendet  = 1;
	  sendPPR( tp );
debug_S( "PPR gesendet !!\n" );
      tp->State = RX_FINISH_PPR;
	  return;			
	}

	switch( CMD )
	{
	  case EOM :
debug_S( "EOM got" );
		tp->EOM_RECEIVED = 1;
	  case EOP : 
	  case MPS :
	  case PPS_NULL :
		tp->PPScmd 	 = CMD;
		ECMgenDATA( tp );
		num = ECMnumData( tp );
#ifdef FDEBUG
		{ char s[100]; sprintf( s, "PPS CMD got TODO %d\n", num ); debug_KS( tp->bKanal, s ); }
#endif
		if( num > MAXTODO )
		{ sendRNR( tp );
		  tp->State = RX_FINISH_RNR;
		} else AnswerPPS( tp );
		break;		
	  default :
#ifdef FDEBUG
{ char s[50]; sprintf( s, "PPS - CMD 0x%x ???\n", CMD );  debug_KS( tp->bKanal, s);
}
#endif
		DCN0_Abbau( ErrNoRemoteFax, tp );
		break;
	}
}	    
/*=====================================================================*\
\*=====================================================================*/
static void		SetActualNCPD	( int bKanal )
{
	NCPDactECM( bKanal ) = NCPDremECM( bKanal );
	NCPDact2D(  bKanal ) = NCPDrem2D(  bKanal );
	NCPDactT6(  bKanal ) = NCPDremT6(  bKanal );
	if( NCPDactT6(  bKanal ) ) NCPDact2D(  bKanal ) = 0;
	NCPDactJBIG(bKanal ) = NCPDremJBIG(bKanal );
	if( NCPDactJBIG(bKanal ) ) NCPDactT6(  bKanal ) = NCPDact2D(  bKanal ) = 0;
	NCPDactJPEG(bKanal ) = NCPDremJPEG(bKanal );
}
/*=====================================================================*\
\*=====================================================================*/
static	void	 RX_STATE_3	 ( T30PARAMS *tp )
{
	unsigned char	 CMDbuff[100];
	int	 CMD, length, num;
	int msg = CheckTimer( tp );

/*----- nach 6 sec keine Response -------------------------------------*/
	if( msg == M_TIMER3 )
	{ if( tp->EOM_RECEIVED )
	  { sendCSIDIS_CIGDTC( tp );
	    tp->State = RX_STATE_2;
	  }
	  else DCN0_Abbau( ErrNoRemoteFax, tp );
	  return;
	}
	else if( msg == M_TIMER1 )
	{ debug_KS( tp->bKanal, "TIMEOUT1" );
	  DCN0_Abbau( ErrRemoteErr, tp );
	  return;
	}

/*---------------------------------------------------------------------*/
	if( ( CMD = getCommand2( tp->bKanal, CMDbuff, &length ) ) < 0 )
	{ ECMgenDATA( tp );
	  return;
	}
		  
	if( tp->rxFCSfehler )
	{
	  tp->rxFCSfehler = 0;
debug_KS( tp->bKanal, "RX-FCSFEHLER" );
	  debug_KS( tp->bKanal, "FCS_Fehler GetStat_3" );
	  tp->State = RX_FCS_FEHLER;
	  return;
	}
	if( CMD != CRP && CMD != CRP0 ) FAX2_StopTimer( tp ); /* T1 : 35 sec timer  */
	FAX3_StopTimer( tp ); /* response rec timer */
	tp->EOM_RECEIVED = 0;

/*---------------------------------------------------------------------*/
	switch( CMD )
	{
	  case NSS : case NSS0 :
		debug_KS( tp->bKanal, "NSS !!!!!!!!!!!" );
		break;
	  case NSF : case NSC :
		debug_KS( tp->bKanal, "rNSF\n" );
		checkNSF( tp, CMDbuff );
		break;
	  case CRP    : case CRP0   :
		if( tp->dochKeinFax )
		{ sendPageConf( tp, 0 );
		  break;
		}
		sendCSIDIS_CIGDTC( tp );
		tp->State = RX_STATE_2;
		break;
	  case CIG :
		debug_KS( tp->bKanal, "CIG!\n" );
		if( NCPDrxPolling( tp->bKanal ))
			KennungMerken( tp->bKanal, CMDbuff + 3 );
		else
		{ DCN0_Abbau( ErrRemoteNotSupp, tp );
		  debug_KS( tp->bKanal, "rxPolling not possible\n" );
		}
		break;
	  case CSI :  /* FaxPolling */
	  case TSI : case TSI0 :
		debug_KS( tp->bKanal, "CSI / TSI!\n" );
		KennungMerken( tp->bKanal, CMDbuff + 3 );
		break;
	  case DIS :
	  case DTC :
		debug_KS( tp->bKanal, "DIS / DTC!\n" );
		if( NCPDtxPolling( tp->bKanal ))
		{ sendCSIDIS_CIGDTC( tp );
		  tp->State   = RX_STATE_2;
		  break;
		}
		if( !NCPDrxPolling( tp->bKanal ))
		{ DCN0_Abbau( ErrRemoteNotSupp, tp );
		  debug_KS( tp->bKanal, "DTC : rxPolling not possible\n" );
		} else
		{ ModiMerken( tp, CMDbuff + 3 ); SetActualNCPD( tp->bKanal );

		  NCPDsetResolution( tp->bKanal, tp->RemoteFine );
#ifdef FDEBUG
{ char s[50]; sprintf( s, "DTC 0x%x\n", tp->RemoteMaxSpeed );  debug_KS( tp->bKanal, s);
}
#endif
		  NCPDtxPolling( tp->bKanal ) = 0;
		  startPassivePolling( tp, 0 );
		}
		break;
	  case DCS    : case DCS0   :
#ifdef FDEBUG
{ char s[50]; sprintf( s, "aDCS 0x%x\n", tp->RemoteMaxSpeed );  debug_KS( tp->bKanal, s);
}
#endif
		ModiMerken( tp, CMDbuff + 3 );  SetActualNCPD( tp->bKanal );
		NCPDsetResolution( tp->bKanal, tp->RemoteFine );
#ifdef FDEBUG
{ char s[50]; sprintf( s, "bDCS 0x%x\n", tp->RemoteMaxSpeed );  debug_KS( tp->bKanal, s);
}
#endif
		if( !tp->bActivated )
		{ NCPDFileFormat(tp->bKanal ) = SFF_FORMAT;
		  Analog_Activated( tp->bKanal );
		  debug_KS( tp->bKanal, "receiver PH_AKT_IND\n");
		  tp->bActivated = 1;
		}

		setBaudParameter( tp );
        if( tp->useV34 )
        { SetModem300( tp->bKanal, TX_HALF_DUPLEX, 1 );
       	  FAX3_StopTimer( tp ); /* Train timer */
tp->TRAINING_RECEIVED = RX_TRAIN_OK(tp->bKanal) ;
	debug_KS( tp->bKanal, "V34 CFR !!!!!!\n" );
    	   ECMresetdata( tp, &tp->pr, 1 );
		   sendCFR( tp );
	       tp->FAX_EXPECTED = 1;
	       tp->State = RX_CFRtraining;
	    } else
        { B1_2KANALCHECK();
		  tp->SetActualBaud( tp->bKanal, RX_HALF_DUPLEX, 2 );
		  tp->State = RX_STATE_4;
        }
		break;
	  case DCN    : case DCN0 :
		tp->DCNsended = 1;
		debug_KS( tp->bKanal, "DCN empfangen\n" );
		DCN0_Abbau( 0, tp );
		break;

/*------- End of Document ---------------------------------------------*/
	  case PRI_EOM: case PRI_EOM0 :
	  case EOM    : case EOM0 :
		debug_KS( tp->bKanal, "<PRI>EOM\n" );
		tp->EOM_RECEIVED = 1;
		NCPDgetReversedDir( tp->bKanal ) = 0;
tp->NEWPAGE = 1; /* AKOAKOAKOAKOAKOAKO ????????????????*/
		sendPageConf( tp, 0 );
		break;
	  case PPS : case PPS0	:
	    HandlePPS( tp, CMDbuff );
	    break;

	  case EOP : case EOP0	:
	  case PRI_EOP : case PRI_EOP0 :
		debug_KS( tp->bKanal, "EOP\n" );
		SFFpageHeader( tp, 1 );
		sendPageConf( tp, 0 );
		break;
/*------- Multi Page --------------------------------------------------*/
	  case MPS : case MPS0	:
	  case PRI_MPS : case PRI_MPS0 :
		debug_KS( tp->bKanal, "MPS\n" );
		tp->lineValid = 0;
		tp->FAX_EXPECTED = 1;
		sendPageConf( tp, 1 );
		break;
	  case EOR : case EOR0	:
	  	debug_KS( tp->bKanal, "EOR !!!!!!!!\n" );
		/* ECMvalidateErrData( tp  ); ------*/
		num = ECMnumData( tp );
		tp->EORreceived = 1;
#ifdef FDEBUG
		{ char s[100]; sprintf( s, "EOR TODO %d", num ); debug_S( s ); }
#endif
		SetModem300( tp->bKanal, TX_HALF_DUPLEX, 1 );
		if( num > MAXTODO )
		{ sendRNR( tp );
		  tp->State = RX_FINISH_RNR;
		} else 	AnswerPPS( tp );
		break;
	  case CTC : case CTC0	:
	  	debug_S( "CTC!!!!\n" );
#ifdef FDEBUG
		{ char s[100]; sprintf( s,"CTC 0x%02x 0x%02x 0x%02x 0x%02x 0x%02x 0x%02x", 
CMDbuff[0],CMDbuff[1],CMDbuff[2],CMDbuff[3],CMDbuff[4],CMDbuff[5] ); debug_S(s);
		}
#endif
		tp->RemoteMaxSpeed = ( CMDbuff[4] & 0x3c ) >> 2;
		setBaudParameter( tp );
		SetModem300( tp->bKanal, TX_HALF_DUPLEX, 1 );
		sendCTR( tp );
		tp->State = RX_WAIT_CFR;
		break;
	  default :
#ifdef FDEBUG
{ char s[50]; sprintf( s, "STATE3 CMD 0x%x ???", CMD ); debug_KS( tp->bKanal, s);
}
#endif
		DCN0_Abbau( ErrNoRemoteFax, tp );
		break;
	}
}
/*=====================================================================*\
\*=====================================================================*/
static	void	 sendPageConf( T30PARAMS *tp, int morePages )
{
/*---------------------------------------------------------------------*/
	if( morePages ) tp->NEWPAGE = 1;
	else			NCPDsetPages( tp->bKanal, ++tp->SEITEN );
	SetModem300( tp->bKanal, TX_HALF_DUPLEX, 1 );

	if( rxFaxOK( tp ) )
	{ sendMCF( tp );
debug_KS( tp->bKanal, "---> MCF\n" );
	  tp->State = morePages ? RX_WAIT_CFR : RX_ENDE;
	}
	else
	{ sendRTN( tp );
debug_KS( tp->bKanal, "---> RTN\n" );
	  tp->State = RX_STATE_7;
	}

/*----------------------------------------------------------*/
	if( tp->EOM_RECEIVED )
	{ FAX3_SetTimer(  7, M_TIMER3, tp );
	  FAX2_SetTimer( 35, M_TIMER1, tp );
	  tp->State = RX_WAIT_AFTER_EOM;
	}
}
/*=====================================================================*\
	Training + TCF
\*=====================================================================*/
static	void	 RX_STATE_4	 ( T30PARAMS *tp )
{
	int msg;
/*----- 300 Baud Kommando ohne Highspeed ------------------------------*/
	if( tp->dochKeinFax )
	{
	  SetModem300( tp->bKanal, RX_HALF_DUPLEX, 1 );
	  FAX3_SetTimer( 3, M_TIMER3, tp );
	  debug_KS( tp->bKanal, "doch kein FAX received\n" );
	  tp->State = RX_STATE_3;
	  return;
	}

/*---------------------------------------------------------------------*/
	msg = CheckTimer( tp );
	if( !RX_TRAIN( tp->bKanal ) || msg == M_TIMER3 )
	{
debug_KS( tp->bKanal, "Training finished\n" );
	  FAX3_StopTimer( tp ); /* Train timer */
	  
/*------- Pause von 75 msec -------------------------------------------*/
#if 0
	  SetModemTonal( tp->bKanal, TX_HALF_DUPLEX );
	  ruhe( tp, 10 );
	  tp->State = RX_MODSWITCH;
#endif
	  SetModem300( tp->bKanal, TX_HALF_DUPLEX, 1 );
	  tp->TRAINING_RECEIVED = RX_TRAIN_OK(tp->bKanal) ;
	  
	  if( tp->rxFCSfehler )
	  { sendCSIDIS_CIGDTC( tp );
	    tp->State = RX_STATE_2;
	    return;
	  }

	  if( RX_TRAIN_OK( tp->bKanal ) )
	  {
debug_KS( tp->bKanal, "TRAIN CFR\n" );
		ECMresetdata( tp, &tp->pr, 1 );
		sendCFR( tp );
	    tp->FAX_EXPECTED = 1;
	    tp->State = RX_CFRtraining;
	  }
	  else
	  {
   debug_KS( tp->bKanal, "FTT\n" );
	    sendFTT( tp );
	    tp->State = RX_STATE_7;
	  }
	}
}
/*=====================================================================*\
	Übergang von TX300 nach RX300
\*=====================================================================*/
static	void	 RX_STATE_7	 ( T30PARAMS *tp )
{
	if( !txWorking( tp->bKanal ) )
	{ SetModem300( tp->bKanal, RX_HALF_DUPLEX, 1 );
	  FAX3_SetTimer(  6, M_TIMER3, tp );
debug_KS( tp->bKanal, "-> State 3\n" );
	  tp->State = RX_STATE_3;
	}
}
/*=====================================================================*\
	Ende der Übertragung !
\*=====================================================================*/
static	void	 RX_ENDE	 ( T30PARAMS *tp )
{
	if( NCPDactECM( tp->bKanal ) && ECMgenDATA( tp ) ) return;
	if( !txWorking( tp->bKanal ) )
	{ SetModem300( tp->bKanal, RX_HALF_DUPLEX, 1 );
	  FAX3_SetTimer( 4, M_TIMER3, tp );
	  tp->State = RX_ENDE1;
#ifdef FDEBUG
{ char s[50]; sprintf( s, "ENDE : %d\n", SQDataFILL(tp) );  debug_KS( tp->bKanal, s);
}
#endif
	}
}
/*=====================================================================*\
\*=====================================================================*/
static	void	 RX_ENDE1	 ( T30PARAMS *tp )
{
	unsigned char	 CMDbuff[100];
	int	CMD, length;
	int msg = CheckTimer( tp );

/*---------------------------------------------------------------------*/
	if( msg == M_TIMER3 )
	{
	  if( CMDinprogress( tp->bKanal ) )
	  { FAX3_SetTimer( 1, M_TIMER3, tp );
debug_KS( tp->bKanal, "CMDinProgress\n" );
	  }
	  else DCN0_Abbau( 0, tp );
	  return;
	}

/*---------------------------------------------------------------------*/
	if( ( CMD = getCommand2( tp->bKanal, CMDbuff, &length ) ) < 0 )
		return;
/*---------------------------------------------------------------------*/
    FAX3_StopTimer( tp );
	switch( CMD )
	{
	  case CRP    : case CRP0   :
	  case EOP    : case EOP0   :
		FAX3_StopTimer( tp );
		sendPageConf( tp, 0 );
		break;
	  case DCN    : case DCN0 :
		debug_KS( tp->bKanal, "DCN empfangen\n" );
        tp->DCNsended = 1;
#if 1
        AbbauEnde		( tp->bKanal );
#else
		DCN0_Abbau( 0, tp );
#endif
		break;

	  default :
		DCN0_Abbau( 0, tp );
#ifdef FDEBUG
{ char s[50]; sprintf( s, "RXENDE1 CMD 0x%x ???", CMD );  debug_KS( tp->bKanal, s);
}
#endif
		break;
	}
}
/*=====================================================================*\
	Warten auf Ende CRF senden -> Fax Emfang
\*=====================================================================*/
static	void	 RX_CFRtraining	( T30PARAMS *tp )
{

	if( !txWorking( tp->bKanal ) )
	{
/* xxx mb v34 sonderbehandlung weg */
      tp->SetActualBaud( tp->bKanal, RX_HALF_DUPLEX, 1 );
      B1_2KANALCHECK();
	  tp->State = RX_STATE_5;
	  debug_KS( tp->bKanal, "Start FaxEmpfang\n" );
	}
}
/*=====================================================================*\
	Warten auf Ende CRF senden -> Fax Emfang
\*=====================================================================*/
static	void	 RX_WAIT_CFR	 ( T30PARAMS *tp )
{
	if( NCPDactECM( tp->bKanal ) && ECMgenDATA( tp ) ) return;
	if( !txWorking( tp->bKanal ) )
	{ B1_2KANALCHECK();
	  tp->SetActualBaud( tp->bKanal, RX_HALF_DUPLEX, 1 );
	  tp->State = RX_STATE_5;
	}
}
/*=====================================================================*\
	Fax empfangen
\*=====================================================================*/
static	void	 RX_STATE_5	 ( T30PARAMS *tp )
{

/*- 300 Baud Kommando ohne Highspeed ------------------------------*/
	if( tp->dochKeinFax )
	{
	  SetModem300( tp->bKanal, RX_HALF_DUPLEX, 1 );
	  FAX3_SetTimer( 3, M_TIMER3, tp );
	  debug_KS( tp->bKanal, "doch kein FAX received\n" );
	  tp->State = RX_STATE_3;
	  return;
	}

/*---------------------------------------------------------------------*/
#ifdef FAXGSM
	if( !rxFaxRTCcont( tp ) )
#else
	if( tp->RXfinish || tp->carrierLost || !rxFaxRTCcont( tp ) )
#endif
	{
	  SetModem300( tp->bKanal, RX_HALF_DUPLEX, 1 );
	  debug_KS( tp->bKanal, "FAX received\n" );
	  NCPDsetResolution( tp->bKanal, tp->RemoteFine );
	  if( !NCPDactECM( tp->bKanal) && !rxFaxOK( tp ) )
	  { setINFO( tp->bKanal, ErrRemoteQual );
	    markBadPage( tp->bKanal, tp->SEITEN );
	  }
	  tp->FAX_EXPECTED = 0;
#ifdef FAXGSM
	  FAX3_SetTimer( 9, M_TIMER3, tp );
	  tp->State = RX_STATE_3;
#else
	  FAX3_SetTimer( 1, M_TIMER3, tp );
	  tp->State = WaitCarrier;
#endif
	} else	ECMgenDATA( tp );

}
#ifndef FAXGSM
/*=====================================================================*\
\*=====================================================================*/
static	void	 WaitCarrier	( T30PARAMS *tp )
{
	int msg = CheckTimer( tp );

	if( msg == M_TIMER3 || !CARRIER( tp->bKanal ) )
	{
	  FAX3_SetTimer( 9, M_TIMER3, tp ); /*3*/
	  tp->State = RX_STATE_3;
	}
}
#endif
/*=====================================================================*\
\*=====================================================================*/
static	void	 RX_WAIT_AFTER_EOM	( T30PARAMS *tp )
{
	if( !txWorking( tp->bKanal ) )
	{
	  FAX3_SetTimer(  6, M_TIMER3, tp );
	  FAX2_SetTimer( 35, M_TIMER1, tp );
	  SetModem300( tp->bKanal, RX_HALF_DUPLEX, 1 );
	  tp->State = RX_STATE_3;
	}
}
/*=====================================================================*\
	Übergang von Faxsenden	-> Empfang
\*=====================================================================*/
void	startActivePolling	( T30PARAMS *tp )
{
	FAX2_SetTimer( 35, M_TIMER1, tp );
	tp->PPScmd		= 0xff;
	NCPDsetPollBit( tp->bKanal );
	NCPDsetReversedDir( tp->bKanal ) = 1;
	sendCSIDIS_CIGDTC( tp );
	STATES[ tp->bKanal ] = RECEIVEFAX;
	tp->State   = RX_STATE_2;
}
/*=====================================================================*\
\*=====================================================================*/
static	void	sendCSIDIS_CIGDTC	( T30PARAMS *tp )
{
	SetModem300( tp->bKanal, TX_HALF_DUPLEX, 1 );

	if( NCPDgetReversedDir(  tp->bKanal ) )
	{
debug_KS( tp->bKanal, "------ CIG-DTC ---------\n" );
#ifdef RD_64KB
	  sendNSF( tp );
#endif
	  sendCIG( tp );
	  sendDTC( tp, 1, MaxSpeedPossible(), 1, W_A4, L_UNLIMITED, T_0 );
	} else
	{
debug_KS( tp->bKanal, "------ CSI-DIS ---------\n" );
	  sendCSI( tp );
	  sendDIS( tp, 1, MaxSpeedPossible(),  1, W_A4, L_UNLIMITED, T_0 );
	}
}
