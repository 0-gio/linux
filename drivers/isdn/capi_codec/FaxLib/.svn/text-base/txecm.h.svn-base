#ifndef TXECM_INCLUDED
#define TXECM_INCLUDED

#define TEST_TX_ECM_IN_TXECMH			0

#if TEST_TX_ECM_IN_TXECMH
#warning TEST_TX_ECM_IN_TXECMH
#endif

#if TEST_TX_ECM_IN_TXECMH
	struct ECM_Test_;
extern struct ECM_Test_	glob_ECMTest;
#endif

enum
{
	ECM_NBYTES_IN_FRAME				= 256,
	ECM_MAXNFRAMES_IN_BLOCK			= 256
};

typedef struct SECMFrame_	
{ 
	int				bReadyToBeEnq;
	int				bToBeRetransmitted;
	int				bCorruptForTesting;
	int				len;
	unsigned char	data[ ECM_NBYTES_IN_FRAME ];
} SECMFrame;

typedef struct SPartPage_
{ 
	int				frameIdxWrite;	// current frame index, selecting the current frame in frames, to which data is written
	int				idxEnqCandidate;
	int				frIdxLastFrameInCompletePP;
	int				numFramesInPage;
	SECMFrame		frames[ ECM_MAXNFRAMES_IN_BLOCK ];
} SPartPage;

struct T3x_;

typedef struct STxECM_
{
	int				bitPos;
	int				actByte;
	int				HUFbyte;
	int				HUFbits;
	int				HUFones;
	unsigned int	HUFcrc;	
	int				maxStartFlags;
	int				maxEndFlags;
	int				remainingNStartFlags;
	int				wrIdx;				// selecting byte to be written in current frame
	SPartPage 		partPage;			// partial page	
	unsigned char	frameBuf[ ECM_NBYTES_IN_FRAME ];
	int				pageIdx;			// index of paper page starting at 0
	int				blockIdx;			// index of partial page in paper page
	int				newPageFlag;		// indicates that a new page has started and 
										//  that some delayed action has to be done
	struct T3x_ *	tp;
}STxECM;


void	PP_Init(									struct SPartPage_ * e );
int		PP_IsCompletelyWritten(						const struct SPartPage_ * p );
void	TxECM_Init_StuffingParms(					struct STxECM_ * e );
void	TxECM_InvokeSendingStartFlags(				struct T3x_ * tp );
void	TxECM_PrepareEnqueueingStartFlags(			struct T3x_ * tp );
void	TxECM_WriteBits(							struct T3x_ * tp, int nBits, unsigned code );
void	TxECM_Init(									struct T3x_ * tp );
void	TxECM_RegisterNewPage(						struct STxECM_ * e );
int		TxECM_IsFrameReadyToBeEnq(					const struct STxECM_ * e );
int		TxECM_NextPPRFrameExists(					struct STxECM_ * e );
int		TxECM_Identify1stPPRFrameIfNecessary(		struct STxECM_ * e );
int		TxECM_NextFrameFitsIntoTxDataQ(				struct T3x_ *tp );
void	TxECM_IncrementIdxEnqCandidate(				struct T3x_ * tp );
void	TxECM_EnqFrame(								struct T3x_ *tp );
void	TxECM_EmptyActByte(							struct STxECM_ * e );
void	TxECM_EmptyFrameBuf_FinishPP(				struct STxECM_ * e );
void	TxECM_EnqRCP(								struct T3x_ *tp );
int		TxECM_3RCPFramesAndEndFlagsFitIntoTxDataQ(	struct T3x_ *tp, int nFlags );

void	TxECM_EnqFlags(								struct T3x_ *tp, int nFlags );
void	PP_MarkFramesToBeRetransmitted(				struct SPartPage_ * p, const unsigned char * pPPR_FIF );
void	PP_MarkFramesToBeRetransmitted_Special(		struct SPartPage_ * p );


#if TEST_TX_ECM_IN_TXECMH

enum
{
	//MAX_NUM_PARTIALPAGES_TO_TEST	= 32,
	NUM_TRANSMISSIONS				= 32
};



typedef struct ECM_Test_ChosenFrames_
{
	struct T3x_ *	tp;	
	int 			bFrameCorrupt[						ECM_MAXNFRAMES_IN_BLOCK ];
	//int 			bDisturbPartialPage[				MAX_NUM_PARTIALPAGES_TO_TEST ];
	int 			bDisturbTransmissionOfPartialPage[	NUM_TRANSMISSIONS ];
	int 			txCnt;								// count the number of transmissions of one partial page
}ECM_Test_ChosenFrames;



typedef struct ECM_Test_nthFrames_
{
	struct T3x_ *	tp;	
	int 			frCnt;								
	int				log2Period;
	int				bActive;
}ECM_Test_nthFrames;


typedef struct ECM_Test_
{
	ECM_Test_ChosenFrames	ECMTestChosenFrames;
	ECM_Test_nthFrames		ECMTestnthFrames;
}ECM_Test;

void ECM_Test_Init(								ECM_Test * ecmTest, struct T3x_ * tp );

void 	ECM_Test_CorruptChosenFrames_UpdateTxCnt(	ECM_Test_ChosenFrames * t, int txCnt );
void 	ECM_Test_CorruptNthFrame_SwitchOn(			ECM_Test_nthFrames * t );
void 	ECM_Test_CorruptNthFrame_SwitchOff(			ECM_Test_nthFrames * t );
void 	ECM_Test_CorruptNthFrame_Toggle(			ECM_Test_nthFrames * t );
void	ECM_Test_CorruptChosenFrames_Init(			ECM_Test_ChosenFrames * t,	struct T3x_ * tp );

#endif


#endif //TXECM_INCLUDED
