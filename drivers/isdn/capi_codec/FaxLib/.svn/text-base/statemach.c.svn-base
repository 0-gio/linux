#include "T30Modem.h"

static void	Tick_Reading1stPageHeaderForResolution(		SSM_Statemachine * s );
static void	Tick_WaitingForEndOfTraining(				SSM_Statemachine * s );	
static void Tick_noECM_ContHeader_EnqueuingPageData(	SSM_Statemachine * s );
static void Tick_noECM_WaitingForTxDataQToBeEmpty(		SSM_Statemachine * s );
static void	Tick_PrepareNextPartialPage(				SSM_Statemachine * s );			
static void Tick_PrepareRetransmission(					SSM_Statemachine * s );
static void	Tick_EnqStartFlags_NextPartialPage(			SSM_Statemachine * s );				
static void Tick_EnqStartFlags_Retransmission(			SSM_Statemachine * s );
static void	Tick_ECM_ParseSFF(							SSM_Statemachine * s );				
static void	Tick_PPSaturated_ParseToCheckEndOfPage(		SSM_Statemachine * s );			
static void	Tick_EnqRestOfCompletePartialPage(			SSM_Statemachine * s );		
static void Tick_ECM_EmptyActByte(						SSM_Statemachine * s );
static void	Tick_EmptyFrameBuf(							SSM_Statemachine * s );	
static void	Tick_Enq3RCP(								SSM_Statemachine * s );				
static void	Tick_ECM_WaitForTxDataQToBeEmpty(			SSM_Statemachine * s );			
static void Tick_ECM_PPS(								SSM_Statemachine * s );
static void	Tick_noECM_EnqueingPageHeaderOrDataOfNon1stPage(	SSM_Statemachine * s );
static void Tick_ParsingSFFFinished(					SSM_Statemachine * s );
static void Tick_EnqPPRFrames(							SSM_Statemachine * s );
							
static int	ParseSFF_Idle(								SSM_Statemachine * s, int cnt );
static int	ParseSFF_Normal( 							SSM_Statemachine * s, int cnt );
static int	ParseSFF_PPSaturated_ParseToCheckEndOfPage(	SSM_Statemachine * s, int cnt );

static void	EnqToTxDataQ_Idle(							SSM_Statemachine * s );	
static void	EnqToTxDataQ_StartFlags(					SSM_Statemachine * s );	
static void	EnqToTxDataQ_AllFramesOfPartialPage(		SSM_Statemachine * s );	
static void	EnqToTxDataQ_PPRFramesOfPartialPage(		SSM_Statemachine * s );	
static void EnqToTxDataQ_3RCP(							SSM_Statemachine * s );	
static void SM_SetState(								SSM_Statemachine * s, SSM_State * state, 
															const unsigned char * callingFct );
static void SM_NTF_Ignore(								SSM_Statemachine * s, int id );
static int	SM_NTF_Check(								SSM_Statemachine * s, int id );
static int	SM_NTF_Report(								SSM_Statemachine * s, const unsigned char * callerName );
static void SM_NTF_Init(								SNotif * p, const unsigned char * name );

static void SM_InitState( SSM_State * s, FP_void_sm Tick, FP_void_sm EnqToTxDataQ, FP_int_sm_int ParseSFF, const unsigned char * name );

static void SM_Notifs_Init(			 					SSM_Notifications * n );
static void SM_RegisterNewPage(		 					SSM_Statemachine * s );
static void SM_RegisterCompletePage( 					SSM_StateVars * v );

static int	BSffQFilled_And_CntOK(						SSM_Statemachine * s, int cnt );


void SM_NTF_Notify( T3x * tp, int id )
{
	SNotif *			n		= NULL;

	if( ( id < 0 ) || ( id >= NTF_NELEMS ) )
	{
		infomsg( "SM_NTF_Notify() error: invalid id %d\n", id );
		return;
	}
		
	n	= &tp->pStateMachine->notifs.arr[id];

	assert( !n->val );

	n->val	= 1;

	if( tp->pStateMachine->bActivateMessages )	
	{
		infomsg( "SM_NTF_Notify() " );

		if( !n->name )
		{
			infomsg( "SM_NTF_Notify() error uninitialized\n" );
			return;
		}

		infomsg( n->name );
		infomsg( "\n" );
	}
}


