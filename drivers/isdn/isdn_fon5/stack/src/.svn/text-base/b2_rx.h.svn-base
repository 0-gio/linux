/*---------------------------------------------------------------------------*\

 * $Id: b2_rx.h 1.11 2001/07/18 09:40:50Z mplein Exp $

 * $Log: b2_rx.h $
 * Revision 1.11  2001/07/18 09:40:50Z  mplein
 * -MP: V42LapM ist neu
 * Revision 1.10  2001/05/14 12:01:29Z  mplein
 * -MP: Kosmetik
 * Revision 1.9  2000/12/21 09:45:28Z  HJOrtmann
 * - MP: da gab's doch noch 'nen X.75 Fehler(LAPB/LAPD):
 *      RNR mit anschlieﬂendem schnellen RR lˆschte IFrameTimer
 * Revision 1.8  1998/01/16 15:23:50Z  HJOrtmann
 * - MP: neue E2 (Statusmaschinen), neue Ressourcefreigabe (kein READY_IND mehr)
 * Revision 1.7  1997/12/09 13:33:48  HJOrtmann
 * - MP: Es soll auf ein vielfaches von 8 aufgerunde werden...
 * Revision 1.6  1997/10/29 13:00:08  hjortmann
 * - HJO/MP: öberflÅssige Variable entfernt
 * Revision 1.5  1996/10/07 12:16:32  HJORTMANN
 * - HJO/MP: B1/2 32bit Handles==Adressen, kein MEM_SubOffset...
 * Revision 1.4  1996/09/09 10:48:31  HJORTMANN
 * - HJO: ICC Warnungen vermindert
 * Revision 1.3  1996/07/24 18:36:55  DFRIEDEL
 * - Diego/MP: Integration MULTI_D2, D2/D3ChanEnqueue, Timer, Konfiguration
 * Revision 1.2  1996/06/17 17:39:08  HJORTMANN
 * - HJO/MP: D2 Abnahme gemÑ· CTS2
 *           V.42 bis Vorarbeiten
 * Revision 1.1  1996/03/08 16:21:23  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

#ifndef _B2_RX_H
#define _B2_RX_H

/*--- #include <memory.h> ---*/
#include "b2.h"
#include "b2_const.h"
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
        /* Anzahl Frames fÅr das Management (Rr, Rej, Sabm, Test, ...) */
#define B2CRx_Managment      (2 << 3)
        /* Anzahl Frames fÅr den Framehandler (== vielfaches von 8) */
#define B2CRx_X75MaxIframes  ((B2CCo_X75NumberOfHandles + 7) & 0xf8)
        /* Summe der Managmentframes und Iframes die gespeichert werden */
        /* kînnen */
