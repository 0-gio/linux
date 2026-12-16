/*=====================================================================*\

  4800 Receiver :

  SIGNALFREQUENZ		1800
  BAUDFREQUENZ		    1600
  SAMPLEFREQUENZ		8000
  FILTERKOEFFIZIENTEN	   6

  \*=====================================================================*/
extern	int const sinRxF0[200];
#include "T30Modem.h"
#include "rx4800.h"

#define TRN0	    0
#define TRN1	    1
#define TRN2	    2
#define TRN3	    3
#define TRN4	    4
#define DATAPHASE   9

/*---------------------------------------------------------------------*/
/*----- MACROS --------------------------------------------------------*/
/*---------------------------------------------------------------------*/

/*---------------------------------------------------------------------*/
/*----- IQ sin * sample : sin * 512 und sample ñ 4096 -----------------*/
/*----- Fx um 256 zu groá				---------------*/
/*----- -> Division msste : ( agcval / 2 * 512 * 256 ) ---------------*/
/*----- -> IV QV um 256 * 256 zu groá			---------------*/
/*---------------------------------------------------------------------*/
#define DEMOD(IV,QV)					 \
    IV = ((  r27->IQ[0] + r27->IQ[ 5]			 \
                + (  r27->IQ[1] + r27->IQ[ 4] ) * 3		 \
                + (( r27->IQ[2] + r27->IQ[ 3] ) << 2)) ) / r27->AGCVAL;	 \
    QV = ((  r27->IQ[6] + r27->IQ[11]			  \
                + (  r27->IQ[7] + r27->IQ[10] ) * 3		  \
                + (( r27->IQ[8] + r27->IQ[ 9] ) << 2 )) ) / r27->AGCVAL;

#define _LEARNING 0
#define _TRACKING 1
#define STARTAGC 50

#define MYABS(a)	( (a) < 0 ? -a : a )

struct T3x_;

/*---------------------------------------------------------------------*/
/*----- PROTOTYPES ----------------------------------------------------*/
/*---------------------------------------------------------------------*/
static	void	Tribit_Decode	( struct T3x_ *tp, RXV27 *r27 );
static	void	Baud_Sync2	( RXV27 *r27 );
static	void	rx4800_InitScrambler( RXV27 *r27 );
static	int		rx4800_Scrambler( int tribit, RXV27 *r27 );
static	void	rx4800train	(struct T3x_ *tp, int tribit, RXV27 *r27 );
static	const int TriBi[8] = {	1,  0 , 2,  3,	 7,   6,   4,	5 };


/*=====================================================================*\
  \*=====================================================================*/
