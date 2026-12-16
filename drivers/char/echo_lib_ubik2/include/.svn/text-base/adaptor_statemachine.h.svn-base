#ifndef ADAPTOR_STATEMACHINE_INCLUDED
#define ADAPTOR_STATEMACHINE_INCLUDED
			// Profi-Voip mit Postfilter


#include "ffttypes.h"
//#include "ec_output.h"


#define N_AUTOCORRS			6
#define NUMVARNAMES			64

#define UNUSED_VAR( x )		x = x
struct Adaptor_;

//#define SIG_AcceptPowers		StateVars_Power * s, tReal2 txPw, tReal2 rxPw, tReal2 exPw
#define SIG_AcceptPowers		StateVars_Power * s, const Powers * pw
#define SIG_QualityUpdate		struct Adaptor_ * ad, const Powers * pw, const Powers * pwAct
#define SIG_QualityEvHandler	struct Adaptor_ * ad
#define SIG_Entry				struct Adaptor_ * ad

enum
{
	/*0*/	ADSM_NO_EVENT,
	/*1*/	ADSM_TX_POWER_LO,
	/*2*/	ADSM_TX_POWER_HI,
	/*3*/	ADSM_STABLE_COEFS,
	/*4*/	ADSM_START_OF_NEW_CALL,
	/*5*/	ADSM_DOUBLETALK,
	/*6*/	ADSM_BAD_ADAPTATION,
	/*7*/	WATCHDOG_SECURITY_RESET,
	/*8*/	WATCHDOG_DOUBLETALK_TIMEOUT,
	/*9*/	WATCHDOG_BAD_ADAPTATION
};


enum
{
	CMD_DO_NOTHING,
	CMD_COPYCOEFS_EXP_TO_ACT_IMMATURE,
	CMD_COPYCOEFS_EXP_TO_ACT_MATURE,
	CMD_COPYCOEFS_ACT_TO_EXP,
	CMD_RESET
};

#if SEARCH_CMD_NULL_POINTER
	extern short lastQualityID;
#endif

#if defined(__TMS320C55X__)
#	define NORM16( x, res ) 	res = _norm( x )
#	define NORM32( x, res ) 	res = _lnorm( x )
#elif defined(CONFIG_MIPS)
#	define CLZ( x )				__asm__ ("clz %0, %1" : "=r" (x) : "r" (x));
#	define CLO( x )				__asm__ ("clo %0, %1" : "=r" (x) : "r" (x));
#elif defined(CONFIG_ARM) || defined(MAINTEST)
    /*--------------------------------------------------------------------------------*\
     * gcc 4.4.2.__builtin_clz
    Returns the number of leading 0-bits in x, starting at the most significant bit position.
    If x is 0, the result is undefined -> nein beim ARM liefert er korrekt 32
    \*--------------------------------------------------------------------------------*/
#	define CLZ( x )				(x) = __builtin_clz(x)
#	define CLO( x )				(x) = __builtin_clz(~x)
#else //__TMS320C55X__

#	define CLZ( x )				(x) = __builtin_clz(x)
#	define CLO( x )				(x) = __builtin_clz(~x)
#endif // HOST

#if defined(__TMS320C55X__)
#	define NORM32MIN2( x, res ) if( x ){ NORM32( x, res ); ( res ) -= 2; }else { ( res ) = 0; }
#	define MIN( a, b )			_min( ( a ), ( b ) )
#elif defined(CONFIG_MIPS) || defined(CONFIG_ARM) || defined(MAINTEST)
#	define NORM32( x, res ) 	res = (x);\
								if( res> 0 ){ 	CLZ( res ); }\
								else{ 			CLO( res ); }\
								if( x ){ res--; }

#	define NORM32MIN2( x, res ) res = (x);\
								if( res> 0 ){ 	CLZ( res ); }\
								else{ 			CLO( res ); }\
								if( x ){ res -= 3; }

#	define NORM16( x, res ) 	NORM32( x, res )\
									if( res ){ res -=16; }
#	define MIN( a, b )			( ( ( a ) < ( b ) ) ? a : b )
#else  //defined(CONFIG_MIPS) || defined(CONFIG_ARM) || defined(MAINTEST)
#	define NORM32( x, res ) 	res = (x);\
								if( res> 0 ){ 	CLZ( res ); }\
								else{ 			CLO( res ); }\
								if( x ){ res--; }
