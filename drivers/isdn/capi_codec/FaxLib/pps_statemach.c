#include "T30Modem.h"
#include "pps_statemach.h"


typedef struct PPSEvent_
{
	int						id;
	const unsigned char *	name;
}PPSEvent;


const PPSEvent evArr[ID_NELEMS]	=	{ 
										{ ID_PPS_NULL,	"PPS_NULL" },
										{ ID_PPS_MPS,	"PPS_MPS"},
										{ ID_PPS_EOP,	"PPS_EOP"},
										{ ID_PPR,		"PPR " },
										{ ID_FALLBACK,	"Fallback" },
										{ ID_EOR,		"EOR" }
									};


static int						PPS_SM_Check( PPS_Statemachine * p );
#if PPS_STATEMACH_MSGS
static const unsigned char *	GetEventName( int ev );
#endif
static void						PrintEventName( const unsigned char * fctName, int ev );

static PPS_State * EventHandler_Initial( PPS_SuperState * sup, int ev );
static PPS_State * EventHandler_NULL(	 PPS_SuperState * sup, int ev );
static PPS_State * EventHandler_MPS(	 PPS_SuperState * sup, int ev );
static PPS_State * EventHandler_EOP(	 PPS_SuperState * sup, int ev );

static void Entry_ResetBlockIdx(	PPS_State * me, PPS_State **ppState );
static void Entry_Simple(			PPS_State * me, PPS_State **ppState );

static void PPS_StatePool_Init( PPS_StatePool * p, PPS_StateVars * pStateVars );

static void PPS_SuperState_Init( 		PPS_SuperState *				p, 
										const unsigned char *			name,
										PPS_StateVars *					pStateVars,
										struct PPS_StatePool_ *			pPool,
										FP_void_t3x						SendPPS,
										FP_void_t3x						SendEOR,
										int								bTxFinished,
										FP_void_void					PPS_DraussenMessage,
										FP_void_void					EOR_DraussenMessage,
										FP_PPSState_PPSSuperstate_int	EventHandler );
static void PPS_SuperState_Init_Initial(	PPS_SuperState *	p,
											PPS_StateVars *		pStateVars,
											PPS_StatePool *		pPool );
static void PPS_SuperState_Init_NULL(		PPS_SuperState *	p,
											PPS_StateVars *		pStateVars,
											PPS_StatePool *		pPool );
static void PPS_SuperState_Init_MPS( 		PPS_SuperState *	p,
											PPS_StateVars *		pStateVars,
											PPS_StatePool *		pPool );
static void PPS_SuperState_Init_EOP( 		PPS_SuperState *	p,
											PPS_StateVars *		pStateVars,
											PPS_StatePool *		pPool );

typedef void ( * FP_SuperState_Init)( PPS_SuperState *, PPS_StateVars *, struct PPS_StatePool_ * );

static void PPS_State_Init(	PPS_State *					p, 
							const unsigned char *		name, 
							FP_SuperState_Init			SupInit,
							PPS_StateVars *				pStateVars, 
							PPS_StatePool *				pPool,	
							FP_void_PPSState_PPSState	Entry );

static void	Send_PPS_EOP(							T3x *tp );
static void	Send_PPS_MPS(							T3x *tp );
static void	Send_PPS_NULL(							T3x *tp );
static void	Send_PPS_XXX(							T3x *tp, int postMsgCmd );
static void	Send_EOR_EOP(							T3x *tp );
static void	Send_EOR_MPS(							T3x *tp );
static void	Send_EOR_NULL(							T3x *tp );
static void	Send_EOR_XXX(							T3x *tp, int postMsgCmd );
static void PPS_EOP_DraussenMessage(				void );
static void PPS_MPS_DraussenMessage(				void );
static void PPS_NULL_DraussenMessage(				void );
static void EOR_EOP_DraussenMessage(				void );
static void EOR_MPS_DraussenMessage(				void );
static void EOR_NULL_DraussenMessage(				void );
static void PPS_SM_HandlePPR(						PPS_StateVars * v );

static int PPS_SM_Check( PPS_Statemachine * p )
{
	if( p->magic == PPS_SM_MAGIC )
	{
		return 1;
	}
	else
	{
		infomsg( "PPS_SM_Check failed\n" );
		return 0;
	}
}


