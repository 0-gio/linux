/************************************************/
/*                  MetaModem                   */
/*    Copyright 1997,1998 MetaSoft, Co. Ltd.    */
/*             All rights reserved              */
/*                                              */
/* File: fft.c                                  */
/* Protocol: v8,v22,v22bis,v32,v32bis,v34       */
/* Protocol: v27ter,v29,v17,v33                 */
/* Author: Andrew Zinchenko                     */
/* Comment: 80 points integer FFT               */
/* Comment: formally algorithm use 108 integer  */
/*          multiplications and 568 integer     */
/*          additions per one data frame (80    */
/*          samples)                            */
/*                                              */
/************************************************/

#include "fft.h"

/*Note. FFT80 will be used as int only*/

/*Start shuffle indexes*/
static int16 const ShfIndx1_80[]={
  0, 16, 32, 48, 64,  5, 21, 37, 53, 69, 10, 26, 42, 58, 74,
 15, 31, 47, 63, 79, 20, 36, 52, 68,  4, 25, 41, 57, 73,  9,
 30, 46, 62, 78, 14, 35, 51, 67,  3, 19, 40, 56, 72,  8, 24,
 45, 61, 77, 13, 29, 50, 66,  2, 18, 34, 55, 71,  7, 23, 39,
 60, 76, 12, 28, 44, 65,  1, 17, 33, 49, 70,  6, 22, 38, 54,
 75, 11, 27, 43, 59};

/* End shuffle indexes */
static int16 const ShfIndx2_80[]={
  0, 16, 32, 48, 64, 65,  1, 17, 33, 49, 50, 66,  2, 18, 34,
 35, 51, 67,  3, 19, 20, 36, 52, 68,  4,  5, 21, 37, 53, 69,
 70,  6, 22, 38, 54, 55, 71,  7, 23, 39, 40, 56, 72,  8, 24,
 25, 41, 57, 73,  9, 10, 26, 42, 58, 74, 75, 11, 27, 43, 59,
 60, 76, 12, 28, 44, 45, 61, 77, 13, 29, 30, 46, 62, 78, 14,
 15, 31, 47, 63, 79};


/* FFT factors */
static int16 const FFT80FctInt[]={
 1024,-1280,  572,  974, 1576, -372,  1024,-1280,  572,  974, 1576, -372,
 1024,-1280,  572,  974, 1576, -372,  1024,-1280,  572,  974, 1576, -372,
 1024,-1280,  572,  974, 1576, -372,   724, -905,  405,  689, 1114, -263,
  724, -905,  405,  689, 1114, -263,   392, -490,  219,  373,  603, -142,
 1338,-1672,  748, 1272, 2059, -486,  -554,  693, -310, -527, -853,  201,
 1024,-1280,  572,  974, 1576, -372,  1024,-1280,  572,  974, 1576, -372,
 1024,-1280,  572,  974, 1576, -372,  -724,  905, -405, -689,-1114,  263,
 -724,  905, -405, -689,-1114,  263,  -946, 1183, -529, -900,-1456,  344,
  554, -693,  310,  527,  853, -201, -1338, 1672, -748,-1272,-2059,  486};

/* Vinograd-5 start sum block.  Note: SIP - Shuffle index pointer */
static void __fastcall Vin5_S1Int(int32 *xRe, int32 *tRe, int SIP) {
 int32 t0,t1;
 int32 a0,a1,a2,a3,a4,a5;
 int32 x0,x1,x2,x3,x4;
 int16 const *i= ShfIndx1_80+SIP;
 int32 *src=xRe,*trg=tRe;
  x0= src[*i++]; x1= src[*i++]; x2= src[*i++]; x3= src[*i++]; x4= src[*i++];
  t0= x1+x4; t1= x2+x3; a4= x3-x2; a5= x1-x4; a1= t0+t1; a2= t0-t1; a3= a4+a5; a0= x0+a1;
  *trg++= a0; *trg++= a1; *trg++= a2; *trg++= a3; *trg++= a4; *trg++= a5;
}/*Vin5_S1Int*/

