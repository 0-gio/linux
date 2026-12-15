   
   /******************************************************************
   
       iLBC Speech Coder ANSI-C Source Code
   
       lsf.c 
   
       Copyright (C) The Internet Society (2004). 
       All Rights Reserved.
   
   ******************************************************************/
   
   #include "iLBC_define.h"

#if V_FLOAT
   #include <math.h>
#endif

	#include "lsf.h"
	#include "constants.h"
	#include "intops.h"
	#include "helpfun.h"

   /*----------------------------------------------------------------*
    *  conversion from lpc coefficients to lsf coefficients 
    *---------------------------------------------------------------*/
#define MYSTEPS LSF_NUMBER_OF_STEPS

// hlp     : q0.15
// pq_coef : q4.24
static int Chebichev24( int hlp, const int pq_coef[5] )
{
	int hlp1, hlp2, hlp3, hlp4, hlp5;/* q24 */

	hlp1 = (hlp<<10) + pq_coef[0]; //+-1.99 Q5.24
	hlp2 = (mul_q31_q15(hlp1,hlp)<<2) -((1<<24)-1)+ pq_coef[1];
	hlp3 = (mul_q31_q15(hlp2,hlp)<<2) - hlp1      + pq_coef[2];
	hlp4 = (mul_q31_q15(hlp3,hlp)<<2) - hlp2      + pq_coef[3];
	hlp5 = (mul_q31_q15(hlp4,hlp)<<1) - hlp3      + pq_coef[4];
	// G.729 macht hier saturierung auf +-1.9
	return hlp5;
}

static int i_cosipol(int freq) {
	int a1, b;
	int omega=freq/LSFCB_FACTOR;
	
	b=i_cos_lsf[omega];
	a1=i_cos_lsf[omega+1]-b;

	return (a1*(freq-LSFCB_FACTOR*omega)+LSFCB_FACTOR*b)/LSFCB_FACTOR;

}



   void i_a2lsf( 
       int *freq,/* (o) lsf coefficients */
       int   *a    /* (i) lpc coefficients */
   ){
       int lsp_index;  
       int p[LPC_HALFORDER+1];//q24
       int q[LPC_HALFORDER+1];//q24
       int old_p, old_q, old;
       int omega, old_omega;
       int i;

       /* out lp:q15 in lp:q15 */
       int chirp;
	   int coef=(int)(LPC_CHIRP_SYNTDENUM*(float)32767);

       chirp = coef;// q15

	   i=1;
	   do {
           a[i] = (chirp * a[i])>>6;
           chirp = (chirp*coef)>>15;
       }while((++i) <= LPC_FILTERORDER);

       p[0] = (1<<24)-1;/* 1.0 */
	   q[0] = (1<<24)-1;/* 1.0 */
	   i=0;
	   do {
           p[i+1] = (a[i + 1] + a[LPC_FILTERORDER - i]) - p[i];
           q[i+1] = (a[i + 1] - a[LPC_FILTERORDER - i]) + q[i];
       }while((++i)<LPC_HALFORDER);
	   p[i] >>= 1;
	   q[i] >>= 1;

	   omega = old_omega = 0;
   
	   old   = 0x7fffffff;
       old_p = 0x7fffffff;
       old_q = 0x7fffffff;
       
       /* Here we loop through lsp_index to find all the 
          LPC_FILTERORDER roots for omega. */ 
	   lsp_index = 0;
       do {
           int step_idx;
           const int * pq_coef;

		   /* Depending on lsp_index being even or odd, we 
           alternatively solve the roots for the two LSP equations. */
		   if ((lsp_index & 0x1) == 0) {
               pq_coef = p+1;
			   old_q = old;
               old = old_p;
           } else {
               pq_coef = q+1;
			   old_p = old;
               old = old_q;
           }
           
           /* Start with low resolution grid */
		   step_idx = 0;
		   do {
			   int step = 1<<(MYSTEPS-1-step_idx);
			   //int xcos = (int)(cos((float)omega * TWO_PI / (float)(LSF_ROOT_GRID*2))*(float)32767);
			   int hlp5 = Chebichev24( i_cos_lsf[omega], pq_coef );

               /* omega >= LSF_ROOT_GRID darf nie auftreten, da sonst der Zugriff
                  i_cos_lsf[omega] eine Zeile weiter oben undefiniert wäre! */
               if (((hlp5^old)&0x80000000) || (omega >= LSF_ROOT_GRID)){
                   
                   if (step_idx == (MYSTEPS - 1)){
                       freq[lsp_index] = omega;
                       if (L_abs(hlp5) >= L_abs(old)) 
                           freq[lsp_index] -= step;
					   freq[lsp_index]*=LSFCB_FACTOR;

                       old = 0x7FFFFFFF;
                       if (hlp5 < 0)
                           old = ~old;

                       omega = old_omega;
                       step_idx = MYSTEPS;
                   } else {
                       if (step_idx == 0) {
                           old_omega = omega;
                       }

                       step_idx++;
                       step >>= 1;
                       omega -= step;
                   }
               } else {
				 /* increment omega until they are of different sign, 
					and we know there is at least one root between omega 
					and old_omega */
                   old = hlp5;
                   omega += step;
               }
           }while (step_idx < MYSTEPS);

       }while((++lsp_index)<LPC_FILTERORDER);
   }

