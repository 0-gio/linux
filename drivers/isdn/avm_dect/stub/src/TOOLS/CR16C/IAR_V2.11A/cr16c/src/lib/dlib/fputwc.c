/* fputwc function */
#include <stdlib.h>
#include <string.h>
#include "xwstdio.h"

#if _DLIB_FILE_DESCRIPTOR

_STD_BEGIN

wint_t (fputwc)(wchar_t c, FILE *str)
	{	/* put a wchar_t to wide stream */
	int n;
        char * s;

	_Lockfileatomic(str);
	for (n = -1; n != 0; )
		{	/* loop until all chars put */
		char buf[MB_LEN_MAX];
		int m;

		if (str->_Next < str->_WWend)
			;
		else if (_WFwprep(str) < 0)
			{	/* noplace to write */
			_Unlockfileatomic(str);
			return (WEOF);
			}

		m = str->_WWend - str->_Next;
		if (m == 0)
			m = 1;	/* _WFwprep supplies at least one place if successful */

		if (0 < n)
			;	/* chars leftover from last pass */
		else if (MB_CUR_MAX <= m)
			if ((n = _Wctomb((char *)str->_Next, c, &str->_Wstate)) < 0)
				{	/* bad conversion */
				_Unlockfileatomic(str);
				return (WEOF);
				}
			else
				{	/* count delivered characters */
				str->_Next += n;
				break;
				}
		else if ((n = _Wctomb(s = buf, c, &str->_Wstate)) < 0)
			{	/* bad conversion */
			_Unlockfileatomic(str);
			return (WEOF);
			}

		if (n < m)	/* deliver leftover chars */
			m = n;
		memcpy(str->_Next, s, m);
		s += m, n -= m;
		str->_Next += m;
		}

	if (((str->_Mode & _MNBF) != 0
		|| (str->_Mode & _MLBF) != 0 && c == L'\n')
		&& fflush(str))
		{	/* write failed */
		_Unlockfileatomic(str);
		return (WEOF);
		}

 #if !_MULTI_THREAD || !_FILE_OP_LOCKS
	if ((str->_Mode & (_MNBF| _MLBF)) != 0)
		str->_WWend = str->_Next;	/* disable buffering */
 #endif /* !_MULTI_THREAD || !_FILE_OP_LOCKS */
	_Unlockfileatomic(str);
	return (c);
	}
_STD_END

#endif /* _DLIB_FILE_DESCRIPTOR */

/*
 * Copyright (c) 1992-2002 by P.J. Plauger.  ALL RIGHTS RESERVED.
 * Consult your license regarding permissions and restrictions.
V3.12:0576 */
