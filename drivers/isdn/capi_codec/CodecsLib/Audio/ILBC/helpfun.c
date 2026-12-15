   
   /******************************************************************
   
       iLBC Speech Coder ANSI-C Source Code
   
       helpfun.c 
   
       Copyright (C) The Internet Society (2004). 
       All Rights Reserved.
   
   ******************************************************************/
   
   #include "iLBC_define.h"
#if V_FLOAT_D
   #include <math.h>
#endif
   // #include <memory.h>

   #include "basop.h"
   #include "constants.h"
#include "intops.h"
#include "helpfun.h"

#if !V_FLOAT
static
#endif
const int size_lsfCbTbl[LSF_NSPLIT] = {64,128,128};
  

   /*----------------------------------------------------------------*
    *  calculation of auto correlation 
    *---------------------------------------------------------------*/
/* r[] normiert auf Q31 */
int i_autocorr( 
	int *r,       /* (o) autocorrelation vector Q31 */
	const int *x /* (i) data vector Q15 */
){
	int     lag, n;
	int     sum; // q30
	int     exp=0;

	/* lag=0 */
#ifdef BASOP_MIPS_OPTIMIZE
    int hi;
    unsigned int lo;
	sum = 0;
    asm __volatile__ ("mthi $0");
    asm __volatile__ ("mtlo $0");
    for(n = 0; n < BLOCKL_MAX; ++n)
        asm __volatile__ ("madd %0, %0" :: "r" (x[n]));
    asm __volatile__ ("MFLO %0" : "=r" (lo));
    asm __volatile__ ("MFHI %0" : "=r" (hi));
    if(hi == 0) {
        if(lo == 0)
            sum = exp = 0;
        else if(lo & 0x80000000) {
            sum = lo >> 1;
            exp = 1;
        }
        else {
            exp = norm_l_p(lo);
            sum = lo << exp;   /* exp kann auch 0 und -1 sein */
            exp = -exp;
        }
    }
    else {
        exp = norm_l_p(hi);
        sum = hi << exp;
        exp = 32 - exp;
        sum |= lo >> exp;
    }
#else
	sum = 0;
	n=0;
	do {
    	int newsum; // q30
		int mult = (x[n]*x[n])>>exp;
		if(mult & 0x80000000) {
			mult = (unsigned)mult >> 1;
			exp++;
			sum>>=1;
		}
		newsum = sum + mult;
		if( newsum & 0x80000000)
		 {
			newsum = (unsigned)newsum>>1;/* correct current summation */
			exp++;  
		}
		sum = newsum;
	}while	((++n) < BLOCKL_MAX);
	/* norm r[0] to Q31, r[i] < r[0] for i>0 */
    {
        int e = norm_l_p(sum);
        sum <<= e;
        exp -= e;
    }
#endif
	r[0] = sum;
	
#ifdef BASOP_MIPS_OPTIMIZE
    for(lag = 1; lag <= LPC_FILTERORDER; ++lag) {
        asm __volatile__ ("mthi $0");
        asm __volatile__ ("mtlo $0");
        for(n = 0; n < BLOCKL_MAX - lag; ++n)
            asm __volatile__ ("madd %0, %1" :: "r" (x[n]), "r" (x[n+lag]));
        asm __volatile__ ("MFLO %0" : "=r" (lo));
        asm __volatile__ ("MFHI %0" : "=r" (hi));
        if(likely(exp < 0))
            r[lag] = lo << -exp;
        else if(exp == 0)
            r[lag] = lo;
        else
			r[lag] = (hi << (32 - exp)) | (lo >> exp);
    }
#else
	/* ...order */
	if( exp<0 ) {
		exp = -exp;
		lag=1;
		do {
			sum = (x[0]*x[lag])<<exp;
			n=1;
			do {
				sum += (x[n]*x[n+lag])<<exp;
			}while((++n) < BLOCKL_MAX - lag);
			r[lag] = sum;
        }while ((++lag) <= LPC_FILTERORDER);
	}
	else {
		lag=1;
		do {
			sum = (x[0]*x[lag])>>exp;
			n=1;
			do {
				sum += (x[n]*x[n+lag])>>exp;
			}while((++n)< BLOCKL_MAX - lag);
			r[lag] = sum;
		}while((++lag) <= LPC_FILTERORDER);
	}
#endif

	return exp;
}

#if V_FLOAT_E
   void autocorr( 
       float *r,       /* (o) autocorrelation vector */
       const float *x, /* (i) data vector */
       int N,          /* (i) length of data vector */
       int order       /* largest lag for calculated 
                          autocorrelations */
   ){
       int     lag, n;
       float   sum;
       
       for (lag = 0; lag <= order; lag++) {
           sum = 0;
           for (n = 0; n < N - lag; n++) {
               sum += x[n] * x[n+lag];
           }
           r[lag] = sum;
       }
   }   
