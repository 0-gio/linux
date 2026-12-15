   
   /******************************************************************
   
       iLBC Speech Coder ANSI-C Source Code
   
       filter.c 
   
       Copyright (C) The Internet Society (2004). 
       All Rights Reserved.
   
   ******************************************************************/
   
   
   #include "basop.h"
   #include "iLBC_filter.h"
   #include "intops.h"	
	#include "constants.h"
#if V_FLOAT
   #include <math.h>
#endif

static const int i_lpFilt_coefsTbl[FILTERORDER_DS]={	// 1<<13-1
		-546,	  1024,	  2594,
		3392,	  2594,	  1024,
		-546
	};

   /*----------------------------------------------------------------*
    *  all-pole filter
    *---------------------------------------------------------------*/
#if V_FLOAT   
   void AllPoleFilter(
       float *InOut,   /* (i/o) on entrance InOut[-orderCoef] to 
                              InOut[-1] contain the state of the 
                              filter (delayed samples). InOut[0] to 
                              InOut[lengthInOut-1] contain the filter
                              input, on en exit InOut[-orderCoef] to
                              InOut[-1] is unchanged and InOut[0] to
                              InOut[lengthInOut-1] contain filtered 
                              samples */
       float *Coef,/* (i) filter coefficients, Coef[0] is assumed 
                              to be 1.0 */
       int lengthInOut,/* (i) number of input/output samples */
       int orderCoef   /* (i) number of filter coefficients */
   ){  
       int n,k;
       
       for(n=0;n<lengthInOut;n++){
           for(k=1;k<=orderCoef;k++){
               *InOut -= Coef[k]*InOut[-k];
           }
           InOut++;
       }
   }
#endif

   void i_AllPoleFilter(
       int *InOut,		/* (i/o) on entrance InOut[-orderCoef] to 
                              InOut[-1] contain the state of the 
                              filter (delayed samples). InOut[0] to 
                              InOut[lengthInOut-1] contain the filter
                              input, on en exit InOut[-orderCoef] to
                              InOut[-1] is unchanged and InOut[0] to
                              InOut[lengthInOut-1] contain filtered 
                              samples */
       const int *Coef, /* (i) filter coefficients, Coef[0] is assumed 
                              to be 1.0 */
       int lengthInOut	/* (i) number of input/output samples */
   ){  
       int n=0;
	   do{
           int x;
#ifdef BASOP_MIPS_OPTIMIZE
           int hi;
           unsigned int lo;
           asm __volatile__ ("mthi $0");
           asm __volatile__ ("mtlo $0");
           asm __volatile__ ("madd %0, %1" :: "r" (Coef[ 1]), "r" (InOut[ -1]));
           asm __volatile__ ("madd %0, %1" :: "r" (Coef[ 2]), "r" (InOut[ -2]));
           asm __volatile__ ("madd %0, %1" :: "r" (Coef[ 3]), "r" (InOut[ -3]));
           asm __volatile__ ("madd %0, %1" :: "r" (Coef[ 4]), "r" (InOut[ -4]));
           asm __volatile__ ("madd %0, %1" :: "r" (Coef[ 5]), "r" (InOut[ -5]));
           asm __volatile__ ("madd %0, %1" :: "r" (Coef[ 6]), "r" (InOut[ -6]));
           asm __volatile__ ("madd %0, %1" :: "r" (Coef[ 7]), "r" (InOut[ -7]));
           asm __volatile__ ("madd %0, %1" :: "r" (Coef[ 8]), "r" (InOut[ -8]));
           asm __volatile__ ("madd %0, %1" :: "r" (Coef[ 9]), "r" (InOut[ -9]));
           asm __volatile__ ("madd %0, %1" :: "r" (Coef[10]), "r" (InOut[-10]));
           asm __volatile__ ("mflo %0" : "=r" (lo));
           asm __volatile__ ("mfhi %0" : "=r" (hi));
           x = (hi << (32 - LSF_S_W)) | (lo >> LSF_S_W);
#else
           x  = (Coef[ 1]*InOut[ -1]) >> LSF_S_W;
           x += (Coef[ 2]*InOut[ -2]) >> LSF_S_W;
           x += (Coef[ 3]*InOut[ -3]) >> LSF_S_W;
           x += (Coef[ 4]*InOut[ -4]) >> LSF_S_W;
           x += (Coef[ 5]*InOut[ -5]) >> LSF_S_W;
           x += (Coef[ 6]*InOut[ -6]) >> LSF_S_W;
           x += (Coef[ 7]*InOut[ -7]) >> LSF_S_W;
           x += (Coef[ 8]*InOut[ -8]) >> LSF_S_W;
           x += (Coef[ 9]*InOut[ -9]) >> LSF_S_W;
           x += (Coef[10]*InOut[-10]) >> LSF_S_W;
#endif
           *InOut = i_CLIP_16(*InOut - x);
		   InOut++;
       }while((++n)<lengthInOut);
   }

   /*----------------------------------------------------------------*
    *  all-zero filter                         
    *---------------------------------------------------------------*/
 #if V_FLOAT  
   void AllZeroFilter(
       float *In,      /* (i) In[0] to In[lengthInOut-1] contain 
                              filter input samples */
       float *Coef,/* (i) filter coefficients (Coef[0] is assumed 
                              to be 1.0) */
       int lengthInOut,/* (i) number of input/output samples */
       int orderCoef,  /* (i) number of filter coefficients */
       float *Out      /* (i/o) on entrance Out[-orderCoef] to Out[-1]
                              contain the filter state, on exit Out[0]
                              to Out[lengthInOut-1] contain filtered
                              samples */
   ){  
       int n,k;
       
       for(n=0;n<lengthInOut;n++){
           *Out = Coef[0]*In[0];
           for(k=1;k<=orderCoef;k++){
               *Out += Coef[k]*In[-k];
           }   
           Out++;
           In++;
       }
   }
