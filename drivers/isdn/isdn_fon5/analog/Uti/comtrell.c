/*---------------------------------------------------------------------------*\
*									      *
*   MODUL	Trel_v17.c	 Trellis-Decoder  fÅr FAX RX-14400	      *
*									      *
*   Created	:   16.12.93	by  -rd-				      *
*   Last Change :   15.05.96	by  -rd-    TP fÅr Metrik (a)		      *
*									      *
*  -------------------------------------------------------------------------- *
*									      *
*  0: System initialisieren						      *
*  1: 8-StatePoints suchen						      *
*  2: aktuelle AbstÑnde berechnen					      *
*  3: akkumulierte AbstÑnde berechnen					      *
*  4: Symbol-Tabelle mit 8 Zeigern und Werten fÅllen			      *
*  5: Symbol-Tabelle nach Start-State durchforsten			      *
*  6: Septbit dieses Zustandes ausgeben 				      *
*									      *
\*---------------------------------------------------------------------------*/
/*--- #include <stdlib.h> ---*/
#if defined(__linux__)
#include <linux/string.h>
#else
#include <string.h>
#endif

#include "modutil.h"
#include "fdebug.h"

/*---------------------------------------------------------------------------*\
			       Defines
\*---------------------------------------------------------------------------*/
#define _Threshold     200000000
#define _T_SkaleIQ	      1024
#define _T_SkaleShiftIQ 	10

#if 1
#define _ABSTAND(x) { tmp2 = (long)((long)tmpI<<_T_SkaleShiftIQ) - RXI; \
		      if(tmp2 < 0) tmp2 = -tmp2; \
		      (x) =  (long)((long)tmpQ<<_T_SkaleShiftIQ) - RXQ; \
		      if((x) < 0) (x) = tmp2 - (x); \
		      else    (x) += tmp2; }
#else
#define _ABSTAND(x) { tmp2 = _T_SkaleIQ * (long)tmpI - RXI;  \
		      if(tmp2 < 0) tmp2 = -tmp2;	   \
		      (x) = _T_SkaleIQ * (long)tmpQ - RXQ;   \
		      if((x) < 0) (x) = tmp2 - (x);	   \
		      else    (x) += tmp2; }
#endif
#ifdef _FastTrellis
extern int xSigTab14400[128][3];
/*---------------------------------------------------------------------------*\
			    Neighbour Tabelle
	Zeile: Nachbarn zur Signalnummer
rechts oben / links oben / links unten / rechts unten / rechts / oben / links / unten + ausserer 4
\*---------------------------------------------------------------------------*/
static int V17neigh[64]=  { 1, 5, 7, 3, 6, 4, 2, 0,
			    2, 4, 0, 6, 5, 3, 7, 1,
			    7, 3, 1, 5, 4, 6, 0, 2,
			    6, 0, 4, 2, 7, 1, 5, 3,
			    3, 7, 5, 1, 2, 0, 6, 4,
			    4, 2, 6, 0, 1, 7, 3, 5,
			    5, 1, 3, 7, 0, 2, 4, 6,
			    0, 6, 2, 4, 3, 5, 1, 7 };

static int DistCase144[144] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
				0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
				0, 0, 0, 1, 1, 1, 1, 1, 1, 0, 0, 0,
				0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0,
				0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0,
				0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0,
				0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0,
				0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0,
				0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0,
				0, 0, 0, 1, 1, 1, 1, 1, 1, 0, 0, 0,
				0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
				0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

