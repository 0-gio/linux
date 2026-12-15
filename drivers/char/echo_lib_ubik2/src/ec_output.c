#if defined(__KERNEL__) || defined(__DSP__) || defined(MAINTEST)
#include "pcmroute.h"
#include "pcmroute_intern.h"
#endif/*--- #if defined(__KERNEL__) || defined(__DSP__) ---*/

#include "config.h"
#include "intecho.h"
#include "ecdebug.h"
#include "ec_output.h"
#include "fftlib.h"

#if defined C55_OR_VPE
#	include "messageBox.h"
#endif


#if defined(NUM_EC_INSTANCES) || defined(WIN32)
#if NUM_EC_INSTANCES!=0



#if !defined(NDEBUG)

#	if defined(__TMS320C55X__)
#				pragma DATA_SECTION( CodecChannelNames_C55,		"tdm_section");
#	endif

	const unsigned char *	CodecChannelNames_C55[NUM_CODEC_CHANNELS_C55]	= {
									/*0 */ (const unsigned char *) "C55_POTS",
									/*1 */ (const unsigned char *) "C55_SLIC1",
									/*2 */ (const unsigned char *) "C55_SLIC2",
									/*3 */ (const unsigned char *) "C55_B1_TE",
									/*4 */ (const unsigned char *) "C55_B2_TE",
									/*5 */ (const unsigned char *) "C55_B1_NT",
									/*6 */ (const unsigned char *) "C55_B2_NT",
									/*7 */ (const unsigned char *) "C55_D_TE",
									/*8 */ (const unsigned char *) "C55_D_NT",
							    	/*9 */ (const unsigned char *) "C55_DECT1",
							    	/*10*/ (const unsigned char *) "C55_DECT2",
							    	/*11*/ (const unsigned char *) "C55_DECT3",
							    	/*12*/ (const unsigned char *) "C55_DECT4",
							    	/*13*/ (const unsigned char *) "C55_NOT_YET_DEFINED"
							};
#	ifndef __TMS320C55X__
		const unsigned char *	CodecChannelNames_VPE[NUM_CODEC_CHANNELS_VPE]	= {
										/*0 */ (const unsigned char *) "VPE_UNDEFINED_0",
										/*1 */ (const unsigned char *) "VPE_UNDEFINED_1",
										/*2 */ (const unsigned char *) "VPE_UNDEFINED_2",
										/*3 */ (const unsigned char *) "VPE_UNDEFINED_3",
										/*4 */ (const unsigned char *) "VPE_SLIC1",
										/*5 */ (const unsigned char *) "VPE_POTS",
										/*6 */ (const unsigned char *) "VPE_NOT_YET_DEFINED",
								};

		const unsigned char *	CodecChannelNames_MIPS[NUM_CODEC_CHANNELS_MIPS]	= {
										/*0 */ (const unsigned char *) "MIPS_SLIC1",
										/*1 */ (const unsigned char *) "MIPS_SLIC2",
										/*2 */ (const unsigned char *) "MIPS_TE_B1",
										/*3 */ (const unsigned char *) "MIPS_TE_B2",
										/*4 */ (const unsigned char *) "MIPS_NT_B1",
										/*5 */ (const unsigned char *) "MIPS_NT_B2",
										/*6 */ (const unsigned char *) "MIPS_POTS",
										/*7 */ (const unsigned char *) "MIPS_UNKOWN",
										/*8 */ (const unsigned char *) "MIPS_NOT_YET_DEFINED"
								};

		const unsigned char * 	CodecChannelNames_SIM[NUM_CODEC_CHANNELS_SIM]	= {
										/*0 */ (const unsigned char *) "SIM",
										/*1 */ (const unsigned char *) "SIM_NOT_YET_DEFINED"
									};

#	endif
#endif

#if OUTPUT_FILTER_COEFS && ( defined(__KERNEL__) || defined(ECHO_TEST) )
	static void MIPS_PrintFilterCoefs_FLMS( 			ECVARS * p, const COMPLEX * EW );
#endif

#if OUTPUT_WNLMS_COEFS && ( defined(__KERNEL__) || defined(ECHO_TEST) )
	static void MIPS_PrintFilterCoefs_WNLMS(			ECVARS * p, WNLMS * pWNLMS, const tReal2 * h_b );
#endif

#if OUTPUT_FILTER_COEFS && defined(__TMS320C55X__)
	static void C55_SendFilterCoefsToMessageBox( 		ECVARS * p, const COMPLEX * EW );
	static void C55_SendTheseFilterCoefsToMessageBox( 	ECVARS * p, const COMPLEX * EW );
#endif

#if OUTPUT_FILTER_COEFS || OUTPUT_WNLMS_COEFS || MIPS_OUTPUT_FILTER_COEFS_C55
	static void PrintLineHeader( const ECVARS *p, const unsigned char * codecChannelName, int bWNLMS );
#endif


#if OUTPUT_AWK_LINE
static void Textread_Append32( 		MatlabTextreadString * mls, char * name, tReal2 val, int nChars );
static void Textread_Append16( 		MatlabTextreadString * mls, char * name, tReal  val, int nChars );
static void Textread_AppendVarName( MatlabTextreadString * mls, char * name );
static void Textread_Print( 		MatlabTextreadString * mls );
static void Textread_Finalize( 		MatlabTextreadString * mls );
//static void Textread_Init( 		MatlabTextreadString * mls );
#endif


