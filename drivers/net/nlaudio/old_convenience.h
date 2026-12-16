#ifndef _CONVENIENCE_H_
#define _CONVENIENCE_H_

/*
 * Convenience-Definitions to ease development, e.g. MAX, MIN, LEN, etc.
 *
 * Jens Braeuer, AVM GmbH, 2009
 */


#ifndef __KERNEL__
#include <stdio.h>
#include <stdlib.h>
#endif

#ifdef assert
#undef assert
#endif

#ifdef ENABLE_ASSERT
#ifdef __KERNEL__
#define assert(expr) do {					\
		if (!(expr)) {					\
			printk(KERN_ERR "%s:%d: ASSERT(%s)\n" ,	\
				__FUNCTION__, __LINE__, #expr);	\
		}						\
	} while(0)
#else /* __KERNEL__ */
#define assert(expr) do {					\
		if (!(expr)) {					\
			fprintf(stdout, "%s:%d: ASSERT(%s)\n" ,	\
				__FUNCTION__, __LINE__, #expr);	\
			fflush(NULL);				\
			abort();				\
		}						\
	} while(0)
#endif
#else
#define assert(expr) do {} while(0)
#endif	/* ENABLE_ASSERT */

#define LEN(x) (sizeof(x)/sizeof((x)[0]))
#define LENGTH(x) LEN(x)

#define MAX(a,b) ((a) > (b) ? (a) : (b))
#define MIN(a,b) ((a) < (b) ? (a) : (b))

/* Macro that may be usefull in some places */
#define ISCRNL(x) ('\n' == (x) || '\r' == (x))
#define ISDIGIT(x) ('0' <= (x) && (x) <= '9')
#define ISALPHA(x) (('a' <= (x) && (x) <= 'z') || ('A' <= (x) && (x) <= 'Z'))
#define ISADDITIONAL(x) ((x) == ':' || (x) == '_' || (x) == '-' || (x) == ':')
#define ISPRINTABLE(x) (('!' <= (x)) && ((x) <= '~'))

#endif /* _CONVENIENCE_H_ */
