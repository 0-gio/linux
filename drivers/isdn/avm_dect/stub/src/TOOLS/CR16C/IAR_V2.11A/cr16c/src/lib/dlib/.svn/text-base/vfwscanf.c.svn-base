/* vfwscanf function */
/* Copyright (C) 2003 IAR Systems.  All rights reserved. */

#include "xwstdio.h"

#if _DLIB_FILE_DESCRIPTOR

_STD_BEGIN

int (vfwscanf)(FILE * str, const wchar_t * fmt, va_list args)
{	/* read formatted from wide file using arg list */
  return _WScanf(&_WFScin, str, fmt, &args);
}

_STD_END

#endif /* _DLIB_FILE_DESCRIPTOR */
