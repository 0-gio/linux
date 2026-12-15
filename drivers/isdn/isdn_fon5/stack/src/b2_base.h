/*---------------------------------------------------------------------------*\

 * $Id: b2_base.h 1.47 2004/08/04 11:38:04Z MPlein Exp $

 * $Log: b2_base.h $
 * Revision 1.47  2004/08/04 11:38:04Z  MPlein
 * -MP: B2State101* umbenannt - in X31 andere Bedeutung als sonst
 * Revision 1.46  2004/08/03 09:38:32Z  MPlein
 * -MP: Vorbereitung DOverB - Deakt/Akt Verhalten wie X31.
 * Revision 1.45  2004/07/14 17:45:19Z  NPansch
 * - MP:D-X75 nach B-Transparent
 * Revision 1.44  2003/07/31 12:48:30Z  Mplein
 * -MP: DL_RELEASE_IND bei DL_DEAKT-IND
 * -MP: erst wenn PH_DEAKT_IND. Dadurch kˆnnen PH_DATA_IND
 * -MP: welche in der Queue zur B2 sind noch bearbeitet werden.
 * -MP: Aufgefallen im AP, Fax. DCN-Frame fehlte.
 * Revision 1.43  2003/02/13 14:58:17Z  Mplein
 * -MP: Cr_Free_Ind wird verzˆgert bis E1 best‰tigt
 * Revision 1.42  2002/10/30 15:34:54Z  Mplein
 * -MP: PPPoE-ƒnderung ¸berarbeitet
 * Revision 1.41  2002/10/24 12:27:54Z  NPansch
 * - NP: Bugfix Scheduler-Stopp/PPPoE: Abfrage, ob PPPoE-Timer l‰uft
 * Revision 1.40  2001/07/18 09:40:47Z  mplein
 * -MP: V42LapM ist neu
 * Revision 1.39  2001/05/14 12:01:28Z  mplein
 * -MP: Kosmetik
 * Revision 1.38  2001/05/08 15:36:36Z  mplein
 * -MP/HJO: PPPoE auf Kanal 0
 * Revision 1.37  2001/02/15 15:01:38Z  mplein
 * -MP: C4 + X.31: Incoming Call auf Controller 2..4 failed
 *      Machinenselektion war ¸ber Channeltyp und Tei:
 *      ChannelNr damit immer 0
 * Revision 1.36  2000/12/21 09:45:27Z  HJOrtmann
 * - MP: da gab's doch noch 'nen X.75 Fehler(LAPB/LAPD):
 *      RNR mit anschlieﬂendem schnellen RR lˆschte IFrameTimer
 * Revision 1.35  2000/06/29 11:27:50Z  HJOrtmann
 * - HJO/MP: IsX25 behalten wg. V.42bis
 * Revision 1.34  2000/02/02 15:00:37Z  HJOrtmann
 * - MP: (?)
 * Revision 1.33  1999/11/17 13:16:18Z  HJOrtmann
 * - HJO/MP: bei pending AKT_REQs Protokoll richtig umschalten (T1)
 * Revision 1.32  1999/09/15 09:02:50Z  HJOrtmann
 * - HJO/Sven: f¸r 16bit Umgebung
 * Revision 1.31  1999/09/06 13:10:35Z  HJOrtmann
 * - HJO/MP: Parameter E3->E2->E3 (f¸r NCCI/sp‰ter PLCI),
 *            DATA_ Messages mit Connection Identifier
 * Revision 1.30  1999/05/04 13:19:48  HJOrtmann
 * - HJO/MP: - C4 ƒnderungen, d.h. Unterst¸tzung mehrerer
 *             Interfaces (D_MAX_CHANNEL)
 *           - D2_NO_LAPD f¸r GSM Unterst¸tzung
 * Revision 1.29  1998/12/09 15:41:27  HJOrtmann
 * - HJO/MP: neue Variable(nname) f¸r Reset und X25
 * Revision 1.28  1998/11/11 16:14:00  HJOrtmann
 * - HJO/MP: Debugausgaben ¸ber MDEBUG
 *           *ResetAllRessourcen (nur C_PASSIV) vorbereitet
 * Revision 1.27  1998/03/31 13:02:59  HJOrtmann
 * - MP: mehrfache Protokollumschaltung (B2/B1) mˆglich.
 *       ACHTUNG: PH_AKT_REQ(NULL) mˆglich !!!
 * Revision 1.26  1998/03/09 10:46:55  HJOrtmann
 * - HJO/MP: T1 ƒnderungen (Speichern der B2 Header)
 * Revision 1.25  1998/02/23 09:18:49  HJOrtmann
 * - HJO/MP: AKT_REQ Parameter beachten
 * Revision 1.24  1998/01/16 15:23:19  HJOrtmann
 * - MP: neue E2 (Statusmaschinen), neue Ressourcefreigabe (kein READY_IND mehr)
 * Revision 1.23  1997/12/19 11:40:48  HJOrtmann
 * - HJO: Compiler warnings reduziert
 * Revision 1.22  1997/12/18 15:55:25  HJOrtmann
 * - HJO/MP: V.42bis f¸r X.25 mehr als f¸r X.75 alloziieren
 * Revision 1.21  1997/10/21 16:22:56  hjortmann
 * - HJO/MP: f¸r X.31 DeactReq bearbeiten
 * Revision 1.20  1997/10/17 09:57:01  hjortmann
 * - HJO: Probleme bei B1 V1.4 und Nutzung OnChipSpeicher
 *        Optimierung raus; weitere Untersuchung notwendig !
 * Revision 1.19  1997/10/10 15:24:43  hjortmann
 * - HJO: f¸r B1/T1 B2_CurrentMaschine auf dem 'schnellen' RAM anlegen
 * Revision 1.18  1997/05/29 10:15:03  HJOrtmann
 * - HJO/MP: IFrameT200 Behandlung BugFixed
 * Revision 1.17  1997/04/07 14:43:02  HJORTMANN
 * - HJO/MP: B2V_DataReqToLayer1 jetzt ZÑhler der SendewÅnsche
 * Revision 1.16  1997/03/27 09:34:11  HJORTMANN
 * - HJO: Erzeugen der B-Kanal-Maschinen als Array; damit Selektion Åber Index
 *        mîglich; kein lineares Suchen mehr
 * Revision 1.15  1996/10/29 18:11:00  HJORTMANN
 * - HJO/MP: D2/B2/X31 nach StateDiagramm neu
 * Revision 1.14  1996/10/24 12:24:20  HJORTMANN
 * - HJO: AKT_REQ im B-Kanal mit ParameterÅbergabe
 * Revision 1.13  1996/10/18 14:31:48  HJORTMANN
 * - HJO/MP: Messages Åberarbeitet
 * Revision 1.12  1996/09/27 10:44:16  HJORTMANN
 * - HJO/MP: Umstellen auf 32bit Queue Operationen
 * Revision 1.11  1996/09/23 12:58:28  HJORTMANN
 * - HJO/MP: Maske fÅr Moduloberechnung nutzen
 * Revision 1.10  1996/09/23 12:47:26  HJORTMANN
 * - HJO/MP: fÅr T1 (MUNICH) SFrames kopieren (T1_B)
 * Revision 1.9  1996/07/29 18:42:05  HJORTMANN
 * - HJO: Syntaxfehler bei PICO gelîst
 * Revision 1.8  1996/07/24 18:36:13  DFRIEDEL
 * - Diego/MP: Integration MULTI_D2, D2/D3ChanEnqueue, Timer, Konfiguration
 * Revision 1.7  1996/07/18 16:38:45  HJORTMANN
 * - MP: V.120 asynchron und bit transparent mode
 *       dabei erste 32-bit Queue eingefÅhrt
 * Revision 1.6  1996/06/21 15:57:45  HJORTMANN
 * - HJO: V.42bis neue Schnittstelle
 * Revision 1.5  1996/06/17 19:59:16  DFRIEDEL
 * - Diego/MP: erster Ansatz MULTI_D2 (define eingefÅhrt)
 *             offene Punkte: mehrere D2-Timer, Kanalselektion fÅr
 *             D3-Messages
 * Revision 1.4  1996/06/17 17:38:11  HJORTMANN
 * - HJO/MP: D2 Abnahme gemÑ· CTS2
 *           V.42 bis Vorarbeiten
 * Revision 1.3  1996/05/15 11:33:26  HJORTMANN
 * - HJO/MP: lost UA --> kein Reestablish, wenn noch keine Daten ausgetauscht
 *           wurden
 * Revision 1.2  1996/04/23 16:50:08  HJORTMANN
 * -HJO/MP: AUTOFRAME eingebaut
 * Revision 1.1  1996/03/08 16:21:18  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

#ifndef _B2_BASE_H
#define _B2_BASE_H

/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#include "b2_const.h"
#include "b2_rx.h"
#include "b2_tx.h"
#include "b2_irq.h"
#include "dconsts.h"
#include "b2_pppoe.h"
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
typedef enum
{
    B2C_D1Disconnect,
    B2C_D1Connect,
    B2C_D1InConnect
} B2T_D1State;
/*-------------------------------------------------------------------------*\
 * Konstante Anzahl Bytes fÅr die in der Capi-Spec definierten Xids
 * Es mu· gelten: B2C_X75XidInfoSize <= (B2CSc_V42XidFrameLength + x),
 * da der gleiche Buffer fÅr V42LapM verwendet wird (x sind dabei ein paar
 * beliebige Bytes mehr, falls Fremdsoftware anders kodiert).
\*-------------------------------------------------------------------------*/
#if defined(COMPRESSION) || defined(B2V42LAPM)
#define B2C_X75XidInfoSize   25
extern BYTE                  B2_XidV42bisDefault[B2C_X75XidInfoSize + 1];
#endif /* defined(COMPRESSION) || defined(B2V42LAPM) */
/*-------------------------------------------------------------------------*\
 * Wo sind die Xid's zu Ñndern (laut Capi-Spec) ?
\*-------------------------------------------------------------------------*/
#if defined(COMPRESSION)
#define B2C_XidDirectionOffset    17
#define B2C_XidParameterP1Offset  20
#define B2C_XidParameterP2Offset  (B2C_X75XidInfoSize - 1)
#endif /* defined(COMPRESSION) */
/*-------------------------------------------------------------------------*\
 * Welche Services unterstÅtzt die Ebene 2
\*-------------------------------------------------------------------------*/
typedef enum
{
  B2C_ServiceX75,
# if defined(COMPRESSION)
  B2C_ServiceX75WithV42Bis,
# endif /* defined(COMPRESSION) */
# if defined(COMPRESSION) && defined(B2V42LAPM)
  B2C_ServiceX75WithV42BisLapM,
# endif /* defined(COMPRESSION) && defined(B2V42LAPM) */
# if defined(B2V42LAPM)
  B2C_ServiceX75WithV42LapM,
# endif /* defined(B2V42LAPM) */
# if defined(V120)
  B2C_ServiceX75WithV120Asynchron,
  B2C_ServiceX75WithV120Transparent,
# endif /* definded(V120) */
# if defined(AUTOFRAME)
  B2C_ServiceAutoFrame,
# endif
# if defined(PPPoEther)
  B2C_ServicePPPoE,
# endif /* defined(PPPoEther) */
  B2C_ServiceTransparent
} B2T_Service;
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined(COMPRESSION) || defined(B2V42LAPM)
typedef struct
{
    /* Damit die Datenpakete dynamisch erzeugen kînnen */
    LI                       ListenInfo;
    /* Handle der Ebene 2 unter dem der Kopf gespeichert wurde */
    USHORT                   Handle;
    /* Hier wird das Xid-Infofeld abgelegt. */
    BYTE                     XidInfoPart[B2C_X75XidInfoSize];
} B2T_XidRxInfoPart;
#define B2V_XidB2Handle      B2Rx_RxXidInfo->Handle
#define B2V_XidB2InfoFeld    B2Rx_RxXidInfo->XidInfoPart
#endif /* defined(COMPRESSION)  || defined(B2V42LAPM) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined(V120)
typedef USHORT               B2T_Lli;
#endif /* defined(V120) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined(B2V42LAPM)
typedef unsigned int         B2T_Dlci;
#endif /* defined(B2V42LAPM) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
typedef struct
{
    /* Nach Remote - Windowsize */
    BYTE                     TxWindowSize;
    /* MS nach IWF - Windowsize */
    BYTE                     RxWindowSize;
    /* Acknowledgement Timeout */
    BYTE                     AcknowledgeTimeoutT1;
    /* Anzahl Retransmission bis Error */
    BYTE                     RetransmissionCount;
    /* Welche Tei ist eingestellt ? */
    B2T_Tei                  Tei;
    /* Welche Sapi ist eingestellt ? */
    B2T_Sapi                 Sapi;
#   if defined(V120)
    /* Welcher Lli bei V120 ist eingestellt ? */
    B2T_Lli                  Lli;
#   endif /* defined(V120) */
    /* Welcher Service ist gewÑhlt (Nur BKanÑle) */
    B2T_Service              Service;
    /* Addresskodierung der Adresse A laut Ebene 3 */
    BYTE                     B3AdresseA;
    /* Addresskodierung der Adresse B laut Ebene 2 */
    BYTE                     B3AdresseB;
    /* Wieviel Sequenznummern gibt es */
    BYTE                     CountSeqNumbers;
#   if defined(B2V42LAPM)
    B2T_Dlci                 Dlci;
    /* Anker auf zu sendene Xid's fÅr V42 LapM */
    BYTE                     *TxXidV42InfoPart;
    /* SRej-Frames erlaubt */
    BOOL                     WithSRej;
#   endif /* defined(B2V42LAPM) */
#   if defined(COMPRESSION) || defined(B2V42LAPM)
    /* Anker auf empfangene Xid's */
    B2T_XidRxInfoPart        *RxXidInfoPartList;
#   endif /* defined(COMPRESSION) || defined(B2V42LAPM) */
#   if defined(COMPRESSION)
    /* Anker auf zu sendene Xid's */
    BYTE                     * TxXidV42bisInfoPart;
#   endif /* defined(COMPRESSION) */
#   if defined(AUTOFRAME)
    /* Welcher Service wurde bei SetProtocol() eingestellt ? Falls Service */
    /* zur Laufzeit verÑndert wird, steht hier der Capi-Wunsch */
    B2T_Service              ServiceFromSetProtocol;
    /* Umschaltung vom AutoFrameMode nach X.75 ? */
    BOOL                     AutoFrameToX75;
#   endif
} B2T_Facilitys;
#define B2Vc_Facilitys              B2Vc_ConfigPart.Facilitys
#define B2Vc_RxWindowSize           B2Vc_Facilitys.RxWindowSize
#define B2Vc_TxWindowSize           B2Vc_Facilitys.TxWindowSize
#define B2Vc_AckTimeout             B2Vc_Facilitys.AcknowledgeTimeoutT1
#define B2Vc_RetransCount           B2Vc_Facilitys.RetransmissionCount
#define B2Vc_Tei                    B2Vc_Facilitys.Tei
#define B2Vc_Sapi                   B2Vc_Facilitys.Sapi
#define B2Vc_Service                B2Vc_Facilitys.Service
#define B2Vc_B3AdresseA             B2Vc_Facilitys.B3AdresseA
#define B2Vc_B3AdresseB             B2Vc_Facilitys.B3AdresseB
#define B2Vc_CountSeqNumbers        B2Vc_Facilitys.CountSeqNumbers
#if defined(B2V42LAPM)
#define B2Vc_Dlci                   B2Vc_Facilitys.Dlci
#define B2Vc_WithSRej               B2Vc_Facilitys.WithSRej
#define B2Vc_TxXidV42Part           B2Vc_Facilitys.TxXidV42InfoPart
#endif /* defined(B2V42LAPM) */
#if defined(COMPRESSION)
#define B2Vc_TxXidV42bisPart        B2Vc_Facilitys.TxXidV42bisInfoPart
#endif /* defined(COMPRESSION) */
#if defined(COMPRESSION) || defined(B2V42LAPM)
#define B2Vc_RxXidInfoPartList      B2Vc_Facilitys.RxXidInfoPartList
#endif /* defined(COMPRESSION) || defined(B2V42LAPM) */
#if defined(AUTOFRAME)
#define B2Vc_AutoFrameToX75         B2Vc_Facilitys.AutoFrameToX75
#define B2Vc_ServiceFromSetProtocol B2Vc_Facilitys.ServiceFromSetProtocol
#endif /* defined(AUTOFRAME) */
#if defined(V120)
#define B2Vc_Lli                    B2Vc_Facilitys.Lli
#endif /* defined(V120) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#define B2M_IsModulo8        (B2Vc_CountSeqNumbers == B2CCo_X75Modulo8)
#define B2M_IsModulo128      (B2Vc_CountSeqNumbers == B2CCo_X75Modulo128)
/*-------------------------------------------------------------------------*\
 * Im Kommentar steht jedem State die Statenummer voran. Diese sind den
 * Statetabellen der Dokumentation zu entnehmen. Dahinter steht, in welchem
 * Kontext diese Message auftreten kann. X=X31, B=BKanal, D=DKanal,
 * T=Transparent
\*-------------------------------------------------------------------------*/
typedef enum
{
    /* DXBT */ B2C_State0_Initial,
    /* DXBT */ B2C_State100_InitialPendingAktEstablish,
    /* DX== */ B2C_State110_InitialPendingAktEstablishRelease,
    /* =X== */ B2C_State102_X31DeactivatedD1Activated,
    /* =XBT */ B2C_State101_InitialPendingAkt_X25ActD1Deact,
    /* ==BT */ B2C_State109_InitialPendingAktDeakt,
    /* ==BT */ B2C_State111_B2PendingDeakt,
    /* ==BT */ B2C_State112_B2PendingDeaktAkt,
    /* ==BT */ B2C_State113_B2PendingDeaktAktEstablish,
    /* DX== */ B2C_State1_D2TeiUnassigned,
    /* DX== */ B2C_State2_D2AssignAwaitingTei,
    /* DX== */ B2C_State3_D2EstablishAwaitingTei,
    /* DXBT */ B2C_State4_Disconnect,
    /* DXB= */ B2C_State5_AwaitingEstablishUa,
    /* DXB= */ B2C_State105_AwaitingEstablishPendingRelease,
    /* DXBT */ B2C_State6_AwaitingReleaseUa,
    /* DXBT */ B2C_State7_Data,
    /* DXB= */ B2C_State8_TimerRecovery,
    /* ==B= */ B2C_State115_B2AwaitingB3Establish,
    /* ==B= */ B2C_State108_B2WaitFrmrResp
} B2T_States;
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
typedef struct
{
    /* BKanal, DKanal, Rlp, ... ? */
    ChT_Channel              ChanId;
    /* Status der B2-Machine */
    B2T_States               State;
    /* Letzte Message (DL_DATA_...) von DeQueue */
    USHORT                   Message;
    /* Letzter 1.Parameter von DeQueue */
    int32                    Param1;
    /* Letzter 2.Parameter von DeQueue */
    int32                    Param2;
} B2T_Descript;
#define B2Vc_Message         B2Vc_Descript.Message
#define B2Vc_Handle          B2Vc_Descript.Param1
#define B2Vc_Param2          B2Vc_Descript.Param2
#define B2Vc_State           B2Vc_Descript.State
#define B2Vc_ChanId          B2Vc_Descript.ChanId
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
typedef struct
{
    /* Informationen fÅr den Rx-Fall */
    B2TRx_Info               Rx;
    /* Informationen fÅr den Tx-Fall */
    B2TTx_Info               Tx;
    /* Information ob schon Datenaustausch stattgefunden hat */
    BOOL                     DataExchanged;
    /* Hat Ebene 3/Capi/Appl ein Reset Req initiert. */
    BOOL                     ResetReqWait;
} B2T_ReInitPart;
#define B2Vr_DataExchanged        B2Vr_ReInitPart.DataExchanged
#define B2Vr_ResetReqWait         B2Vr_ReInitPart.ResetReqWait
/*-------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------*/
typedef struct
{
    /* Header des beanstandeten Frames. */
    BYTE                     FrameHeader[B2CCo_X75SizeOfUHeaderFrmr128];
    /* Eigene Nr- und Ns-Werte zum beanstandeten Frames. */
    BYTE                     OwnValues;
    /* Eigene Nr- und Ns-Werte zum beanstandeten Frames. */
    BYTE                     OwnValues128;
    /* Bitmaske was beanstandet wurde. */
    BYTE                     Reason;
    /* Den letzten gescannten Header */
    BYTE                     LastReceivedHeader
                             [B2CCo_X75SizeOfUHeaderFrmr128];
} B2T_Frmr;
#define B2Vc_FrmrFrameHeader  B2Vc_ConfigPart.Frmr.FrameHeader
#define B2Vc_FrmrOwnValues    B2Vc_ConfigPart.Frmr.OwnValues
#define B2Vc_FrmrOwnValues128 B2Vc_ConfigPart.Frmr.OwnValues128
#define B2Vc_FrmrReason       B2Vc_ConfigPart.Frmr.Reason
#define B2Vc_LastScanHeader   B2Vc_ConfigPart.Frmr.LastReceivedHeader
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#define B2C_NoFinalTxSframe  B2BSc_Undef
typedef struct
{
    /* Ist SframeTyp != B2C_NoFinalTxSframe, dann diese Struktur als Sframe */
    /* als nÑchstes auf die Leitung schicken */
    B2T_Header               SframeTyp;
    /* Die N(R) die bei diesem Sframe verwendet werden mu· */
    BYTE                     AcknowledgeNr;
} B2T_TxFinalSFrame;
#define B2Vc_TxFinalSframeNr  B2Vc_ConfigPart.TxFinalSframe.AcknowledgeNr
#define B2Vc_TxFinalSframeTyp B2Vc_ConfigPart.TxFinalSframe.SframeTyp
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined(T1_B)
/* Im Falle der Hardware MUNICH: DMA Operation im Hintergrund, deswegen */
/* mÅssen auch die S & I Frames kopiert werden. Platz fÅr 7 Sframes, */
/* 7 Iframes + 7 Rej-Iframes. */
/* <B2CTx_CountSIframeIrqBufferMask> mu· Zweierpotenz -1 sein ! */
#define B2CTx_CountSIframeIrqBufferMask  0x1f
#endif /* defined(T1_B) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined(B2V42LAPM)
typedef struct
{
    /* Damit die Datenpakete dynamisch erzeugen kînnen */
    LI                       ListenInfo;
    /* Nr-Info */
    B2T_Header               Nr;
} B2T_SRejQueue;
#endif /* defined(B2V42LAPM) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
typedef struct
{
    /* Ist noch ein DL_CR_FREE_REQ pending ? */
    BOOL                     IsPending;
    /* Param1=Ncci des austehenden DL_CR_FREE_REQ */
    int32                    Ncci;
} B2T_CrFreePendingInfo;
#define B2Vc_PendingCrFreeReq     B2Vc_ConfigPart.CrFreeReq.IsPending
#define B2Vc_PendingCrFreeReqNcci B2Vc_ConfigPart.CrFreeReq.Ncci
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if (! defined(NO_BCHANNEL))
typedef struct
{
    /* Muss ein DL_RELEASE_IND nach PH_DEAKT_IND geschickt werden ? */
    BOOL                     IsPending;
    /* Wer war der Auslîser des DL_RELEASE_IND ? */
    int32                    Reason;
} B2T_PendingReleaseIndInfo;
#define B2Vc_PendingReleaseInfo        B2Vc_ConfigPart.PendingReleaseInfo
#define B2Vc_PendingReleaseIndToLayer3 B2Vc_PendingReleaseInfo.IsPending
#define B2Vc_PendingReleaseIndReason   B2Vc_PendingReleaseInfo.Reason
#endif /* (! defined(NO_BCHANNEL)) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
typedef struct
{
    /* Beschreibung der Datenstrukturen zur B2 */
    B2T_Descript             Descript;
    /* Frmr-Informations */
    B2T_Frmr                 Frmr;
    /* Speichert Bitmaske, welche Frames belegt sind */
    B2TRx_FreeList           RxFreeList;
    /* WindowSizes, Timeouts, RepeatValues, .. */
    B2T_Facilitys            Facilitys;
    /* X75-Adresse fÅr Commandframes */
    BYTE                     CommandAdresse;
    /* X75-Adresse fÅr Responseframes */
    BYTE                     ResponseAdresse;
    /* TRUE, wenn Aufbau lokal, FALSE wenn Aufbau vom Peer initiert */
    BOOL                     Initiator;
    /* Wie viele TxReqs soll ein PH_DATA_REQ erhalten ? */
    USHORT                   ReqsToLayer1;
    /* Tx-Buffer */
    B2TTx_Buffers            TxBuffer;
    /* Buffer in dem die einlaufenden Message gespeichert werden */
    B2TRx_X75Buffer          *RxBuffer;
    /* Darf das Frame nach der Bearbeitung freigegeben werden */
    BOOL                     FreeFrame;
    /* Datenbereich vom Ui */
    BYTE                     *UiData;
    /* Im B/Mixed-Kanal mu· das P-Bit eines Incoming-Sabm gemerkt werden. */
    /* Da erst eine Genehmigung von Ebene 3 eingeholt wird, kînnen */
    /* weitere Frames eintreffen, die dann den Scannerinhalt Åberschreiben. */
    B2T_Header               UaFBitAfterB3Ua;
    /* FÅr welchen Handle ist zur Zeit ein Timer am laufen ? */
    BOOL                     RunningTimerHandle;
    /* Soll SFrame(F=1) mit folgender N(R) als nÑchstes auf die Leitung? */
    /* (z.B. vor Reestablish-Sabm). */
    B2T_TxFinalSFrame        TxFinalSframe;
    /* Wenn Transparent/X75 ein DL_AKT_REQ verzîgert an die B1 senden will, */
    /* mÅ· Param1 gemerkt werden. */
    int32                    AktReqParam1;
    /* Ncci fÅr aktuelle Verbindung */
    int32                    Ncci;
    /* Wenn B3 X.25 fÅhrt, mu· bei V.42bis mehr alloziiert merden. */
    BOOL                     B3IsX25;
#   if defined(B2V42LAPM)
    /* Queue mit allen N(S) fÅr den Irq-Handler zum senden eines SRej */
    B2T_SRejQueue            *TxSRejQueue;
#   endif /* defined(B2V42LAPM) */
#   if defined(T1_B)
    /* Die T1 puffert die Tx-Adressen zwischen. Deshalb darf die */
    /* nachtrÑgliche N(R)-Optimierung nicht mehr erfolgen. Grund. N(R) */
    /* kînnte sonst in ein RR-Frame gepatched werden obwohl Iframe noch */
    /* nicht auf Leitung (auch diese Adresse von T1 gespeichert). */
    BYTE                     *T1SIFrameIrqBuffer
                             [B2CTx_CountSIframeIrqBufferMask + 1];
    /* Index auf nÑchsten SframeIrq-Buffer */
    USHORT                   NextT1SIFrameIrqBuffer;
#   endif /* defined(T1_B) */
#   if defined(PPPoEther)
    /* Alles zum Thema PPPoE */
    B2T_PPPoEConfigPart      PPPoEConfigPart;
#   endif /* defined(PPPoEther) */
    B2T_CrFreePendingInfo    CrFreeReq;
#   if (! defined(NO_BCHANNEL))
    /* Info, ob DL_RELEASE_IND nach PH_DEAKT_IND geschickt werden muss. */
    B2T_PendingReleaseIndInfo PendingReleaseInfo;
#   endif /* (! defined(NO_BCHANNEL)) */
} B2T_ConfigurePart;
#if defined(B2V42LAPM)
#define B2Vc_TxSRejQueue             B2Vc_ConfigPart.TxSRejQueue
#endif /* defined(B2V42LAPM) */
#define B2Vc_UiData                  B2Vc_ConfigPart.UiData
#define B2Vc_FreeFrame               B2Vc_ConfigPart.FreeFrame
#define B2Vc_Descript                B2Vc_ConfigPart.Descript
#define B2Vc_DataReqToLayer1         B2Vc_ConfigPart.ReqsToLayer1
#define B2Vc_Initiator               B2Vc_ConfigPart.Initiator
#define B2Vc_ResponseAdresse         B2Vc_ConfigPart.ResponseAdresse
#define B2Vc_CommandAdresse          B2Vc_ConfigPart.CommandAdresse
#define B2Vc_UaFBitAfterB3Ua         B2Vc_ConfigPart.UaFBitAfterB3Ua
#define B2Vc_RunningTimerHandle      B2Vc_ConfigPart.RunningTimerHandle
#define B2Vc_AktReqParam1            B2Vc_ConfigPart.AktReqParam1
#define B2Vc_Ncci                    B2Vc_ConfigPart.Ncci
#define B2Vc_B3IsX25                 B2Vc_ConfigPart.B3IsX25
#if defined(T1_B)
#define B2VcTx_NextT1SIFrameIrqBuffer B2Vc_ConfigPart.NextT1SIFrameIrqBuffer
#define B2VcTx_T1SIFrameIrqBuffer     B2Vc_ConfigPart.T1SIFrameIrqBuffer
#endif /* defined(T1_B) */
typedef struct
{
    /* Damit die Machinen dynamisch erzeugen werden kînnen */
    /* MUSS als erstes stehen !! */
    LI                       ListenInfo;
    /* Der Teil, der Reinitialisiert werden darf */
    B2T_ReInitPart           ReInit;
    /* Der Teil, der nur einmal Initialisiert werden darf */
    B2T_ConfigurePart        Config;
} B2T_Machine;
#define B2Vr_ReInitPart      B2_CurrentMachine->ReInit
#define B2Vc_ConfigPart      B2_CurrentMachine->Config
/*-------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------*/
#define B2M_IsLifeTimerT203Running() \
        (B2Vc_RunningTimerHandle == B2CTx_SpecialHandleLifeT203)
