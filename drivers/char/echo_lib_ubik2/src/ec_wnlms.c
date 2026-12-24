/*!----------------------------------------------------------------------------------\*
 * \file:   int_wnlms.c
 *
 * \brief   Voice EC with prewhitened Standard LMS
 *
 * \author: mbrueggenwirth
 *
 *
 *
 * Created on 6. Juli 2010, 13:26
\*-----------------------------------------------------------------------------------*/
#ifdef __KERNEL__
#include <linux/init.h>

#include "config.h"
#include "ec_output.h"
#include "ecdebug.h"
#include "ec_wnlms.h"
#else
#	include <stdio.h>
#	include <string.h>
//#	include "int_wnlms.h"
#	include "ec_wnlms.h"
#endif

// for adaptive Threshold for DTD
#define ADAPTIVE_THRESHOLD

// optimizing for Integer Rechnung, change in precision
#define TEST_INTEGER


// requires TEST_INTEGER defined !!!!!!!
// for optimizing for MIPS without special DSP
#define OPTIMIZED_FOR_MIPS_NO_ASE 



#if defined(__KERNEL__) || defined(__DSP__) || defined(MAINTEST)
#include "pcmroute.h"
#include "pcmroute_intern.h"
#endif/*--- #if defined(__KERNEL__) || defined(__DSP__) ---*/

// caution::  MAX_MUE <= 2000, sonst overflow bei MueEff
#define MAX_MUE 2000
#define MIN_MUE 10

# define INV_LAMBDA  256  // = 1-alfa

#define NOT_YET_USED	0

#ifdef WNLMS_STATISTICS
//	static void    WNLMS_GetStatistics(uint32_t *CntSample,uint32_t *CntAdadapt,uint32_t *CntCopy,uint32_t *CntReset);
#endif

#if NOT_YET_USED
	static void    WNLMS_DoResetFilter2(WNLMS * p);
#endif	

#ifndef __KERNEL__
#define abs( x )	( ( x ) > 0 ? ( x ) : ( - ( x ) ) )
#endif

#if TWIDDLE_DTD_THRES
	const int32_t ThresholdX = 50*INV_LAMBDA;
#else
	const int32_t ThresholdX = 500*INV_LAMBDA;
#endif	

/*--------------------------------------------------------------------*\
\*--------------------------------------------------------------------*/
inline int16_t saturate16(int32_t in)
{
  if(in >  32767) in=32767;
  if(in < -32768) in=-32768;
  return (int16_t)in;
}

/*--------------------------------------------------------------------*\
\*--------------------------------------------------------------------*/
inline void WNLMS_DTD(WNLMS * p, int16_t srx)
{
    //double alfa = 0.99;
    //int64_t ThresholdX = 500*INV_LAMBDA;
    int32_t AmplFactor;

    p->e_b_average += -(p->e_b_average / INV_LAMBDA) + abs(p->e_b);
    p->e_f_average += -(p->e_f_average / INV_LAMBDA) + abs(p->e_f);
    p->y_average += -(p->y_average / INV_LAMBDA) + abs(p->y);
    p->x_average += -(p->x_average / INV_LAMBDA) + abs(p->x);
    p->DoAdapt = p->DoCopy = p->DoResetFilter2 = 0;

    /*------------------------------- Totzeit Adaptor  -------*/
    if (p->AdaptorInhibitCnt)  { p->AdaptorInhibitCnt--; return; }

    /*-------------------------------- Threshold + x>y ----------------*/
    if (p->x_average > ThresholdX && (p->y_average < p->x_average))
    {
        p->DoAdapt = 1;
#ifdef ADAPTIVE_THRESHOLD    //--------- Versuch einer adaptiven Schwelle ---
        p->DoAdapt = 0;
        AmplFactor = (1024 * p->y_average) / p->x_average;
        if (p->AmplThres > 4 * AmplFactor)
        {
            if (p->AmplThres > 1024 / 8) p->AmplThres -= p->AmplThres >> 5;
        }
        p->AmplThresCnt++;
        if (p->AmplThres < 1024 && !(p->AmplThresCnt & 0x7ff)) p->AmplThres += p->AmplThres >> 5;
        if (p->y_average < (p->x_average * p->AmplThres) / 1024) p->DoAdapt = 1;
#endif
#ifdef WNLMS_STATISTICS
        p->stat.CntAdadapt++;
#endif	        
    }
    else return;
    /* startup timing beachten, delaylines muessen voll sein */
    //   if(p->StartupCnt++<32000 ) return;   // TODO TODO
    //   p->StartupCnt = 32000;

#if TWIDDLE_DO_COPY
    p->DoCopy = 1;
#endif            
    if ((int64_t) p->e_b_average * (int64_t) p->y_best < (int64_t) p->y_average * (int64_t) p->e_best
            //&& (p->e_f_average > p->e_b_average)
            //     && !p->CopyInhibitCnt
            ) // hier deadlock gefahr
    {
        if (!p->CopyInhibitCnt)
        {
            p->DoCopy = 1;
#ifdef WNLMS_STATISTICS
            p->stat.CntCopy++;
#endif	        
        }
        p->y_best = p->y_average;
        p->e_best = p->e_b_average;
    }

    if ((p->e_b_average < p->y_average) && (p->e_b_average < p->e_f_average))
    {
        p->y_best += -p->y_best / INV_LAMBDA + p->y_average / INV_LAMBDA; // INV_LAMBDA for scaling
        p->e_best  = p->e_best + (p->e_f_average - p->e_b_average) / INV_LAMBDA;
    }
#if 0
    if (2 * p->e_f_average > 3 * p->y_average) p->GoodTelefonCount++;
    else p->GoodTelefonCount = 0;
    if (p->GoodTelefonCount > 600)
    {
        p->DoResetFilter2 = 1;
#ifdef WNLMS_STATISTICS
        p->stat.CntResetFilter2++;
#endif	        

        if (p->GoodTelefonCount == 601)
        {
            p->CopyInhibitCnt = 1024;
            p->y_best = p->y_average;
            p->e_best = p->e_b_average;
            // p->e_f_average = 0;
        }
    }

#endif
}

