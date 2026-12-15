#if defined(__KERNEL__) || defined(__DSP__) || defined(MAINTEST)
#include "pcmroute.h"
#include "pcmroute_intern.h"
#endif/*--- #if defined(__KERNEL__) || defined(__DSP__) ---*/

#include "fftlib.h"
#include "config.h"


#ifdef NUM_EC_INSTANCES
#if NUM_EC_INSTANCES!=0

#include "ecdebug.h"
#include "fftlib.h"

#if defined(__TMS320C55X__) && !defined(USE_AVM_FFT)
#include <math.h>
#include <tms320.h>
#include <dsplib.h>
#else/*--- #if defined(__TMS320C55X__) ---*/
/* #include <stdlib.h> */

#define NYQUIST       1
#define FIRST_NO_MULT 0
#define USE_STATICS   1
#define GENHEADER     0

#if USE_STATICS
/* #include "ffttab64.h" */
#include "ffttab128.h"
/* #include "ffttab256.h" */
#else
#include <stdio.h>
#include <assert.h>
#include <math.h>
#include <memory.h>
#include <string.h>
#include <malloc.h>
#endif

/* N must be Power of 2 */
#if USE_STATICS

static void DigitReverse( tFft *fft, int radix, COMPLEX *data, int N )
{
	COMPLEX t;
	int i, j, k, tablen = fft->revTabLen;
	tReverse *tab = fft->revTab;

	if( tab ) {
		for( k=0 ; k<tablen ; k++ ) {
			i = tab[k].idx;
			j = tab[k].rvx;
			t = data[i];
			data[i] = data[j];
			data[j] = t;
		}
	}
    radix = radix;
    N = N;
}

tFft *FftInit( int max_N, int real )
{
	switch(max_N) {
		/* case  64: return &Fft64; */
		case 128: return &Fft128;
		/* case 256: return &Fft256; */
	}
    real = real;
	return (tFft *)0;
}

void FftDeinit( tFft *fft )
{
    fft = fft;
}

#else

static void DigitReverse( tFft *fft, int radix, COMPLEX *data, int N )
{
	COMPLEX t;
	int i, j, k;

	assert(radix==2);

	if( fft->revTab ) {
		for( k=0 ; k<fft->revTabLen ; k++ ) {
			i = fft->revTab[k].idx;
			j = fft->revTab[k].rvx;
			/* printf( "swap %02x <-> %02x\n", i, j ); */
			t = data[i];
			data[i] = data[j];
			data[j] = t;
		}
	}
	else {
		for( i=j=1 ; i<N ; i++ ) {
			if( i < j ) {
				/*printf( "swap %02x <-> %02x\n", i-1, j-1 );*/
				t = data[i-1];
				data[i-1] = data[j-1];
				data[j-1] = t;
			}

			k = N / radix;
			while( k*(radix-1)<j ) {
				j-=k*(radix-1);
				k/=radix;
			}
			j+=k;
		}
	}
}

/* call with tab=NULL to exermine number of table entries needed */
static int GenDigitReverse( int radix, struct sReverse *tab, int N )
{
	int i, j, k, count=0;

	for( i=j=1 ; i<N ; i++ ) {
		if( i < j ) {
			count++;
			if( tab ) {
				/*printf( "swap %02x <-> %02x\n", i-1, j-1 );*/
				tab->idx = i-1;
				tab->rvx = j-1;
				tab++;
			}
		}

		k = N / radix;
		while( k*(radix-1)<j ) {
			j-=k*(radix-1);
			k/=radix;
		}
		j+=k;
	}

	return count;
}

static tReal cosinus( int x, int N )
{
	return (tReal)(cos(2.0*PI*(double)x/(double)N) * FFT_CS_AMPL);
}

