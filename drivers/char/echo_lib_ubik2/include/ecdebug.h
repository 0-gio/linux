#ifndef DEBUG_H_INCLUDED
#define DEBUG_H_INCLUDED

/* platform specific debug mappings */

#include "config.h"

#if defined(VPE_LIB)
#include "string.h"
#include "debug.h"
#endif

#ifdef WIN32
#	include <stdio.h>
#	include "clock.h"
#endif


#ifdef DMT_AR7
	extern void sample_write(int idx, short *buf, unsigned smp_cnt);
	extern void DebugPrintf(const char *format, ...);
	static __inline int clock() { return 0; }
#endif

#ifdef __linux__
#	if defined(__KERNEL__) && defined(EC_MEASUREDELAY)
		static __inline int clock() { return 0; }
#	endif
#endif

#if defined(ECHO_TEST)
#	include <stdio.h>
#	include <string.h>
#endif


#if !defined(NDEBUG) || BUILD_SUPPORT_VERSION
#	if defined(__KERNEL__)
#		define EC_DBG( a ) printk a
#	elif defined C55_OR_VPE
#		define EC_DBG( a ) DebugPrintf a // only for debug versions of echolib
#	elif defined(ECHO_TEST)
#		define EC_DBG( a ) printf a
#	elif defined(WIN32)
#		define EC_DBG( a ) printf a
#	endif
#else
#	define EC_DBG( a )
#endif


#if !defined(NDEBUG)
#	define EC_ASSERT( exp )  if (exp)\
			{\
			}\
			else\
			{\
				EC_DBG(("%s(): asrt %s\n", __FUNCTION__, #exp ));\
			}
#	define PNT_FCT 	EC_DBG(("%s()\n", __FUNCTION__ ));
#else
#	define EC_ASSERT(exp)
#	define PNT_FCT
#endif


#if SM_OUTPUT
#	ifdef C55_OR_VPE
#		define CDS( l, s )					(const unsigned char *)s	// conditional string
#	else
#		define CDS( l, s )					(const unsigned char *)l	// conditional string
#	endif
//#	define CDS( a )				(const unsigned char *)""	// conditional string
#	define PRINT_SM_MARKER		AdSM_PrintMarker();
#	define EC_DBG_SM			EC_DBG
#	define EC_DBG_TMP			EC_DBG
//#	define EC_DBG_SME			EC_DBG
#	define EC_DBG_SME( a )
#else
#	define CDS( l, s )				(const unsigned char *)""	// conditional string
#	define PRINT_SM_MARKER
#	define EC_DBG_SM( a )
#	define EC_DBG_TMP( a )			
#	define EC_DBG_SME( a )
#endif


#endif

