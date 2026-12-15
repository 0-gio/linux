/*=====================================================================*\
\*=====================================================================*/
#ifndef MODEM_H
#define MODEM_H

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
#define QUEUESIZE	2048
/*#define MSIZE		40 */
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
