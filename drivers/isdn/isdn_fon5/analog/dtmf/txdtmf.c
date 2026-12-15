/*=====================================================================*\
		       DTMF Transmitter :
\*=====================================================================*/
/*--- #include <stdio.h> ---*/
#if defined(__linux__)
#include <linux/string.h>
#else
#include <string.h>
#endif
#include "globals.h"
#include "cdtmf.h"
#include "txdtmf.h"
#include "muelaw.h"
#include "revbyte.h"
#include "fdebug.h"

/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
#define QUEUESIZE	256
#define MODULO		( QUEUESIZE - 1 )
#define SUCC(x) 	(((x)+1)& MODULO )
#define LEER(q) 	( (q)->Qread == (q)->Qwrite )
#define VOLL(q) 	(SUCC((q)->Qwrite)==((q)->Qread))
#define FILL(q) 	(((q)->Qwrite + QUEUESIZE - (q)->Qread ) & MODULO )
#define FREE(q) 	(MODULO - FILL(q))

#define TXFill(t)	FILL(&(t->TXQ))
#define TXEnq1(t,c)	dtmfENQUEUE1(&(t->TXQ), (c))
#define TXEnq2(t,c)	dtmfENQUEUEshort(&(t->TXQ), ((unsigned char *) c))

#define TXDeq(t,b,l)	dtmfDEQUEUE(&(t->TXQ),(b),(l))
#define TXDeq1(t)	dtmfDEQUEUE1(&((t)->TXQ) )

#define RXFill(t)	FILL(&(t->RXQ))
#define RXLeer(t)	LEER(&((t)->RXQ))
#define RXEnq(t,b,l)	dtmfENQUEUE(&((t)->RXQ),(b),(l))
#define RXEnq1(t,c)	dtmfENQUEUE1(&(t->RXQ), (c))
#define RXDeq1(t)	dtmfDEQUEUE1(&((t)->RXQ) )

typedef struct	dQUEUE
{
	unsigned char	 Qdata[ QUEUESIZE ];
	int	Qread;			/* Read  Position		*/
	int	Qwrite; 		/* Write Position		*/
}	DATA_QUEUE;

typedef struct TXDTMF
{
	int aLaw;
	int	TabIndexH;
	int	TabIndexL;
	int	StepL, StepH;
	int	ToneDuration, GapDuration;
	long	Count;
	int	Remain;
	int	DataLength;
	int	state;
	int Linear;
	int	inUse;
	DATA_QUEUE RXQ, TXQ;
}	TXDTMF;

/*---------------------------------------------------------------------*/
/*----- PROTOTYPES ----------------------------------------------------*/
/*---------------------------------------------------------------------*/
static	int	dtmfDEQUEUE1	( DATA_QUEUE *q );
static	int	dtmfENQUEUE1	( DATA_QUEUE *q, int val );
static	int	dtmfENQUEUEshort( DATA_QUEUE *q, unsigned char *val );
static	int	dtmfDEQUEUE	( DATA_QUEUE *q, unsigned char *b, int len );

/*---------------------------------------------------------------------*/
/*----- STATICS -------------------------------------------------------*/
/*---------------------------------------------------------------------*/
static	TXDTMF	txDTMFs[ MAX_CHANNELS ];

