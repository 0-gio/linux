/*!
 * \file: dtmf_decoder.c
 *
 * \brief
 * \author M. Brueggenwirth
 *
 * \date
 * Copyright (C) 2010 AVM GmbH
 *
 *  Generated: \date 12.3.2010
  *
*/
#ifndef __KERNEL__
#include <math.h>
//#define pi 3.141528

//#define OFFLINE_DEBUG
#include <string.h>
#else/*--- #ifndef __KERNEL__ ---*/
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/string.h>
#endif/*--- #else ---*//*--- #ifndef __KERNEL__ ---*/


#ifdef OFFLINE_DEBUG
#include <stdio.h>
#endif
#include "dtmf_decoder.h"
#define _inline static
/*----------------------- local functions ---*/
// void Decision(DTMF_DECODER *p,int Energy);
_inline void Decision(DTMF_DECODER *p);
unsigned short IntAtan2(short imag, short real);
/*------------------------------------------------------------------------*\
	Konstanten für die automatische Generierung der Frequenzgrenzen

\*------------------------------------------------------------------------*/
// Delta muss < 5% sonst ändert sich die order im decoder
// DeltaAbs nach Norm 2Hz
// Delta nach Q.23 1.5 %, mit Sicherheitsabstand auf 2.4 % +- 2Hz
//            passen alle Q.237
/*		Q.23 Suite,
		Telefonmitschnitte 1999
        Bellcore mit 0 Errs
		DialToneRejection bis etwa (DialtoneEnergie = DTMF Energie) @ 450 Hz
#define THRES_ENERGY      6000
#define THRES_TWIST       6

#define Delta      .024
#define DeltaAbs   2.

		################################################################################
		CAUTION	CAUTION	CAUTION	CAUTION	CAUTION	CAUTION	CAUTION	CAUTION	CAUTION	CAUTION
		################################################################################
		Delta darf nicht grösser als .025 bei Deltabas = 2. sein !!!
		sonst überlappen sich die Decision Bereiche !!
		wird fuer den High Frequenzbereich nicht gechecked ==> Nichterkennen von gueltigen
		DTMFs
		Abhilfe: Zuweisung des DecHigh vor dem Mirrortest korrigieren,
		der geht dann schief
		CAUTION	CAUTION	CAUTION	CAUTION	CAUTION	CAUTION	CAUTION	CAUTION	CAUTION	CAUTION
-------*/
#define THRES_ENERGY      6000     // arbitrary unit (quadratisch)
#define THRES_TWIST       6         // ist ein Energiefaktor
#define THRES_INBAND      8

#define Delta      .025  // 1.5 % muss angenamommen 3.5 % muss rejected werden
#define DeltaAbs   2.

// jeder countertick entspricht 2 millisekunden !
#define MIN_F_COUNT 14
#define DTMF_OFF_ENERY_LEVEL    4
#define MIN_OFF_F_COUNT         6
#define MIN_PAUSE_CNT           30   	// Minimum Pause zwischen 2 gleichen DTMFs
					// full compliant : MIN_PAUSE_CNT < 20
					// dann geht aber Telefonica Domo1 nicht mehr richtig
/*------------------------------------------------------------------------*\
	Do not change !
\*------------------------------------------------------------------------*/
#define Nuds        8.
#define NudsMirr    4.
#define fNyquist  2000.

#if BOUTPUT_ENERGY
static void Output_Energy( 				const DTMF_DECODER * d );
#endif

#if BOUTPUT_FOR_MATLAB
static void Output_forMatlab( 			const DTMF_DECODER * d );
#endif

#if BOUTPUT_FOR_MATLAB_DECLOHI
static void Output_forMatlab_DecHiLo( 	const DTMF_DECODER * d );
#endif

