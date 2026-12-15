/*---------------------------------------------------------------------------*\

 * $Id: x25_queu.c 1.11 2006/02/16 18:00:46Z strevisany Exp $

 * $Log: x25_queu.c $
 * Revision 1.11  2006/02/16 18:00:46Z  strevisany
 * - CF fuer NT-Mode geht
 * Revision 1.10  1998/11/11 16:14:23Z  HJOrtmann
 * - HJO/MP: Debugausgaben über MDEBUG
 *           *ResetAllRessourcen (nur C_PASSIV) vorbereitet
 * Revision 1.9  1998/05/14 08:47:52  HJOrtmann
 * - HJO/MP: erweiterte MDebugMöglichkeiten (X.31/X.25)
 * Revision 1.8  1998/03/02 17:15:23  HJOrtmann
 * - MP: neue T.90 Behandlung
 * Revision 1.7  1998/02/02 14:43:44  HJOrtmann
 * - MP: T.70/T.90 bei Silence KEIN DATA_CONF erzeugen
 * Revision 1.6  1998/01/16 15:26:10  HJOrtmann
 * - MP: neue E2 (Statusmaschinen), neue Ressourcefreigabe (kein READY_IND mehr)
 * Revision 1.5  1997/06/03 14:25:07  HJOrtmann
 * - HJO/MP: X.25 PVCs
 * Revision 1.4  1997/03/14 14:49:02  HJORTMANN
 * - HJO: Besserer Sytaxcheck durch Umstellung auf INMOS Compiler
 *        (keine inhaltlichen Žnderungen)
 * Revision 1.3  1996/10/29 18:11:06  HJORTMANN
 * - HJO/MP: D2/B2/X31 nach StateDiagramm neu
 * Revision 1.2  1996/09/27 10:44:28  HJORTMANN
 * - HJO/MP: Umstellen auf 32bit Queue Operationen
 * Revision 1.1  1996/03/08 16:22:16  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#include "basetype.h"

#ifdef X25

#include "x25_queu.h"
#include "x25_rmac.h"
#include "b3_queue.h"
#include "mdebug.h"
#include "debug.h"
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void X25Qu_ToCapi
     ( USHORT                Message,
       int32                 Param1,
       int32                 Param2
     )
{
#   if MDebug_X25X31QueueToCapi
    MMd_X25X31QueueToCapi();
#   endif /* MDebug_X25X31QueueToCapi */
    B3Qu_ToCapi(Message, Param1, Param2);
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void X25Qu_ToLayerDl
     ( USHORT                Message,
       int32                 Param1,
       int32                 Param2
     )
{
#   if MDebug_X25X31QueueToE2
    MMd_X25X31QueueToE2();
#   endif /* MDebug_X25X31QueueToE2 */
    B3Qu_ToLayerB2(Message, Param1, Param2);
}

#else /* X25 */
#if !defined(__linux__)
static int                   X25QUEU_NURWEGENDEMCOMPILER;
#endif/*--- #if !defined(__linux__) ---*/
#endif /* X25 */
