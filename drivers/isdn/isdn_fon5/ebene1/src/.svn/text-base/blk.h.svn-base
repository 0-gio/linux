/*---------------------------------------------------------------------------*\
 *
 *  $Id: blk.h 1.1 2004/01/26 12:22:27Z mpommerenke Exp $
 *
 *  $Log: blk.h $
 *  Revision 1.1  2004/01/26 12:22:27Z  mpommerenke
 *  Initial revision
 *  Revision 1.14  2003/06/26 08:45:22Z  NPansch
 *  - NP: BLK_ManuInd nur für ATM-Controller
 *  Revision 1.13  2003/06/23 12:58:42Z  NPansch
 *  - NP: BLK_ManuInd() ist jetzt generell verfügbar
 *  Revision 1.12  2003/06/16 09:57:24Z  NPansch
 *  - NP: Steuerung des Hardware-Loopback-Modus über Manufacturer-
 *        Funktionen (wird für alle Karten bereitsgestellt)
 *  Revision 1.11  2003/01/16 15:48:07Z  NPansch
 *  - NP: ManuIndication-Verarbeitung verallgemeinert
 *  Revision 1.10  2002/10/15 14:19:16Z  NPansch
 *  - NP: ATM für USB-Controller integriert (F!C DSL USB)
 *  Revision 1.9  2001/05/31 13:52:18Z  NPansch
 *  - NP: ATM: "showtime"/"no showtime"-Signalisierung
 *  Revision 1.8  2001/05/11 09:12:10Z  NPansch
 *  - NP: Meldung von Ebene1-Close-Fehlerwerten an Ebene 2;
 *        Aufteilung des D1-Timer-Handlings auf Controller;
 *        Umstellung der Schnittstellen für ADSL-Manufacturer-Calls
 *  Revision 1.7  2001/04/05 14:42:48Z  NPansch
 *  - NP: Callback für ADSL-LM-Manufacturer-Funktion eingeführt
 *  Revision 1.6  2001/03/14 15:17:44Z  NPansch
 *  - NP: Integration des ATM-Protokolls
 *  Revision 1.5  2000/07/31 08:57:53Z  NPansch
 *  - NP: PowerDown-Funktionalität
 *  Revision 1.4  1999/10/28 12:19:38Z  NPansch
 *  - NP: kein E1_CloseReady() im Interrupt-Kontext
 *  Revision 1.3  1999/10/08 14:22:54Z  NPansch
 *  - NP: Scharfschalten der Interrupts verlegt
 *  Revision 1.2  1999/09/10 11:44:46Z  NPansch
 *  - NP: Auslesung Seriennummer / EEPROM geändert
 *        kein D1GetState() in BLK-Ebene
 *  Revision 1.1  1999/08/06 13:37:18Z  NPansch
 *  Initial revision
 *  Revision 1.3  1998/12/22 12:48:28  HJOrtmann
 *  - NP: V.24 vollduplex und USB
 *
\*---------------------------------------------------------------------------*/
#ifndef __BLK_H_
#define __BLK_H_

#include "cap20_pr.h"

#if !defined(KILL_NT_MODE)
#if CONFIG_FBOX_UBIK2 == 3
#define DECT
#endif/*--- #if (CONFIG_FBOX_UBIK2 == 3) ---*/
#endif

/*---------------------------------------------------------------------------*\
 * Callback-Funktion fuer Empfang
 *   wird von BLK aufgerufen, wenn fertig empfangener Datenbereich vorliegt
 * EINGABE - Kanal-Kennung
 *         - Zeiger auf empfangenen Datenbereich
 *         - Groeße des empfangenen Datenbereichs
 *         - Blockstatus: BS_CONT  Block wird fortgesetzt (kein Blockende)
 *                        BS_END   Blockende
 *                        BS_ERROR Fehler (und implizit Blockende)
\*---------------------------------------------------------------------------*/
typedef enum
{
  BLK_BS_CONT  = 0,
  BLK_BS_END   = 1,
  BLK_BS_ERROR = 2
} BStat;

/*---------------------------------------------------------------------------*\
 * Fehlerrückmeldungen / spezielle Statusmeldungen
\*---------------------------------------------------------------------------*/
#define E1_ERR_NOT_OPEN             1
#define E1_ERR_ALREADY_OPEN         2
#define E1_ERR_DATA                 3
#define E1_ERR_CLOSE_ILVL           4
#if defined(ATM)
#define E1_ERR_ADSL_SHOWTIME        5
#define E1_ERR_ADSL_NO_SHOWTIME     6
#endif
#define E1_CAPICODEC_ERROR          7

