/*=====================================================================*\
	HSCX auf Transparent
\*=====================================================================*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "faxcapi.h"
#include "modkerne.h"
#include "fdebug.h"
#include "muelaw.h"

#ifdef	FDEBUG
long MAXTIME = 0;
long MAXTIM2 = 0;
#endif

int nMSIZE		 = 0;
int nFIFOSIZE    = 8000;

/*---------------------------------------------------------------------------*\
früher :
    FAX_RxHandler: this function makes a call in interrupt mode
    Darf nicht parallel zu FormatFAXG3Data aufgerufen werden 
    Rückgabewerte: always 0 except for end of document
    Neu: Count in/out Parameter
unsigned int FAX_RxHandler(	unsigned int 	bKanal,
				unsigned char	*InBuffer,
				unsigned char __far   *OutBuffer,
				unsigned int	*Count )


  ------------------------------------------------------------------------------------- 
    Parameter:
        BChan    B-Kanal
        InBuffer Empfangsdatenpuffer, Anzahl der Bytes in Count
        Count     - die Anzahl der Input Bytes muss ein Vielfaches von 32 sein
                    ( n * 32 , n = 1...16 )
                  - die Anzahl darf auf keinen Fall mehr als 512 Bytes betragen
                  - die Anzahl muss während einer Verbindung konstant bleiben
    Achtung:
        Kann auch nach Fax-Ende aufgerufen werden. Fax wirft Daten weg.
        Interrupt-Kontext!!!!!!!
\*-------------------------------------------------------------------------------------*/
void FAX_RxIrqHandler
     ( unsigned int          bKanal,
       unsigned char         *InBuffer,
       unsigned int          Count
     )

{
	T30PARAMS *tp = T30pars[ bKanal ];
	unsigned int i;
#ifdef	FDEBUG
	long t1;
	t1 = CA_MSEC();
#endif

	if( !tp ) return;
	tp->IRQTimer += Count;
    nFIFOSIZE = Count;

/*---------------------------------------------------------------------*/
/*---- yLaw nach aLaw Conversion !!! ----------------------------------*/
/*---------------------------------------------------------------------*/
	if( !tp->aLaw )
	{  for( i = 0; i < Count; i++ )
		InBuffer[i] = y2aPCMtab[ InBuffer[i] ];
	}
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
	if( RX_FUNK[ bKanal ] ) RX_FUNK[ bKanal ]( bKanal, InBuffer, Count );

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
	t1 = CA_MSEC() - t1;
	if( t1 > MAXTIME ) MAXTIME = t1;
#endif
}
/*-------------------------------------------------------------------------------------*\
    Parameter:
        BChan          B-Kanal
        OutBuffer      Buffer für die zu sendenden Daten (wird von Funktion gefüllt)
        RequestedBytes Anzahl der Bytes die in dem OutBuffer abzulegen sind
                       (32 <= RequestedBytes <= MinTxSize, siehe _Open/_ProtocolTest)
    Achtung:
        Interrupt-Kontext!!!!!!!
\*-------------------------------------------------------------------------------------*/
/*---------------------------------------------------------------------------*\
früher :
    FAX_TxHandler: this function makes a call in interrupt mode
    Darf nicht parallel zu DeformatFAXG3Data aufgerufen werden 
    Return values : 0 -> data is available in OutBuff
            1 -> data is available and a new frame is
              required from Layer2
   Neu : Rückgabewerte waren früher 32 resp. 33           
         RequestedLength
unsigned int FAX_TxHandler( unsigned int 	bKanal,
							E1_TXDATA		TxData,
							unsigned char	*OutBuff,
							unsigned int	RequestedLength )
\*---------------------------------------------------------------------------*/
void FAX_TxIrqHandler
     (
        unsigned int   bKanal,
        unsigned char *OutBuff,
        unsigned int   RequestedLength  )
{
	T30PARAMS *tp;

#ifdef FDEBUG
  long t1;
  t1 = CA_MSEC();
#endif

	if( nMSIZE <= 0 )
	{ nMSIZE    = ( RequestedLength * 5 ) / 4;
	  nFIFOSIZE = RequestedLength;
	} 
	memset( OutBuff,  0xaa, RequestedLength );
	if( !T30pars[ bKanal ] ) return;
	if( TX_FUNK[ bKanal ] ) TX_FUNK[bKanal]( bKanal );
	tp = T30pars[ bKanal ];
	AQDataDEQ( tp, OutBuff, RequestedLength );
/*---------------------------------------------------------------------*/
/*---- aLaw nach yLaw Conversion !!! ----------------------------------*/
/*---------------------------------------------------------------------*/
	if( !tp->aLaw )
	{ unsigned int i;
	  for( i = 0; i < RequestedLength; i++ )
		OutBuff[i] = a2yPCMtab[ OutBuff[i] ];
	}

#ifdef	FDEBUG
	t1 = CA_MSEC() - t1;
	if( t1 > MAXTIM2 ) MAXTIM2 = t1;
#endif
}