#if defined(__TMS320C55X__)
	char * gProcessorName = "C55 ";
#else
	unsigned char * gProcessorName = (unsigned char *)"HOST ";
#endif//(__TMS320C55X__)

#if OUTPUT_FILTER_COEFS && defined(C55_OR_VPE)
	static unsigned short 	msgBox[6];
	short					nElemsInMsgBox	= sizeof( msgBox ) / sizeof( msgBox[0] );
#endif

#if OUTPUT_FOR_ONE_CODECCHAN_ONLY
	int	IsNotDesiredCodecChannel( unsigned short codecChannel )
	{
		const int desiredCodecChannel	= 5;
		if( codecChannel == desiredCodecChannel )
		{
			return 0;
		}
		else
		{
			return 1;
		}
	}
#endif

#if OUTPUT_AWK_LINE
void AwkLinePrint( AwkLine * a )
{
	MatlabTextreadString * 	mls			= &a->textreadString;
	const int				nCharsPw	= 10;
	const int				nChars_d	= 4;


#	if OUTPUT_FOR_ONE_CODECCHAN_ONLY
	{
		if( IsNotDesiredCodecChannel( a->codecChannel ) )
		{
			return;
		}
	}
#	endif

	EC_DBG(("echoPlotsLine_"));
	PrintEchoChannelInfo(	a->codecChannel );

	Textread_Append32( mls, "call", 			a->cntCall,				2 );
	Textread_Append32( mls, "t_ms", 			a->t_ms,				6 );
	Textread_Append32( mls, "TxPw",				a->txPw,				nCharsPw );
	Textread_Append32( mls, "TxTh",				a->TxPowerThreshold,	nCharsPw );
	Textread_Append32( mls, "TxAvg",			a->txPwAvg,				nCharsPw );
#if JOKER_POWER
	Textread_Append32( mls, "JPw",				a->powerJoker,			nCharsPw );
#endif
#if EXPLORE_DC_OFFSET
	Textread_Append32( mls, "TxPwO",			a->txPwWithDCOfs,			nCharsPw );
	Textread_Append32( mls, "RxPwO",			a->rxPwWithDCOfs,			nCharsPw );
#endif
	Textread_Append32( mls, "RxTh",				a->bRxPowerThreshold,	nCharsPw );
	Textread_Append32( mls, "RxP",				a->rxPw,				nCharsPw );
	Textread_Append32( mls, "ExP",				a->exPw,				nCharsPw );
	Textread_Append32( mls, "ExPAct",			a->exPwAct,				nCharsPw );
	Textread_Append32( mls, "ExPBest",			a->exPwBest,			nCharsPw );
	Textread_Append32( mls, "RxPBest",			a->rxPwBest,			nCharsPw );
	Textread_Append32( mls, "TxHi",				a->txPowerRangeHi,		nCharsPw );
	Textread_Append32( mls, "TxLo",				a->txPowerRangeLo,		nCharsPw );
	Textread_Append16( mls, "bAdapt",			a->bAdapting,			1 );
	Textread_Append16( mls, "bUpdate",			a->bUpdate,				1 );
	Textread_Append16( mls, "adStateID",		a->adStateID,			1 );
	Textread_Append16( mls, "pwStateID",		a->pwStateID,			1 );
	Textread_Append16( mls, "qStateID",			a->qStateID,			1 );
	Textread_Append32( mls, "d0",				a->d0,					nChars_d );
	Textread_Append32( mls, "d1",				a->d1,					nChars_d );
	//Textread_Append32( mls, "d2",				a->d2,					nChars_d );
	//Textread_Append32( mls, "dMax",				a->dMax,				nChars_d );
	//Textread_Append32( mls, "dMin",				a->dMin,				nChars_d );
	//Textread_Append32( mls, "dMaxAvg_pess",	a->dMaxAvg_pessimistic,	nChars_d );
	//Textread_Append32( mls, "dMaxHi",			a->dMaxHi,				nChars_d );
	//Textread_Append32( mls, "dMaxLo",			a->dMaxLo,				nChars_d );
	Textread_Append16( mls, "ndMaxLowEn",		a->ndMaxLowEnough,		1 );
	//Textread_Append16( mls, "boundariesShift",	a->boundariesShift,		1 );
	Textread_Append16( mls, "ndMaxStableEn",	a->ndMaxStableEnough,	1 );
	Textread_Append16( mls, "nConseq",			a->nConseq,				1 );
	Textread_Append16( mls, "evAd",				a->eventID_adaptor,		1 );
	Textread_Append16( mls, "evPw",				a->eventID_power,		1 );
	Textread_Append16( mls, "evQn",				a->eventID_quality,		1 );
	Textread_Append16( mls, "evWd",				a->eventID_watchdog,	1 );
	Textread_Append16( mls, "cmd",				a->cmdID,				1 );
	Textread_Append16( mls, "nQual",			a->nConseqPositiveERL,	1 );
#if SCHEDULED_RESET_EXPLORE_DELAY
		Textread_Append16( mls, "rstDelay",			a->resetDelay,			1 );
#endif
	Textread_Append16( mls, "nTxPwHi",			a->nTxPwHi,				1 );
#	if TEST_WNLMS
		Textread_Append16( mls, "bAdaptWNLMS",		a->bAdaptingWNLMS,	1 );
#	endif
	Textread_Append16( mls, "bDialTone", 				a->bDialTone,					1 );
	Textread_Append32( mls, "nDialTones", 				a->nDialTones,					4 );
	Textread_Append32( mls, "nConseqNoLongDialTones", 	a->nConseqNoLongDialTones,		4 );
	Textread_Append32( mls, "nECMute", 				a->nECMute,			4 );
	Textread_Append16( mls, "bECMute", 				a->bECMute,			1 );
	Textread_Append16( mls, "DialTone_stateID", 	a->stateID,			1 );
	// WNLMS
#	if TEST_WNLMS
		Textread_Append32( mls, "ExPWNLMS",			a->exPwWNLMS,			nCharsPw );
		Textread_Append32( mls, "x_avg",			a->x_average,			nCharsPw );
		Textread_Append32( mls, "y_avg",			a->y_average,			nCharsPw );
		Textread_Append32( mls, "Mue",				a->Mue,					nCharsPw );
		Textread_Append32( mls, "TrainCnt",			a->TrainCnt,			nCharsPw );
		Textread_Append32( mls, "DoCopy",			a->DoCopy,				nCharsPw );
		Textread_Append32( mls, "ThreshX",			a->ThresholdX,			nCharsPw );
#	endif
	EC_DBG(("\n"));
	Textread_Finalize( mls );

}
#endif