#define B2M_IsAcknowledgeTimerT200Running() \
        (B2Vc_RunningTimerHandle == B2CTx_SpecialHandleAcknowledgeT200)
#define B2M_IsIframeTimerRunning() \
        (B2Vc_RunningTimerHandle == B2CTx_SpecialHandleIFrameT200)
#define B2M_IsFrmrTimerRunning() \
        (B2Vc_RunningTimerHandle == B2CTx_SpecialHandleFrmrT200)
/*-------------------------------------------------------------------------*\
 * globale Daten
\*-------------------------------------------------------------------------*/
extern B2T_Machine              *B2_CurrentMachine;
extern B2T_Machine              *B2_DMachineAnker[D_MAXCHANNEL];
extern B2T_D1State              B2_D1State[D_MAXCHANNEL];
/*-------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------*/
#define B2M_SaveOldMachine()    B2_OldMachine = B2_CurrentMachine
#define B2M_RestoreOldMachine() B2_CurrentMachine = B2_OldMachine
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
typedef void                 (*B2T_StateFunc)(void);
typedef struct
{
    USHORT                   Message;
    B2T_StateFunc            Callback;
} B2T_Dispatcher;
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
extern B2T_Dispatcher        B2_X75DispatcherTable[];
extern B2T_Dispatcher        B2_TransparentDispatcherTable[];
#if defined(PPPoEther)
extern B2T_Dispatcher        B2_PPPoEDispatcherTable[];
#endif /* defined(PPPoEther) */
/*-------------------------------------------------------------------------*\
 * Prototypen von Funktionen
\*-------------------------------------------------------------------------*/
extern void B2Co_SelectChanInfo
       (ChT_Channel          Layer);