/* Vinograd-16 start sum block. */
static void __fastcall Vin16_S1Int(int32 *tRe, int32 *tIm, int real_not_complex, int D)  {
 int32 t0,t1,t2,t3,t4,t5,t6,t7,t8,t9,t10,t11,t12,t13,t14,t15,t16,t17,t18,t19,t20,t21;
 int32 a0,a1,a2,a3,a4,a5,a6,a7,a8,a9,a10,a11,a12,a13,a14,a15,a16,a17;
 int32 v0,v1,v2,v3,v4,v5,v6,v7,v8,v9,v10,v11,v12,v13,v14,v15;
 int cntr=2;
 int32 *src,*trg;
  if(real_not_complex) cntr=1;
  /*first step - real points calculation*/
  src=trg=tRe;
  while(cntr--) {
    v0=   *src;     v1=  *(src+=D); v2=  *(src+=D); v3=  *(src+=D); v4=  *(src+=D);
    v5=  *(src+=D); v6=  *(src+=D); v7=  *(src+=D); v8=  *(src+=D); v9=  *(src+=D);
    v10= *(src+=D); v11= *(src+=D); v12= *(src+=D); v13= *(src+=D); v14= *(src+=D);
    v15= *(src+=D);
    t0=  v0+v8;  t1=  v4+v12;  t2=  v2+v10;  t3=  v2-v10;  t4= v6+v14;   t5=  v6-v14;
    t6=  v1+v9;  t7=  v1-v9;   t8=  v3+v11;  t9=  v3-v11;  t10= v5+v13;  t11= v5-v13;
    t12= v7+v15; t13= v7-v15;  t14= t0+t1;   t15= t2+t4;   t16= t14+t15; t17= t6+t10;
    t18= t6-t10; t19= t8+t12;  t20= t8-t12;  t21= t17+t19; a16= t7+t13;  a8=  t7-t13;
    a17= t11+t9; a9=  t11-t9;  a0=  t16+t21; a1=  t16-t21; a2=  t14-t15; a3=  t0-t1;
    a4=  v0-v8;  a5=  t18-t20; a6=  t3-t5;   a7=  a8+a9;   a10= t19-t17; a11= t4-t2;
    a12= v12-v4; a13= t18+t20; a14= t3+t5;   a15= a16+a17;
    *trg= a0; *(trg+=D)= a1; *(trg+=D)= a2; *(trg+=D)= a3; *(trg+=D)= a4; *(trg+=D)= a5; 
    *(trg+=D)=  a6; *(trg+=D)=  a7; *(trg+=D)=  a8; *(trg+=D)=  a9; *(trg+=D)= a10;
    *(trg+=D)= a11; *(trg+=D)= a12; *(trg+=D)= a13; *(trg+=D)= a14; *(trg+=D) =a15;
    *(trg+=D)= a16; *(trg+=D)= a17; 
    /*if complex FFT - next step imaginary poins calculations*/
    src=trg=tIm;
  }/*while*/
}/*Vin16_S1Int*/

/* Vinograd-16 end sum block. */
static void __fastcall Vin16_S2Int(int32 *tRe, int32 *tIm, int real_not_complex, int D)  {
 int32 T0,T1,T2,T3,T4,T5,T6,T7,T8,T9,T10,T11,T12,T13,T14,T15,T16,T17,T18,T19;
 int32 b0,b1,b2,b3,b4,b5,b6,b7,b8,b9,b10,b11,b12,b13,b14,b15,b16,b17;
 int32 VRe[16],VIm[16],*pv1,*pv2;
 int cntr=2,i,flag=1;
 int32 *src;
  for(i=0; i<16; ++i) VRe[i]=VIm[i]=0;
  if(real_not_complex) cntr=1;
  /*first step - real points calculation*/
  src=tRe; pv1=VRe; pv2=VIm;
  while(cntr--) {
    b0=   *src;     b1=  *(src+=D); b2=  *(src+=D); b3=  *(src+=D); b4=  *(src+=D);
    b5=  *(src+=D); b6=  *(src+=D); b7=  *(src+=D); b8=  *(src+=D); b9=  *(src+=D);
    b10= *(src+=D); b11= *(src+=D); b12= *(src+=D); b13= *(src+=D); b14= *(src+=D);
    b15= *(src+=D); b16= *(src+=D); b17= *(src+=D);
    T0=  b3+b5;   T1=  b3-b5;   T2=  b11+b13; T3=  b13-b11; T4= b4+b6;    T5=  b4-b6;
    T6=  b8-b7;   T7=  b9-b7;   T8=  T4+T6;   T9=  T4-T6;   T10= T5+T7;   T11= T5-T7;
    T12= b12+b14; T13= b12-b14; T14= b15+b16; T15= b15-b17; T16= T12+T14; T17= T12-T14;
    T18= T13+T15; T19= T13-T15;    
    *(pv1++)+=  b0; *(pv1++)+= T8;  *(pv1++)+= T0; *(pv1++)+= T11; *(pv1++)+= b2;
    *(pv1++)+= T10; *(pv1++)+= T1;  *(pv1++)+= T9; *(pv1++)+= b1;  *(pv1++)+= T9;
    *(pv1++)+= T1;  *(pv1++)+= T10; *(pv1++)+= b2; *(pv1++)+= T11; *(pv1++)+= T0;
    *(pv1++)+= T8;
    if(flag)  {
      pv2++;
      *(pv2++)+= T16; *(pv2++)+= T2; *(pv2++)-= T19; *(pv2++)+= b10; *(pv2++)+= T18;
      *(pv2++)+= T3;  *(pv2++)-= T17;
      pv2++;
      *(pv2++)+= T17; *(pv2++)-= T3; *(pv2++)-= T18; *(pv2++)-= b10; *(pv2++)+= T19;
      *(pv2++)-= T2;  *(pv2++)-= T16;
    } else {
      pv2++;
      *(pv2++)-= T16; *(pv2++)-= T2; *(pv2++)+= T19; *(pv2++)-= b10; *(pv2++)-= T18;
      *(pv2++)-= T3;  *(pv2++)+= T17;
      pv2++;
      *(pv2++)-= T17; *(pv2++)+= T3; *(pv2++)+= T18; *(pv2++)+= b10; *(pv2++)-= T19;
      *(pv2++)+= T2;  *(pv2++)+= T16;
    }/*if*/
    /*if complex FFT - next step imaginary poins calculations*/
    src=tIm; pv1=VIm; pv2=VRe; flag=0;
  }/*while*/
  pv1=tRe; pv2=tIm;
  for(i=0; i<16; ++i) {
    *pv1= VRe[i]; *pv2= VIm[i]; pv1+= D; pv2+= D;
  }/*for*/
}/*Vin16_S2Int*/