/*---------------------------------------------------------------------------*\
				 testregion
\*---------------------------------------------------------------------------*/
void TrellisCompareDist(long RXI,long RXQ,int DecX, int DecY,int Codenummer,_TRELLIS *T) {

    int j,i;
    long tmp,tmp2;
    int tmpI,tmpQ;
    int Signr;
    long DeltaX,DeltaY;
    int *neighbor;
    Signr = T->Code2Sig[Codenummer];
    /*-------------------------------------------------------------------------*/
    /*---------------------- schnelle Version (innerer Bereich) ---------------*/
    /*-------------------------------------------------------------------------*/
    if(T->DistCase[Codenummer]==1)
	{
	neighbor = (T->NeighbourTab+(Signr&7)*8);	 /*-- Signalnummern der Nachbarn --*/
	DeltaX = RXI - xSigTab14400[Signr][0]*_T_SkaleIQ;
	DeltaY = RXQ - xSigTab14400[Signr][1]*_T_SkaleIQ ;

/*----- Sig = Signr &7; -----*/

	T->di[neighbor[0]] = 2*_T_SkaleIQ - DeltaX - DeltaY;	 /*----- naechste -----*/
	T->sy[neighbor[0]] = T->Code2Sig[Codenummer+12];
	T->di[neighbor[1]] = 2*_T_SkaleIQ + DeltaX - DeltaY;
	T->sy[neighbor[1]] = T->Code2Sig[Codenummer+1];
	T->di[neighbor[2]] = 2*_T_SkaleIQ + DeltaX + DeltaY;
	T->sy[neighbor[2]] = T->Code2Sig[Codenummer-12];
	T->di[neighbor[3]] = 2*_T_SkaleIQ - DeltaX + DeltaY;
	T->sy[neighbor[3]] = T->Code2Sig[Codenummer-1];

	T->di[neighbor[7]] = labs(DeltaX) + labs(DeltaY);	  /*----- punkt -----*/
	T->sy[neighbor[7]] = T->Code2Sig[Codenummer];

	/*----- 2 er -----*/

	if(DeltaX > 0) {
	    T->sy[neighbor[4]] = T->Code2Sig[Codenummer+11];
	    if(DeltaY > 0) T->di[neighbor[4]] = 2*_T_SkaleIQ - DeltaX + DeltaY;
	    else	   T->di[neighbor[4]] = 2*_T_SkaleIQ - DeltaX - DeltaY;
	    T->sy[neighbor[4]] = T->Code2Sig[Codenummer+11];
	    }
	else  {
	    if(DeltaY > 0) T->di[neighbor[4]] = 2*_T_SkaleIQ + DeltaX + DeltaY;
	    else	   T->di[neighbor[4]] = 2*_T_SkaleIQ + DeltaX - DeltaY;
	    T->sy[neighbor[4]] = T->Code2Sig[Codenummer-11];
	    }

	if(DeltaY > 0)	{
	    T->sy[neighbor[5]] = T->Code2Sig[Codenummer+13];
	    if(DeltaX>0) T->di[neighbor[5]] = 2*_T_SkaleIQ + DeltaX - DeltaY;
	    else	 T->di[neighbor[5]] = 2*_T_SkaleIQ - DeltaX - DeltaY;
	    }
	else {
	    T->sy[neighbor[5]] = T->Code2Sig[Codenummer-13];
	    if(DeltaX>0) T->di[neighbor[5]] = 2*_T_SkaleIQ + DeltaX + DeltaY;
	    else	 T->di[neighbor[5]] = 2*_T_SkaleIQ - DeltaX + DeltaY;
	    }

	/*--- 4 er ---*/
	if(DeltaX>0) {
	    if(DeltaY>0)  {
		T->sy[neighbor[6]] = T->Code2Sig[Codenummer+24];
		T->di[neighbor[6]] = 4*_T_SkaleIQ - DeltaX - DeltaY;
		}
	    else {
		T->sy[neighbor[6]] = T->Code2Sig[Codenummer-2];
		T->di[neighbor[6]] = 4*_T_SkaleIQ - DeltaX + DeltaY;
		}
	    }
	else {
	    if(DeltaY>0) {
		T->sy[neighbor[6]] = T->Code2Sig[Codenummer+2];
		T->di[neighbor[6]] = 4*_T_SkaleIQ + DeltaX - DeltaY;
		}
	    else {
		T->sy[neighbor[6]] = T->Code2Sig[Codenummer-24];
		T->di[neighbor[6]] = 4*_T_SkaleIQ + DeltaX + DeltaY;
		}
	    }
	}
    /*-------------------------------------------------------------------------*/
    /*------------------------- langsam mit 25 punkten -----------------------*/
    /*-------------------------------------------------------------------------*/
    else
	{

	T->di[0] = T->di[1] = T->di[2] = T->di[3] = 999999999l;
	T->di[4] = T->di[5] = T->di[6] = T->di[7] = 999999999l;
	/*--------------------------------------------------------------------*/
	/*--------------------- berechne Codenummer I,Q von unterer Ecke -----*/
	/*---------------------------- des 5 x 5 Quadrates -------------------*/
	/*--------------------------------------------------------------------*/
	i = (T->MaxXY - 5);
	DecX -= 2;				     /*----- untere Ecke -----*/
	DecY -= 2;
	if(DecX < 0)  DecX = 0;
	if(DecX > i)  DecX = i;
	if(DecY < 0)  DecY = 0;
	if(DecY > i)  DecY = i;        /*----- (DecX/DecY) = untere Ecke -----*/

	tmpI=  DecY - DecX;
	tmpQ=  DecX + DecY + 1 - T->MaxXY;
	Codenummer = T->MaxXY * DecY + DecX ;

	/*--------------------------------------------------------------------*/
	j=5;			       /*----- 5 Zeilen durchhecheln -----*/
	while(j--) {
	    if((i = T->Code2Sig[Codenummer])!=-1) {
		_ABSTAND(tmp);
		if( tmp < T->di[i&7] ) {
		     T->di[i&7] = tmp;
		     T->sy[i&7] = i;
		     }
		}
	    Codenummer ++; tmpI--; tmpQ++;
	    if((i = T->Code2Sig[Codenummer])!=-1) {
		_ABSTAND(tmp);
		if( tmp < T->di[i&7] ) {
		     T->di[i&7] = tmp;
		     T->sy[i&7] = i;
		     }
		}
	    Codenummer ++; tmpI--; tmpQ++;
	    if((i = T->Code2Sig[Codenummer])!=-1) {
		_ABSTAND(tmp);
		if( tmp < T->di[i&7] ) {
		     T->di[i&7] = tmp;
		     T->sy[i&7] = i;
		     }
		}
	    Codenummer ++; tmpI--; tmpQ++;
	    if((i = T->Code2Sig[Codenummer])!=-1) {
		_ABSTAND(tmp);
		if( tmp < T->di[i&7] ) {
		     T->di[i&7] = tmp;
		     T->sy[i&7] = i;
		     }
		}
	    Codenummer ++; tmpI--; tmpQ++;
	    if((i = T->Code2Sig[Codenummer])!=-1) {
		_ABSTAND(tmp);
		if( tmp < T->di[i&7] ) {
		     T->di[i&7] = tmp;
		     T->sy[i&7] = i;
		     }
		}
	Codenummer += T->MaxXY - 4; tmpI += 5 ; tmpQ -= 3;   /*-- next Zeile unten --*/
	}
    }
}
#else
/*---------------------------------------------------------------------------*\
			   25 punkte Version (Quer um 45 grad gedreht)
\*---------------------------------------------------------------------------*/
void TrellisCompareDistQuer(long RXI,long RXQ,int DecX, int DecY,int Codenummer, _TRELLIS *T) {
    int j;
    long tmp,tmp2;
    int i;
    int tmpI,tmpQ;

	T->di[0] = T->di[1] = T->di[2] = T->di[3] = 999999999l;
	T->di[4] = T->di[5] = T->di[6] = T->di[7] = 999999999l;
	/*--------------------------------------------------------------------*/
	/*--------------------- berechne Codenummer I,Q von unterer Ecke -----*/
	/*---------------------------- des 5 x 5 Quadrates -------------------*/
	/*--------------------------------------------------------------------*/
	i = (T->MaxXY - 5);
	DecX -= 2;				     /*----- untere Ecke -----*/
	DecY -= 2;
	if(DecX < 0)  DecX = 0;
	if(DecX > i)  DecX = i;
	if(DecY < 0)  DecY = 0;
	if(DecY > i)  DecY = i;        /*----- (DecX/DecY) = untere Ecke -----*/

	tmpI=  DecY - DecX;
	tmpQ=  DecX + DecY + 1 - T->MaxXY;
	Codenummer = T->MaxXY * DecY + DecX ;


	/*--------------------------------------------------------------------*/
	j=5;			       /*----- 5 Zeilen durchhecheln -----*/
	while(j--) {
	    if((i = T->Code2Sig[Codenummer])!=-1) {
		_ABSTAND(tmp);
		if( tmp < T->di[i&7] ) {
		     T->di[i&7] = tmp;
		     T->sy[i&7] = i;
		     }
		}
	    Codenummer ++; tmpI--; tmpQ++;
	    if((i = T->Code2Sig[Codenummer])!=-1) {
		_ABSTAND(tmp);
		if( tmp < T->di[i&7] ) {
		     T->di[i&7] = tmp;
		     T->sy[i&7] = i;
		     }
		}
	    Codenummer ++; tmpI--; tmpQ++;
	    if((i = T->Code2Sig[Codenummer])!=-1) {
		_ABSTAND(tmp);
		if( tmp < T->di[i&7] ) {
		     T->di[i&7] = tmp;
		     T->sy[i&7] = i;
		     }
		}
	    Codenummer ++; tmpI--; tmpQ++;
	    if((i = T->Code2Sig[Codenummer])!=-1) {
		_ABSTAND(tmp);
		if( tmp < T->di[i&7] ) {
		     T->di[i&7] = tmp;
		     T->sy[i&7] = i;
		     }
		}
	    Codenummer ++; tmpI--; tmpQ++;
	    if((i = T->Code2Sig[Codenummer])!=-1) {
		_ABSTAND(tmp);
		if( tmp < T->di[i&7] ) {
		     T->di[i&7] = tmp;
		     T->sy[i&7] = i;
		     }
		}
	Codenummer += T->MaxXY - 4; tmpI += 5 ; tmpQ -= 3;   /*-- next Zeile unten --*/
	}
}
#endif
/*---------------------------------------------------------------------------*\
			   25 punkte Version (normal)
\*---------------------------------------------------------------------------*/
void TrellisCompareDist_4x4(long RXI,long RXQ,int DecX, int DecY,int Codenummer, _TRELLIS *T) {
    int j,i;
    long tmp,tmp2;
    int tmpI,tmpQ;

	T->di[0] = T->di[1] = T->di[2] = T->di[3] = 999999999l;
	T->di[4] = T->di[5] = T->di[6] = T->di[7] = 999999999l;

	DecX = 0;				    /*----- untere Ecke -----*/
	DecY = 0;
	tmpI=  - 3;
	tmpQ=  - 3;
	Codenummer = 0;


	/*--------------------------------------------------------------------*/
	j=4;			       /*----- 4 Zeilen durchhecheln -----*/
	while(j--) {
	    if((i = T->Code2Sig[Codenummer])!=-1) {
		_ABSTAND(tmp);
		if( tmp < T->di[i&7] ) {
		     T->di[i&7] = tmp;
		     T->sy[i&7] = i;
		     }
		}


	    Codenummer ++;  tmpQ+=2;

	    if((i = T->Code2Sig[Codenummer])!=-1) {
		_ABSTAND(tmp);
		if( tmp < T->di[i&7] ) {
		     T->di[i&7] = tmp;
		     T->sy[i&7] = i;
		     }
		}

	    Codenummer ++; tmpQ+=2;
	    if((i = T->Code2Sig[Codenummer])!=-1) {
		_ABSTAND(tmp);
		if( tmp < T->di[i&7] ) {
		     T->di[i&7] = tmp;
		     T->sy[i&7] = i;
		     }
		}

	    Codenummer ++;  tmpQ+=2;
	    if((i = T->Code2Sig[Codenummer])!=-1) {
		_ABSTAND(tmp);
		if( tmp < T->di[i&7] ) {
		     T->di[i&7] = tmp;
		     T->sy[i&7] = i;
		     }
		}

	Codenummer ++; tmpI += 2 ; tmpQ -= 6;	/*-- next Zeile  --*/

	}
}


