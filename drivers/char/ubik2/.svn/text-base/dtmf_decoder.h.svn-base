/*
 * \file: dtmf_decoder.h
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
#ifndef __dtmf_decoder_H__
#define __dtmf_decoder_H__


#define MODIFICATIONS	0	
#if MODIFICATIONS
// output
#	define OUTPUT_DATA_FOR_MATLAB_AWK_DECLOHI	0
#	define SUPPRESS_OUTPUT						1
#	define WRITE_DATA_AFTER_DIAL_TONE_FILTER	0	// this define must be synchronized with the one in pcmroute_dtmfscan.c
#	define BOUTPUT_ENERGY						0	
#	define BOUTPUT_FOR_MATLAB					0	
#	define BOUTPUT_FOR_MATLAB_DECLOHI			0
	
// tests

#else
// output
#	define OUTPUT_DATA_FOR_MATLAB_AWK_DECLOHI	0
#	define SUPPRESS_OUTPUT						0
#	define WRITE_DATA_AFTER_DIAL_TONE_FILTER	0	// this define must be synchronized with the one in pcmroute_dtmfscan.c
#	define BOUTPUT_ENERGY						0	
#	define BOUTPUT_FOR_MATLAB					0	
#	define BOUTPUT_FOR_MATLAB_DECLOHI			0
	
// tests
#endif

#if BOUTPUT_ENERGY
#	define OUTPUT_ENERGY( a )					Output_Energy( a )
#else
#	define OUTPUT_ENERGY( a )	
#endif

#if BOUTPUT_FOR_MATLAB
#	define OUTPUT_FOR_MATLAB( a )				Output_forMatlab( a )
#else
#	define OUTPUT_FOR_MATLAB( a )	
#endif

#if BOUTPUT_FOR_MATLAB_DECLOHI
#	define OUTPUT_FOR_MATLAB_DECLOHI( a )		Output_forMatlab_DecHiLo( a )
#else
#	define OUTPUT_FOR_MATLAB_DECLOHI( a )	
#endif

#if defined(CAPI_AB)
#	include <stdio.h>
#	define DBG(arg) printf arg
#else
#	if MODIFICATIONS
#		define DBG(arg)	printk arg			
#	else
#		define DBG(arg)	
#	endif	
#endif

#define pnt( x ) 	DBG(("%s\t%d\t", 	#x, x ));
#define pntn( x )	DBG(("%s\t%d\t\n", 	#x, x ));

/*------------------------------------------------------------------------*\ 
\*------------------------------------------------------------------------*/
typedef struct DTMF_DECODER{
	short TDL[32+16];
	int   EL[16],EH[16];
	int fCnt[8];
	unsigned short FL[16],FH[16],FMirr,PhiHigh,PhiLow;
    int BlockCnt;
	int DecLow,DecHigh,fCntHigh,fCntLow;
	int DTMF_EnLoHi;
	int DTMF_EnLo;
	int DTMF_EnHi;
	int t_ms;
	int	t_ms_atBlockCnt;
	int Energy;
    int State;
	int RecognizedDTMF;
	int SymbolCnt;
	int ThresEnergy;
	int NoSigCnt;
	int nDTMFScanned;
	int min_off_f_count;
	int PauseCnt;  // prevent double detection for short Interrupts
    int LastDTMF;
	int Delete;
} DTMF_DECODER;


int dtmf_decode_32_samples_8kHz(DTMF_DECODER *p,short *in, int increment, int *pDelete);
void dtmf_decode_reset           (DTMF_DECODER * work);

// default modus is 0
void dtmf_decode_init            (DTMF_DECODER * work,int modus);


#endif /* __dtmf_decoder.h_H__ */

