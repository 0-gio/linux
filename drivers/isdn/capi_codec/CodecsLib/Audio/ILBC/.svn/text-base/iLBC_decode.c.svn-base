   
   /******************************************************************
   
       iLBC Speech Coder ANSI-C Source Code
   
       iLBC_decode.c 
   
       Copyright (C) The Internet Society (2004). 
       All Rights Reserved.
   
   ******************************************************************/
   
   #include "iLBC_define.h"
#if V_FLOAT_D
   #include <math.h>
//   #include <stdlib.h>
#endif

   #include "iLBC_decode.h"
   #include "StateConstructW.h"
   #include "LPCdecode.h"
   #include "iCBConstruct.h"
   #include "doCPLC.h"
   #include "helpfun.h"
   #include "constants.h"
   #include "enhancer.h"
   #include "hpOutput.h"
   #include "syntFilter.h"
   #include "basop.h"
   #include "packing.h"
   
   static void index_conv_dec(
       int *index          /* (i/o) Codebook indexes */
   ){
       int k=1;
   
       do {  
           if ((index[k]>=44)&&(index[k]<108)) {
               index[k]+=64;
           } else if ((index[k]>=108)&&(index[k]<128)) {
               index[k]+=128;
           } else {
               /* ERROR */
           }
       }while((++k)<CB_NSTAGES);
   }
   
   static void i_Decode(
       iLBC_Dec_Inst_t *iLBCdec_inst,  /* (i/o) the decoder state 
                                                structure */
       int *decresidual,             /* (o) decoded residual frame */
       int start,                      /* (i) location of start 
                                              state */
       int idxForMax,                  /* (i) codebook index for the 
                                              maximum value */
       int *idxVec,                /* (i) codebook indexes for the 
                                              samples  in the start 
                                              state */
       int *syntdenum,               /* (i) the decoded synthesis
                                              filter coefficients */
       int *cb_index,                  /* (i) the indexes for the 
                                              adaptive codebook */
       int *gain_index,            /* (i) the indexes for the 
                                              corresponding gains */
       int *extra_cb_index,        /* (i) the indexes for the 
                                              adaptive codebook part 
                                              of start state */
       int *extra_gain_index,          /* (i) the indexes for the 
                                              corresponding gains */
       int state_first                 /* (i) 1 if non adaptive part 
                                              of start state comes 
                                              first 0 if that part 
                                              comes last */
   );

   /*----------------------------------------------------------------*
    *  Initiation of decoder instance.
    *---------------------------------------------------------------*/
   
   Word16 initDecode(                   /* (o) Number of decoded 
                                              samples */
       iLBC_Dec_Inst_t *iLBCdec_inst,  /* (i/o) Decoder instance */
       int mode,                       /* (i) frame size mode */
       int use_enhancer                /* (i) 1 to use enhancer
                                              0 to run without 
                                                enhancer */
   ){
       int i;
   
       iLBCdec_inst->mode = mode;
   
       if (mode==30) {
           iLBCdec_inst->blockl = BLOCKL_30MS;
           iLBCdec_inst->nsub = NSUB_30MS;
           iLBCdec_inst->nasub = NASUB_30MS;
           iLBCdec_inst->lpc_n = LPC_N_30MS;
           iLBCdec_inst->no_of_bytes = NO_OF_BYTES_30MS;
           iLBCdec_inst->no_of_words = NO_OF_WORDS_30MS;
           iLBCdec_inst->state_short_len=STATE_SHORT_LEN_30MS;
           /* ULP init */
           iLBCdec_inst->ULP_inst=&ULP_30msTbl;
       }
       else if (mode==20) {
           iLBCdec_inst->blockl = BLOCKL_20MS;
           iLBCdec_inst->nsub = NSUB_20MS;
           iLBCdec_inst->nasub = NASUB_20MS;
           iLBCdec_inst->lpc_n = LPC_N_20MS;
           iLBCdec_inst->no_of_bytes = NO_OF_BYTES_20MS;
           iLBCdec_inst->no_of_words = NO_OF_WORDS_20MS;
           iLBCdec_inst->state_short_len=STATE_SHORT_LEN_20MS;
           /* ULP init */
           iLBCdec_inst->ULP_inst=&ULP_20msTbl;
       }
#ifdef WIN32
       else {
           assert(0);
       }
#endif
	       iLBCdec_inst->diff = STATE_LEN - iLBCdec_inst->state_short_len;

#if V_FLOAT_D   
       memset(iLBCdec_inst->syntMem, 0, LPC_FILTERORDER*sizeof(float));
       memcpy((*iLBCdec_inst).lsfdeqold, lsfmeanTbl, LPC_FILTERORDER*sizeof(float));

   
       memset(iLBCdec_inst->old_syntdenum, 0, ((LPC_FILTERORDER + 1)*NSUB_MAX)*sizeof(float));
       for (i=0; i<NSUB_MAX; i++)
           iLBCdec_inst->old_syntdenum[i*(LPC_FILTERORDER+1)]=1.0;
 
       memset(iLBCdec_inst->prevLpc+1,0, LPC_FILTERORDER*sizeof(float));
       memset(iLBCdec_inst->prevResidual, 0, BLOCKL_MAX*sizeof(float));
   
       memset(iLBCdec_inst->hpomem, 0, 4*sizeof(float));
   
       memset(iLBCdec_inst->enh_buf, 0, ENH_BUFL*sizeof(float));
       for (i=0;i<ENH_NBLOCKS_TOT;i++) 
           iLBCdec_inst->enh_period[i]=(float)40.0;
   
#endif

	   iLBCdec_inst->seed=777;
       iLBCdec_inst->use_enhancer = use_enhancer;
       iLBCdec_inst->last_lag = 20;
       iLBCdec_inst->prevLag = 120;
       iLBCdec_inst->consPLICount = 0;
       iLBCdec_inst->prevPLI = 0;
       iLBCdec_inst->prev_enh_pl = 0;

	// int
#if V_INT_D
	   memset(iLBCdec_inst->i_syntMem, 0, LPC_FILTERORDER*sizeof(int));
       memcpy((*iLBCdec_inst).i_lsfdeqold, i_lsfmeanTbl, LPC_FILTERORDER*sizeof(int));
   
       memset(iLBCdec_inst->i_old_syntdenum, 0, ((LPC_FILTERORDER + 1)*NSUB_MAX)*sizeof(int));
	   
	   i=0;
	   do {
          iLBCdec_inst->i_old_syntdenum[i*(LPC_FILTERORDER+1)]=(1<<LSF_S_W)-1;
	   } while ((++i)<NSUB_MAX);

       iLBCdec_inst->i_per = 0;
       iLBCdec_inst->i_prevLpc[0] = 1;

       memset(iLBCdec_inst->i_prevLpc+1,0, LPC_FILTERORDER*sizeof(int));
       memset(iLBCdec_inst->i_prevResidual, 0, BLOCKL_MAX*sizeof(int));
   
       memset(iLBCdec_inst->i_hpomem, 0, 4*sizeof(int));
       memset(iLBCdec_inst->norm_d,0,4*sizeof(int));

       memset(iLBCdec_inst->i_enh_buf, 0, ENH_BUFL*sizeof(int));
       for (i=0;i<ENH_NBLOCKS_TOT;i++) 
           iLBCdec_inst->i_enh_period[i]=(int)40;
#endif   

       return ((Word16)iLBCdec_inst->blockl);
   }
   
   /*----------------------------------------------------------------*
    *  frame residual decoder function (subrutine to iLBC_decode) 
    *---------------------------------------------------------------*/
