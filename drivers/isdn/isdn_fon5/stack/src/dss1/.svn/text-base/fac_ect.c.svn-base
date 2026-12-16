/*--------------------------------------------------------------------------*\
 *
 * $Id: fac_ect.c 1.14 2006/07/18 10:30:13Z strevisany Exp $
 *
 * $Log: fac_ect.c $
 * Revision 1.14  2006/07/18 10:30:13Z  strevisany
 * - Bugfix ExplizitECT
 * - Zusatzfunktionen für SIP-DTrace
 * Revision 1.13  2000/02/15 10:40:27Z  HJOrtmann
 * - KL: sichere ASN1 Decodierung 
 * Revision 1.12  1999/12/15 11:18:33Z  MPommerenke
 * KLinde/Mapom: zugriff auf const char [] korrigiert
 * Revision 1.11  1999/08/04 15:41:56Z  HJOrtmann
 * - HJO/SvenT: D3 Timermodell wg. C4 u.a.
 * Revision 1.10  1999/06/29 14:50:39  MPommerenke
 * - MaPom/Klinde: signed/unsigned probleme korrigiert
 * Revision 1.9  1999/06/09 13:21:54  MPommerenke
 * - KLinde: explicit ECT Execute korrigiert
 * Revision 1.8  1999/05/31 12:40:37  HJOrtmann
 * - HJO/KL: CCBS/CF/CD mit SUPPLSERVICE_REQ
 * Revision 1.7  1999/05/04 13:20:10  HJOrtmann
 * - HJO/MP: - C4 Änderungen, d.h. Unterstützung mehrerer
 *             Interfaces (D_MAX_CHANNEL)
 *           - D2_NO_LAPD für GSM Unterstützung
 * Revision 1.6  1998/11/12 16:26:03  HJOrtmann
 * - HJO/KL: OperationClass und Value merken
 * Revision 1.5  1998/10/06 13:54:03  HJOrtmann
 * - HJO/KL: CAPI <--> D3 Parameter dynamisch anlegen
 * Revision 1.4  1998/02/24 10:02:15  HJOrtmann
 * - HJO: bei PICO nur Gebühren, keine SupplServices
 * Revision 1.3  1998/02/13 13:43:55  HJOrtmann
 * - HJO: Ausgaben nur über DEBUG
 * Revision 1.2  1998/02/13 10:28:59  HJOrtmann
 * - HJO/KL: ECT fest step
 * Revision 1.1  1998/02/12 14:11:30  HJOrtmann
 * Initial revision
 *
\*--------------------------------------------------------------------------*/
/*--- #include <memory.h> ---*/
#include "basetype.h"
#include "queues.h"
#include "debug.h"
#include "d3_data.h"
#include "d3_hndlr.h"
#include "d3_send.h"
#include "mytimer.h"
#include "channel.h"
#include "asn1.h"
#include "facility.h"
#include "fac_ect.h"

#if defined (ECT)

enum _ECTOperations {
    /* Operations */
    ECTExecute          = 0,
    ExplicitECTExecute  = 1,
    RequestSubaddress   = 2,
    SubaddressTransfer  = 3,
    ECTLinkIDRequest    = 4,
    ECTInform           = 5,
    ECTLoopTest         = 6,

