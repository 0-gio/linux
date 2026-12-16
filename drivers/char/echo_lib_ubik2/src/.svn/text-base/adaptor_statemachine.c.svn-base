#if defined(__KERNEL__) || defined(__DSP__) || defined(MAINTEST)
#include "pcmroute.h"
#include "pcmroute_intern.h"
#endif/*--- #if defined(__KERNEL__) || defined(__DSP__) ---*/

#include "config.h"
#include "ecdebug.h"
#include "ec_output.h"
#include "ec_types.h"


#if defined(NUM_EC_INSTANCES) || defined(WIN32)
#if NUM_EC_INSTANCES!=0

#include "intecho.h"
#include "fftlib.h"
#if defined(__TMS320C55X__)
#	include "messageBox.h"
#endif


#if defined(__TMS320C55X__) && !defined(ECHO_SIM)
#		pragma DATA_SECTION( Ev_noEvent,						"tdm_section");
#		pragma DATA_SECTION( Ev_TxPower_Hi,						"tdm_section");
#		pragma DATA_SECTION( Ev_TxPowerLo,						"tdm_section");
#		pragma DATA_SECTION( Ev_StartOfNewCall,					"tdm_section");
#		pragma DATA_SECTION( Ev_SecurityReset,					"tdm_section");
#		pragma DATA_SECTION( Ev_DoubleTalk_Timeout,				"tdm_section");
#		pragma DATA_SECTION( Ev_Bad_Adaptation_Adaptor,			"tdm_section");
#		pragma DATA_SECTION( Ev_Bad_Adaptation_Watchdog,		"tdm_section");
#		pragma DATA_SECTION( Cmd_doNothing,						"tdm_section");
#		pragma DATA_SECTION( Cmd_copyCoefsExpToAct_immature,	"tdm_section");
#		pragma DATA_SECTION( Cmd_copyCoefsExpToAct_mature,		"tdm_section");
#		pragma DATA_SECTION( Cmd_copyCoefsActToExp,				"tdm_section");
#		pragma DATA_SECTION( Cmd_reset,							"tdm_section");
#		pragma DATA_SECTION( Qev_no_Event,						"tdm_section");
#		pragma DATA_SECTION( Qev_WaitingForFirstAdaptation,		"tdm_section");
#		pragma DATA_SECTION( Qev_WaitingForStableCoefs,			"tdm_section");
#		pragma DATA_SECTION( Qev_Mature,						"tdm_section");
#		pragma DATA_SECTION( Qev_TxLo,							"tdm_section");
#		pragma DATA_SECTION( Qev_TxHi,							"tdm_section");
#		pragma DATA_SECTION( Qev_Entering_ProbeSingleTalk,		"tdm_section");
#		pragma DATA_SECTION( Qev_Entering_ProbeDoubleTalk,		"tdm_section");
#		pragma DATA_SECTION( Qev_Entering_Idle,					"tdm_section");
#		pragma DATA_SECTION( TxS_WaitingForAnalysable,			"tdm_section");
#		pragma DATA_SECTION( TxS_ExcludeConstSignal,			"tdm_section");
#		pragma DATA_SECTION( TxS_Hi,							"tdm_section");
#		pragma DATA_SECTION( TxS_Lo,							"tdm_section");
#		pragma DATA_SECTION( Bev_StableCoefs,					"tdm_section");
#		pragma DATA_SECTION( Bev_AboveBoundary,					"tdm_section");
#		pragma DATA_SECTION( Bev_BelowBoundary,					"tdm_section");
#		pragma DATA_SECTION( Bev_SwitchToCloserBoundary,		"tdm_section");
#		pragma DATA_SECTION( Ev_StableCoefs,					"tdm_section");
#		pragma DATA_SECTION( Ev_DoubleTalk,						"tdm_section");
#		pragma DATA_SECTION( ACS_WaitingForFirstAdaptation,		"tdm_section");
#		pragma DATA_SECTION( ACS_Idle,							"tdm_section");
#		pragma DATA_SECTION( ACS_ProbeSingleTalk,				"tdm_section");
#		pragma DATA_SECTION( ACS_ProbeDoubleTalk,				"tdm_section");
#		pragma DATA_SECTION( ACS_WaitingForStableCoefs,			"tdm_section");
#		pragma DATA_SECTION( QS_Idle,							"tdm_section");
#		pragma DATA_SECTION( QS_Immature,						"tdm_section");
#		pragma DATA_SECTION( QS_ImmatureWaiting,				"tdm_section");
#		pragma DATA_SECTION( QS_Mature,							"tdm_section");
#		pragma DATA_SECTION( QS_MatureWaiting,					"tdm_section");
#		pragma DATA_SECTION( adaptorConsts ,					"tdm_section");
#endif/*--- #if defined(__TMS320C55X__) ---*/

/*#define FLMS_BLOCK_LEN  64*/
/*#define FLMS_FFT_LEN      (2*FLMS_BLOCK_LEN)*/
#define Lxx  (FLMS_BLOCK_LEN)
#define Cxx  (FLMS_FFT_LEN)
#define Nxx  ( FLMS_FFT_LEN - FLMS_BLOCK_LEN )  // maximale Koeffizientenlaenge // 256 - 128 = 128

#define ShiftW  15
#define SkaleW  (1L << (ShiftW-1))
#define W0 		0 // Acoustic coupling ???
#ifndef NULL
#	define NULL (void *)0
#endif

#if SEARCH_CMD_NULL_POINTER
	short lastQualityID;
#endif

enum
{
	ACS_WAITINGFORFIRSTADAPTATION,
	ACS_WAITING_FOR_STABLE_COEFS,
	ACS_PROBE_SINGLETALK,
	ACS_PROBE_DOUBLETALK,
	ACS_IDLE
};


enum
{
	BEV_STABLECOEFS,
	BEV_ABOVEBOUNDARY,
	BEV_SWITCHTOCLOSERBOUNDARY,
	BEV_BELOWBOUNDARY
};


enum
{
	PWS_WAITINGFORANALYSABLE,
	PWS_EXCLUDECONSTSIGNAL,
	PWS_LO,
	PWS_HI
};


enum
{
	QUALITYSTATE_IDLE,
	QUALITYSTATE_IMMATURE,
	QUALITYSTATE_IMMATUREWAITING,
	QUALITYSTATE_MATURE,
	QUALITYSTATE_MATUREWAITING
};


enum
{
	QEV_noEvent,
	QEV_WaitingForFirstAdaptation,
	QEV_WaitingForStableCoefs,
	QEV_Mature,
	QEV_TxLow,
	QEV_TxHi,
	QEV_Entering_ProbeSingleTalk,
	QEV_Entering_ProbeDoubleTalk,
	QEV_Entering_Idle
};



static void 					BD_Init( 					Boundary * p, short shift, Boundary *	closer, Boundary *	wider );
static void 					BD_Reset( 					Boundary * p );
static void 					BDS_Init( 					Boundaries * b );
static void 					BDS_SwitchToCloserBoundary( Boundaries * b );
static void 					BDS_SwitchToWiderBoundary( 	Boundaries * b );
static const Event * 			BDS_WaitingForStableCoefs(	Boundaries * b,	tReal2 a0, tReal2 a1 );
static const Event * 			BDS_Probe( 					Boundaries * b,	tReal2 a0, tReal2 a1 );
static const Event * 			BD_Update( 					Boundary * p, 	tReal2 a0, tReal2 a1 );

static short					Return_False_Power( 	const StateVars_Power * s );
static short					Return_True_Power( 		const StateVars_Power * s );
static short					Return_False_AC( 		StateVars_AutoCorr * s );
static short					Return_True_AC( 		StateVars_AutoCorr * s );

static short					TxS_WaitingForAnalysable__Exit(				Adaptor * a );
static const	TxPowerState *	TxS_WaitingForAnalysable__AcceptPowers(		SIG_AcceptPowers );
static short					TxS_ExcludeConstSignal__Entry(				Adaptor * a );
static short					TxS_ExcludeConstSignal__Exit(				Adaptor * a );
static const 	TxPowerState *	TxS_ExcludeConstSignal__AcceptPowers( 		SIG_AcceptPowers );
static short					TxS_Hi__Entry(								Adaptor * a );
static short					TxS_Lo__Entry(								Adaptor * a );
static short					TxS_Hi__Exit(								Adaptor * a );
static const 	TxPowerState *	TxS_Hi__AcceptPowers(						SIG_AcceptPowers );
static const 	TxPowerState *	TxS_Lo__AcceptPowers(	 					SIG_AcceptPowers );

static void 					ACS_WaitingForFirstAdaptation__Entry( 			SIG_Entry );
static const ACState * 			ACS_WaitingForFirstAdaptation__EventHandler( 	Adaptor * a );


static void 					ACS_WaitingForStableCoefs__Entry( 			SIG_Entry );
static void 					ACS_WaitingForStableCoefs__Exit( 			StateVars_AutoCorr * s );
static void  					ACS_WaitingForStableCoefs__Autocorr( 		StateVars_AutoCorr * s, const COMPLEX *W, short log2Len );
const ACState * 				ACS_WaitingForStableCoefs__EventHandler( 	Adaptor * a );

static const ACState * 			ACS_ProbeSingleTalk__EventHandler(		 			Adaptor * a );
static void 					ACS_ProbeSingleTalk__Entry( 							SIG_Entry );
static void 					ACS_ProbeDoubleTalk__Entry( 							SIG_Entry );
static const ACState * 			ACS_ProbeDoubleTalk__EventHandler( 				Adaptor * a );
static void 					ACS_ProbeSingleDoubleTalk__Autocorr(				StateVars_AutoCorr * s, const COMPLEX *W, short log2Len );
static const ACState * 			ACS_Idle__EventHandler( 					Adaptor * a );
static void 					ACS_Idle__Entry( 							SIG_Entry );


static const QualityState * QS_Idle__EventHandler( 				SIG_QualityEvHandler );
static const Command * 		QS_Idle__GetCmd( 					StateVars_Quality * q );

static void					QS_Immature__Entry( 				StateVars_Quality * q );
static void					QS_Immature__Exit( 					StateVars_Quality * q );
static void					QS_Immature__Update( 				SIG_QualityUpdate );
static const Command * 		QS_Immature__GetCmd( 				StateVars_Quality * q );
static const QualityState * QS_Immature__EventHandler( 			SIG_QualityEvHandler );

static void					QS_ImmatureWaiting__Entry( 			StateVars_Quality * q );
static void					QS_ImmatureWaiting__Exit( 			StateVars_Quality * q );
static void					QS_ImmatureWaiting__Update( 		SIG_QualityUpdate );
static const Command * 		QS_ImmatureWaiting__GetCmd( 		StateVars_Quality * q );
static const QualityState * QS_ImmatureWaiting__EventHandler( 	SIG_QualityEvHandler );

static void					QS_Mature__Entry( 					StateVars_Quality * q );
static void					QS_Mature__Update( 					SIG_QualityUpdate );
static const Command * 		QS_Mature__GetCmd( 					StateVars_Quality * q );
static const QualityState * QS_Mature__EventHandler( 			SIG_QualityEvHandler );

static void					QS_MatureWaiting__Entry( 			StateVars_Quality * q );
static void					QS_MatureWaiting__Update( 			SIG_QualityUpdate );
static const Command * 		QS_MatureWaiting__GetCmd( 			StateVars_Quality * q );
static const QualityState * QS_MatureWaiting__EventHandler( 	SIG_QualityEvHandler );






static int 	BQuality_Ext_greater_Act( 			const Powers * pw, const Powers * pwAct	 );


#if COMPILE_PLAYGROUND
	static void Playground_01( void );
	static void Playground_02( void );
	static void Playground_03( void );
	static void Playground_04( void );
	static void Playground_05( void );
	static void Playground_06( void );
	static void Playground_07( void );
	static void Playground_08( void );
