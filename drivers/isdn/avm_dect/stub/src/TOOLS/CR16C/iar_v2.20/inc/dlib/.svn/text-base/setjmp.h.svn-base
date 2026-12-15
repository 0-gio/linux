/* setjmp.h standard header wrapper */
/* Copyright (C) 2005 IAR Systems.  All rights reserved. */

#ifndef _SETJMP
#define _SETJMP

#ifndef _SYSTEM_BUILD
  #pragma system_include
#endif

#include <ycheck.h>
#include <yvals.h>

_C_STD_BEGIN

#ifndef __JMP_BUF_ELEMENT_TYPE__
  #ifndef __JMP_BUF_NUM_ELEMENTS__
    #define __JMP_BUF_ELEMENT_TYPE__  char
    #ifndef __JMP_BUF__
      #define __JMP_BUF_NUM_ELEMENTS__  8
    #else
      #define __JMP_BUF_NUM_ELEMENTS__  __JMP_BUF__
    #endif
  #endif
#endif

/* Setup in what type we measure the size of __taabi_JMP_BUF_SIZE.
   Default is using the element type. */
#ifndef __JMP_BUF_ELEMENT_QUANTITY
  #define __JMP_BUF_ELEMENT_QUANTITY sizeof(__JMP_BUF_ELEMENT_TYPE__)
#endif

#if __TAABI_PORTABILITY_INTERNAL_LEVEL
  #ifndef __TAABI_PORTABLE
    #define __TAABI_PORTABLE
  #endif

  typedef __JMP_BUF_ELEMENT_TYPE__ jmp_buf[];

  #pragma language=save
  #pragma language=extended
  extern _DLIB_DATA_ATTR int const __taabi_JMP_BUF_SIZE;
  #pragma language=restore

#else /* __TAABI_PORTABILITY_INTERNAL_LEVEL */
        /* MULTIBYTE PROPERTIES */

  typedef __JMP_BUF_ELEMENT_TYPE__  jmp_buf[__JMP_BUF_NUM_ELEMENTS__];

  #if _DLIB_USE_RTMODEL_JMP_BUF_NUM_ELEMENTS
    #pragma rtmodel = "__dlib_jmp_buf_num_elements",\
                      _STRINGIFY(__JMP_BUF_NUM_ELEMENTS__)
  #endif

#endif /* __TAABI_PORTABILITY_INTERNAL_LEVEL */


_C_LIB_DECL
__INTRINSIC int setjmp (jmp_buf);
#pragma object_attribute = __noreturn
__INTRINSIC void longjmp(jmp_buf, int) _NO_RETURN;
_END_C_LIB_DECL
_C_STD_END

#ifdef _STD_USING
  using std::jmp_buf; using std::longjmp;
#endif /* _STD_USING */

#endif /* _SETJMP */

/*
 * Copyright (c) 1992-2002 by P.J. Plauger.  ALL RIGHTS RESERVED.
 * Consult your license regarding permissions and restrictions.
V3.12:0576 */
