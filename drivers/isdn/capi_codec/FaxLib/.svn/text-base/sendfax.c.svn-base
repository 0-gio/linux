/*=====================================================================*\
	Fax Sender


\*=====================================================================*/
#include "T30Modem.h"

/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/

static void		CNG_LeaveState(							T3x *tp );
static void		CNG_InState(							T3x *tp, int type );
static void 	CNG_SinglePulse(						T3x *tp );
static void		CNG_ReadHDLC(							T3x *tp );
static void		CNG_HandleResponse(						T3x *tp );
static int		CNG_IsReceivingData(					const SCNG_Protection * p );
static void		TRN_EnterState(							T3x *tp );
static void		TRN_InState(							T3x *tp, int type );
static void		TRN_LeaveState(							T3x *tp );
static void		TRN_HandleResponse(						T3x *tp );

static int		FallBack( 	T3x *tp );
static int		TRN_Retry_DisconnectIfIs3rdTry(			T3x *tp );
static void 	TMT_InState(							T3x *tp, int type );
static void 	TMT_LeaveState(							T3x *tp );
static void		TMT_Start(								T3x *tp );
static void 	EOP_MPS_EnterState(						T3x *tp );
static void 	EOP_MPS_InState(						T3x *tp, int type );
static int		EOP_MPS_Retry_DisconnectIfIs3rdTry(		T3x *tp );
static void		EOP_Send(								T3x *tp );
static void 	EOP_LeaveState(							T3x *tp );
static void 	EOP_HandleResponse(						T3x *tp );
static void		EOP_DraussenMessage(					void );
static void 	MPS_HandleResponse(						T3x *tp );
static void 	MPS_LeaveState(							T3x *tp );
static void		MPS_Send(								T3x *tp );
static void		MPS_DraussenMessage(					void );
static void 	PPS_EnterState(							T3x *tp );
#if 0
static void 	PPS_EnterState_Retransmission(			T3x *tp );
#endif
static void 	PPS_InState(							T3x *tp, int type );
static void		PPS_LeaveState_CTC(						T3x *tp );
static void		PPS_LeaveState_RNR(						T3x *tp );
static void		PPS_LeaveState_Retransmit(				T3x *tp );
static void		PPS_LeaveState_NextPartialPage(			T3x *tp );
static void		PPS_LeaveState_General(					T3x *tp );
static int		PPS_Retry_DisconnectIfIs3rdTry(			T3x *tp );
static void 	PPS_HandleResponse(						T3x *tp );
static void		PPS_HandleMCF(							T3x *tp );
static void		PPS_HandlePPR(							T3x *tp );
static void 	RR_DraussenMessage(						void );
static void 	RNR_EnterState(							T3x *tp );
static void 	RNR_InState(							T3x *tp, int type );
static void 	RNR_HandleResponse(						T3x *tp );
static void		RNR_LeaveState_General(					T3x *tp );
static void 	RNR_LeaveState_NextPartialPage(			T3x *tp );
static void 	RNR_LeaveState_60sTimeout(				T3x *tp );
static void 	RNR_LeaveState_TransmissionFinished(	T3x *tp );
static void 	CTC_EnterState(							T3x *tp );
static void 	CTC_InState(							T3x *tp, int type );
static void 	CTC_HandleResponse(						T3x *tp );
static void		CTC_LeaveState_General(					T3x *tp );
static void		CTC_LeaveState_Retransmission(			T3x *tp );
static void		CTC_LeaveState_EOR(						T3x *tp );
static int		CTC_Retry_DisconnectIfIs3rdTry(			T3x *tp );
static int		CTC_FallBack(							T3x *tp );
static void		CTC_DraussenMessage(					void );
#if ACTIVATE_MESSAGES
static void		PrintTxBlockInfo(						T3x *tp );
#endif
static void 	EOR_EnterState(							T3x *tp );
static void 	EOR_InState(							T3x *tp, int type );
static int		EOR_Retry_DisconnectIfIs3rdTry(			T3x *tp );
static void 	EOR_LeaveState_General(					T3x *tp );
static void 	EOR_LeaveState_UnsuccessfulTransmission(	T3x *tp );
static void 	EOR_LeaveState_NextPartialPage(			T3x *tp );
static void 	EOR_LeaveState_RNR(						T3x *tp );
static void		EOR_HandleResponse(						T3x *tp );


static int		DIS_DTC_Read(							T3x *tp );
static int		DCS_CalcParmsFromDIS_DTC(				T3x *tp );
static void		CSI_Read(								T3x *tp );
static void		NSF_Read(								T3x *tp );
static void		Send_TSI_DCS(							T3x *tp );
#if 0
static void		Send_DCS(								T3x *tp );
#endif
static void		TRN_Start(								T3x *tp );
static void		ResetAllTimers(							T3x *tp );
static void 	SetMinBitsPerLine_at9600(				T3x *tp );
static int	 	SetMinBitsPerLine_atCurrentRate(		T3x *tp );
static void		RegisterReceivedRTN(					T3x *tp );

static void 	DCN_InState(							T3x *tp, int type );
#if MESSAGES_CALL
static void		SetPrint(				const T3xState * s, const char * callerName );
static void		CallPrint(				const T3xState * s, const char * callerName );
static void		CallByTimerPrint(		const T3xState * s, int type );
#endif

enum
{
	CNG_PERIOD_IN_MS						= 3500,				// CNG on: 0.5 s, CNG off: 3 s
	CNG_TOTAL_TIME_IN_MS					= 30000,			// time until disconnect
	PAUSE_BETWEEN_300BAUD_HIGHSPEED_MS		= 90,				// 75 ms are specified, but this is too short for the Telegra
																//  The Telegra does not understand the HDLC packet when
																//  receiving V.29
	CNG_TIMER_PULSES_RETVAL					= TIMER3,			// timer used for 3.5 s period
	CNG_TIMER_30_SEC_RETVAL					= TIMER2,			// timer used for 30 s period until disconnect
	CNG_TIMER_75_MS_RETVAL					= TIMER3,			// timer used for 75 ms period before start of training
	//TIMER_3000_MS_WAITING_FOR_RESPONSE_TIME		= 3000,		// 
	//TIMER_3000_MS_WAITING_FOR_RESPONSE_RETVAL	= TIMER1,			// timer used for 75 ms period before start of training
	TMT_TIMER_75_MS_BEFORE_TXFAX_RETVAL		= TIMER1,
	TMT_TIMER_75_MS_AFTER_TXFAX_RETVAL		= TIMER2,

	RNR_TIMER_3000_MS_WAITING_FOR_RESPONSE_TIME		= 3000,			// 

	TIMER_60_S_TOTAL_RNR_TIME				= 60000,		// 
	TIMER_60_S_TOTAL_RNR_RETVAL				= TIMER2,			// timer used for 60 s period during RNR-RR exchanges

	SFF_MAXLINES							= 2500
};


static const T3xState	ST_CNG_InState		= { CNG_InState,		CDS( "CNG_InState" ) };
static const T3xState	ST_TRN_InState		= { TRN_InState,		CDS( "TRN_InState" ) };
static const T3xState	ST_TMT_InState		= { TMT_InState,		CDS( "TMT_InState" ) };
static const T3xState	ST_EOP_MPS_InState	= { EOP_MPS_InState,	CDS( "EOP_MPS_InState" ) };
static const T3xState	ST_PPS_InState		= { PPS_InState,		CDS( "PPS_InState" ) };
static const T3xState	ST_RNR_InState		= { RNR_InState,		CDS( "RNR_InState" ) };
static const T3xState	ST_CTC_InState		= { CTC_InState,		CDS( "CTC_InState" ) };
static const T3xState	ST_EOR_InState		= { EOR_InState,		CDS( "EOR_InState" ) };
static const T3xState	ST_DCN_InState		= { DCN_InState,		CDS( "DCN_InState" ) };



void CNG_EnterState( T3x *tp )
{
	STimers *				ts	= &tp->timers;
	// for 30 s timeout, waiting for DIS
	ts->cng30s	= TIM_Attribute( ts, CNG_TIMER_30_SEC_RETVAL, CNG_TOTAL_TIME_IN_MS );
	TIM_Set( ts->cng30s );
	ts->cngPulse	= TIM_Attribute( ts, CNG_TIMER_PULSES_RETVAL, CNG_PERIOD_IN_MS );
	// start receiving for detecting DIS
	RxHDLC_On( tp, CDS( "CNG_EnterState" ) );

	SetAndCall( tp, &ST_CNG_InState, SM_POINT_T, CDS( "CNG_EnterState" ) );
}


