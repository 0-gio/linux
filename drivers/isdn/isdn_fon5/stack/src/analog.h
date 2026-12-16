/*-------------------------------------------------------------------------------------*\

    $Header: //AVM-fs01/Entwicklung/Basis/Generierung/ISDN Protokollstacks/src/rcs/analog.h 1.9 2006/05/30 10:10:18Z strevisany Exp $

    $Id: analog.h 1.9 2006/05/30 10:10:18Z strevisany Exp $

    $Log: analog.h $
    Revision 1.9  2006/05/30 10:10:18Z  strevisany
    - DTMF-Filter bei FBoxen an/aus mit Funktion 0x8000/0x8001
    Revision 1.8  2004/08/06 10:22:05Z  MPlein
    -MP: Plattform 64 Bit
    Revision 1.7  2003/02/13 14:49:34Z  Mplein
    -MP: Neue Faxschnittstelle Irq/Scheduler-Trennung
    Revision 1.6  2001/11/01 14:12:51Z  NPansch
    - NP/AKO: Spezifikation der Fax-Schnittstelle erg‰nzt
    Revision 1.5  2001/09/24 08:57:39Z  NPansch
    - NP: Spezifikation: Bedingung f¸r Aufruf der *_RxHandler() erg‰nzt
    Revision 1.4  2000/02/02 15:05:53Z  HJOrtmann
    - HJO/MP: V.110 f¸r T1 hat (noch) eigene alte Schnittstelle
    Revision 1.3  2000/02/02 13:07:18Z  MPommerenke
    - MaPom: ‰nderungen wegen GSM:HSCSD
    Revision 1.2  1999/09/10 09:03:16Z  HJOrtmann
    - HJO: analog.h unterst¸tzt a/u law Coding
    Revision 1.2  1999/07/28 08:08:00Z  HJOrtmann
    - HJO/MaPom: next version
    Revision 1.1  1999/07/26 12:50:13  HJOrtmann
    Initial revision

\*-------------------------------------------------------------------------------------*/
#ifndef __ANALOG_H_
#define __ANALOG_H_

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#if defined(TARGET_32BIT) || defined (C_PLATFORM_64)
#if !defined(__far)
#define __far
#endif
#endif /*--- #if defined(TARGET_32BIT) ---*/

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#ifndef E1_MAX_BUFF
#define E1_MAX_BUFF              3
typedef struct _E1_TXBUFF{
    unsigned char __far  *pBuffer;
    unsigned int          Bufferlen;
} E1_TXBUFF;

typedef E1_TXBUFF E1_TXDATA [E1_MAX_BUFF];
#endif /*--- #ifndef E1_MAX_BUFF ---*/

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#include "cap20_pr.h"
#include "err20.h"

/*-------------------------------------------------------------------------------------*\
    muﬂ in der Initialisierungphase des Stacks aufgerufen werden.
\*-------------------------------------------------------------------------------------*/
void FAX_Init(void);
void MODEM_Init(void);
void V110_Init(void);
void DTMF_Init(void);

/*-------------------------------------------------------------------------------------*\
    muﬂ in der Deinitialisierungphase des Stacks aufgerufen werden.
    Alle Resourcen m¸ssen freigegeben werden, alle Prozesse benendet
\*-------------------------------------------------------------------------------------*/
void FAX_DeInit(void);
void MODEM_DeInit(void);
void V110_DeInit(void);
void DTMF_DeInit(void);

