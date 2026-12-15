/*-------------------------------------------------------------------------------------*\

    $Header: //AVM-fs01/Entwicklung/Basis/Generierung/ISDN Protokollstacks/src/rcs/manu.h 1.33 2006/07/21 16:15:41Z strevisany Exp $

    $Id: manu.h 1.33 2006/07/21 16:15:41Z strevisany Exp $

    $Log: manu.h $
    Revision 1.33  2006/07/21 16:15:41Z  strevisany
    Revision 1.32  2006/03/15 10:27:54Z  strevisany
    Revision 1.31  2006/02/24 12:18:40Z  strevisany
    Revision 1.30  2006/02/16 18:00:28Z  strevisany
    - CF fuer NT-Mode geht
    Revision 1.29  2006/01/30 16:20:07Z  strevisany
    - Calllog wenn Troja aktiviert
    Revision 1.28  2005/09/06 13:57:21Z  strevisany
    - Traja betrachtet nicht mehr Controllerbeogenen INFO_Request bis auf Keypad und Facilitydata
    Revision 1.27  2005/08/19 07:32:53Z  strevisany
    Revision 1.26  2005/02/24 19:10:07Z  strevisany
    - Analog_ab_Ind _Handler verschoben
    Revision 1.25  2005/02/23 07:21:28Z  strevisany
    Revision 1.24  2004/04/21 12:46:38Z  strevisany
    Revision 1.23  2003/08/06 08:18:13Z  NPansch
    - NP: Manu #12/#13: nach Standby/Hibernate die vorher registrierten ApplIds
          automatisch neu am AP registrieren
    Revision 1.22  2003/07/29 11:28:42Z  mpommerenke
    Revision 1.21  2003/07/11 10:32:26Z  mpommerenke
    Revision 1.20  2003/05/27 08:19:15Z  NPansch
    - NP/KL: ManuDebugPrintf() eingeführt
    Revision 1.19  2003/01/29 08:26:37Z  blabitzke
    Umstrukturierung der Implementierung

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

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
enum _manu_function {
    manu_function_unknown             = 0,
    manu_function_Trace               = 1,
    manu_function_SPID_Query_Status   = 2,
    manu_function_SPID_Change         = 3,
    manu_function_BChannel_Info       = 4,
    manu_function_ATM_ManuRequest_5   = 5,
    manu_function_CAPI_Debugger       = 6,
    manu_function_ATM_ManuRequest_7   = 7,
    manu_function_unused_8            = 8,
    manu_function_BluetoothReq        = 9,
    manu_function_Trace_Old           = 10,
    manu_function_Hardware            = 11,
    manu_function_ATM_Statistic       = 12,
    manu_function_ATM_Internet_Config = 13,
    manu_function_VCOMM_Ctrl          = 97,
    manu_function_VCOMM_Init          = 98,
    manu_function_Troja               = 99
};


#if defined(C_PASSIV)
extern void CAP_MInitResetAllRessourcen(void);
#endif /* defined(C_PASSIV) */
extern void CAP_MInit(void);
extern void CAP_MPowerUp(void);
extern void CAP_MRelease(_cword);
extern void CAP_MTraceInd(unsigned controller, unsigned layer, const BYTE *buf, int len);
extern void ManuREQHandler(_cmsg *cmsg);
extern void ManuRESPHandler(_cmsg *cmsg);
extern void ManuINDHandler(void);
#ifdef CONFIG_FBOX_UBIK2
#if CONFIG_FBOX_UBIK2 == 1
extern void ManuINDHandlerUBIK2(unsigned char* Buffer);
#endif
#endif
#if CONFIG_FBOX_UBIK2 == 3 || CONFIG_FBOX_UBIK2 == 4
extern void ManuINDHandler_DECT(unsigned char* ConfigData);
extern void ManuINDHandler_DECTUpdate(unsigned char* UpdateData);
extern void ManuINDHandler_DECTPhoneBook(unsigned char* Data);
extern void ManuINDHandler_DECTTAMStatus(unsigned char* Data);
#endif
extern unsigned Manu_SaveData(unsigned char *Dest, unsigned MaxLen);
extern void Manu_RestoreData(unsigned char *Source, unsigned DataLen);
extern void SpidNotifyResult (unsigned index, unsigned result);
extern void MANU_Ind(BYTE __far *buf);
#if defined(VCOMM) || defined(BT_ACCESS) || defined(ATM) || (defined(FRITZX) && defined(__linux__))
extern void VCommCtrlApplCleanup(_cword ApplId);
#endif /*--- #if defined(VCOMM) || defined(BT_ACCESS) || defined(ATM) || (defined(FRITZX) && defined(__linux__)) ---*/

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

/*--- #define DEBUG ---*/
#ifdef DEBUG
    extern void printstruct(unsigned char *p);
#   define ManuDebugPrintf(a)     CA_PRINTF a
#else /*--- #ifdef DEBUG ---*/
#   define printstruct(a)
#   define ManuDebugPrintf(a)
#endif /*--- #else ---*/ /*--- #ifdef DEBUG ---*/


#ifdef __cplusplus
}
#endif

#endif /* MANU_H */
