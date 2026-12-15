#ifndef INTECHO_H_INCLUDED
#define INTECHO_H_INCLUDED

#include "echok.h"

#include "fftlib.h"

#define FLMS_BLOCK_LEN    (128)
#define FLMS_FFT_LEN      (2*FLMS_BLOCK_LEN)
#define COMPLEX_FFT_LEN   (FLMS_FFT_LEN>>1)
#define POWER_LEN         ((FLMS_FFT_LEN>>1)+1)
#define DELAYLEN          (4*FLMS_BLOCK_LEN)

typedef struct int_echo_flms {
	tFft *fft;
	COMPLEX X[COMPLEX_FFT_LEN];
    tReal   x[FLMS_FFT_LEN];
    tReal   y[FLMS_FFT_LEN];
    int     Px[POWER_LEN];  // FFT/2 +1 fuer Nyquist
    int     P;          
	COMPLEX W[COMPLEX_FFT_LEN];
} INT_ECHO_FLMS;

typedef struct ecvars {
    unsigned bkanal;

	unsigned CntPULS;
	unsigned DoPULS;
    
    tReal TmpRx[FLMS_BLOCK_LEN];
	unsigned TmpRxWritePos;
    tReal *TmpTx;
    tSample delaybuf[DELAYLEN];
    unsigned TxBlockCnt,RxBlockCnt;
	unsigned DelayWrite;
	unsigned DelayRead;
    unsigned DelaySamples; 
    unsigned doAdaptation;
    int      CED_Vars[9];
	unsigned int TxFirst, TxStart, RxFirst, RxStart;
	unsigned int NLPshift;
    INT_ECHO_FLMS flms;
} ECVARS;

/* intecho.c */
void FLMSreset( unsigned int reset, INT_ECHO_FLMS *pEC );
tReal * FLMSfilter(tReal *in,INT_ECHO_FLMS *pEC) ;
void    FLMSadaptor(tReal *err,INT_ECHO_FLMS *pEC);

#endif
