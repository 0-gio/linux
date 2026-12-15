/*--------------------------------------------------------------------------*\
    Modul : fac_mwi.c  created at  Fri 23-Jul-1999 14:13:42 by klinde
    $Id: fac_mwi.c 1.12 2006/02/16 18:00:25Z strevisany Exp $
    $Log: fac_mwi.c $
    Revision 1.12  2006/02/16 18:00:25Z  strevisany
    - CF fuer NT-Mode geht
    Revision 1.11  2005/11/24 13:57:29Z  strevisany
    Revision 1.10  2005/11/24 13:12:34Z  strevisany
    Revision 1.9  2005/11/01 14:37:12Z  strevisany
    - MWI-Typen richtig
    Revision 1.8  2005/02/03 14:06:26Z  klinde
    - KL: Facilities auf dem richtigen Controller nach oben melden
    Revision 1.7  2001/01/04 10:48:19Z  klinde
    - KL/ST: MWI Endlosschleife gefixt
             MWI Called Party Number Erweiterung
    Revision 1.6  2000/11/17 14:08:04Z  HJOrtmann
    - KL: bugfix
    Revision 1.5  2000/02/21 15:42:19Z  HJOrtmann
    - KL: nicht zu streng abprüfen
    Revision 1.4  2000/02/15 10:40:27Z  HJOrtmann
    - KL: sichere ASN1 Decodierung 
    Revision 1.3  2000/01/10 15:28:01Z  HJOrtmann
    - HJO: 3.08-11 mit korrigiertem Facility-Verhalten
    Revision 1.2  1999/08/04 15:41:53Z  HJOrtmann
    - HJO/SvenT: D3 Timermodell wg. C4 u.a.
    Revision 1.1  1999/08/02 14:57:50Z  HJOrtmann
    Initial revision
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
#include "fac_mwi.h"

#if defined (MWI)


/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
unsigned MWI_HandleInv(unsigned OperationValue, BYTE *p, D3_INFO *pD3Info) {

    D3_SupplServiceINFO *pSupplServInfo;
    D3_MWIINFO          *pInfo;
    int                 len;
    BYTE                *q, *r;

    pSupplServInfo = (D3_SupplServiceINFO *)MEM_SubAlloc( NULL, sizeof(D3_SupplServiceINFO) );
    if (!pSupplServInfo) return 0;
    memset(pSupplServInfo, 0, sizeof(D3_SupplServiceINFO));
    pSupplServInfo->SupplServiceTyp = TypMWI;
    pInfo = &pSupplServInfo->SupplServiceInfo.MWIInfo;
    pInfo->SuppServReason = 0;
    pInfo->Operation = (enum _MWIOperations)OperationValue;

    switch (OperationValue) {

    case MWIIndicate:
        pInfo->NumberOfMessages = -1l;      /* optionales Element initialisieren */
        pInfo->MessageStatus = (_cword)-1;          /* optionales Element initialisieren */
        pInfo->BasicService = (_cword)-1;           /* optionales Element initialisieren */
        if (ASN1_Len(p) != 0) {   /* leere Sequence erlaubt laut Spec */
            q = ASN1_Value(p);   /* Sequence */
            if (q == 0) return 0;
            while ((q < ASN1_Next(p)) && (*q != 0)) {
                switch (*q & 0x1F) {
                /* Alle hier abgefragten Items sind EXPLICIT kodiert !! */
                case 1:  /* Controlling User Number */
                    ADDR_ConvertPartyNumber(ASN1_Value(q), pInfo->ControllingUserNumber);
                    break;
                case 2:  /* Basic Service */
                    r = ASN1_Value(q);
                    if (r == 0) return 0;
                    pInfo->BasicService = (_cword)ASN1_DecodeInteger(ASN1_Value(r), ASN1_Len(r));
                    break;
                case 3:  /* Number Of Messages */
                    r = ASN1_Value(q);
                    if (r == 0) return 0;
                    pInfo->NumberOfMessages = (unsigned)ASN1_DecodeInteger(ASN1_Value(r), ASN1_Len(r));
                    break;
                case 4:  /* Controlling User Provided Number */
                    ADDR_ConvertPartyNumber(ASN1_Value(q), pInfo->ControllingUserProvidedNumber);
                    break;
                case 5:  /* Generalized time */
                    r = ASN1_Value(q);
                    if (r == 0) return 0;
                    len = ASN1_Len(r);
                    if (len == 0) return 0;
                    if (len > CAP20_GENERALIZEDTIME_LEN)
                        len = CAP20_GENERALIZEDTIME_LEN;
                    r = ASN1_Value(r);
                    if (r == 0) return 0;
                    memcpy(pInfo->GeneralizedTime+1, r, len);
                    pInfo->GeneralizedTime[0] =  (BYTE)len;
                    break;
                case 6:  /* Message ID */
                    r = ASN1_Value(q);  /* dies geschieht wegen der EXPLICIT Kodierung */
                    if (r == 0) return 0;
                    r = ASN1_Value(r);  /* und dies weil der Inhalt eine Sequence ist */
                    if (r == 0) return 0;
                    pInfo->MessageReference = (_cword)ASN1_DecodeInteger(ASN1_Value(r), ASN1_Len(r));
                    r = ASN1_Next(r);
                    if (r == 0) return 0;
                    pInfo->MessageStatus = (_cword)ASN1_DecodeInteger(ASN1_Value(r), ASN1_Len(r));
                    break;
                }
                q = ASN1_Next(q);
                if (q == 0) return 0;
            }
        }
        memcpy(pInfo->CalledPartyNumber, pD3Info->CalledPartyNumber, pD3Info->CalledPartyNumber[0] + 1);
