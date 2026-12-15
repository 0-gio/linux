/*=====================================================================*\
	Fax Empfänger


\*=====================================================================*/
#include "T30Modem.h"

#define MAX_TODO 300     // 0.8 s todo co
//#define MAX_TODO 10     // 0.8 s todo co
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
static void	setRxModemParameters(				T3x *tp, int TCFtraining );
static void	recWaitForDCS(						T3x *tp, int type );
static void	recWaitForDCS_HandleResponse(		T3x *tp );
static void	recFax_HandleResponse(				T3x *tp );
static int	recWaitForDCS_Retry_DisconnectIfIs3rdTry(			T3x *tp );
static void	recTrainTCF_HandleResponse(			T3x *tp );
static void	recTrainTCF(						T3x *tp, int type );
static void	recFax(								T3x *tp, int type );
static void	recFax_EnterState(					T3x *tp, const char * callerName );
static void	recWaitForMPS_EOP_EnterState(		T3x *tp );
static int	recWaitForMPS_EOP_Retry_DisconnectIfIs3rdTry( T3x *tp );
static void	recWaitForMPS_EOP(					T3x *tp, int type );
static void	recECMDecode(						T3x *tp, int type );
static void	recECMDecodeERR(					T3x *tp, int type );
static void	recEndOfFax(						T3x *tp, int type );
static void HandleEOP(							T3x *tp );
static void HandleMPS(							T3x *tp );
static void HandlePPS(							T3x *tp );
static void HandleCTC(							T3x *tp );
static void HandleEOR(							T3x *tp );
static void HandleDCS(							T3x *tp );
static void HandleDTC(							T3x *tp );
static void ECMSendMCF(							T3x *tp );
#if 0
static int  DisconnectIfPageErroneous(			T3x *tp );
#endif
static int  BTooManyErrorsInReceivedFax(		T3x *tp );
static void SendMCF( 							T3x *tp );
static void SendPPR( 							T3x *tp );
static void SendRTN_EnterState(					T3x *tp );
static void SendRTN_InState(					T3x *tp, int type );
static void SendRTN_LeaveState(					T3x *tp );
static void SendRTN( 							T3x *tp );
static void SendCSI_DIS(						T3x *tp );
static void SendCFR(							T3x *tp );
static void SendFTT0(							T3x *tp );
static void MPS_EOP_HandleResponse_noECM(		T3x *tp );
static void MPS_EOP_HandleResponse_ECM(			T3x *tp );
static void recECMDecode_HandleResponse(		T3x *tp );
static void MPS_EOP_OnHDLCSent(					T3x *tp );
static void	recRetransmit_MCF_PPR_EnterState(	T3x *tp, const T3xState *  returnState, const char * callerName );
static void	recRetransmit_MCF_PPR(				T3x *tp, int type );
static int	recRetransmit_MCF_PPR_DisconnectIfIs3rdTry(	T3x *tp );
static void	recRetransmit_MCF_PPR_LeaveState(	T3x *tp );
static void	recRetransmit_MCF_PPR_HandleResponse(		T3x *tp );
static void recEndOfFax_EnterState(             T3x *tp);        

static void	SECM_PC_RegisterLastPartialPageOfPage(	SECMPageCounter * c );
static void	SECM_PC_IncNumOfECMPages(				SECMPageCounter * c );

#if ACTIVATE_MESSAGES
static void PrintRxBlockInfo(				T3x *tp );
#endif
static void RxModemSet(						RxModem * p, int rxBitRate, const unsigned char *	name );

static void switchRxScan(T3x *tp, const char * callerName );

enum{
	CTR_TIMER_6_S_WAITING_FOR_CTR_TIME		= 6000,		// 
	CTR_TIMER_6_S_WAITING_FOR_CTR_RETVAL	= TIMER2			// timer used for 60 s period during RNR-RR exchanges
};

       const T3xState	ST_recFax2Mail				= { recFax2Mail,	   		CDS( "recFax2Mail" ) };
static const T3xState	ST_recWaitForDCS			= { recWaitForDCS,	   		CDS( "recWaitForDCS" ) };
static const T3xState	ST_recTrainTCF				= { recTrainTCF,	   		CDS( "recTrainTCF" ) };
static const T3xState	ST_recFax					= { recFax,			   		CDS( "recFax" ) };
static const T3xState	ST_recWaitForMPS_EOP		= { recWaitForMPS_EOP, 		CDS( "recWaitForMPS_EOP" ) };
static const T3xState	ST_recECMDecode				= { recECMDecode,	   		CDS( "recECMDecode" ) };
static const T3xState	ST_recECMDecodeERR			= { recECMDecodeERR,   		CDS( "recECMDecodeERR" ) };
static const T3xState	ST_SendRTN_InState			= { SendRTN_InState,   		CDS( "SendRTN_InState" ) };
static const T3xState	ST_recEndOfFax				= { recEndOfFax,	   		CDS( "recEndOfFax" ) };
static const T3xState	ST_recRetransmit_MCF_PPR	= { recRetransmit_MCF_PPR,	CDS( "recRetransmit_MCF_PPR" ) };



/*=====================================================================*\
\*=====================================================================*/
void	recFax2Mail	( T3x *tp, int type )
{
	switch( type )
	{
	case 0 :
		//infomsg( "recFax2Mail init\n" );
		
		if( !tp->bT38SendCED ) txTONE_CED( tp );
		tp->bT38SendCED = 1;
		SendCSI_DIS( tp );
		FAX3_SetTimer( tp, 30000 ); // 30 Sek Timer bis Antwort von Gegenstelle
		break;

	case TX_HDLC_SIGEND:
		msgNoArg( "CSI DIS draussen" );
		tp->syncTime.Sync( &tp->syncTime );

		FAX1_SetTimer( tp, 6000 );
		infomsg( "recFax2Mail -> WAIT_CMD\n" );

		Set( tp, &ST_recWaitForDCS, CDS( "recFax2Mail(), TX_HDLC_SIGEND" ) );

		RxHDLC_On( tp, CDS( "recFax2Mail(), TX_HDLC_SIGEND" ) );

		break;

	default :
		OnUnexpectedType( tp, "recFax2Mail", type );
		//infomsg( "recFax2Mail type 0x%02x\n", type );
	}
}

