/*-------------------------------------------------------------------------*\

 * $Id: pppoe.c 1.14 2006/10/16 17:09:51Z strevisany Exp $

 * $Log: pppoe.c $
 * Revision 1.14  2006/10/16 17:09:51Z  strevisany
 * Revision 1.13  2004/08/24 08:07:56Z  JGlagau
 * - JGlagau: 64Bit Umgebung
 * Revision 1.12  2003/05/21 10:36:51Z  NPansch
 * - NP: Bugfix: Einbinden von mbuf.h
 * Revision 1.11  2003/04/02 13:05:30Z  mpommerenke
 * Revision 1.10  2003/01/07 10:05:50Z  NPansch
 * - NP/RR: Warnings beseitigt
 * Revision 1.9  2002/10/24 12:23:16Z  NPansch
 * - NP/RR: PPPoE 1.00.09: Ergänzung: Abfrage, ob Timer läuft
 * Revision 1.8  2002/06/05 15:01:37Z  NPansch
 * - NP/RR: PPPoE-Lib 1.00.08
 * Revision 1.7  2002/04/29 08:35:26Z  MPlein
 * -MP: MemSub_Malloc/MemSub_Free in MBuf-Modul fest verankert
 * Revision 1.6  2002/01/18 09:04:25Z  mplein
 * -RR/MP: Freigabe eines allozierten Bereiches im Timermodul bei Exit
 * Revision 1.5  2001/12/19 13:11:37Z  NPansch
 * - NP/RR: PPPoE-Lib 1.00.05: Ergänzung in PPPoE-Header-Prüfung
 * Revision 1.4  2001/06/14 12:58:01Z  NPansch
 * - NP/RR: Default-MAC-Adresse bei falscher (nicht AVM) Adresse im EEPROM
 * Revision 1.3  2001/06/01 10:25:10Z  mplein
 * -RR: Versionsstring add
 * Revision 1.2  2001/05/31 11:41:14Z  mplein
 * -MP/NP: 2 Controller für ATM
 * Revision 1.1  2001/05/08 15:58:15Z  mplein
 * Initial revision

\*-------------------------------------------------------------------------*/

/* $Id: pppoe.c 1.14 2006/10/16 17:09:51Z strevisany Exp $
 *
 * $Log: pppoe.c $
 * Revision 1.14  2006/10/16 17:09:51Z  strevisany
 * Revision 1.13  2004/08/24 08:07:56Z  JGlagau
 * - JGlagau: 64Bit Umgebung
 * Revision 1.12  2003/05/21 10:36:51Z  NPansch
 * - NP: Bugfix: Einbinden von mbuf.h
 * Revision 1.11  2003/04/02 13:05:30Z  mpommerenke
 * Revision 1.10  2003/01/07 10:05:50Z  NPansch
 * - NP/RR: Warnings beseitigt
 * Revision 1.13  2003/01/06 12:58:11  stocki
 * - Compiler-Warnungen reduziert
 *
 * Revision 1.12  2002/10/24 11:19:01  roland
 * BUGFIX zur DSL NDIS WAN / DISCONNECT_B3_IND-Problematik.
 * Zusaetzliche Funktion im Timermodul, die feststellt, ob noch ein Timer aktiv ist.
 * PPPoE Version 1.00.09.
 *
 * Revision 1.11  2002/06/05 13:58:22  calle
 * - Defines fuer draft-carrel-info-pppoe-ext-00.txt eingebaut.
 * - Reaktion auf PADN und PADM (ignorieren) zu Klarheit eingesetzt.
 *
 * Revision 1.10  2002/04/30 14:17:07  roland
 * Version 1.00.08.
 * Kein Return mit -1 bei PPPoE-Discovery Paketen (Funktion PPPoEReceive),
 * die nicht weiter bearbeitet werden. Dies hat zur Folge, dass CAPI
 * die Verbindung abbaut. Deshalb war kein Verbindungssaufbau in Luxemburg
 * über F!C DSL möglich, dort wurde in der PPP Aushandlung ein
 * PADM Paket gesendet (PPPoE-Draft.)
 *
 * Revision 1.9  2002/04/29 09:24:48  roland
 * Doppelte Instanz des MBUF entfernt (Capi4ATM und Capi4PPPoE).
 * PPPoE Version 1.00.07
 *
 * Revision 1.8  2002/01/18 08:50:38  stocki
 * - Versionsupdate wg. Fix im Timer-Modul (Last- und Dauertest bei Frank Bartocha)
 *
 * Revision 1.7  2001/12/19 09:25:13  calle
 * - Workaround fuer NDISWAN. Der MS-PPP-Stack schickt die PPP-Pakete
 *   mit FF03 davor. Nach RFC 2516 Punkt 6 faengt das Paket mit der
 *   unkomprimierten PPP Protokoll-Id an. Moeglicherweise muss auch
 *   ueberprueft werden, ob die Protokoll-ID wirklich unkomprimiert ist.
 *
 * Revision 1.6  2001/06/13 14:25:12  roland
 * Version 1.00.04: Liefert die V4 eine Macadresse, die nicht mit der
 * AVM-Kennung beginnt (00-04-0e) wird die Default-Mac benutzt.
 *
 * Revision 1.5  2001/06/13 13:54:23  roland
 * Wenn die V4 als MAC-Adresse 00-00-00-00-00-00, Default-MAC Adresse
 * 00-04-0E-FF-FF-FF benutzen.
 *
 * Revision 1.4  2001/06/01 09:44:40  roland
 * Jetzt aber mit richtigem Versionstring ...
 *
 * Revision 1.3  2001/06/01 09:37:50  roland
 * Mit Versionsstring fuer allpatch
 *
 * Revision 1.2  2001/05/30 14:29:20  stocki
 * Auch für den CAPI-Stack die Wiederholungen in PPPoE reduziert
 *
 * Revision 1.1  2001/05/07 09:48:44  roland
 * Die Module und Header vom PPPoE-Protokoll, Packet- und Timerverwaltung,
 * wie sie in der CAPI eingebaut sind.
 * Wichtigste Diffs zur Implementation im PPPoI-Treiber:
 * - z.T. veraenderte Funktionsnamen wg. Namenskonfkikte in der CAPI
 * - PPPoESend(): weiterer Parameter "CapiHandle", der transparent
 *   durchgereicht wird.
 * - PPPoEConnect(): im Interface wird ein Callback "get_ProductID()"
 *   mitgegeben. (Die ProductID kann wird beim CAPI_CONNECT_B3_REQ
 *   uebergeben)
 * - Fehlernummern nach CAPI-Konvention jetzt 0x3311 bis 0x3317
 * - div. kleine Aenderungen, damit die Module auch auf dem B1-Compiler
 *   uebersetzbar sind (wenn auch noch nicht lauffähig auf der B1 )
 *
 * Revision 1.19  2000/12/07 11:20:32  stocki
 * FRITZdsl als PRODUCTID
 *
 * Revision 1.18  2000/08/28 08:21:49  calle
 * - PPPoE Serverpart implementiert.
 *
 * Revision 1.17  2000/05/11 13:06:40  stocki
 * Teledat 150 LAN Gate Support via Product-ID "LAN Gate"
 *
 * Revision 1.16  2000/01/10 13:50:12  alf
 * Auf der Suche nach "lost packets" in KEN! DSL...
 * Fix: in jedem Fall werden jetzt Packete gemaess Spezifikation freigegeben.
 *
 * Revision 1.15  1999/11/16 14:54:17  stocki
 * Schreibweise "KEN! DSL" mit Leerzeichen
 *
 * Revision 1.14  1999/11/05 15:19:22  stocki
 * BUGFIX: fix für den retry war verloren gegangen.
 *
 * Revision 1.13  1999/10/29 08:33:14  calle
 * - Der Tag "Hostuniq-ID" enthaelt jetzt eine Produktid (8 Byte).
 * - Beim Empfangen wird die eigene MAC-Addresse im Ethernetheader
 *   ueberprueft.
 * - PPPoEPacket hat jetzt einen Returncode:
 *   0: Paket ist PPPoEPaket und hat die richtige Laenge.
 *  -1: Paket zu klein oder kein PPPoE Paket.
 *
 * Revision 1.12  1999/10/26 16:08:22  calle
 * - Die Dokumentaion im Headerfile erweitert, nachdem Alf das Parameter
 *   "etherdevice" falsch verstanden hatte.
 * - Beim Empfangen von PADS und PADT Paketen wird jetzt zusaetzlich die
 *   MAC-Adresse des AC ueberprueft.
 *
 * Revision 1.11  1999/10/22 12:28:12  calle
 * Letze Aenderungen nach Absprache mit Telekom (Heinz Rickes):
 * - Tag "End-Of-List" nicht als Ende der Tags interpretieren.
 *   (GERMAN_TELEKOM_HACK_1)
 * - Keinen Platz fuer "Relay-Session-Id" im PADI lassen.
 *   (GERMAN_TELEKOM_HACK_2)
 * - Nie Tag "End-Of-List" schicken.
 * - Eine leerer Tag "Service-Name" wird als "Any Service" interpretiert.
 *   - Im PADO koennen mehrere Tags "Service-Name" stehen.
 *     Der im PADI angefordere Service muss in der Liste enthalten sein.
 *     Wenn "Any Service" angefordert wurde, matcht jeder Servicename.
 *   - Im Pads darf nur genau ein Tag "Service-Name" enthalten sein.
 *     Der Servicename muss dem im PADI angefordere Service entsprechen.
 *     Wenn "Any Service" angefordert wurde, matcht jeder Servicename.
 *
 * Revision 1.10  1999/10/21 15:23:34  calle
 * - Bugfix: Ein Servicename laenger als 255 Byte der an PPPoEConnect
 *           uebergeben wuerde, haette zu Absturz gefuehrt.
 *           (strncpy wurde falsch aufgerufen).
 * - Ist jetzt auch im netways-Treiberbaum fuer "ken!dsl" uebersetzbar.
 *
 * Revision 1.9  1999/10/21 11:57:25  calle
 * - PADS Packete mit valider Sessionid und ErrorTag werden ignoriert.
 *
 * Revision 1.8  1999/10/21 11:03:29  calle
 * - Erweiterung nach Absprache mit Herr Rickes von der Telekom.
 *   - Das Tag "End-Of-List" wir entgegen des RFCs als normaler Tag
 *     bearbeitet und beendet die Tagliste nicht !!
 *   - Wenn in einem PADO ein "End-Of-List" Tag enthalten ist, schicken
 *     wir im PADR auch am Ende des Paketes ein "End-Of-List" Tag.
 *   - Wenn in einem PADS eine valide SessionID (!= 0 && != 0xffff)
 *     und zusätzlich ein Errortag existiert, wird der "Formatfehler"
 *     mit der Fehlermeldung generiert und die Session gilt als
 *     nicht zustande gekommen.
 *
 * Revision 1.7  1999/10/19 13:56:35  calle
 * - Aenderung wie mit Roland besprochen vorgenommen:
 *   - AC_suitable zweimal abgefragt in rcv_pado().
 *   - cleanup in rcv_pado() korregiert.
 *   - Falsches Verhalten in PPPoEDisconnected(), wenn der Kanal schon im
 *     Status disconnecting ist korregiert.
 *   - Returncodes der exportierten Funktionen als Defines in pppoe.h.
 * - Tabs gegen Spaces ersetzt.
 *
 * Revision 1.6  1999/10/19 10:14:52  calle
 * - Angetestete Version mit "userhandle".
 *
 * Revision 1.5  1999/10/18 13:18:52  calle
 * - Komplett neue Version von pppoe.cpp.
 * - Geaendertes Interface umgesetzt.
 *
 * Revision 1.4  1999/10/15 12:49:58  roland
 * Zwischenversion, noch Alpha.
 *
 * Revision 1.3  1999/10/06 10:24:52  stocki
 * Kommentar:
 * Wenn die PPPoE-Session bereits belegt ist, wird in der SessionConfirmation
 * eine Fehlermeldung mitgeteilt, die von uns z.Z. nicht korrekt behandelt wird!
 *
 * Revision 1.2  1999/10/05 15:14:55  stocki
 * Fix: Behandlung vom PADT ausgelöst vom Internet Anbieter.
 * Neu: Das Patchen der Maximum Segment Size für TCP
 *
 * Revision 1.1  1999/09/30 22:05:55  stocki
 * Die erste PPPoE-Implementierung jetzt in der NTRCAPI.DLL
 *:
 *
 */

