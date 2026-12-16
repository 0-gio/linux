#ifndef TYPEDEF_H
#define TYPEDEF_H
/*
   ITU-T G.729A Speech Coder    ANSI-C Source Code
   Version 1.1    Last modified: September 1996

   Copyright (c) 1996,
   AT&T, France Telecom, NTT, Universite de Sherbrooke
   All rights reserved.
*/

/* WARNING: Make sure that the proper flags are defined for your system */

/*
   Types definitions
*/

#ifdef WIN32
    typedef signed char Word8;
    typedef unsigned char UWord8;
    typedef short Word16;
    typedef unsigned short UWord16;
    typedef int Word32;
    typedef int Flag;
    #define inline __inline
    #define restrict
    #define likely(x)	(x)
    #define unlikely(x)	(x)
    #define SHLIB_LOCAL_SYMBOL
#elif defined(MIPSEL)
    typedef signed char Word8;
    typedef unsigned char UWord8;
    typedef  long  int   Word32;
    typedef  short int   Word16;
    typedef  unsigned short int   UWord16;
    typedef  int Flag;

    #include <linux/compiler.h>
    #ifdef __KERNEL__
        #include <linux/types.h>
    #else
        #include <sys/cdefs.h>

        #define __inline
    #endif

    #define __int16 short 
    #define __int32 int
    #define __int64 long long
    #define restrict __restrict__
    #define SHLIB_LOCAL_SYMBOL __attribute__((visibility("hidden")))
#elif defined(__ARMEL__) || defined(__ARMEB__)
    typedef signed char Word8;
    typedef unsigned char UWord8;
    typedef  long  int   Word32;
    typedef  short int   Word16;
    typedef  unsigned short int   UWord16;
    typedef  int Flag;

    #ifdef __KERNEL__
        #include <linux/types.h>
    #else
        #include <sys/cdefs.h>

        #define __inline
    #endif

    #define __int16 short 
    #define __int32 int
    #define __int64 long long
    #define restrict __restrict__
    #define SHLIB_LOCAL_SYMBOL 
#elif defined(MIPSEB)
    typedef signed char Word8;
    typedef unsigned char UWord8;
    typedef  long  int   Word32;
    typedef  short int   Word16;
    typedef  unsigned short int   UWord16;
    typedef  int Flag;

    #include <linux/compiler.h>
    #ifdef __KERNEL__
        #include <linux/types.h>
    #else
        #include <sys/cdefs.h>

        #define __inline
    #endif

    #define __int16 short 
    #define __int32 int
    #define __int64 long long
    #define restrict __restrict__
    #define SHLIB_LOCAL_SYMBOL __attribute__((visibility("hidden")))
#else
    #error  COMPILER NOT TESTED typedef.h needs to be updated, see readme
#endif

#ifdef __KERNEL__
#include <linux/kernel.h>
#include <linux/slab.h>

#define malloc(a) kmalloc(a, GFP_ATOMIC)
#define free(a)	  kfree(a)
#endif

#endif /*TYPEDEF_G729A_H*/
