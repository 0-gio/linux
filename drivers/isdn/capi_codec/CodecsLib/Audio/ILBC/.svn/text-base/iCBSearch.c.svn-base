   
   /******************************************************************
   
       iLBC Speech Coder ANSI-C Source Code
   
       iCBSearch.c 
   
       Copyright (C) The Internet Society (2004). 
       All Rights Reserved.
   
   ******************************************************************/
    #include "basop.h"
    #include "iLBC_define.h"

#if V_FLOAT_E
   #include <math.h>
    //#include <stdio.h>
    //#include <limits.h>
#endif
   #include "gainquant.h"
   #include "createCB.h"
   #include "iLBC_filter.h"
   #include "constants.h"
   #include "intops.h"
   #include "iCBSearch.h"

static const int search_rangeTbl[5][CB_NSTAGES]={{58,58,58}, {108,44,44}, 
               {108,108,108}, {108,108,108}, {108,108,108}};
static const int i_gain_sq5Tbl_d[32]={ 
		 23,	    92,	   207,
		369,	   576,	   829,
		1129,	  1474,	  1867,
		2304,	  2788,	  3318,
		3894,	  4516,	  5184,
		5898,	  6659,	  7465,
		8318,	  9216,	 10160,
		11152,	 12188,	 13272,
		14400,	 15574,	 16797,
		18063,	 19378,	 20736,
		22141,	 23593
	};

/*----------------------------------------------------------------*
    *  Search routine for codebook encoding and gain quantization.
    *---------------------------------------------------------------*/