/*---------------------------------------------------------------------------*\
 * Initialisierung des Moduls
 *   passive Karten: Durchführung eines Hardware-Resets, anschließend muß auf
 *     auf die Register der Karten zugegriffen werden können.
 * EINGABE - Port zum externen ISDN-Gerät (bei V24 COM1 / COM2)
 *         - Irq-Nr. des externen Geräts (bei F!CC)
 *         - Callback-Funktion zur Signalisierung, daß Öffnen abgeschlossen ist 
 *         - Callback-Funktion zur Signalisierung, daß Schließen beendet ist
 *         - Callback-Funktion fuer Empfangsmeldung
 *         - Callback-Funktion fuer Sendeanforderung
 *         - Callback-Funktion fuer Fehlermeldung
 *         - Callback-Funktion Start des D1-Stack-Timers
 *         - Callback-Funktion Stop des D1-Stack-Timers
 *         - maximale Blockgroeße Rx/Tx
\*---------------------------------------------------------------------------*/
# if defined (__linux__)
int
#else/*--- # if defined (__linux__) ---*/
void 
#endif/*--- #else ---*//*--- # if defined (__linux__) ---*/
    BLK_Init(unsigned int Base,
              unsigned int Irq,
              void (*OnOpenReady)(BCHAN),
#if defined(ATM)
              void (*OnCloseReady)(BCHAN, unsigned int),
#else
              void (*OnCloseReady)(BCHAN),
#endif
              void (*OnRx)(BCHAN, BYTE *, unsigned int, unsigned int),
#if defined(C4) || (defined(ATM) && !defined(ATM_USB))
              unsigned int (*OnTx)(BCHAN, BYTE *),
#else
              unsigned int (*OnTx)(BCHAN, BYTE **, unsigned int *),
#endif
              void (*OnError)(BCHAN, unsigned int),
              void (*SetTimer)(unsigned int, unsigned int),
              void (*StopTimer)(unsigned int),
#if defined(ATM)
              void (*ManuInd)(unsigned int,
                              unsigned int,
                              unsigned char*,
                              unsigned int),
#endif /* #if defined(ATM) */
              unsigned int MaxBlockSize);

/*---------------------------------------------------------------------------*\
 * Verlassen des Moduls
\*---------------------------------------------------------------------------*/
void BLK_Deinit(void);

/*---------------------------------------------------------------------------*\
 * Kanaele scharfschalten
 *   passive Karten: Erst bei Aufruf dieser Funktion ist der Treiber bereit,
 *     Interrupts von der Karten zu verarbeiten. 
\*---------------------------------------------------------------------------*/
void BLK_Start(void);

/*---------------------------------------------------------------------------*\
 * Oeffnen eines Kanals
 *   Das Oeffnen des Kanals in der Block-Ebene wird mit dieser Funktion         
 *   gestartet. Der Kanal ist erst dann vollstaendig geoeffnet, wenn die Block-
 *   ebene die entsprechende Callback-Funktion aufruft (s. BLK_Init). Davor
 *   ist keine Datenuebertragung auf dem Kanal und auch keine erneutes Oeffnen
 *   erlaubt. Ein vollstaendig offener Kanal darf durch erneuten Aufruf dieser
 *   Funktion mit einem anderen Protokoll neu geöffnet werden, ohne zuvor
 *   geschlossen zu werden.
 * EINGABE - Kanal-Kennung
 *         - Protokoll-Kennung (HDLC, Bit-Transparent, V110, Fax, Modem, GSM)
 *         - Kanalbelegung (z.Zt. pro B-Kanal: BYTE ChannelAlloc[2])
 *         - empfohlene Puffergroessse
 *         - Rueckgabe der von BLK-Ebene unterstuetzen E1-Protokolle
\*---------------------------------------------------------------------------*/
#define BLK_PROTO_HDLC                  	    0
#define BLK_PROTO_TRANSP_LINEAR         	    1
#define BLK_PROTO_TRANSP_LINEAR16KHZ    	    2
#define BLK_PROTO_TRANSP_PACKET    	            3
#define BLK_PROTO_TRANSP                	    4
#define BLK_PROTO_DIALTONE              	    5
#define BLK_PROTO_SPECDIALTONE             	    6
#define BLK_PROTO_ALERT_TONE            	    7
#define BLK_PROTO_BUSY_TONE             	    8
#define BLK_PROTO_FALLBACK_BUSY_TONE    	    9
#define BLK_PROTO_FAST_BUSY_TONE    	        10
#define BLK_PROTO_SITONE             	        11
#define BLK_PROTO_CLIP_DETECT				    12
#define BLK_PROTO_HOLDTONE              	    13 
#define BLK_PROTO_HOLD_ALERT_TONE       	    14

