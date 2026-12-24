/*---------------------------------------------------------------------------*\
 *                                                                           *
 *    Modul:	 modutil.h                                                   *
 *                                                                           *
 *    Created    :  12.05.99  by -mb-                                        *
 *    last Change:                                                           *
 *                                                                           *
\*---------------------------------------------------------------------------*/
#ifndef MODUTIL_H
#define MODUTIL_H
/*---------- #include "basetype.h" ----------*/

#define FAX_BAUD_MAX	0
#define FAX_BAUD_2400	1
#define FAX_BAUD_4800	2
#define FAX_BAUD_7200	3
#define FAX_BAUD_9600	4
#define FAX_BAUD_12000	5
#define FAX_BAUD_14400	6

/*---------------------------------------------------------------------*/
#define _BAUD_T14400  6
#define _BAUD_T12000  7
#define _BAUD_T9600   8
#define _BAUD_T7200   9


#define _TrellisTMAX 20
/*----- #define _FastTrellis 1 -----*/

/*---------------------------------------------------------------------------*\
			 Datenstrukturen
\*---------------------------------------------------------------------------*/
typedef struct baud2400 {
    int  BCLK[6],Bclk_I,Bclk_Q;
    int  Bclk_I_19,Bclk_Q_19;
    int  DiffAbtast;
    int  tAbtast;
    int  AGC_Val;
    int  SigAmpl;
    int   Bclk_count;
    int   Bclk_countIndex;
    int   locked;
}   BAUD2400;

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
typedef struct _TRELLIS {
    long   di[8], METRIC[8];	       /*----- Abstaende + acc Abstaende -----*/
    long   RXI, RXQ;				  /*----- Receiver input -----*/
    int    PSTATE[8], lastpath; 	  /*------ prev. State von State i ---*/
    int    sy[8],SYMBOL[8];		/*------ ML-Symbol fÅr State i -------*/
    int    act_path;
    int    MLSTATE;
    int    PrevStateTabelle[(_TrellisTMAX * 8)];
    int    SeptbitTabelle[(_TrellisTMAX * 8)];
    int    MaxXY;		   /*----- Zeilenanzahl des Entscheiders -----*/
    int    *Code2Sig; /*----- Adresse der Signaltabelle des Entscheiders -----*/
#ifdef _FastTrellis
    int    *DistCase;
    int    *NeighbourTab;
#endif

    int     DY1,DY2;	/*-----  -----*/
    int     DY1p,DY2p;
    int     Q1,Q2;
} _TRELLIS;

/*---------------------------------------------------------------------------*\
			   Tabellen
\*---------------------------------------------------------------------------*/
//extern const short   int_sine[1024];
extern const int     SinTab80[80];
extern const int     CosTab80[80];

/*---------------------------------------------------------------------------*\
		  Prototypen	  modutil.c
\*---------------------------------------------------------------------------*/
extern void PhiMult	      (int *Yi,int *Yq,int phi);
extern long XYtoPHI	      (long x, long y);
extern void RxFilter2400     (int *RECI,int *RECQ,int Intdt,int *IQArr) ;
extern void Equalizer25      (int *Yi,int *Yq,int *Wi,int *Wq, int *UUiq);
extern void Change_EquKoef25 (int DevI, int DevQ, int Damping, int *Wi,int *Wq, int *UUiq);

/*---------------------------------------------------------------------------*\
		  Prototypen	  Trellis.c
\*---------------------------------------------------------------------------*/
void  TrellisInit	    (_TRELLIS *T, int zeilenanz , int *Code2Sig);
int   TrellisGetSymbol	    (_TRELLIS *T);
void  TrellisAccuDist	    (_TRELLIS *T);

void  TrellisCompareDistQuer ( long RXI,long RXQ,int DecX, int DecY,
				int Codenummer,   _TRELLIS *T);
void  TrellisCompareDist_4x4 ( long RXI,long RXQ,int DecX, int DecY,
				int Codenummer,   _TRELLIS *T);
void  TrellisCompareDist_8x8 ( long RXI,long RXQ,int DecX, int DecY,
			       int Codenummer,	 _TRELLIS *T);
int   TrellisUpdateReg	     ( _TRELLIS *T, int SEXTB);

/*---------------------------------------------------------------------------*\
		  Prototypen	  Baudclk.c
\*---------------------------------------------------------------------------*/
int	     BaudFilter2400	(BAUD2400 *Var, int I,int Q );
void	 BaudClock2400	(BAUD2400 *Var, int x);

/*---------------------------------------------------------------------------*\
	       Tabellen fÅrs trellis !!!!!
\*---------------------------------------------------------------------------*/
extern int const  V17Signr14400[144];
extern int const  V17Signr12000[64];
extern int const  V17Signr9600[36];
extern int const  V17Signr7200[16];
#endif