static void SM_NTF_Ignore( SSM_Statemachine * s, int id )
{
	SNotif * n		= NULL;

	if( ( id < 0 ) || ( id >= NTF_NELEMS ) )
	{
		if( s->bActivateMessages )	
		{
			infomsg( "SM_NTF_Ignore() error: invalid id %d\n", id );
		}
		return;
	}

	n	= &s->notifs.arr[id];

	if( n->val )
	{
		n->val	= 0;
		if( s->bActivateMessages )	
		{
			infomsg( "SM_NTF_Ignore " );
			infomsg( n->name );
			infomsg( "\n" );
		}
	}

}


static int SM_NTF_Check( SSM_Statemachine * s, int id )
{
	SNotif *	n		= NULL;

	if( ( id < 0 ) || ( id >= NTF_NELEMS ) )
	{
		if( s->bActivateMessages )	
		{
			infomsg( "SM_NTF_Check() error: invalid id %d\n", id );
		}
		return 0;
	}

	n	= &s->notifs.arr[id];

	if( n->val )
	{
		n->val	= 0;
		if( s->bActivateMessages )	
		{
			infomsg( "SM_NTF_Check() state " );
			infomsg( s->state->name );
			infomsg( " " );
			infomsg( n->name );
			infomsg( "\n" );
		}
		return 1;
	}
	else
	{
		return 0;
	}
}


static int SM_NTF_Report( SSM_Statemachine * s, const unsigned char * callerName )
{
	SNotif *					arr	= s->notifs.arr;

	int i;

	for( i = 0; i < NTF_NELEMS; i++ )
	{
		if( arr[i].val )
		{
			//if( s->bActivateMessages )	
			{
				arr[i].val	= 0;
				infomsg( "SM_NTF_Report() error in state " );
				infomsg( callerName );
				infomsg( ", unexpected " );
				infomsg( arr[i].name );
				infomsg( ", disconnecting\n" );
				return 0;
			}
		}
	}
	return 1;
}

static void SM_NTF_Init( SNotif * p, const unsigned char * name )
{
	p->val	= 0;
	p->name	= name;
}

static void SM_Notifs_Init( SSM_Notifications * n )
{
	SNotif		*	arr	= n->arr;

	memset( n, 0, sizeof( *n ) );

	SM_NTF_Init( &arr[NTF_ID_TRN_LeaveState],						"Notif_TRN_LeaveState" );					
	SM_NTF_Init( &arr[NTF_ID_txSFF_PAGEHEADER_notLastPage],			"Notif_txSFF_PAGEHEADER_notLastPage" );									
	SM_NTF_Init( &arr[NTF_ID_txSFF_PAGEHEADER_lastPage],			"Notif_txSFF_PAGEHEADER_lastPage" );								
	SM_NTF_Init( &arr[NTF_ID_OnTxDataQEmpty],						"Notif_OnTxDataQEmpty" );											
	SM_NTF_Init( &arr[NTF_ID_txSFF_PAGE_RESOLVERTICAL],				"Notif_txSFF_PAGE_RESOLVERTICAL" );										
	SM_NTF_Init( &arr[NTF_ID_ECM_StartFlagsEnqueued],				"Notif_ECM_StartFlagsEnqueued" );										
	SM_NTF_Init( &arr[NTF_ID_ECM_PartialPageCompletelyEnqueued],	"Notif_ECM_PartialPageCompletelyEnqueued" );										
	SM_NTF_Init( &arr[NTF_ID_ECM_PartialPageSaturated],				"Notif_ECM_PartialPageSaturated" );										
	SM_NTF_Init( &arr[NTF_ID_ECM_3RCPFramesEnqueued],				"Notif_ECM_3RCPFramesEnqueued" );										
	SM_NTF_Init( &arr[NTF_ID_ECM_ParseNextPartialPage],				"Notif_ECM_ParseNextPartialPage" );										
	SM_NTF_Init( &arr[NTF_ID_ECM_AllDataSuccessfullyTransmitted],	"Notif_ECM_AllDataSuccessfullyTransmitted" );										
	SM_NTF_Init( &arr[NTF_ID_ECM_TransmissionFailedAndFinished],	"Notif_ECM_TransmissionFailedAndFinished" );										
	SM_NTF_Init( &arr[NTF_ID_ECM_SFF_PHASE_DATA],					"Notif_ECM_SFF_PHASE_DATA" );										
	SM_NTF_Init( &arr[NTF_ID_ECM_PPR],								"Notif_ECM_PPR" );										
	SM_NTF_Init( &arr[NTF_ID_ECM_PPRFramesEnqueued],				"Notif_ECM_PPRFramesEnqueued" );										

//NTF_ID_Error
}




