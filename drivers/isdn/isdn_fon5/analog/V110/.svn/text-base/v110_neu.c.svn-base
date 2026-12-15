/*=====================================================================*\
	V110	Funktionen
\*=====================================================================*/
/*--- #include <stdio.h> ---*/
/*--- #include <stdlib.h> ---*/
#if defined(__linux__)
#include <linux/string.h>
#else
#include <string.h>
#endif
#include <analog.h>

#include "v110.h"
#include "fdebug.h"
#include "globals.h"

typedef struct rv
{
	int		rxState;
	int		rxBits;
	int		rxByte;
	int		rxBytes;
	int		restBits;
	int		nBits; /* DatenBits + Parity */
	int		outW;
	int		rxWait;
	int		txWait;
	int		actByte;
	int		numParts;
	int		BAUDSET;
	int		bs;
	int		mask;
	int		rxInit;
	int		FrameFound;
	int		nAdapt;
	int		bKanal;
	int		inUse;
	int		lastByte;
	int		MaxRxSize;
	DATA_QUEUE	TX, RX, AQ;
	int   ( *dec )	( struct rv *ax, int actByte );
	void  ( *enc )	( struct rv *x );
	int   ( *getB ) ( struct rv *x );
} RV;

static	RV *vs[ MAX_CHANNELS ];
static	int *restStops = restStops8;

/*---------------------------------------------------------------------*/
/*----- PROTOTYPES ----------------------------------------------------*/
/*---------------------------------------------------------------------*/
static	int	r9600		( RV *ax, int actByte );
static	int	r19200		( RV *ax, int actByte );
static	int	r38400		( RV *ax, int actByte );
static	int	rADAPT		( RV *ax, int actByte );
static	void	t9600		( RV *ax );
static	void	t19200		( RV *ax );
static	void	t38400		( RV *ax );
static	void	tADAPT		( RV *ax );
static	int	getByte8E	( RV *ax );
static	int	getByte8N	( RV *ax );
static	int	getByte7E	( RV *ax );
static	int	getByte7N	( RV *ax );
static	int    vDEQUEUE1	( DATA_QUEUE *q );
static	int    vENQUEUE1	( DATA_QUEUE *q, int val );
static	int    vDEQUEUE 	( DATA_QUEUE *q, unsigned char __far *buff, int len );
static	int    vENQUEUE 	( DATA_QUEUE *q, unsigned char __far *buff, int len );

