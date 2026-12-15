/*---------------------------------------------------------------------------*\
 * $Id: b2_pppoe.c 1.32 2004/10/05 11:25:57Z MPlein Exp $

 * $Log: b2_pppoe.c $
 * Revision 1.32  2004/10/05 11:25:57Z  MPlein
 * -MP: Doppelcast f¸r 64-Bit-Umgebungen
 * Revision 1.31  2004/08/24 08:06:02Z  JGlagau
 * -MP: 64Bit Umgebung
 * Revision 1.30  2004/08/04 11:38:05Z  MPlein
 * -MP: B2State101* umbenannt - in X31 andere Bedeutung als sonst
 * Revision 1.29  2003/11/03 10:17:35Z  Mplein
 * -MP: Parameter kommentiert
 * Revision 1.28  2003/08/06 13:33:15Z  Mplein
 * -MP: Assert() entfernt/¸berarbeitet
 * Revision 1.27  2003/07/31 12:48:47Z  Mplein
 * -MP: DL_RELEASE_IND bei DL_DEAKT-IND
 * -MP: erst wenn PH_DEAKT_IND. Dadurch kˆnnen PH_DATA_IND
 * -MP: welche in der Queue zur B2 sind noch bearbeitet werden.
 * -MP: Aufgefallen im AP, Fax. DCN-Frame fehlte.
 * Revision 1.26  2003/03/19 07:45:00Z  Mplein
 * -MP: DLDeaktReq in B3 mit aktuellen Ncci (B3_GetNcci)
 *      B2 setzt Ncci=NO_NCCI bei DlAktReq. (Betrifft: jede Karte)
 *      Problem war: T1, passiv (Mail mit Hr. Klein/Syborg.de)
 *      Aufbau 30 Kan‰le
 *      Abbau 30 Kan‰le
 *         bevor ConnectB3ActiveResp mit DlEstablishReq(Ncci) in B2
 *      Noch kein Ncci in B2 bekannt, aber ReleaseInd(BadNcci)->B3
 * Revision 1.25  2003/03/06 09:24:29Z  Mplein
 * -MP: Assert in Printf umgewandelt
 * Revision 1.24  2003/02/13 14:58:48Z  Mplein
 * -MP: Cr_Free_Ind wird verzˆgert bis E1 best‰tigt
 * Revision 1.23  2002/11/29 13:43:42Z  Mplein
 * -MP: Timerproblem == gegen != getauscht
 * Revision 1.22  2002/10/30 15:35:10Z  Mplein
 * -MP: PPPoE-ƒnderung ¸berarbeitet
 * Revision 1.21  2002/10/24 12:27:54Z  NPansch
 * - NP: Bugfix Scheduler-Stopp/PPPoE: Abfrage, ob PPPoE-Timer l‰uft
 * Revision 1.20  2002/04/29 08:35:09Z  MPlein
 * -MP: MemSub_Malloc/MemSub_Free in MBuf-Modul fest verankert
 * Revision 1.19  2002/01/18 09:27:14Z  mplein
 * -MP: PPPoEExit() vo timercb_exit()
 * Revision 1.18  2002/01/17 11:43:01Z  mplein
 * -MP: Debugs konkreter
 * Revision 1.17  2002/01/17 08:29:11Z  mplein
 * -MP: MBuf_Free auf rufen, wenn Sendcallback im falschen State
 * Revision 1.16  2001/09/28 07:49:11Z  NPansch
 * - NP/MP: BugFix State6
 * Revision 1.15  2001/09/28 07:27:51Z  NPansch
 * - NP: assert nach CA_PRINTF()
 * Revision 1.14  2001/09/17 12:45:58Z  mplein
 * -MP: Zugriff auf freigegebene Variable
 * Revision 1.13  2001/09/14 14:19:47Z  mplein
 * -MP: Data im State 6 (WaitDiscUa) wegwerfen --- ohne assert
 * Revision 1.12  2001/09/14 12:58:27Z  mplein
 * -MP: Bei Assert ausgabe des States und ggf. Resourcenfreigabe
 * Revision 1.11  2001/06/13 14:02:32Z  NPansch
 * - NP: Bugfix: L‰ngenbestimmung der MAC-Adresse
 * Revision 1.10  2001/06/11 10:01:32Z  NPansch
 * - NP/MP: B2_PPPoEMacAdrCallback() ˆffentlich deklariert
 * Revision 1.9  2001/06/08 13:46:50Z  mplein
 * -MP: MacAdr ab jetzt von der Karte - Kein Patchen mehr mˆglich
 * Revision 1.8  2001/05/21 10:19:43Z  mplein
 * -MP: Warning bei Releaseversion beseitigt
 * Revision 1.7  2001/05/16 14:42:46Z  mplein
 * -MP: Wenn PH_AKT_IND mit PH_DEAKT_IND beantwortet,
 *      darf PPPoEExit() nicht aufgerufen werden,.
 * Revision 1.6  2001/05/16 13:37:37Z  mplein
 * -MP: MacAdr f¸r PPPoE wird jetzt per Patchvalue ermittelt
 * Revision 1.5  2001/05/14 12:01:28Z  mplein
 * -MP: Kosmetik
 * Revision 1.4  2001/05/11 13:38:53Z  mplein
 * -MP: Memoryfreigabe der DisconnectMessage fehlte teilweise
 *      DL_RELEASE_IND, falls PPPoEConnect() scheitert
 * Revision 1.3  2001/05/09 13:23:47Z  mplein
 * -MP: Variablenumbenennung und kleine Korrektur
 * Revision 1.2  2001/05/09 13:12:20Z  mplein
 * -MP: PPPoEInit()/PPPoEExit() ¸berarbeitet.
 *      Jetzt BChanId statt fixed 0.  PPPoEInit() nur bei AktInd
 *      ‹berfl¸ssige Parameter weg bei MBuf
 * Revision 1.1  2001/05/08 15:40:00Z  mplein
 * Initial revision
\*---------------------------------------------------------------------------*/
#include "b2_base.h"
#include "b2.h"
#include "critical.h"
#include "messages.h"
#include "b2_reset.h"
#include "b2_queue.h"
#include "b3_irq.h"
#include "mytimer.h"
#include "mdebug.h"
#include "debug.h"
#include "err20.h"
#include "timercb.h"
#include "lower.h"
#include "b3_data.h"
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined(PPPoEther)
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static BYTE B2_PPPoEDefaultNcpi[B2C_PPPoEDefaultNcpiSize + 1]
            = B2C_PPPoEDefaultNcpi;
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void B2_SetPPPoEMacAdrCallback
     ( USHORT                Interface,
       BYTE                  *MacAdresse
     )
{
    B2T_Machine              *B2_OldMachine;
    ChT_Channel              ChanId;

    /* Merke die alte Machine (evtl. gerade unterbrochen) */
    B2M_SaveOldMachine();
    for ( ChanId = ChM_FirstInterfaceBChanId(Interface);
          ChanId <= ((ChT_Channel) ChM_LastInterfaceBChanId(Interface));
          ChanId++
        )
    {
        B2Co_SelectChanInfo((ChT_Channel) ChanId);
        EnterCritical();
        memcpy(B2Vc_PPPoEMacAdr, MacAdresse, B2C_PPPoEMacAdrSize);
        LeaveCritical();
    }
    /* Switch Back zur alten Machine */
    B2M_RestoreOldMachine();
}
/*-------------------------------------------------------------------------*\
 * <void *Etherdevice> ist ein transparenter 32-Bitwert und keine Adresse!!
 * Dem PPPoE-Modul wurde beim PPPoEConnect die B2Vc_ChanId als (void *)
 * ¸bergeben. PPPoE verwendet dieses als 32-Bit-Etherdevice-Kennung.
\*-------------------------------------------------------------------------*/
void B2_PPPoEGetMacAddrCallback
     ( void                *Etherdevice,
       unsigned char       *MacAdresse
     )
{
    B2T_Machine              *B2_OldMachine;

    /* Merke die alte Machine (evtl. gerade unterbrochen) */
    B2M_SaveOldMachine();
    B2Co_SelectChanInfo((ChT_Channel) (int32) Etherdevice);
    memcpy(MacAdresse, B2Vc_PPPoEMacAdr, B2C_PPPoEMacAdrSize);
    /* Switch Back zur alten Machine */
    B2M_RestoreOldMachine();
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void *B2_PPPoEMallocCallback
       (size_t               Length)
{
    return MEM_SubAlloc(NULL, (int) Length);
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void B2_PPPoEFreeCallback
       (void                 *Adr)
{
    MEM_SubFree(NULL, Adr);
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static ULONG B2_PPPoEMSecCallback(void)
{
    return CA_MSEC();
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void B2_PPPoETimerPolling(void)
{
    B2T_Machine              *B2_OldMachine;
    ChT_Channel              ChanId;

    /* Merke die alte Machine (evtl. gerade unterbrochen) */
    B2M_SaveOldMachine();
    for (ChanId = 0; ChanId < B_MAXCHANNEL; ChanId++)
    {
        /* Selektiere die Machine */
        B2Co_SelectChanInfo(ChanId);
        if (B2Vc_PPPoEInitDone)
        {
            timercb_docallouts(B2Vc_PPPoETimerContext);
        }
    }
    /* Switch Back zur alten Machine */
    B2M_RestoreOldMachine();
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
BOOL B2_PPPoETimerIsActive(void)
{
    B2T_Machine              *B2_OldMachine;
    ChT_Channel              ChanId;

    /* Merke die alte Machine (evtl. gerade unterbrochen) */
    B2M_SaveOldMachine();
    for (ChanId = 0; ChanId < B_MAXCHANNEL; ChanId++)
    {
        /* Selektiere die Machine */
        B2Co_SelectChanInfo(ChanId);
        if (B2Vc_PPPoEInitDone)
        {
            if (timercb_isrunning(B2Vc_PPPoETimerContext) != 0)
            {
                /* Switch Back zur alten Machine */
                B2M_RestoreOldMachine();
                return TRUE;
            }
        }
    }
    /* Switch Back zur alten Machine */
    B2M_RestoreOldMachine();
    return FALSE;
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void B2_PPPoEDestroyListen
       (BOOL                 FreeDisconnectMessage)
{
    B2DATA                   Handle;
    B2TRx_X75Buffer          *B2Rx_CurrentBuffer;

    B2Re_DestroyListe(&B2VrTx_PendingFrames, B2CRe_TxConfToOtherParts);
    B2Re_DestroyListe(&B2VrTx_PendingConf, B2CRe_TxConfToOtherParts);
    B2Re_DestroyListe(&B2VrTx_PPPoEAccessList, B2CRe_TxConfToOtherParts);
    B2Re_DestroyListe(&B2VrTx_PendingResetFrames, B2CRe_TxConfToOtherParts);
    B2Re_DestroyListe(&B2VrTx_AllocList, B2CRe_NoConfirmation);
    /* FÅr alle Handle aus der Rx-Liste */
    for (Handle = 0; Handle < B2CRx_X75MaxFrames; Handle++)
    {
        B2MRx_SelectCurrBuffer(Handle);
        /* Hat der Irq das Frame nicht mehr ? */
        if (B2VcRx_CurrBufferFrameState != B2CRx_AccessIrq)
        {
            assert(B2VcRx_CurrBufferFrame != NULL);
            Mbuf_FREE((MBUF *) B2VcRx_CurrBufferFrame);
            /* ZurÅck an die Irq-Kontrolle */
            B2Rx_FreeBufferToIrqAccess(Handle);
        }
    }
    if (FreeDisconnectMessage)
    {
        MEM_SubFree(NULL, B2Vc_PPPoeDisconnectMessage);
        B2Vc_PPPoeDisconnectMessage = NULL;
    }
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void B2_PPPoEForceExit(void)
{
    B2Vc_PPPoEInitDone = FALSE;
    /* Reihenfolge: Erst <PPPoEExit()> dann <timercb_exit()> */
    PPPoEExit();
    timercb_exit(B2Vc_PPPoETimerContext);
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void B2_PPPoEExitToState4(void)
{
    assert(B2Vc_PPPoEInitDone);
    B2Vc_State = B2C_State4_Disconnect;
    B2_PPPoEForceExit();
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void B2_PPPoEInit(void); /* Forward-Deklaration */
static void B2_PPPoEDoDisconnect(void)
{
    /* Probleme in PPPoE. Alle Daten freigeben */
    B2_PPPoEDestroyListen(FALSE);
    /* PPPeO beenden. */
    B2Vc_State = B2C_State6_AwaitingReleaseUa;
    if (PPPoEDisconnect(B2Vc_PPPoEConnectHandle) != 0)
    {
        B2_PPPoEExitToState4();
        B2Qu_ToLayerDl(DL_RELEASE_IND, B2Vc_Ncci, 2);
        B2_PPPoEInit();
    }
}
/*-------------------------------------------------------------------------*\
 * <void *Etherdevice> ist ein transparenter 32-Bitwert und keine Adresse!!
 * Dem PPPoE-Modul wurde beim PPPoEConnect die B2Vc_ChanId als (void *)
 * ¸bergeben. PPPoE verwendet dieses als 32-Bit-Etherdevice-Kennung.
\*-------------------------------------------------------------------------*/
static void B2_PPPoESendFrameCallback
     ( void                  *Etherdevice,
       MBUF                  *Paket,
       void                  *FrameInfo
     )
{
    B2TTx_PendingFrames      *B2Tx_FrameInfo;
    B2T_Machine              *B2_OldMachine;

    /* Merke die alte Machine (evtl. gerade unterbrochen) */
    B2M_SaveOldMachine();
    B2Co_SelectChanInfo((ChT_Channel) (int32) Etherdevice);
    assert(B2Vc_PPPoEInitDone);
    switch (B2Vc_State)
    {
        case B2C_State6_AwaitingReleaseUa :
        case B2C_State5_AwaitingEstablishUa :
        case B2C_State7_Data :
            break;
        case B2C_State0_Initial :
        case B2C_State100_InitialPendingAktEstablish :
        case B2C_State101_InitialPendingAkt_X25ActD1Deact :
        case B2C_State109_InitialPendingAktDeakt :
        case B2C_State111_B2PendingDeakt :
        case B2C_State112_B2PendingDeaktAkt :
        case B2C_State113_B2PendingDeaktAktEstablish :
        case B2C_State4_Disconnect :
        case B2C_State102_X31DeactivatedD1Activated :
        case B2C_State105_AwaitingEstablishPendingRelease :
        case B2C_State108_B2WaitFrmrResp :
        case B2C_State110_InitialPendingAktEstablishRelease :
        case B2C_State115_B2AwaitingB3Establish :
        case B2C_State1_D2TeiUnassigned :
        case B2C_State2_D2AssignAwaitingTei :
        case B2C_State3_D2EstablishAwaitingTei :
        case B2C_State8_TimerRecovery :
        default :
#           if (! defined(NDEBUG))
            CA_PRINTF
            ( "[%x]B2_PPPoESendFrameCallback State=%s", B2Vc_ChanId,
              Md_B2State(B2Vc_State)
            );
#           endif /* (! defined(NDEBUG)) */
            Mbuf_FREE(Paket);
            /* Switch Back zur alten Machine */
            B2M_RestoreOldMachine();
            return;
    }
    /* Ein von PPPoE erzeugtes Frame hat keine FrameInfo */
    if (FrameInfo == NULL)
    {
        B2Tx_FrameInfo = B2Re_MallocOrConfListe(&B2VrTx_AllocList);
        assert(B2Tx_FrameInfo != NULL);
        if (B2Tx_FrameInfo == NULL)
        {
            Mbuf_FREE(Paket);
            B2_PPPoEDoDisconnect();
            /* Switch Back zur alten Machine */
            B2M_RestoreOldMachine();
            return;
        }
        /* Keine Confirmation an Ebene 3 fÅr dieses Frame */
        B2VTx_UpLayerHandle = UNDEF_B3DATA;
    }
    else
    {
        /* Hole erstes Frame aus der Wartequeue */
        B2Tx_FrameInfo = (B2TTx_PendingFrames *)
                         Liste_RemoveFirst(&B2VrTx_PPPoEAccessList);
        /* Ist es das Frame, was von PPPoE signalisiert wurde. */
        if (FrameInfo != B2Tx_FrameInfo)
        {
            assert(0);
            /* Das fehlerhafte Frame freigeben. */
            if (B2Tx_FrameInfo != NULL)
            {
                B2Qu_ToLayerDl
                ( DL_INVAL_DATA_CONF, B2VTx_UpLayerHandle,
                  B2VTx_UpLayerParam2
                );
            }
            Liste_Append(&B2VrTx_AllocList, B2Tx_FrameInfo);
            Mbuf_FREE(Paket);
            B2_PPPoEDoDisconnect();
            /* Switch Back zur alten Machine */
            B2M_RestoreOldMachine();
            return;
        }
    }
    B2VTx_PPPoEPaket = Paket;
    Liste_Append(&B2VrTx_PendingFrames, B2Tx_FrameInfo);
    B2Qu_ToLayer1(PH_DATA_REQ, 0, 1);
    /* Switch Back zur alten Machine */
    B2M_RestoreOldMachine();
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void B2_PPPoEInit(void)
{
    PPPoE_ETHERDRIVER        PPPoEInitCallbacks;
    int                      PPPoEInitReturn;

    assert(! B2Vc_PPPoEInitDone);
    B2Vc_PPPoEInitDone = TRUE;
    B2Vc_PPPoETimerContext = timercb_init
                             ( &B2_PPPoEMallocCallback, &B2_PPPoEFreeCallback,
                               &B2_PPPoEMSecCallback
                             );
    PPPoEInitCallbacks.get_mac_addr = &B2_PPPoEGetMacAddrCallback;
    PPPoEInitCallbacks.send_ethernet_frame = &B2_PPPoESendFrameCallback;
    PPPoEInitReturn = PPPoEInit
                      (B2Vc_PPPoETimerContext, &PPPoEInitCallbacks);
    assert(PPPoEInitReturn == 0);
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void B2_PPPoEProduktIdCallback
     ( void                  *B2_PPPoEHandle,
       BYTE                  ProduktId[8]
     )
{
    B2T_Machine              *B2_OldMachine;

    /* Merke die alte Machine (evtl. gerade unterbrochen) */
    B2M_SaveOldMachine();
    B2Co_SelectChanInfo((ChT_Channel) (int32) B2_PPPoEHandle);
    memcpy(ProduktId, B2Vc_PPPoEProduktId, sizeof(ProduktId));
    /* Switch Back zur alten Machine */
    B2M_RestoreOldMachine();
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void B2_PPPoEConnectCallback
       (void                 *B2_PPPoEHandle)
{
    B2T_Machine              *B2_OldMachine;

    /* Merke die alte Machine (evtl. gerade unterbrochen) */
    B2M_SaveOldMachine();
    B2Co_SelectChanInfo((ChT_Channel) (int32) B2_PPPoEHandle);
    assert(B2Vc_PPPoEInitDone);
    switch (B2Vc_State)
    {
        case B2C_State5_AwaitingEstablishUa :
            B2Vc_State = B2C_State7_Data;
            B2Qu_ToLayerDl(DL_ESTABLISH_IND, B2Vc_Ncci, 0);
            break;
        case B2C_State0_Initial :
        case B2C_State101_InitialPendingAkt_X25ActD1Deact :
        case B2C_State112_B2PendingDeaktAkt :
        case B2C_State100_InitialPendingAktEstablish :
        case B2C_State109_InitialPendingAktDeakt :
        case B2C_State6_AwaitingReleaseUa :
        case B2C_State111_B2PendingDeakt :
        case B2C_State113_B2PendingDeaktAktEstablish :
        case B2C_State7_Data :
        case B2C_State4_Disconnect :
        case B2C_State102_X31DeactivatedD1Activated :
        case B2C_State105_AwaitingEstablishPendingRelease :
        case B2C_State108_B2WaitFrmrResp :
        case B2C_State110_InitialPendingAktEstablishRelease :
        case B2C_State115_B2AwaitingB3Establish :
        case B2C_State1_D2TeiUnassigned :
        case B2C_State2_D2AssignAwaitingTei :
        case B2C_State3_D2EstablishAwaitingTei :
        case B2C_State8_TimerRecovery :
        default :
#           if (! defined(NDEBUG))
            CA_PRINTF
            ( "[%x]B2_PPPoEConnectCallback State=%s", B2Vc_ChanId,
              Md_B2State(B2Vc_State)
            );
#           endif /* (! defined(NDEBUG)) */
            assert(0);
            break;
    }
    /* Switch Back zur alten Machine */
    B2M_RestoreOldMachine();
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static USHORT B2_PPPoEGetNcpiLaenge
       ( PBYTE               *Ncpi,
         USHORT              *GesamtLaenge,
         USHORT              *StructLength
       )
{
    USHORT                   BytesForStructLength;

    /* Minimale LÑngeninformation mu· vorhanden sein. */
    if ((*GesamtLaenge) < sizeof(BYTE))
    {
        return ERR_NCPINotSupported;
    }
    /* Erweiterte LÑngeninformation ? */
    if (((*Ncpi)[0]) == 0xff)
    {
        /* Erweiterte LÑngeninformation mu· vorhanden sein. */
        if ((*GesamtLaenge) < (3 * sizeof(BYTE)))
        {
            return ERR_NCPINotSupported;
        }
        /* Ermittle LÑnge der Struktur */
        (*StructLength) = (int) ((((*Ncpi)[2]) << 8) | ((*Ncpi)[1]));
        /* Anzahl der Bytes, fÅr die LÑngeninformation */
        BytesForStructLength = (3 * sizeof(BYTE));
    }
    else
    {
        /* Ermittle LÑnge der Struktur */
        (*StructLength) = (int) ((*Ncpi)[0]);
        /* Anzahl der Bytes, fÅr die LÑngeninformation */
        BytesForStructLength = sizeof(BYTE);
    }
    /* Im Ncpi die Bytes fÅr LÑngeninfo abziehen. */
    (*Ncpi) += BytesForStructLength;
    /* Von der GesamtlÑnge die Anzahl der Bytes fÅr die LÑngeninfo abziehen */
    (*GesamtLaenge) -= BytesForStructLength;
    /* Bytes der CStruct mÅssen vorhanden sein. */
    if ((*GesamtLaenge) < (*StructLength))
    {
        return ERR_NCPINotSupported;
    }
    /* Die Nutzdatenbytes der CStruct abziehen. */
    (*GesamtLaenge) -= (*StructLength);
    return INF_NoError;
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static USHORT B2_PPPoESetNcpiCurrentMachine
       (PBYTE                Ncpi)
{
    USHORT                   GesamtLaenge;
    USHORT                   StructLength;

    /* Dummywert, damit beim lesen der ersten LÑnge kein Fehler. */
    GesamtLaenge = 0xffff;
    if ( B2_PPPoEGetNcpiLaenge(&Ncpi, &GesamtLaenge, &StructLength)
         == ERR_NCPINotSupported
       )
    {
        return ERR_NCPINotSupported;
    }
    GesamtLaenge = StructLength;
    /* Testen & Lesen der ProduktId */
    if ( B2_PPPoEGetNcpiLaenge(&Ncpi, &GesamtLaenge, &StructLength)
         == ERR_NCPINotSupported
       )
    {
        return ERR_NCPINotSupported;
    }
    switch (StructLength)
    {
        case 0 :
            memcpy
            ( B2Vc_PPPoEProduktId, B2C_PPPoEDefaultProduktId,
              B2C_PPPoEProduktIdNameSize
            );
            break;
        case B2C_PPPoEProduktIdNameSize :
            memcpy(B2Vc_PPPoEProduktId, Ncpi, B2C_PPPoEProduktIdNameSize);
            Ncpi += B2C_PPPoEProduktIdNameSize;
            break;
        default :
            return ERR_NCPINotSupported;
    }
    /* ServiceNamen */
    if ( B2_PPPoEGetNcpiLaenge(&Ncpi, &GesamtLaenge, &StructLength)
         == ERR_NCPINotSupported
       )
    {
        return ERR_NCPINotSupported;
    }
    if (StructLength > B2C_PPPoEServiceNameSize)
    {
        return ERR_NCPINotSupported;
    }
    if (StructLength != 0)
    {
        memcpy(B2Vc_PPPoEServiceName, Ncpi, StructLength);
        Ncpi += StructLength;
    }
    else
    {
        memcpy(B2Vc_PPPoEServiceName, "", sizeof(char));
    }
    /* ACNamen */
    if ( B2_PPPoEGetNcpiLaenge(&Ncpi, &GesamtLaenge, &StructLength)
         == ERR_NCPINotSupported
       )
    {
        return ERR_NCPINotSupported;
    }
    if (StructLength > B2C_PPPoEAcNameSize)
    {
        return ERR_NCPINotSupported;
    }
    if (StructLength != 0)
    {
        memcpy(B2Vc_PPPoEAcName, Ncpi, StructLength);
    }
    else
    {
        memcpy(B2Vc_PPPoEAcName, "", sizeof(char));
    }
    /* Jetzt muss alles verbraucht sein. */
    if (GesamtLaenge != 0)
    {
        return ERR_NCPINotSupported;
    }
    return INF_NoError;
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
USHORT B2_PPPoESetNcpi
       ( BCHAN               BChan,
         PBYTE               Ncpi,
         USHORT              Reason
       )
{
    USHORT                   Result;
    B2T_Machine              *B2_OldMachine;

    if (Reason != NL_ESTABLISH_REQ)
    {
        if ((Ncpi == NULL) || (Ncpi[0] == 0))
        {
            return INF_NoError;
        }
        return INF_NCPINotSupported;
    }
    if ((Ncpi == NULL) || (Ncpi[0] == 0))
    {
        memcpy(Ncpi, B2_PPPoEDefaultNcpi, B2C_PPPoEDefaultNcpiSize);
    }
    /* Merke die alte Machine (evtl. gerade unterbrochen) */
    B2M_SaveOldMachine();
    B2Co_SelectChanInfo(BChan);
    Result = B2_PPPoESetNcpiCurrentMachine(Ncpi);
    /* Switch Back zur alten Machine */
    B2M_RestoreOldMachine();
    return Result;
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
BYTE *B2_PPPoEGetLastRemoteNcpi
     ( BCHAN                 BChan,
       BOOL                  Destroy
     )
{
    B2T_Machine              *B2_OldMachine;
    BYTE                     *DisconnectMessage;

    /* Merke die alte Machine (evtl. gerade unterbrochen) */
    B2M_SaveOldMachine();
    B2Co_SelectChanInfo(BChan);
    if (Destroy)
    {
        MEM_SubFree(NULL, B2Vc_PPPoeDisconnectMessage);
        B2Vc_PPPoeDisconnectMessage = NULL;
    }
    if (B2Vc_PPPoeDisconnectMessage == NULL)
    {
        /* Switch Back zur alten Machine */
        B2M_RestoreOldMachine();
        return (BYTE *) "";
    }
    DisconnectMessage = B2Vc_PPPoeDisconnectMessage;
    /* Switch Back zur alten Machine */
    B2M_RestoreOldMachine();
    return DisconnectMessage;
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void B2_PPPoEDisconnectCallback
       ( void                *B2_PPPoEHandle,
         enum pppoe_error    ErrorReason,
         char                *ErrorMessage
       )
{
    B2T_Machine              *B2_OldMachine;
    int                      Laenge;
    int                      Offset;

    /* Merke die alte Machine (evtl. gerade unterbrochen) */
    B2M_SaveOldMachine();
    B2Co_SelectChanInfo((ChT_Channel) (int32) B2_PPPoEHandle);
    assert(B2Vc_PPPoEInitDone);
    switch (B2Vc_State)
    {
        case B2C_State6_AwaitingReleaseUa :
        case B2C_State7_Data :
        case B2C_State5_AwaitingEstablishUa :
            B2_PPPoEDestroyListen(FALSE);
            MEM_SubFree(NULL, B2Vc_PPPoeDisconnectMessage);
            B2Vc_PPPoeDisconnectMessage = NULL;
            if (ErrorMessage != NULL)
            {
                Laenge = (int) strlen(ErrorMessage);
                /* Struct hat entweder 1 oder 3 Byte LÑngeninfo */
                Offset = (Laenge > 254) ? (3 * sizeof(BYTE)) : sizeof(BYTE);
                B2Vc_PPPoeDisconnectMessage = MEM_SubAlloc
                                              (NULL, Laenge + Offset);
                if (B2Vc_PPPoeDisconnectMessage != NULL)
                {
                    memcpy( &B2Vc_PPPoeDisconnectMessage[Offset],
                            ErrorMessage, Laenge
                          );
                    if (Offset == 1)
                    {
                        B2Vc_PPPoeDisconnectMessage[0] = (BYTE) Laenge;
                    }
                    else
                    {
                        B2Vc_PPPoeDisconnectMessage[0] = (BYTE) 0xff;
                        B2Vc_PPPoeDisconnectMessage[1] = (BYTE)
                                                         (Laenge & 0xff);
                        B2Vc_PPPoeDisconnectMessage[2] = (BYTE) (Laenge >> 8);
                    }
                }
            }
            B2Qu_ToLayerDl(DL_RELEASE_IND, B2Vc_Ncci, (int32) ErrorReason);
            B2Vc_State = B2C_State4_Disconnect;
            break;
        case B2C_State0_Initial :
        case B2C_State101_InitialPendingAkt_X25ActD1Deact :
        case B2C_State112_B2PendingDeaktAkt :
        case B2C_State100_InitialPendingAktEstablish :
        case B2C_State109_InitialPendingAktDeakt :
        case B2C_State111_B2PendingDeakt :
        case B2C_State113_B2PendingDeaktAktEstablish :
        case B2C_State4_Disconnect :
        case B2C_State102_X31DeactivatedD1Activated :
        case B2C_State105_AwaitingEstablishPendingRelease :
        case B2C_State108_B2WaitFrmrResp :
        case B2C_State110_InitialPendingAktEstablishRelease :
        case B2C_State115_B2AwaitingB3Establish :
        case B2C_State1_D2TeiUnassigned :
        case B2C_State2_D2AssignAwaitingTei :
        case B2C_State3_D2EstablishAwaitingTei :
        case B2C_State8_TimerRecovery :
        default :
#           if (! defined(NDEBUG))
            CA_PRINTF
            ( "[%x]B2_PPPoEDisconnectCallback State=%s", B2Vc_ChanId,
              Md_B2State(B2Vc_State)
            );
#           endif /* (! defined(NDEBUG)) */
            assert(0);
            break;
    }
    /* Switch Back zur alten Machine */
    B2M_RestoreOldMachine();
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void B2_PPPoEReceiveCallback
       ( void                *B2_PPPoEHandle,
         MBUF                *Paket
       )
{
    BDATA                    CapiHandle;
    B3DATA                   B3Handle;
    BOOL                     HeaderStoredInLayer3;
    E1_RX_INFO               IrqRxInfo;
    B2T_Machine              *B2_OldMachine;

    /* Merke die alte Machine (evtl. gerade unterbrochen) */
    B2M_SaveOldMachine();
    B2Co_SelectChanInfo((ChT_Channel) (int32) B2_PPPoEHandle);
    assert(B2Vc_PPPoEInitDone);
    switch (B2Vc_State)
    {
        case B2C_State7_Data :
            break;
        case B2C_State6_AwaitingReleaseUa :
            Mbuf_FREE(Paket);
            /* Switch Back zur alten Machine */
            B2M_RestoreOldMachine();
            return;
        case B2C_State0_Initial :
        case B2C_State101_InitialPendingAkt_X25ActD1Deact :
        case B2C_State112_B2PendingDeaktAkt :
        case B2C_State100_InitialPendingAktEstablish :
        case B2C_State109_InitialPendingAktDeakt :
        case B2C_State111_B2PendingDeakt :
        case B2C_State113_B2PendingDeaktAktEstablish :
        case B2C_State5_AwaitingEstablishUa :
        case B2C_State4_Disconnect :
        case B2C_State102_X31DeactivatedD1Activated :
        case B2C_State105_AwaitingEstablishPendingRelease :
        case B2C_State108_B2WaitFrmrResp :
        case B2C_State110_InitialPendingAktEstablishRelease :
        case B2C_State115_B2AwaitingB3Establish :
        case B2C_State1_D2TeiUnassigned :
        case B2C_State2_D2AssignAwaitingTei :
        case B2C_State3_D2EstablishAwaitingTei :
        case B2C_State8_TimerRecovery :
        default :
#           if (! defined(NDEBUG))
            CA_PRINTF
            ( "[%x]B2_PPPoEReceiveCallback State=%s", B2Vc_ChanId,
              Md_B2State(B2Vc_State)
            );
#           endif /* (! defined(NDEBUG)) */
            assert(0);
            Mbuf_FREE(Paket);
            /* Switch Back zur alten Machine */
            B2M_RestoreOldMachine();
            return;
    }
    IrqRxInfo.RestByteLimitRx = 0;
    IrqRxInfo.NextRxAddress = NULL;
    IrqRxInfo.TotalRxLength = NULL;
    IrqRxInfo.RealRxLength = NULL;
    B3Handle = B3_RxIrqHandler
               ( B2Vc_ChanId, Mbuf_CPTR(Paket, 0), Mbuf_CLEN(Paket),
                 &CapiHandle, &HeaderStoredInLayer3, &IrqRxInfo,
                 (NCCI) B2Vc_Ncci
               );
    /* PPPoE-Paket nicht weiter benîtigt. */
    Mbuf_FREE(Paket);
    if (B3Handle != UNDEF_B3DATA)
    {
        B2Qu_ToLayerDl(DL_DATA_IND, B3Handle, UNDEF_B2DATA);
    }
    /* Switch Back zur alten Machine */
    B2M_RestoreOldMachine();
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void B2_PPPoEConnecting(void)
{
    PPPoE_INTERFACE          PPPoEConnectCallbacks;

    assert(B2Vc_PPPoEInitDone);
    /* Callbacks fÅr Connect */
    PPPoEConnectCallbacks.AC_suitable = B2C_PPPoENotDefined;
    PPPoEConnectCallbacks.connected = &B2_PPPoEConnectCallback;
    PPPoEConnectCallbacks.framereceived = &B2_PPPoEReceiveCallback;
    PPPoEConnectCallbacks.disconnected = &B2_PPPoEDisconnectCallback;
    PPPoEConnectCallbacks.get_ProductId = &B2_PPPoEProduktIdCallback;
    /* Warte darauf, dass PPPoE den Connect-Callback aufruft. */
    B2Vc_State = B2C_State5_AwaitingEstablishUa;
    /* PPPoE soll aufbauen */
    B2Vc_PPPoEConnectHandle = PPPoEConnect
                              ( (void *) B2Vc_ChanId, &PPPoEConnectCallbacks,
                                B2Vc_PPPoEServiceName, (void *) B2Vc_ChanId
                              );
    /* Hat der Aufbau nicht funktioniert ? */
    if (B2Vc_PPPoEConnectHandle < 0)
    {
        /* Message an Ebene 3 */
        MEM_SubFree(NULL, B2Vc_PPPoeDisconnectMessage);
        B2Vc_PPPoeDisconnectMessage = NULL;
        B2Qu_ToLayerDl(DL_RELEASE_IND, B2Vc_Ncci, 2);
        B2Vc_State = B2C_State4_Disconnect;
    }
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void B2_PPPoEPhAktInd(void)
{
    switch (B2Vc_State)
    {
        case B2C_State100_InitialPendingAktEstablish :
            B2_PPPoEInit();
            B2_PPPoEConnecting();
            return;
        case B2C_State101_InitialPendingAkt_X25ActD1Deact :
            B2_PPPoEInit();
            B2_TransparentPhAktInd();
            return;
        case B2C_State109_InitialPendingAktDeakt :
        case B2C_State4_Disconnect :
        case B2C_State7_Data :
        case B2C_State0_Initial :
        case B2C_State111_B2PendingDeakt :
        case B2C_State112_B2PendingDeaktAkt :
        case B2C_State113_B2PendingDeaktAktEstablish :
        case B2C_State6_AwaitingReleaseUa :
            B2_TransparentPhAktInd();
            return;
        case B2C_State110_InitialPendingAktEstablishRelease :
        case B2C_State102_X31DeactivatedD1Activated :
        case B2C_State1_D2TeiUnassigned :
        case B2C_State2_D2AssignAwaitingTei :
        case B2C_State3_D2EstablishAwaitingTei :
        case B2C_State5_AwaitingEstablishUa :
        case B2C_State105_AwaitingEstablishPendingRelease :
        case B2C_State8_TimerRecovery :
        case B2C_State115_B2AwaitingB3Establish :
        case B2C_State108_B2WaitFrmrResp :
        default :
#           if (! defined(NDEBUG))
            CA_PRINTF
            ( "[%x]B2_PPPoEPhAktInd State=%s", B2Vc_ChanId,
              Md_B2State(B2Vc_State)
            );
#           endif /* (! defined(NDEBUG)) */
            assert(0);
            return;
    }
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void B2_PPPoEDlEstablishReq(void)
{
    switch (B2Vc_State)
    {
        case B2C_State0_Initial :
        case B2C_State101_InitialPendingAkt_X25ActD1Deact :
        case B2C_State112_B2PendingDeaktAkt :
        case B2C_State100_InitialPendingAktEstablish :
        case B2C_State109_InitialPendingAktDeakt :
        case B2C_State111_B2PendingDeakt :
        case B2C_State113_B2PendingDeaktAktEstablish :
        case B2C_State6_AwaitingReleaseUa :
        case B2C_State7_Data :
        case B2C_State5_AwaitingEstablishUa :
            B2_TransparentDlEstablishReq();
            return;
        case B2C_State4_Disconnect :
            B2Vc_Ncci = B2Vc_Handle;
            B2_PPPoEConnecting();
            return;
        case B2C_State102_X31DeactivatedD1Activated :
        case B2C_State105_AwaitingEstablishPendingRelease :
        case B2C_State108_B2WaitFrmrResp :
        case B2C_State110_InitialPendingAktEstablishRelease :
        case B2C_State115_B2AwaitingB3Establish :
        case B2C_State1_D2TeiUnassigned :
        case B2C_State2_D2AssignAwaitingTei :
        case B2C_State3_D2EstablishAwaitingTei :
        case B2C_State8_TimerRecovery :
        default :
#           if (! defined(NDEBUG))
            CA_PRINTF
            ( "[%x]B2_PPPoEDlEstablishReq State=%s", B2Vc_ChanId,
              Md_B2State(B2Vc_State)
            );
#           endif /* (! defined(NDEBUG)) */
            assert(0);
            return;
    }
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void B2_PPPoEDlReleaseReq(void)
{
    switch (B2Vc_State)
    {
        case B2C_State5_AwaitingEstablishUa :
        case B2C_State7_Data :
            B2_PPPoEDoDisconnect();
            return;
        case B2C_State100_InitialPendingAktEstablish :
        case B2C_State113_B2PendingDeaktAktEstablish :
        case B2C_State0_Initial :
        case B2C_State101_InitialPendingAkt_X25ActD1Deact :
        case B2C_State109_InitialPendingAktDeakt :
        case B2C_State111_B2PendingDeakt :
        case B2C_State112_B2PendingDeaktAkt :
        case B2C_State4_Disconnect :
        case B2C_State6_AwaitingReleaseUa :
            B2_TransparentDlReleaseReq();
            return;
        case B2C_State102_X31DeactivatedD1Activated :
        case B2C_State105_AwaitingEstablishPendingRelease :
        case B2C_State108_B2WaitFrmrResp :
        case B2C_State110_InitialPendingAktEstablishRelease :
        case B2C_State115_B2AwaitingB3Establish :
        case B2C_State1_D2TeiUnassigned :
        case B2C_State2_D2AssignAwaitingTei :
        case B2C_State3_D2EstablishAwaitingTei :
        case B2C_State8_TimerRecovery :
        default :
#           if (! defined(NDEBUG))
            CA_PRINTF
            ( "[%x]B2_PPPoEDlReleaseReq State=%s", B2Vc_ChanId,
              Md_B2State(B2Vc_State)
            );
#           endif /* (! defined(NDEBUG)) */
            assert(0);
            return;
    }
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void B2_PPPoEPhDeaktInd(void)
{
    switch (B2Vc_State)
    {
        case B2C_State109_InitialPendingAktDeakt :
            B2_PPPoEDestroyListen(TRUE);
            B2Qu_ToLayerDl(DL_DEAKT_IND, 0, 0);
            B2_TransparentCheckPendingCrFreeReq();
            B2Vc_State = B2C_State0_Initial;
            break;
        case B2C_State111_B2PendingDeakt :
            B2_PPPoEDestroyListen(TRUE);
            B2_TransparentFinishPendingReleaseInd();
            B2Qu_ToLayerDl(DL_DEAKT_IND, 0, 0);
            B2_TransparentCheckPendingCrFreeReq();
            B2Vc_State = B2C_State0_Initial;
            break;
        case B2C_State101_InitialPendingAkt_X25ActD1Deact :
        case B2C_State4_Disconnect :
            B2_PPPoEDestroyListen(TRUE);
            B2_TransparentCheckPendingCrFreeReq();
            B2Vc_State = B2C_State0_Initial;
            break;
        case B2C_State5_AwaitingEstablishUa :
        case B2C_State6_AwaitingReleaseUa :
        case B2C_State7_Data :
            B2_PPPoEExitToState4();
            /* Weiter mit <B2C_State100_InitialPendingAktEstablish> */
        case B2C_State100_InitialPendingAktEstablish :
            B2_PPPoEDestroyListen(TRUE);
            MEM_SubFree(NULL, B2Vc_PPPoeDisconnectMessage);
            B2Vc_PPPoeDisconnectMessage = NULL;
            B2Qu_ToLayerDl(DL_RELEASE_IND, B2Vc_Ncci, B2Vc_Handle);
            B2Vc_State = B2C_State0_Initial;
            break;
        case B2C_State112_B2PendingDeaktAkt :
            B2_PPPoEDestroyListen(TRUE);
            B2_TransparentFinishPendingReleaseInd();
            B2Qu_ToLayerDl(DL_DEAKT_IND, 0, 0);
            B2_PPPoEExitToState4();
            B2_TransparentCheckPendingCrFreeReq();
            B2Co_ProtocolActivate
            (B2Vc_ChanId, (_cap20_proto *) B2Vc_AktReqParam1);
            /* Durch <B2Co_ProtocolActivate> jetzt evtl X.75 */
            B2Qu_ToLayer1(PH_AKT_REQ, B2Vc_AktReqParam1, 0);
            B2Vc_Ncci = B3_NCCI_NOT_ALLOCATED;
            B2Vc_AktReqParam1 = 0;
            B2Vc_State = B2C_State101_InitialPendingAkt_X25ActD1Deact;
            break;
        case B2C_State113_B2PendingDeaktAktEstablish :
            B2_PPPoEDestroyListen(TRUE);
            B2_TransparentFinishPendingReleaseInd();
            B2Qu_ToLayerDl(DL_DEAKT_IND, 0, 0);
            B2_PPPoEExitToState4();
            B2_TransparentCheckPendingCrFreeReq();
            B2Co_ProtocolActivate
            (B2Vc_ChanId, (_cap20_proto *) B2Vc_AktReqParam1);
            /* Durch <B2Co_ProtocolActivate> jetzt evtl X.75 */
            B2Qu_ToLayer1(PH_AKT_REQ, B2Vc_AktReqParam1, 0);
            B2Vc_AktReqParam1 = 0;
            B2Vc_Ncci = B3_NCCI_NOT_ALLOCATED;
            B2Vc_State = B2C_State100_InitialPendingAktEstablish;
            break;
        case B2C_State0_Initial :
#           if ! defined(NDEBUG)
            CA_PRINTF( "[%x]:Tab(DeaktI)@%s:%s(%d)", B2Vc_ChanId,
                       Md_B2State(B2Vc_State), __FILE__, __LINE__
                     );
#           endif /* ! defined(NDEBUG) */
            return;
        case B2C_State102_X31DeactivatedD1Activated :
        case B2C_State105_AwaitingEstablishPendingRelease :
        case B2C_State108_B2WaitFrmrResp :
        case B2C_State110_InitialPendingAktEstablishRelease :
        case B2C_State115_B2AwaitingB3Establish :
        case B2C_State1_D2TeiUnassigned :
        case B2C_State2_D2AssignAwaitingTei :
        case B2C_State3_D2EstablishAwaitingTei :
        case B2C_State8_TimerRecovery :
        default :
#           if (! defined(NDEBUG))
            CA_PRINTF
            ( "[%x]B2_PPPoEPhDeaktInd State=%s", B2Vc_ChanId,
              Md_B2State(B2Vc_State)
            );
#           endif /* (! defined(NDEBUG)) */
            assert(0);
            return;
    }
#   if defined (C_PASSIV)
    E1B_FlushTxRx(B2Vc_ChanId);
#   endif
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void B2_PPPoEDlDeaktReq(void)
{
    if (B2Vc_Ncci == B3_NCCI_NOT_ALLOCATED)
    {
        /* Param1 enthÑlt den Ncci */
        B2Vc_Ncci = B2Vc_Handle;
    }
    #if (! defined(NDEBUG))
    else
    {
        info(B2Vc_Ncci == B2Vc_Handle);
    }
    #endif /* (! defined(NDEBUG)) */
    switch (B2Vc_State)
    {
        case B2C_State100_InitialPendingAktEstablish :
            B2_PPPoEDestroyListen(FALSE);
            B2Qu_ToLayer1(PH_DEAKT_REQ, B2Vc_Handle, 0);
            MEM_SubFree(NULL, B2Vc_PPPoeDisconnectMessage);
            B2Vc_PPPoeDisconnectMessage = NULL;
            B2Qu_ToLayerDl(DL_RELEASE_IND, B2Vc_Ncci, 1);
            B2Vc_State = B2C_State109_InitialPendingAktDeakt;
            return;
        case B2C_State101_InitialPendingAkt_X25ActD1Deact :
            B2_PPPoEDestroyListen(FALSE);
            B2Qu_ToLayer1(PH_DEAKT_REQ, B2Vc_Handle, 0);
            B2Vc_State = B2C_State109_InitialPendingAktDeakt;
            return;
        case B2C_State112_B2PendingDeaktAkt :
            B2_PPPoEDestroyListen(FALSE);
            B2_TransparentCheckPendingCrFreeReq();
            B2Vc_State = B2C_State111_B2PendingDeakt;
            return;
        case B2C_State7_Data :
#           if defined(C_PASSIV)
            E1B_FlushTxRx(B2Vc_ChanId);
#           endif
            /* kein break, weiter mit <B2C_State6_AwaitingReleaseUa> */
        case B2C_State6_AwaitingReleaseUa :
            B2_PPPoEExitToState4();
            B2_PPPoEDestroyListen(FALSE);
            B2Qu_ToLayer1(PH_DEAKT_REQ, B2Vc_Handle, 0);
            MEM_SubFree(NULL, B2Vc_PPPoeDisconnectMessage);
            B2Vc_PPPoeDisconnectMessage = NULL;
            B2_TransparentSetPendingReleaseIndInfo(1);
            B2Vc_State = B2C_State111_B2PendingDeakt;
            return;
        case B2C_State113_B2PendingDeaktAktEstablish :
            B2_PPPoEDestroyListen(FALSE);
            MEM_SubFree(NULL, B2Vc_PPPoeDisconnectMessage);
            B2Vc_PPPoeDisconnectMessage = NULL;
            B2Vc_State = B2C_State111_B2PendingDeakt;
            B2_TransparentSetPendingReleaseIndInfo(1);
            return;
        case B2C_State4_Disconnect :
            B2_PPPoEExitToState4();
            B2_PPPoEDestroyListen(FALSE);
            if (! B2Vc_Initiator)
            {
                /* BKanal vom Peer aufgebaut */
                MEM_SubFree(NULL, B2Vc_PPPoeDisconnectMessage);
                B2Vc_PPPoeDisconnectMessage = NULL;
                B2_TransparentSetPendingReleaseIndInfo(B2Vc_Handle);
            }
            assert(ChM_IsBChan(B2Vc_ChanId));
            B2Qu_ToLayer1(PH_DEAKT_REQ, B2Vc_Handle, 0);
            B2Vc_State = B2C_State111_B2PendingDeakt;
            return;
        case B2C_State5_AwaitingEstablishUa :
            B2_PPPoEExitToState4();
            /* Weiter mit <B2C_State0_Initial> */
        case B2C_State0_Initial :
            assert(ChM_IsBChan(B2Vc_ChanId));
            B2Vc_State = B2C_State0_Initial;
            B2Qu_ToLayerDl(DL_DEAKT_IND, 0, 0);
            return;
        case B2C_State109_InitialPendingAktDeakt :
        case B2C_State111_B2PendingDeakt :
#           if ! defined(NDEBUG)
            CA_PRINTF( "[%x]:Tab(DeaktR)@%s:%s(%d)", B2Vc_ChanId,
                       Md_B2State(B2Vc_State), __FILE__, __LINE__
                     );
#           endif /* ! defined(NDEBUG) */
            return;
        case B2C_State110_InitialPendingAktEstablishRelease :
        case B2C_State102_X31DeactivatedD1Activated :
        case B2C_State1_D2TeiUnassigned :
        case B2C_State2_D2AssignAwaitingTei :
        case B2C_State3_D2EstablishAwaitingTei :
        case B2C_State105_AwaitingEstablishPendingRelease :
        case B2C_State8_TimerRecovery :
        case B2C_State115_B2AwaitingB3Establish :
        case B2C_State108_B2WaitFrmrResp :
        default :
            B2Qu_ToLayerDl(DL_DEAKT_IND, 0, 0);
#           if (! defined(NDEBUG))
            CA_PRINTF
            ( "[%x]B2_PPPoEDlDeaktReq State=%s", B2Vc_ChanId,
              Md_B2State(B2Vc_State)
            );
#           endif /* (! defined(NDEBUG)) */
            assert(0);
            return;
    }
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void B2_PPPoEDlDataReq(void)
{
    MBUF                     *Paket;
    E1_TXDATA                IrqTxInfo;
    B2TTx_PendingFrames      *B2Tx_FrameInfo;

    switch (B2Vc_State)
    {
        case B2C_State7_Data :
            assert(! B2Vr_ResetReqWait);
            break;
        case B2C_State0_Initial :
        case B2C_State100_InitialPendingAktEstablish :
        case B2C_State101_InitialPendingAkt_X25ActD1Deact :
        case B2C_State109_InitialPendingAktDeakt :
        case B2C_State111_B2PendingDeakt :
        case B2C_State112_B2PendingDeaktAkt :
        case B2C_State113_B2PendingDeaktAktEstablish :
        case B2C_State4_Disconnect :
        case B2C_State6_AwaitingReleaseUa :
        case B2C_State5_AwaitingEstablishUa :
            assert(! B2Vr_ResetReqWait);
            B2Qu_ToLayerDl(DL_INVAL_DATA_CONF, B2Vc_Handle, B2Vc_Param2);
            return;
        case B2C_State102_X31DeactivatedD1Activated :
        case B2C_State105_AwaitingEstablishPendingRelease :
        case B2C_State108_B2WaitFrmrResp :
        case B2C_State110_InitialPendingAktEstablishRelease :
        case B2C_State115_B2AwaitingB3Establish :
        case B2C_State1_D2TeiUnassigned :
        case B2C_State2_D2AssignAwaitingTei :
        case B2C_State3_D2EstablishAwaitingTei :
        case B2C_State8_TimerRecovery :
        default :
#           if (! defined(NDEBUG))
            CA_PRINTF
            ( "[%x]B2_PPPoEDlDataReq State=%s", B2Vc_ChanId,
              Md_B2State(B2Vc_State)
            );
#           endif /* (! defined(NDEBUG)) */
            assert(0);
            return;
    }
    B2Tx_FrameInfo = B2Re_MallocOrConfListe(&B2VrTx_AllocList);
    assert(B2Tx_FrameInfo != NULL);
    if (B2Tx_FrameInfo == NULL)
    {
        /* Kein Speicher mehr frei. */
        B2Qu_ToLayerDl(DL_INVAL_DATA_CONF, B2Vc_Handle, B2Vc_Param2);
        return;
    }
    /* Merken des Handles fÅr die Confirmation */
    B2VTx_UpLayerHandle = B2Vc_Handle;
    B2VTx_UpLayerParam2 = B2Vc_Param2;
    EnterCritical();
    B3_TxIrqHandler(B2Vc_ChanId, B2VTx_UpLayerHandle, &IrqTxInfo[1]);
    LeaveCritical();
    assert(IrqTxInfo[1].Bufferlen == 0);
    Paket = Mbuf_MALLOC(IrqTxInfo[2].Bufferlen);
    if (Paket == NULL)
    {
        Liste_Append(&B2VrTx_AllocList, B2Tx_FrameInfo);
        B2Qu_ToLayerDl(DL_INVAL_DATA_CONF, B2Vc_Handle, B2Vc_Param2);
        return;
    }
    memcpy(Mbuf_CPTR(Paket, 0), IrqTxInfo[2].pBuffer, IrqTxInfo[2].Bufferlen);
    /* Dieses Frame ist im Zugriff von PPPoE. */
    Liste_Append(&B2VrTx_PPPoEAccessList, B2Tx_FrameInfo);
    if ( PPPoESend(B2Vc_PPPoEConnectHandle, Paket, (void *) B2Tx_FrameInfo)
         != 0
       )
    {
        /* PPPoE-Frame schon von PPPoESend im Fehlerfalle freigegeben */
        B2_PPPoEDoDisconnect();
    }
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void B2_PPPoEPhDataConf(void)
{
    B2TTx_PendingFrames      *B2Tx_FrameInfo;

    switch (B2Vc_State)
    {
        case B2C_State5_AwaitingEstablishUa :
            assert(! B2Vr_ResetReqWait);
            break;
        case B2C_State6_AwaitingReleaseUa :
        case B2C_State7_Data :
            break;
        case B2C_State0_Initial :
        case B2C_State100_InitialPendingAktEstablish :
        case B2C_State101_InitialPendingAkt_X25ActD1Deact :
        case B2C_State109_InitialPendingAktDeakt :
        case B2C_State111_B2PendingDeakt :
        case B2C_State112_B2PendingDeaktAkt :
        case B2C_State113_B2PendingDeaktAktEstablish :
        case B2C_State4_Disconnect :
            assert(! B2Vr_ResetReqWait);
            return;
        case B2C_State102_X31DeactivatedD1Activated :
        case B2C_State105_AwaitingEstablishPendingRelease :
        case B2C_State108_B2WaitFrmrResp :
        case B2C_State110_InitialPendingAktEstablishRelease :
        case B2C_State115_B2AwaitingB3Establish :
        case B2C_State1_D2TeiUnassigned :
        case B2C_State2_D2AssignAwaitingTei :
        case B2C_State3_D2EstablishAwaitingTei :
        case B2C_State8_TimerRecovery :
        default :
#           if (! defined(NDEBUG))
            CA_PRINTF
            ( "[%x]B2_PPPoEPhDataConf State=%s", B2Vc_ChanId,
              Md_B2State(B2Vc_State)
            );
#           endif /* (! defined(NDEBUG)) */
            assert(0);
            return;
    }
    /* Selektiere das erste zu sendene Frame */
    B2Tx_FrameInfo = (B2TTx_PendingFrames *)
                     Liste_SelectFirst(B2VrTx_PendingConf);
    if (B2Tx_FrameInfo == NULL)
    {
#       if (! defined(NDEBUG))
        CA_PRINTF
        ( "[%x]B2_PPPoEPhDataConf: Kein Tx-Frame! State=%s ResetWaiting=%x",
          B2Vc_ChanId, Md_B2State(B2Vc_State), B2Vr_ResetReqWait
        );
#       endif /* (! defined(NDEBUG)) */
        if (B2Vr_ResetReqWait)
        {
            B2Tx_CheckResetCondition();
        }
        return;
    }
    if (B2Tx_FrameInfo != QUEUE_Param2Ptr(B2Vc_Handle))
    {
        if (B2Vc_State == B2C_State6_AwaitingReleaseUa)
        {
            /* Die Liste wurde freigegeben, PPPoE hat "Disc"-Frame gesendet */
            return;
        }
        assert(0);
        (void) Liste_RemoveFirst(&B2VrTx_PendingConf);
        /* PPPoE-Buffer freigeben */
        Mbuf_FREE(B2VTx_PPPoEPaket);
        /* Ursprung des Frames in Ebene 3 aufwÑrts ? */
        if (B2VTx_UpLayerHandle != UNDEF_B3DATA)
        {
            B2Qu_ToLayerDl
            ( DL_INVAL_DATA_CONF, B2VTx_UpLayerHandle,
              B2VTx_UpLayerParam2
            );
        }
        Liste_Append(&B2VrTx_AllocList, B2Tx_FrameInfo);
        B2_PPPoEDoDisconnect();
        return;
    }
    (void) Liste_RemoveFirst(&B2VrTx_PendingConf);
    /* PPPoE-Buffer freigeben */
    Mbuf_FREE(B2VTx_PPPoEPaket);
    if (B2VTx_UpLayerHandle != UNDEF_B3DATA)
    {
        B2Qu_ToLayerDl
        (DL_DATA_CONF, B2VTx_UpLayerHandle, B2VTx_UpLayerParam2);
    }
    /* Merke Frame in der Tx-PendingConfirmation-Liste */
    Liste_Append(&B2VrTx_AllocList, B2Tx_FrameInfo);
    if (B2Vr_ResetReqWait)
    {
        B2Tx_CheckResetCondition();
    }
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void B2_PPPoEPhDataInd(void)
{
    B2TRx_X75Buffer          *B2Rx_CurrentBuffer;
    MBUF                     *PPPoePaket;

    B2MRx_Layer1HandleKonvert(B2Vc_Handle);
    switch (B2Vc_State)
    {
        case B2C_State6_AwaitingReleaseUa :
        case B2C_State7_Data :
        case B2C_State5_AwaitingEstablishUa :
            break;
        case B2C_State0_Initial :
        case B2C_State100_InitialPendingAktEstablish :
        case B2C_State101_InitialPendingAkt_X25ActD1Deact :
        case B2C_State109_InitialPendingAktDeakt :
        case B2C_State111_B2PendingDeakt :
        case B2C_State112_B2PendingDeaktAkt :
        case B2C_State113_B2PendingDeaktAktEstablish :
        case B2C_State4_Disconnect :
            return;
        case B2C_State102_X31DeactivatedD1Activated :
        case B2C_State105_AwaitingEstablishPendingRelease :
        case B2C_State108_B2WaitFrmrResp :
        case B2C_State110_InitialPendingAktEstablishRelease :
        case B2C_State115_B2AwaitingB3Establish :
        case B2C_State1_D2TeiUnassigned :
        case B2C_State2_D2AssignAwaitingTei :
        case B2C_State3_D2EstablishAwaitingTei :
        case B2C_State8_TimerRecovery :
        default :
#           if (! defined(NDEBUG))
            CA_PRINTF
            ( "[%x]B2_PPPoEPhDataInd State=%s", B2Vc_ChanId,
              Md_B2State(B2Vc_State)
            );
#           endif /* (! defined(NDEBUG)) */
            assert(0);
            return;
    }
    assert(B2Rx_IsUsedHandle(B2Vc_Handle));
    B2MRx_SelectCurrBuffer(B2Vc_Handle);
    /* In <B2VcRx_CurrBufferFrame> steht die PPPoE-Adresse */
    assert(B2VcRx_CurrBufferFrame != NULL);
    /* Falls Callback von PPPoE Free aufruft, muﬂ meine Referenz weg sein. */
    PPPoePaket = (MBUF *) B2VcRx_CurrBufferFrame;
    /* Eigene Ressourcen freigegen. */
    B2Rx_FreeBufferToIrqAccess(B2Vc_Handle);
    if (PPPoEReceive((void *)B2Vc_ChanId, PPPoePaket) != 0)
    {
        /* PPPoE-Frame schon von PPPoEReceive im Fehlerfalle freigegeben */
        B2_PPPoEDoDisconnect();
    }
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void B2_PPPoEDlInvalDataInd(void)
{
    B2TRx_X75Buffer          *B2Rx_CurrentBuffer;

    switch (B2Vc_State)
    {
        case B2C_State6_AwaitingReleaseUa :
        case B2C_State7_Data :
        case B2C_State5_AwaitingEstablishUa :
            assert(B2Rx_IsUsedHandle(B2Vc_Handle));
            B2MRx_SelectCurrBuffer(B2Vc_Handle);
            /* In <B2VcRx_CurrBufferFrame> steht die PPPoE-Adresse */
            assert(B2VcRx_CurrBufferFrame != NULL);
            Mbuf_FREE((MBUF *) B2VcRx_CurrBufferFrame);
            /* Eigene Ressourcen freigegen. */
            B2Rx_FreeBufferToIrqAccess(B2Vc_Handle);
            return;
        case B2C_State0_Initial :
        case B2C_State100_InitialPendingAktEstablish :
        case B2C_State101_InitialPendingAkt_X25ActD1Deact :
        case B2C_State109_InitialPendingAktDeakt :
        case B2C_State111_B2PendingDeakt :
        case B2C_State112_B2PendingDeaktAkt :
        case B2C_State113_B2PendingDeaktAktEstablish :
        case B2C_State4_Disconnect :
            return;
        case B2C_State102_X31DeactivatedD1Activated :
        case B2C_State105_AwaitingEstablishPendingRelease :
        case B2C_State108_B2WaitFrmrResp :
        case B2C_State110_InitialPendingAktEstablishRelease :
        case B2C_State115_B2AwaitingB3Establish :
        case B2C_State1_D2TeiUnassigned :
        case B2C_State2_D2AssignAwaitingTei :
        case B2C_State3_D2EstablishAwaitingTei :
        case B2C_State8_TimerRecovery :
        default :
#           if (! defined(NDEBUG))
            CA_PRINTF
            ( "[%x]B2_PPPoEDlInvalDataInd State=%s", B2Vc_ChanId,
              Md_B2State(B2Vc_State)
            );
#           endif /* (! defined(NDEBUG)) */
            assert(0);
            return;
    }
}
/*-------------------------------------------------------------------------*\
 * Message wird ignoriert.
\*-------------------------------------------------------------------------*/
static void B2_PPPoEDlReadyReq(void)
{
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void B2_PPPoEDlResetReq(void)
{
    switch (B2Vc_State)
    {
        case B2C_State7_Data :
            assert(! B2Vr_ResetReqWait);
            B2Tx_StartResetCondition();
            return;
        case B2C_State0_Initial :
        case B2C_State100_InitialPendingAktEstablish :
        case B2C_State101_InitialPendingAkt_X25ActD1Deact :
        case B2C_State109_InitialPendingAktDeakt :
        case B2C_State111_B2PendingDeakt :
        case B2C_State112_B2PendingDeaktAkt :
        case B2C_State113_B2PendingDeaktAktEstablish :
        case B2C_State4_Disconnect :
        case B2C_State6_AwaitingReleaseUa :
        case B2C_State5_AwaitingEstablishUa :
        case B2C_State102_X31DeactivatedD1Activated :
        case B2C_State105_AwaitingEstablishPendingRelease :
        case B2C_State108_B2WaitFrmrResp :
        case B2C_State110_InitialPendingAktEstablishRelease :
        case B2C_State115_B2AwaitingB3Establish :
        case B2C_State1_D2TeiUnassigned :
        case B2C_State2_D2AssignAwaitingTei :
        case B2C_State3_D2EstablishAwaitingTei :
        case B2C_State8_TimerRecovery :
        default :
#           if (! defined(NDEBUG))
            CA_PRINTF
            ( "[%x]B2_PPPoEDlResetReq State=%s", B2Vc_ChanId,
              Md_B2State(B2Vc_State)
            );
#           endif /* (! defined(NDEBUG)) */
            assert(0);
            return;
    }
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
B2T_Dispatcher               B2_PPPoEDispatcherTable[]
                             = {
                                 {DL_DATA_REQ, B2_PPPoEDlDataReq},
                                 {PH_DATA_CONF, B2_PPPoEPhDataConf},
                                 {PH_DATA_IND, B2_PPPoEPhDataInd},
                                 {DL_READY_REQ, B2_PPPoEDlReadyReq},
                                 {PH_INVAL_DATA_IND, B2_PPPoEDlInvalDataInd},
                                 {DL_AKT_REQ, B2_TransparentDlAktReq},
                                 {PH_AKT_IND, B2_PPPoEPhAktInd},
                                 {DL_ESTABLISH_REQ, B2_PPPoEDlEstablishReq},
                                 {DL_DEAKT_REQ, B2_PPPoEDlDeaktReq},
                                 {PH_DEAKT_IND, B2_PPPoEPhDeaktInd},
                                 {DL_RELEASE_REQ, B2_PPPoEDlReleaseReq},
                                 {DL_RESET_REQ, B2_PPPoEDlResetReq},
                                 {DL_CR_FREE_REQ, B2_TransparentDlCrFreeReq},
                                 {MSG_FKT_NOP, NULL}
                               };
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#else /* defined(PPPoEther) */
extern int B2_PPPoENurFuerDenCompiler;
int B2_PPPoENurFuerDenCompiler = 0;
#endif /* defined(PPPoEther) */