void SM_InitStateVars( SSM_StateVars * v )
{
	v->bLastPage		= 0;
	v->bPageComplete	= 0;
}

		


void SM_Init( T3x * tp )
{
	SSM_Statemachine * s	= tp->pStateMachine;

	//infomsg( "SM_Init()\n" );

	memset( s, 0, sizeof( *s ) );

	s->tp		= tp;

	SM_InitState(	&s->SM_Reading1stPageHeaderForResolution,		Tick_Reading1stPageHeaderForResolution,	
						EnqToTxDataQ_Idle,							ParseSFF_Normal, "Reading1stPageHeaderForResolution" );

	SM_InitState(	&s->SM_WaitingForEndOfTraining,					Tick_WaitingForEndOfTraining,			
						EnqToTxDataQ_Idle,							ParseSFF_Idle, "WaitingForEndOfTraining" );

	SM_InitState(	&s->SM_noECM_ContHeader_EnqueuingPageData,		Tick_noECM_ContHeader_EnqueuingPageData,		
						EnqToTxDataQ_Idle,							ParseSFF_Normal, "noECM_ContHeader_EnqueuingPageData" );

	SM_InitState(	&s->SM_noECM_WaitingForTxDataQToBeEmpty,		Tick_noECM_WaitingForTxDataQToBeEmpty,		
						EnqToTxDataQ_Idle,							ParseSFF_Idle, "noECM_WaitingForTxDataQToBeEmpty" );

	SM_InitState(	&s->SM_ECM_PrepareNextPartialPage,				Tick_PrepareNextPartialPage,			
						EnqToTxDataQ_Idle,							ParseSFF_Idle, "ECM_PrepareNextPartialPage" );
	
	SM_InitState(	&s->SM_ECM_EnqStartFlags_NextPartialPage,		Tick_EnqStartFlags_NextPartialPage,									
						EnqToTxDataQ_StartFlags,					ParseSFF_Idle, "ECM_EnqStartFlags_NextPartialPage" );

	SM_InitState(	&s->SM_ECM_PrepareRetransmission,				Tick_PrepareRetransmission,			
						EnqToTxDataQ_Idle,							ParseSFF_Idle, "ECM_PrepareRetransmission" );

	SM_InitState(	&s->SM_ECM_EnqStartFlags_Retransmission,		Tick_EnqStartFlags_Retransmission,									
						EnqToTxDataQ_StartFlags,					ParseSFF_Idle, "ECM_EnqStartFlags_Retransmission" );

	SM_InitState(	&s->SM_ECM_ParseSFF,							Tick_ECM_ParseSFF,										
						EnqToTxDataQ_AllFramesOfPartialPage,		ParseSFF_Normal, "ECM_ParseSFF" );

	SM_InitState(	&s->SM_ECM_EmptyActByte,						Tick_ECM_EmptyActByte,										
						EnqToTxDataQ_AllFramesOfPartialPage,		ParseSFF_Idle, "EmptyActByte" );

	SM_InitState(	&s->SM_ECM_EmptyFrameBuf,						Tick_EmptyFrameBuf,								
						EnqToTxDataQ_AllFramesOfPartialPage,		ParseSFF_Idle, "ECM_EmptyFrameBuf" );

	SM_InitState(	&s->SM_ECM_PPSaturated_ParseToCheckEndOfPage,	Tick_PPSaturated_ParseToCheckEndOfPage,						
						EnqToTxDataQ_Idle,							ParseSFF_PPSaturated_ParseToCheckEndOfPage, "ECM_PPSaturated_ParseToCheckEndOfPage" );

	SM_InitState(	&s->SM_ECM_EnqRestOfCompletePartialPage,		Tick_EnqRestOfCompletePartialPage,					
						EnqToTxDataQ_AllFramesOfPartialPage,		ParseSFF_Idle, "ECM_EnqRestOfCompletePartialPage" );

	SM_InitState(	&s->SM_ECM_Enq3RCP,								Tick_Enq3RCP,										
						EnqToTxDataQ_3RCP,							ParseSFF_Idle, "ECM_Enq3RCP" );

	SM_InitState(	&s->SM_ECM_WaitForTxDataQToBeEmpty,				Tick_ECM_WaitForTxDataQToBeEmpty,						
						EnqToTxDataQ_Idle,							ParseSFF_Idle, "ECM_WaitForTxDataQToBeEmpty" );

	SM_InitState(	&s->SM_ECM_PPS,									Tick_ECM_PPS,
						EnqToTxDataQ_Idle,							ParseSFF_Idle, "ECM_PPS" );

	SM_InitState(	&s->SM_noECM_EnqueingPageHeaderOrDataOfNon1stPage,	Tick_noECM_EnqueingPageHeaderOrDataOfNon1stPage,													
						EnqToTxDataQ_Idle,							ParseSFF_Normal, "noECM_EnqueingPageHeaderOrDataOfNon1stPage" );

	SM_InitState(	&s->SM_ParsingSFFFinished,						Tick_ParsingSFFFinished,													
						EnqToTxDataQ_Idle,							ParseSFF_Idle, "ParsingSFFFinished" );

	SM_InitState(	&s->SM_ECM_EnqPPRFrames,						Tick_EnqPPRFrames,													
						EnqToTxDataQ_PPRFramesOfPartialPage,		ParseSFF_Idle, "EnqPPRFrames" );

	SM_SetState( s, &s->SM_Reading1stPageHeaderForResolution, " SM_Init" );

	SM_Notifs_Init(				&s->notifs );
	SM_InitStateVars(			&s->stateVars );

	s->bActivateMessages	= ECM_STATEMACH_MSGS;
}



