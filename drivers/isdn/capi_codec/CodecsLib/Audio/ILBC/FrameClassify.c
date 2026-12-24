   
   /******************************************************************
   
       iLBC Speech Coder ANSI-C Source Code
   
       FrameClassify.c 
   
       Copyright (C) The Internet Society (2004). 
       All Rights Reserved.
   
   ******************************************************************/
   
   #include "iLBC_define.h"
#include "intops.h"  
#include "FrameClassify.h"  
#if 0
#include <stdio.h>
static FILE *fp=NULL;
#endif
   /*---------------------------------------------------------------*
    *  Classification of subframes to localize start state
    *--------------------------------------------------------------*/
static const int i_ssqEn_win[NSUB_MAX-1]={ /* q15 */
		   (int)(0.8*32767.0),
		   (int)(0.9*32767.0),
           (int)(1.0*32767.0),
		   (int)(0.9*32767.0),
		   (int)(0.8*32767.0)
	   };
static const int i_sampEn_win[5]={
		   (int)(1.0*32767.0/6.0), 
           (int)(2.0*32767.0/6.0), 
		   (int)(3.0*32767.0/6.0),
           (int)(4.0*32767.0/6.0), 
		   (int)(5.0*32767.0/6.0)
	   };
   
   int i_FrameClassify(      /* index to the max-energy sub-frame */
       iLBC_Enc_Inst_t *iLBCenc_inst, 
                           /* (i/o) the encoder state structure */
       int *residual    /* (i) lpc residual signal Q15 */
   ) {
       int max_ssqEn, fEnergy, bEnergy, Exp, maxExp, *pp;
	   int fssqEn[NSUB_MAX], bssqEn[NSUB_MAX], ssqExp[NSUB_MAX];
       int n, l, max_ssqEn_n;
	   int value;

	   /* Calculate front of first seqence */
       n=0;
       pp=residual;
	   fEnergy = 0;
	   Exp = 0;
	   l=0;
	   do {
		   value = mul_q31_q15( (*pp)<<1, i_sampEn_win[l]);
           fEnergy += value>>Exp;
		   if( fEnergy & 0x80000000 ) {
			   fEnergy = (unsigned)fEnergy>>1;
			   Exp++;
		   }
           pp++;
       } while((++l)<5);
	   do {
           fEnergy += (*pp)>>Exp;
		   if( fEnergy & 0x80000000 ) {
			   fEnergy = (unsigned)fEnergy>>1;
			   Exp++;
		   }
           pp++;
       } while ((++l)<SUBL);
       fssqEn[n] = fEnergy;
	   bssqEn[n] = 0;
	   ssqExp[n] = maxExp = Exp;
   
       /* Calculate front and back of all middle sequences */
	   n=1;
	   do {
           pp=residual+n*SUBL;
		   fEnergy = 0;
		   bEnergy = 0;
		   l=0;
		   do {
				bEnergy += (*pp)>>Exp;
		        value = mul_q31_q15( (*pp)<<1, i_sampEn_win[l] );
				fEnergy += value>>Exp;
				if( (fEnergy | bEnergy) & 0x80000000 ) {
					fEnergy = (unsigned)fEnergy>>1;
					bEnergy = (unsigned)bEnergy>>1;
					Exp++;
				}
                pp++;
           } while((++l)<5);
           do {
				fEnergy += (*pp)>>Exp;
				bEnergy += (*pp)>>Exp;
				if( (fEnergy | bEnergy) & 0x80000000 ) {
					fEnergy = (unsigned)fEnergy>>1;
					bEnergy = (unsigned)bEnergy>>1;
					Exp++;
				}
				pp++;
           } while ((++l)<SUBL-5);
           do {
				fEnergy += (*pp)>>Exp;
		        value = mul_q31_q15( (*pp)<<1, i_sampEn_win[SUBL-l-1] );
				bEnergy += value>>Exp;
				if( (fEnergy | bEnergy) & 0x80000000 ) {
					fEnergy = (unsigned)fEnergy>>1;
					bEnergy = (unsigned)bEnergy>>1;
					Exp++;
				}
               pp++;
           }while ((++l)<SUBL);
		   fssqEn[n] = fEnergy;
		   bssqEn[n] = bEnergy;
		   ssqExp[n] = Exp;
		   if( Exp > maxExp ) 
			   maxExp = Exp;
	   } while ((++n)<iLBCenc_inst->nsub-1);
   
       /* Calculate back of last seqence */
       n=iLBCenc_inst->nsub-1;
       pp=residual+n*SUBL;
	   bEnergy = 0;
	   //Exp = 0;
	   l=0;
	   do {
			bEnergy += (*pp)>>Exp;
			if( bEnergy & 0x80000000 ) {
				bEnergy = (unsigned)bEnergy>>1;
				Exp++;
			}
			pp++;
       } while((++l)<SUBL-5);
	   do {
		    value = mul_q31_q15( (*pp)<<1, i_sampEn_win[SUBL-l-1] );
			bEnergy += value>>Exp;
			if( bEnergy & 0x80000000 ) {
				bEnergy = (unsigned)bEnergy>>1;
				Exp++;
			}
            pp++;
       } while((++l)<SUBL);
	   fssqEn[n] = 0;
	   bssqEn[n] = bEnergy;
	   ssqExp[n] = Exp;
	   if( Exp > maxExp ) 
		   maxExp = Exp;
   
	   if( maxExp ) {
//		   __asm int 3;
		   l=0;
		   do {
			   int shift = maxExp - ssqExp[l];
			   fssqEn[n] >>= shift;
			   bssqEn[n] >>= shift;
		   } while((++l)<iLBCenc_inst->nsub);
	   }
       /* find the index to the weighted 80 sample with most energy */
       if (iLBCenc_inst->mode==20) l=1;
       else                        l=0;
	   fEnergy  = mul_q31_q15(fssqEn[0],i_ssqEn_win[l]);
	   fEnergy += mul_q31_q15(bssqEn[1],i_ssqEn_win[l]);
#if 0
		if( fp ) fprintf(fp,"I f:%d b:%d -> s[%d]=%d e:%d\n",fssqEn[0],bssqEn[1],l,i_ssqEn_win[l],fEnergy);
#endif
	   max_ssqEn=fEnergy;
       max_ssqEn_n=1;
	   n=2;
	   do {
			l++;
			fEnergy  = mul_q31_q15(fssqEn[n-1],i_ssqEn_win[l]);
			fEnergy += mul_q31_q15(bssqEn[n  ],i_ssqEn_win[l]);
#if 0
			if( fp ) fprintf(fp,"I f:%d b:%d -> s[%d]=%d e:%d\n",fssqEn[n],bssqEn[n-1],l,i_ssqEn_win[l],fEnergy);
#endif
			if (fEnergy > max_ssqEn) {
				max_ssqEn=fEnergy;
				max_ssqEn_n=n;
			}
       }while((++n)<iLBCenc_inst->nsub);
#if 0
	   if( fp ) fprintf(fp,"I max:%d -> %d\n",max_ssqEn,max_ssqEn_n);
#endif
       return max_ssqEn_n;
   }
   
