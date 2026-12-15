/*=====================================================================*\
\*=====================================================================*/
#include "T30Modem.h"
#include "sff.h"
#if 0
static void Print_ECMFrames(						const SPartPage * p );
#endif
static void TxECM_EnqByte(							T3x *tp, int b );
#if 0
//static void TxECM_EnqFlags(							T3x *tp, int nFlags );
//static void	EnqToTxDataQ_3RCP(						T3x *tp );
static int	TxECM_FrameReadyToBeSent(				const STxECM * e );
#endif
static void TxECM_WriteByte(						STxECM * e, unsigned char b );
static int	TxECM_IsFrameBufFilled(					const STxECM * e );
static void TxECM_ResetFrameBuf(					STxECM * e );
static void TxECM_CopyFrameBufToPartialPage(		STxECM * e );
static int	TxECM_IsActByteFilled(					STxECM * e );
static void TxECM_IncrementFrameIdxWrite(			STxECM * e );
static void PP_Finish(								STxECM * e, int frIdxLastFrameInCompletePP );
static void TxECM_IncrementBlockIdx(				STxECM * e );
#if 0
//static void PP_PrintFramesToBeRetransmitted(		SPartPage * p );
static void PP_PrintCorruptedFrames(				SPartPage * p );
#endif


#if TEST_TX_ECM

//struct ECM_Test_;
struct ECM_Test_nthFrames_;
//struct ECM_Test_ChosenFrames_;

static void ECM_Test_CorruptChosenFrames_Print( 		ECM_Test_ChosenFrames * t );
static void	ECM_Test_CorruptChosenFrames_Corrupt(		ECM_Test_ChosenFrames * t, int frIdx, unsigned int *pCrc );
static void ECM_Test_CorruptNthFrame_Corrupt(			struct ECM_Test_nthFrames_ * t, int frIdx, unsigned int * pCrc );
static void ECM_Test_CorruptNthFrame_Init(				struct ECM_Test_nthFrames_ * t,	T3x * tp );
static void ECM_Test_Corrupt(							ECM_Test * ecmTest, int frIdx, unsigned int * pCrc );

#endif

enum
{
	INVALID_IDX		=  -1		// invalid index (frame, block)
};


#if TEST_TX_ECM
	ECM_Test	glob_ECMTest;

#endif

void TxECM_WriteBits( T3x *tp, int nBits, unsigned int code )
{
	int			bits;
	STxECM *	e		= tp->pTxECM;
	int			actByte	= e->actByte;
	int			bitPos	= e->bitPos;

/*--- 	static int cnt	= 0; ---*/
/*--- int	actByteOrig	= e->actByte; ---*/

	//infomsg( "TxECM_WriteBits()\n" );

	while( nBits )
	{ 
		bits = 8 - bitPos;
		actByte |= ( code >> ( 16 - bits ) );
		if( bits > nBits )
		{
			bits = nBits;
		}

		nBits		-= bits;
		bitPos		+= bits;
		tp->pCsff->LineBits	+= bits;

		if( bitPos > 7 )
		{	
			TxECM_WriteByte( e, (unsigned char )actByte );

			actByte = 0;
			bitPos	= 0;
		}
		code <<= bits;
	}
	e->actByte = actByte;
	e->bitPos  = bitPos;
}



static void TxECM_IncrementBlockIdx( STxECM * e )
{
	if( e->blockIdx == INVALID_IDX )
	{
		e->blockIdx	= 0;
	}
	else
	{
		e->blockIdx++;
	}
	//infomsg( "TxECM_IncrementBlockIdx blockIdx %d\n", e->blockIdx );
}


static void TxECM_IncrementFrameIdxWrite( STxECM * e )
{
	SPartPage *	p	= &e->partPage;
	
	//infomsg( "+%d ", p->frameIdxWrite );

	p->frameIdxWrite++;

	if( p->frameIdxWrite == ECM_MAXNFRAMES_IN_BLOCK )	// last frame has been filled
	{
		PP_Finish( e, ECM_MAXNFRAMES_IN_BLOCK - 1 );
		SM_NTF_Notify( e->tp, NTF_ID_ECM_PartialPageSaturated );
	}
}