static void SM_SetState( SSM_Statemachine * s, SSM_State * state, const unsigned char * callingFct )
{
	s->state	= state;
	if( s->bActivateMessages )	
	{
		infomsg( "SM_SetState " );
		infomsg( callingFct );
		infomsg( "() " );
		infomsg( state->name );
		infomsg( "\n" );
	}
}



static void SM_InitState( SSM_State * s, FP_void_sm Tick, FP_void_sm EnqToTxDataQ, FP_int_sm_int ParseSFF, const unsigned char * name )
{
	s->Tick			= Tick;
	s->EnqToTxDataQ	= EnqToTxDataQ;
	s->ParseSFF		= ParseSFF;
	s->name			= name;
}




int StateMachine_Tick( T3x *tp, int cnt )
{
	SSM_Statemachine *	sm			= tp->pStateMachine;
	int					bParse		= 0;
	int					bStateOK	= 1;
	//infomsg( "StateMachine_Tick\n!" );

	sm->state->Tick( sm );

	bStateOK = SM_NTF_Report( sm, sm->state->name );

	if( !bStateOK )
	{
		DCN_EnterState_Unspecified( tp );
		
	}

	bParse	= sm->state->ParseSFF( sm , cnt );

	return bParse;
}


static void Tick_Reading1stPageHeaderForResolution( SSM_Statemachine * s )	
{
	//infomsg( "Tick_Reading1stPageHeaderForResolution\n" );

	SM_NTF_Ignore( s, NTF_ID_txSFF_PAGEHEADER_notLastPage );

	if( SM_NTF_Check(	s, NTF_ID_txSFF_PAGE_RESOLVERTICAL ) )
	{
		SM_SetState( s, &s->SM_WaitingForEndOfTraining, "Tick_Reading1stPageHeaderForResolution" );
	}
}


static void Tick_WaitingForEndOfTraining( SSM_Statemachine * s )	
{
	//infomsg( "Tick_WaitingForEndOfTraining()\n" );



	if( SM_NTF_Check(	s, NTF_ID_TRN_LeaveState ) )
	{
		if(	s->tp->actualCaps.ECM )
		{
			SM_SetState( s, &s->SM_ECM_PrepareNextPartialPage, "Tick_WaitingForEndOfTraining" );
		}
		else
		{
			SM_SetState( s, &s->SM_noECM_ContHeader_EnqueuingPageData, "Tick_WaitingForEndOfTraining" );
			PrepareNewPage( s->tp );
		}
	}
}


static void Tick_noECM_ContHeader_EnqueuingPageData( SSM_Statemachine * s )	
{
	//infomsg( "Tick_noECM_ContHeader_EnqueuingPageData\n " );

	if( SM_NTF_Check( s, NTF_ID_txSFF_PAGEHEADER_notLastPage ) )
	{
		SM_SetState( s, &s->SM_noECM_WaitingForTxDataQToBeEmpty, "Tick_noECM_ContHeader_EnqueuingPageData, not last page" );
	}

	//if( SM_NTF_Check( &ntfs->n_txSFF_PAGEHEADER_lastPage ) )
	if( SM_NTF_Check( s, NTF_ID_txSFF_PAGEHEADER_lastPage ) )
	{
		SM_SetState( s, &s->SM_ParsingSFFFinished, "Tick_noECM_ContHeader_EnqueuingPageData, last page" );
		s->stateVars.bLastPage	= 1;
	}
}

