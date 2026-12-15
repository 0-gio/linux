/*---------------------------------------------------------------------------*\
 * Modul : d2_spid.cpp created at Thu 20-Jun-1996 14:59:38 by Diego
 *
 * $Id: d2_multi.c 1.11 2001/11/26 14:09:36Z mplein Exp $
 *
 * $Log: d2_multi.c $
 * Revision 1.11  2001/11/26 14:09:36Z  mplein
 * -MP: PH_DEAKT_IND mit (Param1, Param2)
 * Revision 1.10  2000/07/10 14:22:46Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.9  1998/11/11 16:14:10Z  HJOrtmann
 * - HJO/MP: Debugausgaben über MDEBUG
 *           *ResetAllRessourcen (nur C_PASSIV) vorbereitet
 * Revision 1.8  1998/04/20 12:07:03  HJOrtmann
 * - MP: Anpassung für MULTI_D2 durchgeführt
 * Revision 1.7  1997/04/24 09:42:30  HJORTMANN
 * - HJO: Testausgaben ber DEBUG
 * Revision 1.6  1997/02/04 14:21:20  DFRIEDEL
 * - Diego: Keine parallele Nutzung von D3-Timern mehr. Jetzt wird ein extra
 *          Timer, der der D2 zugeordnet ist, eingesetzt.
 *          Serialisierung der Spid-Managment Aktionen: Es l„uft zu einem
 *          Zeitpunkt nur eine Spid Registrierung.
 *          Abfangen von 5ESS Managment Frames, so daá diese nicht die D3
 *          verwirren
 * Revision 1.5  1996/10/18 14:31:51  HJORTMANN
 * - HJO/MP: Messages berarbeitet
 * Revision 1.4  1996/10/04 10:57:03  HJORTMANN
 * - HJO/MP: 32bit QueueOps von E1 bis CAPI - Step 1
 * Revision 1.3  1996/09/09 15:09:17  HJORTMANN
 *  -HJO: Warninglevel auch fr DEBUG Version
 * Revision 1.2  1996/08/23 17:48:59  DFRIEDEL
 * - Diego: CPP->C
 * Revision 1.1  1996/08/23 17:48:08  DFRIEDEL
 * Initial revision
 * Revision 1.3  1996/08/01 18:16:12  DFRIEDEL
 * - Diego: Registrierung der SPID zeitberwacht - es werden D3 Timer
 *          fr plci 0/1 benutzt, da D3 noch nicht aktiv
 * Revision 1.2  1996/07/26 22:47:00  DFRIEDEL
 * - Diego: Einfhrung SPID-Managment-Funktionen fr USA
 * Revision 1.1  1996/07/25 22:26:59  DFRIEDEL
 * Initial revision
\*---------------------------------------------------------------------------*/
#include "basetype.h"
#include "b2_timer.h"
#include "queues.h"
#include "messages.h"
#include "ddata.h"
#include "b2_base.h"
#include "b2.h"

#include "lower.h"
#include "patch.h"
#include "d2_links.h"
#include "d2_multi.h"

