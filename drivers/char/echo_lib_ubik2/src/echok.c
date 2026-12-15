/*--------------------------------------------------------------------------------*\
 Prinzip des Echocancelers
                            Tx   (TxPower)
   ->----------------------------------------------> + -----------------------------------+
                                                     |                                    |
 Netz                                                |  FLMS-Filter: (intecho.c)          |
                                                     Y  x(t)                              | ...
                                                +-----------+                             |
                                                |   RFFT    |                             |
                                                +-----------+                             |
                FLMS-Adpator: (intecho.c)            |  X(f)      +---------------+       |
                              +----------------------+----------> | FLMS-Dialtone |       |
                              Y                      Y            | Detector      |       |
              +---------------------------+    +------------+     +---------------+       |
               | W= f(min P, bAdpapt,nDTD) |->  | Y= f(X,W)  |        (intecho.c)          +----------> Endgeraet
              +---------------------------+    +------------+                             |
                              ^                       |           +---------------+       |
                              | ERR(f)                Y           | CED-Detektor  |<------+
                        +------------+          +-----------+     +---------------+
                        |   RFFT     |          |   IRFFT   |       (echok.c)  ^
                        +------------+          +-----------+                  |         y(t) = ec(t) + neartalk(t)
                              ^                       |                        |          +<------------
                              |                       | pCalcEcho(t)                  |          |
      +-------------+         | ex(t)                 Y                        |          | RxPower
    <-|    NLP      |-------- +---------------ex(t) = y(t) - pCalcEcho(t) <-----------+----------+
      +-------------+   ExPower                  (echok.c)

    FLMS_Adaptor: Koeffizienten werden so angepasst das err(t) = y(t) - pCalcEcho(t) minimal
                 Koeffizienten werden nur uebernommen, wenn bAdapt an und kein Doubletalk:
                 bAdapt = TxPower > TXETHR && TxPower >= RxPower/2
    NLP: der NLP ist eine Funktion von dem Dialtonedetektor und bNearTalk.
         Wenn bNearTalk = 0 wird das Ausganssignal gedaempft. Falls aber gleichzeitig
         ein Dialtone detektiert wird: NLP ausschalten
    Dialtonedetektor: es wird der Frequenzbereich  410 - 460 Hz
                     und Frequenzen im Bereich 350 Hz (+-32 Hz) und 440 Hz (+-32 Hz)
                     erkannt (GB)
    CED-Detektor: 2100 Hz Fax-Signal-Erkennung (fuehrt zum Ausschalten des Ec's)
\*--------------------------------------------------------------------------------*/
#if defined(__KERNEL__) || defined(__DSP__) || defined(MAINTEST)
#	include "pcmroute.h"
#	include "pcmroute_intern.h"
#endif/*--- #if defined(__KERNEL__) || defined(__DSP__) ---*/

#if defined NUM_EC_INSTANCES || defined WIN32

#	define MAX_B_CHANNELS   NUM_EC_INSTANCES /* alle anderen */

#	if !defined(__KERNEL__)
#	include <math.h>
#endif/*--- #if !defined(__KERNEL__) ---*/

#if defined(__TMS320C55X__) && !defined(ECHO_SIM)
#	include "c55_interface.h"
#endif/*--- #if defined(__TMS320C55X__) && !defined(ECHO_SIM) ---*/

#include "config.h"
#include "commit_check.h"
#include "ecdebug.h"
#include "fftlib.h"
#include "ec_types.h"
#include "intecho.h"
#include "ec_output.h"
#include "adaptor_statemachine.h"

#include "ec_common.h"
#include "echok.h"
#include "auxx.h"

#if SOCKET_SNIFFER
#	include "pcmlink_main.h"
#endif

#if TEST_WNLMS
#	include "ec_wnlms.h"
#	define WNLMS_RX_FROM_ANALOG_EX( X0 )		WNLMS_RxFromAnalogEx( X0 )
#else
#	define WNLMS_RX_FROM_ANALOG_EX( X0 )
#endif

#define	SHIFT15_CORR	( 1 << 14 )

enum
{
	DIALTONE_STATE_waitingForFirstLongDialTone,
	DIALTONE_STATE_waitingForNextLongDialTone,
	DIALTONE_STATE_notTestingForDialTone
};

enum
{
	DIALTONE_EVENT_noEvent,
	DIALTONE_EVENT_longDialTone,
	DIALTONE_EVENT_timeOut
};

#if defined(__KERNEL__) && MIPS_OUTPUT_FILTER_COEFS_C55
	static ECVARS 	ec_DSP_dst;
	static tReal 	errs_C55[FLMS_FFT_LEN];
	static void PrintBlockHeader( unsigned short bKanal, const unsigned char * codecChannelName, tReal2 t_ms );
#endif


#if NUM_EC_INSTANCES != 0
	static void RequestReset( 					unsigned int bKanal, unsigned int Reset );
	static int  EC_InitAllInstances_FLMS(		void );
	static void RegisterStep( 					unsigned int bKanal );
#	if DUBIOUS_SECURITY_RESET
		static void WD_RegisterReset(			ECVARS * p );
#	endif
	static void Update_BKanal_CodecChannel( 			unsigned short bKanal, unsigned short codecChannel );
	static void ResetECVARS_but_not_FLMS( 		ECVARS * p );
	static int 	EC_InitAllInstances_FLMS(		void );
	static void ResetDelayBuffer( 				ECVARS * p, int Delay );
	static void ResetRest( 						ECVARS * p );
	static int 	ReadFromDelayLine( 				ECVARS * p, tReal b16kHz );
	static void ResetPowers( 					ECVARS * p );
	static void CopyTxRxPowers( 				Powers * dst, const Powers * src );
	static int  Adapt( 							ECVARS * p );
	static void Filter( 						ECVARS * p );
	static void QualityCheck_ChooseBestFilter( 	ECVARS * p );
#endif

#if TEST_WNLMS
	static void WNLMS_RxFromAnalogEx( 		ECVARS * p );
#endif

#if DUBIOUS_SECURITY_RESET
#	define WD_REGISTER_RESET( arg )			WD_RegisterReset( arg )
#else
#	define WD_REGISTER_RESET( arg )
#endif

#if SCHEDULED_RESET_EXPLORE_DELAY
#	define SCHEDULED_RESET_FCT( X0 )	ScheduledReset( X0 )
	static void ScheduledReset( ECVARS * p );
#else
#	define SCHEDULED_RESET_FCT( X0 )
#endif

#if OUTPUT_AWK_LINE
	static void AwkSet( 		ECVARS * p, const Command * cmd );
	static void AwkSetPrint( 	ECVARS * p, tReal bAdapt );
#endif

#if SUBTRACT_DC_OFFSET_EXPAVG
	static void SubtractDCOffset_Tx_ExponentialAvg( ECVARS * p );
	static void SubtractDCOffset_Rx_ExponentialAvg( ECVARS * p );
	static void SubtractDCOffset_ExponentialAvg( tReal * x, int len, tReal * pDcOffset );
#endif

#if OUTPUT_AWK_LINE
	static void AwkSetPrint( ECVARS * p, tReal bAdapt )
	{
		INT_ECHO_FLMS * 			flms	= &p->flms;
		Adaptor * 					ad		= &flms->adaptor;
		AwkLine * 					a		= &ad->awkLine;
		const StateVars_Power * 	sp		= GetStateVarsPower_Const( ad );
		const StateVars_AutoCorr * 	sa		= GetStateVars_AC( ad );

	#	if TEST_WNLMS
			const WNLMS * 		wnlms	= &p->wnlms;
			a->bAdaptingWNLMS			= wnlms->DoAdapt;
			a->x_average				= wnlms->x_average;
			a->y_average				= wnlms->y_average;
			a->ThresholdX				= ThresholdX;
			a->Mue						= wnlms->Mue;
			a->TrainCnt					= wnlms->TrainCnt;
			a->DoCopy					= wnlms->DoCopy;
	#endif

		a->nDTD					= sp->nDTD;
		a->dMaxAvg_pessimistic	= ( sa->dMaxAvg_pessimistic.x >> sa->dMaxAvg_pessimistic.ns );
		a->bAdapting				= bAdapt;

		AwkLinePrint( a );
}
#endif




#if SOCKET_SNIFFER
	static const int	handleRx					= 0;
	static const int	handleTx					= 1;
	static const int	handleEx					= 2;
	static const int	handleExWNLMS				= 3;
	const int			logN_lifeSign				= 8;
#endif

static	const tReal2 nCDTMax	= 10;		// number of consecutive dial tones
//static	const tReal2 nCDTMax	= 5;		// number of consecutive dial tones

static void	DialToneDetection_Init( DialToneDetection * p );

#if NUM_EC_INSTANCES==0 // =========================================================================================



/* Dummy Lib */
void EC_TxToAnalogEx(
	unsigned int bKanal,
	const tSample *src,
	const tSample *src2,
	int src_incr,
	unsigned int len
)
{
	UNUSED_VAR( bKanal );
	UNUSED_VAR( src );
	UNUSED_VAR( src2 );
	UNUSED_VAR( src_incr );
	UNUSED_VAR( len );
}

int EC_RxFromAnalogEx(
	unsigned int bKanal,
	const tSample *src,
	const tSample *src2,
	int src_incr,
	tSample *dst,
	tSample *dst2,
    int dst_incr,
	unsigned int len
)
{
	UNUSED_VAR( bKanal );
	UNUSED_VAR( src );
	UNUSED_VAR( src2 );
	UNUSED_VAR( src_incr );
	UNUSED_VAR( dst );
	UNUSED_VAR( dst2 );
	UNUSED_VAR( dst_incr );
	UNUSED_VAR( len );

    return 1;
}


void EC_AsyncReset(
	unsigned int bKanal,
	unsigned short codecChannel,
	unsigned int Reset,
	int Delay,
	unsigned int bUseG711Quant
)
{
	UNUSED_VAR( bKanal );
	UNUSED_VAR( codecChannel );
	UNUSED_VAR( Reset );
	UNUSED_VAR( Delay );
	UNUSED_VAR( bUseG711Quant );
}


void EC_Reset(
	unsigned int bKanal,
	unsigned short codecChannel,
	unsigned int Reset,
	int Delay,
	unsigned int bUseG711Quant
)
{
	UNUSED_VAR( bKanal );
	UNUSED_VAR( codecChannel );
	UNUSED_VAR( Reset );
	UNUSED_VAR( Delay );
	UNUSED_VAR( bUseG711Quant );
}

int EC_Init( void )
{
	return NUM_EC_INSTANCES;
}

