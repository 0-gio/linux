/*-------------------------------------------------------------------------*\

 * $Id: pppoe.h 1.4 2003/04/02 13:05:30Z mpommerenke Exp $

 * $Log: pppoe.h $
 * Revision 1.4  2003/04/02 13:05:30Z  mpommerenke
 * Revision 1.3  2002/04/29 08:35:26Z  MPlein
 * -MP: MemSub_Malloc/MemSub_Free in MBuf-Modul fest verankert
 * Revision 1.2  2001/08/30 15:54:37Z  Strevisany
 * - ST: Anpassung an ARM/Aladin3
 * Revision 1.1  2001/05/08 15:58:14Z  mplein
 * Initial revision

\*-------------------------------------------------------------------------*/
/* RCS-Version bei šbernahme aus der Stocki-Abteilung war 1.7 */
#ifndef _PPPOE_H_
#define _PPPOE_H_

#include "basetype.h"
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined(PPPoEther) || (defined(BLKFN) && defined(BT_ACCESS) && !defined(STACK))

#ifdef __cplusplus
extern "C" {
#endif

#define PPPOE_TIMEOUT       1   /* 1 Sekunde */
#define PPPOE_RETRYCOUNT    3   /* 1 + 2 + 4 Sekunden */

#ifndef PPPOE_ETH_ALEN
#define PPPOE_ETH_ALEN    6
#endif

enum pppoe_connect_state {
   pppoe_free,
   pppoe_sinit,             /* PADI sent, waiting for PADO */
   pppoe_soffer,            /* PADO received, PADR sent, waiting for PADS */
   pppoe_connected,         /* PADS received */
   pppoe_disconnecting,     /* PADT sent, wait for ack ... */

   pppoe_listen,                        /* AC-mode */
   pppoe_listenwait,            /* PADI received, connectrequest called */
   pppoe_roffer                         /* PPPoEAccept(), PADO sent, wait for PADR */
};

typedef struct PPPoE_Channel {

    unsigned char    mac[PPPOE_ETH_ALEN];
    unsigned short   sid;
    char            *srvname;
    char            *acname;
    enum pppoe_connect_state state;

        unsigned int     incomming:1,
                             reserved:31;

    unsigned long    recvdiscpackets;
    unsigned long    sentdiscpackets;
    unsigned long    recvsesspackets;
    unsigned long    sentsesspackets;

} PPPoE_CHANNEL;


typedef struct PPPoE_LISTENINFO {
        char *acname;
        char **srvnames;
        void (*connectrequest)(int handle, PPPoE_CHANNEL *chan, void *param);
        void *param;
} PPPoE_LISTENINFO;

typedef struct PPPoE_Statistic {
    unsigned long nconnections;
    /* */
} PPPoE_STATISTIC;

enum pppoe_error {
    pppoe_ok=0,
    pppoe_user_abort=0x11,           /* Disconnect while connecting */
    pppoe_timeout=0x12,              /* timeout auf unserer Seite */
    pppoe_ac_parameter_mismatch=0x13,/* AC generiert unverstaendliches Paket */
    pppoe_service_name_error=0x14,   /* Tag "Service-Name-Error" empfangen */
    pppoe_ac_system_error=0x15,      /* Tag "AC-System-Error" empfangen */
    pppoe_generic_error=0x16,        /* Tag "Generic-Error" empfangen */
    pppoe_null_sid=0x17              /* sessionid 0 oder 0xffff in PADS */
};

typedef struct PPPoE_Interface {
    /*
     * Protocol Callbacks
     */
    int (*AC_suitable)(void *handle, PPPoE_CHANNEL *chan);
                            /*
                             * Wird aufgerufen, wenn ein PADO
                             * empfangen wurde. Wenn die Funktion
                             * 0 liefert, wird das PADO ignoriert.
                             * Wenn der Funktionspointer 0 ist,
                             * wird auf jedes PADO reagiert.
                             */
    void (*connected)(void *handle);
                            /*
                             * Wird aufgerufen, wenn ein PADS mit
                             * gueltiger SessionId empfangen wurde.
                             * (state: pppoe_connected)
                             * Die Funktion PPPoEDisconnect()
                             * muss aufgerufen werden, wenn die
                             * Verbindung nicht bedient werden kann.
                             */
    void (*framereceived)(void *handle, MBUF *packet);
                            /*
                             * Wird nur im state pppoe_connected
                             * aufgerufen. Packet enthaelt einen
                             * PPP-Frame beginnend mit der Protocolid.
                             */
    void (*disconnected)(void *handle, enum pppoe_error error, char * ErrorMsg);
                            /*
                             * Wird aufgerufen, wenn die Verbindung unterbrochen
                             * oder nicht aufgebaut werden konnte.
                             * Nach dem Aufruf ist das "handle" ungueltig.
                             * "ErrorMsg" ist nur gesetzt, wenn ein entsprechendes
                             * Tag vom AC geliefert wurde.
                             */
    void (*get_ProductId)(void *handle, unsigned char pid[8]);
                            /*
                             * Schreibt die ProductId auf "pid". Wird beim Capi_Connect_Req mitgegeben
                             */

} PPPoE_INTERFACE;

typedef struct PPPoE_EtherDriver {
    /*
     * Ethernet-Driver Funktionen
     */
    void (*get_mac_addr)(void *etherdevice, unsigned char mac[6]);
                            /*
                             * Liefert die Mac-Addresse der LAN-Karte,
                                                         * die durch "etherdevice" identifiziert wird.
                             * Die Adresse wird als Absenderadresse
                                                         * in die mit send_ethernet_frame zu verschickende
                                                         * Pakete geschreiben.
                             */
    void (*send_ethernet_frame)(void *etherdevice, MBUF *packet, void *CapiHandle);
                            /*
                             * Versenden eines PPPoE-Frames.
                                                         * Das Paket beginnt mit dem Ethernetheader,
                                                         * alle Daten sind eingefuellt.
                                                         * Das Paket soll auf die LAN-Karte "etherdevice"
                                                         * geschickt werden.
                                                         * CapiHandle: wird transparent durchgereicht
                                                         */

} PPPoE_ETHERDRIVER;


#define PPPOEERR_NOMEMORY       -1  /* kein Speicher fuer Packet */
#define PPPOEERR_PARAMETER      -2  /* illegales Parameter */
#define PPPOEERR_INIT           -3  /* PPPoEInit wurde nicht aufgerufen */
#define PPPOEERR_LIMIT          -4  /* die Anzahl maximaler Verbindungen */
#define PPPOEERR_TIMER          -5  /* Timercb-Module lieferte einen Fehler */
#define PPPOEERR_DISCONNECTING  -6  /* PPPoEDisconnect zweimal aufgerufen */
#define PPPOEERR_NOTCONNECTED   -7  /* nicht verbunden */
#define PPPOEERR_WRONGSTATE             -8  /* Falscher Status (PPPoEAccept/Ignore) */

/*
 * Setzen der Ethernetdriverfunktionen und des Timercontextes.
 * tcb:
 *     context fuer tcbcontext
 * eth:
 *     Pointer auf statische Struktur.
 */
struct timercb_context;
extern int PPPoEInit(struct timercb_context *tcb,
                                         PPPoE_ETHERDRIVER *eth
                                         );

/*
 * Freigabe aller Resourcen.
 */
extern void PPPoEExit(void);

/*
 * Aufbau einer PPPoE-verbindung
 *
 * handle:
 *     Handle fuer die Funktionen in "iface".
 * iface:
 *     Pointer auf statische Struktur.
 * ServiceName:
 *     Tag "Service-Name" fuer PADI (kann auf dem Stack liegen
 *     oder kann auch 0 sein)
 *     Der Name wird nur bis zum 255ten Zeichen beruecksichtigt.
 * etherdevice:
 *     Die LAN-Karte ueber die die Verbindung aufgebaut werden soll.
 *     Der Wert wird als erster Parameter an den Callback get_mac_addr()
 *     und send_ethernet_frame() uebergeben. Mit PPPoEReceive() empfangen
 *     Pakete werden fuer die Verbindung nur beruecksichtigt, wenn das
 *     "etherdevice" uebereinstimmt.
 *
 * Returnwert:
 *     Ein nicht negatives "handle" fuer die Verbindung,
 *     Parameter fuer PPPoESend, ....
 *     < 0 ist Fehler.
 *
 */
extern int PPPoEConnect(void *handle, PPPoE_INTERFACE *iface, char *ServiceName, void *etherdevice);

/*
 * Listen auf PPPoE-Verbindungswuensche
 *
 * Setup/unsetup listen.
 *
 * linfo:
 *     Pointer auf statische Struktur.
 *     0 - unsetup listen
 *     * - setup listen with linfo
 *
 * Returnwert:
 *     0 - Verbidnung wird angenommen.
 *     * - Fehler.
 *
 */
extern int PPPoEListen(PPPoE_LISTENINFO *linfo);

/*
 * Accept eines PPPoE-Verbindungswuensches nach callback
 * "connectrequest"
 *
 * Aufruf darf nur im "pppoe_listenwait" Status erfolgen.
 *
 * handle:
 *     Parameter handle von connectrequest.
 * ihandle:
 *     Handle fuer die Funktionen in "iface".
 * iface:
 *     Pointer auf statische Struktur.
 *
 * Returnwert:
 *     0 - Verbindung wird angenommen.
 *     * - Fehler.
 *
 */
extern int PPPoEAccept(int handle, void *ihandle, PPPoE_INTERFACE *iface);

/*
 * Ignorieren eines PPPoE-Verbindungswuensches nach callback
 * "connectrequest"
 *
 * Aufruf darf nur im "pppoe_listenwait" Status erfolgen.
 *
 * handle:
 *     Parameter handle von connectrequest.
 *
 * Returnwert:
 *     0 - Verbindung wird ignoriert.
 *     * - Fehler.
 *
 */
extern int PPPoEIgnore(int handle);

/*
 * Senden eines PPP-Frames
 *
 * Aufruf darf nur im "pppoe_connected" Status erfolgen.
 *
 * handle:
 *      Returnwert von PPPoEConnect().
 * packet:
 *      PPP-Frame beginnend mit der unkomprimierten ProtocolId,
 *      Das Packet wird konsumiert und spaeter freigegeben.
 *
 * Returnwert:
 *      0 - Paket wird uebertragen.
 *      * - Fehler
 */
extern int PPPoESend(int handle, MBUF *packet, void *CapiHandle);

/*
 * Abfrage der Channelinformationen eines handles.
 *
 * handle:
 *      Returnwert von PPPoEConnect().
 * info:
 *      Zeiger auf Speicher in die die Infos reinkopiert werden.
 *
 * Returnwert:
 *      0 - info ist gefuellt
 *      * - Fehler
 */
extern int PPPoEChannelInfo(int handle, PPPoE_CHANNEL *info);

/*
 * Die PPP-Verbindung sollte nach einem erfolgten
 * LCP-Connect per LCP-Termrequest unterbrochen werden.
 * Daraufhin sollte der AC eine PADT generieren und
 * der "disconnected"-Callback aufgerufen werden.
 *
 * handle:
 *      Returnwert von PPPoEConnect().
 *
 * Returnwert:
 *      0 - Disconnect angetriggert.
 *      * - Fehler
 */
extern int PPPoEDisconnect(int handle);

/*
 * Statistiken abholen.
 *
 * info:
 *      Zeiger auf Speicher in die die Infos reinkopiert werden.
 *
 */
extern void PPPoEStatistic(PPPoE_STATISTIC *info);

/*
 * Statistiken zuruecksetzen.
 */
extern void PPPoEResetStatistic(void);


/*
 * returncode != 0, wenn es ein PPPoEFrame ist.
 */
extern int PPPoEIsPPPoEFrame(MBUF *packet);

/*
 * Wird aus dem Ethernet-Treiber mit Paketen mit Ethernetheader
 * aufgerufen, nachdem die Funktion "PPPoEIsPPPoEFrame" sie als
 * PPPoE-Frame identifiziert hat.
 * Das Packet wird vom PPPoE-Stack konsumiert und spaeter freigegeben.
 *
 * etherdevice:
 *     Identifiziert die LAN-Karte auf der das Paket empfangen wurde.
 *     (Siehe letzer Paramter von PPPoEConnect).
 * packet:
 *     Das empfangene Paket einschliesslich Ethernetheader.
 */
extern int PPPoEReceive(void *etherdevice, MBUF *packet);

#ifdef __cplusplus
}
#endif

#endif /*--- #if defined(PPPoEther) || (defined(BLKFN) && defined(BT_ACCESS) && !defined(STACK)) ---*/

#endif

