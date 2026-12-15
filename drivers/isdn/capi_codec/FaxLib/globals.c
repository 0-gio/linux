/*======================================================================*\
\*======================================================================*/
#include "T30Modem.h"

/*=====================================================================*\
\*=====================================================================*/
const char *T30commandName	( int cmd  )
{
	//infomsg( "T30commandName 0x%02x \n", cmd );

	switch( cmd  )
	{
	case CSI : return "CSI";
	case CIG : return "CIG";
	case NSF : return "NSF";
	case NSC : return" NSC";
	case DIS : return "DIS"; 
	case FCD : return "FCD";
	case RCP : return "RCP";
	case DTC : return "DTC";
	case FTT : case FTT0 : return "FTT";
	case CFR : case CFR0 : return "CFR";
	case TSI : case TSI0 : return "TSI";
	case DCS : case DCS0 : return "DCS";
	case EOP : case EOP0 : return "EOP";
	case MPS : case MPS0 : return "MPS";
	case DCN : case DCN0 : return "DCN";
	case PIN : case PIN0 : return "PIN";
	case PIP : case PIP0 : return "PIP";
	case EOM : case EOM0 : return "EOM";
	case MCF : case MCF0 : return "MCF";
	case CRP : case CRP0 : return "CRP";
	case RTP : case RTP0 : return "RTP";
	case RTN : case RTN0 : return "RTN";
	case RNR : case RNR0 : return "RNR";
	case RR	 : case RR0  : return "RR";
	case ERR : case ERR0 : return "ERR";
	case NSS : case NSS0 : return "NSS";
	case PPR : case PPR0 : return "PPR";
	case PPS : case PPS0 : return "PPS";
	case EOR : case EOR0 : return "EOR";
	case CTC : case CTC0 : return "CTC";
	case CTR : case CTR0 : return "CTR";
	case PRI_EOP: case PRI_EOP0	:return "PRI EOP";
	case PRI_EOM: case PRI_EOM0	:return "PRI EOM";
	case PRI_MPS: case PRI_MPS0	:return "PRI MPS";
	case PPS_NULL: return "PPS_NULL";
	case TIMER1	:			return "TIMER1";
	case TIMER2	:			return "TIMER2";
	case TIMER3	:			return "TIMER3";
	case TX_HDLC_SIGEND:	return "TX_HDLC_SIGEND";
	default: return "unknown T30 cmd";
	}
}

static void MatchCapabilities_Caller(	T3x *tp );
static void AssumeCapabilities_Callee(	T3x *tp );
static void SetFunctions_Caller(		T3x *tp );
static void SetFunctions_Callee(		T3x *tp );


void DumpHDLC	( char *txt, /*int bKanal,*/ unsigned char *buf, size_t len )
{
	size_t  i;
	char s1[500];

	sprintf( s1, "%s %s [", txt, /*bKanal,*/ T30commandName( buf[2] ));
	if( buf[2] == FCD )
	{
		infomsg( "%sIndex %3d, len %d]\n", s1, REVBYTE[ buf[ 3 ]] + 1, len - 4 );
	}
	else
	{
		if( len > 30 ) len = 30;
		for( i = 0; i < len; ++i )
			sprintf( s1, "%s %02x,", s1, buf[ i ] );
		strcat( s1, "]\n" );
		infomsg( s1 );
	}
}

/*=====================================================================*\
\*=====================================================================*/
void	KennungMerken( T3x *tp, unsigned char *buff )
{
	int	 i;

	for( i = 0; i < 20; i++ ) 
	{
		tp->RemoteID[i] = REVBYTE[ buff[ 19 - i ] ];
		//infomsg( "i %d tp->RemoteID[i] 0x%2x\n", i, tp->RemoteID[i] );
	}
	tp->RemoteID[20] = '\0';
	infomsg( "Kennung \"%s\"\n", tp->RemoteID );

	PrintMarker();
	infomsg( "TSI (Kennung) " );
	infomsg( tp->RemoteID );
	infomsg( "\n" );
}


