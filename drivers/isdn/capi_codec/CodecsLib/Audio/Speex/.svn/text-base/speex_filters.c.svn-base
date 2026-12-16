/* Copyright (C) 2002 Jean-Marc Valin 
   File: filters.c
   Various analysis/synthesis filters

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

#include "speex_filters.h"
#include "speex_stack_alloc.h"
#include "speex_misc.h"
#include "speex_math_approx.h"
#include "speex_ltp.h"
#ifdef __KERNEL__
#include <linux/string.h>
#else
#include <math.h>
#include <stdio.h>
#include <memory.h>
#include <string.h>
#include <stdlib.h>
#endif //__KERNEL__

#ifdef _USE_SSE
#include "filters_sse.h"
#elif defined (ARM4_ASM) || defined(ARM5E_ASM)
#include "filters_arm4.h"
#elif defined (BFIN_ASM)
#include "filters_bfin.h"
#endif

#ifdef MIPSEL
	static const int rShift15 = 0x00008000;
	static const int rShift13 = 0x00002000;
#endif

#define LPCSIZE_NB		10
#define SUBFRAMESIZE_NB 40

void bw_lpc(spx_word16_t gamma, const spx_coef_t *lpc_in, spx_coef_t *lpc_out, int order)
{
   int i;
   spx_word16_t tmp=gamma;
   for (i=0;i<order;i++)
   {
      lpc_out[i] = (spx_coef_t)MULT16_16_P15(tmp,lpc_in[i]);
      tmp = (spx_word16_t)MULT16_16_P15(tmp, gamma);
   }
}


#ifdef FIXED_POINT

/* FIXME: These functions are ugly and probably introduce too much error */
void signal_mul(const spx_sig_t *x, spx_sig_t *y, spx_word32_t scale, int len)
{
   int i;
   for (i=0;i<len;i++)
   {
      y[i] = SHL32(MULT16_32_Q14(EXTRACT16(SHR32(x[i],7)),scale),7);
   }
}

void signal_div(const spx_sig_t *x, spx_sig_t *y, spx_word32_t scale, int len)
{
   int i;
   if (scale > SHL32(EXTEND32(SIG_SCALING), 8))
   {
      spx_word16_t scale_1;
      scale = PSHR32(scale, SIG_SHIFT);
      scale_1 = EXTRACT16(DIV32_16(SHL32(EXTEND32(SIG_SCALING),7),scale));
      for (i=0;i<len;i++)
      {
         y[i] = SHR32(MULT16_16(scale_1, EXTRACT16(SHR32(x[i],SIG_SHIFT))),7);
      }
   } else {
      spx_word16_t scale_1;
      scale = PSHR32(scale, SIG_SHIFT-5);
      scale_1 = DIV32_16(SHL32(EXTEND32(SIG_SCALING),3),scale);
      for (i=0;i<len;i++)
      {
         y[i] = MULT16_16(scale_1, EXTRACT16(SHR32(x[i],SIG_SHIFT-2)));
      }
   }
}

#else

void signal_mul(const spx_sig_t *x, spx_sig_t *y, spx_word32_t scale, int len)
{
   int i;
   for (i=0;i<len;i++)
      y[i] = scale*x[i];
}

void signal_div(const spx_sig_t *x, spx_sig_t *y, spx_word32_t scale, int len)
{
   int i;
   float scale_1 = 1/scale;
   for (i=0;i<len;i++)
      y[i] = scale_1*x[i];
}
#endif



#ifdef FIXED_POINT



spx_word16_t compute_rms(const spx_sig_t *x, int len)
{
   int i;
   spx_word32_t sum=0;
   spx_sig_t max_val=1;
   int sig_shift;

   for (i=0;i<len;i++)
   {
      spx_sig_t tmp = x[i];
      if (tmp<0)
         tmp = -tmp;
      if (tmp > max_val)
         max_val = tmp;
   }

   sig_shift=0;
   while (max_val>16383)
   {
      sig_shift++;
      max_val >>= 1;
   }

   for (i=0;i<len;i+=4)
   {
      spx_word32_t sum2=0;
      spx_word16_t tmp;
      tmp = EXTRACT16(SHR32(x[i],sig_shift));
      sum2 = MAC16_16(sum2,tmp,tmp);
      tmp = EXTRACT16(SHR32(x[i+1],sig_shift));
      sum2 = MAC16_16(sum2,tmp,tmp);
      tmp = EXTRACT16(SHR32(x[i+2],sig_shift));
      sum2 = MAC16_16(sum2,tmp,tmp);
      tmp = EXTRACT16(SHR32(x[i+3],sig_shift));
      sum2 = MAC16_16(sum2,tmp,tmp);
      sum = ADD32(sum,SHR32(sum2,6));
   }
   
   return EXTRACT16(SHR32(SHL32(EXTEND32(spx_sqrt(1+DIV32(sum,len))),(sig_shift+3)),SIG_SHIFT));
}


#ifndef OVERRIDE_NORMALIZE16
int normalize16(const spx_sig_t *x, spx_word16_t *y, spx_sig_t max_scale, int len)
{
   int i;
   spx_sig_t max_val=1;
   int sig_shift;
   
   for (i=0;i<len;i++)
   {
      spx_sig_t tmp = x[i];
      if (tmp<0)
         tmp = NEG32(tmp);
      if (tmp >= max_val)
         max_val = tmp;
   }

   sig_shift=0;
   while (max_val>max_scale)
   {
      sig_shift++;
      max_val >>= 1;
   }

   for (i=0;i<len;i++)
      y[i] = EXTRACT16(SHR32(x[i], sig_shift));
   
   return sig_shift;
}
#endif

#else

spx_word16_t compute_rms(const spx_sig_t *x, int len)
{
   int i;
   float sum=0;
   for (i=0;i<len;i++)
   {
      sum += x[i]*x[i];
   }
   return sqrt(.1+sum/len);
}
#endif






