#include "T30Modem.h"
#include "retval_statemach.h"

enum
{
	ID_unexpectedDCN,
	ID_expectedDCN,
	ID_DCNEnterState,
	ID_CloseParam0,
	ID_AnalogQueueEmpty,
	ID_SFFQueueSaturated,
	ID_SFFQueueNotSaturated
};


static const unsigned int RV_Magic				= 0xab37c82D;
static const unsigned int DCN_RetVal_Ignored	= 0;


const RV_Event	EV_unexpectedDCN		= { ID_unexpectedDCN,			CDS( "EV_unexpectedDCN" ) };
const RV_Event	EV_expectedDCN			= { ID_expectedDCN,				CDS( "EV_expectedDCN" ) };
const RV_Event	EV_DCNEnterState		= { ID_DCNEnterState,			CDS( "EV_DCNEnterState" ) };
const RV_Event	EV_CloseParam0			= { ID_CloseParam0,				CDS( "EV_CloseParam0" ) };
const RV_Event	EV_AnalogQueueEmpty		= { ID_AnalogQueueEmpty,		CDS( "EV_AnalogQueueEmpty" ) };
const RV_Event	EV_SFFQueueSaturated	= { ID_SFFQueueSaturated,		CDS( "EV_SFFQueueSaturated" ) };
const RV_Event	EV_SFFQueueNotSaturated	= { ID_SFFQueueNotSaturated,	CDS( "EV_SFFQueueNotSaturated" ) };

const RV_ReturnValue	RV_Receiver_default				= {	0,			CDS( "Ret_receiver_default" ) };
const RV_ReturnValue	RV_Transmission_complete		= {	0x00003490, CDS( "Ret_transmission_complete" ) };
const RV_ReturnValue	RV_Accept_sffdata				= {	0,			CDS( "Ret_accept_sffdata" ) };
const RV_ReturnValue	RV_Reject_sffdata				= {	0x00010000,	CDS( "Ret_reject_sffdata" ) };
const RV_ReturnValue	RV_Protocol_error_layer1		= {	0x00003301,	CDS( "Protocol_error_layer1" ) };
const RV_ReturnValue	RV_No_fax_device				= {	0x00003311,	CDS( "No_fax_device" ) };
const RV_ReturnValue	RV_Training_error				= {	0x00003312,	CDS( "Training_error" ) };
const RV_ReturnValue	RV_No_supported_transfer_mode	= {	0x00003313,	CDS( "No_supported_transfer_mode" ) };
const RV_ReturnValue	RV_Remote_abort					= {	0x00003314,	CDS( "Remote_abort" ) };
const RV_ReturnValue	RV_Remote_procedure_error		= {	0x00003315,	CDS( "Remote_procedure_error" ) };
const RV_ReturnValue	RV_Local_tx_data_underflow		= {	0x00003316,	CDS( "Local_tx_data_underflow" ) };
const RV_ReturnValue	RV_Local_rx_data_overflow		= {	0x00003317,	CDS( "Local_rx_data_overflow" ) };
const RV_ReturnValue	RV_Local_abort					= {	0x00003318,	CDS( "Local_abort" ) };
const RV_ReturnValue	RV_Illegal_parameter_coding		= {	0x00003319,	CDS( "Illegal_parameter_coding" ) };
const RV_ReturnValue	RV_Dummy_Ignored				= {	0xffffffff,	CDS( "Dummy_Ignored" ) };

//enum
//{
//	RET_RECEIVER_DEFAULT		= 0,
//	RET_TRANSMISSION_COMPLETE	= 0x00003490,
//	RET_ACCEPT_SFFDATA			= 0,
//	RET_REJECT_SFFDATA			= 0x00010000,
//	PROTOCOL_ERROR_LAYER1		= 0x00003301, // I use this for an error which is not describes by the other reasons
//
//	NO_FAX_DEVICE				= 0x3311,	// Connection not successful (remote station is not a G3 fax device)
//	TRAINING_ERROR				= 0x3312,	// Connection not successful (training error)
//	NO_SUPPORTED_TRANSFER_MODE	= 0x3313,	// Disconnected before transfer (remote station does not support transfer mode, such as
//											//  resolution, or fax-polling server does not send a document)
//	REMOTE_ABORT				= 0x3314,	// Disconnected during transfer (remote abort)
//	REMOTE_PROCEDURE_ERROR		= 0x3315,	// Disconnected during transfer (remote procedure error 
//											//  (e.g. unsuccessful repetition of T.30 commands)
//	LOCAL_TX_DATA_UNDERFLOW		= 0x3316,	// disconnected during transfer (local Tx data underflow)
//	LOCAL_RX_DATA_OVERFLOW		= 0x3317,	// Disconnected during transfer (local Rx data overflow)	
//	LOCAL_ABORT					= 0x3318,	// Disconnected during transfer (local abort)
//	ILLEGAL_PARAMETER_CODING	= 0x3319	// Illegal parameter coding (e.g. SFF coding error)
//};

