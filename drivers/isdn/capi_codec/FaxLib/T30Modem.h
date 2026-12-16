/*================================================================================*\
\*================================================================================*/
#ifndef T30MODEM_H
#define	T30MODEM_H
#ifdef __KERNEL__
#include <linux/string.h>

#include <linux/module.h>
#include <linux/version.h>

#include <linux/kernel.h>
#include <linux/slab.h>

#define CONFIG_FOR_CHECK_IN		1		// edit this!

#if CONFIG_FOR_CHECK_IN
#	define ACTIVATE_MESSAGES	0		// don't touch!
#else
#	define ACTIVATE_MESSAGES	1		// don't touch!
#endif

#if ACTIVATE_MESSAGES
#define DBG_TRC(args...)	printk(args)    //*--- printk ist wenn ubik2-Treiber geladen standardgemaess umgebogen (cat /dev/debug) ---*/
#define infomsg(args...)	printk(args)    /*--- printk ist wenn ubik2-Treiber geladen standardgemaess umgebogen (cat /dev/debug) ---*/
//#define assert(a)			if(!(a)) infomsg("assert(%s) %s:%u\n", #a,  __FILE__, __LINE__)
//#define msgNoArg( a )		msgNoArg_( a )
#define assert(a)
#define msgNoArg( a )		
#else   // ACTIVATE MESSAGES
#define DBG_TRC(args...)
#define infomsg(args...)
#define assert(a)
#define msgNoArg( a )		

#endif  // ACTIVATE MESSAGES



#define malloc(a) kmalloc(a, GFP_ATOMIC)
#define free(a)	  kfree(a)
#else   // #ifdef __KERNEL__

#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <malloc.h>
#define DBG_TRC	     printf
#define infomsg		 printf
#endif // #ifdef __KERNEL__




#define AQ_SETPOINT		1024
#define MAXLOOPS		 100
#define MAX_LINE_LEN    1728

#define FAX1_SetTimer( a, msec ) FAX_SetTimer( a, 0, msec )
#define FAX2_SetTimer( a, msec ) FAX_SetTimer( a, 1, msec )
#define FAX3_SetTimer( a, msec ) FAX_SetTimer( a, 2, msec )
#define FAX1_ResetTimer( a )	 FAX_ResetTimer( a, 0 )
#define FAX2_ResetTimer( a )	 FAX_ResetTimer( a, 1 )
#define FAX3_ResetTimer( a )	 FAX_ResetTimer( a, 2 )


#if CONFIG_FOR_CHECK_IN
// output
#	define USE_VERBOSE_MESSAGES						0	// don't touch
#	define  ECM_DEBUG                               0   // don't touch                               

// features
#	define ROBUST_ENDIANESS							1	// don't touch

// tests
#	define TEST_EOR									0	// don't touch
#	define TEST_TX_ECM								0	// don't touch
#	define TEST_RX_ECM								0	// don't touch
#	define TEST_SEND_UNEXPECTED_DCS_AFTER_TRAINING	0	// don't touch
#	define TEST_SEND_BAD_MCF						0	// don't touch
#	define TEST_SIMULATE_LOST_MCF_PPR				0	// don't touch

#else
// output
#	define USE_VERBOSE_MESSAGES						1	// edit this
#	define  ECM_DEBUG                               0   // edit this

// features
#	define ROBUST_ENDIANESS							1	// edit this

// tests
#	define TEST_EOR									0	// edit this
#	define TEST_TX_ECM								0	// edit this, also edit TEST_TX_ECM_IN_TXECMH in txecm.h
#	define TEST_RX_ECM								0	// edit this
#	define TEST_SEND_UNEXPECTED_DCS_AFTER_TRAINING	0	// edit this
#	define TEST_SEND_UNEXPECTED_DCS_AFTER_TRAINING	0	// edit this
#	define TEST_SEND_BAD_MCF						0	// edit this
#	define TEST_SIMULATE_LOST_MCF_PPR				0	// edit this
// Further configurations can be done in SCfg configTest
#endif


#if USE_VERBOSE_MESSAGES

	#define CDS( a )				a		// edit this					// conditional string
	#define ECM_STATEMACH_MSGS		0		// edit this
	#define PPS_STATEMACH_MSGS		0		// edit this

	#define MESSAGES_CALL			0		// edit this
	#define MESSAGES_RXHDLC			0		// edit this
	#define MESSAGES_RXMODEM		0		// edit this
	#define MESSAGES_TXFUNC			0		// edit this

extern void * globalSyncTime;

#else

	#define CDS( a )				""		// don't touch

	#define ECM_STATEMACH_MSGS		0		// don't touch
	#define PPS_STATEMACH_MSGS		0		// don't touch

	#define MESSAGES_CALL			0		// don't touch
	#define MESSAGES_RXHDLC			0		// don't touch
	#define MESSAGES_RXMODEM		0		// don't touch
	#define MESSAGES_TXFUNC			0		// don't touch

#endif


#include "transmit.h"
#include "dataq.h"
#include "rxv29.h"
#include "rxv17.h"
#include "HDLC.h"
#include "modemprot.h"
#include "pps_statemach.h"
#include "retval_statemach.h"
#include "statemach.h"
#include "txecm.h"

struct T3x_;

#define ARR_DIM( a )	( sizeof( a ) / sizeof( a[0] ) )


/*--------------------------------------------------------------------------------*/
/*--------------------------------------------------------------------------------*/
/*--------------------------------------------------------------------------------*/
extern unsigned char const	REVBYTE[256];




