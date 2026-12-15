   
   /******************************************************************
   
       iLBC Speech Coder ANSI-C Source Code
   
       iCBConstruct.c 
   
       Copyright (C) The Internet Society (2004). 
       All Rights Reserved.
   
   ******************************************************************/
   #include "iLBC_define.h"

#if V_FLOAT
   #include <math.h>
#endif

   #include "gainquant.h"
   #include "getCBvec.h"
   #include "intops.h"
   #include "constants.h"
   #include "iCBConstruct.h"

   /*----------------------------------------------------------------*
    *  Construct decoded vector from codebook and gains.
    *---------------------------------------------------------------*/
#if V_FLOAT    
   void iCBConstruct(
       float *decvector,   /* (o) Decoded vector */
       int *index,         /* (i) Codebook indices */
       int *gain_index,/* (i) Gain quantization indices */
       float *mem,         /* (i) Buffer for codevector construction */
       int lMem,           /* (i) Length of buffer */
       int veclen,         /* (i) Length of vector */
       int nStages         /* (i) Number of codebook stages */
   ){
       int j,k;
       float gain[CB_NSTAGES];
       float cbvec[SUBL];
   
       /* gain de-quantization */
   
       gain[0] = gaindequant(gain_index[0], 1.0, 32);
       if (nStages > 1) {
           gain[1] = gaindequant(gain_index[1], 
               (float)fabs(gain[0]), 16);  
       }
       if (nStages > 2) {
           gain[2] = gaindequant(gain_index[2], 
               (float)fabs(gain[1]), 8);
       }
   
       /* codebook vector construction and construction of 
       total vector */
   
       getCBvec(cbvec, mem, index[0], lMem, veclen);
       for (j=0;j<veclen;j++){
           decvector[j] = gain[0]*cbvec[j];
       }
       if (nStages > 1) {
           for (k=1; k<nStages; k++) {
               getCBvec(cbvec, mem, index[k], lMem, veclen);
               for (j=0;j<veclen;j++) {
                   decvector[j] += gain[k]*cbvec[j];
               }
           }
       }
   }
#endif


/*----------------------------------------------------------------*
*  decoder for quantized gains in the gain-shape coding of 
*  residual                          
*---------------------------------------------------------------*/

static int i_gaindequant(  /* (o) quantized gain value */
    int index,      /* (i) quantization index */
    int scale,/* (i) maximum of unquantized gain */
    int cblen       /* (i) number of quantization indices */
){

    /* obtain correct scale factor */

    
    if (scale<LSF_GAIN_10) {
        scale=LSF_GAIN_10;
    }

    /* select the quantization table and return the decoded value */

    if (cblen==8) {
		return (scale*i_gain_sq3Tbl[index])>>LSF_S_GAIN;	// todo co overflow
    }
    else {
#ifdef WIN32
        assert(cblen==16);
#endif
		return i_CLIP_16((scale*i_gain_sq4Tbl[index])>>LSF_S_GAIN);
    }
}

    /*----------------------------------------------------------------*
    *  Construct decoded vector from codebook and gains.
    *---------------------------------------------------------------*/
   
   void i_iCBConstruct(
       int *decvector,   /* (o) Decoded vector */
       const int *index,         /* (i) Codebook indices */
       const int *gain_index,/* (i) Gain quantization indices */
       const int *mem,         /* (i) Buffer for codevector construction */
       int lMem,           /* (i) Length of buffer */
       int veclen,         /* (i) Length of vector */
       int* tmpbuf,
       int* tempbuff2
   ){
       int j,k;
       int gain;
       int cbvec[SUBL];

       /* gain de-quantization */

       gain = i_gain_sq5Tbl[*gain_index++];

       /* codebook vector construction and construction of total vector */

       i_getCBvec(decvector, mem, *index++, lMem, veclen, tmpbuf, tempbuff2);
	   j=0;
	   do {
		   decvector[j] = (gain*decvector[j])>>LSF_S_GAIN;
	   } while((++j)<veclen);

	   for(k=16; k >= 8; k>>=1)
	   {
          gain = i_gaindequant(*gain_index++, L_abs(gain), k);
          i_getCBvec(cbvec, mem, *index++, lMem, veclen, tmpbuf, tempbuff2);
		  j=0;
		  do {
				decvector[j] += (gain*cbvec[j])>>LSF_S_GAIN;
		  }while((++j)<veclen);
	   }
   }