/*=====================================================================*\
	Nach --> CSI DIS auf
	TSI DCS  warten, ggf. nach 3-6 Sek wiederholen
	nach DCS --> TCF Training
\*=====================================================================*/
static void	recWaitForDCS	( T3x *tp, int type )
{
    //infomsg("recWaitForDCS \n");
	switch( type )
	{
	case TIMER1 :
		SendCSI_DIS( tp );
		Set( tp, &ST_recFax2Mail, CDS( "recWaitForDCS(), TIMER1" ) );

		infomsg( ">>> Timer 1 <<<\n");
		break;
	case TIMER3:
		infomsg( ">>> Timer 3 DCN-ABBAU<<<\n" );
		DCN_EnterState( tp, &RV_No_supported_transfer_mode );
		break;
	case T30_HDLCDATA_FCS_OK:
		//infomsg("recWaitForDCS() recWaitForDCS_HandleResponse\n");
		recWaitForDCS_HandleResponse( tp );
		break;
	case T30_HDLCDATA_FCS_ERROR:
		//infomsg( "recWaitForDCS() FCS error\n" );
		//DCN_EnterState( tp, &RV_No_supported_transfer_mode ); // We don't wait for another correct transmission 
										// of the HDLC command because DCN is tranmitted only once
		recWaitForDCS_Retry_DisconnectIfIs3rdTry( tp );

		break;
	default :
		//infomsg( "recWaitForDCS type 0x%02x\n", type );
		OnUnexpectedType( tp, "recWaitForDCS", type );
	}
}

static int recWaitForDCS_Retry_DisconnectIfIs3rdTry( T3x *tp )
{
	int bIsNot3rdTry	= SM_Tries_DisconnectIfIsThird( tp, &RV_Remote_procedure_error );
	if( bIsNot3rdTry )
	{
		SM_Tries_Inc( tp );
		FAX1_ResetTimer( tp );
		SetAndCall( tp, &ST_recWaitForDCS	, TIMER1, CDS( "recWaitForDCS_Retry_DisconnectIfIs3rdTry" ) );
		//SetAndCall( tp, &ST_recFax2Mail	, 0, CDS( "recWaitForDCS_Retry_DisconnectIfIs3rdTry" ) );
		return 1;
	}
	else
	{
		return 0;
	}
}

static void recWaitForDCS_HandleResponse( T3x *tp )
{
	switch( GetFacsimileControlField( tp ) )
	{
	case TSI:
	case TSI0:
		KennungMerken( tp, tp->rxhdlc.buff + 3 );
		break;
	case DCS:
	case DCS0:
		HandleDCS( tp );
		break;
	case DTC:
		HandleDTC( tp );
		break;
	case DCN:
	case DCN0:
		OnReceivingDCN( tp );
		break;
	default:
		infomsg( "recWaitForDCS_HandleResponse()>>> HDLC Command 0x%02x ??? <<<\n", tp->rxhdlc.buff[2]);
		break;
	}
}



static void recFax_HandleResponse( T3x *tp )
{
	switch( GetFacsimileControlField( tp ) )
	{
	case TSI:
	case TSI0:
		KennungMerken( tp, tp->rxhdlc.buff + 3 );
		break;
	case DCS:
	case DCS0:
		txFUNC_Off( tp, CDS( "recFax_HandleResponse" ) );
		HandleDCS( tp );
		break;
	case DCN:
	case DCN0:
		OnReceivingDCN( tp );
		break;
	case PPS:
	case PPS0:
		recRetransmit_MCF_PPR_EnterState( tp, &ST_recFax, CDS( "recFax_HandleResponse, PPS" ) );
		break;
	case MPS:
	case MPS0:
	case EOP:
	case EOP0:
		infomsg( "recFax_HandleResponse() MPS or EOP\n" );
		recRetransmit_MCF_PPR_EnterState( tp, &ST_recFax, CDS( "recFax_HandleResponse, MPS" ) );
		break;
    case CTC:   // Continue to correct
        HandleCTC(tp);
        break;
    case EOR:
        HandleEOR(tp);
        break;
	default:
		infomsg( "recFax_HandleResponse()>>> HDLC Command 0x%02x ??? <<<\n", tp->rxhdlc.buff[2]);
		break;
	}
}



/*=====================================================================*\
\*=====================================================================*/

static void	recTrainTCF	( T3x *tp, int type )
{
    //infomsg( "[T30] recTrainTCF \n" );
	switch( type )
	{
	case TIMER1 :
		infomsg( "recTrainTCF >>> Timer 1 <<<\n" );
		DCN_EnterState( tp, &RV_Training_error );
		break;
	case T30_RXSIGEND : 
        switchRxScan(tp, "recTrainTCF(), T30_RXSIGEND");
		FAX1_ResetTimer( tp ); 
		Set( tp, &ST_recWaitForDCS, CDS( "recTrainTCF T30_RXSIGEND" ) );
		break;

	case T30_RXTRAINTCF:
		RxMODEM_Off( tp, CDS( "recTrainTCF(), T30_RXTRAINTCF" ) );
		FAX1_ResetTimer( tp ); 
		if( tp->RX_TRAIN_OK )
		{
			msgNoArg( "T30_RXSIGEND ---> TRAIN done" );
			SendCFR( tp );
		}
		else
		{
			msgNoArg( "T30_RXSIGEND ---> TCF mies error, hier noch entwickeln!\n");	// todo peter
			SendFTT0( tp );
			Set( tp, &ST_recFax2Mail, CDS( "recTrainTCF, TCF mies") );
		}
		break;

	case TX_HDLC_SIGEND:
        msgNoArg( "CFR oder FTT draussen" );
		recFax_EnterState( tp, CDS( "recTrainTCF(), TX_HDLC_SIGEND" ) );
		break;

	case T30_HDLCDATA_FCS_OK:
		recTrainTCF_HandleResponse( tp );
		break;
	case T30_HDLCDATA_FCS_ERROR:
		DCN_EnterState( tp, &RV_Remote_procedure_error );
		break;
	
	default:
		infomsg( "recTrainTCF MessageType 0x%02x <<<<<<<<<<<\n", type );
		OnUnexpectedType( tp, "recTrainTCF", type );
		break;
	}
}

static void recTrainTCF_HandleResponse( T3x *tp )
{
	switch( GetFacsimileControlField( tp ) )
	{
	case TSI:
	case TSI0:
		KennungMerken( tp, tp->rxhdlc.buff + 3 );
		break;
	//case DCS:
	//	txFUNC_Off( tp, CDS( "recFax_HandleResponse" ) );
	//	HandleDCS( tp );
	//	break;
	case DCN:
	case DCN0:
		OnReceivingDCN( tp );
		break;
	default:
		infomsg( "recFax_HandleResponse()>>> HDLC Command 0x%02x ??? <<<\n", tp->rxhdlc.buff[2]);
		break;
	}
}