#ifdef OFFLINE_DEBUG
/*------------------------------------------------------------------------*\
\*------------------------------------------------------------------------*/
void debugmsg(DTMF_DECODER *p)
{
int i,k;
	for (i=0;i<16;i++)
	{
		k=(p->BlockCnt+1+i)&15;
	    DBG("FL FH  [%9d , %9d , %9d, %9d ,%9d] En=%d\n",k,p->FL[k],p->FH[k],p->EL[k],p->EH[k],p->Energy);
	}
}
#endif
static unsigned short PhiDecLow[8] =
{
   ((unsigned short)((int)((697.*(1.-Delta)-DeltaAbs) * Nuds * 32768./fNyquist)&0xffff)),
   ((unsigned short)((int)((697.*(1.+Delta)+DeltaAbs) * Nuds * 32768./fNyquist)&0xffff)),
   ((unsigned short)((int)((770.*(1.-Delta)-DeltaAbs) * Nuds * 32768./fNyquist)&0xffff)),
   ((unsigned short)((int)((770.*(1.+Delta)+DeltaAbs) * Nuds * 32768./fNyquist)&0xffff)),
   ((unsigned short)((int)((852.*(1.-Delta)-DeltaAbs) * Nuds * 32768./fNyquist)&0xffff)),
   ((unsigned short)((int)((852.*(1.+Delta)+DeltaAbs) * Nuds * 32768./fNyquist)&0xffff)),
   ((unsigned short)((int)((941.*(1.-Delta)-DeltaAbs) * Nuds * 32768./fNyquist)&0xffff)),
   ((unsigned short)((int)((941.*(1.+Delta)+DeltaAbs) * Nuds * 32768./fNyquist)&0xffff))
};

static unsigned short PhiDecHigh[8] =
{
   ((unsigned short)((int)((1209.*(1.-Delta)-DeltaAbs) * Nuds * 32768./fNyquist)&0xffff)),
   ((unsigned short)((int)((1209.*(1.+Delta)+DeltaAbs) * Nuds * 32768./fNyquist)&0xffff)),
   ((unsigned short)((int)((1336.*(1.-Delta)-DeltaAbs) * Nuds * 32768./fNyquist)&0xffff)),
   ((unsigned short)((int)((1336.*(1.+Delta)+DeltaAbs) * Nuds * 32768./fNyquist)&0xffff)),
   ((unsigned short)((int)((1477.*(1.-Delta)-DeltaAbs) * Nuds * 32768./fNyquist)&0xffff)),
   ((unsigned short)((int)((1477.*(1.+Delta)+DeltaAbs) * Nuds * 32768./fNyquist)&0xffff)),
   ((unsigned short)((int)((1633.*(1.-Delta)-DeltaAbs) * Nuds * 32768./fNyquist)&0xffff)),
   ((unsigned short)((int)((1633.*(1.+Delta)+DeltaAbs) * Nuds * 32768./fNyquist)&0xffff))
};

static unsigned short PhiDecMirror[8] =
{
   ((unsigned short)((int)((1209.*(1.-Delta)-DeltaAbs) * NudsMirr * 32768./fNyquist)&0xffff)),
   ((unsigned short)((int)((1209.*(1.+Delta)+DeltaAbs) * NudsMirr * 32768./fNyquist)&0xffff)),
   ((unsigned short)((int)((1336.*(1.-Delta)-DeltaAbs) * NudsMirr * 32768./fNyquist)&0xffff)),
   ((unsigned short)((int)((1336.*(1.+Delta)+DeltaAbs) * NudsMirr * 32768./fNyquist)&0xffff)),
   ((unsigned short)((int)((1477.*(1.-Delta)-DeltaAbs) * NudsMirr * 32768./fNyquist)&0xffff)),
   ((unsigned short)((int)((1477.*(1.+Delta)+DeltaAbs) * NudsMirr * 32768./fNyquist)&0xffff)),
   ((unsigned short)((int)((1633.*(1.-Delta)-DeltaAbs) * NudsMirr * 32768./fNyquist)&0xffff)),
   ((unsigned short)((int)((1633.*(1.+Delta)+DeltaAbs) * NudsMirr * 32768./fNyquist)&0xffff))
};


static char DecVec[16] = {'1','4','7','*',
                          '2','5','8','0',
                          '3','6','9','#',
                          'A','B','C','D'};

/*------------------------------------------------------------------------*\
\*------------------------------------------------------------------------*/
static short B1_low[32] = { -137,      -214,      -121,       125,        60,
                      -80,       -58,         8,      -264,      -211,
                      613,       984,      -245,     -1557,      -640,
                     1373,      1373,      -640,     -1557,      -245,
                      984,       613,      -211,      -264,         8,
                      -58,       -80,        60,       125,      -121,
                     -214,      -137  };
