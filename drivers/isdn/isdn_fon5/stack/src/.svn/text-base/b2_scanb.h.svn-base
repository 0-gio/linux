/*---------------------------------------------------------------------------*\

 * $Id: b2_scanb.h 1.5 2001/07/18 09:40:51Z mplein Exp $

 * $Log: b2_scanb.h $
 * Revision 1.5  2001/07/18 09:40:51Z  mplein
 * -MP: V42LapM ist neu
 * Revision 1.4  1998/01/16 15:24:34Z  HJOrtmann
 * - MP: neue E2 (Statusmaschinen), neue Ressourcefreigabe (kein READY_IND mehr)
 * Revision 1.3  1996/07/18 16:39:53  HJORTMANN
 * - MP: V.120 asynchron und bit transparent mode
 *       dabei erste 32-bit Queue eingefÅhrt
 * Revision 1.2  1996/06/17 17:39:10  HJORTMANN
 * - HJO/MP: D2 Abnahme gemÑ· CTS2
 *           V.42 bis Vorarbeiten
 * Revision 1.1  1996/03/08 16:21:26  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

#ifndef _B2_SCANB_H
#define _B2_SCANB_H

/*-------------------------------------------------------------------------*\
 * Position des CommandBytes in der X75 LapB
\*-------------------------------------------------------------------------*/
#define B2BSc_X75CommandByte 0x01
/*-------------------------------------------------------------------------*\
 * Bitmasken X75
\*-------------------------------------------------------------------------*/
#define B2BSc_X75SframeMaske  0x03
#define B2BSc_X75SframeBits   0x01
#define B2BSc_X75IframeMaske  0x01
#define B2BSc_X75IframeBits   0x00
#define B2BSc_X75SCommand     0x0f
#define B2BSc_X75PfBit        0x10
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#define B2BSc_X75PfBit128     0x01
/*-------------------------------------------------------------------------*\
 * Kommandos X75-Kodiert
\*-------------------------------------------------------------------------*/
#define B2BSc_X75UframeMaske  0xef
#define B2BSc_X75UFrameBits   0x03
#define B2BSc_X75Disc         0x43
#define B2BSc_X75Ua           0x63
#define B2BSc_X75Frmr         0x87
#define B2BSc_X75Dm           0x0f
#define B2BSc_X75SabmLapB     0x2f
#define B2BSc_X75Rej          0x09
#if defined(B2V42LAPM)
#define B2BSc_X75SRej         0x0d
#define B2BSc_X75Test         0xe3
#endif /* defined(B2V42LAPM) */
#define B2BSc_X75Rr           0x01
#define B2BSc_X75Rnr          0x05
#define B2BSc_X75Xid          0xaf
/*-------------------------------------------------------------------------*\
 * Frmr-GrÅnde in Antworten.
\*-------------------------------------------------------------------------*/
#define B2CSc_FrmrNoReason            0x00
#define B2CSc_FrmrUndefControlField   (1 << 0)
#define B2CSc_FrmrInvalidLength       (B2CSc_FrmrUndefControlField | (1 << 1))
#define B2CSc_FrmrInfoFieldToLong     (1 << 2)
#define B2CSc_FrmrInvalidNr           (1 << 3)
#define B2CSc_FrmrFaultyWasCommand    0x00
#define B2CSc_FrmrFaultyWasResponse   (1 << 4)
#define B2CSc_FrmrFaultyWasResponse128 0x01
#define B2CSc_FrmrIgnoreFrame          0xff
/*-------------------------------------------------------------------------*\
 * V42 LapM
\*-------------------------------------------------------------------------*/
#if defined(B2V42LAPM)
        /* ------------- eigene SendelÑnge ----------------- */
#define B2CSc_V42XidFrameLength                         22
        /* ------------------------------------------------- */
#define B2CSc_V42XidFormatIdGeneralPurpose              0x82
        /* ------------------------------------------------- */
#define B2CSc_V42XidGroupIdManufactorId                 0xff
#define B2CSc_V42XidGroupIdParameterNegotiation         0x80
        /* ------------------------------------------------- */
#define B2CSc_V42XidParameterIdHdlcOptionalFunction     0x03
#define B2CSc_V42XidParameterIdFrameLenTx               0x05
#define B2CSc_V42XidParameterIdFrameLenRx               0x06
#define B2CSc_V42XidParameterIdWindowSizeTx             0x07
#define B2CSc_V42XidParameterIdWindowSizeRx             0x08
#endif /* defined(B2V42LAPM) */
/*-------------------------------------------------------------------------*\
 * V42LapM
\*-------------------------------------------------------------------------*/
#if defined(B2V42LAPM)
#define B2BSc_OptionFunctionIso8885MaskCrc     0x00
#define B2BSc_OptionFunctionIso8885MaskTest    0x89
#define B2BSc_OptionFunctionIso8885MaskSRej    0x8a
        /* ---------------------------------------- */
