/*! --------------------------------------------------------------------*\
 * File:   int_wnlms.h
 * Author: mbrueggenwirth
 *
 * Created on 10. August 2010, 13:35
 \*---------------------------------------------------------------------*/

#ifndef _INT_WNLMS_H
#define	_INT_WNLMS_H

#include "ec_common.h"

#ifdef	__cplusplus
extern "C"
{
#endif

#ifdef __KERNEL__
#	include <linux/types.h>
#else
#	include <stdint.h>
#endif

//#include "config.h"

#define WNLMS_STATISTICS
//#undef WNLMS_STATISTICS

#define WNLMS_TAPS 64
    
#if TEST_WNLMS
#	define NSAMPLES_EX_WNLMS		128
#endif

typedef struct WNLMS_
{
    int32_t h_b[WNLMS_TAPS];
    int32_t h_f[WNLMS_TAPS];
    int16_t TDL   [WNLMS_TAPS];

#if 1
    int16_t oh_b[WNLMS_TAPS];
    int16_t oh_f[WNLMS_TAPS];
    int16_t od_deltab[WNLMS_TAPS];
#endif

    int32_t SigmaX;
    int32_t AmplThres;
    unsigned AmplThresCnt;
    int TrainCnt;
    int IsFatal;

    int32_t e_b;
    int32_t e_f;
    int32_t Mue;
    int32_t tmpCheck;
    

    /*----------------------- pre and postfilter first order --*/
    int32_t IIR1_x_1;
    int32_t IIR1_y_1;
    int32_t IIR2_x_1;
    int32_t IIR2_y_1;
    int32_t IIR3_x_1;
    int32_t IIR3_y_1;
    int32_t IIR4_x_1;
    int32_t IIR4_y_1;
    int32_t IIR5_x_1;
    int32_t IIR5_y_1;
    int32_t IIR6_x_1;
    int32_t IIR6_y_1;
    int16_t x,y;
    int16_t TrainErr;
    
#if TEST_WNLMS
	unsigned int cntDown_PrintCoefsWNLMS;
#endif    


#if 1
    int DoAdapt, DoCopy,DoCopyCnt,DoResetFilter2;
    unsigned GoodTelefonCount;
    unsigned AdaptorInhibitCnt;
    unsigned CopyInhibitCnt;

   
    unsigned StartupCnt;
    int32_t e_best;
    int32_t y_best;
    int32_t y_average;
    int32_t x_average;
    int32_t e_b_average;
    int32_t e_f_average;

#endif
#ifdef WNLMS_STATISTICS
struct  {
    uint32_t CntAdadapt;
    uint32_t CntCopy;
    uint32_t CntSample;
    uint32_t CntResetFilter2;
} stat;
#endif

}WNLMS;

extern const int32_t ThresholdX;

void    WNLMS_Init(			WNLMS * p,unsigned ResetCoeffs);
void 	WNLMS_CancelEcho( 	WNLMS * p, const int16_t * tx, const int16_t * rx, int16_t * ex, int nSamples );


#ifdef	__cplusplus
}
#endif

#endif	/* _INT_WNLMS_H */

