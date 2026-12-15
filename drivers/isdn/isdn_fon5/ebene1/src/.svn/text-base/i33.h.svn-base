/*---------------------------------------------------------------------------*\
 *
 *  $Id: i33.h 1.1 2004/01/26 12:23:05Z mpommerenke Exp $
 *
 *  $Log: i33.h $
 *  Revision 1.1  2004/01/26 12:23:05Z  mpommerenke
 *  Initial revision
 *  Revision 1.9  2000/07/31 08:28:59Z  NPansch
 *  - NP: Definition von assert() jetzt in basetype.h
 *  Revision 1.8  2000/02/08 09:16:06Z  NPansch
 *  - NP: Implementierung von ISO 3309 Tx geändert
 *  Revision 1.7  2000/01/25 15:14:34Z  NPansch
 *  - NP: ISO 3309 vollständig eingebaut
 *  Revision 1.6  1999/08/06 13:38:15Z  NPansch
 *  - NP: neue Schnittstellenspec (to do: usb/v24)
 *  Revision 1.5  1999/03/18 09:46:55  NPANSCH
 *  - NP: fester Debug-Schalter entfernt
 *  Revision 1.4  1999/03/10 12:50:15  NPANSCH
 *  - NP: Fehler in CRC-Behandlung korrigiert; Tx-Limit für V.110
 *  Revision 1.3  1999/01/22 12:05:58  NPANSCH
 *  - NP: zusätzliche Variante der CRC-Prüfsumme (low-byte first)
 *  Revision 1.2  1998/11/10 07:46:50  NPansch
 *  - NP: Id / Log in Dateikopf eingetragen
 *
\*---------------------------------------------------------------------------*/

#ifndef _I33_H
#define _I33_H

/*---------------------------------------------------------------------------*\
 * 
 * öffentliche Deklarationen
 * 
\*---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*\
 * include
\*---------------------------------------------------------------------------*/
#include "basetype.h"
#include "e1.h"
#include "cap20_pr.h"

/*---------------------------------------------------------------------------*\
 * Initialisierung des Moduls
\*---------------------------------------------------------------------------*/ 
extern void I33_Init(void);

/*---------------------------------------------------------------------------*\
 * Öffnen der Umwandlung
 * EINGABE - Kanal-Kennung
 *         - Referenz auf B1-Protokoll-Parameter
\*---------------------------------------------------------------------------*/ 
extern void I33_Open(BCHAN BChan, _cap20_protoB1Params* B1ProtoParams);

/*---------------------------------------------------------------------------*\
 * Schließen der Umwandlung
 * EINGABE - Kanal-Kennung
\*---------------------------------------------------------------------------*/ 
extern void I33_Close(BCHAN BChan);

/*---------------------------------------------------------------------------*\
 * ISO3309-Formatierung
\*---------------------------------------------------------------------------*/
unsigned int I33_Format(unsigned int BChan);

/*---------------------------------------------------------------------------*\
 * spezieller ISO3309-IRQ-Handler, (formatierte ISO3309 Tx-Daten holen)
\*---------------------------------------------------------------------------*/
unsigned int I33_IrqHandler(unsigned int BChan, E1_TXDATA TxInfo);

/*---------------------------------------------------------------------------*\
 * Abschluß des vollständig gesendeten ISO3309-Block
\*---------------------------------------------------------------------------*/
void I33_IrqConf(unsigned int BChan);

/*---------------------------------------------------------------------------*\
 * ISO3309-Derformat-Funktion
 * EINGABE - Kanal-Kennung
 *         - Referenz auf den Puffer mit den umzuwandelden Daten
 *         - Anzahl der umzuwandlenden Bytes (Größe Eingangspuffer); Rückgabe
 *           der im Ausgangspuffer zurückgegebenen, defomatierten Zeichen
 *         - Referenz auf den Ausgangspuffer für deformatierte Zeichen
 *         - Größe des Ausgangspuffers
 *         - Anzahl der vom Eingangspuffer verarbeiteten Zeichen (ist >=
 *           Anzahl der Zeichen im Ausgangspuffer)
 *         - RETURN: 0 oder Message
\*---------------------------------------------------------------------------*/
unsigned int I33_Deformat(BCHAN BChan, BYTE* InBuffer, unsigned int* Count,
                          BYTE* OutBuffer, unsigned int OutBuffSize,
                          unsigned int* ReadCnt);