#if V_FLOAT_E
   void a2lsf( 
       float *freq,/* (o) lsf coefficients */
       float *a    /* (i) lpc coefficients */
   ){
       float steps[LSF_NUMBER_OF_STEPS] = {
		(float)0.00635, 
		(float)0.003175, 
		(float)0.0015875, 
		(float)0.00079375
	   };
       float step;
       int step_idx;
       int lsp_index;  
       float p[LPC_HALFORDER];
       float q[LPC_HALFORDER];
       float p_pre[LPC_HALFORDER];
       float q_pre[LPC_HALFORDER];
       float old_p, old_q, *old;
       float *pq_coef; 
       float omega,  old_omega;
       int i;
       float hlp, hlp1, hlp2, hlp3, hlp4, hlp5;
   
       for (i=0; i<LPC_HALFORDER; i++) {
           p[i] = (float)-1.0 * (a[i + 1] + a[LPC_FILTERORDER - i]);
           q[i] = a[LPC_FILTERORDER - i] - a[i + 1];
       }
       
       p_pre[0] = (float)-1.0 - p[0];
       p_pre[1] = - p_pre[0] - p[1];
       p_pre[2] = - p_pre[1] - p[2];
       p_pre[3] = - p_pre[2] - p[3];
       p_pre[4] = - p_pre[3] - p[4];
       p_pre[4] = p_pre[4] / 2;
       
       q_pre[0] = (float)1.0 - q[0];
       q_pre[1] = q_pre[0] - q[1];
       q_pre[2] = q_pre[1] - q[2];
       q_pre[3] = q_pre[2] - q[3];
       q_pre[4] = q_pre[3] - q[4];
       q_pre[4] = q_pre[4] / 2;
       
       omega = 0.0;
       old_omega = 0.0;
   
       old_p = FLOAT_MAX;
       old_q = FLOAT_MAX;
       
       /* Here we loop through lsp_index to find all the 
          LPC_FILTERORDER roots for omega. */  
   
       for (lsp_index = 0; lsp_index<LPC_FILTERORDER; lsp_index++) {
           
           /* Depending on lsp_index being even or odd, we 
           alternatively solve the roots for the two LSP equations. */
   
           
           if ((lsp_index & 0x1) == 0) {
               pq_coef = p_pre;
               old = &old_p;
           } else {
               pq_coef = q_pre;
               old = &old_q;
           }
           
           /* Start with low resolution grid */
   
           for (step_idx = 0, step = steps[step_idx]; 
               step_idx < LSF_NUMBER_OF_STEPS;){
               
               /*  cos(10piw) + pq(0)cos(8piw) + pq(1)cos(6piw) + 
               pq(2)cos(4piw) + pq(3)cod(2piw) + pq(4) */
   
               hlp = (float)cos(omega * TWO_PI);
               hlp1 = (float)2.0 * hlp + pq_coef[0];
               hlp2 = (float)2.0 * hlp * hlp1 - (float)1.0 + 
                   pq_coef[1];
               hlp3 = (float)2.0 * hlp * hlp2 - hlp1 + pq_coef[2];
               hlp4 = (float)2.0 * hlp * hlp3 - hlp2 + pq_coef[3];
               hlp5 = hlp * hlp4 - hlp3 + pq_coef[4];
               
               
               if (((hlp5 * (*old)) <= 0.0) || (omega >= 0.5)){
                   
                   if (step_idx == (LSF_NUMBER_OF_STEPS - 1)){
                       
                       if (fabs(hlp5) >= fabs(*old)) {
                           freq[lsp_index] = omega - step;
                       } else {
                           freq[lsp_index] = omega;
                       }   
                       
                       
                       if ((*old) >= 0.0){
                           *old = (float)-1.0 * FLOAT_MAX;
                       } else {
                           *old = FLOAT_MAX;
                       }
   
                       omega = old_omega;
                       step_idx = 0;
                       
                       step_idx = LSF_NUMBER_OF_STEPS;
                   } else {
                       
                       if (step_idx == 0) {
                           old_omega = omega;
                       }
   
                       step_idx++;
                       omega -= steps[step_idx];
   
                       /* Go back one grid step */
   
                       step = steps[step_idx];
                   }
               } else {
                   
               /* increment omega until they are of different sign, 
               and we know there is at least one root between omega 
               and old_omega */
                   *old = hlp5;
                   omega += step;
               }
           }
       }
   
       for (i = 0; i<LPC_FILTERORDER; i++) {
           freq[i] = freq[i] * TWO_PI;
       }
   }
