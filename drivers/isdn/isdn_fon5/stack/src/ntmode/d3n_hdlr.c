/*---------------------------------------------------------------------------*\
 * $Id: d3n_hdlr.c 1.39 2006/10/16 17:09:47Z strevisany Exp $
 * $Log: d3n_hdlr.c $
 * Revision 1.39  2006/10/16 17:09:47Z  strevisany
 * Revision 1.38  2006/05/30 10:12:38Z  strevisany
 * - Sourceabgleich
 * Revision 1.37  2006/03/29 13:04:59Z  strevisany
 * - Notify-IE's hoch reichen
 * Revision 1.36  2006/02/16 18:00:39Z  strevisany
 * - CF fuer NT-Mode geht
 * Revision 1.35  2006/01/30 16:18:49Z  strevisany
 * Revision 1.34  2005/12/14 11:45:11Z  strevisany
 * Revision 1.33  2005/12/13 15:36:06Z  strevisany
 * Revision 1.32  2005/12/05 16:48:42Z  strevisany
 * Revision 1.31  2005/09/23 14:19:12Z  strevisany
 * Revision 1.30  2005/09/01 10:02:22Z  strevisany
 * - Bei Setups an NT-Geräte kann der B-Kanal mehrfach genutzt werden
 *   Erkennung an 1. CallingSubaddressbyte < 0x40
 * - D2-Handle wird jetzt in 1. Subaddressbyte eingeodert -> Subadressuebermittlung weiter moeglich
 * Revision 1.29  2005/08/26 10:15:25Z  strevisany
 * Revision 1.28  2005/08/19 07:32:55Z  strevisany
 * Revision 1.27  2005/08/05 15:12:13Z  strevisany
 * Revision 1.26  2005/08/05 15:08:53Z  strevisany
 * Revision 1.25  2005/08/04 20:24:28Z  strevisany
 * Revision 1.24  2005/08/03 08:26:14Z  strevisany
 * Revision 1.23  2005/07/04 09:45:00Z  strevisany
 * Revision 1.21  2005/06/22 09:33:57Z  strevisany
 * Revision 1.20  2005/06/21 13:53:45Z  strevisany
 * Revision 1.19  2005/06/13 14:46:48Z  strevisany
 * Revision 1.18  2005/06/07 12:35:54Z  strevisany
 * Revision 1.17  2005/05/30 13:25:59Z  strevisany
 * Revision 1.16  2005/05/25 08:44:21Z  strevisany
 * Revision 1.15  2005/05/18 13:32:46Z  strevisany
 * Revision 1.14  2005/04/28 16:53:52Z  strevisany
 * Revision 1.13  2005/04/25 07:15:24Z  strevisany
 * Revision 1.9  2005/03/18 08:10:20Z  strevisany
 * Revision 1.6  2005/03/04 13:52:10Z  klinde
 * bei ankommendem D3_SETUP richtige Channel Info nach oben schicken
 * Revision 1.5  2005/03/03 10:56:44Z  klinde
 * NT-Mode Weiterentwicklung
 * Revision 1.4  2005/02/22 09:13:30Z  MPlein
 * -HJO/MP: NT-MODE
 * Revision 1.3  2005/02/10 13:42:22Z  MPlein
 * -MP:Warnings
\*---------------------------------------------------------------------------*/
#if defined(__KERNEL__)
#include "linux/kernel.h"
#endif/*--- #if defined(__KERNEL__) ---*/
#include "basetype.h"
#include "d3n_debug.h"
#include "ext.h"
#include "d2l.h"
#include "d3n_const.h"
#include "d3n_send.h"
#include "d3n_timer.h"
#include "d3n_bchannel.h"
#include "d3n_ressource.h"
#include "d3n_interface.h"
#include "d3n_handler.h"
#include "d3n_cause.h"
#include "d3n_capiinterface.h"
#include "mem_sub.h"
#include "d2l_sysi.h"
#include "d2l_d3.h"
#include "d3n_cr.h"
#include "d3n_facility.h"
#include "cip.h"

#if defined(CCBS_NT)
#include"d3n_fac_ccbs.h"
#endif

#if !defined(KILL_NT_MODE)

/*---------------------------------------------------------------------------*/
#define    TRC(a,b)         D_PRINTF(DEBUG_ID_D3, DEBUG_SUBID_D3N_HANDLER, a, b)

/*---------------------------------------------------------------------------*/
D3N_Error D3N_State_Dummy(D3N_CallData_t *Call __attribute__((unused)), D3N_EventData_t *Event __attribute__((unused)))
{
    TRC(DL_ERR, ("Event(%s) in unhandled global state(%d)\n",
            Name_D3N_Events_t(Event->event), Call->state) );
    return D3NERR_unhandled_state;
}
D3N_Error D3N_State_0(D3N_CallData_t *Call, D3N_EventData_t *Event);
D3N_Error D3N_State_1(D3N_CallData_t *Call, D3N_EventData_t *Event);
D3N_Error D3N_State_2(D3N_CallData_t *Call, D3N_EventData_t *Event);
D3N_Error D3N_State_3(D3N_CallData_t *Call, D3N_EventData_t *Event);
D3N_Error D3N_State_4(D3N_CallData_t *Call, D3N_EventData_t *Event);
D3N_Error D3N_State_6(D3N_CallData_t *Call, D3N_EventData_t *Event);
D3N_Error D3N_State_7(D3N_CallData_t *Call, D3N_EventData_t *Event);
D3N_Error D3N_State_8(D3N_CallData_t *Call, D3N_EventData_t *Event);
D3N_Error D3N_State_9(D3N_CallData_t *Call, D3N_EventData_t *Event);
D3N_Error D3N_State_10(D3N_CallData_t *Call, D3N_EventData_t *Event);
D3N_Error D3N_State_11(D3N_CallData_t *Call, D3N_EventData_t *Event);
D3N_Error D3N_State_12(D3N_CallData_t *Call, D3N_EventData_t *Event);
D3N_Error D3N_State_15(D3N_CallData_t *Call, D3N_EventData_t *Event);
D3N_Error D3N_State_17(D3N_CallData_t *Call, D3N_EventData_t *Event);
D3N_Error D3N_State_19(D3N_CallData_t *Call, D3N_EventData_t *Event);
D3N_Error D3N_State_22(D3N_CallData_t *Call, D3N_EventData_t *Event);
D3N_Error D3N_State_25(D3N_CallData_t *Call, D3N_EventData_t *Event);

/*---------------------------------------------------------------------------*/
/* Tabelle der Global-Call States */
D3N_Error (*GlobalStateCallback[CSN_NUM_STATES])(D3N_CallData_t *Call, D3N_EventData_t *Event) = 
{
    D3N_State_0, 
    D3N_State_1,
    D3N_State_2,
    D3N_State_3,
    D3N_State_4,
    D3N_State_Dummy, /*5*/
    D3N_State_6,
    D3N_State_7,
    D3N_State_8,
    D3N_State_9,
    D3N_State_10,
    D3N_State_11,
    D3N_State_12,
    D3N_State_Dummy, /*13*/
    D3N_State_Dummy, /*14*/
    D3N_State_15,
    D3N_State_Dummy, /*16*/
    D3N_State_17,
    D3N_State_Dummy, /*18*/
    D3N_State_19,
    D3N_State_Dummy, /*20*/
    D3N_State_Dummy, /*21*/
    D3N_State_22,
    D3N_State_Dummy, /*23*/
    D3N_State_Dummy, /*24*/
    D3N_State_25
};

/*---------------------------------------------------------------------------*/
D3N_Error D3N_State_DummyI(D3N_CallData_t *Call __attribute__((unused)), D3N_EventData_t *Event __attribute__((unused)))
{
    TRC(DL_ERR, ("Event(%s) in unhandled individual state(%d)\n",
            Name_D3N_Events_t(Event->event), Call->state) );
    return D3NERR_unhandled_state;
}
D3N_Error D3N_State_0I(D3N_CallData_t *Call, D3N_EventData_t *Event);
D3N_Error D3N_State_7I(D3N_CallData_t *Call, D3N_EventData_t *Event);
D3N_Error D3N_State_8I(D3N_CallData_t *Call, D3N_EventData_t *Event);
D3N_Error D3N_State_9I(D3N_CallData_t *Call, D3N_EventData_t *Event);
D3N_Error D3N_State_19I(D3N_CallData_t *Call, D3N_EventData_t *Event);
D3N_Error D3N_State_25I(D3N_CallData_t *Call, D3N_EventData_t *Event);


/* Tabelle der Individual-Call States */
D3N_Error (*IndividualStateCallback[CSN_NUM_STATES])(D3N_CallData_t *Call, D3N_EventData_t *Event) = 
{
    D3N_State_0I, 
    D3N_State_DummyI, /*1*/
    D3N_State_DummyI, /*2*/
    D3N_State_DummyI, /*3*/
    D3N_State_DummyI, /*4*/
    D3N_State_DummyI, /*5*/
    D3N_State_DummyI, /*6*/
    D3N_State_7I,
    D3N_State_8I,
    D3N_State_9I,
    D3N_State_DummyI, /*10*/
    D3N_State_DummyI, /*11*/
    D3N_State_DummyI, /*12*/
    D3N_State_DummyI, /*13*/
    D3N_State_DummyI, /*14*/
    D3N_State_DummyI, /*15*/
    D3N_State_DummyI, /*16*/
    D3N_State_DummyI, /*17*/
    D3N_State_DummyI, /*18*/
    D3N_State_19I,
    D3N_State_DummyI, /*20*/
    D3N_State_DummyI, /*21*/
    D3N_State_DummyI, /*22*/
    D3N_State_DummyI, /*23*/
    D3N_State_DummyI, /*24*/
    D3N_State_25I
};