#endif

   /*----------------------------------------------------------------*
    *  pole-zero filter
    *---------------------------------------------------------------*/
#if V_FLOAT   
   void ZeroPoleFilter(
       float *In,      /* (i) In[0] to In[lengthInOut-1] contain 
                              filter input samples In[-orderCoef] to 
                              In[-1] contain state of all-zero 
                              section */
       float *ZeroCoef,/* (i) filter coefficients for all-zero 
                              section (ZeroCoef[0] is assumed to 
                              be 1.0) */
       float *PoleCoef,/* (i) filter coefficients for all-pole section
                              (ZeroCoef[0] is assumed to be 1.0) */
       int lengthInOut,/* (i) number of input/output samples */
       int orderCoef,  /* (i) number of filter coefficients */
       float *Out      /* (i/o) on entrance Out[-orderCoef] to Out[-1]
                              contain state of all-pole section. On 
                              exit Out[0] to Out[lengthInOut-1] 
                              contain filtered samples */
   ){
       AllZeroFilter(In,ZeroCoef,lengthInOut,orderCoef,Out);
       AllPoleFilter(Out,PoleCoef,lengthInOut,orderCoef);
   }
#endif
   /*----------------------------------------------------------------*
    *  pole-zero filter
    *---------------------------------------------------------------*/
   
   void i_ZeroPoleFilter(
       int *In,			/* (i) In[0] to In[lengthInOut-1] contain 
                              filter input samples In[-orderCoef] to 
                              In[-1] contain state of all-zero 
                              section */
       int *ZeroCoef,	/* (i) filter coefficients for all-zero 
                              section (ZeroCoef[0] is assumed to 
                              be 1.0) */
       int *PoleCoef,	/* (i) filter coefficients for all-pole section
                              (ZeroCoef[0] is assumed to be 1.0) */
       int lengthInOut,	/* (i) number of input/output samples */
       int *Out			/* (i/o) on entrance Out[-orderCoef] to Out[-1]
                              contain state of all-pole section. On 
                              exit Out[0] to Out[lengthInOut-1] 
                              contain filtered samples */

   ){
       int n = 0;
       do {
#ifdef BASOP_MIPS_OPTIMIZE
           int hi;
           unsigned int lo;
           asm __volatile__ ("mthi $0");
           asm __volatile__ ("mtlo $0");
           asm __volatile__ ("madd %0, %1" :: "r" (ZeroCoef[ 0]), "r" (In[  0]));
           asm __volatile__ ("madd %0, %1" :: "r" (ZeroCoef[ 1]), "r" (In[ -1]));
           asm __volatile__ ("madd %0, %1" :: "r" (ZeroCoef[ 2]), "r" (In[ -2]));
           asm __volatile__ ("madd %0, %1" :: "r" (ZeroCoef[ 3]), "r" (In[ -3]));
           asm __volatile__ ("madd %0, %1" :: "r" (ZeroCoef[ 4]), "r" (In[ -4]));
           asm __volatile__ ("madd %0, %1" :: "r" (ZeroCoef[ 5]), "r" (In[ -5]));
           asm __volatile__ ("madd %0, %1" :: "r" (ZeroCoef[ 6]), "r" (In[ -6]));
           asm __volatile__ ("madd %0, %1" :: "r" (ZeroCoef[ 7]), "r" (In[ -7]));
           asm __volatile__ ("madd %0, %1" :: "r" (ZeroCoef[ 8]), "r" (In[ -8]));
           asm __volatile__ ("madd %0, %1" :: "r" (ZeroCoef[ 9]), "r" (In[ -9]));
           asm __volatile__ ("madd %0, %1" :: "r" (ZeroCoef[10]), "r" (In[-10]));
           asm __volatile__ ("msub %0, %1" :: "r" (PoleCoef[ 1]), "r" (Out[ -1]));
           asm __volatile__ ("msub %0, %1" :: "r" (PoleCoef[ 2]), "r" (Out[ -2]));
           asm __volatile__ ("msub %0, %1" :: "r" (PoleCoef[ 3]), "r" (Out[ -3]));
           asm __volatile__ ("msub %0, %1" :: "r" (PoleCoef[ 4]), "r" (Out[ -4]));
           asm __volatile__ ("msub %0, %1" :: "r" (PoleCoef[ 5]), "r" (Out[ -5]));
           asm __volatile__ ("msub %0, %1" :: "r" (PoleCoef[ 6]), "r" (Out[ -6]));
           asm __volatile__ ("msub %0, %1" :: "r" (PoleCoef[ 7]), "r" (Out[ -7]));
           asm __volatile__ ("msub %0, %1" :: "r" (PoleCoef[ 8]), "r" (Out[ -8]));
           asm __volatile__ ("msub %0, %1" :: "r" (PoleCoef[ 9]), "r" (Out[ -9]));
           asm __volatile__ ("msub %0, %1" :: "r" (PoleCoef[10]), "r" (Out[-10]));
           asm __volatile__ ("MFLO %0" : "=r" (lo));
           asm __volatile__ ("MFHI %0" : "=r" (hi));
           *Out = i_CLIP_16((hi << (32 - LSF_S_W)) | (lo >> LSF_S_W));
#else
           int x;
           x  = (ZeroCoef[ 0]*In[  0])>>LSF_S_W;
		   x += (ZeroCoef[ 1]*In[ -1])>>LSF_S_W;		// todo overflow
		   x += (ZeroCoef[ 2]*In[ -2])>>LSF_S_W;		// todo overflow
		   x += (ZeroCoef[ 3]*In[ -3])>>LSF_S_W;		// todo overflow
		   x += (ZeroCoef[ 4]*In[ -4])>>LSF_S_W;		// todo overflow
		   x += (ZeroCoef[ 5]*In[ -5])>>LSF_S_W;		// todo overflow
		   x += (ZeroCoef[ 6]*In[ -6])>>LSF_S_W;		// todo overflow
		   x += (ZeroCoef[ 7]*In[ -7])>>LSF_S_W;		// todo overflow
		   x += (ZeroCoef[ 8]*In[ -8])>>LSF_S_W;		// todo overflow
		   x += (ZeroCoef[ 9]*In[ -9])>>LSF_S_W;		// todo overflow
		   x += (ZeroCoef[10]*In[-10])>>LSF_S_W;		// todo overflow
           x -= (PoleCoef[ 1]*Out[ -1]) >> LSF_S_W;
           x -= (PoleCoef[ 2]*Out[ -2]) >> LSF_S_W;
           x -= (PoleCoef[ 3]*Out[ -3]) >> LSF_S_W;
           x -= (PoleCoef[ 4]*Out[ -4]) >> LSF_S_W;
           x -= (PoleCoef[ 5]*Out[ -5]) >> LSF_S_W;
           x -= (PoleCoef[ 6]*Out[ -6]) >> LSF_S_W;
           x -= (PoleCoef[ 7]*Out[ -7]) >> LSF_S_W;
           x -= (PoleCoef[ 8]*Out[ -8]) >> LSF_S_W;
           x -= (PoleCoef[ 9]*Out[ -9]) >> LSF_S_W;
           x -= (PoleCoef[10]*Out[-10]) >> LSF_S_W;
           *Out = i_CLIP_16(x);
#endif

           Out++;
           In++;
       }while(++n < lengthInOut);
   }

   /*----------------------------------------------------------------*
    * downsample (LP filter and decimation)
    *---------------------------------------------------------------*/
