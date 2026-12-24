/*---------------------------------------------------------------------------*\
	      Header File V29	 Variablendefinitionen
  Einstellungen:  _TRANS_T450 = 1    T450 vorhanden
		  _EQZxx  bei B1 auf EQZ09
\*---------------------------------------------------------------------------*/

#ifndef _EQZLEN
#define _EQZLEN 9
#endif

#ifndef  EQZ_DELAY
#define  EQZ_DELAY 3
#endif
/*---------------------------------------------------------------------------*\
beste Einstellungen:			    DELAY   LEN
		      B1(alt)		      3      9
		      B1V3( 1 B-kanal )       6     15
		      B1V3(2 B-KanÑle )      10     25
\*---------------------------------------------------------------------------*/

/*----------------------------------------------------------------------------*/
typedef struct RXV29 {
	long  DATA;
	long  RX_PNR;				 /*----- Status Training -----*/
	long  SIG_AMPL; 	      /*----- Signalamplitude fÅr AGC () -----*/
	long  AGC_VAL;			  /*----- AGC VerstÑrkungsfaktor -----*/
	long  CARRIERFLAG;
	long  carrier_count;	    /*----- fÅr schnellen Carrier-Detect -----*/
	long  bkanal;
	long  IQArray[34];	       /*----- ersetzt ICHANNEL QCHANNEL -----*/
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

	int    T450flag;
#ifdef TRANS_B1
	struct csff sff;
#else
	long	outByte;
	long	numQuads;
#endif

} RXV29;