/*
 * Aktivieren der Telekomwuensche:
 */


/*
 * 1) Tag "End-Of-List" nicht als Ende der Tagliste interpretieren.
 *    Verstoss gegen RFC2516, Appendix A:
 *    0x0000 End-Of-List
 *      This TAG indicates that there is no further TAGs in the list. The
 *      TAG_LENGTH og this TAG MUST always be zero. Use of this TAG is
 *      no required, but remains for backwards compatibility.
 */
#include "basetype.h"
#if defined(STACK)
#undef STACK
#include "mbuf.h"
#endif /*--- #if defined(STACK) ---*/

#if defined(PPPoEther) || (defined(BLKFN) && defined(BT_ACCESS))
#include "pppoe.h"
#define         GERMAN_TELEKOM_HACK_1
/*
 * 2) Kein Platz fuer "Relay-Session-Id" lassen.
 *    Verstoss gegen RFC2516, Appendix A:
 *    0x0110 Relay-Session-Id
 *      This TAG MAY be added to any discovery packet by an intermediate
 *      agent that is relaying traffic. The TAG_VALUE is opaque to both
 *      the Host and the Access Concentrator. If either the Host or
 *      Access Concentrator receives this TAG they MUST include it
 *      unmodified in any discovery packet they send as a response. All
 *      PADI packets MUST guarantee sufficient room for the addition of a
 *      Relay-Session-Id TAG with a TAG_VALUE length of 12 octets.
 *
 *      A Relay-Session-Id TAG MUST NOT be added if the discovery packet
 *      already contains one. In that case the intermediate agent SHOULD
 *      use the existing Relay-Session-Id TAG. If it can not use the
 *      existing TAG or there is insufficient room to add a Relay-
 *      Session-Id TAG, then it SHOULD return a Generic-Error TAG to the
 *      sender
 */
#define         GERMAN_TELEKOM_HACK_2

/*
 * Die ersten acht Byte der PPPOE_PRODUCTID werden
 * in dem Tag "Host-Uniq" verwendet.
 */

static char *version = "[PPPoE=v2.00.01 2003-01-06]";

#ifdef NETWAYS
#   define FILE_CPP
#   define FILEBASE
#   define NEED_BYTE_USHORT_DWORD_ULONG
#   include "oem.h"
#   include "global.h"
#   include "base\event.h"
#   include "base\sendrecv.h"
#   if defined(__linux__)
#   include <linux/string.h>
#   else
#   include <string.h>
#   endif
#   ifdef _LOLA_
#   ifdef OEM_TELEKOM
#      define PPPOE_PRODUCTID   "LAN Gate"
#   else
#      define PPPOE_PRODUCTID   "KEN! DSL"
#   endif
#   else
#   ifdef _FRITZ_
#      define PPPOE_PRODUCTID   "FRITZdsl"
#   else
#      define PPPOE_PRODUCTID   "NetWAYS "
#   endif
#   endif
#else
#   define IMPORT_MODULE
/*--- #   include "basedef.h" ---*/
#if 1
/*--- WEIL ES IN DIESER FIRMA TAUSEND+1 VERSCHIEDENE USHORTS GIBT ---*/
#undef USHORT
#define USHORT  unsigned short
#endif
#   include "debug.h"
#   include "mbuf.h"
/* #   include "log.h" */
#   define Packet MBUF
#   undef  IMPORT_MODULE
#   if defined(__linux__)
#   include <linux/string.h>
#   else
#   include <string.h>
#   endif
/*#   define PPPOE_PRODUCTID   "NT/MPRI "*/
#endif

#define IMPORT_MODULE
#include "timercb.h"
#undef IMPORT_MODULE

#define PACKETDATA(p)    ((BYTE *)Mbuf_CPTR(p,0))
#define PACKETLEN(p)     Mbuf_CLEN(p)
#define FREE(p)                          Mbuf_FREE(p)
#define RESIZE(p,v,h)    Mbuf_RESIZE(p,v,h)
#define MALLOC(l)                Mbuf_MALLOC(l)

#ifndef offsetof
#define offsetof(type,field)    ((size_t)&((type *)0)->field)
#endif

#define EXPORT_MODULE
#include "pppoe.h"
#undef  EXPORT_MODULE

