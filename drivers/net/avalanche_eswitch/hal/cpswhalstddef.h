#ifndef _INC_ADAM2

#ifndef _CPSWHAL_STDDEF_H
#define _CPSWHAL_STDDEF_H

typedef char           bit8;
typedef short          bit16;
typedef int            bit32;

typedef unsigned char  bit8u;
typedef unsigned short bit16u;
typedef unsigned int   bit32u;

#endif

#ifndef _SIZE_T
#define _SIZE_T
typedef unsigned int   size_t;
#endif

#ifndef TRUE
#define TRUE (1==1)
#endif

#ifndef FALSE
#define FALSE (1==2)
#endif

#ifndef NULL
#define NULL 0
#endif

#endif
