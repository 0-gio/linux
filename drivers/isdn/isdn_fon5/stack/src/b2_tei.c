/*---------------------------------------------------------------------------*\

 * $Id: b2_tei.c 1.8 2005/02/10 13:39:57Z MPlein Exp $

 * $Log: b2_tei.c $
 * Revision 1.8  2005/02/10 13:39:57Z  MPlein
 * -MP:Warnings
 * Revision 1.7  2004/08/04 11:38:07Z  MPlein
 * -MP: B2State101* umbenannt - in X31 andere Bedeutung als sonst
 * Revision 1.6  2000/07/10 14:22:33Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.5  1999/09/06 13:10:40Z  HJOrtmann
 * - HJO/MP: Parameter E3->E2->E3 (f¸r NCCI/sp‰ter PLCI),
 *            DATA_ Messages mit Connection Identifier
 * Revision 1.4  1999/06/11 09:21:01  MPommerenke
 * - Sven/MaPom: ƒnderung f¸r Fritz!X  / no bchan
 * Revision 1.3  1999/03/30 11:21:27  HJOrtmann
 * - HJO/MP: AutoFrame jetzt auch mit V.42bis Compression
 * Revision 1.2  1999/02/25 13:49:27  HJOrtmann
 * - HJO: warnings reduziert
 * Revision 1.1  1998/01/16 14:10:42  HJOrtmann
 * Initial revision

\*---------------------------------------------------------------------------*/
#include "basetype.h"
#include "b2_queue.h"
#include "b2_send.h"
#include "b2_timer.h"
#include "d2_base.h"
#include "b2_reset.h"
#include "messages.h"
#include "b2_tei.h"
#include "debug.h"
#include "mdebug.h"
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void B2Te_RequestTeiFromNet
     (B2T_States             NewState)
{
    B2VrTx_Q921ReferenceNumber = B2MBu_RandomNumber();
    B2Sd_UiTei( B2VrTx_Q921ReferenceNumber, B2CSc_Q921TeiIdRequest,
                D2C_TeiBroadcast
              );
    B2Ti_SetTimer(B2CTx_SpecialHandleTeiAssignT202);
    B2Vc_State = NewState;
}
/*-------------------------------------------------------------------------*\
 * Auch bei fixed Tei wird die Tei runtergefahren
\*-------------------------------------------------------------------------*/
void B2Te_RemoveTei
     (USHORT                 ActionIndicator)
{
    /* Broadcast oder eigene Tei zulassen */
    if ( (! D2M_IsBroadcastTei(ActionIndicator))
         && (ActionIndicator != B2Vc_Tei)
       )
    {
        return;
    }
    switch (B2Vc_State)
    {
        case B2C_State5_AwaitingEstablishUa :
        case B2C_State7_Data :
        case B2C_State8_TimerRecovery :
            B2Qu_ToLayerDl(DL_RELEASE_IND, B2Vc_Ncci, 2);
            /* Zerstîrt u.a. die Referenznummer ! */
            B2Re_ResetMachineFreeListen();
            if (D2M_IsFixedTei(B2Vc_Tei))
            {
                B2Ti_StopTimer();
                B2Vc_State = B2C_State4_Disconnect;
                return;
            }
            /* Nur noch auf Broadcasts reagieren */
            B2Vc_Tei = D2C_TeiBroadcast;
            /* ETS 300 125:1991 S.62 5.3.4 */
            B2Te_RequestTeiFromNet(B2C_State3_D2EstablishAwaitingTei);
            return;
        case B2C_State6_AwaitingReleaseUa :
        case B2C_State105_AwaitingEstablishPendingRelease :
            B2Qu_ToLayerDl(DL_RELEASE_IND, B2Vc_Ncci, 2);
            /* Kein Break. Weiter <B2C_State4_Disconnect> */
        case B2C_State4_Disconnect :
            /* Zerstîrt u.a. die Referenznummer ! */
            B2Re_ResetMachineFreeListen();
            if (D2M_IsFixedTei(B2Vc_Tei))
            {
                B2Ti_StopTimer();
                B2Vc_State = B2C_State4_Disconnect;
                return;
            }
            /* Nur noch auf Broadcasts reagieren */
            B2Vc_Tei = D2C_TeiBroadcast;
            /* ETS 300 125:1991 S.62 5.3.4 */
            B2Te_RequestTeiFromNet(B2C_State2_D2AssignAwaitingTei);
            return;
        case B2C_State101_InitialPendingAkt_X25ActD1Deact :
        case B2C_State102_X31DeactivatedD1Activated :
            /* Ignorieren */
            return;
        case B2C_State0_Initial :
        case B2C_State100_InitialPendingAktEstablish :
        case B2C_State110_InitialPendingAktEstablishRelease :
        case B2C_State109_InitialPendingAktDeakt :
        case B2C_State111_B2PendingDeakt :
        case B2C_State112_B2PendingDeaktAkt :
        case B2C_State113_B2PendingDeaktAktEstablish :
        case B2C_State1_D2TeiUnassigned :
        case B2C_State2_D2AssignAwaitingTei :
        case B2C_State3_D2EstablishAwaitingTei :
        case B2C_State115_B2AwaitingB3Establish :
        case B2C_State108_B2WaitFrmrResp :
#           if ! defined(NDEBUG)
            CA_PRINTF( "[%x]:Tab(RemoveTei)@%s:%s(%d)", B2Vc_ChanId,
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
 * <B2Vc_Handle> enthÑlt den Inhalt von <B2VSc_ActionIndicator>
 * des DlCheckTeiReq-Frames. <B2Vc_Param2> enthÑlt Inhalt von
 * <B2VSc_ReferenceNumber>.
\*-------------------------------------------------------------------------*/
void B2Te_DlTeiRemoveReq(void)
{
    B2Te_RemoveTei((USHORT) B2Vc_Handle);
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void B2Te_DlTeiAssignReqInternal
       ( USHORT              ActionIndicator,
         USHORT              ReferenceNumber
       )
{
    assert(D2M_IsAutomaticTei(ActionIndicator));
    switch (B2Vc_State)
    {
        case B2C_State2_D2AssignAwaitingTei :
        case B2C_State3_D2EstablishAwaitingTei :
            /* Tei assigned fÅr uns ? */
            if (ReferenceNumber != B2VrTx_Q921ReferenceNumber)
            {
                return;
            }
            /* Neue ReferenceNumber ermitteln */
            B2VrTx_Q921ReferenceNumber = B2MBu_RandomNumber();
            /* Im Ai steht die zugewiesene Tei */
        	if (! D2M_IsFixedTei(B2Vc_Tei)) {
        	    B2Vc_Tei = (B2T_Tei) ActionIndicator;
			}
			B2Ti_StopTimer();
            if (B2Vc_State == B2C_State3_D2EstablishAwaitingTei)
            {
                B2Vc_State = B2C_State4_Disconnect;
                /* DL_ESTABLISH_REQ nachtrÑglich ausfÅhren. Nur aus */
                /* State <B2C_State4_Disconnect> mîglich. */
                B2_X75DlEstablishReq();
                return;
            }
            B2Vc_State = B2C_State4_Disconnect;
            return;
        case B2C_State4_Disconnect :
        case B2C_State5_AwaitingEstablishUa :
        case B2C_State105_AwaitingEstablishPendingRelease :
        case B2C_State6_AwaitingReleaseUa :
        case B2C_State7_Data :
        case B2C_State8_TimerRecovery :
            /* ETS 300 125:1991 Seite 59. Absatz 4 (A user side...) */
            /* verlangt Tei-Remove bei AI=eigener Tei. */
            if (ActionIndicator == B2Vc_Tei)
            {
                B2Te_RemoveTei(ActionIndicator);
            }
            return;
        case B2C_State1_D2TeiUnassigned :
        case B2C_State101_InitialPendingAkt_X25ActD1Deact :
        case B2C_State102_X31DeactivatedD1Activated :
            /* Ignorieren */
            return;
        case B2C_State0_Initial :
        case B2C_State100_InitialPendingAktEstablish :
        case B2C_State110_InitialPendingAktEstablishRelease :
        case B2C_State109_InitialPendingAktDeakt :
        case B2C_State111_B2PendingDeakt :
        case B2C_State112_B2PendingDeaktAkt :
        case B2C_State113_B2PendingDeaktAktEstablish :
        case B2C_State115_B2AwaitingB3Establish :
        case B2C_State108_B2WaitFrmrResp :
#           if ! defined(NDEBUG)
            CA_PRINTF( "[%x]:Tab(TeiAssign)@%s:%s(%d)", B2Vc_ChanId,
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
 * <B2Vc_Handle> enthÑlt den Inhalt von <B2VSc_ActionIndicator>
 * des DlCheckTeiReq-Frames. <B2Vc_Param2> enthÑlt Inhalt von
 * <B2VSc_ReferenceNumber>.
\*-------------------------------------------------------------------------*/
void B2Te_DlTeiAssignReq(void)
{
    B2Te_DlTeiAssignReqInternal((USHORT) B2Vc_Handle, (USHORT) B2Vc_Param2);
}
/*-------------------------------------------------------------------------*\
 * <B2Vc_Handle> enthÑlt den Inhalt von <B2VSc_ActionIndicator>
 * des DlCheckTeiReq-Frames. <B2Vc_Param2> ist unused
\*-------------------------------------------------------------------------*/
static void B2Te_DlCheckTeiReqInternal
       (USHORT               ActionIndicator)
{
    switch (B2Vc_State)
    {
        case B2C_State4_Disconnect :
        case B2C_State5_AwaitingEstablishUa :
        case B2C_State105_AwaitingEstablishPendingRelease :
        case B2C_State6_AwaitingReleaseUa :
        case B2C_State7_Data :
        case B2C_State8_TimerRecovery :
            if ( (ActionIndicator == B2Vc_Tei)
                 || D2M_IsBroadcastTei(ActionIndicator)
               )
            {
                B2Sd_UiTei( B2MBu_RandomNumber(), B2CSc_Q921TeiCheckResponse,
                            B2Vc_Tei
                          );
            }
            return;
        case B2C_State0_Initial :
        case B2C_State1_D2TeiUnassigned :
        case B2C_State2_D2AssignAwaitingTei :
        case B2C_State3_D2EstablishAwaitingTei :
        case B2C_State100_InitialPendingAktEstablish :
        case B2C_State110_InitialPendingAktEstablishRelease :
        case B2C_State109_InitialPendingAktDeakt :
        case B2C_State111_B2PendingDeakt :
        case B2C_State112_B2PendingDeaktAkt :
        case B2C_State113_B2PendingDeaktAktEstablish :
        case B2C_State115_B2AwaitingB3Establish :
        case B2C_State108_B2WaitFrmrResp :
        case B2C_State101_InitialPendingAkt_X25ActD1Deact :
        case B2C_State102_X31DeactivatedD1Activated :
            /* Ignorieren, was vorher ERROR, kann durch den Messageflu· */
            /* jetzt Åberholt sein --- Statewechsel */
            return;
        default :
            assert(0);
            return;
    }
}
/*-------------------------------------------------------------------------*\
 * <B2Vc_Handle> enthÑlt den Inhalt von <B2VSc_ActionIndicator>
 * des DlCheckTeiReq-Frames. <B2Vc_Param2> ist unused
\*-------------------------------------------------------------------------*/
void B2Te_DlCheckTeiReq(void)
{
    B2Te_DlCheckTeiReqInternal((USHORT) B2Vc_Handle);
}
/*-------------------------------------------------------------------------*\
 * <B2Vc_Handle> enthÑlt den Inhalt von <B2VSc_ActionIndicator>
 * des DlCheckTeiReq-Frames. <B2Vc_Param2> enthÑlt Inhalt von
 * <B2VSc_ReferenceNumber>.
\*-------------------------------------------------------------------------*/
void B2Te_DlTeiDeniedReq(void)
{
    switch (B2Vc_State)
    {
        case B2C_State2_D2AssignAwaitingTei :
            B2Vc_State = B2C_State1_D2TeiUnassigned;
            return;
        case B2C_State1_D2TeiUnassigned :
        case B2C_State3_D2EstablishAwaitingTei :
        case B2C_State4_Disconnect :
        case B2C_State5_AwaitingEstablishUa :
        case B2C_State105_AwaitingEstablishPendingRelease :
        case B2C_State6_AwaitingReleaseUa :
        case B2C_State7_Data :
        case B2C_State8_TimerRecovery :
        case B2C_State101_InitialPendingAkt_X25ActD1Deact :
        case B2C_State102_X31DeactivatedD1Activated :
            /* Ignorieren */
            return;
        case B2C_State0_Initial :
        case B2C_State100_InitialPendingAktEstablish :
        case B2C_State110_InitialPendingAktEstablishRelease :
        case B2C_State109_InitialPendingAktDeakt :
        case B2C_State111_B2PendingDeakt :
        case B2C_State112_B2PendingDeaktAkt :
        case B2C_State113_B2PendingDeaktAktEstablish :
        case B2C_State115_B2AwaitingB3Establish :
        case B2C_State108_B2WaitFrmrResp :
#           if ! defined(NDEBUG)
            CA_PRINTF( "[%x]:Tab(TeiDenied)@%s:%s(%d)", B2Vc_ChanId,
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
 *
\*-------------------------------------------------------------------------*/
void B2Te_TeiHandler(void)
{
    assert(ChM_IsDChan(B2Vc_ChanId));
    switch (B2VSc_Message)
    {
        /* Ui fehlerhaft/unvollstÑndig/zuviel oder sonstwie rottig ? */
        case B2CSc_Q921TeiInfoInvalid :
            #if MDebug_Tei
            CA_PRINTF( "[%x]:TeiInval:%s", B2Vc_ChanId,
                       Md_B2State(B2Vc_State)
                     );
            #endif /* MDebug_Tei */
            /* Freeframe ist TRUE. */
            return;
        case B2CSc_Q921TeiIdDenied :
            #if MDebug_Tei
            CA_PRINTF( "[%x]:TeiDenied:%s Ai=%x RNr=%x", B2Vc_ChanId,
                       Md_B2State(B2Vc_State), B2VSc_ActionIndicator,
                       B2VSc_ReferenceNumber
                     );
            #endif /* MDebug_Tei */
            switch (B2Vc_State)
            {
                case B2C_State2_D2AssignAwaitingTei :
                    B2Vc_State = B2C_State1_D2TeiUnassigned;
                    /* Kein Break. Weiter <B2C_State1_D2TeiUnassigned> */
                case B2C_State1_D2TeiUnassigned :
                case B2C_State3_D2EstablishAwaitingTei :
                case B2C_State4_Disconnect :
                case B2C_State5_AwaitingEstablishUa :
                case B2C_State105_AwaitingEstablishPendingRelease :
                case B2C_State6_AwaitingReleaseUa :
                case B2C_State7_Data :
                case B2C_State8_TimerRecovery :
#                   if defined(X31)
                    B2Co_SendToAllMixedChannels
                    ( DL_TEI_DENIED_REQ, B2VSc_ActionIndicator,
                      B2VSc_ReferenceNumber
                    );
#                   endif /* defined(X31) */
                    return;
                case B2C_State101_InitialPendingAkt_X25ActD1Deact :
                case B2C_State102_X31DeactivatedD1Activated :
                    /* Ignorieren */
                    return;
                case B2C_State0_Initial :
                case B2C_State100_InitialPendingAktEstablish :
                case B2C_State110_InitialPendingAktEstablishRelease :
                case B2C_State109_InitialPendingAktDeakt :
                case B2C_State111_B2PendingDeakt :
                case B2C_State112_B2PendingDeaktAkt :
                case B2C_State113_B2PendingDeaktAktEstablish :
                case B2C_State115_B2AwaitingB3Establish :
                case B2C_State108_B2WaitFrmrResp :
#                   if ! defined(NDEBUG)
                    CA_PRINTF( "[%x]:Tab(TeiDeniedHdl)@%s:%s(%d)",
                               B2Vc_ChanId, Md_B2State(B2Vc_State), __FILE__,
                               __LINE__
                             );
#                   endif /* ! defined(NDEBUG) */
                    return;
                default :
                    assert(0);
                    return;
            }
        case B2CSc_Q921TeiIdAssigned :
            #if MDebug_Tei
            CA_PRINTF( "[%x]:TeiAssign:%s Ai=%x", B2Vc_ChanId,
                       Md_B2State(B2Vc_State), B2VSc_ActionIndicator
                     );
            #endif /* MDebug_Tei */
            /* FixTei/Broadcast/InvalidTei ignorieren */
            if (D2M_IsAutomaticTei(B2VSc_ActionIndicator))
            {
#               if defined(X31)
                B2Co_SendToAllMixedChannels
                ( DL_TEI_ASSIGN_REQ, B2VSc_ActionIndicator,
                  B2VSc_ReferenceNumber
                );
#               endif /* defined(X31) */
                B2Te_DlTeiAssignReqInternal
                (B2VSc_ActionIndicator, B2VSc_ReferenceNumber);
            }
            return;
        case B2CSc_Q921TeiIdRemove :
            #if MDebug_Tei
            CA_PRINTF( "[%x]:TeiRemove:%s Ai=%x Rnr=%x", B2Vc_ChanId,
                       Md_B2State(B2Vc_State), B2VSc_ActionIndicator,
                       B2VSc_ReferenceNumber
                     );
            #endif /* MDebug_Tei */
            switch (B2Vc_State)
            {
                case B2C_State4_Disconnect :
                case B2C_State5_AwaitingEstablishUa :
                case B2C_State105_AwaitingEstablishPendingRelease :
                case B2C_State6_AwaitingReleaseUa :
                case B2C_State7_Data :
                case B2C_State8_TimerRecovery :
                    B2Te_RemoveTei(B2VSc_ActionIndicator);
                    /* Kein Break. Weiter mit <B2C_State1_D2TeiUnassigned> */
                case B2C_State1_D2TeiUnassigned :
                case B2C_State2_D2AssignAwaitingTei :
                case B2C_State3_D2EstablishAwaitingTei :
#                   if defined(X31)
                    B2Co_SendToAllMixedChannels
                    ( DL_TEI_REMOVE_REQ, B2VSc_ActionIndicator,
                      B2VSc_ReferenceNumber
                    );
#                   endif /* defined(X31) */
                    return;
                case B2C_State101_InitialPendingAkt_X25ActD1Deact :
                case B2C_State102_X31DeactivatedD1Activated :
                    /* Ignorieren */
                    return;
                case B2C_State0_Initial :
                case B2C_State100_InitialPendingAktEstablish :
                case B2C_State110_InitialPendingAktEstablishRelease :
                case B2C_State109_InitialPendingAktDeakt :
                case B2C_State111_B2PendingDeakt :
                case B2C_State112_B2PendingDeaktAkt :
                case B2C_State113_B2PendingDeaktAktEstablish :
                case B2C_State115_B2AwaitingB3Establish :
                case B2C_State108_B2WaitFrmrResp :
#                   if ! defined(NDEBUG)
                    CA_PRINTF( "[%x]:Tab(TeiRemoveHdl)@%s:%s(%d)",
                               B2Vc_ChanId, Md_B2State(B2Vc_State), __FILE__,
                               __LINE__
                             );
#                   endif /* ! defined(NDEBUG) */
                    return;
                default :
                    assert(0);
                    return;
            }
        case B2CSc_Q921TeiCheckRequest :
            #if MDebug_Tei
            CA_PRINTF( "[%x]:TeiCheck:%s Ai=%x", B2Vc_ChanId,
                       Md_B2State(B2Vc_State), B2VSc_ActionIndicator
                     );
            #endif /* MDebug_Tei */
            switch (B2Vc_State)
            {
                case B2C_State4_Disconnect :
                case B2C_State5_AwaitingEstablishUa :
                case B2C_State105_AwaitingEstablishPendingRelease :
                case B2C_State6_AwaitingReleaseUa :
                case B2C_State7_Data :
                case B2C_State8_TimerRecovery :
                    B2Te_DlCheckTeiReqInternal(B2VSc_ActionIndicator);
                    /* Kein Break. <B2C_State1_D2TeiUnassigned> */
                case B2C_State1_D2TeiUnassigned :
                case B2C_State2_D2AssignAwaitingTei :
                case B2C_State3_D2EstablishAwaitingTei :
#                   if defined(X31)
                    B2Co_SendToAllMixedChannels( DL_CHECK_TEI_REQ,
                                                 B2VSc_ActionIndicator, 0
                                               );
#                   endif /* defined(X31) */
                    return;
                case B2C_State101_InitialPendingAkt_X25ActD1Deact :
                case B2C_State102_X31DeactivatedD1Activated :
                    /* Ignorieren */
                    return;
                case B2C_State0_Initial :
                case B2C_State100_InitialPendingAktEstablish :
                case B2C_State110_InitialPendingAktEstablishRelease :
                case B2C_State109_InitialPendingAktDeakt :
                case B2C_State111_B2PendingDeakt :
                case B2C_State112_B2PendingDeaktAkt :
                case B2C_State113_B2PendingDeaktAktEstablish :
                case B2C_State115_B2AwaitingB3Establish :
                case B2C_State108_B2WaitFrmrResp :
#                   if ! defined(NDEBUG)
                    CA_PRINTF( "[%x]:Tab(TeiChk)@%s:%s(%d)", B2Vc_ChanId,
                               Md_B2State(B2Vc_State), __FILE__, __LINE__
                             );
#                   endif /* ! defined(NDEBUG) */
                    return;
                default :
                    assert(0);
                    return;
            }
        case B2CSc_Q921TeiIdRequest :
        case B2CSc_Q921TeiCheckResponse :
        case B2CSc_Q921TeiIdVerify :
            break;
    }
}
