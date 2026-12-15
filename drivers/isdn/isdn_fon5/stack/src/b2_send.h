/*---------------------------------------------------------------------------*\

 * $Id: b2_send.h 1.6 2001/07/18 09:40:52Z mplein Exp $

 * $Log: b2_send.h $
 * Revision 1.6  2001/07/18 09:40:52Z  mplein
 * -MP: V42LapM ist neu
 * Revision 1.5  1999/09/06 13:10:40Z  HJOrtmann
 * - HJO/MP: Parameter E3->E2->E3 (für NCCI/später PLCI),
 *            DATA_ Messages mit Connection Identifier
 * Revision 1.4  1999/06/11 09:21:01  MPommerenke
 * - Sven/MaPom: Änderung für Fritz!X  / no bchan
 * Revision 1.3  1998/01/16 15:24:35  HJOrtmann
 * - MP: neue E2 (Statusmaschinen), neue Ressourcefreigabe (kein READY_IND mehr)
 * Revision 1.2  1996/06/17 17:39:10  HJORTMANN
 * - HJO/MP: D2 Abnahme gem„á CTS2
 *           V.42 bis Vorarbeiten
 * Revision 1.1  1996/03/08 16:21:27  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

#ifndef _B2_SEND_H
#define _B2_SEND_H

/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#include "b2_build.h"
#include "b2_scan.h"
/*-------------------------------------------------------------------------*/
#if defined(B2V42LAPM)
extern void B2Sd_SRej
       (BYTE                  SeqNo);
#endif /* defined(B2V42LAPM) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
extern void B2Sd_DmUaTest
       ( B2TTx_Uframes        Command,
         B2TTx_UFramesHandles Handle
       );
/*-------------------------------------------------------------------------*/
extern void B2Sd_SwitchCrPfBits
       ( B2T_Header          NewCommand,
         B2T_Header          CrPfBits,
         BOOL                IsRrRnrOrUndef
       );
/*-------------------------------------------------------------------------*/
extern void B2Sd_RrFrame
       (B2T_Header           PfBits);
/*-------------------------------------------------------------------------*/
extern void B2Sd_SabmDiscXid
       (B2T_Header           Command);
/*-------------------------------------------------------------------------*/
extern void B2Sd_SabmStartTimerSwitchState(void);
/*-------------------------------------------------------------------------*/
extern void B2Sd_DiscStartTimerSwitchState(void);
/*-------------------------------------------------------------------------*/
extern void B2Sd_SabmAndXidIfNecessary(void);
/*-------------------------------------------------------------------------*/
#if ! defined(NO_BCHANNEL)
extern void B2Sd_FrmrSwitchState
       (BYTE                 Reason);
#endif /* ! defined(NO_BCHANNEL) */
/*-------------------------------------------------------------------------*/
extern void B2Sd_UiTei
       ( USHORT              ReferenceNumber,
         B2T_TeiMessageTyp   Message,
         BYTE                ActionIndicator
       );
/*-------------------------------------------------------------------------*\
 * Interface
\*-------------------------------------------------------------------------*/
#define B2MSd_Rej(PfBits) \
        B2Sd_SwitchCrPfBits(B2BSc_Rej, B2BSc_RBit | PfBits, FALSE)
/*-------------------------------------------------------------------------*/
#define B2MSd_Rr(PfBits) \
        B2Sd_RrFrame(PfBits)
/*-------------------------------------------------------------------------*/
/* Rr wird in Rnr automatisch umgewandelt */
#define B2MSd_Rnr(PfBits) \
        B2MSd_Rr(PfBits)
/*-------------------------------------------------------------------------*/
#if defined(COMPRESSION)
#define B2MSd_UaNoXid() \
        { \
        B2VrTx_SendUaWithXid = FALSE; \
        B2Sd_DmUaTest(B2BTx_SendUa, B2CTx_UaHandle); \
        }
#else /* defined(COMPRESSION) */
#define B2MSd_UaNoXid() \
        B2Sd_DmUaTest(B2BTx_SendUa, B2CTx_UaHandle)
#endif /* defined(COMPRESSION) */
/*-------------------------------------------------------------------------*/
#define B2MSd_UaXid() \
        B2Sd_DmUaTest(B2BTx_SendUa, B2CTx_UaHandle)
/*-------------------------------------------------------------------------*/
#define B2MSd_Dm() \
        B2Sd_DmUaTest(B2BTx_SendDm, B2CTx_DmHandle)
/*-------------------------------------------------------------------------*/
#if defined(B2V42LAPM)
#define B2MSd_Test() \
        B2Sd_DmUaTest(B2BTx_SendTest, B2CTx_TestHandle)
#endif /* defined(B2V42LAPM) */
/*-------------------------------------------------------------------------*/
#define B2MSd_XidAndSabm() \
        B2Sd_SabmAndXidIfNecessary()
/*-------------------------------------------------------------------------*/
#if defined(B2V42LAPM)
#define B2MSd_XidV42Response() \
        B2Sd_SabmDiscXid(B2BTx_SendXidV42Response);
#endif /* defined(B2V42LAPM) */
/*-------------------------------------------------------------------------*/
#if ! defined(NO_BCHANNEL)
#define B2MSd_FrmrSwitchState(Reason) \
        B2Sd_FrmrSwitchState(Reason)
#endif /* ! defined(NO_BCHANNEL) */
/*-------------------------------------------------------------------------*/
#define B2MSd_Disc() \
        B2Sd_SabmDiscXid(B2BTx_SendDisc)

#endif /* _B2_SEND_H */