    /* Errors */
    LinkIDNotAssignedByNetwork = 21
};

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void ECT_HandleInv(unsigned OperationValue, BYTE *p, BYTE *ende) {
#if defined(DEBUG)
        CA_PRINTF("Unbekannte ECT Operation value (Inv) %u !!\n", OperationValue);
#endif
        OperationValue = 0;
        p = ende = 0;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
unsigned ECT_HandleRR(unsigned OperationValue, BYTE *p, BYTE *ende, int InvokeID) {
    int LinkID;
    PLCI plci;

    if ( (D3_FacRequestPending != FAC_ECT) || (D3_InvokeID != InvokeID) ) {
#       if defined(DEBUG)
        CA_PRINTF ("unexpected ECT_RR ");
#       endif
        return 0;
    }

    switch (OperationValue) {
    case ECTExecute:
    case ExplicitECTExecute:
        CAPI_DEnqueue32(ECT_IND, D3Data.plci, 0, D3_ChanId);
        D3_FacRequestPending = FAC_NOTHING;
#       if defined(DEBUG)
        CA_PRINTF("(Explicit)ECTExecute\n");
#       endif
        break;
    case ECTLinkIDRequest:
#       if defined(DEBUG)
        CA_PRINTF("ECTLinkIDRequest\n");
#       endif
        p = ASN1_Value(p);   /* Sequence */
        if (p == 0) return 0;
        LinkID = (int)ASN1_DecodeInteger(ASN1_Value(p), ASN1_Len(p));
#       if defined(DEBUG)
        CA_PRINTF("LinkID 0x%04x  %d\n", LinkID, LinkID);
#       endif
        plci = D3Data.plci;
        D3_SetTransAction(D3_HeldPlci);
        D3_InvokeID = ECT_SendExplicitExecute_Inv(D3_CAPIParam.FacilityDataArray, LinkID);
        D3_Send_Fac();
	D3_SETTIMER_EXPLICIT(10, 4);
        D3_FacRequestPending = FAC_ECT;
        D3_SetTransAction(plci);
        D3_FacRequestPending = FAC_NOTHING;
        break;
    default:
#       if defined(DEBUG)
        CA_PRINTF("Unbekannte ECT Operation value (RR) %u !!\n", OperationValue);
#       endif
        break;
    }
    NOT_USED(p);
    NOT_USED(ende);
    return 1;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void ECT_HandleError(unsigned OperationValue, BYTE *p, BYTE *ende, int InvokeID) {
    if ( (D3_FacRequestPending != FAC_ECT) || (D3_InvokeID != InvokeID) ) {
#       if defined(DEBUG)
        CA_PRINTF ("unexpected ECT_RE/REJ ");
#       endif
        return;
    }
    CAPI_DEnqueue32(ECT_IND, D3Data.plci, OperationValue, D3_ChanId);
    D3_FacRequestPending = FAC_NOTHING;
#   if defined(DEBUG)
    CA_PRINTF("ECTExecute\n");
#   endif
    p = ende = 0;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static BYTE * ECTLinkIDRequestString_Inv =
        (BYTE *)  "\x10"      /* struct Facility data array L„nge */
                      "\x1C"      /* Facility Info Element */
                      "\x0E"      /* L„nge */
                        "\x91"      /* Remote Operations Protocol */
                        "\xA1"      /* Invoke Component */
                        "\x0B"      /* L„nge */
                          "\x02"      /* Invoke ID Tag */
                          "\x01"      /* L„nge */
                            "\x00"      /* Invoke ID */
                          "\x06"      /* Operation Value Tag (object ientifier) */
                          "\x06"      /* L„nge */
                            "\x04\x00\x82\x71\x01\x04";  /* ECT LinkIDRequest Object ientifier */
/*-----------------------------------------------------*/
int ECT_SendLinkIDRequest_Inv(BYTE *TxBuffer) {
    int InvokeID = D3_NextInvokeID();
    memcpy (TxBuffer,ECTLinkIDRequestString_Inv,ECTLinkIDRequestString_Inv[0]+1);
    TxBuffer[8] = (BYTE)InvokeID;
#   if defined(DEBUG)
    CA_PRINTF("Invoke Component   Invoke ID %d\n", InvokeID);
    CA_PRINTF("ECTLinkIDRequest\n");
#   endif
    D3_FacOperationClass = OC_LOCAL;
    D3_FacOperationValue = ECTLinkIDRequest;
    return InvokeID;
}


/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
#if defined(SIP)
static BYTE * ECTLinkIDRequestString_RR1 =
        (BYTE *)  "\x13"      /* struct Facility data array L„nge */
                      "\x1C"      /* Facility Info Element */
                      "\x11"      /* L„nge */
                        "\x91"      /* Remote Operations Protocol */
                        "\xA2"      /* RR Component */
                        "\x0E"      /* L„nge */
                          "\x02"      /* Invoke ID Tag */
                          "\x01"      /* L„nge */
                            "\x00"      /* Invoke ID */
                          "\x06"      /* Operation Value Tag (object ientifier) */
                          "\x06"      /* L„nge */
                            "\x04\x00\x82\x71\x01\x04"  /* ECT LinkIDRequest Object ientifier */
                          "\x02"      /* LinkID Tag */
                          "\x01"      /* L„nge koennen wir fest auf 1 vorgeben */
                            "\x01";   /* LinkID */

static BYTE * ECTLinkIDRequestString_RR2 =
        (BYTE *)  "\x14"      /* struct Facility data array L„nge */
                      "\x1C"      /* Facility Info Element */
                      "\x12"      /* L„nge */
                        "\x91"      /* Remote Operations Protocol */
                        "\xA2"      /* RR Component */
                        "\x0F"      /* L„nge */
                          "\x02"      /* Invoke ID Tag */
                          "\x02"      /* L„nge */
                            "\x00\x00"      /* Invoke ID */
                          "\x06"      /* Operation Value Tag (object ientifier) */
                          "\x06"      /* L„nge */
                            "\x04\x00\x82\x71\x01\x04"  /* ECT LinkIDRequest Object ientifier */
                          "\x02"      /* LinkID Tag */
                          "\x01"      /* L„nge koennen wir fest auf 1 vorgeben */
                            "\x01";   /* LinkID */
/*-----------------------------------------------------*/
int ECT_SendLinkIDRequest_RR(BYTE *TxBuffer, int InvokeID) {
	int LinkID = 1;
    if ( (InvokeID < -128) || (InvokeID > 127) ) {
        /*----- 2 Byte InvokeID -----*/
        memcpy(TxBuffer, ECTLinkIDRequestString_RR2, ECTLinkIDRequestString_RR2[0] + 1);
        TxBuffer[8] = (BYTE)(InvokeID >> 8);
        TxBuffer[9] = (BYTE)(InvokeID & 0xff);
        TxBuffer[20] = (BYTE)LinkID;
    }
    else {
        /*----- 1 Byte InvokeID -----*/
        memcpy(TxBuffer, ECTLinkIDRequestString_RR1, ECTLinkIDRequestString_RR1[0] + 1);
        TxBuffer[8] = (BYTE)InvokeID;
        TxBuffer[19] = (BYTE)LinkID;
    }
    D3_FacOperationClass = OC_LOCAL;
    D3_FacOperationValue = ECTLinkIDRequest;
    return LinkID;
}
#endif

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static BYTE * ECTExecuteString_Inv =
        (BYTE *)  "\x0B"      /* struct Facility data array L„nge */
                      "\x1C"      /* Facility Info Element */
                      "\x09"      /* L„nge */
                        "\x91"      /* Remote Operations Protocol */
                        "\xA1"      /* Invoke Component */
                        "\x06"      /* L„nge */
                          "\x02"      /* Invoke ID Tag */
                          "\x01"      /* L„nge */
                            "\x00"      /* Invoke ID */
                          "\x02"      /* Operation Value Tag (integer) */
                          "\x01"      /* L„nge */
                            "\x06";   /* ECTExecute operation value */
/*-----------------------------------------------------*/
int ECT_SendExecute_Inv(BYTE *TxBuffer) {
    int InvokeID = D3_NextInvokeID();
    memcpy (TxBuffer,ECTExecuteString_Inv,ECTExecuteString_Inv[0]+1);
    TxBuffer[8] = (BYTE)InvokeID;
#   if defined(DEBUG)
    CA_PRINTF("Invoke Component   Invoke ID %d\n", InvokeID);
    CA_PRINTF("ECTExecute\n");
#   endif
    D3_FacOperationClass = OC_LOCAL;
    D3_FacOperationValue = ECTExecute;
    return InvokeID;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static BYTE * ExplicitECTExecuteString_Inv =
        (BYTE *)  "\x14"      /* struct Facility data array L„nge */
                      "\x1C"      /* Facility Info Element */
                      "\x00"      /* L„nge */
                        "\x91"      /* Remote Operations Protocol */
                        "\xA1"      /* Invoke Component */
                        "\x00"      /* L„nge */
                          "\x02"      /* Invoke ID Tag */
                          "\x01"      /* L„nge */
                            "\x00"      /* Invoke ID */
                          "\x06"      /* Operation Value Tag (integer) */
                          "\x06"      /* L„nge */
                            "\x04\x00\x82\x71\x01\x01"  /* ExplicitECTExecute Object ientifier */
                          "\x02"      /* LinkID Tag */
                          "\x00"      /* L„nge 1 oder 2 muá eingetragen werden*/
                            "\x00\x00";   /* LinkID */

/*-----------------------------------------------------*/
int ECT_SendExplicitExecute_Inv(BYTE *TxBuffer, int LinkID) {
    int InvokeID = D3_NextInvokeID();

    memcpy (TxBuffer,ExplicitECTExecuteString_Inv,ExplicitECTExecuteString_Inv[0]+1);
    TxBuffer[8] = (BYTE)InvokeID;
    ASN1_CodeInteger(&TxBuffer[17], LinkID, ASN1_INTEGER);
    TxBuffer[5] = (BYTE)(TxBuffer[18] + 13);
    TxBuffer[2] = (BYTE)(TxBuffer[5] + 3);
    TxBuffer[0] = (BYTE)(TxBuffer[2] + 2);
#   if defined(DEBUG)
    CA_PRINTF("Invoke Component   Invoke ID %d\n", InvokeID);
    CA_PRINTF("ExplicitECTExecute\n");
    CA_PRINTF("LinkID 0x%04x  %d\n", LinkID, LinkID);
#   endif
    D3_FacOperationClass = OC_LOCAL;
    D3_FacOperationValue = ExplicitECTExecute;
    return InvokeID;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
#if defined(SIP)
static BYTE * ExplicitECTExecuteString_RE1 =
        (BYTE *)  "\x0B"      /* struct Facility data array L„nge */
                      "\x1C"      /* Facility Info Element */
                      "\x09"      /* L„nge */
                        "\x91"      /* Remote Operations Protocol */
                        "\xA3"      /* RE Component */
                        "\x06"      /* L„nge */
                          "\x02"      /* Invoke ID Tag */
                          "\x01"      /* L„nge */
                            "\x00"      /* Invoke ID */
                          "\x02"      /* Error Tag */
                          "\x01"      /* L„nge */
                            "\x03";   /* not implemented */

static BYTE * ExplicitECTExecuteString_RE2 =
        (BYTE *)  "\x0C"      /* struct Facility data array L„nge */
                      "\x1C"      /* Facility Info Element */
                      "\x0A"      /* L„nge */
                        "\x91"      /* Remote Operations Protocol */
                        "\xA3"      /* RE Component */
                        "\x07"      /* L„nge */
                          "\x02"      /* Invoke ID Tag */
                          "\x02"      /* L„nge */
                            "\x00\x00"      /* Invoke ID */
                          "\x02"      /* Error Tag */
                          "\x01"      /* L„nge */
                            "\x03";   /* not implemented */
/*-----------------------------------------------------*/
int ECT_SendExplicitExecute_RE(BYTE *TxBuffer, int InvokeID, int Error) {
    if ( (InvokeID < -128) || (InvokeID > 127) ) {
        /*----- 2 Byte InvokeID -----*/
        memcpy(TxBuffer, ExplicitECTExecuteString_RE2, ExplicitECTExecuteString_RE2[0] + 1);
        TxBuffer[8] = (BYTE)(InvokeID >> 8);
        TxBuffer[9] = (BYTE)(InvokeID & 0xff);
        TxBuffer[12] = (BYTE)(Error);
    }
    else {
        /*----- 1 Byte InvokeID -----*/
        memcpy(TxBuffer, ExplicitECTExecuteString_RE1, ExplicitECTExecuteString_RE1[0] + 1);
        TxBuffer[8] = (BYTE)InvokeID;
        TxBuffer[11] = (BYTE)(Error);
    }
    D3_FacOperationClass = OC_LOCAL;
    D3_FacOperationValue = ExplicitECTExecute;
    return Error;
}
#endif
#else   /* ECT */
static unsigned ECT_NOT_SUPPORTED;
#endif  /* ECT */
