/* Taken from xdtest.c, then exchanged F against T in all macros and
   further templified it. */

short FNAME(Dtest)(FTYPE px)
{       /* categorize *px */
  unsigned short *ps = (unsigned short *)&px;

  if ((ps[_X0] & _XMASK) == _XMAX << _XOFF)
    return (   (ps[_X0] & _XFRAC) != 0
#if !__NAN_HAS_HIGH_MANTISSA_BIT_SET__
            || ps[_X1] != 0 || ps[_X2] != 0 || ps[_X3] != 0
#endif
             ? _NANCODE : _INFCODE);
  else if (   (ps[_X0] & ~_XSIGN) != 0
#if __SUBNORMAL_FLOATING_POINTS__
           || ps[_X1] != 0 || ps[_X2] != 0 || ps[_X3] != 0
#endif
          )
    return (_FINITE);
  else
    return (0);
}