int PPS_SM_Init( PPS_Statemachine * p )
{
	memset( p, 0, sizeof( *p ) );

	p->magic	= PPS_SM_MAGIC;
	
	PPS_StatePool_Init( &p->pool, &p->stateVars );

	p->pState	= &p->pool.ini_ini;

	return 1;
}




static void PPS_StatePool_Init( PPS_StatePool * p, PPS_StateVars * pStateVars )
{
	PPS_StateVars *			v	= pStateVars;

	PPS_State_Init( &p->ini_ini,			"PPS_Initial ",				PPS_SuperState_Init_Initial,	v, p, Entry_ResetBlockIdx );
	PPS_State_Init( &p->null_first,			"PPS_NULL_First ",			PPS_SuperState_Init_NULL,		v, p, Entry_ResetBlockIdx );
	PPS_State_Init( &p->null_inner,			"PPS_NULL_Inner ",			PPS_SuperState_Init_NULL,		v, p, Entry_Simple);
	PPS_State_Init( &p->mps_entirePage,		"PPS_MPS_EntirePage ",		PPS_SuperState_Init_MPS, 		v, p, Entry_ResetBlockIdx );
	PPS_State_Init( &p->mps_notEntirePage,	"PPS_MPS_NotEntirePage ",	PPS_SuperState_Init_MPS, 		v, p, Entry_Simple);
	PPS_State_Init( &p->eop_entirePage,		"PPS_EOP_EntirePage ",		PPS_SuperState_Init_EOP, 		v, p, Entry_ResetBlockIdx );
	PPS_State_Init( &p->eop_notEntirePage,	"PPS_EOP_NotEntirePage ",	PPS_SuperState_Init_EOP, 		v, p, Entry_Simple);

}



static void PPS_SuperState_Init( PPS_SuperState *			p, 
							const unsigned char *			name,
							PPS_StateVars *					pStateVars,
							struct PPS_StatePool_ *			pPool,
							FP_void_t3x						SendPPS,
							FP_void_t3x						SendEOR,
							int								bTxFinished,
							FP_void_void					PPS_DraussenMessage,
							FP_void_void					EOR_DraussenMessage,
							FP_PPSState_PPSSuperstate_int	EventHandler )
{
	p->name						= name;
	p->pStateVars				= pStateVars;
	p->pPool					= pPool;
	p->SendPPS					= SendPPS;
	p->SendEOR					= SendEOR;
	p->bTransmissionFinished	= bTxFinished;
	p->PPS_DraussenMessage		= PPS_DraussenMessage;
	p->EOR_DraussenMessage		= EOR_DraussenMessage;
	p->EventHandler				= EventHandler;
}
	







static void PPS_SuperState_Init_Initial(	PPS_SuperState *	p,
											PPS_StateVars *		pStateVars,
											PPS_StatePool *		pPool )
{
	PPS_SuperState_Init(	p, "SuperState Initial ", pStateVars, pPool,
							NULL, //						SendPPS,
							NULL, //						SendEOR
							1,
							NULL, //					DraussenMessage,
							NULL, //					DraussenMessage,
							EventHandler_Initial );
}


static void PPS_SuperState_Init_NULL(	PPS_SuperState *	p,
										PPS_StateVars *		pStateVars,
										PPS_StatePool *		pPool )
{
	PPS_SuperState_Init(	p, "SuperState PPS-NULL ", pStateVars, pPool,
							Send_PPS_NULL, //						SendPPS,
							Send_EOR_NULL, //					SendEOR,
							0,									// bTransmissionFinished
							PPS_NULL_DraussenMessage, //			PPS_DraussenMessage,
							EOR_NULL_DraussenMessage, //			EOR_DraussenMessage,
							EventHandler_NULL );
}

static void PPS_SuperState_Init_MPS( PPS_SuperState *		p,
									PPS_StateVars *			pStateVars,
									PPS_StatePool *			pPool )
{
	PPS_SuperState_Init(	p, "SuperState PPS-MPS ", pStateVars, pPool,
							Send_PPS_MPS, //						SendPPS,
							Send_EOR_MPS, //						SendEOR,
							0,									// bTransmissionFinished
							PPS_MPS_DraussenMessage, //				PPS_DraussenMessage,
							EOR_MPS_DraussenMessage, //			EOR_DraussenMessage,
							EventHandler_MPS );
}
		
