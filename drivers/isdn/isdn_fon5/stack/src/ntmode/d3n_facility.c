/*--------------------------------------------------------------------------*\
    Modul : fac_new.c  created at  Wed 21-Jan-2004 13:58:13 by klinde
    $Id: d3n_facility.c 1.13 2006/10/16 17:09:43Z strevisany Exp $
    $Log: d3n_facility.c $
    Revision 1.13  2006/10/16 17:09:43Z  strevisany
    Revision 1.12  2006/05/30 10:12:37Z  strevisany
    - Sourceabgleich
    Revision 1.11  2006/04/19 06:33:24Z  strevisany
    Revision 1.10  2006/02/16 18:00:36Z  strevisany
    - CF fuer NT-Mode geht
    Revision 1.9  2006/01/26 14:46:09Z  strevisany
    Revision 1.8  2006/01/16 13:21:41Z  strevisany
    Revision 1.7  2005/11/01 14:37:14Z  strevisany
    - MWI-Typen richtig
    Revision 1.6  2005/08/25 08:43:26Z  strevisany
    - Troja jetzt auch mit Nachfrage
    Revision 1.5  2005/08/09 13:58:25Z  strevisany
    Revision 1.4  2005/08/05 15:08:52Z  strevisany
    Revision 1.3  2005/08/03 08:26:13Z  strevisany
    Revision 1.2  2005/07/04 09:44:59Z  strevisany
    Revision 1.1  2005/05/13 15:13:02Z  strevisany
    Initial revision
\*--------------------------------------------------------------------------*/
#include "debug.h"
/*--- #include <memory.h> ---*/
#include "d3n_const.h"
#include "d3n_ressource.h"
#include "d3_etsi.h"
#include "d3n_scan.h"
#include "d3n_interface.h"
#include "asn1.h"
#include "address.h"
#include "d3n_facility.h"
#include "d3n_liste.h"
#include "d3n_timer.h"
#include "d3n_handler.h"
#include "d3n_send.h"

#include "basetype.h"
#include "mem_sub.h"

#if defined(SUPPL_SERVICES_NT)
#if defined(MWI_NT)
#include "d3n_fac_mwi.h"
#endif
#if defined(PTY3_NT)
#include "d3n_fac_3pty.h"
#endif
#if defined(AOC_NT)
#include "d3n_fac_aoc.h"
#endif
#if defined(ECT_NT)
#include "d3n_fac_ect.h"
#endif
#if defined(MCID_NT)
#include "d3n_fac_mcid.h"
#endif
#if defined(CF_NT)
#include "d3n_fac_cf.h"
#endif
#if defined(CCBS_NT)
#include "d3n_fac_ccbs.h"
#endif
#if defined(CCNR_NT)
#include "d3n_fac_ccnr.h"
#endif


/*--------------------------------------------------------------------------*/
#define    TRC(a,b)         D_PRINTF(DEBUG_ID_D3, DEBUG_SUBID_D3N_FACILITY, a, b)

/*--------------------------------------------------------------------------*/
/* ObjectIdentifierList entspricht in der Reihenfolge D3N_SupplServices_t */
BYTE *ObjectIdentifierList[D3N_FAC_NumSupplServices] = 
        {
            (BYTE *)"\x00",                     /* AOC */
            (BYTE *)"\x00",                     /* 3PTY */
            (BYTE *)"\x05\x04\x00\x82\x67\x01", /* CCBS */
            (BYTE *)"\x05\x04\x00\x88\x29\x01", /* CCNR */
            (BYTE *)"\x00",                     /* CF */
            (BYTE *)"\x05\x04\x00\x82\x71\x01", /* ECT */
            (BYTE *)"\x00",                     /* MCID */
            (BYTE *)"\x05\x04\x00\x85\x69\x01", /* MWI */
            (BYTE *)"\x03\x2B\x0C\x09",         /* CNIP */
            (BYTE *)"\x00",                     /* none */
//            (BYTE *)"\x00",                     /* Explicit Channel Reservation */
        };

/*--------------------------------------------------------------------------*/
/* LocalIdentifierList entspricht in der Reihenfolge D3N_SupplServices_t */
BYTE *LocalIdentifierList[D3N_FAC_NumSupplServices] = 
        {   /* die abschließende Null der Strings wird als Endekennung verwendet */
            (BYTE *)"\x21\x22\x23\x24\x1E\x1F\x20", /* AOC 33,34,35,36,30,31,32 */
            (BYTE *)"\x04\x05",                 /* 3PTY 4,5 */
            (BYTE *)"",                         /* CCBS */
            (BYTE *)"",                         /* CCNR */
            (BYTE *)"\x07\x08\x09\x0A\x0B\x0C\x0D\x0E\x0F\x11\x12\x13", /* CF 7,8,9,10,11,12,13,14,15,17,18,19 */
            (BYTE *)"\x06",                     /* ECT 6 */
            (BYTE *)"\x03",                     /* MCID 3 */
            (BYTE *)"",                         /* MWI */
            (BYTE *)"",                         /* CNIP */
            (BYTE *)"",                         /* none */
//            (BYTE *)"\x14\x15\x16",             /* Explicit Channel Reservation 20,21,22 */
        };

/*###########################################################################*\
###############################################################################
##################################          ###################################
##################################   Init   ###################################
##################################          ###################################
###############################################################################
\*###########################################################################*/
unsigned D3N_FacilityInit_phase2(void);
static void CleanupFacilityData(D3N_FacilityData_t *Fac);