static void TxECM_IncrementByteIdx( STxECM * e )
{
	e->wrIdx++;

	//infomsg( "wrIdx %d\n", e->wrIdx );

	if( e->wrIdx == ECM_NBYTES_IN_FRAME )
	{ 
		TxECM_CopyFrameBufToPartialPage( e );
		TxECM_IncrementFrameIdxWrite( e );
	}
}

static void TxECM_WriteByte( STxECM * e, unsigned char b )
{
	//infomsg( "TxECM_WriteByte\n" );

	assert( e->wrIdx < ECM_NBYTES_IN_FRAME );
	e->frameBuf[e->wrIdx]	= b;
	TxECM_IncrementByteIdx( e );
}


static int TxECM_IsActByteFilled( STxECM * e )
{
	return e->bitPos;
}


void TxECM_EmptyActByte( STxECM * e )
{
/*--- 	int			bitPos	= e->bitPos; ---*/


	if( TxECM_IsActByteFilled( e ) )
	{
		TxECM_WriteByte( e, e->actByte );
	}
	e->actByte	= 0;
	e->bitPos	= 0;
}

static void TxECM_ResetFrameBuf( STxECM * e )
{
	memset( e->frameBuf, 0, sizeof( e->frameBuf ) );
	e->wrIdx	= 0;
}

static int TxECM_IsFrameBufFilled( const STxECM * e )
{
	if( e->wrIdx )
	{
		return 1;
	}
	else
	{
		return 0;
	}
}
	

static void TxECM_CopyFrameBufToPartialPage( STxECM * e )
{
	SPartPage *	p	= &e->partPage;
	SECMFrame *	fr	= &p->frames[p->frameIdxWrite];

	//infomsg( "TxECM_CopyFrameBufToPartialPage() frIdx %d len %d \n", p->frameIdxWrite, e->wrIdx );

	assert( p->frameIdxWrite != INVALID_IDX );
	assert( p->frameIdxWrite < ECM_MAXNFRAMES_IN_BLOCK );
	assert( !fr->bReadyToBeEnq );
	assert( e->wrIdx );
	assert( e->wrIdx <= ECM_NBYTES_IN_FRAME );

	memcpy( fr->data, e->frameBuf, e->wrIdx );

	fr->bReadyToBeEnq	= 1;
	fr->len				= e->wrIdx;
	
	TxECM_ResetFrameBuf( e );
}


void TxECM_EmptyFrameBuf_FinishPP( STxECM * e )
{
	if( TxECM_IsFrameBufFilled( e ) )
	{
		assert(	e->partPage.frameIdxWrite < ECM_MAXNFRAMES_IN_BLOCK );
		//infomsg( "frIdx %d", e->partPage.frameIdxWrite );
		TxECM_CopyFrameBufToPartialPage( e );
	}
	PP_Finish( e, e->partPage.frameIdxWrite );
}


/*=====================================================================*\
	FAX Frames generieren
\*=====================================================================*/
static void TxECM_EnqByte( T3x *tp, int b )
{
	STxECM * e	= tp->pTxECM;
	int i;

	CRCupdate( b, &e->HUFcrc );
	if( (( b & 0x81 ) == 0 ) && ( b != 0x7c ) && (b != 0x3e) && (b != 0x7e )) 
	{	
		e->HUFbyte <<= ( 8   - e->HUFbits );
		e->HUFbyte  |= ( b >> e->HUFbits );
		TXDataENQU1( tp, e->HUFbyte ); 
		e->HUFbyte = b;
		e->HUFones = 0;
		return;
	}

	for( i = 0; i < 8; i++ )
	{
		e->HUFbyte <<= 1;
		if( b & 0x080 )
		{	
			e->HUFbyte |= 1;
			e->HUFones++;
		} else 
			e->HUFones = 0;
		b <<= 1;
		e->HUFbits++;

		if( e->HUFbits >= 8 ) 
		{ 
			TXDataENQU1( tp, e->HUFbyte ); 
			e->HUFbyte = e->HUFbits = 0;
		}

		if( e->HUFones >= 5 )
		{
			e->HUFbyte <<= 1;
			e->HUFones = 0;
			e->HUFbits++;
			if( e->HUFbits >= 8 ) 
			{	
				TXDataENQU1( tp, e->HUFbyte ); 
				e->HUFbyte = e->HUFbits = 0;
			}
		}
	}
}