static void PPS_SuperState_Init_EOP(	PPS_SuperState *	p,
										PPS_StateVars *		pStateVars,
										PPS_StatePool *		pPool )
{
	PPS_SuperState_Init(	p, "SuperState PPS-EOP ", pStateVars, pPool,
							Send_PPS_EOP, //						SendPPS,
							Send_EOR_EOP, //						SendEOR,
							1,									// bTransmissionFinished
							PPS_EOP_DraussenMessage, //				PPS_DraussenMessage,
							EOR_EOP_DraussenMessage, //			EOR_DraussenMessage,
							EventHandler_EOP );
}


static void PPS_State_Init(	PPS_State *					p, 
							const unsigned char *		name, 
							FP_SuperState_Init			SupInit,
							PPS_StateVars *				pStateVars, 
							PPS_StatePool *				pPool,	
							FP_void_PPSState_PPSState	Entry )
{
	p->name		= name;
	SupInit( &p->superState, pStateVars, pPool );
	p->Entry	= Entry;
}

void PPS_SM_EventHandler( void * p_, int ev )
{
	PPS_Statemachine *	p			= ( PPS_Statemachine * )p_;
	PPS_State *			s			= NULL;
	PPS_State *			newState	= NULL;
	PPS_SuperState *	sup			= NULL;
	PPS_StateVars *		v			= NULL;

	PrintEventName( "PPS_SM_EventHandler", ev );


	if( !PPS_SM_Check( p ) )
	{
		return;
	}

	v	= &p->stateVars;

	switch( ev )
	{
		case ID_PPR:
			PPS_SM_HandlePPR( v );
			return;
			break;
		case ID_FALLBACK:
			v->nFallbacks++;
			v->nReceivedPPRInBlock	= 0;
			return;
			break;
		case ID_EOR:
			v->bWaitingForRetransmission	= 0;	// no retransmission after EOR
			return;
			break;
		default:
			// do nothing
			break;
	}

	if( v->bWaitingForRetransmission )	// no change in state before retransmission
	{
		assert( ev != ID_PPR );
		v->bWaitingForRetransmission	= 0;
		return;
	}

	s			= p->pState;
	sup			= (PPS_SuperState *)s;
	
	newState	= sup->EventHandler( sup, ev );

	if( newState )
	{
		v->nReceivedPPRInBlock	= 0;

#if PPS_STATEMACH_MSGS		
		infomsg( "PPS_SM_EventHandler() new state " );
		infomsg( newState->name );
		infomsg( "\n" );
#endif
		p->pState	= newState;
	}
}


void PPS_SM_EventHandlerFCF( void * p_, unsigned char secondFacsimileControlField )
{
	int ev	= 0;
	switch( secondFacsimileControlField )
	{
		case PPS_NULL:
			ev	= ID_PPS_NULL;
			break;
		case MPS:
			ev	= ID_PPS_MPS;
			break;
		case EOP:
			ev	= ID_PPS_EOP;
			break;
		case PPR:
			ev	= ID_PPR;
			break;
		default:
			ev  = ID_PPS_NULL;
			infomsg( "PPS_SM_EventHandlerFCF() error, unkown FCF\n" );
	}

	PPS_SM_EventHandler( p_, ev );	
}



int	PPS_SM_CreateEvent( SSM_StateVars * v )
{

	if( v->bPageComplete )
	{
		if( v->bLastPage )
		{
			return ID_PPS_EOP;
		}
		else
		{
			return ID_PPS_MPS;
		}
	}
	else
	{
		return ID_PPS_NULL;
	}
}


const PPS_StateVars * PPS_SM_GetStateVars( void * p_ )
{
	PPS_Statemachine *	p			= ( PPS_Statemachine * )p_;

	if( !PPS_SM_Check( p ) )
	{
		return NULL;
	}

	return (const PPS_StateVars *)p->pState->superState.pStateVars;
}

void PPS_SM_SendPPS( void * p_, T3x * tp )
{
	PPS_Statemachine *	p			= ( PPS_Statemachine * )p_;

	if( !PPS_SM_Check( p ) )
	{
		infomsg( "PPS_SM_SendPPS() error\n" );
		return;
	}
	
	p->pState->superState.SendPPS( tp );
}