#	define NORM32MIN2( x, res ) res = (x);\
								if( res> 0 ){ 	CLZ( res ); }\
								else{ 			CLO( res ); }\
								if( x ){ res -= 3; }


#	define NORM16( x, res ) 	NORM32( x, res )\
									if( res ){ res -=16; }

#	define MIN( a, b )			( ( ( a ) < ( b ) ) ? a : b )

#endif  //HOST




#define NORMALIZE32( a, ns_a )\
			{\
				int na_		= 0;\
				NORM32MIN2( a, na_ );\
				if( na_ >= 0 )	{ a <<= na_; EC_ASSERT( na_ < 32 ); }\
				else			{ a >>= (-na_); EC_ASSERT( -na_ < 32 );}\
				ns_a		+=  na_;\
			}


typedef struct Powers_
{
	tReal2 rx;
	tReal2 tx;
	tReal2 ex;
#if TEST_WNLMS
	tReal2 exWNLMS;
#endif
#if EXPLORE_DC_OFFSET
	tReal2 rxWithDCOfs;
	tReal2 txWithDCOfs;
#endif
}Powers;

typedef struct Means_
{
	tReal sTxMean; // mean value of samples, not of power
	tReal sRxMean; // mean value of samples, not of power
	tReal sExMean; // mean value of samples, not of power
}Means;

typedef struct Boundary_
{
	short				shift;		// constant
	tReal2				nConseq;
	struct Boundary_ *	closer;
	struct Boundary_ *	wider;
}Boundary;

typedef struct Boundaries_
{
	Boundary	boundary_1_2th;
	Boundary	boundary_3_4th;
	Boundary	boundary_7_8th;
	Boundary	boundary_15_16th;
	Boundary *	curr;
	Boundary *	widest;
}Boundaries;



typedef struct AdaptorConstants_
{
	//	TxS_WaitingForAnalysable
	short	nWaitingForAnalysable;

	// TxS_ExcludeConstSignal
	short 	shiftTxAvg;
	short 	shiftRxAvg;
	short	nConstantTxPeriod;
	short	txPowerRangeShift;
	short	shiftComparison;

	// TxS_ExcludeConstSignal
	short	nDTCountdownLength;
	tReal2	txPowerThresh;
	//
	short	log2TxPowerRange;

	// Double Talk Detection with Autocorrelation
	short	nMinGoodCoefSets;
	short	dMaxAvgShift;
	short	shiftdMaxHiLo;
	short	maxAllowedRatio_dMax_dMin;
	short	nRequiredndMaxLowEnough;
	short	nRequiredndMaxStableEnough;
	short	autocorrShifts[N_AUTOCORRS];
	short	nCallsBeforeSecurityReset;
	short	nBoundary_ConseqMax;
	short	nQuality_ConseqMax;
	tReal2	maxDoubleTalkTime_ms;
	int		max_nConseqBad_Act;
	int		nPeriod_TillDecay_pwBest;
	int		qualityDecayShift;
	int		partialUpdateShift;
}AdaptorConstants;

extern const AdaptorConstants adaptorConsts;


typedef struct Event_
{
	const unsigned char *	name;
	short					id;
}Event;


typedef struct Command_
{
	const unsigned char *	name;
	short					id;
}Command;


extern const Event	Ev_SecurityReset;
extern const Event	Ev_DoubleTalk_Timeout;
extern const Event	Ev_Bad_Adaptation_Watchdog;

//struct DoubleTalkState_;





typedef struct tReal2S_ // tReal2 which is left shifted
{
	tReal2	x;
	short	ns;
}tReal2S;

struct WatchDog_;
struct StateVars_AutoCorr_;

typedef void ( * FP_CallBack_ToWD ) ( struct WatchDog_ * 			wd, const Event * ev );
typedef void ( * FP_CallBack_ToAD ) ( struct StateVars_AutoCorr_ * 	sad, const Event * ev, const char * publisher );

