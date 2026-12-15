/*=====================================================================*\
	Sender Strukturen
\*=====================================================================*/
#ifndef TRANSMIT_H
#define TRANSMIT_H

typedef struct RXV34CTR {
int bKanal;
int lastcmd;
int len;
int phase;
int COUNT1;
int sendbuf;
int cmdbuf[3];
unsigned int iCRC;
int MinFlags;
unsigned int LastBits;
unsigned int nBits;
int  finishDCN;
} RXV34CTR ;

struct t30params;

/*---------------------------------------------------------------------*/
#if !defined( RD_B1 ) && !defined( FAXGSM )
#define LINEBUFSIZE 23600
#else
#define LINEBUFSIZE 16000
#endif
typedef struct csff
{

/*- ENQcode -----------------------------------------------------------*/
	int HUFBitPos, LineBits;
	int HUFactByte;

/*- mmh ---------------------------------------------------------------*/
	int	kMax2D;
	int	count2D;
	int *pStartRL, *pStartNRL, *pRL, *pNRL;
	int	RefColor, NextRefColor;
	int	a0, a1, b1, b2;
	unsigned wait;
	unsigned blackZero;
	unsigned whiteRunLen;
	unsigned firstRun;
 	int	white2D, curInd2D, runs2D;
	int	DecodeMode;

/*---------------------------------------------------------------------*/
	int	 white;
	int	 actCum;
	int	 numBytes;
	int	 EmptyLine;
	int	 EOLfound, EOLcount0, numEOL;
	int	 curInd;
	int	 run0, run1;
	int	 mask;
	int	 EOLstate;
	int  Comp2D;
	int  ECMrun1, ECMnumBits, ECMflag, ECMbyte, ECMsync, ECMnBytes, ECMnumFlags;
	unsigned int  ECMcrc;
	unsigned char ECMauxBuff[ 264 ];
	struct	 inode	*curNode;
	void	(* decoder )( struct t30params *x, struct csff *pr, int );
	struct inode *curHUFS;

} CSFF;

/*----- RxTonal ------------------------------------------------------*/
typedef struct rxtonal
{
    long Rx2100buf[6];
    long Rx1100buf[6];
    int  Count1100;
    int  Count2100;
    int  Carrier1100;
    int  Carrier2100;
} RXTONAL;

/*----- 300 Baud ------------------------------------------------------*/
typedef struct tx300
{	int  lastBit;
	int  nBits;
	int  SININD;
	int  outByte3;
	int  outMask3;
	int  COUNT1;
	int  lastcmd;
	int  phase;
	int  times;
	int  init;
	int  len;
	int  outBYTE, outMask;
	unsigned int iCRC;
} TX300;

#define HDLC_BUFFSIZE  100

#ifdef FAXGSM
typedef struct GSMrx300
{
	int	BYTESYNC;
	int	INBYTE;
	int	CMDLENGTH;
	int	ANZBITS;
	int	NUMFLAGS;
	int	BITSTUFF;
	int	COUNT0, COUNT1;
	int	CARRIERWAIT;
	unsigned int	iCRC;
	unsigned char	buff[ HDLC_BUFFSIZE ];
	int	carrier;
	unsigned long	 OutByte;
	int	numBytes;
} GSMRX300;

/*---------------------------------------------------------------------*/
typedef struct mdHSPEED
{	int		DataLen;
	int		numZeroes;
	int		rxState;
	CSFF	sff;
}	MDHSPEED;
#else
typedef struct rx300
{
	long	BPx0,BPx1,BPx2,BPy1,BPy2;
	long	TPx0,TPx1,TPx2,TPy1,TPy2;
	long	carrflt;
	long	SYNCBIT, carrier;
	long	AGCCNT, COUNTER, MODS, AGCCUM;
	long	SIGMAX, ACTAGC, AGCNEU;
	int		carriercount;

	int		BYTESYNC;
	int		INBYTE;
	int		CMDLENGTH;
	int		ANZBITS;
	int		NUMFLAGS;
	int		TSTflag;
	int		COUNT1;
	int		CARRIERWAIT;
	int		FCSerrorOccured;
	int		finished;
	unsigned int iCRC;
	unsigned char buff[ HDLC_BUFFSIZE ];
} RX300;

typedef struct testrx300
{
	long	 BPx0,BPx1,BPx2,BPy1,BPy2;
	long	 TPx0,TPx1,TPx2,TPy1,TPy2;
	long	 carrflt;
	long	 carriercount;
	long	 SYNCBIT;
	int		COUNTER;
	int		anz;
} TESTRX300;

