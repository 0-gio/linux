
#ifndef _debug_h_
#define _debug_h_
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#include "debug.h"

#if (! defined(NDEBUG)) && (! defined(__linux__))
#pragma warning(disable: 4100 4514)
#endif

enum _d3n_debug_level {
    DL_OFF,
    DL_ERR,
    DL_WARN,
    DL_INFO,
    DL_TRC
};


#endif /* #ifndef _debug_h_ */