/* api */
tFft *FftInit( int max_N, int real )
{
	int i, n;
	tReal *tab = 0;
	tFft *fft = NULL;
	int allocsize=0;
	int tab_max_N = max_N;

	/* max_N must be even */
	assert( !(max_N & 1) );

	if( real ) {
		tab_max_N*=2;
	}
	n = tab_max_N>>1;
	n = n + (n>>1);

	/* memory allocation */
	allocsize  = sizeof(tFft);
	allocsize += n*sizeof(tReal); /* CoSinus Table */
	allocsize += GenDigitReverse( 2, NULL, tab_max_N ) * sizeof(tReverse);

	fft = malloc( allocsize );
	if( !fft )
		return NULL;

	/* initial */
	memset( fft, 0, sizeof(tFft) );
	fft->max_N = max_N;
	fft->tab_max_N = tab_max_N;
	tab = (tReal*)(fft + 1);
	fft->cosTab = tab;
	fft->sinTab = fft->cosTab + (tab_max_N>>2);
	fft->revTab = (tReverse*)(tab + n);

	/* generate tables */
	/* digit reverse */
	fft->revTabLen = GenDigitReverse( 2, fft->revTab, max_N );
	/* CoSinus */
	for( i=0 ; i<n ; i++ ) {
		tab[i] = cosinus( i, tab_max_N );
	}

#if GENHEADER
	/* output of Init to C-File */
	{
		char tmp[256], *p;
		char path[256];
		FILE *fp = NULL;
		strcpy(path,"../fftlib/");
		sprintf(tmp,"ffttab%d.h",fft->max_N);
		strcat(path,tmp);
		fp = fopen(path, "wt");
		if( fp ) {
			for(i=0,p=tmp ; *p ; i++,p++){ if( *p=='.' ) { *p='_'; break; } }
			fprintf(fp,"#ifndef %s_included\n",tmp);
			fprintf(fp,"#define %s_included\n",tmp);

//			fprintf(fp,"\ntypedef short tReal;\n");

			fprintf(fp,"\nstatic tReal FftCoSinusTab%d[] = {\n",fft->max_N,n+1);
			for( i=0 ; i<n-1 ; i++ ) {
				fprintf(fp," %6d,",fft->cosTab[i]);
				if( !((i+1)%8) ) fprintf(fp,"\n");
			}
			fprintf(fp," %6d\n",tab[i]);
			fprintf(fp,"};\n");

//			fprintf(fp,"\ntypedef struct sReverse {\n");
//			fprintf(fp,"    int idx;	/* Index */\n");
//			fprintf(fp,"    int rvx;	/* bit reverse Index */\n");
//			fprintf(fp,"} tReverse;\n");

			fprintf(fp,"\nstatic tReverse FftRevTab%d[] = {\n",fft->max_N,fft->revTabLen);
			for( i=0 ; i<fft->revTabLen-1 ; i++ ) {
				fprintf(fp," { %4d,%4d },",fft->revTab[i].idx,fft->revTab[i].rvx);
				if( !((i+1)%4) ) fprintf(fp,"\n");
			}
			fprintf(fp," { %4d,%4d }\n",fft->revTab[i].idx,fft->revTab[i].rvx);
			fprintf(fp,"};\n");

//			fprintf(fp,"typedef struct sFft {\n");
//			fprintf(fp,"	int    max_N;\n");
//			fprintf(fp,"	tReal *cosTab;\n");
//			fprintf(fp,"	tReal *sinTab;\n");
//			fprintf(fp,"	int	revTabLen;\n");
//			fprintf(fp,"	tReverse *revTab;\n");
//			fprintf(fp,"} tFft;\n");

			fprintf(fp,"\nstatic tFft Fft%d = {\n",fft->max_N);
			fprintf(fp,"	%d,\n",fft->max_N);
			fprintf(fp,"	%d,\n",fft->tab_max_N);
			fprintf(fp,"	FftCoSinusTab%d,\n",fft->max_N);
			fprintf(fp,"	FftCoSinusTab%d + (%d>>2),\n",fft->max_N,fft->tab_max_N);
			fprintf(fp,"	%d,\n",fft->revTabLen);
			fprintf(fp,"	FftRevTab%d\n",fft->max_N);
			fprintf(fp,"};\n");

			fprintf(fp,"\n#endif\n");
			fclose(fp);
		}
	}
#endif

	return fft;
}

void FftDeinit( tFft *fft )
{
	free( fft );
}

#endif /* USE_STATICS */

#if USE_STATICS
#define WR(x) (costab[x])
#define WI(x) (sintab[x])
#else
#define WR(x) TabMax(costab,(x))
#define WI(x) TabMax(sintab,(x))
static int max_ia = 0;
static tReal TabMax(tReal *tab, int x) { if( x>max_ia ) max_ia=x; return tab[x]; }
#endif
#define RE(i) (data[i].re)
#define IM(i) (data[i].im)

#if 1
static int fs[8] = {1,0,1,0,1,0,1,0};
static int is[8] = {1,1,1,1,0,0,0,0};
#else
static int fs[8] = {1,0,1,0,1,0,1,0};
static int is[8] = {1,0,1,0,1,0,1,0};
#endif

