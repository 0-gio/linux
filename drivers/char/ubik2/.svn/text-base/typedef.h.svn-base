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
#elif defined(MIPSEL) || defined(MIPSEB)
    typedef signed char Word8;
    typedef unsigned char UWord8;
    typedef  long  int   Word32;
    typedef  short int   Word16;
    typedef  unsigned short int   UWord16;
    typedef  int Flag;
#if defined(MIPSEB)
#define BASOP_BIG_ENDIAN
#endif
    #ifdef __KERNEL__
        #include <linux/compiler.h>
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
#if defined(__ARMEB__)
#define BASOP_BIG_ENDIAN
#endif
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
#elif defined(MAINTEST)
    typedef signed char Word8;
    typedef unsigned char UWord8;
    typedef  long  int   Word32;
    typedef  short int   Word16;
    typedef  unsigned short int   UWord16;
#undef extern
#define extern
    typedef  int Flag;

    /*--- #include <sys/cdefs.h> ---*/
    #define __inline inline

    #define __int16 short 
    #define __int32 int
    #define __int64 long long
    #define restrict __restrict__
    #define SHLIB_LOCAL_SYMBOL 
#else
    #error  COMPILER NOT TESTED typedef.h needs to be updated, see readme
#endif

#ifndef __KERNEL__
#ifndef likely
#define likely(x)       __builtin_expect((x),1)
#define unlikely(x)     __builtin_expect((x),0)
#endif
#endif

#ifdef __KERNEL__
    #define malloc vmalloc
    #define free vfree
#endif

#ifdef BASOP_BIG_ENDIAN
typedef struct {
    __int16 h1, h0;
} ph;
typedef struct{
    Word8 b3, b2, b1, b0;
} qb;
#else
typedef struct{
    __int16 h0, h1;
} ph;
typedef struct{
    Word8 b0, b1, b2, b3;
} qb;
#endif

#endif /*TYPEDEF_G729A_H*/
