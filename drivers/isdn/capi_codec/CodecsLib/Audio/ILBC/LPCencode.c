   
   /******************************************************************
   
       iLBC Speech Coder ANSI-C Source Code
   
       LPCencode.c 
   
       Copyright (C) The Internet Society (2004). 
       All Rights Reserved.
   
   ******************************************************************/
   
   #include "iLBC_define.h"
   #include "helpfun.h"
   #include "lsf.h"
   #include "constants.h"
   #include "LPCencode.h"

   static void i_window( 
       int *z,       /* (o) the windowed data Q15 */
       const int *x, /* (i) the original data vector Q15 */
       const int *y /* (i) the window Q15 */
   ){
       int i;
       for(i=0; i < BLOCKL_MAX; ++i)
           z[i] = (x[i] * y[i])>>15;
   }

   static void i_lagwindow( 
       int *z,       /* (o) the windowed data Q31 */
       const int *x /* (i) the original data vector Q31 */
   ){
       static const int i_lpc_lagwinTbl[LPC_FILTERORDER + 1]={ 
            32766,	 32727,	 32618,
            32437,	 32186,	 31866,
            31479,	 31028,	 30516,
            29945,	 29320
       };

       int i=0;
	   do {
		   /* z[i] = q31 */
		   z[i] = (int)(((__int64)x[i] * i_lpc_lagwinTbl[i]) >> 15);
       } while((++i) <= LPC_FILTERORDER);
   }

   static void i_SimpleInterpolateLSF(
       int *syntdenum,   /* (o) the synthesis filter denominator 
                                  resulting from the quantized 
                                  interpolated lsf */
       int *weightdenum, /* (o) the weighting filter denominator 
                                  resulting from the unquantized 
                                  interpolated lsf */
       int *lsf,         /* (i) the unquantized lsf coefficients */
       int *lsfdeq,      /* (i) the dequantized lsf coefficients */
       int *lsfold,      /* (i) the unquantized lsf coefficients of 
                                  the previous signal frame */
       int *lsfdeqold,   /* (i) the dequantized lsf coefficients of 
                                  the previous signal frame */
       iLBC_Enc_Inst_t *iLBCenc_inst 
                           /* (i/o) the encoder state structure */
   );

#if V_INT_E
   static void i_SimplelsfQ(
       int *lsfdeq, /* (o) dequantized lsf coefficients (dimension FILTERORDER) */
       int *index,    /* (o) quantization index */
       int *lsf,    /* (i) the lsf coefficient vector to be quantized (dimension FILTERORDER ) */
       int lpc_n      /* (i) number of lsf sets to quantize */
   );