#if V_FLOAT_E
void iCBSearch(
       iLBC_Enc_Inst_t *iLBCenc_inst, 
                           /* (i) the encoder state structure */
       int *index,         /* (o) Codebook indices */
       int *gain_index,/* (o) Gain quantization indices */
       float *intarget,/* (i) Target vector for encoding */    
       float *mem,         /* (i) Buffer for codebook construction */
       int lMem,           /* (i) Length of buffer */
       int lTarget,    /* (i) Length of vector */
       int nStages,    /* (i) Number of codebook stages */
       float *weightDenum, /* (i) weighting filter coefficients */
       float *weightState, /* (i) weighting filter state */
       int block           /* (i) the sub-block number */
   ){
       int i, j, icount, stage, best_index, range, counter;
       float max_measure, gain, measure, crossDot, ftmp;
       float gains[CB_NSTAGES];
       float target[SUBL];
       int base_index, sInd, eInd, base_size;
       int sIndAug=0, eIndAug=0;
       float buf[CB_MEML+SUBL+2*LPC_FILTERORDER];
       float invenergy[CB_EXPAND*128], energy[CB_EXPAND*128];
       float *pp, *ppi=0, *ppo=0, *ppe=0;
       float cbvectors[CB_MEML];
       float tene, cene, cvec[SUBL];
       float aug_vec[SUBL];
   


       memset(cvec,0,SUBL*sizeof(float));  
   
       /* Determine size of codebook sections */
   
       base_size=lMem-lTarget+1;
       
       if (lTarget==SUBL) {
           base_size=lMem-lTarget+1+lTarget/2;
       }
   
       /* setup buffer for weighting */
   
       memcpy(buf,weightState,sizeof(float)*LPC_FILTERORDER);
       memcpy(buf+LPC_FILTERORDER,mem,lMem*sizeof(float));
       memcpy(buf+LPC_FILTERORDER+lMem,intarget,lTarget*sizeof(float));
   
       /* weighting */
   
       AllPoleFilter(buf+LPC_FILTERORDER, weightDenum, 
           lMem+lTarget, LPC_FILTERORDER);
       

       /* Construct the codebook and target needed */
   
       memcpy(target, buf+LPC_FILTERORDER+lMem, lTarget*sizeof(float));
   
       tene=0.0;
       for (i=0; i<lTarget; i++) {
           tene+=target[i]*target[i];
       }
   
       /* Prepare search over one more codebook section. This section 
          is created by filtering the original buffer with a filter. */
           
       filteredCBvecs(cbvectors, buf+LPC_FILTERORDER, lMem);
   
       /* The Main Loop over stages */
   
       for (stage=0; stage<nStages; stage++) {
   
           range = search_rangeTbl[block][stage];
   
           /* initialize search measure */
   
           max_measure = (float)-10000000.0;
           gain = (float)0.0;
           best_index = 0;
   
           /* Compute cross dot product between the target 
              and the CB memory */
   
           crossDot=0.0;
           pp=buf+LPC_FILTERORDER+lMem-lTarget;
           for (j=0; j<lTarget; j++) {
               crossDot += target[j]*(*pp++);
           }       
           
           if (stage==0) {
   
               /* Calculate energy in the first block of 
                 'lTarget' sampels. */
               ppe = energy;
               ppi = buf+LPC_FILTERORDER+lMem-lTarget-1;
               ppo = buf+LPC_FILTERORDER+lMem-1;
   
               *ppe=0.0;
               pp=buf+LPC_FILTERORDER+lMem-lTarget;
               for (j=0; j<lTarget; j++) {
                   *ppe+=(*pp)*(*pp++);
               }
               
               if (*ppe>0.0) {
                   invenergy[0] = (float) 1.0 / (*ppe + EPS);
               } else {

                   invenergy[0] = (float) 0.0; 
               }
               ppe++;
   
               measure=(float)-10000000.0; 
               
               if (crossDot > 0.0) {
                      measure = crossDot*crossDot*invenergy[0];



               }
           }
           else {
               measure = crossDot*crossDot*invenergy[0];
           }
   
           /* check if measure is better */
           ftmp = crossDot*invenergy[0];
           if ((measure>max_measure) && (fabs(ftmp)<CB_MAXGAIN)) {
               best_index = 0;
               max_measure = measure;
               gain = ftmp;
           }
   
           /* loop over the main first codebook section, 
              full search */
   
           for (icount=1; icount<range; icount++) {
   
               /* calculate measure */
   
               crossDot=0.0;
               pp = buf+LPC_FILTERORDER+lMem-lTarget-icount;
   
               for (j=0; j<lTarget; j++) {
                   crossDot += target[j]*(*pp++);
               }
               
               if (stage==0) {
                   *ppe++ = energy[icount-1] + (*ppi)*(*ppi) - 
                       (*ppo)*(*ppo);
                   ppo--;
                   ppi--;
                   
                   if (energy[icount]>0.0) {
                       invenergy[icount] = 
                           (float)1.0/(energy[icount]+EPS);
                   } else {
                       invenergy[icount] = (float) 0.0;
                   }
   
                   measure=(float)-10000000.0;
                   
                   if (crossDot > 0.0) {
                       measure = crossDot*crossDot*invenergy[icount];

                   }
               }
               else {
                   measure = crossDot*crossDot*invenergy[icount];
               }
   
               /* check if measure is better */
               ftmp = crossDot*invenergy[icount];
               if ((measure>max_measure) && (fabs(ftmp)<CB_MAXGAIN)) {
                   best_index = icount;
                   max_measure = measure;
                   gain = ftmp;
               }
           }
   
           /* Loop over augmented part in the first codebook 
            * section, full search.
            * The vectors are interpolated.
            */
           
           if (lTarget==SUBL) {        
               
               /* Search for best possible cb vector and 
                  compute the CB-vectors' energy. */
               searchAugmentedCB(20, 39, stage, base_size-lTarget/2, 
                   target, buf+LPC_FILTERORDER+lMem,
                   &max_measure, &best_index, &gain, energy, 
                   invenergy);
           }
   
           /* set search range for following codebook sections */
   
           base_index=best_index;
   
           /* unrestricted search */
   
           if (CB_RESRANGE == -1) {
               sInd=0;
               eInd=range-1;
               sIndAug=20;
               eIndAug=39;
           }
   
           /* restriced search around best index from first 
           codebook section */
   
           else {
               /* Initialize search indices */
               sIndAug=0;
               eIndAug=0;
               sInd=base_index-CB_RESRANGE_H;
               eInd=sInd+CB_RESRANGE;
               
               if (lTarget==SUBL) {
   
                   if (sInd<0) {
                       
                       sIndAug = 40 + sInd;
                       eIndAug = 39;
                       sInd=0;
   
                   } else if ( base_index < (base_size-20) ) {
                       
                       if (eInd > range) {
                           sInd -= (eInd-range);
                           eInd = range;
                       }
                   } else { /* base_index >= (base_size-20) */
                       
                       if (sInd < (base_size-20)) {
                           sIndAug = 20;
                           sInd = 0;
                           eInd = 0;
                           eIndAug = 19 + CB_RESRANGE;
                           
                           if(eIndAug > 39) {
                               eInd = eIndAug-39;
                               eIndAug = 39;
                           }
                       } else {
                           sIndAug = 20 + sInd - (base_size-20);
                           eIndAug = 39;
                           sInd = 0;
                           eInd = CB_RESRANGE - (eIndAug-sIndAug+1);
                       }
                   }
   
               } else { /* lTarget = 22 or 23 */
                   
                   if (sInd < 0) {
                       eInd -= sInd;
                       sInd = 0;
                   }
                   
                   if(eInd > range) {
                       sInd -= (eInd - range);
                       eInd = range;
                   }
               }
           }
   
           /* search of higher codebook section */
   
           /* index search range */
           counter = sInd;
           sInd += base_size;
           eInd += base_size;
           
           
           if (stage==0) {
               ppe = energy+base_size;
               *ppe=0.0;
   
               pp=cbvectors+lMem-lTarget;
               for (j=0; j<lTarget; j++) {
                   *ppe+=(*pp)*(*pp++);
               }
   
               ppi = cbvectors + lMem - 1 - lTarget;
               ppo = cbvectors + lMem - 1;
               
               for (j=0; j<(range-1); j++) {
                   *(ppe+1) = *ppe + (*ppi)*(*ppi) - (*ppo)*(*ppo);
                   ppo--;
                   ppi--;
                   ppe++;
               }
           }
   
           /* loop over search range */
   
           for (icount=sInd; icount<eInd; icount++) {
   
               /* calculate measure */
   
               crossDot=0.0;
               pp=cbvectors + lMem - (counter++) - lTarget;
   
               for (j=0;j<lTarget;j++) {
                   crossDot += target[j]*(*pp++);
               }
               
               if (energy[icount]>0.0) {
                   invenergy[icount] =(float)1.0/(energy[icount]+EPS);


               } else {
                   invenergy[icount] =(float)0.0;
               }
               
               if (stage==0) {
   
                   measure=(float)-10000000.0;
                   
                   if (crossDot > 0.0) {
                       measure = crossDot*crossDot*
                           invenergy[icount];


                   }
               }
               else {
                   measure = crossDot*crossDot*invenergy[icount];
               }
   
               /* check if measure is better */
               ftmp = crossDot*invenergy[icount];

               if ((measure>max_measure) && (fabs(ftmp)<CB_MAXGAIN)) {
                   best_index = icount;
                   max_measure = measure;
                   gain = ftmp;
               }
           }
   
           /* Search the augmented CB inside the limited range. */
           
           if ((lTarget==SUBL)&&(sIndAug!=0)) {
               searchAugmentedCB(sIndAug, eIndAug, stage, 
                   2*base_size-20, target, cbvectors+lMem,
                   &max_measure, &best_index, &gain, energy, 
                   invenergy);
           }
   
           /* record best index */
   
           index[stage] = best_index;
   
           /* gain quantization */
   
           if (stage==0){
               
               if (gain<0.0){
                   gain = 0.0;
               }
               
               if (gain>CB_MAXGAIN) {
                   gain = (float)CB_MAXGAIN;
               }
               gain = gainquant(gain, 1.0, 32, &gain_index[stage]);
           }
           else {
               if (stage==1) {
                   gain = gainquant(gain, (float)fabs(gains[stage-1]),
                       16, &gain_index[stage]);
               } else {
                   gain = gainquant(gain, (float)fabs(gains[stage-1]),
                       8, &gain_index[stage]);
               }
           }
   
           /* Extract the best (according to measure) 
              codebook vector */
           
           if (lTarget==(STATE_LEN-iLBCenc_inst->state_short_len)) {
               
               if (index[stage]<base_size) {
                   pp=buf+LPC_FILTERORDER+lMem-lTarget-index[stage];
               } else {
                   pp=cbvectors+lMem-lTarget-
                       index[stage]+base_size;
               }
           } else {
               
               if (index[stage]<base_size) {
                   if (index[stage]<(base_size-20)) {
                       pp=buf+LPC_FILTERORDER+lMem-
                           lTarget-index[stage];
                   } else {
                       createAugmentedVec(index[stage]-base_size+40,
                               buf+LPC_FILTERORDER+lMem,aug_vec);
                       pp=aug_vec;
                   }
               } else {
                   int filterno, position;
   
                   filterno=index[stage]/base_size;
                   position=index[stage]-filterno*base_size;
   
                   
                   if (position<(base_size-20)) {
                       pp=cbvectors+filterno*lMem-lTarget-
                           index[stage]+filterno*base_size;
                   } else {
                       createAugmentedVec(
                           index[stage]-(filterno+1)*base_size+40,
                           cbvectors+filterno*lMem,aug_vec);
                       pp=aug_vec;
                   }
               }
           }
   
           /* Subtract the best codebook vector, according 
              to measure, from the target vector */
   
           for (j=0;j<lTarget;j++) {
               cvec[j] += gain*(*pp);
               target[j] -= gain*(*pp++);
           }

           /* record quantized gain */
   
           gains[stage]=gain;
   
       }/* end of Main Loop. for (stage=0;... */
   
       /* Gain adjustment for energy matching */
       cene=0.0;
       for (i=0; i<lTarget; i++) {
           cene+=cvec[i]*cvec[i];
       }
       j=gain_index[0];
   
       for (i=gain_index[0]; i<32; i++) {
           ftmp=cene*gain_sq5Tbl[i]*gain_sq5Tbl[i];
           
           if ((ftmp<(tene*gains[0]*gains[0])) && 
               (gain_sq5Tbl[j]<(2.0*gains[0]))) {
               j=i;
           }
       }
       gain_index[0]=j;
   }
