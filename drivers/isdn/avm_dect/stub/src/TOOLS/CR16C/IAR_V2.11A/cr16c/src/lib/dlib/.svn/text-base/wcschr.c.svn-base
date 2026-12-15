/* wcschr function */
#include <wchar.h>
#include <xinstantiate.h>

_STD_BEGIN

_INSTANTIATE(wcschr);

wchar_t *(_Wcschr)(const wchar_t *s, wchar_t c)
{	/* find first occurrence of c in wchar_t s[] */
  for (; *s != c; ++s)
    if (*s == L'\0')
      return (0);
  return ((wchar_t *)s);
}

_STD_END

/*
 * Copyright (c) 1992-2002 by P.J. Plauger.  ALL RIGHTS RESERVED.
 * Consult your license regarding permissions and restrictions.
V3.12:0576 */