/*-------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------*/
extern void B2Co_CreateKanalMachinen
       ( ChT_ChannelId       ChanTyp,
         USHORT              MinChanId,
         USHORT              MaxChanId,
         BYTE                CountWindowNr,
         BYTE                MaxB2HeaderSize,
         B2T_Tei             Tei,
         B2T_Sapi            Sapi
       );
/*-------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------*/
#if defined(COMPRESSION)
extern BOOL B2Co_V42BisCheckValues
       ( BYTE              Direction,
         BYTE              ParameterP2
       );
#endif
/*-------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------*/
#if defined(COMPRESSION)
extern void B2Co_CreateCapiXidPlusParameter
       ( int                 Direction,
         int                 ParameterP1,
         int                 ParameterP2
       );
#endif
/*-------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------*/
#if defined(COMPRESSION)
extern int B2Co_X75DirectionToCapiDirection
       (int                  X75Direction);
#endif
/*-------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------*/
#if defined(X31) || defined (MULTI_D2)
extern BOOL B2Co_SelectDMachinesByTeiAndChanId
        ( B2T_Tei            Tei,
          ChT_Channel        ChanId
        );
#endif
/*-------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------*/
#if defined(X31) || defined(MULTI_D2) || defined(DTRANSP_OVER_B)
extern void B2Co_TxIrqSelectNextNonBMachine
       (ChT_Channel          ChanId);
