/*=====================================================================*\
\*=====================================================================*/
#include "T30Modem.h"
#include "dataq.h"


/*=====================================================================*\
	queued len bytes von Buff ein
	gibt Anzahl der eingequeueten Bytes zurÅck ( <= len )
\*=====================================================================*/
int	ENQUEUE   ( DATA_QUEUE *q, unsigned char *buff, int len )
{
	int free, len1, len2;

	free = FREE(q);
	if( len > free ) { infomsg( "QUEUE voll1" ); len = free; }
	if( !len ) { infomsg(" Queue voll 2" ); return(0); }

	len1 = q->Qwrite + len > QUEUESIZE ? QUEUESIZE - q->Qwrite : len;
	len2 = len - len1;
//if( len <= 0 || len1 <= 0 || len2 < 0 || len > QUEUESIZE )
//{ debug_S( "ENQ Error");
//  return(0);
//}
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
int	SFF_ENQUEUE   ( T3x *tp, unsigned char *buff, int len )
{
	int free, len1, len2;
	//int fill;
	SFF_QUEUE *q = &tp->SFF; 

	//fill = SFF_FILL(q);

	free = SFFFREE(q);

//infomsg( "fill 0x%08x free 0x%08x len ", fill, free );
//infomsg( "q->Qread 0x%08x ", q->Qread );
//infomsg( "q->Qwrite 0x%08x ", q->Qwrite );
////infomsg( "q->Qdata 0x%08x", q->Qdata );
//infomsg( "len 0x%08x\n", len );

	if( len > free ) { infomsg( "SFFQUEUE voll 1\n" ); len = free; }
	if( !len ) { infomsg("SFF Queue voll 2\n" ); return(0); }

	len1 = q->Qwrite + len > SFFQUEUESIZE ? SFFQUEUESIZE - q->Qwrite : len;
	len2 = len - len1;

	memcpy( q->Qdata + q->Qwrite, buff, len1 );
	q->Qwrite = ( q->Qwrite + len1 ) & SFFMODULO;

	if( len2 )
	{ memcpy( q->Qdata + q->Qwrite, buff + len1, len2 );
	  q->Qwrite = ( q->Qwrite + len2 ) & SFFMODULO;
	}
    //infomsg("[T30] enqu write read %d %d \n", q->Qwrite, q->Qread);
	return( len );
}
/*=====================================================================*\
\*=====================================================================*/
int	SFF_ENQUEUE1	( T3x *tp, int val )
{
	SFF_QUEUE *q = &tp->SFF;

	if( SFFVOLL(q) ) { infomsg( "<<SFF full>>" ); return( 0 ); }
	q->Qdata[ q->Qwrite ] = (unsigned char ) val;
	q->Qwrite = SFFSUCC( q->Qwrite );
	return( 1 );
}
/*=====================================================================*\
\*=====================================================================*/
int	ENQUEUE1  ( DATA_QUEUE *q, int val )
{

	if( VOLL(q) ) { infomsg( "<<full %d free %d>>", FILL( q ), FREE( q ) ); return( 0 ); }
	

	q->Qdata[ q->Qwrite ] = (unsigned char ) val;
	q->Qwrite = SUCC( q->Qwrite );

	return( 1 );
}
/*=====================================================================*\
\*=====================================================================*/
int	HENQUEUE1  ( HDLC_QUEUE *q, int val )
{
	if( HVOLL(q) ) { infomsg( "<<Hfull>>" ); return( 0 ); }
	q->Qdata[ q->Qwrite ] = (unsigned char ) val;
	q->Qwrite = HSUCC( q->Qwrite );
	return( 1 );
}
/*=====================================================================*\
enqueued 1 short
\*=====================================================================*/
int	ENQUEUE2  ( DATA_QUEUE *q, int val )
{
#if ROBUST_ENDIANESS
	{
		unsigned short	arrShort[1];
		unsigned char *	pByte			= (unsigned char *)arrShort;

		arrShort[0]	= (unsigned short)( val & 0x0000ffff );
		ENQUEUE1( q, pByte[0] );
		ENQUEUE1( q, pByte[1] );
	}
#else
	ENQUEUE1( q, ( val      ) & 0x0ff );
	ENQUEUE1( q, ( val >> 8 ) & 0x0ff );
#endif


	//ENQUEUE1( q, ( val >> 8 ) & 0x0ff );
	//ENQUEUE1( q, ( val      ) & 0x0ff );

	return 2;
}
/*=====================================================================*\
	dequeued 1 Byte
	return : dequeued Byte
		 -1 wenn Queue leer
\*=====================================================================*/
int	DEQUEUE1  ( DATA_QUEUE *q )
{
	int deq;

	if( LEER(q) ) return( -1 );
	deq = q->Qdata[ q->Qread ] & 0x0ff;
	q->Qread = SUCC( q->Qread );
	return( deq );
}
/*=====================================================================*\
	Queue Typ 2
\*=====================================================================*/
int	HDEQUEUE1  ( HDLC_QUEUE *q )
{
	int deq;

	if( LEER(q) ) return( -1 );
	deq = q->Qdata[ q->Qread ] & 0x0ff;
	q->Qread = HSUCC( q->Qread );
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
	dequeued len Bytes
\*=====================================================================*/
int	SFF_DEQUEUE	( T3x *tp, unsigned char *buff, int len )
{
	SFF_QUEUE *q = &tp->SFF;
	int	i, len1, len2;

/*---------------------------------------------------------------------*/
	i = SFF_FILL(q);
    //infomsg("len %d %d \n ",len, i);
	if( len > i ) len = i;
	if( !len ) return(0);
	len1 = q->Qread + len > SFFQUEUESIZE ? SFFQUEUESIZE - q->Qread : len;
	len2 = len - len1;
    //infomsg("len %d %d \n",len, len1);
	memcpy( buff, q->Qdata + q->Qread, len1 );


	q->Qread = ( q->Qread + len1 ) & SFFMODULO;

	if( len2 )
	{ memcpy( buff + len1, q->Qdata + q->Qread, len2 );
	  q->Qread = ( q->Qread + len2 ) & SFFMODULO;
	}

	return( len );
}




int	SFF_DEQUEUE1( T3x *tp )
{
	SFF_QUEUE *q = &tp->SFF;
	int deq;

	if( LEER(q) ) 
	{
		assert( 0 );
		return( -1 );
	}
	deq = q->Qdata[ q->Qread ] & 0x0ff;
	q->Qread = SFFSUCC( q->Qread );
	
	return( deq );
}



static int QS_GetSize( const SQStatus * s )
{
	return s->size;
}

static void QS_Print( const SQStatus * s )
{
	infomsg( "    " );
	infomsg( s->name );
	infomsg( " fill %d", s->GetFill( s ));
	infomsg( " free %d", s->GetFree( s ));
	infomsg( " sat %d\n", s->IsSat( s ));

}

static int QS_BIsSaturated( const SQStatus * s )
{
	int bIsSat	= ( s->GetFill( s ) >= s->setpoint );
	return bIsSat;
}

static int QS_SFF_GetFillLevel( const SQStatus * s )
{
	return SFF_FILL( &s->tp->SFF );
}

static int QS_SFF_GetFree( const SQStatus * s )
{
	return SFFFREE( &s->tp->SFF );
}




static int QS_TXData_GetFillLevel( const SQStatus * s )
{
	return TXDataFILL( s->tp );
}

static int QS_TXData_GetFree( const SQStatus * s )
{
	return TXDataFree( s->tp );
}


static int QS_AQData_GetFillLevel( const SQStatus * s )
{
	return AQDataFILL( s->tp );
}

static int QS_AQData_GetFree( const SQStatus * s )
{
	return AQDataFree( s->tp );
}

static void Init_QStatus( SQStatus * q, T3x * tp, int size, int setpoint, const char * name,
							FP_Fill GetFill, FP_GetFree GetFree )
{
	q->tp				= tp;
	q->size				= size;
	q->setpoint			= setpoint;
	q->name				= name;
	q->GetSize			= QS_GetSize;
	q->GetFill			= GetFill;
	q->GetFree			= GetFree;
	q->IsSat			= QS_BIsSaturated;
	q->Print			= QS_Print;
}



static int FC_SffQ_BIsSaturated( const SFlowControl * p )
{
	return p->sffQ.IsSat( &p->sffQ );
}

static int FC_TxQ_BIsSaturated( const SFlowControl * p )
{
	return p->TxQ.IsSat( &p->TxQ );
}


static int FC_AQ_BIsSaturated( const SFlowControl * p )
{
	return p->AQ.IsSat( &p->AQ );
}



void SFlowControl_Init( T3x * tp )
{
	SFlowControl * p	= tp->pFlowCtrl;
	Init_QStatus( &p->sffQ,	tp,	SFFQUEUESIZE,	SFFQUEUE_SETPOINT,		"SFF-Q",	QS_SFF_GetFillLevel,	QS_SFF_GetFree );
	Init_QStatus( &p->TxQ,	tp,	QUEUESIZE,		TXDATAQUEUE_SETPOINT,	"TxData-Q", QS_TXData_GetFillLevel,	QS_TXData_GetFree );
	Init_QStatus( &p->AQ,	tp,	QUEUESIZE,		AQ_SETPOINT,			"AQ",		QS_AQData_GetFillLevel,	QS_AQData_GetFree );

	p->SffQ_BIsSaturated	= FC_SffQ_BIsSaturated;
	p->TxQ_IsSaturated		= FC_TxQ_BIsSaturated;
	p->AQ_BIsSaturated		= FC_AQ_BIsSaturated;

	p->bSFFComplete			= 0;
}

void SFlowControl_Print( SFlowControl * p )
{
	PrintMarker();
	p->sffQ.Print(	&p->sffQ );
	p->TxQ.Print(	&p->TxQ );
	p->AQ.Print(	&p->AQ );
}




