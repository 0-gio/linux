/*--------------------------------------------------------------------------*\
 *
 * $Id: fac_cf.c 1.16 2006/03/21 12:29:38Z strevisany Exp $
 *
 * $Log: fac_cf.c $
 * Revision 1.16  2006/03/21 12:29:38Z  strevisany
 * Revision 1.15  2006/03/20 10:00:05Z  strevisany
 * - CD-Timer stoppen, wenn (Fehler-)Antwort vom Netz
 * Revision 1.14  2006/02/16 18:00:25Z  strevisany
 * - CF fuer NT-Mode geht
 * Revision 1.13  2005/02/03 14:06:26Z  klinde
 * - KL: Facilities auf dem richtigen Controller nach oben melden
 * Revision 1.12  2000/02/21 15:42:18Z  HJOrtmann
 * - KL: nicht zu streng abprüfen
 * Revision 1.11  2000/02/15 10:40:26Z  HJOrtmann
 * - KL: sichere ASN1 Decodierung 
 * Revision 1.10  2000/01/10 15:28:01Z  HJOrtmann
 * - HJO: 3.08-11 mit korrigiertem Facility-Verhalten
 * Revision 1.9  1999/08/02 15:06:21Z  HJOrtmann
 * - HJO: no warnings
 * Revision 1.8  1999/08/02 14:14:02Z  HJOrtmann
 * - HJO/KL: MWCI Vorbereitung
 * Revision 1.7  1999/07/28 13:47:53Z  HJOrtmann
 * - HJO/KL: unbestimmte Längenangabe, CIP bei CCBS, CF fix (leeres IntResult)
 * Revision 1.6  1999/06/29 14:49:27Z  MPommerenke
 * - MaPom/Klinde: signed/unsigned probleme korrigiert
 * Revision 1.5  1999/06/17 10:04:36  MPommerenke
 * - Sven/KLinde/MaPom: Apple Id & Handle für 'Return Error'
 * Revision 1.4  1999/06/15 07:38:10  MPommerenke
 * - Sven/MaPom: Aktivierung/Deaktivierung für alle Rufnummern korigiert
 * Revision 1.3  1999/06/11 09:21:19  MPommerenke
 * - Sven/MaPom: Änderung für Fritz!X  / no bchan
 * Revision 1.2  1999/06/09 13:18:29  MPommerenke
 * - KLinde: #ifdef SUPPL_SERVICE
 * Revision 1.1  1999/06/02 09:04:18  HJOrtmann
 * Initial revision
 *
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
#include "mytimer.h"
#include "lower.h"
#include "fac_cf.h"

#if defined (CF)

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
unsigned CF_HandleInv(unsigned OperationValue, BYTE *p, BYTE *ende,
                  int InvokeID, D3_INFO *pD3Info) {

    D3_SupplServiceINFO *pSupplServInfo;
    D3_CFINFO           *pInfo;
    BYTE                *q;

    pSupplServInfo = (D3_SupplServiceINFO *)MEM_SubAlloc( NULL, sizeof(D3_SupplServiceINFO) );
    if (!pSupplServInfo) return 0;
    memset(pSupplServInfo, 0, sizeof(D3_SupplServiceINFO));
    pSupplServInfo->SupplServiceTyp = TypCF;
    pInfo = &pSupplServInfo->SupplServiceInfo.CFInfo;
    pInfo->SuppServReason = 0;
    pInfo->Operation = (enum _CFOperations)OperationValue;

    switch (OperationValue) {

    case CFActivationStatusNotificationDiv:
        p = ASN1_Value(p);   /* Sequence */
        if (p == 0) return 0;
        pInfo->Procedure = (_cword)ASN1_DecodeInteger(ASN1_Value(p), ASN1_Len(p));
        p = ASN1_Next(p);
        if (p == 0) return 0;
        pInfo->BasicService = (_cword)ASN1_DecodeInteger(ASN1_Value(p), ASN1_Len(p));
        p = ASN1_Next(p);
        if (p == 0) return 0;
        ADDR_ConvertAddress(p, pInfo->ForwardedToNumber,
                               pInfo->ForwardedToSubaddress);
        p = ASN1_Next(p);
        if (p == 0) return 0;
        if (*p != ASN1_NULL) {
            ADDR_ConvertPartyNumber(p, pInfo->ServedUserNumber);
        }
