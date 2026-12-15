   
   /******************************************************************
   
       iLBC Speech Coder ANSI-C Source Code
   
       anaFilter.h
   
       Copyright (C) The Internet Society (2004). 
       All Rights Reserved.
   
   ******************************************************************/
   
   #ifndef __iLBC_ANAFILTER_H
   #define __iLBC_ANAFILTER_H
   
   void SHLIB_LOCAL_SYMBOL i_anaFilter(
       const int *In,  /* (i) Signal to be filtered */
       const int *a,   /* (i) LP parameters */
       int *Out, /* (o) Filtered signal */
       int *mem,  /* (i/o) Filter state */
	   int norm_e
   );

#if V_FLOAT
   void anaFilter(
       float *In,  /* (i) Signal to be filtered */
       float *a,   /* (i) LP parameters */
       int len,/* (i) Length of signal */
       float *Out, /* (o) Filtered signal */
       float *mem  /* (i/o) Filter state */
   );
#endif

   #endif