static void Tick_noECM_WaitingForTxDataQToBeEmpty( SSM_Statemachine * s )	
{
	//infomsg( "Tick_noECM_WaitingForTxDataQToBeEmpty\n " );

	if( SM_NTF_Check( s, NTF_ID_OnTxDataQEmpty ) )
	{
		SM_SetState( s, &s->SM_noECM_EnqueingPageHeaderOrDataOfNon1stPage, "Tick_noECM_WaitingForTxDataQToBeEmpty" );
		PrepareNewPage( s->tp );
	}
}


static void Tick_PrepareNextPartialPage( SSM_Statemachine * s )	
{
	//infomsg( "Tick_PrepareNextPartialPage\n " );

	TxECM_PrepareEnqueueingStartFlags( s->tp );

	SM_InitStateVars( &s->stateVars );

	TxECM_Init_StuffingParms( s->tp->pTxECM );	// important for bit stuffing. If this is omitted, there will be
												//  unwanted flags
	PP_Init( &s->tp->pTxECM->partPage );

#if TEST_TX_ECM
	ECM_Test_CorruptChosenFrames_UpdateTxCnt( &glob_ECMTest.ECMTestChosenFrames, 0 );
#endif

	SM_SetState( s, &s->SM_ECM_EnqStartFlags_NextPartialPage, "Tick_PrepareNextPartialPage" );

}
		
static void Tick_PrepareRetransmission( SSM_Statemachine * s )	
{
	//infomsg( "Tick_PrepareRetransmission\n " );

	TxECM_PrepareEnqueueingStartFlags( s->tp );

	//SM_InitStateVars( &s->stateVars );

	TxECM_Init_StuffingParms( s->tp->pTxECM );	// important for bit stuffing. If this is omitted, there will be
												//  unwanted flags

	SM_SetState( s, &s->SM_ECM_EnqStartFlags_Retransmission, "Tick_PrepareRetransmission" );

}



static void Tick_EnqStartFlags_NextPartialPage( SSM_Statemachine * s )	
{
	//infomsg( "Tick_EnqStartFlags_NextPartialPage \n" );

	if( SM_NTF_Check( s, NTF_ID_ECM_StartFlagsEnqueued ) )
	{
		SM_SetState( s, &s->SM_ECM_ParseSFF, "Tick_EnqStartFlags_NextPartialPage" );
		if( s->tp->pTxECM->newPageFlag )
		{	
			STxECM * e					= s->tp->pTxECM;
			PrepareNewPage( s->tp );
			e->newPageFlag				= 0;
			e->partPage.numFramesInPage	= 0;
		}
	}

}
	

static void Tick_EnqStartFlags_Retransmission( SSM_Statemachine * s )	
{
	//infomsg( "Tick_EnqStartFlags_Retransmission \n" );

	if( SM_NTF_Check( s, NTF_ID_ECM_StartFlagsEnqueued ) )
	{
		SM_SetState( s, &s->SM_ECM_EnqPPRFrames, "Tick_EnqStartFlags_Retransmission" );
		s->tp->pTxECM->partPage.numFramesInPage	= 0;
	}
}
	


static void Tick_ECM_ParseSFF( SSM_Statemachine * s )	
{
	SSM_StateVars * v	= &s->stateVars;

	assert( !v->bPageComplete);
	assert( !v->bLastPage);

	
	//infomsg( "Tick_ECM_ParseSFF \n" );

	SM_NTF_Ignore( s, NTF_ID_txSFF_PAGE_RESOLVERTICAL  );

	if( SM_NTF_Check( s, NTF_ID_ECM_PartialPageSaturated ) )
	{
		SM_SetState( s, &s->SM_ECM_PPSaturated_ParseToCheckEndOfPage, "Tick_ECM_ParseSFF, PP saturated" );
	}

	if( SM_NTF_Check( s, NTF_ID_txSFF_PAGEHEADER_notLastPage ) )
	{
		SM_SetState( s, &s->SM_ECM_EmptyActByte, "Tick_ECM_ParseSFF, not last page" );
		SM_RegisterNewPage( s );
		//PrepareNewPage( s->tp );
	}


	if( SM_NTF_Check( s, NTF_ID_txSFF_PAGEHEADER_lastPage ) )
	{
		SM_SetState( s, &s->SM_ECM_EmptyActByte, "Tick_ECM_ParseSFF, last page" );
		SM_RegisterNewPage( s );
		v->bLastPage	= 1;
		//PrepareNewPage( s->tp );
	}


}


