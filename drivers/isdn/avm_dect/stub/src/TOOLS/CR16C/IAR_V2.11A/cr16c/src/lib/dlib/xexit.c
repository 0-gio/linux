/*******************
 *
 * Copyright 1998-1999 IAR Systems. All rights reserved.
 *
 * $Revision: 1.3 $
 *
 * This is the default implementation of the _Exit function used by
 * the standard library.  Replace this with a system-specific
 * implementation.
 *
 ********************/

#include <stdlib.h>
#include <yfuns.h>

_STD_BEGIN

void _Exit(int status)
{
  __exit(status);
}

_STD_END

