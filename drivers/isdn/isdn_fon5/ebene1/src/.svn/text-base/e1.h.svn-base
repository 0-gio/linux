/*---------------------------------------------------------------------------*\
 *
 *  $Id: e1.h 1.1 2004/01/26 12:22:36Z mpommerenke Exp $
 * 
 *  $Log: e1.h $
 *  Revision 1.1  2004/01/26 12:22:36Z  mpommerenke
 *  Initial revision
 *  Revision 1.10  2003/05/27 09:17:17Z  NPansch
 *  - NP: E1_ManuIndication() umgebaut zur Weitergabe vollständiger CAPI-Messages
 *  Revision 1.9  2001/03/14 15:17:45Z  NPansch
 *  - NP: Integration des ATM-Protokolls
 *  Revision 1.8  2000/07/31 08:56:48Z  NPansch
 *  - NP: PowerDown-Funktionalität
 *  Revision 1.7  1999/08/06 13:38:13Z  NPansch
 *  - NP: neue Schnittstellenspec (to do: usb/v24)
 *  Revision 1.6  1999/04/22 14:10:34  NPansch
 *  - NP: "Füße hoch/runter" in Block-Ebene verlagert
 *  Revision 1.5  1999/03/18 13:22:36  NPANSCH
 *  - NP: Funktionen für Transparent-Kanal und GetEEPROMData
 *        in BLK-Ebene verlagert; Bildung BChannelInfo (56k) korrigiert
 *  Revision 1.4  1999/01/22 12:15:11  NPANSCH
 *  - NP: Aufteilung in E1.H und E1_PRIV.H
 *  Revision 1.3  1998/12/22 13:03:52  HJOrtmann
 *  - NP: vollduplex, neue BLK-Schnittstelle
 *
\*---------------------------------------------------------------------------*/

#ifndef _E1_H
#define _E1_H

/*---------------------------------------------------------------------------*\
 * include
\*---------------------------------------------------------------------------*/
#include "basetype.h"
#include "cap20_pr.h"

/*---------------------------------------------------------------------------*\
 * Datenübergabestruktur für Senden
\*---------------------------------------------------------------------------*/
#ifndef E1_MAX_BUFF
#define E1_MAX_BUFF 3
typedef struct _E1_TXBUFF
{
    PBYTE        pBuffer;
    unsigned int Bufferlen;
} E1_TXBUFF;

typedef E1_TXBUFF E1_TXDATA[E1_MAX_BUFF];
#endif

/*---------------------------------------------------------------------------*\
 * Datenübergabestruktur für Empfang
\*---------------------------------------------------------------------------*/
typedef struct _E1_RX_INFO
{
    USHORT  RestByteLimitRx; /* Größe des noch nicht belegten Pufferteils    */
    PBYTE   NextRxAddress;   /* Beginn des noch nicht belegten Pufferteils   */
    USHORT* RealRxLength;    /* Referenz auf eine Variable, in der die Anzahl*/
                             /* der wirklich kopierten Bytes einzutragen ist */
    USHORT* TotalRxLength;   /* Referenz auf eine Variable, in der die Anzahl*/
                             /* der empfangenen Bytes einzutragen ist        */
} E1_RX_INFO;

/*---------------------------------------------------------------------------*\
 * Initialisierung
 * EINGABE - maximale Blockgröße für Sende-/Empfangsblock
\*---------------------------------------------------------------------------*/
extern int E1_Init(unsigned int Base, unsigned int Irq);

/*---------------------------------------------------------------------------*\
 * Aufräumen
\*---------------------------------------------------------------------------*/
extern void E1_Exit(void);

/*---------------------------------------------------------------------------*\
 * Betriebsbereitschaft vorbereiten
 * RETURN  - 0: kein Fehler
\*---------------------------------------------------------------------------*/
extern int E1_Activate(void);

/*---------------------------------------------------------------------------*\
 * B-Kanal sofort abbauen
 * EINGABE - Kanal-Kennung
\*---------------------------------------------------------------------------*/
extern void E1B_Deactivate(BCHAN BChan);

/*---------------------------------------------------------------------------*\
 * Handler zur Bearbeitung von E2-Messages
\*---------------------------------------------------------------------------*/
extern void B1_Handler(void);
extern void D1_Handler(void);

