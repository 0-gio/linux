#include <string.h>
#include <stdio.h>
#include <math.h>

#include "faxcapi.h"
#include "transmit.h"
#include "modkerne.h"
#include "rxv17.h"
#include "rxdebug.h"
#include "fdebug.h"

/*---------------------------------------------------------------------------*\
       input:  Yi, Yq, BaudFlag 			 DecisionV17()
       output: DecI, DecQ, DecPhi, Signr
\*---------------------------------------------------------------------------*/
void V17Decision(RXV17 *RxV) {
int n,codenr;
int tmp1,tmp2;
    switch(RxV->BaudRate)
	{
/*----------------------------------------------------------------------------*/
/*---------------------------------------------------------------- 4800  -----*/
/*----------------------------------------------------------------------------*/
	case BAUD_4800: 				 /*----- Dibits -----*/
	    n=(int)((XYtoPHI(RxV->Yi,RxV->Yq) + (45 - 18) ) / 90);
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
		case 3: RxV->Signr =  5; /*----- B -----*/
			 RxV->DecI  =  2;
			 RxV->DecQ  = -6;
			 RxV->DecPhi =	288;
			 break;
		default:
			 TRACE1("error DecisionV32(4800 baud)\n");
TRACE2("Decission4800:: n=%d\n",n);
		}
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

	    break;
/*----------------------------------------------------------------------------*/
/*---------------------------------------------------------- Trellis  9600  --*/
/*----------------------------------------------------------------------------*/

	case _BAUD_T9600:			      /*----- 5 bit/Baud -----*/
	    tmp1 = RxV->Yi + RxV->Yq; /*----- Entscheidungsvektor 45ø gedreht!! -----*/
	    tmp2 = RxV->Yq - RxV->Yi;
	    if (tmp1 > 0) tmp1 = tmp1/(4096) + 3;
	    else	  tmp1 = tmp1/(4096) + 2;
	    if (tmp2 > 0) tmp2 = tmp2/(4096) + 3;
	    else	  tmp2 = tmp2/(4096) + 2;
	    if(tmp1 < 0) tmp1 = 0;   /*----- ausserhalb der Grenzen ? -----*/
	    if(tmp1 > 5) tmp1 = 5;
	    if(tmp2 < 0) tmp2 = 0;
	    if(tmp2 > 5) tmp2 = 5;    /*----- tmp1,tmp2 = Entsch.Vektor -----*/
				       /*----- untere Ecke (0,0)  ! -----*/

	    RxV->DecX = (int)tmp2;
	    RxV->DecY = (int)tmp1;

	    RxV->DecI	= (tmp1 - tmp2)*2;    /*----- IQ s und Phi berechnen -----*/
	    RxV->DecQ	= (tmp1 + tmp2 - 5)*2;
	    RxV->DecPhi = (int)XYtoPHI(((long)RxV->DecI<<4l),((long)RxV->DecQ<<4l));

	    tmp2 = tmp2 + 6 * tmp1;		     /*----- Codenummer -----*/
	    RxV->Codenummer = (int)tmp2;
	    RxV->Signr = V17Signr9600[tmp2 ];		   /*----- Signalnummer -----*/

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

	    RxV->DecI	= tmp1*2 - 7;	 /*----- IQ s und Phi berechnen -----*/
	    RxV->DecQ	= tmp2*2 - 7;
	    RxV->DecPhi = (int)XYtoPHI(((long)RxV->DecI<<10l),((long)RxV->DecQ<<10l));

	    tmp2 = tmp2 + 8 * tmp1;		     /*----- Codenummer -----*/
	    RxV->Codenummer = (int)tmp2;
	    RxV->Signr = V17Signr12000[tmp2 ];		    /*----- Signalnummer -----*/

	    break;
/*----------------------------------------------------------------------------*/
/*---------------------------------------------------------- Trellis 14400  --*/
/*----------------------------------------------------------------------------*/
	case _BAUD_T14400:			      /*----- 7 bit/Baud -----*/

/*----- debug_S("Trellis 14400"); -----*/

	    tmp1 = RxV->Yi + RxV->Yq; /*----- Entscheidungsvektor 45ø gedreht!! -----*/
	    tmp2 = RxV->Yq - RxV->Yi;
	    if (tmp1 > 0) tmp1 = tmp1/(2048) + 6;
	    else	  tmp1 = tmp1/(2048) + 5;
	    if (tmp2 > 0) tmp2 = tmp2/(2048) + 6;
	    else	  tmp2 = tmp2/(2048) + 5;
	    if(tmp1 < 0) tmp1 = 0;   /*----- ausserhalb der Grenzen ? -----*/
	    if(tmp1 > 11) tmp1 = 11;
	    if(tmp2 < 0) tmp2 = 0;
	    if(tmp2 >11) tmp2 = 11;    /*----- tmp1,tmp2 = Entsch.Vektor -----*/
				       /*----- untere Ecke (0,0)  ! -----*/

	    RxV->DecX = (int)tmp2;
	    RxV->DecY = (int)tmp1;

	    RxV->DecI	= tmp1 - tmp2;	  /*----- IQ s und Phi berechnen -----*/
	    RxV->DecQ	= tmp1 + tmp2 - 11;
	    RxV->DecPhi = (int)XYtoPHI(((long)RxV->DecI<<10l),((long)RxV->DecQ<<10l));

	    tmp2 = tmp2 + 12 * tmp1;		      /*----- Codenummer -----*/
	    RxV->Codenummer = (int)tmp2;
	    RxV->Signr = V17Signr14400[tmp2 ];		    /*----- Signalnummer -----*/

	    break;
	default:  break;
	}
}
