/* Copyright (C) 2002 Jean-Marc Valin
   File: vq.c
   Vector quantization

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

#include "speex_vq.h"
#include "speex_stack_alloc.h"
#include "speex_misc.h"
#include <stdio.h>

#ifdef _USE_SSE
#include <xmmintrin.h>
#elif defined(SHORTCUTS) && (defined(ARM4_ASM) || defined(ARM5E_ASM))
#include "vq_arm4.h"
#elif defined(BFIN_ASM)
#include "vq_bfin.h"
#endif


int scal_quant(spx_word16_t in, const spx_word16_t *boundary, int entries)
{
   int i=0;
   while (i<entries-1 && in>boundary[0])
   {
      boundary++;
      i++;
   }
   return i;
}

int scal_quant32(spx_word32_t in, const spx_word32_t *boundary, int entries)
{
   int i=0;
   while (i<entries-1 && in>boundary[0])
   {
      boundary++;
      i++;
   }
   return i;
}

/*Finds the index of the entry in a codebook that best matches the input*/
int vq_index(float *in, const float *codebook, int len, int entries)
{
   int i,j;
   float min_dist=0;
   int best_index=0;
   for (i=0;i<entries;i++)
   {
      float dist=0;
      for (j=0;j<len;j++)
      {
         float tmp = in[j]-*codebook++;
         dist += tmp*tmp;
      }
      if (i==0 || dist<min_dist)
      {
         min_dist=dist;
         best_index=i;
      }
   }
   return best_index;
}


#ifndef OVERRIDE_VQ_NBEST
/*Finds the indices of the n-best entries in a codebook*/
#ifdef WIN32
#pragma warning ( disable : 4100 )
#endif
void vq_nbest(spx_word16_t *in, const spx_word16_t *codebook, int len, int entries, spx_word32_t *E, 
			  int N, int *nbest, spx_word32_t *best_dist, char *stack)
{

#ifdef WIN32
//#if 1
	int i,j,k,used;
   used = 0;
   for (i=0;i<entries;i++)
   {
      spx_word32_t dist=0;
      for (j=0;j<len;j++)
         dist = MAC16_16(dist,in[j],*codebook++);
#ifdef FIXED_POINT
      dist=SUB32(SHR32(E[i],1),dist);
#else
      dist=.5f*E[i]-dist;
#endif
      if (i<N || dist < best_dist[N-1]){
		for (k=N-1; (k >= 1) && (k > used || dist < best_dist[k-1]);k-- ){
			best_dist[k]	= best_dist[k-1];
			nbest[k]		= nbest[k-1];
		}
         best_dist[k]=dist;
         nbest[k]=i;
         used++;
      }
   }
#elif defined MIPSEL
#if REPLACED_BY_OPTIMIZATION
//#if 1
	int i,j,k,used;
   used = 0;
   for (i=0;i<entries;i++)
   {
      spx_word32_t dist=0;
      for (j=0;j<len;j++)
         dist = MAC16_16(dist,in[j],*codebook++);
#ifdef FIXED_POINT
      dist=SUB32(SHR32(E[i],1),dist);
#else
      dist=.5f*E[i]-dist;
#endif
      if (i<N || dist<best_dist[N-1])
      {
         for (k=N-1; (k >= 1) && (k > used || dist < best_dist[k-1]); k--)
         {
            best_dist[k]=best_dist[k-1];
            nbest[k] = nbest[k-1];
         }
         best_dist[k]=dist;
         nbest[k]=i;
         used++;
      }
   }
#else	//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
	int k,used;
	register int i;
	used = 0;
	register const spx_word16_t * const pInStart	= &in[0];
	register const spx_word16_t * const pInEnd		= &in[len];
	register const spx_word16_t * pIn;
	if( entries -1 < N ){
		for (i=0;i<entries;i++){
			spx_word32_t dist=0;
			for (pIn = pInStart; pIn < pInEnd; pIn++)	dist = MAC16_16(dist,*pIn,*codebook++);
	#ifdef FIXED_POINT
			dist=SUB32(SHR32(E[i],1),dist);
	#else
			dist=.5f*E[i]-dist;
	#endif
			if (i<N || dist < best_dist[N-1]){	// best_dist[N-1] konstant, i<N sparen
				for (k=N-1; (k >= 1) && (k > used || dist < best_dist[k-1]);k-- ){
					best_dist[k]	= best_dist[k-1]; // Pointer haben nichts gebracht. 
					nbest[k]		= nbest[k-1];
				}
				best_dist[k]	= dist;
				nbest[k]		= i;
				used++;
			}
		}
	}
	else{
		for (i=0;i<N;i++){
			spx_word32_t dist=0;
			for (pIn = pInStart; pIn < pInEnd; pIn++)	dist = MAC16_16(dist,*pIn,*codebook++);
	#ifdef FIXED_POINT
			dist=SUB32(SHR32(E[i],1),dist);
	#else
			dist=.5f*E[i]-dist;
	#endif
			for (k=N-1; (k >= 1) && (k > used || dist < best_dist[k-1]);k-- ){
				best_dist[k]	= best_dist[k-1]; // Pointer haben nichts gebracht. 
				nbest[k]		= nbest[k-1];
			}
			best_dist[k]	= dist;
			nbest[k]		= i;
			used++;
			//}
		}
		for (/*i=N*/;i<entries;i++){
			spx_word32_t dist=0;
			for (pIn = pInStart; pIn < pInEnd; pIn++)	dist = MAC16_16(dist,*pIn,*codebook++);
	#ifdef FIXED_POINT
			dist=SUB32(SHR32(E[i],1),dist);
	#else
			dist=.5f*E[i]-dist;
	#endif
			if (/*i<N ||*/ dist < best_dist[N-1]){	
				for (k=N-1; (k >= 1) && (k > used || dist < best_dist[k-1]);k-- ){
					best_dist[k]	= best_dist[k-1]; // Pointer haben nichts gebracht. 
					nbest[k]		= nbest[k-1];
				}
				best_dist[k]	= dist;
				nbest[k]		= i;
				used++;
			}
		}
	}
#endif
#endif
}

