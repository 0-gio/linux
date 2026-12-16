   
   /******************************************************************
   
       iLBC Speech Coder ANSI-C Source Code
   
       LPCencode.h
   
       Copyright (C) The Internet Society (2004). 
       All Rights Reserved.
   
   ******************************************************************/
   
   #ifndef __iLBC_LPCENCOD_H
   #define __iLBC_LPCENCOD_H
	
   void SHLIB_LOCAL_SYMBOL LPCencode( 
#if V_FLOAT_E
	   float *syntdenum,   /* (i/o) synthesis filter coefficients before/after encoding */
       float *weightdenum, /* (i/o) weighting denumerator coefficients before/after encoding */
	   float *data,        /* (i) lsf coefficients to quantize */
#endif
#if V_INT_E
	   int *i_syntdenum,   /* (i/o) synthesis filter coefficients before/after encoding */
       int *i_weightdenum, /* (i/o) weighting denumerator coefficients before/after encoding */
#endif
       int *lsf_index,     /* (o) lsf quantization index */
       iLBC_Enc_Inst_t *iLBCenc_inst /* (i/o) the encoder state structure */
   );
   
   #endif
   
   