/*=====================================================================*\
	Initialise V110
\*=====================================================================*/
void	V110_Init	( void )
{
	int i;

	for( i = 0; i < MAX_CHANNELS; i++ ) vs[i] = ( RV * ) 0;
	debug_S( "InitV110" );
}
/*=====================================================================*\
\*=====================================================================*/
void	V110_DeInit	( void )
{
	int i;

	for( i = 0; i < MAX_CHANNELS; i++ ) vs[i] = ( RV * ) 0;
	debug_S( "InitV110" );
}
/*=====================================================================*\
\*=====================================================================*/
static	void	Establish	( RV *ax, char *txt )
{
	Analog_Activated( ax->bKanal );
	debug_S( txt );
    txt = txt;
}
/*=====================================================================*\
\*=====================================================================*/
unsigned int	V110_ProtocolTest
	 ( _cap20_B1Protocol    B1Proto,
	   _cap20_B1ParamsV110 *B1Values,
	   unsigned int MaxRxSize,
	   unsigned int MinTxSize  )
{
	if( B1Proto != 2
	 || ( B1Values->V110_rate != 0 && B1Values->V110_rate < 9600 )
	 || MinTxSize < 32
	 || MaxRxSize < 32
	 ||   B1Values->V110_parity == 1 ) /* Odd Parity not supported */
	  return ERR_B1ProtocolParameterNotSupported;
	return 0;
}
/*=====================================================================*\
	Startup V110 protocoll with Mode/Baudrate defined by E1_MODE
	in B-channel BChan.
\*=====================================================================*/
void	V110_Open	( unsigned int bKanal,
					  _cap20_B1Protocol    B1Proto,
					  _cap20_B1ParamsV110 *B1Values,
					  unsigned int MaxRxSize,
					  unsigned int MinTxSize  )
{

	RV	*ax;

/*---------------------------------------------------------------------*/
	if( vs[ bKanal ] )
	{ debug_S( "Channel bereits auf !!!\n" ); return;
	} else
	{ vs[bKanal] = ( RV * ) CA_MALLOC( sizeof( RV ));
	  if( !vs[ bKanal ] )
	  { debug_S( "Kein Speicher in V110_OPEN" );
	    return;
	  }
	}
	ax = vs[bKanal];
	memset( ax, 0, sizeof( RV ) );
	ax->rxState   = GSTARTBIT;
	ax->BAUDSET   = 1;
	ax->txWait    = 1;
	ax->bKanal    = bKanal;
	ax->MaxRxSize = MaxRxSize;

	TXDataQinit( ax );
	RXDataQinit( ax );
	AQDataQinit( ax );

/*---------------------------------------------------------------------*/
#ifdef FDEBUG
CA_PRINTF( "V110_open : bKanal %d Rate %d Bits %d Parity %d\n",
	bKanal,B1Values->V110_rate,B1Values->V110_bits,B1Values->V110_parity );
#endif
	switch( B1Values->V110_rate )
	{ case BD38400	 :
		ax->dec = r38400;
		ax->enc = t38400;
		Establish( ax, "CONNECT 38400/V.110\r\n" );
		break;
	  case BD9600	 :
		ax->dec = r9600;
		ax->enc = t9600;
		Establish( ax, "CONNECT 9600/V.110\r\n" );
		break;
	  case BD14400	 :
		ax->dec = r19200;
		ax->enc = t19200;
		Establish( ax, "CONNECT 14400/V.110\r\n" );
		break;
	  case BD19200	 :
		ax->dec = r19200;
		ax->enc = t19200;
		Establish( ax, "CONNECT 19200/V.110\r\n" );
		break;
	  case BDADAPTIVE :
	  default :
		debug_S( "V.110 Adaptiv\n" );
	/*----- start with 38400 Baud ---------------------------------*/
		ax->BAUDSET = 1;
		ax->nAdapt  = 0;
		ax->dec = rADAPT;
		ax->enc = tADAPT;
		break;
	}

/*----- 8 Bit ohne Parity ---------------------------------------------*/
	restStops = restStops8;
	if( B1Values->V110_bits == 8 )
	{ ax->mask  = 0x0ff;	   /* Eingangsmaske */
	  ax->getB  = B1Values->V110_parity ? getByte8E : getByte8N;
	  ax->nBits = B1Values->V110_parity ? 9 : 8;
	  if( B1Values->V110_parity ) restStops = restStops9;
#ifdef FDEBUG
CA_PRINTF( "NBITS %d\n", ax->nBits, 10 );
#endif
	} else
/*----- 7 Bit mit Parity ----------------------------------------------*/
	{ ax->mask  = 0x07f;
	  ax->getB  = B1Values->V110_parity ? getByte7E : getByte7N;
	  ax->nBits = 8;
	}
	ax->rxInit = 1;
	ax->inUse  = 1;
    B1Proto   = B1Proto;
    MinTxSize = MinTxSize;
}
/*=====================================================================*\
	Release V110 connection in B-channel BChan.
\*=====================================================================*/
void	V110_Close	( unsigned int bKanal )
{
	if( vs[ bKanal ] )
	{ CA_FREE( vs[ bKanal ] );
	  vs[ bKanal ] = ( RV * ) 0;
	}
}
/*=====================================================================*\
    This function makes a call in interrupt mode to the V110 library.
    The V110 formatter uses data from layer 2 in structure TxData and
    writes blocks of 32 bytes in OutBuff.
    Return values : 32 -> data is available in OutBuff
		    33 -> data is available and a new frame is
			  required from Layer2
\*=====================================================================*/
void GetV110Data( RV* ax, unsigned char *OutBuff, int length )
{
	while( AQDataFILL( ax ) < length ) ax->enc( ax );
	AQDataDEQ( ax, OutBuff, length );
}