/*=====================================================================*\
\*=====================================================================*/
int	ModiMerken_RemoteCapabilities( T3x *tp, const unsigned char *buff )
{
	SRemoteCaps * r	= &tp->remoteCaps;

	r->ECM  = 0; 
	r->JPEG = 0;
	r->JBIG = 0;
	r->T6   = 0;
	r->_2D  = 0;
	
	r->sendG3	= ( buff[1] & 0x80 ) ? 1 : 0; /*b9  */
	r->recvG3   = ( buff[1] & 0x40 ) ? 1 : 0; /*b10 */

	if( tp->bCallerNotReceiver && r->sendG3 )
	{
		msgNoArg( "ModiMerken_RemoteCapabilities(): error, This fax sender (originator) can not receive faxes as proposed by the answerer" );
		return 0;
	}



	r->fine		= ( buff[1] & 0x02 ) ? 1 : 0; /*b15 */
	r->_2D		= ( buff[1] & 0x01 ) ? 1 : 0; /*b16 */
	r->maxSpeed = ( buff[1] & 0x3c ) >> 2;	 /*b11,12,13,14 */
	
	//infomsg( "ModiMerken(): no error r->maxSpeed 0x%02x r->fine %d\n", r->maxSpeed, r->fine );


	r->width    = ( buff[2] & 0xc0 ) >> 6;	 /*b17,18 */

	if( tp->bCallerNotReceiver )
	{
		if( r->width == 0x03)
		{
			infomsg( "ModiMerken_RemoteCapabilities(): invalid width 0x%08x", r->width );
			return 0;
		}
	}
	else
	{
		if( r->width )
		{
			infomsg( "ModiMerken_RemoteCapabilities(): width 0x%08x not supported by receiver", r->width );
			return 0;
		}
	}


	r->height   = ( buff[2] & 0x30 ) >> 4;	 /*b19,20 */
	r->lineMS   = ( buff[2] & 0x0e ) >> 1;	 /*b21,22,23 */
	
/*- Felderweiterungen -------------------------------------------------*/
	if( buff[2] & 0x01 ) /* b24 FeldErweiterung */
	{
		r->T6			= ( buff[3] & 0x02 ) ?  1 :   0; /* b31 */
		r->ECM			= ( buff[3] & 0x20 ) ?  1 :   0; /* b27 */
		r->ECMlength	= ( buff[3] & 0x10 ) ? 64 : 256; /* b28 */

		if(  buff[3] & 0x01 /* Felderweiterung bis Bit 68..75 */
			&& buff[4] & 0x01
			&& buff[5] & 0x01
			&& buff[6] & 0x01
			&& buff[7] & 0x01 )
		{ 
			if( buff[8] & 0x10 )
			{
				r->JPEG					= 1;
				r->JPEGFullColorMode 	= buff[8] & 0x08 ? 1 : 0;
				r->JPEGPreferedHufman	= buff[8] & 0x04 ? 1 : 0;
				r->JPEG12BitsPEL		= buff[8] & 0x02 ? 1 : 0;
				r->JPEGnoSubsampling	= buff[9] & 0x80 ? 1 : 0;
				r->JPEGcustomIlluminant	= buff[9] & 0x40 ? 1 : 0;
				r->JPEGNcustomGamut		= buff[9] & 0x20 ? 1 : 0;
			}
			if ( buff[8] & 0x01 )
			{
				r->JBIG |= ( buff[9] & 0x04 ) ? T85_BASIC    : 0; /*b78 */
				r->JBIG |= ( buff[9] & 0x02 ) ? T85_OPTIONAL : 0; /*b79 */
			}
		}
	}
	r->bValid	= 1;

	return 1;
}

/*=====================================================================*\
\*=====================================================================*/
void	ModiMerken_FinalCapabilities_Callee_orig( T3x *tp )
{
	SRemoteCaps * r	= &tp->remoteCaps;
	SActualCaps * a	= &tp->actualCaps;

	a->ECM   				= r->ECM;
	a->JPEG  				= r->JPEG;
	a->JPEGFullColorMode	= r->JPEGFullColorMode;

	//infomsg( "no error r->JPEG %d r->JPEGFullColorMode %d\n", r->JPEG, r->JPEGFullColorMode );

	a->JBIG  				= r->JBIG;
	a->T6    				= r->T6;
	a->_2D   				= r->_2D;
	a->fine					= r->fine;

	a->bValid	= 1;
}


void ModiMerken_FinalCapabilities_Callee( T3x *tp )
{
	AssumeCapabilities_Callee( tp );
	SetFunctions_Callee( tp );
}