/*---------------------------------------------------------------------------*\
 * Initialisierungen die nicht fehlschlagen können
\*---------------------------------------------------------------------------*/
void D3N_HandlerInit(void)
{
}
/*---------------------------------------------------------------------------*\
 * Initialisierungen mit Funktionen die Fehler liefern können
\*---------------------------------------------------------------------------*/
unsigned D3N_HandlerInit_phase2(void)
{
    return 0;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void D3N_HandlerExit(void)
{
}

//static unsigned ALLOC_COUNT = 0;
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
D3N_MSGDATA *alloc_d3msgdata(void)
{
    D3N_MSGDATA *data = (D3N_MSGDATA *)MEM_SubAlloc(NULL, sizeof(D3N_MSGDATA));
    assert(data != 0);
    if (data == 0) return 0;
    memset(data, 0, sizeof(D3N_MSGDATA));
    //TRC(DL_ERR, ("alloc_d3msgdata: mem(0x%p) count(%u)\n", data, ++ALLOC_COUNT) );
    return data;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void free_d3msgdata(D3N_MSGDATA *data)
{
    assert(data != 0);
    //TRC(DL_ERR, ("free_d3msgdata: mem(0x%p) count(%u)\n", data, --ALLOC_COUNT) );
    MEM_SubFree(NULL, data);
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned IsBroadcastSetupReq(D3N_CallData_t *Call)
{
    return (Call->d2handle & 0x00ffffffu) == BROADCAST_D2N_HANDLE;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned IsD3Message(D3N_EventData_t *Event)
{
    return ((Event->event & 0xFF00) == 0);
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned IsCallInfoDefinitelyIncomplete(D3N_CallData_t *Call __attribute__((unused)))
{
    /* wird im State Overlap Sending aufgerufen */
    /* wenn wir genug Infos hätten, hätten wir von Call Control schon Anweisung bekommen */
    return 1;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned OtherCesAbleToProceed(D3N_CallData_t *Call, D3N_CallData_t *CES)
{
    D3N_CallData_t *ICall;

    assert(Call->IndividualCallsList != 0);
    ICall = (D3N_CallData_t *)LI_Set(Call->IndividualCallsList, LI_FIRST);
    while (ICall != 0) {
        if ((ICall != CES) && (ICall->state != CSN_19_release_request)) {
            /* es gibt mindestens ein weiteres Gerät das nicht im Abbau State steht */
            return 1;
        }
        ICall = (D3N_CallData_t *)LI_Next(Call->IndividualCallsList);
    }
    return 0;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned AnyCesAbleToProceed(D3N_CallData_t *Call)
{
    return OtherCesAbleToProceed(Call, 0);
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void LogError(D3N_EventData_t *Event __attribute__((unused)))
{
    /* TODO: wohin damit ? */
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned MaxExceeded(D3N_CallData_t *Call __attribute__((unused)))
{
    /* TODO: Max CES, ist erstmal nicht begrenzt */
    return 0;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned AddInfoMessageToQueue(D3N_EventData_t *Event __attribute__((unused)))
{
    /* TODO: Info Message in Queue packen */
    return 0;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned DigitsContainedInCalledPartyNumberOrKeypadFacility(BYTE *CPN, BYTE *KEYPAD)
{
    if ((CPN != 0) && (CPN[0] == IET_CALLED_PARTY_NUMBER) && (CPN[1] >= 2))
        return 1;
    if ((KEYPAD != 0) && (KEYPAD[0] == IET_KEYPAD_FACILITY) && (KEYPAD[1] >= 1))
        return 1;
    return 0;
}       
/*---------------------------------------------------------------------------*\
  Cause merken mit Gewichtung der Causes nach ETS 300 102-1 §5.2.5.3
\*---------------------------------------------------------------------------*/
void SaveCause(D3N_CallData_t *Call, unsigned Cause)
{
    switch(Call->SavedCause) {
    case D3_UserBusy:
        /* oberste Priorität, nicht ändern */
        return;
    case D3_CallRejected:
        if (Cause == D3_UserBusy) break;
        return;
    case D3_NoChannelAvailable:
        if ((Cause == D3_UserBusy) || (Cause == D3_CallRejected)) break;
        return;
    }       
    Call->SavedCause = Cause;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(CCBS_NT)
void CheckCallInfoRetain(D3N_CallData_t *Call, D3N_MSGDATA *d3msgdata, MessageType_t msgtype)
{
    if (!Call->CallInfoRetainAvailable || 
        (d3msgdata == NULL) || 
        !IsValidFacilityData(Call->ControllerData, Call->FacilityData)) return;
        
    D3N_CCBS_CodeCallInfoRetain(Call->FacilityData->params.ccbs.CallLinkageID, Call->FacilityData->InvokeID, d3msgdata->FAC);
    /* Timer starten damit die FacilityDaten im Fehlerfalle irgendwann gelöscht werden */
    if (msgtype == MT_ALERTING)
        D3N_TimerStart_Ex2(&Call->FacilityData->TimerData, TSupplService, 30, Call->FacilityData);
    else
        D3N_TimerStart_Ex2(&Call->FacilityData->TimerData, TSupplService, 120, Call->FacilityData);
        
    Call->CallInfoRetainAvailable = 0;
}
#else /* #if defined(CCBS_NT) */
#define CheckCallInfoRetain(a, b, c)
#endif /* #else #if defined(CCBS_NT) */
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void D3N_SetState(D3N_CallData_t *Call, CallState_Network_t NewState)
{
    if (Call->state == NewState) return;

    if (Call->IndividualCallsList != 0) {
        /* ist ein global Call */
        TRC(DL_TRC, ("GCall(%d)(0x%02X, %3d): state change from(%s) to (%s)\n", 
                    Call->CallHandle, Call->cr, Call->d2handle, 
                    Name_CallState_Network_t_(Call->state), Name_CallState_Network_t_(NewState)) );
        D3N_CapiInterfaceStateChange(Call->CallHandle, NewState, Call->d2handle);

    } else {
        /* ist ein individual Call */
        assert(Call->GlobalCall != 0);
        TRC(DL_TRC, ("ICall(%d)(0x%02X, %3d): state change from(%s) to (%s)\n", 
                    Call->GlobalCall->CallHandle, Call->GlobalCall->cr, Call->d2handle, 
                    Name_CallState_Network_t_(Call->state), Name_CallState_Network_t_(NewState)) );
        D3N_CapiInterfaceStateChange(Call->GlobalCall->CallHandle, NewState, Call->GlobalCall->d2handle);
    }
    Call->state = NewState;
    switch (NewState) {
    case CSN_00_null_state:
    case CSN_01_call_initiated:
    case CSN_02_overlap_sending:
    case CSN_03_outgoing_call_proceeding:
    case CSN_04_call_delivered:
    case CSN_06_call_present:
    case CSN_07_call_received:
    case CSN_08_connect_request:
    case CSN_09_incoming_call_proceeding:
    case CSN_11_disconnect_request:
    case CSN_12_disconnect_indication:
    case CSN_15_suspend_request:
    case CSN_17_resume_request:
    case CSN_19_release_request:
    case CSN_22_call_abort:
    case CSN_25_overlap_receiving:
        break;

    case CSN_10_active:
        if (Call->BChanData != NULL)
            StopTone(Call->ControllerData, Call->BChanData);
        SendDlAktReq(Call);
        break;

    default:
        break;
    }
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
CallState_Network_t D3N_GetState(unsigned CallHandle)
{
    D3N_CallData_t *Call;

    Call = FindCallByCallHandle(CallHandle);
    if (Call == 0) return CSN_00_null_state;
    return Call->state;
}
/*---------------------------------------------------------------------------*\
  in allen States außer NULL tritt diese Verarbeitung in Kraft wenn die
  Message in dem State nicht schon verarbeitet wurde
\*---------------------------------------------------------------------------*/
void D3N_UnexpectedD3Message(D3N_CallData_t *Call, D3N_EventData_t *Event)
{
    D3N_MSGDATA *d3msgdata = alloc_d3msgdata();

    TRC(DL_INFO, ("D3N_UnexpectedD3Message: Event(%s)\n", Name_D3N_Events_t(Event->event)) );
    if (d3msgdata == 0) return;
    switch (Event->event) {
    case D3N_MSG_SETUP:
        /* Setup in unerwarteten States ignorieren */
        break;

    case D3N_MSG_FACILITY:
#if defined(SUPPL_SERVICES_NT)
        D3N_HandleFacilities(Call->ControllerData, Event->params.d3.d3msgdata, Event->params.d3.d2handle, Call);
        Send_NL_INFO_IND((ExtractControllerFromD2handle(Event->params.d3.d2handle) << CALLHANDLE_CTRL_OFFS), Event->params.d3.d3msgdata);
#endif
        break;

    case D3N_MSG_STATUS_ENQUIRY:
        GenerateCAUSE(d3msgdata->CAUSE, D3_ResponseToStatusEnquiry);
        GenerateCALL_STATE(d3msgdata->CALL_STATE, Call->state);
        Send_D3N_MSG_STATUS(Call->cr, Call->d2handle, d3msgdata);
        break;

    case D3N_MSG_RELEASE:
        DisconnectBChannel(Call->CallHandle, Call->BChanData);
        ReleaseBChannel(Call->d2handle, Call->CallHandle, Call->BChanData);
        if (ExtractCauseValue(Event->params.d3.d3msgdata->CAUSE) == 0)
            GenerateCAUSE(Event->params.d3.d3msgdata->CAUSE, D3_NormalUnspecified);
        Send_NL_RELEASE_IND(Call->CallHandle, Event->params.d3.d3msgdata);
        Send_D3N_MSG_RELEASE_COMPLETE(Call->cr, Call->d2handle, d3msgdata);
        ReleaseCall(Call);
        break;

    case D3N_MSG_RELEASE_COMPLETE:
        DisconnectBChannel(Call->CallHandle, Call->BChanData);
        ReleaseBChannel(Call->d2handle, Call->CallHandle, Call->BChanData);
        if (ExtractCauseValue(Event->params.d3.d3msgdata->CAUSE) == 0)
            GenerateCAUSE(Event->params.d3.d3msgdata->CAUSE, D3_ProtocolError);
        Send_NL_RELEASE_IND(Call->CallHandle, Event->params.d3.d3msgdata);
        ReleaseCall(Call);
        break;

    default:
        GenerateCAUSE(d3msgdata->CAUSE, D3_MsgNotCompatibleWithCallState);
        GenerateCALL_STATE(d3msgdata->CALL_STATE, Call->state);
        Send_D3N_MSG_STATUS(Call->cr, Call->d2handle, d3msgdata);
        break;
    }
    free_d3msgdata(d3msgdata);
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
D3N_Error D3N_HandleGlobalCallReference(D3N_EventData_t *Event)
{
    D3N_MSGDATA *d3msgdata = alloc_d3msgdata();
    D3N_CallData_t *Call = 0;
    D3N_ControllerData_t *cd;

    TRC(DL_INFO, ("D3N_HandleGlobalCallReference: Event(%s)\n", Name_D3N_Events_t(Event->event)) );
    if (d3msgdata == 0) return D3NERR_alloc_error;
    switch (Event->event) {

    case D3N_MSG_RESTART: {
        unsigned BChan;

        cd = GetControllerDataFromD2handle(Event->params.d3.d2handle);
        switch (ExtractRestartIndicatorClass(Event->params.d3.d3msgdata->REST)) {
        case RIC_indicated_channels:
            if (ExtractChannelUsage(Event->params.d3.d3msgdata->CHI) == D3N_UseBChannel) {
                BChan = ExtractChannelValue(Event->params.d3.d3msgdata->CHI) - 1;
                TRC(DL_TRC, ("D3N_HandleGlobalCallReference: Restart Channel(%u)\n", BChan) );
                if ( (cd->BChannelArray[BChan].State == D3N_BCS_in_use) ||
                     (cd->BChannelArray[BChan].State == D3N_BCS_in_use_setup_to_user))
                {
                    Call = FindCallByCallHandle(cd->BChannelArray[BChan].CallHandle);
                    if (Call != 0) {
                        D3N_TimerStop(Call, AnyTimer);
                        ReleaseBChannel(INVALID_D2N_HANDLE, Call->CallHandle, Call->BChanData);
                        Send_NL_RELEASE_IND(Call->CallHandle, d3msgdata);
                        ReleaseCall(Call);
                    }                        
                }
    	    	memcpy(d3msgdata->CHI, Event->params.d3.d3msgdata->CHI, Event->params.d3.d3msgdata->CHI[1] + 2);
				memcpy(d3msgdata->REST, Event->params.d3.d3msgdata->REST, Event->params.d3.d3msgdata->REST[1] + 2);
				Send_D3N_MSG_RESTART_ACKNOWLEDGE(D3N_GLOBAL_CALL_REFERENCE, Event->params.d3.d2handle, d3msgdata);
            }
            break;
            
        case RIC_all_interfaces:
            TRC(DL_TRC, ("D3N_HandleGlobalCallReference: Restart all Interfaces\n") );
            /* alle Interfaces ?? nö, wir resetten nur das Interface wo es Probleme gab */
            //kein break;
        case RIC_single_interface:
            TRC(DL_TRC, ("D3N_HandleGlobalCallReference: Restart Interface\n") );
            
            Call = (D3N_CallData_t *)LI_Set(cd->CallsList, LI_FIRST);
            while (Call != 0) {
                /* eventuelle Reservierung löschen */
                RemoveReservation(cd, Call->d2handle);
                D3N_TimerStop(Call, AnyTimer);
                ReleaseBChannel(INVALID_D2N_HANDLE, Call->CallHandle, Call->BChanData);
                Send_NL_RELEASE_IND(Call->CallHandle, d3msgdata);
                ReleaseCall(Call);
                /* wichtig, hier wieder den ersten Call suchen, da der letzte aktuelle bereits gelöscht wurde */
                Call = (D3N_CallData_t *)LI_Set(cd->CallsList, LI_FIRST);
            }
#if defined(SUPPL_SERVICES_NT)
            /* FacilityDaten aufräumen */
            D3N_FAC_CleanupInterface(cd);
#endif /* #if defined(SUPPL_SERVICES_NT) */
			memcpy(d3msgdata->REST, Event->params.d3.d3msgdata->REST, Event->params.d3.d3msgdata->REST[1] + 2);
			Send_D3N_MSG_RESTART_ACKNOWLEDGE(D3N_GLOBAL_CALL_REFERENCE, Event->params.d3.d2handle, d3msgdata);
            break;
        
        default:
			GenerateCAUSE(d3msgdata->CAUSE, D3_MandatoryMissing);
			Send_D3N_MSG_STATUS(D3N_GLOBAL_CALL_REFERENCE, Event->params.d3.d2handle, d3msgdata);
            break;
        }
        break;
    }
	case D3N_MSG_RESTART_ACKNOWLEDGE:
        /* Was tun ? wir haben nix aufzuraeuen */
        break;

    case D3N_MSG_STATUS_ENQUIRY:
        //GenerateCAUSE(d3msgdata->CAUSE, D3_ResponseToStatusEnquiry);
        /* Was tun ? Call ist nicht vorhanden bei Global CR */
        break;

    case D3N_MSG_STATUS:
        /* Was tun ? Call ist nicht vorhanden bei Global CR */
        break;

    default:
        GenerateCAUSE(d3msgdata->CAUSE, D3_MsgNotCompatibleWithCallState);
        Send_D3N_MSG_STATUS(D3N_GLOBAL_CALL_REFERENCE, Event->params.d3.d2handle, d3msgdata);
        break;
    }
    free_d3msgdata(d3msgdata);
    return D3NERR_ok;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
D3N_Error D3N_HandleGlobalCall(D3N_CallData_t *Call, D3N_EventData_t *Event)
{
    if (Call == 0) {
        TRC(DL_TRC, ("GCall(-)(----, ---): Event(%s) in state(%s)\n",
                Name_D3N_Events_t(Event->event), Name_CallState_Network_t_(0)) );
        return GlobalStateCallback[0](0, Event);
    }
    else {
        TRC(DL_TRC, ("GCall(%d)(0x%02X, %3d): Event(%s) in state(%s)\n",
                Call->CallHandle, Call->cr, Call->d2handle,
                Name_D3N_Events_t(Event->event), Name_CallState_Network_t_(Call->state)) );
        return GlobalStateCallback[Call->state](Call, Event);
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
D3N_Error D3N_HandleIndividualCall(D3N_CallData_t *ICall, D3N_EventData_t *Event)
{
    if (ICall == 0) {
        TRC(DL_TRC, ("ICall(-)(----, ---): Event(%s) in state(%s)\n",
                Name_D3N_Events_t(Event->event), Name_CallState_Network_t_(0)) );
        return IndividualStateCallback[0](0, Event);
    }
    else {
        TRC(DL_TRC, ("ICall(%d)(0x%02X, %3d): Event(%s) in state(%s)\n",
                ICall->GlobalCall->CallHandle, ICall->GlobalCall->cr, ICall->d2handle, Name_D3N_Events_t(Event->event), 
                Name_CallState_Network_t_(ICall->state)) );
        return IndividualStateCallback[ICall->state](ICall, Event);
    }
}

/*---------------------------------------------------------------------------*\
 * Der Ur-Handler der in die einzelnen States verzweigt
\*---------------------------------------------------------------------------*/
D3N_Error D3N_Handler(D3N_EventData_t *Event)
{
    D3N_CallData_t *Call = 0;
    D3N_CallData_t *ICall = 0;
    static D3N_MSGDATA d3msgdata;

#if !defined(NDEBUG)
    if (Event->event != D3E_DL_DATA_IND)
        TRC(DL_INFO, ("D3N_Handler: Event(%s)\n", Name_D3N_Events_t(Event->event)) );
#endif
    switch (Event->event & 0xFF00) {
    /*----------------------------------------------*\
    \*----------------------------------------------*/
    case EVENTCLASS_NL:
    /* NL Nachrichten kommen von Call Control ('oben') */
    /* Zuordnung über den CallHandle */

    Call = FindCallByCallHandle(Event->params.nl.CallHandle);
    /* auch wenn die Call-Struktur nicht gefunden wurde den Handler aufrufen */
    /* die Messages werden dann in State_0 verarbeitet */
    return D3N_HandleGlobalCall(Call, Event);

    /*----------------------------------------------*\
    \*----------------------------------------------*/
    case EVENTCLASS_DL: {
    /* DL Nachrichten kommen von Ebene 2 ('unten') */
    /* Zuordnung über D2Handle (== TEI) */
    /* die Nachricht muß auf allen D3-Verbindungen zu diesem Gerät verarbeitet werden */

        unsigned Controller = ExtractControllerFromD2handle(Event->params.dl.d2handle);
        
        switch (Event->event) {
        /*---------------------------------------------------------------------------*/
        case D3E_DL_UI_DATA_IND:
            info(!"UI_DATA_IND empfangen");
        case D3E_DL_DATA_IND: {
            unsigned Result;
            D3N_EventData_t D3Event;

            Result = D3N_ScanMsg(Event->params.dl.transfer->Header.DataLength,
                        Event->params.dl.transfer->Data,
                        &d3msgdata);

#if !defined(NDEBUG)
            if (Result != D3N_SCAN_OK) {
                TRC(DL_ERR, ("D3N_Handler: D3N_ScanMsg Fehler(0x%04x)\n", Result) );
                {
                    unsigned u;
                    for (u = 0; u < 16; u++) {
                        if (Result & (1 << u)) {
                            TRC(DL_ERR, ("%s, \n", Name_D3N_ScanResult_t_(1 << u)) );
                        }
                    }
                }
            }
#endif

            if (Result & D3N_SCAN_IGNORE_MSG) {
                break;
            }
            if (Result & D3N_SCAN_UNKNOWN_MSG) {
                /* TODO State abfragen und Status senden */
                break;
            }
            if (Result & D3N_SCAN_MISSING_MANDATORY_ELEMENT) {
                /* TODO passend reagieren abhängig von der Message */
                break;
            }
            if (Result & D3N_SCAN_INVALID_MANDATORY_ELEMENT) {
                /* TODO passend reagieren abhängig von der Message */
                break;
            }
            /* message behandeln */
            D3Event.event = d3msgdata.MessageIndex;
            D3Event.params.d3.d3msgdata = &d3msgdata;
            D3Event.params.d3.d2handle = Event->params.dl.d2handle;
            D3N_Handler(&D3Event);
            break;
        }
        /*---------------------------------------------------------------------------*/
        case D3E_DL_ESTABLISH_IND: {
            memset(&d3msgdata, 0, sizeof(D3N_MSGDATA));
            GenerateCAUSE(d3msgdata.CAUSE, D3_TemporaryFailure);
            Call = (D3N_CallData_t *)LI_Set(D3N_GlobalData.ControllerData[Controller].CallsList, LI_FIRST);
			if (Call == 0) {
				if ((D3N_GlobalData.ControllerData[Controller].P2POption != 0) &&
					(Event->params.dl.d2handle == d2l_dl_get_only_one_fix_TEI_handle(EncodeBroadcastD2handle(Controller)))
					) {
					memcpy(&d3msgdata.REST, "\x79\x01\x86", 3); /* Single interface */
                    /*--- memcpy(&d3msgdata.REST, "\x79\x01\x80", 3); ---*/ /* Single Indicated channel */
                    /*--- memcpy(&d3msgdata.CHI, "\x18\x01\x81", 3); ---*/ /* B1 channel */
                    /*--- memcpy(&d3msgdata.CHI, "\x18\x01\x82", 3); ---*/ /* B2 channel */
					Send_D3N_MSG_RESTART((D3N_GLOBAL_CALL_REFERENCE | D3N_CALL_REFERENCE_FLAG), Event->params.dl.d2handle, &d3msgdata);
				}
			} else while (Call != 0) {
                if (Call->d2handle != Event->params.dl.d2handle) {
                    /* wenn der Handle dem Call nicht fest zugeordnet ist */
                    /* könnte er als Individual Call vorliegen */
                    ICall = (D3N_CallData_t *)LI_Set(Call->IndividualCallsList, LI_FIRST);
                    while (ICall != 0) {
                        if (ICall->d2handle == Event->params.dl.d2handle) {
                            if ((ICall->state == CSN_25_overlap_receiving)) {
                                D3N_TimerStop(ICall, T304);
                                if (Send_INT_RELEASE_IND(ICall, &d3msgdata) == D3NERR_call_has_been_released)
                                    /* Call Struktur ab hier ungültig */
                                    break;

                                Send_D3N_MSG_RELEASE(Call->cr, ICall->d2handle, &d3msgdata);
                                D3N_TimerStart(ICall, T308);
                            }
                        }
                        ICall = (D3N_CallData_t *)LI_Next(Call->IndividualCallsList);
                    }
                }
                else if (Call->d2handle == Event->params.dl.d2handle) {
                    /* d2handle ist dem Call zugeordnet */
                    if ((Call->state == CSN_02_overlap_sending) ||
                        (Call->state == CSN_25_overlap_receiving))
                    {
                        D3N_TimerStop(Call, AnyTimer);
                        Send_NL_DISCONNECT_IND(Call->CallHandle, &d3msgdata);
                        GenerateCAUSE(d3msgdata.CAUSE, D3_TemporaryFailure); /* ETS 300 102-2 figure 38 */
                        if (D3N_GlobalData.ToneOption && (Call->state != CSN_25_overlap_receiving) && Call->IsAudioCall && (Call->BChanData != NULL)) {
                            GeneratePRO(d3msgdata.PRO, D3_PD_IN_BAND_INFORMATION_OR_APPROPRIATE_PATTERN_NOW_AVAILABLE);
                            SendProgressInfo(Call->CallHandle, MT_DISCONNECT, d3msgdata.PRO, 0, 0, 0);
                            Send_D3N_MSG_DISCONNECT(Call->cr, Call->d2handle, &d3msgdata); /* mit ProgressIndicator inband signalling available */
                            StartTone(Call->ControllerData, Call->BChanData, NTTone_Busy);
                            D3N_TimerStart(Call, T306);
                        }
                        else {
                            DisconnectBChannel(Call->CallHandle, Call->BChanData);
                            Send_D3N_MSG_DISCONNECT(Call->cr, Call->d2handle, &d3msgdata);
                            D3N_TimerStart(Call, T305);
                        }
                        D3N_SetState(Call, CSN_12_disconnect_indication);
                    }
                }
                Call = (D3N_CallData_t *)LI_Next(D3N_GlobalData.ControllerData[Controller].CallsList);
            }
            break;
        }
        /*---------------------------------------------------------------------------*/
        case D3E_DL_RELEASE_IND:
            memset(&d3msgdata, 0, sizeof(D3N_MSGDATA));
            RemoveReservation(GetControllerDataFromD2handle(Event->params.dl.d2handle), Event->params.dl.d2handle);
            Call = (D3N_CallData_t *)LI_Set(D3N_GlobalData.ControllerData[Controller].CallsList, LI_FIRST);
            while (Call != 0) {
                if (Call->d2handle != Event->params.dl.d2handle) {
                    /* wenn der Handle dem Call nicht fest zugeordnet ist */
                    /* könnte er als Individual Call vorliegen */
                    ICall = (D3N_CallData_t *)LI_Set(Call->IndividualCallsList, LI_FIRST);
                    while (ICall != 0) {
                        if (ICall->d2handle == Event->params.dl.d2handle) {
                            /* individual Call mit passendem D2Handle gefunden */
                            D3N_TimerStop(ICall, AnyTimer);
                            if (Send_INT_RELEASE_IND(ICall, &d3msgdata) == D3NERR_call_has_been_released)
                                /* Call Struktur ab hier ungültig */
                                break;

                            Send_INT_RELEASE_COMPLETE_IND(ICall, &d3msgdata);
                        }
                        ICall = (D3N_CallData_t *)LI_Next(Call->IndividualCallsList);
                    }
                }
                else if (Call->d2handle == Event->params.dl.d2handle) {
                    /* d2handle ist dem Call zugeordnet */
                    if (Call->state == CSN_10_active) {
                        /* Ruf im State 10 */
                        if (!D3N_IsTimerRunning(Call, T309)) {
                            D3N_TimerStart(Call, T309);
                        }
                        d2l_dl_establish_req(Call->d2handle);
                    }
                    else {
                        /* nicht im State 10 */
                        D3N_TimerStop(Call, AnyTimer);
                        ReleaseBChannel(Call->d2handle, Call->CallHandle, Call->BChanData);
                        Send_NL_RELEASE_IND(Call->CallHandle, &d3msgdata);
                        ReleaseCall(Call);
                    }
                }
                Call = (D3N_CallData_t *)LI_Next(D3N_GlobalData.ControllerData[Controller].CallsList);
            }
#if defined(SUPPL_SERVICES_NT)
            /* FacilityDaten aufräumen */
            D3N_FAC_D2handleRemoved(Event->params.dl.d2handle);
#endif /* #if defined(SUPPL_SERVICES_NT) */
            break;
        /*---------------------------------------------------------------------------*/
        case D3E_DL_ESTABLISH_CNF:
            memset(&d3msgdata, 0, sizeof(D3N_MSGDATA));
            Call = (D3N_CallData_t *)LI_Set(D3N_GlobalData.ControllerData[Controller].CallsList, LI_FIRST);
            if (Call == 0) {
				if ((D3N_GlobalData.ControllerData[Controller].P2POption != 0) &&
					(Event->params.dl.d2handle == d2l_dl_get_only_one_fix_TEI_handle(EncodeBroadcastD2handle(Controller)))
					) {
					memcpy(&d3msgdata.REST, "\x79\x01\x86", 3); /* Single interface */
                    /*--- memcpy(&d3msgdata.REST, "\x79\x01\x80", 3); ---*/ /* Indicated channel */
                    /*--- memcpy(&d3msgdata.CHI, "\x18\x01\x81", 3); ---*/ /* B1 channel */
                    /*--- memcpy(&d3msgdata.CHI, "\x18\x01\x82", 3); ---*/ /* B2 channel */
					Send_D3N_MSG_RESTART((D3N_GLOBAL_CALL_REFERENCE | D3N_CALL_REFERENCE_FLAG), Event->params.dl.d2handle, &d3msgdata);
				}
			} else while (Call != 0) {
                if (Call->d2handle == Event->params.dl.d2handle) {
                    if (Call->state == CSN_10_active) {
                        D3N_TimerStop(Call, T309);
                    }
                }
                Call = (D3N_CallData_t *)LI_Next(D3N_GlobalData.ControllerData[Controller].CallsList);
            }
            break;
        /*---------------------------------------------------------------------------*/
        default:
            break;
        }
        break;
    }
    /*----------------------------------------------*\
    \*----------------------------------------------*/
    case EVENTCLASS_D3:
    /* D3-Nachrichten kommen von den Endgeräten ('gegenüber') */
    /* Zuordnung über Call Reference und D2Handle (== TEI) */
        if (Event->params.d3.d3msgdata->CallReference == D3N_DUMMY_CALL_REFERENCE) {
#if defined(SUPPL_SERVICES_NT)
            if (Event->event == D3N_MSG_FACILITY) {
				D3N_Error errorval;
                TRC(DL_TRC, ("D3N_Handler: FACILITY Message mit Dummy Call Reference\n") );

                errorval = D3N_HandleFacilities(GetControllerDataFromD2handle(Event->params.d3.d2handle), 
                                            Event->params.d3.d3msgdata, Event->params.d3.d2handle, 0 /*Call*/);
				Event->params.d3.d3msgdata->CallReference = (Event->params.d3.d2handle & 0x7F); /* TeiNachObenTunneln */
				Event->params.d3.d3msgdata->CallReference |= 0x8000; /* TeiNachObenTunneln */
        		Send_NL_INFO_IND((ExtractControllerFromD2handle(Event->params.d3.d2handle) << CALLHANDLE_CTRL_OFFS), Event->params.d3.d3msgdata);
				return errorval;
            }
#endif
            break;
        }

        if ((Event->params.d3.d3msgdata->CallReference & 0x7F) == D3N_GLOBAL_CALL_REFERENCE) {
            return D3N_HandleGlobalCallReference(Event);
        }

        Call = FindCallByCallReferenceAndD2handle(Event->params.d3.d3msgdata->CallReference,
                                                  Event->params.d3.d2handle);

#if defined(SUPPL_SERVICES_NT)
        /* TODO: hier werden auch Facilities aus Nachrichten verarbeitet die durch die Statemachine */
        /* ausgefiltert worden wären */
        /* FACILITY Messages werden zur Zeit in der Funktion D3N_UnexpectedD3Message verarbeitet, deshalb hier filtern */
        if ((Event->params.d3.d3msgdata->FAC[0] != 0) && (Event->event != D3N_MSG_FACILITY)) {
            TRC(DL_TRC, ("D3N_Handler: %s Message mit Facility Info Element\n", 
                                                 Name_MessageType_t_(Event->params.d3.d3msgdata->MessageType)) );
            D3N_HandleFacilities(GetControllerDataFromD2handle(Event->params.d3.d2handle),
                                 Event->params.d3.d3msgdata, Event->params.d3.d2handle, Call);
            /*--- Send_NL_INFO_IND(Call->CallHandle, Event->params.d3.d3msgdata);  hier nicht, wird jeweils in der Msg-Behandlung gemacht ---*/
        }
#endif

        if (Call == 0) {
            /* Setups laufen jetzt hier auch durch, falls das Setup wiederholt wird */
            //TRC(DL_WARN, ("D3N_Handler: Call Reference(0x%02X) nicht gefunden\n", Event->params.d3.d3msgdata->CallReference) );
            /* nicht zuzuordnende Nachrichten im Global State Null behandeln */
            return D3N_HandleGlobalCall(Call, Event);
        }
        /* Call Reference konnte zugeordnet werden */
        switch (Event->event) {
        case D3N_MSG_STATUS:
            /* Behandlung für alle Global-States außer 0 und 19 */
            if (Event->params.d3.d3msgdata->CallReference == D3N_DUMMY_CALL_REFERENCE) {
        		LogError(Event);
            }
            break;

        default:
            /* wenn dem d2handle ein Individual Call zugeordnet werden kann dann dort behandeln */
            ICall = FindICallByD2handle(Call, Event->params.d3.d2handle);
            if (ICall != 0) {
                
                return D3N_HandleIndividualCall(ICall, Event);
                /* unbekannte d2handles (== TEI) gehen an den Global Call */
            }
            /* ansonsten im Global Call behandeln */
            return D3N_HandleGlobalCall(Call, Event);
        }
        break;
                
    /*----------------------------------------------*\
    \*----------------------------------------------*/
    case EVENTCLASS_INT:
    /* INT-Nachrichten kommen von uns selbst und dienen zur Kommunikation zwischen Global und Individual Calls */
    /* Zuordnung über ICall-pointer */
    /* Individual Prozesse eines Globalen Prozesses (Joker TEI) */
        if ((Event->event & 0xFF80) == EVENTCLASS_INT_TO_INDIVIDUAL) {
            return D3N_HandleIndividualCall(Event->params.intern.ICall, Event);
        }
        else if ((Event->event & 0xFF80) == EVENTCLASS_INT_TO_GLOBAL) {
            return D3N_HandleGlobalCall(Event->params.intern.ICall->GlobalCall, Event);
        }
        else {
            assert(0);
        }
        break;

    /*----------------------------------------------*\
    \*----------------------------------------------*/
    case EVENTCLASS_TIMER:
    /* Timeouts */
        switch (Event->event) {
        case D3E_TIMEOUT_T307:
            /* T307 läuft bei SUSPEND und hat keine Call Struktur zugeordnet */
            /* der UserPointer enthält den BChanData Pointer */
            memset(&d3msgdata, 0, sizeof(D3N_MSGDATA));
			{
    			BChannelData_t *BChanData = (BChannelData_t *)Event->params.timer.Timer->UserPointer;
            	DisconnectBChannel(BChanData->CallHandle, BChanData);
            	ReleaseBChannel(INVALID_D2N_HANDLE, BChanData->CallHandle, BChanData);
            	/* an die beim B-Kanal gespeicherte Call Reference ein RELEASE schicken */
            	GenerateCAUSE(d3msgdata.CAUSE, D3_TimerExpired);
            	Send_NL_RELEASE_IND(BChanData->CallHandle, &d3msgdata);
			}
            break;

        case D3E_TIMEOUT_TSupplService:
        case D3E_TIMEOUT_TCallForwarding:
            return D3N_HandleFacilityTimer((D3N_FacilityData_t *)Event->params.timer.Timer->UserPointer);

        default:
            assert(Event->params.timer.Timer->UserPointer != 0);
            if (((D3N_CallData_t *)(Event->params.timer.Timer->UserPointer))->GlobalCall == 0) {
            /* ist ein global Call */
                return D3N_HandleGlobalCall((D3N_CallData_t *)(Event->params.timer.Timer->UserPointer), Event);
        }
        else {
            /* ist ein individual Call */
                return D3N_HandleIndividualCall((D3N_CallData_t *)(Event->params.timer.Timer->UserPointer), Event);
        }
        break;
        }

    /*----------------------------------------------*\
    \*----------------------------------------------*/
    default:
        TRC(DL_ERR, ("D3N_Handler: unbekannte Eventklasse(0x%04x)\n", Event->event & 0xFF00) );
        break;
    }
    return D3NERR_ok;
}
/*---------------------------------------------------------------------------*\
 * State 0: NULL State
\*---------------------------------------------------------------------------*/
D3N_Error D3N_State_0(D3N_CallData_t *Call, D3N_EventData_t *Event)
{
    D3N_MSGDATA *d3msgdata = alloc_d3msgdata();
    D3N_Error Result = D3NERR_ok;
    unsigned Cause;
    BChannelData_t *BChanData;
    D3N_ChannelUsage_t ChannelUsage;

    if (d3msgdata == 0) return D3NERR_alloc_error;
    switch (Event->event) {
    case D3E_NL_SETUP_REQ:
    	{
			BYTE CALLING_SETUP_ID;
			if ((Event->params.nl.d3msgdata->CALLING_SUB[0] != 0) &&
				(Event->params.nl.d3msgdata->CALLING_SUB[1] > 0) &&
				((Event->params.nl.d3msgdata->CALLING_SUB[2] & 0x80) == 0)) {
				CALLING_SETUP_ID = Event->params.nl.d3msgdata->CALLING_SUB[2];
				if (Event->params.nl.d3msgdata->CALLING_SUB[1] > 1) {
					TRC(DL_TRC, ("NL_SETUP_REQ mit CALLING_PARTY_SUBADDRESS for CNIP\n") );
					/* ToDo: als CNIP verwenden */
				} /* else war nur fuer SelectBChannel */
				Event->params.nl.d3msgdata->CALLING_SUB[0] = 0;
				Event->params.nl.d3msgdata->CALLING_SUB[1] = 0;
			} else {
				CALLING_SETUP_ID = (BYTE)-1;
			}
			if (SelectBChannel(GetControllerDataFromCallhandle(Event->params.nl.CallHandle),
			                   INVALID_D2N_HANDLE, /* bei Aufbau von 'oben' haben wir noch keinen d2handle */
							   Event->params.nl.CallHandle, 
							   Event->params.nl.d3msgdata->CHI,
							   &BChanData, &ChannelUsage, D3N_NetworkToUser,
							   CALLING_SETUP_ID,
							   &Cause) != 0) {
				/* neg */
				GenerateCAUSE(d3msgdata->CAUSE, Cause);
				Send_NL_RELEASE_IND(Event->params.nl.CallHandle, Event->params.nl.d3msgdata);
				break;
			}
        }
        /* pos */
        {
			D2_HANDLE d2handle;

        	unsigned Controller = ExtractControllerFromCallhandle(Event->params.nl.CallHandle);
			d2handle = d2l_dl_get_only_one_fix_TEI_handle(EncodeBroadcastD2handle(Controller)); 
			if ((d2handle == INVALID_D2N_HANDLE) && (D3N_GlobalData.ControllerData[Controller].P2POption != 0)) {
				d2l_dl_set_fix_TEI(EncodeBroadcastD2handle(Controller), D3N_GlobalData.ControllerData[Controller].P2PTei);
			}
        	if ((D3N_GlobalData.ControllerData[Controller].P2POption == 0) || (d2handle == INVALID_D2N_HANDLE)) {
				Call = EstablishCall(Event->params.nl.CallHandle, 
									 D3N_NewCR(),
									 EncodeBroadcastD2handle(Controller) ); /* neuen Ruf anlegen */
        	} else {
        	    /* point-to-point */
        	    /* fixed TEI eintragen */
				Call = EstablishCall(Event->params.nl.CallHandle, 
									 D3N_NewCR(),
									 EncodeP2PD2handle(d2handle, Controller) ); /* neuen Ruf anlegen */
        	}
		}
        if (Call == 0) break; /* TODO: NL_RELEASE_IND senden */
        Call->BChanData = BChanData;
        Call->ChannelUsage = ChannelUsage;
        Call->IsAudioCall = Message2CIP(Event->params.nl.d3msgdata->BC, (_cstruct)"\0", 0x00000232, NULL);
        if (ChannelUsage == D3N_UseNoChannel)
            Call->CallWaiting = 1;

        /* von SelectBChannel gelieferte Usage & BChan eintragen */
        GenerateCHI(Event->params.nl.d3msgdata->CHI, ChannelUsage, BChanData, 1 /*Exclusive */);
        D3N_TimerStart(Call, T303);

		if (IsBroadcastSetupReq(Call)) {
            /* point-to-multipoint */
            D3N_TimerStart(Call, T312);
        }
        D3N_SetState(Call, CSN_06_call_present);
        SendBChannelInfo(Call->CallHandle, Call->BChanData, Call->ChannelUsage);
        Send_D3N_MSG_SETUP(Call->cr, Call->d2handle, Event->params.nl.d3msgdata, Call);
        break;

    case D3N_MSG_SETUP:
        Call = EstablishCall(D3N_NewCallHandle(ExtractControllerFromD2handle(Event->params.d3.d2handle)),
                             Event->params.d3.d3msgdata->CallReference,
                             Event->params.d3.d2handle);
        if (Call == 0) break; /* TODO: RELEASE_COMPLETE senden */
        if (CallBumpingCheck(ExtractControllerFromD2handle(Event->params.d3.d2handle)) == 1) {
            Cause = D3_NoChannelAvailable;
        }
        else if (SelectBChannel(Call->ControllerData, Call->d2handle, Call->CallHandle, Event->params.d3.d3msgdata->CHI, 
                           &Call->BChanData, &Call->ChannelUsage, D3N_UserToNetwork, (BYTE)-1, &Cause) == 0) {
            /* pos */
            D3N_SetState(Call, CSN_01_call_initiated);
            if (DigitsContainedInCalledPartyNumberOrKeypadFacility(Event->params.d3.d3msgdata->CALLED,
                                                                   Event->params.d3.d3msgdata->KEYPAD)) 
            {
                Call->DigitsReceived = 1;
            }
            Call->IsAudioCall = Message2CIP(Event->params.d3.d3msgdata->BC, (_cstruct)"\0", 0x00000232, NULL);
            Event->params.d3.d3msgdata->PRO[0] = 0; /* weil CAPI sonst die enthaltenen Info-Elemente als INFO_IND hochreicht */
            Event->params.d3.d3msgdata->CHI[0] = 0;
            GenerateCHI(Event->params.d3.d3msgdata->CHI, Call->ChannelUsage, Call->BChanData, 1/* Exclusive */);
            Send_NL_SETUP_IND(Call->CallHandle, Event->params.d3.d3msgdata);
            break;
        } 
        /* neg */
        GenerateCAUSE(d3msgdata->CAUSE, Cause);
        Send_D3N_MSG_RELEASE_COMPLETE(Call->cr, Event->params.d3.d2handle, d3msgdata);
        ReleaseCall(Call);
        break;

    case D3N_MSG_RESUME:
        if ((Cause = FindCallIdentity(GetControllerDataFromD2handle(Event->params.d3.d2handle), 
                                                      Event->params.d3.d3msgdata->CALL_ID, &BChanData)) != 0) {
            GenerateCAUSE(d3msgdata->CAUSE, Cause);
            Send_D3N_MSG_RESUME_REJECT(Event->params.d3.d3msgdata->CallReference, Event->params.d3.d2handle, d3msgdata);
            break;
        }
        Call = EstablishCall(D3N_BChannelGetCallHandle(BChanData),
                             Event->params.d3.d3msgdata->CallReference,
                             Event->params.d3.d2handle);
        if (Call == 0) break; /* TODO: RESUME_REJECT senden */
        Call->BChanData = BChanData;
        Call->ChannelUsage = D3N_UseBChannel;
        Call->IsAudioCall = 1; /* Wird vorausgesetzt, das es ein AudioCall war. Parken macht bei Daten keinen Sinn */
        D3N_SetState(Call, CSN_17_resume_request);

        Send_NL_RESUME_IND(Call->CallHandle, Event->params.d3.d3msgdata);
        break;

    case D3N_MSG_RELEASE:
        Call = EstablishCall(D3N_NewCallHandle(ExtractControllerFromD2handle(Event->params.d3.d2handle)),
                             Event->params.d3.d3msgdata->CallReference,
                             Event->params.d3.d2handle);
        if (Call == 0) break; /* TODO: RELEASE_COMPLETE senden */
        GenerateCAUSE(d3msgdata->CAUSE, D3_InvalidCR);
        Send_D3N_MSG_RELEASE_COMPLETE(Call->cr, Event->params.d3.d2handle, d3msgdata);
        ReleaseCall(Call);
        break;

    case D3N_MSG_RELEASE_COMPLETE:
        break;

    case D3E_NL_NOTIFY_REQ:
        break;

    case D3E_INT_RELEASE_COMPLETE_IND: /*CES*/
        DeleteCES(Event->params.intern.ICall);
        if (!HasIndividualCall(Call)) {
            ReleaseCall(Call);
            Result = D3NERR_call_has_been_released;
        }
        break;

    case D3N_MSG_STATUS: {
        unsigned CallState = ExtractCallStateValue(Event->params.d3.d3msgdata->CALL_STATE);
        if ((CallState && 0xC0) != 0) break; //D3NERR_unknown_info_element_coding; /* kein CCITT Coding */
        if ((CallState && 0x3F) == 0) break; /* wir sind schon im state 0 */
        /* kein break !!! */
    }
    case D3E_NL_DISCONNECT_REQ:
    case D3E_NL_RELEASE_REQ:
        if (IsSuspendedCall(Event->params.nl.CallHandle, &BChanData)) {
            DisconnectBChannel(Event->params.nl.CallHandle, BChanData);
            ReleaseBChannel(INVALID_D2N_HANDLE, Event->params.nl.CallHandle, BChanData);
            if (Event->event == D3E_NL_DISCONNECT_REQ)
                Send_NL_RELEASE_IND(Event->params.nl.CallHandle, d3msgdata);
            else
                Send_NL_RELEASE_CONF(Event->params.nl.CallHandle, d3msgdata);

            break;
        }
        /* Call Reference nicht gefunden, default Behandlung verwenden */
        /* kein break */

    default:
        if (IsD3Message(Event)) {
            /*pos*/
            Call = EstablishCall(D3N_NewCallHandle(ExtractControllerFromD2handle(Event->params.d3.d2handle)),
                                 Event->params.d3.d3msgdata->CallReference,
                                 Event->params.d3.d2handle);
            if (Call == 0) break; /* TODO: RELEASE_COMPLETE senden */
            GenerateCAUSE(d3msgdata->CAUSE, D3_InvalidCR);
            D3N_TimerStart(Call, T308);
            D3N_SetState(Call, CSN_19_release_request);
            Send_D3N_MSG_RELEASE(Call->cr, Event->params.d3.d2handle, d3msgdata);
        }
        else {
            TRC(DL_ERR, ("Unhandled Event(%s) in State(%s)\n",
                        Name_D3N_Events_t(Event->event),
                        Name_CallState_Network_t_(0)) );
        }
        break;
    }
    free_d3msgdata(d3msgdata);
    return Result;
}

/*---------------------------------------------------------------------------*\
 * State 0I: NULL State
\*---------------------------------------------------------------------------*/
D3N_Error D3N_State_0I(D3N_CallData_t *ICall, D3N_EventData_t *Event)
{
    D3N_Error Result = D3NERR_ok;
    
    switch (Event->event) {
    case D3E_INT_ALERTING_REQ:
        D3N_SetState(ICall, CSN_07_call_received);
        break;

    case D3E_INT_SETUP_ACK_REQ:
        D3N_TimerStart(ICall, T304);
        D3N_SetState(ICall, CSN_25_overlap_receiving);
        break;

    case D3E_INT_CONNECT_REQ:
        D3N_SetState(ICall, CSN_08_connect_request);
        break;

    case D3E_INT_CALL_PROC_REQ:
        D3N_TimerStart(ICall, T310);
        D3N_SetState(ICall, CSN_09_incoming_call_proceeding);
        break;

    case D3E_INT_RELEASE_REQ:
        D3N_TimerStart(ICall, T308);
        D3N_SetState(ICall, CSN_19_release_request);
        Send_D3N_MSG_RELEASE(ICall->GlobalCall->cr, ICall->d2handle, Event->params.intern.d3msgdata);
        break;

    default:
        TRC(DL_ERR, ("Unhandled Event(%s) in State(%s)\n",
                    Name_D3N_Events_t(Event->event),
                    Name_CallState_Network_t_(ICall->state)) );
        break;
    }
    return Result;
}

/*---------------------------------------------------------------------------*\
 * State 1: Call Initiated
\*---------------------------------------------------------------------------*/
D3N_Error D3N_State_1(D3N_CallData_t *Call, D3N_EventData_t *Event)
{
    D3N_MSGDATA *d3msgdata = alloc_d3msgdata();
    D3N_Error Result = D3NERR_ok;

    if (d3msgdata == 0) return D3NERR_alloc_error;
    switch (Event->event) {
    case D3E_NL_MORE_INFO_REQ:
        D3N_TimerStart(Call, T302);
        D3N_SetState(Call, CSN_02_overlap_sending);
        GenerateCHI(Event->params.nl.d3msgdata->CHI, Call->ChannelUsage, Call->BChanData, 1/* Exclusive */);
        if ((Call->IsAudioCall) && (Call->BChanData != NULL))
            GeneratePRO(Event->params.nl.d3msgdata->PRO, D3_PD_IN_BAND_INFORMATION_OR_APPROPRIATE_PATTERN_NOW_AVAILABLE);
        SendProgressInfo(Call->CallHandle, MT_SETUP_ACKNOWLEDGE, Event->params.nl.d3msgdata->PRO, 0, 0, 0);
        Send_D3N_MSG_SETUP_ACKNOWLEDGE(Call->cr, Call->d2handle, Event->params.nl.d3msgdata); /* BChannel */
        ConnectBChannel(Call);
        if (!Call->DigitsReceived) {
            if (D3N_GlobalData.ToneOption && Call->IsAudioCall && (Call->BChanData != NULL)) {
                StartTone(Call->ControllerData, Call->BChanData, NTTone_Dial);
            }
        }
        break;

    case D3E_NL_PROCEEDING_REQ:
        D3N_SetState(Call, CSN_03_outgoing_call_proceeding);
        GenerateCHI(Event->params.nl.d3msgdata->CHI, Call->ChannelUsage, Call->BChanData, 1/* Exclusive */);
        if (Call->IsAudioCall && (Call->BChanData != NULL))
            GeneratePRO(Event->params.nl.d3msgdata->PRO, D3_PD_IN_BAND_INFORMATION_OR_APPROPRIATE_PATTERN_NOW_AVAILABLE);
        SendProgressInfo(Call->CallHandle, MT_CALL_PROCEEDING, Event->params.nl.d3msgdata->PRO, 0, 0, 0);
        Send_D3N_MSG_CALL_PROCEEDING(Call->cr, Call->d2handle, Event->params.nl.d3msgdata); /* BChannel */
        ConnectBChannel(Call);
        break;

    case D3E_NL_REJECT_REQ:
        Send_D3N_MSG_RELEASE_COMPLETE(Call->cr, Call->d2handle, Event->params.nl.d3msgdata); /* Cause */
        ReleaseBChannel(Call->d2handle, Call->CallHandle, Call->BChanData);
        ReleaseCall(Call);
        break;

    case D3N_MSG_RELEASE_COMPLETE:
        ReleaseBChannel(Call->d2handle, Call->CallHandle, Call->BChanData);
        Send_NL_RELEASE_IND(Call->CallHandle, Event->params.d3.d3msgdata);
        ReleaseCall(Call);
        break;

    case D3N_MSG_DISCONNECT:
        DisconnectBChannel(Call->CallHandle, Call->BChanData);
        D3N_SetState(Call, CSN_11_disconnect_request);
		SendProgressInfo(Call->CallHandle, MT_DISCONNECT, Event->params.d3.d3msgdata->PRO,
														  Event->params.d3.d3msgdata->CAUSE, 
														  Event->params.d3.d3msgdata->UU, 
														  Event->params.d3.d3msgdata->FAC);
        Send_NL_DISCONNECT_IND(Call->CallHandle, Event->params.d3.d3msgdata);
        break;

    case D3N_MSG_RELEASE:
        if (ExtractCauseValue(Event->params.d3.d3msgdata->CAUSE) == 0)
            GenerateCAUSE(Event->params.d3.d3msgdata->CAUSE, D3_NormalUnspecified);
        Send_NL_RELEASE_IND(Call->CallHandle, Event->params.d3.d3msgdata);
        ReleaseBChannel(Call->d2handle, Call->CallHandle, Call->BChanData);
        Send_D3N_MSG_RELEASE_COMPLETE(Call->cr, Event->params.d3.d2handle, d3msgdata);
        ReleaseCall(Call);
        break;

    default:
        if (IsD3Message(Event)) {
            D3N_UnexpectedD3Message(Call, Event);
            break;
        }
        TRC(DL_ERR, ("Unhandled Event(%s) in State(%s)\n",
                    Name_D3N_Events_t(Event->event),
                    Name_CallState_Network_t_(Call->state)) );
        break;
    }
    free_d3msgdata(d3msgdata);
    return Result;
}
/*---------------------------------------------------------------------------*\
 * State 2: Overlap Sending
\*---------------------------------------------------------------------------*/
D3N_Error D3N_State_2(D3N_CallData_t *Call, D3N_EventData_t *Event)
{
    D3N_MSGDATA *d3msgdata = alloc_d3msgdata();
    D3N_Error Result = D3NERR_ok;
    unsigned TimerFlag;

    if (d3msgdata == 0) return D3NERR_alloc_error;
    switch (Event->event) {
    case D3E_NL_INFO_REQ:
        Send_D3N_MSG_INFORMATION(Call->cr, Call->d2handle, Event->params.nl.d3msgdata);
        break;

    case D3N_MSG_INFORMATION:
        TimerFlag = D3N_IsTimerRunning(Call, T302);
        
        D3N_TimerStop(Call, T302);
        if (!Call->DigitsReceived &&
            DigitsContainedInCalledPartyNumberOrKeypadFacility(Event->params.d3.d3msgdata->CALLED, 
                                                               Event->params.d3.d3msgdata->KEYPAD))
        {
            Call->DigitsReceived = 1;
            /* erste Infomessage, Freizeichen abschalten */
            StopTone(Call->ControllerData, Call->BChanData);
        }
        if (TimerFlag)
            D3N_TimerStart(Call, T302); /* Nur wenn Timer schon lief -> neustarten */
        Send_NL_INFO_IND(Call->CallHandle, Event->params.d3.d3msgdata);
        break;

    case D3E_NL_SETUP_RESP:
        D3N_TimerStop(Call, T302);
        D3N_SetState(Call, CSN_10_active);
        Send_D3N_MSG_CONNECT(Call->cr, Call->d2handle, Event->params.nl.d3msgdata);
        break;

    case D3N_MSG_RELEASE_COMPLETE:
        D3N_TimerStop(Call, T302);
        ReleaseBChannel(Call->d2handle, Call->CallHandle, Call->BChanData);
        Send_NL_RELEASE_IND(Call->CallHandle, Event->params.d3.d3msgdata);
        ReleaseCall(Call);
        break;

    case D3E_NL_PROCEEDING_REQ:
        D3N_TimerStop(Call, T302);
        D3N_SetState(Call, CSN_03_outgoing_call_proceeding);
        if (Call->IsAudioCall && (Call->BChanData != NULL))
            GeneratePRO(Event->params.nl.d3msgdata->PRO, D3_PD_IN_BAND_INFORMATION_OR_APPROPRIATE_PATTERN_NOW_AVAILABLE);
        SendProgressInfo(Call->CallHandle, MT_CALL_PROCEEDING, Event->params.nl.d3msgdata->PRO, 0, 0, 0);
        Send_D3N_MSG_CALL_PROCEEDING(Call->cr, Call->d2handle, Event->params.nl.d3msgdata);
        break;

    case D3E_NL_ALERTING_REQ:
        D3N_TimerStop(Call, T302);
        D3N_SetState(Call, CSN_04_call_delivered);
        if (Call->IsAudioCall && (Call->BChanData != NULL))
            GeneratePRO(Event->params.nl.d3msgdata->PRO, D3_PD_IN_BAND_INFORMATION_OR_APPROPRIATE_PATTERN_NOW_AVAILABLE);
        SendProgressInfo(Call->CallHandle, MT_ALERTING, Event->params.nl.d3msgdata->PRO, 0, 0, 0);
        CheckCallInfoRetain(Call, Event->params.nl.d3msgdata, MT_ALERTING);
        Send_D3N_MSG_ALERTING(Call->cr, Call->d2handle, Event->params.nl.d3msgdata);
        if (D3N_GlobalData.ToneOption && Call->IsAudioCall && (Call->BChanData != NULL))
            StartTone(Call->ControllerData, Call->BChanData, NTTone_Alert);
        break;

    case D3E_NL_NOTIFY_REQ:
        Send_D3N_MSG_NOTIFY(Call->cr, Call->d2handle, Event->params.nl.d3msgdata);
        break;

    case D3E_NL_PROGRESS_REQ:
        D3N_TimerStop(Call, T302);
        SendProgressInfo(Call->CallHandle, MT_PROGRESS, Event->params.nl.d3msgdata->PRO, 0, 0, 0);
        Send_D3N_MSG_PROGRESS(Call->cr, Call->d2handle, Event->params.nl.d3msgdata);
        break;

    case D3E_NL_RELEASE_REQ:
        D3N_TimerStop(Call, T302);
        D3N_SetState(Call, CSN_19_release_request);
        Send_D3N_MSG_RELEASE(Call->cr, Call->d2handle, Event->params.nl.d3msgdata);
        ReleaseBChannel(Call->d2handle, Call->CallHandle, Call->BChanData);
        Call->BChanData = NULL;
        D3N_TimerStart(Call, T308);
        break;

    case D3E_NL_DISCONNECT_REQ:
        D3N_TimerStop(Call, T302);
        D3N_SetState(Call, CSN_12_disconnect_indication);
        if (Event->params.nl.d3msgdata->CAUSE[0] == 0)
            GenerateCAUSE(Event->params.nl.d3msgdata->CAUSE, D3_NormalCallClearing);
        if (D3N_GlobalData.ToneOption && Call->IsAudioCall && (Call->BChanData != NULL)) {
            GeneratePRO(Event->params.nl.d3msgdata->PRO, D3_PD_IN_BAND_INFORMATION_OR_APPROPRIATE_PATTERN_NOW_AVAILABLE);
            SendProgressInfo(Call->CallHandle, MT_DISCONNECT, Event->params.nl.d3msgdata->PRO, 0, 0, 0);
            CheckCallInfoRetain(Call, Event->params.nl.d3msgdata, MT_DISCONNECT);
            Send_D3N_MSG_DISCONNECT(Call->cr, Call->d2handle, Event->params.nl.d3msgdata); /* mit ProgressIndicator inband signalling available */
            StartTone(Call->ControllerData, Call->BChanData, NTTone_Busy);
            D3N_TimerStart(Call, T306);
        }
        else {
            /*neg*/
            DisconnectBChannel(Call->CallHandle, Call->BChanData);
            CheckCallInfoRetain(Call, Event->params.nl.d3msgdata, MT_DISCONNECT);
            Send_D3N_MSG_DISCONNECT(Call->cr, Call->d2handle, Event->params.nl.d3msgdata);
            D3N_TimerStart(Call, T305);
        }
        break;

    case D3N_MSG_RELEASE:
        D3N_TimerStop(Call, T302);
        Send_NL_RELEASE_IND(Call->CallHandle, Event->params.d3.d3msgdata);
        ReleaseBChannel(Call->d2handle, Call->CallHandle, Call->BChanData);
        Send_D3N_MSG_RELEASE_COMPLETE(Call->cr, Event->params.d3.d2handle, d3msgdata);
        ReleaseCall(Call);
        break;

    case D3N_MSG_DISCONNECT:
        D3N_TimerStop(Call, T302);
        DisconnectBChannel(Call->CallHandle, Call->BChanData);
        D3N_SetState(Call, CSN_11_disconnect_request);
		SendProgressInfo(Call->CallHandle, MT_DISCONNECT, Event->params.d3.d3msgdata->PRO,
														  Event->params.d3.d3msgdata->CAUSE, 
														  Event->params.d3.d3msgdata->UU, 
														  Event->params.d3.d3msgdata->FAC);
        Send_NL_DISCONNECT_IND(Call->CallHandle, Event->params.d3.d3msgdata);
        break;

    case D3E_TIMEOUT_T302:
        if (!IsCallInfoDefinitelyIncomplete(Call)) {
            /* nicht unvollständig */
            if (Call->IsAudioCall && (Call->BChanData != NULL))
                GeneratePRO(d3msgdata->PRO, D3_PD_IN_BAND_INFORMATION_OR_APPROPRIATE_PATTERN_NOW_AVAILABLE);
            SendProgressInfo(Call->CallHandle, MT_CALL_PROCEEDING, 0, 0, 0, 0);
            Send_D3N_MSG_CALL_PROCEEDING(Call->cr, Call->d2handle, d3msgdata);
            D3N_SetState(Call, CSN_03_outgoing_call_proceeding);
            Send_NL_TIMEOUT_IND(Call->CallHandle, T302);
            break;
        }
        D3N_SetState(Call, CSN_12_disconnect_indication);
        GenerateCAUSE(d3msgdata->CAUSE, D3_TimerExpired);            
        if (D3N_GlobalData.ToneOption && Call->IsAudioCall && (Call->BChanData != NULL)) {
            GeneratePRO(d3msgdata->PRO, D3_PD_IN_BAND_INFORMATION_OR_APPROPRIATE_PATTERN_NOW_AVAILABLE);
            SendProgressInfo(Call->CallHandle, MT_DISCONNECT, d3msgdata->PRO, 0, 0, 0);
            CheckCallInfoRetain(Call, d3msgdata, MT_DISCONNECT);
            Send_D3N_MSG_DISCONNECT(Call->cr, Call->d2handle, d3msgdata); /* mit ProgressIndicator inband signalling available */
            StartTone(Call->ControllerData, Call->BChanData, NTTone_Busy);
            D3N_TimerStart(Call, T306);
        }
        else {
            /*neg*/
            DisconnectBChannel(Call->CallHandle, Call->BChanData);
            CheckCallInfoRetain(Call, d3msgdata, MT_DISCONNECT);
            Send_D3N_MSG_DISCONNECT(Call->cr, Call->d2handle, d3msgdata);
            D3N_TimerStart(Call, T305);
        }
        break;

    default:
        if (IsD3Message(Event)) {
            D3N_UnexpectedD3Message(Call, Event);
            break;
        }
        TRC(DL_ERR, ("Unhandled Event(%s) in State(%s)\n",
                    Name_D3N_Events_t(Event->event),
                    Name_CallState_Network_t_(Call->state)) );
        break;
    }
    free_d3msgdata(d3msgdata);
    return Result;
}
/*---------------------------------------------------------------------------*\
 * State 3: Outgoing Call Proceeding
\*---------------------------------------------------------------------------*/
D3N_Error D3N_State_3(D3N_CallData_t *Call, D3N_EventData_t *Event)
{
    D3N_MSGDATA *d3msgdata = alloc_d3msgdata();
    D3N_Error Result = D3NERR_ok;

    if (d3msgdata == 0) return D3NERR_alloc_error;
    switch (Event->event) {
    case D3N_MSG_INFORMATION:
        Send_NL_INFO_IND(Call->CallHandle, Event->params.d3.d3msgdata);
        break;

    case D3E_NL_INFO_REQ:
        Send_D3N_MSG_INFORMATION(Call->cr, Call->d2handle, Event->params.nl.d3msgdata);
        break;

    case D3E_NL_ALERTING_REQ:
        D3N_SetState(Call, CSN_04_call_delivered);
        if (Call->IsAudioCall && (Call->BChanData != NULL))
            GeneratePRO(Event->params.nl.d3msgdata->PRO, D3_PD_IN_BAND_INFORMATION_OR_APPROPRIATE_PATTERN_NOW_AVAILABLE);
        SendProgressInfo(Call->CallHandle, MT_ALERTING, Event->params.nl.d3msgdata->PRO, 0, 0, 0);
        CheckCallInfoRetain(Call, Event->params.nl.d3msgdata, MT_ALERTING);
        Send_D3N_MSG_ALERTING(Call->cr, Call->d2handle, Event->params.nl.d3msgdata);
        if (D3N_GlobalData.ToneOption && Call->IsAudioCall && (Call->BChanData != NULL))
            StartTone(Call->ControllerData, Call->BChanData, NTTone_Alert);
        break;

    case D3E_NL_SETUP_RESP:
        D3N_SetState(Call, CSN_10_active);
        Send_D3N_MSG_CONNECT(Call->cr, Call->d2handle, Event->params.nl.d3msgdata);
        break;

    case D3N_MSG_DISCONNECT:
        DisconnectBChannel(Call->CallHandle, Call->BChanData);
        D3N_SetState(Call, CSN_11_disconnect_request);
		SendProgressInfo(Call->CallHandle, MT_DISCONNECT, Event->params.d3.d3msgdata->PRO,
														  Event->params.d3.d3msgdata->CAUSE, 
														  Event->params.d3.d3msgdata->UU, 
														  Event->params.d3.d3msgdata->FAC);
        Send_NL_DISCONNECT_IND(Call->CallHandle, Event->params.d3.d3msgdata);
        break;

    case D3N_MSG_RELEASE:
        Send_NL_RELEASE_IND(Call->CallHandle, Event->params.d3.d3msgdata);
        ReleaseBChannel(Call->d2handle, Call->CallHandle, Call->BChanData);
        Send_D3N_MSG_RELEASE_COMPLETE(Call->cr, Event->params.d3.d2handle, d3msgdata);
        ReleaseCall(Call);
        break;

    case D3E_NL_PROGRESS_REQ:
        D3N_TimerStop(Call, T302);
        SendProgressInfo(Call->CallHandle, MT_PROGRESS, Event->params.nl.d3msgdata->PRO, 0, 0, 0);
        Send_D3N_MSG_PROGRESS(Call->cr, Call->d2handle, Event->params.nl.d3msgdata);
        break;

    case D3E_NL_DISCONNECT_REQ:
        D3N_SetState(Call, CSN_12_disconnect_indication);
        if (Event->params.nl.d3msgdata->CAUSE[0] == 0)
            GenerateCAUSE(Event->params.nl.d3msgdata->CAUSE, D3_NormalCallClearing);
        if (D3N_GlobalData.ToneOption && Call->IsAudioCall && (Call->BChanData != NULL)) {
            /*pos*/
            GeneratePRO(Event->params.nl.d3msgdata->PRO, D3_PD_IN_BAND_INFORMATION_OR_APPROPRIATE_PATTERN_NOW_AVAILABLE);
            SendProgressInfo(Call->CallHandle, MT_DISCONNECT, Event->params.nl.d3msgdata->PRO, 0, 0, 0);
            CheckCallInfoRetain(Call, Event->params.nl.d3msgdata, MT_DISCONNECT);
            Send_D3N_MSG_DISCONNECT(Call->cr, Call->d2handle, Event->params.nl.d3msgdata); /* mit ProgressIndicator inband signalling available */
            StartTone(Call->ControllerData, Call->BChanData, NTTone_Busy);
            D3N_TimerStart(Call, T306);
        }
        else {
            /*neg*/
            DisconnectBChannel(Call->CallHandle, Call->BChanData);
            CheckCallInfoRetain(Call, Event->params.nl.d3msgdata, MT_DISCONNECT);
            Send_D3N_MSG_DISCONNECT(Call->cr, Call->d2handle, Event->params.nl.d3msgdata);
            D3N_TimerStart(Call, T305);
        }
        break;

    case D3E_NL_RELEASE_REQ:
        D3N_SetState(Call, CSN_19_release_request);
        Send_D3N_MSG_RELEASE(Call->cr, Call->d2handle, Event->params.nl.d3msgdata);
        ReleaseBChannel(Call->d2handle, Call->CallHandle, Call->BChanData);
        Call->BChanData = NULL;
        D3N_TimerStart(Call, T308);
        break;

    case D3N_MSG_RELEASE_COMPLETE:
        ReleaseBChannel(Call->d2handle, Call->CallHandle, Call->BChanData);
        Send_NL_RELEASE_IND(Call->CallHandle, Event->params.d3.d3msgdata);
        ReleaseCall(Call);
        break;

    default:
        if (IsD3Message(Event)) {
            D3N_UnexpectedD3Message(Call, Event);
            break;
        }
        TRC(DL_ERR, ("Unhandled Event(%s) in State(%s)\n",
                    Name_D3N_Events_t(Event->event),
                    Name_CallState_Network_t_(Call->state)) );
        break;
    }
    free_d3msgdata(d3msgdata);
    return Result;
}
/*---------------------------------------------------------------------------*\
 * State 4: Call Delivered
\*---------------------------------------------------------------------------*/
D3N_Error D3N_State_4(D3N_CallData_t *Call, D3N_EventData_t *Event)
{
    D3N_MSGDATA *d3msgdata = alloc_d3msgdata();
    D3N_Error Result = D3NERR_ok;

    if (d3msgdata == 0) return D3NERR_alloc_error;
    switch (Event->event) {
    case D3E_NL_PROGRESS_REQ:
        D3N_TimerStop(Call, T302);
        SendProgressInfo(Call->CallHandle, MT_PROGRESS, Event->params.nl.d3msgdata->PRO, 0, 0, 0);
        Send_D3N_MSG_PROGRESS(Call->cr, Call->d2handle, Event->params.nl.d3msgdata);
        break;

    case D3N_MSG_INFORMATION:
        Send_NL_INFO_IND(Call->CallHandle, Event->params.d3.d3msgdata);
        break;

    case D3E_NL_INFO_REQ:
        Send_D3N_MSG_INFORMATION(Call->cr, Call->d2handle, Event->params.nl.d3msgdata);
        break;

    case D3E_NL_SETUP_RESP:
        D3N_SetState(Call, CSN_10_active);
        Send_D3N_MSG_CONNECT(Call->cr, Call->d2handle, Event->params.nl.d3msgdata);
        break;

    case D3N_MSG_RELEASE_COMPLETE:
        ReleaseBChannel(Call->d2handle, Call->CallHandle, Call->BChanData);
        Send_NL_RELEASE_IND(Call->CallHandle, Event->params.d3.d3msgdata);
        ReleaseCall(Call);
        break;

    case D3N_MSG_DISCONNECT:
        DisconnectBChannel(Call->CallHandle, Call->BChanData);
        D3N_SetState(Call, CSN_11_disconnect_request);
		SendProgressInfo(Call->CallHandle, MT_DISCONNECT, Event->params.d3.d3msgdata->PRO,
														  Event->params.d3.d3msgdata->CAUSE, 
														  Event->params.d3.d3msgdata->UU, 
														  Event->params.d3.d3msgdata->FAC);
        Send_NL_DISCONNECT_IND(Call->CallHandle, Event->params.d3.d3msgdata);
        break;

    case D3N_MSG_RELEASE:
        Send_NL_RELEASE_IND(Call->CallHandle, Event->params.d3.d3msgdata);
        ReleaseBChannel(Call->d2handle, Call->CallHandle, Call->BChanData);
        Send_D3N_MSG_RELEASE_COMPLETE(Call->cr, Event->params.d3.d2handle, d3msgdata);
        ReleaseCall(Call);
        break;

    case D3E_NL_RELEASE_REQ:
        D3N_SetState(Call, CSN_19_release_request);
        Send_D3N_MSG_RELEASE(Call->cr, Call->d2handle, Event->params.nl.d3msgdata);
        ReleaseBChannel(Call->d2handle, Call->CallHandle, Call->BChanData);
        Call->BChanData = NULL;
        D3N_TimerStart(Call, T308);
        break;

    case D3E_NL_DISCONNECT_REQ:
        D3N_SetState(Call, CSN_12_disconnect_indication);
        if (Event->params.nl.d3msgdata->CAUSE[0] == 0)
            GenerateCAUSE(Event->params.nl.d3msgdata->CAUSE, D3_NormalCallClearing);
        if (D3N_GlobalData.ToneOption && Call->IsAudioCall && (Call->BChanData != NULL)) {
            /*pos*/
            GeneratePRO(Event->params.nl.d3msgdata->PRO, D3_PD_IN_BAND_INFORMATION_OR_APPROPRIATE_PATTERN_NOW_AVAILABLE);
            SendProgressInfo(Call->CallHandle, MT_DISCONNECT, Event->params.nl.d3msgdata->PRO, 0, 0, 0);
            CheckCallInfoRetain(Call, Event->params.nl.d3msgdata, MT_DISCONNECT);
            Send_D3N_MSG_DISCONNECT(Call->cr, Call->d2handle, Event->params.nl.d3msgdata); /* mit ProgressIndicator inband signalling available */
            StartTone(Call->ControllerData, Call->BChanData, NTTone_Busy);
            D3N_TimerStart(Call, T306);
        }
        else {
            /*neg*/
            DisconnectBChannel(Call->CallHandle, Call->BChanData);
            CheckCallInfoRetain(Call, Event->params.nl.d3msgdata, MT_DISCONNECT);
            Send_D3N_MSG_DISCONNECT(Call->cr, Call->d2handle, Event->params.nl.d3msgdata);
            D3N_TimerStart(Call, T305);
        }
        break;

    default:
        if (IsD3Message(Event)) {
            D3N_UnexpectedD3Message(Call, Event);
            break;
        }
        TRC(DL_ERR, ("Unhandled Event(%s) in State(%s)\n",
                    Name_D3N_Events_t(Event->event),
                    Name_CallState_Network_t_(Call->state)) );
        break;
    }
    free_d3msgdata(d3msgdata);
    return Result;
}
/*---------------------------------------------------------------------------*\
 * State 6: Call Present
\*---------------------------------------------------------------------------*/
D3N_Error D3N_State_6(D3N_CallData_t *Call, D3N_EventData_t *Event)
{
    D3N_MSGDATA *d3msgdata = alloc_d3msgdata();
    D3N_Error Result = D3NERR_ok;
    D3N_CallData_t *ICall;
    unsigned Cause;

    if (d3msgdata == 0) return D3NERR_alloc_error;
    switch (Event->event) {
    case D3N_MSG_RELEASE_COMPLETE:
        if (IsBroadcastSetupReq(Call)) {
            Call->ReleaseCompleteReceived = 1;
            SaveCause(Call, ExtractCauseValue(Event->params.d3.d3msgdata->CAUSE));
            SendProgressInfo(Call->CallHandle, MT_PROGRESS, 0, Event->params.d3.d3msgdata->CAUSE, 
                                                               Event->params.d3.d3msgdata->UU, 
															   Event->params.d3.d3msgdata->FAC);
            break;
        }
        D3N_TimerStop(Call, T303);
        Send_NL_RELEASE_IND(Call->CallHandle, Event->params.d3.d3msgdata);
        ReleaseBChannel(Call->d2handle, Call->CallHandle, Call->BChanData);
        ReleaseCall(Call);
        break;

    case D3N_MSG_RELEASE:
        if (IsBroadcastSetupReq(Call)) {
            /*pos*/
            Send_D3N_MSG_RELEASE_COMPLETE(Call->cr, Event->params.d3.d2handle, d3msgdata);
            break;
        }
        D3N_TimerStop(Call, T303);
        Send_NL_RELEASE_IND(Call->CallHandle, Event->params.d3.d3msgdata);
        Send_D3N_MSG_RELEASE_COMPLETE(Call->cr, Event->params.d3.d2handle, d3msgdata);
        ReleaseBChannel(Call->d2handle, Call->CallHandle, Call->BChanData);
        ReleaseCall(Call);
        break;

    case D3E_TIMEOUT_T303:
        if (D3N_TimerIsFirstTimeout(Call, T303)) {
            /*pos*/
            if (!IsBroadcastSetupReq(Call)) {
                /*neg*/
				Send_D3N_StoredSETUP(Call);
				D3N_TimerStartAgain(Call, T303);
				break;
            } else {
            	if (!Call->ReleaseCompleteReceived) {
            	    /*neg*/
            	    Send_D3N_StoredSETUP(Call);
            	    D3N_TimerStartAgain(Call, T303);
            	    D3N_TimerRestart(Call, T312);
            	    break;
            	}
            	Call->ReleaseCompleteReceived = 0;
            	ReleaseBChannel(Call->d2handle, Call->CallHandle, Call->BChanData);
            	Call->BChanData = NULL;
            	D3N_SetState(Call, CSN_22_call_abort);
            	GenerateCAUSE(d3msgdata->CAUSE, Call->SavedCause);
            	Send_NL_RELEASE_IND(Call->CallHandle, d3msgdata);
            	break;
			}
        }
        GenerateCAUSE(d3msgdata->CAUSE, D3_NoUserResponding);
        if (!IsBroadcastSetupReq(Call)) {
            /*neg*/
            if (Call->IsAudioCall && (Call->BChanData != NULL))
                GeneratePRO(d3msgdata->PRO, D3_PD_IN_BAND_INFORMATION_OR_APPROPRIATE_PATTERN_NOW_AVAILABLE);
            SendProgressInfo(Call->CallHandle, MT_DISCONNECT, d3msgdata->PRO, 0, 0, 0);
            CheckCallInfoRetain(Call, d3msgdata, MT_DISCONNECT);
            Send_D3N_MSG_DISCONNECT(Call->cr, Call->d2handle, d3msgdata);
            if (D3N_GlobalData.ToneOption && Call->IsAudioCall && (Call->BChanData != NULL))
                StartTone(Call->ControllerData, Call->BChanData, NTTone_Busy);
            D3N_TimerStart(Call, T306);
            D3N_SetState(Call, CSN_12_disconnect_indication);
            Send_NL_DISCONNECT_IND(Call->CallHandle, d3msgdata);
            break;
        }
        /* CallAbort() */
        ReleaseBChannel(Call->d2handle, Call->CallHandle, Call->BChanData);
        Call->BChanData = NULL;
        D3N_SetState(Call, CSN_22_call_abort);
        Send_NL_RELEASE_IND(Call->CallHandle, d3msgdata);
        break;

    case D3E_NL_RELEASE_REQ:
        D3N_TimerStop(Call, T303);
        if (IsBroadcastSetupReq(Call)) {
            /*pos*/
            /* CallAbort() */
            ReleaseBChannel(Call->d2handle, Call->CallHandle, Call->BChanData);
            Call->BChanData = NULL;
            D3N_SetState(Call, CSN_22_call_abort);
            Send_NL_RELEASE_IND(Call->CallHandle, d3msgdata);
            break;
        }
        D3N_SetState(Call, CSN_19_release_request);
        Send_D3N_MSG_RELEASE(Call->cr, Call->d2handle, Event->params.nl.d3msgdata);
        D3N_TimerStart(Call, T308);
        break;

    case D3E_NL_DISCONNECT_REQ:
        D3N_TimerStop(Call, T303);
        if (IsBroadcastSetupReq(Call)) {
            /*pos*/
            /* CallAbort() */
            ReleaseBChannel(Call->d2handle, Call->CallHandle, Call->BChanData);
            Call->BChanData = NULL;
            D3N_SetState(Call, CSN_22_call_abort);
            Send_NL_RELEASE_IND(Call->CallHandle, d3msgdata);
            break;
        }
        D3N_SetState(Call, CSN_12_disconnect_indication);
        if (Event->params.nl.d3msgdata->CAUSE[0] == 0)
            GenerateCAUSE(Event->params.nl.d3msgdata->CAUSE, D3_NormalCallClearing);
        if (D3N_GlobalData.ToneOption && Call->IsAudioCall && (Call->BChanData != NULL)) {
            /*pos*/
            GeneratePRO(Event->params.nl.d3msgdata->PRO, D3_PD_IN_BAND_INFORMATION_OR_APPROPRIATE_PATTERN_NOW_AVAILABLE);
            SendProgressInfo(Call->CallHandle, MT_DISCONNECT, Event->params.nl.d3msgdata->PRO, 0, 0, 0);
            CheckCallInfoRetain(Call, Event->params.nl.d3msgdata, MT_DISCONNECT);
            Send_D3N_MSG_DISCONNECT(Call->cr, Call->d2handle, Event->params.nl.d3msgdata); /* mit ProgressIndicator inband signalling available */
            StartTone(Call->ControllerData, Call->BChanData, NTTone_Busy);
            D3N_TimerStart(Call, T306);
        }
        else {
            /*neg*/
            DisconnectBChannel(Call->CallHandle, Call->BChanData);
            CheckCallInfoRetain(Call, Event->params.nl.d3msgdata, MT_DISCONNECT);
            Send_D3N_MSG_DISCONNECT(Call->cr, Call->d2handle, Event->params.nl.d3msgdata);
            D3N_TimerStart(Call, T305);
        }
        break;

    case D3E_INT_RELEASE_COMPLETE_IND: /*CES*/
        DeleteCES(Event->params.intern.ICall);
        break;

    case D3N_MSG_SETUP_ACKNOWLEDGE:
        SendProgressInfo(Call->CallHandle, MT_SETUP_ACKNOWLEDGE, Event->params.d3.d3msgdata->PRO, 0, 0, 0);
        if (IsBroadcastSetupReq(Call)) {
            /*pos*/
            if (!IsChannelOK(Call, Event->params.d3.d2handle, Event->params.d3.d3msgdata->CHI, &Cause, 0)) {
                /*neg*/
                ICall = CreateCES(Call, Event->params.d3.d2handle);
                GenerateCAUSE(d3msgdata->CAUSE, Cause);
                Send_INT_RELEASE_REQ(ICall, d3msgdata); /* CES */
                break;
            }
            D3N_TimerStop(Call, T303);
            D3N_SetState(Call, CSN_25_overlap_receiving);
            ICall = CreateCES(Call, Event->params.d3.d2handle);
            Send_INT_SETUP_ACK_REQ(ICall);
            D3N_TimerStart(Call, T304);
            Send_NL_MORE_INFO_IND(Call->CallHandle, Event->params.d3.d3msgdata);
            break;
        }
        D3N_TimerStop(Call, T303);
        if (IsChannelOK(Call, Event->params.d3.d2handle, Event->params.d3.d3msgdata->CHI, &Cause, 0)) {
            /*pos*/
            D3N_TimerStart(Call, T304);
            D3N_SetState(Call, CSN_25_overlap_receiving);
            Send_NL_MORE_INFO_IND(Call->CallHandle, Event->params.d3.d3msgdata);
            break;
        }
        D3N_SetState(Call, CSN_19_release_request);
        GenerateCAUSE(d3msgdata->CAUSE, Cause);
        Send_D3N_MSG_RELEASE(Call->cr, Event->params.d3.d2handle, d3msgdata);
        D3N_TimerStart(Call, T308);
        Send_NL_RELEASE_IND(Call->CallHandle, d3msgdata);
        break;

    case D3N_MSG_CALL_PROCEEDING:
        if (IsBroadcastSetupReq(Call)) {
            /*pos*/
            if (!IsChannelOK(Call, Event->params.d3.d2handle, Event->params.d3.d3msgdata->CHI, &Cause, 0)) {
                /*neg*/
                ICall = CreateCES(Call, Event->params.d3.d2handle);
                GenerateCAUSE(d3msgdata->CAUSE, Cause);
                Send_INT_RELEASE_REQ(ICall, d3msgdata); /* CES */
                break;
            }
            D3N_TimerStop(Call, T303);
            D3N_SetState(Call, CSN_09_incoming_call_proceeding);
            ICall = CreateCES(Call, Event->params.d3.d2handle);
            SendProgressInfo(Call->CallHandle, MT_CALL_PROCEEDING, Event->params.d3.d3msgdata->PRO, 0, 0, 0);
            Send_INT_CALL_PROC_REQ(ICall);
            D3N_TimerStart(Call, T310);
            Send_NL_PROCEEDING_IND(Call->CallHandle, Event->params.d3.d3msgdata);
            break;
        }
        D3N_TimerStop(Call, T303);
        if (IsChannelOK(Call, Event->params.d3.d2handle, Event->params.d3.d3msgdata->CHI, &Cause, 0)) {
            /*pos*/
            D3N_TimerStart(Call, T310);
            D3N_SetState(Call, CSN_09_incoming_call_proceeding);
            SendProgressInfo(Call->CallHandle, MT_CALL_PROCEEDING, Event->params.d3.d3msgdata->PRO, 0, 0, 0);
            Send_NL_PROCEEDING_IND(Call->CallHandle, Event->params.d3.d3msgdata);
            break;
        }
        D3N_SetState(Call, CSN_19_release_request);
        GenerateCAUSE(d3msgdata->CAUSE, Cause);
        Send_D3N_MSG_RELEASE(Call->cr, Event->params.d3.d2handle, d3msgdata);
        D3N_TimerStart(Call, T308);
        Send_NL_RELEASE_IND(Call->CallHandle, d3msgdata);
        break;

    case D3N_MSG_ALERTING:
        if (IsBroadcastSetupReq(Call)) {
            /*pos*/
            if (!IsChannelOK(Call, Event->params.d3.d2handle, Event->params.d3.d3msgdata->CHI, &Cause, 0)) {
                /*neg*/
                ICall = CreateCES(Call, Event->params.d3.d2handle);
                GenerateCAUSE(d3msgdata->CAUSE, Cause);
                Send_INT_RELEASE_REQ(ICall, d3msgdata); /* CES */
                break;
            }
            D3N_TimerStop(Call, T303);
            D3N_SetState(Call, CSN_07_call_received);
            ICall = CreateCES(Call, Event->params.d3.d2handle);
            SendProgressInfo(Call->CallHandle, MT_ALERTING, Event->params.d3.d3msgdata->PRO, 0, 
                                                            Event->params.d3.d3msgdata->UU, 
															Event->params.d3.d3msgdata->FAC);
            Send_INT_ALERTING_REQ(ICall);
            D3N_TimerStart(Call, T301);
            Send_NL_ALERTING_IND(Call->CallHandle, Event->params.d3.d3msgdata);
            if (D3N_GlobalData.ToneOption && Call->IsAudioCall && (Call->BChanData != NULL))
                StartTone(Call->ControllerData, Call->BChanData, NTTone_Alert);
            break;
        }
        D3N_TimerStop(Call, T303);
        if (IsChannelOK(Call, Event->params.d3.d2handle, Event->params.d3.d3msgdata->CHI, &Cause, 0)) {
            /*pos*/
            D3N_TimerStart(Call, T301);
            D3N_SetState(Call, CSN_07_call_received);
            SendProgressInfo(Call->CallHandle, MT_ALERTING, Event->params.d3.d3msgdata->PRO, 0, 
                                                            Event->params.d3.d3msgdata->UU, 
															Event->params.d3.d3msgdata->FAC);
            Send_NL_ALERTING_IND(Call->CallHandle, Event->params.d3.d3msgdata);
            if (D3N_GlobalData.ToneOption && Call->IsAudioCall && (Call->BChanData != NULL))
                StartTone(Call->ControllerData, Call->BChanData, NTTone_Alert);
            break;
        }
        D3N_SetState(Call, CSN_19_release_request);
        GenerateCAUSE(d3msgdata->CAUSE, Cause);
        Send_D3N_MSG_RELEASE(Call->cr, Event->params.d3.d2handle, d3msgdata);
        D3N_TimerStart(Call, T308);
        Send_NL_RELEASE_IND(Call->CallHandle, d3msgdata);
        break;

    case D3N_MSG_CONNECT:
        if (IsBroadcastSetupReq(Call)) {
            /*pos*/
            if (!IsChannelOK(Call, Event->params.d3.d2handle, Event->params.d3.d3msgdata->CHI, &Cause, 1 /*ForceBChannelAlloc*/)) {
                /*neg*/
                ICall = CreateCES(Call, Event->params.d3.d2handle);
                GenerateCAUSE(d3msgdata->CAUSE, Cause);
                Send_INT_RELEASE_REQ(ICall, d3msgdata); /* CES */
				if (Call->ChannelUsage == D3N_UseNoChannel) {
            		SendProgressInfo(Call->CallHandle, MT_DISCONNECT, 0, d3msgdata->CAUSE, 0, 0);
	            	D3N_SetState(Call, CSN_22_call_abort);
	            	Send_NL_RELEASE_IND(Call->CallHandle, d3msgdata);
				}
                break;
            }   
            D3N_TimerStop(Call, T303);
            D3N_SetState(Call, CSN_08_connect_request);
            ICall = CreateCES(Call, Event->params.d3.d2handle);
            PreselectCES(ICall);
            Send_INT_CONNECT_REQ(ICall);
            Send_NL_SETUP_CONF(Call->CallHandle, Event->params.d3.d3msgdata);
            break;
        }
        D3N_TimerStop(Call, T303);
        if (IsChannelOK(Call, Event->params.d3.d2handle, Event->params.d3.d3msgdata->CHI, &Cause, 1 /*ForceBChannelAlloc*/)) {
            /*pos*/
            D3N_SetState(Call, CSN_08_connect_request);
            Send_NL_SETUP_CONF(Call->CallHandle, Event->params.d3.d3msgdata);
            break;
        }
        D3N_SetState(Call, CSN_19_release_request);
        GenerateCAUSE(d3msgdata->CAUSE, Cause);
        Send_D3N_MSG_RELEASE(Call->cr, Event->params.d3.d2handle, d3msgdata);
        D3N_TimerStart(Call, T308);
        Send_NL_RELEASE_IND(Call->CallHandle, d3msgdata);
        break;

    case D3E_NL_INFO_REQ:
        /* TODO (wichtig): Save event until end of transition ??? */
        break;

    default:
        if (IsD3Message(Event)) {
            D3N_UnexpectedD3Message(Call, Event);
            break;
        }
        TRC(DL_ERR, ("Unhandled Event(%s) in State(%s)\n",
                    Name_D3N_Events_t(Event->event),
                    Name_CallState_Network_t_(Call->state)) );
        break;
    }
    free_d3msgdata(d3msgdata);
    return Result;
}
/*---------------------------------------------------------------------------*\
 * State 7: Call Received
\*---------------------------------------------------------------------------*/
D3N_Error D3N_State_7(D3N_CallData_t *Call, D3N_EventData_t *Event)
{
    D3N_CallData_t *ICall;
    D3N_MSGDATA *d3msgdata = alloc_d3msgdata();
    D3N_Error Result = D3NERR_ok;
    unsigned Cause;

    if (d3msgdata == 0) return D3NERR_alloc_error;
    switch (Event->event) {
    case D3N_MSG_RELEASE_COMPLETE:
        if (IsBroadcastSetupReq(Call)) {
            /*pos*/
            SendProgressInfo(Call->CallHandle, MT_PROGRESS, 0, Event->params.d3.d3msgdata->CAUSE, 
                                                               Event->params.d3.d3msgdata->UU, 
															   Event->params.d3.d3msgdata->FAC);
            break;
        }
        D3N_TimerStop(Call, T301);
        ReleaseBChannel(Call->d2handle, Call->CallHandle, Call->BChanData);
        Send_NL_RELEASE_IND(Call->CallHandle, Event->params.d3.d3msgdata);
        ReleaseCall(Call);
        break;

    case D3N_MSG_DISCONNECT:
        if (IsBroadcastSetupReq(Call)) {
            /*pos*/
            GenerateCAUSE(d3msgdata->CAUSE, D3_MsgNotCompatibleWithCallState);
            GenerateCALL_STATE(d3msgdata->CALL_STATE, CSN_06_call_present);
            Send_D3N_MSG_STATUS(Call->cr, Event->params.d3.d2handle, d3msgdata);
            break;
        }                
        D3N_TimerStop(Call, T301);
        DisconnectBChannel(Call->CallHandle, Call->BChanData);
        D3N_SetState(Call, CSN_11_disconnect_request);
		SendProgressInfo(Call->CallHandle, MT_DISCONNECT, Event->params.d3.d3msgdata->PRO,
														  Event->params.d3.d3msgdata->CAUSE, 
														  Event->params.d3.d3msgdata->UU, 
														  Event->params.d3.d3msgdata->FAC);
        Send_NL_DISCONNECT_IND(Call->CallHandle, Event->params.d3.d3msgdata);
        break;
        
    case D3E_INT_RELEASE_COMPLETE_IND:
        DeleteCES(Event->params.intern.ICall);
        break;

    case D3N_MSG_RELEASE:
        if (IsBroadcastSetupReq(Call)) {
            /*pos*/
            SendProgressInfo(Call->CallHandle, MT_PROGRESS, 0, Event->params.d3.d3msgdata->CAUSE, 
                                                               Event->params.d3.d3msgdata->UU, 
														       Event->params.d3.d3msgdata->FAC);
            Send_D3N_MSG_RELEASE_COMPLETE(Call->cr, Event->params.d3.d2handle, d3msgdata);
            break;
        }
        Send_NL_RELEASE_IND(Call->CallHandle, Event->params.d3.d3msgdata);
        Send_D3N_MSG_RELEASE_COMPLETE(Call->cr, Event->params.d3.d2handle, d3msgdata);
        D3N_TimerStop(Call, T301);
        ReleaseBChannel(Call->d2handle, Call->CallHandle, Call->BChanData);
        ReleaseCall(Call);
        break;

    case D3E_NL_RELEASE_REQ:
        if (!IsBroadcastSetupReq(Call)) {
            /*neg*/
            D3N_SetState(Call, CSN_19_release_request);
            Send_D3N_MSG_RELEASE(Call->cr, Call->d2handle, Event->params.nl.d3msgdata);
            D3N_TimerStop(Call, T301);
            D3N_TimerStart(Call, T308);
            break;
        }
        goto STATE_7_RELEASE_ALL_CES;

    case D3E_TIMEOUT_T301:
        Send_NL_TIMEOUT_IND(Call->CallHandle, T301);   
        /* für die weitere Verarbeitung so tun als wäre ein NL Event angekomen */
        Event->params.nl.CallHandle = Call->CallHandle;
        Event->params.nl.d3msgdata = d3msgdata;
        /*--- kein break ---*/

    case D3E_NL_DISCONNECT_REQ:
        if (!IsBroadcastSetupReq(Call)) {
            /*neg*/
            D3N_SetState(Call, CSN_12_disconnect_indication);
            if (Event->params.nl.d3msgdata->CAUSE[0] == 0)
                GenerateCAUSE(Event->params.nl.d3msgdata->CAUSE, D3_NormalCallClearing);
            if (Call->IsAudioCall && (Call->BChanData != NULL))
                GeneratePRO(Event->params.nl.d3msgdata->PRO, D3_PD_IN_BAND_INFORMATION_OR_APPROPRIATE_PATTERN_NOW_AVAILABLE);
            SendProgressInfo(Call->CallHandle, MT_DISCONNECT, Event->params.nl.d3msgdata->PRO, 0, 0, 0);
            CheckCallInfoRetain(Call, Event->params.nl.d3msgdata, MT_DISCONNECT);
            Send_D3N_MSG_DISCONNECT(Call->cr, Call->d2handle, Event->params.nl.d3msgdata);
            if (D3N_GlobalData.ToneOption && Call->IsAudioCall && (Call->BChanData != NULL))
                StartTone(Call->ControllerData, Call->BChanData, NTTone_Busy);
            D3N_TimerStop(Call, T301);
            D3N_TimerStart(Call, T305);
            break;
        }

STATE_7_RELEASE_ALL_CES:

        if (D3N_IsTimerRunning(Call, T312)) {
            /*pos*/
            D3N_SetState(Call, CSN_22_call_abort);
        }
        else 
            D3N_SetState(Call, CSN_00_null_state);

        D3N_TimerStop(Call, T301);
        ReleaseBChannel(Call->d2handle, Call->CallHandle, Call->BChanData);
        Call->BChanData = NULL;
        Send_INT_RELEASE_REQ_ToAllCES(Call, Event->params.nl.d3msgdata);
        Send_NL_RELEASE_IND(Call->CallHandle, 0);
        break;

    case D3N_MSG_CONNECT:
        if (!IsBroadcastSetupReq(Call)) {
            /*neg*/
            D3N_SetState(Call, CSN_08_connect_request);
            D3N_TimerStop(Call, T301);
            Send_NL_CONNECT_IND(Call->CallHandle, Event->params.d3.d3msgdata);
            break;
        }
        if (!IsChannelOK(Call, Event->params.d3.d2handle, Event->params.d3.d3msgdata->CHI, &Cause, 1 /*ForceBChannelAlloc*/)) {
            /*neg*/
            ICall = CreateCES(Call, Event->params.d3.d2handle);
            GenerateCAUSE(d3msgdata->CAUSE, Cause);
			if (Call->ChannelUsage == D3N_UseNoChannel) {
            	SendProgressInfo(Call->CallHandle, MT_DISCONNECT, 0, d3msgdata->CAUSE, 0, 0);
				if (D3N_IsTimerRunning(Call, T312)) {
					/*pos*/
					D3N_SetState(Call, CSN_22_call_abort);
				}
				else 
					D3N_SetState(Call, CSN_00_null_state);

				D3N_TimerStop(Call, T301);
				Send_INT_RELEASE_REQ_ToAllCES(Call, d3msgdata);
				Send_NL_RELEASE_IND(Call->CallHandle, d3msgdata);
			} else {
            	Send_INT_RELEASE_REQ(ICall, d3msgdata); /* CES */
			}
            break;
        }                       
        D3N_TimerStop(Call, T301);
        D3N_SetState(Call, CSN_08_connect_request);
        ICall = CreateCES(Call, Event->params.d3.d2handle);
        PreselectCES(ICall);
        Send_INT_CONNECT_REQ(ICall);
        Send_NL_CONNECT_IND(Call->CallHandle, Event->params.d3.d3msgdata);
        break;

    case D3N_MSG_SETUP_ACKNOWLEDGE:
        if (!IsBroadcastSetupReq(Call)) {
            /*neg*/
            GenerateCAUSE(d3msgdata->CAUSE, D3_MsgNotCompatibleWithCallState);
            GenerateCALL_STATE(d3msgdata->CALL_STATE, Call->state);
            Send_D3N_MSG_STATUS(Call->cr, Event->params.d3.d2handle, d3msgdata);
            break;
        }
        SendProgressInfo(Call->CallHandle, MT_SETUP_ACKNOWLEDGE, Event->params.d3.d3msgdata->PRO, 0, 0, 0);
        ICall = CreateCES(Call, Event->params.d3.d2handle);
        if (!IsChannelOK(Call, Event->params.d3.d2handle, Event->params.d3.d3msgdata->CHI, &Cause, 0)) {
            /*neg*/
            GenerateCAUSE(d3msgdata->CAUSE, Cause);
            Send_INT_RELEASE_REQ(ICall, d3msgdata); /* CES */
            break;
        }
        Send_INT_SETUP_ACK_REQ(ICall);
        break;
            
    case D3N_MSG_CALL_PROCEEDING:
        if (!IsBroadcastSetupReq(Call)) {
            /*neg*/
            GenerateCAUSE(d3msgdata->CAUSE, D3_MsgNotCompatibleWithCallState);
            GenerateCALL_STATE(d3msgdata->CALL_STATE, Call->state);
            Send_D3N_MSG_STATUS(Call->cr, Event->params.d3.d2handle, d3msgdata);
            break;
        }
        ICall = CreateCES(Call, Event->params.d3.d2handle);
        if (!IsChannelOK(Call, Event->params.d3.d2handle, Event->params.d3.d3msgdata->CHI, &Cause, 0)) {
            /*neg*/
            GenerateCAUSE(d3msgdata->CAUSE, Cause);
            Send_INT_RELEASE_REQ(ICall, d3msgdata); /* CES */
            break;
        }
        SendProgressInfo(Call->CallHandle, MT_CALL_PROCEEDING, Event->params.d3.d3msgdata->PRO, 0, 0, 0);
        Send_INT_CALL_PROC_REQ(ICall);
        break;
            
    case D3E_INT_PROGRESS_IND: /*CES*/
        Send_NL_PROGRESS_IND(Call->CallHandle, Event->params.intern.d3msgdata);
        break;

    case D3E_INT_INFO_IND: /*CES*/
        Send_NL_INFO_IND(Call->CallHandle, Event->params.intern.d3msgdata);
        break;

    case D3E_INT_RELEASE_IND: /*CES*/
        if (OtherCesAbleToProceed(Call, Event->params.intern.ICall) || D3N_IsTimerRunning(Call, T312)) {
            /*pos*/
            SaveCause(Call, ExtractCauseValue(Event->params.intern.d3msgdata->CAUSE));
            break;
        }
        Send_NL_RELEASE_IND(Call->CallHandle, Event->params.intern.d3msgdata);
        D3N_TimerStop(Call, T301);
        ReleaseBChannel(Call->d2handle, Call->CallHandle, Call->BChanData);
        ReleaseCall(Call);
        Result = D3NERR_call_has_been_released;
        break;

    case D3E_TIMEOUT_T312:
        if (AnyCesAbleToProceed(Call)) {
            /*pos*/
            break;
        }
        GenerateCAUSE(d3msgdata->CAUSE, Call->SavedCause);
        Send_NL_RELEASE_IND(Call->CallHandle, d3msgdata);
        D3N_TimerStop(Call, T301);
        ReleaseBChannel(Call->d2handle, Call->CallHandle, Call->BChanData);
        ReleaseCall(Call);
        break;

    case D3E_NL_INFO_REQ:
        if (!IsBroadcastSetupReq(Call)) {
            /*neg*/
            Send_D3N_MSG_INFORMATION(Call->cr, Call->d2handle, Event->params.nl.d3msgdata);
            break;
        }
        Send_INT_INFO_REQ_ToAllCES(Call, Event->params.nl.d3msgdata); /* TODO: all responding terminals ??? vermutlich okay so */
        break;

    case D3N_MSG_ALERTING:
        if (!IsBroadcastSetupReq(Call)) {
            /*neg*/
            GenerateCAUSE(d3msgdata->CAUSE, D3_MsgNotCompatibleWithCallState);
            GenerateCALL_STATE(d3msgdata->CALL_STATE, Call->state);
            Send_D3N_MSG_STATUS(Call->cr, Event->params.d3.d2handle, d3msgdata);
            break;
        }
        ICall = CreateCES(Call, Event->params.d3.d2handle);
        if (!IsChannelOK(Call, Event->params.d3.d2handle, Event->params.d3.d3msgdata->CHI, &Cause, 0)) {
            /*neg*/
            GenerateCAUSE(d3msgdata->CAUSE, Cause);
            Send_INT_RELEASE_REQ(ICall, d3msgdata); /* CES */
            break;
        }
        SendProgressInfo(Call->CallHandle, MT_ALERTING, Event->params.d3.d3msgdata->PRO, 0, 
                                                        Event->params.d3.d3msgdata->UU, 
														Event->params.d3.d3msgdata->FAC);
        Send_INT_ALERTING_REQ(ICall);
        break;

    case D3E_INT_CALL_PROC_IND: /*CES*/
    case D3E_INT_ALERTING_IND: /*CES*/
        break;

    case D3E_INT_CONNECT_IND: /*CES*/
        /* Abfrage des B-Kanals wegen anklopfen */
        if (!IsChannelOK(Call, Event->params.intern.ICall->d2handle, 
                            Event->params.intern.d3msgdata->CHI, &Cause, 1 /*ForceBChannelAlloc*/)) {
            /*neg*/
            GenerateCAUSE(d3msgdata->CAUSE, Cause);
			if (Call->ChannelUsage == D3N_UseNoChannel) {
            	SendProgressInfo(Call->CallHandle, MT_DISCONNECT, 0, d3msgdata->CAUSE, 0, 0);
				if (D3N_IsTimerRunning(Call, T312)) {
					/*pos*/
					D3N_SetState(Call, CSN_22_call_abort);
				}
				else 
					D3N_SetState(Call, CSN_00_null_state);

				D3N_TimerStop(Call, T301);
				Send_INT_RELEASE_REQ_ToAllCES(Call, d3msgdata);
				Send_NL_RELEASE_IND(Call->CallHandle, d3msgdata);
			} else {
            	Send_INT_RELEASE_REQ(Event->params.intern.ICall, d3msgdata); /* CES */
			}
            break;
        }
        PreselectCES(Event->params.intern.ICall);
        D3N_TimerStop(Call, T301);
        D3N_SetState(Call, CSN_08_connect_request);
        Send_NL_CONNECT_IND(Call->CallHandle, Event->params.intern.d3msgdata);
        break;

    case D3N_MSG_PROGRESS:
        if (!IsBroadcastSetupReq(Call)) {
            /*neg*/
            SendProgressInfo(Call->CallHandle, MT_PROGRESS, Event->params.d3.d3msgdata->PRO, Event->params.d3.d3msgdata->CAUSE, 0, 0);
            Send_NL_PROGRESS_IND(Call->CallHandle, Event->params.d3.d3msgdata);
            break;
        }
        GenerateCAUSE(d3msgdata->CAUSE, D3_MsgNotCompatibleWithCallState);
        GenerateCALL_STATE(d3msgdata->CALL_STATE, CSN_06_call_present);
        Send_D3N_MSG_STATUS(Call->cr, Event->params.d3.d2handle, d3msgdata);
        break;

    case D3N_MSG_INFORMATION:
        if (!IsBroadcastSetupReq(Call)) {
            /*neg*/
            Send_NL_INFO_IND(Call->CallHandle, Event->params.d3.d3msgdata);
            break;
        }
        GenerateCAUSE(d3msgdata->CAUSE, D3_MsgNotCompatibleWithCallState);
        GenerateCALL_STATE(d3msgdata->CALL_STATE, CSN_06_call_present);
        Send_D3N_MSG_STATUS(Call->cr, Event->params.d3.d2handle, d3msgdata);
        break;

    default:
        if (IsD3Message(Event)) {
            D3N_UnexpectedD3Message(Call, Event);
            break;
        }
        TRC(DL_ERR, ("Unhandled Event(%s) in State(%s)\n",
                    Name_D3N_Events_t(Event->event),
                    Name_CallState_Network_t_(Call->state)) );
        break;
    }
    free_d3msgdata(d3msgdata);
    return Result;
}
/*---------------------------------------------------------------------------*\
 * State 7I: Call Received
\*---------------------------------------------------------------------------*/
D3N_Error D3N_State_7I(D3N_CallData_t *ICall, D3N_EventData_t *Event)
{
    D3N_MSGDATA *d3msgdata = alloc_d3msgdata();
    D3N_Error Result = D3NERR_ok;

    if (d3msgdata == 0) return D3NERR_alloc_error;
    switch (Event->event) {
    case D3N_MSG_DISCONNECT:
        D3N_SetState(ICall, CSN_19_release_request);
        SendProgressInfo(ICall->GlobalCall->CallHandle, MT_PROGRESS, Event->params.d3.d3msgdata->PRO,
        															 Event->params.d3.d3msgdata->CAUSE, 
                                                                     Event->params.d3.d3msgdata->UU, 
																	 Event->params.d3.d3msgdata->FAC);
        Send_D3N_MSG_RELEASE(ICall->GlobalCall->cr, ICall->d2handle, d3msgdata);
        D3N_TimerStart(ICall, T308);
        Send_INT_RELEASE_IND(ICall, Event->params.d3.d3msgdata);
        break;

    case D3N_MSG_RELEASE_COMPLETE:
        SendProgressInfo(ICall->GlobalCall->CallHandle, MT_PROGRESS, 0, Event->params.d3.d3msgdata->CAUSE, 
                                                                        Event->params.d3.d3msgdata->UU, 
																		Event->params.d3.d3msgdata->FAC);
        /* möglicherweise wird hier schon der gesamte Ruf weggeräumt */
        if (Send_INT_RELEASE_IND(ICall, Event->params.d3.d3msgdata) == D3NERR_call_has_been_released)
            /* Call Struktur ab hier ungültig */
            break;
        Send_INT_RELEASE_COMPLETE_IND(ICall, Event->params.d3.d3msgdata);
        /* IndividualProcessEndsHere */
        break;

    case D3N_MSG_RELEASE:
        SendProgressInfo(ICall->GlobalCall->CallHandle, MT_PROGRESS, 0, Event->params.d3.d3msgdata->CAUSE, 
                                                                        Event->params.d3.d3msgdata->UU, 
																		Event->params.d3.d3msgdata->FAC);
        Send_D3N_MSG_RELEASE_COMPLETE(ICall->GlobalCall->cr, ICall->d2handle, Event->params.d3.d3msgdata);
        /* möglicherweise wird hier schon der gesamte Ruf weggeräumt */
        if (Send_INT_RELEASE_IND(ICall, Event->params.d3.d3msgdata) == D3NERR_call_has_been_released)
            /* Call Struktur ab hier ungültig */
            break;
        Send_INT_RELEASE_COMPLETE_IND(ICall, Event->params.d3.d3msgdata);
        /* IndividualProcessEndsHere */
        break;

    case D3N_MSG_CONNECT:
        D3N_SetState(ICall, CSN_08_connect_request);
        Send_INT_CONNECT_IND(ICall, Event->params.d3.d3msgdata);
        break;

    case D3E_INT_RELEASE_REQ:
        D3N_SetState(ICall, CSN_19_release_request);
        Send_D3N_MSG_RELEASE(ICall->GlobalCall->cr, ICall->d2handle, Event->params.intern.d3msgdata);
        D3N_TimerStart(ICall, T308);
        break;

    case D3N_MSG_PROGRESS:
        SendProgressInfo(ICall->GlobalCall->CallHandle, MT_PROGRESS, Event->params.d3.d3msgdata->PRO, Event->params.d3.d3msgdata->CAUSE, 0, 0);
        Send_INT_PROGRESS_IND(ICall, Event->params.d3.d3msgdata);
        break;

    case D3N_MSG_STATUS:
        LogError(Event);
        break;

    case D3N_MSG_INFORMATION:
        Send_INT_INFO_IND(ICall, Event->params.d3.d3msgdata);
        break;

    case D3E_INT_INFO_REQ:
        Send_D3N_MSG_INFORMATION(ICall->GlobalCall->cr, ICall->d2handle, Event->params.intern.d3msgdata);
        break;

    default:
        if (IsD3Message(Event)) {
            D3N_UnexpectedD3Message(ICall, Event);
            break;
        }
        TRC(DL_ERR, ("Unhandled Event(%s) in State(%s)\n",
                    Name_D3N_Events_t(Event->event),
                    Name_CallState_Network_t_(ICall->state)) );
        break;
    }
    free_d3msgdata(d3msgdata);
    return Result;
}
/*---------------------------------------------------------------------------*\
 * State 8: Connect Request
\*---------------------------------------------------------------------------*/
D3N_Error D3N_State_8(D3N_CallData_t *Call, D3N_EventData_t *Event)
{
    D3N_CallData_t *ICall;
    D3N_MSGDATA *d3msgdata = alloc_d3msgdata();
    D3N_Error Result = D3NERR_ok;

    if (d3msgdata == 0) return D3NERR_alloc_error;
    switch (Event->event) {
    case D3E_TIMEOUT_T312:
        break;

    case D3N_MSG_RELEASE_COMPLETE:
        if (IsBroadcastSetupReq(Call)) {
            /*pos*/
            break;
        }
        ReleaseBChannel(Call->d2handle, Call->CallHandle, Call->BChanData);
        Send_NL_RELEASE_IND(Call->CallHandle, Event->params.d3.d3msgdata);
        ReleaseCall(Call);
        break;

    case D3N_MSG_DISCONNECT:
        if (IsBroadcastSetupReq(Call)) {
            /*pos*/
            GenerateCAUSE(d3msgdata->CAUSE, D3_MsgNotCompatibleWithCallState);
            GenerateCALL_STATE(d3msgdata->CALL_STATE, CSN_06_call_present);
            Send_D3N_MSG_STATUS(Call->cr, Event->params.d3.d2handle, d3msgdata);
            break;
        }
        DisconnectBChannel(Call->CallHandle, Call->BChanData);
        D3N_SetState(Call, CSN_11_disconnect_request);
		SendProgressInfo(Call->CallHandle, MT_DISCONNECT, Event->params.d3.d3msgdata->PRO,
														  Event->params.d3.d3msgdata->CAUSE, 
														  Event->params.d3.d3msgdata->UU, 
														  Event->params.d3.d3msgdata->FAC);
        Send_NL_DISCONNECT_IND(Call->CallHandle, Event->params.d3.d3msgdata);
        break;

    case D3E_INT_RELEASE_COMPLETE_IND: /*CES*/
        DeleteCES(Event->params.intern.ICall);
        break;

    case D3N_MSG_RELEASE:
        if (IsBroadcastSetupReq(Call)) {
            /*pos*/
            Send_D3N_MSG_RELEASE_COMPLETE(Call->cr, Event->params.d3.d2handle, d3msgdata);
            break;
        }
        Send_NL_RELEASE_IND(Call->CallHandle, Event->params.d3.d3msgdata);
        Send_D3N_MSG_RELEASE_COMPLETE(Call->cr, Event->params.d3.d2handle, d3msgdata);
        ReleaseBChannel(Call->d2handle, Call->CallHandle, Call->BChanData);
        ReleaseCall(Call);
        break;

    case D3N_MSG_CONNECT:
    case D3N_MSG_SETUP_ACKNOWLEDGE:
    case D3N_MSG_CALL_PROCEEDING:
    case D3N_MSG_ALERTING:
        if (!IsBroadcastSetupReq(Call)) {
            /*neg*/
            GenerateCAUSE(d3msgdata->CAUSE, D3_MsgNotCompatibleWithCallState);
            GenerateCALL_STATE(d3msgdata->CALL_STATE, Call->state);
            Send_D3N_MSG_STATUS(Call->cr, Event->params.d3.d2handle, d3msgdata);
            break;
        }
        ICall = CreateCES(Call, Event->params.d3.d2handle);
        GenerateCAUSE(d3msgdata->CAUSE, D3_NonSelectedUserClearing);
        Send_INT_RELEASE_REQ(ICall, d3msgdata);
        break;

    case D3E_NL_RELEASE_REQ:
        if (!IsBroadcastSetupReq(Call)) {
            /*neg*/
            D3N_SetState(Call, CSN_19_release_request);
            Send_D3N_MSG_RELEASE(Call->cr, Call->d2handle, Event->params.nl.d3msgdata);
            D3N_TimerStart(Call, T308);
            break;
        }
        goto STATE_8_RELEASE_ALL_CES;

    case D3E_NL_DISCONNECT_REQ:
        if (!IsBroadcastSetupReq(Call)) {
            /*neg*/
            D3N_SetState(Call, CSN_12_disconnect_indication);
            if (Event->params.nl.d3msgdata->CAUSE[0] == 0)
                GenerateCAUSE(Event->params.nl.d3msgdata->CAUSE, D3_NormalCallClearing);
            if (Call->IsAudioCall && (Call->BChanData != NULL))
                GeneratePRO(Event->params.nl.d3msgdata->PRO, D3_PD_IN_BAND_INFORMATION_OR_APPROPRIATE_PATTERN_NOW_AVAILABLE);
            SendProgressInfo(Call->CallHandle, MT_DISCONNECT, Event->params.nl.d3msgdata->PRO, 0, 0, 0);
            CheckCallInfoRetain(Call, Event->params.nl.d3msgdata, MT_DISCONNECT);
            Send_D3N_MSG_DISCONNECT(Call->cr, Call->d2handle, Event->params.nl.d3msgdata);
            if (D3N_GlobalData.ToneOption && Call->IsAudioCall && (Call->BChanData != NULL))
                StartTone(Call->ControllerData, Call->BChanData, NTTone_Busy);
            D3N_TimerStart(Call, T305);
            break;
        }

STATE_8_RELEASE_ALL_CES:
        ReleaseBChannel(Call->d2handle, Call->CallHandle, Call->BChanData);
        Call->BChanData = NULL;
        if (!D3N_IsTimerRunning(Call, T312)) {
            /*neg*/
            D3N_SetState(Call, CSN_00_null_state);
        }
        else
            D3N_SetState(Call, CSN_22_call_abort);

        Send_NL_RELEASE_IND(Call->CallHandle, 0);
        Send_INT_RELEASE_REQ_ToAllCES(Call, Event->params.nl.d3msgdata);
        break;

    case D3E_INT_RELEASE_IND: /*CES*/
        if (Event->params.intern.ICall != Event->params.intern.ICall->GlobalCall->PreselectedCES) {
            /*neg*/
            break;
        }
        ReleaseBChannel(Call->d2handle, Call->CallHandle, Call->BChanData);
        Call->BChanData = NULL;
        if (!D3N_IsTimerRunning(Call, T312))
            /*neg*/
            D3N_SetState(Call, CSN_00_null_state);
        else
            D3N_SetState(Call, CSN_22_call_abort);

        Send_NL_RELEASE_IND(Call->CallHandle, Event->params.intern.d3msgdata);
        Send_INT_RELEASE_REQ_ToAllCES(Call, Event->params.intern.d3msgdata);
        break;

    case D3E_INT_CALL_PROC_IND: /*CES*/
    case D3E_INT_ALERTING_IND: /*CES*/
    case D3E_INT_CONNECT_IND: /*CES*/
        break;

    case D3E_NL_SETUP_COMPLETE_REQ:
        ConnectBChannel(Call);
        if (IsBroadcastSetupReq(Call)) {
	        SelectCES(Call); /* hier wird davon ausgegangen, das die Preselected CES Selected wird */

        	Send_INT_END_PROCESS(Call->PreselectedCES); /* Selected CES */
        	DeleteCES(Call->PreselectedCES);
        	/* hier muß die Selected CES DatenStruktur gelöscht sein */
		} else {
			D3N_BChannelSetD2handle(Call->BChanData, Call->d2handle);
			/* eine eventuell vorhandene Reservierung wird überflüssig wenn dem Gerät ein Kanal fest zugewiesen wurde */
			if (Call->ChannelUsage == D3N_UseBChannel)
				/* nur wenn in dem zugewiesenen Call ein BChannel drin ist wird die Reservierung aufgehoben */
				RemoveReservation(Call->ControllerData, Call->d2handle);
		}
        GenerateCHI(Event->params.nl.d3msgdata->CHI, Call->ChannelUsage, Call->BChanData, 1/* Exclusive */);
        Send_D3N_MSG_CONNECT_ACKNOWLEDGE(Call->cr, Call->d2handle, Event->params.nl.d3msgdata, Call->CallWaiting); /* Selected CES */

        D3N_SetState(Call, CSN_10_active);
        GenerateCAUSE(d3msgdata->CAUSE, D3_NonSelectedUserClearing);
        Send_INT_RELEASE_REQ_ToAllCES(Call, d3msgdata);
        break;

    case D3N_MSG_INFORMATION:
        if (IsBroadcastSetupReq(Call)) {
            /*pos*/
            GenerateCAUSE(d3msgdata->CAUSE, D3_MsgNotCompatibleWithCallState);
            GenerateCALL_STATE(d3msgdata->CALL_STATE, Call->state);
            Send_D3N_MSG_STATUS(Call->cr, Event->params.d3.d2handle, d3msgdata);
            break;
        }
        Send_NL_INFO_IND(Call->CallHandle, Event->params.d3.d3msgdata);
        break;

    case D3E_INT_PROGRESS_IND: /*CES*/
        Send_NL_PROGRESS_IND(Call->CallHandle, Event->params.intern.d3msgdata);
        break;

    case D3E_INT_INFO_IND: /*CES*/
        Send_NL_INFO_IND(Call->CallHandle, Event->params.intern.d3msgdata);
        break;

    case D3E_NL_INFO_REQ:
        if (IsBroadcastSetupReq(Call)) {
            /*pos*/
            Send_INT_INFO_REQ_ToAllCES(Call, Event->params.nl.d3msgdata); /* TODO: all responding terminals ??? vermutlich okay so */
            break;
        }
        Send_D3N_MSG_INFORMATION(Call->cr, Call->d2handle, Event->params.nl.d3msgdata);
        break;

    default:
        if (IsD3Message(Event)) {
            D3N_UnexpectedD3Message(Call, Event);
            break;
        }
        TRC(DL_ERR, ("Unhandled Event(%s) in State(%s)\n",
                    Name_D3N_Events_t(Event->event),
                    Name_CallState_Network_t_(Call->state)) );
        break;
    }
    free_d3msgdata(d3msgdata);
    return Result;
}
/*---------------------------------------------------------------------------*\
 * State 8I: Connect Request
\*---------------------------------------------------------------------------*/
D3N_Error D3N_State_8I(D3N_CallData_t *ICall, D3N_EventData_t *Event)
{
    D3N_MSGDATA *d3msgdata = alloc_d3msgdata();
    D3N_Error Result = D3NERR_ok;

    if (d3msgdata == 0) return D3NERR_alloc_error;
    switch (Event->event) {
    case D3N_MSG_DISCONNECT:
        D3N_SetState(ICall, CSN_19_release_request);
        Send_D3N_MSG_RELEASE(ICall->GlobalCall->cr, Event->params.d3.d2handle, d3msgdata);
        D3N_TimerStart(ICall, T308);
        Send_INT_RELEASE_IND(ICall, Event->params.d3.d3msgdata);
        break;

    case D3N_MSG_RELEASE_COMPLETE:
        /* möglicherweise wird hier schon der gesamte Ruf weggeräumt */
        if (Send_INT_RELEASE_IND(ICall, Event->params.d3.d3msgdata) == D3NERR_call_has_been_released)
            /* Call Struktur ab hier ungültig */
            break;
        Send_INT_RELEASE_COMPLETE_IND(ICall, Event->params.d3.d3msgdata);
        /* IndividualProcessEndsHere */
        break;

    case D3N_MSG_RELEASE:
        Send_D3N_MSG_RELEASE_COMPLETE(ICall->GlobalCall->cr, Event->params.d3.d2handle, d3msgdata);
        /* möglicherweise wird hier schon der gesamte Ruf weggeräumt */
        if (Send_INT_RELEASE_IND(ICall, Event->params.d3.d3msgdata) == D3NERR_call_has_been_released)
            /* Call Struktur ab hier ungültig */
            break;
        Send_INT_RELEASE_COMPLETE_IND(ICall, Event->params.d3.d3msgdata);
        /* IndividualProcessEndsHere */
        break;

    case D3E_INT_RELEASE_REQ:
        D3N_SetState(ICall, CSN_19_release_request);
        Send_D3N_MSG_RELEASE(ICall->GlobalCall->cr, ICall->d2handle, Event->params.intern.d3msgdata);
        D3N_TimerStart(ICall, T308);
        break;

    case D3E_INT_END_PROCESS:
        /* IndividualProcessEndsHere */
        break;

    case D3N_MSG_STATUS:
        LogError(Event);
        break;

    case D3N_MSG_INFORMATION:
        Send_INT_INFO_IND(ICall, Event->params.d3.d3msgdata);
        break;

    case D3E_INT_INFO_REQ:
        Send_D3N_MSG_INFORMATION(ICall->GlobalCall->cr, ICall->d2handle, Event->params.intern.d3msgdata);
        break;

    default:
        if (IsD3Message(Event)) {
            D3N_UnexpectedD3Message(ICall, Event);
            break;
        }
        TRC(DL_ERR, ("Unhandled Event(%s) in State(%s)\n",
                    Name_D3N_Events_t(Event->event),
                    Name_CallState_Network_t_(ICall->state)) );
        break;
    }
    free_d3msgdata(d3msgdata);
    return Result;
}
/*---------------------------------------------------------------------------*\
 * State 9: Incoming Call Proceeding
\*---------------------------------------------------------------------------*/
D3N_Error D3N_State_9(D3N_CallData_t *Call, D3N_EventData_t *Event)
{
    D3N_CallData_t *ICall;
    D3N_MSGDATA *d3msgdata = alloc_d3msgdata();
    D3N_Error Result = D3NERR_ok;
    unsigned Cause;

    if (d3msgdata == 0) return D3NERR_alloc_error;
    switch (Event->event) {
    case D3N_MSG_ALERTING:
        if (!IsBroadcastSetupReq(Call)) {
            /*neg*/
            D3N_TimerStop(Call, T310);
            D3N_SetState(Call, CSN_07_call_received);
            SendProgressInfo(Call->CallHandle, MT_ALERTING, Event->params.d3.d3msgdata->PRO, 0, 
                                                            Event->params.d3.d3msgdata->UU, 
															Event->params.d3.d3msgdata->FAC);
            Send_NL_ALERTING_IND(Call->CallHandle, Event->params.d3.d3msgdata);
            if (D3N_GlobalData.ToneOption && Call->IsAudioCall && (Call->BChanData != NULL))
                StartTone(Call->ControllerData, Call->BChanData, NTTone_Alert);
            D3N_TimerStart(Call, T301);
            break;
        }
        if (!IsChannelOK(Call, Event->params.d3.d2handle, Event->params.d3.d3msgdata->CHI, &Cause, 0)) {
            /*neg*/
            ICall = CreateCES(Call, Event->params.d3.d2handle);
            GenerateCAUSE(d3msgdata->CAUSE, Cause);
            Send_INT_RELEASE_REQ(ICall, d3msgdata); /* CES */
            break;
        }
        D3N_TimerStop(Call, T310);
        D3N_TimerStart(Call, T301);
        D3N_SetState(Call, CSN_07_call_received);
        SendProgressInfo(Call->CallHandle, MT_ALERTING, Event->params.d3.d3msgdata->PRO, 0, 
                                                        Event->params.d3.d3msgdata->UU, 
														Event->params.d3.d3msgdata->FAC);
        Send_NL_ALERTING_IND(Call->CallHandle, Event->params.d3.d3msgdata);
        if (D3N_GlobalData.ToneOption && Call->IsAudioCall && (Call->BChanData != NULL))
            StartTone(Call->ControllerData, Call->BChanData, NTTone_Alert);
        ICall = CreateCES(Call, Event->params.d3.d2handle);
        Send_INT_ALERTING_REQ(ICall);
        break;

    case D3N_MSG_CALL_PROCEEDING:
        if (!IsBroadcastSetupReq(Call)) {
            /*neg*/
            GenerateCAUSE(d3msgdata->CAUSE, D3_MsgNotCompatibleWithCallState);
            GenerateCALL_STATE(d3msgdata->CALL_STATE, Call->state);
            Send_D3N_MSG_STATUS(Call->cr, Event->params.d3.d2handle, d3msgdata);
            break;
        }
        ICall = CreateCES(Call, Event->params.d3.d2handle);
        if (!IsChannelOK(Call, Event->params.d3.d2handle, Event->params.d3.d3msgdata->CHI, &Cause, 0)) {
            /*neg*/
            GenerateCAUSE(d3msgdata->CAUSE, Cause);
            Send_INT_RELEASE_REQ(ICall, d3msgdata); /* CES */
            break;
        }
        SendProgressInfo(Call->CallHandle, MT_CALL_PROCEEDING, Event->params.d3.d3msgdata->PRO, 0, 0, 0);
        Send_INT_CALL_PROC_REQ(ICall);
        break;

    case D3N_MSG_CONNECT:
        if (!IsBroadcastSetupReq(Call)) {
            /*neg*/
            D3N_TimerStop(Call, T310);
            D3N_SetState(Call, CSN_08_connect_request);
            Send_NL_CONNECT_IND(Call->CallHandle, Event->params.d3.d3msgdata);
            break;
        }
        if (!IsChannelOK(Call, Event->params.d3.d2handle, Event->params.d3.d3msgdata->CHI, &Cause, 1 /*ForceBChannelAlloc*/)) {
            /*neg*/
            ICall = CreateCES(Call, Event->params.d3.d2handle);
            GenerateCAUSE(d3msgdata->CAUSE, Cause);
			if (Call->ChannelUsage == D3N_UseNoChannel) {
            	SendProgressInfo(Call->CallHandle, MT_DISCONNECT, 0, d3msgdata->CAUSE, 0, 0);
				if (D3N_IsTimerRunning(Call, T312)) {
					/*pos*/
					D3N_SetState(Call, CSN_22_call_abort);
				}
				else 
					D3N_SetState(Call, CSN_00_null_state);

				D3N_TimerStop(Call, T310);
				Send_INT_RELEASE_REQ_ToAllCES(Call, d3msgdata);
				Send_NL_RELEASE_IND(Call->CallHandle, d3msgdata);
			} else {
            	Send_INT_RELEASE_REQ(ICall, d3msgdata); /* CES */
			}
            break;
        }
        D3N_TimerStop(Call, T310);
        D3N_SetState(Call, CSN_08_connect_request);
        ICall = CreateCES(Call, Event->params.d3.d2handle);
        PreselectCES(ICall);
        Send_INT_CONNECT_REQ(ICall);
        Send_NL_CONNECT_IND(Call->CallHandle, Event->params.d3.d3msgdata);
        break;

    case D3E_INT_ALERTING_IND: /*CES*/
        D3N_TimerStop(Call, T310);
        D3N_SetState(Call, CSN_07_call_received);
        Send_NL_ALERTING_IND(Call->CallHandle, Event->params.intern.d3msgdata);
        D3N_TimerStart(Call, T301);
        break;

    case D3E_INT_CONNECT_IND: /*CES*/
        /* Abfrage des B-Kanals wegen anklopfen */
        if (!IsChannelOK(Call, Event->params.intern.ICall->d2handle, 
                            Event->params.intern.d3msgdata->CHI, &Cause, 1 /*ForceBChannelAlloc*/)) {
            /*neg*/
            GenerateCAUSE(d3msgdata->CAUSE, Cause);
			if (Call->ChannelUsage == D3N_UseNoChannel) {
            	SendProgressInfo(Call->CallHandle, MT_DISCONNECT, 0, d3msgdata->CAUSE, 0, 0);
				if (D3N_IsTimerRunning(Call, T312)) {
					/*pos*/
					D3N_SetState(Call, CSN_22_call_abort);
				}
				else 
					D3N_SetState(Call, CSN_00_null_state);

				D3N_TimerStop(Call, T310);
				Send_INT_RELEASE_REQ_ToAllCES(Call, d3msgdata);
				Send_NL_RELEASE_IND(Call->CallHandle, d3msgdata);
			} else {
            	Send_INT_RELEASE_REQ(Event->params.intern.ICall, d3msgdata); /* CES */
			}
            break;
        }
        D3N_TimerStop(Call, T310);
        D3N_SetState(Call, CSN_08_connect_request);
        PreselectCES(Event->params.intern.ICall);
        Send_NL_CONNECT_IND(Call->CallHandle, Event->params.intern.d3msgdata);
        break;

    case D3E_INT_RELEASE_COMPLETE_IND: /*CES*/
        DeleteCES(Event->params.intern.ICall);
        break;

    case D3E_INT_CALL_PROC_IND: /*CES*/
        break;

    case D3E_INT_RELEASE_IND: /*CES*/
        if (OtherCesAbleToProceed(Call, Event->params.intern.ICall) || D3N_IsTimerRunning(Call, T312)) {
            /*pos*/
            SaveCause(Call, ExtractCauseValue(Event->params.intern.d3msgdata->CAUSE));
            break;
        }
        Send_NL_RELEASE_IND(Call->CallHandle, Event->params.intern.d3msgdata);
        D3N_TimerStop(Call, T310);
        ReleaseBChannel(Call->d2handle, Call->CallHandle, Call->BChanData);
        ReleaseCall(Call);
        Result = D3NERR_call_has_been_released;
        break;

    case D3E_TIMEOUT_T312:
        if (AnyCesAbleToProceed(Call)) {
            /*pos*/
            break;
        }
        GenerateCAUSE(d3msgdata->CAUSE, Call->SavedCause);
        Send_NL_RELEASE_IND(Call->CallHandle, d3msgdata);
        D3N_TimerStop(Call, T310);
        ReleaseBChannel(Call->d2handle, Call->CallHandle, Call->BChanData);
        ReleaseCall(Call);
        break;

    case D3E_NL_RELEASE_REQ:
        D3N_TimerStop(Call, T310);
        if (!IsBroadcastSetupReq(Call)) {
            /*neg*/
            D3N_SetState(Call, CSN_19_release_request);
            Send_D3N_MSG_RELEASE(Call->cr, Call->d2handle, Event->params.nl.d3msgdata);
            D3N_TimerStart(Call, T308);
            break;
        }
        Cause = ExtractCauseValue(Event->params.nl.d3msgdata->CAUSE);
        goto STATE_9_LABEL_2;
        
    case D3E_NL_DISCONNECT_REQ:
        D3N_TimerStop(Call, T310);
        Cause = ExtractCauseValue(Event->params.nl.d3msgdata->CAUSE);
        goto STATE_9_LABEL_1;

    case D3E_TIMEOUT_T310:
        Cause = D3_TimerExpired;
STATE_9_LABEL_1:
        if (Cause == 0) 
            Cause = D3_NormalCallClearing;
        if (!IsBroadcastSetupReq(Call)) {
            /*neg*/
            D3N_SetState(Call, CSN_12_disconnect_indication);
            GenerateCAUSE(d3msgdata->CAUSE, Cause);
            if (Call->IsAudioCall && (Call->BChanData != NULL))
                GeneratePRO(d3msgdata->PRO, D3_PD_IN_BAND_INFORMATION_OR_APPROPRIATE_PATTERN_NOW_AVAILABLE);
            SendProgressInfo(Call->CallHandle, MT_DISCONNECT, d3msgdata->PRO, 0, 0, 0);
            CheckCallInfoRetain(Call, d3msgdata, MT_DISCONNECT);
            Send_D3N_MSG_DISCONNECT(Call->cr, Call->d2handle, d3msgdata);
            DisconnectBChannel(Call->CallHandle, Call->BChanData);
            D3N_TimerStart(Call, T305);
            break;
        }
STATE_9_LABEL_2:
        if (!D3N_IsTimerRunning(Call, T312)) {
            /*neg*/
            D3N_SetState(Call, CSN_00_null_state);
        }
        else 
            D3N_SetState(Call, CSN_22_call_abort);

        GenerateCAUSE(d3msgdata->CAUSE, Cause);
        Send_INT_RELEASE_REQ_ToAllCES(Call, d3msgdata);
        ReleaseBChannel(Call->d2handle, Call->CallHandle, Call->BChanData);
        Call->BChanData = NULL;
        Send_NL_RELEASE_IND(Call->CallHandle, d3msgdata);
        break;

    case D3N_MSG_RELEASE_COMPLETE:
        if (IsBroadcastSetupReq(Call)) {
            /*pos*/
            SendProgressInfo(Call->CallHandle, MT_PROGRESS, 0, Event->params.d3.d3msgdata->CAUSE, 
                                                               Event->params.d3.d3msgdata->UU, 
															   Event->params.d3.d3msgdata->FAC);
            SaveCause(Call, ExtractCauseValue(Event->params.d3.d3msgdata->CAUSE));
            break;
        }
        D3N_TimerStop(Call, T310);
        ReleaseBChannel(Call->d2handle, Call->CallHandle, Call->BChanData);
        Send_NL_RELEASE_IND(Call->CallHandle, Event->params.d3.d3msgdata);
        ReleaseCall(Call);
        break;

    case D3N_MSG_DISCONNECT:
        if (IsBroadcastSetupReq(Call)) {
            /*pos*/
            GenerateCAUSE(d3msgdata->CAUSE, D3_MsgNotCompatibleWithCallState);
            GenerateCALL_STATE(d3msgdata->CALL_STATE, CSN_06_call_present);
            Send_D3N_MSG_STATUS(Call->cr, Event->params.d3.d2handle, d3msgdata);
            break;
        }
        D3N_TimerStop(Call, T310);
        DisconnectBChannel(Call->CallHandle, Call->BChanData);
        D3N_SetState(Call, CSN_11_disconnect_request);
		SendProgressInfo(Call->CallHandle, MT_DISCONNECT, Event->params.d3.d3msgdata->PRO,
														  Event->params.d3.d3msgdata->CAUSE, 
														  Event->params.d3.d3msgdata->UU, 
														  Event->params.d3.d3msgdata->FAC);
        Send_NL_DISCONNECT_IND(Call->CallHandle, Event->params.d3.d3msgdata);
        break;

    case D3N_MSG_RELEASE:
        if (IsBroadcastSetupReq(Call)) {
            /*pos*/
            SendProgressInfo(Call->CallHandle, MT_PROGRESS, 0, Event->params.d3.d3msgdata->CAUSE, 
                                                               Event->params.d3.d3msgdata->UU, 
															   Event->params.d3.d3msgdata->FAC);
            Send_D3N_MSG_RELEASE_COMPLETE(Call->cr, Event->params.d3.d2handle, d3msgdata);
            break;
        }
        D3N_TimerStop(Call, T310);
        Send_NL_RELEASE_IND(Call->CallHandle, Event->params.d3.d3msgdata);
        ReleaseBChannel(Call->d2handle, Call->CallHandle, Call->BChanData);
        Send_D3N_MSG_RELEASE_COMPLETE(Call->cr, Event->params.d3.d2handle, d3msgdata);
        ReleaseCall(Call);
        break;

    case D3E_NL_INFO_REQ:
        if (!IsBroadcastSetupReq(Call)) {
            /*neg*/
            Send_D3N_MSG_INFORMATION(Call->cr, Call->d2handle, Event->params.nl.d3msgdata);
            break;
        }
        Send_INT_INFO_REQ_ToAllCES(Call, Event->params.nl.d3msgdata); /* TODO: all active CES ??? vermutlich okay so */
        break;

    case D3N_MSG_INFORMATION:
        if (!IsBroadcastSetupReq(Call)) {
            /*neg*/
            Send_NL_INFO_IND(Call->CallHandle, Event->params.d3.d3msgdata);
            break;
        }
        GenerateCAUSE(d3msgdata->CAUSE, D3_MsgNotCompatibleWithCallState);
        GenerateCALL_STATE(d3msgdata->CALL_STATE, CSN_06_call_present);
        Send_D3N_MSG_STATUS(Call->cr, Event->params.d3.d2handle, d3msgdata);
        break;

    case D3N_MSG_PROGRESS:
        if (!IsBroadcastSetupReq(Call)) {
            /*neg*/
            D3N_TimerStop(Call, T310);
            SendProgressInfo(Call->CallHandle, MT_PROGRESS, Event->params.d3.d3msgdata->PRO, Event->params.d3.d3msgdata->CAUSE, 0, 0);
            Send_NL_PROGRESS_IND(Call->CallHandle, Event->params.d3.d3msgdata);
            break;
        }
        GenerateCAUSE(d3msgdata->CAUSE, D3_MsgNotCompatibleWithCallState);
        GenerateCALL_STATE(d3msgdata->CALL_STATE, CSN_06_call_present);
        Send_D3N_MSG_STATUS(Call->cr, Event->params.d3.d2handle, d3msgdata);
        break;

    case D3N_MSG_SETUP_ACKNOWLEDGE:
        if (!IsBroadcastSetupReq(Call)) {
            /*neg*/
            GenerateCAUSE(d3msgdata->CAUSE, D3_MsgNotCompatibleWithCallState);
            GenerateCALL_STATE(d3msgdata->CALL_STATE, Call->state);
            Send_D3N_MSG_STATUS(Call->cr, Event->params.d3.d2handle, d3msgdata);
            break;
        }
        SendProgressInfo(Call->CallHandle, MT_SETUP_ACKNOWLEDGE, Event->params.d3.d3msgdata->PRO, 0, 0, 0);
        ICall = CreateCES(Call, Event->params.d3.d2handle);
        if (!IsChannelOK(Call, Event->params.d3.d2handle, Event->params.d3.d3msgdata->CHI, &Cause, 0)) {
            /*neg*/
            GenerateCAUSE(d3msgdata->CAUSE, Cause);
            Send_INT_RELEASE_REQ(ICall, d3msgdata); /* CES */
            break;
        }
        Send_INT_SETUP_ACK_REQ(ICall);
        break;

    case D3E_INT_INFO_IND: /*CES*/
        Send_NL_INFO_IND(Call->CallHandle, Event->params.intern.d3msgdata);
        break;

    case D3E_INT_PROGRESS_IND: /*CES*/
        D3N_TimerStop(Call, T310);
        Send_NL_PROGRESS_IND(Call->CallHandle, Event->params.intern.d3msgdata);
        break;
        
    default:
        if (IsD3Message(Event)) {
            D3N_UnexpectedD3Message(Call, Event);
            break;
        }
        TRC(DL_ERR, ("Unhandled Event(%s) in State(%s)\n",
                    Name_D3N_Events_t(Event->event),
                    Name_CallState_Network_t_(Call->state)) );
        break;
    }
    free_d3msgdata(d3msgdata);
    return Result;
}
/*---------------------------------------------------------------------------*\
 * State 9I: Incoming Call Proceeding
\*---------------------------------------------------------------------------*/
D3N_Error D3N_State_9I(D3N_CallData_t *ICall, D3N_EventData_t *Event)
{
    D3N_MSGDATA *d3msgdata = alloc_d3msgdata();
    D3N_Error Result = D3NERR_ok;

    if (d3msgdata == 0) return D3NERR_alloc_error;
    switch (Event->event) {
    case D3N_MSG_DISCONNECT:
        SendProgressInfo(ICall->GlobalCall->CallHandle, MT_PROGRESS, Event->params.d3.d3msgdata->PRO,
        															 Event->params.d3.d3msgdata->CAUSE, 
                                                                     Event->params.d3.d3msgdata->UU, 
																	 Event->params.d3.d3msgdata->FAC);
        D3N_TimerStop(ICall, T310);
        D3N_SetState(ICall, CSN_19_release_request);
        Send_D3N_MSG_RELEASE(ICall->GlobalCall->cr, Event->params.d3.d2handle, Event->params.d3.d3msgdata);
        D3N_TimerStart(ICall, T308);
        Send_INT_RELEASE_IND(ICall, Event->params.d3.d3msgdata);
        break;

    case D3E_TIMEOUT_T310:
        D3N_SetState(ICall, CSN_19_release_request);
        GenerateCAUSE(d3msgdata->CAUSE, D3_TimerExpired);
        Send_D3N_MSG_RELEASE(ICall->GlobalCall->cr, ICall->d2handle, d3msgdata);
        D3N_TimerStart(ICall, T308);
        Send_INT_RELEASE_IND(ICall, d3msgdata);
        break;

    case D3E_INT_RELEASE_REQ:
        D3N_TimerStop(ICall, T310);
        D3N_SetState(ICall, CSN_19_release_request);
        Send_D3N_MSG_RELEASE(ICall->GlobalCall->cr, ICall->d2handle, Event->params.intern.d3msgdata);
        D3N_TimerStart(ICall, T308);
        break;

    case D3N_MSG_RELEASE_COMPLETE:
        SendProgressInfo(ICall->GlobalCall->CallHandle, MT_PROGRESS, 0, Event->params.d3.d3msgdata->CAUSE, 
                                                                        Event->params.d3.d3msgdata->UU, 
																		Event->params.d3.d3msgdata->FAC);
        D3N_TimerStop(ICall, T310);
        /* möglicherweise wird hier schon der gesamte Ruf weggeräumt */
        if (Send_INT_RELEASE_IND(ICall, Event->params.d3.d3msgdata) == D3NERR_call_has_been_released)
            /* Call Struktur ab hier ungültig */
            break;
        Send_INT_RELEASE_COMPLETE_IND(ICall, Event->params.d3.d3msgdata);
        /* IndividualProcessEndsHere */
        break;

    case D3N_MSG_RELEASE:
        SendProgressInfo(ICall->GlobalCall->CallHandle, MT_PROGRESS, 0, Event->params.d3.d3msgdata->CAUSE, 
                                                                        Event->params.d3.d3msgdata->UU, 
																		Event->params.d3.d3msgdata->FAC);
        D3N_TimerStop(ICall, T310);
        Send_D3N_MSG_RELEASE_COMPLETE(ICall->GlobalCall->cr, Event->params.d3.d2handle, d3msgdata);
        /* möglicherweise wird hier schon der gesamte Ruf weggeräumt */
        if (Send_INT_RELEASE_IND(ICall, Event->params.d3.d3msgdata) == D3NERR_call_has_been_released)
            /* Call Struktur ab hier ungültig */
            break;
        Send_INT_RELEASE_COMPLETE_IND(ICall, Event->params.d3.d3msgdata);
        /* IndividualProcessEndsHere */
        break;

    case D3N_MSG_ALERTING:
        D3N_TimerStop(ICall, T310);
        D3N_SetState(ICall, CSN_07_call_received);
        SendProgressInfo(ICall->GlobalCall->CallHandle, MT_ALERTING, Event->params.d3.d3msgdata->PRO, 0, 
                                                                     Event->params.d3.d3msgdata->UU, 
																	 Event->params.d3.d3msgdata->FAC);
        Send_INT_ALERTING_IND(ICall, Event->params.d3.d3msgdata);
        break;

    case D3N_MSG_CONNECT:
        D3N_TimerStop(ICall, T310);
        D3N_SetState(ICall, CSN_08_connect_request);
        Send_INT_CONNECT_IND(ICall, Event->params.d3.d3msgdata);
        break;

    case D3E_INT_INFO_REQ:
        Send_D3N_MSG_INFORMATION(ICall->GlobalCall->cr, ICall->d2handle, Event->params.intern.d3msgdata);
        break;

    case D3N_MSG_INFORMATION:
        Send_INT_INFO_IND(ICall, Event->params.d3.d3msgdata);
        break;

    case D3N_MSG_STATUS:
        LogError(Event);
        break;

    case D3N_MSG_PROGRESS:
        D3N_TimerStop(ICall, T310);
        SendProgressInfo(ICall->GlobalCall->CallHandle, MT_PROGRESS, Event->params.d3.d3msgdata->PRO, Event->params.d3.d3msgdata->CAUSE, 0, 0);
        Send_INT_PROGRESS_IND(ICall, Event->params.d3.d3msgdata);
        break;

    default:
        if (IsD3Message(Event)) {
            D3N_UnexpectedD3Message(ICall, Event);
            break;
        }
        TRC(DL_ERR, ("Unhandled Event(%s) in State(%s)\n",
                    Name_D3N_Events_t(Event->event),
                    Name_CallState_Network_t_(ICall->state)) );
        break;
    }
    free_d3msgdata(d3msgdata);
    return Result;
}
/*---------------------------------------------------------------------------*\
 * State 10: Active
\*---------------------------------------------------------------------------*/
D3N_Error D3N_State_10(D3N_CallData_t *Call, D3N_EventData_t *Event)
{
    D3N_MSGDATA *d3msgdata = alloc_d3msgdata();
    D3N_Error Result = D3NERR_ok;
    unsigned Cause;

    if (d3msgdata == 0) return D3NERR_alloc_error;
    switch (Event->event) {
    case D3E_TIMEOUT_T312:
        break;

    case D3E_TIMEOUT_T309: /* ETS 300 102-2 Figure 39 */
        ReleaseBChannel(Call->d2handle, Call->CallHandle, Call->BChanData);
        Send_NL_RELEASE_IND(Call->CallHandle, d3msgdata);
        ReleaseCall(Call);
        break;

    case D3N_MSG_CONNECT_ACKNOWLEDGE:
        break;

    case D3N_MSG_SUSPEND:
        if ((Cause = ProcessCallIdentity(Call->ControllerData, Call->BChanData, Event->params.d3.d3msgdata->CALL_ID)) != 0) {
            GenerateCAUSE(d3msgdata->CAUSE, Cause);
            Send_D3N_MSG_SUSPEND_REJECT(Call->cr, Call->d2handle, d3msgdata);
            break;
        }
        D3N_SetState(Call, CSN_15_suspend_request);
        Send_NL_SUSPEND_IND(Call->CallHandle, Event->params.d3.d3msgdata);
        break;

    case D3E_NL_NOTIFY_REQ:
        Send_D3N_MSG_NOTIFY(Call->cr, Call->d2handle, Event->params.nl.d3msgdata);
        break;

    case D3N_MSG_NOTIFY:
        Send_NL_NOTIFY_IND(Call->CallHandle, Event->params.d3.d3msgdata);
        break;

    case D3N_MSG_RELEASE_COMPLETE:
        ReleaseBChannel(Call->d2handle, Call->CallHandle, Call->BChanData);
        Send_NL_RELEASE_IND(Call->CallHandle, Event->params.d3.d3msgdata);
        ReleaseCall(Call);
        break;

    case D3E_INT_RELEASE_COMPLETE_IND: /*CES*/
        DeleteCES(Event->params.intern.ICall);
        break;

    case D3E_NL_DISCONNECT_REQ:
        DisconnectBChannel(Call->CallHandle, Call->BChanData);
        D3N_SetState(Call, CSN_12_disconnect_indication);
        if (Event->params.nl.d3msgdata->CAUSE[0] == 0)
            GenerateCAUSE(Event->params.nl.d3msgdata->CAUSE, D3_NormalCallClearing);
        if (Call->IsAudioCall && (Call->BChanData != NULL))            
            GeneratePRO(Event->params.nl.d3msgdata->PRO, D3_PD_IN_BAND_INFORMATION_OR_APPROPRIATE_PATTERN_NOW_AVAILABLE);
        SendProgressInfo(Call->CallHandle, MT_DISCONNECT, Event->params.nl.d3msgdata->PRO, 0, 0, 0);
        if (D3N_GlobalData.ToneOption && Call->IsAudioCall && (Call->BChanData != NULL))
            StartTone(Call->ControllerData, Call->BChanData, NTTone_Busy);
        CheckCallInfoRetain(Call, Event->params.nl.d3msgdata, MT_DISCONNECT);
        Send_D3N_MSG_DISCONNECT(Call->cr, Call->d2handle, Event->params.nl.d3msgdata);
        D3N_TimerStart(Call, T305);
        break;

    case D3E_NL_RELEASE_REQ:
        D3N_SetState(Call, CSN_19_release_request);
        Send_D3N_MSG_RELEASE(Call->cr, Call->d2handle, Event->params.nl.d3msgdata);
        ReleaseBChannel(Call->d2handle, Call->CallHandle, Call->BChanData);
        Call->BChanData = NULL;
        D3N_TimerStart(Call, T308);
        break;

    case D3N_MSG_RELEASE:
        Send_NL_RELEASE_IND(Call->CallHandle, Event->params.d3.d3msgdata);
        ReleaseBChannel(Call->d2handle, Call->CallHandle, Call->BChanData);
        Send_D3N_MSG_RELEASE_COMPLETE(Call->cr, Event->params.d3.d2handle, d3msgdata);
        ReleaseCall(Call);
        break;

    case D3N_MSG_DISCONNECT:
        SendProgressInfo(Call->CallHandle, MT_DISCONNECT, Event->params.d3.d3msgdata->PRO,
														  Event->params.d3.d3msgdata->CAUSE, 
                                                          Event->params.d3.d3msgdata->UU, 
														  Event->params.d3.d3msgdata->FAC);
        DisconnectBChannel(Call->CallHandle, Call->BChanData);
        D3N_SetState(Call, CSN_11_disconnect_request);
        Send_NL_DISCONNECT_IND(Call->CallHandle, Event->params.d3.d3msgdata);
        break;

    case D3E_NL_INFO_REQ:
        Send_D3N_MSG_INFORMATION(Call->cr, Call->d2handle, Event->params.nl.d3msgdata);
        break;

    case D3N_MSG_INFORMATION:
        Send_NL_INFO_IND(Call->CallHandle, Event->params.d3.d3msgdata);
        break;

    case D3N_MSG_HOLD:
        if ((Call->auxstate != ASN_idle) || (Call->ChannelUsage != D3N_UseBChannel)) {
            GenerateCAUSE(d3msgdata->CAUSE, D3_MsgNotCompatibleWithCallState);
            Send_D3N_MSG_HOLD_REJECT(Call->cr, Call->d2handle, d3msgdata);
            break;
        }
        DisconnectBChannel(Call->CallHandle, Call->BChanData);
        Call->auxstate = ASN_call_held;
        ReleaseBChannel(Call->d2handle, Call->CallHandle, Call->BChanData);
        Call->BChanData = NULL;
        TRC(DL_TRC, ("Ruf gehalten\n") );
        GenerateNOT(d3msgdata->NOT, D3_NI_REMOTE_HOLD);
        Send_NL_NOTIFY_IND(Call->CallHandle, d3msgdata);
        Send_D3N_MSG_HOLD_ACKNOWLEDGE(Call->cr, Call->d2handle, d3msgdata);
        break;

    case D3N_MSG_RETRIEVE:
        if (Call->auxstate != ASN_call_held) {
            GenerateCAUSE(d3msgdata->CAUSE, D3_MsgNotCompatibleWithCallState);
            Send_D3N_MSG_RETRIEVE_REJECT(Call->cr, Call->d2handle, d3msgdata);
            break;
        }
        if (SelectBChannel(Call->ControllerData, Call->d2handle, Call->CallHandle, Event->params.d3.d3msgdata->CHI, 
                           &Call->BChanData, &Call->ChannelUsage, D3N_UserToNetwork, (BYTE)-1, &Cause) != 0) {
            /* neg */
            GenerateCAUSE(d3msgdata->CAUSE, Cause);
            Send_D3N_MSG_RETRIEVE_REJECT(Call->cr, Call->d2handle, d3msgdata);
            break;
        }
        TRC(DL_TRC, ("Ruf retrieved\n") );
        Call->auxstate = ASN_idle;
        ConnectBChannel(Call);
        GenerateNOT(d3msgdata->NOT, D3_NI_REMOTE_RETRIEVAL);
        Send_NL_NOTIFY_IND(Call->CallHandle, d3msgdata);
        GenerateCHI(d3msgdata->CHI, Call->ChannelUsage, Call->BChanData, 1/* Exclusive */);
		SendBChannelInfo(Call->CallHandle, Call->BChanData, Call->ChannelUsage);
        Send_D3N_MSG_RETRIEVE_ACKNOWLEDGE(Call->cr, Call->d2handle, d3msgdata);
        break;
            
    case D3E_NL_USER_INFORMATION_REQ:
        Send_D3N_MSG_USER_INFORMATION(Call->cr, Call->d2handle, Event->params.nl.d3msgdata);
        break;        
        
    case D3N_MSG_USER_INFORMATION:
        Send_NL_USER_INFORMATION_IND(Call->CallHandle, Event->params.d3.d3msgdata);
        break;
            
    default:
        if (IsD3Message(Event)) {
            D3N_UnexpectedD3Message(Call, Event);
            break;
        }
        TRC(DL_ERR, ("Unhandled Event(%s) in State(%s)\n",
                    Name_D3N_Events_t(Event->event),
                    Name_CallState_Network_t_(Call->state)) );
        break;
    }
    free_d3msgdata(d3msgdata);
    return Result;
}
/*---------------------------------------------------------------------------*\
 * State 11: Disconnect Request
\*---------------------------------------------------------------------------*/
D3N_Error D3N_State_11(D3N_CallData_t *Call, D3N_EventData_t *Event)
{
    D3N_MSGDATA *d3msgdata = alloc_d3msgdata();
    D3N_Error Result = D3NERR_ok;

    if (d3msgdata == 0) return D3NERR_alloc_error;
    switch (Event->event) {
    case D3E_TIMEOUT_T312:
        break;

    case D3N_MSG_RELEASE_COMPLETE:
        ReleaseBChannel(Call->d2handle, Call->CallHandle, Call->BChanData);
        Send_NL_RELEASE_IND(Call->CallHandle, Event->params.d3.d3msgdata);
        ReleaseCall(Call);
        break;

    case D3N_MSG_RELEASE:
        Send_NL_RELEASE_IND(Call->CallHandle, Event->params.d3.d3msgdata);
        ReleaseBChannel(Call->d2handle, Call->CallHandle, Call->BChanData);
        Send_D3N_MSG_RELEASE_COMPLETE(Call->cr, Event->params.d3.d2handle, d3msgdata);
        ReleaseCall(Call);
        break;

	case D3E_NL_DISCONNECT_REQ: /* wir haben ja Disconnect vom Endgeraet bekommen, also jetzt Release, statt Disconnect */
    case D3E_NL_RELEASE_REQ:
        D3N_SetState(Call, CSN_19_release_request);
        Send_D3N_MSG_RELEASE(Call->cr, Call->d2handle, Event->params.nl.d3msgdata);
        D3N_TimerStart(Call, T308);
        break;

    case D3N_MSG_INFORMATION:
        Send_NL_INFO_IND(Call->CallHandle, Event->params.d3.d3msgdata);
        break;

    case D3E_NL_INFO_REQ:
        Send_D3N_MSG_INFORMATION(Call->cr, Call->d2handle, Event->params.nl.d3msgdata);
        break;

    default:
        if (IsD3Message(Event)) {
            D3N_UnexpectedD3Message(Call, Event);
            break;
        }
        TRC(DL_ERR, ("Unhandled Event(%s) in State(%s)\n",
                    Name_D3N_Events_t(Event->event),
                    Name_CallState_Network_t_(Call->state)) );
        break;
    }
    free_d3msgdata(d3msgdata);
    return Result;
}
/*---------------------------------------------------------------------------*\
 * State 12: Disconnect Indication
\*---------------------------------------------------------------------------*/
D3N_Error D3N_State_12(D3N_CallData_t *Call, D3N_EventData_t *Event)
{
    D3N_MSGDATA *d3msgdata = alloc_d3msgdata();
    D3N_Error Result = D3NERR_ok;

    if (d3msgdata == 0) return D3NERR_alloc_error;
    switch (Event->event) {
    case D3E_TIMEOUT_T312:
        break;

    case D3N_MSG_RELEASE_COMPLETE:
        D3N_TimerStop(Call, T305);
        D3N_TimerStop(Call, T306);
        ReleaseBChannel(Call->d2handle, Call->CallHandle, Call->BChanData);
        Send_NL_RELEASE_IND(Call->CallHandle, Event->params.d3.d3msgdata);
        ReleaseCall(Call);
        break;

    case D3N_MSG_RELEASE:
        Send_NL_RELEASE_IND(Call->CallHandle, Event->params.d3.d3msgdata);
        D3N_TimerStop(Call, T305);
        D3N_TimerStop(Call, T306);
        ReleaseBChannel(Call->d2handle, Call->CallHandle, Call->BChanData);
        Send_D3N_MSG_RELEASE_COMPLETE(Call->cr, Event->params.d3.d2handle, d3msgdata);
        ReleaseCall(Call);
        break;

    case D3N_MSG_DISCONNECT:
        D3N_TimerStop(Call, T305);
        D3N_TimerStop(Call, T306);
        D3N_SetState(Call, CSN_19_release_request);
        SendProgressInfo(Call->CallHandle, MT_DISCONNECT, Event->params.d3.d3msgdata->PRO,
														  Event->params.d3.d3msgdata->CAUSE, 
                                                          Event->params.d3.d3msgdata->UU, 
														  Event->params.d3.d3msgdata->FAC);
        Send_D3N_MSG_RELEASE(Call->cr, Event->params.d3.d2handle, d3msgdata);
        D3N_TimerStart(Call, T308);
        break;

    case D3E_TIMEOUT_T306:
        /* kein break */
    case D3E_TIMEOUT_T305:
        D3N_SetState(Call, CSN_19_release_request);
        GenerateCAUSE(d3msgdata->CAUSE, Call->SavedCause);
        Send_D3N_MSG_RELEASE(Call->cr, Call->d2handle, d3msgdata); /* same cause as original disconnect message */
        D3N_TimerStart(Call, T308);
        break;

    case D3N_MSG_INFORMATION:
        Send_NL_INFO_IND(Call->CallHandle, Event->params.d3.d3msgdata);
        break;

    case D3E_NL_INFO_REQ:
        Send_D3N_MSG_INFORMATION(Call->cr, Call->d2handle, Event->params.nl.d3msgdata);
        break;

    default:
        if (IsD3Message(Event)) {
            D3N_UnexpectedD3Message(Call, Event);
            break;
        }
        TRC(DL_ERR, ("Unhandled Event(%s) in State(%s)\n",
                    Name_D3N_Events_t(Event->event),
                    Name_CallState_Network_t_(Call->state)) );
        break;
    }
    free_d3msgdata(d3msgdata);
    return Result;
}
/*---------------------------------------------------------------------------*\
 * State 15: Suspend Request
\*---------------------------------------------------------------------------*/
D3N_Error D3N_State_15(D3N_CallData_t *Call, D3N_EventData_t *Event)
{
    D3N_MSGDATA *d3msgdata = alloc_d3msgdata();
    D3N_Error Result = D3NERR_ok;

    if (d3msgdata == 0) return D3NERR_alloc_error;
    switch (Event->event) {
    case D3E_TIMEOUT_T312:
        break;

    case D3E_NL_SUSPEND_RESP:
        DisconnectBChannel(Call->CallHandle, Call->BChanData);
        /* Timer vor SuspendBChannel starten, da sonst Call->BChanData schon gelöscht ist */
        D3N_TimerStart_Ex(&Call->BChanData->TimerData, T307, (void *)Call->BChanData); /* BChanData als UserPointer übergeben */
        SuspendBChannel(Call);
        Send_D3N_MSG_SUSPEND_ACKNOWLEDGE(Call->cr, Call->d2handle, Event->params.nl.d3msgdata);
        GenerateNOT(d3msgdata->NOT, D3_NI_USER_SUSPENDED);
        Send_NL_NOTIFY_IND(Call->CallHandle, d3msgdata);
        ReleaseCall(Call);
        break;

    case D3E_NL_SUSPEND_REJECT_REQ:
        ClearCallIdentity(Call->BChanData);
        D3N_SetState(Call, CSN_10_active);
        Send_D3N_MSG_SUSPEND_REJECT(Call->cr, Call->d2handle, Event->params.nl.d3msgdata);
        break;

    case D3E_NL_DISCONNECT_REQ:
        D3N_SetState(Call, CSN_12_disconnect_indication);
        if (Event->params.nl.d3msgdata->CAUSE[0] == 0)
            GenerateCAUSE(Event->params.nl.d3msgdata->CAUSE, D3_NormalCallClearing);
        if (D3N_GlobalData.ToneOption && Call->IsAudioCall && (Call->BChanData != NULL)) {
            /*pos*/
            GeneratePRO(Event->params.nl.d3msgdata->PRO, D3_PD_IN_BAND_INFORMATION_OR_APPROPRIATE_PATTERN_NOW_AVAILABLE);
            SendProgressInfo(Call->CallHandle, MT_DISCONNECT, Event->params.nl.d3msgdata->PRO, 0, 0, 0);
            CheckCallInfoRetain(Call, Event->params.nl.d3msgdata, MT_DISCONNECT);
            Send_D3N_MSG_DISCONNECT(Call->cr, Call->d2handle, Event->params.nl.d3msgdata);  /* mit ProgressIndicator inband signalling available */
            StartTone(Call->ControllerData, Call->BChanData, NTTone_Busy);
            D3N_TimerStart(Call, T306);
        }
        else {
            DisconnectBChannel(Call->CallHandle, Call->BChanData);
            CheckCallInfoRetain(Call, Event->params.nl.d3msgdata, MT_DISCONNECT);
            Send_D3N_MSG_DISCONNECT(Call->cr, Call->d2handle, Event->params.nl.d3msgdata);
            D3N_TimerStart(Call, T305);
        }
        break;

    case D3E_NL_RELEASE_REQ:
        D3N_SetState(Call, CSN_19_release_request);
        Send_D3N_MSG_RELEASE(Call->cr, Call->d2handle, Event->params.nl.d3msgdata);
        ReleaseBChannel(Call->d2handle, Call->CallHandle, Call->BChanData);
        Call->BChanData = NULL;
        D3N_TimerStart(Call, T308);
        break;

    case D3E_NL_NOTIFY_REQ:
        Send_D3N_MSG_NOTIFY(Call->cr, Call->d2handle, Event->params.nl.d3msgdata);
        break;

    default:
        if (IsD3Message(Event)) {
            D3N_UnexpectedD3Message(Call, Event);
            break;
        }
        TRC(DL_ERR, ("Unhandled Event(%s) in State(%s)\n",
                    Name_D3N_Events_t(Event->event),
                    Name_CallState_Network_t_(Call->state)) );
        break;
    }
    free_d3msgdata(d3msgdata);
    return Result;
}
/*---------------------------------------------------------------------------*\
 * State 17: Resume Request
\*---------------------------------------------------------------------------*/
D3N_Error D3N_State_17(D3N_CallData_t *Call, D3N_EventData_t *Event)
{
    D3N_MSGDATA *d3msgdata = alloc_d3msgdata();
    D3N_Error Result = D3NERR_ok;

    if (d3msgdata == 0) return D3NERR_alloc_error;
    switch (Event->event) {
    case D3E_NL_RESUME_RESP:
        D3N_TimerStop_Ex(&Call->BChanData->TimerData);
        D3N_SetState(Call, CSN_10_active);
        /* einen eventuell Reservierten Kanal freigeben */
        RemoveReservation(Call->ControllerData, Call->d2handle);
        //ConnectBChannel(Call); /* der ist ja eigentlich noch connected */
        GenerateCHI(Event->params.nl.d3msgdata->CHI, Call->ChannelUsage, Call->BChanData, 1/* Exclusive */);
        Send_D3N_MSG_RESUME_ACKNOWLEDGE(Call->cr, Call->d2handle, Event->params.nl.d3msgdata);
        /* mit der Resume Ind sollte der Kanal von der Anwendung wieder durchgeschaltet werden */
        GenerateNOT(d3msgdata->NOT, D3_NI_USER_RESUMED);
        Send_NL_NOTIFY_IND(Call->CallHandle, d3msgdata);
        break;

    case D3E_NL_RESUME_REJECT_REQ:
        Send_D3N_MSG_RESUME_REJECT(Call->cr, Call->d2handle, Event->params.nl.d3msgdata);
        ReleaseCall(Call);
        break;

    case D3N_MSG_DISCONNECT:
        DisconnectBChannel(Call->CallHandle, Call->BChanData);
        D3N_SetState(Call, CSN_11_disconnect_request);
        SendProgressInfo(Call->CallHandle, MT_DISCONNECT, Event->params.d3.d3msgdata->PRO,
														  Event->params.d3.d3msgdata->CAUSE, 
                                                          Event->params.d3.d3msgdata->UU, 
														  Event->params.d3.d3msgdata->FAC);
        Send_NL_DISCONNECT_IND(Call->CallHandle, Event->params.d3.d3msgdata);
        break;

    default:
        if (IsD3Message(Event)) {
            D3N_UnexpectedD3Message(Call, Event);
            break;
        }
        TRC(DL_ERR, ("Unhandled Event(%s) in State(%s)\n",
                    Name_D3N_Events_t(Event->event),
                    Name_CallState_Network_t_(Call->state)) );
        break;
    }
    free_d3msgdata(d3msgdata);
    return Result;
}
/*---------------------------------------------------------------------------*\
 * State 19: Release Request
\*---------------------------------------------------------------------------*/
D3N_Error D3N_State_19(D3N_CallData_t *Call, D3N_EventData_t *Event)
{
    D3N_MSGDATA *d3msgdata = alloc_d3msgdata();
    D3N_Error Result = D3NERR_ok;

    if (d3msgdata == 0) return D3NERR_alloc_error;
    switch (Event->event) {
    case D3E_TIMEOUT_T312:
        break;

    case D3N_MSG_RELEASE_COMPLETE:
    case D3N_MSG_RELEASE:
        D3N_TimerStop(Call, T308);
        Send_NL_RELEASE_CONF(Call->CallHandle, Event->params.d3.d3msgdata);
        ReleaseBChannel(Call->d2handle, Call->CallHandle, Call->BChanData);
        ReleaseCall(Call);
        break;

    case D3E_TIMEOUT_T308:
        if (D3N_TimerIsFirstTimeout(Call, T308)) {
            /*pos*/
            GenerateCAUSE(d3msgdata->CAUSE, D3_TimerExpired);
            Send_D3N_MSG_RELEASE(Call->cr, Call->d2handle, d3msgdata);
            D3N_TimerStartAgain(Call, T308);
            break;
        }
        //PlaceBChannelInMaintenanceCondition();
        ReleaseBChannel(Call->d2handle, Call->CallHandle, Call->BChanData);
        Send_NL_RELEASE_CONF(Call->CallHandle, d3msgdata);
        ReleaseCall(Call);
        break;

    case D3N_MSG_DISCONNECT:
        break;

    case D3E_INT_RELEASE_COMPLETE_IND: /*CES*/
        DeleteCES(Event->params.intern.ICall);
        break;

    case D3N_MSG_STATUS:
        if (ExtractCallStateValue(Event->params.d3.d3msgdata->CALL_STATE) == 0) {
            /*neg*/
            break;
        }
        Send_NL_STATUS_IND(Call->CallHandle, Event->params.d3.d3msgdata); /* TODO: Indicate Error */
        D3N_TimerStop(Call, T308);
        ReleaseBChannel(Call->d2handle, Call->CallHandle, Call->BChanData);
        ReleaseCall(Call);
        break;

    case D3E_INT_INFO_IND: /*CES*/
        Send_NL_INFO_IND(Call->CallHandle, Event->params.intern.d3msgdata);
        break;

    case D3N_MSG_INFORMATION:
        Send_NL_INFO_IND(Call->CallHandle, Event->params.d3.d3msgdata); /* optional */
        break;

    default:
        if (IsD3Message(Event)) {
            D3N_UnexpectedD3Message(Call, Event);
            break;
        }
        TRC(DL_ERR, ("Unhandled Event(%s) in State(%s)\n",
                    Name_D3N_Events_t(Event->event),
                    Name_CallState_Network_t_(Call->state)) );
        break;
    }
    free_d3msgdata(d3msgdata);
    return Result;
}
/*---------------------------------------------------------------------------*\
 * State 19I: Release Request
\*---------------------------------------------------------------------------*/
D3N_Error D3N_State_19I(D3N_CallData_t *ICall, D3N_EventData_t *Event)
{
    D3N_MSGDATA *d3msgdata = alloc_d3msgdata();
    D3N_Error Result = D3NERR_ok;

    if (d3msgdata == 0) return D3NERR_alloc_error;
    switch (Event->event) {
    case D3N_MSG_RELEASE_COMPLETE:
    case D3N_MSG_RELEASE:
        D3N_TimerStop(ICall, T308);
        Send_INT_RELEASE_COMPLETE_IND(ICall, Event->params.d3.d3msgdata);
        break;

    case D3N_MSG_DISCONNECT:
        break;

    case D3E_TIMEOUT_T308:
        GenerateCAUSE(d3msgdata->CAUSE, D3_TimerExpired);
        if (!D3N_TimerIsFirstTimeout(ICall, T308)) {
            /*neg*/
            Send_INT_RELEASE_COMPLETE_IND(ICall, d3msgdata);
            break;
        }
        Send_D3N_MSG_RELEASE(ICall->GlobalCall->cr, ICall->d2handle, d3msgdata);
        D3N_TimerStartAgain(ICall, T308);
        break;

    case D3N_MSG_STATUS:
        LogError(Event);
        break;

    case D3N_MSG_INFORMATION:
        break;

    default:
        if (IsD3Message(Event)) {
            D3N_UnexpectedD3Message(ICall, Event);
            break;
        }
        TRC(DL_ERR, ("Unhandled Event(%s) in State(%s)\n",
                    Name_D3N_Events_t(Event->event),
                    Name_CallState_Network_t_(ICall->state)) );
        break;
    }
    free_d3msgdata(d3msgdata);
    return Result;
}
/*---------------------------------------------------------------------------*\
 * State 22: Call Abort
\*---------------------------------------------------------------------------*/
D3N_Error D3N_State_22(D3N_CallData_t *Call, D3N_EventData_t *Event)
{
    D3N_CallData_t *ICall;
    D3N_MSGDATA *d3msgdata = alloc_d3msgdata();
    D3N_Error Result = D3NERR_ok;

    if (d3msgdata == 0) return D3NERR_alloc_error;
    switch (Event->event) {
    case D3N_MSG_ALERTING:
    case D3N_MSG_CONNECT:
    case D3N_MSG_CALL_PROCEEDING:
    case D3N_MSG_SETUP_ACKNOWLEDGE:
        ICall = CreateCES(Call, Event->params.d3.d2handle);
        GenerateCAUSE(d3msgdata->CAUSE, D3_InvalidCR);
        Send_INT_RELEASE_REQ(ICall, d3msgdata);
        break;

    case D3N_MSG_RELEASE:
        Send_D3N_MSG_RELEASE_COMPLETE(Call->cr, Event->params.d3.d2handle, d3msgdata);
        break;

    case D3N_MSG_RELEASE_COMPLETE:
        break;

    case D3E_INT_RELEASE_COMPLETE_IND: /*CES*/
        DeleteCES(Event->params.intern.ICall);
        break;

    case D3E_TIMEOUT_T312:
        D3N_TimerClearFlag(Call, T312);
        D3N_SetState(Call, CSN_00_null_state);
        if (!HasIndividualCall(Call)) {
            /* keine Individual Calls vorhanden, Call Ressource sofort löschen */
            ReleaseCall(Call);
            Result = D3NERR_call_has_been_released;
        }
        break;

    default:
        if (IsD3Message(Event)) {
            D3N_UnexpectedD3Message(Call, Event);
            break;
        }
        TRC(DL_ERR, ("Unhandled Event(%s) in State(%s)\n",
                    Name_D3N_Events_t(Event->event),
                    Name_CallState_Network_t_(Call->state)) );
        break;
    }
    free_d3msgdata(d3msgdata);
    return Result;
}
/*---------------------------------------------------------------------------*\
 * State 25: Overlap Receiving
\*---------------------------------------------------------------------------*/
D3N_Error D3N_State_25(D3N_CallData_t *Call, D3N_EventData_t *Event)
{
    D3N_CallData_t *ICall;
    D3N_MSGDATA *d3msgdata = alloc_d3msgdata();
    D3N_Error Result = D3NERR_ok;
    unsigned Cause;

    if (d3msgdata == 0) return D3NERR_alloc_error;
    switch (Event->event) {
    case D3N_MSG_SETUP_ACKNOWLEDGE:
        if (!IsBroadcastSetupReq(Call)) {
            /*neg*/
            GenerateCAUSE(d3msgdata->CAUSE, D3_MsgNotCompatibleWithCallState);
            GenerateCALL_STATE(d3msgdata->CALL_STATE, Call->state);
            Send_D3N_MSG_STATUS(Call->cr, Event->params.d3.d2handle, d3msgdata);
            break;
        }
        SendProgressInfo(Call->CallHandle, MT_SETUP_ACKNOWLEDGE, Event->params.d3.d3msgdata->PRO, 0, 0, 0);
        ICall = CreateCES(Call, Event->params.d3.d2handle);
        if (!IsChannelOK(Call, Event->params.d3.d2handle, Event->params.d3.d3msgdata->CHI, &Cause, 0)) {
            /*neg*/
            GenerateCAUSE(d3msgdata->CAUSE, Cause);
            Send_INT_RELEASE_REQ(ICall, d3msgdata);
            break;
        }
        if (MaxExceeded(Call)) {
            GenerateCAUSE(d3msgdata->CAUSE, D3_ResourceUnavailable);
            Send_INT_RELEASE_REQ(ICall, d3msgdata);
            break;
        }
        Send_INT_SETUP_ACK_REQ(ICall);
        //Send_D3N_MSG_INFORMATION(Call->cr, Event->params.d3.d2handle, d3msgdata); /* TODO (wichtig): Info Messages from Queue */
        break;

    case D3E_NL_MORE_INFO_REQ:
        D3N_TimerStop(Call, T304);
        if (!IsBroadcastSetupReq(Call)) {
            /*neg*/
            Send_D3N_MSG_INFORMATION(Call->cr, Call->d2handle, Event->params.nl.d3msgdata);
        }
        else {
            /*pos*/
            AddInfoMessageToQueue(Event);
            Send_INT_INFO_REQ_ToAllCES(Call, Event->params.nl.d3msgdata); /* TODO: all active CES ??? vermutlich okay so */
        }
        D3N_TimerStart(Call, T304);
        break;

    case D3E_INT_ALERTING_IND: /*CES*/
        D3N_TimerStop(Call, T304);
        D3N_SetState(Call, CSN_07_call_received);
        Send_NL_ALERTING_IND(Call->CallHandle, Event->params.intern.d3msgdata);
        D3N_TimerStart(Call, T301);
        break;

    case D3E_INT_RELEASE_COMPLETE_IND: /*CES*/
        DeleteCES(Event->params.intern.ICall);
        break;

    case D3E_INT_RELEASE_IND: /*CES*/
        if (OtherCesAbleToProceed(Call, Event->params.intern.ICall) || D3N_IsTimerRunning(Call, T312)) {
            /*pos*/
            SaveCause(Call, ExtractCauseValue(Event->params.intern.d3msgdata->CAUSE));
            break;
        }
        Send_NL_RELEASE_IND(Call->CallHandle, Event->params.intern.d3msgdata);
        D3N_TimerStop(Call, T304);
        ReleaseBChannel(Call->d2handle, Call->CallHandle, Call->BChanData);
        ReleaseCall(Call);
        Result = D3NERR_call_has_been_released;
        break;

    case D3E_TIMEOUT_T312:
        if (AnyCesAbleToProceed(Call)) {
            /*pos*/
            break;
        }
        GenerateCAUSE(d3msgdata->CAUSE, Call->SavedCause);
        Send_NL_RELEASE_IND(Call->CallHandle, d3msgdata);
        D3N_TimerStop(Call, T304);
        ReleaseBChannel(Call->d2handle, Call->CallHandle, Call->BChanData);
        ReleaseCall(Call);
        break;

    case D3E_INT_CONNECT_IND: /*CES*/
        /* Abfrage des B-Kanals wegen anklopfen */
        if (!IsChannelOK(Call, Event->params.intern.ICall->d2handle, 
                            Event->params.intern.d3msgdata->CHI, &Cause, 1 /*ForceBChannelAlloc*/)) {
            /*neg*/
            GenerateCAUSE(d3msgdata->CAUSE, Cause);
			if (Call->ChannelUsage == D3N_UseNoChannel) {
				if (D3N_IsTimerRunning(Call, T312)) {
					/*pos*/
					D3N_SetState(Call, CSN_22_call_abort);
				}
				else 
					D3N_SetState(Call, CSN_00_null_state);

				D3N_TimerStop(Call, T304);
				Send_INT_RELEASE_REQ_ToAllCES(Call, d3msgdata);
				Send_NL_RELEASE_IND(Call->CallHandle, d3msgdata);
			} else {
            	Send_INT_RELEASE_REQ(Event->params.intern.ICall, d3msgdata); /* CES */
			}
            break;
        }
        D3N_TimerStop(Call, T304);
        PreselectCES(Event->params.intern.ICall);
        D3N_SetState(Call, CSN_08_connect_request);
        Send_NL_CONNECT_IND(Call->CallHandle, Event->params.intern.d3msgdata);
        break;

    case D3E_INT_CALL_PROC_IND: /*CES*/
        D3N_TimerStop(Call, T304);
        D3N_SetState(Call, CSN_09_incoming_call_proceeding);
        Send_NL_PROCEEDING_IND(Call->CallHandle, Event->params.intern.d3msgdata);
        D3N_TimerStart(Call, T310);
        break;

    case D3E_INT_PROGRESS_IND: /*CES*/
        Send_NL_PROGRESS_IND(Call->CallHandle, Event->params.intern.d3msgdata);
        break;

    case D3E_INT_INFO_IND: /*CES*/
        Send_NL_INFO_IND(Call->CallHandle, Event->params.intern.d3msgdata);
        break;

    case D3N_MSG_ALERTING:
        if (!IsBroadcastSetupReq(Call)) {
            /*neg*/
            D3N_TimerStop(Call, T304);
            D3N_SetState(Call, CSN_07_call_received);
            SendProgressInfo(Call->CallHandle, MT_ALERTING, Event->params.d3.d3msgdata->PRO, 0, 
                                                            Event->params.d3.d3msgdata->UU, 
															Event->params.d3.d3msgdata->FAC);
            Send_NL_ALERTING_IND(Call->CallHandle, Event->params.d3.d3msgdata);
            if (D3N_GlobalData.ToneOption && Call->IsAudioCall && (Call->BChanData != NULL))
                StartTone(Call->ControllerData, Call->BChanData, NTTone_Alert);
            D3N_TimerStart(Call, T301);
            break;
        }
        if (!IsChannelOK(Call, Event->params.d3.d2handle, Event->params.d3.d3msgdata->CHI, &Cause, 0)) {
            /*neg*/
            ICall = CreateCES(Call, Event->params.d3.d2handle);
            GenerateCAUSE(d3msgdata->CAUSE, Cause);
            Send_INT_RELEASE_REQ(ICall, d3msgdata);
            break;
        }
        D3N_TimerStop(Call, T304);
        D3N_TimerStart(Call, T301);
        D3N_SetState(Call, CSN_07_call_received);
        SendProgressInfo(Call->CallHandle, MT_ALERTING, Event->params.d3.d3msgdata->PRO, 0, 
                                                        Event->params.d3.d3msgdata->UU, 
														Event->params.d3.d3msgdata->FAC);
        Send_NL_ALERTING_IND(Call->CallHandle, Event->params.d3.d3msgdata);
        if (D3N_GlobalData.ToneOption && Call->IsAudioCall && (Call->BChanData != NULL))
            StartTone(Call->ControllerData, Call->BChanData, NTTone_Alert);
        ICall = CreateCES(Call, Event->params.d3.d2handle);
        Send_INT_ALERTING_REQ(ICall);
        break;

    case D3N_MSG_CONNECT:
        if (!IsBroadcastSetupReq(Call)) {
            /*neg*/
            D3N_TimerStop(Call, T304);
            D3N_SetState(Call, CSN_08_connect_request);
            Send_NL_CONNECT_IND(Call->CallHandle, Event->params.d3.d3msgdata);
            break;
        }
        if (!IsChannelOK(Call, Event->params.d3.d2handle, Event->params.d3.d3msgdata->CHI, &Cause, 1 /*ForceBChannelAlloc*/)) {
            /*neg*/
            ICall = CreateCES(Call, Event->params.d3.d2handle);
            GenerateCAUSE(d3msgdata->CAUSE, Cause);
			if (Call->ChannelUsage == D3N_UseNoChannel) {
				if (D3N_IsTimerRunning(Call, T312)) {
					/*pos*/
					D3N_SetState(Call, CSN_22_call_abort);
				}
				else 
					D3N_SetState(Call, CSN_00_null_state);

				D3N_TimerStop(Call, T304);
				Send_INT_RELEASE_REQ_ToAllCES(Call, d3msgdata);
				Send_NL_RELEASE_IND(Call->CallHandle, d3msgdata);
			} else {
            	Send_INT_RELEASE_REQ(ICall, d3msgdata);
			}
            break;
        }
        D3N_TimerStop(Call, T304);
        D3N_SetState(Call, CSN_08_connect_request);
        ICall = CreateCES(Call, Event->params.d3.d2handle);
        PreselectCES(ICall);
        Send_INT_CONNECT_REQ(ICall);
        Send_NL_CONNECT_IND(Call->CallHandle, Event->params.d3.d3msgdata);
        break;

    case D3N_MSG_PROGRESS:
        if (!IsBroadcastSetupReq(Call)) {
            /*neg*/
            SendProgressInfo(Call->CallHandle, MT_PROGRESS, Event->params.d3.d3msgdata->PRO, Event->params.d3.d3msgdata->CAUSE, 0, 0);
            Send_NL_PROGRESS_IND(Call->CallHandle, Event->params.d3.d3msgdata);
            break;
        }
        GenerateCAUSE(d3msgdata->CAUSE, D3_MsgNotCompatibleWithCallState);
        GenerateCALL_STATE(d3msgdata->CALL_STATE, CSN_06_call_present);
        Send_D3N_MSG_STATUS(Call->cr, Event->params.d3.d2handle, d3msgdata);
        break;

    case D3N_MSG_INFORMATION:
        if (!IsBroadcastSetupReq(Call)) {
            /*neg*/
            Send_NL_INFO_IND(Call->CallHandle, Event->params.d3.d3msgdata);
            break;
        }
        GenerateCAUSE(d3msgdata->CAUSE, D3_MsgNotCompatibleWithCallState);
        GenerateCALL_STATE(d3msgdata->CALL_STATE, CSN_06_call_present);
        Send_D3N_MSG_STATUS(Call->cr, Event->params.d3.d2handle, d3msgdata);
        break;

    case D3N_MSG_CALL_PROCEEDING:
        if (!IsBroadcastSetupReq(Call)) {
            /*neg*/
            D3N_TimerStop(Call, T304);
            D3N_SetState(Call, CSN_09_incoming_call_proceeding);
            SendProgressInfo(Call->CallHandle, MT_CALL_PROCEEDING, Event->params.d3.d3msgdata->PRO, 0, 0, 0);
            Send_NL_PROCEEDING_IND(Call->CallHandle, Event->params.d3.d3msgdata);
            D3N_TimerStart(Call, T310);
            break;
        }
        if (!IsChannelOK(Call, Event->params.d3.d2handle, Event->params.d3.d3msgdata->CHI, &Cause, 0)) {
            /*neg*/
            ICall = CreateCES(Call, Event->params.d3.d2handle);
            GenerateCAUSE(d3msgdata->CAUSE, Cause);
            Send_INT_RELEASE_REQ(ICall, d3msgdata);
            break;
        }
        D3N_TimerStop(Call, T304);
        D3N_TimerStart(Call, T310);
        D3N_SetState(Call, CSN_09_incoming_call_proceeding);
        SendProgressInfo(Call->CallHandle, MT_CALL_PROCEEDING, Event->params.d3.d3msgdata->PRO, 0, 0, 0);
        Send_NL_PROCEEDING_IND(Call->CallHandle, Event->params.d3.d3msgdata);
        ICall = CreateCES(Call, Event->params.d3.d2handle);
        Send_INT_CALL_PROC_REQ(ICall);
        break;

    case D3N_MSG_DISCONNECT:
        if (!IsBroadcastSetupReq(Call)) {
            /*neg*/
            D3N_TimerStop(Call, T304);
            DisconnectBChannel(Call->CallHandle, Call->BChanData);
            D3N_SetState(Call, CSN_11_disconnect_request);
			SendProgressInfo(Call->CallHandle, MT_DISCONNECT, Event->params.d3.d3msgdata->PRO,
															  Event->params.d3.d3msgdata->CAUSE, 
															  Event->params.d3.d3msgdata->UU, 
															  Event->params.d3.d3msgdata->FAC);
            Send_NL_DISCONNECT_IND(Call->CallHandle, Event->params.d3.d3msgdata);
            break;
        }
        GenerateCAUSE(d3msgdata->CAUSE, D3_MsgNotCompatibleWithCallState);
        GenerateCALL_STATE(d3msgdata->CALL_STATE, CSN_06_call_present);
        Send_D3N_MSG_STATUS(Call->cr, Event->params.d3.d2handle, d3msgdata);
        break;

    case D3N_MSG_RELEASE:
        if (!IsBroadcastSetupReq(Call)) {
            /*neg*/
            D3N_TimerStop(Call, T304);
            Send_NL_RELEASE_IND(Call->CallHandle, Event->params.d3.d3msgdata);
            ReleaseBChannel(Call->d2handle, Call->CallHandle, Call->BChanData);
            Send_D3N_MSG_RELEASE_COMPLETE(Call->cr, Event->params.d3.d2handle, d3msgdata);
            ReleaseCall(Call);
            break;
        }        
        SendProgressInfo(Call->CallHandle, MT_PROGRESS, 0, Event->params.d3.d3msgdata->CAUSE, 
                                                           Event->params.d3.d3msgdata->UU, 
														   Event->params.d3.d3msgdata->FAC);
        Send_D3N_MSG_RELEASE_COMPLETE(Call->cr, Event->params.d3.d2handle, d3msgdata);
        break;

    case D3N_MSG_RELEASE_COMPLETE:
        if (!IsBroadcastSetupReq(Call)) {
            /*neg*/
            D3N_TimerStop(Call, T304);
            ReleaseBChannel(Call->d2handle, Call->CallHandle, Call->BChanData);
            Send_NL_RELEASE_IND(Call->CallHandle, Event->params.d3.d3msgdata);
            ReleaseCall(Call);
            break;
        }
        SendProgressInfo(Call->CallHandle, MT_PROGRESS, 0, Event->params.d3.d3msgdata->CAUSE, 
                                                           Event->params.d3.d3msgdata->UU, 
														   Event->params.d3.d3msgdata->FAC);
        SaveCause(Call, ExtractCauseValue(Event->params.d3.d3msgdata->CAUSE));
        break;

    case D3E_NL_DISCONNECT_REQ:
        D3N_TimerStop(Call, T304);
        if (!IsBroadcastSetupReq(Call)) {
            /*neg*/
            D3N_SetState(Call, CSN_12_disconnect_indication);
            if (Event->params.nl.d3msgdata->CAUSE[0] == 0)
                GenerateCAUSE(Event->params.nl.d3msgdata->CAUSE, D3_NormalCallClearing);
            if (Call->IsAudioCall && (Call->BChanData != NULL))
                GeneratePRO(Event->params.nl.d3msgdata->PRO, D3_PD_IN_BAND_INFORMATION_OR_APPROPRIATE_PATTERN_NOW_AVAILABLE);
            SendProgressInfo(Call->CallHandle, MT_DISCONNECT, Event->params.nl.d3msgdata->PRO, 0, 0, 0);
            CheckCallInfoRetain(Call, Event->params.nl.d3msgdata, MT_DISCONNECT);
            Send_D3N_MSG_DISCONNECT(Call->cr, Call->d2handle, Event->params.nl.d3msgdata);
            DisconnectBChannel(Call->CallHandle, Call->BChanData);
            D3N_TimerStart(Call, T305);
            break;
        }
        if (!D3N_IsTimerRunning(Call, T312)) {
            /*neg*/
            D3N_SetState(Call, CSN_00_null_state);
        }
        else 
            D3N_SetState(Call, CSN_22_call_abort);

        Send_INT_RELEASE_REQ_ToAllCES(Call, Event->params.nl.d3msgdata);
        ReleaseBChannel(Call->d2handle, Call->CallHandle, Call->BChanData);
        Call->BChanData = NULL;
        Send_NL_RELEASE_IND(Call->CallHandle, Event->params.nl.d3msgdata);
        break;

    case D3E_TIMEOUT_T304:
        if (!IsBroadcastSetupReq(Call)) {
            /*neg*/
            D3N_SetState(Call, CSN_12_disconnect_indication);
            GenerateCAUSE(d3msgdata->CAUSE, D3_NormalCallClearing);
            if (Call->IsAudioCall && (Call->BChanData != NULL))
                GeneratePRO(d3msgdata->PRO, D3_PD_IN_BAND_INFORMATION_OR_APPROPRIATE_PATTERN_NOW_AVAILABLE);
            SendProgressInfo(Call->CallHandle, MT_DISCONNECT, d3msgdata->PRO, 0, 0, 0);
            CheckCallInfoRetain(Call, d3msgdata, MT_DISCONNECT);
            Send_D3N_MSG_DISCONNECT(Call->cr, Call->d2handle, d3msgdata);
            DisconnectBChannel(Call->CallHandle, Call->BChanData);
            D3N_TimerStart(Call, T305);
            break;
        }
        if (!D3N_IsTimerRunning(Call, T312)) {
            /*neg*/
            D3N_SetState(Call, CSN_00_null_state);
        }
        else 
            D3N_SetState(Call, CSN_22_call_abort);

        GenerateCAUSE(d3msgdata->CAUSE, D3_TimerExpired);
        Send_INT_RELEASE_REQ_ToAllCES(Call, d3msgdata);
        ReleaseBChannel(Call->d2handle, Call->CallHandle, Call->BChanData);
        Call->BChanData = NULL;
        /* if T304 expired send saved cause in release ind */
        GenerateCAUSE(d3msgdata->CAUSE, Call->SavedCause);
        Send_NL_RELEASE_IND(Call->CallHandle, d3msgdata);
        break;

    case D3E_NL_RELEASE_REQ:
        D3N_TimerStop(Call, T304);
        if (!IsBroadcastSetupReq(Call)) {
            /*neg*/
            D3N_SetState(Call, CSN_19_release_request);
            Send_D3N_MSG_RELEASE(Call->cr, Call->d2handle, Event->params.nl.d3msgdata);
            D3N_TimerStart(Call, T308);
            break;
        }
        if (!D3N_IsTimerRunning(Call, T312)) {
            /*neg*/
            D3N_SetState(Call, CSN_00_null_state);
        }
        else 
            D3N_SetState(Call, CSN_22_call_abort);

        Send_INT_RELEASE_REQ_ToAllCES(Call, Event->params.nl.d3msgdata);
        ReleaseBChannel(Call->d2handle, Call->CallHandle, Call->BChanData);
        Call->BChanData = NULL;
        Send_NL_RELEASE_IND(Call->CallHandle, 0);
        break;

    default:
        if (IsD3Message(Event)) {
            D3N_UnexpectedD3Message(Call, Event);
            break;
        }
        TRC(DL_ERR, ("Unhandled Event(%s) in State(%s)\n",
                    Name_D3N_Events_t(Event->event),
                    Name_CallState_Network_t_(Call->state)) );
        break;
    }
    free_d3msgdata(d3msgdata);
    return Result;
}

/*---------------------------------------------------------------------------*\
 * State 25I: Overlap Receiving
\*---------------------------------------------------------------------------*/
D3N_Error D3N_State_25I(D3N_CallData_t *ICall, D3N_EventData_t *Event)
{
    D3N_MSGDATA *d3msgdata = alloc_d3msgdata();
    D3N_Error Result = D3NERR_ok;

    if (d3msgdata == 0) return D3NERR_alloc_error;
    switch (Event->event) {
    case D3E_INT_INFO_REQ:
        D3N_TimerStop(ICall, T304);
        Send_D3N_MSG_INFORMATION(ICall->GlobalCall->cr, ICall->d2handle, Event->params.intern.d3msgdata);
        D3N_TimerStart(ICall, T304);
        break;

    case D3N_MSG_ALERTING:
        D3N_TimerStop(ICall, T304);
        D3N_SetState(ICall, CSN_07_call_received);
        SendProgressInfo(ICall->GlobalCall->CallHandle, MT_ALERTING, Event->params.d3.d3msgdata->PRO, 0, 
                                                                     Event->params.d3.d3msgdata->UU, 
																	 Event->params.d3.d3msgdata->FAC);
        Send_INT_ALERTING_IND(ICall, Event->params.d3.d3msgdata);
        break;

    case D3N_MSG_CONNECT:
        D3N_TimerStop(ICall, T304);
        D3N_SetState(ICall, CSN_08_connect_request);
        Send_INT_CONNECT_IND(ICall, Event->params.d3.d3msgdata);
        break;

    case D3N_MSG_CALL_PROCEEDING:
        SendProgressInfo(ICall->GlobalCall->CallHandle, MT_CALL_PROCEEDING, Event->params.d3.d3msgdata->PRO, 0, 0, 0);
        D3N_TimerStop(ICall, T304);
        D3N_SetState(ICall, CSN_09_incoming_call_proceeding);
        Send_INT_CALL_PROC_IND(ICall, Event->params.d3.d3msgdata);
        D3N_TimerStart(ICall, T310);
        break;

    case D3N_MSG_PROGRESS:
        D3N_TimerStop(ICall, T304);
        SendProgressInfo(ICall->GlobalCall->CallHandle, MT_PROGRESS, Event->params.d3.d3msgdata->PRO, Event->params.d3.d3msgdata->CAUSE, 0, 0);
        Send_INT_PROGRESS_IND(ICall, Event->params.d3.d3msgdata);
        break;

    case D3N_MSG_STATUS:
        LogError(Event);
        break;

    case D3N_MSG_RELEASE:
        D3N_TimerStop(ICall, T304);
        Send_D3N_MSG_RELEASE_COMPLETE(ICall->GlobalCall->cr, Event->params.d3.d2handle, d3msgdata);
        /* möglicherweise wird hier schon der gesamte Ruf weggeräumt */
        if (Send_INT_RELEASE_IND(ICall, Event->params.d3.d3msgdata) == D3NERR_call_has_been_released)
            /* Call Struktur ab hier ungültig */
            break;
        Send_INT_RELEASE_COMPLETE_IND(ICall, Event->params.d3.d3msgdata);
        /* IndividualProcessEndsHere */
        break;

    case D3N_MSG_RELEASE_COMPLETE:
        /* Implementation Option: Verhalten genauso wie bei D3N_MSG_DISCONNECT */
        D3N_TimerStop(ICall, T304);
        /* möglicherweise wird hier schon der gesamte Ruf weggeräumt */
        if (Send_INT_RELEASE_IND(ICall, Event->params.d3.d3msgdata) == D3NERR_call_has_been_released)
            /* Call Struktur ab hier ungültig */
            break;
        Send_INT_RELEASE_COMPLETE_IND(ICall, Event->params.d3.d3msgdata);
        /* IndividualProcessEndsHere */
        break;

    case D3E_TIMEOUT_T304:
        D3N_SetState(ICall, CSN_19_release_request);
        GenerateCAUSE(d3msgdata->CAUSE, D3_TimerExpired);
        Send_D3N_MSG_RELEASE(ICall->GlobalCall->cr, ICall->d2handle, d3msgdata);
        D3N_TimerStart(ICall, T308);
        Send_INT_RELEASE_IND(ICall, d3msgdata);
        break;

    case D3E_INT_RELEASE_REQ:
        D3N_TimerStop(ICall, T304);
        D3N_SetState(ICall, CSN_19_release_request);
        Send_D3N_MSG_RELEASE(ICall->GlobalCall->cr, ICall->d2handle, Event->params.intern.d3msgdata);
        D3N_TimerStart(ICall, T308);
        break;

    case D3N_MSG_DISCONNECT:
        D3N_TimerStop(ICall, T304);
        D3N_SetState(ICall, CSN_19_release_request);
		SendProgressInfo(ICall->GlobalCall->CallHandle, MT_PROGRESS, Event->params.d3.d3msgdata->PRO,
																	 Event->params.d3.d3msgdata->CAUSE, 
																	 Event->params.d3.d3msgdata->UU, 
																	 Event->params.d3.d3msgdata->FAC);
        Send_D3N_MSG_RELEASE(ICall->GlobalCall->cr, ICall->d2handle, Event->params.d3.d3msgdata);
        D3N_TimerStart(ICall, T308);
        Send_INT_RELEASE_IND(ICall, Event->params.d3.d3msgdata);
        break;

    default:
        if (IsD3Message(Event)) {
            D3N_UnexpectedD3Message(ICall, Event);
            break;
        }
        TRC(DL_ERR, ("Unhandled Event(%s) in State(%s)\n",
                    Name_D3N_Events_t(Event->event),
                    Name_CallState_Network_t_(ICall->state)) );
        break;
    }
    free_d3msgdata(d3msgdata);
    return Result;
}

#endif /* #if !defined(KILL_NT_MODE) */