static void recFax_EnterState( T3x *tp, const char * callerName )
{
    setRxModemParameters( tp, 0 );
	Set( tp, &ST_recFax, callerName );
}

static void switchRxScan(T3x *tp, const char * callerName )  {
    infomsg(callerName);
	RxMODEM_Off( tp, CDS( callerName ));
	RxHDLC_On( tp, CDS( callerName ));
}


/*=====================================================================*\
\*=====================================================================*/
static void	recFax( T3x *tp, int type )
{
	switch( type )
	{
	case T30_RXSIGEND:
        switchRxScan(tp, "recFax T30_RXSIGEND");
		recWaitForMPS_EOP_EnterState( tp );
		break;	
    case T30_RX_FLAGS :
        switchRxScan(tp, "recFax T30_RX_FLAGS");
		break;
	case T30_HDLCDATA_FCS_OK:
		infomsg( "recFax() T30_HDLCDATA_FCS_OK\n" );
		recFax_HandleResponse( tp );
		break;
	case T30_HDLCDATA_FCS_ERROR:
		infomsg( "recFax() T30_HDLCDATA_FCS_ERROR\n" );
		DCN_EnterState( tp, &RV_Remote_procedure_error );
		break;
	case T30_RX_ECM:
		infomsg( "recFax() T30_HDLCDATA_RX_ECM\n" );
		msgNoArg( "recFax(): error T30_RX_ECM\n" );
		break;
	case TX_HDLC_SIGEND:
		infomsg( "recFax() T30_HDLC_SIGEND\n" );
		msgNoArg( "recFax() HDLC-Commando draussen" );
		break;
	default :
		infomsg( "[T30] recFax MessageType %x <<<<<<<<<<<\n", type );
		OnUnexpectedType( tp, "recFax", type );
		break;
	}
}


static void	recWaitForMPS_EOP_EnterState( T3x *tp )
{
	SRxFctPointers * fp	= tp->pRxFctPointers;
	SM_Tries_Reset( tp );
	FAX1_SetTimer( tp, 6000 ); 
	Set( tp, &ST_recWaitForMPS_EOP, CDS( "recWaitForMPS_EOP_EnterState" ) );
    
    if( tp->actualCaps.ECM )
	{
		fp->MPS_EOP_HandleResponse	= MPS_EOP_HandleResponse_ECM;
	}
	else
	{
		fp->MPS_EOP_HandleResponse	= MPS_EOP_HandleResponse_noECM;
	}
}


/*=====================================================================*\
\*=====================================================================*/
static void	recWaitForMPS_EOP( T3x *tp, int type )
{
	switch( type )
	{
	case TIMER1 : // kein MPS EOP CTC PPS EOR nach FAX msgNoArg FAX
		infomsg( "[T30] WaitForEOPMPS Timer 1 <<<\n" );
        DCN_EnterState( tp, &RV_Remote_procedure_error );
		break;
	case T30_HDLCDATA_FCS_OK:
		infomsg( "[T30] WaitForEOPMPS HDLCDATA_FCS_OK <<<\n" );
		tp->pRxFctPointers->MPS_EOP_HandleResponse( tp );
		break;
	case T30_HDLCDATA_FCS_ERROR:
		msgNoArg( "recWaitForMPS_EOP() FCS error" );
		recWaitForMPS_EOP_Retry_DisconnectIfIs3rdTry( tp );
		break;
    case TX_HDLC_SIGEND:
		infomsg("[T30] WaitForEOPMPS TX_HDLC_SIGEND numConseqAnsweredPPRs %d \n", tp->pRxECM->numConseqAnsweredPPRs );
		MPS_EOP_OnHDLCSent( tp );
        break;
    default :
        //infomsg( "[T30] WaitForEOPMPS recFax2Mail type %d\n", type );
		OnUnexpectedType( tp, "recWaitForMPS_EOP", type );

    }
}



static int recWaitForMPS_EOP_Retry_DisconnectIfIs3rdTry( T3x *tp )
{
	int bIsNot3rdTry	= SM_Tries_DisconnectIfIsThird( tp, &RV_Remote_procedure_error );
	SM_Tries_Inc( tp );

	if( bIsNot3rdTry )
	{
		t30rxHDLCinit( tp );
		FAX1_SetTimer( tp, 6000 ); 
		return 1;
	}
	else
	{
		return 0;
	}
}


static void MPS_EOP_HandleResponse_noECM( T3x *tp )
{
	switch( GetFacsimileControlField( tp ) )
	{
		case MPS: // MultiPage Signal
			HandleMPS(tp);
			break;
		case EOP: // End of Page
			HandleEOP(tp);
			break;
		case DCS:
		case DCS0:
			HandleDCS( tp );
			break;
		case EOM:
		case EOM0:
			msgNoArg( "MPS_EOP_HandleResponse_noECM() error: We do not handle EOM at this place" );
			DCN_EnterState( tp, &RV_Protocol_error_layer1 );
		case DCN:
		case DCN0:
			OnReceivingDCN( tp );
			return;
			break;

		default:
			infomsg( "[T30] HDLC Command MPS_EOP_HandleResponse_noECM 0x%02x ??? <<<\n", tp->rxhdlc.buff[2]);
			break;
	}
	
    FAX1_ResetTimer( tp ); 

	if( BTooManyErrorsInReceivedFax( tp ) )
	{
		SendRTN( tp );
		SendRTN_EnterState( tp );
	}
	else
	{
		msgNoArg( "MPS_EOP_HandleResponse_noECM(), SendMCF" );
		SendMCF( tp );
	}
}


/***********************************************************/
/*************** Retransmission States BEGIN **************/

static void	recRetransmit_MCF_PPR_EnterState( T3x *tp, const T3xState * returnState, const char * callerName )
{
	//infomsg( "recRetransmit_MCF_PPR_EnterState()\n" );

	tp->pRetransmit->returnState	= returnState;
	SM_Tries_Reset( tp );

	switch( tp->pRetransmit->hdlcCmdToBeRetransmitted )
	{
		case PPR:
			//infomsg( "recRetransmit_MCF_PPR_EnterState() retransmitting PPR\n" );
			SendPPR( tp );
			break;
		case MCF:
			//infomsg( "recRetransmit_MCF_PPR_EnterState() retransmitting MCF\n" );
			SendMCF( tp );
			break;
	}

	Set( tp, &ST_recRetransmit_MCF_PPR, callerName );
}