/*=====================================================================*\
\*=====================================================================*/
unsigned int	V110_TxHandler	( unsigned int bKanal,
								  E1_TXDATA TxData,
								  unsigned char __far *OutBuff,
								  unsigned int RequestedLength )
{
	RV	*ax;
	int	i, len;

/*---------------------------------------------------------------------*/
	if( !vs[bKanal] ) return( 0 );
	if( !vs[bKanal]->inUse ) return( 0 );
	ax = vs[bKanal];

/*----- E1_TXDATA -> TXDATAQUEU ---------------------------------------*/
	for( i = 0; i < E1_MAX_BUFF; i++ )
	{
	   if( !TxData[i].Bufferlen ) continue;

	   len = TXDataFree( ax );
	   if( !len ) break;
	   if( (int) TxData[i].Bufferlen < len ) len = TxData[i].Bufferlen;
	   TXDataENQ( ax, TxData[i].pBuffer, len );
	   TxData[i].Bufferlen -= len;
	   TxData[i].pBuffer   += len;
	}

/*----- Formatieren und raus ------------------------------------------*/
    GetV110Data( ax, OutBuff, RequestedLength );

/*---------------------------------------------------------------------*/
	for( i = 0; i < E1_MAX_BUFF; i++ )
	   if( TxData[i].Bufferlen ) return( 0 );
	return( 1 );
}

/*=====================================================================*\
	TxHandler: this function makes a call in interrupt mode
    Darf nicht parallel zu DeformatFAXG3Data aufgerufen werden
    Return values : 0 -> data is available in OutBuff
            1 -> data is available and a new frame is
              required from Layer2
   Neu : R¸ckgabewerte waren fr¸her 32 resp. 33
         RequestedLength
\*=====================================================================*/
unsigned int ISO3309_TxHandler(
						unsigned int bKanal,
					    E1_TXDATA TxData,
					    unsigned char *OutBuff,
						unsigned int RequestedBytes,
                        unsigned int  (*ISO3309FormFunc)(unsigned int, E1_TXDATA, unsigned char *) )

