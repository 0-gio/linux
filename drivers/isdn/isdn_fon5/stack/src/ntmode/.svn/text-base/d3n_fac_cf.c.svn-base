
#include "debug.h"
#include "asn1.h"
#include "address.h"
#include "d3n_facility.h"
#include "d3n_fac_cf.h"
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
#if defined (CF_NT)

#define CF_MAX_SERVED_USER_NUMBER_LIST_SIZE     (IE_FAC_LEN - 22)
#define CF_MAX_INT_RESULT_LIST_SIZE             (IE_FAC_LEN - 22)

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
D3N_Error D3N_CF_HandleInvoke(D3N_ControllerData_t *ControllerData, D3N_MSGDATA *d3msgdata __attribute__((unused)), D3N_CallData_t *Call, D3N_FacilityData_t *FacilityData, BYTE *Argument, BYTE *Ende)
{
    D3_SupplServiceSETUP_INFO *SupplServSetupInfo;
    unsigned char *p;
    PLCI    plci;
                 
    plci = D3_MAX_PLCI + D3N_GlobalData.FirstNtControllerOffset + ControllerData->ControllerNumber;
    SupplServSetupInfo = D3N_FAC_AllocSupplServiceSetupInfo(TypCF);
    if (SupplServSetupInfo == NULL) {
        return D3NERR_facility_error;
    }       
    switch (FacilityData->Operation) {
    case CF_OP_InterrogateServedUserNumbers:
        /* Abfrage der umgeleiteten Nummern */
        TRC(DL_TRC, ("CF_OP_InterrogateServedUserNumbers\n") );
        /* kein Argument vorhanden */
        break;

    case CF_OP_InterrogationDiversion:        
        /* Detaillierte Abfrage */
        TRC(DL_TRC, ("CF_OP_InterrogationDiversion\n") );
        p = ASN1_Value(Argument); /* Argument ist eine Sequence */
        if (p == 0) return D3NERR_facility_error;
        /* Procedure */
        SupplServSetupInfo->SupplServiceInfo.CFInfo.TypeOfCallForwarding = (int)ASN1_DecodeInteger(ASN1_Value(p), ASN1_Len(p));
        TRC(DL_TRC, ("Procedure %u\n", SupplServSetupInfo->SupplServiceInfo.CFInfo.TypeOfCallForwarding) );
        p = ASN1_Next(p);
        if (p == 0) return D3NERR_facility_error;
        /* BasicService */
        SupplServSetupInfo->SupplServiceInfo.CFInfo.BasicService = (int)ASN1_DecodeInteger(ASN1_Value(p), ASN1_Len(p));
        TRC(DL_TRC, ("BasicService %u\n", SupplServSetupInfo->SupplServiceInfo.CFInfo.BasicService) );
        p = ASN1_Next(p);
        if (p == 0) return D3NERR_facility_error;
        /* ServedUserNr */
        if (*p == ASN1_NULL) {
            break;
        }         
        /* dann ist es eine Partynumber */
        ADDR_ConvertPartyNumber(p, SupplServSetupInfo->SupplServiceInfo.CFInfo.ServedUserNumber);
        break;

    case CF_OP_ActivationDiversion:
        TRC(DL_TRC, ("CF_OP_ActivationDiversion\n") );
        p = ASN1_Value(Argument); /* Argument ist eine Sequence */
        if (p == 0) return D3NERR_facility_error;
        /* Procedure */
        SupplServSetupInfo->SupplServiceInfo.CFInfo.TypeOfCallForwarding = (int)ASN1_DecodeInteger(ASN1_Value(p), ASN1_Len(p));
        TRC(DL_TRC, ("Procedure %u\n", SupplServSetupInfo->SupplServiceInfo.CFInfo.TypeOfCallForwarding) );
        p = ASN1_Next(p);
        if (p == 0) return D3NERR_facility_error;
        /* BasicService */
        SupplServSetupInfo->SupplServiceInfo.CFInfo.BasicService = (int)ASN1_DecodeInteger(ASN1_Value(p), ASN1_Len(p));
        TRC(DL_TRC, ("BasicService %u\n", SupplServSetupInfo->SupplServiceInfo.CFInfo.BasicService) );
        p = ASN1_Next(p);
        if (p == 0) return D3NERR_facility_error;
        /* ForwardedToAddress */
        ADDR_ConvertAddress(p, SupplServSetupInfo->SupplServiceInfo.CFInfo.ForwardedToNumber, 
                               SupplServSetupInfo->SupplServiceInfo.CFInfo.ForwardedToSubaddress); 
        p = ASN1_Next(p);
        if (p == 0) return D3NERR_facility_error;
        /* ServedUserNr */
        if (*p == ASN1_NULL) {
            break;
        }         
        /* dann ist es eine Partynumber */
        ADDR_ConvertPartyNumber(p, SupplServSetupInfo->SupplServiceInfo.CFInfo.ServedUserNumber);
        break;

    case CF_OP_DeactivationDiversion:
        TRC(DL_TRC, ("CF_OP_DeactivationDiversion\n") );
        p = ASN1_Value(Argument); /* Argument ist eine Sequence */
        if (p == 0) return D3NERR_facility_error;
        /* Procedure */
        SupplServSetupInfo->SupplServiceInfo.CFInfo.TypeOfCallForwarding = (int)ASN1_DecodeInteger(ASN1_Value(p), ASN1_Len(p));
        TRC(DL_TRC, ("Procedure %u\n", SupplServSetupInfo->SupplServiceInfo.CFInfo.TypeOfCallForwarding) );
        p = ASN1_Next(p);
        if (p == 0) return D3NERR_facility_error;
        /* BasicService */
        SupplServSetupInfo->SupplServiceInfo.CFInfo.BasicService = (int)ASN1_DecodeInteger(ASN1_Value(p), ASN1_Len(p));
        TRC(DL_TRC, ("BasicService %u\n", SupplServSetupInfo->SupplServiceInfo.CFInfo.BasicService) );
        p = ASN1_Next(p);
        if (p == 0) return D3NERR_facility_error;
        /* ServedUserNr */
        if (*p == ASN1_NULL) {
            break;
        }         
        /* dann ist es eine Partynumber */
        ADDR_ConvertPartyNumber(p, SupplServSetupInfo->SupplServiceInfo.CFInfo.ServedUserNumber);
        break;

    case CF_OP_CallDeflection:
        TRC(DL_TRC, ("CF_OP_CallDeflection\n") );
        if ((Call == NULL) || (Call->GlobalCall == NULL)) {
            return D3NERR_facility_error;
        }                        
        if ((Call->state == CSN_09_incoming_call_proceeding) && (Call->GlobalCall->state == CSN_07_call_received)) {
            D3N_CF_SendReturnError(FacilityData, CF_ERR_IncomingCallAccepted);
            return D3NERR_facility_error;
        }
        /* Call Deflection muß über eine Individual Call Struktur hereinkommen */
        plci = D3N_FindPlciByCallHandle(Call->GlobalCall->CallHandle);
        if (plci == NO_PLCI) {
            return D3NERR_facility_error;
        }
        p = ASN1_Value(Argument); /* Argument ist eine Sequence */
        if (p == 0) {
            return D3NERR_facility_error;
        }
        /* DeflectionAddress */
        ADDR_ConvertAddress(p, SupplServSetupInfo->SupplServiceInfo.CFInfo.ForwardedToNumber, 
                               SupplServSetupInfo->SupplServiceInfo.CFInfo.ForwardedToSubaddress); 
        p = ASN1_Next(p);
        if (p == 0) {
            return D3NERR_facility_error;
        }
        /* PresentationAllowedIndicator OPTIONAL */
        if (p >= Ende) break; /* nicht vorhanden */
        SupplServSetupInfo->SupplServiceInfo.CFInfo.PresentationAllowed = *(ASN1_Value(p));
        break;  
        
    case CF_OP_DivertingLegInformation1:
    case CF_OP_DivertingLegInformation2:
    case CF_OP_DivertingLegInformation3:
    	/* Wird (bisher) nicht weiterverarbeitet. Error zurückliefern, FacilityDaten werden dann verworfen */
        return D3NERR_facility_error;

    default:
        TRC(DL_ERR, ("Unbekannte (oder nicht implementierte) CF Operation (Invoke) %u !!\n", FacilityData->Operation) );
        D3N_CF_SendReturnError(FacilityData, D3N_FAC_notAvailable);
        if (SupplServSetupInfo != NULL)
            MEM_SubFree(NULL, SupplServSetupInfo);
        return D3NERR_facility_error;
    }
    /* Standardbehandlung für alle CF Operations */
    SupplServSetupInfo->SupplServiceTyp = TypCF;
    SupplServSetupInfo->SupplServiceInfo.CFInfo.Operation = (enum _CFOperations)FacilityData->Operation;
    SupplServSetupInfo->SupplServiceInfo.CFInfo.FacilityHandle = (_cdword)((_cdword)(FacilityData->InvokeID & 0x0000FFFF) | ((_cdword)FacilityData->d2handle << 16UL));
    /* Timer starten und CAPI benachrichtigen */
    D3N_TimerStart_Ex(&FacilityData->TimerData, TCallForwarding, FacilityData);
                                         
    CAPI_DEnqueue32(SUPPLSERVICE_IND, plci, QUEUE_Ptr2Param(SupplServSetupInfo), D3N_ChanId + ControllerData->ControllerNumber);
    return D3NERR_ok;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void D3N_CF_HandleReject(D3N_ControllerData_t *ControllerData __attribute__((unused)), D3N_MSGDATA *d3msgdata __attribute__((unused)), D3N_CallData_t *Call __attribute__((unused)), D3N_FacilityData_t *FacilityData, unsigned ProblemType __attribute__((unused)), unsigned ProblemValue __attribute__((unused)))
{
    switch (FacilityData->Operation) {
    case CF_OP_InterrogateServedUserNumbers:
    case CF_OP_InterrogationDiversion:        
    case CF_OP_ActivationDiversion:
    case CF_OP_DeactivationDiversion:
    case CF_OP_CallDeflection:
    default:
        TRC(DL_ERR, ("CF Reject Operation %u\n", FacilityData->Operation) );
        break;
    }
    FreeFacilityData(FacilityData);
}
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void D3N_CF_SendReturnError(D3N_FacilityData_t *FacilityData, unsigned ErrorValue)
{
    unsigned char *p;
    D3N_MSGDATA *d3msgdata = alloc_d3msgdata();

    TRC(DL_TRC, ("D3N_CF_SendReturnError: InvokeID(%d) Operation(%u) d2handle(%u) CallReference(0x%02x) SupplService(%u) ErrorValue(%u)\n", 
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
void D3N_CF_HandleTimer(D3N_FacilityData_t *FacilityData)
{
    assert(FacilityData != 0);
    if (FacilityData == NULL) return;
    TRC(DL_TRC, ("D3N_CF_HandleTimer: SupplService(%s) Operation(%u) InvokeID(%d)\n", 
                  Name_D3N_SupplServices_t_(FacilityData->SupplService), FacilityData->Operation, FacilityData->InvokeID) );
    D3N_CF_SendReturnError(FacilityData, D3N_FAC_notAvailable);
    FreeFacilityData(FacilityData);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int D3N_CF_Req(unsigned Controller, D3_CFINFO *CFInfo, unsigned CallHandle)
{
    D3N_FacilityData_t *FacilityData = 0;
    D3N_MSGDATA *d3msgdata;
    unsigned char *p;
    unsigned    u;
    D3N_FAC_ComponentType_t ComponentType = D3N_FAC_InvalidComponent;

    TRC(DL_TRC, ("D3N_CF_Req: CFInfo(%p) CallHandle(%u) Reason(0x%04x)\n", CFInfo, CallHandle, CFInfo->SuppServReason) );
    assert(CFInfo != NULL);
    if (CFInfo == NULL) return 1;
    
    d3msgdata = alloc_d3msgdata();
    if (d3msgdata == NULL) return 1;

    switch (CFInfo->Operation) {
    /* Resturn Result */
    case CF_OP_CallDeflection:
        if (CFInfo->SuppServReason == 0)
            ComponentType = D3N_FAC_ReturnResultComponent;
        else
            ComponentType = D3N_FAC_ReturnErrorComponent;
        
        FacilityData = D3N_FindFacilityDataByOperationAndCallHandle(D3N_FAC_CF, CF_OP_CallDeflection, CallHandle);
        if (FacilityData == NULL) {
            TRC(DL_ERR, ("D3N_CF_Req: FacilityDaten wurden nicht gefunden  CallHandle(%u) InvokeID(%d)\n", 
                                CallHandle, (int)CFInfo->FacilityHandle) );
            goto D3N_CF_REQ_ERROR;
        }
        break;          
        
    /* Resturn Result */    
    case CF_OP_ActivationDiversion:
    case CF_OP_DeactivationDiversion:
    case CF_OP_InterrogationDiversion:
    case CF_OP_InterrogateServedUserNumbers:
    case CF_OP_CallRerouteing:
        if (CFInfo->SuppServReason == 0)
            ComponentType = D3N_FAC_ReturnResultComponent;
        else
            ComponentType = D3N_FAC_ReturnErrorComponent;
        /* SvenT: Der Controller passte leider nicht ins Handel, daher 'restaurieren' */
        FacilityData = D3N_FindFacilityDataByInvokeIDAndD2Handle((int)((short)(CFInfo->FacilityHandle & 0x0000FFFF)),
                                                                 (int)(D2L_BUILD_HANDLE(Controller, ((CFInfo->FacilityHandle >> 16) & 0x0000FFFF))));
        if (FacilityData == NULL) {
            TRC(DL_ERR, ("D3N_CF_Req: FacilityDaten wurden nicht gefunden  InvokeID(%d) D2Handle(%u)\n", 
                                                        (int)((short)(CFInfo->FacilityHandle & 0x0000FFFF)),
                                                        (int)(D2L_BUILD_HANDLE(Controller, ((CFInfo->FacilityHandle >> 16) & 0x0000FFFF)))));
            goto D3N_CF_REQ_ERROR;
        }
        break;

    /* Invoke */
    case CF_OP_ActivationStatusNotificationDiversion:
    case CF_OP_DeactivationStatusNotificationDiversion:
    case CF_OP_DiversionInformation:
    case CF_OP_DivertingLegInformation1:
    case CF_OP_DivertingLegInformation2:
    case CF_OP_DivertingLegInformation3:
        ComponentType = D3N_FAC_InvokeComponent;
        /* Invoke, FacilityDaten neu belegen */
        FacilityData = AllocFacilityData(&D3N_GlobalData.ControllerData[Controller], D3N_NextInvokeID());
        if (FacilityData == 0) {
            TRC(DL_ERR, ("D3N_CF_Req: AllocFacilityData fehlgeschlagen\n") );
            goto D3N_CF_REQ_ERROR;
        }
        FacilityData->SupplService = FAC_CF;
        FacilityData->Operation = CFInfo->Operation;
        FacilityData->d2handle = EncodeBroadcastD2handle(Controller);
        break;
        
    default:
        TRC(DL_ERR, ("D3N_CF_Req: unbekannte CF Operation(%u)\n", CFInfo->Operation) );
        goto D3N_CF_REQ_ERROR;
    }
    TRC(DL_TRC, ("D3N_CF_Req: InvokeID(%d) Operation(%u) d2handle(%u) CallReference(0x%02x)\n", 
                    FacilityData->InvokeID, FacilityData->Operation, FacilityData->d2handle, FacilityData->CallReference) );

    switch (ComponentType) {
    case D3N_FAC_InvokeComponent:
        p = CodeInvokeComponentHeader(d3msgdata->FAC, FacilityData->InvokeID, D3N_FAC_CF, FacilityData->Operation);
        break;
    case D3N_FAC_ReturnResultComponent:
        p = CodeReturnResultComponentHeader(d3msgdata->FAC, FacilityData->InvokeID, D3N_FAC_CF, FacilityData->Operation);
        break;
    case D3N_FAC_ReturnErrorComponent:
        p = CodeReturnErrorComponentHeader(d3msgdata->FAC, FacilityData->InvokeID, D3N_FAC_CF, CFInfo->SuppServReason & 0xFF);
        break;
    default:
        TRC(DL_ERR, ("D3N_CF_Req: unbekannter/unbehandelter Component Type (%s)\n", 
                                                    Name_D3N_FAC_ComponentType_t_(CFInfo->Operation)) );
        goto D3N_CF_REQ_ERROR;
    }
    
    if ((ComponentType == D3N_FAC_InvokeComponent) || (ComponentType == D3N_FAC_ReturnResultComponent)) {
        switch (CFInfo->Operation) {
        case CFInterrogateServedUserNumbers: {
            unsigned char   *ServedUserNumberListSize;
            unsigned        pn_len;
            unsigned char   pnbuf[30];        
            
            TRC(DL_TRC, ("CFInterrogateServedUserNumbers:  ServedUserNumberCount(%u)\n",
                                                        CFInfo->ServedUserNumberCount) );
            *(p++) = ASN1_SET | ASN1_CONSTRUCTED;
            ServedUserNumberListSize = p++; /* hier muß später die richtige Größe eingetragen werden */
    
            if (CFInfo->ServedUserNumberList != NULL) {
                for (u = 0; u < (unsigned)CFInfo->ServedUserNumberCount; u++) {
                    /* zuerst in temporären Buffer kopieren */
                    pn_len = ADDR_ConvertFacilityPartyNumber(CFInfo->ServedUserNumberList[u].ServedUserNumber, pnbuf);
                    /* dann Gesamtlänge prüfen */
                    if ( (p + pn_len - (ServedUserNumberListSize + 1)) > CF_MAX_SERVED_USER_NUMBER_LIST_SIZE) {
                        TRC(DL_TRC, ("CFInterrogateServedUserNumbers:  Liste(%u) überschreitet maximale Größe(%u) Anzahl bisher kodierter Nummern(%u)\n",
                                        (p + pn_len) - (ServedUserNumberListSize + 1), CF_MAX_SERVED_USER_NUMBER_LIST_SIZE, u) );
                        break; /* Listengröße würde überschritten, also raus */
                    }               
                    memcpy(p, pnbuf, pn_len); /* in den Zielbuffer umkopieren */
                    p += pn_len; /* Zielpointer erhöhen */
                }
            }
            p += D3N_FAC_InsertLength(ServedUserNumberListSize, p);
            TRC(DL_TRC, ("CFInterrogateServedUserNumbers: ServedUserNumberListSize(%u)\n", *ServedUserNumberListSize) );
            break;
        }
        case CFInterrogationDiversion: {
            unsigned char *IntResultListSize, *IntResultSize;
            unsigned char IntResultBuf[95];
            unsigned char *r;
            unsigned IntResultlen;
            
            TRC(DL_TRC, ("D3N_CF_Req: CFInterrogationDiversion\n") );
            *(p++) = ASN1_SET | ASN1_CONSTRUCTED;
            IntResultListSize = p++; /* hier muß später die richtige Größe eingetragen werden */
    
            if (CFInfo->IntResult != NULL) {
                for (u = 0; u < (unsigned)CFInfo->IntResultCount; u++) {
                    r = IntResultBuf;
                    *(r++) = ASN1_SEQUENCE | ASN1_CONSTRUCTED;
                    IntResultSize = r++; /* hier muß später die richtige Größe eingetragen werden */
                    /* ServedUserNumber */
                    if (CFInfo->IntResult[u].ServedUserNumber[0] == 0) {
                        *(r++) = ASN1_NULL | ASN1_PRIMITIVE;
                        *(r++) = 0; /* Länge Null */
                    } else {
                        r += ADDR_ConvertFacilityPartyNumber(CFInfo->IntResult[u].ServedUserNumber, r);
                    }
                    /* Basic Service */
                    r += ASN1_CodeInteger(r, (unsigned long)CFInfo->IntResult[u].BasicService, ASN1_ENUMERATED);
                    /* Procedure */
                    r += ASN1_CodeInteger(r, (unsigned long)CFInfo->IntResult[u].Procedure, ASN1_ENUMERATED);
                    /* Forwarded to address */
                    r += ADDR_ConvertFacilityPartyNumberAndSubaddress(CFInfo->IntResult[u].ForwardedToNumber,
                                            CFInfo->IntResult[u].ForwardedToSubaddress, r);
                    /* Längenprüfung */
                    r += D3N_FAC_InsertLength(IntResultSize, r);
                    IntResultlen = r - IntResultBuf;
                    if (IntResultlen + p - (IntResultListSize + 1) > CF_MAX_INT_RESULT_LIST_SIZE) {
                        TRC(DL_TRC, ("CFInterrogationDiversion:  Liste(%u) überschreitet maximale Größe(%u) Anzahl bisher kodierter IntResults(%u)\n",
                                        IntResultlen + p - (IntResultListSize + 1), CF_MAX_INT_RESULT_LIST_SIZE, u) );
                        break; /* Listengröße würde überschritten, also raus */
                    }
                    memcpy(p, IntResultBuf, IntResultlen); /* in den Zielbuffer umkopieren */
                    p += IntResultlen; /* Zielpointer erhöhen */
                }
            }
            p += D3N_FAC_InsertLength(IntResultListSize, p);
            break;
        }
        case CFActivationDiversion:
            TRC(DL_TRC, ("D3N_CF_Req: CFActivationDiversion\n") );
            break;
    
        case CFDeactivationDiversion:
            TRC(DL_TRC, ("D3N_CF_Req: CFDeactivationDiversion\n") );
            break;
    
        case CFCallDeflection:
            TRC(DL_TRC, ("D3N_CF_Req: CFCallDeflection\n") );
            break;       
            
        case CFActivationStatusNotificationDiv: {
            unsigned char *ArgumentLength;
            
            TRC(DL_TRC, ("D3N_CF_Req: CFActivationStatusNotificationDiv\n") );
            *(p++) = ASN1_SEQUENCE | ASN1_CONSTRUCTED;
            ArgumentLength = p++; /* hier muß später die richtige Größe eingetragen werden */
    
            /* Procedure */
            p += ASN1_CodeInteger(p, (unsigned long)CFInfo->Procedure, ASN1_ENUMERATED);
            /* Basic Service */
            p += ASN1_CodeInteger(p, (unsigned long)CFInfo->BasicService, ASN1_ENUMERATED);
            /* Forwarded to address */
            p += ADDR_ConvertFacilityPartyNumberAndSubaddress(CFInfo->ForwardedToNumber,
                                    CFInfo->ForwardedToSubaddress, p);
            /* ServedUserNumber */
            if (CFInfo->ServedUserNumber[0] == 0) {
                *(p++) = ASN1_NULL | ASN1_PRIMITIVE;
                *(p++) = 0; /* Länge Null */
            } else {
                p += ADDR_ConvertFacilityPartyNumber(CFInfo->ServedUserNumber, p);
            }
            /* Längenprüfung */
            p += D3N_FAC_InsertLength(ArgumentLength, p);
            break;
        }
        case CFDeactivationStatusNotificationDiv: {
            unsigned char *ArgumentLength;
            
            TRC(DL_TRC, ("D3N_CF_Req: CFDeactivationStatusNotificationDiv\n") );
            *(p++) = ASN1_SEQUENCE | ASN1_CONSTRUCTED;
            ArgumentLength = p++; /* hier muß später die richtige Größe eingetragen werden */
    
            /* Procedure */
            p += ASN1_CodeInteger(p, (unsigned long)CFInfo->Procedure, ASN1_ENUMERATED);
            /* Basic Service */
            p += ASN1_CodeInteger(p, (unsigned long)CFInfo->BasicService, ASN1_ENUMERATED);
            /* ServedUserNumber */
            if (CFInfo->ServedUserNumber[0] == 0) {
                *(p++) = ASN1_NULL | ASN1_PRIMITIVE;
                *(p++) = 0; /* Länge Null */
            } else {
                p += ADDR_ConvertFacilityPartyNumber(CFInfo->ServedUserNumber, p);
            }
            /* Längenprüfung */
            *ArgumentLength = p - (ArgumentLength + 1);
            break;
        }
        case CFDiversionInformation: {
            unsigned char *ArgumentLength;
            unsigned len;
            
            TRC(DL_TRC, ("D3N_CF_Req: CFDiversionInformation\n") );
            *(p++) = ASN1_SEQUENCE | ASN1_CONSTRUCTED;
            ArgumentLength = p++; /* hier muß später die richtige Größe eingetragen werden */
    
            /* Diversion Reason */
            p += ASN1_CodeInteger(p, (unsigned long)CFInfo->DiversionReason, ASN1_ENUMERATED);
            /* Basic Service */
            p += ASN1_CodeInteger(p, (unsigned long)CFInfo->BasicService, ASN1_ENUMERATED);
            /* ServedUserSubaddress OPTIONAL */
            if ( (len = ADDR_ConvertCalledPartySubaddress(CFInfo->ServedUserSubaddress, p)) != 0 ) {
                p += len;
            }
            /* Calling Address OPTIONAL explicit*/
            if ( (len = ADDR_GeneratePresentedAddressScreened(CFInfo->CallingNumber, CFInfo->CallingSubaddress, p + 2)) != 0 ) {
                p[0] = (BYTE)(ASN1_CONTEXTSPECIFIC | ASN1_CONSTRUCTED | 0);
                p[1] = (BYTE)len;
                p += len + 2;
            }
            /* Original Called Number OPTIONAL explicit*/
            if ( (len = ADDR_GeneratePresentedNumberUnscreened(CFInfo->OriginalCalledNumber, p + 2)) != 0 ) {
                p[0] = (BYTE)(ASN1_CONTEXTSPECIFIC | ASN1_CONSTRUCTED | 1);
                p[1] = (BYTE)len;
                p += len + 2;
            }
            /* Last Diverting Number OPTIONAL explicit*/
            if ( (len = ADDR_GeneratePresentedNumberUnscreened(CFInfo->LastDivertingNumber, p + 2)) != 0 ) {
                p[0] = (BYTE)(ASN1_CONTEXTSPECIFIC | ASN1_CONSTRUCTED | 2);
                p[1] = (BYTE)len;
                p += len + 2;
            }
            /* Last Diverting Reason OPTIONAL explicit */
            if ((CFInfo->LastDivertingNumber[0] != 0) || (CFInfo->LastDivertingReason != 0)) {
                len = ASN1_CodeInteger(p + 2, (unsigned long)CFInfo->LastDivertingReason, ASN1_ENUMERATED);
                p[0] = (BYTE)(ASN1_CONTEXTSPECIFIC | ASN1_CONSTRUCTED | 3);
                p[1] = (BYTE)len;
                p += len + 2;
            }
            /* User Info im CAPI nicht vorgesehen */
            
            /* Längenprüfung */
            p += D3N_FAC_InsertLength(ArgumentLength, p);
            
            if (CFInfo->CalledPartyNumber[0] != 0) {
                memcpy(&d3msgdata->CALLED[1], &CFInfo->CalledPartyNumber[0], CFInfo->CalledPartyNumber[0] + 1);
                d3msgdata->CALLED[0] = IET_CALLED_PARTY_NUMBER;
            }
            break;
        }
        default:
            TRC(DL_ERR, ("D3N_CF_Req: unbekannte/unbehandelte Operation(%u)\n", CFInfo->Operation) );
            goto D3N_CF_REQ_ERROR;
        }
    }
            
    switch (ComponentType) {
    case D3N_FAC_InvokeComponent:
        CodeComponentLength(d3msgdata->FAC, p);
        TRC(DL_TRC, ("D3N_CF_SendInvoke: InvokeID(%d) Operation(%u) d2handle(%u) CallReference(0x%02x)\n", 
                    FacilityData->InvokeID, FacilityData->Operation, FacilityData->d2handle, FacilityData->CallReference) );
        break;
    case D3N_FAC_ReturnResultComponent:
        CodeReturnResultComponentLength(d3msgdata->FAC, p);
        TRC(DL_TRC, ("D3N_CF_SendReturnResult: InvokeID(%d) Operation(%u) d2handle(%u) CallReference(0x%02x)\n", 
                    FacilityData->InvokeID, FacilityData->Operation, FacilityData->d2handle, FacilityData->CallReference) );
        break;
    case D3N_FAC_ReturnErrorComponent:
        CodeComponentLength(d3msgdata->FAC, p);
        TRC(DL_TRC, ("D3N_CF_SendReturnError: InvokeID(%d) Operation(%u) d2handle(%u) CallReference(0x%02x) Error(%u)\n", 
                    FacilityData->InvokeID, FacilityData->Operation, FacilityData->d2handle, FacilityData->CallReference, CFInfo->SuppServReason & 0xFF) );
        break;
    default:
        break;
    }    
    Send_D3N_MSG_FACILITY(FacilityData->CallReference, FacilityData->d2handle, d3msgdata);
    free_d3msgdata(d3msgdata);
    FreeFacilityData(FacilityData);
    return 0;
    
D3N_CF_REQ_ERROR:
    if (d3msgdata != NULL)
        free_d3msgdata(d3msgdata);
    if (FacilityData != NULL)
        FreeFacilityData(FacilityData); /* im Fehlerfalle die gerade belegte Datenstruktur wegwerfen */
    return 1;
}



/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#endif /* #if defined (CF_NT) */

