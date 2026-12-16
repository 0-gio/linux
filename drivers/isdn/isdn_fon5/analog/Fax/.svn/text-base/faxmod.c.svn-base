/*=====================================================================*\
	Fax Scheduler und Funktionen
\*=====================================================================*/
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "analog.h"

/*---------------------------------------------------------------------*/
#include "faxcapi.h"
#include "modem.h"
#include "t30.h"
#include "fdebug.h"
#include "modkerne.h"

/*=====================================================================*\
	Versionen :
	11 : FaxPolling Problem beseitigt, kein PCX
	     Format != SFF beim Pollen
	12 : RX-FaxPoll CNG/CED Untersuchung
	     PCX Format
	13 : Test300 DTS raus wegen B1 V1.4 und DATEV. min Performance
	14 : Tx14400 BridgeSignal
	15 : Timer umgestellt
	16 : 14400 mit 6-EOLs, Runterfahrzeit,
	     V.33 wird nicht mehr ausgehandelt
	17 : GSM Start mit 4800 Baud f乺 IRDA
	     1. Baudrate bereits nach ACTIVE_IND !
	18 : Polling nur in eine Richtung
	     GetNCPI mit Parameter ABBAU
	     ifdef WIN32 in eqlz und rxfilter raus
	19 : TX300 neu, CRP bei FC_error in RECFAX
	     GSM Features - DochKeinFax...
	20 : Gemeinsame Utilities in -> a1uti.lib
	     Timer au遝r GSM 黚er 4msec IRQs
	21 : GSM-Erweiterungen f黵 HAKE T-Mobil Siemens SDL 3.11.98
	     ( letzte ZP1 Version )
	22 : 2Dimensionales Coding						Start 30.01.99
	     ECM nur CeBit
	23 : C4											Start 01.06.99
	24 : Umstellung auf variable FIFOGr鲞e			Start 22.06.99
	25 : DATEV Version rxECM und 2d wieder raus		Start 14.07.99
	26 : Neue Schnittstelle IRQ...					Start 28.07.99
	27 : Freigabe FritzPCI mit ECM/MR/MMR			Start 07.10.99
	28 : NSS beim Empfang ber點ksichtigt f黵 D2		Start 10.01.00
	29 : ECM Daten separat allocieren				Start 11.01.00
	30 : ECM Daten separat allocieren r點kg鋘gig, Optimierung B1 Start 14.03.00
	31 : ResourcenVerwaltung f黵 C4
		10.04.00
	32 : Beim Empfang Leerzeilen von letztet Seite nachziehen beseitigt 
		 2.05.00
	33 : StationID auch auf Bkan鋖en >= 2, 1728 x s z鋒lt nicht als Leerzeile
		24.05.00
	34 : FaxClose jetzt wieder mehrfach hintereinander aufrufbar
		25.08.00
	35 : 300 DPI wird beim Empfang nicht mehr ausgehandelt, L鋘ge DCS aufs
		  wesentliche gek黵zt ( Bosch FAX schafft das nicht )
		24.10.00
	36 : - Farbfax Senden von mehreren Seiten, Nullen zwischen den Seiten
		   werden eliminiert
		 - Es werden beim JpegFormat nur die ersten beiden Bytes abgefragt
		 - Fehlerhaftes Format f黨rt zum Disconnect
		 - Am Seitenende keine MMH Aufrufe
		 - Beim Empfang werden keine SFFheader generiert
		16.11.00
	37 : - Mehrfaches Eigenschedulen, 
		   RXencodeRun checkt L鋘gen - Absturz bei S0 Unterbrecher
		   mmhCore checkt a0 und l鋘ge ( Problem unter LINUX kein DokEnde ! 
		14.02.01
	38 : - SendDCS mit vorinitialisiertem 6. Byte
		   ENQ RTC h鋘gt evtl Restl鋘ge an letzte Zeile
		   Fehlermeldung wenn beim Abbau noh keine Seite gesendet
		   TX 9600 und 7200 Zeit zwischen DCS und Training von 80 auf 120 erh鰄t
		21.02.01
	39 : - Absturz bei mehrt鋑igen S0 Unterbrechungen
		31.07.01
	40 : - EqualizerKoeffizienten in RXV29 um 1 auf 10 erh鰄t wegen CANON B155
		   Parameteraushandlung sendDCS Sender f黵 Farbe/JBIG/2d/T6 黚erarbeitet
		   Dito f黵 SendDIS Empf鋘ger -> JPEG Empfang nur noch wenn aktiv eingestellt
		   --> Fritz Fax muss angepasst werden !!
		   Keine PassModeOptimierung - Probleme mit Kyocera und Toshiba
		12.09.01
	41 : - Schwarz 0 beim decodieren am Ende weggelassen
			JPEG Emfang 黚er NCPD abschaltbar
			Zi durch Z7 ersetzt
			JBIG und V.34 黚er FAXactivateJBIG und FAXactivateV34 konfigurierbar
		08.01.02

	42 : - V34 und JBIG mit drin
			JBIG und V.34 黚er FAXactivateJBIG und FAXactivateV34 konfigurierbar
			ResourceAlloc f黵 C4 max 2 Kan鋖e V34
		02.05.02
	43 : - NEWPAGE nach Empfang von EOM
			2D Empfang Pointerabfrage wegen TOBIT SPAM Faxen
			F黮lstandabfrage bei JBIG Empfang an Bluetooth und RNR
			SQDATAQinit bei ReceiverStart ( Nach Farbfax bleiben Bytes in Queue )
		02.08.02	

  	44 : - Konsistenzcheck im SFF Header
		26.11.02

	45 : - 64kB, Problem beim 7 Seitenfax senden, teilweise wurden 8/9 seiten generiert,
		vor dem Dequeue wird Fill abgefragt( -1 == 0xff => Pageheader )
		19.1.03

	46 : Neue Schnittstelle - daten von und zur Appl werden 黚er FaxHandler ausgetauscht
		7.2.03

	47 : TXFAX Retrys f黵s Farbfaxen erh鰄t
		7.2.03

	48 : JBIG Empfang, W0 am Anfang einer Zeile eingef黦t, wenns gleich mit schwarz losging
		26.3.03

	49 : JBIG Empfang, mit HP-L3000
		28.3.03

	50 : SendDCS mit einem Byte weniger
		18.7.03

	51 : Scheduler verdoppelt, Startflags und  Queuefill angepasst f黵 64kB
		11.5.04
	
	52 : JPEG nur noch bei EXT Faxmode
		08.07.04

	53 : Training f黵 64kB Mode, runterschalten bei Datenfehler
		- bei VOIP m鰃lich
		02.11.04

	54 : Wegen Linux 64 Bit SFF Strukturen anstatt long mit uchar [4],
		 leave in JBIG_FAX durch leave_fkt ersetzt, da Keyword des 64Bit Compilers
		 test300 黚erspringt eine FIFOsize
		09.08.05

	55 : memcpy mit int statt long f黵 64Bit CPUs
		 txHDLC jetzt mit break
		05.12.05

\*=====================================================================*/
static	char AKOVER[]= "[FAX=   55: "
__DATE__
#ifdef FAXGSM
" GSM"
#endif
#ifdef DETEWE
" DETEWE"
#endif
#ifdef FDEBUG
" DEBUG"
#endif
" ]";


