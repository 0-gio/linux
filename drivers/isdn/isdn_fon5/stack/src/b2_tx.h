/*---------------------------------------------------------------------------*\

 * $Id: b2_tx.h 1.18 2001/07/18 09:40:53Z mplein Exp $

 * $Log: b2_tx.h $
 * Revision 1.18  2001/07/18 09:40:53Z  mplein
 * -MP: V42LapM ist neu
 * Revision 1.17  2001/05/14 12:01:29Z  mplein
 * -MP: Kosmetik
 * Revision 1.16  2001/05/08 15:36:50Z  mplein
 * -MP/HJO: PPPoE auf Kanal 0
 * Revision 1.15  1999/09/15 09:02:50Z  HJOrtmann
 * - HJO/Sven: für 16bit Umgebung
 * Revision 1.14  1999/09/06 13:10:43Z  HJOrtmann
 * - HJO/MP: Parameter E3->E2->E3 (für NCCI/später PLCI),
 *            DATA_ Messages mit Connection Identifier
 * Revision 1.13  1998/12/09 16:02:30  HJOrtmann
 * - HJO/MP: DL_RESET_REQ/IND bearbeiten
 * Revision 1.12  1998/01/16 15:24:51  HJOrtmann
 * - MP: neue E2 (Statusmaschinen), neue Ressourcefreigabe (kein READY_IND mehr)
 * Revision 1.11  1997/05/29 10:15:05  HJOrtmann
 * - HJO/MP: IFrameT200 Behandlung BugFixed
 * Revision 1.10  1997/01/30 14:59:49  HJORTMANN
 * - HJO: Žnderung wg. unterschiedlicher Memorymodelle (first try)
 * Revision 1.9  1996/10/29 18:11:03  HJORTMANN
 * - HJO/MP: D2/B2/X31 nach StateDiagramm neu
 * Revision 1.8  1996/10/07 12:16:33  HJORTMANN
 * - HJO/MP: B1/2 32bit Handles==Adressen, kein MEM_SubOffset...
 * Revision 1.7  1996/10/02 15:33:25  HJORTMANN
 * - HJO/MP: U/SFrame Handles verschieden von I Frame Handles
 * Revision 1.6  1996/09/27 10:44:19  HJORTMANN
 * - HJO/MP: Umstellen auf 32bit Queue Operationen
 * Revision 1.5  1996/06/21 15:58:00  HJORTMANN
 * - HJO: V.42bis neue Schnittstelle
 * Revision 1.4  1996/06/17 17:39:11  HJORTMANN
 * - HJO/MP: D2 Abnahme gem„á CTS2
 *           V.42 bis Vorarbeiten
 * Revision 1.3  1996/04/29 17:01:36  HJORTMANN
 * - MP: :-)))
 * Revision 1.2  1996/04/29 16:58:32  HJORTMANN
 * - HJO/MP: X.31: PH_AKT_REQ/IND und DL_ESTABLISH_REQ k”nnen sich
 *           berlagern, deswegen Aufbauwunsch bei Bedarf merken
 * Revision 1.1  1996/03/08 16:21:29  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

#ifndef _B2_TX_H
#define _B2_TX_H

/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#include "basetype.h"
#include "listen.h"
#include "b2_const.h"
#if defined(COMPRESSION)
#include "b2_v42.h"
#endif /* defined(COMPRESSION) */
#if defined(PPPoEther)
#include "mbuf.h"
#endif /* defined(PPPoEther) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#define B2MTx_Handle(HandleNo)\
        (BYTE) \
        ((B2CCo_X75NumberOfHandles + (HandleNo)) % B2CCo_X75NumberOfHandles)
