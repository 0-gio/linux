/*=====================================================================*\
	Interface to MODEM-kernels
\*=====================================================================*/
#ifndef MODEM_H
#define MODEM_H
#include "globals.h"
#include "revbyte.h"

typedef struct mstat
{
	int   RX_TRAIN;
	int   TXBusy;
	int   RXBusy;
	int   CARRIER;
	int   RX_TRAIN_OK;
	int   TRAIN_TCF;
	int   TRAIN_PHASE;
	int   RX_TRAIN_PHASE;
	int   RX_TONAL;
	int   V8_BUSY;
	int	  CONTROL_CHANNEL_READY;
} MODEMSTATUS;
#define M_CED	0x123
#define M_CNG	0x321

#define RX_TRAIN(a)		ModemStatus[a].RX_TRAIN
#define RX_TRAIN_OK(a)		ModemStatus[a].RX_TRAIN_OK
#define TRAIN_TCF(a)		ModemStatus[a].TRAIN_TCF
#define TRAIN_PHASE(a)		ModemStatus[a].TRAIN_PHASE
#define RX_TRAIN_PHASE(a)	ModemStatus[a].RX_TRAIN_PHASE
#define HDLC(a) 		ModemStatus[a].HDLC
#define TXBusy(a)		ModemStatus[a].TXBusy
#define RXBusy(a)		ModemStatus[a].RXBusy
#define CARRIER(a)		ModemStatus[a].CARRIER
#define EXTMODE(a)		ModemStatus[a].EXTMODE
#define RX_CED(a)		ModemStatus[a].RX_TONAL == M_CED
#define RX_CNG(a)		ModemStatus[a].RX_TONAL == M_CNG
#define RX_TONAL(a)		ModemStatus[a].RX_TONAL
#define V8_BUSY(a)		ModemStatus[a].V8_BUSY
#define	CONTROL_CHANNEL_READY(a) 	ModemStatus[a].CONTROL_CHANNEL_READY

extern	MODEMSTATUS ModemStatus[ MAX_CHANNELS ];

/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
#define FULL_DUPLEX			0
#define TX_HALF_DUPLEX		1
#define TX_HALF_DUPLEX_TCF	2
#define RX_HALF_DUPLEX		3

/*----- modem.c -------------------------------------------------------*/
void	SetModem300	( int bKanal, int mode, int HDLC );
void	SetModem2400	( int bKanal, int mode, int TrainMode );
void	SetModem4800	( int bKanal, int mode, int TrainMode );
void	SetModem7200	( int bKanal, int mode, int TrainMode );
void	SetModem9600	( int bKanal, int mode, int TrainMode );
void	SetModem14400	( int bKanal, int mode, int TrainMode );
void	SetModem12000	( int bKanal, int mode, int TrainMode );
void	SetModem64kb	( int bKanal, int mode, int TrainMode );
void	SetModemT9600	( int bKanal, int mode, int TrainMode );
void	SetModemT7200	( int bKanal, int mode, int TrainMode );
void	SetModemTonal	( int bKanal, int mode );

void	SetModemV8		( int bKanal, int receiver, int v34, int v17, int v29, int v27ter, int poll );
void	SetModemV34		( int bKanal, int receiver );

void	ResetModem	( int bKanal );
void	rxTraining	( int bKanal );
void	rxTrainingTCF	( int bKanal );
int		txWorking	( int bKanal );

/*---------------------------------------------------------------------*/
void	setFillByte	( int bKanal, int val );
void	allocQueues	( void );
int		AllocTMPbuffs	( void );
void	FreeTMPbuffs	( int nClients );
void	SFFinitLine	( T30PARAMS *tp, CSFF *pr, int first );
void	SFFappBit	( T30PARAMS *tp, CSFF *pr, int bit );
void	SFFappBit4	( T30PARAMS *tp, CSFF *pr, int quad );
void	SFFappBit3	( T30PARAMS *tp, CSFF *pr, int tri  );
void	SFFdecodeBufInit( CSFF *tf );
int		ECMgenDATA	( T30PARAMS *tp );
void	ECMsendData	( T30PARAMS *tp );
void	ECMresetdata( T30PARAMS *tp, CSFF *tf, int TX );
int		ECMsendRCP	( T30PARAMS *tp );
void	ECMvalidateErrData( T30PARAMS *tp  );
int		ECMnumData	( T30PARAMS *tp  );
void	ECMappByte	( T30PARAMS *tp, int bb );
void	ECMappFlags	( T30PARAMS *tp, int num );
void	ECMsaveByte	( T30PARAMS *tp, int actByte );
void	RXencodeRun	( T30PARAMS *tp, CSFF *tf, int color, int len );
void	RXEnqCode	( T30PARAMS *tp, CSFF *tf, int nBits, unsigned code );
void	RXEncodeFlush(T30PARAMS *tp, CSFF *tf );
#endif