static void Tick_ECM_EmptyActByte( SSM_Statemachine * s )	
{
	//infomsg( "Tick_ECM_EmptyActByte \n" );

	TxECM_EmptyActByte( s->tp->pTxECM );

	if( SM_NTF_Check( s, NTF_ID_ECM_PartialPageSaturated ) )
	{
		SM_SetState( s, &s->SM_ECM_EnqRestOfCompletePartialPage, "Tick_ECM_EmptyActByte, PP saturated" );
	}
	else
	{
		SM_SetState( s, &s->SM_ECM_EmptyFrameBuf, "Tick_ECM_EmptyActByte, PP not saturated" );
	}

}


		
static void Tick_EmptyFrameBuf( SSM_Statemachine * s )		
{
	//infomsg( "Tick_EmptyFrameBuf()\n" );

	TxECM_EmptyFrameBuf_FinishPP( s->tp->pTxECM );

	SM_SetState( s, &s->SM_ECM_EnqRestOfCompletePartialPage, "Tick_EmptyFrameBuf" );

}
	

static void Tick_PPSaturated_ParseToCheckEndOfPage( SSM_Statemachine * s )	
{
	SSM_StateVars * v			= &s->stateVars;

	//infomsg( "Tick_PPSaturated_ParseToCheckEndOfPage \n" );

	if( SM_NTF_Check( s, NTF_ID_ECM_SFF_PHASE_DATA ) )
	{
		SM_SetState( s, &s->SM_ECM_EnqRestOfCompletePartialPage, "Tick_PPSaturated_ParseToCheckEndOfPage" );
	}

	if( SM_NTF_Check( s, NTF_ID_txSFF_PAGEHEADER_notLastPage ) )
	{
		SM_SetState( s, &s->SM_ECM_EnqRestOfCompletePartialPage, "Tick_PPSaturated_ParseToCheckEndOfPage, not last page" );
		SM_RegisterNewPage( s );
	}

	if( SM_NTF_Check( s, NTF_ID_txSFF_PAGEHEADER_lastPage ) )
	{
		SM_SetState( s, &s->SM_ECM_EnqRestOfCompletePartialPage, "Tick_PPSaturated_ParseToCheckEndOfPage, last page" );
		SM_RegisterNewPage( s );
		v->bLastPage		= 1;
	}

}
			
static void Tick_EnqRestOfCompletePartialPage( SSM_Statemachine * s )	
{
	//infomsg( "Tick_EnqRestOfCompletePartialPage \n" );

	if( SM_NTF_Check( s, NTF_ID_ECM_PartialPageCompletelyEnqueued ) )
	{
		SM_SetState( s, &s->SM_ECM_Enq3RCP, "Tick_EnqRestOfCompletePartialPage" );
	}
}
			
static void Tick_Enq3RCP( SSM_Statemachine * s )		
{
	//infomsg( "Tick_Enq3RCP \n" );

	if(  SM_NTF_Check( s, NTF_ID_ECM_3RCPFramesEnqueued ) )
	{
		SM_SetState( s, &s->SM_ECM_WaitForTxDataQToBeEmpty, "Tick_Enq3RCP" );
	}

}
						
static void Tick_ECM_WaitForTxDataQToBeEmpty( SSM_Statemachine * s )	
{
	
	//infomsg( "Tick_ECM_WaitForTxDataQToBeEmpty \n" );

	if( SM_NTF_Check( s, NTF_ID_OnTxDataQEmpty ) )
	{
		SM_SetState( s, &s->SM_ECM_PPS, "Tick_ECM_WaitForTxDataQToBeEmpty" );
	}

}
			
				
static void Tick_ECM_PPS( SSM_Statemachine * s )	
{
	//infomsg( "Tick_ECM_PPS\n" );

	if(  SM_NTF_Check( s, NTF_ID_ECM_ParseNextPartialPage ) )
	{
		SM_SetState( s, &s->SM_ECM_PrepareNextPartialPage, "Tick_ECM_PPS parse next partial page" );
	}

	if(  SM_NTF_Check( s, NTF_ID_ECM_AllDataSuccessfullyTransmitted ) )
	{
		SM_SetState( s, &s->SM_ParsingSFFFinished, "Tick_ECM_PPS" );
	}

	if( SM_NTF_Check( s, NTF_ID_ECM_PPR ) )
	{
		SM_SetState( s, &s->SM_ECM_PrepareRetransmission, "Tick_ECM_PPS, PPR" );
	}

}
		