void filter_mem2(const spx_sig_t *x, const spx_coef_t *num, const spx_coef_t *den, spx_sig_t *y, int N, int ord, spx_mem_t *mem){
#if REPLACED_BY_OPTIMIZATION 
//#if 1
   int i,j;
   spx_sig_t xi,yi,nyi;

   for (i=0;i<N;i++)
   {
      xi=SATURATE(x[i],805306368);
      yi = SATURATE(ADD32(xi, SHL32(mem[0],2)),805306368);
      nyi = NEG32(yi);
      for (j=0;j<ord-1;j++)      {
         mem[j] = MAC16_32_Q15(MAC16_32_Q15(mem[j+1], num[j],xi), den[j],nyi);
		// mem[j] = mem[j+1] + ( num[j] * xi + den[j] * nyi ) >> 15
      }
      mem[ord-1] = SUB32(MULT16_32_Q15(num[ord-1],xi), MULT16_32_Q15(den[ord-1],yi));
      y[i] = yi;
   }

#else
#	ifdef MIPSEL
	int i,j, el;
	//spx_sig_t xSat[SUBFRAMESIZE_NB];
	spx_sig_t xSat[N];
	spx_mem_t sum;
	unsigned hi, lo;
	const spx_coef_t *pNum = &num[0];
	const spx_coef_t *pDen = &den[0];
	spx_sig_t  *pxSat;
	spx_sig_t  *py;
	register const int num0 = (int)num[0], num1 = (int)num[1], num2 = (int)num[2], num3 = (int)num[3], num4 = (int)num[4];
	spx_sig_t * const pxSat_sfsnb_min1	= &xSat[SUBFRAMESIZE_NB - 1];
	spx_sig_t * const py_sfsnb_min1		=    &y[SUBFRAMESIZE_NB - 1];
	int rNum, rDen, rxSat, ry;

	//if( ord == LPCSIZE_NB && N == SUBFRAMESIZE_NB ){	// PV: optimized case for narrow band only
	if( ord == LPCSIZE_NB  ){	// PV: optimized case for narrow band only
		pxSat	= &xSat[-1];
		py		= &y[-1];
		for( i = 0; i < LPCSIZE_NB; i++ ){	
			pNum	= &num[0];
			pDen	= &den[0];
			asm __volatile__ ( "mult %0, %1" :: "r" (mem[i]),   "r" (rShift15) );
			for( el = 0; el < i; el++ ){
				asm __volatile__ ( "lw %0, %1(%2)": "=r" (rxSat): "i" ( 0 * sizeof(*pxSat)), "r" (pxSat) );	pxSat--; 
				asm __volatile__ ( "lh %0, %1(%2)": "=r" (rNum) : "i" ( 0 * sizeof(*pNum)),  "r" (pNum) );	pNum++;	
				asm __volatile__ ( "madd %0, %1" :: "r" (rxSat), "r" (rNum) );
				asm __volatile__ ( "lh %0, %1(%2)": "=r" (rDen)	: "i" ( 0 * sizeof(*pDen) ), "r" (pDen) );  pDen++;	 
				asm __volatile__ ( "lw %0, %1(%2)": "=r" (ry)   : "i" ( 0 * sizeof(*py)),    "r" (py) );    py--;
				asm __volatile__ ( "msub %0, %1" :: "r" (ry), "r" (rDen) );
			}
			asm __volatile__ ( "madd %0, %1" :: "r" (x[i]), "r" (rShift13) );
			asm __volatile__ ( "mfhi %0" : "=r" (hi) );
			asm __volatile__ ( "mflo %0" : "=r" (lo) );
			sum = (spx_mem_t)( hi << 19 | lo >> 13 );
			pxSat	= &xSat[i];
			py		= &y[i];
			*pxSat	= SATURATE(	x[i], 805306368 );
			*py		= SATURATE( sum,  805306368 );
		}

		pxSat	= &xSat[LPCSIZE_NB - 1];
		py		= &y[LPCSIZE_NB - 1];
		pNum	= &num[0];
		pDen	= &den[0];

		for( i = LPCSIZE_NB; i < N; i++ ){
			sum = 0;
			asm __volatile__ ( "mult %0, %1" :: "r" (x[i]), "r" (rShift13) );
			
			asm __volatile__ ( "lh %0, %1(%2)": "=r" (rDen)	: "i" ( 0 * sizeof(*pDen) ), "r" (pDen) );
			asm __volatile__ ( "lw %0, %1(%2)": "=r" (rxSat): "i" (-0 * sizeof(*pxSat)), "r" (pxSat) );
			asm __volatile__ ( "lw %0, %1(%2)": "=r" (ry)   : "i" (-0 * sizeof(*py)),    "r" (py) );
			asm __volatile__ ( "madd %0, %1" :: "r"  (rxSat), "r" (num0) );
			asm __volatile__ ( "msub %0, %1" :: "r"  (ry),    "r" (rDen) );

			asm __volatile__ ( "lh %0, %1(%2)": "=r" (rDen)	: "i" ( 1 * sizeof(*pDen)), "r" (pDen) );
			asm __volatile__ ( "lw %0, %1(%2)": "=r" (rxSat): "i" (-1 * sizeof(*pxSat)),"r" (pxSat) );
			asm __volatile__ ( "lw %0, %1(%2)": "=r" (ry)   : "i" (-1 * sizeof(*py)),   "r" (py) );
			asm __volatile__ ( "madd %0, %1" :: "r"  (rxSat), "r" (num1) );
			asm __volatile__ ( "msub %0, %1" :: "r"  (ry),    "r" (rDen) );
			
			asm __volatile__ ( "lh %0, %1(%2)": "=r" (rDen)	: "i" ( 2 * sizeof(*pDen)), "r" (pDen) );
			asm __volatile__ ( "lw %0, %1(%2)": "=r" (rxSat): "i" (-2 * sizeof(*pxSat)),"r" (pxSat) );
			asm __volatile__ ( "lw %0, %1(%2)": "=r" (ry)   : "i" (-2 * sizeof(*py)),   "r" (py) );
			asm __volatile__ ( "madd %0, %1" :: "r"  (rxSat), "r" (num2) );
			asm __volatile__ ( "msub %0, %1" :: "r"  (ry),    "r" (rDen) );
			
			asm __volatile__ ( "lh %0, %1(%2)": "=r" (rDen)	: "i" ( 3 * sizeof(*pDen)), "r" (pDen) );
			asm __volatile__ ( "lw %0, %1(%2)": "=r" (rxSat): "i" (-3 * sizeof(*pxSat)),"r" (pxSat) );
			asm __volatile__ ( "lw %0, %1(%2)": "=r" (ry)   : "i" (-3 * sizeof(*py)),   "r" (py) );
			asm __volatile__ ( "madd %0, %1" :: "r"  (rxSat), "r" (num3) );
			asm __volatile__ ( "msub %0, %1" :: "r"  (ry),    "r" (rDen) );
			
			asm __volatile__ ( "lh %0, %1(%2)": "=r" (rDen)	: "i" ( 4 * sizeof(*pDen)), "r" (pDen) );
			asm __volatile__ ( "lw %0, %1(%2)": "=r" (rxSat): "i" (-4 * sizeof(*pxSat)),"r" (pxSat) );
			asm __volatile__ ( "lw %0, %1(%2)": "=r" (ry)   : "i" (-4 * sizeof(*py)),   "r" (py) );
			asm __volatile__ ( "madd %0, %1" :: "r"  (rxSat), "r" (num4) );
			asm __volatile__ ( "msub %0, %1" :: "r"  (ry),	  "r" (rDen) );
			
			asm __volatile__ ( "lh %0, %1(%2)": "=r" (rNum)	: "i" ( 5 * sizeof(*pNum)), "r" (pNum) );
			asm __volatile__ ( "lh %0, %1(%2)": "=r" (rDen)	: "i" ( 5 * sizeof(*pDen)), "r" (pDen) );
			asm __volatile__ ( "lw %0, %1(%2)": "=r" (rxSat): "i" (-5 * sizeof(*pxSat)),"r" (pxSat) );
			asm __volatile__ ( "lw %0, %1(%2)": "=r" (ry)   : "i" (-5 * sizeof(*py)),   "r" (py) );
			asm __volatile__ ( "madd %0, %1" :: "r"  (rxSat), "r" (rNum) );
			asm __volatile__ ( "msub %0, %1" :: "r"  (ry),    "r" (rDen) );
			
			asm __volatile__ ( "lh %0, %1(%2)": "=r" (rNum)	: "i" ( 6 * sizeof(*pNum)), "r" (pNum) );
			asm __volatile__ ( "lh %0, %1(%2)": "=r" (rDen)	: "i" ( 6 * sizeof(*pDen)), "r" (pDen) );
			asm __volatile__ ( "lw %0, %1(%2)": "=r" (rxSat): "i" (-6 * sizeof(*pxSat)),"r" (pxSat) );
			asm __volatile__ ( "lw %0, %1(%2)": "=r" (ry)   : "i" (-6 * sizeof(*py)),   "r" (py) );
			asm __volatile__ ( "madd %0, %1" :: "r"  (rxSat), "r" (rNum) );
			asm __volatile__ ( "msub %0, %1" :: "r"  (ry),    "r" (rDen) );
			
			asm __volatile__ ( "lh %0, %1(%2)": "=r" (rNum)	: "i" ( 7 * sizeof(*pNum)), "r" (pNum) );
			asm __volatile__ ( "lh %0, %1(%2)": "=r" (rDen)	: "i" ( 7 * sizeof(*pDen)), "r" (pDen) );
			asm __volatile__ ( "lw %0, %1(%2)": "=r" (rxSat): "i" (-7 * sizeof(*pxSat)),"r" (pxSat) );
			asm __volatile__ ( "lw %0, %1(%2)": "=r" (ry)   : "i" (-7 * sizeof(*py)),   "r" (py) );
			asm __volatile__ ( "madd %0, %1" :: "r"  (rxSat), "r" (rNum) );
			asm __volatile__ ( "msub %0, %1" :: "r"  (ry),    "r" (rDen) );
			
			asm __volatile__ ( "lh %0, %1(%2)": "=r" (rNum)	: "i" ( 8 * sizeof(*pNum)), "r" (pNum) );
			asm __volatile__ ( "lh %0, %1(%2)": "=r" (rDen)	: "i" ( 8 * sizeof(*pDen)), "r" (pDen) );
			asm __volatile__ ( "lw %0, %1(%2)": "=r" (rxSat): "i" (-8 * sizeof(*pxSat)),"r" (pxSat) );
			asm __volatile__ ( "lw %0, %1(%2)": "=r" (ry)   : "i" (-8 * sizeof(*py)),   "r" (py) );
			asm __volatile__ ( "madd %0, %1" :: "r"  (rxSat), "r" (rNum) );
			asm __volatile__ ( "msub %0, %1" :: "r"  (ry),    "r" (rDen) );
			
			// 9 = LPCSIZE_NB - 1	
			asm __volatile__ ( "lh %0, %1(%2)": "=r" (rNum)	: "i" ( 9 * sizeof(*pNum)), "r" (pNum) );
			asm __volatile__ ( "lh %0, %1(%2)": "=r" (rDen)	: "i" ( 9 * sizeof(*pDen)), "r" (pDen) );
			asm __volatile__ ( "lw %0, %1(%2)": "=r" (rxSat): "i" (-9 * sizeof(*pxSat)),"r" (pxSat) );
			asm __volatile__ ( "lw %0, %1(%2)": "=r" (ry)   : "i" (-9 * sizeof(*py)),   "r" (py) );
			asm __volatile__ ( "madd %0, %1" :: "r"  (rxSat), "r" (rNum) );
			asm __volatile__ ( "msub %0, %1" :: "r"  (ry),    "r" (rDen) );

			asm __volatile__ ( "mfhi %0" : "=r" (hi) );
			asm __volatile__ ( "mflo %0" : "=r" (lo) );
			sum = (spx_mem_t)( hi << 19 | lo >> 13 );
			pxSat++;
			py++;
			*pxSat	= SATURATE(	x[i], 805306368 );
			*py		= SATURATE( sum, 805306368 );
		}

		for( j = 0; j < LPCSIZE_NB; j++ ){
			sum		= 0;
			pxSat	= pxSat_sfsnb_min1;
			py		= py_sfsnb_min1;
			pNum	= &num[j];
			pDen	= &den[j];
			asm __volatile__ ( "mult %0, %1" :: "r" (sum), "r" (sum) );

			for( el = 0; el < LPCSIZE_NB - j; el++ ){
				asm __volatile__ ( "lw %0, %1(%2)": "=r" (rxSat): "i" ( 0 * sizeof(*pxSat)), "r" (pxSat) );	pxSat--; 
				asm __volatile__ ( "lh %0, %1(%2)": "=r" (rNum) : "i" ( 0 * sizeof(*pNum)),  "r" (pNum) );	pNum++;	
				asm __volatile__ ( "madd %0, %1" :: "r" (rxSat), "r" (rNum) );
				asm __volatile__ ( "lh %0, %1(%2)": "=r" (rDen)	: "i" ( 0 * sizeof(*pDen) ), "r" (pDen) );  pDen++;	 
				asm __volatile__ ( "lw %0, %1(%2)": "=r" (ry)   : "i" ( 0 * sizeof(*py)),    "r" (py) );    py--;
				asm __volatile__ ( "msub %0, %1" :: "r" (ry), "r" (rDen) );
			}
			asm __volatile__ ( "mfhi %0" : "=r" (hi) );
			asm __volatile__ ( "mflo %0" : "=r" (lo) );
			sum = (spx_mem_t)( hi << 17 | lo >> 15 );
			mem[j] = sum;
		}
		
	}
	else{ // general case (not narrow band)
		for (i=0;i<N;i++)
		{
			spx_sig_t xi,yi;
			//static int b1st = 1; if( b1st ){ printf( "In extra part of filter_mem2 \n" ); b1st = 0; }

			xi = SATURATE(x[i],805306368);
			yi = SATURATE(ADD32(xi, SHL32(mem[0],2)),805306368);
			//nyi = NEG32(yi);
			
			pNum		= &num[0];
			pDen		= &den[0];
			for (j=0;j<ord-1;j++){ // ord is the subframe size, which equals 40 or 80
				//mem[j] = MAC16_32_Q15(MAC16_32_Q15(mem[j+1], num[j], xi), den[j], nyi);
				asm __volatile__ ( "mult %0, %1" :: "r" ((int)(*pNum++)), "r" (xi) );
				asm __volatile__ ( "msub %0, %1" :: "r" ((int)(*pDen++)), "r" (yi) );
				asm __volatile__ ( "mfhi %0" : "=r" (hi) );
				asm __volatile__ ( "mflo %0" : "=r" (lo) );
				mem[j]	= mem[j+1] + (int)( hi << 17 | lo >> 15 );
			}
			//mem[ord-1] = SUB32(MULT16_32_Q15(num[ord-1],xi), MULT16_32_Q15(den[ord-1],yi));
			asm __volatile__ ( "mult %0, %1" :: "r" ((int)num[ord-1]), "r" (xi) );
			asm __volatile__ ( "msub %0, %1" :: "r" ((int)den[ord-1]), "r" (yi) );
			asm __volatile__ ( "mfhi %0" : "=r" (hi) );
			asm __volatile__ ( "mflo %0" : "=r" (lo) );
			mem[ord-1]	= (int)( hi << 17 | lo >> 15 );
			y[i] = yi;
		}
	}

#	else // WIN32
	int i,j, el;
	spx_sig_t xi;
	spx_sig_t xSat[SUBFRAMESIZE_NB];
	spx_mem_t sum;

	if( ord == LPCSIZE_NB && N == SUBFRAMESIZE_NB ){	// PV: optimized case for narrow band only
		WIN32ASSERT( ( N >= ord ) && ( ord == LPCSIZE_NB ) && ( N == SUBFRAMESIZE_NB ) );

		for( i = 0; i < ord; i++ ){	
			sum = mem[i];
			for( el = 0; el < i; el++ ){
				sum =  MAC16_32_Q15( sum, num[el], xSat[i - 1 - el] );
				sum =  MAC16_32_Q15( sum, den[el],   -y[i - 1 - el] );
			}
			xSat[i]	= SATURATE(x[i],805306368);
			y[i]	= SATURATE( xSat[i] + SHL32(sum,2), 805306368 );
		}

		for( i = ord; i < SUBFRAMESIZE_NB; i++ ){	
			sum = 0;
			for( el = 0; el < ord; el++ ){
				sum =  MAC16_32_Q15( sum, num[el], xSat[i - 1 - el] );
				sum =  MAC16_32_Q15( sum, den[el],   -y[i - 1 - el] );
			}
			xSat[i]	= SATURATE(x[i],805306368);
			y[i]	= SATURATE( xSat[i] + SHL32(sum,2), 805306368 );
		}

		for( j = 0; j < ord; j++ ){
			sum = 0;
			for( el = 0; el < ord - j; el++ ){
				sum = MAC16_32_Q15( sum, num[j + el], xSat[SUBFRAMESIZE_NB - 1 - el] );
				sum = MAC16_32_Q15( sum, den[j + el],   -y[SUBFRAMESIZE_NB - 1 - el] );
			}
			mem[j] = sum;
		}

	}
	else{
		spx_sig_t yi,nyi;
		for (i=0;i<N;i++){
			xi=SATURATE(x[i],805306368);
			yi = SATURATE(ADD32(xi, SHL32(mem[0],2)),805306368);
			nyi = NEG32(yi);
			for (j=0;j<ord-1;j++)      {
				mem[j] = MAC16_32_Q15(MAC16_32_Q15(mem[j+1], num[j],xi), den[j],nyi);
				// mem[j] = mem[j+1] + ( num[j] * xi + den[j] * nyi ) >> 15
			}
			mem[ord-1] = SUB32(MULT16_32_Q15(num[ord-1],xi), MULT16_32_Q15(den[ord-1],yi));
			y[i] = yi;
		}
	}


#	endif
#endif
}


