/* Copyright (C) 2002 Jean-Marc Valin 
   File: ltp.c
   Long-Term Prediction functions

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

/* Bsp. für Akkumulator
			asm __volatile__ ("mthi $0");
           asm __volatile__ ("mtlo $0");
           for (j=0; j<=i; j++)
               asm __volatile__ ("madd %0, %1" :: "r" (*pa++), "r" (*pi--));
           for (; j<LPC_FILTERORDER+1; j++)
               asm __volatile__ ("madd %0, %1" :: "r" (*pa++), "r" ((*pm--)>>norm_e));
           asm __volatile__ ("mflo %0" : "=r" (lo));
           asm __volatile__ ("mfhi %0" : "=r" (hi));
*/



#include "config.h"

#define	CONTROL_PITCH_XCORR			0

#include "speex_ltp.h"
#include "speex_stack_alloc.h"
#include "speex_filters.h"
#include "speex_bits.h"
#include "speex_math_approx.h"

#ifdef __KERNEL__
#include <linux/string.h>
#else
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#endif // __KERNEL__

#ifndef NULL
#define NULL 0
#endif


#ifdef _USE_SSE
#include "ltp_sse.h"
#elif defined (ARM4_ASM) || defined(ARM5E_ASM)
#include "ltp_arm4.h"
#elif defined (BFIN_ASM)
#include "ltp_bfin.h"
#endif

#define NBPITCH_MAX	160

//static int itmSum[NBPITCH_MAX][80];		// intermediate Sum, first index: i in the sense of the original 
										//  implementation, second index: g, index counting the groups

#ifndef OVERRIDE_INNER_PROD
static spx_word32_t inner_prod(const spx_word16_t *x, const spx_word16_t *y, int len)
{

#ifdef WIN32
	spx_word32_t sum=0;
	//const spx_word16_t * xASM	= x;
	//const spx_word16_t * yASM   = y;
	len >>= 2;
	while(len--){
		spx_word32_t part=0;
		part = MAC16_16(part,*x++,*y++);	
		part = MAC16_16(part,*x++,*y++);
		part = MAC16_16(part,*x++,*y++);	
		part = MAC16_16(part,*x++,*y++);
      /* HINT: If you had a 40-bit accumulator, you could shift only at the end */
      sum = ADD32(sum,SHR32(part,6));
   }
   return sum;
#elif defined MIPSEL
#if REPLACED_BY_OPTIMIZATION	// Hier benutzt gcc selber schon den Accumulator
//#if 1
	spx_word32_t sum=0;
	const spx_word16_t * xASM	= x;
	const spx_word16_t * yASM   = y;
	len >>= 2;
	while(len--){
		spx_word32_t part=0;
		part = MAC16_16(part,*x++,*y++);	
		part = MAC16_16(part,*x++,*y++);
		part = MAC16_16(part,*x++,*y++);	
		part = MAC16_16(part,*x++,*y++);
		/* HINT: If you had a 40-bit accumulator, you could shift only at the end */
		sum = ADD32(sum,SHR32(part,6));
   }
   return sum;
#else
	spx_word32_t sum;
	const spx_word16_t * px = x;
	const spx_word16_t * py = y;
	spx_word16_t x0, x1, x2, x3;
	spx_word16_t y0, y1, y2, y3;
	unsigned int hi, lo;
 	len >>= 2;
	asm __volatile__("mthi $0");
	asm __volatile__("mtlo $0");
	WIN32ASSERT( !(len % 2) );

	while(len){
		x0	= px[0];	y0	= py[0];
		x1	= px[1];	y1	= py[1];
		asm __volatile__("madd %0, %1" :: "r" ((int)x0), "r" ((int)y0));
		len--;
		x2	= px[2];	y2	= py[2];
		asm __volatile__("madd %0, %1" :: "r" ((int)x1), "r" ((int)y1));
		x3	= px[3];	y3	= py[3];	
		asm __volatile__("madd %0, %1" :: "r" ((int)x2), "r" ((int)y2));
		px += 4;
		py += 4;
		asm __volatile__("madd %0, %1" :: "r" ((int)x3), "r" ((int)y3));
	}
	asm __volatile__("mflo %0" : "=r" (lo));
	asm __volatile__("mfhi %0" : "=r" (hi));
	sum = (spx_word32_t)( ( hi << 26 ) | ( lo >> 6 ) );	// 26 = 32 -6
	
	return sum;
#endif
#else
#error 0
#endif
}
#endif


#if REPLACED_BY_OPTIMIZATION
static void pitch_xcorr(const spx_word16_t *_x, const spx_word16_t *_y, spx_word32_t *corr, int len, int nb_pitch, char *stack)
{
	int i,j;
	for (i=0;i<nb_pitch;i+=4)
	{
		/* Compute correlation*/
		/*corr[nb_pitch-1-i]=inner_prod(x, _y+i, len);*/
		spx_word32_t sum1=0;
		spx_word32_t sum2=0;
		spx_word32_t sum3=0;
		spx_word32_t sum4=0;
		const spx_word16_t *y = _y+i;
		const spx_word16_t *x = _x;
		spx_word16_t y0, y1, y2, y3;
		/*y0=y[0];y1=y[1];y2=y[2];y3=y[3];*/
		y0=*y++;
		y1=*y++;
		y2=*y++;
		y3=*y++;
		for (j=0;j<len;j+=4)
		{
			spx_word32_t part1;
			spx_word32_t part2;
			spx_word32_t part3;
			spx_word32_t part4;
			part1 = MULT16_16(*x,y0);
			part2 = MULT16_16(*x,y1);
			part3 = MULT16_16(*x,y2);
			part4 = MULT16_16(*x,y3);
			x++;
			y0=*y++;
			part1 = MAC16_16(part1,*x,y1);
			part2 = MAC16_16(part2,*x,y2);
			part3 = MAC16_16(part3,*x,y3);
			part4 = MAC16_16(part4,*x,y0);
			x++;
			y1=*y++;
			part1 = MAC16_16(part1,*x,y2);
			part2 = MAC16_16(part2,*x,y3);
			part3 = MAC16_16(part3,*x,y0);
			part4 = MAC16_16(part4,*x,y1);
			x++;
			y2=*y++;
			part1 = MAC16_16(part1,*x,y3);
			part2 = MAC16_16(part2,*x,y0);
			part3 = MAC16_16(part3,*x,y1);
			part4 = MAC16_16(part4,*x,y2);
			x++;
			y3=*y++;
		        
			sum1 = ADD32(sum1,SHR32(part1,6));
			sum2 = ADD32(sum2,SHR32(part2,6));
			sum3 = ADD32(sum3,SHR32(part3,6));
			sum4 = ADD32(sum4,SHR32(part4,6));
		}
		corr[nb_pitch-1-i]=sum1;
		corr[nb_pitch-2-i]=sum2;
		corr[nb_pitch-3-i]=sum3;
		corr[nb_pitch-4-i]=sum4;
	}

}
#else
#ifdef WIN32
/*#if 1*/
static void pitch_xcorr(const spx_word16_t *_x, const spx_word16_t *_y, spx_word32_t *corr, int len, int nb_pitch, char *stack)
{
	int i,j;
	static unsigned cnt = 0;
	for (i=0;i<nb_pitch;i+=4)
	{
		/* Compute correlation*/
		/*corr[nb_pitch-1-i]=inner_prod(x, _y+i, len);*/
		spx_word32_t sum1=0;
		spx_word32_t sum2=0;
		spx_word32_t sum3=0;
		spx_word32_t sum4=0;
		const spx_word16_t *y = _y+i;
		spx_word16_t y0, y1, y2, y3, y4, y5, y6;
		y0=y[0];
		y1=y[1];
		y2=y[2];
		y3=y[3];


		for (j=0;j<len;j+=4)
		{
			spx_word32_t part1;
			spx_word32_t part2;
			spx_word32_t part3;
			spx_word32_t part4;

			y3=y[j + 3];
			part1 = MULT16_16(_x[j],y0);			
			part1 = MAC16_16(part1,_x[j + 1],y1);	
			part1 = MAC16_16(part1,_x[j + 2],y2);	
			part1 = MAC16_16(part1,_x[j + 3],y3);	
			y4=y[j + 4];

			part2 = MULT16_16(_x[j],y1);			
			part2 = MAC16_16(part2,_x[j + 1],y2);	
			part2 = MAC16_16(part2,_x[j + 2],y3);	
			part2 = MAC16_16(part2,_x[j + 3],y4);	

			y5=y[j + 5];

		 	part3 = MULT16_16(_x[j],y2);			
			part3 = MAC16_16(part3,_x[j + 1],y3);	
			part3 = MAC16_16(part3,_x[j + 2],y4);	
			part3 = MAC16_16(part3,_x[j + 3],y5);	

			y6=y[j + 6];

			part4 = MULT16_16(_x[j],y3);			
			part4 = MAC16_16(part4,_x[j + 1],y4);	
			part4 = MAC16_16(part4,_x[j + 2],y5);	
			part4 = MAC16_16(part4,_x[j + 3],y6);	

			y0 	= y4;
			y1 	= y5;
			y2	= y6;
			sum1 = ADD32(sum1,SHR32(part1,6));
			sum2 = ADD32(sum2,SHR32(part2,6));
			sum3 = ADD32(sum3,SHR32(part3,6));
			sum4 = ADD32(sum4,SHR32(part4,6));
		}
		corr[nb_pitch-1-i]=sum1;
		corr[nb_pitch-2-i]=sum2;
		corr[nb_pitch-3-i]=sum3;
		corr[nb_pitch-4-i]=sum4;
	}

}
#elif defined MIPSEL