static void Tick_noECM_EnqueingPageHeaderOrDataOfNon1stPage( SSM_Statemachine * s )	
{
	//infomsg( "Tick_noECM_EnqueingPageHeaderOrDataOfNon1stPage \n" );

	SM_NTF_Ignore( s, NTF_ID_txSFF_PAGE_RESOLVERTICAL );

	if( SM_NTF_Check( s, NTF_ID_txSFF_PAGEHEADER_notLastPage ) )
	{
		//PrepareNewPage( s->tp );
		SM_SetState( s, &s->SM_noECM_WaitingForTxDataQToBeEmpty, "Tick_noECM_EnqueingPageHeaderOrDataOfNon1stPage" );
	}

	if( SM_NTF_Check( s, NTF_ID_txSFF_PAGEHEADER_lastPage ) )
	{
		SSM_StateVars * v	= &s->stateVars;
		assert( !v->bLastPage );
		v->bLastPage	= 1;
		SM_SetState( s, &s->SM_ParsingSFFFinished, "Tick_noECM_EnqueingPageHeaderOrDataOfNon1stPage" );
	}

}
	

static void Tick_ParsingSFFFinished( SSM_Statemachine * s )	
{
	SM_NTF_Ignore( s, NTF_ID_OnTxDataQEmpty );

	//infomsg( "Tick_ParsingSFFFinished \n  " );
	// do nothing		
}	


static void Tick_EnqPPRFrames( SSM_Statemachine * s )	
{
	//infomsg( "Tick_EnqPPRFrames \n  " );

	if( SM_NTF_Check( s, NTF_ID_ECM_PPRFramesEnqueued ) )
	{
		SM_SetState( s, &s->SM_ECM_Enq3RCP, "Tick_EnqPPRFrames" );
	}
}


static int ParseSFF_Idle( SSM_Statemachine * s, int cnt )	
{
	//infomsg( "ParseSFF_Idle \n" );
	return 0;
}
							
static int ParseSFF_Normal( SSM_Statemachine * s, int cnt )	
{
	T3x *		tp								= s->tp;
	const SQStatus *	t								= &tp->pFlowCtrl->TxQ;	// TX queue
	int					bTxDataQSat						= t->IsSat( t );		// Tx data queue saturated
/*--- 	const int			maxCnt							= 16; ---*/

//int fill	= t->GetFill( t );
//if( fill < 299 )
//{
//	infomsg( "fil %d\n", t->GetFill( t ) );
//	
//}



	if( !BSffQFilled_And_CntOK( s, cnt ) )
	{
		//infomsg( "Q " );

		return 0;
	}

	if( bTxDataQSat )
	{
		//infomsg( "S" );
		return 0;
	}
	else
	{
		//infomsg( "_SM6_" );

		return 1;
	}
}


static int ParseSFF_PPSaturated_ParseToCheckEndOfPage( SSM_Statemachine * s, int cnt )	
{
	//infomsg( "ParseSFF_PPSaturated_ParseToCheckEndOfPage \n" );

	if( !BSffQFilled_And_CntOK( s, cnt ) )
	{
		return 0;
	}

	if(	s->tp->pTxsff->phase == SFF_PHASE_DATA )
	{
		SM_NTF_Notify( s->tp, NTF_ID_ECM_SFF_PHASE_DATA );
		return 0;
	}
	else
	{
		return 1;
	}
}
							

static void EnqToTxDataQ_Idle( SSM_Statemachine * s )	
{
	//infomsg( "EnqToTxDataQ_Idle \n" );
}
										
static void EnqToTxDataQ_StartFlags( SSM_Statemachine * s )
{
	//infomsg( "EnqToTxDataQ_StartFlags \n" );

	if( EnqToTxDataQ_StartFlags_returnsFinished( s->tp ) )
	{
		SM_NTF_Notify( s->tp, NTF_ID_ECM_StartFlagsEnqueued );
	}
}
	

static void EnqToTxDataQ_AllFramesOfPartialPage( SSM_Statemachine * s )
{
	STxECM *		e		= s->tp->pTxECM;
/*--- 	SPartPage *		p		= &e->partPage; ---*/
	T3x *	tp		= s->tp;	
	int 			ready	= TxECM_IsFrameReadyToBeEnq( e );
	int 			fits	= TxECM_NextFrameFitsIntoTxDataQ( tp );

	//infomsg( "EnqToTxDataQ_AllFramesOfPartialPage ready %d fits %d\n", ready, fits );

	while( fits && ready )
	{
		TxECM_EnqFrame( tp );
		TxECM_IncrementIdxEnqCandidate( tp );
	
		ready	= TxECM_IsFrameReadyToBeEnq( e );
		fits	= TxECM_NextFrameFitsIntoTxDataQ( tp );
	}
}

