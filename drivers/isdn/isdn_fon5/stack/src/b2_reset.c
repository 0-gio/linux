/*---------------------------------------------------------------------------*\

 * $Id: b2_reset.c 1.22 2001/11/26 11:19:01Z NPansch Exp $

 * $Log: b2_reset.c $
 * Revision 1.22  2001/11/26 11:19:01Z  NPansch
 * -MP: ResetMachine komplett in Enter/LeaveCritical()
 * Revision 1.21  2001/07/18 09:40:49Z  mplein
 * -MP: V42LapM ist neu
 * Revision 1.20  2001/05/09 13:08:15Z  mplein
 * -MP: ‹berfl¸ssige Parameter weg bei MBuf
 * Revision 1.19  2001/05/08 15:36:42Z  mplein
 * -MP/HJO: PPPoE auf Kanal 0
 * Revision 1.18  2000/07/10 14:22:29Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.17  1999/09/06 13:10:36Z  HJOrtmann
 * - HJO/MP: Parameter E3->E2->E3 (f¸r NCCI/sp‰ter PLCI),
 *            DATA_ Messages mit Connection Identifier
 * Revision 1.16  1999/06/11 09:20:58  MPommerenke
 * - Sven/MaPom: ƒnderung f¸r Fritz!X  / no bchan
 * Revision 1.15  1999/03/30 11:21:26  HJOrtmann
 * - HJO/MP: AutoFrame jetzt auch mit V.42bis Compression
 * Revision 1.14  1998/12/09 15:43:32  HJOrtmann
 * - HJO/MP: TxPendingResetFrames bearbeiten
 * Revision 1.13  1998/01/16 15:23:35  HJOrtmann
 * - MP: neue E2 (Statusmaschinen), neue Ressourcefreigabe (kein READY_IND mehr)
 * Revision 1.12  1997/07/24 10:34:51  HJOrtmann
 * - HJO/MP: ein falsches assert weniger...
 * Revision 1.11  1997/05/07 12:25:33  HJORTMANN
 * - HJO/MP: memset gegen IRQ schÅtzen!
 * Revision 1.10  1996/10/29 18:11:01  HJORTMANN
 * - HJO/MP: D2/B2/X31 nach StateDiagramm neu
 * Revision 1.9  1996/10/28 18:09:15  HJORTMANN
 * - HJO/MP: DestroyListe beachtet auch ev. NebenlÑufigkeiten vom IRQ
 * Revision 1.8  1996/10/28 17:57:26  HJORTMANN
 * - HJO/MP: RejectOneHandle Parameter beachten
 * Revision 1.7  1996/10/24 12:24:21  HJORTMANN
 * - HJO: AKT_REQ im B-Kanal mit ParameterÅbergabe
 * Revision 1.6  1996/07/30 15:34:37  DFRIEDEL
 * - Diego: Freigeben der Sendelisten im TransparentHandler fÅr DEAKT_REQ
 *          E1B_Flush im B2_DeactivateLayer1
 * Revision 1.5  1996/07/30 12:32:40  DFRIEDEL
 * - Diego: E1B_Flush bei Abbau fÅr passive Karten aufrufen, damit die E1
 *          keine Daten der Applikation nach der DisconnectB3Ind benutzt
 * Revision 1.4  1996/07/18 16:39:50  HJORTMANN
 * - MP: V.120 asynchron und bit transparent mode
 *       dabei erste 32-bit Queue eingefÅhrt
 * Revision 1.3  1996/06/21 15:57:56  HJORTMANN
 * - HJO: V.42bis neue Schnittstelle
 * Revision 1.2  1996/06/17 17:39:07  HJORTMANN
 * - HJO/MP: D2 Abnahme gemÑ· CTS2
 *           V.42 bis Vorarbeiten
 * Revision 1.1  1996/03/08 16:21:22  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#include "basetype.h"
#include "b2_send.h"
#include "b2_timer.h"
#include "b2_queue.h"
#include "messages.h"
#include "mem_sub.h"
#include "b2_reset.h"
#include "critical.h"
#include "mbuf.h"
#include <linux/kernel.h>
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined(COMPRESSION)
void B2Re_ServiceWithoutV42bis
    (B2TRe_V42bisCloseAction Action)
{
    switch (B2Vc_Service)
    {
        case B2C_ServiceX75WithV42Bis :
            B2Vc_Service = B2C_ServiceX75;
            break;
#       if defined(B2V42LAPM)
        case B2C_ServiceX75WithV42BisLapM :
            B2Vc_Service = B2C_ServiceX75WithV42LapM;
            break;
#       endif /* defined(B2V42LAPM) */
        default :
            return;
    }
    if (Action != B2CRe_ServiceChange)
    {
        B2_V42bisClose(B2Vc_ChanId);
    }
    if (Action == B2CRe_CloseV42bisSendDisconnect)
    {
        B2Sd_DiscStartTimerSwitchState();
    }
}
#endif /* defined(COMPRESSION) */
#undef B2Re_ReestablishEinleiten
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
extern void E1D_FlushTx (BCHAN BChan);
void B2Re_ReestablishEinleiten(BOOL ReestablishByPeer )
{
    B2TTx_PendingFrames      *PendingFrames;
    B2TTx_PendingFrames      *PendingConf;
    BOOL                     RejectOutstanding;

    /* Reject kann entweder schon gebildet sein oder noch auf B3-Ack von */
    /* Iframes warten (Pending Rej wegen aktueller N(R)) */
    RejectOutstanding = (B2VrRx_ToDoAfterB3Ack == B2CRx_RejAfterLastB3Ack)
                        || ( (B2VrTx_SframeToSend & B2BSc_CommandPart)
                               == B2BSc_Rej
                             );
    /* Wenn noch Rej pending/angewiesen oder ein Sframe(F=1) */
    if ( ( (B2VrTx_SframeToSend & (B2BSc_CBit | B2BSc_PfBit))
           == (B2BSc_RBit | B2BSc_FBitSet)
         ) || RejectOutstanding
       )
    {
        EnterCritical();
        /* Rr oder Rnr wird zu Rr. Rej bleibt. Nimm aktuelles F-Bit. */
        B2Vc_TxFinalSframeTyp = ((RejectOutstanding) ? B2BSc_Rej : B2BSc_Rr)
                                | (B2VrTx_SframeToSend & B2BSc_PfBit);
        /* Die empfangene von B3 ggf. noch nicht bestÑtigte N(r) verwenden. */
        B2Vc_TxFinalSframeNr = B2VrRx_NrNextValidIframe_Vr;
        LeaveCritical();
        /* Veranlasse Ebene1 zu senden */
        B2Vc_DataReqToLayer1++;
    }
    EnterCritical();
    /* Wenn alles gesendete bestÑtigt wurde, mÅssen ungesendetes Iframes */
    /* NACH(!) Sabm/Ua weitergesendet werden. V(s)=V(a)-Bedingung. Sonst */
    /* alle Iframes wegwerfen. ETS 300 125:1991 Seite 75 5.7.2 */
    if (B2VrTx_CountWaitAck == 0)
    {
        /* Rette <PendingFrames> und <PendingConf>. Wird von */
        /* <B2Re_ResetMachineFreeListen> zerstîrt. */
        PendingFrames = B2VrTx_PendingFrames;
        PendingConf = B2VrTx_PendingConf;
        /* Damit nichts zum freigeben gefunden wird, werden Anker gelîscht. */
        B2VrTx_PendingFrames = NULL;
        B2VrTx_PendingConf = NULL;
    }
    else
    {
        PendingFrames = NULL;
        PendingConf = NULL;
    }
    /* Irq-Handler hindern, noch ein Iframe zu senden. */
    B2VrTx_CountWaitAck = B2Vc_TxWindowSize;
    LeaveCritical();
    /* Jetzt Machine reseten. Ggf. ungesendete Frames sind gerettet. */
    /* Ausnahme: <B2VrTx_PendingResetFrames>, diese Liste wird jetzt*/
    /* freigegen */
    B2Re_ResetMachineFreeListen();
    /* Restaurieren von <PendingFrames> und <PendingConf>. */
    B2VrTx_PendingFrames = PendingFrames;
    B2VrTx_PendingConf = PendingConf;
#   if defined(COMPRESSION)
    B2Re_ServiceWithoutV42bis(B2CRe_CloseV42bisNoDisconnect);
#   endif /* defined(COMPRESSION) */
    B2Qu_ToLayerDl(DL_RESET_IND, B2Vc_Ncci, 0);
    if (ReestablishByPeer)
    {
		if (! ChM_IsBChan(B2Vc_ChanId)) {
			/* !!! ProfiVoip Workaround !!!, Broe: sollte nicht mehr vorkommen */
            printk( KERN_ERR "{%s} E1D_FlushTx-ERROR %d\n", __func__, ChC_DChanId );
            E1D_FlushTx(ChM_CreateChanId(ChC_DChanId, B2Co_GetDAnker(B2Vc_ChanId)));
		}
        return;
    }
    B2Ti_StopTimer();
    /* Resete die ungesendeten Frames. EnterCritical() nicht notwendig, da */
    /* Irq kein Zugriff auf Tx-Frames mehr hat. */
    B2Sd_SabmStartTimerSwitchState();
}
/*-------------------------------------------------------------------------*\
 * Wenn diese Ua die Antwort auf ein Reestablish-Sabm war, dann alle
 * ungesendeten Iframes erneut senden
\*-------------------------------------------------------------------------*/
void B2Re_IfReestablishSendPendingData(void)
{
    B2TTx_PendingFrames      *PendingFrames;

    /* Datenaustausch gilt, sobald eine der beiden Queues Frames enthalten. */
    B2Vr_DataExchanged = (B2VrTx_PendingConf != NULL)
                         || (B2VrTx_PendingFrames != NULL);
    if (! B2Vr_DataExchanged)
    {
        return;
    }
    /* <B2VTx_PendingFrames> wird gleich mi·braucht. Also retten */
    PendingFrames = B2VrTx_PendingFrames;
    /* Zuerst mu· alles aus der B2VTx_PendingConf-Queue gesendet werden. */
    /* Da <B2Tx_AppendToSendQueueAndSendWindowSize()> aber die Queue */
    /* <B2VTx_PendingFrames> ausliest, mi·brauchen. */
    B2VrTx_PendingFrames = B2VrTx_PendingConf;
    /* Diese Queue auf <Leer> setzen. Wird danach wieder gefÅllt. */
    B2VrTx_PendingConf = NULL;
    /* Interne Buffer auffÅllen und WindowSize ausnÅtzen. Da schon mal in */
    /* der Liste und kein Malloc() passiert mu· alles aufgenommen werden */
    /* kînnen. */
    B2Tx_AppendToSendQueueAndSendWindowSize();
    /* Wurde alles aufgenommen ? Nein -> dann schweres Problem. */
    assert(B2VrTx_PendingFrames == NULL);
    /* Jetzt <B2VTx_PendingFrames> restaurieren. */
    B2VrTx_PendingFrames = PendingFrames;
    /* Versuche weiter Frames einzuqueuen bis Windowsize zuschlÑgt. */
    B2Tx_AppendToSendQueueAndSendWindowSize();
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void *B2Re_MallocOrConfListe
     (void                   *Anker)
{
    void                     *NewMemory;

    /* Gib freie Struktur */
    NewMemory = Liste_RemoveFirst(Anker);
    /* Kein freies Element mehr da ? */
    if (NewMemory == NULL)
    {
        /* Hole Speicher zur Ablage der Daten */
        NewMemory = MEM_SubAlloc(NULL, sizeof(B2TTx_PendingFrames));
    }
    return NewMemory;
}
/*-------------------------------------------------------------------------*\
 * Lîscht jedes Element der Åbergebenen Liste und schickt eine Confirmation
 * an Ebene Dl (falls <ConfToOtherParts>). Wenn der B2Vc_Service
 * auf B2C_ServiceX75WithV42Bis oder B2C_ServiceX75WithV42BisLapM
 * eingestellt ist, wird das V42Bis-Modul zur Freigabe aufgefordert.
\*-------------------------------------------------------------------------*/
void B2Re_DestroyListe
     ( B2TTx_PendingFrames    *(*Anchor),
       B2TRe_ConfToOtherParts ConfToOtherParts
     )
{
    B2TTx_PendingFrames      *B2Tx_FrameInfo;

    for (;;)
    {
        /* Selektiere und lîsche das erste Frame */
        B2Tx_FrameInfo = (B2TTx_PendingFrames *) Liste_RemoveFirst(Anchor);
        if (B2Tx_FrameInfo == NULL)
        {
            return;
        }
        /* Handelt es sich um eine Confirmtion-Liste ? */
        if (ConfToOtherParts == B2CRe_TxConfToOtherParts)
        {
            switch (B2Vc_Service)
            {
#               if defined(COMPRESSION)
#               if defined(B2V42LAPM)
                case B2C_ServiceX75WithV42BisLapM :
#               endif /* defined(B2V42LAPM) */
                case B2C_ServiceX75WithV42Bis :
                    B2_V42bisTxFree(B2Vc_ChanId, B2VTx_V42BisHandle);
                    B2VTx_V42BisHandle = UNDEF_B3DATA;
                    break;
#               endif /* defined(COMPRESSION) */
#               if defined(PPPoEther)
                case B2C_ServicePPPoE :
                    if (B2VTx_PPPoEPaket != NULL)
                    {
                        Mbuf_FREE(B2VTx_PPPoEPaket);
                    }
                    break;
#               endif /* defined(PPPoEther) */
                default :
                    break;
            }
            /* Damit der Ebene Dl wei·, da· das Frame verworfen wurde. */
            if (B2VTx_UpLayerHandle != UNDEF_B3DATA)
            {
                B2Qu_ToLayerDl
                ( DL_INVAL_DATA_CONF, B2VTx_UpLayerHandle,
                  B2VTx_UpLayerParam2
                );
            }
        }
        /* Gib Speicher wieder frei */
        MEM_SubFree(NULL, B2Tx_FrameInfo);
    }
}
/*-------------------------------------------------------------------------*\
 * Dieser Teil mu· zusÑtzlich zur inidividuellen Initialsierung IMMER
 * erfolgen. Es definiert Restart nach einem SABM und einer Default-
 * Initialisierung.
\*-------------------------------------------------------------------------*/
void B2Re_InitRxTxMachine(void)
{
    B2DATA                   Handle;
    B2TRx_X75Buffer          *B2Rx_CurrentBuffer;

    for (Handle = 0; Handle < B2CRx_X75MaxFrames; Handle++)
    {
        B2MRx_SelectCurrBuffer(Handle);
        /* N(S) ungÅltig */
        B2VcRx_CurrBufferFrameState = B2CRx_AccessIrq;
    }
    /* Setze Handle auf Queueende, da das nÑchste Frame der Nachfolger */
    /* des letzten gesendeten Frames ist (Nachfolger(Last) = FIRST) */
    B2VrTx_LastE1Handle = (BYTE) (B2CCo_X75NumberOfHandles - 1);
    /* Keine SFrames zur Zeit zu senden */
    B2VrTx_SframeToSend = B2BSc_Undef;
    /* Noch kein Rej gesendet. */
    B2MRx_NoRejectOutstanding();
    /* Remote hat noch kein Busy signalisiert */
    B2VrRx_RemoteState = B2CRx_RrReceived;
    /* Tx-Handler soll kein Sframe mit Pollbit senden. */
    B2VrTx_PollSframeFirst = FALSE;
    /* Kein Req an die E1 gesendet worden */
    B2VrTx_ReqToE1Send = FALSE;
    /* Zur Zeit wurde kein Poll empfangen und kein Reject ist Pending */
    B2VrRx_ToDoAfterB3Ack = B2CRx_IncSendNr;
    /* Sind im State RR */
    B2VrTx_LastSendingSframe = B2BSc_Rr;
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void B2Re_InvalDataToB3OrV42Bis
     (B2DATA                 B2Handle)
{
    B2TRx_X75Buffer          *B2Rx_CurrentBuffer;

    B2MRx_SelectCurrBuffer(B2Handle);
#   if defined(COMPRESSION)
    switch (B2Vc_Service)
    {
        case B2C_ServiceX75WithV42Bis :
#       if defined(B2V42LAPM)
        case B2C_ServiceX75WithV42BisLapM :
#       endif /* defined(B2V42LAPM) */
            if (B2VcRx_CurrBufferV42BisHandle != UNDEF_B3DATA)
            {
                B2_V42bisRxFree(B2Vc_ChanId, B2VcRx_CurrBufferV42BisHandle);
                B2VcRx_CurrBufferV42BisHandle = UNDEF_B3DATA;
            }
            break;
        default :
            break;
    }
#   endif /* defined(COMPRESSION) */
    if (B2VcRx_CurrBufferB3Handle != UNDEF_B3DATA)
    {
        /* öbergib das Frame der B3-Handler. */
        B2Qu_ToLayerDl(DL_INVAL_DATA_IND, B2VcRx_CurrBufferB3Handle, 0);
        /* Referenz auf B3 aufgeben. */
        B2VcRx_CurrBufferB3Handle = UNDEF_B3DATA;
        B2VcRx_CurrBufferCapiHandle = UNDEF_BDATA;
    }
}
/*-------------------------------------------------------------------------*\
 * Einen Handle verwerfen UND die Ebene 3 davon informieren
\*-------------------------------------------------------------------------*/
void B2Re_RejectOneHandle
     (B2DATA                 Handle)
{
    assert(B2Rx_IsUsedHandle(Handle) || (Handle == UNDEF_B2DATA));
    /* Gib Rx-Buffer wieder frei */
    B2Re_InvalDataToB3OrV42Bis(Handle);
    B2Rx_FreeBufferToIrqAccess(Handle);
}
/*-------------------------------------------------------------------------*\
 * Lîscht jedes Element der Åbergebenen Liste
\*-------------------------------------------------------------------------*/
#if defined(B2V42LAPM)
void B2Re_DestroySRejListe
     (void                   *(*Anchor))
{
    void                     *B2_SRejInfo;

    if (Anchor == NULL)
    {
        return;
    }
    for (;;)
    {
        /* Selektiere und lîsche das erste Frame */
        B2_SRejInfo = (void *) Liste_RemoveFirst(Anchor);
        if (B2_SRejInfo == NULL)
        {
            return;
        }
        /* Gib Speicher wieder frei */
        MEM_SubFree(NULL, B2_SRejInfo);
    }
}
#endif /* defined(B2V42LAPM) */
/*-------------------------------------------------------------------------*\
 * Darf nicht vor B2_Configure aufgerufen werden. Wird nach einem SABM
 * aufgerufen um die B2-Machine in den Anfangszustand rÅckzuversetzen.
 * Dabei mu· RÅcksicht auf die an E1 vergebenen (und vielleicht gequeuten
 * Frames genommen werden. Die E1 hat i.d.R. Speicher alloziert.
\*-------------------------------------------------------------------------*/
void B2Re_ResetMachineFreeListen(void)
{
    B2DATA                   Handle;
    B2TRx_X75Buffer          *B2Rx_CurrentBuffer;
#   if defined(C_PASSIV)
    unsigned                 IsEstablish;

    switch (B2Vc_State)
    {
        case B2C_State7_Data :
        case B2C_State8_TimerRecovery :
            IsEstablish = TRUE;
            break;
        default :
            IsEstablish = FALSE;
            break;
    }
#   endif
    /* Da der Irq Handler ev. noch in den ReInitPart schreibt: */
    EnterCritical();
    /* Lîsche Frames, die auf Conf warten. Sende Conf. */
    B2Re_DestroyListe(&B2VrTx_PendingConf, B2CRe_TxConfToOtherParts);
    /* Lîsche Frames, die durch ResetReq storniert wurden. Sende Conf. */
    B2Re_DestroyListe(&B2VrTx_PendingResetFrames, B2CRe_TxConfToOtherParts);
    /* Lîsche Frames, die noch nicht vollstÑndig eingequeut. Sende Conf. */
    B2Re_DestroyListe(&B2VrTx_PendingFrames, B2CRe_TxConfToOtherParts);
    /* Alles was alloziert ist, aber unbenutzt wieder freigeben. */
    B2Re_DestroyListe(&B2VrTx_AllocList, B2CRe_NoConfirmation);
#   if defined(COMPRESSION) || defined(B2V42LAPM)
    /* Jetzt alle empfangenen Xid/Ua-Infoparts zerstîren. */
    B2Re_DestroyListe( (B2TTx_PendingFrames **) &B2Vc_RxXidInfoPartList,
                       B2CRe_NoConfirmation
                     );
#   endif /* defined(COMPRESSION) || defined(B2V42LAPM) */
#   if defined(B2V42LAPM)
    B2Re_DestroySRejListe((void *) &B2Vc_TxSRejQueue);
    B2Re_DestroySRejListe((void *) &B2VrTx_SRejectedIframeQueue);
#   endif /* defined(B2V42LAPM) */
    /* FÅr alle Handle aus der Rx-Liste */
    for (Handle = 0; Handle < B2CRx_X75MaxFrames; Handle++)
    {
        B2MRx_SelectCurrBuffer(Handle);
        /* Hat der Irq das Frame nicht mehr ? */
        if (B2VcRx_CurrBufferFrameState != B2CRx_AccessIrq)
        {
            /* Markiere Buffer als frei */
            B2Re_RejectOneHandle(Handle);
        }
    }
    /* Jede Variable auf 0 setzen. Erspart viele Initialisierungen */
    memset(&B2Vr_ReInitPart, 0x00, sizeof(B2T_ReInitPart));
    /* Folgende Zuweisung notwendig. Sonst Tx(Rr,Rnr,Rej) mit Nr=??? */
    B2VrTx_SframeToSend = B2BSc_Undef;
    B2Re_InitRxTxMachine();
    LeaveCritical();
#   if defined(C_PASSIV) && (! defined(NO_BCHANNEL))
    if (ChM_IsBChan(B2Vc_ChanId) && IsEstablish)
    {
        /*----- tx/rx reset -----*/
        E1B_FlushTxRx(B2Vc_ChanId);
    }
#   endif /* defined(C_PASSIV) && (! defined(NO_BCHANNEL)) */
}