void iir_mem2(const spx_sig_t *x, const spx_coef_t *den, spx_sig_t *y, int N, int ord, spx_mem_t *mem){
#if REPLACED_BY_OPTIMIZATION
//#if 0
   int i,j;
   spx_word32_t xi,yi, nyi;
   for (i=0;i<N;i++)
   {
      xi	= SATURATE(x[i],805306368);
      yi	= SATURATE(xi + SHL32(mem[0],2),805306368);
      nyi	= NEG32(yi);
      for (j=0;j<ord-1;j++)
      {
         mem[j] = MAC16_32_Q15(mem[j+1],den[j],nyi);
      }
      mem[ord-1] = MULT16_32_Q15(den[ord-1],nyi);
      y[i] = yi;
   }
#else
#if defined MIPSEL
	int i,j, el;
	register const spx_coef_t	mind0 = -den[0], mind1 = -den[1], mind2 = -den[2], mind3 = -den[3], mind4 = -den[4];
	register const spx_coef_t	mind5 = -den[5], mind6 = -den[6], mind7 = -den[7], mind8 = -den[8], mind9 = -den[9];
	unsigned		hi, lo;
	spx_mem_t		sum;
	spx_word32_t	xi, yi, nyi;

	//if( ord == LPCSIZE_NB && N <= 80 ){
	if( ord == LPCSIZE_NB ){
		for( i = 0; i < LPCSIZE_NB; i++ ){
			asm __volatile__ ( "mult %0, %1" :: "r" (mem[i]), "r" (rShift15) );
			for( el = 0; el < i; el++ ){
				asm __volatile__ ( "madd %0, %1" :: "r" (y[i - el - 1]), "r" (-(int)den[el]) );
			}
			asm __volatile__ ( "madd %0, %1" :: "r" (x[i]), "r" (rShift13) );
			asm __volatile__ ( "mflo %0	   " :  "=r" (lo) );
			asm __volatile__ ( "mfhi %0	   " :  "=r" (hi) );
			sum		= (spx_mem_t)( ( hi << 19 ) | ( lo >> 13 ) );
			y[i]	= SATURATE(	sum, 805306368 );
		}

		for( i = LPCSIZE_NB; i < N; i++ ){
			register int tmp1, tmp2;
			tmp1 = y[i-10];
			tmp2 = y[i-9];
			asm __volatile__ ( "mult %0, %1" :: "r" (tmp1), "r" (mind9) );
			tmp1 = y[i-8];
			asm __volatile__ ( "madd %0, %1" :: "r" (tmp2), "r" (mind8) );
			tmp2 = y[i-7];
			asm __volatile__ ( "madd %0, %1" :: "r" (tmp1), "r" (mind7) );
			tmp1 = y[i-6];
			asm __volatile__ ( "madd %0, %1" :: "r" (tmp2), "r" (mind6) );
			tmp2 = y[i-5];
			asm __volatile__ ( "madd %0, %1" :: "r" (tmp1), "r" (mind5) );
			tmp1 = y[i-4];
			asm __volatile__ ( "madd %0, %1" :: "r" (tmp2), "r" (mind4) );
			tmp2 = y[i-3];
			asm __volatile__ ( "madd %0, %1" :: "r" (tmp1), "r" (mind3) );
			tmp1 = y[i-2];
			asm __volatile__ ( "madd %0, %1" :: "r" (tmp2), "r" (mind2) );
			tmp2 = y[i-1];
			asm __volatile__ ( "madd %0, %1" :: "r" (tmp1), "r" (mind1) );
			tmp1 = x[i];
			asm __volatile__ ( "madd %0, %1" :: "r" (tmp2), "r" (mind0) );
			asm __volatile__ ( "madd %0, %1" :: "r" (tmp1), "r" (rShift13) );	// x[i] << 13
			asm __volatile__ ( "mflo %0	   " :  "=r" (lo) );
			asm __volatile__ ( "mfhi %0	   " :  "=r" (hi) );

			sum		= (spx_mem_t)( ( hi << 19 ) | ( lo >> 13 ) );
			y[i]	= SATURATE(	sum, 805306368 );
		}

		for( j = 0; j < LPCSIZE_NB; j++ ){
			asm __volatile__ ( "mult %0, %1" :: "r"(y[N - 1]), "r" (-(int)den[j]) );
			for( el = 1; el < LPCSIZE_NB - j; el++ ){
				asm __volatile__ ( "msub %0, %1" :: "r"(y[N - 1 - el]), "r" ((int)den[j + el]) );
			}
			asm __volatile__ ( "mflo %0" :  "=r" (lo) );
			asm __volatile__ ( "mfhi %0" :  "=r" (hi) );
			mem[j]	= (spx_mem_t)( ( hi << 17 ) | ( lo >> 15 ) );
		}
	}
	else{
		//static int b1st = 1; if( b1st ){ printf( "In extra part of iir_mem2 \n" ); b1st = 0; }
		
		for (i=0;i<N;i++)
		{
			xi	= SATURATE(x[i],805306368);
			yi	= SATURATE(xi + SHL32(mem[0],2),805306368);
			nyi	= NEG32(yi);
			for (j=0;j<ord-1;j++)
			{
				mem[j] = MAC16_32_Q15(mem[j+1],den[j],nyi);
			}
			mem[ord-1] = MULT16_32_Q15(den[ord-1],nyi);
			y[i] = yi;
		}
	}

#else	// WIN32
	int i,j;
	spx_word32_t	xi,yi, nyi;
	spx_mem_t		sum;
	int				el;
	spx_word32_t	ny[80];
	
	//WIN32ASSERT( ( N >= ord ) && ( ord == LPCSIZE_NB ) && ( N <= 80 ) );
	WIN32ASSERT( N >= ord );
	if( ord == LPCSIZE_NB && N <= 80 ){
		for( i = 0; i < ord; i++ ){
		// Nicht for( i = 0; i < ord - 1; i++ ){ , weil die Berechnung von yi hinter die Schleife gezogen wurde. 
			xi	= SATURATE(x[i],805306368);
			sum = mem[i];
			for( el = 0; el < i; el++ )
				sum	= MAC16_32_Q15( sum, den[el], ny[i - el - 1] );
			yi		= SATURATE(	xi + SHL32(	sum, 2 ), 805306368 );
			ny[i]	= NEG32(yi);
			y[i]	= yi;
		}
		for( i = ord; i < SUBFRAMESIZE_NB; i++ ){ 
		//for( i = ord - 1; i < N; i++ ){ 
			xi	= SATURATE(x[i],805306368);
			sum = 0;
			for( el = 0; el < ord; el++ )
				sum	= MAC16_32_Q15( sum, den[el], ny[i - el - 1] );
			yi		= SATURATE(	xi + SHL32(	sum, 2 ), 805306368 );
			ny[i]	= NEG32(yi);
			y[i]	= yi;
		}
		for( j = 0; j < ord; j++ ){
			sum = 0;
			for( el = 0; el < ord - j; el++ ){
				sum = MAC16_32_Q15( sum, den[j + el], ny[SUBFRAMESIZE_NB - 1 - el] );
			}
			mem[j] = sum;
		}
	}
	else{
		for (i=0;i<N;i++){
			xi	= SATURATE(x[i],805306368);
			yi	= SATURATE(xi + SHL32(mem[0],2),805306368);
			nyi	= NEG32(yi);
			for (j=0;j<ord-1;j++)
			{
				mem[j] = MAC16_32_Q15(mem[j+1],den[j],nyi);
			}
			mem[ord-1] = MULT16_32_Q15(den[ord-1],nyi);
			y[i] = yi;
		}
	}

#endif

#endif
}

