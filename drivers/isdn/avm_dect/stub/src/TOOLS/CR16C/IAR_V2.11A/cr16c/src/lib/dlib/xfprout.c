/* _Prout function */
#include "xstdio.h"

#if _DLIB_FILE_DESCRIPTOR

_STD_BEGIN

#if _DLIB_PRINTF_CHAR_BY_CHAR
void *_FProut(void *str, char c)
{	/* write to file */
  return (fputc(c, (FILE *)str) == c ? str : 0);
}
#else
void *_FProut(void *str, const char *buf, size_t n)
{	/* write to file */
  return (fwrite(buf, 1, n, (FILE *)str) == n ? str : 0);
}
#endif

_STD_END

#endif /* _DLIB_FILE_DESCRIPTOR */


/*
 * Copyright (c) 1992-2002 by P.J. Plauger.  ALL RIGHTS RESERVED.
 * Consult your license regarding permissions and restrictions.
V3.12:0576 */
