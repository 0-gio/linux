#ifdef ECHO_CANCEL

#include "ecdebug.h"
#include "intecho.h"

#ifdef VOIP_FPGA
//static 
#ifdef WIN32
ECVARS ec[MAX_B_CHANNELS];
#else
far ECVARS ec[MAX_B_CHANNELS];
#endif
#define EC_SILENCE (tSample)0
#else /* VOIP_FPGA */

#include "revpcm.h"
ECVARS ec[MAX_B_CHANNELS];
#define EC_SILENCE (tSample)0xaa

#endif /* VOIP_FPGA */

/*--------------------------------------------------------------------------*\
	Version aus echo.c hierher
\*--------------------------------------------------------------------------*/
static char Version[]="[EC:V1.57 FLMS]";

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
#define LINEARSHIFT 3

#ifdef VOIP_FPGA

#define EC_TOLINEAR(sample) ( (tReal)(((sample)+4)>>LINEARSHIFT) )
#define EC_FROMLINEAR(sample) ( (tSample)((sample)<<LINEARSHIFT) )

#else /* VOIP_FPGA */

#define EC_TOLINEAR(sample) ( (tReal)revPCMtab[sample] )
#define EC_FROMLINEAR(sample) ( (tSample)(PCMgen(sample)) )

#endif /* VOIP_FPGA */

/*------------------------------------------------------------------------------*\
    maximale Eingangsamplitude +- 4096 
    bufferlen 32
    filterbandbreite 15 Hz, bei 30 Hz sichere nichterkennung    
\*------------------------------------------------------------------------------*/
#define THRES2100 (50*50)

