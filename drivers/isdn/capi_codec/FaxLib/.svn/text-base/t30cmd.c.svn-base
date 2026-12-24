/*================================================================================*\
\*================================================================================*/
#include "T30Modem.h"




//static void	generateHDLCpacket(				T3x *tp, int controlByte, 
//											int t30cmd, unsigned char *buffer, size_t bufferLen );
static void SetFirstTwoBytesOfDCSandCTC(	T3x *tp, unsigned char * v0, unsigned char * v1 );

/*================================================================================*\
	SenderId : wird umgekehrt und in reversed Bitorder versandt
\*================================================================================*/
void	txHDLC_CSI 	( T3x *tp )
{
	unsigned char temp[21];

	infomsg( "txHDLC_CSI()\n" );

	convSenderID( tp->LocalID, temp );
	generateHDLCpacket( tp, CONTROL0, CSI, temp, 20 );
}
/*================================================================================*\
	Parameter des Empfängers
\*================================================================================*/
void	txHDLC_DIS 	( T3x *tp )
{
	unsigned char v[10];
	SCfg * cfg	= &tp->cfg;

	infomsg( "txHDLC_DIS(): speed 0x%02x\n", cfg->DISRate );

	v[0]  = 0;
	v[1]  = ( unsigned char	) ( ( cfg->DISRate & 0x0f ) << 2 );
	v[1] |= 0x40; // G3 receiver
	v[1] |= 0x02; // fine

	if( cfg->bCalleeProposes2D )
	{
		v[1] |= 0x01; 
	}

	v[2]  = ( unsigned char ) ( ( cfg->DISPaperWidth  & 0x03 ) << 6 );
	v[2] |= ( unsigned char ) ( ( cfg->DISPaperLength & 0x03 ) << 4 );
	v[2] |= ( unsigned char ) ( ( cfg->DISMinScanLineTime     & 0x07 ) << 1 );
	v[2] |= 1;

    v[3]  = 0;

	if( cfg->bCalleeProposesECM )
	{
		v[3] |= 0x20; // ECM an
	}
	if( cfg->bCalleeProposesT6 )
	{
		v[3] |= 0x02; /* T6 codierung possible */
	}
	v[3] |= 1;

	v[4]  = 1;		/* Extension */
	v[5]  = 1; 	/* 0100 1001 : 300x300 + metric prefered + Extension */
	v[6]  = 1;		/* Extension */
	v[7]  = 1;		/* Extension */
	v[8]  = 1; 

	if( cfg->bCalleeProposesJPEGColourMode )
	{
		v[8] |= 0x08;	// JPEG coding 
		v[8] |= 0x10;	// Full colour mode
	}
	

//	v[9]  = 0x06; 	// T85 JBIG basic & optional
	v[9]  = 0;
	generateHDLCpacket( tp, CONTROL1, DIS, v, 10 );
}


/*=====================================================================*\
	SenderId : wird umgekehrt und in reversed Bitorder versandt
\*=====================================================================*/
/*
void	t38_sendTSI 	( struct t38 *tp )
{
	unsigned char 		temp[21];
	
	convSenderID( tp->LocalID, temp );
	generateHDLCpacket( tp, CONTROL0, TSI, temp, 20 );
}
*/

/*=====================================================================*\
	SenderId : wird umgekehrt und in reversed Bitorder versandt
\*=====================================================================*/
void txHDLC_TSI( T3x *tp ) // pv
{
	unsigned char 		temp[21];

	convSenderID( tp->LocalID, temp );
	//generateHDLCpacket( tp, CONTROL1, TSI, temp, 20 ); //orig
	generateHDLCpacket( tp, CONTROL0, TSI, temp, 20 );
}


/*=====================================================================*\
\*=====================================================================*/
void	txHDLC_CFR ( T3x *tp )
{
	generateHDLCpacket( tp, CONTROL1, CFR0, NULL, 0 );
}
/*=====================================================================*\
\*=====================================================================*/
void	txHDLC_FTT0	( T3x *tp )
{
	generateHDLCpacket( tp, CONTROL1, FTT0, NULL, 0 );
}
/*=====================================================================*\
\*=====================================================================*/
void	txHDLC_MCF0 ( T3x *tp )
{
	generateHDLCpacket( tp, CONTROL1, MCF0, NULL, 0 );
}

/*=====================================================================*\
\*=====================================================================*/
void	txHDLC_EOP	( T3x *tp )
{
	generateHDLCpacket( tp, CONTROL1, EOP, NULL, 0 );
}
/*=====================================================================*\
\*=====================================================================*/
void	txHDLC_MPS	( T3x *tp )
{
	generateHDLCpacket( tp, CONTROL1, MPS, NULL, 0 );
}
/*=====================================================================*\
\*=====================================================================*/

