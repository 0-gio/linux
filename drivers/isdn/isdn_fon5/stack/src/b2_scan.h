/*---------------------------------------------------------------------------*\

 * $Id: b2_scan.h 1.8 2001/07/18 09:40:51Z mplein Exp $

 * $Log: b2_scan.h $
 * Revision 1.8  2001/07/18 09:40:51Z  mplein
 * -MP: V42LapM ist neu
 * Revision 1.7  2001/01/23 10:18:06Z  HJOrtmann
 * - MP: textueller Rundumschlag
 * Revision 1.6  1998/01/16 15:24:33Z  HJOrtmann
 * - MP: neue E2 (Statusmaschinen), neue Ressourcefreigabe (kein READY_IND mehr)
 * Revision 1.5  1997/12/19 11:41:11  HJOrtmann
 * - HJO: Compiler warnings reduziert
 * Revision 1.4  1996/07/24 18:37:04  DFRIEDEL
 * - Diego/MP: Integration MULTI_D2, D2/D3ChanEnqueue, Timer, Konfiguration
 * Revision 1.3  1996/07/18 16:39:53  HJORTMANN
 * - MP: V.120 asynchron und bit transparent mode
 *       dabei erste 32-bit Queue eingefÅhrt
 * Revision 1.2  1996/06/17 17:39:10  HJORTMANN
 * - HJO/MP: D2 Abnahme gemÑ· CTS2
 *           V.42 bis Vorarbeiten
 * Revision 1.1  1996/03/08 16:21:26  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

#ifndef _B2_SCAN_H
#define _B2_SCAN_H

/*-------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------*/
#include "b2.h"
#include "b2_base.h"
#include "b2_const.h"
#include "b2_scanb.h"
#include "b2_scand.h"
/*-------------------------------------------------------------------------*\
 * X75-Virtuelle BitMasken nach Rlp-Kodiert
\*-------------------------------------------------------------------------*/
#define B2BSc_SCommand       (0x0003 << 1)
#define B2BSc_UCommand       (0x001f << 10)
#define B2BSc_CrBit          0x0001
#define B2BSc_PfBit          0x0200
/*-------------------------------------------------------------------------*\
 * X75-Virtuelle BitValues nach Rlp-Kodiert
\*-------------------------------------------------------------------------*/
#define B2BSc_RBit           0x0000
#define B2BSc_CBit           B2BSc_CrBit
#define B2BSc_FBitSet        B2BSc_PfBit
#define B2BSc_FBitZero       0x0000
#define B2BSc_PBitSet        B2BSc_PfBit
#define B2BSc_PBitZero       0x0000
#define B2BSc_Uframe         0x01f8
#define B2BSc_Sframe         0x01f0
#define B2BSc_Iframe         0x0000
/*-------------------------------------------------------------------------*\
 * X75-Virtuelle Kommandos nach Rlp-Kodiert
\*-------------------------------------------------------------------------*/
#define B2BSc_Rr             (0x0000 << 1)
#define B2BSc_Rej            (0x0002 << 1)
#define B2BSc_Rnr            (0x0001 << 1)
#if defined(B2V42LAPM)
#define B2BSc_SRej           (0x0003 << 1)
#define B2BSc_Test           ((0x001c << 10) | B2BSc_Uframe)
#endif /* defined(B2V42LAPM) */
#define B2BSc_Sabm           ((0x0007 << 10) | B2BSc_Uframe)
#define B2BSc_Ua             ((0x000c << 10) | B2BSc_Uframe)
#define B2BSc_Disc           ((0x0008 << 10) | B2BSc_Uframe)
#define B2BSc_Dm             ((0x0003 << 10) | B2BSc_Uframe)
#define B2BSc_Frmr           ((0x0001 << 10) | B2BSc_Uframe)   /* X75 */
#define B2BSc_Ui             ((0x0000 << 10) | B2BSc_Uframe)   /* LapD */
#define B2BSc_Xid            ((0x0017 << 10) | B2BSc_Uframe)
#define B2BSc_Undef          0x8000
/*-------------------------------------------------------------------------*\
 * Welche Bits geben Auskunft Åber das Kommando
\*-------------------------------------------------------------------------*/
#define B2BSc_CommandPart    ( B2BSc_Iframe | B2BSc_Sframe | B2BSc_Uframe \
                               | B2BSc_UCommand | B2BSc_SCommand          \
                               | B2BSc_Undef \
                             )
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined(V120)
typedef struct
{
    B2T_Lli                  Lli;
    BOOL                     ExtensionBit;
    BOOL                     CsByteFollow;
    BOOL                     BreakBit;
    BYTE                     C12Bits;
    BOOL                     FrameBeginBit;
    BOOL                     FrameEndBit;
    BOOL                     DataReadyBit;
    BOOL                     ReadyToSendBit;
    BOOL                     ReadyToReceiveBit;
} B2TSc_V120Info;
#endif /* defined(V120) */
typedef struct
{
#   if defined(B2V42LAPM)
    /* Empfangener Dlci */
    B2T_Dlci                 Dlci;
#   endif /* defined(B2V42LAPM) */
    /* Empfangene Sapi */
    B2T_Sapi                 Sapi;
    /* Empfangene Tei */
    B2T_Tei                  Tei;
#   if defined(V120)
    B2TSc_V120Info           V120Info;
#   endif /* defined(V120) */
    /* Ist das Pf-Bit=1 und Cr-Bit = 0 */
    BOOL                     IsFBitSet;
    /* Ist das Pf-Bit=1 und Cr-Bit = 1 */
    BOOL                     IsPBitSet;
    /* Wert des CommandBit/Responsebit */
    B2T_Header               CrBit;
    /* Ist das P-Bit/F-Bit = 1 ?  */
    BOOL                     IsPFBitSet;
    /* Ist das Frame ein Kommando ? */
    BOOL                     IsCommand;
    /* Wert des PollBit/FinalBit */
    B2T_Header               PfBit;
    /* EnthÑlt die Grobklassifikation des Frames (U-Frame, S-Frame */
    /* Bei I (sonst) steht hier die N(S) */
    BYTE                     SendNumber;
    /* EnthÑlt die N(R) bei IFrames und SFrames */
    BYTE                     ReceiveNumber;
    /* EnthÑlt das Kommando Sabm, Ua, Disc, Dm, Null, Ui, Xid, Test wenn */
    /* Uframe. EnthÑlt das Kommando Rr, Rnr, Rej, SRej wenn Piggyback. */
    /* ---> Dieses Komponente ist geshared. */
    USHORT                   FrameCommand;
    /* Ist es ein U-Frame, S-Frame oder I-Frame */
    B2T_Header               FrameTyp;
    /* FÅr die Tei-Aushandlung */
    B2T_UiTeiInfo            TeiInfo;
} B2TSc_Info;
#define B2VSc_NsNumber              B2Sc_Info.SendNumber
#define B2VSc_NrNumber              B2Sc_Info.ReceiveNumber
#define B2VSc_FrameCommand          B2Sc_Info.FrameCommand
#define B2VSc_FrameTyp              B2Sc_Info.FrameTyp
#define B2VSc_Sapi                  B2Sc_Info.Sapi
#define B2VSc_Tei                   B2Sc_Info.Tei
#define B2VSc_IsFBitSet             B2Sc_Info.IsFBitSet
#define B2VSc_IsPBitSet             B2Sc_Info.IsPBitSet
#define B2VSc_CrBit                 B2Sc_Info.CrBit
#define B2VSc_PfBit                 B2Sc_Info.PfBit
#define B2VSc_IsPFBitSet            B2Sc_Info.IsPFBitSet
#define B2VSc_IsCommand             B2Sc_Info.IsCommand
#if defined(B2V42LAPM)
#define B2VSc_Dlci                  B2Sc_Info.Dlci
#endif /* defined(B2V42LAPM) */
#if defined(V120)
#define B2VSc_V120Lli               B2Sc_Info.V120Info.Lli
#define B2VSc_V120CsByteFollow      B2Sc_Info.V120Info.CsByteFollow
#define B2VSc_V120ExtensionBit      B2Sc_Info.V120Info.ExtensionBit
#define B2VSc_V120BreakBit          B2Sc_Info.V120Info.BreakBit
#define B2VSc_V120C12Bits           B2Sc_Info.V120Info.C12Bits
#define B2VSc_V120FrameBeginBit     B2Sc_Info.V120Info.FrameBeginBit
#define B2VSc_V120FrameEndBit       B2Sc_Info.V120Info.FrameEndBit
#define B2VSc_V120DataReadyBit      B2Sc_Info.V120Info.DataReadyBit
#define B2VSc_V120ReadyToSendBit    B2Sc_Info.V120Info.ReadyToSendBit
#define B2VSc_V120ReadyToReceiveBit B2Sc_Info.V120Info.ReadyToReceiveBit
#endif /* defined(V120) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#define B2MSc_ErrorInAddress(Buffer) \
        ( (Buffer[0] != B2Vc_ResponseAdresse)   \
          && (Buffer[0] != B2Vc_CommandAdresse) \
        )
