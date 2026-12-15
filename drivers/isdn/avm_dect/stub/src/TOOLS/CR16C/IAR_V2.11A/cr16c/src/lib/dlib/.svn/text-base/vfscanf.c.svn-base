/* vfscanf function */
/* Copyright (C) 2003 IAR Systems.  All rights reserved. */

#include "xstdio.h"

#if _DLIB_FILE_DESCRIPTOR

_STD_BEGIN

int (vfscanf)(FILE * str, const char * fmt, va_list args)
{	/* read formatted from file using arg list */
  return _Scanf(&_FScin, str, fmt, &args);
}

_STD_END

#endif /* _DLIB_FILE_DESCRIPTOR */