/*---------------------------------------------------------------------------*\
			   25 punkte Version (normal)
\*---------------------------------------------------------------------------*/
void TrellisCompareDist_8x8(long RXI,long RXQ,int DecX, int DecY,int Codenummer, _TRELLIS *T) {
    int j,i;
    long tmp,tmp2;
    int tmpI,tmpQ;

	T->di[0] = T->di[1] = T->di[2] = T->di[3] = 999999999l;
	T->di[4] = T->di[5] = T->di[6] = T->di[7] = 999999999l;
	/*--------------------------------------------------------------------*/
	/*--------------------- berechne Codenummer I,Q von unterer Ecke -----*/
	/*---------------------------- des 5 x 5 Quadrates -------------------*/
	/*--------------------------------------------------------------------*/
	i = (T->MaxXY - 5);
	DecX -= 2;				     /*----- untere Ecke -----*/
	DecY -= 2;
	if(DecX < 0)  DecX = 0;
	if(DecX > i)  DecX = i;
	if(DecY < 0)  DecY = 0;
	if(DecY > i)  DecY = i;        /*----- (DecX/DecY) = untere Ecke -----*/

	tmpI=  DecY*2 - 7;
	tmpQ=  DecX*2 - 7;
	Codenummer = T->MaxXY * DecY + DecX ;


	/*--------------------------------------------------------------------*/
	j=5;			       /*----- 5 Zeilen durchhecheln -----*/
	while(j--) {
	    if((i = T->Code2Sig[Codenummer])!=-1) {
		_ABSTAND(tmp);
		if( tmp < T->di[i&7] ) {
		     T->di[i&7] = tmp;
		     T->sy[i&7] = i;
		     }
		}
	    Codenummer ++;  tmpQ+=2;

	    if((i = T->Code2Sig[Codenummer])!=-1) {
		_ABSTAND(tmp);
		if( tmp < T->di[i&7] ) {
		     T->di[i&7] = tmp;
		     T->sy[i&7] = i;
		     }
		}
	    Codenummer ++; tmpQ+=2;
	    if((i = T->Code2Sig[Codenummer])!=-1) {
		_ABSTAND(tmp);
		if( tmp < T->di[i&7] ) {
		     T->di[i&7] = tmp;
		     T->sy[i&7] = i;
		     }
		}
	    Codenummer ++;  tmpQ+=2;
	    if((i = T->Code2Sig[Codenummer])!=-1) {
		_ABSTAND(tmp);
		if( tmp < T->di[i&7] ) {
		     T->di[i&7] = tmp;
		     T->sy[i&7] = i;
		     }
		}
	    Codenummer ++; tmpQ+=2;
	    if((i = T->Code2Sig[Codenummer])!=-1) {
		_ABSTAND(tmp);
		if( tmp < T->di[i&7] ) {
		     T->di[i&7] = tmp;
		     T->sy[i&7] = i;
		     }
		}
	Codenummer += T->MaxXY - 4; tmpI += 2 ; tmpQ -= 8;   /*-- next Zeile  --*/
	}
}



