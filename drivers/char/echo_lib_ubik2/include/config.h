#ifndef CONFIG_H_INCLUDED
#define CONFIG_H_INCLUDED

#define COMMIT_CHECK							1

// tests
#	define TWIDDLE_FILTER_ADAPTATION			0
#	define NLP_ALWAYS_OFF						0
#	define ENHANCE_ECHO							0
#	define RUN_EC_BUT_DONT_CANCEL				0
#	define IGNORE_STATE_MACHINE					0
#	define COMPILE_PLAYGROUND					0
#	define CHECK_OPTIMIZED_AVM_FFT				0
#	define EVAL_CURRENT_POWERS__NO_AVG			0
#	define RESET_DURING_CALL					0
#	define NO_DIVISION							0
#	define BRUTAL_RESET							0
#	define SUPPRESS_COPY_ACT_TO_EXP				0
#	define 		SCHEDULED_RESET_EXPLORE_DELAY		0
#	define DUBIOUS_SECURITY_RESET				0 	// This causes trouble
#	define NO_RESET_ON_BAD_ACTIVE_FILTER		0
#	define AVG_WHEN_DETECTING_ANALYSABLE		0
#	define NO_EXLUSION_OF_CONST_SIGNALS			1
#	define DONT_USE_OPTIMIZED_AVM_FFT			0
#	define CALC_ENERGY_64_SAMPLE_BLOCKS_TX		0
#	define CALC_ENERGY_64_SAMPLE_BLOCKS_RX		0
#	define QUICK_WAIT_FOR_ANALYSABLE			1
#	define MUTE_EC_DURING_DIALTONE				0
#	define DESTROY_COEFS_ON_DIALTONE			0
#	define WAIT_FOR_ANALYSABLE_NEW_CALL			1
#	define SUBTRACT_DC_OFFSET_EXPAVG			0
#	define SUBTRACT_DC_OFFSET					1
#	define JOKER_POWER							0
#	define ERRSTAB_4BYTE_ALIGNED				1
#	define TMP_TEST								0
#	define SET_OUTPUT_SIGNAL_TO_ZERO			0
#	define EXPLORE_PCMA							0
#	define TWIDDLE_PARTIAL_UPDATE_SHIFT 		0
#	define TWIDDLE_TXTHRESH 					0


// analyse
#	define EXPLORE_DC_OFFSET					0
#	define SEARCH_CMD_NULL_POINTER				0
#	define EXPLORE_ENDIANESS					0
#	define EXPLORE_ENDIANESS_C55_OFF			1

// output
#	define OUTPUT_FILTER_COEFS_EDIT				0
#	define OUTPUT_FOR_ONE_CODECCHAN_ONLY_EDIT	0
#	define MIPS_OUTPUT_FILTER_COEFS_C55_EDIT 	0
#	define OUTPUT_AWK_LINE_EDIT					0
#	define AWK_SELECT_CODEC_CHANNEL_EDIT		0
#	define SM_OUTPUT_EDIT						0
#	define OUTPUT_EVENTS_EDIT					0
#	define OUTPUT_ENTRY_EXIT_EDIT				0
#	define BUILD_SUPPORT_VERSION				0
#	define AUTOCORR_OUTPUT						0
#	define C55_NO_TIMESTAMP_EDIT				1
#	define C55_NO_UNWANTED_NEWLINE_EDIT			1
#	define PETERS_SILENCE_EDIT					1
#	define SOCKET_SNIFFER_NO_SIM				0
#	define SNIFF_TX_RX_FOR_WNLMS				0
#	define SNIFF_TX_EDIT						1 	// changed by SOCKET_SNIFFER_NO_SIM
#	define SNIFF_RX_EDIT						1 	// changed by SOCKET_SNIFFER_NO_SIM
#	define SNIFF_EX_EDIT						1 	// changed by SOCKET_SNIFFER_NO_SIM
#	define SNIFF_EX_WNLMS_EDIT					1 	// changed by SOCKET_SNIFFER_NO_SIM
#	define SNIFF_ENERGY_IN_WINDOW_EDIT			1 	// changed by SOCKET_SNIFFER_NO_SIM
#	define SNIFF_FILTERED_EN_IN_WIN_EDIT		0 	// changed by SOCKET_SNIFFER_NO_SIM
#	define DEBUG_VPELINK						0

// WNLMS, PNLMS
#	define TEST_WNLMS							0
#	define USE_WNLMS_RESULT						0
#	define USE_PNLMS							0
#	define ALLOW_64_BIT_DIVISION				0
#	define TWIDDLE_DTD_THRES					1
#	define TWIDDLE_NO_DIV_BY_ZERO				1
#	define TWIDDLE_DO_COPY						0
#	define PRINT_WNLMS_COEFS					0
#	define OUTPUT_WNLMS_COEFS					0