void	txHDLC_RTN0( T3x *tp )
{
	generateHDLCpacket( tp, CONTROL1, RTN0, NULL, 0 );
}
/*=====================================================================*\
\*=====================================================================*/
void	txHDLC_DCN	( T3x *tp )
{
	generateHDLCpacket( tp, CONTROL1, DCN, NULL, 0 );
}/*=====================================================================*\
\*=====================================================================*/
void	txHDLC_RR	( T3x *tp )
{
	generateHDLCpacket( tp, CONTROL1, RR, NULL, 0 );
}
/*================================================================================*\
\*================================================================================*/
void	convSenderID   (  const unsigned char *senderID, unsigned char *convSender )
{
	unsigned char act;
	int  i, len;

/*---------------------------------------------------------------------*/
	len = ( unsigned int ) strlen( (char *) senderID ) - 1;
	if( len > MAX_ID_LENGTH - 2 ) 
		len = MAX_ID_LENGTH - 2;
	for( i = 0; i < 20; i++, len-- )
	{ act = (unsigned char) ( len >= 0 ? senderID[ len ] : ' ' );
#if 0
	  if( ( act >= '0' && act <= '9' ) || act == ' ' || act == '+');
	  else act = ' ';
#endif
	  convSender[ i ] = REVBYTE[ act ];
	  //infomsg( "convSenderID() convSender[ i ] 0x%08x\n", convSender[i] );
	}
}
/*=====================================================================*\
	Generiert T38Paket mit HDLC und FCS
	wenn letztes HDLC Commando wird ein signalEnd generiert
	Präambel muß vorher gesendet werden
\*=====================================================================*/
/*static*/ void	generateHDLCpacket( T3x *tp, int controlByte, 
							   int t30cmd, 
							   unsigned char *buffer, size_t bufferLen )
{
	size_t  i;

	txHDLC_Data( tp, ADDRESS );
	txHDLC_Data( tp, controlByte );
	txHDLC_Data( tp, t30cmd );
	for( i = 0; i < bufferLen; i++ ) 
		txHDLC_Data( tp, buffer[i] );
	txHDLC_CRC( tp, 1 );

}
/*=====================================================================*\
\*=====================================================================*/
void	txHDLC_PPR ( T3x *tp )
{
	int val, i;

	txHDLC_Data( tp, ADDRESS );
	txHDLC_Data( tp, CONTROL1 );
	txHDLC_Data( tp, PPR0 );
	for(  i = 0; i < 256; i += 8 )
	{ val = 0;
	  if( tp->ecmdata[i  ].valid != 1 ) val |= 0x80;
	  if( tp->ecmdata[i+1].valid != 1 ) val |= 0x40;
	  if( tp->ecmdata[i+2].valid != 1 ) val |= 0x20;
	  if( tp->ecmdata[i+3].valid != 1 ) val |= 0x10;
	  if( tp->ecmdata[i+4].valid != 1 ) val |= 0x08;
	  if( tp->ecmdata[i+5].valid != 1 ) val |= 0x04;
	  if( tp->ecmdata[i+6].valid != 1 ) val |= 0x02;
	  if( tp->ecmdata[i+7].valid != 1 ) val |= 0x01;
	  txHDLC_Data( tp, val  );
	}
	txHDLC_CRC( tp, 1 );
}

/*=====================================================================*\
\*=====================================================================*/
void	txHDLC_CTR	( T3x *tp )
{
	generateHDLCpacket( tp, CONTROL1, CTR0, NULL, 0 );
}

/*=====================================================================*\
\*=====================================================================*/
void	txHDLC_ERR	( T3x *tp )
{
	generateHDLCpacket( tp, CONTROL1, ERR0, NULL, 0 );
}

/*=====================================================================*\
\*=====================================================================*/
void	txHDLC_RNR 	( T3x *tp )
{
	generateHDLCpacket( tp, CONTROL1, RNR, NULL, 0 );
}
#if 0
/*=====================================================================*\
\*=====================================================================*/
static void	generalPacket( struct t38 *tp, int msgType,
						   struct DataField *datafields,
						   size_t numDataFields )
{
	struct UDPTLPacket packet;
	struct IFPPacket *ifp = &packet.primary_ifp_packet;

/*---------------------------------------------------------------------*/
	packet.error_recovery_type = error_recovery_secondary_ifp_packets;
	packet.error_recovery.secondary_ifp_packets.npackets = 0;
	packet.primary_ifp_packet.len_data_fields = numDataFields;

	ifp->type_of_msg = msgType;
	ifp->data_fields = datafields;

/*- und raus ----------------------------------------------------------*/
	t38_send_udptl( tp, &packet);
}

