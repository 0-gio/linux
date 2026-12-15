/*=====================================================================*\

v.27ter Transmitter:

SIGNALFREQUENZ		1800
BAUDFREQUENZ	    1600
SAMPLEFREQUENZ		8000
BITRATE             4800
ohne Start und Stopbits

\*=====================================================================*/

#include "T30Modem.h"
#include "txhspeed.h"

/*---------------------------------------------------------------------*/
/*----- Phasenkodierung -----------------------------------------------*/
/*---------------------------------------------------------------------*/

#define PHASE_180   7 
#define PHASE_0     1

struct T3x_;

/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
static void	tx4800  ( struct T3x_ *tp );
/*--- static void	tx2400  ( struct T3x_ *tp ); ---*/

static int scramble_4800 ( TXHSPEED *ax, int bits5 );
/*--- static int scramble_2400 ( TXHSPEED *ax, int bits5 ); ---*/

/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
static unsigned char const PhaseShift4800[8] = {
	/*- 0  -*/      1,
	/*- 45 -*/      0,
	/*- 90 -*/      2,
	/*- 135 -*/     3,
	/*- 180 -*/     6,
	/*- 225 -*/     7,
	/*- 270 -*/     5,
	/*- 315 -*/     4
};

static	const signed char SigTab4800[8*2] = {
    /*----- TRAIN ---------------------------------------------------------*/
    /*--- >> 6 *1.5 ---*/
	/*- 315 -*/    68,    68,           
	/*- 270 -*/     0,    96,            
	/*- 225 -*/   -68,    68,             
	/*- 180 -*/   -96,     0,
	/*- 135 -*/   -68,   -68,           
	/*- 90 -*/      0,   -96,             
	/*- 45 -*/     68,   -68,             
	/*- 0  -*/     96,     0, 
};

/* Raised Cosinus Filter */
static const short RRCF_V27[RRCF_LEN]=
{   // >> 15 // Rolloff  = 0.3
   1,     -4,   -7,   -6,    1,   13,   21,   11,   -23,   -68, 
 -89,    -44,   81,  245,  345,  259,  -74, -581, -1029, -1083,
-455,    948, 2917, 4975, 6525, 7084, 6475, 4900,  2851,   919,
-438,  -1034, -973, -545,  -69,  238,  314,  220,    72,   -39,
 -77,    -58,  -19,    9,   17,   11,    1,   -5,    -6,    -4
};
#if 0
/* Raised Cosinus Filter */
static const short RRCF_V27[RRCF_LEN]=
{   // >> 15    // Rolloff = 0.4
   4,    3,    -2,   -8,   -11,   -7,   8,  24,   25,  -1, 
 -43,    -64,  -20,  97,  227,  251, 51, -376, -852, -1037,
-565,  749, 2753, 4945, 6642, 7263, 6592, 4871,  2691,  726,
-544, -989, -806, -352, -48,  230,  207,  87,   -18,    -56,
 -37,  -1,  21,  20,   7,   -5,   -9,  -7,    -1,   3
};
#endif

/*---------------------------------------------------------------------*/
static	short	const SINV27[40] =  
{   // >> 12 
	0,   641,	 1266,  1860,  2408,  2896,  3314,  3650,  3896,  4046,
 4096,  4046,	 3896,  3650,  3314,  2896,  2408,  1860,  1266,   641,
    0,  -641,	-1266, -1860, -2408, -2896, -3314, -3650, -3896, -4046,
-4096, -4046,   -3896, -3650, -3314, -2896, -2408, -1860, -1266,  -641
};


/*---------------------------------------------------------------------------*\
  \*---------------------------------------------------------------------------*/
static void ResetTxIQ(struct T3x_ *tp) {
    TXIQ *txiq = &tp->txiq;
	memset (txiq,0,sizeof(TXIQ));
    txiq->ov_cnt = 49;
	switch( tp->pModemFactory->pCurr->rate )
	{
 	case 2400:
        txiq->len_ones = 0x3; 
        msgNoArg("reset tx 2400");
        break;
 	case 4800:
    default:
        msgNoArg("reset tx 4800");
        txiq->scramble = scramble_4800;
        txiq->tx_data = tx4800;
        txiq->SigTab = SigTab4800;
        txiq->len_ones = 0x7; 
    }
}

