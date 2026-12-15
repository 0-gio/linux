/* wcsrchr function */
#include <wchar.h>
#include <xinstantiate.h>

_STD_BEGIN

wchar_t *(_Wcsrchr)(const wchar_t *s, wchar_t c)
{	/* find last occurrence of c in wchar_t s[] */
  const wchar_t *sc;

  for (sc = 0; ; ++s)
  {	/* check another wchar_t */
    if (*s == c)
      sc = s;
    if (*s == L'\0')
      return ((wchar_t *)sc);
  }
}

_INSTANTIATE(wcsrchr);

_STD_END

/*
 * Copyright (c) 1992-2002 by P.J. Plauger.  ALL RIGHTS RESERVED.
 * Consult your license regarding permissions and restrictions.
V3.12:0576 */
