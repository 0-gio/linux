/*=====================================================================*\

	1200 Transmitter :

	SIGNALFREQUENZ		1200 LOW  Channel -> CALLER
				2400 HIGH Channel -> CALLED
	BAUDFREQUENZ		 600
	SAMPLEFREQUENZ		8000

	DIBITS	  PHASENŽNDERUNG
	 1  01	      0ø
	 0  00	     90ø
	 3  11	    270ø
	 2  10	    180ø

\*=====================================================================*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sin2100.h"
#include "tx1200.h"
#include "fdebug.h"
#include "modems.h"
#include "ruhe.h"


static int xxxSINCOS[200] = {
    0,   16,   32,   48,   64,   80,   96,  112,  127,  143,
  158,  173,  188,  203,  218,  232,  247,  261,  274,  288,
  301,  314,  326,  339,  350,  362,  373,  384,  395,  405,
  414,  423,  432,  441,  449,  456,  463,  470,  476,  482,
  487,  492,  496,  500,  503,  506,  508,  510,  511,  512,
  512,  512,  511,  510,  508,  506,  503,  500,  496,  492,
  487,  482,  476,  470,  463,  456,  449,  441,  432,  423,
  414,  405,  395,  384,  373,  362,  350,  339,  326,  314,
  301,  288,  274,  261,  247,  232,  218,  203,  188,  173,
  158,  143,  127,  112,   96,   80,   64,   48,   32,   16,
    0,  -16,  -32,  -48,  -64,  -80,  -96, -112, -127, -143,
 -158, -173, -188, -203, -218, -232, -247, -261, -274, -288,
 -301, -314, -326, -339, -350, -362, -373, -384, -395, -405,
 -414, -423, -432, -441, -449, -456, -463, -470, -476, -482,
 -487, -492, -496, -500, -503, -506, -508, -510, -511, -512,
 -512, -512, -511, -510, -508, -506, -503, -500, -496, -492,
 -487, -482, -476, -470, -463, -456, -449, -441, -432, -423,
 -414, -405, -395, -384, -373, -362, -350, -339, -326, -314,
 -301, -288, -274, -261, -247, -232, -218, -203, -188, -173,
 -158, -143, -127, -112,  -96,  -80,  -64,  -48,  -32,  -16,
};
/*---------- min bei B1 und C4 hier noch nicht definiert --------------*/
#ifndef min
	#define min(a,b)    (((a) < (b)) ? (a) : (b))
#endif

/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
#define PHASE0		1
#define PHASE90 	0
#define PHASE180	2
#define PHASE270	3

/*---------------------------------------------------------------------*/
/*----- PROTOTYPES ----------------------------------------------------*/
/*---------------------------------------------------------------------*/
static	void	getByte8E		( MODEMS *ax );
static	void	getByte8N		( MODEMS *ax );
static	void	getByte7E		( MODEMS *ax );
static	void	getByte7N		( MODEMS *ax );
static	void	tx1200TrainCalled	( MODEMS *ax );
static	void	tx2400TrainCalled	( MODEMS *ax );
static	void	tx1200			( MODEMS *ax );
static	void	tx2400bis		( MODEMS *ax );
#ifndef _ICC
static	void	tx1200_Scram		( MODEMS *ax, int dibit );
static	void	tx2400_Scram		( MODEMS *ax, int quad );
static	void	txDiLow 		( void *ax, int dibit );
static	void	tx24High		( void *ax, int dibit );
static	void	tx24Low 		( void *ax, int dibit );
static	void	txDiHigh		( void *ax, int dibit );
#endif

/*-------------------------------------------- NEUNEUNEU -------------------*/
/*-------------------------------------------- NEUNEUNEU -------------------*/
/*-------------------------------------------- NEUNEUNEU -------------------*/
/*-------------------------------------------- NEUNEUNEU -------------------*/