static void pitch_xcorr(const spx_word16_t *_x, const spx_word16_t *_y, spx_word32_t *corr, int len, int nb_pitch, char *stack)
{
#if 0
	int i,j;
	for (i=0;i<nb_pitch;i+=4)	// 24
	{
		/* Compute correlation*/
		/*corr[nb_pitch-1-i]=inner_prod(x, _y+i, len);*/
		spx_word32_t sum1=0;
		spx_word32_t sum2=0;
		spx_word32_t sum3=0;
		spx_word32_t sum4=0;
		const spx_word16_t *y = _y+i;
		const spx_word16_t *x = _x;
		spx_word16_t y0, y1, y2, y3;
		spx_word16_t x0, x1, x2, x3;

		y0=y[0];y1=y[1];y2=y[2];y3=y[3];
		for (j=0;j<len;j+=4)	// 40
		{
			spx_word32_t part1;
			spx_word32_t part2;
			spx_word32_t part3;
			spx_word32_t part4;

			x0	= x[j	 ];
			x1	= x[j + 1];
			x2	= x[j + 2];
			x3	= x[j + 3];

	/*A*/	asm __volatile__ ( "mult %0, %1" :: "r" ((int)x0), "r" ((int)y0) );	
	/*A*/	asm __volatile__ ( "madd %0, %1" :: "r" ((int)x1), "r" ((int)y1) );	
	/*A*/	asm __volatile__ ( "madd %0, %1" :: "r" ((int)x2), "r" ((int)y2) );	
	/*A*/	asm __volatile__ ( "madd %0, %1" :: "r" ((int)x3), "r" ((int)y3) );	
	/*A*/	y0=y[j + 4];
	/*A*/	asm __volatile__ ( "mflo %0" : "=r" (part1) );
	/*A*/	sum1 += part1 >> 6;

	/*B*/	asm __volatile__ ( "mult %0, %1" :: "r" ((int)x0), "r" ((int)y1) );	
	/*B*/	asm __volatile__ ( "madd %0, %1" :: "r" ((int)x1), "r" ((int)y2) );	
	/*B*/	asm __volatile__ ( "madd %0, %1" :: "r" ((int)x2), "r" ((int)y3) );	
	/*B*/	asm __volatile__ ( "madd %0, %1" :: "r" ((int)x3), "r" ((int)y0) );	
			y1=y[j + 5];
	/*B*/	asm __volatile__ ( "mflo %0" : "=r" (part2) );
	/*B*/	sum2 += part2 >> 6;

	/*C*/	asm __volatile__ ( "mult %0, %1" :: "r" ((int)x0), "r" ((int)y2) );	
	/*C*/	asm __volatile__ ( "madd %0, %1" :: "r" ((int)x1), "r" ((int)y3) );	
	/*C*/	asm __volatile__ ( "madd %0, %1" :: "r" ((int)x2), "r" ((int)y0) );	
	/*C*/	asm __volatile__ ( "madd %0, %1" :: "r" ((int)x3), "r" ((int)y1) );	
			y2=y[j + 6];
	/*C*/	asm __volatile__ ( "mflo %0" : "=r" (part3) );
	/*C*/	sum3 += part3  >> 6;

	/*D*/	asm __volatile__ ( "mult %0, %1" :: "r" ((int)x0), "r" ((int)y3) );	
	/*D*/	asm __volatile__ ( "madd %0, %1" :: "r" ((int)x1), "r" ((int)y0) );	
	/*D*/	asm __volatile__ ( "madd %0, %1" :: "r" ((int)x2), "r" ((int)y1) );	
	/*D*/	asm __volatile__ ( "madd %0, %1" :: "r" ((int)x3), "r" ((int)y2) );	
			y3=y[j + 7];
	/*D*/	asm __volatile__ ( "mflo %0" : "=r" (part4) );
	/*D*/	sum4 += part4 >> 6;

		}
		corr[nb_pitch-1-i]=sum1;
		corr[nb_pitch-2-i]=sum2;
		corr[nb_pitch-3-i]=sum3;
		corr[nb_pitch-4-i]=sum4;
	}
#else
	int i,j, k;
	unsigned hi, lo;
	spx_word32_t *pCorr;
	const spx_word16_t *px;
	const spx_word16_t *py = _y + 1;
	int rx0, ry0, rx1, ry1;
	const int myZero = 0;


	pCorr = &corr[nb_pitch - 1] + 1;
	for (i=0;i<nb_pitch;i+=4)	// 24
	{
		/* Compute correlation*/
		/*corr[nb_pitch-1-i]=inner_prod(x, _y+i, len);*/
		for( k = 0; k < 4; k++ ){
			px = _x;
			py = _y + i + k;
			asm __volatile__ ( "mult %0, %1" :: "r" (myZero), "r" (myZero) );	
			//for (j=0;j<len;){
			for( j = len; j > 0; ){
/*A*/			asm __volatile__ ( "lh %0, %1(%2) ": "=r" (rx0): "i" (0 * sizeof(*px)), "r" (px) );
/*A*/			asm __volatile__ ( "lh %0, %1(%2) ": "=r" (ry0): "i" (0 * sizeof(*py)), "r" (py) );
/*B*/			asm __volatile__ ( "lh %0, %1(%2) ": "=r" (rx1): "i" (1 * sizeof(*px)), "r" (px) );
/*A*/			asm __volatile__ ( "madd %0, %1"   :: "r" (rx0), "r" (ry0) );	
/*B*/			asm __volatile__ ( "lh %0, %1(%2) ": "=r" (ry1): "i" (1 * sizeof(*py)), "r" (py) );
/*C*/			asm __volatile__ ( "lh %0, %1(%2) ": "=r" (rx0): "i" (2 * sizeof(*px)), "r" (px) );
/*B*/			asm __volatile__ ( "madd %0, %1"   :: "r" (rx1), "r" (ry1) );	
/*C*/			asm __volatile__ ( "lh %0, %1(%2) ": "=r" (ry0): "i" (2 * sizeof(*py)), "r" (py) );
/*D*/			asm __volatile__ ( "lh %0, %1(%2) ": "=r" (rx1): "i" (3 * sizeof(*px)), "r" (px) );
/*C*/			asm __volatile__ ( "madd %0, %1"   :: "r" (rx0), "r" (ry0) );	
/*D*/			asm __volatile__ ( "lh %0, %1(%2) ": "=r" (ry1): "i" (3 * sizeof(*py)), "r" (py) );

/*E*/			asm __volatile__ ( "lh %0, %1(%2) ": "=r" (rx0): "i" (4 * sizeof(*px)), "r" (px) );
/*D*/			asm __volatile__ ( "madd %0, %1"   :: "r" (rx1), "r" (ry1) );	
/*E*/			asm __volatile__ ( "lh %0, %1(%2) ": "=r" (ry0): "i" (4 * sizeof(*py)), "r" (py) );
/*F*/			asm __volatile__ ( "lh %0, %1(%2) ": "=r" (rx1): "i" (5 * sizeof(*px)), "r" (px) );
/*E*/			asm __volatile__ ( "madd %0, %1"   :: "r" (rx0), "r" (ry0) );	
/*F*/			asm __volatile__ ( "lh %0, %1(%2) ": "=r" (ry1): "i" (5 * sizeof(*py)), "r" (py) );
/*G*/			asm __volatile__ ( "lh %0, %1(%2) ": "=r" (rx0): "i" (6 * sizeof(*px)), "r" (px) );
/*F*/			asm __volatile__ ( "madd %0, %1"   :: "r" (rx1), "r" (ry1) );	
/*G*/			asm __volatile__ ( "lh %0, %1(%2) ": "=r" (ry0): "i" (6 * sizeof(*py)), "r" (py) );
				j  -= 8;
/*H*/			asm __volatile__ ( "lh %0, %1(%2) ": "=r" (rx1): "i" (7 * sizeof(*px)), "r" (px) );
/*G*/			asm __volatile__ ( "madd %0, %1"   :: "r" (rx0), "r" (ry0) );	
/*H*/			asm __volatile__ ( "lh %0, %1(%2) ": "=r" (ry1): "i" (7 * sizeof(*py)), "r" (py) );
				px += 8;
/*H*/			asm __volatile__ ( "madd %0, %1"   :: "r" (rx1), "r" (ry1) );	
				py += 8;
			}
			asm __volatile__ ( "mfhi %0" : "=r" (hi) );
			asm __volatile__ ( "mflo %0" : "=r" (lo) );
			pCorr--;
			*pCorr = (spx_word32_t)( hi << 26 | lo >> 6 );
		}
	}

#endif
}
#else
#endif
#endif

	#ifdef WIN32
	#pragma warning ( disable : 4100 )
		#endif
#if 0 // failed optimization attempt

