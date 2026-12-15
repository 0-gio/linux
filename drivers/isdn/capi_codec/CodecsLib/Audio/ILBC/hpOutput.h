   
   /******************************************************************
   
       iLBC Speech Coder ANSI-C Source Code
   
       hpOutput.h       
   
       Copyright (C) The Internet Society (2004). 
       All Rights Reserved.
   
   ******************************************************************/
   
   #ifndef __iLBC_HPOUTPUT_H
   #define __iLBC_HPOUTPUT_H
#if V_FLOAT_D   
   void hpOutput(
       float *In,  /* (i) vector to filter */
       int len,/* (i) length of vector to filter */
       float *Out, /* (o) the resulting filtered vector */
       float *mem  /* (i/o) the filter state */
   );
#endif 
   void SHLIB_LOCAL_SYMBOL i_hpOutput(
       int *In,  /* (i) vector to filter */
       iLBC_Dec_Inst_t *iLBCdec_inst,/* (i) Decoder instance */
		short *Out			/* (o) the resulting filtered vector */
   );

   #endif
   
   