void C55_SendFilterCoefsToMIPS( unsigned int bKanal, unsigned int codecChannel)
{
	UNUSED_VAR( bKanal );
	UNUSED_VAR( codecChannel );
}


#else /* #if NUM_EC_INSTANCES==0 */

/* 1.59 */
/* 1.60 ohne Power Array */
/* 1.62 DTD in FD */
/* 1.64 16 KHz */
/* 1.65 CED Erkennung Wideband */
/* 1.66 BK: Nur bei POTS: NLP Logik korrigiert und Koeff Update immer an bei den 50 ersten TrainEnables */
/* 1.67 BK0001: Nur bei POTS: Koeff Update immer an */
/* 1.68 CED: Signallaenge aufgeweicht (schon ab 1500 msec) */
/* 1.69 16 Bit DSP faehig bei C55 mit  dspfft-Nutzung */
/* 1.70 Dialtone-Detector um NLP auszuschalten */
/* 1.71 fix: ECVARS kein Ueberschreiben der Koeffizienten bei reset=0  */
/* 1.72 erste C55-Version mit optimierter AVM-FFT */
/* 1.73.1 Fix DialToneDetection: falsches NLPShift-Increment */
/* 1.74 C55-Version mit optimierter AVM-FFT, verbesserte Double Talk Detection */
/* 1.75 Version mit optimierter AVM-FFT, Double Talk Detection auf Basis der Autokorrelation*/


#if defined(__TMS320C55X__) && !defined(ECHO_SIM)
#	pragma DATA_SECTION(ec, "tdm_section");
#   define  GETADDR_SIGNED_EC(addr) ((  signed short *)((unsigned long)(addr) ^ ENDIAN_SWAP))
#elif defined(VPE_LIB)
#	define GETADDR_SIGNED_EC(addr)         (addr)
#else
#	define GETADDR_SIGNED_EC(addr)         (addr)
#endif/*--- #if defined(__TMS320C55X__) ---*/

#ifdef DMT_AR7
	far ECVARS ec[MAX_B_CHANNELS];
#else
	ECVARS ec[MAX_B_CHANNELS];
#endif


#define EC_HARDLIMIT_VALUE_P ( 4095) // G.711 alaw
#define EC_HARDLIMIT_VALUE_M (-4096) // G.711 alaw
#define EC_HARDLIMIT(x) ((x)>EC_HARDLIMIT_VALUE_P ? EC_HARDLIMIT_VALUE_P : (x)<EC_HARDLIMIT_VALUE_M ? EC_HARDLIMIT_VALUE_M : (x))
#define EC_HARDLIMIT_WNLMS(x) ( x )


static void 	NonLinearProcess( 		ECVARS * p, const Powers * pw, tReal Ha );
static void 	NLP_UpdateAmp( 			ECVARS * p );
static void		NLP_OnDialtone( 		ECVARS * p, tReal2 txPw );
#if MUTE_EC_DURING_DIALTONE
	static void 	TestForDialTone( 	ECVARS * p );
	static void 	DetectDialTone( 	ECVARS * p );
#endif
#if DESTROY_COEFS_ON_DIALTONE
	static void 	DestroyCoefs( 		COMPLEX * W );
#endif
#if defined(EC_MEASUREDELAY) && defined(EC_STAT)
	static short 	BIsFirst_MeasureDelay( 	ECVARS * p );
#endif
static tReal 	CopyRxSamplesFromSrc( 	ECVARS * p, tReal * const rx, tReal b16kHz, unsigned int len, const tSample *src1, const tSample *src2, int src_incr );
#if !SUBTRACT_DC_OFFSET
	static void 	MeasureTxRxPower( 	Powers * pw, tReal * const tx, const tReal * const rx );
#endif
#if JOKER_POWER
	static void MeasureJokerPower( 		tReal2 * pw, tReal * const sx );
#endif
#if SUBTRACT_DC_OFFSET
#	if TMP_TEST
		static void CalcMean( Means * mean,  tReal * sTx,  tReal * sRx );
#	else
		static void CalcMean( Means * mean, const tReal * sTx, const tReal * sRx );
#	endif
	static void SubtractMean_MeasurePower( 	const 	Means * mean, Powers * pw,  tReal * sTx,  tReal * sRx );
#endif
#if TEST_WNLMS
	static tReal2 	MeasurePowerWNLMS( 		const tReal * x );
#endif
static tReal2 	SubtractEcho( 				const ECVARS * p, tReal * ex, const tReal * const rx, const tReal * pCalcEcho );
static tReal2 	DoNotSubtractEcho( 			tReal * ex, const tReal * const rx );
#if USE_WNLMS_RESULT
	static void 	CopyExSamplesToDst_WNLMS( 	const ECVARS * p, const tReal * const ex, tReal b16kHz, unsigned int len, tSample *dst1, tSample *dst2, int dst_incr );
#else
	static void 	CopyExSamplesToDst( 		const ECVARS * p, const tReal * const ex, tReal b16kHz, unsigned int len, tSample *dst1, tSample *dst2, int dst_incr );
#endif
static void		WD_WatchdogBiting(			ECVARS * p );

static void 			QualityUpdate( 			SIG_QualityUpdate );
static void 			Update_bBadForTooLong( 	struct Adaptor_ * ad, const Powers * pwAct );
static void 			DecayBestQuality( 		struct StateVars_Quality_ * q );
static void 			UpdateBestQuality( 		struct Adaptor_ * ad, const Powers * pwAct );
static const Command *  QualityGetCmd( 			Adaptor * ad );
static void 			ChooseBestFilter( 		ECVARS * p, const Command * cmd );

static void PrintBuild_echok( void );


#if OUTPUT_AWK_LINE || SCHEDULED_RESET_EXPLORE_DELAY
	static tReal2 GetTime_ms( unsigned int bKanal );
#endif

#ifdef EC_ISDN

#include "revpcm.h"
#define EC_SILENCE (			tSample)	0xaa
#define EC_TOLINEAR(			sample) 	( (tReal)revPCMtab[sample] )
#define EC_TOLINEAR_WNLMS 	 	EC_TOLINEAR
#define EC_FROMLINEAR(			sample) 	( (tSample)(PCMgen(sample)) )
#define EC_FROMLINEAR_WNLMS		EC_FROMLINEAR

#else /* EC_ISDN */

#define EC_SILENCE (			tSample)0
#define LINEARSHIFT 			3
#define EC_TOLINEAR(			sample) ( (tReal)(((tReal2)(sample)+4L) >> LINEARSHIFT) )
#define EC_TOLINEAR_WNLMS(		sample) ( sample )
#define EC_FROMLINEAR(			sample) ( (tSample)((sample)<<LINEARSHIFT) )
//#define EC_FROMLINEAR_WNLMS(	sample) ( (tSample)( (sample) >> 3 ) )
#define EC_FROMLINEAR_WNLMS(	sample) ( (tSample)( (sample) ) )

#define TXETHR (80L*80L)*FLMS_BLOCK_LEN
#define RXETHR TXETHR //(20*20)*FLMS_BLOCK_LEN
/*--------------------------------------------------------------------------*\
	do only quant/dequant to simulate complete encode/decode
\*--------------------------------------------------------------------------*/
static int PCMDeQuant( int iVal )
{
	// sets all non-significant bits to zero. G.711 has only few significant bits,
	//  but other bits are generated when converting from G.711 to 16-bit linear PCM
	int sign = 0;

	if( iVal < 0 )
	{ sign = 0x80;
	  iVal = ~iVal;
	}

	     if( iVal >= 2048 ) iVal = (iVal | 0x040) & 0xffc0;
	else if( iVal >= 1024 ) iVal = (iVal | 0x020) & 0xffe0;
	else if( iVal >=  512 ) iVal = (iVal | 0x010) & 0xfff0;
	else if( iVal >=  256 ) iVal = (iVal | 0x008) & 0xfff8;
	else if( iVal >=  128 ) iVal = (iVal | 0x004) & 0xfffc;
	else if( iVal >=   64 ) iVal = (iVal | 0x002) & 0xfffe;
	else                    iVal = (iVal | 0x001);

	return sign ? -iVal : iVal;
}

#endif /* EC_ISDN */

#if !defined(__KERNEL__)
/*------------------------------------------------------------------------------*\
    maximale Eingangsamplitude +- 4096
    bufferlen 32
    filterbandbreite 15 Hz, bei 30 Hz sichere nichterkennung
\*------------------------------------------------------------------------------*/
#define THRES2100 (50*50)

