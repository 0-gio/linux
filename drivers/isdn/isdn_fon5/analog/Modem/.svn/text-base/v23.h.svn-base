/*=====================================================================*\
\*=====================================================================*/
#ifndef V23_H
#define V23_H

#if defined( RD_FRITZ )
#ifndef RD_LINUX
#pragma warning(disable:4115)
#endif
#endif

/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
typedef struct V23
{
 /*--------------------------------------------- Transmitter ----*/
 int TxPhi;
 int TxCount;
 int TxBitCount;
 int TxBitBuffer;
 int NTxStartbits;
 /*----------------------------------------------- Receiver -----*/
 long RecI,RecQ,IQArray[64],Sindex;
 int RxState;
 int count;
 int RxBitCount;
 int RxByte;
 int EffBits;
} V23;

#endif

