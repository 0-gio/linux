/*---------------------------------------------------------------------------*\

 * $Id: b2_rxufr.c 1.42 2004/08/04 11:38:06Z MPlein Exp $

 * $Log: b2_rxufr.c $
 * Revision 1.42  2004/08/04 11:38:06Z  MPlein
 * -MP: B2State101* umbenannt - in X31 andere Bedeutung als sonst
 * Revision 1.41  2001/07/18 09:40:50Z  mplein
 * -MP: V42LapM ist neu
 * Revision 1.40  2001/01/23 10:18:05Z  HJOrtmann
 * - MP: textueller Rundumschlag
 * Revision 1.39  2000/07/10 14:22:31Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.38  2000/06/29 11:27:52Z  HJOrtmann
 * - HJO/MP: IsX25 behalten wg. V.42bis
 * Revision 1.37  1999/09/06 13:10:38Z  HJOrtmann
 * - HJO/MP: Parameter E3->E2->E3 (f¸r NCCI/sp‰ter PLCI),
 *            DATA_ Messages mit Connection Identifier
 * Revision 1.36  1999/06/11 09:21:00  MPommerenke
 * - Sven/MaPom: ƒnderung f¸r Fritz!X  / no bchan
 * Revision 1.35  1999/05/04 13:19:52  HJOrtmann
 * - HJO/MP: - C4 ƒnderungen, d.h. Unterst¸tzung mehrerer
 *             Interfaces (D_MAX_CHANNEL)
 *           - D2_NO_LAPD f¸r GSM Unterst¸tzung
 * Revision 1.34  1999/03/30 11:21:26  HJOrtmann
 * - HJO/MP: AutoFrame jetzt auch mit V.42bis Compression
 * Revision 1.33  1999/02/09 08:48:11  HJOrtmann
 * - HJO/MP: bei V.42bis f¸hrt Reestablish zum Abbau
 * Revision 1.32  1999/01/21 12:33:57  HJOrtmann
 * - HJO/MP: V.42bis XID Aushandlungsfehler incoming call
 * Revision 1.31  1998/12/09 15:41:29  HJOrtmann
 * - HJO/MP: neue Variable(nname) f¸r Reset und X25
 * Revision 1.30  1998/11/11 16:14:03  HJOrtmann
 * - HJO/MP: Debugausgaben ¸ber MDEBUG
 *           *ResetAllRessourcen (nur C_PASSIV) vorbereitet
 * Revision 1.29  1998/04/20 12:06:54  HJOrtmann
 * - MP: Anpassung f¸r MULTI_D2 durchgef¸hrt
 * Revision 1.28  1998/01/16 15:24:07  HJOrtmann
 * - MP: neue E2 (Statusmaschinen), neue Ressourcefreigabe (kein READY_IND mehr)
 * Revision 1.27  1997/12/18 15:56:06  HJOrtmann
 * - HJO/MP: V.42bis f¸r X.25 mehr als f¸r X.75 alloziieren
 * Revision 1.26  1997/10/21 16:23:00  hjortmann
 * - HJO/MP: f¸r X.31 DeactReq bearbeiten
 * Revision 1.25  1997/06/03 14:17:15  HJOrtmann
 * - MP: Namensangleichung
 * Revision 1.24  1997/04/02 10:59:23  HJORTMANN
 * - HJO: V.42bis neu (Open sofort, Aushandlung)
 * Revision 1.23  1997/03/27 09:35:19  HJORTMANN
 * - HJO: Erzeugen der B-Kanal-Maschinen als Array; damit Selektion Åber Index
 *        mîglich; kein lineares Suchen mehr
 * Revision 1.22  1997/03/08 00:51:50  HJORTMANN
 * - HJO: V.42bisClose aufrufen, wenn bei V.42bis UA ohne XID empfangen wird
 *        (wg. Ressourcenfreigabe)
 * Revision 1.21  1997/01/30 14:59:46  HJORTMANN
 * - HJO: énderung wg. unterschiedlicher Memorymodelle (first try)
 * Revision 1.20  1996/12/17 14:56:05  HJORTMANN
 * - HJO/MP: Fehler Autoframe Umschaltung (Rx SABM im State Disconnect)
 * Revision 1.19  1996/11/15 13:44:39  HJORTMANN
 * - HJO: öberlappender Aufbau bei Fix Tei -> UA im State Data wird ignoriert
 * Revision 1.18  1996/11/01 12:32:25  HJORTMANN
 * - HJO/MP: V.42bis Speicheroptimierung Åber Blocksize der Anwendung
 * Revision 1.17  1996/10/29 18:11:02  HJORTMANN
 * - HJO/MP: D2/B2/X31 nach StateDiagramm neu
 * Revision 1.16  1996/10/25 17:01:46  HJORTMANN
 * - HJO/MP: bei Rx FRMR Reset im D-Kanal nur einmal
 * Revision 1.15  1996/10/24 12:24:22  HJORTMANN
 * - HJO: AKT_REQ im B-Kanal mit ParameterÅbergabe
 * Revision 1.14  1996/10/18 14:31:48  HJORTMANN
 * - HJO/MP: Messages Åberarbeitet
 * Revision 1.13  1996/10/04 10:56:58  HJORTMANN
 * - HJO/MP: 32bit QueueOps von E1 bis CAPI - Step 1
 * Revision 1.12  1996/09/09 15:08:48  HJORTMANN
 *  -HJO: Warninglevel auch fÅr DEBUG Version
 * Revision 1.11  1996/08/27 19:48:33  DFRIEDEL
 * - Diego: X.31 fixed Tei: Behandlung von TeiRemove
 * Revision 1.10  1996/07/26 14:57:59  HJORTMANN
 * - HJO/MP: V.42bis XID Parameter ist abhÑngig von DTE/DCE
 * Revision 1.9  1996/07/24 18:36:59  DFRIEDEL
 * - Diego/MP: Integration MULTI_D2, D2/D3ChanEnqueue, Timer, Konfiguration
 * Revision 1.8  1996/07/18 16:39:52  HJORTMANN
 * - MP: V.120 asynchron und bit transparent mode
 *       dabei erste 32-bit Queue eingefÅhrt
 * Revision 1.7  1996/06/21 15:57:58  HJORTMANN
 * - HJO: V.42bis neue Schnittstelle
 * Revision 1.6  1996/06/17 19:59:09  DFRIEDEL
 * - Diego/MP: erster Ansatz MULTI_D2 (define eingefÅhrt)
 *             offene Punkte: mehrere D2-Timer, Kanalselektion fÅr
 *             D3-Messages
 * Revision 1.5  1996/06/17 17:39:09  HJORTMANN
 * - HJO/MP: D2 Abnahme gemÑ· CTS2
 *           V.42 bis Vorarbeiten
 * Revision 1.4  1996/05/21 18:59:12  HJORTMANN
 * - HJO: UnterstÅtzung von Reason(B3) nach CAPI 2.0
 * Revision 1.3  1996/05/15 11:34:04  HJORTMANN
 * - HJO/MP: lost UA --> kein Reestablish, wenn noch keine Daten ausgetauscht
 *           wurden
 * Revision 1.2  1996/04/23 16:50:20  HJORTMANN
 * -HJO/MP: AUTOFRAME eingebaut
 * Revision 1.1  1996/03/08 16:21:25  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#include "basetype.h"
#include "b2_queue.h"
#include "b2_send.h"
#include "b2_timer.h"
#include "mdebug.h"
#include "d2_base.h"
#include "b2_reset.h"
#include "messages.h"
#include "ddata.h"
#include "b2_v42.h"
#include "b2_tei.h"
#include "mem_sub.h"
#include "debug.h"
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void B2Rx_UframeFrmr(void)
{
    switch (B2Vc_State)
    {
        case B2C_State4_Disconnect :
            if (B2VSc_IsPBitSet)
            {
                B2MSd_Dm();
            }
            return;
        case B2C_State108_B2WaitFrmrResp :
            assert(ChM_IsBChan(B2Vc_ChanId));
            /* Kein Break. Weiter mit <B2C_State7_Data> */
        case B2C_State7_Data :
        case B2C_State8_TimerRecovery :
            B2Re_ReestablishEinleiten(FALSE);
            return;
        case B2C_State111_B2PendingDeakt :
        case B2C_State112_B2PendingDeaktAkt :
        case B2C_State115_B2AwaitingB3Establish :
            assert(ChM_IsBChan(B2Vc_ChanId));
            /* Ignorieren */
            return;
        case B2C_State1_D2TeiUnassigned :
        case B2C_State2_D2AssignAwaitingTei :
        case B2C_State3_D2EstablishAwaitingTei :
            assert(! ChM_IsBChan(B2Vc_ChanId));
            /* Ignorieren */
            return;
        case B2C_State5_AwaitingEstablishUa :
        case B2C_State105_AwaitingEstablishPendingRelease :
        case B2C_State6_AwaitingReleaseUa :
            /* Ignorieren */
            return;
        case B2C_State0_Initial :
        case B2C_State100_InitialPendingAktEstablish :
        case B2C_State110_InitialPendingAktEstablishRelease :
        case B2C_State102_X31DeactivatedD1Activated :
        case B2C_State101_InitialPendingAkt_X25ActD1Deact :
        case B2C_State109_InitialPendingAktDeakt :
        case B2C_State113_B2PendingDeaktAktEstablish :
