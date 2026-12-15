/*============================================================================*\

	RECEIVER PART 300 BAUD Modem ( mit Frequenzdiskriminator )  + HDLC Decoder
	300 Baud MODEM auf 1750Hz +- 100Hz Träger
		0 wird auf 1850Hz übertragen
		1 wird auf 1650Hz übertragen
   created 3.9.96  (mb)
\*============================================================================*/
#include "T30Modem.h"


static void CNG_ProtectUpdate( SCNG_Protection * p, int bit );

/*=====================================================================*\
\*=====================================================================*/
void	t30rxHDLCinit	( T3x *tp  )
{
	RXHDLC *t = &tp->rxhdlc;

	memset( t, 0, sizeof( RXHDLC ) );
	t->COUNTER = 27;
	t->AGCCNT  = 63;
	t->ACTAGC  = 4096l << 6;
}
/*=====================================================================*\
\*=====================================================================*/
static	void	presetHDLC	( RXHDLC *ax )
{
	ax->bWaitCarrierDown = 0;
	ax->CMDLENGTH = 0;
	ax->BYTESYNC  = 0;
	ax->INBYTE	  = 0;
	ax->ANZBITS	  = 0;
	ax->NUMFLAGS  = 0;
	ax->COUNT1	  = 0;
	ax->cmdNumber = 0;
	memset( ax->buff, 0, HDLC_BUFFSIZE );
}
/*=====================================================================*\
\*=====================================================================*/
void	t30checkHDLC( T3x *tp, int BIT )	// Peter Voigt: BIT is a received data bit
{
	// RXHDLC *ax = v21 ? &tp->rxhdlc : tp->pRxECM;	// Peter, original
	//RXHDLC *ax = 1 ? &tp->rxhdlc : tp->pRxECM;
	RXHDLC *ax = &tp->rxhdlc;

// nach HDLC Sequenz auf Carrierdown warten
	if( ax->bWaitCarrierDown )
	{
		if( BIT == NOSIGNAL || ax->bWaitCarrierDown++ > 500 )
			presetHDLC( ax );
		return;
	}
	if( BIT == NOSIGNAL )
	{
		presetHDLC( ax );
		return;
	}

// auf Flags checken !! -------------------------------------------------------
	ax->TSTflag = (( ax->TSTflag << 1 ) | BIT ) & 0x0ff;
	if( ax->TSTflag == FLAG )	// Peter Voigt: This apparently indicates, that the HDLC structure is complete
	{
		if( !ax->BYTESYNC )
		{
			ax->BYTESYNC = 1;
			ax->ANZBITS  = ax->INBYTE = ax->COUNT1 =
				ax->NUMFLAGS = ax->CMDLENGTH = 0;

			CRCinit( &ax->iCRC );
			return;
		}

		if( ax->CMDLENGTH )
		{
			int bFSCError	= 0;
			ax->bLastHDLCCtrlFieldWasFinal	= ( ax->buff[1] == CONTROL1 );

			if( CRCcompare( (int) ax->iCRC, ax->buff + ax->CMDLENGTH - 2 ))
			{
				infomsg( "****************************** FCS error");
				bFSCError	= 1;
			} 
			PrintMarker();
			DumpHDLC( "<-CAPI", ax->buff, ax->CMDLENGTH - 2 );
			//if( tp->T3xState )
			{
				if( bFSCError )
				{
					Call( tp, T30_HDLCDATA_FCS_ERROR, CDS( "t30checkHDLC(), T30_HDLCDATA_FCS_ERROR" ) );
				}
				else
				{
					Call( tp, T30_HDLCDATA_FCS_OK, CDS( "t30checkHDLC(), T30_HDLCDATA_FCS_OK" ) );
				}
			}

			if( ax->buff[1] == CONTROL1 )	// indicates last packet
			{
				//				if( v21 ) generalPacket( tp, t30_ind_no_signal, NULL, 0 );
				ax->bWaitCarrierDown = 1;
			}

			ax->CMDLENGTH = 0;
			memset( ax->buff, 0, HDLC_BUFFSIZE );
			CRCinit( &ax->iCRC );
			ax->cmdNumber++;
		} 
		else 
		{
			ax->NUMFLAGS++;
			//infomsg( "%d ",ax->NUMFLAGS );
		}

		ax->INBYTE = ax->ANZBITS = ax->COUNT1 = 0;
		return;
	}

// Byte zusammenbasteln - BITSTUFFING ( darf bei FLAGS nicht auftreten ) --------------------*/
	if( !ax->BYTESYNC ) return;
	if( ax->COUNT1 == 5 && !BIT )
	{
		ax->COUNT1   = 0;
		return;
	}

	if( BIT ) ax->COUNT1++;
	else	  ax->COUNT1 = 0;

	ax->INBYTE = (( ax->INBYTE << 1 ) | BIT ) & 0x0ff;		// Peter Voigt: add bit to current byte
	if( ++ax->ANZBITS < 8 ) return;

	/*----- add Byte to Buffer --------------------------------------------*/
	if( ax->NUMFLAGS < 20	    /* No valid Preamble */
		||  ( ax->CMDLENGTH == 1 && ax->INBYTE != CONTROL0 && ax->INBYTE != CONTROL1 )
		||  ( ax->CMDLENGTH == 0 && ax->INBYTE != 0x0ff ))
	{ 
		//infomsg( "----> %d FLAGS Byte 0x%02x ??\n", ax->NUMFLAGS, ax->INBYTE );
		ax->NUMFLAGS = ax->CMDLENGTH = 0;
		memset( ax->buff, 0, HDLC_BUFFSIZE );
		CRCinit( &ax->iCRC );
	} else 	  if( ax->CMDLENGTH < HDLC_BUFFSIZE )
	{

		if( ax->CMDLENGTH > 1 )
		{
			CRCupdate( ax->buff[ ax->CMDLENGTH - 2 ], &ax->iCRC );
		}
		ax->buff[ ax->CMDLENGTH++ ] = ( unsigned char ) ax->INBYTE;		// Peter Voigt: Here, the byte is appended to
																		//  the buffer. 
	}
	else
	{
		infomsg( "t30checkHDLC() error\n" );
	}
	ax->INBYTE = ax->ANZBITS = 0;
}