#endif

	/*----------------------------------------------------------------*
    *  lpc analysis (subrutine to LPCencode)
    *---------------------------------------------------------------*/
   static void SimpleAnalysis(
#if V_FLOAT_E
	   float *lsf,         /* (o) lsf coefficients */
       float *data,    /* (i) new data vector */
#endif
#if V_INT_E
	   int *i_lsf,         /* (o) lsf coefficients */
#endif
       iLBC_Enc_Inst_t *iLBCenc_inst 
                           /* (i/o) the encoder state structure */
   ){
       int k, is;
#if V_FLOAT_E
	   float temp[BLOCKL_MAX], lp[LPC_FILTERORDER + 1];
       float lp2[LPC_FILTERORDER + 1];
       float r[LPC_FILTERORDER + 1];
#endif
#if V_INT_E
	   int* i_temp=iLBCenc_inst->exp_e;
	   int i_lp[LPC_FILTERORDER + 1];
       int i_r[LPC_FILTERORDER + 1];
   	   int i;
       memset(i_temp, 0, BLOCKL_MAX*sizeof(int));
#endif   
       is=LPC_LOOKBACK+BLOCKL_MAX-iLBCenc_inst->blockl;
#if V_FLOAT_E
	   memcpy(iLBCenc_inst->lpc_buffer  +is, data, iLBCenc_inst->blockl*sizeof(float));
#endif
#if V_INT_E
	   if (iLBCenc_inst->norm_e>0) {
		   i=0;
		   do {
				iLBCenc_inst->i_lpc_buffer[is++]=iLBCenc_inst->i_data[i]<<iLBCenc_inst->norm_e;
			}while((++i)<iLBCenc_inst->blockl);
	   }
	   else
			memcpy(iLBCenc_inst->i_lpc_buffer+is,iLBCenc_inst->i_data, iLBCenc_inst->blockl*sizeof(int)  );
#endif
       /* No lookahead, last window is asymmetric */
       /*
	   for (k = 0; k < 1; k++) { for 20ms
       for (k = 0; k < 2; k++) { for 30ms
	   schleife auflösen
	   */
		
       is = LPC_LOOKBACK;
	   k=0;
	   do {
#if V_INT_E
		   int exp;
#endif
           if (k < (iLBCenc_inst->lpc_n - 1)) {
#if V_FLOAT_E
			   window(  temp, lpc_winTbl, iLBCenc_inst->lpc_buffer,   BLOCKL_MAX);
#endif
#if V_INT_E
			   i_window(i_temp, iLBCenc_inst->i_lpc_buffer, i_lpc_winTbl);
#endif
		   } else {
#if V_FLOAT_E
			   window(  temp, lpc_asymwinTbl, iLBCenc_inst->lpc_buffer + is,   BLOCKL_MAX);
#endif
#if V_INT_E
			   i_window(i_temp, iLBCenc_inst->i_lpc_buffer + is, i_lpc_asymwinTbl);
#endif
           }
           
#if V_FLOAT_E
		   autocorr(  r,   temp, BLOCKL_MAX, LPC_FILTERORDER);
#endif
#if V_INT_E
		   /* in i_temp:q15, i_r:out q31 */
           exp = i_autocorr(i_r, i_temp);
#endif
#if V_FLOAT_E
		   window(  r,   r, lpc_lagwinTbl, LPC_FILTERORDER + 1);
#endif
		   /* in i_r:q31, out i_r:q31 */
#if V_INT_E
		   i_lagwindow(i_r, i_r);
#endif
			/* out lp:q15 in temp:q31, r:q31 */
#if V_FLOAT_E
		   levdurb(  lp,   temp,   r, LPC_FILTERORDER);
#endif
#if V_INT_E
		   i_levdurb(i_lp, i_temp, i_r);
#endif
#if V_FLOAT_E
		   bwexpand( lp2,   lp, LPC_CHIRP_SYNTDENUM, LPC_FILTERORDER+1);
		   a2lsf( lsf + k*LPC_FILTERORDER,  lp2 );
#endif
			/* in lp:q15 out lsf:PI*LSFCB_FACTOR/LSF_ROOT_GRID units */
			/* TODO: i_lp ist q15 wird auf q24 expandiert, kann i_bwexpand uebernehmnen */
#if V_INT_E
		   i_a2lsf( i_lsf + k*LPC_FILTERORDER, i_lp );
#endif
#if 0
		   {
		   int i;
		   for( i=0 ; i<LPC_FILTERORDER ; i++ ) {
			   lsf[k*LPC_FILTERORDER+i] = (float)i_lsf[k*LPC_FILTERORDER+i] * TWO_PI / (float)(LSF_ROOT_GRID*2);
		   }
		   }
#endif
       }while((++k) < iLBCenc_inst->lpc_n);

       is=LPC_LOOKBACK+BLOCKL_MAX-iLBCenc_inst->blockl;
#if V_FLOAT_E
       memmove(iLBCenc_inst->lpc_buffer, iLBCenc_inst->lpc_buffer+LPC_LOOKBACK+BLOCKL_MAX-is, is*sizeof(float));
#endif
#if V_INT_E
       memmove(iLBCenc_inst->i_lpc_buffer, iLBCenc_inst->i_lpc_buffer+iLBCenc_inst->blockl, is*sizeof(int));
#endif
   }
   
   /*----------------------------------------------------------------*
    *  lsf interpolator and conversion from lsf to a coefficients
    *  (subrutine to SimpleInterpolateLSF)
    *---------------------------------------------------------------*/
#if V_FLOAT_E
   void LSFinterpolate2a_enc(
       float *a,       /* (o) lpc coefficients */ 
       float *lsf1,/* (i) first set of lsf coefficients */
       float *lsf2,/* (i) second set of lsf coefficients */
       float coef,     /* (i) weighting coefficient to use between 
                              lsf1 and lsf2 */
       long length      /* (i) length of coefficient vectors */
   ){  
       float  lsftmp[LPC_FILTERORDER];
       
       interpolate(lsftmp, lsf1, lsf2, coef, length);
       lsf2a(a, lsftmp);
   }