void	rx4800		( struct T3x_ *tp, const short *fifo, size_t len )
{
    RXV27 *r27 = &tp->ms.rxv27;
    int	state, SINDEX, CINDEX;
    int	RxData, I1, Q1;
    int lstate = r27->RX_PNR;

    /*--- infomsg("rx4800 start %u \n",len); ---*/
    state  = r27->STATE;
    SINDEX = r27->SINDEX;
    CINDEX = r27->CINDEX;
    /*---------------------------------------------------------------------*/
    while( len-- )
    {
        lstate = r27->RX_PNR;
        /*--- infomsg("Carrier %d \n", lcarrier); ---*/
        /*------- I/Q berechnen -----------------------------------------------*/
        RxData = *fifo++ >> 3;
        /*--- infomsg("%d \n", RxData); ---*/
        memcpy( r27->IQ, r27->IQ + 1, 11 * sizeof(int) );
        r27->IQ[ 5] = RxData * sinRxF0[ SINDEX ];
        r27->IQ[11] = RxData * sinRxF0[ CINDEX ];
        SINDEX += 5; if (SINDEX > 199) SINDEX -= 200; 
        CINDEX += 5; if (CINDEX > 199) CINDEX -= 200; 
        /*------- Maximales Signal fuer AGC ------------------------------------*/
        if( MYABS( RxData ) > r27->SIGMAX ) r27->SIGMAX = MYABS( RxData );

        /*------------------------------------------------- 6 Sekunden Test -----*/
        if(r27->carrier) { 
            r27->carriercount = 0;
        }
        else {
            r27->carriercount++;
            /*----- r27.baud300.carrflt = r27.baud300.carriercount = 0; -----*/
        }
        if(r27->carriercount >= 8000l*6l)
        { 
            infomsg("RXV27 kein Carrier \n");
            if (r27->carriercount == 8000l*6l)
			{
                //InvokeDisconnectWithDCN(tp);    // todo co testen
				DCN_EnterState( tp, &RV_Training_error );
			}
            break;
        }

        /*---------------------------------------------------------------------*/
        switch( state )
        { 
            case 0 : /* 15 */
                //infomsg("rx4800 case 0 \n");
                r27->AGCNEU += r27->SIGMAX;		
                state = 1;
                --r27->AGCCNT;
                if( !r27->AGCCNT )
                {
                    if( r27->NEWAGC == 2 )
                    { 
                        r27->AGCVAL = ( r27->AGCVAL + r27->AGCNEU ) >> 4;
                    } 
                    else
                    { 
                        r27->AGCVAL = ( r27->AGCVAL + r27->AGCNEU ) >> 2;
                        if( r27->NEWAGC == 1 ) r27->NEWAGC = 2;
                    }
                    r27->AGCCNT =  r27->NEWAGC ? 15 : 3;

                    if( r27->AGCVAL < STARTAGC )
                    { 
                        r27->AGCVAL  = STARTAGC;
                        r27->carrier = 0;
                    }
                    r27->AGCNEU = r27->SIGMAX = 0;
                }
                break;
            case 1 :  /* 36 */
                //infomsg("rx4800 case 1 \n");
                DEMOD( I1, Q1 );			
                state = 2;
                r27->ERG1 = (int)( MYABS( I1 ) + MYABS( Q1 ) );
                break;
            case 2 : /* 497 */
                //infomsg("rx4800 case 2 \n");
                Tribit_Decode( tp, r27 );	
                state = 3;
                if( r27->EQZ_STAT != _TRACKING )
                { 
                    if( r27->PHI_ERR_SIG < -P_SCHWELL ) { 
                        if (++SINDEX > 199) SINDEX = 0; 
                        if (++CINDEX > 199) CINDEX = 0; 
                        r27->PHI_ERR_SIG = 0;
                    }
                    else if( r27->PHI_ERR_SIG > P_SCHWELL ) { 
                        if (--SINDEX < 0) SINDEX = 199; 
                        if (--CINDEX < 0) CINDEX = 199; 
                        r27->PHI_ERR_SIG = 0;
                    }
                }
                break;
            case 3 : /* 150 */
                //infomsg("rx4800 case 3 \n");
                Baud_Sync2( r27 );
                state = r27->SNCWERT == -1 ? 0 : 4;
                break;
            case 4 :
                //infomsg("rx4800 case 4 \n");
                if( r27->SNCWERT != 1 )	state = 0;
                r27->SNCWERT = 0;
                break;
        }
        if( lstate == DATAPHASE && r27->RX_PNR != DATAPHASE )
        {
            //MSGG(  Call_T3xState, "rxV27(), T30_RXSIGEND\n" );	// orig
            //tp->T3xState( tp, T30_RXSIGEND );					// orig

			infomsg( "<<< RXV27 --> T30_RXSIGEND >>>\n" );
			Call( tp, T30_RXSIGEND, CDS( "rxV27(), T30_RXSIGEND" ) );

            return;
        }
    }
    /*---------------------------------------------------------------------*/
    //infomsg("tx4800 end \n");
    r27->STATE  = state;
    r27->SINDEX = SINDEX;
    r27->CINDEX = CINDEX;
}
/*=====================================================================*\
  \*=====================================================================*/
