#ifndef HDLC_H
#define HDLC_H


/*----- DCN Baudraten -------------------------------------------------*/
#define B2400	0      /* 00 00 */
#define B4800	1      /* 01 00 */
#define B7200	3      /* 11 00 */
#define B9600	2      /* 10 00 */
#define B14400	2      /* 00 00 */

// DCS data signaling rates, bits b11, b12, b13, b14
#define nB2400	0x00   /* 00 00		V.27ter fall-back mode 2400	*/	
#define nB4800	0x04   /* 01 00		V.27ter */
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

// DIS data signaling rates, bits b11, b12, b13, b14
#define nRX_2400  		0x00	/* 0000 */		// V.27ter fallback mode
#define nRX_4800  		0x04	/* 0100 */		// V.27ter
#define nRX_9600  		0x0c	/* 1100 */		// V.27ter and V.29
#define nRX_14400 		0x0d	/* 1101  V27ter, V29, V33, V17 */
#define nRX_14400V33	0x0e	/* 1110  V27ter, V29, V33 */



/*----- DCN Papierbreiten ---------------------------------------------*/
#define W_A4		0	/* A4 1728 pixels */
#define W_A3		1	/* A3 2432 pixels */
#define W_B4		2	/* B4 2048 pixels */

/*----- DCN Papierlängen ----------------------------------------------*/
#define L_A4		0	/* A4 297 mm */
#define L_UNLIMITED	1
#define L_B4		2	/* B4 364mm */

/*----- DCN Zeilenübertragungszeiten ----------------------------------*/
#define T_20		0	/* 20 ms */
#define T_40		1	/* 40 ms */
#define T_10		2	/* 10 ms */
#define T_5		4	/*  5 ms */
#define T_0		7	/*  0 ms */


/*------------------------------------------------------------------*/
#define FLAG		0x7e	/* 0111 1110 Blockbegrenzer */
#define ADDRESS 	0xff	/* 1111 1111		    */
#define CONTROL0	0xc0	/* 1100 x000 x 0 nonfinal   */
#define CONTROL1	0xc8	/* 1100 x000 x 1 final	    */
#define TSI		    0xc2	/* x100 0010 x = 1	    */
#define TSI0		0x42	/* x100 0010 x = 1	    */
							/*			    */
#define DCS			0xc1	/* x100 0001 x = 1	    */
#define DCS0		0x41	/* x100 0001 x = 1	    */
							/*			    */
#define CIG		    0x82	/* 1000 0010		    */
#define DTC		    0x81	/* 1000 0001		    */
							/*			    */
#define EOP		    0xf4	/* x111 0100 x = 1	    */
#define EOP0		0x74	/* x111 0100 x = 0	    */

#define MPS		    0xf2	/* x111 0010 x = 1	    */
#define MPS0		0x72	/* x111 0010 x = 0	    */

#define DCN		    0xdf	/* x101 1111 x = 1	    */
#define DCN0		0x5f	/* x101 1111 x = 0	    */
							/*			    */
#define PIN		    0xb4	/* x011 0100 x = 1	    */
#define PIN0		0x34	/* x011 0100 x = 0	    */
							/*			    */
#define PIP		    0xb5	/* x011 0101 x = 1	    */
#define PIP0		0x35	/* x011 0101 x = 0	    */
							/*			    */
#define EOM		    0xf1	/* x111 0001 x = 1	    */
#define EOM0		0x71	/* x111 0001 x = 0	    */

#define FTT		    0xa2	/* x010 0010 x = 1	    */
#define FTT0		0x22	/* x010 0010 x = 0	    */

#define CFR		    0xa1	/* x010 0001 x = 1	    */
#define CFR0		0x21	/* x010 0001 x = 0	    */

#define MCF		    0xb1	/* x011 0001 x = 1	    */
#define MCF0		0x31	/* x011 0001 x = 0	    */

#define CRP		    0xd8	/* x101 1000 x = 1	    */
#define CRP0		0x58	/* x101 1000 x = 0	    */

#define RTP		    0xb3	/* x011 0011 x = 1	    */
#define RTP0		0x33	/* x011 0011 x = 0	    */

#define RTN		    0xb2	/* x011 0010 x = 1	    */
#define RTN0		0x32	/* x011 0010 x = 0	    */

/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
#define PRI_EOP 	0xfc	/* x111 1100 */
#define PRI_EOP0	0x7c

#define PRI_EOM 	0xf9	/* x111 1001 */
#define PRI_EOM0	0x79

