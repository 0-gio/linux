/*---------------------------------------------------------------------------*\
 *
 *  $Id: e1_dchan.c 1.1 2004/01/26 12:22:42Z mpommerenke Exp $
 * 
 *  $Log: e1_dchan.c $
 *  Revision 1.1  2004/01/26 12:22:42Z  mpommerenke
 *  Initial revision
 *  Revision 1.13  2003/02/25 11:39:37Z  NPansch
 *  - NP: ATM: bei D1_GetState() auch den ATM-Controller prüfen
 *  Revision 1.12  2001/05/11 09:24:02Z  NPansch
 *  - NP: Meldung von Ebene1-Close-Fehlerwerten an Ebene2;
 *        Aufteilung des D1-Timer-Handling auf Controller
 *  Revision 1.11  1999/10/28 12:19:38Z  NPansch
 *  - NP: kein E1_CloseReady() im Interrupt-Kontext
 *  Revision 1.10  1999/09/16 15:54:38Z  NPansch
 *  - NP: Initialisierung überarbeitet
 *  Revision 1.9  1999/09/10 11:28:34Z  NPansch
 *  - NP: Anpassung für Analog-Schnittstellenänderung
 *  Revision 1.8  1999/08/06 13:38:13Z  NPansch
 *  - NP: neue Schnittstellenspec (to do: usb/v24)
 *  Revision 1.7  1999/05/06 10:56:51  NPansch
 *  - NP: Kanalnummer der Messages ignorieren wegen X.31
 *  Revision 1.6  1999/04/22 14:10:35  NPansch
 *  - NP: "Füße hoch/runter" in Block-Ebene verlagert
 *  Revision 1.5  1999/03/18 13:22:36  NPANSCH
 *  - NP: Funktionen für Transparent-Kanal und GetEEPROMData
 *        in BLK-Ebene verlagert; Bildung BChannelInfo (56k) korrigiert
 *  Revision 1.4  1999/01/22 12:18:06  NPANSCH
 *  - NP: Aufteilung E1-Header
 *  Revision 1.3  1998/12/22 13:03:52  HJOrtmann
 *  - NP: vollduplex, neue BLK-Schnittstelle
 *
\*---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*\
 * include 
\*---------------------------------------------------------------------------*/
#include "basetype.h"
#include "e1.h"
#include "e1_priv.h"

#include "queues.h"
#include "messages.h"
#include "blk.h"
#include "debug.h"
#include "mytimer.h"
#include "trace.h"

#if defined(NT_MODE)
#include "d2l_d1.h"
#endif