#if 0 // old version for MIPS
void iir_mem2(const spx_sig_t *x, const spx_coef_t *den, spx_sig_t *y, int N, int ord, spx_mem_t *mem)
{
	int i,j;
	spx_word32_t xi,yi,nyi;
	int den0, den1;
	int memP1, memP2;
	unsigned hi, lo;
	for (i=0;i<N;i++)
	{
#	if CRITICAL_OPTIMIZATION
//#	if 1
		xi	= SATURATE(x[i],805306368);
      	yi	= SATURATE(xi + SHL32(mem[0],2),805306368);
#	else
     	xi	= x[i],
      	yi	= xi + SHL32(mem[0],2);
#	endif
      	nyi = NEG32(yi);
      	//for (j=0;j<ord-1;j++)

		den0	= (int)den[0];
		memP1	= mem[1];

      	for (j=0;j<ord-2;)
      	{


#if 0
			MAC16_32_Q15(c,a,b) = ADD32(c,ADD32(MULT16_16((a),SHR((b),15)), SHR(MULT16_16((a),((b)&0x00007fff)),15)))
			
			mem[j]	= MAC16_32_Q15(mem[j+1],den[j],nyi);
			MAC16_32_Q15(mem[j+1],den[j],nyi) 
				= mem[j+1]	+
				  MULT16_16((den[j]),SHR((nyi),15)) + 
				  SHR(MULT16_16((den[j]),((nyi)&0x00007fff)),15)

				= mem[j+1]	+
				  (int) ( (short)den[j] * (short)SHR((nyi),15) ) + 
				  MULT16_16((den[j]),((nyi)&0x00007fff)) >> 15

				= mem[j+1]	+
				  (int) ( (short)den[j] * (short)(nyi >> 15) ) + 
				  (int) ( (short)den[j] * (short)( nyi&0x00007fff ) ) >> 15

				= mem[j+1] +
				  ( den[j] * nyi ) >> 15
#endif

	/*A*/	asm __volatile__ ( "mult %0, %1" :: "r" (den0), "r" (nyi) );
			den1	= (int)den[j+1];
	/*A*/	asm __volatile__ ( "mflo %0"     :  "=r" (lo) );
			memP2		= mem[j+2];
	/*A*/	asm __volatile__ ( "mfhi %0"     :  "=r" (hi) );
	/*A*/	mem[j]		= memP1 + (int)( ( hi << 17 ) | ( lo >> 15 ) );
			
	/*B*/	asm __volatile__ ( "mult %0, %1" :: "r" (den1), "r" (nyi) );
			den0	= (int)den[j+2];
	/*B*/	asm __volatile__ ( "mflo %0"     :  "=r" (lo) );
			memP1		= mem[j+3];
	/*B*/	asm __volatile__ ( "mfhi %0"     :  "=r" (hi) );
	/*B*/	mem[j+1]	= memP2 + (int)( ( hi << 17 ) | ( lo >> 15 ) );

			j += 2;
		}
      	//mem[ord-2] = MAC16_32_Q15(mem[ord-1],den[ord-2],nyi);
		asm __volatile__ ( "mult %0, %1" :: "r" (den0), "r" (nyi) );
		asm __volatile__ ( "mflo %0"     :  "=r" (lo) );
		asm __volatile__ ( "mfhi %0"     :  "=r" (hi) );
		mem[j]		= memP1 + (int)( ( hi << 17 ) | ( lo >> 15 ) );

		//mem[ord-1] = MULT16_32_Q15(den[ord-1],nyi);
		asm __volatile__ ( "mult %0, %1" :: "r" ((int)den[ord-1]), "r" (nyi) );
		asm __volatile__ ( "mflo %0"     :  "=r" (lo) );
		asm __volatile__ ( "mfhi %0"     :  "=r" (hi) );
      	y[i] = yi;
		mem[ord-1]	=  (int)( ( hi << 17 ) | ( lo >> 15 ) );

	}
}
#endif	// REPLACED_BY_OPTIMIZATION

