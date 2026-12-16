/*---------------------------------------------------------------------------*\

 * $Id: e1.h 1.22 2006/02/16 18:00:26Z strevisany Exp $

 * $Log: e1.h $
 * Revision 1.22  2006/02/16 18:00:26Z  strevisany
 * - CF fuer NT-Mode geht
 * Revision 1.21  2005/08/23 15:26:17Z  strevisany
 * Revision 1.20  2005/07/28 08:09:18Z  strevisany
 * Revision 1.19  2005/06/29 14:17:47Z  NPansch
 * - NP: E1_Handler() auch bei ATM (alte Warning beseitigt)
 * Revision 1.18  2000/07/13 13:23:44Z  HJOrtmann
 * - HJO: Vorbereitungen Powermanagement (C_PASSIV)
 * Revision 1.17  1999/08/04 08:08:05Z  HJOrtmann
 * - HJO/NP: neue E1 Schnittstelle
 * Revision 1.16  1999/08/03 09:53:23Z  HJOrtmann
 * - HJO: E1 Schnittstelle
 * Revision 1.15  1999/08/02 12:02:16Z  HJOrtmann
 * - HJO et al: neue Analaog Schnittstelle (analog.h)
 * Revision 1.14  1999/05/04 13:20:03  HJOrtmann
 * - HJO/MP: - C4 ƒnderungen, d.h. Unterst¸tzung mehrerer
 *             Interfaces (D_MAX_CHANNEL)
 *           - D2_NO_LAPD f¸r GSM Unterst¸tzung
 * Revision 1.13  1999/03/05 15:50:27  HJOrtmann
 * - HJO: _ICC entfernt (nmalloc und glmalloc nicht mehr benˆtigt)
 * Revision 1.12  1999/03/02 16:13:02  HJOrtmann
 * - HJO: ARM_CC
 * Revision 1.11  1999/03/02 13:02:08  HJOrtmann
 * - HJO: verst‰rkte Compilerunabh‰ngigkeit; Warnungen reduziert
 * Revision 1.10  1998/01/22 11:01:35  HJOrtmann
 * - HJO: Intelligentes IRQ Management (passive Karten)
 * Revision 1.9  1997/10/10 13:51:36  hjortmann
 * - HJO: gegen endlose _ICC Warnungen
 * Revision 1.8  1997/10/10 12:13:27  DFriedel
 * - Diego/HJO/Roderick: CM_HandleEvents wird so allg. unter Nutzung von
 *                       K&R definiert, da· es mit und ohne Parameter
 *                       implementiert werden kann. Der RÅckgabeparameter
 *                       gibt an, ob ein Interrupt bearbeitet worden ist.
 * Revision 1.7  1997/08/27 09:15:55  HJOrtmann
 * - HJO/MP: S10 f¸r M1/2 vorbereitet
 * Revision 1.6  1997/05/05 11:16:51  HJORTMANN
 * - HJO: Erweiterte Informationen ueber Kanalzustand
 * Revision 1.5  1997/04/21 15:38:46  HJORTMANN
 * - HJO: BChannelAlloc integriert; erweiterte E1 Schnittstelle
 * Revision 1.4  1996/07/30 12:34:24  DFRIEDEL
 * - Diego: E1B_Flush bei Abbau fÅr passive Karten aufrufen, damit die E1
 *          keine Daten der Applikation nach der DisconnectB3Ind benutzt
 * Revision 1.3  1996/07/24 14:33:57  HJORTMANN
 * - HJO/ROD: énderungen wg. T30, jetzt nur noch exportierte Funktionen und
 *            Strukturen
 * Revision 1.2  1996/06/10 10:22:51  DFRIEDEL
 * - Diego: Integration Fax in E1
 *          Aufnahme T30 Funktionen fÅr E1
 * Revision 1.1  1996/03/08 16:21:50  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

#ifndef _E1_H
#define _E1_H

/*---------------------------------------------------------------------------*\
 * include
\*---------------------------------------------------------------------------*/
#include "basetype.h"
#include "cap20_pr.h"

/*---------------------------------------------------------------------------*\
 * Daten¸bergabestruktur f¸r Senden
\*---------------------------------------------------------------------------*/
#ifndef E1_MAX_BUFF
#define E1_MAX_BUFF 3
typedef struct _E1_TXBUFF
{
    PBYTE        pBuffer;
    unsigned int Bufferlen;
} E1_TXBUFF;

typedef E1_TXBUFF E1_TXDATA [E1_MAX_BUFF];
#endif

