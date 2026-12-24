/*---------------------------------------------------------------------------*\
 *                                                                           *
 *    Modul:	v8b1.h  V8 Receiver/transmitter                              *
 *                      Variablendeklarationen                                                     *
 *    Created    :  01.01.1998  by -mb-                                      *
 *    last Change:  01.01.1998  by -mb-                                      *
 *                                                                           *
\*---------------------------------------------------------------------------*/
#ifndef V8B1_H
#define V8B1_H
/*-- #ifdef DO_PLL ==> PLL statt Hilbertp‰‰rchen    (l‰uft auch auf B1) --*/
#define DO_PLL


/*-------------------------------------------------------------------------*/
typedef enum { /*v8 tx channel status*/
  v8_TxcZero, v8_TxcCM, v8_TxcCJ,    /*calling*/
  v8_TxaZero, v8_TxaANSam, v8_TxaJM, /*answering*/
  v8_Tx75mlsec                       /*common*/
} v8TxHsStatus;

typedef enum { /*v8 Rx state*/
  v8_RxcANSam, v8_RxcJM,  /*calling*/
  v8_RxaCM, v8_RxaCJ,     /*answering*/
  v8_Rx75mlsec
} v8RxHsStatus;


typedef struct v8rxtx {
    int Initiator;
    int bKanal;

    /*--------------------------------------------------------- modulator --*/
    unsigned Tx_Carrier;
    unsigned Tx_Carrier2;
    int Tx_Di;
    int Tx_Ic;
    short *buffer;
    int FIFO_SIZE;
    
    /*------------------------------------------------------- demodulator --*/
    unsigned RxCarrier;
    int LastDat;
    int FreqDetect;
    int Ampl;
    int Amf;
    int RxAmplf;
    int RxAmplfbuf[2];
#ifdef DO_PLL
    int PllFilt,PllOut;
#else
    int DecoderShiftRegister[47];
    int oldRe,oldIm;
#endif    
    int _fsk_bit;
    int AnsAmCnt;
    int AnsAm[2];
    int Ampl15;
    int oldrot;
    int Cnt300;

  /*---------------------------------------------------- transmitter --------*/
  v8TxHsStatus _TxHsSeg; /*Tx state*/
  int _TxHsCnt;     /*Tx counter (in mlsec)*/
  int _TxGo;        /*command to change Tx state*/
  int _TxRet;       /*return code (in vxx_codes format) to set by receiver*/
  int _TxCaps;      /*mask of capabilities*/
  int _TxDataSize;  /*number of octets*/
  int _TxDataInd;   /*index of octet*/
  unsigned _TxDataBit;/*bit in octet*/
  unsigned _TxData[16]; /*octets (CM or JM to be transmitted)*/
  /*---------------------------------------------------- receiver --------*/
  v8RxHsStatus _RxHsSeg; /*Rx state*/
  int _RxHsCnt;     /*Rx counter*/
  int _RxHsCnt2;    /*Rx counter*/
  int _RxHsCnt3;    /*Rx counter*/
  int _RxHsCnt4;    /*Rx counter*/
  int _RxAmpl;      /*Ampl meter*/
  int _RxRet;       /*return code (in vxx_codes format)*/
  unsigned _fsk_data;/*received FSK bit string*/
  int _RxCaps;      /*mask of capabilities*/
  int _RxDataInd;   /*index*/
  int _RxDataSize;
  unsigned _RxData[32]; /*octets*/
} rxtxV8;

void V8Init       (void  *v,int bKanal,int Initiator,int caps) ;
int  V8TxShorts   (void  *v,short *data,int *filled);
int  V8Rx         (void *v,unsigned char *data,int fifolen);


#endif
