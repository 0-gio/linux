/*---------------------------------------------------------------------------*\
		      Echo Cancellation V32
\*---------------------------------------------------------------------------*/

#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include "modems.h"
#include "fdebug.h"
#ifdef _SOLO
#include "txdebug.h"
#endif


/*########################################## Integer ########################*/
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void EchoWriteToBuf (int in, MODEMS *ax) {
    ax->EchoBuffer[ax->EchoWR] = (unsigned char)in;
    if (ax->EchoWR >= _ECHOBUFLEN) {   /*----- doppelte Kopie !! -----*/
	ax->EchoBuffer[ax->EchoWR - _ECHOBUFLEN ] = ax->EchoBuffer[ax->EchoWR];
	}
    ax->EchoWR++;
    if(ax->EchoWR >= _ECHOBUFLEN + _ECHOLEN) ax->EchoWR = _ECHOLEN;
}

/*---------------------------------------------------------------------------*\
			      Kanzler Filter	  integer
\*---------------------------------------------------------------------------*/
int IntEchoCancel(MODEMS *ax) {
     int EcData;
     int i;
	 i=_ECHOLEN;
	 EcData = 0;
	 while(i--) {
	      EcData += ax->EchoKoeff[i] * revPCMtab[ax->EchoBuffer[(ax->EchoRD + i)]];
	      }
	 EcData /= (32768 * 128);
	 /*----- EcData /= (32768l * 64l); -----*/
     return EcData;
}

/*---	------------------------------------------------------------------------*\
				Kanzler Update	  integer
\*---------------------------------------------------------------------------*/
void IntEchoUpdate(int ResData,MODEMS *ax) {
    int i,maxi;
    int max;
    /*----- register int ResData; -----*/
    /*----- ResData = wert; -----*/
    i = _ECHOLEN;
    maxi=0;
    max=0;
    while(i--) {
	 ax->EchoKoeff[i] +=( ( ResData * revPCMtab[ax->EchoBuffer[(ax->EchoRD + i)] ]) /32) ;
#if 0
	 if(ax->EchoKoeff[i] > max) {max = ax->EchoKoeff[i]; maxi=i;}
	 if(ax->EchoKoeff[i] < -max) {max = -ax->EchoKoeff[i]; maxi=i;}
#endif	 
     }
/*    ax->EchoMaxI = maxi; */
}



/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void RxV32TrainEcho(MODEMS *ax, unsigned char *fifo,int fifolen) {
    int fifocount;
    int RxData;
    /*----- static long kkk=0; -----*/
    RXV32 *r = &ax->ms.v32.rV32;

 for(fifocount=0;fifocount < fifolen;fifocount++)
    {
    RxData = revPCMtab[(int)*fifo];	   /*----- pcm data -----*/
    fifo ++;
    /*---------------------------------------------------- EchoKanzler ------*/
    switch(ax->EchoLRN)  {
	/*--------------------------------------------------------- Init -----*/
	case 0:  r->count=0;
		 break;
	/*------------------------------------------------- Delay warten -----*/
	case 1:  r->count++;
		 if(ax->Initiator) {		       /*----- Initiator -----*/
		    if(r->count == (10*ax->TimeNT)/3) {
			ax->EchoLRN = 2;
			TRACE2(" t=%d Echolrn=2\n",ax->DebugTimer);
			r->count = 0;
/*----- kkk=401; -----*/
			}
		    }
		 else { 				  /*----- Answer -----*/
		    if(r->count == (10*ax->TimeMT)/3) {
			ax->EchoLRN = 2;
			TRACE2(" t=%d Echolrn=2\n",ax->DebugTimer);
			r->count = 0;
			}
		    }
		 ax->EchoSigAmpl = (9*ax->EchoSigAmpl)/10 + (int)labs(RxData);
		 break;
	/*-------------------------------------------------- Echo Cancel -----*/
	case 2:
		RxData = RxData - IntEchoCancel(ax);
		IntEchoUpdate( RxData,ax);
		ax->EchoSigAmpl = (9*ax->EchoSigAmpl)/10 + (int)labs(RxData);
/*----- if(kkk++ > 400) {kkk=0; debug_S(" EcSig="); debug_I(ax->EchoSigAmpl,10);} -----*/
		break;
	}
    if(++ax->EchoRD>(_ECHOBUFLEN-1)) ax->EchoRD = 0;
    }
}