static void	recRetransmit_MCF_PPR( T3x *tp, int type )
{
	switch( type )
	{
	case TIMER1: 
		infomsg( "[T30] recRetransmit_MCF_PPR Timer 1 <<<\n" );
        DCN_EnterState( tp, &RV_Remote_procedure_error );
		break;
	case T30_HDLCDATA_FCS_OK:
		recRetransmit_MCF_PPR_HandleResponse( tp );
		break;
	case T30_HDLCDATA_FCS_ERROR:
		msgNoArg( "recRetransmit_MCF_PPR() FCS error" );
		recRetransmit_MCF_PPR_DisconnectIfIs3rdTry( tp );
		break;
	case TX_HDLC_SIGEND:
		msgNoArg( "recRetransmit_MCF_PPR() MCF or PPR draussen" );
		recRetransmit_MCF_PPR_LeaveState( tp );
		//FAX1_SetTimer( tp, 6000 ); 
		break;
    default :
        //infomsg( "[T30] WaitForEOPMPS recFax2Mail type %d\n", type );
		OnUnexpectedType( tp, "recRetransmit_MCF_PPR", type );
    }
}

static void	recRetransmit_MCF_PPR_LeaveState( T3x *tp )
{
	const T3xState *	rs = tp->pRetransmit->returnState;

	if( rs == &ST_recFax )
	{
		recFax_EnterState( tp, CDS( "recRetransmit_MCF_PPR_LeaveState" ) );
	}
	else if( rs == &ST_recEndOfFax )
	{
		Set( tp, &ST_recEndOfFax, CDS( "recRetransmit_MCF_PPR_LeaveState" ) );
	}
	else
	{
		infomsg( "recRetransmit_MCF_PPR_LeaveState() error: invalid return state\n" );
		DCN_EnterState_Unspecified( tp );
	}
}

static int recRetransmit_MCF_PPR_DisconnectIfIs3rdTry( T3x *tp )
{
	int bIsNot3rdTry	= SM_Tries_DisconnectIfIsThird( tp, &RV_Remote_procedure_error );
	SM_Tries_Inc( tp );

	if( bIsNot3rdTry )
	{
		t30rxHDLCinit( tp );
		FAX1_SetTimer( tp, 6000 ); 
		return 1;
	}
	else
	{
		return 0;
	}
}


static void recRetransmit_MCF_PPR_HandleResponse( T3x *tp )
{
	const unsigned char fcf	= GetFacsimileControlField( tp );		// facsimile control field of HDLC structure

	switch( fcf )
	{
		case PPS: 
		case PPS0: 
			recRetransmit_MCF_PPR_LeaveState( tp );
			break;

		case DCN:
		case DCN0:
			OnReceivingDCN( tp );
			break;

		default:
			infomsg( "[T30] HDLC Command recRetransmit_MCF_PPR_HandleResponse 0x%02x ??? <<<\n", fcf );
			break;
	}
}

/***************  Retransmission States END **************/
/***********************************************************/

static void SendRTN_EnterState( T3x *tp )
{
	FAX1_SetTimer( tp, 2000 );	
	Set( tp, &ST_SendRTN_InState, CDS( "SendRTN_EnterState" ) );

}


static void SendRTN_InState( T3x *tp, int type )
{
	switch( type )
	{
		case TIMER1: 
			infomsg( "[T30] SendRTN_InState Timer 1 <<<\n" );
			DCN_EnterState_Unspecified( tp );
			break;
		case TX_HDLC_SIGEND:
			msgNoArg( "RTN draussen\n" );
			FAX1_ResetTimer( tp );
			RxHDLC_On( tp, CDS( "SendRTN_InState, TX_HDLC_SIGEND" ) );

			SendRTN_LeaveState( tp );
			break;
		default :
			//infomsg( "[T30] SendRTN_InState type %d\n", type );
			OnUnexpectedType( tp, "SendRTN_InState", type );
    }
}

static void SendRTN_LeaveState( T3x *tp )
{
	FAX1_ResetTimer( tp );
	Set( tp, &ST_recWaitForDCS, CDS( "SendRTN_LeaveState" ) );
		

}
/* Nach ECM Daten HDLC empfangen PPS/DCN CTC/EOR ?? */
static void MPS_EOP_HandleResponse_ECM( T3x *tp )
{
	unsigned char fcf1	= GetFacsimileControlField( tp );

    tp->pRxECM->CTRgesendet		= 0;

    switch( fcf1 )
    {
        case EOR:
            HandleEOR(tp);
            break;
        case CTC:   // Continue to correct
            HandleCTC(tp);
            break;
		case PPS:
			HandlePPS(tp);
			break;
		case DCN:
		case DCN0:
			OnReceivingDCN( tp );
			break;
		default:
            infomsg( "[T30] HDLC Command MPS_EOP_HandleResponse_ECM 0x%02x ??? <<<\n", fcf1 );
            break;
    }
}

/* PPR gesendet wie geht es weiter ? */
static void MPS_EOP_OnHDLCSent( T3x *tp )
{
	SRxECM * e	= tp->pRxECM;
	infomsg( "MPS_EOP_OnHDLCSent() no error numConseqAnsweredPPRs %d\n", e->numConseqAnsweredPPRs );

    if ((e->numConseqAnsweredPPRs%4 != 0) || (e->numConseqAnsweredPPRs == 0) || (e->CTRgesendet == 1)) {
        if( tp->MorePages ) {
            infomsg( "[T30] WaitForMPS_EOP ---> next Page\n" );
			recFax_EnterState( tp, CDS( "recWaitForMPS_EOP(), TX_HDLC_SIGEND if" ) );
        }
        else {   
            infomsg( "[T30] WaitForMPS_EOP ---> end\n" );
            recEndOfFax_EnterState(tp);
        }
    }
    else {
        RxHDLC_On( tp, CDS( "recWaitForMPS_EOP(), TX_HDLC_SIGEND" ) );
        FAX1_SetTimer( tp, 6000 ); // warte auf CTC oder EOR oder DCN
    }
}


static void HandleEOP(T3x *tp) {
    SFFpageHeader( tp, 1 ); // SFF Dokument Abschliessen
    infomsg( "[T30] WaitForEOPMPS EOP FAX done\n" );
    tp->MorePages = 0;

}

static void HandleMPS(T3x *tp) {
	SetLineValid( tp, 0, CDS( "HandleMPS" ) );
    tp->MorePages = 1;
    SFFpageHeader( tp, 0 ); // SFF neue Seite
}