static void CNG_InState( T3x *tp, int type )
{
	switch( type )
	{
		case SM_POINT_T:
		case CNG_TIMER_PULSES_RETVAL:
			if( !CNG_IsReceivingData( &tp->cngProt ) )
			{
				CNG_SinglePulse( tp );
			}
			break;
	
		case CNG_TIMER_30_SEC_RETVAL:
			DCN_EnterState( tp, &RV_No_fax_device );// Connection not successful (remote station is not a G3 fax device)
			break;

		case T30_HDLCDATA_FCS_OK:
			CNG_ReadHDLC( tp );
			CNG_HandleResponse( tp );
			break;

		case T30_HDLCDATA_FCS_ERROR:
			infomsg( "CNG_InState(): FCS error, continue CNG pulsing\n" );
			break;

		default:
			OnUnexpectedType( tp, "CNG_InState", type );
			break;
	}
}


static void CNG_LeaveState( T3x *tp )
{
	STimers *				ts	= &tp->timers;

	TIM_Release( ts->cng30s );
	TIM_Release( ts->cngPulse);
	TRN_EnterState( tp );
}


static void TRN_EnterState( T3x *tp )
{
	STimers *				ts	= &tp->timers;
	SM_Tries_Reset( tp );
	ts->trnWait	= TIM_Attribute_3s_WaitingForResponse( ts );
	ts->trn75ms	= TIM_Attribute( ts, CNG_TIMER_75_MS_RETVAL, PAUSE_BETWEEN_300BAUD_HIGHSPEED_MS ); 

	SetAndCall( tp, &ST_TRN_InState, SM_POINT_D, CDS( "TRN_EnterState" ) );
}



static void TRN_InState( T3x *tp, int type )
{
	STimers *	ts	= &tp->timers;
	//infomsg( "TRN_InState()\n" );
	switch( type )
	{
		case T30_HDLCDATA_FCS_ERROR:
		case SM_POINT_D:
			if( !ts->trnWait )
			{
				infomsg( "!ts->trnWait\n" ); 
				break;
			}
			TIM_Reset( ts->trnWait );
			Send_TSI_DCS( tp );
			break;
	
		case TX_HDLC_SIGEND:			// DSC is sent
			TIM_Set( ts->trn75ms );
			//msgNoArg( "TSI, DCS draussen" );
			break;

		case T30_TXRETRAIN:
		case CNG_TIMER_75_MS_RETVAL:	// 75 ms after sending DCS elapsed
			TRN_Start( tp );
			break;

		case T30_TXTRAIN_END:			// training is sent
			TIM_Set( ts->trnWait );
			break;

		case T30_HDLCDATA_FCS_OK:
			TIM_Reset( ts->trnWait );
			TRN_HandleResponse( tp );
			break;

		case TIMER_3000_MS_WAITING_FOR_RESPONSE_RETVAL:		// no response in 3000 ms
			msgNoArg( "TRN_InState(): TIMER_3000_MS_WAITING_FOR_RESPONSE_RETVAL" );
			SM_Tries_Inc( tp );
			TRN_Retry_DisconnectIfIs3rdTry( tp );
			break;
		
		default:
			OnUnexpectedType( tp, "TRN_InState", type );
			break;
	}
}


static void TRN_Start( T3x *tp )
{
	SModemFactory * mf	= tp->pModemFactory;

	//msgNoArg( "TRN_Start()" );	

	tp->TRAIN_TCF	= 1; 
	tp->TRAIN_PHASE	= 0;
	assert( mf->GetCurrent( mf ) );
	assert( mf->GetCurrent( mf )->TrainFct );

	txFUNC_Set( tp, mf->GetCurrent( mf )->TrainFct, CDS( "TrainFct, TRN_Start" ) );
}


static void TRN_HandleResponse( T3x *tp )
{
	const unsigned char fcf	= GetFacsimileControlField( tp );		// facsimile control field of HDLC structure

	switch( fcf )
	{
		case NSF:
			infomsg( "TRN_HandleResponse() no error case NSF \n" );
			NSF_Read( tp );	
			break;
		case CSI:
			infomsg( "TRN_HandleResponse() no error case CSI \n" );
			CSI_Read( tp );	
			break;
		case DIS:
		case DTC:
			{
				int	bLocCapsSufficient	= DIS_DTC_Read( tp );
				SM_Tries_Inc( tp );
				if( bLocCapsSufficient )
				{
					TRN_Retry_DisconnectIfIs3rdTry( tp );
				}
			}
			break;

		case FTT:
		case FTT0:
			if( FallBack( tp ) )
			{
				SetAndCall( tp, &ST_TRN_InState, SM_POINT_D, CDS( "SM_POINT_D, TRN_HandleResponse, FTT" ) );
			}
			break;

		case CFR:
		case CFR0:
			//msgNoArg( "calling TRN_LeaveState(), TRN_HandleResponse(), CFR" );
			TRN_LeaveState( tp );			
			break;

		case DCN:
		case DCN0:
			OnReceivingDCN( tp );
		default:
			infomsg( "TRN_HandleResponse(): invalid control field 0x%02x\n", fcf );
			SM_Tries_Inc( tp );
			TRN_Retry_DisconnectIfIs3rdTry( tp );
			break;
	}
}


static void TRN_LeaveState( T3x *tp )
{
	STimers *	ts	= &tp->timers;
	TIM_Release( ts->trnWait );
	TIM_Release( ts->trn75ms );

	SM_NTF_Notify( tp, NTF_ID_TRN_LeaveState );

#if TEST_SEND_UNEXPECTED_DCS_AFTER_TRAINING
	{
		static int cnt	= 0;
		cnt++;
		if( cnt == 1 )
		{
			infomsg( "TRN_LeaveState() no error TEST_SEND_UNEXPECTED_DCS_AFTER_TRAINING\n" );
			TRN_EnterState( tp );
			return;
		}
	}
#endif

	TMT_EnterState( tp );
}


static int FallBack( T3x *tp )
{
	SModemFactory *	mf	= tp->pModemFactory; 
#if ACTIVATE_MESSAGES
	int				old	= mf->pCurr->rate;
#endif
#if TEST_EOR
#warning FallBack
	return 0;
#endif

	if( mf->FallBack( mf ) )
	{
		assert( mf->pCurr );
		tp->pDCSParms->speed = mf->pCurr->DCSBits;

		SetMinBitsPerLine_atCurrentRate( tp );

#if ACTIVATE_MESSAGES
		infomsg( "fallback from %d to %d\n", old, mf->pCurr->rate );
#endif
		return 1;
	}
	else
	{
		return 0;
	}
}

static int TRN_Retry_DisconnectIfIs3rdTry( T3x *tp )
{
	int bIsNot3rdTry	= SM_Tries_DisconnectIfIsThird( tp, &RV_Training_error );
	if( bIsNot3rdTry )
	{
		SetAndCall( tp, &ST_TRN_InState, SM_POINT_D, CDS( "TRN_Retry_DisconnectIfIs3rdTry" ) );
		return 1;
	}
	else
	{
		return 0;
	}
}

void TMT_EnterState( T3x *tp )
{
	STimers *	ts	= &tp->timers;
	ts->tmt75msBeforeTxFax	= TIM_Attribute( ts, TMT_TIMER_75_MS_BEFORE_TXFAX_RETVAL, PAUSE_BETWEEN_300BAUD_HIGHSPEED_MS ); 
	ts->tmt75msAfterTxFax	= TIM_Attribute( ts, TMT_TIMER_75_MS_AFTER_TXFAX_RETVAL,  PAUSE_BETWEEN_300BAUD_HIGHSPEED_MS ); 
	SetAndCall( tp, &ST_TMT_InState, SM_TMT_WAIT_BEFORE_TRN, CDS( "TMT_EnterState" ) );
}

static void TMT_InState( T3x *tp, int type )
{
	STimers *	ts	= &tp->timers;
	switch( type )
	{
		case SM_TMT_WAIT_BEFORE_TRN: 
			TIM_Set( ts->tmt75msBeforeTxFax );
			break;

		case TMT_TIMER_75_MS_BEFORE_TXFAX_RETVAL:	// 75 ms after receiving 
			TMT_Start( tp );
			break;

		case T30_TXPAGE_END:			// return from high speed transmission after completing a page or partial page
			TIM_Set( ts->tmt75msAfterTxFax );
			break; 
			
		case TMT_TIMER_75_MS_AFTER_TXFAX_RETVAL:	// 75 ms after receiving 
			TMT_LeaveState( tp );
			break;

		default:
			OnUnexpectedType( tp, "TMT_InState", type );
			break;
	}
}


static void TMT_Start( T3x *tp )		// transmit
{
	SModemFactory * mf	= tp->pModemFactory;

	tp->TRAIN_TCF	= 0;		// short training without TCF
	tp->TRAIN_PHASE	= 0;

	if( !mf )
	{
		infomsg( "TMT_Start() error !mf\n" );
		return;
	}

	if( !mf->GetCurrent( mf ) )
	{
		infomsg( "TMT_Start() error !mf->GetCurrent( mf )\n" );
		DCN_EnterState( tp, &RV_No_supported_transfer_mode );
		return;
	}	

	if( !mf->GetCurrent( mf )->TrainFct )
	{
		infomsg( "TMT_Start() error !mf->GetCurrent( mf )->TrainFct\n" );
		DCN_EnterState( tp, &RV_No_supported_transfer_mode );
		return;
	}	

	txFUNC_Set( tp, mf->GetCurrent( mf )->TrainFct, CDS( "TrainFct, TMT_Start" ) );
}


