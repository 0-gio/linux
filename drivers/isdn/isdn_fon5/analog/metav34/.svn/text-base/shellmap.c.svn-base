/************************************************/
/*                  MetaModem                   */
/*    Copyright 1997-1998 MetaSoft, Co. Ltd.    */
/*             All rights reserved              */
/*                                              */
/* File: ShellMap.c                             */
/* Protocol: v34                                */
/* Author: Yuri Ratsin                          */
/* Comment: v34 shell mapper                    */
/*                                              */
/************************************************/

#include "shellmap.h"

#if defined(SingleChannel)
unsigned g2[2*(RINGS_MAX-1)+1];
unsigned g4[4*(RINGS_MAX-1)+1];
unsigned z8[8*(RINGS_MAX-1)+1+1];
static int z8_i_max; /*maximal index for z8, valid after shell_map_init*/
static int M;
static int K;
#else
#define g2 ctx->_g2
#define g4 ctx->_g4
#define z8 ctx->_z8
#define z8_i_max ctx->_z8_i_max
#define M ctx->_M
#define K ctx->_K
#endif


/*m - number of rings, k - number of k bits*/
int __fastcall shell_map_init(shell_map_ctx_ptr ctx, int m, int k) {
  card32 m8[4*(RINGS_MAX-1)+1];
  int i,j;
  card32 emax;

  emax=(card32)1<<(card32)k;
  K=k;M=m;
  for (i=0;i<=2*(m-1);i++)
    if (i<m) g2[i]=(unsigned)(i+1); else g2[i]=g2[2*(m-1)-i];
  for (i=0;i<=2*(m-1);i++) {
    g4[i]=0;
    for (j=0; j<=i; j++) g4[i]+=(g2[j]*g2[i-j]);
  }
  for (i=2*m-1;i<=4*(m-1);i++) g4[i]=g4[4*(m-1)-i];
  z8_i_max=0;
  z8[0]= (card32)0;
  for (i=0;i<=4*(m-1);i++) {
    m8[i]=0; for (j=0; j<=i; j++) m8[i]+=(card32)(int_mul16(g4[j], g4[i-j]));
    z8[i+1]=z8[i]+m8[i];
    z8_i_max++;
    if (z8[i+1]>=emax) 
      return 0; /*enough*/
  }
  for (i=4*m-3;i<=8*(m-1);i++) {
    z8[i+1]=z8[i]+m8[8*(m-1)-i];
    z8_i_max++;
    if (z8[i+1]>=emax) 
      return 0; /*enough*/
  }
  return 0; /*remove warning*/
}/*shell_map_init*/


int __fastcall shell_map(shell_map_ctx_ptr ctx, card32 r0, rings mjk) {
  int A, B, C, D, E, F, G, H, /* r2, r3, */ r4, r5, step2;
  int Aavg, Aplus, M_1=M-1;
  int32 step, r1;

  A = 0;
  Aplus=z8_i_max;
  while ((Aplus-A)>1) {
    Aavg=(A+Aplus)>>1;
    if (z8[Aavg]<=r0) A=Aavg; else Aplus=Aavg;
  }

  r1 = (int32)(r0-z8[A]);
  B = A-4*(M_1); if (B<0) B=0;
  while(r1 >= (step=int_mul16(g4[B], g4[A-B]))) {
    r1 -= step;
    B++;
  }
 
  r4 = (int)(r1 % g4[B]);
  r5 = (int)(r1 / g4[B]);

  C = B - 2*(M_1); if (C<0) C=0;
  while(r4 >= (step2= (int)(g2[C]*g2[B-C]))) {
    r4 -= step2;
    C++;
  }

  D = A - B - 2*(M_1); if (D<0) D=0;
  while(r5 >= (step2= (int)(g2[D]*g2[A-B-D]))) {
    r5 -= step2;
    D++;
  }
  
  E = r4 % (int)g2[C];
  F = r4 / (int)g2[C];

  G = r5 % (int)g2[D];
  H = r5 / (int)g2[D];

  if(C < M) {
    mjk[0] = E;
    mjk[1] = C-mjk[0];
  } else {
    mjk[1] = M_1-E;
    mjk[0] = C-mjk[1];
  }

  if(B-C<M) {
    mjk[2] = F;
    mjk[3] = B-C-mjk[2];
  } else {
    mjk[3] = M_1-F;
    mjk[2] = B-C-mjk[3];
  }

  if(D<M) {
    mjk[4] = G;
    mjk[5] = D-mjk[4];
  } else {
    mjk[5] = M_1-G;
    mjk[4] = D-mjk[5];
  }

  if(A-B-D < M) {
    mjk[6] = H;
    mjk[7] = A-B-D-mjk[6];
  } else {
    mjk[7] = M_1-H;
    mjk[6] = A-B-D-mjk[7];
  }
  return 0;
}

card32 __fastcall unshell_map(shell_map_ctx_ptr ctx, rings mjk) {
  int   n21, n22, n23, n24;
  int   n41, n42;
  int32 n8;
  int   k,w41,w42,w8;
  int   M_1=M-1;
  int   mjk67=mjk[6]+mjk[7],
      mjk45=mjk[4]+mjk[5],
      mjk23=mjk[2]+mjk[3],
      mjk01=mjk[0]+mjk[1];

  if (mjk67 < M) n21 = mjk[6]; else n21 = M_1-mjk[7];
  if (mjk45 < M) n22 = mjk[4]; else n22 = M_1-mjk[5];
  if (mjk23 < M) n23 = mjk[2]; else n23 = M_1-mjk[3];
  if (mjk01 < M) n24 = mjk[0]; else n24 = M_1-mjk[1];

  n41 = 0;
  w41 = mjk45+mjk67;
  for(k = (w41<=2*(M_1)?0:w41-2*(M_1)); k < mjk45; k++)
    n41 += (int)(g2[k]*g2[w41-k]);
  n41 += (int)((unsigned)n21*g2[mjk45])+n22;

  n42 = 0;
  w42 = mjk01+mjk23;
  for(k = (w42<=2*(M_1)?0:w42-2*(M_1)); k < mjk01; k++)
    n42 += (int)(g2[k]*g2[w42-k]);
  n42+= (int)((unsigned)n23*g2[mjk01])+n24;

  n8 = (int32)0;
  w8 = w41+w42;
  for (k=(w8<=4*(M_1)?0:w8-4*(M_1));k<w42;k++)
    n8 += int_mul16(g4[k], g4[w8-k]);
  n8+= int_mul16(n41, g4[w42])+(int32)n42;

  return (z8[w8]+n8);
}