/************************************************************************************************************/	
void vq_nbest_N1(const spx_word16_t *in, const spx_word16_t *codebook, int len, int entries, spx_word32_t *E, 
			  int *nbest, spx_word32_t *best_dist, char *stack){
#if REPLACED_BY_OPTIMIZATION
//#if 1
   int i,j,k,used;
   int N = 1;
   used = 0;
   for (i=0;i<entries;i++)
   {
      spx_word32_t dist=0;
      for (j=0;j<len;j++)
         dist = MAC16_16(dist,in[j],*codebook++);
#ifdef FIXED_POINT
      dist=SUB32(SHR32(E[i],1),dist);
#else
      dist=.5f*E[i]-dist;
#endif
      if (i<N || dist < best_dist[0]){
		k = 0;
	   for (k=0; (k >= 1) && (k > used || dist < best_dist[k-1]);k-- ){
			best_dist[k]	= best_dist[k-1];
			nbest[k]		= nbest[k-1];
		}
        best_dist[k]=dist;
        nbest[k]=i;
        used++;
      }
   }
#else	// REPLACED_BY_OPTIMIZATION

#ifdef WIN32
	int i;
	spx_word32_t dist=0;
	spx_word32_t bestDist; 
	register const spx_word16_t * const pInStart	= &in[0];
	register const spx_word16_t * const pInEnd		= &in[len];
	register const spx_word16_t * pIn;
	int	nBest;
	for (pIn = pInStart; pIn < pInEnd; pIn++)	
		dist = MAC16_16(dist,*pIn,*codebook++);
 
#ifdef FIXED_POINT
	dist=SUB32(SHR32(E[0],1),dist);
#else
	dist=.5f*E[0]-dist;
#endif
	bestDist	= dist;
	nBest		= 0;

	for (i=1;i<entries;i++){
		spx_word32_t dist=0;
		for (pIn = pInStart; pIn < pInEnd; pIn++)	
			dist = MAC16_16(dist,*pIn,*codebook++);

#ifdef FIXED_POINT
		dist=SUB32(SHR32(E[i],1),dist);
#else
		dist=.5f*E[i]-dist;
#endif
		if ( dist < bestDist ){
			bestDist	= dist;
			nBest		= i;
		}
	}
	best_dist[0]	= bestDist;
	nbest[0]		= nBest;

#elif defined MIPSEL	// =========================================================
	int i, j;
	spx_word32_t dist;
	spx_word32_t bestDist; 
	register int inVal;
	register int inVal0, inVal1, inVal2, inVal3, inVal4;
	register int cb0, cb1, cb2, cb3, cb4;
	register spx_word32_t eVal;
	int	nBest;

	//int cb	= (int)(*codebook++);
	int cb;

	inVal0	= (int)in[0];
	inVal1	= (int)in[1];
	inVal2	= (int)in[2];

	cb0		= (int)codebook[0];
	cb1		= (int)codebook[1];

	asm __volatile__ ( "mult %0, %1" :: "r" (inVal0),"r" (cb0) );
#ifdef FIXED_POINT
	eVal	= E[0];
#endif
	cb2		= (int)codebook[2];
	asm __volatile__ ( "madd %0, %1" :: "r" (inVal1),"r" (cb1) );
	inVal3	= (int)in[3];
	cb3		= (int)codebook[3];
	asm __volatile__ ( "madd %0, %1" :: "r" (inVal2),"r" (cb2) );
	inVal4	= (int)in[4];
	cb4		= (int)codebook[4];
	asm __volatile__ ( "madd %0, %1" :: "r" (inVal3),"r" (cb3) );
	asm __volatile__ ( "madd %0, %1" :: "r" (inVal4),"r" (cb4) );
	inVal	= (int)in[5];
	codebook += 6;
    cb		= (int)(*codebook);
	for (j=5;j<len;j++){
		//dist = MAC16_16(dist,in[j],*codebook++);
		// CRITICAL_OPTIMIZATION: This loop is not testet!
		asm __volatile__ ( "madd %0, %1" :: "r" (inVal),"r" (cb) );
		cb		= (int)(*codebook++);
		inVal	= (int)in[j+1];
	}
	codebook--;

	asm __volatile__ ( "mflo %0" : "=r" (dist) );

#ifdef FIXED_POINT
	//dist=SUB32(SHR32(E[0],1),dist);
	dist=SUB32(SHR32(eVal,1),dist);
#else
	dist=.5f*E[0]-dist;
#endif
	bestDist	= dist;
	nBest		= 0;

	for (i=1;i<entries;i++){
		spx_word32_t dist;

		//asm __volatile__ ( "bla:" );
		cb0	= (int)codebook[0];
		cb1	= (int)codebook[1];
		asm __volatile__ ( "mult %0, %1" :: "r" (inVal0),"r" (cb0) );
		cb2	= (int)codebook[2];
		asm __volatile__ ( "madd %0, %1" :: "r" (inVal1),"r" (cb1) );
		cb3	= (int)codebook[3];
		asm __volatile__ ( "madd %0, %1" :: "r" (inVal2),"r" (cb2) );
		cb4	= (int)codebook[4];
		asm __volatile__ ( "madd %0, %1" :: "r" (inVal3),"r" (cb3) );
		codebook += 5;
		asm __volatile__ ( "madd %0, %1" :: "r" (inVal4),"r" (cb4) );
		for (j=5;j<len;j++){
			//dist = MAC16_16(dist,in[j],*codebook++);
			// CRITICAL_OPTIMIZATION: This loop is not testet!
			cb		= (int)(*codebook++);
			inVal	= (int)in[j];
			asm __volatile__ ( "madd %0, %1" :: "r" (inVal),"r" (cb) );
		}
#ifdef FIXED_POINT
		eVal	= E[i];
#endif
		asm __volatile__ ( "mflo %0" : "=r" (dist) );

#ifdef FIXED_POINT
		//dist=SUB32(SHR32(E[i],1),dist);
		//dist=SUB32(SHR32(eVal,1),dist);
		eVal >>= 1;
		dist = eVal - dist;
#else
		dist=.5f*E[i]-dist;
#endif
		if ( dist < bestDist ){
			bestDist	= dist;
			nBest		= i;
		}
	}
	best_dist[0]	= bestDist;
	nbest[0]		= nBest;

#else
#error
#endif
	



#endif
}
#endif	// REPLACED_BY_OPTIMIZATION




