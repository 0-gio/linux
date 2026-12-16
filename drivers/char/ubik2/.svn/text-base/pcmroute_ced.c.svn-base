#if defined(__KERNEL__) || defined(__DSP__) || defined(MAINTEST)
#include "pcmroute.h"
#include "pcmroute_intern.h"
#define	SNIFF_TX_RX 0 
#if SNIFF_TX_RX
#include "pcmlink_main.h"
#endif
#endif/*--- #if defined(__KERNEL__) || defined(__DSP__) ---*/

#include "basop.h"
#define DBG 0 
#if DBG
#define DBG_INF(args...)     printk(args)   /*--- Debug INfo ------*/
#else
#define DBG_INF(args...)
#endif

/*------------------------------------------------------------------------------*\
    maximale Eingangsamplitude +- 4096 
    bufferlen 32
    filterbandbreite 15 Hz, bei 30 Hz sichere nichterkennung    
\*------------------------------------------------------------------------------*/
#define THRES2100 (100*100)
#define LINEARSHIFT 3
#define EC_TOLINEAR(sample) ((((int)(sample)+4)>>LINEARSHIFT) )
/*--- Bandpass für AM ---*/
#define CHECK_AM 1 
#define CHECK_PR 1 
#define REPLACE_ANSAM 1
static const short TAB_A[2]={-29729, 15581}; // -1.8145  0.9510
static const short TAB_B[2]={-401, 401};   // 0.0245<<14


static inline void checkPR(FAX_TONE *p, uint32 Sum, uint32 SumY) {
    /*------------ find a phase reversal with 400 to 500 ms delay ---------*/

    if (SumY < Sum/4)
    {
        if ((p->CntANSam > (380*8)/32)  && (p->CntANSam < (500*8)/32)){
#if CHECK_AM        
            if (17*p->power[0] > p->power[1]) { // Check AM --> Sicherheit erhöhen
#endif
                p->IsANSam = 1; // reversal zwischen 400 und 500 ms
                p->ANSam_ampl = 0;
                DBG_INF("Phase reversal --> IsANSam %d\n", p->CntANSam);
#if CHECK_AM        
            }
#endif
        }
        p->CntANSam= 1;
    }
    else if(p->CntANSam) {
        p->CntANSam++;
    }
}

/*--- AM 15kHz Bandpass: ---*/
static inline void checkAM(FAX_TONE *p, uint32 Sum, uint32 SumY, uint32 SumAM)  {
#if CHECK_AM        
    sint32 y;
    
    /*--- Filter ---*/
    y=(TAB_B[0]*p->DL[3] + (sint32)SumAM * TAB_B[1] - p->DL[0]*TAB_A[0] - p->DL[1] * TAB_A[1])>>14;
    /*--- DBG_INF("y %d %d %d %d %d\n",TAB_B[0]*p->DL[3] , (sint32)SumAM*TAB_B[1], p->DL[0]*TAB_A[0], ---*/
                                            /*--- p->DL[1]* TAB_A[1], y); ---*/     
    p->DL[3] = p->DL[2];
    p->DL[2] = SumAM;
    p->DL[1] = p->DL[0];
    p->DL[0] = y;
    /*--- exp. Mittelwert ---*/
    if (p->Cnt2100 == 4) {
        p->ymean[0] = L_abs(y);
        p->ymean[1] = SumAM;
    }
    else {
        p->ymean[0] = (L_abs(y) + 19 * p->ymean[0])/20;    
        p->ymean[1] = (SumAM + 19 * p->ymean[1])/20;
    }
    /*--- DBG_INF("M %d %d \n", p->ymean[0], p->ymean[1]); ---*/
    /*--- Power ---*/
    p->power[1] += p->ymean[1];
    p->power[0] += p->ymean[0];
    
    DBG_INF("Power %d %d %d \n", p->power[0], p->power[1], p->power[1]/p->power[0]  );

    if (p->CntANSam > (300*8)/32) {
        /*--- DBG_INF("%d, %d \n", p->power[0], p->power[1]); ---*/
        if (14*p->power[0] > p->power[1]) {
            p->IsANSam = 1;
            p->ANSam_ampl = 0;
            DBG_INF("AM --> IsANSam %d\n", p->CntANSam);
        }
    }
#endif
#if CHECK_PR
    checkPR(p, Sum, SumY);
#else
    if (p->CntANSam) {
        p->CntANSam++;
    }
#endif
    /*--- DBG_INF("ANSam %d \n",p->CntANSam); ---*/
}

