/*---------------------------------------------------------------------------*\

 * $Id: b2_hdl.c 1.74 2004/10/05 11:24:50Z MPlein Exp $

 * $Log: b2_hdl.c $
 * Revision 1.74  2004/10/05 11:24:50Z  MPlein
 * -MP: Kosmetik
 * Revision 1.73  2004/09/10 11:57:04Z  strevisany
 * - Warnings bei ARM raus
 * Revision 1.72  2004/09/09 14:24:53Z  JGlagau
 * - NP/JG: 64Bit Bugfix typecasting f¸r Channel.
 * Revision 1.71  2004/06/02 08:01:03Z  MPlein
 * -MP: DTRANSP_OVER_B
 * Revision 1.70  2004/02/10 12:28:36Z  NPansch
 * - NP/ST: f¸r AR7: Teile trotz gesetztem FRITZX reinnehmen
 * Revision 1.69  2003/10/21 09:45:30Z  Mplein
 * -MP: Anpassung toten Codes. Servicegruppe existiert nicht mehr
 * Revision 1.68  2003/02/13 14:58:33Z  Mplein
 * -MP: Cr_Free_Ind wird verzˆgert bis E1 best‰tigt
 * Revision 1.67  2001/11/26 14:09:35Z  mplein
 * -MP: PH_DEAKT_IND mit (Param1, Param2)
 * Revision 1.66  2001/10/24 12:06:42Z  strevisany
 * - ST: Arm Compiler Warnings beseitigt
 * Revision 1.65  2001/07/18 09:40:49Z  mplein
 * -MP: V42LapM ist neu
 * Revision 1.64  2001/06/07 11:09:13Z  broesicke
 * Revision 1.63  2001/05/08 15:36:40Z  mplein
 * -MP/HJO: PPPoE auf Kanal 0
 * Revision 1.62  2001/02/01 11:24:01Z  HJOrtmann
 * - HJO/ST: D3_RemoteWakeup nicht instanziiert (nur ein PC)
 * Revision 1.61  2001/02/01 10:23:54Z  HJOrtmann
 * - HOJ/ST: CallProc nur erstes Mal nach RemoteWakeup
 * Revision 1.60  2001/01/23 10:18:04Z  HJOrtmann
 * - MP: textueller Rundumschlag
 * Revision 1.59  2000/12/13 10:15:57Z  Strevisany
 * - ST: FRITZX define Syntax berichtigt
 * Revision 1.58  2000/10/26 11:25:02Z  MPommerenke
 * - MaPom: Syntax
 * Revision 1.57  2000/10/25 14:15:10Z  HJOrtmann
 * - HJO: Powermanagement
 * Revision 1.56  2000/09/29 11:18:39Z  HJOrtmann
 * - HJO/ST: bei PowerUp AKT_IND nicht mehr notwendig (w‰re falsch)
 * Revision 1.55  2000/07/26 12:00:32Z  HJOrtmann
 * - HJO: synchrone Initialisierung bei PowerUp
 * Revision 1.54  2000/07/21 15:39:12Z  HJOrtmann
 * - HJO: PowerManagement
 * Revision 1.53  2000/07/21 10:04:28Z  HJOrtmann
 * - HJO: ScheduleControl/Powermanagement
 * Revision 1.52  2000/07/13 13:23:42Z  HJOrtmann
 * - HJO: Vorbereitungen Powermanagement (C_PASSIV)
 * Revision 1.51  2000/07/10 14:22:28Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.50  2000/03/16 14:33:54Z  HJOrtmann
 * - HJO/MP: neues Trace Interface
 * Revision 1.49  2000/02/17 15:56:11Z  HJOrtmann
 * - HJO/KL: Trace f¸r unterschiedliche Controller
 * Revision 1.48  1999/11/22 16:35:12Z  HJOrtmann
 * - MP: unnˆtige Variable entfernt
 * Revision 1.47  1999/11/18 11:07:36Z  HJOrtmann
 * - HJO/MB: D2_State und AT_C
 * Revision 1.46  1999/11/17 13:16:19Z  HJOrtmann
 * - HJO/MP: bei pending AKT_REQs Protokoll richtig umschalten (T1)
 * Revision 1.45  1999/09/08 10:24:47Z  MPommerenke
 * - MaPom: RTOS korrektur
 * Revision 1.44  1999/09/06 14:27:17Z  MPommerenke
 * - MaPom: defines f¸r C4 in RTOS/C4 ge‰ndert
 * Revision 1.43  1999/09/06 13:10:35Z  HJOrtmann
 * - HJO/MP: Parameter E3->E2->E3 (f¸r NCCI/sp‰ter PLCI),
 *            DATA_ Messages mit Connection Identifier
 * Revision 1.42  1999/06/11 09:20:57  MPommerenke
 * - Sven/MaPom: ƒnderung f¸r Fritz!X  / no bchan
 * Revision 1.41  1999/05/04 13:19:50  HJOrtmann
 * - HJO/MP: - C4 ƒnderungen, d.h. Unterst¸tzung mehrerer
 *             Interfaces (D_MAX_CHANNEL)
 *           - D2_NO_LAPD f¸r GSM Unterst¸tzung
 * Revision 1.40  1999/04/22 13:32:41  HJOrtmann
 * - HJO: VCOMM X.31 beachten
 * Revision 1.39  1999/04/20 08:56:05  HJOrtmann
 * - HJO/MP: D2_State umfassend (wg. VCOMM)
 * Revision 1.38  1999/03/30 11:21:25  HJOrtmann
 * - HJO/MP: AutoFrame jetzt auch mit V.42bis Compression
 * Revision 1.37  1998/11/20 13:03:17  HJOrtmann
 * - MP: Ber¸cksichtigen neues B3 Protokoll
 * Revision 1.36  1998/11/11 16:14:01  HJOrtmann
 * - HJO/MP: Debugausgaben ¸ber MDEBUG
 *           *ResetAllRessourcen (nur C_PASSIV) vorbereitet
 * Revision 1.35  1998/03/31 13:03:05  HJOrtmann
 * - MP: mehrfache Protokollumschaltung (B2/B1) mˆglich.
 *       ACHTUNG: PH_AKT_REQ(NULL) mˆglich !!!
 * Revision 1.34  1998/01/16 15:23:34  HJOrtmann
 * - MP: neue E2 (Statusmaschinen), neue Ressourcefreigabe (kein READY_IND mehr)
 * Revision 1.33  1997/12/18 15:55:49  HJOrtmann
 * - HJO/MP: V.42bis f¸r X.25 mehr als f¸r X.75 alloziieren
 * Revision 1.32  1997/10/09 14:20:26  hjortmann
 * - HJO/Josch: Trennung von Trace Implementation/CAPI Funktionalit‰t
 * Revision 1.31  1997/05/05 11:16:47  HJORTMANN
 * - HJO: Erweiterte Informationen ueber Kanalzustand
 * Revision 1.30  1997/04/07 14:43:31  HJORTMANN
 * - HJO/MP: B2V_DataReqToLayer1 jetzt ZÑhler der SendewÅnsche
 * Revision 1.29  1997/03/06 14:55:43  HJORTMANN
 * - HJO/MP: Integration MobileISDN
 * Revision 1.28  1997/03/04 22:42:52  HJORTMANN
 * - HJO: B2/3 Trace ermîglichen
 * Revision 1.27  1997/02/13 10:47:37  DFRIEDEL
 * - Diego: Korrektur D3TraceRx/Tx unknown
 * Revision 1.26  1997/02/12 16:30:44  HJORTMANN
 * - HJO/JOSH: Integration T1 (Optimierung, neue CompilerWarnungen)
 * Revision 1.25  1997/01/31 10:17:25  DFRIEDEL
 * - Diego: D3-Trace nach D2 verlagert, damit USA D3-Trace mîglich wird
 * Revision 1.24  1997/01/30 14:59:45  HJORTMANN
 * - HJO: énderung wg. unterschiedlicher Memorymodelle (first try)
 * Revision 1.23  1996/11/22 13:22:24  HJORTMANN
 * - HJO: X.75 Parameter abhÑngig von der Ebene1 patchbar setzen (wg. GSM)
 * Revision 1.22  1996/11/01 12:32:24  HJORTMANN
 * - HJO/MP: V.42bis Speicheroptimierung Åber Blocksize der Anwendung
 * Revision 1.21  1996/10/29 18:11:01  HJORTMANN
 * - HJO/MP: D2/B2/X31 nach StateDiagramm neu
 * Revision 1.20  1996/10/24 12:24:21  HJORTMANN
 * - HJO: AKT_REQ im B-Kanal mit ParameterÅbergabe
 * Revision 1.19  1996/10/10 18:22:00  HJORTMANN
 * - HJO: PLCI/NCCI Freigabe synchronisiert D/B3<-->CAPI
 * Revision 1.18  1996/10/09 11:54:37  HJORTMANN
 * - HJO: DEAKT_REQ ist DL_, nicht PH_
 * Revision 1.17  1996/10/04 10:56:58  HJORTMANN
 * - HJO/MP: 32bit QueueOps von E1 bis CAPI - Step 1
 * Revision 1.16  1996/09/27 12:49:14  HJORTMANN
 * - HJO: DEAKT_REQ bei nicht aufgebautem Kanal ist ok
 * Revision 1.15  1996/09/27 10:44:17  HJORTMANN
 * - HJO/MP: Umstellen auf 32bit Queue Operationen
 * Revision 1.14  1996/09/09 15:08:37  HJORTMANN
 *  -HJO: Warninglevel auch fÅr DEBUG Version
 * Revision 1.13  1996/07/24 18:34:09  DFRIEDEL
 * - Diego/MP: Integration MULTI_D2
 *             D2_SingleHandler und X75- und Transparent-Handler in
 *             extra Dateien
 * Revision 1.12  1996/07/18 16:39:49  HJORTMANN
 * - MP: V.120 asynchron und bit transparent mode
 *       dabei erste 32-bit Queue eingefÅhrt
 * Revision 1.11  1996/06/17 19:59:02  DFRIEDEL
 * - Diego/MP: erster Ansatz MULTI_D2 (define eingefÅhrt)
 *             offene Punkte: mehrere D2-Timer, Kanalselektion fÅr
 *             D3-Messages
 * Revision 1.10  1996/06/17 17:39:07  HJORTMANN
 * - HJO/MP: D2 Abnahme gemÑ· CTS2
 *           V.42 bis Vorarbeiten
 * Revision 1.9  1996/06/10 10:37:01  DFRIEDEL
 * - Diego: Integration Fax in E1
 *          énderungen am Transparent-Handler, PH_RELEASE_REQ eingefÅhrt,
 *          BerÅcksichtigung der Information Initiator fÅr die Messages an B3
 * Revision 1.8  1996/05/21 18:58:00  HJORTMANN
 * - HJO: UnterstÅtzung von Reason(B3) nach CAPI 2.0
 * Revision 1.7  1996/05/08 14:56:25  HJORTMANN
 * - HJO/MP: ESTABLISH_REQ gleich fÅr AutoFrame und transparent
 * Revision 1.6  1996/04/30 10:16:15  HJORTMANN
 * - HJO: bei X.31 Aufbau die States nicht durcheinander bringen
 * Revision 1.5  1996/04/29 17:27:58  HJORTMANN
 * - MP: :-(((
 * Revision 1.4  1996/04/29 16:57:38  HJORTMANN
 * - HJO/MP: X.31: PH_AKT_REQ/IND und DL_ESTABLISH_REQ kînnen sich
 *           Åberlagern, deswegen Aufbauwunsch bei Bedarf merken
 * Revision 1.3  1996/04/29 14:54:20  HJORTMANN
 * - HJO,MP: X.31 bei initialem AKT_IND kein automatisches SABM/UA, da sonst
 *           durch nachfolgendes ESTABLISH_REQ der Zustand illegal geÑndert wird.
 * Revision 1.2  1996/04/23 16:50:18  HJORTMANN
 * -HJO/MP: AUTOFRAME eingebaut
 * Revision 1.1  1996/03/08 16:21:20  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#include "basetype.h"
#include "b2_base.h"
#include "b2_queue.h"
#include "messages.h"
#include "ddata.h"
#include "dconsts.h"
#include "critical.h"
#include "debug.h"
#include "trace.h"
#include "mdebug.h"
#include "mem_sub.h"
#if defined (MULTI_D2)
#include "d2_multi.h"
#endif
#if defined (TRACE)
#include "ddata.h"
#endif
#if defined(C_PASSIV) && (! defined(FRITZX) || defined(__linux__))
#include "d3_data.h"
#endif /* defined(C_PASSIV) && (! defined(FRITZX) || defined(__linux__)) */
#if defined(FOR_FUTURE_USE)
/* FOR_FUTURE_USE siehe unten */
#include "b2_timer.h"
#include "b2_reset.h"
#include "b2_scan.h"
#endif /* defined(FOR_FUTURE_USE) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void B2_MessageHandler
       (B2T_Dispatcher       *DispatcherTable)
{
    #if MDebug_E2IncomingMessages || MDebug_HistoryAfterLoading
    MMd_E2IncomingMessages();
    #endif /* MDebug_E2IncomingMessages || MDebug_HistoryAfterLoading */
    while (DispatcherTable->Message != MSG_FKT_NOP)
    {
        if (B2Vc_Message == DispatcherTable->Message)
        {
            (*DispatcherTable->Callback)();
            return;
        }
        DispatcherTable++;
    }
#   if ! defined(NDEBUG)
    CA_PRINTF("B2:%s ignored", MSGTYPE(B2Vc_Message));
#   endif /* ! defined(NDEBUG) */
}
/*-------------------------------------------------------------------------*\
 * Rufe fÅr die aktuelle Machine gemÑ· dem aktuellen Service den
 * entsprechenden Handler auf. Bei X75-Klasse kann am Ende DataReq an
 * Ebene 1 gesendet werden (Peek, da· TxIrq-Handler aktiviert wird).
\*-------------------------------------------------------------------------*/
static void B2_HandlerCurrentMachine(void)
{
    /* Noch kein Sendewunsch an Layer 1 */
    B2Vc_DataReqToLayer1 = 0;
    switch (B2Vc_Service)
    {
#       if defined(AUTOFRAME)
        case B2C_ServiceAutoFrame :
#       endif /* defined(AUTOFRAME) */
#       if (! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B)
        case B2C_ServiceTransparent :
            B2_MessageHandler(B2_TransparentDispatcherTable);
            break;
#       endif /* (! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B) */
        case B2C_ServiceX75 :
#       if defined(COMPRESSION)
        case B2C_ServiceX75WithV42Bis :
#       endif /* defined(COMPRESSION) */
#       if defined(COMPRESSION) && defined(B2V42LAPM)
        case B2C_ServiceX75WithV42BisLapM :
#       endif /* defined(COMPRESSION) && defined(B2V42LAPM) */
#       if defined(B2V42LAPM)
        case B2C_ServiceX75WithV42LapM :
#       endif /* defined(B2V42LAPM) */
#       if defined(V120)
        case B2C_ServiceX75WithV120Asynchron :
        case B2C_ServiceX75WithV120Transparent :
#       endif /* definded(V120) */
            B2_MessageHandler(B2_X75DispatcherTable);
            break;
#       if defined(PPPoEther)
        case B2C_ServicePPPoE :
            B2_MessageHandler(B2_PPPoEDispatcherTable);
            break;
#       endif /* defined(PPPoEther) */
#       if ! defined(NDEBUG)
        default:
            CA_PRINTF( "[%x]B2:Service=%s?", B2Vc_ChanId,
                       Md_GetE2Service(B2Vc_Service)
                     );
            break;
#       endif /* ! defined(NDEBUG) */
    }
    /* Wurde mindestens ein Sendewunsch an Layer 1 gerichtet ? */
    if (B2Vc_DataReqToLayer1 != 0)
    {
        /* Information an Ebene 1, da· wieviel Frames zu senden sind */
        B2Qu_ToLayer1(PH_DATA_REQ, 0, B2Vc_DataReqToLayer1);
    }
}
/*-------------------------------------------------------------------------*\
 * Handelt ein Message aus der B2Queue. Wird an Welt exportiert.
\*-------------------------------------------------------------------------*/
#if (! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B)
void B2_Handler(void)
{
    USHORT                   Message;
    BCHAN                    BChan;
    int32                    Param1;
    int32                    Param2;

    /* Message holen - es mu· eine da sein */
    Message = B2_Dequeue32(&Param1, &Param2, &BChan);
    if (Message == TRACE_IND)
    {
        if (Param2 & 0x8000)
        {
            TraceE2Tx
            (BChan, QUEUE_Param2Ptr(Param1), (int) (Param2 & 0x7fff));
        }
        else
        {
            TraceE2Rx
            (BChan, QUEUE_Param2Ptr(Param1), (int) (Param2 & 0x7fff));
        }
        return;
    }
    B2Co_SelectChanInfo((ChT_Channel) BChan);
    if (Message == DL_AKT_REQ)
    {
        /* Zur Zeit verhindert CAPI ein Umschalten mit aufgebautem BKanal, */
        /* deswegen folgende Zeilen schon mal vorbereitet ... */
#       if defined(FOR_FUTURE_USE)
        _cap20_proto *p1 = (_cap20_proto *)QUEUE_Param2Ptr(Param1);
        if (B2Vc_Service != p1->B2Proto)
        {
            /* Wichtig, fÅr B2Co_SetProtocol() & IRQ Handler */
            B2Vc_State = B2C_State0_Initial;
            switch (B2Vc_Service)
            {
#               if defined(AUTOFRAME)
                case B2C_ServiceAutoFrame :
#               endif /* defined(AUTOFRAME) */
                case B2C_ServiceTransparent :
                    B2_TransparentDestroyListen();
                    break;
                case B2C_ServiceX75 :
#               if defined(COMPRESSION)
                case B2C_ServiceX75WithV42Bis :
#               endif /* defined(COMPRESSION) */
#               if defined(COMPRESSION) && defined(B2V42LAPM)
                case B2C_ServiceX75WithV42BisLapM :
#               endif /* defined(COMPRESSION) && defined(B2V42LAPM) */
#               if defined(B2V42LAPM)
                case B2C_ServiceX75WithV42LapM :
#               endif /* defined(B2V42LAPM) */
#               if defined(V120)
                case B2C_ServiceX75WithV120Asynchron :
                case B2C_ServiceX75WithV120Transparent :
#               endif /* definded(V120) */
                    B2Re_ResetMachineFreeListen();
                    B2Ti_StopTimer();
#                   if defined(COMPRESSION)
                    B2Re_ServiceWithoutV42bis(B2CRe_CloseV42bisNoDisconnect);
#                   endif /* defined(COMPRESSION) */
                    EnterCritical();
                    /* <B2V_TxFinalSframeTyp> Åberlebt jeden */
                    /* Reset-Automatismus. Manuell killen. */
                    B2Vc_TxFinalSframeTyp = B2C_NoFinalTxSframe;
                    B2Vc_Service = B2C_ServiceX75;
#                   if defined(AUTOFRAME)
                    B2Vc_AutoFrameToX75 = FALSE;
#                   endif /* defined(AUTOFRAME) */
                    LeaveCritical();
                    break;
#               if ! defined(NDEBUG)
                default:
                    CA_PRINTF( "[%x]B2:Service=%s?", B2Vc_ChanId,
                               Md_GetE2Service(B2Vc_Service)
                             );
                    break;
#               endif /* ! defined(NDEBUG) */
            }
        }
#       endif /* defined(FOR_FUTURE_USE) */
        B2Co_ProtocolActivate
        (BChan, (_cap20_proto *) QUEUE_Param2Ptr(Param1));
    }
    B2Vc_Message = Message;
    B2Vc_Handle = Param1;
    B2Vc_Param2 = Param2;
    /* Rufe eigentlichen Handler auf (der auf Kanal-Info-Strukt arbeitet */
    B2_HandlerCurrentMachine();
}
#endif /* (! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B) */
/*-------------------------------------------------------------------------*\
 * Handelt ein Message aus der D2Queue. Wird an Welt exportiert.
\*-------------------------------------------------------------------------*/
#if ! defined(MOBILE)
void D2_SingleHandler
     ( ChT_Channel           ChanId,
       USHORT                Message,
       USHORT                Param,
       int32                 Param2
     )
{
    /* Welcher DKanal ist gemeint ? */
    B2Co_SelectChanInfo(ChanId);
    B2Vc_Message = Message;
    B2Vc_Handle = Param;
    B2Vc_Param2 = Param2;
#   if defined(TRACE)
    if (B2Vc_Message == DL_DATA_REQ)
    {
        BYTE                 *pMsg;
        USHORT               usLen;
        USHORT               usOrgLen;

        pMsg  = DDATA_GetBlock((DDATA) B2Vc_Handle);
        usLen = DDATA_GetActLength((DDATA) B2Vc_Handle, &usOrgLen);
#       if ! defined(T1) || defined(T1_D)
        TraceD3Tx(ChanId, pMsg, usLen);
#       endif
    }
#   endif
    /* Rufe eigentlichen Handler auf (der auf Kanal-Info-Strukt arbeitet */
    B2_HandlerCurrentMachine();
}
#endif /* ! defined(MOBILE) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if ! defined(MOBILE)
void D2_Handler(void)
{
    USHORT                   Message;
    USHORT                   Param;
    BCHAN                    ChanId;
    int32                    Param1;
    int32                    Param2;

    /* Message holen - es mu· eine da sein */
    Message = D2_Dequeue32(&Param1, &Param2, &ChanId);
    Param = (USHORT) Param1;
    switch (Message)
    {
        case PH_DATA_IND :
        case PH_INVAL_DATA_IND :
#           if ! defined(D2_NO_LAPD)
            /* Der IrqHandler kennt nur DKanal-Queues. Deshalb ist im */
            /* unteren Byte der eigentliche Parameter (i. d. R. Handle) und */
            /* im oberen Byte der D/Mixed-Kanal enthalten. */
            ChanId = (ChT_Channel) (Param >> 8);
            Param &= 0x00ff;
            break;
#           endif /* ! defined(D2_NO_LAPD) */
        case TIMER_IND:
        case DL_CHECK_TEI_REQ :
        case DL_TEI_DENIED_REQ :
        case DL_TEI_REMOVE_REQ :
        case DL_TEI_ASSIGN_REQ :
        case DL_SET_TIMER_REQ :
            break;
        default:
            assert(ChM_GetChannelTyp(ChanId) == ChC_DChanId);
            break;
    }
#   if defined(MULTI_D2)
    D2_MultiHandler((ChT_Channel) ChanId, Message, Param, Param2);
#   else /* defined(MULTI_D2) */
    D2_SingleHandler((ChT_Channel) ChanId, Message, Param, Param2);
#   endif /* defined(MULTI_D2) */
}
#endif /* ! defined(MOBILE) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
extern int D2_GetState
       (int                  Interface)
{
#   if defined(MULTI_D2)
#   error not implemented
#   endif
#   if defined(AT_C) || defined(M3)
    return FALSE;
#   elif defined(MOBILE)
    return TRUE;
#   else /* defined(MOBILE) */
    B2T_Machine              *B2_CurrentMachine;

    if (Interface == -1)
    {
        for (Interface = 0; Interface < D_MAXCHANNEL; Interface++)
        {
            if (D2_GetState(Interface))
            {
                return TRUE;
            }
        }
        return FALSE;
    }
    B2_CurrentMachine = B2_DMachineAnker[Interface];
    do
    {
        /* Besteht irgendeine Art von Verbindung ? */
        switch (B2Vc_State)
        {
            case B2C_State0_Initial :
            case B2C_State4_Disconnect :
            case B2C_State1_D2TeiUnassigned :
            case B2C_State102_X31DeactivatedD1Activated :
                /* Nein, also weiter suchen. */
                break;
            default :
                return TRUE;
        }
        B2_CurrentMachine = Liste_SelectNext(B2_CurrentMachine);
    } while (B2_CurrentMachine != NULL);
    return FALSE;
#   endif /* defined(MOBILE) */
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined(C_PASSIV) && (! defined(FRITZX) || defined(__linux__))
void D2_PowerUp(void)
{
    D2_SingleHandler(ChC_IsDChan0, PH_DEAKT_IND, 0, 0);
    D3_RemoteWakeup = TRUE;
}
#endif /* defined(C_PASSIV) && (! defined(FRITZX) || defined(__linux__)) */
