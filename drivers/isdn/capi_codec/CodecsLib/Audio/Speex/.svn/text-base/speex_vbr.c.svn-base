/* Copyright (C) 2002 Jean-Marc Valin 
   File: vbr.c

   VBR-related routines

   Redistribution and use in source and binary forms, with or without
   modification, are permitted provided that the following conditions
   are met:
   
   - Redistributions of source code must retain the above copyright
   notice, this list of conditions and the following disclaimer.
   
   - Redistributions in binary form must reproduce the above copyright
   notice, this list of conditions and the following disclaimer in the
   documentation and/or other materials provided with the distribution.
   
   - Neither the name of the Xiph.org Foundation nor the names of its
   contributors may be used to endorse or promote products derived from
   this software without specific prior written permission.
   
   THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
   ``AS IS'' AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
   LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
   A PARTICULAR PURPOSE ARE DISCLAIMED.  IN NO EVENT SHALL THE FOUNDATION OR
   CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
   EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
   PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR
   PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF
   LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING
   NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
   SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

*/

#include "config.h"

#if SPEEX_ENABLE_VBR || SPEEX_ENABLE_VAD
#include "speex_vbr.h"
#ifndef __KERNEL__
#include <math.h>
#endif


#define sqr(x) ((x)*(x))

#define MIN_ENERGY 6000
#define NOISE_POW .3

//static spx_word32_t norm_l_p(spx_word32_t L_var1);
//static spx_word32_t i_pow_0_3(spx_word32_t anEner);
//static spx_word32_t i_log_shift(spx_word32_t L_x, spx_word32_t ener_shift);	// result q10
//static spx_word32_t i_log(spx_word32_t L_x);	// result q10


const float vbr_nb_thresh[9][11]={
   {-1.0, -1.0, -1.0, -1.0, -1.0, -1.0, -1.0, -1.0, -1.0, -1.0, -1.0}, /*   CNG   */
   { 3.5,  2.5,  2.0,  1.2,  0.5,  0.0, -0.5, -0.7, -0.8, -0.9, -1.0}, /*  2 kbps */
   {10.0,  6.5,  5.2,  4.5,  3.9,  3.5,  3.0,  2.5,  2.3,  1.8,  1.0}, /*  6 kbps */
   {11.0,  8.8,  7.5,  6.5,  5.0,  3.9,  3.9,  3.9,  3.5,  3.0,  1.0}, /*  8 kbps */
   {11.0, 11.0,  9.9,  9.0,  8.0,  7.0,  6.5,  6.0,  5.0,  4.0,  2.0}, /* 11 kbps */
   {11.0, 11.0, 11.0, 11.0,  9.5,  9.0,  8.0,  7.0,  6.5,  5.0,  3.0}, /* 15 kbps */
   {11.0, 11.0, 11.0, 11.0, 11.0, 11.0,  9.5,  8.5,  8.0,  6.5,  4.0}, /* 18 kbps */
   {11.0, 11.0, 11.0, 11.0, 11.0, 11.0, 11.0, 11.0,  9.8,  7.5,  5.5}, /* 24 kbps */ 
   { 8.0,  5.0,  3.7,  3.0,  2.5,  2.0,  1.8,  1.5,  1.0,  0.0,  0.0}  /*  4 kbps */
};


const float vbr_hb_thresh[5][11]={
   {-1.0, -1.0, -1.0, -1.0, -1.0, -1.0, -1.0, -1.0, -1.0, -1.0, -1.0}, /* silence */
   {-1.0, -1.0, -1.0, -1.0, -1.0, -1.0, -1.0, -1.0, -1.0, -1.0, -1.0}, /*  2 kbps */
   {11.0, 11.0,  9.5,  8.5,  7.5,  6.0,  5.0,  3.9,  3.0,  2.0,  1.0}, /*  6 kbps */
   {11.0, 11.0, 11.0, 11.0, 11.0,  9.5,  8.7,  7.8,  7.0,  6.5,  4.0}, /* 10 kbps */
   {11.0, 11.0, 11.0, 11.0, 11.0, 11.0, 11.0, 11.0,  9.8,  7.5,  5.5}  /* 18 kbps */ 
};

