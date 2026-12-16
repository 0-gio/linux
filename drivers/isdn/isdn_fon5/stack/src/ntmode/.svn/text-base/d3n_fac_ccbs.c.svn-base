
#include "debug.h"
#include "asn1.h"
#include "address.h"
#include "d3n_facility.h"
#include "d3n_fac_ccbs.h"
#include "d3n_const.h"
#include "d3n_ressource.h"
#include "d3n_handler.h"
#include "d3n_send.h"
#include "d3n_cr.h"
#include "messages.h"
#include "queues.h"
#include "d3_data.h"
#include "mem_sub.h"

/*---------------------------------------------------------------------------*/
#define    TRC(a,b)         D_PRINTF(DEBUG_ID_D3, DEBUG_SUBID_D3N_FACILITY, a, b)

/*##########################################################################*\
 *##########################################################################*
 *##########################################################################*
\*##########################################################################*/
#if defined (CCBS_NT)


#define CCBS_MAX_CALL_DETALS_SIZE     200


/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
D3N_FacilityData_t *D3N_FindFacilityDataByCallLinkageID(unsigned Controller, unsigned CallLinkageID)
{
    D3N_FacilityData_t *Fac;
    D3N_ControllerData_t *cd;

    TRC(DL_TRC, ("D3N_FindFacilityDataByCallLinkageID: CallLinkageID(%u)\n", CallLinkageID) );
    cd = &D3N_GlobalData.ControllerData[Controller];
    Fac = (D3N_FacilityData_t *)LI_Set(cd->FacilityList, LI_FIRST);
    while (Fac != 0) {
        if (((Fac->SupplService == D3N_FAC_CCBS) || (Fac->SupplService == D3N_FAC_CCNR)) &&
            (Fac->Operation == CCBS_OP_CallInfoRetain) && 
            (Fac->params.ccbs.CallLinkageID == CallLinkageID)) {
            TRC(DL_TRC, ("D3N_FindFacilityDataByCallLinkageID: CallLinkageID gefunden\n") );
            return Fac;
        }
        Fac = (D3N_FacilityData_t *)LI_Next(cd->FacilityList);
    }
    TRC(DL_TRC, ("D3N_FindFacilityDataByCallLinkageID: CallLinkageID nicht gefunden\n") );
    return 0;
}
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
D3N_Error D3N_CCBS_HandleInvoke(D3N_ControllerData_t *ControllerData, D3N_MSGDATA *d3msgdata, D3N_CallData_t *Call, D3N_FacilityData_t *FacilityData, BYTE *Argument, BYTE *Ende)
{
    D3_SupplServiceSETUP_INFO *SupplServSetupInfo;
    unsigned char *p;

    SupplServSetupInfo = D3N_FAC_AllocSupplServiceSetupInfo(TypCCBS);
    if (SupplServSetupInfo == NULL) {
        return D3NERR_facility_error;
    }       
    switch (FacilityData->Operation) {
    case CCBS_OP_CcbsRequest:
        TRC(DL_TRC, ("CCBS_OP_CcbsRequest\n") );
        /* CallLinkageID */
        SupplServSetupInfo->SupplServiceInfo.CCBSInfo.CCBSCallLinkageID = (int)ASN1_DecodeInteger(ASN1_Value(Argument), ASN1_Len(Argument));
        TRC(DL_TRC, ("Call Linkage ID %u\n", SupplServSetupInfo->SupplServiceInfo.CCBSInfo.CCBSCallLinkageID) );
        break;

    case CCBS_OP_CcbsInterrogate:
        TRC(DL_TRC, ("CCBS_OP_CcbsInterrogate\n") );
        if (ASN1_Len(Argument) == 0) {                                                      
            /* keine Parameter vorhanden, beide sind OPTIONAL */
            SupplServSetupInfo->SupplServiceInfo.CCBSInfo.CCBSReference = (_cword)-1;
            break;
        }
        p = ASN1_Value(Argument); /* Argument ist eine Sequence */
        if (p == 0) return D3NERR_facility_error;
        /* CCBS Reference OPTIONAL */
        SupplServSetupInfo->SupplServiceInfo.CCBSInfo.CCBSReference = (int)ASN1_DecodeInteger(ASN1_Value(p), ASN1_Len(p));
        TRC(DL_TRC, ("CCBS Reference %u\n", SupplServSetupInfo->SupplServiceInfo.CCBSInfo.CCBSReference) );
        p = ASN1_Next(p);
        if (p == 0) return D3NERR_facility_error;
        if (p >= Ende) break;
        /* Party Number of A OPTIONAL */
        ADDR_ConvertPartyNumber(p, SupplServSetupInfo->SupplServiceInfo.CCBSInfo.FacilityPartyNumber);
        break;

    case CCBS_OP_CcbsDeactivate:
        TRC(DL_TRC, ("CCBS_OP_CcbsDeactivate\n") );
        /* CCBS Reference */
        SupplServSetupInfo->SupplServiceInfo.CCBSInfo.CCBSReference = (int)ASN1_DecodeInteger(ASN1_Value(Argument), ASN1_Len(Argument));
        TRC(DL_TRC, ("CCBS Reference %u\n", SupplServSetupInfo->SupplServiceInfo.CCBSInfo.CCBSReference) );
        break;
        
    case CCBS_OP_CcbsCall:
        TRC(DL_TRC, ("CCBS_OP_CcbsCall\n") );
        /* CCBS Reference */
        SupplServSetupInfo->SupplServiceInfo.CCBSInfo.CCBSReference = (int)ASN1_DecodeInteger(ASN1_Value(Argument), ASN1_Len(Argument));
        TRC(DL_TRC, ("CCBS Reference %u\n", SupplServSetupInfo->SupplServiceInfo.CCBSInfo.CCBSReference) );
        break;
        
    default:
        TRC(DL_ERR, ("Unbekannte (oder nicht implementierte oder zulässige) CCBS Operation (Invoke) %u !!\n", FacilityData->Operation) );
        D3N_CCBS_SendReturnError(FacilityData, D3N_FAC_notAvailable);
        if (SupplServSetupInfo != NULL)
            MEM_SubFree(NULL, SupplServSetupInfo);
        return D3NERR_facility_error;
    }
    /* Standardbehandlung für alle CCBS Operations */
    SupplServSetupInfo->SupplServiceTyp = TypCCBS;
    SupplServSetupInfo->SupplServiceInfo.CCBSInfo.Operation = (enum _CCBSOperations)FacilityData->Operation;
    SupplServSetupInfo->SupplServiceInfo.CCBSInfo.FacilityHandle = (_cdword)((_cdword)(FacilityData->InvokeID & 0x0000FFFF) | ((_cdword)FacilityData->d2handle << 16UL));
    /* Timer starten und CAPI benachrichtigen */
    D3N_TimerStart_Ex(&FacilityData->TimerData, TSupplService, FacilityData);
                                         
    CAPI_DEnqueue32(SUPPLSERVICE_IND, D3_MAX_PLCI + NT_D_CHANNEL, QUEUE_Ptr2Param(SupplServSetupInfo), D3N_ChanId);
    return D3NERR_ok;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
D3N_Error D3N_CCBS_HandleReturnResult(D3N_ControllerData_t *ControllerData, D3N_MSGDATA *d3msgdata, D3N_CallData_t *Call, D3N_FacilityData_t *FacilityData, BYTE *Result, BYTE *Ende)
{
    D3_SupplServiceSETUP_INFO *SupplServSetupInfo;

    SupplServSetupInfo = D3N_FAC_AllocSupplServiceSetupInfo(TypCCBS);
    if (SupplServSetupInfo == NULL) {
        return D3NERR_facility_error;
    }       
    switch (FacilityData->Operation) {
    case CCBS_OP_CcbsStatusRequest:
        TRC(DL_TRC, ("CCBS_OP_CcbsStatusRequest\n") );
        /* Status Request Result */
        SupplServSetupInfo->SupplServiceInfo.CCBSInfo.CCBSStatusReport = (int)ASN1_DecodeInteger(ASN1_Value(Result), ASN1_Len(Result));
        TRC(DL_TRC, ("CCBS Reference %u (free=TRUE; busy=FALSE=0)\n", SupplServSetupInfo->SupplServiceInfo.CCBSInfo.CCBSStatusReport) );
        break;

    default:
        TRC(DL_ERR, ("Unbekannte (oder nicht implementierte oder zulässige) CCBS Operation (Return Result) %u !!\n", FacilityData->Operation) );
        D3N_CCBS_SendReturnError(FacilityData, D3N_FAC_notAvailable);
        if (SupplServSetupInfo != NULL)
            MEM_SubFree(NULL, SupplServSetupInfo);
        return D3NERR_facility_error;
    }
    /* Standardbehandlung für alle CCBS Operations */
    SupplServSetupInfo->SupplServiceTyp = TypCCBS;
    SupplServSetupInfo->SupplServiceInfo.CCBSInfo.Operation = (enum _CCBSOperations)FacilityData->Operation;
    SupplServSetupInfo->SupplServiceInfo.CCBSInfo.FacilityHandle = (_cdword)((_cdword)FacilityData->InvokeID || ((_cdword)FacilityData->d2handle << 16));

    /* CAPI benachrichtigen, kein Timer */
    CAPI_DEnqueue32(SUPPLSERVICE_IND, D3_MAX_PLCI + NT_D_CHANNEL, QUEUE_Ptr2Param(SupplServSetupInfo), D3N_ChanId);
    return D3NERR_ok;
}
/*--------------------------------------------------------------------------*\
void D3N_CCBS_HandleReturnError(D3N_MSGDATA *d3msgdata, D3N_CallData_t *Call, D3N_FacilityData_t *FacilityData, BYTE *Error, BYTE *Ende)
{
    switch (FacilityData->Error) {
    case CCBS_OP_CcbsInterrogate:
    case CCBS_OP_InterrogationDiversion:        
    case CCBS_OP_ActivationDiversion:
    case CCBS_OP_DeactivationDiversion:
    case CCBS_OP_CallDeflection:
    default:
        TRC(DL_ERR, ("CCBS Reject Operation %u\n", FacilityData->Operation) );
        break;
    }
    FreeFacilityData(FacilityData);
}
\*--------------------------------------------------------------------------*/
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void D3N_CCBS_HandleReject(D3N_ControllerData_t *ControllerData, D3N_MSGDATA *d3msgdata, D3N_CallData_t *Call, D3N_FacilityData_t *FacilityData, unsigned ProblemType, unsigned ProblemValue)
{
    switch (FacilityData->Operation) {
    case CCBS_OP_CallInfoRetain:
    case CCBS_OP_CcbsRequest:
    case CCBS_OP_CcbsDeactivate:
    case CCBS_OP_CcbsInterrogate:
    case CCBS_OP_CcbsErase:
    case CCBS_OP_CcbsRemoteUserFree:
    case CCBS_OP_CcbsStatusRequest:
    case CCBS_OP_CcbsFree:
    case CCBS_OP_EraseCallLinkageID:
    case CCBS_OP_CcbsStopAlerting:
    default:
        TRC(DL_ERR, ("CCBS Reject Operation %u\n", FacilityData->Operation) );
        break;
    }
    FreeFacilityData(FacilityData);
}
#if 0
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void D3N_CCBS_SendReturnResult(D3N_FacilityData_t *FacilityData)
{
    unsigned char *p;
    D3N_MSGDATA *d3msgdata = alloc_d3msgdata();

    TRC(DL_TRC, ("D3N_CCBS_SendReturnResult: InvokeID(%d) Operation(%u) d2handle(%u) CallReference(0x%02x)\n", 
                    FacilityData->InvokeID, FacilityData->Operation, FacilityData->d2handle, FacilityData->CallReference) );
    assert(FacilityData != 0);                    
    assert(d3msgdata != 0);                    
    if (d3msgdata == 0) return;
    p = CodeReturnResultComponentHeader(d3msgdata->FAC, FacilityData->InvokeID, D3N_FAC_CCBS, FacilityData->Operation);
    /* keine Parameter vorhanden */
    CodeReturnResultComponentLength(d3msgdata->FAC, p);

    Send_D3N_MSG_FACILITY (FacilityData->CallReference, FacilityData->d2handle, d3msgdata);
    free_d3msgdata(d3msgdata);
}
#endif
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void D3N_CCBS_SendReturnError(D3N_FacilityData_t *FacilityData, unsigned ErrorValue)
{
    unsigned char *p;
    D3N_MSGDATA *d3msgdata = alloc_d3msgdata();

    TRC(DL_TRC, ("D3N_CCBS_SendReturnError: InvokeID(%d) Operation(%u) d2handle(%u) CallReference(0x%02x) SupplService(%u) ErrorValue(%u)\n", 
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
void D3N_CCBS_HandleTimer(D3N_FacilityData_t *FacilityData)
{
    assert(FacilityData != 0);
    if (FacilityData == NULL) return;
    TRC(DL_TRC, ("D3N_CCBS_HandleTimer: SupplService(%s) Operation(%u) InvokeID(%d)\n", 
                  Name_D3N_SupplServices_t_(FacilityData->SupplService), FacilityData->Operation, FacilityData->InvokeID) );
    switch (FacilityData->Operation) {
    case CCBS_OP_CallInfoRetain: {
        /* nach Ablauf des CallInfoRetain Timeouts die CallLinkageID wieder ungültig machen */
        D3_CCBSINFO CCBSInfo;
        CCBSInfo.Operation = CCBS_OP_EraseCallLinkageID;
        CCBSInfo.CCBSCallLinkageID = FacilityData->params.ccbs.CallLinkageID;
        D3N_CCBS_Req(FacilityData->ControllerData->ControllerNumber, &CCBSInfo, FacilityData->CallHandle);
        break;                    
    }
    case CCBS_OP_CcbsStatusRequest: {
        /* Status Request wurde nicht beantwortet */
        D3_SupplServiceSETUP_INFO *SupplServSetupInfo;
    
        SupplServSetupInfo = D3N_FAC_AllocSupplServiceSetupInfo(TypCCBS);
        if (SupplServSetupInfo == NULL) {
            break;
        }
        /* zum CAPI busy melden */
        SupplServSetupInfo->SupplServiceInfo.CCBSInfo.CCBSStatusReport = 0; /* 0==FALSE==busy */
        SupplServSetupInfo->SupplServiceTyp = TypCCBS;
        SupplServSetupInfo->SupplServiceInfo.CCBSInfo.Operation = (enum _CCBSOperations)FacilityData->Operation;
        SupplServSetupInfo->SupplServiceInfo.CCBSInfo.FacilityHandle = (_cdword)((_cdword)FacilityData->InvokeID || ((_cdword)FacilityData->d2handle << 16));
    
        /* CAPI benachrichtigen, kein Timer */
        CAPI_DEnqueue32(SUPPLSERVICE_IND, D3_MAX_PLCI + NT_D_CHANNEL, QUEUE_Ptr2Param(SupplServSetupInfo), D3N_ChanId);
        break;                    
    }
    default:
        D3N_CCBS_SendReturnError(FacilityData, D3N_FAC_notImplemented);
    }
    FreeFacilityData(FacilityData);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static _cstruct SCopy (_cstruct Dest, _cstruct Src, int maxlen) {
    if (!Src) Src = (_cstruct) "\0";
    Dest[0] = (BYTE) min (Src[0], maxlen);
    if (Dest[0]) _fmemcpy (&Dest[1], &Src[1], Dest[0]);
    return Dest;
}/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static unsigned PackQ931InfoElement(BYTE *Q931Info, D3_CCBSCallDetails *cd)
{
    BYTE *p;

    assert (Q931Info != 0);
    assert (cd != 0);        
    if ((Q931Info == NULL) || (cd == NULL)) return 0;
    p = Q931Info + 1;
    
    if (cd->BC[0] > 0) {
        *(p++) = IET_BEARER_CAPABILITY;
        SCopy(p, cd->BC, CAP20_BC_LEN);
        p += *p;
    }
    if (cd->HLC[0] > 0) {
        *(p++) = IET_HIGH_LAYER_COMPATIBILITY;
        SCopy(p, cd->HLC, CAP20_HLC_LEN);
        p += *p;
    }
    if (cd->LLC[0] > 0) {
        *(p++) = IET_LOW_LAYER_COMPATIBILITY;
        SCopy(p, cd->LLC, CAP20_LLC_LEN);
        p += *p;
    }
    /* ACHTUNG, werden hier mehr Info Elemente dazukodiert müssen die */
    /* Buffergrößen in den einzelnen Funktionen angepaßt werden ! */
    *Q931Info = p - (Q931Info + 1);
    return *Q931Info;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int D3N_CCBS_Req(unsigned Controller, D3_CCBSINFO *CCBSInfo, unsigned CallHandle)
{
    D3N_FacilityData_t *FacilityData = 0;
    D3N_MSGDATA *d3msgdata;
    unsigned char *p, *ArgumentLength;
    unsigned    u;
    D3N_FAC_ComponentType_t ComponentType = D3N_FAC_InvalidComponent;
    unsigned DeleteFacilityData = 1;

    TRC(DL_TRC, ("D3N_CCBS_Req\n") );
    assert(CCBSInfo != NULL);
    if (CCBSInfo == NULL) return 1;
    
    d3msgdata = alloc_d3msgdata();
    if (d3msgdata == NULL) return 1;

    switch (CCBSInfo->Operation) {
    /* Resturn Result */
    case CCBS_OP_CcbsCall:
        /* Sonderfall, kein Handle vorhanden */
        if (CCBSInfo->SuppServReason == 0)
            ComponentType = D3N_FAC_ReturnResultComponent;
        else
            ComponentType = D3N_FAC_ReturnErrorComponent;
        
        FacilityData = D3N_FindFacilityDataByOperationAndCallHandle(D3N_FAC_CCBS, CCBS_OP_CcbsCall, CallHandle);
        if (FacilityData == NULL) {
            TRC(DL_ERR, ("D3N_CCBS_Req: FacilityDaten wurden nicht gefunden  CallHandle(%u) InvokeID(%d)\n", 
                                CallHandle, (int)CCBSInfo->FacilityHandle) );
            goto D3N_CCBS_REQ_ERROR;
        }
        break;
        
    /* Return Result */
    case CCBS_OP_CcbsRequest:
    case CCBS_OP_CcbsDeactivate:
    case CCBS_OP_CcbsInterrogate:
        if (CCBSInfo->SuppServReason == 0)
            ComponentType = D3N_FAC_ReturnResultComponent;
        else
            ComponentType = D3N_FAC_ReturnErrorComponent;
        
        FacilityData = D3N_FindFacilityDataByInvokeIDAndD2Handle((int)((short)(CCBSInfo->FacilityHandle & 0x0000FFFF)),
                                                                 (int)((CCBSInfo->FacilityHandle >> 16) & 0x0000FFFF));
        if (FacilityData == NULL) {
            TRC(DL_ERR, ("D3N_CCBS_Req: FacilityDaten wurden nicht gefunden  InvokeID(%d) D2Handle(%u)\n", 
                                                        (int)((short)(CCBSInfo->FacilityHandle & 0x0000FFFF)),
                                                        (int)((CCBSInfo->FacilityHandle >> 16) & 0x0000FFFF)) );
            goto D3N_CCBS_REQ_ERROR;
        }
        break;
                
    /* Invoke */
    case CCBS_OP_CcbsStatusRequest: /* Sonderbehandlung, FacilityDaten müssen erhalten bleiben, Antwort wird erwartet */
    case CCBS_OP_CallInfoRetain:    /* Sonderbehandlung, FacilityDaten müssen erhalten bleiben, Antwort wird erwartet */
        DeleteFacilityData = 0;
        
    case CCBS_OP_EraseCallLinkageID:
    case CCBS_OP_CcbsErase:
    case CCBS_OP_CcbsRemoteUserFree:
    case CCBS_OP_CcbsFree:
    case CCBS_OP_CcbsStopAlerting:
        ComponentType = D3N_FAC_InvokeComponent;
        /* Invoke, FacilityDaten neu belegen */
        FacilityData = AllocFacilityData(&D3N_GlobalData.ControllerData[Controller], D3N_NextInvokeID());
        if (FacilityData == 0) {
            TRC(DL_ERR, ("D3N_CCBS_Req: AllocFacilityData fehlgeschlagen\n") );
            goto D3N_CCBS_REQ_ERROR;
        }
        FacilityData->SupplService = FAC_CCBS;
        FacilityData->Operation = CCBSInfo->Operation;
        /* TODO: D2Handle und CR prüfen */
        FacilityData->d2handle = BROADCAST_D2N_HANDLE;
        break;
        
    default:
        TRC(DL_ERR, ("D3N_CCBS_Req: unbekannte CCBS Operation(%u)\n", CCBSInfo->Operation) );
        goto D3N_CCBS_REQ_ERROR;
    }
    TRC(DL_TRC, ("D3N_CCBS_Req: InvokeID(%d) Operation(%u) d2handle(%u) CallReference(0x%02x)\n", 
                    FacilityData->InvokeID, FacilityData->Operation, FacilityData->d2handle, FacilityData->CallReference) );

    switch (ComponentType) {
    case D3N_FAC_InvokeComponent:
        p = CodeInvokeComponentHeader(d3msgdata->FAC, FacilityData->InvokeID, D3N_FAC_CCBS, FacilityData->Operation);
        break;
    case D3N_FAC_ReturnResultComponent:
        p = CodeReturnResultComponentHeader(d3msgdata->FAC, FacilityData->InvokeID, D3N_FAC_CCBS, FacilityData->Operation);
        break;
    case D3N_FAC_ReturnErrorComponent:
        p = CodeReturnErrorComponentHeader(d3msgdata->FAC, FacilityData->InvokeID, D3N_FAC_CCBS, CCBSInfo->SuppServReason & 0xFF);
        break;
    default:
        TRC(DL_ERR, ("D3N_CCBS_Req: unbekannter/unbehandelter Component Type (%s)\n", 
                                                    Name_D3N_FAC_ComponentType_t_(CCBSInfo->Operation)) );
        goto D3N_CCBS_REQ_ERROR;
    }
    
    if ((ComponentType == D3N_FAC_InvokeComponent) || (ComponentType == D3N_FAC_ReturnResultComponent)) {
        switch (CCBSInfo->Operation) {
        case CCBS_OP_CallInfoRetain: {
            D3N_CallData_t *Call;
            
            TRC(DL_TRC, ("D3N_CCBS_Req: CCBS_OP_CallInfoRetain\n") );
            /* Call Linkage ID */
            Call = FindCallByCallHandle(CallHandle);
            if (Call == NULL) {           
                /* Nix gefunden ? Fehler */
                goto D3N_CCBS_REQ_ERROR;
            }                                                 
            /* die Call Linkage ID nur merken, wird beim nächsten ALERTING oder DISCONNECT mit rausgesandt */
            /* *keine* FACILITY Message abschicken */
            FacilityData->params.ccbs.CallLinkageID = CCBSInfo->CCBSCallLinkageID;
            Call->CallInfoRetainAvailable = 1;
            Call->FacilityData = FacilityData;
            //p += ASN1_CodeInteger(p, (unsigned long)CCBSInfo->CCBSCallLinkageID, ASN1_INTEGER);
            /* Timer werden bei absenden der Nachricht gestartet */
            break;
        }    
        case CCBS_OP_EraseCallLinkageID: {
            D3N_FacilityData_t *InfoRetain;
            TRC(DL_TRC, ("D3N_CCBS_Req: CCBS_OP_EraseCallLinkageID\n") );
            /* Call Linkage ID */
            p += ASN1_CodeInteger(p, (unsigned long)CCBSInfo->CCBSCallLinkageID, ASN1_INTEGER);
            /* den zur Call Linkage ID zugehörigen Vorgang suchen */
            InfoRetain = D3N_FindFacilityDataByCallLinkageID(Controller, CCBSInfo->CCBSCallLinkageID);
            if (InfoRetain == NULL) goto D3N_CCBS_REQ_ERROR;
            FreeFacilityData(InfoRetain);
            break;
        }    
        case CCBS_OP_CcbsRequest:
            TRC(DL_TRC, ("D3N_CCBS_Req: CCBS_OP_CcbsRequest\n") );
            *(p++) = ASN1_SEQUENCE | ASN1_CONSTRUCTED;
            ArgumentLength = p++; /* hier muß später die richtige Größe eingetragen werden */
    
            /* Recallmode */
            p += ASN1_CodeInteger(p, (unsigned long)CCBSInfo->CCBSRecallMode, ASN1_ENUMERATED);
            /* CCBS Reference */
            p += ASN1_CodeInteger(p, (unsigned long)CCBSInfo->CD[0].CCBSReference, ASN1_INTEGER);
            /* Längenberechnung */
            p += D3N_FAC_InsertLength(ArgumentLength, p);
            break;
    
        case CCBS_OP_CcbsDeactivate:
            TRC(DL_TRC, ("D3N_CCBS_Req: CCBS_OP_CcbsDeactivate\n") );
            /* keine Parameter */
            break;
            
        case CCBS_OP_CcbsInterrogate: {
            unsigned char *CallDetailsSize, *CallInfoSize;
            unsigned char CallInfoBuf[165];
            unsigned char *r;
            unsigned CDlen;
            
            TRC(DL_TRC, ("D3N_CCBS_Req: CCBS_OP_CcbsInterrogate\n") );
            *(p++) = ASN1_SEQUENCE | ASN1_CONSTRUCTED;
            ArgumentLength = p++; /* hier muß später die richtige Größe eingetragen werden */
            /* Recall Mode */
            p += ASN1_CodeInteger(p, (unsigned long)CCBSInfo->CCBSRecallMode, ASN1_ENUMERATED);
            /* Call Details OPTIONAL */
            if (CCBSInfo->CDcount > 0) {
                *(p++) = ASN1_SEQUENCE | ASN1_CONSTRUCTED;
                CallDetailsSize = p++; /* hier muß später die richtige Größe eingetragen werden */
        
                for (u = 0; u < CCBSInfo->CDcount; u++) {
                    r = CallInfoBuf;
                    /* Call Information */
                    *(r++) = ASN1_SEQUENCE | ASN1_CONSTRUCTED;
                    CallInfoSize = r++; /* hier muß später die richtige Größe eingetragen werden */
                    /* Address of B */
                    r += ADDR_ConvertFacilityPartyNumberAndSubaddress(CCBSInfo->CD[u].FacilityPartyNumberOfB,
                                            CCBSInfo->CD[u].FacilityPartySubaddressOfB, r);
                    /* Q.931 Info Element */
                    r += PackQ931InfoElement(r, &CCBSInfo->CD[u]);
                    /* CCBS Reference */
                    r += ASN1_CodeInteger(r, (unsigned long)CCBSInfo->CD[u].CCBSReference, ASN1_INTEGER);
                    /* Subaddress of A OPTIONAL */
                    if (CCBSInfo->CD[u].InitiatorPartySubaddressOfA[0] != 0)
                        r += ADDR_ConvertCalledPartySubaddress(CCBSInfo->CD[u].InitiatorPartySubaddressOfA, r);
    
                    /* Längenprüfung */
                    r += D3N_FAC_InsertLength(CallInfoSize, r);
                    CDlen = r - CallInfoBuf;
                    if (CDlen + p - (CallDetailsSize + 1) > CCBS_MAX_CALL_DETALS_SIZE) {
                        TRC(DL_TRC, ("CFInterrogationDiversion:  Liste(%u) überschreitet maximale Größe(%u) Anzahl bisher kodierter CallInfos(%u)\n",
                                        CDlen + p - (CallDetailsSize + 1), CCBS_MAX_CALL_DETALS_SIZE, u) );
                        break; /* Listengröße würde überschritten, also raus */
                    }
                    memcpy(p, CallInfoBuf, CDlen); /* in den Zielbuffer umkopieren */
                    p += CDlen; /* Zielpointer erhöhen */
                }                                                
                p += D3N_FAC_InsertLength(CallDetailsSize, p);
            }                                                   
            p += D3N_FAC_InsertLength(ArgumentLength, p);
            break;
        }
        case CCBS_OP_CcbsErase:
            TRC(DL_TRC, ("D3N_CCBS_Req: CCBS_OP_CcbsErase\n") );
            *(p++) = ASN1_SEQUENCE | ASN1_CONSTRUCTED;
            ArgumentLength = p++; /* hier muß später die richtige Größe eingetragen werden */
    
            /* Recallmode */
            p += ASN1_CodeInteger(p, (unsigned long)CCBSInfo->CCBSRecallMode, ASN1_ENUMERATED);
            /* CCBS Reference */
            p += ASN1_CodeInteger(p, (unsigned long)CCBSInfo->CD[0].CCBSReference, ASN1_INTEGER);
            /* Address of B */
            p += ADDR_ConvertFacilityPartyNumberAndSubaddress(CCBSInfo->CD[0].FacilityPartyNumberOfB,
                                    CCBSInfo->CD[0].FacilityPartySubaddressOfB, p);
            /* Q.931 Info Element */
            p += PackQ931InfoElement(p, &CCBSInfo->CD[0]);
            /* Erase Reason */
            p += ASN1_CodeInteger(p, (unsigned long)CCBSInfo->CCBSEraseReason, ASN1_ENUMERATED);
            
            /* Längenberechnung */
            p += D3N_FAC_InsertLength(ArgumentLength, p);
            break;
            
        case CCBS_OP_CcbsRemoteUserFree:
            TRC(DL_TRC, ("D3N_CCBS_Req: CCBS_OP_CcbsRemoteUserFree\n") );
            *(p++) = ASN1_SEQUENCE | ASN1_CONSTRUCTED;
            ArgumentLength = p++; /* hier muß später die richtige Größe eingetragen werden */
    
            /* Recallmode */
            p += ASN1_CodeInteger(p, (unsigned long)CCBSInfo->CCBSRecallMode, ASN1_ENUMERATED);
            /* CCBS Reference */
            p += ASN1_CodeInteger(p, (unsigned long)CCBSInfo->CD[0].CCBSReference, ASN1_INTEGER);
            /* Address of B */
            p += ADDR_ConvertFacilityPartyNumberAndSubaddress(CCBSInfo->CD[0].FacilityPartyNumberOfB,
                                    CCBSInfo->CD[0].FacilityPartySubaddressOfB, p);
            /* Q.931 Info Element */
    /* TODO: eventuell weitere Info Elemente hier reinkodieren */
            p += PackQ931InfoElement(p, &CCBSInfo->CD[0]);
            
            /* Längenberechnung */
            p += D3N_FAC_InsertLength(ArgumentLength, p);
            break;
            
        case CCBS_OP_CcbsFree:
            TRC(DL_TRC, ("D3N_CCBS_Req: CCBS_OP_CcbsFree\n") );
            *(p++) = ASN1_SEQUENCE | ASN1_CONSTRUCTED;
            ArgumentLength = p++; /* hier muß später die richtige Größe eingetragen werden */
    
            /* Recallmode */
            p += ASN1_CodeInteger(p, (unsigned long)CCBSInfo->CCBSRecallMode, ASN1_ENUMERATED);
            /* CCBS Reference */
            p += ASN1_CodeInteger(p, (unsigned long)CCBSInfo->CD[0].CCBSReference, ASN1_INTEGER);
            /* Address of B */
            p += ADDR_ConvertFacilityPartyNumberAndSubaddress(CCBSInfo->CD[0].FacilityPartyNumberOfB,
                                    CCBSInfo->CD[0].FacilityPartySubaddressOfB, p);
            /* Q.931 Info Element */
    /* TODO: eventuell weitere Info Elemente hier reinkodieren */
            p += PackQ931InfoElement(p, &CCBSInfo->CD[0]);
            
            /* Längenberechnung */
            p += D3N_FAC_InsertLength(ArgumentLength, p);
            break;
            
        case CCBS_OP_CcbsStatusRequest:
            TRC(DL_TRC, ("D3N_CCBS_Req: CCBS_OP_CcbsStatusRequest\n") );
            *(p++) = ASN1_SEQUENCE | ASN1_CONSTRUCTED;
            ArgumentLength = p++; /* hier muß später die richtige Größe eingetragen werden */
    
            /* Recallmode */
            p += ASN1_CodeInteger(p, (unsigned long)CCBSInfo->CCBSRecallMode, ASN1_ENUMERATED);
            /* CCBS Reference */
            p += ASN1_CodeInteger(p, (unsigned long)CCBSInfo->CD[0].CCBSReference, ASN1_INTEGER);
            /* Q.931 Info Element */
    /* TODO: eventuell weitere Info Elemente hier reinkodieren */
            p += PackQ931InfoElement(p, &CCBSInfo->CD[0]);
            
            /* Längenberechnung */
            p += D3N_FAC_InsertLength(ArgumentLength, p);

            /* Timer starten damit die FacilityDaten im Fehlerfalle irgendwann gelöscht werden */
            D3N_TimerStart_Ex(&FacilityData->TimerData, TSupplService, FacilityData);
            break;
            
        case CCBS_OP_CcbsStopAlerting:
            TRC(DL_TRC, ("D3N_CCBS_Req: CCBS_OP_CcbsStopAlerting\n") );
            /* CCBS Reference */
            p += ASN1_CodeInteger(p, (unsigned long)CCBSInfo->CD[0].CCBSReference, ASN1_INTEGER);
            break;
    
        case CCBS_OP_CcbsCall:
        default:
            TRC(DL_ERR, ("D3N_CCBS_Req: unbekannte Operation(%u)\n", CCBSInfo->Operation) );
            goto D3N_CCBS_REQ_ERROR;
        }
    }
    switch (ComponentType) {
    case D3N_FAC_InvokeComponent:
        CodeComponentLength(d3msgdata->FAC, p);
        TRC(DL_TRC, ("D3N_CCBS_SendInvoke: InvokeID(%d) Operation(%u) d2handle(%u) CallReference(0x%02x)\n", 
                    FacilityData->InvokeID, FacilityData->Operation, FacilityData->d2handle, FacilityData->CallReference) );
        break;
    case D3N_FAC_ReturnResultComponent:
        CodeReturnResultComponentLength(d3msgdata->FAC, p);
        TRC(DL_TRC, ("D3N_CCBS_SendReturnResult: InvokeID(%d) Operation(%u) d2handle(%u) CallReference(0x%02x)\n", 
                    FacilityData->InvokeID, FacilityData->Operation, FacilityData->d2handle, FacilityData->CallReference) );
        break;
    case D3N_FAC_ReturnErrorComponent:
        CodeComponentLength(d3msgdata->FAC, p);
        TRC(DL_TRC, ("D3N_CCBS_SendReturnError: InvokeID(%d) Operation(%u) d2handle(%u) CallReference(0x%02x) Error(%u)\n", 
                    FacilityData->InvokeID, FacilityData->Operation, FacilityData->d2handle, FacilityData->CallReference, CCBSInfo->SuppServReason & 0xFF) );
        break;
    default:
        break;
    }        
    if (CCBSInfo->Operation != CCBS_OP_CallInfoRetain) {
        /* Ausnahme, Call Info Retain wird mit dem nächsten ALERTING oder DISCONNECT mitgesandt */
        Send_D3N_MSG_FACILITY(FacilityData->CallReference, FacilityData->d2handle, d3msgdata);
    }
    free_d3msgdata(d3msgdata);
    if (DeleteFacilityData == 1) {
        FreeFacilityData(FacilityData);
    }
    return 0;
    
D3N_CCBS_REQ_ERROR:
    TRC(DL_ERR, ("D3N_CCBS_Req: D3N_CCBS_REQ_ERROR\n") );
    if (d3msgdata != NULL)
        free_d3msgdata(d3msgdata);
    if (FacilityData != NULL)
        FreeFacilityData(FacilityData); /* im Fehlerfalle die gerade belegte Datenstruktur wegwerfen */
    return 1;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void D3N_CCBS_CodeCallInfoRetain(unsigned CallLinkageID, int InvokeID, unsigned char *FAC)
{
    unsigned char *p;
    
    if (FAC == NULL) return;

    p = CodeInvokeComponentHeader(FAC, InvokeID, D3N_FAC_CCBS, CCBS_OP_CallInfoRetain);    
    p += ASN1_CodeInteger(p, CallLinkageID, ASN1_INTEGER);
    CodeComponentLength(FAC, p);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#endif /* #if defined (CCBS_NT) */

