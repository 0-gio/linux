/*                      - CTYPE.C -

    Support data structure for "ctype.h".

    $Revision: 1.3 $

    Copyright 1986 - 1999 IAR Systems. All rights reserved.
*/

#include "ctype.h"

#ifndef __8_BIT_ASCII_WANTED

const unsigned char _Small_Ctype[129] =
{
  0,     /* EOF */
  _C,     _C,     _C,     _C,     _C,     _C,     _C,     _C,
  _C,     _S|_C,  _S|_C,  _S|_C,  _S|_C,  _S|_C,  _C,     _C,
  _C,     _C,     _C,     _C,     _C,     _C,     _C,     _C,
  _C,     _C,     _C,     _C,     _C,     _C,     _C,     _C,
  _S|_B,  _P,     _P,     _P,     _P,     _P,     _P,     _P,
  _P,     _P,     _P,     _P,     _P,     _P,     _P,     _P,
  _N,     _N,     _N,     _N,     _N,     _N,     _N,     _N,
  _N,     _N,     _P,     _P,     _P,     _P,     _P,     _P,
  _P,     _U|_X,  _U|_X,  _U|_X,  _U|_X,  _U|_X,  _U|_X,  _U,
  _U,     _U,     _U,     _U,     _U,     _U,     _U,     _U,
  _U,     _U,     _U,     _U,     _U,     _U,     _U,     _U,
  _U,     _U,     _U,     _P,     _P,     _P,     _P,     _P,
  _P,     _L|_X,  _L|_X,  _L|_X,  _L|_X,  _L|_X,  _L|_X,  _L,
  _L,     _L,     _L,     _L,     _L,     _L,     _L,     _L,
  _L,     _L,     _L,     _L,     _L,     _L,     _L,     _L,
  _L,     _L,     _L,     _P,     _P,     _P,     _P,     _C,
};

#else

const unsigned char _Large_Ctype[257] =
{
  0,     /* EOF */
  _C,     _C,     _C,     _C,     _C,     _C,     _C,     _C,
  _C,     _S|_C,  _S|_C,  _S|_C,  _S|_C,  _S|_C,  _C,     _C,
  _C,     _C,     _C,     _C,     _C,     _C,     _C,     _C,
  _C,     _C,     _C,     _C,     _C,     _C,     _C,     _C,
  _S|_B,  _P,     _P,     _P,     _P,     _P,     _P,     _P,
  _P,     _P,     _P,     _P,     _P,     _P,     _P,     _P,
  _N,     _N,     _N,     _N,     _N,     _N,     _N,     _N,
  _N,     _N,     _P,     _P,     _P,     _P,     _P,     _P,
  _P,     _U|_X,  _U|_X,  _U|_X,  _U|_X,  _U|_X,  _U|_X,  _U,
  _U,     _U,     _U,     _U,     _U,     _U,     _U,     _U,
  _U,     _U,     _U,     _U,     _U,     _U,     _U,     _U,
  _U,     _U,     _U,     _P,     _P,     _P,     _P,     _P,
  _P,     _L|_X,  _L|_X,  _L|_X,  _L|_X,  _L|_X,  _L|_X,  _L,
  _L,     _L,     _L,     _L,     _L,     _L,     _L,     _L,
  _L,     _L,     _L,     _L,     _L,     _L,     _L,     _L,
  _L,     _L,     _L,     _P,     _P,     _P,     _P,     _C,
  0       /* Fill the rest with nulls */
};

#endif