/*--------------------------------------------------------------------------------*\
  bufferlen 32
  filterbandbreite 15 Hz, bei 30 Hz sichere nichterkennung    
  \*--------------------------------------------------------------------------------*/
#if !defined(NDEBUG)
static inline int process32samples(unsigned char slot_idx, short *data, FAX_TONE *p, enum _slotparameter CodecParam) {
#else/*--- #if !defined(NDEBUG) ---*/
static inline int process32samples(short *data, FAX_TONE *p, enum _slotparameter CodecParam) {
#endif/*--- #else ---*//*--- #if !defined(NDEBUG) ---*/
    int i;
    sint32 y=0;
    uint32 Sum=0,SumY=0, SumAM=0;    
    short In;

#if !defined(NDEBUG)
    slot_idx = slot_idx;
#endif
    for (i=0;i<32;i++) {
        In = EC_TOLINEAR(*data++);
        y = (In - p->TDL[1])/8;    // Aussteuereserve für PCM Daten
        y -= (5082 * p->TDL[2] + 32005 * p->TDL[3])>>15;
        p->TDL[3] = p->TDL[2];
        p->TDL[1] = p->TDL[0];
        p->TDL[0] = In;
        p->TDL[2] = y;
        Sum +=  (In*In);
        SumY += (y*y)/16;     // so effektiv wieder wie In normiert mit V = 2 !!!  
        SumAM += abs_s(In);
    }



    Sum  >>= 3;    // output normieren: 
    SumY /= 30;    // Verstaerkung filter jetzt ca 2, Korrektur zu V=86
    SumY -= Sum;
    if(p->Is2100Hz)
    {  
        /*--------------------------------- ANSam Erkennung -------------------*/
        if(!p->IsANSam && (CodecParam & SLOT_CED_NO_ANSam) ) {  // nur bei VOIP
            checkAM(p, Sum, SumY, SumAM);
        }
    }
    else {
        p->IsANSam = p->CntANSam = 0;
    }

    /*--- Entscheidung 2100 Hz ---*/
    p->DetOut += SumY;
    if( (p->Cnt+=32) >= 512 ) {    /*--- nach 64 msec ---*/
        p->Cnt = 0;
        if(p->DetOut > 0) {
            if(!p->Is2100Hz) {
                p->Is2100Hz = 1; 
                p->CntANSam = 1;
                memset(p->power, 0, sizeof(p->power));
            }
        }
        else {
            p->Is2100Hz = 0;
        }
        p->DetOut = 0;  // hier kleiner negativer wert als Threshold eintragen
    }
    if( Sum < (THRES2100) ) {
        p->Is2100Hz = 0;
    }
    if (p->Is2100Hz) {
        p->Ampl += Sum;
    }
    return p->Is2100Hz;
}
/*--- in millisekunden ca 250/450 msec max filterdelay experimentell ermittelt  ---*/
/*--- #define MIN_CED_SIGNAL      (2600 -250) ---*/
#define MIN_CED_SIGNAL      (1500 -250)     /*--- aufgeweicht, da sich keiner mehr an die Spec haelt !!! ---*/
#define MAX_CED_SIGNAL      (4000 + 450)
#define CED_LOESCH_ZEIT     (800)

/*------------------------------------------------------------------------------*\
  32*n samples 8kHz werden erwartet
  Variablenbuffer muss 9 ints zur verfuegung stellen
  ist len > 20000 koennen CEDs verschluckt werden
  \*------------------------------------------------------------------------------*/
#if !defined(NDEBUG)
sint32 _pcmroute_ced(unsigned char slot_idx, enum _slotparameter CodecParam, FAX_TONE *pHandle, unsigned char **buf, unsigned short * plen)
#else/*--- #if !defined(NDEBUG) ---*/
sint32 _pcmroute_ced(enum _slotparameter CodecParam, FAX_TONE *pHandle, unsigned char **buf, unsigned short * plen) 
#endif/*--- #else ---*//*--- #if !defined(NDEBUG) ---*/
{
    int i;
    sint32 erg=0;
    short *sbuf = (short *) *buf;
#if REPLACE_ANSAM    /*--- ANSam ersetzen: ---*/
    short *retBuf = (short *) pHandle->buf;
#endif
    int cnt =  *plen / sizeof(short) / 32;

    if((CodecParam & SLOT_PARAM_CODEC_MASK) != SLOT_LIN) {
        return 0;
    }

#if SNIFF_TX_RX
    if (pHandle->Cnt2100) {
        pcmlink_socket_writebuffer( 1, (short *)sbuf, *plen/2 );
    }
#endif

    for( i=0 ; i< cnt; i++ )  /*--- len in bytes ---*/
    {
        if(!process32samples(
#if !defined(NDEBUG)
                    slot_idx,
#endif/*--- #if !defined(NDEBUG) ---*/
                    &sbuf[32*i], pHandle, CodecParam)) {


            if((pHandle->Cnt2100 > MIN_CED_SIGNAL) && (pHandle->Cnt2100 < MAX_CED_SIGNAL)) {   
                erg = pHandle->Cnt2100;    
                DBG_INF("[CED] %d %d \n", erg, pHandle->IsANSam);
                pHandle->IsANSam = 0;
                pHandle->Cnt2100 = 0;
                break;
            }
            pHandle->Is2100Hz = pHandle->Cnt2100 = pHandle->Ampl = pHandle->IsANSam = 0;
        } else {
            pHandle->Cnt2100 += 4;  // 4 ms per step
            DBG_INF("%d \n", pHandle->Cnt2100);
        }
    }
#if REPLACE_ANSAM    /*--- ANSam ersetzen: ---*/
    if (pHandle->IsANSam && pHandle->Cnt2100) 
    {
#define SAMPLE_FREQ 8000
#define CED_TONE 2100
        unsigned short tone_freq;
        int len= *plen / sizeof(short);
        if (!pHandle->ANSam_ampl) {
            unsigned short ampl_fac;
            ampl_fac = pHandle->Ampl/(8*pHandle->Cnt2100*105);
            /*--- DBG_INF("[CED] CodecParam %x %d %d %d\n", CodecParam, len, pHandle->Ampl, pHandle->Ampl/(8*pHandle->Cnt2100*105)); ---*/
            for (pHandle->ANSam_ampl = 1; pHandle->ANSam_ampl < 40; pHandle->ANSam_ampl++) {
                if (pHandle->ANSam_ampl *pHandle->ANSam_ampl >= ampl_fac ) {
                    break; 
                }
            }
        }
        /*--- DBG_INF("[CED] amp %d\n", p->ANSam_ampl ); ---*/
        tone_freq = pcmroute_tonefreq(CED_TONE, SAMPLE_FREQ);
        pcmroute_sintone(tone_freq , &pHandle->startfreq, retBuf, pHandle->ANSam_ampl, 1, len ); 
        *buf = pHandle->buf;
    }
#endif 

    if(pHandle->Cnt2100 > CED_LOESCH_ZEIT) 
    { 
        /*--- *plen = 0; ---*/
    } 

    return erg;
}
#if defined(TEST)
#include <stdio.h>
#include <sys/time.h>
/*--------------------------------------------------------------------------------*\
  gcc pcmroute_ced.c -Wall -DMAINTEST -DTEST -Wall -ggdb -O0 -o ced -Dprintk=printf
  \*--------------------------------------------------------------------------------*/
int main(int argc, char *argv[]){
    char *filein = "fax.pcm";
    unsigned char tmp[128];
    FILE *fr;
    sint32 Vars[9] = {0,0,0,0,0,0,0,0,0}, siglen;
    int len, cnt = 0;

    if(argc > 1) {
        filein = argv[1];
    }
    fr = fopen(filein, "rb");
    if(fr == NULL) {
        return 1;
    }
    for(;;) {
        len = fread(tmp, 1, sizeof(tmp), fr);
        if(len != sizeof(tmp)) break;

        cnt += len / 2;
        if((siglen = pcmroute_ced(8, SLOT_LIN, Vars, tmp, &len))){
            printf("CED detected begin at %d msec - signal=%ld msec\n", cnt / 8 - siglen * 4, siglen * 4);
            fclose(fr);
            return 0;
        }
    }
    printf("No CED in %d msec\n", cnt / 8);
    fclose(fr);
    return 0;
}
#endif