/* --------------------------------------------------------------- */

#ifdef _MSC_VER
#pragma warning(disable:4200) /* disable: warning about zero-size array */
#pragma warning(disable:4273) /* disable: inconsistent dll linkage */
#pragma warning(disable:4244) /* disable: Konvertierung von 'int ' in 'unsigned short ', moeglicher Datenverlust */
#pragma warning(disable:4761) /* disable: Größenkonflikt im Argument. Konvertierung vorgenommen */
#endif

/* --------------------------------------------------------------- */

#define MAX_PPPOEERROR           256
#define MAX_PPPOENAME            256
#define PPPOE_TIMER_STARTVALUE   5  /* in Zentelsekunden */
#define PPPOE_MAX_RETRY          4
#define PPPOE_MAX_RETRY_PADI     2
#define PPPOE_MAX_RETRY_PADR     2
#define PPPOE_MAX_RETRY_PADT     1
#define LASTSID_LIFETIME         10 /* in Sekunden */

/* --------------------------------------------------------------- */

struct pppoe_tag
{
    USHORT tag_type;
    USHORT tag_len;
#if defined (_transputer) || defined(BLKFN)
    /* Nur damit man testweise mit B1-Compiler übersetzen kann. */
    /* Wird nicht mit B1 angewendet. */
    BYTE tag_data[1];
#else
    BYTE tag_data[0];
#endif
};

struct pppoe_tags
{
    struct pppoe_tag *srvname;
    struct pppoe_tag *acname;
    struct pppoe_tag *hostuniq;
    struct pppoe_tag *accookie;
    struct pppoe_tag *relayid;
    struct pppoe_tag *srvname_error;
    struct pppoe_tag *ac_system_error;
    struct pppoe_tag *generic_error;
};

#define HOSTUNIQLEN (PPPOE_ETH_ALEN+sizeof(int)+8)

typedef struct {

    unsigned char  yourmac[PPPOE_ETH_ALEN];
    unsigned char  mymac[PPPOE_ETH_ALEN];
    unsigned short sid;
    char           srvname[MAX_PPPOENAME];
    char           acname[MAX_PPPOENAME];

    enum pppoe_connect_state state;

        unsigned int   incomming:1,
                           reserved:31;

    unsigned long  recvdiscpackets;
    unsigned long  sentdiscpackets;
    unsigned long  recvsesspackets;
    unsigned long  sentsesspackets;

    int handle;
    void *etherdevice;
    unsigned char  hostuniq[HOSTUNIQLEN];

    PPPoE_INTERFACE *iface;
    void            *userhandle;

    Packet *pkt;
    struct pppoe_tags pkt_tags;

    int retry;
    unsigned long tval;
    int thandle;

} INTERN_CHAN;

/* --------------------------------------------------------------- */
/* -------- Variablen -------------------------------------------- */
/* --------------------------------------------------------------- */
#ifndef NETWAYS
static unsigned char PPPOE_PRODUCTID[8] = {0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20}; /* for capi */
#endif
static PPPoE_ETHERDRIVER *ethdrv = 0;
static struct timercb_context *tcbcontext = 0;
static PPPoE_STATISTIC statistic;
static PPPoE_LISTENINFO *listeninfo;
static USHORT server_sid = 1;
static unsigned char DefaultMac[PPPOE_ETH_ALEN] = {0x00, 0x04, 0x0E, 0xFF, 0xFF, 0xFF};
/* --------------------------------------------------------------- */
/* -------- Bytesex ---------------------------------------------- */
/* --------------------------------------------------------------- */

#ifdef BIG_ENDIAN

#define constant_htons(x)   (USHORT)(x)
#define htons(x)            (USHORT)(x)
#define htonl(x)            (ULONG)(x)

#else

#define constant_htons(x)   (USHORT)((((x)&0xff00)>>8)|(((x)&0xff)<<8))

static USHORT ntohs(USHORT x)
{
    union { USHORT s; BYTE c[2]; } s, d;
    s.s = x;
    d.c[0] = s.c[1];
    d.c[1] = s.c[0];
    return d.s;
}

#if 0
static ULONG ntohl(ULONG x)
{
    union { ULONG l; BYTE c[4]; } s, d;
    s.l = x;
    d.c[0] = s.c[3];
    d.c[1] = s.c[2];
    d.c[2] = s.c[1];
    d.c[3] = s.c[0];
    return d.l;
}
#endif /* 0 */
#endif

#define htons(x)            ntohs(x)
#if 0
#define htoml(x)            ntohl(x)
#endif
/* --------------------------------------------------------------- */
/* -------- Defines & Structs ------------------------------------ */
/* --------------------------------------------------------------- */


#define PADI_CODE   0x09
#define PADO_CODE   0x07
#define PADR_CODE   0x19
#define PADS_CODE   0x65
#define PADT_CODE   0xa7
/* start draft-carrel-info-pppoe-ext-00.txt */
#define PADM_CODE   0xd3
#define PADN_CODE   0xd4
/* end draft-carrel-info-pppoe-ext-00.txt */

#define DATA_CODE   0


#define PTT_EOL             constant_htons(0x0000)
#define PTT_SRV_NAME        constant_htons(0x0101)
#define PTT_AC_NAME         constant_htons(0x0102)
#define PTT_HOST_UNIQ       constant_htons(0x0103)
#define PTT_AC_COOKIE       constant_htons(0x0104)
#define PTT_VENDOR          constant_htons(0x0105)
#define PTT_RELAY_SID       constant_htons(0x0110)
#define PTT_SRV_ERR         constant_htons(0x0201)
#define PTT_SYS_ERR         constant_htons(0x0202)
#define PTT_GEN_ERR         constant_htons(0x0203)
/* start draft-carrel-info-pppoe-ext-00.txt */
#define PTT_HURL            constant_htons(0x0111)
#define PTT_MOTM            constant_htons(0x0112)
#define PTT_IP_ROUTE_ADD    constant_htons(0x0121)
/* end draft-carrel-info-pppoe-ext-00.txt */


struct pppoehdr {
#if 0
#ifdef BIG_ENDIAN
    BYTE type:4;
    BYTE ver:4;
#else
    BYTE ver:4;
    BYTE type:4;
#endif
#else
    BYTE TypeVer;
#endif
    BYTE code;
    USHORT sid;
    USHORT length;
        /* struct pppoe_tag tag[0]; */
};

#define PPPOE_VERSION   1
#define PPPOE_TYPE      1

struct ethhdr {
    BYTE    h_dest[6];
    BYTE    h_source[6];
    USHORT  h_proto;
};

#define ETH_P_PPP_DISC  ((USHORT)0x8863)
#define ETH_P_PPP_SESS  ((USHORT)0x8864)

/* --------------------------------------------------------------- */

#ifndef GERMAN_TELEKOM_HACK_2
static struct pppoe_tag tageol = { PTT_EOL, 0 };
#endif
static BYTE eth_broadcast[PPPOE_ETH_ALEN] = { 0xff, 0xff, 0xff, 0xff, 0xff, 0xff };

/* --------------------------------------------------------------- */
/* -------- Hilfsfunktionen -------------------------------------- */
/* --------------------------------------------------------------- */

static INTERN_CHAN pppoechannel;

static INTERN_CHAN *findchanbyhandle(int handle)
{
    INTERN_CHAN *cp = &pppoechannel;

    if (   cp->state != pppoe_free
           && cp->handle == handle)
        return cp;
    return 0;
}

static INTERN_CHAN *findchanbysid(void *etherdevice, USHORT sid)
{
    INTERN_CHAN *cp = &pppoechannel;

    if (    cp->sid == sid
            &&  cp->etherdevice == etherdevice
            && (cp->state == pppoe_connected || cp->state == pppoe_disconnecting))
        return cp;
    return 0;
}

static INTERN_CHAN *findchanbyhostuniq(void *etherdevice,
                                       struct pppoe_tag *hup)
{
    INTERN_CHAN *cp = &pppoechannel;

    if (   cp->etherdevice == etherdevice
           && sizeof(cp->hostuniq) == ntohs(hup->tag_len)
           && memcmp(&cp->hostuniq, hup->tag_data, sizeof(cp->hostuniq)) == 0)
        return cp;
    return 0;
}

/* --------------------------------------------------------------- */

struct lastsid {
    struct lastsid *next;
    USHORT sid;
    int thandle;
};