#if OUTPUT_AWK_LINE
static void Textread_Append16( MatlabTextreadString * mls, char * name, tReal val, int nChars )
{
	EC_DBG(( "%s ", name ));

	switch( nChars )
	{
		case 1:
			EC_DBG(( "" FMTS_TREAL_1 " ", val ));
			break;
		case 2:
			EC_DBG(( "" FMTS_TREAL_2 " ", val ));
			break;
		case 4:
			EC_DBG(( "" FMTS_TREAL_4 " ", val ));
			break;
		case 6:
			EC_DBG(( "" FMTS_TREAL_6 " ", val ));
			break;
		case 8:
			EC_DBG(( "" FMTS_TREAL_8 " ", val ));
			break;
		case 10:
			EC_DBG(( "" FMTS_TREAL_10 " ", val ));
			break;
		default:
#			if defined(__TMS320C55X__)
				EC_DBG(( "T16() error: nChars %d\n", nChars ));
#			else
				EC_DBG(( "Textread_Append16() error: invalid nChars %d\n", nChars ));
#			endif
	}

	if( !mls->bReadyToPrintFormatFile )
	{
		Textread_AppendVarName( mls, name );
	}
}



static void Textread_Append32( MatlabTextreadString * mls, char * name, tReal2 val, int nChars )
{
	EC_DBG(( "%s ", name ));

	switch( nChars )
	{
		case 1:
			EC_DBG(( "" FMTS_TREAL2_1 " ", val ));
			break;
		case 2:
			EC_DBG(( "" FMTS_TREAL2_2 " ", val ));
			break;
		case 4:
			EC_DBG(( "" FMTS_TREAL2_4 " ", val ));
			break;
		case 6:
			EC_DBG(( "" FMTS_TREAL2_6 " ", val ));
			break;
		case 8:
			EC_DBG(( "" FMTS_TREAL2_8 " ", val ));
			break;
		case 10:
			EC_DBG(( "" FMTS_TREAL2_10 " ", val ));
			break;
		default:
#			if defined(__TMS320C55X__)
				EC_DBG(( "T32() error: nChars %d\n", nChars ));
#			else
				EC_DBG(( "Textread_Append32() error: invalid nChars %d\n", nChars ));
#			endif
	}

	if( !mls->bReadyToPrintFormatFile )
	{
		Textread_AppendVarName( mls, name );
	}
}



static void Textread_AppendVarName( MatlabTextreadString * mls, char * name )
{
	tReal i	= mls->iNext;
	if( i < NUMVARNAMES )
	{
		mls->varNames[i]	= name;
		mls->iNext++;
	}
	else
	{
#		if defined(__TMS320C55X__)
			EC_DBG(( "Error: too man vn\n" ));
#		else
			EC_DBG(("Error in Textread_Append(): too many varNames\n"));
#		endif
	}
}

static void Textread_Finalize( MatlabTextreadString * mls )
{
	if( !mls->bReadyToPrintFormatFile )
	{
		Textread_Print( mls );
	}
	mls->bReadyToPrintFormatFile = 1;
}


static void Textread_Print( MatlabTextreadString * mls )
{
	int i;

	EC_DBG(("Matlab_textread_String [ " ));

	for( i = 0; i < mls->iNext - 1; i++ )
	{
		EC_DBG(("s%d, ", i ));
		EC_DBG(("%s, ", mls->varNames[i] ));
	}
	EC_DBG(("s%d, ", i ));
	EC_DBG(("%s ]= textread( inPath, '", mls->varNames[i] ));

	for( i = 0; i < mls->iNext; i++ )
	{
		EC_DBG(("%%s %%f "));
	}
	EC_DBG(("' );\n"));
}

#endif


#if !defined(NDEBUG)
static void PrintInvalidCodecChannel( void )
{
	EC_DBG(("_invalid_CodecChanel " ));
}
#endif


