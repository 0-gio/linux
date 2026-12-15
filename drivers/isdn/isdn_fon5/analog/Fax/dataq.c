/*=====================================================================*\
\*=====================================================================*/
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "faxcapi.h"
#include "globals.h"
#include "modkerne.h"
#include "fdebug.h"

/*=====================================================================*\
\*=====================================================================*/
void	DataQinit	( int bKanal )
{
	T30pars[bKanal]->AQ.Qread = T30pars[bKanal]->AQ.Qwrite = 0;
	T30pars[bKanal]->TX.Qread = T30pars[bKanal]->TX.Qwrite = 0;
	T30pars[bKanal]->RX.Qread = T30pars[bKanal]->RX.Qwrite = 0;
	TXBusy(bKanal) = 0;
	RXBusy(bKanal) = 0;
}
/*=====================================================================*\
\*=====================================================================*/
int	TXDataENQ	( T30PARAMS *tp, unsigned char *buff, int len )
{
	TXBusy( tp->bKanal )  = 1;
	return( TXDataENQU( tp, buff, len ));
}
/*=====================================================================*\
\*=====================================================================*/
int	TXDataENQ1	( T30PARAMS *tp, int val )
{
	TXBusy( tp->bKanal )  = 1;
	return( TXDataENQU1( tp, val ));
}
/*=====================================================================*\
	queued len bytes von Buff ein
	gibt Anzahl der eingequeueten Bytes zurÅck ( <= len )
\*=====================================================================*/
int	ENQUEUE   ( DATA_QUEUE *q, unsigned char __far *buff, int len )
{
	int free, len1, len2;

	free = FREE(q);
	if( len > free ) len = free;
	if( !len ) return(0);

	len1 = q->Qwrite + len > QUEUESIZE ? QUEUESIZE - q->Qwrite : len;
	len2 = len - len1;
if( len <= 0 || len1 <= 0 || len2 < 0 || len > QUEUESIZE )
{ debug_S( "ENQ Error");
  return(0);
}
	memcpy( q->Qdata + q->Qwrite, buff, len1 );
	q->Qwrite = ( q->Qwrite + len1 ) & MODULO;

	if( len2 )
	{ memcpy( q->Qdata + q->Qwrite, buff + len1, len2 );
	  q->Qwrite = ( q->Qwrite + len2 ) & MODULO;
	}

	return( len );
}
/*=====================================================================*\
\*=====================================================================*/
int	lENQUEUE   ( LDATA_QUEUE *q, unsigned char __far *buff, int len )
{
	int free, len1, len2;

	free = LFREE(q);
	if( len > free ) len = free;
	if( !len ) return(0);

	len1 = q->Qwrite + len > LQUEUESIZE ? LQUEUESIZE - q->Qwrite : len;
	len2 = len - len1;
	memcpy( q->Qdata + q->Qwrite, buff, len1 );
	q->Qwrite = ( q->Qwrite + len1 ) & LMODULO;

	if( len2 )
	{ memcpy( q->Qdata + q->Qwrite, buff + len1, len2 );
	  q->Qwrite = ( q->Qwrite + len2 ) & LMODULO;
	}

	return( len );
}
/*=====================================================================*\
\*=====================================================================*/
int	ENQUEUE1  ( DATA_QUEUE *q, int val )
{
	if( VOLL(q) ) return( 0 );
	q->Qdata[ q->Qwrite ] = (unsigned char ) val;
	q->Qwrite = SUCC( q->Qwrite );
	return( 1 );
}
/*=====================================================================*\
\*=====================================================================*/
int	lENQUEUE1  ( LDATA_QUEUE *q, int val )
{
	if( LVOLL(q) ) return( 0 );
	q->Qdata[ q->Qwrite ] = ( unsigned char ) val;
	q->Qwrite = LSUCC( q->Qwrite );
	return( 1 );
}
/*=====================================================================*\
	dequeued 1 Byte
	return : dequeued Byte
		 -1 wenn Queue leer
\*=====================================================================*/
int	DEQUEUE1  ( DATA_QUEUE *q )
{
	int deq;

/*---------------------------------------------------------------------*/
	if( LEER(q) ) return( -1 );
	deq = q->Qdata[ q->Qread ] & 0x0ff;
	q->Qread = SUCC( q->Qread );
	return( deq );
}
/*=====================================================================*\
	dequeued len Bytes
\*=====================================================================*/
int	DEQUEUE ( DATA_QUEUE *q, unsigned char *buff, int len )
{
	int	i, len1, len2;

/*---------------------------------------------------------------------*/
	i = FILL(q);
	if( len > i ) len = i;
	if( !len ) return(0);
	len1 = q->Qread + len > QUEUESIZE ? QUEUESIZE - q->Qread : len;
	len2 = len - len1;

	memcpy( buff, q->Qdata + q->Qread, len1 );
	q->Qread = ( q->Qread + len1 ) & MODULO;

	if( len2 )
	{ memcpy( buff + len1, q->Qdata + q->Qread, len2 );
	  q->Qread = ( q->Qread + len2 ) & MODULO;
	}
	return( len );
}
/*=====================================================================*\
	ldequeued len Bytes
\*=====================================================================*/
int	lDEQUEUE ( LDATA_QUEUE *q, unsigned char *buff, int len )
{
	int	i, len1, len2;

/*---------------------------------------------------------------------*/
	i = LFILL(q);
	if( len > i ) len = i;
	if( !len ) return(0);
	len1 = q->Qread + len > LQUEUESIZE ? LQUEUESIZE - q->Qread : len;
	len2 = len - len1;

	memcpy( buff, q->Qdata + q->Qread, len1 );
	q->Qread = ( q->Qread + len1 ) & LMODULO;

	if( len2 )
	{ memcpy( buff + len1, q->Qdata + q->Qread, len2 );
	  q->Qread = ( q->Qread + len2 ) & LMODULO;
	}
	return( len );
}
