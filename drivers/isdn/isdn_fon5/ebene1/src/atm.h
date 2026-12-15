/*---------------------------------------------------------------------------*\
 *
 *  $Id: atm.h 1.1 2004/01/26 12:22:24Z mpommerenke Exp $
 *
 *  $Log: atm.h $
 *  Revision 1.1  2004/01/26 12:22:24Z  mpommerenke
 *  Initial revision
 *  Revision 1.4  2002/11/13 08:33:28Z  NPansch
 *  - NP: Bereinigung des Kommentars (ANSI C)
 *  Revision 1.3  2001/05/31 13:49:22Z  NPansch
 *  - NP: Timer und "WAZ control channel" ergänzt
 *  Revision 1.2  2001/04/05 14:41:19Z  NPansch
 *  - NP/RR: Umbau der ATM-Manufacturer-Funktion;
 *        Trennen der ADSL-LM-Infos aus dem Datenpfad
 *  Revision 1.1  2001/03/14 15:14:55Z  NPansch
 *  Initial revision
 *
\*---------------------------------------------------------------------------*/

#ifndef __ATM_H__
#define __ATM_H__

#ifdef __cplusplus
extern "C" {
#endif

	
#include "basetype.h"
#include "capi20.h"

/*---------------------------------------------------------------------------*\
    Typdefinition VCC-Handle
\*---------------------------------------------------------------------------*/
struct ATM_virtual_connection;
typedef struct ATM_virtual_connection ATM_VCC;

/*---------------------------------------------------------------------------*\
    Initialisierung
    E: - Callback für dynamische Speicherreservierung (malloc)
       - Callback für dynamische Speicherfreigabe (free)
       - Callback für Tx Trigger (lokal erzeugte Daten sind zu senden)
\*---------------------------------------------------------------------------*/
void ATM_Init(
	void *(*malloc_func)(size_t size),
	void (*free_func)(void *ptr),
	void (*TxTrigger)(void),
	void (*SetTimer)(unsigned Time, unsigned char Context),
	void (*StopTimer)(void)
	);

/*---------------------------------------------------------------------------*\
    Deinitialisierung
      Freigabe des gesamten dynamisch alloziierten Speichers
      danach kein Aufruf irgendwelcher Callback-Funktionen
      sinnvolles ignorieren der eventuell noch aufgerufebnen IrqFunktionen
\*---------------------------------------------------------------------------*/
void ATM_DeInit(void);

/*---------------------------------------------------------------------------*\
    VCC-Typen
\*---------------------------------------------------------------------------*/
#define VCC_TYPE_AAL5		0	/* AAL5 */
#define VCC_TYPE_ETH		1   /* RFC 1483, Bridged Ethernet/802.3 */
#define VCC_TYPE_PPP		2   /* RFC 2364, PPP over AAL5 */
#define VCC_TYPE_PPP_SIMPLE	3   /* RFC 2364, VC-multiplexed PPP */
#define VCC_TYPE_TRANSPARENT 4  /* ATM-Zellen werden transparent durchgereicht */
/*---------------------------------------------------------------------------*\
    Kanal öffnen
    E: - ATM VPI
       - ATM VCI
       - VCC-Typ (s.o.)
       - Callback für Empfangsdaten-Verarbeitung 
    A: - VCC-Handle, NULL == Fehler
\*---------------------------------------------------------------------------*/
ATM_VCC *ATM_Open (
	unsigned char vpi,
	unsigned short vci,
	int type,
	void (*atm_data_ind)(ATM_VCC *vc, unsigned char *buff, unsigned len)
		      );

/*---------------------------------------------------------------------------*\
    Kanal schließen - klappt immer
    E: - VCC-Handle
\*---------------------------------------------------------------------------*/
void ATM_Close(ATM_VCC *vc);

/*---------------------------------------------------------------------------*\
    Übergabe der zu sendenden Nutzdaten, Aufruf auch im IRQ Kontext
	R:   0 = ok
	    -1 = Packetalloc or Resize Error
		-2 = Len Error 
		-3 = AAL5-Splitup Error
		-4 = VCC-Type not supported
\*---------------------------------------------------------------------------*/
int ATM_TxDataReq(ATM_VCC *vc, unsigned char *Data, unsigned Len);

/*---------------------------------------------------------------------------*\
    TxIrqHandler, der neue Daten anfordert
    E: - Data:  Buffer für TxDaten
    A: - Data
    R:   0 = Buffer gefüllt, mehr Daten verfügbar
         1 = OK, dies ist die letzte verfügbare Zelle
        -1 = leer, keine Daten mehr verfügbar, Rückgabe ungültig
\*---------------------------------------------------------------------------*/
int ATM_TxIrqHandler (unsigned char* Data);

/*---------------------------------------------------------------------------*\
    Emfang (Schnittstelle zu den unteren Schichten)
        Übergabe der empfangenen ATM-Zellen ans ATM-Modul
    E: - Zeiger, ist nach Rückkehr freigegeben
\*---------------------------------------------------------------------------*/
void ATM_RxIrqHandler(unsigned char *Data);

/*---------------------------------------------------------------------------*\
    E: - zu füllender Buffer für Requestdata  (ATM-Statistik)
	R: - Zeiger auf den gefüllten Buffer
\*---------------------------------------------------------------------------*/
_cstruct ATM_ManuRequest (_cstruct RequestData);

/*---------------------------------------------------------------------------*\
    Speicherallozierungsroutinen, fuer  MBuf benoetigt
\*---------------------------------------------------------------------------*/
void *(*ATM_malloc_func)(size_t size);
void (*ATM_free_func)(void *ptr);

/*---------------------------------------------------------------------------*\
    Special ATM-Open fuer WAZ-Kanal
\*---------------------------------------------------------------------------*/
void ATM_Open_ControlChannel(void);

/*---------------------------------------------------------------------------*\
    Special ATM-Close fuer WAZ-Kanal
\*---------------------------------------------------------------------------*/
void ATM_Close_ControlChannel(void);

/*---------------------------------------------------------------------------*\
    ATM-Timer
\*---------------------------------------------------------------------------*/
void ATM_Timer(unsigned char Context);

#ifdef __cplusplus
}
#endif

#endif /* __ATM_H__ */

