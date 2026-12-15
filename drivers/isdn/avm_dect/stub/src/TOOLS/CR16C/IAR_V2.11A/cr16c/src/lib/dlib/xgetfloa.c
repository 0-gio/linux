/* _Getfloat function */
#include <yvals.h>
#if _DLIB_SCANF_SPECIFIER_FLOAT

#include <ctype.h>
#include <locale.h>
#include <stdlib.h>
#include <string.h>
#include "xmath.h"
#include "xstdio.h"
_STD_BEGIN

int _Getfloat(_Sft *px)
{       /* get a floating point value for _Scanf */
  char ac[_MAX_EXP_DIG + _MAX_SIG_DIG + 16], *p, seen;
  int ch, nsig;
  int pten;
  unsigned char base;

#if _DLIB_SCANF_WIDTH
  px->nget = 0 < px->width ? px->width : INT_MAX;
#else
  px->nget = INT_MAX;
#endif /* _DLIB_SCANF_WIDTH */
  p = ac, ch = GETN(px);
  pten = 0;
  if (ch == '+' || ch == '-')
    *p++ = ch, ch = GETN(px);
  base = 10;
  seen = 0;
  if (ch == '0')
  {       /* match possible prefix and strip it */
    ch = GETN(px);
    if (_LC(ch) != 'x')
      seen = 1;
    else
    {       /* copy over "0x" and look for A format */
      *p++ = '0';
      *p++ = 'x';
      ch = GETN(px);
      base = 16;
      seen = 0;
    }
  }
  else if (_LC(ch) == 'n')
  {       /* match "nan" */
    base = 0;
    *p++ = 'n', ch = GETN(px);
    if (_LC(ch) != 'a')
      UNGETN(px, ch);
    else
    {       /* seen "na" */
      *p++ = 'a', ch = GETN(px);
      if (_LC(ch) != 'n')
        UNGETN(px, ch);
      else if ((ch = GETN(px)) != '(')
      {       /* got "nan" not "nan(n-char-sequence)", quit */
        UNGETN(px, ch);
        *p++ = 'n';
        seen = 1;
      }
      else
      {       /* parse (n-char-sequence) */
        for (; isalnum(ch = GETN(px)) || ch == '_'; )
          ;
        if (ch != ')')
          UNGETN(px, ch);
        else
        {       /* got it, replace with "nan" */
          *p++ = 'n';
          seen = 1;
        }
      }
    }
  }
  else if (_LC(ch) == 'i')
  {       /* match "inf" */
    base = 0;
    *p++ = 'i', ch = GETN(px);
    if (_LC(ch) != 'n')
      UNGETN(px, ch);
    else
    {       /* seen "in" */
      *p++ = 'n', ch = GETN(px);
      if (_LC(ch) != 'f')
        UNGETN(px, ch);
      else if (_LC(ch = GETN(px)) != 'i')
      {       /* got "inf" not "infinity", quit */
        UNGETN(px, ch);
        *p++ = 'f';
        seen = 1;
      }
      else
      {       /* parse rest of "infinity" */
        if (   _LC(ch = GETN(px)) != 'n'
            || _LC(ch = GETN(px)) != 'i'
            || _LC(ch = GETN(px)) != 't'
            || _LC(ch = GETN(px)) != 'y')
          UNGETN(px, ch);
        else
        {       /* got it, replace with "inf" */
          *p++ = 'f';
          seen = 1;
        }
      }
    }
  }
  if (0 < base)
  {       /* match rest of hex or decimal field */
    for (; ch == '0'; seen = 1)
      ch = GETN(px);  /* strip leading zeros */
    if (seen)
      *p++ = '0';     /* put one back */
    for (nsig = 0; ch != EOF && chvalid(ch, base) != 0;
         ch = GETN(px), seen = 1)
      if (nsig < _MAX_SIG_DIG)
        *p++ = ch, ++nsig;
      else
        ++pten;
    if (ch == _LOCALE_DECIMAL_POINT)
      *p++ = ch, ch = GETN(px);
    if (nsig == 0)
    {       /* strip zeros after point */
      for (; ch == '0'; ch = GETN(px), seen = 1)
        --pten;
      if (pten < 0)
        *p++ = '0', ++pten;     /* put one back */
    }
    for (; ch != EOF && chvalid(ch, base) != 0; ch = GETN(px), seen = 1)
      if (nsig < _MAX_SIG_DIG)
        *p++ = ch, ++nsig;
    if (seen && (base == 10 && (_LC(ch) == 'e')
                 || base != 10 && (_LC(ch) == 'p')))
    {       /* parse exponent */
      *p++ = ch, ch = GETN(px);
      if (ch == '+' || ch == '-')
        *p++ = ch, ch = GETN(px);
      for (seen = 0; ch == '0'; ch = GETN(px), seen = 1)
        ;       /* strip leading exponent zeros */
      if (seen)
        *p++ = '0';     /* put one back */
      for (nsig = 0; isdigit(ch); ch = GETN(px), seen = 1)
        if (nsig < _MAX_EXP_DIG)
          *p++ = ch, ++nsig;
    }
    UNGETN(px, ch);
  }
  if (!seen)
    return (p == ac && ch == EOF ? EOF : 0);
  *p = '\0';
#if _DLIB_SCANF_ASSIGNMENT_SUPPRESSING
  if (!px->noconv)
#endif
  {       /* convert and store */
    long double ldval;

    if (base <= 10)
      ldval = _Stold(ac, 0, pten);
    else
    {       /* convert fraction and scale by hex exponent */
      ldval = _Stold(ac, 0, 0);
      _L_FNAME(Dscale)(_L_PTRCAST &ldval, pten * 4);
    }
    px->stored = 1;
#if _DLIB_SCANF_QUALIFIERS
    if (px->qual == 'l')
      *va_arg(px->ap, double *) = (double)ldval;
    else if (px->qual == 'L')
      *va_arg(px->ap, long double *) = (long double)ldval;
    else
#endif /* _DLIB_SCANF_QUALIFIERS */
      *va_arg(px->ap, float *) = ldval;
  }
  return (1);
}
_STD_END

#endif /* _DLIB_SCANF_SPECIFIER_FLOAT */

/*
 * Copyright (c) 1992-2002 by P.J. Plauger.  ALL RIGHTS RESERVED.
 * Consult your license regarding permissions and restrictions.
 V3.12:0576 */
