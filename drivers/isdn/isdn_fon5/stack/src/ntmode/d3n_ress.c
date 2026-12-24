
/*--- #include <memory.h> ---*/
#include "basetype.h"
#include "d3n_debug.h"
#include "d3n_const.h"
#include "d3n_ressource.h"
#include "d3n_interface.h"
#include "d3n_timer.h"
#include "d3n_bchannel.h"
#include "d3n_facility.h"
#include "lower.h"
#include "d2l.h"
#include "mem_sub.h"

#ifdef CONFIG_AVM_POWERMETER
#include <linux/avm_power.h>
#endif /*--- #ifdef CONFIG_AVM_POWERMETER ---*/


#if !defined(KILL_NT_MODE)

/*---------------------------------------------------------------------------*/
#define    TRC(a,b)         D_PRINTF(DEBUG_ID_D3, DEBUG_SUBID_D3N_RESSOURCE, a, b)

/*###########################################################################*\
###############################################################################
##################################          ###################################
##################################   Init   ###################################
##################################          ###################################
###############################################################################
\*###########################################################################*/

D3N_GlobalData_t D3N_GlobalData;

unsigned CleanupCall(D3N_CallData_t *Call);

/*---------------------------------------------------------------------------*\
 * Initialisierungen die nicht fehlschlagen können
\*---------------------------------------------------------------------------*/
void D3N_RessourceInit(void)
{
}
/*---------------------------------------------------------------------------*\
 * Initialisierungen mit Funktionen die Fehler liefern können
\*---------------------------------------------------------------------------*/
unsigned D3N_RessourceInit_phase2(void)
{   
    unsigned c, b;
    
    D3N_GlobalData.ControllerData = (D3N_ControllerData_t *)MEM_SubAlloc(NULL, sizeof(D3N_ControllerData_t) *
                                                                             D3N_GlobalData.NtControllerCount);
    if (D3N_GlobalData.ControllerData == NULL) return D3NERR_init_error;
    memset(D3N_GlobalData.ControllerData, 0, sizeof(D3N_ControllerData_t) * D3N_GlobalData.NtControllerCount);

    for (c = 0; c < D3N_GlobalData.NtControllerCount; c++) {
        /* Die interne Controllernummer, von Null beginnend */
        D3N_GlobalData.ControllerData[c].ControllerNumber = c;
		D3N_GlobalData.ControllerData[c].P2POption = 0;
		D3N_GlobalData.ControllerData[c].P2PTei = 0;
        for (b = 0; b < D3N_MAX_BCHAN; b++) {
            D3N_GlobalData.ControllerData[c].BChannelArray[b].BChan = b;
            D3N_GlobalData.ControllerData[c].BChannelArray[b].d2handle = INVALID_D2N_HANDLE;
        }
        D3N_GlobalData.ControllerData[c].CallsList = LI_CreateList();
        if (D3N_GlobalData.ControllerData[c].CallsList == 0) {
            TRC(DL_ERR, ("D3N_RessourceInit_phase2: LI_CreateList() fehlgeschlagen\n") );
            return D3NERR_init_error;
        }
    }
    return 0;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void D3N_RessourceExit(void)
{
    D3N_CallData_t *Call;
    unsigned u;

    TRC(DL_INFO, ("D3N_RessourceExit()\n") );
    for (u = 0; u < D3N_GlobalData.NtControllerCount; u++) {
        Call = (D3N_CallData_t *)LI_Set(D3N_GlobalData.ControllerData[u].CallsList, LI_FIRST);
        while (Call != 0) {
            CleanupCall(Call);
            MEM_SubFree(NULL, Call);
            LI_Remove(D3N_GlobalData.ControllerData[u].CallsList, LI_ACTUAL);
    
            Call = (D3N_CallData_t *)LI_Set(D3N_GlobalData.ControllerData[u].CallsList, LI_FIRST);
        }
        D3N_GlobalData.ControllerData[u].CallsList = 0;
    }
}

/*###########################################################################*\
###############################################################################
##############################                  ###############################
##############################  Call Reference  ###############################
##############################                  ###############################
###############################################################################
\*###########################################################################*/

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned D3N_NewCR()
{
    static unsigned CallReference = D3N_CALL_REFERENCE_FLAG + 1;
    
    if (CallReference > 0xFF)
        CallReference = D3N_CALL_REFERENCE_FLAG + 1;
    return CallReference++;
}
/*---------------------------------------------------------------------------*\
  Diese Funktion bekommt den CAPI Controller übergeben incl Offset. Bei ProfiVOIP 5-8
\*---------------------------------------------------------------------------*/
unsigned D3N_NewCallHandle_CAPI(unsigned CapiController)
{
    TRC(DL_TRC, ("D3N_NewCallHandle_CAPI: CapiController(%u) FirstNtController(%u) ControllerCount(%u)\n",
                    CapiController, D3N_GlobalData.FirstNtControllerOffset, D3N_GlobalData.NtControllerCount) );    
    assert(CapiController >= D3N_GlobalData.FirstNtControllerOffset);
    assert(CapiController < D3N_GlobalData.FirstNtControllerOffset + D3N_GlobalData.NtControllerCount);

    return D3N_NewCallHandle(CapiController - D3N_GlobalData.FirstNtControllerOffset);    
}
/*---------------------------------------------------------------------------*\
  Hier interne Controllernummer übergeben, von Null beginnend
\*---------------------------------------------------------------------------*/
unsigned D3N_NewCallHandle(unsigned Controller)
{
    static unsigned CallHandle = 1;
    
    TRC(DL_TRC, ("D3N_NewCallHandle: Controller(%u) ControllerCount(%u)\n",
                    Controller, D3N_GlobalData.NtControllerCount) );    

    assert(Controller < D3N_GlobalData.NtControllerCount);
    
    if (CallHandle == (1 << CALLHANDLE_CTRL_OFFS)) /* Überlauf */
        CallHandle = 1; 
        
    return CallHandle++ | (Controller << CALLHANDLE_CTRL_OFFS);
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
D3N_CallData_t *AllocCallData(void)
{
    D3N_CallData_t *Call;
    Call = (D3N_CallData_t *)MEM_SubAlloc(NULL, sizeof(D3N_CallData_t));
    if (Call == 0) return 0;
    memset(Call, 0, sizeof(D3N_CallData_t));
    Call->ChannelUsage = D3N_UseNoChannel;
    Call->d2handle = INVALID_D2N_HANDLE;
    return Call;
}
/*###########################################################################*\
###############################################################################
##################################          ###################################
##################################   Call   ###################################
##################################          ###################################
###############################################################################
\*###########################################################################*/

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
D3N_CallData_t *EstablishCall(unsigned CallHandle, unsigned CallReference, D2_HANDLE d2handle)
{
    D3N_CallData_t *Call;
    D3N_ControllerData_t *ControllerData = GetControllerDataFromCallhandle(CallHandle);
    unsigned wasEmpty = 0;

    TRC(DL_INFO, ("EstablishCall(0x%02X, 0x%x) CallHandle(%d)\n", CallReference, d2handle, CallHandle) );
    Call = AllocCallData();
    if (Call == 0) {
        TRC(DL_ERR, ("EstablishCall: AllocCallData() fehlgeschlagen\n") );
        return 0;
    }
    Call->IndividualCallsList = LI_CreateList();
    if (Call->IndividualCallsList == 0) {
        TRC(DL_ERR, ("EstablishCall: LI_CreateList() fehlgeschlagen\n") );
        MEM_SubFree(NULL, Call);
        return 0;
    }
    Call->CallHandle = CallHandle;
    Call->cr = CallReference;
    Call->d2handle = d2handle;
    Call->ControllerData = ControllerData;
    
    if (LI_IsEmpty(ControllerData->CallsList))
        wasEmpty = 1;
    
    if (LI_Add(ControllerData->CallsList, LI_END, Call) != 0) {
        MEM_SubFree(NULL, Call);
        TRC(DL_ERR, ("EstablishCall: LI_Add() fehlgeschlagen\n") );
        return 0;
    }
#ifdef CONFIG_AVM_POWERMETER            
    if (wasEmpty)
            PowerManagmentRessourceInfo(powerdevice_isdnnt, PM_ISDN_SET_E3STATUS(ControllerData->ControllerNumber + 1));
#endif/*--- #ifdef CONFIG_AVM_POWERMETER ---*/
    
    return Call;
}


static void CleanupCES(D3N_CallData_t *ICall);
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned CleanupCall(D3N_CallData_t *Call)
{
    D3N_CallData_t *ICall;

    TRC(DL_TRC, ("CleanupCall: Call(%p) cr(0x%02X)\n", Call, Call->cr) );
    if (Call->IndividualCallsList != 0) {
        ICall = LI_Set(Call->IndividualCallsList, LI_FIRST);
        while (ICall != 0) {
            CleanupCES(ICall);
            LI_Remove(Call->IndividualCallsList, LI_ACTUAL);
            ICall = LI_Set(Call->IndividualCallsList, LI_FIRST);
        }
        LI_DeleteList(Call->IndividualCallsList, 0);
    }                             
    D3N_TimerStop(Call, AnyTimer);
    if (Call->SavedSetupMsg != 0)
        MEM_SubFree(NULL, Call->SavedSetupMsg);
    D3N_FAC_CallRemoved(Call->CallHandle, Call->d2handle);
    memset(Call, 0, sizeof(D3N_CallData_t));
    //MEM_SubPrintUsed(NULL, __FILE__, __LINE__);
    return 0;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned ReleaseCall(D3N_CallData_t *CallToDelete)
{
    D3N_CallData_t *Call;
    D3N_ControllerData_t *ControllerData = &D3N_GlobalData.ControllerData[ExtractControllerFromCallhandle(CallToDelete->CallHandle)];

    TRC(DL_INFO, ("ReleaseCall(0x%02X, %3d)\n", CallToDelete->cr, CallToDelete->d2handle) );
    
#if defined(D2L_RELEASE_BY_D3N) 
    /* 
     * Aktiver Abbau von D2/D1 bei Abbau von D3-Verbindung, 
     * wenn keine weiteren Verbindungen bestehen 
     * */ 
    if ( (CallToDelete->d2handle & 0x00ffffffu) != BROADCAST_D2N_HANDLE ) 
        d2l_dl_release_req( CallToDelete->d2handle );
#endif

    Call = (D3N_CallData_t *)LI_Set(ControllerData->CallsList, LI_FIRST);
    while (Call != 0) {
        if (Call == CallToDelete) {
            CleanupCall(Call);
            MEM_SubFree(NULL, Call);
            LI_Remove(ControllerData->CallsList, LI_ACTUAL);
            TRC(DL_TRC, ("ReleaseCall: Call geloescht\n") ); 
#ifdef CONFIG_AVM_POWERMETER            
            if (LI_IsEmpty(ControllerData->CallsList))
                PowerManagmentRessourceInfo(powerdevice_isdnnt, PM_ISDN_RESET_E3STATUS(ControllerData->ControllerNumber + 1));
#endif/*--- #ifdef CONFIG_AVM_POWERMETER ---*/
            
            return 0;
        }
        Call = (D3N_CallData_t *)LI_Next(ControllerData->CallsList);
    }
    /* nix gefunden */
    TRC(DL_ERR, ("ReleaseCall: Eintrag nicht gefunden\n") );
    return 1;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
D3N_CallData_t *FindCallByCallHandle(unsigned CallHandle)
{
    D3N_CallData_t *Call;
    D3N_ControllerData_t *ControllerData = &D3N_GlobalData.ControllerData[ExtractControllerFromCallhandle(CallHandle)];

    TRC(DL_TRC, ("FindCallByCallHandle: CallHandle(0x%08x = c%u, h%u)\n", CallHandle, 
                                    ExtractControllerFromCallhandle(CallHandle), CallHandle & CALLHANDLE_MASK ) );
    Call = (D3N_CallData_t *)LI_Set(ControllerData->CallsList, LI_FIRST);
    while (Call != 0) {
        if (Call->CallHandle == CallHandle) {
            TRC(DL_TRC, ("FindCallByCallHandle: Call gefunden\n") );
            return Call;
        }
        Call = (D3N_CallData_t *)LI_Next(ControllerData->CallsList);
    }
    TRC(DL_TRC, ("FindCallByCallHandle: Call nicht gefunden\n") );
    return 0;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
D3N_CallData_t *FindCallByCallReferenceAndD2handle(unsigned CallReference, D2_HANDLE d2handle)
{
    D3N_CallData_t *Call, *ICall;
    D3N_ControllerData_t *ControllerData = &D3N_GlobalData.ControllerData[ExtractControllerFromD2handle(d2handle)];

    TRC(DL_TRC, ("FindCallByCallReferenceAndD2handle: CallReference(0x%02X) d2handle(%d)\n", CallReference, d2handle) );
    Call = (D3N_CallData_t *)LI_Set(ControllerData->CallsList, LI_FIRST);
    while (Call != 0) {
        if (Call->cr == CallReference) {
            TRC(DL_TRC, ("FindCallByCallReferenceAndD2handle: CallReference gefunden\n") );

            if (Call->d2handle == d2handle) {
                TRC(DL_TRC, ("FindCallByCallReferenceAndD2handle: d2handle gefunden (global)\n") );
                return Call;
            }
            if ( (Call->d2handle & 0x00ffffffu) == BROADCAST_D2N_HANDLE) {
                TRC(DL_TRC, ("FindCallByCallReferenceAndD2handle: d2handle matcht auf broadcasthandle\n") );
                return Call;
            }
            ICall = (D3N_CallData_t *)LI_Set(Call->IndividualCallsList, LI_FIRST);
            while (ICall != 0) {
                if (ICall->d2handle == d2handle) {
                    TRC(DL_TRC, ("FindCallByCallReferenceAndD2handle: d2handle gefunden (individual)\n") );
                    return Call;
                }
                ICall = (D3N_CallData_t *)LI_Next(Call->IndividualCallsList);
            }
        }
        Call = (D3N_CallData_t *)LI_Next(ControllerData->CallsList);
    }
    TRC(DL_TRC, ("FindCallByCallReferenceAndD2handle: Call nicht gefunden\n") );
    return 0;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned HasHeldCall(D2_HANDLE d2handle)
{
    D3N_CallData_t *Call;
    D3N_ControllerData_t *ControllerData = &D3N_GlobalData.ControllerData[ExtractControllerFromD2handle(d2handle)];

    TRC(DL_TRC, ("HasHeldCall: d2handle(%u)\n", d2handle) );
    Call = (D3N_CallData_t *)LI_Set(ControllerData->CallsList, LI_FIRST);
    while (Call != 0) {
        if ((Call->d2handle == d2handle) && (Call->auxstate == ASN_call_held)) {
            TRC(DL_TRC, ("HasHeldCall: gehaltenen Call gefunden\n") );
            return 1;
        }
        Call = (D3N_CallData_t *)LI_Next(ControllerData->CallsList);
    }
    TRC(DL_TRC, ("HasHeldCall: keinen gehaltenen Call gefunden\n") );
    return 0;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
D3N_CallData_t *FindActiveCall(D2_HANDLE d2handle)
{
    D3N_CallData_t *Call;
    D3N_CallData_t *ActiveCall = 0;
    D3N_ControllerData_t *ControllerData = &D3N_GlobalData.ControllerData[ExtractControllerFromD2handle(d2handle)];

    TRC(DL_TRC, ("FindActiveCall: d2handle(%u)\n", d2handle) );
    Call = (D3N_CallData_t *)LI_Set(ControllerData->CallsList, LI_FIRST);
    while (Call != 0) {
        if ((Call->d2handle == d2handle) && (Call->auxstate == ASN_idle)) {
            if (ActiveCall == 0) {
                ActiveCall = Call;
            }
            else {
                TRC(DL_TRC, ("FindActiveCall: mehr als einen aktiven Call gefunden, nicht eindeutig\n") );
                return 0;
            }
        }
        Call = (D3N_CallData_t *)LI_Next(ControllerData->CallsList);
    }
#if !defined(NDEBUG)
    if (ActiveCall != 0) {
        TRC(DL_TRC, ("FindActiveCall: aktiven Ruf gefunden\n") );
    }
    else {
        TRC(DL_TRC, ("FindActiveCall: keinen aktiven Ruf gefunden\n") );
    }
#endif /* #if !defined(NDEBUG) */
    return ActiveCall;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned HasIndividualCall(D3N_CallData_t *Call)
{                                     
    TRC(DL_TRC, ("HasIndividualCall: Call(%u)(0x%02X)\n", Call->CallHandle, Call->cr) );
    if (LI_Set(Call->IndividualCallsList, LI_FIRST) != 0) {
        TRC(DL_TRC, ("HasIndividualCall: mindestens ein Individual Call vorhanden\n") );
        return 1;
    }
    TRC(DL_TRC, ("HasIndividualCall: keinen Individual Call gefunden\n") );
    return 0;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned CallBumpingCheck(unsigned Controller)
{
    D3N_CallData_t *Call;

    TRC(DL_TRC, ("CallBumpingCheck\n") );
    Call = (D3N_CallData_t *)LI_Set(D3N_GlobalData.ControllerData[Controller].CallsList, LI_FIRST);
    while (Call != 0) {
        if ( ((Call->state == CSN_06_call_present) || 
              (Call->state == CSN_07_call_received) ||
              (Call->state == CSN_09_incoming_call_proceeding)) &&
              (Call->ChannelUsage == D3N_UseNoChannel)) 
        {
            TRC(DL_TRC, ("CallBumpingCheck: Ruf wird abgelehnt\n") );
            return 1;
        }
        Call = (D3N_CallData_t *)LI_Next(D3N_GlobalData.ControllerData[Controller].CallsList);
    }
    TRC(DL_TRC, ("CallBumpingCheck: Ruf kann angenommen werden\n") );
    return 0;
}

/*###########################################################################*\
###############################################################################
##################################          ###################################
##################################   CES    ###################################
##################################          ###################################
###############################################################################
\*###########################################################################*/
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
D3N_CallData_t *CreateCES(D3N_CallData_t *Call, D2_HANDLE d2handle)
{
    D3N_CallData_t *ICall;

    TRC(DL_INFO, ("CreateCES(0x%02X, %3d)\n", Call->cr, d2handle) );
    ICall = AllocCallData();
    if (ICall == 0) {
        TRC(DL_ERR, ("CreateCES: AllocCallData() fehlgeschlagen\n") );
        return 0;
    }

    ICall->cr = Call->cr;
    ICall->d2handle = d2handle;
    ICall->GlobalCall = Call;
    ICall->ControllerData = Call->ControllerData;

    if (LI_Add(Call->IndividualCallsList, LI_END, ICall) != 0) {
        MEM_SubFree(NULL, ICall);
        TRC(DL_ERR, ("CreateCES: LI_Add() fehlgeschlagen\n") );
        return 0;
    }
    return ICall;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void CleanupCES(D3N_CallData_t *ICall)
{
    TRC(DL_TRC, ("CleanupCES(0x%02X, %3d)\n", ICall->GlobalCall->cr, ICall->d2handle) );
    assert(ICall->SavedSetupMsg == 0);
    assert(ICall->IndividualCallsList == 0);
    assert(ICall->GlobalCall != 0);
    if (ICall->IndividualCallsList != 0) {
        TRC(DL_ERR, ("CleanupCES: Fehler, IndividualCallsList ist nicht NULL, wahrscheinlich GlobalCall übergeben !\n") );
        return;
    }
    D3N_TimerStop(ICall, AnyTimer);
    D3N_FAC_CallRemoved(ICall->GlobalCall->CallHandle, ICall->d2handle);
    memset(ICall, 0, sizeof(D3N_CallData_t));
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned DeleteCES(D3N_CallData_t *ICall)
{
    void *p;
    D3N_CallData_t *Call = ICall->GlobalCall;

    TRC(DL_INFO, ("DeleteCES(0x%02X, %3d)\n", Call->cr, ICall->d2handle) );
    p = LI_Set(Call->IndividualCallsList, LI_FIRST);
    while (p != 0) {
        if (p == ICall) {
            CleanupCES(p);
            MEM_SubFree(NULL, p);
            LI_Remove(Call->IndividualCallsList, LI_ACTUAL);
            TRC(DL_TRC, ("DeleteCES: CES geloescht\n") );
            return 0;
        }
        p = LI_Next(Call->IndividualCallsList);
    }
    /* nix gefunden */
    TRC(DL_ERR, ("DeleteCES: Eintrag nicht gefunden\n") );
    return 1;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void PreselectCES(D3N_CallData_t *ICall)
{
    TRC(DL_INFO, ("PreselectCES(0x%02X, %3d)\n", ICall->GlobalCall->cr, ICall->d2handle) );
    ICall->GlobalCall->PreselectedCES = ICall;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned SelectCES(D3N_CallData_t *Call)
{
    assert(Call->PreselectedCES != 0);
    TRC(DL_INFO, ("SelectCES(0x%02X, %3d)\n", Call->cr, Call->PreselectedCES->d2handle) );
    Call->d2handle = Call->PreselectedCES->d2handle; /* hmm, das war schon alles ?!?! */
    D3N_BChannelSetD2handle(Call->BChanData, Call->d2handle);
    /* eine eventuell vorhandene Reservierung wird überflüssig wenn dem Gerät ein Kanal fest zugewiesen wurde */
    if (Call->ChannelUsage == D3N_UseBChannel)
        /* nur wenn in dem zugewiesenen Call ein BChannel drin ist wird die Reservierung aufgehoben */
        RemoveReservation(Call->ControllerData, Call->d2handle);
    return 0;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
D3N_CallData_t *FindICallByD2handle(D3N_CallData_t *Call, D2_HANDLE d2handle)
{
    D3N_CallData_t *ICall;

    TRC(DL_TRC, ("FindICallByD2handle(0x%02X, %3d)\n", Call->cr, d2handle) );
    ICall = (D3N_CallData_t *)LI_Set(Call->IndividualCallsList, LI_FIRST);
    while (ICall != 0) {
        if (ICall->d2handle == d2handle) {
            TRC(DL_TRC, ("FindICallByD2handle: ICall gefunden\n") );
            return ICall;
        }
        ICall = (D3N_CallData_t *)LI_Next(Call->IndividualCallsList);
    }
    if ((Call->d2handle & 0x00ffffffu) == BROADCAST_D2N_HANDLE) {
        TRC(DL_TRC, ("FindICallByD2handle: match mit Broadcasthandle\n") );
        return ICall;
    }
    TRC(DL_TRC, ("FindICallByD2handle: ICall nicht gefunden\n") );
    return 0;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
extern int is_d2_in_use( D2_HANDLE d2handle )
{
    D3N_CallData_t *Call, *ICall;
    D3N_FacilityData_t *Facility;
    D3N_ControllerData_t *ControllerData = &D3N_GlobalData.ControllerData[ExtractControllerFromD2handle(d2handle)];

    TRC(DL_TRC, ("is_d2_in_use: d2handle(%d)\n", d2handle) );
    Call = (D3N_CallData_t *)LI_Set(ControllerData->CallsList, LI_FIRST);
    while (Call != 0) {
        if (Call->d2handle == d2handle) {
            TRC(DL_TRC, ("is_d2_in_use: d2handle gefunden (global)\n") );
            return 1;
        }
        if ((Call->d2handle & 0x00ffffffu) == BROADCAST_D2N_HANDLE) {
            /* Hier wird noch auf Antworten von Endgeräten gewartet und es darf nicht die Ebene 2 abgebaut werden */
            TRC(DL_TRC, ("is_d2_in_use: broadcast gefunden\n") );
            return 1;
        }
        ICall = (D3N_CallData_t *)LI_Set(Call->IndividualCallsList, LI_FIRST);
        while (ICall != 0) {
            if (ICall->d2handle == d2handle) {
                TRC(DL_TRC, ("is_d2_in_use: d2handle gefunden (individual)\n") );
                return 1;
            }
            ICall = (D3N_CallData_t *)LI_Next(Call->IndividualCallsList);
        }
        Call = (D3N_CallData_t *)LI_Next(ControllerData->CallsList);
    }
#if defined(SUPPL_SERVICES_NT)
    Facility = (D3N_FacilityData_t *)LI_Set(ControllerData->FacilityList, LI_FIRST);
    while (Facility != 0) {
        if (Facility->d2handle == d2handle) {
            TRC(DL_TRC, ("is_d2_in_use: d2handle gefunden (Facility)\n") );
            return 1;
        }
        Facility = (D3N_FacilityData_t *)LI_Next(ControllerData->FacilityList);
    }
#endif    
    TRC(DL_TRC, ("is_d2_in_use: d2handle nicht gefunden\n") );
    return 0;
}

#endif /* #if !defined(KILL_NT_MODE) */