#endif   
   /*----------------------------------------------------------------*
    *  lsf interpolator (subrutine to LPCencode)
    *---------------------------------------------------------------*/
   
   void i_SimpleInterpolateLSF(
       int *syntdenum,   /* (o) the synthesis filter denominator 
                                  resulting from the quantized 
                                  interpolated lsf */
       int *weightdenum, /* (o) the weighting filter denominator 
                                  resulting from the unquantized 
                                  interpolated lsf */
       int *lsf,         /* (i) the unquantized lsf coefficients */
       int *lsfdeq,      /* (i) the dequantized lsf coefficients */
       int *lsfold,      /* (i) the unquantized lsf coefficients of 
                                  the previous signal frame */
       int *lsfdeqold,   /* (i) the dequantized lsf coefficients of 
                                  the previous signal frame */
       iLBC_Enc_Inst_t *iLBCenc_inst 
                           /* (i/o) the encoder state structure */
   ){
       int i;
	   int lp_length = LPC_FILTERORDER + 1; 
       int *lp_s     = syntdenum;
       int *lp_w     = weightdenum;
	   int *lsf2     = lsf + LPC_FILTERORDER;
	   int *lsfdeq2  = lsfdeq + LPC_FILTERORDER;
	   int a, b; /* rational a/b */
       
       if (iLBCenc_inst->mode==30) {
           /* sub-frame 1: Interpolation between old and first set of lsf coefficients */
		   a = i_lsf_weightTbl_30ms[0].a;
		   b = i_lsf_weightTbl_30ms[0].b;
           i_lsf2a(lp_s, lsfdeqold, lsfdeq, a, b);
           i_lsf2a(lp_w, lsfold,    lsf,    a, b);
           i_bwexpand(lp_w, lp_w);
           /* sub-frame 2 to 6: Interpolation between first  and second set of lsf coefficients */
		   lp_s += lp_length;
		   lp_w += lp_length;
		   i=1;
		   do {
			   a = i_lsf_weightTbl_30ms[i].a;
			   b = i_lsf_weightTbl_30ms[i].b;
               i_lsf2a(lp_s, lsfdeq, lsfdeq2, a, b);
               i_lsf2a(lp_w, lsf,    lsf2,    a, b);
               i_bwexpand(lp_w, lp_w);
			   lp_s += lp_length;
			   lp_w += lp_length;
           } while((++i) < iLBCenc_inst->nsub);
	       /* update memory */
           memcpy(lsfold, lsf2, LPC_FILTERORDER*sizeof(int));
           memcpy(lsfdeqold, lsfdeq2, LPC_FILTERORDER*sizeof(int));
       }
       else {
		   i=0;
		   do {
			   a = i_lsf_weightTbl_20ms[i].a;
			   b = i_lsf_weightTbl_20ms[i].b;
               i_lsf2a(lp_s, lsfdeqold, lsfdeq, a, b);
               i_lsf2a(lp_w, lsfold,    lsf,    a, b);
               i_bwexpand(lp_w, lp_w);
			   lp_s += lp_length;
			   lp_w += lp_length;
           } while((++i) < iLBCenc_inst->nsub);
	       /* update memory */
           memcpy(lsfold, lsf, LPC_FILTERORDER*sizeof(int));
           memcpy(lsfdeqold, lsfdeq, LPC_FILTERORDER*sizeof(int));
       }
   }