#endif //COMPILE_PLAYGROUND



const AdaptorConstants adaptorConsts =
{
	//	TxS_WaitingForAnalysable
#if QUICK_WAIT_FOR_ANALYSABLE
	10,		// short	nWaitingForAnalysable;
#else
	20,		// short	nWaitingForAnalysable;
#endif

	// TxS_ExcludeConstSignal
	2,		// short 	shiftTxAvg;
	2,		// short 	shiftRxAvg;
	10,		// short	nConstantTxPeriod;
	4,		// short	txPowerRangeShift;
	1,		// short	shiftComparison

	// TxS_DTCountDown
	10,		// short	nDTCountdownLength;

	// AdSM_BTxPowerHi
	//(80L*80L)*FLMS_BLOCK_LEN	// tReal2 txPowerThresh	// orig
	//(40L*40L)*FLMS_BLOCK_LEN	// tReal2 txPowerThresh	// orig
	//(20L*20L)*FLMS_BLOCK_LEN	// tReal2 txPowerThresh	// orig
	//(10L*10L)*FLMS_BLOCK_LEN	// tReal2 txPowerThresh	// orig
#if TWIDDLE_TXTHRESH
	(10L*10L)*FLMS_BLOCK_LEN,	// tReal2 txPowerThresh	// orig
#else
	(1L*1L)*FLMS_BLOCK_LEN,	// tReal2 txPowerThresh	// orig
#endif
	10,						// log2TxPowerRange
	20,						// nMinGoodCoefSets;
	2,						// 		dMaxAvgShift
	1,						// shiftdMaxHiLo
	3,						// maxAllowedRatio_dMax_dMin
	20,						// nRequiredndMaxLowEnough
	20,						// nRequiredndMaxStableEnough
	{ 0, 1, 2, 3, 4, 5 },	// autocorrShifts
	8,						// nCallsBeforeSecurityReset
	8,						// nBoundary_ConseqMax
	16,						// nQuality_ConseqMax
	10000,					// maxDoubleTalkTime_ms;
	8,						// max_nConseqBad_Act
	16,						// nPeriod_TillDecay_pwBest
	4,						// qualityDecayShift
#if TWIDDLE_PARTIAL_UPDATE_SHIFT	
	1						// partialUpdateShift
#else
	3						// partialUpdateShift
#endif
};


// MK_Declarations



static const TxPowerState * 	AdSM_TxPowerTransition(				Adaptor * a, const TxPowerState * sOld, const TxPowerState * sNew );
static short 					AdSM_EnterTxPowerState( 			Adaptor * a, const TxPowerState * st );
static short 					AdSM_ExitTxPowerState( 				const TxPowerState * st, Adaptor * a );

static const ACState * 			AdSM_AutocorrTransition( 			SIG_Entry, const ACState * sOld, const ACState * sNew );
static void 					AdSM_EnterAutocorrState( 			const ACState * st,		SIG_Entry );
static void 					AdSM_ExitAutocorrState( 			const ACState * st, 	StateVars_AutoCorr * s );

static const QualityState *		AdSM_EnterQualityState( 			const QualityState * st, SIG_Entry );
static void 					AdSM_ExitQualityState( 				const QualityState * st, SIG_Entry );

static void						AdSM_EventHandler(					Adaptor * a );
static void 					AdSM_PublishEvent_Power( 			StateVars_Power * s, const Event * ev, const char * publisher );
static void 					AdSM_PublishEvent_Quality( 			Adaptor * a, const Event * ev, const char * publisher );
static int 						AdSM_NLPCheck( 						tReal2 txPw, unsigned short bUseG711Quant );
static void 					AdSM_Update_txPwAvg( 				StateVars_Power * s, tReal2 txPw );
static void 					AdSM_Update_rxPwAvg( 				StateVars_Power * s, tReal2 rxPw );
static void 					Init_tReal2S( 						tReal2S * a );
static short 					AdSM_BInTxPowerRange( 				StateVars_Power * s, tReal2 txPw );
static void 					AdSM_AutoCorr( 						StateVars_AutoCorr * s, const COMPLEX *W, short log2Len );
static void 					AdjustShiftsInAcorrs( 				StateVars_AutoCorr * s );
static void 					AdSM_AssessFilterCoefficientsSet( 	StateVars_AutoCorr * s );
static void 					AdSM_EmptyEventQueue( 				StateVars_AutoCorr * a );
static void 					AdSM_ResetTxPowerState( 			Adaptor * a );
static void 					AdSM_ResetAutoCorrState( 			Adaptor * a );
static StateVars_Power *		GetStateVarsPower(					Adaptor * a );

static tReal2 					MaxOf3Abs( 							tReal2 d0, tReal2 d1, tReal2 d2 );
static tReal2 					MinOf3Abs( 							tReal2 d0, tReal2 d1, tReal2 d2 );
static tReal2 					AbsVal( 							tReal2 d );
static void						UpdateAvg(							tReal2S * avg, tReal2S * b, short shift );
static void 					Adjust_tReal2S( 					tReal2S * a, tReal2S * b );
static void 					Adjust_5_tReal2S( 					tReal2S * x0, tReal2S * x1, tReal2S * x2, tReal2S * x3, tReal2S * x4 );
static void						RightShift_tReal2S( 				tReal2S * a, int s );




#if OUTPUT_AWK_LINE
	static tReal2 	ShiftRightBySigned( tReal2 x, int s );
#endif



static const Event	Ev_noEvent	= {
						CDS( "no Event", "nEv" ),
						ADSM_NO_EVENT };


static const Event	Ev_TxPower_Hi	= {
						CDS( "Tx power high", "txPh" ),
						ADSM_TX_POWER_HI };

static const Event	Ev_TxPowerLo	= {
						CDS( "tx power low", "txPl" ),
						ADSM_TX_POWER_LO };

static const Event	Ev_StartOfNewCall	= {
						CDS( "start of new call", "newC" ),
						ADSM_START_OF_NEW_CALL };


const Event	Ev_SecurityReset	= {
						CDS( "security reset", "sRst" ),
						WATCHDOG_SECURITY_RESET };


const Event	Ev_DoubleTalk_Timeout	= {
						CDS( "doubletalk timeout", "dtTo" ),
						WATCHDOG_DOUBLETALK_TIMEOUT };


const Event	Ev_Bad_Adaptation_Adaptor	= {
						CDS( "bad adaptation (adaptor)", "bAAd" ),
						ADSM_BAD_ADAPTATION};

const Event	Ev_Bad_Adaptation_Watchdog	= {
						CDS( "bad adaptation (watchdog)", "bAWd" ),
						WATCHDOG_BAD_ADAPTATION};


static const Event	Ev_StableCoefs	= {
						CDS( "stable coefs", "sCoe" ),
						ADSM_STABLE_COEFS };

static const Event	Ev_DoubleTalk	= {
						CDS( "double talk", "dt" ),
						ADSM_DOUBLETALK };

static const Event	Bev_StableCoefs	= {
						CDS( "stable coefs (boundary)", "scBn" ),
						BEV_STABLECOEFS };

static const Event	Bev_AboveBoundary	= {
						CDS( "above boundary", "abBd" ),
						BEV_ABOVEBOUNDARY };

static const Event	Bev_SwitchToCloserBoundary	= {
						CDS( "switch to closer boundary", "sTCB" ),
						BEV_SWITCHTOCLOSERBOUNDARY };

static const Event	Bev_BelowBoundary	= {
						CDS( "below boundary", "beBo" ),
						BEV_BELOWBOUNDARY };



static const Event	Qev_no_Event	= {
						CDS( "no event", "noEv" ),
						QEV_noEvent };

static const Event	Qev_WaitingForFirstAdaptation	= {
						CDS( "waiting for first adaptation", "wFFA" ),
						QEV_WaitingForFirstAdaptation };

static const Event	Qev_WaitingForStableCoefs	= {
						CDS( "waiting for stable coefs", "wFSC" ),
						QEV_WaitingForStableCoefs };

static const Event	Qev_Mature	= {
						CDS( "mature", "mat" ),
						QEV_Mature };

static const Event	Qev_TxLo	= {
						CDS( "Tx low", "txLo" ),
						QEV_TxLow };

static const Event	Qev_TxHi	= {
						CDS( "Tx high", "txHi" ),
						QEV_TxHi };

static const Event	Qev_Entering_ProbeSingleTalk	= {
						CDS( "entering Autocorr state ProbeSingleTalk", "eAST" ),
						 QEV_Entering_ProbeSingleTalk };

static const Event	Qev_Entering_ProbeDoubleTalk	= {
						CDS( "entering Autocorr state ProbeDoubleTalk", "eSDT" ),
						QEV_Entering_ProbeDoubleTalk };

static const Event	Qev_Entering_Idle	= {
						CDS( "entering Autocorr state Idle", "eASI" ),
						QEV_Entering_Idle };


static const Command	Cmd_doNothing	= {
						CDS( "do nothing", "doNo" ),
						CMD_DO_NOTHING };

static const Command	Cmd_copyCoefsExpToAct_immature	= {
						CDS( "replace active filter by experimental filter (immature)", "rFEI" ),
						CMD_COPYCOEFS_EXP_TO_ACT_IMMATURE };

static const Command	Cmd_copyCoefsExpToAct_mature	= {
						CDS( "replace active filter by experimental filter (mature)", "rFEM" ),
						CMD_COPYCOEFS_EXP_TO_ACT_MATURE };

static const Command	Cmd_copyCoefsActToExp	= {
						CDS( "replace  experimental filter by activefilter", "rFA" ),
						CMD_COPYCOEFS_ACT_TO_EXP };

static const Command	Cmd_reset	= {
						CDS( "quality check reset", "aCRs" ),
						CMD_RESET };



static const TxPowerState TxS_WaitingForAnalysable	=
{
	CDS( "TxS_WaitingForAnalysable", "TSFA" ),
	PWS_WAITINGFORANALYSABLE,
	NULL,
	TxS_WaitingForAnalysable__Exit,
	TxS_WaitingForAnalysable__AcceptPowers,
	Return_False_Power
};


static const TxPowerState TxS_ExcludeConstSignal	=
{
	CDS( "ExcludeConstSignal", "TACS" ),
	PWS_EXCLUDECONSTSIGNAL,
	TxS_ExcludeConstSignal__Entry,
	TxS_ExcludeConstSignal__Exit,
	TxS_ExcludeConstSignal__AcceptPowers,
	Return_False_Power
};


static const TxPowerState TxS_Hi	=
{
	CDS( "TxPowerHi", "TTHi" ),
	PWS_HI,
	TxS_Hi__Entry,
	TxS_Hi__Exit,
	TxS_Hi__AcceptPowers,
	Return_True_Power
};


static const TxPowerState TxS_Lo=
{
	CDS( "TxPowerLo", "TTLo" ),
	PWS_LO,
	TxS_Lo__Entry,
	NULL,
	TxS_Lo__AcceptPowers,
	Return_False_Power
};


static const ACState ACS_WaitingForFirstAdaptation	=
{
	CDS( "WaitingForFirstAdaptation", "wFFA" ),
	ACS_WAITINGFORFIRSTADAPTATION,
	ACS_WaitingForFirstAdaptation__Entry,
	NULL,
	NULL,
	Return_False_AC,
	ACS_WaitingForFirstAdaptation__EventHandler
};




static const ACState ACS_WaitingForStableCoefs	=
{
	CDS( "WaitingForStableCoefs", "wFSC" ),
	ACS_WAITING_FOR_STABLE_COEFS,
	ACS_WaitingForStableCoefs__Entry,
	ACS_WaitingForStableCoefs__Exit,
	ACS_WaitingForStableCoefs__Autocorr,
	Return_True_AC,
	ACS_WaitingForStableCoefs__EventHandler
};