static	void	Tribit_Decode	( struct T3x_ *tp, RXV27 *r27 )
{
    int	PHASE, TRIBIT, doEQU;
    int	aI, aQ, RECI, RECQ, Yi = 0, Yq = 0;
    /*----- PhasenSync ----------------------------------------------------*/
    DEMOD( RECI, RECQ );
    //infomsg("RECI RECQ %d %d \n",RECI,RECQ);
    memcpy( r27->EQU, r27->EQU + 1, 12 * sizeof( int ) );

    doEQU = r27->RX_PNR;
    if( doEQU > 1 ) {
        r27->EQU[4] = RECI;
        r27->EQU[9] = RECQ;

        /*----- komplexer Equalizer-Filter	-----*/
        Yi = ( r27->Wi0 * r27->EQU[0] - r27->Wq0 * r27->EQU[5]
                + r27->Wi1 * r27->EQU[1] - r27->Wq1 * r27->EQU[6]
                + r27->Wi2 * r27->EQU[2] - r27->Wq2 * r27->EQU[7]
                + r27->Wi3 * r27->EQU[3] - r27->Wq3 * r27->EQU[8]
                + r27->Wi4 * RECI	    - r27->Wq4 * RECQ	) >> 12;

        Yq = ( r27->Wi0 * r27->EQU[5] + r27->Wq0 * r27->EQU[0]
                + r27->Wi1 * r27->EQU[6] + r27->Wq1 * r27->EQU[1]
                + r27->Wi2 * r27->EQU[7] + r27->Wq2 * r27->EQU[2]
                + r27->Wi3 * r27->EQU[8] + r27->Wq3 * r27->EQU[3]
                + r27->Wi4 * RECQ	    + r27->Wq4 * RECI	) >> 12;
        if( r27->EQZ_STAT == _TRACKING )
        { 
            RECI = Yi;
            RECQ = Yq;
        }
    }
    /*---------------------------------------------------------------------*/
    if( r27->EQZ_STAT != _TRACKING )
    {
        aI = RECI < 0 ? -RECI : RECI;
        aQ = RECQ < 0 ? -RECQ : RECQ;
        //infomsg("%d %d \n",aI,aQ);
        r27->PHI_ERR_SIG = ( r27->PHI_ERR_SIG * r27->PLL1 ) >> 10;
        if( ( RECQ < 0 && RECI >= 0 ) || ( RECI < 0 && RECQ >= 0 ) )
        { 
            r27->PHI_ERR_SIG += aQ >= aI ? ( r27->PLL2 * ( ( aQ << 1 ) / 5 - aI ) ) / aQ :
                ( r27->PLL2 * ( aQ - ( aI << 1 ) / 5 ) ) / aI;
        } 
        else if ( !((aI == 0) && (aQ == 0)) )
        { 
            r27->PHI_ERR_SIG += aI >= aQ ? ( r27->PLL2 * ( ( aI << 1 ) / 5 - aQ ) ) / aI :
                ( r27->PLL2 * ( aI - ( aQ << 1 ) / 5 ) ) / aQ;
        }
    }

    /*---------------------------------------------------------------------*/
    /*----- Decoder -------------------------------------------------------*/
    /*---------------------------------------------------------------------*/
    if( RECI > 0 )
    {
        if( RECQ >= 0 ) PHASE =  RECQ >  RECI ? 6 : 7; /*-- 270ø 315ø --*/
        else		 PHASE =  RECI > -RECQ ? 0 : 1; /*--   0ø  45ø --*/
    } 
    else
    { 
        if( RECQ < 0 ) PHASE =  RECQ <  RECI ? 2 : 3; /*--  90ø 135ø --*/
        else		 PHASE = -RECI >  RECQ ? 4 : 5; /*-- 180ø 225ø --*/
    }
    TRIBIT = TriBi[ ( r27->EQU[11] - PHASE ) & 0x07 ];
    /*--- infomsg("PHASE %d %d\n",PHASE, TRIBIT ); ---*/
    r27->EQU[12] = PHASE;

    /*---------------------------------------------------------------------*/
    /*---------------------------------------------------------------------*/
    /*---------------------------------------------------------------------*/
    if( doEQU )
    { 
        aI   = aQ = 0;
        if( r27->EQZ_STAT != _TRACKING ) PHASE =  (int) r27->EQU[10];

        Yi -= RXSIG[PHASE][0];
        if( Yi ) aI = r27->EDF / Yi;
        Yq -= RXSIG[PHASE][1];
        if( Yq ) aQ = r27->EDF / Yq;
        if( aI && aQ ) {
            r27->Wi0 -= r27->EQU[0] / aI + r27->EQU[5] / aQ;
            r27->Wi1 -= r27->EQU[1] / aI + r27->EQU[6] / aQ;
            r27->Wi2 -= r27->EQU[2] / aI + r27->EQU[7] / aQ;
            r27->Wi3 -= r27->EQU[3] / aI + r27->EQU[8] / aQ;
            r27->Wi4 -= r27->EQU[4] / aI + r27->EQU[9] / aQ;

            r27->Wq0 -= r27->EQU[0] / aQ - r27->EQU[5] / aI;
            r27->Wq1 -= r27->EQU[1] / aQ - r27->EQU[6] / aI;
            r27->Wq2 -= r27->EQU[2] / aQ - r27->EQU[7] / aI;
            r27->Wq3 -= r27->EQU[3] / aQ - r27->EQU[8] / aI;
            r27->Wq4 -= r27->EQU[4] / aQ - r27->EQU[9] / aI;
        }
        else if( !aQ && aI)
        { 
            r27->Wi0 -= r27->EQU[0] / aI; r27->Wq0 += r27->EQU[5] / aI;
            r27->Wi1 -= r27->EQU[1] / aI; r27->Wq1 += r27->EQU[6] / aI;
            r27->Wi2 -= r27->EQU[2] / aI; r27->Wq2 += r27->EQU[7] / aI;
            r27->Wi3 -= r27->EQU[3] / aI; r27->Wq3 += r27->EQU[8] / aI;
            r27->Wi4 -= r27->EQU[4] / aI; r27->Wq4 += r27->EQU[9] / aI;
        } 
        else if( !aI && aQ)
        { 
            r27->Wi0 -= r27->EQU[5] / aQ; r27->Wq0 -= r27->EQU[0] / aQ;
            r27->Wi1 -= r27->EQU[6] / aQ; r27->Wq1 -= r27->EQU[1] / aQ;
            r27->Wi2 -= r27->EQU[7] / aQ; r27->Wq2 -= r27->EQU[2] / aQ;
            r27->Wi3 -= r27->EQU[8] / aQ; r27->Wq3 -= r27->EQU[3] / aQ;
            r27->Wi4 -= r27->EQU[9] / aQ; r27->Wq4 -= r27->EQU[4] / aQ;

        } 
    }
    /*----- Descrambler / Training ----------------------------------------*/
    rx4800train( tp, TRIBIT, r27 );
    if( r27->RX_PNR < TRN3 )
    {
        /*--------- Mittlere Signalstaerke updaten -----------------------------*/
        RECI = MYABS( RECI );
        RECQ = MYABS( RECQ );
        if( RECI < UPSCHWELL && RECQ < UPSCHWELL ) { 
            r27->sumI += RECI;
            r27->sumQ += RECQ;
            r27->nSum++;
        }
        /*--------- NOT ! -----------------------------------------------------*/
        if( RECI < BCLEPS  && RECQ < BCLEPS ) r27->SNCWERT = 99;
    }
}
/*=====================================================================*\
  \*=====================================================================*/
