/* strrchr function */
#include <yvals.h>
#include <string.h>
#include <xinstantiate.h>

_STD_BEGIN

_INSTANTIATE(strrchr);

char *_Strrchr(const char *s, int c)
	{	/* find last occurrence of c in char s[] */
	const char ch = c;
	const char *sc;

	for (sc = 0; ; ++s)
		{	/* check another char */
		if (*s == ch)
			sc = s;
		if (*s == '\0')
			return ((char *)sc);
		}
	}
_STD_END

/*
* Copyright (c) 1992-2002 by P.J. Plauger.  ALL RIGHTS RESERVED.
 * Consult your license regarding permissions and restrictions.
V3.12:0576 */