/*=====================================================================*\
	Sendet V21 Paket wie von CAPI empfangen
	- die 2 CRC Bytes werden abgezogen, da vom Gateway erzeugt 
\*=====================================================================*/
void	t38_sendCMD	( struct t38 *tp, int v21 )
{
	struct UDPTLPacket packet;
	struct IFPPacket *ifp = &packet.primary_ifp_packet;
	struct DataField datafields[2];
	RXHDLC *hd = v21 ? &tp->rxhdlc : tp->pRxECM;

	if( v21 && hd->cmdNumber == 0 )t38_Preamble( tp );
/*---------------------------------------------------------------------*/
	datafields[0].field_type = fieldtype_hdlc_data;
	datafields[0].len_field_data = ( u16 ) hd->CMDLENGTH - 2;
	datafields[0].field_data = hd->buff;

/*- FCS Ok ------------------------------------------------------------*/
	if( hd->buff[1] == CONTROL1 ) infomsg( ">>> t38_sendCMD ENDE" );
	datafields[1].field_type = v21 && hd->buff[1] == CONTROL1 ?
		fieldtype_hdlc_fcs_OK_sig_end : fieldtype_hdlc_fcs_OK;
	datafields[1].len_field_data = 0;
	datafields[1].field_data = NULL;

/*---------------------------------------------------------------------*/
	packet.error_recovery_type = error_recovery_secondary_ifp_packets;
	packet.error_recovery.secondary_ifp_packets.npackets = 0;
	packet.primary_ifp_packet.len_data_fields = 2;
	
	ifp->type_of_msg = v21 ? t30_data_v21 : tp->t38ModemDataType;
	ifp->data_fields = datafields;
	t38_send_udptl( tp, &packet);

/* End of Signal */
		//if( controlByte == CONTROL1 ) // final CMD
	//	generalPacket( tp, t30_ind_no_signal, NULL, 0 );
}
/*=====================================================================*\
\*=====================================================================*/
void	t38_sendECM_SIGEND( struct t38 *tp )
{
	struct UDPTLPacket packet;
	struct IFPPacket *ifp = &packet.primary_ifp_packet;
	struct DataField datafield;


/*- FCS Ok SigEnd -----------------------------------------------------*/
infomsg( ">>> t38_sendCMD ENDE" );
	datafield.field_type = fieldtype_hdlc_sig_end;
	datafield.len_field_data = 0;
	datafield.field_data = NULL;

/*---------------------------------------------------------------------*/
	packet.error_recovery_type = error_recovery_secondary_ifp_packets;
	packet.error_recovery.secondary_ifp_packets.npackets = 0;
	packet.primary_ifp_packet.len_data_fields = 1;
	
	ifp->type_of_msg = tp->t38ModemDataType;
	ifp->data_fields = &datafield;
	t38_send_udptl( tp, &packet);
	generalPacket( tp, t30_ind_no_signal, NULL, 0 );

}
/*=====================================================================*\
	Sendet V21 Paket wie von CAPI empfangen
	- die 2 CRC Bytes werden abgezogen, da vom Gateway erzeugt 
\*=====================================================================*/
void	t38_sendV21data	( struct t38 *tp, unsigned char *buf, int len  )
{
	struct DataField datafields;

	if( buf )
	{
		datafields.field_type = fieldtype_hdlc_data;
		datafields.len_field_data = ( u16 ) len;
		datafields.field_data = buf;
	} else
	{
		datafields.field_type = len;
		datafields.len_field_data = ( u16 ) 0;
		datafields.field_data = NULL;
	}
	generalPacket( tp, t30_data_v21, &datafields, 1 );
}
/*=====================================================================*\
	Sendet V21 Paket wie von CAPI empfangen
	- die 2 CRC Bytes werden abgezogen, da vom Gateway erzeugt 
\*=====================================================================*/
void	t38_sendTrainingCMD	( struct t38 *tp  )
{
	generalPacket( tp, tp->t38ModemTraining, NULL, 0 );
}
/*=====================================================================*\
	Sendet V21 Paket wie von CAPI empfangen
	- die 2 CRC Bytes werden abgezogen, da vom Gateway erzeugt 
\*=====================================================================*/
void	t38_sendModemData	( struct t38 *tp, unsigned char *buf, size_t len,int finish )
{
	struct DataField datafields;

	if( buf )
	{
//		datafields.field_type =  finish ? fieldtype_t4_non_ecm_sig_end : fieldtype_t4_non_ecm_data;
		datafields.field_type =  fieldtype_t4_non_ecm_data;
		datafields.len_field_data = ( u16 ) len;
		datafields.field_data = buf;
		generalPacket( tp, tp->t38ModemDataType, &datafields, 1 );
	}

	if( finish )
	{
		generalPacket( tp, t30_ind_no_signal, NULL, 0 );
		infomsg( ">>>> t38 send Modemdata : T30_ind NoSignal <<<<<" );
	}

}
/*=====================================================================*\
	CNG : 500 msec 1100 Hertz
\*=====================================================================*/
void	 t38_cng_from_capi(struct t38 *tp )
{
infomsg( "CNG from Capi" );
	generalPacket( tp, t30_ind_cng, NULL, 0 );
	generalPacket( tp, t30_ind_no_signal, NULL, 0 );
}
/*=====================================================================*\
	CED : + 2.6 .. 4.0 sec 2100 Hz + 75 ñ 20 msec Ruhe
\*=====================================================================*/
void	 t38_ced_from_capi(struct t38 *tp )
{
	if( tp->bT38SendCED )
	{
		generalPacket( tp, t30_ind_ced, NULL, 0 );
		tp->bT38SendCED = 0;
		infomsg( "CED from Capi --> T38" );
	} else infomsg( "CED from Capi nicht weitergeleitet" );
//	generalPacket( tp, t30_ind_no_signal, NULL, 0 );
}
/*=====================================================================*\
\*=====================================================================*/
void	t38_Preamble	( struct t38 *tp )
{
	infomsg( ">>> T38 Preamble --------------" );
	generalPacket( tp, t30_ind_v21_preamble, NULL, 0 ); 
}
/*=====================================================================*\
\*=====================================================================*/
void	t38_TrainTCF	( struct t38 *tp, int speed )
{
	switch( speed   )
	{ 
	case	nB2400 :
		generalPacket( tp, t30_ind_v27_2400_training, NULL, 0 );
		break;
	case	nB4800 :
		generalPacket( tp, t30_ind_v27_4800_training, NULL, 0  );
		break;
	case	nB7200 :
		generalPacket( tp, t30_ind_v29_7200_training, NULL, 0  );
		break;
	case	nB9600 :
		generalPacket( tp, t30_ind_v29_9600_training, NULL, 0  );
		break;
	default    :	
	case nB14400 :
		generalPacket( tp, t30_ind_v17_14400_short_training, NULL, 0  );
		break;
	}
}
/*=====================================================================*\
\*=====================================================================*/
void	t38_sendDCN0( struct t38 *tp )
{
//TXDataENQ1( tp, NCPDtxPolling( tp->bKanal ) ? DCN : DCN0 );
	generateHDLCpacket( tp, CONTROL1, DCN0, NULL, 0 );
}
#if 0

/*=====================================================================*\
	SenderId : wird umgekehrt und in reversed Bitorder versandt
\*=====================================================================*/
void	t38_sendTSI 	( struct t38 *tp )
{
	unsigned char 		temp[21];
	
	convSenderID( tp->LocalID, temp );
	generateHDLCpacket( tp, CONTROL0, TSI, temp, 20 );
}
/*=====================================================================*\
	SenderId : wird umgekehrt und in reversed Bitorder versandt
\*=====================================================================*/
void	t38_sendCSI 	( struct t38 *tp )
{
	unsigned char temp[21];
	
	convSenderID( tp->LocalID, temp );
	generateHDLCpacket( tp, CONTROL0, CSI, temp, 20 );
}
/*=====================================================================*\
\*=====================================================================*/
void	t38_sendDCN ( struct t38 *tp )
{
	/// txPolling( tp->bKanal ) ? DCN0 : DCN );
	generateHDLCpacket( tp, CONTROL1, DCN, NULL, 0 );

}
/*=====================================================================*\
\*=====================================================================*/
void	t38_sendFTT ( struct t38 *tp )
{
//	TXDataENQ1( tp, NCPDtxPolling( tp->bKanal ) ? FTT : FTT0 );
	generateHDLCpacket( tp, CONTROL1, FTT0, NULL, 0 );
}

