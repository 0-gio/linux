/*=====================================================================*\
\*=====================================================================*/
#ifndef FAXCAPI_H
#define FAXCAPI_H

#include "analog.h"
#include "globals.h"
#include "transmit.h"
#include "formats.h"
#include "faxparam.h"
#include "ncps.h"
#include "faxq.h"
#include "jbig_fax.h"

#ifdef RD_V34
#include "Yurihdx.h"
/*#include "v8b1.h"
*/
#endif

#ifndef min
#define min(x,y) ((x)<(y)?(x):(y))
#endif

#if defined( RD_FRITZ)
#ifndef RD_LINUX
#pragma warning(disable:4711)
#endif
#endif

#define MAX_LINE_LEN    1728
#define WHITE                   0
#define BLACK                   1
#ifdef  RD_B1
extern CSFF *tmpCSFF;
#endif
#ifdef RD_B1
extern int      RD_DEVID;
#endif
/*----- benötigte Resources -----------*/
#define RES_STDFAX  50
#define RES_V34FAX 400

/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
#define EOL     9999
#define TCLIM   64

        typedef struct inode
        { int token;   /* Token number for this node.     */
          int next[2]; /* Pointers to next nodes in tree. */
        } INODE;
extern  INODE WhiteHUFS[];
extern  INODE BlackHUFS[];