int TxECM_IsFrameReadyToBeEnq( const STxECM * e )
{
	const SPartPage *	p		= &e->partPage;
	const int			idx		= p->idxEnqCandidate;

	//infomsg( "TxECM_IsFrameReadyToBeEnq idxEnqCandidate %d\n", p->idxEnqCandidate );

	assert( idx < ECM_MAXNFRAMES_IN_BLOCK );

	if( idx != INVALID_IDX )
	{
		return p->frames[idx].bReadyToBeEnq;
	}
	else
	{
		return 0;
	}

}


int TxECM_Identify1stPPRFrameIfNecessary( STxECM * e )
{
	SPartPage * p	= &e->partPage;
	int i;

	if( p->idxEnqCandidate != INVALID_IDX )
	{
		assert( p->idxEnqCandidate <= p->frIdxLastFrameInCompletePP );

		return 1;
	}

	i	= 0;

	while( i <= p->frIdxLastFrameInCompletePP )
	{
		//infomsg( "~%d ", i );
		if( p->frames[i].bToBeRetransmitted )
		{
			p->idxEnqCandidate	= i;
			return 1;
		}
		i++;
	}

	return 0;
}


int TxECM_NextPPRFrameExists( STxECM * e )
{
	SPartPage * p	= &e->partPage;
	int i;

	if( p->idxEnqCandidate == INVALID_IDX )
	{
		i	= 0;
	}
	else
	{
		i	= p->idxEnqCandidate + 1;
	}

	while( i <= p->frIdxLastFrameInCompletePP )
	{
		if( p->frames[i].bToBeRetransmitted )
		{
			p->idxEnqCandidate	= i;
			return 1;
		}
		i++;
	}

	return 0;
}



int TxECM_3RCPFramesAndEndFlagsFitIntoTxDataQ( T3x *tp, int nFlags )
{
	static const int	nBytesInRCPFrame	= 7; 
	static const int	nBytesIn3RCPFrames	= 3 * nBytesInRCPFrame; 
	const SQStatus * 	t					= &tp->pFlowCtrl->TxQ;		// TX queue
	

	int					len					= nBytesIn3RCPFrames + nFlags;
	int					bFits				= ( len <= t->GetFree( t ) );

	return bFits;
}	




void TxECM_EnqRCP( T3x *tp )
{
	STxECM *		e		= tp->pTxECM;
	unsigned int	crc;

	//infomsg( "TxECM_EnqRCP() \n" );

	e->HUFcrc = 0x0ffff;
	TxECM_EnqFlags( tp, 1 );
	TxECM_EnqByte( tp, ADDRESS  );
	TxECM_EnqByte( tp, CONTROL0 );
	TxECM_EnqByte( tp, RCP		 );

/*- FCS     2   Byte --------------------------------------------------*/
	crc = ~e->HUFcrc;
	TxECM_EnqByte( tp, ( crc >> 8 ) & 0x0ff );
	TxECM_EnqByte( tp,   crc        & 0x0ff );

/*- FLAGs   max 4 -----------------------------------------------------*/
	TxECM_EnqFlags( tp, 1 );

#ifdef FDEBUG
	{ char s[100];
	  sprintf( s, "HUFframe[%3d-%3d]%4d %s%s\n",
		  tp->HUFframeECM, len, txDataFILL( tp->bKanal ), s1, s2 );
	  debug_KS( tp->bKanal, s );
	}
#endif
}