// history
#	define ORIG_FALSE_CED						1


#undef NLP				// Fritz-Box mit NLP
#define NLP				// Profi-Voip mit Postfilter

#ifdef NLP
#	define CND_NLP( X )					X
#else
#	define CND_NLP( X )
#endif


#if defined(__TMS320C55X__)
#	define CND_SM( X )			X
#else
#	define CND_SM( X )
#endif

#if defined(__TMS320C55X__) || defined(VPE_LIB)
#	define C55_OR_VPE		1
#endif


#if COMMIT_CHECK
#	define OUTPUT_FILTER_COEFS				0
#	define OUTPUT_FOR_ONE_CODECCHAN_ONLY	0
#	define MIPS_OUTPUT_FILTER_COEFS_C55		0
#	define OUTPUT_AWK_LINE					0
#	define AWK_SELECT_CODEC_CHANNEL			0
#	define SM_OUTPUT						0
#	define OUTPUT_EVENTS					0
#	define OUTPUT_ENTRY_EXIT				0
#	define C55_NO_TIMESTAMP					0
#	define C55_NO_UNWANTED_NEWLINE			1
#	define PETERS_SILENCE					0
#else
#	define OUTPUT_FILTER_COEFS				OUTPUT_FILTER_COEFS_EDIT
#	define OUTPUT_FOR_ONE_CODECCHAN_ONLY	OUTPUT_FOR_ONE_CODECCHAN_ONLY_EDIT
#	ifdef C55_OR_VPE
#		define MIPS_OUTPUT_FILTER_COEFS_C55		0
#	else
#		define MIPS_OUTPUT_FILTER_COEFS_C55		MIPS_OUTPUT_FILTER_COEFS_C55_EDIT
#	endif
#	define OUTPUT_AWK_LINE					OUTPUT_AWK_LINE_EDIT
#	define AWK_SELECT_CODEC_CHANNEL			AWK_SELECT_CODEC_CHANNEL_EDIT
#	define SM_OUTPUT						SM_OUTPUT_EDIT
#	define OUTPUT_EVENTS					OUTPUT_EVENTS_EDIT
#	define OUTPUT_ENTRY_EXIT				OUTPUT_ENTRY_EXIT_EDIT
#	define C55_NO_TIMESTAMP					C55_NO_TIMESTAMP_EDIT
#	define C55_NO_UNWANTED_NEWLINE			C55_NO_UNWANTED_NEWLINE_EDIT
#	define PETERS_SILENCE					PETERS_SILENCE_EDIT
#endif



#ifdef NDEBUG
#	if OUTPUT_FILTER_COEFS
#		error OUTPUT_FILTER_COEFS incompatible with NDEBUG
#	endif
#	if OUTPUT_AWK_LINE
#		error OUTPUT_AWK_LINE incompatible with NDEBUG
#	endif
#endif

#if defined(__TMS320C55X__)
#	if OUTPUT_AWK_LINE && SM_OUTPUT
#		error OUTPUT_AWK_LINE && SM_OUTPUT required too much space in the .const section
#		error You could try this out
#	endif
#endif

#if EXPLORE_DC_OFFSET && !SUBTRACT_DC_OFFSET
#	error  EXPLORE_DC_OFFSET && !SUBTRACT_DC_OFFSET does not make sense
#endif

#if OUTPUT_WNLMS_COEFS && !TEST_WNLMS
#		error OUTPUT_WNLMS_COEFS incompatible with TEST_WNLMS
#endif

#if OUTPUT_FILTER_COEFS
#	ifdef C55_OR_VPE
#		define	PRINT_PROPOSED_FILTER_COEFS( X )	C55_SendProposedFilterCoefsToMessageBox X
#		define	PRINT_ACTIVE_FILTER_COEFS( X )		C55_SendActiveFilterCoefsToMessageBox X
#	elif defined(__KERNEL__)
#		define	PRINT_PROPOSED_FILTER_COEFS( X )	MIPS_PrintProposedFilterCoefs X
#		define	PRINT_ACTIVE_FILTER_COEFS( X )		MIPS_PrintActiveFilterCoefs X
#	elif defined(ECHO_TEST)
#		define	PRINT_PROPOSED_FILTER_COEFS( X )	MIPS_PrintProposedFilterCoefs X
#		define	PRINT_ACTIVE_FILTER_COEFS( X )		MIPS_PrintActiveFilterCoefs X
#	endif
#else
#	define	PRINT_PROPOSED_FILTER_COEFS( X )		PrintProposedFilterCoefs_Dummy X
#	define	PRINT_ACTIVE_FILTER_COEFS( X )
#endif