/*-------------------------------------------------------------------------------------*\
    Parameter:
        B1Proto         B-Kanal Ebene 1 Protokoll
        B1Values        Parameter f¸r B-Kanal Ebene 1 Protokoll
        B3Proto         nur FAX: B-Kanal Ebene 3 Protokoll
        B3Values        nur FAX: Parameter f¸r B-Kanal Ebene 3 Protokoll
        MaxRxSize       maximale Anzahl der Bytes die vom XXX_RxHandler
                        pro Aufruf zur¸ckgeliefert werden kˆnnen
                        (32 <= MaxRxSize <= 512)
        MinTxSize       minimale Anzahl der Bytes die der XXX_TxHandler
                        pro Aufruf zur liefern muﬂ (32 <= MinTxSize <= 512)
    Returnwert:
        (siehe err20.h)
        INF_NoError
        ERR_B1ProtocolNotSupported
        ERR_B1ProtocolParameterNotSupported
        nur FAX: ERR_B3ProtocolNotSupported
        nur FAX: ERR_B3ProtocolParameterNotSupported
\*-------------------------------------------------------------------------------------*/
unsigned int FAX_ProtocolTest(
        _cap20_B1Protocol     B1Proto,
        _cap20_B1ParamsT30   *B1Values,
        _cap20_B3Protocol     B3Proto,
        _cap20_B3ParamsT30   *B3Values,
        unsigned int          MaxRxSize,
        unsigned int          MinTxSize,
        unsigned int          Initiator,
        int                   aLaw
);
unsigned int MODEM_ProtocolTest(
        _cap20_B1Protocol     B1Proto,
        _cap20_B1ParamsModem *B1Values,
        unsigned int          MaxRxSize,
        unsigned int          MinTxSize,
        unsigned int          Initiator,
        int                   aLaw
);
unsigned int V110_ProtocolTest(
        _cap20_B1Protocol     B1Proto,
        _cap20_B1ParamsV110  *B1Values,
        unsigned int          MaxRxSize,
        unsigned int          MinTxSize
);

/*-------------------------------------------------------------------------------------*\
    vergl: XXX_ProtocolTest()
        Parameter durchfen sich nicht von zuvor mit ProtocolTest getesteten  unterscheiden
\*-------------------------------------------------------------------------------------*/
void FAX_Open(
        unsigned int          BChan,
        _cap20_B1Protocol     B1Proto,
        _cap20_B1ParamsT30   *B1Values,
        _cap20_B3Protocol     B3Proto,
        _cap20_B3ParamsT30   *B3Values,
        unsigned int          MaxRxSize,
        unsigned int          MinTxSize,
        unsigned int          Initiator,
        int                   aLaw
);
void MODEM_Open(
        unsigned int          BChan,
        _cap20_B1Protocol     B1Proto,
        _cap20_B1ParamsModem *B1Values,
        unsigned int          MaxRxSize,
        unsigned int          MinTxSize,
        unsigned int          Initiator,
        int                   aLaw
);
#if !defined(T1)
void V110_Open(
        unsigned int          BChan,
        _cap20_B1Protocol     B1Proto,
        _cap20_B1ParamsV110  *B1Values,
        unsigned int          MaxRxSize,
        unsigned int          MinTxSize
);
#endif
void DTMF_Open(
        unsigned int          BChan,
        unsigned int          MaxRxSize,
        unsigned int          MinTxSize,
        int                   aLaw
);

void DTMF_InbandDTMFbehandlung(
		unsigned int          bKanal,
		unsigned int          loeschen
);

/*-------------------------------------------------------------------------------------*\
    beim Senden wird dieses Funktion aufgerufen um der FAX lib zu signalisieren das
    keine Daten mehr folgen.
\*-------------------------------------------------------------------------------------*/
void FAX_EndOfFile(unsigned int BChan);

/*-------------------------------------------------------------------------------------*\
    Parameter
        BChan       B-Kanal
\*-------------------------------------------------------------------------------------*/
void FAX_Close(unsigned int BChan);
void MODEM_Close(unsigned int BChan);
#if !defined(T1)
void V110_Close(unsigned int BChan);
#endif
void DTMF_Close(unsigned int BChan);

/*-------------------------------------------------------------------------------------*\
    Parameter:
        BChan          B-Kanal
        OutBuffer      Buffer f¸r die zu sendenden Daten (wird von Funktion gef¸llt)
        RequestedBytes Anzahl der Bytes die in dem OutBuffer abzulegen sind
                       (32 <= RequestedBytes <= MinTxSize, siehe _Open/_ProtocolTest)
    Achtung:
        Interrupt-Kontext!!!!!!!
\*-------------------------------------------------------------------------------------*/
void FAX_TxIrqHandler
     (
        unsigned int   BChan,
        unsigned char *OutBuffer,
        unsigned int   RequestedBytes
     );
