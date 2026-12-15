   
   /******************************************************************
   
       iLBC Speech Coder ANSI-C Source Code
   
       LPC_decode.h     
   
       Copyright (C) The Internet Society (2004). 
       All Rights Reserved.
   
   ******************************************************************/
   
   #ifndef __iLBC_LPC_DECODE_H
   #define __iLBC_LPC_DECODE_H
#if V_FLOAT_D 
   void LSFinterpolate2a_dec( 
       float *a,           /* (o) lpc coefficients for a sub-frame */
       float *lsf1,    /* (i) first lsf coefficient vector */
       float *lsf2,    /* (i) second lsf coefficient vector */
       float coef,         /* (i) interpolation weight */
       int length          /* (i) length of lsf vectors */
   );
#endif

#ifdef V_FLOAT
   void SimplelsfDEQ( 
       float *lsfdeq,      /* (o) dequantized lsf coefficients */
       int *index,         /* (i) quantization index */
       int lpc_n           /* (i) number of LPCs */
   );
#endif

   void SHLIB_LOCAL_SYMBOL i_SimplelsfDEQ( 
       int *lsfdeq,        /* (o) dequantized lsf coefficients */
       int *index,         /* (i) quantization index */
       int lpc_n           /* (i) number of LPCs */
   );

#ifdef V_FLOAT
   void DecoderInterpolateLSF( 
       float *syntdenum,   /* (o) synthesis filter coefficients */
       float *weightdenum, /* (o) weighting denumerator 
                                  coefficients */
       float *lsfdeq,      /* (i) dequantized lsf coefficients */
       int length,         /* (i) length of lsf coefficient vector */
       iLBC_Dec_Inst_t *iLBCdec_inst 
                           /* (i) the decoder state structure */
   );
#endif

   void SHLIB_LOCAL_SYMBOL i_DecoderInterpolateLSF( 
       int *syntdenum,   /* (o) synthesis filter coefficients */
       int *weightdenum, /* (o) weighting denumerator 
                                  coefficients */
       int *lsfdeq,      /* (i) dequantized lsf coefficients */
       iLBC_Dec_Inst_t *iLBCdec_inst 
                           /* (i) the decoder state structure */
   );
   #endif
