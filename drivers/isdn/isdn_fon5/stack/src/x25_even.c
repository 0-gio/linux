/*---------------------------------------------------------------------------*\

 * $Id: x25_even.c 1.8 2006/02/16 18:00:44Z strevisany Exp $

 * $Log: x25_even.c $
 * Revision 1.8  2006/02/16 18:00:44Z  strevisany
 * - CF fuer NT-Mode geht
 * Revision 1.7  2004/08/20 09:53:32Z  MPlein
 * -MP: Kosmetik
 * Revision 1.6  2004/08/20 09:07:25Z  NPansch
 * - NP: 64-Bit: Warnings beseitigt
 * Revision 1.5  1998/03/02 17:15:21Z  HJOrtmann
 * - MP: neue T.90 Behandlung
 * Revision 1.4  1998/02/23 09:08:01  HJOrtmann
 * - HJO/MP: X.25/T.90 Resourcenverwaltung bei Abbau
 * Revision 1.3  1998/01/16 15:25:55  HJOrtmann
 * - MP: neue E2 (Statusmaschinen), neue Ressourcefreigabe (kein READY_IND mehr)
 * Revision 1.2  1996/07/18 16:39:59  HJORTMANN
 * - MP: V.120 asynchron und bit transparent mode
 *       dabei erste 32-bit Queue eingefhrt
 * Revision 1.1  1996/03/08 16:22:13  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*\
 * Globale Includes
\*-------------------------------------------------------------------------*/
#include "basetype.h"

#ifdef X25

/*-------------------------------------------------------------------------*\
 * Lokale Includes
\*-------------------------------------------------------------------------*/
#include "x25_rmac.h"
/*-------------------------------------------------------------------------*\
 * Das erste (Fifo) Element der PendingQueue wird aus der Queue extrahiert.
 * und die freien Ressourcen freigegeben
\*-------------------------------------------------------------------------*/
void X25Ev_DeQueueEvent
     (X25TEv_Pending         *(*Anchor))
{
    X25TEv_Pending           *Event;

    /* First QueueEvent extrahieren */
    Event = (X25TEv_Pending *) Liste_RemoveFirst(Anchor);
    /* Restauriere die B3_Msg so, daá die Umgebung glaubt, die */
    /* Message sei gerade eingetroffen */
    B3_Msg.Msg = Event->B3Msg;
    /* B3_Param1 zu B3_Msg.Msg passend restaurieren. */
    B3_Param1 = Event->B3Param1;
    /* B3_Param2 zu B3_Msg.Msg passend restaurieren. */
    B3_Param2 = Event->B3Param2;
    /* EventSpeicher freigeben */
    MEM_SubFree(NULL, Event);
    return;
}
/*-------------------------------------------------------------------------*\
 * Freigabe der Pending-Events-Ressourcen und senden der korrespondierenden
 * Antwort an die entsprechende Schicht
\*-------------------------------------------------------------------------*/
void X25Ev_ClearPendingEvents
     (X25TEv_Pending         *(*Anchor))
{
    int32                    Msg;
    int32                    Param1;
    int32                    Param2;

    Msg = B3_Msg.Msg;
    Param1 = B3_Param1;
    Param2 = B3_Param2;
    /* Liste enth„lt NL_ESTABLISH_REQ, NL_RELEASE_REQ oder NL_DATA_REQ */
    while (Liste_IsNotEmpty(*Anchor))
    {
        /* Ersten PendingEvent aus der PendingListe extrahieren */
        X25Ev_DeQueueEvent(Anchor);
        /* Confirmation an Capi. Soll seine Ressourcen freigeben */
        X25Rm_SendResponse();
    }
    B3_Msg.Msg = (USHORT) Msg;
    B3_Param1 = Param1;
    B3_Param2 = Param2;
}
/*-------------------------------------------------------------------------*\
 * Einqueuen der "notwendige" Umgebung als Event in die PendingEvent Fifo
\*-------------------------------------------------------------------------*/
BOOL X25Ev_QueueEvent
     (X25TEv_Pending         *(*Anchor))
{
    X25TEv_Pending           *Event;

    /* Memory anfordern */
    Event = MEM_SubAlloc(NULL, sizeof(X25TEv_Pending));
    if (Event == NULL)
    {
        return FALSE;
    }
    /* B3Msg in das Event kopieren */
    Event->B3Msg = B3_Msg.Msg;
    /* B3_Param1 in das Event kopieren */
    Event->B3Param1 = B3_Param1;
    /* B3_Param2 in das Event kopieren */
    Event->B3Param2 = B3_Param2;
    /* In die PendingEvent-QUEUE einqueuen */
    Liste_Append(Anchor, Event);
    return TRUE;
}

#else /* X25 */
#if !defined(__linux__)
static int                   X25EVEN_NURWEGENDEMCOMPILER;
#endif/*--- #if !defined(__linux__) ---*/
#endif /* X25 */