#if OUTPUT_WNLMS_COEFS
#	if defined(__TMS320C55X__)
#	elif defined(__KERNEL__)
#		define	PRINT_WNLMS_FILTER_COEFS( X )		MIPS_Print_WNLMS_FilterCoefs X
#	elif defined(ECHO_TEST)
#		define	PRINT_WNLMS_FILTER_COEFS( X )		MIPS_Print_WNLMS_FilterCoefs X
#	endif
#else
#	define	PRINT_WNLMS_FILTER_COEFS( X )
#endif


#define CALC_ENERGY_64_SAMPLE_BLOCKS	( CALC_ENERGY_64_SAMPLE_BLOCKS_TX || CALC_ENERGY_64_SAMPLE_BLOCKS_RX )

#if CALC_ENERGY_64_SAMPLE_BLOCKS
#	define	CND_CALC_ENERGY_64_SAMPLE_BLOCKS( X ) 	X
#else
#	define	CND_CALC_ENERGY_64_SAMPLE_BLOCKS( X )
#endif

#if CALC_ENERGY_64_SAMPLE_BLOCKS_TX
#	define	CND_CALC_ENERGY_64_SAMPLE_BLOCKS_TX( X ) 	X
#else
#	define	CND_CALC_ENERGY_64_SAMPLE_BLOCKS_TX( X )
#endif

#if CALC_ENERGY_64_SAMPLE_BLOCKS_RX
#	define	CND_CALC_ENERGY_64_SAMPLE_BLOCKS_RX( X ) 	X
#else
#	define	CND_CALC_ENERGY_64_SAMPLE_BLOCKS_RX( X )
#endif

#if SEARCH_CMD_NULL_POINTER
#	define	CND_SEARCH_CMD_NULL_POINTER( X ) 	X
#else
#	define	CND_SEARCH_CMD_NULL_POINTER( X )
#endif

#if ( CALC_ENERGY_64_SAMPLE_BLOCKS_RX && CALC_ENERGY_64_SAMPLE_BLOCKS_TX )
#	error CALC_ENERGY_64_SAMPLE_BLOCKS_RX && CALC_ENERGY_64_SAMPLE_BLOCKS_TX
#endif

#if MUTE_EC_DURING_DIALTONE
#	define	CND_MUTE_EC_ON_DIALTONE( X ) 	X
#else
#	define	CND_MUTE_EC_ON_DIALTONE( X )
#endif

#if defined(EC_MEASUREDELAY) && defined(EC_STAT)
#	define	CND_EC_MEASUREDELAY( X ) 	X
#else
#	define	CND_EC_MEASUREDELAY( X )
#endif

#if EXPLORE_ENDIANESS
#	define	CND_EXPLORE_ENDIANESS( X ) 	X
#else
#	define	CND_EXPLORE_ENDIANESS( X )
#endif

#if defined(__TMS320C55X__) && EXPLORE_ENDIANESS_C55_OFF
#	define EXPLORE_ENDIANESS_C55		0
#else
#	define EXPLORE_ENDIANESS_C55		1
#endif


#ifdef ECHO_TEST
#	define SOCKET_SNIFFER 		0
#else
#	define SOCKET_SNIFFER 		SOCKET_SNIFFER_NO_SIM
#endif

#if SCHEDULED_RESET_EXPLORE_DELAY
#	define	CND_SCHEDULED_RESET_EXPLORE_DELAY( X ) 	X
#else
#	define	CND_SCHEDULED_RESET_EXPLORE_DELAY( X )
#endif



#if SOCKET_SNIFFER
#		define SNIFF_TX					SNIFF_TX_EDIT
#		define SNIFF_RX			    	SNIFF_RX_EDIT
#		define SNIFF_EX			    	SNIFF_EX_EDIT
#		define SNIFF_EX_WNLMS	    	SNIFF_EX_WNLMS_EDIT
#		define SNIFF_ENERGY_IN_WINDOW	SNIFF_ENERGY_IN_WINDOW_EDIT
#		define SNIFF_FILTERED_EN_IN_WIN SNIFF_FILTERED_EN_IN_WIN_EDIT
#else
#		define SNIFF_TX					0
#		define SNIFF_RX			    	0
#		define SNIFF_EX			    	0
#		define SNIFF_EX_WNLMS	    	0
#		define SNIFF_ENERGY_IN_WINDOW	0
#		define SNIFF_FILTERED_EN_IN_WIN 0
#endif

#if TEST_WNLMS && USE_PNLMS
#	error You can not use both TEST_WNLMS and USE_PNLMS
#endif


#if OUTPUT_AWK_LINE
#	define 	AWK_SET_PRINT( X, Y )		AwkSetPrint( 	X, Y )
#	define 	AWK_SET( X, Y )				AwkSet( 		X, Y )
#	define	CND_AWK_LINE( X ) 			X
#else
#	define 	AWK_SET_PRINT( X, Y)
#	define	CND_AWK_LINE( X )
#	define 	AWK_SET( X, Y )
#endif


#endif /* CONFIG_H_INCLUDED */