const float vbr_uhb_thresh[2][11]={
   {-1.0, -1.0, -1.0, -1.0, -1.0, -1.0, -1.0, -1.0, -1.0, -1.0, -1.0}, /* silence */
   { 3.9,  2.5,  0.0,  0.0,  0.0,  0.0,  0.0,  0.0,  0.0,  0.0, -1.0}  /*  2 kbps */
};



/*
  This function should analyse the signal and decide how critical the
  coding error will be perceptually. The following factors should be
  taken into account:

  -Attacks (positive energy derivative) should be coded with more bits

  -Stationary voiced segments should receive more bits

  -Segments with (very) low absolute energy should receive less bits (maybe
  only shaped noise?)

  -DTX for near-zero energy?

  -Stationary fricative segments should have less bits

  -Temporal masking: when energy slope is decreasing, decrease the bit-rate

  -Decrease bit-rate for males (low pitch)?

  -(wideband only) less bits in the high-band when signal is very 
  non-stationary (harder to notice high-frequency noise)???

*/
#define POW_SHIFT 10


#if VBR_INT
void vbr_init(VBRState *vbr)
{
   int i;

   vbr->average_energy=0;
   vbr->last_energy=1;
   vbr->last_ener_shift=0;
//   vbr->accum_sum=0;
   vbr->energy_alpha=1;
   vbr->soft_pitch=0;
   vbr->last_pitch_coef=0;
   vbr->last_quality=0;

   vbr->noise_accum = 68<<POW_SHIFT;
   vbr->noise_accum_count=5;
   vbr->noise_level=vbr->noise_accum/vbr->noise_accum_count;
   vbr->consec_noise=0;


   for (i=0;i<VBR_MEMORY_SIZE;i++)
      vbr->last_log_energy[i] = 8908;	//log(MIN_ENERGY)*1024;
}