#if !defined(NDEBUG)
void PrintEchoChannelInfo( unsigned short codecChannel )
{
	if( codecChannel >= sizeof( CODEC_CHANNEL_NAMES) / sizeof( *CODEC_CHANNEL_NAMES ) )
	{
		PrintInvalidCodecChannel();
	}
	else
	{
		EC_DBG(("%s ", CODEC_CHANNEL_NAMES[codecChannel] ));
	}
}

void PrintEchoChannelInfo_Coefs( const unsigned char * codecChannelName )
{
		EC_DBG(("%s ", codecChannelName ));
}
#endif


#if ( OUTPUT_FILTER_COEFS || OUTPUT_WNLMS_COEFS ) && ( defined(__KERNEL__) || defined(ECHO_TEST) )
tReal2 GetTime_intecho_ms( INT_ECHO_FLMS *pEC )
{
	return pEC->t_ms;
}
#endif

#if !OUTPUT_FILTER_COEFS
void PrintProposedFilterCoefs_Dummy( ECVARS * p, const COMPLEX * E )
{
	UNUSED_VAR( p );
	UNUSED_VAR( E );
}
#endif

#if OUTPUT_FILTER_COEFS && defined(C55_OR_VPE)
static void C55_SendTheseFilterCoefsToMessageBox( ECVARS * p, const COMPLEX * EW )
{
    int 			i;
    static tReal 	errArr[FLMS_FFT_LEN + 1];	// 256 shorts
    tReal *			errs 						= (tReal *)((long)&errArr[1] & ~0x1); /*--- 32 Bit aligned ! ---*/
	tReal *			w 							= errs;
	COMPLEX *		tt 							= (COMPLEX*)w;	// 256 shorts, 128 complex
	short 			ecSizeInShorts;
	short 			msgBoxSizeInShorts;

	for(i=0;i<FLMS_BLOCK_LEN;i++) {	// 128
		// COMPLEX W[COMPLEX_FFT_LEN];  128 complex, 256 shorts
		tt[i].re = EW->re>>5;
		tt[i].im = EW->im>>5;
	}
	InverseRFft( p->flms.fft, tt, tt, FLMS_FFT_LEN);

    {
		unsigned short ecAdrLo;	
		unsigned short ecAdrHi;	
#		if 	defined(__TMS320C55X__)
		    ecSizeInShorts 		= sizeof(p[0]);			// number of "two-byte units", in the C55 a two-byte unit has the size 1
		    msgBoxSizeInShorts 	= sizeof(msgBox);		// number of "two-byte units", in the C55 a two-byte unit has the size 1

			// The C55 is big endian
			ecAdrLo		= (unsigned short)((long)p );
			ecAdrHi		= (unsigned short)((long)p >> 16 );
#		else 
#			if defined(VPE_LIB)
				{
					const int	sizeShift	= 1;
				    ecSizeInShorts 			= sizeof(p[0]) 		>> sizeShift;	// In conventional DSPs a two-byte unit has the size 2
				    msgBoxSizeInShorts 		= sizeof(msgBox) 	>> sizeShift;	// In conventional DSPs a two-byte unit has the size 2
					// The VPE is big endian
					ecAdrLo		= (unsigned short)((unsigned )p );
					ecAdrHi		= (unsigned short)((unsigned )p >> 16 );
				}
#			else
				#error undefined DSP
#			endif

#		endif

	    msgBox[0] = ecAdrLo; 
	    msgBox[1] = ecAdrHi;
	    msgBox[2] = p->codecChannel_;
		msgBox[3] = ecSizeInShorts;
		msgBox[4] = BIAmC55();
		msgBox[5] = BIAmBigEndian();

		//pntf(); pnt( msgBoxSizeInShorts ); pntxn( p );

	    //pntf();
	    //pntx( msgBox[0] );
	    //pntx( msgBox[1] );
	    //pntx( msgBox[2] );
	    //pnt( msgBox[3] );
	    //pnt( msgBox[4] );
	    //pntn( msgBox[5] );


	    //pntf(); pntn( ecSizeInShorts );

	    messageBoxPush( C55_MCSPECSTAT_TRIGGER, (void *)msgBox, msgBoxSizeInShorts );
	}
}

static void C55_SendFilterCoefsToMessageBox( ECVARS * p, const COMPLEX * EW )
{
	const int 		nStepsBeforeOutput	= 16;
	INT_ECHO_FLMS * pEC					= &p->flms;

	if( !pEC->cntDown_PrintCoefsC55 )
	{
		//const tReal2	t_ms			= GetTime_intecho_ms( pEC );
		C55_SendTheseFilterCoefsToMessageBox( p, EW );

		pEC->cntDown_PrintCoefsC55 = nStepsBeforeOutput;
	}

	pEC->cntDown_PrintCoefsC55--;
}


void C55_SendProposedFilterCoefsToMessageBox( ECVARS * p, const COMPLEX * E )
{
	C55_SendFilterCoefsToMessageBox( p, E );
}

void C55_SendActiveFilterCoefsToMessageBox( ECVARS * p )
{
	C55_SendFilterCoefsToMessageBox( p, p->flms.W );
}
#endif //defined(__TMS320C55X__) && OUTPUT_FILTER_COEFS


