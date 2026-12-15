/*=====================================================================*\
	Sender Strukturen
\*=====================================================================*/
#ifndef TRANSMIT_H
#define TRANSMIT_H

#include "modutil.h"

/*----------------------------------------------------------------------------*/
#ifndef _EQZLEN
#define _EQZLEN 10
#endif

#ifndef  EQZ_DELAY
#define  EQZ_DELAY 4
#endif

//T3x;

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

typedef struct rxV29
{
	long  DATA;
	long  DiffData;
	long  RX_PNR;				 /*----- Status Training -----*/
	long  SIG_AMPL; 	      /*----- Signalamplitude fÅr AGC () -----*/
	long  AGC_VAL;			  /*----- AGC VerstÑrkungsfaktor -----*/
	long  CARRIERFLAG;
	long  carrier_count;	    /*----- fÅr schnellen Carrier-Detect -----*/
	long  IQArray[26];	       /*----- ersetzt ICHANNEL QCHANNEL -----*/
	int	  SinIndex, CosIndex;     /*----- Laufindex fÅr Sinustabelle -----*/
	long  RECI;		  /*----- Ausgangsvariablen FIR Tiefpass -----*/
	long  RECQ;
	long  DECI;			     /*----- Entscheidungsvektor -----*/
	long  DECQ;

	long  PHSE_ERR_OLD;
	long  SIGNR;
	long  drehindex;	       /*----- drehindex Phasensync in ¯ -----*/
	long  PSLFLAG;			     /*----- 1: PhasSync locked  -----*/

	long  Yi;				/*----- Equalizer Output -----*/
	long  Yq;
	long  UUiq[2*_EQZLEN];			      /*----- ersetzt Ui und Uq -----*/
	long  Wi[_EQZLEN];	     /*----- Equalizer Koeffizienten   -----*/
	long  Wq[_EQZLEN];
	long  EQZLFLAG; 		   /*----- 1: Equalizer learning -----*/
	long  eqz_flag; 			/*----- 1: Equalizerflag -----*/
	long  count;  /*---- mehrfach genutzter ZÑhler fÅr trn2 bis trn6 -----*/

	long  BSVAL,Ticks48k;		      /*----- Baudclockvariablen -----*/
	long  SmplTicks;
	long  _AnzTicks,AnzTicks;
	int	  Phase;
	long  BCLK[6];		   /*----- Filterarray ersetzt ZI und ZQ -----*/
	long  Bclk_I, Bclk_Q;
	long  Bclk_count;
	long  Bclk_Status;
	long  OPT_PHAS;
	long  SigQual;
	long  OLDPHAS;
	unsigned long  ScramBuf;
	long	baudflag;
	long	Phi;
	int RX_SignalDetect;
	int countxxx;
//	struct csff sff;
} RXV29;

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
typedef struct rxv17
{
	BAUD2400 b2400;	 /*----- Baudclock etc -----*/
	int   IQArray[34];
	int  Sindex,DeltaModPhase;
	int   RecI,RecQ;
	int   Yi,Yq;
	int  UUiq[ 50 ],Wi[25],Wq[25];

	int     RX_PNR;
	int     BaudRateVorwahl;
	int     BaudRate;

	int   LastRxData,DiffData;
	int   SigAmpl;
	int    carrier_count;
	int     CARRIERFLAG;

	int     count;
	int     LastAB;
	int     Signr;

	int     DecI,DecQ;
	int     DecX,DecY;
	int     Codenummer;
	int    DecPhi;
	int    drehindex;
	int    drehindex2;
	int    PhaseErrorOld;

	int     EQZLflag,eqz_flag;
	int     PhaseFlag,PSLFLAG;
	int		SFFmask;

	unsigned long ScramBuf;
	unsigned long OldScramBuf;

	int    testbyte;
	int    testbyte1;

	int RX_SignalDetect;
	_TRELLIS TrellisVar;
//	struct csff sff;
} RXV17;

typedef struct	rxv27
{	int	SIGMAX;
	int	AGCVAL;
	int	AGCCNT;
	int	AGCNEU;
	int	NEWAGC;
	int	SINDEX, CINDEX; //
	int	rxScramCnt, rxDeltaCnt;
	int	rxScramBuf;
	int	SNCWERT;
	int	STATE;          //
	int	ERG1;
	int	IQ[12];
	int	delay;
	int	PHI_ERR_SIG, B_ERR_SIG;
	int	BPLL2, BPLL1, PLL2, PLL1;
	int	carrier;
	int	numErrs;
	int	Zaehler;
	int	restSamples;
	int	sumI, sumQ, nSum;
	int	BTRESH;
	int	EDF,  EQU[13];
	int	Wi0, Wi1, Wi2, Wi3, Wi4;
	int	Wq0, Wq1, Wq2, Wq3, Wq4;
	int	EQZ_STAT;
    int carriercount; /*----- zum Abschalten in der Datenphase -----*/
    int RX_SignalDetect;
	int RX_PNR;
}	RXV27;

/*----- 7200, 9600 uns 14400 Baud -------------------------------------*/
typedef struct txHSPEED
{	int	TXOLDPH;
	int	DataLen;
	int	SINP;
	int	COSP;
	int	LI1, LQ1;
	int	LI2, LQ2;
	int	outByte;
	int	outBits;
	int	REMAIN;
	unsigned long ScramBuf;
	int	r1, r2, r3;	/* Convolutional Encoder Bits */
	int	DY1, DY2;	/* Convolutional Encoder Bits */
    unsigned char txScramCnt;
    unsigned char txDeltaCnt;
}	TXHSPEED;

#define RRCF_LEN 50     // len of squared raised cosinus filter
#define RRCF_LEN_NZ_V17 5   // number of nonzero multiplications v.17
#define RRCF_LEN_NZ_V27 10  // number of nonzero multiplications v.27
 
/*----- struct f¸r QAM V.17 V.27-------------------------------------*/
struct T3x_;
typedef struct txiq
{	
    short decimator;    // decimation /3
    short phi;          // phase for sin and cos
    unsigned short ov_cnt;       // pointer to first value in filter array
    short t_cnt;        // pointer to new bit value in filter ring buffer
    int	TxReTDL[RRCF_LEN_NZ_V27];
	int	TxImTDL[RRCF_LEN_NZ_V27];
    int len_ones;                                       // bit len for different data rates
    int (*scramble) (TXHSPEED *ax, int bits);           // scramble dependent of data rate
    int (*diff_dec) (TXHSPEED *ax, int bits, int *TX0); // diff dec for different data rates
    void (*tx_data) (struct T3x_ *tp);                   // v.17 encoder for data bits after training
    const signed char *SigTab;                                 // signal table in dependence of rate 
    unsigned char acPhase;
}   TXIQ;

#endif
