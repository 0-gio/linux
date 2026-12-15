/*=====================================================================*\
	MODEM	Funktionen
\*=====================================================================*/
#ifndef MODEM
#define MODEM
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "fdebug.h"
#include "globals.h"
#include "modems.h"
#include "modempcm.h"
void mbOutDebugTx(unsigned char *aux,int len );
void mbOutDebugRx(unsigned char *aux,int len );

/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
static	MODINFO mi[ MAX_CHANNELS ];
static	MODEMS *ms[ MAX_CHANNELS ];
static	unsigned MaxTxTime = 0,
	     MaxRxTime = 0;
/*---------------------------------------------------------------------*/
/*----- PROTOTYPES ----------------------------------------------------*/
/*---------------------------------------------------------------------*/
static	int    vDEQUEUE1	( DATA_QUEUE *q );
static	int    vENQUEUE1	( DATA_QUEUE *q, int val );
static	int    vDEQUEUE 	( DATA_QUEUE *q, unsigned char *buff, int len );
static	int    vENQUEUE 	( DATA_QUEUE *q, unsigned char *buff, int len );

/*=====================================================================*\
\*=====================================================================*/
void	MODEM_Init	 ( void )
{
	int i;

	for( i = 0; i < MAX_CHANNELS; i++ )  ms[i] = ( MODEMS * ) 0;
	memset( mi, 0, sizeof( mi ));
	debug_S( "InitMODEM\n" );
}
/*=====================================================================*\
\*=====================================================================*/
void	MODEM_DeInit	(  void )
{
	debug_S( "DeInitMODEM\n" );
}
/*=====================================================================*\
\*=====================================================================*/
void	MODEMsetBaudRate	( int bKanal, int BaudRate )
{
    switch(BaudRate) {
	case _BAUD_T14400: mi[ bKanal ].BaudRate = 14400;    break;
	case _BAUD_T12000: mi[ bKanal ].BaudRate = 12000;    break;
	case _BAUD_T9600:  mi[ bKanal ].BaudRate =  9600;    break;
	case _BAUD_T7200:  mi[ bKanal ].BaudRate =  7200;    break;
	case _BAUD_Q9600:  mi[ bKanal ].BaudRate =  9600;    break;
	case _BAUD_Q4800:  mi[ bKanal ].BaudRate =  4800;    break;
	default:	   mi[ bKanal ].BaudRate = BaudRate; break;
	}
    TRACE2(" MODEMsetBaudRate:(%d)\n",mi[ bKanal ].BaudRate);
}
/*=====================================================================*\
\*=====================================================================*/
void	MODEMsetINFO		( int bKanal, int info )
{
TRACE2("SetInfo %d\n",info);
	mi[ bKanal ].Info = info;
}
/*=====================================================================*\
\*=====================================================================*/
void	MODEMestablish	( MODEMS *ax, int BaudRate, char *txt )
{
	Analog_Activated( ax->bKanal );
	ax->Connected = 1;
	debug_S( txt );
	MODEMsetBaudRate( ax->bKanal, BaudRate );
}
/*=====================================================================*\
    Parameter:
        B1Proto         B-Kanal Ebene 1 Protokoll
        B1Values        Parameter f¸r B-Kanal Ebene 1 Protokoll
        B3Proto         nur FAX: B-Kanal Ebene 3 Protokoll
        B3Values        nur FAX: Parameter f¸r B-Kanal Ebene 3 Protokoll
        MaxRxSize       maximale Anzahl der Bytes die vom XXX_RxHandler 
                        pro Aufruf zur¸ckgeliefert werden kˆnnen
                        (32 <= MaxRxSize <= 512)
        MinTxSize       minimale Anzahl der Bytes die der XXX_TxHandler 
                        pro Aufruf zur liefern muﬂ (32 <= MinTxSize <= 512)
    Returnwert:
        (siehe err20.h)
        INF_NoError                     
        ERR_B1ProtocolNotSupported     
        ERR_B1ProtocolParameterNotSupported 
        nur FAX: ERR_B3ProtocolNotSupported     
        nur FAX: ERR_B3ProtocolParameterNotSupported 
\*=====================================================================*/
unsigned int MODEM_ProtocolTest
     ( _cap20_B1Protocol	 B1Proto,
	   _cap20_B1ParamsModem *B1Values,
        unsigned int MaxRxSize,
		unsigned int MinTxSize,
        unsigned int Initiator,
		int			 aLaw )
{
#ifdef FDEBUG
CA_PRINTF( "MODEM_ProtocolTest rate=%d parity=%d\n", B1Values->Modem_rate,B1Values->Modem_parity );
#endif
	if( B1Proto != CAP20_B1_MODEM
#ifndef RD_B1
  #ifdef RD_V34
//	 || B1Values->Modem_rate > 56000
	 || B1Values->Modem_rate > 14400   // xxxxxx mb nur V32 !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
  #else
	 || B1Values->Modem_rate > 14400
  #endif
#else
	 || B1Values->Modem_rate > 2400
#endif

/*	 || B1Values->Modem_parity == 1  *//* Odd Parity not supported */ 
        ) 
		return ERR_B1ProtocolParameterNotSupported;
#ifdef RD_B1
	if( ms[0] || ms[1]  )
		return( ERR_OutOfFaxResources );
#endif
#ifdef FDEBUG
CA_PRINTF( "MODEM_ProtocolTest SUCCESS" );
#endif
	return 0;
}
/*=====================================================================*\
	Startup MODEM protocoll with Mode/Baudrate defined by E1_MODE
	in B-channel BChan.
\*=====================================================================*/
void	MODEM_Open	( unsigned int bKanal,
			 _cap20_B1Protocol B1Proto,
			 _cap20_B1ParamsModem *B1Values,
			 unsigned int MaxRxSize,
			 unsigned int MinTxSize,
             unsigned int Initiator,
			 int		  aLaw )
{
	MODEMS	*ax;

debug_S(" Open modem ");
/*---------------------------------------------------------------------*/
	if( B1Proto != CAP20_B1_MODEM ) debug_S( "Falsches B1Proto !!!\n" );
	memset( (unsigned char *) &mi[bKanal], 0, sizeof( MODINFO ));
	if( ms[ bKanal ] )
	{ debug_S( "Channel bereits auf !!!\n" ); return;
	} else
	{ ms[bKanal] = CA_MALLOC( sizeof( MODEMS ));
	  if( !ms[ bKanal ] )
	  { debug_S( "Kein Speicher in MODEMopen\n" );
	    return;
	  }
	}
	ax = ms[bKanal];
	memset( ax, 0, sizeof( MODEMS ) );
	ax->bKanal  = bKanal;
	ax->Initiator = Initiator;
    ax->MaxRxSize = MaxRxSize;

	TXDataQinit( ax );
	RXDataQinit( ax );
	AQDataQinit( ax );

/*---------------------------------------------------------------------*/
	ax->DataBits = B1Values->Modem_bits;
	ax->Parity   = B1Values->Modem_parity;
#ifdef FDEBUG
	ax->DebugTimer = 0;
CA_PRINTF( "MODEMopen : bKanal %d Rate %d Bits %d Parity %d Initiator %d\n",
	bKanal,B1Values->Modem_rate,B1Values->Modem_bits,B1Values->Modem_parity, Initiator );
#endif

	ax->MaxBaudRate = B1Values->Modem_rate;
    switch( B1Values->Modem_rate )
    {
#ifndef RD_B1
/*------------------------------------------------------  C4 Fritz ------*/
/*------------------------------------------------------  C4 Fritz ------*/
	  case BD4800 : ax->MaxBaudRate = _BAUD_Q4800;
			SetModemV32( ax ,1);
			break;

	  case BD9600 : ax->MaxBaudRate = _BAUD_Q9600;
			SetModemV32( ax ,1);
			break;

	  case BD14400 : ax->MaxBaudRate = _BAUD_T14400;
		    SetModemV32( ax ,1);
			break;
	  case BD1200 :
            ax->MaxBaudRate = _BAUD_Q1200;
            if(ax->Initiator)   SetModemV23(ax);        /* FRANCE !!! */
			else                SetModemV22bis( ax );
            break;    
	  case BD2400 : ax->MaxBaudRate = _BAUD_Q1200;
			SetModemV22bis( ax );
			break;

	  default :
  #ifdef RD_V34
        if (B1Values->Modem_rate > 33600)         ax->MaxBaudRate = 56000;
        else if (B1Values->Modem_rate > 28800)    ax->MaxBaudRate = 33600;
        else                                      ax->MaxBaudRate = 28800;
		SetModemV34( ax );
//ax->MaxBaudRate = _BAUD_T14400;	SetModemV32( ax,1 );   //xxxxxxxxx mb nur V32 !!!!!!!!!!!!!!!
 
  #else
	    ax->MaxBaudRate = _BAUD_T14400;
		SetModemV32( ax ,1);
  #endif
		break;
#else
/*------------------------------------------------------  B1 ------------*/
/*---------------------------------------- kein Modem auf B1 ------------
	  case BD1200 :
            ax->MaxBaudRate = _BAUD_Q1200;
			SetModemV22bis(ax);
            break;    
	  case BD2400 : ax->MaxBaudRate = _BAUD_Q1200;
			SetModemV22bis( ax );
			break;
	  default : ax->MaxBaudRate = _BAUD_Q1200;
			SetModemV22bis( ax );
			break;
*/
#endif
	}



}
/*=====================================================================*\
	Startup MODEM protocoll with Mode/Baudrate defined by E1_MODE
	in B-channel BChan.
\*=====================================================================*/
unsigned int MODEM_GetNCPI ( unsigned int bKanal, 
                             _cap20_B3_NCPI_Modem *ncpi,
                             unsigned int Abbau )
{
/*---------------------------------------------------------------------*/
	if( !ms[ bKanal ] )
	{ debug_S( "Kein ein Channel auf !!!\n" );
	  return( 0xffff ); /*  mb -1 wg warning entfernt */
	}
/******************** AKOAKAO ****/
#if 0
	us = ( unsigned short *) &ncpi[1];
	ncpi[0] = 4; /* LÑnge */
	us[0] = (unsigned short)mi[ bKanal ].BaudRate;
	us[1] = 0;		/* Protocol pp109 */
#endif
	return( mi[ bKanal].Info );
}
/*=====================================================================*\
	Release V110 connection in B-channel BChan.
\*=====================================================================*/
void	MODEM_Close	( unsigned int bKanal )
{
	if( ms[ bKanal ] )
	{ MODEMS *tmp;
	  tmp = ms[ bKanal ];
	  ms[ bKanal ] = ( MODEMS * ) 0;
	  CA_FREE( tmp  );
	}
#ifdef FDEBUG
{ char s[100];
	sprintf( s, "MAXTX %d MAXRX %d\n",  MaxTxTime,  MaxRxTime );
	debug_KS( bKanal, s );
	MaxTxTime = MaxRxTime = 0;
}
#endif
}
/*=====================================================================*\
    This function makes a call in interrupt mode 
    The formatter uses data from layer 2 in structure TxData and
    writes blocks of RequestedLength bytes in OutBuff.
    Return values : 0 -> data is available in OutBuff
		            1 -> data is available and a new frame is
			             required from Layer2
\*=====================================================================*/
unsigned int	MODEM_TxHandler ( 
        unsigned int bKanal, 
        E1_TXDATA TxData, 
        unsigned char *OutBuff,
        unsigned int RequestedLength )
{
	MODEMS		*ax;
	unsigned int	i, len;
/*---------------------------------------------------------------------*/
#ifdef FDEBUG
   unsigned t1;
	t1 = CA_MSEC();
#endif

	if( !ms[bKanal] ) {
#ifdef FDEBUG
#ifdef ARM_CC
	t1 = (unsigned)us_clock_stop();
#endif
#endif
        return( 0 );
    }
	ax = ms[bKanal];
 nFIFOSIZE = RequestedLength;

/*------------------------- TIMEOUT Timer (millisekunden) abwÑrts -----*/
if(ax->MaxBaudRate >= _BAUD_Q4800)    ax->ModemTimer -= 4;
	if(ax->ModemTimer < 0) {
	    TRACE1("Timeout in modem.c!!\n");
	    ax->ModemTimer = 100; /*---- damit die ausgaben nicht nerven ---*/
MODEMsetINFO(ax->bKanal,0x3510);  /*----- Handshake Error 3510 -----*/
	    MODEMfinishNoCarrier(ax);
	    }
/*----- E1_TXDATA -> TXDATAQUEU ---------------------------------------*/

	for( i = 0; i < E1_MAX_BUFF; i++ )
	{
	   if( !TxData[i].Bufferlen ) continue;

	   len = TXDataFree( ax );
	   if( !len ) break;
	   if( TxData[i].Bufferlen < len ) len = TxData[i].Bufferlen;
	   TXDataENQ( ax, TxData[i].pBuffer, len );
	   TxData[i].Bufferlen -= len;
	   TxData[i].pBuffer   += len;
	}


/*----- Formatieren und raus ------------------------------------------*/

	if( ax->TXFUNK ) ax->TXFUNK( ax );
#if 0
	if( ax->TXFUNK ) {	while( AQDataFILL( ax ) <  (int)(2u*RequestedLength) ) ax->TXFUNK( ax );}
    TRACE3("TxFunk = %x %d\n",ax->TXFUNK,AQDataFILL( ax ));
#endif
	memset( OutBuff, 0xaa, RequestedLength );
   
    if(AQDataFILL( ax ) < (int) RequestedLength) {
 if(ax->TXFUNK)        TRACE4("############# txfill zu klein !! request %d, fifo %d, fill %d\n",RequestedLength,nFIFOSIZE,AQDataFILL( ax ));
        }	

    AQDataDEQ( ax, OutBuff, RequestedLength );
//mbOutDebugTx( OutBuff, RequestedLength );

#ifdef FDEBUG
	t1 = CA_MSEC() - t1;
	if( t1 > MaxTxTime )  MaxTxTime = t1;
#endif
/*---------------------------------------------------------------------*/
	for( i = 0; i < E1_MAX_BUFF; i++ )
	   if( TxData[i].Bufferlen ) return( 0 );
	return( 1 );
}
/*=====================================================================*\
    Parameter:
        BChan          B-Kanal
        InBuffer       Empfangsdatenpuffer, Anzahl der Bytes in Count 
        OutBuffer      Buffer f¸r extraierte Daten, Anzahl in Count
        Count          vor Aufruf: Anzahl der input Bytes    (32 <= Count <= 512)
                       nach Aufruf: Anzahl der output Bytes   (32 <= Count <= MaxRxSize)
                       (nach: nicht bei DTMF)
    Returnwert:
        bei FAX        1 wenn ende des FAX sonst 0
        andere         ohne Bedeutung 
\*=====================================================================*/
void	MODEM_RxHandler ( 
        unsigned int bKanal,
		unsigned char *FIFO,
        unsigned char *OutBuff,
        unsigned int *Count )
{
	MODEMS	*ax;
#ifdef FDEBUG
    unsigned t1;
	t1 = CA_MSEC();
#endif

// mbOutDebugRx(FIFO,*Count);
  nFIFOSIZE = *Count;
/*---------------------------------------------------------------------*/
	if( !ms[bKanal] ) { *Count = 0; return; }
	ax = ms[bKanal];
	if( ax->RXFUNK )    ax->RXFUNK( ax, FIFO, *Count );
#ifdef FDEBUG
	ax->DebugTimer += (nFIFOSIZE>>3);
	t1 = CA_MSEC() - t1;
	if( t1 > MaxRxTime )  MaxRxTime = t1;
#endif
	*Count = OutBuff ? RXDataDEQ( ms[bKanal ], OutBuff, ax->MaxRxSize ) : 0;
}
/*=====================================================================*\
	dequeued 1 Byte
	return : dequeued Byte
		 -1 wenn Queue leer
\*=====================================================================*/
static	int    vDEQUEUE1	( DATA_QUEUE *q )
{
	int deq;

/*---------------------------------------------------------------------*/
	if( LEER(q) ) return( -1 );
	deq = q->Qdata[ q->Qread ] & 0x0ff;
	q->Qread = SUCC( q->Qread );
	return( deq );
}
/*=====================================================================*\
\*=====================================================================*/
static	int	vENQUEUE1	( DATA_QUEUE *q, int val )
{
	if( VOLL(q) ) return( 0 );
	q->Qdata[ q->Qwrite ] = (unsigned char ) val;
	q->Qwrite = SUCC( q->Qwrite );
	return( 1 );
}
/*=====================================================================*\
	dequeued len Bytes
\*=====================================================================*/
static	int    vDEQUEUE ( DATA_QUEUE *q, unsigned char *buff, int len )
{
	int	i, len1, len2;

/*---------------------------------------------------------------------*/
	i = FILL(q);
	if( len > i ) len = i;
	if( !len ) return(0);
	len1 = q->Qread + len > QUEUESIZE ? QUEUESIZE - q->Qread : len;
	len2 = len - len1;
if( len <= 0 || len1 <= 0 || len2 < 0 || len > QUEUESIZE )
{  return(0);
}
	memcpy( buff, q->Qdata + q->Qread, len1 );
	q->Qread = ( q->Qread + len1 ) & MODULO;

	if( len2 )
	{ memcpy( buff + len1, q->Qdata + q->Qread, len2 );
	  q->Qread = ( q->Qread + len2 ) & MODULO;
	}
	return( len );
}
/*=====================================================================*\
	queued len bytes von Buff ein
	gibt Anzahl der eingequeueten Bytes zurÅck ( <= len )
\*=====================================================================*/
static	int	vENQUEUE   ( DATA_QUEUE *q, unsigned char *buff, int len )
{
	int free, len1, len2;

	free = FREE(q);
	if( len > free ) len = free;
	if( !len ) return(0);

	len1 = q->Qwrite + len > QUEUESIZE ? QUEUESIZE - q->Qwrite : len;
	len2 = len - len1;
if( len <= 0 || len1 <= 0 || len2 < 0 || len > QUEUESIZE )
{
  return(0);
}
	memcpy( q->Qdata + q->Qwrite, buff, len1 );
	q->Qwrite = ( q->Qwrite + len1 ) & MODULO;

	if( len2 )
	  { memcpy( q->Qdata + q->Qwrite, buff + len1, len2 );
	  q->Qwrite = ( q->Qwrite + len2 ) & MODULO;
	}

	return( len );
}
/*=====================================================================*\
\*=====================================================================*/
int	MODEMdataDEQ1	   ( MODEMS *ax )
{
	int cc;
	cc = vDEQUEUE1(&ax->TX ) ;
	return( cc );
}
/*=====================================================================*\
\*=====================================================================*/
int	MODEMdataENQ1	   ( MODEMS *ax, int val )
{
	return vENQUEUE1( &ax->AQ, val );
}
/*=====================================================================*\
\*=====================================================================*/
int	MODEMdataENQ	   ( MODEMS *ax, unsigned char *buf, int len )
{

	return vENQUEUE( &ax->AQ, buf, len );
}
/*=====================================================================*\
\*=====================================================================*/
int	MODEMrxDataENQ1 ( MODEMS *ax, int val )
{
	return vENQUEUE1( &ax->RX, val );
}
/*=====================================================================*\
\*=====================================================================*/
void	MODEMfinishNoCarrier	( MODEMS *ax )
{
	TRACE2("MODEMfinishNoCarrier() auf bKanal%d\n",ax->bKanal);
	ax->TXFUNK = NULL;
	ax->RXFUNK = NULL;
	if(!ax->Connected) MODEMestablish  ( ax, 0, "Keine Verbindung" );
	if(ax->FinishedNoCarrier == 0) Analog_Deactivated(ax->bKanal );
	ax->FinishedNoCarrier = 1;
}