/*--------------------------------------------------------------------------------*/
/*--------------------------------------------------------------------------------*/
/*--------------------------------------------------------------------------------*/
void	recFax2Mail(			struct T3x_ *tp, int type );


/*----- txHDLC -------------------------------------------------------------------*/
void	txTONE_Single_CNG_Pulse		( struct T3x_ *tp );
void	txTONE_CED			( struct T3x_ *tp );
void	txHDLC_Preamble		( struct T3x_ *tp );
void	txHDLC_Data			( struct T3x_ *tp, int data );
void	txHDLC_CRC			( struct T3x_ *tp, int fcsOK );
void	txHDLC_SigEnd		( struct T3x_ *tp );
void	txHDLC_CFR			( struct T3x_ *tp );
void	txHDLC_FTT0			( struct T3x_ *tp );
void	txHDLC_MCF0			( struct T3x_ *tp );
void	txHDLC_MPS			( struct T3x_ *tp );
void	txHDLC_EOP			( struct T3x_ *tp );
void	txHDLC_PPS			( struct T3x_ *tp );
void	txHDLC_RTN0			( struct T3x_ *tp );
void	txHDLC_DCN			( struct T3x_ *tp );
void	txHDLC_PPR			( struct T3x_ *tp );
void	txHDLC_CTR	    	( struct T3x_ *tp );
void	txHDLC_ERR   		( struct T3x_ *tp );
void	txHDLC_RNR   		( struct T3x_ *tp );
void	txHDLC_RR   		( struct T3x_ *tp );
void	GenEchoProtectorTone( struct T3x_ *tp, int *SinInd, short *Buf, int len );

/*----- rxHDLC -------------------------------------------------------------------*/
void	t30rxHDLC		( struct T3x_ *tp, const short *FIFO, size_t len );
void	t30rxHDLCinit	( struct T3x_ *tp  );
/*----- t30cmd -------------------------------------------------------------------*/
void	txHDLC_CSI		( struct T3x_ *tp );
void	txHDLC_DIS 		( struct T3x_ *tp );
void	txHDLC_TSI		( struct T3x_ *tp );
void	txHDLC_DCS		( struct T3x_ *tp ); // pv
void	txHDLC_CTC		( struct T3x_ *tp ); // pv
void	txHDLC_PPS_XXX	( struct T3x_ *tp, int postMsgCmd );
void	txHDLC_EOR_XXX	( struct T3x_ *tp, int postMsgCmd );

/*----- state machine ----------------------------------------------------------------*/
void	CNG_EnterState(		struct T3x_ *tp );
typedef void ( * FP_T3X_TYPE )		( struct T3x_ *tp, int type );
typedef void ( * FP_T3X )			( struct T3x_ *tp );
typedef	void ( * FP_T3X_RXMODEM	)	( struct T3x_ *tp, const short *buf, size_t nSamples );

struct T3xState_;
//void	SetAndCall(		struct T3x_ *tp, FP_T3X_TYPE fct, int type,	const char * fctName, const char * callerName );
void	SetAndCall(		struct T3x_ *tp, const struct T3xState_ * s, int type, const char * callerName );
void	Set(			struct T3x_ *tp, const struct T3xState_ * s, const char * callerName );

void	Call(			struct T3x_ *tp, int type, const char * callerName );
void	CallByTimer(	struct T3x_ *tp, int type, const char * callerName );

void	txFUNC_Off(		struct T3x_ *tp,						const char * callerName );
void	txFUNC_Set(		struct T3x_ *tp, FP_T3X fct, 		const char * callerName );
void	RxHDLC_Off(		struct T3x_ *tp,						const char * callerName );
void	RxHDLC_On(		struct T3x_ *tp,						const char * callerName );
void	RxMODEM_Off( 	struct T3x_ *tp,						const char * callerName );
void	RxMODEM_Set( 	struct T3x_ *tp, FP_T3X_RXMODEM fct, const char * callerName );

void 	SM_Tries_Reset(		struct T3x_ *tp );
void 	SM_Tries_Inc(		struct T3x_ *tp );
int		SM_Tries_IsThird(	const struct T3x_ *tp );
int		SM_Tries_DisconnectIfIsThird( struct T3x_ *tp, RV_pRv rv );

/*----- globals ------------------------------------------------------------------*/
void	DumpHDLC		( char *txt, /*int bKanal, */unsigned char *buf, size_t len );
void	DumpRemoteCaps	( int dcs, struct T3x_ *tp );
void	DumpCallersLocalCaps( const struct T3x_ *tp );
void	KennungMerken	( struct T3x_ *tp, unsigned char *buff );
void	ModiMerken		( struct T3x_ *tp, unsigned char *buff );
void	mmhInit(		struct T3x_ *tp );

int		ModiMerken_RemoteCapabilities(			struct T3x_ *tp, const unsigned char *buff );
void	ModiMerken_FinalCapabilities_Callee(	struct T3x_ *tp );
void	ModiMerken_FinalCapabilities_Caller(	struct T3x_ *tp );

void	ModemBitsZusammenbauen( struct T3x_ *tp, int maske, int val );
const char *T30commandName	( int cmd  );
unsigned char			GetFacsimileControlField(		struct T3x_ *tp );
unsigned char			Get2ndFacsimileControlField(	struct T3x_ *tp );
const unsigned char *	GetAdrOfFacsInfoField(			struct T3x_ *tp );
void	convSenderID		(  const unsigned char *senderID, unsigned char *convSender );
/*----- globals ------------------------------------------------------------------*/
void	FAX_SetTimer	( struct T3x_ *tp, int index, int msec );
void	FAX_ResetTimer	( struct T3x_ *tp, int index  );

