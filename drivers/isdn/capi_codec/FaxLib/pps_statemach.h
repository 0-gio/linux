#ifndef PPS_STATEMACH_INCLUDED
#define PPS_STATEMACH_INCLUDED





enum
{
	PPS_SM_MAGIC			= 0x389276ac,
	MAX_NUM_PPR_BEFORE_CTC	= 4,

	ID_PPS_NULL				= 0,
	ID_PPS_MPS				= 1,
	ID_PPS_EOP				= 2,
	ID_PPR					= 3,
	ID_FALLBACK				= 4,
	ID_EOR					= 5,
	ID_NELEMS				= ID_EOR + 1

};

typedef struct PPS_StateVars_
{
	int bWaitingForRetransmission;
	int	nReceivedPPRInBlock;
	int bRequestingCTC;
	int	pageIdx;							// index of current page
	int	blockIdxInPage;
	int nFallbacks;
	int msgCnt;
}PPS_StateVars;

struct PPS_StatePool_;
struct PPS_SuperState_;
typedef void 					( * FP_void_t3x )					( struct T3x_ * );
typedef void 					( * FP_void_void )					( void );
typedef struct PPS_State_ *		( * FP_PPSState_PPSSuperstate_int )	( struct PPS_SuperState_ *, int );

typedef struct PPS_SuperState_	// base class
{
	// public
	PPS_StateVars *					pStateVars;
	FP_void_t3x						SendPPS;
	FP_void_t3x						SendEOR;
	FP_void_void					PPS_DraussenMessage;
	FP_void_void					EOR_DraussenMessage;
	int								bTransmissionFinished;

	// private
	const unsigned char *			name;
	struct PPS_StatePool_ *			pPool;
	FP_PPSState_PPSSuperstate_int	EventHandler;
}PPS_SuperState;


struct PPS_State_;
typedef void ( * FP_void_PPSState_PPSState ) ( struct PPS_State_ *, struct PPS_State_ ** );

typedef struct PPS_State_
{
	struct PPS_SuperState_		superState;
	const unsigned char *		name;
	FP_void_PPSState_PPSState	Entry;
}PPS_State;


typedef struct PPS_StatePool_
{
	PPS_State			ini_ini;				// initial pseudostate
	PPS_State			null_first;				// first partial page in page but not last
	PPS_State			null_inner;				// not first and not last partial page in page
	PPS_State			mps_entirePage;			// partial page is the only one in a non-last page
	PPS_State			mps_notEntirePage;		// partial page is the last one in a page which is not the last page,
													//  but not the only partial page
	PPS_State			eop_entirePage;			// the only partial page in last page
	PPS_State			eop_notEntirePage;		// not the only partial page in last page
}PPS_StatePool;


typedef struct PPS_Statemachine_
{
	unsigned int	magic;
	PPS_StatePool	pool;
	PPS_StateVars	stateVars;
	PPS_State *		pState;
}PPS_Statemachine;



struct SSM_StateVars_;
struct T3x_;
int						PPS_SM_Init(					PPS_Statemachine * p );
void					PPS_SM_EventHandler(			void * p_, int ev );
void					PPS_SM_EventHandlerFCF(			void * p_, unsigned char secondFacsimileControlField );
int						PPS_SM_CreateEvent(				struct SSM_StateVars_ * v );
const PPS_StateVars *	PPS_SM_GetStateVars(			void * p_ );
void 					PPS_SM_SendPPS(					void * p_, struct T3x_ * tp );
void 					PPS_SM_SendEOR(					void * p_, struct T3x_ * tp );
int						PPS_SM_BTransmissionFinished(	void * p_ );
void 					PPS_SM_PPS_DraussenMessage( 	void * p_ );
void 					PPS_SM_EOR_DraussenMessage( 	void * p_ );
int						PPS_SM_BRequestingCTC(			void * p_ );
void					PPS_SM_IncMsgCnt(				void * p_ );

#endif // PPS_STATEMACH_INCLUDED 