#if V_FLOAT_D   
   void Decode(
       iLBC_Dec_Inst_t *iLBCdec_inst,  /* (i/o) the decoder state 
                                                structure */
       float *decresidual,             /* (o) decoded residual frame */

       int start,                      /* (i) location of start 
                                              state */
       int idxForMax,                  /* (i) codebook index for the 
                                              maximum value */
       int *idxVec,                /* (i) codebook indexes for the 
                                              samples  in the start 
                                              state */
       float *syntdenum,               /* (i) the decoded synthesis
                                              filter coefficients */
       int *cb_index,                  /* (i) the indexes for the 
                                              adaptive codebook */
       int *gain_index,            /* (i) the indexes for the 
                                              corresponding gains */
       int *extra_cb_index,        /* (i) the indexes for the 
                                              adaptive codebook part 
                                              of start state */
       int *extra_gain_index,          /* (i) the indexes for the 
                                              corresponding gains */
       int state_first                 /* (i) 1 if non adaptive part 
                                              of start state comes 
                                              first 0 if that part 
                                              comes last */
   ){
       float reverseDecresidual[BLOCKL_MAX], mem[CB_MEML];
	   int k, meml_gotten, Nfor, Nback, i;
       int diff, start_pos;
       int subcount, subframe;
   
       diff = STATE_LEN - iLBCdec_inst->state_short_len;
       
       if (state_first == 1) {
           start_pos = (start-1)*SUBL;
       } else {
           start_pos = (start-1)*SUBL + diff;
       }
   
       /* decode scalar part of start state */
   
       StateConstructW(idxForMax, idxVec, &syntdenum[(start-1)*(LPC_FILTERORDER+1)], 
           &decresidual[start_pos], iLBCdec_inst->state_short_len);
       
       if (state_first) { /* put adaptive part in the end */
                   
           /* setup memory */
   
           memset(mem, 0, (CB_MEML-iLBCdec_inst->state_short_len)*sizeof(float));
           memcpy(mem+CB_MEML-iLBCdec_inst->state_short_len, 
               decresidual+start_pos, iLBCdec_inst->state_short_len*sizeof(float));
           /* construct decoded vector */
   
           iCBConstruct(&decresidual[start_pos+iLBCdec_inst->state_short_len],
               extra_cb_index, extra_gain_index, mem+CB_MEML-stMemLTbl, stMemLTbl, diff, CB_NSTAGES);
     
       } 
       else {/* put adaptive part in the beginning */
           
           /* create reversed vectors for prediction */
   
           for (k=0; k<diff; k++) {
               reverseDecresidual[k] = decresidual[(start+1)*SUBL-1-(k+iLBCdec_inst->state_short_len)];
		   }
           
           /* setup memory */
   
           meml_gotten = iLBCdec_inst->state_short_len;
           for (k=0; k<meml_gotten; k++){ 
               mem[CB_MEML-1-k] = decresidual[start_pos + k];
		   } 
           memset(mem, 0, (CB_MEML-k)*sizeof(float));
           /* construct decoded vector */
   
           iCBConstruct(reverseDecresidual, extra_cb_index, 
               extra_gain_index, mem+CB_MEML-stMemLTbl, stMemLTbl, diff, CB_NSTAGES);

           /* get decoded residual from reversed vector */
   
           for (k=0; k<diff; k++) {
               decresidual[start_pos-1-k] = reverseDecresidual[k];
		   }
       }
   
       /* counter for predicted sub-frames */
   
       subcount=0;
   
       /* forward prediction of sub-frames */
   
       Nfor = iLBCdec_inst->nsub-start-1;
       
       if ( Nfor > 0 ){
           
           /* setup memory */
   
           memset(mem, 0, (CB_MEML-STATE_LEN)*sizeof(float));
           memcpy(mem+CB_MEML-STATE_LEN, decresidual+(start-1)*SUBL, STATE_LEN*sizeof(float));
		   /* loop over sub-frames to encode */
           for (subframe=0; subframe<Nfor; subframe++) {
               
               /* construct decoded vector */
   
               iCBConstruct(&decresidual[(start+1+subframe)*SUBL], 
                   cb_index+subcount*CB_NSTAGES, gain_index+subcount*CB_NSTAGES, 
                   mem+CB_MEML-memLfTbl[subcount], memLfTbl[subcount], SUBL, CB_NSTAGES);
               /* update memory */
   
               memcpy(mem, mem+SUBL, (CB_MEML-SUBL)*sizeof(float));
               memcpy(mem+CB_MEML-SUBL, &decresidual[(start+1+subframe)*SUBL], SUBL*sizeof(float));
			   subcount++;
   
           }
   
       }
       
       /* backward prediction of sub-frames */
   
       Nback = start-1;
   
       if ( Nback > 0 ) {
   
           /* setup memory */
   
           meml_gotten = SUBL*(iLBCdec_inst->nsub+1-start);
           
           if ( meml_gotten > CB_MEML ) { 
               meml_gotten=CB_MEML;
           }
           for (k=0; k<meml_gotten; k++) { 
               mem[CB_MEML-1-k] = decresidual[(start-1)*SUBL + k];
		   }
           memset(mem, 0, (CB_MEML-k)*sizeof(float));
           /* loop over subframes to decode */
   
           for (subframe=0; subframe<Nback; subframe++) {
               
               /* construct decoded vector */
   
               iCBConstruct(&reverseDecresidual[subframe*SUBL], 
                   cb_index+subcount*CB_NSTAGES, gain_index+subcount*CB_NSTAGES, 
                   mem+CB_MEML-memLfTbl[subcount], memLfTbl[subcount], SUBL, CB_NSTAGES);
   
               /* update memory */
 
               memcpy(mem, mem+SUBL, (CB_MEML-SUBL)*sizeof(float));
               memcpy(mem+CB_MEML-SUBL, &reverseDecresidual[subframe*SUBL], SUBL*sizeof(float));
               subcount++;
           }
   
           /* get decoded residual from reversed vector */
   
		   for (i=0; i<SUBL*Nback; i++) {
               decresidual[SUBL*Nback - i - 1] = reverseDecresidual[i];
		   }
       }
   }
