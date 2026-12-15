   
   /******************************************************************
   
       iLBC Speech Coder ANSI-C Source Code
   
       anaFilter.c 
   
       Copyright (C) The Internet Society (2004). 
       All Rights Reserved.
   
   ******************************************************************/
   
   #include "basop.h"
   #include "iLBC_define.h"
	#include "intops.h"
   #include "anaFilter.h"
   
   /*----------------------------------------------------------------*
    *  LP analysis filter.
    *---------------------------------------------------------------*/
       
   void i_anaFilter(
       const int *In,  /* (i) Signal to be filtered Q15 */
       const int *a,   /* (i) LP parameters Q15 */
       int *Out, /* (o) Filtered signal Q15 */
       int *mem,  /* (i/o) Filter state */
	   int norm_e
   ){
       int i, j;
       int *po; 
	   int *pm;
       const int *pi, *pa;
   
       po = Out;
   
       /* Filter first part using memory from past */
       
	   i=0;
	   do { 
#ifdef BASOP_MIPS_OPTIMIZE
           int hi;
           unsigned int lo;
#else
           int o;
#endif
           pi = &In[i];
           pm = &mem[LPC_FILTERORDER-1];
           pa = a;
#ifdef BASOP_MIPS_OPTIMIZE
           asm __volatile__ ("mthi $0");
           asm __volatile__ ("mtlo $0");
           for (j=0; j<=i; j++)
               asm __volatile__ ("madd %0, %1" :: "r" (*pa++), "r" (*pi--));
           for (; j<LPC_FILTERORDER+1; j++)
               asm __volatile__ ("madd %0, %1" :: "r" (*pa++), "r" ((*pm--)>>norm_e));
           asm __volatile__ ("mflo %0" : "=r" (lo));
           asm __volatile__ ("mfhi %0" : "=r" (hi));
           *po++ = (hi << (32 - LSF_S_W)) | (lo >> LSF_S_W);
#else
           o = 0;
           for (j=0; j<=i; j++) {
			   o+=((*pa++)*(*pi--))>>LSF_S_W;
           }
           for (; j<LPC_FILTERORDER+1; j++) {
			   o+=((*pa++)*((*pm--)>>norm_e))>>LSF_S_W;
           }
           *po++ = o;
#endif
       }while ((++i)<LPC_FILTERORDER);
   
       /* Filter last part where the state is entierly 
          in the input vector */
   
       do {
#ifdef BASOP_MIPS_OPTIMIZE
           int hi;
           unsigned int lo;
#else
           int o;
#endif
           pi = &In[i];
#ifdef BASOP_MIPS_OPTIMIZE
           asm __volatile__ ("mthi $0");
           asm __volatile__ ("mtlo $0");
           asm __volatile__ ("madd %0, %1" :: "r" (a[ 0]), "r" (pi[- 0]));
           asm __volatile__ ("madd %0, %1" :: "r" (a[ 1]), "r" (pi[- 1]));
           asm __volatile__ ("madd %0, %1" :: "r" (a[ 2]), "r" (pi[- 2]));
           asm __volatile__ ("madd %0, %1" :: "r" (a[ 3]), "r" (pi[- 3]));
           asm __volatile__ ("madd %0, %1" :: "r" (a[ 4]), "r" (pi[- 4]));
           asm __volatile__ ("madd %0, %1" :: "r" (a[ 5]), "r" (pi[- 5]));
           asm __volatile__ ("madd %0, %1" :: "r" (a[ 6]), "r" (pi[- 6]));
           asm __volatile__ ("madd %0, %1" :: "r" (a[ 7]), "r" (pi[- 7]));
           asm __volatile__ ("madd %0, %1" :: "r" (a[ 8]), "r" (pi[- 8]));
           asm __volatile__ ("madd %0, %1" :: "r" (a[ 9]), "r" (pi[- 9]));
           asm __volatile__ ("madd %0, %1" :: "r" (a[10]), "r" (pi[-10]));
           asm __volatile__ ("mflo %0" : "=r" (lo));
           asm __volatile__ ("mfhi %0" : "=r" (hi));
           *po++ = i_CLIP_16((hi << (32 - LSF_S_W)) | (lo >> LSF_S_W));
#else
           o =(a[ 0]*(pi[- 0]))>>LSF_S_W;
           o+=(a[ 1]*(pi[- 1]))>>LSF_S_W;
           o+=(a[ 2]*(pi[- 2]))>>LSF_S_W;
           o+=(a[ 3]*(pi[- 3]))>>LSF_S_W;
           o+=(a[ 4]*(pi[- 4]))>>LSF_S_W;
           o+=(a[ 5]*(pi[- 5]))>>LSF_S_W;
           o+=(a[ 6]*(pi[- 6]))>>LSF_S_W;
           o+=(a[ 7]*(pi[- 7]))>>LSF_S_W;
           o+=(a[ 8]*(pi[- 8]))>>LSF_S_W;
           o+=(a[ 9]*(pi[- 9]))>>LSF_S_W;
           o+=(a[10]*(pi[-10]))>>LSF_S_W;
           *po++=i_CLIP_16(o);
#endif
       } while ((++i)<SUBL);

	   if (norm_e==0) 
			memcpy(mem, &In[SUBL-LPC_FILTERORDER], LPC_FILTERORDER*sizeof(int));
	   else {
		   i=0;
		   do {
					mem[i]=In[SUBL-LPC_FILTERORDER+i]<<norm_e;
		   }while((++i)<LPC_FILTERORDER);
	   }
   }
   
#if V_FLOAT_E   
   void anaFilter(
       float *In,  /* (i) Signal to be filtered */
       float *a,   /* (i) LP parameters */
       int len,/* (i) Length of signal */
       float *Out, /* (o) Filtered signal */
       float *mem  /* (i/o) Filter state */
   ){
       int i, j;
       float *po, *pi, *pm, *pa;
   
       po = Out;
   
       /* Filter first part using memory from past */
       
       for (i=0; i<LPC_FILTERORDER; i++) {
           pi = &In[i];
           pm = &mem[LPC_FILTERORDER-1];
           pa = a;
           *po=0.0;
           for (j=0; j<=i; j++) {
               *po+=(*pa++)*(*pi--);
           }
           for (j=i+1; j<LPC_FILTERORDER+1; j++) {
   
               *po+=(*pa++)*(*pm--);
           }
           po++;
       }
   
       /* Filter last part where the state is entierly 
          in the input vector */
   
       for (i=LPC_FILTERORDER; i<len; i++) {
           pi = &In[i];
           pa = a;
           *po=0.0;
           for (j=0; j<LPC_FILTERORDER+1; j++) {
               *po+=(*pa++)*(*pi--);
           }
           po++;
       }
   
       /* Update state vector */
   
       memcpy(mem, &In[len-LPC_FILTERORDER], LPC_FILTERORDER*sizeof(float));
   }
#endif   
   
