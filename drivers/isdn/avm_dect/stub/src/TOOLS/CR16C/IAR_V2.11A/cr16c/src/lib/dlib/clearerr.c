/* clearerr function */
#include "xstdio.h"

#if _DLIB_FILE_DESCRIPTOR

_STD_BEGIN

void (clearerr)(FILE *str)
	{	/* clear EOF and error indicators for a stream */
	_Lockfileatomic(str);
	if (str->_Mode & (_MOPENR | _MOPENW))
		str->_Mode &= ~(_MEOF | _MERR);
	_Unlockfileatomic(str);
	}
_STD_END

#endif /* _DLIB_FILE_DESCRIPTOR */

/*
 * Copyright (c) 1992-2002 by P.J. Plauger.  ALL RIGHTS RESERVED.
 * Consult your license regarding permissions and restrictions.
V3.12:0576 */