/*----- V.17 Modem 14400, 12000, 9600 und 7200 -----------------------------------*/
void	rxV17init		( struct T3x_ *tp, int B96 );
void	rxV17			( struct T3x_ *tp, short const *datbuf, size_t len );
//void	tx14400Train	( struct T3x_ *tp );	
void	txV17Train		( struct T3x_ *tp );	
void	txV29_9600_7200_Train 		( struct T3x_ *tp );
/*----- V.29 Modem 9600 und 7200 -------------------------------------------------*/
void	rxV29init		( struct T3x_ *tp, int B96 );
void	rx9600			( struct T3x_ *tp, short const *datbuf, size_t len );

/*----- V.27 Modem 4800  -------------------------------------------------*/
void	rx4800init		( struct T3x_ *tp);
void	rx4800			( struct T3x_ *tp, short const *datbuf, size_t len );
void	txV27Train  	( struct T3x_ *tp );	

/*----- sff.c --------------------------------------------------------------------*/
void	SFFinitDecoder	( struct T3x_ *tp, int first );
//void	SFFInitEncoder	( struct T3x_ *tp );

void	RXEnqCode		( struct T3x_ *tp, int nBits, unsigned int code );
void	RXEncodeFlush	( struct T3x_ *tp );
void	RXencodeRun		( struct T3x_ *tp, int color, int len );
void	SFFpageHeader	( struct T3x_ *tp, int lastPage );
void	SFFdecodeBufInit_orig( struct T3x_ *tp );
struct CSFF_;
void	SFFdecodeBufInit( struct CSFF_ * tcsff );

/*----- pTxsff->c --------------------------------------------------------------------*/
struct TXSFF_;
int		txSFF(			struct T3x_ *tp );
void	txSFFinit(		struct TXSFF_ * tx, int msg );

/* ---- hufman.h -----------------------------------------------------------------*/
int     ECMgenData	(struct T3x_ *tp  );             /* decode ECM data */
void    ECMvalidateErrData(struct T3x_ *tp  );       /* after ERR Validate Data  */
int	    ECMnumData	(struct T3x_ *tp  );             /* check valid frames for retransmission*/
int	    ECMnumDataGen(struct T3x_ *tp );             /* check valid frames which are not yet generated */

/*----- rcvfax.c -----------------------------------------------------------------*/

void	encode1D		( struct T3x_ *tp, int color, int len );
void	mmh				( struct T3x_ *tp, int color, int len );
void	EnqCodeNoECM	( struct T3x_ *tp, int nBits, unsigned code );

void	EnqEOL(					struct T3x_ *tp );
void	EnqEOLAtStartOfPage(	struct T3x_ *tp );
void	EnqRTC(					struct T3x_ *tp );

void	EnqWhite		( struct T3x_ *tp );
void	EnqRTC_1D		( struct T3x_ *tp );
void	EnqRTC_2DnoT6	( struct T3x_ *tp );
void	EnqRTC_T6		( struct T3x_ *tp );

void	TxRate_OnTxDataQEmpty(			struct T3x_ *tp );
void	FreeTablesIfAllocated(			struct T3x_ *tp );
void	ReportTimers(					struct T3x_ *tp );
void	DCN_Send( 						struct T3x_ *tp );
void	DCN_EnterState_Unspecified( 	struct T3x_ *tp );
void	DCN_EnterState( 				struct T3x_ *tp, RV_pRv rv );
void	OnReceivingDCN( 				struct T3x_ *tp );

int		EnqToTxDataQ_StartFlags_returnsFinished(	struct T3x_ * tp );
void	PrepareNewPage(								struct T3x_ *tp );

struct STimers_;
struct STimer_;
struct STimer_ *	TIM_Attribute(							struct STimers_ * ts, int timerRetVal, int period_ms );
struct STimer_ *	TIM_Attribute_3s_WaitingForResponse(	struct STimers_ * ts );
void	TIM_Set(									struct STimer_ * tm );
void	TIM_Reset(									struct STimer_ * tm );
void	TIM_Release(								struct STimer_ * tm );
int		TIM_GetRetVal(								struct STimer_ * tm );
void	OnUnexpectedType(							struct T3x_ * tp, const unsigned char * stateName, int type );

typedef void	( * FP_txHDLC )			( struct T3x_ *tp );
void	SendOneHDLCCmd(					FP_txHDLC txHDLC, struct T3x_ *tp );
void	SendTwoHDLCCmds(				FP_txHDLC txHDLC0, FP_txHDLC txHDLC1, struct T3x_ *tp );

struct STxPPS_State_;
void	DisconnectAfterCompleteTransmission(		struct T3x_ *tp );
void 	TMT_EnterState(								struct T3x_ *tp );
struct SPartPage_;
/*static*/ void PP_PrintFramesToBeRetransmitted( struct SPartPage_ * p );
int		PP_BPPRDemandsRetransmission( struct SPartPage_ * p, const unsigned char * pPPR_FIF );

void	PrintMarker( void );
void	msgNoArg_( const char * text );
void	ReportUnexpectedType( const char * fctName, int cmd );

/*static*/ void	generateHDLCpacket( struct T3x_ *tp, int controlByte, 
							   int t30cmd, 
							   unsigned char *buffer, size_t bufferLen );

