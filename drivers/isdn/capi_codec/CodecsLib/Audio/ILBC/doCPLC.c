   
   /******************************************************************
   
       iLBC Speech Coder ANSI-C Source Code
   
       doCPLC.c 
   
       Copyright (C) The Internet Society (2004). 
       All Rights Reserved.
   
   ******************************************************************/
   #include "iLBC_define.h"

#if V_FLOAT_D
   #include <math.h>
#endif
   #include "intops.h"
   #include "oper_32b.h"
   #include "doCPLC.h"
   
static void i_compCorr(
       int *cc,      /* (o) cross correlation coefficient */
	   int *exp,
       int *gc,      /* (o) gain */
       int *pm,
       iLBC_Dec_Inst_t *iLBCdec_inst,/* (i) Decoder instance */
       int lag    /* (i) pitch lag */
   );

   /*----------------------------------------------------------------*
    *  Compute cross correlation and pitch gain for pitch prediction
    *  of last subframe at given lag.
    *---------------------------------------------------------------*/
 #if V_FLOAT_D  
   void compCorr(
       float *cc,      /* (o) cross correlation coefficient */
       float *gc,      /* (o) gain */
       float *pm,
       float *buffer,  /* (i) signal buffer */
       int lag,    /* (i) pitch lag */
       int bLen,       /* (i) length of buffer */
       int sRange      /* (i) correlation search length */
   ){
      
       int i;
       float ftmp1, ftmp2, ftmp3;
   
       /* Guard against getting outside buffer */
       if ((bLen-sRange-lag)<0) {
           sRange=bLen-lag;
       }
   
       ftmp1 = 0.0;
       ftmp2 = 0.0;
       ftmp3 = 0.0;
       for (i=0; i<sRange; i++) {
           ftmp1 += buffer[bLen-sRange+i] *
               buffer[bLen-sRange+i-lag];
           ftmp2 += buffer[bLen-sRange+i-lag] * 
                   buffer[bLen-sRange+i-lag];
           ftmp3 += buffer[bLen-sRange+i] * 
                   buffer[bLen-sRange+i];
       }
   
       if (ftmp2 > 0.0) {
           *cc = ftmp1*ftmp1/ftmp2;
           *gc = (float)fabs(ftmp1/ftmp2);
           *pm=(float)fabs(ftmp1)/((float)sqrt(ftmp2)*(float)sqrt(ftmp3));
       }
       else {
           *cc = 0.0;
           *gc = 0.0;
           *pm=0.0;
       }
   }
#endif  
   /*----------------------------------------------------------------*
    *  Compute cross correlation and pitch gain for pitch prediction
    *  of last subframe at given lag.
    *---------------------------------------------------------------*/
#if V_INT_D
   void i_compCorr(
       int *cc,      /* (o) cross correlation coefficient */
	   int *exp,
       int *gc,      /* (o) gain */
       int *pm,
       iLBC_Dec_Inst_t *iLBCdec_inst,/* (i) Decoder instance */
       int lag    /* (i) pitch lag */
   ){
      
       int i, ilag;
       int ftmp1, ftmp2, ftmp3;
	   int sRange;
   
       /* Guard against getting outside buffer */
       if ((iLBCdec_inst->blockl-60-lag)<0) {
           sRange=iLBCdec_inst->blockl-lag;
       }
	   else
		   sRange=60;
   
       ftmp1 = 0;
       ftmp2 = 0;
       ftmp3 = 0;
       for (i=iLBCdec_inst->blockl-sRange; i<iLBCdec_inst->blockl; i++) {
		   ilag=i-lag;
           ftmp1 += (iLBCdec_inst->i_prevResidual[i] * 
					 iLBCdec_inst->i_prevResidual[ilag])>>*exp;
           ftmp2 += (iLBCdec_inst->i_prevResidual[ilag] * 
			         iLBCdec_inst->i_prevResidual[ilag])>>*exp;
           ftmp3 += (iLBCdec_inst->i_prevResidual[i] *  
			         iLBCdec_inst->i_prevResidual[i])>>*exp;
		   if ((ftmp2&0x80000000) || (ftmp3&0x80000000)) {
				(*exp)++;
				ftmp1=(ftmp1>>1);
				ftmp2=(unsigned)ftmp2>>1;
				ftmp3=(unsigned)ftmp3>>1;
		   }
       }

       if (ftmp2 > 0) {
		   ftmp1=L_abs(ftmp1);
		   while(ftmp1>MAX_16/100){
			   (*exp)++;
			   ftmp1>>=1;                 // & 0x7fffffff
			   ftmp2>>=1;
			   ftmp3>>=1;
		   }
		   if (ftmp2==0)
			   ftmp2=1;
		   if (ftmp3==0)
			   ftmp3=1;

           *cc = (ftmp1*ftmp1/(ftmp2));
           *gc = ftmp1/(ftmp2);
           *pm=(ftmp1*100)/(I_SQRT(ftmp2)*I_SQRT(ftmp3));
      }
       else {
           *cc = 0;
           *gc = 0;
           *pm=0;
       }
   }