static	void	Baud_Sync2	( RXV27 *r27 )
{
    int	ERG2, I2, Q2;

    //infomsg("Baud_sync2 \n");
    /*---------------------------------------------------------------------*/
    DEMOD( I2, Q2 );
    ERG2 = MYABS( I2 ) + MYABS( Q2 );

    /*---------------------------------------------------------------------*/
    /*----- NOT -----------------------------------------------------------*/
    /*---------------------------------------------------------------------*/
    if( r27->SNCWERT == 99 )
    { 
        if( ERG2 > r27->ERG1 ) {
            r27->SNCWERT =  1;
        }
        else {
            r27->SNCWERT = -1;
        }
        return;
    }
    /*---------------------------------------------------------------------*/
    /*----- NOT -----------------------------------------------------------*/
    /*---------------------------------------------------------------------*/
    r27->B_ERR_SIG = ( ERG2 - r27->ERG1 ) / r27->BPLL2
        + (( r27->B_ERR_SIG * r27->BPLL1 ) >> 10 );
    if( r27->B_ERR_SIG < -r27->BTRESH )
    { 
        r27->SNCWERT   = -1;
        r27->B_ERR_SIG =  0;
    } 
    else if( r27->B_ERR_SIG > r27->BTRESH )
    { 
        r27->SNCWERT   = 1;
        r27->B_ERR_SIG = 0;
    } 
    else	r27->SNCWERT = 0;

    /*----- SIGNAL DETECT -------------------------------------------------*/
#if 0
    if (r27->RX_PNR == DATAPHASE) {
        infomsg("ERG %d %d %d \n", r27->ERG1, ERG2, SIG_LEV  );
    }
#endif
    r27->carrier = r27->ERG1 + ERG2 >= SIG_LEV ? 1 : 0;
    if( !r27->carrier )
    { 
        r27->PLL1  = PLL1A;
        r27->PLL2  = PLL2A;
        r27->BPLL1 = BPLL1A;
        r27->BPLL2 = BPLL2A;
        r27->B_ERR_SIG = r27->PHI_ERR_SIG = r27->ERG1 = 0;
        r27->delay = 0;
        if (r27->RX_PNR == DATAPHASE) {
            r27->RX_PNR = TRN0;
        }
        //infomsg("IQ ->  0 \n");
        memset( r27->IQ, 0, 12 * sizeof( int ));
    } 
    else if( r27->delay < 20  )
    { 
        if( ++r27->delay == 20 )
        { 
            r27->PLL1  = PLL1B;
            r27->PLL2  = PLL2B;
            r27->BPLL1 = BPLL1B;
            r27->BPLL2 = BPLL2B;
        }
    }
}
/*=====================================================================*\
  Berechnet Zufallszahlenfolge 3 Bit laut Trainingsegment 4
  Scrambler   1 + x-6 + x-7

  Der Scrambler muá vor dem 1. Aufruf mit 0x03c vorbesetzt
  werden !

  \*=====================================================================*/
