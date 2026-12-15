/*---------------------------------------------------------------------------*\

 * $Id: x25_even.h 1.4 1999/03/01 16:36:56Z HJOrtmann Exp $

 * $Log: x25_even.h $
 * Revision 1.4  1999/03/01 16:36:56Z  HJOrtmann
 * - HJO: guard against multiple inclusion
 * Revision 1.3  1997/01/30 15:00:04  HJORTMANN
 * - HJO: énderung wg. unterschiedlicher Memorymodelle (first try)
 * Revision 1.2  1996/07/18 16:40:00  HJORTMANN
 * - MP: V.120 asynchron und bit transparent mode
 *       dabei erste 32-bit Queue eingefÅhrt
 * Revision 1.1  1996/03/08 16:22:13  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

/* EV steht fÅr Pending-EVents */

#ifndef _X25EV_H
#define _X25EV_H

#ifdef X25

/*-------------------------------------------------------------------------*\
 * Lokale Includes
\*-------------------------------------------------------------------------*/
#include "li.h"
#include "basetype.h"
/*-------------------------------------------------------------------------*\
 * Malloc-Struktur fÅr Pending-Telexe
\*-------------------------------------------------------------------------*/
typedef struct
{
    /* Informationen um das Datenfeld als Liste zu verketten */
    LI                       ListenInfo;
    /* B3_Msg Merkfeld */
    USHORT                   B3Msg;
    /* B3_Param Merkfeld */
    int32		     B3Param1;
    /* B3_Param Merkfeld */
    int32		     B3Param2;
} X25TEv_Pending;
/*-------------------------------------------------------------------------*\
 * Prototypen
\*-------------------------------------------------------------------------*/
extern void X25Ev_ClearPendingEvents
       (X25TEv_Pending       *(*Anchor));
/*-------------------------------------------------------------------------*/
extern void X25Ev_DeQueueEvent
       (X25TEv_Pending       *(*Anchor));
/*-------------------------------------------------------------------------*/
extern BOOL X25Ev_QueueEvent
       (X25TEv_Pending       *(*Anchor));

#endif /* X25 */

#endif /* _X25EV_H */
