/*--------------------------------------------------------------------------*\
 *
 * $Id: facility.c 1.30 2006/03/21 12:29:38Z strevisany Exp $
 *
 * $Log: facility.c $
 * Revision 1.30  2006/03/21 12:29:38Z  strevisany
 * Revision 1.29  2005/03/02 14:14:56Z  MPlein
 * -MP: dss1\d3n_etsi.h nach d3_etsi.h
 * Revision 1.28  2005/03/02 13:51:01Z  MPlein
 * -MP: statt _d3_scan.h nun d3n_etsi.h
 * Revision 1.27  2005/02/10 13:40:54Z  MPlein
 * -MP:Warnings
 * Revision 1.26  2005/02/09 15:53:40Z  MPlein
 * -MP: Syntaxerror & fehlende Includes
 * Revision 1.25  2001/03/16 15:50:09Z  mbahr
 * mbahr: Übersetzbar für ATC
 * Revision 1.24  2001/01/04 10:48:19Z  klinde
 * - KL/ST: MWI Endlosschleife gefixt
 *          MWI Called Party Number Erweiterung
 * Revision 1.23  2000/12/01 10:26:27Z  HJOrtmann
 * - KL/ST: CCNR, Bugfix CCBS, MCID
 * Revision 1.22  2000/07/10 14:23:05Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.21  2000/05/15 13:07:01Z  HJOrtmann
 * - HJO: weniger BSODs wegen Abfangen no memory bei D3Param Alloc
 * Revision 1.20  2000/02/16 08:54:20Z  HJOrtmann
 * - HJO: Sicherheitsbuffer raus
 * Revision 1.19  2000/02/15 10:40:27Z  HJOrtmann
 * - KL: sichere ASN1 Decodierung
 * Revision 1.18  2000/01/10 15:28:00Z  HJOrtmann
 * - HJO: 3.08-11 mit korrigiertem Facility-Verhalten
 * Revision 1.17  1999/11/03 14:01:43Z  HJOrtmann
 * - HJO: assert.h
 * Revision 1.16  1999/11/03 13:45:04Z  HJOrtmann
 * - HJO/KL: und noch ein paar Syntaxe
 * Revision 1.15  1999/11/03 13:36:08Z  HJOrtmann
 * - HJO: Syntax :-(
 * Revision 1.14  1999/11/03 13:21:46Z  HJOrtmann
 * - HJO/KL: bessere Abprüfung für Facilities
 * Revision 1.13  1999/09/14 10:35:30Z  MPommerenke
 * - MaPom/Klinde: MCID ergänzt
 * Revision 1.12  1999/08/02 14:14:01Z  HJOrtmann
 * - HJO/KL: MWCI Vorbereitung
 * Revision 1.11  1999/07/28 13:47:52Z  HJOrtmann
 * - HJO/KL: unbestimmte Längenangabe, CIP bei CCBS, CF fix (leeres IntResult)
 * Revision 1.10  1999/06/29 14:51:48Z  MPommerenke
 * - MaPom/Klinde: signed/unsigned probleme korrigiert
 * Revision 1.9  1999/06/14 12:12:02  MPommerenke
 * - Sven/MaPom: InvokeID sign bei len=1
 * Revision 1.8  1999/06/09 13:23:39  MPommerenke
 * - KLinde: #ifdef SUPPL_SERVICE
 * Revision 1.7  1999/05/31 12:40:38  HJOrtmann
 * - HJO/KL: CCBS/CF/CD mit SUPPLSERVICE_REQ
 * Revision 1.6  1998/10/06 13:54:03  HJOrtmann
 * - HJO/KL: CAPI <--> D3 Parameter dynamisch anlegen
 * Revision 1.5  1998/02/24 10:02:07  HJOrtmann
 * - HJO: bei PICO nur Gebühren, keine SupplServices
 * Revision 1.4  1998/02/23 14:14:07  HJOrtmann
 * Revision 1.3  1998/02/13 13:44:01  HJOrtmann
 * - HJO: Ausgaben nur über DEBUG
 * Revision 1.2  1998/02/13 10:29:01  HJOrtmann
 * - HJO/KL: ECT fest step
 * Revision 1.1  1998/02/12 14:11:37  HJOrtmann
 * Initial revision
 *
\*--------------------------------------------------------------------------*/
/*--- #include <memory.h> ---*/
#include "basetype.h"
#include "debug.h"
#include "d3_data.h"
#include "d3data.h"
#include "facility.h"
#include "asn1.h"
#include "fac_aoc.h"
#include "d3_etsi.h"

#if defined(SUPPL_SERVICES)
#include "fac_ect.h"
#include "fac_3pty.h"
#include "fac_ccbs.h"
#include "fac_cf.h"
#include "fac_mwi.h"
#include "fac_mcid.h"
#include "fac_ccnr.h"
#endif