float vbr_analysis(VBRState *vbr, spx_word16_t *sig, int len, int pitch, spx_word16_t pitch_coef)
{
   int i;
   spx_word32_t ener=0, ener1=0, ener2=0;
   spx_word32_t qual=7000;
   int va;
   spx_word32_t log_energy;		// Q10
   spx_word32_t non_st=0;		// Q10
   spx_word32_t voicing;		// Q6
   spx_word32_t pow_ener;		// Q10
   spx_word32_t max_val=0;
   spx_word32_t sig_shift=0, ener_shift;	
   spx_word16_t temp;
   spx_word32_t min_ener=MIN_ENERGY;

   static const int SHIFT_LOG[6]={0.30103*0, 0.30103*2, 0.30103*4, 0.30103*6, 0.30103*8, 0.30103*10};
//   static const spx_word16_t SHIFT_POW[6] = { 0, 1.516, 2.297, 3.482, 5.278, 8}; // 2^(0.6*sig_shift)
   static const spx_word16_t SHIFT_POW[6] = { 64, 97, 147, 223, 338, 512}; // 2^(0.6*sig_shift)

   for (i=0; i<len; i++) {
		temp=sig[i];	
		if (temp<0)
			temp=-temp;
		if (temp>max_val)
			max_val=temp;
   }
   while(max_val>2574) {			// maxFrameSize=320
	   sig_shift++;
	   max_val>>=1;
   }
   for (i=0;i<len>>1;i++) {
        temp = SHR32(sig[i],sig_shift);
		ener1 = MAC16_16(ener1,temp,temp);
   }
   for (i=len>>1;i<len;i++) {
        temp = SHR32(sig[i],sig_shift);
	    ener2 = MAC16_16(ener2,temp,temp);
   }
    ener=ADD32(ener1,ener2);
	ener_shift=sig_shift<<1;
	min_ener>>=ener_shift;
    //log_energy = log(((float)ener*pow(2,ener_shift)));	// float test
    log_energy = (i_log(ener,ener_shift));
    for (i=0;i<VBR_MEMORY_SIZE;i++)
		non_st += sqr(log_energy-vbr->last_log_energy[i])>>10;

   if (non_st>30720*VBR_MEMORY_SIZE)
	   non_st = 30720*VBR_MEMORY_SIZE;
   voicing = 3*(pitch_coef-26)*ABS(pitch_coef-26);				// 0.4 --> 25.6 // overflow ?
   // average_energy overflow tests!
   vbr->average_energy = (((((10-vbr->energy_alpha)*(vbr->average_energy<<vbr->last_ener_shift))>>ener_shift) + vbr->energy_alpha*ener)/10);
   vbr->noise_level=(vbr->noise_accum)/vbr->noise_accum_count;
   pow_ener = (i_pow_0_3(ener)*SHIFT_POW[sig_shift]);
//   pow_ener = (pow(ener,0.3)*pow(2,POW_SHIFT)*SHIFT_POW[sig_shift])/pow(2,6); // float test

   if (vbr->noise_accum_count<6 && ener>min_ener)
      vbr->noise_accum = (5*pow_ener);

   if ((voicing<1229 && non_st < 30720 && pow_ener*5 < 6*vbr->noise_level)		// 0.4 --> 25.6   0.3 --> 19.2
       || (voicing<1229 && non_st < 7680 && pow_ener*2 < 3*vbr->noise_level)
       || (voicing<1638 && non_st < 7680 && pow_ener*5 < 6*vbr->noise_level)
       || (voicing<0 && non_st < 7680))
   {
      spx_word32_t tmp;
      va = 0;
      vbr->consec_noise++;
      if (pow_ener > 3*vbr->noise_level)
         tmp = 3*vbr->noise_level;
      else 
         tmp = pow_ener;
      if (vbr->consec_noise>=4)
      {
         vbr->noise_accum = 19*vbr->noise_accum/20 + (5*tmp);
         vbr->noise_accum_count = 19*vbr->noise_accum_count/20 + 5;
      }
   } else {
      va = 1;
      vbr->consec_noise=0;
   }

   if (pow_ener < vbr->noise_level && ener>min_ener)
   {
      vbr->noise_accum = 19*vbr->noise_accum/20 + (5*pow_ener);
      vbr->noise_accum_count = 19*vbr->noise_accum_count/20 + 5;      
   }

   /* Checking for very low absolute energy */
   if (ener < (30000>>ener_shift))
   {
      qual -= 700;
      if (ener < (10000>>ener_shift))
         qual-=700;
      if (ener < (3000>>ener_shift))
         qual-=700;
   } else {
      int short_diff;	// Q10
	  int long_diff;	// Q10
//	  short_diff = log(((float)(ener*pow(2,ener_shift)+1))/(1+((float)vbr->last_energy*pow(2,vbr->last_ener_shift))));	// float test
	  short_diff = i_log(ener+(1>>ener_shift))-i_log((1>>vbr->last_ener_shift)+vbr->last_energy)+(ener_shift-vbr->last_ener_shift)*710;
//    long_diff = log(((float)(ener*pow(2,ener_shift)+1))/(1+vbr->average_energy*pow(2,ener_shift)));	//float test
	  long_diff = i_log(ener+(1>>ener_shift))-i_log((1>>ener_shift)+vbr->average_energy);	// Q10
      /*fprintf (stderr, "%f %f\n", short_diff, long_diff);*/

      if (long_diff<-5120)
         long_diff=-5120;
      if (long_diff>2048)
         long_diff=2048;

      if (long_diff>0)
         qual += (600*long_diff)>>10;
      if (long_diff<0)
         qual += (500*long_diff)>>10;
      if (short_diff>0)
      {
         if (short_diff>5120)
            short_diff=5120;
         qual += (500*short_diff)>>10;
      }
      /* Checking for energy increases */
      if (ener2 > 8*ener1/5)
         qual += 500;
   }
   vbr->last_energy = ener;	
   vbr->last_ener_shift = ener_shift;
   vbr->soft_pitch = (3*vbr->soft_pitch + 2*pitch_coef)/5;		// (pitch_coef<<6)
   qual += (2200*(pitch_coef + vbr->soft_pitch-51))>>6;			// todo Genauigkeit 0.4*(1<<6) 

   if (qual < vbr->last_quality)
      qual = (qual + vbr->last_quality)>>1;
   if (qual<4000)
      qual=4000;
   if (qual>10000)
      qual=10000;
   
  if (vbr->consec_noise>=3)
      qual=4000;

  if (vbr->consec_noise)	{
      //qual -= 1000 * (log(3.0 + vbr->consec_noise))-1099;	// float test
      qual -=(1000*i_log(3 + vbr->consec_noise)-(1099<<10))>>10;	// todo test overflow
  }
  if (qual<0)
      qual=0;
   
   if (ener<(60000>>ener_shift))
   {
	   if (vbr->consec_noise > 2) {
//         qual-=500*(log(3.0 + vbr->consec_noise))-549;	// float test
         qual-=(500*i_log(3 + vbr->consec_noise)-(549<<10))>>10;	// todo test overflow
	   }
	   if (ener<(10000>>ener_shift) && vbr->consec_noise>2) {
//         qual-=500*(log(3.0 + vbr->consec_noise))-549;	// float test
         qual-=(500*i_log(3 + vbr->consec_noise)-(549<<10))>>10;	// todo test overflow
	   }
      if (qual < 0)
         qual=0;
//      qual += 300*log(((float)ener*pow(2,ener_shift))) - 3301;	// float test
      qual += ((300*i_log(ener)+ener_shift*212935)>>10) - 3301;

   }
   if (qual<-1000)
      qual=-1000;

   /*printf ("%f %f %f %f %d\n", qual, voicing, non_st, pow_ener/(.01+vbr->noise_level), va);*/

   vbr->last_pitch_coef = pitch_coef;
   vbr->last_quality = qual;

   for (i=VBR_MEMORY_SIZE-1;i>0;i--)
      vbr->last_log_energy[i] = vbr->last_log_energy[i-1];

   vbr->last_log_energy[0] = log_energy;

   /*printf ("VBR: %f %f %f %d %f\n", (float)(log_energy-log(vbr->average_energy+MIN_ENERGY)), non_st, voicing, va, vbr->noise_level);*/

   return (float)qual/1000;	// todo tabelle vbr_nb_thresh in int anpassen (*1000)
}