/*---------------------------------------------------------------------------*\
 * Initialisierungen die nicht fehlschlagen können
\*---------------------------------------------------------------------------*/
void D3N_FacilityInit(void)
{
}
/*---------------------------------------------------------------------------*\
 * Initialisierungen mit Funktionen die Fehler liefern können
\*---------------------------------------------------------------------------*/
unsigned D3N_FacilityInit_phase2(void)
{
    unsigned c;
    
    for (c = 0; c < D3N_GlobalData.NtControllerCount; c++) {
        D3N_GlobalData.ControllerData[c].FacilityList = LI_CreateList();
        if (D3N_GlobalData.ControllerData[c].FacilityList == 0) {
            TRC(DL_ERR, ("D3N_FacilityInit_phase2: LI_CreateList() fehlgeschlagen\n") );
            return D3NERR_init_error;
        }
    }
    return 0;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void D3N_FacilityExit(void)
{
    unsigned c;
    D3N_FacilityData_t *Fac;
    
    TRC(DL_INFO, ("D3N_FacilityExit()\n") );
    for (c = 0; c < D3N_GlobalData.NtControllerCount; c++) {

        Fac = (D3N_FacilityData_t *)LI_Set(D3N_GlobalData.ControllerData[c].FacilityList, LI_FIRST);
        while (Fac != 0) {
            CleanupFacilityData(Fac);
            MEM_SubFree(NULL, Fac);
            LI_Remove(D3N_GlobalData.ControllerData[c].FacilityList, LI_ACTUAL);
    
            Fac = (D3N_FacilityData_t *)LI_Set(D3N_GlobalData.ControllerData[c].FacilityList, LI_FIRST);
        }
        D3N_GlobalData.ControllerData[c].FacilityList = 0;
    }
}
/*###########################################################################*\
###############################################################################
##############################                  ###############################
##############################       Alloc      ###############################
##############################                  ###############################
###############################################################################
\*###########################################################################*/
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void CleanupFacilityData(D3N_FacilityData_t *Fac)
{
    assert(Fac != 0);
    TRC(DL_TRC, ("CleanupFacilityData: InvokeID(%d)\n", Fac->InvokeID) );
    if (D3N_IsTimerRunning_Ex(&Fac->TimerData))
        D3N_TimerStop_Ex(&Fac->TimerData);
    memset(Fac, 0, sizeof(D3N_FacilityData_t));
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
D3N_FacilityData_t *AllocFacilityData(D3N_ControllerData_t *cd, int InvokeID)
{
    D3N_FacilityData_t *Fac;
    Fac = (D3N_FacilityData_t *)MEM_SubAlloc(NULL, sizeof(D3N_FacilityData_t));
    if (Fac == 0) return 0;
    memset(Fac, 0, sizeof(D3N_FacilityData_t));
    Fac->ControllerData = cd;
    Fac->InvokeID = InvokeID;
    Fac->d2handle = INVALID_D2N_HANDLE;
    Fac->CallReference = D3N_DUMMY_CALL_REFERENCE;
    if (LI_Add(cd->FacilityList, LI_END, Fac) != 0) {
        MEM_SubFree(NULL, Fac);
        TRC(DL_ERR, ("AllocFacilityData: LI_Add() fehlgeschlagen\n") );
        return 0;
    }
    return Fac;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned FreeFacilityData(D3N_FacilityData_t *Fac)
{
    void *p;
    D3N_ControllerData_t *cd;

    TRC(DL_TRC, ("FreeFacilityData: InvokeID(%d)\n", Fac->InvokeID) );
    cd = Fac->ControllerData;
    p = LI_Set(cd->FacilityList, LI_FIRST);
    while (p != 0) {
        if (p == Fac) {
            CleanupFacilityData(p);
            MEM_SubFree(NULL, p); /* Daten freigeben */
            LI_Remove(cd->FacilityList, LI_ACTUAL); /* Listenknoten freigeben */
            TRC(DL_TRC, ("FreeFacilityData: FacilityDaten geloescht\n") );
            //MEM_SubPrintUsed(NULL, __FILE__, __LINE__);
            return 0;
        }
        p = LI_Next(cd->FacilityList);
    }
    /* nix gefunden */
    TRC(DL_ERR, ("FreeFacilityData: Eintrag nicht in der Liste gefunden\n") );
    //MEM_SubPrintUsed(NULL, __FILE__, __LINE__);
    return 1;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
D3N_FacilityData_t *D3N_FindFacilityDataByInvokeIDAndD2Handle(int InvokeID, D2_HANDLE d2handle)
{
    D3N_FacilityData_t *Fac;
    D3N_ControllerData_t *cd;

    TRC(DL_TRC, ("D3N_FindFacilityDataByInvokeIDAndD2Handle: InvokeID(%d) D2Handle(%u)\n", InvokeID, d2handle) );
    cd = GetControllerDataFromD2handle(d2handle);
    Fac = (D3N_FacilityData_t *)LI_Set(cd->FacilityList, LI_FIRST);
    while (Fac != 0) {
        if ((Fac->InvokeID == InvokeID) && ((Fac->d2handle == d2handle))) {
            TRC(DL_TRC, ("D3N_FindFacilityDataByInvokeIDAndD2Handle: InvokeID & D2Handle gefunden\n") );
            return Fac;
        }
        Fac = (D3N_FacilityData_t *)LI_Next(cd->FacilityList);
    }
    TRC(DL_TRC, ("D3N_FindFacilityDataByInvokeIDAndD2Handle: InvokeID nicht gefunden\n") );
    return 0;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
D3N_FacilityData_t *D3N_FindFacilityDataByOperationAndCallHandle(D3N_SupplServices_t SupplService, 
                                                        D3N_ECT_Operation_t Operation, unsigned CallHandle)
{
    D3N_FacilityData_t *Fac;
    D3N_ControllerData_t *cd;

    TRC(DL_TRC, ("D3N_FindFacilityDataByOperationAndCallHandle: Operation(%u) CallHandle(%u)\n", 
                                Operation, CallHandle) );
    cd = GetControllerDataFromCallhandle(CallHandle);
    Fac = (D3N_FacilityData_t *)LI_Set(cd->FacilityList, LI_FIRST);
    while (Fac != 0) {
        if ((Fac->SupplService == SupplService) && 
            (Fac->Operation == Operation) &&
            (Fac->CallHandle == CallHandle))
        {
            TRC(DL_TRC, ("D3N_FindFacilityDataByOperationAndCallHandle: FacilityData gefunden\n") );
            return Fac;
        }
        Fac = (D3N_FacilityData_t *)LI_Next(cd->FacilityList);
    }
    TRC(DL_TRC, ("D3N_FindFacilityDataByOperationAndCallHandle: FacilityData nicht gefunden\n") );
    return 0;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
D3N_FacilityData_t *FindFacilityDataByCallHandleAndD2handle(unsigned CallHandle, D2_HANDLE d2handle)
{
    D3N_FacilityData_t *Fac;
    D3N_ControllerData_t *cd;

    //TRC(DL_TRC, ("FindFacilityDataByCallHandleAndD2handle: CallHandle(%d) d2handle(%d)\n", CallHandle, d2handle) );
    cd = GetControllerDataFromD2handle(d2handle);
    Fac = (D3N_FacilityData_t *)LI_Set(cd->FacilityList, LI_FIRST);
    while (Fac != 0) {
        if ((Fac->CallHandle == CallHandle) && (Fac->d2handle == d2handle)) {
            TRC(DL_TRC, ("FindFacilityDataByCallHandleAndD2handle: FacilityDaten gefunden\n") );
            return Fac;
        }
        Fac = (D3N_FacilityData_t *)LI_Next(cd->FacilityList);
    }
    TRC(DL_TRC, ("FindFacilityDataByCallHandleAndD2handle: keine FacilityDaten gefunden\n") );
    return 0;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
D3N_FacilityData_t *FindFacilityDataByD2handle(D2_HANDLE d2handle)
{
    D3N_FacilityData_t *Fac;
    D3N_ControllerData_t *cd;

    //TRC(DL_TRC, ("FindFacilityDataByD2handle: d2handle(%d)\n", d2handle) );
    cd = GetControllerDataFromD2handle(d2handle);
    Fac = (D3N_FacilityData_t *)LI_Set(cd->FacilityList, LI_FIRST);
    while (Fac != 0) {
        if (Fac->d2handle == d2handle) {
            TRC(DL_TRC, ("FindFacilityDataByD2handle: FacilityDaten gefunden\n") );
            return Fac;
        }
        Fac = (D3N_FacilityData_t *)LI_Next(cd->FacilityList);
    }
    TRC(DL_TRC, ("FindFacilityDataByD2handle: keine FacilityDaten gefunden\n") );
    return 0;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned IsValidFacilityData(D3N_ControllerData_t *cd, D3N_FacilityData_t *FacilityData)
{                                      
    D3N_FacilityData_t *Fac;
    
    TRC(DL_TRC, ("IsValidFacilityData: Controller(%d)\n", cd->ControllerNumber) );
    Fac = (D3N_FacilityData_t *)LI_Set(cd->FacilityList, LI_FIRST);
    while (Fac != 0) {
        if (Fac == FacilityData) {
            TRC(DL_TRC, ("IsValidFacilityData: gültiger Pointer\n") );
            return 1;
        }
        Fac = (D3N_FacilityData_t *)LI_Next(cd->FacilityList);
    }
    TRC(DL_TRC, ("IsValidFacilityData: ungültiger Pointer !\n") );
    return 0;
}
/*---------------------------------------------------------------------------*\
  Wird aufgerufen wenn ein Call freigegeben wird um eventuelle Facilitydaten wegzuräumen
\*---------------------------------------------------------------------------*/
void D3N_FAC_CallRemoved(unsigned CallHandle, D2_HANDLE d2handle)
{
    D3N_FacilityData_t *Fac;

    TRC(DL_TRC, ("D3N_FAC_CallRemoved: CallHandle(%d) d2handle(%d)\n", CallHandle, d2handle) );
    while ((Fac = FindFacilityDataByCallHandleAndD2handle(CallHandle, d2handle)) != 0) {
        TRC(DL_TRC, ("D3N_FAC_CallRemoved: Facilitydaten weggeräumt(%d)\n", Fac->InvokeID) );
        FreeFacilityData(Fac);
    }
}
/*---------------------------------------------------------------------------*\
  Wird aufgerufen wenn ein d2handle freigegeben wird um eventuelle Facilitydaten wegzuräumen
\*---------------------------------------------------------------------------*/
void D3N_FAC_D2handleRemoved(D2_HANDLE d2handle)
{
    D3N_FacilityData_t *Fac;

    TRC(DL_TRC, ("D3N_FAC_D2handleRemoved: d2handle(%d)\n", d2handle) );
    while ((Fac = FindFacilityDataByD2handle(d2handle)) != 0) {
        TRC(DL_TRC, ("D3N_FAC_D2handleRemoved: Facilitydaten weggeräumt(%d)\n", Fac->InvokeID) );
        FreeFacilityData(Fac);
    }
}
/*---------------------------------------------------------------------------*\
  Wird aufgerufen bei RESTART
\*---------------------------------------------------------------------------*/
void D3N_FAC_CleanupInterface(D3N_ControllerData_t *cd)
{
    D3N_FacilityData_t *Fac;

    TRC(DL_TRC, ("D3N_FAC_CleanupInterface: Controller(%d)\n", cd->ControllerNumber) );

    Fac = (D3N_FacilityData_t *)LI_Set(cd->FacilityList, LI_FIRST);
    while (Fac != 0) {
        TRC(DL_TRC, ("D3N_FAC_CleanupInterface: Facilitydaten weggeräumt, InvokeID(%d)\n", Fac->InvokeID) );
        FreeFacilityData(Fac);

        Fac = (D3N_FacilityData_t *)LI_Set(cd->FacilityList, LI_FIRST);
    }
    return;
}
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
D3_SupplServiceSETUP_INFO *D3N_FAC_AllocSupplServiceSetupInfo(D3_SupplServiceTyp SupplServiceTyp)
{
    D3_SupplServiceSETUP_INFO *SupplServSetupInfo;
    
    SupplServSetupInfo = (D3_SupplServiceSETUP_INFO *)MEM_SubAlloc( NULL, sizeof(D3_SupplServiceSETUP_INFO) );
    if (!SupplServSetupInfo) return 0;
    memset(SupplServSetupInfo, 0, sizeof(D3_SupplServiceSETUP_INFO));
    SupplServSetupInfo->SupplServiceTyp = SupplServiceTyp;
    //SupplServSetupInfo->SupplServiceInfo.CCBSInfo.ApplId = D3_FacApplId;
    return SupplServSetupInfo;
}       
        

/*###########################################################################*\
###############################################################################
##############################                  ###############################
##############################      Handler     ###############################
##############################                  ###############################
###############################################################################
\*###########################################################################*/
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
D3N_Error InvokeDummy(D3N_ControllerData_t *ControllerData __attribute__((unused)), D3N_MSGDATA *d3msgdata __attribute__((unused)), D3N_CallData_t *Call, D3N_FacilityData_t *FacilityData, BYTE *Argument __attribute__((unused)), BYTE *Ende __attribute__((unused))) {
    TRC(DL_ERR, ("SupplService hat keinen InvokeHandler\n") );
    Send_FAC_REJECT(FacilityData->d2handle, Call, FacilityData->InvokeID, 1,
                                        D3N_FAC_InvokeProblem, D3N_FAC_unrecognizedOperation);
    return D3NERR_facility_error;
}
D3N_Error InvokeDummy1(D3N_ControllerData_t *ControllerData __attribute__((unused)), D3N_MSGDATA *d3msgdata __attribute__((unused)), D3N_CallData_t *Call __attribute__((unused)), D3N_FacilityData_t *FacilityData __attribute__((unused)), BYTE *Argument __attribute__((unused)), BYTE *Ende __attribute__((unused))) {
    TRC(DL_ERR, ("SupplService hat keinen InvokeHandler\n") );
    return D3NERR_facility_error;
}
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
D3N_Error ReturnResultDummy(D3N_ControllerData_t *ControllerData __attribute__((unused)), D3N_MSGDATA *d3msgdata __attribute__((unused)), D3N_CallData_t *Call, D3N_FacilityData_t *FacilityData, BYTE *Result __attribute__((unused)),   BYTE *Ende __attribute__((unused))) {
    TRC(DL_ERR, ("SupplService hat keinen ReturnResultHandler\n") );
    Send_FAC_REJECT(FacilityData->d2handle, Call, FacilityData->InvokeID, 1,
                                        D3N_FAC_ReturnResultProblem, D3N_FAC_resultResponseUnexpected);
    return D3NERR_facility_error;
}
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void ReturnErrorDummy(D3N_ControllerData_t *ControllerData __attribute__((unused)), D3N_MSGDATA *d3msgdata __attribute__((unused)), D3N_CallData_t *Call, D3N_FacilityData_t *FacilityData, BYTE *Error __attribute__((unused)),  BYTE *Ende __attribute__((unused))) {
    TRC(DL_ERR, ("SupplService hat keinen ReturnErrorHandler\n") );
    Send_FAC_REJECT(FacilityData->d2handle, Call, FacilityData->InvokeID, 1,
                                        D3N_FAC_ReturnErrorProblem, D3N_FAC_errorResponseUnexpected);
    FreeFacilityData(FacilityData);
}
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void RejectDummy(D3N_ControllerData_t *ControllerData __attribute__((unused)), D3N_MSGDATA *d3msgdata __attribute__((unused)), D3N_CallData_t *Call __attribute__((unused)), D3N_FacilityData_t *FacilityData, unsigned ProblemType __attribute__((unused)), unsigned ProblemValue __attribute__((unused))) {
    TRC(DL_ERR, ("SupplService hat keinen RejectHandler\n") );
    FreeFacilityData(FacilityData);
}
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void TimerDummy(D3N_FacilityData_t *FacilityData) {
    TRC(DL_ERR, ("SupplService hat keinen TimerHandler\n") );
    FreeFacilityData(FacilityData);
}

/*--------------------------------------------------------------------------*/
InvokeCallback InvokeCallbackList[D3N_FAC_NumSupplServices] =
        {
            &InvokeDummy, /* AOC */
#       if defined(PTY3_NT)
            &D3N_3PTY_HandleInvoke, /* 3PTY */
#       else
            &InvokeDummy, /* 3PTY */
#       endif
#       if defined(CCBS_NT)
            &D3N_CCBS_HandleInvoke,
#       else
            &InvokeDummy1/*&InvokeDummy*/, /* CCBS */
#       endif
#       if defined(CCNR_NT)
            &InvokeDummy,
#       else
            &InvokeDummy1/*&InvokeDummy*/, /* CCNR */
#       endif
#       if defined(CF_NT)
            &D3N_CF_HandleInvoke,
#       else
            &InvokeDummy, /* CF */
#       endif
#       if defined(ECT_NT)
            &D3N_ECT_HandleInvoke,
#       else
            &InvokeDummy, /* ECT */
#       endif
#       if defined(MCID_NT)
            &D3N_MCID_HandleInvoke,
#       else
            &InvokeDummy, /* MCID */
#       endif
#       if defined(MWI_NT)
            &InvokeDummy,
#       else
            &InvokeDummy, /* MWI */
#       endif
            &InvokeDummy, /* CNIP */
            &InvokeDummy, /* none */
        };

/*--------------------------------------------------------------------------*/
ReturnResultCallback ReturnResultCallbackList[D3N_FAC_NumSupplServices] =
        {
            &ReturnResultDummy, /* AOC */
            &ReturnResultDummy, /* 3PTY */
#       if defined(CCBS_NT)
            &D3N_CCBS_HandleReturnResult,
#       else
            &ReturnResultDummy, /* CCBS */
#       endif
#       if defined(CCNR_NT)
            &ReturnResultDummy,
#       else
            &ReturnResultDummy, /* CCNR */
#       endif
            &ReturnResultDummy, /* CF */
            &ReturnResultDummy, /* ECT */
            &ReturnResultDummy, /* MCID */
#       if defined(MWI_NT)
            &ReturnResultDummy,
#       else
            &ReturnResultDummy, /* MWI */
#       endif
            &ReturnResultDummy, /* CNIP */
            &ReturnResultDummy, /* none */
        };

/*--------------------------------------------------------------------------*/
ReturnErrorCallback ReturnErrorCallbackList[D3N_FAC_NumSupplServices] =
        {
            &ReturnErrorDummy, /* AOC */
            &ReturnErrorDummy, /* 3PTY */
#       if defined(CCBS_NT)
            &ReturnErrorDummy,
#       else
            &ReturnErrorDummy, /* CCBS */
#       endif
#       if defined(CCNR_NT)
            &ReturnErrorDummy,
#       else
            &ReturnErrorDummy, /* CCNR */
#       endif
            &ReturnErrorDummy, /* CF */
#       if defined(ECT_NT)
            &ReturnErrorDummy,
#       else
            &ReturnErrorDummy, /* ECT */
#       endif
            &ReturnErrorDummy, /* MCID */
#       if defined(MWI_NT)
            &ReturnErrorDummy,
#       else
            &ReturnErrorDummy, /* MWI */
#       endif
            &ReturnErrorDummy, /* CNIP */
            &ReturnErrorDummy, /* none */
        };

/*--------------------------------------------------------------------------*/
RejectCallback RejectCallbackList[D3N_FAC_NumSupplServices] =
        {
            &RejectDummy, /* AOC */
#       if defined(PTY3_NT)
            &D3N_3PTY_HandleReject, /* 3PTY */
#       else
            &RejectDummy,
#       endif
#       if defined(CCBS_NT)
            &RejectDummy,
#       else
            &RejectDummy, /* CCBS */
#       endif
#       if defined(CCNR_NT)
            &RejectDummy,
#       else
            &RejectDummy, /* CCNR */
#       endif
#       if defined(CF_NT)
            &D3N_CF_HandleReject,
#       else
            &RejectDummy, /* CF */
#       endif
#       if defined(ECT_NT)
            &D3N_ECT_HandleReject,
#       else
            &RejectDummy, /* ECT */
#       endif
            &RejectDummy, /* MCID */
#       if defined(MWI_NT)
            &RejectDummy,
#       else
            &RejectDummy, /* MWI */
#       endif
            &RejectDummy, /* CNIP */
            &RejectDummy, /* none */
        };

/*--------------------------------------------------------------------------*/
TimerCallback TimerCallbackList[D3N_FAC_NumSupplServices] =
        {
            &TimerDummy, /* AOC */
#       if defined(PTY3_NT)
            &D3N_3PTY_HandleTimer, /* 3PTY */
#       else
            &TimerDummy,
#       endif
#       if defined(CCBS_NT)
            &D3N_CCBS_HandleTimer,
#       else
            &TimerDummy, /* CCBS */
#       endif
#       if defined(CCNR_NT)
            &TimerDummy,
#       else
            &TimerDummy, /* CCNR */
#       endif
#       if defined(CF_NT)
            &D3N_CF_HandleTimer,
#       else
            &TimerDummy, /* CF */
#       endif
#       if defined(ECT_NT)
            &D3N_ECT_HandleTimer,
#       else
            &TimerDummy, /* ECT */
#       endif
            &TimerDummy, /* MCID */
#       if defined(MWI_NT)
            &TimerDummy,
#       else
            &TimerDummy, /* MWI */
#       endif
            &TimerDummy, /* CNIP */
            &TimerDummy, /* none */
        };

#if defined (CCBS_NT) || defined (CCNR_NT)
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
unsigned UnpackQ931InfoElement(BYTE *Q931Info, D3_CCBSCallDetails *pInfo) {
    BYTE *p;
    int   length;

    assert (ASN1_Len(Q931Info) != 0);
    p = ASN1_Value(Q931Info);
    if (p == 0) return 0;
    while ((p < ASN1_Next(Q931Info)) && (*p != 0)) {
        switch (*p) {
        case 0x04:  /* Bearer Capability */
            length = p[1] + 1;
            if (length > sizeof (pInfo->BC)) {
                length = sizeof (pInfo->BC);
                p[1] = (BYTE)(length - 1);
            }
            memcpy(pInfo->BC,  p+1, length);
            break;
        case 0x7C:  /* Low Layer Capability */
            length = p[1] + 1;
            if (length > sizeof (pInfo->LLC)) {
                length = sizeof (pInfo->LLC);
                p[1] = (BYTE)(length - 1);
            }
            memcpy(pInfo->LLC,  p+1, length);
            break;
        case 0x7D:  /* High Layer Capability */
            length = p[1] + 1;
            if (length > sizeof (pInfo->HLC)) {
                length = sizeof (pInfo->HLC);
                p[1] = (BYTE)(length - 1);
            }
            memcpy(pInfo->HLC,  p+1, length);
            break;
        }
        p = ASN1_Next(p);
        if (p == 0) return 0;
    }
    return 1;
}
#endif /* #if defined (CCBS_NT) || defined (CCNR_NT) */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned GetStructLen(unsigned char *Struct)
{
    if (*Struct != 0xFF)
        return *Struct;
    return *(_cword *)Struct;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
unsigned char *CodeInvokeComponentHeader(unsigned char *TxBuffer, int InvokeID, 
                                         D3N_SupplServices_t SupplServiceType, unsigned Operation)
{
    unsigned char *p, *ObjectIdentifier;

    ASN1_SetBoundaries(0, 0);
    TxBuffer[1] = IET_FACILITY; /* Facility Info Element */
    TxBuffer[3] = 0x91; /* Supplementary Service Applications */
    TxBuffer[4] = ASN1_CONTEXTSPECIFIC | ASN1_CONSTRUCTED | D3N_FAC_InvokeComponent;
    p = &TxBuffer[6];
    p += ASN1_CodeInteger(p, InvokeID, ASN1_INTEGER);
    ObjectIdentifier = ObjectIdentifierList[SupplServiceType];
    if (ObjectIdentifier[0] == 0) {
        /* Local Value */
        p += ASN1_CodeInteger(p, Operation, ASN1_INTEGER);
    }
    else {
        *(p++) = ASN1_OBJECTIDENTIFIER;
        *(p++) = ObjectIdentifier[0] + 1;
        memcpy(p, ObjectIdentifier + 1, ObjectIdentifier[0]);
        p[ObjectIdentifier[0]] = Operation;
        p += ObjectIdentifier[0] + 1;
    }
    return p;
}
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
unsigned char *CodeReturnResultComponentHeader(unsigned char *TxBuffer, int InvokeID, 
                                               D3N_SupplServices_t SupplServiceType, unsigned Operation)
{
    unsigned char *p, *ObjectIdentifier;

    ASN1_SetBoundaries(0, 0);
    TxBuffer[1] = IET_FACILITY; /* Facility Info Element */
    TxBuffer[3] = 0x91; /* Supplementary Service Applications */
    TxBuffer[4] = ASN1_CONTEXTSPECIFIC | ASN1_CONSTRUCTED | D3N_FAC_ReturnResultComponent;
    p = &TxBuffer[6];
    p += ASN1_CodeInteger(p, InvokeID, ASN1_INTEGER);
    *(p++) = ASN1_SEQUENCE | ASN1_CONSTRUCTED;
    p++; /* Sequencelänge freilassen */
    ObjectIdentifier = ObjectIdentifierList[SupplServiceType];
    if (ObjectIdentifier[0] == 0) {
        /* Local Value */
        p += ASN1_CodeInteger(p, Operation, ASN1_INTEGER);
    }
    else {
        *(p++) = ASN1_OBJECTIDENTIFIER;
        *(p++) = ObjectIdentifier[0] + 1;
        memcpy(p, ObjectIdentifier + 1, ObjectIdentifier[0]);
        p[ObjectIdentifier[0]] = Operation;
        p += ObjectIdentifier[0] + 1;
    }
    return p;
}

#if !defined(NDEBUG)
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
char *DumpMem(const BYTE *Source, unsigned len)
{
    unsigned u;
    static char buf[1024];
    char *p;

    assert(len * 3 < sizeof(buf));
    p = buf;
    for (u = 0; u < len; u++) {
        sprintf(p, "%02x ", Source[u]);
        p += 3;
    }
    *(p-1) = 0;
    return buf;
}
#endif
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void CodeComponentLength(unsigned char *TxBuffer, unsigned char *Ende)
{             
    Ende += D3N_FAC_InsertLength(&TxBuffer[5], Ende);
    TxBuffer[2] = Ende - &TxBuffer[3];
    TxBuffer[0] = Ende - &TxBuffer[1];
}
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void CodeReturnResultComponentLength(unsigned char *TxBuffer, unsigned char *Ende)
{
    unsigned char *p = &TxBuffer[6];                                                        
    //TRC(DL_TRC, ("CodeReturnResultComponentLength: TxBuffer(%p) (%s)\n", 
    //                    TxBuffer, DumpMem(TxBuffer, (Ende - TxBuffer) )) );    

    p = ASN1_Next(p) + 1;
    Ende += D3N_FAC_InsertLength(p, Ende);
    
    CodeComponentLength(TxBuffer, Ende);
}
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
unsigned char *CodeReturnErrorComponentHeader(unsigned char *TxBuffer, int InvokeID, 
                                         D3N_SupplServices_t SupplServiceType, unsigned ErrorValue)
{
    unsigned char *p, *ObjectIdentifier;

    ASN1_SetBoundaries(0, 0);
    TxBuffer[1] = IET_FACILITY; /* Facility Info Element */
    TxBuffer[3] = 0x91; /* Supplementary Service Applications */
    TxBuffer[4] = ASN1_CONTEXTSPECIFIC | ASN1_CONSTRUCTED | D3N_FAC_ReturnErrorComponent;
    p = &TxBuffer[6];
    p += ASN1_CodeInteger(p, InvokeID, ASN1_INTEGER);
    ObjectIdentifier = ObjectIdentifierList[SupplServiceType];
    if (ObjectIdentifier[0] == 0) {
        /* Local Value */
        p += ASN1_CodeInteger(p, ErrorValue, ASN1_INTEGER);
    }
    else {
        *(p++) = ASN1_OBJECTIDENTIFIER;
        *(p++) = ObjectIdentifier[0] + 1;
        memcpy(p, ObjectIdentifier + 1, ObjectIdentifier[0]);
        p[ObjectIdentifier[0]] = ErrorValue;
        p += ObjectIdentifier[0] + 1;
    }
    return p;
}
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
int CodeRejectComponent(unsigned char *TxBuffer, int InvokeID, unsigned InvokeIDUsed, 
                                    D3N_FAC_ProblemType_t Problemtype, int ProblemValue)
{
    unsigned char *p;

    ASN1_SetBoundaries(0, 0);
    TxBuffer[1] = IET_FACILITY; /* Facility Info Element */
    TxBuffer[3] = 0x91; /* Supplementary Service Applications */
    TxBuffer[4] = ASN1_CONTEXTSPECIFIC | ASN1_CONSTRUCTED | D3N_FAC_RejectComponent;
    p = &TxBuffer[6];
    if (InvokeIDUsed)
        p += ASN1_CodeInteger(p, InvokeID, ASN1_INTEGER);
    else {
        *(p++) = ASN1_NULL;
        *(p++) = 0; /* Länge */
    }
    p += ASN1_CodeInteger(p, ProblemValue, ASN1_CONTEXTSPECIFIC | Problemtype);

    CodeComponentLength(TxBuffer, p);
    return p - TxBuffer;
}




/*--------------------------------------------------------------------------*\
 * 0 darf nicht benutzt werden (see d3_data.h)
\*--------------------------------------------------------------------------*/
int D3N_NextInvokeID(void)
{
    static signed short InvID = (signed short)0xaaU;
    if (InvID == 0) InvID = 1;
    return InvID++;
}
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
unsigned IdentifyOperation(BYTE *p,                                     /* in  */
                           D3N_SupplServices_t *SupplService,           /* out */
                           BYTE **ObjectIdentifier,                     /* out */
                           unsigned *Operation)                         /* out */
{
    unsigned u, v, len;

    switch (*p) {
    case 2:     /* integer value */
        TRC(DL_TRC, ("Operation ist als LocalValue kodiert\n") );
        *ObjectIdentifier = 0;
        *Operation = (unsigned)ASN1_DecodeInteger(ASN1_Value(p), ASN1_Len(p));
        
        for (u = 0; u < D3N_FAC_NumSupplServices; u++) {
            v = 0;
            while (LocalIdentifierList[u][v] != 0) {
                if (LocalIdentifierList[u][v] == *Operation) {
                    *SupplService = (D3N_SupplServices_t)u;
                    TRC(DL_TRC, ("Operation(%u) SupplService(%u = %s)\n", *Operation, 
                                                   *SupplService, Name_D3N_SupplServices_t_(*SupplService)) );
                    return 0;
                }
                v++;
            }
        }
        TRC(DL_WARN, ("unbekannte operation value(%u)\n", *Operation) );
        *SupplService = D3N_FAC_unknown;
        return 1;

    case 6:     /* object identifier */
        TRC(DL_TRC, ("Operation ist als ObjectIdentifier kodiert\n") );
        /* Länge des vorliegenden Object Identifiers holen */
        len = ASN1_Len(p);
        if (len == 0) return 1;
        len--; /* es werden nur die vorderen Bytes, die immer konstant sind, verglichen */
        *ObjectIdentifier = ASN1_Value(p);
        if (*ObjectIdentifier == 0) return 1;
        for (u = 0; u < D3N_FAC_NumSupplServices; u++) {
            if (ObjectIdentifierList[u][0] == 0) {
                /* kein String vorhanden für diesen SupplService */
                continue;
            }
            /* Länge vergleichen mit aktuellem Eintrag in der Tabelle, die Operation Value am Ende wird hier ignoriert */
            if (len == ObjectIdentifierList[u][0]) {
                /* Länge stimmt überein */
                if (memcmp(*ObjectIdentifier, ObjectIdentifierList[u] + 1, len) == 0) {
                    /* der SupplService entspricht dem Tabellenindex */
                    *SupplService = (D3N_SupplServices_t)u;
                    /* Das letzte Byte ist die Operation */
                    *Operation = (*ObjectIdentifier)[len];
                    TRC(DL_TRC, ("Operation(%u) SupplService(%u)\n", *Operation, *SupplService) );
                    return 0;
                }
            }
        }
        /* SupplService konnte nicht identifiziert werden, noch nicht unterstützt ? */
        TRC(DL_WARN, ("unbekannter object identifier\n") );
        *ObjectIdentifier = 0;
        *Operation = 0;
        *SupplService = D3N_FAC_unknown;
        return 1;

    default:
        TRC(DL_ERR, ("unbekanntes operation tag-byte(%u)\n", *p) );
        return 1;
    }
}
/*---------------------------------------------------------------------------*\
 Call darf NULL enthalten wenn das Facility keinem Ruf zugeordnet ist
\*---------------------------------------------------------------------------*/
D3N_Error D3N_HandleFacilities(D3N_ControllerData_t *ControllerData, D3N_MSGDATA *d3msgdata, 
                               D2_HANDLE d2handle, D3N_CallData_t *Call )
{
    int flen;
    BYTE *facility;
    unsigned  char *ende;
    D3N_Error Result = D3NERR_ok;

    TRC(DL_TRC, ("D3N_HandleFacilities: d2handle(%u)\n", d2handle) );
    if (d3msgdata == NULL) return D3NERR_ok;

    TRC(DL_TRC, ("D3N_HandleFacilities: Structlaenge(%u)\n", d3msgdata->FAC[0]) );
    facility = d3msgdata->FAC;
    /* Sonderfall, erstes Byte enthält Structlänge */
    ende = facility + facility[0] + 1;
    facility++;
    flen = InfoElementSize(facility);   /* Länge des Facility Info Elements */

    while ((facility + flen <= ende) && (*facility != 0)) {
        TRC(DL_TRC, ("D3N_HandleFacilities: InfoElementLaenge(%u)\n", flen) );
        ASN1_SetBoundaries(facility, facility + flen);
        Result = D3N_HandleFacility (ControllerData, d3msgdata, d2handle, Call, facility);
        ASN1_SetBoundaries(0, 0);
        facility += flen;
        flen = InfoElementSize(facility);   /* Länge des Facility Info Elements */
        if (Result != D3NERR_ok) break;
    }
    return Result;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
D3N_Error D3N_HandleFacility(D3N_ControllerData_t *ControllerData, D3N_MSGDATA *d3msgdata, 
                             D2_HANDLE d2handle, D3N_CallData_t *Call, BYTE *Facility)
{
    D3N_FacilityData_t      *FacilityData;
    int                     InvokeID;
    D3N_SupplServices_t     SupplService;
    BYTE                    *ObjectIdentifier;
    unsigned                Operation;
    BYTE                    *Component;
    BYTE                    *p;
    BYTE                    *ende;
    D3N_Error               Result;

    TRC(DL_TRC, ("D3N_HandleFacility: d2handle(%u)\n", d2handle) );
    ende = Facility + InfoElementSize(Facility);

    if ((*(Facility + IE_HEADERLEN) & 0x1f) != 0x11) {  /* supplementary service applications */
        TRC(DL_ERR, ("unbekannter service discriminator in FacilityInfoElement\n") );
        return D3NERR_facility_error;
    }
    /* Ab Component ist alles ASN1 kodiert */
    Component = Facility + IE_HEADERLEN + 1;
    ende = ASN1_Next(Component);
    if (ende == 0) goto BAD_COMPONENT_WITHOUT_INVOKE_ID;
    switch (*Component) {
    /*--------------------------------------------------------------------------*/
    case ASN1_CONTEXTSPECIFIC | ASN1_CONSTRUCTED | D3N_FAC_InvokeComponent:  /* 0xa1 Invoke */
    {
        int                     LinkedID = 0;
        unsigned                LinkedIDInUse = 0;

        TRC(DL_TRC, ("*(receive) Invoke Component\n") );
        p = ASN1_Value(Component);
        if (p == 0) goto BAD_COMPONENT_WITHOUT_INVOKE_ID;
        InvokeID = (int)ASN1_DecodeInteger(ASN1_Value(p), ASN1_Len(p));
        TRC(DL_TRC, ("*InvokeID(%d)\n", InvokeID) );
        p = ASN1_Next(p);
        if (p == 0) goto BAD_COMPONENT;
        if ((*p) == (ASN1_CONTEXTSPECIFIC | 0)) {
            /* LinkedID vorhanden */
            LinkedIDInUse = 1;
            LinkedID = (int)ASN1_DecodeInteger(ASN1_Value(p), ASN1_Len(p));
            TRC(DL_TRC, ("*LinkedID 0x%04x  %d\n", LinkedID, LinkedID) );
            p = ASN1_Next(p);
            if (p == 0) goto BAD_COMPONENT;
        }
        if ( (Result = IdentifyOperation(p, &SupplService, &ObjectIdentifier, &Operation)) != 0) {
            TRC(DL_WARN, ("IdentifyOperation: unknown\n") );
            Send_FAC_REJECT(d2handle, Call, InvokeID, 1, D3N_FAC_InvokeProblem, D3N_FAC_unrecognizedOperation);
            return D3NERR_facility_error;     /* unbekannt */
        }
        p = ASN1_Next(p);
        if (p == 0) goto BAD_COMPONENT;

        /* Sonderbehandlungen */
        switch(SupplService) {
        /* keine Sonderbehandlung für CCNR hier da CallInfoRetain nicht vom Endgerät gesendet wird */
#       if defined(ECT_NT)
        case D3N_FAC_ECT:
            /* EctExecute entspricht LocalValue(6); EctLoopTest entspricht ECT_OID(6) */
            /* wegen dieser Überschneidung wird zur weiteren Verarbeitung EctLoopTest als Operation 0 behandelt */
            if ((ObjectIdentifier != 0) && (Operation == 6)) {
                Operation = 0;
            }
            break;
#       endif
        default:
            break;
        }
        FacilityData = AllocFacilityData(ControllerData, InvokeID);
        if (FacilityData == 0) {
            TRC(DL_ERR, ("D3_HandleFacility: AllocFacilityData fehlgeschlagen\n") );
            Send_FAC_REJECT(d2handle, Call, InvokeID, 1, D3N_FAC_InvokeProblem, D3N_FAC_resourceLimitation);
            return D3NERR_facility_error;
        }
        FacilityData->SupplService = SupplService;
        FacilityData->Operation = Operation;
        FacilityData->LinkedID = LinkedID;
        FacilityData->LinkedIDInUse = LinkedIDInUse;

        FacilityData->d2handle = d2handle;
        if (Call != 0) {
            if (Call->GlobalCall != 0) {
                FacilityData->CallReference = Call->GlobalCall->cr;
                FacilityData->CallHandle = Call->GlobalCall->CallHandle;
            }
            else {
                FacilityData->CallReference = Call->cr;
                FacilityData->CallHandle = Call->CallHandle;
            }
        }

        Result = InvokeCallbackList[SupplService](ControllerData, d3msgdata, Call, FacilityData, p, ende);
        if (Result == D3NERR_facility_error) {
            FreeFacilityData(FacilityData);
        }
        break;
    }
    /*--------------------------------------------------------------------------*/
    case ASN1_CONTEXTSPECIFIC | ASN1_CONSTRUCTED | D3N_FAC_ReturnResultComponent:  /* 0xa2 Return Result */
        TRC(DL_TRC, ("(receive) Return Result Component\n") );
        p = ASN1_Value(Component);
        if (p == 0) goto BAD_COMPONENT_WITHOUT_INVOKE_ID;
        InvokeID = (int)ASN1_DecodeInteger(ASN1_Value(p), ASN1_Len(p));
        TRC(DL_TRC, ("InvokeID(%d)\n", InvokeID) );
        p = ASN1_Next(p);
        if (p == 0) goto BAD_COMPONENT;
        if ((p < ende) && (*p != 0)) {
            p = ASN1_Value(p);
            if (p == 0) goto BAD_COMPONENT;

            if (IdentifyOperation(p, &SupplService, &ObjectIdentifier, &Operation) == 0) {
                TRC(DL_WARN, ("IdentifyOperation: unknown\n") );
                Send_FAC_REJECT(d2handle, Call, InvokeID, 1, D3N_FAC_ReturnResultProblem, D3N_FAC_unrecognizedInvocation);
                return D3NERR_facility_error;
            }
            p = ASN1_Next(p);
            if (p == 0) goto BAD_COMPONENT;
        }
        /* Sonderbehandlungen */
        switch(SupplService) {
#       if defined(ECT_NT)
        case D3N_FAC_ECT:
            /* EctExecute entspricht LocalValue(6); EctLoopTest entspricht ECT_OID(6) */
            /* wegen dieser Überschneidung wird zur weiteren Verarbeitung EctLoopTest als Operation 0 behandelt */
            if ((ObjectIdentifier != 0) && (Operation == 6)) {
                Operation = 0;
            }
            break;
#       endif
        default:
            break;
        }
        FacilityData = D3N_FindFacilityDataByInvokeIDAndD2Handle(InvokeID, d2handle);
        if (FacilityData == 0) {
            TRC(DL_ERR, ("D3_HandleFacility: D3N_FindFacilityDataByInvokeIDAndD2Handle fehlgeschlagen\n") );
#       	if !defined(CCBS_NT)
			if (SupplService != D3N_FAC_CCBS)
#			endif
            Send_FAC_REJECT(d2handle, Call, InvokeID, 1, D3N_FAC_ReturnResultProblem, D3N_FAC_unrecognizedInvocation);
            return D3NERR_facility_error;
        }
        ReturnResultCallbackList[SupplService](ControllerData, d3msgdata, Call, FacilityData, p, ende);
        break;
    /*--------------------------------------------------------------------------*/
    case ASN1_CONTEXTSPECIFIC | ASN1_CONSTRUCTED | D3N_FAC_ReturnErrorComponent: /* 0xa3 Return Error */
    {
        unsigned    ErrorValue;

        TRC(DL_TRC, ("(receive) Return Error Component\n") );
        p = ASN1_Value(Component);
        if (p == 0) goto BAD_COMPONENT_WITHOUT_INVOKE_ID;
        InvokeID = (int)ASN1_DecodeInteger(ASN1_Value(p), ASN1_Len(p));
        TRC(DL_TRC, ("InvokeID(%d)\n", InvokeID) );
        p = ASN1_Next(p);
        if (p == 0) goto BAD_COMPONENT;

        if (IdentifyOperation(p, &SupplService, &ObjectIdentifier, &ErrorValue) == 0) {
            TRC(DL_WARN, ("IdentifyOperation: unknown\n") );
            Send_FAC_REJECT(d2handle, Call, InvokeID, 1, D3N_FAC_ReturnErrorProblem, D3N_FAC_unrecognizedInvocation_);
            return D3NERR_facility_error;
        }
        p = ASN1_Next(p);
        if (p == 0) goto BAD_COMPONENT;

        FacilityData = D3N_FindFacilityDataByInvokeIDAndD2Handle(InvokeID, d2handle);
        if (FacilityData == 0) {
            TRC(DL_ERR, ("D3_HandleFacility: D3N_FindFacilityDataByInvokeIDAndD2Handle fehlgeschlagen\n") );
            Send_FAC_REJECT(d2handle, Call, InvokeID, 1, D3N_FAC_ReturnErrorProblem, D3N_FAC_unrecognizedInvocation_);
            return D3NERR_facility_error;
        }
        FacilityData->Error = ErrorValue;
        ReturnErrorCallbackList[SupplService](ControllerData, d3msgdata, Call, FacilityData, p, ende);
        break;
    }
    /*--------------------------------------------------------------------------*/
    case ASN1_CONTEXTSPECIFIC | ASN1_CONSTRUCTED | D3N_FAC_RejectComponent:  /* 0xa4 Reject */
    {
        unsigned    ProblemType, ProblemValue;
        unsigned    InvokeIdAvailable = 0;

        TRC(DL_TRC, ("Reject Component\n") );
        p = ASN1_Value(Component);
        if (p == 0) return D3NERR_facility_error;
        if (*p == ASN1_INTEGER) {
            InvokeIdAvailable = 1;
            InvokeID = (int)ASN1_DecodeInteger(ASN1_Value(p), ASN1_Len(p));
            TRC(DL_TRC, ("InvokeID(%d)\n", InvokeID) );
        }
        else {
            InvokeIdAvailable = 0;
            InvokeID = 0;
            TRC(DL_TRC, ("InvokeID nicht vorhanden\n") );
        }
        p = ASN1_Next(p);
        if (p == 0) return D3NERR_facility_error;
        ProblemType = *p & 0x1F;
        ProblemValue = (unsigned)ASN1_DecodeInteger(ASN1_Value(p), ASN1_Len(p));

        if (InvokeIdAvailable) {
            FacilityData = D3N_FindFacilityDataByInvokeIDAndD2Handle(InvokeID, d2handle);
            if (FacilityData == 0) {
                TRC(DL_ERR, ("D3_HandleFacility: D3N_FindFacilityDataByInvokeIDAndD2Handle fehlgeschlagen\n") );
                /* auf ein Reject Component darf nicht mit Reject geantwortet werden */
                return D3NERR_facility_error;
            }
            RejectCallbackList[FacilityData->SupplService](ControllerData, d3msgdata, Call, FacilityData, ProblemType, ProblemValue);
        }        
        break;
    }
/*--------------------------------------------------------------------------*/
    default:
        TRC(DL_ERR, ("unknown Component !!") );
        Send_FAC_REJECT(d2handle, Call, 0, 0, D3N_FAC_GeneralProblem, D3N_FAC_unrecognizedComponent);
        return D3NERR_facility_error;
    }
    return D3NERR_ok;
    
BAD_COMPONENT:
    return Send_FAC_REJECT(d2handle, Call, InvokeID, 1, D3N_FAC_GeneralProblem, D3N_FAC_badlyStructuredComponent);

BAD_COMPONENT_WITHOUT_INVOKE_ID:
    return Send_FAC_REJECT(d2handle, Call, 0, 0, D3N_FAC_GeneralProblem, D3N_FAC_badlyStructuredComponent);

}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
D3N_Error D3N_HandleFacilityTimer(D3N_FacilityData_t *FacilityData)
{
    TimerCallbackList[FacilityData->SupplService](FacilityData);
    return D3NERR_ok;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned Send_FAC_REJECT(D2_HANDLE d2handle, D3N_CallData_t *Call, int InvokeID, unsigned InvokeIDUsed, 
                         unsigned ProblemType, unsigned ProblemValue)
{          
    D3N_MSGDATA *d3msgdata = alloc_d3msgdata();
                                      
    if (d3msgdata == 0) return 1;
    CodeRejectComponent(d3msgdata->FAC, InvokeID, InvokeIDUsed, ProblemType, ProblemValue);
                           
    if (Call != 0)
        Send_D3N_MSG_FACILITY (Call->cr, d2handle, d3msgdata);
    else
        Send_D3N_MSG_FACILITY (D3N_DUMMY_CALL_REFERENCE, d2handle, d3msgdata);

    free_d3msgdata(d3msgdata);
    return 0;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void Convert_FacilityPartyNumber_to_CalledPartyNumber(BYTE *FacilityPartyNumber, BYTE *CalledPartyNumber)
{
    if ((FacilityPartyNumber == 0) || (CalledPartyNumber == 0)) return;
    CalledPartyNumber[0] = IET_CALLED_PARTY_NUMBER;
    CalledPartyNumber[1] = 0;
    switch (FacilityPartyNumber[0]) {
    case 0:
    case 1:
        return;

    case 2:
    case 3:
        if (FacilityPartyNumber[1] != 1) return;
        CalledPartyNumber[1] = 1;
        CalledPartyNumber[2] = FacilityPartyNumber[2] | 0x80;
        break;

    default:
        CalledPartyNumber[1] = FacilityPartyNumber[0] - 2;
        if (FacilityPartyNumber[1] == 1) {
            CalledPartyNumber[2] = FacilityPartyNumber[2] | 0x80;
        }
        else {
            CalledPartyNumber[2] = 0x80;
        }
        memcpy(&CalledPartyNumber[3], &FacilityPartyNumber[4], CalledPartyNumber[1] - 1);
        break;
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned D3N_FAC_InsertLength(BYTE *inslen, BYTE *ende)
{       
    unsigned len, lenlen;
    
    assert(ende > inslen);                  
    if (ende <= inslen) return 0;
    
    len = ende - (inslen + 1);
    
    if ((lenlen = ASN1_GetSizeOfLength(len)) == 1) {
        *inslen = (BYTE)len;
        return 0;
    }               
    memmove(inslen + lenlen, inslen + 1, len);
    ASN1_CodeLength(inslen, len);
    return lenlen - 1;
}


#endif /* #if defined(SUPPL_SERVICES_NT) */
