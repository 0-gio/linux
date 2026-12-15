/*---------------------------------------------------------------------------*\

 * $Id: x25_buil.h 1.8 2000/03/10 13:38:20Z HJOrtmann Exp $

 * $Log: x25_buil.h $
 * Revision 1.8  2000/03/10 13:38:20Z  HJOrtmann
 * - MP: X.25 mit Unterst¸tzung Kanalnummern 0..4095 incl. PVC
 * Revision 1.7  1999/03/01 16:36:56Z  HJOrtmann
 * - HJO: guard against multiple inclusion
 * Revision 1.6  1998/01/16 15:25:47  HJOrtmann
 * - MP: neue E2 (Statusmaschinen), neue Ressourcefreigabe (kein READY_IND mehr)
 * Revision 1.5  1997/06/03 14:25:01  HJOrtmann
 * - HJO/MP: X.25 PVCs
 * Revision 1.4  1997/04/24 12:44:39  JSCHIEBERLEIN
 * - JOCHEN/MICHAEL: X.25 fÅr T1 (30-KanÑle)
 * Revision 1.3  1996/12/16 14:44:57  HJORTMANN
 * - HJO/MP: Zugriff auf nicht existierende Variable entfernt
 * Revision 1.2  1996/09/27 10:44:27  HJORTMANN
 * - HJO/MP: Umstellen auf 32bit Queue Operationen
 * Revision 1.1  1996/03/08 16:22:11  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

/* BU steht fÅr Builder */
#ifndef _X25BU_H_
#define _X25BU_H_

#ifdef X25