#endif

   /*----------------------------------------------------------------*
    *  Packet loss concealment routine. Conceals a residual signal
    *  and LP parameters. If no packet loss, update state.
    *---------------------------------------------------------------*/
   
   void doThePLC(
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
   ){
       int lag=20, randlag;
       int i, use_lag;   
#if V_FLOAT_D
	   float gain, maxcc;
       float use_gain;
       float gain_comp, maxcc_comp, per, max_per;
       float ftmp, randvec[BLOCKL_MAX], pitchfact, energy;
#endif
#if V_INT_D
	   int i_gain, i_maxcc;
       int i_gain_comp, i_maxcc_comp, i_per, i_max_per=0;
       int i_ftmp, i_randvec[BLOCKL_MAX], i_pitchfact, i_energy;
	   int exp=0, i_exp, i_exp_old;
	   int norm_plc=0;
#endif               
       /* Packet Loss */
   
       if (unlikely(PLI == 1)) {
#if V_INT_D
           int i_use_gain, i_use_gain_1, i_use_gain_2;
#endif
		   iLBCdec_inst->consPLICount += 1;
           
           /* if previous frame not lost, 
              determine pitch pred. gain */
           
           if (likely(iLBCdec_inst->prevPLI != 1)) {
   
               /* Search around the previous lag to find the 
                  best pitch period */
               
               lag=iLBCdec_inst->last_lag-3;
#if V_FLOAT_D
               compCorr(&maxcc, &gain, &max_per, iLBCdec_inst->prevResidual, lag, iLBCdec_inst->blockl, 60);
#endif
#if V_INT_D
			   i_exp_old=0;
			   i_compCorr(&i_maxcc, &i_exp_old, &i_gain, &i_max_per, iLBCdec_inst, lag);
			   i_exp=i_exp_old;
#endif
			   i=iLBCdec_inst->last_lag-2;
			   do {
			
#if V_FLOAT_D
                   compCorr(&maxcc_comp, &gain_comp, &per, iLBCdec_inst->prevResidual, i, iLBCdec_inst->blockl, 60);
#endif
#if V_INT_D
				   i_compCorr(&i_maxcc_comp,&i_exp, &i_gain_comp, &i_per, iLBCdec_inst, i);
#endif                  
#if V_FLOAT_D
                    if (maxcc_comp>maxcc) {
                       lag=i;
                       maxcc=maxcc_comp;
                       gain=gain_comp;
                       max_per=per;
					}
#endif
#if V_INT_D
                   if (i_exp>i_exp_old || i_maxcc_comp>i_maxcc) {
                       lag=i;
                       i_maxcc=i_maxcc_comp;
					   i_exp_old=i_exp;
                       i_gain=i_gain_comp;
                       i_max_per=i_per;
				   }
#endif
               } while((++i)<=iLBCdec_inst->last_lag+3);              
           }
   
           /* previous frame lost, use recorded lag and periodicity */
   
           else {
               lag=iLBCdec_inst->prevLag;
#if V_FLOAT_D
               max_per=iLBCdec_inst->per;
#endif
#if V_INT_D
               i_max_per=iLBCdec_inst->i_per;
#endif
		   }
           
           /* downscaling */
#if V_FLOAT_D
           use_gain=1.0;
           if (iLBCdec_inst->consPLICount*iLBCdec_inst->blockl>320)
               use_gain=(float)0.9;
           else if (iLBCdec_inst->consPLICount*iLBCdec_inst->blockl>2*320)
               use_gain=(float)0.7;
           else if (iLBCdec_inst->consPLICount*iLBCdec_inst->blockl>3*320)
               use_gain=(float)0.5;
           else if (iLBCdec_inst->consPLICount*iLBCdec_inst->blockl>4*320)
               use_gain=(float)0.0;
#endif
#if V_INT_D
          if (iLBCdec_inst->consPLICount*iLBCdec_inst->blockl>320) // use_gain*10
               i_use_gain=9;
           else if (iLBCdec_inst->consPLICount*iLBCdec_inst->blockl>640)
               i_use_gain=7;
           else if (iLBCdec_inst->consPLICount*iLBCdec_inst->blockl>960)
               i_use_gain=5;
           else if (iLBCdec_inst->consPLICount*iLBCdec_inst->blockl>1280)
               i_use_gain=0;
		   else
	   		   i_use_gain=10;

#endif
           /* mix noise and pitch repeatition */
#if V_FLOAT_D
		   ftmp=(float)sqrt(max_per);
           if (ftmp>(float)0.7)
               pitchfact=(float)1.0;
           else if (ftmp>(float)0.4)
               pitchfact=(ftmp-(float)0.4)/((float)0.7-(float)0.4);
           else
               pitchfact=0.0;
#endif
#if V_INT_D        
		   i_ftmp=(I_SQRT(i_max_per));		// i_max_per=max_per*100
           if (i_ftmp>7)
               i_pitchfact=3;
           else if (i_ftmp>4)
               i_pitchfact=(i_ftmp-4);
           else
               i_pitchfact=0;
#endif   
   
           /* avoid repetition of same pitch cycle */
           if (lag<80) {
               use_lag=lag<<1;
           }
		   else
   				use_lag=lag;

           /* compute concealed residual */
#if V_FLOAT_D   
           energy = 0.0;
#endif
#if V_INT_D
		   i_energy = 0;
		   i_use_gain_1=95*i_use_gain;
		   i_use_gain_2=3*i_use_gain;
#endif	

		   i=0;
		   do {   
               /* noise component */
               iLBCdec_inst->seed=(iLBCdec_inst->seed*69069L+1) & (0x80000000L-1);
               randlag = 50 + ((signed long) iLBCdec_inst->seed)%70;

#if V_FLOAT_D 
               if (i < randlag) {
                   randvec[i] = iLBCdec_inst->prevResidual[iLBCdec_inst->blockl+i - randlag];
              } else {
                   randvec[i] =  randvec[i - randlag];
               }
#endif
#if V_INT_D
               if (i < randlag) {
                   i_randvec[i] = iLBCdec_inst->i_prevResidual[iLBCdec_inst->blockl + i - randlag];
              } else {
                   i_randvec[i] =  i_randvec[i - randlag];
               }
#endif   
               /* pitch repeatition component */
               
               if (i < use_lag) {
#if V_FLOAT_D
				   PLCresidual[i] =  iLBCdec_inst->prevResidual[iLBCdec_inst->blockl+ i - use_lag];
#endif
#if V_INT_D
				   i_PLCresidual[i] =  iLBCdec_inst->i_prevResidual[iLBCdec_inst->blockl+ i - use_lag];	// norm=0
#endif 
			   } else {
#if V_FLOAT_D
				   PLCresidual[i] = PLCresidual[i - use_lag];
#endif
#if V_INT_D
				   i_PLCresidual[i] = i_PLCresidual[i - use_lag]; // norm=0
#endif
			   }
   
               /* mix random and periodicity component */
#if V_FLOAT_D   
               if (i<80)
                   PLCresidual[i] = use_gain*(pitchfact *  PLCresidual[i] + ((float)1.0 - pitchfact) * randvec[i]);
               else if (i<160)
                   PLCresidual[i] = (float)0.95*use_gain*(pitchfact * PLCresidual[i] +
				   ((float)1.0 - pitchfact) * randvec[i]);
               else
                   PLCresidual[i] = (float)0.9*use_gain*(pitchfact * PLCresidual[i] +
                               ((float)1.0 - pitchfact) * randvec[i]);
   
               energy += PLCresidual[i] * PLCresidual[i];
#endif
#if V_INT_D	   
			  
               if (i<80)					// i_use_gain==use_gain*10   // overflow?
                   i_PLCresidual[i] = i_use_gain*(i_pitchfact *  i_PLCresidual[i] + (3 - i_pitchfact)*i_randvec[i])/30;
               else if (i<160)							
                   i_PLCresidual[i] = i_use_gain_1*(i_pitchfact * i_PLCresidual[i] + (3 - i_pitchfact) * i_randvec[i])/3000;
               else
                   i_PLCresidual[i] = i_use_gain_2*(i_pitchfact * i_PLCresidual[i] + (3 - i_pitchfact) * i_randvec[i])/100;
   
               i_energy += (i_PLCresidual[i] * i_PLCresidual[i])>>exp;
			   if (i_energy & 0x80000000) {
					exp++;
					i_energy=(i_energy>>1)&0x7fffffff;
			   }
#endif
           }while((++i)<iLBCdec_inst->blockl);
           
           /* less than 30 dB, use only noise */
#if V_FLOAT_D           
           if (sqrt(energy/(float)iLBCdec_inst->blockl) < 30.0) { 
               gain=0.0;
               for (i=0; i<iLBCdec_inst->blockl; i++) {
                   PLCresidual[i] = randvec[i];
               }
           }
#endif
#if V_INT_D
		   if (i_energy/iLBCdec_inst->blockl < (900>>exp)) {
               i_gain=0;
			   memcpy(&i_PLCresidual[0],&i_randvec[0],iLBCdec_inst->blockl*sizeof(int));
           }
#endif

           /* use old LPC */
#if V_FLOAT_D 
           memcpy(PLClpc,iLBCdec_inst->prevLpc, (LPC_FILTERORDER+1)*sizeof(float));
#endif
#if V_INT_D
		   memcpy(i_PLClpc,iLBCdec_inst->i_prevLpc, (LPC_FILTERORDER+1)*sizeof(int));
#endif           
       }
   
       /* no packet loss, copy input */
   
       else {
#if V_FLOAT_D
		   memcpy(PLCresidual, decresidual, iLBCdec_inst->blockl*sizeof(float));
           memcpy(PLClpc, lpc, (LPC_FILTERORDER+1)*sizeof(float));
#endif
#if V_INT_D
           memcpy(i_PLCresidual, i_decresidual, iLBCdec_inst->blockl*sizeof(int));
           memcpy(i_PLClpc, i_lpc, (LPC_FILTERORDER+1)*sizeof(int));
		   norm_plc=iLBCdec_inst->norm_d[3];
#endif
		   iLBCdec_inst->consPLICount = 0;
       }
       
       /* update state */
   
       if (PLI) {
           iLBCdec_inst->prevLag = lag;
#if V_FLOAT_D
		   iLBCdec_inst->per=max_per;
#endif
#if V_INT_D
		   iLBCdec_inst->i_per=i_max_per;
#endif
	   }
   
#if INT_TEST_DEC
	   { // int --> float
		   for (i=0; i<(LPC_FILTERORDER+1); i++)
				PLClpc[i]=(float)i_PLClpc[i];
		   for (i=0; i<iLBCdec_inst->blockl; i++)
				PLCresidual[i]=(float)i_PLCresidual[i];

	   }
#endif
	   iLBCdec_inst->prevPLI = PLI;
#if V_FLOAT_D
	   memcpy(iLBCdec_inst->prevLpc, PLClpc, (LPC_FILTERORDER+1)*sizeof(float));
       memcpy(iLBCdec_inst->prevResidual, PLCresidual, iLBCdec_inst->blockl*sizeof(float));
#endif
#if V_INT_D
	   memcpy(iLBCdec_inst->i_prevLpc, i_PLClpc, (LPC_FILTERORDER+1)*sizeof(int));
	   if (norm_plc==0)
			memcpy(iLBCdec_inst->i_prevResidual, i_PLCresidual, iLBCdec_inst->blockl*sizeof(int));
	   else {
		   i=0;
		   do {
				iLBCdec_inst->i_prevResidual[i]=i_PLCresidual[i]<<norm_plc;
			}while((++i)<iLBCdec_inst->blockl);
	   }
#endif
   }
   
   
   
   