static void AssumeCapabilities_Callee( T3x *tp )
{
	const SRemoteCaps * r	= &tp->remoteCaps;
	SActualCaps *		a	= &tp->actualCaps;
	SCfg *				cfg	= &tp->cfg;

	a->ECM   				= r->ECM;
	if( a->ECM && !cfg->bCalleeProposesECM )
	{
		msgNoArg( "AssumeCapabilities_Callee() error: ECM error\n" );
		DCN_EnterState( tp, &RV_No_supported_transfer_mode );
	}

	a->JPEG  				= r->JPEG;
	if( a->JPEG && !cfg->bCalleeProposesJPEGColourMode_ifAllowedByB3Protocol )
	{
		msgNoArg( "AssumeCapabilities_Callee() error: JPEG error 0\n" );
		DCN_EnterState( tp, &RV_No_supported_transfer_mode );
	}

	a->JPEGFullColorMode	= r->JPEGFullColorMode;
	if( a->JPEG && !cfg->bCalleeProposesJPEGColourMode )
	{
		msgNoArg( "AssumeCapabilities_Callee() error: JPEG error 1\n" );
		DCN_EnterState( tp, &RV_No_supported_transfer_mode );
	}

	//infomsg( "no error r->JPEG %d r->JPEGFullColorMode %d\n", r->JPEG, r->JPEGFullColorMode );

	a->JBIG  				= r->JBIG;
	if( a->JBIG && !cfg->bCalleeProposesJBIG )
	{
		msgNoArg( "AssumeCapabilities_Callee() error: JBIG error\n" );
		DCN_EnterState( tp, &RV_No_supported_transfer_mode );
	}

	a->T6    				= r->T6;
	if( a->T6 && !cfg->bCalleeProposesT6 )
	{
		msgNoArg( "AssumeCapabilities_Callee() error: T6 error\n" );
		DCN_EnterState( tp, &RV_No_supported_transfer_mode );
	}

	a->_2D   				= r->_2D;
	if( a->_2D && !cfg->bCalleeProposes2D )
	{
		msgNoArg( "AssumeCapabilities_Callee() error: 2D error\n" );
		DCN_EnterState( tp, &RV_No_supported_transfer_mode );
	}

	a->fine					= r->fine;

	a->bValid	= 1;

}


static void SetFunctions_Callee( T3x *tp )
{
	const SActualCaps * a	= &tp->actualCaps;


	if( a->ECM )
	{
		if( a->T6 )
		{
			tp->fctCollRx	= &fctCollRx_ECM_T6;
		}
		else if( a->_2D )
		{
			tp->fctCollRx	= &fctCollRx_ECM_2DnoT6;
		}
		else if( a->JPEG )
		{
			tp->fctCollRx	= &fctCollRx_ECM_JPEG;
		}
		else
		{
			tp->fctCollRx	= &fctCollRx_ECM_1D;
		}
	}
	else
	{
		if( a->T6 )
		{
			msgNoArg_( "SetFunctions_Callee() error T6" );
			DCN_EnterState( tp, &RV_No_supported_transfer_mode );
		}
		else if( a->_2D )
		{
			tp->fctCollRx	= &fctCollRx_noECM_2DnoT6;
		}
		else if( a->JPEG )
		{
			msgNoArg_( "SetFunctions_Callee() error JPEG" );
			DCN_EnterState( tp, &RV_No_supported_transfer_mode );
		}
		else
		{
			tp->fctCollRx	= &fctCollRx_noECM_1D;
		}
	}

	tp->generateSFF	= tp->fctCollRx->generateSFF;

	infomsg( "SetFunctions_Callee() " );
	infomsg( tp->fctCollRx->name );
	infomsg( "\n" );

}

static void MatchCapabilities_Caller( T3x *tp )
{
	const SRemoteCaps * r	= &tp->remoteCaps;
	SActualCaps * a	= &tp->actualCaps;

	a->ECM	= tp->cfg.bCallerAllowsECM				&& r->ECM;
	a->JPEG	= tp->cfg.bCallerAllowsJPEG && a->ECM	&& r->JPEG;
	a->JBIG	= tp->cfg.bCallerAllowsJBIG 			&& r->JBIG;
	a->T6	= tp->cfg.bCallerAllowsT6	&& a->ECM	&& r->T6;
	a->_2D	= tp->cfg.bCallerAllows2D				&& r->_2D;
}



static void SetFunctions_Caller( T3x *tp )
{
	const SActualCaps *		a			= &tp->actualCaps;
	const unsigned char *	ecmString	= NULL;

	// sff functions
	if( a->T6 )
	{
		tp->fctCollTx	= &fctCollTx_T6;
	}
	else if( a->_2D )
	{
		tp->fctCollTx	= &fctCollTx_2DnoT6;
	}
	else
	{
		tp->fctCollTx	= &fctCollTx_1D;
	}

	tp->codeRun	= tp->fctCollTx->CodeRun;

	if( a->ECM )
	{
		tp->EnqCode					= TxECM_WriteBits;
		ecmString					= CDS( "ECM" );
	}
	else
	{
		tp->EnqCode					= EnqCodeNoECM;
		ecmString					= CDS( "noECM" );
	}

	infomsg( "SetFunctions_Caller() " );
	infomsg( ecmString );
	infomsg( " " );
	infomsg( tp->fctCollTx->name );
	infomsg( "\n" );

}