/*---------------------------------------------------------------------------*\
	akkumulierte AbstÑnde berechnen --- fÅllt T->METRIC[8];
\*---------------------------------------------------------------------------*/
void TrellisAccuDist(_TRELLIS *T) {
 long tmp1,tmp2;
 long M0tmp,M1tmp,M2tmp,M3tmp,M4tmp,M5tmp,M6tmp,M7tmp;

    /*=================== akkumulierte Metrik[8] ================*/
    /*----- State 0 -----*/
    tmp2 = 0;
    M0tmp = T->METRIC[0] + T->di[0];
    if((tmp1 = T->METRIC[1] + T->di[2]) < M0tmp) { M0tmp=tmp1; tmp2=1;}
    if((tmp1 = T->METRIC[2] + T->di[6]) < M0tmp) { M0tmp=tmp1; tmp2=2;}
    if((tmp1 = T->METRIC[3] + T->di[4]) < M0tmp) { M0tmp=tmp1; tmp2=3;}
				/*----- tmp1=minimum :: tmp3=index -----*/
    switch(tmp2) {
	 case 0: T->PSTATE[0] = 0; T->SYMBOL[0] = T->sy[0]; break;
	 case 1: T->PSTATE[0] = 1; T->SYMBOL[0] = T->sy[2]; break;
	 case 2: T->PSTATE[0] = 2; T->SYMBOL[0] = T->sy[6]; break;
	 case 3: T->PSTATE[0] = 3; T->SYMBOL[0] = T->sy[4]; break;
	}
    /*----- State 1 -----*/
    tmp2 = 0;
    M1tmp = T->METRIC[4] + T->di[1];
    if((tmp1 = T->METRIC[5] + T->di[7]) < M1tmp) { M1tmp=tmp1; tmp2=1;}
    if((tmp1 = T->METRIC[6] + T->di[3]) < M1tmp) { M1tmp=tmp1; tmp2=2;}
    if((tmp1 = T->METRIC[7] + T->di[5]) < M1tmp) { M1tmp=tmp1; tmp2=3;}
    switch(tmp2) {
	 case 0: T->PSTATE[1] = 4; T->SYMBOL[1] = T->sy[1]; break;
	 case 1: T->PSTATE[1] = 5; T->SYMBOL[1] = T->sy[7]; break;
	 case 2: T->PSTATE[1] = 6; T->SYMBOL[1] = T->sy[3]; break;
	 case 3: T->PSTATE[1] = 7; T->SYMBOL[1] = T->sy[5]; break;
	 }

    /*----- State 2 -----*/
    tmp2 = 0;
    M2tmp = T->METRIC[0] + T->di[2];
    if((tmp1 = T->METRIC[1] + T->di[0]) < M2tmp) { M2tmp=tmp1; tmp2=1;}
    if((tmp1 = T->METRIC[2] + T->di[4]) < M2tmp) { M2tmp=tmp1; tmp2=2;}
    if((tmp1 = T->METRIC[3] + T->di[6]) < M2tmp) { M2tmp=tmp1; tmp2=3;}
    switch(tmp2) {
	 case 0: T->PSTATE[2] = 0; T->SYMBOL[2] = T->sy[2]; break;
	 case 1: T->PSTATE[2] = 1; T->SYMBOL[2] = T->sy[0]; break;
	 case 2: T->PSTATE[2] = 2; T->SYMBOL[2] = T->sy[4]; break;
	 case 3: T->PSTATE[2] = 3; T->SYMBOL[2] = T->sy[6]; break;
	 }

    /*----- State 3 -----*/
    tmp2 = 0;
    M3tmp = T->METRIC[4] + T->di[7];
    if((tmp1 = T->METRIC[5] + T->di[1]) < M3tmp) { M3tmp=tmp1; tmp2=1;}
    if((tmp1 = T->METRIC[6] + T->di[5]) < M3tmp) { M3tmp=tmp1; tmp2=2;}
    if((tmp1 = T->METRIC[7] + T->di[3]) < M3tmp) { M3tmp=tmp1; tmp2=3;}
    switch(tmp2) {
	 case 0: T->PSTATE[3] = 4; T->SYMBOL[3] = T->sy[7]; break;
	 case 1: T->PSTATE[3] = 5; T->SYMBOL[3] = T->sy[1]; break;
	 case 2: T->PSTATE[3] = 6; T->SYMBOL[3] = T->sy[5]; break;
	 case 3: T->PSTATE[3] = 7; T->SYMBOL[3] = T->sy[3]; break;
	 }

    /*----- State 4 -----*/
    tmp2 = 0;
    M4tmp = T->METRIC[0] + T->di[6];
    if((tmp1 = T->METRIC[1] + T->di[4]) < M4tmp) { M4tmp=tmp1; tmp2=1;}
    if((tmp1 = T->METRIC[2] + T->di[0]) < M4tmp) { M4tmp=tmp1; tmp2=2;}
    if((tmp1 = T->METRIC[3] + T->di[2]) < M4tmp) { M4tmp=tmp1; tmp2=3;}
    switch(tmp2) {
	 case 0: T->PSTATE[4] = 0; T->SYMBOL[4] = T->sy[6]; break;
	 case 1: T->PSTATE[4] = 1; T->SYMBOL[4] = T->sy[4]; break;
	 case 2: T->PSTATE[4] = 2; T->SYMBOL[4] = T->sy[0]; break;
	 case 3: T->PSTATE[4] = 3; T->SYMBOL[4] = T->sy[2]; break;
	 }

    /*----- State 5 -----*/
    tmp2 = 0;
    M5tmp = T->METRIC[4] + T->di[5];
    if((tmp1 = T->METRIC[5] + T->di[3]) < M5tmp) { M5tmp=tmp1; tmp2=1;}
    if((tmp1 = T->METRIC[6] + T->di[7]) < M5tmp) { M5tmp=tmp1; tmp2=2;}
    if((tmp1 = T->METRIC[7] + T->di[1]) < M5tmp) { M5tmp=tmp1; tmp2=3;}
    switch(tmp2) {
	 case 0: T->PSTATE[5] = 4; T->SYMBOL[5] = T->sy[5]; break;
	 case 1: T->PSTATE[5] = 5; T->SYMBOL[5] = T->sy[3]; break;
	 case 2: T->PSTATE[5] = 6; T->SYMBOL[5] = T->sy[7]; break;
	 case 3: T->PSTATE[5] = 7; T->SYMBOL[5] = T->sy[1]; break;
	 }

    /*----- State 6 -----*/
    tmp2 = 0;
    M6tmp = T->METRIC[0] + T->di[4];
    if((tmp1 = T->METRIC[1] + T->di[6]) < M6tmp) { M6tmp=tmp1; tmp2=1;}
    if((tmp1 = T->METRIC[2] + T->di[2]) < M6tmp) { M6tmp=tmp1; tmp2=2;}
    if((tmp1 = T->METRIC[3] + T->di[0]) < M6tmp) { M6tmp=tmp1; tmp2=3;}
    switch(tmp2) {
	 case 0: T->PSTATE[6] = 0; T->SYMBOL[6] = T->sy[4]; break;
	 case 1: T->PSTATE[6] = 1; T->SYMBOL[6] = T->sy[6]; break;
	 case 2: T->PSTATE[6] = 2; T->SYMBOL[6] = T->sy[2]; break;
	 case 3: T->PSTATE[6] = 3; T->SYMBOL[6] = T->sy[0]; break;
	 }

    /*----- State 7 -----*/
    tmp2 = 0;
    M7tmp = T->METRIC[4] + T->di[3];
    if((tmp1 = T->METRIC[5] + T->di[5]) < M7tmp) { M7tmp=tmp1; tmp2=1;}
    if((tmp1 = T->METRIC[6] + T->di[1]) < M7tmp) { M7tmp=tmp1; tmp2=2;}
    if((tmp1 = T->METRIC[7] + T->di[7]) < M7tmp) { M7tmp=tmp1; tmp2=3;}
    switch(tmp2) {
	 case 0: T->PSTATE[7] = 4; T->SYMBOL[7] = T->sy[3]; break;
	 case 1: T->PSTATE[7] = 5; T->SYMBOL[7] = T->sy[5]; break;
	 case 2: T->PSTATE[7] = 6; T->SYMBOL[7] = T->sy[1]; break;
	 case 3: T->PSTATE[7] = 7; T->SYMBOL[7] = T->sy[7]; break;
	 }
    /*----- neuesten Metriken -----*/
    T->METRIC[0] = M0tmp ; T->METRIC[1] = M1tmp ;
    T->METRIC[2] = M2tmp ; T->METRIC[3] = M3tmp ;
    T->METRIC[4] = M4tmp ; T->METRIC[5] = M5tmp ;
    T->METRIC[6] = M6tmp ; T->METRIC[7] = M7tmp ;

    /*----- Minimum der 8 akkumulierten AbstÑnde -----*/
    /*-----	      in T->MLSTATE		    -----*/
    tmp1 = T->METRIC[0]; T->MLSTATE = 0;
    if ( T->METRIC[1] < tmp1 ) { tmp1 = T->METRIC[1]; T->MLSTATE = 1; }
    if ( T->METRIC[2] < tmp1 ) { tmp1 = T->METRIC[2]; T->MLSTATE = 2; }
    if ( T->METRIC[3] < tmp1 ) { tmp1 = T->METRIC[3]; T->MLSTATE = 3; }
    if ( T->METRIC[4] < tmp1 ) { tmp1 = T->METRIC[4]; T->MLSTATE = 4; }
    if ( T->METRIC[5] < tmp1 ) { tmp1 = T->METRIC[5]; T->MLSTATE = 5; }
    if ( T->METRIC[6] < tmp1 ) { tmp1 = T->METRIC[6]; T->MLSTATE = 6; }
    if ( T->METRIC[7] < tmp1 )			   T->MLSTATE = 7;

    T->lastpath = T->MLSTATE;	     /*----- Startpath fÅr nachher merken -----*/

    /*----- Abstand von State 0 > _Threshold  wg. öberlauf-----*/
    /*----- if( T->METRIC[0] > _Threshold ) debug_S(" MetrikUeberlauf"); -----*/
    if( T->METRIC[0] > _Threshold ) for (tmp1=0;tmp1<8;tmp1++) T->METRIC[tmp1] /= 2;

 return;
}

