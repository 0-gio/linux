#ifndef V32BIS_H
#define V32BIS_H
/*---------------------------------------------------------------------------*\
			     Sendevariablen V32bis (+V17?)
\*---------------------------------------------------------------------------*/
typedef struct txfilter {
    int TabIndex;
    int Remain;
    int  I_1,I_2,Q_1,Q_2;
    int  Sindex,Cindex;

    unsigned int ScramBuf;
    int     DIP;

    unsigned short     RateR;	   /*----- V32 special -----*/
    unsigned short     RateE;	   /*----- V32 special -----*/

    int     TxPNR;
    int     TxDataLen;
    int     Count;

    int DY1, DY2;
    int r1,r2,r3;

    int BaudRate;
    int outbyte,numbits; /*-----  -----*/
    } TXFILTER;

/*---------------------------------------------------------------------------*\
		      Empf„ngervariablen V32bis
\*---------------------------------------------------------------------------*/
typedef struct rxv32 {

    int FilterArr1800[11];
    int FilterArr2100[11];
    int FilterArr2250[11];
    int FilterArr3000[11];
    int count2250;
    int count2100;
    int count3000;
    BAUD2400 b2400;

    int DecPhi;
    int drehindex;
    int PhaseErrorOld;
    int  IQArray[34];
    int Sindex,DeltaModPhase;

    int RecI,RecQ;
    int  DecX,DecY;
    int LastRecI,LastRecQ;
    int Yi,Yq;

    int SignalQual;	 /*----- relatives Maá !!! (Abstand zum n„chsten Entscheidungswert) -----*/

    int UUiq[50],Wi[25],Wq[25];

    int BaudRate;
    int RX_PNR;
int CountACCA;
int CountAAACC;
int BadSignalCount;

int count;
int fifocount;

    int   EQZLflag,eqz_flag;

    int Signr;
    int LastSignr;

    int   PhaseFlag,PSLFLAG;
    int   DecI,DecQ;

    unsigned long ScramBuf;

    int Codenummer;

    unsigned short BitBuffer;
    int DIP;

    unsigned short RateSig;
    unsigned short RateE;
    void  ( * HighSpeed )  ( void *ax, struct rxv32 *r );
    _TRELLIS TrellisVar;
} RXV32;

/*---------------------------------------------------------------------------*\
			   V32bis Variablen
\*---------------------------------------------------------------------------*/
typedef struct v32 {
    TXFILTER tx2400;
    RXV32    rV32;
    unsigned short RateR1;
    unsigned short RateR2;
    unsigned short RateR3;
    unsigned short RateR4;
    unsigned short RateR5;
    unsigned short RateRmax;
    } V32;



/*-------------------------------------------------- Prototypen --------------*/
/* int    TxIQ_2400(MODEMS *ax,TXFILTER *t,int I,int Q); */
void   V32InitTrellisDecoder( RXV32 *r );
int    V32TrellisDecoder( RXV32 *RxV );

#endif
