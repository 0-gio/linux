#ifndef CCITT_H
#define CCITT_H


/* structure for CCITT Group3 tables */
typedef struct pairs
{	unsigned char  nbits;  /* number of codeword bits */
	unsigned short bits;	 /* bits in codeword */
} HUFCODES;

extern	HUFCODES	blackTable[];
extern	HUFCODES	whiteTable[];
extern unsigned char *wHufLUT;
extern unsigned char *bHufLUT;


#endif