static int TP_600[120] = {
     43,     32,     10,    -24,    -67,   -119,   -179,   -245,
       -316,   -391,   -467,   -543,   -616,   -684,   -745,   -798,
       -839,   -867,   -880,   -875,   -852,   -808,   -741,   -652,
       -537,   -398,   -233,    -41,    176,    420,    689,    983,
       1300,   1640,   2000,   2379,   2774,   3184,   3605,   4036,
       4472,   4912,   5352,   5789,   6220,   6641,   7050,   7443,
       7818,   8170,   8499,   8800,   9072,   9312,   9519,   9690,
       9825,   9922,   9980,  10000,   9980,   9922,   9825,   9690,
       9519,   9312,   9072,   8800,   8499,   8170,   7818,   7443,
       7050,   6641,   6220,   5789,   5352,   4912,   4472,   4036,
       3605,   3184,   2774,   2379,   2000,   1640,   1300,    983,
        689,    420,    176,    -41,   -233,   -398,   -537,   -652,
       -741,   -808,   -852,   -875,   -880,   -867,   -839,   -798,
       -745,   -684,   -616,   -543,   -467,   -391,   -316,   -245,
       -179,   -119,    -67,    -24,     10,     32,     43,      0
};


/*---------------------------------------------------------------------------*\
   return: Anzahl der modulierten samples  (13 oder 14)
\*---------------------------------------------------------------------------*/
int TxIQ600(V22BIS *t,unsigned char *buf,int I,int Q) {
    int k,index,out,outIm;
    int N=0;
    /*------------------------------------- Tapped Delay line füllen --*/ 
    t->ReTDL[0] = t->ReTDL[1];
    t->ReTDL[1] = t->ReTDL[2];
    t->ReTDL[2] = I;
    t->ImTDL[0] = t->ImTDL[1];
    t->ImTDL[1] = t->ImTDL[2];
    t->ImTDL[2] = Q;

    /*--------------------------------------- Interpolation now !! -----*/ 
    while(t->InterpolStepSample < 40) {
        /*---------------------------------- filtern ------------------*/
        index = 39 - t->InterpolStepSample;
        t->InterpolStepSample += 3;
        out = outIm = 0;    
        out += t->ReTDL[0] * TP_600[index + 0] ;
        out += t->ReTDL[1] * TP_600[index + 40] ;
        out += t->ReTDL[2] * TP_600[index + 80] ;
        outIm += t->ImTDL[0] * TP_600[index + 0] ;
        outIm += t->ImTDL[1] * TP_600[index + 40] ;
        outIm += t->ImTDL[2] * TP_600[index + 80] ;
        /*---------------------------------- modulieren ---------------*/
        outIm = outIm * xxxSINCOS[t->phi];
        k = t->phi + 50;
        if(k > 199) k-= 200;
        out = out * xxxSINCOS[k];
        t->phi  += t->fc;
        if(t->phi > 199) t->phi-= 200;
        /*---------------------------------- next sample -------------*/
        buf[N++] = (unsigned char)PCMgen(((out-outIm)*3)>>16); 
    }
    t->InterpolStepSample -= 40;
return N;    
}

/*-------------------------------------------- NEUNEUNEU -------------------*/
/*-------------------------------------------- NEUNEUNEU -------------------*/
/*-------------------------------------------- NEUNEUNEU -------------------*/

/*=====================================================================*\
\*=====================================================================*/
void	SetModemV22bis	( MODEMS *ax )
{
/*---------------------------------------------------------------------*/
	if( ax->DataBits == 8 )
		ax->getB = ax->Parity ? getByte8E : getByte8N;
	else	ax->getB = ax->Parity ? getByte7E : getByte7N;

    ax->RxOutByte = ax->RxOutBits = 0;
    ax->nRxBits = 2;
    ax->nTxBits = 2;
/*---------------------------------------------------------------------*/
	V22BISinit( ( MODEMS * ) ax );

/*----- Aktiv angerufen - Calling -------------------------------------*/
	if( ax->Initiator )
	{
	  ax->rxTRAIN	   = 1;
	  ax->rxTRAINPHASE = 0;
	  ax->RXFUNK	   = rx1200;
	  ax->TXFUNK	   = NULL;
debug_S("RXFUNK=rx1200\n");
	} else		/* Called */
	{ ax->txTRAINPHASE = 0;
	  ax->TXFUNK	   = tx1200TrainCalled;
	  ax->RXFUNK	   = NULL;
debug_S("TXFUNK=tx1200TrainCalled\n");
	}
}
/*=====================================================================*\
	Scrambler   1 + x-14 + x-17
	 65432109876543210  BitPos
	 12 12
\*=====================================================================*/
static	void	tx1200_Scram	( MODEMS *ax, int di )
{
	int	sDi;
	long	sc;
	V22BIS *v22 = &ax->ms.v22;
	static	int REVDI[] = { 0, 2, 1, 3 };

/*---------------------------------------------------------------------*/
	sc  = v22->txScramBuf;
	sDi = (int) ( ( REVDI[ di ] ^ ( sc >> 12 ) ^ ( sc >> 15 )) & 0x03 );
	v22->txScramBuf = ( sc << 2 ) | sDi;
	v22->TX_V22( ax, sDi );
}
/*=====================================================================*\
\*=====================================================================*/
static	void	tx2400_Scram	( MODEMS *ax, int qb )
{
	int	sQ;
	long	sc;
	V22BIS *v22 = &ax->ms.v22;
	static	int REVQ[] = { 0x00, 0x08, 0x04, 0x0c,
			       0x02, 0x0a, 0x06, 0x0e,
			       0x01, 0x09, 0x05, 0x0d,
			       0x03, 0x0b, 0x07, 0x0f,
			     };

/*---------------------------------------------------------------------*/
	sc = v22->txScramBuf;
	qb = REVQ[ qb ];

/*---------------------------------------------------------------------*/
	sQ = (int) ( ( qb ^ ( sc >> 10 ) ^ ( sc >> 13 )) & 0x0f );

/*---------------------------------------------------------------------*/
	v22->txScramBuf = ( sc << 4 ) | sQ;
	v22->TX_V22( ax, sQ );
}
/*=====================================================================*\
\*=====================================================================*/
static	 int Phas[4] = { 1, 0, 2, 3 };