int	trainSeg4	( int *scram, int phase1, int phase0  )        // todo co auch im Sender benötigt
{
    int di;
    di = ( 0x07 ^ ( *scram >> 4 ) ^ ( *scram >> 3 )) & 0x07;
    *scram = ( *scram << 3 ) | di;
    return( di & 0x04 ? phase1 : phase0 );
}

/*=====================================================================*\
  \*=====================================================================*/
void	rx4800init	( struct T3x_ *tp )
{
    RXV27 *r27 = &tp->ms.rxv27;
    infomsg("rx4800init \n");

    memset( r27, 0, sizeof( RXV27 ) );
    r27->AGCVAL   = STARTAGC;
    r27->AGCCNT   = 3;
    r27->PLL1     =  PLL1A;
    r27->PLL2     =  PLL2A;
    r27->BPLL1    = BPLL1A;
    r27->BPLL2    = BPLL2A;
    r27->CINDEX   = COS_START;
    r27->BTRESH   = B_SCHWELL1;
    r27->EDF	    = DF1;
    r27->EQZ_STAT = _LEARNING;

    SFFinitDecoder( tp, 1 );
}
/*=====================================================================*\
  DeScrambler   1 + x-6 + x-7
  rxScramBuf bei Entry

  1110000000000
  x109876543210	x : 1 Guard 32 angeschlagen

  \*=====================================================================*/