static const ACState ACS_ProbeSingleTalk	=
{
	CDS( "Probe_SingleTalk", "prST" ),
	ACS_PROBE_SINGLETALK,
	ACS_ProbeSingleTalk__Entry,
	NULL,
	ACS_ProbeSingleDoubleTalk__Autocorr,
	Return_True_AC,
	ACS_ProbeSingleTalk__EventHandler
};


static const ACState ACS_ProbeDoubleTalk	=
{
	CDS( "Probe_DoubleTalk", "prDT" ),
	ACS_PROBE_DOUBLETALK,
	ACS_ProbeDoubleTalk__Entry,
	NULL,
	ACS_ProbeSingleDoubleTalk__Autocorr,
	Return_False_AC,
	ACS_ProbeDoubleTalk__EventHandler
};



static const ACState ACS_Idle	=
{
	CDS( "ACS_Idle	", "AIdl" ),
	ACS_IDLE,
	ACS_Idle__Entry,
	NULL,
	NULL,
	Return_False_AC,
	ACS_Idle__EventHandler
};


static const QualityState QS_Idle =
{
	CDS( "QS_Idle ", "QIdl" ),
	QUALITYSTATE_IDLE,
	NULL,
	NULL,
	NULL,
	QS_Idle__EventHandler,
	QS_Idle__GetCmd
};

static const QualityState QS_Immature =
{
	CDS( "QS_Immature ", "QIm" ),
	QUALITYSTATE_IMMATURE,
	QS_Immature__Entry,
	QS_Immature__Exit,
	QS_Immature__Update,
	QS_Immature__EventHandler,
	QS_Immature__GetCmd
};

static const QualityState QS_ImmatureWaiting =
{
	CDS( "QS_ImmatureWaiting ", "QImWt" ),
	QUALITYSTATE_IMMATUREWAITING,
	QS_ImmatureWaiting__Entry,
	QS_ImmatureWaiting__Exit,
	QS_ImmatureWaiting__Update,
	QS_ImmatureWaiting__EventHandler,
	QS_ImmatureWaiting__GetCmd
};

static const QualityState QS_Mature =
{
	CDS( "QS_Mature ", "QMat" ),
	QUALITYSTATE_MATURE,
	QS_Mature__Entry,
	NULL,
	QS_Mature__Update,
	QS_Mature__EventHandler,
	QS_Mature__GetCmd
};

static const QualityState QS_MatureWaiting =
{
	CDS( "QS_MatureWaiting ", "QMWa" ),
	QUALITYSTATE_MATUREWAITING,
	QS_MatureWaiting__Entry,
	NULL,
	QS_MatureWaiting__Update,
	QS_MatureWaiting__EventHandler,
	QS_MatureWaiting__GetCmd
};



static short Return_False_Power( const StateVars_Power * s  )
{
	UNUSED_VAR( s );
	return 0;
}


static short Return_True_Power( const StateVars_Power * s 	)
{
	UNUSED_VAR( s );
	return 1;
}



static short Return_False_AC( StateVars_AutoCorr * s )
{
	UNUSED_VAR( s );
	return 0;
}


static short Return_True_AC( StateVars_AutoCorr * s )
{
	UNUSED_VAR( s );
	return 1;
}

static short	TxS_WaitingForAnalysable__Exit( Adaptor * a )
{
	SM_DBG( "tWEx", "TxS_WaitingForAnalysable__Exit", NULL );

	//PRINT_SM_MARKER;
	//EC_DBG_SME(("TxS_WaitingForAnalysable__Exit\n"));
	a->stateVarsPower.nTxPwHi =	0;
	return 1;
}

static const TxPowerState *	TxS_WaitingForAnalysable__AcceptPowers( SIG_AcceptPowers )
{
	const 		TxPowerState *	curState	= &TxS_WaitingForAnalysable;

#	if AVG_WHEN_DETECTING_ANALYSABLE
		if( AdSM_BTxPowerHi( s->txPwAvg, pw->rx ) )
#	else
//hier
		const short bHi	= AdSM_BTxPowerHi( pw->tx, 	pw->rx );

		if( bHi )
#	endif
	{
		s->nTxPwHi++;
		if( s->nTxPwHi == adaptorConsts.nWaitingForAnalysable )
		{
#			if NO_EXLUSION_OF_CONST_SIGNALS
//hier

				return &TxS_Hi;
#			else
				return &TxS_ExcludeConstSignal;
#			endif
		}
		else
		{
			return curState;
		}
	}
	else
	{
		s->nTxPwHi =	0;
		return curState;
	}
}

static short TxS_ExcludeConstSignal__Entry( Adaptor * a )
{
	StateVars_Power * s	= &a->stateVarsPower;

	SME_DBG( "tExEn", (const char *)"TxS_ExcludeConstSignal__Entry" );
	//PRINT_SM_MARKER;
	//EC_DBG_SME(("TxS_ExcludeConstSignal__Entry\n"));

	s->txPwAvgAtStartOfPeriod	= s->txPwAvg;
	return 1;
}

static short TxS_ExcludeConstSignal__Exit( Adaptor * a )
{
	StateVars_Power * s	= &a->stateVarsPower;

	SME_DBG( "tExEx", (const char *)"TxS_ExcludeConstSignal__Exit" );
	//PRINT_SM_MARKER;
	//EC_DBG_SME(("TxS_ExcludeConstSignal__Exit\n"));
	s->nAvgNear					= 0;
	s->nAvgDistant				= 0;
	s->txPwAvgAtStartOfPeriod	= 0;

	CND_AWK_LINE( s->pAwkLine->nAvgNear		= s->nAvgNear; )
	CND_AWK_LINE( s->pAwkLine->nAvgDistant	= s->nAvgDistant; )

	return 1;
}

static const TxPowerState *	TxS_ExcludeConstSignal__AcceptPowers( SIG_AcceptPowers )
{
	const short				shift		= adaptorConsts.txPowerRangeShift;
	const tReal2			avg			= s->txPwAvgAtStartOfPeriod;
	const tReal2			hi			= avg + ( avg >> shift );
	const tReal2			lo			= avg - ( avg >> shift );
	const TxPowerState *	curState	= &TxS_ExcludeConstSignal;

#	if AVG_WHEN_DETECTING_ANALYSABLE
		const short bAvgHi	= AdSM_BTxPowerHi( s->txPwAvg, 	pw->rx );
#	else
		const short bAvgHi	= AdSM_BTxPowerHi( pw->tx, pw->rx );
#	endif

	if( !bAvgHi )
	{
		CND_AWK_LINE( s->pAwkLine->nAvgNear		= 0; )
		CND_AWK_LINE( s->pAwkLine->nAvgDistant	= 0; )
		return &TxS_WaitingForAnalysable;
	}

	if( ( pw->tx > hi ) || ( pw->tx < lo ) )
	{
		s->nAvgDistant++;
	}
	else
	{
		s->nAvgNear++;
	}

	CND_AWK_LINE( s->pAwkLine->nAvgNear		= s->nAvgNear; )
	CND_AWK_LINE( s->pAwkLine->nAvgDistant	= s->nAvgDistant; )

	//EC_DBG(("nAvgDistant %d nAvgNear %d sum %d s->nAvgDistant >> 2 %d\n", s->nAvgDistant, s->nAvgNear, s->nAvgDistant + s->nAvgNear, s->nAvgDistant >> 2));

	if( s->nAvgDistant + s->nAvgNear > adaptorConsts.nConstantTxPeriod )
	{
		// we have stayed in this state at least nConstantTxPeriod times
		if( s->nAvgNear < ( s->nAvgDistant >> adaptorConsts.shiftComparison ) )
		{
			// there are many more distant tx power values than near ones
			// the signal has been unstable
			return &TxS_Hi;
		}
		else
		{
			// there are not many more distant tx power values than near ones
			// the signal is stable still after nConstantTxPeriod values

			s->nAvgNear		= 0;
			s->nAvgDistant	= 0;
			return curState;
		}
	}
	else
	{
		// we have not stayed long enough in this state to say that the signal is reals unstable
		// over a long period
		return curState;
	}
}



static short TxS_Hi__Entry( Adaptor * a )
{
	StateVars_Power * s	= &a->stateVarsPower;

	CND_SM( const char * fn = "tHiEn" );

	SME_DBG( fn, (const char *)"TxS_Hi__Entry" );
	//PRINT_SM_MARKER;
	//EC_DBG_SME(("TxS_Hi__Entry\n"));
	ADSM_PUBLISH_EVENT_POWER( s, &Ev_TxPower_Hi, fn );
	ADSM_PUBLISH_EVENT_QUALITY( a, &Qev_TxHi, fn  );
	return 1;
}


static short TxS_Hi__Exit( Adaptor * a )
{
	StateVars_Power * s		= &a->stateVarsPower;

	CND_SM( const char * fn = "tHiEx" );
	SME_DBG( fn, (const char *)"TxS_Hi__Exit" );
	//PRINT_SM_MARKER;
	//EC_DBG_SME(("TxS_Hi__Exit\n"));
	//AdSM_PublishEvent_Quality( a, &Qev_TxHi );

	ADSM_PUBLISH_EVENT_POWER( s, &Ev_TxPowerLo, fn );
	ADSM_PUBLISH_EVENT_QUALITY( a, &Qev_TxLo, fn  );
	return 1;
}


static const TxPowerState *	TxS_Hi__AcceptPowers( SIG_AcceptPowers )
{
	const TxPowerState *	curState	= &TxS_Hi;

	const short bInRange		= AdSM_BInTxPowerRange( s, pw->tx );
#	if EVAL_CURRENT_POWERS__NO_AVG
		const short bHi		= AdSM_BTxPowerHi( pw->tx, 	pw->rx );
		const short bAvgHi	= AdSM_BTxPowerHi( s->txPwAvg, 	pw->rx );

		if( bHi && bAvgHi && bInRange )
#	else
		const short bAvgHi_rxAvg	= AdSM_BTxPowerHi( s->txPwAvg, 	s->rxPwAvg );
		if( bAvgHi_rxAvg && bInRange )

#	endif
		{
			return curState;
		}
		else
		{
			return &TxS_Lo;
		}
}

static short TxS_Lo__Entry( Adaptor * a )
{
	CND_SM( const char * fn = "tLoEn" );

	SME_DBG( fn, (const char *)"TxS_Lo__Entry" );


	//PRINT_SM_MARKER;
	//EC_DBG_SME(("TxS_Lo__Entry\n"));
	ADSM_PUBLISH_EVENT_QUALITY( a, &Qev_TxLo, fn );
	return 1;
}


static const TxPowerState *	TxS_Lo__AcceptPowers( SIG_AcceptPowers )
{
	const TxPowerState *	curState	= &TxS_Lo;

	const short bHi			= AdSM_BTxPowerHi( pw->tx, 		pw->rx );
	const short bAvgHi		= AdSM_BTxPowerHi( s->txPwAvg, 	pw->rx );
	const short bInRange	= AdSM_BInTxPowerRange( s, pw->tx );

	if( bAvgHi )
	{
		if( bHi && bInRange )
		{
			return &TxS_Hi;
		}
		else
		{
			return curState;
		}
	}
	else
	{
#if WAIT_FOR_ANALYSABLE_NEW_CALL
		return curState;
#else
		return &TxS_WaitingForAnalysable;
#endif
	}
}




static void ACS_WaitingForStableCoefs__Entry( SIG_Entry )
{
	CND_SM( const char * fn = "wFSC" );

	SME_DBG( fn, (const char *)"ACS_WaitingForStableCoefs__Entry" );

	BDS_Init( &ad->stateVarsAutoCorr.boundaries );

	ADSM_PUBLISH_EVENT_QUALITY( ad, &Qev_WaitingForStableCoefs, fn );

	return;
}


static void ACS_WaitingForStableCoefs__Exit( StateVars_AutoCorr * s )
{
	BDS_Init( &s->boundaries );
	return;
}


