/*---------------------------------------------------------------------\* 
file : v34.c.C   created by mb 
Do 16.03.2000 
\*---------------------------------------------------------------------*/ 

#ifdef RD_V34
#include <stdio.h>

#include "fdebug.h"
#include "modems.h"
#include "modemq.h"

#include "vxx_targ.h"
#include "v34_v8.h"


/*---------------------------------------------------------------------------*\
                    		     Bits_to_Line
\*---------------------------------------------------------------------------*/
static unsigned __fastcall Bits_To_Line(void *Id) {
    MODEMS *ax;
    unsigned Bits32;
	int di,BitsToFill;
    int mask,nBits;
    ax = (MODEMS *)Id;
/* xxx mb behelfsmaessige statusuebergabe */
//ax->txTRAINPHASE = 1;

#if 0
    /*       funktioniert und is langsam !!*/
    Bits32 = 0xffffffffu; /*----- xxx mb tx Daten von applikation holen-----*/

    if (ax->Connected) {
        if ((di=MODEMdataDEQ1(ax))!= -1)  {
TRACE2("---------------di=0x%x\n",di);
	        Bits32 = 0xfffff00fu | ((unsigned)di<<4);  /*----- rein damit -----*/
	        Bits32 &= 0xfffffff7u;  /*----- startbit -----*/
	        }
    }
    return Bits32; /*transmitted bit pattern bit0 first out*/
#endif

    BitsToFill = 32;
    /*------------------------------------------------------ flush buffer ---*/
    Bits32 = ax->InpBitBuffer << (32 - ax->InpBitCount);
    BitsToFill -= ax->InpBitCount;
    ax->InpBitCount = 0;
    /*-------------------------------------------------- was inner queue? ---*/
    if (ax->Connected) {
        nBits =     (ax->Parity) ? ax->DataBits + 2 : ax->DataBits + 1; /* nBits ohne stopbit */
        mask = (ax->DataBits==7) ? 0x7f : 0xff;
        while ((di=MODEMdataDEQ1(ax))!= -1)  {
            ax->InpBitBuffer =(((di&mask)<<1)|(1<<nBits++));   /* nBits ++ !! --*/
            ax->InpBitCount += nBits;
            if(BitsToFill >= (int)ax->InpBitCount) {
                Bits32 |= (ax->InpBitBuffer << (BitsToFill - ax->InpBitCount));
                BitsToFill -= nBits;
                ax->InpBitCount = 0; 
            }
            else {
                Bits32 |= (ax->InpBitBuffer >> (ax->InpBitCount - BitsToFill) );
                ax->InpBitCount -= BitsToFill;
                BitsToFill = 0;
            }                
            if(BitsToFill <= 0) break;
        }
    }
    /*-------------------------------------------------- Rest mit einsen ---*/
    if(BitsToFill) Bits32 |= (1<<BitsToFill)-1;
    if(BitsToFill==32) Bits32 = 0xffffffff;  /* geht mit msvc */
    return Bits32;
}/*Bits_To_Line*/


/*---------------------------------------------------------------------------*\
		                       Bits_From_Line
\*---------------------------------------------------------------------------*/
static void __fastcall Bits_From_Line(void *Id, unsigned Bits16) {
 int mask,nBits;
 MODEMS *ax;
 ax = (MODEMS *)Id;

/* xxx mb behelfsmaessige statusuebergabe */
/*--------- behelfsmaessiger Abbaucounter */
ax->ModemTimer = 10000;

    ax->outByte |= ((Bits16 & 0xffff) << ax->outBits);
    ax->outBits += 16;
    mask=0xff;
    mask = (ax->DataBits==7) ? 0x7f : 0xff;
    nBits =     (ax->Parity) ? ax->DataBits + 1 : ax->DataBits; // ohne stopbit

    while(ax->outBits > 10) {
	 if((ax->outByte & 1)==0) {
		MODEMrxDataENQ1( ax,  (ax->outByte >> 1)&mask);
		ax->outBits -=  nBits;                             /*---- alle ----*/ 
		ax->outByte >>= nBits;    /* kein test der parität */
		}	
	 ax->outByte >>= 1;
	 ax->outBits--;
	}


}/*Bits_From_Line*/