void TxECM_IncrementIdxEnqCandidate( T3x * tp ) 
{
	STxECM *	e	= tp->pTxECM;
	SPartPage *	p	= &e->partPage;

	if( PP_IsCompletelyWritten( p ) )
	{
		if( p->idxEnqCandidate == p->frIdxLastFrameInCompletePP )
		{
			p->idxEnqCandidate	= INVALID_IDX;
			SM_NTF_Notify( tp, NTF_ID_ECM_PartialPageCompletelyEnqueued );
		}
		else
		{
			p->idxEnqCandidate++;
		}
	}
	else
	{
		p->idxEnqCandidate++;
	}

	//infomsg( "_%d ", p->idxEnqCandidate );
	
	assert( p->idxEnqCandidate != ECM_MAXNFRAMES_IN_BLOCK );
}





void TxECM_EnqFrame( T3x *tp )
{
	STxECM *		e		= tp->pTxECM;
	SPartPage *		p		= &e->partPage;
/*--- 	unsigned char *	pData	= NULL; ---*/
	int				frIdx	= p->idxEnqCandidate;
	SECMFrame *		fr		= &p->frames[frIdx];
	int				i;
	unsigned int	crc;

	assert( frIdx < 256 );
	assert( fr->bReadyToBeEnq );
	assert( frIdx != INVALID_IDX );

	infomsg( "_%d ", frIdx );
	p->numFramesInPage++;
	
	e->HUFcrc = 0x0ffff;
	TxECM_EnqFlags( tp, 1 );
	TxECM_EnqByte( tp, ADDRESS  );
	TxECM_EnqByte( tp, CONTROL0 );
	TxECM_EnqByte( tp, FCD		 );
	TxECM_EnqByte( tp, REVBYTE[frIdx] );


/*- DATA    256 Byte --------------------------------------------------*/
	for( i = 0; i < fr->len; i++ ) 	
	{
		TxECM_EnqByte( tp, fr->data[i] );
	}

/*- FCS     2   Byte --------------------------------------------------*/
	crc = ~e->HUFcrc;

	//if( fr->bCorruptForTesting )
	//{
	//	crc	= 0;
	//}

#if TEST_TX_ECM
	ECM_Test_Corrupt( &glob_ECMTest, frIdx, &crc );
#endif


	TxECM_EnqByte( tp, ( crc >> 8 ) & 0x0ff );
	TxECM_EnqByte( tp,   crc        & 0x0ff );

/*- FLAGs   max 4 -----------------------------------------------------*/
	TxECM_EnqFlags( tp, 1 );

#ifdef FDEBUG
	{ char s[100];
	  sprintf( s, "HUFframe[%3d-%3d]%4d %s%s\n",
		  tp->HUFframeECM, len, txDataFILL( tp->bKanal ), s1, s2 );
	  debug_KS( tp->bKanal, s );
	}
#endif

}

/*=====================================================================*\
\*=====================================================================*/
/*static*/ void TxECM_EnqFlags( T3x *tp, int nFlags )
{
	STxECM * e	= tp->pTxECM;

	e->HUFones = 0;
	switch( e->HUFbits )
	{ case 0 : default :
		while( nFlags-- ) TXDataENQU1( tp, FLAG );
		e->HUFbyte = e->HUFbits = 0;
		return;
	  case 7 :
		while( nFlags-- )
		{ TXDataENQU1( tp, ( e->HUFbyte << 1 ));
		  e->HUFbyte = FLAG;
		}
		return;
	  case 6 :
		while( nFlags-- )
		{ TXDataENQU1( tp, ( e->HUFbyte << 2 ) | 0x01);
		  e->HUFbyte = FLAG;
		}
		return;
	  case 5 :
		while( nFlags-- )
		{ TXDataENQU1( tp, ( e->HUFbyte << 3 ) | 0x03);
		  e->HUFbyte = FLAG;
		}
		return;
	  case 4 :
		while( nFlags-- )
		{ TXDataENQU1( tp, ( e->HUFbyte << 4 ) | 0x07);
		  e->HUFbyte = FLAG;
		}
		return;
	  case 3 :
		while( nFlags-- )
		{ TXDataENQU1( tp, ( e->HUFbyte << 5 ) | 0x0f);
		  e->HUFbyte = FLAG;
		}
		return;
	  case 2 :
		while( nFlags-- )
		{ TXDataENQU1( tp, ( e->HUFbyte << 6 ) | 0x1f);
		  e->HUFbyte = FLAG;
		}
		return;
	  case 1 :
		while( nFlags-- )
		{ TXDataENQU1( tp, ( e->HUFbyte << 7 ) | 0x3f);
		  e->HUFbyte = FLAG;
		}
		return;
	}
}