{
    RV	 *ax;
    int	 len, i;
    unsigned char Data;

/*---------------------------------------------------------------------*/
	if( !vs[bKanal] ) return( 0 );
	if( !vs[bKanal]->inUse ) return( 0 );
	ax = vs[bKanal];

/*----- E1_TXDATA -> TXDATAQUEU ---------------------------------------*/
    len = TXDataFree( ax );
    while ((len > 0) &&      (*ISO3309FormFunc)(bKanal, TxData, &Data) )
    {
        TXDataENQ1( ax, Data );
        len--;
    }

/*----- Formatieren ---------------------------------------------------*/
    GetV110Data( ax, OutBuff, RequestedBytes ); /*********************/

/*---------------------------------------------------------------------*/
	for( i = 0; i < E1_MAX_BUFF; i++ )
	   if( TxData[i].Bufferlen ) return( 0 );
	return( 1 );
}
/*=====================================================================*\
	This fuction deformats blocks of 32 bytes from FIFO
	to OutBuffer and returns the number of bytes extracted
	from the incoming stream. Additionally, messages
	to layer 2 may be written in *Msg.
	Return value : always less than 33.
\*=====================================================================*/
void V110_RxHandler	( unsigned int bKanal,
				      unsigned char * FIFO,
				      unsigned char * OutBuff,
					  unsigned int *Count )
{
	unsigned int i;
	RV  *ax;

/*---------------------------------------------------------------------*/
	if( !vs[bKanal] || !vs[bKanal]->inUse )
	{ *Count = 0;
	  return;
	}
	ax = vs[bKanal];

/*---------------------------------------------------------------------*/
#if 0
	if( RXDataFILL( ax ) > QUEUESIZE / 2 )
	{ if( !ax->rxWait ) debug_C( 'V' );
	  ax->rxWait = 0x80;
	}
	else if( ax->rxWait && RXDataFILL( ax ) < QUEUESIZE / 3 )
	ax->rxWait = 0;
#endif
/*---------------------------------------------------------------------*/
	for( i = 0; i < *Count; i++ ) ax->rxInit = ax->dec( ax, *FIFO++ );
	*Count = OutBuff ? RXDataDEQ( vs[bKanal ], OutBuff, vs[ bKanal ]->MaxRxSize ) : 0;
}
/*=====================================================================*\
\*=====================================================================*/
static	void	t9600	( RV *ax )
{
	int	 v;

/*---------------------------------------------------------------------*/
	AQDataENQ1( ax, 0xfc  ); AQDataENQ1( ax, 0xfc  );
	AQDataENQ1( ax, 0xfc  ); AQDataENQ1( ax, 0xfc  );
	v = ax->getB( ax );
		      AQDataENQ1( ax,	v | 0xfc  );
		      AQDataENQ1( ax, ( v >> 2 ) | 0xfc );
		      AQDataENQ1( ax, ( v >> 4 ) | 0xfc );
		      AQDataENQ1( ax, ( v >> 6 ) | 0xfc );
	v = ax->getB( ax ) | ax->rxWait;
		      AQDataENQ1( ax,	v | 0xfc );
		      AQDataENQ1( ax, ( v >> 2 ) | 0xfc );
		      AQDataENQ1( ax, ( v >> 4 ) | 0xfc );
		      AQDataENQ1( ax, ( v >> 6 ) | 0xfc );
	v = ax->getB( ax );
		      AQDataENQ1( ax,	v | 0xfc  );
		      AQDataENQ1( ax, ( v >> 2 ) | 0xfc );
		      AQDataENQ1( ax, ( v >> 4 ) | 0xfc );
		      AQDataENQ1( ax, ( v >> 6 ) | 0xfc );
	v = ax->getB( ax );
		      AQDataENQ1( ax,	v | 0xfc  );
		      AQDataENQ1( ax, ( v >> 2 ) | 0xfc );
		      AQDataENQ1( ax, ( v >> 4 ) | 0xfc );
		      AQDataENQ1( ax, ( v >> 6 ) | 0xfc );

/*--------------------------------------------------------------------*/
	AQDataENQ1( ax, 0xfd ); AQDataENQ1( ax, 0xff );
	AQDataENQ1( ax, 0xff ); AQDataENQ1( ax, 0xff );
	v = ax->getB( ax );
		      AQDataENQ1( ax,	v | 0xfc  );
		      AQDataENQ1( ax, ( v >> 2 ) | 0xfc );
		      AQDataENQ1( ax, ( v >> 4 ) | 0xfc );
		      AQDataENQ1( ax, ( v >> 6 ) | 0xfc );
	v = ax->getB( ax ) | ax->rxWait;
		      AQDataENQ1( ax,	v | 0xfc );
		      AQDataENQ1( ax, ( v >> 2 ) | 0xfc );
		      AQDataENQ1( ax, ( v >> 4 ) | 0xfc );
		      AQDataENQ1( ax, ( v >> 6 ) | 0xfc );
	v = ax->getB( ax );
		      AQDataENQ1( ax,	v | 0xfc );
		      AQDataENQ1( ax, ( v >> 2 ) | 0xfc );
		      AQDataENQ1( ax, ( v >> 4 ) | 0xfc );
		      AQDataENQ1( ax, ( v >> 6 ) | 0xfc );
	v = ax->getB( ax );
		      AQDataENQ1( ax,	v | 0xfc );
		      AQDataENQ1( ax, ( v >> 2 ) | 0xfc );
		      AQDataENQ1( ax, ( v >> 4 ) | 0xfc );
		      AQDataENQ1( ax, ( v >> 6 ) | 0xfc );
}
/*=====================================================================*\
\*=====================================================================*/
static	void	t19200	( RV *ax )
{
	int	v;

/*---------------------------------------------------------------------*/
	AQDataENQ1( ax, 0xf0 ); AQDataENQ1( ax, 0xf0 );
	v = ax->getB( ax );
		      AQDataENQ1( ax,	v | 0xf0 );
		      AQDataENQ1( ax, ( v >> 4 ) | 0xf0 );
	v = ax->getB( ax ) | ax->rxWait ;
		      AQDataENQ1( ax,	v | 0xf0 );
		      AQDataENQ1( ax, ( v >> 4 ) | 0xf0 );
	v = ax->getB( ax );
		      AQDataENQ1( ax,	v | 0xf0 );
		      AQDataENQ1( ax, ( v >> 4 ) | 0xf0 );
	v = ax->getB( ax );
		      AQDataENQ1( ax,	v | 0xf0 );
		      AQDataENQ1( ax, ( v >> 4 ) | 0xf0 );

/*----- FD ------------------------------------------------------------*/
	AQDataENQ1( ax, 0xfd ); AQDataENQ1( ax, 0xff );
	v = ax->getB( ax );
		      AQDataENQ1( ax,	v | 0xf0 );
		      AQDataENQ1( ax, ( v >> 4 ) | 0xf0 );
	v = ax->getB( ax ) | ax->rxWait;
		      AQDataENQ1( ax,	v | 0xf0 );
		      AQDataENQ1( ax, ( v >> 4 ) | 0xf0 );
	v = ax->getB( ax );
		      AQDataENQ1( ax,	v | 0xf0 );
		      AQDataENQ1( ax, ( v >> 4 ) | 0xf0 );
	v = ax->getB( ax );
		      AQDataENQ1( ax,	v | 0xf0 );
		      AQDataENQ1( ax, ( v >> 4 ) | 0xf0 );
}
/*=====================================================================*\
\*=====================================================================*/
static	void	t38400	( RV *ax )
{
	AQDataENQ1( ax, 0x00 );
	AQDataENQ1( ax, ax->getB( ax ));
	AQDataENQ1( ax, ax->getB( ax ) | ax->rxWait );
	AQDataENQ1( ax, ax->getB( ax ));
	AQDataENQ1( ax, ax->getB( ax ));
	AQDataENQ1( ax, 0xfd );
	AQDataENQ1( ax, ax->getB( ax ));
	AQDataENQ1( ax, ax->getB( ax ) | ax->rxWait );
	AQDataENQ1( ax, ax->getB( ax ));
	AQDataENQ1( ax, ax->getB( ax ));
}
/*=====================================================================*\
\*=====================================================================*/
static	void	tADAPT	( RV *ax )
{
	AQDataENQ1( ax, 0x00 );
	AQDataENQ1( ax, ax->getB( ax ));
	AQDataENQ1( ax, ax->getB( ax ) | ax->rxWait );
	AQDataENQ1( ax, ax->getB( ax ));
	AQDataENQ1( ax, ax->getB( ax ));
	AQDataENQ1( ax, 0x01 );
	AQDataENQ1( ax, ax->getB( ax ));
	AQDataENQ1( ax, ax->getB( ax ) | ax->rxWait );
	AQDataENQ1( ax, ax->getB( ax ));
	AQDataENQ1( ax, ax->getB( ax ));
}
#if 0
/*=====================================================================*\
\*=====================================================================*/
void	rxV110	( int bKanal, unsigned char *FIFO )
{
	int i;
	RV  AX, *ax;

/*---------------------------------------------------------------------*/
	AX = *vs[bKanal];
	ax = &AX;

/*---------------------------------------------------------------------*/
	if( RXDataFILL( ax ) > QUEUESIZE / 2 )
	{ if( !ax->rxWait ) debug_C( 'V' );
	  ax->rxWait = 0x80;
	}
	else if( ax->rxWait && RXDataFILL( ax ) < QUEUESIZE / 3 )
	ax->rxWait = 0;

/*---------------------------------------------------------------------*/
	for( i = 0; i < 4; i++ )
	{ ax->rxInit = ax->dec( ax, *FIFO++ );
	  ax->rxInit = ax->dec( ax, *FIFO++ );
	  ax->rxInit = ax->dec( ax, *FIFO++ );
	  ax->rxInit = ax->dec( ax, *FIFO++ );
	  ax->rxInit = ax->dec( ax, *FIFO++ );
	  ax->rxInit = ax->dec( ax, *FIFO++ );
	  ax->rxInit = ax->dec( ax, *FIFO++ );
	  ax->rxInit = ax->dec( ax, *FIFO++ );
	}
	*vs[bKanal] = AX;
}
#endif
/*=====================================================================*\
\*=====================================================================*/
static	void	chkWait( RV *ax, int actByte )
{
	if(  ax->rxBytes == 2 || ax->rxBytes == 7 )
	{ if( actByte & 0x80 )
	  {
#ifdef FDEBUG
	    if( !ax->txWait )
	    { char s[100];
	      sprintf( s, "-> TxWait %d\n", ax->rxBytes ); debug_S(s);
	    }
#endif
	    ax->txWait =  1;
	  }  else
	  {
#ifdef FDEBUG
	    if( ax->txWait )
	    { char s[100];
	      sprintf( s, "No TxWait %d\n", ax->rxBytes ); debug_S(s);
	    }
#endif
	    ax->txWait =  0;
	  }
	}
}
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
#define decoder() if( (  ax->rxBytes && !( actByte & 1 )) || ( !ax->rxBytes && actByte )) return( 1 ); \
	if( ax->rxBytes && ax->rxBytes != 5 ) \
	{ chkWait( ax, actByte ); \
	  actByte  =  ( actByte >> 1 ) & 0x3f; \
	  if( ax->rxState ==  SKIPPARITY ){ actByte |= 0x01; ax->rxState = GSTARTBIT;} \
	  if( ax->rxState ==  GSTARTBIT ) \
START :   { if( actByte == 0x3f ) goto ret; \
	    ax->rxState = GBITS; \
	    ax->rxBits	= startBits[ actByte ]; \
	    ax->rxByte	= ( actByte << 2 ); \
	    goto ret; \
	  } \
	  need = 8 - ax->rxBits; \
	  if( need <= 6 ) \
	  { RXDataENQ1( ax, (( ax->rxByte >> need ) | ( actByte << ax->rxBits )) & ax->mask ); \
	    actByte |= restStops[ need ]; \
	    if( ax->nBits == 9 && need >= 5 ){ ax->rxState = SKIPPARITY; goto ret; } \
	    ax->rxState =  GSTARTBIT; \
	    goto START; \
	  } \
	  ax->rxByte = ( ax->rxByte >> 6 ) | ( actByte << 2 ); \
	  ax->rxBits += 6; \
	} \