typedef struct CallBack_
{
	struct WatchDog_ * 				watchDog;
	struct StateVars_AutoCorr_ *	stateVars_AC;
	FP_CallBack_ToWD 				PublishToWatchdog;
	FP_CallBack_ToAD 				PublishToAdaptor;
}CallBack;



#if OUTPUT_AWK_LINE
typedef struct MatlabTextreadString_
{
	const char * 	varNames[NUMVARNAMES];
	tReal			iNext;
	tReal			bReadyToPrintFormatFile;
}MatlabTextreadString;
#endif

#if OUTPUT_AWK_LINE
typedef struct AwkLine_
{
	tReal2					txPw;
	tReal2					txPwWithDCOfs;
	tReal2					TxPowerThreshold;
	tReal2					txPwAvg;
	tReal2					powerJoker;
	tReal2					rxPwThresAvg;
	tReal2					bRxPowerThreshold;
	short					nTxPwHi;
	tReal2					rxPw;
	tReal2					rxPwWithDCOfs;
	tReal2					exPw;
	tReal2					exPwAct;
	tReal2					exPwBest;
	tReal2					rxPwBest;
	short					nAvgNear;
	short					nAvgDistant;
	tReal2					txPowerRangeHi;
	tReal2					txPowerRangeLo;
	short					nDTD;
	short					bAdapting;
	unsigned short 			codecChannel;
	short					bUpdate;
	short					adStateID;
	short					pwStateID;
	short					qStateID;
	tReal2 					d0;
	tReal2 					d1;
	tReal2 					d2;
	tReal2 					dMax;
	tReal2 					dMin;
	tReal2 					dMaxAvg;
	tReal2					dMaxAvg_pessimistic;
	tReal2 					dMaxHi;
	tReal2 					dMaxLo;
	short					ndMaxLowEnough;
	short					ndMaxStableEnough;
	short					nConseq;
	short					boundariesShift;
	tReal2					cntCall;
	short					bDialTone;
	tReal2					nDialTones;
	tReal2					nConseqNoLongDialTones;	
	tReal2					nECMute;
	short					bECMute;
	short					stateID;
	tReal2					t_ms;
	short					eventID_adaptor;
	short					eventID_power;
	short					eventID_quality;
	short					eventID_watchdog;
	short					cmdID;
	short					nConseqPositiveERL;
	CND_SCHEDULED_RESET_EXPLORE_DELAY( unsigned short resetDelay; )
	// WNLMS
	tReal2					exPwWNLMS;
	short					bAdaptingWNLMS;
	tReal2					x_average;
	tReal2					y_average;
	tReal2					Mue;
	tReal2					DoCopy;
	tReal2					TrainCnt;
	tReal2					ThresholdX;
	MatlabTextreadString	textreadString;
}AwkLine;

#endif


typedef struct StateVars_AutoCorr_
{
	const Event *		event;
	tReal2S				acorrs[		N_AUTOCORRS];
	tReal2S				dMax;
	tReal2S				dMin;
	tReal2S				dMaxAvg;
	tReal2S				dMaxAvg_pessimistic;
	tReal2S				dMaxHi;
	tReal2S				dMaxLo;
	short				ndMaxLowEnough;
	short				ndMaxStableEnough;
	Boundaries			boundaries;
	tReal2 				a0;
	tReal2 				a1;
	tReal2				doubleTalkTime_ms;
	tReal2				singleTalkTime_ms;
	tReal2				cntDown_ResetDuringCall_ms;
	const CallBack *	callBack;
#if OUTPUT_AWK_LINE
	AwkLine *			pAwkLine;
#endif
}StateVars_AutoCorr;



typedef struct StateVars_Power_
{
	short				bNLPPowerOK;
	short				nTxPwHi;
	tReal2				txPwAvg;
	tReal2				rxPwAvg;
	tReal2				txPwAvgAtStartOfPeriod;
	short				nAvgNear;
	short				nAvgDistant;
	tReal2				txPowerRangeHi;
	tReal2				txPowerRangeLo;
	short				nDTD;
	const Event **		ppEvent;
	const CallBack *	callBack;
#if OUTPUT_AWK_LINE
	AwkLine *			pAwkLine;
#endif
}StateVars_Power;


