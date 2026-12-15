/* setbuf function */
#include "xstdio.h"

#if _DLIB_FILE_DESCRIPTOR

_STD_BEGIN

void (setbuf)(FILE *str, char *buf)
	{	/* set up buffer for a stream */
	setvbuf(str, buf, buf ? _IOFBF : _IONBF, BUFSIZ);
	}
_STD_END

#endif /* _DLIB_FILE_DESCRIPTOR */

/*
 * Copyright (c) 1992-2002 by P.J. Plauger.  ALL RIGHTS RESERVED.
 * Consult your license regarding permissions and restrictions.
V3.12:0576 */