#if OUTPUT_FILTER_COEFS  && ( defined(__KERNEL__) || defined(ECHO_TEST) )
static void MIPS_PrintFilterCoefs_FLMS( ECVARS * p, const COMPLEX * EW )
{
	//const int 		nStepsBeforeOutput	= 8;
	const int 		nStepsBeforeOutput	= 32;
	INT_ECHO_FLMS * pEC					= &p->flms;

	short resetDelay	= p->flms.resetDelay;

#	if OUTPUT_FOR_ONE_CODECCHAN_ONLY
		if( IsNotDesiredCodecChannel( p->codecChannel_ ) )
		{
			return;
		}
#	endif

	if( !p->flms.cntDown_PrintCoefsMIPS )
	{
		const tReal2			t_ms				= GetTime_intecho_ms( pEC );
		const unsigned char * 	codecChannelName	= CODEC_CHANNEL_NAMES[p->codecChannel_];

		EC_DBG(("p->codecChannel_ %d\n", p->codecChannel_));
		pntfn( p->codecChannel_ );
		EC_DBG(( "__codecChannelName %s\n", codecChannelName ));
		EC_DBG(("MIPS_PrintFilterCoefs_FLMS: t_ms %d codecChannel %d Bkanal %d resetDelay %d\n", t_ms, p->codecChannel_, p->bKanal_, resetDelay));


		//PrintECCoefs_FLMS( EW, p->bKanal_, codecChannelName, t_ms );
		PrintECCoefs_FLMS( EW, p, codecChannelName );

		pEC->cntDown_PrintCoefsMIPS = nStepsBeforeOutput;
	}

	pEC->cntDown_PrintCoefsMIPS--;
}
#endif


#if OUTPUT_WNLMS_COEFS && ( defined(__KERNEL__) || defined(ECHO_TEST) )
static void MIPS_PrintFilterCoefs_WNLMS( ECVARS * p, WNLMS * pWNLMS, const tReal2 * h_b )
{
	const int 	nStepsBeforeOutput	= 16;
	INT_ECHO_FLMS * pEC					= &p->flms;

	if( !pWNLMS->cntDown_PrintCoefsWNLMS )
	{
		//const int 		bC55_not_MIPS	= 0;
		//const tReal2	t_ms			= GetTime_intecho_ms( pEC );

		EC_DBG(("MIPS_PrintFilterCoefs: t_ms %d codecChannel %d Bkanal %d \n", t_ms, p->codecChannel_, p->bKanal_));

		//PrintECCoefs_WNLMS( h_b, p->bKanal_, p->codecChannel_, t_ms );
		PrintECCoefs_WNLMS( h_b, p );

		pWNLMS->cntDown_PrintCoefsWNLMS = nStepsBeforeOutput;
	}

	pWNLMS->cntDown_PrintCoefsWNLMS--;
}
#endif


#if OUTPUT_FILTER_COEFS && ( defined(__KERNEL__) || defined(ECHO_TEST) )
void MIPS_PrintProposedFilterCoefs( ECVARS * p, const COMPLEX * E )
{
	MIPS_PrintFilterCoefs_FLMS( p, E);
}

void MIPS_PrintActiveFilterCoefs( ECVARS * p )
{
	INT_ECHO_FLMS * pEC		= &p->flms;

	MIPS_PrintFilterCoefs_FLMS( p, pEC->W);
}
#endif //defined(__KERNEL__) && OUTPUT_FILTER_COEFS


#if OUTPUT_WNLMS_COEFS && ( ( defined(__KERNEL__) || defined(ECHO_TEST) ) && defined(TEST_WNLMS) )
void MIPS_Print_WNLMS_FilterCoefs( ECVARS * p )
{
	WNLMS *			pWNLMS	= &p->wnlms;

	MIPS_PrintFilterCoefs_WNLMS( p, pWNLMS, pWNLMS->h_b);
}
#endif


#if OUTPUT_WNLMS_COEFS
void PrintECCoefs_WNLMS( const tReal2 * h_b, const ECVARS * p )
{
	int 			k		= 0;
	int 			i;
	const int		bWNLMS	= 1;

	PrintLineHeader( p, codecChannel, bWNLMS );

	for( i=0 ; i<FLMS_BLOCK_LEN ; i++ ) {
		EC_DBG(("\t"FMTS_MINTREAL2"", h_b[i] ));

		if ( k++ == 15) {
			k=0;

			if( i == ( FLMS_BLOCK_LEN - 1 ) )
			{
				EC_DBG(("\n"));
			}
			else
			{
				EC_DBG(("\t eol"));
				PrintLineHeader( p, codecChannel, bWNLMS );
			}
		}
	}
	EC_DBG(("\n"));
}
#endif

#if OUTPUT_FILTER_COEFS || MIPS_OUTPUT_FILTER_COEFS_C55
void PrintECCoefs_FLMS(	const COMPLEX * EW,	const ECVARS * p, const unsigned char * codecChannelName )
{
	int 			k		= 0;
	int 			i;
	const tReal *	w		= (const tReal *)EW;
	const int 		bWNLMS	= 0;

	PrintLineHeader( p, codecChannelName, bWNLMS );

	for( i=0 ; i<FLMS_FFT_LEN ; i++ ) {
	//for( i=0 ; i<( FLMS_FFT_LEN >> 4 ) ; i++ ) {
		tReal v		= w[i];
		UNUSED_VAR( v );
		UNUSED_VAR( w );
		EC_DBG(("\t% -8d", v));
		//EC_DBG(("\t% -4d", v));
		//EC_DBG(("\t%6d", v));

		if ( k++ == 15) {
			k=0;

			if( i == ( FLMS_FFT_LEN - 1 ) )
			{
				EC_DBG(("\n"));
			}
			else
			{
				EC_DBG(("\t eol"));
				PrintLineHeader( p, codecChannelName, bWNLMS );
			}
		}
	}
	EC_DBG(("\n"));
}
#endif


