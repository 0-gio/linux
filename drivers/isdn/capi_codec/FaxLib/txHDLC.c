/*=====================================================================*\
	Modul : txHDLC.c

	Buff  : 	         | CONTROL | CMD | INFO |
	TX/RX :| FLAG | ADDR | CONTROL | CMD | INFO | CRC1 | CRC2 | FLAG

	Bitstuffing : nach 5 x 1 wird eine 0 eingebaut oder weggenommen

\*=====================================================================*/
#include "T30Modem.h"
#include "HDLC.h"

/*=====================================================================*\
	sinus - Tabelle 50 Hz Träger bei 8000 Hz Abtastrate
	mit 6515 multipliziert
\*=====================================================================*/
#define TX_FLAG		0x77 // Preamble 1s+-15%
#define TX_CRC		0x78
#define TX_DATA		0x79
#define TX_FINISH	0x7a
#define TX_CED		0x7b
#define TX_CNG		0x7c

#define	MAXSIN50	160
static const short sin50[ MAXSIN50 ] =
{
	    0,   256,   511,   766,  1019,  1271,  1521,  1768, 
	 2013,  2255,  2493,  2727,  2958,  3183,  3404,  3619, 
	 3829,  4033,  4231,  4422,  4606,  4784,  4954,  5116, 
	 5270,  5417,  5555,  5684,  5804,  5916,  6019,  6112, 
	 6196,  6270,  6335,  6389,  6434,  6469,  6494,  6509, 
	 6515,  6509,  6494,  6469,  6434,  6389,  6335,  6270, 
	 6196,  6112,  6019,  5916,  5804,  5684,  5555,  5417, 
	 5270,  5116,  4954,  4784,  4606,  4422,  4231,  4033, 
	 3829,  3619,  3404,  3183,  2958,  2727,  2493,  2255, 
	 2013,  1768,  1521,  1271,  1019,   766,   511,   256, 
	    0,  -256,  -511,  -766, -1019, -1271, -1521, -1768, 
	-2013, -2255, -2493, -2727, -2958, -3183, -3404, -3619, 
	-3829, -4033, -4231, -4422, -4606, -4784, -4954, -5116, 
	-5270, -5417, -5555, -5684, -5804, -5916, -6019, -6112, 
	-6196, -6270, -6335, -6389, -6434, -6469, -6494, -6509, 
	-6515, -6509, -6494, -6469, -6434, -6389, -6335, -6270, 
	-6196, -6112, -6019, -5916, -5804, -5684, -5555, -5417, 
	-5270, -5116, -4954, -4784, -4606, -4422, -4231, -4033, 
	-3829, -3619, -3404, -3183, -2958, -2727, -2493, -2255, 
	-2013, -1768, -1521, -1271, -1019,  -766,  -511,  -256, 
};
/*--------------------------------------------------------------------------------*/
/*--------------------------------------------------------------------------------*/
/*--------------------------------------------------------------------------------*/
static void t30txHDLC		( T3x *tp );
static void getNewCommand	( T3x *tp, TXHDLC *hx );
static void itx300			( T3x *tp,  int Bit );
static void itxCNG			( T3x *tp );
static void itxCED			( T3x *tp );
static	int xbuild0			( T3x *tp );
static	int xbuild1			( T3x *tp, int crc );
static void GenCNGTone		( T3x *tp, int *SinInd, short *Buf, int len );

void		t30txHDLCinit	( T3x *tp );

enum
{
	NUMBER_NOT_EVALUATED		= 36,				// just some number, which will not be evaluated 
	CNG_FREQ_RATIO				= 22,				// needed for sine generation. 
													// freq. of CNG: f_CNG = 1100 Hz, 
													// freq. of sin50[] with sampling rate 8 kHz: f_50 = 50 Hz
													// CNG_FREQ_RATIO = f_CNG / f_50
	CNG_PULSE_IN_MS				= 500,				// duration of CNG ON in ms
	CNG_NUM_OF_8KHZ_SAMPLES		= CNG_PULSE_IN_MS * 8,	// number of 8kHz samples during CNG on-period

};


/*================================================================================*\
\*================================================================================*/
void txTONE_Single_CNG_Pulse( T3x *tp )
{
	HDLC_ENQU1( tp, TX_CNG );
	HDLC_ENQU1( tp, NUMBER_NOT_EVALUATED  ); 
    t30txHDLCinit( tp );
	txFUNC_Set( tp, t30txHDLC, CDS( "t30txHDLC, txTONE_Single_CNG_Pulse" ) );

	tp->hdlc_buff_index = 0;
}