#endif
      /*----------------------------------------------------------------*
    *  frame residual decoder function (subrutine to iLBC_decode) 
    *---------------------------------------------------------------*/
#if V_INT_D   
   void i_Decode(
       iLBC_Dec_Inst_t *iLBCdec_inst,  /* (i/o) the decoder state 
                                                structure */
       int *decresidual,             /* (o) decoded residual frame */
       int start,                      /* (i) location of start 
                                              state */
       int idxForMax,                  /* (i) codebook index for the 
                                              maximum value */
       int *idxVec,                /* (i) codebook indexes for the 
                                              samples  in the start 
                                              state */
       int *syntdenum,               /* (i) the decoded synthesis
                                              filter coefficients */
       int *cb_index,                  /* (i) the indexes for the 
                                              adaptive codebook */
       int *gain_index,            /* (i) the indexes for the 
                                              corresponding gains */
       int *extra_cb_index,        /* (i) the indexes for the 
                                              adaptive codebook part 
                                              of start state */
       int *extra_gain_index,          /* (i) the indexes for the 
                                              corresponding gains */
       int state_first                 /* (i) 1 if non adaptive part 
                                              of start state comes 
                                              first 0 if that part 
                                              comes last */
   ){
       int* reverseDecresidual=iLBCdec_inst->reverseDecresidual;
       int* mem=iLBCdec_inst->mem;
       int k, meml_gotten, Nfor, Nback, i;
       int start_pos;
       int subcount, subframe;
   	   int max=0, fac, res=0, last_i;
	   int idx;
	   static const int MAX_BORDER=7000, BORDER=3000;

       memset(reverseDecresidual, 0, BLOCKL_MAX*sizeof(int)); 
       memset(mem, 0, CB_MEML*sizeof(int)); 
      
       if (state_first == 1) {
           start_pos = (start-1)*SUBL;
       } else {
           start_pos = (start-1)*SUBL + iLBCdec_inst->diff;
       }
   
       /* decode scalar part of start state */
   
       i_StateConstructW(idxForMax, idxVec, &syntdenum[(start-1)*(LPC_FILTERORDER+1)], 
           &decresidual[start_pos], iLBCdec_inst->state_short_len , 0, iLBCdec_inst->tmpbuf,iLBCdec_inst->foutbuf);
	   last_i=iLBCdec_inst->state_short_len+start_pos;
	   for (i=start_pos; i<last_i; i++) {
		   res+=L_abs(decresidual[i]);
		   if (L_abs(decresidual[i])>max) {
				max=L_abs(decresidual[i]);
		   }
	   }
	   res/=(iLBCdec_inst->state_short_len);

	   if (res>BORDER) {
			fac=max/MAX_BORDER;
			do {
				fac>>=1;
				iLBCdec_inst->norm_d[3]++;
			} while(fac>0);
			for (i=start_pos; i<last_i; i++) {
				decresidual[i]>>=iLBCdec_inst->norm_d[3];
			}
	   }

       if (state_first) { /* put adaptive part in the end */
                   
           /* setup memory */
   
           memset(mem, 0, (CB_MEML-iLBCdec_inst->state_short_len)*sizeof(int));
           memcpy(mem+CB_MEML-iLBCdec_inst->state_short_len, decresidual+start_pos, iLBCdec_inst->state_short_len*sizeof(int));
           
           /* construct decoded vector */
   
           i_iCBConstruct(&decresidual[start_pos+iLBCdec_inst->state_short_len],
               extra_cb_index, extra_gain_index, mem+CB_MEML-stMemLTbl, stMemLTbl, iLBCdec_inst->diff, iLBCdec_inst->tmpbuff1, iLBCdec_inst->tmpbuff2);
       
       } 
       else {/* put adaptive part in the beginning */
           
           /* create reversed vectors for prediction */
		   k=0;
		   idx=(start+1)*SUBL-1-iLBCdec_inst->state_short_len;
           do{
               reverseDecresidual[k] = decresidual[idx--];
           }while((++k)<iLBCdec_inst->diff);
           
           /* setup memory */
   
           meml_gotten = iLBCdec_inst->state_short_len;
		   k=0;
		   do { 
               mem[CB_MEML-1-k] = decresidual[start_pos + k];
           } while((++k)<meml_gotten);
           memset(mem, 0, (CB_MEML-k)*sizeof(int));
           
           /* construct decoded vector */
   
           i_iCBConstruct(reverseDecresidual, extra_cb_index, extra_gain_index, mem+CB_MEML-stMemLTbl, stMemLTbl, iLBCdec_inst->diff, iLBCdec_inst->tmpbuff1, iLBCdec_inst->tmpbuff2);
           
           /* get decoded residual from reversed vector */
		   k=0;
		   do {
               decresidual[start_pos-1-k] = reverseDecresidual[k];
           } while((++k)<iLBCdec_inst->diff);
       }
   
       /* counter for predicted sub-frames */
   
       subcount=0;
   
       /* forward prediction of sub-frames */
   
       Nfor = iLBCdec_inst->nsub-start-1;
       
       if ( Nfor > 0 ){
           
           /* setup memory */
   
           memset(mem, 0, (CB_MEML-STATE_LEN)*sizeof(int));
           memcpy(mem+CB_MEML-STATE_LEN, decresidual+(start-1)*SUBL, STATE_LEN*sizeof(int));
   
           /* loop over sub-frames to encode */
   
           for (subframe=0; subframe<Nfor; subframe++) {
               
               /* construct decoded vector */
   
               i_iCBConstruct(&decresidual[(start+1+subframe)*SUBL], cb_index+subcount*CB_NSTAGES, 
                   gain_index+subcount*CB_NSTAGES, mem+CB_MEML-i_memLf, 147, SUBL, iLBCdec_inst->tmpbuff1, iLBCdec_inst->tmpbuff2);
   
               /* update memory */
   
               memcpy(mem, mem+SUBL, (CB_MEML-SUBL)*sizeof(int));
               memcpy(mem+CB_MEML-SUBL, &decresidual[(start+1+subframe)*SUBL], SUBL*sizeof(int));
   
               subcount++;
   
           }
   
       }
       
       /* backward prediction of sub-frames */
   
       Nback = start-1;
   
       if ( Nback > 0 ) {
   
           /* setup memory */
   
           meml_gotten = SUBL*(iLBCdec_inst->nsub+1-start);
           
           if (unlikely(meml_gotten > CB_MEML)) { 
               meml_gotten=CB_MEML;
           }
		   idx=(start-1)*SUBL;
		   k=0;
		   do { 
               mem[CB_MEML-1-k] = decresidual[idx + k];
           }while ((++k)<meml_gotten);

           memset(mem, 0, (CB_MEML-k)*sizeof(int));
   
           /* loop over subframes to decode */
   
           for (subframe=0; subframe<Nback*SUBL; subframe+=SUBL) {
               
               /* construct decoded vector */
   
               i_iCBConstruct(&reverseDecresidual[subframe], 
                   cb_index+subcount*CB_NSTAGES, gain_index+subcount*CB_NSTAGES, 
                   mem+CB_MEML-i_memLf, i_memLf, SUBL, iLBCdec_inst->tmpbuff1, iLBCdec_inst->tmpbuff2);
   
               /* update memory */
   
               memcpy(mem, mem+SUBL, (CB_MEML-SUBL)*sizeof(int));
               memcpy(mem+CB_MEML-SUBL, &reverseDecresidual[subframe], SUBL*sizeof(int));
   
               subcount++;
           }
   
           /* get decoded residual from reversed vector */
   
           for (i=0; i<SUBL*Nback; i++)
               decresidual[SUBL*Nback - i - 1] = reverseDecresidual[i];
       }
   }