void TxECM_Init_StuffingParms( STxECM * e )
{
	e->HUFbits	= 0;
	e->HUFbyte	= 0;
	e->HUFones	= 0;
} 

 
void TxECM_Init( T3x * tp )
{
	STxECM * e	= tp->pTxECM;

	
	memset( e, 0, sizeof( *e ) );
	PP_Init( &e->partPage );
	e->pageIdx	= INVALID_IDX;
	e->blockIdx	= INVALID_IDX;
	e->tp		= tp;	

	TxECM_Init_StuffingParms( e );
	TxECM_RegisterNewPage( e );

	//infomsg( "TxECM_Init() no error sizeof( e->frameBuf[] ) %d \n", sizeof( e->frameBuf ) );
}




void TxECM_PrepareEnqueueingStartFlags( T3x * tp )
{
	STxECM * e	= tp->pTxECM;

	//infomsg( "TxECM_PrepareEnqueueingStartFlags no error\n" );

	e->remainingNStartFlags	= e->maxStartFlags;
}


void TxECM_InvokeSendingStartFlags( T3x * tp )
{
	STxECM * e	= tp->pTxECM;

	infomsg( "TxECM_InvokeSendingStartFlags no error\n" );

	e->remainingNStartFlags	= e->maxStartFlags;

}


void PP_Init( SPartPage * p )
{
	//infomsg( "PP_Init() no error \n" );
	memset( p, 0, sizeof( *p ) );
	p->frIdxLastFrameInCompletePP	= INVALID_IDX;
	p->idxEnqCandidate				= 0;

}


/*static*/ void PP_PrintFramesToBeRetransmitted( SPartPage * p )
{
	int i;
	infomsg( "PP_PrintFramesToBeRetransmitted(): " );
	for( i = 0; i <= p->frIdxLastFrameInCompletePP; i++ )
	{
		if( p->frames[i].bToBeRetransmitted )
		{
			infomsg( "%d, ", i );
		}
	}
	infomsg( "\n" );
}

#if 0
static void PP_PrintCorruptedFrames( SPartPage * p )
{
	int i;
	infomsg( "PP_PrintCorruptedFrames(): " );
	for( i = 0; i < ECM_MAXNFRAMES_IN_BLOCK; i++ )
	{
		if( p->frames[i].bCorruptForTesting )
		{
			infomsg( "%d, ", i );
		}
	}
	infomsg( "\n" );
}
#endif

