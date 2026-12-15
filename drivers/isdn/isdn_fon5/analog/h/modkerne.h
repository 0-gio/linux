/*=====================================================================*\
	MODKERNE.H
\*=====================================================================*/
#ifndef MODKERNE_H
#define MODKERNE_H

#include "modem.h"
#include "muelaw.h"
#include "longpcm.h"
#include "pcm.h"
#include "ruhe.h"

extern int nMSIZE;

/*---------------------------------------------------------------------*/
#define _BAUD_T14400  6
#define _BAUD_T12000  7
#define _BAUD_T9600   8
#define _BAUD_T7200   9

/*---------------------------------------------------------------------*/
#define NOSIGNAL -1
#define NODATA	 -2
#define MSIZE	 40		/* Highwater Marke in ANALOG- QUEUE */
#define FCSERRCMD -3

/*---------------------------------------------------------------------*/
#ifdef FAXGSM
extern	void	( *gsmRX_FUNK) ( int bKanal, unsigned char *FIFO, int len );
#else
extern	void	( *RX_FUNK [MAX_CHANNELS] )	   ( int bKanal, unsigned char *FIFO, int len );
#endif

extern	int	( *TX_FUNK [MAX_CHANNELS] )	   ( int bKanal );
extern	int	( *TX_TRAIN[MAX_CHANNELS] )	   ( int bKanal );

/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
#ifndef FAXGSM

/*----- sinus Tabelle 1800 Hertz --------------------------------------*/


/*----- rxbase.c ------------------------------------------------------*/
extern	int const	sinRx[];
extern	int const	cosRx[];

/*----- pcm.c ---------------------------------------------------------*/
extern	unsigned char	*PCMtab;

/*----- rxtonal.c -------------------------------------------------------*/
void	RxTonal 		( int bKanal, unsigned char *FIFO, int len );
void	RxTonalInit		( int bKanal );

/*----- txV23.c -------------------------------------------------------*/
void	V23init 		( int bKanal, int called );
int	txV23			( int bKanal );
void	rxV23			( int bKanal, unsigned char *FIFO );

/*----- rx300.c -------------------------------------------------------*/
int		test300       ( long sample, TESTRX300 *Variablen );
void	rx1200			( int bKanal, unsigned char *FIFO, int len );
void	rx2400			( int bKanal, unsigned char *FIFO, int len );
void	rx4800			( int bKanal, unsigned char *FIFO, int len );
void	rx7200			( int bKanal, unsigned char *FIFO, int len );
void	rx9600			( int bKanal, unsigned char *FIFO, int len );
void	rxV29init		( int bKanal, int bd9600 );
void	RxV17init		( int bKanal, int bd9600 );
void	RxV17			( int bKanal, unsigned char *FIFO, int len );
void	rxHDLCV34init	( T30PARAMS *tp );
void	rxHDLCV34	( T30PARAMS *tp, int bit );

/*----- modbase.c -----------------------------------------------------*/
void	txBaseInit    ( int bKanal );

/*----- tx1200.c ------------------------------------------------------*/
int	tx1200			( int bKanal );
int	tx1200TrainCont 	( int bKanal );
int	tx1200TrainCalled	( int bKanal );

/*----- rx1200.c ------------------------------------------------------*/
void	rx1200init		( int bKanal, int called );

/*----- tx2400.c ------------------------------------------------------*/
int	tx2400			( int bKanal );
int	tx2400TrainCont 	( int bKanal );

/*----- rx2400.c ------------------------------------------------------*/
void	rx2400init		( int bKanal );

/*----- tx4800.c ------------------------------------------------------*/
int	tx4800			( int bKanal );
int	tx4800TrainCont 	( int bKanal );

/*----- rx4800.c ------------------------------------------------------*/
void	rx4800init		( int bKanal );

/*----- tx9600.c ------------------------------------------------------*/
int	tx9600			( int bKanal );
int	tx9600TrainCont 	( int bKanal );

/*----- tx14400.c -----------------------------------------------------*/
int	tx14400 			( int bKanal );
int	tx14400TrainCont	( int bKanal );

/*----- v64k.c --------------------------------------------------------*/
int		tx64kb			( int bKanal );
int		tx64kbTrainCont	( int bKanal );
void	rx64kbInit		( int bKanal );
void	rx64kb			( int bKanal, unsigned char *FIFO, int len );

/*----- tx7200.c ------------------------------------------------------*/
int	tx7200			( int bKanal );
int	tx7200TrainCont 	( int bKanal );

/*---------------------------------------------------------------------*/
void	txHighInit		( int bKanal );
int	trainSegV29		( unsigned long *scram, int phase1,
				  int phase0 );

/*----- v110.c	-------------------------------------------------------*/
void	V110init		( int bKanal );
int	txV110			( int bKanal );
void	rxV110			( int bKanal, unsigned char *FIFO );

/*---------------------------------------------------------------------*/
void	Establish	( int bKanal, char *txt );
#endif

/*----- rxhdlc.c ------------------------------------------------------*/
#ifdef FAXGSM
void	GSMrxHDLC	( GSMRX300 *a, int bKanal, int BIT );
#else
void	rxHDLC		( RX300    *a, int bKanal, int BIT );
void	rxHDLCV34	( T30PARAMS *tp, int bit );
#endif
int	getCommand	( int bKanal, unsigned char *buff, int *length );
int	getCommand2	( int bKanal, unsigned char *buff, int *length );
int	CMDavailable	( T30PARAMS *tp );
int	CMDinprogress	( int bKanal );

/*----- txhdlc.c ------------------------------------------------------*/
extern unsigned short CRCtable[256];

void CRCinit	( unsigned int  *crc );
int	 CRCvalid	( unsigned char *buff, int len );
#define CRCupdateMacro( val, crc ) crc = ( CRCtable[ ( crc >> 8 ) ^ val ] ^ ( crc << 8 )) & 0x0ffff;
void CRCupdate	( int val, unsigned int *iCRC );
int  CRCcompare	( int crc, unsigned char *buff );
int  CRCcompareREV( int crc, unsigned char *buff );
void txHDLCinit	( int bKanal );
int  tx300Hdlc	( int bKanal );

/*----- rx300.c -------------------------------------------------------*/
void	rx300init     ( int bKanal );
void	rx300	      ( int bKanal, unsigned char *FIFO, int len );

/*----- tx300.c -------------------------------------------------------*/
void	tx300init		( int bKanal );
int	tx300			( int bKanal );
void	itx300			( TX300 *tx, int bKanal, int Bit );

/*----- tonal.c -------------------------------------------------------*/
int	txTonal 	( int bKanal );
void	rxTonal 	( int bKanal, unsigned char *b );

/*----- txmodems.c ----------------------------------------------------*/
void	txFunkInit	( int bKanal );
int	txTrainCont	( int bKanal );
int	trainSeg4	( long *scram, int phase1, int phase0  );
void	rxFunk		( int bKanal, unsigned char *data, int len );
void	rxFunkInit	( int baudrate );

#endif
