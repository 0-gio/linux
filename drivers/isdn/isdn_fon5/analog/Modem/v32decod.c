#include <string.h>
#include <stdio.h>
#include <math.h>

#include "rxdebug.h"
#include "fdebug.h"
#include "modems.h"
#include "v32decod.h"

#define myabs(x) ((x)>0 ? (x) : (-(x)))

static const int V32_Signr[16] = {  3,	2,  5,	7,  1,	0,  4,	6,
				    10,  8, 12, 13, 11,  9, 14, 15
				  };

/*---------------------------------------------------------------------------*\
       input:  Yi, Yq, BaudFlag 			 DecisionV17()
       output: DecI, DecQ, DecPhi, Signr
\*---------------------------------------------------------------------------*/
void DecisionV32(RXV32 *RxV) {

int tmp1,tmp2;
int sigqual;
int n,codenr;

    switch(RxV->BaudRate)
	{
/*----------------------------------------------------------------------------*/
/*---------------------------------------------------------------- 4800  -----*/
/*----------------------------------------------------------------------------*/
	case _BAUD_Q4800:				   /*----- Dibits -----*/
	    n=(int)((XYtoPHI(RxV->Yi,RxV->Yq) + (45 - 18) ) / 90);
	    if (n > 3) n=3;
	    if (n < 0) n=0;

	    switch(n)
		{
		case 0: case 4:
			 RxV->Signr = 13; /*----- C -----*/
			 RxV->DecI  =  6;
			 RxV->DecQ  =  2;
			 RxV->DecPhi =	18;
			 break;
		case 1:  RxV->Signr =  9; /*----- D -----*/
			 RxV->DecI  = -2;
			 RxV->DecQ  =  6;
			 RxV->DecPhi =	108;
			 break;
		case 2:  RxV->Signr =  1; /*----- A -----*/
			 RxV->DecI  = -6;
			 RxV->DecQ  = -2;
			 RxV->DecPhi =	198;
			 break;
		case 3:  RxV->Signr =  5; /*----- B -----*/
			 RxV->DecI  =  2;
			 RxV->DecQ  = -6;
			 RxV->DecPhi =	288;
			 break;
		default:
			 TRACE1("error DecisionV32(4800 baud)\n");
			 TRACE2("Decission4800:: n=%d\n",n);
		}
	    tmp1  = myabs(RxV->Yi - 1024 * RxV->DecI);	   /*----- SignalQuality ? -----*/
        tmp1 += myabs(RxV->Yq - 1024 * RxV->DecQ);
	    RxV->SignalQual = (31*RxV->SignalQual)/32  + (tmp1>>1);

	    break;
/*----------------------------------------------------------------------------*/
/*----------------------------------------------------------- QUAM 9600  -----*/
/*----------------------------------------------------------------------------*/
	case _BAUD_Q9600:				/*----- Quadbits -----*/

	    n = (int)(RxV->Yq >> 12) + 2  ;	/*----- berechne Codenummer -----*/
	    if(n > 3) n = 3;
	    if(n < 0) n = 0;
	    RxV->DecQ = (n<<2) - 6;   /*----- Q -----*/
	    codenr = 4*n;

	    n = (int)(RxV->Yi >> 12) + 2 ;
	    if(n > 3) n = 3;
	    if(n < 0) n = 0;
	    RxV->DecI = (n<<2) - 6;    /*----- I -----*/
	    codenr += n;

	    RxV->Signr = V32_Signr[codenr];	  /*----- Signalnummer bestimmen -----*/
	    RxV->DecPhi = (int)XYtoPHI(RxV->DecI,RxV->DecQ);

	    tmp1  = myabs((RxV->Yi & 0x0fff) - 0x07ff);	    /*----- SignalQuality ? -----*/
	    tmp1 += myabs((RxV->Yq & 0x0fff) - 0x07ff);
	    RxV->SignalQual = (31*RxV->SignalQual)/32  + tmp1;
	    break;
/*----------------------------------------------------------------------------*/
/*---------------------------------------------------------- Trellis  7200  --*/
/*----------------------------------------------------------------------------*/
	case _BAUD_T7200:			      /*----- 4 bit/Baud -----*/

	    n = (int)(RxV->Yq >> 12) + 2  ;	/*----- berechne Codenummer -----*/
	    if(n > 3) n = 3;
	    if(n < 0) n = 0;
	    RxV->DecQ = (n<<2) - 6;   /*----- Q -----*/
	    codenr = n;

	    n = (int)(RxV->Yi >> 12) + 2 ;
	    if(n > 3) n = 3;
	    if(n < 0) n = 0;
	    RxV->DecI = (n<<2) - 6;    /*----- I -----*/
	    codenr += 4*n;

	    RxV->Codenummer = codenr;
	    RxV->Signr = V17Signr7200[codenr];	     /*----- Signalnummer bestimmen -----*/
	    RxV->DecPhi = (int)XYtoPHI(RxV->DecI,RxV->DecQ);
	    tmp1  = myabs((RxV->Yi & 0x0fff) - 0x07ff);	    /*----- SignalQuality ? -----*/
	    tmp1 += myabs((RxV->Yq & 0x0fff) - 0x07ff);
	    RxV->SignalQual = (31*RxV->SignalQual)/32  + tmp1;
	    break;
/*----------------------------------------------------------------------------*/
/*---------------------------------------------------------- Trellis  9600  --*/
/*----------------------------------------------------------------------------*/
	case _BAUD_T9600:			      /*----- 5 bit/Baud -----*/

	    tmp1 = (RxV->Yi + RxV->Yq);
	    n = (int)( tmp1 >> 12) + 3	;     /*----- berechne Codenummer -----*/

	    sigqual  = myabs((tmp1 & 0x0fff) - 0x07ff);	    /*----- SignalQuality ? -----*/

	    if(n > 5) n = 5;
	    if(n < 0) n = 0;
	    RxV->DecY = n;
	    RxV->DecI = (n<<1);   /*----- I -----*/
	    RxV->DecQ = (n<<1) - 10;   /*----- Q -----*/
	    codenr = 6*n;

	    tmp1 = RxV->Yq - RxV->Yi ;
	    n = (int)(tmp1 >> 12) + 3 ;

	    sigqual  += myabs((tmp1 & 0x0fff) - 0x07ff);      /*----- SignalQuality ? -----*/

	    if(n > 5) n = 5;
	    if(n < 0) n = 0;
	    RxV->DecX = n;
	    RxV->DecI -= n<<1;	 /*----- I -----*/
	    RxV->DecQ += n<<1;	 /*----- Q -----*/
	    codenr += n;

	    RxV->Codenummer = codenr;
	    RxV->Signr = V17Signr9600[codenr];	     /*----- Signalnummer bestimmen -----*/
	    RxV->DecPhi = (int)XYtoPHI(RxV->DecI*1024l,RxV->DecQ*1024l);

	    RxV->SignalQual = (31*RxV->SignalQual)/32  + sigqual;

	    break;

/*----------------------------------------------------------------------------*/
/*---------------------------------------------------------- Trellis 12000  --*/
/*----------------------------------------------------------------------------*/
	case _BAUD_T12000:			      /*----- 6 bit/Baud -----*/
	    tmp1 = RxV->Yi;
	    tmp2 = RxV->Yq;

	    if (tmp1 > 0) tmp1 = tmp1/(2048) + 4;
	    else	  tmp1 = tmp1/(2048) + 3;
	    if (tmp2 > 0) tmp2 = tmp2/(2048) + 4;
	    else	  tmp2 = tmp2/(2048) + 3;
	    if(tmp1 < 0) tmp1 = 0;   /*----- ausserhalb der Grenzen ? -----*/
	    if(tmp1 > 11) tmp1 = 7;
	    if(tmp2 < 0) tmp2 = 0;
	    if(tmp2 >11) tmp2 = 7;    /*----- tmp1,tmp2 = Entsch.Vektor -----*/
				       /*----- untere Ecke (0,0)  ! -----*/

	    RxV->DecX = (int)tmp2;
	    RxV->DecY = (int)tmp1;

	    RxV->DecI	= (int)tmp1*2 - 7;    /*----- IQ s und Phi berechnen -----*/
	    RxV->DecQ	= (int)tmp2*2 - 7;
	    RxV->DecPhi = (int)XYtoPHI(((long)RxV->DecI<<10l),((long)RxV->DecQ<<10l));

	    tmp2 = tmp2 + 8 * tmp1;		     /*----- Codenummer -----*/
	    RxV->Codenummer = (int)tmp2;
	    RxV->Signr = V17Signr12000[tmp2 ];		    /*----- Signalnummer -----*/
	    tmp1  = myabs((RxV->Yi & 0x07ff) - 0x03ff);	    /*----- SignalQuality ? -----*/
	    tmp1 += myabs((RxV->Yq & 0x07ff) - 0x03ff);
	    RxV->SignalQual = (31*RxV->SignalQual)/32  + (tmp1<<1);

	    break;
/*----------------------------------------------------------------------------*/
/*---------------------------------------------------------- Trellis 14400  --*/
/*----------------------------------------------------------------------------*/
	case _BAUD_T14400:			      /*----- 7 bit/Baud -----*/

	    tmp1 = (RxV->Yi + RxV->Yq);
	    n = (int)(tmp1 >> 11) + 6  ;     /*----- berechne Codenummer -----*/
	    sigqual  = myabs((tmp1 & 0x07ff) - 0x03ff);	    /*----- SignalQuality ? -----*/

	    if(n > 11) n = 11;
	    if(n < 0) n = 0;
	    RxV->DecY = n;
	    RxV->DecI = n ;	   /*----- I -----*/
	    RxV->DecQ = n - 11;    /*----- Q -----*/
	    codenr = 12*n;

	    tmp1 = (RxV->Yq - RxV->Yi);
	    n = (int)(tmp1 >> 11) + 6 ;

	    sigqual  += myabs((tmp1 & 0x07ff) - 0x03ff);      /*----- SignalQuality ? -----*/

	    if(n > 11) n = 11;
	    if(n < 0) n = 0;
	    RxV->DecX = n;
	    RxV->DecI -= n;   /*----- I -----*/
	    RxV->DecQ += n;   /*----- Q -----*/
	    codenr += n;

	    RxV->Codenummer = codenr;
	    RxV->Signr = V17Signr14400[codenr];       /*----- Signalnummer bestimmen -----*/
	    RxV->DecPhi = (int)XYtoPHI(RxV->DecI*1024l,RxV->DecQ*1024l);

	    RxV->SignalQual = (31*RxV->SignalQual)/32  + (sigqual << 1);

	    break;

/*----------------------------------------------------------------------------*/
/*-------------------------------------------------------------- default -----*/
/*----------------------------------------------------------------------------*/
	default:
		TRACE1(" Error in V32Decision() "); 
		break;
	}

TRACE_BOX3("SigQual= %6.6ld",RxV->SignalQual,12);

}