#if OUTPUT_FILTER_COEFS || OUTPUT_WNLMS_COEFS || MIPS_OUTPUT_FILTER_COEFS_C55
static void PrintLineHeader( const ECVARS *p, const unsigned char * codecChannelName, int bWNLMS )
{
	unsigned short  bKanal		= p->bKanal_;
	tReal2			t_ms		= p->flms.t_ms; 	
	unsigned short 	resetDelay	= p->flms.resetDelay;
	
	EC_DBG(("\ncoefPlotLine_"));
	
	if( bWNLMS )
	{
		EC_DBG(("WNLMS "));
	}
	else
	{
		EC_DBG(("FLMS "));
	}

	PrintEchoChannelInfo_Coefs( codecChannelName );
	UNUSED_VAR( bKanal);
	UNUSED_VAR( t_ms );
	EC_DBG((" "FMTS_TREAL2" %d _Z ", t_ms, resetDelay ));

}
#endif //defined(__KERNEL__)



#if defined(__KERNEL__) || defined(ECHO_TEST)
unsigned short GetUnkownCodecChannel_MIPS( void )
{
//#	if !defined(NDEBUG)
//	//return unkownCodecChannel_MIPS;
//	return (unsigned short)CODEC_CHANNEL_NAMES;
//#	else
	return 99; // dummy
//#	endif
}
#endif


#endif /* #if NUM_EC_INSTANCES!=0 */


#if SM_OUTPUT
	void InvalidEvent( const char * fct )
	{
		EC_DBG(("Error in %s(): invalid event\n", fct ));
	}


	void UnexpectedEvent( const char * fct, const char * name )
	{
		EC_DBG(("Error in %s(): unexpected event %s\n", fct, name ));
	}

	void SMDebug( const char * fct, const char * string, const Event * ev )
	{
		const Event	*	ev0	= GetAdrOf_Qev_no_Event();
		const Event	*	ev1	= GetAdrOf_Ev_noEvent();

		if( ( ev != ev0 ) && ( ev != ev1 ) )
		{
			EC_DBG(("[AdSM "DSP_NAME"] %s() %s\n", fct, string ));
		}
	}

	void SMPublish( const char * fct, const char * string, const Event * ev, const char * publisher )
	{
		const Event	*	ev0	= GetAdrOf_Qev_no_Event();
		const Event	*	ev1	= GetAdrOf_Ev_noEvent();

		if( ( ev != ev0 ) && ( ev != ev1 ) )
		{
			EC_DBG(("[AdSM "DSP_NAME"] %s() %s() %s\n", publisher, fct, string ));
		}
	}

	void SMEDebug( const char * fct, const char * string )
	{
		EC_DBG(("[AdSM "DSP_NAME"] %s() %s\n", fct, string ));
	}
#endif


void PLHPrint()
{
	EC_DBG(("[EC "DSP_NAME"] "));
}


void PLHPrintVerbose_C55( unsigned short codecChannel )
{
	int bWNLMS	= 0;
	EC_DBG(("[EC "));
	UNUSED_VAR( bWNLMS );
	UNUSED_VAR( codecChannel );
	PrintEchoChannelInfo( codecChannel );
	EC_DBG(("] "));
}

void PLHPrintVerbose_MIPS( unsigned short codecChannel )
{
	int bWNLMS	= 0;
	EC_DBG(("[EC "));
	UNUSED_VAR( bWNLMS );
	UNUSED_VAR( codecChannel );
	PrintEchoChannelInfo( codecChannel );
	EC_DBG(("] "));
}

void PLHPrintVerbose_ARM( unsigned short codecChannel )
{
	int bWNLMS	= 0;
	EC_DBG(("[EC "));
	UNUSED_VAR( bWNLMS );
	UNUSED_VAR( codecChannel );
	PrintEchoChannelInfo( codecChannel );
	EC_DBG(("] "));
}

void PLHPrintVerbose_SIM( unsigned short codecChannel )
{
	int bWNLMS	= 0;
	EC_DBG(("[EC "));
	UNUSED_VAR( bWNLMS );
	UNUSED_VAR( codecChannel );
	PrintEchoChannelInfo( codecChannel );
	EC_DBG(("] "));
}

void PLHPrintVerbose_FLMS( unsigned short codecChannel )
{
	int bWNLMS	= 0;
	EC_DBG(("[EC "));
	UNUSED_VAR( bWNLMS );
	UNUSED_VAR( codecChannel );
	PrintEchoChannelInfo( codecChannel );
	EC_DBG(("] "));
}