#endif

   /*----------------------------------------------------------------*
    *  window multiplication  
    *---------------------------------------------------------------*/
   
#if V_FLOAT_E
   void window( 
       float *z,       /* (o) the windowed data */
       const float *x, /* (i) the original data vector */
       const float *y, /* (i) the window */
       int N           /* (i) length of all vectors */
   ){
       int     i;
       
       for (i = 0; i < N; i++) {
           z[i] = x[i] * y[i];
       }
   }
#endif   
   /*----------------------------------------------------------------*
    *  levinson-durbin solution for lpc coefficients
    *---------------------------------------------------------------*/

void i_levdurb( 
	int *a,       /* (o) lpc coefficient vector starting with 1.0 */
	int *k,       /* (o) reflection coefficients */
	int *r       /* (i) autocorrelation vector */
){
	int sum, alpha;
	int m, m_h, i;

	/* r in q31 */
	/* a, k in q15 */
	a[0] = 32767;//1.0;     

	/* if r[0] <= 0, set LPC coeff. to zero */
	if((r[0]>>15)==0)
		goto error;

	a[1] = k[0] = -r[1]/(r[0]>>15);
	alpha = (r[0]>>1) + mul_q31_q15(r[1],k[0]);
	if( (alpha>>15)==0) 
		goto error;
	m=1;
	do {
		sum = r[m + 1]>>5;
		i=0;
		do {
			sum += (int)(((__int64)r[m - i] * a[i+1]) >> 20);
		}while((++i) < m);

		k[m] = -(sum<<4) / (alpha>>15);
		alpha += mul_q31_q15(sum<<1,k[m]);
		if( (alpha>>15)==0) 
			goto error;
		m_h = (m + 1) >> 1;
		i=1;
		do {
			sum = (a[i]<<15)-a[i]+ k[m] * a[m - i + 1];
			a[m - i+1] += (k[m] * a[i])>>15;
			a[i] = sum>>15;
		}while((++i) < m_h+1);

		a[m+1] = k[m];
	} while((++m) < LPC_FILTERORDER);

	return;
error:
    memset(k, 0, LPC_FILTERORDER * sizeof k[0]);
    memset(a+1, 0, LPC_FILTERORDER * sizeof a[0]);
}
#if V_FLOAT_E
   void levdurb( 
       float *a,       /* (o) lpc coefficient vector starting 
                              with 1.0 */
       float *k,       /* (o) reflection coefficients */
       float *r,       /* (i) autocorrelation vector */
       int order       /* (i) order of lpc filter */
   ){
       float  sum, alpha;
       int     m, m_h, i;
   
       a[0] = 1.0;
       
       if (r[0] < EPS) { /* if r[0] <= 0, set LPC coeff. to zero */
           for (i = 0; i < order; i++) {
               k[i] = 0;
               a[i+1] = 0;
           }   
       } else {
           a[1] = k[0] = -r[1]/r[0];
           alpha = r[0] + r[1] * k[0];
           for (m = 1; m < order; m++){
               sum = r[m + 1];
               for (i = 0; i < m; i++){
                   sum += a[i+1] * r[m - i];
               }
               k[m] = -sum / alpha;
               alpha += k[m] * sum;
               m_h = (m + 1) >> 1;
               for (i = 0; i < m_h; i++){
                   sum = a[i+1] + k[m] * a[m - i];
                   a[m - i] += k[m] * a[i+1];
                   a[i+1] = sum;
               }
               a[m+1] = k[m];
           }
       }
   }
#endif

   /*----------------------------------------------------------------*
    *  interpolation between vectors 
    *---------------------------------------------------------------*/
   
#if V_FLOAT
   void interpolate( 
       float *out,      /* (o) the interpolated vector */
       float *in1,     /* (i) the first vector for the 
                              interpolation */
       float *in2,     /* (i) the second vector for the 
                              interpolation */
       float coef,      /* (i) interpolation weights */
       int length      /* (i) length of all vectors */
   ){
       int i;
       float invcoef;
   
       invcoef = (float)1.0 - coef;
       for (i = 0; i < length; i++) {
           out[i] = coef * in1[i] + invcoef * in2[i];
       }
   }
#endif

   /*----------------------------------------------------------------*
    *  lpc bandwidth expansion                   
    *---------------------------------------------------------------*/
   
   void i_bwexpand( 
       int *out,      /* (o) the bandwidth expanded lpc coefficients */
       int *in      /* (i) the lpc coefficients before bandwidth expansion */
   ){
       int i;
       int chirp;
	   int coef=i_LPC_CHIRP_WEIGHTDENUM;
       
       chirp = coef;// q15
       
       out[0] = in[0];
	   i=1;
	   do {
           out[i] = (chirp * in[i])>>15;
           chirp = (chirp*coef)>>15;
       }while((++i) <= LPC_FILTERORDER);
   }