/*-------------------------------------------------------------------------*\
    Funktion erfragt neue Tx-Bereich.
    Parameter:
        BChan          B-Kanal
        Length         Variable in der die Anzahl Tx-Bytes abgelegt werden
   Return :
        Tx-Buffer      NULL, wenn keine Daten vorhanden.
                       Sonst Bufferadresse f¸r die zu sendenden Daten
   Achtung:
        - Nach Aufruf ist implizit der letzte Buffer als verarbeitet
          bestÑtigt.
        - DataB3Conf ist zu generieren und die Resourcen sind frei.
        - Darf nur im Sheduler-Kontext aufgerufen werden.
          Anzahl der Aufrufe kann mehrfach erfolgen. Es gilt auch hier,
          sofortige Freigabe des vorherigen Blockes. Der Zugriff auf die
          Daten ist nicht mehr erlaubt. AUCH NICHT innerhalb eines
          Schedulerlaufes.
          Sinnbildlich:
             Shedule
                    FaxTxReq -> new(Buffer1, Len1)
                    FaxTxReq -> free(Buffer1, Len1),
                                new(Buffer2, Len2)
                    FAX: Access(Buffer[i]) -> BLUESCREEN
          Nach Fax_Close() -> alle Buffer fÅr die Fax nicht mehr zugÑnglich
\*-------------------------------------------------------------------------*/
void *B3_FaxTxRequest
      ( unsigned int BChan,
        unsigned int *Length
      );
/*-------------------------------------------------------------------------------------*\
    Parameter:
        BChan          B-Kanal
        TxData         Buffer struktur der Sendedaten
        OutBuffer      Buffer f¸r die zu sendenden Daten (wird von Funktion gef¸llt)
        RequestedBytes Anzahl der Bytes die in dem OutBuffer abzulegen sind
                       (32 <= RequestedBytes <= MinTxSize, siehe _Open/_ProtocolTest)
        ISO3309_Encode Callback-Funktion f¸r ISO3309-Kodierung
                           BChan   B-Kanal
                           TxData  Sendedaten
                           Data    ISO3309-kodiertes Zeichen
                           Return  0  Aufuf gescheitert, keine R¸ckgabe
                                   1  OK, kodiertes Zeichen liegt in Data vor
    Returnwert:
        0              es sind noch Daten in der TxData Struktur
        1              alle Daten in TxData Structur sind gesendet
    bei DTMF           Anzahl der zu sendenden Zeichen

    ACHTUNG:  Der XXX_TxHandler muﬂ daf¸r sorgen, dass keine L¸cken in den Sendedaten
              entstehen. Es muss verhindert werden das unnˆtige Ruhe/Leer Frames
              gesendet werden.

              Dieses kann z.B. durch eine interne Queue gelˆsst werden in der mindestens
              soviele Bytes vorhanden sind, dass ohne neue Sendedaten, (aus E1_TXDATA)
              MinTxSize Bytes ohne eingeschobene Ruhe- oder Leer-Frames gesendet werden
              kˆnnen.

    ISO3309_Encode():
              Die Funktion gibt pro Aufruf ein einzelnes, ISO3309-kodiertes Zeichen
              zur¸ck. Die Funktion darf mit Return=0 zur¸ckkehren, selbst wenn TxData
              noch nicht vollst‰ndig abgearbeitet ist, um eine vorzeitige R¸ckkehr aus
              dem ISO3309_TxHandler() zu erzwingen. Dies sollte nur so selten geschehen,
              daﬂ der TxHandler nicht gezwungen ist, unnˆtig Ruhedaten zu erzeugen.
\*-------------------------------------------------------------------------------------*/
unsigned int MODEM_TxHandler(
        unsigned int   BChan,
        E1_TXDATA      TxData,
        unsigned char *OutBuffer,
        unsigned int   RequestedBytes
);
unsigned int V110_TxHandler(
        unsigned int   BChan,
        E1_TXDATA      TxData,
        unsigned char *OutBuffer,
        unsigned int   RequestedBytes
);
unsigned int DTMF_TxHandler(
        unsigned int   BChan,
        unsigned char *OutBuffer,
        unsigned int   RequestedBytes
);
unsigned int ISO3309_TxHandler(
        unsigned int   BChan,
        E1_TXDATA      TxData,
        unsigned char *OutBuffer,
        unsigned int   RequestedBytes,
        unsigned int   (*ISO3309_Encode)(unsigned int   BChan,
                                         E1_TXDATA      TxData,
                                         unsigned char *Data)
);