ret :	if( ax->rxBytes == 9 ) ax->FrameFound = 1;  \
	return( ++ax->rxBytes < 10 ? 0 : 1 );

/*=====================================================================*\
\*=====================================================================*/
#define MAXADAPT	200
static	int	rADAPT	( RV *ax, int actByte )
{

/*----- Check erst nach ca 1 Sec --------------------------------------*/
	if( ++ax->nAdapt < 8000 || actByte & 0x01 ) return( 1 );
	switch( actByte )
	{
/*------- 4800 - 2400 und alle noch weniger schnellen ---------*/
#ifdef LOWRATES
	  case 0xfe :
		ax->dec  = r4800;
		break;
#endif
/*------- 9600 ------------------------------------------------*/
	  case 0xfc :
		ax->dec  = r9600;
		ax->enc  = t9600;
		Establish( ax, "CONNECT 9600/V.110\r\n" );
		break;

/*------- 19200 -----------------------------------------------*/
	  case 0xf0 :
		ax->dec  = r19200;
		ax->enc  = t19200;
		Establish( ax, "CONNECT 19200/V.110\r\n" );
		break;

/*------- 38400 -----------------------------------------------*/
	  case 0x00 :
		ax->dec  = r38400;
		ax->enc  = t38400;
		Establish( ax, "CONNECT 38400/V.110\r\n" );
		break;
/*---------------------------------------------------------------------*/
	  default   : return(1);
	}
	ax->rxInit = 1;
	return( ax->dec( ax, actByte ));
}
/*=====================================================================*\
\*=====================================================================*/
static	int	r38400	( RV *ax, int actByte )
{
	int	need;

/*---------------------------------------------------------------------*/
	if( ax->rxInit )
	{ ax->rxBytes = 0;
	  if( actByte != 0 ) return( 1 );
	}
	if( ax->rxBytes && !( actByte & 1 ) ) return( 1 );
	decoder();
}
/*=====================================================================*\
\*=====================================================================*/
static	int	r19200	( RV *ax, int actByte )
{
	int	need;

/*---------------------------------------------------------------------*/
	if( ax->rxInit )
	{ ax->rxBytes = 0;
	  ax->numParts	 = 1;
	  ax->actByte	 = 0;
	  if( actByte & 0x0f ) return( 1 );
	}

/*----- 1. Halbbyte ---------------------------------------------------*/
	if( ax->numParts )
	{ ax->actByte	    = actByte & 0x0f;
	  ax->numParts = 0;
	  if( !ax->rxBytes && ax->actByte  )  return( 1 );
	  return( 0 );
	}

/*----- 2. Halbbyte ---------------------------------------------------*/
	actByte = ax->actByte | ( ( actByte & 0x0f ) << 4 );
	ax->numParts = 1;
	ax->actByte = 0;
	decoder();
}
/*=====================================================================*\
\*=====================================================================*/
static	int	r9600  ( RV *ax, int actByte )
{
	int	need;

/*---------------------------------------------------------------------*/
	if( ax->rxInit )
	{ ax->rxBytes  = 0;
	  ax->numParts = 0;
	  ax->actByte  = 0;
	  if( actByte & 0x03 ) return( 1 );
	}

/*----- 4 x 2 Bits extrahieren ----------------------------------------*/
	ax->actByte = ( ax->actByte >> 2 ) | (( actByte & 0x03 ) << 6 );
	if( !ax->rxBytes && ax->actByte  ) return( 1 );
	if( ++ax->numParts < 4 ) return(0);

/*---------------------------------------------------------------------*/
	actByte = ax->actByte;
	ax->numParts = ax->actByte = 0;
	decoder();
}
/*=====================================================================*\
	Start und Stopbits anhÑngen
	START dddd dddd STOP
	wenn keine Daten nur Stopbits senden

	Rahmengerecht zurÅckliefern : 0 xxx xxx 1
\*=====================================================================*/
static	int	getByte8N	( RV *ax )
{
	int  c, o;

/*---------------------------------------------------------------------*/
	switch( ax->restBits )
	{ case 0 :
		if( ax->txWait ) return( 0x7f );
		c = ax->lastByte = TXDataDEQ1( ax );
		if( c < 0 ) return( 0x7f );
		ax->restBits = 3;	/* R0 c5 c4 c3 c2 c1 So R1 */
		return( (( c << 2 ) & 0x7c ) | 0x01 );

	  case 3 :
		o = ax->lastByte;
		c = ax->lastByte = ax->txWait ? -1 : TXDataDEQ1( ax );
		if( c < 0 )
		{ ax->restBits = 0;	/* R0 Sn Sn Sn o8 o7 o6 R1 */
		  return  ( o >> 4 ) | 0x71;
		}
		ax->restBits = 7;	/* R0 c1 So Sn o8 o7 o6 R1 */
		return	  ( o >> 4 ) | 0x11 | (( c & 1 ) << 6 );

	  case 7 :
		ax->restBits = 1;	/* R0 o7 o6 o5 o4 o3 o2 R1 */
		return	( ax->lastByte & 0x7e ) | 0x01;

	  case 1 :
		o = ax->lastByte;
		c = ax->lastByte = ax->txWait ? -1 : TXDataDEQ1( ax );
		if( c < 0 )
		{ ax->restBits = 0;	/* R0 Sn Sn Sn Sn Sn o8 R1 */
		  return  ( o >> 6 ) | 0x7d;
		}
		ax->restBits = 5;	/* R0 c3 c2 c1 So Sn o8 R1 */
		return	  ( o >> 6 ) | 0x05 | (( c & 0x7 ) << 4 );

	  default :
	  case 5 :
		ax->restBits = 0;	/* R0 Sn o8 o7 o6 o5 o4 R1 */
		return	  ( ax->lastByte >> 2 ) | 0x41;
	}
}
/*=====================================================================*\
	Start und Stopbits anhÑngen
	START dddd dddd STOP
	wenn keine Daten nur Stopbits senden
	1 Startbit 8 Datenbits Even Parity 2 Stopbits -> 12 Bit
\*=====================================================================*/
static	int	getByte8E	( RV *ax )
{
	int  c;

/*---------------------------------------------------------------------*/
	if( !ax->restBits )
	{ if( ax->txWait ) return( 0x7f );
	  c = TXDataDEQ1( ax );
	  if( c < 0 ) return( 0x7f );
	  ax->restBits	= 1;
	  ax->outW	= (( c >> 4 ) & 0x0e ) | 0x61;

/*------- Even Parity Bit ---------------------------------------------*/
	  if( c & 1 ) ax->outW	|= 0x10;

	  return( (( c << 2 ) & 0x7c ) | 0x01 );
	}
	ax->restBits = 0;
	return( ax->outW );
}
/*=====================================================================*\
	Start und Stopbits anhÑngen
	START dddd dddd STOP
	wenn keine Daten nur Stopbits senden
	1 Startbit 7 Datenbits Even Parity 3 Stopbits -> 12 Bit
\*=====================================================================*/
static	int	getByte7E	( RV *ax )
{
	int  c;

/*---------------------------------------------------------------------*/
	if( !ax->restBits )
	{ if( ax->txWait ) return( 0x7f );
	  c = TXDataDEQ1( ax );
	  if( c < 0 ) return( 0x7f );

/*------- Even Parity Bit ---------------------------------------------*/
	  if( c & 1 ) c |= 0x80;
	  else	      c &= 0x7f;

	  ax->restBits	= 1;
	  ax->outW	= (( c >> 4 ) & 0x0e ) | 0x71;
	  return( (( c << 2 ) & 0x7c ) | 0x01 );
	}
	ax->restBits = 0;
	return( ax->outW );
}
/*=====================================================================*\
	Start und Stopbits anhÑngen
	START dddd dddd STOP
	wenn keine Daten nur Stopbits senden
	1 Startbit 7 Datenbits kein Parity 4 Stopbits -> 12 Bit
\*=====================================================================*/
static	int	getByte7N	( RV *ax )
{
	int  c;

/*---------------------------------------------------------------------*/
	if( !ax->restBits )
	{ if( ax->txWait ) return( 0x7f );
	  c = TXDataDEQ1( ax ); /* Parity auf 1 */
	  if( c < 0 ) return( 0x7f );

	  c |= 0x80; /* 8. Bit auf 1 -> StopBit */
	  ax->restBits	= 1;
	  ax->outW	= (( c >> 4 ) & 0x0e ) | 0x71;
	  return( (( c << 2 ) & 0x7c ) | 0x01 );
	}
	ax->restBits = 0;
	return( ax->outW );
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
	q->Qdata[ q->Qwrite ] = ( unsigned char ) val;
	q->Qwrite = SUCC( q->Qwrite );
	return( 1 );
}
/*=====================================================================*\
	dequeued len Bytes
\*=====================================================================*/
static	int    vDEQUEUE ( DATA_QUEUE *q, unsigned char __far *buff, int len )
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
#ifdef TSR
	_fmemcpy( buff, q->Qdata + q->Qread, len1 );