/*=====================================================================*\
                         
\*=====================================================================*/
static void  retcodeSwitch(MODEMS *ax,  v34_v8_Status s)  {

  switch (s) {
        case v8_AA:
        case v8_no_answer:
        case v8_give_v32:
                ax->MaxBaudRate = _BAUD_T14400;
                SetModemV32(ax,0);
                break;
        case v8_give_v22:   
                ax->MaxBaudRate = _BAUD_Q2400;
                SetModemV22bis(ax);
                break;
        case v8_give_v23:       
                ax->MaxBaudRate = _BAUD_Q1200;
                SetModemV23(ax);
                break;
        case v8_give_v21:   
        case v8_give_v17:        
        case v8_give_v29:        
        case v8_give_v27:        
        case v34_cleardown:
                TRACE1("Modemfinishnocarrier wegen v21, v17,v29,v27 oder v34cleardown");
                MODEMfinishNoCarrier(ax);
                break;
    }
    ax->SetNextModem = 0;
}

/*=====================================================================*\
                         retcode analysis
\*=====================================================================*/
static void retcode(MODEMS *ax, int rc)  {

  v34_v8_Status s;
  s= (ax->txTRAINPHASE^rc)&0xff;
  //s= (v34_v8_Status)(rc&0xff);
  /*simplified connection status support*/
  if(s) 
  {
    s= rc&0xff;
    switch (s) {
        case v8_AA:
        case v8_no_answer:
        case v8_give_v32:
                TRACE1(" V8 ---------> V32bis");
                ax->SetNextModem = v8_give_v32;
                break;
        case v8_give_v22:   
                TRACE1(" V8 ---------> V22");
                ax->SetNextModem = v8_give_v22;
                break;
        case v8_give_v23:       
                TRACE1(" V8 ---------> V23");
                ax->SetNextModem = v8_give_v23;
                break;
        case v8_give_v21:   
        case v8_give_v17:        
        case v8_give_v29:        
        case v8_give_v27:        
        case v34_cleardown:
                ax->SetNextModem = v34_cleardown;
                TRACE1("Modemfinishnocarrier wegen v21, v17,v29,v27 oder v34cleardown");
                break;
        case v34_connection:  /*v34 in data exchange mode*/
                if ((rc&v34_Rx_Active)&&(rc&v34_Tx_Active)) {
                    if(!ax->Connected) {
                        int TxBitRate,RxBitRate,Rtr,Aux;
                        v34_v8_ConnectionInfo(&ax->ms.v34fdx,
                                      &TxBitRate,
                                      &RxBitRate,
                                      &Rtr,
                                      &Aux);
#ifdef FDEBUG
                        CA_PRINTF("Connection Info Rxbit %d  txbit %d rtd %d\n",RxBitRate,TxBitRate,Rtr);
#endif                                              
                        if(RxBitRate > TxBitRate)  MODEMestablish		( ax,RxBitRate, "V34" ); 
                        else                       MODEMestablish		( ax,TxBitRate, "V34" ); 
                        ax->Connected = 1;  
                        TRACE1("######################### V34 connected in retcod");
                    }
                }
                break;

      }
  }
ax->txTRAINPHASE = rc;
} /*retcode*/



/*=====================================================================*\
\*=====================================================================*/
static void DuplexRXTX(MODEMS *ax,unsigned char *FIFO,int count) {
    unsigned char txbuf[2*RD_MAX_FIFO_SIZE];
    int txfilled,rxProcessed,tc,Free,ind,Length;
    unsigned char repeat = 0;

    /*------------------------------------ Modulator ----------------*/
    Free = count;
    ind = 0;
    do {
        tc = v34_v8_Modulate(&ax->ms.v34fdx,
                    &txbuf[ind],
                    Free,
                    &txfilled
                    );
        Free-= txfilled;
if(AQDataFILL( ax ) < (QUEUESIZE -1 - txfilled)) MODEMdataENQ( ax, &txbuf[ind], txfilled);  
else  debug_S("############################################ AnalogQueue voll#########");
   /*--------- notbremse, falls YURI nix mehr liefert ---*/
        if(repeat++ > 4) { debug_S("repeattttt"); repeat = 0xaa; MODEMdataENQ( ax, &repeat, 1);}

        ind += txfilled;
        if(tc) retcode(ax,tc);
    } while (Free > 0);


//if(AQDataFILL( ax ) < count) TRACE2("#### TxFill=%d ",AQDataFILL( ax ));
//if(AQDataFILL( ax ) > 4*count) TRACE2("############################################ TxFill=%d zu groß #########",AQDataFILL( ax ));

    /*------------------------------------ Demodulator --------------*/
    ind = 0;
    Length = rxProcessed =count;
    do {
        tc= v34_v8_Demodulate(&ax->ms.v34fdx,&FIFO[ind],Length,&rxProcessed);
        ind    += rxProcessed;
        Length -= rxProcessed;
if(ind > count) {TRACE1("######################################ind >count###############################"); break;}
        if(tc) retcode(ax,tc);
    } while (Length>0);


    if(rxProcessed != count) 
    {   TRACE2("txfilled=%d != count",txfilled);
    }

    if(ax->SetNextModem)  retcodeSwitch(ax,ax->SetNextModem);    
}