#ifndef OVERRIDE_FIR_MEM2
#ifdef PRECISION16
void fir_mem2(const spx_sig_t *x, const spx_coef_t *num, spx_sig_t *y, int N, int ord, spx_mem_t *mem)
{
   int i,j;
   spx_word16_t xi,yi;

   for (i=0;i<N;i++)
   {
      xi= EXTRACT16(PSHR32(SATURATE(x[i],536870911),SIG_SHIFT));
      yi = EXTRACT16(PSHR32(SATURATE(x[i] + SHL32(mem[0],1),536870911),SIG_SHIFT));
      for (j=0;j<ord-1;j++)
      {
         mem[j] = MAC16_16(mem[j+1], num[j],xi);
      }
      mem[ord-1] = MULT16_16(num[ord-1],xi);
      y[i] = SHL32(EXTEND32(yi),SIG_SHIFT);
   }
}
#else
void fir_mem2(const spx_sig_t *x, const spx_coef_t *num, spx_sig_t *y, int N, int ord, spx_mem_t *mem)
{
   int i,j;
   spx_word32_t xi,yi;

   for (i=0;i<N;i++)
   {
      xi=SATURATE(x[i],805306368);
      yi = xi + SHL32(mem[0],2);
      for (j=0;j<ord-1;j++)
      {
         mem[j] = MAC16_32_Q15(mem[j+1], num[j],xi);
      }
      mem[ord-1] = MULT16_32_Q15(num[ord-1],xi);
      y[i] = SATURATE(yi,805306368);
   }
}
#endif
#endif


