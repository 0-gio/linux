/*---------------------------------------------------------------------------*\
*
*   MODUL	rxv29.c    Modul: QAM-Routinen	FaxG3 - Receiver  V.29
*				   9600 und 7200 baud						 *
			    Samplefrequenz: 8000 Hz
			    Baudrate	    2400 Hz
			    TrÑgerfreq.:    1700 Hz

*   Created	:   12.09.1991	by  rd
*   Last Change :   31.01.1996	by  mb	 .. auf Integerrechnung umgestellt
					 .. 96 kHz Decimatorfrequenz
					 .. neue Baudclock
					 .. Phasensynchronisation geÑndert
					 .. 201er FIR Empfangsfilter Blackman
					 .. Equalizer mit 9 -25 tabs
					 .. AGC in Baudclock integriert
					    ( einmalige Anpassung in TRN2 )
					 .. TRN5 Phase eingefÅgt
					 .. Bclk error(BSVAL) entfernt
\*---------------------------------------------------------------------------*/
#include "T30Modem.h"
//#include <string.h>
//#include "t38.h"
//#include "transmit.h"
//#include "rxv29.h"
#include "sinv29.h"

/*---------------------------------------------------------------------------*\
		   Prototypen  Receiverfunktionen
\*---------------------------------------------------------------------------*/
static	void	rxinit_var	  ( RXV29 *Var );
static	void	Train_Check	  ( T3x *tp, int Quadbit);
static	void	PhaseSync_Init( RXV29 * )  ;

		/*----- 7200 != 9600 -----*/
static	long	Decod72 	  ( RXV29 *Var);
static	long	Decod96 	  ( RXV29 *Var);
static	void	decision96	  (RXV29 *RxV) ;
static	void	decision72	  (RXV29 *RxV) ;

/*---------------------------------------------------------------------------*\
		Gradzahltabellen f¸r SIGNR (9600/7200 bps)
\*---------------------------------------------------------------------------*/
static const int Phi_Dec96[16] =
{ 180, 225, 180, 135, 225, 135, 270, 270,
   90,  90, 315,  45, 315,   0,  45,   0 };
static const int Phi_Dec72[8]  =
{ 180, 225, 135, 270, 90, 315, 45, 0 } ;