static void TMT_LeaveState( T3x *tp )
{
	STimers *	ts	= &tp->timers;
	TIM_Release( ts->tmt75msBeforeTxFax );
	TIM_Release( ts->tmt75msAfterTxFax );

	if( tp->actualCaps.ECM )
	{
		//infomsg( "TMT_LeaveState(): PPS_EnterState  \n" );
		PPS_EnterState( tp );

	}
	else
	{
		//infomsg( "TMT_LeaveState(): EOP_MPS_EnterState  \n" );
		EOP_MPS_EnterState( tp );
	}
}



static void EOP_MPS_EnterState( T3x *tp )
{
	STxFctPointers *	fp	= tp->pTxFctPointers;
	STimers *			ts	= &tp->timers;
	

	ts->eopMpsWait	= TIM_Attribute_3s_WaitingForResponse( ts );

	SM_Tries_Reset( tp );

	if( tp->pStateMachine->stateVars.bLastPage )
	{
		////msgNoArg( "EOP_MPS_EnterState(): preparing EOP\n" );
		fp->EOPorMPS_Send				= EOP_Send;
		fp->EOPorMPS_HandleResponse		= EOP_HandleResponse;
		fp->EOPorMPS_DraussenMessage	= EOP_DraussenMessage;
	}
	else
	{
		//msgNoArg( "EOP_MPS_EnterState(): preparing MPS\n" );
		fp->EOPorMPS_Send				= MPS_Send;
		fp->EOPorMPS_HandleResponse		= MPS_HandleResponse;
		fp->EOPorMPS_DraussenMessage	= MPS_DraussenMessage;
	}
	SM_InitStateVars( &tp->pStateMachine->stateVars );

	SetAndCall( tp, &ST_EOP_MPS_InState, SM_EOP_SEND, CDS( "EOP_MPS_EnterState" ) );
}

static void EOP_MPS_InState( T3x *tp, int type )
{
	STxFctPointers *	fp	= tp->pTxFctPointers;
	STimers *			ts	= &tp->timers;

	//infomsg( "EOP_MPS_InState()\n" );
	switch( type )
	{
		case SM_EOP_SEND: 
			TIM_Reset( ts->eopMpsWait );
			fp->EOPorMPS_Send( tp );
			break;

		case TX_HDLC_SIGEND:			// EOP is sent
			TIM_Set( ts->eopMpsWait );
			fp->EOPorMPS_DraussenMessage();
			break;

		case T30_HDLCDATA_FCS_ERROR:
			infomsg( "EOP_MPS_InState() FCS error \n" );
			TIM_Reset( ts->eopMpsWait );
			EOP_MPS_Retry_DisconnectIfIs3rdTry( tp );
			break;
	
		case T30_HDLCDATA_FCS_OK:
			TIM_Reset( ts->eopMpsWait );
			fp->EOPorMPS_HandleResponse( tp );
			break;

		case TIMER_3000_MS_WAITING_FOR_RESPONSE_RETVAL:		// no response in 3000 ms
			msgNoArg( "EOP_MPS_InState(): TIMER_3000_MS_WAITING_FOR_RESPONSE_RETVAL" );
			SM_Tries_Inc( tp );
			EOP_MPS_Retry_DisconnectIfIs3rdTry( tp );
			break;
	}
}



static void EOP_LeaveState( T3x *tp )
{
	STimers *	ts	= &tp->timers;
	TIM_Release( ts->eopMpsWait );
	if( tp->numReceivedRTNorRTP )
	{
		DCN_EnterState( tp, &RV_Illegal_parameter_coding );
	}
	else
	{
		DisconnectAfterCompleteTransmission( tp );
	}
}

static void EOP_HandleResponse( T3x *tp )
{

	const unsigned char fcf	= GetFacsimileControlField( tp );		// facsimile control field of HDLC structure

	//infomsg( "EOP_HandleResponse()\n" );

	switch( fcf )
	{
		case PIN:
		case PIP:
			{
				msgNoArg( "EOP_HandleResponse(): error PIN or PIP" );
				DCN_EnterState_Unspecified( tp );
			}
			break;

		case MCF:		// incorrect case
		case MCF0:
				//infomsg( "EOP_HandleResponse(): MCF0\n" );
			{
#if TEST_SIMULATE_LOST_MCF_PPR
#warning TEST_SIMULATE_LOST_MCF_PPR
				static int cnt	= -1;
				cnt++;
				if( cnt == 3 )
				{
					cnt = 0;
				}

				infomsg( "EOP_HandleResponse no error cnt %d !( cnt&1 ) %d\n", cnt, !( cnt&1 ) );

				//if( ( cnt&1 ) )
				if( cnt < 2 )
				{
					infomsg( "EOP_HandleResponse no error: ignored response\n" );
					SM_Tries_Inc( tp );
					//TIM_Reset( ts->eopMpsWait );
					EOP_MPS_Retry_DisconnectIfIs3rdTry( tp );
				}
				else
#endif
				{
					EOP_LeaveState( tp );
				}
			}
			break;
		case RTP:
		case RTP0:
			{
				infomsg( "EOP_HandleResponse(): RTP, no retrain because the last page has been sent.\n" );
				EOP_LeaveState( tp );
			}
			break;
		case RTN:
		case RTN0:
			{
				infomsg( "EOP_HandleResponse(): RTN, no retrain because the last page has been sent.\n" );
				RegisterReceivedRTN( tp );
				EOP_LeaveState( tp );
			}
			break;

		case DCN:
		case DCN0:
			OnReceivingDCN( tp );
		case CRP:
		case CRP0:
			SetAndCall( tp, &ST_EOP_MPS_InState, SM_EOP_SEND, CDS( "EOP_HandleResponse, CRP" ) );
			break;
		default:
			infomsg( "EOP_HandleResponse(): invalid control field 0x%02x\n", fcf );
			SM_Tries_Inc( tp );
			EOP_MPS_Retry_DisconnectIfIs3rdTry( tp );
			break;
	}
}

static int EOP_MPS_Retry_DisconnectIfIs3rdTry( T3x *tp )
{
	int bIsNot3rdTry	= SM_Tries_DisconnectIfIsThird( tp, &RV_Remote_procedure_error );
	if( bIsNot3rdTry )
	{
		SetAndCall( tp, &ST_EOP_MPS_InState, SM_EOP_SEND, CDS( "EOP_MPS_Retry_DisconnectIfIs3rdTry" ) );
		return 1;
	}
	else
	{
		return 0;
	}
}




static void PPS_LeaveState_CTC( T3x *tp )
{
	PPS_LeaveState_General( tp );

	CTC_EnterState( tp );
}


static void EOP_DraussenMessage()
{
	msgNoArg( "EOP draussen" );
}


static void EOP_Send( T3x *tp )		
{
	SendOneHDLCCmd( txHDLC_EOP, tp );
}



static void MPS_LeaveState( T3x *tp )
{
	STimers *	ts	= &tp->timers;
	TIM_Release( ts->eopMpsWait );
	TMT_EnterState( tp );
}

static void MPS_HandleResponse( T3x *tp )
{

	const unsigned char fcf	= GetFacsimileControlField( tp );		// facsimile control field of HDLC structure
	STimers *			ts	= &tp->timers;

	//infomsg( "MPS_HandleResponse()\n" );
	switch( fcf )
	{
		case PIN:
		case PIP:
			{
				infomsg( "MPS_HandleResponse(): error PIN or PIP\n" );
				DCN_EnterState_Unspecified( tp );
			}
			break;

		case MCF:		// incorrect case
		case MCF0:
			{
#if TEST_SIMULATE_LOST_MCF_PPR
#warning TEST_SIMULATE_LOST_MCF_PPR
				static int cnt	= -1;
				cnt++;
				if( cnt == 3 )
				{
					cnt = 0;
				}
				infomsg( "MPS_HandleResponse no error cnt %d !( cnt&1 ) %d\n", cnt, !( cnt&1 ) );
				//if( ( cnt&1 ) )
				if( cnt < 2 )
				{
					infomsg( "MPS_HandleResponse no error: ignored response\n" );
					SM_Tries_Inc( tp );
					EOP_MPS_Retry_DisconnectIfIs3rdTry( tp );
				}
				else
#endif
				{
					//infomsg( "MPS_HandleResponse(): MCF0\n" );
					MPS_LeaveState( tp );
				}
			}
			break;
		case RTP:
		case RTP0:
		case RTN:
		case RTN0:
			{
				infomsg( "EOP_HandleResponse(): RTN or RTP, retrain\n" );
				RegisterReceivedRTN( tp );
				TIM_Release( ts->eopMpsWait );
				TRN_EnterState( tp );
			}
			break;

		case DCN:
		case DCN0:
			OnReceivingDCN( tp );
		default:
			infomsg( "MPS_HandleResponse(): invalid control field 0x%02x\n", fcf );
			SM_Tries_Inc( tp );
			EOP_MPS_Retry_DisconnectIfIs3rdTry( tp );
			break;
	}
}