void syn_percep_zero(const spx_sig_t *xx, const spx_coef_t *ak, const spx_coef_t *awk1, const spx_coef_t *awk2, spx_sig_t *y, int N, int ord, char *stack)
{
   VARDECL(spx_mem_t *mem);
   ALLOC(mem, ord, spx_mem_t);
   memset(mem, 0, ord * sizeof mem[0]);
   iir_mem2(xx, ak, y, N, ord, mem);
   memset(mem, 0, ord * sizeof mem[0]);
   filter_mem2(y, awk1, awk2, y, N, ord, mem);
}

void residue_percep_zero(const spx_sig_t *xx, const spx_coef_t *ak, const spx_coef_t *awk1, const spx_coef_t *awk2, spx_sig_t *y, int N, int ord, char *stack)
{
   VARDECL(spx_mem_t *mem);
   ALLOC(mem, ord, spx_mem_t);
   memset(mem, 0, ord * sizeof mem[0]);
   filter_mem2(xx, ak, awk1, y, N, ord, mem);
   memset(mem, 0, ord * sizeof mem[0]);
   fir_mem2(y, awk2, y, N, ord, mem);
}

#if REPLACED_BY_OPTIMIZATION
void compute_impulse_response(const spx_coef_t *ak, const spx_coef_t *awk1, const spx_coef_t *awk2, spx_word16_t *y, int N, int ord, char *stack)
{
   int i,j;
   spx_word16_t y1, ny1i, ny2i;
   VARDECL(spx_mem_t *mem1);
   VARDECL(spx_mem_t *mem2);
   ALLOC(mem1, ord, spx_mem_t);
   ALLOC(mem2, ord, spx_mem_t);
   
   y[0] = LPC_SCALING;
   for (i=0;i<ord;i++)
      y[i+1] = awk1[i];
   i++;
   for (;i<N;i++)
      y[i] = VERY_SMALL;
   
   for (i=0;i<ord;i++)
      mem1[i] = mem2[i] = 0;
   for (i=0;i<N;i++)
   {
      y1 = ADD16(y[i], EXTRACT16(PSHR32(mem1[0],LPC_SHIFT)));
      ny1i = NEG16(y1);
      y[i] = ADD16(SHL16(y1,1), EXTRACT16(PSHR32(mem2[0],LPC_SHIFT)));
      ny2i = NEG16(y[i]);
      for (j=0;j<ord-1;j++)
      {
         mem1[j] = MAC16_16(mem1[j+1], awk2[j],ny1i);
         mem2[j] = MAC16_16(mem2[j+1], ak[j],ny2i);
      }
      mem1[ord-1] = MULT16_16(awk2[ord-1],ny1i);
      mem2[ord-1] = MULT16_16(ak[ord-1],ny2i);
   }
}
#else /* REPLACED_BY_OPTIMIZATION */
#ifdef MIPSEL
void compute_impulse_response(const spx_coef_t *ak, const spx_coef_t *awk1, const spx_coef_t *awk2, spx_word16_t *y, int N, int ord, char *stack)
{
   int i,j;
   spx_word16_t y1, ny1i, ny2i;
   VARDECL(spx_mem_t *mem1);
   VARDECL(spx_mem_t *mem2);
   ALLOC(mem1, ord, spx_mem_t);
   ALLOC(mem2, ord, spx_mem_t);
   
   y[0] = LPC_SCALING;
   for (i=0;i<ord;i++)
      y[i+1] = awk1[i];
   i++;
   for (;i<N;i++)
      y[i] = VERY_SMALL;
   
   for (i=0;i<ord;i++)
      mem1[i] = mem2[i] = 0;
   for (i=0;i<N;i++)
   {
      y1 = ADD16(y[i], EXTRACT16(PSHR32(mem1[0],LPC_SHIFT)));
      ny1i = NEG16(y1);
      y[i] = ADD16(SHL16(y1,1), EXTRACT16(PSHR32(mem2[0],LPC_SHIFT)));
      ny2i = NEG16(y[i]);
      for (j=0;j<ord-1;j++)
      {
         mem1[j] = MAC16_16(mem1[j+1], awk2[j],ny1i);
         mem2[j] = MAC16_16(mem2[j+1], ak[j],ny2i);
      }
      mem1[ord-1] = MULT16_16(awk2[ord-1],ny1i);
      mem2[ord-1] = MULT16_16(ak[ord-1],ny2i);
   }
}
#else /* MIPSEL */
void compute_impulse_response(const spx_coef_t *ak, const spx_coef_t *awk1, const spx_coef_t *awk2, spx_word16_t *y, int N, int ord, char *stack)
{
   int i,j;
   spx_word16_t y1, ny1i, ny2i;
   VARDECL(spx_mem_t *mem1);
   VARDECL(spx_mem_t *mem2);
   ALLOC(mem1, ord, spx_mem_t);
   ALLOC(mem2, ord, spx_mem_t);
   
   y[0] = LPC_SCALING;
   for (i=0;i<ord;i++)
      y[i+1] = awk1[i];
   i++;
   for (;i<N;i++)
      y[i] = VERY_SMALL;
   
   for (i=0;i<ord;i++)
      mem1[i] = mem2[i] = 0;
   for (i=0;i<N;i++)
   {
      y1 = ADD16(y[i], EXTRACT16(PSHR32(mem1[0],LPC_SHIFT)));
      ny1i = NEG16(y1);
      y[i] = ADD16(SHL16(y1,1), EXTRACT16(PSHR32(mem2[0],LPC_SHIFT)));
      ny2i = NEG16(y[i]);
      for (j=0;j<ord-1;j++)
      {
         mem1[j] = MAC16_16(mem1[j+1], awk2[j],ny1i);
         mem2[j] = MAC16_16(mem2[j+1], ak[j],ny2i);
      }
      mem1[ord-1] = MULT16_16(awk2[ord-1],ny1i);
      mem2[ord-1] = MULT16_16(ak[ord-1],ny2i);
   }
}
#endif
#endif


