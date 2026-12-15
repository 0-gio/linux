/*---------------------------------------------------------------------------*\

 * $Id: b2_txreq.c 1.19 2001/07/18 09:40:53Z mplein Exp $

 * $Log: b2_txreq.c $
 * Revision 1.19  2001/07/18 09:40:53Z  mplein
 * -MP: V42LapM ist neu
 * Revision 1.18  2001/05/14 12:01:29Z  mplein
 * -MP: Kosmetik
 * Revision 1.17  2000/07/10 14:22:35Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.16  1999/09/06 13:10:43Z  HJOrtmann
 * - HJO/MP: Parameter E3->E2->E3 (f¸r NCCI/sp‰ter PLCI),
 *            DATA_ Messages mit Connection Identifier
 * Revision 1.15  1999/06/07 16:34:08  HJOrtmann
 * - HJO: 1TR6 und/oder CompilerWarnings
 * Revision 1.14  1999/05/04 13:19:54  HJOrtmann
 * - HJO/MP: - C4 ƒnderungen, d.h. Unterst¸tzung mehrerer
 *             Interfaces (D_MAX_CHANNEL)
 *           - D2_NO_LAPD f¸r GSM Unterst¸tzung
 * Revision 1.13  1999/04/13 10:45:23  HJOrtmann
 * - HJO: RESET_REQ f¸hrt zu DATA_CONFs (wg.
 *        ApplTxWindowsSize) und zu keinem Abbau
 * Revision 1.12  1998/12/09 16:02:31  HJOrtmann
 * - HJO/MP: DL_RESET_REQ/IND bearbeiten
 * Revision 1.11  1998/01/22 11:58:34  HJOrtmann
 * - HJO/MP: Kosmetik (auf Wunsch von MP)
 * Revision 1.10  1998/01/16 15:24:52  HJOrtmann
 * - MP: neue E2 (Statusmaschinen), neue Ressourcefreigabe (kein READY_IND mehr)
 * Revision 1.9  1997/05/29 10:15:05  HJOrtmann
 * - HJO/MP: IFrameT200 Behandlung BugFixed
 * Revision 1.8  1997/04/07 14:43:34  HJORTMANN
 * - HJO/MP: B2V_DataReqToLayer1 jetzt ZÑhler der SendewÅnsche
 * Revision 1.7  1997/04/02 10:59:31  HJORTMANN
 * - HJO: V.42bis neu (Open sofort, Aushandlung)
 * Revision 1.6  1996/09/27 10:44:19  HJORTMANN
 * - HJO/MP: Umstellen auf 32bit Queue Operationen
 * Revision 1.5  1996/07/18 16:39:56  HJORTMANN
 * - MP: V.120 asynchron und bit transparent mode
 *       dabei erste 32-bit Queue eingefÅhrt
 * Revision 1.4  1996/06/21 15:58:00  HJORTMANN
 * - HJO: V.42bis neue Schnittstelle
 * Revision 1.3  1996/06/17 17:39:11  HJORTMANN
 * - HJO/MP: D2 Abnahme gemÑ· CTS2
 *           V.42 bis Vorarbeiten
 * Revision 1.2  1996/05/15 11:34:06  HJORTMANN
 * - HJO/MP: lost UA --> kein Reestablish, wenn noch keine Daten ausgetauscht
 *           wurden
 * Revision 1.1  1996/03/08 16:21:30  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#include "basetype.h"
#include "messages.h"
#include "critical.h"
#include "queues.h"
#include "b2_queue.h"
#include "b2_timer.h"
#include "b2_scan.h"
#include "b2_reset.h"
#include "b3_irq.h"
#include "debug.h"
#include "mem_sub.h"
#include "mdebug.h"
/*-------------------------------------------------------------------------*\
 * Ein Iframe darf dann gesendet werden, wenn
 *    o Ein Iframe mit SRej angefordert wurde,
 *    o die WindowSize nicht ausgeschîft ist,
 *    o Iframes zum senden anstehen.
 *    o Remote hat zuletzt "Rr"-Ñhnliches Sframe (nicht RNR) signalisiert
\*-------------------------------------------------------------------------*/
BOOL B2Tx_IframeToSend(void)
{
#   if defined(B2V42LAPM)
    /* Ein SRejected-Iframe kann nicht abhÑngig von Busy sein. */
    /* Ob alle Ressourcen gesendet sind, ist dabei auch egal. */
    if (Liste_IsNotEmpty(B2VrTx_SRejectedIframeQueue))
    {
        return TRUE;
    }
#   endif /* defined(B2V42LAPM) */
    return (B2VrTx_CountWaitAck < B2Vc_TxWindowSize)
           && ( B2MTx_Handle(B2VrTx_LastE1Handle + 1)
                != B2VrTx_FirstFreeHandle
              )
           && (B2VrRx_RemoteState == B2CRx_RrReceived);
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void B2Tx_SendNextIFrame(void)
{
    /* Wenn WindowSize nicht ausgeschîft, Iframes zum senden anstehen, */
    /* Remote ein "Rr" (nicht RNR) signalisierte und E1 ohne Auftrag ist */
    if (B2Tx_IframeToSend())
    {
        /* Signalisiere DataReq an die Ebene 1 */
        B2Vc_DataReqToLayer1++;
    }
}
/*-------------------------------------------------------------------------*\
 * Baue soviel Frames in der FrameQueue auf, wie mîglich.
\*-------------------------------------------------------------------------*/
static void B2Tx_FillSendQueueFromEnqueueList(void)
{
    B2TTx_PendingFrames      *B2Tx_FrameInfo;
    B2TTx_IframeBuffer       *B2Tx_IFrame;

    /* Solange noch Platz zum einqueuen ist, kann eingequeut werden. */
    /* B2Tx_CountQueuedFrames = Anzahl Frames in der Tx-Queue insgesamt. */
    while (B2VrTx_CountQueuedFrames < (B2CCo_X75NumberOfHandles - 1))
    {
        /* Selektiere das erste zu sendene Frame */
        B2Tx_FrameInfo = (B2TTx_PendingFrames *)
                         Liste_RemoveFirst(&B2VrTx_PendingFrames);
        /* Gab es ein Frame, da· zu senden ist ? */
        if (B2Tx_FrameInfo == NULL)
        {
            /* Jedes Frame ist in der Tx-Liste gesplittet */
            return;
        }
        /* Selektiere die IframeVerwaltungsstruktur zum Handle der auf die */
        /* erste freie VerwaltungsStruktur zeigt */
        B2MTx_SelectIframe(B2VrTx_FirstFreeHandle);
        /* Lege N(S) in die Struktur ab */
        B2VTx_IframeNsNumber = B2VrTx_NsSendNumber;
#       if defined(B2V42LAPM)
        /* Nicht gesendete Frames dÅrfen nicht mit SREJ angefordert werden. */
        B2VTx_SRejPossible = B2CTx_SRejNotPossible;
#       endif /* defined(B2V42LAPM) */
        /* N(S)++ unter BerÅcksichtigung des Ringes */
        B2MCo_IncSeqNo(B2VrTx_NsSendNumber);
        /* Merke in der Tx-Liste die Adresse der Iframe-Info-Struktur */
        B2VTx_IframePending = B2Tx_FrameInfo;
        /* Merke Frame in der Tx-PendingConfirmation-Liste */
        Liste_Append(&B2VrTx_PendingConf, B2Tx_FrameInfo);
        /* Jetzt werden die Daten manipuliert, die der Irq-Handler auslie·t */
        EnterCritical();
        /* Anzahl Frames in der Tx-Queue insgesamt. */
        B2VrTx_CountQueuedFrames++;
        /* Selektiere nÑchstes Tx-Liste-Feld als frei */
        B2VrTx_FirstFreeHandle = B2MTx_Handle(B2VrTx_FirstFreeHandle + 1);
        /* Wieder ein Frame eingequeut */
        LeaveCritical();
    }
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void B2Tx_AppendToSendQueueAndSendWindowSize(void)
{
    /* Soviel Frames wie mîglich in die B2Queue legen */
    B2Tx_FillSendQueueFromEnqueueList();
    /* Sende ein Iframes */
    B2Tx_SendNextIFrame();
}
/*-------------------------------------------------------------------------*\
 * Aufruf im State <B2C_State7_Data>, <B2C_State8_TimerRecovery> oder
 * <B2C_State5_AwaitingEstablishUa> (also Reestablish).
\*-------------------------------------------------------------------------*/
void B2Tx_DataReq(void)
{
    B2TTx_PendingFrames      *B2Tx_FrameInfo;
#   if defined(COMPRESSION)
    E1_TXDATA                IrqTxInfo;
#   endif /* defined(COMPRESSION) */

    assert(! B2Vr_ResetReqWait);
    switch (B2Vc_State)
    {
        case B2C_State5_AwaitingEstablishUa :
        case B2C_State7_Data :
        case B2C_State8_TimerRecovery :
            break;
        default :
            B2Qu_ToLayerDl(DL_INVAL_DATA_CONF, B2Vc_Handle, B2Vc_Param2);
            return;
    }
    /* Gib freie Struktur */
    B2Tx_FrameInfo = B2Re_MallocOrConfListe(&B2VrTx_AllocList);
    if (B2Tx_FrameInfo == NULL)
    {
        /* Kein Speicher mehr frei. */
        B2Qu_ToLayerDl(DL_INVAL_DATA_CONF, B2Vc_Handle, B2Vc_Param2);
        return;
    }
    B2Vr_DataExchanged = TRUE;
    /* Merken des Handles fÅr die Confirmation */
    B2VTx_UpLayerHandle = B2Vc_Handle;
    B2VTx_UpLayerParam2 = B2Vc_Param2;
#   if defined(COMPRESSION)
    if ( (B2Vc_Service == B2C_ServiceX75WithV42Bis)
#        if defined(B2V42LAPM)
         || (B2Vc_Service == B2C_ServiceX75WithV42BisLapM)
#        endif /* defined(B2V42LAPM) */
       )
    {
        /* Hole Datenraum der Ebene 3 und BDATA. Wichtig: IRQ */
        /* dÅrfen nicht auftreten. */
        EnterCritical();
        B3_TxIrqHandler(B2Vc_ChanId, B2Vc_Handle, &IrqTxInfo[1]);
        LeaveCritical();
        /* Komprimiere die beiden Speicherbereiche. */
        B2VTx_V42BisHandle = B2_V42bisTxCompression
                             (B2Vc_ChanId, &IrqTxInfo[1]);
        if (B2VTx_V42BisHandle == UNDEF_B3DATA)
        {
            /* Wieder in die lokale Freispeicherverwaltung zurÅckgeben */
            Liste_Append(&B2VrTx_AllocList, B2Tx_FrameInfo);
            /* Kein Speicher mehr frei. */
            B2Qu_ToLayerDl(DL_INVAL_DATA_CONF, B2Vc_Handle, B2Vc_Param2);
            /* Fataler Fehler, deswegen neu aufsetzen oder abbauen. */
            B2Re_ReestablishEinleiten(FALSE);
            return;
        }
    }
#   endif /* defined(COMPRESSION) */
    /* Merke Frame in der Tx-PendingFrame-Liste */
    Liste_Append(&B2VrTx_PendingFrames, B2Tx_FrameInfo);
    /* Nur im State <B2C_State7_Data> oder <B2C_State8_TimerRecovery> senden. */
    switch (B2Vc_State)
    {
        case B2C_State7_Data :
        case B2C_State8_TimerRecovery :
            /* Interne Buffer auffÅllen und WindowSize ausnÅtzen */
            B2Tx_AppendToSendQueueAndSendWindowSize();
            return;
        default :
            return;
    }
}
/*-------------------------------------------------------------------------*\
 * Ein einzelnen Frame soll nochmal gesendet werden
\*-------------------------------------------------------------------------*/
#if defined(B2V42LAPM)
void B2Tx_RejectOne(void)
{
    BYTE                      Handle;
    BYTE                      Counter;
    B2TTx_IframeBuffer        *B2Tx_IFrame;
    B2TTx_SRejectIframesQueue *SRejInfo;

    /* Handle auf den ersten Handle setzen, der auch N(R) wartet */
    Handle = B2VrTx_FirstWaitAckHandle;
    /* FÅr jedes auf Ack wartenden Frame */
    for (Counter = 0; Counter < B2VrTx_CountWaitAck; Counter++)
    {
        /* Selektiere die IframeVerwaltungsstruktur zum Handle */
        B2MTx_SelectIframe(Handle);
        /* Iframe-Ns gleich der angeforderten Struktur ? */
        if (B2VTx_IframeNsNumber == B2VSc_NrNumber)
        {
            /* Tx darf jetzt nicht kommen */
            EnterCritical();
            /* Ist noch kein SREJ fÅr dieses Frame gekommen ? */
            if (B2VTx_SRejPossible == B2CTx_SRejPossible)
            {
                /* Merke den Handle als nÑchstes zu sendenden IFrame */
                SRejInfo = MEM_SubAlloc
                           (NULL, sizeof(B2TTx_SRejectIframesQueue));
                assert(SRejInfo != NULL);
                if (SRejInfo != NULL)
                {
                    SRejInfo->Handle = Handle;
                    Liste_Append(&B2VrTx_SRejectedIframeQueue, SRejInfo);
                    /* Veranlasse Ebene1 zu senden */
                    B2Vc_DataReqToLayer1++;
                }
            }
            /* Jetzt kann wieder gesendet werden */
            LeaveCritical();
            return;
        }
        /* NÑchsten Handle */
        Handle = B2MTx_Handle(Handle + 1);
    }
    /* öbertragung neu synchronisieren (mit SABM) */
    B2Re_ReestablishEinleiten(FALSE);
}
#endif /* defined(B2V42LAPM) */
/*-------------------------------------------------------------------------*\
 * Sende jedes Frame nochmal
\*-------------------------------------------------------------------------*/
void B2Tx_RejectAll(void)
{
    /* Die folgenden Zuweisungen dÅrfen nicht getrennt werden. */
    EnterCritical();
    /* Handle des letzten an E1 Åbergebenen Frames auf das erste zu */
    /* bestÑtigende Frame setzen */
    B2VrTx_LastE1Handle = B2MTx_Handle(B2VrTx_FirstWaitAckHandle - 1);
    /* Anzahl an E1 gesendeter Frames (<= B2Tx_CountQueuedFrames) */
    B2VrTx_CountWaitAck = 0;
#   if defined(B2V42LAPM)
    B2Re_DestroySRejListe((void *) &B2VrTx_SRejectedIframeQueue);
#   endif /* defined(B2V42LAPM) */
    /* Jetzt kann Irq wieder kommen. */
    LeaveCritical();
    /* Sende ein Iframes */
    B2Tx_SendNextIFrame();
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
BYTE B2Tx_GetNextSendingNs_Vs(void)
{
    USHORT                   Handle;
    B2TTx_IframeBuffer       *B2Tx_IFrame;

    Handle = B2MTx_Handle(B2VrTx_LastE1Handle + 1);
    /* Ist noch etwas eingequeut und noch nicht gesendet */
    if (Handle != B2VrTx_FirstFreeHandle)
    {
        /* Dieses Frame wird als nÑchstes von Irq-Handler gesendet */
        B2MTx_SelectIframe(Handle);
        return B2VTx_IframeNsNumber;
    }
    else
    {
        /* Alles auf der Leitung oder kein Frame eingequeut. */
        return B2VrTx_NsSendNumber;
    }
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
BOOL B2Tx_IsValidNr(void)
{
    BYTE                     LastValidNr;

    if (B2VrTx_CountWaitAck == 0)
    {
        return B2VrTx_LastRemoteNr_Va == B2VSc_NrNumber;
    }
    LastValidNr = B2Tx_GetNextSendingNs_Vs();
    if (B2VrTx_LastRemoteNr_Va <= LastValidNr)
    {
        return B2MCo_InRange( B2VrTx_LastRemoteNr_Va, B2VSc_NrNumber,
                              LastValidNr
                            );
    }
    return B2MCo_OutOfRange( LastValidNr + 1, B2VSc_NrNumber,
                             B2VrTx_LastRemoteNr_Va - 1
                           );
}
/*-------------------------------------------------------------------------*\
 * Unter BerÅcksichtung der Lage der beiden Grenzwert wird ermittelt, ob
 * die N(S) bestÑtigt wird.
 * Die N(S) kommt aus dem aktuell selektieren Iframe. Die N(R) aus dem
 * gescannten Header.
 * Bsp: Wir haben 8 N(S). Dann kînnen folgende Situationen vorliegen:
 *      01 [2345] 67   FirstNs = 2 kleiner LastNs = 5
 *      - hier werden Frames bestÑtigt, deren N(S) in [2345] liegen
 *      01] 2345 [67   FirstNs = 6 grî·er LastNs = 1
 *      - hier werden Frames bestÑtigt, deren N(S) in [01] oder [67]
 *      liegen bzw. wo N(S) NICHT in [2345] liegt.
\*-------------------------------------------------------------------------*/
static BOOL B2Tx_NsAcknowledgeByNr
       (USHORT               IframeNs)
{
    USHORT                   LastNs;
    USHORT                   FirstNs;

    FirstNs = B2MCo_SeqNo(B2VrTx_LastRemoteNr_Va - 1);
    /* Letzte Acknowledge, die durch N(R) bestÑtigt wird ist der VorgÑnger */
    /* von N(R) */
    LastNs = B2MCo_SeqNo(B2VSc_NrNumber - 1);
    /* Liegt die untere Grenze vor der Oberen Grenze? */
    if (FirstNs <= LastNs)
    {
        /* Alle Packet bestÑtigen, fÅr die gilt: */
        /* IframeNs Ó [FirstNs, LastNs] */
        return B2MCo_InRange(FirstNs, IframeNs, LastNs);
    }
    /* Mu· RingOverflow beachten. */
    /* IframeNs darf NICHT Ó [LastNs + 1, FirstNs - 1] sein */
    return B2MCo_OutOfRange(B2VSc_NrNumber, IframeNs, FirstNs - 1);
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void B2Tx_CheckResetCondition(void)
{
    B2TTx_PendingFrames      *B2Tx_FrameInfo;

    /* Mu· DL_RESET_IND immer noch verzîgert werden ? */
    EnterCritical();
    B2Vr_ResetReqWait = LI_IsNotEmpty(B2VrTx_PendingConf);
    LeaveCritical();
    /* Keine Tx-Frames offen ? */
    if (! B2Vr_ResetReqWait)
    {
        for (;;)
        {
           /* Selektiere das erste Frame */
            B2Tx_FrameInfo = (B2TTx_PendingFrames *)
                             Liste_RemoveFirst(&B2VrTx_PendingResetFrames);
            if (B2Tx_FrameInfo == NULL)
            {
                assert(! LI_IsNotEmpty(B2VrTx_PendingFrames));
                /* Reset erfolgreich durchgefÅhrt. */
                B2Qu_ToLayerDl(DL_RESET_IND, B2Vc_Ncci, 1);
                return;
            }
            /* DATA_CONF, damit ApplTxWindowsize nicht ÅberlÑuft. */
            B2Qu_ToLayerDl
            (DL_DATA_CONF, B2VTx_UpLayerHandle, B2VTx_UpLayerParam2);
            /* Brauchen wir spÑter bestimmt nochmal */
            Liste_Append(&B2VrTx_AllocList, B2Tx_FrameInfo);
        }
    }
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void B2Tx_StartResetCondition(void)
{
    assert(B2VrTx_PendingResetFrames == NULL);
    /* IrqHandler soll kein neues Frame mehr anfangen kînnen. */
    EnterCritical();
    B2VrTx_PendingResetFrames = B2VrTx_PendingFrames;
    B2VrTx_PendingFrames = NULL;
    LeaveCritical();
    B2Tx_CheckResetCondition();
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void B2Tx_AckAllFrames(void)
{
    B2TTx_PendingFrames      *B2Tx_FrameInfo;
    B2TTx_IframeBuffer       *B2Tx_IFrame;

    /* Ist noch ein an E1 Åbergebenes Frame vorhanden ? */
    while (B2VrTx_CountWaitAck != 0)
    {
        /* Selektiere die Verwaltungsstruktur des ersten auf N(R) wartenden */
        /* Iframes in der Liste */
        B2MTx_SelectIframe(B2VrTx_FirstWaitAckHandle);
        /* Kann die N(S) des Frames durch die N(R) nicht bestÑtigt */
        /* werden ? */
        if (! B2Tx_NsAcknowledgeByNr(B2VTx_IframeNsNumber))
        {
            /* Dann BestÑtigungen beenden und eventuell freigewordenen */
            /* Frames fÅllen. */
            return;
        }
        B2Tx_FrameInfo = B2VTx_IframePending;
#       if defined(COMPRESSION)
        if ( (B2Vc_Service == B2C_ServiceX75WithV42Bis)
#            if defined(B2V42LAPM)
             || (B2Vc_Service == B2C_ServiceX75WithV42BisLapM)
#            endif /* defined(B2V42LAPM) */
           )
        {
            assert(B2VTx_V42BisHandle != UNDEF_B3DATA);
            B2_V42bisTxFree(B2Vc_ChanId, B2VTx_V42BisHandle);
            B2VTx_V42BisHandle = UNDEF_B3DATA;
        }
#       endif /* defined(COMPRESSION) */
        /* Dann braucht der B3-Handler die Information */
        B2Qu_ToLayerDl
        (DL_DATA_CONF, B2VTx_UpLayerHandle, B2VTx_UpLayerParam2);
        /* Entferne die PendingInfo aus der Confirmationliste */
        Liste_Remove(&B2VrTx_PendingConf, B2VTx_IframePending);
        /* Brauchen wir spÑter bestimmt nochmal */
        Liste_Append(&B2VrTx_AllocList, B2VTx_IframePending);
        /* B2Tx_CountWaitAck ist zu schÅtzen */
        EnterCritical();
        /* Anzahl an E1 gesendeter Frames (<= B2VTx_CountQueuedFrames) */
        B2VrTx_CountWaitAck--;
        /* Jetzt kann Irq wieder kommen. */
        LeaveCritical();
        /* Timer neu setzen ? Nur im normalen Datentransfer. Timerrecovery */
        /* durch globalen P/F-Bithandling */
        if (B2Vc_State == B2C_State7_Data)
        {
            /* Ist jedes gesendete Frame bestÑtigt? */
            if (B2VrTx_CountWaitAck == 0)
            {
                /* Keine unbestÑtigten Frames vorhanden. -> Timer stoppen */
                B2Ti_StartTimerT203();
            }
            else
            {
                /* neues Aufsetzen von IFrameT200. */
                B2Ti_SetTimer(B2CTx_SpecialHandleIFrameT200);
            }
        }
        /* Anzahl Frames in der Tx-Queue insgesamt. */
        B2VrTx_CountQueuedFrames--;
        /* Selektiere nÑchsten Handle der auf Acknowledge wartet. */
        B2VrTx_FirstWaitAckHandle = B2MTx_Handle
                                    (B2VrTx_FirstWaitAckHandle + 1);
        /* N(R) incrementieren */
        B2MCo_IncSeqNo(B2VrTx_LastRemoteNr_Va);
    }
    if (B2Vr_ResetReqWait)
    {
        B2Tx_CheckResetCondition();
    }
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void B2Tx_AcknowledgeFrames(void)
{
    /* BestÑtige was immer mîglich ist */
    B2Tx_AckAllFrames();
    /* Interne Buffer auffÅllen und WindowSize ausnÅtzen */
    B2Tx_AppendToSendQueueAndSendWindowSize();
}