static short B1_low_hilbert[32] = {        87,       -70,      -181,      -234,       106,
                       17,         6,       -12,       106,      -463,
                     -558,       484,      1358,       243,     -1608,
                    -1051,      1051,      1608,      -243,     -1358,
                     -484,       558,       463,      -106,        12,
                       -6,       -17,      -106,       234,       181,
                       70,       -87  };
static short B1_high[32] = {         8,      -202,       206,      -246,        49,
                     -191,       379,      -397,        -7,       267,
                       20,      -291,      -316,      1807,     -2493,
                     1166,      1166,     -2493,      1807,      -316,
                     -291,        20,       267,        -7,      -397,
                      379,      -191,        49,      -246,       206,
                     -202,         8  };
static short B1_high_hilbert[32] = {       156,      -240,       287,      -188,       290,
                     -467,       470,       -76,      -221,        86,
                        1,       610,     -1625,      1551,       160,
                    -1999,      1999,      -160,     -1551,      1625,
                     -610,        -1,       -86,       221,        76,
                     -470,       467,      -290,       188,      -287,
                      240,      -156  };


/*------------------------------------------------------------------------*\
\*------------------------------------------------------------------------*/
_inline unsigned short usAngle(int re,int im)
{

#if 1
//DBG("................................................................... %d %d %d\n",re ,im,IntAtan2((short)re,(short)im));

	//while(abs(re) > 32766 || abs(im) > 32766) {re >>=1; im>>=1;}
	//if(re*im) while(abs(re) < 10000 && abs(im) < 10000) {re <<=1; im<<=1;}

	return IntAtan2((short)re,(short)im);
#else

#define pi 3.1415
	double phi = atan2((double)re,(double)im);
	if ( phi<0 ) phi += 2.*pi;
	phi *= 32768./pi;
	if(phi > 65535.) phi=65535.;
	if(phi < 0.) phi=0.;
//DBG("................................................................... %d %d %f\n",re ,im,phi);
	return (unsigned short)phi;
#endif
}
/*---------------------------------------------------------------------------*\
    Hilfsfunction für atan2
\*---------------------------------------------------------------------------*/
static int int_atan0(short fValue)
{
    int fVSqr = fValue*fValue;
    int fResult = (int)((1<<23)*(0.0208351f/3.141593f)+0.5f);
fVSqr >>= 15;
    fResult *= fVSqr;
fResult += 1<<(15+23-21-1);
fResult >>= 15+23-21;
    fResult -= (int)((1<<21)*(0.085133f/3.141593f)+0.5f);
    fResult *= fVSqr;
fResult += 1<<(15+21-20-1);
fResult >>= 15+21-20;
    fResult += (int)((1<<20)*(0.180141f/3.141593f)+0.5f);
    fResult *= fVSqr;
fResult += 1<<(15+20-19-1);
fResult >>= 15+20-19;
    fResult -= (int)((1<<19)*(0.3302995f/3.141593f)+0.5f);
    fResult *= fVSqr;
fResult += 1<<(15+19-17-1);
fResult >>= 15+19-17;
    fResult += (int)((1<<17)*(0.999866f/3.141593f)+0.5f);
    fResult *= fValue;
fResult += 1<<(15+17-15-1);
fResult >>= 15+17-15;
    return fResult;
}

/*---------------------------------------------------------------------------*\
    returns ( 32768 * atan2() / pi ) für 0 < phi < pi
    unsigned ==> d.h. Winkelbreich von 0 bis +65535 für den Vollkreis
    maximale Abweichung: +-1.09 ( 0.00605 Grad )
\*---------------------------------------------------------------------------*/
unsigned short IntAtan2(short imag, short real)
{
	int q=0, erg=0;

	if (real && imag/real) {
		if (imag) q = -((real<<15)+imag/2)/imag;
		if (real*imag<0) erg -= 32768/2;
		else             erg += 32768/2;
	}
	else {
		if (real) q = ((imag<<15)+real/2)/real;
	}
	if (real<0 && imag<0) {
		erg -= 32768;
	}
	if (real<0 && imag>=0) {
		erg += 32768;
	}
	if(real == 0) {
		if(imag > 0) erg = 16384;
		if(imag < 0) erg = -16384;
		//if(imag == 0) erg = 0; // undefined!
	}

	if (q > 32767) q = 32767;

	erg += int_atan0(q);
	if (erg > 32767) erg = 32767;
	if(imag==0)  {if (real>0)  erg = 0; else erg = 32768;}
	return (unsigned short)erg;
}