static void MPS_Send( T3x *tp )		
{
	SendOneHDLCCmd( txHDLC_MPS, tp );
	
	//msgNoArg( "MPS_Send()" );
}

static void MPS_DraussenMessage()
{
	//infomsg( "MPS draussen\n" );
	msgNoArg( "MPS draussen" );
}

static int RNR_Retry_DisconnectIfIs3rdTry( T3x *tp )
{
	int bIsNot3rdTry	= SM_Tries_DisconnectIfIsThird( tp, &RV_Remote_procedure_error );
	if( bIsNot3rdTry )
	{
		SetAndCall( tp, &ST_RNR_InState, SM_RR_SEND, CDS( "RNR_Retry_DisconnectIfIs3rdTry" ) );
		return 1;
	}
	else
	{
		return 0;
	}
}


static void RR_DraussenMessage()
{
	msgNoArg( "RR draussen" );
}

static void RNR_EnterState( T3x *tp )
{
	STimers *				ts	= &tp->timers;
/*--- 	const SSM_StateVars *	v	= &tp->pStateMachine->stateVars; ---*/

	ts->rnr60s	= TIM_Attribute( ts, TIMER_60_S_TOTAL_RNR_RETVAL, TIMER_60_S_TOTAL_RNR_TIME );
	ts->rnrWait	= TIM_Attribute_3s_WaitingForResponse( ts );
	
	if( !ts->rnrWait )
	{
		infomsg( "RNR_EnterState error null pointer\n" );
		return;
	}
	
	TIM_Set( ts->rnr60s );
	SM_Tries_Reset( tp );

	SetAndCall( tp, &ST_RNR_InState, SM_RR_SEND, CDS( "RNR_EnterState" ) );
}


static void RNR_LeaveState_NextPartialPage( T3x *tp )
{
	RNR_LeaveState_General( tp );
	SM_NTF_Notify( tp, NTF_ID_ECM_ParseNextPartialPage );

	TMT_EnterState( tp );
}


static void RNR_LeaveState_TransmissionFinished( T3x *tp )
{
	RNR_LeaveState_General( tp );

	SM_NTF_Notify( tp, NTF_ID_ECM_AllDataSuccessfullyTransmitted );

	DisconnectAfterCompleteTransmission( tp );
}


static void RNR_InState( T3x *tp, int type )
{
	STimers *				ts	= &tp->timers;

	//infomsg( "RNR_InState()\n" );
	switch( type )
	{
		case SM_RR_SEND:
			//infomsg( "RNR_InState() txHDLC_RR\n" );
			TIM_Reset( ts->rnrWait );
			SendOneHDLCCmd(	txHDLC_RR, tp );
		break;

		case TX_HDLC_SIGEND:			// PPS is sent
			TIM_Set( ts->rnrWait );
			RR_DraussenMessage();
			break;

		case T30_HDLCDATA_FCS_ERROR:
			infomsg( "RNR_InState() FCS error \n" );
			TIM_Reset( ts->rnrWait );
			SM_Tries_Inc( tp );
			RNR_Retry_DisconnectIfIs3rdTry( tp );
			break;
	
		case T30_HDLCDATA_FCS_OK:
			TIM_Reset( ts->rnrWait );
			RNR_HandleResponse( tp );
			break;

		case TIMER_3000_MS_WAITING_FOR_RESPONSE_RETVAL:		// no response in 3000 ms
			msgNoArg( "RNR_InState(): TIMER_3000_MS_WAITING_FOR_RESPONSE_RETVAL" );
			SM_Tries_Inc( tp );
			RNR_Retry_DisconnectIfIs3rdTry( tp );
			break;

		case TIMER_60_S_TOTAL_RNR_RETVAL:		// no response in 60 s
			msgNoArg( "RNR_InState(): TIMER_60_S_TOTAL_RNR_RETVAL" );
			RNR_LeaveState_60sTimeout( tp );
			break;

		default:
			OnUnexpectedType( tp, "RNR_InState", type );
	}
}


static void RNR_HandleResponse( T3x * tp )
{
	const unsigned char fcf	= GetFacsimileControlField( tp );		// facsimile control field of HDLC structure
	void *				pps = tp->pPpsStateMachine;

	//infomsg( "RNR_HandleResponse()\n" );

	switch( fcf )
	{
		case RNR:
		case RNR0:
			{
					SetAndCall( tp, &ST_RNR_InState, SM_RR_SEND, CDS( "RNR_EnterState" ) );
			}
			break;
		case MCF:		// incorrect case
		case MCF0:
		case ERR:		// incorrect case
		case ERR0:		// if coming from state EOR
			{
				//msgNoArg( "RNR_HandleResponse(): MCF0" );
				if( PPS_SM_BTransmissionFinished( pps ) )
				{
					RNR_LeaveState_TransmissionFinished( tp );
				}
				else
				{
					RNR_LeaveState_NextPartialPage( tp );
				}
			}
			break;
		case PIN:
		case PIP:
			{
				msgNoArg( "RNR_HandleResponse(): error PIN or PIP" );
				DCN_EnterState_Unspecified( tp );
			}
			break;
		case DCN:
		case DCN0:
			OnReceivingDCN( tp );
		default:
			infomsg( "RNR_HandleResponse(): invalid control field 0x%02x\n", fcf );
			SM_Tries_Inc( tp );
			RNR_Retry_DisconnectIfIs3rdTry( tp );
			break;
	}

}

static void RNR_LeaveState_General( T3x *tp )
{
	STimers *	ts	= &tp->timers;
	TIM_Release( ts->rnrWait );	
	TIM_Release( ts->rnr60s );	
}

static void RNR_LeaveState_60sTimeout( T3x *tp )
{
	RNR_LeaveState_General( tp );
	DCN_EnterState( tp, &RV_Remote_procedure_error );
}


#if 0
static void PPS_EnterState_General( T3x *tp )
{
	STimers * ts	= &tp->timers;
	ts->ppsWait	= TIM_Attribute_3s_WaitingForResponse( ts );
	SM_Tries_Reset( tp );
}

static void PPS_EnterState_Retransmission( T3x *tp )
{
	PPS_EnterState_General( tp );
		
	SetAndCall( tp, &ST_PPS_InState, SM_PPS_SEND, CDS( "PPS_EnterState_Retransmission" ) );
}
#endif


static void PPS_EnterState( T3x *tp )
{
	int ev;		// event
	STimers * ts	= &tp->timers;
	ts->ppsWait	= TIM_Attribute_3s_WaitingForResponse( ts );
	SM_Tries_Reset( tp );

	ev	= PPS_SM_CreateEvent( &tp->pStateMachine->stateVars );
	PPS_SM_EventHandler( tp->pPpsStateMachine, ev );

	SetAndCall( tp, &ST_PPS_InState, SM_PPS_SEND, CDS( "PPS_EnterState" ) );
}


static void PPS_InState( T3x *tp, int type )
{
	STimers *				ts	= &tp->timers;
	void *					pps	= tp->pPpsStateMachine; 

	//infomsg( "PPS_InState()\n" );
	switch( type )
	{
		case SM_PPS_SEND: 
			TIM_Reset( ts->ppsWait );
			PPS_SM_SendPPS( pps, tp );
			break;

		case TX_HDLC_SIGEND:			// PPS is sent
			TIM_Set( ts->ppsWait );
			PPS_SM_PPS_DraussenMessage( pps );
			break;

		case T30_HDLCDATA_FCS_ERROR:
			infomsg( "PPS_InState() FCS error \n" );
			TIM_Reset( ts->ppsWait );
			PPS_Retry_DisconnectIfIs3rdTry( tp );
			break;
	
		case T30_HDLCDATA_FCS_OK:
			TIM_Reset( ts->ppsWait );
			{
#if TEST_SIMULATE_LOST_MCF_PPR
#warning TEST_SIMULATE_LOST_MCF_PPR
				static int cnt	= -1;
				cnt++;
				if( cnt == 3 )
				{
					cnt = 0;
				}
				infomsg( "PPS_InState no error cnt %d !( cnt&1 ) %d\n", cnt, !( cnt&1 ) );

				//if( ( cnt&1 ) )
				if( cnt < 2 )
				{
					infomsg( "PPS_InState no error: ignored response\n" );
					SM_Tries_Inc( tp );
					PPS_Retry_DisconnectIfIs3rdTry( tp );
				}
				else
#endif
				{
					PPS_HandleResponse( tp );
				}
			}
			break;

		case TIMER_3000_MS_WAITING_FOR_RESPONSE_RETVAL:		// no response in 3000 ms
			msgNoArg( "PPS_InState(): TIMER_3000_MS_WAITING_FOR_RESPONSE_RETVAL" );
			SM_Tries_Inc( tp );
			PPS_Retry_DisconnectIfIs3rdTry( tp );
			break;
	}
}

