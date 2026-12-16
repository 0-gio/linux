/*---------------------------------------------------------------------------*\
 *                                                                           *
 *    Modul:	  rxdtmf    Testversion dtmf mit doublequam  Receiver        *
 *                                                                           *
 *    Created    :  01.01.1999  by -mb-                                      *
 *    last Change:  01.01.1999  by -mb-                                      *
 *    hält Q.24 bis auf Spiegelfrequenzen ein ( Unterabtastung )             *
 *                                                                           *
\*---------------------------------------------------------------------------*/
/*--- #include <stdio.h> ---*/
#if defined(__linux__)
#include <linux/string.h>
#else
#include <string.h>
#endif
/*--- #include <stdlib.h> ---*/

#include "cdtmf.h"
#include "modutil.h"
#include "globals.h"
#include "muelaw.h"
#include "pcm.h"
#include "fdebug.h"


#ifdef RD_B1
    #include <timer.h>
#ifdef FDEBUG
    #define TIMING_DEBUGxxxxxxxxxxxxxxxxxxxx
    #include <time.h>
#ifdef TIMING_DEBUG
    static int tdiff=0,maxt=0;
    static int tcount = 0;
#endif
#endif
#endif
#ifdef T1
#define FAXisHardWorking() 0
#endif
    
/*
tested mit generierten testfiles und std telefonmitschnitten
THRES_ON    = 1100     testfiles go*.cut gehen alle durch  + telefone ohne pausen beim Freisprechen ok
THRES_OFF    = 100      sicher gegen flattern
THRES_OFF    = 160      lässt niedrige pegel nach Q.24 gerade noch durch
THRES_ENERGY = 10000, 160000 (FAST)    sicher gegen flattern
THRES_FLOW   = 500      minimum
THRES_FHIGH  = 600      minimum
THRES_AMPDEV = 1024     minimum
THRES_FLOW   = 2000      geht mit ADPCM  51 Fehler
THRES_FHIGH  = 2000      geht mit ADPCM 51 Fehler

THRES_FLOW   = 1350      Mitel S/N Test läauft richtig !!!!!
THRES_FHIGH  = 1350      

*/


#ifdef SLOW
#define THRES_ENERGY  10000
#define THRES_FHIGH   800
#define THRES_FLOW    900
#else
//#define THRES_ENERGY  160000
#define THRES_FHIGH   (800)
#define THRES_FLOW    (900)
#endif

//#define THRES_ON 1100

#define THRES_CARRIER_ON      (200*200)    // Effektivwert^2 200*200 fuer Q.24
#define NEW_THRES_ENERGY  (41*THRES_CARRIER_ON)//(50 * 32768)    // 50 für Q.24 !!  
#define THRES_PAUSE        10          // pause dann, wenn En < En(DTMF)/THRESPAUSE
#define TWIST_LOW          5           // Energieverhältnis  4 = 6dB
#define TWIST_HIGH         6           // 5 tested fuer 6 dB max Twist (Q.24 danish)

/* maximales delataf  high 52   low 31 */
#define  DELTA_F_HIGH 40
#define  DELTA_F_LOW  31

#define  PHI_DEMOD_HIGH   303
#define  PHI_DEMOD_LOW    230

#define  SKALE_I  11




/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
typedef struct RXDTMF
{
	int aLaw;
    int LastRxData;
    int samps[32];
    int HighF,LowF;

    int PhiDemodHigh;
    int PhiDemodLow;
    int PhiOldLow;
    int PhiOldHigh;
    int TestPhiHigh;

int BlockSumSq;
    int BlockCnt;
    int EH[16],FH[16];
    int EL[16],FL[16];
int SaveEH,SaveEL;
    int sqFH[16],sqFL[16];

    int sumFL,sumsqFL,sumEL,sumsqEL;
    int sumFH,sumsqFH,sumEH,sumsqEH;

    int PhiDecHigh[8];
    int PhiDecLow[8];

    int Suchen;
    int Carrier;
    int NoCarrCnt;
	int loeschen;
	int deleteSamples;

    int oldCarrier;
    int SigAmpl;   // nur fuer 1100 Hz tone verwendet
    int DecisionSigAmpl;
    int MsecCarr;
    int Msec1100;
    int MsecFAX;
    int Filt1100[6];
	int CEDaux[9];
    int listen;
	int DecCnt;
	int Linear;

} RXDTMF;

static	RXDTMF rxDTMFs[ MAX_CHANNELS ];