/*---------------------------------------------------------------------------*\
 * Abbrechen der aktuellen šbertragungen (Senden und Empfang)
 * EINGABE: - Kanal-Kennung
\*---------------------------------------------------------------------------*/
extern void E1B_FlushTxRx(BCHAN BChan);

/*---------------------------------------------------------------------------*\
 * aktuelle Sendedaten im D-Kanal wegwerfen
\*---------------------------------------------------------------------------*/
extern void E1D_FlushTx(BCHAN DChan);

/*---------------------------------------------------------------------------*\
 * Bereitschaft des D-Kanals prüfen
 * EINGABE - Kanal-Kennung (nur D-Kanäle)
 * RETURN  - == 1: D-Kanal bereit
 *           == 0: D-Kanal nicht bereit
\*---------------------------------------------------------------------------*/
extern int D1_GetState(BCHAN DChan);

/*---------------------------------------------------------------------------*\
 * Protokoll-Prüffunktion für höhere Schichten
 * EINGABE - Protokoll-Despriptor aus Ebene 2
 * AUSGABE - Fehlermeldung
\*---------------------------------------------------------------------------*/
extern unsigned int E1B_ProtocolTest(_cap20_proto* Cap20Pro);

/*---------------------------------------------------------------------------*\
 * Abruf der Seriennummer
\*---------------------------------------------------------------------------*/
extern BYTE* GetEEPROMData(unsigned int BaseAdr, BYTE SerialNr[9]);

/*---------------------------------------------------------------------------*\
 * (Trigger für E1-Timer bei smart-devices)
\*---------------------------------------------------------------------------*/
#if defined(VCOMM)
extern void E1_Handler(void);
#endif

/*---------------------------------------------------------------------------*\
 * Timer-Handling für passive Karten
 * PowerDown-Funktionalität
\*---------------------------------------------------------------------------*/
#if defined(C_PASSIV)
extern void E1_EnableTimer(void);
extern void E1_DisableTimer(void);
#if !defined(FRITZX) || defined(__linux__)
extern void E1_PowerDown(void);
extern void E1_PowerUp(unsigned int Initialize);
#endif/*--- #if !defined(FRITZX) || defined(__linux__) ---*/
#endif

/*---------------------------------------------------------------------------*\
 * Interupt-Handler
\*---------------------------------------------------------------------------*/
#if defined(_transputer)
unsigned int __cdecl CM_HandleEvents (void);
#endif

/*-------------------------------------------------------------------------------------*\
 * Einstellung der Tx-Mindestblockgröße für Transparent-Protokolle
 * - Aufruf nur bei geschlossenem D-Kanal 
 * EINGABE - Kanal-Kennung (nur B-Kanäle!)
 *         - Blockgröße (32 <= Blockgröße <= 512)
\*-------------------------------------------------------------------------------------*/
void E1_SetTxBlockSize(unsigned int BChan, unsigned int TxBlockSize);

/*---------------------------------------------------------------------------*\
 * Callbackfunktion für Behandlung einer Manu-Indication
 *   - wird im IRQ-Kontext aufgerufen und dazu benutzt, um über die
 *     E1-Queue in den Scheduler-Kontext zu wechseln, was für die weitere
 *     Behandlung von Manu-Indications Voraussetzung ist
\*---------------------------------------------------------------------------*/
void E1_ManuIndication(unsigned int   Type,
                       unsigned int   Param,
                       unsigned char* Data,
                       unsigned int   Len);

/*-------------------------------------------------------------------------------------*\
 * TxStart für ATM: 
 *   Wenn das ATM-Modul selbständig Tx generiert, kann es hiermit den
 *   Tx-Callback-Mechanismus starten.
\*-------------------------------------------------------------------------------------*/
#if defined(ATM)
void E1_ATMTxStart(void);
#endif

/*-------------------------------------------------------------------------------------*\
 * Nachricht senden an den DTrace-Mechanismus
 *   Channel:  BCHAN für den gewünschten Controller: 0x80, 0x81 ...
 *   TraceMsg: Text ohne NULL-Terminierung
 *   Lenght:   Länge des Textes (MAX: 28, darüber wird abgeschnitten)
\*-------------------------------------------------------------------------------------*/
void SendDTraceMessage(unsigned char  Channel, 
                       unsigned char* TraceMsg, 
                       unsigned int   Length);

#endif /* _E1_H */