/* OperationClassString entspricht in der Reihenfolge D3_FacTOperationClass */
static BYTE *OperationClassString[] = {
                    (BYTE *)"\x00", /* local value */
                    (BYTE *)"\x05\x04\x00\x82\x67\x01", /* CCBS */
                    (BYTE *)"\x05\x04\x00\x82\x71\x01", /* ECT */
                    (BYTE *)"\x05\x04\x00\x85\x69\x01", /* MWI */
                    (BYTE *)"\x05\x04\x00\x88\x29\x01", /* CCNR */
                    (BYTE *)"\x00" /* end of list */
                };

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static int IdentifyClassAndValue(BYTE *p,
                                D3_FacTOperationClass *OperationClass,
                                unsigned *OperationValue)
{
    unsigned x, len;

    switch (*p) {
    case 2:     /* integer value */
        *OperationClass = OC_LOCAL;
        *OperationValue = (unsigned)ASN1_DecodeInteger(ASN1_Value(p), ASN1_Len(p));
        break;
    case 6:     /* object identifier */
        for (x=1; x<EndOfClasses; x++) {
            len = ASN1_Len(p);
            if (len == 0) return 0;
            if (--len == (unsigned)(OperationClassString[x][0])) {
                BYTE *pVal;
                pVal = ASN1_Value(p);
                if (pVal == 0) return 0;
                if (memcmp(pVal, OperationClassString[x] + 1, len) == 0) {
                    *OperationClass = (D3_FacTOperationClass)x;
                    *OperationValue = pVal[len];
                    break;
                }
            }
        }
        if (x >= EndOfClasses) { /* unbekannte Klasse */
#           if defined(DEBUG)
            CA_PRINTF("unbekannter operation class object identifier\n");
#           endif
            return 0;
        }
    }
    return 1;
}