static void  ACS_WaitingForStableCoefs__Autocorr( StateVars_AutoCorr * s, const COMPLEX *W, short log2Len )
{
	const Event *				ev	= NULL;
	CND_SM( const char * fn = "sSCAc" );

	AdSM_AutoCorr( s, W, log2Len );

	ev	= BDS_WaitingForStableCoefs( &s->boundaries, s->a0, s->a1 );

	if( ev )
	{
		EC_ASSERT( ev == &Ev_StableCoefs );
		ADSM_PUBLISH_EVENT( s, ev, fn );
	}

#if OUTPUT_AWK_LINE
	{
		AwkLine * al	= s->pAwkLine;
		al->nConseq		= s->boundaries.curr->nConseq;
	}
#endif
}


const ACState * ACS_WaitingForStableCoefs__EventHandler( Adaptor * a )
{
	const ACState *			sOld	= a->autocorrState;
	const ACState *			sNew	= sOld;
	StateVars_AutoCorr *	ac		= GetStateVars_AC( a );
	const Event *			ev		= ac->event;

	AdSM_EmptyEventQueue( ac );

	switch( ev->id )
	{
	case ADSM_NO_EVENT:
	case ADSM_DOUBLETALK:
		break;

	case ADSM_TX_POWER_LO:
	case ADSM_START_OF_NEW_CALL:
		sNew	= &ACS_WaitingForFirstAdaptation;		// start first adaption from the beginning after waiting
		break;

	case ADSM_BAD_ADAPTATION:
		{
			const CallBack * cb	= a->stateVarsAutoCorr.callBack;
			cb->PublishToWatchdog( cb->watchDog, &Ev_Bad_Adaptation_Watchdog );
		}

		break;

	case ADSM_STABLE_COEFS:
		sNew	= &ACS_ProbeSingleTalk;
		break;

	case ADSM_TX_POWER_HI:
	default:
			UNEXPECTED_EVENT( "wSCf", ev->name );
	}

	return sNew;
}





static void ACS_ProbeSingleTalk__Entry( SIG_Entry )
{
	CND_SM( const char * fn = "pSiEn" );

	BD_Reset( ad->stateVarsAutoCorr.boundaries.curr );

	ADSM_PUBLISH_EVENT_QUALITY( ad, &Qev_Entering_ProbeSingleTalk, fn );

#if RESET_DURING_CALL
	s->singleTalkTime_ms	= 0;
#endif
	return;
}



static void  ACS_ProbeSingleDoubleTalk__Autocorr( StateVars_AutoCorr * s, const COMPLEX *W, short log2Len )
{
	const Event *				ev	= NULL;
	CND_SM( const char * fn = "pSDc" );

	AdSM_AutoCorr( s, W, log2Len ) ;

	ev	= BDS_Probe( &s->boundaries, s->a0, s->a1 );

	if( ev )
	{
		ADSM_PUBLISH_EVENT( s, ev, fn );
	}

#if OUTPUT_AWK_LINE
	{
		AwkLine * al	= s->pAwkLine;
		al->nConseq		= s->boundaries.curr->nConseq;
	}
#endif
}


static const ACState * ACS_ProbeSingleTalk__EventHandler( Adaptor * a )
{
	const ACState *			sOld	= a->autocorrState;
	const ACState *			sNew	= sOld;
	StateVars_AutoCorr *	ac		= GetStateVars_AC( a );
	const Event *			ev		= ac->event;

#if RESET_DURING_CALL
	{
		StateVars_AutoCorr *	ac				= GetStateVars_AC( a );
		const short 			timePerStep_ms	= 8;

		EC_DBG(("ac->singleTalkTime_ms %d\n", ac->singleTalkTime_ms ));
		if( !ac )
		{
			EC_DBG(("error null pointer ac\n"));
			return sNew;
		}
		ac->singleTalkTime_ms += timePerStep_ms;
		if( ac->singleTalkTime_ms > 1000 )
		{
			const CallBack * cb	= a->stateVarsAutoCorr.callBack;

			ac->singleTalkTime_ms	= 0;

			if( !cb )
			{
				EC_DBG(("error null pointer cb\n"));
				return sNew;
			}

			cb->PublishToWatchdog( cb->watchDog, &Ev_Bad_Adaptation_Watchdog );
		}
	}
#endif

	AdSM_EmptyEventQueue( ac );
	switch( ev->id )
	{
		case ADSM_NO_EVENT:
		case ADSM_STABLE_COEFS:
			break;
		case ADSM_DOUBLETALK:
			sNew	= &ACS_ProbeDoubleTalk;
			break;
		case ADSM_TX_POWER_LO:
		case ADSM_START_OF_NEW_CALL:
			sNew	= &ACS_Idle;
			break;
		case ADSM_TX_POWER_HI:
		default:
			UNEXPECTED_EVENT( "pbST", ev->name );
	}

	return sNew;
}

static void ACS_ProbeDoubleTalk__Entry( SIG_Entry )
{
	StateVars_AutoCorr * s	= &ad->stateVarsAutoCorr;
	Boundaries * b	= &s->boundaries;
	CND_SM( const char * fn = "prDT" );


	BDS_SwitchToWiderBoundary( b );

	s->doubleTalkTime_ms = 0;

	ADSM_PUBLISH_EVENT_QUALITY( ad, &Qev_Entering_ProbeDoubleTalk, fn );

	return;
}

static const ACState * ACS_ProbeDoubleTalk__EventHandler( Adaptor * a )
{
	const ACState *				sOld			= a->autocorrState;
	const ACState *				sNew			= sOld;
	StateVars_AutoCorr *		ac				= GetStateVars_AC( a );
	const Event *				ev				= ac->event;
	const short 				timePerStep_ms	= 8;
	const AdaptorConstants * 	adc				= &adaptorConsts;

	ac->doubleTalkTime_ms += timePerStep_ms;
	if( ac->doubleTalkTime_ms > adc->maxDoubleTalkTime_ms )
	{
		const CallBack * cb	= a->stateVarsAutoCorr.callBack;

		cb->PublishToWatchdog( cb->watchDog, &Ev_DoubleTalk_Timeout );
	}

	AdSM_EmptyEventQueue( ac );

	switch( ev->id )
	{
		case ADSM_NO_EVENT:
			break;
		case ADSM_DOUBLETALK:
			break;
		case ADSM_TX_POWER_LO:
		case ADSM_START_OF_NEW_CALL:
			sNew	= &ACS_Idle;
			break;
		case ADSM_STABLE_COEFS:
			sNew	= &ACS_ProbeSingleTalk;
			break;
		case ADSM_TX_POWER_HI:
		default:
			UNEXPECTED_EVENT( "prDT", ev->name );
	}

	return sNew;
}







static void ACS_WaitingForFirstAdaptation__Entry( SIG_Entry )
{
	CND_SM( const char * fn = "sFAEn" );

	SME_DBG( fn, (const char *)"ACS_WaitingForFirstAdaptation__Entry" );
	//PRINT_SM_MARKER;
	//EC_DBG_SME(("ACS_WaitingForFirstAdaptation__Entry()\n" ));

	//ad->qState	= AdSM_EnterQualityState( &QS_Idle, ad );
	// ABCD_Publish( QEV_WaitingForFirstAdaptation
	ADSM_PUBLISH_EVENT_QUALITY( ad, &Qev_WaitingForFirstAdaptation, fn );
	//AdSM_QualityEventHandler( ad );
}



static const ACState * ACS_WaitingForFirstAdaptation__EventHandler( Adaptor * a )
{
	const ACState *			sOld	= a->autocorrState;
	const ACState *			sNew	= sOld;
	StateVars_AutoCorr *	ac		= GetStateVars_AC( a );
	const Event *			ev		= ac->event;

	SM_DBG( "wFAd", ev->name, ev );

	AdSM_EmptyEventQueue( ac );

	switch( ev->id )
	{
	case ADSM_NO_EVENT:
	case ADSM_START_OF_NEW_CALL:
 		break;

	case ADSM_TX_POWER_HI:
		sNew	= &ACS_WaitingForStableCoefs;
		break;

	case ADSM_TX_POWER_LO:
	default:
		UNEXPECTED_EVENT( "wFAd", ev->name );
	}

	return sNew;
}





static void ACS_Idle__Entry( SIG_Entry )
{
	CND_SM( const char * fn = "idEn" );

	ADSM_PUBLISH_EVENT_QUALITY( ad, &Qev_Entering_Idle, fn );

	return;
}

static const ACState * ACS_Idle__EventHandler( Adaptor * a )
{
	const ACState *			sOld	= a->autocorrState;
	const ACState *			sNew	= sOld;
	StateVars_AutoCorr *	ac		= GetStateVars_AC( a );
	const Event *			ev		= ac->event;

	AdSM_EmptyEventQueue( ac );

	switch( ev->id )
	{
		case ADSM_NO_EVENT:
		case ADSM_START_OF_NEW_CALL:
			break;

		case ADSM_TX_POWER_HI:
			//sNew	= &ACS_ProbeSingleTalk;
			sNew	= &ACS_ProbeDoubleTalk;
			break;

		case ADSM_STABLE_COEFS:
		case ADSM_TX_POWER_LO:
		default:
			UNEXPECTED_EVENT( "AIdl", ev->name );
	}


	return sNew;
}




static const Command * 	QS_Idle__GetCmd( StateVars_Quality * q )
{
	UNUSED_VAR( q );
	//CND_SEARCH_CMD_NULL_POINTER( pntf(); )
	CND_SEARCH_CMD_NULL_POINTER( lastQualityID = QUALITYSTATE_IDLE; )
	return &Cmd_doNothing;
}


static void	QS_Immature__Entry( StateVars_Quality * q )
{
	q->nConseqPositiveERL	= 0;
	q->cmd					= &Cmd_copyCoefsExpToAct_immature;
	//CND_SEARCH_CMD_NULL_POINTER( pntf(); )
	//CND_SEARCH_CMD_NULL_POINTER( pntn( q->cmd->id ); )
}

static void	QS_Immature__Exit( StateVars_Quality * q )
{
	q->nConseqPositiveERL	= 0;
	q->cmd					= &Cmd_doNothing;
}



static const QualityState * QS_Idle__EventHandler( SIG_QualityEvHandler )
{
	StateVars_Quality * 	q	= &ad->stateVarsQuality;
	const QualityState *	qs	= ad->qState;

	switch( q->ev->id )
	{
		case QEV_WaitingForStableCoefs:
			qs	= &QS_Immature;
			break;
		case QEV_noEvent:
		case QEV_TxLow:
		case QEV_TxHi:
		case QEV_WaitingForFirstAdaptation:
			break;
		case QEV_Entering_ProbeSingleTalk:
		case QEV_Entering_ProbeDoubleTalk:
		case QEV_Entering_Idle:
		case QEV_Mature:
			UNEXPECTED_EVENT( "qIdl", q->ev->name );
			break;
		default:
			INVALID_EVENT( "qIEH" );
	}
	return qs;
}

static const QualityState * QS_Immature__EventHandler( SIG_QualityEvHandler )
{
	StateVars_Quality * 	q	= &ad->stateVarsQuality;
	const QualityState *	qs	= ad->qState;

	switch( q->ev->id )
	{
		case QEV_Mature:
			qs	= &QS_Mature;
			break;
		case QEV_TxLow:
			qs	= &QS_ImmatureWaiting;
			break;
		case QEV_noEvent:
		case QEV_TxHi:
		case QEV_WaitingForStableCoefs:
		case QEV_WaitingForFirstAdaptation:
		case QEV_Entering_ProbeSingleTalk:
		case QEV_Entering_ProbeDoubleTalk:
		case QEV_Entering_Idle:
			break;
			//EC_DBG(("Error in QS_Immature__EventHandler(): unexpected event %s\n", q->ev->name));
		default:
			INVALID_EVENT( "qImE" );
	}
	return qs;
}


