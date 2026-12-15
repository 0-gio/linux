   
   /******************************************************************
   
       iLBC Speech Coder ANSI-C Source Code
   
       iLBC_encode.c 
   
       Copyright (C) The Internet Society (2004). 
       All Rights Reserved.
   
   ******************************************************************/
   
   #include "iLBC_define.h"
#if V_FLOAT_E
   #include <math.h>
   //#include <stdlib.h>
#endif
   
   #include "iLBC_encode.h"
   #include "LPCencode.h"
   #include "FrameClassify.h"
   #include "StateSearchW.h"
   #include "StateConstructW.h"
   #include "helpfun.h"
   #include "constants.h"
   #include "iCBSearch.h"
   #include "iCBConstruct.h"
   #include "hpInput.h"
   #include "anaFilter.h"
   #include "syntFilter.h"
   #include "basop.h"
   #include "packing.h"

   static void index_conv_enc(
       int *index          /* (i/o) Codebook indexes */
   ){
       int k=1;

       do {
           if ((index[k]>=108)&&(index[k]<172)) {
               index[k]-=64;
           } else if (index[k]>=236) {
               index[k]-=128;
           } else {
               /* ERROR */
           }
       } while ((++k)<CB_NSTAGES);
   }

   /*----------------------------------------------------------------*
    *  Initiation of encoder instance.
    *---------------------------------------------------------------*/
   
   Word16 initEncode(                   /* (o) Number of bytes 
                                              encoded */
       iLBC_Enc_Inst_t *iLBCenc_inst,  /* (i/o) Encoder instance */
       int mode                    /* (i) frame size mode */
   ){
       iLBCenc_inst->mode = mode;
       if (mode==30) {
           iLBCenc_inst->blockl = BLOCKL_30MS;
           iLBCenc_inst->nsub = NSUB_30MS;
           iLBCenc_inst->nasub = NASUB_30MS;
           iLBCenc_inst->lpc_n = LPC_N_30MS;
           iLBCenc_inst->no_of_bytes = NO_OF_BYTES_30MS;
           iLBCenc_inst->no_of_words = NO_OF_WORDS_30MS;
           iLBCenc_inst->state_short_len=STATE_SHORT_LEN_30MS;
           /* ULP init */
           iLBCenc_inst->ULP_inst=&ULP_30msTbl;
       }
       else if (mode==20) {
           iLBCenc_inst->blockl = BLOCKL_20MS;
           iLBCenc_inst->nsub = NSUB_20MS;
           iLBCenc_inst->nasub = NASUB_20MS;
           iLBCenc_inst->lpc_n = LPC_N_20MS;
           iLBCenc_inst->no_of_bytes = NO_OF_BYTES_20MS;
           iLBCenc_inst->no_of_words = NO_OF_WORDS_20MS;
           iLBCenc_inst->state_short_len=STATE_SHORT_LEN_20MS;
           /* ULP init */
           iLBCenc_inst->ULP_inst=&ULP_20msTbl;
       }
#ifdef WIN32
       else {
           assert(0);
       }
#endif
#if V_FLOAT_E   
       memset((*iLBCenc_inst).anaMem, 0, LPC_FILTERORDER*sizeof(float));
       memcpy((*iLBCenc_inst).lsfold,    lsfmeanTbl,LPC_FILTERORDER*sizeof(float));
       memcpy((*iLBCenc_inst).lsfdeqold, lsfmeanTbl,LPC_FILTERORDER*sizeof(float));
       memset((*iLBCenc_inst).lpc_buffer, 0, (LPC_LOOKBACK+BLOCKL_MAX)*sizeof(float));
       memset((*iLBCenc_inst).hpimem, 0, 4*sizeof(float));
#endif
	   //gd
#if V_INT_E
	   memset((*iLBCenc_inst).i_anaMem, 0, LPC_FILTERORDER*sizeof(int));
       memcpy((*iLBCenc_inst).i_lsfold,    i_lsfmeanTbl,LPC_FILTERORDER*sizeof(int));
       memcpy((*iLBCenc_inst).i_lsfdeqold, i_lsfmeanTbl,LPC_FILTERORDER*sizeof(int));
       memset(iLBCenc_inst->i_lpc_buffer, 0, (LPC_LOOKBACK+BLOCKL_MAX)*sizeof(int));
       memset((*iLBCenc_inst).i_hpimem, 0, 4*sizeof(int));

#endif
	   iLBCenc_inst->diff = STATE_LEN - iLBCenc_inst->state_short_len;

       return ((Word16)iLBCenc_inst->no_of_bytes);
   }
   
   /*----------------------------------------------------------------*
    *  main encoder function 
    *---------------------------------------------------------------*/
   