static int sin4[4] = {0,1,0,-1};
static int cos4[4] = {1,0,-1,0};

/*=====================================================================*\
\*=====================================================================*/
static	void	txDiLow 	 ( void *vv, int dibit )
{
    int I,Q,i,q;
    unsigned char buf[14]; 
	MODEMS *ax = ( MODEMS * ) vv;
	V22BIS *v = &ax->ms.v22;

	v->TXOLDPH = ( v->TXOLDPH + Phas[dibit] ) & 0x03;
    i=3; 
    q=1;
    I = cos4[ v->TXOLDPH ] * i - sin4[v->TXOLDPH]*q;
    Q = cos4[ v->TXOLDPH ] * q + sin4[v->TXOLDPH]*i;
    i = TxIQ600(v,buf,I,Q);
    MODEMdataENQ( ax, buf, i);
}
/*=====================================================================*\
\*=====================================================================*/
static	void	txDiHigh	 ( void *vv, int dibit )
{
    int i,q,I,Q;
    unsigned char buf[14];
	MODEMS *ax = ( MODEMS * ) vv;
	V22BIS *v = &ax->ms.v22;

	v->TXOLDPH = ( v->TXOLDPH + Phas[dibit] ) & 0x03;
    i=3; 
    q=1;
    I = cos4[ v->TXOLDPH ] * i - sin4[v->TXOLDPH]*q;
    Q = cos4[ v->TXOLDPH ] * q + sin4[v->TXOLDPH]*i;
    i = TxIQ600(v,buf,I,Q);
    MODEMdataENQ( ax, buf, i);
}
/*=====================================================================*\
\*=====================================================================*/
static	void	tx24High	( void *vv, int qBit )
{
    int i=0,q=0,I,Q;
    unsigned char buf[14];
	MODEMS *ax = ( MODEMS * ) vv;
	V22BIS *v = &ax->ms.v22;

/*----- Phasenwechsel kodieren ----------------------------------------*/
	v->TXOLDPH = ( v->TXOLDPH + Phas[ ( qBit >> 2 ) & 0x03 ] ) & 0x03;
	qBit = ( qBit & 0x03 ) | ( v->TXOLDPH << 2 );

    switch ( qBit) {
        case 0: i=1; q=1; break;
        case 1: i=3; q=1; break;
        case 2: i=1; q=3; break;
        case 3: i=3; q=3; break;
    }
    I = cos4[ v->TXOLDPH ] * i - sin4[v->TXOLDPH]*q;
    Q = cos4[ v->TXOLDPH ] * q + sin4[v->TXOLDPH]*i;
    i = TxIQ600(v,buf,I,Q);
    MODEMdataENQ( ax, buf, i);
}
/*=====================================================================*\
\*=====================================================================*/
static	void	tx24Low 	( void *vv, int qBit )
{
    unsigned char buf[14];
    int I,Q,i=0,q=0;
	MODEMS *ax = ( MODEMS * ) vv;
	V22BIS *v = &ax->ms.v22;

	v->TXOLDPH = ( v->TXOLDPH + Phas[ ( qBit >> 2 ) & 0x03 ] ) & 0x03;
	qBit = ( qBit & 0x03 );
  
    switch ( qBit) {
        case 0: i=1; q=1; break;
        case 1: i=3; q=1; break;
        case 2: i=1; q=3; break;
        case 3: i=3; q=3; break;
    }
    I = cos4[ v->TXOLDPH ] * i - sin4[v->TXOLDPH]*q;
    Q = cos4[ v->TXOLDPH ] * q + sin4[v->TXOLDPH]*i;
    i = TxIQ600(v,buf,I,Q);
    MODEMdataENQ( ax, buf, i);
}
/*=====================================================================*\
	Start und Stopbits anh„ngen
	STOP dddd dddd START
	wenn keine Daten nur Stopbits senden
	1 Startbit 8 Datenbits No Parity 1 Stopbit -> 10 Bit
\*=====================================================================*/
static	int FP[4]  = { 0x0f, 0x0e, 0x0c, 0x08 };
static	void	getByte8N	( MODEMS *ax )
{
	int  outByte;
	if( ax->outBits < 4 )
	{ outByte = MODEMdataDEQ1( ax );
	  if( outByte < 0 )
	  { ax->outByte |= FP[ ax->outBits ];
	    ax->outBits  = 4;
	  } else
	  { ax->outByte |= ( outByte | 0x100 ) << ( ax->outBits + 1 );
	    ax->outBits += 10;
	  }
	}
}
/*=====================================================================*\
	Start und Stopbits anh„ngen
	STOP dddd dddd START
	wenn keine Daten nur Stopbits senden
	1 Startbit 8 Datenbits Even Parity 1 Stopbits -> 11 Bit
\*=====================================================================*/
static	void	getByte8E	( MODEMS *ax )
{
	int  outByte;
	int  NumOnes=0;

	if( ax->outBits < 4 )
	{ outByte = MODEMdataDEQ1( ax );
	  if( outByte < 0 )
	  { ax->outByte |= FP[ ax->outBits ];
	    ax->outBits  = 4;
	  } else
	  {
if(outByte &1) NumOnes++;        
if(outByte &2) NumOnes++;        
if(outByte &4) NumOnes++;        
if(outByte &8) NumOnes++;        
if(outByte &16) NumOnes++;        
if(outByte &32) NumOnes++;        
if(outByte &64) NumOnes++;
if(outByte &128) NumOnes++;
if(ax->Parity == 1) NumOnes = (NumOnes &1)?0:1;  /*--------------- Parity even odd unklar (mb) -*/        

	    if( NumOnes & 0x01 ) outByte = ( outByte << 1 ) | 0x201;
	    else		 outByte = ( outByte << 1 ) | 0x200;
	    ax->outByte |= outByte << ( ax->outBits + 1 );
	    ax->outBits += 11;
	  }
	}
}
/*=====================================================================*\
	Start und Stopbits anh„ngen
	START dddd dddd STOP
	wenn keine Daten nur Stopbits senden
	1 Startbit 7 Datenbits Even Parity 1 Stopbit -> 10 Bit
\*=====================================================================*/
static	void	getByte7E	( MODEMS *ax )
{
	int  outByte;
    int NumOnes;
    NumOnes = 0;

	if( ax->outBits < 4 )
	{
    if(ax->Connected)     {
        outByte = MODEMdataDEQ1( ax );
//if(outByte >=0) CA_PRINTF(" sende 0x%x ",outByte);    
    }
    else outByte = -1;

	  if( outByte < 0 )
	  { ax->outByte |= FP[ ax->outBits ];
	    ax->outBits  = 4;
	  } else
	  {
if(outByte &1) NumOnes++;        
if(outByte &2) NumOnes++;        
if(outByte &4) NumOnes++;        
if(outByte &8) NumOnes++;        
if(outByte &16) NumOnes++;        
if(outByte &32) NumOnes++;        
if(outByte &64) NumOnes++;
if(ax->Parity == 1) NumOnes = (NumOnes &1)?0:1;  /*--------------- Parity even odd unklar (mb) -*/        
	    if( (NumOnes & 1) ) outByte = ( outByte ) | 0x180;
	    else		 outByte = ( outByte ) | 0x100;
	    ax->outByte |= outByte << ( ax->outBits + 1 );
	    ax->outBits += 10;
	  }
	}
}
/*=====================================================================*\
	Start und Stopbits anh„ngen
	STOP dddd dddd START
	wenn keine Daten nur Stopbits senden
	1 Startbit 7 Datenbits kein Parity 1 Stopbits -> 9 Bit
\*=====================================================================*/
static	void	getByte7N	( MODEMS *ax )
{
	int  outByte;

	if( ax->outBits < 4 )
	{ outByte = MODEMdataDEQ1( ax );
	  if( outByte < 0 )
	  { ax->outByte |= FP[ ax->outBits ];
	    ax->outBits  = 4;
	  } else
	  { ax->outByte |= ( outByte | 0x080 ) << ( ax->outBits + 1 );
	    ax->outBits += 9;
	  }
	}
}
/*=====================================================================*\
	Trainingsphase Called
\*=====================================================================*/
void	tx1200TrainCalled ( MODEMS *ax	)
{
	int	len;
	V22BIS *v2 = &ax->ms.v22;

/*---------------------------------------------------------------------*/
	switch( ax->txTRAINPHASE )
	{ case 0 :
		   ax->txTRAINPHASE = 1;
debug_S( " Tx12TrC->TRN1 " );
		   v2->TX_V22  = txDiHigh;
		   ax->DataLen = 2150 * 8;
		  /* break;   kein break (mb) ---*/

/*------- 2150 +- 350 msec Silence ------------------------------------*/
	  case 1 : while( ax->DataLen )
		   { if( AQDataFILL( ax ) > nFIFOSIZE ) return;
		     ax->DataLen -= MODEMdataENQ( ax, RUHE_FIFO, min( 32, ax->DataLen ) );
		   }
		   ax->txTRAINPHASE = 2;
		   ax->DataLen	    = 3300 * 8;

/*---------------- Empf„nger starten ----------------------------------*/
		   ax->rxTRAINPHASE = 0;
		   ax->rxTRAIN	    = 1;
		   ax->RXFUNK	    = rx1200;
debug_S("RXFUNK=rx1200\n");
debug_S( " Tx12TrC->TRN2 " );

/*------- 3300 +- 700 msec 2100 Hz ------------------------------------*/
	  case 2 : while( ax->DataLen )
		   { if( AQDataFILL( ax ) > nFIFOSIZE ) return;
		     len = MAXSIN2100 > ax->DataLen ? ax->DataLen : MAXSIN2100;
		     if( AQDataFree( ax ) < len ) return;
		     ax->DataLen -= MODEMdataENQ( ax, sin2100, len );
		   }
		   ax->DataLen	    = 75 * 8;
		   ax->txTRAINPHASE = 3;
debug_S( " Tx12TrC->TRN3 " );

/*------- 75 msec Ruhe ------------------------------------------------*/
	  case 3 : while( ax->DataLen )
		   { if( AQDataFILL( ax ) > nFIFOSIZE ) return;
		     ax->DataLen -= MODEMdataENQ( ax, RUHE_FIFO, min( 32, ax->DataLen ) );
		   }
		   ax->txTRAINPHASE = 4;
		   ax->DataLen	    = 600; /* 1 Sec */
debug_S( " Tx12TrC->TRN4 " );

/*------- unscrambled 11 ----------------------------------------------*/
	  case 4 : while( ax->DataLen )
		   { if( v2->EXTENDEDMODE )
		     { debug_S( "±2400ð" );
		       ax->txTRAINPHASE = 0;
		       ax->TXFUNK	= tx2400TrainCalled;
debug_S("TXFUNK=tx2400TrainCalled\n");
    	       if( AQDataFILL( ax ) > nFIFOSIZE ) return;
		       v2->TX_V22( ax, 0x03 );
		       ax->TXFUNK(ax);
               return;
		     }
		     if( AQDataFILL( ax ) > nFIFOSIZE ) return;
		     v2->TX_V22( ax, 0x03 );
		     ax->DataLen--;
		   }
		   ax->txTRAINPHASE = 5;
		   ax->DataLen	   = 600; /* 1 Sec */
debug_S( " Tx12TrC->TRN5 " );

/*------- scrambled 11 ------------------------------------------------*/
	  case 5 : while( ax->DataLen )
		   { if( AQDataFILL( ax ) > nFIFOSIZE ) return;
		     tx1200_Scram( ax, 0x03 );
		     ax->DataLen--;
		   }
		   ax->txTRAINPHASE = 6;
		   ax->TXFUNK	    = tx1200;
debug_S("TXFUNK=tx1200\n");
debug_S( " Tx12TrC->TRN6 " );
ax->TXFUNK(ax);
/*---------------- Training finished ----------------------------------*/
		   break;
	}
}
/*=====================================================================*\
	Train 2400  nachdem S1 von Gegenseite erkannt
\*=====================================================================*/
static	void	tx2400TrainCalled ( MODEMS *ax	)
{
	V22BIS *v2 = &ax->ms.v22;

/*---------------------------------------------------------------------*/
	switch( ax->txTRAINPHASE )
	{ case 0 :
debug_S( " Tx24TrC->TRN1 " );
		ax->txTRAINPHASE  = 1;
		ax->DataLen = 30;

/*------- S1 : 00 11 fr 100 msec --------------------------------*/
	  case 1 :
		while( ax->DataLen )
		{ if( AQDataFILL( ax ) > nFIFOSIZE ) return;
		  v2->TX_V22( ax, 0x03 );
		  v2->TX_V22( ax, 0x03 );
		  ax->DataLen--;
		}
		ax->DataLen = 900;
		ax->txTRAINPHASE  = 2;
debug_S( " Tx24TrC->TRN2 " );
/*------- scrambled Eggs 1200 Baud bis von Gegenseite 2400 Baud -------*/
	  case 2 :
		while( ax->DataLen )
		{ if( AQDataFILL( ax ) > nFIFOSIZE ) return;
		  tx1200_Scram( ax, 0x03 );
		  ax->DataLen--;
/*--------------- 32 Bits scrambled 1's received ----------------------*/
		  if( ax->rxTRAINPHASE == 6 ) break;
		}
debug_S( " Tx24TrC->TRN3 " );
		v2->TX_V22 = tx24High;
		ax->DataLen = 1200;
		ax->txTRAINPHASE  = 3;
/*		break;    mb  no no no!! */

/*------- šbergang nach 2400 V.22 bis ---------------------------------*/
	  case 3 :
		while( ax->DataLen )
		{ if( AQDataFILL( ax ) > nFIFOSIZE ) return;
		  tx2400_Scram( ax, 0x0f );
		  ax->DataLen--;
		}
/*---------------- Training finished ----------------------------------*/
		ax->TXFUNK	 = tx2400bis;
debug_S("TXFUNK=tx2400bis\n");
        ax->TXFUNK(ax); /*---- mb ---*/
		break;
	}
}
#if 0
/*=====================================================================*\
\*=====================================================================*/
static	void	tx1200	( MODEMS *ax )
{
	int    outByte;
/*---------------------------------------------------------------------*/
	while( AQDataFILL( ax ) < nFIFOSIZE )
	{
	  outByte = MODEMdataDEQ1( ax );
	  if( outByte < 0 )
	  { tx1200_Scram( ax, 0x03 );
	    tx1200_Scram( ax, 0x03 );
	    tx1200_Scram( ax, 0x03 );
	    tx1200_Scram( ax, 0x03 );
	  }
	  else
/* 0S */  { tx1200_Scram( ax,  ( outByte << 1 ) & 0x02 );
/* 21 */    tx1200_Scram( ax,  ( outByte >> 1 ) & 0x03 );
/* 43 */    tx1200_Scram( ax,  ( outByte >> 3 ) & 0x03 );
/* 65 */    tx1200_Scram( ax,  ( outByte >> 5 ) & 0x03 );
/* S7 */    tx1200_Scram( ax, (( outByte >> 7 ) & 0x01 ) + 0x02 );
	  }
	}
}
#else
/*=====================================================================*\
\*=====================================================================*/
static	void	tx1200	( MODEMS *ax )
{
	while( AQDataFILL( ax ) < nFIFOSIZE )
	{ ax->getB( ax );
/*CA_PRINTF(" (0x%x) ", ax->outByte & 0x0f );
*/	  //tx2400_Scram( ax, ax->outByte & 0x0f );
      tx1200_Scram( ax,  ax->outByte  & 0x03 );
      tx1200_Scram( ax,  (ax->outByte>>2)  & 0x03 );
	  ax->outByte >>= 4;
	  ax->outBits  -= 4;
	}
}