#define LASTSID_BACKLOG     (256/sizeof(struct lastsid))

static struct lastsid *lastsids;
static struct lastsid *freesids;
static struct lastsid sidmem[LASTSID_BACKLOG];

static void lastsid_init(void)
{
    int i;
    freesids = 0;
    memset(sidmem, 0, sizeof(sidmem));
    for (i = 0; i < LASTSID_BACKLOG; i++) {
        sidmem[i].next = freesids;
        freesids = sidmem[i].next;
    }
}

static void lastsid_exit(void)
{
    while (lastsids) {
        struct lastsid *p = lastsids;
        lastsids = p->next;
        if (p->thandle > 0)
            timercb_del(tcbcontext, p->thandle);
        p->thandle = 0;
        p->sid = 0;
        p->next = freesids;
        freesids = p;
    }
}

static void lastsid_timeout(void *arg1, void *arg2, void *arg3)
{
    struct lastsid **pp;
    struct lastsid *p = (struct lastsid *)arg1;
    for (pp = &lastsids; *pp; pp = &(*pp)->next) {
        if (*pp == p) {
            p->thandle = 0;
            p->sid = 0;
            *pp = p->next;
            p->next = freesids;
            freesids = p;
            return;
        }
    }
    arg3=arg3;
    arg2=arg2;
}

static void lastsid_add(USHORT sid)
{
    struct lastsid *p;

    p = freesids;
    if (!p)
        return;
    p->thandle = timercb_add(tcbcontext, lastsid_timeout,
                             LASTSID_LIFETIME, TIMERCB_SEC, 0, 0, 0, 0);
    if (p->thandle <= 0)
        return;
    p->sid = sid;
    freesids = p->next;
    p->next = lastsids;
    lastsids = p;
}

static int lastsid_exist(USHORT sid)
{
    struct lastsid *p;
    for (p = lastsids; p; p = p->next)
        if (p->sid == sid)
            return 1;
    return 0;
}

/* --------------------------------------------------------------- */

static void sethdr(void *etherdevice,
                   BYTE dest[PPPOE_ETH_ALEN], BYTE src[PPPOE_ETH_ALEN],
                   Packet *pkt,
                   USHORT proto, USHORT sid, BYTE code, USHORT len)
{
    struct pppoehdr ph;
    struct ethhdr eh;
    BYTE *p = PACKETDATA(pkt);

    memcpy(eh.h_dest, dest, PPPOE_ETH_ALEN);
    memcpy(eh.h_source, src, PPPOE_ETH_ALEN);
    eh.h_proto = htons(proto);
    memcpy(p, &eh, sizeof(eh));
    p += sizeof(eh);

    ph.TypeVer = 0x11;
    ph.code = code;
    ph.sid = htons(sid);
    ph.length = htons(len);
    memcpy(p, &ph, sizeof(ph));
    etherdevice = etherdevice;
}

/* --------------------------------------------------------------- */

static struct pppoe_tag *next_tag(struct pppoehdr *ph)
{
    return (struct pppoe_tag *)(((char*)(ph+1))+ntohs(ph->length));
}

static void add_tag(struct pppoehdr *ph, USHORT len)
{
    ph->length = htons(ntohs(ph->length)+len);
}

static struct pppoe_tag *get_tag(struct pppoehdr *ph, USHORT idx)
{
    struct pppoe_tag *pt = (struct pppoe_tag *)(ph+1);

    if (ntohs(ph->length) < sizeof(struct pppoe_tag))
        return 0;

    while((BYTE*)pt <= (BYTE*)next_tag(ph)) {
        if (pt->tag_type == idx)
            return pt;
#ifndef GERMAN_TELEKOM_HACK_1
        if (pt->tag_type == PTT_EOL)
            return 0;
#endif
        pt = (struct pppoe_tag *)((BYTE*)(pt+1) + ntohs(pt->tag_len));
    }
    return 0;
}

static int srvname_match(struct pppoehdr *ph, char *srvname, int *count)
{
    struct pppoe_tag *pt = (struct pppoe_tag *)(ph+1);
    int len = (int)strlen(srvname);
    int matches = 0;

    if (count) *count = 0;
    if (ntohs(ph->length) < sizeof(struct pppoe_tag))
        return 0;

    while((BYTE*)pt <= (BYTE*)next_tag(ph)) {
        if (pt->tag_type == PTT_SRV_NAME) {
            if (count) (*count)++;
            if (   len == ntohs(pt->tag_len)
                   && memcmp(srvname, pt->tag_data, ntohs(pt->tag_len)) == 0)
                matches++;
        }
#ifndef GERMAN_TELEKOM_HACK_1
        if (pt->tag_type == PTT_EOL)
            return matches;
#endif
        pt = (struct pppoe_tag *)((BYTE*)(pt+1) + ntohs(pt->tag_len));
    }
    return matches;
}

/* --------------------------------------------------------------- */

static struct tagdecode {
    USHORT tag;
    size_t offset;
} tagdecode[] = {
    { PTT_SRV_NAME       , offsetof(struct pppoe_tags, srvname) },
    { PTT_AC_NAME        , offsetof(struct pppoe_tags, acname) },
    { PTT_HOST_UNIQ      , offsetof(struct pppoe_tags, hostuniq) },
    { PTT_AC_COOKIE      , offsetof(struct pppoe_tags, accookie) },
    { PTT_RELAY_SID      , offsetof(struct pppoe_tags, relayid) },
    { PTT_SRV_ERR        , offsetof(struct pppoe_tags, srvname_error) },
    { PTT_SYS_ERR        , offsetof(struct pppoe_tags, ac_system_error) },
    { PTT_GEN_ERR        , offsetof(struct pppoe_tags, generic_error) },
};

/*
 * Die aktuelle Implementation ueberprueft nicht, ob tags illegaler
 * Weise mehrmals vorkommen, es wird immer das erste Tag benutzt.
 */

static int decodediscpacket(struct pppoehdr *php, struct pppoe_tags *tags)
{
    struct tagdecode *p, *end;
    end = tagdecode + sizeof(tagdecode)/sizeof(tagdecode[0]);
    memset(tags, 0, sizeof(struct pppoe_tags));
    for (p = tagdecode; p < end; p++) {
        struct pppoe_tag **pp;
        pp = (struct pppoe_tag **)(((BYTE *)tags)+p->offset);
        *pp = get_tag(php, p->tag);
    }
    return 0;
}


/* --------------------------------------------------------------- */

static void pppoe_timeoutfunc(void *arg1, void *arg2, void *arg3);

static int starttimer(INTERN_CHAN *cp)
{
    cp->retry = 0;
    cp->tval = PPPOE_TIMER_STARTVALUE;
    if (cp->thandle > 0)
        return timercb_restart(tcbcontext, cp->thandle, cp->tval, TIMERCB_DSEC);
    cp->thandle = timercb_add(tcbcontext,
                              pppoe_timeoutfunc, cp->tval, TIMERCB_DSEC,
                              cp, 0, 0,
                              0);
    if (cp->thandle > 0)
        return 0;
    return -1;
}

static int restarttimer(INTERN_CHAN *cp)
{
    cp->retry++;
    cp->tval *= 2;
    return timercb_restart(tcbcontext, cp->thandle, cp->tval, TIMERCB_DSEC);
}

static void killtimer(INTERN_CHAN *cp)
{
    if (cp->thandle > 0) {
        timercb_del(tcbcontext, cp->thandle);
        cp->thandle = 0;
        cp->retry = 0;
        cp->tval = 0;
    }
}

/* --------------------------------------------------------------- */
static int nexthandle = 0;