#define B2BSc_OptionalFunctionSRejBit          0x04
#define B2BSc_OptionalFunctionTestBit          0x20
#define B2BSc_OptionalFunction32BitCrcBit      0x01
        /* ---------------------------------------- */
#define B2BSc_V42HdlcOptionFunctionMaskReqCrc \
        B2BSc_OptionFunctionIso8885MaskCrc
#define B2BSc_V42HdlcOptionFunctionMaskReqTest \
        (B2BSc_OptionFunctionIso8885MaskTest)
#define B2BSc_V42HdlcOptionFunctionMaskReqSRej \
        (B2BSc_OptionFunctionIso8885MaskSRej | B2BSc_OptionalFunctionSRejBit)
#endif /* defined(B2V42LAPM) */
/*-------------------------------------------------------------------------*\
 * V42LapM oder V120
\*-------------------------------------------------------------------------*/
#if defined(B2V42LAPM) || defined(V120)
#define B2MSc_GetMod128Address(Buffer) \
        ( (USHORT) \
          ( (B2MSc_Q921GetSapi(Buffer[0]) << 7) \
            | B2MSc_Q921GetTei(Buffer[1]) \
          ) \
        )
#define B2MSc_MakeHighMod128Address(Adresse) \
        B2MSc_Q921MakeSapi((Adresse) >> 7)
#define B2MSc_MakeLowMod128Address(Adresse) \
        B2MSc_Q921MakeTei((Adresse) & 0x7f)
#define B2MSc_CheckHighMod128Address(Buffer, Count, Adresse) \
        ( ((Count) >= B2CCo_X75SizeOfUHeaderNonFrmr128) \
          && (B2MSc_GetMod128Address(Buffer) == Adresse) \
        )
#endif /* defined(B2V42LAPM) || defined(V120) */
/*-------------------------------------------------------------------------*\
 * V120
\*-------------------------------------------------------------------------*/
#if defined(V120)
#define B2CSc_V120DefaultLli 256
/* 1.Header-Byte */
#define B2BSc_V120ExtensionBit  0x80
#define B2BSc_V120BreakBit      0x40
#define B2BSc_V120C12Bits       0x0c
#define B2BSc_V120FrameBeginBit 0x02
#define B2BSc_V120FrameEndBit   0x01
/* 2.Header-Byte */
#define B2BSc_V120DataReadyBit      0x40
#define B2BSc_V120ReadyToSendBit    0x20
#define B2BSc_V120ReadyToReceiveBit 0x10
/* Macros */
#define B2MSc_GetV120C12Bits(Header) (((Header) & B2BSc_V120C12Bits) >> 2)
#endif /* defined(V120) */
/*-------------------------------------------------------------------------*\
 * Macros X75 Modulo 8 LapB
\*-------------------------------------------------------------------------*/
#define B2MSc_X75GetNr(Header) \
        ((BYTE) (((Header) >> 5) & 0x07))
/*-------------------------------------------------------------------------*/
#define B2MSc_X75GetNs(Header) \
        ((BYTE) (((Header) >> 1) & 0x07))
/*-------------------------------------------------------------------------*/
#define B2MSc_X75ConvertNr(Nr) \
        ((BYTE) (((Nr) & 0x07) << 5))
/*-------------------------------------------------------------------------*/
#define B2MSc_X75GetRealNr() \
        ( (BYTE) \
          (B2VrRx_ToDoAfterB3Ack != B2CRx_IncSendNr) \
          ? B2VrRx_NrNextValidIframe_Vr : (BYTE) B2VrRx_SendNrAckByB3 \
        )
/*-------------------------------------------------------------------------*/
#define B2MSc_X75MakeNr() \
        ((BYTE) B2MSc_X75ConvertNr(B2MSc_X75GetRealNr()))
/*-------------------------------------------------------------------------*/
#define B2MSc_X75ConvertNs(Ns) \
        ((BYTE) (((Ns) & 0x07) << 1))
/*-------------------------------------------------------------------------*/
#define B2MSc_X75MakeNs() \
        ((BYTE) B2MSc_X75ConvertNs(B2VTx_IframeNsNumber))

#endif /* _B2_SCANB_H */