/*=====================================================================*\
		   Dann war mal ein Block weg !!!!!
\*=====================================================================*/
void	MODEM_Retrain	( unsigned int bKanal ) {
	MODEMS *ax;
	if( ms[bKanal] ) ax = ms[bKanal];
	else {
	    TRACE2("Modem_Retrain(%d) ?????\n",bKanal);
	    return;
	    }
	TRACE1(" irqBlock weg !!\n ");
#ifndef RD_B1
	if(ax->MaxBaudRate >= _BAUD_Q4800) SetModemTxRetrainV32(ax);
#ifdef FDEBUG
    if(ax->Connected) {
	MODEMrxDataENQ1( ax,  ' ');
	MODEMrxDataENQ1( ax,  'P');
	MODEMrxDataENQ1( ax,  'E');
	MODEMrxDataENQ1( ax,  'N');
	MODEMrxDataENQ1( ax,  'G');
	MODEMrxDataENQ1( ax,  '!');
	MODEMrxDataENQ1( ax,  ' ');
	}
#endif
#endif
}
/*=====================================================================*\
	Versionen :
	1  : 1. Version mit Versionsstring 
	2 - 23.11.98 : Systemstillstand bei 4800 Baud V.32
	3 - 29.07.99 : Neue Schnittstelle
	4 - 17.10.00 : V23 f¸r die Holl‰nder mit richtiger Parity
	5 - 24.04.02  : Zi durch Z7
\*=====================================================================*/
static	char AKOVER[]= "[MODEM=  5 : "
__DATE__
#ifdef FDEBUG
" DEBUG"
#endif
" ]";
