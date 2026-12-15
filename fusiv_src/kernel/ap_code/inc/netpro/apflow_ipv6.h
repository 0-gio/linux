/**
 * Copyright (C) 2014 Ikanos Communications.
 * 
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * version 2 as published by the Free Software Foundation.
 */
#include <sysconf.h>
//#include "apconf.h"
//#include "apprehdr.h"   /* Format information for egress ports */
#if defined(IS_VX185) && IS_VX185
#include "vx185/apflow_ipv6_vx185.h"
#else
#include "vx180/apflow_ipv6_vx180.h"
#endif
