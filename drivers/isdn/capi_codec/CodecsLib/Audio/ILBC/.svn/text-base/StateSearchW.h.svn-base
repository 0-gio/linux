   
   /******************************************************************
   
       iLBC Speech Coder ANSI-C Source Code
   
       StateSearchW.h     
   
       Copyright (C) The Internet Society (2004). 
       All Rights Reserved.
   
   ******************************************************************/
   
   #ifndef __iLBC_STATESEARCHW_H
   #define __iLBC_STATESEARCHW_H
   #include "iLBC_define.h"
  
   void SHLIB_LOCAL_SYMBOL AbsQuantW(
       iLBC_Enc_Inst_t *iLBCenc_inst,  
#if V_FLOAT_E                /* (i) Encoder instance */
       float *in,          /* (i) vector to encode */
       float *syntDenum,   /* (i) denominator of synthesis filter */
       float *weightDenum, /* (i) denominator of weighting filter */
	   int *out,           /* (o) vector of quantizer indexes */
#endif
#if V_INT_E
	   int	 *i_in,          /* (i) vector to encode */
       int	 *i_syntDenum,   /* (i) denominator of synthesis filter */
       int	 *i_weightDenum, /* (i) denominator of weighting filter */
       int   *i_out,           /* (o) vector of quantizer indexes */
#endif
       int state_first     /* (i) position of start state in the 
                                  80 vec */
   );
   
   void SHLIB_LOCAL_SYMBOL StateSearchW( 
       iLBC_Enc_Inst_t *iLBCenc_inst,  
#if V_FLOAT_E                           /* (i) Encoder instance */
       float *residual,/* (i) target residual vector */
       float *syntDenum,   /* (i) lpc synthesis filter */
       float *weightDenum, /* (i) weighting filter denuminator */
#endif
#if V_INT_E
	   int *i_residual,/* (i) target residual vector */
       int *i_syntDenum,   /* (i) lpc synthesis filter */
       int *i_weightDenum, /* (i) weighting filter denuminator */
#endif
	   int *idxForMax,     /* (o) quantizer index for maximum 
                                  amplitude */
       int *idxVec,    /* (o) vector of quantization indexes */
       int state_first     /* (i) position of start state in the 
                                   80 vec */
   );

   #endif
   
   
