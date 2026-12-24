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
#define TTTEST

#include <string.h>


#include <stdlib.h>
#include "fdebug.h"
#include "transmit.h"
#include "faxcapi.h"
#include "modkerne.h"


#include "rxv29.h"
#include "rx_tabs.h"
#include "rxfilter.h"
#include "eqlz.h"
#include "sinv29.h"

/*---------------------------------------------------------------------------*\
		   Prototypen  Receiverfunktionen
\*---------------------------------------------------------------------------*/
static	void	rxinit_var	  ( RXV29 *Var );
static	void	Train_Check	  ( RXV29 *,long Quadbit);
static	void	PhaseSync_Init	  ( RXV29 * )  ;

		/*----- 7200 != 9600 -----*/
static	long	Decod72 	  ( RXV29 *Var);
static	long	Decod96 	  ( RXV29 *Var);
static	void	decision96	  (RXV29 *RxV) ;
static	void	decision72	  (RXV29 *RxV) ;

/*---------------------------------------------------------------------------*\
		Gradzahltabellen fÅr SIGNR (9600/7200 bps)
\*---------------------------------------------------------------------------*/
static	long Phi_Dec96[16] = { 180, 225, 180, 135, 225, 135, 270, 270,
				90,  90, 315,  45, 315,   0,  45,   0 };
static	long Phi_Dec72[8]  = { 180, 225, 135, 270, 90, 315, 45, 0 } ;

#define _Phase()    { if(rxv29.RX_PNR==TRN2) tmp1 = (arcustan(rxv29.Yi,rxv29.Yq) - 247) / 2; \
		      else \
		      { if(rxv29.baudflag == _96) tmp1	= rxv29.Phi - Phi_Dec96[rxv29.SIGNR];	   \
			else  tmp1  = arcustan(rxv29.Yi,rxv29.Yq)	 - Phi_Dec72[rxv29.SIGNR]; \
		      } \
		      if (tmp1 < -180) tmp1  += 360;   \
		      if (tmp1 >  180) tmp1  -= 360;   \
		      tmp1 += (rxv29.PHSE_ERR_OLD);    \
		      if (tmp1> 3600) tmp1 -= 7200;    \
		      if (tmp1<-3600) tmp1 += 7200;    \
		      rxv29.drehindex = 180 + tmp1/20; \
		      rxv29.PHSE_ERR_OLD = tmp1;       \
		    }
/*============================================================================*/
/*---------------------------------------------------------------------------*\
			 Ausgabe aufm Transputer
\*---------------------------------------------------------------------------*/
#define _CarrierTest(x) { if(  rxv29.DiffData < CARRIER_LEVEL_OFF &&	  \
			       rxv29.DiffData > -CARRIER_LEVEL_OFF )	  \
			  { if( rxv29.carrier_count++ > CARRIER_COUNT_MAX)\
			    { debug_S("o");   \
			      rxv29.CARRIERFLAG=0; if( !TRAIN_TCF( rxv29.bkanal)) rxv29.RX_PNR = 0;  \
			      CARRIER(bKanal) = (int) rxv29.CARRIERFLAG; \
			      if(rxv29.carrier_count == (2400l*6l)) \
			      { debug_S("6sec"); DCN0_Abbau( 0x11,T30pars[bKanal]); return; \
			      } \
			    }	\
			  }	\
			  else rxv29.carrier_count = 0;  \
			}

/*----------------------------------------------------------------------------*/
#define _Out_Tri()  { if(rxv29.CARRIERFLAG ) tp->generateSFF( tp, &rxv29.sff, 0x04, (int) Quadbit ); }
#define _Out_Quad() { if(rxv29.CARRIERFLAG ) tp->generateSFF( tp, &rxv29.sff, 0x08, (int) Quadbit ); }