static	char DOV34[] = "[FAX_V34=0]";
#ifdef ARM_CC
static	char DOJBIG[]= "[FAX_JBIG=0]";
#else
static	char DOJBIG[]= "[FAX_JBIG=1]";
#endif

/*---------------------------------------------------------------------*/
/*----- locals --------------------------------------------------------*/
/*---------------------------------------------------------------------*/
	FAX_NCPD	NCPDs[ MAX_CHANNELS ];
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
#if defined( RD_B1 ) && !defined( FAXGSM )
int			RD_DEVID = 0;
extern char *PATCH_FAXPOLL2;
static	int	numReceiveFax	( void );
#endif
static int  doJBIG = 0;
static int  doV34  = 0;
/*---------------------------------------------------------------------*/
#ifdef	FDEBUG
static	int maxT = 0;
	int FAILS	= 0;
	int TRAINFAILED = 0;
	int rxTRAINFAILED = 0;
	int T4800	= 0;
	int TESTS	= 0;
static int				kanal[MAX_CHANNELS] = {0,0};
static unsigned long	ReceivedLength[MAX_CHANNELS]  = {0,0};
#endif
void	FAX_Handler	( void )
{
	int	i, j, rxLen, rxFill;
	T30PARAMS *tp;
#if defined(  FDEBUG )
	int t1 = CA_MSEC(); /* timer_now(); */
#endif

/*------- Statusmaschine anwerfen -------------------------------------*/
	    for( i = 0; i < MAX_CHANNELS; i++ )
	    {
			tp = T30pars[ i ];
			if( !tp ) continue;

			if( tp->closed )
			{
				if( tp->closed++ < 10 ) continue;
				tp->called = 0;
				FAX1_StopTimer( tp );
				FAX2_StopTimer( tp );
				FAX3_StopTimer( tp );
				runterfahren( i );
				NCPDs[ i ].inUse  = 0;
#ifndef FAXGSM
				FreeTMPbuffs( numFaxer() );
				free96Tabs( numSendFax() );
#endif
				FreeT30( i );
				debug_KS( i, "closed ------------------------------\n" );
				continue;
			}

			for( j = 0; j < 3; j++ )
			{
			if( NCPDs[i].inUse && STATES[i]  )
			{
				STATES[i]( 0, tp );
#if 0
				//if( NCPDs[i].inUse && STATES[i]  ) STATES[i]( 0, tp );
				// if( NCPDs[i].inUse && STATES[i]  ) STATES[i]( 0, tp );
#endif
			}


			while( rxFill = SQDataFILL(tp) )
			{
				rxLen = E1_RxDatenFree( tp );
				if( !rxLen ) break;
					 if( rxLen  > rxFill ) rxLen  = rxFill;
				else if( rxFill > rxLen  ) rxFill = rxLen;
				SQDataDEQ( tp, tp->E1_RXbuffer, rxFill  );
				tp->E1_RXbuffer += rxFill;
				tp->E1_RXlength	-= rxFill;
				tp->E1_RXfilled	+= rxFill;
#ifdef FDEBUG
				ReceivedLength[i] += rxFill;
#endif
			}

			if(  tp->rxFAXcompleted && tp->E1_RXlength && !SQDataFILL(tp) )
			{

				B3_FaxRxBufferFinish( tp->bKanal, tp->E1_RXfilled );
#ifdef FDEBUG
				CA_PRINTF( "B%d Rx Buffer completed mit %d Bytes -----------\n", tp->bKanal, tp->E1_RXfilled );
#endif
				tp->E1_RXlength = tp->E1_RXfilled = 0;
			}
			}
		}

#if defined(  FDEBUG )
	  t1 = CA_MSEC() - t1; /* timer_now() - t1; */
	  if( t1 > maxT ) maxT = t1;
if( t1 > 15 ) CA_PRINTF( "<%d> ----------------------------\n", t1 );
#endif
}
/*=====================================================================*\
\*=====================================================================*/
unsigned int Resource_Alloc	( unsigned int MaxPromille, unsigned int MinPromille)
{ 
#ifdef RD_FRITZ
	return doV34 | doJBIG ? MaxPromille : MinPromille;
#else
#ifdef ARM_CC
	int i, nMax;
	T30PARAMS *tp;

	if( ( !doV34 && !doJBIG ) || (MaxPromille == MinPromille )) return MinPromille;

	for( i = nMax = 0; i < MAX_CHANNELS; i++ )
	{
		tp = T30pars[ i ];
		if( tp && tp->UsedPromille == RES_V34FAX ) nMax++;
	}

	return nMax < 2 ? MaxPromille : MinPromille;
#else
	return MinPromille;
#endif
#endif
}
/*=====================================================================*\
\*=====================================================================*/
int	FileFormat	( int bKanal )
{
	return( NCPDs[ bKanal ].format );
}
/*=====================================================================*\
\*=====================================================================*/
void	setRemoteStationID	( int bKanal, char *stationID )
{
	int	i, n;
	char	*b;

/*---------------------------------------------------------------------*/
	b = NCPDs[bKanal].receivedID;
	n = 0;
	memset( b, 0, 20 + 1 );
	for( i = 0; i < 20; i++ ) if( stationID[i] != ' ') break;
	for(	  ; i < 20; i++ )
	{ *b++ = stationID[i];
	   n++;
	}
	NCPDs[bKanal].receivedIDLen = n;
}
/*=====================================================================*\
\*=====================================================================*/
void	setINFO 	( int bKanal, int info )
{
#ifdef FDEBUG
{ char s[100]; sprintf( s, "SetINFO<%d> vorher %d\n", info, NCPDs[ bKanal ].Info );	debug_KS( bKanal, s );
}
#endif

	if( !NCPDs[ bKanal].Info )
		NCPDs[ bKanal ].Info = info;
}
/*=====================================================================*\
\*=====================================================================*/
int	markBadPage	( int bKanal,  int page )
{
#ifdef RD_B1
	if( PATCH_FAXPOLL2[10] )
	{ debug_KS( bKanal, "Bad Page not marked !!" ); /* ERICHSEN */
	  return(0);
	}
#endif
#if defined( _ICC ) || defined( _MSC_VER )
	bKanal = page;
#endif
	return(1); /* Keine Bad Pages in CAPI 2.0 */
#if 0
	int	ind;
	ind = NCPDs[bKanal].numBadPages;
	if( ind >= MAXBADPAGES ) return( 1 );
	debug_S( "MARK" ); debug_I( page, 10 );
	NCPDs[bKanal].badPages[ind] = page;
	NCPDs[bKanal].numBadPages++;
	return( 0 );
#endif
}
#ifndef FAXGSM
/*=====================================================================*\
\*=====================================================================*/
int	numFaxer	( void )
{
	int i, nc;
	for( i = nc = 0; i < MAX_CHANNELS; i++ )
	  if( STATES[ i ] ) nc++;
	return( nc );
}
/*=====================================================================*\
	Aufruf von DTMF rx9600 und rxdtmf zusammen getht nicht !!
\*=====================================================================*/
int	FAXisHardWorking	( void )
{
	int i;
	for( i = 0; i < MAX_CHANNELS; i++ )
	 if( RX_FUNK[i] == rx9600 ) return( 1 );
	return(0);
}
/*=====================================================================*\
\*=====================================================================*/
int	numSendFax	( void )
{
	int i, nc;
	for( i = nc = 0; i < MAX_CHANNELS; i++ )
	  if( STATES[ i ] == SENDFAX ) nc++;
	return( nc );
}
#endif
/*=====================================================================*\
\*=====================================================================*/
int	AbbauWunsch	( T30PARAMS *tp )
{
	return( tp->fini );
}
/*=====================================================================*\
	B1   IRQ Timer Aufl攕ung 4 msec !!
	GSM  IRQ Timer Aufl攕ung 20 msec -> 50 IRQs / sec
\*=====================================================================*/
#if !defined( FAXGSM )
#define TIMERMUL 8000l
#define SetTimer( index, sec, val, tp  )	\
	tp->Timer[index]    = tp->IRQTimer;	\
	tp->Durat[index]    = sec * TIMERMUL;	\
	tp->TimerVal[index] = val;
