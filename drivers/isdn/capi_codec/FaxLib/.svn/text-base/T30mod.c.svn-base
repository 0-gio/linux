/*================================================================================*\
\*================================================================================*/
#include <linux/capi_codec.h>
#include <linux/kernel.h>
#include <linux/zugriff.h>

#include "T30Codec.h"
#include "T30Modem.h"
#include "codec_init.h"

static void		InitFaxMod_RxTxCommon(			const struct _capicodec_openparam * param, T3x *tp, const void * additionalBuf );
static int		initFaxMod_Rx(					const struct _capicodec_openparam * param, T3x *tp );
static int		initFaxMod_Tx(					const struct _capicodec_openparam * param, T3x *tp );
static int		CheckTimer	(					T3x *tp );

#if USE_VERBOSE_MESSAGES
	void * globalSyncTime	= NULL;
#endif

static int DeInitFaxMod( T3x *tp );
    
struct SRxECM_;
static void			SSyncTime_Init(					SSyncTime * p );
static void			Init3Timers(					T3x * tp );
static void			InitConfig(						T3x * tp );
static void			InitRxECM(						struct SRxECM_ * p );
void				Delete_SSyncTime(				SSyncTime * p );
static void			SSyncTime_Ctor(					SSyncTime * p );
static void			SSyncTime_Dtor(					SSyncTime * p );
static void 		SSyncTime_Sync(					SSyncTime * p );
static int			SSyncTime_GetSyncTime_ms( 		const SSyncTime * p );
static void 		SSyncTime_Update(		 		SSyncTime * p, int inlen );
static void			SFF_ProcessDataFromFritzFax(	T3x *tp, unsigned char * buf, int len );

static void			EvalCodecSpecificParms(			T3x *tp, unsigned char * codecSpecParms );
#if 0
static void			NCPI_Output(					T3x *tp );
#endif
static void			NCPI_B3_WriteAll(				SNCPI_B3 * p );
static void			NCPI_B3_WriteCStruct_Prot4(		SNCPI_B3 * p );
static void			NCPI_B3_WriteCStruct_Prot5(		SNCPI_B3 * p );
static unsigned int	NCPI_B3_GetCStruct_Prot4(		SNCPI_B3 * p );
static unsigned int	NCPI_B3_GetCStruct_Prot5(		SNCPI_B3 * p );
static void			NCPI_B3_SetParms(				SNCPI_B3 * p );
static void 		NCPI_B3_Init_Prot4(				SNCPI_B3_Prot4 * p, T3x *tp );
static void 		NCPI_B3_Init_Prot5(				SNCPI_B3_Prot5 * p, T3x *tp );
static void 		NCPI_B3_InitBase(				SNCPI_B3 * p, T3x *tp );
static int			OnCloseParam0( T3x *tp, const unsigned char * fctName ); 

static const unsigned int ncpiMagic = 0x35DF02AC;

static const SCfg configTest = {
	/*bCallerAllowsECM*/									1,
	/*bCallerAllows2D*/										1,
	/*bCallerAllowsT6*/										1,
	/*bCallerAllowsJPEG*/									0,
	/*bCallerAllowsJPEG_ifAllowedByB3Protocol*/				0,		
	/*bCallerAllowsJBIG*/									0,

	/*bCalleeProposesECM*/									1,
	/*bCalleeProposes2D*/									1,
	/*bCalleeProposesT6*/									1,
	/*bCalleeProposesJPEGColourMode*/						0,	
	/*bCalleeProposesJPEGColourMode_ifAllowedByB3Protocol*/	0,					
	/*bCalleeProposesJBIG*/									0,

	/*DISRate*/												nRX_14400,	
	/*DISPaperWidth*/										W_A4,			
	/*DISPaperLength*/										L_UNLIMITED,
	/*DISMinScanLineTime*/									T_0,		
};


static const SCfg configStandard = {
	/*bCallerAllowsECM*/									1,	// don't touch
	/*bCallerAllows2D*/										1,	// don't touch
	/*bCallerAllowsT6*/										1,	// don't touch
	/*bCallerAllowsJPEG*/									0,	// don't touch
	/*bCallerAllowsJPEG_ifAllowedByB3Protocol*/				0,	// don't touch		
	/*bCallerAllowsJBIG*/									0,	// don't touch

	/*bCalleeProposesECM*/									1,	// don't touch
	/*bCalleeProposes2D*/									1,	// don't touch
	/*bCalleeProposesT6*/									1,	// don't touch
	/*bCalleeProposesJPEGColourMode*/						0,	// don't touch	
	/*bCalleeProposesJPEGColourMode_ifAllowedByB3Protocol*/	0,	// don't touch					
	/*bCalleeProposesJBIG*/									0,	// don't touch

	/*DISRate*/												nRX_14400,		// don't touch		
	/*DISPaperWidth*/										W_A4,			// don't touch			
	/*DISPaperLength*/										L_UNLIMITED,	// don't touch
	/*DISMinScanLineTime*/									T_0,
};

static T3x s_tp;    // Speicher statisch anlegen

/*================================================================================*\
 * T30toSFF-Coding
 * Es ist gewaehrleistet, dass immer ein Buffer uebergeben wird
 * Input sind T30 Daten - Output sind  SFF-Daten fuer den Stack
 * Der inoutbuf muss entsprechend ueberschrieben werden!
 * ret: Laenge der Daten
\*================================================================================*/


#if 0
static  void T30_Rcv_RxFunc_Output( unsigned char *inoutbuf, int inlen, unsigned int *param )
{
	int i;
	static int j	= 0;


	for( i = 0; i < inlen; i++ )
	{
		infomsg( "%02x ", inoutbuf[i] );
		j++;
		if( j == 16 )
		{
			infomsg( "\n" );
			j	= 0;
		}
	}
}
#endif

