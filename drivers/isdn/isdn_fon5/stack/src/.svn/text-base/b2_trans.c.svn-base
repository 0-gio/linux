/*---------------------------------------------------------------------------*\
 * Modul : b2_trans.c created at Wed 24-Jul-1996 17:04:01 by Diego
 *
 * $Id: b2_trans.c 1.64 2004/12/20 14:08:24Z MPlein Exp $
 *
 * $Log: b2_trans.c $
 * Revision 1.64  2004/12/20 14:08:24Z  MPlein
 * -MP: Kosmetik
 * Revision 1.63  2004/12/14 15:24:15Z  strevisany
 * Revision 1.62  2004/10/07 10:49:57Z  NPansch
 * -MP: Info erweitert
 * Revision 1.61  2004/08/18 14:54:19Z  NPansch
 * -MP: Freigabe Capi-ProtoStruct bei DlDeaktReq bei DOverB
 * Revision 1.60  2004/08/18 13:26:27Z  NPansch
 * -MP: RELEASE_IND nach DL_DEAKT_REQ im State 7=Data
 * Revision 1.59  2004/08/18 10:03:21Z  NPansch
 * -MP: Statetabelle DOverB f¸r DL_RELEASE_REQ State=Data
 * -MP: ge‰ndert.
 * Revision 1.58  2004/08/11 08:26:51Z  MPlein
 * -MP: Eigene Statetabelle f¸r DOverBChan statt Transparenttabelle
 * Revision 1.57  2004/08/11 06:11:24Z  MPlein
 * -MP: Kosmetik bei Einr¸ckung
 * Revision 1.56  2004/08/04 13:02:10Z  MPlein
 * -MP: X31 geht nach PhAktInd in State 101 = X31Activ&D1Deactiv
 * -MP: Das folgende CR_FREE_REQ wird aber als Pending gemerkt,
 * -MP: und bleibt dort h‰ngen! Richtig ist: Sofort beantworten.
 * Revision 1.55  2004/08/04 11:38:08Z  MPlein
 * -MP: B2State101* umbenannt - in X31 andere Bedeutung als sonst
 * Revision 1.54  2004/07/30 14:21:10Z  NPansch
 * - NP/MP: DeaktReq und ReleaseReq in DOverB lokal
 * Revision 1.53  2004/07/14 17:52:34Z  NPansch
 * - MP: D-X75 nach B-Transparent
 * Revision 1.52  2004/07/14 16:08:35Z  strevisany
 * - Fehlende Defines
 * Revision 1.51  2004/07/14 11:36:40Z  NPansch
 * - NP/MP: DlAktReq bei DOverB nicht an Ebene1
 * Revision 1.50  2004/06/02 08:00:24Z  MPlein
 * -MP: DTRANSP_OVER_B
 * Revision 1.49  2003/10/21 09:56:59Z  Mplein
 * -MP: Kommentarproblem mit Stern und Schr‰gstrich :-)
 * Revision 1.48  2003/10/21 09:48:06Z  Mplein
 * -MP: Reinit-Part vergessen zu reseten. Problem war, altes
 * -MP:  ResetB3Ind kam nach DisconnectB3* und ConnectB3Req.
 * -MP: Ausserdem Abbaulisten in anderer Reihenfolge Confirmieren
 * Revision 1.47  2003/07/31 12:49:03Z  Mplein
 * -MP: DL_RELEASE_IND bei DL_DEAKT-IND
 * -MP: erst wenn PH_DEAKT_IND. Dadurch kˆnnen PH_DATA_IND
 * -MP: welche in der Queue zur B2 sind noch bearbeitet werden.
 * -MP: Aufgefallen im AP, Fax. DCN-Frame fehlte.
 * Revision 1.46  2003/03/18 14:57:35Z  Mplein
 * -MP: DLDeaktReq in B3 mit aktuellen Ncci (B3_GetNcci)
 *      B2 setzt Ncci=NO_NCCI bei DlAktReq. (Betrifft: jede Karte)
 *      Problem war: T1, passiv (Mail mit Hr. Klein/Syborg.de)
 *      Aufbau 30 Kan‰le
 *      Abbau 30 Kan‰le
 *         bevor ConnectB3ActiveResp mit DlEstablishReq(Ncci) in B2
 *      Noch kein Ncci in B2 bekannt, aber ReleaseInd(BadNcci)->B3
 * Revision 1.45  2003/03/18 14:51:28Z  Mplein
 * -MP: DLDeaktReq in B3 mit aktuellen Ncci (B3_GetNcci)
 *     B2 setzt Ncci=NO_NCCI bei DlAktReq.
 *     Problem war: T1
 *     30 Kan‰le incoming Aufbau
 * Abbau
 * Revision 1.44  2003/03/03 09:42:41Z  NPansch
 * - NP/MP: CR_FREE_REQ in ung¸ltigen States beantworten
 * Revision 1.43  2003/02/13 14:59:04Z  Mplein
 * -MP: Cr_Free_Ind wird verzˆgert bis E1 best‰tigt
 * Revision 1.42  2002/01/17 12:13:34Z  mplein
 * -MP: Kosmetik
 * Revision 1.41  2001/08/30 16:17:09Z  Strevisany
 * - ST: Anpassung ARM/Aladin3
 * Revision 1.40  2001/05/14 12:01:29Z  mplein
 * -MP: Kosmetik
 * Revision 1.39  2001/05/08 15:36:46Z  mplein
 * -MP/HJO: PPPoE auf Kanal 0
 * Revision 1.38  2000/08/24 08:09:40Z  HJOrtmann
 * - HJO/MP: Bugfix B3 verzˆgertes Aktivieren
 * Revision 1.37  2000/08/11 10:51:04Z  HJOrtmann
 * - HJO/MP: DL_DEAKT_IND eingef¸hrt
 * Revision 1.36  2000/07/10 14:22:34Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.35  1999/11/17 13:16:20Z  HJOrtmann
 * - HJO/MP: bei pending AKT_REQs Protokoll richtig umschalten (T1)
 * Revision 1.34  1999/10/04 12:54:24Z  HJOrtmann
 * - HJO: NCCI Parameter mit ¸bergeben
 * Revision 1.33  1999/09/06 13:10:41Z  HJOrtmann
 * - HJO/MP: Parameter E3->E2->E3 (f¸r NCCI/sp‰ter PLCI),
 *            DATA_ Messages mit Connection Identifier
 * Revision 1.32  1999/05/04 13:19:53  HJOrtmann
 * - HJO/MP: - C4 ƒnderungen, d.h. Unterst¸tzung mehrerer
 *             Interfaces (D_MAX_CHANNEL)
 *           - D2_NO_LAPD f¸r GSM Unterst¸tzung
 * Revision 1.31  1999/03/30 11:21:28  HJOrtmann
 * - HJO/MP: AutoFrame jetzt auch mit V.42bis Compression
 * Revision 1.30  1999/03/02 13:02:00  HJOrtmann
 * - HJO: verst‰rkte Compilerunabh‰ngigkeit; Warnungen reduziert
 * Revision 1.29  1998/12/09 16:02:30  HJOrtmann
 * - HJO/MP: DL_RESET_REQ/IND bearbeiten
 * Revision 1.28  1998/08/10 14:48:26  HJOrtmann
 * - HJO: B2 Statemaschine ge‰ndert:
 *        mehrfaches DL_AKT_REQ bearbeiten und ev. Freigabe
 * Revision 1.27  1998/07/24 10:43:51  HJOrtmann
 * - HJO/KL: Tabellenfehler korrigiert (bei noch nicht aufgebautem
 *           BKanal und incomming call muﬂ ein RELEASE_IND ge-
 *           sendet werden
 * Revision 1.26  1998/05/26 15:31:37  HJOrtmann
 * - MPlein: im State 6 PH_DEAKT_REQ an Ebene1 weiterleiten
 * Revision 1.25  1998/04/08 11:53:41  HJOrtmann
 * - MP: Statusmaschine B2 korrigiert
 * Revision 1.24  1998/03/31 13:03:06  HJOrtmann
 * - MP: mehrfache Protokollumschaltung (B2/B1) mˆglich.
 *       ACHTUNG: PH_AKT_REQ(NULL) mˆglich !!!
 * Revision 1.23  1998/02/23 09:18:58  HJOrtmann
 * - HJO/MP: AKT_REQ Parameter beachten
 * Revision 1.22  1998/01/16 15:24:43  HJOrtmann
 * - MP: neue E2 (Statusmaschinen), neue Ressourcefreigabe (kein READY_IND mehr)
 * Revision 1.21  1997/05/29 07:30:05  HJOrtmann
 * - HJO: PH_DATA_REQ Param2: Anzahl der REQs
 * Revision 1.20  1997/01/30 14:59:48  HJORTMANN
 * - HJO: énderung wg. unterschiedlicher Memorymodelle (first try)
 * Revision 1.19  1997/01/23 13:58:47  HJORTMANN
 * - HJO/MP: D-Kanal Abbau bei Warten auf CONNECT_B3_RESP behandeln
 *           (State Diagram modifiziert)
 * Revision 1.18  1996/11/07 18:04:17  HJORTMANN
 * - HJO: eine Klammer zuviel gelîscht
 * Revision 1.17  1996/11/07 17:59:21  HJORTMANN
 * - HJO: CheckConfirmation nicht mehr benîtigt
 * Revision 1.16  1996/11/04 12:54:38  HJORTMANN
 * - HJO: CheckConfirmation wg. StarvationProblem
 * Revision 1.15  1996/10/29 10:15:01  HJORTMANN
 * - énderung Testausgaben
 * Revision 1.14  1996/10/28 15:58:41  HJORTMANN
 * - HJO: Testausgaben verfeinert
 * Revision 1.13  1996/10/28 10:54:44  HJORTMANN
 * - HJO/MP: PH_AKT_REQ nur einmal
 * Revision 1.12  1996/10/24 16:22:34  HJORTMANN
 * - HJO: Testumgebung TimeoutÅberwachung abschaltbar
 * Revision 1.11  1996/10/24 12:24:22  HJORTMANN
 * - HJO: AKT_REQ im B-Kanal mit ParameterÅbergabe
 * Revision 1.10  1996/10/18 14:31:49  HJORTMANN
 * - HJO/MP: Messages Åberarbeitet
 * Revision 1.9  1996/10/17 18:21:59  HJORTMANN
 * - HJO/MP: Testausgaben ergÑnzt
 * Revision 1.8  1996/10/16 11:58:01  HJORTMANN
 * - HJO: Testausgaben hinzugefÅgt
 * Revision 1.7  1996/10/07 12:16:32  HJORTMANN
 * - HJO/MP: B1/2 32bit Handles==Adressen, kein MEM_SubOffset...
 * Revision 1.6  1996/09/27 10:44:19  HJORTMANN
 * - HJO/MP: Umstellen auf 32bit Queue Operationen
 * Revision 1.5  1996/09/09 15:08:56  HJORTMANN
 *  -HJO: Warninglevel auch fÅr DEBUG Version
 * Revision 1.4  1996/07/30 15:37:29  DFRIEDEL
 * - Diego: Freigeben der Sendelisten im TransparentHandler fÅr DEAKT_REQ
 *          E1B_Flush im B2_DeactivateLayer1
 * Revision 1.3  1996/07/30 12:34:17  DFRIEDEL
 * - Diego: E1B_Flush bei Abbau fÅr passive Karten aufrufen, damit die E1
 *          keine Daten der Applikation nach der DisconnectB3Ind benutzt
 * Revision 1.2  1996/07/29 11:40:22  HJORTMANN
 * - HJO: DTMF Erweiterung
 * Revision 1.1  1996/07/24 17:46:34  DFRIEDEL
 * Initial revision
\*---------------------------------------------------------------------------*/
#include "basetype.h"
#if (! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B)
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#include "b2_queue.h"
#include "messages.h"
#include "b2_reset.h"
#include "mdebug.h"
#include "critical.h"
#include "e1.h"
#include "debug.h"
#include "b2_tx.h"
#include "mem_sub.h"
#include "b3_data.h"
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void B2_TransparentPhAktInd(void)
{
    switch (B2Vc_State)
    {
        case B2C_State101_InitialPendingAkt_X25ActD1Deact :
#           if defined(DTRANSP_OVER_B)
            if (ChM_IsDOverBChan(B2Vc_ChanId))
            {
                B2Vc_State = B2C_State4_Disconnect;
                return;
            }
#           endif /* defined(DTRANSP_OVER_B) */
            if (! B2Vc_Initiator)
            {
                /* Wurde BKanal vom Peer aufgebaut ? */
                B2Qu_ToLayerDl(DL_AKT_IND, B2Vc_Handle, 0);
            }
            B2Vc_State = B2C_State4_Disconnect;
            return;
        case B2C_State100_InitialPendingAktEstablish :
            B2Qu_ToLayerDl(DL_ESTABLISH_IND, B2Vc_Ncci, 0);
            B2Vc_State = B2C_State7_Data;
            return;
        case B2C_State109_InitialPendingAktDeakt :
            B2Vc_State = B2C_State111_B2PendingDeakt;
            return;
        case B2C_State4_Disconnect :
        case B2C_State7_Data :
            return;
        case B2C_State0_Initial :
#           if defined(DTRANSP_OVER_B)
            if (ChM_IsDOverBChan(B2Vc_ChanId))
            {
                B2Vc_State = B2C_State102_X31DeactivatedD1Activated;
                return;
            }
#           endif /* defined(DTRANSP_OVER_B) */
#           if defined(D2_NO_LAPD)
            if (ChM_IsDChan(B2Vc_ChanId))
            {
                B2Qu_ToLayerDl(DL_ESTABLISH_IND, B2Vc_Handle, 0);
                B2Vc_State = B2C_State7_Data;
                return;
            }
            /* Weiter mit <B2C_State111_B2PendingDeakt > */
#           endif /* defined(D2_NO_LAPD) */
        case B2C_State111_B2PendingDeakt :
        case B2C_State112_B2PendingDeaktAkt :
        case B2C_State113_B2PendingDeaktAktEstablish :
        case B2C_State6_AwaitingReleaseUa :
#           if ! defined(NDEBUG)
            CA_PRINTF( "[%x]:Tab(AktI)@%s:%s(%d)", B2Vc_ChanId,
                       Md_B2State(B2Vc_State), __FILE__, __LINE__
                     );
#           endif /* ! defined(NDEBUG) */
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
            assert(0);
            return;
    }
}
/*-------------------------------------------------------------------------*\
 * Entweder B2Vc_Handle freigeben, merken, oder an Ebene1 zur Freigabe
 * weiterleiten!!!!!!!!!!!!!!!!!!!!!!
\*-------------------------------------------------------------------------*/
void B2_TransparentDlAktReq(void)
{
    switch (B2Vc_State)
    {
        case B2C_State0_Initial :
            B2Vc_Ncci = B3_NCCI_NOT_ALLOCATED;
            /* Weiter mit <B2C_State101_InitialPendingAkt_X25ActD1Deact> */
        case B2C_State101_InitialPendingAkt_X25ActD1Deact :
            B2Vc_State = B2C_State101_InitialPendingAkt_X25ActD1Deact;
            /* D-Kanal schon aktiv! */
#           if defined(DTRANSP_OVER_B)
            if (ChM_IsDOverBChan(B2Vc_ChanId))
            {
                B2Vc_State = B2C_State101_InitialPendingAkt_X25ActD1Deact;
                MEM_SubFree(NULL, (void *) B2Vc_Handle);
                return;
            }
#           endif /* defined(DTRANSP_OVER_B) */
            B2Qu_ToLayer1(PH_AKT_REQ, B2Vc_Handle, 0);
            return;
        case B2C_State111_B2PendingDeakt :
            B2Vc_AktReqParam1 = B2Vc_Handle;
            B2Vc_State = B2C_State112_B2PendingDeaktAkt;
            return;
        case B2C_State112_B2PendingDeaktAkt :
        case B2C_State113_B2PendingDeaktAktEstablish :
            /* ignore, but update the parameter */
            MEM_SubFree(NULL, (void *) B2Vc_AktReqParam1);
            B2Vc_AktReqParam1 = B2Vc_Handle;
            return;
        case B2C_State4_Disconnect :
            /* D-Kanal schon aktiv! */
#           if defined(DTRANSP_OVER_B)
            if (ChM_IsDOverBChan(B2Vc_ChanId))
            {
                MEM_SubFree(NULL, (void *) B2Vc_Handle);
                return;
            }
#           endif /* defined(DTRANSP_OVER_B) */
            B2Vc_State = B2C_State101_InitialPendingAkt_X25ActD1Deact;
            B2Qu_ToLayer1(PH_AKT_REQ, B2Vc_Handle, 0);
            return;
        case B2C_State7_Data :
            /* D-Kanal schon aktiv! */
#           if defined(DTRANSP_OVER_B)
            if (ChM_IsDOverBChan(B2Vc_ChanId))
            {
                MEM_SubFree(NULL, (void *) B2Vc_Handle);
                return;
            }
#           endif /* defined(DTRANSP_OVER_B) */
            {
                B2Qu_ToLayer1(PH_AKT_REQ, B2Vc_Handle, 0);
            }
            /* ignore */
            return;
        case B2C_State100_InitialPendingAktEstablish :
        case B2C_State109_InitialPendingAktDeakt :
        case B2C_State6_AwaitingReleaseUa :
#           if ! defined(NDEBUG)
            CA_PRINTF( "[%x]:Tab(AktR)@%s:%s(%d)", B2Vc_ChanId,
                       Md_B2State(B2Vc_State), __FILE__, __LINE__
                     );
#           endif /* ! defined(NDEBUG) */
            MEM_SubFree(NULL, (void *) B2Vc_Handle);
            return;
        case B2C_State102_X31DeactivatedD1Activated :
#           if defined(DTRANSP_OVER_B)
            if (ChM_IsDOverBChan(B2Vc_ChanId))
            {
                B2Vc_State = B2C_State4_Disconnect;
                MEM_SubFree(NULL, (void *) B2Vc_Handle);
                return;
            }
#           endif /* defined(DTRANSP_OVER_B) */
             /* Weiter mit <B2C_State110_InitialPendingAktEstablishRelease> */
        case B2C_State110_InitialPendingAktEstablishRelease :
        case B2C_State1_D2TeiUnassigned :
        case B2C_State2_D2AssignAwaitingTei :
        case B2C_State3_D2EstablishAwaitingTei :
        case B2C_State5_AwaitingEstablishUa :
        case B2C_State105_AwaitingEstablishPendingRelease :
        case B2C_State8_TimerRecovery :
        case B2C_State115_B2AwaitingB3Establish :
        case B2C_State108_B2WaitFrmrResp :
        default :
            assert(0);
            return;
    }
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void B2_TransparentDlEstablishReq(void)
{
    switch (B2Vc_State)
    {
        case B2C_State0_Initial :
#           if defined(DTRANSP_OVER_B)
            if (ChM_IsDOverBChan(B2Vc_ChanId))
            {
                D2_Enqueue32( DL_AKT_REQ, (int32) NULL, B2Vc_Param2,
                              ChM_CreateChanId( ChC_DChanId,
                                                B2Co_GetDAnker(B2Vc_ChanId)
                                              )
                            );
            }
            else
#           endif /* defined(DTRANSP_OVER_B) */
            {
                    B2Qu_ToLayer1(PH_AKT_REQ, (int32) NULL, 0);
            }
            B2Vc_Ncci = B2Vc_Handle;
            B2Vc_State = B2C_State100_InitialPendingAktEstablish;
            return;
        case B2C_State101_InitialPendingAkt_X25ActD1Deact :
#           if defined(DTRANSP_OVER_B)
            if (ChM_IsDOverBChan(B2Vc_ChanId))
            {
                D2_Enqueue32( DL_AKT_REQ, (int32) NULL, B2Vc_Param2,
                              ChM_CreateChanId( ChC_DChanId,
                                                B2Co_GetDAnker(B2Vc_ChanId)
                                              )
                            );
            }
#           endif /* defined(DTRANSP_OVER_B) */
            B2Vc_Ncci = B2Vc_Handle;
            B2Vc_State = B2C_State100_InitialPendingAktEstablish;
            return;
        case B2C_State112_B2PendingDeaktAkt :
            B2Vc_Ncci = B2Vc_Handle;
            B2Vc_State = B2C_State113_B2PendingDeaktAktEstablish;
            return;
        case B2C_State4_Disconnect :
            B2Vc_Ncci = B2Vc_Handle;
            B2Qu_ToLayerDl(DL_ESTABLISH_IND, B2Vc_Ncci, 0);
            B2Vc_State = B2C_State7_Data;
            return;
        case B2C_State100_InitialPendingAktEstablish :
        case B2C_State109_InitialPendingAktDeakt :
        case B2C_State111_B2PendingDeakt :
        case B2C_State113_B2PendingDeaktAktEstablish :
        case B2C_State115_B2AwaitingB3Establish :
        case B2C_State6_AwaitingReleaseUa :
        case B2C_State7_Data :
#           if ! defined(NDEBUG)
            CA_PRINTF( "[%x]:Tab(EstR)@%s:%s(%d)", B2Vc_ChanId,
                       Md_B2State(B2Vc_State), __FILE__, __LINE__
                     );
#           endif /* ! defined(NDEBUG) */
            return;
        case B2C_State110_InitialPendingAktEstablishRelease :
        case B2C_State102_X31DeactivatedD1Activated :
        case B2C_State1_D2TeiUnassigned :
        case B2C_State2_D2AssignAwaitingTei :
        case B2C_State3_D2EstablishAwaitingTei :
        case B2C_State5_AwaitingEstablishUa :
        case B2C_State105_AwaitingEstablishPendingRelease :
        case B2C_State8_TimerRecovery :
        case B2C_State108_B2WaitFrmrResp :
        default :
            assert(0);
            return;
    }
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void B2_TransparentDestroyListen(void)
{
    B2Re_DestroyListe(&B2VrTx_PendingConf, B2CRe_TxConfToOtherParts);
    B2Re_DestroyListe(&B2VrTx_PendingResetFrames, B2CRe_TxConfToOtherParts);
    B2Re_DestroyListe(&B2VrTx_PendingFrames, B2CRe_TxConfToOtherParts);
    B2Re_DestroyListe(&B2VrTx_AllocList, B2CRe_NoConfirmation);
    memset(&B2Vr_ReInitPart, 0x00, sizeof(B2T_ReInitPart));
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void B2_TransparentCheckPendingCrFreeReq(void)
{
#   if MDebug_HistoryAfterLoading || MDebug_E2PendingCrFree
    Md_E2ShowPendingCrFreeReq();
#   endif /* MDebug_HistoryAfterLoading || MDebug_E2PendingCrFreeReq */
    if (B2Vc_PendingCrFreeReq)
    {
        B2Qu_ToLayerDl(DL_CR_FREE_IND, B2Vc_PendingCrFreeReqNcci, 0);
        B2Vc_PendingCrFreeReq = FALSE;
    }
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void B2_TransparentSetPendingReleaseIndInfo
     (int32                  Reason)
{
    B2Vc_PendingReleaseIndToLayer3 = TRUE;
    B2Vc_PendingReleaseIndReason = Reason;
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void B2_TransparentFinishPendingReleaseInd(void)
{
    if (B2Vc_PendingReleaseIndToLayer3)
    {
        B2Qu_ToLayerDl
        (DL_RELEASE_IND, B2Vc_Ncci, B2Vc_PendingReleaseIndReason);
        B2Vc_PendingReleaseIndToLayer3 = FALSE;
    }
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void B2_TransparentPhDeaktInd(void)
{
    switch (B2Vc_State)
    {
        case B2C_State109_InitialPendingAktDeakt :
            B2_TransparentDestroyListen();
            B2Qu_ToLayerDl(DL_DEAKT_IND, 0, 0);
            B2_TransparentCheckPendingCrFreeReq();
            B2Vc_State = B2C_State0_Initial;
            break;
        case B2C_State111_B2PendingDeakt :
            B2_TransparentDestroyListen();
            B2_TransparentFinishPendingReleaseInd();
            B2Qu_ToLayerDl(DL_DEAKT_IND, 0, 0);
            B2_TransparentCheckPendingCrFreeReq();
            B2Vc_State = B2C_State0_Initial;
            break;
        case B2C_State101_InitialPendingAkt_X25ActD1Deact :
            B2_TransparentDestroyListen();
            B2Vc_State = B2C_State0_Initial;
            break;
        case B2C_State4_Disconnect :
            B2_TransparentDestroyListen();
#           if defined(DTRANSP_OVER_B)
            if (ChM_IsDOverBChan(B2Vc_ChanId))
            {
                B2Vc_State = B2C_State101_InitialPendingAkt_X25ActD1Deact;
            }
            else
#           endif /* defined(DTRANSP_OVER_B) */
            {
                B2Vc_State = B2C_State0_Initial;
            }
            break;
        case B2C_State100_InitialPendingAktEstablish :
        case B2C_State6_AwaitingReleaseUa :
        case B2C_State7_Data :
            B2_TransparentDestroyListen();
            B2Qu_ToLayerDl(DL_RELEASE_IND, B2Vc_Ncci, B2Vc_Handle);
            B2_TransparentCheckPendingCrFreeReq();
#           if defined(DTRANSP_OVER_B)
            if (ChM_IsDOverBChan(B2Vc_ChanId))
            {
                B2Vc_State = B2C_State101_InitialPendingAkt_X25ActD1Deact;
            }
            else
#           endif /* defined(DTRANSP_OVER_B) */
            {
                B2Vc_State = B2C_State0_Initial;
            }
            break;
        case B2C_State112_B2PendingDeaktAkt :
            B2_TransparentDestroyListen();
            B2Qu_ToLayerDl(DL_DEAKT_IND, 0, 0);
            B2_TransparentCheckPendingCrFreeReq();
            /* Notwendig, da <B2Co_ProtocolActivate> abfragt */
            B2Vc_State = B2C_State4_Disconnect;
            B2Co_ProtocolActivate
            (B2Vc_ChanId, (_cap20_proto *) B2Vc_AktReqParam1);
            /* Durch <B2Co_ProtocolActivate> jetzt evtl X.75 */
            B2Qu_ToLayer1(PH_AKT_REQ, B2Vc_AktReqParam1, 0);
            B2Vc_Ncci = B3_NCCI_NOT_ALLOCATED;
            B2Vc_AktReqParam1 = 0;
            B2Vc_State = B2C_State101_InitialPendingAkt_X25ActD1Deact;
            break;
        case B2C_State113_B2PendingDeaktAktEstablish :
            B2_TransparentDestroyListen();
            B2Qu_ToLayerDl(DL_DEAKT_IND, 0, 0);
            B2_TransparentCheckPendingCrFreeReq();
            /* Notwendig, da <B2Co_ProtocolActivate> abfragt */
            B2Vc_State = B2C_State4_Disconnect;
            B2Co_ProtocolActivate
            (B2Vc_ChanId, (_cap20_proto *) B2Vc_AktReqParam1);
            /* Durch <B2Co_ProtocolActivate> jetzt evtl X.75 */
            B2Qu_ToLayer1(PH_AKT_REQ, B2Vc_AktReqParam1, 0);
            B2Vc_Ncci = B3_NCCI_NOT_ALLOCATED;
            B2Vc_AktReqParam1 = 0;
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
#           if defined(DTRANSP_OVER_B)
            if (ChM_IsDOverBChan(B2Vc_ChanId))
            {
                B2Vc_State = B2C_State0_Initial;
                return;
            }
#           endif /* defined(DTRANSP_OVER_B) */
             /* Weiter mit <B2C_State110_InitialPendingAktEstablishRelease> */
        case B2C_State110_InitialPendingAktEstablishRelease :
        case B2C_State1_D2TeiUnassigned :
        case B2C_State2_D2AssignAwaitingTei :
        case B2C_State3_D2EstablishAwaitingTei :
        case B2C_State5_AwaitingEstablishUa :
        case B2C_State105_AwaitingEstablishPendingRelease :
        case B2C_State8_TimerRecovery :
        case B2C_State115_B2AwaitingB3Establish :
        case B2C_State108_B2WaitFrmrResp :
        default :
            assert(0);
            return;
    }
#   if defined(C_PASSIV)
#   if defined(DTRANSP_OVER_B)
    if (! ChM_IsDOverBChan(B2Vc_ChanId))
#   endif /* defined(DTRANSP_OVER_B) */
    {
        E1B_FlushTxRx(B2Vc_ChanId);
    }
#   endif /* defined(C_PASSIV) */
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void B2_TransparentDlReleaseReq(void)
{
    switch (B2Vc_State)
    {
        case B2C_State100_InitialPendingAktEstablish :
            B2Qu_ToLayerDl(DL_RELEASE_IND, B2Vc_Handle, 0);
            B2Vc_State = B2C_State101_InitialPendingAkt_X25ActD1Deact;
            return;
        case B2C_State113_B2PendingDeaktAktEstablish :
            B2Qu_ToLayerDl(DL_RELEASE_IND, B2Vc_Handle, 0);
            B2Vc_State = B2C_State112_B2PendingDeaktAkt;
            return;
        case B2C_State7_Data :
            B2Vc_State = B2C_State6_AwaitingReleaseUa;
#           if defined(DTRANSP_OVER_B)
            if (ChM_IsDOverBChan(B2Vc_ChanId))
            {
                B2_TransparentPhDeaktInd();
                B2Vc_State = B2C_State4_Disconnect;
            }
            else
#           endif /* defined(DTRANSP_OVER_B) */
            {
                B2Qu_ToLayer1(PH_RELEASE_REQ, B2Vc_Handle, 0);
            }
            return;
        case B2C_State0_Initial :
        case B2C_State101_InitialPendingAkt_X25ActD1Deact :
        case B2C_State109_InitialPendingAktDeakt :
        case B2C_State111_B2PendingDeakt :
        case B2C_State112_B2PendingDeaktAkt :
        case B2C_State4_Disconnect :
        case B2C_State6_AwaitingReleaseUa :
#           if ! defined(NDEBUG)
            CA_PRINTF( "[%x]:Tab(RelR)@%s:%s(%d)", B2Vc_ChanId,
                       Md_B2State(B2Vc_State), __FILE__, __LINE__
                     );
#           endif /* ! defined(NDEBUG) */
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
            assert(0);
            return;
    }
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void B2_TransparentDlDeaktReq(void)
{
    if (B2Vc_Ncci == B3_NCCI_NOT_ALLOCATED)
    {
        /* Param1 enthÑlt den Ncci */
        B2Vc_Ncci = B2Vc_Handle;
    }
    #if (! defined(NDEBUG))
    else
    {
        info
        ( (B2Vc_Ncci == B2Vc_Handle)
          || (B2Vc_Handle == B3_NCCI_NOT_ALLOCATED)
        );
    }
    #endif /* (! defined(NDEBUG)) */
    switch (B2Vc_State)
    {
        case B2C_State100_InitialPendingAktEstablish :
            B2_TransparentDestroyListen();
            B2Vc_State = B2C_State109_InitialPendingAktDeakt;
            B2Qu_ToLayerDl(DL_RELEASE_IND, B2Vc_Ncci, 1);
#           if defined(DTRANSP_OVER_B)
            if (ChM_IsDOverBChan(B2Vc_ChanId))
            {
                B2_TransparentPhDeaktInd();
                B2Vc_State = B2C_State102_X31DeactivatedD1Activated;
                return;
            }
#           endif /* defined(DTRANSP_OVER_B) */
            B2Qu_ToLayer1(PH_DEAKT_REQ, B2Vc_Handle, 0);
            return;
        case B2C_State101_InitialPendingAkt_X25ActD1Deact :
            B2_TransparentDestroyListen();
            B2Vc_State = B2C_State109_InitialPendingAktDeakt;
#           if defined(DTRANSP_OVER_B)
            if (ChM_IsDOverBChan(B2Vc_ChanId))
            {
                B2_TransparentPhDeaktInd();
                return;
            }
#           endif /* defined(DTRANSP_OVER_B) */
            B2Qu_ToLayer1(PH_DEAKT_REQ, B2Vc_Handle, 0);
            return;
        case B2C_State112_B2PendingDeaktAkt :
            B2_TransparentDestroyListen();
            B2_TransparentCheckPendingCrFreeReq();
            B2Vc_State = B2C_State111_B2PendingDeakt;
            return;
        case B2C_State7_Data :
#           if defined(C_PASSIV)
#           if defined(DTRANSP_OVER_B)
            if (! ChM_IsDOverBChan(B2Vc_ChanId))
#           endif /* defined(DTRANSP_OVER_B) */
            {
                E1B_FlushTxRx(B2Vc_ChanId);
            }
#           endif /* defined(C_PASSIV) */
            /* Weiter mit <B2C_State6_AwaitingReleaseUa> */
        case B2C_State6_AwaitingReleaseUa :
            B2_TransparentDestroyListen();
            B2_TransparentSetPendingReleaseIndInfo(1);
#           if defined(DTRANSP_OVER_B)
            if (ChM_IsDOverBChan(B2Vc_ChanId))
            {
                B2Vc_State = B2C_State111_B2PendingDeakt;
                B2_TransparentPhDeaktInd();
                B2Vc_State = B2C_State102_X31DeactivatedD1Activated;
                return;
            }
#           endif /* defined(DTRANSP_OVER_B) */
            B2Qu_ToLayer1(PH_DEAKT_REQ, B2Vc_Handle, 0);
            B2Vc_State = B2C_State111_B2PendingDeakt;
            return;
        case B2C_State113_B2PendingDeaktAktEstablish :
            B2_TransparentDestroyListen();
            B2_TransparentSetPendingReleaseIndInfo(1);
            B2Vc_State = B2C_State111_B2PendingDeakt;
            return;
        case B2C_State4_Disconnect :
            B2_TransparentDestroyListen();
            if (! B2Vc_Initiator)
            {
                /* Wurde BKanal vom Peer aufgebaut ? */
                B2_TransparentSetPendingReleaseIndInfo(B2Vc_Handle);
            }
            B2Vc_State = B2C_State111_B2PendingDeakt;
#           if defined(DTRANSP_OVER_B)
            if (ChM_IsDOverBChan(B2Vc_ChanId))
            {
                B2_TransparentPhDeaktInd();
                B2Vc_State = B2C_State102_X31DeactivatedD1Activated;
                return;
            }
#           endif /* defined(DTRANSP_OVER_B) */
            B2Qu_ToLayer1(PH_DEAKT_REQ, B2Vc_Handle, 0);
            return;
        case B2C_State0_Initial :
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
        case B2C_State102_X31DeactivatedD1Activated :
#           if defined(DTRANSP_OVER_B)
            if (ChM_IsDOverBChan(B2Vc_ChanId))
            {
                B2Qu_ToLayerDl(DL_DEAKT_IND, 0, 0);
                return;
            }
#           endif /* defined(DTRANSP_OVER_B) */
             /* Weiter mit <B2C_State110_InitialPendingAktEstablishRelease> */
        case B2C_State110_InitialPendingAktEstablishRelease :
        case B2C_State1_D2TeiUnassigned :
        case B2C_State2_D2AssignAwaitingTei :
        case B2C_State3_D2EstablishAwaitingTei :
        case B2C_State5_AwaitingEstablishUa :
        case B2C_State105_AwaitingEstablishPendingRelease :
        case B2C_State8_TimerRecovery :
        case B2C_State115_B2AwaitingB3Establish :
        case B2C_State108_B2WaitFrmrResp :
        default :
            B2Qu_ToLayerDl(DL_DEAKT_IND, 0, 0);
            assert(0);
            return;
    }
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void B2_TransparentDlDataReq(void)
{
    B2TTx_PendingFrames      *B2Tx_FrameInfo;

    switch (B2Vc_State)
    {
        case B2C_State7_Data :
            assert(! B2Vr_ResetReqWait);
            break;
        case B2C_State0_Initial :
        case B2C_State101_InitialPendingAkt_X25ActD1Deact :
        case B2C_State100_InitialPendingAktEstablish :
        case B2C_State109_InitialPendingAktDeakt :
        case B2C_State111_B2PendingDeakt :
        case B2C_State112_B2PendingDeaktAkt :
        case B2C_State113_B2PendingDeaktAktEstablish :
        case B2C_State4_Disconnect :
        case B2C_State6_AwaitingReleaseUa :
            assert(! B2Vr_ResetReqWait);
            B2Qu_ToLayerDl(DL_INVAL_DATA_CONF, B2Vc_Handle, B2Vc_Param2);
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
            assert(0);
            return;
    }
#   if defined(AUTOFRAME)
    if (B2Vc_Service == B2C_ServiceAutoFrame)
    {
        EnterCritical();
        B2Vc_Service = B2C_ServiceTransparent;
        B2Vc_AutoFrameToX75 = FALSE;
        LeaveCritical();
#       if ! defined(NDEBUG)
        CA_PRINTF("[%x]DL_DATA_REQ-->TRANSP", B2Vc_ChanId);
#       endif /* ! defined(NDEBUG) */
    }
#   endif /* defined(AUTOFRAME) */
    /* Gib freie Struktur */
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
    /* Merke Frame in der Tx-PendingFrame-Liste */
    Liste_Append(&B2VrTx_PendingFrames, B2Tx_FrameInfo);
    /* Und an Ebene 1 ... */
    B2Qu_ToLayer1(PH_DATA_REQ, 0, 1);
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void B2_TransparentDlDataConf(void)
{
    B2TTx_PendingFrames      *B2Tx_FrameInfo;

    switch (B2Vc_State)
    {
        case B2C_State7_Data :
            break;
        case B2C_State0_Initial :
        case B2C_State101_InitialPendingAkt_X25ActD1Deact :
        case B2C_State100_InitialPendingAktEstablish :
        case B2C_State109_InitialPendingAktDeakt :
        case B2C_State111_B2PendingDeakt :
        case B2C_State112_B2PendingDeaktAkt :
        case B2C_State113_B2PendingDeaktAktEstablish :
        case B2C_State4_Disconnect :
        case B2C_State6_AwaitingReleaseUa :
            assert(! B2Vr_ResetReqWait);
            /* Ignorieren */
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
            assert(0);
            return;
    }
    /* Selektiere und lîsche das erste Frame */
    B2Tx_FrameInfo = (B2TTx_PendingFrames *) QUEUE_Param2Ptr(B2Vc_Handle);
    assert(Liste_SelectFirst(B2VrTx_PendingConf) == ((LI *) B2Tx_FrameInfo));
    /* Suche das Frame in der Pending-Conf-Liste. Wurde von TxIrq- */
    /* Handler umgehangen aus der Pending-Frames-Liste */
    if (Liste_Remove(&B2VrTx_PendingConf, B2Tx_FrameInfo) != NULL)
    {
        /* Message an B3, das Frame freigegeben */
        B2Qu_ToLayerDl
        (DL_DATA_CONF, B2VTx_UpLayerHandle, B2VTx_UpLayerParam2);
        /* Brauchen wir spÑter bestimmt nochmal */
        Liste_Append(&B2VrTx_AllocList, B2Tx_FrameInfo);
    }
#   if ! defined(NDEBUG)
    else
    {
         CA_PRINTF ("[%x]: PH_DATA_CONF ignored ! ", B2Vc_ChanId);
    }
#   endif
    if (B2Vr_ResetReqWait)
    {
        B2Tx_CheckResetCondition();
    }
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void B2_TransparentPhDataInd(void)
{
    switch (B2Vc_State)
    {
        case B2C_State7_Data :
            B2Qu_ToLayerDl(DL_DATA_IND, B2Vc_Handle, UNDEF_B2DATA);
            return;
        case B2C_State0_Initial :
        case B2C_State101_InitialPendingAkt_X25ActD1Deact :
        case B2C_State100_InitialPendingAktEstablish :
        case B2C_State109_InitialPendingAktDeakt :
        case B2C_State111_B2PendingDeakt :
        case B2C_State112_B2PendingDeaktAkt :
        case B2C_State113_B2PendingDeaktAktEstablish :
        case B2C_State4_Disconnect :
        case B2C_State6_AwaitingReleaseUa :
            B2Qu_ToLayerDl(DL_INVAL_DATA_IND, B2Vc_Handle, UNDEF_B2DATA);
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
            assert(0);
            return;
    }
}
/*-------------------------------------------------------------------------*\
 * Message wird ignoriert.
\*-------------------------------------------------------------------------*/
static void B2_TransparentDlReadyReq(void)
{
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void B2_TransparentDlInvalDataInd(void)
{
    switch (B2Vc_State)
    {
        case B2C_State0_Initial :
        case B2C_State101_InitialPendingAkt_X25ActD1Deact :
        case B2C_State100_InitialPendingAktEstablish :
        case B2C_State109_InitialPendingAktDeakt :
        case B2C_State111_B2PendingDeakt :
        case B2C_State112_B2PendingDeaktAkt :
        case B2C_State113_B2PendingDeaktAktEstablish :
        case B2C_State4_Disconnect :
        case B2C_State6_AwaitingReleaseUa :
        case B2C_State7_Data :
            B2Qu_ToLayerDl(DL_INVAL_DATA_IND, B2Vc_Handle, 0);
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
            assert(0);
            return;
    }
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined (DTMF) || defined(PCMROUTER_DTMF)
static void B2_TransparentDtfmInd(void)
{
    switch (B2Vc_State)
    {
        case B2C_State7_Data :
            B2Qu_ToLayerDl(DTMF_IND, B2Vc_Handle, 0);
            return;
        case B2C_State0_Initial :
        case B2C_State101_InitialPendingAkt_X25ActD1Deact :
        case B2C_State100_InitialPendingAktEstablish :
        case B2C_State109_InitialPendingAktDeakt :
        case B2C_State111_B2PendingDeakt :
        case B2C_State112_B2PendingDeaktAkt :
        case B2C_State113_B2PendingDeaktAktEstablish :
        case B2C_State4_Disconnect :
        case B2C_State6_AwaitingReleaseUa :
            /* Ignorieren */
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
            assert(0);
            return;
    }
}
#endif /* defined (DTMF) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void B2_TransparentDlResetReq(void)
{
    switch (B2Vc_State)
    {
        case B2C_State7_Data :
            assert(! B2Vr_ResetReqWait);
            B2Tx_StartResetCondition();
            return;
        case B2C_State0_Initial :
        case B2C_State101_InitialPendingAkt_X25ActD1Deact :
        case B2C_State100_InitialPendingAktEstablish :
        case B2C_State109_InitialPendingAktDeakt :
        case B2C_State111_B2PendingDeakt :
        case B2C_State112_B2PendingDeaktAkt :
        case B2C_State113_B2PendingDeaktAktEstablish :
        case B2C_State4_Disconnect :
        case B2C_State6_AwaitingReleaseUa :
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
            assert(0);
            return;
    }
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void B2_TransparentDlCrFreeReq(void)
{
    assert(! ChM_IsDChan(B2Vc_ChanId));
    assert(! B2Vc_PendingCrFreeReq);
    switch (B2Vc_State)
    {
        case B2C_State101_InitialPendingAkt_X25ActD1Deact :
            /* Wenn D1 schon tot ist, kann sofort geantwortet werden. */
#           if defined(X31)
            if (ChM_IsMixChan(B2Vc_ChanId))
            {
                B2Qu_ToLayerDl(DL_CR_FREE_IND, B2Vc_Handle, 0);
                return;
            }
#           endif /* defined(X31) */
            /* Weiter mit <B2C_State109_InitialPendingAktDeakt> */
            /* Im Transparentfall Handle merken und nach PhDeaktInd */
        case B2C_State109_InitialPendingAktDeakt :
        case B2C_State100_InitialPendingAktEstablish :
        case B2C_State6_AwaitingReleaseUa :
            B2Vc_PendingCrFreeReq = TRUE;
            B2Vc_PendingCrFreeReqNcci = B2Vc_Handle;
            return;
        case B2C_State0_Initial :
        case B2C_State111_B2PendingDeakt :
        case B2C_State112_B2PendingDeaktAkt :
        case B2C_State113_B2PendingDeaktAktEstablish :
        case B2C_State5_AwaitingEstablishUa :
        case B2C_State8_TimerRecovery :
        case B2C_State102_X31DeactivatedD1Activated :
        case B2C_State105_AwaitingEstablishPendingRelease :
        case B2C_State110_InitialPendingAktEstablishRelease :
        case B2C_State115_B2AwaitingB3Establish :
        case B2C_State108_B2WaitFrmrResp :
        case B2C_State7_Data :
        case B2C_State4_Disconnect :
            B2Qu_ToLayerDl(DL_CR_FREE_IND, B2Vc_Handle, 0);
            return;
        case B2C_State1_D2TeiUnassigned :
        case B2C_State2_D2AssignAwaitingTei :
        case B2C_State3_D2EstablishAwaitingTei :
        default :
            assert(0);
            return;
    }
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
B2T_Dispatcher               B2_TransparentDispatcherTable[]
                             = {
                                 {DL_DATA_REQ, B2_TransparentDlDataReq},
                                 {PH_DATA_CONF, B2_TransparentDlDataConf},
                                 {PH_DATA_IND, B2_TransparentPhDataInd},
                                 {DL_READY_REQ, B2_TransparentDlReadyReq},
                                 { PH_INVAL_DATA_IND,
                                   B2_TransparentDlInvalDataInd
                                 },
                                 {DL_AKT_REQ, B2_TransparentDlAktReq},
                                 {PH_AKT_IND, B2_TransparentPhAktInd},
                                 { DL_ESTABLISH_REQ,
                                   B2_TransparentDlEstablishReq
                                 },
                                 {DL_DEAKT_REQ, B2_TransparentDlDeaktReq},
                                 {PH_DEAKT_IND, B2_TransparentPhDeaktInd},
                                 {DL_RELEASE_REQ, B2_TransparentDlReleaseReq},
                                 {DL_RESET_REQ, B2_TransparentDlResetReq},
                                 {DL_CR_FREE_REQ, B2_TransparentDlCrFreeReq},
#if                              defined (DTMF) || defined(PCMROUTER_DTMF)
                                 {DTMF_IND, B2_TransparentDtfmInd},
#                                endif
                                 {MSG_FKT_NOP, NULL}
                               };

#endif /* (! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B) */