/*---------------------------------------------------------------------------*\
 *
 * private Deklarationen
 *
\*---------------------------------------------------------------------------*/

#ifdef _I33_H_PRIVATE

/*---------------------------------------------------------------------------*\
 * include
\*---------------------------------------------------------------------------*/
#if defined(__linux__)
#include <linux/string.h>
#else
#include <string.h>
#include <stdlib.h>
#endif

#include "err20.h"
#include "cap20_pr.h"

/*---------------------------------------------------------------------------*\
 * Funktionen zur CRC-Bildung
\*---------------------------------------------------------------------------*/
extern void I33_InitCRC(USHORT *CRC);
extern void I33_DoNewCRC(USHORT *CRC, BYTE ch);
extern void I33_DoOldCRC(USHORT *CRC, BYTE ch);
extern void I33_FinishCRC(USHORT *CRC);

#define I33_INVERT(c)  (((c) & (1 << 5))    \
                        ? ((c) & ~(1 << 5)) \
                        : ((c) | (1 << 5)))

#define CRCMODE_NEW_CRC         0x01
#define CRCMODE_HIGH_BYTE_FIRST 0x02
#define CRCMODE_MODE1           (CRCMODE_HIGH_BYTE_FIRST)
#define CRCMODE_MODE2           (CRCMODE_NEW_CRC | CRCMODE_HIGH_BYTE_FIRST)
#define CRCMODE_MODE3           (CRCMODE_NEW_CRC)

/*---------------------------------------------------------------------------*\
 * ISO 3309 spezifische Steuerzeichen
\*---------------------------------------------------------------------------*/ 
#define I33_CHAR_FLAG  0x7E       /* Signalisierung für Rahmenanfang / -ende */
#define I33_CHAR_CTRL  0x7D       /* Entwertungszeichen                      */

/*---------------------------------------------------------------------------*\
 * Zustände der Statusmaschine
\*---------------------------------------------------------------------------*/ 
#define I33_STATE_IDLE   0
#define I33_STATE_BEGIN  1
#define I33_STATE_DATA   2
#define I33_STATE_ESC    3
#define I33_STATE_CRC1   4
#define I33_STATE_CRC2   5 
#define I33_STATE_END    6

/*---------------------------------------------------------------------------*\
 * Kontrolldatenstruktur für die ISO3309-Umwandlung
\*---------------------------------------------------------------------------*/ 
typedef struct
{
    BOOL           Active;       /* Kanal in Betrieb ?                       */

    unsigned int   TxHandle;     /* B2-Handle: ist != UNDEF_B2DATA, wenn     */
                                 /*   formatierter ISO-Block vorhanden ist   */
    unsigned int   TxLength;     /* Größe des formatierten ISO-Blocks        */
    unsigned char* TxBuffer;     /* Puffer für die formatierten ISO-Daten    */

    unsigned int   RxState;      /* Empfangszustand                          */
    unsigned int   RxFlag;       /* TRUE: letztes empf. Zeichen ist FLAG     */
    BYTE           RxPipe[3];    /* für Verzögerung um drei Zeichen          */
    unsigned int   RxCnt;        /* Anzahl empfangener Zeichen               */
    unsigned int   CrcMode;      /* Variante der Crc-Verarbeitung            */
    unsigned int   RxNewCrc;     /* Prüfsumme beim Empfang                   */
    unsigned int   RxOldCrc;     /* Prüfsumme alte Variante                  */
} I33_DATA;

extern I33_DATA* I33Access(BCHAN Chan);

#endif

#endif