static	int	rx4800_Scrambler	( int tribit, RXV27 *r27 )
{
    int	sBit, masks, mask3, guard;
    int	S;

    /*---------------------------------------------------------------------*/
    S     = (int) r27->rxScramBuf;
    mask3 = 0;
    masks = (int)( (  S >> 10 ) & 0x04 );
    guard = (int)( (( S >>	9 ) ^ tribit )
            & (( S >>	6 ) ^ tribit )
            & (( S >>	5 ) ^ tribit ) & 0x07 );

    /*----- BIT 1 ---------------------------------------------------------*/
    if( guard & 0x04 ) r27->rxScramCnt = 33;
    if( ( r27->rxScramCnt-- <= 0 ) && !r27->rxDeltaCnt )
    { 
        masks |= 0x02;
        r27->rxScramCnt = r27->rxDeltaCnt = 33;
    } 
    else if( r27->rxDeltaCnt > 0 ) r27->rxDeltaCnt--;

    /*----- BIT 2 ---------------------------------------------------------*/
    if( guard & 0x02 ) r27->rxScramCnt = 33;
    if( ( r27->rxScramCnt-- <= 0 ) && !r27->rxDeltaCnt )
    { 
        masks |= 0x01;
        r27->rxScramCnt = r27->rxDeltaCnt = 33;
    } 
    else if( r27->rxDeltaCnt > 0 ) r27->rxDeltaCnt--;

    /*----- BIT 3 ---------------------------------------------------------*/
    if( guard & 0x01 ) r27->rxScramCnt = 33;
    if( ( r27->rxScramCnt-- <= 0 ) && !r27->rxDeltaCnt )
    { 
        mask3 = 0x1000;
        r27->rxScramCnt = r27->rxDeltaCnt = 33;
    } 
    else if( r27->rxDeltaCnt > 0 ) r27->rxDeltaCnt--;

    /*---------------------------------------------------------------------*/
    sBit = (int)( ( tribit ^ ( S >> 3 ) ^ ( S >> 4 ) ^ masks ) & 0x07 );
    r27->rxScramBuf = (((((int) S ) << 3 ) | tribit ) & 0x0fff ) | mask3;
    return( sBit );
}
/*=====================================================================*\
  \*=====================================================================*/