void PPS_SM_SendEOR( void * p_, T3x * tp )
{
	PPS_Statemachine *	p	= ( PPS_Statemachine * )p_;

	if( !PPS_SM_Check( p ) )
	{
		infomsg( "EOR_SM_EORSend() error\n" );
		return;
	}
	
	p->pState->superState.SendEOR( tp );
}


int PPS_SM_BTransmissionFinished( void * p_ )
{
	PPS_Statemachine *	p			= ( PPS_Statemachine * )p_;

	if( !PPS_SM_Check( p ) )
	{
		infomsg( "PPS_SM_BTransmissionFinished() error\n" );
		return 0;
	}
	
	return p->pState->superState.bTransmissionFinished;
}


void PPS_SM_PPS_DraussenMessage( void * p_ )
{
	PPS_Statemachine *	p			= ( PPS_Statemachine * )p_;

	if( !PPS_SM_Check( p ) )
	{
		infomsg( "PPS_SM_PPS_DraussenMessage() error\n" );
		return;
	}
	
	p->pState->superState.PPS_DraussenMessage( );
}



void PPS_SM_EOR_DraussenMessage( void * p_ )
{
	PPS_Statemachine *	p			= ( PPS_Statemachine * )p_;

	if( !PPS_SM_Check( p ) )
	{
		infomsg( "PPS_SM_EOR_DraussenMessage() error\n" );
		return;
	}
	
	p->pState->superState.EOR_DraussenMessage( );
}

int	PPS_SM_BRequestingCTC( void * p_ )
{
	PPS_Statemachine *	p	= ( PPS_Statemachine * )p_;
	PPS_StateVars *		v	= NULL;

	//infomsg( "PPS_SM_BRequestingCTC no error\n" );

	if( !PPS_SM_Check( p ) )
	{
		return 0;
	}

	v	= &p->stateVars;

	if( v->bRequestingCTC )
	{
		v->bRequestingCTC		= 0;
		v->nReceivedPPRInBlock	= 0;
		return 1;
	}
	else
	{
		return 0;
	}
}

void PPS_SM_IncMsgCnt( void * p_ )
{
	PPS_Statemachine *	p	= ( PPS_Statemachine * )p_;

	//infomsg( "PPS_SM_BRequestingCTC no error\n" );

	if( !PPS_SM_Check( p ) )
	{
		return;
	}

	p->stateVars.msgCnt++;
}


static PPS_State * EventHandler_Initial( PPS_SuperState * sup, int ev )
{
	PPS_State *			ret		= NULL;
	PPS_State *			target	= NULL;
	PPS_StatePool *		pool	= sup->pPool;
	PPS_StateVars *		v		= sup->pStateVars;

	v->blockIdxInPage		= 0;
	v->nReceivedPPRInBlock	= 0;
	v->pageIdx				= 0;

	switch( ev )
	{
		case ID_PPS_NULL:
			target	= &pool->null_first;
			break;

		case ID_PPS_MPS:
			target	= &pool->mps_entirePage;
			break;

		case ID_PPS_EOP:
			target	= &pool->eop_entirePage;
			break;

		default:
			infomsg( "EventHandler_Initial() error unknown event %d\n", ev );
			return NULL;
	}

	target->Entry( target, &ret );

	return ret;
}


static PPS_State * EventHandler_NULL( PPS_SuperState * sup, int ev )
{
	PPS_State *			ret		= NULL;
	PPS_State *			target	= NULL;
	PPS_StatePool *		pool	= sup->pPool;
	
	sup->pStateVars->blockIdxInPage++;

	switch( ev )
	{
		case ID_PPS_NULL:
			target	= &pool->null_inner;
			break;

		case ID_PPS_MPS:
			target	= &pool->mps_notEntirePage;
			break;

		case ID_PPS_EOP:
			target	= &pool->eop_notEntirePage;
			break;

		default:
			infomsg( "EventHandler_NULL() error unknown event %d\n", ev );
			return NULL;
	}

	target->Entry( target, &ret );

	return ret;
}