static void EnqToTxDataQ_PPRFramesOfPartialPage( SSM_Statemachine * s )
{
	STxECM *		e		= s->tp->pTxECM;
/*--- 	SPartPage *		p		= &e->partPage; ---*/
	T3x *			tp		= s->tp;	
	int 			exists	= 0;
	int 			fits	= 0;

	exists	= TxECM_Identify1stPPRFrameIfNecessary( e );
	assert( exists );
	if( !exists )
	{
		SM_NTF_Notify( tp, NTF_ID_ECM_PPRFramesEnqueued );
		return;
	}

	fits	= TxECM_NextFrameFitsIntoTxDataQ( tp );

	while( fits && exists )
	{
		TxECM_EnqFrame( tp );

		exists	= TxECM_NextPPRFrameExists( e );
		if( !exists )
		{
			SM_NTF_Notify( tp, NTF_ID_ECM_PPRFramesEnqueued );
			return;
		}

		fits	= TxECM_NextFrameFitsIntoTxDataQ( tp );
	}
}



static void EnqToTxDataQ_3RCP( SSM_Statemachine * s )
{
	T3x *	tp		= s->tp;	
	const int		nFlags	= s->tp->pTxECM->maxEndFlags;
	

	if( TxECM_3RCPFramesAndEndFlagsFitIntoTxDataQ( tp, nFlags ) )
	{
		TxECM_EnqRCP( tp );
		TxECM_EnqRCP( tp );
		TxECM_EnqRCP( tp );
		
		TxECM_EnqFlags( tp, nFlags );

		SM_NTF_Notify( tp, NTF_ID_ECM_3RCPFramesEnqueued );
	}
}


static void SM_RegisterCompletePage( SSM_StateVars * v )
{
	v->bPageComplete	= 1;
}

static void SM_RegisterNewPage( SSM_Statemachine * s )
{
	SM_RegisterCompletePage( &s->stateVars );

	TxECM_RegisterNewPage( s->tp->pTxECM );
}

#if 0
pvoigt@EmbeddedVM:~/gen/GU_RELEASE_7270_16mb/RELEASE_KERNEL_ur8_build/kernel/linux-2.6.19.2/drivers/isdn/isdn_fon5$ svn sw svn://EmbeddedVM/home/SVN/drivers/Isdn/branches/pcmrouter_modell

pvoigt@EmbeddedVM:~/gen/GU_RELEASE_7270_16mb/RELEASE_KERNEL_ur8_build/kernel/linux-2.6.19.2/drivers/char/ubik2$ svn sw svn://EmbeddedVM/home/SVN/drivers/ubik2/branches/pcm_link_ur8

pvoigt@EmbeddedVM:~/gen/GU_RELEASE_7270_16mb/RELEASE_KERNEL_ur8_build/kernel/linux-2.6.19.2/drivers/isdn/capi_oslib$ svn sw svn://EmbeddedVM/home/SVN/drivers/capi_oslib/branches/oslib_ohne_linux_capi_umgebung



//pvoigt@EmbeddedVM:~/gen/GU_RELEASE_7270_16mb/RELEASE_KERNEL_ur8_build/kernel/linux-2.6.19.2/drivers/isdn/isdn_fon5/stack/src$ vi cap20.c
CAP_BGetNCPI() CAP20_B3_T30Ext

#endif



static int BSffQFilled_And_CntOK( SSM_Statemachine * s, int cnt )	
{
	//const int			maxCnt	= 16;
	const SQStatus * 	qStatus	= &s->tp->pFlowCtrl->sffQ;		// SFF queue
	const int			sffFill	= qStatus->GetFill( qStatus );	// SFF queue is not empty
	//const int			bCntOK	= ( cnt < maxCnt );				// do not spend too much time in function
	const int			bNumBytesDeqeuedOK	= !SFFQ_BMaxDequeued( &s->tp->pCsff->sffQueue );

	//if( sffFill && bCntOK ) 
	if( sffFill && bNumBytesDeqeuedOK ) 
	{
		return 1;
	}
	else
	{
		//if( !sffFill )
		//{
		//	infomsg( "S " );		
		//}

		//if( !bNumBytesDeqeuedOK )
		//{
		//	infomsg( "C " );
		//}

		return 0;
	}
}

