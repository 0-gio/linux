   
   /******************************************************************
   
       iLBC Speech Coder ANSI-C Source Code
   
       hpOutput.c 
   
       Copyright (C) The Internet Society (2004). 
       All Rights Reserved.
   
   ******************************************************************/
   
   #include "constants.h"
   #include "intops.h"
   #include "hpOutput.h"

   /*----------------------------------------------------------------*
    *  Output high-pass filter                          
    *---------------------------------------------------------------*/
#if V_FLOAT_D  
   void hpOutput(
       float *In,  /* (i) vector to filter */
       int len,/* (i) length of vector to filter */
       float *Out, /* (o) the resulting filtered vector */
       float *mem  /* (i/o) the filter state */
   ){
       int i;
       float *pi, *po;
   
       /* all-zero section*/
   
       pi = &In[0];
       po = &Out[0];
       for (i=0; i<len; i++) {
           *po = hpo_zero_coefsTbl[0] * (*pi);
           *po += hpo_zero_coefsTbl[1] * mem[0];
           *po += hpo_zero_coefsTbl[2] * mem[1];
   
           mem[1] = mem[0];
           mem[0] = *pi;
           po++;
           pi++;
   
       }
   
       /* all-pole section*/
   
       po = &Out[0];
       for (i=0; i<len; i++) {
           *po -= hpo_pole_coefsTbl[1] * mem[2];
           *po -= hpo_pole_coefsTbl[2] * mem[3];
   
           mem[3] = mem[2];
           mem[2] = *po;
           po++;
       }
   }
#endif

/*------------------------------------------------------------------------*
 * Function Post_Process()                                                *
 *                                                                        *
 * Post-processing of output speech.                                      *
 *   - 2nd order high pass filter with cut off frequency at 100 Hz.       *
 *   - Multiplication by two of output speech with saturation.            *
 *-----------------------------------------------------------------------*/
/*------------------------------------------------------------------------*
 * 2nd order high pass filter with cut off frequency at 100 Hz.           *
 * Designed with SPPACK efi command -40 dB att, 0.25 ri.                  *
 *                                                                        *
 * Algorithm:                                                             *
 *                                                                        *
 *  y[i] = b[0]*x[i]   + b[1]*x[i-1]   + b[2]*x[i-2]                      *
 *                     + a[1]*y[i-1]   + a[2]*y[i-2];                     *
 *                                                                        *
 *     b[3] = {0.93980581E+00, -0.18795834E+01, 0.93980581E+00};          *
 *     a[3] = {0.10000000E+01, 0.19330735E+01, -0.93589199E+00};          *
 *-----------------------------------------------------------------------*/

#if V_INT_D
   /* Taken from G729.a */  
   void i_hpOutput(
       int *In,  /* (i) vector to filter */
       iLBC_Dec_Inst_t *iLBCdec_inst,/* (i) Decoder instance */
		short *Out			/* (o) the resulting filtered vector */
){
       int i = 0;
       do {
           int po;
           int in = *In++>>1;

			/*  y[i] = b[0]*x[i]   + b[1]*x[i-1]   + b[2]*x[i-2]    */
			/*                     + a[1]*y[i-1] + a[2] * y[i-2];      */
   		   po =((in + iLBCdec_inst->i_hpomem[1]) * 7699) + (iLBCdec_inst->i_hpomem[0] * -15398) +
		    				(Word32)(((__int64)iLBCdec_inst->i_hpomem[2] * 15836)>>16)+
     						(Word32)(((__int64)iLBCdec_inst->i_hpomem[3]* -7667)>>16);
	       po = L_shl(po, 3);      /* Q29 --> Q31 (Q13 --> Q15) */
				
           iLBCdec_inst->i_hpomem[1] = iLBCdec_inst->i_hpomem[0];
           iLBCdec_inst->i_hpomem[0] = in;
           iLBCdec_inst->i_hpomem[3] = iLBCdec_inst->i_hpomem[2];
           iLBCdec_inst->i_hpomem[2] = po;

           /* Multiplication by two of output speech with saturation. */
           *Out++ = round(L_shl(po,1));		// iLBCdec_inst->norm_d[3]
	   }while(++i<iLBCdec_inst->blockl);
   }
#endif
   
#if 0
void Post_Process(
  struct SAudioDecoderG729a * const this,
 __int16 signalOut[])   /* output signal */
{
  int i;
  struct SAudioCodecG729a * codec = &this->codec;
  
  for(i=0; i<L_FRAME; i++)
  {
     Word32 L_tmp;
     Word16 valout;
     Word16 x2 = codec->x1;
     codec->x1 = codec->x0;
     codec->x0 = this->synth_buf[M + i];

     /*  y[i] = b[0]*x[i]   + b[1]*x[i-1]   + b[2]*x[i-2]    */
     /*                     + a[1]*y[i-1] + a[2] * y[i-2];      */
     L_tmp = (Word32)(((__int64) codec->y1 * 15836)>>16) +
	         (Word32)(((__int64) codec->y2 * -7667)>>16) +
             ((codec->x0 + x2) * 7699) + (codec->x1 * -15398);
     L_tmp = L_shl(L_tmp, 3);      /* Q29 --> Q31 (Q13 --> Q15) */
     /* Multiplication by two of output speech with saturation. */
     valout = round(L_shl(L_tmp, 1));
     signalOut[i] = valout;

	 codec->y2 = codec->y1;
	 codec->y1 = L_tmp;
  }
}

#endif