void SetLineValid( struct T3x_ *tp, int lineValid, const unsigned char * name );

void EnqEOLCore_1D(		struct T3x_ *tp );
void EnqEOLCore_2DnoT6(	struct T3x_ *tp );
void EnqEOLCore_T6(		struct T3x_ *tp );

void generateECM(		struct T3x_ *tp, int maske, int val );
void ECMresetdata(		struct T3x_ *tp );     /* reset ECMframes */
void generate1D(		struct T3x_ *tp, int maske, int val );
void generate2D(		struct T3x_ *tp, int maske, int val );


/*--------------------------------------------------------------------------------*/
#define THE_MAGIC_NUMBER 0x4711AFFE
#define	RX_CNG					0x11
#define	RX_CED					0x12
#define HDLCDATA		 		0x21
#define	F2N_TRAIN		 		0x22
#define	MODEMDATA		 		0x23
#define	MODEMDATA_SIGEND 		0x24
#define TX_HDLC_SIGEND	 		0x25	// HDLC Commando abgeschlossen ( in Queue )

#define T30_RX_FLAGS 			0x30 
#define T30_HDLCDATA_FCS_OK		0x31 
#define T30_ECMDATA				0x32 
#define T30_RXTRAINTCF			0x33 
#define T30_RXSIGEND			0x34 
#define T30_TXSIGEND			0x35
#define T30_RX_ECM      		0x36    /* type for ECM decoding */
#define T30_TXTRAIN_END			0x37
#define T30_TXRETRAIN			0x38
#define T30_HDLCDATA_FCS_ERROR	0x39 
#define T30_TXPAGE_END			0x40 


#define T38_IND_NO_SIGNAL 0x41

#define	TIMEROFF	0x51
#define	TIMER1		0x51
#define	TIMER2		0x52
#define	TIMER3		0x53

#define NOSIGNAL -1

#define SFF_PHASE_DATA			2
#define SKIPWHITE				11
#define PAGE_RESOLVERTICAL		4


/*---------------------------------------------------------------------*/
/*----- Special Messages ----------------------------------------------*/
/*---------------------------------------------------------------------*/
#define M_INIT                  0x4700  /* Initialisieren der Statusmaschine   */

enum
{
	MAX_ID_LENGTH = 21,
	MAX_BYTES_PER_LINE_14400	= 23560,	
	MAX_BYTES_PER_LINE_12000	= 19630,	
	MAX_BYTES_PER_LINE_9600		= 15700,	
	MAX_BYTES_PER_LINE_7200		= 11770,
	LINEBUFSIZE					= MAX_BYTES_PER_LINE_14400,	// must be the greatest of all MAX_BYTES_PER_LINE

	B3PROTOCOL_4								= 4,
	B3PROTOCOL_5								= 5,

	TIMER_3000_MS_WAITING_FOR_RESPONSE_TIME		= 3000,		// 
	TIMER_3000_MS_WAITING_FOR_RESPONSE_RETVAL	= TIMER1,			// timer used for 75 ms period before start of training

	SM_POINT_D									= 0x54,				// point D in ITU state machine
	SM_POINT_T									= 0x55,				// point T in ITU state machine
	SM_TMT_WAIT_BEFORE_TRN						= 0x56,				//
	SM_EOP_SEND									= 0x57,				//
	SM_MPS_SEND									= 0x58,
	SM_PPS_SEND									= 0x59,
	SM_RR_SEND									= 0x5A,
	SM_CTC_FALLBACK								= 0x5B,
	SM_CTC_SEND									= 0x5C,
	SM_CTR_SEND									= 0x5D,
	SM_EOR_SEND									= 0x5E,

	NUM_RX_ECM_FRAMES							= 256
};

#define ECM_DATA_SIZE   256 

typedef struct T3xState_
{
	const FP_T3X_TYPE		fct;
	const unsigned char *	name;
}T3xState;

extern const T3xState ST_recFax2Mail;


/*--------------------------------------------------------------------------------*/
union MODEMS
{ 
        RXV29    rxv29;      /* 7200, 9600 */
        RXV17    rxv17;     /* 7200, 9600,12000,14400 Baud */
        RXV27    rxv27;    /* 4800  */ 
		TXHSPEED txh;
};
/*--------------------------------------------------------------------------------*/
#define EOL     9999
#define TCLIM   64

typedef struct inode
{
	short int token;   /* Token number for this node.     */
	unsigned char next[2]; /* Pointers to next nodes in tree. */
} INODE;

extern const INODE WhiteHUFS[];
extern const INODE BlackHUFS[];


typedef struct ECMDATA_
{ int                   valid;
  int                   dataLen;
  unsigned char *data;
} ECMDATA;



typedef struct SRxECM_
{
	unsigned char	numConseqAnsweredPPRs;  // PPR command was sent --> no _SFFINITLINE
    unsigned char	CTRgesendet;        // set to 1 after a CTR was sent
	unsigned char	PPScmd;             // what kind of PPS command was received
    unsigned char	RNRsend;            // 1 RNR was send
    int				PPSframes;          // number of valid frames 
    int				ECMframe;           // number of decoded ECM frames     
    int				reqFrames;          // total number of frames sent in one partial page 
	int				nConsecRCP;         // (ECM)Anzahl RCP frames > 2 dann generateECM finish 
	int				pageIdx;			// index of paper page starting at 0
	int				blockIdx;			// index of partial page in paper page
    int				ecmDec;             // type for state machines ECM decoding
	int				bEOMReceived;
}SRxECM;

