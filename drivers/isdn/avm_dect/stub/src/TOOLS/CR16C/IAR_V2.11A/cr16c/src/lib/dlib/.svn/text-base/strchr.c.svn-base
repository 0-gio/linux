/* strchr function */
#include <yvals.h>
#include <string.h>
#include <xinstantiate.h>

_STD_BEGIN

_INSTANTIATE(strchr);

char *_Strchr(const char *s, int c)
	{	/* find first occurrence of c in char s[] */
	const char ch = c;

	for (; *s != ch; ++s)
		if (*s == '\0')
			return (0);
	return ((char *)s);
	}
_STD_END

/*
* Copyright (c) 1992-2002 by P.J. Plauger.  ALL RIGHTS RESERVED.
 * Consult your license regarding permissions and restrictions.
V3.12:0576 */
