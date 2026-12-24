/*---------------------------------------------------------------------------*\
*
*	MODUL v23.c    V.23 Sender und Empf„nger
*                                 nur CALLING MODE !!!!!
*	Created :	8.7.1998      by      mb
*	Last Change :	00.00.1989	by	...
*
\*---------------------------------------------------------------------------*/
#include <string.h>
#include "modems.h"
#include "v23.h"
#include "sintab10.h"
#include "fdebug.h"
#include "rxdebug.h"

/*-------------------------------------------------------------- Protos -----*/
static void  TxV23_Data(MODEMS *ax) ;
static void  TxV23_Ini(MODEMS *ax) ;
static void  RxV23_Ini(MODEMS *ax,unsigned char *fifo,int fifolen) ;
static void  RxV23_Data(MODEMS *ax,unsigned char *fifo,int fifolen);


/*=====================================================================*\
\*=====================================================================*/
void	V23init      ( V23 *v )
{
	memset( v, 0, sizeof( V23 ));
debug_S("V23init\n");
}

/*---------------------------------------------------------------------------*\
    asynchroner Empfang: Symboltimer wird mit Startbit gestartet
     input  < 0  :   2100 Hz
     input >= 0  :   1300 Hz
     return Zeichen falls eins da
	    -1 bei nix da
	    -2 bei training geschafft
\*---------------------------------------------------------------------------*/
int RxAsyncron(V23 *v,long RxCorr) {
    int erg;
    int BIT;
    erg = -1;

    BIT = (RxCorr < 0) ;
    switch(v->RxState) {
	case 0: if( !BIT && RxCorr > 10) v->count++;  /*----- min 3 Null bits !! -----*/
		else v->count=0;
		if(v->count > 20) {
		    v->RxState = 1;
		    erg = -2;
		    debug_S("V23:(State1)\n");
		    }
		break;
	case 1: /*----------------------------------- Warte auf Startbit -----*/
		if(BIT) {
		    v->count = -3;
		    v->RxState = 2;
		    /*----- TRACE1("State 2"); -----*/
		    v->RxBitCount=0;
		    }
		break;
	case 2: /*------------------------------------------- Bits holen -----*/
		v->count++;
		if(v->count >= 0) {
		    if((v->count * 3)%20 <= 2) {
			v->RxBitCount ++;
			if(BIT) v->RxByte = ((v->RxByte << 1) | 0) & 0x1ff;
			else	v->RxByte = ((v->RxByte << 1) | 1) & 0x1ff;
			if(v->RxBitCount > v->EffBits) {
			    v->RxState = 3;
			    v->RxBitCount = 0;
                if(v->EffBits == 9) v->RxByte>>=1;  /*--- Parity bei 8 bit wegschmeissen --*/ 
			    /*----- TRACE1("State3\n"); -----*/
			    }
			}
		    }
		break;
	case 3: /*---------------------------------------- Prfe Stopbit -----*/
	      v->count++;
	      if((v->count * 3)%20 == 0) {
		    v->count = 0;
		    if(BIT) {
			debug_S("Framing error Stopbitist keines -> State 2\n");
			v->RxState = 2;
			v->RxBitCount = 0;
			}
		    else {
			v->RxState = 1;
			erg = REVBYTE[v->RxByte & 0xff];
			}
		    }
	}
return erg;
}


