   
   /******************************************************************
   
       iLBC Speech Coder ANSI-C Source Code
   
       getCBvec.h                 
   
       Copyright (C) The Internet Society (2004). 
       All Rights Reserved.
   
   ******************************************************************/
   
   #ifndef __iLBC_GETCBVEC_H
   #define __iLBC_GETCBVEC_H

#if V_FLOAT
   void getCBvec(
       float *cbvec,   /* (o) Constructed codebook vector */
       float *mem,     /* (i) Codebook buffer */
       int index,      /* (i) Codebook index */
       int lMem,       /* (i) Length of codebook buffer */
       int cbveclen/* (i) Codebook vector length */
   );
#endif
   void SHLIB_LOCAL_SYMBOL i_getCBvec(
       int *cbvec,   /* (o) Constructed codebook vector */
       const int *mem,     /* (i) Codebook buffer */
       int index,      /* (i) Codebook index */
       int lMem,       /* (i) Length of codebook buffer */
       int cbveclen,/* (i) Codebook vector length */
       int* tmpbuf,
       int* tempbuff2
   );

   #endif
   
   
