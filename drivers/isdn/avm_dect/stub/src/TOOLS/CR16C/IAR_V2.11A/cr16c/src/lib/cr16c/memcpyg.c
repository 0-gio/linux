/*
 * memcpyg.c
 *
 * $Id: memcpyg.c 1.2 2002/11/07 13:43:41Z mats Patch $
 */

#include <intrinsics.h>

#pragma language = extended

void __data24 * __memcpy_generic(void __data24 * d,
                                 void __data24 const * s,
                                 long size)
{
  char __data24 * cd = d;
  char __data24 const * cs = s;


  while(size)
  {
    *cd++ = *cs++;
    --size;
  }

  return d;
}
