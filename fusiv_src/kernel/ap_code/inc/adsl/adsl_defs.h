/**
 * Copyright (C) 2006-2014 Ikanos Communications.
 * 
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * version 2 as published by the Free Software Foundation.
 */

#ifndef __ADSL__
#define __ADSL__

/***** INCLUDES ADSL DEPENDS ON *****/

#include <sysconf.h>
#ifdef __ghs__
#include "ghsdefines.h"
#endif
#ifdef __GNUC__
//#include "defines.h"
#include <defines.h>
#endif

// RVRV+    Temporary until common usage NMAPI
#include <adsl/adsllib.h>


#ifndef __GNUC__
#pragma pack(4)
#endif
typedef struct adslmon
{
  UINT32  adslLineStatus;
  UINT32  adslMode;
  UINT32  adslDataRate;                 // Must be divided onto Up and Down
  UINT32  RTFirmwareVer;

  UINT32  esNECount15min;
  UINT32  esFECount15min;
  UINT32  esNECount1day;
  UINT32  esFECount1day;
  UINT32  esCount;

  UINT32  localCurAtten;
  UINT32  remoteCurAtten;
  UINT32  localCurSnr;
  UINT32  remoteCurSnr;

  UINT32  interleaveHEC;
  UINT32  fastpathHEC;
  UINT32  commonHEC;                    // Sum of previous 2 :interleaveHEC and fastpathHEC

  UINT16   status;                      /* 1 - successful 0 - unsuccessful */

  UINT32  pathtype;                     // 16 MS bits: downstream; 16 LS bits : upstream
  UINT32  adslMaxDataRate;              // 16 MS bits: downstream; 16 LS bits : upstream
  UINT32  numCRCErrors;

}
#ifdef __GNUC__
__attribute__ ((aligned(4)))
#endif
ADSLMON_t;

typedef ADSLMON_t  MC_ADSLMON_t;

#endif			                        // __ADSL__
