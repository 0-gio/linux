/************************************************/
/*                  MetaModem                   */
/*    Copyright 1997,1998 MetaSoft, Co. Ltd.    */
/*             All rights reserved              */
/*                                              */
/* File: CPU_spec.h                             */
/* Protocol: all                                */
/* Author: Vladimir Mints                       */
/* Comment: abstract CPU-specific service       */
/*  (empty - for int only versions)             */
/************************************************/

#ifndef __cpu_spec
#define __cpu_spec

#include "vxx_targ.h"

    /*CPU capabilities definition*/

typedef enum { UseAuto, UseInt, UseFPU, UseMMX } cpu_capabilities;

extern cpu_capabilities CpuUse; /*global cpu capabilities to be used*/
extern unsigned VmcpdVersion;   /*Win95 FPU support driver version*/

   /*FPU context switching*/
#ifndef _NoPack_
#pragma pack(push,8)
#endif

typedef struct {
  unsigned long  __Thr;
  unsigned long  _STR[64];
  unsigned long  __CR0;
} FpuContext, *FpuContextPointer;

#ifndef _NoPack_
#pragma pack(pop)
#endif

   /*** pure INT implementation ***/

#define SetCpuCapabilities(c) CpuUse= UseInt
#define SetMyFpuContext(FpuContextPointer)
#define RestoreOldFpuContext(FpuContextPointer)


#endif /*__cpu_spec*/