#           if ! defined(NDEBUG)
            CA_PRINTF( "[%x]:Tab(Frmr)@%s:%s(%d)", B2Vc_ChanId,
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
static void B2Rx_UframeUi(void)
{
    B2TRx_X75Buffer          *B2Rx_CurrentBuffer;
#   if defined(MULTI_D2)
    B2T_Machine              *Machine;
    B2T_Machine              *B2_OldMachine;
#   endif

    /* Selektiere den Buffer (B2MRx_CurrBuffer...) */
    B2MRx_SelectCurrBuffer(B2Vc_Handle);
    switch (B2VSc_Sapi)
    {
        case D2C_SapiForDLManagement :
#           if defined(MULTI_D2)
            if D2M_IsBroadcastTei(B2VSc_Tei)
            {
                /* Frame mu· an alle DKanal Maschinen gesendet werden */
                B2M_SaveOldMachine();
                Machine = Liste_SelectFirst
                          (B2_DMachineAnker[B2Co_GetDAnker(B2Vc_ChanId)]);
                while (Machine != NULL)
                {
                    if (ChM_IsDChan(Machine->Config.Descript.ChanId))
                    {
                        B2Co_SelectChanInfo(Machine->Config.Descript.ChanId);
                        B2Vc_DataReqToLayer1 = 0;
                        B2Te_TeiHandler();
                        /* Sendewunsch an Layer 1 ? */
                        if (B2Vc_DataReqToLayer1 != 0)
                        {
                            B2Qu_ToLayer1
                            (PH_DATA_REQ, 0, B2Vc_DataReqToLayer1);
                            /* Globler Handler nicht nochmal E1-Triggern */
                            B2Vc_DataReqToLayer1 = 0;
                        }
                    }
                    /* Selektiere nÑchste B2-Struktur */
                    Machine = Liste_SelectNext(Machine);
                }
                B2M_RestoreOldMachine();
            }
            else
            {
                B2Te_TeiHandler();
            }
#           else /* defined(MULTI_D2) */
            B2Te_TeiHandler();
#           endif /* defined(MULTI_D2) */
            /* Ui aus DDATA freigeben */
            DDATA_Free((DDATA) B2VcRx_CurrBufferB3Handle);
            return;
        case D2C_SapiForCallControl :
            /* Ebene 3 (D/B-Kanal) von Ui informieren */
            B2Qu_ToLayerDl(DL_UNIT_DATA_IND, B2VcRx_CurrBufferB3Handle, 0);
            return;
    }
}
/*-------------------------------------------------------------------------*\
 * Liefert TRUE, wenn Fehler. LÑnge wurde noch nicht geprÅft!
\*-------------------------------------------------------------------------*/
#if defined(B2V42LAPM)
static BOOL B2Rx_AnalyseXidV42Part
        ( BYTE               *Xid,
          USHORT             *BlockSizeRx,
          USHORT             *BlockSizeTx
        )
{
    B2TRx_X75Buffer          *B2Rx_CurrentBuffer;
    BYTE                     GroupLength;
    BYTE                     GroupId;
    BYTE                     ParameterId;
    BYTE                     ParameterLength;
    USHORT                   WindowSizeTx;
    USHORT                   WindowSizeRx;
    BYTE                     SRejFrames;
    BYTE                     StoredBytes;

    WindowSizeTx = B2Vc_TxWindowSize;
    WindowSizeRx = B2Vc_RxWindowSize;
    /* Selektiere den Buffer (B2MRx_CurrBuffer...) */
    B2MRx_SelectCurrBuffer(B2Vc_Handle);
    StoredBytes = B2VcRx_CurrBufferStoredLength;
    if ( (StoredBytes < 3)
         || ((*(Xid++)) != B2CSc_V42XidFormatIdGeneralPurpose)
       )
    {
        return TRUE;
    }
    /* FormatId verarbeitet */
    StoredBytes--;
    /* Mindestens 5 Byte (GroupId, GroupLen, ParameterId, ParameterLen, */
    /* ParameterValue) */
    while (StoredBytes >= 5)
    {
        GroupId = *(Xid++);
        GroupLength = *(Xid++);
        /* Die GroupId und GroupLength weggelesen */
        StoredBytes -= 2;
        if (GroupLength < StoredBytes)
        {
            /* Formatfehler. */
            return TRUE;
        }
        assert(StoredBytes >= GroupLength);
        StoredBytes -= GroupLength;
        switch (GroupId)
        {
            case B2CSc_V42XidGroupIdManufactorId :
                /* Manufactorfeld wird Åberlesen */
                Xid += GroupLength;
                continue;
            case B2CSc_V42XidGroupIdParameterNegotiation :
                /* Id, Length und mindestens ein Byte Parameter */
                while (GroupLength >= 3)
                {
                    /* Die ParameterId und ParameterLength weggelesen */
                    ParameterId = *(Xid++);
                    ParameterLength = *(Xid++);
                    GroupLength -= 2;
                    switch (ParameterId)
                    {
                        case B2CSc_V42XidParameterIdHdlcOptionalFunction :
                            if (ParameterLength != 3)
                            {
                                return TRUE;
                            }
                            if ( (*(Xid++))
                                 != ( (BYTE)
                                      B2BSc_V42HdlcOptionFunctionMaskReqCrc
                                    )
                               )
                            {
                                /* Crc32 nicht unterstÅtzt */
                                return TRUE;
                            }
                            /* Testbit ist egal, wir schicken keins. Rest */
                            /* mu· stimmen. */
                            if ( ( (*(Xid++))
                                   & (~ B2BSc_OptionalFunctionTestBit)
                                 ) != ( (BYTE)
                                        B2BSc_OptionFunctionIso8885MaskTest
                                      )
                               )
                            {
                                return TRUE;
                            }
                            SRejFrames = *(Xid++);
                            if ( ( SRejFrames
                                   & (~ B2BSc_OptionalFunctionSRejBit)
                                 ) != ( (BYTE)
                                        B2BSc_OptionFunctionIso8885MaskSRej
                                      )
                               )
                            {
                                return TRUE;
                            }
                            /* Nur noch relevantes Bit */
                            B2Vc_WithSRej
                                         = ( SRejFrames
                                             & B2BSc_OptionalFunctionSRejBit
                                           ) == B2BSc_OptionalFunctionSRejBit;
                            break;
                        case B2CSc_V42XidParameterIdFrameLenTx :
                            if (ParameterLength != 2)
                            {
                                return TRUE;
                            }
                            (*BlockSizeRx) = ((*(Xid++)) << 8);
                            (*BlockSizeRx) |= (*(Xid++));
                            break;
                        case B2CSc_V42XidParameterIdFrameLenRx :
                            if (ParameterLength != 2)
                            {
                                return TRUE;
                            }
                            (*BlockSizeTx) = ((*(Xid++)) << 8);
                            (*BlockSizeTx) |= (*(Xid++));
                            break;
                        case B2CSc_V42XidParameterIdWindowSizeTx :
                            if (ParameterLength != 1)
                            {
                                return TRUE;
                            }
                            WindowSizeTx = *(Xid++);
                            if (WindowSizeTx <= B2Vc_TxWindowSize)
                            {
                                B2Vc_TxWindowSize = WindowSizeTx;
                            }
                            break;
                        case B2CSc_V42XidParameterIdWindowSizeRx :
                            if (ParameterLength != 1)
                            {
                                return TRUE;
                            }
                            WindowSizeRx = *(Xid++);
                            if (WindowSizeRx <= B2Vc_RxWindowSize)
                            {
                                B2Vc_RxWindowSize = WindowSizeRx;
                            }
                            break;
                        default :
                            return TRUE;
                    }
                    assert(GroupLength >= ParameterLength);
                    GroupLength -= ParameterLength;
                }
                if (GroupLength != 0)
                {
                    assert(0);
                    return TRUE;
                }
                continue;
            default :
                assert(0);
                return TRUE;
        }
    }
    assert(StoredBytes == 0);
    /* Wenn Restbytes vorhanden, dann nicht alle Bytes verbraucht -> Fehler */
    return StoredBytes > 0;
}
#endif /* defined(B2V42LAPM) */
/*-------------------------------------------------------------------------*\
 * Liefert TRUE, wenn keine V42Bis aktiviert wurde. Bei FALSE ist korrekter
 * XID-String mit akzeptablen Parametern empfangen (und die V42bis wurde
 * aktiviert).
\*-------------------------------------------------------------------------*/
#if defined(COMPRESSION)
static BOOL B2Rx_AnalyseXidPart
        (BYTE                *Xid)
{
    int                    ParameterP1;
    int                    ParameterP2;
    int                    Direction;

    Direction = B2Co_X75DirectionToCapiDirection(Xid[B2C_XidDirectionOffset]);
    ParameterP1 = (Xid[B2C_XidParameterP1Offset] << 8)
                  | Xid[B2C_XidParameterP1Offset + 1];
    ParameterP2 = Xid[B2C_XidParameterP2Offset];

    /* Testen der "konstanten" Werte laut Capi-Spec. */
    /* Teste "Privat Parameter Set" bis "Length of Field Request for..."  */
    if ( (memcmp(Xid, B2_XidV42bisDefault, B2C_XidDirectionOffset) != 0)
         /* Teste "Rev. V42bis-Number of CodeWords" bis "16 bit integer" */
         || ( memcmp( &Xid[B2C_XidDirectionOffset + 1],
                      &B2_XidV42bisDefault[B2C_XidDirectionOffset + 1],
                      B2C_XidParameterP1Offset - B2C_XidDirectionOffset - 1
                    ) != 0
            )
         /* Teste "Rev. V42bis-Maximum string length" bis "8 bit integer" */
         || ( memcmp( &Xid[B2C_XidParameterP1Offset + 2],
                      &B2_XidV42bisDefault[B2C_XidParameterP1Offset + 2],
                      B2C_XidParameterP2Offset - B2C_XidParameterP1Offset - 2
                    ) != 0
            )
         /* Teste, ob Åberhaupt Compression gewÅnscht ist */
         || (Direction > 2)
       )
    {
        /* Peer hat ein unbekanntes XID gesendet. */
        return TRUE;
    }
    /* Initialisiere V42Bis mit Peer-XidPart. */
    if ( B2_V42bisOpen( B2Vc_ChanId, &Direction, &ParameterP1, &ParameterP2,
                        B2VSc_FrameCommand == B2BSc_Xid ? 1 : 2, B2Vc_B3IsX25
                      )
       )
    {
        return TRUE;
    }
    /* Incoming XID-Part ist okay. */
    /* Update der V.42bis XID Parameter */
    B2Co_CreateCapiXidPlusParameter(Direction, ParameterP1, ParameterP2);
    return FALSE;
}
#endif /* defined(COMPRESSION) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined(COMPRESSION) || defined(B2V42LAPM)
static void B2Rx_UframeCurrentXidPart
       (B2T_XidRxInfoPart    *B2Rx_RxXidInfo)
{
#   if defined(B2V42LAPM)
    USHORT                   BlockSizeRx;
    USHORT                   BlockSizeTx;
#   endif /* defined(B2V42LAPM) */

    assert(B2Rx_RxXidInfo != NULL);
    switch (B2Vc_Service)
    {
#       if defined(COMPRESSION)
        case B2C_ServiceX75WithV42Bis :
#       endif /* defined(COMPRESSION) */
#       if defined(COMPRESSION) && defined(B2V42LAPM)
        case B2C_ServiceX75WithV42BisLapM :
#       endif /* defined(COMPRESSION) && defined(B2V42LAPM) */
#       if defined(B2V42LAPM)
        case B2C_ServiceX75WithV42LapM :
#       endif /* defined(B2V42LAPM) */
            break;
        default :
            return;
    }
    switch (B2Vc_State)
    {
#       if defined(AUTOFRAME)
        case B2C_State7_Data :
            if (! B2Vc_AutoFrameToX75)
            {
                return;
            }
            /* Weiter mit <B2C_State4_Disconnect> */
#       endif /* defined(AUTOFRAME) */
        case B2C_State4_Disconnect :
            /* Xid mu· ein Kommando sein */
            if (! B2VSc_IsCommand)
            {
                return;
            }
#           if defined(COMPRESSION)
            if (! B2Rx_AnalyseXidPart(B2V_XidB2InfoFeld))
            {
                /* verhindert beim SABM das ZurÅckschalten auf X.75 */
                /* und sorgt fÅr XID Antwort im UA. */
                B2VrTx_SendUaWithXid = TRUE;
                return;
            }
#           endif /* defined(COMPRESSION) */
#           if defined(B2V42LAPM)
            switch (B2Vc_Service)
            {
#               if defined(COMPRESSION)
                case B2C_ServiceX75WithV42BisLapM :
#               endif /* defined(COMPRESSION) */
                case B2C_ServiceX75WithV42LapM :
                    if ( ! B2Rx_AnalyseXidV42Part
                           (B2V_XidB2InfoFeld, &BlockSizeRx, &BlockSizeTx)
                         )
                    {
                        B2MSd_XidV42Response();
                    }
                    return;
                default :
                    return;
            }
#           else /* defined(B2V42LAPM) */
            return;
#           endif /* defined(B2V42LAPM) */
#       if defined(B2V42LAPM)
        case B2C_State5_AwaitingEstablishUa :
            /* Mu· Response sein */
            if (B2VSc_IsCommand)
            {
                return;
            }
            switch (B2Vc_Service)
            {
                case B2C_ServiceX75WithV42LapM :
#               if defined(COMPRESSION)
                case B2C_ServiceX75WithV42BisLapM :
#               endif /* defined(COMPRESSION) */
                    if ( B2Rx_AnalyseXidV42Part
                         (B2V_XidB2InfoFeld, &BlockSizeRx, &BlockSizeTx)
                       )
                    {
                        B2Sd_DiscStartTimerSwitchState();
                    }
                    return;
                default :
                    return;
            }
#       endif /* defined(B2V42LAPM) */
        default :
            break;
    }
}
#endif /* defined(COMPRESSION) || defined(B2V42LAPM)
*/
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined(COMPRESSION) || defined(B2V42LAPM)
static void B2Rx_UframeXid(void)
{
    B2T_XidRxInfoPart        *B2Rx_RxXidInfo;

    /* Suche zum aktuellen Handle den Xid-InfoPart (ggf. gibt es keinen) */
    B2Rx_RxXidInfo = B2Sc_GetXidInfoFieldStruktur();
    if (B2Rx_RxXidInfo == NULL)
    {
        return;
    }
    B2Rx_UframeCurrentXidPart(B2Rx_RxXidInfo);
    MEM_SubFree(NULL, B2Rx_RxXidInfo);
}
#endif /* defined(COMPRESSION) || defined(B2V42LAPM) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined(COMPRESSION)
static void B2Rx_V42bisUaState5AwaitingEstablishUa(void)
{
    B2T_XidRxInfoPart        *B2Rx_RxXidInfo;

    assert(B2Vc_State == B2C_State5_AwaitingEstablishUa);
    /* Suche zum aktuellen Handle den Xid-InfoPart (ggf. gibt es keinen) */
    B2Rx_RxXidInfo = B2Sc_GetXidInfoFieldStruktur();
    switch (B2Vc_Service)
    {
        case B2C_ServiceX75WithV42Bis :
#       if defined(B2V42LAPM)
        case B2C_ServiceX75WithV42BisLapM :
#       endif /* defined(B2V42LAPM) */
            if (B2Rx_RxXidInfo == NULL)
            {
                /* Kein Xidpart gefunden. Wenn Services V42Bis eingestellt */
                /* ist, und Ua empfangen, V42* auf No-Compression schalten */
                B2Re_ServiceWithoutV42bis(B2CRe_CloseV42bisNoDisconnect);
                return;
            }
            if (B2Rx_AnalyseXidPart(B2V_XidB2InfoFeld))
            {
                /* Ua mit XID Problem --> Abbau */
                B2Sd_DiscStartTimerSwitchState();
            }
            break;
        default :
            break;
    }
    if (B2Rx_RxXidInfo != NULL)
    {
        MEM_SubFree(NULL, B2Rx_RxXidInfo);
    }
}
#endif /* defined(COMPRESSION) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void B2Rx_UframeUa(void)
{
    switch (B2Vc_State)
    {
        case B2C_State4_Disconnect :
            if (! ChM_IsBChan(B2Vc_ChanId))
            {
                B2Te_RemoveTei(B2Vc_Tei);
            }
            return;
        case B2C_State5_AwaitingEstablishUa :
            if (! B2VSc_IsPFBitSet)
            {
                if (! ChM_IsBChan(B2Vc_ChanId))
                {
                    B2Te_RemoveTei(B2Vc_Tei);
                }
                return;
            }
            /* Vor Statewechsel, den Xid-InfoPart verarbeiten. */
#           if defined(COMPRESSION)
            B2Rx_V42bisUaState5AwaitingEstablishUa();
#           endif /* defined(COMPRESSION) */
            B2Qu_ToLayerDl(DL_ESTABLISH_IND, B2Vc_Ncci, 0);
            B2Ti_StartTimerT203();
            B2Vc_State = B2C_State7_Data;
            /* Wenn diese Ua die Antwort auf ein Reestablish-Sabm war, dann */
            /* alle ungesendeten Iframes erneut senden */
            B2Re_IfReestablishSendPendingData();
            return;
        case B2C_State105_AwaitingEstablishPendingRelease :
            if (! B2VSc_IsPFBitSet)
            {
                if (! ChM_IsBChan(B2Vc_ChanId))
                {
                    B2Te_RemoveTei(B2Vc_Tei);
                }
                return;
            }
            B2Re_ResetMachineFreeListen();
            B2Sd_DiscStartTimerSwitchState();
            return;
        case B2C_State6_AwaitingReleaseUa :
            if (! B2VSc_IsFBitSet)
            {
                if (! ChM_IsBChan(B2Vc_ChanId))
                {
                    B2Te_RemoveTei(B2Vc_Tei);
                }
                return;
            }
            B2Re_ResetMachineFreeListen();
            B2Qu_ToLayerDl(DL_RELEASE_IND, B2Vc_Ncci, 0);
            B2Ti_StopTimer();
            B2Vc_State = B2C_State4_Disconnect;
#           if defined(COMPRESSION)
            B2Re_ServiceWithoutV42bis(B2CRe_CloseV42bisNoDisconnect);
#           endif /* defined(COMPRESSION) */
            return;
        case B2C_State7_Data :
        case B2C_State8_TimerRecovery :
            if (ChM_IsBChan(B2Vc_ChanId))
            {
#               if ! defined(NO_BCHANNEL)
                if (B2VSc_IsCommand)
                {
                    B2MSd_FrmrSwitchState(B2CSc_FrmrNoReason);
                }
#               endif /* ! defined(NO_BCHANNEL) */
                return;
            }
            else
            {
                B2Te_RemoveTei(B2Vc_Tei);
            }
            return;
        case B2C_State113_B2PendingDeaktAktEstablish :
        case B2C_State111_B2PendingDeakt :
        case B2C_State112_B2PendingDeaktAkt :
        case B2C_State115_B2AwaitingB3Establish :
        case B2C_State108_B2WaitFrmrResp :
            assert(ChM_IsBChan(B2Vc_ChanId));
            /* Ignorieren */
            return;
        case B2C_State1_D2TeiUnassigned :
        case B2C_State2_D2AssignAwaitingTei :
        case B2C_State3_D2EstablishAwaitingTei :
            assert(! ChM_IsBChan(B2Vc_ChanId));
            /* Ignorieren */
            return;
        case B2C_State0_Initial :
        case B2C_State100_InitialPendingAktEstablish :
        case B2C_State110_InitialPendingAktEstablishRelease :
        case B2C_State102_X31DeactivatedD1Activated :
        case B2C_State101_InitialPendingAkt_X25ActD1Deact :
        case B2C_State109_InitialPendingAktDeakt :
#           if ! defined(NDEBUG)
            CA_PRINTF( "[%x]:Tab(Ua)@%s:%s(%d)", B2Vc_ChanId,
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
static void B2Rx_UframeDm(void)
{
    switch (B2Vc_State)
    {
        case B2C_State4_Disconnect :
            if (! ChM_IsBChan(B2Vc_ChanId))
            {
                /* ETS 300 125:1991 Seite 69, 5.5.4 3.Strich(-), */
                /* 5.5.6 Absatz 2 und Seite 78 5.8.7 :*/
                /* Falls mîglich Establish durchgefÅhren. */
                /* Im D-Kanal geschieht dieses sofort. Sollte D3 */
                /* dagegen sein, wird sie RELEASE_REQ schicken */
                if (! B2VSc_IsFBitSet)
                {
                    B2Qu_ToLayerDl(DL_ESTABLISH_IND, B2Vc_Ncci, 0);
                    B2Sd_SabmStartTimerSwitchState();
                }
            }
            return;
        case B2C_State108_B2WaitFrmrResp :
            assert(ChM_IsBChan(B2Vc_ChanId));
            /* Kein Break. Goto <B2C_State5_AwaitingEstablishUa> */
        case B2C_State5_AwaitingEstablishUa :
        case B2C_State6_AwaitingReleaseUa :
        case B2C_State105_AwaitingEstablishPendingRelease :
            /* ETS 300 125:1991 Seite 69, 5.5.4 3.Strich(-), */
            /* 5.5.6 Absatz 2 und Seite 78 5.8.7 :*/
            /* Falls mîglich Establish durchgefÅhren. */
            if (! ChM_IsBChan(B2Vc_ChanId))
            {
                if (! B2VSc_IsFBitSet)
                {
                    /* Sabm-Timer lÑuft. Sabm gleich auf Leitung. */
                    return;
                }
            }
            /* X75.Bluebook:Seite 170, 2.4.4.1: UnabhÑngig vom F-Bit */
            /* beendet jedes DM */
#           if defined(COMPRESSION)
            switch (B2Vc_Service)
            {
                case B2C_ServiceX75WithV42Bis :
#               if defined(B2V42LAPM)
                case B2C_ServiceX75WithV42BisLapM :
#               endif /* defined(B2V42LAPM) */
                    if (B2Vc_State != B2C_State6_AwaitingReleaseUa)
                    {
                        /* Falls auf ein gesendetes Xid ein Dm kommt, einfach */
                        /* ignorieren. */
                        return;
                    }
                    break;
                default :
                    break;
            }
#           endif
            /* Initialisiere B2 und informiere B3 */
            B2Re_ResetMachineFreeListen();
            B2Qu_ToLayerDl(DL_RELEASE_IND, B2Vc_Ncci, 2);
            B2Ti_StopTimer();
            B2Vc_State = B2C_State4_Disconnect;
#           if defined(COMPRESSION)
            B2Re_ServiceWithoutV42bis(B2CRe_CloseV42bisNoDisconnect);
#           endif /* defined(COMPRESSION) */
            return;
        case B2C_State7_Data :
        case B2C_State8_TimerRecovery :
#           if ! defined(NO_BCHANNEL)
            if (ChM_IsBChan(B2Vc_ChanId))
            {
                if (B2VSc_IsCommand)
                {
                    B2MSd_FrmrSwitchState(B2CSc_FrmrNoReason);
                }
                return;
            }
#           endif /* ! defined(NO_BCHANNEL) */
            if ( (! B2VSc_IsPFBitSet)
                 || (B2Vc_State == B2C_State8_TimerRecovery)
               )
            {
                B2Re_ReestablishEinleiten(FALSE);
            }
            return;
        case B2C_State1_D2TeiUnassigned :
        case B2C_State2_D2AssignAwaitingTei :
        case B2C_State3_D2EstablishAwaitingTei :
            assert(! ChM_IsBChan(B2Vc_ChanId));
            /* Ignorieren */
            return;
        case B2C_State115_B2AwaitingB3Establish :
        case B2C_State111_B2PendingDeakt :
        case B2C_State112_B2PendingDeaktAkt :
        case B2C_State113_B2PendingDeaktAktEstablish :
            assert(ChM_IsBChan(B2Vc_ChanId));
            /* Ignorieren */
            return;
        case B2C_State0_Initial :
        case B2C_State100_InitialPendingAktEstablish :
        case B2C_State101_InitialPendingAkt_X25ActD1Deact :
        case B2C_State109_InitialPendingAktDeakt :
        case B2C_State110_InitialPendingAktEstablishRelease :
        case B2C_State102_X31DeactivatedD1Activated :
#           if ! defined(NDEBUG)
            CA_PRINTF( "[%x]:Tab(Dm)@%s:%s(%d)", B2Vc_ChanId,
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
static void B2Rx_UframeDisc(void)
{
    USHORT                   Reason;

    switch (B2Vc_State)
    {
        case B2C_State4_Disconnect :
        case B2C_State5_AwaitingEstablishUa :
        case B2C_State105_AwaitingEstablishPendingRelease :
            /* D/Mix:ETS 300 125:1991 Seite 69, 5.5.4. */
            /* B: X75-BlueBook Seite 171, 2.4.4.4.1. */
            B2MSd_Dm();
            return;
        case B2C_State6_AwaitingReleaseUa :
            /* Bei gleichen-UFrames ist mit Ua zu antworten. Timer lÑuft */
            /* weiter. Ua wird weiter erwartet. */
            /* Vergleich X75-BlueBook Seite 171, 2.4.4.5.1 fÅr BKanal */
            /* Vergleich ETS 300 125:1991 Seite 69, 5.5.5.1 fÅr DKanal */
            B2MSd_UaNoXid();
            return;
        case B2C_State8_TimerRecovery :
        case B2C_State7_Data :
            Reason = 0;
            break;
        case B2C_State115_B2AwaitingB3Establish :
        case B2C_State108_B2WaitFrmrResp :
            Reason = 2;
            break;
        case B2C_State111_B2PendingDeakt :
        case B2C_State112_B2PendingDeaktAkt :
        case B2C_State113_B2PendingDeaktAktEstablish :
            assert(ChM_IsBChan(B2Vc_ChanId));
            /* Ignorieren */
            return;
        case B2C_State1_D2TeiUnassigned :
        case B2C_State2_D2AssignAwaitingTei :
        case B2C_State3_D2EstablishAwaitingTei :
            assert(! ChM_IsBChan(B2Vc_ChanId));
            /* Ignorieren */
            return;
        case B2C_State0_Initial :
        case B2C_State102_X31DeactivatedD1Activated :
        case B2C_State101_InitialPendingAkt_X25ActD1Deact :
        case B2C_State100_InitialPendingAktEstablish :
        case B2C_State110_InitialPendingAktEstablishRelease :
        case B2C_State109_InitialPendingAktDeakt :
#           if ! defined(NDEBUG)
            CA_PRINTF( "[%x]:Tab(Disc)@%s:%s(%d)", B2Vc_ChanId,
                       Md_B2State(B2Vc_State), __FILE__, __LINE__
                     );
#           endif /* ! defined(NDEBUG) */
            return;
        default :
            assert(0);
            return;
    }
    /* Abbauwunsch --- okay. */
    B2Re_ResetMachineFreeListen();
    /* Sende UA auf das DISC */
    B2MSd_UaNoXid();
    B2Ti_StopTimer();
    B2Qu_ToLayerDl(DL_RELEASE_IND, B2Vc_Ncci, Reason);
    B2Vc_State = B2C_State4_Disconnect;
#   if defined(COMPRESSION)
    B2Re_ServiceWithoutV42bis(B2CRe_CloseV42bisNoDisconnect);
#   endif /* defined(COMPRESSION) */
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void B2Rx_UframeSabm(void)
{
#   if defined(COMPRESSION)
    BOOL                     OldSendUaWithXid;
#   endif /* defined(COMPRESSION) */

    switch (B2Vc_State)
    {
        case B2C_State4_Disconnect :
            if (! ChM_IsBChan(B2Vc_ChanId))
            {
                B2Re_ResetMachineFreeListen();
                B2Qu_ToLayerDl(DL_ESTABLISH_IND, B2Vc_Ncci, 0);
                /* Sende UA auf das Sabm */
                B2MSd_UaNoXid();
                B2Ti_StartTimerT203();
                B2Vc_State = B2C_State7_Data;
                return;
            }
            /* Sichern des Pollbits */
            B2Vc_UaFBitAfterB3Ua = B2VSc_PfBit;
#           if defined(COMPRESSION)
            /* Sichern des XID UA Infos*/
            OldSendUaWithXid = B2VrTx_SendUaWithXid;
#           endif /* defined(COMPRESSION) */
            B2Re_ResetMachineFreeListen();
#           if defined(AUTOFRAME)
            /* DL_AKT_IND schon im Autoframe/transparent-Modus, d.h. B2 */
            /* wartet auf BestÑtigung von B3. */
            if (! B2Vc_AutoFrameToX75)
#           endif /* defined(AUTOFRAME) */
            {
                B2Qu_ToLayerDl(DL_AKT_IND, 0, 0);
            }
            B2Vc_State = B2C_State115_B2AwaitingB3Establish;
#           if defined(COMPRESSION)
            /* Ua-Info restaurieren, ev. Compression ausschalten. */
            B2VrTx_SendUaWithXid = OldSendUaWithXid;
            if (! B2VrTx_SendUaWithXid)
            {
                B2Re_ServiceWithoutV42bis(B2CRe_ServiceChange);
            }
            return;
#           endif /* defined(COMPRESSION) */
        case B2C_State5_AwaitingEstablishUa :
        case B2C_State105_AwaitingEstablishPendingRelease :
            /* Sende UA auf das Kollisions-Sabm */
            B2MSd_UaXid();
            return;
        case B2C_State6_AwaitingReleaseUa :
             /* X75 B-Kanal: BlueBook 2.4.3 Seite 170 */
            B2MSd_Dm();
            return;
        case B2C_State7_Data :
        case B2C_State8_TimerRecovery :
        case B2C_State108_B2WaitFrmrResp :
#           if defined(AUTOFRAME)
            /* Zu beachten: Aufbau im Autoframe/transparent-Modus, deswegen */
            /* interner Zustand schon StateData --- ok */
            if (! B2Vc_AutoFrameToX75)
#           endif /* defined(AUTOFRAME) */
            {
#               if defined(COMPRESSION)
                B2Re_ServiceWithoutV42bis(B2CRe_CloseV42bisSendDisconnect);
#               endif /* defined(COMPRESSION) */
                if (B2Vr_DataExchanged)
                {
                    B2Re_ReestablishEinleiten(TRUE);
                    /* Sende UA auf das Sabm (ggf. mit Xid) */
                    B2MSd_UaXid();
                    B2Ti_StartTimerT203();
                    B2Vc_State = B2C_State7_Data;
                    B2Re_IfReestablishSendPendingData();
                    return;
                }
            }
#           if defined(COMPRESSION)
            /* Sichern des XID UA Infos*/
            OldSendUaWithXid = B2VrTx_SendUaWithXid;
            B2Re_ResetMachineFreeListen();
            /* Ua-Info restaurieren, ev. Compression ausschalten. */
            B2VrTx_SendUaWithXid = OldSendUaWithXid;
            if (! B2VrTx_SendUaWithXid)
            {
                B2Re_ServiceWithoutV42bis(B2CRe_ServiceChange);
            }
#           else /* defined(COMPRESSION) ||ˇdefined(B2V42LAPM) */
            B2Re_ResetMachineFreeListen();
#           endif /* defined(COMPRESSION) */
            /* Sende UA auf das Sabm (ggf. mit Xid) */
            B2MSd_UaXid();
            B2Ti_StartTimerT203();
            B2Vc_State = B2C_State7_Data;
            return;
        case B2C_State111_B2PendingDeakt :
        case B2C_State112_B2PendingDeaktAkt :
        case B2C_State113_B2PendingDeaktAktEstablish :
        case B2C_State115_B2AwaitingB3Establish :
            assert(ChM_IsBChan(B2Vc_ChanId));
            /* Ignorieren */
            return;
        case B2C_State1_D2TeiUnassigned :
        case B2C_State2_D2AssignAwaitingTei :
        case B2C_State3_D2EstablishAwaitingTei :
            assert(! ChM_IsBChan(B2Vc_ChanId));
            /* Ignorieren */
            return;
        case B2C_State0_Initial :
        case B2C_State100_InitialPendingAktEstablish :
        case B2C_State110_InitialPendingAktEstablishRelease :
        case B2C_State102_X31DeactivatedD1Activated :
        case B2C_State101_InitialPendingAkt_X25ActD1Deact :
        case B2C_State109_InitialPendingAktDeakt :
#           if ! defined(NDEBUG)
            CA_PRINTF( "[%x]:Tab(Sabm)@%s:%s(%d)", B2Vc_ChanId,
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
void B2Rx_UframeHandler(void)
{
    switch (B2VSc_FrameCommand)
    {
        case B2BSc_Ui :
            B2Rx_UframeUi();
            break;
        case B2BSc_Ua :
            B2Rx_UframeUa();
            break;
        case B2BSc_Sabm :
            B2Rx_UframeSabm();
            /* B2V_AutoFrameToX75 unverÑndert lassen, damit im Falle */
            /* Automode das nÑchste(!) 'nicht-SABM' Frame geprÅft wird */
            /* und vom IRQ Handler Fehler an X.75 gemeldet werden kann */
            return;
        case B2BSc_Disc :
            B2Rx_UframeDisc();
            break;
        case B2BSc_Frmr :
            B2Rx_UframeFrmr();
            break;
        case B2BSc_Dm :
            B2Rx_UframeDm();
            break;
#       if defined(COMPRESSION) || defined(B2V42LAPM)
        case B2BSc_Xid :
            B2Rx_UframeXid();
            /* B2V_AutoFrameToX75 unverÑndert lassen, weil */
            /*  o Xid kommt vor Sabm; wozu also Ñndern. */
            /*  o Wenn Xid kommt, dann wurde dieses nur im B2Vc_Service */
            /*    == B2C_ServiceX75WithV42Bis oder */
            /*    B2C_ServiceX75WithV42BisLapM vom Scanner akzeptiert. */
            /*    Sonst liefert Scanner B2CSc_FrmrIgnoreFrame. Folglich */
            /*    kein Autoframing. */
            return;
#       endif /* defined(COMPRESSION) || defined(B2V42LAPM) */
    }
#   if defined(AUTOFRAME)
    /* ab jetzt nur noch X.75 Behandlung */
    B2Vc_AutoFrameToX75 = FALSE;
#   endif /* defined(AUTOFRAME) */
}