/*------------------------------------------------------------------------*\
\*------------------------------------------------------------------------*/
_inline void CheckFs(DTMF_DECODER *p,unsigned short Fl,unsigned short Fh)
{

    int NoSigFlag=0;
	int tmpDec=-1;
	//DBG(" :: %d %d ::",Fl,Fh);

	if(Fl > PhiDecLow[0] && Fl < PhiDecLow[1] ) tmpDec=0;
	if(Fl > PhiDecLow[2] && Fl < PhiDecLow[3] ) tmpDec=1;
	if(Fl > PhiDecLow[4] && Fl < PhiDecLow[5] ) tmpDec=2;
	if(Fl > PhiDecLow[6] && Fl < PhiDecLow[7] ) tmpDec=3;
	if(tmpDec >= 0 && tmpDec == p->DecLow)
	{
		p->fCntLow++;
	}
	else {NoSigFlag=1; p->fCntLow=0;}
	p->DecLow = tmpDec;

	tmpDec=-1;
	if(Fh > PhiDecHigh[0] && Fh < PhiDecHigh[1] ) tmpDec=0;
	if(Fh > PhiDecHigh[2] && Fh < PhiDecHigh[3] ) tmpDec=1;
	if(Fh > PhiDecHigh[4] || Fh < PhiDecHigh[5] ) tmpDec=2;
	if(Fh > PhiDecHigh[6] && Fh < PhiDecHigh[7] ) tmpDec=3;
	if(tmpDec >= 0 && tmpDec == p->DecHigh)
	{
		p->fCntHigh++;
	}
	else {NoSigFlag = 1; p->fCntHigh=0;}
	p->DecHigh = tmpDec;

	if(NoSigFlag) p->NoSigCnt++;
	else          p->NoSigCnt = 0;
}