/* Funktion    pow_ener = pow(ener*2^(2*sig_shift),NOISE_POW)*; */
spx_word32_t i_pow_0_3(spx_word32_t anEner) {
	static const spx_word32_t pow_table[49] = {	
												415,	   423,	   430, 	437,	   444,	   451,
												457,	   463,	   469, 	475,	   481,	   486,
												491,	   497,	   502,		507,	   511,	   516,
												521,	   525,	   530,		534,	   539,	   543,
												547,	   551,	   555,		559,	   563,	   567,
												570,	   574,	   578,		581,	   585,	   588,
												592,	   595,	   599,		602,	   605,	   608,
												612,	   615,	   618,		621,	   624,	   627,
												630	
											};

/*	static const spx_word16_t exp_table[32] = { 1, 1.5157, 2.297, 3.482, 5.278, 8, 12.1257, 18.379, 27.858, 42.224, 64,
												97.006, 147.033, 222.86, 337.794, 512 }; */

	static const spx_word16_t exp_table_den[32] = { 1, 3, 9, 7, 5, 8, 12, 18, 28, 42, 64,
												97, 147, 223, 338, 512 };
	static const spx_word16_t exp_table_num[32] = { 0, 1, 2, 1, 0, 0, 0, 0, 0, 0, 0,
												0, 0, 0, 0, 0 };


	spx_word32_t i,a;
	// normalize
	spx_word32_t exp=norm_l_p(anEner);
	anEner<<=exp;

	if(exp & 1)  {// If exponant odd -> shift right
		anEner>>= 1;
	}
	exp>>=1;

	i   = (anEner >> 25) - 16;             /* Extract b25-b31 */
	a   = (anEner >> 10) & 0x7fff;         /* Extract b10-b24 */
	return ((((pow_table[i]<<15) + (pow_table[i+1] - pow_table[i]) * a )>> 15)<<(exp_table_num[exp]+(POW_SHIFT-6))) / exp_table_den[exp];
}

