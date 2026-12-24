/*---------------------------------------------------------------------------*\

 * $Id: b2_timer.c 1.41 2004/08/04 11:38:07Z MPlein Exp $

 * $Log: b2_timer.c $
 * Revision 1.41  2004/08/04 11:38:07Z  MPlein
 * -MP: B2State101* umbenannt - in X31 andere Bedeutung als sonst
 * Revision 1.40  2004/08/03 10:07:15Z  NPansch
 * - NP/MP: StopTimer in DOverB ignorieren
 * Revision 1.39  2004/08/03 09:38:33Z  MPlein
 * -MP: Vorbereitung DOverB - Deakt/Akt Verhalten wie X31.
 * Revision 1.38  2004/06/02 07:59:43Z  MPlein
 * -MP: DTRANSP_OVER_B
 * -MP: Prototyp weg, daf¸r Static
 * Revision 1.37  2001/09/06 12:02:36Z  mplein
 * -MP: Assert() zu Info()
 * Revision 1.36  2001/07/18 09:40:52Z  mplein
 * -MP: V42LapM ist neu
 * Revision 1.35  2001/04/03 07:19:47Z  mplein
 * -MP: B2M_CompileForK1197 als Ein/Ausschalter (ohne Warnings)
 * Revision 1.34  2001/03/30 10:37:05Z  mplein
 * -MP: Abnahmetest K1197 braucht Schedule der D2 nach D3 um
 *      die erwarteten Frames zu generieren.
 * Revision 1.33  2000/11/15 09:39:33Z  HJOrtmann
 * - MP: X.31 Timer bei unterschiedlichen Interfaces
 * Revision 1.32  2000/07/10 14:22:33Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.31  2000/03/17 12:38:16Z  MPommerenke
 * - MaPom: E1D_FlushTx(Controller-->DChan)
 * Revision 1.30  1999/09/06 14:26:22Z  MPommerenke
 * - MaPom: + basetype.h
 * Revision 1.29  1999/09/06 13:10:41Z  HJOrtmann
 * - HJO/MP: Parameter E3->E2->E3 (f¸r NCCI/sp‰ter PLCI),
 *            DATA_ Messages mit Connection Identifier
 * Revision 1.28  1999/06/11 09:21:02  MPommerenke
 * - Sven/MaPom: ƒnderung f¸r Fritz!X  / no bchan
 * Revision 1.27  1999/05/04 13:19:52  HJOrtmann
 * - HJO/MP: - C4 ƒnderungen, d.h. Unterst¸tzung mehrerer
 *             Interfaces (D_MAX_CHANNEL)
 *           - D2_NO_LAPD f¸r GSM Unterst¸tzung
 * Revision 1.26  1998/11/20 13:02:57  HJOrtmann
 * - MP: neue mdebug Schnittstelle
 * Revision 1.25  1998/11/02 14:29:04  HJOrtmann
 * - MP: doppeltes PH_DEAKT_REQ bei Ablauf T3 korrigiert
 * Revision 1.24  1998/08/28 09:41:59  HJOrtmann
 * - HJO/MP: T200 Ablauf im BKanal bzw. fixTEI korrigiert
 * Revision 1.23  1998/08/24 11:36:11  HJOrtmann
 * - HJO/MP: bei Ablauf T200 (SABM/DISC) --> TEI_unassigned
 * Revision 1.22  1998/05/20 08:05:38  HJOrtmann
 * - MP: Kosmetik
 * Revision 1.21  1998/05/13 12:59:24  HJOrtmann
 * - HJO/ROD: Zulassung Ebene1 (E1D_FlushTx)
 * Revision 1.20  1998/02/02 14:40:32  HJOrtmann
 * MP: Testausgabe korrigiert
 * Revision 1.19  1998/01/16 15:24:35  HJOrtmann
 * - MP: neue E2 (Statusmaschinen), neue Ressourcefreigabe (kein READY_IND mehr)
 * Revision 1.18  1997/10/21 16:23:02  hjortmann
 * - HJO/MP: f¸r X.31 DeactReq bearbeiten
 * Revision 1.17  1997/05/29 10:15:04  HJOrtmann
 * - HJO/MP: IFrameT200 Behandlung BugFixed
 * Revision 1.16  1997/05/29 07:29:36  HJOrtmann
 * - HJO: PH_DATA_REQ Param2: Anzahl der REQs
 * Revision 1.15  1997/05/21 12:28:36  HJOrtmann
 * - HJO/MP: T200 nicht neu starten, wenn I Frame gesendet wird
 * Revision 1.14  1997/03/14 14:48:27  HJORTMANN
 * - HJO: Besserer Sytaxcheck durch Umstellung auf INMOS Compiler
 *        (keine inhaltlichen énderungen)
 * Revision 1.13  1996/10/29 18:11:03  HJORTMANN
 * - HJO/MP: D2/B2/X31 nach StateDiagramm neu
 * Revision 1.12  1996/10/09 11:50:04  HJORTMANN
 * - HJO: B2/D2 Unterschied weiterhin beachten :-)
 * Revision 1.11  1996/10/07 12:16:32  HJORTMANN
 * - HJO/MP: B1/2 32bit Handles==Adressen, kein MEM_SubOffset...
 * Revision 1.10  1996/10/04 10:56:59  HJORTMANN
 * - HJO/MP: 32bit QueueOps von E1 bis CAPI - Step 1
 * Revision 1.9  1996/09/30 10:03:05  HJORTMANN
 * - HJO/MP: falls D1Timer zuschlÑgt, DL_RELEASE_IND erst nach INVAL_DATAs
 * Revision 1.8  1996/09/27 10:44:19  HJORTMANN
 * - HJO/MP: Umstellen auf 32bit Queue Operationen
 * Revision 1.7  1996/07/24 18:37:05  DFRIEDEL
 * - Diego/MP: Integration MULTI_D2, D2/D3ChanEnqueue, Timer, Konfiguration
 * Revision 1.6  1996/07/18 16:39:55  HJORTMANN
 * - MP: V.120 asynchron und bit transparent mode
 *       dabei erste 32-bit Queue eingefÅhrt
 * Revision 1.5  1996/06/21 15:03:37  HJORTMANN
 * - HJO: Sytaxfehler korrigiert
 * Revision 1.4  1996/06/21 12:43:37  HJORTMANN
 * - MP: neue TEI Anforderung bei SABM Timeout (lt. K1197)
 * Revision 1.3  1996/06/17 17:39:10  HJORTMANN
 * - HJO/MP: D2 Abnahme gemÑ· CTS2
 *           V.42 bis Vorarbeiten
 * Revision 1.2  1996/05/21 18:59:13  HJORTMANN
 * - HJO: UnterstÅtzung von Reason(B3) nach CAPI 2.0
 * Revision 1.1  1996/03/08 16:21:28  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#include "basetype.h"
#include "critical.h"
#include "b2.h"
#include "b2_tei.h"
#include "b2_timer.h"
#include "mytimer.h"
#include "b2_send.h"
#include "b2_reset.h"
#include "b2_queue.h"
#include "messages.h"
#include "d2_base.h"
#ifdef _transputer
#include <thread.h>
#endif
#include "mdebug.h"
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
extern void E1D_FlushTx
       (BCHAN                BChan);
/*-------------------------------------------------------------------------*\
 * Die folgende Variable darf nicht initialisiert werden. Sie dient der
 * UnterstÅtzung der Zufallszahlenbildung. Normalerweise wird der Timer
 * als Zufallszahl genommen. Bei schneller Abfrage, ergeben sich leider
 * identische Werte. Also wird folgende Variable zum Timerwert addiert und
 * anschlie·end incrementiert.
\*-------------------------------------------------------------------------*/
USHORT                       B2Ti_Random;
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static USHORT B2Ti_ChannelToTimerHandle
        (ChT_Channel         ChanId)
{
#   if defined(DTRANSP_OVER_B)
    assert(! ChM_IsDOverBChan(ChanId));
#   endif /* defined(DTRANSP_OVER_B) */
#   if ! defined(NO_BCHANNEL)
    switch (ChM_GetChannelTyp(ChanId))
    {
        case ChC_BChanId :
            return T_B2(ChanId);
#       if defined(X31)
        case ChC_MixChanId :
            return T_B2_X31(ChM_GetChannelNr(ChanId));
#       endif /* defined(X31) */
    }
#   endif /* ! defined(NO_BCHANNEL) */
    return T_D2(ChM_GetChannelNr(ChanId));
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void B2Ti_StopTimer(void)
{
#   if defined(DTRANSP_OVER_B)
    if (ChM_IsDOverBChan(B2Vc_ChanId))
    {
        return;
    }
#   endif /* defined(DTRANSP_OVER_B) */
#   if MDebug_Timer || MDebug_HistoryAfterLoading
    MMd_StopTimer();
#   endif /* MDebug_Timer || MDebug_HistoryAfterLoading */
    TIMER_Stop(B2Ti_ChannelToTimerHandle(B2Vc_ChanId));
    B2Vc_RunningTimerHandle = B2CTx_NoHandle;
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void B2Ti_StartTimerT203(void)
{
#   if defined(DTRANSP_OVER_B)
    assert(! ChM_IsDOverBChan(B2Vc_ChanId));
#   endif /* defined(DTRANSP_OVER_B) */
#   if MDebug_Timer || MDebug_HistoryAfterLoading
    MMd_StartTimerT203();
#   endif /* MDebug_Timer || MDebug_HistoryAfterLoading */
    TIMER_Set( B2Ti_ChannelToTimerHandle(B2Vc_ChanId),
               B2C_LifeCheckTimeoutT203, B2C_LifeCheckRetransCountN203,
               B2CTx_SpecialHandleLifeT203, 0
             );
    B2Vc_RunningTimerHandle = B2CTx_SpecialHandleLifeT203;
}
/*-------------------------------------------------------------------------*\
 * Initialisiere Timer. Die Angabe B2Fa_AckTimeout ist in s-Einheiten.
 * Der B2_SetTimer mîchte Sekundeneinheiten haben.
\*-------------------------------------------------------------------------*/
void B2Ti_SetTimer
     (USHORT                 Handle)
{
    BYTE                     Timeout;
    BYTE                     RetransCount;

#   if defined(DTRANSP_OVER_B)
    assert(! ChM_IsDOverBChan(B2Vc_ChanId));
#   endif /* defined(DTRANSP_OVER_B) */
#   if defined(_transputer)
    if (thread_priority() == THREAD_URGENT)
    {
        if (ChM_IsDChan(B2Vc_ChanId))
        {
            D2_Enqueue32(DL_SET_TIMER_REQ, Handle, 0, B2Vc_ChanId);
        }
        else
        {
            B2_Enqueue32(DL_SET_TIMER_REQ, Handle, 0, B2Vc_ChanId);
        }
        return;
    }
#   endif /* defined(_transputer) */
    Timeout = B2Vc_AckTimeout;
    RetransCount = B2Vc_RetransCount;
    /* Im DKanal gibt es zwei Ausnahmen fÅr Timeout und RetransCount ! */
    if (ChM_IsDChan(B2Vc_ChanId))
    {
        switch (Handle)
        {
            case B2CTx_SpecialHandleD1AktT3 :
                Timeout = 5;
                RetransCount = 1;
                break;
            case B2CTx_SpecialHandleTeiAssignT202 :
                Timeout = B2CCo_LapdAckTimeoutT202;
                RetransCount = B2CCo_LapdRetransCountN202;
#               if defined(USA)
                /* Diego: empirisch besser so */
                RetransCount += 5;
#               endif /* defined(USA) */
                break;
        }
    }
    B2Vc_RunningTimerHandle = Handle;
    TIMER_Set( B2Ti_ChannelToTimerHandle(B2Vc_ChanId), Timeout, RetransCount,
               (BYTE) Handle, 0
             );
#   if MDebug_Timer || MDebug_HistoryAfterLoading
    MMd_StartTimer();
#   endif /* MDebug_Timer || MDebug_HistoryAfterLoading */
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void B2Ti_TimerRecovering(void)
{
    /* B2Tx_TimerRecovery ist zu schÅtzen */
    EnterCritical();
    /* Tx-IrqHandler soll als nÑchstes Sframe mit Pollbit senden. */
    B2VrTx_PollSframeFirst = TRUE;
    /* TimerRecovering wird eingeleitet. */
    B2Vc_State = B2C_State8_TimerRecovery;
    /* B2Tx_TimerRecovery kann freigegeben werden */
    LeaveCritical();
    /* Sende DataReq an Ebene 1 */
    B2Qu_ToLayer1(PH_DATA_REQ, 0, 1);
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void B2Ti_Release
#      if B2M_CompileForK1197
#      define B2MTi_Release(Param) B2Ti_Release(Param)
       (B2T_States           NewState)
#      else /* B2M_CompileForK1197 */
#      define B2MTi_Release(Param) B2Ti_Release()
       (void)
#      endif /* B2M_CompileForK1197 */
{
    B2Re_ResetMachineFreeListen();
    B2Qu_ToLayerDl(DL_RELEASE_IND, B2Vc_Ncci, 2);
    B2Ti_StopTimer();
#   if defined(COMPRESSION)
    B2Re_ServiceWithoutV42bis(B2CRe_CloseV42bisNoDisconnect);
#   endif /* defined(COMPRESSION) */
    if (! ChM_IsBChan(B2Vc_ChanId))
    {
        /* Sind wir fixed Tei ? */
        if (! D2M_IsFixedTei(B2Vc_Tei))
        {
            /* Wir lauschen nur noch auf Broadcasts */
            B2Vc_Tei = D2C_TeiBroadcast;
#           if B2M_CompileForK1197
            B2Te_RequestTeiFromNet(NewState);
#           else /* B2M_CompileForK1197 */
            B2Vc_State = B2C_State1_D2TeiUnassigned;
#           endif /* B2M_CompileForK1197 */
            return;
        }
    }
    B2Vc_State = B2C_State4_Disconnect;
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void B2Ti_D1FlushTx(void)
{
    if (! ChM_IsBChan(B2Vc_ChanId))
    {
        E1D_FlushTx
        (ChM_CreateChanId(ChC_DChanId, B2Co_GetDAnker(B2Vc_ChanId)));
    }
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void B2Ti_TimerInd(void)
{
    BYTE                     Repeat;
    BYTE                     Handle;

#   if defined(DTRANSP_OVER_B)
    assert(! ChM_IsDOverBChan(B2Vc_ChanId));
#   endif /* defined(DTRANSP_OVER_B) */
    /* Der B2_Handle enthÑlt den Handle und den Rest-Repeat-Value */
    Repeat = (BYTE) TimerGetRep(B2Vc_Handle);
    Handle = (BYTE) TimerGetParam(B2Vc_Handle);
#   if MDebug_Timer || MDebug_HistoryAfterLoading
    MMd_TimerIndication();
#   endif /* MDebug_Timer || MDebug_HistoryAfterLoading */
    /* Welchen Timeout stellt der Handle dar ? ZusÑtzlich aktuellen */
    /* State prÅfen */
    switch (Handle)
    {
        case B2CTx_SpecialHandleIFrameT200 :
            B2Ti_D1FlushTx();
            switch (B2Vc_State)
            {
                case B2C_State7_Data :
                case B2C_State8_TimerRecovery :
                    if (Repeat > 0)
                    {
                        B2Ti_TimerRecovering();
                    }
                    else
                    {
                        B2Re_ReestablishEinleiten(FALSE);
                    }
                    return;
                default :
                    return;
            }
        case B2CTx_SpecialHandleSabmT200 :
            B2Ti_D1FlushTx();
            switch (B2Vc_State)
            {
                case B2C_State5_AwaitingEstablishUa :
                case B2C_State105_AwaitingEstablishPendingRelease :
                    if (Repeat > 0)
                    {
                        /* Senden Sabm */
                        B2MSd_XidAndSabm();
                    }
                    else
                    {
                        B2MTi_Release(B2C_State3_D2EstablishAwaitingTei);
                    }
                    return;
                default :
#                   if (! defined(T1_B))
                    /* T1 braucht etwas mehr Zeit, deshalb kann z.B. schon */
                    /* Deaktivierung im Testprogramm erfolgt sein. */
                    info(0);
#                   endif /* (! defined(T1_B)) */
                    return;
            }
        case B2CTx_SpecialHandleDiscT200 :
            B2Ti_D1FlushTx();
            if (B2Vc_State == B2C_State6_AwaitingReleaseUa)
            {
                if (Repeat > 0)
                {
                    B2MSd_Disc();
                }
                else
                {
                    B2MTi_Release(B2C_State2_D2AssignAwaitingTei);
                }
            }
            return;
        case B2CTx_SpecialHandleTeiAssignT202 :
            B2Ti_D1FlushTx();
            switch (B2Vc_State)
            {
                case B2C_State3_D2EstablishAwaitingTei :
                case B2C_State2_D2AssignAwaitingTei :
                    assert(! ChM_IsBChan(B2Vc_ChanId));
                    if (Repeat > 0)
                    {
                        B2VrTx_Q921ReferenceNumber = B2MBu_RandomNumber();
                        B2Sd_UiTei( B2VrTx_Q921ReferenceNumber,
                                    B2CSc_Q921TeiIdRequest, D2C_TeiBroadcast
                                  );
                        return;
                    }
                    if (B2Vc_State == B2C_State3_D2EstablishAwaitingTei)
                    {
                        B2Qu_ToLayerDl(DL_RELEASE_IND, B2Vc_Ncci, 2);
                    }
                    B2Ti_StopTimer();
                    B2Vc_State = B2C_State1_D2TeiUnassigned;
                    assert(D2M_IsBroadcastTei(B2Vc_Tei));
                    return;
                case B2C_State0_Initial :
                case B2C_State100_InitialPendingAktEstablish :
                case B2C_State110_InitialPendingAktEstablishRelease :
                case B2C_State102_X31DeactivatedD1Activated :
                case B2C_State101_InitialPendingAkt_X25ActD1Deact :
                case B2C_State109_InitialPendingAktDeakt :
                case B2C_State111_B2PendingDeakt :
                case B2C_State112_B2PendingDeaktAkt :
                case B2C_State113_B2PendingDeaktAktEstablish :
                case B2C_State1_D2TeiUnassigned :
                case B2C_State4_Disconnect :
                case B2C_State5_AwaitingEstablishUa :
                case B2C_State105_AwaitingEstablishPendingRelease :
                case B2C_State6_AwaitingReleaseUa :
                case B2C_State7_Data :
                case B2C_State8_TimerRecovery :
                case B2C_State115_B2AwaitingB3Establish :
                case B2C_State108_B2WaitFrmrResp :
                    /* Ignorieren */
                    return;
                default :
                    assert(0);
                    return;
            }
        case B2CTx_SpecialHandleAcknowledgeT200 :
            B2Ti_D1FlushTx();
            if (B2Vc_State == B2C_State0_Initial)
            {
                return;
            }
            if (Repeat > 0)
            {
                B2Ti_TimerRecovering();
            }
            else
            {
                /* ETS 300 125:1991: Seite 74-75. 5.6.7b */
                B2Re_ReestablishEinleiten(FALSE);
            }
            return;
        case B2CTx_SpecialHandleFrmrT200 :
            B2Ti_D1FlushTx();
            if (B2Vc_State == B2C_State108_B2WaitFrmrResp)
            {
                /* Nach X75-Bluebook 2.4.7.3 soll Frmr N2-Mal wiederholt */
                /* werden, wenn kein SABM/DISC kommt. Wir bauen direkt ab. */
                B2Sd_DiscStartTimerSwitchState();
            }
            return;
        case B2CTx_SpecialHandleLifeT203 :
            switch (B2Vc_State)
            {
                case B2C_State7_Data :
                    B2Ti_TimerRecovering();
                    B2Ti_SetTimer(B2CTx_SpecialHandleAcknowledgeT200);
                    return;
                case B2C_State0_Initial :
                case B2C_State100_InitialPendingAktEstablish :
                case B2C_State110_InitialPendingAktEstablishRelease :
                case B2C_State102_X31DeactivatedD1Activated :
                case B2C_State101_InitialPendingAkt_X25ActD1Deact :
                case B2C_State109_InitialPendingAktDeakt :
                case B2C_State111_B2PendingDeakt :
                case B2C_State112_B2PendingDeaktAkt :
                case B2C_State113_B2PendingDeaktAktEstablish :
                case B2C_State1_D2TeiUnassigned :
                case B2C_State2_D2AssignAwaitingTei :
                case B2C_State3_D2EstablishAwaitingTei :
                case B2C_State4_Disconnect :
                case B2C_State5_AwaitingEstablishUa :
                case B2C_State105_AwaitingEstablishPendingRelease :
                case B2C_State6_AwaitingReleaseUa :
                case B2C_State8_TimerRecovery :
                case B2C_State115_B2AwaitingB3Establish :
                case B2C_State108_B2WaitFrmrResp :
                    /* Ignorieren */
                    return;
                default :
                    assert(0);
                    return;
            }
        case B2CTx_SpecialHandleD1AktT3 :
            switch (B2Vc_State)
            {
                case B2C_State100_InitialPendingAktEstablish :
                case B2C_State110_InitialPendingAktEstablishRelease :
                    B2Qu_ToLayerDl(DL_RELEASE_IND, B2Vc_Ncci, 1);
                    /* Kein Break. Weiter mit <B2C_State0_Initial> */
                case B2C_State0_Initial :
                    B2Qu_ToLayer1(PH_DEAKT_REQ, 0, 0);
#                   if defined(X31)
                    B2Co_SendToAllMixedChannels(PH_DEAKT_IND, 0, 0);
#                   endif /* defined(X31) */
#                   if defined(DTRANSP_OVER_B)
                    B2Co_SendToAllDOverBChannels(PH_DEAKT_IND, 0, 0);
#                   endif /* defined(DTRANSP_OVER_B) */
                    B2Re_ResetMachineFreeListen();
                    EnterCritical();
                    /* <B2V_TxFinalSframeTyp> Åberlebt jeden Reset- */
                    /* Automatismus. Manuell killen. */
                    B2Vc_TxFinalSframeTyp = B2C_NoFinalTxSframe;
                    LeaveCritical();
#                   if ! defined(MOBILE)
                    B2_D1State[B2Co_GetDAnker(B2Vc_ChanId)]
                                                           = B2C_D1Disconnect;
#                   endif /* ! defined(MOBILE) */
                    B2Ti_StopTimer();
                    B2Vc_State = B2C_State0_Initial;
                    return;
                case B2C_State102_X31DeactivatedD1Activated :
                case B2C_State101_InitialPendingAkt_X25ActD1Deact :
                case B2C_State109_InitialPendingAktDeakt :
                case B2C_State111_B2PendingDeakt :
                case B2C_State112_B2PendingDeaktAkt :
                case B2C_State113_B2PendingDeaktAktEstablish :
                case B2C_State1_D2TeiUnassigned :
                case B2C_State2_D2AssignAwaitingTei :
                case B2C_State3_D2EstablishAwaitingTei :
                case B2C_State4_Disconnect :
                case B2C_State5_AwaitingEstablishUa :
                case B2C_State105_AwaitingEstablishPendingRelease :
                case B2C_State6_AwaitingReleaseUa :
                case B2C_State7_Data :
                case B2C_State8_TimerRecovery :
                case B2C_State115_B2AwaitingB3Establish :
                case B2C_State108_B2WaitFrmrResp :
                    /* Ignorieren */
                    return;
                default :
                    assert(0);
                    return;
            }
    }
}