/*---------------------------------------------------------------------------*\
    berechnete Koeffizienten der Hilbertpaare fuer High Low band
    Koeffizientfaktor 20000
\*---------------------------------------------------------------------------*/
static const int HilPairHigh[32] = {
102 ,-66 ,-133 ,565 ,-855 ,471 ,564 ,-1487 ,1487 ,-564 ,-471 ,855 ,-565 ,133 ,66 ,-102 ,
42 ,-160 ,321 ,-234 ,-354 ,1138 ,-1363 ,616 ,616 ,-1363 ,1138 ,-354 ,-234 ,321 ,-160 ,42
};

static const int HilPairLow[32] = {
-109 ,-59 ,215 ,608 ,387 ,-684 ,-1474 ,-786 ,786 ,1474 ,684 ,-387 ,-608 ,-215 ,59 ,109,
21 ,162 ,272 ,-71 ,-840 ,-1024 ,57 ,1405 ,1405 ,57 ,-1024 ,-840 ,-71 ,272 ,162 ,21
};

/*
static int FreqTabHigh[4] =  {1336,1209,1633,1477};
static int FreqTabLow[4] =   {770 , 697, 941, 852};
    DecVec: Zeilen Lowfreqs, Spalten highfreqs
*/

static char DecVec[16] = {'1','4','7','*',
                          '2','5','8','0',
                          '3','6','9','#',
                          'A','B','C','D'};

#define UPDATE_DEMOD()    {  dt.PhiDemodHigh += PHI_DEMOD_HIGH; \
                            if(dt.PhiDemodHigh > 360) dt.PhiDemodHigh -= 360; \
                            dt.PhiDemodLow += PHI_DEMOD_LOW; \
                            if(dt.PhiDemodLow > 360)  dt.PhiDemodLow -= 360;}


#ifndef SLOW
#define   SAVE_SUMS()  { dt.sumFL = dt.sumFL - dt.FL[dt.BlockCnt]; \
                        dt.sumEL = dt.sumEL - dt.EL[dt.BlockCnt]; \
                        dt.sumFH = dt.sumFH - dt.FH[dt.BlockCnt]; \
                        dt.sumEH = dt.sumEH - dt.EH[dt.BlockCnt]; }
#else
#define   SAVE_SUMS()   {}
#endif


    /*------------------------------------------- Phasen berechnen ----*/
#define CALC_FREQHIGH(HI,HQ)  { tmp1 = (int)XYtoPHI((long)HI,(long)HQ) - dt.PhiDemodHigh; \
    if(tmp1 < 0   ) tmp1 += 360;  \
    if(tmp1 > 360) tmp1 -= 360;   \
    tmp2 = tmp1 - dt.PhiOldHigh;  \
    if(tmp2 < 0)   tmp2 += 360;   \
    if(tmp2 > 360)   tmp2 -= 360; \
    dt.FH[dt.BlockCnt] = tmp2;    \
    dt.PhiOldHigh = tmp1; }


#define CALC_FREQLOW(LI,LQ)   { tmp1 = (int)XYtoPHI((long)LI,(long)LQ) -  dt.PhiDemodLow; \
    if(tmp1 < 0   ) tmp1 += 360;   \
    if(tmp1 > 360) tmp1 -= 360;    \
    tmp2 = tmp1 - dt.PhiOldLow;    \
    if(tmp2 < 0   ) tmp2 += 360;   \
    if(tmp2 > 360) tmp2 -= 360;    \
    dt.FL[dt.BlockCnt] = tmp2;     \
    dt.PhiOldLow = tmp1; }

        /*------------------------------------------- spiegelphase berechnen ----*/

#ifndef SLOW
#define CALC_FREQSPIEGEL(HI,HQ)    { tmp1 = (int)XYtoPHI(HighI3,HighQ3) - dt.PhiDemodHigh - 151; \
        if(tmp1 < 0   ) tmp1 += 360; \
        if(tmp1 < 0   ) tmp1 += 360; \
        if(tmp1 > 360) tmp1 -= 360;  \
        if(tmp1 > 360) tmp1 -= 360;  \
        tmp2 = tmp1 - dt.PhiOldHigh; \
        if(tmp2 < 0)   tmp2 += 360;  \
        if(tmp2 > 360)   tmp2 -= 360;\
        tmp2 <<= 3;                  \
        dt.TestPhiHigh = tmp2;  }
