/*---------------------------------------------------------------------------*\
 * $Id: d3n_cr.c 1.12 2006/10/16 17:09:33Z strevisany Exp $
 * $Log: d3n_cr.c $
 * Revision 1.12  2006/10/16 17:09:33Z  strevisany
 * Revision 1.11  2006/02/16 18:00:15Z  strevisany
 * - CF fuer NT-Mode geht
 * Revision 1.10  2005/12/05 16:48:41Z  strevisany
 * Revision 1.9  2005/08/30 12:11:32Z  strevisany
 * Revision 1.8  2005/08/19 07:32:52Z  strevisany
 * Revision 1.7  2005/03/10 09:14:44Z  broesicke
 * Revision 1.6  2005/03/03 10:56:40Z  klinde
 * NT-Mode Weiterentwicklung
 * Revision 1.5  2005/02/22 09:09:46Z  MPlein
 * -KL/MP: NT_MODE
 * Revision 1.4  2005/02/09 15:53:11Z  MPlein
 * -MP: Fehlende Includes
 * Revision 1.3  2005/02/09 13:20:21Z  MPlein
 * -KL/MP: NT_MODE
 * Revision 1.2  2005/02/09 11:08:36Z  MPlein
 * -KL/MP: Neue Namen zwecks NT_MODE Integration
 * Revision 1.1  2005/02/09 11:02:06Z  MPlein
 * Initial revision
\*---------------------------------------------------------------------------*/

#include "basetype.h"
#include "d3n_cr.h"
#include "messages.h"
#include "queues.h"
#include "d2_multi.h"
#include "debug.h"
#include "d3n_const.h"
#include "d3n_interface.h"
#include "d3n_ressource.h"
#include "d3_plci.h"
#include "d3_data.h"
#include "dconsts.h"

#if !defined(KILL_NT_MODE)

#if !defined(NDEBUG)
/*----- #define DEBUG -----*/
static int initialized = 0;
#endif

unsigned    D3N_CallHandle[D3_MAX_PLCI]; /* Null == unbenutzt (illegaler CallHandle) */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void D3N_CrInit(void)
{
    memset(D3N_CallHandle, 0, sizeof(D3N_CallHandle));
#if !defined(NDEBUG)
    initialized = 1;
#endif
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
PLCI D3N_CRAlloc (unsigned NewCallHandle) {
    int plci;

//    CA_PRINTF("D3N_CRAlloc: NewCallHandle(0x%02x)\n", NewCallHandle);
#if !defined(NDEBUG)
    assert(initialized);
#endif

    plci = Plci_Alloc(D3N_GlobalData.FirstNtControllerOffset + ExtractControllerFromCallhandle(NewCallHandle));
    if (plci != NO_PLCI) {
        info(D3N_CallHandle[plci] == 0);
        D3N_CallHandle[plci] = NewCallHandle;
//        CA_PRINTF("D3N_CRAlloc: plci(%u)\n", plci);
            return plci;
        }
//    CA_PRINTF("D3N_CRAlloc: kein Eintrag mehr frei !\n", plci);
    return NO_PLCI;
}

/*---------------------------------------------------------------------------*\
 * B-Kanal und CR freigegen, D3 PLCI später freigeben
\*---------------------------------------------------------------------------*/
void D3N_CRFree(PLCI plci) {
#if !defined(NDEBUG)
    assert(initialized);
#endif
    assert(IsNtChannel(Plci_GetInterface(plci)));
    CAPI_DEnqueue32
    ( DL_CR_FREE_IND, plci, 0,
      ChM_CreateChanId(ChC_DChanId, Plci_GetInterface(plci))
    );
}


/*---------------------------------------------------------------------------*\
 *
 * int D3N_FindPlciByCallHandle (int CallHandle)
 *
 *      versucht, den passenden Eintrag in der CallHandle-Tabelle zu finden, und
 *      liefert den dazugeh”rigen plci ( == Index in CallHandle-Tabelle), oder
 *      -1 falls zu dieser Call Reference kein Eintrag vorhanden ist
\*---------------------------------------------------------------------------*/
PLCI D3N_FindPlciByCallHandle (unsigned CallHandle) {
    int     plci;

//    CA_PRINTF("D3N_FindPlciByCallHandle: CallHandle(0x%02x)\n", CallHandle);
	if (CallHandle != 0) for (plci = 0; plci < D3_MAX_PLCI; plci++) {
        if (D3N_CallHandle[plci] == CallHandle) {
//            CA_PRINTF("D3N_FindPlciByCallHandle: plci(0x%02x)\n", plci);
            assert(IsNtChannel(Plci_GetInterface(plci)));
            return plci;
        }
    }
//    CA_PRINTF("D3N_FindPlciByCallHandle: CallHandle nicht gefunden\n");
    return NO_PLCI;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned D3N_FindCallHandleByPlci (PLCI plci)
{
    assert((unsigned)plci < (unsigned)D3_MAX_PLCI);
    if ((unsigned)plci >= (unsigned)D3_MAX_PLCI)
        return 0;       
//    CA_PRINTF("D3N_FindCallHandleByPlci: plci(%u) CallHandle(0x%02x)\n", plci, D3N_CallHandle[plci]);
    assert(IsNtChannel(Plci_GetInterface(plci)));
    return D3N_CallHandle[plci];
}

/*###########################################################################*\
###############################################################################
###############                                                 ###############
###############  Funktionen die vom CAPI aus aufgerufen werden  ###############
###############                                                 ###############
###############################################################################
\*###########################################################################*/

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
PLCI D3N_CRAllocFromCapi (PLCI plci, int Interface) {
#   ifdef DEBUG
//    CA_PRINTF ("\nD3N_CRAllocFromCapi(%d): ", plci);
#   endif
    if (plci == NO_PLCI) {
        /*----- outgoing call , PLCI/CR has to be allocated -----*/
        plci = D3N_CRAlloc(D3N_NewCallHandle_CAPI(Interface));
    } else {
        /*----- incoming call, PLCI/CallHandle already allocated by D3 -----*/
        assert(plci < D3_MAX_PLCI);

    }
    assert(IsNtChannel(Plci_GetInterface(plci)));
    return plci;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void D3N_CRFreeFromCapi (PLCI plci, BOOL FreeCr) {
#  ifdef DEBUG
//   CA_PRINTF ("\nD3N_CRFreeFromCapi(%d) ", plci);
#  endif
   assert(IsNtChannel(Plci_GetInterface(plci)));
   if (FreeCr) D3N_CRFreeD3FromCapi(plci);
}

/*---------------------------------------------------------------------------*\
 * D3-PLCI erst freigeben, wenn Bestätigung von CAPI erfolgt ist
\*---------------------------------------------------------------------------*/
void D3N_CRFreeD3FromCapi (PLCI plci) {
#   ifdef DEBUG
//    CA_PRINTF ("\nD3N_CRFreeD3FromCapi(%d) ", plci);
#   endif
    assert(plci < D3_MAX_PLCI);
    assert(D3N_CallHandle[plci] != 0);
    assert(IsNtChannel(Plci_GetInterface(plci)));
    D3N_CallHandle[plci] = 0;
    Plci_Free(plci);
}

#endif /* #if !defined(KILL_NT_MODE) */
