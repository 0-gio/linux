#ifndef FFTTYPES_H_INCLUDED
#define FFTTYPES_H_INCLUDED

#if 0
/* float */
#define USE_DIV_BY_N 1

typedef float tReal;
typedef float tReal2;

#define FFT_CS_AMPL 1.0

#define FADD1(a,b) (((a)+(b)))
#define FADD2(a,b) FADD1(a,b)
#define FADD3(a,b) (((a)+(b))*(tReal)(0.5))
#define FMUL(a,b) ((a)*(b))
#define FROUND(a,b,c) (((a)+(b)+(c)))
#define FMAC(a,b,c,d) (((a)*(b)+(c)*(d)))

#define IADD1(a,b) FADD1(a,b)
#define IADD2(a,b) FADD2(a,b)
#define IADD3(a,b) FADD3(a,b)
#define IMUL(a,b)  FMUL(a,b)
#define IROUND(a,b,c) FROUND(a,b,c)
#define IMAC(a,b,c,d) FMAC(a,b,c,d)

#define DIVBYTWO(a) ((a)*(tReal)(0.5))

#endif
/* int */
#define USE_DIV_BY_N 0
typedef signed short tReal;
#if defined(__TMS320C55X__)
typedef signed long  tReal2;
#else/*--- #if defined(__TMS320C55X__) ---*/
typedef signed int  tReal2;
#endif/*--- #else ---*//*--- #if defined(__TMS320C55X__) ---*/

#define FFT_CS_SHIFT 15
#define FFT_CS_AMPL ((1<<(FFT_CS_SHIFT))-1)

#define FADD1(a,b)    (((a)+(tReal2)(b)))
#define FADD2(a,b)    (((a)+((tReal2)b)+(tReal2)shift)>>shift)
#define FMAC(a,b,c,d) ((((a)*(tReal2)(b)+(c)*(tReal2)(d))+(1L<<(FFT_CS_SHIFT+shift-1)))>>(FFT_CS_SHIFT+shift))

#define FADD3(a,b)    (((a)+(tReal2)(b)))
#define FMUL(a,b)     (((a)*(tReal2)(b)+(1L<<15))>>16)
#define FROUND(a,b,c) (((a)>>1)+(tReal2)(b)+(tReal2)(c))

#define IADD1(a,b)    FADD1(a,b)
#define IADD2(a,b)    FADD2(a,b)
#define IMAC(a,b,c,d) FMAC(a,b,c,d)
#define IADD3(a,b)    FADD3(a,b)
#define IMUL(a,b)     FMUL(a,b)
#define IROUND(a,b,c) FROUND(a,b,c)

#define DIVBYTWO(a)   (((a)+1L)>>1)

#if !defined(__TMS320C55X__) || defined(USE_AVM_FFT)
typedef struct sReverse {
    unsigned char idx;	/* Index */
    unsigned char rvx;	/* bit reverse Index */
} tReverse;

typedef struct sFft {
	int max_N;
	int tab_max_N;
	tReal *cosTab;
	tReal *sinTab;
	int	revTabLen;
	tReverse *revTab;
} tFft;

#else/*--- #if !defined(__TMS320C55X__) ---*/

typedef struct sFft {
	int	dummy;
} tFft;
#endif/*--- #else ---*//*--- #if !defined(__TMS320C55X__) ---*/

typedef struct {
	tReal re;
	tReal im;
} COMPLEX;
#endif/*--- #ifndef FFTTYPES_H_INCLUDED ---*/
