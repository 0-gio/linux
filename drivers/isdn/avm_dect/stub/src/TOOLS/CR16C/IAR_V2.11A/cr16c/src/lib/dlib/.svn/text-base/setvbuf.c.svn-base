/* setvbuf function */
#include <stdlib.h>
#include "xstdio.h"
#include "yfuns.h"

#if _DLIB_FILE_DESCRIPTOR

_STD_BEGIN

#pragma required = __cstart_closeall
int (setvbuf)(FILE *str, char *abuf,
	int smode, size_t size)
	{	/* set up buffer for a stream */
	int mode;
	unsigned char *buf = (unsigned char *)abuf;

	mode = smode == _IOFBF ? 0
		: smode == _IOLBF ? _MLBF
		: smode == _IONBF ? _MNBF : -1;
	if (mode == -1)
		return (-1);

	_Lockfileatomic(str);
	if (str->_Mode & (_MREAD | _MWRITE))
		{	/* file operation has already occurred */
		_Unlockfileatomic(str);
		return (-1);
		}
	if (size == 0)
		buf = &str->_Cbuf, size = 1, mode = _MNBF;
	else if (INT_MAX < size)
		size = INT_MAX;
	if (buf)
		;
	else if ((buf = (unsigned char *)malloc(size)) == 0)
		{	/* can't allocate space */
		_Unlockfileatomic(str);
		return (-1);
		}
	else
		mode |= _MALBUF;
	if (str->_Mode & _MALBUF)
		free(str->_Buf), str->_Mode &= ~_MALBUF;
	str->_Mode = str->_Mode & ~(_MLBF | _MNBF) | mode;
	str->_Buf = buf;
	str->_Bend = buf + size;
	str->_Next = buf;
	str->_Rend = buf, str->_WRend = buf;
	str->_Wend = buf, str->_WWend = buf;
	_Unlockfileatomic(str);
	return (0);
	}
_STD_END

#endif /* _DLIB_FILE_DESCRIPTOR */

/*
 * Copyright (c) 1992-2002 by P.J. Plauger.  ALL RIGHTS RESERVED.
 * Consult your license regarding permissions and restrictions.
V3.12:0576 */
