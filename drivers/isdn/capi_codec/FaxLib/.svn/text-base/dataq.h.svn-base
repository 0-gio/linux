#ifndef DATAQ_H
#define DATAQ_H

#ifndef NOEXPORT
#define NOEXPORT
#endif

/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
#define LEER(q) 	( (q)->Qread == (q)->Qwrite )

#define SFFQUEUESIZE  ( 32 * 1024 )
#define SFFQUEUE_SETPOINT		( 24 * 1024 )		// we intend to keep the sff queue filled to this level
#define SFFQUEUE_SETPOINT_FOR_HEADER	(  1 * 1024 )		// if the Tx data queue is filled to this level, we can read 
															//  the header of the first page		
#define QUEUESIZE	  (  4 * 1024 )
#define TXDATAQUEUE_SETPOINT	( 1500 )	// we intend to keep the tx data queue filled to this level
#define AQUEUE_SETPOINT			( 1046 )	// we intend to keep the tx data queue filled to this level

#define HQUEUESIZE ( 256 )

#define MODULO		(QUEUESIZE-1)
#define HMODULO		(HQUEUESIZE-1)
#define SFFMODULO	(SFFQUEUESIZE-1)

#define FSIZE		(( QUEUESIZE*3) / 4)
#define LSIZE		80

#define SUCC(x) 	(((x)+1)& MODULO )
#define HSUCC(x) 	(((x)+1)& HMODULO )
#define SFFSUCC(x) 	(((x)+1)& SFFMODULO )

#define VOLL(q) 	(SUCC((q)->Qwrite)==((q)->Qread))
#define HVOLL(q) 	(HSUCC((q)->Qwrite)==((q)->Qread))
#define SFFVOLL(q) 	(SFFSUCC((q)->Qwrite)==((q)->Qread))

#define FILL(q) 	(((q)->Qwrite +    QUEUESIZE - (q)->Qread ) &    MODULO )
#define HFILL(q) 	(((q)->Qwrite +   HQUEUESIZE - (q)->Qread ) &   HMODULO )
#define SFF_FILL(q)	(((q)->Qwrite + SFFQUEUESIZE - (q)->Qread ) & SFFMODULO )

#define FREE(q) 	(   MODULO -     FILL(q))
#define HFREE(q) 	(  HMODULO -    HFILL(q))
#define SFFFREE(q) 	(SFFMODULO - SFF_FILL(q))

/*---------------------------------------------------------------------*/
typedef struct	dQUEUE
{	unsigned char	 Qdata[ QUEUESIZE ];
	int	Qread;			/* Read  Position		*/
	int	Qwrite; 		/* Write Position		*/
}	DATA_QUEUE;
/*---------------------------------------------------------------------*/
typedef struct	hQUEUE
{	unsigned char	 Qdata[ HQUEUESIZE ];
	int	Qread;			/* Read  Position		*/
	int	Qwrite; 		/* Write Position		*/
}	HDLC_QUEUE;
/*----- SFF Queue -----------------------------------------------------*/
typedef struct	sffQUEUE
{	unsigned char	 Qdata[ SFFQUEUESIZE ];
	int	Qread;			/* Read  Position		*/
	int	Qwrite; 		/* Write Position		*/
}	SFF_QUEUE;


struct T3x_;

/*---------------------------------------------------------------------*/
int	ENQUEUE		( DATA_QUEUE  *q, unsigned char  *buff, int len );
int	SFF_ENQUEUE	( struct T3x_ *tp, unsigned char  *buff, int len );

int	ENQUEUE1	( DATA_QUEUE *q, int val );
int	HENQUEUE1	( HDLC_QUEUE *q, int val );
int	SFF_ENQUEUE1( struct T3x_ *tp, int val );

int	ENQUEUE2	( DATA_QUEUE *q, int val );

int	DEQUEUE		( DATA_QUEUE *q, unsigned char *buff, int len );
int	SFF_DEQUEUE	( struct T3x_ *tp, unsigned char *buff, int len );
int	SFF_DEQUEUE1( struct T3x_ *tp );

int	DEQUEUE1	( DATA_QUEUE *q );
int	HDEQUEUE1	( HDLC_QUEUE *q );

/*---------------------------------------------------------------------*/
#define TXDataQinit(t)		t->TX.Qread = t->TX.Qwrite = 0; 
#define RXDataQinit(t)		t->RX.Qread = t->RX.Qwrite = 0; 
#define AQDataQinit(t)		t->AQ.Qread = t->AQ.Qwrite = 0; 
#define HDLCDataQinit(t)	t->HDLC.Qread = t->HDLC.Qwrite = 0; 
#define SFFDataQinit(t)		t->SFF.Qread  = t->SFF.Qwrite  = 0; 

#define TXDataLeer(t)		LEER(&t->TX)
#define RXDataLeer(t)		LEER(&t->RX)
#define AQDataLeer(t)		LEER(&t->AQ)

#define TXDataFILL(t)		FILL(&t->TX)
#define RXDataFILL(t)		FILL(&t->RX)
#define AQDataFILL(t)		FILL(&t->AQ)
#define HDLCDataFILL(t)		HFILL(&t->HDLC)

#define TXDataFree(t)		FREE(&t->TX)
#define RXDataFree(t)		FREE(&t->RX)
#define AQDataFree(t)		FREE(&t->AQ)

#define TXDataDEQ1(t)		DEQUEUE1(&t->TX )
#define RXDataDEQ1(t)		DEQUEUE1(&t->RX )
#define AQDataDEQ1(t)		DEQUEUE1(&t->AQ )
#define HDLC_DEQ1(t)		HDEQUEUE1(&t->HDLC )

#define TXDataDEQ(t,b,l)	DEQUEUE( &t->TX, b, l )
#define RXDataDEQ(t,b,l)	DEQUEUE( &t->RX, b, l )
#define AQDataDEQ(t,b,l)	DEQUEUE( &t->AQ, b, l )

#define TXDataENQU(t,b,l)	ENQUEUE( &t->TX, ( unsigned char  * ) b, l )
//#define TXDataENQU(t,b,l)	{ ENQUEUE( &t->TX, ( unsigned char  * ) b, l ); infomsg( "?" ); }
#define RXDataENQU(t,b,l)	ENQUEUE( &t->RX, ( unsigned char  * ) b, l )
#define AQDataENQU(t,b,l)	ENQUEUE( &t->AQ, ( unsigned char  * ) b, l )

#define TXDataENQU1(t,v)	ENQUEUE1(&t->TX, v)
//#define TXDataENQU1(t,v)	{ ENQUEUE1(&t->TX, v) ; infomsg( "_%d", FILL( &t->TX ) ); }
#define RXDataENQU1(t,v)	ENQUEUE1(&t->RX, v)
#define AQDataENQU1(t,v)	ENQUEUE1(&t->AQ, v)
#define HDLC_ENQU1(t,v)		HENQUEUE1(&t->HDLC, v)

#define txAnalENQ(a,b,l)	ENQUEUE( &a->AQ, ( unsigned char  * ) b, l * 2 )
#define txAnalENQshort(a,b)	ENQUEUE2( &a->AQ, b )
#endif