void PP_MarkFramesToBeRetransmitted( SPartPage * p, const unsigned char * pPPR_FIF )	
{
	int	i;
	int j;

	//const int nPPR_FIF_Bytes	= ( p->frIdxLastFrameInCompletePP + 1 ) >> 3;  

	const int nPPR_FIF_Bytes	= ECM_MAXNFRAMES_IN_BLOCK >> 3;	// one byte of FIF has got the 
																//  PPR information for 8 frames

	//infomsg( "PP_MarkFramesToBeRetransmitted  frIdxLastFrameInCompletePP %d\n", p->frIdxLastFrameInCompletePP );
	
	j = 0;

	for( i = 0; i < nPPR_FIF_Bytes; i++ )
	{
		assert( j + 7 < ECM_MAXNFRAMES_IN_BLOCK );
		p->frames[ j	 ].bToBeRetransmitted	= ( ( pPPR_FIF[i] >> 7 ) & 1 );
		p->frames[ j + 1 ].bToBeRetransmitted	= ( ( pPPR_FIF[i] >> 6 ) & 1 );
		p->frames[ j + 2 ].bToBeRetransmitted	= ( ( pPPR_FIF[i] >> 5 ) & 1 );
		p->frames[ j + 3 ].bToBeRetransmitted	= ( ( pPPR_FIF[i] >> 4 ) & 1 );
		p->frames[ j + 4 ].bToBeRetransmitted	= ( ( pPPR_FIF[i] >> 3 ) & 1 );
		p->frames[ j + 5 ].bToBeRetransmitted	= ( ( pPPR_FIF[i] >> 2 ) & 1 );
		p->frames[ j + 6 ].bToBeRetransmitted	= ( ( pPPR_FIF[i] >> 1 ) & 1 );
		p->frames[ j + 7 ].bToBeRetransmitted	= ( ( pPPR_FIF[i]      ) & 1 );
		j += 8;
	}

//#warning PP_MarkFramesToBeRetransmitted
//if( p->frames[ 9 ].bToBeRetransmitted )
//{
//	p->frames[ 2 ].bToBeRetransmitted	= 1;
//}
//if( p->frames[ 8 ].bToBeRetransmitted )
//{
//	p->frames[ 1 ].bToBeRetransmitted	= 1;
//}


	p->idxEnqCandidate	= INVALID_IDX;

	PP_PrintFramesToBeRetransmitted( p );
}


void PP_MarkFramesToBeRetransmitted_Special( SPartPage * p )
{
	p->frames[  53 ].bToBeRetransmitted	= 1;
	p->frames[ 111 ].bToBeRetransmitted	= 1;
	p->frames[ 190 ].bToBeRetransmitted	= 1;
	p->frames[ 245 ].bToBeRetransmitted	= 1;

	p->idxEnqCandidate	= INVALID_IDX;

	PP_PrintFramesToBeRetransmitted( p );
}


#if 1
int PP_BPPRDemandsRetransmission( SPartPage * p, const unsigned char * pPPR_FIF )	
{
	int	i;

	//const int nPPR_FIF_Bytes	= ( p->frIdxLastFrameInCompletePP + 1 ) >> 3;  

	// const int nPPR_FIF_Bytes	= ECM_MAXNFRAMES_IN_BLOCK >> 3;	// one byte of FIF has got the 
																//  PPR information for 8 frames

	const int 		nFrames				= p->frIdxLastFrameInCompletePP + 1;
	const int 		nCompleteBytes		= nFrames >> 3;
	const int 		nRemainingFrames	= nFrames - ( nCompleteBytes << 3 );
	
	int				bOr					= 0;
	unsigned char	lastByte			= REVBYTE[ pPPR_FIF[nCompleteBytes] ];
	//infomsg( "PP_BPPRDemandsRetransmission() lastByte 0x%02x\n", lastByte );


	//infomsg( "PP_BPPRDemandsRetransmission() no error nFrames %d nCompleteBytes %d nRemainingFrames %d\n", 
	//	nFrames, nCompleteBytes, nRemainingFrames );

	for( i = 0; i < nCompleteBytes; i++ )
	{
		bOr = ( bOr || (int)pPPR_FIF[i] );
		//infomsg( "i %d bOr %d\n", i, bOr );
	}

	for( i = 0; i < nRemainingFrames; i++ )
	{
		bOr = ( bOr || (int)( lastByte & 1 ) );
		//infomsg( "_ _ i %d bOr %d\n", i, bOr );
		lastByte >>= 1;
	}

	//infomsg( "PP_BPPRDemandsRetransmission() p->frIdxLastFrameInCompletePP %d\n", p->frIdxLastFrameInCompletePP );
	//infomsg( "PP_BPPRDemandsRetransmission() nCompleteBytes %d nRemainingFrames %d, ret %d\n", nCompleteBytes, nRemainingFrames, bOr);
	
	return bOr;

}
#endif