/*================================================================================*\
\*================================================================================*/
void	txTONE_CED	( T3x *tp )
{
	msgNoArg( "txTONE_CED" );

	HDLC_ENQU1( tp, TX_CED );
	HDLC_ENQU1( tp, 36  ); 
    t30txHDLCinit( tp );
	txFUNC_Set( tp, t30txHDLC, CDS( "t30txHDLC, txTONE_CED" ) );
	
	tp->hdlc_buff_index = 0;
}
/*================================================================================*\
\*================================================================================*/
void	txHDLC_Preamble( T3x *tp )
{

	HDLC_ENQU1( tp, TX_FLAG );
	HDLC_ENQU1( tp, 36  ); 
	
	t30txHDLCinit( tp );
	tp->txFUNC = t30txHDLC;
	tp->hdlc_buff_index = 0;
}
/*================================================================================*\
\*================================================================================*/
void	txHDLC_Data	( T3x *tp, int data )
{
	if( tp->hdlc_buff_index < HDLC_BUFFSIZE )
	{
		tp->hdlc_buff[ tp->hdlc_buff_index++ ] = (unsigned char ) data;
	}
	HDLC_ENQU1( tp, TX_DATA );
	HDLC_ENQU1( tp, data );
}
/*================================================================================*\
\*================================================================================*/
void	txHDLC_CRC( T3x *tp, int fcsOK )
{
	HDLC_ENQU1( tp, TX_CRC   );
	HDLC_ENQU1( tp, fcsOK );
//	tp->T38state( tp, HDLCDATA );
	PrintMarker();
	DumpHDLC( "->CAPI",/* tp->bKanal,*/ tp->hdlc_buff, tp->hdlc_buff_index );
	tp->hdlc_buff_index = 0;
}
/*================================================================================*\
\*================================================================================*/
void	txHDLC_SigEnd	( T3x *tp )
{
	HDLC_ENQU1( tp, TX_FINISH );
	HDLC_ENQU1( tp, 0 ); 
}
/*=====================================================================*\
\*=====================================================================*/
void	 t30txHDLCinit    ( T3x *tp )
{
	memset( &tp->txhdlc, 0, sizeof( TXHDLC ) );
	tp->txhdlc.outMask = 0x80;
}
/*================================================================================*\
	Zentrale TX-FUNK für Tonal und V.21 HDLC
\*================================================================================*/
static void t30txHDLC ( T3x *tp )
{
	TXHDLC *hx = &tp->txhdlc;
	int		i, count = 0;
#define RUHESAMPLES  (8*75)
	 
	//	infomsg("c");
	while( AQDataFILL(tp)  < AQ_SETPOINT && count++ < MAXLOOPS  )
	{
		switch( hx->phase )
		{
		case 0 :
			getNewCommand( tp, hx );
			if( hx->phase == 0 ) return;
			break;

		case TX_CNG :	
			itxCNG( tp );	// enqueues samples and reduces hx->times
			if( --hx->times <= 0 )
			{
				hx->phase	= 0;
				txFUNC_Off( tp, CDS( "t30txHDLC() TX_CNG" ) );
			}
			break;

		case TX_CED :
			itxCED( tp );	// enqueues samples and reduces hx->times
			if( hx->times <= 0 )
			{
				if( HDLCDataFILL( tp )) // CSI DIS bereits da
				{
					infomsg( "CED75(%d) finished\n" , hx->COUNT1 );	
					for( i = 0; i < RUHESAMPLES; i++ )
					{
						txAnalENQshort( tp, 0 ); // ein bisschen Ruhe vor 300Baud
					}
					hx->phase = 0;
				} 
				else
				{ 
					if( hx->COUNT1 < 30 ) // noch max 30 mal 100msec CED Verlängerung
					{
						hx->times = 100 * 8;
						hx->COUNT1++;
						break;
					} else
					{
						for( i = 0; i < RUHESAMPLES; i++ ) 
						{
							txAnalENQshort( tp, 0 ); // ein bisschen Ruhe vor 300Baud
						}
						count = MAXLOOPS + 1; // --> goto Ende
						infomsg( "CED75(%d) finished\n" , hx->COUNT1);	
						txFUNC_Off( tp, CDS( "t30txHDLC() TX_CED" ) );
					}
				}
			}
			break;

		case TX_FLAG : // 1 sek +- 15% FLAGS ohne Bitstuffing bei START
			if( !xbuild0( tp ) )
			{
				if( --hx->times <= 0 )
				{
					getNewCommand( tp, hx );
					hx->COUNT1	= 0;
					hx->iCRC    = 0xffff;
				}
				else hx->outBYTE = FLAG;
			}
			break;

		case TX_DATA :
			if( !xbuild1( tp, 1 ) )	getNewCommand( tp, hx );
			break;

		case TX_CRC :	  /* 2 Byte CRC raus */
			if( !xbuild1( tp, 0 ) )
			{
				if( hx->times-- )
				{
					hx->outBYTE = (unsigned char) (( ~hx->iCRC ) & 0x0ff );
//infomsg( "(crc %02x)", REVBYTE[hx->outBYTE] );
					

				} else
				{
					hx->outBYTE = FLAG;
					hx->iCRC    = 0xffff;
					//hx->times   = 2;
					hx->times   = 1;		// Peter: auf Anraten des Telegra
					hx->phase   = TX_FLAG;
				}
			}
			break;
		case TX_FINISH :
			if( !xbuild0( tp ) )
			{
				t30txHDLCinit( tp );
				txFUNC_Off( tp, CDS( "t30txHDLC() TX_FINISH" ) );

				for( i = 0; i < 32; i++ ) 
				{
					//infomsg( "_a_" );
					txAnalENQshort( tp, 0 ); // ein bisschen Ruhe vor 300Baud
					//infomsg( "_b_" );
				}
///	infomsg( "-----------> TX-HDLC FINISHed TX-FUNC : NULL <<<<<<<<<");	
				count = MAXLOOPS + 1; // --> goto Ende
				Call( tp, TX_HDLC_SIGEND, CDS( "t30txHDLC(), TX_FINISH, TX_HDLC_SIGEND" ) );
			}
			break;
		}
	}
}
/*=====================================================================*\
	1 Bit raus
\*=====================================================================*/
static	int	 xbuild0  ( T3x *tp )
{	
	TXHDLC *hx = &tp->txhdlc;

	itx300( tp, hx->outBYTE & hx->outMask );
	hx->outMask >>= 1;
	if( !hx->outMask )
	{
		hx->outMask = 0x80;
		return( 0 );		// pv: returns 0, all bits of the byte have been sent
	}
	return( 1 );			// pv: there are still bits of the byte to be sent
}
/*=====================================================================*\
\*=====================================================================*/
static	int	 xbuild1  ( T3x *tp, int crc )
{
	int	bit;
	TXHDLC *hx = &tp->txhdlc;

	bit = hx->outBYTE & hx->outMask;
	itx300( tp, bit );

	if( bit )
	{
		if( crc ) CalcCRC( &hx->iCRC,  CRC1 );

		if( ++hx->COUNT1 == 5 ) // BitStuffing
		{
			hx->COUNT1 = 0;
			itx300( tp, 0 );
		}
	} else
	{
		if( crc ) CalcCRC( &hx->iCRC,  CRC0 );
		hx->COUNT1 = 0;
	}

	hx->outMask >>= 1;
	if( !hx->outMask )
	{
		hx->outMask = 0x80;
		return( 0 );
	}
	return( 1 );
}
/*=====================================================================*\
\*=====================================================================*/
void	GenEchoProtectorTone( T3x *tp, int *SinInd, short *Buf, int len )
{
	int i;

	for( i = 0; i < len; i++ )
	{
		Buf[i] = sin50[ *SinInd ];
		*SinInd += 42; /*----- 2100 Hz / 50 = 42 -----*/
		if( *SinInd >= MAXSIN50) *SinInd -= MAXSIN50;
	}
	txAnalENQ( tp, Buf, len  );
}

