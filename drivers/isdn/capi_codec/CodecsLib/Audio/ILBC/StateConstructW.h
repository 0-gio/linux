   
   /******************************************************************
   
       iLBC Speech Coder ANSI-C Source Code
   
       StateConstructW.h  
   
       Copyright (C) The Internet Society (2004). 
       All Rights Reserved.
   
   ******************************************************************/
   
   #ifndef __iLBC_STATECONSTRUCTW_H
   #define __iLBC_STATECONSTRUCTW_H
#if V_FLOAT
   void StateConstructW( 
       int idxForMax,      /* (i) 6-bit index for the quantization of 
                                  max amplitude */
       int *idxVec,    /* (i) vector of quantization indexes */
       float *syntDenum,   /* (i) synthesis filter denumerator */
       float *out,         /* (o) the decoded state vector */
       int len             /* (i) length of a state vector */
   );
#endif
   void SHLIB_LOCAL_SYMBOL i_StateConstructW( 
       int idxForMax,		/* (i) 6-bit index for the quantization of 
                                  max amplitude */
       int *idxVec,			/* (i) vector of quantization indexes */
       int *syntDenum,		/* (i) synthesis filter denumerator */
       int *out,			/* (o) the decoded state vector */
       int len,				/* (i) length of a state vector */
	   int norm_e,
       int *tmpbuf,
       int *foutbuf
   );

   #endif
   
   