/*------------------------------------------------------------------------*\
   Energienormierung auf 1.14 Samples !!!
\*------------------------------------------------------------------------*/
int dtmf_decode_32_samples_8kHz(DTMF_DECODER *p,short *in, int increment, int *pDelete)
{
	int erg[10]={0,0,0,0,0,0,0,0,0,0};
//unsigned short dPhi1,dPhi2,dPhi,phi1,phi2,phi3;
	/*-------------------- Symmetrische Filter !
		es werden nur die haelfte der Koeffizienten gebraucht
		filter ist auf 8192 normiert
		Blockprocessing explizit auf 32 samples a 8 kHz
	---------------------*/
	short mul_hil,mul;
	unsigned short ustmp;
	//int Energy=0;
	int i, ii,ret=-1;
	p->SymbolCnt++;
    p->RecognizedDTMF = -1;
    p->Delete = 0;

	for(i=0;i<32;i++) p->TDL[i] = p->TDL[i+16];       // Shiftregister first

	/*-------------------- convolution ---------------*/
	for (i=0, ii=0;i<16;i++, ii +=increment)
	{	p->TDL[32+i] = in[2*ii]>>1;
		p->Energy   += (in[2*ii]*in[2*ii])/16;
		mul       =  (p->TDL[i] + p->TDL[31-i]);
		mul_hil   =  (p->TDL[i] - p->TDL[31-i]);
		erg[0]   += B1_low[i] *mul;
		erg[1]   += B1_low_hilbert[i] *mul_hil;
		erg[2]   += B1_high[i] *mul;
		erg[3]   += B1_high_hilbert[i] *mul_hil;

	}
	for (i=0;i<16;i++)
	{	mul       =  (p->TDL[8+i] + p->TDL[8+31-i]); // second block
		mul_hil   =  (p->TDL[8+i] - p->TDL[8+31-i]);
	    erg[4]   += B1_low[i] *mul;
		erg[5]   += B1_low_hilbert[i] *mul_hil;
		erg[6]   += B1_high[i] *mul;
		erg[7]   += B1_high_hilbert[i] *mul_hil;
        mul       =  (p->TDL[4+i] + p->TDL[4+31-i]);  // mirror
		mul_hil   =  (p->TDL[4+i] - p->TDL[4+31-i]);
		erg[8]   += B1_high[i] *mul;
		erg[9]   += B1_high_hilbert[i] *mul_hil;
	}

	//if(Energy > 100*1000) cout <<" anglediff "<<(unsigned short)(usAngle(erg[8],erg[9]) - usAngle(erg[2],erg[3]))<<endl;
	/*------------------------- normierung ---*/
	for(i=0;i<10;i++) erg[i]/=(8192);
	p->Energy/=2;

	/*--------------- 2 blocks entrollt ---*/

	/*-------------- Amplituden + Differenzphasen 1. block ---------*/
	p->EL[p->BlockCnt]  = erg[0]*erg[0]+erg[1]*erg[1];
    p->EH[p->BlockCnt]  = erg[2]*erg[2]+erg[3]*erg[3];
	ustmp = usAngle(erg[0],erg[1]);	p->FL[p->BlockCnt]  = ustmp - p->PhiLow;
	p->PhiLow = ustmp;
	ustmp = usAngle(erg[2],erg[3]);	p->FH[p->BlockCnt]  = ustmp - p->PhiHigh;
	p->PhiHigh = ustmp;
#ifdef OFFLINE_DEBUG
DBG( "FL(%d) %9d %9d %9d %9d\n",p->SymbolCnt,p->FL[p->BlockCnt],p->FH[p->BlockCnt],p->EL[p->BlockCnt],p->EH[p->BlockCnt]);
#endif
    CheckFs(p,p->FL[p->BlockCnt],p->FH[p->BlockCnt]);

	p->BlockCnt++; p->BlockCnt&=15;
	/*-------------- Amplituden + Differenzphasen 2. block ---------*/
	p->EL[p->BlockCnt]  = (erg[4]*erg[4]+erg[5]*erg[5]);
    p->EH[p->BlockCnt]  = (erg[6]*erg[6]+erg[7]*erg[7]);
	ustmp = usAngle(erg[4],erg[5]);	p->FL[p->BlockCnt]  = ustmp - p->PhiLow;
	p->PhiLow = ustmp;
	ustmp = usAngle(erg[6],erg[7]);	p->FH[p->BlockCnt]  = ustmp - p->PhiHigh;
	p->PhiHigh = ustmp;
#ifdef OFFLINE_DEBUG
//DBG( "FL(%d) %9d %9d %9d %9d\n",p->SymbolCnt,p->FL[p->BlockCnt],p->FH[p->BlockCnt],p->EL[p->BlockCnt],p->EH[p->BlockCnt]);
printf( "FL(%d) %9d %9d %9d %9d %3d %3d\n",p->SymbolCnt,p->FL[p->BlockCnt],p->FH[p->BlockCnt],p->EL[p->BlockCnt],p->EH[p->BlockCnt],p->fCntHigh, p->PauseCnt);
#endif
	CheckFs(p,p->FL[p->BlockCnt],p->FH[p->BlockCnt]);

	ustmp = usAngle(erg[8],erg[9]);	p->FMirr  = p->PhiHigh - ustmp;

	Decision(p);
	p->BlockCnt++; p->BlockCnt&=15;
	p->t_ms_atBlockCnt = p->t_ms;
	/*----------------  Mirror -------------------------------------*/

	*pDelete = p->Delete;

	p->PauseCnt++;
	if(p->RecognizedDTMF >=0)
	{

		if((p->PauseCnt > MIN_PAUSE_CNT) || (p->RecognizedDTMF != p->LastDTMF)) ret = p->RecognizedDTMF;
		p->LastDTMF = p->RecognizedDTMF;
		p->PauseCnt = 0;
	}
	return ret;
// jetzt sind die scheitelwerte der Amplituden drin
}

