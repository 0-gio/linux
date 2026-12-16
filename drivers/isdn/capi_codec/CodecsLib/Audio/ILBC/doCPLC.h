   
   /******************************************************************
   
       iLBC Speech Coder ANSI-C Source Code
   
       doCPLC.h
   
       Copyright (C) The Internet Society (2004). 
       All Rights Reserved.
   
   ******************************************************************/
   
   #ifndef __iLBC_DOLPC_H
   #define __iLBC_DOLPC_H
   #include "iLBC_define.h"

   void SHLIB_LOCAL_SYMBOL doThePLC(
#if V_FLOAT_D
	   float *PLCresidual, /* (o) concealed residual */ 
       float *PLClpc,      /* (o) concealed LP parameters */  
       float *decresidual, /* (i) decoded residual */
       float *lpc,         /* (i) decoded LPC (only used for no PL) */
#endif
#if V_INT_D
	   int *i_PLCresidual, /* (o) concealed residual */ 
       int *i_PLClpc,      /* (o) concealed LP parameters */  
       int *i_decresidual, /* (i) decoded residual */
       int *i_lpc,         /* (i) decoded LPC (only used for no PL) */
#endif
	   int PLI,        /* (i) packet loss indicator 
                                  0 - no PL, 1 = PL */ 
       iLBC_Dec_Inst_t *iLBCdec_inst 
                           /* (i/o) decoder instance */
   );

#endif
   
   
