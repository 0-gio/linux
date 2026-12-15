#ifndef INTECHO_H_INCLUDED
#define INTECHO_H_INCLUDED

#undef NLP				// Fritz-Box mit NLP
#define NLP				// Profi-Voip mit Postfilter


#include "echok.h"
#include "ffttypes.h"
#include "config.h"
#include "ec_types.h"
#include "adaptor_statemachine.h"

void			FLMS_Reset( 			INT_ECHO_FLMS *pEC, unsigned int bResetCoefs );
void 			FLMS_ResetCoefs( 		INT_ECHO_FLMS *p );
int 			FLMS_DialtoneDetector(	tReal2 TxPower);
#if ERRSTAB_4BYTE_ALIGNED
	COMPLEX *	Get_y( 					void );
#else
	tReal *		Get_y( 					void );
#endif
int 			FLMS_Adaptor(			const tReal *err, ECVARS *p );

void			TxFFT( 						INT_ECHO_FLMS * pEC );
tReal * 		FLMS_Filter( 				INT_ECHO_FLMS * pEC, int bUseActiveFilter );
void			FLMS_CopyCoefs_ActToExp( 	INT_ECHO_FLMS * p );
void			FLMS_CopyCoefs_ExpToAct( 	INT_ECHO_FLMS * p );

#if SOCKET_SNIFFER
	extern const int	logN_lifeSign;
#	define SNIFF( X0, X1, X2, X3, X4, X5 )	Sniff( X0, X1, X2, X3, X4, X5 )
#else
#	define SNIFF( X0, X1, X2, X3, X4, X5 )
#endif

#ifndef NLP
	void			FDPostFilter(tReal *txData, COMPLEX *pE,INT_ECHO_FLMS *pEC);
#endif	// NLP

#if OUTPUT_AWK_LINE
		void 			AwkLinePrint( 	AwkLine * a );
#endif


#if SM_OUTPUT
	void						AdSM_PrintMarker( void );
#endif


struct INT_ECHO_FLMS_;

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
const StateVars_Power * 	GetStateVarsPower_Const( 		const Adaptor * a );
const StateVars_AutoCorr* 	GetStateVars_AC_Const( 			Adaptor * a );
StateVars_AutoCorr *		GetStateVars_AC(				Adaptor * a );
void 						WD_Init( 						struct INT_ECHO_FLMS_ * flms );
void 						CallBack_Init( 					INT_ECHO_FLMS * flms );
void 						WD_PublishEventToWatchdog( 		WatchDog * wd,  const Event * ev );
//void 						Playground( void );
#if SOCKET_SNIFFER
	void 					Sniff( int handle, const tSample *src1, unsigned int len, const unsigned char * lifeSignText, int bSwitchOn0, int bSwitchOn1 );
#endif

#endif	// INTECHO_H_INCLUDED
