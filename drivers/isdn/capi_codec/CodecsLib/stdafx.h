#ifdef _MSC_VER
#if _MSC_VER > 1000
#pragma once
#endif
#endif

#ifdef __KERNEL__
#else
#include <stdlib.h>
#ifdef WIN32
#include <assert.h>
#endif
#include <limits.h>
#endif

#define CTASSERT(cond)	typedef int _CTASSERT_t_[(cond) ? 1 : 0]
/* Use arraysize in WHTemplates.hpp whenever possible! */
#define	arraysize_(t)	(sizeof(t) / sizeof((t)[0]))

#ifdef _DEBUG
    #ifdef WIN32
        #define	NODEFAULT		assert(0)
        #define verify(f)		assert(f)
    #else
        #define	NODEFAULT		0
        #define verify(f)		(f)
    #endif
#else
    #ifdef _MSC_VER
        #if _MSC_VER >= 1000
            #define	NODEFAULT		__assume(0)
        #else
            #define	NODEFAULT		assert(0)
        #endif
    #else
        #define	NODEFAULT		0
    #endif
    #define verify(f)		((void)(f))
#endif

/*--- typedef enum { false = 0, true = 1 } bool; ---*/

#define INT16_MIN SHRT_MIN
#define INT16_MAX SHRT_MAX
#define INT32_MIN INT_MIN
#define INT32_MAX INT_MAX

#ifndef WIN32
#define __int16		short
#define __int32		int
#endif