typedef struct SffQueue_
{
	struct T3x_ *	tp;
	int				nDeqBytes;
	int				maxDeqBytes;
}SffQueue;



void	SFFQ_Init(			SffQueue * q, struct T3x_ * tp );
void	SFFQ_Reset(			SffQueue * q );
int		SFFQ_BMaxDequeued(	SffQueue * q );




typedef struct CSFF_
{
/*- ENQcode -----------------------------------------------------------*/
	int HUFBitPos, LineBits;
	int HUFactByte;
	unsigned char HUFbuff[ 256 ];

/*- mmh ---------------------------------------------------------------*/
	int	kMax2D;                                     // for _2D
	int	count2D;                                    // for _2D
	int *pStartRL, *pStartNRL, *pRL, *pNRL;
	int	RefColor; // NextRefColor;              // todo co NextRefColor not used
	int	a0, a1, b1, b2;
	unsigned wait;
	unsigned blackZero;
	unsigned whiteRunLen;                     
	unsigned firstRun;                        
 	int	white2D, curInd2D, runs2D;          
	int	DecodeMode;
/*---------------------------------------------------------------------*/
	int	 white;                                                 // white or black: decision for blackTable or whiteTable
	int	 actCum;
	int	 numBytes;  // todo co used ?
	int	 EmptyLine;                                             // is the current line empty?
	int	 EOLfound, EOLcount0, numEOL;                           // 
	unsigned char curInd;                                                // index in Huf-table (curNode)
	int	 run0, run1;                                            // run0: current run / run1: actual position in line (max: MAX_LINE_LEN)
	//int	 mask;                              // todo co not used
	int	 EOLstate;
	int  Comp2D;                                                // 2 dim decoding: 
	int ECMrun1;                                                // counter 1 wg. stuffing nach 5x1 eine 0  
    int ECMnumBits;                                             // counter bits (bis 8)
    int ECMflag, ECMbyte;                                       // 8 bits sammeln
    int ECMsync;                                                // Unterscheidung erstes/letztes FLAG 
    int ECMnBytes;                                              // Anzahl Bytes (264 oder 64 octets)
    int ECMfull;
	//int ECMnumFlags;                                          // not used 
    unsigned int ECMcrc;                                        // transmitted crc value
	unsigned char ECMauxBuff[ 264 ];                            // Byte buffer for ECM
	const struct inode	*curNode;                               // WhiteHUFS, BlackHUFS
	void	(* decoder )	( struct T3x_ *x, int );             // decoder2D, decoder1D for 2dim decoding
	const struct inode *curHUFS;                                // WhiteHUFS, BlackHUFS, HUFS_2D
	SffQueue	sffQueue;
}CSFF;


typedef struct SDigCmdSignal_
{
	int speed; 
	int fineFromSFFFile;
	int width;
	int height;
	int minScanLineTime_T_x;
}SDCS;



typedef struct SCNG_Protection_	// for avoiding that CNG starts when receiving DIS. CNG could disturb DIS
{
	int		bCarrierDetected;
	int		numConsecZeros;		// number of consecutive zeros
	
}SCNG_Protection;


typedef struct SCfg_			// central configuration
{
	int bCallerAllowsECM;		// determines if ECM is used, only temporary
	int bCallerAllows2D;		// 
	int bCallerAllowsT6;		// 
	int bCallerAllowsJPEG;		// 
	int bCallerAllowsJPEG_ifAllowedByB3Protocol;		// 
	int bCallerAllowsJBIG;		// 

	int bCalleeProposesECM;
	int bCalleeProposes2D;	
	int bCalleeProposesT6;
	int bCalleeProposesJPEGColourMode;
	int bCalleeProposesJPEGColourMode_ifAllowedByB3Protocol;
	int bCalleeProposesJBIG;


	int DISRate;				// DIS data signaling rate send by the callee
	int DISPaperWidth;
	int DISPaperLength;
	int DISMinScanLineTime;

}SCfg;


struct SSyncTime_;

typedef void	( * FP_SSyncTime_void_void )		( struct SSyncTime_ * );
typedef void	( * FP_SSyncTime_void_this )		( struct SSyncTime_ * );
typedef int		( * FP_SSyncTime_int_constthis )	( const struct SSyncTime_ * );
typedef void	( * FP_SSyncTime_void_this_int )	( struct SSyncTime_ *, int );



typedef struct SSyncTime_
{
	FP_SSyncTime_void_this		Ctor;
	FP_SSyncTime_void_void		Dtor;
	int							nReceivedBytes;
	int							bIsSynchronized;
	FP_SSyncTime_void_this		Sync;
	FP_SSyncTime_int_constthis	GetSyncTime_ms;
	FP_SSyncTime_void_this_int	Update;
}SSyncTime;


typedef struct SCNG_State_
{
	int		bReceived_NSF;
	int		bReceived_CSI;
	int		bReceived_DIS;
	int		bReceived_NSCorCIGorDTC;
	int		bLocCapsSufficient;		// the local capabilities are sufficient for working together with the
									//  remote capabilities
	int		bDisconnect;
	int		bStopRx;				// stop receiving
}SCNG_State;


typedef void ( * FP_SFF_GetStallFlag )( struct T3x_ *tp );


typedef struct TXSFF_
{	int			phase;
	int			numBytes;
	int			toRead;
	int			header;
	int			nextPhase;
	int			nLines;
	int			maxLines;
	int			LineLength;
	int			bError;
} TXSFF;


struct SQStatus_;