static INTERN_CHAN *alloc_connchan(void *userhandle,
                        PPPoE_INTERFACE *_iface,
                        char *ServiceName,
                        void *etherdevice)
{
    INTERN_CHAN *cp;
    static PPPoE_INTERFACE iface;

    memcpy(&iface, _iface, sizeof(PPPoE_INTERFACE));
    if (pppoechannel.state != pppoe_free)
        return 0;
    cp = &pppoechannel;

    memset(cp, 0, sizeof(*cp));
    memcpy(cp->yourmac, eth_broadcast, PPPOE_ETH_ALEN);
    (*ethdrv->get_mac_addr)(etherdevice, cp->mymac);
    if (memcmp(cp->mymac, "\x00\x04\x0E", 3)) {
                memcpy(cp->mymac, DefaultMac, PPPOE_ETH_ALEN);
        }
        cp->sid = 0;
    if (ServiceName) {
        strncpy(cp->srvname, ServiceName, sizeof(cp->srvname)-1);
        cp->srvname[sizeof(cp->srvname)-1] = 0;
    }
    cp->state = pppoe_sinit;
    if (++nexthandle <= 0) nexthandle = 1;
    cp->handle = nexthandle;

    cp->etherdevice = etherdevice;
    (*ethdrv->get_mac_addr)(cp->etherdevice, cp->hostuniq);
    if (memcmp(cp->hostuniq, "\x00\x04\x0E", 3)) {
                memcpy(cp->hostuniq, DefaultMac, PPPOE_ETH_ALEN);
        }
        cp->iface = &iface;
    cp->userhandle = userhandle;
        if (cp->iface->get_ProductId) (*cp->iface->get_ProductId)(cp->userhandle,PPPOE_PRODUCTID);
        memcpy(&cp->hostuniq[PPPOE_ETH_ALEN], &cp->handle, sizeof(int));
    memcpy(&cp->hostuniq[PPPOE_ETH_ALEN+sizeof(int)], PPPOE_PRODUCTID, 8);
    return cp;
}
#if 0
static INTERN_CHAN *alloc_acceptchan(void *etherdevice, unsigned char mac[PPPOE_ETH_ALEN])
{
    INTERN_CHAN *cp;

    if (pppoechannel.state != pppoe_free)
        return 0;
    cp = &pppoechannel;

    memset(cp, 0, sizeof(*cp));
    memcpy(cp->yourmac, mac, PPPOE_ETH_ALEN);
    (*ethdrv->get_mac_addr)(etherdevice, cp->mymac);
    if (memcmp(cp->mymac, "\x00\x04\x0E", 3)) {
                memcpy(cp->mymac, DefaultMac, PPPOE_ETH_ALEN);
        }
        cp->incomming = 1;
    cp->sid = 0;
        strncpy(cp->acname, listeninfo->acname, sizeof(cp->acname)-1);
        cp->acname[sizeof(cp->acname)-1] = 0;
    cp->state = pppoe_listenwait;
    if (++nexthandle <= 0) nexthandle = 1;
    cp->handle = nexthandle;

    cp->etherdevice = etherdevice;
    return cp;
}
#endif
static void free_chan(INTERN_CHAN *cp)
{
    killtimer(cp);
    if (cp->pkt) FREE(cp->pkt);
    memset(cp, 0, sizeof(*cp));
}

static void Disconnected(INTERN_CHAN *cp,
                         enum pppoe_error err,
                         struct pppoe_tag *tag)
{
    char buf[MAX_PPPOEERROR];
    int len;
        if (cp->iface) {
        if (tag && ntohs(tag->tag_len) && tag->tag_data[0]) {
            len = ntohs(tag->tag_len);
            if (len >= sizeof(buf)) len = sizeof(buf)-1;
            memcpy(buf, tag->tag_data, len);
            buf[len] = 0;
            (*cp->iface->disconnected)(cp->userhandle, err, buf);
        } else {
            (*cp->iface->disconnected)(cp->userhandle, err, 0);
        }
        }
    free_chan(cp);
}

/* --------------------------------------------------------------- */

static int send_disc_msg(void *etherdevice,
                         BYTE dest[PPPOE_ETH_ALEN],
                         BYTE src[PPPOE_ETH_ALEN],
                         BYTE code,
                         USHORT sid,
                         int ntags,
                         struct pppoe_tag *tags[])
{
    struct pppoehdr *php;
    Packet *packet;
    int datalen = 0;
    int i;

    for (i=0; i < ntags; i++) {
        if (!tags[i]) continue;
        datalen += ntohs(tags[i]->tag_len) + sizeof(struct pppoe_tag);
    }
    packet = MALLOC(sizeof(struct ethhdr)+sizeof(struct pppoehdr)+datalen);
    if (!packet)
        return PPPOEERR_NOMEMORY;

    sethdr(etherdevice, dest, src, packet, ETH_P_PPP_DISC, sid, code, 0);

    php = (struct pppoehdr *)(PACKETDATA(packet)+sizeof(struct ethhdr));

    for (i=0; i < ntags; i++) {
        struct pppoe_tag *tag;
        if (!tags[i]) continue;
        tag = next_tag(php);
        memcpy(tag, tags[i], sizeof(struct pppoe_tag) + ntohs(tags[i]->tag_len));
        add_tag(php, sizeof(struct pppoe_tag) + ntohs(tags[i]->tag_len));
    }

    (*ethdrv->send_ethernet_frame)(etherdevice, packet, 0);
    return 0;
}

/* --------------------------------------------------------------- */

static int send_padi(INTERN_CHAN *cp)
{
    struct pppoe_tag *tags[6];
    BYTE srvname_buf[sizeof(struct pppoe_tag)+MAX_PPPOENAME];
    BYTE hostuniq_buf[sizeof(struct pppoe_tag)+HOSTUNIQLEN];
    struct pppoe_tag *srvname = (struct pppoe_tag *)srvname_buf;
    struct pppoe_tag *hostuniq = (struct pppoe_tag *)hostuniq_buf;
    int len;
    int ntags = 0;
    int rc;

    len = (int)strlen(cp->srvname);
    if (len > MAX_PPPOENAME) len = MAX_PPPOENAME;
    srvname->tag_type = PTT_SRV_NAME;
    srvname->tag_len  = ntohs(len);
    if (len) memcpy(srvname->tag_data, cp->srvname, len);

    hostuniq->tag_type = PTT_HOST_UNIQ;
    hostuniq->tag_len  = ntohs(HOSTUNIQLEN);
    memcpy(hostuniq->tag_data, cp->hostuniq, HOSTUNIQLEN);

    tags[ntags++] = srvname;
    tags[ntags++] = hostuniq;
#ifndef GERMAN_TELEKOM_HACK_2
    tags[ntags++] = &tageol; /* Platz fuer tag "relayid" */
    tags[ntags++] = &tageol;
    tags[ntags++] = &tageol;
    tags[ntags++] = &tageol;
#endif

    rc = send_disc_msg(cp->etherdevice, eth_broadcast, cp->mymac,
                       PADI_CODE, 0, ntags, tags);
    if (rc)
        return rc;
    cp->sentdiscpackets++;
    return 0;
}

static int send_pado(INTERN_CHAN *cp)
{
    struct pppoe_tag *tags[6];
    BYTE acname_buf[sizeof(struct pppoe_tag)+MAX_PPPOENAME];
    struct pppoe_tag *acname = (struct pppoe_tag *)acname_buf;
    int len;
    int ntags = 0;
    int rc;

    len = (int)strlen(cp->acname);
    if (len > MAX_PPPOENAME) len = MAX_PPPOENAME;
    acname->tag_type = PTT_AC_NAME;
    acname->tag_len  = ntohs(len);
    if (len) memcpy(acname->tag_data, cp->acname, len);


    if (cp->pkt_tags.srvname) tags[ntags++] = cp->pkt_tags.srvname;
        /* srvnames aus listeninfo fehlen noch */
    if (cp->pkt_tags.hostuniq) tags[ntags++] = cp->pkt_tags.hostuniq;
    if (cp->pkt_tags.relayid) tags[ntags++] = cp->pkt_tags.relayid;


    rc = send_disc_msg(cp->etherdevice, eth_broadcast, cp->mymac,
                       PADO_CODE, 0, ntags, tags);
    if (rc)
        return rc;
    cp->sentdiscpackets++;
    return 0;
}

static int send_padr(INTERN_CHAN *cp)
{
    BYTE srvname_buf[sizeof(struct pppoe_tag)+MAX_PPPOENAME];
    struct pppoe_tag *srvname = (struct pppoe_tag *)srvname_buf;
    struct pppoe_tag *tags[6];
    int ntags = 0;
    int rc;
    int len;

    len = (int)strlen(cp->srvname);
    if (len > MAX_PPPOENAME) len = MAX_PPPOENAME;
    srvname->tag_type = PTT_SRV_NAME;
    srvname->tag_len  = ntohs(len);
    if (len) memcpy(srvname->tag_data, cp->srvname, len);

    if (cp->pkt_tags.hostuniq) tags[ntags++] = cp->pkt_tags.hostuniq;
    tags[ntags++] = srvname;
    if (cp->pkt_tags.accookie) tags[ntags++] = cp->pkt_tags.accookie;
    if (cp->pkt_tags.relayid) tags[ntags++] = cp->pkt_tags.relayid;

    rc = send_disc_msg(cp->etherdevice, cp->yourmac, cp->mymac,
                       PADR_CODE, 0, ntags, tags);
    if (rc)
        return rc;
    cp->sentdiscpackets++;
    return 0;
}