/*=====================================================================*\
\*=====================================================================*/
void ModiMerken_FinalCapabilities_Caller( T3x *tp )
{
	MatchCapabilities_Caller( tp );
	SetFunctions_Caller( tp );

	tp->actualCaps.bValid	= 1;


	//SFFInitEncoder( tp );
}

/*=====================================================================*\
\*=====================================================================*/
void	ModiMerken_FinalCapabilities_Caller_orig( T3x *tp )
{
	SRemoteCaps * r	= &tp->remoteCaps;
	SActualCaps * a	= &tp->actualCaps;

	if( tp->cfg.bCallerAllowsECM )
	{
		a->ECM   = r->ECM;
	}
	else
	{
		a->ECM   = 0;
	}


	if( tp->cfg.bCallerAllowsJPEG )
	{
		a->JPEG   = r->JPEG;
	}
	else
	{
		a->JPEG   = 0;
	}

	if( tp->cfg.bCallerAllowsJBIG )
	{
		a->JBIG   = r->JBIG;
	}
	else
	{
		a->JBIG   = 0;
	}
	
	if( tp->cfg.bCallerAllowsT6 )
	{
		a->T6   = r->T6;
	}
	else
	{
		a->T6   = 0;
	}

	if( tp->cfg.bCallerAllows2D )
	{
		a->_2D		= r->_2D;
	}
	else
	{	
		a->_2D		= 0;
	}


	if( a->ECM )
	{
		tp->EnqCode	= TxECM_WriteBits;
	}
	else
	{
		tp->EnqCode	= EnqCodeNoECM;
	}

	if( a->_2D || a->T6 )
	{
		tp->codeRun = mmh;
		infomsg( "no error experiment 2D ECM\n" );
	}
	else
	{
		tp->codeRun = encode1D;
	}

	a->bValid	= 1;

	//SFFInitEncoder( tp );
}

/*=====================================================================*\
\*=====================================================================*/
void	DumpRemoteCaps ( int dcs, T3x *tp )
{
	char s[400];
	static const int DISmsec[] = { 20, 40,10, 10, 5, 40, 20, 0 };
	SRemoteCaps * r	= &tp->remoteCaps;

	if( dcs )
	{
		strcpy( s, "Caps DCS:" );
	}
	else
	{
		strcpy( s, "Caps DIS:" );
	}

	if( r->sendG3  ) strcat( s, " TX-G3" );
	if(	r->recvG3  ) strcat( s, " RX-G3" );
	if(	r->fine	) strcat( s, " Fine" );
	if(	r->_2D	) strcat( s, " _2D");
	if(	r->T6    ) strcat( s, " T6");
	if( r->JBIG  ) strcat( s, " JBIG" );
	if( r->JPEG  ) strcat( s, " JPEG" );
	if( r->ECM   ) strcat( s, " ECM" );
	//strcat( s, "\n" );
	strcat( s, " " );

	//sprintf( s, "%s---- Width    %x\n", s, r->width );
	//sprintf( s, "%s---- Height   %x\n", s, r->height );
	//sprintf( s, "%s---- MS       %x = %d msec\n", s, r->lineMS, DISmsec[r->lineMS]  );
	//sprintf( s, "%s---- Maxspeed 0x%2x : ", s, r->maxSpeed );

	sprintf( s, "%s Width %x", s, r->width );
	sprintf( s, "%s	Height %x", s, r->height );
	sprintf( s, "%s MS %x = %d msec", s, r->lineMS, DISmsec[r->lineMS]  );
	sprintf( s, "%s Maxspeed 0x%2x : ", s, r->maxSpeed );


	if( !dcs )		// DIS
		switch( r->maxSpeed )
	{
		
		case 0 : strcat( s,  "V.27ter fallback" );	break;
		case 4 : strcat( s,  "V.27ter" );			break;
		case 8 : strcat( s,  "V.29" );				break;
		case 12: strcat( s,  "V.29 und V.27ter" );	break;
		case 13: strcat( s,  "V27ter, V.29, V.17" );break;
		case 11:
		case 10:
		case 1 :
		case 9:
		case 3:
		case 2 : strcat( s,  "not used" );			break;
		case 5:
		case 7:
		case 15:
		case 6 : strcat( s,  "reserved" );			break;
		case 14: strcat( s,  "V.33, V.29, V.27 (according to Telegra)" );			break;
	}
	else	// DCS

	{

		switch( r->maxSpeed )
		{
			case 0 : strcat( s,  "2400 V.27ter");	break;
			case 4 : strcat( s,  "4800 V.27ter" );	break;
			case 8 : strcat( s,  "9600 V.29" );		break;
			case 12: strcat( s,  "7200 V.29" );		break;
			case 1 : strcat( s,  "14400 V.17" );	break;
			case 5 : strcat( s,  "12000 V.17" );	break;
			case 9 : strcat( s,  "9600 V.17" );		break;
			case 13: strcat( s,  "7200 V.17" );		break;
			case 6:
			case 2 : strcat( s,  "invalid" );		break;
			case 7:
			case 14:
			case 10:
			case 3 : strcat( s,  "reserved" );		break;
		}
		
	}
	strcat( s, "\n" );
	infomsg( s );
}

