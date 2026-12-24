#ifndef FAXQ_H
#define FAXQ_H

/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
#define MAGIC_INUSE	0x19031958
#define LEER(q) 	( (q)->Qread == (q)->Qwrite )

#define QUEUESIZE	( 2 * 1024 )
#define MODULO		(QUEUESIZE-1)
#define FSIZE		(( QUEUESIZE*3) / 4)
#define LSIZE		80
#define SUCC(x) 	(((x)+1)& MODULO )
#define VOLL(q) 	(SUCC((q)->Qwrite)==((q)->Qread))
#define FILL(q) 	(((q)->Qwrite + QUEUESIZE - (q)->Qread ) & MODULO )
#define FREE(q) 	(MODULO - FILL(q))
typedef struct	dQUEUE
{	unsigned char	 Qdata[ QUEUESIZE ];
	int	Qread;			/* Read  Position		*/
	int	Qwrite; 		/* Write Position		*/
}	DATA_QUEUE;


#define LQUEUESIZE	( 64 * 1024 )
#define LMODULO		(LQUEUESIZE-1)
#define LFSIZE		( LQUEUESIZE - 7 * 1024 )
#define LLSIZE		80
#define LSUCC(x) 	(((x)+1)& LMODULO )
#define LVOLL(q) 	(LSUCC((q)->Qwrite)==((q)->Qread))
#define LFILL(q) 	(((q)->Qwrite + LQUEUESIZE - (q)->Qread ) & LMODULO )
#define LFREE(q) 	(LMODULO - LFILL(q))

typedef struct	lQUEUE
{	unsigned char	 Qdata[ LQUEUESIZE ];
	int	Qread;			/* Read  Position		*/
	int	Qwrite; 		/* Write Position		*/
}	LDATA_QUEUE;

/*---------------------------------------------------------------------*/
int	 lENQUEUE	( LDATA_QUEUE *q, unsigned char *buff, int len );
int	 lENQUEUE1	( LDATA_QUEUE *q, int val );
int	 lDEQUEUE	( LDATA_QUEUE *q, unsigned char *buff, int len );
int	 ENQUEUE	( DATA_QUEUE *q, unsigned char  *buff, int len );
int	 ENQUEUE1	( DATA_QUEUE *q, int val );
int	 DEQUEUE	( DATA_QUEUE *q, unsigned char *buff, int len );
int	 DEQUEUE1	( DATA_QUEUE *q );
void DataQinit  ( int bKanal );
void txAnalDEQ32( int bKanal, unsigned char *aux );
int	txDataENQ	( int bKanal, unsigned char  *buff, int len );
int	txDataENQ1	( int bKanal, int val );

/*---------------------------------------------------------------------*/
#define TXDataQinit(t)		t->TX.Qread = t->TX.Qwrite = TXBusy(t->bKanal) = 0;
#define RXDataQinit(t)		t->RX.Qread = t->RX.Qwrite = RXBusy(t->bKanal) = 0;
#define AQDataQinit(t)		t->AQ.Qread = t->AQ.Qwrite = 0;

#define TXDataLeer(t)		LEER(&t->TX)
#define RXDataLeer(t)		LEER(&t->RX)
#define AQDataLeer(t)		LEER(&t->AQ)

#define TXDataFILL(t)		FILL(&t->TX)
#define RXDataFILL(t)		FILL(&t->RX)
#define AQDataFILL(t)		FILL(&t->AQ)

#define TXDataFree(t)		FREE(&t->TX)
#define RXDataFree(t)		FREE(&t->RX)
#define AQDataFree(t)		FREE(&t->AQ)

#define TXDataDEQ1(t)		DEQUEUE1(&t->TX )
#define RXDataDEQ1(t)		DEQUEUE1(&t->RX )
#define AQDataDEQ1(t)		DEQUEUE1(&t->AQ )

