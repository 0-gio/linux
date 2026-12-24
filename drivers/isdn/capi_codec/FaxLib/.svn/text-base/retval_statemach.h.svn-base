#ifndef RETVAL_STATEMACH_INCLUDED
#define RETVAL_STATEMACH_INCLUDED





typedef struct RV_Event_
{
	const int				id;
	const unsigned char *	name;
}RV_Event;

typedef const RV_Event * RV_pEv;

typedef struct RV_ReturnValue_
{
	const unsigned int		val;
	const unsigned char *	name;
}RV_ReturnValue;

typedef const RV_ReturnValue * RV_pRv;

extern const RV_Event	EV_unexpectedDCN;		
extern const RV_Event	EV_expectedDCN;			
extern const RV_Event	EV_DCNEnterState;		
extern const RV_Event	EV_CloseParam0;			
extern const RV_Event	EV_AnalogQueueEmpty;
extern const RV_Event	EV_SFFQueueSaturated;	
extern const RV_Event	EV_SFFQueueNotSaturated;

extern const RV_ReturnValue	RV_Receiver_default;
extern const RV_ReturnValue	RV_Transmission_complete;
extern const RV_ReturnValue	RV_Accept_sffdata;
extern const RV_ReturnValue	RV_Reject_sffdata;
extern const RV_ReturnValue	RV_Protocol_error_layer1;
extern const RV_ReturnValue	RV_No_fax_device;
extern const RV_ReturnValue	RV_Training_error;
extern const RV_ReturnValue	RV_No_supported_transfer_mode;
extern const RV_ReturnValue	RV_Remote_abort;
extern const RV_ReturnValue	RV_Remote_procedure_error;
extern const RV_ReturnValue	RV_Local_tx_data_underflow;
extern const RV_ReturnValue	RV_Local_rx_data_overflow;
extern const RV_ReturnValue	RV_Local_abort;
extern const RV_ReturnValue	RV_Illegal_parameter_coding;
extern const RV_ReturnValue	RV_Dummy_Ignored;



struct RV_State_;
struct RV_StatePool;
struct RV_ReturnValue_;

typedef struct RV_State_ *	( * FP_RV_EvHandler )( struct RV_State_ *, RV_pEv, RV_pRv DCNRetVal );

typedef unsigned int		( * FP_RV_GetRetVal )( struct RV_State_ * );

typedef struct RV_State_
{
	FP_RV_EvHandler					EvHandler;
	const struct RV_ReturnValue_ *	projectedRetVal;
	const struct RV_ReturnValue_ *	currRetVal;
	int								bProcessDataFromFritzFax;
	struct RV_StatePool_ *			statePool;
}RV_State;


typedef struct RV_StatePool_
{
	RV_State	transmitting;
	RV_State	receiving;
	RV_State	remoteAbort;
	RV_State	localDCNPending;
	RV_State	localDCNFinished;
	RV_State	rxSuccess;
}RV_StatePool;

typedef struct RV_Statemachine_
{
	unsigned int			magic;
	RV_StatePool			statePool;
	RV_State *				state;
}RV_Statemachine;






void 					RV_InitRx(					RV_Statemachine * sm );
void 					RV_InitTx(					RV_Statemachine * sm );
void 					RV_EventHandler_DCNRetVal(	void * stateMachine, RV_pEv ev, RV_pRv DCNRetVal );
void					RV_EventHandler(			void * stateMachine, RV_pEv ev );
unsigned int			RV_GetRetVal(				void * stateMachine );
const unsigned char *	RV_GetRetValName(			void * stateMachine );
int						RV_BProcessData(			void * stateMachine );


#endif // RETVAL_STATEMACH_INCLUDED 