/*-------------------------------------------------------------------------*\
 * Lokale Includes
\*-------------------------------------------------------------------------*/
#include "x25_base.h"
#include "li.h"
#include "mem_sub.h"
/*-------------------------------------------------------------------------*\
 * Diagnose-Feld-Werte
\*-------------------------------------------------------------------------*/
#define X25CBu_NoMoreInfoDiag              0 /* Nicht vom Scanner liefern */
#define X25CBu_InvalidPsDiag               1
#define X25CBu_InvalidPrDiag               2
#define X25CBu_PaketTypInvalidDiag         16
#define X25CBu_PaketNotAllowedDiag         32
#define X25CBu_UnidentifiablePaketDiag     33
#define X25CBu_PaketTooShortDiag           38
#define X25CBu_PaketTooLongDiag            39
#define X25CBu_FacilityNotAllowedDiag      42
#define X25CBu_FacilityCodeDiag            65
#define X25CBu_FacilityParamNotAllowedDiag 66
#define X25CBu_FacilityToShortDiag         69
#define X25CBu_NoMoreLcnDiag               71
#define X25CBu_InternMsg_UseNcpi           0xff
/*-------------------------------------------------------------------------*\
 * Wie mîchte Capi das D, Q, M, L-Bit dargestellt haben?
\*-------------------------------------------------------------------------*/
#define X25BBu_CapiFlagForDBit 0x04
#define X25BBu_CapiFlagForQBit 0x01
#define X25BBu_CapiFlagForMBit 0x02
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
typedef int32                X25TBu_ChannelNumber;
typedef BYTE                 X25TBu_Lgcn;
/*-------------------------------------------------------------------------*\
 * Jedem Buffer von und nach B2 steht der folgende Kopf voran.
 * Der Interrupthandler lie·t/schreibt die HeaderDaten der X25 hinter diesem
 * Header. ListenInfo ist ein Reserviertes Feld fÅr die Speicherverwaltung.
\*-------------------------------------------------------------------------*/
typedef enum
{
    X25CBu_B2ConfirmationReceived,
    X25CBu_B2ConfirmationNotReceived,
    X25CBu_AckByDMachine_WaitForB2Confirmation,
    X25CBu_FindInRMachine
} X25TBu_ConfState;
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
typedef struct
{
    /* Damit die Datenpakete dynamisch erzeugen kînnen */
    LI                       ListenInfo;
    /* Pakettype (Rm,Pm,Dm) und Seqno */
    BYTE                     MessageInfo;
    /* Welchen Status hat das Frame in der P/D-Machine ? */
    X25TBu_ConfState         PmDmConfState;
    /* Info, welches Paket sich hier versteckt */
    X25T_PaketTyp            MessageTyp;
    /* LÑnge der Message */
    USHORT                   MessageLength;
    /* Handle um auf die Frame-Daten der Schicht Åber CAPI zugreifen zu */
    /* kînnen */
    BDATA                    BDataHandle;
    /* Ncci wird bei NL_READY_REQ benîtigt um die Pm/Dm zu selektieren */
    NCCI                     Ncci;
} X25TBu_FrameHeader;
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#define X25CBu_VirtuellAndMaxSize (4*1024)
typedef struct
{
    /* Alle Informationen fÅr dieses Paket (immer an erster Stelle) */
    X25TBu_FrameHeader       Header;
    /* hier steht dann ein Bytestrom dynamischer Grî·e */
    BYTE                     Message[X25CBu_VirtuellAndMaxSize];
} X25TBu_Buffer;
/*-------------------------------------------------------------------------*\
 * Zugriff auf die aktuellen X25TBu_Buffer-Struktur
\*-------------------------------------------------------------------------*/
#define X25VBu_PmDmConfState X25Bu_Buffer->Header.PmDmConfState
#define X25VBu_MsgTyp        X25Bu_Buffer->Header.MessageTyp
#define X25VBu_MsgInfo       X25Bu_Buffer->Header.MessageInfo
#define X25VBu_MsgLength     X25Bu_Buffer->Header.MessageLength
#define X25VBu_BDataHandle   X25Bu_Buffer->Header.BDataHandle
#define X25VBu_Ncci          X25Bu_Buffer->Header.Ncci
#define X25VBu_Msg           X25Bu_Buffer->Message
/*-------------------------------------------------------------------------*\
 * Das Infofeld fÅr X25VBu_MsgTyp
 * Bemerkung:
 *   X25BBu_Gesendet, X25BBu_CapiResponsed sind in Bitoperationen zu
 *   verwenden.
 *   X25BBu_DMachine, X25BBu_RMachine, X25BBu_PMachine, X25BBu_DmStatic sind
 *   konstante Zahlen und somit nicht Bitfelder (PM ist also nicht gleich
 *   RM | DM).
 *   X25BBu_PsNumber beschreibt die Bitpositionen, in der eine P(S)
 *   gespeichert werden kann und ist mit X25MBu_GetPs()/X25MBu_SetPs()
 *   zu modifizieren.
 *   X25BBu_Frei ist unbenutzt
\*-------------------------------------------------------------------------*/
#define X25BBu_Frei          0x80
#define X25BBu_Gesendet      0x40
#define X25BBu_CapiResponsed 0x40
#define X25BBu_DMachine      0x10
#define X25BBu_PMachine      0x30
#define X25BBu_RMachine      0x20
#define X25BBu_DmStatic      0x08
#define X25BBu_PsNumber      0x07
#define X25BBu_MachineInfo   0x30
#define X25MBu_GetMachine()  ((BYTE) (X25VBu_MsgInfo & X25BBu_MachineInfo))
#define X25MBu_GetPs()       ((BYTE) (X25VBu_MsgInfo & X25BBu_PsNumber))
#define X25MBu_SetPs(PsSeqNo) \
        X25VBu_MsgInfo = (BYTE) \
                         ((X25VBu_MsgInfo & (~X25BBu_PsNumber)) | (PsSeqNo))
/*-------------------------------------------------------------------------*\
 * Prototyping
\*-------------------------------------------------------------------------*/
extern X25TBu_Buffer         *X25Bu_Buffer;
/*-------------------------------------------------------------------------*/
#define X25MBu_ListeRemoveFirst(Anker) \
        (X25TBu_Buffer *) Liste_RemoveFirst(Anker)
