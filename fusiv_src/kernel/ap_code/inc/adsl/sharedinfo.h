/**
 * Copyright (C) 2006-2014 Ikanos Communications.
 * 
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * version 2 as published by the Free Software Foundation.
 */

#ifndef SHARED_INFO_H__
#define SHARED_INFO_H__

#if defined(ADSL) && (ADSL)
#include "adsl/adsllibint.h"
#endif
#include "atmeng/atmlibint.h"

// Contains pointers to all shared data structures between CPE and WPE
// *** Attention ! All pointers of this structure has to be initialized to end of
//                 IPC_Init processing ( for Falcon) and offline ( for Explorer )
//                 It is one "ROOT" address which will contain address of this structure.
//                 CPE and WPE ( and SPE ) in the future could read from this "ROOT" address
//                 to find out location of this structure.
//
// *** Attention !  Until official solution "ROOT" address is 0xa0002ffc.
//
#define	ROOT_ADDRESS								0xa0002ffc

typedef struct ptrs2SharedData
{
	atmConfigGS	 *ptr2gAtmMIBConfig;
#if defined(ADSL) && (ADSL)
	adslInfoGS	 *ptr2gsAdslInfo;
#endif
	atmStatsGS   *ptr2AtmCounters;
//	atmOamRequestLS    *ptr2OAMRequest;
	unsigned long	ulReserve[61];
} sharedData_t;

#endif
