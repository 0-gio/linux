#ifndef SYSDEFS_H
#define SYSDEFS_H

typedef signed char    	bit8;
typedef signed short   	bit16;
typedef signed int     	bit32;

typedef unsigned char  	bit8u;
typedef unsigned short 	bit16u;
typedef unsigned int   	bit32u;

typedef signed char     INT8;
typedef signed short   	INT16;
typedef signed int 		INT32;

typedef unsigned char  	UINT8;
typedef unsigned short 	UINT16;
typedef unsigned int   	UINT32;

typedef unsigned int   	size_t;

typedef unsigned char  	BOOL;
typedef unsigned char  	bool;

typedef unsigned char	byte;
typedef unsigned short	word;
typedef unsigned int	longword;
typedef unsigned char	octet;

typedef signed char    s1;
typedef signed short   s2;
typedef signed int     s4;

typedef unsigned char  u1;
typedef unsigned short u2;
typedef unsigned int   u4;

#ifndef FALSE
#define FALSE 	(1==2)
#endif

#ifndef TRUE
#define TRUE 	(1==1)
#endif

#ifndef NULL
#define NULL	((void *)0)
#endif

#ifndef EOF
#define EOF		(-1)
#endif		

#define MIN(x,y)	 	((x) < (y) ? (x) : (y))
#define MAX(x,y)     	((x) > (y) ? (x) : (y))
 
#define CR              0x0D
#define LF              0x0A

#endif