static void HandleDCS(T3x *tp) 
{
	//msgNoArg( "HandleDCS()" );
	
	int bRemoteCapsOK	= ModiMerken_RemoteCapabilities( tp, GetAdrOfFacsInfoField( tp ) );
	
	if( !bRemoteCapsOK )
	{
		msgNoArg( "HandleDCS() error remote caps not supported" );
		DCN_EnterState( tp, &RV_No_supported_transfer_mode );
		return;
	}

	ModiMerken_FinalCapabilities_Callee( tp );

	{
		DumpRemoteCaps( 1, tp );		// dcs = 1
		FAX1_SetTimer( tp, 5000 ); 
		FAX3_ResetTimer( tp ); 
		setRxModemParameters( tp, 1 );
		Set( tp, &ST_recTrainTCF, CDS( "recWaitForDCS" ) );

	}
	
}

static void HandleDTC(T3x *tp) 
{
	//msgNoArg( "HandleDCS()" );
	msgNoArg( "HandleDTC() error: The internal fax is only a receiver\n" );
	DCN_EnterState( tp, &RV_Protocol_error_layer1 );

}

static void HandleCTC(T3x *tp)
{
	SRxECM * e	= tp->pRxECM;
    infomsg("[T30] CTC \n");
    FAX1_ResetTimer( tp ); 
	SendOneHDLCCmd(	txHDLC_CTR, tp );
	e->CTRgesendet	= 1;
	tp->remoteCaps.maxSpeed	= ( *(tp->rxhdlc.buff + 4) & 0x3c ) >> 2;	 /*b11,12,13,14 */
    //setRxModemParameters( tp, 0 ); // rxModem anschalten
	PPS_SM_EventHandler( tp->pRxPpsStateMachine, ID_FALLBACK );
}


static void HandleEOR(T3x *tp) {
   	SRxECM * e	= tp->pRxECM;
	infomsg("[T30] HandleEOR \n");
    FAX1_ResetTimer( tp ); 
	SendOneHDLCCmd( txHDLC_ERR, tp );	// response for end of retransmission 
    e->numConseqAnsweredPPRs = 0;
    e->PPScmd = tp->rxhdlc.buff[3] & 0x0ff;
	PPS_SM_EventHandler( tp->pRxPpsStateMachine, ID_EOR );
    switch( e->PPScmd )
    {
        case PPS_NULL:  // partial page
            infomsg( "[T30] HandleEOR() EOR_NULL\n" );
            tp->MorePages = 1;
            break;
        case EOM:       // Übertragungsende todo co
            infomsg( "[T30] HandleEOR() EOM\n" );
            tp->MorePages = 0;
        case MPS:      
            infomsg( "[T30] HandleEOR() EOR_MPS\n" );
            tp->MorePages = 1;
            //tp->lineValid = 0; // todo co
			SetLineValid( tp, 0, CDS( "HandleEOR, MPS" ) );

            SFFpageHeader( tp, 0);
            break;
        case EOP: // end of page
            infomsg( "[T30] HandleEOR() EOR_EOP\n" );
            SFFpageHeader( tp, 1 ); // SFF Dokument abschliessen
            tp->MorePages = 0;
            break;
        default:
            infomsg( "[T30] HandleEOR EOPcommand %d ??? <<<\n", e->PPScmd );
            break;
    }
    ECMvalidateErrData( tp );
	Set( tp, &ST_recECMDecodeERR, CDS( "HandleEOR" ) );	// neuer state für ecm-decodierung
    
	e->ecmDec = 1;
}


static void HandlePPS(T3x *tp) {
   	SRxECM *			e	= tp->pRxECM;
	PPS_Statemachine *	pps	= tp->pRxPpsStateMachine;

	//msgNoArg( "HandlePPS() no error" );
    FAX1_ResetTimer( tp ); 
    e->PPScmd = Get2ndFacsimileControlField( tp );

    if (e->numConseqAnsweredPPRs == 0)
	{
        e->reqFrames = REVBYTE[tp->rxhdlc.buff[6] & 0x0ff] + 1; 
	}

    if( ECMnumData( tp) != e->reqFrames) 
    {
		PPS_SM_EventHandlerFCF( pps, PPR );
#if ACTIVATE_MESSAGES
		PrintRxBlockInfo( tp );
#endif
        e->numConseqAnsweredPPRs++;
        infomsg("HandlePPS() numConseqAnsweredPPRs: %d\n",e->numConseqAnsweredPPRs);
        tp->MorePages = 1;
		SendPPR( tp );
		return;			
    }
	else
	{
		PPS_SM_EventHandlerFCF( pps, e->PPScmd );
#if ACTIVATE_MESSAGES
		PrintRxBlockInfo( tp );
#endif
	}
    e->RNRsend = 0;
    if (ECMnumDataGen(tp) > MAX_TODO)
	{
		//infomsg( "HandlePPS() no error RNR\n" );
		SendOneHDLCCmd( txHDLC_RNR, tp ); // receiver not ready 
        e->RNRsend = 1;
    }

	e->blockIdx++;

	Set( tp, &ST_recECMDecode, CDS( "HandlePPS" ) );// neuer state für ecm-decodierung

	e->ecmDec = 1;
	//infomsg( "HandlePPS() e->ecmDec = 1\n" );
}



/*=====================================================================*\
 * Additional state for ECM Decoding
\*=====================================================================*/
static void	recECMDecode( T3x *tp, int type )
{
   	SRxECM * e	= tp->pRxECM;

    switch( type )
    {
        case TIMER1: // timer set for RNR/ kein RR nach RNR
            infomsg( "[T30] recECMDecode Timer 1 <<<\n");
            DCN_EnterState_Unspecified( tp );
            break;
        case T30_RX_ECM:
            ECMgenData(tp);
            if (ECMgenData(tp) || e->RNRsend == 1){
                return;
            }
            infomsg( "[T30] recECMDecode T30_RX_ECM 1 <<<\n" );
			ECMSendMCF(tp);
			break;
		case T30_HDLCDATA_FCS_OK:
		case T30_HDLCDATA_FCS_ERROR:
			recECMDecode_HandleResponse( tp );
            break;
        case TX_HDLC_SIGEND:
            if(e->RNRsend == 1)  return;
            infomsg("[T30] recECMDecode TX_HDLC_SIGEND \n");

			if( e->bEOMReceived )
			{
				infomsg( "recECMDecode() no error TX_HDLC_SIGEND\n" );
				SetAndCall( tp, &ST_recFax2Mail, 0, CDS( "recECMDecode" ) );
				e->bEOMReceived	= 0;
				return;
			}
            if( tp->MorePages )
            {
                infomsg( "[T30] recECMDecode ---> next Page\n" );
				recFax_EnterState( tp, CDS( "recECMDecode" ) );
			}
            else {
                recEndOfFax_EnterState(tp); 
            }
            break;
        default :
            //infomsg( "[T30] recECMDecode recFax2Mail type %d\n", type );
			OnUnexpectedType( tp, "recECMDecode", type );

			break;
    }
}

