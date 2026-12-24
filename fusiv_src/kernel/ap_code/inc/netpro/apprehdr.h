/**
 * Copyright (C) 2006-2014 Ikanos Communications.
 * 
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * version 2 as published by the Free Software Foundation. 
 *
 * File name    : $RCSfile: apprehdr.h,v $
 * Info         : This describes the pre-header that exists at the start
 *                of each data buffer.
 */ 

#ifndef _APPREHDR_H_
#define _APPREHDR_H_

#include "apconf.h"
#if defined(IS_VX185) && (IS_VX185)
#include "vx185/apprehdr_vx185.h"
#else
#include "vx180/apprehdr_vx180.h"
#endif

#endif /* _APPREHDR_H_ */