static int i_CompareEnergies(int *residual, int start_pos, iLBC_Enc_Inst_t *iLBCenc_inst)
{
	int en1, en2, exp, index1, index2;
	
	en1 = en2 = exp = 0;
	index1 = start_pos;
	index2 = index1+iLBCenc_inst->diff;
	do {
		en1 += residual[index1++]>>exp;
		en2 += residual[index2++]>>exp;
		if(unlikely((en1|en2) & 0x80000000 )) {
			en1 = (unsigned)en1>>1;
			en2 = (unsigned)en2>>1;
			exp++;
		}
	} while(index1<iLBCenc_inst->state_short_len+start_pos);
	return en1 > en2;
}
#if V_FLOAT_E
static int CompareEnergies(float *residual, int start_pos, int diff, int state_short_len)
{
	float en1, en2;
	int i, index1, index2;
	
	en1 = en2 = (float)0.0;
	index1 = start_pos;
	index2 = index1+diff;
	for (i = 0; i < state_short_len; i++) {
		en1 += residual[index1+i]*residual[index1+i];
		en2 += residual[index2+i]*residual[index2+i];
	}

	return en1 > en2;
}
#endif
#if 0

   	   for (i=0; i<iLBCenc_inst->nsub*SUBL; i++) {
		   sum+=(i_residual[i]*i_residual[i])>>exp_data;
		   while (sum & 0x80000000) {
				exp_data++;
				sum=(unsigned)sum>>1;
		   }
	   }
	   if(exp_data&1)	// exp odd ?
		   exp_data++;
	   exp_data>>=1;
	   if (exp_data>0) {
			for (i=0; i<iLBCenc_inst->nsub*SUBL; i++) {
				 i_residual[i]>>=exp_data;  
			}
	   }