/*-------------------------------------------------------------------------------------*\
    Parameter:
        BChan    B-Kanal
        InBuffer Empfangsdatenpuffer, Anzahl der Bytes in Count
        Count     - die Anzahl der Input Bytes muss ein Vielfaches von 32 sein
                    ( n * 32 , n = 1...16 )
                  - die Anzahl darf auf keinen Fall mehr als 512 Bytes betragen
                  - die Anzahl muss w‰hrend einer Verbindung konstant bleiben
    Achtung:
        Kann auch nach Fax-Ende aufgerufen werden. Fax wirft Daten weg.
        Interrupt-Kontext!!!!!!!
\*-------------------------------------------------------------------------------------*/
void FAX_RxIrqHandler
     ( unsigned int          BChan,
       unsigned char         *InBuffer,
       unsigned int          Count
     );
/*-------------------------------------------------------------------------*\
    Funktion erfragt neue Rx-Bereich.
    Parameter:
        BChan          B-Kanal
        Length         Maximale Grî·e des zur VerfÅgung gestellten Buffers.
   Return :
        Rx-Buffer      NULL, wenn kein freier Datenraum.
                       Sonst Bufferadresse f¸r die dekodierten Daten
   Achtung:
        - Nach Aufruf ist implizit der letzte angeforderte Buffer in
          voller Grî·e gefÅllt.
        - DataB3Ind ist zu generieren.
        - Darf nur im Sheduler-Kontext aufgerufen werden.
          Anzahl der Aufrufe kann mehrfach erfolgen. Es gilt auch hier,
          sofortige DataB3Ind des vorherigen Blockes. Der Zugriff auf die
          Daten ist nicht mehr erlaubt. AUCH NICHT innerhalb eines
          Schedulerlaufes.
          Sinnbildlich:
             Shedule
                    FaxRxReq -> new(Buffer1, Len1)
                    FaxRxReq -> FreeToOS(Buffer1, Len1),
                                new(Buffer2, Len2)
                    FAX: Access(Buffer[i]) -> BLUESCREEN
          Nach Fax_Close() -> alle Buffer fÅr die Fax nicht mehr zugÑnglich
\*-------------------------------------------------------------------------*/
void *B3_FaxRxBufferRequest
      ( unsigned int         BChan,
        unsigned int         *Length
      );
/*-------------------------------------------------------------------------*\
    Funktion gibt den letzten angeforderten Buffer frei.
    Parameter:
        BChan          B-Kanal
        Length         TatsÑchliche Anzahl Bytes im Buffer. Ist i.d.R.
                       kleiner als der Maximalwert.
   Achtung:
        - Nach Aufruf ist implizit der letzte angeforderte Buffer in
          auf <Length> Bytes gefÅllt.
        - DataB3Ind ist zu generieren.
        - Darf nur im Sheduler-Kontext aufgerufen werden.
        - FAX ist nicht mehr im Besitz eines gÅltigen Buffers, sondern
          mÅ·te einen neuen anfordern (Flush) !!
        - Es wird eine ohnehin schon knappe Resource i.d.R. nur teilweise
          genutzt.
\*-------------------------------------------------------------------------*/
void B3_FaxRxBufferFinish
     ( unsigned int          BChan,
       unsigned int          Length
     );
/*-------------------------------------------------------------------------------------*\
    Parameter:
        BChan          B-Kanal
        InBuffer       Empfangsdatenpuffer, Anzahl der Bytes in Count
        OutBuffer      Buffer f¸r extraierte Daten, Anzahl in Count
        Count          vor Aufruf: bzgl. Anzahl der Input Bytes muss gelten:
                         - die Anzahl der Input Bytes muss ein Vielfaches von 32 sein
                           ( n * 32 , n = 1...16 )
                         - die Anzahl darf auf keinen Fall mehr als 512 Bytes betragen
                         - die Anzahl muss w‰hrend einer Verbindung konstant bleiben
                       nach Aufruf: Anzahl der output Bytes   (32 <= Count <= MaxRxSize)
                       (nach: nicht bei DTMF)
    Returnwert:
        bei FAX        1 wenn ende des FAX sonst 0
        andere         ohne Bedeutung
\*-------------------------------------------------------------------------------------*/
void MODEM_RxHandler(
        unsigned int         BChan,
        unsigned char       *InBuffer,
        unsigned char __far *OutBuffer,
        unsigned int        *Count
);
void V110_RxHandler(
        unsigned int         BChan,
        unsigned char       *InBuffer,
        unsigned char __far *OutBuffer,
        unsigned int        *Count
);
void DTMF_RxHandler(
        unsigned int         BChan,
        unsigned char       *InBuffer,
        unsigned int        Count
);