static void PPS_LeaveState_Retransmit( T3x *tp )
{
	PPS_LeaveState_General( tp );

	SM_NTF_Notify( tp, NTF_ID_ECM_PPR );

	TMT_EnterState( tp );
}


static void PPS_LeaveState_RNR( T3x *tp )
{
	//infomsg( "PPS_LeaveState_RNR() no error\n" );

	PPS_LeaveState_General( tp );

	RNR_EnterState( tp );
}


static int PPS_Retry_DisconnectIfIs3rdTry( T3x *tp )
{
	int bIsNot3rdTry	= SM_Tries_DisconnectIfIsThird( tp, &RV_Remote_procedure_error );
	if( bIsNot3rdTry )
	{
		SetAndCall( tp, &ST_PPS_InState, SM_PPS_SEND, CDS( "PPS_Retry_DisconnectIfIs3rdTry" ) );
		return 1;
	}
	else
	{
		return 0;
	}
}

static void PPS_HandlePPR( T3x *tp )
{
	void *	pps	= tp->pPpsStateMachine;
/*--- 	int		bPPRHasCorruptFrame; ---*/

	//infomsg( "PPS_HandlePPR\n" );

#if 0 // orig
	PP_MarkFramesToBeRetransmitted( &tp->pTxECM->partPage, GetAdrOfFacsInfoField( tp ) );
#endif

	//ECM_Test_CorruptNthFrame_Toggle( &glob_ECMTest.ECMTestnthFrames );


#if 1
	if( PP_BPPRDemandsRetransmission( &tp->pTxECM->partPage, GetAdrOfFacsInfoField( tp ) ) )
	{
		PP_MarkFramesToBeRetransmitted( &tp->pTxECM->partPage, GetAdrOfFacsInfoField( tp ) );
		PPS_SM_EventHandler( pps, ID_PPR );
	}
	else
	{
		// The HP LaserJet 3050 sends empty PPR messages
		infomsg( "PPS_HandlePPR error: PPR without frames to be retransmitted. We treat this like MCF!\n" );
// 1
		PPS_HandleMCF( tp );
// 2	
		//PP_MarkFramesToBeRetransmitted_Special( &tp->pTxECM->partPage );
		//PPS_LeaveState_Retransmit( tp );
// 3		
		//PPS_LeaveState_Retransmit( tp );
// 4
		//DCN_EnterState( tp, &RV_Protocol_error_layer1 );

		return;
	}

#endif

#if 0
	bPPRHasCorruptFrame	= TxECM_Identify1stPPRFrameIfNecessary( tp->pTxECM );
	
	if( !bPPRHasCorruptFrame )
	{
		//PP_MarkFramesToBeRetransmitted( &tp->pTxECM->partPage, GetAdrOfFacsInfoField( tp ) );
		infomsg( "PPS_HandlePPR no error !bPPRHasCorruptFrame\n" );
		PP_PrintFramesToBeRetransmitted( &tp->pTxECM->partPage );	
	}
	else
	{
		PP_MarkFramesToBeRetransmitted( &tp->pTxECM->partPage, GetAdrOfFacsInfoField( tp ) );
	}

#endif

	//PrintTxBlockInfo( tp );
#if 0
	bPPRHasCorruptFrame	= TxECM_Identify1stPPRFrameIfNecessary( tp->pTxECM );
	
	if( !bPPRHasCorruptFrame )
	{
		// The HP LaserJet 3050 sends empty PPR messages
		infomsg( "PPS_HandlePPR no error !bPPRHasCorruptFrame\n" );
		PPS_HandleMCF( tp );
		return;
	}
#endif

	if( PPS_SM_BRequestingCTC( pps ) ) 
	{
		PPS_LeaveState_CTC( tp );
	}
	else
	{
		PPS_LeaveState_Retransmit( tp );
	}

}

static void PPS_LeaveState_General( T3x *tp )
{
	STimers *	ts	= &tp->timers;
	TIM_Release( ts->ppsWait );
}

static void PPS_LeaveState_NextPartialPage( T3x *tp )
{
	PPS_LeaveState_General( tp );

	SM_NTF_Notify( tp, NTF_ID_ECM_ParseNextPartialPage );

	TMT_EnterState( tp );
}


static void PPS_LeaveState_TransmissionFinished( T3x *tp )
{
	PPS_LeaveState_General( tp );

	SM_NTF_Notify( tp, NTF_ID_ECM_AllDataSuccessfullyTransmitted );

	DisconnectAfterCompleteTransmission( tp );
}


static void PPS_HandleResponse( T3x *tp )
{
	const unsigned char fcf	= GetFacsimileControlField( tp );		// facsimile control field of HDLC structure
/*--- 	void *				pps = tp->pPpsStateMachine; ---*/

	//infomsg( "PPS_HandleResponse()\n" );

	switch( fcf )
	{
		case PPR:
		case PPR0:
#if ACTIVATE_MESSAGES
				PrintTxBlockInfo( tp );
#endif
				PPS_HandlePPR( tp );
			break;

		case RNR:
		case RNR0:
#if ACTIVATE_MESSAGES
				PrintTxBlockInfo( tp );
#endif
				PPS_LeaveState_RNR( tp );
			break;
		case MCF:		// incorrect case
		case MCF0:
#if ACTIVATE_MESSAGES
			PrintTxBlockInfo( tp );
#endif
			PPS_HandleMCF( tp );
			break;
		case PIN:
		case PIP:
#if ACTIVATE_MESSAGES
			msgNoArg( "PPS_HandleResponse(): error PIN or PIP" );
			PrintTxBlockInfo( tp );
#endif
			DCN_EnterState_Unspecified( tp );
			break;
		case DCN:
		case DCN0:

#if ACTIVATE_MESSAGES
			PrintTxBlockInfo( tp );
#endif
			OnReceivingDCN( tp );
		default:
			infomsg( "PPS_HandleResponse(): invalid control field 0x%02x\n", fcf );
			SM_Tries_Inc( tp );
			PPS_Retry_DisconnectIfIs3rdTry( tp );
			break;
	}

}


static void PPS_HandleMCF( T3x *tp )
{
	if( PPS_SM_BTransmissionFinished( tp->pPpsStateMachine ) )
	{
		PPS_LeaveState_TransmissionFinished( tp );
	}
	else
	{
		PPS_LeaveState_NextPartialPage( tp );
	}
}


static void DCN_InState( T3x *tp, int type )
{
	switch( type )
	{
		case TIMER1	:
			//msgNoArg( "DCN_InState() TIMER1" );
			
			if( !AQDataFILL(tp) )
			{
				RV_EventHandler( tp->pRvStateMachine, &EV_AnalogQueueEmpty );
			}
			else
			{
				FAX1_SetTimer( tp, 100 ); 
				infomsg( "DCN_InState, FAX1_SetTimer\n" );
			}
			break;

		case TX_HDLC_SIGEND:
			//msgNoArg( "DCN_InState() DCN draussen" );
			FAX1_SetTimer( tp, 100 ); 
			break;

		default:
			infomsg( "DCN_InState(): ignoring type 0x%08x \n", type );
			break;
	}
}


static void Send_TSI_DCS( T3x *tp )
{
	//infomsg( "Send_TSI_DCS() no error\n" );
	SendTwoHDLCCmds( txHDLC_TSI, txHDLC_DCS, tp );
}
#if 0
static void Send_DCS( T3x *tp )
{
	SendOneHDLCCmd( txHDLC_DCS, tp );
}
#endif

static void CNG_ReadHDLC( T3x *tp )
{
	const unsigned char fcf	= GetFacsimileControlField( tp );		// facsimile control field of HDLC structure
	SCNG_State *	p		= tp->pCngState;

	switch( fcf )
	{
		case NSF:
			if( !p->bReceived_NSF++ )
			{
				NSF_Read( tp );	
			}
			break;

		case CSI:
			if( !p->bReceived_CSI++ )
			{
				CSI_Read( tp );	
			}
			break;
		
		case DIS:
			if( !p->bReceived_DIS++ )
			{
				p->bLocCapsSufficient	= DIS_DTC_Read( tp );	
			}
			break;
		case NSC:
		case CIG:
		case DTC:
			infomsg( "CNG_ReadHDLC(): received " );
			infomsg( T30commandName( fcf ) );
			infomsg( "not yet handled\n" );
			DCN_EnterState_Unspecified( tp );
			break;
		case DCN:
		case DCN0:
			OnReceivingDCN( tp );
			break;
		default:
			OnUnexpectedType( tp, CDS( "CNG_ReadHDLC" ), fcf );
	}
}

