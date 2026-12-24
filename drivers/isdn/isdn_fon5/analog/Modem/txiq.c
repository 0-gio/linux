#include <string.h>
#include <math.h>
#include "modems.h"
#ifdef _SOLO
 #include "txdebug.h"
#else
 #include "fdebug.h"
#endif

#define _MAXSINDEX 80
#define _ANZ_KOEFF  30

#ifdef _FloatRechnung
/*############################################################################*/

static	float TxFilter[ _ANZ_KOEFF ] =
{
  -0.00511f, -0.00936f, -0.01339f, -0.01615f, -0.01644f,
  -0.01317f, -0.00556f, 0.00670f, 0.02324f, 0.04302f,
   0.06438f, 0.08527f, 0.10347f, 0.11693f, 0.12409f,
   0.12409f, 0.11693f, 0.10347f, 0.08527f, 0.06438f,
   0.04302f, 0.02324f, 0.00670f, -0.00556f, -0.01317f,
  -0.01644f, -0.01615f, -0.01339f, -0.00936f, -0.00511f
  };

/*---------------------------------------------------------------------------*\
	       Transmit IQ gefiltert fuer Baudrate = 2400
		  Delay von einer Symboleinheit !!!		  float, slow
	       return Anzahl der gesendeten Bytes
\*---------------------------------------------------------------------------*/
int TxIQ_2400(MODEMS *ax,TXFILTER *t,int I,int Q) {
    long signal;
    int Ticks24k;
    float TXFI,TXFQ;
    int count;
    count = 0;

    for( Ticks24k = 0; Ticks24k <10; Ticks24k++ )
	/*----------------------------------------------- 24 kHz -------------*/
	{
	if( t->TicksDezi == 0 )
	    /*--------------------------------------- 8 kHz Anfang -----------*/
	    {

	    /*------------------------------------ Signalberechnung slow -----*/
	    TXFI =  TxFilter[Ticks24k]    * (float)I
		   + TxFilter[Ticks24k+10] * t->I_1
		   + TxFilter[Ticks24k+20] * t->I_2;

	    TXFQ =  TxFilter[Ticks24k]    * (float)Q
		   + TxFilter[Ticks24k+10] * t->Q_1
		   + TxFilter[Ticks24k+20] * t->Q_2;

	    signal = (int)((  TXFI * sin(t->Sindex)
		      + TXFQ * sin(t->Cindex) ) * t->TxAmpl);

	    t->Sindex += t->DeltaModPhase;
	    if(t->Sindex > _ZweiPI) t->Sindex -= _ZweiPI;

	    t->Cindex = t->Sindex + (_ZweiPI/4.0f);
	    if(t->Cindex > _ZweiPI) t->Cindex -= _ZweiPI;

//TRACE2("(%d) ",signal);
	    /*----- debugAnalENQ1(signal); -----*/
	    signal = PCMgen( signal )
	    MODEMdataENQ( ax, &signal, 1);
	    /*----- AQDataENQ1(ax,PCMgen( signal )); -----*/
	    /*----- txAnalENQ1(t->bkanal,PCMgen( signal )); -----*/
	    count ++;
	    }
	    /*-------------------------------------- ende 8kHz -----------*/
	if(++t->TicksDezi >= 3) t->TicksDezi=0;
	}
	/*------------------------------------------ ende 24 kHz ---------*/

    t->I_2=t->I_1; t->I_1=(float)I;
    t->Q_2=t->Q_1; t->Q_1=(float)Q;
    return count;
}


#else
/*############################################################################*/

/*--------------------------------------------------- Tabelle Tx-Filter  -----*/
static	long int TxFilterK[ _ANZ_KOEFF ] =
{
	   /*----- 0,	  (-26/4),    (-118/4),    (-262/4),	(-390/4), -----*/
    /*----- (-379/4),	  (-86/4),     (620/4),    (1813/4),	(3474/4), -----*/
    /*----- (5478/4),	 (7602/4),    (9563/4),   (11073/4),   (11894/4), -----*/
   /*----- (11894/4),	(11073/4),    (9563/4),    (7602/4),	(5478/4), -----*/
    /*----- (3474/4),	 (1813/4),     (620/4),     (-86/4),	(-379/4), -----*/
    /*----- (-390/4),	 (-262/4),    (-118/4),     (-26/4),	   (0/4), -----*/

			     /*----- wegen fritz32 -----*/
		0,	-12,	  -58,	   -130,     -194,
	     -188,	-42,	  310,	    907,     1737,
	     2739,     3801,	 4782,	   5536,     5947,
	     5947,     5536,	 4782,	   3801,     2739,
	     1737,	907,	  310,	    -42,     -188,
	     -194,     -130,	  -58,	    -12,	0





};

#define _TX_SIG(x,y,z)	{\
    TXFI = TxFilterK[(x)] *(long) I + TxFilterK[(y)] * t->I_1 + TxFilterK[(z)] * t->I_2;\
    TXFQ = TxFilterK[(x)] *(long) Q + TxFilterK[(y)] * t->Q_1 + TxFilterK[(z)] * t->Q_2;\
    signal =  (  TXFI * SinTab80[t->Sindex]  \
	       + TXFQ * SinTab80[t->Cindex] )/30000l;  \
    t->Sindex += 18; t->Cindex += 18;			    \
    if(t->Sindex > _MAXSINDEX-1) t->Sindex -= _MAXSINDEX;   \
    if(t->Cindex > _MAXSINDEX-1) t->Cindex -= _MAXSINDEX;   \
    tmpPCM = PCMgen((int) signal );			    \
    EchoWriteToBuf(tmpPCM,ax); MODEMdataENQ1(ax,tmpPCM); }


/*---------------------------------------------------------------------------*\
	       Transmit IQ gefiltert fuer Baudrate = 2400
		  Delay von einer Symboleinheit !!!
\*---------------------------------------------------------------------------*/
int TxIQ_2400(MODEMS *ax,TXFILTER *t,int I,int Q) {
    long signal;
    long TXFI,TXFQ;
/*======================================================= FAST ===============*/
int tmp,tmpPCM;
int n_sended;

/*----- TRACE1("$"); -----*/
    tmp = t->TabIndex ;
    n_sended = 3;
    switch(t->Remain)
	{
	    case 0:
		_TX_SIG(0,10,20); if(++tmp > 39) tmp=0; /* Filterkoeff 0,10,20 */
		_TX_SIG(3,13,23); if(++tmp > 39) tmp=0;   /*----- 4 mal -----*/
		_TX_SIG(6,16,26); if(++tmp > 39) tmp=0;
		_TX_SIG(9,19,29);
		t->Remain = 1;
		n_sended = 4;
		break;
	    case 1:
		_TX_SIG(2,12,22); if(++tmp > 39) tmp=0;   /*----- 3 mal -----*/
		_TX_SIG(5,15,25); if(++tmp > 39) tmp=0;
		_TX_SIG(8,18,28);
		t->Remain = 2;
		break;
	   default:
		_TX_SIG(1,11,21); if(++tmp > 39) tmp=0;   /*----- 3 mal -----*/
		_TX_SIG(4,14,24); if(++tmp > 39) tmp=0;
		_TX_SIG(7,17,27);
		t->Remain = 0;
	}
    if(++tmp > 39) tmp=0;
    t->TabIndex = tmp;
    /*------------------------------------------------- Schieberegister -----*/
    t->I_2 = t->I_1; t->I_1 = I;
    t->Q_2 = t->Q_1; t->Q_1 = Q;

return n_sended;
}
/*############################################################################*/
#endif
