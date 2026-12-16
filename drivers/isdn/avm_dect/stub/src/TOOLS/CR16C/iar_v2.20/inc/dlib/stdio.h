/* stdio.h standard header */
#ifndef _STDIO
#define _STDIO

#ifndef _SYSTEM_BUILD
  #pragma system_include
#endif

#include <ycheck.h>
#include <yvals.h>
#include <ysizet.h>

_C_STD_BEGIN

                /* Module consistency. */
#pragma rtmodel="__dlib_file_descriptor",_STRINGIFY(_DLIB_FILE_DESCRIPTOR)

                /* macros */
#ifndef NULL
  #define NULL          _NULL
#endif /* NULL */

#if _DLIB_FILE_DESCRIPTOR
  typedef _Filet FILE;
#endif /* _DLIB_FILE_DESCRIPTOR */

#if __TAABI_PORTABILITY_INTERNAL_LEVEL
  #ifndef __TAABI_PORTABLE
    #define __TAABI_PORTABLE
  #endif

  #if _DLIB_FILE_DESCRIPTOR
    _C_LIB_DECL
    #pragma language=save
    #pragma language=extended
    extern _DLIB_DATA_ATTR FILE *__taabi_stdin, *__taabi_stdout, *__taabi_stderr;
    #pragma language=restore
    _END_C_LIB_DECL
    #define stdin          __taabi_stdin
    #define stdout         __taabi_stdout
    #define stderr         __taabi_stderr
  #endif /* _DLIB_FILE_DESCRIPTOR */

  #pragma language=save
  #pragma language=extended
  extern _DLIB_DATA_ATTR int const __taabi_IOFBF;
  extern _DLIB_DATA_ATTR int const __taabi_IOLBF;
  extern _DLIB_DATA_ATTR int const __taabi_IONBF;
  extern _DLIB_DATA_ATTR int const __taabi_BUFSIZ;
  extern _DLIB_DATA_ATTR int const __taabi_FOPEN_MAX;
  extern _DLIB_DATA_ATTR int const __taabi_TMP_MAX;
  extern _DLIB_DATA_ATTR int const __taabi_FILENAME_MAX;
  extern _DLIB_DATA_ATTR int const __taabi_L_tmpnam;
  #pragma language=restore
  #define _IOFBF          (__taabi_IOFBF)
  #define _IOLBF          (__taabi_IOLBF)
  #define _IONBF          (__taabi_IONBF)
  #define BUFSIZ          (__taabi_BUFSIZ)
  #define FOPEN_MAX       (__taabi_FOPEN_MAX)
  #define TMP_MAX         (__taabi_TMP_MAX)
  #define FILENAME_MAX    (__taabi_FILENAME_MAX)
  #define L_tmpnam        (__taabi_L_tmpnam)

#else /* __TAABI_PORTABILITY_INTERNAL_LEVEL */

  #if _DLIB_FILE_DESCRIPTOR
    _C_LIB_DECL
    #pragma language=save
    #pragma language=extended
    extern _DLIB_DATA_ATTR FILE __iar_Stdin, __iar_Stdout, __iar_Stderr;
    #pragma language=restore
    _END_C_LIB_DECL
    #define stdin           (&_CSTD __iar_Stdin)
    #define stdout          (&_CSTD __iar_Stdout)
    #define stderr          (&_CSTD __iar_Stderr)
  #endif /* _DLIB_FILE_DESCRIPTOR */

  #define _IOFBF          0
  #define _IOLBF          1
  #define _IONBF          2
  #define BUFSIZ          512
  #define FOPEN_MAX       8
  #define TMP_MAX         256
  #define FILENAME_MAX    260
  #define L_tmpnam        16

#endif /* __TAABI_PORTABILITY_INTERNAL_LEVEL */


#define EOF             (-1)
#define SEEK_SET        0
#define SEEK_CUR        1
#define SEEK_END        2


                /* type definitions */
