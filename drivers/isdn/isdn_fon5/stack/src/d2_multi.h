/*---------------------------------------------------------------------------*\
 * Modul : d2_multi.h created at Thu 20-Jun-1996 15:08:01 by Diego
 *
 * $Id: d2_multi.h 1.6 2001/11/26 14:09:36Z mplein Exp $
 *
 * $Log: d2_multi.h $
 * Revision 1.6  2001/11/26 14:09:36Z  mplein
 * -MP: PH_DEAKT_IND mit (Param1, Param2)
 * Revision 1.5  1999/03/03 11:10:39Z  HJOrtmann
 * - HJO: Anpassungen ARM_CC
 * Revision 1.4  1998/04/20 12:07:03  HJOrtmann
 * - MP: Anpassung f¸r MULTI_D2 durchgef¸hrt
 * Revision 1.3  1996/07/26 22:46:02  DFRIEDEL
 * - Diego: EinfÅhrung SPID-Managment-Funktionen fÅr USA
 * Revision 1.2  1996/07/25 22:26:15  DFRIEDEL
 * - Diego: Integration USA
 *          Filter und Verwaltung fÅr Linkzuordnung
 * Revision 1.1  1996/07/25 09:25:45  DFRIEDEL
 * Initial revision
\*---------------------------------------------------------------------------*/
#ifndef _d2_multi_h_
#define _d2_multi_h_
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined (MULTI_D2)
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#include "basetype.h"
#include "channel.h"
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#ifdef __cplusplus
extern "C" {
#endif
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned D2_MultiInit (void);
void     D2_MultiFreeCR (BYTE CR);
void     D2_MultiHandler (ChT_Channel ChanId, USHORT Message, USHORT Param, int32 Param2);
BOOL     D3_MultiDequeue (USHORT *Message, USHORT *Param, USHORT *Param2);

#if defined (USA)
unsigned D2_SpidQueryState (unsigned index);
unsigned D2_SpidChange (unsigned index, const char *DN, const char *SPID);
#endif
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#ifdef __cplusplus
}
#endif
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#endif  /*----- MULTI_D2 -----*/
#endif
