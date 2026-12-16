/* Low-level debugger interface to the "system" function. */
/* Copyright (C) 2003 IAR Systems.  All rights reserved. */

#include "__dbg_.h"
#include <stdlib.h>

#pragma cspy_support = basic
#pragma module_name = "?system"

int system(const char *command)
{
  /* Signal that system has been called */
  __DebugBreak(__DebugSystem, 0);

  return command ? -1 : 0;
}
