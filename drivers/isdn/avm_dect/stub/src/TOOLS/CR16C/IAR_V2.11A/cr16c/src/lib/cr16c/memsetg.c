/*
 * memsetg.c
 *
 * $Id: memsetg.c 1.2 2002/11/07 13:43:41Z mats Patch $
 */

#include <intrinsics.h>

#pragma language = extended

void __data24 * __memset_generic(void __data24 * p, int value, long size)
{
  char __data24 * cp = p;

  while(size)
  {
    *cp++ = value;
    --size;
  }

  return p;
}
