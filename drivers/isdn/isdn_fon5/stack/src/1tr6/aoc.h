/*---------------------------------------------------------------------------*\

 * $Id: aoc.h 1.2 1999/09/08 13:03:18Z MPommerenke Exp $

 * $Log: aoc.h $
 * Revision 1.2  1999/09/08 13:03:18Z  MPommerenke
 * - MaPom: multiple include
 * Revision 1.1  1996/03/08 16:22:23Z  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#ifndef _AOC_H_
#define _AOC_H_

#include "basetype.h"

#ifdef __cplusplus
extern "C" {
#endif

BOOL DECODE_FacilityChargingInfo(BYTE *facility, int f_length, USHORT *asum, USHORT *usum);

#ifdef __cplusplus
}
#endif
#endif /*--- #ifndef _AOC_H_ ---*/
