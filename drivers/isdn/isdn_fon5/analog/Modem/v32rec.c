/*----------------------------------------------------------------------------*\
*
*   MODUL	 v32rec.c  :::	V32.bis Modem Receiver Part
*
*   Created	:   00.00.1998	by  mb
*   Last Change :   30.01.1998	Fastretrain Initiator funktioniert jetzt
*
\*----------------------------------------------------------------------------*/
#include <math.h>

#include <string.h>
#include <stdio.h>

#include "modems.h"
#include "fdebug.h"
#include "rxv32.h"
#include "rxdebug.h"
#include "v32decod.h"

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void V32PhiSync		 (RXV32 *RxV);
static void V32getTrainingDecIQ  (RXV32 *RxV,int di);
static int  V32DeScrambler	 ( unsigned long *sc, int six, int bitanz, int mode);
static void RxSetBaudrate	 (MODEMS *ax,RXV32 *RxV);

static void V32TrainAC		 ( MODEMS *ax,RXV32 *RxV);
static void V32TrainEqualizer	 ( MODEMS *ax,RXV32 *RxV);
static void V32TrainRSignal	 ( MODEMS *ax,RXV32 *RxV);
static void V32RxData		 ( MODEMS *ax, RXV32 *r );
#define myabs(x) ((x)>0 ? (x) : (-(x)))
/*----------------------------------------------------------------------------*/
static int const  V32_REVDI[4] = { 0, 2, 1, 3};

/*---------------------------------------------------------------------------*\
	       Differential Quadrant Coding fr 9600 Baud
\*---------------------------------------------------------------------------*/
int const V32_OUTDI[4][4] = {
   /*- 0 / 0 ð	  0  -*/	  1 ,
   /*- 0 / 1 ð	  1  -*/	  3 ,
   /*- 0 / 2 ð	  2  -*/	  0 ,
   /*- 0 / 3 ð	  3  -*/	  2 ,

   /*- 1 / 0 ð	  4  -*/	  0 ,
   /*- 1 / 1 ð	  5  -*/	  1 ,
   /*- 1 / 2 ð	  6  -*/	  2 ,
   /*- 1 / 3 ð	  7  -*/	  3 ,

   /*- 2 / 0 ð	  8  -*/	  3 ,
   /*- 2 / 1 ð	  9  -*/	  2 ,
   /*- 2 / 2 ð	 10  -*/	  1 ,
   /*- 2 / 3 ð	 11  -*/	  0 ,

   /*- 3 / 0 ð	 12  -*/	  2 ,
   /*- 3 / 1 ð	 13  -*/	  0 ,
   /*- 3 / 2 ð	 14  -*/	  3 ,
   /*- 3 / 3 ð	 15  -*/	  1 };