spx_word32_t i_log_shift(spx_word32_t L_x, spx_word32_t ener_shift)	// result q10
{			

static const spx_word16_t tablog[33]=	{	21293,	 21324,	 21355,
												21385,	 21414,	 21442,
												21469,	 21496,	 21521,
												21547,	 21571,	 21596,
												21619,	 21642,	 21665,
												21687,	 21708,	 21729,
												21750,	 21770,	 21790,
												21810,	 21829,	 21848,
												21866,	 21884,	 21902,
												21919,	 21937,	 21954,
												21970,	 21987,	 22003
											};


  spx_word32_t exp=norm_l_p(L_x);
  spx_word32_t i, a;

  L_x <<= exp;               /* L_x is normalized */

  a = (L_x >> 9) & 0xfffe; /* Extract b10-b24 of fraction */
  i = (L_x >> 25) - 32;    /* Extract b25-b31 */

  return (((tablog[i] << 16) - (tablog[i] - tablog[i+1]) * a) >> 16)+710*(ener_shift-exp);
}


spx_word32_t i_log(spx_word32_t L_x)	// result q10
{			

	static const spx_word16_t tablog[33]=	{	21293,	 21324,	 21355,
												21385,	 21414,	 21442,
												21469,	 21496,	 21521,
												21547,	 21571,	 21596,
												21619,	 21642,	 21665,
												21687,	 21708,	 21729,
												21750,	 21770,	 21790,
												21810,	 21829,	 21848,
												21866,	 21884,	 21902,
												21919,	 21937,	 21954,
												21970,	 21987,	 22003
											};


  spx_word32_t exp=norm_l_p(L_x);
  spx_word32_t i, a;

  L_x <<= exp;               /* L_x is normalized */

  a = (L_x >> 9) & 0xfffe; /* Extract b10-b24 of fraction */
  i = (L_x >> 25) - 32;    /* Extract b25-b31 */

  return ((tablog[i] << 16) - (tablog[i] - tablog[i+1]) * a -46516320*exp )>> 16;
}

// L_var 1 must be positive !
static spx_word32_t norm_l_p(spx_word32_t L_var1)
{
    spx_word32_t var_out;

    if(L_var1 == 0) return 0;

	for(var_out = 0;L_var1 < (spx_word32_t)0x40000000L;var_out++) {
        L_var1 <<= 1L;
    }

    return var_out;
}

#else

void vbr_init(VBRState *vbr)
{
   int i;

   vbr->average_energy=0;
   vbr->last_energy=1;
   vbr->accum_sum=0;
   vbr->energy_alpha=.1;
   vbr->soft_pitch=0;
   vbr->last_pitch_coef=0;
   vbr->last_quality=0;

   vbr->noise_accum = .05*pow(MIN_ENERGY, NOISE_POW);
   vbr->noise_accum_count=.05;
   vbr->noise_level=vbr->noise_accum/vbr->noise_accum_count;
   vbr->consec_noise=0;


   for (i=0;i<VBR_MEMORY_SIZE;i++)
      vbr->last_log_energy[i] = log(MIN_ENERGY);
}