/*=====================================================================*\
\*=====================================================================*/
#if 0
void	t30_sendCMD	( struct t38 *tp )
{
//	DumpHDLC( "->CAPI", tp->hdlc_buff, tp->hdlc_buff_index );
	TXDataENQU1( tp, tp->hdlc_buff_index  );
	TXDataENQU ( tp, tp->hdlc_buff, tp->hdlc_buff_index );

// ggf. Sender initialisieren -------
	if( !tp->txFUNC )
	{
		unsigned short tmp[ 128 ];
		int i, fill;

        t30txHDLCinit( tp );
		AQDataQinit( tp );

		for( i = 0; i < 3; i++ )
		{
			t30txHDLC( tp );
			fill = AQDataFILL( tp ) / 2;
			if( fill > 128 ) fill = 128;
			AQDataDEQ( tp, (unsigned char * ) tmp, fill * 2 );
			t38_send_capi( tp, tmp, fill );
		}
		tp->txFUNC = t30txHDLC; puts( "TX-FUNC : TXHDLC!!" );
	}
}

/*=====================================================================*\
\*=====================================================================*/
#define T35_COUNTRYCODE 0x04
#define T35_AVM_BYTE1	0x81
#define T35_AVM_BYTE2	0x01
#define NSF_AVM_FAX		0x01
#define NSF_AVM_CONTROLLER	0x00
#define NSF_AVM_G3C		0x20
#ifdef RD_64KB
void	sendNSF	( struct t38 *tp )
{
	
	unsigned char bb[10];

	bb[0] = CONTROL0;
	bb[1] =    7;
	bb[2] =  NSF;
	bb[3] = T35_COUNTRYCODE;
	bb[4] = T35_AVM_BYTE1;
	bb[5] = T35_AVM_BYTE2;
	bb[6] = NSF_AVM_FAX;
	bb[7] = NSF_AVM_CONTROLLER;
#ifdef RD_B1
	bb[7] |= 0x01;	/* B1	 Kennung 000 00001 */
#elif  defined( ARM_CC )
	bb[7] |= 0x02;	/* C4	 Kennung 000 00010 */
#elif  defined( RD_FRITZ  )
	bb[7] |= 0x03;	/* Fritz Kennung 000 00011 */
#endif
	bb[8] = NSF_AVM_G3C;	/* G3c Prop Version 0 */
	TXDataENQ ( tp, bb, 9 );
	debug_KS( tp->bKanal, "NSF gesendet !!\n" );
}
#endif
/*=====================================================================*\
\*=====================================================================*/
void	checkNSF	( struct t38 *tp, unsigned char *bb )
{

#ifdef RD_64KB
	if( bb[3] == T35_COUNTRYCODE
	 &&	bb[4] == T35_AVM_BYTE1
	 && bb[5] == T35_AVM_BYTE2
	 && bb[6] == NSF_AVM_FAX )
	{ 
#ifdef FDEBU
		CA_PRINTF( "Hier ham wir ein AVM FAX 0x%02x 0x%02x 0x%02x 0x%02x 0x%02x 0x%02x 0x%02x\n", 
		 bb[2],bb[3],bb[4],bb[5], bb[6], bb[7], bb[8] );
#endif
		NCPDremoteIsAVMcontroller(tp->bKanal) = 1;

	}
	else
#endif
	{ 
#ifdef FDEBUG
		char s[100]; sprintf( s, "KEIN AVM NSF 0x%02x CountryCode 0x%02x : 0x%02x 0x%02x 0x%02x 0x%02x 0x%02x\n", 
		 bb[2],bb[3],bb[4],bb[5], bb[6], bb[7],bb[8] );	  debug_KS( tp->bKanal, s );
#endif
	}
}
/*=====================================================================*\
\*=====================================================================*/
void	sendCRP 	( struct t38 *tp )
{
	TXDataENQ1( tp, CONTROL1 );
	TXDataENQ1( tp, 1   );
	TXDataENQ1( tp, NCPDtxPolling( tp->bKanal ) ? CRP : CRP0 );
}
/*=====================================================================*\
\*=====================================================================*/
void	sendRNR 	( struct t38 *tp )
{
	TXDataENQ1( tp, CONTROL1 );
	TXDataENQ1( tp, 1   );
	TXDataENQ1( tp, NCPDtxPolling( tp->bKanal ) ? RNR : RNR0 );
}
/*=====================================================================*\
\*=====================================================================*/
void	sendERR	( struct t38 *tp )
{
	TXDataENQ1( tp, CONTROL1 );
	TXDataENQ1( tp, 1  );
	TXDataENQ1( tp, NCPDtxPolling( tp->bKanal ) ? ERR : ERR0 );
}
/*=====================================================================*\
\*=====================================================================*/
void	sendCTR	( struct t38 *tp )
{
	TXDataENQ1( tp, CONTROL1 );
	TXDataENQ1( tp, 1  );
	TXDataENQ1( tp, NCPDtxPolling( tp->bKanal ) ? CTR : CTR0 );
}
/*=====================================================================*\
\*=====================================================================*/
void	sendRR	( struct t38 *tp )
{
	TXDataENQ1( tp, CONTROL1 );
	TXDataENQ1( tp, 1   );
	TXDataENQ1( tp, NCPDtxPolling( tp->bKanal ) ? RR0 : RR );
}
/*=====================================================================*\
\*=====================================================================*/
void	sendCTC	( struct t38 *tp, int rate )
{
	TXDataENQ1( tp, CONTROL1 );
	TXDataENQ1( tp, 3   );
	TXDataENQ1( tp, NCPDtxPolling( tp->bKanal ) ? CTC0 : CTC );
	TXDataENQ1( tp, 0 );
	TXDataENQ1( tp, ( rate << 2 ) & 0x03c   );
}
/*=====================================================================*\
\*=====================================================================*/
void	sendPPR ( struct t38 *tp )
{
	int val, i;

	TXDataENQ1( tp, CONTROL1 );
	TXDataENQ1( tp, 33  );
	TXDataENQ1( tp, NCPDtxPolling( tp->bKanal ) ? PPR : PPR0 );
	for(  i = 0; i < 256; i += 8 )
	{ val = 0;
	  if( tp->ecmdata[i  ].valid != 1 ) val |= 0x80;
	  if( tp->ecmdata[i+1].valid != 1 ) val |= 0x40;
	  if( tp->ecmdata[i+2].valid != 1 ) val |= 0x20;
	  if( tp->ecmdata[i+3].valid != 1 ) val |= 0x10;
	  if( tp->ecmdata[i+4].valid != 1 ) val |= 0x08;
	  if( tp->ecmdata[i+5].valid != 1 ) val |= 0x04;
	  if( tp->ecmdata[i+6].valid != 1 ) val |= 0x02;
	  if( tp->ecmdata[i+7].valid != 1 ) val |= 0x01;
#ifdef FDEBUG
	  CA_PRINTF( " 0x%02x", val );
#endif
	  TXDataENQ1( tp, val  );
	}
}
/*=====================================================================*\
\*=====================================================================*/
void	sendCIG 	( struct t38 *tp )
{
	TXDataENQ1( tp, CONTROL0 );
	TXDataENQ1( tp, 21  );
	TXDataENQ1( tp, CIG );
	TXDataENQ ( tp, (unsigned char *) NCPDgetStationID( tp->bKanal ), 20 );
}