static PPS_State * EventHandler_MPS( PPS_SuperState * sup, int ev )
{
	PPS_State *			ret		= NULL;
	PPS_State *			target	= NULL;
	PPS_StatePool *		pool	= sup->pPool;
	
	sup->pStateVars->pageIdx++;
	
#if TEST_TX_ECM
	//ECM_Test_CorruptNthFrame_Toggle( &glob_ECMTest.ECMTestnthFrames );
#endif

	switch( ev )
	{
		case ID_PPS_NULL:
			target	= &pool->null_first;
			break;

		case ID_PPS_MPS:
			target	= &pool->mps_entirePage;
			break;

		case ID_PPS_EOP:
			target	= &pool->eop_entirePage;
			break;

		default:
			infomsg( "EventHandler_MPS() error unknown event %d\n", ev );
			return NULL;
	}

	target->Entry( target, &ret );

	return ret;
}




static PPS_State * EventHandler_EOP( PPS_SuperState * s, int ev )
{
	infomsg( "EventHandler_EOP() error, this should never be called\n" );
	return NULL;
}


static void Entry_ResetBlockIdx( PPS_State * me, PPS_State **ppState )
{
	*ppState	= me;
	me->superState.pStateVars->blockIdxInPage	= 0;
}

static void Entry_Simple( PPS_State * me, PPS_State **ppState )
{
	*ppState	= me;
}



static void Send_PPS_EOP( T3x *tp )
{
	//infomsg( "Send_PPS_EOP()  \n" );
	Send_PPS_XXX( tp, EOP );
}

static void Send_PPS_MPS( T3x *tp )
{
	//infomsg( "Send_PPS_MPS()  \n" );
	Send_PPS_XXX( tp, MPS );
}

static void Send_PPS_NULL( T3x *tp )
{
	//msgNoArg( "Send_PPS_NULL()  \n" );
	Send_PPS_XXX( tp, PPS_NULL );
}


static void Send_PPS_XXX( T3x *tp, int postMsgCmd )
{
	txHDLC_Preamble( tp );
	txHDLC_PPS_XXX( tp, postMsgCmd );
	txHDLC_SigEnd( tp );
}


static void Send_EOR_EOP( T3x *tp )
{
	//infomsg( "Send_EOR_EOP()  \n" );
	Send_EOR_XXX( tp, EOP );
}

static void Send_EOR_MPS( T3x *tp )
{
	//infomsg( "Send_EOR_MPS()  \n" );
	Send_EOR_XXX( tp, MPS );
}

static void Send_EOR_NULL( T3x *tp )
{
	//msgNoArg( "Send_EOR_NULL()  \n" );
	Send_EOR_XXX( tp, PPS_NULL );
}

void Send_EOR_XXX( T3x *tp, int postMsgCmd )
{
	txHDLC_Preamble( tp );
	txHDLC_EOR_XXX( tp, postMsgCmd );
	txHDLC_SigEnd( tp );
}





static void PPS_EOP_DraussenMessage()
{
	msgNoArg( "PPS_EOP draussen" );
}


static void PPS_MPS_DraussenMessage()
{
	msgNoArg( "PPS_MPS draussen" );
}

static void PPS_NULL_DraussenMessage()
{
	msgNoArg( "PPS_NULL draussen" );
}



static void EOR_EOP_DraussenMessage()
{
	msgNoArg( "EOR_EOP draussen" );
}


static void EOR_MPS_DraussenMessage()
{
	msgNoArg( "EOR_MPS draussen" );
}

static void EOR_NULL_DraussenMessage()
{
	msgNoArg( "EOR_NULL draussen" );
}

static void PPS_SM_HandlePPR( PPS_StateVars * v ) 
{
	v->nReceivedPPRInBlock++;
	v->bWaitingForRetransmission	= 1;
	if( v->nReceivedPPRInBlock >= MAX_NUM_PPR_BEFORE_CTC )
	{
		//infomsg( "PPS_SM_HandlePPR() no error, v->bRequestingCTC	= 1\n" );
		v->bRequestingCTC	= 1;
	}
}

#if PPS_STATEMACH_MSGS
static const unsigned char * GetEventName( int ev )
{
	const int	nElems	= ARR_DIM( evArr );
	int			i;

	for( i = 0; i < nElems; i++ )
	{
		if( ev == evArr[i].id )
		{
			return evArr[i].name;
		}
	}

	return "invalid event name";
}
#endif

static void PrintEventName( const unsigned char * fctName, int ev )
{
#if PPS_STATEMACH_MSGS
	infomsg( fctName );
	infomsg( "() PPS event " );
	infomsg( GetEventName( ev ) );
	infomsg( "\n" );
#endif
}