typedef int		(* FP_GetSize )				( const struct SQStatus_ * s );
typedef int		(* FP_Fill )		( const struct SQStatus_ * s );
typedef int		(* FP_GetFree )				( const struct SQStatus_ * s );
typedef int		(* FP_bIsSaturated )		( const struct SQStatus_ * s );
typedef void	(* FP_Print )				( const struct SQStatus_ * s );

typedef struct SQStatus_
{
	struct T3x_ *		tp;
	int					size;
	int					setpoint;
	const char *		name;
	FP_GetSize 			GetSize;
	FP_Fill				GetFill;	
	FP_GetFree			GetFree;
	FP_bIsSaturated		IsSat;		// indicates if the queue is saturated, i.e. fill is greater than setpoint
	FP_Print			Print;
}SQStatus;


struct SFlowControl_;

typedef int		(* FP_int_SFlowControl )		( const struct SFlowControl_ * p );

typedef struct SFlowControl_
{
	SQStatus		sffQ;					// SFF queue
	SQStatus		TxQ;					// tx data queue
	SQStatus		AQ;						// analog queue
	FP_int_SFlowControl		SffQ_BIsSaturated;
	FP_int_SFlowControl		TxQ_IsSaturated;
	FP_int_SFlowControl		AQ_BIsSaturated;
	int				bSFFComplete;			// indicates that all SFF data has been received 
	int				SffQ_IsReadyToReceive;	
}SFlowControl;

//void SFlowControl_Init_orig(	struct T3x_ * tp );
void SFlowControl_Init(			struct T3x_ * tp );

void SFlowControl_Print(	SFlowControl * p );





typedef struct STimer_
{
	int				bInUse;
	int				idx012;
	int				retval;
	int				period_ms;
	struct T3x_ *	tp;
}STimer;


typedef struct STimers_
{
	STimer 		timer1;
	STimer 		timer2;
	STimer 		timer3;
	STimer *	cng30s;
	STimer *	cngPulse;
	STimer *	trnWait;
	STimer *	trn75ms;
	STimer *	tmt75msBeforeTxFax;
	STimer *	tmt75msAfterTxFax;
	STimer *	eopMpsWait;
	STimer *	ppsWait;
	STimer *	rnr60s;
	STimer *	rnrWait;
	STimer *	ctcWait;
	STimer *	ctrWait;
	STimer *	eorWait;
}STimers;



typedef struct SRemoteCaps_
{
	int bValid;
	int sendG3; 
	int recvG3; 
	int fine;
	int T6;
	int _2D; 
	int maxSpeed; 
	int width; 
	int height; 
	int lineMS;
	int ECM;
	int ECMlength;
	int maxStartFlags;
	int JPEG;				
	int JPEGFullColorMode; 	
	int JPEGPreferedHufman;	
	int JPEG12BitsPEL;	
	int JPEGnoSubsampling;	
	int JPEGcustomIlluminant;	
	int JPEGNcustomGamut;	
	int JBIG;
}SRemoteCaps;


typedef struct SActualCaps_
{
	int bValid;
	int fine;
	int	T6;
	int	_2D;
	int	JBIG;
	int	ECM;
	int	JPEG;
	int JPEGFullColorMode; 	
	int	fileFormat;  
}SActualCaps;


typedef struct SNCPI_B3_Prot45_CStructElements_
{
	unsigned char	cstructLen;
	unsigned short	rate;
	unsigned short	resolution;
	unsigned short	options;
	unsigned short	format;
	unsigned short	pages;
	unsigned char	receiveIDLen;
	unsigned char 	receiveID[MAX_ID_LENGTH];
	
}SNCPI_B3_Prot45_CStructElements;



typedef struct SNCPI_B3_Prot_5_
{
	unsigned short					optionsBit0_enableHighRes;			
	unsigned short					optionsBit1_faxPollingRequestOrIndication;
	unsigned short					optionsBit2_anotherDocRequestOrIndication;
	unsigned short					optionsBit10_JPEG_T4;
	unsigned short					optionsBit11_JBIG_T34;
	unsigned short					optionsBit12_JBIG_progressiveBiLevel;
	unsigned short					optionsBit13_MR;						// modified read
	unsigned short					optionsBit14_MMR;
	unsigned short					optionsBit15_noECM;
	SNCPI_B3_Prot45_CStructElements	cstructElements;
	unsigned char 					cstruct[ 
										sizeof( unsigned char  ) +	//cstructLen;
										sizeof( unsigned short ) +	//rate;
										sizeof( unsigned short ) +	//options;
										sizeof( unsigned short ) +	//format;
										sizeof( unsigned short ) + 	//pages;
										sizeof( unsigned char  ) +	//receiveIDLen;
										MAX_ID_LENGTH];				//receiveID[MAX_ID_LENGTH];
	unsigned int					magic;
}SNCPI_B3_Prot_5;


typedef struct SNCPI_B3_Prot_4_
{
	SNCPI_B3_Prot45_CStructElements	cstructElements;
	unsigned char 					cstruct[ 
										sizeof( unsigned char  ) +	//cstructLen;
										sizeof( unsigned short ) +	//rate;
										sizeof( unsigned short ) +	//format;
										sizeof( unsigned short ) + 	//pages;
										sizeof( unsigned char  ) +	//receiveIDLen;
										MAX_ID_LENGTH];				//receiveID[MAX_ID_LENGTH];
	unsigned int					magic;
}SNCPI_B3_Prot_4;