static void recECMDecode_HandleResponse( T3x *tp )
{
   	SRxECM * e	= tp->pRxECM;

	switch( GetFacsimileControlField( tp ) )
	{
	case TSI:
	case TSI0:
		KennungMerken( tp, tp->rxhdlc.buff + 3 );
		break;
	case DCS:
	case DCS0:
		HandleDCS( tp );
		break;
	case RR:
       if (ECMnumDataGen(tp) > MAX_TODO) 
		//infomsg( "recECMDecode() no error always send RNR" );
		{

			SendOneHDLCCmd( txHDLC_RNR, tp );// receiver not ready 
            e->RNRsend = 1;
        }
        e->RNRsend = 0;
		break;
	//case PPS:
	//	SendMCF( tp );
	//	break;
	case DCN:
	case DCN0:
		OnReceivingDCN( tp );
		break;
	default:
		infomsg( "recECMDecode_HandleResponse() >>> HDLC Command 0x%02x ??? <<<\n", tp->rxhdlc.buff[2]);
		infomsg( "recECMDecode() error\n" );
		break;
	}
}

/*=====================================================================*\
 * Additional state for ECM Decoding after EOR/ERR
 \*=====================================================================*/
static void	recECMDecodeERR( T3x *tp, int type ) 
{
    switch( type )
    {
        case TIMER1: // timer set for RNR/ kein RR nach RNR
            infomsg( "[T30] recECMDecodeERR Timer 1 <<<\n" );
			DCN_EnterState( tp, &RV_Remote_procedure_error );
            break;
        case T30_RX_ECM:
            ECMgenData(tp);
            if (ECMgenData(tp)){
                return;
            }           
			tp->pRxECM->ecmDec	= 0;
            if( tp->MorePages )
            {
                infomsg( "[T30] recECMDecodeERR ---> next Page\n" );
				recFax_EnterState( tp, CDS( "recECMDecodeERR" ) );
            }
            else {
                recEndOfFax_EnterState(tp); 
            }
            infomsg( "[T30] recECMDecodeERR T30_RX_ECM 1 <<<\n" );
           break;
        case TX_HDLC_SIGEND:
            infomsg("[T30] recECMDecodeERR TX_HDLC_SIGEND \n");
           break;
        default :
            infomsg( "[T30] recECMDecodeERR recFax2Mail type %d\n", type );
			OnUnexpectedType( tp, "recECMDecodeERR", type );
    }
}


static void SendMCF( T3x *tp )
{
	//msgNoArg( "SendMCF()" );

#if TEST_SEND_BAD_MCF
	{
		static int cnt	= 0;
		cnt++;

		if( cnt <= 2 )
		{
			infomsg( "SendMCF() no error tainted TEST_SEND_BAD_MCF\n" );
			//SendOneHDLCCmd( txHDLC_MCF0, tp );
			txHDLC_Preamble( tp );
			generateHDLCpacket( tp, CONTROL1, 0x05, NULL, 0 );
			txHDLC_SigEnd( tp );
			return;
		}
		else
		{

			SendOneHDLCCmd( txHDLC_MCF0, tp );
			return;
		}

	}
#endif

	tp->pRetransmit->hdlcCmdToBeRetransmitted	= MCF;
	
	SendOneHDLCCmd( txHDLC_MCF0, tp );
}


static void SendPPR( T3x *tp )
{
	tp->pRetransmit->hdlcCmdToBeRetransmitted	= PPR;

	SendOneHDLCCmd( txHDLC_PPR, tp );	
}

static void SendCSI_DIS( T3x *tp )
{
	SendTwoHDLCCmds( txHDLC_CSI, txHDLC_DIS, tp );
}


static void SendRTN( T3x *tp )
{
	SendOneHDLCCmd( txHDLC_RTN0, tp );
}


static void SendCFR( T3x *tp )
{
	SendOneHDLCCmd( txHDLC_CFR, tp );
}

static void SendFTT0( T3x *tp )
{
	SendOneHDLCCmd( txHDLC_FTT0, tp );
}


static void ECMSendMCF(T3x *tp) {
    // ready --> send MCF
   	SRxECM * e	= tp->pRxECM;

	SendMCF( tp );
    e->ecmDec = 0;
	//infomsg( "ECMSendMCF() e->ecmDec = 0\n" );
	msgNoArg( "ECMSendMCF()" );

    e->numConseqAnsweredPPRs = 0;
    // next state
    switch( e->PPScmd )
    {
        case PPS_NULL:  // partial page
            infomsg( "[T30] ECMSendMCF() PPS_NULL\n" );
            tp->MorePages = 1;
            break;
        case EOM:       // Übertragungsende todo co
            infomsg( "[T30] ECMSendMCF() EOM\n" );
			// by Peter for Telegra	oecm-016
			e->bEOMReceived	= 1;
			tp->MorePages = 1;
			SetLineValid( tp, 0, CDS( "ECMSendMCF, MPS" ) );
			SFFpageHeader( tp, 0);
			SECM_PC_RegisterLastPartialPageOfPage( tp->pEcmPageCounter );
			break;
        case MPS:      
            infomsg( "[T30] ECMSendMCF() PPS_MPS\n" );
            tp->MorePages = 1;
			SetLineValid( tp, 0, CDS( "ECMSendMCF, MPS" ) );
            SFFpageHeader( tp, 0);
			SECM_PC_RegisterLastPartialPageOfPage( tp->pEcmPageCounter );
            break;
        case EOP: // end of page
            infomsg( "[T30] EOP\n" );
            SFFpageHeader( tp, 1 ); // SFF Dokument abschliessen
            tp->MorePages = 0;
			SECM_PC_RegisterLastPartialPageOfPage( tp->pEcmPageCounter );
            break;
        default:
            infomsg( "[T30] recECMDecode PPScommand:%d ??? <<<\n", e->PPScmd);
            break;
    }

	//if( !e->bEOMReceived )
	//{
	//	SendMCF( tp );
	//}

	SECM_PC_IncNumOfECMPages( tp->pEcmPageCounter );

	//ECMresetdata( tp, tp->pCsff, e->PPScmd == MPS ? 0 : 1 ); // todo co
}


/*=====================================================================*\
\*=====================================================================*/

