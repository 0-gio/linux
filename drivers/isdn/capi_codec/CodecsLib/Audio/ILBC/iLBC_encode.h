   
   /******************************************************************
   
       iLBC Speech Coder ANSI-C Source Code
   
       iLBC_encode.h    
   
       Copyright (C) The Internet Society (2004). 
       All Rights Reserved.
   
   ******************************************************************/
   
   #ifndef __iLBC_ILBCENCODE_H
   #define __iLBC_ILBCENCODE_H
   
   #include "iLBC_define.h"
   #include "typedef.h"
   
   Word16 SHLIB_LOCAL_SYMBOL initEncode(                   /* (o) Number of bytes 
                                              encoded */
       iLBC_Enc_Inst_t *iLBCenc_inst,  /* (i/o) Encoder instance */
       int mode                    /* (i) frame size mode */
   );
   
   void SHLIB_LOCAL_SYMBOL iLBC_encode(
       unsigned char *bytes,           /* (o) encoded data bits iLBC */
#if V_FLOAT_E
	  float *block,					 /* (o) speech vector to encode */
#endif
#if V_INT_E
	  Word16 *i_block,					 /* (o) speech vector to encode */
#endif
      iLBC_Enc_Inst_t *iLBCenc_inst   /* (i/o) the general encoder 
                                              state */
   );
   
   #endif
   


