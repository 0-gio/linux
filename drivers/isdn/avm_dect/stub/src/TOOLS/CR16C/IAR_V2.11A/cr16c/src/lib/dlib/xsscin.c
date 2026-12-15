/* Scanf input function - string version */
/* Copyright (C) 2003 IAR Systems.  All rights reserved. */

#include "xstdio.h"
#include <yfuns.h>

_STD_BEGIN

int _SScin(void *str, int ch, int getfl)
{	/* get or put a character */
  char *s = *(char **)str;

  if (!getfl)
  {	/* back up a char */
    *(char **)str = s - 1;
    return (ch);
  }
  else if (*s == '\0')
    return (EOF);
  else
  {	/* deliver a char */
    *(char **)str = s + 1;
    return (*s);
  }
}

_STD_END