#endif


   /*----------------------------------------------------------------*
    *  main decoder function 
    *---------------------------------------------------------------*/
   void iLBC_decode( 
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
   ){
#if V_FLOAT_D
       float data[BLOCKL_MAX];
       float lsfdeq[LPC_FILTERORDER*LPC_N_MAX];
       float PLCresidual[BLOCKL_MAX], PLClpc[LPC_FILTERORDER + 1];
       float zeros[BLOCKL_MAX], one[LPC_FILTERORDER + 1];
       float cc, maxcc;
       float weightdenum[(LPC_FILTERORDER + 1)*NSUB_MAX];
       float syntdenum[NSUB_MAX*(LPC_FILTERORDER+1)]; 
       float decresidual[BLOCKL_MAX];
#endif
#if V_INT_D
       int* i_data=iLBCdec_inst->i_data;
	   int* i_lsfdeq=iLBCdec_inst->i_lsfdeq;
       int* i_PLCresidual=iLBCdec_inst->i_PLCresidual;
	   int i_PLClpc[LPC_FILTERORDER + 1];
       int* i_zeros=iLBCdec_inst->i_zeros;
	   int i_one[LPC_FILTERORDER + 1];
       unsigned int i_cc, i_maxcc;
       int* i_weightdenum=iLBCdec_inst->i_weightdenum;
       int* i_syntdenum=iLBCdec_inst->i_syntdenum; 
       int* i_decresidual=iLBCdec_inst->i_decresidual;
#endif       
	   int k, i, start, idxForMax, pos, lastpart, ulp, idx;
       int lag, ilag;
       int* idxVec=iLBCdec_inst->idxVec;
       int check;
       int gain_index[NASUB_MAX*CB_NSTAGES], extra_gain_index[CB_NSTAGES];
       int cb_index[CB_NSTAGES*NASUB_MAX], extra_cb_index[CB_NSTAGES];
       int lsf_i[LSF_NSPLIT*LPC_N_MAX];
       int state_first;
       int last_bit;
       const unsigned char *pbytes;
 
#if V_INT_D

       memset(i_data, 0, BLOCKL_MAX*sizeof(int));
       memset(i_PLCresidual, 0, BLOCKL_MAX*sizeof(int));
       memset(i_zeros, 0, BLOCKL_MAX*sizeof(int));
       memset(i_decresidual, 0, BLOCKL_MAX*sizeof(int));
       memset(i_lsfdeq, 0, LPC_FILTERORDER*LPC_N_MAX*sizeof(int));
       memset(i_weightdenum, 0, (LPC_FILTERORDER + 1)*NSUB_MAX*sizeof(int));
       memset(i_syntdenum, 0, NSUB_MAX*(LPC_FILTERORDER+1)*sizeof(int));
       memset(idxVec, 0, STATE_LEN*sizeof(int));

	   memcpy(iLBCdec_inst->norm_d,&iLBCdec_inst->norm_d[1],3*sizeof(int));
	   iLBCdec_inst->norm_d[3]=0;
#endif

       if (mode>0) { /* the data are good */
   
           /* decode data */
           
           pbytes=bytes;
           pos=0;
   
           /* Set everything to zero before decoding */
   		   memset(lsf_i,0,LSF_NSPLIT*LPC_N_MAX*sizeof(int));
           start=0;
           state_first=0;
           idxForMax=0;
		   memset(idxVec,0,iLBCdec_inst->state_short_len*sizeof(int));
		   memset(extra_cb_index,0,CB_NSTAGES*sizeof(int));
		   memset(extra_gain_index,0,CB_NSTAGES*sizeof(int));
           memset(cb_index,0,iLBCdec_inst->nasub*CB_NSTAGES*sizeof(int));
           memset(gain_index,0,iLBCdec_inst->nasub * CB_NSTAGES*sizeof(int));

           /* LSF */
           k=0;
           do {
               unpack( &pbytes, &lastpart, iLBCdec_inst->ULP_inst->lsf_bits[k], &pos);
               packcombine(&lsf_i[k], lastpart,iLBCdec_inst->ULP_inst->lsf_bits[k]);
           } while ((++k)<LSF_NSPLIT*iLBCdec_inst->lpc_n);

           /* Start block info */
           unpack( &pbytes, &lastpart, iLBCdec_inst->ULP_inst->start_bits, &pos);
           packcombine(&start, lastpart, iLBCdec_inst->ULP_inst->start_bits);

           unpack( &pbytes, &lastpart, iLBCdec_inst->ULP_inst->startfirst_bits, &pos);
           packcombine(&state_first, lastpart, iLBCdec_inst->ULP_inst->startfirst_bits);

           unpack( &pbytes, &lastpart, iLBCdec_inst->ULP_inst->scale_bits, &pos);
           packcombine(&idxForMax, lastpart, iLBCdec_inst->ULP_inst->scale_bits);

           /* loop over ULP classes */
		   ulp=0;
		   do {          
               /* Start block info */
			   k=0;
               do {
                   unpack( &pbytes, &lastpart, iLBCdec_inst->ULP_inst->state_bits[ulp], &pos);
                   packcombine(idxVec+k, lastpart,iLBCdec_inst->ULP_inst->state_bits[ulp]);
               } while ((++k)<iLBCdec_inst->state_short_len); 
   
               /* 23/22 (20ms/30ms) sample block */
			   k=0;
			   do {
                   unpack( &pbytes, &lastpart, iLBCdec_inst->ULP_inst->extra_cb_index[k][ulp], &pos);
                   packcombine(extra_cb_index+k, lastpart, iLBCdec_inst->ULP_inst->extra_cb_index[k][ulp]);
               } while  ((++k)<CB_NSTAGES);
			   k=0;
			   do {
                   unpack( &pbytes, &lastpart, iLBCdec_inst->ULP_inst->extra_cb_gain[k][ulp], &pos);
                   packcombine(extra_gain_index+k, lastpart, iLBCdec_inst->ULP_inst->extra_cb_gain[k][ulp]);
               }  while((++k)<CB_NSTAGES);
                   
               /* The two/four (20ms/30ms) 40 sample sub-blocks */
			   i=0;
			   do {
				   k=0;
				   do {
                       unpack( &pbytes, &lastpart, iLBCdec_inst->ULP_inst->cb_index[i][k][ulp], &pos);
                       packcombine(cb_index+i*CB_NSTAGES+k, lastpart, iLBCdec_inst->ULP_inst->cb_index[i][k][ulp]);
                   } while ((++k)<CB_NSTAGES);
               } while ((++i)<iLBCdec_inst->nasub);
               
			   i=0;
			   do {
				   k=0;
				   do {
                       unpack( &pbytes, &lastpart, iLBCdec_inst->ULP_inst->cb_gain[i][k][ulp], &pos);
                       packcombine(gain_index+i*CB_NSTAGES+k, lastpart, iLBCdec_inst->ULP_inst->cb_gain[i][k][ulp]);
                   } while ((++k)<CB_NSTAGES);
               } while ((++i)<iLBCdec_inst->nasub);
           } while ((++ulp)<3);

           /* Extract last bit. If it is 1 this indicates an 
              empty/lost frame */
           unpack( &pbytes, &last_bit, 1, &pos);
   
           /* Check for bit errors or empty/lost frames */
           if (start<1)
               mode = 0;
           else if (iLBCdec_inst->mode==20 && start>3)
               mode = 0;
           else if (iLBCdec_inst->mode==30 && start>5)
               mode = 0;
           else if (last_bit==1)
               mode = 0;
   
               /* adjust index */
               index_conv_dec(cb_index);
   
               /* decode the lsf */
#if V_FLOAT_D
               SimplelsfDEQ(lsfdeq, lsf_i, iLBCdec_inst->lpc_n);
#endif
#if V_INT_D
			   i_SimplelsfDEQ(i_lsfdeq, lsf_i, iLBCdec_inst->lpc_n);
#endif
#if INT_TEST_DEC  // int --> float
			   { int i;
			   for (i=0; i<20; i++) {
					lsfdeq[i]=(float)i_lsfdeq[i]*TWO_PI / (float)(LSF_ROOT_GRID*2*LSFCB_FACTOR);
			   }
			   }
#endif
#if V_FLOAT_D
               check=LSF_check(lsfdeq, LPC_FILTERORDER,iLBCdec_inst->lpc_n);
#endif
#if V_INT_D
			   check=i_LSF_check(i_lsfdeq, iLBCdec_inst->lpc_n);
#endif
#if INT_TEST_DEC
	   // int -> float
	   {   int i;
		   for( i=0 ; i<LPC_FILTERORDER*iLBCdec_inst->lpc_n ; i++ ) {
			   lsfdeq[i]=(float)i_lsfdeq[i] * TWO_PI / (float)(LSF_ROOT_GRID*2*LSFCB_FACTOR);
		   }
	   }
#endif

#if V_FLOAT_D
               DecoderInterpolateLSF(syntdenum, weightdenum, lsfdeq, LPC_FILTERORDER, iLBCdec_inst);
#endif
#if V_INT_D
               i_DecoderInterpolateLSF(i_syntdenum, i_weightdenum, i_lsfdeq, iLBCdec_inst);
#endif
#if INT_TEST_DEC
	   // int -> float
	   {	int i;
			int nsub = iLBCdec_inst->nsub;
			for( i=0 ; i<nsub*(LPC_FILTERORDER+1) ; i++ ) {
				syntdenum  [i]=(float)i_syntdenum  [i] /(1<<LSF_S_W);
				weightdenum[i]=(float)i_weightdenum[i] /(1<<LSF_S_W);
			}
	   }
#endif
#if V_FLOAT_D
               Decode(iLBCdec_inst, decresidual, start, idxForMax, 
                   idxVec, syntdenum, cb_index, gain_index, extra_cb_index, extra_gain_index, state_first);
#endif
#if V_INT_D 
 				memset(i_decresidual,0,sizeof(int)*BLOCKL_MAX);

               i_Decode(iLBCdec_inst, i_decresidual, start, idxForMax, 
                   idxVec, i_syntdenum, cb_index, gain_index, extra_cb_index, extra_gain_index, state_first);
#endif

               /* preparing the plc for a future loss! */
   
               doThePLC(
#if V_FLOAT_D
				   PLCresidual,  PLClpc, decresidual, 
                   syntdenum + (LPC_FILTERORDER + 1)*(iLBCdec_inst->nsub - 1), 
#endif
#if V_INT_D
				   i_PLCresidual, i_PLClpc, i_decresidual,  
				   i_syntdenum + (iLBCdec_inst->nsub - 1)*11,
#endif
				   0, iLBCdec_inst);
   
#if V_FLOAT_D        
               memcpy(decresidual, PLCresidual, iLBCdec_inst->blockl*sizeof(float));
#endif
#if V_INT_D
			   memcpy(i_decresidual, i_PLCresidual, iLBCdec_inst->blockl*sizeof(int));  // i_decresidual shift
#endif
       }
       
       else if (mode == 0) {
           /* the data is bad (either a PLC call
            * was made or a severe bit error was detected)
            */
           
           /* packet loss conceal */
#if V_FLOAT_D
           memset(zeros, 0, BLOCKL_MAX*sizeof(float));
           one[0] = 1;
           memset(one+1, 0, LPC_FILTERORDER*sizeof(float));
#endif
#if V_INT_D          
		   memset(i_zeros, 0, BLOCKL_MAX*sizeof(int)); 
           i_one[0] = 1;
           memset(i_one+1, 0, LPC_FILTERORDER*sizeof(int));
#endif          
           start=0;
           
           doThePLC(
#if V_FLOAT_D
			   PLCresidual,  PLClpc, zeros, one, 
#endif
#if V_INT_D
			   i_PLCresidual, i_PLClpc,  i_zeros,  i_one, 
#endif
			   1, iLBCdec_inst);
#if V_FLOAT_D
           memcpy(decresidual, PLCresidual, iLBCdec_inst->blockl*sizeof(float));
#endif
#if V_INT_D
		   memcpy(i_decresidual, i_PLCresidual, iLBCdec_inst->blockl*sizeof(int));
#endif           
		   idx=0;
		   i=0;
		   do {
#if V_FLOAT_D
               memcpy(syntdenum+(i*(LPC_FILTERORDER + 1)), PLClpc, (LPC_FILTERORDER + 1)*sizeof(float));
#endif
#if V_INT_D
			   memcpy(i_syntdenum+idx, i_PLClpc, (LPC_FILTERORDER + 1)*sizeof(int));
			   idx+= (LPC_FILTERORDER + 1);
#endif
		   }while((++i)< iLBCdec_inst->nsub);
       }
   
       if (iLBCdec_inst->use_enhancer == 1) {
   
           /* post filtering */
           
           iLBCdec_inst->last_lag = enhancerInterface(
#if V_FLOAT_D	   
			   data, decresidual, 
#endif
#if V_INT_D
			   i_data, i_decresidual,
#endif
			iLBCdec_inst);
   
           /* synthesis filtering */
           
           if (iLBCdec_inst->mode==20) {
               /* Enhancer has 40 samples delay */
#if V_FLOAT_D
               syntFilter(data , iLBCdec_inst->old_syntdenum + 
                   (iLBCdec_inst->nsub-1)*(LPC_FILTERORDER+1), SUBL, iLBCdec_inst->syntMem);
#endif
#if V_INT_D
			   i_syntFilter(i_data , iLBCdec_inst->i_old_syntdenum + 
                   (iLBCdec_inst->nsub-1)*11, iLBCdec_inst->i_syntMem);
#endif
			   i=0;
			   idx=SUBL;
			   do {
#if V_FLOAT_D
                   syntFilter(data + (i+1)*SUBL, syntdenum + i*11, SUBL, iLBCdec_inst->syntMem);
#endif
#if V_INT_D
				   i_syntFilter(i_data + idx, i_syntdenum + i*11, iLBCdec_inst->i_syntMem);
				   idx+=SUBL;
#endif
			  } while ((++i)< iLBCdec_inst->nsub-1);
         } else if (iLBCdec_inst->mode==30) {
               /* Enhancer has 80 samples delay */
#if V_FLOAT_D
                   syntFilter(data, iLBCdec_inst->old_syntdenum + 
                       (iLBCdec_inst->nsub-2)*(LPC_FILTERORDER+1), SUBL, iLBCdec_inst->syntMem);
                   syntFilter(data + SUBL, iLBCdec_inst->old_syntdenum + 
                       (1+iLBCdec_inst->nsub-2)*(LPC_FILTERORDER+1), SUBL, iLBCdec_inst->syntMem);
#endif
#if V_INT_D
				   i_syntFilter(i_data, iLBCdec_inst->i_old_syntdenum + 
                       (iLBCdec_inst->nsub-2)*11, iLBCdec_inst->i_syntMem);
				   i_syntFilter(i_data + SUBL, iLBCdec_inst->i_old_syntdenum + 
                       (1+iLBCdec_inst->nsub-2)*11, iLBCdec_inst->i_syntMem);
#endif
                idx=SUBL<<1;
				i=0;
				do{
#if V_FLOAT_D
                   syntFilter(data + (i+2)*SUBL, syntdenum + (i)*(LPC_FILTERORDER+1), SUBL,
                       iLBCdec_inst->syntMem);
#endif
#if V_INT_D
				   i_syntFilter(i_data + idx, i_syntdenum + i*11, iLBCdec_inst->i_syntMem);
				   idx+=SUBL;
#endif
			   } while((++i) < iLBCdec_inst->nsub-2) ;
		 }
      } else {	
   
           /* Find last lag */
#if V_FLOAT_D
           lag = 20;
           maxcc = xCorrCoef(&decresidual[BLOCKL_MAX-ENH_BLOCKL], &decresidual[BLOCKL_MAX-ENH_BLOCKL-lag], ENH_BLOCKL);
           
           for (ilag=21; ilag<120; ilag++) {
               cc = xCorrCoef(&decresidual[BLOCKL_MAX-ENH_BLOCKL], &decresidual[BLOCKL_MAX-ENH_BLOCKL-ilag], ENH_BLOCKL);
           
               if (cc > maxcc) {
                   maxcc = cc;
                   lag = ilag;
               }
           }
#endif
#if V_INT_D    // todo co target ist nicht initialisiert
		   lag = 20;
           i_maxcc = i_xCorrCoef(&i_decresidual[BLOCKL_MAX-ENH_BLOCKL], &i_decresidual[BLOCKL_MAX-ENH_BLOCKL-lag], ENH_BLOCKL);
           ilag=21;
           do{
               i_cc = i_xCorrCoef(&i_decresidual[BLOCKL_MAX-ENH_BLOCKL], &i_decresidual[BLOCKL_MAX-ENH_BLOCKL-ilag], ENH_BLOCKL);
           
               if (i_cc > i_maxcc) {
                   i_maxcc = i_cc;
                   lag = ilag;
               }
           }while ((++ilag)<120);
#endif
           iLBCdec_inst->last_lag = lag;
   
           /* copy data and run synthesis filter */
#if V_FLOAT_D
           memcpy(data, decresidual, iLBCdec_inst->blockl*sizeof(float));
#endif
#if V_INT_D
		   i=0;
		   do {
			   i_data[i]=i_decresidual[i]<<iLBCdec_inst->norm_d[3];
		   } while((++i)<iLBCdec_inst->blockl);
//		   memcpy(i_data, i_decresidual, iLBCdec_inst->blockl*sizeof(int));
#endif
		   i=0;
		   idx=0;
		   do {
#if V_FLOAT_D
               syntFilter(data + i*SUBL, syntdenum + i*(LPC_FILTERORDER+1), SUBL, iLBCdec_inst->syntMem);
#endif
#if V_INT_D
			   i_syntFilter(i_data + idx, i_syntdenum + i*11, iLBCdec_inst->i_syntMem);
			   idx+=SUBL;
#endif
		   }while((++i) < iLBCdec_inst->nsub);
       }
#if INT_TEST_DEC
	   { int i;
		   for (i=0; i<LPC_FILTERORDER; i++) {
				iLBCdec_inst->syntMem[i]=(float)iLBCdec_inst->i_syntMem[i];
		   }
	   }
#endif

       /* high pass filtering on output if desired, otherwise 
          copy to out */ 
  		/* take hp from G.729 */

#if V_FLOAT_D
	   hpOutput(data, iLBCdec_inst->blockl, decblock, iLBCdec_inst->hpomem);
#endif
#if V_INT_D
	   i_hpOutput(i_data, iLBCdec_inst, i_decblock);
#endif

#if 0
	   {
		int i;
			for (i=0; i<iLBCdec_inst->blockl; i++) {
				i_decblock[i]=(i_data[i]);
			}
	   }
#endif

	   /* memcpy(decblock,data,iLBCdec_inst->blockl*sizeof(float));*/
#if V_FLOAT_D  
       memcpy(iLBCdec_inst->old_syntdenum, syntdenum, iLBCdec_inst->nsub*(LPC_FILTERORDER+1)*sizeof(float));
#endif
#if V_INT_D
       memcpy(iLBCdec_inst->i_old_syntdenum, i_syntdenum, (LPC_FILTERORDER+1)*sizeof(int)*iLBCdec_inst->nsub);
#endif   
   
       if (mode==0) { /* PLC was used */
           iLBCdec_inst->prev_enh_pl=1;
       }
	   else
         iLBCdec_inst->prev_enh_pl=0;

   }
   
   