static void recEndOfFax_EnterState(T3x *tp)        
{
    RxHDLC_On( tp, CDS( "recECMDecode" ) );
    FAX1_SetTimer( tp, 6000 );
    Set( tp, &ST_recEndOfFax, CDS( "recECMDecode" ) );	// DCN abwarten und Ende
}


static void	recEndOfFax		( T3x *tp, int type )
{
    switch( type )
    {
        case TIMER1: 
            //infomsg( "[T30] recEndOfFax Timer1 <<<\n" );
            msgNoArg( "[T30] recEndOfFax Timer1 <<<\n" );
			DCN_EnterState( tp, &RV_Remote_procedure_error );
            break;
        case T30_HDLCDATA_FCS_OK:
        case T30_HDLCDATA_FCS_ERROR:
            switch( GetFacsimileControlField( tp ) )
            {
                case DCN: // DCN_Send
                    FAX1_ResetTimer( tp);
                    infomsg("[T30] recEndofFax DCN \n");
					RV_EventHandler( tp->pRvStateMachine, &EV_expectedDCN );
                    break;
				case PPS:
				case PPS0:
					recRetransmit_MCF_PPR_EnterState( tp, &ST_recEndOfFax, CDS( "recEndOfFax" ) );
					break;
				case MPS0:
				case MPS:
					recRetransmit_MCF_PPR_EnterState( tp, &ST_recEndOfFax, CDS( "recEndOfFax" ) );
					break;
				case EOP0:
				case EOP:
					recRetransmit_MCF_PPR_EnterState( tp, &ST_recEndOfFax, CDS( "recEndOfFax" ) );
					break;
				default:
					infomsg( ">>> recEndofFax HDLC Command 0x%02x ??? <<<\n", tp->rxhdlc.buff[2]);
					break;
            }
            break;
        case TX_HDLC_SIGEND:
            RxHDLC_On( tp, CDS( "recEndOfFax, TX_HDLC_SIGEND" ) );
			msgNoArg( "recEndOfFax() FAX1_SetTimer( tp, 6000 )" );
            FAX1_SetTimer( tp, 6000 ); 
            break;
		default:
			OnUnexpectedType( tp, "recEndOfFax", type );
			break;
    }
}


static void RxModemSet( RxModem * p, int rxBitRate, const unsigned char *	name )
{
	p->rxBitRate	= rxBitRate;
	p->name			= name;
}

		
/*=====================================================================*\
  \*=====================================================================*/
static	void	setRxModemParameters	( T3x *tp, int TCFtraining )
{

    switch( tp->remoteCaps.maxSpeed )
    {
        //- V.17 -------------------------------------------------------------
        case nB14400 :
            infomsg( "--- SETBAUD 14400 V.17\n" );
            rxV17init( tp, _BAUD_T14400 );

			RxMODEM_Set( tp, rxV17, CDS( "rxV17, setRxModemParameters(), nB14400" ) );

            tp->maxBytesPerLine = MAX_BYTES_PER_LINE_14400;
			//tp->rxBitRate		= 14400;
			RxModemSet( tp->pRxModem, 14400, "V.17 14400 bit/s" );
            //tp->TCFtrainZeroes = 2700;
            //tp->t38ModemDataType  = t30_data_v17_14400;
            //tp->t38ModemTraining  = t30_ind_v17_14400_short_training;
            break;

        case nB12000 :
            infomsg( "--- SETBAUD 12000 V.17\n" );
            rxV17init( tp, _BAUD_T12000 );
			RxMODEM_Set( tp, rxV17, CDS( "rxV17, setRxModemParameters(), nB12000" ) );

			//tp->rxBitRate		= 12000;
 			RxModemSet( tp->pRxModem, 12000, "V.17 12000 bit/s" );
            tp->maxBytesPerLine = MAX_BYTES_PER_LINE_12000;
            //tp->TCFtrainZeroes = 2250; // 400 entsricht ~ 600 800 ~ 2500
            //tp->t38ModemDataType  = t30_data_v17_12000;
            //tp->t38ModemTraining  = t30_ind_v17_12000_short_training;
            break;

        case tB9600 :
            infomsg( "--- SETBAUD 9600 V.17\n" );
            rxV17init( tp, _BAUD_T9600 );
			RxMODEM_Set( tp, rxV17, CDS( "rxV17, setRxModemParameters(), tB9600" ) );

			//tp->rxBitRate		= 9600;
 			RxModemSet( tp->pRxModem, 9600, "V.17 9600 bit/s" );
            tp->maxBytesPerLine = MAX_BYTES_PER_LINE_9600;
            //tp->TCFtrainZeroes = 1600;
            //tp->t38ModemDataType  = t30_data_v17_9600;
            //tp->t38ModemTraining  = t30_ind_v17_9600_short_training;
            break;

        case tB7200 :
            infomsg( "--- SETBAUD 7200 V.17\n" );
            rxV17init( tp, _BAUD_T7200 );
			RxMODEM_Set( tp, rxV17, CDS( "rxV17, setRxModemParameters(), tB9600" ) );

			//tp->rxBitRate		= 7200;
 			RxModemSet( tp->pRxModem, 7200, "V.17 7200 bit/s" );
            tp->maxBytesPerLine = MAX_BYTES_PER_LINE_7200;
            //tp->TCFtrainZeroes = 1350;
            //tp->t38ModemDataType  = t30_data_v17_7200;
            //tp->t38ModemTraining  = t30_ind_v17_7200_short_training;
            break;

            //- V.29 -------------------------------------------------------------
        default:
            infomsg( "--- SETBaud ??? 0x%x --> 9600 V.29\n", tp->remoteCaps.maxSpeed );
        case nB9600 :
            infomsg( "--- SETBAUD 9600 V.29\n" );
            rxV29init( tp, 1 );
			RxMODEM_Set( tp, rx9600, CDS( "rx9600 setRxModemParameters(), nB9600" ) );

			//tp->rxBitRate		= 9600;
 			RxModemSet( tp->pRxModem, 9600, "V.29 7200 bit/s" );
            tp->maxBytesPerLine = 15700;
            //tp->TCFtrainZeroes = 1600;
            //tp->t38ModemDataType  = t30_data_v29_9600;
            //tp->t38ModemTraining  = t30_ind_v29_9600_training;
            break;

        case nB7200 :
            infomsg( "--- SETBAUD 7200 V.29\n" );
            rxV29init( tp, 0 );
			RxMODEM_Set( tp, rx9600, CDS( "rx9600 setRxModemParameters(), nB7200" ) );

			//tp->rxBitRate		= 9600;
			RxModemSet( tp->pRxModem, 9600, "V.29 7200 bit/s, but required: V.29 7200" );
            tp->maxBytesPerLine = MAX_BYTES_PER_LINE_7200;
            //tp->TCFtrainZeroes = 1350;
            //tp->t38ModemDataType = t30_data_v29_7200;
            //tp->t38ModemTraining = t30_ind_v29_7200_training;
            break;

        case nB4800:
            infomsg( "--- SETBAUD 4800 V.27ter\n" );
            rx4800init( tp );

            //tp->rxMODEM = rx4800;	// orig
			RxMODEM_Set( tp, rx4800, CDS( "rx4800, setRxModemParameters(), rx4800" ) );

			RxModemSet( tp->pRxModem, 4800, "V.27 4800 bit/s" );

            tp->maxBytesPerLine = 7840;
            break;

#if 0
        case nB14400V33 :
            debug_KS( tp->bKanal, "SETBAUD 14400\n" );
            tp->SetActualBaud = SetModem14400;
            tp->maxBytesPerLine = 23560;
            if( !tp->useV34 ) NCPDsetBaudRate( tp->bKanal, 14400 );
            break;
        case nB12000V33 :
            debug_KS( tp->bKanal, "SETBAUD 12000\n" );
            tp->SetActualBaud = SetModem12000;
            tp->maxBytesPerLine = 19630;
            if( !tp->useV34 ) NCPDsetBaudRate( tp->bKanal, 12000 );
            break;
        case nB4800 :
            debug_KS( tp->bKanal, "SETBAUD 4800\n" );
            tp->SetActualBaud = SetModem4800;
            tp->maxBytesPerLine = 7840;
            if( !tp->useV34 ) NCPDsetBaudRate( tp->bKanal, 4800 );
            break;
       case nB4800 :
            debug_KS( tp->bKanal, "SETBAUD 4800\n" );
            tp->SetActualBaud = SetModem4800;
            tp->maxBytesPerLine = 7840;
            if( !tp->useV34 ) NCPDsetBaudRate( tp->bKanal, 4800 );
            break;
        case nB2400 :
            debug_KS( tp->bKanal, "SETBAUD 2400\n" );
            tp->SetActualBaud = SetModem2400;
            tp->maxBytesPerLine = 3910;
            if( !tp->useV34 ) NCPDsetBaudRate( tp->bKanal, 2400 );
            break;
#endif
    }
    tp->TRAIN_TCF	= TCFtraining ? 1 : 0;
    tp->TRAIN_PHASE = 0;
    tp->RX_TRAIN_OK = 0;
    //tp->t38CommandSended = 0;
    tp->OutBits = tp->OutByte = 0;

    //infomsg( "tp->maxBytesPerLine %d sizeof( tp->LineBuff ) %d\n", tp->maxBytesPerLine,  sizeof( tp->LineBuff ) );
    if( tp->maxBytesPerLine > sizeof( tp->LineBuff ) )
    {
        infomsg( "setRxModemParameters(): error tp->maxBytesPerLine > sizeof( tp->LineBuff ) \n" );
    }
}