#define _Phase()\
{ if(rxv29->RX_PNR==TRN2) tmp1 = (arcustan(rxv29->Yi,rxv29->Yq) - 247) / 2; \
   else \
{ if(rxv29->baudflag == _96) tmp1	= rxv29->Phi - Phi_Dec96[rxv29->SIGNR];	   \
  else  tmp1  = arcustan(rxv29->Yi,rxv29->Yq)	 - Phi_Dec72[rxv29->SIGNR]; \
} \
	if (tmp1 < -180) tmp1  += 360;   \
	if (tmp1 >  180) tmp1  -= 360;   \
	tmp1 += (rxv29->PHSE_ERR_OLD);    \
	if (tmp1> 3600) tmp1 -= 7200;    \
	if (tmp1<-3600) tmp1 += 7200;    \
	rxv29->drehindex = 180 + tmp1/20; \
	rxv29->PHSE_ERR_OLD = tmp1;       \
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#define _CarrierTest(x)\
{\
	if(  rxv29->DiffData < CARRIER_LEVEL_OFF &&	rxv29->DiffData > -CARRIER_LEVEL_OFF )	  \
{ if( rxv29->carrier_count++ > CARRIER_COUNT_MAX)\
{\
	rxv29->CARRIERFLAG=0; if( !tp->TRAIN_TCF ) rxv29->RX_PNR = 0;  \
	if(rxv29->carrier_count == (2400l*6l)) \
    {	infomsg("<<< RXV29 6sec >>>\n");    \
		DCN_EnterState( tp, &RV_Training_error ); \
        return; \
}}}	\
  else rxv29->carrier_count = 0;  \
}


/*----------------------------------------------------------------------------*/
#define _Out_Tri() {if(rxv29->CARRIERFLAG )tp->generateSFF( tp, 0x04,(int) Quadbit ); }
#define _Out_Quad(){if(rxv29->CARRIERFLAG )tp->generateSFF( tp, 0x08,(int) Quadbit ); }

/*=====================================================================*\
-------   Receiver-Modul f¸r Mode: FAX G3 / 9600 / 7200 Baud	 -------
\*=====================================================================*/
void	rx9600	    ( T3x *tp,  const short *datbuf, size_t len )
{
	int  l, sindex, cindex, Quadbit;
	long tmp1,tmp2;
	RXV29 *rxv29 = &tp->ms.rxv29;
	int lstate;


	/*---------------------------------------------------------------------*/
	sindex = rxv29->SinIndex;
	cindex = rxv29->CosIndex;
	//lstate = rxv29->RX_PNR;

	/*----------------------------------------------------------------------------*/
	/*----------------------------------------------------------------------------*/
	/*----------------------------------------------------------------------------*/
	while( len-- )
	{
		lstate = rxv29->RX_PNR;
		/*-----  27.1.97 (mb) Differentieller Carrierdetect -----*/
		tmp1 =	*datbuf++ >> 3;
		rxv29->DiffData = tmp1 - rxv29->DATA;
		rxv29->DATA = tmp1;

		if( rxv29->RX_PNR < TRN3 )
		{
            if( rxv29->RX_PNR < TRN2 ) Train_Check( tp, 0 );
            if (rxv29->RX_PNR < TRN1) continue;
		}
		memcpy( rxv29->IQArray, rxv29->IQArray + 1, 25 * sizeof(long));
		rxv29->IQArray[12] = ( rxv29->DATA * INT_SINV29[ sindex] ) / rxv29->AGC_VAL ;
		rxv29->IQArray[25] = ( rxv29->DATA * INT_SINV29[ cindex] ) / rxv29->AGC_VAL ;
		if( ++sindex >= 80 ) sindex = 0;
		if( ++cindex >= 80 ) cindex = 0;

		BaudClock( rxv29 );
		rxv29->Ticks48k += 12;

		if( rxv29->Ticks48k > 39 )
		{
			l = 40-rxv29->Ticks48k;
			/*------------------------------------------ Anfang 2400 Hz  -----*/
			rxflt( l, rxv29);
			rxv29->Ticks48k -= 40;

			if( rxv29->RX_PNR >= TRN2  )
			{
				if ( rxv29->RX_PNR > TRN2 )    /*-- wenn PhiSync ok --*/
				{
					memcpy(rxv29->UUiq,rxv29->UUiq+1,(2*_EQZLEN-1)*sizeof(long));
					rxv29->UUiq[  (_EQZLEN-1)] = rxv29->RECI >> 9;
					rxv29->UUiq[(2*_EQZLEN-1)] = rxv29->RECQ >> 9;
					equalizer09(rxv29);

				}
				else
				{
					rxv29->Yi = 40 * rxv29->RECI;
					rxv29->Yq = 40 * rxv29->RECQ;
				}
/*---------------------------------------------------------------------------*\
				mb PhaseMult() Ersatz		     Phasenkorrektur
\*---------------------------------------------------------------------------*/
				tmp1 =	rxv29->Yi >> 13;    /*----- |PCVEC| = 1000 ! -----*/
				tmp2 =	rxv29->Yq >> 13;
				rxv29->Yi =  - tmp1 * SinTab360[rxv29->drehindex + 90]
							- tmp2 * SinTab360[rxv29->drehindex] ;
				rxv29->Yq =    tmp1 * SinTab360[rxv29->drehindex]
							- tmp2 * SinTab360[rxv29->drehindex+ 90] ;
/*-------------------------------------------------------------- neu !!! -----*/
/*-------------------------------------------------------------- neu !!! -----*/
/*-------------------------------------------------------------- neu !!! -----*/
				if(rxv29->baudflag == _96)
				{
					decision96(rxv29);
					if( rxv29->RX_PNR >= TRN4  )
					{
						Quadbit = Decod96( rxv29); /*----- rxv29->Quadbit dekodieren ---*/
						if(rxv29->RX_PNR == DATAPHASE)
						{
							_CarrierTest(bKanal);
							_Out_Quad();		// hier Aufruf von tp->generateSFF, also generate1D()
//							infomsg( "q" );
						}
						else 
						{
							Train_Check( tp, Quadbit);
						}
					}
					else 
					{
						Train_Check( tp, 0 );
					}
				}
				/*-------------------------------------- 7200 bps special ----*/
				else
				{
					decision72(rxv29);
					if( rxv29->RX_PNR >= TRN4  )
					{
						Quadbit = Decod72( rxv29); /*----- Tribit dekodieren ---*/
						if(rxv29->RX_PNR == DATAPHASE)
						{
							_Out_Tri();
							_CarrierTest(bKanal);
						}
						else Train_Check( tp, Quadbit);
					}
					else Train_Check( tp, 0 );
				}
				/*------------------------------------------------------------*/
				if( rxv29->EQZLFLAG == 0  )     /*----- Phasensynchronisation -----*/
				{
					if( rxv29->PSLFLAG != 1 ) PhaseSync_Init(rxv29);
					else { _Phase();}
				}
				else  Change_EquKoef(rxv29);

			}
			/*-------------------------------------------- ende 2400 Hz -----*/
		}
		rxv29->BSVAL++; /*--------------------------- Ende do schleife (8kHz) -----*/
		if( lstate == DATAPHASE && rxv29->RX_PNR != DATAPHASE )
		{
			infomsg( "<<< RXV29 --> T30_RXSIGEND >>>\n" );
			Call( tp, T30_RXSIGEND, CDS( "rx9600(), T30_RXSIGEND" ) );

			return;
		}
	}
	rxv29->SinIndex = sindex;
	rxv29->CosIndex = cindex;
}
/*---------------------------------------------------------------------------*\
			RECEIVER FUNKTIONSBlOECKE
\*---------------------------------------------------------------------------*/
/*=====================================================================*\
		   Initialisierung 9600 und 7200 bps
\*=====================================================================*/
void	rxV29init	( T3x *tp, int b96 )
{
	RXV29 *Var = &tp->ms.rxv29;

	infomsg( "<<< RXV29 --- rxV29init B96 %d >>>\n", b96 );
	memset( Var, 0, sizeof( RXV29 ));
	tp->RX_TRAIN_OK = 0;
	Var->baudflag  = b96 ? _96 : _72;
	Var->RX_PNR = TRN_INIT;
	Var->SIG_AMPL = 0;
	rxinit_var ( Var );
	SFFinitDecoder( tp, 1 );
}
/*=====================================================================*\
	 Initialisierung Variablen (9600 und 7200)
\*=====================================================================*/
static	void	rxinit_var     ( RXV29 *Var )
{
	Var->Bclk_count=0;
	Var->Bclk_Status=B_INIT;
	Var->CARRIERFLAG=0;
	Var->PSLFLAG = -1;	 /*----- 1: PhasSync locked  -----*/
	Var->EQZLFLAG = 0;	      /*----- 1: Equalizer in learningmode -*/
	Var->SinIndex = 0 ;
	Var->CosIndex = 20;
	Var->eqz_flag = 0;
	Var->OLDPHAS=0; 		      /*----- alter absoluter Phasenwert -*/
	Var->Ticks48k=0;
	Var->AGC_VAL = INIT_INT_AGC_VAL;
	Var->ScramBuf = 0x02a;
	Var->count=-99;

	Var->BSVAL = 0; 		/*----- Baudclock initialisieren -----*/
	Var->_AnzTicks = 0;
	Var->AnzTicks = 0;
	Var->BCLK[0] = 0; Var->BCLK[1] = 0; Var->BCLK[2] = 0;
	Var->BCLK[3] = 0; Var->BCLK[4] = 0; Var->BCLK[5] = 0;
	Var->OPT_PHAS = 0;

	Var->drehindex = 180;		/*--- =>   (PCVEC) = (1000,0) !  ---*/
	Var->PHSE_ERR_OLD = 0;
	Var->countxxx = 0;
}
/*=====================================================================*\
	     StatusRoutine fÅr Train- & Data-Phase
input:	 Var->baudflag
OutPut:  Systemstatus in Variable  RX_PNR
		RX_PNR : -1 -	Initialwert
			  0 -	NO Carrier
			  1 -	Carrier Detected
			  2 -	PhiSync & BaudClock gelocked
			  3 -	Equalizer im 'learning mode'
			  4 -	gescrambelte ONES
			  5 -	Traintcf Nullen checken
			  6 -	TrainTCF  (warte bis NOCARRIER)
			  7 -	TrainTCF  (Nix mehr)
			  8 -	Data-Phase
\*=====================================================================*/
static void Train_Check( T3x *tp, int Quadbit)
{
	RXV29 *Var = &tp->ms.rxv29;
	int i;

	/*----------------------------------------------------- NoCarrier ?? ---------*/
	if(Var->DiffData < CARRIER_LEVEL_OFF && Var->DiffData > -CARRIER_LEVEL_OFF )
	{
		if( Var->carrier_count++ > CARRIER_COUNT_MAX)
		{
			if(!tp->TRAIN_TCF ) Var->RX_PNR = TRN0;
			else if(Var->RX_PNR<TRN4) Var->RX_PNR = TRN0;
			Var->SIG_AMPL = 0;
			Var->CARRIERFLAG=0;
			/*----- if((Var->carrier_count & 0xff) == 0) debug_S("&"); -----*/
			/*----- if(Var->carrier_count > (8000l*6l)) -----*/
			if(Var->carrier_count == (8000*6l))
			{
				infomsg("<<< RXv29 6 s Carrier Down!!>>\n");
				// akoakaok DCN0_Abbau( 0x11,T30pars[Var->bkanal]);
		        DCN_EnterState( tp, &RV_Remote_procedure_error );
			}
		}
	}
	else Var->carrier_count = 0;

	switch( Var->RX_PNR )
	{
	case TRN_INIT:
		break;

		/*----------------------------------------------------------------------------*/
	case TRN0:
		rxinit_var( Var );	 /*----- Ñndert sig_ampl nicht -----*/
		Var->AGC_VAL = INIT_INT_AGC_VAL;

		if(Var->DiffData<0) Var->SIG_AMPL = -Var->DiffData + ((3 * Var->SIG_AMPL ) >> 2 );
		else				Var->SIG_AMPL =  Var->DiffData + ((3 * Var->SIG_AMPL ) >> 2 );

		if ( Var->SIG_AMPL > (4*CARRIER_LEVEL_ON) )   /*----- sigampl = 4* amplitude -----*/
		{
			Var->RX_PNR = TRN1;
			Var->SIG_AMPL = 0;
			Var->CARRIERFLAG=1;
			Var->carrier_count=0;
			Var->count = 0;
			// infomsg( "oh");
		}
		break;

		/*----------------------------------------------------------------------------*/
	case TRN1:
		Var->count=0;
		/*----- Achtung: auf TRN2 wird in Baudclock gesetzt -----*/
		break;

		/*----------------------------------------------------------------------------*/
	case TRN2:			/*===== looking for TrainSeg = 3 =====*/
		i = arcustan(Var->Yi,Var->Yq);
		if(Var->PSLFLAG!=1) { Var->count = Var->countxxx = 0; }
		if(i>255) Var->countxxx += 2;

		if( (!Var->eqz_flag) && Var->PSLFLAG==1 && ((i>0) && (i<135)))
		{
			if(Var->count > 30 )
			{
				Var->eqz_flag = 1;

				if(Var->RX_SignalDetect && !tp->TRAIN_TCF )
				{
					Var->RX_PNR = DATAPHASE;
					infomsg("<<< RXV29 -> DATAPHASE >>>\n");
				}
				if( (Var->countxxx < Var->count + 4) && (Var->countxxx > Var->count -4))
				{
					Var->RX_SignalDetect = 1;
					infomsg(" <<< Var->RX_SignalDetect >>>\n");
				}
				else
				{
					Var->RX_PNR = 1;
					infomsg(" <<< RXV29 kein V29 ! >>>\n");
				}
			}
			else
			{
				Var->RX_PNR = 1; 
				infomsg("<<< yRXv29 kein V29Signal! -> TRN1 >>>\n");
		
			/*	T30pars[ Var->bkanal ]->dochKeinFax = 1;*/ /* AKOAKAOKAOKAOAKOAKOAKOAKAOKAO*/
			}
			Var->count = 0;
		}

		memcpy(Var->UUiq,Var->UUiq+1,(2* _EQZLEN - 1)*sizeof(long));
		Var->UUiq[	 _EQZLEN-1 ] = Var->RECI >> 9;
		Var->UUiq[(2*_EQZLEN-1)] = Var->RECQ >> 9;

		Var->count++;     /*----- erst hier!!!!! -----*/
		if( Var->eqz_flag )
		{
			if( Var->count == EQZ_DELAY )
			{   /*----- Delay fÅr Adaption ----*/
				Var->EQZLFLAG=1;
				Var->RX_PNR = TRN3;
				Var->count = 0;
			}
		}
		break;
		/*----------------------------------------------------------------------------*/
	case TRN3:		     /*===== EQZ in TrainSeg 3 9600 bps  =====*/
		if(Var->count >_SWITCH_LRN2) Var->EQZLFLAG = 3;
		else if(Var->count >_SWITCH_LRN) Var->EQZLFLAG = 2;
		if(Var->baudflag==_96)
		{
			if( Var->count++ >= TR3ANZ-APPROX)
			{
				Var->EQZLFLAG=0;
				if( !(Var->SIGNR==13) && !(Var->SIGNR==3) )
				{
					Var->RX_PNR = TRN4;
					Var->count = 0;     /*-----  -----*/
					// infomsg( "4a" );
					break;
				}
			}
			/*-- Errorvektor fÅr adaptiven Equalizer aus der PrÑambel --*/
			if (trainSegV29( &Var->ScramBuf, 1, 0 ))
			{ Var->DECI = -3l; Var->DECQ = 3l; }
			else	      { Var->DECI =  3l; Var->DECQ = 0l; }
			break;
		}
		else
		{					/*----- 7200 bps -----*/
			if( Var->count++ >= TR3ANZ-APPROX)
			{
				Var->EQZLFLAG=0;
				if( !((Var->DECI == 3) && (Var->DECQ == 0))
					&& ((Var->DECI == -1) && (Var->DECQ == 1)) )
				{
					Var->RX_PNR = TRN4;
					//infomsg("4b");
					Var->count = 0;  /*----- fÅr trn4 initialisieren -----*/
					break;
				}
			}
			if (trainSegV29( &Var->ScramBuf, 1, 0 ))
			{ Var->DECI = -1l; Var->DECQ = 1l; }
			else	     { Var->DECI =  3l; Var->DECQ = 0l; }
			break;
		}

		/*----------------------------------------------------------------------------*/
	case TRN4:			     /*===== EQZ in TrainSeg 4	 =====*/
		if ( ++Var->count == TR4ANZ)
		{
			Var->RX_PNR = TRN5;
			Var->count = 0;
			Var->SigQual = 0;
		}
		break;
		/*---------------------------------- 48 SI scrambled 1 -----------------------*/
	case TRN5:
		if(Var->count++ > 47)
		{
			tp->RX_TRAIN_OK = 0;
			Var->count = 0;
			if( tp->TRAIN_TCF )
			{
				infomsg( "<<< RXV29 start TCF >>>\n" );
				Var->RX_PNR = TRN6;
			}
			else
			{
				Var->RX_PNR = DATAPHASE;
				infomsg( "<<< RXV29 Data >>>\n" );
				//InitializeECMparams( tp );    // todo co Var->bkanal ?
				tp->TRAIN_PHASE = 0xffff;
				RxHDLC_Off( tp, CDS( "Train_Check() V29 TRN5" ) );// kein HDLC Check AKOAKOAKOAOAKAOKOAKOAKOAKO
			}
		}
		break;
		/*---------------------------------------  Test im TCF -----------------------*/
	case TRN6:
		if(Quadbit) Var->count=0; else Var->count++;
		if(Var->count > 2500) {
			tp->RX_TRAIN_OK = 1;
			//infomsg (" Train_Check() rxv29.c: tp->RX_TRAIN_OK = 1\n" );
		}

		/*---------------------------------- Bedingungsversch‰rfung -----*/
		if( !Var->CARRIERFLAG )
		{
			Var->RX_PNR = TRNDUMM;
			tp->TRAIN_PHASE = 0xffff;
			//infomsg( "V29 Train_Check(): TCF zeros %d\n", Var->count );

			//if( tp->RX_TRAIN_OK ) infomsg( "TRAIN done" );
			//else					 infomsg( "TCF mies e");

			Call( tp, T30_RXTRAINTCF, CDS( "Train_Check(), TRN6, T30_RXTRAINTCF" ) );

		}
		break;
	case TRN7:
		if( !Var->CARRIERFLAG )
		{ 
			tp->TRAIN_PHASE = 0xffff;
			Var->RX_PNR = TRNDUMM;
			infomsg( "<<< RXV29 TRAIN done >>>\n" );
		}
	}
	//akoakaok	CARRIER( Var->bkanal ) = (int) Var->CARRIERFLAG;
}

/*=====================================================================*\
		    Dekodieren der I/Q-Signale
    Input:  Index des Quads	<Var->SIGNR>
    Output: Quadbit		<Var->Quadbit>
\*=====================================================================*/
static long Decod96(RXV29 *Var) {

static const long QuadPhas[8] = {  1,  0 , 2,  3,   7,	 6,   4,   5 };
static const long QUADAMP[16] = { 8,	8, 0, 8, 0, 0, 8, 0, 0, 8, 0, 0, 8, 0, 8,  8 };
static const long QUADPHAS[16] = { 4, 5, 4, 3, 5, 3, 6, 6, 2, 2, 7, 1, 7, 0, 1, 0, };

    unsigned long DSCR;
    long    PHASE, AMP, index, qb,quad ;

    PHASE = QUADPHAS[Var->SIGNR];
    AMP   = QUADAMP[Var->SIGNR];
    index  = PHASE - Var->OLDPHAS;		  /*----- Phasenwechsel  -----*/
    if (index < 0) index +=8;
    qb = QuadPhas[index] + AMP; 		  /*--- + AmplitudenWert -----*/
    Var->OLDPHAS = PHASE;
						     /*----- Descrambler -----*/
    DSCR     = Var->ScramBuf;
    quad      = (( qb ^ ( DSCR >> 14 ) ^ ( DSCR >> 19 )  ) & 0x0f );
    Var->ScramBuf = ( DSCR << 4 ) | qb;
    return quad;
}
/*=====================================================================*\
		Initialisierung der PhasenSynchronisation

    Input:     Yi, Yq	-   komplexer Rx-Vektor
			-   => DECI, DECQ nach PrÑambel festlegen
	       PSLFLAG	-   Status von Phasesync
			    -1:  Anfang der Synchronisation
			     0:  Phasenkorrektur berechnen
			     1:  Phi locked
    Output     drehindex    => komplexer PhasenkorrekturVektor PCVEC
	       PHSE_ERR_OLD drehindex(in ¯)
\*=====================================================================*/
static void PhaseSync_Init( RXV29 *Var ) {
long tmp;

    if(Var->PSLFLAG==-1)			      /*-- nimm A zum Test --*/
	{
	Var->SIGNR = 12;  /* A */
	tmp =  arcustan(Var->Yi,Var->Yq) -  315;  /*----- A -----*/
	if (tmp<-180) tmp=tmp+360;
	if (tmp>180) tmp=tmp-360;
	Var->PHSE_ERR_OLD = tmp*20;    /*----- PHSE_ERR -3600 bis +3600 -----*/
	Var->drehindex = 180 + tmp;
	Var->PSLFLAG=0;
	return;
	}

    if(Var->PSLFLAG==0)
	{
	Var->SIGNR = 2; 			/*--- Annahme: B ---*/
	tmp = arcustan(Var->Yi,Var->Yq) - 180;
	if (tmp<-180) tmp=tmp+360;
	if (tmp>180) tmp=tmp-360;
	if (tmp>70 || tmp <-70) 		/*----- dann wars doch A -----*/
	    {
	    Var->PSLFLAG=1;
	    Var->PHSE_ERR_OLD += 135*20;	      /*----- 135 drehen -----*/
	    if(Var->PHSE_ERR_OLD > 20*180) Var->PHSE_ERR_OLD-=7200;
	    if(Var->PHSE_ERR_OLD < -20*180) Var->PHSE_ERR_OLD+=7200;
	    Var->drehindex = 180 + Var->PHSE_ERR_OLD/20;
	    Var->PSLFLAG=1;
	    return ;
	    }
	else
	    {					    /*----- Es war ein B -----*/
	    Var->PSLFLAG=1;
	    /*----- Var->PHSE_ERR_OLD += tmp * 10;     -----*//*----- Mitteln mit letzem -----*/
	    if(Var->PHSE_ERR_OLD > 20*180) Var->PHSE_ERR_OLD-=7200;
	    if(Var->PHSE_ERR_OLD < -20*180) Var->PHSE_ERR_OLD+=7200;
	    return ;
	    }
	 }
}
/*---------------------------------------------------------------------------*\
		    Dekodieren der I/Q-Signale
    Input:  Index des tribits	<SIGNR>
    Output: TRIBIT		<TRIBIT>
    DeScrambler Polynom x-18 ^ x-23
\*---------------------------------------------------------------------------*/
static long Decod72(RXV29 *Var) {
long	index, PHASE ,TriBit,tri;
unsigned long DSCR;

static const long TRINR[8] = { 4, 5, 3, 6, 2, 7, 1, 0 };
static const long TriPhas[8] =	{  1,  0 , 2,  3,   7,	 6,   4,   5 };
			   /*----  0¯ 45¯ 90¯ 135¯ 180¯ 225¯ 270¯ 315¯	----*/

    PHASE = TRINR[Var->SIGNR];
    index  = PHASE - Var->OLDPHAS;		 /*----- Phasenwechsel	-----*/
    if (index < 0) index +=8;
    TriBit = TriPhas[index];			 /*--- SignalWert	-----*/
    Var->OLDPHAS = PHASE;			 /*----- akt. Phase merken --*/

						    /*----- Descrambler -----*/
    DSCR     = Var->ScramBuf;
    tri      =	(( TriBit  ^ ( DSCR >> 15 ) ^ ( DSCR >> 20 )  ) & 0x07 );
    Var->ScramBuf = ( DSCR << 3 ) | TriBit ;
    return( tri );
}

/*---------------------------------------------------------------------------*\
     input: Yi,Yq				   decision72()
     output: SIGNR,DECI,DECQ
\*---------------------------------------------------------------------------*/
static void decision72(RXV29 *RxV) {
    long tmp1,tmp2;
    tmp1 = RxV->Yi;
    tmp2 = RxV->Yq;
    RxV->Phi = arcustan(tmp1,tmp2);
    if(tmp1 > 2000000)	     { RxV->SIGNR = 7; RxV->DECI = 3; RxV->DECQ = 0; }
    else if(tmp1 < -2000000) { RxV->SIGNR = 0; RxV->DECI = -3; RxV->DECQ = 0; }
    else if(tmp2 > 2000000)  { RxV->SIGNR = 4; RxV->DECI = 0; RxV->DECQ = 3; }
    else if(tmp2 < -2000000) { RxV->SIGNR = 3; RxV->DECI = 0; RxV->DECQ = -3; }
    else {
	if(tmp1 > 0) {
	    if(tmp2 > 0)     { RxV->SIGNR = 6; RxV->DECI = 1; RxV->DECQ = 1; }
	    else	     { RxV->SIGNR = 5; RxV->DECI = 1; RxV->DECQ = -1; }
	    }
	else {
	    if(tmp2 >  0)    { RxV->SIGNR = 2; RxV->DECI = -1; RxV->DECQ = 1; }
	    else	     { RxV->SIGNR = 1; RxV->DECI = -1; RxV->DECQ =-1; }
	    }
	}
}

/*---------------------------------------------------------------------------*\
     input: Yi,Yq				   decision96()
     output: SIGNR,DECI,DECQ
\*---------------------------------------------------------------------------*/
static void decision96(RXV29 *RxV) {
    long i;
    i = arcustan(RxV->Yi,RxV->Yq);
    RxV->Phi = i;
    i = (i+22)/45;
    if (i > 7) i = 0;
    switch(i) {
	case 0: if(RxV->Yi>4000000)	 {RxV->SIGNR = 15; RxV->DECI = 5; RxV->DECQ = 0;    }
		else if(RxV->Yi>2000000) {RxV->SIGNR = 13; RxV->DECI = 3; RxV->DECQ = 0;    }
		else { if(RxV->Yq>0)	 {RxV->SIGNR = 11; RxV->DECI = 1; RxV->DECQ = 1;    }
		       else		 {RxV->SIGNR = 10; RxV->DECI = 1; RxV->DECQ = -1;   }
		     }
		break;
	case 2: if(RxV->Yq>4000000)	 {RxV->SIGNR = 9;  RxV->DECI = 0; RxV->DECQ = 5;    }
		else if(RxV->Yq>2000000) {RxV->SIGNR = 8;  RxV->DECI = 0; RxV->DECQ = 3;    }
		else { if(RxV->Yi>0)	 {RxV->SIGNR = 11; RxV->DECI = 1; RxV->DECQ = 1;    }
		       else		 {RxV->SIGNR = 5 ; RxV->DECI = -1; RxV->DECQ = 1;   }
		     }
		break;
	case 4: if(RxV->Yi<-4000000)	  {RxV->SIGNR = 0; RxV->DECI = -5; RxV->DECQ = 0;    }
		else if(RxV->Yi<-2000000) {RxV->SIGNR = 2; RxV->DECI = -3; RxV->DECQ = 0;    }
		else { if(RxV->Yq>0)	  {RxV->SIGNR = 5; RxV->DECI = -1; RxV->DECQ = 1;    }
		       else		  {RxV->SIGNR = 4; RxV->DECI = -1; RxV->DECQ = -1;   }
		     }
		break;
	case 6: if(RxV->Yq<-4000000)	  {RxV->SIGNR = 6; RxV->DECI = 0; RxV->DECQ = -5;    }
		else if(RxV->Yq<-2000000) {RxV->SIGNR = 7; RxV->DECI = 0; RxV->DECQ = -3;    }
		else { if(RxV->Yi>0)	  {RxV->SIGNR = 10;RxV->DECI = 1; RxV->DECQ = -1;    }
		       else		  {RxV->SIGNR = 4; RxV->DECI = -1; RxV->DECQ = -1;   }
		     }
		break;
	case 1: if(RxV->Yq > -RxV->Yi + 4000000) {RxV->SIGNR = 14; RxV->DECI = 3; RxV->DECQ = 3;   }
		else				 {RxV->SIGNR = 11; RxV->DECI = 1; RxV->DECQ = 1;   }
		break;
	case 3: if(RxV->Yq > RxV->Yi + 4000000) {RxV->SIGNR = 3;   RxV->DECI = -3; RxV->DECQ = 3;   }
		else				{RxV->SIGNR = 5;  RxV->DECI = -1; RxV->DECQ = 1;   }
		break;
	case 5: if(RxV->Yq > -RxV->Yi - 4000000) {RxV->SIGNR = 4;  RxV->DECI = -1; RxV->DECQ = -1;   }
		else				 {RxV->SIGNR = 1;  RxV->DECI = -3; RxV->DECQ = -3;   }
		break;
	case 7: if(RxV->Yq >  RxV->Yi - 4000000) {RxV->SIGNR = 10; RxV->DECI = 1; RxV->DECQ = -1;   }
		else				 {RxV->SIGNR = 12; RxV->DECI = 3; RxV->DECQ = -3;   }
		break;
	default: break;
	}
}
/*=====================================================================*\
	Trainscrambler Vorbesetzung  010.1010  0x2a
\*=====================================================================*/
int	trainSegV29	( unsigned long *scram, int phase1, int phase0	)
{
	int	di;

	di	 = (int ) ( *scram & 0x01 );
	*scram >>= 1;
	*scram	|= ( (( *scram ) ^ di ) & 0x01 ) << 6;
	return( di ? phase1 : phase0 );
}
