   
   /******************************************************************
   
       iLBC Speech Coder ANSI-C Source Code
   
       iLBC_decode.h    
   
       Copyright (C) The Internet Society (2004). 
       All Rights Reserved.
   
   ******************************************************************/
   
   #ifndef __iLBC_ILBCDECODE_H
   #define __iLBC_ILBCDECODE_H
   
   #include "iLBC_define.h"
	#include "typedef.h"   

   Word16 SHLIB_LOCAL_SYMBOL initDecode(                   /* (o) Number of decoded 
                                              samples */
       iLBC_Dec_Inst_t *iLBCdec_inst,  /* (i/o) Decoder instance */
       int mode,                       /* (i) frame size mode */
       int use_enhancer                /* (i) 1 to use enhancer
                                              0 to run without 
                                                enhancer */
   );
   
   void SHLIB_LOCAL_SYMBOL iLBC_decode( 
#if V_FLOAT_D
       float *decblock,            /* (o) decoded signal block */
#endif
#if V_INT_D
       short *i_decblock,            /* (o) decoded signal block */
#endif
       const unsigned char *bytes,           /* (i) encoded signal bits */
       iLBC_Dec_Inst_t *iLBCdec_inst,  /* (i/o) the decoder state 
                                                structure */
       int mode                    /* (i) 0: bad packet, PLC, 
                                              1: normal */
   );
   
   #endif
   
   
