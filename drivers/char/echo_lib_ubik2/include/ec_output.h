#ifndef EC_OUTPUT_H_INCLUDED
#define EC_OUTPUT_H_INCLUDED

#include "config.h"
#include "ffttypes.h"
#include "ec_types.h"
#include "ecdebug.h"

#define CODEC_CHANNEL_NOT_YET_DEFINED_C55 		13
#define NUM_CODEC_CHANNELS_C55					CODEC_CHANNEL_NOT_YET_DEFINED_C55 + 1
#define CODEC_CHANNEL_NOT_YET_DEFINED_VPE		6
#define NUM_CODEC_CHANNELS_VPE					CODEC_CHANNEL_NOT_YET_DEFINED_VPE + 1
#define CODEC_CHANNEL_NOT_YET_DEFINED_MIPS		8
#define NUM_CODEC_CHANNELS_MIPS					CODEC_CHANNEL_NOT_YET_DEFINED_MIPS + 1
#define CODEC_CHANNEL_NOT_YET_DEFINED_ARM		13
#define NUM_CODEC_CHANNELS_ARM					CODEC_CHANNEL_NOT_YET_DEFINED_ARM + 1
#define CODEC_CHANNEL_NOT_YET_DEFINED_SIM		1
#define NUM_CODEC_CHANNELS_SIM					CODEC_CHANNEL_NOT_YET_DEFINED_SIM + 1

#if defined(__TMS320C55X__) && !defined(ECHO_SIM)
#	define DSP_NAME									"C55"
#	define PLHV( X )								PLHPrintVerbose_FLMS( X );
#	define CODEC_CHANNEL_NAMES 						CodecChannelNames_C55
#	define CODEC_CHANNEL_NOT_YET_DEFINED			CODEC_CHANNEL_NOT_YET_DEFINED_C55
#elif defined(CONFIG_MIPS)
#	if defined(VPE_LIB)
#		define DSP_NAME								"VPE"
#		define PLHV( X )							PLHPrintVerbose_FLMS( X );
#		define CODEC_CHANNEL_NAMES 					CodecChannelNames_VPE
#		define CODEC_CHANNEL_NOT_YET_DEFINED		CODEC_CHANNEL_NOT_YET_DEFINED_VPE
#	else
#		define DSP_NAME								"MIPS"
#		define PLHV( X )							PLHPrintVerbose_FLMS( X );
#		define CODEC_CHANNEL_NAMES 					CodecChannelNames_MIPS
#		define CODEC_CHANNEL_NOT_YET_DEFINED		CODEC_CHANNEL_NOT_YET_DEFINED_MIPS
#	endif
#elif defined(CONFIG_ARM)
#	define DSP_NAME									"ARM"
#	define PLHV( X )								PLHPrintVerbose_FLMS( X );
#	define CODEC_CHANNEL_NAMES 						CodecChannelNames_MIPS
#	define CODEC_CHANNEL_NOT_YET_DEFINED			CODEC_CHANNEL_NOT_YET_DEFINED_ARM
#elif defined(ECHO_TEST)
#	define DSP_NAME									"SIM"
#	define PLHV( X )								PLHPrintVerbose_FLMS( X );
#	define CODEC_CHANNEL_NAMES 						CodecChannelNames_SIM
#	define CODEC_CHANNEL_NOT_YET_DEFINED			CODEC_CHANNEL_NOT_YET_DEFINED_SIM
#elif !defined(DSP_NAME)
#error unkown DSP
#endif

#if !defined(NDEBUG)
	extern const unsigned char *	CodecChannelNames_C55[];
	extern const unsigned char *	CodecChannelNames_VPE[];
	extern const unsigned char *	CodecChannelNames_MIPS[];
	extern const unsigned char * 	CodecChannelNames_SIM[];
#endif


#	define PLH						PLHPrint();

#if defined(__TMS320C55X__) && !defined(ECHO_SIM)
#	define FMTS_TREAL2		"% -8ld"
#	define FMTS_MINTREAL2	"%8ld"
#	define FMTS_TREAL2_1	"%1ld"
#	define FMTS_TREAL2_2	"%2ld"
#	define FMTS_TREAL2_4	"%4ld"
#	define FMTS_TREAL2_6	"%6ld"
#	define FMTS_TREAL2_8	"%8ld"
#	define FMTS_TREAL2_10	"%10ld"
#	define X8				"0x%08lx"
#	define D8				"%ld"
#else
#	define FMTS_TREAL2		"%8d"
#	define FMTS_MINTREAL2	"% -8d"
#	define FMTS_TREAL2_1	"%1d"
#	define FMTS_TREAL2_2	"%2d"
#	define FMTS_TREAL2_4	"%4d"
#	define FMTS_TREAL2_6	"%6d"
#	define FMTS_TREAL2_8	"%8d"
#	define FMTS_TREAL2_10	"%10d"
#	define X8				"0x%08x"
#	define D8				"%d"
#endif

