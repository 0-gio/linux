/* fwrite function */
#include <string.h>
#include "xstdio.h"

#if _DLIB_FILE_DESCRIPTOR

_STD_BEGIN

size_t (fwrite)(const void *ptr, size_t size,
	size_t nelem, FILE *str)
	{	/* write to stream from array */
	char *s = (char *)ptr;
	size_t ns = size * nelem;

	if (ns == 0)
		return (0);

	_Lockfileatomic(str);
	while (0 < ns)
		{	/* ensure room in buffer */
		if (str->_Next < str->_Wend)
			;
		else if (_Fwprep(str) < 0)
			break;
		 {	/* copy in as many as possible */
		char *s1 = str->_Mode & _MLBF
			? (char *)memchr((void *)s, '\n', ns) : 0;
		size_t m = s1 ? s1 - s + 1 : ns;
		size_t n = str->_Wend - str->_Next;

		if (n < m)
			s1 = 0, m = n;
		memcpy(str->_Next, s, m);
		s += m, ns -= m;
		str->_Next += m;
		if (s1 && fflush(str))
			break;
		 }
		}
	if (str->_Mode & _MNBF)
		fflush(str);

 #if !_MULTI_THREAD || !_FILE_OP_LOCKS
	if ((str->_Mode & (_MNBF| _MLBF)) != 0)
		str->_Wend = str->_Next;	/* disable buffering */
 #endif /* !_MULTI_THREAD || !_FILE_OP_LOCKS */
	_Unlockfileatomic(str);
	return ((size * nelem - ns) / size);
	}
_STD_END

#endif /* _DLIB_FILE_DESCRIPTOR */

/*
 * Copyright (c) 1992-2002 by P.J. Plauger.  ALL RIGHTS RESERVED.
 * Consult your license regarding permissions and restrictions.
V3.12:0576 */