static void CNG_HandleResponse( T3x *tp  )
{
	SCNG_State *	p		= tp->pCngState;

	if( !p->bReceived_DIS && tp->rxhdlc.bLastHDLCCtrlFieldWasFinal ) 
	{
		infomsg( "CNG_HandleResponse(): error: no DIS received in current transmission\n" );
		DCN_EnterState_Unspecified( tp );
	}

	if(	p->bReceived_DIS &&	p->bLocCapsSufficient && tp->rxhdlc.bLastHDLCCtrlFieldWasFinal )
	{
		// success!
		ResetAllTimers( tp );		// stop timers, so that no more CNG pulses are triggered
		tp->syncTime.Sync( &tp->syncTime );
		CNG_LeaveState( tp );
	}

	if( p->bReceived_DIS &&	!p->bLocCapsSufficient )
	{
		infomsg("CNG_HandleResponse(): !p->bLocCapsSufficient\n" );
		DCN_EnterState( tp, &RV_No_supported_transfer_mode );
	}
}


static void ResetAllTimers( T3x *tp  )
{
	FAX1_ResetTimer( tp );
	FAX2_ResetTimer( tp );
	FAX3_ResetTimer( tp );
}


static void CNG_SinglePulse( T3x *tp  )
{
	STimers *	ts	= &tp->timers;

	//infomsg( "CNG_SinglePulse() no error \n" );

	txTONE_Single_CNG_Pulse( tp ); 	// enqueue single pulse
	TIM_Set( ts->cngPulse );
}


static int CNG_IsReceivingData( const SCNG_Protection * p )
{
	int bReceivingCED	= ( p->numConsecZeros > 17 );

	//infomsg( "CNG_IsReceivingData(): p->numConsecZeros %d, p->bCarrierDetected %d\n", p->numConsecZeros, p->bCarrierDetected );

	return ( !bReceivingCED && p->bCarrierDetected );

}


static int CTC_Retry_DisconnectIfIs3rdTry( T3x *tp )
{
	int bIsNot3rdTry	= SM_Tries_DisconnectIfIsThird( tp, &RV_Remote_procedure_error );
	if( bIsNot3rdTry )
	{
		SetAndCall( tp, &ST_CTC_InState, SM_CTC_FALLBACK, CDS( "CTC_Retry_DisconnectIfIs3rdTry" ) );
		return 1;
	}
	else
	{
		return 0;
	}
}


static void CTC_DraussenMessage( void )
{
	msgNoArg( "CTC draussen" );
}

static void CTC_EnterState( T3x *tp )
{
	STimers *				ts	= &tp->timers;

	ts->ctcWait	= TIM_Attribute_3s_WaitingForResponse( ts );
	
	if( !ts->ctcWait )
	{
		infomsg( "CTC_EnterState error null pointer\n" );
		return;
	}
	
	SM_Tries_Reset( tp );

	SetAndCall( tp, &ST_CTC_InState, SM_CTC_FALLBACK, CDS( "CTC_EnterState" ) );
}


static void CTC_InState( T3x *tp, int type )
{
	STimers *		ts	= &tp->timers;
/*--- 	SModemFactory *	mf	= tp->pModemFactory; ---*/

	//infomsg( "CTC_InState()\n" );
	switch( type )
	{
		case SM_CTC_FALLBACK:
			if( CTC_FallBack( tp ) )
			{
				SetAndCall( tp, &ST_CTC_InState, SM_CTC_SEND, CDS( "CTC_InState" ) );
			}
			else
			{
				CTC_LeaveState_EOR( tp );
			}
			break;
		case SM_CTC_SEND: 
			SendOneHDLCCmd(	txHDLC_CTC, tp );
			TIM_Reset( ts->ctcWait );
			break;

		case TX_HDLC_SIGEND:			// CTC is sent
			TIM_Set( ts->ctcWait );
			CTC_DraussenMessage();
			break;

		case T30_HDLCDATA_FCS_ERROR:
			infomsg( "CTC_InState() FCS error \n" );
			TIM_Reset( ts->ctcWait );
			SM_Tries_Inc( tp );
			CTC_Retry_DisconnectIfIs3rdTry( tp );
			break;
	
		case T30_HDLCDATA_FCS_OK:
			TIM_Reset( ts->ctcWait );
			CTC_HandleResponse( tp );
			break;

		case TIMER_3000_MS_WAITING_FOR_RESPONSE_RETVAL:		// no response in 3000 ms
			msgNoArg( "CTC_InState(): TIMER_3000_MS_WAITING_FOR_RESPONSE_RETVAL" );
			SM_Tries_Inc( tp );
			CTC_Retry_DisconnectIfIs3rdTry( tp );
			break;

		default:
			OnUnexpectedType( tp, "CTC_InState", type );
	}
}


static int CTC_FallBack( T3x *tp )
{
	SModemFactory	* mf		= tp->pModemFactory;
	SModem			* oldModem	= mf->GetCurrent( mf );
	SModem			* newModem	= NULL;
	void			* pps		= tp->pPpsStateMachine;

	if( !oldModem )
	{
		infomsg( "CTC_FallBack() error null pointer\n" );
		DCN_EnterState( tp, &RV_Training_error );
		return 0;
	}

	// The first fallback might yield the same modem, because in the normal fall back procedure, every
	//  modem is used twice. 
	if( !FallBack( tp ) )
	{
		return 0;
	}

	newModem	= mf->GetCurrent( mf );
	assert( newModem );

	if( newModem != oldModem )
	{
		PPS_SM_EventHandler( pps, ID_FALLBACK );
		return 1;
	}

	// second fallback
	if( FallBack( tp ) )
	{
		PPS_SM_EventHandler( pps, ID_FALLBACK );
		return 1;
	}
	else
	{
		return 0;
	}
}

		



static void CTC_HandleResponse( T3x * tp )
{
	const unsigned char fcf	= GetFacsimileControlField( tp );		// facsimile control field of HDLC structure

	//infomsg( "CTC_HandleResponse()\n" );

	switch( fcf )
	{
		case CTR:
		case CTR0:
			CTC_LeaveState_Retransmission( tp );
			break;
		case DCN:
		case DCN0:
			OnReceivingDCN( tp );
		default:
			infomsg( "CTC_HandleResponse(): invalid control field 0x%02x\n", fcf );
			SM_Tries_Inc( tp );
			CTC_Retry_DisconnectIfIs3rdTry( tp );
			break;
	}
}

static void CTC_LeaveState_General( T3x *tp )
{
	TIM_Release( tp->timers.ctcWait );	

#if TEST_TX_ECM
	//ECM_Test_CorruptNthFrame_Toggle( &glob_ECMTest.ECMTestnthFrames );
#endif
}


static void CTC_LeaveState_Retransmission( T3x *tp )
{
	CTC_LeaveState_General( tp );

	SM_NTF_Notify( tp, NTF_ID_ECM_PPR );

	TMT_EnterState( tp );
}


static void CTC_LeaveState_EOR( T3x *tp )
{
	CTC_LeaveState_General( tp );

	//SM_NTF_Notify( tp, NTF_ID_ECM_ParseNextPartialPage );

	EOR_EnterState( tp );
}


static void EOR_EnterState( T3x *tp )
{
	STimers * ts	= &tp->timers;

	//infomsg( "EOR_EnterState\n" );

	ts->eorWait	= TIM_Attribute_3s_WaitingForResponse( ts );

	if( !ts->eorWait )
	{
		infomsg( "EOR_EnterState error null pointer\n" );
		return;
	}


	SM_Tries_Reset( tp );

	SetAndCall( tp, &ST_EOR_InState, SM_EOR_SEND, CDS( "EOR_EnterState" ) );
}


static void EOR_InState( T3x *tp, int type )
{
	STimers *	ts	= &tp->timers;
	void *		pps	= tp->pPpsStateMachine; 

	//infomsg( "EOR_InState()\n" );
	switch( type )
	{
		case SM_EOR_SEND: 
			TIM_Reset( ts->eorWait );
			PPS_SM_SendEOR( pps, tp );
			PPS_SM_EventHandler( pps, ID_EOR );
			break;

		case TX_HDLC_SIGEND:			// EOR is sent
			TIM_Set( ts->eorWait );
			PPS_SM_EOR_DraussenMessage( pps );
			break;

		case T30_HDLCDATA_FCS_ERROR:
			infomsg( "EOR_InState() FCS error \n" );
			TIM_Reset( ts->eorWait );
			EOR_Retry_DisconnectIfIs3rdTry( tp );
			break;
	
		case T30_HDLCDATA_FCS_OK:
			TIM_Reset( ts->eorWait );
			EOR_HandleResponse( tp );
			break;

		case TIMER_3000_MS_WAITING_FOR_RESPONSE_RETVAL:		// no response in 3000 ms
			msgNoArg( "EOR_InState(): TIMER_3000_MS_WAITING_FOR_RESPONSE_RETVAL" );
			SM_Tries_Inc( tp );
			EOR_Retry_DisconnectIfIs3rdTry( tp );
			break;
	}
}