/*---------------------------------------------------------------------------*\
 * Handler für den D-Kanal
\*---------------------------------------------------------------------------*/
void D1_Handler(void)
{
    E1_DATA*      E1DataPtr;
    unsigned int  Message;
    unsigned int  Param1;
    unsigned int  Param2;
    BCHAN         DChan;

    if (E1_InitStatus == INIT_RESET)
        return;

    Message = D1_Dequeue32(&Param1, &Param2, &DChan);   /* Message holen     */

    E1_ACCESS(DChan);                                   /* Kanal auswählen   */
    switch (Message)
    {
    case PH_AKT_REQ:
#if defined(E1_DEBUG)
    CA_PRINTF("[%x]E1: PH_AKT_REQ \n", DChan);
#endif
        TraceRxIRQ(DChan, E1_TraceAktReqMsg, E1_TraceAktReqMsgSize);
        E1_Open(DChan,
                CAP20_B1_HDLC64,
                NULL,
                CAP20_B3_Nul,
                NULL,
                NULL,
                FALSE,
                FALSE,
                BLOCK_SIZE,
                BLOCK_SIZE);
        return;

    case PH_RELEASE_REQ:
        TraceRxIRQ(DChan, E1_TraceDeaktReqMsg, E1_TraceDeaktReqMsgSize);
        E1_Close(DChan);                                /* Kanal schließen   */
        return;

    case PH_DEAKT_REQ:
        TraceRxIRQ(DChan, E1_TraceDeaktReqMsg, E1_TraceDeaktReqMsgSize);
        E1_Close(DChan);                                /* Kanal schließen   */
        return;

    case PH_AKT_IND:         
        TraceRxIRQ(DChan, E1_TraceAktIndMsg, E1_TraceAktIndMsgSize);
#if defined(NT_MODE)
        if (IsDChanNT(DChan))
        {
            return;
        }
#endif
        D2_Enqueue32(Message, 0, 0, DChan);
        return;

    case PH_DEAKT_IND:
        TraceRxIRQ(DChan, E1_TraceDeaktIndMsg, E1_TraceDeaktIndMsgSize);
        D2_Enqueue32(Message, 0, 0, DChan);
        return;

    case PH_DATA_REQ:
        if (E1_Active == TRUE)   /* bei inaktivem Kanal Message ignorieren ! */
        {
            BLK_TxStart(DChan);  /* Senden anstoßen, auch wenn's schon läuft */
        }
        return;

#if defined(_transputer)
    case DL_SET_TIMER_REQ:       /* Timer im low-urgent Modus starten */
        D1_SetTimer(DChan, Param1, 1, 0);
        return;
#endif

#if !defined(C4)
    case TIMER_IND:
#if defined(ATM)
        BLK_HandleTimer(DChan);
#else
        BLK_HandleTimer();       /* D1-Timeouts an Block-Ebene melden */
#endif
        return;
#endif
    
    case PH_CLOSE_ILVL_IND:
#if defined(ATM) 
        E1_CloseReady(DChan, 0);
#else
        E1_CloseReady(DChan);
#endif
        return;
    }
}

/*---------------------------------------------------------------------------*\
 * Test, ob D-Kanal aktiv
\*---------------------------------------------------------------------------*/
int D1_GetState(BCHAN DChan)
{
    E1_DATA* E1DataPtr;

    if (E1_InitStatus == INIT_RESET)
        return 0;

#if defined(ATM) 
    /* ATM-Controller ist aktiv, wenn ATM-Lib offen ist (= ATM-Kanal aktiv) */
    E1_ACCESS(ATM_BCHAN);
    if (E1_Active == TRUE)
        return 1;
#endif

    E1_ACCESS(DChan);
    return (E1_Active == TRUE) ? 1 : 0;
}

/*---------------------------------------------------------------------------*\
 * aktuelles Senden auf D-Kanal abbrechen
\*---------------------------------------------------------------------------*/
void E1D_FlushTx(BCHAN DChan)
{
    E1_DATA* E1DataPtr;

    if (E1_InitStatus == INIT_RESET)
        return;

    E1_ACCESS(DChan);
    if (E1_Active == FALSE)    /* kein Flush im inaktiven Kanal nötig*/ 
        return;

#if defined(E1_DEBUG) && 0
    CA_PRINTF("[%x]E1: E1D_FlushTx() \n", DChan);
#endif
	SendDTraceMessage(DChan, "TX_FLUSH", sizeof("TX_FLUSH")); 
    E1_FlushTx(DChan);         /* FlushTx für D-Kanal mit Abort aufrufen */
    BLK_Flush(DChan, TRUE);    /* BLK-Ebene flushen                      */
}

/*---------------------------------------------------------------------------*\
 * D1-Timer starten
\*---------------------------------------------------------------------------*/
void E1_SetTimer(unsigned int Interface, unsigned int Time)
{
#if defined(_transputer)
    /* Auf der B1 darf der D1-Stacktimer nicht im high-urgent gesetzt werden.*/
    D1_Enqueue32(DL_SET_TIMER_REQ, Time, 0, Interface);
#else
    D1_SetTimer(Interface, Time, 1, 0);
#endif
}

/*---------------------------------------------------------------------------*\
 * D1-Timer stoppen
\*---------------------------------------------------------------------------*/
void E1_StopTimer(unsigned int Interface)
{
    D1_StopTimer(Interface);
}
