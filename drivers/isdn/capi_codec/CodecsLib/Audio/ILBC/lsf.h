   
   /******************************************************************
   
       iLBC Speech Coder ANSI-C Source Code
   
       lsf.h             
   
       Copyright (C) The Internet Society (2004). 
       All Rights Reserved.
   
   ******************************************************************/
   
   #ifndef __iLBC_LSF_H
   #define __iLBC_LSF_H
   #include "iLBC_define.h"
   
   void SHLIB_LOCAL_SYMBOL i_a2lsf( 
       int *freq,/* (o) lsf coefficients */
       int *a    /* (i) lpc coefficients */
   );
#if V_FLOAT_E
   void a2lsf( 
       float *freq,/* (o) lsf coefficients */
       float *a    /* (i) lpc coefficients */
   );
#endif

   void SHLIB_LOCAL_SYMBOL i_lsf2a( 
       int *a_coef,  /* (o) lpc coefficients */
       int *lsf1,    /* (i) first lsf coefficient vector */
       int *lsf2,    /* (i) second lsf coefficient vector */
       int coef_a, /* (i) interpolation weight divident */
       int coef_b /* (i) interpolation weight divisor */
   );

#if V_FLOAT
   void lsf2a( 
       float *a_coef,  /* (o) lpc coefficients */
       float *freq     /* (i) lsf coefficients */
   );
#endif

#endif
   
   