/*=====================================================================*\
	Parameter des Empfängers
\*=====================================================================*/
void	sendDTC 	( struct t38 *tp, int G3, int speed, int fine, int width,
					  int height, int ms )
{
	unsigned char v[20];

	v[0] = CONTROL1;
	v[1] = 11;
	v[2] = DTC;
	v[3] = 0;
/* Byte 1 */
	v[4] = ( unsigned char	) ( ( speed & 0x0f ) << 2 );
	if( G3	 ) v[4] |= 0x40;
	if( fine ) v[4] |= 0x02;
#ifdef RD_B1 /* klappt nur mit ECM auf B1 */ 
	if( RD_DEVID >= 100 && NCPDs[ tp->bKanal ].use2D ) v[4] |= 1; /* _2D codierung possible */
#else
	if( NCPDs[ tp->bKanal ].use2D ) v[4] |= 1; /* _2D codierung possible */
#endif
/* Byte 2 */	
	v[5]  = ( unsigned char ) ( ( width  & 0x03 ) << 6 );
	v[5] |= ( unsigned char ) ( ( height & 0x03 ) << 4 );
	v[5] |= ( unsigned char ) ( ( ms     & 0x07 ) << 1 );
	v[5] |= 1;
/* Byte 3 */	
	v[6]  = (unsigned char) ( NCPDs[ tp->bKanal ].useECM ? 0x20 : 0x00 );
	if( NCPDs[ tp->bKanal ].useT6 ) v[6] |= 0x02; /* T6 codierung possible */
 	v[6] |= 1;
/* Byte 4 */	
	v[7]  = 1;		/* Extension */
/* Byte 5 */	
	v[8]  = 0x49; 	/* 0100 1001 : 300x300 + metric prefered + Extension */
/* Byte 6 */	
	v[9]  = 1;		/* Extension */
/* Byte 7 */	
	v[10]  = 1;		/* Extension */
/* Byte 8 */	
	v[11]  = 0x19; 	/* 0001 1001 : JPEG + full color + Extension */
	if( !NCPDs[ tp->bKanal ].useECM ) v[11] = 1;
/* Byte 9 */	
	v[12]  = 0; 	/* no Extension */
#ifdef JBIG_T85
	if(  NCPDs[ tp->bKanal ].useJBIG ) 
	{	v[12] |= 0x04; 	/* T85 JBIG basic    */
		v[12] |= 0x02; 	/* T85 JBIG optional */
	}
#endif
	TXDataENQ( tp, v, 13 );

#ifdef FDEBUG
{ char s[50]; sprintf( s, "DTC< 0x%x 0x%x 0x%x> speed %d\n", v[4], v[5], v[6], speed );  debug_KS( tp->bKanal, s);}
#endif
}


/*=====================================================================*\
\*=====================================================================*/
void	sendPPS_NULL	( struct t38 *tp )
{
	TXDataENQ1( tp, CONTROL1 );
	TXDataENQ1( tp, 5   );
	TXDataENQ1( tp, NCPDtxPolling( tp->bKanal ) ? PPS0 : PPS );
	TXDataENQ1( tp, PPS_NULL );
	TXDataENQ1( tp, REVBYTE[ tp->SEITEN & 0x0ff ] );		/* PageCount	*/
	TXDataENQ1( tp, REVBYTE[ tp->PPSblocks & 0x0ff ] );		/* Block Count	*/
	TXDataENQ1( tp, REVBYTE[ (e->PPSframes - 1 ) & 0x0ff ]);/* Number of Frames -1 */
}
/*=====================================================================*\
\*=====================================================================*/
void	sendEOR_EOP ( struct t38 *tp )
{
	TXDataENQ1( tp, CONTROL1 );
	TXDataENQ1( tp, 5   );
	TXDataENQ1( tp, NCPDtxPolling( tp->bKanal ) ? EOR0 : EOR );
	TXDataENQ1( tp, EOP );
	TXDataENQ1( tp, REVBYTE[ tp->SEITEN & 0x0ff ] );			/* PageCount	*/
	TXDataENQ1( tp, REVBYTE[ tp->PPSblocks & 0x0ff ] );		/* Block Count	*/
	TXDataENQ1( tp, REVBYTE[(e->PPSframes - 1 ) & 0x0ff ]);	/* Number of Frames -1 */
}
/*=====================================================================*\
\*=====================================================================*/
void	sendEOP ( struct t38 *tp )
{
	TXDataENQ1( tp, CONTROL1 );
	if( NCPDactECM( tp->bKanal) )
	{ TXDataENQ1( tp, 5   );
	  TXDataENQ1( tp, NCPDtxPolling( tp->bKanal ) ? PPS0 : PPS );
	  TXDataENQ1( tp, EOP );
	  TXDataENQ1( tp, REVBYTE[ tp->SEITEN & 0x0ff ] );			/* PageCount	*/
	  TXDataENQ1( tp, REVBYTE[ tp->PPSblocks & 0x0ff ] );		/* Block Count	*/
	  TXDataENQ1( tp, REVBYTE[(e->PPSframes - 1 ) & 0x0ff ]);	/* Number of Frames -1 */
	} else
	{ TXDataENQ1( tp, 1   );
	  TXDataENQ1( tp, NCPDtxPolling( tp->bKanal ) ? EOP0 : EOP );
	}
}
/*=====================================================================*\
\*=====================================================================*/
void	sendMPS ( struct t38 *tp )
{
	TXDataENQ1( tp, CONTROL1 );
	if( NCPDactECM( tp->bKanal) )
	{ TXDataENQ1( tp, 5   );
	  TXDataENQ1( tp, NCPDtxPolling( tp->bKanal ) ? PPS0 : PPS );
	  TXDataENQ1( tp, MPS );
	  TXDataENQ1( tp, REVBYTE[ tp->SEITEN & 0x0ff  ] );			/* PageCount	*/
	  TXDataENQ1( tp, REVBYTE[ tp->PPSblocks & 0x0ff ] );		/* Block Count	*/
	  TXDataENQ1( tp, REVBYTE[ (e->PPSframes - 1 ) & 0x0ff ]); /* Number of Frames -1 */
	}
	else 
	{ TXDataENQ1( tp, 1   );
	  TXDataENQ1( tp, NCPDtxPolling( tp->bKanal ) ? MPS0 : MPS );
	}
}
/*=====================================================================*\
\*=====================================================================*/
void	sendEOM ( struct t38 *tp )
{
	TXDataENQ1( tp, CONTROL1 );
	if( NCPDactECM( tp->bKanal) )
	{
		TXDataENQ1( tp, 5   );
		TXDataENQ1( tp, NCPDtxPolling( tp->bKanal ) ? PPS0 : PPS );
		TXDataENQ1( tp, EOM );
		TXDataENQ1( tp, REVBYTE[ tp->SEITEN & 0x0ff  ] );			/* PageCount	*/
		TXDataENQ1( tp, REVBYTE[ tp->PPSblocks & 0x0ff ] );			/* Block Count	*/
		TXDataENQ1( tp, REVBYTE[ (e->PPSframes - 1 ) & 0x0ff ]);	/* Number of Frames -1 */
	} else
	{
		TXDataENQ1( tp, 1   );
		TXDataENQ1( tp, NCPDtxPolling( tp->bKanal ) ? EOM0 : EOM );
	}
}