/*------------------------------------------------------------------------*\
\*------------------------------------------------------------------------*/
void dtmf_decode_reset(DTMF_DECODER * pwork)
{
	int tmp = pwork->SymbolCnt;
	int ThEn = pwork->ThresEnergy;
#ifdef OFFLINE_DEBUG
int i;
	DBG("################# Reset!! CNT %d\n",tmp);
	for(i=0;i<8;i++) DBG("Decision Angles %d %d %d \n",PhiDecLow[i],PhiDecHigh[i],PhiDecMirror[i]);
	getchar();
#endif
//	memset(pwork,0,sizeof(DTMF_DECODER));
    pwork->SymbolCnt=tmp;
	pwork->ThresEnergy = ThEn;
	pwork->DecHigh=-1;
	pwork->DecLow=-1;
	pwork->DTMF_EnLoHi=0;
	pwork->DTMF_EnLo=0;
	pwork->DTMF_EnHi=0;

}
/*------------------------------------------------------------------------*\
\*------------------------------------------------------------------------*/
void dtmf_decode_init(DTMF_DECODER * pwork,int modus)
{
	memset(pwork,0,sizeof(DTMF_DECODER));

	switch (modus)
	{
	default: pwork->ThresEnergy = THRES_ENERGY;
	}
}
/*------------------------------------------------------------------------*\
\*------------------------------------------------------------------------*/
_inline void Decision(DTMF_DECODER *p)
{
int i,found = 0,IsTwist = 0;
int minEL,maxEL,minEH,maxEH;
//if(Energy < 10*10) { p->Suchen = 1; p->fCntHigh=p->fCntLow=0;}
//for(i=0;i<8;i++) DBG( "decs %9d %9d\n",PhiDecLow[i],PhiDecHigh[i]);

#ifdef OFFLINE_DEBUG
DBG("Mirrtest: %d < %d < %d :: %d %d\n",PhiDecMirror[2*p->DecHigh],p->FMirr,PhiDecMirror[2*p->DecHigh+1],p->fCntLow,p->fCntHigh);
#endif
switch(p->State)
	{
      case 0: // Suchen
	  /*----------------------- Grundbedingung ----*/
		  if( p->fCntLow >MIN_F_COUNT/3  && p->fCntHigh>MIN_F_COUNT/3)	  p->Delete = 1;
		  if(p->DecHigh >=0 && p->DecHigh >=0
			  && p->fCntLow >MIN_F_COUNT
			  && p->fCntHigh>MIN_F_COUNT
			  )
		{
//DBG( "FL %9d %9d %9d %9d\n",p->FL[p->BlockCnt],p->FH[p->BlockCnt],p->EL[p->BlockCnt],p->EH[p->BlockCnt]);

#ifdef OFFLINE_DEBUG
			DBG(" DecisionCnt == GOOD (%d) %d %d\n",p->SymbolCnt,p->EL[6],p->EH[6]);
#endif
           	found = 0;
			/*--------------------- search min, maxima ---*/
			maxEL=maxEH=0; minEL=minEH=0x7ffffff;
            p->DTMF_EnLoHi	= 0;
            p->DTMF_EnLo 	= 0;
            p->DTMF_EnHi 	= 0;
			for(i=0;i<16;i++)
			{
				p->DTMF_EnLoHi	+= (p->EL[i] + p->EH[i])/16;
				p->DTMF_EnLo 	+= p->EL[i]/16;
				p->DTMF_EnHi 	+= p->EH[i]/16;
				if(minEL > p->EL[i]) minEL = p->EL[i];
				if(minEH > p->EL[i]) minEH = p->EH[i];
				if(maxEL < p->EL[i]) maxEL = p->EL[i];
				if(maxEH < p->EL[i]) maxEH = p->EH[i];
				if(p->EL[i]/THRES_TWIST > p->EH[i] || p->EH[i]/THRES_TWIST > p->EL[i]) IsTwist = 1;
			}


			OUTPUT_ENERGY( 		p );
			OUTPUT_FOR_MATLAB( 	p );

			/*-------------------- Decision: definitley no valid DTMF!! ----*/
			if(     (p->FMirr > PhiDecMirror[2*p->DecHigh])
			     && (p->FMirr < PhiDecMirror[2*p->DecHigh+1])
				 && (p->DTMF_EnLoHi > p->Energy/THRES_INBAND)
				 //&& (p->DTMF_EnLoHi > p->ThresEnergy)
				 && (p->DTMF_EnLo > p->ThresEnergy)
				 && (p->DTMF_EnHi > p->ThresEnergy)
				 )
			{        // condition test :
					 if(    (maxEL/2 > minEL) // Amplitudenkonstanz
						 || (maxEH/2 > minEH)
						 || (maxEH/2 > minEH)
						 || (IsTwist)          // Twist
						 ) found=0; else found=1;

			}
			else
			{

#ifdef OFFLINE_DEBUG
				DBG("\n\nMirrtest failed: %d < %d < %d\n",PhiDecMirror[2*p->DecHigh],p->FMirr,PhiDecMirror[2*p->DecHigh+1]);
//getchar();
#endif
				dtmf_decode_reset(p);
			}
			/*---------------------- there is still a chance ---*/

          	}
	  if(found)
	  {
		  p->RecognizedDTMF = DecVec[(p->DecLow + 4*p->DecHigh)];
		  OUTPUT_FOR_MATLAB_DECLOHI( p );
//debugmsg(p);
		  p->NoSigCnt=0;
		  p->State=1;
          p->Delete = 1;
	  }
		break;
	  case 1: // Wait on Pause or nosignal
            p->Delete = 1;
			//DBG(("en/offlev %d\n", p->DTMF_EnLoHi/DTMF_OFF_ENERY_LEVEL ));
			//DBG(( "sumEH %d\n",  p->EL[p->BlockCnt] + p->EH[p->BlockCnt] ));
			p->min_off_f_count = MIN_OFF_F_COUNT;
			if(((p->DTMF_EnLoHi/DTMF_OFF_ENERY_LEVEL) > p->EL[p->BlockCnt] + p->EH[p->BlockCnt])
			    || (p->NoSigCnt >	MIN_OFF_F_COUNT) )
			{
					//DBG(("en/offlev %d\t", p->DTMF_EnLoHi/DTMF_OFF_ENERY_LEVEL ));
					//pnt( p->NoSigCnt );
					//DBG(("en/offlev %d\t", p->DTMF_EnLoHi/DTMF_OFF_ENERY_LEVEL ));
					//DBG(( "sumEH %d\t",  p->EL[p->BlockCnt] + p->EH[p->BlockCnt] ));
					{
						//int bEn			= (p->DTMF_EnLoHi/DTMF_OFF_ENERY_LEVEL > p->EL[p->BlockCnt] + p->EH[p->BlockCnt]);
						//int bNoSigCnt	= (p->NoSigCnt >	MIN_OFF_F_COUNT);
						//pnt( bEn );
						//pntn( bNoSigCnt );
					}
				p->State = 0;
				dtmf_decode_reset(p);
				p->fCntHigh = p->fCntLow = 0;
			}
			break;
	}
}

