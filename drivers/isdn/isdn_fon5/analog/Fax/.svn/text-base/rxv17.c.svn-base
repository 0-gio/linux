/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#include <string.h>
#include <math.h>
#include <stdio.h>


#ifndef RD_B1
#include "faxcapi.h"
#include "transmit.h"
#include "modkerne.h"
#include "rxdebug.h"
#include "rxv17.h"
#include "fdebug.h"
#define myabs(x) ((x)>0 ? (x) : (-(x)) )
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void initvar(RXV17 * r);
static void V17PhiSync		 (RXV17 *r);
static void V17Train_Check	 (RXV17 *r,T30PARAMS *T30);
static int MDECI[] = { 6, -2,  2, -6 };
static int MDECQ[] = { 2,  6, -6, -2 };
static int MDECP[] = { 18, 108, 288, 198 };
#define V17getTrainingDecIQ(r,di) { r->DecI  = MDECI[di];	\
									r->DecQ  = MDECQ[di];	\
									r->DecPhi= MDECP[di]; }



/*---------------------------------------------------------------------------*\
   nur frn alten fritz:::    Rest ausm Trellisdecoder rausholen
\*---------------------------------------------------------------------------*/
static void FlushTrellis(RXV17 * r) {

    T30PARAMS *tp = T30pars[r->bKanal];
    int i = 16;
/*----- i=19:5*RTC ::: 11:keiner ::: 16:3*RTC -----*/
	while(i--)
		   tp->generateSFF( tp, &r->sff, r->SFFmask, V17TrellisDecoder(r) );
}
/*=====================================================================*\
		 Scrambler Polynom x-18 ^ x-23
\*=====================================================================*/
static int Scrambler18_23( unsigned long *sc, int six, int bitanz) {
    *sc = *sc << bitanz;
    six =(int)((*sc >> 18) ^ (*sc >> 23) ^ six) & ( (1 << bitanz) - 1);
    *sc = *sc | (unsigned long)six;
    return six;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void initvar(RXV17 * r) {
    r->BaudRate = BAUD_4800;	/*----- immer mit 4800 anfangen !!! -----*/
    r->PSLFLAG = -1;
    r->Sindex	     = 0;
    r->DeltaModPhase = 18;
    r->ScramBuf = 0x2ecdd5l;	       /*-------------- V17 special -----*/

    r->count=0;
    r->EQZLflag=0;
    r->eqz_flag=0;
    r->PhaseFlag=0;
    r->drehindex2=0;
    r->drehindex=0;
    r->PhaseErrorOld=0;

    memset (&r->b2400,0,sizeof(BAUD2400));	/*----- Baudclock etc -----*/
    r->b2400.DiffAbtast  = 60;
    r->b2400.tAbtast  = 60;
    r->b2400.AGC_Val = 1000;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void	SetSFFMaske( RXV17 *r )
{
	switch (r->BaudRate)
	{ case _BAUD_T7200:		r->SFFmask = 0x04; break;
	  case _BAUD_T9600:		r->SFFmask = 0x08; break;
	  case _BAUD_T12000: 	r->SFFmask = 0x10; break;
	  case _BAUD_T14400: 	r->SFFmask = 0x20; break;
	  default:				r->SFFmask = 0x01; break;
	}
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void	RxV17init(int bKanal,int Baudrate) {
    RXV17 *r = &T30pars[bKanal]->ms.r14;

    memset(r,0,sizeof(RXV17));
    r->BaudRate = BAUD_4800;	/*----- immer mit 4800 anfangen !!! -----*/
    r->BaudRateVorwahl = Baudrate;
    r->PSLFLAG = -1;
    r->b2400.locked = 0;
    r->Sindex	     = 0;
    r->DeltaModPhase = 18;
    r->b2400.DiffAbtast  = 60;
    r->b2400.tAbtast  = 60;
    r->b2400.AGC_Val = 1000;
    r->ScramBuf = 0x2ecdd5l;	       /*-------------- V17 special -----*/
    r->bKanal = bKanal;
	SetSFFMaske( r );
    debug_S( "SFFinitV17" );
    SFFinitLine( T30pars[bKanal], &r->sff, 1 );
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void	RxV17	(int bKanal, unsigned char *fifo, int len  ) {
    int x2400,RxData;
    RXV17 *r = &T30pars[bKanal]->ms.r14;

	while( len-- )
    {
    /*----------------------------------------------------- Anfang 8 kHz -----*/
    RxData = revPCMtab[(int)*fifo++];		   /*----- pcm data -----*/
    r->DiffData = RxData - r->LastRxData; r->LastRxData = RxData;

    /*---------------------------------------------------- Demodulator	-----*/
    memcpy(r->IQArray,r->IQArray+1,33*sizeof(int));
    r->IQArray[16]  =  (RxData * SinTab80[r->Sindex]);
    r->IQArray[33]  =  (RxData * CosTab80[r->Sindex]);
    r->Sindex += r->DeltaModPhase;
    if(r->Sindex >= 80) r->Sindex -= 80;

    /*----------------------------------------------------- BaudFilter -------*/
    x2400 = BaudFilter2400(&r->b2400,r->IQArray[16], r->IQArray[33]);

    /*---------------------------------------------------  Carrier aus ? -----*/
    r->SigAmpl = (9*r->SigAmpl)/10 + myabs(r->DiffData);
    if(r->SigAmpl <  300) {
	  if(r->CARRIERFLAG) {
if(!TRAIN_TCF(r->bKanal) && r->RX_PNR == _DATAPHASE) FlushTrellis(r);
	    initvar(r);
	    TRACE1("Carrier OFF");
	    /*----- RX_PNR = TRN0; -----*/
	    if(!TRAIN_TCF(r->bKanal)) r->RX_PNR = TRN0;
	    else if(r->RX_PNR<TRN4)   r->RX_PNR = TRN0;
	    debug_Taste("Carrier Off");
	    }
	/*----- TRACE2(" %ld ",r->SigAmpl); -----*/
	r->CARRIERFLAG = 0;
	r->count = 0;
	}
    /*------------------------------------------------- 6 Sekunden Test -----*/
    if(r->CARRIERFLAG) r->carrier_count = 0;
    else {
	     r->carrier_count++;
	}
    if(r->carrier_count >= 8000l*6l) {
	TRACE1(" 6 sec NIX!! ");
	DCN0_Abbau( 0x11,T30pars[r->bKanal]);
	return;

	}
    /*-------------------------------------------------- 300 baud Test	 -----*/
#ifdef DTS
    if(r->CARRIERFLAG)
    if (test300(RxData,&r->baud300) > 4) {
	TRACE1("Flags detected in V17\n");
	if(r->RX_SignalDetect) T30pars[ r->bKanal ]->carrierLost = 1;
	else		       T30pars[ r->bKanal ]->dochKeinFax = 1;
	}
#endif
    /*--------------------------------------------------- Carrier an ?	 -----*/
    if(r->RX_PNR == TRN0) {
	if(r->SigAmpl > 600) {
	    r->CARRIERFLAG = 1;
	    if(r->count++ > 60) {
		r->RX_PNR = TRN1;  /*----- delay -----*/
		r->count = 0;
		TRACE1("Carrier an");
		}
	    }
	continue;
	}

    r->b2400.tAbtast -= 18;
    /*----------------------------------------------------- BaudClock -------*/
    BaudClock2400(&r->b2400,x2400);

    /*-------------------------------------------------------------- AGC -----*/
    if(r->RX_PNR == TRN1 && r->b2400.locked == 0)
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
	    }
	}
    if(r->RX_PNR > 4) GraphLine=0;
    if(r->RX_PNR == 1) GraphLine=1;
    }
#endif

    /*--------------------------------------------- Decimation auf 2400 Hz ---*/
    if(r->b2400.tAbtast < 18) {
	/*------------------------------------------------------ filtern -----*/
	RxFilter2400(&r->RecI,&r->RecQ,r->b2400.tAbtast,&r->IQArray[0]);
	r->b2400.tAbtast += r->b2400.DiffAbtast;

	if( !r->b2400.locked ) continue; /*--- falls carrier & baudclock not ok ---*/

	/*---------------------------------------------- Phasenkorrektur -----*/
	PhiMult(&r->RecI,&r->RecQ,360 - r->drehindex);

	/*----------------------------------------------- Equalizerbuffer ----*/
	memcpy(r->UUiq,r->UUiq+1,(2*_EqzLen-1)*sizeof(int));
	r->UUiq[ _EqzLen-1 ] = r->RecI;
	r->UUiq[2*_EqzLen-1] = r->RecQ;

	/*----------------------------------------------- I Q s berechnen ----*/
	if ( r->RX_PNR > TRN2 )
	    Equalizer25(&r->Yi,&r->Yq, &r->Wi[0], &r->Wq[0], &r->UUiq[0]);
	else  {
	    r->Yi = r->RecI;
	    r->Yq = r->RecQ;
	    }

	/*---------------------------------------------- Phasenkorrektur -----*/
	if(r->drehindex2) PhiMult(&r->Yi,&r->Yq,r->drehindex2);
#ifdef FDEBUG
	debug_YIQ(r->Yi,r->Yq, r->RX_PNR);
#endif
	/*----------------------------------------------- Auswertung I Q  ----*/
	V17Decision(r);
	V17Train_Check(r,T30pars[r->bKanal]);

	/*----------------------------------------------- Equalizer updaten --*/
	if( r->EQZLflag == 1  )  {
	    Change_EquKoef25( (r->Yi - 1024 * r->DecI),
			      (r->Yq - 1024 * r->DecQ),
			      100,
			      &r->Wi[0],&r->Wq[0],&r->UUiq[0]);
	    }

	/*----------------------------------------------- Equalizer updaten --*/
	if( r->PhaseFlag )  V17PhiSync(r);   /*----- Phasensync !!! -----*/

	/*------------------------------------------------ Ende 2400 Hz ------*/
	debug_Taste(NULL);
	}
    /*------------------------------------------------------- Ende 8 kHz -----*/
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void PhaseSync_Init( RXV17 *r ) {
int tmp;

    if(r->PSLFLAG==-1)				    /*-- nimm A zum Test --*/
	{
	tmp =  (int)XYtoPHI(r->Yi,r->Yq) -  198 ; /* 198ø */
	if (tmp <   0 ) tmp += 360;
	if (tmp >  359) tmp -= 360;

	r->drehindex = tmp;
	r->PSLFLAG=0;
	return;
	}

    if(r->PSLFLAG==0)
	{
	tmp = (int)XYtoPHI(r->Yi,r->Yq);
	if (tmp <  0)  tmp += 360;
	if (tmp > 359) tmp -= 360;

	if ( tmp < (198 + 45) ) 	 /*----- dann wars doch A -----*/
	    {
	    tmp -= 198; 		      /*----- Differenz zum A -----*/
	    r->drehindex += tmp;
	    r->Signr = 1;
	    r->PSLFLAG=1;
	    }
	else
	    {					    /*----- Es war ein B -----*/
	    tmp = tmp - 288;
	    r->drehindex += tmp / 2;  /*----- mitteln -----*/
	    r->PSLFLAG=1;
	    }
	 }

	if (r->drehindex <  0 ) r->drehindex += 360;
	if (r->drehindex >  359) r->drehindex -= 360;

	r->PhaseErrorOld = 20 * r->drehindex;
}

/*---------------------------------------------------------------------------*\
		      Phasensynchronisation
\*---------------------------------------------------------------------------*/
static void V17PhiSync(RXV17 *r) {
    int tmp1;
    if( r->PSLFLAG != 1 ) PhaseSync_Init(r);
    else
	{
	tmp1 = (int)XYtoPHI(r->Yi,r->Yq) -  r->DecPhi;

	if (tmp1 <= -179)  tmp1 += 360;
	if (tmp1 >    179) tmp1 -= 360;

	r->PhaseErrorOld += tmp1;
	if(r->PhaseErrorOld >= 7200) r->PhaseErrorOld -= 7200;
	if(r->PhaseErrorOld < 0) r->PhaseErrorOld += 7200;

	r->drehindex = r->PhaseErrorOld/20;  /*----- korrigieren -----*/

/* if(tmp1) TRACE_BOX3("dreh=%3.3d",r->drehindex,14);
 */
	if (r->drehindex < 0)	r->drehindex += 360;
	if (r->drehindex >  359) r->drehindex -= 360;


	}

}




/*=====================================================================*\
	     StatusRoutine fr Train- & Data-Phase
OutPut:  Systemstatus in Variable  RX_PNR
		RX_PNR : -1 -	Initialwert, wartet auf no Carrier
			 TRN0 -   NO Carrier
			 TRN1 -   Carrier Detected
			 TRN_AB -   Baudclock locked
			 TRN_EQZ1 -   Equalizertraining  kurz
			 TRN4 -   langes,kurzes Training ?
			 TRN5 -   langes Training !
			 TRN7 -   Bridge Signal
			 TRN8 -   48 bin„re Einsen
		   _CHECK_TCF -   Test auf null, sonst wie dataphase
		    _ENDE_TCF -   Wartet auf Carrier off
		   _DATAPHASE -   Datenphase
\*=====================================================================*/
static void V17Train_Check(RXV17 *r,T30PARAMS * T30) {
int di;

    /*------------------------------------------------------------------------*/
    /*------------------------------------------------------------------------*/
    /*------------------------------------------------------------------------*/
    switch( r->RX_PNR )
	{
	case TRN_INIT:
	     break;
	/*--------------------------------------------------------------------*/
	/*------------------------------------ Warte auf Carrier  ------------*/
	/*--------------------------------------------------------------------*/
	case TRN0:
	    break;
	/*--------------------------------------------------------------------*/
	/*-------------------- Warte auf Synchronisation Baudclock -----------*/
	/*--------------------------------------------------------------------*/
	case TRN1:
		     /*----- Achtung: auf TRN2 wird in Baudclock gesetzt -----*/
	    if(r->b2400.locked ) {
		r->RX_PNR = TRN2;
		r->PhaseFlag = 1;
		/*----------------------------------------------------------------*/
		/*--------------------------- Equalizerkoeffizienten laden -------*/
		/*--------------------------- nie im TCF -------------------------*/
		if( !TRAIN_TCF(r->bKanal) ){
		    /* TRACE1(" Koeffs laden"); */
		    /* TRACE2("\ngemessener AGC: %ld ->",r->b2400.AGC_Val); */
		    r->b2400.AGC_Val = T30->V17_AGC_Val ;
		    /*TRACE2(" %ld (aus TCF) \n",r->b2400.AGC_Val); */
		    memcpy(r->Wi,&T30->V17_EqualizerKoeffs[0],25*sizeof(int));
		    memcpy(r->Wq,&T30->V17_EqualizerKoeffs[25],25*sizeof(int));
		    }

		}
		else { r->count++; break; }	    /*----- !!!!! -----*/
		/*TRACE2(" count nach trn1(%d) ",r->count); */
					      /*----- kein break; -----*/

	/*--------------------------------------------------------------------*/
	/*-------------------------------------------- 256 Sig	ABABAB -------*/
	/*--------------------------------------------------------------------*/
	case TRN2:			/*===== looking for TrainSeg = 3 =====*/
	    /*----------------------------------------------------------------*/
	    if (r->PSLFLAG != 1) { r->count = r->LastAB = 0; break; }

	    /*---------------------------------  Segment 3 ???? --------------*/
	    if( !( r->Signr==1 ||  r->Signr==5 ) )
		  {
		  if(r->count > 90) {  /*----------------------- Ende AB -----*/
			TRACE2("V17 !! (%d ABs )",r->count);
			r->RX_SignalDetect = 1;
			r->RX_PNR = TRN2a;
			r->PhaseFlag=0;
			r->count = 1;
			/* TRACE1(" TRN2a "); */
			debug_Taste("Trn2a");
			break;
			}
		  else {			/*----- nicht genug AB s -----*/
			if(r->RX_SignalDetect && !TRAIN_TCF(r->bKanal)) {
			    r->RX_PNR = _DATAPHASE; SetSFFMaske( r );
			    TRACE1(" !Carrier -> DATAPHASE\n");
/*	T30pars[ r->bKanal ]->dochKeinFax = 1; /** AKOAKAOKAOKAOAKOAKOAKOAKAOKAO*/
			    debug_Taste("dataphase");
			    }
			}
		  }

	    /*---------------------------------------- Zähle ABs -------------*/
	    if( r->Signr == 1 && r->LastAB == 5)      r->count++;
	    else if( r->Signr == 5 && r->LastAB == 1) r->count++;
	    else {
		if(r->count > 90 ) {   /*---------------2.Mgl von Ende AB -----*/
		    TRACE2(" V17!! (%d ABs )",r->count);
debug_C('S');
			r->RX_SignalDetect = 1;
		    r->RX_PNR = TRN2a;
		    r->PhaseFlag=0;
		    r->count = 1;  /*----- erster zu equalizende -----*/
		    /* TRACE1(" TRN2a "); */
		    debug_Taste("Trn2a");
		    break;
		    }
		else r->count = 0;
		}
	    r->LastAB = r->Signr;
	    break;

	/*--------------------------------------------------------------------*/
	/*-------------------------------------------- Delay fr eqz ---------*/
	/*--------------------------------------------------------------------*/
	case TRN2a:
	    /*----------------------------------------------------------------*/
	    r->count++;
	    if( r->count == _EqzDelay)	/*----- Delay fr Adaption ----*/
		{
		    /*----- r->EQZLflag=1; -----*/
		di = Scrambler18_23( &r->ScramBuf, 0x03, 2 );
		V17getTrainingDecIQ(r,di);
		/*------------------------------------------------------ -----*/
		/*----------------- Phasenanpassung fuer kurzes training -----*/
		{
		int ttt;
		ttt =  (int)XYtoPHI(r->Yi,r->Yq);
		ttt = (r->DecPhi - ttt);
		if (ttt<-180) ttt += 360;
		if (ttt>180)  ttt -= 360;
		r->drehindex2 = ttt;
		if(r->drehindex2 < 0) r->drehindex2   += 360;
		if(r->drehindex2 > 359) r->drehindex2 -= 360;
		}
		TRACE2("drehindex2=%d \n ",r->drehindex2);

		r->count = 1;	/*- einer wird schon in trn2 equalized -*/
		r->RX_PNR = TRN3;
		TRACE2(" TRN%d ",r->RX_PNR);
		r->PhaseFlag=0;
debug_Taste("TRN3");
		}
	     break;
	/*--------------------------------------------------------------------*/
	/*----------------------- kurzes Equalizertrainig 38 Sig ABCD --------*/
	/*--------------------------------------------------------------------*/
	case TRN3:
	    r->count++;
	    di =  Scrambler18_23( &r->ScramBuf, 0x03 ,2 );
	    V17getTrainingDecIQ(r,di);
	    if(r->count == 2)
		{
		r->EQZLflag = 1;
		/* TRACE1(" EqzLRN "); */
		}
	    /*----------------------------------------------------------------*/
	   if(r->count == 37 )	{
		r->EQZLflag = 0;
		/* TRACE1(" !EqzLRN "); */
		}
	    /*----------------------------------------------------------------*/
	   if(r->count >= 38 )	{
		r->RX_PNR = TRN4;
		TRACE1("TRN4");
		r->OldScramBuf = r->ScramBuf;
		r->BaudRate = r->BaudRateVorwahl;
		V17InitTrellisDecoder( r );
		r->testbyte = 0xff;
		debug_Taste("TRN4");
		}
	   break;
	/*--------------------------------------------------------------------*/
	/*---------------------- Teste ob kurzes oder langes Training --------*/
	/*--------------------------------------------------------------------*/
	case TRN4:
	    r->count++;

	    di = Scrambler18_23 ( &r->OldScramBuf, 0x03, 2  );
	    di = V17TrellisDecoder(r);		       /*----- Decodieren -----*/

	    /*----------------------------------------------------------------*/
	    if(   (r->count >  (35 + 38 + _TrellisTMAX -1 ))
	       && (r->count <  (45 + 38 + _TrellisTMAX -1 ))  )
		{
		/*TRACE2(" %x ",di); */
		r->testbyte &=di;   /*----- 5 bytes -----*/
		switch(r->BaudRate)
		    {
		    case _BAUD_T7200:
			r->testbyte |= 8;
		    case _BAUD_T9600:
			r->testbyte |= 16;
		    case _BAUD_T12000:
			r->testbyte |= 32;
		    case _BAUD_T14400:
			r->testbyte |= (64+128);
		    default: break;
		    }
		}
	    /*----------------------------------------------------------------*/
	    if(r->count >= (48 + 38 + _TrellisTMAX -1  )) {

		if(r->testbyte == 0xff) 		  /*--- kurzes Training ---*/
		    {
		    r->RX_PNR = _DATAPHASE; SetSFFMaske( r );
		    TRACE1("->DATA  ");
			InitializeECMparams( T30 );
		    r->PhaseFlag = 1;
		    r->count = 0;
		    }
		else {
		    r->ScramBuf = r->OldScramBuf;	  /*--- langes Training ---*/
		    /* TRACE1("langes Training "); */
		    r->drehindex2 = 0;
		    r->BaudRate = BAUD_4800;
		    r->RX_PNR = TRN5;
		    TRACE1("TRN5");
		    r->EQZLflag = 1;
		    }
		debug_Taste("xxx");
		}
	    break;
	/*--------------------------------------------------------------------*/
	/*----- Rest vom langen Equalizertraining bis count=2976 ABCD --------*/
	/*--------------------------------------------------------------------*/

	case TRN5:
	   r->count++;
	   di = Scrambler18_23 ( &r->ScramBuf, 0x03, 2	);
	   V17getTrainingDecIQ(r,di);

	   if(r->count == 2900 )  r->EQZLflag = 0;

	   if(r->count >= 2976 ) {
		r->RX_PNR = TRN7;
		TRACE1(" -->TRN7");
		r->count = 0;
		/*------------------------------------------------------------*/
		/*------------------------ Equalizerkoeffizienten speichern --*/
		/*------------------------ nur beim TCF Training -------------*/
		if( TRAIN_TCF(r->bKanal) ) {
		    /*TRACE1("Save Koeffs"); */
		    T30->V17_AGC_Val = r->b2400.AGC_Val;
		    memcpy(&T30->V17_EqualizerKoeffs[0] ,r->Wi,25*sizeof(int));
		    memcpy(&T30->V17_EqualizerKoeffs[25],r->Wq,25*sizeof(int));
		    }
		debug_Taste("xxx");
		}
	   break;

	/*--------------------------------------------------------------------*/
	/*------------------------- BridgeSignal nach langem training --------*/
	/*--------------------------------------------------------------------*/
	case TRN7:
	    r->count++;
	    if(r->count >= 64)
		{
		r->RX_PNR = TRN8;
		TRACE1(" -->TRN8");
		r->count = 0;
		r->BaudRate = r->BaudRateVorwahl;
		V17InitTrellisDecoder( r );
		TRACE2("BR=%d ",r->BaudRate);
		debug_Taste("xxx");
		break;
		}
	    break;
	/*--------------------------------------------------------------------*/
	/*----------------------------------------- 48 Scrambled Ones --------*/
	/*--------------------------------------------------------------------*/
	case TRN8:
	    di=V17TrellisDecoder(r);

	    if(++r->count >= 48 + _TrellisTMAX -1 )
		{
		if(TRAIN_TCF(r->bKanal) )  {
		    r->RX_PNR = _CHECK_TCF;
		    RX_TRAIN_OK( r->bKanal) = 0;
		    TRACE1(" CHECK_TCF V.17\n");
debug_C('T');

		}
		else {
		    r->RX_PNR = _DATAPHASE;  SetSFFMaske( r );
		    TRACE1(" DATA ");
debug_C('D');

		}
		r->EQZLflag = 0;
		r->PhaseFlag = 1;
		r->count = 0;
		debug_Taste("xxx");
		}
	    break;
	/*--------------------------------------------------------------------*/
	/*--------------------------------------------- TCF Testphase --------*/
	/*--------------------------------------------------------------------*/
	case _CHECK_TCF:
	    di=V17TrellisDecoder(r);

		if(di) r->count=0; else r->count++;
	    if(r->count > 2500) {
			    RX_TRAIN_OK( r->bKanal) = 1;
		}
		   if( !r->CARRIERFLAG ) {
			    TRAIN_PHASE(r->bKanal) = 0xffff;
				RX_TRAIN( r->bKanal ) = 0;
		    r->RX_PNR = _TRNDUMM;
#ifdef FDEBUG
			if(RX_TRAIN_OK( r->bKanal ) ) debug_S( "TRAIN done OK\n" );
		else     CA_PRINTF( "TCF mies e COUNT %d\n", r->count );
#endif
		}
       break;
	/*--------------------------------------------------------------------*/
	/*--------------------------- Ende Test im TCF -----------------------*/
	/*--------------------------------------------------------------------*/
    /*--------------------------------------------------------------------*/
	/*------------------------------------------------- DataPhase --------*/
	/*--------------------------------------------------------------------*/
	case _DATAPHASE:
		if( T30->RXfinish ) break;
		r->count++;
		T30->generateSFF( T30, &r->sff, r->SFFmask, V17TrellisDecoder(r) );
	   break;
	/*--------------------------------------------------------------------*/
	/*------------------------------------------------- Default ----------*/
	/*--------------------------------------------------------------------*/
	case _TRNDUMM:
	    break;
	default:
       /*----- TRACE1("default !!!! rxpnr!!!!"); -----*/
		debug_Taste("xxx");
	  break;

	}
}
#endif