/*---------------------------------------------------------------------------*\
	sende ein bit ( 106 oder 107 Datenpunkte bei 8 kHz)
\*---------------------------------------------------------------------------*/
static void sendbit(MODEMS *ax, V23 *v, int BIT) {
    int i;

    v->TxCount += 320;
    for (i=0; i< (v->TxCount / 3); i++) {
	MODEMdataENQ1(ax,(int)SinPCMtab800[v->TxPhi]);
	if(BIT) v->TxPhi += 45;
	else	v->TxPhi += 39;
	if(v->TxPhi >= 800) v->TxPhi -= 800;
	v->TxCount -= 3;
	}
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void  TxV23_Ini(MODEMS *ax) {
    int PcmOut;
    V23 *v = &ax->ms.v23;

    if( AQDataFILL( ax )  > nFIFOSIZE ) return ;

    while (AQDataFILL( ax )  < nFIFOSIZE)
	{
	switch(ax->txTRAINPHASE ) {
	    case 0: v->TxPhi = 0;	 /*----- sender init -----*/
		    v->TxCount = 0;
		    ax->txTRAINPHASE = 1;
	    case 1: PcmOut = 0xaa;	 /*---------------- Ruhe senden -----*/
		    MODEMdataENQ1(ax,PcmOut);
		    if(ax->rxTRAINPHASE) {
                ax->txTRAINPHASE = 2;
		        v->NTxStartbits = 15;
                }
            break;
	    case 2:			 /*---------------- 0en senden -----*/
            sendbit(ax,v,0);
            if(--v->NTxStartbits == 0) ax->TXFUNK = TxV23_Data;
		    break;
	    }
	}
}
/*---------------------------------------------------------------------------*\
	[3;10HType = TP: 
	vc= 0.100 KAnz= 32  
	r = 0.600 
	[4;10HFiltergrad = 31 
	[5;5H
\*---------------------------------------------------------------------------*/
static int koeff600[32] =   {
-  25, 30, 97, 144, 139, 63, -	75, - 235, - 349, - 342, - 161, 204,
  705, 1246, 1703, 1965, 1965, 1703, 1246, 705, 204, - 161, - 342, - 349,
- 235, -  75, 63, 139, 144, 97, 30, -  25 };

/*---------------------------------------------------------------------------*\
   IQ Detektor mit 1700 Hz Traeger und Rxfilter (800 Hz)
\*---------------------------------------------------------------------------*/
static int RxIQ600(V23 *r,int RxData) {
    long I,Q,oldI,oldQ,Imag;
    int i;

    /*---------------------------------------------------- Demodulator	-----*/
    memcpy(r->IQArray,r->IQArray+1,63*sizeof(long));
    r->IQArray[31]  =  ((long)RxData * (long)SinTab80[r->Sindex]) >> 10;
    r->IQArray[63]  =  ((long)RxData * (long)CosTab80[r->Sindex]) >> 10;
    r->Sindex += 17;
    if(r->Sindex >= 80l) r->Sindex -= 80l;
    /*---------------------------------------------------- Filter ----- -----*/
    oldI = r->RecI;
    oldQ = r->RecQ;
    Q = 0l;
    I = 0l;
    for(i=0; i<32; i++) {
	I += koeff600[i] * r->IQArray [32 -i];
	Q += koeff600[i] * r->IQArray [64 -i];
	}
    r->RecI = I / 8192;
    r->RecQ = Q / 8192;
    /*----------------------------------- drehwinkel pos oder negativ ?-----*/
    Imag =   r->RecI * oldQ - r->RecQ * oldI;

  return (int)(Imag >> 10);
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void  TxV23_Data(MODEMS *ax) {
int NumOnes;
    int di;
    V23 *v = &ax->ms.v23;

    if( AQDataFILL( ax )  > nFIFOSIZE ) return ;

    while(AQDataFILL( ax )  < nFIFOSIZE)
	{
	if(v->TxBitCount == 0) {
	    if ((di=MODEMdataDEQ1(ax))!= -1)  {
		v->TxBitCount = ax->DataBits + 3;
		/*----- TRACE2("gotkey(%d)",di); -----*/
/*--------------- Parity fix fuer 7 bit ----*/
if(ax->Parity) {
v->TxBitCount++;
NumOnes = 0;
if(ax->DataBits == 7)    di &= 0x7f;
else if (di & 128 )      NumOnes++; /* 8 bit */
if(di &1) NumOnes++;        
if(di &2) NumOnes++;        
if(di &4) NumOnes++;        
if(di &8) NumOnes++;        
if(di &16) NumOnes++;        
if(di &32) NumOnes++;        
if(di &64) NumOnes++;
if(ax->Parity == 1) NumOnes = (NumOnes &1)?0:1;  /*--------------- Parity even odd unklar (mb) -*/        
else if(!ax->Parity) NumOnes = 1;    /* zusätzliches stopbit --*/

di|= 1 << ax->DataBits;
} 
/*--------------- Parity fix fuer 7 bit ----*/
if(ax->Parity && ax->DataBits == 8) {
        v->TxBitBuffer = (((di ^ 0x1ff) & 0x1ff) << 1)| 0x1;
		v->TxBitBuffer &= 0x3ff;
}
else {
        v->TxBitBuffer = (((di ^ 0xff) & 0xff) << 1)| 0x1;
		v->TxBitBuffer &= 0x1ff;
}
		/*----- TRACE2(" BitBuff=%x\n",v->TxBitBuffer); -----*/
		}
	    else sendbit(ax,v,0);  /*----- stopbits wenn nix da -----*/
	    }
	else {
	    sendbit(ax,v,v->TxBitBuffer & 0x1);
	    /*----- TRACE2(" [%d] ",v->TxBitBuffer & 0x1); -----*/
	    v->TxBitBuffer >>= 1;
	    v->TxBitCount--;
	    }
	/*------------------------------------------------------------------*/
	}
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void  RxV23_Data(MODEMS *ax,unsigned char *fifo,int fifolen) {
    int i,erg;
    V23 *v = &ax->ms.v23;
    for(i=0;i<fifolen;i++) {
	erg = RxIQ600(v,revPCMtab[ fifo[i] ] );
	erg = RxAsyncron(v,erg);
if(ax->DataBits ==7) erg &= 0x7f;	
    if (erg >= 0) MODEMrxDataENQ1( ax, erg);
	ax->ModemTimer = 1000;
	}
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void  RxV23_Ini(MODEMS *ax,unsigned char *fifo,int fifolen) {
    int i,erg;
    V23 *v = &ax->ms.v23;
    for(i=0;i<fifolen;i++) {
	erg = RxIQ600(v,revPCMtab[ fifo[i] ] );
	erg = RxAsyncron(v,erg);
	if (erg == -2) {
	    MODEMestablish( ax, 1200,"V.23 1200");
	    ax->RXFUNK = RxV23_Data;
	    ax->rxTRAINPHASE = 1;
	    }
	}
}

/*=====================================================================*\
\*=====================================================================*/
void	SetModemV23( MODEMS *ax )
{
    V23 *v = &ax->ms.v23;
/*---------------------------------------------------------------------*/
	ax->txTRAINPHASE = 0;
	V23init(v);
	if(ax->Initiator) {
	    TRACE1(" SetV23initiator ");
	    ax->TXFUNK	     = TxV23_Ini;
	    ax->RXFUNK	     = RxV23_Ini;
	    ax->txTRAINPHASE = 0;
	    ax->rxTRAINPHASE = 0;
	    }
	else {
	    TRACE1(" SetV23answer not implemented ! ");
	    ax->TXFUNK	     = NULL;
	    ax->RXFUNK	     = NULL;
	    }
	ax->ModemTimer = 45000;
v->EffBits = ax->DataBits;
if(ax->Parity) v->EffBits += 1;
}