/* QPSK */
static void TxgenIQ(struct T3x_ *tp, int bits) {
    int i,k,outRe,outIm;
    int flag = 1;
    unsigned short rrcf_cnt;
    TXIQ *txiq = &tp->txiq;

    if (!txiq->SigTab)
        return; // todo co besser?

    txiq->acPhase = (txiq->acPhase + PhaseShift4800[bits]) & 0x07;
    for(i = 0; i < 5; i++) {
        // I,Q einfügen
        if(flag) {
            flag = 0;
            txiq->t_cnt--;
            if (txiq->t_cnt < 0) {
                txiq->t_cnt = 9;
            }
            txiq->TxReTDL[txiq->t_cnt] = ((int) txiq->SigTab[txiq->acPhase << 1]);
            txiq->TxImTDL[txiq->t_cnt] = ((int) txiq->SigTab[(txiq->acPhase << 1) + 1]);
        }
        txiq->ov_cnt = (txiq->ov_cnt + 1) % RRCF_LEN;
        // Filter
        outRe = outIm = 0;
        rrcf_cnt = txiq->ov_cnt;
        for(k = 0; k < RRCF_LEN_NZ_V27; k++) {
            outRe += txiq->TxReTDL[k] * RRCF_V27[rrcf_cnt];
            outIm += txiq->TxImTDL[k] * RRCF_V27[rrcf_cnt];
            rrcf_cnt = (rrcf_cnt + 5) % RRCF_LEN;
        }
        outRe >>= 2;
        outIm >>= 2;
        // I*cos + Q*sin
        outIm *= -SINV27[txiq->phi];
        outRe *= SINV27[(txiq->phi + 10) % 40];
        //infomsg("%d %d",outRe, outIm);
        outRe = (outRe  + outIm ) >> 17;    // todo co
        txiq->phi = (txiq->phi + 9) % 40;
        //infomsg("%d",outRe);
        txAnalENQshort(tp, outRe); 
    }    
}

/*=====================================================================*\
 
\*=====================================================================*/
static	void txSend( struct T3x_ *tp, TXHSPEED *ax, int TX0 )
{
    TxgenIQ(tp, TX0);
}

/*=====================================================================*\
	Scrambler Vorbesetzung fr Trainingssegment 4
	Bitposition x- 2.1098.7654.3210
	Wert	       0.0000.0011.1100  0x3c
\*=====================================================================*/
static void	scramblerInit   ( TXHSPEED *ax )
{
	ax->ScramBuf = 0x03c;
	ax->txScramCnt = 33;
	ax->txDeltaCnt = 0;
}

/*=====================================================================*\
	Scrambler   1 + x-6 + x-7	-> identisch mit 2400 BAUD
	ScramBuf bei Entry

	 123456789012x	x : 1 Guard 32 angeschlagen
	 2109876543210	BitPos
\*=====================================================================*/
static	int	scramble_4800 ( TXHSPEED *ax, int bits3 )
{
	int	bit, mask, sTri;
	unsigned long	sc;

/*---------------------------------------------------------------------*/
	sc   = ax->ScramBuf;
	mask = (int)( sc >> 12 );
/*---------------------------------------------------------------------*/
	bit   = (int)(( ( ((unsigned long) bits3 ) >> 2 )	^ ( sc >> 5 ) ^ ( sc >> 6 ) ^ mask ) & 0x01 );
	mask  = 0;
	if( ( (( sc >> 11 ) ^ bit )
	    & (( sc >>	8 ) ^ bit )
	    & (( sc >>	7 ) ^ bit ) ) & 0x01 ) ax->txScramCnt = 33;
	if( ax->txScramCnt-- <= 0 && !ax->txDeltaCnt )
	{ mask = 1;
	  ax->txScramCnt = ax->txDeltaCnt = 33;
	} else if( ax->txDeltaCnt ) ax->txDeltaCnt--;
	sTri  = bit << 2;

/*---------------------------------------------------------------------*/
	bit   = (int) (( ( ((unsigned long) bits3) >> 1 )	^ ( sc >> 4 ) ^ ( sc >> 5 ) ^ mask ) & 0x01 );
	mask  = 0;
	if( ( (( sc >> 10 ) ^ bit )
	    & (( sc >>	7 ) ^ bit )
	    & (( sc >>	6 ) ^ bit ) ) & 0x01 ) ax->txScramCnt = 33;

	if( ax->txScramCnt-- <= 0 &&  !ax->txDeltaCnt )
	{ mask = 1;
	  ax->txScramCnt = ax->txDeltaCnt = 33;
	} else if( ax->txDeltaCnt ) ax->txDeltaCnt--;
	sTri |= bit << 1;

/*---------------------------------------------------------------------*/
	bit  = (int) (( bits3 ^ ( sc >> 3 ) ^ ( sc >> 4 ) ^ mask ) & 0x01 );
	mask = 0;
	if( ( (( sc >>	9 ) ^ bit )
	    & (( sc >>	6 ) ^ bit )
	    & (( sc >>	5 ) ^ bit ) ) & 0x01 ) ax->txScramCnt = 33;
	if( ax->txScramCnt-- <= 0 && !ax->txDeltaCnt )
	{ mask = 0x1000;
	  ax->txScramCnt = ax->txDeltaCnt = 33;
	} else if( ax->txDeltaCnt ) ax->txDeltaCnt--;
	sTri |= bit;

/*---------------------------------------------------------------------*/
	ax->ScramBuf = ((( sc << 3 ) | sTri ) & 0x0fff ) | mask;
	return sTri;
}