/*-------------------------------------------------------------------------*/
#define B2MSc_IsIframe(Buffer)   (((Buffer) & B2BSc_X75IframeMaske) == 0)
/*-------------------------------------------------------------------------*/
#define B2MSc_GetUFrame(Buffer)  ((Buffer) & B2BSc_X75UframeMaske)
#define B2MSc_IsUiFrame(Buffer)  (B2MSc_GetUFrame(Buffer) == B2BSc_Q921Ui)
#define B2MSc_IsUaFrame(Buffer)  (B2MSc_GetUFrame(Buffer) == B2BSc_X75Ua)
#define B2MSc_IsXidFrame(Buffer) (B2MSc_GetUFrame(Buffer) == B2BSc_X75Xid)
/*-------------------------------------------------------------------------*\
 * Globale Variablen
\*-------------------------------------------------------------------------*/
extern B2TSc_Info            B2Sc_Info;
/*-------------------------------------------------------------------------*\
 * Prototyping
\*-------------------------------------------------------------------------*/
extern USHORT B2Sc_IrqGetFrameLen
       ( BYTE                *IncomingBuffer,
         BYTE                FrameTypIndex,
         USHORT              ReceivedLength
       );
/*-------------------------------------------------------------------------*/
extern int B2Sc_X75ScanFrame(void);
/*-------------------------------------------------------------------------*/
#if defined(COMPRESSION) || defined(B2V42LAPM)
extern B2T_XidRxInfoPart *B2Sc_GetXidInfoFieldStruktur(void);
#endif /* defined(COMPRESSION) || defined(B2V42LAPM) */

#endif /* _B2_SCAN_H */
