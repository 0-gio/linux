/* _Dsign function -- IEEE 754 version */
#include "xmath.h"
_STD_BEGIN

/* Code moved to xxdtest8.h */

#if __DOUBLE_SIZE__ != 4 && __DOUBLE_SIZE__ != 8
  #error __DOUBLE_SIZE__ must be 4 or 8
#endif 

#include "xxtd.h"

int _Dsign(double x)
{
  unsigned short *ps = (unsigned short *) &x;
  
  return ((ps[_X0] & _XSIGN) == _XSIGN);
}


_STD_END
/*
* Copyright (c) 1992-2002 by P.J. Plauger.  ALL RIGHTS RESERVED.
 * Consult your license regarding permissions and restrictions.
V3.12:0576 */
