/* ungetwc function */
#include "xwstdio.h"

#if _DLIB_FILE_DESCRIPTOR

_STD_BEGIN

wint_t (ungetwc)(wint_t c, FILE *str)
	{	/* push character back on wide stream */
	_Lockfileatomic(str);
	if (c == WEOF
		|| str->_WRback <= str->_WBack
		|| (str->_Mode & (_MOPENR | _MWRITE | _MBYTE))
			!= _MOPENR)
		c = WEOF;
	else
		{	/* pushback permitted, do it */
		str->_Mode = str->_Mode & ~_MEOF | (_MREAD | _MWIDE);
		*--str->_WRback = c;
		}
	_Unlockfileatomic(str);
	return (c);
	}
_STD_END

#endif /* _DLIB_FILE_DESCRIPTOR */

/*
 * Copyright (c) 1992-2002 by P.J. Plauger.  ALL RIGHTS RESERVED.
 * Consult your license regarding permissions and restrictions.
V3.12:0576 */