static int diff_filt2100(tReal *tx,tReal *rx,int *dlayline) {
    int i;
    int y=0;
    int *p=dlayline;
    int Sum=0,SumY=0;    
    int In ;
    int Cnt = p[4];
    int Flag = p[5];
    int DetOut = p[6];

    for (i=0;i<32;i++) {
        In = (int)(tx[i]+rx[i])>>1;
        y = (In - p[1])/8;    // Aussteuereserve für PCM Daten
        y -= (5082 * p[2] + 32005 * p[3])>>15;
    //	for(k=3;k>=1;k--) p[k] = p[k-1];
        p[3] = p[2];
        p[1] = p[0];
        p[0] = In;
        p[2] = y;
        Sum +=  (In*In);
        SumY += (y*y)/16;     // so effektiv wieder wie In normiert mit V = 2 !!!  
    }
    
    Sum  >>= 5;    // output normieren: 
    SumY /= 24;    // Vertaerkung filter jetzt ca 2, Korrektur zu V=86
    SumY -= Sum;

    DetOut += SumY;
    if( (Cnt+=32) >= 512 ) {
        Cnt = 0;
        if(DetOut > 0) Flag = 1;
        else           Flag = 0;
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


/*------------------------------------------------------------------------------*\
        32*n samples 8kHz werden erwartet
        Variablenbuffer muss 9 ints zur verfuegung stellen
        ist len > 20000 koennen CEDs verschluckt werden
\*------------------------------------------------------------------------------*/
static int IsCED (tReal *tx,tReal *rx,int *Vars,int len) {
	int Cnt = Vars[8];
	int i;
	int erg=0;
   
    for( i=0 ; i<(len>>5) ; i++ ) {
		if( !diff_filt2100(tx,rx,Vars) ) {
            if( 4*Cnt > (2600-250) && 4*Cnt < (4000 + 450) ) {   
                /*  in millisekunden ca 250/450 msec max filterdelay
                    experimentell ermittelt 
                */
                erg = 1;    
			}
            Cnt = 0;
        }
		Cnt++;
		tx+=32;
		rx+=32;
    }
	Vars[8] = Cnt;
    return erg;
}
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
		p->delaybuf[wi++] = in[ri];
		ri+=in_incr;
		if( wi >= DELAYLEN ) wi = 0;
	}

	p->DelayWrite = wi;
}
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static int getfromdelayline(tReal *out,unsigned int len,ECVARS *p) {
    unsigned int i, ri = p->DelayRead;
	for (i=0;i<len;i++) {
		p->flms.x[i] = out[i]; // TODO: Kommentar wat hier passiert
		out[i] = EC_TOLINEAR(p->delaybuf[ri++]);
		if( ri >= DELAYLEN ) ri = 0;
	}
	p->DelayRead = ri;
	return len;
}
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void EC_TxToAnalog(
	unsigned int bKanal, 
	const tSample *src, 
	int src_incr, 
	unsigned int len
)
{
    ECVARS *p = &ec[bKanal];
	
	/* do nothing */
	if( p->doAdaptation==0 ) 
		return;

	filldelayline( p, src, src_incr, len);

	if( p->TxFirst ) {
#if !defined(VOIP_FPGA) && !defined(__linux__)
		p->TxStart = clock();
#endif
		p->TxFirst = 0;
	}

	p->TxBlockCnt++; 
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
#if defined(UBIK2) && !defined(VOIP_FPGA)

#define MAX_UNSIGNED_INT ((unsigned int)-1)

static void EC_MeasureDelay( ECVARS *p )
{
#ifdef VOIP_FPGA
	/* Test für DSP */
	p->DelaySamples += FLMS_BLOCK_LEN+90;
#else /* VOIP_FPGA */
	int delay = 0;

	p->RxStart = clock();
	if( p->RxStart < p->TxStart )
		delay = MAX_UNSIGNED_INT - p->TxStart + p->RxStart +1;
	else
		delay = p->RxStart - p->TxStart;

	p->DelaySamples += FLMS_BLOCK_LEN - (delay<<3);
#if !defined(NDEBUG) && 0
	DebugPrintf("[ECHO][INF] Delay chan=%d is %d ms [%d samples] [r%d,t%d]\n",
		bKanal, delay, p->DelaySamples, p->RxBlockCnt, p->TxBlockCnt
	);
#endif
#endif /* VOIP_FPGA */

}
#endif

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
#ifdef WIN32
extern FILE *fpxls;
#endif

static int fade[16] = {
	32768/ 1, 32768/ 2, 32768/ 3, 32768/ 4,
	32768/ 5, 32768/ 6, 32768/ 7, 32768/ 8,
	32768/ 9, 32768/10, 32768/11, 32768/12,
	32768/13, 32768/14, 32768/15, 32768/16
};

void EC_RxFromAnalog(
	unsigned int bKanal, 
	const tSample *src, int src_incr,
	tSample *dst, int dst_incr, 
	unsigned int len
)
{
	unsigned int i;
	int ri = 0;
	int wi = 0;
	int bAdapt=0;
	int bFarTalk=0;
	int bNearTalk=0;
	tReal *wo;
	int RxPower,TxPower,WxPower,ExPower;
	ECVARS *p = &ec[bKanal];
	int amp=32768;

	/* do nothing */
    if(p->doAdaptation==0) 
		return;

	/* messung von Tx/Rx Delay */
	if( p->RxFirst ) {
		/* wenn noch kein Tx, dann nichts zu canceln */
		if( p->TxFirst ) {
			p->RxBlockCnt++;   
			return;
		}
		p->RxFirst = 0;
#if defined(UBIK2) && !defined(VOIP_FPGA)
		EC_MeasureDelay(p);
#endif
		p->DelayRead -= p->DelaySamples;
	}

	/* if no buffer only correction of delay buffer */
	if( !src || !dst ) {
		p->DelayRead += len;
		if( p->DelayRead >= DELAYLEN )
			p->DelayRead-=DELAYLEN;
		return;
	}

	/* compose TmpRx from possible smaller blocks of data */
	/* conversion to linear pcm */
	ri = 0;
    for(i=0;i<len;i++) {
		p->TmpRx[p->TmpRxWritePos+i] = EC_TOLINEAR(src[ri]);
		ri+=src_incr;
	}
	p->TmpRxWritePos+=len;
	if( p->TmpRxWritePos>=FLMS_BLOCK_LEN )
		p->TmpRxWritePos=0;

	/* if TmpRx has FLMS_BLOCK_LEN, cancel now !!! */
	if( p->TmpRxWritePos==0 ) {
	p->TmpTx = p->flms.x + FLMS_BLOCK_LEN;
	getfromdelayline(p->TmpTx,FLMS_BLOCK_LEN,p);

	/* measurement of Tx-/Rx-Power */
    RxPower = 0;
    TxPower = 0;
    for(i=0;i<FLMS_BLOCK_LEN;i++) {
        RxPower += p->TmpRx[i]*p->TmpRx[i];
        TxPower += p->TmpTx[i]*p->TmpTx[i];    
    } 

    if(IsCED(p->TmpTx,p->TmpRx,p->CED_Vars,FLMS_BLOCK_LEN)) {
#if !defined(NDEBUG)
        DebugPrintf("[ECHO][INF] CED detected\n");
#endif
        p->doAdaptation=0;
		return;
    }

	/* FLMS filter */
	wo = FLMSfilter(p->TmpTx,&p->flms) ;
	/* calc of error signal in TmpRx */
	/* and measure Power of error and filter signal */
	WxPower=ExPower=0;
	for(i=0;i<FLMS_BLOCK_LEN;i++) {
		p->TmpRx[i] = (tReal)(p->TmpRx[i] - wo[i]);
		WxPower += wo[i]*wo[i];
		ExPower += p->TmpRx[i]*p->TmpRx[i];
	}

	/* NLP & DTD */
#define ETHR (80*80)*FLMS_BLOCK_LEN
	bFarTalk  = TxPower > ETHR;
	bNearTalk = RxPower > ETHR && ExPower > ETHR;
	bAdapt=0;
#if 1
	/* NLP = Non Linear Process */
	if( bFarTalk && !bNearTalk ) {
		if( p->NLPshift<15 ) 
			p->NLPshift++;
		/* fade out */
	}
	else {
		if( p->NLPshift>4 ) 
			p->NLPshift-=4;
		else                
			p->NLPshift=0;
		/* fade in */
	}
#endif
	/* DTD = Double Talk Detection */
	if( bFarTalk && TxPower>RxPower/2 ) bAdapt = 1;

	/* FLMS adaption */
    if( bAdapt ) {
        FLMSadaptor(p->TmpRx,&p->flms);
    }
#ifdef WIN32
	if( !fpxls ) {
		fpxls=fopen("echo.xls","wt");
		if( fpxls ) fprintf( fpxls,"TxPower\tRxPower\tWxPower\tExPower\tbAdapt\n");
	}
	if( fpxls ) fprintf( fpxls,"%d\t%d\t%d\t%d\t%d\n",TxPower,RxPower,WxPower,ExPower,bAdapt);
#endif
	} /* Cancel End */

	/* convert error signal */
	amp = fade[p->NLPshift];
	wi = 0;
	for(i=0;i<len;i++) {
		dst[wi] = EC_FROMLINEAR( ((p->TmpRx[p->TmpRxWritePos+i]*amp)>>15) );
		wi+=dst_incr;
	}

	p->RxBlockCnt++;   
}

/*--------------------------------------------------------------------------*\
	Reset=0 : Reset ohne neue koeffizienten
	Reset=1 : Reset mit komplett neuem Training
	Reset=2 : nur Delaybuffer initialisieren (z.B. XDUs),
	          CED status bleibt erhalten !
\*--------------------------------------------------------------------------*/
void EC_Reset(
	unsigned int bKanal, 
	unsigned int Reset, 
	int Delay
)
{
    int i;
    unsigned char *pcc;
    ECVARS *p = &ec[bKanal];
    pcc = (unsigned char *) &ec[bKanal];

#if !defined(NDEBUG)
	DebugPrintf("[ECHO][INF] EC_Reset(chan=%d,reset=%d,%d)\n",bKanal,Reset,Delay);
	DebugPrintf("[ECHO][INF] memory:%d\n",sizeof(ECVARS));
#endif
	if( bKanal >= MAX_B_CHANNELS ) {
		DebugPrintf("[ECHO][ERR] EC_Reset: only %d channels supported\n",MAX_B_CHANNELS);
		return;
	}

	/* memset ?! */
//	for(i=0;i<sizeof(ECVARS)-sizeof(INT_ECHO_FLMS);i++) pcc[i]=0;
	if( Reset<2 ) 
		for(i=0;i<sizeof(ECVARS);i++) pcc[i]=0;

	for( i=0 ; i<DELAYLEN ; i++ ) p->delaybuf[i]=EC_SILENCE;
    p->DelaySamples = Delay;   
	p->DelayRead = p->DelayWrite = 2*FLMS_BLOCK_LEN;
	p->TxFirst = 1;
	p->RxFirst = 1;
	p->TmpRxWritePos = 0;

	if( Reset>1 ) 
		return;

    p->bkanal = bKanal;
    p->doAdaptation = 1;

	p->NLPshift = 0;

    FLMSreset(/*0.25f,*/Reset,&p->flms) ;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void EC_Init(void)
{
#if !defined(NDEBUG)
	DebugPrintf("[ECHO][INF] EC_Init %s\n",Version);
#endif
	/* IntMakeFftTables(); */
}

#endif /* #ifdef ECHO_CANCEL */