static	void rx4800train     ( struct T3x_ *tp, int bits, RXV27 *r27 )
{
    int	di;

    /*--- infomsg("rx4800train %d \n", r27->carrier); ---*/
    if( !r27->carrier && r27->RX_PNR  < 2 )
        r27->RX_PNR  = TRN0;

    switch( r27->RX_PNR )
    {
        /*------- Auf 1. Phasenwechsel von 180ø warten ------------------------*/
        case TRN0 :
            tp->RX_TRAIN_OK = 0;
            /*--- infomsg("Train 0 %d \n",bits); ---*/
            if( r27->carrier  && bits == PHASE180 )
            {
                r27->RX_PNR = 1;
                r27->Zaehler = 1;
                r27->numErrs = 0;
                r27->sumI =	r27->sumQ = r27->nSum = 0;
            }
            break;
            /*------- 50 SI Phasenwechsel von 180ø ----------------------------------*/
        case TRN1 :
            if( bits == PHASE180 || r27->Zaehler < 30 )
            {
                if( bits == PHASE180 ) {
                    r27->Zaehler++;
                }
                else    {		    
                    r27->Zaehler = 0;
                }
                /*--- infomsg("Train 1 %d %d \n", r27->Zaehler, bits); ---*/
                break;
            }
            r27->RX_SignalDetect = 1;   // todo co wie in v.17 einbinden?
            r27->Zaehler = 0;
            rx4800_InitScrambler( r27 );
            r27->RX_PNR = TRN2;
            /* kein break */

            /*------- 1074 SI Phasenwechsel von 0ø + 180ø -------------------------*/
        case TRN2 : 
            di = trainSeg4( &r27->rxScramBuf, PHASE180, PHASE0 );
            if( ++r27->Zaehler >= 1074 )
            { 
                unsigned int ra, li, lq;

                r27->RX_PNR = TRN3;
                r27->Zaehler        = 0;
                r27->rxScramBuf &= 0x0fff;	/* ca 2% */

                /*----- Equalizer tracking --------------------------------------------*/
                r27->EDF = DF2;
                r27->EQZ_STAT = _TRACKING;
                r27->NEWAGC	 = 1;
                tp->RX_TRAIN_OK = (unsigned char) ( r27->numErrs > 100 ? 0 : 1 );
                if (r27->nSum == 0) r27->nSum++;    // co
                li = r27->sumI / r27->nSum;
                lq = r27->sumQ / r27->nSum;
                ra = ( li * li + lq * lq ) >> 16;
                if( ra < FALL_BACKVAL )
                { 
                    r27->BTRESH  = B_SCHWELL2;
                }
            }
            else if( di != bits ) r27->numErrs++;
            /*--- infomsg("Train 2 %d \n", r27->Zaehler); ---*/
            break;

            /*------- 8 SI scrambled Eggs -----------------------------------------*/
        case TRN3 : 
            di = rx4800_Scrambler( bits, r27 );
            r27->Zaehler++;
            /*--- infomsg("Train 3 %d \n", r27->Zaehler); ---*/
            if( di != 7 )
            { 
                if( ++r27->Zaehler >= 8 )
                { 
                    tp->RX_TRAIN_OK = 0;
                    r27->Zaehler = 0;
                    if( tp->TRAIN_TCF )
                    {
                        infomsg( "<<< RXV27 start TCF >>>\n" );
                        r27->RX_PNR = TRN4;
                    }
                    else
                    {
                        infomsg( "<<< RXV27 Data >>>\n" );
                        tp->rxFUNC = NULL; // kein HDLC Check
                        r27->RX_PNR = DATAPHASE;
                    }
                }
            }
            break;

            /*------- TCF 1.5 sec ñ 10% scrambled 0s -> ~2400 TRIBITS -------------*/
        case TRN4 : 
            di = rx4800_Scrambler( bits, r27 );
            r27->Zaehler++;
            /*--- infomsg("Train 4 %d \n", r27->Zaehler); ---*/
            if( r27->Zaehler > 1000 )
            { 
                tp->RX_TRAIN_OK = 1;
            }
            if( !r27->carrier)    {
                r27->RX_PNR = 0xffff;
                infomsg (" Train_Check() rxv4800.c: tp->RX_TRAIN_OK = 1\n" );
                //tp->T3xState( tp, T30_RXTRAINTCF );		// orig Conny
				Call( tp, T30_RXTRAINTCF, CDS( "rx4800train(), TRN4" ) );

            }
            break;
        case DATAPHASE:
            if( r27->carrier ) {
                if( tp->RXfinish ) break;
                bits   = rx4800_Scrambler( bits, r27 );
                tp->generateSFF( tp, 0x04, bits );
            }
            break;
        default:
            break;
    }
}
/*=====================================================================*\
  Scrambler Vorbesetzung fuer Trainingssegment 4
  1 1100 0000 0000
  Bitposition x- 2.1098.7654.3210
  Wert	       0.0000.0011.1100  0x3c

  \*=====================================================================*/
static	void	rx4800_InitScrambler	( RXV27 *r27 )
{
    r27->rxScramBuf = 0x03c;
    r27->rxScramCnt = 33;
    r27->rxDeltaCnt = 0;
}