#define FMTS_TREAL_1	"%1d"
#define FMTS_TREAL_2	"%2d"
#define FMTS_TREAL_4	"%4d"
#define FMTS_TREAL_6	"%6d"
#define FMTS_TREAL_8	"%8d"
#define FMTS_TREAL_10	"%10d"

#ifdef NDEBUG
#	define pnts( X )
#	define pntsn( X )
#	define pntf( )
#	define pntfN( )
#	define pntnl
#	define pntfsn( X )
#	define pnttab()
#else
#	define pnts( X )			EC_DBG(( #X " "));
#	define pntsn( X )			EC_DBG(( #X " \n" ));
#	define pntf( )				EC_DBG(( "%s() ", __FUNCTION__ ));
#	define pntfN( )				EC_DBG(( "%s()\n", __FUNCTION__ ));
#	define pntnl				EC_DBG(("\n"));
#	define pntfsn( X )			pntf(); EC_DBG(( #X " \n" ));
#	define pnttab()				EC_DBG(("     "));
#endif


// print macros with function names
#define PNTX8( 		x )			EC_DBG(("%s 0x%08x  ", 	#x, x ))
#define PNTX8L( 	x )			EC_DBG(("%s 0x%08lx  ", #x, x ))
#define PNTX4( 		x )			EC_DBG(("%s 0x%04x  ", 	#x, x ))
#define PNTX2( 		x )			EC_DBG(("%s 0x%02x  ", 	#x, x ))
#define PNTX8N( 	x )			EC_DBG(("%s 0x%08x\n", 	#x, x ))
#define PNTX4N( 	x )			EC_DBG(("%s 0x%04x\n", 	#x, x ))
#define PNTX2N( 	x )			EC_DBG(("%s 0x%02x\n", 	#x, x ))
#define PNTX8LN(	x )			EC_DBG(("%s 0x%08lx\n", #x, x ))
#define PNT6( 		x ) 		EC_DBG(("%s %-6d", 		#x, x ))
#define PNT6L( 		x ) 		EC_DBG(("%s % 6ld", 	#x, x ))
#define PNT6LN( 	x ) 		EC_DBG(("%s % 6ld  \n", #x, x ))
#define PNT8( 		x ) 		EC_DBG(("%s %-8d", 		#x, x ))
#define PNTD( 		x )			EC_DBG(("%s %d", 		#x, x ))
#define PNT6N( 		x ) 		EC_DBG(("%s %-6d\n", 	#x, x ))
#define PNT8N( 		x ) 		EC_DBG(("%s %-8d\n", 	#x, x ))
#define PNTDN( 		x )			EC_DBG(("%s %d\n", 		#x, x ))
#define PNTL( 		x, l )		EC_DBG(("%s %"#l"d  ", 	#x, x ))
#define PNTLL( 		x, l )		EC_DBG(("%s %"#l"ld  ", #x, x ))
#define PNTLN( 		x, l )		EC_DBG(("%s %"#l"d\n", 	#x, x ))
#define PNTLLN( 	x, l )		EC_DBG(("%s %"#l"ld\n", #x, x ))

#ifdef NDEBUG
	#define pntx( 	x )
	#define pnt( 	x )
	#define pntxn( 	x )
	#define pntn( 	x )
#else
#	if defined(__TMS320C55X__)
#		define pntx( x ) 				if( sizeof( (x) ) == 1 ) 	{ PNTX4( 	x ); }\
								else 	 							{ PNTX8L( 	x ); }

#		define pnt( x )					if( sizeof( (x) ) == 1 ) 	{ PNT6( 	x ); }\
								else 	 							{ PNT6L( 	x ); }


#		define pntxn( x ) 				if( sizeof( (x) ) == 1 ) 	{ PNTX4N( 	x ); }\
								else 								{ PNTX8LN( 	x ); }


#		define pntn( x )				if( sizeof( (x) ) == 1 ) 	{ PNT6N( 	x ); }\
								else 								{ PNT6LN(	x ); }

#		define pntl( x, l ) 	if( sizeof( (x) ) == 1 ) 			{ PNTL( 	x, l );  }\
								else								{ PNTLL( 	x, l ); }

#		define pntln( x, l ) 	if( sizeof( (x) ) == 1 )			{ PNTLN( 	x, l ); }\
								else								{ PNTLLN( 	x, l ); }

