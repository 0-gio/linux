/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#include "T30Modem.h"
#include "rxv17.h"


#define myabs(x) ((x)>0 ? (x) : (-(x)) )
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void initvar(RXV17 * r);
static void V17PhiSync		 ( RXV17 *r);
static void V17Train_Check	 ( T3x *T30);
static int MDECI[] = { 6, -2,  2, -6 };
static int MDECQ[] = { 2,  6, -6, -2 };
static int MDECP[] = { 18, 108, 288, 198 };

#define V17getTrainingDecIQ(r,di) { r->DecI  = MDECI[di];	\
	r->DecQ  = MDECQ[di];	\
	r->DecPhi= MDECP[di]; }


/*---------------------------------------------------------------------------*\
nur frn alten fritz:::    Rest ausm Trellisdecoder rausholen
\*---------------------------------------------------------------------------*/
static void FlushTrellis( T3x *tp, RXV17 * r)
{
	int i = 16;

	//infomsg( "FlushTrellis() no error\n" );

	/*----- i=19:5*RTC ::: 11:keiner ::: 16:3*RTC -----*/
	while(i--)
	{

		tp->generateSFF( tp, r->SFFmask, V17TrellisDecoder(r) );
	}
}
/*=====================================================================*\
Scrambler Polynom x-18 ^ x-23
\*=====================================================================*/
static int Scrambler18_23( unsigned long *sc, int six, int bitanz)
{
	*sc = *sc << bitanz;
	six =(int)((*sc >> 18) ^ (*sc >> 23) ^ six) & ( (1 << bitanz) - 1);
	*sc = *sc | (unsigned long)six;
	return six;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void initvar(RXV17 * r)
{
	r->BaudRate = FAX_BAUD_4800;	/*----- immer mit 4800 anfangen !!! -----*/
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
	{
	case _BAUD_T7200:	r->SFFmask = 0x04; break;
	case _BAUD_T9600:	r->SFFmask = 0x08; break;
	case _BAUD_T12000: 	r->SFFmask = 0x10; break;
	case _BAUD_T14400:	r->SFFmask = 0x20; break;
	default:			r->SFFmask = 0x01; break;
	}
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void	rxV17init	( T3x *tp, int Baudrate )
{
	RXV17 *r = &tp->ms.rxv17;

	memset(r,0,sizeof(RXV17));
	r->BaudRate = FAX_BAUD_4800;	/*----- immer mit 4800 anfangen !!! -----*/
	r->BaudRateVorwahl = Baudrate;
	r->PSLFLAG = -1;
	r->b2400.locked = 0;
	r->Sindex	     = 0;
	r->DeltaModPhase = 18;
	r->b2400.DiffAbtast  = 60;
	r->b2400.tAbtast  = 60;
	r->b2400.AGC_Val = 1000;
	r->ScramBuf = 0x2ecdd5l;	       /*-------------- V17 special -----*/
	SetSFFMaske( r );
    SFFinitDecoder( tp, 1 );
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void	rxV17	( T3x *tp, const short *fifo, size_t len )
{
	int x2400,RxData;
	RXV17 *r = &tp->ms.rxv17;
	int lstate = r->RX_PNR;

	while( len-- )
	{
		if( lstate == _DATAPHASE && r->RX_PNR != _DATAPHASE )
		{
			infomsg( "<<< RXV17 --> T30_RXSIGEND >>>\n" );
			Call( tp, T30_RXSIGEND, CDS( "rxV17(), T30_RXSIGEND" ) );
			return;
		}
		lstate = r->RX_PNR;

		/*----------------------------------------------------- Anfang 8 kHz -----*/
		RxData = *fifo++ >> 3;		   /*----- pcm data -----*/
        /*--- infomsg("%d\n",RxData); ---*/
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
				if(!tp->TRAIN_TCF && r->RX_PNR == _DATAPHASE) FlushTrellis( tp, r);
				initvar(r);
				/*----- RX_PNR = TRN0; -----*/
				if(!tp->TRAIN_TCF ) r->RX_PNR = TRN0;
				else if(r->RX_PNR<TRN4)   r->RX_PNR = TRN0;
			}
			/*----- printf(" %ld ",r->SigAmpl); -----*/
			r->CARRIERFLAG = 0;
			r->count = 0;
		}
		/*------------------------------------------------- 6 Sekunden Test -----*/
		if(r->CARRIERFLAG) r->carrier_count = 0;
		else {
			r->carrier_count++;
		}
		if(r->carrier_count >= 8000l*6l) {
			infomsg("<<< RXV17 6 sec NIX!! >>>\n");
			//	DCN0_Abbau( 0x11,T30pars[r->bKanal]);
			if(r->carrier_count == 8000l*6l) {
				DCN_EnterState( tp, &RV_Training_error );
			}

			return;

		}
		/*--------------------------------------------------- Carrier an ?	 -----*/
		if(r->RX_PNR == TRN0)
		{
			if(r->SigAmpl > 600)
			{
				r->CARRIERFLAG = 1;
				if(r->count++ > 60)
				{
					r->RX_PNR = TRN1;  /*----- delay -----*/
					r->count = 0;
					infomsg("<<< RXV17 Carrier an >>>\n");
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
			/*----------------------------------------------- Auswertung I Q  ----*/
			V17Decision(r);
			V17Train_Check( tp );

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
		}
		/*------------------------------------------------------- Ende 8 kHz -----*/
	}
    if( lstate == _DATAPHASE && r->RX_PNR != _DATAPHASE )
    {
        infomsg( "<<< RXV17 --> T30_RXSIGEND >>>\n" );
		Call( tp, T30_RXSIGEND, CDS( "rxV17(), T30_RXSIGEND" ) );

        return;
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
static void V17Train_Check( T3x * tp )
{
	int di;
	RXV17 *r = &tp->ms.rxv17;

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
			if( !tp->TRAIN_TCF )
			{
				/* puts(" Koeffs laden"); */
				/* printf("\ngemessener AGC: %ld ->",r->b2400.AGC_Val); */
				r->b2400.AGC_Val = tp->V17_AGC_Val ;
				/*printf(" %ld (aus TCF) \n",r->b2400.AGC_Val); */
				memcpy(r->Wi,&tp->V17_EqualizerKoeffs[0],25*sizeof(int));
				memcpy(r->Wq,&tp->V17_EqualizerKoeffs[25],25*sizeof(int));
			}

		}
		else { r->count++; break; }	    /*----- !!!!! -----*/
		/*printf(" count nach trn1(%d) ",r->count); */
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
				infomsg("<<< RXV17 !! (%d ABs ) >>>\n",r->count);
				r->RX_SignalDetect = 1;
				r->RX_PNR = TRN2a;
				r->PhaseFlag=0;
				r->count = 1;
				/* puts(" TRN2a "); */
				break;
			}
			else {			/*----- nicht genug AB s -----*/
				if(r->RX_SignalDetect && !tp->TRAIN_TCF )
				{
					r->RX_PNR = _DATAPHASE; SetSFFMaske( r );
					infomsg("<<< RXV17 !Carrier -> DATAPHASE, nicht genug AB s>>>\n");
                    infomsg("V17 RXHDLC_OFF \n");
					RxHDLC_Off( tp, CDS( "V17Train_Check() nicht genug AB s" ) );// kein HDLC Check AKOAKOAKOAOAKAOKOAKOAKOAKO
				}
			}
		}

		/*---------------------------------------- Zähle ABs -------------*/
		if( r->Signr == 1 && r->LastAB == 5)      r->count++;
		else if( r->Signr == 5 && r->LastAB == 1) r->count++;
		else {
			if(r->count > 90 ) {   /*---------------2.Mgl von Ende AB -----*/
				infomsg("<<< RXV17 V17!! (%d ABs )>>>\n",r->count);
				r->RX_SignalDetect = 1;
				r->RX_PNR = TRN2a;
				r->PhaseFlag=0;
				r->count = 1;  /*----- erster zu equalizende -----*/
				/* puts(" TRN2a "); */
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
			r->count = 1;	/*- einer wird schon in trn2 equalized -*/
			r->RX_PNR = TRN3;
//			infomsg("<<< RXV17 TRN%d >>>\n",r->RX_PNR);
			r->PhaseFlag=0;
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
			/* puts(" EqzLRN "); */
		}
		/*----------------------------------------------------------------*/
		if(r->count == 37 )	{
			r->EQZLflag = 0;
			/* puts(" !EqzLRN "); */
		}
		/*----------------------------------------------------------------*/
		if(r->count >= 38 )	{
			r->RX_PNR = TRN4;
			//infomsg("<<< RXV17 TRN4 >>>\n");
			r->OldScramBuf = r->ScramBuf;
			r->BaudRate = r->BaudRateVorwahl;
			V17InitTrellisDecoder( r );
			r->testbyte = 0xff;
			r->testbyte1 = 0x0;     // Co ergänzt wegen 0 von DHL-Infofax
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
			r->testbyte &=di;   /*----- 5 bytes -----*/
            /*--- infomsg("tb1: %x \n", r->testbyte); ---*/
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

            switch(r->BaudRate)
			{
			case _BAUD_T7200:
                r->testbyte1 |= (di & 0x7);   /*----- 3 bit -----*/
                break;
			case _BAUD_T9600:
                r->testbyte1 |= (di & 0x0f);   /*----- 4 bit -----*/
                break;
			case _BAUD_T12000:
                r->testbyte1 |= (di & 0x1f);   /*----- 5 bit -----*/
                break;
			case _BAUD_T14400:
                r->testbyte1 |= (di & 0x3f);   /*----- 6 bit -----*/
                break;
			default: break;
			}
 
            /*--- infomsg("tb2: %x %x \n", r->testbyte, r->testbyte1); ---*/
		}
		/*----------------------------------------------------------------*/
		if(r->count >= (48 + 38 + _TrellisTMAX -1  )) {

            /*--- infomsg("tb3: %x\n", r->testbyte); ---*/
			if((r->testbyte == 0xff) || (r->testbyte1 == 0x0)) 		  /*--- kurzes Training ---*/
			{
				r->RX_PNR = _DATAPHASE; 
				SetSFFMaske( r );
				infomsg("<<< RXV17 ->DATA >>>\n");
                infomsg("V17 RXHDLC_OFF \n");
				RxHDLC_Off( tp, CDS( "V17Train_Check() r->testbyte == 0xff" ) );// kein HDLC Check AKOAKOAKOAOAKAOKOAKOAKOAKO

				r->PhaseFlag = 1;
				r->count = 0;
			}
			else {
				r->ScramBuf = r->OldScramBuf;	    /*--- langes Training ---*/
				r->drehindex2 = 0;
				r->BaudRate = FAX_BAUD_4800;
				r->RX_PNR = TRN5;
                /*--- infomsg("<<< RXV17 TRN5 >>>\n"); ---*/
				r->EQZLflag = 1;
			}
		}
		break;
		/*--------------------------------------------------------------------*/
		/*----- Rest vom langen Equalizertraining bis count=2976 ABCD --------*/
		/*--------------------------------------------------------------------*/

	case TRN5:
		r->count++;
		di = Scrambler18_23 ( &r->ScramBuf, 0x03, 2	);
		V17getTrainingDecIQ(r,di);

        //infomsg("TRN5: %d %d \n", r->count, di);
		if(r->count == 2900 )  r->EQZLflag = 0;

		if(r->count >= 2976 ) {
			r->RX_PNR = TRN7;
            //infomsg("<<< RXV17 -->TRN7 >>>\n");
			r->count = 0;
			/*------------------------------------------------------------*/
			/*------------------------ Equalizerkoeffizienten speichern --*/
			/*------------------------ nur beim TCF Training -------------*/
			if( tp->TRAIN_TCF )
			{
				/*puts("Save Koeffs"); */
				tp->V17_AGC_Val = r->b2400.AGC_Val;
				memcpy(&tp->V17_EqualizerKoeffs[0] ,r->Wi,25*sizeof(int));
				memcpy(&tp->V17_EqualizerKoeffs[25],r->Wq,25*sizeof(int));
			}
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
			r->count = 0;
			r->BaudRate = r->BaudRateVorwahl;
			V17InitTrellisDecoder( r );
			infomsg("<<< RXV17 -->TRN8 BR=%d >>>\n",r->BaudRate);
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
			if( tp->TRAIN_TCF )
			{
				r->RX_PNR = _CHECK_TCF;

				infomsg("<<< RXV17 CHECK_TCF >>>\n");
			} else 
			{
				r->RX_PNR = _DATAPHASE;  SetSFFMaske( r );
				infomsg("<<< RXV17 -> DATA >>>\n");
			}

            infomsg("V17 RXHDLC_OFF \n");
			RxHDLC_Off( tp, CDS( "V17Train_Check() TRN8" ) );// kein HDLC Check AKOAKOAKOAOAKAOKOAKOAKOAKO

			r->EQZLflag = 0;
			r->PhaseFlag = 1;
			r->count = 0;
		}
		break;
		/*--------------------------------------------------------------------*/
		/*--------------------------------------------- TCF Testphase --------*/
		/*--------------------------------------------------------------------*/
	case _CHECK_TCF:
		di=V17TrellisDecoder(r);

		if(di) r->count=0; else r->count++;		// Peter: couting the zeros of TCF
		if(r->count > 2500)
		{
			tp->RX_TRAIN_OK = 1;
		}
		if( !r->CARRIERFLAG )
		{
			tp->TRAIN_PHASE = 0xffff;
			r->RX_PNR = _TRNDUMM;
			//if(tp->RX_TRAIN_OK ) puts( "TRAIN done OK\n" );
			//else     printf( "TCF mies e COUNT %d\n", r->count );
			//infomsg( "V17Train_Check(): TCF zeros %d\n", r->count );	// liefert nichts richtiges
			
			Call( tp, T30_RXTRAINTCF, CDS( "V17Train_Check(), _CHECK_TCF, T30_RXTRAINTCF" ) );


		}
		break;
		/*--------------------------------------------------------------------*/
		/*--------------------------- Ende Test im TCF -----------------------*/
		/*--------------------------------------------------------------------*/
		/*--------------------------------------------------------------------*/
		/*------------------------------------------------- DataPhase --------*/
		/*--------------------------------------------------------------------*/
	case _DATAPHASE:
		if( tp->RXfinish ) break;
		r->count++;
        /*--- infomsg("TRND %d %d \n", r->count, di); ---*/
		tp->generateSFF( tp, r->SFFmask, V17TrellisDecoder(r));
		break;
		/*--------------------------------------------------------------------*/
		/*------------------------------------------------- Default ----------*/
		/*--------------------------------------------------------------------*/
	case _TRNDUMM:
		break;
	default:
		/*----- puts("default !!!! rxpnr!!!!"); -----*/
		break;

	}
}
