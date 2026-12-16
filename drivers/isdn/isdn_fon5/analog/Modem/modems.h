/*=====================================================================*\
\*=====================================================================*/
#ifndef MODMES_H
#define MODMES_H
#include "globals.h"
#include "analog.h"
#include "revbyte.h"

#if defined( RD_FRITZ )
#ifndef RD_LINUX
#pragma warning( disable:4711 )
#endif
#endif

#include "modemq.h"
#include "modutil.h"
#include "v22bis.h"
#include "v32bis.h"

#ifdef RD_V34
  #include "v34_v8.h"
#endif

#include "v23.h"
#include "pcm.h"

#ifdef tttFDEBUG
extern	int tttSignal;
#endif

/*----------------------------------------------------- Modi fuer Modems -----*/
#define _INITIATOR     1

#define _ECHOLEN      64
#define _ECHOBUFLEN   8192

/*----------------------------------------------------- Modi fuers Faxen -----*/
/*------------------------------ (Common) Modi fuer Transmitter/Receiver -----*/
#define _BAUD_Q1200	-2
#define _BAUD_Q2400	-1
#define _BAUD_Q4800	0
#define _BAUD_Q7200	1  /*----- nur V29 -----*/
#define _BAUD_Q9600	2
#define _BAUD_T7200	3
#define _BAUD_T9600	4
#define _BAUD_T12000	5
#define _BAUD_T14400	6
#define _BAUD_ACCA	7
#define _BAUD_AAACC	8

/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
union	VMODEMS
{	V22BIS	 v22;	  /* 1200 - 2400 Baud	       */
    V23    v23;
	V32	 v32;  /*----- 4800 und 9600 -----*/
#ifdef RD_V34
	v34_v8_Descr	 v34fdx;
#endif
};

typedef struct MODINFO
{
	int	BaudRate;
	int	Protocol;
	int	Info;
} MODINFO;

typedef struct modems
{
	int		Connected;
	int		FinishedNoCarrier;
	int		RetrainCounter;
	int		bKanal;
	int		DataBits;
	int		Parity;
	int		MaxBaudRate;
	int		Initiator;
	int		DataLen;
	int		outByte;
	int		outBits;

	int		txTRAINPHASE;
	int		rxTRAINPHASE;
    /*-------------------------------------------   zentraler Asynchron Synchron wandler --*/
    /*-------------------------------------------   zentraler Asynchron Synchron wandler --*/
	int		nRxBits, nTxBits;  /*-- Anzahl synchron Åbertragener Bits --*/
	int		RxOutByte;
	int		RxOutBits;
	int		TxOutByte;
	int		TxOutBits;
    /*-------------------------------------------   zentraler Asynchron Synchron wandler --*/

#ifdef RD_V34
unsigned InpBitCount,InpBitBuffer;
int SetNextModem;
#endif
	int		txRETRAIN;
	int		rxRETRAIN;
	int		rxTRAIN;
	int		CARRIER;
    int     MaxRxSize;
	int	Filter2250[11];
	int	Filter3000[11];
	int		Filter2100[11];
	int		SignalFilterArr[7];
	int	ModemTimer;
	int	TimeNT;
	int	TimeFIFO;
	int	TimeMT;
	DATA_QUEUE	TX, RX, AQ;
	void  ( *RXFUNK )  ( struct modems *ax, unsigned char *fifo, int len );
	void  ( *TXFUNK )  ( struct modems *x );
	void  ( *getB	)  ( struct modems *ax );
	union	VMODEMS ms;
	int	EchoKoeff[_ECHOLEN+1];
	unsigned char	EchoBuffer[_ECHOBUFLEN + _ECHOLEN + 1];
	int EchoLRN;
	int EchoRD;
	int EchoWR;
	int EchoSigAmpl;   /*----- = 10 * mittlere Amplitude -----*/
	int LastSigAmpl;

int EchoMaxI;	/*----- debugmÑsssig -----*/
#ifdef FDEBUG
	int		DebugTimer;
#endif
} MODEMS;

/*---------------------------------------------------------------------*/
/*----- PROTOTYPES ----------------------------------------------------*/
/*---------------------------------------------------------------------*/
void	MODEMestablish		( MODEMS *ax,int baud, char *txt );
int	MODEMdataDEQ1		( MODEMS *ax );
int	MODEMdataENQ1		( MODEMS *ax, int val );
int	MODEMdataENQ		( MODEMS *ax, unsigned char *buf, int len );
int	MODEMrxDataENQ1 	( MODEMS *ax, int val );
void	MODEMfinishNoCarrier	( MODEMS *ax );
void	MODEMsetBaudRate	( int bKanal, int BaudRate );
void	MODEMsetINFO		( int bKanal, int info );

/*----------------------------------------------------------------------------*/
/*----------------------------------------------------------------------------*/
/*----------------------------------------------------------------------------*/
void	EchoWriteToBuf	(int in, MODEMS *ax);
int 	IntEchoCancel	(MODEMS *ax) ;
void	IntEchoUpdate	(int ResData,MODEMS *ax);
void	BitsRaus	( MODEMS *ax,int wert);
int	    PCMgen		( int iVal );
int 	ModemDetect	(int f, int x,int * Var);
int     TxIQ_2400(MODEMS *ax,TXFILTER *t,int I,int Q);

/*---------------------------------------------------------------------*/
void	tx1200TrainCont ( MODEMS *ax );
void	V22BISinit	( MODEMS *ax );
void	rx1200		( MODEMS *ax, unsigned char *FIFO,int fifolen );


/*----- v22bis.c ------------------------------------------------------*/
void	SetModemV22bis	( MODEMS *ax );

void	SetModemV23 	( MODEMS *ax );

/*----- v32bis.c ------------------------------------------------------*/
void	SetModemV32    ( MODEMS *ax , int Answertone);
void	SetModemTxRetrainV32( MODEMS *ax );

/*----- v32bis.c ------------------------------------------------------*/
void	SetModemV34          ( MODEMS *ax );
void	SetModemTxRetrainV34 ( MODEMS *ax );

#endif