#else
	memcpy( buff, q->Qdata + q->Qread, len1 );
#endif
	q->Qread = ( q->Qread + len1 ) & MODULO;

	if( len2 )
	{
#ifdef TSR
	  _fmemcpy( buff + len1, q->Qdata + q->Qread, len2 );
#else
	  memcpy( buff + len1, q->Qdata + q->Qread, len2 );
#endif
	  q->Qread = ( q->Qread + len2 ) & MODULO;
	}
	return( len );
}
/*=====================================================================*\
	queued len bytes von Buff ein
	gibt Anzahl der eingequeueten Bytes zurÅck ( <= len )
\*=====================================================================*/
static	int	vENQUEUE   ( DATA_QUEUE *q, unsigned char __far *buff, int len )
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
#ifdef TSR
	_fmemcpy( q->Qdata + q->Qwrite, buff, len1 );
#else
	memcpy( q->Qdata + q->Qwrite, buff, len1 );
#endif
	q->Qwrite = ( q->Qwrite + len1 ) & MODULO;

	if( len2 )
	{
#ifdef TSR
	  _fmemcpy( q->Qdata + q->Qwrite, buff + len1, len2 );
#else
	  memcpy( q->Qdata + q->Qwrite, buff + len1, len2 );
#endif
	  q->Qwrite = ( q->Qwrite + len2 ) & MODULO;
	}

	return( len );
}
/*=====================================================================*\
	Versionen :
	1  : 1. Version mit Versionsstring
	2  : TXwait int Getbyte8n !! Siemens MSC
	3  : extra Funktion f¸r ISO3309
	4  : Erweiterung 38400 f¸r GSM und mehr als 32 Byte Applbuf
	5  : Zi - Z7
\*=====================================================================*/
static	char AKOVER[] __attribute__((unused)) = "[V110=   5 : "
__DATE__
#ifdef FDEBUG4
" DEBUG"
#endif
" ]";

