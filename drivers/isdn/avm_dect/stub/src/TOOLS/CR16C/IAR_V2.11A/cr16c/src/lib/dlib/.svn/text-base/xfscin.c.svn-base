/* Scanf input function - FILE version */
/* Copyright (C) 2003 IAR Systems.  All rights reserved. */

#include "xstdio.h"
#include <yfuns.h>

#if _DLIB_FILE_DESCRIPTOR

_STD_BEGIN

int _FScin(void *str, int ch, int getfl)
{	/* get or put a character */
  return (getfl ? fgetc((FILE *)str)
          : ungetc(ch, (FILE *)str));
}

_STD_END

#endif /* _DLIB_FILE_DESCRIPTOR */
