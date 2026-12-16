/* _SProut function */
#include <string.h>
#include "xstdio.h"
_STD_BEGIN

#if _DLIB_PRINTF_CHAR_BY_CHAR
void * _SProut(void *s, char c)
{	/* write to string */
  _SProutInfo *p = (_SProutInfo *)s;

  *(p->s++) = c;
  return s;
}
#else
void * _SProut(void *s, const char *buf, size_t n)
{	/* write to string */
  _SProutInfo *p = (_SProutInfo *)s;

  memcpy(p->s, buf, n);
  p->s += n;
  return s;
}
#endif

_STD_END

/*
 * Copyright (c) 1992-2002 by P.J. Plauger.  ALL RIGHTS RESERVED.
 * Consult your license regarding permissions and restrictions.
V3.12:0576 */