#if V_FLOAT   
   void DownSample (
       float  *In,     /* (i) input samples */
       const float  *Coef,   /* (i) filter coefficients */
       int lengthIn,   /* (i) number of input samples */ 
       float  *state,  /* (i) filter state */
       float  *Out     /* (o) downsampled output */
   ){
       float   o;
       float *Out_ptr = Out;
       float  *In_ptr, *state_ptr;
       const float *Coef_ptr;
       int i, j, stop;
   
       /* LP filter and decimate at the same time */
   
       for (i = DELAY_DS; i < lengthIn; i+=FACTOR_DS)
       {
           Coef_ptr = &Coef[0];
           In_ptr = &In[i];
           state_ptr = &state[FILTERORDER_DS-2];   
   
           o = (float)0.0;
           
           stop = (i < FILTERORDER_DS) ? i + 1 : FILTERORDER_DS;
   
           for (j = 0; j < stop; j++) 
           {
               o += *Coef_ptr++ * (*In_ptr--);
           }
           for (j = i + 1; j < FILTERORDER_DS; j++) 
           {
               o += *Coef_ptr++ * (*state_ptr--);
           }
   
           *Out_ptr++ = o;
       }
   
       /* Get the last part (use zeros as input for the future) */
   
       for (i=(lengthIn+FACTOR_DS); i<(lengthIn+DELAY_DS); 
               i+=FACTOR_DS) {
   
           o=(float)0.0;
           
           if (i<lengthIn) {
               Coef_ptr = &Coef[0];
               In_ptr = &In[i];
               for (j=0; j<FILTERORDER_DS; j++) {
                       o += *Coef_ptr++ * (*Out_ptr--);
               }
           } else {
               Coef_ptr = &Coef[i-lengthIn];
               In_ptr = &In[lengthIn-1];
               for (j=0; j<FILTERORDER_DS-(i-lengthIn); j++) {
                       o += *Coef_ptr++ * (*In_ptr--);
               }
           }
           *Out_ptr++ = o;
       }
   }