#endif

   /*----------------------------------------------------------------*
    *  conversion from lsf coefficients to lpc coefficients 
    *---------------------------------------------------------------*/
#define QBITS 25
#define ONE2Q(q) ((1<<(q))-1)

void i_lsf2a( 
       int *a_coef,  /* (o) lpc coefficients */
       int *lsf1,    /* (i) first lsf coefficient vector */
       int *lsf2,    /* (i) second lsf coefficient vector */
       int coef_a, /* (i) interpolation weight divident */
       int coef_b /* (i) interpolation weight divisor */
   ){
       int i, j;
       int p[LPC_HALFORDER], q[LPC_HALFORDER];
       int a[LPC_HALFORDER + 1], a1[LPC_HALFORDER], a2[LPC_HALFORDER];
       int b[LPC_HALFORDER + 1], b1[LPC_HALFORDER], b2[LPC_HALFORDER];
       int invcoef = coef_b - coef_a;
#if 0   
       for (i=0; i<LPC_FILTERORDER; i++) {
           freq[i] = freq[i] * PI2;
       }
   
       /* Check input for ill-conditioned cases.  This part is not 
       found in the TIA standard.  It involves the following 2 IF 
       blocks. If "freq" is judged ill-conditioned, then we first 
       modify freq[0] and freq[LPC_HALFORDER-1] (normally 
       LPC_HALFORDER = 10 for LPC applications), then we adjust 
       the other "freq" values slightly */
   
       if ((freq[0] <= 0.0) || (freq[LPC_FILTERORDER - 1] >= 0.5)){
		   float hlp;

           if (freq[0] <= 0.0) {
               freq[0] = (float)0.022;
           }
              
           if (freq[LPC_FILTERORDER - 1] >= 0.5) {
               freq[LPC_FILTERORDER - 1] = (float)0.499;
           }
   
           hlp = (freq[LPC_FILTERORDER - 1] - freq[0]) / 
               (float) (LPC_FILTERORDER - 1);
   
           for (i=1; i<LPC_FILTERORDER; i++) {
               freq[i] = freq[i - 1] + hlp;
           }
       }

	   memset(a1, 0, LPC_HALFORDER*sizeof(float));
       memset(a2, 0, LPC_HALFORDER*sizeof(float));
       memset(b1, 0, LPC_HALFORDER*sizeof(float));
       memset(b2, 0, LPC_HALFORDER*sizeof(float));
       memset(a, 0, (LPC_HALFORDER+1)*sizeof(float));
       memset(b, 0, (LPC_HALFORDER+1)*sizeof(float));
#endif

       /* p[i] and q[i] compute cos(2*pi*omega_{2j}) and 
       cos(2*pi*omega_{2j-1} in eqs. 4.2.2.2-1 and 4.2.2.2-2.  
       Note that for this code p[i] specifies the coefficients 
       used in .Q_A(z) while q[i] specifies the coefficients used 
       in .P_A(z) */

	   /* first try: p,q are q15 and a,b are QBITS */
	   /* convert from [0..PI) to [-1..+1), lsp to lsf */
	   j=0;
	   i=0;
	   do {
		   a[i]=a1[i]=ONE2Q(QBITS);
		   b[i]=b1[i]=ONE2Q(QBITS);
		   a2[i]=0;
		   b2[i]=0;

//		   p[i] = (int)(cos((float)freq[2*i  ] * TWO_PI / (float)(LSF_ROOT_GRID*2*LSFCB_FACTOR))*(float)32767);
//         q[i] = (int)(cos((float)freq[2*i+1] * TWO_PI / (float)(LSF_ROOT_GRID*2*LSFCB_FACTOR))*(float)32767);
		   p[i] = i_cosipol((coef_a * *lsf1++ + invcoef * *lsf2++) / coef_b);
		   q[i] = i_cosipol((coef_a * *lsf1++ + invcoef * *lsf2++) / coef_b);
       } while ((++i)<LPC_HALFORDER);

	   a[LPC_HALFORDER]=ONE2Q(QBITS);
	   b[LPC_HALFORDER]=ONE2Q(QBITS);

//	   a[0] =   ONE2Q(QBITS) ;/*  0.25 * 4 */
	   b[0] = (-ONE2Q(QBITS));/* -0.25 * 4 */

       *a_coef++ = ONE2Q(QBITS)>>(QBITS-LSF_S_W);
	   j=1;
       do {
		   i=0;
		   do {
			   a[i + 1] = a[i] - (int)(((__int64)a1[i] * p[i]) >> 14) + a2[i];
			   b[i + 1] = b[i] - (int)(((__int64)b1[i] * q[i]) >> 14) + b2[i];
               a2[i] = a1[i];
               a1[i] = a[i];
               b2[i] = b1[i];
               b1[i] = b[i];
           } while((++i)<LPC_HALFORDER);

           *a_coef++ = (a[LPC_HALFORDER] + b[LPC_HALFORDER])>>(QBITS-LSF_S_W+1);

		   a[0] = b[0] = 0;
       }  while ((++j)<=LPC_FILTERORDER);
   }