typedef _Fpost fpos_t;

                /* printf and scanf pragma support */
#pragma language=save
#pragma language=extended

#ifdef _HAS_PRAGMA_PRINTF_ARGS
  #define __PRINTFPR _Pragma("__printf_args")
  #define __SCANFPR  _Pragma("__scanf_args")
#else
  #define __PRINTFPR
  #define __SCANFPR
#endif

#if _DLIB_FILE_DESCRIPTOR
  #ifndef _FD_TYPE
    #define _FD_TYPE      signed char
  #endif  /* _FD_TYPE */

                /* declarations */
  _C_LIB_DECL

  __INTRINSIC void clearerr(FILE *);
  __INTRINSIC int fclose(FILE *);
  __INTRINSIC int feof(FILE *);
  __INTRINSIC int ferror(FILE *);
  __INTRINSIC int fflush(FILE *);
  __INTRINSIC int fgetc(FILE *);
  __INTRINSIC int fgetpos(FILE *, fpos_t *);
  __INTRINSIC char * fgets(char *, int, FILE *);
  __INTRINSIC FILE * fopen(const char *, const char *);
  __PRINTFPR __INTRINSIC int fprintf(FILE *, const char *, ...);
  __INTRINSIC int fputc(int, FILE *);
  __INTRINSIC int fputs(const char *, FILE *);
  __INTRINSIC size_t fread(void *, size_t, size_t, FILE *);
  __INTRINSIC FILE * freopen(const char *, const char *, FILE *);
  __SCANFPR __INTRINSIC int fscanf(FILE *, const char *, ...);
  __INTRINSIC int fseek(FILE *, long, int);
  __INTRINSIC int fsetpos(FILE *, const fpos_t *);
  __INTRINSIC long ftell(FILE *);
  __INTRINSIC size_t fwrite(const void *, size_t, size_t, FILE *);
  __INTRINSIC void rewind(FILE *);
  __INTRINSIC void setbuf(FILE *, char *);
  __INTRINSIC int setvbuf(FILE *, char *, int, size_t);
  __INTRINSIC FILE * tmpfile(void);
  __INTRINSIC int ungetc(int, FILE *);
  __PRINTFPR __INTRINSIC int vfprintf(FILE *, const char *, __Va_list);
  #if _DLIB_ADD_C99_SYMBOLS
    __SCANFPR  __INTRINSIC int vfscanf(FILE *, const char *, __Va_list);
  #endif /* _DLIB_ADD_C99_SYMBOLS */

  #if _DLIB_ADD_EXTRA_SYMBOLS
    __INTRINSIC FILE * fdopen(_FD_TYPE, const char *);
    __INTRINSIC _FD_TYPE fileno(FILE *);
  #endif /* _DLIB_ADD_EXTRA_SYMBOLS */

  __INTRINSIC int getc(FILE *);
  __INTRINSIC int putc(int, FILE *);
  _END_C_LIB_DECL
#endif /* _DLIB_FILE_DESCRIPTOR */

_C_LIB_DECL
/* Corresponds to fgets(char *, int, stdin); */
__INTRINSIC char * __gets(char *, int);
__INTRINSIC char * gets(char *);
__INTRINSIC void perror(const char *);
__PRINTFPR __INTRINSIC int printf(const char *, ...);
__INTRINSIC int puts(const char *);
__INTRINSIC int remove(const char *);
__INTRINSIC int rename(const char *, const char *);
__SCANFPR  __INTRINSIC int scanf(const char *, ...);
__PRINTFPR __INTRINSIC int sprintf(char *, const char *, ...);
__SCANFPR  __INTRINSIC int sscanf(const char *, const char *, ...);
__INTRINSIC char * tmpnam(char *);
/* Corresponds to "ungetc(c, stdout)" */
__INTRINSIC int __ungetchar(int);
__PRINTFPR __INTRINSIC int vprintf(const char *, __Va_list);
#if _DLIB_ADD_C99_SYMBOLS
  __SCANFPR  __INTRINSIC int vscanf(const char *, __Va_list);
  __SCANFPR  __INTRINSIC int vsscanf(const char *, const char *, __Va_list);
