#include <sysconf.h>
//#include "apconf.h"
//#include "apprehdr.h"   /* Format information for egress ports */
#if defined(IS_VX185) && IS_VX185
#include "vx185/apflow_ipv6_vx185.h"
#else
#include "vx180/apflow_ipv6_vx180.h"
#endif