#endif /* defined(X31) || defined(MULTI_D2) || defined(DTRANSP_OVER_B) */
/*-------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------*/
#if defined(X31)
extern void B2Co_SendToAllMixedChannels
       ( USHORT              Message,
         USHORT              Param,
         USHORT              Param2
       );
#endif
/*-------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------*/
#if defined(DTRANSP_OVER_B)
extern void B2Co_SendToAllDOverBChannels
       ( USHORT              Message,
         USHORT              Param1,
         USHORT              Param2
       );
#endif /* defined(DTRANSP_OVER_B) */
/*-------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------*/
extern int B2Co_GetDAnker
       (ChT_Channel          ChanId);
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
extern void B2_X75Handler(void);
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
extern void B2_TransparentHandler(void);
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
extern void B2_X75DlEstablishReq(void);
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
extern void B2_TransparentDestroyListen(void);
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
extern void B2Co_ProtocolActivate
       ( BCHAN                ChanId,
         _cap20_proto         *ProtocolInfo
       );
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
extern void B2_TransparentPhAktInd(void);
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
extern void B2_TransparentDlAktReq(void);
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
extern void B2_TransparentDlReleaseReq(void);
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
extern void B2_TransparentDlEstablishReq(void);
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
extern void B2_TransparentCheckPendingCrFreeReq(void);
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
extern void B2_TransparentDlCrFreeReq(void);
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
extern void B2_TransparentDlDataConf(void);
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
extern void B2_TransparentPhDataInd(void);
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
extern void B2_TransparentSetPendingReleaseIndInfo
       (int32                Reason);
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
extern void B2_TransparentFinishPendingReleaseInd(void);

#endif /* _B2_BASE_H */
