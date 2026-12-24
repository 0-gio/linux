#ifndef DEBUG_H_INCLUDED
#define DEBUG_H_INCLUDED

#ifdef WIN32

#include <stdio.h>
#define DebugPrintf printf
#include "clock.h"

#else /* WIN32 */

#ifdef VOIP_FPGA
  
#include "dprintf.h"
static __inline int clock() { return 0; }

#else /* VOIP_FPGA */

#ifdef __linux__

#define DebugPrintf printk
static __inline int clock() { return 0; }

#else

#include "debug.h"

#endif

#endif /* VOIP_FPGA */

#endif /* WIN32 */

#endif
