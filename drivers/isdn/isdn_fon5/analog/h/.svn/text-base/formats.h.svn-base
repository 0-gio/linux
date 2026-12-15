/*=====================================================================*\
\*=====================================================================*/
#ifndef FORMATS_H
#define FORMATS_H

#define TXTSIZEMAX	165
#define TXTSIZENORM	 90
#define TXTSIZE 	( TXTSIZEMAX + 10 )

typedef struct txt
{
	int	numLines;
	int	HOEHE;
	int	BREITE;
	int	CWIDTH;
	int	lRand;
	int	line;
	int	txtLen;
	int	phase;
	int	actChar;
	int	actRun;
	int	actColor;
	int	runs;
	int	tState;
	int	nLines;
	int	lochRand;
	int	maxChar;
	int	cMult;
	int	FONTWIDTH;
	unsigned char	txt[ TXTSIZE ];
	unsigned char	*offs[ TXTSIZE ];
	unsigned char	MASK9[ TXTSIZE ];   /* 9x14 letzte Spalte */
} TXTEXT;

typedef struct txsff
{	int	 phase;
	int	 numBytes;
	int	 toRead;
	int	 header;
	int	 nextPhase;
	int	 nLines;
	int	 maxLines;
	int  LineLength;
} TXSFF;

typedef struct txpcx
{
	unsigned numBytes;
	int	 rep;
	int	 XIMSIZE;
	int	 PLANES;
	int	 WIDTH;
	int	 LINES;
	int	 X0;
	int	 ACTCOLOR;
	int	 numPlanes;
	int	 run;
	int	 runs;
	int	 lRand;
	int	(*doPCX   ) ( void *p, void *at );
	int	(*appBytes) ( void *p, void *at, int val, int times );
} TXPCX;

#if 0
typedef struct txhuf
{
	int	 BitPos;
	int	 actByte;
} TXHUF;
#endif
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
typedef struct ssf_page
{	unsigned char	vert_res;
	unsigned char	horiz_res;
	unsigned char	coding;
	unsigned char	specials;
	unsigned short	xsize;
	unsigned short	ysize;
	unsigned char	prevPage[4];
	unsigned char	nextPage[4];
} SFF_PAGE;


#endif