/*---------------------------------------------------------------------------*\
		Walk through the trellis
\*---------------------------------------------------------------------------*/
int TrellisGetSymbol( _TRELLIS *T ) {
int i,j,kstate;
    /*------------------------------------------------------------------------*/
    /*---------------- 8 State Symbole werden in die Tabelle eingetragen -----*/
    /*------------------------------------------------------------------------*/
    i=8; j = (T->act_path<<3) + 7;
    while(i--) {
	T->PrevStateTabelle[j] = T->PSTATE[i];
	T->SeptbitTabelle[j--] = T->SYMBOL[i];
	}
    /*------------------------------------------------------------------------*/
    /*---------------------------------- Walk through the trellis ------------*/
    /*------------------------------------------------------------------------*/
    /*----- Startwert -----*/
    j++; j = T->PrevStateTabelle[ j + T->MLSTATE];  /*- j = act_path * 8 !!! -*/

    i=_TrellisTMAX-1;				    /*----- ML-States durchpesen -----*/
    while(--i)
	{
	kstate = T->act_path + i - (_TrellisTMAX-1);
	if(kstate < 0) kstate += _TrellisTMAX;
	j = T->PrevStateTabelle[(kstate<<3) + j];
	}
    kstate = (T->act_path - _TrellisTMAX + 1);
    if(kstate < 0) kstate += _TrellisTMAX;

    T->act_path = kstate;    /*-- aktuelle Pos. im Ringbuffer neu festlegen --*/
    return (T->SeptbitTabelle[(kstate<<3) + j]);
}