unsigned int T30_Rcv_RxFunc	( void *handle, unsigned char *inoutbuf, unsigned int inlen, unsigned int *param)
{
	T3x *tp = ( T3x * ) handle;
	int cmd;
#define TIMER_CTRL_8_MS  64 

	if( !tp || tp->MAGIC != THE_MAGIC_NUMBER ) return 0;

    if(*param != tp->ToSink_InSlotParam) {
        *param = tp->ToSink_InSlotParam;
        return 0;
    }
	tp->TimeStamp += TIMER_CTRL_8_MS;
	tp->syncTime.Update( &tp->syncTime, TIMER_CTRL_8_MS);

	if( tp->rxFUNC ) 
		tp->rxFUNC ( tp, ( short * ) inoutbuf, inlen / 2 );

	if( tp->rxMODEM) 
		tp->rxMODEM( tp, ( short * ) inoutbuf, inlen / 2 );

	cmd = CheckTimer( tp );
	if( cmd /*&& tp->T3xState*/ )
	{
		CallByTimer( tp, cmd, CDS( "T30_Rcv_RxFunc()" ) );
	}
//- SFF umkopieren -----------------------------------------------------------------
	inlen = SFF_DEQUEUE( tp, inoutbuf, tp->outsffbufsize);	// Peter: copy the part of the sff queue which fits
															//   to tp->outsffbufsize from sff queue to inoutbuf. 
	tp->ByteCount += inlen;

    return inlen;
}




/*================================================================================*\
 * Handshaking 
 * ret: != 0 Fehlerwert der zum Abbau fuehrt
 * evtl. Daten vom Stack werden komplett ignoriert
 * es muessen exakt outlinbufsize Daten zurueckgeliefert werden
\*================================================================================*/
unsigned int T30_Rcv_TxFunk	( void *handle, unsigned char **inoutbuf, unsigned int *inoutlen, unsigned int *param)
{
	T3x *tp = ( T3x * ) handle;
	unsigned int fill;

	if( !tp || tp->MAGIC != THE_MAGIC_NUMBER)  return 1;
    /*--- die Rueckabewerte sind fix, damit PLC nicht zuschlaegt ---*/
	*inoutbuf = tp->outlinbuf;
    *inoutlen = tp->outlinbufsize;

	if( tp->txFUNC ) 
		tp->txFUNC( tp );

	fill = AQDataFILL( tp );
	if( fill > tp->outlinbufsize) fill = tp->outlinbufsize;
    
    if(tp->outlinbufsize > fill)memset(&tp->outlinbuf[fill], 0, tp->outlinbufsize - fill);
	AQDataDEQ( tp, tp->outlinbuf, fill );

    *param = tp->FromSrc_OutSlotParam;
	return RV_GetRetVal( tp->pRvStateMachine );
}


unsigned int T30_Rcv_NCPI( void *handle )
{
	T3x *tp = ( T3x * ) handle;
	if( !tp || tp->MAGIC != THE_MAGIC_NUMBER)
	{
		return (unsigned int)NULL;
	}
	else
	{
		SNCPI_B3 * p45	= tp->pNcpi45;
		//NCPI_Output( tp );
		return p45->GetCStruct( p45 );
	}
}