/*=====================================================================*\
generates len 8kHz samples for the 1100 Hz calling tone CNG
\*=====================================================================*/
static void GenCNGTone( T3x *tp, int *SinInd, short *Buf, int len )
{
	int i;

	for( i = 0; i < len; i++ )
	{
		Buf[i] = sin50[ *SinInd ];
		*SinInd += CNG_FREQ_RATIO; /*----- 1100 Hz / 50 = 22 -----*/
		if( *SinInd >= MAXSIN50) 
			*SinInd -= MAXSIN50;
	}
	txAnalENQ( tp, Buf, len  );
}

/*=====================================================================*\
	1 Bit in 3.333 msec -> 26.666 Punkte bei 8kHz
	---->	bei jedem 3. Bit 27 Punkte rausgeben
\*=====================================================================*/
static void   itx300	( T3x *tp,  int Bit )
{
	int		i, points, phi, sind;
	short	sinT[27];
	TXHDLC *tx = &tp->txhdlc;

	points	  = tx->nBits ? 27 : 26;
	if( ++tx->nBits > 2 ) tx->nBits = 0;

	if(Bit) phi = 33;  /*----- 1650 Hz -----*/
	else	phi = 37;  /*----- 1850 Hz -----*/

	/*--------------------------------------------------------------------*/
	sind  = tx->SININD;
	for( i = 0; i < points; i++)
	{
		sinT[i] = sin50[ sind ];
		sind += phi;
		if( sind >= MAXSIN50) sind -= MAXSIN50;
	}
	tx->SININD = sind;
	txAnalENQ( tp, sinT, points  );
}