#       if defined(DEBUG)
        CA_PRINTF("CfActivationStatusNotificationDiv\n");
        CA_PRINTF("Procedure %u\n", pInfo->Procedure);
        CA_PRINTF("Basic Service %u\n", pInfo->BasicService);
#       endif
        break;

    case CFDeactivationStatusNotificationDiv:
        p = ASN1_Value(p);   /* Sequence */
        if (p == 0) return 0;
        pInfo->Procedure = (_cword)ASN1_DecodeInteger(ASN1_Value(p), ASN1_Len(p));
        p = ASN1_Next(p);
        if (p == 0) return 0;
        pInfo->BasicService = (_cword)ASN1_DecodeInteger(ASN1_Value(p), ASN1_Len(p));
        p = ASN1_Next(p);
        if (p == 0) return 0;
        if (*p != ASN1_NULL) {
            ADDR_ConvertPartyNumber(p, pInfo->ServedUserNumber);
        }
#       if defined(DEBUG)
        CA_PRINTF("CfDeactivationStatusNotificationDiv\n");
        CA_PRINTF("Procedure %u\n", pInfo->Procedure);
        CA_PRINTF("Basic Service %u\n", pInfo->BasicService);
#       endif
        break;

    case CFDiversionInformation:
        p = ASN1_Value(p);   /* Sequence */
        if (p == 0) return 0;
        pInfo->DiversionReason = (_cword)ASN1_DecodeInteger(ASN1_Value(p), ASN1_Len(p));
        p = ASN1_Next(p);
        if (p == 0) return 0;
        pInfo->BasicService = (_cword)ASN1_DecodeInteger(ASN1_Value(p), ASN1_Len(p));
        p = ASN1_Next(p);
        if (p == 0) return 0;
        while ((p < ende) && (*p != 0)) {
            if ( (*p == ASN1_SEQUENCE) || (*p == ASN1_OCTETSTRING) ) { /* Optional */
                ADDR_ConvertPartySubaddress(p, pInfo->ServedUserSubaddress);
            }
            else if ((*p & 0x1F) == 0) { /* Optional */
                ADDR_ConvertPresentedAddressScreened(ASN1_Value(p), pInfo->CallingNumber,
                                                        pInfo->CallingSubaddress);
            }
            else if ((*p & 0x1F) == 1) { /* Optional */
                ADDR_ConvertPresentedNumberUnscreened(ASN1_Value(p), pInfo->OriginalCalledNumber);
            }
            else if ((*p & 0x1F) == 2) { /* Optional */
                ADDR_ConvertPresentedNumberUnscreened(ASN1_Value(p), pInfo->LastDivertingNumber);
            }
            else if ((*p & 0x1F) == 3) { /* Optional */
                q = ASN1_Value(p);
                if (q == 0) return 0;
                pInfo->LastDivertingReason = (_cword)ASN1_DecodeInteger(ASN1_Value(q), ASN1_Len(q));
            }
            p = ASN1_Next(p);
            if (p == 0) return 0;
        }
        /* das folgende user info wird ignoriert da keine CAPI Entsprechung */

        memcpy(pInfo->CalledPartyNumber, pD3Info->CalledPartyNumber, pD3Info->CalledPartyNumber[0] + 1);
#       if defined(DEBUG)
        CA_PRINTF("CfDiversionInformation\n");
        CA_PRINTF("Basic Service %u\n", pInfo->BasicService);
        CA_PRINTF("Diversion Reason %u\n", pInfo->DiversionReason);
        CA_PRINTF("Last Diverting Reason %u\n", pInfo->LastDivertingReason);
#       endif
        break;

    default:
#       if defined(DEBUG)
        CA_PRINTF("Unbekannte CF Operation value (Inv) %u !!\n", OperationValue);
#       endif
        MEM_SubFree (0, pSupplServInfo);
        return 0;
    }
    CAPI_DEnqueue32(SUPPLSERVICE_IND, D3Data.plci, QUEUE_Ptr2Param(pSupplServInfo), D3_ChanId);
    NOT_USED(InvokeID);
    NOT_USED(ende);
    return 1;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