/*================================================================================*\
	Initialisieren
\*================================================================================*/
void	T30_Init	()
{
}
/*================================================================================*\
	Aufräumen
\*================================================================================*/
void	T30_Release()
{
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
#define EXTRACT_WORD_T30(p)  (((p)[0] << 0) | ((p)[1] << 8))
/*-------------------------------------------------------------------------------------*\
 * Kopiert Src nach Dest und nullterminiert Dest
 * MaxDest: maximale Größe (inklusive Nullbyte!) des DestBuffers
\*-------------------------------------------------------------------------------------*/
static __inline char *strlimitcpy(char *Dest, char *Src, unsigned int SrcLen, unsigned int MaxDest) {
    unsigned int MaxLen = min(SrcLen, MaxDest - 1); 
    memcpy(Dest, Src, MaxLen);
    Dest[MaxLen] = 0;
    return Dest;
}

/*================================================================================*\
\*================================================================================*/
/*--- static int Kanal = 0; ---*/
void *T30_Rcv_Open	(struct _capicodec_openparam *param)
{
    T3x *tp = &s_tp;

    if (tp->used == 1) {
        infomsg( "[T30]\tT30_Rcv_Open(): used = 1\n" );
        return NULL; 
    }
	infomsg( "[T30]\tT30_Rcv_Open %d\n ", sizeof( T3x ));

    capicodec_module_get();

	memset( tp, 0, sizeof( T3x ));
    
	EvalCodecSpecificParms( tp, param->codec_specificparam );
	
	if( !initFaxMod_Rx( param, tp ) )
	{
		printk( "[T30]\tT30_Rcv_Open(): error initFaxMod_Rx failed\n" );
        DeInitFaxMod(tp);   // Aufräumen im Fehlerfall
		return NULL;
	}

	SetAndCall( tp, &ST_recFax2Mail, 0, CDS( "T30_Rcv_Open" ) );
    tp-> used = 1;
	
 	return (void *)tp;
}


static void InitConfig( T3x * tp )
{
#if CONFIG_FOR_CHECK_IN
	tp->cfg	= configStandard;
#else
	tp->cfg	= configTest;
#endif

	//cfg->bCallerAllowsECM 										= cfgSrc->bCallerAllowsECM;						
	//cfg->bCallerAllows2D 										= cfgSrc->bCallerAllows2D; 						
	//cfg->bCallerAllowsT6  										= cfgSrc->bCallerAllowsT6;  						
	//cfg->bCallerAllowsJPEG_ifAllowedByB3Protocol				= cfgSrc->bCallerAllowsJPEG_ifAllowedByB3Protocol;
	//cfg->bCallerAllowsJBIG										= cfgSrc->bCallerAllowsJBIG;					

	//cfg->bCalleeProposesECM										= cfgSrc->bCalleeProposesECM;
	//cfg->bCalleeProposes2D										= cfgSrc->bCalleeProposes2D;
	//cfg->bCalleeProposesT6										= cfgSrc->bCalleeProposesT6;
	//cfg->bCalleeProposesJPEGColourMode_ifAllowedByB3Protocol	= cfgSrc->bCalleeProposesJPEGColourMode_ifAllowedByB3Protocol;
	//cfg->bCalleeProposesJBIG									= cfgSrc->bCalleeProposesJBIG;

	//cfg->bCallerAllowsJPEG				= cfgSrc->bCallerAllowsJPEG;				// will be changed in InitB3ProtocolDependentParms
	//cfg->bCalleeProposesJPEGColourMode	= cfgSrc->bCalleeProposesJPEGColourMode;	// will be changed in InitB3ProtocolDependentParms

	if( tp->cfg.bCalleeProposesJPEGColourMode_ifAllowedByB3Protocol && !tp->cfg.bCalleeProposesECM )
	{
		infomsg( "InitConfig() error: jpeg needs ECM\n" );
		tp->cfg.bCalleeProposesJPEGColourMode_ifAllowedByB3Protocol	= 0;
	}

	//cfg->DISRate				= cfgSrc->DISRate;				// don't change!
	//cfg->DISPaperWidth			= cfgSrc->DISPaperWidth;		// don't change!
	//cfg->DISPaperLength			= cfgSrc->DISPaperLength;		// don't change!
	//cfg->DISMinScanLineTime		= cfgSrc->DISMinScanLineTime;	// don't change!	
}

static void InitB3ProtocolDependentParms( T3x * tp )
{
	SCfg * cfg					= &tp->cfg;
	SB3Configuration * b3Cfg	= &tp->B3Config;

	if( b3Cfg->bEnableJPEGNegociation )
	{
		cfg->bCallerAllowsJPEG				= cfg->bCallerAllowsJPEG_ifAllowedByB3Protocol;
		cfg->bCalleeProposesJPEGColourMode	= cfg->bCalleeProposesJPEGColourMode_ifAllowedByB3Protocol;
	}
	else
	{
		cfg->bCallerAllowsJPEG				= 0;
		cfg->bCalleeProposesJPEGColourMode	= 0;
	}


	if( b3Cfg->B3Protocol == B3PROTOCOL_4 )
	{
		NCPI_B3_Init_Prot4( &tp->ncpi4, tp );
		tp->pNcpi45							= (SNCPI_B3 *)&tp->ncpi4;
	}
	else
	{
		assert( b3Cfg->B3Protocol == B3PROTOCOL_5 );
		NCPI_B3_Init_Prot5( &tp->ncpi5, tp );
		tp->pNcpi45							= (SNCPI_B3 *)&tp->ncpi5;
	}
}



static void InitCallingToneProtection( SCNG_Protection * p )
{
	p->bCarrierDetected		= 0;
	p->numConsecZeros		= 0;
}

static void InitRxECM( SRxECM * p )
{
	memset( p, 0, sizeof( *p ) );
	p->PPScmd	= 0xff;
}

/*--- Speicherinitialisierung für Faxempfänger ---*/
static int initFaxMod_Rx(const struct _capicodec_openparam * param, T3x *tp ) 
{
	const unsigned int	maxODSize	= param->FromSrc_MaxOutDataSize;
	const size_t		memSize		= maxODSize + sizeof( Rx_t3x );
	Rx_t3x *			r			= NULL;
	void *				p			= NULL;
    int i;

    tp->pTxTab_V29_V14 = NULL;
    tp->ecmdata = NULL;	 
	infomsg( "maxODSize %d sizeof( Rx_t3x )%d\n", maxODSize, sizeof( Rx_t3x ) );
	p = malloc( memSize );
	if ( !p )
	{
		printk( "[T30]\tinitFaxMod_Tx() error malloc RX_t3x failed\n" );
		tp->mallocFail	= 1;
		tp->pBuf		= NULL;
		return 0;
	}
	memset( p, 0, memSize ); 

	InitFaxMod_RxTxCommon( param, tp, p );
	r			= (Rx_t3x *) ( p + maxODSize );
	tp->pBuf		= p;
	tp->pCsff				= &r->csff;
	SFFdecodeBufInit( tp->pCsff );
	SFFQ_Init( &tp->pCsff->sffQueue, tp );

	tp->pRxFctPointers		= &r->rxFctPointers;
    /*--- allocate ECMData ---*/
    tp->ecmdata	= (ECMDATA *)&r->ecmdataArr;
    for (i = 0; i < NUM_RX_ECM_FRAMES; i++) {
        tp->ecmdata[i].data = NULL;
    }
    for (i = 0; i < NUM_RX_ECM_FRAMES; i++) {
        tp->ecmdata[i].data = malloc(ECM_DATA_SIZE);
        if (tp->ecmdata[i].data == NULL) {
            printk( "[T30]\tinitFaxMod_Tx() error malloc ecmdata failed\n" );
            return 0;
        }
    }

	tp->pRxECM				= &r->rxECM;
	InitRxECM( tp->pRxECM );
	tp->pEcmPageCounter		= &r->ecmPageCounter;
	tp->pRxModem			= &r->rxModem;
	PPS_SM_Init( &r->ppsStateMachine );
	tp->pRxPpsStateMachine	= ( void * )&r->ppsStateMachine;
	RV_InitRx( &r->rvStateMachine );
	tp->pRvStateMachine		= ( void * )&r->rvStateMachine;
	tp->pRetransmit			= &r->retransmit;
	tp->bCallerNotReceiver	= 0;
   
	return 1;
}


static int initFaxMod_Tx(const struct _capicodec_openparam * param, T3x *tp ) 
{
	const unsigned int	maxODSize	= param->FromSrc_MaxOutDataSize;
	const size_t		memSize		= maxODSize + sizeof( Tx_t3x );
	Tx_t3x *			t			= NULL;
	void *				p			= NULL;

	//infomsg( "no error maxODSize %d sizeof( Tx_t3x )%d\n", maxODSize, sizeof( Tx_t3x ) );

	p = malloc( memSize );
    
	if ( !p )
	{
		printk( "[T30]\tinitFaxMod_Tx() error malloc failed\n" );
		tp->mallocFail	= 1;
		tp->pBuf		= NULL;
		return 0;
	}

	memset( p, 0, memSize ); 

	InitFaxMod_RxTxCommon( param, tp, p );

	t			= (Tx_t3x *) ( p + maxODSize );

	tp->pBuf		= p;

	tp->pCsff				= (CSFF*)				&t->csff;
	SFFdecodeBufInit( tp->pCsff );
	SFFQ_Init( &tp->pCsff->sffQueue, tp );

	tp->pTxFctPointers		= &t->txFctPointers;

	tp->pTxECM				= &t->txECM;				// ECM structure for sending
	TxECM_Init( tp );

	tp->pModemFactory		= &t->modemFactory;
	InitModemFactory( tp->pModemFactory );

	tp->pCngState			= &t->cngState;

	tp->pFlowCtrl			= &t->flowCtrl;
	SFlowControl_Init( tp );

	tp->pDCSParms			= &t->DCSParms;

	tp->pTxsff				= &t->txsff;
	txSFFinit( tp->pTxsff, M_INIT );	// Peter: start with DOKUHEADER

	tp->pStateMachine		= &t->stateMachine;
	SM_Init( tp );

	PPS_SM_Init( &t->ppsStateMachine );
	tp->pPpsStateMachine	= (void *)	&t->ppsStateMachine;

	RV_InitTx( &t->rvStateMachine );
	tp->pRvStateMachine	= ( void * )&t->rvStateMachine;

	tp->bCallerNotReceiver	= 1;

#if TEST_TX_ECM
	ECM_Test_Init( &glob_ECMTest, tp );
#endif

	return 1;
}

static void InitFaxMod_RxTxCommon(const struct _capicodec_openparam * param, T3x *tp, const void * additionalBuf ) 
{
    tp->outlinbuf		     = (unsigned char *) additionalBuf;       
	tp->outlinbufsize        = param->FromSrc_MaxOutDataSize;
	tp->outsffbufsize        = param->ToSink_MaxOutDataSize;
    tp->ToSink_InSlotParam   = param->ToSink_InSlotParam;
    tp->FromSrc_OutSlotParam = param->FromSrc_OutSlotParam;
	//infomsg( "no error param->ToSink_MaxOutDataSize %d\n", param->ToSink_MaxOutDataSize );

    //tp->LocalID[0]		= 0;
	tp->MAGIC			= THE_MAGIC_NUMBER;

	tp->numErrsInPageThreshold		= 4;
	InitCallingToneProtection( &tp->cngProt );
	//InitConfig( &tp->cfg );
	InitConfig( tp );
	InitB3ProtocolDependentParms( tp );
	SSyncTime_Init( &tp->syncTime );
	Init3Timers( tp );
	SFFDataQinit( tp );
}



void FreeTablesIfAllocated( T3x * tp )
{
	if( tp->pTxTab_V29_V14 )
	{
		//infomsg( "FreeTablesIfAllocated() \n" );	
		free( tp->pTxTab_V29_V14 );
		tp->pTxTab_V29_V14	= NULL;
	}
}

static int DeInitFaxMod( T3x *tp )
{
    int i;
    infomsg("DeInitFaxMod \n");
    Delete_SSyncTime( &tp->syncTime );
    FreeTablesIfAllocated( tp );
    if (tp->ecmdata) {
        for (i = 0; i < NUM_RX_ECM_FRAMES; i++) {
            if (tp->ecmdata[i].data) {
                free(tp->ecmdata[i].data);
                tp->ecmdata[i].data = NULL; 
            }
        }
    }
    if( tp->pBuf ) {
        free(tp->pBuf);
        tp->pBuf = NULL;
    }
    memset(tp, 0, sizeof(T3x));
    return 0;
}

/*================================================================================*\
 * param: 0 freigeben, sonst Abbauwunsch aktiv von Codectreiber signalisieren
 * und noch nichts freigeben!
 \*================================================================================*/
int T30_Rcv_Close( void *handle, unsigned int param )
{
    T3x *			tp	= (T3x *)handle;

    infomsg( "[T30]\tT30_Rcv_Close\n" );

    if(tp) {
        capicodec_module_put();
    }
    if(param) 
    {
        infomsg( "T30_Rcv_Close() param 1\n" );
        if( tp )
        {
            return (int)RV_GetRetVal( tp->pRvStateMachine );
        }
        else
        {
            printk( "[T30]\tT30_Rcv_Close error\n" );
            return 0;
        }
    }

    if( tp )
    {
        infomsg( "[T30]\t<<< recFax2Mail close - %ld Bytes generiert \n", tp->ByteCount );

        return OnCloseParam0( tp, "T30_Rcv_Close" );
    }
    return 0;
}



/*================================================================================*\
 * Kommentar veraltet!
 * T30toSFF-Coding
 * Es ist gewaehrleistet, dass immer ein Buffer uebergeben wird
 * Input sind T30 Daten - Output sind  SFF-Daten fuer den Stack
 * Der inoutbuf muss entsprechend ueberschrieben werden!
 * ret: Laenge der Daten

 * accepts linear samples	

 \*================================================================================*/
unsigned int T30_Caller_RxFunc( void *handle, unsigned char *inoutbuf, unsigned int inlen, unsigned int *param)
{

    T3x *tp = ( T3x * ) handle;
    int cmd;

    if( !tp || tp->MAGIC != THE_MAGIC_NUMBER ) return 0;

    if(*param != tp->ToSink_InSlotParam) {
        *param = tp->ToSink_InSlotParam;
        return 0;
    }
    tp->TimeStamp += inlen;
    if( tp->rxFUNC ) 
    {
        tp->rxFUNC ( tp, ( short * ) inoutbuf, inlen / 2 );
    }
    tp->syncTime.Update( &tp->syncTime, inlen );

    if( tp->rxMODEM) 
        tp->rxMODEM( tp, ( short * ) inoutbuf, inlen / 2 );

    cmd = CheckTimer( tp );
    if( cmd /*&& tp->T3xState*/ )
    {
        CallByTimer( tp, cmd, CDS( "T30_Caller_RxFunc()" ) );
    }

    return 0;
}


/*================================================================================*\
 * Kommentar veraltet!
 * Handshaking 
 * ret: != 0 Fehlerwert der zum Abbau fuehrt
 * evtl. Daten vom Stack werden komplett ignoriert
 * es muessen exakt outlinbufsize Daten zurueckgeliefert werden

 * accepts SFF data and generates linear samples, which are written to another buffer,
 * so that inoutbuf is changed
 \*================================================================================*/


unsigned int T30_Caller_TxFunc( void *handle, unsigned char **inoutbuf, unsigned int *inoutlen, unsigned int *outparam)
{
    T3x *			tp = ( T3x * ) handle;
    unsigned int	fill;
    void *			sm;


    if( !tp || (tp->MAGIC != THE_MAGIC_NUMBER))  return 1; 

    sm	= tp->pRvStateMachine;
    *outparam = tp->FromSrc_OutSlotParam;

    if( RV_BProcessData( sm ) )
    {
        SFF_ProcessDataFromFritzFax( tp, *inoutbuf, *inoutlen );
    }

    /*--- die Rueckabewerte sind fix, damit PLC nicht zuschlaegt ---*/
    *inoutbuf = tp->outlinbuf;
    *inoutlen = tp->outlinbufsize;

    if( tp->txFUNC ) 
        tp->txFUNC( tp );

    fill = AQDataFILL( tp );

    if( fill > tp->outlinbufsize) 
        fill = tp->outlinbufsize;

    if(tp->outlinbufsize > fill)	
    {
        memset(&tp->outlinbuf[fill], 0, tp->outlinbufsize - fill);
    }
    AQDataDEQ( tp, tp->outlinbuf, fill );
    {
        unsigned int rv	= RV_GetRetVal( sm );
        if( rv == 0x00010000 )
        {
            //infomsg( "R" );
        }
        else if( rv == 0 )
        {
            //infomsg( "A" );
        }
        else
        {
            infomsg( "rv = 0x%08x\n", rv );
        }

    }
    return RV_GetRetVal( sm );
}


/*================================================================================*\
  \*================================================================================*/
/*--- static int KanalSend = 0; ---*/
void *T30_Caller_Open	(struct _capicodec_openparam *param)
{

    T3x *	tp = ( T3x * ) malloc( sizeof( T3x ) /*+ param->FromSrc_MaxOutDataSize*/);

    msgNoArg( "T30_Caller_Open()" );

    if( !tp )
    {
        printk( "[T30]\tT30_Caller_Open(): error malloc failed\n" );
        return NULL;
    }
    capicodec_module_get();

    //infomsg( "Caller no error sizeof( T3x ) %d\n", sizeof( T3x ) );

    memset( tp, 0, sizeof( T3x ));

    EvalCodecSpecificParms( tp, param->codec_specificparam );

    if( !initFaxMod_Tx( param, tp ) )
    {
        printk( "[T30]\tT30_Caller_Open(): error initFaxMod_Tx() failed\n" );
        return NULL;
    }

    CNG_EnterState( tp );

    return (void *)tp;
}

/*================================================================================*\
 * param: 0 freigeben, sonst Abbauwunsch aktiv von Codectreiber signalisieren
 * und noch nichts freigeben!
 \*================================================================================*/
int	T30_Caller_Close	( void *handle, unsigned int param )
{
    T3x *			tp	= (T3x *)handle;
    if(tp) {
        capicodec_module_put();
    }
    if(param)	// caller indicates that the entire SFF data has been transmitted to the fax driver
    {
        infomsg( "[T30]\tT30_Caller_Close() param 1\n" );
        if( tp )
        {
            tp->pFlowCtrl->bSFFComplete	= 1;
            return (int)RV_GetRetVal( tp->pRvStateMachine );

        }
        else
        {
            printk( "[T30]\tT30_Caller_Close() error\n" );
        }
        return 0;
    }

    if( tp )
    {
        infomsg( "[T30]\t<<< T30_Caller_Close close  - %ld Bytes generiert\n", tp->ByteCount ); // co Klocwork fix
        return OnCloseParam0( tp, "T30_Caller_Close" );
    }
    return 0;
}


void ReportTimers( T3x *tp )
{
    msgNoArg( "ReportTimers" );
    infomsg( "ReportTimers() Timer1, Timer %d Durat %d\n",	tp->Timer[0], tp->Durat[0] );
    infomsg( "ReportTimers() Timer2, Timer %d Durat %d\n",	tp->Timer[1], tp->Durat[1] );
    infomsg( "ReportTimers() Timer3, Timer %d Durat %d\n",	tp->Timer[2], tp->Durat[2] );
}


/*================================================================================*\
  \*================================================================================*/
#define TIMERMUL 16
void FAX_SetTimer	( T3x *tp, int index, int msec )
{

    tp->Timer[index]    = tp->TimeStamp; // wird in RX_FUNK gesetzt
    tp->Durat[index]    = msec * TIMERMUL;	// pv TIMERMUL is the number of received bytes in one ms,
    //  so Durat is a duration in number of bytes
    //	printf( "set Timer %d akt %d durat %d\n", index + 1,		tp->Timer[index], tp->Durat[index] / TIMERMUL ); 
}
/*================================================================================*\
  \*================================================================================*/
void FAX_ResetTimer	( T3x *tp, int index  )
{

    tp->Timer[index]    =
        tp->Durat[index]    = 0;
}


/*=====================================================================*\
  \*=====================================================================*/
static int	CheckTimer	( T3x *tp )
{
    int i;
    size_t actTime, delta;	// times in number of received bytes

    actTime = tp->TimeStamp;
    for( i = 0; i < 3; i++ )
        if( tp->Durat[i] )
        { 
            delta = actTime - tp->Timer[i];
            if( delta > tp->Durat[i] )
            { 
                //				infomsg( "TIMER%d : %d msec\n", i + 1, tp->Durat[i] / TIMERMUL );
                tp->Durat[i] = 0;
                return( TIMEROFF + i );
            }
        }
    if( !tp->pRxECM )
        return 0;
    if (tp->pRxECM->ecmDec)
        return T30_RX_ECM;
    else
        return 0;
}


static void  SSyncTime_Ctor( SSyncTime * p )
{
    assert( p );
    if( !p )
    {
        infomsg( "SSyncTime_Ctor(): error: null pointer\n" );
        return;
    }

    p->nReceivedBytes	= (int)0x80000000;
    p->bIsSynchronized	= 0;
    p->Dtor				= SSyncTime_Dtor;
    p->Sync				= SSyncTime_Sync;
    p->GetSyncTime_ms	= SSyncTime_GetSyncTime_ms;
    p->Update			= SSyncTime_Update;
}

static void SSyncTime_Dtor( SSyncTime * p )
{
    assert( p );
    if( !p )
    {
        infomsg( "SSyncTime_Dtor(): error: null pointer\n" );
        return;
    }
    memset( p, 0, sizeof( *p ) );
}

static void SSyncTime_Sync( SSyncTime * p )
{
    assert( !p->bIsSynchronized );
    if( p->bIsSynchronized )
    {
        msgNoArg( "SSyncTime_Sync(): multiple synchronizations are not allowed!" );
        return;
    }
    p->nReceivedBytes	= 0;
    p->bIsSynchronized	= 1;
}

static int SSyncTime_GetSyncTime_ms( const SSyncTime * p )
{
    int			time_ms;
    const int	log2_timePerByte_ms	= 4;	// one byte is transfered every 1/16 ms (rate of short samples is 8 kHz)

    //if( !p->bIsSynchronized )
    //{
    //	return 9999;
    //}

    time_ms	= p->nReceivedBytes >> log2_timePerByte_ms;

    return time_ms;

}

static void SSyncTime_Update( SSyncTime * p, int inlen )
{
    p->nReceivedBytes += inlen;
}


static void SSyncTime_Init( SSyncTime * p )
{
    memset( p, 0, sizeof( *p ) );	

    p->Ctor	= SSyncTime_Ctor;
    p->Ctor( p );

#if USE_VERBOSE_MESSAGES
    if( globalSyncTime ) // already in use
    {
        globalSyncTime	= NULL;		// avoid use by two users
    }
    else
    {
        globalSyncTime	= (void *)p;
    }
#endif
}


void Delete_SSyncTime( SSyncTime * p )
{
    //infomsg( "Delete_SSyncTime()\n" );
    memset( p, 0, sizeof( *p ) );
#if USE_VERBOSE_MESSAGES
    globalSyncTime	= NULL;
#endif
}

static void TIM_Init( STimer * tm, T3x * tp, int idx123, int retval )
{
    if( !tm )
    {
        infomsg( "TIM_Init(): error null pointer\n" );
        return;
    }

    assert( 1 <= idx123 );
    assert( idx123 <= 3);

    tm->bInUse		= 0;
    tm->idx012		= idx123 - 1;
    tm->retval		= retval;
    tm->period_ms	= 0;
    tm->tp			= tp;
}


static void	Init3Timers( T3x * tp )
{
    //STimers * t	= &tp->timers;
    STimers *	ts	= &tp->timers;
    TIM_Init( &ts->timer1, tp, 1, TIMER1 );
    TIM_Init( &ts->timer2, tp, 2, TIMER2 );
    TIM_Init( &ts->timer3, tp, 3, TIMER3 );
}


static void SFF_Enqueue( T3x *tp, unsigned char * buf, int len )
{
    const SQStatus * s	= &tp->pFlowCtrl->sffQ;

    if( len && !s->IsSat( s ) )
    {
        SFF_ENQUEUE( tp, buf, len );	// writes from inoutbuf to sff queue
    }
    else
    {
        if( len )
        {
            infomsg( "sff Q sat\n" );
        }
    }

    if( s->IsSat( s ) )
    {
        RV_EventHandler( tp->pRvStateMachine, &EV_SFFQueueSaturated );
    }
    else
    {
        RV_EventHandler( tp->pRvStateMachine, &EV_SFFQueueNotSaturated );
    }

}

void EnqRTC( T3x *tp )
{
    tp->fctCollTx->EnqRTC( tp );
}


static void SFF_ProcessDataFromFritzFax( T3x *tp, unsigned char * buf, int len )
{
    int					cnt			= 0;		// must not be static !!!!!!!!	
    static int			debugCnt	= 0;
    SSM_Statemachine *	sm			= tp->pStateMachine;


    //if( len )
    //{
    //	infomsg( "~%d ", len );
    //}

    SFF_Enqueue( tp, buf, len );

    while( StateMachine_Tick( tp, cnt ) )	
    {
        if( !(debugCnt & 0x07f) )
        {
            infomsg( "*" );
        }

        //infomsg( "*" );
        if( !txSFF( tp ) )
        {
            if( tp->pTxsff->bError )
            {
                DCN_EnterState( tp,	&RV_Illegal_parameter_coding );
                return;
            }
            EnqRTC( tp );
            //tp->EnqRTC( tp );
        }
        cnt++;
        debugCnt++;
    }

    sm->state->EnqToTxDataQ( sm );
}


static void EvalCodecSpecificParms( T3x *tp, unsigned char * codecSpecParms )
{
    SB3Configuration * b3Cfg	= &tp->B3Config;

    if( !codecSpecParms )
    {
        infomsg( "EvalCodecSpecificParms() error null pointer\n" );
        return;
    }

    if( codecSpecParms ) {
        unsigned int len;
        unsigned char * cp = codecSpecParms;
        if(*cp == 0xFF) {
            len = EXTRACT_WORD_T30(cp+1);
            cp +=3;
        } else {
            len = *cp;
            cp += 1;
        } 
        /*--- printk("T30_Open: len=%d '%*B'\n", len, len, cp); ---*/
        //infomsg("EvalCodecSpecificParms: len=%d \n", len );
        //if(len >= 2) cp += 2, len -=2;              /*--- T30_Ext; ---*/
        if(len >= 2)
        {
            /*--- T30_Ext; ---*/
            unsigned short ext	= extract_le_unaligned_word( cp );

            if( !ext )
            {
                b3Cfg->B3Protocol	= B3PROTOCOL_4;
            }
            else
            {
                assert( ext == 1 );
                b3Cfg->B3Protocol	= B3PROTOCOL_5;
            }

            //infomsg( "EvalCodecSpecificParms() B3Protocol %d\n", tp->B3Protocol );

            cp += 2;
            len -=2;              
        }

        //infomsg( "EvalCodecSpecificParms() no error B3Protocol %d\n", b3Cfg->B3Protocol );

        if(len >= 2)		/*--- T30_ResOption; ---*/
        {
            if( b3Cfg->B3Protocol == B3PROTOCOL_5 )
            {
                unsigned short ext				= extract_le_unaligned_word( cp );
                unsigned short bit10			= ( ext & ( 1 << 10 ) ) >> 10;
                b3Cfg->bEnableJPEGNegociation	= bit10;
            }
            else
            {
                b3Cfg->bEnableJPEGNegociation	= 0;
            }

            //infomsg( "EvalCodecSpecificParms() no error bEnableJPEGNegociation %d\n", b3Cfg->bEnableJPEGNegociation );

            cp += 2;
            len -=2;              
        }
        if(len >= 2) cp += 2, len -=2; else len = 0;/*--- T30_Format; ---*/
        if(len) {
            /*--- cstruct T30_StationIDfill = AQDataFILL( tp )[] ---*/
            strlimitcpy(tp->LocalID, (char *)(cp+1), *cp, sizeof(tp->LocalID)); 
            len -= *cp, cp += *cp + 1;
            //infomsg("LocalId: '%s'\n", tp->LocalID);
        }
        if(len) {
            /*--- cstruct T30_HeadLine[] ---*/
            /*--- strlimitcpy(p->HeadLine, (char *)(cp+1), *cp, sizeof(p->HeadLine));  ---*/
            len -= *cp, cp += *cp + 1;
        }

        //infomsg( "EvalCodecSpecificParms() len %d\n", len );

    }
}

#if 0
static void NCPI_Output( T3x *tp )
{
    SNCPI_B3 *		p45	= tp->pNcpi45;
    unsigned char *	c	= (unsigned char *)p45->GetCStruct( p45 );
    unsigned char	len	= *c;
    int i;

    infomsg( "NCPI_Output() " );
    infomsg( "%s", p45->name );
    infomsg( "\n" );

    for( i = 0; i < len; i++ )
    {
        infomsg( "[%d] 0x%02x\n", i, c[i+1] );
    }
}
#endif

static void	NCPI_B3_WriteAll( SNCPI_B3 * p )
{
    if( !p )
    {
        infomsg( "NCPI_B3_WriteAll() error null pointer\n" );
        return;
    }

    p->SetParms( p );
    p->WriteCStruct( p );
}


static void	NCPI_B3_WriteCStruct_Prot4( SNCPI_B3 * p )
{
    SNCPI_B3_Prot4 *					p4	= ( SNCPI_B3_Prot4 * )p;
    SNCPI_B3_Prot45_CStructElements *	e	= &p4->cSElems;
    unsigned char *						c	= p4->cstruct;

    SET_BYTE( (void*)c, p4->cStructLen );
    c += sizeof( p4->cStructLen );

    SET_WORD( (void*)c, e->rate );
    c += sizeof( e->rate );

    SET_WORD( (void*)c, e->resolution );
    c += sizeof( e->resolution );

    SET_WORD( (void*)c, e->format );
    c += sizeof( e->format );

    SET_WORD( (void*)c, e->pages );
    c += sizeof( e->pages );

    SET_BYTE( (void*)c, e->receiveIDLen );
    c += sizeof( e->receiveIDLen );

    memcpy( c, e->receiveID, sizeof( e->receiveID ) );
    c += sizeof( e->receiveID );

#if ACTIVATE_MESSAGES
    {
        unsigned char *	last	= p4->cstruct + sizeof( p4->cstruct );
        assert( c == last );
        //infomsg( "NCPI_B3_WriteCStruct_Prot4 c 0x%08x, last 0x%08x \n ", c, last );
        //infomsg( "NCPI_B3_WriteCStruct_Prot4 sizeof( p4->cstruct ) %d  ", sizeof( p4->cstruct ) );
        //infomsg( "NCPI_B3_WriteCStruct_Prot4 sizeof( SNCPI_B3_Prot45_CStructElements ) %d  ", sizeof( SNCPI_B3_Prot45_CStructElements ) );
    }
#endif

    assert( p4->magic == ncpiMagic );

}

static void	NCPI_B3_WriteCStruct_Prot5( SNCPI_B3 * p )
{


    SNCPI_B3_Prot5 *					p5	= ( SNCPI_B3_Prot5 * )p;

    SNCPI_B3_Prot45_CStructElements *	e	= &p->cSElems;
    unsigned char *						c	= p5->cstruct;

    //infomsg( "NCPI_B3_WriteCStruct_Prot5 no error\n" );

    SET_BYTE( (void*)c, p5->cStructLen );
    c += sizeof( p5->cStructLen );

    SET_WORD( (void*)c, e->rate );
    c += sizeof( e->rate );

    SET_WORD( (void*)c, e->options );
    c += sizeof( e->options );

    SET_WORD( (void*)c, e->format );
    c += sizeof( e->format );

    //infomsg( "NCPI_B3_WriteCStruct_Prot5 no error, pages %d\n", e->pages );

    SET_WORD( (void*)c, e->pages );
    c += sizeof( e->pages );

    SET_BYTE( (void*)c, e->receiveIDLen );
    c += sizeof( e->receiveIDLen );

    memcpy( c, e->receiveID, sizeof( e->receiveID ) );
    c += sizeof( e->receiveID );

#if ACTIVATE_MESSAGES
    {
        unsigned char *	last	= p5->cstruct + sizeof( p5->cstruct );
        assert( c == last );
        //infomsg( "NCPI_B3_Prot5_WriteCStruct c 0x%08x, last 0x%08x \n ", c, last );
        //infomsg( "NCPI_B3_Prot5_WriteCStruct sizeof( ncpi5->cstruct ) %d  ", sizeof( ncpi5->cstruct ) );
        //infomsg( "NCPI_B3_Prot5_WriteCStruct sizeof( SNCPI_B3_Prot45_CStructElements ) %d  ", sizeof( SNCPI_B3_Prot45_CStructElements ) );
    }
    assert( p5->magic == ncpiMagic );
#endif
}

static unsigned int	NCPI_B3_GetCStruct_Prot4( SNCPI_B3 * p )
{
    SNCPI_B3_Prot4 * p4	= (SNCPI_B3_Prot4 *)p;

    return (unsigned int)p4->cstruct;
}

static unsigned int	NCPI_B3_GetCStruct_Prot5( SNCPI_B3 * p )
{
    SNCPI_B3_Prot5 * p5	= (SNCPI_B3_Prot5 *)p;

    return (unsigned int)p5->cstruct;
}

static void	NCPI_B3_SetParms( SNCPI_B3 * p )
{
    SNCPI_B3_Prot45_CStructElements *	e							= &p->cSElems;
    const SActualCaps *					a							= &p->tp->actualCaps;
    T3x *						tp							= p->tp;
    const unsigned short				nativeFormat				= 8;	// format as described in options
    const unsigned short				SFF_default					= 0;
    /*--- 	const unsigned short				plainFaxFormat_modifiedRead	= 1; ---*/
    const int							bJPEG						= ( a->JPEG && a->JPEGFullColorMode );

    memset( e, 0, sizeof( *e ) );

    //infomsg( "NCPI_B3_SetParms no error\n" );

    e->cstructLen	= 0;

    if( tp->bCallerNotReceiver )
    {
        const SModemFactory	* mf	= tp->pModemFactory;

        if( !mf->GetCurrent )
        {
            infomsg( "NCPI_B3_SetParms() error: !mf->GetCurrent\n" );
            return;
        }

        if( !mf->GetCurrent( mf ) )
        {
            infomsg( "NCPI_B3_SetParms() error: no modem in training or after fallback\n" );
            return;
        }

        e->rate						= (unsigned short)mf->GetCurrent( mf )->rate;
        e->pages					= tp->nSentPages;
        //infomsg( "NCPI_B3_SetParms no error, caller , npages %d\n", e->pages );

    }		
    else
    {
        if( bJPEG )
        {
            e->pages				= tp->pEcmPageCounter->numReceivedPages;
            //infomsg( "NCPI_B3_SetParms no error JPEG, receiver, npages %d\n", tp->pEcmPageCounter->numReceivedPages );

        }
        else
        {
            e->rate 				= (unsigned short)tp->pRxModem->rxBitRate;
            e->pages				= tp->nReceivedPages;
            //infomsg( "NCPI_B3_SetParms no error no JPEG, receiver , npages %d\n", e->pages );
        }
    }

    e->resolution	= a->fine;

    //infomsg( "NCPI_B3_SetParms rate %d\n", e->rate );

    {
        unsigned short	optionsBit0_enableHighRes					= e->resolution;
        unsigned short	optionsBit1_faxPollingRequestOrIndication	= 0;
        unsigned short	optionsBit2_anotherDocRequestOrIndication	= 0;
        unsigned short	optionsBit10_JPEG_T4						= bJPEG;
        unsigned short	optionsBit11_JBIG_T34						= 0;
        unsigned short	optionsBit12_JBIG_progressiveBiLevel		= 0;
        unsigned short	optionsBit13_MR								= a->_2D;
        unsigned short	optionsBit14_MMR							= a->T6;
        unsigned short	optionsBit15_noECM							= !a->ECM;

        //infomsg( "NCPI_B3_SetParms jpeg %d\n", optionsBit10_JPEG_T4 );

        e->options	= 	( optionsBit0_enableHighRes						  )	|				
            ( optionsBit1_faxPollingRequestOrIndication	<<  1 ) |
            ( optionsBit2_anotherDocRequestOrIndication	<<  2 ) |	
            ( optionsBit10_JPEG_T4						<< 10 ) |		
            ( optionsBit11_JBIG_T34						<< 11 ) |
            ( optionsBit12_JBIG_progressiveBiLevel		<< 12 ) |
            ( optionsBit13_MR							<< 13 ) |
            ( optionsBit14_MMR							<< 14 ) |
            ( optionsBit15_noECM						<< 15 );

    }


    if( bJPEG )
    {
        e->format	= nativeFormat;
    }
    else 
    {
        e->format	= SFF_default;		// this is the format of the sff file the reveiver writes. It does not
        //  neccessarily match the format of the sff data which is transmitted. 
    }

    assert( sizeof( e->receiveID ) == sizeof( tp->RemoteID ) );
    memcpy( e->receiveID, tp->RemoteID, sizeof( e->receiveID ) );
    e->receiveIDLen	= sizeof( e->receiveID );
}


static void NCPI_B3_Init_Prot4( SNCPI_B3_Prot4 * p, T3x *tp )
{
    //infomsg( "NCPI_B3_Init_Prot4 no error\n" );

    memset( p, 0, sizeof( *p ) );
    NCPI_B3_InitBase( (	SNCPI_B3 * )p, tp );
    p->WriteCStruct	= NCPI_B3_WriteCStruct_Prot4;
    p->GetCStruct	= NCPI_B3_GetCStruct_Prot4;
    p->cStructLen	= sizeof( p->cstruct ) - 1;
    p->magic		= ncpiMagic;
    p->name			= "NCPI B3 Protocol 4";

}

static void NCPI_B3_Init_Prot5( SNCPI_B3_Prot5 * p, T3x *tp )
{
    //infomsg( "NCPI_B3_Init_Prot5 no error\n" );

    memset( p, 0, sizeof( *p ) );
    NCPI_B3_InitBase( (	SNCPI_B3 * )p, tp );
    p->WriteCStruct	= NCPI_B3_WriteCStruct_Prot5;
    p->GetCStruct	= NCPI_B3_GetCStruct_Prot5;
    p->cStructLen	= sizeof( p->cstruct ) - 1;
    p->magic		= ncpiMagic;
    p->name			= "NCPI B3 Protocol 5";
}

static void NCPI_B3_InitBase( SNCPI_B3 * p, T3x *tp )
{
    memset( p, 0, sizeof( *p ) );
    p->WriteAll		= NCPI_B3_WriteAll;
    p->WriteCStruct	= NULL;
    p->GetCStruct	= NULL;
    p->SetParms		= NCPI_B3_SetParms;
    p->tp			= tp;
    p->name			= NULL;
}

void PrintMarker( void )
{
#if USE_VERBOSE_MESSAGES
    SSyncTime * t	= (SSyncTime *)globalSyncTime;
    if( t )
    {
        infomsg( "[T30 %6d]   ", t->GetSyncTime_ms( t ) );
    }
    else
    {
        infomsg( "[T30       ]   " );
    }
#else
    infomsg( "[T30	]   " );
#endif
}


void msgNoArg_( const char * text )
{
    PrintMarker();
    infomsg( "%s", text );
    infomsg( "\n" );
}

void ReportUnexpectedType( const char * fctName, int cmd )
{
    PrintMarker();
    infomsg( "%s", fctName );
    infomsg( "() error: invalid or unexpected type: " );
    infomsg( "%s", T30commandName( cmd ) );
    infomsg( " 0x%08x\n", cmd );
    infomsg( "\n" );
}



static int OnCloseParam0( T3x *tp, const unsigned char * fctName ) 
{
    void *		sm	= tp->pRvStateMachine;
    int			rv;
    SNCPI_B3 *	p45	= tp->pNcpi45;

    RV_EventHandler( tp->pRvStateMachine, &EV_CloseParam0 );
    rv		= (int)RV_GetRetVal( sm );

    infomsg( "%s", fctName );
    infomsg( "() param 0, returns \"" );
    infomsg( "%s", RV_GetRetValName( sm ) );
    infomsg( "\"" );
    infomsg( "   \n" );

    p45->WriteAll( p45 );
    //NCPI_Output( tp );

    DeInitFaxMod( tp );

    return rv;
}


