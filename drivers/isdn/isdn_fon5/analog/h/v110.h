#ifndef V110_H
#define V110_H


/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
#define NOSYNC		10
#define NOSYNC1 	111
#define STARTSYNC	11
#define DATA		12
#define GSTARTBIT	20
#define GBITS		21
#define SKIPPARITY	22

/*---------------------------------------------------------------------*/
/*----- Tabellengenerator -> TABS\genv110.c ---------------------------*/
/*---------------------------------------------------------------------*/
static unsigned char startBits[ 63 ] = {
 /*  0 */  5, /*  1 */	4, /*  2 */  5, /*  3 */  3, /*  4 */  5,
 /*  5 */  4, /*  6 */	5, /*  7 */  2, /*  8 */  5, /*  9 */  4,
 /* 10 */  5, /* 11 */	3, /* 12 */  5, /* 13 */  4, /* 14 */  5,
 /* 15 */  1, /* 16 */	5, /* 17 */  4, /* 18 */  5, /* 19 */  3,
 /* 20 */  5, /* 21 */	4, /* 22 */  5, /* 23 */  2, /* 24 */  5,
 /* 25 */  4, /* 26 */	5, /* 27 */  3, /* 28 */  5, /* 29 */  4,
 /* 30 */  5, /* 31 */	0, /* 32 */  5, /* 33 */  4, /* 34 */  5,
 /* 35 */  3, /* 36 */	5, /* 37 */  4, /* 38 */  5, /* 39 */  2,
 /* 40 */  5, /* 41 */	4, /* 42 */  5, /* 43 */  3, /* 44 */  5,
 /* 45 */  4, /* 46 */	5, /* 47 */  1, /* 48 */  5, /* 49 */  4,
 /* 50 */  5, /* 51 */	3, /* 52 */  5, /* 53 */  4, /* 54 */  5,
 /* 55 */  2, /* 56 */	5, /* 57 */  4, /* 58 */  5, /* 59 */  3,
 /* 60 */  5, /* 61 */	4, /* 62 */  5,
};

/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
#if 0
static unsigned char HALF[ 64 ] = {
 /*  0 */  0, /*  1 */	1, /*  2 */  0, /*  3 */  1, /*  4 */  2,
 /*  5 */  3, /*  6 */	2, /*  7 */  3, /*  8 */  0, /*  9 */  1,
 /* 10 */  0, /* 11 */	1, /* 12 */  2, /* 13 */  3, /* 14 */  2,
 /* 15 */  3, /* 16 */	4, /* 17 */  5, /* 18 */  4, /* 19 */  5,
 /* 20 */  6, /* 21 */	7, /* 22 */  6, /* 23 */  7, /* 24 */  4,
 /* 25 */  5, /* 26 */	4, /* 27 */  5, /* 28 */  6, /* 29 */  7,
 /* 30 */  6, /* 31 */	7, /* 32 */  0, /* 33 */  1, /* 34 */  0,
 /* 35 */  1, /* 36 */	2, /* 37 */  3, /* 38 */  2, /* 39 */  3,
 /* 40 */  0, /* 41 */	1, /* 42 */  0, /* 43 */  1, /* 44 */  2,
 /* 45 */  3, /* 46 */	2, /* 47 */  3, /* 48 */  4, /* 49 */  5,
 /* 50 */  4, /* 51 */	5, /* 52 */  6, /* 53 */  7, /* 54 */  6,
 /* 55 */  7, /* 56 */	4, /* 57 */  5, /* 58 */  4, /* 59 */  5,
 /* 60 */  6, /* 61 */	7, /* 62 */  6, /* 63 */  7,
};
#endif
static	int restStops8[] =
{ /* 6 0 */  0x3f,
  /* 5 1 */  0x01,
  /* 4 2 */  0x03,
  /* 3 3 */  0x07,
  /* 2 4 */  0x0f,
  /* 1 5 */  0x1f,
  /* 0 6 */  0x3f,
};
static	int restStops9[] =
{ /* 6 0 */  0x3f,
  /* 5 1 */  0x03,
  /* 4 2 */  0x07,
  /* 3 3 */  0x0f,
  /* 2 4 */  0x1f,
  /* 1 5 */  0x3f,
  /* 0 6 */  0x3f,
};


/*---------------------------------------------------------------------*/
#define BD1200		 1200
#define BD2400		 2400
#define BD4800		 4800
#define BD9600		 9600
#define BD14400 	14400
#define BD19200 	19200
#define BD38400 	38400
#if 0
#define BD1200_75
#define BD75_1200
#endif
#define BDADAPTIVE	    0

/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
#define QUEUESIZE	1024
#define MSIZE		40
#define MODULO		( QUEUESIZE - 1 )
#define SUCC(x) 	(((x)+1)& MODULO )
#define LEER(q) 	( (q)->Qread == (q)->Qwrite )
#define VOLL(q) 	(SUCC((q)->Qwrite)==((q)->Qread))
#define FILL(q) 	(((q)->Qwrite + QUEUESIZE - (q)->Qread ) & MODULO )
#define FREE(q) 	(MODULO - FILL(q))

typedef struct	dQUEUE
{
	unsigned char	 Qdata[ QUEUESIZE ];
	int	Qread;			/* Read  Position		*/
	int	Qwrite; 		/* Write Position		*/
}	DATA_QUEUE;


#define TXDataQinit(t)		t->TX.Qread = t->TX.Qwrite = 0;
#define TXDataLeer(t)		LEER(&t->TX)
#define TXDataFILL(t)		FILL(&t->TX)
#define TXDataFree(t)		FREE(&t->TX)
#define TXDataDEQ1(t)		vDEQUEUE1(&t->TX )
#define TXDataDEQ(t,b,l)	vDEQUEUE( &t->TX, b, l )
#define TXDataENQ(t,b,l)	vENQUEUE( &t->TX, ( unsigned char __far * ) b, l )
#define TXDataENQ1(t,v) 	vENQUEUE1(&t->TX, v)

#define RXDataQinit(t)		t->RX.Qread = t->RX.Qwrite = 0;
#define RXDataLeer(t)		LEER(&t->RX)
#define RXDataFILL(t)		FILL(&t->RX)
#define RXDataFree(t)		FREE(&t->RX)
#define RXDataDEQ1(t)		vDEQUEUE1(&t->RX )
#define RXDataDEQ(t,b,l)	vDEQUEUE( &t->RX, b, l )
#define RXDataENQU(t,b,l)	vENQUEUE( &t->RX, ( unsigned char * ) b, l )
#define RXDataENQ1(t,v) 	vENQUEUE1(&t->RX, v)

#define AQDataQinit(t)		t->AQ.Qread = t->AQ.Qwrite = 0;
#define AQDataLeer(t)		LEER(&t->AQ)
#define AQDataFILL(t)		FILL(&t->AQ)
#define AQDataFree(t)		FREE(&t->AQ)
#define AQDataDEQ1(t)		vDEQUEUE1(&t->AQ )
#define AQDataDEQ(t,b,l)	vDEQUEUE( &t->AQ, b, l )
#define AQDataENQU(t,b,l)	vENQUEUE( &t->AQ, ( unsigned char * ) b, l )
#define AQDataENQ1(t,v) 	vENQUEUE1(&t->AQ, v)




#endif