#	else //if defined(__TMS320C55X__)
#		define pntx( x ) 				if( sizeof( (x) ) == 1 ) 	{ PNTX2( x ); }\
								else 	if( sizeof( (x) ) == 2 ) 	{ PNTX4( x ); }\
								else 								{ PNTX8( x ); }

#		define pnt( x )					if( sizeof( (x) ) == 2 ) 	{ PNT6( x ); }\
								else 	if( sizeof( (x) ) == 4 ) 	{ PNT8( x ); }\
								else 								{ PNTD( x ); }

#		define pntl( x, l ) 	PNTL( x, l );

#		define pntln( x, l ) 	PNTLN( x, l );

#		define pntn( x )				if( sizeof( (x) ) == 2 ) 	{ PNT6N( 	x ); }\
								else 	if( sizeof( (x) ) == 4 ) 	{ PNT8N( 	x ); }\
								else 								{ PNTDN(	x ); }

#		define pntxn( x ) 				if( sizeof( (x) ) == 1 ) 	{ PNTX2N( x ); }\
								else 	if( sizeof( (x) ) == 2 ) 	{ PNTX4N( x ); }\
								else 								{ PNTX8N( x ); }
#	endif // defined(__TMS320C55X__)
#endif


# define pntfx( 	x )			pntf(); pntx(	x )
# define pntfd( 	x )			pntf(); pnt( 	x )
# define pntfxn( 	x )			pntf(); pntxn( 	x )
# define pntfn( 	x )			pntf(); pntn( 	x )
# define pntfl( 	x, l )		pntf(); pntl( 	x, l )
# define pntfln( 	x, l )		pntf(); pntln( 	x, l )



#if SM_OUTPUT
#	if defined(__TMS320C55X__)
#		define INVALID_EVENT( 		fctName )							InvalidEvent( 		fctName );
#		define UNEXPECTED_EVENT( 	fctName, evName )					UnexpectedEvent( 	fctName, (const char *)evName );
#		define SM_PUB( 				fctName, string, ev, publisher )	SMPublish( 			fctName, (const char *)string, ev, publisher );
#		define SM_DBG( 				fctName, string, ev )				SMDebug( 			fctName, (const char *)string, ev );

#	else
#		define INVALID_EVENT( 		fctName )							InvalidEvent( 		__FUNCTION__ );
#		define UNEXPECTED_EVENT( 	fctName, evName )					UnexpectedEvent(	__FUNCTION__, (const char *)evName );
#		define SM_PUB( 				fctName, string, ev, publisher )	SMPublish( 			__FUNCTION__, (const char *)string, ev, publisher );
#		define SM_DBG( 				fctName, string, ev )				SMDebug( 			__FUNCTION__, (const char *)string, ev );

#	endif
#else
#		define INVALID_EVENT( 		fctName )
#		define UNEXPECTED_EVENT( 	fctName, evName )
#		define SM_PUB( 				fctName, string, ev, publisher )
#		define SM_DBG( 				fctName, string, ev )
#endif


#if defined(__TMS320C55X__)
#		define ADSM_PUBLISH_EVENT_QUALITY( 	s, ev, publisher )			AdSM_PublishEvent_Quality( 	s, ev, publisher );
#		define ADSM_PUBLISH_EVENT_POWER( 	s, ev, publisher )			AdSM_PublishEvent_Power( 	s, ev, publisher );
#		define ADSM_PUBLISH_EVENT( 			s, ev, publisher )			AdSM_PublishEvent( 			s, ev, publisher );
#else
#		define ADSM_PUBLISH_EVENT_QUALITY( 	s, ev, publisher )			AdSM_PublishEvent_Quality( 	s, ev, __FUNCTION__ );
#		define ADSM_PUBLISH_EVENT_POWER( 	s, ev, publisher )			AdSM_PublishEvent_Power( 	s, ev, __FUNCTION__ );
#		define ADSM_PUBLISH_EVENT( 			s, ev, publisher )			AdSM_PublishEvent( 			s, ev, __FUNCTION__ );
#endif


#if OUTPUT_ENTRY_EXIT
#	if defined(__TMS320C55X__)
#		define SME_DBG( 			fctName, string )	SMEDebug( 			fctName, (const char *)string );
#	else
#		define SME_DBG( 			fctName, string )	SMEDebug( 			__FUNCTION__, string );
#	endif
#else
#		define SME_DBG( 			fctName, string )
#endif

#if defined(__TMS320C55X__)
#	define EC_DBG_SHORT( sShort, sLong )	EC_DBG(( sShort ))
#else
#	define EC_DBG_SHORT( sShort, sLong )	EC_DBG(( sLong ))
#endif