static void			StateInit(				RV_State * s, 
											FP_RV_EvHandler EvHandler, 
											RV_pRv retVal, 
											RV_StatePool * pool,
											int bProcessData );

static void			StatePoolInit(			RV_StatePool * p );
static void			RV_Init(				RV_Statemachine * sm );
static int			Check(					const RV_Statemachine * sm );
static RV_State *	LocalDCNPending_Entry(	RV_StatePool * pool, RV_pRv rv );
static RV_State *	LocalDCNFinished_Entry( RV_StatePool * pool, RV_pRv rv );
static void			OnUnexpectedEvent(		RV_pEv ev );
static void			ExpectingOnlyCloseParam0( RV_pEv ev );


static RV_State *	EvHandler_transmitting(		RV_State * s, RV_pEv ev, RV_pRv DCNRetVal );
static RV_State *	EvHandler_receiving(		RV_State * s, RV_pEv ev, RV_pRv DCNRetVal );
static RV_State *	EvHandler_remoteAbort(		RV_State * s, RV_pEv ev, RV_pRv DCNRetVal );
static RV_State *	EvHandler_localDCNPending(	RV_State * s, RV_pEv ev, RV_pRv DCNRetVal );
static RV_State *	EvHandler_localDCNFinished( RV_State * s, RV_pEv ev, RV_pRv DCNRetVal );
static RV_State *	EvHandler_rxSuccess(		RV_State * s, RV_pEv ev, RV_pRv DCNRetVal );


void RV_InitRx(	RV_Statemachine * sm )
{
	RV_Init( sm );
	sm->state	= &sm->statePool.receiving;
}

void RV_InitTx(	RV_Statemachine * sm )
{
	RV_Init( sm );
	sm->state	= &sm->statePool.transmitting;
}


void RV_EventHandler_DCNRetVal( void * stateMachine, RV_pEv ev, RV_pRv DCNRetVal )
{
	RV_Statemachine *	sm	= (RV_Statemachine *) stateMachine;
	RV_State *			s	= NULL;

	//infomsg( "RV_EventHandler_DCNRetVal " );
	//infomsg( DCNRetVal->name );
	//infomsg( "\n" );

	if( !Check( sm ) )
	{
		return;
	}

	s	= sm->state;
	sm->state	= s->EvHandler( s, ev, DCNRetVal );
}

void RV_EventHandler( void * stateMachine, RV_pEv ev )
{
	RV_Statemachine *	sm	= (RV_Statemachine *) stateMachine;
	RV_State *			s	= NULL;

	if( !Check( sm ) )
	{
		return;
	}

	s	= sm->state;
	sm->state	= s->EvHandler( s, ev, &RV_Dummy_Ignored );
	//infomsg( "RV_EventHandler\n" );
}


unsigned int RV_GetRetVal( void * stateMachine )
{
	RV_Statemachine *		sm	= (RV_Statemachine *) stateMachine;
	RV_pRv	rv	= NULL;
	if( !Check( sm ) )
	{
		return 0;
	}

	rv	= sm->state->currRetVal;

	return rv->val;
}

const unsigned char * RV_GetRetValName( void * stateMachine )
{
	RV_Statemachine *		sm	= (RV_Statemachine *) stateMachine;
	if( !Check( sm ) )
	{
		return 0;
	}

	return sm->state->currRetVal->name;
}


int	RV_BProcessData( void * stateMachine )
{
	RV_Statemachine *	sm	= (RV_Statemachine *) stateMachine;

	if( !Check( sm ) )
	{
		return 0;
	}

	return sm->state->bProcessDataFromFritzFax;
}



static void RV_Init( RV_Statemachine * sm )
{
	memset( sm, 0, sizeof( &sm ) );
	sm->magic	= RV_Magic;
	StatePoolInit( &sm->statePool );
}



static void StateInit(	RV_State * s, 
						FP_RV_EvHandler EvHandler, 
						RV_pRv retVal, 
						RV_StatePool * pool,
						int bProcessData )
{
	s->EvHandler				= EvHandler;
	s->projectedRetVal			= &RV_Receiver_default;
	s->currRetVal				= retVal;
	s->statePool				= pool;
	s->bProcessDataFromFritzFax	= bProcessData;
}