/*----------------------------------------------------------------------------*/
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
/*=====================================================================*\
-------   Receiver-Modul fÅr Mode: FAX G3 / 9600 / 7200 Baud	 -------
\*=====================================================================*/
void	rx9600	    ( int bKanal, unsigned char *datbuf, int len )
{
	long l;
	long sindex, cindex;
	long tmp1,tmp2;
	long Quadbit;
	RXV29 rxv29;
	T30PARAMS *tp = T30pars[ bKanal ];

/*---------------------------------------------------------------------*/
	if( tp->RXfinish ) return;
#ifdef RD_B1
	if( STATES[0] && STATES[1] && RD_DEVID < 100 )
	{ DCN0_Abbau( ErrRXDataOverflow,  tp );
	  return;
	}
#endif
	rxv29 = tp->ms.r9;

sindex = rxv29.SinIndex;
cindex = rxv29.CosIndex;
#ifdef	FDEBUGy
 if( TRAIN_TCF( rxv29.bkanal ) ) mbOutDebugRx( datbuf, len );
#endif
/*----------------------------------------------------------------------------*/
/*----------------------------------------------------------------------------*/
/*----------------------------------------------------------------------------*/
while ( len-- )
						    /*----- Anfang 8kHz -----*/
    {
/*-----  27.1.97 (mb) Differentieller Carrierdetect -----*/
	tmp1 =	(long)revPCMtab[ *datbuf++ ] ;
	rxv29.DiffData = tmp1 - rxv29.DATA;
	rxv29.DATA = tmp1;
    /*----- rxv29.DATA = (long)revPCMtab[ *datbuf++ ] ; -----*/

    if( rxv29.RX_PNR < TRN3 )
	{
		if(test300(rxv29.DATA , &rxv29.baud300 ) > 6)
		{
			debug_C('f' );
			if(rxv29.RX_SignalDetect)	tp->carrierLost = 1;
			else						tp->dochKeinFax = 1;
	    }
	if( rxv29.RX_PNR < TRN2 ) Train_Check(&rxv29, 0 );
	if (rxv29.RX_PNR < TRN1) continue;
	}

    memcpy(rxv29.IQArray,rxv29.IQArray+1,25*sizeof(long));
    rxv29.IQArray[12] = ( rxv29.DATA * INT_SINV29[ sindex] ) / rxv29.AGC_VAL ;
    rxv29.IQArray[25] = ( rxv29.DATA * INT_SINV29[ cindex] ) / rxv29.AGC_VAL ;
    sindex = rxv29.nextIND[ sindex ];
    cindex = rxv29.nextIND[ cindex ];

/*----------------------------------------------------------------------------*/

    BaudClock(&rxv29);

#ifdef _DEBUG_GRAF
    l=-12;
    while (l++)
	{		    /*----------------------------------- 96 kHz -----*/
	rxv29.Ticks48k++;
	rxflt(l,&rxv29);
	if(rxv29.RX_PNR<DATAPHASE )
	lineiq ( (double)rxv29.RECI/252000.0, (double)rxv29.RECQ/252000.0, 1 );
#else
	rxv29.Ticks48k += 12;
#endif

	if(rxv29.Ticks48k > 39)
	    {
#ifndef _DEBUG_GRAF
	    l=40-rxv29.Ticks48k;
#endif
	    /*------------------------------------------ Anfang 2400 Hz  -----*/
	    rxflt(l,&rxv29);
	    rxv29.Ticks48k -= 40;
#ifdef _DEBUG_GRAF
	    debug_RIQ(&rxv29);
#endif


	    if( rxv29.RX_PNR >= TRN2  )
/*----------------------------------------------------------------------------*/
		{
		if ( rxv29.RX_PNR > TRN2 )    /*-- wenn PhiSync ok --*/
		   {
			memcpy(rxv29.UUiq,rxv29.UUiq+1,(2*_EQZLEN-1)*sizeof(long));
			rxv29.UUiq[  (_EQZLEN-1)] = rxv29.RECI >> 9;
			rxv29.UUiq[(2*_EQZLEN-1)] = rxv29.RECQ >> 9;
			equalizer09(&rxv29);
		   }
		else
		   {
		   rxv29.Yi = 40 * rxv29.RECI;
		   rxv29.Yq = 40 * rxv29.RECQ;
		   }

/*---------------------------------------------------------------------------*\
    mb PhaseMult() Ersatz		     Phasenkorrektur
\*---------------------------------------------------------------------------*/

/*-------------------------------------------------------------- neu !!! -----*/
/*-------------------------------------------------------------- neu !!! -----*/
/*-------------------------------------------------------------- neu !!! -----*/
#ifdef _3L
		tmp1 =	rxv29.Yi / 8192;    /*----- |PCVEC| = 1000 ! -----*/
		tmp2 =	rxv29.Yq / 8192;
#else
		tmp1 =	rxv29.Yi >> 13;    /*----- |PCVEC| = 1000 ! -----*/
		tmp2 =	rxv29.Yq >> 13;
#endif
		rxv29.Yi =  - tmp1 * SinTab360[rxv29.drehindex + 90]
			    - tmp2 * SinTab360[rxv29.drehindex] ;
		rxv29.Yq =    tmp1 * SinTab360[rxv29.drehindex]
			    - tmp2 * SinTab360[rxv29.drehindex+ 90] ;

/*-------------------------------------------------------------- neu !!! -----*/
/*-------------------------------------------------------------- neu !!! -----*/
/*-------------------------------------------------------------- neu !!! -----*/
#ifdef FDEBUG
		debug_YIQ(rxv29.Yi,rxv29.Yq,rxv29.RX_PNR);
#endif
/*---------------------------------------------------------------------*/
		if(rxv29.baudflag == _96)
		{ decision96(&rxv29);
		  if( rxv29.RX_PNR >= TRN4  )
		  { Quadbit = Decod96( &rxv29); /*----- rxv29.Quadbit dekodieren ---*/
		    if(rxv29.RX_PNR == DATAPHASE)
		    {
		      _CarrierTest(bKanal);
		      _Out_Quad();
		    }
		    else Train_Check( &rxv29 ,Quadbit);
		  }
		  else Train_Check( &rxv29, 0 );
		}
		/*-------------------------------------- 7200 bps special ----*/
		else
		{ decision72(&rxv29);
		  if( rxv29.RX_PNR >= TRN4  )
		  {
		    Quadbit = Decod72( &rxv29); /*----- Tribit dekodieren ---*/
		    if(rxv29.RX_PNR == DATAPHASE)
		    {
		      _Out_Tri();
		      _CarrierTest(bKanal);
		    }
		    else Train_Check( &rxv29 ,Quadbit);
		  }
		  else Train_Check( &rxv29, 0 );
		}

		/*------------------------------------------------------------*/

		if( rxv29.EQZLFLAG==0  )     /*----- Phasensynchronisation -----*/
		    {
		    if( rxv29.PSLFLAG != 1 ) PhaseSync_Init(&rxv29);
		    else { _Phase();}
		    }
		else  Change_EquKoef(&rxv29);

	     }
	     /*-------------------------------------------- ende 2400 Hz -----*/

#ifdef _DEBUG_GRAF
	    }		       /*--------------------------- ende 96 kHz -----*/
#endif

	}
	rxv29.BSVAL++; /*--------------------------- Ende do schleife (8kHz) -----*/
    }

/*---------------------------------------------------------------------*/
	rxv29.SinIndex = sindex;
	rxv29.CosIndex = cindex;
	T30pars[bKanal]->ms.r9 = rxv29;
}
/*---------------------------------------------------------------------------*\
			RECEIVER FUNKTIONSBlOECKE
\*---------------------------------------------------------------------------*/
/*=====================================================================*\
		   Initialisierung 9600 und 7200 bps
\*=====================================================================*/
void	rxV29init	( int bKanal, int b96 )
{
	int i;
	RXV29 *Var = &T30pars[bKanal]->ms.r9;

/*---------------------------------------------------------------------*/
	memset( Var, 0, sizeof( RXV29 ));
	Var->bkanal = bKanal;
	RX_TRAIN_OK(bKanal) = 0;

#if defined ( FDEBUG )
	CA_PRINTF( "rxV29init B96 %d\n", b96 );
#endif
	Var->baudflag  = b96 ? _96 : _72;
	Var->RX_PNR = TRN_INIT;
	Var->SIG_AMPL = 0;
	rxinit_var     ( Var );

	Var->nextIND = T30pars[bKanal]->INDICES;
	for( i = 0; i < 80; i++ )
	  Var->nextIND[i] = i + 1;
	Var->nextIND[79] = 0;
	SFFinitLine( T30pars[bKanal], &Var->sff, 1 );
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
static void Train_Check(RXV29 *Var,long Quadbit) {

long i;
/*----------------------------------------------------- NoCarrier ?? ---------*/
    if(Var->DiffData < CARRIER_LEVEL_OFF && Var->DiffData > -CARRIER_LEVEL_OFF )
	{
	if( Var->carrier_count++ > CARRIER_COUNT_MAX)
	    {
#ifdef FDEBUG
if (Var->carrier_count == CARRIER_COUNT_MAX+1)	debug_S( "$" );
#endif
	    if(!TRAIN_TCF(Var->bkanal)) Var->RX_PNR = TRN0;
	    else if(Var->RX_PNR<TRN4) Var->RX_PNR = TRN0;
	    Var->SIG_AMPL = 0;
	    Var->CARRIERFLAG=0;
	    /*----- if((Var->carrier_count & 0xff) == 0) debug_S("&"); -----*/
	    /*----- if(Var->carrier_count > (8000l*6l)) -----*/
	    if(Var->carrier_count == (8000*6l))
		{
		debug_S("6 s Carrier Down!!");
		DCN0_Abbau( 0x11,T30pars[Var->bkanal]);
		}
	    }
	}
    else Var->carrier_count = 0;

/*----------------------------------------------------------------------------*/
    switch( Var->RX_PNR )
	{
	case TRN_INIT:
	    break;

/*----------------------------------------------------------------------------*/
	case TRN0:
	    rxinit_var( Var );	 /*----- Ñndert sig_ampl nicht -----*/
	    Var->AGC_VAL = INIT_INT_AGC_VAL;
					 /*----- Signalamplitudenfilter -----*/
#ifdef _3L
	    if(Var->DiffData<0) Var->SIG_AMPL = -Var->DiffData + (3 * Var->SIG_AMPL )/4;
	    else		Var->SIG_AMPL =  Var->DiffData + (3 * Var->SIG_AMPL )/4;
#else
	    if(Var->DiffData<0) Var->SIG_AMPL = -Var->DiffData + ((3 * Var->SIG_AMPL ) >> 2 );
	    else		Var->SIG_AMPL =  Var->DiffData + ((3 * Var->SIG_AMPL ) >> 2 );
#endif
	    if ( Var->SIG_AMPL > (4*CARRIER_LEVEL_ON) )   /*----- sigampl = 4* amplitude -----*/
	    {
		Var->RX_PNR = TRN1;
		Var->SIG_AMPL = 0;
		Var->CARRIERFLAG=1;
		Var->carrier_count=0;
		Var->count = 0;
		memset(&Var->baud300,0,sizeof(TESTRX300));
debug_S( "oh");

	    }
	    break;

/*----------------------------------------------------------------------------*/
	case TRN1:
	    Var->count=0;
		     /*----- Achtung: auf TRN2 wird in Baudclock gesetzt -----*/
	    break;

/*----------------------------------------------------------------------------*/
	case TRN2:			/*===== looking for TrainSeg = 3 =====*/
	    i = (long)arcustan(Var->Yi,Var->Yq);
	    if(Var->PSLFLAG!=1) { Var->count = Var->countxxx = 0; }
	    if(i>255) Var->countxxx += 2;

	    if( (!Var->eqz_flag) && Var->PSLFLAG==1 && ((i>0) && (i<135)))
		    {
		    if(Var->count > 30 )
			{
			Var->eqz_flag = 1;

			if(Var->RX_SignalDetect && !TRAIN_TCF(Var->bkanal)) {
				    Var->RX_PNR = DATAPHASE;
				    debug_S(" -> DATAPHASE\n");
				    }
			if( (Var->countxxx < Var->count + 4) && (Var->countxxx > Var->count -4) ) {
			    Var->RX_SignalDetect = 1;
			    }
			else {
			    Var->RX_PNR = 1;
			    debug_S(" kein V29 ! ");
			    }
			}
		    else { Var->RX_PNR = 1; debug_S(" kein V29Signal! -> TRN1 ");
/*	T30pars[ Var->bkanal ]->dochKeinFax = 1; /** AKOAKAOKAOKAOAKOAKOAKOAKAOKAO*/
				}
		    Var->count = 0;
		    }

	    memcpy(Var->UUiq,Var->UUiq+1,(2* _EQZLEN - 1)*sizeof(long));
#ifdef _3L
	    Var->UUiq[	 _EQZLEN-1 ] = Var->RECI / 512;
	    Var->UUiq[(2*_EQZLEN-1)] = Var->RECQ / 512;
#else
	    Var->UUiq[	 _EQZLEN-1 ] = Var->RECI >> 9;
	    Var->UUiq[(2*_EQZLEN-1)] = Var->RECQ >> 9;
#endif
	    Var->count ++;     /*----- erst hier!!!!! -----*/
	    if( Var->eqz_flag ) {
		    if( Var->count == EQZ_DELAY ) {   /*----- Delay fÅr Adaption ----*/
			Var->EQZLFLAG=1;
			Var->RX_PNR = TRN3;
debug_C('3');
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
debug_C('4' );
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
debug_C('4');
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
debug_C('5');
		Var->RX_PNR = TRN5;
		Var->count = 0;
		Var->SigQual = 0;
	    }
	    break;
/*---------------------------------- 48 SI scrambled 1 -----------------------*/
	case TRN5:

	     if(Var->count++ > 47)
		{
#ifdef  TTTEST
		RX_TRAIN_OK( Var->bkanal) = 0;
#else
		RX_TRAIN_OK( Var->bkanal) = 1;
#endif
		Var->count = 0;
		if( TRAIN_TCF( Var->bkanal ) ) {
debug_C( 'T' );
		    Var->RX_PNR = TRN6;
		    }
		else
		   {
		   Var->RX_PNR = DATAPHASE;
debug_C( 'D' );
		   InitializeECMparams( T30pars[Var->bkanal] );
		   RX_TRAIN( Var->bkanal ) = 0;
		   TRAIN_PHASE( Var->bkanal ) = 0xffff;
		   }
		 }
	      break;

#ifdef  TTTEST

/*---------------------------------------  Test im TCF -----------------------*/
	 case TRN6:
		   {				      /*----- 9600 bps -----*/

	    if(Quadbit) Var->count=0; else Var->count++;
	    if(Var->count > 2500) {
			    RX_TRAIN_OK( Var->bkanal) = 1;
		}

	    /*---------------------------------- Bedingungsversch‰rfung -----*/
#if 0
	      i = Var->DECI * 1000000 - Var->Yi;   /* finde Max I */
		      if(i < 0) i = - i;
		      if(i > _SIG_QUAL_THRES) RX_TRAIN_OK( Var->bkanal) = 0;
		      i = Var->DECQ * 1000000 - Var->Yq;
		      if(i < 0) i = - i;
		      if(i > _SIG_QUAL_THRES) Var->count = 0;
#endif

		   if( !Var->CARRIERFLAG ) {


		    Var->RX_PNR = TRNDUMM;
				RX_TRAIN( Var->bkanal ) = 0;
				TRAIN_PHASE( Var->bkanal ) = 0xffff;

			if(RX_TRAIN_OK( Var->bkanal ) ) debug_S( "TRAIN done\n" );
		else						    debug_S("TCF mies e\n");
		}

		   }
	   break;
#else

/*---------------------------------------  Test im TCF -----------------------*/
	 case TRN6:
		   {				      /*----- 9600 bps -----*/
		      if( Quadbit != 0 )
		      {
			RX_TRAIN_OK( Var->bkanal) = 0;
		      }

			  if( Quadbit == 0 ) Var->count++;
			  else               Var->count = 0;
/*----- xxxx -----*/
/*----- RX_TRAIN_OK( Var->bkanal) = 0; -----*/

		      i = Var->DECI * 1000000 - Var->Yi;   /* finde Max I */
		      if(i < 0) i = - i;
		      if(i > _SIG_QUAL_THRES) RX_TRAIN_OK( Var->bkanal) = 0;
		      i = Var->DECQ * 1000000 - Var->Yq;
		      if(i < 0) i = - i;
		      if(i > _SIG_QUAL_THRES) RX_TRAIN_OK( Var->bkanal) = 0;

		      if( Var->count == 2500)
		      { Var->RX_PNR = TRN7;
			    if( RX_TRAIN_OK( Var->bkanal) == 0 ) debug_S("TCF=mies!!\n");
debug_C( '7' );
		      }
			  if (!Var->CARRIERFLAG) {
				RX_TRAIN(Var->bkanal ) = 0;
				TRAIN_PHASE(Var->bkanal) = 0xffff;
				Var->RX_PNR = TRNDUMM;
				RX_TRAIN_OK(Var->bkanal) = 0;
				debug_S("TCF mies e\n");
			  }
		   }
		   break;
/*----------------------------------- Ende Test im TCF -----------------------*/
#endif
	case TRN7:
		   if( !Var->CARRIERFLAG )
		   { RX_TRAIN( Var->bkanal ) = 0;
		     TRAIN_PHASE( Var->bkanal ) = 0xffff;
		     Var->RX_PNR = TRNDUMM;
		debug_S( "TRAIN done\n" );
		   }

	default:   break;
	}
	CARRIER( Var->bkanal ) = (int) Var->CARRIERFLAG;
}

/*=====================================================================*\
		    Dekodieren der I/Q-Signale
    Input:  Index des Quads	<Var->SIGNR>
    Output: Quadbit		<Var->Quadbit>
\*=====================================================================*/
static long Decod96(RXV29 *Var) {

static const long QuadPhas[8] = {  1,  0 , 2,  3,   7,	 6,   4,   5 };
static long QUADAMP[16] = { 8,	8, 0, 8, 0, 0, 8, 0, 0, 8, 0, 0, 8, 0, 8,  8 };
static	long QUADPHAS[16] = { 4, 5, 4, 3, 5, 3, 6, 6, 2, 2, 7, 1, 7, 0, 1, 0, };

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

static	long TRINR[8] = { 4, 5, 3, 6, 2, 7, 1, 0 };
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
