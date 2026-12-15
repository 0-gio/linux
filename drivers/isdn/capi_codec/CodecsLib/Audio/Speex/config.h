#ifndef CONFIG_H
#define CONFIG_H

#ifdef WIN32
#include "assert.h"
#define WIN32ASSERT( x ) assert( x )
#else
#define WIN32ASSERT( x ) 
#endif

#define FIXED_POINT

#ifdef FIXED_POINT
#	define ORIGINAL_COS				1
#	define REPLACED_BY_OPTIMIZATION	0
#	define CRITICAL_OPTIMIZATION	0
#else	
#	define ORIGINAL_COS				1
#	define REPLACED_BY_OPTIMIZATION	1
#	define CRITICAL_OPTIMIZATION	1
#endif

#define ACTIVATE_PREPROCESSOR		0

#define SPEEX_ENABLE_STEREO			0
#define SPEEX_ENABLE_ABR			0
#define SPEEX_ENABLE_VBR			0
#define SPEEX_ENABLE_VAD			0
#define SPEEX_ENABLE_DTX			0

#ifdef _DEBUG
#define _CRTDBG_MAP_ALLOC
#ifndef __KERNEL__
#include <stdlib.h>
#include <crtdbg.h>
#endif
#endif

#endif
