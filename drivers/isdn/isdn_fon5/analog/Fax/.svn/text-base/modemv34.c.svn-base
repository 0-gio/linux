/*---------------------------------------------------------------------------*\
 *                                                                           *
 *    Modul:        modemv34.c	duplex modeminterface fax                    *
 *                                                                           *   
 *                  Implementierung der Callbacks aus den duplex Modems      *
 *                  T30 Daten, Fax daten getrennt                            *
 *                                                                           *
 *    Flags:  ForceCtrDwn=1         baut CtrChannel ab  (Calling)            *
 *            CtrCleardownRequest   zeigt 40 Ones an (Called)                *
 *                                                                           *
 *   HighSpeed: wird abgebaut, wenn TxQueue empty                            *
 *                                                                           *
 *                                                                           *
 *    Created    :  01.01.1999  by -mb-                                      *
 *    last Change:  01.01.1999  by -mb-                                      *
 *                                                                           *
\*---------------------------------------------------------------------------*/
#include <string.h>
#include <stdio.h>

#ifdef RD_V34
#include "modutil.h"
//#include "..\metav34\vxx_code.h"
#include "faxcapi.h"
#include "modem.h"
#include "modkerne.h"
#include "sff.h"
#include "fdebug.h"
#include "hdlc.h"


#include "faxcapi.h"

#include "Yurihdx.h"
#include "v34_v8.h"


