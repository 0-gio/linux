/* scanf function */
#include "xstdio.h"
_STD_BEGIN

int (scanf)(const char *fmt, ...)
{	/* read formatted from stdin */
  int ans;
  va_list ap;

  va_start(ap, fmt);
  ans = _Scanf(&_Scin, 0, fmt, &ap);
  va_end(ap);
  return (ans);
}
_STD_END

/*
* Copyright (c) 1992-2002 by P.J. Plauger.  ALL RIGHTS RESERVED.
 * Consult your license regarding permissions and restrictions.
V3.12:0576 */
