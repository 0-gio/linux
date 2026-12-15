/*=====================================================================*\
	MODEM	Funktionen
\*=====================================================================*/
#ifndef MODEM
#define MODEM
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "fdebug.h"
#include "analog.h"


/*=====================================================================*\
\*=====================================================================*/
void	MODEM_Init	 ( void )
{
}
/*=====================================================================*\
\*=====================================================================*/
void	MODEM_DeInit	(  void )
{
}
/*=====================================================================*\
\*=====================================================================*/
void	MODEMsetINFO		( int bKanal, int info )
{
}
/*=====================================================================*\
    Parameter:
        B1Proto         B-Kanal Ebene 1 Protokoll
        B1Values        Parameter für B-Kanal Ebene 1 Protokoll
        B3Proto         nur FAX: B-Kanal Ebene 3 Protokoll
        B3Values        nur FAX: Parameter für B-Kanal Ebene 3 Protokoll
        MaxRxSize       maximale Anzahl der Bytes die vom XXX_RxHandler 
                        pro Aufruf zurückgeliefert werden können
                        (32 <= MaxRxSize <= 512)
        MinTxSize       minimale Anzahl der Bytes die der XXX_TxHandler 
                        pro Aufruf zur liefern muß (32 <= MinTxSize <= 512)
    Returnwert:
        (siehe err20.h)
        INF_NoError                     
        ERR_B1ProtocolNotSupported     
        ERR_B1ProtocolParameterNotSupported 
        nur FAX: ERR_B3ProtocolNotSupported     
        nur FAX: ERR_B3ProtocolParameterNotSupported 
\*=====================================================================*/
unsigned int MODEM_ProtocolTest
     ( _cap20_B1Protocol	 B1Proto,
	   _cap20_B1ParamsModem *B1Values,
        unsigned int MaxRxSize,
		unsigned int MinTxSize,
        unsigned int Initiator,
		int			 aLaw )
{
	return ERR_B1ProtocolParameterNotSupported;
}
/*=====================================================================*\
	Startup MODEM protocoll with Mode/Baudrate defined by E1_MODE
	in B-channel BChan.
\*=====================================================================*/
void	MODEM_Open	( unsigned int bKanal,
			 _cap20_B1Protocol B1Proto,
			 _cap20_B1ParamsModem *B1Values,
			 unsigned int MaxRxSize,
			 unsigned int MinTxSize,
             unsigned int Initiator,
			 int		  aLaw )
{
}
/*=====================================================================*\
	Startup MODEM protocoll with Mode/Baudrate defined by E1_MODE
	in B-channel BChan.
\*=====================================================================*/
unsigned int MODEM_GetNCPI ( unsigned int bKanal, 
                             _cap20_B3_NCPI_Modem *ncpi,
                             unsigned int Abbau )
{
	return( -1 );
}
/*=====================================================================*\
	Release V110 connection in B-channel BChan.
\*=====================================================================*/
void	MODEM_Close	( unsigned int bKanal )
{
}
/*=====================================================================*\
    This function makes a call in interrupt mode 
    The formatter uses data from layer 2 in structure TxData and
    writes blocks of RequestedLength bytes in OutBuff.
    Return values : 0 -> data is available in OutBuff
		            1 -> data is available and a new frame is
			             required from Layer2
\*=====================================================================*/
unsigned int	MODEM_TxHandler ( 
        unsigned int bKanal, 
        E1_TXDATA TxData, 
        unsigned char *OutBuff,
        unsigned int RequestedLength )
{
	return( 1 );
}
/*=====================================================================*\
    Parameter:
        BChan          B-Kanal
        InBuffer       Empfangsdatenpuffer, Anzahl der Bytes in Count 
        OutBuffer      Buffer für extraierte Daten, Anzahl in Count
        Count          vor Aufruf: Anzahl der input Bytes    (32 <= Count <= 512)
                       nach Aufruf: Anzahl der output Bytes   (32 <= Count <= MaxRxSize)
                       (nach: nicht bei DTMF)
    Returnwert:
        bei FAX        1 wenn ende des FAX sonst 0
        andere         ohne Bedeutung 
\*=====================================================================*/
void	MODEM_RxHandler ( 
        unsigned int bKanal,
		unsigned char *FIFO,
        unsigned char *OutBuff,
        unsigned int *Count )
{
	*Count = 0;
}
/*=====================================================================*\
\*=====================================================================*/
void	MODEM_Retrain	( unsigned int bKanal ) 
{
}
