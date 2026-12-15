/*---------------------------------------------------------------------------*\

 * $Id: _cm.h 1.8 1999/09/07 14:09:04Z MPommerenke Exp $

 * $Log: _cm.h $
 * Revision 1.8  1999/09/07 14:09:04Z  MPommerenke
 * - MaPom: RTOS immer bei vorhandenem OS (transputer Nucleus)
 * Revision 1.7  1999/09/06 14:27:21Z  MPommerenke
 * - MaPom: defines f¸r C4 in RTOS/C4 ge‰ndert
 * Revision 1.6  1999/06/09 14:35:31Z  MPommerenke
 * - MaPom: "Header file not guarded against multiple inclusion" 
 * Revision 1.5  1999/06/04 10:21:03  HJOrtmann
 * - HJO/MaPom: C4 Anpassungen
 * Revision 1.4  1999/03/01 16:36:52  HJOrtmann
 * - HJO: guard against multiple inclusion
 * Revision 1.3  1997/05/05 07:56:10  HJORTMANN
 * - HJO: bei INMOS andere assert Implementierung
 * Revision 1.2  1997/05/02 14:17:19  DFRIEDEL
 * - Diego: assert nur fÅr defined (_transputer)
 * Revision 1.1  1997/03/14 14:58:02  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

#ifndef CM_INC
#define CM_INC

#if defined(_transputer)
#include <sema.h>
extern SEMA SemaSched[1];
# if defined(_3L)
  void _assert(const char *fn, int line);
# else
  void _IMS_assert_fail(char *exp, char *fn, int line);
# endif
#endif

#if !defined(T1_T)
void Switch_Led(BOOL Flag, USHORT led);
#endif

#if defined(RTOS) && !defined(_transputer)
#include <sema.h>
extern SEMA SemaSched[1];
#endif

#endif /*CM_INC */