static int EOR_Retry_DisconnectIfIs3rdTry( T3x *tp )
{
	int bIsNot3rdTry	= SM_Tries_DisconnectIfIsThird( tp, &RV_Remote_procedure_error );
	if( bIsNot3rdTry )
	{
		SetAndCall( tp, &ST_EOR_InState, SM_EOR_SEND, CDS( "EOR_Retry_DisconnectIfIs3rdTry" ) );
		return 1;
	}
	else
	{
		return 0;
	}
}



static void EOR_LeaveState_General(	T3x *tp )
{
	TIM_Release( tp->timers.eorWait );	
}

static void EOR_LeaveState_UnsuccessfulTransmission( T3x *tp )
{
	msgNoArg( "EOR_LeaveState_UnsuccessfulTransmission" );

	EOR_LeaveState_General( tp );
	SM_NTF_Notify( tp, NTF_ID_ECM_TransmissionFailedAndFinished );

	DCN_EnterState( tp, &RV_Local_abort );
}

static void EOR_LeaveState_NextPartialPage(	T3x *tp )
{
	EOR_LeaveState_General( tp );
	SM_NTF_Notify( tp, NTF_ID_ECM_ParseNextPartialPage );

	TMT_EnterState( tp );
	
}

static void EOR_LeaveState_RNR(	T3x *tp )
{
	EOR_LeaveState_General( tp );
	
	RNR_EnterState( tp );
}


static void EOR_HandleResponse( T3x *tp )
{
	const unsigned char fcf	= GetFacsimileControlField( tp );		// facsimile control field of HDLC structure
	void *				pps = tp->pPpsStateMachine;

	//infomsg( "EOR_HandleResponse()\n" );

	switch( fcf )
	{
		case RNR:
		case RNR0:
				EOR_LeaveState_RNR( tp );
			break;
		case ERR:		// incorrect case
		case ERR0:
			if( PPS_SM_BTransmissionFinished( pps ) )
			{
				EOR_LeaveState_UnsuccessfulTransmission( tp );
			}
			else
			{
				EOR_LeaveState_NextPartialPage( tp );
			}
			break;
		case PIN:
		case PIP:
			msgNoArg( "EOR_HandleResponse(): error PIN or PIP" );
			DCN_EnterState_Unspecified( tp );
			break;
		case DCN:
		case DCN0:
			OnReceivingDCN( tp );
		default:
			infomsg( "EOR_HandleResponse(): invalid control field 0x%02x\n", fcf );
			SM_Tries_Inc( tp );
			EOR_Retry_DisconnectIfIs3rdTry( tp );
			break;
	}
}


static int DIS_DTC_Read( T3x *tp  )
{
	const int	dumpDSCnotDIS		= 0;
	int			bLocCapsSufficient	= 0; // indicates that the local capabilities are sufficient to communicate
										 // with the remote station according to DIS or DTC
	
	//msgNoArg( "DIS_DTC_Read()" );
	
	int bRemoteCapsOK	= ModiMerken_RemoteCapabilities( tp, GetAdrOfFacsInfoField( tp ) );
	
	if( !bRemoteCapsOK )
	{
		msgNoArg( "DIS_DTC_Read() error remote caps not supported" );
		DCN_EnterState( tp, &RV_No_supported_transfer_mode );
		return 0;
	}

	ModiMerken_FinalCapabilities_Caller( tp );

	DumpRemoteCaps( dumpDSCnotDIS, tp );		// dumping DIS
	bLocCapsSufficient	= DCS_CalcParmsFromDIS_DTC( tp );

	return bLocCapsSufficient;
}

static void CSI_Read( T3x *tp  )
{
	const unsigned char *	pID	= GetAdrOfFacsInfoField( tp );
	//size_t			len	= strlen( (const char *) pID );

	//memcpy( tp->RemoteID, pID( tp ), len );

	msgNoArg( "CSI_Read" );

	convSenderID( pID, tp->RemoteID );
	infomsg( "Remote ID \"%s\"\n", tp->RemoteID );
}

static void NSF_Read( T3x *tp  )
{
	msgNoArg( "NSF_Read()" );
}

static int DCS_CalcParmsFromDIS_DTC( T3x *tp )
{
	int length;
	SModemFactory *	mf				= tp->pModemFactory;
	SDCS *			dcs 			= tp->pDCSParms;	
	int				bModemCreated	= 0;
	SRemoteCaps	*	r				= &tp->remoteCaps;
	SActualCaps *	a				= &tp->actualCaps;

	//msgNoArg( "DCS_CalcParmsFromDIS_DTC()" );

/*----- Anpassung an Remotefacilities !!!!!!!!!!! ---------------------*/

	if( r->fine )
	{
		//infomsg( "DCS_CalcParmsFromDIS_DTC fine no error dcs->fineFromSFFFile %d\n", dcs->fineFromSFFFile );
		//dcs->fine = dcs->fineFromSFFFile;
		a->fine = dcs->fineFromSFFFile;
	}
	else
	{
		if( !dcs->fineFromSFFFile )
		{
			//infomsg( "DCS_CalcParmsFromDIS_DTC not fine no error \n" );

			a->fine	= 0;
		}
		else
		{
			bModemCreated	= 0;
			infomsg( "DCS_CalcParmsFromDIS_DTC() error resolution mismatch between SFF file an remote capabilities\n" );		
			return bModemCreated;
		}
	}


	//tp->pTxsff->maxLines	= dcs->fine ? 2 * SFF_MAXLINES : SFF_MAXLINES;
	tp->pTxsff->maxLines	= a->fine ? 2 * SFF_MAXLINES : SFF_MAXLINES;

	//infomsg( "DCS_CalcParmsFromDIS_DTC(): dcs->fine = dcs->fineFromSFFFile = %d\n", dcs->fine );

	SetMinBitsPerLine_at9600( tp );

/*---------------------------------------------------------------------*/
	switch( r->height & 0x03 )
	{
	case L_A4	   :
	case L_B4	   : length = L_A4;	   break;
	case L_UNLIMITED :
	default	   : length = L_UNLIMITED; break;
	}
	dcs->height	= length;
/*---------------------------------------------------------------------*/

	dcs->width	= W_A4;
	
	mf->MakeModemFromDIS( mf, r->maxSpeed );
	if( mf->pCurr )
	{
		dcs->speed = mf->pCurr->DCSBits;

		if( SetMinBitsPerLine_atCurrentRate( tp ) )
		{
			bModemCreated = 1;
		}
	}
	else
	{
		dcs->speed = DCS_INVALID;
		bModemCreated	= 0;
	}

	return bModemCreated;
}



static void SetMinBitsPerLine_at9600( T3x * tp )
{
	int				ms	= -1;
	SDCS *			dcs	= tp->pDCSParms;
	SRemoteCaps	*	r	= &tp->remoteCaps;
	SActualCaps	*	a	= &tp->actualCaps;

	assert( r->bValid );

	//infomsg( "SetMinBitsPerLine_at9600 linMS %d\n", r->lineMS );

	switch( r->lineMS )
	{
		case 1 : ms = T_40;						break;
		case 2 : ms = T_10;						break;
		case 4 : ms = T_5;						break;
		case 3 : ms = a->fine ? T_5  : T_10;	break;
		case 6 : ms = a->fine ? T_10 : T_20;	break;
		case 5 : ms = a->fine ? T_20 : T_40;	break;
		case 7 : ms = T_0;						break;
		default :
		case 0 : ms = T_20;						break;
	}
	dcs->minScanLineTime_T_x		= ms;
	//infomsg( "MS(0x%02x -> 0x%02x) ", r->lineMS, ms );

	tp->minBitsPerLine	= 0;

	/*----- minimale Anzahl von Bits / Zeile bzgl 9.600 Baud --------------*/
	switch( ms )
	{
		case T_0  : tp->minBitsPerLine_at9600 =   0; infomsg( "T_0 \n" );  break;
		case T_5  : tp->minBitsPerLine_at9600 =  48; infomsg( "T_5 \n" );  break;
		case T_10 : tp->minBitsPerLine_at9600 =  96; infomsg( "T_10\n" ); break;
		case T_20 : tp->minBitsPerLine_at9600 = 192; infomsg( "T_20\n" ); break;
		case T_40 : tp->minBitsPerLine_at9600 = 384; infomsg( "T_40\n" ); break;
		default   : infomsg( "SetMinBitsPerLine_at9600() error ms %d\n", ms );
	}

	//infomsg( "SetMinBitsPerLine_at9600() minBitsPerLine_at9600 %d\n", tp->minBitsPerLine_at9600 );

}

