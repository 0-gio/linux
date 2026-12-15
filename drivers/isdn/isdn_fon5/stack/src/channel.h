/*---------------------------------------------------------------------------*\

 * $Id: channel.h 1.14 2006/10/16 17:09:32Z strevisany Exp $

 * $Log: channel.h $
 * Revision 1.14  2006/10/16 17:09:32Z  strevisany
 * Revision 1.13  2004/07/29 13:37:42Z  MPlein
 * -MP: Konstantenumbenennung
 * Revision 1.12  2004/06/02 07:52:09Z  MPlein
 * -MP: DTRANSP_OVER_B
 * Revision 1.11  2001/06/08 13:46:51Z  mplein
 * -MP: MacAdr ab jetzt von der Karte - Kein Patchen mehr möglich
 * Revision 1.10  2001/05/14 10:53:59Z  mplein
 * -MP: Syntaxfehler bei T1
 * Revision 1.9  2001/05/09 13:07:37Z  mplein
 * -MP: Channelnummern erweitert
 * Revision 1.8  1999/11/22 16:37:08Z  HJOrtmann
 * - HJO/MP: T1 berücksichtigen
 * Revision 1.7  1999/09/10 14:11:55Z  HJOrtmann
 * - HJO/MaPom: Patchvalues wg. C4 pro Interface
 * Revision 1.6  1996/09/25 14:12:13  HJORTMANN
 * - HJO/MP: fr S2M brauchen wir mehr als 16 BKan„le
 * Revision 1.5  1996/07/24 18:42:57  DFRIEDEL
 * - Diego/MP: Integration MULTI_D2, D2/D3ChanEnqueue, Timer, Konfiguration
 * Revision 1.4  1996/07/18 16:31:55  HJORTMANN
 * - MP: kosmetische Korrektur
 * Revision 1.3  1996/06/17 19:59:19  DFRIEDEL
 * - Diego/MP: erster Ansatz MULTI_D2 (define eingefhrt)
 *             offene Punkte: mehrere D2-Timer, Kanalselektion fr
 *             D3-Messages
 * Revision 1.2  1996/06/17 17:39:13  HJORTMANN
 * - HJO/MP: D2 Abnahme gem„á CTS2
 *           V.42 bis Vorarbeiten
 * Revision 1.1  1996/03/08 16:21:42  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

#ifndef _CHANNEL_H
#define _CHANNEL_H

#include "dconsts.h"
/*-------------------------------------------------------------------------*\
 * Ebene 2 und X25-Ebene3 arbeiten mit virtuellen Kan„len die NICHT mit den
 * Kanalnummer der anderen Ebene verwandt sind.
\*-------------------------------------------------------------------------*/
typedef enum
{
    ChC_BChanId              = 0x00,/* B3, B2 : Capi kennt BChan 0 und 1. */
    ChC_DChanId              = 0x80 /* D2, D3 : DKan„le */
#   if defined(X31)
    , ChC_MixChanId          = 0x40 /* X31 : BKanal + DKanal */
#   endif /* defined(X31) */
#   if defined(DTRANSP_OVER_B)
    , ChC_DOverBId           = 0x80 | 0x40 /* DTransparent over B-Kanal */
#   endif /* defined(DTRANSP_OVER_B) */
} ChT_ChannelId;
#define ChB_ChanId           0xc0 /* Oberste 2 Bits kennzeichnen den Typ. */
#define ChB_ChanNr           0x3f /* Untersten 6 Bits sind die Nummer. */
#define ChC_MaxChannelNumber ChB_ChanNr
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#define ChM_GetChannelNr(ChanId)          ((ChanId) & (ChB_ChanNr))
#define ChM_GetChannelTyp(ChanId)         ((ChanId) & (ChB_ChanId))
#define ChM_CreateChanId(ChanTyp, ChanNr) ((ChanNr) | (ChanTyp))
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#define ChM_IsBChan(ChanId)     (ChM_GetChannelTyp(ChanId) == ChC_BChanId)
#define ChM_IsDChan(ChanId)     (ChM_GetChannelTyp(ChanId) == ChC_DChanId)
#if defined(X31)
#define ChM_IsMixChan(ChanId)   (ChM_GetChannelTyp(ChanId) == ChC_MixChanId)
#endif /* defined(X31) */
#if defined(DTRANSP_OVER_B)
#define ChM_IsDOverBChan(ChanId)(ChM_GetChannelTyp(ChanId) == ChC_DOverBId)
#endif /* defined(DTRANSP_OVER_B) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
typedef enum
{
#   if defined(X31)
    ChC_IsDBChan0            = ChM_CreateChanId(ChC_MixChanId, 0),
#   endif /* defined(X31) */
#   if defined(DTRANSP_OVER_B)
    ChC_IsDOverBChan         = ChM_CreateChanId(ChC_DOverBId, 0),
#   endif /* defined(DTRANSP_OVER_B) */
    ChC_IsDChan0             = ChM_CreateChanId(ChC_DChanId, 0),
#   if defined(MULTI_D2)
    ChC_IsDChan1             = ChM_CreateChanId(ChC_DChanId, 1),
#   endif /* defined(MULTI_D2) */
    ChC_IsBChan00            = ChM_CreateChanId(ChC_BChanId, 0),
    ChC_IsBChan01            = ChM_CreateChanId(ChC_BChanId, 1)
#   if defined(T1)
    , ChC_IsBChan02          = ChM_CreateChanId(ChC_BChanId, 2),
    ChC_IsBChan03            = ChM_CreateChanId(ChC_BChanId, 3),
    ChC_IsBChan04            = ChM_CreateChanId(ChC_BChanId, 4),
    ChC_IsBChan05            = ChM_CreateChanId(ChC_BChanId, 5),
    ChC_IsBChan06            = ChM_CreateChanId(ChC_BChanId, 6),
    ChC_IsBChan07            = ChM_CreateChanId(ChC_BChanId, 7),
    ChC_IsBChan08            = ChM_CreateChanId(ChC_BChanId, 8),
    ChC_IsBChan09            = ChM_CreateChanId(ChC_BChanId, 9),
    ChC_IsBChan10            = ChM_CreateChanId(ChC_BChanId, 10),
    ChC_IsBChan11            = ChM_CreateChanId(ChC_BChanId, 11),
    ChC_IsBChan12            = ChM_CreateChanId(ChC_BChanId, 12),
    ChC_IsBChan13            = ChM_CreateChanId(ChC_BChanId, 13),
    ChC_IsBChan14            = ChM_CreateChanId(ChC_BChanId, 14),
    ChC_IsBChan15            = ChM_CreateChanId(ChC_BChanId, 15),
    ChC_IsBChan16            = ChM_CreateChanId(ChC_BChanId, 16),
    ChC_IsBChan17            = ChM_CreateChanId(ChC_BChanId, 17),
    ChC_IsBChan18            = ChM_CreateChanId(ChC_BChanId, 18),
    ChC_IsBChan19            = ChM_CreateChanId(ChC_BChanId, 19),
    ChC_IsBChan20            = ChM_CreateChanId(ChC_BChanId, 20),
    ChC_IsBChan21            = ChM_CreateChanId(ChC_BChanId, 21),
    ChC_IsBChan22            = ChM_CreateChanId(ChC_BChanId, 22),
    ChC_IsBChan23            = ChM_CreateChanId(ChC_BChanId, 23),
    ChC_IsBChan24            = ChM_CreateChanId(ChC_BChanId, 24),
    ChC_IsBChan25            = ChM_CreateChanId(ChC_BChanId, 25),
    ChC_IsBChan26            = ChM_CreateChanId(ChC_BChanId, 26),
    ChC_IsBChan27            = ChM_CreateChanId(ChC_BChanId, 27),
    ChC_IsBChan28            = ChM_CreateChanId(ChC_BChanId, 28),
    ChC_IsBChan29            = ChM_CreateChanId(ChC_BChanId, 29)
#   endif /* defined(T1) */
} ChT_Channel;
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if D_MAXCHANNEL > 1
#if D_MAX_CHANs != 2
#error not yet implemented
#endif /* D_MAX_CHANs != 2 */
#define ChM_GetChannelInterface(ChanId) \
        ( (ChM_GetChannelTyp(ChanId) == ChC_BChanId)  \
          ? (((unsigned)(ChanId) >= (unsigned)(D_MAXCHANNEL * 2)) ? (D_MAXCHANNEL - 1) : ((ChanId) >> 1)) : ((ChanId) & 0x3F) \
        )
#define ChM_FirstInterfaceBChanId(Interface) (Interface << 1)
#else /* D_MAXCHANNEL > 1 */
#define ChM_GetChannelInterface(ChanId)      0
#define ChM_FirstInterfaceBChanId(Interface) ChC_IsBChan00
#endif /* D_MAXCHANNEL > 1 */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#define ChM_LastInterfaceBChanId(Interface) \
        (ChM_FirstInterfaceBChanId(Interface) + (D_MAX_CHANs - 1))

#if defined(NT_D_CHANNEL)
unsigned IsNtChannel(unsigned Chan);
#endif /*--- #if defined(NT_D_CHANNEL) ---*/

#endif /* _CHANNEL_H */