static int send_padt(INTERN_CHAN *cp)
{
    struct pppoe_tag *tags[6];
    int ntags = 0;
    int rc;

    rc = send_disc_msg(cp->etherdevice, cp->yourmac, cp->mymac,
                       PADT_CODE, cp->sid, ntags, tags);
    if (rc)
        return rc;
    cp->sentdiscpackets++;
    return 0;
}

#if 0
static int send_pads(INTERN_CHAN *cp, char *errmsg)
{
    BYTE acname_buf[sizeof(struct pppoe_tag)+MAX_PPPOENAME];
    BYTE error_buf[sizeof(struct pppoe_tag)+MAX_PPPOENAME];
    struct pppoe_tag *acname = (struct pppoe_tag *)acname_buf;
    struct pppoe_tag *acerror = (struct pppoe_tag *)error_buf;
    struct pppoe_tag *tags[6];
    int len;
    int ntags = 0;
    int rc;

    len = strlen(cp->acname);
    if (len > MAX_PPPOENAME) len = MAX_PPPOENAME;
    acname->tag_type = PTT_AC_NAME;
    acname->tag_len  = ntohs(len);
    if (len) memcpy(acname->tag_data, cp->acname, len);

    tags[ntags++] = acname;
    if (cp->pkt_tags.srvname) tags[ntags++] = cp->pkt_tags.srvname;
    if (cp->pkt_tags.hostuniq) tags[ntags++] = cp->pkt_tags.hostuniq;
    if (cp->pkt_tags.relayid) tags[ntags++] = cp->pkt_tags.relayid;

        if (errmsg) {
       len = strlen(errmsg);
       if (len > MAX_PPPOENAME) len = MAX_PPPOENAME;
       acerror->tag_type = PTT_GEN_ERR;
       acerror->tag_len  = ntohs(len);
       if (len) memcpy(acerror->tag_data, errmsg, len);
       tags[ntags++] = acerror;
           cp->sid = 0;
    }

    rc = send_disc_msg(cp->etherdevice, cp->yourmac, cp->mymac,
                       PADS_CODE, cp->sid, ntags, tags);
    if (rc)
        return rc;
    cp->sentdiscpackets++;
    return 0;
}
#endif
/* --------------------------------------------------------------- */

static void pppoe_timeoutfunc(void *arg1, void *arg2, void *arg3)
{
    INTERN_CHAN *cp = (INTERN_CHAN *)arg1;
    switch (cp->state) {
        case pppoe_sinit:
            if (cp->retry >= PPPOE_MAX_RETRY_PADI) {
                Disconnected(cp, pppoe_timeout, 0);
            } else {
                (void)restarttimer(cp);
                (void)send_padi(cp);
            }
            break;
        case pppoe_soffer:
            if (cp->retry >= PPPOE_MAX_RETRY_PADR) {
                Disconnected(cp, pppoe_timeout, 0);
            } else {
                (void)restarttimer(cp);
                (void)send_padr(cp);
            }
            break;
        case pppoe_disconnecting:
            if (cp->retry >= PPPOE_MAX_RETRY_PADT) {
                Disconnected(cp, pppoe_timeout, 0);
            } else {
                (void)restarttimer(cp);
                (void)send_padt(cp);
            }
            break;

        case pppoe_connected:
        case pppoe_free:
                /* error */
            break;

        case pppoe_listenwait: /* no PPPoEAccept */
                    free_chan(cp);
                        break;

        case pppoe_roffer:
                        Disconnected(cp, pppoe_timeout, 0);
                    break;
    }
    arg2 = arg2;
    arg3 = arg3;
}

#if 0
static void rcv_padi(void *etherdevice, Packet *packet)
{
    struct pppoe_tags rcv_tags;
    struct pppoehdr *php;
    struct ethhdr *ehp;
    INTERN_CHAN *cp = 0;
        PPPoE_CHANNEL chan;

        if (!listeninfo)
                goto cleanup;

    ehp = (struct ethhdr *)PACKETDATA(packet);
    php = (struct pppoehdr *)(ehp+1);

    if (php->sid != 0)
        goto cleanup;

    if (decodediscpacket(php, &rcv_tags))
        goto cleanup;

    if (rcv_tags.hostuniq == 0)
        goto cleanup;
    if (rcv_tags.srvname == 0)
        goto cleanup;


    if ((cp = alloc_acceptchan(etherdevice, ehp->h_source)) == 0)
            goto cleanup;

    if (starttimer(cp))
        goto cleanup;

    if (cp->pkt) {
        FREE(cp->pkt);
        cp->pkt = 0;
    }
    cp->pkt = packet;
    cp->pkt_tags = rcv_tags;
    cp->state = pppoe_listenwait;

        (void)PPPoEChannelInfo(cp->handle, &chan);
        (*listeninfo->connectrequest)(cp->handle, &chan, listeninfo->param);
        return;

  cleanup:
    FREE(packet);
}
#endif
static void rcv_pado(void *etherdevice, Packet *packet)
{
    struct pppoe_tags rcv_tags;
    struct pppoehdr *php;
    struct ethhdr *ehp;
    INTERN_CHAN *cp = 0;

    ehp = (struct ethhdr *)PACKETDATA(packet);
    php = (struct pppoehdr *)(ehp+1);

    if (php->sid != 0)
        goto cleanup;

    if (decodediscpacket(php, &rcv_tags))
        goto cleanup;

    if (rcv_tags.hostuniq == 0)
        goto cleanup;
    if (rcv_tags.srvname == 0)
        goto cleanup;
    if ((cp = findchanbyhostuniq(etherdevice, rcv_tags.hostuniq)) == 0)
        goto cleanup;
    if (memcmp(cp->mymac, ehp->h_dest, PPPOE_ETH_ALEN) != 0)
        goto cleanup;
    if (cp->state != pppoe_sinit)
        goto cleanup;
    cp->recvdiscpackets++;

    if (strlen(cp->srvname)) {
        if (!srvname_match(php, cp->srvname, 0))
            goto cleanup;
    }

    if (rcv_tags.srvname_error != 0) {
        Disconnected(cp, pppoe_service_name_error, rcv_tags.srvname_error);
        goto cleanup;
    }
    if (rcv_tags.ac_system_error != 0) {
        Disconnected(cp, pppoe_ac_system_error, rcv_tags.ac_system_error);
        goto cleanup;
    }
    if (rcv_tags.generic_error != 0) {
        Disconnected(cp, pppoe_generic_error, rcv_tags.generic_error);
        goto cleanup;
    }

    memcpy(cp->yourmac, ehp->h_source, PPPOE_ETH_ALEN);

    if (rcv_tags.acname && ntohs(rcv_tags.acname->tag_len)) {
        int len = ntohs(rcv_tags.acname->tag_len);
        if (len > sizeof(cp->acname)-1) {
            strncpy(cp->acname, (char *)rcv_tags.acname->tag_data, sizeof(cp->acname));
        } else {
            memcpy(cp->acname, rcv_tags.acname->tag_data, len);
            cp->acname[len] = 0;
        }
    }

    if (cp->iface->AC_suitable) {
        PPPoE_CHANNEL chan;
        (void)PPPoEChannelInfo(cp->handle, &chan);
        if (!(*cp->iface->AC_suitable)(cp->userhandle, &chan))
            goto cleanup;
    }

    if (starttimer(cp))
        goto cleanup;
    if (cp->pkt) {
        FREE(cp->pkt);
        cp->pkt = 0;
    }
    cp->pkt = packet;
    cp->pkt_tags = rcv_tags;
    cp->state = pppoe_soffer;
    (void)send_padr(cp);

    return;

  cleanup:
    FREE(packet);
}