/*=====================================================================*\
\*=====================================================================*/
static void V8RX_START(MODEMS *ax,unsigned char *FIFO,int count) {
unsigned char txbuf[RD_MAX_FIFO_SIZE],sig = 0xaa;
int txfilled;
  while(AQDataFILL( ax ) < count )
  {    
	    MODEMdataENQ( ax, &sig, 1);   /* einzelne Nullen */
  }

  while(AQDataFILL( ax ) < (3*count) )
  {
debug_S("Extra Modulate");
  v34_v8_Modulate(&ax->ms.v34fdx,
                    txbuf,
                    count,
                    &txfilled
                    );
  MODEMdataENQ( ax, txbuf, txfilled);  
  
  if(txfilled != count) 
  {   TRACE2("##################################txfilled=%d != count",txfilled);
  }
  }
  ax->RXFUNK = DuplexRXTX;
  ax->TXFUNK = NULL;
  TRACE1("--->V8RXStart synced \n");
  DuplexRXTX(ax,FIFO,count);
}
/*=====================================================================*\
\*=====================================================================*/
static void V8TX_START(MODEMS *ax) {
  unsigned char sig=0xaa;
  ax->RXFUNK = V8RX_START;
  TRACE1(" V8TXStart  RXFUNK gesetzt\n");

  while(AQDataFILL( ax ) < (nFIFOSIZE) )
  {    
	    MODEMdataENQ( ax, &sig, 1);   /* einzelne Nullen */
  }
}

/*=====================================================================*\
\*=====================================================================*/
void	SetModemV34          ( MODEMS *ax ) {
    int v34_v8mode=0;
    
    int bitrate = ax->MaxBaudRate;
	TRACE4(" SetModem__V34() bKanal %d Initiator %d Fifolen %d\n",ax->bKanal,ax->Initiator,nFIFOSIZE);
  
    if(ax->Initiator) v34_v8mode |= v34_v8_mode_calling;

//v34_v8mode |= v34_v8_mode_recipient;   /* fax hdx answer */
//v34_v8mode |= v34_v8_mode_source;      /* fax hdx calling */
//v34_v8mode |= v34_v8_control_2400;     /* fax hdx control channel 2400 bps */
//v34_v8mode |= v34_v8_v90a;             /* v90 analog testpurpose */
//v34_v8mode |= v34_v8_mode_LAPM;           /* LAPM via V.8 */
//v34_v8mode |= v34_v8_mode_AuxChannel;     /* AuxChan ! hdx uses Aux ! */
//bitrate = 56000;    
    /*------------------------------------------------------ V34 init -----*/
    if(v34_v8_Init(&ax->ms.v34fdx, sizeof(v34_v8_Descr),
	      (void *)ax,		    /*----- Upper Id -----*/
	      ax->bKanal,		    /*----- Trace ID -----*/
          v34_v8mode,
	      bitrate,			    /*----- bitrate > 33600 --> V.90 -----*/
	      16,			    /*----- dBm -----*/
	      32,               /* dBm2 used by V.90 ---*/
          1))			    /*----- A-Mue Law -----*/
    {
        TRACE1("init v34 ging schief  ----> v32\n");
        ax->MaxBaudRate = _BAUD_T14400;
        SetModemV32(ax,1);
        return;
    }
    
    SetUserToLineStream(&ax->ms.v34fdx,Bits_To_Line);
    SetLineToUserStream(&ax->ms.v34fdx,Bits_From_Line);

	ax->TXFUNK	     = V8TX_START;
    ax->RXFUNK	     = NULL;
    ax->txTRAINPHASE = 0;
	ax->ModemTimer = 45000;

}
/*=====================================================================*\
\*=====================================================================*/
void	SetModemTxRetrainV34 ( MODEMS *ax ){
    TRACE1("PENG!!\nPENG!!\nPENG!!\nPENG!!\nPENG!!\nPENG!!\nPENG!!\nPENG!!\n");
}
#endif