#define TXDataDEQ(t,b,l)	DEQUEUE( &t->TX, b, l )
#define RXDataDEQ(t,b,l)	DEQUEUE( &t->RX, b, l )
#define AQDataDEQ(t,b,l)	DEQUEUE( &t->AQ, b, l )

#define TXDataENQU(t,b,l)	ENQUEUE( &t->TX, ( unsigned char  * ) b, l )
#define RXDataENQU(t,b,l)	ENQUEUE( &t->RX, ( unsigned char  * ) b, l )
#define AQDataENQU(t,b,l)	ENQUEUE( &t->AQ, ( unsigned char  * ) b, l )

#define TXDataENQU1(t,v)	ENQUEUE1(&t->TX, v)
#define RXDataENQU1(t,v)	ENQUEUE1(&t->RX, v)
#define AQDataENQU1(t,v)	ENQUEUE1(&t->AQ, v)

/*---------------------------------------------------------------------*/
#define txDataQinit(a)		T30pars[a]->TX.Qread = T30pars[a]->TX.Qwrite = TXBusy(a) = 0;
#define rxDataQinit(a)		T30pars[a]->RX.Qread = T30pars[a]->RX.Qwrite = RXBusy(a) = 0;
#define txDataLeer(a)		LEER(&T30pars[a]->TX)
#define txDataFILL(a)		FILL(&T30pars[a]->TX)
#define txDataFree(a)		FREE(&T30pars[a]->TX)
#define txDataDEQ1(a)		DEQUEUE1(&T30pars[a]->TX )
#define txDataDEQ(a,b,l)	DEQUEUE( &T30pars[a]->TX, b, l )
#define txDataENQU(a,b,l)	ENQUEUE( &T30pars[a]->TX, ( unsigned char  * ) b, l )
#define txDataENQU1(a,v)	ENQUEUE1(&T30pars[a]->TX, v)

#define rxDataLeer(a)		LEER(&T30pars[a]->RX)
#define rxDataFILL(a)		FILL(&T30pars[a]->RX)
#define rxDataFree(a)		FREE(&T30pars[a]->RX)
#define rxDataDEQ1(a)		DEQUEUE1(&T30pars[a]->RX )
#define rxDataDEQ(a,b,l)	DEQUEUE( &T30pars[a]->RX, b, l )
#define rxDataENQ(a,b,l)	ENQUEUE( &T30pars[a]->RX, ( unsigned char  * ) b, l )
#define rxDataENQ1(a,v) 	ENQUEUE1(&T30pars[a]->RX, v)

#define txAnalQinit(a)		T30pars[a]->AQ.Qread = T30pars[a]->AQ.Qwrite = 0;
#define txAnalFill(a)		FILL(&T30pars[a]->AQ)
#define txAnalLeer(a)		LEER(&T30pars[a]->AQ)
#define txAnalQFree(a)		FREE(&T30pars[a]->AQ)
#define txAnalENQ(a,b,l)	ENQUEUE( &T30pars[a]->AQ, ( unsigned char  * ) b, l )
#define txAnalENQ1(a,v) 	ENQUEUE1(&T30pars[a]->AQ, v )
#define txAnalENQbyte(a,v) 	ENQUEUE1(&a->AQ, v )
#define txAnalDEQ(a,b,l)	DEQUEUE( &T30pars[a]->AQ, b, l )
#define txAnalDEQ1(a)		DEQUEUE1(&T30pars[a]->AQ)

#define SQDataQinit(t)		t->SQ.Qread = t->SQ.Qwrite = 0;
#define SQDataDEQ(t,b,l)	lDEQUEUE( &t->SQ, b, l )
#define SQDataENQU(t,b,l)	lENQUEUE( &t->SQ, ( unsigned char  * ) b, l )
#define SQDataENQU1(t,v)	lENQUEUE1(&t->SQ, v)
#define SQDataFILL(t)		LFILL(&t->SQ)
#define SQDataFree(t)		LFREE(&t->SQ)

#endif