/*=====================================================================*\
\*=====================================================================*/
void	sendRTN ( struct t38 *tp )
{
	TXDataENQ1( tp, CONTROL1 );
	TXDataENQ1( tp, 1   );
	TXDataENQ1( tp, NCPDtxPolling( tp->bKanal ) ? RTN : RTN0 );
}
/*=====================================================================*\
	 IRQ Timer Aufl”sung 20 msec -> 50 IRQs / sec
\*=====================================================================*/
void	ruhe   ( struct t38 *tp, int msec )
{
/*	tp->LENGTHS = CA_MSEC() + msec;
*/	tp->LENGTHS = tp->IRQTimer + msec * 8;

}
#endif
/*=====================================================================*\
	Parameter des Senders
	speed	Var
	fine	Var
	width	konst
	height	Var
	speed	Var  oder fest 20 ms
\*=====================================================================*/
void	t38_sendDCS  ( struct t38 *tp, int speed, int fine, int width, int height, int ms )
{
	unsigned char v[12];
	int extensions = 0, ecm =  tp->RemoteECM;

	//  NCPDremECM( tp->bKanal ) && NCPDuseECM( tp->bKanal ), extensions;

#if 0
	NCPDactECM(  tp->bKanal ) =
		NCPDact2D(   tp->bKanal ) =
		NCPDactT6(   tp->bKanal ) =
		NCPDactJBIG( tp->bKanal ) =
		NCPDactJPEG( tp->bKanal ) = 0;
#endif
	/*---------------------------------------------------------------------*/
	memset( v, 0, sizeof( v ));
	v[0] = 0;		/* Byte 0 DCS */
	v[3] = 0;
	v[1] = ( unsigned char ) ( (( speed & 0x0f ) << 2 ) | 0x40 );
	if( fine  ) v[1] |= 0x02;

	/*- Byte 2 ------------------------------------------------------------*/
	v[2] = ( unsigned char  )
		( (( width  & 0x03 ) << 6 )
		| (( height & 0x03 ) << 4 )
		| (( ms     & 0x07 ) << 1 ) );

	/*- Extension Bits ----------------------------------------------------*/
	v[4] = v[5] = v[6] = v[7] = v[8] = 0x01;
	v[9] = 0x00;

	/*- Byte 3 ------------------------------------------------------------*/
	if( ecm )
	{ v[3] |= ( unsigned char ) 0x20;
#if 0
	//	  NCPDactECM( tp->bKanal ) = 1;

	if( NCPDs[ tp->bKanal ].format == JPEG_FORMAT )
	{
		v[8] = (unsigned char ) 0x19;
		NCPDactJPEG( tp->bKanal ) = 1;
		extensions = 1;
	}

	else if( NCPDremJBIG( tp->bKanal ) && NCPDuseJBIG( tp->bKanal ))
	{
		if (NCPDremJBIG( tp->bKanal ) & T85_OPTIONAL) v[9] |= 0x02;
		else	if (NCPDremJBIG( tp->bKanal ) & T85_BASIC   ) v[9] |= 0x04;
		NCPDactJBIG( tp->bKanal ) = 1;
		extensions = 1;
	}
	else if( NCPDremT6( tp->bKanal ) && NCPDuseT6( tp->bKanal ))
	{ 
		v[3] |= 0x02;
	NCPDactT6( tp->bKanal ) = 1;
	}
#endif
	}
	else /* Kein ECM !!! */
	{
#if 0
		if( NCPDrem2D( tp->bKanal ) && NCPDuse2D( tp->bKanal ))
		{
			v[1] |= 0x01;
			NCPDact2D( tp->bKanal ) = 1;
		}
#endif
	}

	if( extensions ) 
	{
// v[-2 1] = 11; TXDataENQ( tp, v, 13 );
		v[2] |= 1;
		v[3] |= 1;
		generateHDLCpacket( tp, CONTROL1, DCS, v,  10 );
	} else
	{ 
		if( ecm )
		{
//			v[-2 1]  = 5; TXDataENQ( tp, v, 7 );
			v[2] |= 1; /* Extension */
			generateHDLCpacket( tp, CONTROL1, DCS, v,  4 );
			printf( "sendDCS ECM 0x%x 0x%x 0x%x 0x%x\n",  v[0], v[1], v[2], v[3] );
		} else
		{
//	v[-2 1] = 4; TXDataENQ( tp, v, 6 );
			generateHDLCpacket( tp, CONTROL1, DCS, v,  3 );
			printf( "sendDCS no ECM 0x%x 0x%x 0x%x\n", v[0], v[1], v[2] );
		}
	}
}
/*=====================================================================*\
	Parameter des Empfängers
\*=====================================================================*/
void t38_sendDIS	( struct t38 *tp, int G3, int speed, int useFine,
					  int width, int height, int ms, 
					  int useT6, int useJPEG, int useJBIG  )
{
	unsigned char v[16];

	v[0] = 0x20; // Real Time Internet FAX T.38
	/* Byte 1 */
	v[1] = ( unsigned char	) ( ( speed & 0x0f ) << 2 );
	if( G3	 ) v[1] |= 0x40;
	//	if( NCPDrxPolling( tp->bKanal ) ) v[1] |= 0x80;
	if( useFine ) v[1] |= 0x02;
	if( useT6   ) v[1] |= 1; /* _2D codierung possible */

	/* Byte 2 */	
	v[2]  = ( unsigned char ) ( ( width  & 0x03 ) << 6 );
	v[2] |= ( unsigned char ) ( ( height & 0x03 ) << 4 );
	v[2] |= ( unsigned char ) ( ( ms     & 0x07 ) << 1 );
	v[2] |= 1;

	/* Byte 3 */	
	v[3]  = 0x20;
	if( useT6 ) v[3] |= 0x02; /* T6 codierung possible */

	/* JPEG und JBIG extensions----*/
	if( useJPEG || useJBIG )
	{
		v[3] |= 1;
		v[4]  = 1;		/* Extension */
		v[5]  = (unsigned char ) ( useJPEG ? 0x09 : 0x01); 	/* 0100 1001 : 300x300 + metric prefered + Extension */
		v[6]  = 1;		/* Extension */
		v[7]  = 1;		/* Extension */
		v[8] = (unsigned char )( useJPEG ? 0x19 : 0x01 ); 	/* 0001 1001 : JPEG + full color + Extension */
		v[9]  = 0; 	/* no more Extension */

#ifdef JBIG_T85
		if(  NCPDs[ tp->bKanal ].useJBIG ) 
		{
			v[12] |= 0x04; 	/* T85 JBIG basic    */
			v[12] |= 0x02; 	/* T85 JBIG optional */
		}
#endif
		generateHDLCpacket( tp, CONTROL1, DIS, v,  10 );
		printf( "longDIS< 0x%x 0x%x 0x%x> speed %d\n", v[1], v[2], v[3], speed );
	}
	else
	{
		generateHDLCpacket( tp, CONTROL1, DIS, v,  4 );
		infomsg( "shortDIS< 0x%x 0x%x 0x%x> speed %d\n", v[1], v[2], v[3], speed );
	}
}
#endif
#endif


