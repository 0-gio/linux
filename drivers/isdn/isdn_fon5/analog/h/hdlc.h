/*---------------------------------------------------------------------*/
/*----- HDLC Blockdefinitionen ----------------------------------------*/
/*---------------------------------------------------------------------*/
#ifndef HDLC_H
#define HDLC_H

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


#endif