#else
#define CALC_FREQSPIEGEL(HI,HQ)   { tmp1 = XYtoPHI(HighI3,HighQ3) - dt.PhiDemodHigh - 151; \
        if(tmp1 < 0   ) tmp1 += 360; \
        if(tmp1 < 0   ) tmp1 += 360; \
        if(tmp1 > 360) tmp1 -= 360;  \
        if(tmp1 > 360) tmp1 -= 360;  \
        tmp2 = tmp1 - dt.PhiOldHigh; \
        if(tmp2 < 0)   tmp2 += 360;  \
        if(tmp2 > 360)   tmp2 -= 360;\
        dt.TestPhiHigh = tmp2;}
#endif

#define RESET_DTMF_DECODER() {\
            memset (dt.EH,0,sizeof(dt.EH)); memset (dt.EL,0,sizeof(dt.EL)); \
            memset (dt.FH,0,sizeof(dt.FH)); memset (dt.FL,0,sizeof(dt.FL)); \
            memset (dt.sqFH,0,sizeof(dt.sqFH)); memset (dt.sqFL,0,sizeof(dt.sqFL)); \
            dt.sumsqEH = dt.sumEH =0; \
            dt.sumsqEL = dt.sumEL =0; \
            dt.sumsqFH = dt.sumFH =0; \
            dt.sumsqFL = dt.sumFL =0; }


/*----------------------------------------------------------------------------*/
/*----- 1100 +- 38 Hz:	 Takt 4000 Hz -----*/
/*----------------------------------------------------------------------------*/
#define _A1_1100_38    303
#define _A2_1100_38    908
#define _V_1100_20     18

/*---------------------------------------------------------------------------*\
   2 nd order IIR  1100 Hz Filter ::: return : summierte absulutwerte
   Abtastfrequenz 4000 Hz   fg = 1100 +- 38 Hz
\*---------------------------------------------------------------------------*/
static int SingleTone1100(int *dat,int *Var) {
int x,y;
int i;
int erg = 0;
  for (i=0;i<16;i++) {
     x = *dat; dat++;
     /*--------------------------------------------------------- BiQuad -----*/
     y =  Var[0] - Var[2]
	 + (- _A1_1100_38 * Var[3] - _A2_1100_38 * Var[4]) / 1024;
     Var[2] = Var[1];
     Var[1] = Var[0];
     Var[4] = Var[3];
     Var[3] = y;
     Var[0] = x;
     if(y > 100) erg += y;
     else        erg -= y;
     }
return erg /(_V_1100_20 / 2)  ;   /*----- doppelte Amplitude -----*/
}

/*------------------------------------ schnipp ---------------------------*/
#ifndef RD_B1
#define THRES2100 (200*200)  // mittleres Quadrat 200 sollte bei ISDN dicke reichen
                             // ca 20 dB unter normalem Faxpegel                   

/*------------------------------------------------------------------------------*\
    Filter + Summierer(x^2) fuer 2100 Hz Filter
    maximale Eingangsamplitude +- 4096 ( 25 % reserve)
\*------------------------------------------------------------------------------*/
static int filt2100(unsigned char *buf,int *dlayline) {
    int i,k;
    int y=0;
    int *p=dlayline;
    int Sum=0;    
    int In ;
    for (i=0;i<32;i++) {
        In = revPCMtab[(int)buf[i]];
#if 1
        y  = 4637*In + 1444*p[0] + 9245* p[1] + 1444*p[2] + 4637 *p[3];
        y -= 639 * p[4] + 4093 *p[5] + 630 * p[6] + 1996*p[7];
        y /= 2048;
        // besser und genauer
#else
        y   = (291*In + 91*p[0] + 581*p[1] + 91*p[2] + 291*p[3])/(128);  // V=128 !!!
        y  -=  ( 511 * p[4] + 3274 *p[5] + 504*p[6] + 1597 * p[7])/1638;
        // uebersteuerungsfester knapp 1 bit Uebersteuerungsreserve
#endif
        for(k=7;k>=1;k--) p[k] = p[k-1];
        p[0] = In;
        p[4] = y;
    
        y   >>= 7;  //(V=128!!!)
        Sum +=  y*y;
    }
    return Sum;
}
/*------------------------------------------------------------------------------*\
    Filter + Summierer(x^2) fuer 2100 Hz Filter
    maximale Eingangsamplitude +- 4096 ( 25 % reserve)
\*------------------------------------------------------------------------------*/
static int filt2100Linear( short *buf,int *dlayline) {
    int i,k;
    int y=0;
    int *p=dlayline;
    int Sum=0;    
    int In ;
    for (i=0;i<32;i++) {
        In = (int)buf[i];
#if 1
        y  = 4637*In + 1444*p[0] + 9245* p[1] + 1444*p[2] + 4637 *p[3];
        y -= 639 * p[4] + 4093 *p[5] + 630 * p[6] + 1996*p[7];
        y /= 2048;
        // besser und genauer
#else
        y   = (291*In + 91*p[0] + 581*p[1] + 91*p[2] + 291*p[3])/(128);  // V=128 !!!
        y  -=  ( 511 * p[4] + 3274 *p[5] + 504*p[6] + 1597 * p[7])/1638;
        // uebersteuerungsfester knapp 1 bit Uebersteuerungsreserve
#endif
        for(k=7;k>=1;k--) p[k] = p[k-1];
        p[0] = In;
        p[4] = y;
    
        y   >>= 7;  //(V=128!!!)
        Sum +=  y*y;
    }
    return Sum;
}