#endif /* _DLIB_ADD_C99_SYMBOLS */
__PRINTFPR __INTRINSIC int vsprintf(char *, const char *, __Va_list);
/* Corresponds to fwrite(p, x, y, stdout); */
__INTRINSIC size_t __write_array(const void *, size_t, size_t);
#if _DLIB_ADD_C99_SYMBOLS
  __PRINTFPR __INTRINSIC int snprintf(char *, size_t, const char *, ...);
  __PRINTFPR __INTRINSIC int vsnprintf(char *, size_t, const char *, __Va_list);
#endif /* _DLIB_ADD_C99_SYMBOLS */

__INTRINSIC int getchar(void);
__INTRINSIC int putchar(int);

_END_C_LIB_DECL

#pragma language=restore

#if !(_MULTI_THREAD && _FILE_OP_LOCKS)
  #ifndef _NO_DEFINITIONS_IN_HEADER_FILES
    #if _DLIB_FILE_DESCRIPTOR
                /* inlines, for C and C++ */
      #pragma inline
      int (getc)(FILE *_Str)
      {
        return fgetc(_Str);
      }

      #pragma inline
      int (putc)(int _C, FILE *_Str)
      {
        return fputc(_C, _Str);
      }
    #endif

  #endif /* _NO_DEFINITIONS_IN_HEADER_FILES */
#endif /* !(_MULTI_THREAD && _FILE_OP_LOCKS) */
_C_STD_END
#endif /* _STDIO */

#if defined(_STD_USING) && defined(__cplusplus)
  using _CSTD fpos_t;
  using _CSTD clearerr; using _CSTD fclose; using _CSTD feof;
  using _CSTD ferror; using _CSTD fflush; using _CSTD fgetc;
  using _CSTD fgetpos; using _CSTD fgets; using _CSTD fopen;
  using _CSTD fprintf; using _CSTD fputc; using _CSTD fputs;
  using _CSTD fread; using _CSTD freopen; using _CSTD fscanf;
  using _CSTD fseek; using _CSTD fsetpos; using _CSTD ftell;
  using _CSTD fwrite; using _CSTD getc; using _CSTD getchar;
  using _CSTD gets; using _CSTD perror;
  using _CSTD putc; using _CSTD putchar;
  using _CSTD printf; using _CSTD puts; using _CSTD remove;
  using _CSTD rename; using _CSTD rewind; using _CSTD scanf;
  using _CSTD setbuf; using _CSTD setvbuf; using _CSTD sprintf;
  using _CSTD sscanf; using _CSTD tmpfile; using _CSTD tmpnam;
  using _CSTD ungetc; using _CSTD vfprintf; using _CSTD vprintf;
  using _CSTD vsprintf;
  #if _DLIB_ADD_EXTRA_SYMBOLS
    using _CSTD fdopen; using _CSTD fileno;
  #endif /* _DLIB_ADD_EXTRA_SYMBOLS */
  #if _DLIB_ADD_C99_SYMBOLS
    using _CSTD snprintf; using _CSTD vsnprintf;
    using _CSTD vscanf; using _CSTD vsscanf;
    using _CSTD vfscanf;
  #endif /* _DLIB_ADD_C99_SYMBOLS */


  #if _DLIB_FILE_DESCRIPTOR
    using _CSTD FILE;
  #endif
#endif /* defined(_STD_USING) && defined(__cplusplus) */

/*
 * Copyright (c) 1992-2002 by P.J. Plauger.  ALL RIGHTS RESERVED.
 * Consult your license regarding permissions and restrictions.
V3.12:0576 */
