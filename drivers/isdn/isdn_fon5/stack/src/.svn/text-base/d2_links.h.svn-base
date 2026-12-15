/*---------------------------------------------------------------------------*\
 * Modul : d2_links.h created at Sun 23-Jun-1996 17:23:34 by Diego
 *
 * $Id: d2_links.h 1.7 1998/04/20 12:07:02Z HJOrtmann Rel $
 *
 * $Log: d2_links.h $
 * Revision 1.7  1998/04/20 12:07:02Z  HJOrtmann
 * - MP: Anpassung f¸r MULTI_D2 durchgef¸hrt
 * Revision 1.6  1997/02/04 14:21:20  DFRIEDEL
 * - Diego: Keine parallele Nutzung von D3-Timern mehr. Jetzt wird ein extra
 *          Timer, der der D2 zugeordnet ist, eingesetzt.
 *          Serialisierung der Spid-Managment Aktionen: Es lÑuft zu einem
 *          Zeitpunkt nur eine Spid Registrierung.
 *          Abfangen von 5ESS Managment Frames, so da· diese nicht die D3
 *          verwirren
 * Revision 1.5  1996/08/23 17:47:04  DFRIEDEL
 * - Diego: CPP->C
 * Revision 1.4  1996/08/01 18:16:11  DFRIEDEL
 * - Diego: Registrierung der SPID zeitÅberwacht - es werden D3 Timer
 *          fÅr plci 0/1 benutzt, da D3 noch nicht aktiv
 * Revision 1.3  1996/07/26 22:46:00  DFRIEDEL
 * - Diego: EinfÅhrung SPID-Managment-Funktionen fÅr USA
 * Revision 1.2  1996/07/25 22:25:49  DFRIEDEL
 * - Diego: Integration USA
 *          Filter und Verwaltung fÅr Linkzuordnung
 * Revision 1.1  1996/07/25 09:25:44  DFRIEDEL
 * Initial revision
\*---------------------------------------------------------------------------*/
#ifndef _d2links_h_
#define _d2links_h_
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#include "basetype.h"
#include "ddata.h"
#include "channel.h"
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned D2LinkMgt_Init (void);
void     D2LinkMgt_SendToAllD2links (USHORT Message, USHORT Param);
void     D2LinkMgt_RouteToD2link (DDATA hSlot);
unsigned D2LinkMgt_FilterData (ChT_Channel ChanId, USHORT *Message, USHORT *Param,  USHORT *Param2, unsigned fIsBroadCast);
unsigned D2LinkMgt_FilterEstablish (ChT_Channel ChanId, USHORT *Message, USHORT *Param);
void     D2LinkMgt_TimerInd (USHORT Message, USHORT Param);
void     D2LinkMgt_ResetD2link (ChT_Channel ChanId);
void     D2LinkMgt_ReleaseD2links (USHORT Parm);
void     D2LinkMgt_D3FreeCR (BYTE CR);

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#define SpidStateInvalidChannel         1
#define SpidStateNoLayer1               2
#define SpidStateNotRegistered          3
#define SpidStateInProcess              4
#define SpidStateRegistered             5
#define SpidStateRegisterFailed         6
#define SpidStateRegisterInitiated      7
#define SpidNotSupported                8

unsigned D2LinkMgt_SpidQueryStatus (unsigned index);
unsigned D2LinkMgt_SpidChange (unsigned index, const char *DN, const char *SPID);
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#endif