/*--------------------------------------------------------------------*\
 A = [ 1 .25] , B= [.5 -.125 ]
\*--------------------------------------------------------------------*/
inline int32_t IIR1 (WNLMS * p, int32_t in)
{
    int32_t tmp=0;
    int32_t In=1024*in;
    tmp = (-p->IIR1_x_1 - p->IIR1_y_1)/4 + In;
    p->IIR1_x_1 = (int32_t)In;
    p->IIR1_y_1 = tmp;
    return (int32_t) (tmp/2048);
}
/*--------------------------------------------------------------------*\
 A = [ 1 .25] , B= [.5 -.125 ]
\*--------------------------------------------------------------------*/
inline int32_t IIR3 (WNLMS * p, int32_t in)
{
    int32_t tmp=0;
    int32_t In=1024*in;
    tmp = (-p->IIR3_x_1 - p->IIR3_y_1)/4 + In;
    p->IIR3_x_1 = (int32_t)In;
    p->IIR3_y_1 = tmp;
    return (int32_t) (tmp/2048);
}

/*--------------------------------------------------------------------*\
 A = [ 1 -.25] , B= [2 .5]
\*--------------------------------------------------------------------*/
inline int32_t IIR2 (WNLMS * p, int32_t in)
{
    int32_t tmp=0;
    int32_t In=1024*in;
    tmp = (p->IIR2_x_1 + p->IIR2_y_1)/4 + In;
    p->IIR2_x_1 = (int32_t)In;
    p->IIR2_y_1 = tmp;
    return  (tmp/512);
}

/*--------------------------------------------------------------------*\
 A = [ 1 -.25] , B= [2 .5]
\*--------------------------------------------------------------------*/
inline int32_t IIR4 (WNLMS * p, int32_t in)
{
    int32_t tmp=0;
    int32_t In=1024*in;
    tmp = (p->IIR4_x_1 + 2*p->IIR4_y_1)/4 + In;
    p->IIR4_x_1 = In;
    p->IIR4_y_1 = tmp;
    return  (tmp/512);
}
/*--------------------------------------------------------------------*\
 High Pass first order:  A = [ 1 -1] , B= [1 -(1-1/16)]
passband gain is about .2 dB
\*--------------------------------------------------------------------*/
inline int32_t HP_1 (WNLMS * p, int32_t in)
{
    int32_t tmp=0;
    //tmp = -p->IIR5_x_1 + p->IIR5_y_1 - p->IIR5_y_1/16 + in;
   tmp = p->IIR5_y_1 - p->IIR5_y_1/32 + ((in - p->IIR5_x_1 )*121)/128;
    p->IIR5_x_1 = in;
    p->IIR5_y_1 = tmp;
    return tmp;
}
inline int32_t HP_2 (WNLMS * p, int32_t in)
{
    int32_t tmp=0;
    tmp = -p->IIR6_x_1 + p->IIR6_y_1 - p->IIR6_y_1/16 + in ;
    p->IIR6_x_1 = in;
    p->IIR6_y_1 = tmp;
    return tmp;
}