#if V_FLOAT_E   
   int FrameClassify(      /* index to the max-energy sub-frame */
       iLBC_Enc_Inst_t *iLBCenc_inst, 
                           /* (i/o) the encoder state structure */
       float *residual     /* (i) lpc residual signal */
   ) {
       float max_ssqEn, fssqEn[NSUB_MAX], bssqEn[NSUB_MAX], *pp, fEnergy;
       int n, l, max_ssqEn_n;
       const float ssqEn_win[NSUB_MAX-1]={(float)0.8,(float)0.9,
           (float)1.0,(float)0.9,(float)0.8};
       const float sampEn_win[5]={(float)1.0/(float)6.0, 
           (float)2.0/(float)6.0, (float)3.0/(float)6.0,
           (float)4.0/(float)6.0, (float)5.0/(float)6.0};
       
       /* init the front and back energies to zero */
   
       memset(fssqEn, 0, NSUB_MAX*sizeof(float));
       memset(bssqEn, 0, NSUB_MAX*sizeof(float));
   
       /* Calculate front of first seqence */
   
       n=0;
       pp=residual;
      
       for (l=0; l<5; l++) {
           fssqEn[n] += sampEn_win[l] * (*pp) * (*pp);
           pp++;
       }
       for (l=5; l<SUBL; l++) {
           fssqEn[n] += (*pp) * (*pp);
           pp++;
       }
   
       /* Calculate front and back of all middle sequences */
   
       for (n=1; n<iLBCenc_inst->nsub-1; n++) {
           pp=residual+n*SUBL;
           for (l=0; l<5; l++) {
               fssqEn[n] += sampEn_win[l] * (*pp) * (*pp);
               bssqEn[n] += (*pp) * (*pp);
               pp++;
           }
           for (l=5; l<SUBL-5; l++) {
               fssqEn[n] += (*pp) * (*pp);
               bssqEn[n] += (*pp) * (*pp);
               pp++;
           }
           for (l=SUBL-5; l<SUBL; l++) {
               fssqEn[n] += (*pp) * (*pp);
               bssqEn[n] += sampEn_win[SUBL-l-1] * (*pp) * (*pp);
               pp++;
           }
       }
   
       /* Calculate back of last seqence */
   
       n=iLBCenc_inst->nsub-1;
       pp=residual+n*SUBL;
       for (l=0; l<SUBL-5; l++) {
           bssqEn[n] += (*pp) * (*pp);
           pp++;
       }
       for (l=SUBL-5; l<SUBL; l++) {
           bssqEn[n] += sampEn_win[SUBL-l-1] * (*pp) * (*pp);
           pp++;
       }
   
       /* find the index to the weighted 80 sample with 
          most energy */
#if 0
	   if( fp==NULL ) {
		   fp = fopen("class.txt","wt");
	   }
		fprintf(fp,"\n");
#endif
       if (iLBCenc_inst->mode==20) l=1;
       else                        l=0;

	   fEnergy = (fssqEn[0]+bssqEn[1])*ssqEn_win[l];
#if 0
	   if( fp ) fprintf(fp,"F f:%d b:%d -> e:%d\n",(int)fssqEn[0],(int)bssqEn[1],(int)fEnergy);
#endif
       max_ssqEn=fEnergy;
       max_ssqEn_n=1;
       for (n=2; n<iLBCenc_inst->nsub; n++) {
   
           l++;
      
	   fEnergy = (fssqEn[n]+bssqEn[n-1])*ssqEn_win[l];
#if 0
	   if( fp ) fprintf(fp,"F f:%d b:%d -> e:%d\n",(int)fssqEn[n],(int)bssqEn[n-1],(int)fEnergy);
#endif
           if ((fssqEn[n-1]+bssqEn[n])*ssqEn_win[l] > max_ssqEn) {
               max_ssqEn=(fssqEn[n-1]+bssqEn[n]) *
                               ssqEn_win[l];
               max_ssqEn_n=n;
           }
       }
#if 0
	   if( fp ) fprintf(fp,"F max:%d -> %d\n",(int)max_ssqEn,max_ssqEn_n);
#endif
   
       return max_ssqEn_n;
   }
#endif
   