/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
#ifdef FAXGSM
union   MODEMS
{       TX300    t3;      /* 300 Baud            */
        GSMRX300 g3;      /* GSM 300 Baud        */
        MDHSPEED th;      /* TX 9600 und 4800    */
};
#else
union   MODEMS
{       TX300    t3;      /*  300 Baud                 */
        RX300    r3;      /*  300 Baud                 */
        TXBASE   tb;      /* 2400 und 4800 Baud        */
        RXBASE   rb;      /* 2400 und 4800 Baud        */
        TXHSPEED th;      /* 7200, 9600 und 14400 Baud */
        RXV29    r9;      /* 7200, 9600 */
        RXTONAL  rTonal;  /*----- 1100 2100 Hz detektor -----*/
#if!defined( FAXGSM ) && !defined( RD_B1 )
        RXV17    r14;     /* 7200, 9600,12000,14400 Baud */
#ifdef RD_V34
    YuriV34Descr rxtxV34;
#endif
/*----------     char     rxtxV8 [BytesReservedForV8]; ----------*/
/*----------     char     rxtxV34[BytesReservedForV34]; ----------*/
#endif
};
#endif
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
typedef struct ECMDATA
{ int                   valid;
  int                   dataLen;
  unsigned char data[ 256 ];
} ECMDATA;
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
typedef struct t30params
{
        int     bKanal;
        int aLaw;
        int MaxRxSize;
        int     noBytes;
        int     FallBack;
        int     SEITEN;
        int		PPSblocks, PPSframes;
        int     RETRY;
        int     phase;
        int     minBits, maxBytesPerLine;
        int     RemoteMaxSpeed;
        int     RemoteLineMS;
        int     RemoteWidth;
        int     RemoteHeight;
        int     called;
        int     LASTDOC;
        int     RemoteSendG3;
        int     RemoteRecvG3;
        int     RemoteFine;
        int     RemoteJPEGFullColorMode;
        int		RemoteJPEGPreferedHufman;
		int		RemoteJPEG12BitsPEL;
        int		RemoteJPEGnoSubsampling;
        int		RemoteJPEGcustomIlluminant;
        int		RemoteJPEGNcustomGamut;
        int     DCNsended;
        int     FAX_EXPECTED;
        int     EOM_RECEIVED;
        int     TRAINING_RECEIVED;
        int     NewModulation;
        int     lastSended;
        int     dochKeinFax;
        int     cumErrs, numErrs, actLine, numEOL, carrierLost;
        unsigned long IRQTimer;
        unsigned long Timer[3], Durat[3];
        int      TimerVal[3];
        int     bActivated;
        unsigned long LENGTHS;
        int     rxFCSfehler;
        int     rxFAXcompleted;
        int     SFFHeaderWritten;
        DATA_QUEUE TX, RX, AQ;
        LDATA_QUEUE SQ;
        union    MODEMS  ms;
	    int		 UsedPromille;
		unsigned int	E1_TXlength,  E1_RXlength, E1_RXfilled;
		unsigned char  *E1_TXbuffer, *E1_RXbuffer;
#ifdef RD_V34
    /*-------------------------------------------- full duplex schnittstelle für faxen -----*/
        int     ( *ActTransmitter ) ( void *contxt, short *buf, int *Processed );
        int     ( *ActReceiver )    ( void *contxt ,unsigned char *buf,int len);
        void * ActTxVars;
        void * ActRxVars;
#endif
        TXTEXT   txtext;
        void    ( *SetActualBaud)( int bKanal, int mode, int train );
		void    ( *State )      ( struct t30params *tp );
        void    ( *lastState )  ( struct t30params *tp );
        void    ( *generateSFF )( struct t30params *tp, struct csff *pr, int maske, int val );
        int		( *txFunk )     ( struct t30params *tp, struct csff *pr );
        void    ( *codeRun )    ( struct t30params *tp, struct csff *tf, int color, int len );
        void    ( *EnqCode  )   ( struct t30params *tp, struct csff *tf, int nBits, unsigned code );
        unsigned char LineBuff[ LINEBUFSIZE ], *LineBuffPtr;
#ifdef FAXGSM
        int     rxQueuedLen;
        int     TXPHASE;
        int     TXPHASELAST;
        int     statusByte;
        int     SyncBitsOK;
        int     StatusBits;
        int     RX300BYTES;
        int     TX300BYTES;
        int     DummyFrames;
        unsigned char *buff;
#else
        int     INDICES[800];
#endif
        int     fini;
        int     closed;
        int     rxONLY;
        int useV8, useV34, ctrV34mode,dataV34mode;
        int     inUse;
#if !defined( FAXGSM )
        int     V17_EqualizerKoeffs[50];
        int     V17_AGC_Val;
#endif

/*---------------------------------------------------------------------*/
/*----- ECM -----------------------------------------------------------*/
/*---------------------------------------------------------------------*/
        CSFF    pr;
        TXSFF   txsff;
        int             ECM_CRCerror, ECMframe, PPScmd, RXfinish, ECMmaxStartFlags;
        int             ECMlength, ECMfull, PPRcount, RTCgesendet;
        ECMDATA ecmdata[ 256 ];
        unsigned char PPRdata[ 32  ];
        unsigned char HUFbuff[ 256 ];
        unsigned int  HUFcrc, TXPPR;
        int             HUFbuffPos, HUFframeECM, HUFbyte, HUFbits, HUFones;
        int     EORreceived;
        int PPRgesendet;
        int      lineValid, EmptyLines;
        int     NEWPAGE;
int bitsNeeded;
int bitsLeft;
int LUTindex;
int SFFbyte;
int totalRun;

/*---------------------------------------------------------------------*/
/*----- 2D Extensions -------------------------------------------------*/
/*---------------------------------------------------------------------*/
        int     RefLenBuf1[MAX_LINE_LEN+2], RefLenBuf2[MAX_LINE_LEN+2];

/*---------------------------------------------------------------------*/
/*----- T.85 JBIG Extensions ------------------------------------------*/
/*---------------------------------------------------------------------*/
#ifdef JBIG_T85
        struct jbg_enc_state se;
        struct jbg_dec_state sd;
#endif
#ifdef RD_V34
    RXV34CTR  ctr;
#endif
}       T30PARAMS;


/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
#ifdef  FDEBUG
extern  long MAXTIME;
extern  long MAXTIM2;
extern  int  rxTRAINFAILED;
extern  int  TRAINFAILED;
extern  int  TESTS;
extern  int  T4800;
extern  int  FAILS;
#endif
/*---------------------------------------------------------------------*/
/*----- Special Messages ----------------------------------------------*/
/*---------------------------------------------------------------------*/
#define M_INIT                  0x4700  /* Initialisieren der Statusmaschine   */
#define M_ABORT                 0x4701  /* Abbruch                             */
#define M_DISCONNECT    0x4702  /* Ordentlicher Abbau                  */
#define M_FINISHED              0x4703  /* EOP bei Empfang                     */
#define M_ESTABLISH             0x4704
#define M_INIT_PPR              0x4705
#define M_INIT_PPSNULL  0x4706
#define M_TIMER1                0x02F1  /* Timer 1  35 sec                     */
#define M_TIMER4                0x02F2  /* Timer 4   3 sec                     */
#define M_TIMER3                0x02F3  /* Timer 3                             */