#ifdef OPTIMIZED_FOR_MIPS_NO_ASE
/*--------------------------------------------------------------------*\
 * teilentrollte imlementation mit 6 MACs, 3 Shifts per loopincrement
 * no use of vectors
 * UR8 Mips mit 4.4 GCC uses madd if possible
\*--------------------------------------------------------------------*/
inline int16_t WNLMS_Filter(WNLMS * p,int16_t tx,int16_t rx)
{
    int i;
    int32_t erg=0;
    int32_t erg2=0,lltmp=0;
#	ifdef WNLMS_STATISTICS
    	p->stat.CntSample++;
#	endif	        
    //if(!(p->stat.CntSample&8191)) printf("t=%d ms Copys %d Adapts %d\n",p->stat.CntSample/8,p->stat.CntCopy,p->stat.CntAdadapt);

    p->x = saturate16(IIR1(p,(int32_t)tx));
#ifdef __KERNEL__
    p->y = saturate16(HP_1 ( p, IIR3(p,(int32_t)rx)));
#else
    p->y = saturate16(IIR3(p,(int32_t)rx));
#endif
    /*------------------------------ 3 filter, teilentrollt auf 2 Sample */
    for(i=WNLMS_TAPS-2;i>=2;i-=2)
    {
        p->oh_b[i] = (int16_t)(p->h_b[i]>>8);
        p->oh_b[i+1] = (int16_t)(p->h_b[i+1]>>8);
        p->TDL[i+1] = p->TDL[i];
        p->TDL[i] = p->TDL[i-1];  // schieben
// This are all 16 bit MACS with Accumulatorsize = 32+log2(TAPS)
        erg      +=   (int32_t)(p->oh_b[i]*p->TDL[i]+p->oh_b[i+1]*p->TDL[i+1]+16)>>5;
        erg2     +=   (int32_t)(p->oh_f[i]*p->TDL[i]+p->oh_f[i+1]*p->TDL[i+1]+16)>>5;
        lltmp    +=   (int32_t)(p->TDL[i]* p->TDL[i]+p->TDL[i+1]* p->TDL[i+1]+16)>>5;
    }
    p->oh_b[1] = (int16_t)(p->h_b[1]>>8);
    p->oh_b[0] = (int16_t)(p->h_b[0]>>8);
    p->TDL[1] = p->TDL[0];
    p->TDL[0] = p->x;
    // 16 bit MACS with Accumulatorsize = 32+log2(TAPS)
    erg  +=  (p->oh_b[0]*p->TDL[0]+p->oh_b[1]*p->TDL[1])>>5;
    erg2 +=  (p->oh_f[0]*p->TDL[0]+p->oh_f[1]*p->TDL[1])>>5;
    lltmp  += (p->TDL[0]* p->TDL[0]+p->TDL[1]* p->TDL[1])>>5;
    //erg *= 256;
    //erg2*=256;
    p->SigmaX = (int32_t)((lltmp)/(WNLMS_TAPS>>5))+1;
    p->e_f = (int32_t)p->y - (int32_t) ((( erg2 + (1<<6))>>7));
    p->e_b = (int32_t)p->y - (int32_t) ( (( erg + (1<<6))>>7));

    /*
    if(((erg + (1<<11))>>12) > 32767 || ((erg + (1<<11))>>12) < -32767) {
        p->IsFatal = 1;
       // printf("IsFATAL!!\n");
      }
    */
    p->TrainErr = saturate16(IIR4(p,p->e_b));
    return saturate16(IIR2(p, p->e_f));
}
#else
/*--------------------------------------------------------------------*\
\*--------------------------------------------------------------------*/
inline int16_t WNLMS_Filter(WNLMS * p,int16_t tx,int16_t rx)
{
    int i;
    int64_t erg;
    int64_t erg2,lltmp=0;
    erg = 0;
    erg2=0;

#	ifdef WNLMS_STATISTICS
    	p->stat.CntSample++;
#	endif	        
    //if(!(p->stat.CntSample&8191)) printf("t=%d ms Copys %d Adapts %d\n",p->stat.CntSample/8,p->stat.CntCopy,p->stat.CntAdadapt);

    p->x = saturate16(IIR1(p,(int32_t)tx));
#ifdef __KERNEL__
    p->y = saturate16(HP_1 ( p, IIR3(p,(int32_t)rx)));
#else
    p->y = saturate16(IIR3(p,(int32_t)rx));
#endif

#ifdef TEST_INTEGER
    for (i=0;i<WNLMS_TAPS;i++)
      {
            p->oh_b[i] = (int16_t)(p->h_b[i]>>8);
            p->oh_f[i] = (int16_t)(p->h_f[i]>>8);
      }
#endif

    for(i=WNLMS_TAPS-1;i>=1;i--)
    {
        p->TDL[i] = p->TDL[i-1];  // schieben
#ifdef TEST_INTEGER
        // This are all 16 bit MACS with Accumulatorsize = 32+log2(TAPS)
        erg      +=   (int64_t)(p->oh_b[i]*p->TDL[i]);
        erg2     +=   (int64_t)(p->oh_f[i]*p->TDL[i]);
        lltmp    +=   (int64_t)(p->TDL[i]* p->TDL[i]);
#else
        erg      +=  ((int64_t)p->h_b[i]*(int64_t)p->TDL[i]);
        erg2     +=  ((int64_t)p->h_f[i]*(int64_t)p->TDL[i]);
        lltmp    +=   (int64_t)(p->TDL[i]* p->TDL[i]);
#endif
    }
 
    p->TDL[0] = p->x;
#ifdef TEST_INTEGER
    // 16 bit MACS with Accumulatorsize = 32+log2(TAPS)
    erg  +=  (p->oh_b[0]*p->TDL[0]);
    erg2 +=  (p->oh_f[0]*p->TDL[0]);
    //erg *= 256;
    //erg2*=256;
    p->e_f = (int32_t)p->y - (int32_t) ((( erg2 + (1<<11))>>12));
#else
    erg  +=  (p->h_b[0]*p->TDL[0]);
    erg2 +=  (p->h_f[0]*p->TDL[0]);
    p->e_f = (int32_t)p->y - (int32_t) ((( erg2 + (1<<19))>>20));
#endif
    lltmp  += (int64_t)(p->TDL[0]* p->TDL[0]);
    p->SigmaX = (int32_t)(lltmp/WNLMS_TAPS)+1;
#ifdef TEST_INTEGER
    /*
    if(((erg + (1<<11))>>12) > 32767 || ((erg + (1<<11))>>12) < -32767) {
        p->IsFatal = 1;
       // printf("IsFATAL!!\n");
      }
    */
    p->e_b = (int32_t)p->y - (int32_t) ( (( erg + (1<<11))>>12));
#else
    if(((erg + (1<<19))>>20) > 32767 || ((erg + (1<<19))>>20) < -32767) p->IsFatal = 1;
    p->e_b = (int32_t)p->y - (int32_t) ( (( erg + (1<<19))>>20));
    
#endif
    p->TrainErr = saturate16(IIR4(p,p->e_b));
    return saturate16(IIR2(p, p->e_f));
}
#endif
/*--------------------------------------------------------------------*\
\*--------------------------------------------------------------------*/
inline void WNLMS_Adapt(WNLMS * p)
{
    int i;
    int64_t MueEff;
    
    p->TrainCnt++;
    if(!(p->TrainCnt&1023))
    {
        p->Mue -= p->Mue >> 4;
        if(p->Mue < MIN_MUE) p->Mue = MIN_MUE;
    }
    MueEff = (int64_t)( (p->Mue * ( 20000000>>5  ))/((p->SigmaX>>5 ) + 1) );

    if(MueEff > MAX_MUE*2) MueEff= 2*MAX_MUE;
   // printf("Mueeff =%d\n",MueEff);
    for(i=0;i<WNLMS_TAPS;i++)
    {
#ifdef TEST_INTEGER
        p->h_b[i] += ((int32_t)((MueEff  * p->TDL[i])>>8) * p->e_b + (1<<14))>>15;
#else
        p->h_b[i] += ((((((int64_t)(MueEff )) * (int64_t)(p->e_b*(int32_t)p->TDL[i])) + (1<<22) ) >> 23));
#endif


#if PRINT_WNLMS_COEFS        
        if( p->TrainCnt == 100000 )
        //if( p->TrainCnt == 60000 )
        {
		//	EC_DBG(("%d %d\n", i, (int)p->h_b[i]));
			EC_DBG(("%d\n", (int)p->h_b[i]));
			//if( !( ( i + 1) & 15 ) )
			//{
			//	EC_DBG(("...\n"));
			//}
        }
#endif        
    }
}

