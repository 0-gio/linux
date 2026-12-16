/*---------------------------------------------------------------------------*\

 * $Id: x25_dmac.h 1.4 1999/03/01 16:36:56Z HJOrtmann Exp $

 * $Log: x25_dmac.h $
 * Revision 1.4  1999/03/01 16:36:56Z  HJOrtmann
 * - HJO: guard against multiple inclusion
 * Revision 1.3  1998/01/16 15:25:55  HJOrtmann
 * - MP: neue E2 (Statusmaschinen), neue Ressourcefreigabe (kein READY_IND mehr)
 * Revision 1.2  1997/04/24 12:45:28  JSCHIEBERLEIN
 * - JOCHEN/MICHAEL: X.25 fÅr T1 (30-KanÑle)
 * Revision 1.1  1996/03/08 16:22:12  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

/* DM steht fÅr D-Machine */

#ifndef _X25DM_H
#define _X25DM_H

#ifdef X25

/*-------------------------------------------------------------------------*\
 * Lokale Includes
\*-------------------------------------------------------------------------*/
#include "x25_scan.h"
#include "x25_buil.h"
#include "listen.h"
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#define X25CDm_MaxSeqNo       7
#define X25CDm_MaxWindowSize  (X25CDm_MaxSeqNo + 1)
#define X25MDm_InRange(Low, Value, High) \
        (((Low) <= (Value)) && ((Value) <= (High)))
/*-------------------------------------------------------------------------*\
 * Das folgende Macro ist mit folgender kleinen öberlegung verbunden:
 * Capi kann an die X25 mehr als WindowSize Pakete zum senden Åbergeben.
 * Es dÅrfen dann zwar nur WindowSize Pakete Åber die Leitung gehen, aber
 * die Pakete dÅrfen (unter Beachtung der eigenen Ressourcen) angenommen
 * werden. Die X25 trÑgt SOFORT die P(S) in das Iframe ein, welche zum
 * Zeitpunkt des Sendens gÅltig sein wird. Das bedeutet, da· auch die
 * Iframes Ihr P(S) bekommen, welche noch nicht gesendet werden dÅrfen.
 * Wenn die X25 dann aber ein P(R) bekommt, mu· Sie die ersten WindowSize-
 * Pakete bestÑtigen. Dazu berechnet Sie zuerst den BestÑtigungsranges in
 * die P(R) liegt. Aber dazu braucht Sie das 1. P(S). Um nun nicht das
 * erste Frame selektieren zu mÅssen, berechnet Sie das 1.P(S) aus der
 * aktuellen P(S) des X-ten Iframes durch Subtraktion der Anzahl IFrames.
 * Das aber Modulo WindowSize. Da liegt das Problem. Sind mehr als
 * WindowSize Iframes an X25 Åbergeben, wird das Subtraktionsergebnis
 * negativ. Deshalb wird auf die evtl. negative SeqNo ein soviel Vielfaches
 * von WindowSize addiert, das die enstandene SeqNo nicht negativ ist.
 * FÅr alle a aus integer und b, X aus unsigned integer gilt:
 *     ((a + (X * b)) modulo b)    =    |a| modulo b
 *     wenn (a + (X * b)) >= 0
 * Dieser Satz wird so angewand, das (a + (X * b)) ungefÑhr den 128 (=halbes
 * Byte) grî· ist. So kann die korrekte Seqno nach links und rechts mit
 * einem Vor-RÅcklauf von ca. 120 Iframes garantiert werden.
\*-------------------------------------------------------------------------*/
#define X25CDm_WindowSizeFaktor 4
#define X25MDm_SeqNo(SeqNo) \
        (BYTE) \
        ( ((X25CDm_MaxWindowSize << X25CDm_WindowSizeFaktor) + (SeqNo)) \
          % X25CDm_MaxWindowSize \
        )
#define X25MDm_IncSeqNo(SeqNo, Count) \
        SeqNo = X25MDm_SeqNo((SeqNo) + (Count))