static void	QS_Immature__Update( SIG_QualityUpdate )
{
	int 					bExpGood	= ( pw->ex < pw->rx );
	StateVars_Quality *		q			= &ad->stateVarsQuality;
	const int 				nMax		= adaptorConsts.nQuality_ConseqMax;
	CND_SM( const char * fn = "imUp" );

	EC_ASSERT( q->nConseqPositiveERL < nMax );

	UNUSED_VAR( pwAct );

#if NO_RESET_ON_BAD_ACTIVE_FILTER
	if( 0 )
#else
	if( q->bActBadForTooLong )
#endif
	{
		q->cmd = &Cmd_reset;
	}
	else
	{
		if( bExpGood )
		{
			q->nConseqPositiveERL++;
			if( q->nConseqPositiveERL == nMax )
			{
				ADSM_PUBLISH_EVENT_QUALITY( ad, &Qev_Mature, fn );
			}
		}
		else
		{
			q->nConseqPositiveERL	= 0;
		}
	}
}


static const Command * 	QS_Immature__GetCmd( StateVars_Quality * q )
{
	////CND_SEARCH_CMD_NULL_POINTER( pntf(); )
	//CND_SEARCH_CMD_NULL_POINTER( lastQualityID = QUALITYSTATE_IMMATURE; )

	return q->cmd;
}




static void	QS_ImmatureWaiting__Entry( StateVars_Quality * q )
{
	q->nConseqPositiveERL	= 0;
	q->cmd					= &Cmd_doNothing;
}

static void	QS_ImmatureWaiting__Exit( StateVars_Quality * q )
{
	q->nConseqPositiveERL	= 0;
	q->cmd					= &Cmd_doNothing;
}


static const QualityState * QS_ImmatureWaiting__EventHandler( SIG_QualityEvHandler )
{
	StateVars_Quality * 	q	= &ad->stateVarsQuality;
	const QualityState *	qs	= ad->qState;

	switch( q->ev->id )
	{
		case QEV_TxHi:
			qs	=&QS_Immature;
			break;
		case QEV_WaitingForFirstAdaptation:
		case QEV_TxLow:
		case QEV_noEvent:
		case QEV_Entering_ProbeSingleTalk:
		case QEV_Entering_ProbeDoubleTalk:
		case QEV_Entering_Idle:
			break;
		case QEV_Mature:
		case QEV_WaitingForStableCoefs:
			UNEXPECTED_EVENT( "qIMatWt", q->ev->name );
			break;
		default:
			INVALID_EVENT( "qImE" );
	}
	return qs;
}


static void	QS_ImmatureWaiting__Update( SIG_QualityUpdate )
{
	UNUSED_VAR( ad );
	UNUSED_VAR( pw );
	UNUSED_VAR( pwAct );
}

static const Command * 	QS_ImmatureWaiting__GetCmd( StateVars_Quality * q )
{
	//CND_SEARCH_CMD_NULL_POINTER( pntf(); )
	CND_SEARCH_CMD_NULL_POINTER( lastQualityID = QUALITYSTATE_IMMATUREWAITING; )

	return q->cmd;
}


static void	QS_Mature__Entry( StateVars_Quality * q )
{
	q->cmd	= &Cmd_doNothing;
	//determine ERLbest
}



static void	QS_Mature__Update( SIG_QualityUpdate )
{
	StateVars_Quality *	q	= &ad->stateVarsQuality;

	int bExpGood	= ( pw->ex < pw->rx );

	int	bExpBetter	= BQuality_greater_Best( ad, pw );

	UNUSED_VAR( pwAct );

#if NO_RESET_ON_BAD_ACTIVE_FILTER
	if( 0 )
#else
	if( q->bActBadForTooLong )
#endif
	{
		q->cmd = &Cmd_reset;
	}
	else
	{
		if( bExpGood )
		{
			if( bExpBetter )
			{
				q->cmd = &Cmd_copyCoefsExpToAct_mature;
			}
			else
			{
				q->cmd = &Cmd_doNothing;
			}
		}
		else
		{
			q->cmd	= &Cmd_copyCoefsActToExp;
		}
	}
}


static const Command * 	QS_Mature__GetCmd( StateVars_Quality * q )
{
	//EC_DBG(("QS_Mature__GetCmd() %s\n", q->cmd->name));
	//CND_SEARCH_CMD_NULL_POINTER( pntf(); )

	CND_SEARCH_CMD_NULL_POINTER( lastQualityID = QUALITYSTATE_MATURE; )
	return q->cmd;
}

static void	QS_MatureWaiting__Entry( StateVars_Quality * q )
{
	q->cmd	= &Cmd_doNothing;
}


static const QualityState * QS_Mature__EventHandler( SIG_QualityEvHandler )
{
	StateVars_Quality * 	q	= &ad->stateVarsQuality;
	const QualityState *	qs	= ad->qState;

	switch( q->ev->id )
	{
		case QEV_TxLow:
		case QEV_Entering_ProbeDoubleTalk:
		case QEV_Entering_Idle:
			qs	= &QS_MatureWaiting;
			break;
		case QEV_noEvent:
		case QEV_WaitingForStableCoefs:
		case QEV_Entering_ProbeSingleTalk:
		case QEV_TxHi:
			break;
		case QEV_Mature:
		case QEV_WaitingForFirstAdaptation:
			UNEXPECTED_EVENT( "qMat", q->ev->name );
			break;
		default:
			INVALID_EVENT( "qMtE" );
	}
	return qs;
}



static void	QS_MatureWaiting__Update( SIG_QualityUpdate )
{
	UNUSED_VAR( ad );
	UNUSED_VAR( pw );
	UNUSED_VAR( pwAct );
}


static const Command * 	QS_MatureWaiting__GetCmd( StateVars_Quality * q )
{
	//EC_DBG(("QS_MatureWaiting__GetCmd() %s\n", q->cmd->name));
	//CND_SEARCH_CMD_NULL_POINTER( pntf(); )

	CND_SEARCH_CMD_NULL_POINTER( lastQualityID = QUALITYSTATE_MATUREWAITING; )
	return q->cmd;
}


static const QualityState * QS_MatureWaiting__EventHandler( SIG_QualityEvHandler )
{
	StateVars_Quality * 	q	= &ad->stateVarsQuality;
	const QualityState *	qs	= ad->qState;

	switch( q->ev->id )
	{
		case QEV_TxHi:
		case QEV_Entering_ProbeSingleTalk:
			qs	= &QS_Mature;
			break;
		case QEV_noEvent:
		case QEV_TxLow:
		case QEV_WaitingForStableCoefs:
		case QEV_WaitingForFirstAdaptation:
		case QEV_Entering_ProbeDoubleTalk:
		case QEV_Entering_Idle:
			break;
		case QEV_Mature:
			UNEXPECTED_EVENT( "qMtW", q->ev->name );
			break;
		default:
			INVALID_EVENT( "qMWE" );
	}
	return qs;
}


static void AdSM_ResetTxPowerState( Adaptor * a )
{
	StateVars_Power * 		sp	= GetStateVarsPower( a );
	StateVars_AutoCorr *	sac	= GetStateVars_AC( a );
	const CallBack *		cb	= sp->callBack;

	memset( sp, 0, sizeof( *sp ) );

	sp->ppEvent			= &sac->event;
	sp->callBack		= cb;
	a->txPowerState		= &TxS_WaitingForAnalysable;
	AdSM_EnterTxPowerState( a, a->txPowerState );

	CND_AWK_LINE( sp->pAwkLine		= &a->awkLine; )
}



static void AdSM_ResetAutoCorrState( Adaptor * a )
{
	StateVars_AutoCorr * 	sac		= GetStateVars_AC( a );
	const CallBack *		cbAC	= sac->callBack;

	memset( sac, 0, sizeof( *sac ) );

	sac->callBack	= cbAC;

	Init_tReal2S( &sac->dMax );
	Init_tReal2S( &sac->dMin );
	Init_tReal2S( &sac->dMaxAvg );
	Init_tReal2S( &sac->dMaxAvg );
	Init_tReal2S( &sac->dMaxHi );
	Init_tReal2S( &sac->dMaxLo );

	a->autocorrState	= &ACS_WaitingForFirstAdaptation;
	AdSM_EnterAutocorrState( a->autocorrState, a );
	AdSM_EmptyEventQueue( sac );

	CND_AWK_LINE( sac->pAwkLine		= &a->awkLine; )
}

static void Init_tReal2S( tReal2S * a )
{
	a->x	= 0;
	a->ns	= 28;	// shift posision
}



void AdSM_InitAdaptor( Adaptor * a, const CallBack * cb )
{
	const int bResetAdaptorACState	= 1;

	a->stateVarsAutoCorr.callBack	= cb;
	a->stateVarsPower.callBack		= cb;

	AdSM_ResetAdaptor( a, bResetAdaptorACState );
}

void AdSM_ResetQualityState( Adaptor * a )
{
	StateVars_Quality * qs	= &a->stateVarsQuality;
	a->qState				= &QS_Idle;
	a->stateVarsQuality.ev	= &Qev_no_Event;
	qs->cmd					= &Cmd_doNothing;
	qs->nConseqBad_act		= 0;

	memset( &qs->pwBest, 0, sizeof( qs->pwBest ) );

}

void AdSM_ResetAdaptor( Adaptor * a, unsigned int reset )
{
	StateVars_AutoCorr * s	= GetStateVars_AC( a );

	AdSM_ResetTxPowerState( a );

	if( reset )
	{
		AdSM_ResetQualityState( a );
		AdSM_ResetAutoCorrState( a );
	}
	else
	{
		CND_SM( const char * fn = "rstAd" );
		ADSM_PUBLISH_EVENT( s, &Ev_StartOfNewCall, fn );
		AdSM_EventHandler( a );
	}

	CND_AWK_LINE( AwkLineInit( &a->awkLine ); )
}


static short AdSM_EnterTxPowerState( Adaptor * a, const TxPowerState * st )
{
	if( st->Entry )
	{
		short ret = st->Entry( a );
		//CND_SEARCH_CMD_NULL_POINTER( pntsn( x0 ); );
		AdSM_QualityEventHandler( a );
		return ret;
	}
	else
	{
		return 1;
	}
}

static short AdSM_ExitTxPowerState( const TxPowerState * st, Adaptor * a )
{
	if( st->Exit )
	{
		return st->Exit( a );
	}
	else
	{
		return 1;
	}
}



static void AdSM_EnterAutocorrState( const ACState * st, SIG_Entry )
{
	SME_DBG( "eACSt", (const char *)"AdSM_EnterAutocorrState" );
	//PRINT_SM_MARKER
	//EC_DBG_SME(("ACS AdSM_EnterAutocorrState %s\n", st->name ));
	if( st->Entry )
	{
		st->Entry( ad );
		//CND_SEARCH_CMD_NULL_POINTER( pntsn( x1 ); );
		AdSM_QualityEventHandler( ad );
	}
}

static void AdSM_ExitAutocorrState( const ACState * st, StateVars_AutoCorr * s )
{
	SM_DBG( "exAC", st->name, NULL );

	if( st->Exit )
	{
		st->Exit( s );
	}
}

void AdSM_AcceptPowers( Adaptor * a, Powers * pw, unsigned short bUseG711Quant )
{
	StateVars_Power	* 		sp		= GetStateVarsPower( a );
	const TxPowerState *	sOld	= a->txPowerState;
	const TxPowerState *	sNew	= NULL;

	AdSM_Update_txPwAvg( sp, pw->tx );
	AdSM_Update_rxPwAvg( sp, pw->rx );
	sNew	= a->txPowerState->AcceptPowers( sp, pw );

	AdSM_EventHandler( a );

	sp->bNLPPowerOK			= AdSM_NLPCheck( pw->tx, bUseG711Quant );

	a->txPowerState			= AdSM_TxPowerTransition( a, sOld, sNew );

	AdSM_EventHandler( a );
}