float vbr_analysis(VBRState *vbr, spx_word16_t *sig, int len, int pitch, float pitch_coef)
{
   int i;
   float ener=0, ener1=0, ener2=0;
   float qual=7;
   int va;
   float log_energy;
   float non_st=0;
   float voicing;
   float pow_ener;

   for (i=0;i<len>>1;i++)
      ener1 += ((float)sig[i])*sig[i];

   for (i=len>>1;i<len;i++)
      ener2 += ((float)sig[i])*sig[i];
   ener=ener1+ener2;

   log_energy = log(ener+MIN_ENERGY);
   for (i=0;i<VBR_MEMORY_SIZE;i++)
      non_st += sqr(log_energy-vbr->last_log_energy[i]);
   non_st =  non_st/(30*VBR_MEMORY_SIZE);
   if (non_st>1)
      non_st=1;

   voicing = 3*(pitch_coef-.4)*fabs(pitch_coef-.4);
   vbr->average_energy = (1-vbr->energy_alpha)*vbr->average_energy + vbr->energy_alpha*ener;
   vbr->noise_level=vbr->noise_accum/vbr->noise_accum_count;

   pow_ener = pow(ener,NOISE_POW);

   if (vbr->noise_accum_count<.06 && ener>MIN_ENERGY)
      vbr->noise_accum = .05*pow_ener;

   if ((voicing<.3 && non_st < .2 && pow_ener < 1.2*vbr->noise_level)
       || (voicing<.3 && non_st < .05 && pow_ener < 1.5*vbr->noise_level)
       || (voicing<.4 && non_st < .05 && pow_ener < 1.2*vbr->noise_level)
       || (voicing<0 && non_st < .05))
   {
      float tmp;
      va = 0;
      vbr->consec_noise++;
      if (pow_ener > 3*vbr->noise_level)
         tmp = 3*vbr->noise_level;
      else 
         tmp = pow_ener;
      if (vbr->consec_noise>=4)
      {
         vbr->noise_accum = .95*vbr->noise_accum + .05*tmp;
         vbr->noise_accum_count = .95*vbr->noise_accum_count + .05;
      }
   } else {
      va = 1;
      vbr->consec_noise=0;
   }

   if (pow_ener < vbr->noise_level && ener>MIN_ENERGY)
   {
      vbr->noise_accum = .95*vbr->noise_accum + .05*pow_ener;
      vbr->noise_accum_count = .95*vbr->noise_accum_count + .05;      
   }

   /* Checking for very low absolute energy */
   if (ener < 30000)
   {
      qual -= .7;
      if (ener < 10000)
         qual-=.7;
      if (ener < 3000)
         qual-=.7;
   } else {
      float short_diff, long_diff;
      short_diff = log((ener+1)/(1+vbr->last_energy));
      long_diff = log((ener+1)/(1+vbr->average_energy));
      /*fprintf (stderr, "%f %f\n", short_diff, long_diff);*/

      if (long_diff<-5)
         long_diff=-5;
      if (long_diff>2)
         long_diff=2;

      if (long_diff>0)
         qual += .6*long_diff;
      if (long_diff<0)
         qual += .5*long_diff;
      if (short_diff>0)
      {
         if (short_diff>5)
            short_diff=5;
         qual += .5*short_diff;
      }
      /* Checking for energy increases */
      if (ener2 > 1.6*ener1)
         qual += .5;
   }
   vbr->last_energy = ener;
   vbr->soft_pitch = .6*vbr->soft_pitch + .4*pitch_coef;
   qual += 2.2*((pitch_coef-.4) + (vbr->soft_pitch-.4));

   if (qual < vbr->last_quality)
      qual = .5*qual + .5*vbr->last_quality;
   if (qual<4)
      qual=4;
   if (qual>10)
      qual=10;
   
   /*
   if (vbr->consec_noise>=2)
      qual-=1.3;
   if (vbr->consec_noise>=5)
      qual-=1.3;
   if (vbr->consec_noise>=12)
      qual-=1.3;
   */
   if (vbr->consec_noise>=3)
      qual=4;

   if (vbr->consec_noise)
      qual -= 1.0 * (log(3.0 + vbr->consec_noise)-log(3));
   if (qual<0)
      qual=0;
   
   if (ener<60000)
   {
      if (vbr->consec_noise>2)
         qual-=0.5*(log(3.0 + vbr->consec_noise)-log(3));
      if (ener<10000&&vbr->consec_noise>2)
         qual-=0.5*(log(3.0 + vbr->consec_noise)-log(3));
      if (qual<0)
         qual=0;
      qual += .3*log(ener/60000.0);
   }
   if (qual<-1)
      qual=-1;

   /*printf ("%f %f %f %f %d\n", qual, voicing, non_st, pow_ener/(.01+vbr->noise_level), va);*/

   vbr->last_pitch_coef = pitch_coef;
   vbr->last_quality = qual;

   for (i=VBR_MEMORY_SIZE-1;i>0;i--)
      vbr->last_log_energy[i] = vbr->last_log_energy[i-1];
   vbr->last_log_energy[0] = log_energy;

   /*printf ("VBR: %f %f %f %d %f\n", (float)(log_energy-log(vbr->average_energy+MIN_ENERGY)), non_st, voicing, va, vbr->noise_level);*/

   return qual;
}
#endif

void vbr_destroy(VBRState *vbr)
{
}
#endif