/**/	#if DEACTIVATE_STATIC
/**/	static void pitch_xcorr(/*const*/ spx_word16_t *_x, /*const*/ spx_word16_t *_y, spx_word32_t *corr, int len, int nb_pitch, char *stack)
/**/	#else
/**/	void pitch_xcorr(/*const*/ spx_word16_t *_x, /*const*/ spx_word16_t *_y, spx_word32_t *corr, int len, int nb_pitch, char *stack)
/**/	#endif
/**/	{
/**/	//#if REPLACED_BY_OPTIMIZATION
/**/	#if 1
/**/		int i, k;
/**/		static unsigned cnt = 0;

/**/		//int *res;
/**/		//res	= calloc( nb_pitch, sizeof(int) ); 

/**/		for (i=0;i<nb_pitch;i++)
/**/		{
/**/			/* Compute correlation*/
/**/			corr[nb_pitch-1-i]=inner_prod(_x, _y + i, len);
/**/		}

/**/	#else

/**/		const int gLen = 4;					// group length
/**/		const int bpLen = 2 * gLen;			// bunch partition length
/**/		int nGroups;		
/**/		int bLen;							// bunch lenght
/**/		int nBunchPart;						// number of bunch partitions
/**/		int bpLenRest;						// number of elements in the last bunch partition
/**/		int g;								// index counting the groups
/**/		int l;								// index counting the bunch partitions	
/**/		int i;								// index counting the bunch elements inside a bunch partition
/**/											//  This is the difference i in the original code with an offset
/**/		int k;								// index couting the elements of x in a group

/**/	#if 0
/**/		int *res, *corrOrig, *comp;
/**/		static unsigned cnt	= 0;


/**/		WIN32ASSERT( nb_pitch < NBPITCH_MAX );

/**/		nGroups		= len / gLen;
/**/		bLen		= nb_pitch; 	
/**/		nBunchPart	= bLen / bpLen;
/**/		bpLenRest	= bLen % bpLen;

/**/		corrOrig	= calloc( bLen, sizeof(int) );

/**/		WIN32ASSERT( !(len % gLen) );
/**/		WIN32ASSERT( gLen == 4 );

/**/		res			= calloc( bLen, sizeof(int) ); 
/**/		for( i = 0; i < bLen; i++ ){
/**/			res[bLen - 1 - i] = 0;
/**/			for( k = 0; k < len; k++ )
/**/				res[bLen - 1 - i] += ( _x[k] * _y[k + i] ) >> 6; 
/**/			corr[nb_pitch-1-i]	= res[bLen - 1 - i];
/**/		}
/**/		for (i=0;i<nb_pitch;i++)
/**/		{
/**/			/* Compute correlation*/
/**/			corr[nb_pitch-1-i]=inner_prod(_x, _y + i, len);
/**/		}
/**/		for( g = 0; g < nGroups; g++ )
/**/		{
/**/			for( l = 0; l < nBunchPart; l++ )
/**/			{
/**/				for( i = 0; i < gLen; i++ )
/**/				{
/**/					itmSum[l * bpLen + i][g]	= 0;
/**/					for( k = 0; k < gLen; k++ )
/**/					{
/**/						itmSum[l * bpLen + i][g] += ( _x[g * gLen + k] * _y[g * gLen + k + l * bpLen + i] ) >> 6;
/**/					}
/**/				}
/**/				for( i = gLen; i < 2 * gLen; i++ )
/**/				{
/**/					itmSum[l * bpLen + i][g] = 0;
/**/					for( k = 0; k < gLen; k++ )
/**/					{
/**/						itmSum[l * bpLen + i][g] += ( _x[g * gLen + k] * _y[g * gLen + k + l * bpLen + i] ) >> 6;
/**/					}
/**/				} 
/**/			}
/**/			for( i = 0; i < bpLenRest; i++ )
/**/			{
/**/				itmSum[nBunchPart * bpLen + i][g] = 0;
/**/				for( k = 0; k < gLen; k++ )
/**/				{
/**/					itmSum[nBunchPart * bpLen + i][g] += ( _x[g * gLen + k] * _y[g * gLen + k + nBunchPart * bpLen + i] ) >> 6;
/**/				}
/**/			}
/**/		}

/**/		for( i = 0; i < bLen; i++ ){
/**/			comp[bLen - 1 - i] = 0;
/**/			for( g = 0; g < nGroups; g++ ){
/**/				comp[bLen - 1 - i] += itmSum[i][g];
/**/				//comp[bLen - 1 - i] += 0;
/**/			}
/**/			if( comp[bLen - 1 - i] != res[bLen - 1 - i] ){
/**/				printf( "" );
/**/			}
/**/			corr[bLen - 1 - i] = comp[bLen - 1 - i];
/**/		}

/**/	#else
/**/	#if CONTROL_PITCH_XCORR
/**/		int *corrOrig;
/**/		static unsigned cnt	= 0;
/**/	#endif

/**/		register spx_word16_t A, B, C, D;
/**/		register spx_word16_t y0, y1, y2, y3, y4, y5, y6, y7, y8, y9, y10;
/**/		unsigned hi, lo;


/**/		WIN32ASSERT( nb_pitch < NBPITCH_MAX );

/**/		nGroups		= len >> 2;
/**/		bLen		= nb_pitch; 	
/**/		//nBunchPart	= bLen / bpLen;
/**/		nBunchPart	= bLen >> 3;
/**/		bpLenRest	= bLen & 7;


/**/		WIN32ASSERT( !(len % gLen) );
/**/		WIN32ASSERT( gLen == 4 );

/**/	#if CONTROL_PITCH_XCORR
/**/		corrOrig	= calloc( bLen, sizeof(int) );
/**/		for (i=0;i<nb_pitch;i++){
/**/			/* Compute correlation*/
/**/			corrOrig[nb_pitch-1-i]=inner_prod(_x, _y + i, len);
/**/		}
/**/	#endif

/**/		for( g = 0; g < nGroups; g++ )
/**/		//for( g = 1234; g < nGroups; g++ )
/**/		{
/**/			A 	= _x[g * gLen] ;
/**/			//A 	= _x[g * gLen] + 1234;
/**/			B 	= _x[g * gLen + 1];
/**/			C 	= _x[g * gLen + 2];
/**/			D 	= _x[g * gLen + 3];

/**/			y0	= _y[g * gLen    ];
/**/			y1	= _y[g * gLen + 1];
/**/			y2	= _y[g * gLen + 2];


/**/			for( l = 0; l < nBunchPart; l++ )
/**/			{
/**/	#ifdef WIN32
/**/				y0	= y8;	//y0	= _y[g * gLen     + l * bpLen];
/**/				y1	= y9;	//y1	= _y[g * gLen + 1 + l * bpLen];
/**/				y2	= y10;	//y2	= _y[g * gLen + 2 + l * bpLen];
/**/				y3	= _y[g * gLen + 3 + l * bpLen];
/**/				y4	= _y[g * gLen + 4 + l * bpLen];
/**/				y5	= _y[g * gLen + 5 + l * bpLen];
/**/				y6	= _y[g * gLen + 6 + l * bpLen];
/**/				y7	= _y[g * gLen + 7 + l * bpLen];
/**/				y8	= _y[g * gLen + 8 + l * bpLen];
/**/				y9	= _y[g * gLen + 9 + l * bpLen];
/**/				y10	= _y[g * gLen + 10+ l * bpLen];
/**/				itmSum[l * bpLen + 0][g]	= ( A * y0 + B * y1 + C * y2 + D * y3 ) >> 6 ;
/**/				itmSum[l * bpLen + 1][g]	= ( A * y1 + B * y2 + C * y3 + D * y4 ) >> 6 ;
/**/				itmSum[l * bpLen + 2][g]	= ( A * y2 + B * y3 + C * y4 + D * y5 ) >> 6 ;
/**/				itmSum[l * bpLen + 3][g]	= ( A * y3 + B * y4 + C * y5 + D * y6 ) >> 6 ;
/**/				itmSum[l * bpLen + 4][g]	= ( A * y4 + B * y5 + C * y6 + D * y7 ) >> 6 ;
/**/				itmSum[l * bpLen + 5][g]	= ( A * y5 + B * y6 + C * y7 + D * y8 ) >> 6 ;
/**/				itmSum[l * bpLen + 6][g]	= ( A * y6 + B * y7 + C * y8 + D * y9 ) >> 6 ;
/**/				itmSum[l * bpLen + 7][g]	= ( A * y7 + B * y8 + C * y9 + D * y10) >> 6 ;
/**/	#elif defined MIPSEL
/**/				{
/**/					//itmSum[l * bpLen + 0][g]	= ( A * y0 + B * y1 + C * y2 + D * y3 ) >> 6 ;
/**/					//y0	= y8;	//y0	= _y[g * gLen     + l * bpLen];
/**/					//y1	= y9;	//y1	= _y[g * gLen + 1 + l * bpLen];
/**/					//y2	= y10;	//y2	= _y[g * gLen + 2 + l * bpLen];
/**/					y3	= _y[g * gLen + 3 + l * bpLen];
/**/					y4	= _y[g * gLen + 4 + l * bpLen];
/**/					y5	= _y[g * gLen + 5 + l * bpLen];
/**/					y6	= _y[g * gLen + 6 + l * bpLen];
/**/					y7	= _y[g * gLen + 7 + l * bpLen];
/**/					//y8	= _y[g * gLen + 8 + l * bpLen];
/**/					//y9	= _y[g * gLen + 9 + l * bpLen];
/**/					//y10	= _y[g * gLen + 10+ l * bpLen];
/**/			/*A*/	asm __volatile__ ( "mult %0, %1" :: "r" (A), "r" (y0) );
/**/			/*A*/	asm __volatile__ ( "madd %0, %1" :: "r" (B), "r" (y1) );
/**/			/*A*/	asm __volatile__ ( "madd %0, %1" :: "r" (C), "r" (y2) );
/**/			/*A*/	asm __volatile__ ( "madd %0, %1" :: "r" (D), "r" (y3) );
/**/			/*A*/	asm __volatile__ ( "mflo %0"	 : "=r" (lo) );
/**/			/*B*/	asm __volatile__ ( "mult %0, %1" :: "r" (A), "r" (y1) );
/**/			/*B*/	asm __volatile__ ( "madd %0, %1" :: "r" (B), "r" (y2) );
/**/			/*B*/	asm __volatile__ ( "madd %0, %1" :: "r" (C), "r" (y3) );
/**/			/*A*/	itmSum[l * bpLen + 0][g] = lo /*>> 6*/;

/**/			/*B*/	//itmSum[l * bpLen + 1][g]	= ( A * y1 + B * y2 + C * y3 + D * y4 ) >> 6 ;
/**/			/*B*/	asm __volatile__ ( "madd %0, %1" :: "r" (D), "r" (y4) );
/**/			/*B*/	asm __volatile__ ( "mflo %0"	 : "=r" (lo) );
/**/			/*C*/	asm __volatile__ ( "mult %0, %1" :: "r" (A), "r" (y2) );
/**/			/*C*/	asm __volatile__ ( "madd %0, %1" :: "r" (B), "r" (y3) );
/**/			/*C*/	asm __volatile__ ( "madd %0, %1" :: "r" (C), "r" (y4) );
/**/			/*B*/	itmSum[l * bpLen + 1][g] = lo /*>> 6*/;

/**/					y0	= _y[g * gLen + 8 + l * bpLen];
/**/					y1	= _y[g * gLen + 9 + l * bpLen];
/**/					y2	= _y[g * gLen + 10+ l * bpLen];

/**/			/*C*/	//itmSum[l * bpLen + 2][g]	= ( A * y2 + B * y3 + C * y4 + D * y5 ) >> 6 ;
/**/			/*C*/	asm __volatile__ ( "madd %0, %1" :: "r" (D), "r" (y5) );
/**/			/*C*/	asm __volatile__ ( "mflo %0"	 : "=r" (lo) );
/**/			/*D*/	asm __volatile__ ( "mult %0, %1" :: "r" (A), "r" (y3) );
/**/			/*D*/	asm __volatile__ ( "madd %0, %1" :: "r" (B), "r" (y4) );
/**/			/*D*/	asm __volatile__ ( "madd %0, %1" :: "r" (C), "r" (y5) );
/**/			/*C*/	itmSum[l * bpLen + 2][g] = lo /*>> 6*/;

/**/			/*D*/	//itmSum[l * bpLen + 3][g]	= ( A * y3 + B * y4 + C * y5 + D * y6 ) >> 6 ;
/**/			/*D*/	asm __volatile__ ( "madd %0, %1" :: "r" (D), "r" (y6) );
/**/			/*D*/	asm __volatile__ ( "mflo %0"	 : "=r" (lo) );
/**/			/*E*/	asm __volatile__ ( "mult %0, %1" :: "r" (A), "r" (y4) );
/**/			/*E*/	asm __volatile__ ( "madd %0, %1" :: "r" (B), "r" (y5) );
/**/			/*E*/	asm __volatile__ ( "madd %0, %1" :: "r" (C), "r" (y6) );
/**/			/*D*/	itmSum[l * bpLen + 3][g] = lo /*>> 6*/;

/**/			/*E*/	//itmSum[l * bpLen + 4][g]	= ( A * y4 + B * y5 + C * y6 + D * y7 ) >> 6 ;
/**/			/*E*/	asm __volatile__ ( "madd %0, %1" :: "r" (D), "r" (y7) );
/**/			/*E*/	asm __volatile__ ( "mflo %0"	 : "=r" (lo) );
/**/			/*F*/	asm __volatile__ ( "mult %0, %1" :: "r" (A), "r" (y5) );
/**/			/*F*/	asm __volatile__ ( "madd %0, %1" :: "r" (B), "r" (y6) );
/**/			/*F*/	asm __volatile__ ( "madd %0, %1" :: "r" (C), "r" (y7) );
/**/			/*E*/	itmSum[l * bpLen + 4][g] = lo /*>> 6*/;

/**/			/*F*/	//itmSum[l * bpLen + 5][g]	= ( A * y5 + B * y6 + C * y7 + D * y0 ) >> 6 ;
/**/			/*F*/	asm __volatile__ ( "madd %0, %1" :: "r" (D), "r" (y0) );
/**/			/*F*/	asm __volatile__ ( "mflo %0"	 : "=r" (lo) );
/**/			/*G*/	asm __volatile__ ( "mult %0, %1" :: "r" (A), "r" (y6) );
/**/			/*G*/	asm __volatile__ ( "madd %0, %1" :: "r" (B), "r" (y7) );
/**/			/*G*/	asm __volatile__ ( "madd %0, %1" :: "r" (C), "r" (y0) );
/**/			/*F*/	itmSum[l * bpLen + 5][g] = lo /*>> 6*/;

/**/			/*G*/	//itmSum[l * bpLen + 6][g]	= ( A * y6 + B * y7 + C * y0 + D * y1 ) >> 6 ;
/**/			/*G*/	asm __volatile__ ( "madd %0, %1" :: "r" (D), "r" (y1) );
/**/			/*G*/	asm __volatile__ ( "mflo %0"	 : "=r" (lo) );
/**/			/*H*/	asm __volatile__ ( "mult %0, %1" :: "r" (A), "r" (y7) );
/**/			/*H*/	asm __volatile__ ( "madd %0, %1" :: "r" (B), "r" (y0) );
/**/			/*H*/	asm __volatile__ ( "madd %0, %1" :: "r" (C), "r" (y1) );
/**/			/*G*/	itmSum[l * bpLen + 6][g] = lo /*>> 6*/;

/**/			/*H*/	//itmSum[l * bpLen + 7][g]	= ( A * y7 + B * y0 + C * y1 + D * y2) >> 6 ;
/**/			/*H*/	asm __volatile__ ( "madd %0, %1" :: "r" (D), "r" (y2) );
/**/			/*H*/	asm __volatile__ ( "mflo %0"	 : "=r" (lo) );
/**/			/*H*/	itmSum[l * bpLen + 7][g] = lo /*>> 6*/;
/**/				}

/**/	#else
/**/	#endif
/**/			}
/**/			for( i = 0; i < bpLenRest; i++ )
/**/			{
/**/				itmSum[nBunchPart * bpLen + i][g] = 0;
/**/				for( k = 0; k < gLen; k++ )
/**/				{
/**/					itmSum[nBunchPart * bpLen + i][g] += ( _x[g * gLen + k] * _y[g * gLen + k + nBunchPart * bpLen + i] ) >> 6;
/**/				}
/**/			} 
/**/		}
/**/		for( i = 0; i < bLen; i++ ){
/**/			const short one = 1;
/**/	#if CONTROL_PITCH_XCORR
/**/			const int thresh = 0;
/**/	#endif
/**/	#ifdef WIN32
/**/			corr[bLen - 1 - i] = 0;
/**/			for( g = 0; g < nGroups; g++ )
/**/				corr[bLen - 1 - i] += itmSum[i][g];
/**/	#elif defined MIPSEL
/**/			{
/**/				asm __volatile__ ( "mult %0, %1" :: "r" (itmSum[i][0]), "r" (one) );
/**/				for( g = 1; g < nGroups; g++ ){ 
/**/					asm __volatile__ ( "madd %0, %1" :: "r" (itmSum[i][g]), "r" (one) );
/**/				}
/**/				//asm __volatile__ ( "mflo %0" : "=r" (corr[bLen - 1 - i]) );
/**/				asm __volatile__ ( "mflo %0" : "=r" (lo) );
/**/				asm __volatile__ ( "mfhi %0" : "=r" (hi) );
/**/				corr[bLen - 1 - i]	= (int)( ( hi << 26 ) | (lo >> 6 ) );

/**/			} 
/**/	#else
/**/	#endif
/**/	#if CONTROL_PITCH_XCORR
/**/			cnt++;
/**/			if( corrOrig[bLen - 1 - i] - corr[bLen - 1 - i] < -thresh ||
/**/				corrOrig[bLen - 1 - i] - corr[bLen - 1 - i] > thresh ){
/**/				printf( "cnt %d corrOrig[bLen - 1 - i]\t0x%08x \n", cnt, corrOrig[bLen - 1 - i] );
/**/				printf( "cnt %d corr[bLen - 1 - i]\t0x%08x \n", cnt, corr[bLen - 1 - i] );
/**/				printf( "\n" );
/**/			}
/**/	#endif
/**/		}

/**/	#endif

/**/	#if CONTROL_PITCH_XCORR
/**/		free( corrOrig );
/**/	#endif

/**/	#endif
/**/	}
/**/	#ifdef WIN32
/**/	#pragma warning ( default : 4100 )
/**/	#endif

