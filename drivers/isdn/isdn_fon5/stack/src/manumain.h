/*-------------------------------------------------------------------------------------*\

    $Header: //AVM-fs01/Entwicklung/Basis/Generierung/ISDN Protokollstacks/src/rcs/manumain.h 1.6 2006/07/21 16:15:43Z strevisany Exp $

    $Id: manumain.h 1.6 2006/07/21 16:15:43Z strevisany Exp $

    $Log: manumain.h $
    Revision 1.6  2006/07/21 16:15:43Z  strevisany
    Revision 1.5  2006/01/30 16:20:08Z  strevisany
    - Calllog wenn Troja aktiviert
    Revision 1.4  2005/09/06 13:57:21Z  strevisany
    - Traja betrachtet nicht mehr Controllerbeogenen INFO_Request bis auf Keypad und Facilitydata
    Revision 1.3  2005/08/19 07:32:53Z  strevisany
    Revision 1.2  2004/04/21 12:46:38Z  strevisany
    Revision 1.1  2003/01/29 08:25:06Z  blabitzke
    Initial revision

\*-------------------------------------------------------------------------------------*/
#ifndef MANU_H
#define MANU_H

/*-------------------------------------------------------------------------------------*\
 * Fuer die Uebersetzung relevante Defines und ihre Bedeutung                          *
 * ==========================================================                          *
 *                                                                                     *
 * AT_C         - Fuer die FRITZ!GSM                                                   *
 *                                                                                     *
 * ATM          - Fuer die FRITZ!Card-DSL                                              *
 *                                                                                     *
 * BLUETOOTH    - Fuer alle Bluetooth-Geraete definiert                                *
 *                BT_ACCESS - Fuer den Accesspoint                                     *
 *                PC_CLIENT - Fuer das BlueFRITZ-USB-Dongle                            *
 *                                                                                     *
 * C_PASSIV     - Software wird fuer eine passive Karte uebersetzt                     *
 *                                                                                     *
 * CAPIDEBUGGER - Debugging fuer aktive Karten                                         *
 *                                                                                     *
 * D_MAXCHANNEL - Anzahl der vorhandenen D-Kanaele                                     *
 *                                                                                     *
 * DEBUG        - Erweitertes Debugging aktivieren                                     *
 *                                                                                     *
 * FRITZX       - Fuer die FRITZ!X-Geraete (einige dort relevante Defines folgen)      *
 *                AnalogDEBUG                                                          *
 *                GOERZEL                                                              *
 *                _STATUS_LED_                                                         *
 *                                                                                     *
 * M3           - Fuer potentielle zukuenftige Entwicklungen                           *
 *                                                                                     *
 * NO_BCHANNEL  - Keine B-Kanaele vorhanden (Software auf der FRITZ!X)                 *
 *                                                                                     *
 * PPPoEther    - Fuer die FRITZ!Card-DSL                                              *
 *                                                                                     *
 * VCOMM        - Zwei-Kanal-Vollduplex-Uebertragungen                                 *
 *                Wenn VCOMM definiert und BLUETOOTH nicht definiert ist, ist USB      *
 *                gemeint                                                              *
 *                                                                                     *
 * VCOMM1       - Nur in Verbindung mit VCOMM; steht fuer Ein-Kanal-Halbduplex-        *
 *                Uebertragungen                                                       *
 *                                                                                     *
 * VCOMM2       - Nur in Verbindung mit VCOMM; steht fuer Anderthalb-Kanal-            *
 *                Vollduplex-Uebertragungen                                            *
 *                                                                                     *
 * TRACE        - Funktionalitaet fuer D-Kanal-Trace                                   *
 *                                                                                     *
 * TROJA        - Rufnummernueberwachung                                               *
 *                                                                                     *
 * USA          - Sonderfunktionalitaet fuer USA-Versionen                             *
\*-------------------------------------------------------------------------------------*/

#ifdef __cplusplus
extern "C" {
#endif

#include "capi20.h"

#if defined(C_PASSIV)
extern void CAP_MInitResetAllRessourcen(void);
#endif /* defined(C_PASSIV) */
extern void CAP_MInit(void);
extern void CAP_MRelease(_cword);
extern void CAP_MTraceInd(unsigned controller, unsigned layer, const BYTE *buf, int len);
extern void ManuREQHandler(_cmsg *cmsg);
extern void ManuRESPHandler(_cmsg *cmsg);
extern void ManuINDHandler(void);
extern unsigned Manu_SaveData(unsigned char *Dest, unsigned MaxLen);
extern void Manu_RestoreData(unsigned char *Source, unsigned DataLen);
extern void SpidNotifyResult (unsigned index, unsigned result);
extern void MANU_Ind(BYTE __far *buf);
#if defined(VCOMM) || defined(BT_ACCESS) || (defined(FRITZX) && defined(__linux__))
extern void VCommCtrlApplCleanup(_cword ApplId);
#endif /*--- #if defined(VCOMM) || defined(BT_ACCESS) || (defined(FRITZX) && defined(__linux__)) ---*/

#define NO_APPLID ((_cword) -1)

#define TROJA_MAX_NUM_LENGTH            32
#define TROJA_DIRECTION_ABGEHEND        0
#define TROJA_DIRECTION_ANKOMMEND       1
#define TROJA_DIRECTION_CALLFORWARDING  2
#define TROJA_DIRECTION_FACILITY        3
#define TROJA_RUF_AKZEPTIEREN           0
#define TROJA_RUF_ABLEHNEN              1
#define TROJA_RUF_RUECKFRAGE            2
#if defined(FRITZX)
unsigned TrojaCheckApplIDisMaster(unsigned ApplID);
#endif
extern unsigned TrojaCheckCall(BYTE *Number, unsigned Direction, unsigned ApplID, unsigned CIPValue, PLCI plci);
extern unsigned TrojaLogCall(BYTE *CalledPartyNumber, BYTE *CallingPartyNumber, unsigned Direction,
					  unsigned ApplID, unsigned CIPValue, unsigned long Duration, int Interface);

#ifdef __cplusplus
}
#endif

#endif /* MANU_H */