static int SetMinBitsPerLine_atCurrentRate( T3x * tp )
{
	const int		mb	= tp->minBitsPerLine_at9600;
/*--- 	SRemoteCaps	*	r	= &tp->remoteCaps; ---*/
	STxECM *		e	= tp->pTxECM;

	if( !tp->pModemFactory->pCurr )
	{
		//infomsg( "SetMinBitsPerLine_atCurrentRate(): !tp->pModemFactory->pCurr\n" ); 
		return 0;
	}

	switch( tp->pModemFactory->pCurr->rate  )
	{ 
	case 2400 :
		e->maxStartFlags	= 60; /* 200 ms +- 100 */
		tp->minBitsPerLine	= mb / 4;
		break;
	case 4800 :
		e->maxStartFlags	= 120; /* 200 ms +- 100 */
		tp->minBitsPerLine	= mb / 2;
		break;
	case 7200 :
		e->maxStartFlags	= 180; /* 200 ms +- 100 */
		tp->minBitsPerLine	= ( 3 * mb ) / 4;
		break;
	case 9600 : 
		e->maxStartFlags	= 280; /* 200 ms +- 100 */
		tp->minBitsPerLine	= mb;
		break;
	case 14400 :
	default    :	
		e->maxStartFlags	= 300; /* 200 ms +- 100 */
		tp->minBitsPerLine	= ( 3 * mb ) / 2;
		break;
	}

	e->maxEndFlags	= e->maxStartFlags >> 2; // 50 ms

	//infomsg( "SetMinBitsPerLine_atCurrentRate() minBitsPerLine %d mb %d\n", tp->minBitsPerLine, mb );
	return 1;
}

static void RegisterReceivedRTN( T3x *tp )
{
	tp->numReceivedRTNorRTP++;
}


void DCN_EnterState( T3x *tp, RV_pRv rv )
{
	infomsg( "[T30]\tDCN_EnterState() projected return value: " );
#if CONFIG_FOR_CHECK_IN
	infomsg( "0x%08x ", rv->val );
#else
	infomsg( rv->name );
#endif
	infomsg( "\n" );

	ResetAllTimers( tp );
	DCN_Send( tp );
	FAX1_SetTimer( tp, 3000 ); 

	RV_EventHandler_DCNRetVal( tp->pRvStateMachine, &EV_DCNEnterState, rv );

	RxHDLC_Off( tp, CDS( "DCN_EnterState" ) );

	RxMODEM_Off( tp, CDS( "DCN_EnterState" ) );

	Set( tp, &ST_DCN_InState, CDS( "DCN_EnterState" ) );

}

void DCN_EnterState_Unspecified( T3x *tp )
{
	DCN_EnterState( tp,	&RV_Protocol_error_layer1 );
}


void DisconnectAfterCompleteTransmission( T3x *tp )
{
	msgNoArg( "************************* Successful Transmission *************************************" ); 
	//msgNoArg( "‹‹‹‹‹‹‹‹‹‹‹‹‹‹‹‹‹‹‹‹‹‹‹‹‹ Successful Transmission ‹‹‹‹‹‹‹‹‹‹‹‹‹‹‹‹‹‹‹‹‹‹‹‹‹‹‹‹‹‹‹‹‹‹‹‹‹" ); 
	DCN_EnterState( tp,	&RV_Transmission_complete );
}


void OnReceivingDCN( T3x *tp )
{
	msgNoArg( "OnReceivingDCN(): DCN or DCN0 received\n" );
	RV_EventHandler( tp->pRvStateMachine, &EV_unexpectedDCN );
}


#if MESSAGES_CALL
static void SetPrint( const struct T3xState_ * s, const char * callerName )
{
	PrintMarker();
	infomsg( callerName );
	infomsg( "() --> " );
	infomsg( s->name );
	infomsg( "()\n" );
}

static void CallPrint( const struct T3xState_ * s, const char * callerName )
{
	PrintMarker();
	infomsg( callerName );
	infomsg( "() calls state " );
	infomsg( s->name );
	infomsg( "()\n" );
}


static void CallByTimerPrint( const T3xState * s, int type )
{

#if !ECM_DEBUG
	if( type == T30_RX_ECM )
	{

		return;
	}
#endif
	PrintMarker();

	switch( type )
	{
		case TIMER1:
			infomsg( "TIMER1" );
			break;
		case TIMER2:
			infomsg( "TIMER2" );
			break;
		case TIMER3:
			infomsg( "TIMER3" );
			break;
		case T30_RX_ECM:
			infomsg( "T30_RX_ECM" );
			break;
		default:
			assert( 0 );
			infomsg( "invalid timer command 0x%08x\n", type );
	}
	infomsg( " " );
	infomsg( " calls state ");
	infomsg( s->name );
	infomsg( "\n" );
}
#endif

void SetAndCall( T3x *tp, const struct T3xState_ * s, int type, const char * callerName )
{
#if MESSAGES_CALL
	SetPrint( s, callerName );
#endif
	tp->state = s;
	tp->state->fct( tp, type );
}


void Set( T3x *tp, const T3xState * s, const char * callerName )
{
#if MESSAGES_CALL
	SetPrint( s, callerName );
#endif
	tp->state	= s;
}


void Call( T3x *tp, int type, const char * callerName )
{
	const T3xState * s	= tp->state;

#if MESSAGES_CALL
	CallPrint( s, callerName );
#endif

	s->fct( tp, type );
}


void CallByTimer( T3x *tp, int type, const char * callerName )
{
	const T3xState * s	= tp->state;

#if MESSAGES_CALL
	CallByTimerPrint( s, type );
#endif
	s->fct( tp, type );
}



void SM_Tries_Reset( T3x *tp )
{
	tp->nTries	= 0;
}

void txFUNC_Off( T3x *tp, const char * callerName )
{
	tp->txFUNC	= NULL;
#if MESSAGES_TXFUNC
	PrintMarker();
	infomsg( callerName );
	infomsg( " txFUNC_Off\n" );
#endif
}

void txFUNC_Set( T3x *tp, FP_T3X fct, const char * callerName )
{
	tp->txFUNC	= fct;
#if MESSAGES_TXFUNC
	PrintMarker();
	infomsg( "txFUNC = " );
	infomsg( callerName );
	infomsg( "\n" );
#endif
}

void RxHDLC_Off( T3x *tp, const char * callerName )
{
	tp->rxFUNC   = NULL;
#if MESSAGES_RXHDLC
	PrintMarker();
	infomsg( callerName );
	infomsg( " RxHDLC_Off\n" );
#endif
}


void RxHDLC_On( T3x *tp, const char * callerName )
{
	t30rxHDLCinit( tp );
	tp->rxFUNC   = t30rxHDLC;
#if MESSAGES_RXHDLC
	PrintMarker();
	infomsg( callerName );
	infomsg( " RxHDLC_On\n" );
#endif
}


void RxMODEM_Off( T3x *tp, const char * callerName )
{
	tp->rxMODEM   = NULL;
#if MESSAGES_RXMODEM
	PrintMarker();
	infomsg( callerName );
	infomsg( " RxMODEM_Off\n" );
#endif
}


void RxMODEM_Set( T3x *tp, FP_T3X_RXMODEM fct, const char * callerName )
{
	tp->rxMODEM	= fct;
#if MESSAGES_RXMODEM	
	PrintMarker();
	infomsg( " rxMODEM = " );
	infomsg( callerName );
	infomsg( "\n" );
#endif
}


void SM_Tries_Inc( T3x *tp )
{
	tp->nTries++;
}


int SM_Tries_IsThird( const T3x *tp )
{
	if( tp->nTries == 3 )
	{
		infomsg( "SM_Tries_IsThird(): third try detected\n" );
		return 1;
	}
	else 
	{
		return 0;
	}
}

int SM_Tries_DisconnectIfIsThird( T3x *tp, RV_pRv rv )
{
	infomsg( "SM_Tries_DisconnectIfIsThird() tp->nTries %d\n", tp->nTries );

	if( tp->nTries == 3 )
	{
		msgNoArg( "SM_Tries_DisconnectIfIsThird(): third try -> disconnect" );
		DCN_EnterState( tp, rv );
		return 0;
	}
	else
	{
		return 1;
	}
}


void OnUnexpectedType( T3x * tp, const unsigned char * stateName, int type )
{

	ReportUnexpectedType( stateName, type );

	DCN_EnterState_Unspecified( tp );
}

#if ACTIVATE_MESSAGES
static void PrintTxBlockInfo( T3x *tp )
{
	void *						pps			= tp->pPpsStateMachine;
	const PPS_StateVars *		v			= PPS_SM_GetStateVars( pps );

	infomsg( "***************   " );
	//infomsg( "‹‹‹‹‹‹‹‹‹‹‹‹‹‹‹   " );
	infomsg( "msgCnt %d pageIdx %d blockIdx %d nReceivedPPRInBlock %d nFallbacks %d, ", 
		v->msgCnt, v->pageIdx, v->blockIdxInPage, v->nReceivedPPRInBlock, v->nFallbacks );
	infomsg( GetModemName_tp( tp ));
	infomsg( "***************   \n" );
	//infomsg( "‹‹‹‹‹‹‹‹‹‹‹‹‹‹‹   " );

	PPS_SM_IncMsgCnt( pps );
}
#endif