void AdSM_DoubleTalkDetection( Adaptor * a, const COMPLEX *W, short log2Len )
{
	StateVars_AutoCorr *	s		= GetStateVars_AC( a );
	const ACState *			sOld	= a->autocorrState;

	if( sOld->Autocorr )
	{
		sOld->Autocorr( s, W, log2Len );
	}

	AdSM_EventHandler( a );
}



static const ACState * AdSM_AutocorrTransition( SIG_Entry, const ACState * sOld, const ACState * sNew )
{
	StateVars_AutoCorr * s	= &ad->stateVarsAutoCorr;

	if( sOld == sNew )
	{
		return sOld;
	}
	AdSM_ExitAutocorrState( sOld, s );
	PRINT_SM_MARKER;
	EC_DBG_SM(("ACS %s \t->\t%s \n", sOld->name, sNew->name ));
	AdSM_EnterAutocorrState( sNew, ad );
	return sNew;
}



short AdSM_BUpdateFilterCoefs( Adaptor * a )
{
	const StateVars_Power * 	sp	= GetStateVarsPower( a );
	StateVars_AutoCorr * 		sa	= GetStateVars_AC( a );

	if( !( sp->bNLPPowerOK ) )
	{
		// Benoits criterium
		return 0;
	}

	if( a->autocorrState->BUpdateFilterCoefs )
	{
		return a->autocorrState->BUpdateFilterCoefs( sa );
	}
	else
	{
		return 0;
	}
}


short AdSM_BRunFLMSAdaptor( const Adaptor * a )
{
	const StateVars_Power * s	= GetStateVarsPower_Const( a );
	return a->txPowerState->BRunFLMSAdaptor( s );
}

#if SM_OUTPUT
void AdSM_PrintMarker( void )
{
	EC_DBG(("[AdSM "DSP_NAME"] "));
}
#endif

static const TxPowerState * AdSM_TxPowerTransition( Adaptor * a, const TxPowerState * sOld, const TxPowerState * sNew )
{
	const TxPowerState * state	= NULL;
	CND_AWK_LINE( StateVars_Power *		s	= &a->stateVarsPower; )

	if( sOld == sNew )
	{
		state	= sOld;
	}
	else
	{
		if( AdSM_ExitTxPowerState( sOld, a ) )
		{
			if( AdSM_EnterTxPowerState( a, sNew ) )
			{
				PRINT_SM_MARKER;
				EC_DBG_SM(("TsP %s\t->\t%s \n", sOld->name, sNew->name ));
				state	= sNew;
			}
			else
			{
				// entering the state is not allowed
				AdSM_EnterTxPowerState( a, sOld );
				state	= sOld;
			}
		}
		else
		{
			// leaving the state is not allowed
			AdSM_EnterTxPowerState(a, sOld );
			state	= sOld;
		}
	}

	CND_AWK_LINE( s->pAwkLine->pwStateID	= state->id; )

	return state;
}


static void	AdSM_EventHandler( Adaptor * a )
{
	const ACState *			sOld	= a->autocorrState;
	const ACState *			sNew	= a->autocorrState->EventHandler( a );

	a->autocorrState	= AdSM_AutocorrTransition( a, sOld, sNew );

#if OUTPUT_AWK_LINE
	{
		StateVars_AutoCorr * 	s	= GetStateVars_AC( a );
		AwkLine * 				al	= s->pAwkLine;

		//al->bUpdate		= sOld->BUpdateFilterCoefs( s );
		//al->adStateID	= sOld->id;
		al->bUpdate		= sNew->BUpdateFilterCoefs( s );
		al->adStateID	= sNew->id;
	}
#endif

}


void AdSM_PublishEvent( StateVars_AutoCorr * s, const Event * ev, const char * publisher )
{
	EC_ASSERT( s->event == &Ev_noEvent );
	s->event	= ev;

	CND_AWK_LINE( s->pAwkLine->eventID_adaptor	= ev->id; )

#	if OUTPUT_EVENTS
		SM_PUB( "pbEv", ev->name, ev, publisher );
#	else
		UNUSED_VAR( publisher );
#	endif
}


static void AdSM_PublishEvent_Power( StateVars_Power * s, const Event * ev, const char * publisher )
{
	EC_ASSERT( ( *(s->ppEvent) ) == &Ev_noEvent );

	*(s->ppEvent)	= ev;

	CND_AWK_LINE( s->pAwkLine->eventID_power	= ev->id; )

#	if OUTPUT_EVENTS
		SM_PUB( "pEvP", ev->name, ev, publisher );
#	else
		UNUSED_VAR( publisher );
#	endif
}

static void AdSM_PublishEvent_Quality( Adaptor * a, const Event * ev, const char * publisher )
{
	//EC_ASSERT( a->stateVarsQuality.ev == &Qev_no_Event );

	a->stateVarsQuality.ev	= ev;

	CND_AWK_LINE( a->stateVarsAutoCorr.pAwkLine						= &a->awkLine; )
	CND_AWK_LINE( a->stateVarsAutoCorr.pAwkLine->eventID_quality	= ev->id; )

#	if OUTPUT_EVENTS
		SM_PUB( "bEvQ", ev->name, ev, publisher  );
#	else
		UNUSED_VAR( publisher );
#	endif
}

void AdSM_QualityEventHandler( SIG_QualityEvHandler )
{
	const QualityState * sOld	= ad->qState;
	const QualityState * sNew	= sOld->EventHandler( ad );

	ad->stateVarsQuality.ev	= &Qev_no_Event;

	//CND_SEARCH_CMD_NULL_POINTER( pntf(); )
	AdSM_QualityTransition( ad, sOld, sNew );
	//CND_SEARCH_CMD_NULL_POINTER( pntf(); );
	//CND_SEARCH_CMD_NULL_POINTER( pntsn( after ); );
}


int AdSM_BEchoEnhancedByEC( tReal2 txPw, tReal2 rxPw )
{
	const tReal 	Ha			= 2;	// Hybrid and EC Attenuation
	const tReal2	txThresh	= adaptorConsts.txPowerThresh;

	return ( txPw > txThresh ) && ( txPw >= rxPw/Ha );
}


int AdSM_BTxPowerHi( tReal2 txPw, tReal2 rxPw )
{
	const tReal 	Ha			= 2;	// Hybrid and EC Attenuation
	const tReal2	txThresh	= adaptorConsts.txPowerThresh;
	return ( txPw > txThresh ) && ( txPw >= rxPw/Ha );
}

static int AdSM_NLPCheck( tReal2 txPw, unsigned short bUseG711Quant )
{
	//bk nicht auf verzerrtes echo trainieren!! -> nur bei normalen Lautstärke trainieren
	//if (p->bUseG711Quant & 0x1) pEC->bAdapt = ( (pEC->bAdapt) && (TxPower <= NLP_EN_PWR) );	// todo
	if( bUseG711Quant & 0x1 )
	{
		return ( txPw <= NLP_EN_PWR );
	}
	else
	{
		return 1;
	}
}

void AdSM_QualityTransition( SIG_Entry, const QualityState * sOld, const QualityState * sNew )
{
	if( sOld == sNew )
	{
		//CND_SEARCH_CMD_NULL_POINTER( pntsn( old ); )
		ad->qState	= sOld;
	}
	else
	{
		//CND_SEARCH_CMD_NULL_POINTER( pntsn( new ); )
		AdSM_ExitQualityState( sOld, ad );
		PRINT_SM_MARKER;
		EC_DBG_SM(("QUAL %s \t->\t%s \n", sOld->name, sNew->name ));
		sNew	= AdSM_EnterQualityState( sNew, ad );
		ad->qState	= sNew;
		//CND_SEARCH_CMD_NULL_POINTER( pntn( ad->stateVarsQuality ); )
		//CND_SEARCH_CMD_NULL_POINTER( pntn( ad->stateVarsQuality.cmd ); )
	}

#if SEARCH_CMD_NULL_POINTER
	if( ad->stateVarsQuality.cmd )
	{
		pntf();
		pntn( ad->stateVarsQuality.cmd->id );
	}
	else
	{
		pntsn( null pointer x );
	}
#endif

	CND_AWK_LINE( ad->stateVarsAutoCorr.pAwkLine->qStateID	= ad->qState->id; )
}

static const QualityState * AdSM_EnterQualityState( const QualityState * st, SIG_Entry )
{
	if( st->Entry )
	{
		st->Entry( &ad->stateVarsQuality );
	}
	return st;
}

static void AdSM_ExitQualityState( const QualityState * st, SIG_Entry )
{
	//EC_DBG(("QUAL AdSM_ExitQualityState  %s\n", st->name ));
	if( st->Exit )
	{
		st->Exit( &ad->stateVarsQuality );
	}
}


static void AdSM_Update_txPwAvg( StateVars_Power * s, tReal2 txPw )
{
	const int shift	= adaptorConsts.shiftTxAvg;
	s->txPwAvg = s->txPwAvg - ( s->txPwAvg >> shift ) + ( txPw >> shift );

	CND_AWK_LINE( s->pAwkLine->txPwAvg	= s->txPwAvg; )
}


static void AdSM_Update_rxPwAvg( StateVars_Power * s, tReal2 rxPw )
{
	const int shift	= adaptorConsts.shiftRxAvg;
	s->rxPwAvg = s->rxPwAvg - ( s->rxPwAvg >> shift ) + ( rxPw >> shift );
#if OUTPUT_AWK_LINE
	s->pAwkLine->rxPwThresAvg	= s->rxPwAvg;
#endif
}