/*----- 2400 und 4800 Baud --------------------------------------------*/
typedef struct txbase
{	int	TXOLDPH;
	int	INDEX;
	int	I1, Q1;
	int	SINP, COSP;
	int	txScramCnt;
	int	txDeltaCnt;
	long	ScramBuf;
	int	outByte;
	int	outBits;
	int	DataLen;
	int	MODS;
	void  ( *getB ) ( int bKanal, struct txbase *x );
}	TXBASE;

typedef struct	rxbase
{	long	SIGMAX;
	long	AGCVAL;
	int	AGCCNT;
	long	AGCNEU;
	int	NEWAGC;
	int	SINDEX, CINDEX;
	int	OLDPHAS;
	int	rxScramCnt, rxDeltaCnt;
	long	rxScramBuf;
	int	SNCWERT;
	int	STATE;
	long	ERG1;
	long	IQ[14];
	int	delay;
	long	PHI_ERR_SIG, B_ERR_SIG;
	int	BPLL2, BPLL1, PLL2, PLL1;
	int	carrier;
	int	numErrs;
	int	Zaehler;
	int	MODULATIONEN;
	int	restSamples;
	int	LRECI, LRECQ;
	long	sumI, sumQ, nSum;
	long	BTRESH;
	long	EDF,  EQU[13];
	long	Wi0, Wi1, Wi2, Wi3, Wi4;
	long	Wq0, Wq1, Wq2, Wq3, Wq4;
	int	EQZ_STAT;
	int	*nextIND;
	int	*pIND;
	int	*mIND;


int carriercount; /*----- zum Abschalten in der Datenphase -----*/
int RX_SignalDetect;
TESTRX300  baud300; /*----- fÅr 300 baud flag Erkenner -----*/

	struct	csff sff;
}	RXBASE;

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
	int	*nInd;
}	TXHSPEED;

/*----- V110 ----------------------------------------------------------*/
typedef struct v110
{
	int	called;
	int	ncci;
	int	async;
	int	dataB;
	int	stopB;
	int	parity;
	int	baud;
	int	callTerm;
	void	( *SetModem ) ( int bKanal, int called );
	int	( *Sync     ) ( int bKanal );
	int	 vINFO;
} V110;

/*---------------------------------------------------------------------------*\
	      Header File V29	 Variablendefinitionen
  Einstellungen:  _TRANS_T450 = 1    T450 vorhanden
		  _EQZxx  bei B1 auf EQZ09
\*---------------------------------------------------------------------------*/

			     /*----- Einstellung fÅr T400 -----*/
#ifndef _EQZLEN
#define _EQZLEN 10
#endif

#ifndef  EQZ_DELAY
#define  EQZ_DELAY 4
#endif

/*---------------------------------------------------------------------------*\
beste Einstellungen:			    DELAY   LEN
		      B1(alt)		      3      9
		      B1V3( 1 B-kanal )       6     15
		      B1V3(2 B-KanÑle )      10     25
\*---------------------------------------------------------------------------*/

/*----------------------------------------------------------------------------*/
typedef struct rxV29 {
	long  DATA;
	long  DiffData;
	long  RX_PNR;				 /*----- Status Training -----*/
	long  SIG_AMPL; 	      /*----- Signalamplitude fÅr AGC () -----*/
	long  AGC_VAL;			  /*----- AGC VerstÑrkungsfaktor -----*/
	long  CARRIERFLAG;
	long  carrier_count;	    /*----- fÅr schnellen Carrier-Detect -----*/
	long  bkanal;
	long  IQArray[26];	       /*----- ersetzt ICHANNEL QCHANNEL -----*/
	long  SinIndex, CosIndex;     /*----- Laufindex fÅr Sinustabelle -----*/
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
	long  Phase;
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

	int    *nextIND;
	struct csff sff;
	int RX_SignalDetect;
	int countxxx;
	TESTRX300 baud300;
} RXV29;

/*---------------------------------------------------------------------------*\
			 V.17 variablen
\*---------------------------------------------------------------------------*/
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#include "modutil.h"
typedef struct rxv17 {
    BAUD2400 b2400;	 /*----- Baudclock etc -----*/
    int   IQArray[34];
    int  Sindex,DeltaModPhase;
    int   RecI,RecQ;
    int   Yi,Yq;
    int  UUiq[ 50 ],Wi[25],Wq[25];

    int     bKanal;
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

    int RX_SignalDetect;
    TESTRX300 baud300;
    _TRELLIS TrellisVar;
    struct csff sff;
   } RXV17;

#endif	/* not GSM */

#endif