#if 0
static void rcv_padr(void *etherdevice, Packet *packet)
{
    struct pppoe_tags rcv_tags;
    struct pppoehdr *php;
    struct ethhdr *ehp;
    INTERN_CHAN *cp = 0;

    if (listeninfo == 0 || listeninfo->connectrequest == 0)
            goto cleanup;

    ehp = (struct ethhdr *)PACKETDATA(packet);
    php = (struct pppoehdr *)(ehp+1);

    if (php->sid != 0)
        goto cleanup;

    if (decodediscpacket(php, &rcv_tags))
        goto cleanup;

    if (rcv_tags.acname == 0)
        goto cleanup;
    if (   ntohs(rcv_tags.acname->tag_len) != strlen(cp->acname)
            || memcmp(cp->acname, rcv_tags.acname->tag_data,
                                                ntohs(rcv_tags.acname->tag_len)) != 0)
        goto cleanup;
    if (rcv_tags.hostuniq == 0)
        goto cleanup;
    if (rcv_tags.srvname == 0)
        goto cleanup;
    if ((cp = findchanbyhostuniq(etherdevice, rcv_tags.hostuniq)) == 0)
        goto cleanup;
    if (memcmp(cp->mymac, ehp->h_dest, PPPOE_ETH_ALEN) != 0)
        goto cleanup;
    if (cp->state != pppoe_roffer)
        goto cleanup;
    cp->recvdiscpackets++;

    killtimer(cp);

    if (cp->pkt) {
        FREE(cp->pkt);
        cp->pkt = 0;
    }
    cp->pkt = packet;
    cp->pkt_tags = rcv_tags;
    cp->state = pppoe_connected;
        if (cp->iface) {
            send_pads(cp, 0);
        (*cp->iface->connected)(cp->userhandle);
        } else{
        send_pads(cp, "no connect function");
                free_chan(cp);
        }
        return;

cleanup:
    FREE(packet);
}
#endif

static void rcv_pads(void *etherdevice, Packet *packet)
{
    struct pppoe_tags rcv_tags;
    struct pppoehdr *php;
    struct ethhdr *ehp;
    INTERN_CHAN *cp = 0;
    int sidindicateserror;
    int nsrvname = 0;
    int match;

    php = (struct pppoehdr *)(PACKETDATA(packet)+sizeof(struct ethhdr));

    if (decodediscpacket(php, &rcv_tags))
        goto cleanup;

    if (rcv_tags.hostuniq == 0)
        goto cleanup;
    if (rcv_tags.srvname == 0)
        goto cleanup;
    if ((cp = findchanbyhostuniq(etherdevice, rcv_tags.hostuniq)) == 0)
        goto cleanup;
    ehp = (struct ethhdr *)PACKETDATA(packet);
    if (memcmp(cp->yourmac, ehp->h_source, PPPOE_ETH_ALEN) != 0)
        goto cleanup;
    if (memcmp(cp->mymac, ehp->h_dest, PPPOE_ETH_ALEN) != 0)
        goto cleanup;
    if (cp->state != pppoe_soffer)
        goto cleanup;
    cp->recvdiscpackets++;

    match = srvname_match(php, cp->srvname, &nsrvname) || strlen(cp->srvname) == 0;
    if (!match || nsrvname != 1)
        goto cleanup;

    sidindicateserror = ntohs(php->sid) == 0 || ntohs(php->sid) == 0xffff;

    if (rcv_tags.srvname_error != 0) {
        if (sidindicateserror)
            Disconnected(cp, pppoe_service_name_error, rcv_tags.srvname_error);
        goto cleanup;
    }
    if (rcv_tags.ac_system_error != 0) {
        if (sidindicateserror)
            Disconnected(cp, pppoe_ac_system_error, rcv_tags.ac_system_error);
        goto cleanup;
    }
    if (rcv_tags.generic_error != 0) {
        if (sidindicateserror)
            Disconnected(cp, pppoe_generic_error, rcv_tags.generic_error);
        goto cleanup;
    }

    if (sidindicateserror) {
        Disconnected(cp, pppoe_null_sid, 0);
        goto cleanup;
    }

    cp->sid = ntohs(php->sid);

    if (cp->pkt) {
        FREE(cp->pkt);
        cp->pkt = 0;
    }
    cp->pkt = packet;
    cp->pkt_tags = rcv_tags;

    killtimer(cp);

    cp->state = pppoe_connected;
    (*cp->iface->connected)(cp->userhandle);

    return;

  cleanup:
    FREE(packet);
}

static void rcv_padt(void *etherdevice, Packet *packet)
{
    struct pppoehdr *php;
    struct ethhdr *ehp;
    INTERN_CHAN *cp = 0;

    ehp = (struct ethhdr *)PACKETDATA(packet);
    php = (struct pppoehdr *)(ehp+1);

    if (ntohs(php->sid) == 0 || ntohs(php->sid) == 0xffff)
        goto cleanup;

    if ((cp = findchanbysid(etherdevice, ntohs(php->sid))) != 0) {
        cp->recvdiscpackets++;

        if (memcmp(cp->yourmac, ehp->h_source, PPPOE_ETH_ALEN) != 0)
            goto cleanup;
        if (memcmp(cp->mymac, ehp->h_dest, PPPOE_ETH_ALEN) != 0)
            goto cleanup;

        if (cp->state == pppoe_disconnecting) {
            Disconnected(cp, pppoe_ok, 0);
            goto cleanup;
        }
        if (cp->state != pppoe_connected)
            goto cleanup;

        lastsid_add(ntohs(php->sid));
        (void)send_disc_msg(etherdevice, ehp->h_source, cp->mymac,
                            PADT_CODE, ntohs(php->sid), 0, 0);
        Disconnected(cp, pppoe_ok, 0);
        goto cleanup;

    } else {
        BYTE mymac[PPPOE_ETH_ALEN];
        (*ethdrv->get_mac_addr)(etherdevice, mymac);
            if (memcmp(mymac, "\x00\x04\x0E", 3)) {
                        memcpy(mymac, DefaultMac, PPPOE_ETH_ALEN);
                }
                if (memcmp(mymac, ehp->h_dest, PPPOE_ETH_ALEN) != 0)
            goto cleanup;
        if (lastsid_exist(ntohs(php->sid))) {
            send_disc_msg(etherdevice, ehp->h_source, mymac,
                          PADT_CODE, ntohs(php->sid), 0, 0);
            goto cleanup;
        }
    }
  cleanup:
    FREE(packet);
}

/* --------------------------------------------------------------- */
#ifdef BIG_ENDIAN
#define GetType(x) ((x) >> 4)
#define GetVer(x)  ((x) & 0x0f)
#else
#define GetVer(x) ((x) >> 4)
#define GetType(x)  ((x) & 0x0f)
#endif
static int rcv_discovery (void *etherdevice, Packet *packet)
{
    struct pppoehdr *php;
    int hdrlen = sizeof(struct ethhdr)+sizeof(struct pppoehdr);
    int plen = PACKETLEN(packet);

    if (plen < hdrlen) {
        FREE(packet);
        return -1;
    }

    php = (struct pppoehdr *)(PACKETDATA(packet)+sizeof(struct ethhdr));
    if (plen < hdrlen+ntohs(php->length)) {
        FREE(packet);
        return -1;
    }
    if (GetVer(php->TypeVer) != PPPOE_VERSION || GetType(php->TypeVer) != PPPOE_TYPE) {
        FREE(packet);
        return 0;
    }

    switch (php->code) {
        case PADI_CODE:
            FREE(packet);
            break;
        case PADO_CODE:
            rcv_pado(etherdevice, packet);
            break;
        case PADR_CODE:
            FREE(packet);
            break;
        case PADS_CODE:
            rcv_pads(etherdevice, packet);
            break;
        case PADT_CODE:
            rcv_padt(etherdevice, packet);
            break;
		/* start draft-carrel-info-pppoe-ext-00.txt */
        case PADM_CODE:
        case PADN_CODE:
            FREE(packet);
			break;
		/* end draft-carrel-info-pppoe-ext-00.txt */
        default:
            FREE(packet);
            break;
    }
    return 0;
}