#if V_FLOAT
   void lsf2a( 
       float *a_coef,  /* (o) lpc coefficients */
       float *freq     /* (i) lsf coefficients */
   ){
       int i, j;
       float hlp;
       float p[LPC_HALFORDER], q[LPC_HALFORDER];
       float a[LPC_HALFORDER + 1], a1[LPC_HALFORDER], a2[LPC_HALFORDER];
       float b[LPC_HALFORDER + 1], b1[LPC_HALFORDER], b2[LPC_HALFORDER];
   
       for (i=0; i<LPC_FILTERORDER; i++) {
           freq[i] = freq[i] * PI2;
       }
   
       /* Check input for ill-conditioned cases.  This part is not 
       found in the TIA standard.  It involves the following 2 IF 
       blocks. If "freq" is judged ill-conditioned, then we first 
       modify freq[0] and freq[LPC_HALFORDER-1] (normally 
       LPC_HALFORDER = 10 for LPC applications), then we adjust 
       the other "freq" values slightly */
   
       
       if ((freq[0] <= 0.0) || (freq[LPC_FILTERORDER - 1] >= 0.5)){
   
           
           if (freq[0] <= 0.0) {
               freq[0] = (float)0.022;
           }
   
           
           if (freq[LPC_FILTERORDER - 1] >= 0.5) {
               freq[LPC_FILTERORDER - 1] = (float)0.499;
           }
   
           hlp = (freq[LPC_FILTERORDER - 1] - freq[0]) / 
               (float) (LPC_FILTERORDER - 1);
   
           for (i=1; i<LPC_FILTERORDER; i++) {
               freq[i] = freq[i - 1] + hlp;
           }
       }
       
       memset(a1, 0, LPC_HALFORDER*sizeof(float));
       memset(a2, 0, LPC_HALFORDER*sizeof(float));
       memset(b1, 0, LPC_HALFORDER*sizeof(float));
       memset(b2, 0, LPC_HALFORDER*sizeof(float));
       memset(a, 0, (LPC_HALFORDER+1)*sizeof(float));
       memset(b, 0, (LPC_HALFORDER+1)*sizeof(float));
           
       /* p[i] and q[i] compute cos(2*pi*omega_{2j}) and 
       cos(2*pi*omega_{2j-1} in eqs. 4.2.2.2-1 and 4.2.2.2-2.  
       Note that for this code p[i] specifies the coefficients 
       used in .Q_A(z) while q[i] specifies the coefficients used 
       in .P_A(z) */
   
       for (i=0; i<LPC_HALFORDER; i++) {
           p[i] = (float)cos(TWO_PI * freq[2 * i]);
           q[i] = (float)cos(TWO_PI * freq[2 * i + 1]);
       }
       
       a[0] = 0.25;
       b[0] = 0.25;
       
       for (i= 0; i<LPC_HALFORDER; i++) {
           a[i + 1] = a[i] - 2 * p[i] * a1[i] + a2[i];
           b[i + 1] = b[i] - 2 * q[i] * b1[i] + b2[i];
           a2[i] = a1[i];
           a1[i] = a[i];
           b2[i] = b1[i];
           b1[i] = b[i];
       }
       
       for (j=0; j<LPC_FILTERORDER; j++) {
           
           if (j == 0) {
               a[0] = 0.25;
               b[0] = -0.25;
           } else {
               a[0] = b[0] = 0.0;
           }
           
           for (i=0; i<LPC_HALFORDER; i++) {
               a[i + 1] = a[i] - 2 * p[i] * a1[i] + a2[i];
               b[i + 1] = b[i] - 2 * q[i] * b1[i] + b2[i];
               a2[i] = a1[i];
               a1[i] = a[i];
               b2[i] = b1[i];
               b1[i] = b[i];
           }
   
           a_coef[j + 1] = 2 * (a[LPC_HALFORDER] + b[LPC_HALFORDER]);
       }
   
       a_coef[0] = 1.0;
   }
#endif