#ifdef FDEBUG
#define hexdig(_x_) ( (((_x_) & 15)>9) ? (((_x_)&15)+'A' - 10) : (((_x_)&15)+'0') )
  static char Buf[4*RD_MAX_FIFO_SIZE + 16];
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void mbOutDebugRx(unsigned char *aux,int len ) {
  int i,k,l;
    for(l=0;l<(len>>4);l++) 
    {   
        memcpy(Buf,"!!rxDaten!!:",12); i = 12;
        Buf[i++] = ' ';
        Buf[i++] = hexdig(16>>12);    
        Buf[i++] = hexdig(16>>8);    
        Buf[i++] = hexdig(16>>4);    
        Buf[i++] = hexdig(16);    
        for(k=0;k<16;k++) 
        {   Buf[i++] = ' ';
            Buf[i++] = (char)hexdig(*aux>>4);    
            Buf[i++] = (char)hexdig(*aux);
            aux++;    
        }
    Buf[i++] = 13;  
    Buf[i++] = 10;  
    Buf[i++] = 0;  
    debug_S(Buf);   
}
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void mbOutDebugTx(unsigned char *aux,int len ) {
  int i,k,l;
    for(l=0;l<(len>>4);l++) 
    {   
        memcpy(Buf,"!!txDaten!!:",12); i = 12;
        Buf[i++] = ' ';
        Buf[i++] = hexdig(16>>12);    
        Buf[i++] = hexdig(16>>8);    
        Buf[i++] = hexdig(16>>4);    
        Buf[i++] = hexdig(16);    
        for(k=0;k<16;k++) 
        {   Buf[i++] = ' ';
            Buf[i++] = (char)hexdig(*aux>>4);    
            Buf[i++] = (char)hexdig(*aux);
            aux++;    
        }
    Buf[i++] = 13;  
    Buf[i++] = 10;  
    Buf[i++] = 0;  
    debug_S(Buf);   
    }
}

#endif

/*---------------------------------------------------------------------------*\
T30:: T30 Bytes --> Bitstream  
return: bits, anzbits wird gefüllt, maximal 3 bytes + stuffing = 24+stuffbits bits
\*---------------------------------------------------------------------------*/
static unsigned holT30Bits(RXV34CTR *v,int *anzbits,int bKanal) {
int i,k,bit;
unsigned ret;
int nbytes ;
int outBYTE;

    ret =0; bit=0;i=0;    
    nbytes = 0;
    switch(v->phase) {
        /*-------------------------- init ----*/
	case 0:
	        v->MinFlags = 31;
	case 1:
            ret = 0x7e;
            *anzbits = 8;
	        v->phase =2;
	        v->iCRC = 0xffff;
            break;   
        /*-------------------------- flags senden, daten sammeln ----*/
	case 2:
            if( txDataFILL( bKanal ) >= 2 ) {
                    v->lastcmd = ( txDataDEQ1( bKanal ) == CONTROL1 );
		            v->len	   = txDataDEQ1( bKanal );
                    v->cmdbuf[0] = ADDRESS;
                    v->cmdbuf[1] =  ( v->lastcmd ? CONTROL1 : CONTROL0 );

		            CRCupdate	    ( v->cmdbuf[0], &v->iCRC );
		            CRCupdate	    ( v->cmdbuf[1], &v->iCRC );
                    TRACE2("T30 neues kommando: cmdlen =%d\n",v->len);
		            v->phase = 3;
		    }
            ret = 0x7e;
            *anzbits = 8;
            break;   
        /*-------------------------- message ende? ----*/
	case 3:
        ret = 0x7e;
	    *anzbits = 8;
	    if(v->MinFlags) { v->MinFlags--; break; }
            if( txDataFILL( bKanal ) >= (v->len) ) {
		        v->phase = 4;
                v->COUNT1=0;
                nbytes = 2;  
                }
        break;
	/*-------------------------- bytes senden mit stuffing	---*/
	case 4:
	   if(v->len-- > 0) {
            nbytes = 1;
            v->cmdbuf[0] = txDataDEQ1(bKanal); 
		    CRCupdate	( v->cmdbuf[0], &v->iCRC );
            }
        else {
		    nbytes = 2; /*-------------- CRC senden ----------*/
		    v->cmdbuf[0] = ~(v->iCRC>>8);
		    v->cmdbuf[1] = ~(v->iCRC&0xff);
		    v->phase   = v->lastcmd ? 5 : 1;
            if(v->lastcmd) {
                    if(!T30pars[bKanal]->DCNsended) { 
                        TXBusy(bKanal) = 0;
                        TRACE1("modemv34.c: TxBusy=0\n");
                    }
                }
		    TRACE2("CRC auf Ltg --> phase %d\n",v->phase);
            }
        break;
	/*--------------------------------------------- flags danach ---*/
	case 5:
            ret = 0x7e;
            if(TXBusy(bKanal)) {
                v->phase = 1;
                TRACE1("Txbusy ist 1 --> phase 1\n");
                }
if(v->finishDCN) {
if(!T30pars[bKanal]->ms.rxtxV34.ForceCtrDown) {
T30pars[bKanal]->ms.rxtxV34.ForceCtrDown =1;
TRACE1("finishDCN gesetzt, daher forcectrdown phase --> 6");
}
v->phase = 6; /* hier bleiben forcectr down*/
TXBusy(bKanal) = 0;
}
            *anzbits = 8;
            v->MinFlags = 5;
            break;
	/*--------------------------------------------- flags unendlich ---*/
    case 6:
            ret = 0x7e;
            break;
	/*------------------------------------------------- default ---*/
    default: TRACE1("holT30bits() ERROR!!!!!\n");
            break;
	 }
	/*---------------------------------------- stuff die bits ! ---*/
    if(nbytes) {
        ret=0; *anzbits=0;
        for(k=0;k<nbytes;k++) {
            outBYTE = v->cmdbuf[k];
            i=8;
            while(i) {
                i--;
		        bit = (outBYTE&(1<<i));
                if(bit) {
                    ret |= (1<< (*anzbits));
                    if( ++v->COUNT1 == 5 ) {
                        v->COUNT1 = 0;
			            *anzbits = *anzbits +1;
                        }
                    }
                else v->COUNT1 = 0;
                *anzbits = *anzbits +1;
                }
            }
        }
    return ret;
}
/*---------------------------------------------------------------------------*\
                      Data: Bits_From_Line
\*---------------------------------------------------------------------------*/
static void  __fastcall ReceivedData (void *Upper_Id, unsigned Bits8) {
YuriV34Chan YY = (YuriV34Chan) Upper_Id;
T30PARAMS *tp;
CSFF *pr;

tp = T30pars[YY->bKanal];
pr = &tp->ms.rxtxV34.sff;

    Bits8=REVBYTE[Bits8];
    if(tp->dataV34mode == RX_HALF_DUPLEX) {
        tp->generateSFF( tp, pr, 0x80, (int) Bits8 ); 
        }
//else TRACE2("weg mit 0x%x",Bits8);

}/*Bits_From_Line*/

/*---------------------------------------------------------------------------*\
                      Daten : Bits_To_Line
\*---------------------------------------------------------------------------*/
static unsigned __fastcall DataToTransmit (void *Upper_Id) {
 YuriV34Chan YY = (YuriV34Chan) Upper_Id;
 int Bits8=0x7e;
 T30PARAMS *tp;
    tp = T30pars[YY->bKanal];
    if(tp->dataV34mode == TX_HALF_DUPLEX) {
	    Bits8 = txDataDEQ1( YY->bKanal );
        if(Bits8>=0) return REVBYTE[Bits8];
        else {
#if 0			
	if( tp->phase < 5 ) { debug_C('.' ); return 0x7e; }/* Innerhalb der FaxÜbertragung akoakokaokaok*/
#endif
  debug_S("--------------------------------------- nix mehr in der txqueue TXBusy=0");
            TXBusy(YY->bKanal)=0;
            return 0xffffffff;
        }
    }
return Bits8; /* flags */
}
/*---------------------------------------------------------------------------*\
                      T30: Bits_From_Line
\*---------------------------------------------------------------------------*/
static void  __fastcall T30_ReceivedData (void *Upper_Id, unsigned Bits8) {
YuriV34Chan YY = (YuriV34Chan) Upper_Id;
int i;
    
   T30PARAMS *tp;
   tp = T30pars[YY->bKanal];
    /*------------- count consec ones --> control channel zumachen ----*/
    if(!tp->ms.rxtxV34.ControlChannnelMaster) {
    if(Bits8 == 0xff) {
        tp->ms.rxtxV34.CountConsecOnes+=8;
        if(tp->ms.rxtxV34.CountConsecOnes>33) {
            if(!tp->ms.rxtxV34.CtrCleardownRequest) {
                debug_S("ControlChannel cleardown request detected --> Rx Daten !!\n");
                tp->ms.rxtxV34.CtrCleardownRequest=1;
            }
        }
    }
    else             tp->ms.rxtxV34.CountConsecOnes=0;
}
    if(tp->ctrV34mode == RX_HALF_DUPLEX) {
        for(i=0;i<8;i++) {rxHDLCV34( tp, Bits8&0x1 ); Bits8>>=1;}
        }
}/*Bits_From_Line*/

/*---------------------------------------------------------------------------*\
              T30: Bits_To_Line :: immer 8 bit zurueck !!!
\*---------------------------------------------------------------------------*/
static unsigned __fastcall T30_DataToTransmit (void *Upper_Id) {
YuriV34Chan YY = (YuriV34Chan) Upper_Id;
unsigned erg;
int i=0;
unsigned bits=0;
T30PARAMS *tp;
RXV34CTR *v;
    tp = T30pars[YY->bKanal];
    v  = &tp->ctr;
 
    erg = (v->LastBits & ((1<<v->nBits)-1));
    if(v->nBits<8) {
        if(tp->ctrV34mode == TX_HALF_DUPLEX) {     /*nur wenns passt */
            bits = holT30Bits(v,&i,YY->bKanal);
        }
        else {
            bits = 0x7e; i=8;}                /* sonst flags */
            erg |= (bits << v->nBits);
            v->nBits+=i;
        }
   v->nBits -= 8;
   v->LastBits = erg >> 8;

   /*------------------------------ Force ctr down -->40 ones -----------------*/ 
   /*------------------------------ 4flags, min 40 Ones, wait bis Rxctr==0 ----*/ 
   if (tp->ms.rxtxV34.ForceCtrDown) {
        if(tp->ms.rxtxV34.ForceCtrDown++<4) return (erg&0xff);
        if((tp->ms.rxtxV34.CountConsecOnes+=8) < 40) return 0xff;  
        if(tp->ms.rxtxV34.RxCtrActive) return 0xff;
        TRACE1("Force Ctrdwn finish !!!\n");   
        tp->ms.rxtxV34.ForceCtrDown = 0;        
        /*---------- Sonderbehandlung DCN ----*/
        if(tp->DCNsended) TXBusy(YY->bKanal) = 0; 
            return 0xffffffff;
   } 
   
   /*------------------------------ Cleardwnrequest (other side)  ----*/ 
   if(tp->ms.rxtxV34.CtrCleardownRequest) {
        tp->ms.rxtxV34.CtrCleardownRequest = 0;
        return 0xffffffff;
   }
   else  return (erg&0xff);
}


/*--------------------------------------------------------------------------*/
/*--------------------------------------------------------------------------*/
static void __stdcall v34faxConnectionInfo(void * context, int *BitRate) {
  YuriV34Chan v = (YuriV34Chan) context;
  int tmp,tmp1,tmp2; /* dummy nur fuer fdx */
  tmp=122;
  *BitRate= 123;  /*default (v8) values*/
  v34_v8_ConnectionInfo((void *)v->Reserved,BitRate,&tmp,&tmp1,&tmp2);  

  TRACE3("Connection Info: %d %d\n",*BitRate,tmp);
}/*v34_v8_ConnectionInfo*/


/*---------------------------------------------------------------------------*\
                Statusauswertung YURI Modem
\*---------------------------------------------------------------------------*/
static void retcode(int bKanal,int rc) {
int sc,s,on,off;
int BitRate;
  /*---------------------------------------- Status changed ???? -------*/  
  sc= (T30pars[bKanal]->ms.rxtxV34.v34v8_Status ^ rc)&0xff;
  if (sc) { /*status has changed*/
  TRACE2("retcode =%d\n",rc);
    s= (v34_v8_Status)(rc&0xff);
    TRACE2("yuri status change to s= %d\n",s);

    /*simplified connection status support*/
    switch (s) {
    case v8_in_progress:  /*v8 works*/
        TRACE1("YURI: V8 in progress\n");  
        break;
    case v34_handshaking: /*v34 handshaking in progress*/
    case v34h_handshaking:
      TRACE1("YURI: V34h_handshaking\n");  
T30pars[bKanal]->useV34	=1;
      break;
    case v34_connection:  /*v34 in data exchange mode*/
    case v34h_connection:
ModemStatus[bKanal].V8_BUSY = 0;
      TRACE1("YURI: V34h_connection linetraining successfull\n"); 
v34faxConnectionInfo(&T30pars[bKanal]->ms.rxtxV34, &BitRate);
NCPDsetBaudRate(bKanal, BitRate);
      break;
    case v34_cleardown:   /*v34 or v8 detects cleardown situation*/
ModemStatus[bKanal].V8_BUSY = 0;
      TRACE1("YURI: cleardown\n");  
      break;
    default: /*v8 or v34 not supported*/
ModemStatus[bKanal].V8_BUSY = 0;
      TRACE1("YURI: v8 v34 not supported\n");  
      break;
    }/*switch*/
  }/*if*/

  /*------------------------ flags auswerten ----------------------------------*/
  sc  = (T30pars[bKanal]->ms.rxtxV34.v34v8_Status^rc)&0xffffff00; /*changed flags*/
  on  = (sc&rc&0xffffff00) ;
  off = (sc&(~rc)&0xffffff00);

  if(on) {  
    TRACE2("YURI: flags ON:  %x\n",on );
    if (on&v34_Tx_Active) {
            TRACE1("YURI: v34hdx Tx activ\n");
T30pars[bKanal]->ms.rxtxV34.CtrCleardownRequest=0;
            ModemStatus[bKanal].CONTROL_CHANNEL_READY = 0;
            v34faxConnectionInfo(&T30pars[bKanal]->ms.rxtxV34, &BitRate);
			NCPDsetBaudRate(bKanal, BitRate);
    }
    if (on&v34_Rx_Active) { 
T30pars[bKanal]->ms.rxtxV34.CtrCleardownRequest=0;
            TRACE1("YURI: v34hdx Rx activ\n");
            ModemStatus[bKanal].CONTROL_CHANNEL_READY = 0;
            v34faxConnectionInfo(&T30pars[bKanal]->ms.rxtxV34, &BitRate);
            NCPDsetBaudRate(bKanal, BitRate);
    }
    if (on&v34_Ctx_Active) { 
            TRACE1("YURI: Controlchannel Tx activ\n");
            ModemStatus[bKanal].CONTROL_CHANNEL_READY = 1;
			T30pars[bKanal]->dochKeinFax = 1;
    }
    if (on&v34_Crx_Active) {
            ModemStatus[bKanal].CONTROL_CHANNEL_READY = 1;
            TRACE1("YURI: Controlchannel rx activ\n");
            T30pars[bKanal]->ms.rxtxV34.RxCtrActive = 1;
			T30pars[bKanal]->dochKeinFax = 1;
            ModemStatus[bKanal].V8_BUSY = 0;

    }
  /*if (on&v8_LAPM_Negotiated) sc|= 0x04;*/
  /* if (on&v8_CI_ANSam)    sc|= 0x20; */
  /*if (on&v8_Flags)       sc|= 0x40; */
  }  
  if(off) { 
    TRACE2("YURI: flags OFF:  %x\n",off );
    if (off&v34_Tx_Active) {
            TRACE1("YURI: v34hdx Tx inactiv\n");
            ModemStatus[bKanal].CONTROL_CHANNEL_READY = 1;
    }
    if (off&v34_Rx_Active) {
            ModemStatus[bKanal].CONTROL_CHANNEL_READY = 1;
            TRACE1("YURI: v34hdx Rx inactiv\n");
    }
    if (off&v34_Ctx_Active) { 
            TRACE1("YURI: Controlchannel Tx inactiv\n");
            ModemStatus[bKanal].CONTROL_CHANNEL_READY = 0;
    }
    if (off&v34_Crx_Active) {
            ModemStatus[bKanal].CONTROL_CHANNEL_READY = 0;
            T30pars[bKanal]->ms.rxtxV34.RxCtrActive = 0;
            TRACE1("YURI: Controlchannel Rx inactiv\n");
    }
/*  if (off&v8_CI_ANSam)    sc|= 0x20; */
/*  if (off&v8_Flags)       sc|= 0x40; */
/*  if (off&v8_LAPM_Negotiated) sc|= 0x04; */
  }  

  T30pars[bKanal]->ms.rxtxV34.v34v8_Status = rc;
}

//void     mbOutDebugRx(unsigned char * FIFO ,int count); 

/*=====================================================================*\
\*=====================================================================*/
static void DuplexRXTX(int bKanal,unsigned char *FIFO,int count) {
    unsigned char txbuf[RD_MAX_FIFO_SIZE];
    int txfilled,rxProcessed,tc,Free,ind,Length;

#ifdef FDEBUG_AKOAKOAKOAKO
T30pars[bKanal]->ms.rxtxV34.QueueBalanceCnt ++;
if((T30pars[bKanal]->ms.rxtxV34.QueueBalanceCnt > 3)||(T30pars[bKanal]->ms.rxtxV34.QueueBalanceCnt < 1))
        TRACE2("balanceCnt=%d",T30pars[bKanal]->ms.rxtxV34.QueueBalanceCnt);

#endif
//    mbOutDebugRx( FIFO ,count); 
    /*------------------------------------ Modulator ----------------*/
    Free = count;
    ind = 0;
    do {
        tc = v34_v8_Modulate( (void *)T30pars[bKanal]->ms.rxtxV34.Reserved,//&ax->ms.v34fdx,
                    &txbuf[ind],
                    Free,
                    &txfilled
                    );
        Free-= txfilled;
        if(txAnalFill(bKanal) < (QUEUESIZE-1-txfilled)) {
            txAnalENQ(bKanal,&txbuf[ind],txfilled);
        }
        else debug_S("#################################### AnalogQueue voll !!!!!!! ###");
        ind += txfilled;
        if(tc) retcode(bKanal,tc);
    } while (Free > 0);

    /*------------------------------------ Demodulator --------------*/
    ind = 0;
    Length = rxProcessed =count;
    do {
        tc= v34_v8_Demodulate( (void *)T30pars[bKanal]->ms.rxtxV34.Reserved /*&ax->ms.v34fdx*/,&FIFO[ind],Length,&rxProcessed);
        ind    += rxProcessed;
        Length -= rxProcessed;
if(ind > count) {TRACE1("######################################ind >count###############################\n"); break;}
        if(tc) retcode(bKanal,tc);
    } while (Length>0);



    if(rxProcessed != count) 
    {   TRACE2("txfilled=%d != count\n",txfilled);
    }
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static int TxTestQueue(int bKanal) {
#ifdef FDEBUG
T30pars[bKanal]->ms.rxtxV34.QueueBalanceCnt --;
#endif

    if(txAnalFill(bKanal) < nFIFOSIZE) debug_S("############################## AnalogQueue leer ###");
    return 1;
}
/*=====================================================================*\
\*=====================================================================*/
static void V8RX_START(int bKanal,unsigned char *FIFO,int count) {
unsigned char txbuf[RD_MAX_FIFO_SIZE],sig = 0xaa;
int txfilled;
#ifdef FDEBUG
T30pars[bKanal]->ms.rxtxV34.QueueBalanceCnt = 1;
#endif
    while(txAnalFill(bKanal) < (count>>1) )
    {    
        txAnalENQ(bKanal,&sig,1);
    }
    
    while(txAnalFill(bKanal) < (2*count) ) 
    {
TRACE1("Modulate v34v8\n");
        v34_v8_Modulate((void *) T30pars[bKanal]->ms.rxtxV34.Reserved,//&ax->ms.v34fdx,
                    txbuf,
                    count,
                    &txfilled
                    );
        txAnalENQ(bKanal,txbuf,txfilled);
  
        if(txfilled != count) 
        {   TRACE2("##################################txfilled=%d != count\n",txfilled);
        }
    }

    RX_FUNK[bKanal] = DuplexRXTX;
    TX_FUNK[bKanal] = TxTestQueue;
    TRACE1("--->V8RXStart synced \n");
    DuplexRXTX(bKanal,FIFO,count);
}


/*=====================================================================*\
\*=====================================================================*/
static int V8TX_START(int bKanal) {
    RX_FUNK[bKanal] = V8RX_START;
    TRACE1(" V8TXStart  RXFUNK gesetzt\n");
    while( txAnalFill(bKanal) < (nFIFOSIZE*2)) {    
        txAnalENQ(bKanal,RUHE_FIFO,32);
    }
    return 1;
}



/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void  __stdcall V34hdx_Init        (void *MyVars,
                         int bKanal,
                         int Calling,
                         int poll   
                         ) {
  int v34_v8mode = 0;
  int bitrate = 33600;
    YuriV34Chan v = (YuriV34Chan) MyVars;

//    TRACE2("\nNullen von %d bytes",sizeof(YuriV34Descr));  
//    TRACE2(" ab Adresse 0x%x\n",(int)v);
   
    memset(v,0,sizeof(YuriV34Descr));

    v->bKanal = bKanal;
    v->MilliSec = 0;
    v->Calling = (Calling) ? 1 : 0;
    v34_v8mode |= v34_v8_mode_AuxChannel;     /* AuxChan ! hdx uses Aux ! */
    /*-----------------------------------------------------------------------------------*/
    /*-----------------------------------------------------------------------------------*/
    if(Calling) {                 /*-------------------- Initiator ----*/
        v34_v8mode |= v34_v8_mode_calling;
        if(poll) {
            v->ControlChannnelMaster = 0;
            v34_v8mode |= v34_v8_mode_recipient;   /* fax hdx answer */
        }
        else  {                      
            v->ControlChannnelMaster = 1;
            v34_v8mode |= v34_v8_mode_source;      /* fax hdx calling */
        }
    }  
    else {                                      /*-------------------- Answer ! ----*/
        TRACE1("Fax recipient\n");
        v34_v8mode |= v34_v8_mode_recipient;   /* fax hdx answer */
        if(poll) {
            TRACE1("oder Fax source\n");
            //v->ControlChannnelMaster = 1;  xxxxx mb spaeter nach V.8 machen !!!!
            v34_v8mode |= v34_v8_mode_source;      /* fax hdx calling */
        }

    }

  
    /*------------------------------------------------------ V34 init -----*/
bitrate = 33600;

    if(v34_v8_Init((void *) v->Reserved,RD_ReservedForV34,//&ax->ms.v34fdx,
          (void *) v,           /* upper ID */
	      v->bKanal,		    /*----- Trace ID -----*/
          v34_v8mode,
	      bitrate,			    /*----- bitrate > 33600 --> V.90 -----*/
	      13,			    /*----- dBm -----*/
	      6,               /* dBm2 used by V.90 ---*/
          1))
    {
TRACE1("not enough space malloced"); // xxxxxxxxxxxxxxx mb
    }

    SetLineToUserStream ((void *) v->Reserved, ReceivedData);
    SetUserToLineStream ((void *) v->Reserved, DataToTransmit);
    SetAuxToUserStream  ((void *) v->Reserved, T30_ReceivedData); /*set receiving aux stream*/
    SetUserToAuxStream  ((void *) v->Reserved, T30_DataToTransmit);

//debug_S("\nende v34hdxinit\n");
}


/*=====================================================================*\
\*=====================================================================*/
void SetModemV8		( int bKanal, int receiver, int v34, int v17, int v29, int v27ter,int poll)
{
    int calling;
    T30PARAMS  *tp = T30pars[bKanal];
    RXV34CTR   *v;
    v = &tp->ctr;
//poll=1;
    TRACE3("--->SetModemV8 () fifosize %d  poll=%d\n",nFIFOSIZE,poll);
    calling = (receiver) ? 0 : 1;

    /*-------------------------------- control channnel initialisierung -----*/
    memset(v,0,sizeof(RXV34CTR));
    tp->ctrV34mode = 0;

    /*------------------------------ high speed channel initialisierung -----*/
    //memset ((void *)&T30pars[bKanal]->ms.rxtxV34,0,sizeof(YuriV34Descr));

    V34hdx_Init        ( (void *)&T30pars[bKanal]->ms.rxtxV34,
                            bKanal,  /* bkanal */
                            calling, /* Calling */
                            poll
                            );
    TX_FUNK[bKanal] = V8TX_START;
    RX_FUNK[bKanal] = NULL;
	V8_BUSY( bKanal ) = 1;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void __stdcall    v34initHighSpeed(int bKanal,int mode) {
    T30PARAMS  *tp = T30pars[bKanal];
    TRACE1("rxv34inithigspeed() !!");
	
	tp->ctrV34mode  = 0;
    tp->dataV34mode = mode;
    if(mode == RX_HALF_DUPLEX) {
        InitializeECMparams	( T30pars[bKanal] );
        SFFinitLine( T30pars[bKanal], &T30pars[bKanal]->ms.rxtxV34.sff, 1 );
    }
    else if(mode == TX_HALF_DUPLEX) {
        tp->ms.rxtxV34.ForceCtrDown= 1;
        tp->ms.rxtxV34.CountConsecOnes=0;
        TXBusy(tp->bKanal) = 1;
        debug_S("Force Control Down (40 ones) TxBusy=1\n");
    }
    else if(mode == TX_HALF_DUPLEX_TCF) {
        debug_S("nix machen, da TCF!!! TxBusy=0\n"); 
        TXBusy(tp->bKanal)=0; 
        tp->dataV34mode = 0;
    }
}  
#endif