/*Vinograd-9 end sum block. Note: SIP - Shuffle index pointer*/
/* Vinograd-5 end sum block.
   Note: SIP - Shuffle index pointer */
static void __fastcall Vin5_S2Int(int32 *xRe, int32 *xIm, int32 *tRe, int32 *tIm, 
                                  int SIP) {
 int32 T0,T1,T2,T3,T4;
 int32 b0,b1,b2,b3,b4,b5;
 int32 VRe[5],VIm[5],*pv1,*pv2;
 int cntr=2,i;
 int16 const *ip;
 int32 *src;
  for(i=0; i<5; ++i) VRe[i]=VIm[i]=0;
  /*first step - real points calculation*/
  src= tRe; pv1= VRe; pv2= VIm;
  while(cntr--) {
    b0= *src++; b1= *src++; b2= *src++; b3= *src++; b4= *src++; b5= *src++;
    T0= b0+b1; T1= b3-b4; T2= b3+b5; T3= T0+b2; T4= T0-b2;
    *(pv1++)+= b0; *(pv1++)+= T3; *(pv1++)+= T4; *(pv1++)+= T4; *(pv1++)+= T3;
    if(cntr)  {
      pv2++; *(pv2++)-= T1; *(pv2++)-= T2; *(pv2++)+= T2; *(pv2++)+= T1;
    } else {
      pv2++; *(pv2++)+= T1; *(pv2++)+= T2; *(pv2++)-= T2; *(pv2++)-= T1;
    }/*if*/
    /*next step imaginary poins calculations*/
    src= tIm; pv1= VIm; pv2= VRe;
  }/*while*/
  ip= ShfIndx2_80+SIP;
  for(i=0; i<5; ++i) {
    xRe[*ip]= frac_rnd(VRe[i],10);
    xIm[*ip]= frac_rnd(VIm[i],10); ip++;
  }/*for*/
}/*Vin5_S2Int*/

/* Fast Fourie Transform - 80 used nasted Vinograd algorithm */
void __fastcall FFT80int(int32 *xRe, int32 *xIm, int32 *tRe, int32 *tIm) {
  int32 *tpRe=tRe, *tpIm=tIm, v32;
  int16 const *fp;
  int cntr=16,SIP=0;
  /* 16xVinograd5_S1 */
  while (cntr--) {
    Vin5_S1Int(xRe,tpRe,SIP);
    SIP+= 5; tpRe+= 6; tpIm+= 6;
  }/*while*/
  /* 6xVinograd16_S1 */
  cntr= 6; tpRe= tRe; tpIm= tIm; 
  while (cntr--) Vin16_S1Int(tpRe++,tpIm++,1,6);
  /* Multiplications block */
  fp= FFT80FctInt; tpRe= tRe; cntr= 108;
  while (cntr--) { v32= int_mul32((*tpRe),(*fp++)); *tpRe++= v32;}
  /* 6xVinograd16_S2 */
  cntr= 6; tpRe= tRe; tpIm= tIm; 
  while (cntr--) Vin16_S2Int(tpRe++,tpIm++,1,6);
  /* 16xVinograd5_S2 */
  tpRe= tRe; tpIm= tIm; cntr= 16; SIP= 0;
  while (cntr--) {
    Vin5_S2Int(xRe,xIm,tpRe,tpIm,SIP);
    SIP+= 5; tpRe+= 6; tpIm+= 6;
  }/*while*/
}/*FFT80*/