/*---------------------------------------------------------------------------*\
    Initialisierung : Trellis-Decoder < ZustÑnde: 8 & PfadlÑnge _TrellisTMAX = 20 >
\*---------------------------------------------------------------------------*/
void TrellisInit(_TRELLIS *T, int zeilenanz ,int *Code2Sig) {
int i;

	T->MaxXY = zeilenanz;		     /*----- 12*12 Matrix = 14400 bps -----*/
	T->Code2Sig = Code2Sig;

/* TRACE2("Trellis Init mit %d Zeilen ",T->MaxXY); */

#ifdef _FastTrellis
    /*----- debug_S(" Fast Version "); -----*/
    T->DistCase = &DistCase144[0];		      /*-----  14400 bps -----*/
    T->NeighbourTab = &V17neigh[0];
#endif

    /*----- akku. PfadabstÑnde initialisieren -----*/
    T->METRIC[0] = (long)(0.0); 		       /*----- Minimumpfad -----*/
    for(i=1; i<8; i++) T->METRIC[i] =(long)( _T_SkaleIQ/2);

    for(i=0;i<_TrellisTMAX*8;i++) {
	  T->PrevStateTabelle[i] = 0;
	  T->SeptbitTabelle[i] = 0;
	  }

    /*----- aktueller Pfad  -----*/
    T->act_path = _TrellisTMAX-1;
    T->lastpath=0;
 return;
}
/*---------------------------------------------------------------------------*\
		 Updaten der Trellis Register
		 + Differential Encoder !!!
\*---------------------------------------------------------------------------*/
int TrellisUpdateReg(_TRELLIS *T,int SEXTB) {
    /*----- TCM-Output -----*/
    T->DY1 = (	SEXTB & 1) ? 1 : 0 ;		/*----- untere 2 Bits -----*/
    T->DY2 = ( (SEXTB & (1 << 1)) ? 1 : 0);

    /*------------------------------- Differential Decoder( 2 MS-Bits )  -----*/
    T->Q1 = T->DY1 ^ T->DY1p;
    T->Q2 = (T->Q1 & T->DY1p) ^ T->DY2p ^ T->DY2;
    T->DY1p = T->DY1; T->DY2p = T->DY2;

    SEXTB = (T->Q1) ? (SEXTB | 1) : (SEXTB & ~1);
    SEXTB = (T->Q2) ? (SEXTB | (1 << 1)) : (SEXTB & ~(1 << 1));
    return SEXTB;
}
