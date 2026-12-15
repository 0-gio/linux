/*--------------------------------------------------------------------------*\
    Modul : fac_mcid.c  created at  Fri 27-Aug-1999 12:34:52 by klinde
    $Id: fac_mcid.c 1.4 2005/02/03 14:06:26Z klinde Exp $
    $Log: fac_mcid.c $
    Revision 1.4  2005/02/03 14:06:26Z  klinde
    - KL: Facilities auf dem richtigen Controller nach oben melden
    Revision 1.3  2000/02/15 10:40:27Z  HJOrtmann
    - KL: sichere ASN1 Decodierung 
    Revision 1.2  1999/09/14 10:35:30Z  MPommerenke
    - MaPom/Klinde: MCID ergänzt
\*--------------------------------------------------------------------------*/

/*--- #include <memory.h> ---*/
#include "basetype.h"
#include "asn1.h"
#include "facility.h"
#include "d3data.h"
#include "d3_data.h"
#include "address.h"
#include "mem_sub.h"
#include "queues.h"
#include "lower.h"
#include "fac_mcid.h"

#if defined (MCID)

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void MCID_HandleRR(unsigned OperationValue, BYTE *p, int InvokeID) {

    D3_SupplServiceINFO *pSupplServInfo;
    D3_MCIDINFO          *pInfo;

    if ( (D3_FacRequestPending != FAC_MCID) || (D3_InvokeID != InvokeID) ) {
#       if defined(DEBUG)
        CA_PRINTF ("unexpected MCID_RR ");
#       endif
        return;
    }

    pSupplServInfo = (D3_SupplServiceINFO *)MEM_SubAlloc( NULL, sizeof(D3_SupplServiceINFO) );
    if (!pSupplServInfo) return;
    memset(pSupplServInfo, 0, sizeof(D3_SupplServiceINFO));
    pSupplServInfo->SupplServiceTyp = TypMCID;
    pInfo = &pSupplServInfo->SupplServiceInfo.MCIDInfo;
    pInfo->SuppServReason = 0;
    pInfo->ApplId = D3_FacApplId;
    pInfo->Operation = (enum _MCIDOperations)OperationValue;

    switch(OperationValue) {

    case MCIDRequest:
#       if defined(DEBUG)
        CA_PRINTF("MCID Activate\n");
#       endif
        break;
    default:
#       if !defined(NDEBUG)
        CA_PRINTF("Unbekannte MCID Operation value (RR) %u !!\n", OperationValue);
#       endif
        MEM_SubFree (0, pSupplServInfo);
        return;
    }
    CAPI_DEnqueue32(SUPPLSERVICE_IND, D3Data.plci, QUEUE_Ptr2Param(pSupplServInfo), D3_ChanId);
    D3_FacRequestPending = FAC_NOTHING;
    NOT_USED(p);
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void MCID_HandleError(unsigned ErrorValue) {

    D3_SupplServiceINFO *pSupplServInfo;
    D3_MCIDINFO         *pInfo;

    pSupplServInfo = (D3_SupplServiceINFO *)MEM_SubAlloc( NULL, sizeof(D3_SupplServiceINFO) );
    if (!pSupplServInfo) return;
    memset(pSupplServInfo, 0, sizeof(D3_SupplServiceINFO));
    pSupplServInfo->SupplServiceTyp = TypMCID;
    pInfo = &pSupplServInfo->SupplServiceInfo.MCIDInfo;
    pInfo->SuppServReason = (_cword)ErrorValue;
    pInfo->ApplId = D3_FacApplId;
    pInfo->Operation = (enum _MCIDOperations)D3_FacOperationValue;

    switch(D3_FacOperationValue) {

    case MCIDRequest:
#       if defined(DEBUG)
        CA_PRINTF("MCID Activate\n");
#       endif
        break;
    default:
#       if !defined(NDEBUG)
        CA_PRINTF("Unbekannte MCID Operation value (Rej) %u !!\n", ErrorValue);
#       endif
        MEM_SubFree (0, pSupplServInfo);
        return;
    }
    D3_FacRequestPending = FAC_NOTHING;
    CAPI_DEnqueue32(SUPPLSERVICE_IND, D3Data.plci, QUEUE_Ptr2Param(pSupplServInfo), D3_ChanId);
}

/*##########################################################################*\
##############################################################################
##############################################################################
\*##########################################################################*/

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static const BYTE *RequestString_Inv =
            (BYTE *)"\x00"          /* struct Facility data array Länge */
                      "\x1C"        /* Facility Info Element */
                      "\x00"        /* Länge */
                        "\x91"      /* Remote Operations Protocol */
                        "\xA1"      /* Invoke Component */
                        "\x00";     /* Länge */
/*-----------------------------------------------------*/
int MCID_Request_Inv(BYTE *TxBuffer, int InvokeID) {
    BYTE                *p;

    memcpy(TxBuffer, RequestString_Inv, 6);
    p = &TxBuffer[6] + ASN1_CodeInteger(&TxBuffer[6], InvokeID, ASN1_INTEGER);
    p += ASN1_CodeInteger(p, MCIDRequest, ASN1_INTEGER);

    /*----- Längenberechnungen -----*/
    TxBuffer[5] = (BYTE)(p - TxBuffer - 6);   /*----- Länge Invoke Component -----*/
    TxBuffer[2] = (BYTE)(TxBuffer[5] + 3);    /*----- Länge Facility Info Element -----*/
    TxBuffer[0] = (BYTE)(TxBuffer[2] + 2);    /*----- Länge Facility Data Array -----*/

#   if defined(DEBUG)
    CA_PRINTF("(send) Invoke Component   Invoke ID %d\n", InvokeID);
    CA_PRINTF("MCID Request\n");
#   endif
    D3_FacOperationClass = OC_LOCAL;
    D3_FacOperationValue = MCIDRequest;
    return InvokeID;
}

#else   /* MCID */
static unsigned MCID_NOT_SUPPORTED;
#endif  /* MCID */