#if V_FLOAT
   void bwexpand( 
       float *out,      /* (o) the bandwidth expanded lpc 
                              coefficients */
       float *in,      /* (i) the lpc coefficients before bandwidth 
                              expansion */
       float coef,     /* (i) the bandwidth expansion factor */
       int length      /* (i) the length of lpc coefficient vectors */
   ){
       int i;
       float  chirp;
       
       chirp = coef;
       
       out[0] = in[0];
       for (i = 1; i < length; i++) {
           out[i] = chirp * in[i];
           chirp *= coef;
       }
   }
#endif

   /*----------------------------------------------------------------*
    *  vector quantization 
    *---------------------------------------------------------------*/
   extern inline int i_vq( 
       int *Xq,        /* (o) the quantized vector */
       const int *CB,  /* (i) the vector quantization codebook */
       int *X,         /* (i) the vector to quantize */
       int n_cb,       /* (i) the number of vectors in the codebook */
       int dim         /* (i) the dimension of all vectors */
   ){
       int     j;
       int     pos, minindex;
       int     mindist;
       const int *pCB = CB;

       pos = 0;
       mindist = 0x7fffffff;
       minindex = 0;
       j = 0;
       do {
           int i = 0, dist = 0;
           do {
               int tmp = (X[i]) - *pCB++;
               dist += tmp*tmp;
           }while(++i < dim);

           if (dist < mindist) {
               mindist = dist;
               minindex = j;
           }

		   pos += dim;
       }while(++j < n_cb);
       memcpy(Xq, CB + minindex*dim, dim * sizeof(CB[0]));
       return minindex;
   }
#if V_FLOAT_E   
   void vq( 
       float *Xq,      /* (o) the quantized vector */
       int *index,     /* (o) the quantization index */
       const float *CB,/* (i) the vector quantization codebook */
       float *X,       /* (i) the vector to quantize */
       int n_cb,       /* (i) the number of vectors in the codebook */
       int dim         /* (i) the dimension of all vectors */
   ){
       int     i, j;
       int     pos, minindex;
       float   dist, tmp, mindist;
   
       pos = 0;
       mindist = FLOAT_MAX;
       minindex = 0;
       for (j = 0; j < n_cb; j++) {
           dist = X[0] - CB[pos];
           dist *= dist;
           for (i = 1; i < dim; i++) {
               tmp = X[i] - CB[pos + i];
               dist += tmp*tmp;
           }
           
           if (dist < mindist) {
               mindist = dist;
               minindex = j;
           }
           pos += dim;
       }
       for (i = 0; i < dim; i++) {
           Xq[i] = CB[minindex*dim + i];
       }
       *index = minindex;
   }
#endif

#if V_INT_E
   /*----------------------------------------------------------------*
    *  split vector quantization 
    *---------------------------------------------------------------*/
   
   void i_SplitVQ( 
       int *qX,      /* (o) the quantized vector */
       int *index,     /* (o) a vector of indexes for all vector
                              codebooks in the split */
       int  *X       /* (i) the vector to quantize */
   ){
       const int *p_i_lsfCbTbl = i_lsfCbTbl;
       int i;
       
       for(i=0; i < LSF_NSPLIT; ++i) {
           *index++ = i_vq(qX, p_i_lsfCbTbl, X, size_lsfCbTbl[i], dim_lsfCbTbl[i]);
           qX += dim_lsfCbTbl[i];
           X += dim_lsfCbTbl[i];
           p_i_lsfCbTbl += dim_size_lsfCbTbl[i];
       }
   }
#endif

#if V_FLOAT_E   
   void SplitVQ( 
       float *qX,      /* (o) the quantized vector */
       int *index,     /* (o) a vector of indexes for all vector
                              codebooks in the split */
       float *X,       /* (i) the vector to quantize */
       const float *CB,/* (i) the quantizer codebook */
       int nsplit,     /* the number of vector splits */
       const int *dim, /* the dimension of X and qX */
       const int *cbsize /* the number of vectors in the codebook */
   ){
       int    cb_pos, X_pos, i;
       
       cb_pos = 0;
       X_pos= 0;
       for (i = 0; i < nsplit; i++) {
           vq(qX + X_pos, index + i, CB + cb_pos, X + X_pos, 
               cbsize[i], dim[i]);
           X_pos += dim[i];
           cb_pos += dim[i] * cbsize[i];
       }
   }
#endif

   /*----------------------------------------------------------------*
    *  scalar quantization 
    *---------------------------------------------------------------*/
