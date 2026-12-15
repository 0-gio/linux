/*---------------------------------------------------------------------------*\

 * $Id: b2_reset.h 1.6 2001/07/18 09:40:49Z mplein Exp $

 * $Log: b2_reset.h $
 * Revision 1.6  2001/07/18 09:40:49Z  mplein
 * -MP: V42LapM ist neu
 * Revision 1.5  1998/01/16 15:23:36Z  HJOrtmann
 * - MP: neue E2 (Statusmaschinen), neue Ressourcefreigabe (kein READY_IND mehr)
 * Revision 1.4  1996/10/29 18:11:01  HJORTMANN
 * - HJO/MP: D2/B2/X31 nach StateDiagramm neu
 * Revision 1.3  1996/10/24 12:24:22  HJORTMANN
 * - HJO: AKT_REQ im B-Kanal mit ParameterÅbergabe
 * Revision 1.2  1996/06/17 17:39:07  HJORTMANN
 * - HJO/MP: D2 Abnahme gemÑ· CTS2
 *           V.42 bis Vorarbeiten
 * Revision 1.1  1996/03/08 16:21:22  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

#ifndef _B2_RESET_H
#define _B2_RESET_H

/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#include "b2_base.h"
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
typedef enum
{
    B2CRe_NoConfirmation,
    B2CRe_TxConfToOtherParts
} B2TRe_ConfToOtherParts;
/*-------------------------------------------------------------------------*\
 * Prototypen von Funktionen
\*-------------------------------------------------------------------------*/
extern void B2Re_InitRxTxMachine(void);
/*-------------------------------------------------------------------------*/
extern void *B2Re_MallocOrConfListe
       ( void                *Anker);
/*-------------------------------------------------------------------------*/
extern void B2Re_RejectOneHandle
       (B2DATA               Handle);
/*-------------------------------------------------------------------------*/
extern void B2Re_ResetMachineFreeListen(void);
/*-------------------------------------------------------------------------*/
extern void B2Re_DestroyListe
       ( B2TTx_PendingFrames *(*Anchor),
         B2TRe_ConfToOtherParts ConfToOtherParts
       );
/*-------------------------------------------------------------------------*/
extern void B2Re_InvalDataToB3OrV42Bis
       (B2DATA               B2Handle);
/*-------------------------------------------------------------------------*/
extern void B2Re_ReestablishEinleiten
       (BOOL                 ReestablishByPeer);
/*-------------------------------------------------------------------------*/
extern void B2Re_IfReestablishSendPendingData(void);
/*-------------------------------------------------------------------------*/
#if defined(B2V42LAPM)
extern void B2Re_DestroySRejListe
       (void                 *(*Anchor));
#endif /* defined(B2V42LAPM) */
/*-------------------------------------------------------------------------*\
 * B2CRe_ServiceChange             = Statewechsel gemÑ· aktuellem Protokoll
 * B2CRe_CloseV42bisNoDisconnect   = Statewechsel gemÑ· aktuellem Protokoll
 *                                   und Close(V42bis)
 * B2CRe_CloseV42bisSendDisconnect Close(V42bis), Send(Disc) State=WaitDisc
\*-------------------------------------------------------------------------*/
#if defined(COMPRESSION)
typedef enum
{
    B2CRe_ServiceChange,
    B2CRe_CloseV42bisNoDisconnect,
    B2CRe_CloseV42bisSendDisconnect
} B2TRe_V42bisCloseAction;
/*-------------------------------------------------------------------------*/
extern void B2Re_ServiceWithoutV42bis
       (B2TRe_V42bisCloseAction Action);
#endif /* defined(COMPRESSION) */

#endif /* _B2_RESET_H */
