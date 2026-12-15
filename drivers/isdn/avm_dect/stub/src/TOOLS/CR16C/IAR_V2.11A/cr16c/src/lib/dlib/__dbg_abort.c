/* Low-level debugger interface to the "abort" function. */
/* Copyright (C) 2003 IAR Systems.  All rights reserved. */

#include "__dbg_.h"
#include <stdlib.h>
#include <yfuns.h>

#pragma cspy_support = basic
#pragma module_name = "?abort"

void abort(void)
{
  /* Signal that system has been called */
  __DebugBreak(__DebugAbort, (void *) 0);
  __exit(EXIT_FAILURE);
}