#endif   
   
   void i_DownSample (
       int  *In,     /* (i) input samples */
       int lengthIn,   /* (i) number of input samples */ 
       int  *state,  /* (i) filter state */
	   int *norm_d,
       int  *Out     /* (o) downsampled output */
   ){
       int   o;
       const int *Coef_ptr;
       int *In_ptr;
       int *state_ptr;
       int i, j, stop;
	   int norm=norm_d[0];

       for(i=1; i<4; ++i)
			if (norm<norm_d[i])
				norm=norm_d[i];
	   norm+=LSF_S_QUANT;

#ifdef WIN32
       for(i = 0; i < lengthIn; ++i)
           assert(L_abs(In[i]) <= 79000);   /* Kein Overflow vor ">> norm" */
#endif

       /* LP filter and decimate at the same time */

       for (i = DELAY_DS; i < lengthIn; i+=FACTOR_DS)
       {
           Coef_ptr = &i_lpFilt_coefsTbl[0];
           In_ptr = &In[i];
           state_ptr = &state[FILTERORDER_DS-2];

           stop = (i < FILTERORDER_DS) ? i + 1 : FILTERORDER_DS;

           j=0;
           o=0;
		   do {
		      o += *Coef_ptr++ * (*In_ptr--);
           } while((++j) < stop);
           for (j = i + 1; j < FILTERORDER_DS; j++) 
           {
               o += *Coef_ptr++ * (*state_ptr--);
           }

           *Out++ = o >> norm;
       }

       /* Get the last part (use zeros as input for the future) */           
#ifdef WIN32
        assert(i_lpFilt_coefsTbl[FACTOR_DS  ] == i_lpFilt_coefsTbl[FACTOR_DS+2]);
#endif
        o  = i_lpFilt_coefsTbl[FACTOR_DS] * (In[lengthIn-1] + In[lengthIn-3]);
        o += i_lpFilt_coefsTbl[FACTOR_DS+1] * In[lengthIn-2];
        o += i_lpFilt_coefsTbl[FACTOR_DS+3] * In[lengthIn-4];
        o += i_lpFilt_coefsTbl[FACTOR_DS+4] * In[lengthIn-5];
        *Out = o >> norm;
   }