/*-------------------------------------------------------------------------------------*\
    Parameter:
        BChan          B-Kanal
        Listen         TRUE wenn listen aktiv
\*-------------------------------------------------------------------------------------*/
void DTMF_Listen(
        unsigned int BChan,
        unsigned int Listen
);

/*-------------------------------------------------------------------------------------*\
    Parameter:
        BChan             B-Kanal
        Zeichen           Enpfangenes Zeichen
\*-------------------------------------------------------------------------------------*/
void DTMF_Indication(unsigned int BChan, unsigned int Zeichen);

/*-------------------------------------------------------------------------------------*\
    Veranlasst das Senden von DTMF Signalen (0..9,*,#,A..D)

    Parameter:
        BChan             B-Kanal
        TomeDuration      l‰nge des Tons  (in ms, default: 40)
        GapDuration       l‰nge der Pause (in ms, default: 40)
        DTMFCharacters    Zeiger auf Zeichen (acsii codiert)
        LenOfCharacters   Anzahl der zu sendenden Zeichen

    return:
        FALSE alles ok
        TRUE  keine DTMF codierbaren Zeichen
\*-------------------------------------------------------------------------------------*/
unsigned int DTMF_SendDigits(
        unsigned int          BChan,
        unsigned int          ToneDuration,
        unsigned int          GapDuration,
        unsigned char __far  *DTMFCharacters,
        unsigned              LenOfCharacters);

/*-------------------------------------------------------------------------------------*\
    der Handler ist zyklisch durch den Scheduler aufzurufen
    (wie h‰ufig: AKO: ???? )
\*-------------------------------------------------------------------------------------*/
void FAX_Handler(void);

/*-------------------------------------------------------------------------------------*\
    Parameter:  BChan       B-Kanal
\*-------------------------------------------------------------------------------------*/
void MODEM_Retrain(unsigned int BChan);

/*-------------------------------------------------------------------------------------*\
    Parameter:
        BChan       B Kanal
        Abbau       boolscher Wert: bei Abbau TRUE sonst FALSE
        ncpi        entsprechend CAPI2.0
    Returnwert
        bei Abbau:  ReasonB3 for T.30/T.30Ext
        bei Aufbau  undefiniert
\*-------------------------------------------------------------------------------------*/
unsigned int FAX_GetNCPI(
        unsigned int        BChan,
        _cap20_B3_NCPI_T30 *ncpi,
        unsigned int        Abbau
);
unsigned int MODEM_GetNCPI(
        unsigned int          BChan,
        _cap20_B3_NCPI_Modem *ncpi,
        unsigned int          Abbau
);

/*-------------------------------------------------------------------------------------*\
    Parameter:
        BChan       B Kanal
        ncpi        entsprechend CAPI2.0 for T.30Ext
    Returnwert
        reason
    Bemerkung:      Aufruf von FAX_SetNCPI():
                    - bei Tx immer erst NACH Aufruf von FAX_Open() !!
                    - bei Rx auch schon vor Aufruf von FAX_Open() erlaubt
\*-------------------------------------------------------------------------------------*/
unsigned int FAX_SetNCPI(
        unsigned int        BChan,
        _cap20_B3_NCPI_T30 *ncpi
);

/*-------------------------------------------------------------------------------------*\
    Diese Funktion signalisiert der Ebene 1 das das entsprechende Analog Protokoll
    den Kanal aktiviert(deaktiviert) hat.

    Parameter:
        BChan       B Kanal
\*-------------------------------------------------------------------------------------*/
void Analog_Activated(unsigned int BChan);
void Analog_Deactivated(unsigned int BChan);

#endif /*--- #ifndef __ANALOG_H_ ---*/
