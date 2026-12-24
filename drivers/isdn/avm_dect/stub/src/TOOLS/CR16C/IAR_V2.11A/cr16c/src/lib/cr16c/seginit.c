/**************************************************
 * seginit.c
 *
 * Copyright 2001 IAR Systems. All rights reserved.
 *
 * $Revision: 1.5 $
 **************************************************/

#include <intrinsics.h>

#pragma language = extended

struct __segment_init_zero_entry
{
  unsigned long   mSize;
  void __data24 * mDest;
};


struct __segment_init_copy_entry
{
  unsigned long   mSize;
  void __data24 * mDest;
  void __data24 * mSrc;
};


void __segment_init_zero(struct __segment_init_zero_entry __data24 * start,
                         struct __segment_init_zero_entry __data24 * end)
{
  while (start != end)
  {
    __memset_generic(start->mDest, 0, start->mSize);

    ++start;
  }
}


void __segment_init_copy(struct __segment_init_copy_entry __data24 * start,
                         struct __segment_init_copy_entry __data24 * end)
{
  while (start != end)
  {
    __memcpy_generic(start->mDest, start->mSrc, start->mSize);

    ++start;
  }
}