#if 0
static void FSplitRadixFft( tFft *fft, COMPLEX *data, int N, int M )
{
	int n1, n2, ia, ie, i, j, k;
	int i1, i2, i3, is, ip, j0, jt, jd, js, jss;
	tReal *costab = fft->cosTab;
	tReal *sintab = fft->sinTab;
	tReal2 C1, S1, C3, S3, R1, R2, R3, R4, R5;

	n1 = N;
	n2 = N/2;
	ip = 0;
	is = 1;
	ie = fft->tab_max_N / N;

	for( k=0 ; k < M-1 ; k++ ) {
		jd = n1+n2;
		n1 = n2;
		n2 = n2 / 2;
		j0 = n1*ip;
		ip = 1-ip;
		ia = 0;
		for( j=j0 ; j<N ; j+=jd ) {
			js = 0;
			jt = j+n2;
			for( i=j ; i<jt ; i++ ) {
				jss = js*is;
				js++;
				C1 = WR(jss*ie);
				C3 = WR(3*jss*ie);
				S1 = WI(jss*ie);
				S3 = WI(3*jss*ie);
				i1 = i +n2;
				i2 = i1+n2;
				i3 = i2+n2;

				R1     = RE(i ) + RE(i2);
				R2     = RE(i ) - RE(i2);
				R3     = RE(i1) - RE(i3);
				RE(i2) = RE(i1) + RE(i3);
				RE(i1) = R1;

				R1     = IM(i ) + IM(i2);
				R4     = IM(i ) - IM(i2);
				R5     = IM(i1) - IM(i3);
				IM(i2) = IM(i1) + IM(i3);
				IM(i1) = R1;

				R1 = R2 - R5;
				R2 = R2 + R5;
				R5 = R4 + R3;
				R4 = R4 - R3;

				RE(i ) = C1 * R1 + S1 * R5;
				IM(i ) = C1 * R5 - S1 * R1;
				RE(i3) = C3 * R2 + S3 * R4;
				IM(i3) = C3 * R4 - S3 * R2;
			}
		}
		is+=is;
	}

	j0 = 1-ip;
	for( i=j0 ; i<N ; i+=3 ) {
		i1 = i+1;
		R1     = RE(i) + RE(i1);
		RE(i1) = RE(i) - RE(i1);
		RE(i ) = R1;
		R1     = IM(i) + IM(i1);
		IM(i1) = IM(i) - IM(i1);
		IM(i ) = R1;
	}
}
#endif