static void AdSM_AutoCorr( StateVars_AutoCorr * s, const COMPLEX *W, const short log2Len )
{
	const AdaptorConstants * 	ac		= &adaptorConsts;
	short						d		= 0;
	tReal2						sum		= 0;
	int							ns_sum	= 0;
	const short					M		= sizeof( s->acorrs ) / sizeof( *(s->acorrs) );
	const int					N		= 1 << log2Len;
	const tReal2				mask	= (tReal2)N - 1;
	int							i;				// indexing the array elements of W
	int							j;				// indexing the shifts for which the stateVarsAutoCorr is calculated
	static int 					cnt		= 0;
	const int					cntMax	= 10;

	if( M != ( sizeof( ac->autocorrShifts ) / sizeof( ac->autocorrShifts[0] ) ) )
	{
		EC_DBG(("ac error \n"));
		return;
	}
	// calculate autocorrelation coeficients
	for( j = 0; j < M; j++ )
	{
		d		= ac->autocorrShifts[j];
		sum		= 0;
		ns_sum 	= 28;

		for( i = 0; i < N; i++ )
		{
			const tReal		wr		= W[i].re;
			const tReal		wi		= W[i].im;
			const short		k		= ( i + d ) & mask; // the mask avoids that elements beyond the array boundary are taken.
			const tReal		vr		= W[k].re;
			const tReal		vi		= W[k].im;
			tReal2			a		= 0;
			int	 			ns_a	= 0;
			//const int		bSum	= 0;
			const int		bPow	= 0;


			{
				// calculate the product of the two powers (shifted and nonshifted coef)
				int 	nwr 	= 0;
				int 	nwi 	= 0;
				int 	nvr 	= 0;
				int 	nvi 	= 0;
				int 	nw		= 0;
				int 	nv		= 0;
				tReal2	wrn		= 0;
				tReal2	win		= 0;
				tReal2	vrn		= 0;
				tReal2	vin		= 0;
				tReal2 	pw		= 0;
				tReal2 	pv		= 0;
				int		npw		= 0;
				int		npv		= 0;
				tReal2	pwn		= 0;
				tReal2	pvn		= 0;
				int		na		= 0;


				// calculate the product of the two powers (shifted and nonshifted coef)
				NORM16( wr, nwr );
				// max_nwr: 14
				// min_nwr: 0
				NORM16( wi, nwi  );
				NORM16( vr, nvr );
				NORM16( vi, nvi  );
				nw		= MIN( nwr, nwi );
				nv		= MIN( nvr, nvi );
				wrn		= (tReal2)( ( wr << nw ) >> 1 );	// >> 1 to avoid overflow when squaring
				// max: 0x8000 >> 1 = 0xc000
				// min: 0x4000 >> 1 = 0x2000
				win		= (tReal2)( ( wi << nw ) >> 1 );
				vrn		= (tReal2)( ( vr << nv ) >> 1 );
				vin		= (tReal2)( ( vi << nv ) >> 1 );
				pw		= wrn * wrn + win * win;  // power
				// min:	2 * ( 0x2000 * 0x2000 ) = 2 * 0x04000000 = 0x08000000
				pv		= vrn * vrn + vin * vin;  // power
				NORM32( pw, npw );
				// max: _norm( 0x08000000 ) = 3
				NORM32( pv, npv );
				pwn		= ( pw << npw ) >> 16;
				pvn		= ( pv << npv ) >> 16;
				na		= 0;

				//results
			 	a		= pwn * pvn;							// product of powers
				ns_a	= 2 * nw + npw + 2 * nv + npv; 			// number of total shifts, the shifts
																// the 4 shifts >> 1 are ignored because this shift is
																// performed on every element
				// max: 2 * ( 2 * max_nwr + max_npw ) = 2 * ( 2 * 14 + 3 ) = 62
				NORMALIZE32( a, ns_a );
				NORM32MIN2( a, na );

				if( ( cnt < cntMax ) && bPow )
				{
#					if AUTOCORR_OUTPUT
						EC_DBG(("\n"));
						pntx( wr );	pnt( nwr );	pnt( nw );	pntxn( wrn );
						pntx( wi );	pnt( nwi ); pnt( nw );	pntx( win ); pntx( pw ); pnt( npw ); pntxn( pwn );
						EC_DBG(("\n"));
						pntx( vr );	pnt( nvr );	pnt( nv );	pntxn( vrn );
						pntx( vi );	pnt( nvi ); pnt( nv );	pntx( vin ); pntx( pv ); pnt( npv ); pntxn( pvn );
						pntx( a ); pnt( ns_a ); pntn( na );
						EC_DBG(("\n"));
#					endif
				}
			}


			{
				// add the product to the current sum
				tReal2 		s		= sum;
				int			ns_s	= ns_sum;

				int			na		= 0;
				int			ns		= 0;
				int			diff	= 0;

				NORM32MIN2( a, na );
				NORM32MIN2( s, ns );
				diff	= ns_a - ns_s;

				//if( ns ) { EC_DBG(("error: 0")); pntn( ns ); }
				//if( na ) { EC_DBG(("error: 0")); pntn( na ); }
				if( ns ) { EC_DBG(("error: 0"));  }
				if( na ) { EC_DBG(("error: 0"));  }
#				if AUTOCORR_OUTPUT
					if( ( cnt < cntMax ) && bSum ) { EC_DBG(("\n")); pnt( cnt ); pntx( s ); pnt( ns_s ); pnt( ns ); pntx( a ); pnt( ns_a ); pntn( na ); }
#				endif

				//if( ns && s ) { EC_DBG(("error: sum is not normated ")); pntx( s ); pntx( ns ); }
				if( ns && s ) { EC_DBG(("error: sum is not normated ")); }

				if( ns_a < ns_s )
				{
					diff	= ns_s - ns_a;
					if( diff > 31 )
					{
						s		= 0;
						ns_s 	= ns_a;
					}
					else
					{
						s 		>>= diff;
						ns_s 	-= diff;
					}
				}
				else
				{
					diff	= ns_a - ns_s;
					if( diff > 31 )
					{
						a		= 0;
						ns_a 	= ns_s;
					}
					else
					{
						a 		>>= diff;
						ns_a 	-= diff;
					}
				}

				EC_ASSERT( ns_a == ns_s );

				s 		+= a;

				NORMALIZE32( s, ns_s );
				NORM32MIN2( s, ns );
				// result
				sum		= s;
				ns_sum	= ns_s;
			}
		}
		s->acorrs[j].x	= sum;
		s->acorrs[j].ns	= ns_sum;
	}
	AdjustShiftsInAcorrs( s );
	AdSM_AssessFilterCoefficientsSet( s );
}

static void AdjustShiftsInAcorrs( StateVars_AutoCorr * s )
{
	tReal2S *		a		= s->acorrs;
	const short		M		= sizeof( s->acorrs ) / sizeof( *(s->acorrs) );
	int				j;
	int				min		= 0x7fff;

	for( j = 0; j < M; j++ )
	{
		const int curr	= a[j].ns;

		if( curr < min )
		{
			min = curr;
		}
	}

	for( j = 0; j < M; j++ )
	{
		const int s = a[j].ns - min;
		EC_ASSERT( s >= 0 );
		RightShift_tReal2S( &a[j], s );
	}
}

static void AdSM_AssessFilterCoefficientsSet( StateVars_AutoCorr * s )
{
	tReal2S *					acorrs		= s->acorrs;
	const AdaptorConstants *	ac			= &adaptorConsts;
	tReal2 						a0 			= acorrs[0].x;	// autocorrelation of coefs with shift 0
	tReal2 						a1 			= acorrs[1].x;	// autocorrelation of coefs with shift 1
	tReal2 						a2 			= acorrs[2].x;	// autocorrelation of coefs with shift 2
	tReal2 						a3 			= acorrs[3].x;	// autocorrelation of coefs with shift 2
	tReal2 						a4 			= acorrs[4].x;	// autocorrelation of coefs with shift 2
	tReal2 						a5 			= acorrs[5].x;	// autocorrelation of coefs with shift 2
	tReal2						d0;						// difference of two neighbouring stateVarsAutoCorr points
	tReal2						d1;
	tReal2						d2;
	const int					ns			= acorrs[0].ns;

	EC_ASSERT( acorrs[1].ns == acorrs[0].ns );
	EC_ASSERT( acorrs[2].ns == acorrs[0].ns );
	EC_ASSERT( acorrs[3].ns == acorrs[0].ns );
	EC_ASSERT( acorrs[4].ns == acorrs[0].ns );
	EC_ASSERT( acorrs[5].ns == acorrs[0].ns );

	d0	= AbsVal( ( a0 - a1 ) >> 2 );		// difference of two neighbouring stateVarsAutoCorr points
	d1	= AbsVal( ( a2 - a3 ) >> 2 );
	d2	= AbsVal( ( a4 - a5 ) >> 2 );

	s->dMax.x		= MaxOf3Abs( d0, d1, d2 );
	s->dMax.ns		= ns;

	Adjust_tReal2S(	&s->dMaxAvg, &s->dMax );
	UpdateAvg( 		&s->dMaxAvg, &s->dMax, ac->dMaxAvgShift );;

	s->dMin.x		= MinOf3Abs( d0, d1, d2 );
	s->dMin.ns		= ns;

	// adjust all three number of shifts
	Adjust_5_tReal2S( &s->dMax, &s->dMin, &s->dMaxAvg, &s->dMaxHi, &s->dMaxLo );

	EC_ASSERT( s->dMaxAvg.ns == s->dMax.ns );
	EC_ASSERT( s->dMaxAvg.ns == s->dMin.ns );

	s->dMaxAvg_pessimistic.x	= s->dMaxAvg.x;
	s->dMaxAvg_pessimistic.ns	= s->dMaxAvg.ns;

	s->a0	= a0 >> 2;
	s->a1	= a1 >> 2;

	// the autocorrelation function is smooth at the center, so the filters coefs in the frequency domain form
	//  a rectangle and the filter coefs in the time domain form a sharp peak, indicating that the coefs really
	//  represent the echo path, being undisturbed by double talk.

#if OUTPUT_AWK_LINE
	{
		AwkLine * al					= s->pAwkLine;
		al->d0							= ShiftRightBySigned( s->a0, ns );
		al->d1							= ShiftRightBySigned( s->a1, ns );
		al->d2							= 99;
		al->boundariesShift				= s->boundaries.curr->shift;
		al->dMin						= ShiftRightBySigned( s->dMin.x, s->dMin.ns );
		al->dMax						= ShiftRightBySigned( s->dMax.x, s->dMax.ns );
		al->dMaxHi						= ShiftRightBySigned( s->dMaxHi.x, s->dMaxHi.ns );
		al->dMaxLo						= ShiftRightBySigned( s->dMaxLo.x, s->dMaxLo.ns );
		al->dMaxAvg						= ShiftRightBySigned( s->dMaxAvg.x, s->dMaxAvg.ns );
	}
#endif
}

static void AdSM_EmptyEventQueue( StateVars_AutoCorr * s )
{
	s->event	= &Ev_noEvent;
}

const StateVars_Power * GetStateVarsPower_Const( const Adaptor * a )
{
	return ( const StateVars_Power * )&a->stateVarsPower;
}


static StateVars_Power * GetStateVarsPower(	Adaptor * a )
{
	return &a->stateVarsPower;
}


const StateVars_AutoCorr* GetStateVars_AC_Const( Adaptor * a )
{
	return ( const StateVars_AutoCorr * )&a->stateVarsAutoCorr;
}

StateVars_AutoCorr* GetStateVars_AC( Adaptor * a )
{
	return &a->stateVarsAutoCorr;
}

#if OUTPUT_AWK_LINE
static tReal2 ShiftRightBySigned( tReal2 x, int s )
{
	if( s >= 0 )
	{
		return x >> s;
	}
	else
	{
		return x << ( -s );
	}
}
#endif

static tReal2 MaxOf3Abs( tReal2 d0, tReal2 d1, tReal2 d2 )
{
	tReal2 m		= AbsVal( d0 );
	tReal2 d1Abs	= AbsVal( d1 );
	tReal2 d2Abs	= AbsVal( d2 );

	m	= d1Abs > m ? d1Abs	: m;
	m	= d2Abs > m ? d2Abs	: m;

	return m;
}

static tReal2 MinOf3Abs( tReal2 d0, tReal2 d1, tReal2 d2 )
{
	tReal2 m		= AbsVal( d0 );
	tReal2 d1Abs	= AbsVal( d1 );
	tReal2 d2Abs	= AbsVal( d2 );

	m	= d1Abs < m ? d1Abs	: m;
	m	= d2Abs < m ? d2Abs	: m;

	return m;
}

static tReal2 AbsVal( tReal2 d )
{
	return d > 0 ? d : -d;
}


static void	UpdateAvg( tReal2S * avg, tReal2S * b, short shift )
{

	avg->x	= avg->x - ( avg->x >> shift ) + ( b->x >> shift );

	NORMALIZE32( avg->x, avg->ns );
}

static void RightShift_tReal2S( tReal2S * a, int s )
{
	EC_ASSERT( s >= 0 );
	a->x 	>>= s;
	a->ns	-=  s;
}

static void Adjust_tReal2S( tReal2S * a, tReal2S * b )
{
	int diff;

	if( b->ns > a->ns )
	{
		diff	= b->ns - a->ns;
		RightShift_tReal2S( b, diff );
	}
	else if( b->ns < a->ns )
	{
		diff	= a->ns - b->ns;
		RightShift_tReal2S( a, diff );
	}
}

static void Adjust_5_tReal2S( tReal2S * x0, tReal2S * x1, tReal2S * x2, tReal2S * x3, tReal2S * x4 )
{
	int min	= x0->ns;

	if( x1->ns < min )	{ min = x1->ns;	}
	if( x2->ns < min )	{ min = x2->ns; }
	if( x3->ns < min )	{ min = x3->ns;	}
	if( x4->ns < min )	{ min = x4->ns;	}

	RightShift_tReal2S( x0, x0->ns - min );
	RightShift_tReal2S( x1, x1->ns - min );
	RightShift_tReal2S( x2, x2->ns - min );
	RightShift_tReal2S( x3, x3->ns - min );
	RightShift_tReal2S( x4, x4->ns - min );

	EC_ASSERT( x1->ns == x0->ns );
	EC_ASSERT( x2->ns == x0->ns );
	EC_ASSERT( x3->ns == x0->ns );
	EC_ASSERT( x4->ns == x0->ns );
}