#define LIFE_SIGN( logN, string )\
		{\
			static int 	cnt	= 0;\
			cnt++;\
			if( !( cnt & ( ( 1 << logN ) - 1 ) ) )\
			{\
				EC_DBG( ( string ) );\
			}\
		}\

#if defined(__KERNEL__) || defined(ECHO_TEST)
	unsigned short 	 GetUnkownCodecChannel_MIPS( void );
#endif

#if OUTPUT_FILTER_COEFS || MIPS_OUTPUT_FILTER_COEFS_C55
	//void PrintECCoefs_FLMS( 	const COMPLEX * E,	unsigned short bKanal, const unsigned char * codecChannelName, tReal2 t_ms );
	void PrintECCoefs_FLMS( 	const COMPLEX * E,	const ECVARS * p, const unsigned char * codecChannelName );
#endif

#if  OUTPUT_WNLMS_COEFS
	//void PrintECCoefs_WNLMS( 	const tReal2 * h_b,	unsigned short bKanal, unsigned int codecChannel, tReal2 t_ms );
	void PrintECCoefs_WNLMS( const tReal2 * h_b, const ECVARS * p );
#endif

#if OUTPUT_FILTER_COEFS
#	ifdef C55_OR_VPE
		void C55_SendProposedFilterCoefsToMessageBox( 	ECVARS * p, const COMPLEX * E );
		void C55_SendActiveFilterCoefsToMessageBox( 	ECVARS * p );
#	endif
#	if defined(__KERNEL__) || defined(ECHO_TEST)
		void MIPS_PrintActiveFilterCoefs( 				ECVARS * p );
#	endif
#else
	void PrintProposedFilterCoefs_Dummy( ECVARS * p, const COMPLEX * E );
#endif // OUTPUT_FILTER_COEFS

#if OUTPUT_WNLMS_COEFS
#	if  defined(__KERNEL__) || defined(ECHO_TEST)
		void MIPS_Print_WNLMS_FilterCoefs( ECVARS * p );
#	endif
#endif

#if OUTPUT_FILTER_COEFS && ( defined(__KERNEL__) || defined(ECHO_TEST) )
	void MIPS_PrintProposedFilterCoefs( 				ECVARS * p, const COMPLEX * E );
#endif


#if OUTPUT_AWK_LINE
	void 			AwkLinePrint( 	AwkLine * a );
#endif


#if SM_OUTPUT
	void						AdSM_PrintMarker( void );
#endif

struct INT_ECHO_FLMS_;

struct ecvars;

#if ( OUTPUT_FILTER_COEFS || OUTPUT_WNLMS_COEFS ) && ( defined(__KERNEL__) || defined(ECHO_TEST) )
	tReal2 GetTime_intecho_ms( INT_ECHO_FLMS *pEC );
#endif

void 						PrintBuild( 			void );
#if !defined(NDEBUG)
void 						PrintEchoChannelInfo( 		unsigned short codecChannel );
void 						PrintEchoChannelInfo_Coefs( const unsigned char * codecChannelName );
#else/*--- #if !defined(NDEBUG) ---*/
#define PrintEchoChannelInfo(codecChannel )
#endif/*--- #else ---*//*--- #if !defined(NDEBUG) ---*/
#if SM_OUTPUT
	void 						InvalidEvent( 			const char * fct );
	void 						UnexpectedEvent( 		const char * fct, const char * name );
	void 						SMDebug( 				const char * fct, const char * string, const Event * ev );
	void 						SMPublish( 				const char * fct, const char * string, const Event * ev, const char * publisher );
	void 						SMEDebug( 				const char * fct, const char * string );
#endif
void 						PLHPrint(				void );
void 						PLHPrintVerbose_FLMS( 	unsigned short codecChannel );
void 						PLHPrintVerbose_WNLMS( 	unsigned short codecChannel );

#if OUTPUT_FOR_ONE_CODECCHAN_ONLY
	int	IsNotDesiredCodecChannel( unsigned short codecChannel );
#endif

#ifndef C55_OR_VPE
	tReal2 NeutralizeEndianess( const tReal2 * p, unsigned short bDSPIsC55, unsigned short bDSPIsBigEndian );
#endif

#if EXPLORE_ENDIANESS
	void DetermineEndianess( 	void );
	void ExploreEndianess_Init(	ECVARS *p );
	void ExploreEndianess( 		void );
	void ExploreEndianess_ReadMessageBox( ECVARS * p );
#endif

#ifndef __TMS320C55X__
	unsigned int CombineHiLoTo32Bit( unsigned short lo, unsigned short hi );
#endif

unsigned short BIAmC55( void );
unsigned short BIAmBigEndian( void );


#endif	// EC_OUTPUT_H_INCLUDED