#endif

#ifndef OVERRIDE_COMPUTE_PITCH_ERROR
static /*__inline*/  spx_word32_t compute_pitch_error(spx_word32_t *C, spx_word16_t *g, spx_word16_t pitch_control)
{
#ifdef WIN32
   spx_word32_t sum = 0;
   sum = ADD32(sum,MULT16_32_Q15(MULT16_16_16(g[0],pitch_control),C[0]));
   sum = ADD32(sum,MULT16_32_Q15(MULT16_16_16(g[1],pitch_control),C[1]));
   sum = ADD32(sum,MULT16_32_Q15(MULT16_16_16(g[2],pitch_control),C[2]));
   sum = SUB32(sum,MULT16_32_Q15(MULT16_16_16(g[0],g[1]),C[3]));
   sum = SUB32(sum,MULT16_32_Q15(MULT16_16_16(g[2],g[1]),C[4]));
   sum = SUB32(sum,MULT16_32_Q15(MULT16_16_16(g[2],g[0]),C[5]));
   sum = SUB32(sum,MULT16_32_Q15(MULT16_16_16(g[0],g[0]),C[6]));
   sum = SUB32(sum,MULT16_32_Q15(MULT16_16_16(g[1],g[1]),C[7]));
   sum = SUB32(sum,MULT16_32_Q15(MULT16_16_16(g[2],g[2]),C[8]));
#elif defined MIPSEL
#if REPLACED_BY_OPTIMIZATION
	spx_word32_t sum = 0;
	sum = ADD32(sum,MULT16_32_Q15(MULT16_16_16(g[0],pitch_control),C[0]));
	sum = ADD32(sum,MULT16_32_Q15(MULT16_16_16(g[1],pitch_control),C[1]));
	sum = ADD32(sum,MULT16_32_Q15(MULT16_16_16(g[2],pitch_control),C[2]));
	sum = SUB32(sum,MULT16_32_Q15(MULT16_16_16(g[0],g[1]),C[3]));
	sum = SUB32(sum,MULT16_32_Q15(MULT16_16_16(g[2],g[1]),C[4]));
	sum = SUB32(sum,MULT16_32_Q15(MULT16_16_16(g[2],g[0]),C[5]));
	sum = SUB32(sum,MULT16_32_Q15(MULT16_16_16(g[0],g[0]),C[6]));
	sum = SUB32(sum,MULT16_32_Q15(MULT16_16_16(g[1],g[1]),C[7]));
	sum = SUB32(sum,MULT16_32_Q15(MULT16_16_16(g[2],g[2]),C[8]));
#else
	spx_word32_t sum;
	register int prod1, prod2, prod3, prod4, prod5, prod6, prod7, prod8, prod9;
	unsigned hi, lo;

	prod1	= g[0] * pitch_control;
	prod2	= g[1] * pitch_control;
	prod3	= g[2] * pitch_control;
	prod4	= g[0] * g[1];
	prod5	= g[2] * g[1];
	prod6	= g[2] * g[0];
	prod7	= g[0] * g[0];
	prod8	= g[1] * g[1];
	prod9	= g[2] * g[2];

	asm __volatile__ ( "mult %0, %1" :: "r" ( prod1 ), "r" (C[0]) );
	asm __volatile__ ( "madd %0, %1" :: "r" ( prod2 ), "r" (C[1]) );
	asm __volatile__ ( "madd %0, %1" :: "r" ( prod3 ), "r" (C[2]) );
	asm __volatile__ ( "msub %0, %1" :: "r" ( prod4 ), "r" (C[3]) );
	asm __volatile__ ( "msub %0, %1" :: "r" ( prod5 ), "r" (C[4]) );
	asm __volatile__ ( "msub %0, %1" :: "r" ( prod6 ), "r" (C[5]) );
	asm __volatile__ ( "msub %0, %1" :: "r" ( prod7 ), "r" (C[6]) );
	asm __volatile__ ( "msub %0, %1" :: "r" ( prod8 ), "r" (C[7]) );
	asm __volatile__ ( "msub %0, %1" :: "r" ( prod9 ), "r" (C[8]) );
	asm __volatile__ ( "mfhi %0" : "=r" (hi) );
	asm __volatile__ ( "mflo %0" : "=r" (lo) );

	sum	= (int)( hi << 17 | lo >> 15 );
#endif
#endif
   return sum;
}
#endif

void open_loop_nbest_pitch(spx_sig_t *sw, int start, int end, int len, int *pitch, spx_word16_t *gain, int N, char *stack)
{
   register int i,j,k;
   VARDECL(spx_word32_t *best_score);
   spx_word32_t e0;
   VARDECL(spx_word32_t *corr);
   VARDECL(spx_word32_t *energy);
   VARDECL(spx_word32_t *score);
#ifdef FIXED_POINT
   VARDECL(spx_word16_t *swn2);
#endif
   spx_word16_t *swn;

   ALLOC(best_score, N, spx_word32_t);
   ALLOC(corr, end-start+1, spx_word32_t);
   ALLOC(energy, end-start+2, spx_word32_t);
   ALLOC(score, end-start+1, spx_word32_t);

#ifdef FIXED_POINT
   ALLOC(swn2, end+len, spx_word16_t);
   normalize16(sw-end, swn2, 16384, end+len);
   swn = swn2 + end;
#else
   swn = sw;
#endif

   for (i=0;i<N;i++)
   {
        best_score[i]=-1;
        pitch[i]=start;
   }


   energy[0]=inner_prod(swn-start, swn-start, len);
   e0=inner_prod(swn, swn, len);
	
	for (i=start;i<=end;i++)
	{ 
      /* Update energy for next pitch*/
		energy[i-start+1] = SUB32(
								ADD32(	energy[i-start],
										SHR32(MULT16_16(swn[-i-1],swn[-i-1]),6)), 
								SHR32(MULT16_16(swn[-i+len-1],swn[-i+len-1]),6));
	}

   pitch_xcorr(swn, swn-end, corr, len, end-start+1, stack);

#ifdef FIXED_POINT
   {
      VARDECL(spx_word16_t *corr16);
      VARDECL(spx_word16_t *ener16);
      ALLOC(corr16, end-start+1, spx_word16_t);
      ALLOC(ener16, end-start+1, spx_word16_t);
      normalize16(corr, corr16, 16384, end-start+1);
      normalize16(energy, ener16, 16384, end-start+1);

      for (i=start;i<=end;i++)
      {
         spx_word16_t g;
         spx_word32_t tmp;
         tmp = corr16[i-start];
         if (tmp>0)
         {
            if (SHR16(corr16[i-start],4)>ener16[i-start])
               tmp = SHL32(EXTEND32(ener16[i-start]),14);
            else if (-SHR16(corr16[i-start],4)>ener16[i-start])
               tmp = -SHL32(EXTEND32(ener16[i-start]),14);
            else
               tmp = SHL32(tmp,10);
            g = DIV32_16(tmp, 8+ener16[i-start]);
            score[i-start] = MULT16_16(corr16[i-start],g);
         } else
         {
            score[i-start] = 1;
         }
      }
   }
#else
   for (i=start;i<=end;i++)
   {
      float g = corr[i-start]/(1+energy[i-start]);
      if (g>16)
         g = 16;
      else if (g<-16)
         g = -16;
      score[i-start] = g*corr[i-start];
   }
#endif

   /* Extract best scores */
   for (i=start;i<=end;i++)
   {
      if (score[i-start]>best_score[N-1])
      {
         for (j=0;j<N;j++)
         {
            if (score[i-start] > best_score[j])
            {
               for (k=N-1;k>j;k--)
               {
                  best_score[k]=best_score[k-1];
                  pitch[k]=pitch[k-1];
               }
               best_score[j]=score[i-start];
               pitch[j]=i;
               break;
            }
         }
      }
   }

   /* Compute open-loop gain */
   if (gain)
   {
       for (j=0;j<N;j++)
       {
          spx_word16_t g;
          i=pitch[j];
          g = (spx_word16_t)DIV32(corr[i-start], 10+SHR32(MULT16_16(spx_sqrt(e0),spx_sqrt(energy[i-start])),6));
          /* FIXME: g = max(g,corr/energy) */
                   if (g<0)
                   g = 0;
             gain[j]=g;
       }
   }
}