#if 0
static int DisconnectIfPageErroneous( T3x * tp )
{
	int ret	= 0;
//infomsg( "DisconnectIfPageErroneous() error:disconnect, corrupted lines %d, threshold %d \n", 
//	tp->numErrsInPage, tp->numErrsInPageThreshold );
	if( tp->numErrsInPage > tp->numErrsInPageThreshold )
	{
		infomsg( "DisconnectIfPageErroneous() error:disconnect, corrupted lines %d, threshold %d \n", 
			tp->numErrsInPage, tp->numErrsInPageThreshold );

		DCN_EnterState_Unspecified( tp );
		ret	= 1;
	}
	else
	{
		ret	= 0;
	}

	tp->numErrsInPage	= 0;

	return ret;
}
#endif
static int BTooManyErrorsInReceivedFax( T3x * tp )
{
	int	maxCum			= 0;
	int	bTooManyErrors	= 0;

	if( tp->remoteCaps.fine )
	{
		maxCum	= 12;
	}
	else
	{
		maxCum	= 6;
	}

	//infomsg( "BTooManyErrorsInReceivedFax() cumErrs %d numErrsInPage %d maxCum %d\n", tp->cumErrs, tp->numErrsInPage, maxCum );

	bTooManyErrors	= ( /*tp->carrierLost ||*/
		( tp->cumErrs > maxCum ) ||
		//tp->numErrs > tp->actLine / 10 ? 0 : 1 );	// orig
		( tp->numErrs > ( tp->actLine / 10) ) );

	if( bTooManyErrors )
	{
		infomsg( "BTooManyErrorsInReceivedFax errors numErrs %d cumErrs %d actLine %d\n", tp->numErrs, tp->cumErrs, tp->actLine );
		infomsg( "BTooManyErrorsInReceivedFax errors maxCum %d tp->actLine %d \n", maxCum, tp->actLine );
	}

	if( bTooManyErrors )
	{
		tp->numBadPages++;
	}

	return bTooManyErrors;
}

static void	SECM_PC_RegisterLastPartialPageOfPage( SECMPageCounter * c )
{
	//infomsg( "SECM_PC_RegisterLastPartialPageOfPage() " );
	c->bLastPPOfPageRegistered	= 1;
}

static void	SECM_PC_IncNumOfECMPages( SECMPageCounter * c )
{
	if( c->bLastPPOfPageRegistered )
	{
		c->bLastPPOfPageRegistered	= 0;
		c->numReceivedPages++;
	}
	//infomsg( "SECM_PC_IncNumOfECMPages numReceivedPages %d\n", c->numReceivedPages );
}


#if ACTIVATE_MESSAGES
static void PrintRxBlockInfo( T3x *tp )
{
/*--- 	const SRxECM *				e			= tp->pRxECM; ---*/
	const unsigned char *		modemName	= tp->pRxModem->name;
	void *						pps			= tp->pRxPpsStateMachine;
	const PPS_StateVars *		v			= PPS_SM_GetStateVars( pps );

	if( !modemName )
	{
		modemName	= "no modem ";
	}

	infomsg( "***************   " );
	infomsg( "msgCnt %d pageIdx %d blockIdx %d nPPRSentInBlock %d nFallbacks %d ", 
		v->msgCnt, v->pageIdx, v->blockIdxInPage, v->nReceivedPPRInBlock, v->nFallbacks );
	infomsg( modemName );
	infomsg( " ********************\n" );

	PPS_SM_IncMsgCnt( pps );
}
#endif