#endif



   void iLBC_encode(
       unsigned char *bytes,           /* (o) encoded data bits iLBC */
#if V_FLOAT_E
	  float *block,					 /* (o) speech vector to encode */
#endif
#if V_INT_E
	  short *i_block,					 /* (o) speech vector to encode */
#endif
       iLBC_Enc_Inst_t *iLBCenc_inst   /* (i/o) the general encoder 
                                              state */
   ){
#if V_FLOAT_E      
       float data[BLOCKL_MAX];
       float residual[BLOCKL_MAX],   reverseResidual[BLOCKL_MAX];
       float reverseDecresidual[BLOCKL_MAX], mem[CB_MEML];
       float weightState[LPC_FILTERORDER];
       float syntdenum[NSUB_MAX*(LPC_FILTERORDER+1)]; 
       float weightdenum[NSUB_MAX*(LPC_FILTERORDER+1)]; 
       float decresidual[BLOCKL_MAX];
#endif
   	   int start;
       int state_first;
	   int gain_index[CB_NSTAGES*NASUB_MAX], extra_gain_index[CB_NSTAGES];
       int cb_index[CB_NSTAGES*NASUB_MAX],extra_cb_index[CB_NSTAGES];
#if 0
       int i_start;
	   int i_cb_index[CB_NSTAGES*NASUB_MAX], i_gain_index[CB_NSTAGES*NASUB_MAX];
       int i_extra_gain_index[CB_NSTAGES],i_extra_cb_index[CB_NSTAGES];
       int i_state_first;
#endif

#if V_INT_E
       int* i_residual=iLBCenc_inst->i_residual;
       int* i_reverseResidual=iLBCenc_inst->i_reverseResidual;
       int* i_residual_squared=iLBCenc_inst->i_residual_squared;
       int* i_reverseDecresidual=iLBCenc_inst->i_reverseDecresidual;
       int* i_mem=iLBCenc_inst->i_mem;
       int* i_syntdenum=iLBCenc_inst->i_syntdenum;
       int* i_weightdenum=iLBCenc_inst->i_weightdenum;
       int* i_decresidual=iLBCenc_inst->i_decresidual;
	   int  max=0, fac, res=0, absVal;
#endif   
	   int idxForMax;
       int *idxVec=iLBCenc_inst->idxVec;
       int n, k, meml_gotten, Nfor, Nback, i, pos,idx;
       int lsf_i[LSF_NSPLIT*LPC_N_MAX];
       unsigned char *pbytes;
       int start_pos;
       int ulp, firstpart;
       int subcount, subframe, sc_stages, sf_start;

       memset(i_residual, 0, BLOCKL_MAX*sizeof(int));
       memset(i_reverseResidual, 0, BLOCKL_MAX*sizeof(int));
       memset(i_residual_squared, 0, BLOCKL_MAX*sizeof(int));
       memset(i_reverseDecresidual, 0, BLOCKL_MAX*sizeof(int));
       memset(i_mem, 0, CB_MEML*sizeof(int));
       memset(i_syntdenum, 0, NSUB_MAX*(LPC_FILTERORDER+1));
       memset(i_weightdenum, 0, NSUB_MAX*(LPC_FILTERORDER+1));
       memset(i_decresidual, 0, BLOCKL_MAX*sizeof(int));
       memset(idxVec, 0, STATE_LEN*sizeof(int));
   

       /* high pass filtering of input signal if such is not done prior to calling this function */
		/* take hp from G.729 */
#if V_FLOAT_E
       hpInput(block, iLBCenc_inst->blockl, data, (*iLBCenc_inst).hpimem);
#endif
#if V_INT_E
   	   iLBCenc_inst->norm_e=0;
	   i_hpInput(i_block, iLBCenc_inst);

#endif   
#if V_INT_E
   	   for (i=0; i<iLBCenc_inst->blockl; i++) {
		   absVal=L_abs(iLBCenc_inst->i_data[i]);
		   res+=absVal;
		   if (absVal>max) {
				max=absVal;
		   }
	   }
	   res/=iLBCenc_inst->blockl;

	   if (res>6000) {
			fac=max/12000;
			do {
				fac>>=1;
				iLBCenc_inst->norm_e++;
			}
			while(fac>0);
            i = 0;
            do {
				iLBCenc_inst->i_data[i]>>=iLBCenc_inst->norm_e;
			}while(++i<iLBCenc_inst->blockl);
   	   }
#endif

	   /* otherwise simply copy */
/*	    for( k=0 ; k<iLBCenc_inst->blockl ; k++ )
		   iLBCenc_inst->i_data[k] = (int)(i_block[k]+.75);
*/	   
       /* LPC of hp filtered input data */
       LPCencode(
#if V_FLOAT_E
		   syntdenum, weightdenum, data,
#endif
#if V_INT_E
		   i_syntdenum, i_weightdenum, 
#endif
		   lsf_i, iLBCenc_inst
 	   );
       /* inverse filter to get residual */
	   n=0;
	   idx=0;
	   do {
#if V_FLOAT_E
             anaFilter(&data[idx], &syntdenum[n], 
               SUBL, &residual[idx], iLBCenc_inst->anaMem);
#endif
#if V_INT_E
           i_anaFilter(&iLBCenc_inst->i_data[idx], &i_syntdenum[n],&i_residual[idx], 
						iLBCenc_inst->i_anaMem, iLBCenc_inst->norm_e);
#endif
			idx+=SUBL;
	   }while ((n+=(LPC_FILTERORDER+1))<iLBCenc_inst->nsub*11);
#if V_FLOAT_E   
		/* find state location */
         start =   FrameClassify(iLBCenc_inst, residual);
#endif
#if V_INT_E
		/* precalc residual squared cause its used for i_FrameClassify and i_CompareEnergies */
		 k=0;
		 do {
			i_residual_squared[k] = (i_residual[k] * i_residual[k]);
		 } while((++k)<iLBCenc_inst->blockl);

	   start = i_FrameClassify(iLBCenc_inst, i_residual_squared);

#endif
#if 0
	   start = i_start;
#endif
#if 0
	   if( start != i_start ) {
		   __asm int 3;
	   }
#endif  
       /* check if state should be in first or last part of the two subframes */
	   /* diff = 80 - 57 or 58 -> = 23 or 22 */
	   /* Quadrate vorberechnen, da auch von FrameClassify verwendet */
		start_pos = (start-1)*SUBL;
#if V_FLOAT_E
		  state_first =   CompareEnergies(  residual,         start_pos, iLBCenc_inst->diff, iLBCenc_inst->state_short_len);
#endif
#if V_INT_E 
		  state_first = i_CompareEnergies(i_residual_squared, start_pos, iLBCenc_inst);
#endif
#if 0
		  state_first = i_state_first;
#endif
#if 0
		if( i_state_first!=state_first ) {
		   __asm int 3;
		}
#endif
		if( state_first==0 )
			start_pos += iLBCenc_inst->diff;
   
		idx=(start-1)*11;
       /* scalar quantization of state */
       StateSearchW(iLBCenc_inst, 
#if V_FLOAT_E
		   &residual[start_pos], 
           &syntdenum[(start-1)*(LPC_FILTERORDER+1)], 
           &weightdenum[(start-1)*(LPC_FILTERORDER+1)],
#endif
#if V_INT_E
		   &i_residual[start_pos], 
           &i_syntdenum[idx], 
           &i_weightdenum[idx], 
#endif
		   &idxForMax, 
           idxVec, state_first);
#if V_FLOAT_E   
       StateConstructW(idxForMax, idxVec, 
           &syntdenum[(start-1)*(LPC_FILTERORDER+1)], 
           &decresidual[start_pos], iLBCenc_inst->state_short_len);
#endif
#if V_INT_E
       i_StateConstructW(idxForMax, idxVec, 
           &i_syntdenum[idx], 
           &i_decresidual[start_pos], iLBCenc_inst->state_short_len, iLBCenc_inst->norm_e, iLBCenc_inst->tmpbuf,iLBCenc_inst->foutbuf);
#endif

       /* predictive quantization in state */
       if (state_first) { /* put adaptive part in the end */
           /* setup memory */
#if V_FLOAT_E
           memset(mem, 0, (CB_MEML-iLBCenc_inst->state_short_len)*sizeof(float));
           memcpy(mem+CB_MEML-iLBCenc_inst->state_short_len,decresidual+start_pos, iLBCenc_inst->state_short_len*sizeof(float));
           memset(weightState, 0, LPC_FILTERORDER*sizeof(float));
#endif
#if V_INT_E
           memset(i_mem, 0, (CB_MEML-iLBCenc_inst->state_short_len)*sizeof(int));
           memcpy(i_mem+CB_MEML-iLBCenc_inst->state_short_len, i_decresidual+start_pos, iLBCenc_inst->state_short_len*sizeof(int));
#endif
#if V_INT_E
		   /* encode sub-frames */
           i_iCBSearch(iLBCenc_inst, extra_cb_index, extra_gain_index,
               &i_residual[start_pos+iLBCenc_inst->state_short_len], i_mem+CB_MEML-stMemLTbl,
               stMemLTbl, iLBCenc_inst->diff, &i_weightdenum[start*11],0);
#endif
#if V_FLOAT_E
		   /* encode sub-frames */
           iCBSearch(iLBCenc_inst, extra_cb_index, extra_gain_index, 
               &residual[start_pos+iLBCenc_inst->state_short_len], 
               mem+CB_MEML-stMemLTbl,
               stMemLTbl, iLBCenc_inst->diff, CB_NSTAGES, 
               &weightdenum[start*(LPC_FILTERORDER+1)], 
               weightState,0);
#endif
#if V_FLOAT_E
           /* construct decoded vector */
           iCBConstruct(
               &decresidual[start_pos+iLBCenc_inst->state_short_len],
               extra_cb_index, extra_gain_index, 
               mem+CB_MEML-stMemLTbl, 
               stMemLTbl, iLBCenc_inst->diff, CB_NSTAGES);
#endif
#if V_INT_E
	       /* construct decoded vector */
           i_iCBConstruct(
			   &i_decresidual[start_pos+iLBCenc_inst->state_short_len],
			   extra_cb_index, extra_gain_index, 
			   i_mem+CB_MEML-stMemLTbl, 
			   stMemLTbl, iLBCenc_inst->diff, iLBCenc_inst->tmpbuff1, iLBCenc_inst->tmpbuff2);
#endif
#if INT_TEST_ENC
		   for (k=start_pos+iLBCenc_inst->state_short_len; k<diff+start_pos+iLBCenc_inst->state_short_len; k++) {
				decresidual[k]=(float)i_decresidual[k];
		   }
#endif

	   } 
       else { /* put adaptive part in the beginning */
           
           /* create reversed vectors for prediction */
		   idx=(start+1)*SUBL-1-(iLBCenc_inst->state_short_len);
		   k=0;
		   do {
#if V_FLOAT_E
               reverseResidual[k] = residual[(start+1)*SUBL-1-(k+iLBCenc_inst->state_short_len)];
#endif
#if V_INT_E
			   i_reverseResidual[k] = i_residual[idx--];
#endif
           }while ((++k)<iLBCenc_inst->diff);
           
           /* setup memory */
   
           meml_gotten = iLBCenc_inst->state_short_len;
		   k=0;
		   do {
#if V_FLOAT_E
               mem[CB_MEML-1-k] = decresidual[start_pos + k];
#endif
#if V_INT_E
			   i_mem[CB_MEML-1-k] = i_decresidual[start_pos + k];
#endif
		   } while((++k)<meml_gotten);
#if V_FLOAT_E
           memset(mem, 0, (CB_MEML-k)*sizeof(float));
           memset(weightState, 0, LPC_FILTERORDER*sizeof(float));
#endif
#if V_INT_E
		   memset(i_mem, 0, (CB_MEML-k)*sizeof(int));
#endif
           /* encode sub-frames */
#if V_INT_E      
		   i_iCBSearch(iLBCenc_inst, extra_cb_index, extra_gain_index, 
        	   i_reverseResidual, i_mem+CB_MEML-stMemLTbl, stMemLTbl, 
               iLBCenc_inst->diff, &i_weightdenum[(start-1)*11],0);
#endif
#if V_FLOAT_E
           iCBSearch(iLBCenc_inst, extra_cb_index, extra_gain_index, 
               reverseResidual, mem+CB_MEML-stMemLTbl,
			   stMemLTbl, 
               iLBCenc_inst->diff, CB_NSTAGES, 
               &weightdenum[(start-1)*(LPC_FILTERORDER+1)], 
               weightState, 0);
#endif

           /* construct decoded vector */
#if V_FLOAT_E
           iCBConstruct(reverseDecresidual, extra_cb_index, 
               extra_gain_index, mem+CB_MEML-stMemLTbl, stMemLTbl, 
               iLBCenc_inst->diff, CB_NSTAGES);
#endif

#if V_INT_E
            /* construct decoded vector */
           i_iCBConstruct(i_reverseDecresidual, extra_cb_index, 
               extra_gain_index, i_mem+CB_MEML-stMemLTbl, stMemLTbl, 
               iLBCenc_inst->diff, iLBCenc_inst->tmpbuff1, iLBCenc_inst->tmpbuff2);
#endif

#if INT_TEST_ENC
		   for (k=0; k<iLBCenc_inst->diff; k++) {
				reverseDecresidual[k]=(float)i_reverseDecresidual[k];
		   }
#endif

		   /* get decoded residual from reversed vector */
		   k=0;
		   idx=start_pos-1;
           do {
#if V_FLOAT_E
               decresidual[start_pos-1-k] = reverseDecresidual[k];
#endif
#if V_INT_E
               i_decresidual[idx--] = i_reverseDecresidual[k];
#endif
           }while((++k)<iLBCenc_inst->diff);
       }
   
       /* counter for predicted sub-frames */
   
       subcount=0;
       sc_stages=0;
   
       /* forward prediction of sub-frames */
   
       Nfor = iLBCenc_inst->nsub-start-1;
   
       
       if ( Nfor > 0 ) {
           
           /* setup memory */
 #if V_FLOAT_E
           memset(mem, 0, (CB_MEML-STATE_LEN)*sizeof(float));
           memcpy(mem+CB_MEML-STATE_LEN, decresidual+(start-1)*SUBL, STATE_LEN*sizeof(float));
           memset(weightState, 0, LPC_FILTERORDER*sizeof(float));
#endif
#if V_INT_E
           memset(i_mem, 0, (CB_MEML-STATE_LEN)*sizeof(int));
           memcpy(i_mem+CB_MEML-STATE_LEN, i_decresidual+(start-1)*SUBL, STATE_LEN*sizeof(int));
#endif

           /* loop over sub-frames to encode */
		   subframe=0;
		   do {
#if V_INT_E
              sf_start=(start+1+subframe)*SUBL;
			   i_iCBSearch(iLBCenc_inst, cb_index+sc_stages, gain_index+sc_stages, &i_residual[sf_start], 
                   i_mem+CB_MEML-i_memLf, i_memLf, SUBL, 
				   &i_weightdenum[(start+1+subframe)*11], subcount+1);
#endif
#if V_FLOAT_E
               /* encode sub-frame */
               iCBSearch(iLBCenc_inst, cb_index+subcount*CB_NSTAGES, 
                   gain_index+subcount*CB_NSTAGES, 
                   &residual[(start+1+subframe)*SUBL], 
                   mem+CB_MEML-i_memLf, 
                   i_memLf, SUBL, CB_NSTAGES, 
                   &weightdenum[(start+1+subframe)*(LPC_FILTERORDER+1)],
                   weightState, subcount+1);
#endif
 

#if V_FLOAT_E
               /* construct decoded vector */
               iCBConstruct(&decresidual[(start+1+subframe)*SUBL], 
                   cb_index+subcount*CB_NSTAGES, 
                   gain_index+subcount*CB_NSTAGES, 
                   mem+CB_MEML-i_memLf, 
                   memLfTbl[subcount], SUBL, CB_NSTAGES);
#endif
#if V_INT_E
               i_iCBConstruct(&i_decresidual[sf_start], 
                   cb_index+sc_stages, 
                   gain_index+sc_stages, 
                   i_mem+CB_MEML-i_memLf, 
                   i_memLf, SUBL, iLBCenc_inst->tmpbuff1, iLBCenc_inst->tmpbuff2);
#endif
#if INT_TEST_ENC		//	int --> float
			   for (k=(start+1+subframe)*SUBL; k<(start+2+subframe)*SUBL; k++) {
					decresidual[k]=(float)i_decresidual[k];
			   }
#endif
#if V_FLOAT_E
			   /* update memory */
               memcpy(mem, mem+SUBL, (CB_MEML-SUBL)*sizeof(float));
               memcpy(mem+CB_MEML-SUBL, &decresidual[(start+1+subframe)*SUBL], SUBL*sizeof(float));
               memset(weightState, 0, LPC_FILTERORDER*sizeof(float));
#endif
#if V_INT_E
			   memcpy(i_mem, i_mem+SUBL, (CB_MEML-SUBL)*sizeof(int));
               memcpy(i_mem+CB_MEML-SUBL, &i_decresidual[sf_start], SUBL*sizeof(int));
#endif
               subcount++;
			   sc_stages+=CB_NSTAGES;
           } while ((++subframe)<Nfor);
       }
       
   
       /* backward prediction of sub-frames */
   
       Nback = start-1;
   
       
       if ( Nback > 0 ) {
                  
           /* create reverse order vectors */
		   idx=(start-1)*SUBL-1;
		   n=0;           
		   do{
#if V_FLOAT_E
                reverseResidual[n] = residual[idx-n];
                reverseDecresidual[n] = decresidual[idx-n];
#endif
#if V_INT_E
                i_reverseResidual[n] = i_residual[idx-n];
                i_reverseDecresidual[n] = i_decresidual[idx-n];
#endif
           } while((++n)<Nback*SUBL);
   
           /* setup memory */
   
           meml_gotten = SUBL*(iLBCenc_inst->nsub+1-start);
   
           
           if ( meml_gotten > CB_MEML ) { 
               meml_gotten=CB_MEML;
           }
		   idx++;
           for (k=0; k<meml_gotten; k++) { 
#if V_FLOAT_E
               mem[CB_MEML-1-k] = decresidual[idx + k];
#endif
#if V_INT_E
               i_mem[CB_MEML-1-k] = i_decresidual[idx + k];
#endif
		   } 
#if V_FLOAT_E
           memset(mem, 0, (CB_MEML-k)*sizeof(float));
           memset(weightState, 0, LPC_FILTERORDER*sizeof(float));
#endif
#if V_INT_E
           memset(i_mem, 0, (CB_MEML-k)*sizeof(int));
#endif
           /* loop over sub-frames to encode */
		   subframe=0;
		   sf_start=0;
		   do { 
               /* encode sub-frame */
#if V_INT_E
               i_iCBSearch(iLBCenc_inst, cb_index+sc_stages, gain_index+sc_stages, &i_reverseResidual[sf_start], 
                   i_mem+CB_MEML-i_memLf, i_memLf, SUBL,                    
                   &i_weightdenum[(start-2-subframe)*11], subcount+1);
#endif
#if V_FLOAT_E
               iCBSearch(iLBCenc_inst, cb_index+subcount*CB_NSTAGES, 
                   gain_index+subcount*CB_NSTAGES, 
                   &reverseResidual[subframe*SUBL], 
                   mem+CB_MEML-memLfTbl[subcount], 
                   memLfTbl[subcount], SUBL, CB_NSTAGES, 
                   &weightdenum[(start-2-subframe)*(LPC_FILTERORDER+1)], 
                   weightState, subcount+1);
#endif
               
			   /* construct decoded vector */
#if V_FLOAT_E
			   iCBConstruct(&reverseDecresidual[subframe*SUBL], 
                   cb_index+subcount*CB_NSTAGES, 
                   gain_index+subcount*CB_NSTAGES, 
                   mem+CB_MEML-memLfTbl[subcount], 
                   memLfTbl[subcount], SUBL, CB_NSTAGES);
#endif
#if V_INT_E

			   i_iCBConstruct(&i_reverseDecresidual[sf_start], 
                   cb_index+sc_stages, 
                   gain_index+sc_stages, 
                   i_mem+CB_MEML-i_memLf, 
                   i_memLf, SUBL, iLBCenc_inst->tmpbuff1, iLBCenc_inst->tmpbuff2);
#endif

#if INT_TEST_ENC	//	int --> float
			   for (k=(subframe*SUBL); k<(1+subframe)*SUBL; k++) {
					reverseDecresidual[k]=(float)i_reverseDecresidual[k];
			   }			
#endif
               /* update memory */
#if V_FLOAT_E
               memcpy(mem, mem+SUBL, (CB_MEML-SUBL)*sizeof(float));
               memcpy(mem+CB_MEML-SUBL, &reverseDecresidual[subframe*SUBL],SUBL*sizeof(float));
               memset(weightState, 0, LPC_FILTERORDER*sizeof(float));
#endif
#if V_INT_E
               memcpy(i_mem, i_mem+SUBL, (CB_MEML-SUBL)*sizeof(int));
               memcpy(i_mem+CB_MEML-SUBL, &i_reverseDecresidual[sf_start],SUBL*sizeof(int));
#endif

			   sc_stages+=CB_NSTAGES;
               subcount++;
               sf_start+=SUBL;
   
           } while ((++subframe)<Nback);
   
           /* get decoded residual from reversed vector */
		   idx=SUBL*Nback-1;
           for (i=0; i<=idx; i++) {
#if V_FLOAT_E
               decresidual[SUBL*Nback - i - 1] = reverseDecresidual[i];
#endif
#if V_INT_E
               i_decresidual[idx - i] = i_reverseDecresidual[i];
#endif
           }
       }
       /* end encoding part */
   
       /* adjust index */
       index_conv_enc(cb_index);
   
       /* pack bytes */
   
       pbytes=bytes;
       pos=0;
   
       /* LSF */
       k=0;
       do {
           packsplit(lsf_i[k], &firstpart, &lsf_i[k], iLBCenc_inst->ULP_inst->lsf_bits[k],
                     iLBCenc_inst->ULP_inst->lsf_bits[k]);
           dopack( &pbytes, firstpart, iLBCenc_inst->ULP_inst->lsf_bits[k], &pos);
       } while((++k)<LSF_NSPLIT*iLBCenc_inst->lpc_n);

       /* Start block info */
       packsplit(start, &firstpart, &start, iLBCenc_inst->ULP_inst->start_bits,  
                 iLBCenc_inst->ULP_inst->start_bits);
       dopack( &pbytes, firstpart, iLBCenc_inst->ULP_inst->start_bits, &pos);

       packsplit(state_first, &firstpart, &state_first, iLBCenc_inst->ULP_inst->startfirst_bits, 
                 iLBCenc_inst->ULP_inst->startfirst_bits);
       dopack( &pbytes, firstpart, iLBCenc_inst->ULP_inst->startfirst_bits, &pos);

       packsplit(idxForMax, &firstpart, &idxForMax,iLBCenc_inst->ULP_inst->scale_bits, 
                 iLBCenc_inst->ULP_inst->scale_bits);
       dopack( &pbytes, firstpart, iLBCenc_inst->ULP_inst->scale_bits, &pos);

       /* loop over the 3 ULP classes */
	   ulp=0;

       do {
           /* Start block info */
   		   k=0;
           do{
               packsplit(idxVec[k], &firstpart, idxVec+k, iLBCenc_inst->ULP_inst->state_bits[ulp], 
                   iLBCenc_inst->ULP_inst->state_bits[ulp]+iLBCenc_inst->ULP_inst->state_bits[ulp+1]+
                   iLBCenc_inst->ULP_inst->state_bits[ulp+2]);
               dopack( &pbytes, firstpart, iLBCenc_inst->ULP_inst->state_bits[ulp], &pos);
           }while ((++k)<iLBCenc_inst->state_short_len);
   
           /* 23/22 (20ms/30ms) sample block */
		   k=0;
           do{
               packsplit(extra_cb_index[k], &firstpart,extra_cb_index+k, iLBCenc_inst->ULP_inst->extra_cb_index[k][ulp], 
                   iLBCenc_inst->ULP_inst->extra_cb_index[k][ulp]+iLBCenc_inst->ULP_inst->extra_cb_index[k][ulp+1]+
                   iLBCenc_inst->ULP_inst->extra_cb_index[k][ulp+2]);
               dopack( &pbytes, firstpart, iLBCenc_inst->ULP_inst->extra_cb_index[k][ulp], &pos);
           }while((++k)<CB_NSTAGES);
		   k=0;
		   do {
               packsplit(extra_gain_index[k], &firstpart, extra_gain_index+k, 
                   iLBCenc_inst->ULP_inst->extra_cb_gain[k][ulp], iLBCenc_inst->ULP_inst->extra_cb_gain[k][ulp]+
                   iLBCenc_inst->ULP_inst->extra_cb_gain[k][ulp+1]+iLBCenc_inst->ULP_inst->extra_cb_gain[k][ulp+2]);
               dopack( &pbytes, firstpart, iLBCenc_inst->ULP_inst->extra_cb_gain[k][ulp], &pos);
           }while((++k)<CB_NSTAGES);
               
           /* The two/four (20ms/30ms) 40 sample sub-blocks */
		   i=0;
		   do {
			   k=0;
			   do {
                   packsplit(cb_index[i*CB_NSTAGES+k], &firstpart, cb_index+i*CB_NSTAGES+k, 
                       iLBCenc_inst->ULP_inst->cb_index[i][k][ulp], iLBCenc_inst->ULP_inst->cb_index[i][k][ulp]+
                       iLBCenc_inst->ULP_inst->cb_index[i][k][ulp+1]+iLBCenc_inst->ULP_inst->cb_index[i][k][ulp+2]);
                   dopack( &pbytes, firstpart, iLBCenc_inst->ULP_inst->cb_index[i][k][ulp], &pos);
               }while((++k)<CB_NSTAGES);
           } while ((++i)<iLBCenc_inst->nasub);
           i=0;
		   do {
			   k=0;
			   do {
                   packsplit(gain_index[i*CB_NSTAGES+k], &firstpart, gain_index+i*CB_NSTAGES+k, 
                       iLBCenc_inst->ULP_inst->cb_gain[i][k][ulp], iLBCenc_inst->ULP_inst->cb_gain[i][k][ulp]+
                       iLBCenc_inst->ULP_inst->cb_gain[i][k][ulp+1]+iLBCenc_inst->ULP_inst->cb_gain[i][k][ulp+2]);
                   dopack( &pbytes, firstpart, iLBCenc_inst->ULP_inst->cb_gain[i][k][ulp], &pos);
               }while ((++k)<CB_NSTAGES);
           }while((++i)<iLBCenc_inst->nasub);
       } while ((++ulp)<3);

       /* set the last bit to zero (otherwise the decoder 
          will treat it as a lost frame) */
       dopack( &pbytes, 0, 1, &pos);
   }