#ifdef WIN32
#pragma warning ( disable : 4100 )
#endif
/** Finds the best quantized 3-tap pitch predictor by analysis by synthesis */
static spx_word64_t pitch_gain_search_3tap(
	const spx_sig_t target[],       /* Target vector */
	const spx_coef_t ak[],          /* LPCs for this subframe */
	const spx_coef_t awk1[],        /* Weighted LPCs #1 for this subframe */
	const spx_coef_t awk2[],        /* Weighted LPCs #2 for this subframe */
	spx_sig_t exc[],                /* Excitation */
	const void *par,
	int   pitch,                    /* Pitch value */
	int   p,                        /* Number of LPC coeffs */
	int   nsf,                      /* Number of samples in subframe */
	SpeexBits *bits,
	char *stack,
	const spx_sig_t *exc2,
	const spx_word16_t *r,
	spx_sig_t *new_target,
	int  *cdbk_index,
	int cdbk_offset,
	int plc_tuning
)
{
   int i,j;
   VARDECL(spx_sig_t *tmp1);
   VARDECL(spx_sig_t *tmp2);
   spx_sig_t *x[3];
   spx_sig_t *e[3];
   spx_word32_t corr[3];
   spx_word32_t A[3][3];
   int   gain_cdbk_size;
   const signed char *gain_cdbk;
   spx_word16_t gain[3];
   spx_word64_t err;

   const ltp_params *params;

   params = (const ltp_params*) par;
   gain_cdbk_size = 1<<params->gain_bits;
   gain_cdbk = params->gain_cdbk + 3*gain_cdbk_size*cdbk_offset;
   ALLOC(tmp1, 3*nsf, spx_sig_t);
   ALLOC(tmp2, 3*nsf, spx_sig_t);

   x[0]=tmp1;
   x[1]=tmp1+nsf;
   x[2]=tmp1+2*nsf;
   
   e[0]=tmp2;
   e[1]=tmp2+nsf;
   e[2]=tmp2+2*nsf;
   for (i=2;i>=0;i--)
   {
      int pp=pitch+1-i;
#if REPLACED_BY_OPTIMIZATION
//#if 1
      for (j=0;j<nsf;j++){
         if (j - pp<0)
            e[i][j]=exc2[j - pp];
         else if (j - pp - pitch<0)
            e[i][j]=exc2[j - pp - pitch];
         else
            e[i][j]=0;
      }
#else
	  // memset 0 hat nichts bebracht
		spx_sig_t *			pE		= &e[i][0];
		const spx_sig_t *	pEpp	= &exc2[-pp];
		const spx_sig_t *	pEppPi	= &exc2[-pp - pitch];
		WIN32ASSERT( !(nsf % 10) ); 
		for (j=0;j<nsf;) {
			// hier bringt unroll nichts
			if (j - pp<0) *pE++ = *pEpp;else if (j - pp - pitch<0)	*pE++ = *pEppPi; else *pE++ = 0; j++; pEpp++; pEppPi++;
		}
#endif

#if REPLACED_BY_OPTIMIZATION
//#if 1
      if (i==2)
         syn_percep_zero(e[i], ak, awk1, awk2, x[i], nsf, p, stack);
      else {
         for (j=0;j<nsf-1;j++)
            x[i][j + 1]=x[i + 1][j];
         x[i][0]=0;
         for (j=0;j<nsf;j++)
         {
            x[i][j]=ADD32(x[i][j],SHL32(MULT16_32_Q15(r[j], e[i][0]),1));
         }
	  }
#else
		if (i==2)
			syn_percep_zero(e[i], ak, awk1, awk2, x[i], nsf, p, stack);
		else {
			spx_sig_t * pX01	= &x[i][1];
			spx_sig_t * pX10	= &x[i+1][0];
			
			// unroll bringt hier nichts
			for (j=0;j<nsf-1;j++){
				*pX01++ = *pX10++;		
			}
			x[i][0]=0;
			{
				const spx_sig_t 		e0_14	= e[i][0] & 0x00007fff;
				const spx_sig_t 		e15_31	= SHR(e[i][0],15);
				spx_sig_t *				pX		= &x[i][0];
				const spx_word16_t *	pR		= r;
					//*pX = ADD32(*pX,SHL32( MULT16_32Q15_MODIFIED(r[j], e15_31, e0_14 ) ,1));
				for (j=0;j<nsf;){
					*pX = ADD32(*pX,SHL32( MULT16_32Q15_MODIFIED(*pR, e15_31, e0_14 ) ,1)); pX++; pR++;
					*pX = ADD32(*pX,SHL32( MULT16_32Q15_MODIFIED(*pR, e15_31, e0_14 ) ,1)); pX++; pR++;
					*pX = ADD32(*pX,SHL32( MULT16_32Q15_MODIFIED(*pR, e15_31, e0_14 ) ,1)); pX++; pR++;
					*pX = ADD32(*pX,SHL32( MULT16_32Q15_MODIFIED(*pR, e15_31, e0_14 ) ,1)); pX++; pR++;
					j += 4;
				}
			}
		}
#endif
   }

#ifdef FIXED_POINT
   {
      /* If using fixed-point, we need to normalize the signals first */
      spx_word16_t *y[3];
      VARDECL(spx_word16_t *ytmp);
      VARDECL(spx_word16_t *t);

      spx_sig_t max_val=1;
      int sig_shift;
      
      ALLOC(ytmp, 3*nsf, spx_word16_t);
#if 0
      ALLOC(y[0], nsf, spx_word16_t);
      ALLOC(y[1], nsf, spx_word16_t);
      ALLOC(y[2], nsf, spx_word16_t);
#else
      y[0] = ytmp;
      y[1] = ytmp+nsf;
      y[2] = ytmp+2*nsf;
#endif
      ALLOC(t, nsf, spx_word16_t);

#if REPLACED_BY_OPTIMIZATION
//#if 1
	  for (j=0;j<3;j++){
		  for (i=0;i<nsf;i++){
			  spx_sig_t tmp = x[j][i];
			  if (tmp<0)
				  tmp = -tmp;
			  if (tmp > max_val)
				  max_val = tmp;
		  }
	  }
	  for (i=0;i<nsf;i++){
		  spx_sig_t tmp = target[i];
		  if (tmp<0)
			  tmp = -tmp;
		  if (tmp > max_val)
			  max_val = tmp;
	  }
#else
		//StartContinueStopWatch( &bits->stopWatch );
		WIN32ASSERT( !(nsf % 10) ); 
		for (j=0;j<3;j++){
			const spx_sig_t * pX	= &(x[j][0]);
			spx_sig_t tmp;
#ifdef MIPSEL
			for (i=0;i<nsf;){
				asm __volatile__ ( "lw %0, %1(%2)": "=r" (tmp): "i" (0 * sizeof(tmp)), "r" ( pX)  );
				if (tmp<0)			tmp		= -tmp; if (tmp > max_val)	max_val = tmp;
				asm __volatile__ ( "lw %0, %1(%2)": "=r" (tmp): "i" (1 * sizeof(tmp)), "r" ( pX)  );
				if (tmp<0)			tmp		= -tmp; if (tmp > max_val)	max_val = tmp;
				asm __volatile__ ( "lw %0, %1(%2)": "=r" (tmp): "i" (2 * sizeof(tmp)), "r" ( pX)  );
				if (tmp<0)			tmp		= -tmp; if (tmp > max_val)	max_val = tmp;
				asm __volatile__ ( "lw %0, %1(%2)": "=r" (tmp): "i" (3 * sizeof(tmp)), "r" ( pX)  );
				if (tmp<0)			tmp		= -tmp; if (tmp > max_val)	max_val = tmp;
				asm __volatile__ ( "lw %0, %1(%2)": "=r" (tmp): "i" (4 * sizeof(tmp)), "r" ( pX)  );
				if (tmp<0)			tmp		= -tmp; if (tmp > max_val)	max_val = tmp;
				asm __volatile__ ( "lw %0, %1(%2)": "=r" (tmp): "i" (5 * sizeof(tmp)), "r" ( pX)  );
				if (tmp<0)			tmp		= -tmp; if (tmp > max_val)	max_val = tmp;
				asm __volatile__ ( "lw %0, %1(%2)": "=r" (tmp): "i" (6 * sizeof(tmp)), "r" ( pX)  );
				if (tmp<0)			tmp		= -tmp; if (tmp > max_val)	max_val = tmp;
				asm __volatile__ ( "lw %0, %1(%2)": "=r" (tmp): "i" (7 * sizeof(tmp)), "r" ( pX)  );
				if (tmp<0)			tmp		= -tmp; if (tmp > max_val)	max_val = tmp;
				i += 8;
				pX += 8;
			}
#else
			for (i=0;i<nsf;i++){
				tmp = *(pX++); 
				if (tmp<0) 
					tmp = -tmp; 
				if (tmp > max_val) 
					max_val = tmp;
			}
#endif
		}
		{
		// Einfache Schleife für target
		// 1) Mit pos. und neg. Maximum hat keinen Performance-Gewinn gebracht (siehe Source Safe).
		// 2) Absolutwertberechnung nur mit Bitoperationen hat nichts bebracht. 
		// 3) if (tmp > max_val)max_val = tmp;else if (-tmp > max_val) max_val = -tmp;
		//		hat nichts bebracht
		// 4) Schleifenabrollen hat innerhalb der Testschleife (10000) nichts bebracht. 
			const spx_sig_t * pT= &target[0];
			spx_sig_t tmp;
			WIN32ASSERT( !(nsf % 10) ); 
#ifdef MIPSEL
//#if 0
			for (i=0;i<nsf;){
				asm __volatile__ ( "lw %0, %1(%2)": "=r" (tmp): "i" (0 * sizeof(*pT)), "r" (pT)  );
				if(tmp<0) tmp = -tmp; if (tmp > max_val)	max_val = tmp;
				asm __volatile__ ( "lw %0, %1(%2)": "=r" (tmp): "i" (1 * sizeof(*pT)), "r" (pT)  );
				if (tmp<0) tmp = -tmp; if (tmp > max_val)	max_val = tmp;
				asm __volatile__ ( "lw %0, %1(%2)": "=r" (tmp): "i" (2 * sizeof(*pT)), "r" (pT)  );
				if (tmp<0) tmp = -tmp; if (tmp > max_val)	max_val = tmp;
				asm __volatile__ ( "lw %0, %1(%2)": "=r" (tmp): "i" (3 * sizeof(*pT)), "r" (pT)  );
				if (tmp<0) tmp = -tmp; if (tmp > max_val)	max_val = tmp;
				asm __volatile__ ( "lw %0, %1(%2)": "=r" (tmp): "i" (4 * sizeof(*pT)), "r" (pT)  );
				if (tmp<0) tmp = -tmp; if (tmp > max_val)	max_val = tmp;
				asm __volatile__ ( "lw %0, %1(%2)": "=r" (tmp): "i" (5 * sizeof(*pT)), "r" (pT)  );
				if (tmp<0) tmp = -tmp; if (tmp > max_val)	max_val = tmp;
				asm __volatile__ ( "lw %0, %1(%2)": "=r" (tmp): "i" (6 * sizeof(*pT)), "r" (pT)  );
				if (tmp<0) tmp = -tmp; if (tmp > max_val)	max_val = tmp;
				asm __volatile__ ( "lw %0, %1(%2)": "=r" (tmp): "i" (7 * sizeof(*pT)), "r" (pT)  );
				if (tmp<0) tmp = -tmp; if (tmp > max_val)	max_val = tmp;
				asm __volatile__ ( "lw %0, %1(%2)": "=r" (tmp): "i" (8 * sizeof(*pT)), "r" (pT)  );
				if (tmp<0) tmp = -tmp; if (tmp > max_val)	max_val = tmp;
				asm __volatile__ ( "lw %0, %1(%2)": "=r" (tmp): "i" (9 * sizeof(*pT)), "r" (pT)  );
				if (tmp<0) tmp = -tmp; if (tmp > max_val)	max_val = tmp;
				i  += 10;
				pT += 10;
			}
#else
			for (i=0;i<nsf;){
				tmp = *(pT++); if (tmp<0) tmp = -tmp; if (tmp > max_val)	max_val = tmp;
				tmp = *(pT++); if (tmp<0) tmp = -tmp; if (tmp > max_val)	max_val = tmp;
				tmp = *(pT++); if (tmp<0) tmp = -tmp; if (tmp > max_val)	max_val = tmp;
				tmp = *(pT++); if (tmp<0) tmp = -tmp; if (tmp > max_val)	max_val = tmp;
				tmp = *(pT++); if (tmp<0) tmp = -tmp; if (tmp > max_val)	max_val = tmp;
				tmp = *(pT++); if (tmp<0) tmp = -tmp; if (tmp > max_val)	max_val = tmp;
				tmp = *(pT++); if (tmp<0) tmp = -tmp; if (tmp > max_val)	max_val = tmp;
				tmp = *(pT++); if (tmp<0) tmp = -tmp; if (tmp > max_val)	max_val = tmp;
				tmp = *(pT++); if (tmp<0) tmp = -tmp; if (tmp > max_val)	max_val = tmp;
				tmp = *(pT++); if (tmp<0) tmp = -tmp; if (tmp > max_val)	max_val = tmp;
				i += 10;
			}
#endif
		}
#endif

	sig_shift=0;
      while (max_val>16384) {
         sig_shift++;
         max_val >>= 1;
      }
		
#if REPLACED_BY_OPTIMIZATION
//#if 1

      for (j=0;j<3;j++)
      {
         for (i=0;i<nsf;i++)
         {
            y[j][i] = EXTRACT16(SHR32(x[j][i],sig_shift));
         }
      }
     for (i=0;i<nsf;i++)
      {
         t[i] = EXTRACT16(SHR32(target[i],sig_shift));
      }

#else
	{	
		const spx_sig_t * pX;
		spx_word16_t * pY;
		const spx_sig_t * pTarget;
		spx_word16_t * pT;
#ifdef MIPSEL		
		for (j=0;j<3;j++){
			int tmp;
			pX	= &x[j][0]; 
			pY	= &y[j][0];
			for (i=0;i<nsf;){
				asm __volatile__ ( "lw  %0,  %1(%2)" :"=r" (tmp): "i" (0 * sizeof(*pX)), "r" (pX) );
				asm __volatile__ ( "sra %0,  %1,%2"  :"=r" (tmp): "r" (tmp),       "r" (sig_shift) );
				asm __volatile__ ( "sh  %0,  %1(%2)" ::"r" (tmp), "i" (0 * sizeof(*pY)), "r" (pY) );				
				asm __volatile__ ( "lw  %0,  %1(%2)" :"=r" (tmp): "i" (1 * sizeof(*pX)), "r" (pX) );
				asm __volatile__ ( "sra %0,  %1,%2"  :"=r" (tmp): "r" (tmp),       "r" (sig_shift) );
				asm __volatile__ ( "sh  %0,  %1(%2)" ::"r" (tmp), "i" (1 * sizeof(*pY)), "r" (pY) );				
				asm __volatile__ ( "lw  %0,  %1(%2)" :"=r" (tmp): "i" (2 * sizeof(*pX)), "r" (pX) );
				asm __volatile__ ( "sra %0,  %1,%2"  :"=r" (tmp): "r" (tmp),       "r" (sig_shift) );
				asm __volatile__ ( "sh  %0,  %1(%2)" ::"r" (tmp), "i" (2 * sizeof(*pY)), "r" (pY) );				
				asm __volatile__ ( "lw  %0,  %1(%2)" :"=r" (tmp): "i" (3 * sizeof(*pX)), "r" (pX) );
				asm __volatile__ ( "sra %0,  %1,%2"  :"=r" (tmp): "r" (tmp),       "r" (sig_shift) );
				asm __volatile__ ( "sh  %0,  %1(%2)" ::"r" (tmp), "i" (3 * sizeof(*pY)), "r" (pY) );				
				asm __volatile__ ( "lw  %0,  %1(%2)" :"=r" (tmp): "i" (4 * sizeof(*pX)), "r" (pX) );
				asm __volatile__ ( "sra %0,  %1,%2"  :"=r" (tmp): "r" (tmp),       "r" (sig_shift) );
				asm __volatile__ ( "sh  %0,  %1(%2)" ::"r" (tmp), "i" (4 * sizeof(*pY)), "r" (pY) );				
				asm __volatile__ ( "lw  %0,  %1(%2)" :"=r" (tmp): "i" (5 * sizeof(*pX)), "r" (pX) );
				asm __volatile__ ( "sra %0,  %1,%2"  :"=r" (tmp): "r" (tmp),       "r" (sig_shift) );
				asm __volatile__ ( "sh  %0,  %1(%2)" ::"r" (tmp), "i" (5 * sizeof(*pY)), "r" (pY) );				
				asm __volatile__ ( "lw  %0,  %1(%2)" :"=r" (tmp): "i" (6 * sizeof(*pX)), "r" (pX) );
				asm __volatile__ ( "sra %0,  %1,%2"  :"=r" (tmp): "r" (tmp),       "r" (sig_shift) );
				asm __volatile__ ( "sh  %0,  %1(%2)" ::"r" (tmp), "i" (6 * sizeof(*pY)), "r" (pY) );				
				asm __volatile__ ( "lw  %0,  %1(%2)" :"=r" (tmp): "i" (7 * sizeof(*pX)), "r" (pX) );
				asm __volatile__ ( "sra %0,  %1,%2"  :"=r" (tmp): "r" (tmp),       "r" (sig_shift) );
				asm __volatile__ ( "sh  %0,  %1(%2)" ::"r" (tmp), "i" (7 * sizeof(*pY)), "r" (pY) );				
				asm __volatile__ ( "lw  %0,  %1(%2)" :"=r" (tmp): "i" (8 * sizeof(*pX)), "r" (pX) );
				asm __volatile__ ( "sra %0,  %1,%2"  :"=r" (tmp): "r" (tmp),       "r" (sig_shift) );
				asm __volatile__ ( "sh  %0,  %1(%2)" ::"r" (tmp), "i" (8 * sizeof(*pY)), "r" (pY) );				
				asm __volatile__ ( "lw  %0,  %1(%2)" :"=r" (tmp): "i" (9 * sizeof(*pX)), "r" (pX) );
				asm __volatile__ ( "sra %0,  %1,%2"  :"=r" (tmp): "r" (tmp),       "r" (sig_shift) );
				asm __volatile__ ( "sh  %0,  %1(%2)" ::"r" (tmp), "i" (9 * sizeof(*pY)), "r" (pY) );
				i  += 10;
				pX += 10;
				pY += 10;
			}
		}
		pTarget	= &target[0];
		pT		= &t[0];
		for (i=0;i<nsf;){
			int tmp;
			//*pT = EXTRACT16(SHR32(*pTarget,sig_shift)); pT++; pTarget++;
							//asm __volatile__ ( "abcdefg:");

			asm __volatile__ ( "lw  %0,  %1(%2)" :"=r" (tmp): "i" (0 * sizeof(*pTarget)), "r" (pTarget) );
			asm __volatile__ ( "sra %0,  %1,%2"  :"=r" (tmp): "r" (tmp),       "r" (sig_shift) );
			asm __volatile__ ( "sh  %0,  %1(%2)" ::"r" (tmp), "i" (0 * sizeof(*pT)), "r" (pT) );
			asm __volatile__ ( "lw  %0,  %1(%2)" :"=r" (tmp): "i" (1 * sizeof(*pTarget)), "r" (pTarget) );
			asm __volatile__ ( "sra %0,  %1,%2"  :"=r" (tmp): "r" (tmp),       "r" (sig_shift) );
			asm __volatile__ ( "sh  %0,  %1(%2)" ::"r" (tmp), "i" (1 * sizeof(*pT)), "r" (pT) );
			asm __volatile__ ( "lw  %0,  %1(%2)" :"=r" (tmp): "i" (2 * sizeof(*pTarget)), "r" (pTarget) );
			asm __volatile__ ( "sra %0,  %1,%2"  :"=r" (tmp): "r" (tmp),       "r" (sig_shift) );
			asm __volatile__ ( "sh  %0,  %1(%2)" ::"r" (tmp), "i" (2 * sizeof(*pT)), "r" (pT) );
			asm __volatile__ ( "lw  %0,  %1(%2)" :"=r" (tmp): "i" (3 * sizeof(*pTarget)), "r" (pTarget) );
			asm __volatile__ ( "sra %0,  %1,%2"  ::"r" (tmp), "r" (tmp),       "r" (sig_shift) );
			asm __volatile__ ( "sh  %0,  %1(%2)" ::"r" (tmp), "i" (3 * sizeof(*pT)), "r" (pT) );
			asm __volatile__ ( "lw  %0,  %1(%2)" :"=r" (tmp): "i" (4 * sizeof(*pTarget)), "r" (pTarget) );
			asm __volatile__ ( "sra %0,  %1,%2"  ::"r" (tmp), "r" (tmp),       "r" (sig_shift) );
			asm __volatile__ ( "sh  %0,  %1(%2)" ::"r" (tmp), "i" (4 * sizeof(*pT)), "r" (pT) );
			asm __volatile__ ( "lw  %0,  %1(%2)" :"=r" (tmp): "i" (5 * sizeof(*pTarget)), "r" (pTarget) );
			asm __volatile__ ( "sra %0,  %1,%2"  ::"r" (tmp), "r" (tmp),       "r" (sig_shift) );
			asm __volatile__ ( "sh  %0,  %1(%2)" ::"r" (tmp), "i" (5 * sizeof(*pT)), "r" (pT) );
			asm __volatile__ ( "lw  %0,  %1(%2)" :"=r" (tmp): "i" (6 * sizeof(*pTarget)), "r" (pTarget) );
			asm __volatile__ ( "sra %0,  %1,%2"  ::"r" (tmp), "r" (tmp),       "r" (sig_shift) );
			asm __volatile__ ( "sh  %0,  %1(%2)" ::"r" (tmp), "i" (6 * sizeof(*pT)), "r" (pT) );
			asm __volatile__ ( "lw  %0,  %1(%2)" :"=r" (tmp): "i" (7 * sizeof(*pTarget)), "r" (pTarget) );
			asm __volatile__ ( "sra %0,  %1,%2"  ::"r" (tmp), "r" (tmp),       "r" (sig_shift) );
			asm __volatile__ ( "sh  %0,  %1(%2)" ::"r" (tmp), "i" (7 * sizeof(*pT)), "r" (pT) );
			asm __volatile__ ( "lw  %0,  %1(%2)" :"=r" (tmp): "i" (8 * sizeof(*pTarget)), "r" (pTarget) );
			asm __volatile__ ( "sra %0,  %1,%2"  ::"r" (tmp), "r" (tmp),       "r" (sig_shift) );
			asm __volatile__ ( "sh  %0,  %1(%2)" ::"r" (tmp), "i" (8 * sizeof(*pT)), "r" (pT) );
			asm __volatile__ ( "lw  %0,  %1(%2)" :"=r" (tmp): "i" (9 * sizeof(*pTarget)), "r" (pTarget) );
			asm __volatile__ ( "sra %0,  %1,%2"  ::"r" (tmp), "r" (tmp),       "r" (sig_shift) );
			asm __volatile__ ( "sh  %0,  %1(%2)" ::"r" (tmp), "i" (9 * sizeof(*pT)), "r" (pT) );
			i  += 10;
			pT += 10;
			pTarget += 10;
		}
#else
      for (j=0;j<3;j++) {
         for (i=0;i<nsf;i++) {
            y[j][i] = EXTRACT16(SHR32(x[j][i],sig_shift));
         }
      }
     for (i=0;i<nsf;i++){
         t[i] = EXTRACT16(SHR32(target[i],sig_shift));
      }
#endif
		
	}
 #endif


      for (i=0;i<3;i++)
         corr[i]=inner_prod(y[i],t,nsf);

      
      for (i=0;i<3;i++)
         for (j=0;j<=i;j++)
            A[i][j]=A[j][i]=inner_prod(y[i],y[j],nsf);
   }
#else
   {
      for (i=0;i<3;i++)
         corr[i]=inner_prod(x[i],target,nsf);
      
      for (i=0;i<3;i++)
         for (j=0;j<=i;j++)
            A[i][j]=A[j][i]=inner_prod(x[i],x[j],nsf);
   }
#endif

   {
      spx_word32_t C[9];
      const signed char *ptr=gain_cdbk;
      int best_cdbk=0;
      spx_word32_t best_sum=0;
	  int g0, g1, g2;
	  int tmp;

      C[0]=corr[2];
      C[1]=corr[1];
      C[2]=corr[0];
      C[3]=A[1][2];
      C[4]=A[0][1];
      C[5]=A[0][2];     
      C[6]=A[2][2];
      C[7]=A[1][1];
      C[8]=A[0][0];
      
      /*plc_tuning *= 2;*/
      if (plc_tuning<2)
         plc_tuning=2;
#ifdef FIXED_POINT
      C[0] = MAC16_32_Q15(C[0],MULT16_16_16(plc_tuning,-327),C[0]);
      C[1] = MAC16_32_Q15(C[1],MULT16_16_16(plc_tuning,-327),C[1]);
      C[2] = MAC16_32_Q15(C[2],MULT16_16_16(plc_tuning,-327),C[2]);
      C[0] = SHL32(C[0],1);
      C[1] = SHL32(C[1],1);
      C[2] = SHL32(C[2],1);
      C[3] = SHL32(C[3],1);
      C[4] = SHL32(C[4],1);
      C[5] = SHL32(C[5],1);
#else
      C[0]*=1-.01*plc_tuning;
      C[1]*=1-.01*plc_tuning;
      C[2]*=1-.01*plc_tuning;
      C[6]*=.5*(1+.01*plc_tuning);
      C[7]*=.5*(1+.01*plc_tuning);
      C[8]*=.5*(1+.01*plc_tuning);
#endif
 
#if REPLACED_BY_OPTIMIZATION
//#if 1
	  for (i=0;i<gain_cdbk_size;i++)
      {
         spx_word32_t sum=0;
         spx_word16_t g[3];
         spx_word16_t pitch_control=64;
         spx_word16_t gain_sum;
         
         
         ptr = gain_cdbk+3*i;
         g[0]=ADD16((spx_word16_t)ptr[0],32);
         g[1]=ADD16((spx_word16_t)ptr[1],32);
         g[2]=ADD16((spx_word16_t)ptr[2],32);

         /* We favor "safe" pitch values to handle packet loss better */
         gain_sum = ADD16(ADD16(g[1],MAX16(g[0], 0)),MAX16(g[2], 0));
         if (gain_sum > 64)
         {
            gain_sum = SUB16(gain_sum, 64);
            if (gain_sum > 127)
               gain_sum = 127;
#ifdef FIXED_POINT
            pitch_control =  SUB16(64,EXTRACT16(PSHR32(MULT16_16(64,MULT16_16_16(plc_tuning, gain_sum)),10)));
#else
            pitch_control = 64*(1.-.001*plc_tuning*gain_sum);
#endif
            if (pitch_control < 0)
               pitch_control = 0;
         }

         sum = compute_pitch_error(C, g, pitch_control);

         if (sum>best_sum || i==0){
            best_sum	= sum;
            best_cdbk	= i;
         }
      }
#else
		if( plc_tuning == 2 ){
			for (i=0;i<gain_cdbk_size;i++){
				spx_word32_t sum;
				spx_word16_t g[3];
				
				spx_word16_t pitch_control = 64;
				//spx_word16_t gain_sum;
				int gain_sum;
#ifdef MIPSEL	
				ptr = gain_cdbk+3*i;

				//g[0]=(spx_word16_t)(ptr[0] + 32);
				//g[1]=(spx_word16_t)(ptr[1] + 32);
				//g[2]=(spx_word16_t)(ptr[2] + 32);
				asm __volatile__ ( "lb  %0,  %1(%2)"  :"=r" (tmp): "i" (0 * sizeof(*ptr)), "r" (ptr) );
				asm __volatile__ ( "addiu %0, %1,%2"  :"=r" (g0):  "r" (tmp),              "i" (32) );
				asm __volatile__ ( "sh  %0,  %1(%2)"  ::"r" (g0),  "i" (0 * sizeof(*g)),	  "r" (g) );
				asm __volatile__ ( "lb  %0,  %1(%2)"  :"=r" (tmp): "i" (1 * sizeof(*ptr)), "r" (ptr) );
				asm __volatile__ ( "addiu %0, %1,%2"  :"=r" (g1):  "r" (tmp),              "i" (32) );
				asm __volatile__ ( "sh  %0,  %1(%2)"  ::"r" (g1),  "i" (1 * sizeof(*g)),   "r" (g) );
				asm __volatile__ ( "lb  %0,  %1(%2)"  :"=r" (tmp): "i" (2 * sizeof(*ptr)), "r" (ptr) );
				asm __volatile__ ( "addiu %0, %1,%2"  :"=r" (g2):  "r" (tmp),              "i" (32) );
				asm __volatile__ ( "sh  %0,  %1(%2)"  ::"r" (g2),  "i" (2 * sizeof(*g)),   "r" (g) );

				//gain_sum = g[1];
				//if( g[0] > 0 )	gain_sum += g[0];
				//if( g[2] > 0 )	gain_sum += g[2];
				gain_sum = g1;
				if( g0 > 0 )	gain_sum += g0;
				if( g2 > 0 )	gain_sum += g2;
#else
				ptr = gain_cdbk+3*i;
				g[0]=(spx_word16_t)(ptr[0] + 32);
				g[1]=(spx_word16_t)(ptr[1] + 32);
				g[2]=(spx_word16_t)(ptr[2] + 32);
				gain_sum = g[1];
				if( g[0] > 0 )	gain_sum += g[0];
				if( g[2] > 0 )	gain_sum += g[2];
#endif
				if (gain_sum > 64){
		#ifdef FIXED_POINT
					if (gain_sum > 191 )	// 127 + 64
						gain_sum = 191;
					pitch_control = (spx_word16_t)(64 - ( ( gain_sum - 60 )  >> 3 )) ;	// nicht weiter vereinfachen
		#else
					gain_sum = SUB16(gain_sum, 64);
					if (gain_sum > 127) gain_sum = 127;
					pitch_control = 64*(1.-.001*plc_tuning*gain_sum);
					if (pitch_control < 0)
						pitch_control = 0;
		#endif
				}
				sum = compute_pitch_error(C, g, pitch_control);
				if (sum > best_sum || i==0){
					best_sum	= sum;
					best_cdbk	= i;
				}
			}
		}
		else{ // plc_tuning != 2
			for (i=0;i<gain_cdbk_size;i++){
				spx_word32_t sum=0;
				spx_word16_t g[3];
				spx_word16_t pitch_control=64;
				spx_word16_t gain_sum;
				    
				ptr = gain_cdbk+3*i;

				g[0]=ADD16((spx_word16_t)ptr[0],32);
				g[1]=ADD16((spx_word16_t)ptr[1],32);
				g[2]=ADD16((spx_word16_t)ptr[2],32);

				/* We favor "safe" pitch values to handle packet loss better */
				gain_sum = g[1] + MAX16(g[0], 0) + MAX16(g[2], 0);
				if (gain_sum > 64){
					gain_sum = SUB16(gain_sum, 64);
					if (gain_sum > 127) gain_sum = 127;
		#ifdef FIXED_POINT
					pitch_control = SUB16(64,EXTRACT16(PSHR32(MULT16_16(64,MULT16_16_16(plc_tuning, gain_sum)),10)));
		#else
					pitch_control = 64*(1.-.001*plc_tuning*gain_sum);
		#endif
					if (pitch_control < 0)
					pitch_control = 0;
				}

				sum = compute_pitch_error(C, g, pitch_control);
				if (sum>best_sum || i==0)         {
					best_sum=sum;
					best_cdbk=i;
				}
			}
		}
#endif

#ifdef FIXED_POINT
      gain[0] = ADD16(32,(spx_word16_t)gain_cdbk[best_cdbk*3]);
      gain[1] = ADD16(32,(spx_word16_t)gain_cdbk[best_cdbk*3+1]);
      gain[2] = ADD16(32,(spx_word16_t)gain_cdbk[best_cdbk*3+2]);
#else
      gain[0] = 0.015625*gain_cdbk[best_cdbk*3]  + .5;
      gain[1] = 0.015625*gain_cdbk[best_cdbk*3+1]+ .5;
      gain[2] = 0.015625*gain_cdbk[best_cdbk*3+2]+ .5;
#endif
      *cdbk_index=best_cdbk;
   }

#ifdef FIXED_POINT

#if (defined MIPSEL) && !REPLACED_BY_OPTIMIZATION
	{
		unsigned hi, lo;
		int tmp = 0; // sonst compiler warning
		int gain0 = (int)(gain[0] << 7);
		int gain1 = (int)(gain[1] << 7);
		int gain2 = (int)(gain[2] << 7);
		spx_sig_t * pE0 	= &e[0][0];
		spx_sig_t * pE1 	= &e[1][0];
		spx_sig_t * pE2 	= &e[2][0];
		spx_sig_t * pExc	= &exc[0];
		
		spx_sig_t * pX0 	= &x[0][0];
		spx_sig_t * pX1 	= &x[1][0];
		spx_sig_t * pX2 	= &x[2][0];
		const spx_sig_t * pT		= &target[0];
		spx_sig_t * pNt		= &new_target[0];

		for ( i = 0; i < nsf; ){
			asm __volatile__ ( "lw %0, %1(%2)":: "r" (tmp), "i" (0 * sizeof(*pE0)), "r" (pE0) );
			asm __volatile__ ( "mult %0, %1":: "r" (gain2), "r" (tmp) );
			asm __volatile__ ( "lw %0, %1(%2)":: "r" (tmp), "i" (0 * sizeof(*pE1)), "r" (pE1) );
			asm __volatile__ ( "madd %0, %1":: "r" (gain1), "r" (tmp) );
			asm __volatile__ ( "lw %0, %1(%2)":: "r" (tmp), "i" (0 * sizeof(*pE2)), "r" (pE2) );
			asm __volatile__ ( "madd %0, %1":: "r" (gain0), "r" (tmp) );
			asm __volatile__ ( "mflo %0": "=r" (lo) );				
			asm __volatile__ ( "mfhi %0": "=r" (hi) );	
			tmp = (int)( hi << 19 | lo >> 13 );
			asm __volatile__ ( "sw %0, %1(%2)":: "r" (tmp), "i" (0 * sizeof(*pExc)), "r" (pExc) );

			i += 1; pE0	+= 1; pE1 += 1; pE2	+= 1; pExc += 1;
		}
		err=0;
		for (i=0;i<nsf;){	
			asm __volatile__ ( "lw %0, %1(%2)":: "r" (tmp), "i" (0 * sizeof(*pX0)), "r" (pX0) );
			asm __volatile__ ( "mult %0, %1":: "r" (gain2), "r" (tmp) );
			asm __volatile__ ( "lw %0, %1(%2)":: "r" (tmp), "i" (0 * sizeof(*pX1)), "r" (pX1) );
			asm __volatile__ ( "madd %0, %1":: "r" (gain1), "r" (tmp) );
			asm __volatile__ ( "lw %0, %1(%2)":: "r" (tmp), "i" (0 * sizeof(*pX2)), "r" (pX2) );
			asm __volatile__ ( "madd %0, %1":: "r" (gain0), "r" (tmp) );
			asm __volatile__ ( "mflo %0": "=r" (lo) );				
			asm __volatile__ ( "mfhi %0": "=r" (hi) );	
			asm __volatile__ ( "lw %0, %1(%2)":: "r" (tmp), "i" (0 * sizeof(*pT)), "r" (pT) );
			tmp	-= (int)( hi << 19 | lo >> 13 );
			asm __volatile__ ( "sw %0, %1(%2)":: "r" (tmp), "i" (0 * sizeof(*pNt)), "r" (pNt) );

			i	+= 1; pX0	+= 1; pX1 += 1; pX2	+= 1; pT  += 1; pNt += 1;
		}

		i = 0;
		asm __volatile__ ( "mult %0, %1":: "r" (i), "r" (i) );

		for( ; i < nsf; ){	
			//err	= err + (spx_word64_t)(perr2Arr[i] * perr2Arr[i]);
			asm __volatile__ ( "lw %0, %1(%2)": "=r" (tmp): "i" (0 * sizeof(*pNt)), "r" (pNt) );
			tmp	= (spx_word32_t)(spx_word16_t)( ( tmp + 0x00004000 ) >> 15 );
			asm __volatile__ ( "madd %0, %1":: "r" (tmp), "r" (tmp) );
			pNt	+= 1; i	+= 1;
		}
		asm __volatile__ ( "mfhi %0": "=r" (hi) );
		asm __volatile__ ( "mflo %0": "=r" (lo) );
		err   = ( ( (spx_word64_t)hi ) << 32 ) | (spx_word64_t)lo;		

	}
#else // (defined MIPSEL) && !REPLACED_BY_OPTIMIZATION
   for (i=0;i<nsf;i++)	
	   exc[i]=SHL32(ADD32(ADD32(MULT16_32_Q15(SHL16(gain[0],7),e[2][i]), MULT16_32_Q15(SHL16(gain[1],7),e[1][i])),
	   MULT16_32_Q15(SHL16(gain[2],7),e[0][i])), 2);
   err=0;
   for (i=0;i<nsf;i++){	
	   spx_word16_t perr2;
	   spx_sig_t tmp = SHL32(ADD32(ADD32(MULT16_32_Q15(SHL16(gain[0],7),x[2][i]),MULT16_32_Q15(SHL16(gain[1],7),x[1][i])),
		   MULT16_32_Q15(SHL16(gain[2],7),x[0][i])),2);
	   spx_sig_t perr=SUB32(target[i],tmp);
	   new_target[i] = SUB32(target[i], tmp);
	   perr2 = EXTRACT16(PSHR32(perr,15));
	   err = ADD64(err,MULT16_16(perr2,perr2));
   }

#endif //(defined MIPSEL) && !REPLACED_BY_OPTIMIZATION
#else
   for (i=0;i<nsf;i++){
	   exc[i]=gain[0]*e[2][i]+gain[1]*e[1][i]+gain[2]*e[0][i];
   }
   err=0;
   for (i=0;i<nsf;i++){
      spx_sig_t tmp = gain[2]*x[0][i]+gain[1]*x[1][i]+gain[0]*x[2][i];
      new_target[i] = target[i] - tmp;
      err+=new_target[i]*new_target[i];
   }
#endif

   return err;
}