#if REPLACED_BY_OPTIMIZATION
void qmf_decomp(const spx_word16_t *xx, const spx_word16_t *aa, spx_sig_t *y1, spx_sig_t *y2, int N, int M, spx_word16_t *mem, char *stack)
{
   int i,j,k,M2;
   VARDECL(spx_word16_t *a);
   VARDECL(spx_word16_t *x);
   spx_word16_t *x2;
   
   ALLOC(a, M, spx_word16_t);
   ALLOC(x, N+M-1, spx_word16_t);
   x2=x+M-1;
   M2=M>>1;
   for (i=0;i<M;i++)
      a[M-i-1]= aa[i];

   for (i=0;i<M-1;i++)
      x[i]=mem[M-i-2];
   for (i=0;i<N;i++)
      x[i+M-1]=SATURATE(PSHR(xx[i],1),16383);
   for (i=0,k=0;i<N;i+=2,k++)
   {
      y1[k]=0;
      y2[k]=0;
      for (j=0;j<M2;j++)
      {
         y1[k]=ADD32(y1[k],SHR(MULT16_16(a[j],ADD16(x[i+j],x2[i-j])),1));
         y2[k]=SUB32(y2[k],SHR(MULT16_16(a[j],SUB16(x[i+j],x2[i-j])),1));
         j++;
         y1[k]=ADD32(y1[k],SHR(MULT16_16(a[j],ADD16(x[i+j],x2[i-j])),1));
         y2[k]=ADD32(y2[k],SHR(MULT16_16(a[j],SUB16(x[i+j],x2[i-j])),1));
      }
   }
   for (i=0;i<M-1;i++)
     mem[i]=SATURATE(PSHR(xx[N-i-1],1),16383);
}
#else /* REPLACED_BY_OPTIMIZATION */
#ifdef MIPSEL
void qmf_decomp(const spx_word16_t *xx, const spx_word16_t *aa, spx_sig_t *y1, spx_sig_t *y2, spx_word16_t *mem, char *stack)
#else
void qmf_decomp(const spx_word16_t *xx, const spx_word16_t *aa, spx_sig_t *y1, spx_sig_t *y2, int N, int M, spx_word16_t *mem, char *stack)
#endif
{
#ifdef MIPSEL
	int i,j,k;
	/* multiply-add accumulator registers */
	unsigned hi, lo;

	VARDECL(spx_word16_t *x);
	ALLOC(x, 383, spx_word16_t);

	for (i=0;i<63;i++)
		x[i]=mem[62-i];
	for (i=0;i<320;i++)
		x[i+63]=SATURATE(PSHR(xx[i],1),16383);

	for (i=0,k=0;i<320;i+=2,k++)
	{
		asm __volatile__ ( "mult %0, %1":: "r" (0) ,"r" (0) );
		for (j=0;j<32;j++)
		{
			asm __volatile__ ( "madd %0, %1":: "r" ((int)aa[63-j]),"r" ((int)ADD16(*(x+i+j),*(x+63+i-j))) );
			j++;
			asm __volatile__ ( "madd %0, %1":: "r" ((int)aa[63-j]),"r" ((int)ADD16(*(x+i+j),*(x+63+i-j))) );
		}
		asm __volatile__ ( "mfhi %0": "=r" (hi) );
		asm __volatile__ ( "mflo %0": "=r" (lo) );
		y1[k]=(( ( (spx_word64_t)hi ) << 32 ) | (spx_word64_t)lo)>>1;

		asm __volatile__ ( "mult %0, %1":: "r" (0) ,"r" (0) );
		for (j=0;j<32;j++)
		{
			asm __volatile__ ( "msub %0, %1":: "r" ((int)aa[63-j]),"r" ((int)SUB16(*(x+i+j),*(x+63+i-j))) );
			j++;
			asm __volatile__ ( "madd %0, %1":: "r" ((int)aa[63-j]),"r" ((int)SUB16(*(x+i+j),*(x+63+i-j))) );	
		}
		asm __volatile__ ( "mfhi %0": "=r" (hi) );
		asm __volatile__ ( "mflo %0": "=r" (lo) );
		y2[k]=(( ( (spx_word64_t)hi ) << 32 ) | (spx_word64_t)lo)>>1;
	}
	for (i=0;i<63;i++)
		mem[i]=SATURATE(PSHR(xx[319-i],1),16383);
#else
	int i,j,k,M2;

	VARDECL(spx_word16_t *a);
	VARDECL(spx_word16_t *x);
	spx_word16_t *x2;

	ALLOC(a, M, spx_word16_t);
	ALLOC(x, N+M-1, spx_word16_t);
	x2=x+M-1;
	M2=M>>1;

	for (i=0;i<M;i++)
		a[M-i-1]= aa[i];
	for (i=0;i<M-1;i++)
		x[i]=mem[M-i-2];
	for (i=0;i<N;i++)
		x[i+M-1]=SATURATE(PSHR(xx[i],1),16383);

	for (i=0,k=0;i<N;i+=2,k++)
	{
		y1[k]=0;
		y2[k]=0;
		for (j=0;j<M2;j++)
		{
			y1[k]=ADD32(y1[k],SHR(MULT16_16(a[j],ADD16(x[i+j],x2[i-j])),1));
			y2[k]=SUB32(y2[k],SHR(MULT16_16(a[j],SUB16(x[i+j],x2[i-j])),1));
			j++;
			y1[k]=ADD32(y1[k],SHR(MULT16_16(a[j],ADD16(x[i+j],x2[i-j])),1));
			y2[k]=ADD32(y2[k],SHR(MULT16_16(a[j],SUB16(x[i+j],x2[i-j])),1));
		}
	}
	for (i=0;i<M-1;i++)
		mem[i]=SATURATE(PSHR(xx[N-i-1],1),16383);
#endif /* MIPSEL */
}
#endif /* REPLACED_BY_OPTIMIZATION */


