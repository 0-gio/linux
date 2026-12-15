/* _FDsign function -- IEEE 754 version */
#include "xmath.h"
_STD_BEGIN

/* Code moved to xxdtest4.h */

#ifndef _FLOAT_IS_DOUBLE
  #include "xxtf.h"
  int _FDsign(float x)
  {
    unsigned short *ps = (unsigned short *) &x;
    
    return (ps[_X0] & _XSIGN) == _XSIGN;
  }
#endif /* _FLOAT_IS_DOUBLE */

_STD_END

/*
* Copyright (c) 1992-2002 by P.J. Plauger.  ALL RIGHTS RESERVED.
 * Consult your license regarding permissions and restrictions.
V3.12:0576 */