#define MOH_BUFFER_SIZE      (0x8000) /* min. 32 kByte */
#if defined(MOH_BUFFER_SIZE)
extern unsigned char MOH_BUFFER[MOH_BUFFER_SIZE];
#endif

void BLK_Activate(BCHAN BChan, unsigned int Protocol, BYTE* ChannelAlloc,
                  unsigned int TxBlockSize, unsigned int RxBlockSize, unsigned long* RemoteProtocol);

/*---------------------------------------------------------------------------*\
 * Schließen eines Kanals
 *   Mit dieser Funktion wird das Schließen eines Kanals eingeleitet. Die     
 *   Block-Ebene sorgt dafür, daß alle Daten, die sie vor dem Aufruf dieser
 *   Funktion erhalten hat, abgesendet werden, und schließt dann erst den
 *   Kanal. Anschließend signalisiert sie durch Aufruf der Callback-Funktion
 *   für Schließen (s. BLK_Init), daß der Kanal korrekt geschlossen wurde. 
 *   Nach Aufruf dieser Funktion stellt die Block-Ebene keine neuen Sendedaten-
 *   anforderungen (TxData-Callback) mehr an die Ebene 1.
 * EINGABE - Kanal-Index
\*---------------------------------------------------------------------------*/
void BLK_Deactivate(BCHAN BChan);

/*--------------------------------------------------------------------------------*\
 * fuer FAX im PCMRouter
\*--------------------------------------------------------------------------------*/
void BLK_SetFaxParam(unsigned BChan, unsigned T30_Ext, unsigned T30_ResOpt, unsigned T30_Format,
                     unsigned char *T30_StationID, unsigned char *T30_HeadLine);

/*---------------------------------------------------------------------------*\
 * Start des Sendevorgangs
 *   Durch BLK_TxStart wird BLK veranlaßt, Sendedaten anzufordern und diese
 *   anschließend zu senden. Bei Abschluß des Sendens erfolgt automatisch eine
 *   erneute Anforderung weiterer Sendedaten. Erst wenn diese Anforderung
 *   abgelehnt wird, muá ein spaeterer Sendevorgang erneut durch BLK_TxStart
 *   angestoßen werden.
 *   BLK_TxStart darf auch waehrend des Sendens aufgerufen werden, hat dann aber
 *   keine Auswirkung.
 * EINGABE - Kanal-Kennung
\*---------------------------------------------------------------------------*/
void BLK_TxStart(BCHAN BChan);

/*---------------------------------------------------------------------------*\
 * Abbruch des Sendevorgangs
 *   Nach BLK_Flush werden keine weiteren Zeichen mehr gesendet. Die an BLK
 *   Uebergebenen Sendedaten sind damit freigegeben und werden von BLK nicht
 *   mehr angefaßt. Fuer weiteres Senden muß BLK zunaechst neue, gueltige
 *   Sendedaten anfordern (geschieht erst nach Aufruf von BLK_TxStart).
 * EINGABE - Kanal-Kennung
 *         - Sofortiger Abbruch: 
 *               FALSE: Nur der Datenbereich der Sendedaten wird freigegeben
 *               TRUE:  Die Hardware wird zusätzlich veranlaßt, ab sofort
 *                      kein einziges Zeichen des angefangenen Sendeblocks
 *                      mehr auszusenden.
\*---------------------------------------------------------------------------*/
void BLK_Flush(BCHAN BChan, unsigned int Abort);

/*---------------------------------------------------------------------------*\
 * Protokoll-Test für Block-Ebene
 * AUSGABE - RETURN == INF_NoError   Protokolltest erfolgreich abgeschlossen
 *                  != INF_NoError   Fehler, Rückgabe ist Fehlerwert
\*---------------------------------------------------------------------------*/
unsigned int BLK_ProtocolTest(_cap20_B1Protocol     B1Proto,
                              _cap20_protoB1Params* B1ProtoParams);