/*-------------------------------------------------------------------------*\
 * ListenInfo ist ein Reserviertes Feld fr die Speicherverwaltung.
\*-------------------------------------------------------------------------*/
typedef struct
{
    /* Damit die Datenpakete dynamisch erzeugen k”nnen */
    LI                       ListenInfo;
    /* Handle der Ebene 3 fr Confirmation speichern */
    B3DATA                   Handle;
    /* Param2 der Ebene 3 fr Confirmation speichern */
    int32                    Param2;
#   if defined(COMPRESSION)
    /* Handle des V42Bis Compressionsmoduls. */
    V42TBis_Handle           V42BisHandle;
#   endif /* defined(COMPRESSION) */
#   if defined(PPPoEther)
    MBUF                     *PPPoEPaket;
#   endif /* defined(PPPoEther) */
} B2TTx_PendingFrames;
#define B2VTx_UpLayerHandle  B2Tx_FrameInfo->Handle
#define B2VTx_UpLayerParam2  B2Tx_FrameInfo->Param2
#if defined(COMPRESSION)
#define B2VTx_V42BisHandle   B2Tx_FrameInfo->V42BisHandle
#endif /* defined(COMPRESSION) */
#if defined(PPPoEther)
#define B2VTx_PPPoEPaket     B2Tx_FrameInfo->PPPoEPaket
#endif /* defined(PPPoEther) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined(B2V42LAPM)
typedef enum
{
    B2CTx_SRejPossible       = 0x01,
    B2CTx_SRejNotPossible    = 0x02
} B2TTx_SRejPossible;
#endif /* defined(B2V42LAPM) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
typedef struct
{
    /* Header des Frames */
    BYTE                     *Header;
    /* Adresse der Verwaltungsstruktur zu einem Frame */
    B2TTx_PendingFrames      *IframePending;
#   if defined(B2V42LAPM)
    /* Darf dieses Frame mit SREJ angefordert werden ? */
    B2TTx_SRejPossible       SRejPossible;
#   endif /* defined(B2V42LAPM) */
    /* N(S) SequenzNummer zu diesem Frame */
    BYTE                     NsNumber;
} B2TTx_IframeBuffer;
#define B2MTx_SelectIframe(Handle) B2Tx_IFrame = &B2MTx_IFrames(Handle)
#define B2VTx_IframeNsNumber       B2Tx_IFrame->NsNumber
#define B2VTx_IframeHeader         B2Tx_IFrame->Header
#define B2VTx_IframePending        B2Tx_IFrame->IframePending
#if defined(B2V42LAPM)
#define B2VTx_SRejPossible         B2Tx_IFrame->SRejPossible
#endif /* defined(B2V42LAPM) */
/*-------------------------------------------------------------------------*\
 * Summe der Iframes die gespeichert werden k”nnen
\*-------------------------------------------------------------------------*/
#define B2CTx_SpecialHandleSabmT200        0xf1
#define B2CTx_SpecialHandleDiscT200        0xf2
#define B2CTx_SpecialHandleFrmrT200        0xf3
#define B2CTx_SpecialHandleD1AktT3         0xf4
#define B2CTx_SpecialHandleTeiAssignT202   0xf5
#define B2CTx_SpecialHandleLifeT203        0xf6
#define B2CTx_SpecialHandleAcknowledgeT200 0xf7
#define B2CTx_SpecialHandleIFrameT200      0xf8
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#define B2CTx_BaseUframeHandle  0x80
#if defined(COMPRESSION) || defined(B2V42LAPM)
#define B2CTx_CountUframeHandle (9 + 1)
#else /* defined(COMPRESSION) || defined(B2V42LAPM) */
#define B2CTx_CountUframeHandle (6 + 1)
#endif /* defined(COMPRESSION) || defined(B2V42LAPM) */
typedef enum
{
    B2CTx_SabmHandle           = (0 + B2CTx_BaseUframeHandle),
    B2CTx_UaHandle             = (1 + B2CTx_BaseUframeHandle),
    B2CTx_DiscHandle           = (2 + B2CTx_BaseUframeHandle),
    B2CTx_DmHandle             = (3 + B2CTx_BaseUframeHandle),
    B2CTx_UiHandle             = (4 + B2CTx_BaseUframeHandle),
    B2CTx_FrmrHandle           = (5 + B2CTx_BaseUframeHandle),
    B2CTx_SframeHandle         = (6 + B2CTx_BaseUframeHandle),
#   if defined(COMPRESSION) || defined(B2V42LAPM)
    B2CTx_XidHandle            = (7 + B2CTx_BaseUframeHandle),
    B2CTx_XidV42Handle         = (8 + B2CTx_BaseUframeHandle),
    B2CTx_TestHandle           = (9 + B2CTx_BaseUframeHandle),
#   endif /* defined(COMPRESSION) || defined(B2V42LAPM) */
    B2CTx_NoHandle             = ( B2CTx_CountUframeHandle
                                   + B2CTx_BaseUframeHandle
                                 )
} B2TTx_UFramesHandles;
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
typedef enum
{
    B2BTx_SendSabm           = (1 << 0),
    B2BTx_SendUa             = (1 << 1),
    B2BTx_SendDisc           = (1 << 2),
    B2BTx_SendDm             = (1 << 3),
    B2BTx_SendUi             = (1 << 4),
#   if defined(COMPRESSION) || defined(B2V42LAPM)
    B2BTx_SendXid            = (1 << 5),
    B2BTx_SendXidV42Command  = (1 << 6),
    B2BTx_SendXidV42Response = (1 << 7),
    B2BTx_SendTest           = (1 << 8),
#   endif /* defined(COMPRESSION) || defined(B2V42LAPM) */
    B2BTx_SendFrmr           = (1 << 9)
} B2TTx_Uframes;
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined(B2V42LAPM)
typedef struct
{
    /* Damit die Datenpakete dynamisch erzeugen k”nnen */
    LI                       ListenInfo;
    /* Nr-Info */
    BYTE                     Handle;
} B2TTx_SRejectIframesQueue;
#endif /* defined(B2V42LAPM) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
typedef struct
{
#   if defined(B2V42LAPM)
    /* Speichert Bitmaske, welche Frames Rejected werden sollen */
    B2TTx_SRejectIframesQueue *SRejectedIframeQueue;
#   endif /* defined(B2V42LAPM) */
    /* Welcher Handle wurde zuletzt an die E1 bergeben ? */
    BYTE                      LastE1FrameHandle;
    /* Wieviel Frames sind ab B2Tx_FirstWaitAckHandle eingequeut ? */
    BYTE                      CountQueuedFrames;
    /* Wieviel Frames sind an E1 bergeben und warten auf Ack ? */
    BYTE                      CountWaitAckFrames;
    /* Welche Datenstruktur wird als n„chstes gefllt ? */
    BYTE                      FirstFreeFrameHandle;
    /* Welche Datenstruktur ist die erste unbest„tigte ? */
    BYTE                      FirstWaitAckHandle;
} B2TTx_ManagementBuffer;
#define B2VrTx_ManagmentBuffer    B2VrTx_Descript.BufferManagement
#define B2VrTx_FirstFreeHandle    B2VrTx_ManagmentBuffer.FirstFreeFrameHandle
#define B2VrTx_FirstWaitAckHandle B2VrTx_ManagmentBuffer.FirstWaitAckHandle
#define B2VrTx_LastE1Handle       B2VrTx_ManagmentBuffer.LastE1FrameHandle
#define B2VrTx_CountQueuedFrames  B2VrTx_ManagmentBuffer.CountQueuedFrames
#define B2VrTx_CountWaitAck       B2VrTx_ManagmentBuffer.CountWaitAckFrames
#if defined(B2V42LAPM)
#define B2VrTx_SRejectedIframeQueue \
        B2VrTx_ManagmentBuffer.SRejectedIframeQueue
