
#include "debug.h"
#include "asn1.h"
#include "d3n_facility.h"
#include "d3n_fac_3pty.h"
#include "d3n_const.h"
#include "d3n_ressource.h"
#include "d3n_handler.h"
#include "d3n_send.h"
#include "d3n_cr.h"
#include "messages.h"
#include "queues.h"
#include "d3_data.h"

/*---------------------------------------------------------------------------*/
#define    TRC(a,b)         D_PRINTF(DEBUG_ID_D3, DEBUG_SUBID_D3N_FACILITY, a, b)

/*##########################################################################*\
 *##########################################################################*
 *##########################################################################*
\*##########################################################################*/
#if defined (PTY3_NT)


/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
D3N_Error D3N_3PTY_HandleInvoke(D3N_ControllerData_t *ControllerData __attribute__((unused)), D3N_MSGDATA *d3msgdata __attribute__((unused)), D3N_CallData_t *Call, 
                                D3N_FacilityData_t *FacilityData, BYTE *Argument __attribute__((unused)), BYTE *Ende __attribute__((unused)))
{
    D3N_CallData_t *ActiveCall;

    assert(Call != 0);
    switch (FacilityData->Operation) {
    case PTY3_OP_Begin:
        TRC(DL_TRC, ("Begin3PTY\n") );
        if (Call->auxstate != ASN_call_held) {
            TRC(DL_TRC, ("Ruf ist nicht im AuxState CallHeld\n") );
            D3N_3PTY_SendReturnError(FacilityData, D3N_FAC_invalidCallState);
            /* damit die FacilityData Struktur wieder gelöscht wird */
            return D3NERR_facility_error;
        }
        ActiveCall = FindActiveCall(FacilityData->d2handle);
        if ((ActiveCall == 0) || (Call == 0) || (Call->state != CSN_10_active) || (Call->auxstate != ASN_call_held)) {
            D3N_3PTY_SendReturnError(FacilityData, D3N_FAC_invalidCallState);
            /* damit die FacilityData Struktur wieder gelöscht wird */
            return D3NERR_facility_error;
        } 
        FacilityData->params.pty3.HeldCallHandle = Call->CallHandle;
        FacilityData->params.pty3.ActiveCallHandle = ActiveCall->CallHandle;
        /* hier Timer starten und CAPI benachrichtigen */
        D3N_TimerStart_Ex(&FacilityData->TimerData, TSupplService, FacilityData);
        D3N_PTY3_AskForPermission(FacilityData->Operation, Call->CallHandle, ActiveCall->CallHandle);
        break;

    case PTY3_OP_End:
        TRC(DL_TRC, ("End3PTY\n") );
        /* 3PTY_END wird immer sofort bestätigt, es gibt keinen Timer und keine Ressource dazu */
        D3N_3PTY_SendReturnResult(FacilityData);
        /* diese Operation kann sowohl auf dem gehaltenen als auch auf dem aktiven Call reinkommen */
        if (Call->auxstate != ASN_call_held) {
        	/* gehaltenen suchen wir nicht, muss, wenn noetig dann oben passieren */
        	/* die Funktion AskForPermission sendet wie beim 3PTY_BEGIN eine Indication nach oben, es wird hier aber keine Antwort mehr erwartet */
        	D3N_PTY3_AskForPermission(FacilityData->Operation, Call->CallHandle, Call->CallHandle);
        	FreeFacilityData(FacilityData);
        	break;
        }
        ActiveCall = FindActiveCall(FacilityData->d2handle);
        if (ActiveCall == 0) {
        	/* ups, da gabs wohl mehr als einen oder gar keinen mehr */
			/* die Funktion AskForPermission sendet wie beim 3PTY_BEGIN eine Indication nach oben, es wird hier aber keine Antwort mehr erwartet */
			D3N_PTY3_AskForPermission(FacilityData->Operation, Call->CallHandle, 0);
			FreeFacilityData(FacilityData);
			break;
        } 
        /* die Funktion AskForPermission sendet wie beim 3PTY_BEGIN eine Indication nach oben, es wird hier aber keine Antwort mehr erwartet */
        D3N_PTY3_AskForPermission(FacilityData->Operation, Call->CallHandle, ActiveCall->CallHandle);
        FreeFacilityData(FacilityData);
        break;
        
    default:
        /* dieser Fall dürfte nie auftreten, da für 3PTY nur zwei Operationen definiert sind und beide behandelt werden */
        TRC(DL_ERR, ("Unbekannte 3PTY Operation (Invoke) %u !!\n", FacilityData->Operation) );
        D3N_3PTY_SendReturnError(FacilityData, D3N_FAC_notImplemented);
        return D3NERR_facility_error;
    }
    return D3NERR_ok;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void D3N_3PTY_HandleReject(D3N_ControllerData_t *ControllerData __attribute__((unused)), D3N_MSGDATA *d3msgdata __attribute__((unused)), D3N_CallData_t *Call __attribute__((unused)), 
                           D3N_FacilityData_t *FacilityData, unsigned ProblemType __attribute__((unused)), unsigned ProblemValue __attribute__((unused)))
{
    switch (FacilityData->Operation) {
    case PTY3_OP_Begin:
    case PTY3_OP_End:
    default:
        TRC(DL_ERR, ("3PTY Reject Operation %u unerwartet !!\n", FacilityData->Operation) );
        break;
    }
    FreeFacilityData(FacilityData);
}
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void D3N_3PTY_SendReturnResult(D3N_FacilityData_t *FacilityData)
{
    unsigned char *p;
    D3N_MSGDATA *d3msgdata = alloc_d3msgdata();

    TRC(DL_TRC, ("D3N_3PTY_SendReturnResult: InvokeID(%d) Operation(%u) d2handle(%u) CallReference(0x%02x)\n", 
                    FacilityData->InvokeID, FacilityData->Operation, FacilityData->d2handle, FacilityData->CallReference) );
    assert(FacilityData != 0);                    
    assert(d3msgdata != 0);                    
    if (d3msgdata == 0) return;
    assert((FacilityData->Operation == PTY3_OP_Begin) || (FacilityData->Operation == PTY3_OP_End));
    p = CodeReturnResultComponentHeader(d3msgdata->FAC, FacilityData->InvokeID, D3N_FAC_3PTY, FacilityData->Operation);
    /* keine Parameter vorhanden */
    CodeReturnResultComponentLength(d3msgdata->FAC, p);

    Send_D3N_MSG_FACILITY (FacilityData->CallReference, FacilityData->d2handle, d3msgdata);
    free_d3msgdata(d3msgdata);
}
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void D3N_3PTY_SendReturnError(D3N_FacilityData_t *FacilityData, unsigned ErrorValue)
{
    unsigned char *p;
    D3N_MSGDATA *d3msgdata = alloc_d3msgdata();

    TRC(DL_TRC, ("D3N_3PTY_SendReturnError: InvokeID(%d) Operation(%u) d2handle(%u) CallReference(0x%02x) SupplService(%u) ErrorValue(%u)\n", 
                    FacilityData->InvokeID, FacilityData->Operation, FacilityData->d2handle, 
                    FacilityData->CallReference, FacilityData->SupplService, ErrorValue) );
    assert(FacilityData != 0);                    
    if (d3msgdata == 0) return;
    p = CodeReturnErrorComponentHeader(d3msgdata->FAC, FacilityData->InvokeID, FacilityData->SupplService, ErrorValue);
    /* keine Parameter vorhanden */
    CodeComponentLength(d3msgdata->FAC, p);

    Send_D3N_MSG_FACILITY (FacilityData->CallReference, FacilityData->d2handle, d3msgdata);
    free_d3msgdata(d3msgdata);
}
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void D3N_3PTY_HandleTimer(D3N_FacilityData_t *FacilityData)
{
    assert(FacilityData != 0);
    TRC(DL_TRC, ("D3N_3PTY_HandleTimer: SupplService(%s) Operation(%u) InvokeID(%d)\n", 
                  Name_D3N_SupplServices_t_(FacilityData->SupplService), FacilityData->Operation, FacilityData->InvokeID) );
    D3N_3PTY_SendReturnError(FacilityData, D3N_FAC_notAvailable);
    FreeFacilityData(FacilityData);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void D3N_PTY3_AskForPermission(D3N_3PTY_Operation_t Operation, unsigned HeldCallHandle, unsigned ActiveCallHandle)
{
    PLCI ActivePlci, HeldPlci;

    TRC(DL_TRC, ("D3N_PTY3_AskForPermission: Operation(%u) HeldCallHandle(%u) ActiveCallHandle(%u)\n", 
                                Operation, HeldCallHandle, ActiveCallHandle) );
    HeldPlci = D3N_FindPlciByCallHandle(HeldCallHandle);
    if (HeldPlci == NO_PLCI) {
        TRC(DL_ERR, ("D3N_PTY3_AskForPermission: kein PLCI für HeldCallHandle(%u) gefunden\n", HeldCallHandle) );
        return;
    }
    ActivePlci = D3N_FindPlciByCallHandle(ActiveCallHandle);
    if (ActivePlci == NO_PLCI) {
        TRC(DL_ERR, ("D3N_PTY3_AskForPermission: kein PLCI für ActiveCallHandle(%u) gefunden\n", ActiveCallHandle) );
        return;
    }
    switch (Operation) {
    case PTY3_OP_Begin:
        CAPI_DEnqueue32(PTY3_BEGIN_IND, HeldPlci, (ActivePlci+1), D3N_ChanId + ExtractControllerFromCallhandle(ActiveCallHandle));
        break;
    case PTY3_OP_End:
        CAPI_DEnqueue32(PTY3_END_IND, HeldPlci, (ActivePlci+1), D3N_ChanId + ExtractControllerFromCallhandle(ActiveCallHandle));
        break;
    default:
        break;
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
D3N_FacilityData_t *D3N_PTY3_FindFacilityDataByOperationAndCallHandles(D3N_ControllerData_t *ControllerData, D3N_3PTY_Operation_t Operation, unsigned HeldCallHandle, unsigned ActiveCallHandle)
{
    D3N_FacilityData_t *Fac;

    TRC(DL_TRC, ("D3N_PTY3_FindFacilityDataByOperationAndCallHandles: Controller(%u) Operation(%u) HeldCallHandle(%u) ActiveCallHandle(%u)\n", 
                                ControllerData->ControllerNumber, Operation, HeldCallHandle, ActiveCallHandle) );
    Fac = (D3N_FacilityData_t *)LI_Set(ControllerData->FacilityList, LI_FIRST);
    while (Fac != 0) {
        if ((Fac->SupplService == D3N_FAC_3PTY) && 
            (Fac->Operation == Operation) &&
            (Fac->params.pty3.HeldCallHandle == HeldCallHandle) &&
            (Fac->params.pty3.ActiveCallHandle == ActiveCallHandle))
        {
            TRC(DL_TRC, ("D3N_PTY3_FindFacilityDataByOperationAndCallHandles: FacilityData gefunden\n") );
            return Fac;
        }
        Fac = (D3N_FacilityData_t *)LI_Next(ControllerData->FacilityList);
    }
    TRC(DL_TRC, ("D3N_PTY3_FindFacilityDataByOperationAndCallHandles: FacilityData nicht gefunden\n") );
    return 0;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int D3N_PTY3_Permission_Resp(unsigned Controller, D3N_3PTY_Operation_t Operation, unsigned HeldCallHandle, unsigned ActiveCallHandle)
{
    D3N_FacilityData_t *FacilityData;

    TRC(DL_TRC, ("D3N_PTY3_Permission_Resp: Operation(%u) HeldCallHandle(%u) ActiveCallHandle(%u)\n", 
                                Operation, HeldCallHandle, ActiveCallHandle) );
    FacilityData = D3N_PTY3_FindFacilityDataByOperationAndCallHandles(&D3N_GlobalData.ControllerData[Controller], Operation, HeldCallHandle, ActiveCallHandle);
    if (FacilityData == 0) return 1;
    D3N_3PTY_SendReturnResult(FacilityData);
    FreeFacilityData(FacilityData);
    return 0;
}




#endif /* #if defined (PTY3_NT) */

