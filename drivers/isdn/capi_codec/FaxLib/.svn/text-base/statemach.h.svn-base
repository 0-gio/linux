#ifndef STATEMACH_INCLUDED
#define STATEMACH_INCLUDED


enum
{
	// notifications for parser state machine
	NTF_ID_TRN_LeaveState						= 0,
	NTF_ID_txSFF_PAGEHEADER_notLastPage			= 1,
	NTF_ID_txSFF_PAGEHEADER_lastPage			= 2,
	NTF_ID_OnTxDataQEmpty						= 3,
	NTF_ID_txSFF_PAGE_RESOLVERTICAL				= 4,
	NTF_ID_ECM_StartFlagsEnqueued				= 5,
	NTF_ID_ECM_PartialPageCompletelyEnqueued	= 6,
	NTF_ID_ECM_PartialPageSaturated				= 7,
	NTF_ID_ECM_3RCPFramesEnqueued				= 8,
	NTF_ID_ECM_ParseNextPartialPage				= 9,
	NTF_ID_ECM_AllDataSuccessfullyTransmitted	= 10,
	NTF_ID_ECM_TransmissionFailedAndFinished	= 11,
	NTF_ID_ECM_SFF_PHASE_DATA					= 12,
	NTF_ID_ECM_PPR								= 13,
	NTF_ID_ECM_PPRFramesEnqueued				= 14,
	NTF_NELEMS									= NTF_ID_ECM_PPRFramesEnqueued + 1

};

typedef struct SNotif_
{
	int						val;
	const unsigned char *	name;
}SNotif;


typedef struct SSM_Notifications_
{
	SNotif arr[NTF_NELEMS];

	// Nicht vergessen: Neue registrieren!

}SSM_Notifications;


struct SSM_StateMachine_;

typedef void	(* FP_void_sm )			( struct SSM_StateMachine_ * );
typedef int		(* FP_int_t3x )			( struct SSM_StateMachine_ * );
typedef int		(* FP_int_sm_int )		( struct SSM_StateMachine_ *, int  );

typedef struct SSM_State_
{
	FP_void_sm				Tick;					// state machine tick
	FP_void_sm				EnqToTxDataQ;
	FP_int_sm_int			ParseSFF;

	const unsigned char *	name;

}SSM_State;


typedef struct SSM_StateVars_
{
	int	bLastPage;
	int bPageComplete;

}SSM_StateVars;

struct T3x_;

typedef struct SSM_StateMachine_
{
	struct T3x_ *			tp;
	SSM_State				SM_Reading1stPageHeaderForResolution;
	SSM_State				SM_WaitingForEndOfTraining;
	SSM_State				SM_noECM_ContHeader_EnqueuingPageData;
	SSM_State				SM_noECM_WaitingForTxDataQToBeEmpty;
	SSM_State				SM_ECM_PrepareNextPartialPage;
	SSM_State				SM_ECM_PrepareRetransmission;
	SSM_State				SM_ECM_EnqStartFlags_NextPartialPage;
	SSM_State				SM_ECM_EnqStartFlags_Retransmission;
	SSM_State				SM_ECM_ParseSFF;						// parse SFF data
	SSM_State				SM_ECM_EmptyActByte;					// after finding completely parsed page
	SSM_State				SM_ECM_EmptyFrameBuf;					// 
	SSM_State				SM_ECM_PPSaturated_ParseToCheckEndOfPage;			// go on parsing SFF data until we know if this is the last page
	SSM_State				SM_ECM_EnqRestOfCompletePartialPage;	// If the partial page is complete, enqueue the rest of it to the 
																	//  Tx data qeueue
	SSM_State				SM_ECM_Enq3RCP;							// enqueue three RCP symbols
	SSM_State				SM_ECM_WaitForTxDataQToBeEmpty;			
	SSM_State				SM_ECM_PPS;
	SSM_State				SM_noECM_EnqueingPageHeaderOrDataOfNon1stPage;
	SSM_State				SM_ParsingSFFFinished;
	SSM_State				SM_ECM_EnqPPRFrames;
	  
	SSM_State *				state;
	SSM_Notifications		notifs;
	SSM_StateVars			stateVars;
	int						bActivateMessages;

}SSM_Statemachine;



void	SM_InitStateVars(	SSM_StateVars * v );
int		StateMachine_Tick(	struct T3x_ * tp, int cnt );
void	SM_Init(			struct T3x_ * tp );
void	SM_NTF_Notify(		struct T3x_ * tp, int id );







#endif //STATEMACH_INCLUDED 

