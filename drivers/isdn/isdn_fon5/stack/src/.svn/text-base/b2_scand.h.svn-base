/*---------------------------------------------------------------------------*\

 * $Id: b2_scand.h 1.3 1996/07/18 16:39:54Z HJORTMANN Rel $

 * $Log: b2_scand.h $
 * Revision 1.3  1996/07/18 16:39:54Z  HJORTMANN
 * - MP: V.120 asynchron und bit transparent mode
 *       dabei erste 32-bit Queue eingefhrt
 * Revision 1.2  1996/06/17 17:39:10  HJORTMANN
 * - HJO/MP: D2 Abnahme gem„á CTS2
 *           V.42 bis Vorarbeiten
 * Revision 1.1  1996/03/08 16:21:27  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

#ifndef _B2_SCAND_H
#define _B2_SCAND_H

#include "basetype.h"
/*-------------------------------------------------------------------------*\
 * Kommandos X75-Kodiert LAPD
\*-------------------------------------------------------------------------*/
#define B2BSc_X75SabmeLapD    0x6f
/*-------------------------------------------------------------------------*\
 * D-Kanal: ByteOffsets
\*-------------------------------------------------------------------------*/
#define B2CSc_Q921SapiByte         0x00
#define B2CSc_Q921TeiByte          0x01
#define B2CSc_Q921FirstCommandByte 0x02
/*-------------------------------------------------------------------------*\
 * D-Kanal: Sapi-Tei-Bits & Makros
\*-------------------------------------------------------------------------*/
#define B2BSc_Q921EaBit            0x01
#define B2MSc_Q921GetSapi(Buffer)  ((BYTE) ((Buffer) >> 2))
#define B2MSc_Q921GetTei(Buffer)   ((BYTE) ((Buffer) >> 1))
#define B2MSc_Q921GetCrBit(Sapi)   ((BYTE) ((Sapi) & 0x02))
#define B2MSc_Q921MakeTei(Tei)     ((BYTE) (((Tei) << 1) | B2BSc_Q921EaBit))
#define B2MSc_Q921MakeSapi(Sapi)   ((BYTE) ((Sapi) << 2))
#define B2MSc_Q921MakeCrBit(Sapi)  ((BYTE) ((Sapi) | 0x02))
/*-------------------------------------------------------------------------*\
 * D-Kanal-Ui-Frames
\*-------------------------------------------------------------------------*/
#define B2BSc_Q921Ui               0x03
/*-------------------------------------------------------------------------*\
 * Highbyte des D-Kanal-Sframes muá folgenden Wert haben.
\*-------------------------------------------------------------------------*/
#define B2BSc_Q921HighByteSframe   0x00
/*-------------------------------------------------------------------------*\
 * Im Ui-Frame muá das erste Nutzbyte folgenden Wert haben:
\*-------------------------------------------------------------------------*/
#define B2CSc_Q921TeiLayerManagementId 0x0f
#define B2CSc_Q921TeiManagementLength  5
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
typedef enum
{
    B2CSc_Q921TeiInfoInvalid       = 0x80, /* Tei-Info fehlerhaft */
    B2CSc_Q921TeiIdRequest         = 0x01, /* User to Netz-Messages */
    B2CSc_Q921TeiCheckResponse     = 0x05, /* User to Netz-Messages */
    B2CSc_Q921TeiIdVerify          = 0x07, /* User to Netz-Messages */
    B2CSc_Q921TeiIdAssigned        = 0x02, /* Netz to User-Messages */
    B2CSc_Q921TeiIdDenied          = 0x03, /* Netz to User-Messages */
    B2CSc_Q921TeiIdRemove          = 0x06, /* Netz to User-Messages */
    B2CSc_Q921TeiCheckRequest      = 0x04  /* Netz to User-Messages */
} B2T_TeiMessageTyp;
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
typedef struct
{
    /* Was will uns die Tei sagen ? */
    B2T_TeiMessageTyp        Message;
    /* Ai des Ui-Frames */
    BYTE                     ActionIndicator;
    /* Referenznummer des Iframes. */
    USHORT                   ReferenzNumber;
} B2T_UiTeiInfo;
#define B2VSc_ReferenceNumber B2Sc_Info.TeiInfo.ReferenzNumber
#define B2VSc_ActionIndicator B2Sc_Info.TeiInfo.ActionIndicator
#define B2VSc_Message         B2Sc_Info.TeiInfo.Message
/*-------------------------------------------------------------------------*\
 * Macros X75 Modulo 128 LAPD
\*-------------------------------------------------------------------------*/
#define B2MSc_X75GetNr128(Header) \
        ((BYTE) ((Header) >> 1))
/*-------------------------------------------------------------------------*/
#define B2MSc_X75GetNs128(Header) \
        ((BYTE) ((Header) >> 1))
/*-------------------------------------------------------------------------*/
#define B2MSc_X75ConvertNr128(Nr) \
        ((BYTE) (((Nr) & 0x7f) << 1))
/*-------------------------------------------------------------------------*/
#define B2MSc_X75MakeNr128() \
        ((BYTE) B2MSc_X75ConvertNr128(B2MSc_X75GetRealNr()))
/*-------------------------------------------------------------------------*/
#define B2MSc_X75ConvertNs128(Ns) \
        ((BYTE) (((Ns) & 0x7f) << 1))
/*-------------------------------------------------------------------------*/
#define B2MSc_X75MakeNs128() \
        ((BYTE) B2MSc_X75ConvertNs128(B2VTx_IframeNsNumber))

#endif /* _B2_SCAND_H */
