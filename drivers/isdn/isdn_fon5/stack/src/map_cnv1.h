/*---------------------------------------------------------------------------*\

 * $Id: map_cnv1.h 1.3 1996/07/23 11:35:48Z HJORTMANN Rel $

 * $Log: map_cnv1.h $
 * Revision 1.3  1996/07/23 11:35:48Z  HJORTMANN
 * - HJO: im include-File kein Dummy anlegen
 * Revision 1.2  1996/07/23 10:09:35  HJORTMANN
 * - KL/HJO: CAPI20_ONLY ermîglicht
 * Revision 1.1  1996/03/08 16:21:56  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#ifndef _conv11_h_
#define _conv11_h_

#ifdef __cplusplus
extern "C" {
#endif

#if !defined (CAPI20_ONLY)

#include "map_adap.h"

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void CA_MAP_Convert_m11_to_c11(unsigned char __far *msg11, CAPI11data *c11);

/*--------------------------------------------------------------------------*\
    in msg11 wird ein Zeiger auf einen genÅgend gro·en Speicherbereich
    Åbergeben
\*--------------------------------------------------------------------------*/
void CA_MAP_Convert_c11_to_m11(CAPI11data *c11, unsigned char __far *msg11);

#endif /* !defined (CAPI20_ONLY) */

#ifdef __cplusplus
}
#endif

#endif	/* _conv11_h_ */