/*=====================================================================*\
\*=====================================================================*/
static	int	PCMgen	( int iVal )
{
	int sign, seg, off;

/*---------------------------------------------------------------------*/
	if( iVal < 0 )
	{ sign = 0x0;
	  iVal = ~iVal;
  	} else sign = 0x80;

/*---------------------------------------------------------------------*/
	       if( iVal >= 2048 )
	{ seg = 7 << 4; off = ( iVal >> 7 ) & 0x0f;
	} else if( iVal >= 1024 )
	{ seg = 6 << 4; off = ( iVal >> 6 ) & 0x0f;
	} else if( iVal >=  512 )
	{ seg = 5 << 4; off = ( iVal >> 5 ) & 0x0f;
	} else if( iVal >=  256 )
	{ seg = 4 << 4; off = ( iVal >> 4 ) & 0x0f;
	} else if( iVal >=  128 )
	{ seg = 3 << 4; off = ( iVal >> 3 ) & 0x0f;
	} else if( iVal >=   64 )
	{ seg = 2 << 4; off = ( iVal >> 2 ) & 0x0f;
	} else if( iVal >=  32 )
	{ seg = 1 << 4; off = ( iVal >> 1 ) & 0x0f;
	} else if( iVal > 0 )
	{ seg = 0; off = ( iVal >> 1 ) & 0x0f;
	} else 
	{ seg = off = 0;
	}

#ifdef RD_B1
	iVal = sign | seg  | off;
#ifdef _3L
	asm{  ldl iVal; ldc 8; bitrevnbits; stl iVal; }
#else
	__asm{	ldl iVal; ldc 8; bitrevnbits; stl iVal; }
#endif
#else
	iVal = REVBYTE[ sign | seg | off ];
#endif
	return( iVal ^ 0x0aa );
}
/*=====================================================================*\
	Aufruf aus E1 IRQ Handler
	return value != 0 if 32 bytes are ready in DTMFData
\*=====================================================================*/
unsigned int	DTMF_TxHandler  ( 
                unsigned int bKanal, 
                unsigned char *DTMFData, 
                unsigned int RequestedLength )
{
	TXDTMF	*TxV = &txDTMFs[ bKanal ];
	short	val;
/*---------------------------------------------------------------------*/
	if( !TxV->inUse ) return(0);
	switch( TxV->state )
	{
/*---------------------------------------------------------------------*/
	  case 0 : /* Auf Zeichen Warten */
		if( RXLeer( TxV )) break;
		switch( RXDeq1( TxV ) )
		{ case '1': TxV->StepL = 70; TxV->StepH = 121; break;
		  case '2': TxV->StepL = 70; TxV->StepH = 133; break;
		  case '3': TxV->StepL = 70; TxV->StepH = 148; break;
		  case 'A': TxV->StepL = 70; TxV->StepH = 163; break;

		  case '4': TxV->StepL = 77; TxV->StepH = 121; break;
		  case '5': TxV->StepL = 77; TxV->StepH = 133; break;
		  case '6': TxV->StepL = 77; TxV->StepH = 148; break;
		  case 'B': TxV->StepL = 77; TxV->StepH = 163; break;

		  case '7': TxV->StepL = 85; TxV->StepH = 121; break;
		  case '8': TxV->StepL = 85; TxV->StepH = 133; break;
		  case '9': TxV->StepL = 85; TxV->StepH = 148; break;
		  case 'C': TxV->StepL = 85; TxV->StepH = 163; break;

		  case '*': TxV->StepL = 94; TxV->StepH = 121; break;
		  case '0': TxV->StepL = 94; TxV->StepH = 133; break;
		  case '#': TxV->StepL = 94; TxV->StepH = 148; break;
		  case 'D': TxV->StepL = 94; TxV->StepH = 163; break;
		  default : goto GOON;
		}
		TxV->DataLength = TxV->ToneDuration;
		TxV->TabIndexL	= 0;
		TxV->TabIndexH	= 0;
		TxV->state	= 1; /* kein Break */

/*---------------------------------------------------------------------*/
	  case 1 :  /* Character senden */
		while( TxV->DataLength )
		{ if( TXFill( TxV ) > (int) RequestedLength )
		    goto GOON;
		  val = (short)( sinDTMF[TxV->TabIndexL] + sinDTMF[TxV->TabIndexH] );
		  if( TxV->Linear )
		  {
			  val <<= 3; TXEnq2( TxV, &val );
		  }
		  else	TXEnq1( TxV, PCMgen( (int) val ));
		  TxV->TabIndexL += TxV->StepL;
		  TxV->TabIndexH += TxV->StepH;
		  TxV->DataLength--;
		  if(TxV->TabIndexH >= _MAX_SINDEX) TxV->TabIndexH -= _MAX_SINDEX;
		  if(TxV->TabIndexL >= _MAX_SINDEX) TxV->TabIndexL -= _MAX_SINDEX;
		}

		TxV->DataLength = TxV->GapDuration;
		TxV->state = 2;

/*---------------------------------------------------------------------*/
	  case 2 :  /* RUHE */
		while( TxV->DataLength )
		{ if( TXFill( TxV ) > (int)RequestedLength ) goto GOON;
		TXEnq1( TxV, TxV->Linear? 0x00 : 0xaa );
		  TxV->DataLength--;
		}
		TxV->state	= 0;
	  default: break;
	}

/*---------------------------------------------------------------------*/
GOON :	
	memset( DTMFData, TxV->Linear ? 0 : 0xaa, RequestedLength );
	if( !TXDeq( TxV, DTMFData, RequestedLength )) return 0;
	if( !TxV->Linear && !TxV->aLaw )
	{ int i;
	  for( i = 0; i < (int)RequestedLength; i++ )
		DTMFData[i] = y2aPCMtab[ DTMFData[i] ];
	}

	return RequestedLength;
}
/*=====================================================================*\
	dequeued 1 Byte
	return : dequeued Byte
		 -1 wenn Queue leer
\*=====================================================================*/
static	int	dtmfDEQUEUE1	( DATA_QUEUE *q )
{
	int deq;

	if( LEER(q) ) return( -1 );
	deq = q->Qdata[ q->Qread ] & 0x0ff;
	q->Qread = SUCC( q->Qread );
	return( deq );
}
/*=====================================================================*\
\*=====================================================================*/
static	int	dtmfENQUEUE1	( DATA_QUEUE *q, int val )
{
	if( VOLL(q) ) return( 0 );
	q->Qdata[ q->Qwrite ] = ( unsigned char ) val;
	q->Qwrite = SUCC( q->Qwrite );
	return( 1 );
}
/*=====================================================================*\
\*=====================================================================*/
static	int	dtmfENQUEUEshort	( DATA_QUEUE *q, unsigned char *val )
{
	if( VOLL(q) ) return( 0 );
	q->Qdata[ q->Qwrite ] = *val++;
	q->Qwrite = SUCC( q->Qwrite );

	if( VOLL(q) ) return( 0 );
	q->Qdata[ q->Qwrite ] = *val++;
	q->Qwrite = SUCC( q->Qwrite );
	return( 1 );
}
/*=====================================================================*\
	dequeued len Bytes
\*=====================================================================*/
static	int	dtmfDEQUEUE	( DATA_QUEUE *q, unsigned char *buff, int len )
{
	int	i, len1, len2;

/*---------------------------------------------------------------------*/
	i = FILL(q);
	if( len > i ) len = i;
	if( !len ) return(0);
	len1 = q->Qread + len > QUEUESIZE ? QUEUESIZE - q->Qread : len;
	len2 = len - len1;
if( len <= 0 || len1 <= 0 || len2 < 0 || len > QUEUESIZE )
{  return(0);
}
	memcpy( buff, q->Qdata + q->Qread, len1 );
	q->Qread = ( q->Qread + len1 ) & MODULO;

	if( len2 )
	{ memcpy( buff + len1, q->Qdata + q->Qread, len2 );
	  q->Qread = ( q->Qread + len2 ) & MODULO;
	}
	return( len );
}
/*=====================================================================*\
	queued len bytes von Buff ein
	gibt Anzahl der eingequeueten Bytes zurÅck ( <= len )
\*=====================================================================*/
static	int	dtmfENQUEUE	( DATA_QUEUE *q, unsigned char *buff, int len )
{
	int free, len1, len2;

	free = FREE(q);
	if( len > free ) len = free;
	if( !len ) return(0);

	len1 = q->Qwrite + len > QUEUESIZE ? QUEUESIZE - q->Qwrite : len;
	len2 = len - len1;
if( len <= 0 || len1 <= 0 || len2 < 0 || len > QUEUESIZE )
{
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
int	txDTMF	( int bKanal, int ToneDuration,  int GapDuration,
		  unsigned char *Chars, int len )
{
	int	qlen;
	TXDTMF	*TxV = &txDTMFs[ bKanal ];

/*----- Umrechnung ms in 8khz samples ---------------------------------*/
	if( !ToneDuration ) ToneDuration = 40; /* default */
	if( !GapDuration  ) GapDuration  = 40; /* default */
	TxV->ToneDuration = ToneDuration * 8;
	TxV->GapDuration  = GapDuration  * 8;	
	qlen = RXEnq( TxV, Chars, len );
	TxV->inUse = 1;
	return( qlen ? 0 : 1 );
}
/*=====================================================================*\
\*=====================================================================*/
void	txDTMFinit	( int bKanal, int aLaw )
{
	memset( &txDTMFs[ bKanal ], 0, sizeof( TXDTMF ));
	if( aLaw == 2)	txDTMFs[ bKanal ].Linear = 1;
	else			txDTMFs[ bKanal ].aLaw  = aLaw;

}
/*=====================================================================*\
\*=====================================================================*/
void	txDTMFinitALL	()
{
	memset( txDTMFs, 0, sizeof( TXDTMF ) * MAX_CHANNELS );
}
