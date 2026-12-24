/*--------------------------------------------------------------------------*\
    Modul : fac_ccnr.c  created at  Fri 27-Oct-2000 16:38:39 by klinde
    $Id: fac_ccnr.c 1.4 2006/02/16 18:00:24Z strevisany Exp $
    $Log: fac_ccnr.c $
    Revision 1.4  2006/02/16 18:00:24Z  strevisany
    - CF fuer NT-Mode geht
    Revision 1.3  2005/02/03 14:06:25Z  klinde
    - KL: Facilities auf dem richtigen Controller nach oben melden
    Revision 1.2  2004/08/06 10:48:30Z  MPlein
    -MP: Plattform 64-Bit
    Revision 1.1  2000/12/01 10:11:30Z  HJOrtmann
    Initial revision
\*--------------------------------------------------------------------------*/
#include "basetype.h"
#include "asn1.h"
#include "facility.h"
#include "d3data.h"
#include "d3_data.h"
#include "d3_hndlr.h"
#include "mem_sub.h"
#include "queues.h"
#include "address.h"
#include "lower.h"
#include "fac_ccnr.h"

#if defined (CCNR)
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static unsigned UnpackQ931InfoElement(BYTE *Q931Info, D3_CCBSCallDetails *pInfo) {
    BYTE *p;
    int   length;

    assert (ASN1_Len(Q931Info) != 0);
    p = ASN1_Value(Q931Info);
    if (p == 0) return 0;
    while ((p < ASN1_Next(Q931Info)) && (*p != 0)) {
        switch (*p) {
        case 0x04:  /* Bearer Capability */
            length = p[1] + 1;
            if (length > (int)sizeof (pInfo->BC)) {
                length = sizeof (pInfo->BC);
                p[1] = (BYTE)(length - 1);
        }
            memcpy(pInfo->BC,  p+1, length);
            break;
        case 0x7C:  /* Low Layer Capability */
            length = p[1] + 1;
            if (length > (int)sizeof (pInfo->LLC)) {
                length = sizeof (pInfo->LLC);
                p[1] = (BYTE)(length - 1);
        }
            memcpy(pInfo->LLC,  p+1, length);
            break;
        case 0x7D:  /* High Layer Capability */
            length = p[1] + 1;
            if (length > (int)sizeof (pInfo->HLC)) {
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
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
unsigned CCNR_HandleInv(unsigned OperationValue, BYTE *p) {

    D3_SupplServiceINFO *pSupplServInfo;
    D3_CCNRINFO         *pInfo;

    pSupplServInfo = (D3_SupplServiceINFO *)MEM_SubAlloc( NULL, sizeof(D3_SupplServiceINFO) );
    if (!pSupplServInfo) return 0;
    memset(pSupplServInfo, 0, sizeof(D3_SupplServiceINFO));
    pSupplServInfo->SupplServiceTyp = TypCCNR;
    pInfo = &pSupplServInfo->SupplServiceInfo.CCNRInfo;
    /*----- pInfo->InvokeID = InvokeID; -----*/
    pInfo->SuppServReason = 0;
    pInfo->Operation = (enum _CCNROperations)OperationValue;

    switch(OperationValue) {

    case CCNRCallInfoRetain:
        pInfo->CCBSCallLinkageID = (BYTE)ASN1_DecodeInteger(ASN1_Value(p), ASN1_Len(p));
#       if defined(DEBUG)
        CA_PRINTF("CCNR CallInfoRetain\n");
        CA_PRINTF("CallLinkageID %u\n", pInfo->CCBSCallLinkageID);
#       endif
        break;

    default:
#       if !defined(NDEBUG)
        CA_PRINTF("Unbekanntes CCNR_Inv !!\n");
#       endif
        MEM_SubFree (0, pSupplServInfo);
        return 0;
    }
    CAPI_DEnqueue32(SUPPLSERVICE_IND, D3Data.plci, QUEUE_Ptr2Param(pSupplServInfo), D3_ChanId);
    return 1;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
unsigned CCNR_HandleRR(unsigned OperationValue, BYTE *p, BYTE *ende,
                   int InvokeID) {

    D3_SupplServiceINFO *pSupplServInfo;
    D3_CCNRINFO         *pInfo;

    if ( (D3_FacRequestPending != FAC_CCNR) || (D3_InvokeID != InvokeID) ) {
#       if defined(DEBUG)
        CA_PRINTF ("unexpected CCNR_RR ");
#       endif
        return 0;
    }

    pSupplServInfo = (D3_SupplServiceINFO *)MEM_SubAlloc( NULL, sizeof(D3_SupplServiceINFO) );
    if (!pSupplServInfo) return 0;
    memset(pSupplServInfo, 0, sizeof(D3_SupplServiceINFO));
    pSupplServInfo->SupplServiceTyp = TypCCNR;
    pInfo = &pSupplServInfo->SupplServiceInfo.CCNRInfo;
    /*----- pInfo->InvokeID = InvokeID; -----*/
    pInfo->SuppServReason = 0;
    pInfo->ApplId = D3_FacApplId;
    pInfo->FacilityHandle = (_cdword)D3_FacHandle;
    pInfo->Operation = (enum _CCNROperations)OperationValue;

    switch(OperationValue) {
    case CCNRRequest:
        p = ASN1_Value(p);      /* Argument ist Sequence, p zeigt jetzt auf RecallMode */
        if (p == 0) return 0;
        pInfo->CCBSRecallMode = (BYTE)ASN1_DecodeInteger(ASN1_Value(p), ASN1_Len(p));
        p = ASN1_Next(p);
        if (p == 0) return 0;
        pInfo->CD[0].CCBSReference = (BYTE)ASN1_DecodeInteger(ASN1_Value(p), ASN1_Len(p));
#       if defined(DEBUG)
        CA_PRINTF("CCNR Request\n");
        CA_PRINTF("RecallMode    %u\n", pInfo->CCBSRecallMode);
        CA_PRINTF("CCBSReference %u\n", pInfo->CD[0].CCBSReference);
#       endif
        break;

    case CCNRInterrogate: {
        BYTE *q;

        p = ASN1_Value(p);   /* Argument ist Sequence, p zeigt jetzt auf RecallMode */
        if (p == 0) return 0;
        pInfo->CCBSRecallMode = (BYTE)ASN1_DecodeInteger(ASN1_Value(p), ASN1_Len(p));
#       if defined(DEBUG)
        CA_PRINTF("CCNR Interrogate\n");
        CA_PRINTF("RecallMode    %u\n", pInfo->CCBSRecallMode);
#       endif
        p = ASN1_Next(p);    /* p zeigt jetzt auf CallDetails (falls vorhanden) */
        if (p == 0) return 0;
        pInfo->CDcount = 0;
        if ((p < ende) && (*p != 0)) {   /* CallDetails vorhanden ? */
            p = ASN1_Value(p);   /* p zeigt auf erstes CallInformation Element */
            if (p == 0) return 0;
            while ((p < ende) && (*p != 0)) {  /* solange noch CallInformations vorhanden sind... */
                q = ASN1_Value(p);   /* q zeigt auf addressOfB */
                ADDR_ConvertAddress(q, pInfo->CD[pInfo->CDcount].FacilityPartyNumberOfB,
                                       pInfo->CD[pInfo->CDcount].FacilityPartySubaddressOfB);
                q = ASN1_Next(q);    /* q zeigt auf q931InfoElement */
                UnpackQ931InfoElement(q, &pInfo->CD[pInfo->CDcount]);
                q = ASN1_Next(q);    /* q zeigt auf cCbsReference */
                pInfo->CD[pInfo->CDcount].CCBSReference = (BYTE)ASN1_DecodeInteger(ASN1_Value(q), ASN1_Len(q));
#               if defined(DEBUG)
                CA_PRINTF("CCBSReference 0x%04x  %u\n", (unsigned)ASN1_DecodeInteger(ASN1_Value(q), ASN1_Len(q)),
                                                        (unsigned)ASN1_DecodeInteger(ASN1_Value(q), ASN1_Len(q)));
#               endif
                q = ASN1_Next(q);    /* q zeigt auf subAddressOfA (optional) */
                if ((q < ASN1_Next(p)) && (*q != 0)) {
                    /*----- subAddressOfA ist vorhanden -----*/
                    ADDR_ConvertPartySubaddress(q, pInfo->CD[pInfo->CDcount].InitiatorPartySubaddressOfA);
                }
                pInfo->CDcount++;
                p = ASN1_Next(p);
                if (p == 0) return 0;
            }
        }
        break;
    }
    default:
#       if !defined(NDEBUG)
        CA_PRINTF("Unbekannte CCNR Operation value (RR) %u !!\n", OperationValue);
#       endif
        MEM_SubFree (0, pSupplServInfo);
        return 0;
    }
    CAPI_DEnqueue32(SUPPLSERVICE_IND, D3Data.plci, QUEUE_Ptr2Param(pSupplServInfo), D3_ChanId);
    D3_FacRequestPending = FAC_NOTHING;
    return 1;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void CCNR_HandleError(unsigned ErrorValue) {

    D3_SupplServiceINFO *pSupplServInfo;
    D3_CCNRINFO         *pInfo;

    pSupplServInfo = (D3_SupplServiceINFO *)MEM_SubAlloc( NULL, sizeof(D3_SupplServiceINFO) );
    if (!pSupplServInfo) return;
    memset(pSupplServInfo, 0, sizeof(D3_SupplServiceINFO));
    pSupplServInfo->SupplServiceTyp = TypCCNR;
    pInfo = &pSupplServInfo->SupplServiceInfo.CCNRInfo;
    pInfo->SuppServReason = (_cword)ErrorValue;
    pInfo->ApplId = D3_FacApplId;
    pInfo->FacilityHandle = (_cdword)D3_FacHandle;
    pInfo->Operation = (enum _CCNROperations)D3_FacOperationValue;

    switch(D3_FacOperationValue) {
    case CCNRRequest:
#       if defined(DEBUG)
        CA_PRINTF("CCNR Request\n");
#       endif
        break;
    case CCNRInterrogate:
#       if defined(DEBUG)
        CA_PRINTF("CCNR Interrogate\n");
#       endif
        break;
    default:
#       if !defined(NDEBUG)
        CA_PRINTF("Unbekanntes CCNR RE/Rej %u !!", ErrorValue);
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
static const BYTE * CCNRRequestString_Inv =
          (BYTE *)  "\x13"      /* struct Facility data array L‰nge */
                      "\x1C"      /* Facility Info Element */
                      "\x11"      /* L‰nge */
                        "\x91"      /* Remote Operations Protocol */
                        "\xA1"      /* Invoke Component */
                        "\x0e"      /* L‰nge */
                          "\x02"      /* Invoke ID Tag */
                          "\x01"      /* L‰nge */
                            "\x00"      /* Invoke ID: muﬂ eingetragen werden */
                          "\x06"      /* Operation Value Tag (object ientifier) */
                          "\x06"      /* L‰nge */
                            "\x04\x00\x88\x29\x01\x01"  /* CCNR Request Object ientifier */
                          "\x02"      /* Argument: CallLinkageID Tag */
                          "\x01"      /* L‰nge */
                            "\x00";     /* CallLinkageID: muﬂ hier eingetragen werden */
/*-----------------------------------------------------*/
int CCNR_SendRequest_Inv(BYTE *TxBuffer, BYTE CallLinkageID) {
    int InvokeID = D3_NextInvokeID();

    memcpy( TxBuffer, CCNRRequestString_Inv, CCNRRequestString_Inv[0] + 1 );
    TxBuffer[8] = (BYTE)InvokeID;
    TxBuffer[19] = (BYTE)(CallLinkageID & 0x7f);
#   if defined(DEBUG)
    CA_PRINTF("(send) Invoke Component   Invoke ID %d\n", InvokeID);
    CA_PRINTF("CCNRRequest\n");
    CA_PRINTF("CallLinkageID 0x%02x  %u\n", CallLinkageID, CallLinkageID);
#   endif
    D3_FacOperationClass = OC_CCNR;
    D3_FacOperationValue = CCNRRequest;
    return InvokeID;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static const BYTE * CCNRInterrogateString_Inv =
          (BYTE *)  "\x15"      /* struct Facility data array L‰nge */
                      "\x1C"      /* Facility Info Element */
                      "\x00"      /* L‰nge */
                        "\x91"      /* Remote Operations Protocol */
                        "\xA1"      /* Invoke Component */
                        "\x00"      /* L‰nge */
                          "\x02"      /* Invoke ID Tag */
                          "\x01"      /* L‰nge */
                            "\x00"      /* Invoke ID: muﬂ eingetragen werden */
                          "\x06"      /* Operation Value Tag (object identifier) */
                          "\x06"      /* L‰nge */
                            "\x04\x00\x88\x29\x01\x02" /* CCNR Interrogate Object ientifier */
                          "\x30"      /* Sequence */
                          "\x00"      /* L‰nge */
                            "\x02"      /* Argument: CCBSReference Tag */
                            "\x01"      /* L‰nge */
                              "\x00";     /* CCBSReference: muﬂ hier eingetragen werden */
                    /* 22. Byte, ab hier folgt PartyNumberOfA */

/*-----------------------------------------------------*/
int CCNR_SendInterrogate_Inv(BYTE *TxBuffer, BYTE CCBSReference,
                              BYTE TypeOfPartyNumber, BYTE PublicTypeOfNumber,
                              BYTE *NumberDigits ) {

    ADDR_TAddressData    ad;
    int InvokeID = D3_NextInvokeID();
    BYTE *p;

    memcpy(TxBuffer, CCNRInterrogateString_Inv, CCNRInterrogateString_Inv[0] + 1);
    TxBuffer[8] = (BYTE)InvokeID;
    if ( (CCBSReference == 0xff) && ((NumberDigits == 0) || (*NumberDigits == 0)) ){
        /*----- keine CCBSReference/PartyNumber -----*/
        TxBuffer[5] = 13;   /* leere Sequence anh‰ngen ! */
    }
    else {
        p = &TxBuffer[19];
        TxBuffer[18] = 0;
        if ( CCBSReference != 0xff ) {
            /*----- CCBSReference vorhanden -----*/
            TxBuffer[21] = CCBSReference;
            TxBuffer[18] += 3;
            p += 3;
        }
        if ((NumberDigits != 0) && (*NumberDigits != 0)) {
            /*----- PartyNumber vorhanden -----*/
            ad.PartyNumber = (ADDR_TPartyNumber)TypeOfPartyNumber;
            ad.PublicTypeOfNumber = (ADDR_TPublicTypeOfNumber)PublicTypeOfNumber;
            ad.NumberDigits = NumberDigits;
            TxBuffer[18] = (BYTE)(TxBuffer[18] + (BYTE)( ADDR_BuildPartyNumber(&ad, p) ));
        }
        TxBuffer[5] = (BYTE)( TxBuffer[18] + 13 );
    }
    TxBuffer[2] = (BYTE)( TxBuffer[5] + 3 );
    TxBuffer[0] = (BYTE)( TxBuffer[2] + 2 );
#   if defined(DEBUG)
    CA_PRINTF("(send) Invoke Component   Invoke ID %d\n", InvokeID);
    CA_PRINTF("CCNR Interrogate\n");
    if (CCBSReference != 0xff)
        CA_PRINTF("CCBSReference 0x%04x  %u\n", CCBSReference, CCBSReference);
#   endif
    D3_FacOperationClass = OC_CCNR;
    D3_FacOperationValue = CCNRInterrogate;
    return InvokeID;
}

#endif
