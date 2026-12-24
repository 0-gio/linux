#include <string.h>
#include <stdio.h>
#include "fdebug.h"
#ifdef _SOLO
#include "txdebug.h"
#endif
#include "modems.h"
#include "ruhe.h"
#include "txv32.h"
#include  "rxv32.h"
#include "v32txtab.h"

#ifdef tttFDEBUG
int tttSignal=0;
#endif


/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static int TxABCD(MODEMS *ax,TXFILTER *t,int x) {
    int n;
    switch(x) {
	case 0: n = TxIQ_2400(ax,t,-6,-2); break;
	case 1: n = TxIQ_2400(ax,t, 2,-6); break;
	case 2: n = TxIQ_2400(ax,t, 6, 2); break;
	case 3: n = TxIQ_2400(ax,t,-2, 6); break;
	default: n=0; TRACE1("\nIQ error in sigABCD!!\n");
	}
    return n;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void   TxVAnswerTone(MODEMS *ax) {
   TXFILTER *t = &ax->ms.v32.tx2400;
   int i,signal;
   if( AQDataFILL( ax ) > nFIFOSIZE ) return;
   /*-------------------------------------------------------------------------*/
   /*------------------------------------------------------- Answer Mode -----*/
   /*-------------------------------------------------------------------------*/
    switch(t->TxPNR) {
	/*--------------------------------------------- Init -------------*/
	case 0:  ax->DataLen = 17200;	   /*----- 2.15 sec -----*/
		 t->TxPNR = 1;

	/*--------------------------------------- Sende Ruhe -------------*/
	case 1:
        for(i=0;i<nFIFOSIZE;i+=32)	    ax->DataLen -= MODEMdataENQ( ax, RUHE_FIFO, 32 );  /*----- Ruhe -----*/
	    if(ax->DataLen < 0 ) {		/*----- Ruhe zu Ende -----*/
		t->TxPNR = 2;
		TRACE2(" t=%d 3,4sec Beep \n",ax->DebugTimer);
		ax->DataLen = 27200;		     /*----- 3,4 sec -----*/
		}
	    break;

	/*--------------------------------------- Sende 2100 Hz ----------*/
	case 2:
	    for(i=0;i<nFIFOSIZE;i++)  {
		signal = SinTab80[t->Count];
		t->Count += 21;
		if(t->Count > 79) t->Count -= 80;
		ax->DataLen -= MODEMdataENQ1(ax,PCMgen( signal ));
		}
	    if(ax->DataLen < 0 ) {
		ax->DataLen = 600;		 /*----- 75 msec -----*/
		t->TxPNR = 3;
		}
	    break;
	/*--------------------------------------- 75 msec  pause -------------*/
	case 3:
        for(i=0;i<nFIFOSIZE;i+=32)
	        ax->DataLen -= MODEMdataENQ( ax, RUHE_FIFO, 32 );
	    if(ax->DataLen < 0 ) {
		   ax->TXFUNK = TxV32_ACCA;
		   TRACE2(" t=%d TXFUNK=TxV32ACCA\n",ax->DebugTimer);
		   t->Count = 0;
		   t->TxPNR = 0;
		   }
	    break;
	}
}


/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void  TxV32_ACCA(MODEMS *ax) {
  TXFILTER *t = &ax->ms.v32.tx2400;

  while(AQDataFILL( ax )  < nFIFOSIZE)
    {
    switch( t->TxPNR )
	  {
	  /*------------------------------------------------------- Init -----*/
	  case 0 : t->TxPNR  = 1;
		   t->TxDataLen = 50000;
	  /*------------------------------------------------------- ACAC -----*/
	  case 1:  TxIQ_2400(ax,t,-6,-2);	   /*----- A -----*/
		   TxIQ_2400(ax,t,6,2); 	   /*----- C -----*/
		   t->TxDataLen -= 2;
		   if(ax->rxTRAINPHASE == _GOT_AAA) {
			TRACE2(" t=%d TxACAC->2 \n",ax->DebugTimer);
			t->TxPNR  = 2;
			t->TxDataLen = 128;
			}
		   if(t->TxDataLen < 0) {
			TRACE2(" t=%d TimeOut AAAAA \n",ax->DebugTimer);
			MODEMsetINFO(ax->bKanal,0x3510);  /*----- Handshake -----*/
			MODEMfinishNoCarrier(ax);
			}
		   break;
	  /*---------------------------------------------- noch 128 ACAC -----*/
	  case 2:  TxIQ_2400(ax,t,-6,-2);	   /*----- A -----*/
		   TxIQ_2400(ax,t,6,2); 	   /*----- C -----*/
		   t->TxDataLen -= 2;
		   if(t->TxDataLen < 0) {
			t->TxDataLen = 50000;
			ax->TimeMT = 0;
			ax->EchoWR = 23; /*----- nur fuer echodelay = 31 !!!!! -----*/
			t->TxPNR = 3;
			TRACE2(" t=%d TxACAC->3\n",ax->DebugTimer);
			}
		   break;

	  /*----------------------------------------------------- CACA -------*/
	  case 3:  TxIQ_2400(ax,t,6,2); 	   /*----- C -----*/
		   TxIQ_2400(ax,t,-6,-2);	   /*----- A -----*/
		   t->TxDataLen -= 2;
		   ax->TimeMT += 2;
		   if(ax->rxTRAINPHASE == _GOT_AAACC) {
			t->TxPNR  = 4;
			t->Count = 64 + ax->TimeFIFO;
			t->TxDataLen = 20000;
			TRACE2(" t=%d TxACAC->4 ",ax->DebugTimer);
			TRACE3(" t=%d TxACAC->4 MT=%d\n",ax->DebugTimer,ax->TimeMT);
			}
		   if(t->TxDataLen < 0) {
			TRACE2(" t=%d TimeOut AAACC \n",ax->DebugTimer);
			MODEMsetINFO(ax->bKanal,0x3510);  /*----- Handshake -----*/
			MODEMfinishNoCarrier(ax);
			}
		   break;
	  /*----------------------------------------------------- CACA -------*/
	  case 4:  TxIQ_2400(ax,t,6,2); 	/*----- C -----*/
		   if(t->Count-- == 0) {
		       TxIQ_2400(ax,t,6,2);
		       TRACE1("extra C ");
		       }
		   TxIQ_2400 (ax,t,-6,-2);	 /*----- A -----*/
		   if(t->Count-- == 0) {
		       TxIQ_2400(ax,t,-6,-2);
		       TRACE1("extra A\n");
		       }
		   if(ax->rxTRAINPHASE == _GOT_CC_OFF) {
			t->TxDataLen = (8 * 75);  /*----- 75 mesec Ruhe -----*/
			t->TxPNR  = 5;
			TRACE1(" TxACAC->5\n");
			}
		   if(t->TxDataLen < 0) {
			TRACE2(" t=%d TimeOut AAACC\n",ax->DebugTimer);
			MODEMsetINFO(ax->bKanal,0x3510);  /*----- Handshake -----*/
			MODEMfinishNoCarrier(ax);
			}
		   break;
	  /*----------------------------------------------------- Ruhe -------*/
	  case 5:  TxIQ_2400(ax,t,0,0);
		   if(t->TxDataLen-- < 0) {
			t->TxDataLen = 0;
			t->TxPNR  = 0;
			ax->TXFUNK = TxV32Train;
			ax->txTRAINPHASE = _SendeTRN1;
			TxV32Train(ax);
			TRACE3(" t=%d TxV(MT=%d)\n",ax->DebugTimer,ax->TimeMT);
#ifndef _SOLO
			RxV32init(ax);
			ax->RXFUNK = RxV32TrainEcho;
#endif
			}
		   break;
	  }
    }
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void  TxV32_AAACC(MODEMS *ax) {
    TXFILTER *t = &ax->ms.v32.tx2400;
  while(AQDataFILL( ax )  < nFIFOSIZE)
    {
    switch( t->TxPNR )
	  {
	  case 0 :
#ifdef tttFDEBUG
tttSignal = 0;
#endif
		   if(ax->rxTRAINPHASE >= _GOT_V25Signal) {
			t->TxPNR  = 1;
			t->TxDataLen = 50000;
			TRACE2(" t=%d Beginn AA\n",ax->DebugTimer);
			break;
			}
		    TxIQ_2400(ax,t,0,0);	 /*----- Ruhe -----*/
		    break;
	  /*------------------------------------------------------ AA -----*/
	  case 1 : while( t->TxDataLen )
		   { if( AQDataFILL( ax )  > nFIFOSIZE ) return;
		     TxIQ_2400(ax,t,-6,-2);	    /*----- A -----*/
		     if(ax->rxTRAINPHASE == _GOT_ACCA) {
			TRACE2(" t=%d TxA2\n",ax->DebugTimer);
			break;
			}
		     t->TxDataLen--;
		   }
		   t->TxDataLen      = 64 + ax->TimeFIFO;
		   t->TxPNR  = 2;

	  /*------------------------------------------------- 64 * A -----*/
	  case 2 : while( t->TxDataLen )
		   { if( AQDataFILL( ax ) > nFIFOSIZE ) return;
		     TxIQ_2400(ax,t,-6,-2);	     /*----- A -----*/
		     t->TxDataLen--;
		   }
		   t->TxDataLen      = 2400; /*----- 28000 -----*/
		   t->TxPNR  = 3;
		   ax->TimeNT = 0;
		   ax->EchoWR = 23 ;  /*-- nur Echodelay = 31!!! ---*/
		   TRACE3(" t=%d TxA3(%d)\n",ax->DebugTimer,t->TxDataLen);

	  /*------------------------------------------------- CCC -----*/
	  case 3 : while( t->TxDataLen )
		   { if( AQDataFILL( ax ) > nFIFOSIZE ) return;
		     TxIQ_2400(ax,t,6,2);		    /*----- C -----*/
		     ax->TimeNT ++;
		     if(ax->rxTRAINPHASE == _GOT_CAAC) {
			    t->TxDataLen = ax->TimeFIFO;
			    break;
			    }
		     t->TxDataLen--;
if(t->TxDataLen == 0) {
   MODEMsetINFO(ax->bKanal,0x3510);  /*----- Handshake -----*/
   MODEMfinishNoCarrier(ax);
   }
		   }

		   t->TxPNR  = 4;
		   TRACE3(" t=%d TxA4(%d)\n",ax->DebugTimer,t->TxDataLen);
	  /*---------------------------------------------- Rest CCC -----*/
	  case 4 : while( t->TxDataLen )
		   { if( AQDataFILL( ax ) > nFIFOSIZE ) return;
		     TxIQ_2400(ax,t,6,2);		    /*----- C -----*/
		     ax->TimeNT ++;
		     t->TxDataLen--;
		   }
		   t->TxPNR  = 5;
		   TRACE3(" t=%d TxA4(%d)\n",ax->DebugTimer,t->TxDataLen);

	  /*------------------------------------------------- Ruhe -----*/
	  case 5 : for(;;)
		   { if( AQDataFILL( ax ) > nFIFOSIZE ) return;
		     TxIQ_2400(ax,t,0,0);	   /*----- C -----*/
		     if(ax->rxTRAINPHASE == _GOT_R1Signal) {

			ax->ms.v32.RateR2 = (unsigned short)(ax->ms.v32.RateR1 & ax->ms.v32.RateRmax);  /*V32.bis*/
			/*----- switch(ax->MaxBaudRate) { -----*/
			    /*----- case _BAUD_T14400: -----*/
				 /*----- ax->ms.v32.RateR2 &= 0x9ff0; break; -----*/
			    /*----- case _BAUD_T12000: -----*/
				 /*----- ax->ms.v32.RateR2 &= 0x8ff0; break; -----*/
			    /*----- case _BAUD_T9600: -----*/
				 /*----- ax->ms.v32.RateR2 &= 0x89f0; break; -----*/
			    /*----- case _BAUD_T7200: -----*/
				 /*----- ax->ms.v32.RateR2 &= 0x8bb0; break; -----*/
			    /*----- case _BAUD_Q9600: -----*/
				 /*----- ax->ms.v32.RateR2 &= 0x88f0; break; -----*/
			    /*----- case _BAUD_Q4800: -----*/
				 /*----- ax->ms.v32.RateR2 &= 0x88b0; break; -----*/
				 /*----- } -----*/
			t->RateR = ax->ms.v32.RateR2 ;

			/*----- TRACE1("GST:"); -----*/
			if((t->RateR & 0x070)==0) { /*-- runterfahren !!!!! --*/
				TRACE1(" RateRcleardown !!!!!");
MODEMsetINFO(ax->bKanal,0x3509);  /*----- Nornal end from other end -----*/
				MODEMfinishNoCarrier(ax);
				}
			/*----- if( t->RateR & 0x100 ) TRACE1(" trellis "); -----*/
			/*----- if( t->RateR & 0x020 ) TRACE1(" 4800bps "); -----*/
			/*----- if( t->RateR & 0x200 ) TRACE1(" 7200bps "); -----*/
			/*----- if( t->RateR & 0x040 ) TRACE1(" 9600bps "); -----*/
			/*----- if( t->RateR & 0x0400 ) TRACE1(" 12000bps "); -----*/
			/*----- if( t->RateR & 0x1000 ) TRACE1(" 14400bps "); -----*/
			break;
			}
		   }
		   t->TxDataLen = 0;
		   t->TxPNR  = 0;
		   ax->TXFUNK = TxV32Train;
		   TxV32Train(ax);
		   TRACE3(" t=%d TxV(NT=%d)\n",ax->DebugTimer,ax->TimeNT);
	  }
      }
}



/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void  TxV32Train(MODEMS *ax) {
    int di,DI;
    TXFILTER *t = &ax->ms.v32.tx2400;

    if(t==NULL) { TRACE1("SPEICHERALLOCFEHLER !!!!!\n"); return;  }

while(AQDataFILL( ax )	< nFIFOSIZE) {
    switch( t->TxPNR  )
	  {
	  /*------------------------------------------------------ Init -----*/

	  case 0:
		   t->TxDataLen      = ax->TimeFIFO;
		   t->TxPNR  = 1;
		   TRACE3(" t=%d TxV1(%d)\n",ax->DebugTimer,t->TxDataLen);

	  /*------------------------------------------------------ RUHE -----*/
	  case 1 : while( t->TxDataLen )
		   { if( AQDataFILL( ax )  > nFIFOSIZE ) return;
		     TxIQ_2400(ax,t,0,0);
		     t->TxDataLen--;
		     if(ax->rxTRAINPHASE == _GOT_R2Signal) {
			    ax->txTRAINPHASE = _SendeTRN2;
			    break;
			    }
		   }
		   t->TxDataLen = 256;
		   if(ax->Initiator) t->TxDataLen += ax->TimeNT;
		   t->TxPNR  = 2;

		   TRACE3(" t=%d TxV2(%d)",ax->DebugTimer,t->TxDataLen);

	  /*------------------------------------------ 256 + NT * ABABAB -----*/
	  case 2 : while( t->TxDataLen > 0 )   /*----- gerade Anzahl !! -----*/
		   { if( AQDataFILL( ax ) > nFIFOSIZE ) return;
		     TxABCD(ax,t,_Signal_A);
		     TxABCD(ax,t,_Signal_B);
		     t->TxDataLen -= 2;
		   }
		   t->TxDataLen 	    = 16;

		   t->TxPNR  = 3;
		   TRACE3(" t=%d TxV3(%d)",ax->DebugTimer,t->TxDataLen);
	  /*------------------------------------------------ 16 * CDCDCD -----*/
	  case 3 : while( t->TxDataLen > 0 )
		   { if( AQDataFILL( ax )  > nFIFOSIZE ) return;
		     TxABCD( ax,t,_Signal_C);
		     TxABCD( ax,t,_Signal_D);
		     t->TxDataLen -= 2;
		   }
		   t->TxDataLen 	    = 256;
		   t->TxPNR = 4;
		   t->ScramBuf = 0x00;
		   t->Count = 0;  /*----- z„hlt bis Echo learn -----*/
		   TRACE3(" t=%d TxV4(%d)\n",ax->DebugTimer,t->TxDataLen);

	  /*------------------------------------ 256 * scrambled ACACCA  -----*/
	  case 4:  while( t->TxDataLen > 0)
		   { if( AQDataFILL( ax )  > nFIFOSIZE ) return;
		     if( ScramblerV32(ax->Initiator,t,0x03,2) & 0x02)  TxABCD( ax,t,_Signal_C);
		     else				 TxABCD( ax,t,_Signal_A);
		     t->TxDataLen --;
		     if(ax->Initiator) {	       /*----- Initiator -----*/
			if(t->Count++ == ax->TimeNT) {
			    ax->EchoLRN = 1;
			    TRACE2(" t=%d ECLRN",ax->DebugTimer);
			    }
			}
		     else {				/*------ Answer ------*/
			if(t->Count++ == ax->TimeMT  && ax->txTRAINPHASE == _SendeTRN1) {
			    ax->EchoLRN = 1;
			    TRACE2(" t=%d ECLRN1",ax->DebugTimer);
			    }
			}
		   }
		   t->TxDataLen      = 2280;
		   t->TxPNR  = 5;
		   TRACE3(" t=%d TxV5(%d)\n",ax->DebugTimer,t->TxDataLen);

	  /*-------------------------- (1280 .... 8192) * scrambled ABCDA  ---*/
	  case 5 : while( t->TxDataLen > 0)

		   { if( AQDataFILL( ax )  > nFIFOSIZE ) return;
		     di =  ScramblerV32(ax->Initiator,t,0x03,2);
		     switch(di) {
			case  0:  TxABCD( ax,t,_Signal_A);  break;
			case  1:  TxABCD( ax,t,_Signal_B);  break;
			case  2:  TxABCD( ax,t,_Signal_D);  break;
			case  3:  TxABCD( ax,t,_Signal_C);  break;
			}
		   t->TxDataLen --;
		   if(ax->Initiator) {
			if(t->Count++ == ax->TimeNT) {
			    ax->EchoLRN = 1;
			    TRACE2(" t=%d ECLRN\n",ax->DebugTimer);
			    }
			}
		   else {
			if(t->Count++ == ax->TimeMT && ax->txTRAINPHASE == _SendeTRN1) {
			    ax->EchoLRN = 1;
			    TRACE2(" t=%d ECLRN1\n",ax->DebugTimer);
			    }
			}
		   }
		   t->Count=0; /*----- fr encoder -----*/

		   t->TxDataLen      =	80;	 /*----- R1 = 80 symbols -----*/
		   if(ax->Initiator) {		       /*----- Initiator -----*/
		      t->RateR = ax->ms.v32.RateR2;
		      if (ax->rxTRAINPHASE == _GOT_R1Signal )
			   {
			   ax->txTRAINPHASE = _SendeR2;
			   RxV32init(ax);
			   ax->EchoLRN = 0;
			   TRACE3(" t=%d ECLRN OFF MaxI=%d\n",ax->DebugTimer,ax->EchoMaxI);
			   ax->RXFUNK = RxV32Training;
			   }
		       }
		   else {				  /*----- Answer -----*/
			if (ax->rxTRAINPHASE == _GOT_CC_OFF ) {
			    t->RateR = ax->ms.v32.RateR1;
			    ax->txTRAINPHASE = _SendeR1;
			    ax->EchoLRN = 0;
			    TRACE3(" t=%d ECLRN OFF MaxI=%d\n",ax->DebugTimer,ax->EchoMaxI);
			    }
			else {
			    t->RateR = ax->ms.v32.RateR3;
			    ax->txTRAINPHASE = _SendeR3;
			    }
		       }
		   t->TxPNR  = 6;
		   t->TxDataLen = 20000;
#ifdef _SOLO
t->TxDataLen = 128l;
#endif
		   TRACE3(" t=%d TxR=%x\n",ax->DebugTimer,t->RateR);

	  /*------------------------------- RateSignal senden bis ....	-----*/
	  case 6 : while( t->TxDataLen )
		   { if( AQDataFILL( ax )  > nFIFOSIZE ) return;
		     di =(int) ( t->RateR >> t->Count ) & 0x03 ;   /*--- dibis von unten rauf ---*/
		     if (di==1 || di==2) di = di ^ 0x03;  /* bits tauschen */

		     di = ScramblerV32(ax->Initiator,t,di,2);
		     /*----- diff. Encoder -----*/
		     TxABCD(  ax,t,DiffSig48[di][t->DY1]);
		     /*----- prev. Output -----*/
		     t->DY1    =  DIFFC_Quam[di][t->DY1]  ;
		     t->TxDataLen --;

		     t->Count += 2;
		     if(t->Count > 14) {   /*----- Abbruch hier m”glich -----*/
/*----- {TRACE1( " OOO " );} -----*/
			t->Count=0;
			/*---------------------------- Abbruch Initiator -----*/
			if(ax->Initiator) {
			    if( ax->rxTRAINPHASE == _GOT_R3Signal ) {
				break;
				}
			    }
			/*---------------------------- Abbruch Answer -----*/
			else {
/*----- Anwer mode xxxx !! -----*/
			    if( ax->rxTRAINPHASE == _GOT_E2Signal ) {
				ax->txTRAINPHASE = _SendeE3;
				break;
				}
			    if(ax->rxTRAINPHASE == _GOT_CC_OFF) {
				    RxV32init(ax);
				    ax->rxTRAINPHASE = _SearchV32;
				    ax->RXFUNK = RxV32Training ;
				    }
			    if(ax->rxTRAINPHASE == _GOT_V32sigANS) {
				    ax->txTRAINPHASE = _SendeNIX;
				    t->TxDataLen = 40000;
				    t->TxPNR	 = 1;
				    TRACE3(" t=%d TxV1(%d)\n",ax->DebugTimer,t->TxDataLen);
				    break;
				    }
			    }
			}
		   }
		   if(t->TxDataLen == 0) { /*----- Timeout -----*/
			TRACE1("Timeout TxRate!!");
#ifndef _SOLO
MODEMsetINFO(ax->bKanal,0x3510);  /*----- Handshake Error 3510 -----*/
			MODEMfinishNoCarrier(ax);
#endif
			}
		   if(t->TxPNR == 1 ) break;	     /*----- hier !!!!! -----*/
		   t->TxDataLen 	    = 8;
		   t->Count=0;	/*----- fr encoder -----*/
		   t->TxPNR  = 7;
		   TxSetBaudRate(ax,t);
		   TRACE3(" t=%d TxV7(%d)",ax->DebugTimer,t->TxDataLen);
		   TRACE2(" TxE=%x\n",t->RateE);

	  /*------------------------------------- 8 SI	E-Signal senden  -----*/
	  case 7 : while( t->TxDataLen )
		   { if( AQDataFILL( ax )  > nFIFOSIZE ) return;
		     di =(int) ( t->RateE >> t->Count ) & 0x03 ;   /*--- dibis von unten rauf ---*/
		     t->Count += 2; if(t->Count > 14) t->Count=0;

		     if (di==1 || di==2) di = di ^ 0x03;  /* bits tauschen */

		     di = ScramblerV32(ax->Initiator,t,di,2);
		     /*----- diff. Encoder -----*/
		     DI    = DIFFC_Quam[di][t->DY1]  ;
		     TxABCD(  ax,t,DiffSig48[di][t->DY1]);
		     /*----- prev. Output -----*/
		     t->DY1 = DI ;
		     t->TxDataLen --;
		   }
		   if(ax->Initiator)   {
			/*----- t->TxDataLen = 128; -----*/
			t->TxDataLen = 228;
			t->TxPNR  = 8;
			if(t->BaudRate > _BAUD_Q9600) t->DY1 = 0;
			TRACE3(" t=%d TxV8(%d)\n",ax->DebugTimer,t->TxDataLen);
			break;
			}
		   else    {
			t->TxDataLen = 4000;
			if(t->BaudRate > _BAUD_Q9600) t->DY1 = 0;
			t->TxPNR  = 9;
			TRACE3(" t=%d TxV9(%d)",ax->DebugTimer,t->TxDataLen);
			break;
			}

	/*-------  Scrambled ones Initiator ----------------------------------*/
	 case 8 : while( t->TxDataLen )
		   { if( AQDataFILL( ax )  > nFIFOSIZE ) return;
		     TxV32_Scram( ax,t,0x3f );
		     t->TxDataLen--;
		   }
		   t->TxDataLen 	   = 1000;
		   t->TxPNR  = 0;
		   TRACE2(" t=%d txDATA\n",ax->DebugTimer);
		   ax->TXFUNK = TxV32Data;
		   TxV32Data(ax);      /*----- gleich weiter -----*/
		   return ;

	/*-------  Scrambled ones Answer -------------------------------------*/
	 case 9 : while( t->TxDataLen )
		   { if( AQDataFILL( ax )  > nFIFOSIZE ) return;
		     TxV32_Scram( ax,t,0x3f );
		     t->TxDataLen--;
			if(ax->rxTRAINPHASE != _GOT_E2Signal)
			{
			if(t->TxDataLen < 128) TRACE1("TIMEOUT einfg!!!");
			}
		     else if (t->TxDataLen > 128) t->TxDataLen = 128;
		   }
		   t->TxDataLen 	   = 1000;
		   t->TxPNR  = 0;
		   TRACE2(" 1=%d DATA\n",ax->DebugTimer);
		   ax->TXFUNK = TxV32Data;
		   TxV32Data(ax);      /*----- gleich weiter -----*/
		   return ;

	  /*------------------------------------------------------ RUHE -----*/
	  case 99 : while( t->TxDataLen )
		   { if( AQDataFILL( ax )  > nFIFOSIZE ) return;
		     TxIQ_2400(ax,t,0,0);
		     t->TxDataLen--;
		   }
		   TRACE1("->ende mit sende<-");
		   return;
	  }
    }

}

/*---------------------------------------------------------------------------*\
		 nur ansynchrone ausgabe gerade,keine parit„t
\*---------------------------------------------------------------------------*/
void  TxV32Data(MODEMS *ax) {
    int di;
    int NumOnes;
    TXFILTER *t = &ax->ms.v32.tx2400;

    if( AQDataFILL( ax )  > nFIFOSIZE ) return ;

    while (AQDataFILL( ax )  < nFIFOSIZE)
	{
	if ((di=MODEMdataDEQ1(ax))!= -1)  {
	     /*--------------------------------------------------------------*/
	     /*-------------------------------- Byte ist da, raus damit -----*/
	     /*--------------------------------------------------------------*/
#ifdef tttFDEBUG
	/*------------------------------------- nur fr DEBUG !!!!!!!!!! -----*/
	/*------------------------------------- nur fr DEBUG !!!!!!!!!! -----*/
	/*------------------------------------- nur fr DEBUG !!!!!!!!!! -----*/
	/*------------------------------------- nur fr DEBUG !!!!!!!!!! -----*/
	switch(di) {				  /*----- u -----*/
#if 0
	    case 'F': TRACE2(" Sondertaste %c ",di);	   /*----- r -----*/
		      if(ax->Initiator) {
			    TRACE1("fastfallback init");				     /*----- d -----*/
			    t->TxPNR = 0;
			    ax->TXFUNK = TxV32FastFallBackCaller;
		//	      TxV32FastFallBackCaller(ax);	/*----- gleich weiter -----*/
		//	      return ;
			    }
		       break;
#endif
	    case '+': TRACE2(" Sondertaste %c ",di);	   /*----- r -----*/
		      if(ax->Initiator) {
			    TRACE2("tttSignal =%d\n",++tttSignal);				       /*----- d -----*/
			    }
		       break;
	    case '-': TRACE2(" Sondertaste %c ",di);	   /*----- r -----*/
		      if(ax->Initiator) {

			    TRACE1("tttSignal=0");				       /*----- d -----*/
			    tttSignal = 0;
			    }
		       break;
	    }						   /*----- b -----*/

	/*------------------------------------- nur fr DEBUG !!!!!!!!!! -----*/
	/*------------------------------------- nur fr DEBUG !!!!!!!!!! -----*/
	/*------------------------------------- nur fr DEBUG !!!!!!!!!! -----*/
	/*------------------------------------- nur fr DEBUG !!!!!!!!!! -----*/
#endif
	     t->outbyte = (t->outbyte << 1) | 0x1; t->numbits += 1;  /*----- 1 stop -----*/
	     t->outbyte = (t->outbyte << 1) & 0xfe; t->numbits += 1;   /*----- start -----*/
	     di = REVBYTE[di&0xff];
	     /*---------------------------------------------------------------*/
	     if(ax->DataBits == 7) {	       /*----- 7 bit / character -----*/
		di = di >> 1;
		t->outbyte = (t->outbyte << 7)|(di&0x7f); t->numbits += 7;
		if(ax->Parity) {
NumOnes = 0;
if(di &1) NumOnes++;        
if(di &2) NumOnes++;        
if(di &4) NumOnes++;        
if(di &8) NumOnes++;        
if(di &16) NumOnes++;        
if(di &32) NumOnes++;        
if(di &64) NumOnes++;
if(ax->Parity == 1) NumOnes = (NumOnes &1)?0:1;  /*--------------- Parity even odd unklar (mb) -*/        
if( (NumOnes & 1) ) di=1; else di=0;
		    /*if(di & 64) di=1; else di=0;*/

		    t->outbyte = (t->outbyte << 1) | di ; t->numbits += 1;  /*-- 1 parity --*/
		    }
		}
	     /*---------------------------------------------------------------*/
	     else {			       /*----- 8 bit / character -----*/
		t->outbyte = (t->outbyte << 8)|(di&0xff); t->numbits += 8;
		if(ax->Parity) {
NumOnes = 0;
if(di &1) NumOnes++;        
if(di &2) NumOnes++;        
if(di &4) NumOnes++;        
if(di &8) NumOnes++;        
if(di &16) NumOnes++;        
if(di &32) NumOnes++;        
if(di &64) NumOnes++;
if(di &128) NumOnes++;
if(ax->Parity == 1) NumOnes = (NumOnes &1)?0:1;  /*--------------- Parity even odd unklar (mb) -*/        
if( (NumOnes & 1) ) di=1; else di=0;
		 /*   if(di & 64) di=1; else di=0; */
		    t->outbyte = (t->outbyte << 1) | di ; t->numbits += 1;  /*-- 1 parity --*/
		    }
		}
	     }
	     /*--------------------------------------------------------------*/
	     /*-------------------------------------- einsen senden ---------*/
	     /*--------------------------------------------------------------*/
	else {
	     t->outbyte = (t->outbyte << 8) | 0xff; t->numbits += 8;  /*----- 8 stops ??!-----*/
	     }
	/*------------------------------------------------------------------*/
	while(t->numbits >= ax->nTxBits)
	     {
	     t->numbits -= ax->nTxBits;
	     TxV32_Scram( ax,t, t->outbyte>>(t->numbits));
	     }
	}
}



/*---------------------------------------------------------------------------*\
			     setzt Baudrate
\*---------------------------------------------------------------------------*/
static void TxSetBaudRate(MODEMS *ax,TXFILTER *t) {
   unsigned short rate;
   /*----------------------------------------------------------- Caller -----*/
t->RateE = 0x88bf;
t->BaudRate = _BAUD_Q4800;
ax->nTxBits = 2;
rate = ax->ms.v32.RateR3;
   /*----- if(ax->Initiator) { -----*/
	/*----- rate = ax->ms.v32.RateR3; -----*/
	if(rate & 0x100 ) {    /* Trellis ? */
	    if(rate & 0x1000) { 	       /*----- 14400 bps Trellis -----*/
		t->RateE    = 0x999f;
		t->BaudRate = _BAUD_T14400;
		ax->nTxBits = 6;
		}
	    else if(rate & 0x0400) {	       /*----- 12000 bps Trellis -----*/
		t->RateE    = 0x8d9f;
		t->BaudRate = _BAUD_T12000;
		ax->nTxBits = 5;
		}
	    else if(rate & 0x0040) {		/*----- 9600 bps Trellis -----*/
		t->RateE    = 0x89df;
		t->BaudRate = _BAUD_T9600;
		ax->nTxBits = 4;
		}
	    else if(rate & 0x0200) {				  /*----- 7200 bps Trellis -----*/
		t->RateE    = 0x8b9f;
		t->BaudRate = _BAUD_T7200;
		ax->nTxBits = 3;
		}
	    }
	else if(rate & 0x040 ) {    /* 9600 bps */
	    t->RateE	= 0x88df;
	    t->BaudRate = _BAUD_Q9600;
	    ax->nTxBits = 4;
	    }
	else if(rate & 0x020 ) { /* 4800 bps */
	    t->RateE = 0x88bf;
	    t->BaudRate = _BAUD_Q4800;
	    ax->nTxBits = 2;
	    }
	else {
	    t->RateE = 0x88bf;
	    t->BaudRate = _BAUD_Q4800;
	    ax->nTxBits = 2;
	    TRACE1("Mist: TxSet(4800)\n");
	    }
	/*----- } -----*/
   /*----------------------------------------------------------- Called -----*/
    /*----- else { -----*/
	/*----- if(t->RateR & 0x020)  t->RateE = 0x88bf; t->BaudRate = _BAUD_Q4800; -----*/
	/*----- if(t->RateR & 0x040)  t->RateE = 0x88df; t->BaudRate = _BAUD_Q9600; -----*/
	/*----- } -----*/
TRACE3(" t=%d TxBaudrate = %d\n",ax->DebugTimer,t->BaudRate);

}

/*=====================================================================*\
      Originate Mode ::  Scrambler Polynom x-18 ^ x-23
      Answer Mode    ::  Scrambler Polynom  x-5 ^ x-23
\*=====================================================================*/
static int ScramblerV32(int Initiator, TXFILTER *t, unsigned int six, int bitanz) {
    unsigned int six1;

    if ( Initiator == 0 )		/*----- ANSWER Mode -----*/
	{
	if(bitanz == 6) {   /*----- aufteilen fr 6 bit !!!!!! -----*/
	    t->ScramBuf =  t->ScramBuf << 3;
	    six1 = (( t->ScramBuf >> 5) ^ ( t->ScramBuf >> 23) ^ (six>>3) ) & ( (1 << 3) - 1);
	    t->ScramBuf =  t->ScramBuf | six1;
	    t->ScramBuf =  t->ScramBuf << 3;
	    six = (( t->ScramBuf >> 5) ^ ( t->ScramBuf >> 23) ^ (six&7) ) & ( (1 << 3) - 1);
	    t->ScramBuf =  t->ScramBuf | six;
	    return (six1<<3) + six;
	    }
	else {
	    t->ScramBuf =  t->ScramBuf << bitanz;
	    six = (( t->ScramBuf >> 5) ^ ( t->ScramBuf >> 23) ^ six) & ( (1 << bitanz) - 1);
	    t->ScramBuf =  t->ScramBuf | six;
	    }
	}
    else
	{
	t->ScramBuf =  t->ScramBuf << bitanz;
	six = (( t->ScramBuf >> 18) ^ ( t->ScramBuf >> 23) ^ six) & ( (1 << bitanz) - 1);
	t->ScramBuf =  t->ScramBuf | six;
	}
    return six;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static	int    TxV32_Scram ( MODEMS *ax,TXFILTER *t, int sex )
{
    int      DY1, DY2,T2, T3;
    int n_sended = 0;

    switch(t->BaudRate)
	{
	/*--------------------------------------------------------------------*/
	case _BAUD_T14400:
	    sex = sex & 0x3f;
	    sex = ScramblerV32(ax->Initiator,t ,sex , 6);
	    /*----- Differential Encoder( 2 MS-Bits ) ------------------*/
	    t->DY1 = (DIFFC[ ((sex>>2) & 0xc) | t->DY1 ]) ;
	    sex = ( sex & 0x0f ) | (t->DY1<<4)	| ( t->r1 << 6 );
	    if (sex<0 || sex > 127) TRACE1("\n„hemm14400\n");
	    sex = ( REVBYTE[sex] >> 1 );
	    n_sended = TxIQ_2400(ax,t,V32_TxTrel14400[sex][0],V32_TxTrel14400[sex][1]);
	    break;
	/*--------------------------------------------------------------------*/
	case _BAUD_T12000:
	    sex = sex & 0x1f;
	    sex = ScramblerV32(ax->Initiator,t ,sex , 5);
	    /*----- Differential Encoder( 2 MS-Bits ) ------------------*/
	    t->DY1 = (DIFFC[ ((sex>>1) & 0xc) | t->DY1 ]) ;
	    sex = ( sex & 0x07 ) | (t->DY1<<3)	| ( t->r1 << 5 );
	    if (sex<0 || sex > 63) TRACE1("\n„hemm12000\n");
	    sex = ( REVBYTE[sex] >> 2 );
	    n_sended = TxIQ_2400(ax,t,V32_TxTrel12000[sex][0],V32_TxTrel12000[sex][1]);
	    break;
	/*--------------------------------------------------------------------*/
	case _BAUD_T9600:
	    sex = sex & 0xf;
	    sex = ScramblerV32(ax->Initiator,t ,sex , 4);
	    /*----- Differential Encoder( 2 MS-Bits ) ------------------*/
	    t->DY1 = (DIFFC[ ((sex) & 0xc) | t->DY1 ]) ;
	    sex = ( sex & 0x03 ) | (t->DY1<<2)	| ( t->r1 << 4 );
	    if (sex<0 || sex > 31) TRACE1("\n„hemm9600\n");
	    sex = ( REVBYTE[sex] >> 3 );
	    n_sended = TxIQ_2400(ax,t,V32_TxTrel9600[sex][0],V32_TxTrel9600[sex][1]);
	    break;

	/*--------------------------------------------------------------------*/
	case _BAUD_T7200:
	    sex = sex & 0x7;
	    sex = ScramblerV32(ax->Initiator,t ,sex , 3);
	    /*----- Differential Encoder( 2 MS-Bits ) ------------------*/
	    t->DY1 = (DIFFC[ ((sex<<1) & 0xc) | t->DY1 ]) ;
	    sex = ( sex & 0x01 ) | (t->DY1<<1)	| ( t->r1 << 3 );
	    if (sex<0 || sex > 15) TRACE1("\n„hemm7200\n");
	    sex = ( REVBYTE[sex] >> 4 );
	    n_sended = TxIQ_2400(ax,t,V32_TxTrel7200[sex][0],V32_TxTrel7200[sex][1]);
	    break;
	/*--------------------------------------------------------------------*/
	case _BAUD_Q9600:
	    sex = sex & 0xf;
	    sex = ScramblerV32(ax->Initiator,t ,sex , 4);
	    /*----- Differential Encoder( 2 MS-Bits ) ------------------*/
	    t->DY1 = (DIFFC_Quam[ ((sex) & 0xc)>>2][t->DY1]) ;
	    sex = ( sex & 0x03 ) | (t->DY1<<2);

	    if (sex<0 || sex > 15) TRACE1("\n„hemmQ9600\n");
	    n_sended = TxIQ_2400(ax,t,V32_TxQuam9600[sex][0],V32_TxQuam9600[sex][1]);
	    return n_sended;	   /*----- nix mehr zu tun !!!!  -----*/
	/*--------------------------------------------------------------------*/
	case _BAUD_Q4800:
	    sex = sex & 0x3;
	    sex = ScramblerV32(ax->Initiator,t ,sex , 2);
	    /*----- Differential Encoder( 2 MS-Bits ) ------------------*/
	    n_sended = TxABCD( ax,t,DiffSig48[sex][t->DY1]);
	    t->DY1 =  DIFFC_Quam[(sex)][ t->DY1]  ;

	    if (sex<0 || sex > 3) TRACE1("\n„hemmQ4800\n");
	    return n_sended;
	default:
		break;
	}

	/*--------------------------- Register updaten fr Trellis coder -----*/
	DY1 = ( t->DY1 >> 1 ) & 0x01;
	DY2 = ( t->DY1 ) & 0x01;
	T2  = t->r2;
	T3  = t->r3;
	t->r3 = t->r1;
	t->r2 = (  T3 ^ ( DY1 ^ DY2) ^ (t->r1 & (t->r2 ^ DY2)) );
	t->r1 = (( T2 ^   DY2 ) ^ ( DY1 & t->r1 ) );

   return n_sended;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void TxV32init(MODEMS *ax) {

    TXFILTER *t = &ax->ms.v32.tx2400;

    memset(t,0,sizeof(TXFILTER));

    t->Cindex = 20;			 /*----- bei 80 er Sinustabelle -----*/

    t->RateR = ax->ms.v32.RateRmax ;
    t->RateE = (unsigned short)(t->RateR | 0xf);

    if(ax->Initiator )	ax->ms.v32.RateR2 = t->RateR;
    else {
	ax->ms.v32.RateR1 = t->RateR;
	ax->ms.v32.RateR3 = t->RateR;
	}

    t->BaudRate = ax->MaxBaudRate;

TRACE2(" Rate=%x ",t->RateR);
return;
}


/*=====================================================================*\
\*=====================================================================*/
void	SetModemV32( MODEMS *ax ,int Answertone)
{
/*---------------------------------------------------------------------*/
	ax->ms.v32.RateRmax = getRateR(ax->MaxBaudRate);
	TxV32init(ax);

	ax->txTRAINPHASE = 0;
	/*----- ax->rxTRAINPHASE = _GOT_AAA; -----*/
	ax->EchoRD = 0;
	ax->EchoWR = 0;
	ax->EchoWR = 0;
	ax->TimeNT = 0;
	ax->TimeNT = 0;
	ax->TimeFIFO = 0;

	RxV32init(ax);

	if(ax->Initiator) {
	    TRACE1(" SetV32initiator ");
	    ax->TXFUNK	     = TxV32_AAACC;
	    ax->RXFUNK	     = RxV32_ACCA;
	    ax->txTRAINPHASE = 0;
	    }
	else {
	    TRACE2(" SetV32answer Answertone =%d",Answertone);
	    if(Answertone) ax->TXFUNK = TxVAnswerTone;
        else           ax->TXFUNK = TxV32_ACCA;
	    ax->RXFUNK	     = RxV32_AAACC;
	    }
	ax->ModemTimer = 45000;
}

/*---------------------------------------------------------------------------*\
	     fastfallback routine Caller
\*---------------------------------------------------------------------------*/
void TxV32FastFallBackCaller(MODEMS *ax) {	/*----- gleich weiter -----*/
    int di;
    TXFILTER *t = &ax->ms.v32.tx2400;

    if( AQDataFILL( ax )  > nFIFOSIZE ) return ;

    while (AQDataFILL( ax )  < nFIFOSIZE)
	{
	switch( t->TxPNR )
	  {
	  case 0 : t->TxPNR  = 1;

		   t->BaudRate = _BAUD_Q4800;
		   ax->nTxBits = 2;
		   t->TxDataLen = 56;
		   TRACE3(" t=%d Fastfallback: A(%d)\n",ax->DebugTimer,t->TxDataLen);
	  /*------------------------------------------------------ AA -----*/
	  case 1 : while( t->TxDataLen )
		   { if( AQDataFILL( ax )  > nFIFOSIZE ) return;
		     TxIQ_2400(ax,t,-6,-2);	    /*----- A -----*/
		     t->TxDataLen--;
		   }
		   t->TxDataLen      = 8;
		   TRACE3(" t=%d ->TxC(%d)\n",ax->DebugTimer,t->TxDataLen);
		   t->TxPNR  = 2;
	  /*------------------------------------------------------ CC -----*/
	  case 2 : while( t->TxDataLen )
		   { if( AQDataFILL( ax )  > nFIFOSIZE ) return;
		     TxIQ_2400(ax,t,6,2);	  /*----- A -----*/
		     t->TxDataLen--;
		   }
		   /*---------------------------------------------------------*/
		   /*------------------ Fastretrain vom Gegner gefordert -----*/
		   if(ax->rxTRAINPHASE == _GOT_R4) {
			t->TxDataLen	  = 64;
			t->TxPNR  = 3;
			t->Count = 0;
			TRACE3(" t=%d ->TxR4(%d)\n",ax->DebugTimer,t->TxDataLen);
 /*----- xxxx mb Testen !!!!!! -----*/
t->RateR = ax->ms.v32.RateR5;
			}
		   /*------------------ Fastretrain selbst initiiert ---------*/
		   else {
			t->TxDataLen	  = 48000;
			TRACE3(" t=%d ->TxR4(%d)\n",ax->DebugTimer,t->TxDataLen);
			t->TxPNR  = 3;
			t->Count = 0;
/*----- gewnschte baudrate via R4 -----*/
t->RateR = 0x8ff0;
ax->ms.v32.RateR4 = t->RateR;
/*----- ax->ms.v32.RateR3 = t->RateR; -----*/
ax->txTRAINPHASE = _SendeR4;
		   }
		   /*---------------------------------------------------------*/
	  /*------------------------------- RateSignal senden bis ....	-----*/
	  case 3 : while( t->TxDataLen )
		   { if( AQDataFILL( ax )  > nFIFOSIZE ) return;
		     di =(int) ( t->RateR >> t->Count ) & 0x03 ;   /*--- dibis von unten rauf ---*/
		     if (di==1 || di==2) di = di ^ 0x03;  /* bits tauschen */

		     di = ScramblerV32(ax->Initiator,t,di,2);
		     /*----- diff. Encoder -----*/
		     TxABCD(  ax,t,DiffSig48[di][t->DY1]);
		     /*----- prev. Output -----*/
		     t->DY1    =  DIFFC_Quam[di][t->DY1]  ;
		     t->TxDataLen --;

		     t->Count += 2;
		     if(t->Count > 14) {   /*----- Abbruch hier m”glich -----*/
			t->Count = 0;
			/*----- sebst initiert oder gefordert zusammen !!!! --*/
			if((ax->rxTRAINPHASE == _GOT_R5) ||
			    (ax->rxTRAINPHASE == _GOT_R4 && !t->TxDataLen)) {
			    t->TxDataLen	     = 8;
			    t->Count = 0;  /*----- fr encoder -----*/
			    t->TxPNR  = 7;

ax->ms.v32.RateR3 = (unsigned short)(ax->ms.v32.RateR4 & ax->ms.v32.RateR5);

			    TxSetBaudRate(ax,t);
			    TRACE3(" t=%d TxV7(%d)",ax->DebugTimer,t->TxDataLen);
			    TRACE2(" TxE=%x\n",t->RateE);
			    ax->TXFUNK = TxV32Train;
			    TxV32Train(ax);
			    return;
			    }
		    }
		   }
	       MODEMfinishNoCarrier(ax);
	       return;
	       }
	}
}
#ifdef _SOLO
/*=====================================================================*\
\*=====================================================================*/
int    tttSetModemV32( MODEMS *ax )
{
/*---------------------------------------------------------------------*/
	/*----- if( ax->DataBits == 8 ) -----*/
		/*----- ax->getB = ax->Parity ? getByte8E : getByte8N; -----*/
	/*----- else	ax->getB = ax->Parity ? getByte7E : getByte7N; -----*/

/*---------------------------------------------------------------------*/

	TxV32init(ax);
	ax->txTRAINPHASE = 0;
	ax->TXFUNK	 = TxV32Train;


	/*----- ax->ms.v32.tx2400.RateR = ax->ms.v32.RateR2 ; -----*/


	/*----- ax->TXFUNK	 = TxV32_AAACC; -----*/
}
#endif