#if V_FLOAT_E
   void SimpleInterpolateLSF(
       float *syntdenum,   /* (o) the synthesis filter denominator 
                                  resulting from the quantized 
                                  interpolated lsf */
       float *weightdenum, /* (o) the weighting filter denominator 
                                  resulting from the unquantized 
                                  interpolated lsf */
       float *lsf,         /* (i) the unquantized lsf coefficients */
       float *lsfdeq,      /* (i) the dequantized lsf coefficients */
       float *lsfold,      /* (i) the unquantized lsf coefficients of 
                                  the previous signal frame */
       float *lsfdeqold,   /* (i) the dequantized lsf coefficients of 
                                  the previous signal frame */
       int length,         /* (i) should equate LPC_FILTERORDER */
       iLBC_Enc_Inst_t *iLBCenc_inst 
                           /* (i/o) the encoder state structure */
   ){
       int    i;
	   int    lp_length = length + 1; 
       float  *lp_s     = syntdenum;
       float  *lp_w     = weightdenum;
	   float  *lsf2     = lsf + length;
	   float  *lsfdeq2  = lsfdeq + length;
       
       if (iLBCenc_inst->mode==30) {
           /* sub-frame 1: Interpolation between old and first set of lsf coefficients */
           LSFinterpolate2a_enc(lp_s, lsfdeqold, lsfdeq, lsf_weightTbl_30ms[0], length);
           LSFinterpolate2a_enc(lp_w, lsfold,    lsf,    lsf_weightTbl_30ms[0], length);
           bwexpand(lp_w, lp_w, LPC_CHIRP_WEIGHTDENUM, lp_length);
           /* sub-frame 2 to 6: Interpolation between first  and second set of lsf coefficients */
		   lp_s += lp_length;
		   lp_w += lp_length;
           for (i = 1; i < iLBCenc_inst->nsub; i++) {
               LSFinterpolate2a_enc(lp_s, lsfdeq, lsfdeq2, lsf_weightTbl_30ms[i], length);
               LSFinterpolate2a_enc(lp_w, lsf,    lsf2,    lsf_weightTbl_30ms[i], length);
               bwexpand(lp_w, lp_w, LPC_CHIRP_WEIGHTDENUM, lp_length);
			   lp_s += lp_length;
			   lp_w += lp_length;
           }
	       /* update memory */
           memcpy(lsfold, lsf2, length*sizeof(float));
           memcpy(lsfdeqold, lsfdeq2, length*sizeof(float));
       }
       else {
           for (i = 0; i < iLBCenc_inst->nsub; i++) {
               LSFinterpolate2a_enc(lp_s, lsfdeqold, lsfdeq, lsf_weightTbl_20ms[i], length);
               LSFinterpolate2a_enc(lp_w, lsfold,    lsf,    lsf_weightTbl_20ms[i], length);
               bwexpand(lp_w, lp_w, LPC_CHIRP_WEIGHTDENUM, lp_length);
			   lp_s += lp_length;
			   lp_w += lp_length;
           }
	       /* update memory */
           memcpy(lsfold, lsf, length*sizeof(float));
           memcpy(lsfdeqold, lsfdeq, length*sizeof(float));
       }
   }
#endif

   /*----------------------------------------------------------------*
    *  lsf quantizer (subrutine to LPCencode)
    *---------------------------------------------------------------*/
   
#if V_INT_E
   void i_SimplelsfQ(
       int *lsfdeq, /* (o) dequantized lsf coefficients (dimension FILTERORDER) */
       int *index,    /* (o) quantization index */
       int *lsf,    /* (i) the lsf coefficient vector to be quantized (dimension FILTERORDER ) */
       int lpc_n      /* (i) number of lsf sets to quantize */
   ){    
       /* Quantize first LSF with memoryless split VQ */
       i_SplitVQ(lsfdeq, index, lsf);
    
       if (lpc_n==2) {
           /* Quantize second LSF with memoryless split VQ */
           i_SplitVQ(lsfdeq + LPC_FILTERORDER, index + LSF_NSPLIT, lsf + LPC_FILTERORDER);
       }
   }
#endif

#if V_FLOAT_E
   void SimplelsfQ(
       float *lsfdeq, /* (o) dequantized lsf coefficients (dimension FILTERORDER) */
       int *index,    /* (o) quantization index */
       float *lsf,    /* (i) the lsf coefficient vector to be quantized (dimension FILTERORDER ) */
       int lpc_n      /* (i) number of lsf sets to quantize */
   ){    
       /* Quantize first LSF with memoryless split VQ */
       SplitVQ(lsfdeq, index, lsf, lsfCbTbl, LSF_NSPLIT, 
           dim_lsfCbTbl, size_lsfCbTbl);
    
       if (lpc_n==2) {
           /* Quantize second LSF with memoryless split VQ */
           SplitVQ(lsfdeq + LPC_FILTERORDER, index + LSF_NSPLIT, 
               lsf + LPC_FILTERORDER, lsfCbTbl, LSF_NSPLIT, 
               dim_lsfCbTbl, size_lsfCbTbl);
       }
   }