#endif /* defined(B2V42LAPM) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
typedef struct
{
    /* Welche S-Frames sind zu senden */
    B2T_Header               SframeToSend;
    /* Welche U-Frames sind zu senden */
    B2TTx_Uframes            UframeToSend;
    /* Welche U-Frames sind zu senden */
    B2T_Header               UframePfCr[B2CTx_CountUframeHandle];
    /* Welches Sframe wurde zuletzt gesendet ? */
    B2T_Header               LastSendingSframe;
#   if defined(COMPRESSION)
    /* Soll Ua mit Xid-gesendet werden ? Nur wenn XID empfangen wurde. */
    BOOL                     SendUaWithXid;
#   endif /* defined(COMPRESSION) */
} B2TTx_SUFrameInfo;
#if defined(COMPRESSION)
#define B2VrTx_SendUaWithXid B2VrTx_Descript.SUframeInfo.SendUaWithXid
#endif /* defined(COMPRESSION) */
#define B2VrTx_UFramesBitMap B2VrTx_Descript.SUframeInfo.UframeToSend
#define B2VrTx_SframeToSend  B2VrTx_Descript.SUframeInfo.SframeToSend
#define B2MTx_UframePfCr(Nr) \
        B2VrTx_Descript.SUframeInfo.UframePfCr[(Nr) - B2CTx_BaseUframeHandle]