int PP_IsCompletelyWritten( const SPartPage * p )
{
	if( p->frIdxLastFrameInCompletePP != INVALID_IDX )
	{
		return 1;
	}
	else
	{
		return 0;
	}
}


static void PP_Finish( STxECM * e, int frIdxLastFrameInCompletePP )
{
	e->partPage.frIdxLastFrameInCompletePP	= frIdxLastFrameInCompletePP;	
	TxECM_IncrementBlockIdx( e );
}



int TxECM_NextFrameFitsIntoTxDataQ( T3x *tp )
{
	SPartPage *			p			= &tp->pTxECM->partPage;

	int					idx			= p->idxEnqCandidate;

	
	assert( idx < ECM_MAXNFRAMES_IN_BLOCK );

	if( idx != INVALID_IDX )
	{
		const SQStatus * 	t			= &tp->pFlowCtrl->TxQ;		// TX queue
		//int	doubleLen	= 2 * fr->len;		// We assure that twice the length fits into the 
		int		doubleLen	= 2 * p->frames[p->idxEnqCandidate].len;		// We assure that twice the length fits into the 
								//  tx data queue because the bytes from the frame
								//  are expanded by bit stuffing
		int		bFits		= ( doubleLen <= t->GetFree( t ) );
		return bFits;
	}
	else
	{
		assert( idx == INVALID_IDX );
		return 0;
	}
}


int EnqToTxDataQ_StartFlags_returnsFinished( T3x * tp )
{
	unsigned char		bb[100];
	int					len, txLen;
	STxECM *			e		= tp->pTxECM;
	const SQStatus * 	t		= &tp->pFlowCtrl->TxQ;		// TX queue
	const int			free	= t->GetFree( t );
	int					ret		= 0;

	memset( bb, FLAG, 100 );

	if( e->remainingNStartFlags > free )
	{
		len						= free;
		e->remainingNStartFlags -=len;
		ret						= 0;
	}
	else
	{
		len						= e->remainingNStartFlags;
		e->remainingNStartFlags	= 0;
		ret						= 1;
	}

	while( len > 0 )
	{ txLen = len > 100 ? 100 : len;
	  TXDataENQU( tp, bb, txLen );
	  len -= txLen;
	}
	return ret;
}





void TxECM_RegisterNewPage( STxECM * e )
{
	//infomsg( "TxECM_RegisterNewPage() no error\n" );

	e->blockIdx					= INVALID_IDX;
	e->newPageFlag				= 1;

	if( e->pageIdx == INVALID_IDX )
	{
		//infomsg( "TxECM_RegisterNewPage()  e->pageIdx	= 0\n" );
		e->pageIdx	= 0;
	}
	else
	{
		//infomsg( "TxECM_RegisterNewPage() no error  e->pageIdx++\n" );
		e->pageIdx++;
	}
}


#if 0
static void Print_ECMFrames( const SPartPage * p )
{
	int frameIdxWrite	= 0;
	int rdIdx	= 0;

	for( frameIdxWrite	= 0; frameIdxWrite < ECM_MAXNFRAMES_IN_BLOCK; frameIdxWrite++ )
	//for( frameIdxWrite	= 0; frameIdxWrite < 4; frameIdxWrite++ )
	{
		//infomsg( "\nfrIdx %d\n", frameIdxWrite );
		for( rdIdx	= 0; rdIdx < ECM_MAXNFRAMES_IN_BLOCK; rdIdx++ )
		//for( rdIdx	= 0; rdIdx < 4; rdIdx++ )
		{
			//infomsg( "%02x ", p->frames[frameIdxWrite].data[rdIdx] );
			if( p->frames[frameIdxWrite].data[rdIdx] != 0xaa )
			{
				infomsg( "Print_ECMFrames() error \n" );
				infomsg( "%02x ", p->frames[frameIdxWrite].data[rdIdx] );
			}
			else
			{
				infomsg( "_" );
			}
		}
	}

}
#endif
	

