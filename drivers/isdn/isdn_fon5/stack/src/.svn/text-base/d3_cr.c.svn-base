/*---------------------------------------------------------------------------*\

 * $Id: d3_cr.c 1.23 2006/10/16 17:09:33Z strevisany Exp $

 * $Log: d3_cr.c $
 * Revision 1.23  2006/10/16 17:09:33Z  strevisany
 * Revision 1.22  2005/02/22 09:10:10Z  MPlein
 * -HJO/MP: NT-MODE
 * Revision 1.21  2005/02/14 10:18:19Z  strevisany
 * Revision 1.20  2005/02/14 10:14:33Z  strevisany
 * Revision 1.19  2005/02/09 15:53:23Z  MPlein
 * -MP: Fehlende Includes
 * Revision 1.18  2005/02/09 13:04:52Z  MPlein
 * -KL/HJO/MP: d3_cr.* und d3n_cr.* parallel (NT_MODE)
 * Revision 1.17  2004/05/28 12:36:56Z  ugillieron
 * Revision 1.16  2004/04/21 12:42:15Z  strevisany
 * Revision 1.15  2002/01/30 12:45:03Z  mbahr
 * Revision 1.14  2000/07/13 14:32:04Z  MPommerenke
 * - MaPom: assert -> info
 * Revision 1.13  2000/07/10 14:22:47Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.12  1999/08/04 15:41:55Z  HJOrtmann
 * - HJO/SvenT: D3 Timermodell wg. C4 u.a.
 * Revision 1.11  1999/06/09 12:02:01  HJOrtmann
 * - HJO/MaPom: weiter für C4
 * Revision 1.10  1999/05/04 13:20:02  HJOrtmann
 * - HJO/MP: - C4 Änderungen, d.h. Unterstützung mehrerer
 *             Interfaces (D_MAX_CHANNEL)
 *           - D2_NO_LAPD für GSM Unterstützung
 * Revision 1.9  1996/10/30 18:45:12  HJORTMANN
 * - HJO: T1 Anpassungen wg. 1TR6
 * Revision 1.8  1996/10/29 18:11:04  HJORTMANN
 * - HJO/MP: D2/B2/X31 nach StateDiagramm neu
 * Revision 1.7  1996/10/10 18:22:06  HJORTMANN
 * - HJO: PLCI/NCCI Freigabe synchronisiert D/B3<-->CAPI
 * Revision 1.6  1996/10/01 15:25:02  HJORTMANN
 * - HJO: ein assert mehr an der richtigen Stelle
 * Revision 1.5  1996/09/30 15:01:19  HJORTMANN
 * - HJO: Freigabe der CR: ein falsches assert weniger
 * Revision 1.4  1996/09/24 18:21:00  HJORTMANN
 * - HJO/JOSH: wg. T1 Call Reference auf 16 bit, D3_KnowntoAppl nach D3
 * Revision 1.3  1996/07/25 22:24:34  DFRIEDEL
 * - Diego: Integration USA
 *          D3CRFree synchronisiert D2-Multi-CR-Managment
 * Revision 1.2  1996/03/27 14:27:16  HJORTMANN
 * - HJO: CR nicht doppelt vergeben
 * Revision 1.1  1996/03/08 16:21:45  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

#include "basetype.h"
#include "d3_data.h"
#include "d3_hndlr.h"
#include "d3_data.h"
#include "d3_cr.h"
#include "d3_bch.h"
#include "queues.h"
#include "d3_plci.h"
#if defined (NT_D_CHANNEL)
#include "d3n_cr.h"
#endif
#if !defined(D2L)
#include "d2_multi.h"
#endif
#include "debug.h"

static int CallReference = D3_DIRECTION + 1;

#if !defined(NDEBUG)
/*----- #define DEBUG -----*/
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int D3_GetNewCallReference(void)  {
    do {
#       if defined(T1)
#           if defined (TR6)
                if (++CallReference >= 0xff) CallReference = D3_DIRECTION + 1;
#           else
                if ((CallReference & 0x7f) != 0x7f) CallReference++;
                else {
                    CallReference += 0x100;
                    CallReference &= 0xff80;
                    if (CallReference == D3_DIRECTION)
                        CallReference = D3_DIRECTION + 1;
                }
                assert (CallReference & D3_DIRECTION);
                assert (CallReference != D3_DIRECTION);
#           endif
#       else
        if (++CallReference >= 0xff) CallReference = D3_DIRECTION + 1;
#       endif
    } while (D3_CRGet(CallReference) != NO_PLCI);

    return CallReference;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
PLCI D3_CRAlloc (int NewCR) {
    int plci;
#   ifdef DEBUG
    CA_PRINTF ("\nD3_CRAlloc(%x): ", NewCR);
#   endif

    plci = Plci_Alloc(D3_Interface);
    if (plci != NO_PLCI)
    {
        info(! D3_PLCIInUseByAppl);
        info(! D3_PLCIInUseByD3);
        D3_SetTransAction(plci);
        D3_InitTransAction(plci);
        D3_PLCIInUseByD3 = TRUE;
        D3_CallReference = NewCR;
        D3_CRInterface = D3_Interface;
#       ifdef DEBUG
        CA_PRINTF ("plci:%d interface:%d ", plci, D3_CRInterface);
#       endif
        return plci;
    }
#   ifdef DEBUG
    CA_PRINTF ("%d ", NO_PLCI);
#   endif
    return NO_PLCI;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
PLCI D3_CRAllocFromCapi (PLCI plci, int Interface) {
#   ifdef DEBUG
    CA_PRINTF ("\nD3_CRAllocFromCapi(%d): ", plci);
#   endif

#	if defined (NT_D_CHANNEL)
    if (IsNtChannel(Interface))
    {
        return D3N_CRAllocFromCapi(plci, Interface);
    }
#   endif
    if (plci == NO_PLCI) {
        int Old_Interface;
        Old_Interface = D3_Interface;
        D3_Interface  = Interface;
        /*----- outgoing call , PLCI/CR has to be allocated -----*/
        plci = D3_CRAlloc(D3_GetNewCallReference());
        D3_Interface  = Old_Interface;
    } else {
        /*----- incomming call, PLCI/CR already allocated by D3 -----*/
        D3_SetTransAction(plci);
        assert (D3_PLCIInUseByD3);
    }
    if (plci != NO_PLCI) {
        assert (!D3_PLCIInUseByAppl);
        D3_PLCIInUseByAppl = TRUE;
    }
#   ifdef DEBUG
    CA_PRINTF (": %d", plci);
#   endif
    return plci;
}

/*---------------------------------------------------------------------------*\
 * B-Kanal und CR freigegen, D3 PLCI sp„ter freigeben
\*---------------------------------------------------------------------------*/
void D3_CRFree() {
    assert (D3Data.plci != NO_PLCI);
    assert (D3_State == 0);
    if (D3_PLCICRFreePending) {
#       ifdef DEBUG
        CA_PRINTF ("\nD3_CRFree(%d) already pending ", D3Data.plci);
#       endif
        return;
    }
#   ifdef DEBUG
    CA_PRINTF ("\nD3_CRFree(%d) ", D3Data.plci);
#   endif
    D3_BClose();
    D3_BFree();
#   if defined (MULTI_D2)
    /*----- D2-Multi-Managment informieren -----*/
    D2_MultiFreeCR (D3_CallReference);
#   endif
    D3_CallReference = D3_DIRECTION;
    D3_CRInterface = 0;
    /*----- D3_PLCIInUseByD3 erst sp„ter l”schen! -----*/
    CAPI_DEnqueue32 (DL_CR_FREE_IND, D3Data.plci, 0, D3_ChanId);
    D3_PLCICRFreePending = TRUE;
    D3_SETTIMER(0);
}

/*---------------------------------------------------------------------------*\
 * D3-PLCI erst freigeben, wenn Best„tigung von CAPI erfolgt ist
\*---------------------------------------------------------------------------*/
void D3_CRFreeD3FromCapi (PLCI plci) {
#   ifdef DEBUG
    CA_PRINTF ("\nD3_CRFreeD3FromCapi(%d) ", plci);
#   endif
#	if defined (NT_D_CHANNEL)
    if (IsNtChannel(Plci_GetInterface(plci)))
    {
//        D3N_CRFreeD3FromCapi (plci);
        return;
    }
#	endif
    assert (plci != NO_PLCI);
    D3_SetTransAction(plci);
    assert (D3_State == 0);
    info(D3_PLCIInUseByD3);
    /* falls X.31, folgendes assert(D3_PLCICRFreePending) ignorieren ! */
    info(D3_PLCICRFreePending);
    D3_PLCICRFreePending = FALSE;
    D3_PLCIInUseByD3 = FALSE;
    if ((! D3_PLCIInUseByAppl) && (! D3_PLCIInUseByD3))
    {
         Plci_Free(plci);
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void D3_CRFreeFromCapi (PLCI plci, BOOL FreeCr) {

#  ifdef DEBUG
   CA_PRINTF ("\nD3_CRFreeFromCapi(%d) ", plci);
#  endif
   D3_SetTransAction(plci);

#  if defined (NT_D_CHANNEL)
   if (IsNtChannel(Plci_GetInterface(plci)))
   {
       D3N_CRFreeFromCapi(plci, TRUE);
       return;
   }
#  endif

   assert (D3_PLCIInUseByAppl);
   D3_PLCIInUseByAppl = FALSE;
   if (FreeCr)
   {
        D3_CRFreeD3FromCapi(plci);
   }
   else
   {
       if ((! D3_PLCIInUseByAppl) && (! D3_PLCIInUseByD3))
       {
            Plci_Free(plci);
       }
   }
}

/*---------------------------------------------------------------------------*\
 *
 * int D3_CRGet (int CR)
 *
 *      versucht, den passenden Eintrag in der CR-Tabelle zu finden, und
 *      liefert den dazugeh”rigen plci ( == Index in CR-Tabelle), oder
 *      -1 falls zu dieser Call Reference kein Eintrag vorhanden ist
\*---------------------------------------------------------------------------*/
PLCI D3_CRGet (int CR) {
    int     plci;
    for (plci = 0; plci < D3_MAX_PLCI; plci++) {
        D3_SetTransAction(plci);
        if (D3_PLCIInUse && (D3_CallReference == CR) && (D3_Interface == D3_CRInterface)) {
            return plci;
        }
    }
    return NO_PLCI;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
BOOL D3_CheckReleaseD2(void) {
    PLCI        plci, old;

    if (D3_D2Status != D2_CONNECTED) return FALSE;
    old = D3Data.plci;
    for (plci = 0; plci < D3_MAX_PLCI; plci++) {
        D3_SetTransAction(plci);
        if (D3_PLCIInUseByD3 && (D3_CRInterface == D3_Interface))
	    break;
    }
    D3_SetTransAction(old);
    return plci >= D3_MAX_PLCI;
}

