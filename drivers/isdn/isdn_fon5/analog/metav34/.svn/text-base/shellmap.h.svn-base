/************************************************/
/*                  MetaModem                   */
/*    Copyright 1997,1998 MetaSoft, Co. Ltd.    */
/*             All rights reserved              */
/*                                              */
/* File: ShellMap.h                             */
/* Protocol: v34                                */
/* Author: Yuri Ratsin                          */
/* Comment: v34 shell mapper                    */
/*                                              */
/************************************************/

#ifndef __shellmap__
#define __shellmap__

#include "vxx_targ.h"

#ifndef _NoPack_
#pragma pack(push,8)
#endif

typedef int rings[8];

#define RINGS_MAX 18

typedef struct {
  unsigned _g2[2*(RINGS_MAX-1)+1];
  unsigned _g4[4*(RINGS_MAX-1)+1];
  card32   _z8[8*(RINGS_MAX-1)+1+1];
  int _z8_i_max;  /*maximal index for z8, valid after shell_map_init*/
  int _M;
  int _K;
} shell_map_ctx,*shell_map_ctx_ptr ;

int __fastcall shell_map_init(shell_map_ctx_ptr ctx, int m, int k);
 /*m - number of rings, k - number of bits, return != 0 - init error */
 /* in release version if m <= 18, and k <= 31 return value always 0 */ 
int __fastcall shell_map(shell_map_ctx_ptr ctx, /*unsigned*/card32 d8, rings v);
 /* d8 - 0 .. 2^k-1,  return != 0 - map error */
card32 __fastcall unshell_map(shell_map_ctx_ptr ctx, rings v);
 /* return - unshell result*/

#ifndef _NoPack_
#pragma pack(pop)
#endif

#endif