#define B2CRx_X75MaxFrames   (B2CRx_X75MaxIframes + B2CRx_Managment)
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#define B2CRx_NoHandle         B2CTx_NoHandle
#define B2CRx_NoRejSend        (0xF0 + 1)
#if defined(B2V42LAPM)
#define B2CRx_GapFound         (0xF0 + 2)
#define B2CRx_EmptyListe       (0xF0 + 3)
#endif /* defined(B2V42LAPM) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
typedef enum
{
#   if defined(B2V42LAPM)
    /* Frame verbleibt vorlÑufig im Zugriff der Ebene 2 (z.B. V42) */
    B2CRx_AccessB2,
#   endif /* defined(B2V42LAPM) */
    /* An Ebene 3 Åbergeben, aber noch nicht bestÑtigt */
    B2CRx_WaitForConf,
    /* o IRQ-Handler kann auf Frame zugreifen. */
    /* o wird demnÑchst mit (INVAL_)DATA_IND in der Ebene 2 eintreffen. */
    /* o In Ebene 2 eingetroffen, zur Zeit Weiterverarbeitung. */
    B2CRx_AccessIrq,
    /* Von Ebene 3 bestÑtigt, aber z.Z. nicht in N(R) berÅcksichtigt. */
    /* z.B. vorherige Frames nicht von Ebene 3 bestÑtigt. */
    B2CRx_Confirmened
} TFrameState;
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
typedef struct
{
    /* Ist das Frame Valid, Invalid oder WaitForB3Response */
    TFrameState              FrameState;
    /* Wurde das Frame komplett empfangen ? */
    BOOL                     IsStored;
    /* Handle von Capi */
    BDATA                    CapiHandle;
    /* Handle von B3 */
    B3DATA                   B3Handle;
#   if defined(COMPRESSION)
    B3DATA                   V42BisHandle;
#   endif /* defined(COMPRESSION) */
    /* In dieses Feld wird die N(S) des Frames gespeichert. */
    BYTE                     SeqSendNumberNs;
    /* Gespeicherte LÑnge des B2-Kopfes */
    USHORT                   StoredLength;
    /* TatsÑchliche empfangene LÑnge */
    USHORT                   TotalLength;
    /* Hier wird Kopf abgelegt.  */
    BYTE                     *Frame;
    #if defined(V120)
    /* V120-Flags mÅssen gespeichert werden. Ebene 3 fragt spÑter nach. */
    USHORT                   V120Flags;
    #endif /* defined(V120) */
} B2TRx_X75Buffer;
#define B2MRx_SelectCurrBuffer(Nr)       B2Rx_CurrentBuffer \
                                         = &B2Vc_ConfigPart.RxBuffer[Nr]
#define B2VcRx_CurrBufferHeaderAreStored B2Rx_CurrentBuffer->IsStored
#define B2VcRx_CurrBufferStoredLength    B2Rx_CurrentBuffer->StoredLength
#define B2VcRx_CurrBufferTotalLength     B2Rx_CurrentBuffer->TotalLength
#define B2VcRx_CurrBufferB3Handle        B2Rx_CurrentBuffer->B3Handle
#if defined(V120)
#define B2VcRx_V120Flags                 B2Rx_CurrentBuffer->V120Flags
#endif /* defined(V120) */
#if defined(COMPRESSION)
#define B2VcRx_CurrBufferV42BisHandle    B2Rx_CurrentBuffer->V42BisHandle
#endif /* defined(COMPRESSION) */
#define B2VcRx_CurrBufferCapiHandle      B2Rx_CurrentBuffer->CapiHandle
#define B2VcRx_CurrBufferFrame           B2Rx_CurrentBuffer->Frame
#define B2VcRx_CurrBufferFrameState      B2Rx_CurrentBuffer->FrameState
#define B2VcRx_CurrBufferNsNumber        B2Rx_CurrentBuffer->SeqSendNumberNs
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
typedef BYTE                 B2TRx_FreeList[(B2CRx_X75MaxFrames >> 3) + 1];
#define B2MRx_FreeList(Nr)   B2Vc_ConfigPart.RxFreeList[Nr]
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
typedef enum
{
    B2CRx_RnrReceived,
    B2CRx_RrReceived
} B2TRx_RemoteState;
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
typedef enum
{
    /* RR mit von B3 bestÑtigten N(R) senden */
    B2CRx_IncSendNr,
    /* REJ outstanding, nur noch RNR senden bis alle Frames von B3 */
    /* bestÑtigt. Dann REJ senden. */
    B2CRx_RejAfterLastB3Ack,
    /* RNR senden bis B3 letztes Frame bestÑtigt hat. Dann Sframe mit */
    /* FBit=1 senden */
    B2CRx_SendFinalAfterLastB3Ack
} B2TRx_ToDoAfterB3Ack;
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
typedef struct
{
    /* Welches N(R) wird als nÑchstes gesendet. Darin sind die von B3 */
    /* noch nicht bestÑtigten Iframes NICHT enthalten. */
    BYTE                     SendNrAckByB3;
    /* N(R) zur nÑchsten erwarteteten Iframe-N(S), damit Iframe sofort an */
    /* B3 Åbergeben werden kann */
    BYTE                     NrNextValidIframe_Vr;
    /* Welche N(R) GapNummer wurde zuletzt angefordert und ist noch nicht */
    /* empfangen worden (REJ) */
    BYTE                     LastRejectedNr;
#   if defined(B2V42LAPM)
    /* Schneller Zugriff, ob Ns schon empfangen und in Buffer. */
    BOOL                     NsReceived[B2CCo_X75Modulo128];
#   endif /* defined(B2V42LAPM) */
} B2TRx_NxInfo;
#define B2VrRx_SendNrAckByB3  B2VrRx_Descript.NxInfo.SendNrAckByB3
#define B2VrRx_NrNextValidIframe_Vr \
        B2VrRx_Descript.NxInfo.NrNextValidIframe_Vr