/* #define DEBUG */
#include "debug.h"

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static unsigned      fPendingEstReq = FALSE;
static unsigned      fVeryFirst     = TRUE;
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned D2_MultiInit (void) {

    fPendingEstReq = FALSE;
    fVeryFirst = TRUE;
    return D2LinkMgt_Init ();
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void D2_MultiHandler
     (ChT_Channel ChanId, USHORT Message, USHORT Param, int32 Param2)
{

#   if defined(DEBUG)
    CA_PRINTF( "[%x]D2Multi:%s(%x) VeryFirst=%x PendingEstReq=%x",
               ChanId, MSGTYPE(Message), Param, fVeryFirst, fPendingEstReq
             );
#   endif
    switch (Message)
    {
    case DL_ESTABLISH_REQ:
            if (fPendingEstReq) break;
            fPendingEstReq = TRUE;
            /*----- kein break -----*/
    case DL_AKT_REQ:
    case DL_DEAKT_REQ:
    case DL_RELEASE_REQ:
            D2LinkMgt_SendToAllD2links (Message, Param, Param2);
            return;
    case DL_READY_REQ:
            D2_SingleHandler(Param >> 8, Message, Param & 0x00ff, 0);
            return;
    case PH_DEAKT_IND:
            fPendingEstReq = FALSE;
            fVeryFirst     = FALSE;
            D2LinkMgt_SendToAllD2links (Message, Param, Param2);
            return;
    case PH_AKT_IND:
            if (D2_ON && !fPendingEstReq && !fVeryFirst) {
                D2_Enqueue32 (DL_ESTABLISH_REQ, 10, 0, ChC_IsDChan0);
            }
            D2LinkMgt_SendToAllD2links (Message, Param, Param2);
            return;
    case DL_DATA_REQ:
            D2LinkMgt_RouteToD2link (Param);
            return;
    case TIMER_IND:
            /*----- TimerInd fr Spid Managment  -----*/
            if (ChM_GetChannelNr (ChanId) == 2) {
                D2LinkMgt_TimerInd (Message, Param);
                return;
            }
            /*----- kein break -----*/
    case DL_CHECK_TEI_REQ:
    case DL_TEI_DENIED_REQ :
    case DL_TEI_REMOVE_REQ :
    case DL_TEI_ASSIGN_REQ :
    case DL_SET_TIMER_REQ:
    case PH_DATA_IND:
    case PH_INVAL_DATA_IND:
            D2_SingleHandler (ChanId, Message, Param, 0);
            return;
    case PH_DATA_CONF:
            /*----- don't care -----*/
            return;
    default:
#           if defined (DEBUG)
            CA_PRINTF("D2-Multi-D2: unexpected Message %s", MSGTYPE (Message));
#           endif
            return;
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(DEBUG)
static ChT_Channel   DebubChanId;
static BOOL Debug_D3_MultiDequeue
#else
BOOL D3_MultiDequeue
#endif
     (USHORT *Message, USHORT *Param, USHORT *Param2)
{
    ChT_Channel ChanId;
    int32       P1;
    int32       P2;
    unsigned    IgnoreMessage;

    *Message = D3_Dequeue32(&P1, &P2, &ChanId);
    *Param   = (USHORT) P1;
    *Param2   = (USHORT) P2;


#   if defined(DEBUG)
    DebubChanId = ChanId;
    CA_PRINTF( "[%x]D3MultiDequeue:%s(%x-%x)", ChanId, MSGTYPE(*Message),
               *Param, *Param2
             );
#   endif
    switch (*Message)
    {
    case DL_ESTABLISH_IND:
            /*----- fr ChanId == 0 haben wir uns das aus d2_links eingequeued -----*/
            if (ChanId != 0) {
                fPendingEstReq = FALSE;
                fVeryFirst     = FALSE;
                /*----- erst wenn alle D2-links oben sind aufbauen -----*/
                return D2LinkMgt_FilterEstablish (ChanId, Message, Param);
            }
            break;
    case DL_RELEASE_IND:
            fPendingEstReq = FALSE;
            fVeryFirst     = FALSE;
            /*----- wenn mind. ein D2-link weg ist -> D3 ind -----*/
            D2LinkMgt_ResetD2link (ChanId);
            D2LinkMgt_ReleaseD2links (*Param);
            return 0;
    case DL_UNIT_DATA_IND:
            assert (ChanId == ChC_IsDChan0);
            /*----- check SPID Messages and for new CR or release CR -----*/
            return D2LinkMgt_FilterData (ChanId, Message, Param, Param2, TRUE);
    case DL_DATA_IND:
            /*----- check SPID Messages and for new CR or release CR -----*/
            IgnoreMessage = D2LinkMgt_FilterData
                           (ChanId, Message, Param, Param2, FALSE);
            if (((*Message) == DL_DATA_IND) && (IgnoreMessage == 0))
            {
                assert(((*Param2) & 0xff00) == 0);
                (*Param2) |= (ChanId << 8);
            }
            return IgnoreMessage;
    }
    return 0;
}
/*-------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------*/
#if defined(DEBUG)
BOOL D3_MultiDequeue (USHORT *Message, USHORT *Param, USHORT *Param2)
{
    BOOL IgnoreMessage;

    IgnoreMessage = Debug_D3_MultiDequeue(Message, Param, Param2);
    if (IgnoreMessage == 0)
    {
        CA_PRINTF( "[%x]D3MultiMsgAvail:%s(%x-%x)", DebubChanId,
                   MSGTYPE(*Message), *Param, *Param2
                 );
    }
    return IgnoreMessage;
}
#endif
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void D2_MultiFreeCR (BYTE CR) {

    D2LinkMgt_D3FreeCR (CR);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned D2_SpidQueryState (unsigned index) {

    return D2LinkMgt_SpidQueryStatus (index);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned D2_SpidChange (unsigned index, const char *DN, const char *SPID) {

    return D2LinkMgt_SpidChange (index, DN, SPID);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
