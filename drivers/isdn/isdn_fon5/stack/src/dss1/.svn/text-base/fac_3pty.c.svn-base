/*--------------------------------------------------------------------------*\
    Modul : fac_3pty.c  created at  Fri 30-Jan-1998 10:52:29 by KLINDE
    $Id: fac_3pty.c 1.10 2000/03/27 10:53:03Z OStoyke Exp $
    $Log: fac_3pty.c $
    Revision 1.10  2000/03/27 10:53:03Z  OStoyke
    DFriedel/OStoyke: Linux-Anpassungen (fac_3PTY.c)
    Revision 1.9  2000/02/15 10:40:25Z  HJOrtmann
    - KL: sichere ASN1 Decodierung 
    Revision 1.8  1999/12/15 11:17:01Z  MPommerenke
    KLinde/Mapom: zugriff auf const char [] korrigiert
    Revision 1.7  1999/06/29 14:45:20Z  MPommerenke
    - MaPom/Klinde: signed/unsigned probleme korrigiert
    Revision 1.6  1999/05/31 12:40:37  HJOrtmann
    - HJO/KL: CCBS/CF/CD mit SUPPLSERVICE_REQ
    Revision 1.5  1999/05/04 13:20:10  HJOrtmann
    - HJO/MP: - C4 Änderungen, d.h. Unterstützung mehrerer
                Interfaces (D_MAX_CHANNEL)
              - D2_NO_LAPD für GSM Unterstützung
    Revision 1.4  1998/02/25 12:59:16  HJOrtmann
    - HJO/KL: 3PTY verbessert
    Revision 1.3  1998/02/24 10:02:13  HJOrtmann
    - HJO: bei PICO nur Gebühren, keine SupplServices
    Revision 1.2  1998/02/23 14:14:08  HJOrtmann
    Revision 1.1  1998/02/23 10:45:33  HJOrtmann
    Initial revision
\*--------------------------------------------------------------------------*/
/*--- #include <memory.h> ---*/
#include "basetype.h"
#include "d3_data.h"
#include "queues.h"
#include "debug.h"
#include "asn1.h"
#include "facility.h"
#include "fac_3pty.h"

#if defined (PTY3)

