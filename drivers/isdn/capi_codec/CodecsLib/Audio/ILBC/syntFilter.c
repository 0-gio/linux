   
   /******************************************************************
   
       iLBC Speech Coder ANSI-C Source Code
   
       syntFilter.c 
   
       Copyright (C) The Internet Society (2004). 
       All Rights Reserved.
   
   ******************************************************************/
   
   #include "basop.h"
   #include "iLBC_define.h"
   #include "intops.h"
   #include "syntFilter.h"
#if V_FLOAT_D
   #include <math.h>
#endif

   /*----------------------------------------------------------------*
    *  LP synthesis filter.
    *---------------------------------------------------------------*/
#if V_FLOAT_D       
   void syntFilter(
       float *Out,     /* (i/o) Signal to be filtered */
       float *a,       /* (i) LP parameters */
       int len,    /* (i) Length of signal */
       float *mem      /* (i/o) Filter state */
   ){
       int i, j;
       float *po, *pi, *pa, *pm;
   
       po=Out;
   
       /* Filter first part using memory from past */
   
       for (i=0; i<LPC_FILTERORDER; i++) {
           pi=&Out[i-1];
           pa=&a[1];
           pm=&mem[LPC_FILTERORDER-1];
           for (j=1; j<=i; j++) {
              *po-=(*pa++)*(*pi--);
           }
           for (j=i+1; j<LPC_FILTERORDER+1; j++) {
               *po-=(*pa++)*(*pm--);
           }
           po++;
       }
   
       /* Filter last part where the state is entierly in 
          the output vector */
       
       for (i=LPC_FILTERORDER; i<len; i++) {   
           pi=&Out[i-1];
           pa=&a[1];
           for (j=1; j<LPC_FILTERORDER+1; j++) {
               *po-=(*pa++)*(*pi--);
           }
           po++;
       }
   
       /* Update state vector */
   
       memcpy(mem, &Out[len-LPC_FILTERORDER], 
           LPC_FILTERORDER*sizeof(float));
   }
#endif   
   /*----------------------------------------------------------------*
    *  LP synthesis filter.
    *---------------------------------------------------------------*/
       
   void i_syntFilter(
       int *Out,     /* (i/o) Signal to be filtered */
       int *a,       /* (i) LP parameters */ // 1<<15-1
       int *mem      /* (i/o) Filter state */
   ){
       int i;
       int *po;
   
       po=Out;
   
       /* Filter first part using memory from past */
		
	   i=0;
       do {
#ifdef BASOP_MIPS_OPTIMIZE
           int hi;
           unsigned int lo;
#else
           int *pi, *pa;
#endif
           int *pm, j;
           pm=&mem[LPC_FILTERORDER-1];
#ifdef BASOP_MIPS_OPTIMIZE
           asm __volatile__ ("mthi $0");
           asm __volatile__ ("mtlo $0");
           for(j=1; j<=i; ++j)
               asm __volatile__ ("madd %0, %1" :: "r" (a[ j]), "r" (Out[i - j]));
           for(; j<LPC_FILTERORDER+1; ++j)
               asm __volatile__ ("madd %0, %1" :: "r" (a[ j]), "r" (*pm--));
           asm __volatile__ ("mflo %0" : "=r" (lo));
           asm __volatile__ ("mfhi %0" : "=r" (hi));
		   *po = i_CLIP_16(*po - ((hi << (32 - LSF_S_W)) | (lo >> LSF_S_W)));
           po++;
#else
           pi=&Out[i-1];
           pa=&a[1];
           for (j=1; j<=i; j++) {
			   *po-=((*pa)*(*pi))>>LSF_S_W;	
   			   pa++;
			   pi--;
           }
           for(; j<LPC_FILTERORDER+1; j++) {
			  *po-=((*pa)*(*pm))>>LSF_S_W;
			   pa++;
			   pm--;
		   }
		   *po=i_CLIP_16(*po);
           po++;
#endif
       }while((++i)<LPC_FILTERORDER);
   
       /* Filter last part where the state is entierly in 
          the output vector */
       
	   do {
#ifdef BASOP_MIPS_OPTIMIZE
           int hi;
           unsigned int lo;
           asm __volatile__ ("mthi $0");
           asm __volatile__ ("mtlo $0");
           asm __volatile__ ("madd %0, %1" :: "r" (a[ 1]), "r" (Out[i -1]));
           asm __volatile__ ("madd %0, %1" :: "r" (a[ 2]), "r" (Out[i -2]));
           asm __volatile__ ("madd %0, %1" :: "r" (a[ 3]), "r" (Out[i -3]));
           asm __volatile__ ("madd %0, %1" :: "r" (a[ 4]), "r" (Out[i -4]));
           asm __volatile__ ("madd %0, %1" :: "r" (a[ 5]), "r" (Out[i -5]));
           asm __volatile__ ("madd %0, %1" :: "r" (a[ 6]), "r" (Out[i -6]));
           asm __volatile__ ("madd %0, %1" :: "r" (a[ 7]), "r" (Out[i -7]));
           asm __volatile__ ("madd %0, %1" :: "r" (a[ 8]), "r" (Out[i -8]));
           asm __volatile__ ("madd %0, %1" :: "r" (a[ 9]), "r" (Out[i -9]));
           asm __volatile__ ("madd %0, %1" :: "r" (a[10]), "r" (Out[i-10]));
           asm __volatile__ ("mflo %0" : "=r" (lo));
           asm __volatile__ ("mfhi %0" : "=r" (hi));
		   *po = i_CLIP_16(*po - ((hi << (32 - LSF_S_W)) | (lo >> LSF_S_W)));
           po++;
#else
           int *pi, *pa;
           pi=&Out[i-1];
           pa=&a[1];
		   *po-=((*pa++)*(*pi--))>>LSF_S_W;
		   *po-=((*pa++)*(*pi--))>>LSF_S_W;
		   *po-=((*pa++)*(*pi--))>>LSF_S_W;
		   *po-=((*pa++)*(*pi--))>>LSF_S_W;
		   *po-=((*pa++)*(*pi--))>>LSF_S_W;
		   *po-=((*pa++)*(*pi--))>>LSF_S_W;
		   *po-=((*pa++)*(*pi--))>>LSF_S_W;
		   *po-=((*pa++)*(*pi--))>>LSF_S_W;
		   *po-=((*pa++)*(*pi--))>>LSF_S_W;
		   *po-=((*pa++)*(*pi--))>>LSF_S_W;
		   *po=i_CLIP_16(*po);
           po++;
#endif
       }while ((++i)<SUBL);
   
       /* Update state vector */
       memcpy(mem, &Out[SUBL-LPC_FILTERORDER], LPC_FILTERORDER*sizeof(int));
   }
