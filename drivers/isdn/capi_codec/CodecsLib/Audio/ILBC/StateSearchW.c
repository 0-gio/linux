   
   /******************************************************************
   
       iLBC Speech Coder ANSI-C Source Code
   
       StateSearchW.c 
   
       Copyright (C) The Internet Society (2004). 
       All Rights Reserved.
   
   ******************************************************************/
	#include "iLBC_define.h"
#if V_FLOAT_E
   #include <math.h>
#endif
   
   #include "constants.h"
   #include "iLBC_filter.h"
   #include "helpfun.h"
   #include "basop.h"
   #include "StateSearchW.h"
   
	static const int i_state_sq3Tbl[8]={ //(1<<11-1)
		-7618,	 -4459,	 -2314,
		-634,	   910,	  2723,
		4989,	  8159
	};

   /*----------------------------------------------------------------*
    *  scalar quantization 
    *---------------------------------------------------------------*/
   
   static void i_sort_sq( 
       int *xq,      /* (o) the quantized value */
       int *index,     /* (o) the quantization index */
       int x,    /* (i) the value to quantize */
       const int *cb,/* (i) the quantization codebook */
       int cb_size,      /* (i) the size of the quantization codebook */
	   int norm_e
   ){
       int i = 0;
       while (x > ((cb[i] + cb[i + 1])>>(norm_e+1))) {
           if(++i == cb_size - 1)
               break;
       }
       *index = i;
       *xq = cb[i]>>norm_e;
   }

   /*----------------------------------------------------------------*
    *  predictive noise shaping encoding of scaled start state 
    *  (subrutine for StateSearchW) 
    *---------------------------------------------------------------*/
   
   void AbsQuantW(
       iLBC_Enc_Inst_t *iLBCenc_inst,  
                           /* (i) Encoder instance */
#if V_FLOAT_E
       float *in,          /* (i) vector to encode */
       float *syntDenum,   /* (i) denominator of synthesis filter */
       float *weightDenum, /* (i) denominator of weighting filter */
	   int	 *out,           /* (o) vector of quantizer indexes */
#endif
#if V_INT_E
       int	 *i_in,          /* (i) vector to encode */
       int	 *i_syntDenum,   /* (i) denominator of synthesis filter */
       int	 *i_weightDenum, /* (i) denominator of weighting filter */
	   int	 *i_out,         /* (o) vector of quantizer indexes */
#endif
       int state_first     /* (i) position of start state in the 
                                  80 vec */
   ){
#if V_FLOAT_E
	   float *syntOut;
       float syntOutBuf[LPC_FILTERORDER+STATE_SHORT_LEN_30MS];
       float toQ, xq;
       int index;
#endif
#if V_INT_E
	   int *i_syntOut;
       int i_syntOutBuf[LPC_FILTERORDER+STATE_SHORT_LEN_30MS];
       int i_toQ, i_xq;
#endif
	   int n, n_;
  
       /* initialization of buffer for filtering */
#if V_FLOAT_E               
       memset(syntOutBuf, 0, LPC_FILTERORDER*sizeof(float));
#endif
#if V_INT_E
	   memset(i_syntOutBuf, 0, LPC_FILTERORDER*sizeof(int));
#endif   
       /* initialization of pointer for filtering */
#if V_FLOAT_E   
       syntOut = &syntOutBuf[LPC_FILTERORDER];
#endif
#if V_INT_E
	   i_syntOut = &i_syntOutBuf[LPC_FILTERORDER];
#endif       
       /* synthesis and weighting filters on input */
       
       if (state_first) {
#if V_FLOAT_E
		   AllPoleFilter (in, weightDenum, SUBL, LPC_FILTERORDER); // todo co overflow
#endif
#if V_INT_E
		   i_AllPoleFilter (i_in, i_weightDenum, SUBL); // todo co overflow
#endif
	   } else {
#if V_FLOAT_E
		   AllPoleFilter (in, weightDenum, iLBCenc_inst->state_short_len-SUBL, LPC_FILTERORDER);
#endif
#if V_INT_E
		   i_AllPoleFilter (i_in, i_weightDenum, iLBCenc_inst->state_short_len-SUBL);
#endif
	   }
   
       /* encoding loop */
       n_ = state_first ? SUBL : iLBCenc_inst->state_short_len-SUBL;
       for (n=0; n<iLBCenc_inst->state_short_len; n++) {

           /* time update of filter coefficients */
           if (n==n_) {
#if V_FLOAT_E
			   syntDenum += (LPC_FILTERORDER+1);
               weightDenum += (LPC_FILTERORDER+1);

               /* synthesis and weighting filters on input */
			   AllPoleFilter (&in[n], weightDenum, iLBCenc_inst->state_short_len-n, LPC_FILTERORDER);
#endif
#if V_INT_E
			   i_syntDenum += (LPC_FILTERORDER+1);
               i_weightDenum += (LPC_FILTERORDER+1);

               /* synthesis and weighting filters on input */
			   i_AllPoleFilter (&i_in[n], i_weightDenum, iLBCenc_inst->state_short_len-n);
#endif   
           }
           
           /* prediction of synthesized and weighted input */

#if V_FLOAT_E   
          syntOut[n] = 0.0;
          AllPoleFilter (&syntOut[n], weightDenum, 1, LPC_FILTERORDER);
           /* quantization */      
          toQ = in[n]-syntOut[n];
          sort_sq(&xq, &index, toQ, state_sq3Tbl, 8);
          out[n]=index;
          syntOut[n] = state_sq3Tbl[out[n]];

          /* update of the prediction filter */
           AllPoleFilter(&syntOut[n], weightDenum, 1, LPC_FILTERORDER);
#endif
#if V_INT_E
		  i_syntOut[n] = 0;
          i_AllPoleFilter (&i_syntOut[n], i_weightDenum, 1);
           /* quantization */      
          i_toQ = i_in[n]-i_syntOut[n];
          i_sort_sq(&i_xq, &i_out[n], i_toQ, i_state_sq3Tbl, 8, iLBCenc_inst->norm_e);
          i_syntOut[n] = i_state_sq3Tbl[i_out[n]]>>iLBCenc_inst->norm_e;

          /* update of the prediction filter */
		   i_AllPoleFilter(&i_syntOut[n], i_weightDenum, 1);
#endif
	   }
   }
   
   /*----------------------------------------------------------------*
    *  encoding of start state                          
    *---------------------------------------------------------------*/
   
   void StateSearchW( 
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
   ){  
       int k,j;
#if V_FLOAT_E
	   float dtmp, maxVal;
       float tmpbuf[LPC_FILTERORDER+2*STATE_SHORT_LEN_30MS];
       float *tmp, numerator[1+LPC_FILTERORDER]; 
       float foutbuf[LPC_FILTERORDER+2*STATE_SHORT_LEN_30MS], *fout;
       float qmax, scal;
#endif
#if V_INT_E
       int i_dtmp, i_maxVal;
       /*--- int i_tmpbuf[LPC_FILTERORDER+2*STATE_SHORT_LEN_30MS];    // replaced by iLBCenc_inst->buf ---*/
       int *i_tmp;
	   int i_numerator[1+LPC_FILTERORDER]; 
       /*--- int i_foutbuf[LPC_FILTERORDER+2*STATE_SHORT_LEN_30MS];   // replaced by iLBCenc_inst->cbvectors ---*/
       int *i_fout;
       int i_qmax, i_scal;
#endif

	   /* initialization of buffers and filter coefficients */
#if V_FLOAT_E   
       memset(tmpbuf, 0, LPC_FILTERORDER*sizeof(float));
       memset(foutbuf, 0, LPC_FILTERORDER*sizeof(float));
#endif
#if V_INT_E
	   memset(iLBCenc_inst->buf, 0, (LPC_FILTERORDER+2*STATE_SHORT_LEN_30MS)*sizeof(int));
       memset(iLBCenc_inst->cbvectors, 0, (LPC_FILTERORDER+2*STATE_SHORT_LEN_30MS)*sizeof(int));
#endif

#if V_FLOAT_E
	   k=0;
	   j=LPC_FILTERORDER;
   	   do {
           numerator[k++]=syntDenum[j--];
	   }while(k<LPC_FILTERORDER);
#endif
#if V_INT_E
	   k=0;
	   j=LPC_FILTERORDER;
	   do {
		   i_numerator[k++]=i_syntDenum[j--];
           i_numerator[k++]=i_syntDenum[j--];
   	   }while(k<LPC_FILTERORDER);

#endif

#if V_FLOAT_E
	   numerator[LPC_FILTERORDER]=syntDenum[0];
       tmp = &tmpbuf[LPC_FILTERORDER];
       fout = &foutbuf[LPC_FILTERORDER];
#endif
#if V_INT_E
	   i_numerator[LPC_FILTERORDER]=i_syntDenum[0];
       i_tmp = &iLBCenc_inst->buf[LPC_FILTERORDER];
       i_fout = &iLBCenc_inst->cbvectors[LPC_FILTERORDER];
#endif   
       /* circular convolution with the all-pass filter */
#if V_FLOAT_E
	   memcpy(tmp, residual, iLBCenc_inst->state_short_len*sizeof(float));
       memset(tmp+iLBCenc_inst->state_short_len, 0, iLBCenc_inst->state_short_len*sizeof(float));
#endif
#if V_INT_E
	   memcpy(i_tmp, i_residual, iLBCenc_inst->state_short_len*sizeof(int));
       memset(i_tmp+iLBCenc_inst->state_short_len, 0, iLBCenc_inst->state_short_len*sizeof(int));
#endif
#if V_FLOAT_E
       ZeroPoleFilter(tmp, numerator, syntDenum, 2*iLBCenc_inst->state_short_len, LPC_FILTERORDER, fout);
#endif
#if V_INT_E
	   i_ZeroPoleFilter(i_tmp, i_numerator, i_syntDenum, iLBCenc_inst->state_short_len<<1, i_fout);
#endif
		
#if V_FLOAT_E
	   k=iLBCenc_inst->state_short_len;
	   j=0;
	   do {
           fout[j++] += fout[k++];
	   } while(k<iLBCenc_inst->state_short_len<<1);   
#endif
#if V_INT_E
	   k=iLBCenc_inst->state_short_len;
	   j=0;
	   do {
		   i_fout[j++] += i_fout[k++];
	   } while(k<iLBCenc_inst->state_short_len<<1);   
#endif
          
       /* identification of the maximum amplitude value */
#if V_FLOAT_E       
       maxVal = fout[0];
       for (k=1; k<iLBCenc_inst->state_short_len; k++) {
           if (fout[k]*fout[k] > maxVal*maxVal){
               maxVal = fout[k];
           }
       }
       maxVal=(float)fabs(maxVal);
#endif
#if V_INT_E 
       i_maxVal = L_abs(i_fout[0]);
	   k=1;
	   do {      
           if (L_abs(i_fout[k]) > i_maxVal){
               i_maxVal = L_abs(i_fout[k]);
           }
       }while ((++k)<iLBCenc_inst->state_short_len);
#endif
       /* encoding of the maximum amplitude value */
#if V_FLOAT_E       
       if (maxVal < 10.0) {
           maxVal = 10.0;
       }
       maxVal = (float)log10(maxVal);
#endif
#if V_INT_E
       if (i_maxVal < 10) {
           i_maxVal = 10;
       }
       i_maxVal = i_maxVal<<LSF_S_LOG;
#endif
#if V_INT_E	
       i_sort_sq(&i_dtmp, idxForMax, i_maxVal, i_state_frgqTbl, 64, iLBCenc_inst->norm_e); // todo co 
#endif   
#if V_FLOAT_E
       sort_sq(&dtmp, idxForMax, maxVal, state_frgqTbl, 64);
#endif

       /* decoding of the maximum amplitude representation value,
          and corresponding scaling of start state */
#if V_FLOAT_E   
       maxVal=state_frgqTbl[*idxForMax];
#endif
#if V_INT_E
	   i_maxVal=i_state_frgqTbl[*idxForMax];
#endif
#if V_FLOAT_E
       qmax = (float)pow(10,maxVal);
       scal = (float)(4.5)/qmax;
#endif
#if V_INT_E
       i_qmax = i_maxVal;
       //i_scal = 9<<(LSF_S_QUANT+1); 
	   i_scal = (((147456 + i_qmax)/(i_qmax<<1))); // maximum 3686
#endif
#if 0//INT_TEST_ENC
	   scal=i_scal/(float)LSF_QUANT;
#endif

       for (k=0; k<iLBCenc_inst->state_short_len; k++){
#if V_FLOAT_E
           fout[k] *= scal;
#endif
#if V_INT_E
           i_fout[k] *= i_scal;
		   i_fout[k]>>=2;
#endif
	   }
#if INT_TEST_ENC
	//	float --> int
      for (k=0; k<iLBCenc_inst->state_short_len; k++){
           fout[k] = i_fout[k]/(float)LSF_QUANT;
	  }
#endif
   
       /* predictive noise shaping encoding of scaled start state */   
       AbsQuantW(iLBCenc_inst, 
#if V_FLOAT_E
		   fout,syntDenum, weightDenum, idxVec,
#endif
#if V_INT_E
		   i_fout, i_syntDenum, i_weightDenum, idxVec, 
#endif
		  state_first);

}
   
   