/** Finds the best quantized 3-tap pitch predictor by analysis by synthesis */
int pitch_search_3tap(
spx_sig_t target[],                 /* Target vector */
spx_sig_t *sw,
spx_coef_t ak[],                     /* LPCs for this subframe */
spx_coef_t awk1[],                   /* Weighted LPCs #1 for this subframe */
spx_coef_t awk2[],                   /* Weighted LPCs #2 for this subframe */
spx_sig_t exc[],                    /* Excitation */
const void *par,
int   start,                    /* Smallest pitch value allowed */
int   end,                      /* Largest pitch value allowed */
spx_word16_t pitch_coef,               /* Voicing (pitch) coefficient */
int   p,                        /* Number of LPC coeffs */
int   nsf,                      /* Number of samples in subframe */
SpeexBits *bits,
char *stack,
spx_sig_t *exc2,
spx_word16_t *r,
int complexity,
int cdbk_offset,
int plc_tuning
)
{
   int i,j;
   int cdbk_index, pitch=0, best_gain_index=0;
   VARDECL(spx_sig_t *best_exc);
   VARDECL(spx_sig_t *new_target);
   VARDECL(spx_sig_t *best_target);
   int best_pitch=0;
   spx_word64_t err, best_err=-1;
   int N;
   const ltp_params *params;

   VARDECL(int *nbest);

   N=complexity;
   if (N>10)
      N=10;
   if (N<1)
      N=1;

   ALLOC(nbest, N, int);
   params = (const ltp_params*) par;

   if (end<start)
   {
      speex_bits_pack(bits, 0, params->pitch_bits);
      speex_bits_pack(bits, 0, params->gain_bits);
      for (i=0;i<nsf;i++)
         exc[i]=0;
      return start;
   }
   
   ALLOC(best_exc, nsf, spx_sig_t);
   ALLOC(new_target, nsf, spx_sig_t);
   ALLOC(best_target, nsf, spx_sig_t);
   
   if (N>end-start+1)
      N=end-start+1;
   if (end != start)
      open_loop_nbest_pitch(sw, start, end, nsf, nbest, NULL, N, stack);
   else
      nbest[0] = start;
   for (i=0;i<N;i++)
   {
      pitch=nbest[i];
      for (j=0;j<nsf;j++)
         exc[j]=0;
		// Repetition
		{
			//unsigned cnt;
			//StartContinueStopWatch( &bits->stopWatch );
//#ifdef WIN32
			//for( cnt = 0; cnt < 1; cnt++ )
//#else
//			//for( cnt = 0; cnt < 20; cnt++ )
//			for( cnt = 0; cnt < 1; cnt++ )
//#endif
				err=pitch_gain_search_3tap(target, ak, awk1, awk2, exc, par, pitch, p, nsf,
						bits, stack, exc2, r, new_target, &cdbk_index, cdbk_offset, plc_tuning);
			//StopStopWatch( &bits->stopWatch );
		}


      if (err<best_err || best_err<0)
      {
         for (j=0;j<nsf;j++)
            best_exc[j]=exc[j];
         for (j=0;j<nsf;j++)
            best_target[j]=new_target[j];
         best_err=err;
         best_pitch=pitch;
         best_gain_index=cdbk_index;
      }
   }
   
   /*printf ("pitch: %d %d\n", best_pitch, best_gain_index);*/
   speex_bits_pack(bits, best_pitch-start, params->pitch_bits);
   speex_bits_pack(bits, best_gain_index, params->gain_bits);
   /*printf ("encode pitch: %d %d\n", best_pitch, best_gain_index);*/
   for (i=0;i<nsf;i++)
      exc[i]=best_exc[i];
   for (i=0;i<nsf;i++)
      target[i]=best_target[i];

   return pitch;
}

