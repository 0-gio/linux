/*---------------------------------------------------------------------------*\
 *
 * Modul : b2_x75.c created at Wed 24-Jul-1996 17:05:55 by Diego
 *
 * $Id: b2_x75.c 1.67 2004/08/20 09:53:31Z MPlein Exp $
 *
 * $Log: b2_x75.c $
 * Revision 1.67  2004/08/20 09:53:31Z  MPlein
 * -MP: Kosmetik
 * Revision 1.66  2004/08/20 08:53:58Z  NPansch
 * - NP: 64-Bit: Typecasts
 * Revision 1.65  2004/08/05 15:43:29Z  MPlein
 * -MP: Casting f¸r 64-Bitcompiler
 * Revision 1.64  2004/08/04 11:38:09Z  MPlein
 * -MP: B2State101* umbenannt - in X31 andere Bedeutung als sonst
 * Revision 1.63  2004/08/03 09:38:34Z  MPlein
 * -MP: Vorbereitung DOverB - Deakt/Akt Verhalten wie X31.
 * Revision 1.62  2004/07/14 17:52:35Z  NPansch
 * - MP: D-X75 nach B-Transparent
 * Revision 1.61  2003/08/06 13:33:31Z  Mplein
 * -MP: Assert() entfernt/¸berarbeitet
 * Revision 1.60  2003/07/31 13:34:25Z  Mplein
 * -MP: Info entsch‰rft
 * Revision 1.59  2003/07/31 12:49:18Z  Mplein
 * -MP: DL_RELEASE_IND bei DL_DEAKT-IND
 * -MP: erst wenn PH_DEAKT_IND. Dadurch kˆnnen PH_DATA_IND
 * -MP: welche in der Queue zur B2 sind noch bearbeitet werden.
 * -MP: Aufgefallen im AP, Fax. DCN-Frame fehlte.
 * Revision 1.58  2003/03/19 10:39:02Z  Mplein
 * -MP: NO_BCHANNEL f‰hig
 * Revision 1.57  2003/03/18 14:57:51Z  Mplein
 * -MP: DLDeaktReq in B3 mit aktuellen Ncci (B3_GetNcci)
 *      B2 setzt Ncci=NO_NCCI bei DlAktReq. (Betrifft: jede Karte)
 *      Problem war: T1, passiv (Mail mit Hr. Klein/Syborg.de)
 *      Aufbau 30 Kan‰le
 *      Abbau 30 Kan‰le
 *         bevor ConnectB3ActiveResp mit DlEstablishReq(Ncci) in B2
 *      Noch kein Ncci in B2 bekannt, aber ReleaseInd(BadNcci)->B3
 * Revision 1.56  2003/02/17 11:53:50Z  Mplein
 * -MP: Kosmetik
 * Revision 1.55  2003/02/14 16:16:21Z  strevisany
 * - NO_BCHANNEL faehig gemacht
 * Revision 1.54  2003/02/13 14:59:20Z  Mplein
 * -MP: Cr_Free_Ind wird verzˆgert bis E1 best‰tigt
 * Revision 1.53  2002/01/17 12:14:06Z  mplein
 * -MP: Kosmetik
 * Revision 1.52  2001/12/05 11:41:03Z  strevisany
 * -ST: Warnings entfernt
 * Revision 1.51  2001/11/26 14:24:34Z  mplein
 * -MP: PH_DEAKT_IND -> DL-RELEASE_IND mit Param1 weiterreichen
 * Revision 1.50  2001/11/26 14:09:36Z  mplein
 * -MP: PH_DEAKT_IND mit (Param1, Param2)
 * Revision 1.49  2001/10/24 12:06:45Z  strevisany
 * - ST: Arm Compiler Warnings beseitigt
 * Revision 1.48  2001/07/18 09:40:53Z  mplein
 * -MP: V42LapM ist neu
 * Revision 1.47  2001/05/14 12:01:30Z  mplein
 * -MP: Kosmetik
 * Revision 1.46  2000/11/15 09:38:18Z  HJOrtmann
 * - MP: Korrektur der Statemaschine X.31
 * Revision 1.45  2000/08/11 10:51:06Z  HJOrtmann
 * - HJO/MP: DL_DEAKT_IND eingef¸hrt
 * Revision 1.44  2000/07/10 14:22:36Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.43  2000/06/29 11:27:52Z  HJOrtmann
 * - HJO/MP: IsX25 behalten wg. V.42bis
 * Revision 1.42  1999/11/17 13:16:20Z  HJOrtmann
 * - HJO/MP: bei pending AKT_REQs Protokoll richtig umschalten (T1)
 * Revision 1.41  1999/09/06 13:10:43Z  HJOrtmann
 * - HJO/MP: Parameter E3->E2->E3 (f¸r NCCI/sp‰ter PLCI),
 *            DATA_ Messages mit Connection Identifier
 * Revision 1.40  1999/07/07 12:34:36  HJOrtmann
 * - HJO/MP: Ressourcefreigabe bei DeaktReq im BKanal
 * Revision 1.39  1999/06/11 09:21:03  MPommerenke
 * - Sven/MaPom: ƒnderung f¸r Fritz!X  / no bchan
 * Revision 1.38  1999/05/04 13:19:55  HJOrtmann
 * - HJO/MP: - C4 ƒnderungen, d.h. Unterst¸tzung mehrerer
 *             Interfaces (D_MAX_CHANNEL)
 *           - D2_NO_LAPD f¸r GSM Unterst¸tzung
 * Revision 1.37  1999/03/30 11:21:28  HJOrtmann
 * - HJO/MP: AutoFrame jetzt auch mit V.42bis Compression
 * Revision 1.36  1999/03/02 13:02:01  HJOrtmann
 * - HJO: verst‰rkte Compilerunabh‰ngigkeit; Warnungen reduziert
 * Revision 1.35  1998/12/09 16:02:31  HJOrtmann
 * - HJO/MP: DL_RESET_REQ/IND bearbeiten
 * Revision 1.34  1998/08/10 14:48:27  HJOrtmann
 * - HJO: B2 Statemaschine ge‰ndert:
 *        mehrfaches DL_AKT_REQ bearbeiten und ev. Freigabe
 * Revision 1.33  1998/05/06 10:12:06  HJOrtmann
 * - MP: X.25 ¸berlappender Aufbau (Anwendung / X.75) gefixed
 * Revision 1.32  1998/04/20 12:07:01  HJOrtmann
 * - MP: Anpassung f¸r MULTI_D2 durchgef¸hrt
 * Revision 1.31  1998/04/08 11:53:47  HJOrtmann
 * - MP: Statusmaschine B2 korrigiert
 * Revision 1.30  1998/03/31 13:03:06  HJOrtmann
 * - MP: mehrfache Protokollumschaltung (B2/B1) mˆglich.
 *       ACHTUNG: PH_AKT_REQ(NULL) mˆglich !!!
 * Revision 1.29  1998/02/23 09:19:17  HJOrtmann
 * - HJO/MP: falscher Statewechsel, AKT_REQ Parameter beachten
 * Revision 1.28  1998/01/22 14:40:03  HJOrtmann
 * - HJO: X.31...
 * Revision 1.27  1998/01/16 15:25:06  HJOrtmann
 * - MP: neue E2 (Statusmaschinen), neue Ressourcefreigabe (kein READY_IND mehr)
 * Revision 1.26  1997/12/18 15:56:39  HJOrtmann
 * - HJO/MP: V.42bis f¸r X.25 mehr als f¸r X.75 alloziieren
 * Revision 1.25  1997/10/22 08:50:07  hjortmann
 * - HJO: Syntax :-(
 * Revision 1.24  1997/10/21 16:23:04  hjortmann
 * - HJO/MP: f¸r X.31 DeactReq bearbeiten
 * Revision 1.23  1997/10/17 14:39:02  hjortmann
 * - HJO: Mixchan nur fÅr X.31
 * Revision 1.22  1997/10/09 15:02:04  hjortmann
 * - HJO/MP: Ressourcen bei X.31 freigeben
 * Revision 1.21  1997/05/12 15:56:10  HJORTMANN
 * - HJO/MP: initialer Aufbau von X.31 ge‰ndert
 * Revision 1.20  1997/04/28 08:49:32  HJORTMANN
 * - HJO/MP: wiederholtes DL_ESTABLISH_REQ richtig behandeln (kein Reestablish)
 * Revision 1.19  1997/04/08 11:59:33  HJORTMANN
 * - HJO: statt include #ifdef X.31 ...
 * Revision 1.18  1997/04/08 11:56:15  HJORTMANN
 * - HJO/MAPOM: include vergessen
 * Revision 1.17  1997/04/03 14:20:31  HJORTMANN
 * - HJO/MP: Aktivierung der Ebene1 auch bei initialem X.31 Aufbau
 * Revision 1.16  1997/04/02 10:59:26  HJORTMANN
 * - HJO: V.42bis neu (Open sofort, Aushandlung)
 * Revision 1.15  1997/03/08 00:52:57  HJORTMANN
 * - HJO: DL_DEAKT_REQ soll auch V.42bis freigeben
 * Revision 1.14  1996/11/19 11:52:09  HJORTMANN
 * - HJO/MP: DeaktivateReq mîglich im WaitD1Akt (bei transp. B2)
 * Revision 1.13  1996/11/15 13:13:40  HJORTMANN
 * - HJO/MP: reingerutschter X.31 Fehler (Aufbau) entfernt
 *
 * Revision 1.12  1996/11/04 09:55:34  HJORTMANN
 * - HJO/MP: Testausgaben ausschalten
 * Revision 1.11  1996/11/04 09:53:53  HJORTMANN
 * - HJO/MP: énderungen fÅr Datev (3.04-05)
 * Revision 1.10  1996/10/29 18:11:03  HJORTMANN
 * - HJO/MP: D2/B2/X31 nach StateDiagramm neu
 * Revision 1.9  1996/10/25 17:03:42  HJORTMANN
 * - HJO/MP: E1B_FlushTx abhÑngig vom alten(!) State
 * Revision 1.8  1996/10/24 12:24:23  HJORTMANN
 * - HJO: AKT_REQ im B-Kanal mit ParameterÅbergabe
 * Revision 1.7  1996/10/18 14:31:49  HJORTMANN
 * - HJO/MP: Messages Åberarbeitet
 * Revision 1.6  1996/10/07 12:16:33  HJORTMANN
 * - HJO/MP: B1/2 32bit Handles==Adressen, kein MEM_SubOffset...
 * Revision 1.5  1996/09/27 10:44:20  HJORTMANN
 * - HJO/MP: Umstellen auf 32bit Queue Operationen
 * Revision 1.4  1996/09/09 15:09:01  HJORTMANN
 *  -HJO: Warninglevel auch fÅr DEBUG Version
 * Revision 1.3  1996/07/30 15:37:28  DFRIEDEL
 * - Diego: Freigeben der Sendelisten im TransparentHandler fÅr DEAKT_REQ
 *          E1B_Flush im B2_DeactivateLayer1
 * Revision 1.2  1996/07/30 15:21:40  HJORTMANN
 * - HJO/MP: Bei Deaktivieren der Ebene 1 wird die TEI nur konfigurierbar
 *           entfernt (empfohlen von Zulassung DÑnemark)
 * Revision 1.1  1996/07/24 17:46:13  DFRIEDEL
 * Initial revision
\*---------------------------------------------------------------------------*/
#include "basetype.h"
#include "b2_tei.h"
#include "b2_timer.h"
#include "b2_queue.h"
#include "b2_send.h"
#include "mem_sub.h"
#include "messages.h"
#include "mdebug.h"
#include "d2_base.h"
#include "b2_reset.h"
#include "critical.h"
#include "patch.h"
#include "debug.h"
#include "b3_data.h"
/*-------------------------------------------------------------------------*\
 * PH_AKT_IND im B/D/X31-Channel.
\*-------------------------------------------------------------------------*/
static void B2_X75PhAktInd(void)
{
    switch (B2Vc_State)
    {
        case B2C_State0_Initial :
            switch (ChM_GetChannelTyp(B2Vc_ChanId))
            {
#               if defined(X31)
                case ChC_MixChanId :
                    B2Vc_State = B2C_State102_X31DeactivatedD1Activated;
                    return;
#               endif /* defined(X31) */
                case ChC_DChanId :
                    B2Ti_StopTimer();
                    B2Vc_State = (B2T_States) (D2M_IsFixedTei(B2Vc_Tei)
                                              ? B2C_State4_Disconnect
                                              : B2C_State1_D2TeiUnassigned);
                    break;
                case ChC_BChanId :
#                   if ! defined(NDEBUG)
                    CA_PRINTF( "[%x]:Tab(AktI)@%s:%s(%d)", B2Vc_ChanId,
                               Md_B2State(B2Vc_State), __FILE__, __LINE__
                             );
#                   endif /* ! defined(NDEBUG) */
                    return;
            }
            break;
        case B2C_State101_InitialPendingAkt_X25ActD1Deact :
            assert(! ChM_IsDChan(B2Vc_ChanId));
            B2Re_ResetMachineFreeListen();
            B2Ti_StopTimer();
            B2Vc_State = (B2T_States) (D2M_IsFixedTei(B2Vc_Tei)
                                      ? B2C_State4_Disconnect
                                      : B2C_State1_D2TeiUnassigned);
            return;
        case B2C_State100_InitialPendingAktEstablish :
            B2Re_ResetMachineFreeListen();
            /* FixTei? */
            if (D2M_IsFixedTei(B2Vc_Tei))
            {
                 B2Ti_StopTimer();
                 /* Notwendig fÅr B2_X75DlEstablishReq()*/
                 B2Vc_Handle = B2Vc_Ncci;
                 B2Vc_State = B2C_State4_Disconnect;
                /* DL_ESTABLISH_REQ nachtrÑglich ausfÅhren. Nur aus */
                /* State <B2C_State4_Disconnect> mîglich. */
                 B2_X75DlEstablishReq();
            }
            else
            {
               B2Te_RequestTeiFromNet(B2C_State3_D2EstablishAwaitingTei);
            }
            break;
        case B2C_State109_InitialPendingAktDeakt :
            assert(ChM_IsBChan(B2Vc_ChanId));
            B2Re_ResetMachineFreeListen();
            B2Ti_StopTimer();
            B2Vc_State = B2C_State111_B2PendingDeakt;
            return;
        case B2C_State110_InitialPendingAktEstablishRelease :
            assert(! ChM_IsBChan(B2Vc_ChanId));
            B2Re_ResetMachineFreeListen();
            B2Ti_StopTimer();
            B2Qu_ToLayerDl(DL_RELEASE_IND, B2Vc_Ncci, 0);
            B2Vc_State = (B2T_States) (D2M_IsFixedTei(B2Vc_Tei)
                                      ? B2C_State4_Disconnect
                                      : B2C_State1_D2TeiUnassigned);
            break;
        case B2C_State102_X31DeactivatedD1Activated :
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
#           if ! defined(NDEBUG)
            CA_PRINTF( "[%x]:Tab(AktI)@%s:%s(%d)", B2Vc_ChanId,
                       Md_B2State(B2Vc_State), __FILE__, __LINE__
                     );
#           endif /* ! defined(NDEBUG) */
            return;
        default :
            assert(0);
            return;
    }
#   if defined(X31) || (! defined(MOBILE))
    if (ChM_IsDChan(B2Vc_ChanId))
    {
#       if defined(X31)
        B2Co_SendToAllMixedChannels(PH_AKT_IND, 0, 0);
#       endif /* defined(X31) */
#       if defined(DTRANSP_OVER_B)
        B2Co_SendToAllDOverBChannels(PH_AKT_IND, 0, 0);
#       endif /* defined(DTRANSP_OVER_B) */
#       if ! defined(MOBILE)
        B2_D1State[B2Co_GetDAnker(B2Vc_ChanId)] = B2C_D1Connect;
#       endif /* (! defined(MOBILE)) */
    }
#   endif /* defined(X31) || (! defined(MOBILE)) */
}
/*-------------------------------------------------------------------------*\
 * DL_AKT_REQ im B/X31-Kanal. D-Kanal nur als "Subunternehmer" fÅr den
 * X31-Kanal.
\*-------------------------------------------------------------------------*/
static void B2_X75DlAktReq(void)
{
    switch (ChM_GetChannelTyp(B2Vc_ChanId))
    {
        case ChC_DChanId :
            if ( (B2Vc_State == B2C_State0_Initial)
#                if defined(MOBILE)
                 && ( B2_D1State[B2Co_GetDAnker(B2Vc_ChanId)]
                      == B2C_D1Disconnect
                    )
#                endif /* defined(MOBILE) */
               )
            {
#               if defined(MOBILE)
                B2_D1State[B2Co_GetDAnker(B2Vc_ChanId)] = B2C_D1InConnect;
#               endif /* defined(MOBILE) */
                B2Qu_ToLayer1(PH_AKT_REQ, B2Vc_Handle, 0);
                /* Starte Timer T3 auf Akt-Ind öberwachung */
                B2Ti_SetTimer(B2CTx_SpecialHandleD1AktT3);
            }
            return;
#       if defined(X31)
        case ChC_MixChanId :
            MEM_SubFree(NULL, (void *) B2Vc_Handle);
            break;
#       endif /* defined(X31) */
    }
    switch (B2Vc_State)
    {
        case B2C_State0_Initial :
            if (ChM_IsBChan(B2Vc_ChanId))
            {
                /* Mitteilung an B1, da· vom DKanal Aktivierung erfolgt. */
                B2Qu_ToLayer1(PH_AKT_REQ, B2Vc_Handle, 0);
            }
#           if ! defined(NO_BCHANNEL)
            B2Vc_Ncci = B3_NCCI_NOT_ALLOCATED;
#           endif /* ! defined(NO_BCHANNEL) */
            /* Warten das E1 PH_AKT_REQ bestÑtigt. */
            B2Vc_State = B2C_State101_InitialPendingAkt_X25ActD1Deact;
            return;
#       if defined(X31)
        case B2C_State102_X31DeactivatedD1Activated :
            assert(ChM_IsMixChan(B2Vc_ChanId));
            B2Vc_State = (B2T_States) ( D2M_IsFixedTei(B2Vc_Tei)
                                        ? B2C_State4_Disconnect
                                        : B2C_State1_D2TeiUnassigned
                                      );
            return;
#       endif
        case B2C_State111_B2PendingDeakt :
            assert(ChM_IsBChan(B2Vc_ChanId));
            B2Vc_State = B2C_State112_B2PendingDeaktAkt;
            B2Vc_AktReqParam1 = B2Vc_Handle;
            return;
#       if ! defined(NO_BCHANNEL)
        case B2C_State112_B2PendingDeaktAkt :
        case B2C_State113_B2PendingDeaktAktEstablish :
            assert(ChM_IsBChan(B2Vc_ChanId));
            /* ignore, but update the parameter */
            MEM_SubFree(NULL, (void *) B2Vc_AktReqParam1);
            B2Vc_AktReqParam1 = B2Vc_Handle;
            return;
#       endif /* ! defined(NO_BCHANNEL) */
        case B2C_State4_Disconnect :
        case B2C_State5_AwaitingEstablishUa :
        case B2C_State105_AwaitingEstablishPendingRelease :
        case B2C_State6_AwaitingReleaseUa :
        case B2C_State7_Data :
        case B2C_State8_TimerRecovery :
        case B2C_State115_B2AwaitingB3Establish :
        case B2C_State108_B2WaitFrmrResp :
#           if ! defined(NO_BCHANNEL)
            if (ChM_IsBChan(B2Vc_ChanId))
            {
                MEM_SubFree(NULL, (void *) B2Vc_Handle);
            }
#           endif /* ! defined(NO_BCHANNEL) */
            return;
        case B2C_State100_InitialPendingAktEstablish :
        case B2C_State110_InitialPendingAktEstablishRelease :
        case B2C_State101_InitialPendingAkt_X25ActD1Deact :
        case B2C_State109_InitialPendingAktDeakt :
        case B2C_State1_D2TeiUnassigned :
        case B2C_State2_D2AssignAwaitingTei :
        case B2C_State3_D2EstablishAwaitingTei :
#           if ! defined(NO_BCHANNEL)
            if (ChM_IsBChan(B2Vc_ChanId))
            {
                MEM_SubFree(NULL, (void *) B2Vc_Handle);
            }
#           endif /* ! defined(NO_BCHANNEL) */
#           if ! defined(NDEBUG)
            CA_PRINTF( "[%x]:Tab(AktR)@%s:%s(%d)", B2Vc_ChanId,
                       Md_B2State(B2Vc_State), __FILE__, __LINE__
                     );
#           endif /* ! defined(NDEBUG) */
            return;
        default :
            assert(0);
            return;
    }
}
/*-------------------------------------------------------------------------*\
 * DL_ESTABLISH_REQ im D/B/X31-Kanal
\*-------------------------------------------------------------------------*/
void B2_X75DlEstablishReq(void)
{
#   if defined(COMPRESSION)
    BOOL                     OldSendUaWithXid;
#   endif

    B2Vc_Ncci = B2Vc_Handle;
    switch (B2Vc_State)
    {
        case B2C_State0_Initial :
            switch (ChM_GetChannelTyp(B2Vc_ChanId))
            {
#               if ! defined(NO_BCHANNEL)
                case ChC_BChanId :
                    B2Qu_ToLayerDl(DL_RELEASE_IND, B2Vc_Handle, 0);
                    return;
#               endif /* ! defined(NO_BCHANNEL) */
                case ChC_DChanId :
#                   if defined(MOBILE)
                    B2Qu_ToLayer1(PH_AKT_REQ, B2Vc_Handle, 0);
                    /* Starte Timer T3 auf Akt-Ind öberwachung */
                    B2Ti_SetTimer(B2CTx_SpecialHandleD1AktT3);
#                   else /* defined(MOBILE) */
                    if ( B2_D1State[B2Co_GetDAnker(B2Vc_ChanId)]
                         == B2C_D1Disconnect
                       )
                    {
                        B2_D1State[B2Co_GetDAnker(B2Vc_ChanId)]
                                                            = B2C_D1InConnect;
                        B2Qu_ToLayer1(PH_AKT_REQ, B2Vc_Handle, 0);
                        /* Starte Timer T3 auf Akt-Ind öberwachung */
                        B2Ti_SetTimer(B2CTx_SpecialHandleD1AktT3);
                    }
#                   endif /* defined(MOBILE) */
                    B2Vc_State = B2C_State100_InitialPendingAktEstablish;
                    return;
#               if defined(X31)
                case ChC_MixChanId :
#                   if ! defined(NDEBUG)
                    CA_PRINTF( "[%x]:Tab(EstR)@%s:%s(%d)", B2Vc_ChanId,
                               Md_B2State(B2Vc_State), __FILE__, __LINE__
                             );
#                   endif /* ! defined(NDEBUG) */
                    return;
#               endif /* defined(X31) */
            }
            return;
        case B2C_State101_InitialPendingAkt_X25ActD1Deact :
            assert(! ChM_IsDChan(B2Vc_ChanId));
#           if defined(X31)
            if (ChM_IsMixChan(B2Vc_ChanId))
            {
                D2_Enqueue32( DL_AKT_REQ, B2Vc_Handle, B2Vc_Param2,
                              ChM_CreateChanId( ChC_DChanId,
                                                B2Co_GetDAnker(B2Vc_ChanId)
                                              )
                            );
            }
#           endif /* defined(X31) */
            B2Vc_State = B2C_State100_InitialPendingAktEstablish;
            return;
        case B2C_State112_B2PendingDeaktAkt :
            assert(ChM_IsBChan(B2Vc_ChanId));
            B2Vc_State = B2C_State113_B2PendingDeaktAktEstablish;
            return;
        case B2C_State1_D2TeiUnassigned :
            assert(! ChM_IsBChan(B2Vc_ChanId));
            B2Re_ResetMachineFreeListen();
            B2Te_RequestTeiFromNet(B2C_State3_D2EstablishAwaitingTei);
            return;
        case B2C_State2_D2AssignAwaitingTei :
            assert(! ChM_IsBChan(B2Vc_ChanId));
            B2Vc_State = B2C_State3_D2EstablishAwaitingTei;
            return;
        case B2C_State4_Disconnect :
            B2Re_ResetMachineFreeListen();
#           if defined(COMPRESSION)
            if ( (B2Vc_Service == B2C_ServiceX75WithV42Bis)
#                if defined(B2V42LAPM)
                 || (B2Vc_Service == B2C_ServiceX75WithV42BisLapM)
#                endif /* defined(B2V42LAPM) */
               )
            {
                if ( B2_V42bisOpen( B2Vc_ChanId, NULL, NULL, NULL, 0,
                                    B2Vc_B3IsX25
                                  )
                   )
                {
                    B2Re_ServiceWithoutV42bis(B2CRe_ServiceChange);
                }
            }
#           endif
            B2Sd_SabmStartTimerSwitchState();
            return;
        case B2C_State115_B2AwaitingB3Establish :
            assert(ChM_IsBChan(B2Vc_ChanId));
#           if defined(COMPRESSION)
            /* Ua-Info speichern. Durch Reset zerstîrt. */
            OldSendUaWithXid = B2VrTx_SendUaWithXid;
#           endif /* defined(COMPRESSION) */
            B2Re_ResetMachineFreeListen();
#           if defined(COMPRESSION)
            /* Ua-Info restaurieren */
            B2VrTx_SendUaWithXid = OldSendUaWithXid;
#           endif /* defined(COMPRESSION) */
            B2Ti_StopTimer();
            /* Im B-Kanal wurde eine Anfrage an Ebene 3 gestartet. */
            /* Das Pollbit wurde gemerkt. Scanner tÅrken. */
            B2VSc_PfBit = B2Vc_UaFBitAfterB3Ua;
            /* Jetzt hat B3 endlich akzeptiert. Sende Ua (ggf. mit Xid) */
            B2MSd_UaXid();
            /* Mitteilung an B3, da· Sabm/Ua erfolgt. */
            B2Qu_ToLayerDl(DL_ESTABLISH_IND, B2Vc_Handle, 0);
            /* Dann sollen Daten folgen */
            B2Vc_State = B2C_State7_Data;
            return;
        case B2C_State7_Data :
#       if defined(X31)
            if (ChM_IsMixChan(B2Vc_ChanId))
            {
                B2Qu_ToLayerDl(DL_ESTABLISH_IND, B2Vc_Handle, 0);
                return;
            }
#       endif
        /*--- MP: QUICK HACK wg. X.25 ---*/
        case B2C_State8_TimerRecovery :
        case B2C_State108_B2WaitFrmrResp :
            if (ChM_IsBChan(B2Vc_ChanId))
            {
                B2Qu_ToLayerDl(DL_ESTABLISH_IND, B2Vc_Handle, 0);
                return;
            }
        /*--- MP: QUICK HACK wg. X.25 ENDE ---*/
        case B2C_State113_B2PendingDeaktAktEstablish :
        case B2C_State111_B2PendingDeakt :
        case B2C_State109_InitialPendingAktDeakt :
        case B2C_State102_X31DeactivatedD1Activated :
        case B2C_State100_InitialPendingAktEstablish :
        case B2C_State110_InitialPendingAktEstablishRelease :
        case B2C_State3_D2EstablishAwaitingTei :
        case B2C_State5_AwaitingEstablishUa :
        case B2C_State105_AwaitingEstablishPendingRelease :
        case B2C_State6_AwaitingReleaseUa :
#           if ! defined(NDEBUG)
            CA_PRINTF( "[%x]:Tab(EstR)@%s:%s(%d)", B2Vc_ChanId,
                       Md_B2State(B2Vc_State), __FILE__, __LINE__
                     );
#           endif /* ! defined(NDEBUG) */
            return;
        default :
            assert(0);
            return;
    }
}
/*-------------------------------------------------------------------------*\
 * DL_RELEASE_REQ im D/B/X31-Kanal
 * Zugriff auf B2Vc_Ncci in dieser Funktion nicht erlaubt. Grund.
 * B2Vc_Ncci ist in der Regel gleich B2Vc_Handle.
 * Ausnahme : T90 ruft X25. Hier wird beim EstablishReq der richtige Handle
 *            in B2Vc_Ncci gespeichert. Die X25 verwendet aber beim
 *            abmelden einen anderen Handle. Deswegen KEIN ASSERT().
\*-------------------------------------------------------------------------*/
static void B2_X75DlReleaseReq(void)
{
    switch (B2Vc_State)
    {
        case B2C_State100_InitialPendingAktEstablish :
            if (ChM_IsBChan(B2Vc_ChanId))
            {
                B2Qu_ToLayerDl(DL_RELEASE_IND, B2Vc_Handle, 0);
                B2Vc_State = B2C_State101_InitialPendingAkt_X25ActD1Deact;
            }
            else
            {
                B2Vc_State = B2C_State110_InitialPendingAktEstablishRelease;
            }
            return;
        case B2C_State3_D2EstablishAwaitingTei :
            assert(! ChM_IsBChan(B2Vc_ChanId));
            B2Re_ResetMachineFreeListen();
            B2Ti_StopTimer();
            /* Ebene 3 bestÑtigen, da· abgebaut wird */
            B2Qu_ToLayerDl(DL_RELEASE_IND, B2Vc_Handle, 0);
            B2Vc_State = B2C_State2_D2AssignAwaitingTei;
            return;
        case B2C_State5_AwaitingEstablishUa :
            B2Vc_State = B2C_State105_AwaitingEstablishPendingRelease;
            return;
        case B2C_State108_B2WaitFrmrResp :
            assert(ChM_IsBChan(B2Vc_ChanId));
            /* Kein Break. Weiter mit <B2C_State7_Data> */
        case B2C_State7_Data :
        case B2C_State8_TimerRecovery :
            /* Flushe die Buffer und Reset Machine. */
            B2Re_ResetMachineFreeListen();
            B2Sd_DiscStartTimerSwitchState();
            return;
        case B2C_State113_B2PendingDeaktAktEstablish :
            assert(ChM_IsBChan(B2Vc_ChanId));
            B2Qu_ToLayerDl(DL_RELEASE_IND, B2Vc_Handle, 0);
            B2Vc_State = B2C_State112_B2PendingDeaktAkt;
            return;
        case B2C_State115_B2AwaitingB3Establish :
            assert(ChM_IsBChan(B2Vc_ChanId));
            B2Re_ResetMachineFreeListen();
            /* Sende DM an Remote als Antwort auf sein SABM */
            B2MSd_Dm();
            B2Ti_StopTimer();
#           if defined(COMPRESSION)
            B2Re_ServiceWithoutV42bis(B2CRe_CloseV42bisNoDisconnect);
#           endif /* defined(COMPRESSION) */
            B2Qu_ToLayerDl(DL_RELEASE_IND, B2Vc_Handle, 0);
            B2Vc_State = B2C_State4_Disconnect;
            return;
        case B2C_State6_AwaitingReleaseUa :
            /* Ignorieren -- ohne Assert() */
            return;
        case B2C_State0_Initial :
        case B2C_State110_InitialPendingAktEstablishRelease :
        case B2C_State102_X31DeactivatedD1Activated :
        case B2C_State101_InitialPendingAkt_X25ActD1Deact :
        case B2C_State109_InitialPendingAktDeakt :
        case B2C_State111_B2PendingDeakt :
        case B2C_State112_B2PendingDeaktAkt :
        case B2C_State1_D2TeiUnassigned :
        case B2C_State2_D2AssignAwaitingTei :
        case B2C_State4_Disconnect :
        case B2C_State105_AwaitingEstablishPendingRelease :
#           if ! defined(NDEBUG)
            CA_PRINTF( "[%x]:Tab(RelR)@%s:%s(%d)", B2Vc_ChanId,
                       Md_B2State(B2Vc_State), __FILE__, __LINE__
                     );
#           endif /* ! defined(NDEBUG) */
            return;
        default :
            assert(0);
            return;
    }
}
/*-------------------------------------------------------------------------*\
 * PH_DEAKT_IND im D/B/X31-Kanal
\*-------------------------------------------------------------------------*/
static void B2_X75PhDeaktInd(void)
{
    B2Re_ResetMachineFreeListen();
    B2Ti_StopTimer();
    /* <B2V_TxFinalSframeTyp> Åberlebt jeden Reset-Automatismus. */
    /* Manuell killen. */
    EnterCritical();
    B2Vc_TxFinalSframeTyp = B2C_NoFinalTxSframe;
    LeaveCritical();
    if (! D2M_IsFixedTei(B2Vc_Tei))
    {
        B2Vc_Tei = D2C_TeiBroadcast;
    }
    switch (ChM_GetChannelTyp(B2Vc_ChanId))
    {
        case ChC_DChanId :
#           if defined(X31)
            B2Co_SendToAllMixedChannels
            (PH_DEAKT_IND, (USHORT) B2Vc_Handle, (USHORT) B2Vc_Param2);
#           endif /* defined(X31) */
#           if defined(DTRANSP_OVER_B)
            B2Co_SendToAllDOverBChannels
            (PH_DEAKT_IND, (USHORT) B2Vc_Handle, (USHORT) B2Vc_Param2);
#           endif /* defined(DTRANSP_OVER_B) */
            B2_D1State[B2Co_GetDAnker(B2Vc_ChanId)] = B2C_D1Disconnect;
            switch (B2Vc_State)
            {
                case B2C_State100_InitialPendingAktEstablish :
                case B2C_State110_InitialPendingAktEstablishRelease :
                case B2C_State3_D2EstablishAwaitingTei :
                case B2C_State5_AwaitingEstablishUa :
                case B2C_State105_AwaitingEstablishPendingRelease :
                case B2C_State6_AwaitingReleaseUa :
                case B2C_State7_Data :
                case B2C_State8_TimerRecovery :
                    B2Qu_ToLayerDl(DL_RELEASE_IND, B2Vc_Ncci, B2Vc_Handle);
                    /* Kein Break. Weiter mit <B2C_State4_Disconnect> */
                case B2C_State0_Initial :
                case B2C_State1_D2TeiUnassigned :
                case B2C_State2_D2AssignAwaitingTei :
                case B2C_State4_Disconnect :
                    B2Vc_State = B2C_State0_Initial;
                    return;
                case B2C_State109_InitialPendingAktDeakt :
                case B2C_State111_B2PendingDeakt :
                case B2C_State112_B2PendingDeaktAkt :
                case B2C_State113_B2PendingDeaktAktEstablish :
                    B2Qu_ToLayerDl(DL_DEAKT_IND, 0, 0);
                    /* weiter mit <B2C_State102_X31DeactivatedD1Activated>. */
                case B2C_State102_X31DeactivatedD1Activated :
                case B2C_State101_InitialPendingAkt_X25ActD1Deact :
                case B2C_State115_B2AwaitingB3Establish :
                case B2C_State108_B2WaitFrmrResp :
#                   if ! defined(NDEBUG)
                    CA_PRINTF( "[%x]:Tab(DeaktI)@%s:%s(%d)", B2Vc_ChanId,
                               Md_B2State(B2Vc_State), __FILE__, __LINE__
                             );
#                   endif /* ! defined(NDEBUG) */
                    return;
                default :
                    assert(0);
                    return;
            }
#       if ! defined(NO_BCHANNEL)
        case ChC_BChanId :
            switch (B2Vc_State)
            {
                case B2C_State111_B2PendingDeakt :
#                   if defined(COMPRESSION)
                    B2Re_ServiceWithoutV42bis(B2CRe_CloseV42bisNoDisconnect);
#                   endif /* defined(COMPRESSION) */
                    B2_TransparentFinishPendingReleaseInd();
                    B2Qu_ToLayerDl(DL_DEAKT_IND, 0, 0);
                    B2_TransparentCheckPendingCrFreeReq();
                    B2Vc_State = B2C_State0_Initial;
                    return;
                case B2C_State109_InitialPendingAktDeakt :
                    B2Qu_ToLayerDl(DL_DEAKT_IND, 0, 0);
                    B2Vc_State = B2C_State0_Initial;
                    return;
                case B2C_State4_Disconnect :
                    assert(! B2Vc_PendingCrFreeReq);
                    /* Weiter mit <B2C_State101_InitialPendingAkt_...> */
                case B2C_State101_InitialPendingAkt_X25ActD1Deact :
                    B2Vc_State = B2C_State0_Initial;
                    return;
                case B2C_State5_AwaitingEstablishUa :
                case B2C_State105_AwaitingEstablishPendingRelease :
                case B2C_State115_B2AwaitingB3Establish :
                case B2C_State7_Data :
                case B2C_State8_TimerRecovery :
                case B2C_State108_B2WaitFrmrResp :
                    assert(! B2Vc_PendingCrFreeReq);
                    /* Weiter mit <B2C_State6_AwaitingReleaseUa> */
                case B2C_State6_AwaitingReleaseUa :
                case B2C_State100_InitialPendingAktEstablish :
#                   if defined(COMPRESSION)
                    B2Re_ServiceWithoutV42bis(B2CRe_CloseV42bisNoDisconnect);
#                   endif /* defined(COMPRESSION) */
                    B2Qu_ToLayerDl(DL_RELEASE_IND, B2Vc_Ncci, B2Vc_Handle);
                    B2Vc_State = B2C_State0_Initial;
                    return;
                case B2C_State112_B2PendingDeaktAkt :
                    B2_TransparentFinishPendingReleaseInd();
                    B2Qu_ToLayerDl(DL_DEAKT_IND, 0, 0);
                    B2_TransparentCheckPendingCrFreeReq();
                    /* Notwendig, da <B2Co_ProtocolActivate> abfragt */
                    B2Vc_State = B2C_State4_Disconnect;
                    B2Co_ProtocolActivate
                    (B2Vc_ChanId, (_cap20_proto *) B2Vc_AktReqParam1);
                    /* Durch <B2Co_ProtocolActivate> jetzt evtl Transparent */
                    B2Qu_ToLayer1(PH_AKT_REQ, B2Vc_AktReqParam1, 0);
                    B2Vc_Ncci = B3_NCCI_NOT_ALLOCATED;
                    B2Vc_State = B2C_State101_InitialPendingAkt_X25ActD1Deact;
                    B2Vc_AktReqParam1 = 0;
                    return;
                case B2C_State113_B2PendingDeaktAktEstablish :
                    B2_TransparentFinishPendingReleaseInd();
                    B2Qu_ToLayerDl(DL_DEAKT_IND, 0, 0);
                    B2_TransparentCheckPendingCrFreeReq();
                    /* Notwendig, da <B2Co_ProtocolActivate> abfragt */
                    B2Vc_State = B2C_State4_Disconnect;
                    B2Co_ProtocolActivate
                    (B2Vc_ChanId, (_cap20_proto *) B2Vc_AktReqParam1);
                    /* Durch <B2Co_ProtocolActivate> jetzt evtl Transparent */
                    B2Qu_ToLayer1(PH_AKT_REQ, B2Vc_AktReqParam1, 0);
                    B2Vc_Ncci = B3_NCCI_NOT_ALLOCATED;
                    B2Vc_State = B2C_State100_InitialPendingAktEstablish;
                    B2Vc_AktReqParam1 = 0;
                    return;
                case B2C_State0_Initial :
                case B2C_State110_InitialPendingAktEstablishRelease :
                case B2C_State102_X31DeactivatedD1Activated :
                case B2C_State1_D2TeiUnassigned :
                case B2C_State2_D2AssignAwaitingTei :
                case B2C_State3_D2EstablishAwaitingTei :
#                   if ! defined(NDEBUG)
                    CA_PRINTF( "[%x]:Tab(DeaktI)@%s:%s(%d)", B2Vc_ChanId,
                               Md_B2State(B2Vc_State), __FILE__, __LINE__
                             );
#                   endif /* ! defined(NDEBUG) */
                    return;
                default :
                    assert(0);
                    return;
            }
#       endif /* ! defined(NO_BCHANNEL) */
#       if defined(X31)
        case ChC_MixChanId :
            switch (B2Vc_State)
            {
                case B2C_State102_X31DeactivatedD1Activated :
                    B2Vc_State = B2C_State0_Initial;
                    return;
                case B2C_State110_InitialPendingAktEstablishRelease :
                case B2C_State3_D2EstablishAwaitingTei :
                case B2C_State5_AwaitingEstablishUa :
                case B2C_State105_AwaitingEstablishPendingRelease :
                case B2C_State7_Data :
                case B2C_State8_TimerRecovery :
                    /* Weiter mit <B2C_State6_AwaitingReleaseUa> */
                    assert(! B2Vc_PendingCrFreeReq);
                case B2C_State6_AwaitingReleaseUa :
                case B2C_State100_InitialPendingAktEstablish :
                    B2Qu_ToLayerDl(DL_RELEASE_IND, B2Vc_Ncci, B2Vc_Handle);
                    /* Weiter mit <B2C_State4_Disconnect> */
                case B2C_State1_D2TeiUnassigned :
                case B2C_State2_D2AssignAwaitingTei :
                case B2C_State4_Disconnect :
                    B2Vc_State = B2C_State101_InitialPendingAkt_X25ActD1Deact;
                    return;
                case B2C_State0_Initial :
                    /* Ignorieren */
                    return;
                case B2C_State111_B2PendingDeakt :
                case B2C_State112_B2PendingDeaktAkt :
                case B2C_State113_B2PendingDeaktAktEstablish :
                    B2_TransparentCheckPendingCrFreeReq();
                    /* Weiter mit <B2C_State101_InitialPendingAkt_..> */
                case B2C_State101_InitialPendingAkt_X25ActD1Deact :
                case B2C_State109_InitialPendingAktDeakt :
                case B2C_State115_B2AwaitingB3Establish :
                case B2C_State108_B2WaitFrmrResp :
#                   if ! defined(NDEBUG)
                    CA_PRINTF( "[%x]:Tab(DeaktI)@%s:%s(%d)", B2Vc_ChanId,
                               Md_B2State(B2Vc_State), __FILE__, __LINE__
                             );
#                   endif /* ! defined(NDEBUG) */
                    return;
                default :
                    assert(0);
                    return;
            }
#       endif /* defined(X31) */
    }
}
/*-------------------------------------------------------------------------*\
 * DL_DEAKT_REQ im B/X31-Kanal.
\*-------------------------------------------------------------------------*/
static void B2_X75DlDeaktReq(void)
{
#   if ! defined(NO_BCHANNEL)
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
#   endif /* ! defined(NO_BCHANNEL) */
    B2Re_ResetMachineFreeListen();
    B2Ti_StopTimer();
    switch (ChM_GetChannelTyp(B2Vc_ChanId))
    {
        case ChC_DChanId :
            B2Qu_ToLayerDl(DL_DEAKT_IND, 0, 0);
#           if ! defined(NDEBUG)
            CA_PRINTF( "[%x]:Tab(DeaktR)@%s:%s(%d)", B2Vc_ChanId,
                       Md_B2State(B2Vc_State), __FILE__, __LINE__
                     );
#           endif /* ! defined(NDEBUG) */
            return;
#       if ! defined(NO_BCHANNEL)
        case ChC_BChanId :
            /* <B2V_TxFinalSframeTyp> Åberlebt jeden Reset-Automatismus. */
            /* Manuell killen. */
            EnterCritical();
            B2Vc_TxFinalSframeTyp = B2C_NoFinalTxSframe;
            LeaveCritical();
            switch (B2Vc_State)
            {
                case B2C_State100_InitialPendingAktEstablish :
                    B2Qu_ToLayerDl(DL_RELEASE_IND, B2Vc_Ncci, 1);
                    /* Weiter mit <B2C_State101_InitialPendingAkt_...> */
                case B2C_State101_InitialPendingAkt_X25ActD1Deact :
                    B2Qu_ToLayer1(PH_DEAKT_REQ, B2Vc_Handle, 0);
                    B2Vc_State = B2C_State109_InitialPendingAktDeakt;
                    return;
                case B2C_State5_AwaitingEstablishUa :
                case B2C_State115_B2AwaitingB3Establish :
                case B2C_State7_Data :
                case B2C_State8_TimerRecovery :
                case B2C_State108_B2WaitFrmrResp :
                    assert(! B2Vc_PendingCrFreeReq);
                    /* Weiter mit <B2C_State6_AwaitingReleaseUa> */
                case B2C_State6_AwaitingReleaseUa :
                case B2C_State105_AwaitingEstablishPendingRelease :
#                   if defined(C_PASSIV)
                    E1B_FlushTxRx(B2Vc_ChanId);
#                   endif
                    B2Qu_ToLayer1(PH_DEAKT_REQ, B2Vc_Handle, 0);
                    B2_TransparentSetPendingReleaseIndInfo(1);
                    B2Vc_State = B2C_State111_B2PendingDeakt;
#                   if ! defined(NO_BCHANNEL)
                    assert(ChM_IsBChan(B2Vc_ChanId));
                    MEM_SubFree(NULL, (void *) B2Vc_AktReqParam1);
#                   endif /* ! defined(NO_BCHANNEL) */
                    return;
                case B2C_State113_B2PendingDeaktAktEstablish :
                    B2_TransparentSetPendingReleaseIndInfo(1);
                    /* Keine Break. Goto <B2C_State112_B2PendingDeaktAkt> */
                case B2C_State112_B2PendingDeaktAkt :
                    B2Vc_State = B2C_State111_B2PendingDeakt;
#                   if ! defined(NO_BCHANNEL)
                    assert(ChM_IsBChan(B2Vc_ChanId));
                    MEM_SubFree(NULL, (void *) B2Vc_AktReqParam1);
#                   endif /* ! defined(NO_BCHANNEL) */
                    return;
                case B2C_State4_Disconnect :
                    B2Qu_ToLayer1(PH_DEAKT_REQ, B2Vc_Handle, 0);
                    assert(! B2Vc_PendingCrFreeReq);
                    B2Vc_State = B2C_State111_B2PendingDeakt;
                    return;
                case B2C_State0_Initial :
                    assert(! B2Vc_PendingCrFreeReq);
                    B2Qu_ToLayerDl(DL_DEAKT_IND, 0, 0);
                    return;
                case B2C_State110_InitialPendingAktEstablishRelease :
                case B2C_State102_X31DeactivatedD1Activated :
                case B2C_State111_B2PendingDeakt :
                case B2C_State1_D2TeiUnassigned :
                case B2C_State2_D2AssignAwaitingTei :
                case B2C_State3_D2EstablishAwaitingTei :
                    assert(! B2Vc_PendingCrFreeReq);
                    /* Weiter mit <B2C_State109_InitialPendingAktDeakt> */
                case B2C_State109_InitialPendingAktDeakt :
                    B2Qu_ToLayerDl(DL_DEAKT_IND, 0, 0);
#                   if ! defined(NDEBUG)
                    CA_PRINTF( "[%x]:Tab(DeaktR)@%s:%s(%d)", B2Vc_ChanId,
                               Md_B2State(B2Vc_State), __FILE__, __LINE__
                             );
#                   endif /* ! defined(NDEBUG) */
                    return;
                default :
                    assert(0);
                    return;
            }
#       endif /* ! defined(NO_BCHANNEL) */
#       if defined(X31)
        case ChC_MixChanId :
            assert(! B2Vc_PendingCrFreeReq);
            switch (B2Vc_State)
            {
                case B2C_State101_InitialPendingAkt_X25ActD1Deact :
                    B2Vc_State = B2C_State0_Initial;
                    B2Qu_ToLayerDl(DL_DEAKT_IND, 0, 0);
                    return;
                case B2C_State100_InitialPendingAktEstablish :
                case B2C_State110_InitialPendingAktEstablishRelease :
                case B2C_State3_D2EstablishAwaitingTei :
                case B2C_State5_AwaitingEstablishUa :
                case B2C_State105_AwaitingEstablishPendingRelease :
                case B2C_State6_AwaitingReleaseUa :
                case B2C_State7_Data :
                case B2C_State8_TimerRecovery :
                    B2Qu_ToLayerDl(DL_RELEASE_IND, B2Vc_Ncci, 1);
                    /* Goto <B2C_State1_D2TeiUnassigned> */
                case B2C_State1_D2TeiUnassigned :
                case B2C_State2_D2AssignAwaitingTei :
                case B2C_State4_Disconnect :
                    B2Vc_State = B2C_State102_X31DeactivatedD1Activated;
                    B2Qu_ToLayerDl(DL_DEAKT_IND, 0, 0);
                    return;
                case B2C_State0_Initial :
                case B2C_State102_X31DeactivatedD1Activated :
                    B2Qu_ToLayerDl(DL_DEAKT_IND, 0, 0);
                    /* Goto <B2C_State109_InitialPendingAktDeakt> */
                case B2C_State109_InitialPendingAktDeakt :
                case B2C_State111_B2PendingDeakt :
                case B2C_State112_B2PendingDeaktAkt :
                case B2C_State113_B2PendingDeaktAktEstablish :
                case B2C_State115_B2AwaitingB3Establish :
                case B2C_State108_B2WaitFrmrResp :
#                   if ! defined(NDEBUG)
                    CA_PRINTF( "[%x]:Tab(DeaktR)@%s:%s(%d)", B2Vc_ChanId,
                               Md_B2State(B2Vc_State), __FILE__, __LINE__
                             );
#                   endif /* ! defined(NDEBUG) */
                    return;
                default :
                    assert(0);
                    return;
            }
#       endif /* defined(X31) */
    }
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void B2_X75DlResetReq(void)
{
    assert(B2Vc_Ncci == B2Vc_Handle);
    assert(! B2Vr_ResetReqWait);
    switch (B2Vc_State)
    {
        case B2C_State7_Data :
        case B2C_State8_TimerRecovery :
        case B2C_State108_B2WaitFrmrResp :
            B2Tx_StartResetCondition();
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
        case B2C_State115_B2AwaitingB3Establish :
            /* Ignorieren */
            return;
        default :
            assert(0);
            return;
    }
}
/*-------------------------------------------------------------------------*\
 * DL_SET_TIMER_REQ im D/B/X31-Kanal
\*-------------------------------------------------------------------------*/
#ifdef _transputer
static void B2_X75DlSetTimerReq(void)
{
    switch (B2Vc_State)
    {
        case B2C_State7_Data :
        case B2C_State8_TimerRecovery :
        case B2C_State108_B2WaitFrmrResp :
            /* Timer konnte nicht gesetzt werden. Deshalb sollte das */
            /* schnellstens nachgeholt werden */
            B2Ti_SetTimer(B2Vc_Handle);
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
        case B2C_State115_B2AwaitingB3Establish :
            /* Ignorieren */
            return;
        default :
            assert(0);
            return;
    }
}
#endif /* _transputer */
/*-------------------------------------------------------------------------*\
 * PH_DATA_CONF im D/B/X31-Kanal
\*-------------------------------------------------------------------------*/
static void B2_X75PhDataConf(void)
{
#   if defined(DTRANSP_OVER_B)
    B2TTx_PendingFrames      *B2Tx_FrameInfo;
    USHORT                   Param;
    int32                    Param2;

    if (! ChM_IsDChan(B2Vc_ChanId))
    {
        /* FÅr die Katz, da alles statisch ist oder extern bestÑtigt wird. */
        return;
    }
    /* Testen ob es eine Pending Frame im DOverB-Chan gibt, dass dem */
    /* Handle dieser PhDataConf entspricht */
    Param = (USHORT) B2Vc_Handle;
    Param2 = B2Vc_Param2;
    B2Co_SelectChanInfo(ChC_IsDOverBChan);
    B2Vc_Handle = Param;
    B2Vc_Param2 = Param2;
    B2Vc_Message = PH_DATA_CONF;
    B2Tx_FrameInfo = Liste_SelectFirst(B2VrTx_PendingConf);
    if ( B2Tx_FrameInfo
         == ((B2TTx_PendingFrames *) QUEUE_Param2Ptr(B2Vc_Handle))
       )
    {
        B2_TransparentDlDataConf();
    }
#   endif /* defined(DTRANSP_OVER_B) */
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
B2T_Dispatcher               B2_X75DispatcherTable[]
                             = {
                                 {DL_DATA_REQ, B2Tx_DataReq},
                                 {DL_READY_REQ, B2Rx_ReadyReq},
                                 {TIMER_IND, B2Ti_TimerInd},
                                 {PH_DATA_IND, B2Rx_DataInd},
                                 {PH_INVAL_DATA_IND, B2Rx_InvalDataInd},
                                 {PH_DATA_CONF, B2_X75PhDataConf},
                                 {DL_AKT_REQ, B2_X75DlAktReq},
                                 {DL_ESTABLISH_REQ, B2_X75DlEstablishReq},
                                 {DL_DEAKT_REQ, B2_X75DlDeaktReq},
                                 {DL_RELEASE_REQ, B2_X75DlReleaseReq},
                                 {PH_AKT_IND, B2_X75PhAktInd},
                                 {PH_DEAKT_IND, B2_X75PhDeaktInd},
                                 {DL_RESET_REQ, B2_X75DlResetReq},
#                                if (! defined(NO_BCHANNEL))
                                 {DL_CR_FREE_REQ, B2_TransparentDlCrFreeReq},
#                                endif /* (! defined(NO_BCHANNEL)) */
#                                ifdef _transputer
                                 {DL_SET_TIMER_REQ, B2_X75DlSetTimerReq},
#                                endif /* _transputer */
                                 {DL_CHECK_TEI_REQ, B2Te_DlCheckTeiReq},
                                 {DL_TEI_DENIED_REQ, B2Te_DlTeiDeniedReq},
                                 {DL_TEI_REMOVE_REQ, B2Te_DlTeiRemoveReq},
                                 {DL_TEI_ASSIGN_REQ, B2Te_DlTeiAssignReq},
                                 {MSG_FKT_NOP, NULL}
                               };
