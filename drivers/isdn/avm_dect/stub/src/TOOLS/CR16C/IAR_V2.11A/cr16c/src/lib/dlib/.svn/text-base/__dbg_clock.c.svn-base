/* Low-level debugger interface to the "clock" function. */
/* Copyright (C) 2003 IAR Systems.  All rights reserved. */

#include "__dbg_.h"
#include "xtime.h"

#pragma cspy_support = basic
#pragma module_name = "?clock"

typedef struct __DebugClockParams
{
  clock_t result;
} __DebugClockParams;

clock_t (clock)(void)
{
  __DebugClockParams p;
  __DebugBreak(__DebugClock, &p);
  return p.result;
}