static int diff_filt2100(tReal *tx,tReal *rx,tReal2 *dlayline,int incr)
{
    int i;
    int y=0;
    tReal2 *p=dlayline;
    tReal2 Sum=0,SumY=0;
    tReal In;
    tReal2 Cnt = p[4];
    tReal Flag = p[5];
    tReal2 DetOut = p[6];

    for (i=0;i<32;i++) {
        In = (*tx + (tReal2)*rx)>>1;
		tx+=incr;
		rx+=incr;
        y = (In - p[1])/8;    // Aussteuereserve für PCM Daten
        y -= (5082 * p[2] + 32005L * p[3])>>15;
    //	for(k=3;k>=1;k--) p[k] = p[k-1];
        p[3] = p[2];
        p[1] = p[0];
        p[0] = In;
        p[2] = y;
        Sum +=  (In*(tReal2)In);
        SumY += (y*(tReal2)y)/16;     // so effektiv wieder wie In normiert mit V = 2 !!!
    }


#if ORIG_FALSE_CED
{
#if TEST_CED
	int logN_lifeSign = 5;
	LIFE_SIGN( logN_lifeSign,  "false CED\n" )
#endif
}
    Sum  >>= 5;    // output normieren:
    SumY /= 24;    // Verstaerkung filter jetzt ca 2, Korrektur zu V=86
#else
{
#if TEST_CED
	int logN_lifeSign = 5;
	LIFE_SIGN( logN_lifeSign,  "corrected CED\n" )
#endif
}
    Sum  >>= 3;    // output normieren:
    SumY /= 30;    // Verstaerkung filter jetzt ca 2, Korrektur zu V=86
#endif
    SumY -= Sum;

    DetOut += SumY;
    if( (Cnt+=32) >= 512 ) {
        Cnt = 0;
        if(DetOut > 0)
        {
	       Flag = 1;
        }
        else
        {
			Flag = 0;
        }
        DetOut = 0;  // hier kleiner negativer wert als Threshold eintragen
    }

    if( Sum < (THRES2100) ) {
        Flag = 0;
    }
    p[4] = Cnt;
    p[5] = Flag;
    p[6] = DetOut;
    return Flag;
}
/*--- in millisekunden ca 250/450 msec max filterdelay experimentell ermittelt  ---*/
/*--- #define MIN_CED_SIGNAL      (2600 -250) ---*/
#define MIN_CED_SIGNAL      (1500 -250)     /*--- aufgeweicht, da sich keiner mehr an die Spec haelt !!! ---*/
#define MAX_CED_SIGNAL      (4000 + 450)
/*------------------------------------------------------------------------------*\
        32*n samples 8kHz werden erwartet
        Variablenbuffer muss 9 ints zur verfuegung stellen
        ist len > 20000 koennen CEDs verschluckt werden
\*------------------------------------------------------------------------------*/
static int IsCED (tReal *tx,tReal *rx,tReal2 *Vars,int len,int incr) {
    int Cnt = Vars[8];
    int i;
    int erg=0;

    for( i=0 ; i<(len>>5)/incr ; i++ ) {
		if( !diff_filt2100(tx,rx,Vars, incr) ) {
	    //if( Sum < (THRES2100) ) {
	    //if( DetOut < 0) {
			if((4*Cnt > MIN_CED_SIGNAL) && (4*Cnt < MAX_CED_SIGNAL)) {
				/*  in millisekunden ca 250/450 msec max filterdelay
					experimentell ermittelt
				*/
                erg = 1;
			}
            Cnt = 0;
        }
		Cnt++;	// zählt die Male, für die DetOut < 0 hintereinander nicht galt
				// Wenn dann zum ersten mal DetOut < 0 erfüllt ist, muß Cnt im Bereich sein,
				//  damit CED als detektiert angesehen wird.
		tx+=32*incr;
		rx+=32*incr;
    }

    Vars[8] = Cnt;

#if TEST_CED
    EC_DBG(( "IsCED erg %d\n", erg ));
#endif

    return erg;
}
#endif/*--- #if !defined(__KERNEL__) ---*/
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static void filldelayline(
	ECVARS *p,
	const tSample *in,
	int in_incr,
	unsigned int len
) {
    unsigned int i;
	int wi = p->DelayWrite;
	int ri = 0;

	for (i=0;i<len;i++) {
		p->delaybuf[wi++] = *GETADDR_SIGNED_EC(&in[ri]);	// Samples zur Echoquelle
		ri+=in_incr;
		if( wi >= DELAYLEN ) wi = 0;
	}
	p->DelayWrite = wi;
}
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
/* Fill delaybuffer 16kHz */
static void filldelayline16(
	ECVARS *p,
	const tSample *in1,
	const tSample *in2,
	int in_incr,
	unsigned int len
) {
    unsigned int i;
	int wi = p->DelayWrite;
	int ri = 0;

	for (i=0;i<(len);i++) {
		p->delaybuf[wi++] = *GETADDR_SIGNED_EC(&in1[ri]);
		if( wi >= DELAYLEN ) wi = 0;
		p->delaybuf[wi++] = *GETADDR_SIGNED_EC(&in2[ri]);
		ri+=in_incr;
		if( wi >= DELAYLEN ) wi = 0;
	}
	p->DelayWrite = wi;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void EC_Violation(unsigned int bKanal, unsigned int violation){
#if TEST_WNLMS
	ECVARS *		p 		= &ec[bKanal];
	p->IsViolation=1;
#endif
	UNUSED_VAR( violation );
	UNUSED_VAR( bKanal );
}


#if 0
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static void fillXDU(
	ECVARS *p,
	int in_incr,
	unsigned int len
) {
    unsigned int i;
	int wi = p->DelayWrite;
	int ri = 0;

	for (i=0;i<len;i++) {
		p->delaybuf[wi++] = EC_SILENCE;
		ri+=in_incr;
		if( wi >= DELAYLEN ) wi = 0;
	}

	p->DelayWrite = wi;
}
#endif
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
#define STARTNOISE 0

#if STARTNOISE

/* -32768 <= rand() <= 32767 */
static int rand( void ) {
	static uint32 randx = 23;
	static uint32 int32 rmul = 1664525;
	static uint32 radd = 1013904223;
	randx *= rmul;
	randx += radd;
	return (int)(randx & 0x0FFF0);
}

static void fillNoise(
	tSample *src,
	int in_incr,
	unsigned int len )
{
    unsigned int i;
	for (i=0;i<len;i++) {
		*GETADDR_SIGNED_EC(src) = rand();
		src+=in_incr;
	}
}

#endif

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static int GetFromDelayLine(tReal *out,unsigned int len,ECVARS *p) {
    unsigned int i, ri = p->DelayRead;

	if( p->bUseG711Quant & 0x2) {
		// data from ISDN source
		for (i=0;i<len;i++) {
			p->flms.x[i] = out[i]; // flms.x 50% overlap
#			if 	TEST_WNLMS
				p->TmpTxWNLMS[i]	= (tReal)PCMDeQuant(EC_TOLINEAR_WNLMS(	p->delaybuf[ri]));
#			endif
			out[i] 					= (tReal)PCMDeQuant(EC_TOLINEAR(		p->delaybuf[ri++]));
			if( ri >= DELAYLEN ) ri = 0;
		}
	}
	else {
		for (i=0;i<len;i++) {
			tReal v;
			p->flms.x[i] = out[i]; // flms.x 50% overlap
#			if 	TEST_WNLMS
			{
				tReal w 			= EC_TOLINEAR_WNLMS(	p->delaybuf[ri]);
				p->TmpTxWNLMS[i]	= EC_HARDLIMIT_WNLMS(w);
			}
#			endif
			v 						= EC_TOLINEAR(			p->delaybuf[ri++]);
			out[i] 					= EC_HARDLIMIT(v);
			if( ri >= DELAYLEN ) ri = 0;
		}
	}
	p->DelayRead = ri;
	return len;
}


static void Update_BKanal_CodecChannel( unsigned short bKanal, unsigned short codecChannel )
{
	ECVARS *p 			= &ec[bKanal];
	p->codecChannel_	= codecChannel;
	p->bKanal_			= bKanal;
	CND_AWK_LINE( p->flms.adaptor.awkLine.codecChannel	= codecChannel; );

	//PLHV( codecChannel ); pntf();
	//pnt( bKanal );
	//pntn( codecChannel );
}


void EC_TxToAnalogEx(
	unsigned int bKanal,
	const tSample *src1,	// Samples des Signals zur Echoquelle
	const tSample *src2,
	int src_incr,
	unsigned int len
)
{
    ECVARS *p = &ec[bKanal];

	if( p->bAsyncReset ) {
		p->bAsyncReset=0;

		PLHV( p->codecChannel_ ); pntf();
		pnts( bAsyncReset );
		pnt( bKanal );
		pntn( p->codecChannel_ );

		EC_Reset( bKanal, p->codecChannel_, p->Reset, p->flms.resetDelay, p->ResetbUseG711Quant );
	}

	/* do nothing */
	if( p->bOmitAdaptationOnCED )
	{
		return;
	}

	if( src2 && src1) // 16kHz
	{
		filldelayline16( p, src1, src2, src_incr, len);
	}
	else if( src1)
	{
		SNIFF( handleTx, src1, len, "sniff write Tx\n", SNIFF_TX, !SNIFF_TX_RX_FOR_WNLMS );

		filldelayline( p, src1, src_incr, len);	// Delay-Buffer füllen
	}


#	ifdef EC_MEASUREDELAY
		if( p->TxFirst ) {
			ecStatistic[bKanal].TxStart = clock();
			p->TxFirst = 0;
		}
#	endif

	CND_CALC_ENERGY_64_SAMPLE_BLOCKS_TX( EnInWin_Update( &p->flms.enWin, src1, len ); )
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
#if defined(EC_MEASUREDELAY) && defined(EC_STAT)

#define MAX_UNSIGNED_INT ((unsigned int)-1)

static void EC_MeasureDelay( ECVARS *p, ECHO_STATISTIC *s )
{
	int delay = 0;

	p->RxStart = clock();
	if( p->RxStart < p->TxStart )
		delay = MAX_UNSIGNED_INT - p->TxStart + p->RxStart +1;
	else
		delay = p->RxStart - p->TxStart;

	s->DelaySamples += FLMS_BLOCK_LEN - (delay<<3);
	//EC_DBG("LINE_HEAD] Delay chan=%d is %d ms [%d samples] [r%d,t%d]\n",
	//	bKanal, delay, s->DelaySamples, p->RxBlockCnt, p->TxBlockCnt
	//);
}
#endif

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
#ifdef WIN32
extern FILE *fpxls;
#endif

#define HYBRIDSHIFT 8

#ifdef NLP
/* linear fade 0db to -24db*/
#if !defined(__TMS320C55X__)
static int fade[16] = {
#else/*--- #if !defined(__TMS320C55X__) ---*/
static tReal fade[16] = {
#endif/*--- #else ---*//*--- #if !defined(__TMS320C55X__) ---*/
	32767/ 1, 32768/ 2, 32768/ 3, 32768/ 4,
	32768/ 5, 32768/ 6, 32768/ 7, 32768/ 8,
	32768/ 9, 32768/10, 32768/11, 32768/12,
	32768/13, 32768/14, 32768/15, 32768/16
};
#endif




/*--------------------------------------------------------------------------------*\
 * ret: 0 ok
 *      1 CED detected - EC off
\*--------------------------------------------------------------------------------*/
int EC_RxFromAnalogEx(
	unsigned int bKanal,
	const tSample *src1,	// Samples der Echoquelle (Telefon am Slic)
	const tSample *src2,
	int src_incr,
	tSample *dst1,
	tSample *dst2,
	int dst_incr,
	unsigned int len	// len = 128
)
{
	tReal			b16kHz					= 0;
	ECVARS *		p 						= &ec[bKanal];
	tReal *		 	rx_TmpRx				= p->TmpRx;
	tReal * const 	ex_TmpRx				= p->TmpRx;
	tReal * const 	ex_TmpRx_2nd			= p->TmpRx_2nd;
	tReal *		 	ex_TmpRx_best			= NULL;
	tReal			bReadyForCancellation	= 0;

	RegisterStep( bKanal );

	CND_CALC_ENERGY_64_SAMPLE_BLOCKS_RX( EnInWin_Update(	&p->flms.enWin, src1, len ); )

	SNIFF( handleRx, src1, len, "sniff write Rx for FLMS\n", SNIFF_RX, !SNIFF_TX_RX_FOR_WNLMS );

	CND_AWK_LINE( p->flms.adaptor.awkLine.codecChannel	= p->codecChannel_ );

    if( p->bOmitAdaptationOnCED )
    {
		return 0;
    }

	CND_EC_MEASUREDELAY( if( BIsFirst_MeasureDelay( p ) ) { return 0; } )

	if( src2 && dst2 ) // if second buffer: 16kHz --> loop count two
	{
		b16kHz	= 1;
		p->TmpRxWritePos=FLMS_BLOCK_LEN;
	}

	/* compose TmpRx from possible smaller blocks of data */
	/* conversion to linear pcm */
	bReadyForCancellation	= CopyRxSamplesFromSrc( p, rx_TmpRx, b16kHz, len, src1, src2, src_incr );


	/* if TmpRx has FLMS_BLOCK_LEN, cancel now !!! */
	if( bReadyForCancellation )
	{
		int bCEDInRxOrTx = ReadFromDelayLine( p, b16kHz );

#if JOKER_POWER
		MeasureJokerPower( &p->pw.joker0, p->TmpTx );
#endif

#if SUBTRACT_DC_OFFSET_EXPAVG

		SubtractDCOffset_Tx_ExponentialAvg( p );
		SubtractDCOffset_Rx_ExponentialAvg( p );
#endif

		if( bCEDInRxOrTx )
		{
			return 1;
		}
		else
		{
			ResetPowers( p );

#			if SUBTRACT_DC_OFFSET
				{
					Means mean;
					CalcMean( 					&mean, p->TmpTx, rx_TmpRx );
					SubtractMean_MeasurePower( 	&mean, &p->pw, p->TmpTx, rx_TmpRx );
				}
#			else
				MeasureTxRxPower( &p->pw, p->TmpTx, rx_TmpRx );
#			endif


			WNLMS_RX_FROM_ANALOG_EX( p );

			CopyTxRxPowers( &p->pwAct, &p->pw );

			Filter( p );

			QualityCheck_ChooseBestFilter( p );

			Adapt( p );

			PRINT_WNLMS_FILTER_COEFS(( p ));
		}
	}

	NLP_UpdateAmp( p );

	if( p->bActiveFilterIsBest )
	{
		ex_TmpRx_best	= ex_TmpRx_2nd;
	}
	else
	{
		ex_TmpRx_best	= ex_TmpRx;
	}

#if USE_WNLMS_RESULT
 	CopyExSamplesToDst_WNLMS( p, p->exWNLMS, 	b16kHz, len, dst1, dst1, dst_incr );
#else
 	CopyExSamplesToDst( p, ex_TmpRx_best, 		b16kHz, len, dst1, dst1, dst_incr );
#endif

	SNIFF( handleEx, dst1, len, "sniff write Ex\n", SNIFF_EX, 1 );


	SCHEDULED_RESET_FCT( p );

	WD_WatchdogBiting( p );

    return 0;
}

static void CopyTxRxPowers( Powers * dst, const Powers * src )
{
	dst->tx			= src->tx;
	dst->rx			= src->rx;
}

static void ResetPowers( ECVARS * p )
{
	memset( &p->pw, 	0, sizeof( &p->pw ) );
	memset( &p->pwAct, 	0, sizeof( &p->pwAct ) );
}

static int ReadFromDelayLine( ECVARS * p, tReal b16kHz )
{
	INT_ECHO_FLMS * flms		= &p->flms;

	p->TmpTx = flms->x + FLMS_BLOCK_LEN;

	GetFromDelayLine( p->TmpTx, FLMS_BLOCK_LEN, p );	// Samples zur Echoquelle werden in TmpTx geschrieben

#if !defined(__KERNEL__)
    if( !b16kHz && IsCED(p->TmpTx, p->TmpRx,p->CED_Vars,FLMS_BLOCK_LEN, 1))
    {
        PLHV( p->codecChannel_ ); EC_DBG(("CED detected\n"));
        p->bOmitAdaptationOnCED	= 1;
        return 1;
    }
#endif/*--- #if !defined(__KERNEL__) ---*/
	return 0;
}


#if SUBTRACT_DC_OFFSET_EXPAVG
	static void SubtractDCOffset_Tx_ExponentialAvg( ECVARS * p )
	{
		SubtractDCOffset_ExponentialAvg( p->TmpTx, FLMS_BLOCK_LEN, &p->dcOffset_Tx );
	}

	static void SubtractDCOffset_Rx_ExponentialAvg( ECVARS * p )
	{
		SubtractDCOffset_ExponentialAvg( p->TmpRx, FLMS_BLOCK_LEN, &p->dcOffset_Rx );
	}

	static void SubtractDCOffset_ExponentialAvg( tReal * x, int len, tReal * pDcOffset )
	{
		int	 		i;
		const int 	k	= 4;
		tReal		d	= *pDcOffset;
		tReal 		s;					// sample before subtracting the DC offset
		tReal 		y;					// sample after subtracting the DC offset

		for( i = 0; i < FLMS_BLOCK_LEN; i++ )
		{
			s		= x[i];
			d		= d - ( d >> k ) + ( s >> k );	// d * ( 1 - 2**-k ) + s * 2**-k
			y		= s - d;
			x[i]	= y;
		}

		*pDcOffset	= d;
	}
#endif

static void Filter( ECVARS * p )
{
	INT_ECHO_FLMS * flms					= &p->flms;
	Powers * 		pw						= &p->pw;
	Powers * 		pwAct					= &p->pwAct;
	tReal * 		pCalcEcho				= NULL;
	const int		bActiveFilter			= 1;
	const int		bExperimentalFilter		= 0;
	tReal *		 	rx_TmpRx				= p->TmpRx;
	tReal * const 	ex_TmpRx				= p->TmpRx;
	tReal * const 	ex_TmpRx_2nd			= p->TmpRx_2nd;
	const tReal 	Ha						= 2;		 /* Hybrid and EC Attenuation */
	int				bECMute;

	TxFFT( flms ); // write to X

	CND_MUTE_EC_ON_DIALTONE( DetectDialTone( p ); )

#if MUTE_EC_DURING_DIALTONE
	bECMute = p->flms.dialToneDetection.bECMute;
	#error
#else
	bECMute = 0;
#endif

	if( bECMute )
	{
		//EC_DBG(( "DoNotSubtractEcho\n" ));
		pwAct->ex	= DoNotSubtractEcho( ex_TmpRx_2nd, 	rx_TmpRx );
		pw->ex		= DoNotSubtractEcho( ex_TmpRx, 		rx_TmpRx );
	}
	else
	{
		// active filter _______________________________________________________________________
		pCalcEcho 	= FLMS_Filter( flms, bActiveFilter );
		pwAct->ex	= SubtractEcho( p, ex_TmpRx_2nd, rx_TmpRx, pCalcEcho );

		// experimental filter __________________________________________________________________
		pCalcEcho 	= FLMS_Filter( flms, bExperimentalFilter );
		pw->ex		= SubtractEcho( p, ex_TmpRx, rx_TmpRx, pCalcEcho );	// ex_TmpRx = rx_TmpRx
		rx_TmpRx	= NULL;  // the rx data is overwritten by SubtractEcho
	}

   	CND_NLP( NonLinearProcess( p, pwAct, Ha ); )
	CND_NLP( NLP_OnDialtone( p, pw->tx ); )		/*--- Dialtone erkannt: NLP sofort aus sonst werden DTMF's zu stark gedaempft ---*/
}


static void QualityCheck_ChooseBestFilter( ECVARS * p )
{
	Adaptor * 		ad		= &p->flms.adaptor;
	const Command * cmd		= NULL;

	//CND_AWK_LINE( AwkLine *	awkLine	= &ad->awkLine; )

	QualityUpdate( ad, &p->pw, &p->pwAct );

	cmd	= QualityGetCmd( ad );

	AWK_SET( p, cmd );

	if( cmd )
	{
		ChooseBestFilter( p, cmd );
	}
	else
	{
//#		if defined(__TMS320C55X__)
//			EC_DBG(("C55 "));
//#		else
//			EC_DBG(("MIPS "));
//#		endif
//		EC_DBG(("error null pointer\n"));
		//CND_SEARCH_CMD_NULL_POINTER( pntn( lastQualityID ); )
	}
}


#if OUTPUT_AWK_LINE
	static void AwkSet( ECVARS * p, const Command * cmd )
	{
		INT_ECHO_FLMS * 			flms	= &p->flms;
		Adaptor * 					ad		= &flms->adaptor;
		AwkLine * 					a		= &ad->awkLine;
		const StateVars_Power * 	sp		= GetStateVarsPower_Const( ad );
		const tReal 				Ha		= 2;		 /* Hybrid and EC Attenuation */

		a->cmdID 					= cmd->id;
		a->cntCall					= flms->cntCall;
		a->t_ms						= GetTime_ms( p->bKanal_ );
		a->txPw						= p->pw.tx;
#if JOKER_POWER
		a->powerJoker				= p->pw.joker0;
#endif
#if EXPLORE_DC_OFFSET
		a->txPwWithDCOfs			= p->pw.txWithDCOfs;
		a->rxPwWithDCOfs			= p->pw.rxWithDCOfs;
#endif
		a->TxPowerThreshold			= adaptorConsts.txPowerThresh;
		a->bRxPowerThreshold		= p->pw.rx/Ha;
		a->rxPwThresAvg				= sp->rxPwAvg/Ha;
		a->nTxPwHi					= sp->nTxPwHi;
		a->rxPw						= p->pw.rx;
		a->exPw						= p->pw.ex;
		a->exPwAct					= p->pwAct.ex;
		a->exPwAct					= p->pwAct.ex;
#if TEST_WNLMS
			a->exPwWNLMS			= &p->pw.exWNLMS;
#endif
		a->exPwBest					= ad->stateVarsQuality.pwBest.ex;
		a->rxPwBest					= ad->stateVarsQuality.pwBest.rx;
		CND_MUTE_EC_ON_DIALTONE( a->bDialTone	= flms->dialToneDetection.bDialTone );
		CND_MUTE_EC_ON_DIALTONE( a->nDialTones	= flms->dialToneDetection.nDialTones; )
		CND_MUTE_EC_ON_DIALTONE( a->nConseqNoLongDialTones	= flms->dialToneDetection.nConseqNoLongDialTones; )
		CND_MUTE_EC_ON_DIALTONE( a->nECMute		= flms->dialToneDetection.nECMute; )
		CND_MUTE_EC_ON_DIALTONE( a->bECMute		= flms->dialToneDetection.bECMute; )
		CND_MUTE_EC_ON_DIALTONE( a->stateID		= flms->dialToneDetection.stateID; )
		a->nConseqPositiveERL		= flms->adaptor.stateVarsQuality.nConseqPositiveERL;
		CND_SCHEDULED_RESET_EXPLORE_DELAY( a->resetDelay = flms->resetDelay; )
	}
#endif

static int Adapt( ECVARS * p )
{
	INT_ECHO_FLMS * flms					= &p->flms;
	Adaptor * 		ad						= &flms->adaptor;
	tReal * const 	ex_TmpRx				= p->TmpRx;
	tReal			bAdapt					= 0;
	int				bECMute;

	// adaptor state machine __________________________________________________________________
	AdSM_AcceptPowers( ad, &p->pw, p->bUseG711Quant );


#if MUTE_EC_DURING_DIALTONE
	bECMute = p->flms.dialToneDetection.bECMute;
#else	
	bECMute = 0;
#endif

	if( bECMute )
	{
		PRINT_ACTIVE_FILTER_COEFS(( p ));
	}
	else
	{
		bAdapt = AdSM_BRunFLMSAdaptor( ad ); // für IGNORE_STATE_MACHINE dies durch AdSM_BTxPowerHi( pw->tx, pw->rx ) ersetzen

		if( bAdapt )
		{
			FLMS_Adaptor( ex_TmpRx, p );
		}
		else
		{
			PRINT_ACTIVE_FILTER_COEFS(( p ));
		}
	}

	AWK_SET_PRINT( p, bAdapt );

    return 0;
}


#if SCHEDULED_RESET_EXPLORE_DELAY
//static void ScheduledReset( unsigned int bKanal, unsigned short codecChannel )
static void ScheduledReset( ECVARS * p )
{
	unsigned int 	bKanal 			= p->bKanal_;
	unsigned short 	codecChannel	= p->codecChannel_;
	short			delay			= p->flms.resetDelay;
	short			delayMax		= 128;
	short			delayStep		= 16;
	tReal2			t_ms						= GetTime_ms( bKanal );
	tReal2			log2_timeBetweenResets_s	= 3;
	tReal2			t1_ms						= t_ms & ( ( 1 << ( 10 + log2_timeBetweenResets_s ) ) - 1 );

#if OUTPUT_FOR_ONE_CODECCHAN_ONLY
		if( IsNotDesiredCodecChannel( p->codecChannel_ ) )
		{
			return;
		}
#endif

	if( !t1_ms )
	{
		RequestReset( bKanal, rst_complete );
		delay				+= delayStep;
		p->flms.resetDelay 	= delay > delayMax ? 0 : delay;

		PLHV( codecChannel ); pntf();
		pnt( p->flms.resetDelay );
		pnt( codecChannel );
		pntn( bKanal );
	}
}
#endif


#if DUBIOUS_SECURITY_RESET
static void WD_RegisterReset( ECVARS * p )
{
	WatchDog *	wd	= &p->flms.watchDog;

	wd->cntSecurityReset++;

	if( wd->cntSecurityReset == adaptorConsts.nCallsBeforeSecurityReset )
	{
#if defined(__TMS320C55X__)
		EC_DBG((" cntSecRst %d, nCalls %d\n", wd->cntSecurityReset, adaptorConsts.nCallsBeforeSecurityReset  ));
#else
		EC_DBG((" wd->cntSecurityReset %d, adaptorConsts.nCallsBeforeSecurityReset %d\n", wd->cntSecurityReset, adaptorConsts.nCallsBeforeSecurityReset  ));
#endif
		WD_PublishEventToWatchdog( wd, &Ev_SecurityReset );
		wd->cntSecurityReset = 0;
	}
}
#endif



static void RegisterStep( unsigned int bKanal )
{
	const tReal2 timePerStep_ms	= 8;
	INT_ECHO_FLMS * flms = &ec[bKanal].flms;
	flms->stepCnt++;
	flms->stepCntCall++;
	flms->t_ms		= flms->stepCnt * timePerStep_ms;
	flms->tCall_ms	= flms->stepCntCall * timePerStep_ms;
}


#if OUTPUT_AWK_LINE || SCHEDULED_RESET_EXPLORE_DELAY
	static tReal2 GetTime_ms( unsigned int bKanal )
	{
		return	ec[bKanal].flms.t_ms;
	}
#endif


/*--------------------------------------------------------------------------*\
	Reset=0 : Reset ohne neue koeffizienten
	Reset=1 : Reset mit komplett neuem Training
	Reset=2 : nur Delaybuffer initialisieren (z.B. XDUs),
	          CED status bleibt erhalten !

    bUseG711Quant=0 : SLIC/ISDN
    bUseG711Quant=1 : POTS

    verodert: bUseG711Quant=2: G711-Quelle (ISDN bzw. Loesungen mit G711 Daten)

\*--------------------------------------------------------------------------*/
void EC_AsyncReset(
	unsigned int bKanal,
	unsigned short codecChannel,
	unsigned int Reset,
	int Delay,
	unsigned int bUseG711Quant
)
{
    ECVARS *p = &ec[bKanal];
    //PLHV( codecChannel ); pntn( Delay );

	p->flms.cntCall++;
	p->flms.stepCntCall	= 0;

	//EC_DBG( ( "EC_AsyncReset()\n" ) );
	//PLHV( codecChannel ); pntf();
	//pnt( bKanal );
	//pntn( codecChannel );

	Update_BKanal_CodecChannel( bKanal, codecChannel );
	p->Reset 				= Reset;
	p->flms.resetDelay 		= Delay;
	p->ResetbUseG711Quant 	= bUseG711Quant;
	p->bAsyncReset 			= 1;

	CND_MUTE_EC_ON_DIALTONE( DialToneDetection_Init( &p->flms.dialToneDetection ) );
}

static void RequestReset( unsigned int bKanal, unsigned int Reset )
{
    ECVARS *p = &ec[bKanal];

	p->Reset 				= Reset;
	p->bAsyncReset 			= 1;
}


int EC_Init( void )
{
	int nInitializedECs = EC_InitAllInstances_FLMS();
	//aLawPlayground();
	return nInitializedECs;
}

static int EC_InitAllInstances_FLMS( void )
{
	int 					nInitializedECs 			= 0;
    unsigned short 			bKanal;
    int						bInitialized;
    const int				preliminaryDelay			= 0;
	const unsigned int 		preliminaryBUseG711Quant	= 0;

    for( bKanal = 0; bKanal < NUM_EC_INSTANCES; bKanal++ )
    {
		bInitialized = EC_InitOneInstance_FLMS( bKanal );
		if( bInitialized )
		{
			EC_Reset( bKanal, CODEC_CHANNEL_NOT_YET_DEFINED, preliminaryDelay, rst_complete, preliminaryBUseG711Quant );
		}
		nInitializedECs += bInitialized;
    }
	return nInitializedECs;
}

int EC_InitOneInstance_FLMS( unsigned short bKanal )
{
	ECVARS *		p 		= &ec[bKanal];

#if ERRSTAB_4BYTE_ALIGNED
	tReal *			y_tReal	= (tReal *)Get_y();
#else
	tReal *			y_tReal	= Get_y();
#endif
	//EC_DBG(("EC_InitOneInstance_FLMS()\n") );
	EC_DBG_SHORT( ("EC_IO()\n"), ("EC_InitOneInstance_FLMS()\n" ) );

	p->bKanal_			= bKanal;


	memset( y_tReal, 0, sizeof( y_tReal ) );
	//PLHV( CODEC_CHANNEL_NOT_YET_DEFINED ); EC_DBG((" EC_InitOneInstance_FLMS() bKanal %d\n", bKanal ));

	if( bKanal >= MAX_B_CHANNELS )
	{
		EC_DBG_SHORT( ("er0\n"), ("[ECHO][ERR] EC_InitOneInstance_FLMS(): too many channels\n") );
		return 0;
	}

	Update_BKanal_CodecChannel( bKanal, CODEC_CHANNEL_NOT_YET_DEFINED );

	p->bUseG711Quant = 0;

	{
		INT_ECHO_FLMS *	flms = &p->flms;

		WD_Init( flms );
		AdSM_InitAdaptor( &flms->adaptor, &flms->callBack );
		CallBack_Init( flms );
	}

	{
		INT_ECHO_FLMS *	flms					= &p->flms;
		const int		bResetCoefs				= 1;
		Adaptor *		ad						= &flms->adaptor;

		PrintBuild_echok();
	 	ResetECVARS_but_not_FLMS( 	p );
		ResetDelayBuffer( 			p, p->flms.resetDelay );
		ResetRest( 					p );
		FLMS_Reset( 				flms, bResetCoefs ) ;
		AdSM_InitAdaptor(			ad, &flms->callBack );
		flms->cntCall	= -1;
	}

#if TEST_WNLMS
	WNLMS_Init( &p->wnlms,  RST_COMPLETE);
#endif
	//return NUM_EC_INSTANCES;
	return 1;
}

void EC_Reset(
	unsigned int 	bKanal,
	unsigned short 	codecChannel,
	unsigned int 	rstMode,
	int 			Delay,
	unsigned int 	bUseG711Quant
)
{
	ECVARS *		p 			= &ec[bKanal];
	INT_ECHO_FLMS *	flms		= &p->flms;
	Adaptor *		ad			= &flms->adaptor;
	int				bResetCoefs;
	int				bResetAdaptorACState;

#ifndef NDEBUG
#	if TEST_WNLMS
		const char * whichEC	= ", WNLMS";
#	else
		const char * whichEC	= ", FLMS";
#	endif
#endif
	PLHV( codecChannel ); EC_DBG((" EC_Reset() bKanal %d codecCh %d rstMode %d Delay %d %s\n", bKanal, codecChannel, rstMode, Delay, whichEC ));

	p->bUseG711Quant = bUseG711Quant;

	if( bKanal >= MAX_B_CHANNELS ) {
	
		EC_DBG_SHORT( ("er1\n"), ("EC_Reset: too many channels\n") );
		return;
	}
	if( Delay>=DELAYLEN ) {
		//EC_DBG(("EC_Reset: delay %d > max %d\n",Delay,DELAYLEN));
		Delay=DELAYLEN;
	}

	CND_CALC_ENERGY_64_SAMPLE_BLOCKS( EnInWin_Reset( &flms->enWin ) );

	switch( rstMode )
	{
		case rst_keepCoefs:
			ResetECVARS_but_not_FLMS(	p );
			ResetDelayBuffer( 			p, Delay );
			ResetRest( 					p );
			bResetCoefs				= 0;
			FLMS_Reset(					flms, bResetCoefs ) ;
			bResetAdaptorACState	= 0;
			AdSM_ResetAdaptor( 			ad, bResetAdaptorACState );
			WD_REGISTER_RESET( 			p );
			break;

		case rst_complete:
		//memset( p, 0, sizeof( *p ) );
#if			BRUTAL_RESET
			EC_InitOneInstance_FLMS( bKanal );
#else
			//EC_DBG(("EC_Reset() rst_complete\n"));

			PrintBuild_echok();
			ResetECVARS_but_not_FLMS( 	p );
			ResetDelayBuffer( 			p, Delay );
			ResetRest( 					p );
			bResetCoefs				= 1;
			FLMS_Reset( 				flms, bResetCoefs ) ;
			bResetAdaptorACState	= 1;
			AdSM_ResetAdaptor( 			ad, bResetAdaptorACState );
			//WD_Init(					flms );
			Update_BKanal_CodecChannel( bKanal, codecChannel );
			WD_REGISTER_RESET( 			p );


#endif
			break;

		case rst_delayBufferOnly:
			ResetDelayBuffer( 			p, Delay );
			break;

		case rst_coefsOnly:
			FLMS_ResetCoefs( flms );
			bResetAdaptorACState	= 1;
			AdSM_ResetAdaptor( 			ad, bResetAdaptorACState );
			break;

		default:
			EC_DBG_SHORT( ("ivrst\n"), ("EC_Reset() error: invalid rstMode value\n") );
			break;
	}

	Update_BKanal_CodecChannel( bKanal, codecChannel );

#if TEST_WNLMS
	WNLMS_Init( &p->wnlms,rstMode );  // current only keepcoeffs supported, else reset all
#endif

	CND_EXPLORE_ENDIANESS( ExploreEndianess_Init( p ) );
}

static void ResetECVARS_but_not_FLMS( ECVARS *p )
{
	memset(p, 0 , sizeof(ECVARS)-sizeof(INT_ECHO_FLMS));
}

static void ResetDelayBuffer( ECVARS *p, int Delay )
{
	int i;
	if( p->bUseG711Quant & 0x2 ) {
		for( i=0 ; i<DELAYLEN ; i++ ) p->delaybuf[i]=(tReal)PCMDeQuant(EC_SILENCE);
	}
	else {
		for( i=0 ; i<DELAYLEN ; i++ ) p->delaybuf[i]=EC_SILENCE;
	}
#	ifdef EC_MEASUREDELAY
	{
		ECHO_STATISTIC *s = &ecStatistic[p->flms.bKanal];
		s->DelaySamples = 0;
	}
#	endif/*--- #ifdef EC_MEASUREDELAY ---*/

	p->DelayRead  				= 0;
	p->DelayWrite 				= Delay;

	CND_EC_MEASUREDELAY ( p->TxFirst = 1; )
	CND_EC_MEASUREDELAY ( p->RxFirst = 1; )

	p->TmpRxWritePos 			= 0;
}

static void ResetRest( ECVARS *p )
{
    p->bOmitAdaptationOnCED 	= 0;
	p->NLPshift 				= 0;
}


#if defined(__KERNEL__) && MIPS_OUTPUT_FILTER_COEFS_C55
static void PrintBlockHeader( unsigned short bKanal, const unsigned char * codecChannelName, tReal2 t_ms )
{
		PrintEchoChannelInfo_Coefs( codecChannelName );
		UNUSED_VAR( bKanal);
		EC_DBG(("_bKanal%d_cnt%d\n", bKanal, t_ms ));
}

#endif //defined(__KERNEL__)


static void PrintBuild_echok( void )
{
	//PLH EC_DBG(("Build: %s, %s, %s \n", __FILE__, __DATE__, __TIME__));
}

#if defined(__KERNEL__) && MIPS_OUTPUT_FILTER_COEFS_C55
/*--------------------------------------------------------------------------------*\
 * Achtung! Strukturen muessen natuerlich identisch sein!
 * Beachte int auf C55 entspricht short und char entspricht short!
\*--------------------------------------------------------------------------------*/
void PrintFilterCoefs_C55(	unsigned int codecChannel, unsigned short * pEC_DSP_src_us, unsigned int size_in_short, unsigned short bDSPIsC55, unsigned short bDSPIsBigEndian )
{
	unsigned short *		pEC_DSP_dst_us		= (unsigned short *)&ec_DSP_dst;
    ECVARS *				pEC_DSP_dst 		= &ec_DSP_dst;
    INT_ECHO_FLMS *			flms 				= &pEC_DSP_dst->flms;
    unsigned int 			i;
	tReal *					w 					= errs_C55;
	COMPLEX *				tt 					= (COMPLEX*)w;
	const unsigned char ** 	codecChannelNames	= NULL;
	const unsigned char * 	codecChannelName	= NULL;
	tReal2 					t_ms;
	unsigned short			bKanal;

	short sizeOnDSP 	= size_in_short * sizeof(short);
	short sizeOnHost 	= sizeof(ec_DSP_dst);

	if(  sizeOnDSP !=  sizeOnHost )
    {
		printk( "PrintFilterCoefs_C55() error, size mismatch: sizeOnDSP %d sizeOnHost %d\n", sizeOnDSP, sizeOnHost );
		return;
    }

	for(i = 0; i < size_in_short; i++)
	{
		// correct strange reordering by C55
		pEC_DSP_dst_us[i]	= pEC_DSP_src_us[i ^ bDSPIsC55];
	}

    if(  bDSPIsC55)
    {
		codecChannelNames	= CodecChannelNames_C55;
	}
	else
	{
		codecChannelNames	= CodecChannelNames_VPE;
    }

	codecChannelName	= codecChannelNames[codecChannel];

    /*--- ab hier Instanz in ec_DSP_dst uebertragen: auswerten ---*/
    bKanal	= ec_DSP_dst.bKanal_;
	t_ms	= NeutralizeEndianess( &ec_DSP_dst.flms.t_ms, bDSPIsC55, bDSPIsBigEndian );

	PrintBlockHeader( bKanal, codecChannelName, t_ms );

	for(i=0;i<FLMS_BLOCK_LEN;i++) {
		tt[i].re = flms->W[i].re;
		tt[i].im = flms->W[i].im;
	}

	PrintECCoefs_FLMS( tt, pEC_DSP_dst, codecChannelName );
}
#endif


static void WD_WatchdogBiting( ECVARS * p )
{
	WatchDog *		wd		= &p->flms.watchDog;
	const Event *	ev		= wd->event;
	short			id;
	unsigned int 	rstMode;

	if( ev )
	{
		id			= ev->id;
#ifdef C55_OR_VPE
		EC_DBG(("C55 WD %s\n", ev->name ));
#else
		EC_DBG(("MIPS WD_WatchdogBiting() :name %s id %d\n", ev->name, ev->id ));
#endif
		wd->event	= NULL;
	}
	else
	{
		return;
	}

	switch( id )
	{
		case WATCHDOG_SECURITY_RESET:
		case WATCHDOG_BAD_ADAPTATION:
			PLHV( p->codecChannel_ );
			EC_DBG_SHORT( ("WD rstc\n"), ("Watchdog rst_complete\n") );
			rstMode	= rst_complete;
			break;

		case WATCHDOG_DOUBLETALK_TIMEOUT:
			PLHV( p->codecChannel_ );
			EC_DBG_SHORT( ("WD rstcn\n"), ("Watchdog rst_coefsOnly\n") );
			rstMode	= rst_coefsOnly;
			break;
		default:
			INVALID_EVENT( "wDBt" );
			return;
	}

	RequestReset( p->bKanal_, rstMode );
}



#if defined(EC_MEASUREDELAY) && defined(EC_STAT)
	static short BIsFirst_MeasureDelay( ECVARS * p )
	{
		/* Messung von Tx/Rx Delay */
		if( p->RxFirst )
		{
			/* wenn noch kein Tx, dann nichts zu canceln */
			if( p->TxFirst )
			{
				return 1;
			}
			p->RxFirst = 0;
	#		ifdef EC_MEASUREDELAY
				EC_MeasureDelay(p, &ecStatistic[bKanal]);
				if( s->DelaySamples>0 ) p->DelayRead = DELAYLEN - s->DelaySamples;
	#		endif
		}
		return 0;
	}
#endif



static tReal CopyRxSamplesFromSrc( ECVARS * p, tReal * const rx, tReal b16kHz, unsigned int len, const tSample *src1, const tSample *src2, int src_incr )
{
	int 	ri 	= 0;
	unsigned int 	i;
	tReal 	bReadyForCancellation;

	if( b16kHz )
	{
		for(i=0;i<(len<<1);i++)
		{
			tReal v = EC_TOLINEAR(*GETADDR_SIGNED_EC(&src1[ri]));
			rx[i] 	= EC_HARDLIMIT(v);
			i++;
			v 		= EC_TOLINEAR(*GETADDR_SIGNED_EC(&src2[ri]));
			rx[i] 	= EC_HARDLIMIT(v);
			ri+=src_incr;
		}
#		if 	TEST_WNLMS
			EC_DBG( ( "Error: Hier fehlt der 16kHz-Fall\n" ) );
			EC_ASSERT( 0 );
#		endif
	}
	else
	{
		for(i=0;i<len;i++)
		{	// len = 128
			tReal v 				= EC_TOLINEAR(			*GETADDR_SIGNED_EC(&src1[ri]));
			rx[p->TmpRxWritePos+i] 	= EC_HARDLIMIT(v);	// 128 Samples von der Echoquelle
#			if 	TEST_WNLMS
				{
					tReal 	w 		= EC_TOLINEAR_WNLMS(	*GETADDR_SIGNED_EC(&src1[ri]));
					tReal * rxWNLMS	= p->TmpRxWNLMS;

					rxWNLMS[p->TmpRxWritePos+i] = EC_HARDLIMIT_WNLMS(w);
				}
#			endif
			ri+=src_incr;
		}
	}

	p->TmpRxWritePos+=len;

	if( p->TmpRxWritePos>=FLMS_BLOCK_LEN )
	{
		p->TmpRxWritePos		= 0;
		bReadyForCancellation	= 1;
	}
	else
	{
		bReadyForCancellation	= 0;
	}

	return bReadyForCancellation;
}


#if SUBTRACT_DC_OFFSET
#	if TMP_TEST
		static void CalcMean( Means * mean,  tReal * sTx,  tReal * sRx )
#	else
		static void CalcMean( Means * mean, const tReal * sTx, const tReal * sRx )
#	endif
	{
		int i;
		tReal2 	sTxMean;
		tReal2 	sRxMean;
		tReal2 	sumTx			= 0;
		tReal2 	sumRx			= 0;

		int				log2_len	= LOG2_FLMS_BLOCK_LEN;
		int				len			= 1 << log2_len;
		const tReal2	shiftCorr	= 1 << ( log2_len - 1 );	// add 0.5 which will be shifted away to avoid rounding bias

		// sum of all samples
		for( i = 0; i < len; i++ )
		{
#if TMP_TEST
			sTx[i] = 2000;
			sRx[i] = 2000;
#endif
			sumTx	+= (tReal2)sTx[i];
			sumRx	+= (tReal2)sRx[i];
		}

		sTxMean	= ( sumTx + shiftCorr ) >> log2_len;
		sRxMean	= ( sumRx + shiftCorr ) >> log2_len;

		mean->sTxMean	= sTxMean;
		mean->sRxMean	= sRxMean;
	}
#endif



#if JOKER_POWER
	static void MeasureJokerPower( tReal2 * pw, tReal * const sx )
	{
		int i;
		tReal2 sxPw	= 0;

		for( i = 0; i < FLMS_BLOCK_LEN; i++ )
		{
			tReal t = sx[i];
			sxPw += (t*(tReal2)t);		// Energie von der Echoquelle
		}

		*pw	= sxPw;
	}
#endif


#if SUBTRACT_DC_OFFSET
	static void SubtractMean_MeasurePower( const Means * mean, Powers * pw,  tReal * sTx,  tReal * sRx )
	{
		int i;

#		if EXPLORE_DC_OFFSET
			tReal2 rxPwO	= 0;	// power of original uncorrected signal
			tReal2 txPwO	= 0;	// power of original uncorrected signal
#		endif

		tReal2	rxPw		= 0;
		tReal2 	txPw		= 0;
		tReal	sTxMean		= mean->sTxMean;
		tReal	sRxMean		= mean->sRxMean;

		for(i=0;i<FLMS_BLOCK_LEN;i++)
		{
			tReal sTxO = sTx[i];	// original samples
			tReal sRxO = sRx[i];	// original samples

			tReal sTxC = sTxO - sTxMean;		// corrected sample
			tReal sRxC = sRxO - sRxMean;		// corrected sample

#			if EXPLORE_DC_OFFSET
				rxPwO += (sRxO*(tReal2)sRxO);		// Energie von der Echoquelle
				txPwO += (sTxO*(tReal2)sTxO);		// Energie zur Echoquelle
#			endif

			rxPw += (sRxC*(tReal2)sRxC);		// Energie von der Echoquelle
			txPw += (sTxC*(tReal2)sTxC);		// Energie zur Echoquelle

			sTx[i]	= sTxC;
			sRx[i]	= sRxC;
		}

#		if EXPLORE_DC_OFFSET
			pw->rxWithDCOfs	= rxPwO;
			pw->txWithDCOfs	= txPwO;
#		endif

		pw->rx	= rxPw;
		pw->tx	= txPw;
	}
#endif


#if !SUBTRACT_DC_OFFSET
	static void MeasureTxRxPower( Powers * pw, tReal * const tx, const tReal * const rx )
	{
		int i;
		tReal2 rxPw	= 0;
		tReal2 txPw	= 0;

		for(i=0;i<FLMS_BLOCK_LEN;i++)
		{
			tReal stx = tx[i];
			tReal srx = rx[i];
			//EC_DBG(("0x%08x ", stx ));
			//EC_DBG(("%d ", stx ));
			//EC_DBG(("%d ", srx ));

			rxPw += (srx*(tReal2)srx);		// Energie von der Echoquelle
			txPw += (stx*(tReal2)stx);		// Energie zur Echoquelle
		}
		pw->rx	= rxPw;
		pw->tx	= txPw;
	}
#endif


static tReal2 DoNotSubtractEcho( tReal * ex, const tReal * const rx )
{
	int 	i;
	tReal2 	exPw	= 0;
	tReal	v;

	for(i=0;i<FLMS_BLOCK_LEN;i++)
	{		// 128
		v 		= (tReal)EC_HARDLIMIT( rx[i] );	// korrigiertes Signal von Echoquelle
		exPw 	+= v * (tReal2)v;
		ex[i] 	= v;				// korrigiertes Signal von Echoquelle
	}
	return exPw;
}


static tReal2 SubtractEcho( const ECVARS * p, tReal * ex, const tReal * const rx, const tReal * pCalcEcho )
{
	int 	i;
	tReal2 	diff;
	tReal2 	exPw	= 0;
	tReal	v;

	for(i=0;i<FLMS_BLOCK_LEN;i++)
	{		// 128
#		if ENHANCE_ECHO
			diff = rx[i] + 10 * (tReal2)pCalcEcho[i];
#		else
#			if RUN_EC_BUT_DONT_CANCEL
				diff = rx[i];
#			else
				diff = rx[i] - (tReal2)pCalcEcho[i];	// Samples von Echoquelle minus Korrekturterm, Zeitbereich
#			endif
#		endif

#		if SET_OUTPUT_SIGNAL_TO_ZERO
			v		= 0;
#		else
			v 		= (tReal)EC_HARDLIMIT(diff);	// korrigiertes Signal von Echoquelle
#		endif
		exPw 	+= v * (tReal2)v;
		ex[i] 	= v;				// korrigiertes Signal von Echoquelle
	}
	return exPw;
}


#if !USE_WNLMS_RESULT
static void CopyExSamplesToDst( const ECVARS * p, const tReal * const ex, tReal b16kHz,
		 						unsigned int len, tSample *dst1, tSample *dst2, int dst_incr )
{
	int 	wi	= 0;
	unsigned int		i;
	tSample v;
	if( b16kHz ) {
		for(i=0;i<(len<<1);i++) {
			v = (tSample)( ( ( ex[i]*p->amp ) + SHIFT15_CORR )>> 15);
			i++;
			*GETADDR_SIGNED_EC(&dst1[wi]) = EC_FROMLINEAR( v );
			v = (tSample)((ex[i]*p->amp)>>15);
			*GETADDR_SIGNED_EC(&dst2[wi]) = EC_FROMLINEAR( v );
			wi+=dst_incr;
		}
	}
	else {
		for(i=0;i<len;i++) {	// 128
			// last use of TmpRx
			v = (tSample)( ( (ex[p->TmpRxWritePos+i]*(tReal2)p->amp) + SHIFT15_CORR ) >>15);
			*GETADDR_SIGNED_EC(&dst1[wi]) = EC_FROMLINEAR( v );
			wi+=dst_incr;
		}
	}
}
#endif

#if USE_WNLMS_RESULT
static void CopyExSamplesToDst_WNLMS( const ECVARS * p, const tReal * const ex, tReal b16kHz,
		 						unsigned int len, tSample *dst1, tSample *dst2, int dst_incr )
{
	int 	wi	= 0;
	int		i;
	tSample v;
	if( b16kHz ) {
		for(i=0;i<(len<<1);i++) {
			v = (tSample)( ( ( ex[i]*p->amp ) + SHIFT15_CORR )>> 15);
			i++;
			*GETADDR_SIGNED_EC(&dst1[wi]) = EC_FROMLINEAR_WNLMS( v );
			v = (tSample)((ex[i]*p->amp)>>15);
			*GETADDR_SIGNED_EC(&dst2[wi]) = EC_FROMLINEAR_WNLMS( v );
			wi+=dst_incr;
		}
	}
	else {
		for(i=0;i<len;i++) {	// 128
			// last use of TmpRx
			v = (tSample)( ( (ex[p->TmpRxWritePos+i]*(tReal2)p->amp) + SHIFT15_CORR ) >>15);
			*GETADDR_SIGNED_EC(&dst1[wi]) = EC_FROMLINEAR_WNLMS( v );
			wi+=dst_incr;
		}
	}
}
#endif


static void NonLinearProcess( ECVARS * p, const Powers * pw, tReal Ha )
{
    //bk wenn ein lautes echo zu dämpfen ist : EC + NLP aktivieren! Bei leises Echo den NLP nicht aktiveren, sonst wird z.B. Hintergrundmusik unangenehm moduliert
    //bk zuerst nur im POTS Fall geändert
    tReal2 txPw	= pw->tx;
    tReal2 rxPw	= pw->rx;
    tReal2 exPw	= pw->ex;

	tReal2 bNearTalk	= (rxPw > RXETHR) && (exPw > RXETHR);
	tReal2 bFarTalk  	= txPw > TXETHR;

    if( ((txPw>=NLP_EN_PWR) && (txPw/Ha>=rxPw) && (exPw<txPw/5) && (p->bUseG711Quant & 0x1)) ||
        ((bFarTalk && !bNearTalk) && ((p->bUseG711Quant & 0x1) == 0)) )
    {
    //if( bFarTalk && !bNearTalk ) {
    //end bk
        if (p->NLPEnCnt == 0) {
            p->NLPDisCnt=5;
            /* fade out (power of 2 with delay of one) */
            if (p->NLPshift==0) {
                p->NLPshift=1;
            } else {
                p->NLPshift+=p->NLPshift;
            }
		    if( p->NLPshift>15 )
			    p->NLPshift=15;
            //EC_DBG(("[s++] TxPwr=%d RxPwr=%d ExPwr=%d NLP=%d\n",txPw,rxPw,exPw,p->NLPshift));
        }
        if (p->NLPEnCnt) {
            p->NLPEnCnt--;
            //EC_DBG(("[NLPEn] %d NLPshift=%d\n",p->NLPEnCnt,p->NLPshift));
        }
	}
	else
	{
        p->NLPEnCnt=2;
        if ( (exPw>=txPw/4) || (rxPw>txPw)){
            /*--- bei Near Talk (egal ob DT oder nicht) sofort NLP abschalten ---*/
            p->NLPDisCnt=0;
			if( p->NLPshift>3 ) {
				p->NLPshift=3;
            } else {
				p->NLPshift=0;
            }
            //if (p->NLPshift >1) EC_DBG(("[s--fast] TxPwr=%d RxPwr=%d ExPwr=%d NLP=%d\n",txPw,rxPw,exPw,p->NLPshift));
        } else {
             /*--- sonst mit Ruhe (fade in linear mit einem Delay von 5) ---*/
             if ((p->NLPDisCnt == 0) && (p->NLPshift > 0) ) {
                     p->NLPshift--;
                     //DebugPrintf("[s--slow] TxPwr=%d RxPwr=%d ExPwr=%d NLP=%d\n",txPw,rxPw,exPw,p->NLPshift);
             }
             //else DebugPrintf("NLPDisCnt=%d\n",p->NLPDisCnt);
             if (p->NLPDisCnt) {
                 p->NLPDisCnt--;
                 //DebugPrintf("[NLPDis] %d NLPshift=%d\n",p->NLPDisCnt,p->NLPshift);
             }
        }
	}

#	ifdef WIN32
		if( !fpxls ) {
			fpxls=fopen("echo.xls","wt");
			if( fpxls ) fprintf( fpxls,"txPw\tRxPower\tp->NLPshift\tbFarTalk\tbNearTalk\tp->bAdapt\tp->bDTD\tp->WP\n");
		}
		if( fpxls ) {
			fprintf( fpxls,"%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
				txPw,rxPw,p->NLPshift,bFarTalk,bNearTalk,p->flms.bAdapt,p->flms.nDTD,p->flms.WP
			);
		}
#	endif	// WIN32

}

static void	NLP_UpdateAmp( ECVARS * p )
{
#	if defined(ECHO_TEST)
		p->NLPshift = 0;
#	endif

#	ifdef NLP
			p->amp=fade[p->NLPshift];
#		if NLP_ALWAYS_OFF
				p->amp=32767;
#		endif
#	else
			p->amp=32767;
#	endif
}


#if MUTE_EC_DURING_DIALTONE
static void DetectDialTone( ECVARS * p )
{
	static const tReal2		nTimeOut					= 2 * 125;		// 125 8ms-interrupts are one second
	static const tReal2		nTimeOutWhenDialToneMissed	= 6 * 125;		// 125 8ms-interrupts are one second
	DialToneDetection * 	d			= &p->flms.dialToneDetection;
	
#if 0	
	if( p->flms.tCall_ms < 20000 )
	{
		TestForDialTone( p );
	}
	else
	{
		EC_DBG(("bECMute 0 \n"));
		d->bECMute	= 0;
	}
#endif
	
	if( d->bTestForDialTone )
	{
		TestForDialTone( p );
	}
	
	switch( d->stateID ) 
	{
		case DIALTONE_STATE_waitingForFirstLongDialTone:
			d->bTestForDialTone	= 1;
			if( d->nDialTones == nCDTMax )
			{
				// long dial tone detected
				d->stateID			= DIALTONE_STATE_waitingForNextLongDialTone; 
			}
			else
			{
				if( d->nConseqNoLongDialTones > nTimeOutWhenDialToneMissed )
				{
					d->stateID		= DIALTONE_STATE_notTestingForDialTone; 
				}
			}
			break;
		case DIALTONE_STATE_waitingForNextLongDialTone:
			d->bTestForDialTone	= 1;
			if( d->nConseqNoLongDialTones > nTimeOut )
			{
				d->stateID			= DIALTONE_STATE_notTestingForDialTone; 
			}
			
			break;
		case DIALTONE_STATE_notTestingForDialTone:
			d->bTestForDialTone	= 0;
			break;
		default:
			EC_DBG_SHORT( ("errDT\n"), ("Error in DetectDialTone(): unexpected case\n" ) );
	}
}
#endif


#if MUTE_EC_DURING_DIALTONE
static void TestForDialTone( ECVARS * p )
{
	//const tReal2		nCDTMax	= 10;		// number of consecutive dial tones
	DialToneDetection *	d		= &p->flms.dialToneDetection;
	tReal2 				txPw	= p->pw.tx;
	if( FLMS_DialtoneDetector( txPw ) )  // X is not changed
    {
		//EC_DBG(("Dial Tone\n"));
		d->bDialTone	= 1;
		d->bECMute		= 1;

		if( d->nDialTones == nCDTMax ) 
	    {
			d->nConseqNoLongDialTones	= 0;
#			if DESTROY_COEFS_ON_DIALTONE
				EC_DBG(("Destroying\n"));
				DestroyCoefs( p->flms.WAct );
				DestroyCoefs( p->flms.W );
#			endif
		}
		else
		{
			d->nConseqNoLongDialTones++;
			d->nDialTones++;
		}
    }
    else
    {
		d->bDialTone				= 0;
		d->nDialTones				= 0;
		d->bECMute					= 0;
		d->nConseqNoLongDialTones++;
    }
}
#endif



#if DESTROY_COEFS_ON_DIALTONE
static void DestroyCoefs( COMPLEX * W )
{
	int i;
	for( i = 0; i < COMPLEX_FFT_LEN; i++ )
	{
		//W[i].re	= 0x7fff;
		//W[i].im	= 0x7fff;
		W[i].re	= i * 200;
		W[i].im	= i * 200;
	}
}
#endif

static void NLP_OnDialtone( ECVARS * p, tReal2 txPw )
{
	tReal2 bFarTalk  	= txPw > TXETHR;

	if(bFarTalk && (p->NLPshift || p->NLPEnCnt))
	{
    	if(FLMS_DialtoneDetector(txPw))  // X is not changed
	    {
	        p->NLPshift  		= 0;
	        p->NLPEnCnt  		= 5; /*--- das fuer mindestens 32 msec ---*/
	    }
	}
}


static void QualityUpdate( SIG_QualityUpdate )
{
	const QualityState * qs		= ad->qState;

	//EC_DBG(("%s\n", qs->name ));

	Update_bBadForTooLong( ad, pwAct );

	UpdateBestQuality( ad, pwAct );

	if( qs->Update )
	{
		qs->Update( ad, pw, pwAct );
	}

	//CND_SEARCH_CMD_NULL_POINTER( pntsn( x2 ); );
	AdSM_QualityEventHandler( ad );
}


static void Update_bBadForTooLong( struct Adaptor_ * ad, const Powers * pwAct )
{
	StateVars_Quality * s		= &ad->stateVarsQuality;

	if( pwAct->rx < pwAct->ex )
	{
		// bad quality
		if( s->nConseqBad_act < adaptorConsts.max_nConseqBad_Act )
		{
			s->nConseqBad_act++;
			EC_ASSERT( !s->bActBadForTooLong );
		}
		else
		{
			s->bActBadForTooLong	= 1;
		}
	}
	else
	{
		s->nConseqBad_act		= 0;
		s->bActBadForTooLong	= 0;
	}
}

static void UpdateBestQuality( Adaptor * ad, const Powers * pwAct )
{
	StateVars_Quality *	q	= &ad->stateVarsQuality;
	Powers *			pb	= &ad->stateVarsQuality.pwBest;

	if( AdSM_BRunFLMSAdaptor( ad ) )
	{
		DecayBestQuality( q );
	}

	if( pb->rx && pb->ex )
	{
		if( BQuality_greater_Best( ad, pwAct ) )
		{
			pb->rx	= pwAct->rx;
			pb->ex	= pwAct->ex;
		}
	}
	else
	{
		pb->rx	= pwAct->rx;
		pb->ex	= pwAct->ex;
	}
}

static void DecayBestQuality( struct StateVars_Quality_ * q )
{

	q->cntTillDecay_pwBest++;

	if( q->cntTillDecay_pwBest == adaptorConsts.nPeriod_TillDecay_pwBest )
	{
		const tReal2 rx	= q->pwBest.rx;

		q->pwBest.rx	= rx - ( rx >> adaptorConsts.qualityDecayShift );

		q->cntTillDecay_pwBest	= 0;
	}
}


static const Command * QualityGetCmd( Adaptor * ad )
{
	return ad->qState->GetCmd( &ad->stateVarsQuality );
}

static void ChooseBestFilter( ECVARS * p, const Command * cmd )
{
	INT_ECHO_FLMS * flms = &p->flms;

	switch( cmd->id )
	{
		case CMD_DO_NOTHING:
			p->bActiveFilterIsBest	= 1;
			break;

		case CMD_COPYCOEFS_EXP_TO_ACT_IMMATURE:
		case CMD_COPYCOEFS_EXP_TO_ACT_MATURE:
			FLMS_CopyCoefs_ExpToAct( flms );
			p->bActiveFilterIsBest	= 0;
			break;

		case CMD_COPYCOEFS_ACT_TO_EXP:
			FLMS_CopyCoefs_ActToExp( flms );
			p->bActiveFilterIsBest	= 1;
			break;

		case CMD_RESET:
			//EC_DBG(("Choose() CMD_RESET\n"));
			flms->callBack.PublishToWatchdog( flms->callBack.watchDog, &Ev_Bad_Adaptation_Watchdog );
			p->bActiveFilterIsBest	= 0;
			break;

		default:
			INVALID_EVENT( "chBt" );
	}
}

#if TEST_WNLMS
static void WNLMS_RxFromAnalogEx( ECVARS * p )
{
	tReal * 	ex			= p->exWNLMS;
	tReal * 	rxWNLMS		= p->TmpRxWNLMS;
	tReal * 	txWNLMS		= p->TmpTxWNLMS;
	const int	lenWNLMS	= FLMS_BLOCK_LEN;
	Powers * 	pw			= &p->pw;

	EC_ASSERT( lenWNLMS ==  sizeof( p->exWNLMS ) / sizeof( p->exWNLMS[0] ) );
	SNIFF( handleTx, txWNLMS, lenWNLMS, "sniff write Tx WNLMS\n", SNIFF_TX_RX_FOR_WNLMS, SNIFF_TX );
	SNIFF( handleRx, rxWNLMS, lenWNLMS, "sniff write Rx WNLMS\n", SNIFF_TX_RX_FOR_WNLMS, SNIFF_RX );

 	WNLMS_CancelEcho( &p->wnlms, (const tReal *)txWNLMS, (const tReal *)rxWNLMS, ex, lenWNLMS );

 	pw->exWNLMS	=  MeasurePowerWNLMS( (const tReal *)ex );
	SNIFF( handleExWNLMS, ex, lenWNLMS, "sniff write ExWNLMS\n", SNIFF_EX_WNLMS, 1 );
}
#endif


#if TEST_WNLMS
static tReal2 MeasurePowerWNLMS( const tReal * x )
{
	// the result is scaled so that it is comparable to the powers of the FLMS EC
	int i;
	tReal2 pw		= 0;
	tReal2 pwTest	= 0;

	for(i=0;i<FLMS_BLOCK_LEN;i++)
	{
		//tReal sx = x[i];
		tReal sx = x[i] >> LINEARSHIFT;
		//tReal sx = x[i] >> ( 2 * LINEARSHIFT );

		pwTest += (sx*(tReal2)sx);
		if( pwTest >= 0 )
		{
			pw	= pwTest;
		}
	}
	//return pw >> ( 2 * LINEARSHIFT );
	return pw;
}
#endif

static void	DialToneDetection_Init( DialToneDetection * p )
{
	memset( p, 0, sizeof( *p ) );
	p->stateID			= DIALTONE_STATE_waitingForFirstLongDialTone;
	p->bTestForDialTone	= 1;
}


	
#endif /* #if NUM_EC_INSTANCES==0 */

#endif /* #ifdef NUM_EC_INSTANCES */