typedef struct STxFctPointers_
{
	void	( * EOPorMPS_Send )					( struct T3x_ *tp );
	void	( * EOPorMPS_HandleResponse )		( struct T3x_ *tp );
	void	( * EOPorMPS_DraussenMessage )		( void );
	int		( * SFF_IsReadyToProcess )			( struct T3x_ *tp, int cnt );
	
}STxFctPointers;


typedef struct SRxFctPointers_
{
	void	( * MPS_EOP_HandleResponse )		( struct T3x_ *tp );
	
}SRxFctPointers;


typedef struct SECMPageCounter_
{
	int	bLastPPOfPageRegistered;		// This flag is set upon receiving this partial page. It may be
										//  received several time due to retransmissions
	int numReceivedPages;				// This flag is set, when the PP is correctly received. 
}SECMPageCounter;

struct SNCPI_B3_;
typedef void			( * FP_NCPI_B3 )		( struct SNCPI_B3_ *  );
typedef unsigned int	( * FP_NCPI_B3_GET )	( struct SNCPI_B3_ *  );

#define SNCPI_BASE										\
		FP_NCPI_B3						WriteAll;		\
		FP_NCPI_B3						WriteCStruct;	\
		FP_NCPI_B3_GET					GetCStruct;		\
		FP_NCPI_B3						SetParms;		\
		SNCPI_B3_Prot45_CStructElements	cSElems;		\
		unsigned char					cStructLen;		\
		struct T3x_ *					tp;				\
		const unsigned char *			name;

typedef struct SNCPI_B3_
{
	SNCPI_BASE
}SNCPI_B3;


typedef struct SNCPI_B3_Prot5_
{
	SNCPI_BASE
	unsigned char	cstruct[ 
						sizeof( unsigned char  ) +	//cstructLen;
						sizeof( unsigned short ) +	//rate;
						sizeof( unsigned short ) +	//options;
						sizeof( unsigned short ) +	//format;
						sizeof( unsigned short ) + 	//pages;
						sizeof( unsigned char  ) +	//receiveIDLen;
						MAX_ID_LENGTH];				//receiveID[MAX_ID_LENGTHc;
	unsigned int	magic;
}SNCPI_B3_Prot5;

typedef struct SNCPI_B3_Prot4_
{
	SNCPI_BASE
	unsigned char	cstruct[ 
						sizeof( unsigned char  ) +	//cstructLen;
						sizeof( unsigned short ) +	//rate;
						sizeof( unsigned short ) +	//resolution;
						sizeof( unsigned short ) +	//format;
						sizeof( unsigned short ) + 	//pages;
						sizeof( unsigned char  ) +	//receiveIDLen;
						MAX_ID_LENGTH];				//receiveID[MAX_ID_LENGTH];
	unsigned int	magic;
}SNCPI_B3_Prot4;

typedef struct SB3Configuration_
{
	int B3Protocol;								// shall be equal to 4 or 5
	int bEnableJPEGNegociation;	
}SB3Configuration;


typedef struct RxModem_
{
	int						rxBitRate;
	const unsigned char *	name;
}RxModem;

typedef void ( * FP_void_T3x )						( struct T3x_ * );
typedef void ( * FP_void_T3x_int_int )				( struct T3x_ *, int, int );
typedef void ( * FP_void_T3x_unsignedcharP_int )	( struct T3x_ *, unsigned char *, int );

//void DecodeECM_1D( 		T3x *tp, unsigned char *bb, int len );

typedef struct FctCollectionTx_
{
	FP_void_T3x						EnqEOLCore;
	FP_void_T3x						EnqRTC;
	FP_void_T3x_int_int				CodeRun;
	FP_void_T3x						MmhInit;
	FP_void_T3x						EnqWhite;
	const unsigned char *			name;
}FctCollectionTx;


typedef struct FctCollectionRx_
{
	FP_void_T3x_int_int				generateSFF;
	FP_void_T3x_unsignedcharP_int	ECM_Decode;
	const unsigned char *			name;
}FctCollectionRx;

extern const FctCollectionTx	fctCollTx_1D;		
extern const FctCollectionTx	fctCollTx_2DnoT6;
extern const FctCollectionTx	fctCollTx_T6;	

extern const FctCollectionRx	fctCollRx_ECM_1D;
extern const FctCollectionRx	fctCollRx_ECM_2DnoT6;
extern const FctCollectionRx	fctCollRx_ECM_T6;
extern const FctCollectionRx	fctCollRx_ECM_JPEG;
extern const FctCollectionRx	fctCollRx_noECM_1D;	
extern const FctCollectionRx	fctCollRx_noECM_2DnoT6;

typedef struct RecRetransmit_
{
	int					hdlcCmdToBeRetransmitted;
	const T3xState *	returnState;
}RecRetransmit;

typedef struct Tx_t3x_
{
	CSFF				csff;
	STxFctPointers		txFctPointers;
	SCNG_State			cngState;
	SModemFactory		modemFactory;
	SFlowControl		flowCtrl;
	STxECM 				txECM;							// ECM structure for sending
	SDCS				DCSParms;
	TXSFF				txsff;
	SSM_Statemachine	stateMachine;
	PPS_Statemachine	ppsStateMachine;
	RV_Statemachine		rvStateMachine;

}Tx_t3x;