void PLHPrintVerbose_WNLMS( unsigned short codecChannel )
{
	int bWNLMS	= 1;
	EC_DBG(("[EC "));
	UNUSED_VAR( bWNLMS );
	UNUSED_VAR( codecChannel );
	PrintEchoChannelInfo( codecChannel );
	EC_DBG(("] "));
}
#ifndef C55_OR_VPE
tReal2 NeutralizeEndianess( const tReal2 * p, unsigned short bDSPIsC55, unsigned short bDSPIsBigEndian )
{
	tReal2					r					= 0;
	const unsigned short 	bHostIsBigEndian	= BIAmBigEndian(); 
	
	if( bDSPIsC55 )
	{
		if( bHostIsBigEndian )	
		{
			pntf(); EC_DBG((" untested case 0\n "));		
		}
		else
		{
			// exchange hi and lo
			unsigned int	u	= (unsigned int)*p;
			unsigned int	lo	= u & 0x0000ffff;
			unsigned int	hi	= ( u >> 16 );
			r	= (tReal2)( ( lo << 16 ) | hi );
		}
	}
	else
	{
		if( bHostIsBigEndian )	
		{
			r	= (tReal2)*p;
		}
		else
		{
			pntf(); EC_DBG((" untested case 1\n "));		
		}
	}
	return r;
}
#endif


unsigned short BIAmC55( void )
{
	if( sizeof( tReal ) ==	1 )
	{
		return 1;
	}
	else
	{
		return 0;
	}
}

unsigned short BIAmBigEndian( void )
{
	if( BIAmC55() )
	{
		tReal2				u 		= 0x00010002;
		unsigned short * 	p2Bytes	= (unsigned short *)&u;
		if( p2Bytes[0] == 0x0002 )
		{
			return 0;
		}
		else
		{
			return 1;
		}
	}
	else
	{
		tReal2				u		= 0x01020304;
		unsigned char * 	p1Byte	= (unsigned char *)&u;
		if( p1Byte[0] == 0x0004 )
		{
			return 0;
		}
		else
		{
			return 1;
		}
	}
}


#if EXPLORE_ENDIANESS
#if EXPLORE_ENDIANESS_C55
void DetermineEndianess( void )
{
	pntfN();
	if( sizeof( tReal ) ==	1 )
	{
		// C55
		tReal2				u 		= 0x00010002;
		unsigned short * 	p2Bytes	= (unsigned short *)&u;
		pnttab(); EC_DBG(( "We are in C55\n" ));
		pnttab();	pntx( u ); EC_DBG((" is displayed as: \n"));
		pnttab();	pntx( p2Bytes[1] ); pntxn( p2Bytes[0] );
		if( p2Bytes[0] == 0x0002 )
		{
			pnttab(); pntsn( C55__little_endian );
		}
		else if( p2Bytes[0] == 0x0001 )
		{
			pnttab(); pntsn( C55__big_endian );
		}
		else
		{
			pnttab(); pntsn( error1 );
		}

	}
	else
	{
		// not C55_
		tReal2				u		= 0x01020304;
		unsigned char * 	p1Byte	= (unsigned char *)&u;
		pnttab(); EC_DBG(( "We are not in C55\n" ));
		pnttab();	pntx( u ); EC_DBG((" is displayed as: \n"));
		pnttab(); 	pntx( p1Byte[3]   ); pntx( p1Byte[2]   ); pntx( p1Byte[1]   ); pntxn( p1Byte[0]   );
		if( p1Byte[0] == 0x0004 )
		{
			pnttab(); pntsn( not_C55__little_endian );
		}
		else if( p1Byte[0] == 0x0001 )
		{
			pnttab(); pntsn( not_C55__big_endian );
		}
		else
		{
			pnttab(); pntsn( error2 );
		}
	}
/*
7270
[EC C55_SLIC1 ] DetermineEndianess()
     We are in C55.
     u 0x00010002   is displayed as:
     p2Bytes[1] 0x0002  p2Bytes[0] 0x0001
     C55__big_endian

7270
[EC MIPS_POTS ] DetermineEndianess()
     We are not in C55
     u 0x01020304   is displayed as:
     p1Byte[3] 0x01  p1Byte[2] 0x02  p1Byte[1] 0x03  p1Byte[0] 0x04
     not_C55__little_endian

7330
[EC MIPS_POTS ] DetermineEndianess()
 	We are not in C55.
     u 0x01020304   is displayed as:
     p1Byte[3] 0x04  p1Byte[2] 0x03  p1Byte[1] 0x02  p1Byte[0] 0x01
     not_C55__big_endian

7330
[EC VPE_SLIC1 ] DetermineEndianess()
     We are in C55_.
     u 0x01020304   is displayed as:
     p1Byte[3] 0x04  p1Byte[2] 0x03  p1Byte[1] 0x02  p1Byte[0] 0x01
     not_C55__big_endian
*/
}
#endif