static void SetFirstTwoBytesOfDCSandCTC( T3x *tp, unsigned char * v0, unsigned char * v1 )
{
	const SDCS *		dcs = tp->pDCSParms;
	const SActualCaps * a	= &tp->actualCaps;
	
	*v0 = 0;		/* Byte 0 DCS */
	*v1 = 0;		

	*v1 = ( unsigned char ) ( (( dcs->speed & 0x0f ) << 2 ) | 0x40 );
	
	if( a->fine  ) 
	{
		*v1 |= 0x02;
	}

	if( a->_2D )
	{
		 *v1 |= 1;
	}

}

/*=====================================================================*\
	Parameter des Senders
	speed	Var
	fine	Var
	width	konst
	height	Var
	speed	Var  oder fest 20 ms
\*=====================================================================*/
void txHDLC_DCS( T3x *tp ) // pv
{
	unsigned char v[12];
	const SActualCaps * a	= &tp->actualCaps;
	int extensions = 0, ecm =  a->ECM;

	const SDCS *		dcs = tp->pDCSParms;

	//msgNoArg( "txHDLC_DCS()" );

	assert( dcs->speed != DCS_INVALID );
	assert( tp->pModemFactory->pCurr );


	//  NCPDremECM( tp->bKanal ) && NCPDuseECM( tp->bKanal ), extensions;

	/*---------------------------------------------------------------------*/

	SetFirstTwoBytesOfDCSandCTC( tp, &v[0], &v[1] );

	//infomsg( "txHDLC_DCS(): if( dcs->fine  ) v[1] |= 0x02 \n" );

	/*- Byte 2 ------------------------------------------------------------*/
	v[2] = ( unsigned char  )
		( (( dcs->width  & 0x03 ) << 6 )
		| (( dcs->height & 0x03 ) << 4 )
		| (( dcs->minScanLineTime_T_x     & 0x07 ) << 1 ) );

	v[3] = 0;

	/*- Extension Bits ----------------------------------------------------*/
	v[4] = v[5] = v[6] = v[7] = v[8] = 0x01;
	v[9] = 0x00;

	/*- Byte 3 ------------------------------------------------------------*/
	if( ecm )
	{ 
		v[3] |= ( unsigned char ) 0x20;		// ECM bit
	}
	if( a->T6 )
	{
		v[3] |= ( unsigned char ) 0x02;			
	}
		

#if 0
	//	  NCPDactECM( tp->bKanal ) = 1;

	if( NCPDs[ tp->bKanal ].format == JPEG_FORMAT )
	{
		v[8] = (unsigned char ) 0x19;
		NCPDactJPEG( tp->bKanal ) = 1;
		extensions = 1;
	}

	else if( NCPDremJBIG( tp->bKanal ) && NCPDuseJBIG( tp->bKanal ))
	{
		if (NCPDremJBIG( tp->bKanal ) & T85_OPTIONAL) v[9] |= 0x02;
		else	if (NCPDremJBIG( tp->bKanal ) & T85_BASIC   ) v[9] |= 0x04;
		NCPDactJBIG( tp->bKanal ) = 1;
		extensions = 1;
	}
	else if( NCPDremT6( tp->bKanal ) && NCPDuseT6( tp->bKanal ))
	{ 
		v[3] |= 0x02;
	NCPDactT6( tp->bKanal ) = 1;
	}
#endif
#if 0
	else /* Kein ECM !!! */
	{
		if( a->_2D )
		{
			 v[1] |= 1;
		}
	}
#endif
	if( extensions ) 
	{
// v[-2 1] = 11; TXDataENQ( tp, v, 13 );
		v[2] |= 1;
		v[3] |= 1;
		generateHDLCpacket( tp, CONTROL1, DCS, v,  10 );
	} 
	else
	{ 
		if( ecm )
		{
//			v[-2 1]  = 5; TXDataENQ( tp, v, 7 );
			v[2] |= 1; /* Extension */
			generateHDLCpacket( tp, CONTROL1, DCS, v,  4 );
			//infomsg( "sendDCS ECM 0x%x 0x%x 0x%x 0x%x\n",  v[0], v[1], v[2], v[3] );
		} else
		{
//	v[-2 1] = 4; TXDataENQ( tp, v, 6 );
			generateHDLCpacket( tp, CONTROL1, DCS, v,  3 );
			//infomsg( "sendDCS no ECM 0x%x 0x%x 0x%x\n", v[0], v[1], v[2] );
		}
	}

	DumpCallersLocalCaps( tp );
}