#endif
   
   /*----------------------------------------------------------------*
    *  lpc encoder
    *---------------------------------------------------------------*/
   
   void LPCencode( 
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
   ){
#if V_FLOAT_E
       float lsf[LPC_FILTERORDER * LPC_N_MAX];
       float lsfdeq[LPC_FILTERORDER * LPC_N_MAX];
#endif
#if V_INT_E
       int i_lsf[LPC_FILTERORDER * LPC_N_MAX];	   
	   int i_lsfdeq[LPC_FILTERORDER * LPC_N_MAX];
#endif
#if 0 
       int i_lsf_index[LSF_NSPLIT*LPC_N_MAX];
#endif
	   int change=0;
       
/* in data:q15 out i_lsf:PI/LSF_ROOT_GRID */
       SimpleAnalysis(
#if V_FLOAT_E
		   lsf, data,
#endif
#if V_INT_E
		   i_lsf, 
#endif
		   iLBCenc_inst);

#if V_FLOAT_E
         SimplelsfQ(  lsfdeq,   lsf_index,   lsf, iLBCenc_inst->lpc_n);
#endif
/* in i_lsf:PI*LSFCB_FACTOR/LSF_ROOT_GRID units out i_i_lsfdeq PI*LSFCB_FACTOR/LSF_ROOT_GRID units */
#if V_INT_E
		 i_SimplelsfQ(i_lsfdeq, lsf_index, i_lsf, iLBCenc_inst->lpc_n);
#endif
#if 0
	   // int -> float
	   {   int i;
		   for( i=0 ; i<iLBCenc_inst->lpc_n*LSF_NSPLIT ; i++ ) {
			   lsf_index[i]=i_lsf_index[i];
		   }
		   for( i=0 ; i<LPC_FILTERORDER*iLBCenc_inst->lpc_n ; i++ ) {
			   lsfdeq[i]=(float)i_lsfdeq[i] * TWO_PI / (float)(LSF_ROOT_GRID*2*LSFCB_FACTOR);
		   }
	   }
#endif
#if 0
	   // float -> int
	   {   int i;
		   for( i=0 ; i<iLBCenc_inst->lpc_n*LSF_NSPLIT ; i++ ) {
			   i_lsf_index[i]=lsf_index[i];
		   }
		   for( i=0 ; i<LPC_FILTERORDER*iLBCenc_inst->lpc_n ; i++ ) {
			   i_lsfdeq[i]=(int)((float)lsfdeq[i] * (float)(LSF_ROOT_GRID*2*LSFCB_FACTOR) / TWO_PI +.5);
		   }
	   }
#endif
#if 0
	   // compare lsf index form
	   {   int i;
		   for( i=0 ; i<iLBCenc_inst->lpc_n*LSF_NSPLIT ; i++ ) {
			   if( i_lsf_index[i]!=lsf_index[i] ) {
				   __asm int 3;
			   }
		   }
	   }
#endif
#if V_FLOAT_E
       change=  LSF_check(  lsfdeq, LPC_FILTERORDER, iLBCenc_inst->lpc_n);
#endif
/* in and out i_i_lsfdeq PI*LSFCB_FACTOR/LSF_ROOT_GRID units */
#if V_INT_E
	   change=i_LSF_check(i_lsfdeq, iLBCenc_inst->lpc_n);
#endif
#if 0
	   // int -> float
	   {   int i;
		   for( i=0 ; i<iLBCenc_inst->lpc_n*LSF_NSPLIT ; i++ ) {
			   lsf_index[i]=i_lsf_index[i];
		   }
		   for( i=0 ; i<LPC_FILTERORDER*iLBCenc_inst->lpc_n ; i++ ) {
			   lsfdeq[i]=(float)i_lsfdeq[i] * TWO_PI / (float)(LSF_ROOT_GRID*2*LSFCB_FACTOR);
		   }
	   }
#endif
#if V_FLOAT_E
         SimpleInterpolateLSF(
		   syntdenum, weightdenum,   lsf,   lsfdeq, 
		   iLBCenc_inst->lsfold, 
           iLBCenc_inst->lsfdeqold, LPC_FILTERORDER, iLBCenc_inst);
#endif
#if V_INT_E
		 i_SimpleInterpolateLSF(
		   i_syntdenum, i_weightdenum, i_lsf, i_lsfdeq, 
		   iLBCenc_inst->i_lsfold, 
           iLBCenc_inst->i_lsfdeqold, iLBCenc_inst);
#endif

#if INT_TEST_ENC
	   // int -> float
	   {	int i;
			int nsub = iLBCenc_inst->nsub;
			for( i=0 ; i<nsub*(LPC_FILTERORDER+1) ; i++ ) {
				syntdenum  [i]=(float)i_syntdenum  [i] / (float)((1<<15)-1);
				weightdenum[i]=(float)i_weightdenum[i] / (float)((1<<15)-1);
			}
			for( i=0 ; i<LPC_FILTERORDER ; i++ ) {
				iLBCenc_inst->lsfold[i]   =(float)iLBCenc_inst->i_lsfold[i]    * TWO_PI / (float)(LSF_ROOT_GRID*2*LSFCB_FACTOR);
				iLBCenc_inst->lsfdeqold[i]=(float)iLBCenc_inst->i_lsfdeqold[i] * TWO_PI / (float)(LSF_ROOT_GRID*2*LSFCB_FACTOR);
			}
	   }
#endif
   }
   
   
   