#if 0
static short NUsedBits( tReal2 n )
{
	short i = 0;
	if( n < 0 )
	{
		n = -n;
	}

	if( !n )
	{
		return 0;
	}


#if defined(__TMS320C55X__)
	//return 31 - NORM32( n );
	NORM32( n, i );
	i = 31 - i;
	return i;
#else
	{
	short i	= 0;
		while( ( n >> i ) && ( i < 32 ) ) // the second condition is to exclude an infinite loop
		{
			i++;
		}
	}
	//EC_DBG(( "i %d\n", i ));
	return i;
#endif
}
#endif

#if 0
static short AdSM_DiffLog2( tReal2 x, tReal2 avgx )
{
	const short nx		= NUsedBits( x );
	const short nAvgx	= NUsedBits( avgx );

	if( ( nx == -1 ) || ( nAvgx == -1 ) )
	{
		return 0;
	}

	return nAvgx - nx;
}
#endif

static short AdSM_BInTxPowerRange( StateVars_Power * s, tReal2 txPw )
{
	const AdaptorConstants * 	c 					= &adaptorConsts;
	const short					bIncreaseTxPRangeHi	= ( txPw 			>  s->txPowerRangeHi );
	short						bTxPLowEnough		= 0;
	short						bTxPHiEnough		= 0;

	if( bIncreaseTxPRangeHi )
	{
		s->txPowerRangeHi	= txPw;
		s->txPowerRangeLo	= s->txPowerRangeHi >> c->log2TxPowerRange;
	}

#if OUTPUT_AWK_LINE
	{
		AwkLine * al					= s->pAwkLine;
		al->txPowerRangeHi				= s->txPowerRangeHi;
		al->txPowerRangeLo				= s->txPowerRangeLo;
	}
#endif

	if( bIncreaseTxPRangeHi )
	{
		bTxPLowEnough	= 1;
	}
	else
	{
		bTxPLowEnough	= ( txPw < s->txPowerRangeHi );
	}

	bTxPHiEnough	= ( s->txPowerRangeLo < txPw );
	return bTxPLowEnough && bTxPHiEnough;
}




static void BD_Init( Boundary * p, short shift, Boundary *	closer, Boundary *	wider )
{
	p->shift	= shift;
	p->nConseq	= 0;
	p->closer	= closer;
	p->wider	= wider;
}


static void BD_Reset( Boundary * p )
{
	p->nConseq	= 0;
}

static const Event * BD_Update( Boundary * p, tReal2 a0, tReal2 a1 )
{
	tReal2			lim;
	int				bAbove;
	Boundary *		c;
	const int		nConseqMax	= adaptorConsts.nBoundary_ConseqMax;

	if( p->shift >= 0 )
	{
		lim	= a0 - ( a0 >> p->shift );
	}
	else
	{
		lim	= ( a0 >> ( -p->shift ) );
	}
	bAbove		= ( lim < a1 );
	c			= p->closer;

	if( c != p )
	{
		// check if the closer boundary has got enough values inside
		const tReal2	limC	= a0 - ( a0 >> c->shift );
		int				bAboveC	= ( limC < a1 );

		if( bAboveC )
		{
			c->nConseq++;
			if( c->nConseq == nConseqMax )
			{
				return &Bev_SwitchToCloserBoundary;
			}
			else
			{
				if( c->nConseq > nConseqMax )
				{

					c->nConseq = nConseqMax;
				}
			}
		}
		else
		{
			c->nConseq	= 0;
		}
	}

	if( bAbove )
	{
		p->nConseq++;
		//EC_DBG(("B nConseq %d\n", p->nConseq ));
		if( p->nConseq == nConseqMax )
		{
			return &Bev_StableCoefs;
		}
		else
		{
			if( p->nConseq > nConseqMax )
			{
				p->nConseq = nConseqMax;
			}
			return &Bev_AboveBoundary;
		}
	}
	else
	{
		p->nConseq	= 0;
		return &Bev_BelowBoundary;
	}
}

static void BDS_Init( Boundaries * b )
{
	//BD_Init( &b->boundary_1_4th, 	-2, 	&b->boundary_1_2th, 		&b->boundary_1_4th );
	BD_Init( &b->boundary_1_2th, 	1, 		&b->boundary_3_4th, 		&b->boundary_1_2th );
	BD_Init( &b->boundary_3_4th, 	2, 		&b->boundary_7_8th, 		&b->boundary_1_2th );
	BD_Init( &b->boundary_7_8th, 	3, 		&b->boundary_15_16th, 		&b->boundary_3_4th );
	BD_Init( &b->boundary_15_16th, 	4, 		&b->boundary_15_16th, 		&b->boundary_7_8th );

	//b->widest	= &b->boundary_1_4th;
	b->widest	= &b->boundary_1_2th;
	b->curr		= b->widest;
}

static void BDS_SwitchToWiderBoundary( Boundaries * b )
{
	//BD_Reset( &b->boundary_1_4th );
	BD_Reset( &b->boundary_1_2th );
	BD_Reset( &b->boundary_3_4th );
	BD_Reset( &b->boundary_7_8th );
	BD_Reset( &b->boundary_15_16th );

	b->curr		= b->curr->wider;
}


static void BDS_SwitchToCloserBoundary( Boundaries * b )
{
	BD_Reset( &b->boundary_1_2th );
	BD_Reset( &b->boundary_3_4th );
	BD_Reset( &b->boundary_7_8th );
	BD_Reset( &b->boundary_15_16th );

	b->curr		= b->curr->closer;
}


static const Event * BDS_WaitingForStableCoefs( Boundaries * b, tReal2 a0, tReal2 a1 )
{
	const Event * 	ev	= BD_Update( b->curr, a0, a1 );

	EC_ASSERT( b->curr == &b->boundary_1_2th );

	switch( ev->id )
	{
		case BEV_SWITCHTOCLOSERBOUNDARY:
			BDS_SwitchToCloserBoundary( b );
			return &Ev_StableCoefs;

		case BEV_STABLECOEFS:
			return &Ev_StableCoefs;

		case BEV_ABOVEBOUNDARY:

		case BEV_BELOWBOUNDARY:
			return NULL;
		default:
			INVALID_EVENT( "bWSC" );
			return NULL;
	}
}


static const Event * BDS_Probe( Boundaries * b, tReal2 a0, tReal2 a1 )
{
	Boundary *		curr	= b->curr;
	const Event * 	ev		= BD_Update( curr, a0, a1 );

	switch( ev->id )
	{
		case BEV_SWITCHTOCLOSERBOUNDARY:
			BDS_SwitchToCloserBoundary( b );
			return &Ev_StableCoefs;

		case BEV_STABLECOEFS:
			return &Ev_StableCoefs;

		case BEV_ABOVEBOUNDARY:
			return NULL;

		case BEV_BELOWBOUNDARY:
			return &Ev_DoubleTalk;

		default:
			INVALID_EVENT( "bPrb" );
			return NULL;
	}
}





int BQuality_greater_Best( Adaptor * ad, const Powers * pw )
{
	Powers *	pb	= &ad->stateVarsQuality.pwBest;

	if( pb->rx && pb->ex )
	{
		if( BQuality_Ext_greater_Act( pw, pb ) )
		{
			return 1;
		}
		else
		{
			return 0;
		}

	}
	else
	{
		return 1;
	}
}

static int BQuality_Ext_greater_Act( const Powers * pw, const Powers * pwAct	 )
{
	// evaluate
	//	( rxPw / exPw ) < ( rxPwAct / exPwAct )
	//
	//	  rxPw * exPwAct < rxPwAct * exPw
	int bGreater	= 0;

	tReal2	e		= pw->ex;
	int		ns_e	= 0;

	tReal2	r		= pw->rx;
	int		ns_r	= 0;

	tReal2	eA		= pwAct->ex;
	int		ns_eA	= 0;

	tReal2	rA		= pwAct->rx;
	int		ns_rA	= 0;

	//EC_DBG(("exPw %d %d\n", pw->ex, pwAct->ex ));

	NORMALIZE32( e, 	ns_e );
	NORMALIZE32( r, 	ns_r );
	NORMALIZE32( eA, 	ns_eA );
	NORMALIZE32( rA, 	ns_rA );

	//EC_DBG(("\n"));
	//pntx( 	e );
	//pnt( 	ns_e );
	//pntx( 	r );
	//pnt( 	ns_r );
	//pntx( 	eA );
	//pnt( 	ns_eA );
	//pntx( 	rA );
	//pntn( 	ns_rA );

	{
		tReal 	e16		= (tReal)( e  	>> 16 );
		tReal 	r16		= (tReal)( r  	>> 16 );
		tReal 	eA16	= (tReal)( eA	>> 16 );
		tReal 	rA16	= (tReal)( rA 	>> 16 );
		tReal2 	lhs		= r16 * (tReal2)eA16;
		int		ns_lhs	= ns_r + ns_eA;
		tReal2 	rhs		= rA16 * (tReal2)e16;
		int		ns_rhs	= ns_rA + ns_e;
		int		diff_ns	= ns_lhs - ns_rhs;

		//pntx( 	e16 );
		//pntx( 	r16 );
		//pntx( 	eA16 );
		//pntxn( 	rA16);

		//pntx( lhs );
		//pntx( rhs );


		if( 0 <= diff_ns )
		{
			//EC_DBG(("diff_ns >= 0\n"));
			ns_lhs 	-= diff_ns;
			ns_rhs 	-= diff_ns;
			lhs		>>= diff_ns;
		}
		else
		{
			//EC_DBG(("diff_ns < 0\n"));
			ns_lhs 	-= -diff_ns;
			ns_rhs 	-= -diff_ns;
			rhs		>>= -diff_ns;
		}

		bGreater = ( lhs > rhs );

//hier geht es weiter mit dem Vergleich
		//{
		//	float q0	= ( (float)pw->rx / (float)pw->ex ) / ( (float)pwAct->rx / (float)pwAct->ex );
		//	float q1	= (float)lhs / (float)rhs;
		//	EC_DBG((" q0 %e, q1 %e\n", q0, q1 ));
		//}

	}

	return bGreater;
}


#if OUTPUT_AWK_LINE
void AwkLineInit( AwkLine * a )
{
	memset( a, 0, sizeof( *a ) );
}
#endif

// calc dual log or ratio
//static int CalcERL_ld( const Powers * pw )
//{
//	int		pwRx_nu;
//	int		pwEx_nu;
//	int 	erl_ld;
//
//	NORM32( pw->rx, pwRx_nu ); // number of used bits
//	NORM32( pw->ex, pwEx_nu ); // number of used bits
//
//	pwRx_nu = 32 - pwRx_nu;
//	pwEx_nu	= 32 - pwEx_nu;
//
//	erl_ld	= pwRx_nu - pwEx_nu;
//
//
//
//	return erl_ld;
//}
//
//static int BEchoReturnLoss_aboveBest( StateVars_Quality * q, const Powers * pw )
//{
//	//int erl_ld	= CalcERL_ld( pw );
//
//	if( q->bestERL_ld )
//	{
//
//	}
//	return 0;
//}

const Event * GetAdrOf_Qev_no_Event( void )
{
	return &Qev_no_Event;
}

const Event * GetAdrOf_Ev_noEvent( void )
{
	return &Ev_noEvent;
}

#endif /* #if NUM_EC_INSTANCES!=0 */
#endif /* #ifdef NUM_EC_INSTANCES */


