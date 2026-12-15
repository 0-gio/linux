/*---------------------------------------------------------------------------*\

 * $Id: b2_rxsfr.c 1.27 2004/08/20 09:53:31Z MPlein Exp $

 * $Log: b2_rxsfr.c $
 * Revision 1.27  2004/08/20 09:53:31Z  MPlein
 * -MP: Kosmetik
 * Revision 1.26  2004/08/20 09:03:11Z  NPansch
 * - NP: 64-Bit: Warnings beseitigt
 * Revision 1.25  2001/09/04 08:03:46Z  mplein
 * -MP/ST: Compilerwarning eleminiert
 * Revision 1.24  2001/07/18 09:40:50Z  mplein
 * -MP: V42LapM ist neu
 * Revision 1.23  2000/12/21 09:45:28Z  HJOrtmann
 * - MP: da gab's doch noch 'nen X.75 Fehler(LAPB/LAPD):
 *      RNR mit anschlieﬂendem schnellen RR lˆschte IFrameTimer
 * Revision 1.22  2000/07/10 14:22:30Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.21  1999/09/06 13:10:38Z  HJOrtmann
 * - HJO/MP: Parameter E3->E2->E3 (f¸r NCCI/sp‰ter PLCI),
 *            DATA_ Messages mit Connection Identifier
 * Revision 1.20  1999/06/11 09:20:59  MPommerenke
 * - Sven/MaPom: ƒnderung f¸r Fritz!X  / no bchan
 * Revision 1.19  1998/11/25 10:55:09  HJOrtmann
 * - HJO/MP: Empfang von IFrames mit L‰nge 0 --> best‰tigen
 * Revision 1.18  1998/08/14 14:53:58  HJOrtmann
 * - HJO: DKanalRnR ‹berwachung raus, daf¸r bei ev. DDATA
 *        Resourceproblemen Abbau innerhalb D3
 * Revision 1.17  1998/03/02 17:15:15  HJOrtmann
 * - MP: neue T.90 Behandlung
 * Revision 1.16  1998/01/16 15:23:52  HJOrtmann
 * - MP: neue E2 (Statusmaschinen), neue Ressourcefreigabe (kein READY_IND mehr)
 * Revision 1.15  1997/10/02 13:27:26  hjortmann
 * - HJO/MP: leeres B3 Frame nicht sofort best‰tigen
 * Revision 1.14  1997/09/30 13:00:01  hjortmann
 * - HJO/MP: F-bit bei RNR --> implizit REJ Behandlung !
 * Revision 1.13  1997/09/25 13:19:36  hjortmann
 * - HJO/MP: V.42bis Unterst¸tzung f¸r X.25; Fehler in V42bisInterface
 * Revision 1.12  1997/04/02 10:59:21  HJORTMANN
 * - HJO: V.42bis neu (Open sofort, Aushandlung)
 * Revision 1.11  1997/01/30 14:59:46  HJORTMANN
 * - HJO: énderung wg. unterschiedlicher Memorymodelle (first try)
 * Revision 1.10  1996/07/24 18:36:58  DFRIEDEL
 * - Diego/MP: Integration MULTI_D2, D2/D3ChanEnqueue, Timer, Konfiguration
 * Revision 1.9  1996/07/24 13:15:21  HJORTMANN
 * - HJO/MP: Zugriffsfehler behoben (seit K1197 énderungen), also zum
 *           GlÅck noch nicht freigegeben...
 * Revision 1.8  1996/07/18 16:39:52  HJORTMANN
 * - MP: V.120 asynchron und bit transparent mode
 *       dabei erste 32-bit Queue eingefÅhrt
 * Revision 1.6  1996/06/21 15:57:58  HJORTMANN
 * - HJO: V.42bis neue Schnittstelle
 * Revision 1.5  1996/06/20 14:04:53  HJORTMANN
 * - HJO/MP: V.42bis Mechanismen erfolgreich integriert
 * Revision 1.4  1996/06/17 17:39:09  HJORTMANN
 * - HJO/MP: D2 Abnahme gemÑ· CTS2
 *           V.42 bis Vorarbeiten
 * Revision 1.3  1996/05/21 18:59:11  HJORTMANN
 * - HJO: UnterstÅtzung von Reason(B3) nach CAPI 2.0
 * Revision 1.2  1996/05/15 11:34:05  HJORTMANN
 * - HJO/MP: lost UA --> kein Reestablish, wenn noch keine Daten ausgetauscht
 *           wurden
 * Revision 1.1  1996/03/08 16:21:24  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#include "basetype.h"
#include "b2_queue.h"
#include "b2_send.h"
#include "b2_timer.h"
#include "b2_reset.h"
#include "messages.h"
#include "critical.h"
#include "b3_irq.h"
#include "debug.h"
#include "mem_sub.h"
/*-------------------------------------------------------------------------*\
 * Reject senden; bzw. veranlassen wenn aktuelles Nr noch nicht bekannt ist,
 * weil B3 noch nicht alles bestÑtigt hat.
\*-------------------------------------------------------------------------*/
static void B2Rx_SendReject
       (B2T_Header           PfBit)
{
    /* Sind alle Frames von B3 bestÑtigt ? Wenn nein, dan Rnr senden */
    if (B2VrRx_NrNextValidIframe_Vr == B2VrRx_SendNrAckByB3)
    {
        /* Sende Rej mit aktueller N(R) */
        B2MSd_Rej(PfBit);
    }
    else
    {
        /* Signalisiere, da· mit der BestÑtigung des letzten Frames durch */
        /* B3 ein Reject gesendet werden soll. */
        B2VrRx_ToDoAfterB3Ack = B2CRx_RejAfterLastB3Ack;
        /* Sende ab jetzt nur noch Rnr's bis zum Rej. Braucht */
        /* B2CRx_ToDoAfterB3Ack <> B2CRx_IncSendNr */
        B2MSd_Rnr(PfBit);
    }
}
/*-------------------------------------------------------------------------*\
 * Confirmation auf ein Data_Req von der B3 empfangen
\*-------------------------------------------------------------------------*/
void B2Rx_ReadyReq(void)
{
    B2DATA                   Handle;
    BOOL                     Found;
    B2TRx_X75Buffer          *B2Rx_CurrentBuffer;
    BOOL                     RejectPending;

    switch (B2Vc_State)
    {
        case B2C_State7_Data :
        case B2C_State8_TimerRecovery :
            break;
        default :
            return;
    }
    B2MRx_SelectCurrBuffer(B2Vc_Handle);
    if (B2VcRx_CurrBufferFrameState != B2CRx_WaitForConf)
    {
        return;
    }
    /* Markieres Frame als bestÑtigt */
    B2VcRx_CurrBufferFrameState = B2CRx_Confirmened;
    do {
            Found = FALSE;
            /* Durchsuche alle von B3 bestÑtigten Frames nach der aktuellen */
            /* Sende-Nr. */
            for (Handle = 0; Handle < B2CRx_X75MaxFrames; Handle++)
            {
                B2MRx_SelectCurrBuffer(Handle);
                /* Wartet das Frame auf BestÑtigung von B3 und ist hier */
                /* der Handle von B3 enthalten ? */
                if ( (B2VcRx_CurrBufferFrameState == B2CRx_Confirmened)
                     && (B2VcRx_CurrBufferNsNumber == B2VrRx_SendNrAckByB3)
                   )
                {
                    Found = TRUE;
                    /* N(R) incrementieren */
                    B2MCo_IncSeqNo(B2VrRx_SendNrAckByB3);
                    /* RR nur dann, wenn kein REJ oder Final-Bit gesendet */
                    /* werden soll */
                    if (B2VrRx_ToDoAfterB3Ack == B2CRx_IncSendNr)
                    {
                        /* Sende Rr mit aktueller N(R) */
                        B2MSd_Rr(B2BSc_FBitZero);
                    }
                    /* Gib Rx-Buffer endlich frei */
                    B2Rx_FreeBufferToIrqAccess(Handle);
                }
            }
       } while (Found);
    /* Wenn kein REJ oder SFrame mit F-Bit=1 gesendet werden soll, dann */
    /* fertig. */
    if ( (B2VrRx_ToDoAfterB3Ack == B2CRx_IncSendNr)
         /* Wenn doch, dann mu· alles bestÑtigt sein. */
         || (B2VrRx_NrNextValidIframe_Vr != B2VrRx_SendNrAckByB3)
       )
    {
        return;
    }
    /* Entweder soll Sframe mit F-Bit=1 gesendet werden oder REJ. */
    RejectPending = B2VrRx_ToDoAfterB3Ack == B2CRx_RejAfterLastB3Ack;
    /* Kein Rej oder SFrame mit F-Bit=1 mehr nîtig */
    B2VrRx_ToDoAfterB3Ack = B2CRx_IncSendNr;
    /* Soll REJ gesendet werden ?  */
    if (RejectPending)
    {
        /* Sende Rej mit aktueller N(R) (P-Bit schon mit RNR behandelt) */
        B2MSd_Rej(B2BSc_PBitZero);
    }
    else
    {
        /* Sende Rr mit aktueller N(R). Im DKANAL wurde noch kein F-Bit */
        /* gesendet (die Antwort also verzîgert). Im Non-DKanal ist */
        /* F-Bit mit RNR gesendet. */
        B2MSd_Rr((ChM_IsDChan(B2Vc_ChanId)) ? B2BSc_FBitSet : B2BSc_FBitZero);
    }
}
/*-------------------------------------------------------------------------*\
 * Jedes empfangene Frame wird weggeworfen.
\*-------------------------------------------------------------------------*/
#if defined(B2V42LAPM)
static void B2Rx_RejectAllHandleStopAllRejects(void)
{
    BYTE                     Handle;
    B2TRx_X75Buffer          *B2Rx_CurrentBuffer;

    EnterCritical();
    /* Wartet SRej oder Rej auf senden? Stornieren falls mîglich. */
    switch (B2VrTx_SframeToSend & B2BSc_CommandPart)
    {
        case B2BSc_SRej :
        case B2BSc_Rej :
            B2VrTx_SframeToSend = B2BSc_Undef;
            break;
        default :
            break;
    }
    B2Re_DestroySRejListe((void *) &B2Vc_TxSRejQueue);
    /* So tun, als wenn kein SRej- oder Rej geschickt wurde. Sollte ein */
    /* SREJ/REj an Peer unterwegs sein, wird es vom Peer ignoriert; */
    /* Peer wartet auf Final */
    B2VrRx_LastRejectedNr = B2CRx_NoRejSend;
    LeaveCritical();
    for (Handle = 0; Handle < B2CRx_X75MaxFrames; Handle++)
    {
        B2MRx_SelectCurrBuffer(Handle);
        /* Ist Handle im B2-Zugriff (aber noch nicht an Layer 3) */
        if (B2VcRx_CurrBufferFrameState == B2CRx_AccessB2)
        {
            assert(B2Vc_FreeFrame);
            /* Gib Rx-Buffer in allen Ebenen wieder frei */
            B2Re_InvalDataToB3OrV42Bis(Handle);
            B2Rx_FreeBufferToIrqAccess(Handle);
        }
    }
    memset(&B2VrRx_NsReceived, 0, sizeof(B2VrRx_NsReceived));
}
#endif /* defined(B2V42LAPM) */
/*-------------------------------------------------------------------------*\
 * Ist das nÑchste erwartete Frame in der Liste ?
 * RÅckgabewert
 * B2CRx_GapFound     : Liste nicht leer, aber Gap gefunden
 * B2CRx_EmptyListe   : Liste ist leer
 * Handle             : Handle des nÑchsten erwarteten Frames
\*-------------------------------------------------------------------------*/
#if defined(B2V42LAPM)
static BYTE B2Rx_FindNextHandleInOrder(void)
{
    BYTE                     Handle;
    BOOL                     FoundIframe;
    B2TRx_X75Buffer          *B2Rx_CurrentBuffer;

    /* Signalisiere, das kein IFrame gefunden. */
    FoundIframe = FALSE;
    for (Handle = 0; Handle < B2CRx_X75MaxFrames; Handle++)
    {
        B2MRx_SelectCurrBuffer(Handle);
        if (B2VcRx_CurrBufferFrameState == B2CRx_AccessB2)
        {
            /* Signalisiere, das IFrame gefunden. */
            FoundIframe = TRUE;
            /* Ist die aktuelle Sende-N(R) == der gespeicherten N(S) ? */
            if (B2VcRx_CurrBufferNsNumber == B2VrRx_NrNextValidIframe_Vr)
            {
                /* Frame gefunden */
                return Handle;
            }
        }
    }
    /* Gab es ein IFrame ? -> Wenn ja, dann Gap gefunden */
    if (FoundIframe)
    {
        /* Signalisiere Gap */
        return B2CRx_GapFound;
    }
    /* Signalisiere Liste enthÑlt kein Frame mehr */
    return B2CRx_EmptyListe;
}
#endif /* defined(B2V42LAPM) */
/*-------------------------------------------------------------------------*\
 * Test ob ein Frame mit CommandBit=1 und PollBit=1 empfangen wurde,
 * Antwort generieren
\*-------------------------------------------------------------------------*/
static void B2Rx_HandleCommandPollBit(void)
{
    /* Ist das Pollbit in einem Command-Frame gesetzt ? Dann soll von */
    /* Remote aus ein TimerRecovering erfolgen. */
    if (! B2VSc_IsPBitSet)
    {
        return;
    }
#   if defined(B2V42LAPM)
    switch (B2Vc_Service)
    {
        case B2C_ServiceX75WithV42LapM :
#       if defined(COMPRESSION)
        case B2C_ServiceX75WithV42BisLapM :
#       endif /* defined(COMPRESSION) */
            /* Alle empfangenen Frames wegwerfen. xRej-Pending lîschen */
            B2Rx_RejectAllHandleStopAllRejects();
            /* Liste ist leer. Schicke Rr-Response mit gesetztem Finalbit */
            /* Danach ÅbertrÑgt Remote alles was fehlt erneut. */
            break;
        default :
            break;
    }
#   endif /* defined(B2V42LAPM) */
    /* Pollbit empfangen. Mu· F-Bit senden. Aber erst, wenn B3 */
    /* alles bestÑtigt hat. (Welche N(R) soll sonst gesendet */
    /* werden). Ausserdem darf zur Zeit keine REJ-Behandlung */
    /* oder F-Bit-Behandlung ausstehen. */
    if ( (B2VrRx_NrNextValidIframe_Vr != B2VrRx_SendNrAckByB3)
         && (B2VrRx_ToDoAfterB3Ack == B2CRx_IncSendNr)
       )
    {
        /* Anweisung, da· F-Bit-Frame nach letzter BestÑtigung */
        /* zu senden ist. Aus RR's werden jetzt RNR's */
        B2VrRx_ToDoAfterB3Ack = B2CRx_SendFinalAfterLastB3Ack;
    }
    /* Sende Finalbit */
    B2MSd_Rr(B2BSc_FBitSet);
}
/*-------------------------------------------------------------------------*\
 * Freigabe des V42Bis-Handle. Danach Disc senden und in Zustand
 * <B2C_StateAwaitingRelease> gehen. Timer starten.
\*-------------------------------------------------------------------------*/
#if defined(COMPRESSION)
static void B2Rx_FreeV42BisBufferAndDisconnecting(void)
{
    /* Ebene 3, Capi und evtl. V42Bis informieren */
    B2Re_InvalDataToB3OrV42Bis(B2Vc_Handle);
    B2Re_ResetMachineFreeListen();
    B2Sd_DiscStartTimerSwitchState();
}
#endif /* defined(COMPRESSION) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined(V120)
USHORT B2Rx_V120GetBDataFlags
       ( ChT_Channel         ChanId,
         int                 Handle
       )
{
    B2TRx_X75Buffer          *B2Rx_CurrentBuffer;

    B2Co_SelectChanInfo(ChanId);
    switch (B2Vc_Service)
    {
        case B2C_ServiceX75WithV120Asynchron :
        case B2C_ServiceX75WithV120Transparent :
            /* Selektiere Buffer. Struktur ist immer da und Flags werden */
            /* erst nach neuer DlDataInd gelîscht. */
            B2MRx_SelectCurrBuffer(Handle);
            return B2VcRx_V120Flags;
    }
    /* Nicht V120 -> Es gibt keine Flags.  */
    return 0;
}
#endif /* definded(V120) */
/*-------------------------------------------------------------------------*\
 * Ist das neue Frame gÅltig (WindowSize) und noch nicht empfangen.
\*-------------------------------------------------------------------------*/
#if defined(B2V42LAPM)
static BOOL B2Rx_FrameIsValidInWindowSize(void)
{
    BYTE                     LastNs;

    /* Letzte erlaubte SequenzNummer berechnen. */
    /* First-N(s) + Rx-WindowSize ist die Nummer des ersten nicht mehr */
    /* in der WindowSize liegenden Frames -> noch um eins decrementieren. */
    LastNs = B2MCo_SeqNo(B2VrRx_NrNextValidIframe_Vr + B2Vc_RxWindowSize - 1);
    /* Diese Funktion soll unter Beachtung des Bufferoverflows beantworten, */
    /* ob First-N(s) <= B2VSc_NsNumber <= Last-N(s). */
    /*  */
    if (B2VrRx_NrNextValidIframe_Vr <= LastNs)
    {
        /* TEST: B2VSc_NsNumber Ó [First-N(s)), Last-N(s)] */
        return B2MCo_InRange
               (B2VrRx_NrNextValidIframe_Vr, B2VSc_NsNumber, LastNs);
    }
    /* TEST: B2VSc_NsNumber Ó [(LastN(s) + 1)..(First-N(s) - 1)] */
    return B2MCo_OutOfRange
           (LastNs + 1, B2VSc_NsNumber, B2VrRx_NrNextValidIframe_Vr - 1);
}
#endif /* defined(B2V42LAPM) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void B2Rx_FrameAnLayer3Senden
            (BYTE            Handle)
{
#   if defined(COMPRESSION)
    BYTE                     *Buffer;
    E1_RX_INFO               IrqRxInfo;
    int                      BufferLaenge;
#   endif /* defined(COMPRESSION) */
    B2TRx_X75Buffer          *B2Rx_CurrentBuffer;

    B2MRx_SelectCurrBuffer(Handle);
    /* Folgendes Assert mu· gelten, da vorher abgefragt. */
    assert(B2VcRx_CurrBufferNsNumber == B2VrRx_NrNextValidIframe_Vr);
#   if defined(COMPRESSION)
    if ( (B2Vc_Service == B2C_ServiceX75WithV42Bis)
#        if defined(B2V42LAPM)
         || (B2Vc_Service == B2C_ServiceX75WithV42BisLapM)
#        endif /* defined(B2V42LAPM) */
       )
    {
        BufferLaenge = B2_V42bisRxDecompress
                       (B2Vc_ChanId, B2VcRx_CurrBufferV42BisHandle, &Buffer);
        if (BufferLaenge < 0)
        {
            B2Rx_FreeV42BisBufferAndDisconnecting();
            return;
        }
        if (BufferLaenge == 0)
        {
            B2VcRx_CurrBufferB3Handle = UNDEF_B3DATA;
        }
        else
        {
            EnterCritical();
            B2VcRx_CurrBufferB3Handle = B3_RxIrqHandler
                                        ( B2Vc_ChanId, Buffer, BufferLaenge,
                                          &B2VcRx_CurrBufferCapiHandle,
                                          &B2VcRx_CurrBufferHeaderAreStored,
                                          &IrqRxInfo, (NCCI) B2Vc_Ncci
                                        );
            B2VcRx_CurrBufferCapiHandle = UNDEF_BDATA;
            LeaveCritical();
            if (! B2VcRx_CurrBufferHeaderAreStored)
            {
                B2Rx_FreeV42BisBufferAndDisconnecting();
                return;
            }
        }
        B2_V42bisRxFree(B2Vc_ChanId, B2VcRx_CurrBufferV42BisHandle);
        B2VcRx_CurrBufferV42BisHandle = UNDEF_B3DATA;
    }
#   endif /* defined(COMPRESSION) */
    /* N(R) fÅr Receive-Frames incrementieren */
    B2MCo_IncSeqNo(B2VrRx_NrNextValidIframe_Vr);
    /* War es ein Ebene3-Frame der LÑnge 0 ? Dann gibt es keinen */
    /* Handle. UnvollstÑndig gespeicherte Frames sind vom Scanner */
    /* verworfen. */
    if (B2VcRx_CurrBufferB3Handle != UNDEF_B3DATA)
    {
#       if defined(V120)
        B2VcRx_V120Flags = 0;
        if (B2Vc_Service == B2C_ServiceX75WithV120Asynchron)
        {
            if (B2VSc_V120BreakBit)
            {
                B2VcRx_V120Flags |= B2CCo_DataB3Ind_V120BreakBit;
            }
            if (B2VSc_V120C12Bits != 0)
            {
                B2VcRx_V120Flags |= B2CCo_DataB3Ind_V120ErrorBit;
            }
        }
#       endif /* definded(V120) */
        /* öbergib das Frame der B3-Handler. */
        B2Qu_ToLayerDl(DL_DATA_IND, B2VcRx_CurrBufferB3Handle, Handle);
        B2VcRx_CurrBufferB3Handle = UNDEF_B3DATA;
        B2VcRx_CurrBufferCapiHandle = UNDEF_BDATA;
        /* Zeige an, da· dieses Frame bearbeitet ist und auf */
        /* Acknowledge von B3 wartet */
        B2VcRx_CurrBufferFrameState = B2CRx_WaitForConf;
    }
    else
    {
        /* Markiere Frame als an Ebene 3 gesendet. Voraussetzung damit */
        /* B2Rx_ReadyReq() funktioniert. */
        B2VcRx_CurrBufferFrameState = B2CRx_WaitForConf;
        B2Rx_ReadyReq();
    }
}
/*-------------------------------------------------------------------------*\
 * Ein Frame ist mindestens vorhanden und schon ein Gap gefunden!!!
\*-------------------------------------------------------------------------*/
#if defined(B2V42LAPM)
static USHORT B2Rx_FindeGapStart(void)
{
    int                      NsNumber;

    if (B2VrRx_NrNextValidIframe_Vr < B2VSc_NsNumber)
    {
        /* 0 1 2 3 4 5 6 .... 40 41 42 43 44 45 46 47 ...... 125 126 127 */
        /*             Nr     Ns                                         */
        for ( NsNumber = B2MCo_SeqNo(B2VSc_NsNumber - 1);
              NsNumber > B2VrRx_NrNextValidIframe_Vr; NsNumber--
            )
        {
            if (B2VrRx_NsReceived[NsNumber])
            {
                return NsNumber + 1;
            }
        }
        return B2VrRx_NrNextValidIframe_Vr;
    }
    /* 0 1 2 3 4 5 6 .... 40 41 42 43 44 45 46 47 ...... 125 126 127 */
    /*     Ns                                                    Nr */
    /* Alles vor N(S) bis einschliesslich 0 durchsuchen */
    for (NsNumber = B2VSc_NsNumber - 1; NsNumber >= 0; NsNumber--)
    {
        if (B2VrRx_NsReceived[NsNumber])
        {
            return NsNumber + 1;
        }
    }
    /* Alles vom Listenende bis erwartetes Ns */
    for ( NsNumber = B2CCo_X75Modulo128 - 1;
          NsNumber >= B2VrRx_NrNextValidIframe_Vr; NsNumber--
        )
    {
        if (B2VrRx_NsReceived[NsNumber])
        {
            return B2MCo_SeqNo(NsNumber + 1);
        }
    }
    return B2VrRx_NrNextValidIframe_Vr;
}
#endif /* defined(B2V42LAPM) */
/*-------------------------------------------------------------------------*\
 * Alle Frames, die in Reihenfolge vorliegen, an Layer 3 Åbergeben. Bei
 * Gap, senden eines Rej bzw. eines SRej.
\*-------------------------------------------------------------------------*/
#if defined(B2V42LAPM)
static void B2Rx_ErlaubteFramesAnLayer3Senden(void)
{
    BYTE                     Handle;
    USHORT                   GapEnde;
    USHORT                   GapStart;
    BOOL                     EinHandleAbgearbeitet;
    B2TRx_X75Buffer          *B2Rx_CurrentBuffer;

    EinHandleAbgearbeitet = FALSE;
    for (;;) /* Endlosloop */
    {
        /* Suche, ob das nÑchste erwartete Frame vorhanden ist. */
        Handle = B2Rx_FindNextHandleInOrder();
        /* Wurde ein Gap gefunden. */
        if (Handle == B2CRx_GapFound)
        {
            if (B2VrRx_LastRejectedNr != B2CRx_NoRejSend)
            {
                /* Rej ist schon unterwegs!! */
                return;
            }
            /* Wurden zwei Iframes in Reihenfolge empfangen ODER*/
            /* wurde schon ein Frame in Reihenfolge empfangen, dann dieses */
            /* Loch ein altes GAP. -> Keine GapListe */
            if ( B2VrRx_NsReceived[B2MCo_SeqNo(B2VSc_NsNumber - 1)]
                 || EinHandleAbgearbeitet
               )
            {
                /* Dann keine neue GapListe. */
                return;
            }
            /* SRej fÅr [GapStart..B2VSc_NsNumber - 1] */
            GapEnde = B2MCo_SeqNo(B2VSc_NsNumber - 1);
            GapStart = B2Rx_FindeGapStart();
            for (;;)
            {
                B2Sd_SRej(GapStart);
                if (GapStart == GapEnde)
                {
                    break;
                }
                B2MCo_IncSeqNo(GapStart);
            }
            return;
        }
        /* Wurde kein Iframe gefunden. */
        if (Handle == B2CRx_EmptyListe)
        {
            /* NÑchstes Iframe nicht vorhanden (Liste leer) */
            return;
        }
        EinHandleAbgearbeitet = TRUE;
        B2MRx_SelectCurrBuffer(Handle);
        B2VrRx_NsReceived[B2VcRx_CurrBufferNsNumber] = FALSE;
        B2Rx_FrameAnLayer3Senden(Handle);
        /* Wenn B2Rx_FrameAnLayer3Senden() fehler hatte -> Liste ist leer */
    }
}
#endif /* defined(B2V42LAPM) */
/*-------------------------------------------------------------------------*\
 * Behandle reinen IFrame-Teil
 * Return TRUE -> INVAL_DATA_IND an B3 und wegwerfen
\*-------------------------------------------------------------------------*/
static BOOL B2Rx_Iframe(void)
{
    B2TRx_X75Buffer          *B2Rx_CurrentBuffer;

    assert(B2Vc_FreeFrame);
    B2MRx_SelectCurrBuffer(B2Vc_Handle);
    /* Wird demnÑchst ein Rej gesendet. Dann kann Frame auch sofort */
    /* weggeworfen werden */
    if (B2VrRx_ToDoAfterB3Ack == B2CRx_RejAfterLastB3Ack)
    {
        /* Dieses Frame wurde nach RNR (spÑter REJ) empfangen. Kann also */
        /* nur rottig sein. INVAL_DATA an Ebene 3 senden */
        return TRUE;
    }
    /* Hat eine Ebene Teile verworfen */
    if (! B2VcRx_CurrBufferHeaderAreStored)
    {
        B2Rx_SendReject(B2VSc_PfBit);
        /* INVAL_DATA an Ebene 3 senden */
        return TRUE;
    }
#   if defined(B2V42LAPM)
    if ( B2Vc_WithSRej
         && (
#             if defined(COMPRESSION)
              (B2Vc_Service == B2C_ServiceX75WithV42BisLapM)
              ||
#             endif /* defined(COMPRESSION) */
              (B2Vc_Service == B2C_ServiceX75WithV42LapM)
            )
       )
    {
        /* Ist N(S) eine gÅltige Nummer unter BerÅcksichtigung der */
        /* WindowSize  */
        if (! B2Rx_FrameIsValidInWindowSize())
        {
            /* N(S) ist nicht innerhalb der WindowSize */
            return TRUE;
        }
        /* Warten auf ein mit REJ angefordertes Iframe ? */
        if (B2MRx_IsRejOutstanding())
        {
            /* Hat Frame N(S), auf das beim Rej gewartet wurde? */
            if (B2VrRx_LastRejectedNr == B2VSc_NsNumber)
            {
                /* Jetzt darf wieder Rej gesendet werden */
                B2MRx_NoRejectOutstanding();
            }
        }
        /* Einsortieren des neuen Frame in die sortierte Liste */
        if (B2VrRx_NsReceived[B2VSc_NsNumber])
        {
            B2Re_ReestablishEinleiten(FALSE);
            /* Das Frame soll nach Bearbeitung nicht freigegeben werden */
            B2Vc_FreeFrame = FALSE;
            /* Frame wurde von Reestablish freigegeben (doppelt) */
            return FALSE;
        }
        assert(B2VcRx_CurrBufferFrameState == B2CRx_AccessIrq);
        B2VcRx_CurrBufferFrameState = B2CRx_AccessB2;
        B2VrRx_NsReceived[B2VSc_NsNumber] = TRUE;
        /* Ablage des N(S) */
        B2VcRx_CurrBufferNsNumber = B2VSc_NsNumber;
        B2Rx_ErlaubteFramesAnLayer3Senden();
    }
    else
#   endif /* defined(B2V42LAPM) */
    {
        /* Ist N(S) unerwartet. Reject wenn N(S) != V(R). */
        /* BKanal: X75_BlueBook Seite 172: 2.4.5.4 */
        /* DKanal: ETS 300 125:1991 Seite 70, 5.6.2 */
        if (B2VSc_NsNumber != B2VrRx_NrNextValidIframe_Vr)
        {
            B2Rx_SendReject(B2VSc_PfBit);
            /* INVAL_DATA an Ebene 3 senden */
            return TRUE;
        }
        /* Warten auf ein mit REJ angefordertes Iframe ? */
        if (B2MRx_IsRejOutstanding())
        {
            /* Hat Frame N(S), auf das beim Rej gewartet wurde? */
            if (B2VrRx_LastRejectedNr != B2VSc_NsNumber)
            {
                /* INVAL_DATA an Ebene 3 senden */
                return TRUE;
            }
            /* Jetzt darf wieder Rej gesendet werden */
            B2MRx_NoRejectOutstanding();
        }
        /* Ablage des N(S) */
        B2VcRx_CurrBufferNsNumber = B2VSc_NsNumber;
        B2Rx_FrameAnLayer3Senden((BYTE) B2Vc_Handle);
    }
    /* Das Frame soll nach Bearbeitung nicht freigegeben werden */
    B2Vc_FreeFrame = FALSE;
    return FALSE;
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void B2Rx_CheckResponseAndFinal(void)
{
    /* Ist das Finalbit in einem Response-Frame gesetzt ? Dann wird das */
    /* die Antwort auf eigenes TimerRecovering sein. */
    if (B2VSc_IsFBitSet)
    {
        /* Aber wurde den ein TimerRecovering eingeleitet ? */
        if (B2Vc_State == B2C_State8_TimerRecovery)
        {
            /* Kein Poll outstanding. TimerRecovering beendet */
            B2Vc_State = B2C_State7_Data;
            /* Timer stoppen */
            B2Ti_StartTimerT203();
            /* Was zu bestÑtigen war, ist bestÑtigt. TimerRecovering */
            /* hei·t hier, erneutes senden aller Daten, die noch nicht */
            /* bestÑtigt sind. */
            B2VSc_FrameCommand = B2BSc_Rej;
        }
        /* PollBit-lîschen. (wollen in den Antworten Pf-Bit haben) */
        B2VSc_PfBit = B2BSc_FBitZero;
    }
}
/*-------------------------------------------------------------------------*\
 * Behandelt CP-Bitkombination, RF-Bitkombination, Rr, Rnr, SRej, Rej.
\*-------------------------------------------------------------------------*/
static void B2Rx_HandleSframeInfo(void)
{
    BOOL                     B2Rx_RemoteWasStateRnr;

    /* Reset T203, falls dieser lÑuft */
    if (B2M_IsLifeTimerT203Running())
    {
        /* StopTimer resetet den LifeTimer T203 */
        B2Ti_StartTimerT203();
    }
    if (B2M_IsAcknowledgeTimerT200Running())
    {
        /* State=Recovery: */
        /* Kein Iframe outstanding und Poll geschickt. Warten auf Final. */
        /* State != Recovery: */
        /* Rnr empfangen, wenn nach Timeout nichts passiert -> Poll */
        if (B2Vc_State != B2C_State8_TimerRecovery)
        {
            /* StopTimer resetet den LifeTimer T203 */
            B2Ti_StartTimerT203();
        }
    }
    /* Ist Remote im State Busy ? */
    if (B2VSc_FrameCommand == B2BSc_Rnr)
    {
        B2Rx_CheckResponseAndFinal();
        /* Merke, da· Rnr empfangen */
        B2VrRx_RemoteState = B2CRx_RnrReceived;
        if (B2VSc_IsFBitSet)
        {
            /* Sende alles nochmal */
            B2Tx_RejectAll();
        }
        /* Wenn B2Rx_CheckResponseAndFinal die TimerRecovery gestoppt hat, */
        /* oder kein TimerRecovery anlag und weder Iframe noch Frmr */
        /* outstanding sind, dann nach Timeout Peer anpollen */
        if ( (B2Vc_State != B2C_State8_TimerRecovery)
             && (! B2M_IsIframeTimerRunning())
             && (! B2M_IsFrmrTimerRunning())
           )
        {
            /* Remote mu· sich irgendwann mal melden. Wenn nicht (Timeout) */
            /* dann mal nachfragen, wieweit er ist */
            B2Ti_SetTimer(B2CTx_SpecialHandleAcknowledgeT200);
        }
        return;
    }
    /* Remote jetzt garantiert nicht RNR. War Remote vorher RNR ? */
    B2Rx_RemoteWasStateRnr = B2VrRx_RemoteState == B2CRx_RnrReceived;
    /* Remote jetzt Rr */
    B2VrRx_RemoteState = B2CRx_RrReceived;
    B2Rx_CheckResponseAndFinal();
    /* Ist Gap bei Remote aufgetreten ? */
    switch (B2VSc_FrameCommand)
    {
        case B2BSc_Rej :
            /* Sende alles nochmal */
            B2Tx_RejectAll();
            return;
        case B2BSc_Rr :
            /* Wenn wir bisher Tx-RNR waren, mu· die Ebene 1 wieder zum */
            /* senden angesto·en werden. */
            if (B2Rx_RemoteWasStateRnr)
            {
                B2Tx_SendNextIFrame();
            }
            return;
#       if defined(B2V42LAPM)
        case B2BSc_SRej :
            /* Sende einzelnes Frame nochmal */
            B2Tx_RejectOne();
            return;
#       endif /* defined(B2V42LAPM) */
    }
}
/*-------------------------------------------------------------------------*\
 * Behandelt S- und I+S-Frames (Data, Rej, Rnr, Rr, SRej)
\*-------------------------------------------------------------------------*/
void B2Rx_SframeHandler(void)
{
    B2TRx_X75Buffer          *B2Rx_CurrentBuffer;
    BOOL                     IsValidNr;

    /* Aktuelles Frame selektieren */
    B2MRx_SelectCurrBuffer(B2Vc_Handle);
#   if defined(B2V42LAPM)
    if (B2VSc_FrameCommand == B2BSc_SRej)
    {
        /* Poll/FinalBit mu· gelîscht sein */
        assert(! B2VSc_IsPFBitSet);
        IsValidNr = TRUE;
    }
    else
#   endif /* defined(B2V42LAPM) */
    {
        IsValidNr = B2Tx_IsValidNr();
        if (! IsValidNr)
        {
            /* Im B-Kanal Frmr-Condition einleiten. X75Bluebook Seite 169 */
            /* 2.3.5.4 (weil 2.3.4.9). Im D(X31)Kanal Iframe abliefern */
            /* (falls kein anderer Fehler und dann Reestablish */
            /* ETS 300 125:1991 Seite 67, 5.8.2 */
    #       if ! defined(NO_BCHANNEL)
            if (ChM_IsBChan(B2Vc_ChanId))
            {
                /* Ebene 3, Capi und evtl. V42Bis informieren */
                B2Re_InvalDataToB3OrV42Bis(B2Vc_Handle);
                B2Vr_DataExchanged = TRUE;
                B2MSd_FrmrSwitchState(B2CSc_FrmrInvalidNr);
                return;
            }
    #       endif /* ! defined(NO_BCHANNEL) */
        }
        else
        {
            /* BestÑtigen, was zu bestÑtigen ist. */
            B2Tx_AcknowledgeFrames();
        }
    }
    /* Sind in dem S-Frame auch I-Frame-Informations? */
    if (B2VSc_FrameTyp == B2BSc_Iframe)
    {
        B2Vr_DataExchanged = TRUE;
        /* Wenn ein Iframe empfangen wurde, dann ist definitiv Traffic */
        /* auf der Leitung. Also wird Lifetimer resetet. ETS 300 125:1991 */
        /* Seite 71 5.6.3.2 */
        if (B2M_IsLifeTimerT203Running())
        {
            /* StopTimer resetet den LifeTimer */
            B2Ti_StartTimerT203();
        }
        /* Speicher die Iframe-Information ab */
        if (B2Rx_Iframe())
        {
            /* Ebene 3, Capi und evtl. V42Bis informieren */
            B2Re_InvalDataToB3OrV42Bis(B2Vc_Handle);
        }
    }
    /* Ist Frame komplett gespeichert (Sframe==TRUE sonst schon Scanner) */
    /* Wenn nein - schon Reject im IframeHandler, deswegen nicht nochmal */
    /* eine Antwort senden! */
    if (B2VcRx_CurrBufferHeaderAreStored)
    {
        /* Kommando mit gesetztem Pollbit behandeln. */
        B2Rx_HandleCommandPollBit();
    }
    if (! IsValidNr)
    {
        /* Reestablish nach ETS 300 125:1991 Seite 67, 5.8.2 */
        B2Re_ReestablishEinleiten(FALSE);
        return;
    }
    if (B2VSc_FrameTyp == B2BSc_Sframe)
    {
        /* Behandle die Piggyback-Informationen Rr, Rnr, Rej, CR, PF */
        B2Rx_HandleSframeInfo();
    }
}