static void FRadix2Fft( tFft *fft, COMPLEX *data, int N )
{
	// data: am Anfang nur 12 Bits

	int n1, n2, ia, ie, i, j, k, l, m;
	const int radix = 2;
	tReal *costab = fft->cosTab;
	tReal *sintab = fft->sinTab;
	tReal2 C, S, XT, YT;

	n2 = N;
	ie = fft->tab_max_N / N;

	for( m=0, k=N ; k > radix-1 ; k/=radix, m++ ) {	// k = N wird jedes Mal halbiert
		int shift = fs[m];
		n1 = n2;
		n2 /= radix;
//		printf("m:%d k:%d n1=%d n2=%d\n",m,k,n1,n2);
#if FIRST_NO_MULT
		for( i=0 ; i<N ; i+=n1 ) {
			l = i+n2;
			XT    = (tReal2)FADD2(RE(i),-RE(l)); //RE(i) - RE(l);
			RE(i) = (tReal )FADD2(RE(i),+RE(l)); //RE(i) + RE(l);
			YT    = (tReal2)FADD2(IM(i),-IM(l)); //IM(i) - IM(l);
			IM(i) = (tReal )FADD2(IM(i),+IM(l)); //IM(i) + IM(l);
			RE(l) = (tReal )XT;
			IM(l) = (tReal )YT;
		}
		ia = ie;
		for( j=1 ; j<n2 ; j++ ) {
#else
		ia = 0;
		for( j=0 ; j<n2 ; j++ ) {	// n2 = 64, 32, 16, 8, 4, 2, 1
#endif

			C = WR(ia);	// 16 Bit signed
			S = WI(ia);	// 16 Bit signed
			ia+=ie;

//typedef signed long  tReal2;
//#define FADD1(a,b)    (((a)+(tReal2)(b)))
//#define FADD2(a,b)    (((a)+((tReal2)b)+(tReal2)shift)>>shift)
// shift = fs[m] = 0: FADD2(a,b)  =  ((a)+((tReal2)b)+)
// shift = fs[m] = 1: FADD2(a,b)  =  (((a)+((tReal2)b)+(tReal2)1)>>1)	// Rechtsshift mit Rundung
//static int fs[8] = {1,0,1,0,1,0,1,0};


//#define FMAC(a,b,c,d) ((  ((a)*(tReal2)(b)+(c)*(tReal2)(d))  +(1L<<(FFT_CS_SHIFT+shift-1)))>>(FFT_CS_SHIFT+shift))
//					  ( R + (1L<<(FFT_CS_SHIFT+shift-1))) >> (FFT_CS_SHIFT+shift)
// shift = fs[m] = 0:	( R + ( 1 << ( 15 + 0 - 1 ) ) ) >> ( 15 + 0 )
//						( R + ( 1 << 14 ) )				>> 15
//						15 Stellen wegshiften mit Rundung
// shift = fs[m] = 1:	( R + ( 1 << ( 15 + 1 - 1 ) ) ) >> ( 15 + 1 )
//						( R + ( 1 << 15 ) )				>> 16
//						16 Stellen wegshiften mit Rundung

//#define FFT_CS_SHIFT 15


			for( i=j ; i<N ; i+=n1 ) {	//	n1/n2 = 128,64		64,32	32,16	16,8
#if CHECK_OPTIMIZED_AVM_FFT
				long cmpRe;
				long cmpIm;
#endif
				l = i+n2;
				XT    = (tReal2)FADD1(RE(i),-RE(l)); //RE(i) - RE(l);	// ein Bit kommt hinzu
				RE(i) = (tReal )FADD2(RE(i),+RE(l)); //RE(i) + RE(l);	// für shift = 0 kommt ein Bit hinzu, für 1 keins
				YT    = (tReal2)FADD1(IM(i),-IM(l)); //IM(i) - IM(l);	// unterliegt im ersten Durchlauf keinem Shift
																		// => 32-Bit-Zahl kann entstehen
				IM(i) = (tReal )FADD2(IM(i),+IM(l)); //IM(i) + IM(l);
#if DONT_USE_OPTIMIZED_AVM_FFT	// orig
				RE(l) = (tReal )FMAC(C,XT,-S,YT);    //C*XT - S*YT;
				IM(l) = (tReal )FMAC(S,XT,+C,YT);    //S*XT + C*YT;
#	if CHECK_OPTIMIZED_AVM_FFT
				cmpRe = RE(l);
				cmpIm = IM(l);
#	endif
#else
#	if defined(__TMS320C55X__)
				{
					// using C55 intrinsics
					short int 	c	= (short int)C;
					short int 	s	= (short int)S;
					short int 	xt	= (short int)XT;
					short int 	yt	= (short int)YT;
					long		acc0	= _smac( 0,			c,	xt ) >> 1;
					long		acc1	= _smac( acc0 << 1,  -s, yt ) >> 1;
					long		acc2	= ( acc1 +(1L<<(FFT_CS_SHIFT+shift-1)) ) >> (FFT_CS_SHIFT+shift);
					RE(l)	= acc2;
					acc0	= _smac( 0,			s, xt ) >> 1;
					acc1	= _smac( acc0 << 1, c, yt ) >> 1;
					acc2	= ( acc1 +(1L<<(FFT_CS_SHIFT+shift-1)) ) >> (FFT_CS_SHIFT+shift);
					IM(l)	= acc2;
				}
#	else
				RE(l) = (tReal )FMAC(C,XT,-S,YT);    //C*XT - S*YT;
				IM(l) = (tReal )FMAC(S,XT,+C,YT);    //S*XT + C*YT;
#	endif
#endif



#if CHECK_OPTIMIZED_AVM_FFT	&& defined(__TMS320C55X__)
				{
					short int 	c		= (short int)C;
					short int 	s		= (short int)S;
					short int 	xt		= (short int)XT;
					short int 	yt		= (short int)YT;
// Test RE(l)
					long		acc0	= _smac( 0,			c,	xt ) >> 1;
					long		acc1	= _smac( acc0 << 1,  -s, yt ) >> 1;
					long		acc2	= ( acc1 +(1L<<(FFT_CS_SHIFT+shift-1)) ) >> (FFT_CS_SHIFT+shift);
					if( acc2 != cmpRe )
					{
//#define FMAC(a,b,c,d) ((  ((a)*(tReal2)(b)+(c)*(tReal2)(d))  +(1L<<(FFT_CS_SHIFT+shift-1)))>>(FFT_CS_SHIFT+shift))
//						RE(l) = (tReal )FMAC(C,XT,-S,YT);    //C*XT - S*YT;
						long LongXT	= (tReal2)XT;
						long Acc0	= C * (tReal2)XT;
						long LongYT = (tReal2)YT;
						long M		= (-S) * (tReal2)YT;
						long Acc1	= Acc0 + M;
						long Cmp0	= Acc1 +(1L<<(FFT_CS_SHIFT+shift-1));
						long Cmp1	= Cmp0 >> (FFT_CS_SHIFT+shift);
					}

// Test IM(l)
					acc0	= _smac( 0,			s, xt ) >> 1;
					acc1	= _smac( acc0 << 1, c, yt ) >> 1;
					acc2	= ( acc1 +(1L<<(FFT_CS_SHIFT+shift-1)) ) >> (FFT_CS_SHIFT+shift);
					if( acc2 != cmpIm )
					{
//#define FMAC(a,b,c,d) ((  ((a)*(tReal2)(b)+(c)*(tReal2)(d))  +(1L<<(FFT_CS_SHIFT+shift-1)))>>(FFT_CS_SHIFT+shift))
//						RE(l) = (tReal )FMAC(C,XT,-S,YT);    //C*XT - S*YT;
						long LongXT	= (tReal2)XT;
						long Acc0	= S * (tReal2)XT;
						long LongYT = (tReal2)YT;
						long M		= C * (tReal2)YT;
						long Acc1	= Acc0 + M;
						long Cmp0	= Acc1 +(1L<<(FFT_CS_SHIFT+shift-1));
						long Cmp1	= Cmp0 >> (FFT_CS_SHIFT+shift);
					}


				}
#endif

			}


		}

		ie *= radix;
	}

	DigitReverse(fft,2,data,N);
}

#if 0
static void FRadix2Fft_orig( tFft *fft, COMPLEX *data, int N )
{
	// data: am Anfang nur 12 Bits

	int n1, n2, ia, ie, i, j, k, l, m;
	const int radix = 2;
	tReal *costab = fft->cosTab;
	tReal *sintab = fft->sinTab;
	tReal2 C, S, XT, YT;

	n2 = N;
	ie = fft->tab_max_N / N;

	for( m=0, k=N ; k > radix-1 ; k/=radix, m++ ) {	// k = N wird jedes Mal halbiert
		int shift = fs[m];
		n1 = n2;
		n2 /= radix;
//		printf("m:%d k:%d n1=%d n2=%d\n",m,k,n1,n2);
#if FIRST_NO_MULT
		for( i=0 ; i<N ; i+=n1 ) {
			l = i+n2;
			XT    = (tReal2)FADD2(RE(i),-RE(l)); //RE(i) - RE(l);
			RE(i) = (tReal )FADD2(RE(i),+RE(l)); //RE(i) + RE(l);
			YT    = (tReal2)FADD2(IM(i),-IM(l)); //IM(i) - IM(l);
			IM(i) = (tReal )FADD2(IM(i),+IM(l)); //IM(i) + IM(l);
			RE(l) = (tReal )XT;
			IM(l) = (tReal )YT;
		}
		ia = ie;
		for( j=1 ; j<n2 ; j++ ) {
#else
		ia = 0;
		for( j=0 ; j<n2 ; j++ ) {	// n2 = 64, 32, 16, 8, 4, 2, 1
#endif
			C = WR(ia);	// 16 Bit signed
			S = WI(ia);	// 16 Bit signed
			ia+=ie;


			for( i=j ; i<N ; i+=n1 ) {	//	n1/n2 = 128,64		64,32	32,16	16,8
				l = i+n2;
				XT    = (tReal2)FADD1(RE(i),-RE(l)); //RE(i) - RE(l);	// ein Bit kommt hinzu
				RE(i) = (tReal )FADD2(RE(i),+RE(l)); //RE(i) + RE(l);	// für shift = 0 kommt ein Bit hinzu, für 1 keins
				YT    = (tReal2)FADD1(IM(i),-IM(l)); //IM(i) - IM(l);
				IM(i) = (tReal )FADD2(IM(i),+IM(l)); //IM(i) + IM(l);
				RE(l) = (tReal )FMAC(C,XT,-S,YT);    //C*XT - S*YT;
				IM(l) = (tReal )FMAC(S,XT,+C,YT);    //S*XT + C*YT;
			}
		}

		ie *= radix;
	}

	DigitReverse(fft,2,data,N);
}
#endif


static void IRadix2Fft( tFft *fft, COMPLEX *data, int N )
{
	int n1, n2, ia, ie, i, j, k, l, m;
	const int radix = 2;
	tReal *costab = fft->cosTab;
	tReal *sintab = fft->sinTab;
	tReal2 C, S, XT, YT;

	n2 = N;
	ie = fft->tab_max_N / N;

	for( m=0, k=N ; k > radix-1 ; k/=radix, m++ ) {
		int shift = !is[m];
		n1 = n2;
		n2 /= radix;
#if FIRST_NO_MULT
		for( i=0 ; i<N ; i+=n1 ) {
			l = i+n2;
			XT    = (tReal2)IADD2(RE(i),-RE(l)); //RE(i) - RE(l);
			RE(i) = (tReal )IADD2(RE(i),+RE(l)); //RE(i) + RE(l);
			YT    = (tReal2)IADD2(IM(i),-IM(l)); //IM(i) - IM(l);
			IM(i) = (tReal )IADD2(IM(i),+IM(l)); //IM(i) + IM(l);
			RE(l) = (tReal )XT;
			IM(l) = (tReal )YT;
		}
		ia = ie;
		for( j=1 ; j<n2 ; j++ ) {
#else
		ia = 0;
		for( j=0 ; j<n2 ; j++ ) {
#endif
			C =  WR(ia);
			S = -WI(ia);
			ia+=ie;

			for( i=j ; i<N ; i+=n1 ) {
				l = i+n2;
				XT    = (tReal2)IADD1(RE(i),-RE(l)); //RE(i) - RE(l);
				RE(i) = (tReal )IADD2(RE(i),+RE(l)); //RE(i) + RE(l);
				YT    = (tReal2)IADD1(IM(i),-IM(l)); //IM(i) - IM(l);
				IM(i) = (tReal )IADD2(IM(i),+IM(l)); //IM(i) + IM(l);

#if DONT_USE_OPTIMIZED_AVM_FFT	// orig
				RE(l) = (tReal )IMAC(C,XT,-S,YT);    //C*XT - S*YT;
				IM(l) = (tReal )IMAC(S,XT,+C,YT);    //S*XT + C*YT;
#else
#	if defined(__TMS320C55X__)
				{
					// using C55 intrinsics
					short int 	c	= (short int)C;
					short int 	s	= (short int)S;
					short int 	xt	= (short int)XT;
					short int 	yt	= (short int)YT;
					long		acc0	= _smac( 0,			c,	xt ) >> 1;
					long		acc1	= _smac( acc0 << 1,  -s, yt ) >> 1;
					long		acc2	= ( acc1 +(1L<<(FFT_CS_SHIFT+shift-1)) ) >> (FFT_CS_SHIFT+shift);
					RE(l)	= acc2;
					acc0	= _smac( 0,			s, xt ) >> 1;
					acc1	= _smac( acc0 << 1, c, yt ) >> 1;
					acc2	= ( acc1 +(1L<<(FFT_CS_SHIFT+shift-1)) ) >> (FFT_CS_SHIFT+shift);
					IM(l)	= acc2;
				}
#	else
				RE(l) = (tReal )IMAC(C,XT,-S,YT);    //C*XT - S*YT;
				IM(l) = (tReal )IMAC(S,XT,+C,YT);    //S*XT + C*YT;
#	endif
#endif
			}
		}

		ie *= radix;
	}

	DigitReverse(fft,2,data,N);
}

#if 0
static void IRadix2Fft_orig( tFft *fft, COMPLEX *data, int N )
{
	int n1, n2, ia, ie, i, j, k, l, m;
	const int radix = 2;
	tReal *costab = fft->cosTab;
	tReal *sintab = fft->sinTab;
	tReal2 C, S, XT, YT;

	n2 = N;
	ie = fft->tab_max_N / N;

	for( m=0, k=N ; k > radix-1 ; k/=radix, m++ ) {
		int shift = !is[m];
		n1 = n2;
		n2 /= radix;
#if FIRST_NO_MULT
		for( i=0 ; i<N ; i+=n1 ) {
			l = i+n2;
			XT    = (tReal2)IADD2(RE(i),-RE(l)); //RE(i) - RE(l);
			RE(i) = (tReal )IADD2(RE(i),+RE(l)); //RE(i) + RE(l);
			YT    = (tReal2)IADD2(IM(i),-IM(l)); //IM(i) - IM(l);
			IM(i) = (tReal )IADD2(IM(i),+IM(l)); //IM(i) + IM(l);
			RE(l) = (tReal )XT;
			IM(l) = (tReal )YT;
		}
		ia = ie;
		for( j=1 ; j<n2 ; j++ ) {
#else
		ia = 0;
		for( j=0 ; j<n2 ; j++ ) {
#endif
			C =  WR(ia);
			S = -WI(ia);
			ia+=ie;

			for( i=j ; i<N ; i+=n1 ) {
				l = i+n2;
				XT    = (tReal2)IADD1(RE(i),-RE(l)); //RE(i) - RE(l);
				RE(i) = (tReal )IADD2(RE(i),+RE(l)); //RE(i) + RE(l);
				YT    = (tReal2)IADD1(IM(i),-IM(l)); //IM(i) - IM(l);
				IM(i) = (tReal )IADD2(IM(i),+IM(l)); //IM(i) + IM(l);
				RE(l) = (tReal )IMAC(C,XT,-S,YT);    //C*XT - S*YT;
				IM(l) = (tReal )IMAC(S,XT,+C,YT);    //S*XT + C*YT;
			}
		}

		ie *= radix;
	}

	DigitReverse(fft,2,data,N);
}
#endif

static inline void ForwardReal( tFft *fft, COMPLEX *data, int N )
{
	tReal *costab=fft->cosTab;
	tReal *sintab=fft->sinTab;
	int p0, pn, ia, ie;
	tReal2 C, S;
    tReal2 h1r, h1i, h2r, h2i, tmp1r, tmp1i, tmp2r, tmp2i;

	ie = fft->tab_max_N / N;
	ia = ie;
    p0 = 1;
    pn = N/2 - 1;

    do {
		C =  WR(ia);
		S = -WI(ia);

		h1r = FADD3(+RE(p0),+RE(pn));
        h1i = FADD3(+IM(p0),-IM(pn));
        h2r = FADD3(+IM(p0),+IM(pn));
        h2i = FADD3(-RE(p0),+RE(pn));

        tmp1r = FMUL(C,h2r);
        tmp1i = FMUL(C,h2i);
        tmp2r = FMUL(S,h2i);
        tmp2i = FMUL(S,h2r);

        RE(p0) = (tReal)FROUND( h1r, + tmp1r, + tmp2r );
        IM(p0) = (tReal)FROUND( h1i, + tmp1i, - tmp2i );
        RE(pn) = (tReal)FROUND( h1r, - tmp1r, - tmp2r );
        IM(pn) = (tReal)FROUND(-h1i, + tmp1i, - tmp2i );
#if 0
		printf("[%6d,%6d],%4d,%4d,%4d,%4d,%4d,%4d,%4d,%4d->%4d,%4d,%4d,%4d\n",
			C,S,h1r, h1i, h2r, h2i, tmp1r, tmp1i, tmp2r, tmp2i,
			RE(p0),IM(p0),RE(pn),IM(pn)
		);
#endif
		ia+=ie;
    } while (++p0 < --pn);

	IM(p0) = - IM(p0);  /* p0 == pn */
#if NYQUIST
    RE(0) = (tReal)((h1r=RE(0)) + IM(0));
    IM(0) = (tReal)( h1r        - IM(0));
#endif
}

static inline void InverseReal( tFft *fft, COMPLEX *data, int N )
{
	tReal *costab=fft->cosTab;
	tReal *sintab=fft->sinTab;
	int p0, pn, ia, ie;
	tReal2 C, S;
    tReal2 h1r, h1i, h2r, h2i, tmp1r, tmp1i, tmp2r, tmp2i;

	ie = fft->tab_max_N / N;
	ia = ie;
    p0 = 1;
    pn = N/2 - 1;

    do {
		C = -WR(ia);
		S = -WI(ia);

		h1r = IADD3(+RE(p0),+RE(pn));
        h1i = IADD3(+IM(p0),-IM(pn));
        h2r = IADD3(+IM(p0),+IM(pn));
        h2i = IADD3(-RE(p0),+RE(pn));

        tmp1r = IMUL(C,h2r);
        tmp1i = IMUL(C,h2i);
        tmp2r = IMUL(S,h2i);
        tmp2i = IMUL(S,h2r);

        RE(p0) = (tReal)IROUND( h1r, + tmp1r, + tmp2r );
        IM(p0) = (tReal)IROUND( h1i, + tmp1i, - tmp2i );
        RE(pn) = (tReal)IROUND( h1r, - tmp1r, - tmp2r );
        IM(pn) = (tReal)IROUND(-h1i, + tmp1i, - tmp2i );
#if 0
		printf("[%6d,%6d],%4d,%4d,%4d,%4d,%4d,%4d,%4d,%4d->%4d,%4d,%4d,%4d\n",
			C,S,h1r, h1i, h2r, h2i, tmp1r, tmp1i, tmp2r, tmp2i,
			RE(p0),IM(p0),RE(pn),IM(pn)
		);
#endif
		ia+=ie;
    } while (++p0 < --pn);

	IM(p0) = - IM(p0);  /* p0 == pn */
#if NYQUIST
    RE(0) = (tReal)((h1r=RE(0)) + IM(0));
    IM(0) = (tReal)( h1r        - IM(0));
	RE(0) = (tReal)(DIVBYTWO(RE(0)));
	IM(0) = (tReal)(DIVBYTWO(IM(0)));
#endif
}

static void CopyIfNotEqual( COMPLEX *DataOut, COMPLEX *DataIn, int N )
{
	int i;
	if( DataOut!=DataIn ) {
		for( i=0 ; i<N ; i++ ) {
			DataOut[i] = DataIn[i];
		}
	}
}


#if USE_DIV_BY_N
static void DivByN( COMPLEX *DataOut, COMPLEX *DataIn, int N )
{
	int i;
	for( i=0 ; i<N ; i++ ) {
		DataOut[i].re = DataIn[i].re / (tReal)N;
		DataOut[i].im = DataIn[i].im / (tReal)N;
	}
}
#else
#define DivByN(a,b,c) CopyIfNotEqual(a,b,c)
#endif

/* exported functions */
/* complex fft */
void ForwardFft( tFft *fft, COMPLEX *DataOut, COMPLEX *DataIn, int N )
{
	CopyIfNotEqual( DataOut, DataIn, N );
//	FSplitRadixFft( fft, DataOut, N, 7 );
	FRadix2Fft( fft, DataOut, N );
//	printf( "ForwardFft: max_ia = %d\n", max_ia );
}

void InverseFft( tFft *fft, COMPLEX *DataOut, COMPLEX *DataIn, int N )
{
	DivByN( DataOut, DataIn, N );
	IRadix2Fft( fft, DataOut, N );
//	printf( "InverseFft: max_ia = %d\n", max_ia );
}
#endif/*--- #else ---*//*--- #if defined(__TMS320C55X__) ---*/

/* real fft by pre/post processing of complex fft  */
void ForwardRFft( tFft *fft, COMPLEX *DataOut, COMPLEX *DataIn, int N )
{
#if defined(__TMS320C55X__) && !defined(USE_AVM_FFT)
#define SCALE_RFFT 3
    int i;
    DATA *pi = (DATA *)DataIn, *po = (DATA *)DataOut;
#if !defined(NDEBUG)
    if((int)DataIn  & 0x1) EC_DBG(("Alignment Error %d\n", __LINE__));
    if((int)DataOut & 0x1) EC_DBG(("Alignment Error %d\n", __LINE__));
#endif/*--- #if !defined(NDEBUG) ---*/
	asm("   BSET	SATD");
    for(i = 0; i < N; i++) {
        *po++ = (*pi++ << SCALE_RFFT);
    }
	asm("   BCLR	SATD");
    rfft((DATA *)DataOut, N, SCALE);
    po = (DATA *)DataOut;
	asm("   BSET	SATD");
    for(i = 0; i < N; i++) {
        *po++ <<= 4 - SCALE_RFFT;
    }
	asm("   BCLR	SATD");
#else/*--- #if !defined(__TMS320C55X__) ---*/

	CopyIfNotEqual( DataOut, DataIn, N/2 );
	FRadix2Fft( fft, DataOut, N/2 );
	ForwardReal( fft, DataOut, N );
#endif/*--- #else ---*//*--- #if !defined(__TMS320C55X__) ---*/
//	printf( "ForwardRFft: max_ia = %d\n", max_ia );
}


/*--------------------------------------------------------------------------------*\
 * ret: Anzahl der Ovr
\*--------------------------------------------------------------------------------*/
int InverseRFft( tFft *fft, COMPLEX *DataOut, COMPLEX *DataIn, int N )
{
    int ovr_cnt = 0;
#if defined(__TMS320C55X__) && !defined(USE_AVM_FFT)
// wieder um 3 hochshiften
#define SCALE_IRFFT 3
    int i;
    DATA *pi = (DATA *)DataIn, *po = (DATA *)DataOut;
#	if !defined(NDEBUG)
 	   if((int)DataIn  & 0x1) EC_DBG(("Alignment Error %d\n", __LINE__));
 	   if((int)DataOut & 0x1) EC_DBG(("Alignment Error %d\n", __LINE__));
#	endif/*--- #if !defined(NDEBUG) ---*/
	asm("   BSET	SATD");
    for(i = 0; i < N; i++) {
        tReal2 v;
        v = *pi++;
#	if !defined(NDEBUG)
	       if(v > 4095) {
	           ovr_cnt++;
	           EC_DBG(("<iovl %ld>", v));
	       } else if(v < -4096) {
	           ovr_cnt++;
	           EC_DBG(("<iovl %ld>", v));
	       }
#	endif/*--- #if !defined(NDEBUG) ---*/
        *po++ = (v << SCALE_IRFFT);
    }
	asm("   BCLR	SATD");
    rifft((DATA *)DataOut, N, SCALE);
    po = (DATA *)DataOut;
	asm("   BSET	SATD");
    for(i = 0; i < N; i++) {
#		if ADJUST_TI_FFT
    	    *po++ <<= 5 - SCALE_IRFFT;
#		else
    	    *po++ <<= 4 - SCALE_IRFFT;
#		endif
	 }
		asm("   BCLR	SATD");
#else/*--- #if !defined(__TMS320C55X__) ---*/
	DivByN( DataOut, DataIn, N/2 );
	InverseReal( fft, DataOut, N );
	IRadix2Fft( fft, DataOut, N/2 );
#endif/*--- #else ---*//*--- #if !defined(__TMS320C55X__) ---*/
    return ovr_cnt;
}

#endif /* #if NUM_EC_INSTANCES!=0 */
#endif /* #ifdef NUM_EC_INSTANCES */

#if defined(FFT_TEST)

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FFT_POINT    128
#define FFT_DATALEN  (FFT_POINT * 2)

extern int sample_load(char *file, unsigned int type, unsigned int blksize, void (*sample_parsed)(short *buf, unsigned smp_cnt));
tFft *pfft;
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void sample_parsed(short *buf, unsigned smp_cnt) {
    int i, cnt;
    COMPLEX DataOut[FFT_POINT];
    short *DataIn = buf;

    for(i = 0; i < FFT_DATALEN; i++) {
        printf("[%d]%d\n", i, DataIn[i]);
        DataIn[i] >>= 4;
    }
    memset(DataOut, 0, sizeof(DataOut));
    ForwardRFft(pfft, DataOut, (COMPLEX *)DataIn, FFT_DATALEN);

    printf("\nrfft\n");
    cnt = 0;
    for(i = 0; i < FFT_DATALEN; i++) {
        printf("% -6d, ", ((short *)DataOut)[i]);
        if(++cnt == 8) {
            cnt = 0;
            printf("\n");
        }
    }
    printf("\nrifft\n");
    for(i = 0; i < FFT_DATALEN; i++) {
        DataIn[i] >>= 1;
    }
	InverseRFft(pfft, DataOut, (COMPLEX *)DataIn, FFT_DATALEN);
    cnt = 0;
    for(i = 0; i < FFT_DATALEN; i++) {
        printf("% -6d, ", ((short *)DataOut)[i]);
        if(++cnt == 8) {
            cnt = 0;
            printf("\n");
        }
    }
}
/*--------------------------------------------------------------------------------*\
  gcc src/fft.c src/sample_parse.c -I include -DNUM_EC_INSTANCES=1 -DFFT_TEST -Wall -O0 -ggdb -o fft
\*--------------------------------------------------------------------------------*/
int main(int argc, char **argv) {
    unsigned smp_cnt;
    char *file = "../sample.pcm";
    pfft = FftInit( FFT_POINT, 1);

    if(argc > 2) {
        file = argv[1];
    }
    smp_cnt = sample_load(file, 1, FFT_DATALEN , sample_parsed);
    printf("readed samples: %d\n", smp_cnt);
    return 0;
}
#endif/*--- #if defined(FFT_TEST) ---*/