typedef struct Rx_t3x_
{
	CSFF						csff;
	SRxFctPointers				rxFctPointers;
    ECMDATA						ecmdataArr[NUM_RX_ECM_FRAMES];           // ECMData contains valid and dataLen, for receiving
	SRxECM						rxECM;
	SECMPageCounter				ecmPageCounter;
	RxModem						rxModem;
	PPS_Statemachine			ppsStateMachine;
	RV_Statemachine				rvStateMachine;
	RecRetransmit				retransmit;						// for answering a HDLC command repeated by the caller
																//  by retransmission of the last HDLC command
}Rx_t3x;


typedef struct T3x_
{
	int		 MAGIC;
	const	T3xState	* state;
	FP_T3X	txFUNC;
	void	( *rxFUNC	)	( struct T3x_ *tp, const short *buf, size_t nSamples );
	unsigned long	TimeStamp;		// pv: number of bytes received. Sampling rate 8 kSamples/s.
									//  duration of one sample (two bytes):	1/8 ms
									//  duration of one byte:				1/16 ms
	unsigned long	ByteCount;
	int				bCallerNotReceiver;

	TXHDLC txhdlc;
	RXHDLC rxhdlc;
    TXIQ   txiq;

	DATA_QUEUE  AQ;     // 8000
	DATA_QUEUE  TX;		// Peter: added like in T.38

	HDLC_QUEUE	HDLC;
	SFF_QUEUE	SFF;	// sff data from FritzFax is enqeued here

	unsigned char LocalID[MAX_ID_LENGTH];
	unsigned char RemoteID[MAX_ID_LENGTH];

	void	( * rxMODEM	)	( struct T3x_ *tp, const short *buf, size_t nSamples );
	void	( * trnFUNC	)	( struct T3x_ *tp );
    void    ( * codeRun )   ( struct T3x_ *tp, int color, int len );
    void    ( * EnqCode )   ( struct T3x_ *tp, int nBits, unsigned code );

	// tx pointers
	STxFctPointers *		pTxFctPointers;
	STxECM *				pTxECM;							// ECM structure for sending
	SModemFactory *			pModemFactory;
	SCNG_State *			pCngState;
	SFlowControl *			pFlowCtrl;
	STimers					timers;
	SDCS *					pDCSParms;
	TXSFF *					pTxsff;
	SSM_Statemachine *		pStateMachine;
	void *					pPpsStateMachine;
	const FctCollectionTx *	fctCollTx;

	// rx pointers
	SRxFctPointers *		pRxFctPointers;
    ECMDATA *				ecmdata;                        // ECMData contains valid and dataLen, for receiving
	SRxECM *				pRxECM;
	SECMPageCounter *		pEcmPageCounter;
	RxModem	*				pRxModem;
	void *					pRxPpsStateMachine;
	const FctCollectionRx *	fctCollRx;
	void *					pRvStateMachine;
	RecRetransmit *			pRetransmit;

	SB3Configuration	B3Config;
	SNCPI_B3 *			pNcpi45;			// current ncpi, either ncpi4 or ncpi5
	SNCPI_B3_Prot4		ncpi4;
	SNCPI_B3_Prot5		ncpi5;

	SRemoteCaps			remoteCaps;			// local capabilities
	SActualCaps 		actualCaps;			// actual capabilities

	int	minBitsPerLine;
	int minBitsPerLine_at9600;
	int maxBytesPerLine;
	int Retries;
	size_t Timer[3];
	size_t Durat[3];
	int RXfinish;

// Modemstatus
	int   RX_TRAIN_OK;
	int   TRAIN_TCF;
	int   TRAIN_PHASE;
	int	  OutByte, OutBits;
    int   V17_EqualizerKoeffs[50];
    int   V17_AGC_Val;

	int SFFHeaderWritten;                           // Flag set when sff document header is written 
	int rxFAXcompleted;
	int	MorePages;

// union !!
    union  MODEMS  ms;

	unsigned char hdlc_buff[ HDLC_BUFFSIZE ];
	int	 hdlc_buff_index;
	int  bT38SendCED;
	void * pTxTab_V29_V14;

	SCfg cfg;

     /* Huffman Stuff */
    int RefLenBuf1[MAX_LINE_LEN+2], RefLenBuf2[MAX_LINE_LEN+2];
	int numErrs, cumErrs;                           // numErrs: Zahl Fehler (not used) cumErrs Fehler Abbruchbedingung bei ECM todo co
	int numErrsInPage;
	int numErrsInPageThreshold;						// number of error we tolerate. If numErrs in entire document exceeds
													// numErrsInPageThreshold, receiving is stopped.
	int numBadPages; 
	int nReceivedPages;
	int nSentPages;
	int actLine;                                    // actLine: Anzahl Zeilen (only for debug) 
	int numReceivedRTNorRTP;   
	unsigned char LineBuff[ LINEBUFSIZE ], *LineBuffPtr;
    unsigned char *outlinbuf;
    unsigned char used;
    void ( *generateSFF )(	struct T3x_ *tp, int maske, int val );         // Decoding function (1D _2D T6)

	unsigned int  outsffbufsize;
    unsigned int  outlinbufsize;
    unsigned int ToSink_InSlotParam;
    unsigned int FromSrc_OutSlotParam;

    int HUFbuffPos;
	int EmptyLines;
	int	lineValid;      // 0: check for SFFHeaderWritten, _SFFINITLINE; 1: decodeHufman

// state variable (Peter )
	int nTries;				// number of tries when expexting a response

	int mallocFail;

	SCNG_Protection cngProt;
	SSyncTime 		syncTime;

    CSFF   *		pCsff;
   	void   *		pBuf;                            // Pointer to additional allocated buffer

}T3x;


#endif