/*---------------------------------------------------------------------------*\
 * Ein-/Ausschalten des Timer-IRQ (für passive Karten)
\*---------------------------------------------------------------------------*/
#if defined(C_PASSIV)
void BLK_EnableTimer(void);
void BLK_DisableTimer(void);
#endif

/*---------------------------------------------------------------------------*\
 * Timeout des Ebene1-Timers behandeln
 * EINGABE - Controller-Kennung
 *           - bei F!C DSL: 0 ISDN  1 ADSL 
 *           - sonst:       immer 0
\*---------------------------------------------------------------------------*/
#if defined(ATM)
void BLK_HandleTimer(unsigned int Controller);
#else
void BLK_HandleTimer(void);
#endif

/*---------------------------------------------------------------------------*\
 * Abfrage der EEPROM-Daten 
 * EINGABE - Controller-Kennung
 *           - bei C4: 0 bis 3
 *           - sonst:  immer 0
 *         - Buffer für Rückgabe
 *         - Buffergröße
 * AUSGABE - Anzahl gelesenener Zeichen
\*---------------------------------------------------------------------------*/
unsigned int BLK_EepromReadBuffer(unsigned int   Controller,
                                  unsigned char* Buffer,
                                  unsigned int   MaxBytes);

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void BLK_Poll(void);

/*---------------------------------------------------------------------------*\
 * Steuerung des Loopback-Modus für die ISDN-B-Kanäle
 * EINGABE - Aktivierung
 *           TRUE: einschalten, sonst: ausschalten
\*---------------------------------------------------------------------------*/
void BLK_HardwareLoopback(unsigned int Activate);

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void BLK_SendAnalogAB(unsigned short Function,
                      unsigned char* Data,
                      unsigned int   Length);

#if defined(C_PASSIV)
/*---------------------------------------------------------------------------*\
 * "Power Down"-Zustand vorbereiten
\*---------------------------------------------------------------------------*/
void BLK_PowerDown(void);

/*---------------------------------------------------------------------------*\
 * Resynchronisation nach einem "Power Down"-Zustand
 * EINGABE - Zustand der Hardware:
 *           - TRUE:  Reset, Hardware muß komplett neu initialisiert werden
 *           - FALSE: Hardware war während "Power Down" durchgehend aktiv
\*---------------------------------------------------------------------------*/
void BLK_PowerUp(unsigned int Initialize);
#endif

#if defined(ATM)
/*---------------------------------------------------------------------------*\
 * Auslesen der freigegebenen Blockgröße in Senderichtung
 * AUSGABE - RETURN: Blockgröße
\*---------------------------------------------------------------------------*/
unsigned int BLK_GetTxSize(void);

/*---------------------------------------------------------------------------*\
 * Senden von Manu-Requests an die Hardware
 * EINGABE - Datenblock
 *         - Größe
\*---------------------------------------------------------------------------*/
void BLK_MessageTx(unsigned char* Data, unsigned int Len);

/*---------------------------------------------------------------------------*\
 * Bearbeitung von Manu-Indications im Scheduler-Context
 *   - dient zur Überführung von Interrupt- in Scheduler-Kontext
\*---------------------------------------------------------------------------*/
void BLK_ManuInd(unsigned int Index);
#endif

/*---------------------------------------------------------------------------*\
 * Status, ob DECT angeschlossen ist
 * AUSGABE - RETURN: FALSE: DECT nicht vorhanden
 *                   TRUE:  DECT vorhanden
\*---------------------------------------------------------------------------*/
unsigned int BLK_DECTExists(void);
#if (CONFIG_FBOX_UBIK2 == 3) && defined(DECT)

/*---------------------------------------------------------------------------*\
 * DECT-Configmeldungen abschicken
 * EINGABE - Datenblock
 *         - Größe
 * AUSGABE - RETURN: FALSE: DECT nicht vorhanden / Speicherfehler
 *                   TRUE:  erfolgreich abgeschickt
\*---------------------------------------------------------------------------*/
unsigned int BLK_DECTConfigTx(unsigned char* Buffer, unsigned int Length);

/*---------------------------------------------------------------------------*\
 * Start eines DECT-Firmware-Updates einleiten
\*---------------------------------------------------------------------------*/
void BLK_DECTUpdateStart(void);

/*---------------------------------------------------------------------------*\
 * Ende eines DECT-Firmware-Updates signalisieren
\*---------------------------------------------------------------------------*/
void BLK_DECTUpdateFinish(void);

