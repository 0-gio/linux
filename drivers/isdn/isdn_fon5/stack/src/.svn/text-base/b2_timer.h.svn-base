/*---------------------------------------------------------------------------*\

 * $Id: b2_timer.h 1.5 2004/06/02 07:59:13Z MPlein Exp $

 * $Log: b2_timer.h $
 * Revision 1.5  2004/06/02 07:59:13Z  MPlein
 * -MP: Prototyp weg
 * Revision 1.4  1998/01/16 15:24:42Z  HJOrtmann
 * - MP: neue E2 (Statusmaschinen), neue Ressourcefreigabe (kein READY_IND mehr)
 * Revision 1.3  1996/07/24 18:37:07  DFRIEDEL
 * - Diego/MP: Integration MULTI_D2, D2/D3ChanEnqueue, Timer, Konfiguration
 * Revision 1.2  1996/06/17 17:39:11  HJORTMANN
 * - HJO/MP: D2 Abnahme gem„á CTS2
 *           V.42 bis Vorarbeiten
 * Revision 1.1  1996/03/08 16:21:28  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

#ifndef _B2_TIMER_H
#define _B2_TIMER_H

#include "basetype.h"
#include "mytimer.h"
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined(MULTI_D2)
#define B2MTi_AddDChan(Handle, ChanId)   ((Handle) | ((ChanId) << 8))
#define B2MTi_GetDChan(Handle)           ((Handle) >> 8)
#define B2MTi_GetHandle(Handle)          ((Handle) & 0xff)
#endif
/*-------------------------------------------------------------------------*\
 * Beschreibung siehe b2_timer.c
\*-------------------------------------------------------------------------*/
extern USHORT                B2Ti_Random;
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
extern void B2Ti_SetTimer
       (USHORT               Handle);
/*-------------------------------------------------------------------------*/
extern void B2Ti_TimerInd(void);
/*-------------------------------------------------------------------------*/
extern void B2Ti_StopTimer(void);
/*-------------------------------------------------------------------------*/
extern void B2Ti_StartTimerT203(void);

#endif /* _B2_TIMER_H */