#if TEST_TX_ECM

void ECM_Test_CorruptChosenFrames_Init(	ECM_Test_ChosenFrames * t,	T3x * tp )
{
	int i;
	memset( t, 0, sizeof( *t ) );

	t->tp				= tp;
	t->txCnt			= 0;

	t->bFrameCorrupt[0]			= 1;
	t->bFrameCorrupt[1]			= 1;
	t->bFrameCorrupt[2]			= 1;
	t->bFrameCorrupt[3]			= 1;

	t->bDisturbTransmissionOfPartialPage[0]	= 1;
	t->bDisturbTransmissionOfPartialPage[1]	= 1;

	ECM_Test_CorruptChosenFrames_Print( t );

}

static void ECM_Test_CorruptChosenFrames_Print( ECM_Test_ChosenFrames * t )
{
	int i;
	infomsg( "ECM_Test_CorruptChosenFrames_Print(): " );
	for( i = 0; i <= ARR_DIM( t->bFrameCorrupt ); i++ )
	{
		if( t->bFrameCorrupt[i] )
		{
			infomsg( "%d, ", i );
		}
	}
	infomsg( "\n" );
}



static void ECM_Test_CorruptChosenFrames_Corrupt( ECM_Test_ChosenFrames * t, int frIdx, unsigned int * pCrc )
{
	infomsg( "ECM_Test_CorruptChosenFrames_Corrupt() error: funktioniert nicht mehr, txCnt wird nicht mehr aktualisiert\n" );
	if( t->bFrameCorrupt[frIdx] && t->bDisturbTransmissionOfPartialPage[t->txCnt] )
	{
		infomsg( "Ü%d %dÜ", frIdx, t->txCnt );
		*pCrc	= 0;
	}
}


void ECM_Test_CorruptChosenFrames_UpdateTxCnt(	ECM_Test_ChosenFrames * t, int txCnt )
{
	//infomsg( "ECM_Test_CorruptChosenFrames_UpdateTxCnt no error \n" );

	t->txCnt	= txCnt;
}

static void ECM_Test_CorruptNthFrame_Init( ECM_Test_nthFrames * t, T3x * tp )
{
	t->tp			= tp;	
	t->frCnt		= 0;
	t->log2Period	= 3;
	t->bActive		= 1;
}


void ECM_Test_CorruptNthFrame_SwitchOn( ECM_Test_nthFrames * t )
{
	t->bActive	= 1;
}

void ECM_Test_CorruptNthFrame_SwitchOff( ECM_Test_nthFrames * t )
{
	t->bActive	= 0;
}


void ECM_Test_CorruptNthFrame_Toggle( ECM_Test_nthFrames * t )
{
	t->bActive	= !t->bActive;
}

static void ECM_Test_CorruptNthFrame_Corrupt( ECM_Test_nthFrames * t, int frIdx, unsigned int * pCrc )
{
	const unsigned period	= 1 << t->log2Period;

	static int jitter	= 0;

	if( ( !( ( t->frCnt + 1 + jitter ) & (period - 1 ) ) )  && t->bActive )
	{
		infomsg( "Ü%d ", frIdx );
		*pCrc	= 0;
	}

	jitter	= ( jitter + 7 ) % 3;

	t->frCnt++;
}

void ECM_Test_Init( ECM_Test * ecmTest, T3x * tp )
{
	//ECM_Test_CorruptChosenFrames_Init(	&ecmTest->ECMTestChosenFrames,	tp );
	ECM_Test_CorruptNthFrame_Init(		&ecmTest->ECMTestnthFrames,		tp );
}

static void ECM_Test_Corrupt( ECM_Test * ecmTest, int frIdx, unsigned int * pCrc )
{
	//ECM_Test_CorruptChosenFrames_Corrupt(	&ecmTest->ECMTestChosenFrames,	frIdx, pCrc );
	ECM_Test_CorruptNthFrame_Corrupt(		&ecmTest->ECMTestnthFrames,		frIdx, pCrc );
}


#endif