#define B2VrTx_LastSendingSframe B2VrTx_Descript.SUframeInfo.LastSendingSframe
typedef struct
{
    /* Letzte vom Remote empfangene Best„tigung */
    BYTE                     LastRemoteNr;
    /* Das n„chste in die Sendequeue einzufgendens Iframe bekommt folgende */
    /* N(S). Diese N(S) ist NICHT die aktuelle N(S), da u.U. mehr Iframes */
    /* als WindowsSize eingequeut werden. */
    BYTE                     NextNsFrameNumber;
    /* Aktuell erwartete Referenznummer in UiFrames fr Tei's */
    USHORT                   Q921ReferenceNumber;
} B2TTx_Numbering;
#define B2VrTx_Q921ReferenceNumber B2VrTx_Descript.Numbers.Q921ReferenceNumber
#define B2VrTx_NsSendNumber        B2VrTx_Descript.Numbers.NextNsFrameNumber
#define B2VrTx_LastRemoteNr_Va     B2VrTx_Descript.Numbers.LastRemoteNr
typedef struct
{
    /* ANWEISUNG an den Tx-IrqHandler als n„chstes ein SupervisorFrame mit */
    /* PBit = 1 zu senden. Mit dem RAUSSCHREIBEN auf die Leitung */
    /* wird diese Variable = FALSE. */
    BOOL                     PollSframeFirst;
} B2TTx_TimerRecover;
#define B2VrTx_PollSframeFirst B2VrTx_Descript.Recovery.PollSframeFirst
typedef struct
{
    /* Verwaltung (Zeiger und Counter) des Sendebuffers */
    B2TTx_ManagementBuffer   BufferManagement;
    /* Verwaltung der Sframes und Uframes */
    B2TTx_SUFrameInfo        SUframeInfo;
    /* Nummer, die fr Sendevorg„nge wichtig sind. N(R), N(S) */
    B2TTx_Numbering          Numbers;
    /* Information ber das TimerRecovering (senden von Supervisor- */
    /* Frames mit Pollbit = 1 */
    B2TTx_TimerRecover       Recovery;
    /* Ist ein Req an die E1 gesendet worden und liegt unbearbeitet in der */
    /* Queue ? */
    BOOL                     ReqToE1Send;
} B2TTx_Descript;
#define B2VrTx_Descript      B2Vr_ReInitPart.Tx.Descript
#define B2VrTx_ReqToE1Send   B2VrTx_Descript.ReqToE1Send
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
typedef struct
{
    /* Hier stehen die U/S-FrameHeader. */
    BYTE                     *UFrames[B2CTx_CountUframeHandle];
    /* Speicher fr die einzelnen pyhsikalischen Frame-Informationen */
    /* (Iframes only) */
    B2TTx_IframeBuffer       *IFrames;
} B2TTx_Buffers;
#define B2VcTx_Buffer        B2Vc_ConfigPart.TxBuffer
#define B2MTx_IFrames(Nr)    B2VcTx_Buffer.IFrames[Nr]
#define B2MTx_UFrames(Nr) \
        B2VcTx_Buffer.UFrames[(Nr) - B2CTx_BaseUframeHandle]
#define B2VcTx_SFrame        B2MTx_UFrames(B2CTx_SframeHandle)
typedef struct
{
    /* Frames, die zum Senden anstehen und noch nicht bearbeitet sind. */
    B2TTx_PendingFrames      *PendingFrames;
    /* Frames, die zum Confirmieren anstehen. Diese sind in die Sendequeue */
    /* sortiert und ggf. gesendet. Jetzt wird auf die Best„tigung gewartet */
    B2TTx_PendingFrames      *PendingConfFrames;
    /* W„hrend einer ResetReq-Phase werden alle schon vorhandenen DataReq */
    /* in diese Liste umgehangen */
    B2TTx_PendingFrames      *PendingResetFrames;
    /* Wenn Malloc erfolgte, wird der Buffer nicht wieder freigegeben */
    /* sondern in diese Liste angehangen */
    B2TTx_PendingFrames      *AllocList;
#   if defined(PPPoEther)
    /* Frames die an PPPoE bergeben worden sind und noch nicht wieder */
    /* in den Besitz der B2 gelangt sind */
    B2TTx_PendingFrames      *PPPoEAccessList;
#   endif /* defined(PPPoEther) */
    /* Beschreibung der Tx-Buffer */
    B2TTx_Descript           Descript;
} B2TTx_Info;
#define B2VrTx_PendingResetFrames B2Vr_ReInitPart.Tx.PendingResetFrames
#define B2VrTx_PendingFrames      B2Vr_ReInitPart.Tx.PendingFrames
#define B2VrTx_PendingConf        B2Vr_ReInitPart.Tx.PendingConfFrames
#define B2VrTx_AllocList          B2Vr_ReInitPart.Tx.AllocList
#if defined(PPPoEther)
#define B2VrTx_PPPoEAccessList    B2Vr_ReInitPart.Tx.PPPoEAccessList
#endif /* defined(PPPoEther) */
/*-------------------------------------------------------------------------*/
extern void B2Tx_DataReq(void);
/*-------------------------------------------------------------------------*/
extern void B2Tx_AcknowledgeFrames(void);
/*-------------------------------------------------------------------------*/
extern void B2Tx_RejectAll(void);
/*-------------------------------------------------------------------------*/
extern BOOL B2Tx_IframeToSend(void);
/*-------------------------------------------------------------------------*/
extern BOOL B2Tx_IsValidNr(void);
/*-------------------------------------------------------------------------*/
extern BYTE B2Tx_GetNextSendingNs_Vs(void);
/*-------------------------------------------------------------------------*/
extern void B2Tx_SendNextIFrame(void);
/*-------------------------------------------------------------------------*/
extern void B2Tx_AppendToSendQueueAndSendWindowSize(void);
/*-------------------------------------------------------------------------*/
extern void B2Tx_CheckResetCondition(void);
/*-------------------------------------------------------------------------*/
extern void B2Tx_StartResetCondition(void);
/*-------------------------------------------------------------------------*/
#if defined(B2V42LAPM)
extern void B2Tx_RejectOne(void);
#endif /* defined(B2V42LAPM) */

#endif /* _B2_TX_H */