#       if defined(DEBUG)
        CA_PRINTF("MWI Indicate\n");
        CA_PRINTF("Basic Service = %d\n", pInfo->BasicService);
        CA_PRINTF("Number Of Messages = 0x%08lx\n", (unsigned long)pInfo->NumberOfMessages);
        CA_PRINTF("Message Reference = 0x%04x\n", pInfo->MessageReference);
        CA_PRINTF("Message Status = %d\n", pInfo->MessageStatus);
#       endif
        break;

    default:
#       if !defined(NDEBUG)
        CA_PRINTF("Unbekannte MWI Operation value (Inv) %u !!\n", OperationValue);
#       endif
        MEM_SubFree (0, pSupplServInfo);
        return 0;
    }
    CAPI_DEnqueue32(SUPPLSERVICE_IND, D3Data.plci, QUEUE_Ptr2Param(pSupplServInfo), D3_ChanId);
    return 1;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
unsigned MWI_HandleRR(unsigned OperationValue, BYTE *p, int InvokeID) {

    D3_SupplServiceINFO *pSupplServInfo;
    D3_MWIINFO          *pInfo;

    if ( (D3_FacRequestPending != FAC_MWI) || (D3_InvokeID != InvokeID) ) {
#       if defined(DEBUG)
        CA_PRINTF ("unexpected MWI_RR ");
#       endif
        return 0;
    }

    pSupplServInfo = (D3_SupplServiceINFO *)MEM_SubAlloc( NULL, sizeof(D3_SupplServiceINFO) );
    if (!pSupplServInfo) return 0;
    memset(pSupplServInfo, 0, sizeof(D3_SupplServiceINFO));
    pSupplServInfo->SupplServiceTyp = TypMWI;
    pInfo = &pSupplServInfo->SupplServiceInfo.MWIInfo;
    pInfo->SuppServReason = 0;
    pInfo->ApplId = D3_FacApplId;
    pInfo->Operation = (enum _MWIOperations)OperationValue;

    switch(OperationValue) {

    case MWIActivate:
#       if defined(DEBUG)
        CA_PRINTF("MWI Activate\n");
#       endif
        break;
    case MWIDeactivate:
#       if defined(DEBUG)
        CA_PRINTF("MWI Deactivate\n");
#       endif
        break;
    default:
#       if !defined(NDEBUG)
        CA_PRINTF("Unbekannte MWI Operation value (RR) %u !!\n", OperationValue);
#       endif
        MEM_SubFree (0, pSupplServInfo);
        return 0;
    }
    CAPI_DEnqueue32(SUPPLSERVICE_IND, D3Data.plci, QUEUE_Ptr2Param(pSupplServInfo), D3_ChanId);
    D3_FacRequestPending = FAC_NOTHING;
    NOT_USED(p);
    return 1;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void MWI_HandleError(unsigned ErrorValue) {

    D3_SupplServiceINFO *pSupplServInfo;
    D3_MWIINFO         *pInfo;

    pSupplServInfo = (D3_SupplServiceINFO *)MEM_SubAlloc( NULL, sizeof(D3_SupplServiceINFO) );
    if (!pSupplServInfo) return;
    memset(pSupplServInfo, 0, sizeof(D3_SupplServiceINFO));
    pSupplServInfo->SupplServiceTyp = TypMWI;
    pInfo = &pSupplServInfo->SupplServiceInfo.MWIInfo;
    pInfo->SuppServReason = (_cword)ErrorValue;
    pInfo->ApplId = D3_FacApplId;
    pInfo->Operation = (enum _MWIOperations)D3_FacOperationValue;

    switch(D3_FacOperationValue) {

    case MWIActivate:
#       if defined(DEBUG)
        CA_PRINTF("MWI Activate\n");
#       endif
        break;
    case MWIDeactivate:
#       if defined(DEBUG)
        CA_PRINTF("MWI Deactivate\n");
#       endif
        break;
    default:
#       if !defined(NDEBUG)
        CA_PRINTF("Unbekannte MWI Operation value (Rej) %u !!\n", ErrorValue);
#       endif
        MEM_SubFree (0, pSupplServInfo);
        return;
    }
    D3_FacRequestPending = FAC_NOTHING;
    CAPI_DEnqueue32(SUPPLSERVICE_IND, D3Data.plci, QUEUE_Ptr2Param(pSupplServInfo), D3_ChanId);
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static const BYTE *ActivateString_Inv =
            (BYTE *)"\x00"      /* struct Facility data array L„nge */
                      "\x1C"      /* Facility Info Element */
                      "\x00"      /* L„nge */
                        "\x91"      /* Remote Operations Protocol */
                        "\xA1"      /* Invoke Component */
                        "\x00";     /* L„nge */
/*-----------------------------------------------------*/
int MWI_Activate_Inv(BYTE  *TxBuffer,
                     int    InvokeID,
                     BYTE  *ReceivingUserNumber,
                     _cword BasicService,
                     BYTE  *ControllingUserNumber,
                     long   NumberOfMessages,
                     BYTE  *ControllingUserProvidedNumber,
                     BYTE  *GeneralizedTime,
                     _cword MessageReference,
                     _cword MessageStatus,
                     _cword InvocationMode ) {

    BYTE                *p, *dummy;
    BYTE                *SequenceLen;
    int                 len;

    memcpy(TxBuffer, ActivateString_Inv, 6);
    p = &TxBuffer[6] + ASN1_CodeInteger(&TxBuffer[6], InvokeID, ASN1_INTEGER);
    memcpy(p, "\x06\x06\x04\x00\x85\x69\x01\x01", 8);   /* MWI Activate Objectidentifier */
    p += 8;
    /*----- Argument -----*/
    *(p++) = (ASN1_SEQUENCE | ASN1_CONSTRUCTED);  /*----- Sequence -----*/
    SequenceLen = p++;
    p += ADDR_ConvertFacilityPartyNumber(ReceivingUserNumber, p);
    p += ASN1_CodeInteger(p, (unsigned long)BasicService, ASN1_ENUMERATED);

    if ( (len = ADDR_ConvertFacilityPartyNumber(ControllingUserNumber, p + 2)) != 0 ) {
        p[0] = (BYTE)(ASN1_CONTEXTSPECIFIC | ASN1_CONSTRUCTED | 1);
        p[1] = (BYTE)len;
        p += len + 2;
    }
    if (NumberOfMessages != -1l) {
        len = ASN1_CodeInteger(p + 2, NumberOfMessages, ASN1_INTEGER);
        p[0] = (BYTE)(ASN1_CONTEXTSPECIFIC | ASN1_CONSTRUCTED | 2);
        p[1] = (BYTE)len;
        p += len + 2;
    }
    if ( (len = ADDR_ConvertFacilityPartyNumber(ControllingUserProvidedNumber, p + 2)) != 0 ) {
        p[0] = (BYTE)(ASN1_CONTEXTSPECIFIC | ASN1_CONSTRUCTED | 3);
        p[1] = (BYTE)len;
        p += len + 2;
    }
    if (GeneralizedTime[0] != 0) {
        p[0] = (BYTE)(ASN1_CONTEXTSPECIFIC | ASN1_CONSTRUCTED | 4);
        p[1] = (BYTE)(GeneralizedTime[0] + 2);
        /* ab  hier Kodierung der Generalized Time */
        p[2] = (BYTE)(ASN1_UNIVERSAL | 24);
        memcpy(&p[3], GeneralizedTime, GeneralizedTime[0] + 1);
        p += GeneralizedTime[0] + 4;
    }
    if (MessageStatus != 0xffff) {
        dummy = p;
        p[0] = (BYTE)(ASN1_CONTEXTSPECIFIC | ASN1_CONSTRUCTED | 5);
        /* L„nge wird sp„ter eingetragen */
        p[2] = (BYTE)(ASN1_SEQUENCE | ASN1_CONSTRUCTED);
        /* L„nge wird sp„ter eingetragen */
        p += 4;
        p += ASN1_CodeInteger(p, (unsigned long)MessageReference, ASN1_INTEGER);
        p += ASN1_CodeInteger(p, (unsigned long)MessageStatus, ASN1_ENUMERATED);
        dummy[3] = (BYTE)(p - dummy - 4);
        dummy[1] = (BYTE)(dummy[3] + 2);
    }
    if (InvocationMode != 0xffff) {
        len = ASN1_CodeInteger(p + 2, (unsigned long)InvocationMode, ASN1_ENUMERATED);
        p[0] = (BYTE)(ASN1_CONTEXTSPECIFIC | ASN1_CONSTRUCTED | 6);
        p[1] = (BYTE)len;
        p += len + 2;
    }
    /*----- L„ngenberechnungen -----*/
    *SequenceLen = (BYTE)(p - SequenceLen - 1);
    TxBuffer[5] = (BYTE)(p - TxBuffer - 6);   /*----- L„nge Invoke Component -----*/
    TxBuffer[2] = (BYTE)(TxBuffer[5] + 3);    /*----- L„nge Facility Info Element -----*/
    TxBuffer[0] = (BYTE)(TxBuffer[2] + 2);    /*----- L„nge Facility Data Array -----*/

#   if defined(DEBUG)
    CA_PRINTF("(send) Invoke Component   Invoke ID %d\n", InvokeID);
    CA_PRINTF("MWI Activate\n");
    CA_PRINTF("BasicService %u\n", BasicService);
    CA_PRINTF("Number of Messages %ld (0x%08lx)\n", NumberOfMessages, NumberOfMessages);
    CA_PRINTF("Message Reference %l (0x%04x)\n", MessageReference, MessageReference);
    CA_PRINTF("Message Status %d (0x%04x)\n", MessageStatus, MessageStatus);
    CA_PRINTF("InvocationMode %d\n", InvocationMode);
#   endif
    D3_FacOperationClass = OC_MWI;
    D3_FacOperationValue = MWIActivate;
    return InvokeID;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static const BYTE *DeactivateString_Inv =
            (BYTE *)"\x00"      /* struct Facility data array L„nge */
                      "\x1C"      /* Facility Info Element */
                      "\x00"      /* L„nge */
                        "\x91"      /* Remote Operations Protocol */
                        "\xA1"      /* Invoke Component */
                        "\x00";     /* L„nge */
/*-----------------------------------------------------*/
int MWI_Deactivate_Inv(BYTE  *TxBuffer,
                       int    InvokeID,
                       BYTE  *ReceivingUserNumber,
                       _cword BasicService,
                       BYTE  *ControllingUserNumber,
                       _cword InvocationMode ) {

    BYTE                *p;
    BYTE                *SequenceLen;

    memcpy(TxBuffer, DeactivateString_Inv, 6);
    p = &TxBuffer[6] + ASN1_CodeInteger(&TxBuffer[6], InvokeID, ASN1_INTEGER);
    memcpy(p, "\x06\x06\x04\x00\x85\x69\x01\x02", 8);   /* MWI Deactivate Objectidentifier */
    p += 8;
    /*----- Argument -----*/
    *(p++) = (ASN1_SEQUENCE | ASN1_CONSTRUCTED);  /*----- Sequence -----*/
    SequenceLen = p++;
    p += ADDR_ConvertFacilityPartyNumber(ReceivingUserNumber, p);
    p += ASN1_CodeInteger(p, (unsigned long)BasicService, ASN1_ENUMERATED);
    p += ADDR_ConvertFacilityPartyNumber(ControllingUserNumber, p);
    if (InvocationMode != 0xFFFF) {
        p += ASN1_CodeInteger(p, InvocationMode, ASN1_ENUMERATED);
    }
    /*----- L„ngenberechnungen -----*/
    *SequenceLen = (BYTE)(p - SequenceLen - 1);
    TxBuffer[5] = (BYTE)(p - TxBuffer - 6);   /*----- L„nge Invoke Component -----*/
    TxBuffer[2] = (BYTE)(TxBuffer[5] + 3);    /*----- L„nge Facility Info Element -----*/
    TxBuffer[0] = (BYTE)(TxBuffer[2] + 2);    /*----- L„nge Facility Data Array -----*/

#   if defined(DEBUG)
    CA_PRINTF("(send) Invoke Component   Invoke ID %d\n", InvokeID);
    CA_PRINTF("MWI Deactivate\n");
    CA_PRINTF("BasicService %u\n", BasicService);
    CA_PRINTF("InvocationMode %d\n", InvocationMode);
#   endif
    D3_FacOperationClass = OC_MWI;
    D3_FacOperationValue = MWIDeactivate;
    return InvokeID;
}




#else   /* MWI */
static unsigned MWI_NOT_SUPPORTED;
#endif  /* MWI */