void DumpCallersLocalCaps( const T3x *tp )
{
	const SDCS *		p	= tp->pDCSParms;
	const SActualCaps * a	= &tp->actualCaps;
	char s[400];
	static const int DISmsec[] = { 20, 40,10, 10, 5, 40, 20, 0 };

	strcpy( s, "Caller's Local Caps DCS:" );

	assert( p );
	//if(	p->fine	) strcat( s, " Fine, " );
	if(	a->fine	) strcat( s, " Fine, " );

	if( a->_2D )
	{
		strcat( s, "2D " );
	}

	if( a->ECM )
	{
		strcat( s, "ECM " );
	}

	if( a->T6 )
	{
		strcat( s, "T6 " );
	}

	sprintf( s, "%s Width %x ",	s, p->width );
	sprintf( s, "%s	Height %x ", s, p->height );
	sprintf( s, "%s MS %x = %d msec ", s, p->minScanLineTime_T_x, DISmsec[p->minScanLineTime_T_x]  );


	switch( p->speed )
	{
		case 0	 : strcat( s,  "2400 V.27ter ");	break;
		case 4	 : strcat( s,  "4800 V.27ter " );	break;
		case 8	 : strcat( s,  "9600 V.29 " );		break;
		case 12	 : strcat( s,  "7200 V.29 " );		break;
		case 1	 : strcat( s,  "14400 V.17 " );		break;
		case 5	 : strcat( s,  "12000 V.1 7" );		break;
		case 9	 : strcat( s,  "9600 V.17 " );		break;
		case 13  : strcat( s,  "7200 V.17 " );		break;
		case 6:
		case 2	 : strcat( s,  "invalid " );		break;
		case 7:
		case 14:
		case 10:
		case 3	 : strcat( s,  "reserved " );		break;
	}

	strcat( s, "\n" );
	infomsg( s );

}

/*=====================================================================*\
\*=====================================================================*/
void ModemBitsZusammenbauen ( T3x *tp, int maske, int val )
{
	int bit;

	do
	{
		bit = val & maske ? 1 : 0;
#if 0
		if( tp->RemoteECM )t30checkHDLC( tp, bit, 0  );
		else
		{
			tp->OutByte = ( tp->OutByte << 1 ) | bit;
			tp->OutBits++;
			if( tp->OutBits >= 8 )
			{
				RXDataENQU1( tp, tp->OutByte );
				tp->OutBits = tp->OutByte = 0;
			}
		}
#endif
		maske >>=1;
	} while( maske );
}

unsigned char GetFacsimileControlField( T3x *tp )
{
	unsigned char * buf	= tp->rxhdlc.buff;

	assert( buf );
	if( buf )
	{
		return tp->rxhdlc.buff[2] & 0x0ff;
	}
	else
	{
		return 0;
	}
}

unsigned char Get2ndFacsimileControlField( T3x *tp )
{
	unsigned char * buf	= tp->rxhdlc.buff;

	assert( buf );
	if( buf )
	{
		return tp->rxhdlc.buff[3] & 0x0ff;
	}
	else
	{
		return 0;
	}
}


const unsigned char * GetAdrOfFacsInfoField( T3x *tp )
{
	return tp->rxhdlc.buff + 3;
}


void SendOneHDLCCmd( FP_txHDLC txHDLC, T3x *tp )
{
	txHDLC_Preamble( tp );
	txHDLC( tp );
	txHDLC_SigEnd( tp );
		
}

void SendTwoHDLCCmds( FP_txHDLC txHDLC0, FP_txHDLC txHDLC1, T3x *tp )
{
	txHDLC_Preamble( tp );
	txHDLC0( tp );
	txHDLC1( tp );
	txHDLC_SigEnd( tp );
		
}
	
