/* wcspbrk function */
#include <wchar.h>
#include <xinstantiate.h>

_STD_BEGIN

wchar_t *(_Wcspbrk)(const wchar_t *s1, const wchar_t *s2)
{	/* find index of first s1[i] that matches any s2[] */
  const wchar_t *sc1, *sc2;

  for (sc1 = s1; *sc1 != L'\0'; ++sc1)
    for (sc2 = s2; *sc2 != L'\0'; ++sc2)
      if (*sc1 == *sc2)
        return ((wchar_t *)sc1);
  return (0);	/* terminating nulls match */
}

_INSTANTIATE(wcspbrk);

_STD_END

/*
 * Copyright (c) 1992-2002 by P.J. Plauger.  ALL RIGHTS RESERVED.
 * Consult your license regarding permissions and restrictions.
V3.12:0576 */