#if BOUTPUT_ENERGY
static void Output_Energy( const DTMF_DECODER * d )
{
	int	enL	= d->DTMF_EnLo;
	int	enH	= d->DTMF_EnHi;


    DBG(("criteria\t%12d msec en l=%8d%s h=%8d%s twist %s %s\n",
                  d->t_ms,
                  enL,   enL < THRES_ENERGY ? "(exit)" : "      ",
                  enH,   enH < THRES_ENERGY   ? "(exit)" : "      ",
                  enL < (enH/THRES_TWIST) ? "l -> exit" : "      ",
                  enH < (enL/THRES_TWIST) ? "h -> exit" : ""
                ));
}
#endif

#if BOUTPUT_ENERGY
static void Output_forMatlab( const DTMF_DECODER * d )
{
	int	enL	= d->DTMF_EnLo;
	int	enH	= d->DTMF_EnHi;


	DBG(("awkLineJitEn "));
	DBG(("t_ms %8d ",	d->t_ms ));
	//DBG(("t_ms %8d ",	d->t_ms_atBlockCnt ));
	DBG(("jitL %10d ",	99 ));
	DBG(("jitL_th %d ",	99 ));
	DBG(("jitH %10d ",	99 ));
	DBG(("jitH_th %d ",	99 ));
	DBG(("enL %13d ",	enL ));
	DBG(("enH %13d ",	enH ));
	DBG(("en0 %13d ",	99 ));
	DBG(("en1 %13d ",	99 ));
	//DBG(("en_th %d \n",	THRES_ENERGY ));
	DBG(("en_th %d \n",	d->Energy/THRES_INBAND));
}
#endif

#if BOUTPUT_FOR_MATLAB_DECLOHI
static void Output_forMatlab_DecHiLo( const DTMF_DECODER * d )
{
	DBG(( "awkLine_DecLH\t"  ) );
	DBG(( "t_ms %8d ",		d->t_ms ));
	//DBG(( "t_ms %8d ",		d->t_ms_atBlockCnt ));
	DBG(( "decLo %5d ",		d->DecLow ));
	DBG(( "decHi %5d \n",	d->DecHigh));
}
#endif