void txHDLC_CTC( T3x *tp )
{
	unsigned char v[2];

	SetFirstTwoBytesOfDCSandCTC( tp, &v[0], &v[1] );

	generateHDLCpacket( tp, CONTROL1, CTC, v, sizeof( v ) );
}






void txHDLC_PPS_XXX( T3x *tp, int postMsgCmd )
{
	unsigned char	v[4];
	const STxECM *			e	= tp->pTxECM;

	const PPS_StateVars *	sv	= PPS_SM_GetStateVars( tp->pPpsStateMachine );

	//infomsg( "txHDLC_PPS_XXX() no error page %d, block %d, last frame %d\n", sv->pageIdx, sv->blockIdxInPage, e->partPage.frIdxLastFrameInCompletePP );
	v[0]	= (unsigned char)postMsgCmd;
    if (!sv)    // Korrektur wegen Klocwork
    { 
	    v[1]	= 0;
	    v[2]	= 0;
    }
    else
    { 
	    v[1]	= REVBYTE[(unsigned char)sv->pageIdx];
	    v[2]	= REVBYTE[(unsigned char)sv->blockIdxInPage];
    }
	v[3]	= REVBYTE[(unsigned char)(e->partPage.numFramesInPage - 1)];

	infomsg( "txHDLC_PPS_XXX() frIdxLastFrameInCompletePP %d numFramesInPage %d", e->partPage.frIdxLastFrameInCompletePP, e->partPage.numFramesInPage );
	generateHDLCpacket( tp, CONTROL1, PPS, v, 4 );
}

void txHDLC_EOR_XXX( T3x *tp, int postMsgCmd )
{
	unsigned char	fcf2;

	fcf2	= (unsigned char)postMsgCmd;

	generateHDLCpacket( tp, CONTROL1, EOR, &fcf2, sizeof( fcf2 ) );
}




STimer * TIM_Attribute( STimers * ts, int timerRetVal, int period_ms )
{
	STimer *	tim	= NULL;

	//msgNoArg( "TIM_Attribute() setting timer " );

	switch ( timerRetVal ) 	
	{
	case TIMER1:
		tim =	&ts->timer1;
		//infomsg( "1 period_ms %d\n", period_ms );
		break;
	case TIMER2:
		tim =	&ts->timer2;
		//infomsg( "2 period_ms %d\n", period_ms );
		break;
	case TIMER3:
		//infomsg( "3 period_ms %d\n", period_ms );
		tim =	&ts->timer3;
		break;
	default:
		infomsg( "TIM_Attribute(): error invalid index\n" );
		return NULL;
	}

	if( tim->bInUse )
	{
		infomsg( "TIM_Attribute(): error timer already in use\n" );
		return NULL;
	}
	else
	{
		tim->period_ms	= period_ms;
		tim->bInUse		= 1;
		return tim;
	}
}


STimer * TIM_Attribute_3s_WaitingForResponse( STimers * ts )
{
	return TIM_Attribute( ts,	TIMER_3000_MS_WAITING_FOR_RESPONSE_RETVAL, 
												TIMER_3000_MS_WAITING_FOR_RESPONSE_TIME );
}


void TIM_Set( STimer * tm )
{
	if( !tm )
	{
		infomsg( "TIM_Set(): error: null pointer\n" );
		return;
	}

	if( !tm->bInUse )
	{
		infomsg( "TIM_Set(): error: timer is not in use\n" );
		return;
	}
	FAX_SetTimer( tm->tp, tm->idx012, tm->period_ms );
}

void TIM_Reset( STimer * tm )
{
	if( !tm->bInUse )
	{
		infomsg( "TIM_Reset(): error: timer is not in use\n" );
		return;
	}
	FAX_ResetTimer( tm->tp, tm->idx012 );
}

void TIM_Release( STimer * tm )
{
	if( !tm )
	{
		infomsg( "TIM_Release error null pointer \n" );
		return;
	}

	assert( tm->bInUse );
	TIM_Reset( tm );
	tm->bInUse	= 0;
}



int	TIM_GetRetVal( STimer * tm )
{
	return tm->retval;
}




void TxRate_OnTxDataQEmpty(	T3x * tp )
{
	//infomsg( "tx modem function(): Tx data queue empty\n" );

	SM_NTF_Notify( tp, NTF_ID_OnTxDataQEmpty );

	txFUNC_Off( tp, CDS( "TxRate_OnTxDataQEmpty" ) );

	Call( tp, T30_TXPAGE_END, CDS( "tx modem function() T30_TXPAGE_END" ) );

}