/*=====================================================================*\
\*=====================================================================*/
static void   itxCNG( T3x *tp )
{
#define BSIZE_CNG 512

	int		points;
	short	sinT[BSIZE_CNG];
	TXHDLC *tx = &tp->txhdlc;

	//msgNoArg( "itxCNG()" );

	points = tx->times;
	if( points > BSIZE_CNG ) points = BSIZE_CNG;
	GenCNGTone( tp, &tx->SININD, sinT, points );
	tx->times -= points;
}

/*=====================================================================*\
	1 Bit in 3.333 msec -> 26.666 Punkte bei 8kHz
	---->	bei jedem 3. Bit 27 Punkte rausgeben
\*=====================================================================*/
static void   itxCED	( T3x *tp )
{
#define BSIZE 512
	int		points;
	short	sinT[BSIZE];
	TXHDLC *tx = &tp->txhdlc;

	points = tx->times;
	if( points > BSIZE ) 
		points = BSIZE;
	GenEchoProtectorTone( tp, &tx->SININD, sinT, points );
	tx->times -= points;
}



/*=====================================================================*\
\*=====================================================================*/
static void getNewCommand ( T3x *tp, TXHDLC *hx )
{
	int cmd, arg;

	if( HDLCDataFILL( tp ) < 2 )
	{
		if( hx->phase == TX_FLAG )
		{
			hx->times	= 5;
			hx->outBYTE = FLAG;
			hx->outMask = 0x80;
			hx->COUNT1	= 0;
			hx->iCRC    = 0xffff;
			infomsg( ">>>>> nochmal 5 Flags" );
		}
		return;
	}
	cmd = HDLC_DEQ1( tp );
	arg = HDLC_DEQ1( tp );

	switch( cmd )
	{
	case TX_CNG:	// CNG: 0.5 sec a 1100 Hz, off for 3 sec
		hx->phase	= TX_CNG;
		hx->SININD  = 0;
		hx->COUNT1  = 0;
		hx->times	= CNG_NUM_OF_8KHZ_SAMPLES; // number of samples during CNG_ON-Period
		break;
	case TX_CED : // CED : + 2.6 .. 4.0 sec 2100 Hz + 75 ñ 20 msec Ruhe
		hx->phase	= TX_CED;
		hx->SININD  = 0;
		hx->COUNT1  = 0;
		hx->times	= 3500 * 8; // 2.6 Sek --> 2.8 --> 3.5 Sek wegen Fehlermeldung vom telegra/wg. 1&1 Gateway 
                                // lange Schaltzeit auf T.38
		break;
	case TX_FLAG:
		hx->phase	= TX_FLAG;
		hx->times	= arg;
		hx->outBYTE = FLAG;
		hx->outMask = 0x80;
		hx->COUNT1	= 0;
		hx->iCRC    = 0xffff;
// infomsg( "FLAGS %d", arg );
		break;
	case TX_DATA :
		hx->outBYTE = arg;
		hx->outMask = 0x80;
		hx->phase	= TX_DATA;
//infomsg( "%02x ", REVBYTE[ arg ] );
		break;
	case TX_CRC :
		if( arg == 0 )	hx->outBYTE = 0; // FCS not Okay
		else{
			hx->outBYTE = (unsigned char) (( ~hx->iCRC ) >> 8 );
//infomsg( "(crc %02x)", REVBYTE[hx->outBYTE] );
		}
		hx->times	= 1;
		hx->phase	= TX_CRC;
//infomsg( "CRC %d", arg );
		break;
	case TX_FINISH :
		hx->outMask = 0x80;
		hx->outBYTE = FLAG;
		hx->iCRC    = 0xffff;
		hx->phase	= TX_FINISH;
//infomsg( "FINIFSH" );
		break;
	default :
		infomsg( "<%02x 0x%02x> ????????????\n", cmd, arg );
		break;
	}
}