/*---------------------------------------------------------------------------*\
	    Diffenc fr quam
\*---------------------------------------------------------------------------*/
static int V32DiffEnc ( RXV32 *RxV ) {
int d1,d2;
    /*----- prev. Output -----*/
    d1	     = RxV->Signr >> 2; /*----- ersten beiden Bits rausbrechen	-----*/
    d2	     = RxV->DIP;
    RxV->DIP = d1;
    return ( V32_OUTDI[d1][d2] ) ;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static unsigned short getMaxConnectRate(long qual) {
    unsigned short R;
    R = 0xFFFF;
    if(qual > 25000l) R &= 0x88b0;	    /*----- max 4800 -----*/
    else if(qual > 18000l) R &= 0x8bb0;     /*----- max 7200 trell  -----*/
    else if(qual > 15000l) R &= 0x8bf0;     /*----- max 9600 trell  -----*/
    else if(qual > 10000l) R &= 0x8ff0;     /*----- max 12000 trell -----*/
    else  R &= 0x9ff0;			    /*----- max 14400 trell -----*/
    return R;
}


/*=====================================================================*\
 Traindescrambler Vorbesetzung : 0x0l  "0000 0000 0000 0000 0000 000"
	Pr„ambel fr adaptiven Equalizer / xxx Signale
\*=====================================================================*/
static int trainSegV32	   ( unsigned long *descram, int di, int MODEM_MODE )
{
    int dibit;

    if ( (MODEM_MODE &1) ==1  ) 	      /*----- ANSWER Mode -----*/
	dibit	 = (int) ((( *descram >>  3 ) ^ ( *descram >> 21 ) ^ di ) & 0x03 );
    else				   /*----- ORIGINATE Mode -----*/
	dibit	 = (int) ((( *descram >> 16 ) ^ ( *descram >> 21 ) ^ di ) & 0x03 );

    *descram = ( *descram << 2 ) | dibit;

 return( dibit );
}

/*=====================================================================*\
      Originate Mode ::  Scrambler Polynom x-18 ^ x-23
      Answer Mode    ::  Scrambler Polynom  x-5 ^ x-23
\*=====================================================================*/
static int V32DeScrambler( unsigned long *sc, int six, int bitanz, int mode) {
    unsigned long sixl;
    /*----- unsigned long sixl1; -----*/

    if ( mode == _INITIATOR ) { 	 /*----- ANSWER Mode Sendesignal -----*/
	if(bitanz != 6 ) {
	    *sc =  *sc << bitanz;
	    sixl =(( *sc >> 5l) ^ ( *sc >> 23l) ^ (unsigned long)six) & ( (1l << bitanz) - 1l);
	    *sc =  *sc | (unsigned long)six;
	    }
	else {	    /*----- 2 * aufteilen fr bitanz = 6 !!!!!!!! ------------*/
	    *sc =  *sc << 3l;
	    sixl =(( *sc >> 5l) ^ ( *sc >> 23l) ^ ((unsigned long)six >> 3)) & ( (1l << 3l) - 1l);
	    *sc =  *sc | ((unsigned long)six >> 3);
	    *sc =  *sc << 3l;
	    sixl = (sixl << 3l);
	    sixl += (( *sc >> 5l) ^ ( *sc >> 23l) ^ (unsigned long)(six)) & ( (1l << 3l) - 1l);
	    *sc =  *sc | ((unsigned long)six & 7l);
	    }
	}
    else {
	*sc =  *sc << bitanz;
	sixl =(( *sc >> 18) ^ ( *sc >> 23) ^ (unsigned long)six) & ( (1l << bitanz) - 1);
	*sc =  *sc | (unsigned long)six;
	}
    return (int)sixl;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned short getRateR(int BaudRate) {
    unsigned short R;
    switch(BaudRate) {
	case _BAUD_Q4800:
	     R = 0x88b0;  /*----- wie zyxel -----*/
	     break;
	case _BAUD_Q9600:
	     R = 0x88f0;
	     break;
	case _BAUD_T7200:
	     R = 0x8bb0;
	     break;
	case _BAUD_T9600:
	     R = 0x8bf0;
	     break;
	case _BAUD_T12000:
	     R = 0x8ff0;
	     break;
	case _BAUD_T14400:
	     R = 0x9ff0;
	     break;
	default: R=0x0000;
	}
return R;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void	RxV32init(MODEMS *ax) {
    RXV32 *r = &ax->ms.v32.rV32;
    TRACE3(" t=%d RxV32init (Maxbaudrate=%d)\n",ax->DebugTimer,ax->MaxBaudRate);
    memset(r,0,sizeof(RXV32));
    r->BaudRate = _BAUD_Q4800;	  /*----- immer mit 4800 anfangen !!! -----*/
    ax->nRxBits = 2;
    r->PSLFLAG = -1;
    r->b2400.locked = 0;
    r->Sindex	     = 0;
    r->DeltaModPhase = 18;
    r->b2400.DiffAbtast  = 60;
    r->b2400.tAbtast  = 60;
    r->b2400.AGC_Val = 1000;
    r->HighSpeed = NULL;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void	RxV32Training	(MODEMS *ax, unsigned char *fifo,int fifolen) {
    int x2400;
    int RxData,*kkk;
    RXV32 *r = &ax->ms.v32.rV32;
    kkk = (int *) fifo;
for(r->fifocount=0;r->fifocount < fifolen;r->fifocount++)
    {
    /*----------------------------------------------------- Anfang 8 kHz -----*/
#ifndef _SOLO
    RxData = revPCMtab[(int)*fifo];		/*----- pcm data -----*/
    fifo ++;
#else
    RxData = *kkk; kkk++;			/*----- integer data !!! -----*/
#endif

    /*---------------------------------------------------- EchoKanzel!!! -----*/
#ifndef _SOLO
    RxData = RxData - IntEchoCancel(ax);
    if(++ax->EchoRD>(_ECHOBUFLEN-1)) ax->EchoRD = 0;
#endif
    /*---------------------------------------------------- Demodulator	-----*/
    memcpy(r->IQArray,r->IQArray+1,33*sizeof(int));
    r->IQArray[16]  =  (RxData * SinTab80[r->Sindex]);
    r->IQArray[33]  =  (RxData * CosTab80[r->Sindex]);
    r->Sindex += r->DeltaModPhase;
    if(r->Sindex >= 80) r->Sindex -= 80;

    /*----------------------------------------------------- BaudFilter -------*/
    x2400 = BaudFilter2400(&r->b2400,r->IQArray[16], r->IQArray[33]);

    /*------------------------------------------------- V32 Carrier ? -----*/
    if(r->HighSpeed == NULL) {
	if(ModemDetect(3000,RxData,r->FilterArr3000) > 25) {
	    r->HighSpeed = ( void (*)( void *, struct rxv32 * ))V32TrainAC;
	    r->RX_PNR = 0;
	    if( ax->rxTRAINPHASE == _SearchV32 ) ax->rxTRAINPHASE = _GOT_V32sigANS;
	    TRACE2(" t=%d 3000 Hz\n",ax->DebugTimer);
	    }
	continue;
	}

    r->b2400.tAbtast -= 18;

    /*----------------------------------------------------- BaudClock -------*/
    BaudClock2400(&r->b2400,x2400);

    /*-------------------------------------------------------------- AGC -----*/
    if(r->HighSpeed == ( void (*)( void *, struct rxv32 * ))V32TrainAC && r->b2400.locked == 0)
				r->b2400.SigAmpl += myabs(RxData);
    r->IQArray[16] = (r->IQArray[16] * r->b2400.AGC_Val) >> 20;
    r->IQArray[33] = (r->IQArray[33] * r->b2400.AGC_Val) >> 20;

    /*--------------------------------------------- grafische Ausgabe IQs ----*/
#ifdef _DEBUG_GRAF
    { float dt; int flag; int l;
    flag = 1;
    if(GraphLine)  {
	for (l=0;l<18;l++) {
	    dt = (float)l/18.0f;
	    RxFilter2400(&r->RecI,&r->RecQ,l,&r->IQArray[0]);
	    if(l >= r->b2400.tAbtast)  flag = 2;
	    lineiq( (double)r->RecI/_SkaleIQ, (double)r->RecQ/(double)_SkaleIQ, flag );
/*----- fprintf(fpDEBUG,"iqs =  %f %f ",(double)r->RecI/_SkaleIQ, (double)r->RecQ/(double)_SkaleIQ); -----*/
	    }
	}
    if(r->HighSpeed != V32TrainAC ) GraphLine=0;
    }
#endif
    /*--------------------------------------------- Decimation auf 2400 Hz ---*/
    if(r->b2400.tAbtast < 18) {
	/*------------------------------------------------------ filtern -----*/
	RxFilter2400(&r->RecI,&r->RecQ,r->b2400.tAbtast,&r->IQArray[0]);
	r->b2400.tAbtast += r->b2400.DiffAbtast;

	if(r->HighSpeed == ( void (*)( void *, struct rxv32 * ))V32TrainAC) dispIQ((double)r->RecI/_SkaleIQ, (double)r->RecQ/_SkaleIQ, 4);

	if( !r->b2400.locked ) continue; /*--- falls carrier & baudclock not ok ---*/

	/*-------------------------------------------- AAACC oder ACCA ? -----*/
	/*----- countAAACC ACCA bleiben immer < 15 w„hrend V32 Signal --------*/
	/*----- -> Sicherheitsabstand wegen fast retrain >> 56+15 ------------*/
	/*----- test auf fastretrain in highspeed nicht ber CountACCA -------*/
	if(r->HighSpeed != ( void (*)( void *, struct rxv32 * ))V32TrainAC) {
	  TestACCA(r);
	  if(ax->Initiator) {
	    if(r->CountACCA == 25) {
		TRACE2(" t=%d 25*ACCA detected\n",ax->DebugTimer);
		r->BadSignalCount = 1;	/*-----  !!!!!! output verhindern -----*/
		}

	    /*---------------------------------------------- fast Retrain ??? ----*/
	    if(r->BadSignalCount && r->CountACCA == 0) {
		TRACE2("fastretrain BSC=%d????",r->BadSignalCount);
		if((r->BadSignalCount > (50 - 25)) && r->BadSignalCount < (60 - 25) )
		    {
		    TRACE3(" t=%d fastretrain bei %d!!!\n",ax->DebugTimer,25 + r->BadSignalCount);
		    ax->rxTRAINPHASE = _GOT_FastRetrainInitiator;
		    r->SignalQual = 0;
		    r->BadSignalCount = 0;
		    r->HighSpeed = ( void (*)( void *, struct rxv32 * ))V32TrainRSignal;
		    r->RX_PNR = 0;
		    r->count = 0;

		    r->BitBuffer = 0xffff;
		    r->RateSig	 = 0;
		    r->DIP = 0;   /*----- Init Diff-Decoder -----*/
		    r->BaudRate = _BAUD_Q4800;

            debug_Taste("xxx");
		    clear(4);
		    }
		}

	    if(r->CountACCA > 128) {	 /*---- INITIATOR retrain !!!! ---*/
		TRACE2(" t=%d 128*ACCA detected\n",ax->DebugTimer);
#ifndef _SOLO
		/*------------------------------------------------------------*/
		/*----------------------------------------- 1 * Fallback -----*/
		/*------------------------------------------------------------*/
		/*----- switch (ax->MaxBaudRate) { -----*/
		    /*----- case _BAUD_T14400: ax->MaxBaudRate = _BAUD_T12000;	break; -----*/
		    /*----- case _BAUD_T12000: ax->MaxBaudRate = _BAUD_T9600;	break; -----*/
		    /*----- case _BAUD_T9600:  ax->MaxBaudRate = _BAUD_T7200;	break; -----*/
		    /*----- default:	       ax->MaxBaudRate = _BAUD_Q4800;	break; -----*/
		    /*----- } -----*/
		ax->ms.v32.RateRmax = getRateR(ax->MaxBaudRate);
		ax->TXFUNK = TxV32_AAACC;
#endif
		ax->txTRAINPHASE = _SendeAAACC;
		ax->ms.v32.tx2400.TxPNR = 0;
		ax->RXFUNK = RxV32_ACCA;
		RxV32init(ax);
		return;
		}
	    }
/*-------------------------- not tested -------------------------------------*/
/*-------------------------- not tested -------------------------------------*/
/*-------------------------- not tested -------------------------------------*/
/*-------------------------- not tested -------------------------------------*/
/*-------------------------- not tested -------------------------------------*/
	else {
	    if(r->CountAAACC == 26) {
		TRACE3(" t=%d 26*AAA detected qual=%d\n",ax->DebugTimer,r->SignalQual);
		r->BaudRate = _BAUD_Q4800;
		r->count = 0;
		r->HighSpeed = ( void (*)( void *, struct rxv32 * ))V32TrainRSignal;
		r->RX_PNR = 0;
		r->count = 0;
		r->BitBuffer = 0xffff;
		r->RateSig   = 0;
		r->DIP = 0;   /*----- Init Diff-Decoder -----*/
		ax->nRxBits = 2;
		debug_Taste("xxx");

   //r->BadSignalCount = 1;  /*-----  !!!!!! output verhindern -----*/
		}
	    if(r->CountAAACC > 128) {	  /*---- Answer retrain !!!! ---*/
		TRACE3(" t=%d 128*AAA detected qual=%d\n",ax->DebugTimer,r->SignalQual);
#ifndef _SOLO
		ax->TXFUNK = TxV32_ACCA;
#endif
		ax->txTRAINPHASE = _SendeACCA;
		ax->ms.v32.tx2400.TxPNR = 0;
		ax->RXFUNK = RxV32_AAACC;
		RxV32init(ax);
		return;
		}
	    }
/*-------------------------- not tested -------------------------------------*/
/*-------------------------- not tested -------------------------------------*/
/*-------------------------- not tested -------------------------------------*/
	  }
	/*---------------------------------------------- Phasenkorrektur -----*/
	PhiMult(&r->RecI,&r->RecQ,360-r->drehindex);

	/*----------------------------------------------- Equalizerbuffer ----*/
	memcpy(r->UUiq,r->UUiq+1,(2*_EqzLen-1)*sizeof(int));
	r->UUiq[ _EqzLen-1 ] = r->RecI;
	r->UUiq[2*_EqzLen-1] = r->RecQ;

	/*--------------------------------- I Q s und auswerten berechnen ----*/
	if( r->HighSpeed != NULL )
	    r->HighSpeed(ax,r); /*----- Highspeed -----*/

	/*------------------------------------------------ Ende 2400 Hz ------*/
	debug_Taste(NULL);
	}
    /*------------------------------------------------------- Ende 8 kHz -----*/
    }

    /*------------------------------------------------------------------------*/
    /*---------------------------------------------- Retraining jetzt ?? -----*/
    /*------------------------------------------------------------------------*/
    if(ax->Initiator) {
	if(ax->txRETRAIN > ax->TimeNT + 128) {
	    TRACE2(" t=%d ->RxACCA\n",ax->DebugTimer);
	    ax->ModemTimer = 20000;
	    RxV32init(ax);
	    ax->RXFUNK = RxV32_ACCA;
	    ax->rxTRAINPHASE = _GOT_V25Signal;
	    ax->EchoRD =  ax->EchoWR = ax->EchoLRN = 0;
	    ax->TimeNT =  ax->TimeMT = ax->TimeFIFO = 0;
	    ax->txRETRAIN = 0;
	    }
	}
    else {
	if(ax->txRETRAIN > ax->TimeMT + 128) {
	    TRACE2(" t=%d ->rxAAACC\n",ax->DebugTimer);
	    RxV32init(ax);
	    ax->RXFUNK = RxV32_AAACC;
	    ax->rxTRAINPHASE = _GOT_V25Signal;
	    ax->EchoRD =  ax->EchoWR = ax->EchoLRN = 0;
	    ax->TimeNT =  ax->TimeMT = ax->TimeFIFO = 0;
	    ax->txRETRAIN = 0;
	    }
	}
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void PhaseSync_Init( RXV32 *RxV ) {
int tmp;

    if(RxV->PSLFLAG==-1)			      /*-- nimm A zum Test --*/
	{
	tmp =  (int)XYtoPHI(RxV->Yi,RxV->Yq) -  198 ; /* 198ø */
	if (tmp <   0 ) tmp += 360;
	if (tmp >  359) tmp -= 360;

	RxV->drehindex = tmp;
	RxV->PSLFLAG=0;
	return;
	}

    if(RxV->PSLFLAG==0)
	{
	tmp = (int)XYtoPHI(RxV->Yi,RxV->Yq);
	if (tmp <  0)  tmp += 360;
	if (tmp > 359) tmp -= 360;

	if ( tmp < (198 + 45) ) 	 /*----- dann wars doch A -----*/
	    {
	    tmp -= 198; 		      /*----- Differenz zum A -----*/
	    RxV->drehindex += tmp;

	    RxV->Signr = 1;
	    RxV->PSLFLAG=1;
	    }
	else
	    {					    /*----- Es war ein B -----*/
	    tmp = tmp - 288;
	    RxV->drehindex += tmp / 2;	/*----- mitteln -----*/
	    RxV->PSLFLAG=1;
	    }

/*----- RxV->drehindex += 25;	-----*//*----- st”rung -----*/
	 }

	if (RxV->drehindex <  0 )  RxV->drehindex += 360;
	if (RxV->drehindex >  359) RxV->drehindex -= 360;

	RxV->PhaseErrorOld = 20 * RxV->drehindex;
}

/*---------------------------------------------------------------------------*\
		      Phasensynchronisation
\*---------------------------------------------------------------------------*/
static void V32PhiSync(RXV32 *RxV) {
    int tmp1;
    if( RxV->PSLFLAG != 1 ) PhaseSync_Init(RxV);
    else
	{
	tmp1 = (int)XYtoPHI(RxV->Yi,RxV->Yq) -  RxV->DecPhi;

	if (tmp1 <= -179)  tmp1 += 360;
	if (tmp1 >    179) tmp1 -= 360;

	RxV->PhaseErrorOld += tmp1;
	if(RxV->PhaseErrorOld >= 7200) RxV->PhaseErrorOld -= 7200;
	if(RxV->PhaseErrorOld < 0) RxV->PhaseErrorOld += 7200;

	RxV->drehindex = RxV->PhaseErrorOld/20;  /*----- korrigieren -----*/

	if (RxV->drehindex < 0)   RxV->drehindex += 360;
	if (RxV->drehindex >  359) RxV->drehindex -= 360;
	}
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void V32TrainAC(MODEMS *ax,RXV32 *r) {

    /*------------------------------------------------------------------------*/
    /*------------------------------------------------------------------------*/
    /*------------------------------------------------------------------------*/
    /*----------------------------------------------- Auswertung I Q  ----*/
    r->Yi = r->RecI;
    r->Yq = r->RecQ;
    dispIQ((double)r->Yi/_SkaleIQ, (double)r->Yq/_SkaleIQ, 2);
    DecisionV32(r);

TRACE_BOX3("TrainAC: %3.3d",r->RX_PNR,1);
TRACE_BOX3("count = %5.5d",r->count,4);

    switch( r->RX_PNR )
	{
	/*--------------------------------------------------------------------*/
	/*-------------------- Warte auf Synchronisation Baudclock -----------*/
	/*--------------------------------------------------------------------*/
	case 0:
		     /*----- Achtung: auf locked wird in Baudclock gesetzt -----*/
	    if(r->b2400.locked) {
		r->RX_PNR = 1;
		}
	    else { r->count++; break; } 	/*----- !!!!! -----*/

	/*--------------------------------------------------------------------*/
	/*-------------------------------------------- 256 Sig	ABABAB -------*/
	/*--------------------------------------------------------------------*/
	case 1: 		     /*===== looking for TrainSeg = 3 =====*/

	    V32PhiSync(r);

	    /*---------------------------------------- Warte bis PHiSync -----*/
	    if (r->PSLFLAG != 1) { r->count = r->LastSignr = 0; break; }

	    /*---------------------------------------- Z„hle ABs -------------*/
	    if	    ( r->Signr == 1 && r->LastSignr == 5) r->count++;
	    else if ( r->Signr == 5 && r->LastSignr == 1) r->count++;
	    else {
		if(r->count > 90 ) {   /*----------------------- Ende AB -----*/
		    TRACE3(" t=%d  (%d ABs ) V32!!\n",ax->DebugTimer,r->count);
		    r->RX_PNR = 2;
		    r->count = -15;
		    debug_Taste("xxx");
		    break;
		    }
		else r->count = 0;
		}
	    r->LastSignr = r->Signr;
	    break;

	/*--------------------------------------------------------------------*/
	/*------------------------------------------------ 16 Sig CDCD -------*/
	/*--------------------------------------------------------------------*/
	case 2:
	    r->count++;
		if( r->count == _EqzDelay)  /*----- Delay fr Adaption ----*/
		    {
		    r->RX_PNR = 0;
		    /*----- TRACE1("->RX4"); -----*/
		    r->count = 0;
		    r->HighSpeed = ( void (*)( void *, struct rxv32 * ))V32TrainEqualizer;
		    r->RX_PNR = 0;
		    }
	     break;
	/*--------------------------------------------------------------------*/
	/*------------------------------------------------- Default ----------*/
	/*--------------------------------------------------------------------*/
	default:   TRACE1(" Traincheck ???!!!\n"); break;

	}
}


/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void V32TrainEqualizer(MODEMS *ax,RXV32 *r) {
int di;
    /*------------------------------------------------------------------------*/
    /*------------------------------------------------------------------------*/
    /*------------------------------------------------------------------------*/

    Equalizer25(&r->Yi,&r->Yq, &r->Wi[0], &r->Wq[0], &r->UUiq[0]);
    dispIQ((double)r->Yi/_SkaleIQ, (double)r->Yq/_SkaleIQ, 2);
    DecisionV32(r);

TRACE_BOX3("EqzLrn:  %3.3d",r->RX_PNR,1);
TRACE_BOX3("count = %5.5d",r->count,4);
    /*------------------------------------------------------------------------*/
    r->count++;
    di = trainSegV32( &r->ScramBuf, 0x03 , ax->Initiator );
    if (r->count < 256) {				   /*----- 256 AC -----*/
	if(di & 2) di = 3;   /*----- A oder C -----*/
	else di = 0;
	}
    V32getTrainingDecIQ(r,di);

    if(r->count == 250)    debug_Taste("xxx");

    /*---------------------------- 2. Phase ----------------------------------*/
    if(r->count > 279 )  {
	TRACE_BOX2("EQZ LEARN   ",8);
	Change_EquKoef25( (r->Yi - 1024 * r->DecI),
			  (r->Yq - 1024 * r->DecQ),
			   200,
			   &r->Wi[0],&r->Wq[0],&r->UUiq[0]);
	debug_eqzk(r->Wi,r->Wq,25);
	}
    /*--------------------------- 1. Phase -----------------------------------*/
    else if(r->count < 250 )  {
	TRACE_BOX2("EQZ LEARN   ",8);
	Change_EquKoef25( (r->Yi - 1024 * r->DecI),
			  (r->Yq - 1024 * r->DecQ),
			   200,
			   &r->Wi[0],&r->Wq[0],&r->UUiq[0]);
	debug_eqzk(r->Wi,r->Wq,25);
	}
    else TRACE_BOX2("EQZ NIXLEARN",8);

    /*------------------------------------------------------------------------*/
    if(r->count > 1259)  /*----- Sicherheitsabstand -----*/
	{
	r->HighSpeed = ( void (*)( void *, struct rxv32 * ))V32TrainRSignal;
	r->RX_PNR = 0;
	r->count = 0;
	r->BitBuffer = 0xffff;
	r->RateSig   = 0;
	r->DIP = di;   /*----- Init Diff-Decoder -----*/
	TRACE3(" t=%d  EQZ learned Qual=%d -->RX6\n",ax->DebugTimer,r->SignalQual);
	TRACE_BOX2("EQZ LEARNED ",8);
	debug_Taste("xxx");
	}
}


/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void V32TrainRSignal(MODEMS *ax,RXV32 *r) {
int di;
    /*------------------------------------------------------------------------*/
    /*------------------------------------------------------------------------*/
    /*----------------------------------------------- Auswertung I Q  ----*/
    Equalizer25(&r->Yi,&r->Yq, &r->Wi[0], &r->Wq[0], &r->UUiq[0]);
    dispIQ((double)r->Yi/_SkaleIQ, (double)r->Yq/_SkaleIQ, 2);
    DecisionV32(r);
    V32PhiSync(r);


TRACE_BOX3("Rsig:    %3.3d",r->RX_PNR,1);
TRACE_BOX3("count = %5.5d",r->count,4);

    r->count++;

    di = V32DiffEnc( r );
    di = V32DeScrambler( &r->ScramBuf, di , 2 , ax->Initiator);
    di = V32_REVDI[di];

    r->BitBuffer =  (unsigned short) (r->BitBuffer >> 2);  /*--- von oben schieben ----*/
    r->BitBuffer |= (unsigned short)((di & 0x03) << 14);

    switch( r->RX_PNR )
	{
	/*--------------------------------------------------------------------*/
	/*------------------------------------- RateSignal decodieren --------*/
	/*--------------------------------------------------------------------*/
	case 0:
	    /*----------------------------------------------------------------*/
	    /*--------------------------  Teste Bits auf 1xxx1xxx1xxx0000 ----*/
	    /*----------------------------------------------------------------*/
	    if( (r->BitBuffer & 0x888f)==0x8880 )  {
		if(r->RateSig == r->BitBuffer && r->count == 8) {
		    /*--------------------------------------------------------*/
		    /*------------------------ 2 * RateR gefunden ! ----------*/
		    /*--------------------------------------------------------*/
		    TRACE2(" t=%d ->2*rate ok\n",ax->DebugTimer);
		    debug_Taste("xxx");
		    r->RX_PNR = 1;
		    r->count = 0;
		    //TRACE1(" ->RX7");
		    /*-------------------------------- Sender einschalten -----*/

		    if(ax->rxTRAINPHASE == _GOT_CAAC)
			{
			ax->rxTRAINPHASE = _GOT_R1Signal;
			ax->ModemTimer = 10000;  /*----- 5 sec ??!! -----*/
			ax->ms.v32.RateR1 = r->RateSig;
			TRACE3(" t=%d ->TxON:RxR=%x\n",ax->DebugTimer,r->RateSig);

			/*----- 32iTxV32init(ax,ax->Initiator,_BAUD_Q9600); -----*/
			/*----- ax->TXFUNK = TxV32Train; -----*/
			ax->TimeFIFO = (r->fifocount * 3)/10;
#ifndef _SOLO
			ax->RXFUNK = RxV32TrainEcho;
#endif
			}
		    /*----------------------------------- Sender Answer an ---*/
		    else if ( ax->rxTRAINPHASE == _GOT_V32sigANS )  {
			ax->rxTRAINPHASE = _GOT_R2Signal;
			ax->ModemTimer = 5000;	/*----- 1 sec ??!! -----*/
			ax->ms.v32.RateR2  = r->RateSig;
			ax->ms.v32.RateR3 &= r->RateSig;

			if(ax->ms.v32.RateR3 & 0x100 ) {    /* Trellis ? */
			    if (ax->ms.v32.RateR3 & 0x1000)   ax->ms.v32.RateR3 &= 0x9990;  /*----- t14400 -----*/
			    else if (ax->ms.v32.RateR3 & 0x0400)   ax->ms.v32.RateR3 &= 0x8d90;/*----- 12000 -----*/
			    else if (ax->ms.v32.RateR3 & 0x0040)   ax->ms.v32.RateR3 &= 0x89d0;/*----- 9600 -----*/
			    else if (ax->ms.v32.RateR3 & 0x0200)   ax->ms.v32.RateR3 &= 0x8b90;/*----- 7200 -----*/
			    }
			else {
			    if (ax->ms.v32.RateR3 & 0x040)	   ax->ms.v32.RateR3 &= 0x88d0;
			    else if (ax->ms.v32.RateR3 & 0x020)    ax->ms.v32.RateR3 &= 0x88b0;
			    }
			TRACE3(" t=%d  GotR2 RxR=%x ",ax->DebugTimer,r->RateSig);
			TRACE2(" SetR3=%x\n",ax->ms.v32.RateR3);
			}
		       /*------------------------- Sender auf Scrambelt Ones ---*/
else if(ax->txTRAINPHASE == _SendeR4) {    /*----- fr eigene fastretrain anforderung -----*/
    ax->rxTRAINPHASE = _GOT_R5;
    ax->ms.v32.RateR5 = r->RateSig;
    TRACE3("->Rx7(RxR=%x) t=%d\n",r->RateSig,ax->DebugTimer);
   }
else if(ax->rxTRAINPHASE == _GOT_FastRetrainInitiator) {   /*----- gegner fordert fastretrain -----*/
    ax->rxTRAINPHASE  = _GOT_R4;
    ax->ms.v32.RateR4  = r->RateSig;
    ax->ms.v32.RateR5  = (unsigned short)(r->RateSig & getMaxConnectRate(r->SignalQual));
    ax->ms.v32.RateR5 &= ax->ms.v32.RateRmax;
    TRACE3(" t=%d ->Rx7(RxR4=%x) ",ax->DebugTimer,r->RateSig);
    TRACE1("TXFUNK=TxV32FastFallBackCaller\n");
    ax->TXFUNK = TxV32FastFallBackCaller;
    }
		    else {
			ax->rxTRAINPHASE = _GOT_R3Signal;
			ax->ModemTimer = 5000;	/*----- 1 sec ??!! -----*/
			ax->ms.v32.RateR3 = r->RateSig;
			ax->TimeFIFO = (r->fifocount * 3)/10;
			TRACE3(" t=%d ->Rx7(RxR=%x)\n",ax->DebugTimer,r->RateSig);
			}

		    debug_Taste("xxx");
		    }
		r->count = 0;
		r->RateSig = r->BitBuffer;
		}
	    break;

	/*--------------------------------------------------------------------*/
	/*--------------------------------------- E Signal decodieren --------*/
	/*--------------------------------------------------------------------*/
	case 1:
	    if(r->count == 8) {
		r->count = 0;
		/*------------------------------------------------------------*/
		/*-------------------------------------------- RateE ??? -----*/
		/*------------------------------------------------------------*/
		if( r->BitBuffer != r->RateSig ) {
		    r->RateE = r->BitBuffer;
		    TRACE3(" t=%d RxE=%x ",ax->DebugTimer,r->RateE);
/*----- xxxxx mb noch handeln !!!!! -----*/
if((r->RateE & 0xf)!=0xf) TRACE1("Formatfehler Esignal !!!!\n");
		    if( !ax->Initiator )  {		  /*----- Answer -----*/
			ax->rxTRAINPHASE = _GOT_E2Signal;
			TRACE1(" GotE2\n");
			}
		    else {			       /*----- Initiator -----*/
			if(ax->rxTRAINPHASE == _GOT_R3Signal) {
			    ax->rxTRAINPHASE = _GOT_E3Signal;
			    TRACE1(" GotE3\n");
			    }
			if(ax->rxTRAINPHASE == _GOT_R4) {
			    ax->rxTRAINPHASE = _GOT_E4;
			    TRACE1(" GotE4\n");
			    }
			}
		    RxSetBaudrate(ax,r);
		    r->HighSpeed = ( void (*)( void *, struct rxv32 * ))V32RxData;
		    r->RX_PNR = 0;
		    r->count = 0;
		    debug_Taste("xxx");
		    }
		}
	    break;

	/*--------------------------------------------------------------------*/
	/*------------------------------------------------- Default ----------*/
	/*--------------------------------------------------------------------*/
	default:   TRACE1(" Traincheck ???!!!"); break;

	}
}

/*---------------------------------------------------------------------------*\
		   Empfang in der Datenphase !!!!
\*---------------------------------------------------------------------------*/
static void V32RxData	 ( MODEMS *ax, RXV32 *r ) {
    int di;

	/*----------------------------------------------- Auswertung I Q  ----*/
	Equalizer25(&r->Yi,&r->Yq, &r->Wi[0], &r->Wq[0], &r->UUiq[0]);
	dispIQ((double)r->Yi/_SkaleIQ, (double)r->Yq/_SkaleIQ, 2);
	DecisionV32(r);
	V32PhiSync(r);

TRACE_BOX3("RxHigh:  %3.3d",r->RX_PNR,1);
TRACE_BOX3("count = %5.5d",r->count,4);

    if( r->BaudRate > _BAUD_Q9600  ) {		       /*-------- TCM --------*/
	di = V32TrellisDecoder(r);
	di = ((int)REVBYTE[ di ]>>(8 - ax->nRxBits));
	}
    else {					 /*----- Quam Modulation -----*/
	di = V32DiffEnc(r);
	if( r->BaudRate == _BAUD_Q9600	)  di = (r->Signr & 0x3) + (di << 2) ;
	}

    di = V32DeScrambler( &r->ScramBuf, di , ax->nRxBits , ax->Initiator);

    if( !r->RX_PNR )
	/*--------------------------------------------------------------------*/
	/*--------------------------------------------- scrambelt ones -------*/
	/*--------------------------------------------------------------------*/
	{
#ifdef FDEBUG
if(di != ((1 << ax->nRxBits)-1) ) TRACE1("#");
#endif
	if(++r->count > 128)	 /*----- 100 delay < 128 -----*/
	    {
	    TRACE1("\n");
	    TRACE3(" t=%d ->RXDATA(BR=%d) ",ax->DebugTimer,r->BaudRate);
	    TRACE2(" nRxBits=%d\n",ax->nRxBits);
	    r->BadSignalCount = 0;
	    r->RX_PNR = 1;
	    if(!ax->Connected)
		MODEMestablish( ax,r->BaudRate, "CONNECT V.32\n" );
	    debug_Taste("xxx");
	    }
	}
    else {
	/*--------------------------------------------------------------------*/

	/*--------------------------------------------- Daten raus -----------*/
	/*--------------------------------------------------------------------*/
	if(r->BadSignalCount == 0) {
	    BitsRaus(ax,di);
	    /*------------------------------------- Test Signalqualitaet -----*/
	    /*----- if(r->SignalQual > 40000)  r->BadSignalCount=1; -----*/
	    ax->ModemTimer = 10000;
	    if(ax->txRETRAIN) ax->txRETRAIN ++;      /*-- Flag = counter !! --*/
	    }

	/*--------------------------------------------------------------------*/
	/*--------------------------------------------- 1 * Fallback ??? -----*/
	/*--------------------------------------------------------------------*/
	else {
	    r->BadSignalCount++;
	    if(r->BadSignalCount>380) {
		/*----- switch (ax->MaxBaudRate) { -----*/
		    /*----- case _BAUD_T14400: ax->MaxBaudRate = _BAUD_T12000;	break; -----*/
		    /*----- case _BAUD_T12000: ax->MaxBaudRate = _BAUD_T9600;	break; -----*/
		    /*----- case _BAUD_T9600:  ax->MaxBaudRate = _BAUD_T7200;	break; -----*/
		    /*----- default:	       ax->MaxBaudRate = _BAUD_Q4800;	break; -----*/
		    /*----- } -----*/
		ax->ms.v32.RateRmax = getRateR(ax->MaxBaudRate);

		if(!ax->txRETRAIN) {
		    TRACE2(" t=%d SignalMIES!!\n",ax->DebugTimer);
		    ax->RetrainCounter++;
		    SetModemTxRetrainV32( ax ) ;
		    }
		}
	    }
	}
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void V32getTrainingDecIQ(RXV32 *RxV,int di) {
    switch ( di )
	{
	case 0 :
	    RxV->DecI = -6; RxV->DecQ = -2; /* A */
	    break;
	case 1 :
	    RxV->DecI =  2; RxV->DecQ = -6; /* B */
	    break;
	case 2 :
	    RxV->DecI = -2; RxV->DecQ =  6; /* D */
	    break;
	case 3 :
	    RxV->DecI =  6; RxV->DecQ =  2; /* C */
	break;
	}
}

/*---------------------------------------------------------------------------*\
	   Auswertung fr Baudrate, RateR3 nach Empfang von RateSignal
\*---------------------------------------------------------------------------*/
static void RxSetBaudrate(MODEMS *ax,RXV32 *r) {
    int RR;

    r->BaudRate = _BAUD_Q4800;	    /*----- Vorbelegung -----*/

    if(ax->Initiator) {
	/*---------------------------------------------------- Initiator -----*/
	ax->ms.v32.RateR3 = r->RateSig;
	RR = r->RateSig & r->RateE;  /*-- !!! ZyXEL !!! eigentlich nur Rate E --*/
	}
    else {	 /*----------------------------------------- Answer Mode -----*/
	RR = ax->ms.v32.RateR3 ;
	}

    /*----------------------------------------------------- GST cleardown ----*/
    if( !(RR & 0x0070) ) {
	TRACE1("Cleardown nach Aufforderung");
	MODEMfinishNoCarrier( ax );
	}

    /*---------------------------------------------------------- Trellis -----*/
    if(RR & 0x0100) {
	if(RR & 0x1000)  {			   /*------ T 14400 bps ------*/
	    r->BaudRate = _BAUD_T14400;
	    ax->nRxBits = 6;
	    clear(128);
	    TRACE1(" Trel14400 ");
	    }
	else if(RR & 0x0400)  { 		   /*------ T 12000 bps ------*/
	    r->BaudRate = _BAUD_T12000;
	    ax->nRxBits = 5;
	    clear(64);
	    TRACE1(" Trel12000 ");
	    }
	else if(RR & 0x0040)  { 		    /*------ T 9600 bps ------*/
	    r->BaudRate = _BAUD_T9600;
	    ax->nRxBits = 4;
	    clear(32);
	    TRACE1(" Trel9600 ");
	    }
	else if(RR & 0x0200)  { 		    /*------ T 7200 bps ------*/
	    r->BaudRate = _BAUD_T7200;
	    ax->nRxBits = 3;
	    clear(16);
	    TRACE1(" Trel7200 ");
	    }
	else if( RR & 0x020 ) { 			/*------  Q 4800 bps ------*/
	    r->BaudRate = _BAUD_Q4800;
	    ax->nRxBits = 1;
	    clear(16);
	    TRACE1(" quam4800 ");
	    MODEMsetBaudRate ( ax->bKanal, r->BaudRate );
	    return;
	    }
	else {TRACE1(" Trellis setbaudrate komisch!! ");}

	V32InitTrellisDecoder( r );
	}
    /*------------------------------------------------------------- Quam -----*/
    else {
	if( RR & 0x020 ) {			   /*------  Q 4800 bps ------*/
	    r->BaudRate = _BAUD_Q4800;
	    ax->nRxBits = 2;
	    clear(4);
	    TRACE1(" Quam4800 ");
	    }
	if( RR & 0x040 ) {			    /*------ Q 9600 bps ------*/
	    r->BaudRate = _BAUD_Q9600;
	    ax->nRxBits = 4;
	    clear(16);
	    TRACE1(" Quam9600 ");
	    }
	}

    MODEMsetBaudRate ( ax->bKanal, r->BaudRate );
}

/*---------------------------------------------------------------------------*\
    langes Retrain nach eigener Auffordrung (durch Receiver angestossen)
\*---------------------------------------------------------------------------*/
void	SetModemTxRetrainV32( MODEMS *ax ) {
    TRACE3(" t=%d Retrain %d\n",ax->DebugTimer,ax->RetrainCounter);
    if(ax->Initiator) {
	if(ax->txTRAINPHASE == _SendeAAACC ) return; /*----- sonst !!! -----*/
	ax->ms.v32.tx2400.TxPNR  = 0;
	ax->txTRAINPHASE = _SendeAAACC;
	ax->txRETRAIN  = 1;
#ifndef _SOLO
	ax->TXFUNK = TxV32_AAACC;
#endif
	ax->RXFUNK = RxV32_ACCA;
	RxV32init(ax);
	}
    else {
	ax->ms.v32.tx2400.TxPNR  = 0;
	ax->txTRAINPHASE = _SendeACCA;
	ax->txRETRAIN  = 1;
#ifndef _SOLO
	ax->TXFUNK = TxV32_ACCA;
#endif
	ax->RXFUNK = RxV32_AAACC;
	RxV32init(ax);
	}
}

/*---------------------------------------------------------------------------*\
			 dummys zum testen offline
\*---------------------------------------------------------------------------*/
#ifdef _SOLO
int    rrrSetModemV32( MODEMS *ax ) {

	TRACE1(" rrrSetModem ");


	RxV32init(ax);
if(ax->Initiator) ax->txTRAINPHASE = _SendeR2;

TRACE2("Initiator=%d",ax->Initiator);
	ax->rxTRAINPHASE = 0;
	if(ax->MaxBaudRate == _BAUD_AAACC)    {
	    ax->RXFUNK = RxV32_AAACC;
	    TRACE1("_BAUD_AAACC");
	    }
	else if(ax->MaxBaudRate == _BAUD_ACCA) {
	    ax->RXFUNK = RxV32_ACCA;
	    TRACE1("_BAUD_ACCA");
	    }
	else {
	    ax->RXFUNK = RxV32Training;
	    TRACE1("_V32 Training");
	    }
}
#endif