void pitch_unquant_3tap(
spx_sig_t exc[],                    /* Excitation */
int   start,                    /* Smallest pitch value allowed */
int   end,                      /* Largest pitch value allowed */
spx_word16_t pitch_coef,               /* Voicing (pitch) coefficient */
const void *par,
int   nsf,                      /* Number of samples in subframe */
int *pitch_val,
spx_word16_t *gain_val,
SpeexBits *bits,
char *stack,
int count_lost,
int subframe_offset,
spx_word16_t last_pitch_gain,
int cdbk_offset
)
{
   int i;
   int pitch;
   int gain_index;
   spx_word16_t gain[3];
   const signed char *gain_cdbk;
   int gain_cdbk_size;
   const ltp_params *params;

   params = (const ltp_params*) par;
   gain_cdbk_size = 1<<params->gain_bits;
   gain_cdbk = params->gain_cdbk + 3*gain_cdbk_size*cdbk_offset;

   pitch = speex_bits_unpack_unsigned(bits, params->pitch_bits);
   pitch += start;
   gain_index = speex_bits_unpack_unsigned(bits, params->gain_bits);
   /*printf ("decode pitch: %d %d\n", pitch, gain_index);*/
#ifdef FIXED_POINT
   gain[0] = ADD16(32,(spx_word16_t)gain_cdbk[gain_index*3]);
   gain[1] = ADD16(32,(spx_word16_t)gain_cdbk[gain_index*3+1]);
   gain[2] = ADD16(32,(spx_word16_t)gain_cdbk[gain_index*3+2]);
#else
   gain[0] = 0.015625*gain_cdbk[gain_index*3]+.5;
   gain[1] = 0.015625*gain_cdbk[gain_index*3+1]+.5;
   gain[2] = 0.015625*gain_cdbk[gain_index*3+2]+.5;
#endif

   if (count_lost && pitch > subframe_offset)
   {
      spx_word16_t gain_sum;
#ifdef WIN32
#pragma warning ( disable : 4127 )
#endif
      if (1) {
#ifdef FIXED_POINT
         spx_word16_t tmp = count_lost < 4 ? last_pitch_gain : SHR16(last_pitch_gain,1);
         if (tmp>62)
            tmp=62;
#else
         spx_word16_t tmp = count_lost < 4 ? last_pitch_gain : 0.5 * last_pitch_gain;
         if (tmp>.95)
            tmp=.95;
#endif
         gain_sum = (spx_word16_t)gain_3tap_to_1tap(gain);

         if (gain_sum > tmp)
         {
            spx_word16_t fact = DIV32_16(SHL32(EXTEND32(tmp),14),gain_sum);
            for (i=0;i<3;i++)
               gain[i]=(spx_word16_t)MULT16_16_Q14(fact,gain[i]);
         }

      }
#ifdef WIN32
#pragma warning ( default : 4127 )
#endif
   }

   *pitch_val = pitch;
   gain_val[0]=gain[0];
   gain_val[1]=gain[1];
   gain_val[2]=gain[2];

   {
      spx_sig_t *e[3];
      VARDECL(spx_sig_t *tmp2);
      ALLOC(tmp2, 3*nsf, spx_sig_t);
      e[0]=tmp2;
      e[1]=tmp2+nsf;
      e[2]=tmp2+2*nsf;
      
      for (i=0;i<3;i++)
      {
         int j;
         int pp=pitch+1-i;
#if 0
         for (j=0;j<nsf;j++)
         {
            if (j-pp<0)
               e[i][j]=exc[j-pp];
            else if (j-pp-pitch<0)
               e[i][j]=exc[j-pp-pitch];
            else
               e[i][j]=0;
         }
#else
         {
            int tmp1, tmp3;
            tmp1=nsf;
            if (tmp1>pp)
               tmp1=pp;
            for (j=0;j<tmp1;j++)
               e[i][j]=exc[j-pp];
            tmp3=nsf;
            if (tmp3>pp+pitch)
               tmp3=pp+pitch;
            for (j=tmp1;j<tmp3;j++)
               e[i][j]=exc[j-pp-pitch];
            for (j=tmp3;j<nsf;j++)
               e[i][j]=0;
         }
#endif
      }

#ifdef FIXED_POINT
      {
         for (i=0;i<nsf;i++)
            exc[i]=SHL32(ADD32(ADD32(MULT16_32_Q15(SHL16(gain[0],7),e[2][i]), MULT16_32_Q15(SHL16(gain[1],7),e[1][i])),
                               MULT16_32_Q15(SHL16(gain[2],7),e[0][i])), 2);
      }
#else
      for (i=0;i<nsf;i++)
         exc[i]=VERY_SMALL+gain[0]*e[2][i]+gain[1]*e[1][i]+gain[2]*e[0][i];
#endif
   }
}


