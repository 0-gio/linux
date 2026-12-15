/*=====================================================================*\
\*=====================================================================*/
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "faxcapi.h"
#include "modkerne.h"
#include "hdlc.h"
#include "t30.h"
#ifndef FAXGSM
#include "sin2100.h"
#include "sin1100.h"
#include "faxq.h"
#endif
#include "fdebug.h"

/*=====================================================================*\
\*=====================================================================*/
void	convSenderID   (  unsigned char *senderID )
{
	unsigned char buff[20], act;
	int	 i, len;

/*---------------------------------------------------------------------*/
	len = strlen( (char *) senderID ) - 1;
	if( len > 19 ) len = 19;
	for( i = 0; i < 20; i++, len-- )
	{ act = (unsigned char) ( len >= 0 ? senderID[ len ] : ' ' );
#if 1
	  if( ( act >= '0' && act <= '9' ) || act == ' ' || act == '+');
	  else act = ' ';
#endif
	  buff[ i ] = REVBYTE[ act ];
	}
	memcpy( senderID, buff, 20 );
}
/*=====================================================================*\
	SenderId
	NOTE : wird in umgekehrter Ordnung und Bitorder versandt
\*=====================================================================*/
void	sendTSI 	( T30PARAMS *tp )
{
	TXDataENQ1( tp, CONTROL0 );
	TXDataENQ1( tp,  21 );
	TXDataENQ1( tp, TSI );
	TXDataENQ ( tp, (unsigned char *) NCPDgetStationID( tp->bKanal ), 20 );
}
/*=====================================================================*\
	CALLED Id
	NOTE : wird in umgekehrter Ordnung und Bitorder versandt
\*=====================================================================*/
void	sendCSI 	( T30PARAMS *tp )
{
	TXDataENQ1( tp, CONTROL0 );
	TXDataENQ1( tp, 21  );
	TXDataENQ1( tp, CSI );
	TXDataENQ ( tp, (unsigned char *) NCPDgetStationID( tp->bKanal ), 20 );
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
void	sendNSF	( T30PARAMS *tp )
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
void	checkNSF	( T30PARAMS *tp, unsigned char *bb )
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
void	sendCRP 	( T30PARAMS *tp )
{
	TXDataENQ1( tp, CONTROL1 );
	TXDataENQ1( tp, 1   );
	TXDataENQ1( tp, NCPDtxPolling( tp->bKanal ) ? CRP : CRP0 );
}
/*=====================================================================*\
\*=====================================================================*/
void	sendRNR 	( T30PARAMS *tp )
{
	TXDataENQ1( tp, CONTROL1 );
	TXDataENQ1( tp, 1   );
	TXDataENQ1( tp, NCPDtxPolling( tp->bKanal ) ? RNR : RNR0 );
}
/*=====================================================================*\
\*=====================================================================*/
void	sendERR	( T30PARAMS *tp )
{
	TXDataENQ1( tp, CONTROL1 );
	TXDataENQ1( tp, 1  );
	TXDataENQ1( tp, NCPDtxPolling( tp->bKanal ) ? ERR : ERR0 );
}
/*=====================================================================*\
\*=====================================================================*/
void	sendCTR	( T30PARAMS *tp )
{
	TXDataENQ1( tp, CONTROL1 );
	TXDataENQ1( tp, 1  );
	TXDataENQ1( tp, NCPDtxPolling( tp->bKanal ) ? CTR : CTR0 );
}
/*=====================================================================*\
\*=====================================================================*/
void	sendRR	( T30PARAMS *tp )
{
	TXDataENQ1( tp, CONTROL1 );
	TXDataENQ1( tp, 1   );
	TXDataENQ1( tp, NCPDtxPolling( tp->bKanal ) ? RR0 : RR );
}
/*=====================================================================*\
\*=====================================================================*/
void	sendCTC	( T30PARAMS *tp, int rate )
{
	TXDataENQ1( tp, CONTROL1 );
	TXDataENQ1( tp, 3   );
	TXDataENQ1( tp, NCPDtxPolling( tp->bKanal ) ? CTC0 : CTC );
	TXDataENQ1( tp, 0 );
	TXDataENQ1( tp, ( rate << 2 ) & 0x03c   );
}
/*=====================================================================*\
\*=====================================================================*/
void	sendPPR ( T30PARAMS *tp )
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
void	sendCIG 	( T30PARAMS *tp )
{
	TXDataENQ1( tp, CONTROL0 );
	TXDataENQ1( tp, 21  );
	TXDataENQ1( tp, CIG );
	TXDataENQ ( tp, (unsigned char *) NCPDgetStationID( tp->bKanal ), 20 );
}
/*=====================================================================*\
	Parameter des Empfängers
\*=====================================================================*/
void	sendDIS 	( T30PARAMS *tp, int G3, int speed, int fine,
			  int width, int height, int ms )
{
	unsigned char v[20];

	v[0] = CONTROL1;
	v[2] = DIS;
	v[3] = 0;

/* Byte 1 */
	v[4] = ( unsigned char	) ( ( speed & 0x0f ) << 2 );
	if( G3	 ) v[4] |= 0x40;
	if( NCPDrxPolling( tp->bKanal ) ) v[4] |= 0x80;
	if( fine ) v[4] |= 0x02;
#ifdef RD_B1 /* klappt nur mit ECM auf B1 */ 
	if( RD_DEVID >= 100 && NCPDs[ tp->bKanal ].use2D ) v[4] |= 1; /* 2D codierung possible */
#ifdef FDEBUG
	else debug_S( "Kein T6 wegen alter B1 ");
#endif
#else
	if( NCPDs[ tp->bKanal ].use2D ) v[4] |= 1; /* 2D codierung possible */
#endif

/* Byte 2 */	
	v[5]  = ( unsigned char ) ( ( width  & 0x03 ) << 6 );
	v[5] |= ( unsigned char ) ( ( height & 0x03 ) << 4 );
	v[5] |= ( unsigned char ) ( ( ms     & 0x07 ) << 1 );
	v[5] |= 1;
/* Byte 3 */	
	v[6]  = (unsigned char) ( NCPDs[ tp->bKanal ].useECM ? 0x20 : 0x00 );
	if( NCPDs[ tp->bKanal ].useT6 ) v[6] |= 0x02; /* T6 codierung possible */

	if( NCPDs[ tp->bKanal ].useJPEG ) /* || NCPDs[ tp->bKanal ].useJBIG ) */
	{
		v[6] |= 1;
/* Byte 4 */	
		v[7]  = 1;		/* Extension */
/* Byte 5 */	
		v[8]  = (unsigned char ) ( NCPDs[ tp->bKanal ].useJPEG ? 0x09 : 0x01); 	/* 0100 1001 : 300x300 + metric prefered + Extension */
/* Byte 6 */	
		v[9]  = 1;		/* Extension */
/* Byte 7 */	
		v[10]  = 1;		/* Extension */
/* Byte 8 */	
		v[11] = (unsigned char )(NCPDs[ tp->bKanal ].useJPEG ? 0x19 : 0x01 ); 	/* 0001 1001 : JPEG + full color + Extension */
/* Byte 9 */	
		v[12]  = 0; 	/* no Extension */

#ifdef JBIG_T85
		if(  NCPDs[ tp->bKanal ].useJBIG ) 
		{
			v[12] |= 0x04; 	/* T85 JBIG basic    */
			v[12] |= 0x02; 	/* T85 JBIG optional */
		}
#endif
		v[1] = 11;
		TXDataENQ( tp, v, 13 );
#ifdef FDEBUG
		{ char s[50]; sprintf( s, "longDIS< 0x%x 0x%x 0x%x> speed %d\n", v[4], v[5], v[6], speed );  debug_KS( tp->bKanal, s);}
#endif

	}
	else
	{
		v[1] = 5;
		TXDataENQ( tp, v, 7 );
#ifdef FDEBUG
		{ char s[50]; sprintf( s, "shortDIS< 0x%x 0x%x 0x%x> speed %d\n", v[4], v[5], v[6], speed );  debug_KS( tp->bKanal, s);}
#endif
	}
}
/*=====================================================================*\
	Parameter des Empfängers
\*=====================================================================*/
void	sendDTC 	( T30PARAMS *tp, int G3, int speed, int fine, int width,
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
	if( RD_DEVID >= 100 && NCPDs[ tp->bKanal ].use2D ) v[4] |= 1; /* 2D codierung possible */
#else
	if( NCPDs[ tp->bKanal ].use2D ) v[4] |= 1; /* 2D codierung possible */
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
	Parameter des Senders
	speed	Var
	fine	Var
	width	konst
	height	Var
	speed	Var  oder fest 20 ms
\*=====================================================================*/
void	sendDCS  ( T30PARAMS *tp, int speed, int fine, int width, int height, int ms )
{
	unsigned char v[15];
	int ecm = NCPDremECM( tp->bKanal ) && NCPDuseECM( tp->bKanal ), extensions;

	NCPDactECM(  tp->bKanal ) =
	NCPDact2D(   tp->bKanal ) =
	NCPDactT6(   tp->bKanal ) =
	NCPDactJBIG( tp->bKanal ) =
	NCPDactJPEG( tp->bKanal ) = 0;

/*---------------------------------------------------------------------*/
	memset( v, 0, sizeof( v ));
	v[0] = CONTROL1;
	v[2] = DCS;
	v[3] = 0;		/* Byte 0 DCS */
	v[6] = 0;
	v[4] = ( unsigned char ) ( (( speed & 0x0f ) << 2 ) | 0x40 );
	if( fine  ) v[4] |= 0x02;


/*- Byte 2 ------------------------------------------------------------*/
	v[5] = ( unsigned char  )
		(  (( width  & 0x03 ) << 6 )
		 | (( height & 0x03 ) << 4 )
		 | (( ms     & 0x07 ) << 1 ) );
	extensions = 0;

/*- Extension Bits ----------------------------------------------------*/
	v[ 7] = v[8] = v[9] = v[10] = v[11] = 0x01;
	v[12] = 0x00;

/*- Byte 3 ------------------------------------------------------------*/
	if( ecm )
	{ v[6] |= ( unsigned char ) 0x20;
	  NCPDactECM( tp->bKanal ) = 1;
	  
	  if( NCPDs[ tp->bKanal ].format == JPEG_FORMAT )
	  {
		  v[11] = (unsigned char ) 0x19;
		  NCPDactJPEG( tp->bKanal ) = 1;
		  extensions = 1;
	  }

	  else if( NCPDremJBIG( tp->bKanal ) && NCPDuseJBIG( tp->bKanal ))
	  {
				if (NCPDremJBIG( tp->bKanal ) & T85_OPTIONAL) v[12] |= 0x02;
		  else	if (NCPDremJBIG( tp->bKanal ) & T85_BASIC   ) v[12] |= 0x04;
		  NCPDactJBIG( tp->bKanal ) = 1;
		  extensions = 1;
	  }
	  else if( NCPDremT6( tp->bKanal ) && NCPDuseT6( tp->bKanal ))
	  { v[6] |= 0x02;
	    NCPDactT6( tp->bKanal ) = 1;
	  }
	}
	else /* Kein ECM !!! */
	{
		if( NCPDrem2D( tp->bKanal ) && NCPDuse2D( tp->bKanal ))
		{
			v[4] |= 0x01;
			NCPDact2D( tp->bKanal ) = 1;
		}
	}


	if( extensions ) 
	{ v[1] = 11; /* Länge */
	  v[5] |= 1;
	  v[6] |= 1;
	  TXDataENQ( tp, v, 13 );
	} else
	{ 
		if( ecm )
		{
			v[1]  = 5; /* Länge */
			v[5] |= 1; /* Extension */
			TXDataENQ( tp, v, 7 );
#ifdef FDEBUG
			CA_PRINTF( "sendDCS ECM 0x%x 0x%x 0x%x 0x%x 0x%x 0x%x 0x%x\n", v[0], v[1], v[2], v[3], v[4], v[5], v[6] );
#endif

		} else
		{
			v[1] = 4; /* Länge */
			TXDataENQ( tp, v, 6 );
#ifdef FDEBUG
			CA_PRINTF( "sendDCS n ECM 0x%x 0x%x 0x%x 0x%x 0x%x 0x%x\n", v[0], v[1], v[2], v[3], v[4], v[5] );
#endif
		}
	
	}
}
/*=====================================================================*\
\*=====================================================================*/
void	sendDCN ( T30PARAMS *tp )
{
	TXDataENQ1( tp, CONTROL1 );
	TXDataENQ1( tp, 1   );
	TXDataENQ1( tp, NCPDtxPolling( tp->bKanal ) ? DCN0 : DCN );
}
/*=====================================================================*\
\*=====================================================================*/
void	sendDCN0( T30PARAMS *tp )
{
	TXDataENQ1( tp, CONTROL1 );
	TXDataENQ1( tp, 1   );
	TXDataENQ1( tp, NCPDtxPolling( tp->bKanal ) ? DCN : DCN0 );
}
/*=====================================================================*\
\*=====================================================================*/
void	sendPPS_NULL	( T30PARAMS *tp )
{
	TXDataENQ1( tp, CONTROL1 );
	TXDataENQ1( tp, 5   );
	TXDataENQ1( tp, NCPDtxPolling( tp->bKanal ) ? PPS0 : PPS );
	TXDataENQ1( tp, PPS_NULL );
	TXDataENQ1( tp, REVBYTE[ tp->SEITEN & 0x0ff ] );		/* PageCount	*/
	TXDataENQ1( tp, REVBYTE[ tp->PPSblocks & 0x0ff ] );		/* Block Count	*/
	TXDataENQ1( tp, REVBYTE[ (tp->PPSframes - 1 ) & 0x0ff ]);/* Number of Frames -1 */
}
/*=====================================================================*\
\*=====================================================================*/
void	sendEOR_EOP ( T30PARAMS *tp )
{
	TXDataENQ1( tp, CONTROL1 );
	TXDataENQ1( tp, 5   );
	TXDataENQ1( tp, NCPDtxPolling( tp->bKanal ) ? EOR0 : EOR );
	TXDataENQ1( tp, EOP );
	TXDataENQ1( tp, REVBYTE[ tp->SEITEN & 0x0ff ] );			/* PageCount	*/
	TXDataENQ1( tp, REVBYTE[ tp->PPSblocks & 0x0ff ] );		/* Block Count	*/
	TXDataENQ1( tp, REVBYTE[(tp->PPSframes - 1 ) & 0x0ff ]);	/* Number of Frames -1 */
}
/*=====================================================================*\
\*=====================================================================*/
void	sendEOP ( T30PARAMS *tp )
{
	TXDataENQ1( tp, CONTROL1 );
	if( NCPDactECM( tp->bKanal) )
	{ TXDataENQ1( tp, 5   );
	  TXDataENQ1( tp, NCPDtxPolling( tp->bKanal ) ? PPS0 : PPS );
	  TXDataENQ1( tp, EOP );
	  TXDataENQ1( tp, REVBYTE[ tp->SEITEN & 0x0ff ] );			/* PageCount	*/
	  TXDataENQ1( tp, REVBYTE[ tp->PPSblocks & 0x0ff ] );		/* Block Count	*/
	  TXDataENQ1( tp, REVBYTE[(tp->PPSframes - 1 ) & 0x0ff ]);	/* Number of Frames -1 */
	} else
	{ TXDataENQ1( tp, 1   );
	  TXDataENQ1( tp, NCPDtxPolling( tp->bKanal ) ? EOP0 : EOP );
	}
}
/*=====================================================================*\
\*=====================================================================*/
void	sendMPS ( T30PARAMS *tp )
{
	TXDataENQ1( tp, CONTROL1 );
	if( NCPDactECM( tp->bKanal) )
	{ TXDataENQ1( tp, 5   );
	  TXDataENQ1( tp, NCPDtxPolling( tp->bKanal ) ? PPS0 : PPS );
	  TXDataENQ1( tp, MPS );
	  TXDataENQ1( tp, REVBYTE[ tp->SEITEN & 0x0ff  ] );			/* PageCount	*/
	  TXDataENQ1( tp, REVBYTE[ tp->PPSblocks & 0x0ff ] );		/* Block Count	*/
	  TXDataENQ1( tp, REVBYTE[ (tp->PPSframes - 1 ) & 0x0ff ]); /* Number of Frames -1 */
	}
	else 
	{ TXDataENQ1( tp, 1   );
	  TXDataENQ1( tp, NCPDtxPolling( tp->bKanal ) ? MPS0 : MPS );
	}
}
/*=====================================================================*\
\*=====================================================================*/
void	sendEOM ( T30PARAMS *tp )
{
	TXDataENQ1( tp, CONTROL1 );
	if( NCPDactECM( tp->bKanal) )
	{
		TXDataENQ1( tp, 5   );
		TXDataENQ1( tp, NCPDtxPolling( tp->bKanal ) ? PPS0 : PPS );
		TXDataENQ1( tp, EOM );
		TXDataENQ1( tp, REVBYTE[ tp->SEITEN & 0x0ff  ] );			/* PageCount	*/
		TXDataENQ1( tp, REVBYTE[ tp->PPSblocks & 0x0ff ] );			/* Block Count	*/
		TXDataENQ1( tp, REVBYTE[ (tp->PPSframes - 1 ) & 0x0ff ]);	/* Number of Frames -1 */
	} else
	{
		TXDataENQ1( tp, 1   );
		TXDataENQ1( tp, NCPDtxPolling( tp->bKanal ) ? EOM0 : EOM );
	}
}
/*=====================================================================*\
\*=====================================================================*/
void	sendFTT ( T30PARAMS *tp )
{
	TXDataENQ1( tp, CONTROL1 );
	TXDataENQ1( tp, 1   );
	TXDataENQ1( tp, NCPDtxPolling( tp->bKanal ) ? FTT : FTT0 );
}
/*=====================================================================*\
\*=====================================================================*/
void	sendCFR ( T30PARAMS *tp )
{
	TXDataENQ1( tp, CONTROL1 );
	TXDataENQ1( tp, 1   );
	TXDataENQ1( tp, NCPDtxPolling( tp->bKanal ) ? CFR : CFR0 );
}
/*=====================================================================*\
\*=====================================================================*/
void	sendMCF ( T30PARAMS *tp )
{
	TXDataENQ1( tp, CONTROL1 );
	TXDataENQ1( tp, 1   );
	TXDataENQ1( tp, NCPDtxPolling( tp->bKanal ) ? MCF : MCF0 );
}
/*=====================================================================*\
\*=====================================================================*/
void	sendRTN ( T30PARAMS *tp )
{
	TXDataENQ1( tp, CONTROL1 );
	TXDataENQ1( tp, 1   );
	TXDataENQ1( tp, NCPDtxPolling( tp->bKanal ) ? RTN : RTN0 );
}
/*=====================================================================*\
	 IRQ Timer Aufl”sung 20 msec -> 50 IRQs / sec
\*=====================================================================*/
void	ruhe   ( T30PARAMS *tp, int msec )
{
/*	tp->LENGTHS = CA_MSEC() + msec;
*/	tp->LENGTHS = tp->IRQTimer + msec * 8;

}
/*=====================================================================*\
\*=====================================================================*/
int	ruheCont	( T30PARAMS *tp )
{
/*	return( CA_MSEC() > (unsigned ) tp->LENGTHS ? 0 : 1 );
*/	return( tp->IRQTimer > tp->LENGTHS ? 0 : 1 );

}
#if 0
/*=====================================================================*\
	msec Ruhe auf der Leitung
	msec < 8 * 1024 <8192> !
\*=====================================================================*/
void	ruhe   ( T30PARAMS *tp, int msec )
{
	tp->LENGTHS = msec * 8u;
	ruheCont( tp );
}
/*=====================================================================*\
	return 0 : alle Daten in AnalogQueue
\*=====================================================================*/
int	ruheCont	( T30PARAMS *tp )
{
	int	 len;

/*---------------------------------------------------------------------*/
	while( tp->LENGTHS )
	{ len = TXDataENQ( tp, RUHE_FIFO, min( 32, tp->LENGTHS ) );
	  if( !len ) return( 1 );
	  tp->LENGTHS -= len;
	}
	return( TXBusy( tp->bKanal )  );
}
#endif
#ifndef FAXGSM
/*=====================================================================*\
	CED : + 2.6 .. 4.0 sec 2100 Hz + 75 ñ 20 msec Ruhe
\*=====================================================================*/
void	sendCED ( T30PARAMS *tp, int dumm )
{
	if( dumm )
	{ tp->LENGTHS	    = 2650 * 8;
	  tp->phase = 1;
	} else
	{ tp->LENGTHS	    = 0;
	  tp->phase = 2;
	}
	TXBusy( tp->bKanal ) = 0;
}
/*=====================================================================*\
	CED : Warten bis 2.6 sec Tr„ger raus, dann 75 msec
	      Ruhe aufsetzen
	      Danach fr HDLC command warten bis genug Platz in QUEUE
\*=====================================================================*/
int	sendCEDcont	( T30PARAMS *tp )
{
	int	 len;

/*---------------------------------------------------------------------*/
	switch( tp->phase )
	{ case 1 : while( tp->LENGTHS )
		   { if( TXDataFree( tp ) < MAXSIN2100 ) return( 1 );
		     len = MAXSIN2100 > tp->LENGTHS ? tp->LENGTHS : MAXSIN2100;
		     len = TXDataENQ( tp, sin2100, len );
		     tp->LENGTHS -= len;
		   }
		   tp->phase   = 2;
		   tp->LENGTHS = 5 * 8; /* 75msec Ruhe */
	  case 2 : while( tp->LENGTHS )
		   { len = TXDataENQ( tp, RUHE_FIFO, min( 32, tp->LENGTHS ) );
		     if( !len ) return( 2 );
		     tp->LENGTHS -= len;
		   }
	}
	return( TXBusy( tp->bKanal )  );
}
/*=====================================================================*\
	CNG : 500 msec 1100 Hertz
\*=====================================================================*/
void	sendCNG 	( T30PARAMS *tp )
{
	TXBusy( tp->bKanal )	    = 1;
	if( !tp->useV34 )
	{
		tp->LENGTHS	    = 500 * 8;
		sendCNGcont( tp );

	}
}
/*=====================================================================*\
	return 0 : wenn CNG komplett raus
\*=====================================================================*/
int	sendCNGcont	( T30PARAMS *tp )
{
	int	len;

/*---------------------------------------------------------------------*/
	if( tp->useV34 ) return 0;
	while( tp->LENGTHS )
	{
	  if( TXDataFree( tp ) < MAXSIN1100 ) return( 1 );
	  len = MAXSIN1100 > tp->LENGTHS ? tp->LENGTHS : MAXSIN1100;
	  len = TXDataENQ( tp, sin1100, len );
	  tp->LENGTHS -= len;
	}
/*---------------------------------------------------------------------*/
	return( txWorking( tp->bKanal ) );
}
#endif