typedef struct StateVars_Quality_
{
	short				nConseqPositiveERL;
	Powers				pwBest;
	tReal2				cntTillDecay_pwBest;
	const Command *		cmd;
	const Event *		ev;
	tReal2				nConseqBad_act;
	tReal2				bActBadForTooLong;
}StateVars_Quality;


typedef struct TxPowerState_
{
	const unsigned char *				name;
	const short							id;
	short								( * Entry )						( struct Adaptor_ * a );
	short								( * Exit )						( struct Adaptor_ * a );
	const struct TxPowerState_ *		( * AcceptPowers )				( SIG_AcceptPowers );
	short								( * BRunFLMSAdaptor )			( const StateVars_Power * s );
}TxPowerState;

struct Adaptor_;

typedef struct AutocorrState_
{
	const unsigned char *				name;
	const short							id;
	void								( * Entry )						( SIG_Entry );
	void								( * Exit )						( StateVars_AutoCorr * s );
	void								( * Autocorr )					( StateVars_AutoCorr * s, const COMPLEX *W, short log2Len );
	short								( * BUpdateFilterCoefs )		( StateVars_AutoCorr * s );
	const struct AutocorrState_ *		( * EventHandler )				( struct Adaptor_ * a );
}ACState;

struct QualityState_;

typedef struct QualityState_
{
	const unsigned char *				name;
	const short							id;
	void								( * Entry )						( StateVars_Quality * q );
	void								( * Exit )						( StateVars_Quality * q );
	void								( * Update )					( SIG_QualityUpdate );
	const struct QualityState_ *		( * EventHandler )				( SIG_QualityEvHandler );
	const Command * 					( * GetCmd )					( StateVars_Quality * q );
}QualityState;

struct Adaptor_;

typedef struct Adaptor_
{
	const TxPowerState *		txPowerState;
	const ACState *				autocorrState;
	const QualityState *		qState;
	StateVars_Power				stateVarsPower;
	StateVars_AutoCorr			stateVarsAutoCorr;
	StateVars_Quality			stateVarsQuality;

#if OUTPUT_AWK_LINE
	AwkLine						awkLine;
#endif
}Adaptor;



#if SM_OUTPUT
	void						AdSM_PrintMarker( void );
#endif

struct INT_ECHO_FLMS_;
struct AwkLine_;

struct ecvars;
void 						AdSM_InitAdaptor( 				Adaptor * a, const CallBack * cb );
void						AdSM_ResetAdaptor( 				Adaptor * a, unsigned int reset );
void 						AdSM_ResetQualityState( 		Adaptor * a );
void 						AdSM_InitAdaptor( 				Adaptor * a, const CallBack * cb );
void						AdSM_AcceptPowers( 				Adaptor * a, Powers * pw, unsigned short bUseG711Quant );
short						AdSM_BUpdateFilterCoefs(		Adaptor * a );
short						AdSM_BRunFLMSAdaptor(			const Adaptor * a );
int 						AdSM_BTxPowerHi( 				tReal2 txPw, tReal2 rxPw );
void						AdSM_QualityTransition( 		SIG_Entry, const QualityState * sOld, const QualityState * sNew );
void						AdSM_QualityEventHandler(		SIG_QualityEvHandler );
void 						AdSM_DoubleTalkDetection( 		Adaptor * a, const COMPLEX *W, short log2Len );
void 						AdSM_PublishEvent( 				StateVars_AutoCorr * s, const Event * ev, const char * publisher );
void 						PrintBuild( 					void );
const StateVars_Power * 	GetStateVarsPower_Const( 		const Adaptor * a );
const StateVars_AutoCorr* 	GetStateVars_AC_Const( 			Adaptor * a );
StateVars_AutoCorr *		GetStateVars_AC(				Adaptor * a );
void 						WD_Init( 						struct INT_ECHO_FLMS_ * flms );
int 						BQuality_greater_Best( 			Adaptor * ad, const Powers * pw );
const Event * 				GetAdrOf_Qev_no_Event( 			void );
const Event * 				GetAdrOf_Ev_noEvent( 			void );
//void 						Playground( void );

void 						AwkLineInit( struct AwkLine_ * a );

#endif	// ADAPTOR_STATEMACHINE_INCLUDED