static int rcv_session(void *etherdevice, Packet *packet)
{
    int hdrlen = sizeof(struct ethhdr)+sizeof(struct pppoehdr);
    int plen = PACKETLEN(packet);
    struct pppoehdr *php;
    struct ethhdr *ehp;
    INTERN_CHAN *cp;
    int len, diff;

    if (plen < hdrlen) {
        FREE(packet);
        return -1;
    }

    ehp = (struct ethhdr *)PACKETDATA(packet);
    php = (struct pppoehdr *)(ehp+1);
    if (plen < hdrlen+ntohs(php->length)) {
        FREE(packet);
        return -1;
    }

    if (GetVer(php->TypeVer) != PPPOE_VERSION || GetType(php->TypeVer) != PPPOE_TYPE) {
        FREE(packet);
        return 0;
    }

    if ((cp = findchanbysid(etherdevice, ntohs(php->sid))) == 0) {
        FREE(packet);
        return 0;
    }

    if (memcmp(cp->mymac, ehp->h_dest, PPPOE_ETH_ALEN) != 0) {
        FREE(packet);
        return 0;
    }

    len = ntohs(php->length);
    RESIZE(packet, -hdrlen, 0);
    diff = len - PACKETLEN(packet);
    if (diff < 0) RESIZE(packet, 0, diff);

    cp->recvsesspackets++;
    (*cp->iface->framereceived)(cp->userhandle, packet);
    return 0;
}

#undef GetVer
#undef GetType
/* --------------------------------------------------------------- */
/* --------------------------------------------------------------- */
/* --------------------------------------------------------------- */

static int initok(void)
{
    return ethdrv != 0;
}

int PPPoEInit(struct timercb_context *tcb,
                          PPPoE_ETHERDRIVER *eth)

{
    static PPPoE_ETHERDRIVER ethdrvinfo = {0};

    tcbcontext = tcb;
    memcpy(&ethdrvinfo, eth, sizeof(PPPoE_ETHERDRIVER));
    if (   !eth
           || !eth->get_mac_addr
           || !eth->send_ethernet_frame )
        return PPPOEERR_PARAMETER;
    ethdrv = &ethdrvinfo;
    lastsid_init();
    pppoechannel.state = pppoe_free;
    return 0;
}

void PPPoEExit(void)
{
    lastsid_exit();
    tcbcontext = 0;
    ethdrv =  0;
}

int PPPoEConnect (void *userhandle, PPPoE_INTERFACE *iface,
                  char *ServiceName, void *etherdevice)
{
    INTERN_CHAN *cp;

    if (!initok())
        return PPPOEERR_INIT;

    if (   iface == 0
           || iface->connected == 0
           || iface->framereceived == 0
           || iface->disconnected == 0)
        return PPPOEERR_PARAMETER;

    if ((cp = alloc_connchan(userhandle, iface, ServiceName, etherdevice)) == 0)
        return PPPOEERR_LIMIT;

    if (starttimer(cp)) {
        free_chan(cp);
        return PPPOEERR_TIMER;
    }

    cp->state = pppoe_sinit;
    (void)send_padi(cp);
    return cp->handle;
}

int PPPoEListen(PPPoE_LISTENINFO *linfo)
{
        if (linfo == 0) {
            listeninfo = 0;
                return 0;
        }
    if (!linfo->acname || !linfo->connectrequest)
                return -1;
        listeninfo = linfo;
    return 0;
}

int PPPoEAccept(int handle, void *userhandle, PPPoE_INTERFACE *iface)
{
    INTERN_CHAN *cp;

    if (!initok())
        return PPPOEERR_INIT;

    if ((cp = findchanbyhandle(handle)) == 0)
        return PPPOEERR_PARAMETER;

    if (cp->state != pppoe_listenwait)
                return PPPOEERR_WRONGSTATE;

        if (!iface) {
                free_chan(cp);
        return PPPOEERR_PARAMETER;
    }

    killtimer(cp);
        cp->sid = server_sid++;
    cp->iface = iface;
    cp->userhandle = userhandle;
    (void)send_pado(cp);
    cp->state = pppoe_roffer;
        return 0;
}

int PPPoEIgnore(int handle)
{
    INTERN_CHAN *cp;

    if (!initok())
        return PPPOEERR_INIT;

    if ((cp = findchanbyhandle(handle)) == 0)
        return PPPOEERR_PARAMETER;

    if (cp->state != pppoe_listenwait)
                return PPPOEERR_WRONGSTATE;

        free_chan(cp);
        return 0;
}

int PPPoEDisconnect (int handle)
{
    INTERN_CHAN *cp;

    if (!initok())
        return PPPOEERR_INIT;

    if ((cp = findchanbyhandle(handle)) == 0)
        return PPPOEERR_PARAMETER;

    if (cp->state == pppoe_connected) {
        cp->state = pppoe_disconnecting;
        if (starttimer(cp))
            return PPPOEERR_TIMER;
        return send_padt(cp);
    }

    if (cp->state == pppoe_disconnecting)
        return PPPOEERR_DISCONNECTING;

    Disconnected(cp, pppoe_user_abort, 0);
    return 0;
}

int PPPoESend (int handle, Packet *packet, void *CapiHandle)
{
    INTERN_CHAN *cp;
    int len;
    Packet *npkt;
    unsigned char *p;

    if (!initok()) {
        FREE(packet);
        return PPPOEERR_INIT;
    }

    if ((cp = findchanbyhandle(handle)) == 0) {
        FREE(packet);
        return PPPOEERR_PARAMETER;
    }

    if (cp->state != pppoe_connected) {
        FREE(packet);
        return PPPOEERR_NOTCONNECTED;
    }

    len = PACKETLEN(packet);
    /*
     * FF03 wegschneiden, wenn es vorhanden ist.
     */
    p = PACKETDATA(packet);
    if (len >= 2 && p[0] == 0xff && p[1] == 0x03) {
       len -= 2;
       npkt = RESIZE(packet, sizeof(struct ethhdr)+sizeof(struct pppoehdr)-2,0);
    } else {
       npkt = RESIZE(packet, sizeof(struct ethhdr)+sizeof(struct pppoehdr),0);
    }
    if (!npkt) {
            /* FREE(packet); Das uebergebene Packet schon schon weg ! */
        return PPPOEERR_NOMEMORY;
    }
    sethdr(cp->etherdevice,
           cp->yourmac,
           cp->mymac,
           npkt,
           ETH_P_PPP_SESS,
           cp->sid,
           DATA_CODE,
           len);

    (*ethdrv->send_ethernet_frame)(cp->etherdevice, npkt, CapiHandle);

    return 0;
}

int PPPoEIsPPPoEFrame(Packet *packet)
{
    BYTE *p = ((BYTE *)PACKETDATA(packet)) + offsetof(struct ethhdr, h_proto);
    USHORT eproto = (p[0] << 8) | p[1];
    return eproto == ETH_P_PPP_DISC || eproto == ETH_P_PPP_SESS;
}

int PPPoEReceive (void *etherdevice, Packet *packet)
{
    BYTE *p = ((BYTE *)PACKETDATA(packet)) + offsetof(struct ethhdr, h_proto);
    USHORT eproto = (p[0] << 8) | p[1];

    switch (eproto) {
        case ETH_P_PPP_DISC:
            return rcv_discovery(etherdevice, packet);
        case ETH_P_PPP_SESS:
            return rcv_session(etherdevice, packet);
    }
    FREE(packet);
    return -1;
}


int PPPoEChannelInfo(int handle, PPPoE_CHANNEL *info)
{
    INTERN_CHAN *cp;

    if ((cp = findchanbyhandle(handle)) == 0)
        return PPPOEERR_PARAMETER;

    memcpy(info->mac, cp->yourmac, PPPOE_ETH_ALEN);
    info->sid = cp->sid;
    info->srvname = cp->srvname;
    info->acname = cp->acname;
    info->state = cp->state;
        info->incomming = info->incomming;
        info->reserved = info->reserved;
    info->recvdiscpackets = cp->recvdiscpackets;
    info->sentdiscpackets = cp->sentdiscpackets;
    info->recvsesspackets = cp->recvsesspackets;
    info->sentsesspackets = cp->sentsesspackets;

    return 0;
}

void PPPoEStatistic(PPPoE_STATISTIC *info)
{
    *info = statistic;
}

void PPPoEResetStatistic(void)
{
    memset(&statistic, 0, sizeof(statistic));
}
#else /*--- #if defined(PPPoEther) || (defined(BLKFN) && defined(BT_ACCESS)) ---*/
extern int PPPoe_NurFuerDenCompiler;
int PPPoe_NurFuerDenCompiler = 0;
#endif /*--- #else ---*/ /*--- #if defined(PPPoEther) || (defined(BLKFN) && defined(BT_ACCESS)) ---*/