/* By segher */
void fir_mem_up(const spx_sig_t *x, const spx_word16_t *a, spx_sig_t *y, int N, int M, spx_word32_t *mem, char *stack)
   /* assumptions:
      all odd x[i] are zero -- well, actually they are left out of the array now
      N and M are multiples of 4 */
{
   int i, j;
   VARDECL(spx_word16_t *xx);
   
   ALLOC(xx, M+N-1, spx_word16_t);

   for (i = 0; i < N/2; i++)
      xx[2*i] = (spx_word16_t)SHR(x[N/2-1-i],SIG_SHIFT+1);
   for (i = 0; i < M - 1; i += 2)
      xx[N+i] = (spx_word16_t)mem[i+1];

   for (i = 0; i < N; i += 4) {
      spx_sig_t y0, y1, y2, y3;
      spx_word16_t x0;

      y0 = y1 = y2 = y3 = 0;
      x0 = xx[N-4-i];

      for (j = 0; j < M; j += 4) {
         spx_word16_t x1;
         spx_word16_t a0, a1;

         a0 = a[j];
         a1 = a[j+1];
         x1 = xx[N-2+j-i];

         y0 = ADD32(y0,SHR(MULT16_16(a0, x1),1));
         y1 = ADD32(y1,SHR(MULT16_16(a1, x1),1));
         y2 = ADD32(y2,SHR(MULT16_16(a0, x0),1));
         y3 = ADD32(y3,SHR(MULT16_16(a1, x0),1));

         a0 = a[j+2];
         a1 = a[j+3];
         x0 = xx[N+j-i];

         y0 = ADD32(y0,SHR(MULT16_16(a0, x0),1));
         y1 = ADD32(y1,SHR(MULT16_16(a1, x0),1));
         y2 = ADD32(y2,SHR(MULT16_16(a0, x1),1));
         y3 = ADD32(y3,SHR(MULT16_16(a1, x1),1));
      }
      y[i] = y0;
      y[i+1] = y1;
      y[i+2] = y2;
      y[i+3] = y3;
   }

   for (i = 0; i < M - 1; i += 2)
      mem[i+1] = xx[i];
}



void comb_filter_mem_init (CombFilterMem *mem)
{
   mem->last_pitch=0;
   mem->last_pitch_gain[0]=mem->last_pitch_gain[1]=mem->last_pitch_gain[2]=0;
   mem->smooth_gain=1;
}

#ifdef FIXED_POINT
#define COMB_STEP 32767
#else
#define COMB_STEP 1.0
#endif

#ifdef WIN32
#pragma warning ( disable : 4100 )
#endif
void comb_filter(
spx_sig_t *exc,          /*decoded excitation*/
spx_sig_t *new_exc,      /*enhanced excitation*/
spx_coef_t *ak,           /*LPC filter coefs*/
int p,               /*LPC order*/
int nsf,             /*sub-frame size*/
int pitch,           /*pitch period*/
spx_word16_t *pitch_gain,   /*pitch gain (3-tap)*/
spx_word16_t  comb_gain,    /*gain of comb filter*/
CombFilterMem *mem
)
{
   int i;
   spx_word16_t exc_energy=0, new_exc_energy=0;
   spx_word16_t gain;
   spx_word16_t step;
   spx_word16_t fact;

   /*Compute excitation amplitude prior to enhancement*/
   exc_energy = compute_rms(exc, nsf);
   /*for (i=0;i<nsf;i++)
     exc_energy+=((float)exc[i])*exc[i];*/

   /*Some gain adjustment if pitch is too high or if unvoiced*/
#ifdef FIXED_POINT
   {
      spx_word16_t g = (spx_word16_t)gain_3tap_to_1tap(pitch_gain) + (spx_word16_t)gain_3tap_to_1tap(mem->last_pitch_gain);
      if (g > 166)
         comb_gain = (spx_word16_t)MULT16_16_Q15(DIV32_16(SHL32(EXTEND32(165),15),g), comb_gain);
      if (g < 64)
         comb_gain = (spx_word16_t)MULT16_16_Q15(SHL16(g, 9), comb_gain);
   }
#else
   {
      float g=0;
      g = GAIN_SCALING_1*.5*(gain_3tap_to_1tap(pitch_gain)+gain_3tap_to_1tap(mem->last_pitch_gain));
      if (g>1.3)
         comb_gain*=1.3/g;
      if (g<.5)
         comb_gain*=2.*g;
   }
#endif
   step = (spx_word16_t)DIV32(COMB_STEP, nsf);
   fact=0;

   /*Apply pitch comb-filter (filter out noise between pitch harmonics)*/
   for (i=0;i<nsf;i++)
   {
      spx_word32_t exc1, exc2;

      fact = ADD16(fact,step);
      
      exc1 = SHL32(MULT16_32_Q15(SHL16(pitch_gain[0],7),exc[i-pitch+1]) +
                 MULT16_32_Q15(SHL16(pitch_gain[1],7),exc[i-pitch]) +
                 MULT16_32_Q15(SHL16(pitch_gain[2],7),exc[i-pitch-1]) , 2);
      exc2 = SHL32(MULT16_32_Q15(SHL16(mem->last_pitch_gain[0],7),exc[i-mem->last_pitch+1]) +
                 MULT16_32_Q15(SHL16(mem->last_pitch_gain[1],7),exc[i-mem->last_pitch]) +
                 MULT16_32_Q15(SHL16(mem->last_pitch_gain[2],7),exc[i-mem->last_pitch-1]),2);

      new_exc[i] = exc[i] + MULT16_32_Q15(comb_gain, ADD32(MULT16_32_Q15(fact,exc1), MULT16_32_Q15(SUB16(COMB_STEP,fact), exc2)));
   }

   mem->last_pitch_gain[0] = pitch_gain[0];
   mem->last_pitch_gain[1] = pitch_gain[1];
   mem->last_pitch_gain[2] = pitch_gain[2];
   mem->last_pitch = pitch;

   /*Amplitude after enhancement*/
   new_exc_energy = compute_rms(new_exc, nsf);

   if (exc_energy > new_exc_energy)
      exc_energy = new_exc_energy;
   
   gain = DIV32_16(SHL32(EXTEND32(exc_energy),15),ADD16(1,new_exc_energy));

#ifdef FIXED_POINT
   if (gain < 16384)
      gain = 16384;
#else
   if (gain < .5)
      gain=.5;
#endif

#ifdef FIXED_POINT
   for (i=0;i<nsf;i++)
   {
      mem->smooth_gain = ADD16(MULT16_16_Q15(31457,mem->smooth_gain), MULT16_16_Q15(1311,gain));
      new_exc[i] = MULT16_32_Q15(mem->smooth_gain, new_exc[i]);
   }
#else
   for (i=0;i<nsf;i++)
   {
      mem->smooth_gain = .96*mem->smooth_gain + .04*gain;
      new_exc[i] *= mem->smooth_gain;
   }
#endif
}
#ifdef WIN32
#pragma warning ( default : 4100 )
#endif

#if 0
	for( i = 0; i < ord; i++ ){
		sum = mem[i];
		for( el = 0; el < i; el++ ){
			sum =  MAC16_32_Q15( sum, num[el], xSat[i - 1 - el] );
			sum =  MAC16_32_Q15( sum, den[el],   -y[i - 1 - el] );
		}
		mem[0] = sum;

		xi		= SATURATE(x[i],805306368);
		xSat[i] = xi;
		yi		= SATURATE(ADD32(xi, SHL32(mem[0],2)),805306368);
		nyi		= NEG32(yi);
		y[i] = yi;
	}

	for( i = ord; i < N; i++ ){
		sum = 0;
		for( el = 0; el < i; el++ ){
			sum =  MAC16_32_Q15( sum, num[el], xSat[i - 1 - el] );
			sum =  MAC16_32_Q15( sum, den[el],   -y[i - 1 - el] );
		}
		mem[0] = sum;

		xi		= SATURATE(x[i],805306368);
		xSat[i] = xi;
		yi		= SATURATE(ADD32(xi, SHL32(mem[0],2)),805306368);
		nyi		= NEG32(yi);
		y[i] = yi;
	}

#endif
