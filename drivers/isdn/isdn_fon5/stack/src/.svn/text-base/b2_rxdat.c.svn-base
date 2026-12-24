/*---------------------------------------------------------------------------*\

 * $Id: b2_rxdat.c 1.22 2005/02/10 13:40:09Z MPlein Exp $

 * $Log: b2_rxdat.c $
 * Revision 1.22  2005/02/10 13:40:09Z  MPlein
 * -MP:Warnings
 * Revision 1.21  2004/08/04 11:38:06Z  MPlein
 * -MP: B2State101* umbenannt - in X31 andere Bedeutung als sonst
 * Revision 1.20  2004/07/14 17:52:33Z  NPansch
 * - MP: D-X75 nach B-Transparent
 * Revision 1.19  2001/07/18 09:40:50Z  mplein
 * -MP: V42LapM ist neu
 * Revision 1.18  2000/07/10 14:22:30Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.17  1999/09/06 14:27:18Z  MPommerenke
 * - MaPom: defines f¸r C4 in RTOS/C4 ge‰ndert
 * Revision 1.16  1999/09/06 13:10:37Z  HJOrtmann
 * - HJO/MP: Parameter E3->E2->E3 (f¸r NCCI/sp‰ter PLCI),
 *            DATA_ Messages mit Connection Identifier
 * Revision 1.15  1999/06/11 09:20:59  MPommerenke
 * - Sven/MaPom: ƒnderung f¸r Fritz!X  / no bchan
 * Revision 1.14  1998/01/16 15:23:51  HJOrtmann
 * - MP: neue E2 (Statusmaschinen), neue Ressourcefreigabe (kein READY_IND mehr)
 * Revision 1.13  1998/01/13 14:53:13  HJOrtmann
 * - HJO/MP: Incomming XID bei Autoframe als X.75 Part betrachten (und ignorieren)
 * Revision 1.12  1997/12/19 11:40:57  HJOrtmann
 * - HJO: Compiler warnings reduziert
 * Revision 1.11  1997/11/26 15:30:31  HJOrtmann
 * - HJO/MP: bei V42bisClose() auch B2V_Service umsetzen
 * Revision 1.10  1997/10/29 13:00:19  hjortmann
 * - HJO/MP: öberflÅssige Variable entfernt
 * Revision 1.9  1997/04/07 14:43:33  HJORTMANN
 * - HJO/MP: B2V_DataReqToLayer1 jetzt ZÑhler der SendewÅnsche
 * Revision 1.8  1996/10/07 12:16:32  HJORTMANN
 * - HJO/MP: B1/2 32bit Handles==Adressen, kein MEM_SubOffset...
 * Revision 1.7  1996/09/09 10:48:32  HJORTMANN
 * - HJO: ICC Warnungen vermindert
 * Revision 1.6  1996/07/18 16:39:51  HJORTMANN
 * - MP: V.120 asynchron und bit transparent mode
 *       dabei erste 32-bit Queue eingefÅhrt
 * Revision 1.5  1996/06/21 15:57:57  HJORTMANN
 * - HJO: V.42bis neue Schnittstelle
 * Revision 1.4  1996/06/17 17:39:08  HJORTMANN
 * - HJO/MP: D2 Abnahme gemÑ· CTS2
 *           V.42 bis Vorarbeiten
 * Revision 1.3  1996/05/21 18:59:10  HJORTMANN
 * - HJO: UnterstÅtzung von Reason(B3) nach CAPI 2.0
 * Revision 1.2  1996/04/23 16:50:20  HJORTMANN
 * -HJO/MP: AUTOFRAME eingebaut
 * Revision 1.1  1996/03/08 16:21:24  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#include "basetype.h"
#include "bitmacro.h"
#include "critical.h"
#include "b2_send.h"
#include "b2_timer.h"
#include "b2_reset.h"
#include "b2_queue.h"
#include "messages.h"
#include "b2_v42.h"
#include "mem_sub.h"
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
B2DATA B2Rx_IrqGetFreeHandle(void)
{
    B2DATA                   Handle;
    BYTE                     ByteNr;
    BYTE                     BitNr;

    for (ByteNr = 0; ByteNr < B2MCo_ListenByte(B2CRx_X75MaxFrames); ByteNr++)
    {
        /* Ist in diesem Byte was frei (Bit gesetzt) */
        if (B2MRx_FreeList(ByteNr) != 0)
        {
             for (BitNr = 0; BitNr < 8; BitNr++)
             {
                /* Ist das Bit BitNr gesetzt */
                if (AreAllBits1(B2MRx_FreeList(ByteNr), B2MCo_SetBit(BitNr)))
                {
                    /* Markiere als nicht mehr frei durch Bit-Lîschen */
                    ClearBits(B2MRx_FreeList(ByteNr), B2MCo_SetBit(BitNr));
                    /* Handle berechnen */
                    Handle = B2MCo_CreateHandle(ByteNr, BitNr);
                    return Handle;
                }
             }
        }
    }
    /* Kein Platz mehr, soll spÑter nochmal versuchen */
    return B2CRx_NoHandle;
}
/*-------------------------------------------------------------------------*\
 * Testet, ob ein Handle allozieret ist (und Åberhaupt ein Handle sein kann)
\*-------------------------------------------------------------------------*/
BOOL B2Rx_IsUsedHandle
     (B2DATA                 Handle)
{
    /* Kein Kritischer Abschnitt, da auf ein Handle geprÅft wird, der */
    /* reserviert sein mu·. Der Handle mu· Åberhaupt mîglich sein und das */
    /* Bit in der Bitliste mu· 0 sein. */
    return ( (Handle < B2CRx_X75MaxFrames)
             && AreAllBits0( B2MRx_FreeList(B2MCo_ListenByte(Handle)),
                             B2MCo_ListenBit(Handle)
                           )
           );
}
/*-------------------------------------------------------------------------*\
 * Ein Handle und der Speicher soll wieder freigegeben werden.
\*-------------------------------------------------------------------------*/
void B2Rx_FreeBufferToIrqAccess
     (B2DATA                 Handle)
{
    B2TRx_X75Buffer          *B2Rx_CurrentBuffer;

    /* Es kann nicht sein, was nicht sein darf; also teste, ob vergeben. */
    if (B2Rx_IsUsedHandle(Handle))
    {
        B2MRx_SelectCurrBuffer(Handle);
        /* B2MRx_CurrBufferFrameState, Handle und Counter sind zu schÅtzen */
        EnterCritical();
        /* N(S) ist nicht mehr gÅltig */
        B2VcRx_CurrBufferFrameState = B2CRx_AccessIrq;
        /* Markiere Block als allozierbar (== Frei) */
        SetBits( B2MRx_FreeList(B2MCo_ListenByte(Handle)),
                 B2MCo_ListenBit(Handle)
               );
        /* B2MRx_CurrBufferFrameState, Handle und Counter wieder verfÅgbar */
        LeaveCritical();
    }
}
/*-------------------------------------------------------------------------*\
 * Wenn B-Kanal und ein Frame mit Pollbit = 1 (Command), dann ein DM senden.
 * Vergleich X75-BlueBook Seite 166, 2.3.4.8 fÅr BKanal.
 * Vergleich ETS 300 125:1991 Seite 69, 5.5.4 fÅr D/Mix-Kanal.
\*-------------------------------------------------------------------------*/
#if ! defined(NO_BCHANNEL)
static void B2Rx_SendDmIfPoll(void)
{
    if (ChM_IsBChan(B2Vc_ChanId) && B2VSc_IsPBitSet)
    {
        B2MSd_Dm();
    }
}
#endif /* ! defined(NO_BCHANNEL) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void B2Rx_FrmrBehandlung
       (int                  FrmrReason)
{
    if (FrmrReason != B2CSc_FrmrIgnoreFrame)
    {
        switch (B2Vc_State)
        {
            case B2C_State4_Disconnect :
#               if ! defined(NO_BCHANNEL)
                B2Rx_SendDmIfPoll();
#               endif /* ! defined(NO_BCHANNEL) */
                return;
            case B2C_State8_TimerRecovery :
            case B2C_State7_Data :
                if (! ChM_IsBChan(B2Vc_ChanId))
                {
                    B2Re_ReestablishEinleiten(FALSE);
                }
#               if ! defined(NO_BCHANNEL)
                else
                {
                    B2MSd_FrmrSwitchState((BYTE) FrmrReason);
                }
#               endif /* ! defined(NO_BCHANNEL) */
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
            case B2C_State5_AwaitingEstablishUa :
            case B2C_State105_AwaitingEstablishPendingRelease :
            case B2C_State6_AwaitingReleaseUa :
            case B2C_State115_B2AwaitingB3Establish :
            case B2C_State108_B2WaitFrmrResp :
                break;
        }
    }
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void B2Rx_InvalDataInd(void)
{
#   if defined(DTRANSP_OVER_B)
    /* B2RxIrqHandler schickt niemals ein PhInvalDataInd */
    assert(! ChM_IsDOverBChan(B2Vc_ChanId));
#   endif /* defined(DTRANSP_OVER_B) */
    B2MRx_Layer1HandleKonvert(B2Vc_Handle);
    assert(B2Rx_IsUsedHandle(B2Vc_Handle));
#   if defined(COMPRESSION) || defined(B2V42LAPM)
    /* Zerstîre zu <B2Vc_Handle> den Xid-InfoPart (ggf. NULL) */
    MEM_SubFree(NULL, B2Sc_GetXidInfoFieldStruktur());
#   endif /* defined(COMPRESSION) || defined(B2V42LAPM) */
    B2Re_RejectOneHandle(B2Vc_Handle);
}
/*-------------------------------------------------------------------------*\
 * Habe DL_DATA_IND erhalten. Verteile Indication an die States
\*-------------------------------------------------------------------------*/
void B2Rx_DataInd(void)
{
    int                      FrmrReason;
#   if defined(AUTOFRAME)
    BOOL                     XidIgnored;
#   endif /* defined(AUTOFRAME) */

#   if defined(DTRANSP_OVER_B)
    /* B2RxIrqHandler schickt niemals ein PhInvalDataInd */
    if (ChM_IsDOverBChan(B2Vc_ChanId))
    {
        B2_TransparentPhDataInd();
        return;
    }
#   endif /* defined(DTRANSP_OVER_B) */
    /* NIEMALS DIESE FUNKTION MIT RETURN vorzeigt beenden. */
    B2MRx_Layer1HandleKonvert(B2Vc_Handle);
    assert(B2Rx_IsUsedHandle(B2Vc_Handle));
    /* Das Frame soll nach Bearbeitung freigegeben werden. */
    /* Ausser: Die Statemachine sagt spÑter was anderes. */
    B2Vc_FreeFrame = TRUE;
    switch (B2Vc_State)
    {
        case B2C_State0_Initial :
        case B2C_State101_InitialPendingAkt_X25ActD1Deact :
        case B2C_State100_InitialPendingAktEstablish :
        case B2C_State110_InitialPendingAktEstablishRelease :
        case B2C_State109_InitialPendingAktDeakt :
        case B2C_State111_B2PendingDeakt :
        case B2C_State112_B2PendingDeaktAkt :
        case B2C_State113_B2PendingDeaktAktEstablish :
        case B2C_State102_X31DeactivatedD1Activated :
#           if defined(COMPRESSION) || defined(B2V42LAPM)
            /* Zerstîre zu <B2Vc_Handle> den Xid-InfoPart (ggf. NULL) */
            MEM_SubFree(NULL, B2Sc_GetXidInfoFieldStruktur());
#           endif /* defined(COMPRESSION) || defined(B2V42LAPM) */
            B2Re_RejectOneHandle(B2Vc_Handle);
            return;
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
            break;
        default :
            assert(0);
            break;
    }
    /* Scan Header */
    FrmrReason = B2Sc_X75ScanFrame();
    if (FrmrReason != B2CSc_FrmrNoReason)
    {
#       if defined(AUTOFRAME)
        /* GÅltiges Xid empfangen, aber (lt. Scanner) keine V42Bis aktiv ? */
        XidIgnored = (FrmrReason == B2CSc_FrmrIgnoreFrame)
                     && (B2VSc_FrameCommand == B2BSc_Xid);
        if (B2Vc_AutoFrameToX75 && (! XidIgnored))
        {
            /* Das war dann wohl doch keine X75. Da aber UA gesandt wurde, */
            /* ist es jetzt zuspÑt fÅr Rollback. */
            B2Re_ResetMachineFreeListen();
            B2Ti_StopTimer();
            B2Vc_State = B2C_State4_Disconnect;
#           if defined(COMPRESSION)
            B2Re_ServiceWithoutV42bis(B2CRe_CloseV42bisNoDisconnect);
#           endif /* defined(COMPRESSION) */
            B2Qu_ToLayerDl(DL_RELEASE_IND, B2Vc_Ncci, 2);
            /* Restauriere den Service */
            EnterCritical();
            B2Vc_Service = B2Vc_ServiceFromSetProtocol;
            B2Vc_AutoFrameToX75 = FALSE;
            LeaveCritical();
        }
        else
#       endif /* defined(AUTOFRAME) */
        {
            /* Falls nicht <B2CSc_FrmrIgnoreFrame>, Frmr senden */
            B2Rx_FrmrBehandlung(FrmrReason);
            /* Ebene 3 und Capi informieren */
            B2Re_InvalDataToB3OrV42Bis(B2Vc_Handle);
        }
    }
    else
    {
        if (B2VSc_FrameTyp == B2BSc_Uframe)
        {
            /* Das U-Frame soll bearbeitet werden. */
            B2Rx_UframeHandler();
        }
        else
        {
            switch (B2Vc_State)
            {
                case B2C_State8_TimerRecovery :
                case B2C_State7_Data :
                    B2Rx_SframeHandler();
                    break;
                case B2C_State4_Disconnect :
#                   if ! defined(NO_BCHANNEL)
                    /* X75 B-Kanal: BlueBook 2.4.3 Seite 170 */
                    B2Rx_SendDmIfPoll();
#                   endif /* ! defined(NO_BCHANNEL) */
                    /* kein Break. InvalDataToB3 */
                default :
                    /* Ebene 3, Capi und evtl. V42Bis informieren */
                    B2Re_InvalDataToB3OrV42Bis(B2Vc_Handle);
                    break;
            }
#           if defined(AUTOFRAME)
            /* FÅr S/I Frames immer zurÅcksetzen, bei U-Frames au·er SABM */
            B2Vc_AutoFrameToX75 = FALSE;
#           endif /* defined(AUTOFRAME) */
        }
        /* Frame wieder freigeben ? (Wurde an FR-Handler Åbergeben oder */
        /* ist U-Frame, Defekt, ...) */
    }
    /* Folgende Abfrage ist Mu·-Code. -> Kein Return vorher. */
    if (B2Vc_FreeFrame)
    {
#       if defined(COMPRESSION) || defined(B2V42LAPM)
        /* Zerstîre zu <B2Vc_Handle> den Xid-InfoPart (ggf. NULL) */
        MEM_SubFree(NULL, B2Sc_GetXidInfoFieldStruktur());
#       endif /* defined(COMPRESSION) || defined(B2V42LAPM) */
        /* Gib Rx-Buffer wieder frei */
        B2Rx_FreeBufferToIrqAccess(B2Vc_Handle);
    }
}