enum _3PTYOperations {
    /* Operations */
    Begin3PTY   = 4,
    End3PTY     = 5
};

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void PTY3_HandleInv(unsigned OperationValue, BYTE *p, BYTE *ende) {
#if defined(DEBUG)
        CA_PRINTF("Unbekannte 3PTY Operation ASN1_Value (Inv) %u !!\n", OperationValue);
#endif
        OperationValue = 0;
        p = ende = 0;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void PTY3_HandleRR(unsigned OperationValue, BYTE *p, BYTE *ende, int InvokeID) {

    if ( ((D3_FacRequestPending != FAC_3PTY_BEGIN) && (D3_FacRequestPending != FAC_3PTY_END)) || (D3_InvokeID != InvokeID) ) {
#       if defined(DEBUG)
        CA_PRINTF ("unexpected 3PTY_RR ");
#       endif
        return;
    }


    switch (OperationValue) {
    case Begin3PTY:
        CAPI_DEnqueue32(PTY3_BEGIN_IND, D3_3PTYReqPLCI, 0, D3_ChanId);
        D3_FacRequestPending = FAC_NOTHING;
#       if defined(DEBUG)
        CA_PRINTF("Begin3PTY\n");
#       endif
        break;
    case End3PTY:
        CAPI_DEnqueue32(PTY3_END_IND, D3Data.plci, 0, D3_ChanId);
        D3_FacRequestPending = FAC_NOTHING;
#       if defined(DEBUG)
        CA_PRINTF("End3PTY\n");
#       endif
        break;
    default:
#       if defined(DEBUG)
        CA_PRINTF("Unbekannte 3PTY Operation ASN1_Value (RR) %u !!\n", OperationValue);
#       endif
        break;
    }
    p = ende = 0;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void PTY3_HandleError(unsigned OperationValue, BYTE *p, BYTE *ende, int InvokeID) {
    if ( ((D3_FacRequestPending != FAC_3PTY_BEGIN) && (D3_FacRequestPending != FAC_3PTY_END)) || (D3_InvokeID != InvokeID) ) {
#       if defined(DEBUG)
        CA_PRINTF ("unexpected 3PTY_RE/REJ ");
#       endif
        return;
    }
    switch (D3_FacRequestPending) {
    case FAC_3PTY_BEGIN:
        CAPI_DEnqueue32(PTY3_BEGIN_IND, D3_3PTYReqPLCI, OperationValue, D3_ChanId);
        break;
    case FAC_3PTY_END:
        CAPI_DEnqueue32(PTY3_END_IND, D3Data.plci, OperationValue, D3_ChanId);
        break;
    default:
#       if defined(DEBUG)
        CA_PRINTF("Unbekannte 3PTY Operation ASN1_Value (ERROR) %u !!\n", OperationValue);
#       endif
        break;
    }
    D3_FacRequestPending = FAC_NOTHING;
    p = ende = 0;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static BYTE *Begin3PTYString_Inv =
        (BYTE *)  "\x0B"      /* struct Facility data array L„nge */
                    "\x1C"      /* Facility Info Element */
                    "\x09"      /* L„nge */
                      "\x91"      /* Remote Operations Protocol */
                      "\xA1"      /* Invoke Component */
                      "\x06"      /* L„nge */
                        "\x02"      /* Invoke ID Tag */
                        "\x01"      /* L„nge */
                          "\x80"      /* Invoke ID */
                        "\x02"      /* Operation Value Tag (integer) */
                        "\x01"      /* L„nge */
                          "\x04";  /* Begin3PTY  operation ASN1_Value */
/*-----------------------------------------------------*/
int PTY3_SendBegin3PTY_Inv(BYTE *TxBuffer) {
    int InvokeID = D3_NextInvokeID();
    memcpy (TxBuffer,Begin3PTYString_Inv,Begin3PTYString_Inv[0]+1);
    TxBuffer[8] = (BYTE)InvokeID;
#   if defined(DEBUG)
    CA_PRINTF("Invoke Component   Invoke ID %d\n", InvokeID);
    CA_PRINTF("Begin3PTY\n");
#   endif
    D3_FacOperationClass = OC_LOCAL;
    D3_FacOperationValue = Begin3PTY;
    return InvokeID;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static BYTE *End3PTYString_Inv =
        (BYTE *)  "\x0B"      /* struct Facility data array L„nge */
                    "\x1C"      /* Facility Info Element */
                    "\x09"      /* L„nge */
                      "\x91"      /* Remote Operations Protocol */
                      "\xA1"      /* Invoke Component */
                      "\x06"      /* L„nge */
                        "\x02"      /* Invoke ID Tag */
                        "\x01"      /* L„nge */
                          "\x80"      /* Invoke ID */
                        "\x02"      /* Operation Value Tag (integer) */
                        "\x01"      /* L„nge */
                          "\x05";  /* End3PTY  operation ASN1_Value */
/*-----------------------------------------------------*/
int PTY3_SendEnd3PTY_Inv(BYTE *TxBuffer) {
    int InvokeID = D3_NextInvokeID();
    memcpy (TxBuffer,End3PTYString_Inv,End3PTYString_Inv[0]+1);
    TxBuffer[8] = (BYTE)InvokeID;
#   if defined(DEBUG)
    CA_PRINTF("Invoke Component   Invoke ID %d\n", InvokeID);
    CA_PRINTF("End3PTY\n");
#   endif
    D3_FacOperationClass = OC_LOCAL;
    D3_FacOperationValue = End3PTY;
    return InvokeID;
}

#else   /* defined PTY3 */
static unsigned PTY3_NOT_SUPPORTED;
#endif
