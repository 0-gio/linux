#ifdef ECHO_CANCEL

#include "ecdebug.h"
#include "intecho.h"

/*#define FLMS_BLOCK_LEN  64*/
/*#define FLMS_FFT_LEN      (2*FLMS_BLOCK_LEN)*/
#define Lxx   (FLMS_BLOCK_LEN)
#define Cxx  (FLMS_FFT_LEN)
#define Nxx  ( FLMS_FFT_LEN - FLMS_BLOCK_LEN )  // maximale Koeffizientenlaenge

#define ShiftW  15
#define SkaleW  (1<<ShiftW)

/*---------------------------------------------------------------------------*\
	reset > 0: new_coeffs
\*---------------------------------------------------------------------------*/
void FLMSreset( unsigned int reset, INT_ECHO_FLMS *pEC )
{
    int i;
	/* set memory to zero except W */
	/* int memsize = sizeof(INT_ECHO_FLMS) - sizeof(pEC->W);*/
	/* unsigned char *pcc = (unsigned char *)pEC;*/
    /* for( i=0 ; i<memsize ; i++ ) pcc[i]=0; done by calling entity */
	if( reset ) {
		for (i=0;i < (Cxx>>1); i++) {
			pEC->W[i].re = 0;//SkaleW/2;
			pEC->W[i].im = 0;
		}
		pEC->W[0].im = pEC->W[0].re;
	}
#if !defined(NDEBUG) && 0
	else {
		for (i=0;i < (Cxx>>1); i++) {
			DebugPrintf("%d:[%d,%d]\n",i,pEC->W[i].re,pEC->W[i].im);
		}
	}
#endif
	pEC->fft = FftInit( FLMS_BLOCK_LEN, 1 );
	if( !pEC->fft ) {
		DebugPrintf("[ECHO][ERR] Echo FFT length %d not supported\n",FLMS_BLOCK_LEN);
	}
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
tReal * FLMSfilter(tReal *tx,INT_ECHO_FLMS *pEC) {
	int i;
	tReal   *x = pEC->x;
	COMPLEX *X = pEC->X;
	tReal   *y = pEC->y;
	COMPLEX *Y = (COMPLEX *)y;
	COMPLEX *W = pEC->W;
	int	    *Px= pEC->Px;

    /*------------------------------------ x array füllen X berechnene  ---------*/
	/* 50% Overlap of tx, if not done by caller */
    /* for(i=0;i<Nxx;i++) {x[i] = x[i+Lxx]; } */
    /* for(k=0;i<Cxx;i++) {x[i] = tx[k++];}   */
	/*-------------------------------------------------------------------------------*/    
	ForwardRFft( pEC->fft, X,(COMPLEX*)(x), FLMS_FFT_LEN);

	/*------------------------------------- y Y Px P berechnen -----------------------*/    
    /* pEC->P = 0; */
    for (i=1;i<(Cxx>>1);i++) {
		/* CMULT(Y[i],X[i],W[i]); */
        Y[i].re = (tReal)((X[i].re * W[i].re - X[i].im * W[i].im)>>ShiftW);
        Y[i].im = (tReal)((X[i].re * W[i].im + X[i].im * W[i].re)>>ShiftW);
        /*------------------------------ powermessung hier !!! -----*/
        Px[i] >>= 1;
        Px[i] += (X[i].re * X[i].re + X[i].im * X[i].im)>>1;
        /* pEC->P += pEC->Px[i]>>8; */
    }
    /*------------------------------- Gleichspannung + Nyqist extra ------------*/
    Y[0].re = (X[0].re * W[0].re)>>ShiftW;
    Y[0].im = (X[0].im * W[0].im)>>ShiftW;
    /*------------------------------ powermessung hier !!! -----*/
    Px[0]      >>= 1;
    Px[0]      += (X[0].re*X[0].re)>>1;
    Px[Cxx>>1] >>= 1;
    Px[Cxx>>1] += (X[0].im*X[0].im)>>1;
   
	InverseRFft( pEC->fft, (COMPLEX*)(y),Y, FLMS_FFT_LEN);

	return &y[Nxx];      
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#define ShiftP  15 //8// step size bestimmt adaptionsgeschwindikkeit
#define EPSILON 4 // division overflow inhibit 
#define PPP(_i_) ((Px[_i_]>>ShiftP) + EPSILON)

void FLMSadaptor(tReal *err,INT_ECHO_FLMS *pEC) {
	int i,k,cxRe,cxIm;
    tReal  errs[FLMS_FFT_LEN]; /* stacksize important */
	tReal *errshift = errs;
	COMPLEX *E = (COMPLEX *)errs;
	COMPLEX *X = pEC->X;
	COMPLEX *W = pEC->W;
	int	    *Px= pEC->Px;
	int w_new;

    /*-------------------------------------- error berechnung ---------------*/
    for (i=0;i<Nxx;i++)  errshift[i] = 0;
    for (k=0;i<Cxx;i++) {errshift[i] = err[k++];}

	ForwardRFft( pEC->fft, E,(COMPLEX*)(errshift), FLMS_FFT_LEN);

	/*-------------------------- Leistungsabschätzung Gamma = 0.5 -----------*/
    for (i=1;i<((Cxx>>1));i++) {  
		/* CMULTCONJ(cx,E[i],X[i]); */
        cxRe = ((int)E[i].re * (int)X[i].re + (int)E[i].im * (int)X[i].im);
        cxIm = ((int)E[i].im * (int)X[i].re - (int)E[i].re * (int)X[i].im);
		w_new = W[i].re + cxRe/PPP(i);
		if( w_new >= -32768 && w_new <= 32767 ) W[i].re =  (tReal)(w_new);
	    w_new = W[i].im + cxIm/PPP(i);        
		if( w_new >= -32768 && w_new <= 32767 ) W[i].im =  (tReal)(w_new);        
    }
    /*--------- Gleichspannung + Nyqist extra ---*/
	cxRe = (E[0].re * X[0].re);
    cxIm = (E[0].im * X[0].im);    
	w_new = W[0].re + cxRe/PPP(i);
	if( w_new >= -32768 && w_new <= 32767 ) W[0].re =  (tReal)(w_new);
	w_new = W[0].im + cxIm/PPP(i);
	if( w_new >= -32768 && w_new <= 32767 ) W[0].im =  (tReal)(w_new);     

#if !defined(NDEBUG) && 0
    /*------------------------------ prevent cycl. convolution --------------*/
   {
	tReal *w = errs;
	COMPLEX *tt = (COMPLEX*)w;
	static int k=0;
	for(i=0;i<FLMS_BLOCK_LEN;i++) {
		tt[i].re = W[i].re>>5; 
		tt[i].im = W[i].im>>5;
	}

	InverseRFft( pEC->fft, tt, tt, FLMS_FFT_LEN);
#if 1
	if( k>100 ) {
		tReal wmax = 0;
		int   imax = 0;
		for( i=0 ; i<FLMS_FFT_LEN ; i++ ) {
			if( w[i]>wmax ) {wmax=w[i];imax=i; }
		}
		DebugPrintf("wmax=%d at %d\n",wmax,imax);
		k=0;
	}
#else
	if( k>=FLMS_FFT_LEN ) k=0;
	if( k & 0x07 ) {
		DebugPrintf(" %d",w[k]);
	}
	else {
		DebugPrintf("\n%02d: %d",k, w[k]);
	}
#endif
	k++;
//	for (i=Nxx;i<Cxx;i++) w[i] = 0;
//	ForwardRFft( pEC->fft, W, w, FLMS_FFT_LEN);
    }
#endif
}

#endif /* #ifdef ECHO_CANCEL */
