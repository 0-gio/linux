/*--------------------------------------------------------------------------*\
 *
 * $Id: fac_ccbs.c 1.16 2006/02/16 18:00:23Z strevisany Exp $
 *
 * $Log: fac_ccbs.c $
 * Revision 1.16  2006/02/16 18:00:23Z  strevisany
 * - CF fuer NT-Mode geht
 * Revision 1.15  2005/02/03 14:06:25Z  klinde
 * - KL: Facilities auf dem richtigen Controller nach oben melden
 * Revision 1.14  2004/08/06 10:48:30Z  MPlein
 * -MP: Plattform 64-Bit
 * Revision 1.13  2000/12/01 10:26:28Z  HJOrtmann
 * - KL/ST: CCNR, Bugfix CCBS, MCID
 * Revision 1.12  2000/07/10 14:23:05Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.11  2000/02/15 10:40:26Z  HJOrtmann
 * - KL: sichere ASN1 Decodierung 
 * Revision 1.10  1999/08/02 15:06:21Z  HJOrtmann
 * - HJO: no warnings
 * Revision 1.9  1999/08/02 14:14:01Z  HJOrtmann
 * - HJO/KL: MWCI Vorbereitung
 * Revision 1.8  1999/07/28 13:47:53Z  HJOrtmann
 * - HJO/KL: unbestimmte L‰ngenangabe, CIP bei CCBS, CF fix (leeres IntResult)
 * Revision 1.7  1999/06/29 14:48:54Z  MPommerenke
 * - MaPom/Klinde: signed/unsigned probleme korrigiert
 * Revision 1.6  1999/06/17 10:04:24  MPommerenke
 * - Sven/KLinde/MaPom: Apple Id & Handle f¸r 'Return Error'
 * Revision 1.5  1999/06/14 12:12:55  MPommerenke
 * - Sven/MaPom: InvokeID sign bei len=1
 * Revision 1.4  1999/06/11 09:21:18  MPommerenke
 * - Sven/MaPom: ƒnderung f¸r Fritz!X  / no bchan
 * Revision 1.3  1999/06/09 13:17:35  MPommerenke
 * - KLinde: #ifdef SUPPL_SERVICE
 * Revision 1.2  1999/06/02 10:48:30  HJOrtmann
 * - HJO/KL: ?!
 *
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
#include "fac_ccbs.h"
#include "d3_etsi.h"

#if defined (CCBS)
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
unsigned CCBS_HandleInv(unsigned OperationValue, BYTE *p, BYTE *ende,
                    int InvokeID, D3_INFO *pD3Info) {

    D3_SupplServiceINFO *pSupplServInfo;
    D3_CCBSINFO         *pInfo;

    pSupplServInfo = (D3_SupplServiceINFO *)MEM_SubAlloc( NULL, sizeof(D3_SupplServiceINFO) );
    if (!pSupplServInfo) return 0;
    memset(pSupplServInfo, 0, sizeof(D3_SupplServiceINFO));
    pSupplServInfo->SupplServiceTyp = TypCCBS;
    pInfo = &pSupplServInfo->SupplServiceInfo.CCBSInfo;
    /*----- pInfo->InvokeID = InvokeID; -----*/
    pInfo->SuppServReason = 0;
    pInfo->Operation = (enum _CCBSOperations)OperationValue;

    switch(OperationValue) {

    case CallInfoRetain:
        pInfo->CCBSCallLinkageID = (BYTE)ASN1_DecodeInteger(ASN1_Value(p), ASN1_Len(p));
#       if defined(DEBUG)
        CA_PRINTF("CCBS CallInfoRetain\n");
        CA_PRINTF("CallLinkageID %u\n", pInfo->CCBSCallLinkageID);
#       endif
        break;

    case EraseCallLinkageID:
        memcpy(pInfo->CalledPartyNumber, pD3Info->CalledPartyNumber, pD3Info->CalledPartyNumber[0] + 1);
        memcpy(pInfo->CalledPartySubaddress, pD3Info->CalledPartySubaddress, pInfo->CalledPartySubaddress[0] + 1);
        pInfo->CCBSCallLinkageID = (BYTE)ASN1_DecodeInteger(ASN1_Value(p), ASN1_Len(p));
#       if defined(DEBUG)
        CA_PRINTF("CCBS EraseCallLinkageID\n");
        CA_PRINTF("CallLinkageID %u\n", pInfo->CCBSCallLinkageID);
#       endif
        break;

    case CCBSErase:
        memcpy(pInfo->CalledPartyNumber, pD3Info->CalledPartyNumber, pD3Info->CalledPartyNumber[0] + 1);
        memcpy(pInfo->CalledPartySubaddress, pD3Info->CalledPartySubaddress, pInfo->CalledPartySubaddress[0] + 1);
        p = ASN1_Value(p);     /* Sequence */
        if (p == 0) return 0;
        pInfo->CCBSRecallMode = (BYTE)ASN1_DecodeInteger(ASN1_Value(p), ASN1_Len(p));
        p = ASN1_Next(p);
        if (p == 0) return 0;
        pInfo->CD[0].CCBSReference = (BYTE)ASN1_DecodeInteger(ASN1_Value(p), ASN1_Len(p));
        p = ASN1_Next(p);
        if (p == 0) return 0;
        ADDR_ConvertAddress(p, pInfo->CD[0].FacilityPartyNumberOfB,
                               pInfo->CD[0].FacilityPartySubaddressOfB);
        p = ASN1_Next(p);
        if (p == 0) return 0;
        UnpackQ931InfoElement(p, &pInfo->CD[0]);
        p = ASN1_Next(p);
        if (p == 0) return 0;
        pInfo->CCBSEraseReason = (BYTE)ASN1_DecodeInteger(ASN1_Value(p), ASN1_Len(p));
#       if defined(DEBUG)
        CA_PRINTF("CCBS Erase\n");
        CA_PRINTF("RecallMode    %u\n", pInfo->CCBSRecallMode);
        CA_PRINTF("CCBSReference %u\n", pInfo->CD[0].CCBSReference);
        CA_PRINTF("EraseReason   %u\n", pInfo->CCBSEraseReason);
#       endif
        break;

    case CCBSRemoteUserFree:
        memcpy(pInfo->CalledPartyNumber, pD3Info->CalledPartyNumber, pD3Info->CalledPartyNumber[0] + 1);
        memcpy(pInfo->CalledPartySubaddress, pD3Info->CalledPartySubaddress, pInfo->CalledPartySubaddress[0] + 1);
        p = ASN1_Value(p);     /* Sequence */
        if (p == 0) return 0;
        pInfo->CCBSRecallMode = (BYTE)ASN1_DecodeInteger(ASN1_Value(p), ASN1_Len(p));
        p = ASN1_Next(p);
        if (p == 0) return 0;
        pInfo->CD[0].CCBSReference = (BYTE)ASN1_DecodeInteger(ASN1_Value(p), ASN1_Len(p));
        p = ASN1_Next(p);
        if (p == 0) return 0;
        ADDR_ConvertAddress(p, pInfo->CD[0].FacilityPartyNumberOfB,
                               pInfo->CD[0].FacilityPartySubaddressOfB);
        p = ASN1_Next(p);
        if (p == 0) return 0;
        UnpackQ931InfoElement(p, &pInfo->CD[0]);
#       if defined(DEBUG)
        CA_PRINTF("CCBS RemoteUserFree\n");
        CA_PRINTF("RecallMode    %u\n", pInfo->CCBSRecallMode);
        CA_PRINTF("CCBSReference %u\n", pInfo->CD[0].CCBSReference);
#       endif
        break;

    case CCBSBFree:
        memcpy(pInfo->CalledPartyNumber, pD3Info->CalledPartyNumber, pD3Info->CalledPartyNumber[0] + 1);
        memcpy(pInfo->CalledPartySubaddress, pD3Info->CalledPartySubaddress, pInfo->CalledPartySubaddress[0] + 1);
        p = ASN1_Value(p);     /* Sequence */
        if (p == 0) return 0;
        pInfo->CCBSRecallMode = (BYTE)ASN1_DecodeInteger(ASN1_Value(p), ASN1_Len(p));
        p = ASN1_Next(p);
        if (p == 0) return 0;
        pInfo->CD[0].CCBSReference = (BYTE)ASN1_DecodeInteger(ASN1_Value(p), ASN1_Len(p));
        p = ASN1_Next(p);
        if (p == 0) return 0;
        ADDR_ConvertAddress(p, pInfo->CD[0].FacilityPartyNumberOfB,
                               pInfo->CD[0].FacilityPartySubaddressOfB);
        p = ASN1_Next(p);
        if (p == 0) return 0;
        UnpackQ931InfoElement(p, &pInfo->CD[0]);
#       if defined(DEBUG)
        CA_PRINTF("CCBS BFree\n");
        CA_PRINTF("RecallMode    %u\n", pInfo->CCBSRecallMode);
        CA_PRINTF("CCBSReference %u\n", pInfo->CD[0].CCBSReference);
#       endif
        break;

    case CCBSStatusRequest:
        D3_InvokeID = InvokeID; /*----- merken, damit Antwort mit gleicher ID gesendet wird -----*/
        memcpy(pInfo->CalledPartyNumber, pD3Info->CalledPartyNumber, pD3Info->CalledPartyNumber[0] + 1);
        memcpy(pInfo->CalledPartySubaddress, pD3Info->CalledPartySubaddress, pInfo->CalledPartySubaddress[0] + 1);
        p = ASN1_Value(p);      /* Sequence */
        if (p == 0) return 0;
        pInfo->CCBSRecallMode = (BYTE)ASN1_DecodeInteger(ASN1_Value(p), ASN1_Len(p));
        p = ASN1_Next(p);
        if (p == 0) return 0;
        pInfo->CD[0].CCBSReference = (BYTE)ASN1_DecodeInteger(ASN1_Value(p), ASN1_Len(p));
        p = ASN1_Next(p);
        if (p == 0) return 0;
        UnpackQ931InfoElement(p, &pInfo->CD[0]);
#       if defined(DEBUG)
        CA_PRINTF("CCBS StatusRequest\n");
        CA_PRINTF("RecallMode    %u\n", pInfo->CCBSRecallMode);
        CA_PRINTF("CCBSReference %u\n", pInfo->CD[0].CCBSReference);
#       endif
        break;

    case CCBSStopAlerting:
        pInfo->CD[0].CCBSReference = (BYTE)ASN1_DecodeInteger(ASN1_Value(p), ASN1_Len(p));
#       if defined(DEBUG)
        CA_PRINTF("CCBS StopAlerting\n");
        CA_PRINTF("CCBSReference %u\n", pInfo->CD[0].CCBSReference);
#       endif
        break;

    default:
#       if !defined(NDEBUG)
        CA_PRINTF("Unbekanntes CCBS_Inv !!\n");
#       endif
        MEM_SubFree (0, pSupplServInfo);
        return 0;
    }
    CAPI_DEnqueue32(SUPPLSERVICE_IND, D3Data.plci, QUEUE_Ptr2Param(pSupplServInfo), D3_ChanId);
    ende = 0;   /*----- um Warning zu unterdrÅcken -----*/
    return 1;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