#else
#define SetTimer( index, sec, val, tp  )	\
	tp->Timer[index]    = CA_MSEC(); 	\
	tp->Durat[index]    = 1000 * sec;	\
	tp->TimerVal[index] = val;
#endif

void	FAX1_SetTimer	( int sec, int val, T30PARAMS *tp  )
{	SetTimer( 0, sec, val, tp  );
}
void	FAX2_SetTimer	( int sec, int val, T30PARAMS *tp  )
{	SetTimer( 1, sec, val, tp  );
}
void	FAX3_SetTimer	( int sec, int val, T30PARAMS *tp  )
{	SetTimer( 2, sec, val, tp  );
}
/*=====================================================================*\
\*=====================================================================*/
int	CheckTimer	( T30PARAMS *tp )
{
	int i;
	unsigned long actTime, delta;
#if  !defined( FAXGSM )
	actTime = tp->IRQTimer;
#else
	actTime = CA_MSEC();
#endif

/*---------------------------------------------------------------------*/
	for( i = 0; i < 3; i++ )
	  if( tp->Durat[i] )
	  { delta = actTime - tp->Timer[i];
	    if( delta > tp->Durat[i] )
	    { tp->Durat[i] = 0;
#ifdef FDEBUG
{ char s[100]; sprintf( s,"TIMER%d : 0x%02x\n", i + 1, tp->TimerVal[i] );  debug_KS( tp->bKanal, s );}
#endif
	      return( tp->TimerVal[i] );
	    }
	  }
	return(0);
}
/*=====================================================================*\
\*=====================================================================*/
#if defined( RD_B1 ) && !defined( FAXGSM )
static	int	numReceiveFax	( void )
{
	int i, nc;
	for( i = nc = 0; i < MAX_CHANNELS; i++ )
	  if( STATES[ i ] == RECEIVEFAX ) nc++;
	return( nc );
}
#endif
/*=====================================================================*\
\*=====================================================================*/
void	FAX_Init	(  void )
{
	int i;
#ifdef RD_B1
	__asm{	lddevid; stl i; }
	RD_DEVID = i;
#ifdef FDEBUG
{ char s[100]; sprintf( s, "FAX_Init on DEVID %d!!!!!\n", RD_DEVID ); debug_S(s); }
#endif
#endif

	for( i = 0; i < MAX_CHANNELS; i++ )
	{ T30pars[ i ] = ( T30PARAMS * ) 0;
	  STATES [ i ] = NULL;
      memset( (char * ) &NCPDs[i], 0, sizeof( struct FAX_NCPD ));

	}

	doV34  = doJBIG = 0;
	if( DOV34[  9] == '1' )	doV34  = 1;
	if( DOJBIG[10] == '1' )	doJBIG = 1;

#ifdef FDEBUG
	CA_PRINTF( "FAX_Init called <%d>!!!!! V34 %c %d JBIG %c %d\n",
		MAX_CHANNELS, DOV34[  9], doV34, DOJBIG[10], doJBIG );
#endif
	if( AKOVER[0] != 0 ) return;
}
/*=====================================================================*\
\*=====================================================================*/
void	FAX_DeInit	(  void )
{
#ifdef FDEBUG
	CA_PRINTF( "FAX_DeInit called <%d>!!!!!\n", MAX_CHANNELS );
#endif
}
/*=====================================================================*\
\*=====================================================================*/
static unsigned int uProtocolTest(
	_cap20_B1Protocol		B1Proto,
	_cap20_B1ParamsT30		*B1Values,
	_cap20_B3Protocol		B3Proto,
	_cap20_B3ParamsT30		*B3Values,
	unsigned int			MaxRxSize,
	unsigned int			MinTxSize,
	int aLaw,
	int Initiator )
{
	int rxPoll = B3Proto == 5 ? B3Values->T30_Resolution & 2 : 0;

#ifdef FDEBUG
	{ char s[100]; sprintf( s, "ProtocolTest %d / %d MinRx %d MaxTx %d rxPoll %d aLaw %d\n",
			B1Proto, B3Proto, MinTxSize, MaxRxSize, rxPoll,aLaw ); debug_S( s);
	}
#endif

/*---------------------------------------------------------------------*/
	if( B1Values->T30_Rate !=     0
	 && B1Values->T30_Rate !=  2400
	 && B1Values->T30_Rate !=  4800
	 && B1Values->T30_Rate !=  7200
	 && B1Values->T30_Rate !=  9600
	 && B1Values->T30_Rate != 14400 )
	{	debug_S( "---- Falsche Baudrate\n" );
		return ERR_B1ProtocolParameterNotSupported;
	}

/*---------------------------------------------------------------------*/
	switch( B3Values->T30_Format )
	{ case SFF_FORMAT   :
	  case EXT_FORMAT   :
	  case DATEV_20     :
	  case DATEV_CONDENSED :
	  case DATEV_CONDENSED_20 :
	  case TRANS_FORMAT :
	  case ASC_FORMAT   :
		break;
	  case PCX_FORMAT   :
	  case DCX_FORMAT   :
	  case TIF_FORMAT   :
	  default:
		debug_S( "---- Falsches Format\n" );
		return ERR_B3ProtocolParameterNotSupported;
	}

/*----- 1 Kanal bereits in Benutzung ----------------------------------*/
#if defined( RD_B1 )
	if( RD_DEVID < 100 )
	 if( numFaxer() )
	 {
	  if( rxPoll
	   && STATES[ 0 ] != RECEIVEFAX
	   && STATES[ 1 ] != RECEIVEFAX
	   && PATCH_FAXPOLL2[10] )
	  { debug_S( "--!! RXPOLL moeglich\n" );
	    return 0;
	  }
	  /*--- Maximal 1 Empf鋘ger -------------------------*/
	  if( numReceiveFax() || !Initiator )
	   { debug_S( "---- Zweiter Kanal in Benutzung" );
	     return( ERR_OutOfFaxResources );
	   }
	 }
#endif
	return 0;
}
/*=====================================================================*\
\*=====================================================================*/
unsigned int FAX_ProtocolTest(
	_cap20_B1Protocol		B1Proto,
	_cap20_B1ParamsT30		*B1Values,
	_cap20_B3Protocol		B3Proto,
	_cap20_B3ParamsT30		*B3Values,
	unsigned int			MaxRxSize,
	unsigned int			MinTxSize,
	unsigned int		    Initiator,
	int						aLaw )
{
	  return uProtocolTest(	B1Proto, B1Values, B3Proto, B3Values,
							MaxRxSize, MinTxSize, aLaw, Initiator );
}
/*=====================================================================*\
\*=====================================================================*/
void FAX_Open(
	unsigned int          bKanal,
	_cap20_B1Protocol     B1Proto,
	_cap20_B1ParamsT30   *B1Values,
	_cap20_B3Protocol     B3Proto,
	_cap20_B3ParamsT30   *B3Values,
	unsigned int          MaxRxSize,
	unsigned int          MinTxSize,
		unsigned int		  Initiator,
		int					  aLaw )
{
	int len;
#ifdef FDEBUG
	{ char s[100]; sprintf( s, "FAX_OPEN%d MinRx %d MaxTx %d [%d %d %d %d]\n",
		bKanal, MinTxSize, MaxRxSize, kanal[0], kanal[1], kanal[2], kanal[3] );
	    debug_KS( bKanal, s );
CA_PRINTF( "-OPEN- V34 %c %d JBIG %c %d\n",	DOV34[  9], doV34, DOJBIG[10], doJBIG );
	}
#endif

	if( uProtocolTest(	B1Proto, B1Values, B3Proto, B3Values,
						MaxRxSize, MinTxSize, aLaw, Initiator ) )
	{ debug_KS( bKanal, "FAX-OPEN Out Of Resources\n" );
	  Analog_Activated( bKanal );
	  Analog_Deactivated( bKanal  );
	  return;
	}

/*---------------------------------------------------------------------*/
	memset( &NCPDs[ bKanal ], 0, sizeof( FAX_NCPD ) );
#ifdef FAXGSM
	if( AllocT30( bKanal ) )
#else
	if( AllocT30( bKanal )	||  AllocTMPbuffs() )
#endif
	{ debug_KS( bKanal, "kein Speicher!!\n" );
/* free Resources !!!!*/
#ifdef FDEBUG
{  char s[100]; sprintf( s, "FAX_OPEN %d kein Speicher\n", bKanal );    debug_KS( bKanal, s );
}
#endif
	  Analog_Activated( bKanal );
	  Analog_Deactivated( bKanal  );
	  return; /* ERR_OutOfFaxResources */
	}
/*----- extended FAX Format -------------------------------------------*/
	NCPDs[ bKanal ].useECM  =
	NCPDs[ bKanal ].useT6   =
	NCPDs[ bKanal ].use2D   =
	NCPDs[ bKanal ].useJBIG =
	NCPDs[ bKanal ].useJPEG = 1;


#ifdef FDEBUG
{  char s[100]; sprintf( s, "FAX_OPEN Params %04x\n", B3Values->T30_Resolution ); debug_KS( bKanal, s );
}
#endif

	NCPDs[ bKanal ].resolution = B3Values->T30_Resolution & 1;
	if( B3Proto == 5 )
	{ NCPDs[ bKanal ].rxPolling  = B3Values->T30_Resolution & 2;
	  NCPDs[ bKanal ].useECM	 = B3Values->T30_Resolution & 0x8000 ? 0 : 1;
	  NCPDs[ bKanal ].useT6		 = B3Values->T30_Resolution & 0x4000 ? 0 : 1;
	  NCPDs[ bKanal ].use2D		 = B3Values->T30_Resolution & 0x2000 ? 0 : 1;
	  NCPDs[ bKanal ].useJBIG	 = B3Values->T30_Resolution & 0x1000 ? 0 : 1; /* BiLevel */

	  NCPDs[ bKanal ].useJPEG	 = B3Values->T30_Resolution & 0x0400 ? 1 : 0; 
	}
	else NCPDs[ bKanal ].useJPEG = 0;

NCPDs[ bKanal ].useJBIG = doJBIG;
#ifdef RD_B1
	if( RD_DEVID < 100 )
	{ /* if( NCPDs[0].inUse || NCPDs[1].inUse )   NCPDs[ bKanal ].useECM  = 0; */
	  if( !GetCardVersion() )
	  {
		debug_KS( bKanal, "Kein ECM auf B1 V1.4\n" );
		NCPDs[ bKanal ].useECM  = 0;
	  }
	  NCPDs[ bKanal ].use2D   = 0;
	  NCPDs[ bKanal ].useT6   = 0;
	  NCPDs[ bKanal ].useJBIG = 0;
	  NCPDs[ bKanal ].useJPEG = 0;
	}
#endif
#if 0
NCPDs[ bKanal ].useECM  = 0; /*种种种种种种种种种种种*/
#endif
	if( !NCPDs[ bKanal ].useECM  )
	{ NCPDs[ bKanal ].useT6   =
	  NCPDs[ bKanal ].useJBIG =
	  NCPDs[ bKanal ].useJPEG = 0;
	}
	NCPDs[ bKanal ].format	   = B3Values->T30_Format;
	NCPDsetResolution( bKanal, NCPDs[ bKanal ].resolution );
	T30pars[bKanal]->useV34		= 0;
	T30pars[bKanal]->MaxRxSize	= MaxRxSize;
	T30pars[bKanal]->aLaw		= aLaw;

	T30pars[bKanal]->useV8 = 0;
#ifndef RD_B1
#ifdef RD_V34
	if( NCPDs[ bKanal ].useECM  ) T30pars[bKanal]->useV8 = doV34;
#endif
	if( NCPDs[ bKanal ].rxPolling ) T30pars[bKanal]->useV8 = 0; /* Bei Polling geht Umscahltung noch nicht */
	T30pars[bKanal]->UsedPromille = RES_STDFAX;
	if( T30pars[bKanal]->useV8 || NCPDs[ bKanal ].useJBIG )
		T30pars[bKanal]->UsedPromille = Resource_Alloc( RES_V34FAX, RES_STDFAX );

#ifdef FDEBUG
	CA_PRINTF( "RESOURCE_ALLOC --> %d\n", T30pars[bKanal]->UsedPromille );
#endif
	T30pars[bKanal]->useV8 = doV34 && ( T30pars[bKanal]->UsedPromille == RES_V34FAX ) ? 1 : 0;
#endif

/*----- StationsID ----------------------------------------------------*/
	len = B3Values->T30_StationID[ 0 ] & 0x0ff;
	if( len > 20 ) len = 20;
	memset( NCPDs[ bKanal ].stationID, 0, 24 );
	memcpy( NCPDs[ bKanal ].stationID, B3Values->T30_StationID + 1, len );
	NCPDs[ bKanal ].stationIDLen = len;

/*----- Kopfzeile -----------------------------------------------------*/
	len = B3Values->T30_HeadLine[0] & 0x0ff;
	if( len > 60 ) len = 60;
	memset( NCPDs[ bKanal ].headLine, 0, 64 );
	if( len ) memcpy( NCPDs[ bKanal ].headLine, B3Values->T30_HeadLine + 1, len );
	NCPDs[ bKanal ].headLineLen = len;

/*---------------------------------------------------------------------*/
	NCPDs[ bKanal ].Initiator = Initiator;
	NCPDs[ bKanal ].B3proto   = B3Proto;
	NCPDs[ bKanal ].inUse	  = 1;
#ifdef FDEBUG
{ char s[200];
  sprintf( s, "res %d Fmt %d caller %d ID<%s> head<%s> POLL %d %d %d UseJPEG %d / Proto %d\n",
	NCPDs[ bKanal ].resolution,
	NCPDs[ bKanal ].format,
	NCPDs[ bKanal ].Initiator,
	NCPDs[ bKanal ].stationID,
	NCPDs[ bKanal ].headLine,
	NCPDs[ bKanal ].txPolling,
	NCPDs[ bKanal ].rxPolling,
	NCPDs[ bKanal ].pollBit,
	NCPDs[ bKanal ].useJPEG, B3Proto );
  debug_KS( bKanal, s);
}
ReceivedLength[bKanal] = 0;
#endif
	convSenderID( (unsigned char *) NCPDs[bKanal].stationID );

/*---------------------------------------------------------------------*/
	if( NCPDs[ bKanal ].Initiator )
	{
       /*--------------------------------------------------------------*/
       /*--Sender erst bei setNCPI starten !! -------------------------*/
       /*--------------------------------------------------------------*/
	  SENDFAX( M_INIT, T30pars[bKanal] );
	} else
	{
	  RECEIVEFAX(  M_INIT, T30pars[bKanal] );
	  STATES[  bKanal ] = RECEIVEFAX;
	}
debug_KS( bKanal, "Proto Activated !!!!!!!!\n" );
#ifdef FDEBUG
{  char s[100]; sprintf( s, "FAXG3_Open <%s> MAXSPEED: %d\n", AKOVER,  B1Values->T30_Rate );
kanal[ bKanal ]++;
   debug_KS( bKanal, s );
}
#endif
/*---------------------------------------------------------------------*/
#ifndef FAXGSM
	     if( B1Values->T30_Rate >= 14400 ) NCPDs[ bKanal ].max_speed = 14400;
	else if( B1Values->T30_Rate >= 12000 ) NCPDs[ bKanal ].max_speed = 12000;
	else if( B1Values->T30_Rate >=  9600 ) NCPDs[ bKanal ].max_speed =  9600;
	else if( B1Values->T30_Rate >=  7200 ) NCPDs[ bKanal ].max_speed =  7200;
	else if( B1Values->T30_Rate >=  4800 ) NCPDs[ bKanal ].max_speed =  4800;
	else if( B1Values->T30_Rate >=  2400 ) NCPDs[ bKanal ].max_speed =  2400;
	else				NCPDs[ bKanal ].max_speed = 0; /* 14400;*/
#else
	     if( B1Values->T30_Rate >=  9600 ) NCPDs[ bKanal ].max_speed =  9600;
	else if( B1Values->T30_Rate >=  7200 ) NCPDs[ bKanal ].max_speed =  7200;
	else if( B1Values->T30_Rate >=  4800 ) NCPDs[ bKanal ].max_speed =  4800;
	else if( B1Values->T30_Rate >=  2400 ) NCPDs[ bKanal ].max_speed =  2400;
	else				NCPDs[ bKanal ].max_speed =  9600;
#endif
	NCPDs[ bKanal ].xmit_level    = B1Values->T30_Level;
	NCPDs[ bKanal ].receivedIDLen = 0;
	if( T30pars[ bKanal ] )	T30pars[ bKanal ]->fini = 0;
#ifdef FDEBUG
{ char s[100];
	TESTS++;
	sprintf( s, "Resolution %d rxPolling %d useJBIG %d/%d V34 %d useJPEG %d",
		NCPDs[ bKanal ].resolution, NCPDs[ bKanal ].rxPolling,
		NCPDs[ bKanal ].useJBIG, doJBIG, doV34, NCPDs[ bKanal ].useJPEG );
	debug_KS( bKanal, s );
}
#endif
}
/*=====================================================================*\
\*=====================================================================*/
void	FAX_EndOfFile  ( unsigned int bKanal )
{
debug_KS( bKanal, "EOF gesetzt\n" );
	if( T30pars[ bKanal ] )
		T30pars[ bKanal ]->fini = 1;
}
/*=====================================================================*\
\*=====================================================================*/
void	FAX_Close	(unsigned int bKanal )
{
#ifdef FDEBUG
{  char s[100]; sprintf( s, "FAXG3_Close %d [ %d %d %d %d]\n", 
						bKanal, kanal[0], kanal[1], kanal[2], kanal[3] ); 
	debug_KS( bKanal, s );
	kanal[bKanal]--;
}
#endif
/*---------------------------------------------------------------------*/
	runterfahren( bKanal );
	if( T30pars[ bKanal ] )
	{ T30pars[bKanal]->UsedPromille = 0;
	  T30pars[ bKanal ]->closed = 1;
	  debug_KS( bKanal, "Closed Set\n" );
	}
	else NCPDs  [ bKanal ].inUse  = 0;

#ifdef	FDEBUG
{ extern long MAXTIME, MAXTIM2;
  char s[100];
  sprintf( s, "MAXT %ld %ld HT %d TRAINF %d rx %d T4800 %d FAILS %d OP %d INFO %x FileLen %d\n",
	MAXTIME, MAXTIM2, maxT, TRAINFAILED, rxTRAINFAILED, T4800, FAILS, TESTS, NCPDs[ bKanal ].Info, ReceivedLength[bKanal] );
	debug_KS( bKanal, s );
   MAXTIME = MAXTIM2 = maxT = ReceivedLength[bKanal] = 0;
}
#endif
}
/*=====================================================================*\
\*=====================================================================*/
unsigned int	FAX_GetNCPI	( unsigned int bKanal,
			  _cap20_B3_NCPI_T30 *T30ncpi, unsigned int Abbau )
{
	int len;

	if( Abbau )
	{ runterfahren( bKanal );
	  if( ( NCPDs[ bKanal ].pages == 0 ) && ( NCPDs[ bKanal ].Info == 0 ) )
	  { NCPDs[ bKanal ].Info = ErrRemoteErr;
	    debug_KS( bKanal, "Keine Seiten transferiert !!!!!" );
	  }
	}
#ifdef	FDEBUG
	if( NCPDs[ bKanal ].Info ) FAILS++;

	{ char s[100];
	  if( Abbau )
		sprintf( s, "ABBAUNCPI %d %dBd  Format %d Info %x 2d %d T6 %d ECM %d JPEG %d F%d\n",
			NCPDs[ bKanal ].pages, NCPDs[ bKanal ].speed, NCPDs[ bKanal ].format, NCPDs[ bKanal ].Info,
			NCPDact2D( bKanal ), NCPDactT6( bKanal), NCPDactECM( bKanal ), NCPDactJPEG( bKanal ), NCPD_FILLFRAMES( bKanal ));
		else
		sprintf( s, "NCPI %d %dBd Format %d Info %x 2d %d T6 %d ECM %d JPEG %d F%d\n",
			NCPDs[ bKanal ].pages, NCPDs[ bKanal ].speed, NCPDs[ bKanal ].format, NCPDs[ bKanal ].Info,
			NCPDrem2D( bKanal ), NCPDremT6( bKanal), NCPDremECM( bKanal ), NCPDremJPEG( bKanal ), NCPD_FILLFRAMES( bKanal ));
	  debug_KS( bKanal, s );
	}
#endif
/*---------------------------------------------------------------------*/
	T30ncpi->T30_Rate = NCPDs[ bKanal ].speed;
	if( NCPDs[bKanal].B3proto == 5 ) /* Extended FAX ProtoColl */
	{ T30ncpi->T30_Resolution = 0;
	  if( NCPDs[ bKanal ].resolution ) T30ncpi->T30_Resolution |= 1;
	  if( NCPDs[ bKanal ].pollBit    ) T30ncpi->T30_Resolution |= 2;

	  if( Abbau )
	  { if(!NCPDactECM( bKanal )) T30ncpi->T30_Resolution |= 0x8000; /* No ECM */
	    if( NCPDactT6(  bKanal )) T30ncpi->T30_Resolution |= 0x4000; /* MMR */
	    if( NCPDact2D(  bKanal )) T30ncpi->T30_Resolution |= 0x2000; /* MR  */
/*  if( NCPDactJBIG(bKanal )) T30ncpi->T30_Resolution |= 0x0800; /* JBIG T.43 Multitone */
	    if( NCPDactJBIG(bKanal )) T30ncpi->T30_Resolution |= 0x1000; /* JBIG T.85 */
	    if( NCPDactJPEG(bKanal )) T30ncpi->T30_Resolution |= 0x0400; /* JPEG */
	  } else
	  { if(!NCPDremECM( bKanal )) T30ncpi->T30_Resolution |= 0x8000; /* No ECM */
	    if( NCPDremT6(  bKanal )) T30ncpi->T30_Resolution |= 0x4000; /* MMR */
	    if( NCPDrem2D(  bKanal )) T30ncpi->T30_Resolution |= 0x2000; /* MR  */
/*  if( NCPDactJBIG(bKanal )) T30ncpi->T30_Resolution |= 0x1000; /* JBIG T.43 Multitone */
	    if( NCPDremJBIG(bKanal )) T30ncpi->T30_Resolution |= 0x0800; /* JBIG T.85 */
	    if( NCPDremJPEG(bKanal )) T30ncpi->T30_Resolution |= 0x0400; /* JPEG */
	  }

	} else T30ncpi->T30_Resolution = NCPDs[ bKanal ].resolution;
	T30ncpi->T30_Format	= NCPDs[ bKanal ].format;
	T30ncpi->T30_Pages	= NCPDs[ bKanal ].pages;
	len = NCPDs[ bKanal ].receivedIDLen;
	if( len > 60 ) len = 60;
	T30ncpi->T30_ReceiveID[0] = ( unsigned char ) len;
	memcpy( T30ncpi->T30_ReceiveID + 1, NCPDs[ bKanal ].receivedID, len );
#ifdef FDEBUG
{ char s[100]; sprintf( s, "T30Resolution 0x%04x\n", T30ncpi->T30_Resolution ); debug_KS( bKanal, s );
}
#endif
	return( NCPDs[ bKanal ].Info );
}
/*=====================================================================*\
\*=====================================================================*/
unsigned int	FAX_SetNCPI ( unsigned int bKanal,
							  _cap20_B3_NCPI_T30 *ncpi )
{
/*----- Nur im extended FAX kann hier Polling gesetzt werden ----------*/
	NCPDs[bKanal].txPolling = 0;
	NCPDs[bKanal].pollBit	= 0;

	if( NCPDs[ bKanal ].B3proto == 5 )
	{ NCPDs[bKanal].txPolling = 0;
	  if( ncpi->T30_Resolution & 0x02 ) NCPDs[bKanal].txPolling = 1;
#ifdef FDEBUG
{ char s[100];
sprintf( s, "SETNCPI option %x -> Polling %d\n", ncpi->T30_Resolution, NCPDs[bKanal].txPolling );
  debug_KS( bKanal, s);
}
#endif
	} else
	{
debug_KS( bKanal, "-SETNCPI Normal Mode --\n" );
	}

/*----- Sender wird erst hier ( nicht in Open gestartet ) -------------*/
	if( NCPDs[ bKanal ].Initiator )
	{ debug_KS( bKanal, "Sender startet\n" );
	  STATES[  bKanal ] = SENDFAX;
	}
	return( 0 );
}
/*=====================================================================*\
\*=====================================================================*/
void FAXactivateJBIG	()
{	debug_S( "JBIG activated" );
	doJBIG = 1;
}
/*=====================================================================*\
\*=====================================================================*/
void FAXdeactivateJBIG	()
{	debug_S( "JBIG deactivated" );
	doJBIG = 0;
}
/*=====================================================================*\
\*=====================================================================*/
void FAXactivateV34		()
{	debug_S( "V34 activated" );
	doV34 = 1;
}
/*=====================================================================*\
\*=====================================================================*/
void FAXdeactivateV34	()
{	debug_S( "V34 deactivated" );
	doV34 = 0;
}
