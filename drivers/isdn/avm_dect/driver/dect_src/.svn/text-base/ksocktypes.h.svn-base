#ifndef _KSOCKTYPES_H_ /* avoid multiple inclusion */
#define _KSOCKTYPES_H_

/* --------------------------------------------------------------- */

#ifndef NULL
#define NULL  0
#endif

/* --------------------------------------------------------------- */

#ifndef BOOL
typedef int             BOOL;
#ifndef BOOLEAN
#define BOOLEAN BOOL
#endif

#ifndef TRUE
#define TRUE      1
#endif
#ifndef FALSE
#define FALSE     0
#endif
#endif

/* --------------------------------------------------------------- */

#ifndef VOID
typedef void            VOID;
#endif
#ifndef PVOID
typedef VOID            *PVOID;
#endif
#ifndef HANDLE
typedef PVOID           HANDLE;
#endif

#ifndef DWORD
   typedef unsigned long DWORD;
#endif
#ifndef WORD
   typedef unsigned short WORD;
#endif
#ifndef BYTE
   typedef unsigned char BYTE;
#endif
#ifndef ULONG
typedef unsigned long   ULONG;
#endif
#ifndef USHORT
typedef unsigned short  USHORT;
#endif
#ifndef UCHAR
typedef unsigned char   UCHAR;
#endif
#ifndef LONG
typedef long            LONG;
#endif
#ifndef SHORT
typedef short           SHORT;
#endif
#ifndef CHAR
typedef char            CHAR;
#endif

#ifndef PDWORD
typedef DWORD           *PDWORD;
#endif
#ifndef PWORD
typedef WORD            *PWORD;
#endif
#ifndef PBYTE
typedef BYTE            *PBYTE;
#endif
#ifndef PULONG
typedef ULONG           *PULONG;
#endif
#ifndef PUSHORT
typedef USHORT          *PUSHORT;
#endif
#ifndef PUCHAR
typedef UCHAR           *PUCHAR;
#endif
#ifndef PCHAR
typedef char            *PCHAR;
#endif
#ifndef PSTR
typedef PCHAR           PSTR;
#endif

/* --------------------------------------------------------------- */

typedef float           REAL32;  /* 4  byte */
typedef double          REAL64;  /* 8  byte */
typedef long double     REAL80;  /* 10 byte */

typedef double          REAL;

/* --------------------------------------------------------------- */

typedef DWORD           FLAGS, *PFLAGS;

#define SET_FLAGS(p,f)          (*(PFLAGS)(p)  |=  (f))
#define CLEAR_FLAGS(p,f)        (*(PFLAGS)(p)  &= ~(f))
#define TEST_FLAG(p,f)          (*(PFLAGS)(p)  &   (f))

/* --------------------------------------------------------------- */

#ifndef MAKEWORD
#define MAKEWORD(a, b)      ((WORD)(((BYTE)(a)) | ((WORD)((BYTE)(b))) << 8))
#endif
#ifndef MAKELONG
#define MAKELONG(a, b)      ((LONG)(((WORD)(a)) | ((DWORD)((WORD)(b))) << 16))
#endif
#ifndef LOWORD
#define LOWORD(l)           ((WORD)(l))
#endif
#ifndef HIWORD
#define HIWORD(l)           ((WORD)(((DWORD)(l) >> 16) & 0xFFFF))
#endif
#ifndef LOBYTE
#define LOBYTE(w)           ((BYTE)(w))
#endif
#ifndef HIBYTE
#define HIBYTE(w)           ((BYTE)(((WORD)(w) >> 8) & 0xFF))
#endif
#ifndef LONIBBLE
#define LONIBBLE(b)         (b & 0x0F)
#endif
#ifndef HINIBBLE
#define HINIBBLE(b)         ((b>>4) & 0x0F)
#endif

#define BCD2ASCII(n)           ((n >= 0x0A) ? n+'A'-0x0A : n+'0')
#define ASCII2BCD(n)           ((n >= 'A')  ? n-'A'+0x0A : n-'0')

#endif /* _KSOCKTYPES_H_ */