/*=====================================================================*\
\*=====================================================================*/
void	t30rxHDLC	( T3x *tp, const short *FIFO, size_t len )
{	
	RXHDLC	*a = &tp->rxhdlc;
	int		sample,tmp, DiskriminatorOut, BIT;
	static	int const NMODS[] = {  1,  2,  0 };
	static	int const NUMS [] = { 27, 26, 27 };

	//infomsg( "[T30] t30rxHDLC \n" );
	if( AQDataFILL(tp) )
	{
 //if( a->carrier ) infomsg( "T30-RXhdlc finished - TX Queue filled !!\n" );
		t30rxHDLCinit( tp );
		return;
	}

	/*---------------------------------------------------------- 8 kHz -------*/
	while( len-- )
	{

		sample = *FIFO++ >> 3;

		/*----------------------------------------------------- Bandpass -----*/
		tmp = ( BP300_B0 *(a->BPx0-a->BPx2) 
			  - BP300_A1 * a->BPy1
			  - BP300_A2 * a->BPy2 ) >> 10;
		
		a->BPx2 = a->BPx1;
		a->BPx1 = a->BPx0;
		a->BPx0 = sample;
		
		a->BPy2 = a->BPy1;
		a->BPy1 = tmp;

		tmp = tmp * sample; /*-- Multiplizierstufe --*/

		/*----------------------------------------------------- Tiefpass -----*/
		DiskriminatorOut =
		   (  TP300_B0 * ( tmp + a->TPx2 )
			+ TP300_B1 * a->TPx1
			- TP300_A1 * a->TPy1
			- TP300_A2 * a->TPy2 ) >> 10;
		a->TPx2 = a->TPx1;
		a->TPx1 = a->TPx0;
		a->TPy2 = a->TPy1;
		a->TPx0	= tmp;
		a->TPy1	= DiskriminatorOut;

		/*---------------------------------------------- Signal Detect ?? ----*/
		sample -= a->BPx1; 

		if(!a->carrier)
		{
			if(sample>0) a->carrflt = ( 4 * a->carrflt ) / 5 + sample;
			else	     a->carrflt = ( 4 * a->carrflt ) / 5 - sample;

			if( a->carrflt > (10*_SIG_THRES))
			{
				a->carrier = 1;
				presetHDLC( a );
  //infomsg( "Carrier!");
				tp->cngProt.bCarrierDetected	= 1;

				a->carrflt = 0;
				a->carriercount = 0;
				a->SYNCBIT = DiskriminatorOut > 0;
				a->COUNTER = 27;
			}
		}
		if((sample < -_SIG_THRES) || (sample>_SIG_THRES)) a->carriercount = 0;
		else a->carriercount++;
		if(a->carriercount > 15)
		{
			if( a->carrier )
			{
				//infomsg( "No Carrier!");
				tp->cngProt.bCarrierDetected	= 0;
			}

			a->carrier=0;
		}

		/*--------------------------------- Bitwechsel - Synchronistaion -----*/
		BIT = DiskriminatorOut > 0;
		if( BIT != a->SYNCBIT )
		{
			if(a->carrier) a->COUNTER =  13;
			a->SYNCBIT = BIT;
		}

		/*--------------------------------------------------------------------*/
		--a->COUNTER;
		if( !a->COUNTER )
		{
			a->COUNTER = NUMS[  a->MODS ];   /* 26.6666 */
			a->MODS    = NMODS[ a->MODS ];
			if( a->carrier ) 
			{
				//infomsg( "%d", BIT );
				CNG_ProtectUpdate( &tp->cngProt, BIT );		
			}
		    t30checkHDLC( tp, a->carrier ? BIT : NOSIGNAL );
		}
	}
}


static void CNG_ProtectUpdate( SCNG_Protection * p, int bit )
{
	if( !bit )
	{
		p->numConsecZeros++;
	}
	else
	{
		p->numConsecZeros	= 0;
	}
}