#endif
/*=====================================================================*\
\*=====================================================================*/
static	void	tx2400bis	( MODEMS *ax )
{
	while( AQDataFILL( ax ) < nFIFOSIZE )
	{ ax->getB( ax );
/*CA_PRINTF(" (0x%x) ", ax->outByte & 0x0f );
*/	  tx2400_Scram( ax, ax->outByte & 0x0f );
	  ax->outByte >>= 4;
	  ax->outBits  -= 4;
	}
}
/*=====================================================================*\
	Trainingsphase Calling
\*=====================================================================*/
void	tx1200TrainCont ( MODEMS *ax )
{
	V22BIS *v2 = &ax->ms.v22;

/*---------------------------------------------------------------------*/
	switch( ax->txTRAINPHASE )
	{ case 0 :
		v2->TX_V22  = txDiLow;
		ax->DataLen = 30;
		ax->txTRAINPHASE  = 1;
#if 0
		ax->DataLen = 1074;
		ax->txTRAINPHASE  = 2;
debug_S( " Tx12TrA->TRN2 " );
#else
/*------- S1 : 00 11 fr 100 msec --------------------------------*/
	  case 1 :
		while( ax->DataLen )
		{
		  if( AQDataFILL( ax ) > nFIFOSIZE ) return;
		  v2->TX_V22( ax, 0x00 );
		  v2->TX_V22( ax, 0x03 );
		  ax->DataLen--;
		}
		ax->DataLen = 1074;
		ax->txTRAINPHASE  = 2;
debug_S( " Tx12TrA->TRN2 " );
/*------- scrambled Eggs bis von GegenSeite scrambled 1 ----------*/
#endif
	  case 2 :
		while( ax->DataLen )
		{ if( AQDataFILL( ax ) > nFIFOSIZE ) return;
		  tx1200_Scram( ax, 0x03 );
		  ax->DataLen--;
		}
		if( !v2->EXTENDEDMODE )
        {
            /*---------------- Training finished ----------------------------------*/
debug_S("TXFUNK=tx1200\n");
		    ax->TXFUNK  = tx1200;
            ax->TXFUNK(ax);   /*------- mb ----*/
    	    break;
        }
	    ax->DataLen = 380; /* 600 msec weitersenden */
	    ax->txTRAINPHASE  = 3;
debug_S( " TRN2-->TRN3 " );
		 /*---- kein break !!! (mb)*/
/*------- V.22bis noch 600 msec 1200Baud Senden -----------------------*/
	  case 3 :
		while( ax->DataLen )
		{ if( AQDataFILL( ax ) > nFIFOSIZE ) return;
		  tx1200_Scram( ax, 0x03 );
		  ax->DataLen--;
		}
		ax->DataLen = 1074;
		v2->TX_V22  = tx24Low;
		ax->txTRAINPHASE  = 4;
debug_S( " Tx12TrA->TRN4 " );
        /*----------- kein break (mb) !!!  ---*/
/*------- šbergang nach 2400 V.22 bis ---------------------------------*/
	  case 4 :
		while( ax->DataLen )
		{ if( AQDataFILL( ax ) > nFIFOSIZE ) return;
		  tx2400_Scram( ax, 0x0f );
		   ax->DataLen--;
		}

/*---------------- Training finished ----------------------------------*/
		ax->TXFUNK	 = tx2400bis;
debug_S("TXFUNK=tx2400bis\n");
        ax->TXFUNK(ax);    /*------- mb ----*/
		break;
	}
}
#ifdef _SOLO
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int    tttSetModemV22bis( MODEMS *ax )
{

/*---------------------------------------------------------------------*/
	if( ax->DataBits == 8 )
		ax->getB = ax->Parity ? getByte8E : getByte8N;
	else	ax->getB = ax->Parity ? getByte7E : getByte7N;

/*---------------------------------------------------------------------*/
	V22BISinit( ax );

ax->nRxBits = 2;
/*----- Aktiv angerufen - Calling -------------------------------------*/
	if( ax->Initiator )
	{
	  ax->rxTRAIN	   = 1;
	  ax->rxTRAINPHASE = 0;
	  ax->TXFUNK	   = tx1200TrainCont;
debug_S("TXFUNK=tx1200TrainCont\n");
	} else		/* Called */
	{ ax->txTRAINPHASE = 0;
	  ax->TXFUNK	   = tx1200TrainCalled;
debug_S("TXFUNK=tx1200TrainCalled\n");
	}
}
#endif
