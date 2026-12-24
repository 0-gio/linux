/*=====================================================================*\
	HSCX auf Transparent
\*=====================================================================*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <timer.h>
#include "faxcapi.h"
#include "cap20_pr.h"
#include "modkerne.h"
#include "fdebug.h"
#include "muelaw.h"

extern	unsigned char *PROTOCOL;
#ifdef	FDEBUG
long MAXTIME = 0;
long MAXTIM2 = 0;
#endif

int nMSIZE		 = 0;
int nFIFOSIZE    = 32;

#ifdef RD_B1
TXFAST *tmpTXFAST  = ( TXFAST * ) 0x80000070;
#endif

/*---------------------------------------------------------------------------*\
    DeformatFAXG3Data: this function makes a call in interrupt mode
    Darf nicht parallel zu FormatFAXG3Data aufgerufen werden 
    Rückgabewerte: always 0 except for end of document
    Neu: Count in/out Parameter
\*---------------------------------------------------------------------------*/
int	DeformatFAXG3Data(unsigned int 	bKanal,
			  unsigned char	       *InBuffer,
			  unsigned char __far   *OutBuffer,
			  unsigned int *Count )
{
	T30PARAMS *tp = T30pars[ bKanal ];

#ifdef	FDEBUG
	long t1;
#ifdef ARM_CC
	t1 = us_clock_start();
#else
	t1 = timer_now();
#endif
#endif
	if( !tp ) return 0;
	tp->IRQTimer += *Count;

/*---------------------------------------------------------------------*/
/*---- yLaw nach aLaw Conversion !!! ----------------------------------*/
/*---------------------------------------------------------------------*/
	if( *PROTOCOL == 3 || *PROTOCOL == 5 )
	{ unsigned int i;
	  for( i = 0; i < *Count; i++ )
		InBuffer[i] = y2aPCMtab[ InBuffer[i] ];
	}
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
	if( RX_FUNK[ bKanal ] ) RX_FUNK[ bKanal ]( bKanal, InBuffer, *Count );
	*Count = SQDataDEQ( tp, OutBuffer, 512 ); /* früher *COUNT */

/*---------------------------------------------------------------------*/
/*------- DeTeWe ------------------------------------------------------*/
/*---------------------------------------------------------------------*/
#ifdef DETEWE
	 if( tp->rxONLY )
	 { if( TX_FUNK[ bKanal ] )
	   { FAXG3Direction( 1 );
	     tp->rxONLY = 0;
if( RX_FUNK[ bKanal ] ) debug_KS( bKanal, "***** FullDuplex umschalten nach TXONLY\n" );
else			debug_KS( bKanal, "TXONLY !!\n" );
	   }
	 } else
	 { if( RX_FUNK[ bKanal ] && !SQDataFILL( tp ))
	   { FAXG3Direction( 0 );
	     tp->rxONLY = 1;
if( TX_FUNK[ bKanal ] ) debug_KS( bKanal, "***** FullDuplex umschalten nach RXONLY\n" );
else			debug_KS( bKanal, "RXONLY !!\n" );
	   }
	 }
#endif
/*---------------------------------------------------------------------*/
/*------- DeTeWe ------------------------------------------------------*/
/*---------------------------------------------------------------------*/
#ifdef	FDEBUG
#ifdef ARM_CC
	t1 = us_clock_stop();
#else
	t1 = timer_now() - t1;
#endif
	if( t1 > MAXTIME ) MAXTIME = t1;
#endif
/*----- End of Document -----------------------------------------------*/
	if( !*Count && tp->SFFPageFinished ) return(1);
	return(0);
}
/*---------------------------------------------------------------------------*\
    FormatFAXG3Data: this function makes a call in interrupt mode
    Darf nicht parallel zu DeformatFAXG3Data aufgerufen werden 
    Return values : 0 -> data is available in OutBuff
            1 -> data is available and a new frame is
              required from Layer2
   Neu : Rückgabewerte waren früher 32 resp. 33           
         RequestedLength
\*---------------------------------------------------------------------------*/
int	FormatFAXG3Data ( unsigned int 	bKanal,
			  E1_TXDATA	TxData,
			  unsigned char		*OutBuff,
              unsigned int RequestedLength )
{
	int i;
	unsigned int len;
	T30PARAMS *tp;

#ifdef FDEBUG
  long t1;
#ifdef ARM_CC
	t1 = us_clock_start();
#else
	t1 = timer_now();
#endif
#endif

	if( nMSIZE <= 0 )
	{ nMSIZE    = ( RequestedLength * 3 ) / 2;
	  nFIFOSIZE = RequestedLength;
#if 0
	  memset( tmpTXFAST, 0x12, sizeof( TXFAST ));
	  memset( &tstTXFAST, 0x12, sizeof( TXFAST  ));
#endif
	} 
#if 0
	else	
	  if( memcmp( tmpTXFAST, &tstTXFAST, sizeof( TXFAST))) CA_PUTS( "DA PASSIERTS" );
#endif

	memset( OutBuff,  0xaa, RequestedLength );
	if( !T30pars[ bKanal ] ) return( 0 );
	if( TX_FUNK[ bKanal ] ) TX_FUNK[bKanal]( bKanal );
	tp = T30pars[ bKanal ];
	AQDataDEQ( tp, OutBuff, RequestedLength );
/*---------------------------------------------------------------------*/
/*---- aLaw nach yLaw Conversion !!! ----------------------------------*/
/*---------------------------------------------------------------------*/
	if( *PROTOCOL == 3 || *PROTOCOL == 5 )
	{ unsigned int i;
	  for( i = 0; i < RequestedLength; i++ )
		OutBuff[i] = a2yPCMtab[ OutBuff[i] ];
	}
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
	if( AXDataFree( tp ) )
	  for( i = 0; i < E1_MAX_BUFF; i++ )
	  { if( !TxData[i].Bufferlen ) continue;
	    len = AXDataFree( tp );
	    if( !len ) break;
	    if( TxData[i].Bufferlen < len ) len = TxData[i].Bufferlen;
	    AXDataENQU( tp, TxData[i].pBuffer, len );
	    TxData[i].Bufferlen -= len;
	    TxData[i].pBuffer	+= len;
	  }

#ifdef	FDEBUG
#ifdef ARM_CC
	t1 = us_clock_stop();
#else
	t1 = timer_now() - t1;
#endif
  if( t1 > MAXTIM2 ) MAXTIM2 = t1;
	/*----- OutDebugTx( OutBuff ); -----*/
#endif
	for( i = 0; i < E1_MAX_BUFF; i++ )
	   if( TxData[i].Bufferlen ) return( 0 );
	return( 1 );
}
