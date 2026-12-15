#ifndef COMMIT_CHECK_H_INCLUDED
#define COMMIT_CHECK_H_INCLUDED

// Command to generate the code
//#	if !( NLP_ALWAYS_OFF						== 0 )
//#		error NLP_ALWAYS_OFF
//#	endif
// from NLP_ALWAYS_OFF
//		:%s/\(.*\)/#\tif !( \1\t\t\t\t\t\t\t\t== 0 )\r#\t\terror \1\r#\tendif

#if COMMIT_CHECK
#	ifndef NDEBUG
#		error NDEBUG
#	endif
#	if !( NLP_ALWAYS_OFF						== 0 )
#		error NLP_ALWAYS_OFF
#	endif
#	if !( ENHANCE_ECHO							== 0 )
#		error ENHANCE_ECHO
#	endif
#	if !( RUN_EC_BUT_DONT_CANCEL				== 0 )
#		error RUN_EC_BUT_DONT_CANCEL
#	endif
#	if !( IGNORE_STATE_MACHINE					== 0 )
#		error IGNORE_STATE_MACHINE
#	endif
#	if !( COMPILE_PLAYGROUND					== 0 )
#		error COMPILE_PLAYGROUND
#	endif
#	if !( CHECK_OPTIMIZED_AVM_FFT				== 0 )
#		error CHECK_OPTIMIZED_AVM_FFT
#	endif
#	if !( EVAL_CURRENT_POWERS__NO_AVG			== 0 )
#		error EVAL_CURRENT_POWERS__NO_AVG
#	endif
#	if !( RESET_DURING_CALL						== 0 )
#		error RESET_DURING_CALL
#	endif
#	if !( NO_DIVISION							== 0 )
#		error NO_DIVISION
#	endif
#	if !( BRUTAL_RESET							== 0 )
#		error BRUTAL_RESET
#	endif
#	if !( SUPPRESS_COPY_ACT_TO_EXP				== 0 )
#		error SUPPRESS_COPY_ACT_TO_EXP
#	endif
#	if !( SCHEDULED_RESET_EXPLORE_DELAY			== 0 )
#		error SCHEDULED_RESET_EXPLORE_DELAY
#	endif
#	if !( DUBIOUS_SECURITY_RESET				== 0 )
#		error DUBIOUS_SECURITY_RESET
#	endif
#	if !( NO_RESET_ON_BAD_ACTIVE_FILTER			== 0 )
#		error NO_RESET_ON_BAD_ACTIVE_FILTER
#	endif
#	if !( AVG_WHEN_DETECTING_ANALYSABLE			== 0 )
#		error AVG_WHEN_DETECTING_ANALYSABLE
#	endif
#	if !( NO_EXLUSION_OF_CONST_SIGNALS			== 1 )
#		error NO_EXLUSION_OF_CONST_SIGNALS
#	endif
#	if !( DONT_USE_OPTIMIZED_AVM_FFT			== 0 )
#		error DONT_USE_OPTIMIZED_AVM_FFT
#	endif
#	if !( CALC_ENERGY_64_SAMPLE_BLOCKS_TX		== 0 )
#		error CALC_ENERGY_64_SAMPLE_BLOCKS_TX
#	endif
#	if !( CALC_ENERGY_64_SAMPLE_BLOCKS_RX		== 0 )
#		error CALC_ENERGY_64_SAMPLE_BLOCKS_RX
#	endif
#	if !( QUICK_WAIT_FOR_ANALYSABLE				== 1 )
#		error QUICK_WAIT_FOR_ANALYSABLE
#	endif
#	if !( MUTE_EC_DURING_DIALTONE				== 0 )
#		error MUTE_EC_DURING_DIALTONE
#	endif
#	if !( DESTROY_COEFS_ON_DIALTONE				== 0 )
#		error DESTROY_COEFS_ON_DIALTONE
#	endif
#	if !( WAIT_FOR_ANALYSABLE_NEW_CALL			== 1 )
#		error WAIT_FOR_ANALYSABLE_NEW_CALL
#	endif
#	if !( SUBTRACT_DC_OFFSET_EXPAVG				== 0 )
#		error SUBTRACT_DC_OFFSET_EXPAVG
#	endif
#	if !( SUBTRACT_DC_OFFSET					== 1 )
#		error SUBTRACT_DC_OFFSET
#	endif
#	if !( ERRSTAB_4BYTE_ALIGNED					== 1 )
#		error ERRSTAB_4BYTE_ALIGNED
#	endif
#	if !( ERRSTAB_4BYTE_ALIGNED					== 1 )
#		error ERRSTAB_4BYTE_ALIGNED
#	endif
#	if !( TMP_TEST								== 0 )
#		error TMP_TEST	
#	endif
#	if !( SET_OUTPUT_SIGNAL_TO_ZERO				== 0 )
#		error SET_OUTPUT_SIGNAL_TO_ZERO	
#	endif
#	if !( EXPLORE_PCMA							== 0 )
#		error EXPLORE_PCMA
#	endif
#	if !( JOKER_POWER							== 0 )
#		error JOKER_POWER
#	endif
#	if !( EXPLORE_DC_OFFSET						== 0 )
#		error EXPLORE_DC_OFFSET
#	endif
#	if !( SEARCH_CMD_NULL_POINTER				== 0 )
#		error SEARCH_CMD_NULL_POINTER
#	endif
#	if !( EXPLORE_ENDIANESS						== 0 )
#		error EXPLORE_ENDIANESS
#	endif
#	if !( EXPLORE_ENDIANESS_C55_OFF				== 1 )
#		error EXPLORE_ENDIANESS_C55_OFF
#	endif
#	if !( OUTPUT_FILTER_COEFS					== 0 )
#		error OUTPUT_FILTER_COEFS
#	endif
#	if !( MIPS_OUTPUT_FILTER_COEFS_C55			== 0 )
#		error MIPS_OUTPUT_FILTER_COEFS_C55
#	endif
#	if !( OUTPUT_AWK_LINE						== 0 )
#		error OUTPUT_AWK_LINE
#	endif
#	if !( AWK_SELECT_CODEC_CHANNEL				== 0 )
#		error AWK_SELECT_CODEC_CHANNEL
#	endif
#	if !( SM_OUTPUT								== 0 )
#		error SM_OUTPUT
#	endif
#	if !( OUTPUT_EVENTS							== 0 )
#		error OUTPUT_EVENTS
#	endif
#	if !( OUTPUT_ENTRY_EXIT						== 0 )
#		error OUTPUT_ENTRY_EXIT
#	endif
#	if !( BUILD_SUPPORT_VERSION					== 0 )
#		error BUILD_SUPPORT_VERSION
#	endif
#	if !( AUTOCORR_OUTPUT						== 0 )
#		error AUTOCORR_OUTPUT
#	endif
#	if !( C55_NO_TIMESTAMP						== 0 )
#		error C55_NO_TIMESTAMP
#	endif
#	if !( C55_NO_UNWANTED_NEWLINE				== 1 )
#		error C55_NO_UNWANTED_NEWLINE
#	endif
#	if !( PETERS_SILENCE						== 0 )
#		error PETERS_SILENCE
#	endif
#	if !( SOCKET_SNIFFER_NO_SIM					== 0 )
#		error SOCKET_SNIFFER_NO_SIM
#	endif
#	if !( SNIFF_TX_RX_FOR_WNLMS					== 0 )
#		error SNIFF_TX_RX_FOR_WNLMS
#	endif
#	if !( SNIFF_TX_EDIT							== 1 )
#		error SNIFF_TX_EDIT
#	endif
#	if !( SNIFF_RX_EDIT							== 1 )
#		error SNIFF_RX_EDIT
#	endif
#	if !( SNIFF_EX_EDIT							== 1 )
#		error SNIFF_EX_EDIT
#	endif
#	if !( SNIFF_EX_WNLMS_EDIT					== 1 )
#		error SNIFF_EX_WNLMS_EDIT
#	endif
#	if !( SNIFF_ENERGY_IN_WINDOW_EDIT			== 1 )
#		error SNIFF_ENERGY_IN_WINDOW_EDIT
#	endif
#	if !( SNIFF_FILTERED_EN_IN_WIN_EDIT			== 0 )
#		error SNIFF_FILTERED_EN_IN_WIN_EDIT
#	endif
#	if !( DEBUG_VPELINK							== 0 )
#		error DEBUG_VPELINK
#	endif
#	if !( TEST_WNLMS							== 0 )
#		error TEST_WNLMS
#	endif
#	if !( USE_WNLMS_RESULT						== 0 )
#		error USE_WNLMS_RESULT
#	endif
#	if !( USE_PNLMS								== 0 )
#		error ALLOW_64_BIT_DIVISION
#	endif
#	if !( TWIDDLE_DTD_THRES						== 1 )
#		error TWIDDLE_DTD_THRES
#	endif
#	if !( TWIDDLE_NO_DIV_BY_ZERO				== 1 )
#		error TWIDDLE_NO_DIV_BY_ZERO
#	endif
#	if !( TWIDDLE_DO_COPY						== 0 )
#		error TWIDDLE_DO_COPY
#	endif
#	if !( PRINT_WNLMS_COEFS						== 0 )
#		error PRINT_WNLMS_COEFS
#	endif
#	if !( OUTPUT_WNLMS_COEFS					== 0 )
#		error OUTPUT_WNLMS_COEFS
#	endif
#endif

#endif

