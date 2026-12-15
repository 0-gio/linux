/* rewind function */
#include "xstdio.h"

#if _DLIB_FILE_DESCRIPTOR

_STD_BEGIN

void (rewind)(FILE *str)
	{	/* rewind stream */
	_Lockfileatomic(str);
	_Fspos(str, 0, 0L, SEEK_SET);
	str->_Mode &= ~_MERR;
	_Unlockfileatomic(str);
	}
_STD_END

#endif /* _DLIB_FILE_DESCRIPTOR */

/*
 * Copyright (c) 1992-2002 by P.J. Plauger.  ALL RIGHTS RESERVED.
 * Consult your license regarding permissions and restrictions.
V3.12:0576 */