#if V_FLOAT_E   
   void sort_sq( 
       float *xq,      /* (o) the quantized value */
       int *index,     /* (o) the quantization index */
       float x,    /* (i) the value to quantize */
       const float *cb,/* (i) the quantization codebook */
       int cb_size      /* (i) the size of the quantization codebook */
   ){
       int i;
       
       if (x <= cb[0]) {
           *index = 0;
           *xq = cb[0];
       } else {
           i = 0;
           while ((x > cb[i]) && i < cb_size - 1) {
               i++;
           }
           
           if (x > ((cb[i] + cb[i - 1])/2)) {
               *index = i;
               *xq = cb[i];
           } else {
               *index = i - 1;
               *xq = cb[i - 1];
           }
       }
   }
#endif

   /*----------------------------------------------------------------*
    *  check for stability of lsf coefficients
    *---------------------------------------------------------------*/
   
   int i_LSF_check(    /* (o) 1 for stable lsf vectors and 0 for
                              nonstable ones */
       int *lsf,     /* (i) a table of lsf vectors */
       int NoAn    /* (i) the number of lsf vectors in the 
                              table */
   ){
       int n, change=0;
       static const int eps   = /*251*/ (int)((float)0.039  * (float)(LSF_ROOT_GRID*2*LSFCB_FACTOR) / TWO_PI +.5); /* 50 Hz */
       static const int eps2  = /*126*/ (int)((float)0.0195 * (float)(LSF_ROOT_GRID*2*LSFCB_FACTOR) / TWO_PI +.5);
       static const int maxlsf= /*20214*/ (int)((float)3.14   * (float)(LSF_ROOT_GRID*2*LSFCB_FACTOR) / TWO_PI +.5); /* 4000 Hz */
       static const int minlsf= /*64*/ (int)((float)0.01   * (float)(LSF_ROOT_GRID*2*LSFCB_FACTOR) / TWO_PI +.5); /* 0 Hz */

       /* LSF separation check*/

       for (n=0; n<2; n++) { /* Run through a couple of times */
           int pos = 0, m;
           for (m=0; m<NoAn; m++, pos++) { /* Number of analyses per frame */
               int k;
               for (k=0; k<(LPC_FILTERORDER-1); k++, pos++) {

                   if ((lsf[pos+1]-lsf[pos])<eps) {

                       if (lsf[pos+1]<lsf[pos]) {
#if 0   /* Original Code */
                           int tmp=lsf[pos+1];
                           lsf[pos+1]= lsf[pos]+eps2;
                           lsf[pos]= lsf[pos+1]-eps2;
#endif
#if 0   /* Wahrscheinlich beabsichtigter Code */
                           int tmp=lsf[pos+1];
                           lsf[pos+1]= lsf[pos]+eps2;
                           lsf[pos]= tmp-eps2;
#endif
#if 1   /* Optimierter Code auf Basis Original Code */
                           lsf[pos+1]= lsf[pos]+eps2;
#endif
                       } else {
                           lsf[pos]-=eps2;
                           lsf[pos+1]+=eps2;
                       }
                       change=1;
                   }

                   if (lsf[pos]<minlsf) { 
                       lsf[pos]=minlsf;
                       change=1;
                   }
                   else if (lsf[pos]>maxlsf) { 
                       lsf[pos]=maxlsf;
                       change=1;
                   }               
               }
           }
       }

       return change;
   }

#if V_FLOAT   
   int LSF_check(    /* (o) 1 for stable lsf vectors and 0 for
                              nonstable ones */
       float *lsf,     /* (i) a table of lsf vectors */
       int dim,    /* (i) the dimension of each lsf vector */
       int NoAn    /* (i) the number of lsf vectors in the 
                              table */
   ){
       int k,n,m, Nit=2, change=0,pos;
       float tmp;
       static float eps=(float)0.039; /* 50 Hz */
       static float eps2=(float)0.0195;
       static float maxlsf=(float)3.14; /* 4000 Hz */
       static float minlsf=(float)0.01; /* 0 Hz */
       
       /* LSF separation check*/
   
       for (n=0; n<Nit; n++) { /* Run through a couple of times */
           for (m=0; m<NoAn; m++) { /* Number of analyses per frame */
               for (k=0; k<(dim-1); k++) {
                   pos=m*dim+k;
                   
                   if ((lsf[pos+1]-lsf[pos])<eps) {
                       
                       if (lsf[pos+1]<lsf[pos]) {
                           tmp=lsf[pos+1];
                           lsf[pos+1]= lsf[pos]+eps2;
                           lsf[pos]= lsf[pos+1]-eps2;
                       } else {
                           lsf[pos]-=eps2;
                           lsf[pos+1]+=eps2;
                       }
                       change=1;
                   }
                   
                   if (lsf[pos]<minlsf) { 
                       lsf[pos]=minlsf;
                       change=1;
                   }
                   
                   if (lsf[pos]>maxlsf) { 
                       lsf[pos]=maxlsf;
                       change=1;
                   }               
               }
           }
       }
       
       return change;  
   }
#endif