void DCN_Send( T3x *tp )
{
	msgNoArg( "DCN_Send()" );

	SendOneHDLCCmd( txHDLC_DCN, tp );

}



#if 0
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
static void HDLC_HighSpeedAppByte	( struct t38 *tp, int bb );

/*=====================================================================*\
	ECM HDLC Daten für Modem Bitstuffen und CRC mitrechenen -> TX-Queue
\*=====================================================================*/
static void HDLC_HighSpeedAppByte( struct t38 *tp, int bb )
{
	int i;

	CRCupdate( bb, &tp->ECMcrc );
#if 0
	if( (( bb & 0x81 ) == 0 ) && ( bb != 0x7c ) && (bb != 0x3e) && (bb != 0x7e )) 
	{	tp->ECMbyte <<= ( 8   - tp->ECMbits );
		tp->ECMbyte  |= ( bb >> tp->ECMbits );
		TXDataENQU1( tp, tp->ECMbyte ); 
		tp->ECMbyte = bb;
		tp->ECMones = 0;
		return;
	}
#endif
	for( i = 0; i < 8; i++ )
	{
		tp->ECMbyte <<= 1;
		if( bb & 0x080 )
		{	tp->ECMbyte |= 1;
			tp->ECMones++;
		} else 
			tp->ECMones = 0;
		bb <<= 1;
		tp->ECMbits++;

		if( tp->ECMbits >= 8 ) 
		{ TXDataENQU1( tp, tp->ECMbyte ); 
		  tp->ECMbyte = tp->ECMbits = 0;
		}
		
		if( tp->ECMones >= 5 )
		{
			tp->ECMbyte <<= 1;
			tp->ECMones = 0;
			tp->ECMbits++;
			if( tp->ECMbits >= 8 ) 
			{	TXDataENQU1( tp, tp->ECMbyte ); 
				tp->ECMbyte = tp->ECMbits = 0;
			}
		}
	}
}
/*=====================================================================*\
	FLAGS für Modem generieren -> TX-Queue
\*=====================================================================*/
void HDLC_HighSpeedAppFlags( struct t38 *tp, int number )
{
	tp->ECMones = 0;
	switch( tp->ECMbits )
	{ case 0 : default :
		while( number-- ) TXDataENQU1( tp, FLAG );
		tp->ECMbyte = tp->ECMbits = 0;
		return;
	  case 7 :
		while( number-- )
		{ TXDataENQU1( tp, ( tp->ECMbyte << 1 ));
		  tp->ECMbyte = FLAG;
		}
		return;
	  case 6 :
		while( number-- )
		{ TXDataENQU1( tp, ( tp->ECMbyte << 2 ) | 0x01);
		  tp->ECMbyte = FLAG;
		}
		return;
	  case 5 :
		while( number-- )
		{ TXDataENQU1( tp, ( tp->ECMbyte << 3 ) | 0x03);
		  tp->ECMbyte = FLAG;
		}
		return;
	  case 4 :
		while( number-- )
		{ TXDataENQU1( tp, ( tp->ECMbyte << 4 ) | 0x07);
		  tp->ECMbyte = FLAG;
		}
		return;
	  case 3 :
		while( number-- )
		{ TXDataENQU1( tp, ( tp->ECMbyte << 5 ) | 0x0f);
		  tp->ECMbyte = FLAG;
		}
		return;
	  case 2 :
		while( number-- )
		{ TXDataENQU1( tp, ( tp->ECMbyte << 6 ) | 0x1f);
		  tp->ECMbyte = FLAG;
		}
		return;
	  case 1 :
		while( number-- )
		{ TXDataENQU1( tp, ( tp->ECMbyte << 7 ) | 0x3f);
		  tp->ECMbyte = FLAG;
		}
		return;
	}
}
#endif


