   
   /******************************************************************
   
       iLBC Speech Coder ANSI-C Source Code
   
       hpInput.c 
   
       Copyright (C) The Internet Society (2004). 
       All Rights Reserved.
   
   ******************************************************************/
   
   #include "constants.h"
   #include "intops.h"
   #include "hpInput.h"

   /*----------------------------------------------------------------*
    *  Input high-pass filter                          
    *---------------------------------------------------------------*/
 #if V_FLOAT_E 
   void hpInput( 
       float *In,  /* (i) vector to filter */
       int len,    /* (i) length of vector to filter */
       float *Out, /* (o) the resulting filtered vector */
       float *mem  /* (i/o) the filter state */
   ){
       int i;
       float *pi, *po;
   
       /* all-zero section*/
   
       pi = &In[0];
       po = &Out[0];
       for (i=0; i<len; i++) {
           *po = hpi_zero_coefsTbl[0] * (*pi);
           *po += hpi_zero_coefsTbl[1] * mem[0];
           *po += hpi_zero_coefsTbl[2] * mem[1];
   
           mem[1] = mem[0];
           mem[0] = *pi;
           po++;
           pi++;
   
       }
   
       /* all-pole section*/
   
       po = &Out[0];
       for (i=0; i<len; i++) {
           *po -= hpi_pole_coefsTbl[1] * mem[2];
           *po -= hpi_pole_coefsTbl[2] * mem[3];
   
           mem[3] = mem[2];
           mem[2] = *po;
           po++;
       }
   }
#endif
#if V_INT_E
/*------------------------------------------------------------------------*
 * 2nd order high pass filter with cut off frequency at 140 Hz.           *
 * Designed with SPPACK efi command -40 dB att, 0.25 ri.                  *
 *                                                                        *
 * Algorithm:                                                             *
 *                                                                        *
 *  y[i] = b[0]*x[i]/2 + b[1]*x[i-1]/2 + b[2]*x[i-2]/2                    *
 *                     + a[1]*y[i-1]   + a[2]*y[i-2];                     *
 *                                                                        *
 *     b[3] = {0.92727435E+00, -0.18544941E+01, 0.92727435E+00};          *
 *     a[3] = {0.10000000E+01, 0.19059465E+01, -0.91140240E+00};          *
 *     float hpi_zero_coefsTbl[3] = {
       (float)0.92727436, (float)-1.8544941, (float)0.92727436};
	   float hpi_pole_coefsTbl[3] = {
       (float)1.0, (float)-1.9059465, (float)0.9114024};
                                                                   *
 *  Input are divided by two in the filtering process.                    *
 *-----------------------------------------------------------------------*/
   void i_hpInput( 
       short * restrict In,  /* (i) vector to filter */
       iLBC_Enc_Inst_t *iLBCenc_inst   /* (i/o) the general encoder */

   ){
       int i=0;
	   int xo;
	   int xi;
	   int *mem=iLBCenc_inst->i_hpimem;
   
       /* all-zero section*/
	   do {

			xi = In[i];

		    xo = (Word32)(((__int64)mem[2] * 7807)>>16) + (Word32)(((__int64)mem[3] * -3733)>>16 ) +
	        (xi + mem[1]) * 1899 + mem[0] * -3798;
			xo = L_shl(xo, 4);      // Q28 --> Q31 (Q12 --> Q15) 
	

           mem[1] = mem[0];
           mem[0] = xi;
           mem[3] = mem[2];
           mem[2] = xo;
           
		   iLBCenc_inst->i_data[i] = round(L_shl(xo, 1));

       } while((++i)<iLBCenc_inst->blockl); 
   }
#endif
/*
void Pre_Process(
  struct SAudioEncoderG729a * const restrict this,
  Word16 * restrict signalIn)   // Input signal 
{
  int i;
  Word32 y1, y2;
  struct SAudioCodecG729a * codec = &this->codec;
  Word16 *pNewSpeech = this->old_speech + L_TOTAL - L_FRAME;

  y1 = codec->y1;
  y2 = codec->y2;

  for(i=0; i<L_FRAME; i++)
  {
     Word16 x2;
     Word32 L_tmp;

     x2 = codec->x1;
     codec->x1 = codec->x0;
	 codec->x0 = signalIn[i];


     L_tmp = (Word32)(((__int64)y1 * 7807) >> 16) +
             (Word32)(((__int64)y2 * -3733) >> 16) +
	         (codec->x0 + x2) * 1899 + codec->x1 * -3798;
     L_tmp = L_shl(L_tmp, 4);      // Q28 --> Q31 (Q12 --> Q15) 
	 pNewSpeech[i] = round(L_tmp);

	 y2 = y1;
	 y1 = L_tmp;
  }

  codec->y1 = y1;
  codec->y2 = y2;
}
*/