/*=====================================================================*\
  Modulation and Scrambler
  \*=====================================================================*/
static	void	txScramSend ( struct T3x_ *tp, TXHSPEED *ax, int bits )
{
    TXIQ *txiq = &tp->txiq;

    /*----- Scrambler -----------------------------------------------------*/
    if (txiq->scramble)
        bits = txiq->scramble(ax, bits);


    TxgenIQ(tp, bits );
}

/*=====================================================================*\
  Berechnet Zufallszahlenfolge 3 Bit laut Trainingsegment 4
  Scrambler   1 + x-6 + x-7

  Der Scrambler muá vor dem 1. Aufruf mit 0x03c vorbesetzt
  werden !
  \*=====================================================================*/
int	trainSegV27	(unsigned long *scram, int phase1, int phase0  )
{
    unsigned long bit3;
    bit3 = ( 0x07 ^ ( *scram >> 4 ) ^ ( *scram >> 3 )) & 0x07;
    *scram = ( *scram << 3 ) | bit3;
    return( bit3 & 0x04 ? phase1 : phase0 );
}


/*=====================================================================*\
  \*=====================================================================*/
#define RUHE_FIFO_SIZE 64

void	txV27Train	( struct T3x_ *tp )
{
    TXHSPEED    *pAX = &tp->ms.txh;
    int			toSend;
    short	RUHE_FIFO[ RUHE_FIFO_SIZE ];

    switch( tp->TRAIN_PHASE )
    {
        case 0 :
            ResetTxIQ(tp);
            txHighInit( tp );
            pAX->SINP		= 0;
            pAX->DataLen	= 75 * 8;   // 75 ms Warten alt: 400: 80 * 8; 
            tp->TRAIN_PHASE = 3;
#if 0 // Peter (siehe v.29 / v.17)
        case 1 : // Ruhe
            memset( RUHE_FIFO, 0, sizeof( RUHE_FIFO ));
            while( pAX->DataLen > 0 )
            {
                if( AQDataFILL(tp) > AQ_SETPOINT ) return 1;
                toSend = pAX->DataLen;
                if(toSend > RUHE_FIFO_SIZE) toSend = RUHE_FIFO_SIZE;
                txAnalENQ( tp, RUHE_FIFO, toSend );
                pAX->DataLen -= toSend;
            }
            tp->TRAIN_PHASE =   2;
            pAX->DataLen	= 200 * 8; // 250 bis 400 msec EchoProtector

        case 2: // Echo Protector Tone raus
            while( pAX->DataLen > 0 )
            {
                if( AQDataFILL(tp) >  AQ_SETPOINT ) return 1;
                GenEchoProtectorTone( tp, &pAX->SINP, RUHE_FIFO, RUHE_FIFO_SIZE );
                pAX->DataLen -= RUHE_FIFO_SIZE;
            }
            pAX->SINP		= 0;
            pAX->DataLen	= 25 * 8;
            tp->TRAIN_PHASE = 3;

            infomsg( "Training txv27Train %d Baud %s", tp->UsedBaudRate, tp->TRAIN_TCF ? "TCF" : "" );
#endif
        case 3 :
            memset( RUHE_FIFO, 0, sizeof( RUHE_FIFO ));
            while( pAX->DataLen > 0 )
            {
                if( AQDataFILL(tp) > AQ_SETPOINT ) 
                    return;
                toSend = pAX->DataLen;
                if(toSend > RUHE_FIFO_SIZE) 
                    toSend = RUHE_FIFO_SIZE;
                txAnalENQ( tp, RUHE_FIFO, toSend );
                pAX->DataLen -= toSend;
            }
            tp->TRAIN_PHASE =   4;
            pAX->DataLen	= 1 ? 50 : 14;      // symbol intervals
            /*-------  180° phase reversals   -----------------------------------------------*/
        case 4 :
            while( pAX->DataLen )
            {
                if( AQDataFILL(tp) > AQ_SETPOINT )
                    return;
                txSend( tp, pAX, PHASE_180 );
                pAX->DataLen --;
            }
            scramblerInit(pAX);
            tp->TRAIN_PHASE = 5;
            pAX->DataLen	= 1 ?   1074 : 58;

            /*------- 2-phase Equalizer conditioning pattern Phasenwechsel 0 - 180°----------*/
        case 5 :
            while( pAX->DataLen )
            {
                if( AQDataFILL(tp) > AQ_SETPOINT )
                    return;
                txSend( tp, pAX,  trainSegV27( &pAX->ScramBuf, PHASE_180, PHASE_0 ));
                pAX->DataLen--;
            }
            tp->TRAIN_PHASE = 6;
            pAX->DataLen    = 8;
            //infomsg( "v27 [5] end" );

            /*------- 48 Scrambled ones -------------------------------------------*/
        case 6 :
            while( pAX->DataLen )
            {
                if( AQDataFILL(tp) > AQ_SETPOINT )
                    return;
                txScramSend( tp, pAX, tp->txiq.len_ones);
                pAX->DataLen--;
            }
            pAX->DataLen     = tp->TRAIN_TCF ? 2400 : 0;
            tp->TRAIN_PHASE  = 7;
            //infomsg( "v27 [6] end" );

            /*------- TCF 1.5 sec ñ 10% scrambled 0s -> 2400 TRIBITS - 10 % -----*/
        case 7 :
            while( pAX->DataLen )
            {
                if( AQDataFILL(tp) > AQ_SETPOINT )
                    return;
                txScramSend( tp, pAX, 0x00 );
                pAX->DataLen--;
            }
            /*---------------- Training finished ----------------------------------*/ 
            if( tp->TRAIN_TCF ) 
            {
                //tp->txFUNC = NULL;
                //MSGG(  Set_txFUNC, "NULL, txTrain(), end of long training\n" );

				txFUNC_Off( tp, CDS( "NULL, txTrain(), end of long training" ) );
                infomsg( "v27 TCF %d finished TX-FUNC : NULL!!\n", tp->pModemFactory->pCurr->rate );
            }
            else
            {
                //tp->txFUNC = tp->txiq.tx_data;	// orig

				txFUNC_Set( tp, tp->txiq.tx_data, CDS( "txV27Train, case 7" ) );


                infomsg( "v27 Data Phase %d \n", tp->pModemFactory->pCurr->rate );
#if 0           // wie bei v.17 herausgenommen
                if( !tp->RemoteECM )
                {
                    int i;
                    infomsg( "TX-FUNC : TX%d! ohne ECM", tp->UsedBaudRate);
                    memset( RUHE_FIFO, 0x00, sizeof( RUHE_FIFO ) ); // Zeit kompensieren bis Gateway Daten hat !!
                    for( i = 0; i < 0; i++ ) TXDataENQU( tp, RUHE_FIFO,  sizeof( RUHE_FIFO ) );
                }
                else {
                    infomsg( "TX-FUNC : TX%d! mit ECM", tp->UsedBaudRate);
                }
#endif
                if (tp->txFUNC)
                    tp->txFUNC( tp );
            }
    }
    return;
}