/*---------------------------------------------------------------------*/
/*----- GLOBALS -------------------------------------------------------*/
/*---------------------------------------------------------------------*/
extern  void            ( *STATES[ MAX_CHANNELS ] ) ( int msg, T30PARAMS *tp );
extern  T30PARAMS       *T30pars[ MAX_CHANNELS ];

/*---------------------------------------------------------------------*/
/*----- PROTOTYPES ----------------------------------------------------*/
/*---------------------------------------------------------------------*/
int     numSendFax      ( void );
int     numFaxer        ( void );

/*----- Statusmaschienen ----------------------------------------------*/
void    SENDFAX         ( int msg, T30PARAMS *tp );
void    RECEIVEFAX      ( int msg, T30PARAMS *tp );
void    startActivePolling      ( T30PARAMS *tp );
void    startPassivePolling     ( T30PARAMS *tp, int CEDrcvd );
int     txPolling       ( int bKanal );
int     rxPolling       ( int bKanal );
void    setPollBit      ( int bKanal );

/*----- faxmod.c ------------------------------------------------------*/
void    setLastResolution       ( int bKanal, int resol );
int     txPolling               ( int bKanal );
int     AbbauWunsch             ( T30PARAMS *tp );
void    setRemoteStationID      ( int bKanal, char *staionID );
void    setINFO                 ( int bKAnal, int info );
void    runterfahren            ( int B_KANAL );
void    setPages                ( int bKanal, int pages );
void    setResolution           ( int bKanal, int resol );
int     FileFormat              ( int bKanal );
int     markBadPage             ( int bKanal, int page );
int     getUserSpeed            ( int bKanal );
void    FAX1_SetTimer           ( int sec, int val, T30PARAMS *tp  );
void    FAX2_SetTimer           ( int sec, int val, T30PARAMS *tp  );
void    FAX3_SetTimer           ( int sec, int val, T30PARAMS *tp  );

/*---------------------------------------------------------------------*/
int             ModiMerken              ( T30PARAMS *tp, unsigned char *buff );
void    KennungMerken   ( int bKanal, unsigned char *buff );
void    DCN_Abbau               ( int INFO, T30PARAMS *tp );
void    DCN0_Abbau              ( int INFO, T30PARAMS *tp );
void    AbbauEnde               ( int bKanal );
void    InitializeECMparams     ( T30PARAMS *tp );

/*---------------------------------------------------------------------*/
void    init96Tabs      ( void );
void    free96Tabs      ( int nSender );

/*---------------------------------------------------------------------*/
int             AllocT30        ( int bKanal );
void    FreeT30         ( int bKanal );

/*---------------------------------------------------------------------*/
int     TXDataENQ     ( T30PARAMS *tp, unsigned char *buff, int len );
int     TXDataENQ1    ( T30PARAMS *tp, int val );
#define FAX1_StopTimer(a)      a->Durat[0] = 0
#define FAX2_StopTimer(a)      a->Durat[1] = 0
#define FAX3_StopTimer(a)      a->Durat[2] = 0
#define FAX1_TimerSet(a)           (a->Durat[0] != 0)
#define FAX2_TimerSet(a)           (a->Durat[1] != 0)
#define FAX3_TimerSet(a)           (a->Durat[2] != 0)
void    encode1D( T30PARAMS *tp, CSFF *tf, int color, int len );
void    mmh             ( T30PARAMS *tp, CSFF *tf, int color, int len );
int             CheckTimer      ( T30PARAMS *tp );



unsigned int Resource_Alloc	( unsigned int MaxPromille, unsigned int MinPromille);
void		 Resource_Free	( unsigned int UsedPromille);
/*=====================================================================*\
	#define getByte(tp ) ( AXDataDEQ1(tp) & 0x0ff )
\*=====================================================================*/
int E1_TxDatenFill		( T30PARAMS *tp );
int E1_TxDatenGetByte	( T30PARAMS *tp );
int	E1_TxDatenGetBytes	( T30PARAMS *tp, unsigned char *buff, unsigned int len );
int	E1_RxDatenFree		( T30PARAMS *tp );


/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
#ifdef FAXGSM
void    initIRQs        ( T30PARAMS *tp );
/*---------------------------------------------------------------------*/
#define GSM_SYNC    0
#define GSM_INSYNC  1
#define GSM_BCS_TRA 2
#define GSM_BCS_REC 3
#define GSM_MSG_REC 4
#define GSM_MSG_TRA 5
#define GSM_NO_SYNC 9

#endif
#endif