unsigned CF_HandleRR(unsigned OperationValue, BYTE *p, BYTE *ende, int InvokeID) {

    D3_SupplServiceINFO *pSupplServInfo;
    D3_CFINFO           *pInfo;

    if ( (D3_FacRequestPending != FAC_CF) || (D3_InvokeID != InvokeID) ) {
#       if defined(DEBUG)
        CA_PRINTF ("unexpected CF_RR ");
#       endif
        return 0;
    }

    pSupplServInfo = (D3_SupplServiceINFO *)MEM_SubAlloc( NULL, sizeof(D3_SupplServiceINFO) );
    if (!pSupplServInfo) return 0;
    memset(pSupplServInfo, 0, sizeof(D3_SupplServiceINFO));
    pSupplServInfo->SupplServiceTyp = TypCF;
    pInfo = &pSupplServInfo->SupplServiceInfo.CFInfo;
    /*----- pInfo->InvokeID = InvokeID; -----*/
    pInfo->SuppServReason = 0;
    pInfo->Operation = (enum _CFOperations)OperationValue;
    pInfo->ApplId = D3_FacApplId;
    pInfo->FacilityHandle = D3_FacHandle;

    switch (OperationValue) {
    case CFActivationDiversion:
#       if defined(DEBUG)
        CA_PRINTF("CfActivationDiversion\n");
#       endif
        break;

    case CFDeactivationDiversion:
#       if defined(DEBUG)
        CA_PRINTF("CfDeactivationDiversion");
#       endif
        break;

    case CFInterrogationDiversion: {
        BYTE        *q;
        unsigned    count;

#       if defined(DEBUG)
        CA_PRINTF("InterrogationDiversion");
#       endif
        pInfo->IntResultCount = 0;
        p = ASN1_Value(p);   /*----- set: p zeigt jetzt auf IntResult (falls vorhanden)-----*/
        if (p != 0) {
            /*----- IntResultList ist nicht leer -----*/
            q = p;
            while ((q < ende) && (*q != 0)) {
                pInfo->IntResultCount++;
                q = ASN1_Next(q);
                if (q == 0) return 0;
            }
            if (pInfo->IntResultCount > 0) {
                pInfo->IntResult = (D3_CFINTRESULT *)MEM_SubAlloc( NULL, sizeof(D3_CFINTRESULT) * pInfo->IntResultCount );
                count = 0;
                while ( (p < ende) && (*p != 0) ) {
                    q = ASN1_Value(p);   /*----- served user number -----*/
                    if (q == 0) return 0;
                    if (*q != ASN1_NULL)
                        ADDR_ConvertPartyNumber(q, pInfo->IntResult[count].ServedUserNumber);
                    q = ASN1_Next(q);    /*----- basic service -----*/
                    if (q == 0) return 0;
                    pInfo->IntResult[count].BasicService = (_cword)ASN1_DecodeInteger(ASN1_Value(q), ASN1_Len(q));
                    q = ASN1_Next(q);    /*----- procedure -----*/
                    if (q == 0) return 0;
                    pInfo->IntResult[count].Procedure = (_cword)ASN1_DecodeInteger(ASN1_Value(q), ASN1_Len(q));
                    q = ASN1_Next(q);    /*----- forwarded to address -----*/
                    if (q == 0) return 0;
                    ADDR_ConvertAddress(q, pInfo->IntResult[count].ForwardedToNumber,
                                           pInfo->IntResult[count].ForwardedToSubaddress);
                    count++;
                    p = ASN1_Next(p);
                    if (p == 0) return 0;
                }
            }
        }
        break;
    }
    case CFInterrogateServedUserNumbers: {
        BYTE        *q;
        unsigned    count;

#       if defined(DEBUG)
        CA_PRINTF("InterrogateServedUserNumbers\n");
#       endif
        pInfo->ServedUserNumberCount = 0;
        p = ASN1_Value(p);   /*----- set: p zeigt jetzt auf PartyNumber (falls vorhanden)-----*/
        if (p != 0) {
            q = p;
            while ((q < ende) && (*q != 0)) {
                pInfo->ServedUserNumberCount++;
                q = ASN1_Next(q);
                if (q == 0) return 0;
            }
            if (pInfo->ServedUserNumberCount > 0) {
                pInfo->ServedUserNumberList = (D3_CFSERVEDUSERNUMBER *)MEM_SubAlloc( NULL, sizeof(D3_CFSERVEDUSERNUMBER) * pInfo->ServedUserNumberCount );
                count = 0;
                while ((p < ende) && (*p != 0)) {
                    ADDR_ConvertPartyNumber(p, pInfo->ServedUserNumberList[count].ServedUserNumber);
                    count++;
                    p = ASN1_Next(p);
                    if (p == 0) return 0;
                }
            }
        }
        break;
    }
    case CFCallDeflection:
#       if defined(DEBUG)
        CA_PRINTF("CallDeflection\n");
#       endif
        break;

    default:
#       if defined(DEBUG)
        CA_PRINTF("Unbekannte CF Operation value (RR) %u !!\n", OperationValue);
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
void CF_HandleError(unsigned ErrorValue, BYTE *p, BYTE *ende,
                    int InvokeID) {

    D3_SupplServiceINFO *pSupplServInfo;
    D3_CFINFO           *pInfo;

    pSupplServInfo = (D3_SupplServiceINFO *)MEM_SubAlloc( NULL, sizeof(D3_SupplServiceINFO) );
    if (!pSupplServInfo) return;
    memset(pSupplServInfo, 0, sizeof(D3_SupplServiceINFO));
    pSupplServInfo->SupplServiceTyp = TypCF;
    pInfo = &pSupplServInfo->SupplServiceInfo.CFInfo;
    pInfo->SuppServReason = (_cword)ErrorValue;
    pInfo->Operation = (enum _CFOperations)D3_FacOperationValue;
    pInfo->ApplId = D3_FacApplId;
    pInfo->FacilityHandle = D3_FacHandle;

    switch(D3_FacOperationValue) {
    case CFActivationDiversion:
#       if defined(DEBUG)
        CA_PRINTF("CFActivationDiversion");
#       endif
        break;
    case CFDeactivationDiversion:
#       if defined(DEBUG)
        CA_PRINTF("CFDeactivationDiversion");
#       endif
        break;
    case CFInterrogationDiversion:
#       if defined(DEBUG)
        CA_PRINTF("CFInterrogationDiversion");
#       endif
        break;
    case CFInterrogateServedUserNumbers:
#       if defined(DEBUG)
        CA_PRINTF("CFInterrogateServedUserNumbers\n");
#       endif
        break;
    case CFCallDeflection:
	    if (D3Data.plci != NO_PLCI) D3_SetTimer(D3_ChanId, 0, 0, (BYTE) D3Data.plci, 0);
#       if defined(DEBUG)
        CA_PRINTF("CFCallDeflection");
#       endif
        break;
    default:
#       if !defined(NDEBUG)
        CA_PRINTF("Unbekanntes CF RE/Rej %u !!", ErrorValue);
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
  ##########################################################################
  ##########################################################################
\*##########################################################################*/

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static const BYTE *ActivationDiversionString_Inv =
            (BYTE *)"\x00"      /* struct Facility data array L„nge */
                      "\x1C"      /* Facility Info Element */
                      "\x00"      /* L„nge */
                        "\x91"      /* Remote Operations Protocol */
                        "\xA1"      /* Invoke Component */
                        "\x00";     /* L„nge */
/*-----------------------------------------------------*/
int CF_SendActivate_Inv(BYTE *TxBuffer,
                        int   InvokeID,
                             BYTE  TypeOfCF,
                             BYTE  BasicService,
                             BYTE *ServedUserNumber,
                             BYTE *ForwardedToNumber,
                             BYTE *ForwardedToSubaddress) {

    BYTE                AddressDigits[21];
    BYTE                SubaddressDigits[21];
    BYTE                *p;
    int                 len;
    ADDR_TAddressData   ad;
    BYTE                *SequenceLen;

    memset(&ad, 0, sizeof(ad));
    memcpy(TxBuffer, ActivationDiversionString_Inv, 6);
    p = &TxBuffer[6] + ASN1_CodeInteger(&TxBuffer[6], InvokeID, ASN1_INTEGER);
    p += ASN1_CodeInteger(p, CFActivationDiversion, ASN1_INTEGER);
    /*----- Argument -----*/
    *(p++) = (ASN1_SEQUENCE | ASN1_CONSTRUCTED);  /*----- Sequence -----*/
    SequenceLen = p++;
    p += ASN1_CodeInteger(p, TypeOfCF, ASN1_ENUMERATED);
    p += ASN1_CodeInteger(p, BasicService, ASN1_ENUMERATED);
    if (ForwardedToNumber[0] >= 4) {
        ad.PartyNumber = (ADDR_TPartyNumber)ForwardedToNumber[1];
        ad.PublicTypeOfNumber = (ADDR_TPublicTypeOfNumber)((ForwardedToNumber[2] & 0x70) >> 4);
        AddressDigits[0] = (BYTE)(ForwardedToNumber[0] - 3);
        if (AddressDigits[0] > 20)
            AddressDigits[0] = 20;
        memcpy(&AddressDigits[1], &ForwardedToNumber[4], AddressDigits[0]);
        ad.NumberDigits = AddressDigits;
        if (ForwardedToSubaddress[0] >= 2) {
            ad.AddPartySubaddress = 1;
            if ((ForwardedToSubaddress[1] & 0x70) == 0)
                ad.PartySubaddress = PS_NSAPSubaddress;
            else
                ad.PartySubaddress = PS_UserSpecifiedSubaddress;
            if ((ForwardedToSubaddress[1] & 0x08) != 0) {
                ad.AddOddCountIndicator = 1;
                ad.OddCountIndicator = 1;
            }
            SubaddressDigits[0] = (BYTE)(ForwardedToSubaddress[0] - 1);
            if (SubaddressDigits[0] > 20)
                SubaddressDigits[0] = 20;
            memcpy(&SubaddressDigits[1], &ForwardedToSubaddress[2], SubaddressDigits[0]);
            ad.Subaddress = SubaddressDigits;
        }
        len = ADDR_BuildAddress(&ad, p);
        p += len;
    }
    else {
        /*----- fehlerhafte Kodierung: keine Forward-Nummer angegeben -----*/
    }

    if ((ServedUserNumber == 0) || (ServedUserNumber[0] == 0)) {
        /*----- Rufumleitung gilt fr alle Nummern -----*/
        *(p++) = ASN1_NULL;
        *(p++) = 0;   /*----- L„nge -----*/
    }
    else if (ServedUserNumber[0] >= 4) {
        memset(&ad, 0, sizeof(ADDR_TAddressData));
        ad.PartyNumber = (ADDR_TPartyNumber)ServedUserNumber[1];
        ad.PublicTypeOfNumber = (ADDR_TPublicTypeOfNumber)((ServedUserNumber[2] & 0x70) >> 4);
        AddressDigits[0] = (BYTE)(ServedUserNumber[0] - 3);
        if (AddressDigits[0] > 20)
            AddressDigits[0] = 20;
        memcpy(&AddressDigits[1], &ServedUserNumber[4], AddressDigits[0]);
        ad.NumberDigits = AddressDigits;
        len = ADDR_BuildPartyNumber(&ad, p);
        p += len;
    }
    else {
        /*----- fehlerhafte Kodierung der ServedUserNumber -----*/
    }
    /*----- L„ngenberechnungen -----*/
    *SequenceLen = (BYTE)(p - SequenceLen - 1);
    TxBuffer[5] = (BYTE)(p - TxBuffer - 6);   /*----- L„nge Invoke Component -----*/
    TxBuffer[2] = (BYTE)(TxBuffer[5] + 3);    /*----- L„nge Facility Info Element -----*/
    TxBuffer[0] = (BYTE)(TxBuffer[2] + 2);    /*----- L„nge Facility Data Array -----*/

#   if defined(DEBUG)
    CA_PRINTF("(send) Invoke Component   Invoke ID %d\n", InvokeID);
    CA_PRINTF("CF_Activate_Inv\n");
    CA_PRINTF("TypeOfCF %u\n", TypeOfCF);
    CA_PRINTF("BasicService %u\n", BasicService);
#   endif
    D3_FacOperationClass = OC_LOCAL;
    D3_FacOperationValue = CFActivationDiversion;
    return InvokeID;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static const BYTE *DeactivationDiversionString_Inv =
            (BYTE *)"\x00"      /* struct Facility data array L„nge */
                      "\x1C"      /* Facility Info Element */
                      "\x00"      /* L„nge */
                        "\x91"      /* Remote Operations Protocol */
                        "\xA1"      /* Invoke Component */
                        "\x00";     /* L„nge */
/*-----------------------------------------------------*/
int CF_SendDeactivate_Inv(BYTE *TxBuffer,
                          int   InvokeID,
                          BYTE  TypeOfCF,
                          BYTE  BasicService,
                          BYTE *ServedUserNumber) {

    ADDR_TAddressData   ad;
    BYTE                AddressDigits[21];
    BYTE                *p;
    int                 len;
    BYTE                *SequenceLen;

    memset(&ad, 0, sizeof(ad));
    memcpy(TxBuffer, DeactivationDiversionString_Inv, 6);
    p = &TxBuffer[6] + ASN1_CodeInteger(&TxBuffer[6], InvokeID, ASN1_INTEGER);
    p += ASN1_CodeInteger(p, CFDeactivationDiversion, ASN1_INTEGER);
    /*----- Argument -----*/
    *(p++) = (ASN1_SEQUENCE | ASN1_CONSTRUCTED);  /*----- Sequence -----*/
    SequenceLen = p++;
    p += ASN1_CodeInteger(p, TypeOfCF, ASN1_ENUMERATED);
    p += ASN1_CodeInteger(p, BasicService, ASN1_ENUMERATED);

    if ((ServedUserNumber == 0) || (ServedUserNumber[0] == 0)) {
        /*----- Deaktivierung gilt fr alle Nummern -----*/
        *(p++) = ASN1_NULL;
        *(p++) = 0;   /*----- L„nge -----*/
    }
    else if (ServedUserNumber[0] >= 4) {
        memset(&ad, 0, sizeof(ADDR_TAddressData));
        ad.PartyNumber = (ADDR_TPartyNumber)ServedUserNumber[1];
        ad.PublicTypeOfNumber = (ADDR_TPublicTypeOfNumber)((ServedUserNumber[2] & 0x70) >> 4);
        AddressDigits[0] = (BYTE)(ServedUserNumber[0] - 3);
        if (AddressDigits[0] > 20)
            AddressDigits[0] = 20;
        memcpy(&AddressDigits[1], &ServedUserNumber[4], AddressDigits[0]);
        ad.NumberDigits = AddressDigits;
        len = ADDR_BuildPartyNumber(&ad, p);
        p += len;
    }
    else {
        /*----- fehlerhafte Kodierung der ServedUserNumber -----*/
    }
    /*----- L„ngenberechnungen -----*/
    *SequenceLen = (BYTE)(p - SequenceLen - 1);
    TxBuffer[5] = (BYTE)(p - TxBuffer - 6);   /*----- L„nge Invoke Component -----*/
    TxBuffer[2] = (BYTE)(TxBuffer[5] + 3);    /*----- L„nge Facility Info Element -----*/
    TxBuffer[0] = (BYTE)(TxBuffer[2] + 2);    /*----- L„nge Facility Data Array -----*/

#   if defined(DEBUG)
    CA_PRINTF("(send) Invoke Component   Invoke ID %d\n", InvokeID);
    CA_PRINTF("CF_Deactivate_Inv\n");
    CA_PRINTF("TypeOfCF %u\n", TypeOfCF);
    CA_PRINTF("BasicService %u\n", BasicService);
#   endif
    D3_FacOperationClass = OC_LOCAL;
    D3_FacOperationValue = CFDeactivationDiversion;
    return InvokeID;
}

/*--------------------------------------------------------------------------*\
  CF Interrogate Parameters
\*--------------------------------------------------------------------------*/
static const BYTE *InterrogationDiversionString_Inv =
            (BYTE *)"\x00"      /* struct Facility data array L„nge */
                      "\x1C"      /* Facility Info Element */
                      "\x00"      /* L„nge */
                        "\x91"      /* Remote Operations Protocol */
                        "\xA1"      /* Invoke Component */
                        "\x00";     /* L„nge */
/*-----------------------------------------------------*/
int CF_SendInterrogationDiversion_Inv(BYTE *TxBuffer,
                                      int   InvokeID,
                                      BYTE  TypeOfCF,
                                      BYTE  BasicService,
                                      BYTE *ServedUserNumber) {

    ADDR_TAddressData   ad;
    BYTE                AddressDigits[21];
    BYTE                *p;
    int                 len;
    BYTE                *SequenceLen;

    memset(&ad, 0, sizeof(ad));
    memcpy(TxBuffer, InterrogationDiversionString_Inv, 6);
    p = &TxBuffer[6] + ASN1_CodeInteger(&TxBuffer[6], InvokeID, ASN1_INTEGER);
    p += ASN1_CodeInteger(p, CFInterrogationDiversion, ASN1_INTEGER);
    /*----- Argument -----*/
    *(p++) = (ASN1_SEQUENCE | ASN1_CONSTRUCTED);  /*----- Sequence -----*/
    SequenceLen = p++;
    p += ASN1_CodeInteger(p, TypeOfCF, ASN1_ENUMERATED);
    p += ASN1_CodeInteger(p, BasicService, ASN1_ENUMERATED);

    if ((ServedUserNumber == 0) || (ServedUserNumber[0] == 0)) {
        /*----- Abfrage gilt fr alle Nummern -----*/
        *(p++) = ASN1_NULL;
        *(p++) = 0;   /*----- L„nge -----*/
    }
    else if (ServedUserNumber[0] >= 4) {
        memset(&ad, 0, sizeof(ADDR_TAddressData));
        ad.PartyNumber = (ADDR_TPartyNumber)ServedUserNumber[1];
        ad.PublicTypeOfNumber = (ADDR_TPublicTypeOfNumber)((ServedUserNumber[2] & 0x70) >> 4);
        AddressDigits[0] = (BYTE)(ServedUserNumber[0] - 3);
        if (AddressDigits[0] > 20)
            AddressDigits[0] = 20;
        memcpy(&AddressDigits[1], &ServedUserNumber[4], AddressDigits[0]);
        ad.NumberDigits = AddressDigits;
        len = ADDR_BuildPartyNumber(&ad, p);
        p += len;
    }
#   if defined(DEBUG)
    else {
        /*----- fehlerhafte Kodierung der ServedUserNumber -----*/
        CA_PRINTF("fehlerhafte Kodierung der ServedUserNumber\n");
    }
#   endif
    /*----- L„ngenberechnungen -----*/
    *SequenceLen = (BYTE)(p - SequenceLen - 1);
    TxBuffer[5] = (BYTE)(p - TxBuffer - 6);   /*----- L„nge Invoke Component -----*/
    TxBuffer[2] = (BYTE)(TxBuffer[5] + 3);    /*----- L„nge Facility Info Element -----*/
    TxBuffer[0] = (BYTE)(TxBuffer[2] + 2);    /*----- L„nge Facility Data Array -----*/

#   if defined(DEBUG)
    CA_PRINTF("(send) Invoke Component   Invoke ID %d\n", InvokeID);
    CA_PRINTF("CF_Interrogate_Parameters\n");
    CA_PRINTF("TypeOfCF %u\n", TypeOfCF);
    CA_PRINTF("BasicService %u\n", BasicService);
#   endif
    D3_FacOperationClass = OC_LOCAL;
    D3_FacOperationValue = CFInterrogationDiversion;
    return InvokeID;
}

/*--------------------------------------------------------------------------*\
  CF Interrogate Numbers
\*--------------------------------------------------------------------------*/
static const BYTE * InterrogateServedUserNumbersString_Inv =
           (BYTE *) "\x00"      /* struct Facility data array L„nge */
                      "\x1C"      /* Facility Info Element */
                      "\x00"      /* L„nge */
                        "\x91"      /* Remote Operations Protocol */
                        "\xA1"      /* Invoke Component */
                        "\x00";     /* L„nge */
/*-----------------------------------------------------*/
int CF_SendInterrogateServedUserNumbers_Inv(BYTE *TxBuffer,
                                            int   InvokeID) {

    BYTE            *p;

    memcpy(TxBuffer, InterrogateServedUserNumbersString_Inv, 6);
    p = &TxBuffer[6] + ASN1_CodeInteger(&TxBuffer[6], InvokeID, ASN1_INTEGER);
    p += ASN1_CodeInteger(p, CFInterrogateServedUserNumbers, ASN1_INTEGER);

    TxBuffer[5] = (BYTE)(p - TxBuffer - 6);   /*----- L„nge Invoke Component -----*/
    TxBuffer[2] = (BYTE)(TxBuffer[5] + 3);    /*----- L„nge Facility Info Element -----*/
    TxBuffer[0] = (BYTE)(TxBuffer[2] + 2);    /*----- L„nge Facility Data Array -----*/

#   if defined(DEBUG)
    CA_PRINTF("(send) Invoke Component   Invoke ID %d  0x%04x\n", InvokeID, InvokeID);
    CA_PRINTF("CF Interrogate Served User Numbers\n");
#   endif
    D3_FacOperationClass = OC_LOCAL;
    D3_FacOperationValue = CFInterrogateServedUserNumbers;
    return InvokeID;
}

/*--------------------------------------------------------------------------*\
  CD
\*--------------------------------------------------------------------------*/
static const BYTE *CallDeflectionString_Inv =
            (BYTE *)"\x00"      /* struct Facility data array L„nge */
                      "\x1C"      /* Facility Info Element */
                      "\x00"      /* L„nge */
                        "\x91"      /* Remote Operations Protocol */
                        "\xA1"      /* Invoke Component */
                        "\x00";     /* L„nge */
/*-----------------------------------------------------*/
int CF_SendCD_Inv(BYTE *TxBuffer,
                       BYTE  PresentationAllowed,
                       BYTE *DeflectedToNumber,
                       BYTE *DeflectedToSubaddress) {

    ADDR_TAddressData   ad;
    BYTE                AddressDigits[21];
    BYTE                SubaddressDigits[21];
    BYTE                *p;
    int                 len;
    int                 InvokeID = D3_NextInvokeID();
    BYTE                *SequenceLen;

    memset(&ad, 0, sizeof(ad));
    memcpy(TxBuffer, CallDeflectionString_Inv, 6);
    p = &TxBuffer[6] + ASN1_CodeInteger(&TxBuffer[6], InvokeID, ASN1_INTEGER);
    p += ASN1_CodeInteger(p, CFCallDeflection, ASN1_INTEGER);

    /*----- Argument -----*/
    *(p++) = (ASN1_SEQUENCE | ASN1_CONSTRUCTED);  /*----- Sequence -----*/
    SequenceLen = p++;
    if (DeflectedToNumber[0] >= 4) {
        ad.PartyNumber = (ADDR_TPartyNumber)DeflectedToNumber[1];
        ad.PublicTypeOfNumber = (ADDR_TPublicTypeOfNumber)((DeflectedToNumber[2] & 0x70) >> 4);
        AddressDigits[0] = (BYTE)(DeflectedToNumber[0] - 3);
        if (AddressDigits[0] > 20)
            AddressDigits[0] = 20;
        memcpy(&AddressDigits[1], &DeflectedToNumber[4], AddressDigits[0]);
        ad.NumberDigits = AddressDigits;
        if (DeflectedToSubaddress[0] >= 2) {
            ad.AddPartySubaddress = 1;
            if ((DeflectedToSubaddress[1] & 0x70) == 0)
                ad.PartySubaddress = PS_NSAPSubaddress;
            else
                ad.PartySubaddress = PS_UserSpecifiedSubaddress;
            if ((DeflectedToSubaddress[1] & 0x08) != 0) {
                ad.AddOddCountIndicator = 1;
                ad.OddCountIndicator = 1;
            }
            SubaddressDigits[0] = (BYTE)(DeflectedToSubaddress[0] - 1);
            if (SubaddressDigits[0] > 20)
                SubaddressDigits[0] = 20;
            memcpy(&SubaddressDigits[1], &DeflectedToSubaddress[2], SubaddressDigits[0]);
            ad.Subaddress = SubaddressDigits;
        }
        len = ADDR_BuildAddress(&ad, p);
        p += len;
    }
    else {
        /*----- fehlerhafte Kodierung: keine Forward-Nummer angegeben -----*/
    }
    *(p++) = ASN1_BOOLEAN;
    *(p++) = 1; /*----- L„nge -----*/
    *(p++) = PresentationAllowed;

    /*----- L„ngenberechnungen -----*/
    *SequenceLen = (BYTE)(p - SequenceLen - 1);
    TxBuffer[5] = (BYTE)(p - TxBuffer - 6);   /*----- L„nge Invoke Component -----*/
    TxBuffer[2] = (BYTE)(TxBuffer[5] + 3);    /*----- L„nge Facility Info Element -----*/
    TxBuffer[0] = (BYTE)(TxBuffer[2] + 2);    /*----- L„nge Facility Data Array -----*/

#   if defined(DEBUG)
    CA_PRINTF("(send) Invoke Component   Invoke ID %d\n", InvokeID);
    CA_PRINTF("CF Call Deflection\n");
    CA_PRINTF("PresentationAllowed %u\n", PresentationAllowed);
#   endif
    D3_FacOperationClass = OC_LOCAL;
    D3_FacOperationValue = CFCallDeflection;
    return InvokeID;
}


#else   /* defined (CF) */
static unsigned CF_NOT_SUPPORTED;
#endif  /* defined (CF) */