/*=====================================================================*\
  \*=====================================================================*/
static void	tx4800  ( struct T3x_ *tp )
{
    TXHSPEED  *v27 = &tp->ms.txh;
    int b1, b2;
	int bTxDataQFilled	= 1;

    /*---------------------------------------------------------------------*/
    while( ( AQDataFILL(tp) < AQ_SETPOINT ) && bTxDataQFilled )
    {
        b1 = ( TXDataDEQ1( tp ) );
        if( b1 < 0 )
        {
            bTxDataQFilled	= 0;
            TxRate_OnTxDataQEmpty( tp );
        }

        b1 &= 0x0ff;
        txScramSend( tp, v27,	b1 >> 5 );
        txScramSend( tp, v27,	b1 >> 2 );
        b2 = ( TXDataDEQ1( tp ) ) & 0x0ff;      // todo b2 usw. auch auf -1 testen
        txScramSend( tp, v27, (( b1 & 0x03 ) << 1 ) | (( b2 & 0x80 ) >> 7 ) );

        txScramSend( tp, v27,	 b2 >> 4 );
        txScramSend( tp, v27,	 b2 >> 1 );
        b1 = ( TXDataDEQ1( tp ) ) & 0x0ff;
        txScramSend( tp, v27, (( b2 & 0x01 ) << 2 ) | (( b1 & 0xc0 ) >> 6 ) );
        txScramSend( tp, v27,	b1 >> 3 );
        txScramSend( tp, v27,	b1 );
    }
}