/*-------------------------------------------------------------------------*/
#define X25MBu_ListeRemove(Anker, Obj) \
        (X25TBu_Buffer *) Liste_Remove(Anker, Obj)
/*-------------------------------------------------------------------------*/
#define X25MBu_ListeSelectNext(Anker) \
        (X25TBu_Buffer *) Liste_SelectNext(Anker)
/*-------------------------------------------------------------------------*/
extern X25TBu_Buffer *X25Bu_Diagnostic
       (BYTE                 Diag);
/*-------------------------------------------------------------------------*/
extern X25TBu_Buffer *X25Bu_AllCall(void);
/*-------------------------------------------------------------------------*/
extern X25TBu_Buffer *X25Bu_ClearRequest(void);
/*-------------------------------------------------------------------------*/
extern X25TBu_Buffer *X25Bu_DataPaket(void);
/*-------------------------------------------------------------------------*\
 * Basisfunktionen fÅr die folgenden Macros
\*-------------------------------------------------------------------------*/
extern void X25Bu_Header
       ( BYTE                 *Buffer,
         X25TBu_ChannelNumber ChannelNumber
       );
/*-------------------------------------------------------------------------*/
extern void X25Bu_HeaderPaket
       ( BYTE                 *Buffer,
         BYTE                 PaketTyp,
         X25TBu_ChannelNumber ChannelNumber
       );
/*-------------------------------------------------------------------------*/
extern X25TBu_Buffer *X25Bu_Confirmation(void);
/*-------------------------------------------------------------------------*/
extern X25TBu_Buffer *X25Bu_RestartRequest(void);
/*-------------------------------------------------------------------------*/
extern X25TBu_Buffer *X25Bu_ResetRequest(void);
/*-------------------------------------------------------------------------*/
extern USHORT X25Bu_ConvertScannedToCapiFlags(void);
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#define X25MBu_ResetConfirmation() \
        X25Bu_Buffer = (X25TBu_Buffer *) &X25VDm_ResetConf; \
        X25VBu_MsgInfo = X25BBu_DmStatic | X25BBu_DMachine; \
        X25VBu_MsgLength = X25CSc_MinPaketSize; \
        X25Bu_HeaderPaket \
        (X25VDm_ResetConf.Data, X25C_ResetConf, X25VPm_ChannelNumber)
/*-------------------------------------------------------------------------*/
#define X25MBu_InitRrRnrRej()                             \
        X25Bu_Buffer = (X25TBu_Buffer *) &X25VDm_RrRnrRej; \
        X25VBu_MsgInfo = X25BBu_DmStatic | X25BBu_DMachine; \
        X25VBu_MsgLength = X25CSc_MinPaketSize; \
        X25Bu_Header(X25VDm_RrRnrRej.Data, X25VPm_ChannelNumber)
/*-------------------------------------------------------------------------*/
#define X25MBu_Pr_ToRrRnrRej()                            \
        X25VBu_Msg[2] = (BYTE) ((X25VDm_PrSeqNo << 5) | X25VBu_MsgTyp)
/*-------------------------------------------------------------------------*/
#define X25MBu_UpdateDataPr() \
        X25VBu_Msg[2] = (BYTE) \
                        ((X25VBu_Msg[2] & 0x1f) | (X25VDm_PrSeqNo << 5))
/*-------------------------------------------------------------------------*/
#define X25MBu_CallRequest() \
        X25Bu_AllCall()
/*-------------------------------------------------------------------------*/
#define X25MBu_CallAccept() \
        X25Bu_AllCall()
/*-------------------------------------------------------------------------*/
#define X25MBu_RestartConfirmation() \
        X25Bu_Confirmation()
/*-------------------------------------------------------------------------*/
#define X25MBu_ClearConfirmation() \
        X25Bu_Confirmation()
/*-------------------------------------------------------------------------*/
#define X25MBu_Malloc(Count) \
        MEM_SubAlloc(NULL, (Count) + sizeof(X25TBu_FrameHeader))

#endif /* X25 */

#endif /* _X25BU_H_ */
