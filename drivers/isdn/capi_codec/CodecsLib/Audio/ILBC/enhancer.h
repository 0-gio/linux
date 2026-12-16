   
   /******************************************************************
   
       iLBC Speech Coder ANSI-C Source Code
   
       enhancer.h
   
       Copyright (C) The Internet Society (2004). 
       All Rights Reserved.
   
   ******************************************************************/
   
   #ifndef __ENHANCER_H
   #define __ENHANCER_H
   
   #include "iLBC_define.h"

#ifdef V_FLOAT
   float xCorrCoef( 
       float *target,      /* (i) first array */
       float *regressor,   /* (i) second array */
       int subl        /* (i) dimension arrays */
   );
#endif

   unsigned int SHLIB_LOCAL_SYMBOL i_xCorrCoef( 
       const int *target,      /* (i) first array */
       const int *regressor,   /* (i) second array */
       int subl        /* (i) dimension arrays */
   );

   int SHLIB_LOCAL_SYMBOL enhancerInterface(
#if V_FLOAT_D
	   float *out,         /* (o) the enhanced recidual signal */
       float *in,          /* (i) the recidual signal to enhance */
#endif
#if V_INT_D
	   int *i_out,         /* (o) the enhanced recidual signal */
       int *i_in,          /* (i) the recidual signal to enhance */
#endif
	   iLBC_Dec_Inst_t *iLBCdec_inst 
                           /* (i/o) the decoder state structure */
   );
   
   #endif
   
   