/*---------------------------------------------------------------------------*\
 * Sendedaten (Update-Endpoint) für DECT abschicken (oberes Ende)
 * EINGABE - Datenblock
 *         - Größe
 * AUSGABE - RETURN: FALSE: DECT nicht vorhanden / Speicherfehler
 *                   TRUE:  erfolgreich abgeschickt
\*---------------------------------------------------------------------------*/
unsigned int BLK_DECTUpdateStoreTx(unsigned char* Buffer, unsigned int Length);

/*---------------------------------------------------------------------------*\
 * Sendedaten (Update-Endpoint) für DECT abschicken
 * EINGABE - Datenblock
 *         - Größe
 * AUSGABE - RETURN: FALSE: DECT nicht vorhanden / Speicherfehler
 *                   TRUE:  erfolgreich abgeschickt
\*---------------------------------------------------------------------------*/
unsigned int BLK_DECTUpdateTx(unsigned char* Buffer, unsigned int Length);

/*---------------------------------------------------------------------------*\
 * DECT-TAMStatus-Meldungen abschicken
 * EINGABE - Datenblock
 *         - Größe
 * AUSGABE - RETURN: FALSE: DECT nicht vorhanden / Speicherfehler
 *                   TRUE:  erfolgreich abgeschickt
\*---------------------------------------------------------------------------*/
unsigned int BLK_DECTTAMStatusTx(unsigned char* Buffer, unsigned int Length);

/*---------------------------------------------------------------------------*\
 * DECT-PhoneBook-Meldungen abschicken
 * EINGABE - Datenblock
 *         - Größe
 * AUSGABE - RETURN: FALSE: DECT nicht vorhanden / Speicherfehler
 *                   TRUE:  erfolgreich abgeschickt
\*---------------------------------------------------------------------------*/
unsigned int BLK_DECTPhoneBookTx(unsigned char* Buffer, unsigned int Length);

/*---------------------------------------------------------------------------*\
 * Firmware-Version des DECT-Moduls anfordern
\*---------------------------------------------------------------------------*/
void BLK_DECTGetFirmwareVersion(void);

/*---------------------------------------------------------------------------*\
 * Einschalten von DECT
\*---------------------------------------------------------------------------*/
void BLK_DECTControlActivate(void);

/*---------------------------------------------------------------------------*\
 * Abschalten von DECT
\*---------------------------------------------------------------------------*/
void BLK_DECTControlDeactivate(void);
#endif
#if defined(PLC)
/*---------------------------------------------------------------------------*\
 * dest und src können identisch sein!
 * RetVal: BufferLen in Bytes
\*---------------------------------------------------------------------------*/
unsigned int Block_PCM16to8(unsigned char *dest, signed short *src, unsigned int BufferLen);

/*---------------------------------------------------------------------------*\
 * dest dürfen nicht identisch sein, dest muss Elements * sizeof(short) Bytes gross sein
 * RetVal: BufferLen in Bytes
\*---------------------------------------------------------------------------*/
unsigned int Block_PCM8to16(signed short *dest, unsigned char *src, unsigned int BufferLen);

/*---------------------------------------------------------------------------*\
 * srcdest muss so gross sein, das Elements * sizeof(short) reinpassen
 * RetVal: BufferLen in Bytes
\*---------------------------------------------------------------------------*/
unsigned int Block_PCM8to16OneBuffer(unsigned char *srcdest, unsigned int BufferLen);

/*---------------------------------------------------------------------------*\
 * convert PCM8 to linear PCM16 by a table lookup
\*---------------------------------------------------------------------------*/
extern const signed short convpcm_8to16[256];
#define PCM8toLinPCM16(pcm8) convpcm_8to16[pcm8]
#endif/*--- #if defined(PLC) ---*/

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned int BLK_Support_B1Protocol(_cap20_B1Protocol CAPI20_B1Proto);
unsigned int BLK_Support_B2Protocol(_cap20_B2Protocol CAPI20_B2Proto);
unsigned int BLK_Support_B3Protocol(_cap20_B3Protocol CAPI20_B3Proto);
unsigned int BLK_Support_InternalCODECS(_cap20_B1Protocol CAPI20_B1Proto);
int BLK_GetCodecErrorCode(unsigned BChan, unsigned char **ncpi);

#endif /*--- #ifndef __BLK_H_ ---*/