#if EXPLORE_ENDIANESS_C55
void ExploreEndianess( void )
{
	tReal2				u	= 0x01020304;

	unsigned char *		p1Byte	= NULL;
	unsigned short *	p2Bytes	= NULL;

	pntfN();

	if ( sizeof( tReal ) ==	1 )
	{
		p2Bytes	= (unsigned short *)&u;
		pnttab(); EC_DBG(( "We are in C55\n" ));
		pnttab(); pntx( u ); EC_DBG((" is displayed as: \n"));
		pnttab(); pntx( p2Bytes[1] ); pntxn( p2Bytes[0] );
	}
	else
	{
		p1Byte	= (unsigned char *)&u;
		pnttab(); EC_DBG(( "We are not in C55\n" ));
		pnttab(); pntx( u ); EC_DBG((" is displayed as: \n"));
		pnttab(); pntx( p1Byte[3]   ); pntx( p1Byte[2]   ); pntx( p1Byte[1]   ); pntxn( p1Byte[0]   );
	}

#	ifdef __BIG_ENDIAN
		pnttab(); EC_DBG(("__BIG_ENDIAN defined: %d\n", __BIG_ENDIAN ));
#	else
		pnttab(); pntsn( __BIG_ENDIAN_not_defined );
#	endif
#	ifdef __LITTLE_ENDIAN
		pnttab(); EC_DBG(("__LITTLE_ENDIAN defined: %d\n", __LITTLE_ENDIAN ));
#	else
		pnttab(); pntsn( __LITTLE_ENDIAN_not_defined );
#	endif
#	ifdef __BYTE_ORDER
		pnttab(); EC_DBG(("__BYTE_ORDER_not_defined defined: %d\n", __BYTE_ORDER ));
#	else
		pnttab(); pntsn( __BYTE_ORDER_not_defined );
#	endif

/*
7270
[EC C55_SLIC1 ] ExploreEndianess()
     We are in C55
     u 0x01020304   is displayed as:
     p2Bytes[1] 0x0304  p2Bytes[0] 0x0102
     __BIG_ENDIAN_not_defined
     __LITTLE_ENDIAN_not_defined
     __BYTE_ORDER_not_defined

7270
[EC MIPS_POTS ] ExploreEndianess()
     We are not in C55
     u 0x01020304   is displayed as:
     p1Byte[3] 0x01  p1Byte[2] 0x02  p1Byte[1] 0x03  p1Byte[0] 0x04
     __BIG_ENDIAN_not_defined
     __LITTLE_ENDIAN defined: 1234
     __BYTE_ORDER_not_defined

7330
[EC VPE_SLIC1 ] ExploreEndianess()
     We are not in C55
     u 0x01020304   is displayed as:
     p1Byte[3] 0x04  p1Byte[2] 0x03  p1Byte[1] 0x02  p1Byte[0] 0x01
     __BIG_ENDIAN_not_defined
     __LITTLE_ENDIAN_not_defined
     __BYTE_ORDER_not_defined

7330
[EC MIPS_POTS ] ExploreEndianess()
     We are not in C55
     u 0x01020304   is displayed as:
     p1Byte[3] 0x04  p1Byte[2] 0x03  p1Byte[1] 0x02  p1Byte[0] 0x01
     __BIG_ENDIAN defined: 4321
     __LITTLE_ENDIAN_not_defined
     __BYTE_ORDER_not_defined
*/


}
#endif

void ExploreEndianess_Init( ECVARS *p )
{
	pntfN();
	p->u0x01020304	= 0x01020304;
	p->u0x00010002	= 0x00010002;
	p->u0x0102		= 0x0102;
	p->arr_tReal[0]	= 0x00aa;
	p->arr_tReal[1]	= 0x00bb;
	p->arr_tReal[2]	= 0x00cc;
	p->arr_tReal[3]	= 0x00dd;
	CND_EXPLORE_ENDIANESS( ExploreEndianess_ReadMessageBox( p ); )
}

void ExploreEndianess_ReadMessageBox( ECVARS *p )
{
	pntfN();
	pnttab(); pntxn( p->u0x01020304	 );
	{
		unsigned char * p1Byte	= (unsigned char *)&p->u0x01020304;
		pnttab(); pntx( p->u0x01020304 ); EC_DBG((" is displayed as: \n"));
		pnttab(); pntx( p1Byte[3]   ); pntx( p1Byte[2]   ); pntx( p1Byte[1]   ); pntxn( p1Byte[0]   );
	}
	pnttab(); pntxn( p->u0x00010002	 );
	pnttab(); pntxn( p->u0x0102		 );
	pnttab(); pntx( p->arr_tReal[0]	 );
	pnttab(); pntx( p->arr_tReal[1]	 );
	pnttab(); pntx( p->arr_tReal[2]	 );
	pnttab(); pntxn( p->arr_tReal[3]	 );


/*
	1.) MIPS reads data from C55 or VPE message box directly without interchanging the shorts
	7270:
     p->u0x01020304 0x01020304
     p->u0x00010002 0x00010002
     p->u0x0102 0x00AA
     p->arr_tReal[0] 0x0102       p->arr_tReal[1] 0x00CC       p->arr_tReal[2] 0x00BB       p->arr_tReal[3] 0x0000
     Result: Apparently the C55 exchanges the odd and even addresses of the shorts

	7330:
     p->u0x01020304 0x01020304
     p->u0x00010002 0x00010002
     p->u0x0102 0x0102
     p->arr_tReal[0] 0x00AA       p->arr_tReal[1] 0x00BB       p->arr_tReal[2] 0x00CC       p->arr_tReal[3] 0x00DD
     Result: Direct reading works
*/
}
#endif

#ifndef __TMS320C55X__ 
unsigned int CombineHiLoTo32Bit( unsigned short lo, unsigned short hi )
{
	unsigned int 	lo32		= (unsigned int)lo; 	
	unsigned int 	hi32		= (unsigned int)hi; 	
	
	return ( hi32 << 16 ) | lo32;
}
#endif

#endif /* #ifdef NUM_EC_INSTANCES */