/*---------------------------------------------------------------------------*\
 * Daten¸bergabestruktur f¸r Empfang
\*---------------------------------------------------------------------------*/
typedef struct _E1_RX_INFO
{
    USHORT  RestByteLimitRx; /* Grˆﬂe des noch nicht belegten Pufferteils    */
    PBYTE   NextRxAddress;   /* Beginn des noch nicht belegten Pufferteils   */
    USHORT* RealRxLength;    /* Referenz auf eine Variable, in der die Anzahl*/
                             /* der wirklich kopierten Bytes einzutragen ist */
    USHORT* TotalRxLength;   /* Referenz auf eine Variable, in der die Anzahl*/
                             /* der empfangenen Bytes einzutragen ist        */
} E1_RX_INFO;

/*---------------------------------------------------------------------------*\
 * Initialisierung
 * EINGABE - maximale Blockgrˆﬂe f¸r Sende-/Empfangsblock
\*---------------------------------------------------------------------------*/
extern int E1_Init(unsigned int Base, unsigned int Irq);

/*---------------------------------------------------------------------------*\
 * Aufr‰umen
\*---------------------------------------------------------------------------*/
extern void E1_Exit (void) ;

/*---------------------------------------------------------------------------*\
 * Betriebsbereitschaft vorbereiten
 * RETURN  - 0: kein Fehler
\*---------------------------------------------------------------------------*/
extern int  E1_Activate(void);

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
 * Abbrechen der aktuellen öbertragungen (Senden und Empfang)
 * EINGABE: - Kanal-Kennung
\*---------------------------------------------------------------------------*/
extern void E1B_FlushTxRx(BCHAN BChan);

/*---------------------------------------------------------------------------*\
 * aktuelle Sendedaten im D-Kanal wegwerfen
\*---------------------------------------------------------------------------*/
extern void E1D_FlushTx(BCHAN DChan);

/*---------------------------------------------------------------------------*\
 * Bereitschaft des D-Kanals pr¸fen
 * EINGABE - Kanal-Kennung (nur D-Kan‰le)
 * RETURN  - == 1: D-Kanal bereit
 *           == 0: D-Kanal nicht bereit
\*---------------------------------------------------------------------------*/
extern int D1_GetState(BCHAN DChan);

/*---------------------------------------------------------------------------*\
 * Protokoll-Pr¸ffunktion f¸r hˆhere Schichten
 * EINGABE - Protokoll-Despriptor aus Ebene 2
 * AUSGABE - Fehlermeldung
\*---------------------------------------------------------------------------*/
extern unsigned int E1B_ProtocolTest(_cap20_proto* Cap20Pro);

/*---------------------------------------------------------------------------*\
 * Abruf der Seriennummer
\*---------------------------------------------------------------------------*/
extern BYTE* GetEEPROMData(unsigned int BaseAdr, BYTE SerialNr[9]);

/*---------------------------------------------------------------------------*\
 * (Trigger f¸r E1-Timer bei smart-devices)
\*---------------------------------------------------------------------------*/
#if defined(VCOMM) || defined(ATM) || (CONFIG_FBOX_UBIK2 == 3) || (CONFIG_FBOX_UBIK2 == 4)
extern void E1_Handler(void);
#endif

/*---------------------------------------------------------------------------*\
 * Timer-Handling f¸r passive Karten
\*---------------------------------------------------------------------------*/
#if defined (C_PASSIV)
extern void E1_EnableTimer (void);
extern void E1_DisableTimer (void);
#if !defined (FRITZX) || defined(__linux__)
extern void E1_PowerDown(void);
extern void E1_PowerUp(unsigned Initialize);
#endif
#endif

/*---------------------------------------------------------------------------*\
 * Interupt-Handler
\*---------------------------------------------------------------------------*/
#if defined(_transputer)
unsigned int __cdecl CM_HandleEvents (void);
#endif

/*-------------------------------------------------------------------------------------*\
 * Einstellung der Tx-Mindestblockgrˆﬂe f¸r Transparent-Protokolle
 * - Aufruf nur bei geschlossenem D-Kanal 
 * EINGABE - Kanal-Kennung (nur B-Kan‰le!)
 *         - Blockgrˆﬂe (32 <= Blockgrˆﬂe <= 512)
\*-------------------------------------------------------------------------------------*/
void E1_SetTxBlockSize(unsigned int BChan, unsigned int TxBlockSize);

#endif /* _E1_H */