#ifndef OVERRIDE_VQ_NBEST_SIGN
/*Finds the indices of the n-best entries in a codebook with sign*/
void vq_nbest_sign(spx_word16_t *in, const spx_word16_t *codebook, int len, int entries, spx_word32_t *E, int N, int *nbest, spx_word32_t *best_dist, char *stack)
{
   int i,j,k, sign, used;
   used=0;
   for (i=0;i<entries;i++)
   {
      spx_word32_t dist=0;
      for (j=0;j<len;j++)
         dist = MAC16_16(dist,in[j],*codebook++);
      if (dist>0)
      {
         sign=0;
         dist=-dist;
      } else
      {
         sign=1;
      }
#ifdef FIXED_POINT
      dist = ADD32(dist,SHR32(E[i],1));
#else
      dist = ADD32(dist,.5f*E[i]);
#endif
      if (i<N || dist<best_dist[N-1])
      {
         for (k=N-1; (k >= 1) && (k > used || dist < best_dist[k-1]); k--)
         {
            best_dist[k]=best_dist[k-1];
            nbest[k] = nbest[k-1];
         }
         best_dist[k]=dist;
         nbest[k]=i;
         used++;
         if (sign)
            nbest[k]+=entries;
      }
   }
}
#ifdef WIN32
#pragma warning ( disable : 4100 )
#endif
#endif