#define PRI_MPS 	0xfa	/* x111 1010 */
#define PRI_MPS0	0x7a

#define RNR		    0xb7	/* x011 0111  */
#define RNR0		0x37

#define RR		    0xf6	/* x111 0110  */
#define RR0			0x76

#define ERR		    0xb8	/* x011 1000 ERR : Partial Page Signal		*/
#define ERR0	    0x38

#define NSS		    0xc4	/* x100 0100  */
#define NSS0		0x44

/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
#define DIS		     0x01	/* 0000 0001 + 3..4 Byte    */
#define CSI		     0x02	/* 0000 0010 + 20 Byte	    */
#define NSF		     0x04	/* 0000 0100 + ?? Byte	    */
#define NSC		     0x84	/* 1000 0100		    */

/*---------------------------------------------------------------------*/
/*---- ECM ------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
#define FCD		     0x60	/* 0110 0000 ECM : Fax Coded Data 			*/
#define RCP		     0x61	/* 0110 0001 ECM : Return To Control for partial Page Frame */
#define PPR		     0xbd	/* x011 1101 ECM : Partial Page Response	*/
#define PPR0	     0x3d
#define PPS		     0xfd	/* x111 1101 ECM : Partial Page Signal		*/
#define PPS0	     0x7d
#define PPS_NULL	 0x00	/* 0000 0000 PPS NULL : Partial Page Sent 		*/
#define EOR		     0xf3	/* x111 0011 EOR	*/
#define EOR0	     0x73
#define CTC		     0xc8	/* x100 1000 CTC : Cont. to Correct			*/
#define CTC0	     0x48

#define CTR		     0xa3	/* x010 0011 CTR */
#define CTR0	     0x23

#define HDLC_BUFFSIZE 100
#define T85_BASIC		0x1
#define T85_OPTIONAL	0x2


/*----- Multiplikator Filterkoeffizienten -----------------------------*/
#define _MULT	 1024
#define MAXSINS 160
#define TXLEN 32

/*----- SIGTHRES 10 --> 20 wg diff CarierDetect   28.1.97 (mb) -----*/
#define _SIG_THRES  10

/*----- Filterkoeffizienten * _MULT = 1024 ------------------------------------*/
#define BP300_A0   1024
#define BP300_A1   -410
#define BP300_A2    847
#define BP300_B0     88

#define TP300_A0   1024
#define TP300_A1  -1821
#define TP300_A2    820
#define TP300_B0      6
#define TP300_B1     11



typedef struct rxhdlc
{
	long	BPx0,BPx1,BPx2,BPy1,BPy2;
	long	TPx0,TPx1,TPx2,TPy1,TPy2;
	long	carrflt;
	long	SYNCBIT, carrier;
	long	AGCCNT, COUNTER, MODS, AGCCUM;
	long	SIGMAX, ACTAGC, AGCNEU;
	int		carriercount;

	int		BYTESYNC;
	int		INBYTE;
	int		CMDLENGTH;
	int		ANZBITS;
	int		NUMFLAGS;
	int		TSTflag;
	int		COUNT1;
	int		bWaitCarrierDown;
	int		FCSerrorOccured;
	unsigned int iCRC;
	int		cmdNumber;
	int		bLastHDLCCtrlFieldWasFinal;
	unsigned char buff[ HDLC_BUFFSIZE ];
} RXHDLC;







typedef struct tx300
{
	int  lastBit;
	int  nBits;
	int  SININD;
	int  outByte3;
	int  outMask3;
	int  COUNT1;
	int  lastcmd;
	int  phase;
	int  times;
	int  init;
	int  len;
	int  outBYTE, outMask;
	unsigned int iCRC;
} TXHDLC;


struct T3x_;

void  rxHDLCinit( struct T3x_ *tp  );
void  t30checkHDLC( struct T3x_ *tp ,int BIT );
void  txHDLCinit( struct T3x_ *tp  );
void  rxHDLC	( struct T3x_ *tp, const short *FIFO, int len );



#define CRC0	0x0000
#define CRC1	0x8000

void  CRCinit       ( unsigned int *crc );
void  CRCupdate		( int val, unsigned int *iCRC );
int   CRCcompare    ( int crc, unsigned char *buff );
int   CRCcompareREV ( int crc, unsigned char *buff );
int   CRCvalid		( unsigned char *buff, int len );
void  CalcCRC       ( unsigned int *iCRC, int c );

#endif