/*--------------------------------------------------------------------*\
\*--------------------------------------------------------------------*/
inline void WNLMS_DoCopy(WNLMS * p)
{
    int i;
    for (i=0;i<WNLMS_TAPS;i++)    p->h_f[i] = p->h_b[i];
    for (i=0;i<WNLMS_TAPS;i++)    p->oh_f[i] = p->h_b[i]>>8;
}
/*--------------------------------------------------------------------*\
\*--------------------------------------------------------------------*/
#if NOT_YET_USED
	static void WNLMS_DoResetFilter2(WNLMS * p)
	{
	    int i;
	    for (i=0;i<WNLMS_TAPS;i++)    p->h_f[i] = 0;
	}
#endif	

/*--------------------------------------------------------------------*\
\*--------------------------------------------------------------------*/
void
WNLMS_Init (WNLMS * p,unsigned ResetCoeffs)
{
  int32_t ec_coeffs[WNLMS_TAPS];
  int i;
  if(ResetCoeffs== RST_KEEP_COEFS ) for (i=0;i<WNLMS_TAPS;i++) ec_coeffs[i]=p->h_f[i];
  memset (p, 0, sizeof (WNLMS));
  if(ResetCoeffs== RST_KEEP_COEFS ) for (i=0;i<WNLMS_TAPS;i++) p->h_f[i]= ec_coeffs[i];


  // EC_DBG(("WNLMS_Init\n"));
  p->Mue = MAX_MUE;
  p->tmpCheck = 99;
  p->TrainCnt = 0;
  p->y_best = p->e_best = 1000;
  p->AdaptorInhibitCnt = 32000; // 4 seconds are enough?
  p->AmplThres = 1024;
}

