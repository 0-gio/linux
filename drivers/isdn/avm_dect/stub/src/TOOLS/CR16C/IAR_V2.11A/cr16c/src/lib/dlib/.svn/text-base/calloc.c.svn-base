/* calloc function */
#include <stdlib.h>
#include <string.h>
#include "xxmemxfuncs.h"
#include <xinstantiate.h>
_STD_BEGIN

_INSTANTIATE(calloc);

#pragma language=extended

#define __HEAP_MEM_HELPER1__(M, I)                              \
void M *(M##_calloc)(M##_size_t nelem, M##_size_t size)         \
{	/* allocate a data object on the heap and clear it */   \
  const M##_size_t n = nelem * size;                            \
  char M * p = (char M *)M##_malloc(n);                         \
                                                                \
  if (p)                                                        \
    M##_memzero(p, n);                                          \
  return (p);                                                   \
}
__HEAP_MEMORY_LIST1__()
#undef __HEAP_MEM_HELPER1__

_STD_END

/*
 * Copyright (c) 1992-2002 by P.J. Plauger.  ALL RIGHTS RESERVED.
 * Consult your license regarding permissions and restrictions.
V3.12:0576 */
