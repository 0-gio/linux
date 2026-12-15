/*---------------------------------------------------------------------------*\

 * $Id: bconsts.h 1.7 2006/07/12 07:10:38Z strevisany Exp $

 * $Log: bconsts.h $
 * Revision 1.7  2006/07/12 07:10:38Z  strevisany
 * - Virtuelle BChans fuer SIP-controller
 * Revision 1.6  2004/06/02 07:55:25Z  MPlein
 * -MP: DTRANSP_OVER_B
 * Revision 1.5  1999/06/11 09:21:05Z  MPommerenke
 * - Sven/MaPom: ƒnderung f¸r Fritz!X  / no bchan
 * Revision 1.4  1999/05/04 13:19:56  HJOrtmann
 * - HJO/MP: - C4 ƒnderungen, d.h. Unterst¸tzung mehrerer
 *             Interfaces (D_MAX_CHANNEL)
 *           - D2_NO_LAPD f¸r GSM Unterst¸tzung
 * Revision 1.3  1996/09/25 16:24:50  HJORTMANN
 * - HJO/JOSH: T1 Konstanten
 * Revision 1.2  1996/09/09 10:48:34  HJORTMANN
 * - HJO: ICC Warnungen vermindert
 * Revision 1.1  1996/03/08 16:21:35  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#ifndef _BCONSTS_H
#define _BCONSTS_H


#ifdef __cplusplus
extern "C" {
#endif

#include "dconsts.h"

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#define MAX_BDATA_SLOTS_TX              8               /*--- max. Anzahl der 'in der Queue' ---*/
                                                                                /*--- befindlichen zu sendenden I-Frames ---*/
#define MAX_BDATA_SLOTS_RX              8               /*--- max. Anzahl der in API_REGISTER ---*/
                                                                                /*--- unterstÅtzten Slots ---*/
/*---------------------------------------------------------------------------*\
        maximale Anzahl von physikalischen B-KanÑlen
\*---------------------------------------------------------------------------*/
/* Anzahl der B-Kan‰le auf allen Interfaces */
#if defined(VIRTUAL_SIP_BCHANNEL)
#  define B_MAXCHANNEL    ((D_MAX_CHANs * D_MAXCHANNEL) + ADD_SIP_BCHANNEL + VIRTUAL_SIP_BCHANNEL)
#else
#  define B_MAXCHANNEL    (D_MAX_CHANs * D_MAXCHANNEL)
#endif

/* Anzahl der X31-Kan‰le auf allen Interfaces */
#if defined(X31)
#define B_MAXX31CHANNEL (1 * D_MAXCHANNEL)
#else
#define B_MAXX31CHANNEL 0
#endif

#if defined(DTRANSP_OVER_B)
#define B_MAX_DTRANSP_CHANNEL (1 * D_MAXCHANNEL)
#else /* defined(DTRANSP_OVER_B) */
#define B_MAX_DTRANSP_CHANNEL 0
#endif /* defined(DTRANSP_OVER_B) */

#ifdef __cplusplus
}
#endif

#endif