/*--------------------------------------------------------------------*\
\*--------------------------------------------------------------------*/
#if NOT_YET_USED
static void WNLMS_Reset(WNLMS * p)
{
   memset (p,0,sizeof(WNLMS));
   p->Mue = MAX_MUE;
   p->TrainCnt = 0;
   p->y_best= p->e_best = 1000;
   // TODO . . . .
}
#endif

#ifndef __KERNEL__
    static FILE *fp=NULL;
    void sav(int16_t *in,int len)
    {
        if (fp==NULL) fp=fopen("mbtestout.pcm","wb");

    if(fp!= NULL) {
    fwrite(in,len,sizeof(int16_t),fp);
    printf("wnlms saved\n");

    }
    }
#endif
/*--------------------------------------------------------------------*\
\*--------------------------------------------------------------------*/
void WNLMS_CancelEcho( WNLMS * p, const int16_t * tx, const int16_t * rx, int16_t * ex, int nSamples ) 
{
	int i;
	//pntsn( WNLMS_CancelEcho );  
	for( i = 0; i < nSamples; i++ )
	{
		if (abs(rx[i]) > 30000) p->AdaptorInhibitCnt = WNLMS_TAPS + 4;  // safety first
        // fuer den Fall starker Nichtlinaritäten im Sender
		if (abs(tx[i]) > 25000) p->AdaptorInhibitCnt = WNLMS_TAPS + 4;

	    ex[i] =  WNLMS_Filter( p, tx[i], rx[i] );
	    WNLMS_DTD(p,p->x);
	    if(p->DoAdapt) WNLMS_Adapt(p);
	    if(p->DoCopy)  WNLMS_DoCopy(p);
	}

#if 0
for(i=0;i<nSamples;i++) ex[i]=(int16_t) (p->h_b[128+i]>>10);
if(1) {//sav(ex,WNLMS_TAPS);
 sav(ex,nSamples);
printf("%d %d %d\n",p->stat.CntSample,p->stat.CntAdadapt,p->stat.CntCopy);
}
#else
#   ifndef __KERNEL__
       // sav(ex,nSamples);
#   endif
#endif


}