#define X25MDm_DecSeqNo(SeqNo, Count) \
        SeqNo = X25MDm_SeqNo((SeqNo) - (Count))
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
typedef enum
{
    X25CDm_Error,
    X25CDm_Yes,
    X25CDm_No,
    X25CDm_Done
} X25TDm_Answer;
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
typedef struct
{
    /* Alle Informationen fÅr dieses Paket (immer an erster Stelle) */
    X25TBu_FrameHeader       Header;
    /* hier steht dann ein Bytestrom fÅr Rnr, Rr, Rej */
    BYTE                     Data[X25CSc_MinPaketSize];
} X25TDm_StaticFrame;
/*-------------------------------------------------------------------------*\
 * Sequenznummern
\*-------------------------------------------------------------------------*/
typedef struct
{
    /* P(R) = SeqeunzNummer das nÑchsten erwarteten Paketes */
    BYTE                     Receive;
    /* P(S) = SeqeunzNummer das nÑchsten SendePaketes */
    BYTE                     Send;
} X25TDm_SeqNrNs;
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
typedef struct
{
    /* BusyFlags fÅr Tx und Rx, soll Rej, Rr, Rnr gesendet werden */
    BYTE                     Info;
    /* Status der DMachine */
    BYTE                     Status;
    /* Anzahl empfangener an Capi gelieferter Iframes */
    BYTE                     CountRxIframes;
    /* Anzahl zum Senden gespeicherte Iframes */
    BYTE                     CountTxIframes;
    /* P(R), P(S) = SeqeunzNummer die fÅr die DMachine jetzt Aktuell */
    X25TDm_SeqNrNs           SeqNos;
    /* Pakete die der Builder im Auftrag der DMachine erzeugt hat & die */
    /* noch nicht bestÑtigt sind */
    /* Hier werden die statischen Telegramm RR, RNR, REJ gespeichert */
    X25TDm_StaticFrame       AnswerTelex;
    /* Statischer Buffer fÅr ein Reset-Telex. Darf beim Init nicht */
    /* verÑndert werden. Notwendig, da nach dem Zerstîren der DMachine die */
    /* B2 noch auf die Daten von B3 zugreifen will. WÅrde das ResetConf */
    /* auch aus der freigegeben werden, hat B2 ungÅligten DatenHandle */
    X25TDm_StaticFrame       ResetConf;
    /* Frames die an die B2 Åbergeben worden sind, aber noch nicht */
    /* von Remote bestÑtigt wurden bzw. von B2 bestÑtigt. In dieser Liste */
    /* stehen nur X25C_Data und X25_RESET_REQ Frames */
    X25TBu_Buffer            *DL_FrameList;
    /* Liste aller Frames die vom Peer bestÑtigt, aber noch nicht von Ebene */
    /* 2 konfirmiert wurden (Gerade auf T1-Board kommt Conf nach P(R)). */
    X25TBu_Buffer            *WaitForConfList;
    /* Pakete die empfangenen wurden aber noch nicht von Capi bestÑtigt */
    /* wurden  */
    X25TBu_Buffer            *NL_FrameList;
    /* Zeiger auf das letzte der B2 Åbergeben X25C_Data-Frame */
    X25TBu_Buffer            *LastDataFrame;
} X25TDm_Machine;
/*-------------------------------------------------------------------------*\
 * Busy-ZustÑnde
\*-------------------------------------------------------------------------*/
#define X25CDm_CountStates        3
#define X25CDm_StateDestroy       0
#define X25CDm_StateDataTransfer  1
#define X25CDm_StateWaitResetConf 2
/*-------------------------------------------------------------------------*/
#define X25BDm_TxBusy        0x10
#define X25BDm_RxBusy        0x20
#define X25BDm_SendReject    0x40
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#define X25VDm_Current        X25Pm_Current->DMachine
#define X25VDm_LastDataFrame  X25VDm_Current.LastDataFrame
#define X25VDm_State          X25VDm_Current.Status
#define X25VDm_RxCount        X25VDm_Current.CountRxIframes
#define X25VDm_TxCount        X25VDm_Current.CountTxIframes
#define X25VDm_PrSeqNo        X25VDm_Current.SeqNos.Receive
#define X25VDm_PsSeqNo        X25VDm_Current.SeqNos.Send
#define X25VDm_RejOrRxrBusy   X25VDm_Current.Info
#define X25VDm_TxWaitConfList X25VDm_Current.WaitForConfList
#define X25VDm_TxList         X25VDm_Current.DL_FrameList
#define X25VDm_RxList         X25VDm_Current.NL_FrameList
#define X25VDm_RrRnrRej       X25VDm_Current.AnswerTelex
#define X25VDm_ResetConf      X25VDm_Current.ResetConf
/*-------------------------------------------------------------------------*\
 * Prototypen
\*-------------------------------------------------------------------------*/
extern void X25Dm_InitMachine(void);
/*-------------------------------------------------------------------------*/
extern void X25Dm_DestroyMachine(void);
/*-------------------------------------------------------------------------*/
extern void X25Dm_NlInvalToCapiIfData(void);
/*-------------------------------------------------------------------------*/
extern void X25Dm_State1FlowControlNlReadyReq(void);
/*-------------------------------------------------------------------------*/
extern void X25Dm_State1FlowControlNlDataReq(void);
/*-------------------------------------------------------------------------*/
extern void X25Dm_State1FlowControlDlDataInd(void);
/*-------------------------------------------------------------------------*/
extern void X25Dm_DlDataConf(void);
/*-------------------------------------------------------------------------*/
extern X25TBu_Buffer *X25Dm_FindIframeFromListByHandle(void);
/*-------------------------------------------------------------------------*/
extern void X25Dm_ResetReceived(void);
/*-------------------------------------------------------------------------*/
extern void X25Dm_RemoveBuffer(void);
/*-------------------------------------------------------------------------*/
extern void X25Dm_ResetMachineByError
       (BYTE                 Diagnose);
/*-------------------------------------------------------------------------*/
extern void X25Dm_NlDataReq(void);
/*-------------------------------------------------------------------------*/
extern void X25Dm_DlDataInd(void);
/*-------------------------------------------------------------------------*/
extern void X25Dm_NlReadyReq(void);
/*-------------------------------------------------------------------------*/
extern void X25Dm_NlResetReq(void);

#endif /* X25 */

#endif /* _X25DM_H */
