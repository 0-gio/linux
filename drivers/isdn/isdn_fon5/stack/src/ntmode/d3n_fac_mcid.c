
#include "debug.h"
#include "asn1.h"
#include "d3n_facility.h"
#include "d3n_fac_mcid.h"
#include "d3n_const.h"
#include "d3n_ressource.h"
#include "d3n_handler.h"
#include "d3n_send.h"
#include "d3n_cr.h"
#include "messages.h"
#include "queues.h"
#include "d3_data.h"
#include "d3data.h"
#include "mem_sub.h"

/*---------------------------------------------------------------------------*/
#define    TRC(a,b)         D_PRINTF(DEBUG_ID_D3, DEBUG_SUBID_D3N_FACILITY, a, b)

/*##########################################################################*\
 *##########################################################################*
 *##########################################################################*
\*##########################################################################*/
#if defined (MCID_NT)


/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
D3N_Error D3N_MCID_HandleInvoke(D3N_ControllerData_t *ControllerData __attribute__((unused)), D3N_MSGDATA *d3msgdata __attribute__((unused)), D3N_CallData_t *Call __attribute__((unused)), D3N_FacilityData_t *FacilityData, BYTE *Argument __attribute__((unused)), BYTE *Ende __attribute__((unused)))
{
    assert(Call != 0);
    switch (FacilityData->Operation) {
    case MCID_OP_Request:
        TRC(DL_TRC, ("MCID Request\n") );
        D3N_MCID_SendIndication(FacilityData);
        D3N_MCID_SendReturnResult(FacilityData);
        break;

    default:
        TRC(DL_ERR, ("Unbekannte MCID Operation (Invoke) %u !!\n", FacilityData->Operation) );
        D3N_MCID_SendReturnError(FacilityData, D3N_FAC_none, D3N_FAC_notImplemented);
        return D3NERR_facility_error;
    }
    return D3NERR_ok;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void D3N_MCID_SendReturnResult(D3N_FacilityData_t *FacilityData)
{
    unsigned char *p;
    D3N_MSGDATA *d3msgdata = alloc_d3msgdata();

    TRC(DL_TRC, ("D3N_MCID_SendReturnResult: InvokeID(%d) Operation(%u) d2handle(%u) CallReference(0x%02x)\n", 
                    FacilityData->InvokeID, FacilityData->Operation, FacilityData->d2handle, FacilityData->CallReference) );
    assert(FacilityData != 0);                    
    assert(d3msgdata != 0);                    
    if (d3msgdata == 0) return;
    p = CodeReturnResultComponentHeader(d3msgdata->FAC, FacilityData->InvokeID, D3N_FAC_none, FacilityData->Operation);
    /* keine Parameter vorhanden */
    CodeReturnResultComponentLength(d3msgdata->FAC, p);

    Send_D3N_MSG_FACILITY (FacilityData->CallReference, FacilityData->d2handle, d3msgdata);
    free_d3msgdata(d3msgdata);
}
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void D3N_MCID_SendReturnError(D3N_FacilityData_t *FacilityData, D3N_SupplServices_t ErrorObjID, unsigned ErrorValue)
{
    unsigned char *p;
    D3N_MSGDATA *d3msgdata = alloc_d3msgdata();

    TRC(DL_TRC, ("D3N_MCID_SendReturnError: InvokeID(%d) Operation(%u) d2handle(%u) CallReference(0x%02x) SupplService(%u) ErrorValue(%u)\n", 
                    FacilityData->InvokeID, FacilityData->Operation, FacilityData->d2handle, 
                    FacilityData->CallReference, ErrorObjID, ErrorValue) );
    assert(FacilityData != 0);                    
    if (d3msgdata == 0) return;
    p = CodeReturnErrorComponentHeader(d3msgdata->FAC, FacilityData->InvokeID, ErrorObjID, ErrorValue);
    /* keine Parameter vorhanden */
    CodeComponentLength(d3msgdata->FAC, p);

    Send_D3N_MSG_FACILITY (FacilityData->CallReference, FacilityData->d2handle, d3msgdata);
    free_d3msgdata(d3msgdata);
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void D3N_MCID_SendIndication(D3N_FacilityData_t *FacilityData)
{
    PLCI plci;
    D3_SupplServiceINFO *SupplServInfo;
    
    TRC(DL_TRC, ("D3N_MCID_SendIndication: InvokeID(%i) CallHandle(%u) CallReference(0x%02x)\n", 
                                FacilityData->InvokeID, FacilityData->CallHandle, FacilityData->CallReference) );
    plci = D3N_FindPlciByCallHandle(FacilityData->CallHandle);
    if (plci == NO_PLCI) {
        TRC(DL_ERR, ("D3N_MCID_SendIndication: kein PLCI für CallHandle(%u) gefunden\n", FacilityData->CallHandle) );
        return;
    }
    SupplServInfo = (D3_SupplServiceINFO *)MEM_SubAlloc( NULL, sizeof(D3_SupplServiceINFO) );
    if (SupplServInfo == 0) {
        TRC(DL_ERR, ("D3N_MCID_SendIndication: MEM_SubAlloc(SupplServInfo) fehlgeschlagen\n") );
        return;
    }
    memset(SupplServInfo, 0, sizeof(D3_SupplServiceINFO));
    SupplServInfo->SupplServiceTyp = TypMCID;
    /* Die Indication wird spontan ausgelöst, keine ApplID vorhanden */
    //SupplServInfo->SupplServiceInfo.MCIDInfo->ApplId = D3_FacApplId; 
    SupplServInfo->SupplServiceInfo.MCIDInfo.Operation = (enum _MCIDOperations)MCID_OP_Request;
    
    CAPI_DEnqueue32(SUPPLSERVICE_IND, plci, QUEUE_Ptr2Param(SupplServInfo), D3N_ChanId + ExtractControllerFromCallhandle(FacilityData->CallHandle));
}


#endif /* #if defined (MCID_NT) */