#endif

  /*----------------------------------------------------------------*
   *  Search routine for codebook encoding and gain quantization.
   *---------------------------------------------------------------*/
   void i_iCBSearch(
	   iLBC_Enc_Inst_t *iLBCenc_inst, 
	   /* (i) the encoder state structure */
       int *index,         /* (o) Codebook indices */
       int *gain_index,/* (o) Gain quantization indices */
       const int *intarget,/* (i) Target vector for encoding */    
       const int *mem,         /* (i) Buffer for codebook construction */
       int lMem,           /* (i) Length of buffer */
       int lTarget,    /* (i) Length of vector */
       const int *weightDenum, /* (i) weighting filter coefficients */
       int block           /* (i) the sub-block number */
	   )
   {
	   int i, j, stage;
	   int measure=-10000000;
	   int* exp_e = iLBCenc_inst->exp_e;
       int exp_tene, exp_cene, exp_cross;		// overflow measure
	   int gains[CB_NSTAGES];
	   int* target=iLBCenc_inst->target;
	   int base_size;
	   int* buf=iLBCenc_inst->buf;
	   int* energy=iLBCenc_inst->energy;
	   int* cbvectors=iLBCenc_inst->cbvectors;
	   int tene, cene;
       int* cvec=iLBCenc_inst->cvec;
	   int* aug_vec=iLBCenc_inst->aug_vec;
	   int res, res1;
	   int startmt=LPC_FILTERORDER+lMem-lTarget;

	   /* Determine size of codebook sections */

	   base_size=lMem-lTarget+1;

	   if (lTarget==SUBL) {
		   base_size+=(lTarget>>1);
	   }

	   /* setup buffer for weighting */
	   memset(cvec,0,SUBL*sizeof(int));  
	   memset(target,0,SUBL*sizeof(int));  
	   memset(aug_vec,0,SUBL*sizeof(int));  
	   memset(cbvectors,0,CB_MEML*sizeof(int));  
	   memset(exp_e,0,CB_EXPAND*128*sizeof(int));  
	   memset(energy,0,CB_EXPAND*128*sizeof(int));  
	   memset(buf,0,sizeof(int)*(2*LPC_FILTERORDER+SUBL+CB_MEML));

	   memcpy(buf+LPC_FILTERORDER,mem,lMem*sizeof(int));
	   memcpy(buf+LPC_FILTERORDER+lMem,intarget,lTarget*sizeof(int));

	   /* weighting */
	   i_AllPoleFilter(buf+LPC_FILTERORDER, weightDenum, lMem+lTarget);

	   /* Construct the codebook and target needed */
	   memcpy(target, buf+LPC_FILTERORDER+lMem, lTarget*sizeof(int));

       tene=target[0]*target[0];
	   exp_tene=0;
	   i=1;
	   do {
		   tene+=(target[i]*target[i])>>exp_tene;
		   if (unlikely(tene&0x80000000))
		   {
				tene = (unsigned)tene>>1;
				exp_tene++;
		   }
	   } while((++i)<lTarget);
       tene=i_AlignShort(tene, &exp_tene);

       /* Calculate energy in the first block of 'lTarget' samples. */

       memset(exp_e+1,0,(CB_EXPAND*128 - 1)*sizeof(int));

       {
            int j;
#ifdef BASOP_MIPS_OPTIMIZE
            int hi;
            unsigned int lo;
            asm __volatile__ ("mthi $0");
            asm __volatile__ ("mtlo $0");
            j=0;
            do {
                int x = buf[startmt+j];
                asm __volatile__ ("madd %0, %0" :: "r" (x));
            } while((++j)<lTarget);
            asm __volatile__ ("MFLO %0" : "=r" (lo));
            asm __volatile__ ("MFHI %0" : "=r" (hi));
            if(hi == 0) {
                if(lo & 0x80000000) {
                    energy[0] = lo >> 1;
                    exp_e[0] = 1;
                }
                else {
                    energy[0] = lo;
                    exp_e[0] = 0;
                }
            }
            else {
                int exp = norm_l_p(hi);
                int sum = hi << exp;
                exp = 32 - exp;
                energy[0] = sum | (lo >> exp);
                exp_e[0] = exp;
            }
#else
           int exp_tmp = 0;
           int e = 0;
           j=0;
           do {
               int x = buf[startmt+j];
               e += ((x*x)>>exp_tmp);
               if(unlikely(e & 0x80000000)) {
                   e = (unsigned)e>>1;
                   exp_tmp++;
               }
           } while((++j)<lTarget);
           energy[0] = e;
           exp_e[0] = exp_tmp;
#endif
       }
       {
           int icount = 1;
           do {
               int a, b;
               a = buf[startmt-icount];
               b = buf[startmt-icount+lTarget];
               exp_e[icount]=exp_e[icount-1];
               energy[icount] = energy[icount-1] + ((a * a - b * b) >> exp_e[icount]);

               if (unlikely(energy[icount] & 0x80000000)) {
                   exp_e[icount]++;
                   energy[icount]=(unsigned)energy[icount]>>1;
               }
           }while(++icount < search_rangeTbl[block][0]);
       }

       /* Prepare search over one more codebook section. This section 
	   is created by filtering the original buffer with a filter. */
	   i_filteredCBvecs(cbvectors, buf+LPC_FILTERORDER, lMem);

       {
           int e_idx, e, exp_tmp = 0;
           const int *pp;
           int *ppe = energy+base_size;
           const int *ppo;

           pp=cbvectors+lMem-lTarget;
           e=(*pp)*(*pp);
           j=1;
           pp++;
           do {
               e += (((*pp)*(*pp))>>exp_tmp);
               pp++;
               if( e & 0x80000000 ) {
                   exp_tmp++;
                   e=(unsigned)e>>1;
               }
           }while((++j)<lTarget);
           *ppe = e;
           exp_e[base_size] = exp_tmp;

           ppo = cbvectors + lMem - 1-lTarget;
           e_idx=base_size+1;
           j=0;
           do {
               int e;
               exp_e[e_idx]=exp_e[e_idx-1];
               e = *ppe++ - ((ppo[lTarget]*ppo[lTarget])>>exp_e[e_idx]) + (((*ppo)*(*ppo))>>exp_e[e_idx]) ;
               if (e & 0x80000000) {
                   exp_e[e_idx]++;
                   e=(unsigned)e>>1;
               }
               *ppe = e;
               ppo--;
               e_idx++;
           } while((++j)<(search_rangeTbl[block][0]-1));
       }

	   /* The Main Loop over stages */
	   stage=0;

       do {
		   int range = search_rangeTbl[block][stage];
           int icount, crossDot, ftmp, counter, scale;
      	   int sIndAug=0, eIndAug=0, sInd, eInd;
           const int *pp;

		   /* initialize search measure */

		   int max_measure=-(10000000);
		   int gain = 0;
		   int best_index = 0;
		   int exp_mes=0;
		   /* Compute cross dot product between the target 
		   and the CB memory */

		   crossDot=i_AlignShort(i_GetCrossDot(&target[0], buf+startmt, lTarget), &exp_mes);
           max_measure>>=exp_mes;

           ftmp=i_getMeasureAndFtp(&measure, energy[0], crossDot, exp_e[0], exp_mes, stage);

		   if (measure>max_measure) {
			   best_index = 0;
			   max_measure = measure;
			   gain = ftmp;
		   }
		   /* loop over the main first codebook section, 
		   full search */
		   icount=1;
		   do {
			   /* calculate measure */
			   exp_cross=0;
			   crossDot=i_AlignShort(i_GetCrossDot(&target[0], buf+startmt-icount, lTarget), &exp_cross);

               ftmp=i_getMeasureAndFtp(&measure, energy[icount], crossDot, exp_e[icount], exp_cross, stage);
     		   i_correctExp(exp_cross, &exp_mes, &max_measure, &measure);

			   /* check if measure is better */
			   if (measure>max_measure) {
				   best_index = icount;
				   max_measure = measure;
				   gain = ftmp;
			   }
		   }while((++icount)<range);

		   /* Loop over augmented part in the first codebook 
		   * section, full search.
		   * The vectors are interpolated.
		   */

		   /* set search range for following codebook sectios */

		   /* unrestricted search */

		   /* restriced search around best index from first 
		   codebook section */

		   if (lTarget==SUBL) {
			   /* Search for best possible cb vector and 
			   compute the CB-vectors' energy. */
			   i_searchAugmentedCB(20, 39, stage, base_size-20, target, buf+LPC_FILTERORDER+lMem,
				   &max_measure, &best_index, &gain, energy, &exp_e[0], &exp_mes);

               /* Initialize search indices */
               if (best_index < CB_RESRANGE_H) {
                   sIndAug = 40 + best_index-CB_RESRANGE_H;
                   eIndAug = 39;
                   sInd=0;
                   eInd = best_index+CB_RESRANGE_H;
               } else {
                   if ( best_index < (base_size-20) ) {
                       sIndAug=0;
                       sInd=best_index-CB_RESRANGE_H;
                       eInd=best_index+CB_RESRANGE_H;
                       if (eInd > range) {
                           eInd = range;
                           sInd = range - CB_RESRANGE;
                       }
                   } else { /* base_index >= (base_size-20) */
                       if ((best_index-CB_RESRANGE_H) < (base_size-20)) {
                           eInd = 14;
                           sIndAug = 20;
                       } else {
                           eInd = best_index - base_size + CB_RESRANGE_H;
                           sIndAug = best_index - base_size + 40 - CB_RESRANGE_H;
                       }
                       sInd = 0;
                       eIndAug = 39;
                   }
               }
			} else { /* lTarget = 22 or 23 */

                /* Initialize search indices */
                sInd=best_index-CB_RESRANGE_H;
                eInd=sInd+CB_RESRANGE;

				if (best_index < CB_RESRANGE_H) {
					sInd = 0;
					eInd = CB_RESRANGE;
				}
                else if(eInd > range) {
					eInd = range;
					sInd = range - CB_RESRANGE;
				}
			}

		   /* search of higher codebook section */

		   /* index search range */
		   counter = lMem - sInd - lTarget;
		   sInd += base_size;
		   eInd += base_size;

		   /* loop over search range */
		   for (icount=sInd; icount<eInd; icount++) {
			   /* calculate measure */
			   exp_cross=0;
			   crossDot=i_AlignShort(i_GetCrossDot(&target[0], cbvectors +  (counter--), lTarget), & exp_cross);

			   ftmp=i_getMeasureAndFtp(&measure, energy[icount], crossDot, exp_e[icount], exp_cross, stage);
			   i_correctExp(exp_cross, &exp_mes, &max_measure, &measure);

			   if (measure>max_measure) {
				   best_index = icount;
				   max_measure = measure;
				   gain = ftmp;
			   }
		   }

		   /* Search the augmented CB inside the limited range. */

		   if ((lTarget==SUBL)&&(sIndAug!=0)) {
			   i_searchAugmentedCB(sIndAug, eIndAug, stage, (base_size<<1)-40+sIndAug, target, cbvectors+lMem,
				   &max_measure, &best_index, &gain, energy, &exp_e[0], &exp_mes);
		   }

		   /* record best index */

		   index[stage] = best_index;

		   /* Extract the best (according to measure) 
		   codebook vector */

		   if (lTarget==(STATE_LEN-iLBCenc_inst->state_short_len)) {
			   if (best_index<base_size) {
				   pp=buf+startmt-best_index;
			   } else {
				   pp=cbvectors+lMem-lTarget-best_index+base_size;
			   }
		   } else {
			   if (best_index<base_size) {
				   if (best_index<(base_size-20)) {
					   pp=buf+startmt-best_index;
				   } else {
					   i_createAugmentedVec(best_index-base_size+40, buf+LPC_FILTERORDER+lMem,aug_vec);
					   pp=aug_vec;
				   }
			   } else {
				   int filterno;

				   filterno=best_index/base_size;
				   best_index-=filterno*base_size;

				   if (best_index<(base_size-20)) {
					   pp=cbvectors+filterno*lMem-lTarget-best_index;
				   } else {
					   i_createAugmentedVec(best_index-base_size+40, cbvectors+filterno*lMem,aug_vec);
					   pp=aug_vec;
				   }
			   }
		   }

		   /* gain quantization */

		   if (unlikely(stage==0)){
			   if (unlikely(gain<0)){
				   gain = 0;
			   }
			   else if (unlikely(gain>i_CB_MAXGAIN)) {
				   gain = i_CB_MAXGAIN;
			   }
               scale = LSF_GAIN;
		   }
		   else {
               scale = L_abs(gains[stage-1]);
               /* ensure a lower bound on the scaling factor */
               if (scale<(int)LSF_GAIN_10)
                   scale=(int)LSF_GAIN_10;
		   }
           gain = i_gainquant(gain, scale, stage, &gain_index[stage]);

		   /* Subtract the best codebook vector, according 
		   to measure, from the target vector */
		   j=0;
		   do {
			   res=(gain*(*pp))>>LSF_S_GAIN;
			   pp++;
			   cvec[j] += res; 
			   target[j] -= res;
		   } while((++j)<lTarget);

		   /* record quantized gain */
		   gains[stage]=gain;
	   }while((++stage)<CB_NSTAGES);/* end of Main Loop. for (stage=0;... */

	   /* Gain adjustment for energy matching */
	   cene=(cvec[0])*(cvec[0]);
       exp_cene=0;
	   i=1;
	   do {
		   cene+=((cvec[i])*(cvec[i]))>>exp_cene;
		   if(cene & 0x80000000) {
				cene = (unsigned)cene>>1;
				exp_cene++;
		   }
	   } while ((++i)<lTarget);
	   cene=i_AlignShort(cene, &exp_cene);

	   if (exp_cene>exp_tene)
			tene>>=(exp_cene-exp_tene);
	   else
			cene>>=(exp_tene-exp_cene);

	   res=((gains[0]*gains[0])>>LSF_S_GAIN)*tene;
	   res1=gains[0]<<1;
       j = i = gain_index[0];
       do {
           if(i_gain_sq5Tbl_d[i]*cene >= res  ||  i_gain_sq5Tbl[j] >= res1)
               break;
           j=i;
 	   } while(++i < 32);
	   gain_index[0]=j;
   }