/*--------------------------------------------------------------------------*\
 * 0 darf nicht benutzt werden (see d3_data.h)
\*--------------------------------------------------------------------------*/
int D3_NextInvokeID(void) {
    static signed char InvID = (signed char)0xaaU;
    if (InvID == 0) InvID = 1;
    return InvID++;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static unsigned D3_HandleFacility(BYTE *Facility, D3_INFO *pD3Info) {
    int                     InvokeID;
    int                     LinkedID;
    D3_FacTOperationClass   OperationClass;
    unsigned                OperationValue;
#   if defined(SUPPL_SERVICES)
    unsigned                ErrorValue;
    unsigned                problem, problemtag;
#   endif
    BYTE                    *Component;
    BYTE                    *p;
    BYTE                    *pEnde;

    if ((*Facility & 0x1f) != 0x11) {  /* Remote Operations Protocol ? */
#       if defined(DEBUG)
        CA_PRINTF ("No Remote Operations Protocol !");
#       endif
        return 0;
    }
    Component = Facility + 1;
    pEnde = ASN1_Next(Component);
    if (pEnde == 0) return 0;
    switch (*Component) {
/*--------------------------------------------------------------------------*/
    case 0xa1:  /* Invoke */
#       if defined(DEBUG)
        CA_PRINTF("(receive) Invoke Component   ");
#       endif
        p = ASN1_Value(Component);
        if (p == 0) return 0;
        InvokeID = (int)ASN1_DecodeInteger(ASN1_Value(p), ASN1_Len(p));
#       if defined(DEBUG)
        CA_PRINTF("Invoke ID %d\n", InvokeID);
#       endif
        p = ASN1_Next(p);
        if (p == 0) return 0;
        if ((*p) == (ASN1_CONTEXTSPECIFIC | 0)) {
            /* LinkedID vorhanden */
            LinkedID = (int)ASN1_DecodeInteger(ASN1_Value(p), ASN1_Len(p));
#           if defined(DEBUG)
            CA_PRINTF("LinkedID 0x%04x  %d\n", LinkedID, LinkedID);
#           endif
            p = ASN1_Next(p);
            if (p == 0) return 0;
        }
        if (IdentifyClassAndValue(p, &OperationClass, &OperationValue) == 0) {
#           if defined(DEBUG)
            CA_PRINTF ("IdentifyClassandValue: unknown ");
#           endif
            return 0;     /* unbekannt */
        }
        p = ASN1_Next(p);
        if (p == 0) return 0;

        switch (OperationClass) {
#       if defined(SUPPL_SERVICES)
        case OC_CCBS:
            if ( (OperationValue == CallInfoRetain) && (pD3Info->MessageTyp == MT_ALERTING) ) {
                CCNR_HandleInv(CCNRCallInfoRetain, p);
                break;
            }
            CCBS_HandleInv(OperationValue, p, pEnde, InvokeID, pD3Info);
            break;
        case OC_ECT:
            ECT_HandleInv(OperationValue, p, pEnde);
            break;
        case OC_MWI:
            MWI_HandleInv(OperationValue, p, pD3Info);
            break;
        case OC_CCNR:
            CCNR_HandleInv(OperationValue, p);
            break;
#       endif
        case OC_LOCAL:
            switch (OperationValue) {
            case 33:
            case 34:
            case 35:
            case 36:
                AOC_HandleInv(OperationValue, p, pEnde, pD3Info);
                break;
#           if defined(SUPPL_SERVICES)
            case 6:
                /* Achtung:   v    diese Null nur hier bei ECT */
                ECT_HandleInv(0, p, pEnde);
                break;
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
            case 12:
            case 13:
            case 14:
            case 15:
            case 17:
            case 18:
            case 19:
                CF_HandleInv(OperationValue, p, pEnde, InvokeID, pD3Info);
                break;
#           endif
            }
        case EndOfClasses:
            break;
        }
        break;

#   if defined(SUPPL_SERVICES)
/*--------------------------------------------------------------------------*/
    case 0xa2:  /* Return Result */
#       if defined(DEBUG)
        CA_PRINTF("(receive) Return Result Component   ");
#       endif
        if (D3_FacRequestPending == FAC_NOTHING)
            break; /* Dann ist etwas schiefgelaufen (Timer schon ausgel”st ?) */
        p = ASN1_Value(Component);
        if (p == 0) return 0;
        InvokeID = (int)ASN1_DecodeInteger(ASN1_Value(p), ASN1_Len(p));
#       if defined(DEBUG)
        CA_PRINTF("Invoke ID %d\n", InvokeID);
#       endif
        p = ASN1_Next(p);
        if (p == 0) return 0;
        if ((p >= pEnde) || (*p == 0)) {
            /*--- nichts mehr da... -----*/
            if (D3_InvokeID != InvokeID) {
#               if defined(DEBUG)
                CA_PRINTF("keine Operation value vorhanden\n");
#               endif
                return 0;
            }
            OperationClass = (D3_FacTOperationClass)D3_FacOperationClass;
            OperationValue = D3_FacOperationValue;
#           if defined(DEBUG)
            CA_PRINTF("Operation value restauriert: %u\n", OperationValue);
#           endif
        }
        else {
            p = ASN1_Value(p);
            if (p == 0) return 0;

            if (IdentifyClassAndValue(p, &OperationClass, &OperationValue) == 0)
                return 0;     /* unbekannt */
            p = ASN1_Next(p);
            if (p == 0) return 0;
        }

        switch (OperationClass) {
        case OC_CCBS:
            CCBS_HandleRR(OperationValue, p, pEnde, InvokeID);
            break;
        case OC_ECT:
            ECT_HandleRR(OperationValue, p, pEnde, InvokeID);
            break;
        case OC_MWI:
            MWI_HandleRR(OperationValue, p, InvokeID);
            break;
        case OC_CCNR:
            CCNR_HandleRR(OperationValue, p, pEnde, InvokeID);
            break;
        case OC_LOCAL:
            switch (OperationValue) {
            case 4:
            case 5:
                PTY3_HandleRR(OperationValue, p, pEnde, InvokeID);
                break;
            case 6:
                /* Achtung:  v    diese Null nur hier bei ECT */
                ECT_HandleRR(0 , p, pEnde, InvokeID);
                break;
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
            case 12:
            case 13:
            case 14:
            case 15:
            case 17:
            case 18:
            case 19:
                CF_HandleRR(OperationValue, p, pEnde, InvokeID);
                break;
            case 3:
                MCID_HandleRR(OperationValue, p, InvokeID);
                break;
            }
        case EndOfClasses:
            break;
        }
        break;
/*--------------------------------------------------------------------------*/
    case 0xa3:  /* Return Error */
#       if defined(DEBUG)
        CA_PRINTF("(receive) Return Error Component   ");
#       endif
        if (D3_FacRequestPending == FAC_NOTHING)
            break; /* Dann ist etwas schiefgelaufen (Timer schon ausgel”st ?) */
        p = ASN1_Value(Component);
        if (p == 0) return 0;
        InvokeID = (int)ASN1_DecodeInteger(ASN1_Value(p), ASN1_Len(p));
#       if defined(DEBUG)
        CA_PRINTF("Invoke ID %d\n", InvokeID);
#       endif
        p = ASN1_Next(p);
        if (p == 0) return 0;

        if (IdentifyClassAndValue(p, &OperationClass, &ErrorValue) == 0)
            return 0;     /* unbekannt */
        p = ASN1_Next(p);
        if (p == 0) return 0;

        switch (OperationClass) {
        case OC_CCNR:
            /* es gibt eigentlich keine CCNR Fehlerwerte */
        case OC_CCBS:
            if (D3_FacOperationClass == OC_CCNR){
                CCNR_HandleError(0x3600 | ErrorValue);
            } else {
                CCBS_HandleError(0x3600 | ErrorValue, p, pEnde, InvokeID);
            }
            break;
        case OC_ECT:
            ECT_HandleError(0x3600 | ErrorValue, p, pEnde, InvokeID);
            break;
        case OC_MWI:
            MWI_HandleError(0x3600 | ErrorValue);
            break;
        case OC_LOCAL:
            switch (D3_FacRequestPending) {
            case FAC_3PTY_BEGIN:
            case FAC_3PTY_END:
                PTY3_HandleError(0x3600 | ErrorValue, p, pEnde, InvokeID);
                break;
            case FAC_ECT:
                ECT_HandleError(0x3600 | ErrorValue, p, pEnde, InvokeID);
                break;
            case FAC_CCBS:
                CCBS_HandleError(0x3600 | ErrorValue, p, pEnde, InvokeID);
                break;
            case FAC_CF:
                CF_HandleError(0x3600 | ErrorValue, p, pEnde, InvokeID);
                break;
            case FAC_MWI:
                MWI_HandleError(0x3600 | ErrorValue);
                break;
            case FAC_MCID:
                MCID_HandleError(0x3600 | ErrorValue);
                break;
            case FAC_CCNR:
                CCNR_HandleError(0x3600 | ErrorValue);
                break;
            default:
#               if !defined(NDEBUG)
                CA_PRINTF("unbekannter Request (Return Error)");
#               endif
                break;
            }
            break;
        case EndOfClasses:
            break;
        }
        break;
/*--------------------------------------------------------------------------*/
    case 0xa4:  /* Reject */
#       if defined(DEBUG)
        CA_PRINTF("Reject Component   ");
#       endif
        if (D3_FacRequestPending == FAC_NOTHING)
            break; /* Dann ist etwas schiefgelaufen (Timer schon ausgel”st ?) */
        p = ASN1_Value(Component);
        if (p == 0) return 0;
        InvokeID = (int)ASN1_DecodeInteger(ASN1_Value(p), ASN1_Len(p));
#       if defined(DEBUG)
        CA_PRINTF("Invoke ID %d\n", InvokeID);
#       endif
        p = ASN1_Next(p);
        if (p == 0) return 0;
        problemtag = *p & 0x1F;
        problem = (unsigned)ASN1_DecodeInteger(ASN1_Value(p), ASN1_Len(p));
        p = ASN1_Next(p);
        if (p == 0) return 0;
        switch (problemtag) {
        case 0x01:  /*----- Invoke Problem -----*/
            problem |= 0x3700;
            break;
        default:
            problem = 0x3604;   /* not implemented */
#           if !defined(NDEBUG)
            CA_PRINTF ("Unexpected problemtag in FAC REJ ");
#           endif
            break;
        }
        switch (D3_FacRequestPending) {
        case FAC_ECT:
            ECT_HandleError(problem, p, pEnde, InvokeID);
            break;
        case FAC_CCBS:
            CCBS_HandleError(problem, p, pEnde, InvokeID);
            break;
        case FAC_CF:
            CF_HandleError(problem, p, pEnde, InvokeID);
            break;
        case FAC_MWI:
            MWI_HandleError(problem);
            break;
        case FAC_MCID:
            MCID_HandleError(problem);
            break;
        case FAC_CCNR:
            CCNR_HandleError(problem);
            break;
        default:
#           if defined(DEBUG)
            CA_PRINTF ("Unexpected FAC_REJ ");
#           endif
            break;
        }

        break;
#   endif /* SUPPL_SERVICES */
/*--------------------------------------------------------------------------*/
    default:
#       if !defined(NDEBUG)
        CA_PRINTF("unknown Component !!");
#       endif
        break;
    }
    return 1;
}


/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void D3_HandleFacilities (BYTE *Facility, D3_INFO *pD3Info) {
    int flen;

    assert (Facility != 0);
    if (Facility == 0) return;  /*--- darf nicht vorkommen... ---*/

    if (pD3Info == NULL) return;  /* ?! */

    flen = Facility[0];   /* L„nge FacilityDataArray */

    Facility++; /* L„nge berspringen */
    while (flen > 0) {
        ASN1_SetBoundaries(Facility+2, Facility+Facility[1]+2);
        D3_HandleFacility (Facility+2, pD3Info);
        ASN1_SetBoundaries(0, 0);
        flen = flen - (Facility[1] + 2);
        Facility += Facility[1]+2;
    }
}
