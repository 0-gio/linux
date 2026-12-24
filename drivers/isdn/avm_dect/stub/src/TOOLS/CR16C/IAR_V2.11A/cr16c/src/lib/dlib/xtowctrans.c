/* _Towctrans function */
/* Copyright (C) 2003 IAR Systems.  All rights reserved. */
#include <yvals.h>
#include <wctype.h>
#include <xmtloc.h>
_STD_BEGIN

wint_t _Towctrans(wint_t wc, wctrans_t off)
{
  if (off == 0)
  {
    return towlower(wc);
  }
  else if (off == 1)
  {
    return towupper(wc);
  }
  else
  {
    /* See comment in "wctrans.c". */
    return wc;
  }
}

_STD_END
