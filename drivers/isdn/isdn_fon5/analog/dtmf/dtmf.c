/*=====================================================================*\
\*=====================================================================*/
#include "cdtmf.h"
#include "globals.h"
#include "fdebug.h"

/*=====================================================================*\
\*=====================================================================*/
unsigned int DTMF_SendDigits( 
            unsigned int bKanal,
			unsigned    ToneDuration,  /* in ms, default: 40 */
			unsigned    GapDuration,   /* in ms, default: 40 */
			unsigned char __far  *DTMFCharacters,
			unsigned    len )
{
	unsigned i;

	for( i = 0; i < len; i++ )
	{ if( ( DTMFCharacters[i] >= '0' &&  DTMFCharacters[i] <= '9' )
	  ||  ( DTMFCharacters[i] >= 'A' &&  DTMFCharacters[i] <= 'D' )
	  ||	DTMFCharacters[i] == '#' ||  DTMFCharacters[i] == '*' );
	  else return( 1 );
	}
	return( txDTMF( bKanal, ToneDuration, GapDuration, DTMFCharacters, len ));
}
/*=====================================================================*\
	Aufruf einmalig beim Start des Treibers
\*=====================================================================*/
void	DTMF_Init   ( void )
{
	rxDTMFinitALL();
	txDTMFinitALL();
}
void	DTMF_DeInit   ( void )
{
}
/*=====================================================================*\
\*=============*========================================================*/
void    DTMF_Open   (   unsigned int bKanal,
                        unsigned int MaxRxSize,
                        unsigned int MinTxSize,
						int			 aLaw )
{
	int rxDeleteSamples = 0;

#ifdef FDEBUG
	CA_PRINTF( "DTMF_OPEN MaxRX %d MaxTX %d\n", MaxRxSize, MinTxSize );
#endif
#ifdef  RD_LINUX
	if( MaxRxSize == 0x4711 ) rxDeleteSamples  = 1;
#endif
	rxDTMFinit( bKanal, aLaw, rxDeleteSamples );
	txDTMFinit( bKanal, aLaw );
}
/*=====================================================================*\
\*=====================================================================*/
void    DTMF_Close  ( unsigned int bKanal )
{
	rxDTMFinit( bKanal, 0, 0 );
	txDTMFinit( bKanal, 0 );
}
/*=====================================================================*\
	Versionen :
	1	     : 1. Version mit Versionsstring
	2 - 23.11.98 : Joost Extension für Schwedinnen
		       yLaw Convertierung in extra Buffer
    3        :  1.Version ohne Goertzel
    4        :  Neue Schnittstelle
    5        :  FifoSize n x 32 Byte < RD_FIFO_AMXSIZE ( 128 )	 2.11.99
    6        :  RxHandler checkt modulo 32 FifoSize				12.09.01
    7        :  Zi durch Z7 ersetzt								26.04.02
    8        :  CED als DTMF Ton eingebaut						24.10.03
	9        :  Samples löschen bei erkanntenTönen 				29.04.05
	10       :  Samples löschen für gesamten Eigabebuffer		 9.05.05
	11       :  Linear RX und TX, Sinustablle als Short			23.05.05
	12       :  Shift angepasst  RXDTMF vegleich für 368#		05.12.05
\*=====================================================================*/
static	char AKOVER[]= "[DTMF=   12 : "
__DATE__
#ifdef DETEWE
" DETEWE"
#endif
#ifdef FDEBUG
" DEBUG"
#endif
" ]";