/** Forced pitch delay and gain */
int forced_pitch_quant(
spx_sig_t target[],                 /* Target vector */
spx_sig_t *sw,
spx_coef_t ak[],                     /* LPCs for this subframe */
spx_coef_t awk1[],                   /* Weighted LPCs #1 for this subframe */
spx_coef_t awk2[],                   /* Weighted LPCs #2 for this subframe */
spx_sig_t exc[],                    /* Excitation */
const void *par,
int   start,                    /* Smallest pitch value allowed */
int   end,                      /* Largest pitch value allowed */
spx_word16_t pitch_coef,               /* Voicing (pitch) coefficient */
int   p,                        /* Number of LPC coeffs */
int   nsf,                      /* Number of samples in subframe */
SpeexBits *bits,
char *stack,
spx_sig_t *exc2,
spx_word16_t *r,
int complexity,
int cdbk_offset,
int plc_tuning
)
{
   int i;
   float coef = (float)GAIN_SCALING_1*pitch_coef;
   if (coef>.99)
      coef=.99f;
   for (i=0;i<nsf;i++)
   {
#ifdef WIN32
#pragma warning ( disable : 4244 )
#endif
      exc[i]=(spx_sig_t)exc[i-start]*coef;
#ifdef WIN32
#pragma warning ( default : 4244 )
#endif
   }
   return start;
}

/** Unquantize forced pitch delay and gain */
void forced_pitch_unquant(
spx_sig_t exc[],                    /* Excitation */
int   start,                    /* Smallest pitch value allowed */
int   end,                      /* Largest pitch value allowed */
spx_word16_t pitch_coef,               /* Voicing (pitch) coefficient */
const void *par,
int   nsf,                      /* Number of samples in subframe */
int *pitch_val,
spx_word16_t *gain_val,
SpeexBits *bits,
char *stack,
int count_lost,
int subframe_offset,
spx_word16_t last_pitch_gain,
int cdbk_offset
)
{
   int i;
   float coef = (float)GAIN_SCALING_1*pitch_coef;
   if (coef>.99)
      coef=.99f;
   for (i=0;i<nsf;i++)
   {
      exc[i]=(spx_sig_t)(exc[i-start]*coef);
   }
   *pitch_val = start;
   gain_val[0]=gain_val[2]=0;
   gain_val[1] = pitch_coef;
}
#ifdef WIN32
#pragma warning ( default : 4100 )
#endif