static void StatePoolInit( RV_StatePool * p )
{
	//StateInit( &p->transmitting,		EvHandler_transmitting,		RV_RET_ACCEPT_SFFDATA,			p, 1 );	
	//StateInit( &p->receiving,			EvHandler_receiving,		RV_RET_RECEIVER_DEFAULT,		p, 0 );		
	//StateInit( &p->remoteAbort,			EvHandler_remoteAbort,		RV_REMOTE_ABORT,				p, 0 );		
	//StateInit( &p->localDCNPending,		EvHandler_localDCNPending,	RV_RET_RECEIVER_DEFAULT,		p, 0 );		
	//StateInit( &p->localDCNFinished,	EvHandler_localDCNFinished, RV_RET_TRANSMISSION_COMPLETE,	p, 0 );		
	//StateInit( &p->rxSuccess,			EvHandler_rxSuccess,		RV_RET_TRANSMISSION_COMPLETE,	p, 0 );		

	StateInit( &p->transmitting,		EvHandler_transmitting,		&RV_Accept_sffdata,			p, 1 );	
	StateInit( &p->receiving,			EvHandler_receiving,		&RV_Receiver_default,		p, 0 );		
	StateInit( &p->remoteAbort,			EvHandler_remoteAbort,		&RV_Remote_abort,			p, 0 );		
	StateInit( &p->localDCNPending,		EvHandler_localDCNPending,	&RV_Receiver_default,		p, 0 );		
	StateInit( &p->localDCNFinished,	EvHandler_localDCNFinished, &RV_Transmission_complete,	p, 0 );		
	StateInit( &p->rxSuccess,			EvHandler_rxSuccess,		&RV_Transmission_complete,	p, 0 );		
}


static RV_State * EvHandler_transmitting( RV_State * s, RV_pEv ev, RV_pRv DCNRetVal )
{
	const int		id			= ev->id;
	RV_State *		newState	= s;
	RV_StatePool *	pool		= s->statePool;

	switch( id )
	{
		case ID_SFFQueueSaturated:
			s->currRetVal	= &RV_Reject_sffdata;
			break;
		case ID_SFFQueueNotSaturated:
			s->currRetVal	= &RV_Accept_sffdata;
			break;
		case ID_CloseParam0:
		case ID_unexpectedDCN:
			newState	= &pool->remoteAbort;
			break;
		case ID_DCNEnterState:
			newState	= LocalDCNPending_Entry( pool, DCNRetVal );
			break;
		default:
			OnUnexpectedEvent( ev );
	}

	return newState;
}

static RV_State * EvHandler_receiving( RV_State * s, RV_pEv ev, RV_pRv DCNRetVal )
{
	const int				id			= ev->id;
	RV_State *				newState	= s;
	RV_StatePool *	pool		= s->statePool;

	switch( id )
	{
		case ID_CloseParam0:
		case ID_unexpectedDCN:
			newState	= &pool->remoteAbort;
			break;
		case ID_expectedDCN:
			newState	= &pool->rxSuccess;
			break;
		case ID_DCNEnterState:
			newState	= LocalDCNPending_Entry( pool, DCNRetVal );
			break;
		default:
			OnUnexpectedEvent( ev );
	}
	return newState;
}


static RV_State *	EvHandler_remoteAbort( RV_State * s, RV_pEv ev, RV_pRv DCNRetVal )
{
	ExpectingOnlyCloseParam0( ev );
	return s;
}


static RV_State *	EvHandler_localDCNPending( RV_State * s, RV_pEv ev, RV_pRv DCNRetVal )
{
	const int		id			= ev->id;
	RV_State *		newState	= s;
	RV_StatePool *	pool		= s->statePool;

	switch( id )
	{
		case ID_CloseParam0:
			newState	= &pool->remoteAbort;
			break;
		case ID_AnalogQueueEmpty:
			newState	= LocalDCNFinished_Entry( pool, s->projectedRetVal );
			break;
		case ID_SFFQueueSaturated:
		case ID_SFFQueueNotSaturated:
			break;
		default:
			OnUnexpectedEvent( ev );
	}
	return newState;
}


static RV_State *	EvHandler_localDCNFinished( RV_State * s, RV_pEv ev, RV_pRv DCNRetVal )
{
	ExpectingOnlyCloseParam0( ev );
	return s;
}


static RV_State *	EvHandler_rxSuccess(		RV_State * s, RV_pEv ev, RV_pRv DCNRetVal )
{
	ExpectingOnlyCloseParam0( ev );
	return s;
}


static RV_State * LocalDCNPending_Entry( RV_StatePool * pool, RV_pRv DCNRetVal )
{
	RV_State * s		= &pool->localDCNPending;
	s->currRetVal		= &RV_Reject_sffdata;
	s->projectedRetVal	= DCNRetVal;

	return s;
}

static RV_State * LocalDCNFinished_Entry( RV_StatePool * pool, RV_pRv rv )
{
	RV_State * s		= &pool->localDCNFinished;

	//infomsg( "LocalDCNFinished_Entry currRetVal 0x%08x projectedRetVal 0x%08x\n", s->currRetVal, s->projectedRetVal );

	s->currRetVal		= rv;

	return s;
}


static int Check( const RV_Statemachine * sm )
{
	if(sm && (sm->magic == RV_Magic ))
	{
		return 1;
	}
	else
	{
		infomsg( "Retval Check failed\n" );
		return 0;
	}
}



static void OnUnexpectedEvent( RV_pEv ev )
{
	infomsg( "OnUnexpectedEvent() " );
	infomsg( ev->name );
	infomsg( "\n" );
}

static void ExpectingOnlyCloseParam0( RV_pEv ev )
{
	const int id = ev->id;

	switch( id )
	{
		case ID_CloseParam0:
			break;
		default:
			OnUnexpectedEvent( ev );
	}
}