#define B2VrRx_LastRejectedNr B2VrRx_Descript.NxInfo.LastRejectedNr
#if defined(B2V42LAPM)
#define B2VrRx_NsReceived     B2VrRx_Descript.NxInfo.NsReceived
#endif /* defined(B2V42LAPM) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
typedef struct
{
    /* N(S) und N(R) Informationen */
    B2TRx_NxInfo             NxInfo;
    /* In welchem State ist der Remote ? */
    B2TRx_RemoteState        RemoteState;
    /* Ist ein Rej nach dem letzten READY_REQ zu senden ? */
    B2TRx_ToDoAfterB3Ack     ToDoAfterB3Ack;
} B2TRx_Info;
#define B2VrRx_Descript       B2Vr_ReInitPart.Rx
#define B2VrRx_RemoteState    B2VrRx_Descript.RemoteState
#define B2VrRx_ToDoAfterB3Ack B2VrRx_Descript.ToDoAfterB3Ack
/*-------------------------------------------------------------------------*\
 * Einige Macros zur Behandlung von Outstanding-Rejected Frames
\*-------------------------------------------------------------------------*/
#define B2MRx_NoRejectOutstanding() B2VrRx_LastRejectedNr = B2CRx_NoRejSend
#define B2MRx_IsRejOutstanding() \
        (B2VrRx_LastRejectedNr != B2CRx_NoRejSend)
#define B2MRx_IsNoRejOutstanding() \
        (B2VrRx_LastRejectedNr == B2CRx_NoRejSend)
/*-------------------------------------------------------------------------*\
 * Macros
\*-------------------------------------------------------------------------*/
#define B2MRx_SetAllFramesFree() \
        memset(&B2MRx_FreeList(0), 0xff, sizeof(B2TRx_FreeList))
#define B2MRx_HandleForLayer1(Handle)     ((B2DATA) ((Handle) + 1))
#define B2MRx_Layer1HandleKonvert(Handle) Handle = (Handle - 1)
/*-------------------------------------------------------------------------*\
 * Prototyping
\*-------------------------------------------------------------------------*/
extern void B2Rx_InvalDataInd(void);
/*-------------------------------------------------------------------------*/
extern void B2Rx_DataInd(void);
/*-------------------------------------------------------------------------*/
extern void B2Rx_ReadyReq(void);
/*-------------------------------------------------------------------------*/
extern void B2Rx_FreeBufferToIrqAccess
       (B2DATA               Handle);
/*-------------------------------------------------------------------------*/
extern void B2Rx_UframeHandler(void);
/*-------------------------------------------------------------------------*/
extern void B2Rx_SframeHandler(void);
/*-------------------------------------------------------------------------*/
extern BOOL D2Rx_IrqHandlerCurrentMachine(void);
/*-------------------------------------------------------------------------*/
extern B2DATA B2Rx_IrqGetFreeHandle(void);
/*-------------------------------------------------------------------------*/
extern BOOL B2Rx_IsUsedHandle(B2DATA);

#endif /* _B2_RX_H */
