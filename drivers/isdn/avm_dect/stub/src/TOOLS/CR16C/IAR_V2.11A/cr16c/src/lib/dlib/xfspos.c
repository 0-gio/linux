/* _Fspos function */
#include <errno.h>
#include "xstdio.h"
#include <yfuns.h>

#if _DLIB_FILE_DESCRIPTOR

_STD_BEGIN

int _Fspos(FILE *str, const fpos_t *ptr, long loff, int way)
	{	/* position a file */
	if (!(str->_Mode & (_MOPENR | _MOPENW)) || fflush(str))
		{	/* not-open or write error */
		errno = EFPOS;
		return (EOF);
		}
	if (ptr)
		loff += ptr->_Off;	/* fsetpos */
	if (way == SEEK_CUR && str->_Mode & _MREAD)
		loff -=
			_Nnl(str, str->_Rback,
				str ->_Back + sizeof (str->_Back))
			+_Nnl(str, str->_Next,
				str->_Rsave != 0 ? str->_Rsave : str->_Rend)
			+_Nnl(str, str->_Next, str->_WRend);
	if (way == SEEK_CUR && loff != 0 || way == SEEK_END
		|| way == SEEK_SET && loff != -1)
		loff = __lseek(str->_Handle, loff, way);
	if (loff == -1)
		{	/* request failed */
		errno = EFPOS;
		return (EOF);
		}
	else
		{	/* success */
		if (str->_Mode & (_MREAD | _MWRITE))
			{	/* empty buffer */
			str->_Next = str->_Buf;
			str->_Rend = str->_Buf, str->_WRend = str->_Buf;
			str->_Wend = str->_Buf, str->_WWend = str->_Buf;
			str->_Rback = str->_Back + sizeof (str->_Back);
			str->_WRback = str->_WBack
				+ sizeof (str->_WBack) / sizeof (wchar_t);
			str->_Rsave = 0;
			}
		if (ptr)
			str->_Wstate = ptr->_Wstate;
		str->_Mode &= ~(_MEOF | _MREAD | _MWRITE);
		return (0);
		}
	}
_STD_END

#endif /* _DLIB_FILE_DESCRIPTOR */

/*
 * Copyright (c) 1992-2002 by P.J. Plauger.  ALL RIGHTS RESERVED.
 * Consult your license regarding permissions and restrictions.
V3.12:0576 */
