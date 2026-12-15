/*---------------------------------------------------------------------------*\

 * $Id: schedule.h 1.9 2005/04/29 14:03:58Z strevisany Exp $

 * $Log: schedule.h $
 * Revision 1.9  2005/04/29 14:03:58Z  strevisany
 * Revision 1.8  2000/07/21 10:04:31Z  HJOrtmann
 * - HJO: ScheduleControl/Powermanagement
 * Revision 1.7  1999/06/11 09:21:14Z  MPommerenke
 * - Sven/MaPom: ƒnderung f¸r Fritz!X  / no bchan
 * Revision 1.6  1999/06/09 14:35:35  MPommerenke
 * - MaPom: "Header file not guarded against multiple inclusion" 
 * Revision 1.5  1999/03/01 16:36:55  HJOrtmann
 * - HJO: guard against multiple inclusion
 * Revision 1.4  1998/11/11 16:14:22  HJOrtmann
 * - HJO/MP: Debugausgaben ¸ber MDEBUG
 *           *ResetAllRessourcen (nur C_PASSIV) vorbereitet
 * Revision 1.3  1998/01/22 11:01:42  HJOrtmann
 * - HJO: Intelligentes IRQ Management (passive Karten)
 * Revision 1.2  1997/05/20 17:11:55  DFriedel
 * - Diego: Integration FAX/DTMF in Passiv
 *          FÅr C_PASSIV und FAX wird FAX_Handler aufgerufen
 * Revision 1.1  1996/03/08 16:22:07  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#ifndef SCHEDULE_INC
#define SCHEDULE_INC

#ifdef __cplusplus
extern "C" {
#endif

extern int CM_Schedule (void);

#if defined(C_PASSIV)
extern void CM_CheckedTriggerTimerIrq(void);
#if !defined(FRITZX)
extern void Scheduler_PollStart(unsigned CalledbyIRQ);
extern void Scheduler_PollStop(void);
extern void Scheduler_InitResetAllRessourcen(void);
#if defined(FAX)
extern void FAX_Handler (void);
#endif /* defined(FAX) */
#endif /* !defined(FRITZX) */
#endif /* defined(C_PASSIV) */

#ifdef __cplusplus
}
#endif

#endif /* SCHEDULE_INC */

