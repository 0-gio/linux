#ifndef EC_TYPES_H_INCLUDED
#define EC_TYPES_H_INCLUDED

#include "ffttypes.h"
#include "config.h"
#include "adaptor_statemachine.h"
#include "auxx.h"

#if TEST_WNLMS
#	include "ec_wnlms.h"
#endif

#ifdef EC_ISDN
	/* samples must be aLaw PCM */
	typedef unsigned char tSample;
#else /* EC_ISDN */
	/* samples must be Linear PCM */
	typedef signed short tSample;
#endif /* EC_ISDN */

#define LOG2_FLMS_BLOCK_LEN    		(7)
#define FLMS_BLOCK_LEN    			( 1 <<   LOG2_FLMS_BLOCK_LEN )		// 128
#define FLMS_FFT_LEN      			( 1 << ( LOG2_FLMS_BLOCK_LEN + 1 ))	// 256
#define LOG2_COMPLEX_FFT_LEN		LOG2_FLMS_BLOCK_LEN
#define COMPLEX_FFT_LEN   			( 1 << LOG2_COMPLEX_FFT_LEN )		// 128
//#define COMPLEX_FFT_LEN   		(FLMS_FFT_LEN>>1)
#define POWER_LEN         			((FLMS_FFT_LEN>>1)+1)
#if defined(EC_DELAYBLOCKS)
/* altes bitfile nur noch 5010 */
#	define DELAYLEN          			(EC_DELAYBLOCKS*FLMS_BLOCK_LEN)
#else
/* neues bitfile */
#	define DELAYLEN          			(3*FLMS_BLOCK_LEN)
#endif	// EC_DELAYBLOCKS

//bk
#define NLP_EN_PWR 					(1300L*1300L)*FLMS_BLOCK_LEN // 216000000L // gemessene Max Tx Leistung bei normalen Gespräche über Mini
//end bk


struct Event_;
struct AwkLine_;

typedef struct WatchDog_
{
	short					cntSecurityReset;
	const struct Event_ *	event;
	CND_AWK_LINE( struct AwkLine_ *	pAwkLine; )
}WatchDog;

typedef struct DialToneProtection_
{
	short			bDialTone;
	tReal2			nDialTones;
	tReal2			nConseqNoLongDialTones;
	tReal2			nECMute;
	short			bECMute;
	short 			bTestForDialTone;
	short			stateID;
}DialToneDetection;

typedef struct INT_ECHO_FLMS_ {
    tReal   		x[FLMS_FFT_LEN];        /*--- Achtung! C55 TI-FFT: alle FFT Buffer muessen 32 Bit aligned sein! ---*/
	COMPLEX 		W[COMPLEX_FFT_LEN];
	COMPLEX 		WAct[COMPLEX_FFT_LEN];  // active filter coefficients

	tFft *			fft;
	Adaptor			adaptor;
	unsigned short 	resetDelay;
	tReal2			stepCnt;
	tReal2			stepCntCall;
	tReal2			t_ms;
	tReal2			tCall_ms;
	tReal2			cntCall;
	short			cntDown_PrintCoefsMIPS;
	short			cntDown_PrintCoefsC55;
	CND_MUTE_EC_ON_DIALTONE( DialToneDetection	dialToneDetection; )
	CallBack 		callBack;
	WatchDog  		watchDog;
	CND_CALC_ENERGY_64_SAMPLE_BLOCKS( EnergyInWindow	enWin; )

} INT_ECHO_FLMS;

typedef struct ecvars {
    unsigned short bKanal_;
    unsigned short codecChannel_;


#if TEST_WNLMS
	unsigned short IsViolation;
#endif

	/* fuer async reset */
	unsigned short 	bAsyncReset;
	unsigned short 	Reset;
	unsigned short 	ResetbUseG711Quant;

	unsigned short 	bUseG711Quant;
    tReal 			TmpRx[FLMS_BLOCK_LEN];
	tReal 			TmpRx_2nd[FLMS_BLOCK_LEN];
	tReal	    	bActiveFilterIsBest;
	unsigned short 	TmpRxWritePos;
    tReal *			TmpTx;
    tSample			delaybuf[DELAYLEN];
	unsigned short 	DelayWrite;
	unsigned short 	DelayRead;
    unsigned short 	bOmitAdaptationOnCED;
    tReal2   		CED_Vars[9];
#if defined(EC_MEASUREDELAY) && defined(EC_STAT)
	unsigned short	TxFirst, TxStart, RxFirst, RxStart;
#endif
	unsigned short	NLPshift;
    unsigned short	NLPEnCnt;
    unsigned short	NLPDisCnt;

	tReal2 		  	amp;

	Powers  		pw;		// powers in experimatal filter
	Powers  		pwAct;	// powers in active filter
#if SUBTRACT_DC_OFFSET_EXPAVG
	tReal			dcOffset_Tx;
	tReal			dcOffset_Rx;
#endif

#if TEST_WNLMS
	WNLMS 			wnlms;
    tReal 			TmpRxWNLMS[	FLMS_BLOCK_LEN];
    tReal 			TmpTxWNLMS[	FLMS_BLOCK_LEN];
	tReal 			exWNLMS[	FLMS_BLOCK_LEN];
#endif

#	if EXPLORE_ENDIANESS
	tReal2			u0x01020304;
	tReal2			u0x00010002;
	tReal			u0x0102;
	tReal			arr_tReal[4];
#	endif
	/*--- Achtung! flms MUSS das letzte Objekt der Struktur sein! ---*/
    INT_ECHO_FLMS 	flms;
    /*--- hier nichts mehr einfuegen! ---*/
} ECVARS;

#endif	// EC_TYPES_H_INCLUDED