unsigned CCBS_HandleRR(unsigned OperationValue, BYTE *p, BYTE *ende,
                   int InvokeID) {

    D3_SupplServiceINFO *pSupplServInfo;
    D3_CCBSINFO         *pInfo;

    if ( (D3_FacRequestPending != FAC_CCBS) || (D3_InvokeID != InvokeID) ) {
#       if defined(DEBUG)
        CA_PRINTF ("unexpected CCBS_RR ");
#       endif
        return 0;
    }

    pSupplServInfo = (D3_SupplServiceINFO *)MEM_SubAlloc( NULL, sizeof(D3_SupplServiceINFO) );
    if (!pSupplServInfo) return 0;
    memset(pSupplServInfo, 0, sizeof(D3_SupplServiceINFO));
    pSupplServInfo->SupplServiceTyp = TypCCBS;
    pInfo = &pSupplServInfo->SupplServiceInfo.CCBSInfo;
    /*----- pInfo->InvokeID = InvokeID; -----*/
    pInfo->SuppServReason = 0;
    pInfo->ApplId = D3_FacApplId;
    pInfo->FacilityHandle = (_cdword)D3_FacHandle;
    pInfo->Operation = (enum _CCBSOperations)OperationValue;

    switch(OperationValue) {
    case CCBSRequest:
        p = ASN1_Value(p);      /* Argument ist Sequence, p zeigt jetzt auf RecallMode */
        if (p == 0) return 0;
        pInfo->CCBSRecallMode = (BYTE)ASN1_DecodeInteger(ASN1_Value(p), ASN1_Len(p));
        p = ASN1_Next(p);
        if (p == 0) return 0;
        pInfo->CD[0].CCBSReference = (BYTE)ASN1_DecodeInteger(ASN1_Value(p), ASN1_Len(p));
#       if defined(DEBUG)
        CA_PRINTF("CCBS Request\n");
        CA_PRINTF("RecallMode    %u\n", pInfo->CCBSRecallMode);
        CA_PRINTF("CCBSReference %u\n", pInfo->CD[0].CCBSReference);
#       endif
        break;

    case CCBSInterrogate: {
        BYTE *q;

        p = ASN1_Value(p);   /* Argument ist Sequence, p zeigt jetzt auf RecallMode */
        if (p == 0) return 0;
        pInfo->CCBSRecallMode = (BYTE)ASN1_DecodeInteger(ASN1_Value(p), ASN1_Len(p));
#       if defined(DEBUG)
        CA_PRINTF("CCBS Interrogate\n");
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
    case CCBSDeactivate:
#       if defined(DEBUG)
        CA_PRINTF("CCBS Deactivate\n");
#       endif
        break;

    default:
#       if !defined(NDEBUG)
        CA_PRINTF("Unbekannte CCBS Operation value (RR) %u !!\n", OperationValue);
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
void CCBS_HandleError(unsigned ErrorValue, BYTE *p, BYTE *ende,
                      int InvokeID) {

    D3_SupplServiceINFO *pSupplServInfo;
    D3_CCBSINFO         *pInfo;

    pSupplServInfo = (D3_SupplServiceINFO *)MEM_SubAlloc( NULL, sizeof(D3_SupplServiceINFO) );
    if (!pSupplServInfo) return;
    memset(pSupplServInfo, 0, sizeof(D3_SupplServiceINFO));
    pSupplServInfo->SupplServiceTyp = TypCCBS;
    pInfo = &pSupplServInfo->SupplServiceInfo.CCBSInfo;
    pInfo->SuppServReason = (_cword)ErrorValue;
    pInfo->ApplId = D3_FacApplId;
    pInfo->FacilityHandle = (_cdword)D3_FacHandle;
    pInfo->Operation = (enum _CCBSOperations)D3_FacOperationValue;

    switch(D3_FacOperationValue) {
    case CCBSRequest:
#       if defined(DEBUG)
        CA_PRINTF("CCBS Request\n");
#       endif
        break;
    case CCBSInterrogate:
#       if defined(DEBUG)
        CA_PRINTF("CCBS Interrogate\n");
#       endif
        break;
    case CCBSDeactivate:
#       if defined(DEBUG)
        CA_PRINTF("CCBS Deactivate\n");
#       endif
        break;
    case CCBSCall:
#       if defined(DEBUG)
        CA_PRINTF("CCBS Call\n");
#       endif
        break;
    case CCBSStatusRequest:
#       if defined(DEBUG)
        CA_PRINTF("CCBS StatusRequest\n");
#       endif
        break;
    default:
#       if !defined(NDEBUG)
        CA_PRINTF("Unbekanntes CCBS RE/Rej %u !!", ErrorValue);
#       endif
        MEM_SubFree (0, pSupplServInfo);
        return;
    }
    D3_FacRequestPending = FAC_NOTHING;
    CAPI_DEnqueue32(SUPPLSERVICE_IND, D3Data.plci, QUEUE_Ptr2Param(pSupplServInfo), D3_ChanId);
    NOT_USED(InvokeID);
    NOT_USED(p);
    NOT_USED(ende);
}

/*##########################################################################*\
##############################################################################
##############################################################################
\*##########################################################################*/

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static const BYTE * CCBSRequestString_Inv =
          (BYTE *)  "\x13"      /* struct Facility data array L‰nge */
                      "\x1C"      /* Facility Info Element */
                      "\x11"      /* L‰nge */
                        "\x91"      /* Remote Operations Protocol */
                        "\xA1"      /* Invoke Component */
                        "\x0e"      /* L‰nge */
                          "\x02"      /* Invoke ID Tag */
                          "\x01"      /* L‰nge */
                            "\x00"      /* Invoke ID: muﬂ eingetragen werden */
                          "\x06"      /* Operation Value Tag (object identifier) */
                          "\x06"      /* L‰nge */
                            "\x04\x00\x82\x67\x01\x02"  /* CCBS Request Object identifier */
                          "\x02"      /* Argument: CallLinkageID Tag */
                          "\x01"      /* L‰nge */
                            "\x00";     /* CallLinkageID: muﬂ hier eingetragen werden */
/*-----------------------------------------------------*/
int CCBS_SendRequest_Inv(BYTE *TxBuffer, BYTE CallLinkageID) {
    int InvokeID = D3_NextInvokeID();

    memcpy( TxBuffer, CCBSRequestString_Inv, CCBSRequestString_Inv[0] + 1 );
    TxBuffer[8] = (BYTE)InvokeID;
    TxBuffer[19] = (BYTE)(CallLinkageID & 0x7f);
#   if defined(DEBUG)
    CA_PRINTF("(send) Invoke Component   Invoke ID %d\n", InvokeID);
    CA_PRINTF("CCBSRequest\n");
    CA_PRINTF("CallLinkageID 0x%02x  %u\n", CallLinkageID, CallLinkageID);
#   endif
    D3_FacOperationClass = OC_CCBS;
    D3_FacOperationValue = CCBSRequest;
    return InvokeID;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static const BYTE * CCBSDeactivateString_Inv =
          (BYTE *)  "\x13"      /* struct Facility data array L‰nge */
                      "\x1C"      /* Facility Info Element */
                      "\x11"      /* L‰nge */
                        "\x91"      /* Remote Operations Protocol */
                        "\xA1"      /* Invoke Component */
                        "\x0e"      /* L‰nge */
                          "\x02"      /* Invoke ID Tag */
                          "\x01"      /* L‰nge */
                            "\x00"      /* Invoke ID: muﬂ eingetragen werden */
                          "\x06"      /* Operation Value Tag (object identifier) */
                          "\x06"      /* L‰nge */
                            "\x04\x00\x82\x67\x01\x03"  /* CCBSDeactivate Object identifier */
                          "\x02"      /* Argument: CCBSReference Tag */
                          "\x01"      /* L‰nge */
                            "\x00";     /* CCBSReference: muﬂ hier eingetragen werden */
/*-----------------------------------------------------*/
int CCBS_SendDeactivate_Inv(BYTE *TxBuffer, BYTE CCBSReference) {
    int InvokeID = D3_NextInvokeID();

    memcpy(TxBuffer, CCBSDeactivateString_Inv, CCBSDeactivateString_Inv[0] + 1);
    TxBuffer[8] = (BYTE)InvokeID;
    TxBuffer[19] = CCBSReference;
#   if defined(DEBUG)
    CA_PRINTF("(send) Invoke Component   Invoke ID %d\n", InvokeID);
    CA_PRINTF("CCBS Deactivate\n");
    CA_PRINTF("CCBSReference 0x%02x  %u\n", CCBSReference, CCBSReference);
#   endif
    D3_FacOperationClass = OC_CCBS;
    D3_FacOperationValue = CCBSDeactivate;
    return InvokeID;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static const BYTE * CCBSInterrogateString_Inv =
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
                            "\x04\x00\x82\x67\x01\x04" /* CCBSInterrogate Object identifier */
                          "\x30"      /* Sequence */
                          "\x00"      /* L‰nge */
                            "\x02"      /* Argument: CCBSReference Tag */
                            "\x01"      /* L‰nge */
                              "\x00";     /* CCBSReference: muﬂ hier eingetragen werden */
                    /* 22. Byte, ab hier folgt PartyNumberOfA */

/*-----------------------------------------------------*/
int CCBS_SendInterrogate_Inv(BYTE *TxBuffer, BYTE CCBSReference,
                              BYTE TypeOfPartyNumber, BYTE PublicTypeOfNumber,
                              BYTE *NumberDigits ) {

    ADDR_TAddressData    ad;
    int InvokeID = D3_NextInvokeID();
    BYTE *p;

    memcpy(TxBuffer, CCBSInterrogateString_Inv, CCBSInterrogateString_Inv[0] + 1);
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
    CA_PRINTF("CCBS Interrogate\n");
    if (CCBSReference != 0xff)
        CA_PRINTF("CCBSReference 0x%04x  %u\n", CCBSReference, CCBSReference);
#   endif
    D3_FacOperationClass = OC_CCBS;
    D3_FacOperationValue = CCBSInterrogate;
    return InvokeID;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static const BYTE * CCBSCallString_Inv =
          (BYTE *)
                      "\x1C"      /* Facility Info Element */
                      "\x11"      /* L‰nge */
                        "\x91"      /* Remote Operations Protocol */
                        "\xA1"      /* Invoke Component */
                        "\x0e"      /* L‰nge */
                          "\x02"      /* Invoke ID Tag */
                          "\x01"      /* L‰nge */
                            "\x00"      /* Invoke ID: muﬂ eingetragen werden */
                          "\x06"      /* Operation Value Tag (object identifier) */
                          "\x06"      /* L‰nge */
                            "\x04\x00\x82\x67\x01\x07"  /* CCBSCall Object identifier */
                          "\x02"      /* Argument: CCBSReference Tag */
                          "\x01"      /* L‰nge */
                            "\x00";     /* CCBSReference: muﬂ hier eingetragen werden */
/*-----------------------------------------------------*/
int CCBS_SendCall_Inv(BYTE *TxBuffer, BYTE CCBSReference) {
    int InvokeID = D3_NextInvokeID();

    memcpy(TxBuffer, CCBSCallString_Inv, CCBSCallString_Inv[1] + 2);
    TxBuffer[7] = (BYTE)InvokeID;
    TxBuffer[18] = CCBSReference;
#   if defined(DEBUG)
    CA_PRINTF("(send) Invoke Component   Invoke ID %d\n", InvokeID);
    CA_PRINTF("CCBS Call\n");
    CA_PRINTF("CCBSReference 0x%04x  %u\n", CCBSReference, CCBSReference);
#   endif
    D3_FacOperationClass = OC_CCBS;
    D3_FacOperationValue = CCBSCall;
    return InvokeID;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static const BYTE * CCBSStatusRequestString_RR1 =
          (BYTE *)  "\x15"      /* struct Facility data array L‰nge */
                      "\x1C"      /* Facility Info Element */
                      "\x13"      /* L‰nge */
                        "\x91"      /* Remote Operations Protocol */
                        "\xA2"      /* Return Result Component */
                        "\x10"      /* L‰nge */
                          "\x02"      /* Invoke ID Tag */
                          "\x01"      /* L‰nge */
                            "\x00"      /* Invoke ID: muﬂ hier eingetragen werden */
                          "\x30"
                          "\x0B"
                            "\x06"      /* Operation Value Tag (object identifier) */
                            "\x06"      /* L‰nge */
                              "\x04\x00\x82\x67\x01\x08"  /* CCBS StatusRequest Object identifier */
                            "\x01"      /* Result: Boolean */
                            "\x01"      /* L‰nge */
                              "\x00";     /* Antwort hier eintragen */
/*-----------------------------------------------------*/
static const BYTE * CCBSStatusRequestString_RR2 =
          (BYTE *)  "\x16"      /* struct Facility data array L‰nge */
                      "\x1C"      /* Facility Info Element */
                      "\x14"      /* L‰nge */
                        "\x91"      /* Remote Operations Protocol */
                        "\xA2"      /* Return Result Component */
                        "\x11"      /* L‰nge */
                          "\x02"      /* Invoke ID Tag */
                          "\x02"      /* L‰nge */
                            "\x00"
                            "\x00"      /* Invoke ID: muﬂ hier eingetragen werden */
                          "\x30"
                          "\x0B"
                            "\x06"      /* Operation Value Tag (object identifier) */
                            "\x06"      /* L‰nge */
                              "\x04\x00\x82\x67\x01\x08"  /* CCBS StatusRequest Object identifier */
                            "\x01"      /* Result: Boolean */
                            "\x01"      /* L‰nge */
                              "\x00";     /* Antwort hier eintragen */
/*-----------------------------------------------------*/
void CCBS_SendStatusRequest_RR(BYTE *TxBuffer, int InvokeID, BYTE StatusReport) {
    if ( (InvokeID < -128) || (InvokeID > 127) ) {
        /*----- 2 Byte InvokeID -----*/
        memcpy(TxBuffer, CCBSStatusRequestString_RR2, CCBSStatusRequestString_RR2[0] + 1);
        TxBuffer[8] = (BYTE)(InvokeID >> 8);
        TxBuffer[9] = (BYTE)(InvokeID & 0xff);
        TxBuffer[22] = (BYTE)StatusReport;
    }
    else {
        /*----- 1 Byte InvokeID -----*/
        memcpy(TxBuffer, CCBSStatusRequestString_RR1, CCBSStatusRequestString_RR1[0] + 1);
        TxBuffer[8] = (BYTE)InvokeID;
        TxBuffer[21] = (BYTE)StatusReport;
    }
#   if defined(DEBUG)
    CA_PRINTF("(send) Return Result Component   Invoke ID %d\n", InvokeID);
    CA_PRINTF("CCBS StatusRequest\n");
    CA_PRINTF("%s == %s (%u)\n", (StatusReport==0)?"busy":"free", (StatusReport==0)?"false":"true", StatusReport);
#   endif
    D3_FacOperationClass = OC_CCBS;
    D3_FacOperationValue = CCBSStatusRequest;
}


#if (defined(SIP) && defined(TRACE))
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static const BYTE * CCBSCallInfoRetainString_Inv =
          (BYTE *)  "\x13"		/* struct Facility data array L‰nge */
                      "\x1C"      /* Facility Info Element */
                      "\x11"      /* L‰nge */
                        "\x91"      /* Remote Operations Protocol */
                        "\xA1"      /* Invoke Component */
                        "\x0e"      /* L‰nge */
                          "\x02"      /* Invoke ID Tag */
                          "\x01"      /* L‰nge */
                            "\x00"      /* Invoke ID: muﬂ eingetragen werden */
                          "\x06"      /* Operation Value Tag (object identifier) */
                          "\x06"      /* L‰nge */
                            "\x04\x00\x82\x67\x01\x01"  /* CCBSInfoRetain Object identifier */
                          "\x02"      /* Argument: Call Linkage ID Tag */
                          "\x01"      /* L‰nge */
                            "\x00";     /* Call Linkage ID: muﬂ hier eingetragen werden */
/*-----------------------------------------------------*/
int CCBS_SendCallInfoRetain_Inv(BYTE *TxBuffer, BYTE CallLinkageId)
{
    int InvokeID = D3_NextInvokeID();

    memcpy(TxBuffer, CCBSCallInfoRetainString_Inv, CCBSCallInfoRetainString_Inv[0] + 1);
    TxBuffer[8] = (BYTE)InvokeID;
    TxBuffer[19] = CallLinkageId;
#   if defined(DEBUG)
    CA_PRINTF("(send) Invoke Component   Invoke ID %d\n", InvokeID);
    CA_PRINTF("CCBS CallInfoRetain\n");
    CA_PRINTF("CallLinkageId 0x%04x  %u\n", CallLinkageId, CallLinkageId);
#   endif
    return InvokeID;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static const BYTE * CCBSEraseCallLinkageIdString_Inv =
          (BYTE *)  "\x13"		/* struct Facility data array L‰nge */
                      "\x1C"      /* Facility Info Element */
                      "\x11"      /* L‰nge */
                        "\x91"      /* Remote Operations Protocol */
                        "\xA1"      /* Invoke Component */
                        "\x0e"      /* L‰nge */
                          "\x02"      /* Invoke ID Tag */
                          "\x01"      /* L‰nge */
                            "\x00"      /* Invoke ID: muﬂ eingetragen werden */
                          "\x06"      /* Operation Value Tag (object identifier) */
                          "\x06"      /* L‰nge */
                            "\x04\x00\x82\x67\x01\x10"  /* EraseCallLinkageID Object identifier */
                          "\x02"      /* Argument: Call Linkage ID Tag */
                          "\x01"      /* L‰nge */
                            "\x00";     /* Call Linkage ID: muﬂ hier eingetragen werden */
/*-----------------------------------------------------*/
int CCBS_SendEraseCallLinkageId_Inv(BYTE *TxBuffer, BYTE CallLinkageId)
{
    int InvokeID = D3_NextInvokeID();

    memcpy(TxBuffer, CCBSEraseCallLinkageIdString_Inv, CCBSEraseCallLinkageIdString_Inv[0] + 1);
    TxBuffer[8] = (BYTE)InvokeID;
    TxBuffer[19] = CallLinkageId;
#   if defined(DEBUG)
    CA_PRINTF("(send) Invoke Component   Invoke ID %d\n", InvokeID);
    CA_PRINTF("CCBS EraseCallLinkageId\n");
    CA_PRINTF("CallLinkageId 0x%04x  %u\n", CallLinkageId, CallLinkageId);
#   endif
    return InvokeID;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static const BYTE * CCBSRequestString_RR =
          (BYTE *)  "\x18"      /* struct Facility data array L‰nge */
                      "\x1C"      /* Facility Info Element */
                      "\x16"      /* L‰nge */
                        "\x91"      /* Remote Operations Protocol */
                        "\xA2"      /* Return Result Component */
                        "\x13"      /* L‰nge */
                          "\x02"      /* Invoke ID Tag */
                          "\x01"      /* L‰nge */
                            "\x00"      /* Invoke ID: muﬂ eingetragen werden */
						  "\x30"	  /* Sequence */
                          "\x0E"      /* L‰nge */
                            "\x06"      /* Operation Value Tag (object identifier) */
                            "\x06"      /* L‰nge */
                              "\x04\x00\x82\x67\x01\x02"  /* CCBS Request Object identifier */
                            "\x0A"      /* Result: RecallMode Tag */
                            "\x01"      /* L‰nge */
                              "\x00"      /* RecallMode: 0 = global Recall; 1 = specific Recall */
                            "\x0A"      /* CCBS Reference Tag */
                            "\x01"      /* L‰nge */
                              "\x00";     /* CCBS Reference: muﬂ hier eingetragen werden */
/*-----------------------------------------------------*/
int CCBS_SendRequest_RR(BYTE *TxBuffer, BYTE CCBSReference)
{
    int InvokeID = D3_NextInvokeID();

    memcpy( TxBuffer, CCBSRequestString_RR, CCBSRequestString_RR[0] + 1 );
    TxBuffer[8] = (BYTE)InvokeID;
    TxBuffer[24] = (BYTE)CCBSReference;	
#   if defined(DEBUG)
    CA_PRINTF("(send) Invoke Component   Invoke ID %d\n", InvokeID);
    CA_PRINTF("CCBSRequest\n");
    CA_PRINTF("CCBSReference 0x%02x  %u\n", CCBSReference, CCBSReference);
#   endif
    return InvokeID;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static _cstruct SCopy (_cstruct Dest, _cstruct Src, int maxlen) {
    if (!Src) Src = (_cstruct) "\0";
    Dest[0] = (BYTE) min ((int)Src[0], maxlen);
    if (Dest[0]) _fmemcpy (&Dest[1], &Src[1], Dest[0]);
    return Dest;
}/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static unsigned CodeQ931InfoElement(BYTE *TxBuffer, BYTE *BC, BYTE *HLC, BYTE *LLC)
{
    BYTE *p;

    assert (TxBuffer != 0);
    assert (BC != 0);
    assert (HLC != 0);
    assert (LLC != 0);
    if ((TxBuffer == NULL) || (BC == NULL) || (HLC == NULL) || (LLC == NULL)) return 0;
	
    p = TxBuffer;

	*(p++) = ASN1_APPLICATION | ASN1_CONSTRUCTED | 0;
    p++; /* L‰nge */
    
	if (BC[0] > 0) {
        *(p++) = IET_BEARER_CAPABILITY;
        SCopy(p, BC, CAP20_BC_LEN);
        p += *p + 1;
    }
    if (HLC[0] > 0) {
        *(p++) = IET_HIGH_LAYER_COMPATIBILITY;
        SCopy(p, HLC, CAP20_HLC_LEN);
        p += *p + 1;
    }
    if (LLC[0] > 0) {
        *(p++) = IET_LOW_LAYER_COMPATIBILITY;
        SCopy(p, LLC, CAP20_LLC_LEN);
        p += *p + 1;
    }
    TxBuffer[1] = p - &TxBuffer[2];
    return TxBuffer[1] + 2;
} 
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static const BYTE * CCBSStatusRequestString_Inv =
          (BYTE *)  "\x18"      /* struct Facility data array L‰nge */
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
                            "\x04\x00\x82\x67\x01\x08" /* CCBSStatusRequest Object identifier */
                          "\x30"      /* Sequence */
                          "\x00"      /* L‰nge */
                            "\x10"      /* Argument: RecallMode Tag */
                            "\x01"      /* L‰nge */
                              "\x00"      /* RecallMode hier eintragen */
                            "\x02"      /* Argument: CCBSReference Tag */
                            "\x01"      /* L‰nge */
                              "\x00";     /* CCBSReference hier eintragen */
							/* 25. Byte, ab hier folgt Q.931 Info element */

/*-----------------------------------------------------*/
int CCBS_SendStatusRequest_Inv(BYTE *TxBuffer, BYTE RecallMode, BYTE CCBSReference, 
							   BYTE *BC, BYTE *HLC, BYTE *LLC)
{
    int InvokeID = D3_NextInvokeID();
    BYTE *p;

    memcpy(TxBuffer, CCBSStatusRequestString_Inv, CCBSStatusRequestString_Inv[0] + 1);
    TxBuffer[8] = (BYTE)InvokeID;
	TxBuffer[21] = RecallMode;
	TxBuffer[24] = CCBSReference;
	p = &TxBuffer[25];
	p += CodeQ931InfoElement(p, BC, HLC, LLC);

	/* L‰ngen */
    TxBuffer[18] = (BYTE)( p - &TxBuffer[18] - 1);
    TxBuffer[5] =  (BYTE)( p - &TxBuffer[5]  - 1 );
    TxBuffer[2] =  (BYTE)( TxBuffer[5] + 3 );
    TxBuffer[0] =  (BYTE)( TxBuffer[2] + 2 );
#   if defined(DEBUG)
    CA_PRINTF("(send) Invoke Component   Invoke ID %d\n", InvokeID);
    CA_PRINTF("CCBS Status Request\n");
    CA_PRINTF("RecallMode	 %u\n", RecallMode);
    CA_PRINTF("CCBSReference 0x%04x  %u\n", CCBSReference, CCBSReference);
#   endif
    return InvokeID;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static const BYTE * CCBSRemoteUserFree_Inv =
          (BYTE *)  "\x18"      /* struct Facility data array L‰nge */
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
                            "\x04\x00\x82\x67\x01\x06" /* CCBSRemoteUserFree Object identifier */
                          "\x30"      /* Sequence */
                          "\x00"      /* L‰nge */
                            "\x10"      /* Argument: RecallMode Tag */
                            "\x01"      /* L‰nge */
                              "\x00"      /* RecallMode hier eintragen */
                            "\x02"      /* Argument: CCBSReference Tag */
                            "\x01"      /* L‰nge */
                              "\x00";     /* CCBSReference hier eintragen */
							/* 25. Byte, ab hier folgt Q.931 Info element */

/*-----------------------------------------------------*/
int CCBS_SendRemoteUserFree_Inv(BYTE *TxBuffer, BYTE RecallMode, BYTE CCBSReference, 
							    BYTE *AddressOfB, BYTE *SubaddressOfB, BYTE *BC, BYTE *HLC, BYTE *LLC)
{
    int InvokeID = D3_NextInvokeID();
    BYTE *p;

    memcpy(TxBuffer, CCBSRemoteUserFree_Inv, CCBSRemoteUserFree_Inv[0] + 1);
    TxBuffer[8] = (BYTE)InvokeID;
	TxBuffer[21] = RecallMode;
	TxBuffer[24] = CCBSReference;
	p = &TxBuffer[25];
    p += ADDR_ConvertFacilityPartyNumberAndSubaddress(AddressOfB, SubaddressOfB, p);
	p += CodeQ931InfoElement(p, BC, HLC, LLC);

	/* L‰ngen */
    TxBuffer[18] = (BYTE)( p - &TxBuffer[18] - 1);
    TxBuffer[5] =  (BYTE)( p - &TxBuffer[5]  - 1 );
    TxBuffer[2] =  (BYTE)( TxBuffer[5] + 3 );
    TxBuffer[0] =  (BYTE)( TxBuffer[2] + 2 );
#   if defined(DEBUG)
    CA_PRINTF("(send) Invoke Component   Invoke ID %d\n", InvokeID);
    CA_PRINTF("CCBS RemoteUserFree\n");
    CA_PRINTF("RecallMode	 %u\n", RecallMode);
    CA_PRINTF("CCBSReference 0x%04x  %u\n", CCBSReference, CCBSReference);
#   endif
    return InvokeID;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static const BYTE * CCBSErase_Inv =
          (BYTE *)  "\x18"      /* struct Facility data array L‰nge */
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
                            "\x04\x00\x82\x67\x01\x05" /* CCBSErase Object identifier */
                          "\x30"      /* Sequence */
                          "\x00"      /* L‰nge */
                            "\x10"      /* Argument: RecallMode Tag */
                            "\x01"      /* L‰nge */
                              "\x00"      /* RecallMode hier eintragen */
                            "\x02"      /* Argument: CCBSReference Tag */
                            "\x01"      /* L‰nge */
                              "\x00";     /* CCBSReference hier eintragen */
							/* 25. Byte, ab hier folgt Q.931 Info element */

/*-----------------------------------------------------*/
int CCBS_SendErase_Inv(BYTE *TxBuffer, BYTE RecallMode, BYTE CCBSReference, BYTE EraseReason,
							    BYTE *AddressOfB, BYTE *SubaddressOfB, BYTE *BC, BYTE *HLC, BYTE *LLC)
{
    int InvokeID = D3_NextInvokeID();
    BYTE *p;

    memcpy(TxBuffer, CCBSErase_Inv, CCBSErase_Inv[0] + 1);
    TxBuffer[8] = (BYTE)InvokeID;
	TxBuffer[21] = RecallMode;
	TxBuffer[24] = CCBSReference;
	p = &TxBuffer[25];
    p += ADDR_ConvertFacilityPartyNumberAndSubaddress(AddressOfB, SubaddressOfB, p);
	p += CodeQ931InfoElement(p, BC, HLC, LLC);
	*(p++) = ASN1_ENUMERATED;
	*(p++) = 1; /* L‰nge */
	*(p++) = EraseReason;

	/* L‰ngen */
    TxBuffer[18] = (BYTE)( p - &TxBuffer[18] - 1);
    TxBuffer[5] =  (BYTE)( p - &TxBuffer[5]  - 1 );
    TxBuffer[2] =  (BYTE)( TxBuffer[5] + 3 );
    TxBuffer[0] =  (BYTE)( TxBuffer[2] + 2 );
#   if defined(DEBUG)
    CA_PRINTF("(send) Invoke Component   Invoke ID %d\n", InvokeID);
    CA_PRINTF("CCBS Erase\n");
    CA_PRINTF("RecallMode	 %u\n", RecallMode);
    CA_PRINTF("CCBSReference 0x%04x  %u\n", CCBSReference, CCBSReference);
    CA_PRINTF("EraseReason	 %u\n", EraseReason);
#   endif
    return InvokeID;
}



#endif /* #if defined(CCBS_SIP) && defined(TRACE) */


#endif /* #if defined (CCBS) */
