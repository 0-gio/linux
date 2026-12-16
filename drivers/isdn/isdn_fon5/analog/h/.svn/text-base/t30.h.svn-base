/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
#ifndef T30_H
#define T30_H

#define MAXSINS 	160
#define PI	3.1415926536

/*----- DCN Baudraten -------------------------------------------------*/
#define B2400	0      /* 00 00 */
#define B4800	1      /* 01 00 */
#define B7200	3      /* 11 00 */
#define B9600	2      /* 10 00 */
#define B14400	2      /* 00 00 */

#define nB2400	0x00   /* 00 00 */
#define nB4800	0x04   /* 01 00 */
#define nB7200	0x0c   /* 11 00 */
#define nB9600	0x08   /* 10 00 */
#define nB14400 0x01   /* 00 01 */
#define nB64000	0x0f   /* 11 11 laut T.30 reserved */

#define nB12000 0x05   /* 01 01 */
#define nB14400V33 0x02   /* 00 10 */
#define nB12000V33 0x06   /* 01 10 */

#define tB9600	0x09   /* 10 01 */
#define tB7200	0x0d   /* 11 01 */

#define RX_4800 1
#define RX_9600 3

#define nRX_2400  0x00	/* 0000 */
#define nRX_4800  0x04	/* 0100 */
#define nRX_9600  0x0c	/* 1100 */
#define nRX_14400 0x0d	/* 1101  V27ter, V29, V33, V17 */
#define nRX_14400V33 0x0e  /* 1110  V27ter, V29, V33 */

/*----- DCN Papierbreiten ---------------------------------------------*/
#define W_A4		0	/* A4 1728 pixels */
#define W_A3		1	/* A3 2432 pixels */
#define W_B4		2	/* B4 2048 pixels */

/*----- DCN PapierlÑngen ----------------------------------------------*/
#define L_A4		0	/* A4 297 mm */
#define L_UNLIMITED	1
#define L_B4		2	/* B4 364mm */

/*----- DCN ZeilenÅbertragungszeiten ----------------------------------*/
#define T_20		0	/* 20 ms */
#define T_40		1	/* 40 ms */
#define T_10		2	/* 10 ms */
#define T_5		4	/*  5 ms */
#define T_0		7	/*  0 ms */

/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
/*----- Bufferoffset fÅr RX SFF Zeilen --------------------------------*/
#define BOFFSET 	4

/*---------------------------------------------------------------------*/

/*---------------------------------------------------------------------*/
extern	int	      indTx300_0[MAXSINS], indTx300_1[MAXSINS];
extern	unsigned char sinTx300_0[MAXSINS], sinTx300_1[MAXSINS];

/*----- txFax.c -------------------------------------------------------*/
int	txFaxInit	( T30PARAMS *tp, int msg );
void	txFaxRTC	( T30PARAMS *tp );
int	txFaxRTCcont	( T30PARAMS *tp, int msg );

/*----- text.c --------------------------------------------------------*/
void	txHeadline	( T30PARAMS *tp );
void	sendText	( T30PARAMS *tp,  unsigned char *txt );
void	txTextInit	( T30PARAMS *tp );
int	txText		( T30PARAMS *tp, CSFF *tf );
int	txTextCont	( T30PARAMS *tp, CSFF *tf );

/*----- txsff.c -------------------------------------------------------*/
void	txSFFinit	( T30PARAMS *tp, int page );
int	txSFF		( T30PARAMS *tp, CSFF *tf );

/*----- txhuf.c -------------------------------------------------------*/
void	txHUFinit	( T30PARAMS *tp, int page );
int	txHUF		( T30PARAMS *tp );

/*----- pcx.c ---------------------------------------------------------*/
void	txPCXinit	( T30PARAMS *tp, int msg );
int	txPCX		( T30PARAMS *tp );

/*----- hufman.c ------------------------------------------------------*/
void	EnqEOL	( T30PARAMS *tp, CSFF *tf );
void	EnqWhite( T30PARAMS *tp, CSFF *tf );
void	EnqCodeNoECM	( T30PARAMS *tp, CSFF *tf, int nBits, unsigned code );
void	EnqCodeECM		( T30PARAMS *tp, CSFF *tf, int nBits, unsigned code );
int 	EnqBuff ( T30PARAMS *tp, CSFF *tf, int len );
void	EnqRTC	( T30PARAMS *tp, CSFF *tf);

/*----- rxFax.c -------------------------------------------------------*/
void	rxFaxRTC	( T30PARAMS *tp, int msg, int page );
int	rxFaxRTCcont	( T30PARAMS *tp );
int	rxFaxFlush	( T30PARAMS *tp, int send );
int	rxFaxOK 	( T30PARAMS *tp );

/*----- T30CMD.c ------------------------------------------------------*/
void	convSenderID( unsigned char *senderID );
void	sendTSI 	( T30PARAMS *tp );
void	sendDCN 	( T30PARAMS *tp );
void	sendDCN0	( T30PARAMS *tp );
void	sendEOP 	( T30PARAMS *tp );
void	sendMPS 	( T30PARAMS *tp );
void	sendMCF 	( T30PARAMS *tp );
void	sendRTN 	( T30PARAMS *tp );
void	sendDCS 	( T30PARAMS *tp, int speed, int fine, int width, int height, int ms );
void	sendCSI 	( T30PARAMS *tp );
void	sendNSF 	( T30PARAMS *tp );
void	sendCIG 	( T30PARAMS *tp );
void	sendDIS 	( T30PARAMS *tp, int G3, int speed, int fine, int width, int height, int ms );
void	sendFTT 	( T30PARAMS *tp );
void	sendCFR 	( T30PARAMS *tp );
void	sendCRP 	( T30PARAMS *tp );
void	sendCRP 	( T30PARAMS *tp );
void	sendPPR 	( T30PARAMS *tp );
void	sendCNG 	( T30PARAMS *tp );
void	sendRNR 	( T30PARAMS *tp );
void	sendERR		( T30PARAMS *tp );
void	sendCTR		( T30PARAMS *tp );
void	sendRR	 	( T30PARAMS *tp );
void	sendPPS_NULL( T30PARAMS *tp );
int		sendCNGcont	( T30PARAMS *tp );
void	sendCED 	( T30PARAMS *tp, int komplett );
int		sendCEDcont	( T30PARAMS *tp );
void	sendDTC 	( T30PARAMS *tp, int G3, int speed, int fine, int width, int height, int ms );
void	ruhe		( T30PARAMS *tp, int msec );
int		ruheCont	( T30PARAMS *tp );
void	sendEOM 	( T30PARAMS *tp );
void	sendEOR_EOP	( T30PARAMS *tp );
void	sendCTC		( T30PARAMS *tp, int dataRate );
void	mmhInit		( T30PARAMS *tp, CSFF *tf );
void	checkNSF	( T30PARAMS *tp, unsigned char *bb );

#endif