/*------------------------------------------------------------------------------*\
        32*n samples 8kHz werden erwartet
        Variablenbuffer muss 9 ints zur verfuegung stellen
        ist len > 20000 koennen CEDs verschluckt werden
\*------------------------------------------------------------------------------*/
static int IsCED (unsigned char *buf,int *Vars,int len) {
#define Cnt Vars[8]
int i;
int erg=0;
   
    for(i=0;i<len>>5;i++) {
        if(filt2100(buf+32*i,Vars) > (22*THRES2100)) Cnt++;  // 20 statt 32 um statistische schwankungen abzufangen
        else {
            if(4*Cnt > (2600-250) && 4*Cnt < (4000 + 450)) {   
                /*  in millisekunden ca 250/450 msec max filterdelay
                    experimentell ermittelt 
                */
                erg = 1;    
                }
            Cnt = 0;
        }
    }
    return erg;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static int IsCEDLinear ( short *buf,int *Vars,int len) {
int i;
int erg=0;
   
    for(i=0;i<len>>5;i++) {
        if(filt2100Linear(buf+32*i,Vars) > (22*THRES2100)) Cnt++;  // 20 statt 32 um statistische schwankungen abzufangen
        else {
            if(4*Cnt > (2600-250) && 4*Cnt < (4000 + 450)) {   
                /*  in millisekunden ca 250/450 msec max filterdelay
                    experimentell ermittelt 
                */
                erg = 1;    
                }
            Cnt = 0;
        }
    }
    return erg;
}

#endif

short EnKorrHigh[4]={ 3211,755,412,616};
short EnKorrLow[4]={ 422,578,1062,3124};

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static int Decision(RXDTMF *v) {
    int tmp1,tmp2,cnt,hF,lF;
    int DecH=-1,DecL=-1;
    int DevFH,DevFL;
    int EnH,EnL;
	int lastDecission = v->DecCnt;
	v->DecCnt= -1;
    cnt = v->BlockCnt;

#ifdef SLOW
    /*------------------------------------------ Mittelwerte ------*/
    tmp1 = 16;
    hF = lF = 0;
    EnL=EnH=0;
    while(tmp1--) {
        EnL += v->EL[tmp1];
        EnH += v->EH[tmp1];
        hF += v->FH[tmp1];
        lF += v->FL[tmp1];
        }
    hF /= 16; lF /= 16;
    EnL /=16; EnH /= 16;
    /*------------------------------ Frequenzen StdDev --------------*/
    tmp1 = 16;
    DevFH = DevFL = 0;
    while(tmp1--) {
        tmp2 = v->FH[tmp1] - hF;
        DevFH += tmp2*tmp2;
        tmp2 = v->FL[tmp1] - lF;
        DevFL += tmp2*tmp2;
        }
#else
    /*------------------------------------------ Mittelwerte ------*/
    v->sumFL = v->sumFL + v->FL[cnt];
    v->sumFH = v->sumFH + v->FH[cnt];
    lF = v->sumFL;   hF = v->sumFH;
    v->sumEH = v->sumEH + v->EH[cnt];
    v->sumEL = v->sumEL + v->EL[cnt];
    EnL = v->sumEL; EnH = v->sumEH;

    /*------------------------------ Frequenzen StdDev --------------*/
    tmp1 = v->FL[cnt]*v->FL[cnt];
    tmp2 = v->FH[cnt]*v->FH[cnt];

    v->sumsqFL = v->sumsqFL - v->sqFL[cnt] + tmp1;
    v->sumsqFH = v->sumsqFH - v->sqFH[cnt] + tmp2;
    v->sqFL[cnt] = tmp1;
    v->sqFH[cnt] = tmp2;
    DevFL = v->sumsqFL - (v->sumFL*v->sumFL)/8;
    DevFH = v->sumsqFH - (v->sumFH*v->sumFH)/8;

#endif
//printf("E(%d) = %d %d tot %d\n",fpINcount,EnL , EnH,(v->SigAmpl>>4)*(v->SigAmpl>>4));

    /*------------------------------------------ jitter ?? ----------*/
    if(DevFL > THRES_FLOW || DevFH > THRES_FHIGH){
//        printf("Frequency Jitter\n");
        return 0;
    }
    //if(DevFH > THRES_FHIGH) return 0;
#if 0
    /*------------------------------------------ Energy ?? ----------*/
    if(EnL < THRES_ENERGY) return 0;
    if(EnH < THRES_ENERGY) return 0;

    /*-------------------------------------------- Twist ----
    -------*/
    if(EnL < (EnH/32)) return 0;
    if(EnH < (EnL/32)) return 0;
#endif

    /*-------------------------- Frequenzen Test Mittelwert + decod --*/
    if(hF > v->PhiDecHigh[4]) {
        if(hF > v->PhiDecHigh[6]) {
            if(hF < v->PhiDecHigh[7]) DecH = 1;
            }
        else if(hF < v->PhiDecHigh[5]) DecH = 0;
        }
    else {
        if(hF < v->PhiDecHigh[2]) {
            if(hF < v->PhiDecHigh[1]) {
                if(hF > v->PhiDecHigh[0]) DecH = 2;
                }
            }
        else if (hF < v->PhiDecHigh[3]) DecH = 3;
        }

    if(lF > v->PhiDecLow[4]) {
        if(lF > v->PhiDecLow[6]) {
            if(lF < v->PhiDecLow[7]) DecL = 1;
            }
        else if(lF < v->PhiDecLow[5]) DecL = 0;
        }
        else {
        if(lF < v->PhiDecLow[2]) {
            if(lF < v->PhiDecLow[1]) {
                if(lF > v->PhiDecLow[0]) DecL = 2;
                }
            }
        else if (lF < v->PhiDecLow[3]) DecL = 3;
        }
    if((DecL < 0) || (DecH < 0)) return 0;

    /*------------------------------ Frequenzen Test Spiegel highF --*/
#ifdef SLOW
    if(hF > 180) {
#else
    if(hF > (8*180)) {
#endif
        if((v->TestPhiHigh) < hF) return 0;
        }
    else  if((v->TestPhiHigh) > hF) return 0;


    /*-------------------------------------- normierung auf filterimpulsresponse ---*/
    EnL >>= 10; EnL *= EnKorrLow[DecL]; 
    EnH >>= 10; EnH *= EnKorrHigh[DecH]; 
    //printf("\nEnL(%d) = %d EnH(%d) = %d, Blocken %d totalratio %f\n",DecL,EnL>>15,DecH, EnH>>15,v->BlockSumSq,110.*(float)v->BlockSumSq     /(float)(EnL+EnH));


    // Bedingung : (110.*(float)total/(float)(EnL+EnH) > 1)
    /*------------------------------------- out of band energy ---*/
    if(7*v->BlockSumSq > ((EnL+EnH)>>3 )) {
        //printf("out of band energy\n");
        return 0;  // no overflow possible bei +-4095
    }
    /*------------------------------------------ Energy ?? ----------*/
    if((EnL < NEW_THRES_ENERGY) || (EnH < NEW_THRES_ENERGY)){ 
        //printf("Energy too low\n");
        return 0;
    }
    //if(EnH < THRES_ENERGY) return 0;          

    /*-------------------------------------------- Twist ----
    -------*/
    if((EnL < (EnH/TWIST_LOW)) || (EnH < (EnL/TWIST_HIGH))) {
        //printf("Twisttest failed\n");
        return 0;
    }

	/*statistics(DecH,hF);*/
	if( v->deleteSamples ) v->loeschen = 1;

	if(lastDecission == DecL + 4*DecH) {
		//int ratio,bands,total;

		//bands = (EnH + EnL);
		//total = (v->BlockSumSq); 
    
		//printf("En %d  %d ratio %d %d\n",bands , total,(EnL)/total,EnH/total);

		//printf("\nEnL(%d) = %d   EnH(%d) = %d\n",DecL,EnL,DecH, EnH);
		//printf("KofL[%d] = %d\nkofH(%d) = %d\n\n",DecL,0x7fffffff/(EnL>>6),DecH, 0x7fffffff/(EnH>>6));
		return DecVec[DecL + 4*DecH];
	}
	else v->DecCnt = DecL + 4*DecH;

	return 0;
}
/*=====================================================================*\
\*=====================================================================*/
void    DTMF_RxHandler ( unsigned int bKanal,
                          unsigned char *rxbuf,
                          unsigned int Count )
{
    int	HighI1,HighQ1,LowI1,LowQ1;
    int	HighI2,HighQ2,LowI2,LowQ2;
    int	HighI3,HighQ3;
    int	dat1,dat2,dat3,tmp1,tmp2;
    int	erg1,erg2, dat_index, geloescht = 0;
    RXDTMF	dt;
    static unsigned char conv[RD_MAX_FIFO_SIZE];
	unsigned char *orgBuf = rxbuf;
unsigned char *orgBuf1 = rxbuf;
short *sBuf = ( short * ) rxbuf;
unsigned int OrgCount = Count;

/*---------------------------------------------------------------------*/
#ifdef TIMING_DEBUG
tdiff = timer_now();
#endif
	if( Count & 0x1f )
	{
#ifdef FDEBUG
		CA_PRINTF( "DTMF_RXHANDLER mit %d Bytes ohohohohohohohohohohohohohohohohohohohohohohohoh\n", Count );
#endif
		return;
	}

    if( !rxDTMFs[ bKanal ].listen || FAXisHardWorking() ) return;

	dt = rxDTMFs[ bKanal ];

/*---------------------------------------------------------------------*/
/*---- yLaw nach aLaw Conversion !!! ----------------------------------*/
/*---------------------------------------------------------------------*/
    if( dt.Linear )
	{ Count >>= 1; /* Konvertierung in Anzahl Samples ! */
	}
	else if( !dt.aLaw )
    { for( tmp1 = 0; tmp1 < (int) Count; tmp1+=2 )
		conv[tmp1] = y2aPCMtab[ rxbuf[tmp1] ];
      rxbuf = conv;
    }
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
#ifndef RD_B1
	tmp1 = dt.Linear ?	IsCEDLinear(  sBuf, dt.CEDaux, Count ) :
						IsCED(		 rxbuf, dt.CEDaux, Count );
	if( tmp1 )
	{
		DTMF_Indication( bKanal, 'Y' );  debug_S( "DTMF Y\n" );
		rxDTMFs[ bKanal ] = dt;
		return;
	}
#endif
/* Abarbeitung in 32 byte bloecken */
	while(Count >= 32)
    {
/*----------------------------------------------------------------------------*/
    HighI1=HighQ1=LowI1=LowQ1=0;
    HighI2=HighQ2=LowI2=LowQ2=0;
    HighI3=HighQ3=0;
	dat_index = 16;
    dt.Carrier = 0;
    /*-------------------------------- Carrier detection 16 Daten -> Buffer -----*/
    dt.SigAmpl = 0;
dt.BlockSumSq =0;
    while(dat_index--) {
        tmp1 = dt.samps[dat_index] = dt.samps[dat_index + 16];
        dt.samps[dat_index + 16] = 
			dt.Linear ? ( sBuf[dat_index<<1] >> 3 ): (revPCMtab[ rxbuf[dat_index<<1] ]);
//        tmp2 = tmp1 - dt.LastRxData;
        if(tmp1 > 0) dt.SigAmpl += tmp1;
        else         dt.SigAmpl -= tmp1;
//        if(dt.SigAmpl > THRES_ON )  dt.Carrier = 1;

dt.BlockSumSq += (tmp1*tmp1)>>4;
//printf("samp%d %d\n",dat_index,dt.samps[dat_index]);        
        }
    if(dt.BlockSumSq > THRES_CARRIER_ON )  dt.Carrier = 1;

//printf("Such%d",dt.Suchen);
    /*--------------------------------------------------- FAXTONE ------------*/
    if(dt.Carrier ) {
        if(!dt.oldCarrier) {   /*-------  OFF -> ON transition ==> RESET -----*/
            if((dt.MsecFAX > 3000) && (dt.MsecFAX < 4000)) {
                if((dt.MsecCarr < 575) && (dt.MsecCarr > 425)) {
                    if(dt.Msec1100 > 420)  { debug_S( "DTMF X" ); DTMF_Indication( bKanal, 'X' ); }
                    }
                }
        	    dt.MsecFAX = 0; dt.MsecCarr = 0; dt.Msec1100 = 0;
            }
        if(SingleTone1100(dt.samps,dt.Filt1100) > dt.SigAmpl) dt.Msec1100 += 4;
        // xx mb testen!! if(SingleTone1100(dt.samps,dt.Filt1100) > dt.BlockSumSq) dt.Msec1100 += 4;
        dt.MsecCarr += 4;
        dt.oldCarrier = 1;
	}
    else {  /*-------------------------------- Entprellung FaxTone  ---------*/
        if((dt.MsecFAX > 750) || (dt.MsecFAX < 350)) dt.oldCarrier = 0;
	}
    dt.MsecFAX += 4;


    /*---------------------------- Suchen = 0 ::: Detect Carrier Off min 20 Millisec ---*/
    if(!dt.Suchen) {
        if((THRES_PAUSE*dt.BlockSumSq) < dt.DecisionSigAmpl) dt.NoCarrCnt++;
        else {
            if(dt.Carrier)       dt.NoCarrCnt = 0;
            else                 dt.NoCarrCnt++;
		}
        if(dt.NoCarrCnt > 7) {
            dt.DecisionSigAmpl = 0;
            dt.Suchen = 1;
            RESET_DTMF_DECODER()
		}
	}

    /*------------------------ DTMF : Suchen = 1 ::: Filtern, Auswertung -----*/
    if (dt.Suchen && dt.Carrier ) {
	    dat_index = 16;
        while(dat_index--) {
            dat1 = dt.samps[dat_index];
            dat2 = dt.samps[dat_index+8];
            dat3 = dt.samps[dat_index+4]; /*----- fuer spiegelfreqs im high band -----*/
            tmp1 = HilPairHigh[dat_index];
            tmp2 = HilPairLow[dat_index];
            HighI1 += dat1 * tmp1 ;
            LowI1  += dat1 * tmp2 ;
            HighI2 += dat2 * tmp1 ;
            LowI2  += dat2 * tmp2 ;
            HighI3 += dat3 * tmp1 ;     /*----- spiegelfreq -----*/
            tmp1 = HilPairHigh[dat_index+16];
            tmp2 = HilPairLow[dat_index+16];
            HighQ1 += dat1 * tmp1 ;
            LowQ1  += dat1 * tmp2 ;
            HighQ2 += dat2 * tmp1 ;
            LowQ2  += dat2 * tmp2 ;
            HighQ3 += dat3 * tmp1 ;     /*----- spiegelfreq -----*/
            }
        HighI1 >>= SKALE_I;
        HighI2 >>= SKALE_I;
        HighI3 >>= SKALE_I;
        HighQ1 >>= SKALE_I;
        HighQ2 >>= SKALE_I;
        HighQ3 >>= SKALE_I;
        LowI1 >>= SKALE_I;
        LowI2 >>= SKALE_I;
        LowQ1 >>= SKALE_I;
        LowQ2 >>= SKALE_I;
        /*---------------------------------- 1. test -----*/
        SAVE_SUMS()
        CALC_FREQHIGH(HighI1,HighQ1)
        CALC_FREQLOW (LowI1,LowQ1)
 //       dt.SaveEH=dt.EH[dt.BlockCnt];
 //       dt.SaveEL=dt.EL[dt.BlockCnt];
        dt.EH[dt.BlockCnt] = (HighI1*HighI1 + HighQ1*HighQ1);
        dt.EL[dt.BlockCnt] = ( LowI1*LowI1  +  LowQ1*LowQ1);
        erg1 = Decision(&dt);
        CALC_FREQSPIEGEL(HighI3,HighQ3)
        UPDATE_DEMOD();
        dt.BlockCnt++; dt.BlockCnt&=15;
        /*---------------------------------- 2. test -----*/
        SAVE_SUMS()
        CALC_FREQHIGH(HighI2,HighQ2)
        CALC_FREQLOW (LowI2,LowQ2)
 //       dt.SaveEH=dt.EH[dt.BlockCnt];
  //      dt.SaveEL=dt.EL[dt.BlockCnt];
        dt.EH[dt.BlockCnt] = (HighI2*HighI2 + HighQ2*HighQ2);
        dt.EL[dt.BlockCnt] = ( LowI2*LowI2  +  LowQ2*LowQ2);
        
        erg2 = Decision(&dt);
        UPDATE_DEMOD();
        dt.BlockCnt++; dt.BlockCnt&=7;

        /*---------------------------------- Ausgabe -----*/
        if(erg1) {
            DTMF_Indication( bKanal, erg1 ); debug_S( "DTMF erg1\n" );
            dt.DecisionSigAmpl = dt.BlockSumSq;
#if defined(  FDEBUG ) && !defined( RD_B1 )
{ char s[20]; sprintf(s,"DTMF: %c\n",erg1); debug_S(s); }
#endif
            dt.Suchen = 0; dt.BlockCnt = 0; 
			memset (dt.FH,0,sizeof(dt.FH)); memset (dt.FL,0,sizeof(dt.FL));
            memset (dt.EH,0,sizeof(dt.EH)); memset (dt.EL,0,sizeof(dt.EL));
            }
        else if(erg2) {
            DTMF_Indication( bKanal, erg2 );  debug_S( "DTMF erg2\n" );
            dt.DecisionSigAmpl = dt.BlockSumSq;
#if defined(  FDEBUG ) && !defined( RD_B1 )
{ char s[20]; sprintf(s,"DTMF: %c\n",erg2); debug_S(s); }
#endif

            dt.Suchen = 0; dt.BlockCnt = 0;
			memset (dt.FH,0,sizeof(dt.FH)); memset (dt.FL,0,sizeof(dt.FL));
            memset (dt.EH,0,sizeof(dt.EH)); memset (dt.EL,0,sizeof(dt.EL));
            }
        }

    else {                      /*--------------- Nur Update demodulationsphase, summen = 0 ----*/
        UPDATE_DEMOD()
        UPDATE_DEMOD()
        RESET_DTMF_DECODER()
        }
    
	Count -= 32;
    rxbuf += 32;
	sBuf  += 32;

	if( dt.loeschen )
	{   geloescht = 1;
//		memset( orgBuf, 0xaa, 32 );
		if( !dt.Carrier )  dt.loeschen = 0;
	}
	orgBuf += 32;
}
	
	if( geloescht )  memset( orgBuf1, dt.Linear? 0x00 : 0xaa, OrgCount );
	rxDTMFs[ bKanal ] = dt;
#ifdef TIMING_DEBUG
tdiff = timer_now() - tdiff;
if(tdiff > maxt) maxt = tdiff;
if(tcount++ > 750) {
    tcount = 0;
debug_S("maxt = ");
debug_I(maxt,10);
maxt = 0;
    }
#endif
}
/*=====================================================================*\
\*=====================================================================*/
void	rxDTMFinit	( int bKanal, int aLaw, int deleteSamples )
{
RXDTMF *v;
int i;
	v = &rxDTMFs[ bKanal ];
	if( v->listen )
	{ v->listen = 0;
#ifdef RD_B1xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
   	timer_delay( 1000 );
#endif
	}
	memset( &rxDTMFs[ bKanal ], 0, sizeof( RXDTMF ));
debug_S("rxDTMFinit\n");

if( aLaw == 2 ) v->Linear = 1;
else		    v->aLaw	  = aLaw;
v->Suchen  = 1;
v->Carrier = 1;
v->DecCnt  = -1;
v->deleteSamples = deleteSamples;

/*-------------------------------------------- schaerfste einstellung -----*/
v->PhiDecHigh[0] = 19;
v->PhiDecHigh[1] = 62;
v->PhiDecHigh[2] = 129;
v->PhiDecHigh[3] = 176;
v->PhiDecHigh[4] = 189;
v->PhiDecHigh[5] = 225;
v->PhiDecHigh[6] = 279;
v->PhiDecHigh[7] = 318;

v->PhiDecLow[0] = 10;
v->PhiDecLow[1] = 36;
v->PhiDecLow[2] = 72;
v->PhiDecLow[3] = 102;
v->PhiDecLow[4] = 260;
v->PhiDecLow[5] = 283;
v->PhiDecLow[6] = 312;
v->PhiDecLow[7] = 336;

#ifndef SLOW
for(i=0;i<8;i++) v->PhiDecLow[i] *= 8;
for(i=0;i<8;i++) v->PhiDecHigh[i] *= 8;
#endif
}
/*=====================================================================*\
\*=====================================================================*/
void	rxDTMFinitALL	()
{
	memset( rxDTMFs, 0, sizeof( RXDTMF ) * MAX_CHANNELS );
	debug_S("rxDTMFinitALL\n");
}
/*=====================================================================*\
\*=====================================================================*/
void	DTMF_Listen	( unsigned int bKanal, unsigned int listen )
{
	rxDTMFs[ bKanal ].listen = listen;
}
/*=====================================================================*\
\*=====================================================================*/
void	DTMF_InbandDTMFbehandlung	( unsigned int bKanal, unsigned int loeschen )
{
	rxDTMFs[ bKanal ].deleteSamples = loeschen;
}


